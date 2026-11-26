/* C interface value, ownership, runtime and solver contracts.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl_c_implementation_common_defs.hh"
#include "interfaced_boxes.hh"
#include "ppl_c_implementation_domains.hh"
#include <cfenv>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <thread>
#include <utility>
#include <vector>

using namespace Parma_Polyhedra_Library;
using namespace Parma_Polyhedra_Library::Interfaces::C;

namespace {

#define CHECK(c)                                                             \
  do {                                                                       \
    if (!(c)) {                                                              \
      std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #c);           \
      std::exit(1);                                                          \
    }                                                                        \
  } while (false)
#define OK(c) CHECK((c) == 0)

/* @verifies PPL-SPEC-001514 */
template <typename T, auto release>
struct Handle {
  T value = nullptr;
  /* @verifies PPL-SPEC-001514 */
  Handle() = default;
  /* @verifies PPL-SPEC-001514 */
  Handle(const Handle&) = delete;
  /* @verifies PPL-SPEC-001514 */
  Handle&
  operator=(const Handle&) = delete;

  /* @verifies PPL-SPEC-001514 */
  Handle(Handle&& other) noexcept
    : value(std::exchange(other.value, nullptr)) {
  }

  /* @verifies PPL-SPEC-001514 */
  ~Handle() {
    if (value) {
      OK(release(value));
    }
  }
};

#define HANDLE(T, name) Handle<ppl_##T##_t, ppl_delete_##T> name

/* @verifies PPL-SPEC-001523 */
mpz_class
integer(ppl_const_Coefficient_t c) {
  mpz_class result;
  OK(ppl_Coefficient_to_mpz_t(c, result.get_mpz_t()));
  return result;
}

/* @verifies PPL-SPEC-001523 */
Handle<ppl_Coefficient_t, ppl_delete_Coefficient>
coefficient(long value) {
  HANDLE(Coefficient, result);
  mpz_class z(value);
  OK(ppl_new_Coefficient_from_mpz_t(&result.value, z.get_mpz_t()));
  return result;
}

/* @verifies PPL-SPEC-001524 */
Handle<ppl_Linear_Expression_t, ppl_delete_Linear_Expression>
expression(const Linear_Expression& expected) {
  HANDLE(Linear_Expression, result);
  HANDLE(Coefficient, c);
  OK(ppl_new_Coefficient(&c.value));
  OK(ppl_new_Linear_Expression_with_dimension(&result.value,
                                              expected.space_dimension()));
  for (dimension_type i = 0; i < expected.space_dimension(); ++i) {
    mpz_class z;
    assign_r(z, expected.coefficient(Variable(i)), ROUND_NOT_NEEDED);
    OK(ppl_assign_Coefficient_from_mpz_t(c.value, z.get_mpz_t()));
    OK(ppl_Linear_Expression_add_to_coefficient(result.value, i, c.value));
  }
  mpz_class z;
  assign_r(z, expected.inhomogeneous_term(), ROUND_NOT_NEEDED);
  OK(ppl_assign_Coefficient_from_mpz_t(c.value, z.get_mpz_t()));
  OK(ppl_Linear_Expression_add_to_inhomogeneous(result.value, c.value));
  return result;
}

/* @verifies PPL-SPEC-001516 */
unsigned notifications;
/* @verifies PPL-SPEC-001516 */
int notified;

/* @verifies PPL-SPEC-001516 */
void
error_handler(ppl_enum_error_code code, const char* text) {
  CHECK(text != nullptr && *text != '\0');
  ++notifications;
  notified = code;
}

/* @verifies PPL-SPEC-001519 */
const char*
custom_variable(ppl_dimension_type) {
  return "coordinate";
}

/*! @verifies PPL-SPEC-001514
    @verifies PPL-SPEC-001515
    @verifies PPL-SPEC-001517
    @verifies PPL-SPEC-001518
*/
void
runtime() {
  const char* text = nullptr;
  OK(ppl_version(&text));
  CHECK(text && *text);
  CHECK(ppl_version_major() == PPL_VERSION_MAJOR);
  CHECK(ppl_version_minor() == PPL_VERSION_MINOR);
  CHECK(ppl_version_revision() == PPL_VERSION_REVISION);
  CHECK(ppl_version_beta() == PPL_VERSION_BETA);
  OK(ppl_banner(&text));
  CHECK(text && *text);
  ppl_dimension_type dimension;
  OK(ppl_max_space_dimension(&dimension));
  CHECK(dimension == max_space_dimension());
  OK(ppl_not_a_dimension(&dimension));
  CHECK(dimension == not_a_dimension());
  unsigned old, actual;
  OK(ppl_irrational_precision(&old));
  const unsigned chosen = old == 64 ? 65 : 64;
  OK(ppl_set_irrational_precision(chosen));
  OK(ppl_irrational_precision(&actual));
  CHECK(actual == chosen);
  OK(ppl_set_irrational_precision(old));
  OK(ppl_restore_pre_PPL_rounding());
  OK(ppl_set_rounding_for_PPL());
#ifdef PPL_THREAD_SAFE
  bool passed = false;
  std::thread thread([&passed] {
    CHECK(ppl_finalize() == PPL_ERROR_INVALID_ARGUMENT);
    CHECK(ppl_thread_finalize() == PPL_ERROR_INVALID_ARGUMENT);
#if PPL_CAN_CONTROL_FPU
    const int preceding_rounding = std::fegetround();
    CHECK(preceding_rounding != -1);
    CHECK(std::fesetround(FE_DOWNWARD) == 0);
#endif
    OK(ppl_thread_initialize());
#if PPL_CAN_CONTROL_FPU
    CHECK(std::fegetround() == FE_UPWARD);
#endif
    OK(ppl_set_error_handler(error_handler));
    OK(ppl_io_set_variable_output_function(custom_variable));
    notifications = 0;
    CHECK(ppl_thread_initialize() == PPL_ERROR_INVALID_ARGUMENT);
    CHECK(notifications == 1 && notified == PPL_ERROR_INVALID_ARGUMENT);
    char* name = nullptr;
    OK(ppl_io_asprint_variable(&name, 27));
    CHECK(name != nullptr && std::strcmp(name, "coordinate") == 0);
    std::free(name);
    OK(ppl_thread_finalize());
#if PPL_CAN_CONTROL_FPU
    CHECK(std::fegetround() == FE_DOWNWARD);
#endif
    CHECK(ppl_thread_finalize() == PPL_ERROR_INVALID_ARGUMENT);
    // A completed worker session can be entered again.
    OK(ppl_thread_initialize());
    OK(ppl_io_asprint_variable(&name, 27));
    CHECK(name != nullptr && std::strcmp(name, "B1") == 0);
    std::free(name);
    OK(ppl_thread_finalize());
#if PPL_CAN_CONTROL_FPU
    CHECK(std::fegetround() == FE_DOWNWARD);
    CHECK(std::fesetround(preceding_rounding) == 0);
#endif
    passed = true;
  });
  thread.join();
  CHECK(passed);
#endif
}

/*! @verifies PPL-SPEC-001519
    @verifies PPL-SPEC-001520
    @verifies PPL-SPEC-001521
    @verifies PPL-SPEC-001522
*/
void
output() {
  const Variable A(0);
  auto e = expression(2 * A + 3);
  HANDLE(Linear_Expression, restored);
  OK(ppl_new_Linear_Expression(&restored.value));
  char* text = nullptr;
  OK(ppl_io_asprint_Linear_Expression(&text, e.value));
  CHECK(text && std::strstr(text, "A"));
  std::free(text);
  ppl_io_variable_output_function_type* previous = nullptr;
  OK(ppl_io_get_variable_output_function(&previous));
  OK(ppl_io_set_variable_output_function(custom_variable));
  OK(ppl_io_asprint_Linear_Expression(&text, e.value));
  CHECK(text && std::strstr(text, "coordinate"));
  std::free(text);
  OK(ppl_io_set_variable_output_function(previous));
  text = ppl_io_wrap_string("alpha beta", 0, 80, 80);
  CHECK(text && std::strcmp(text, "alpha beta") == 0);
  std::free(text);
  FILE* file = std::tmpfile();
  CHECK(file);
  OK(ppl_Linear_Expression_ascii_dump(e.value, file));
  CHECK(std::fflush(file) == 0 && std::fseek(file, 0, SEEK_SET) == 0);
  OK(ppl_Linear_Expression_ascii_load(restored.value, file));
  CHECK(to_const(restored.value)->is_equal_to(2 * A + 3));
  CHECK(std::fclose(file) == 0);
}

/*! @verifies PPL-SPEC-001516
    @verifies PPL-SPEC-001523
    @verifies PPL-SPEC-001524
    @verifies PPL-SPEC-001525
*/
void
scalar_values() {
  const Variable A(0), B(1);
  auto c = coefficient(-7);
  HANDLE(Coefficient, copy);
  OK(ppl_new_Coefficient_from_Coefficient(&copy.value, c.value));
  CHECK(integer(copy.value) == -7);
  auto three = coefficient(3);
  OK(ppl_assign_Coefficient_from_Coefficient(c.value, three.value));
  CHECK(integer(c.value) == 3 && integer(copy.value) == -7);
  CHECK(ppl_Coefficient_OK(c.value) > 0);
  CHECK((ppl_Coefficient_is_bounded() != 0) ==
        std::numeric_limits<Coefficient>::is_bounded);
  auto e = expression(2 * A - 3 * B + 5);
  HANDLE(Linear_Expression, copy_e);
  OK(
    ppl_new_Linear_Expression_from_Linear_Expression(&copy_e.value, e.value));
  ppl_dimension_type dimension;
  OK(ppl_Linear_Expression_space_dimension(e.value, &dimension));
  CHECK(dimension == 2 && ppl_Linear_Expression_OK(e.value) > 0);
  OK(ppl_Linear_Expression_coefficient(e.value, 1, c.value));
  CHECK(integer(c.value) == -3);
  OK(ppl_Linear_Expression_inhomogeneous_term(e.value, c.value));
  CHECK(integer(c.value) == 5);
  CHECK(ppl_Linear_Expression_is_zero(e.value) == 0);
  CHECK(ppl_Linear_Expression_all_homogeneous_terms_are_zero(e.value) == 0);
  OK(ppl_Linear_Expression_add_to_coefficient(e.value, 0, three.value));
  OK(ppl_Linear_Expression_add_to_inhomogeneous(e.value, three.value));
  CHECK(to_const(e.value)->is_equal_to(5 * A - 3 * B + 8));
  CHECK(to_const(copy_e.value)->is_equal_to(2 * A - 3 * B + 5));
  OK(ppl_subtract_Linear_Expression_from_Linear_Expression(e.value,
                                                           copy_e.value));
  Linear_Expression difference(3 * A + 3);
  difference.set_space_dimension(2);
  CHECK(to_const(e.value)->is_equal_to(difference));
  OK(ppl_add_Linear_Expression_to_Linear_Expression(e.value, copy_e.value));
  OK(ppl_multiply_Linear_Expression_by_Coefficient(e.value, three.value));
  CHECK(to_const(e.value)->is_equal_to(15 * A - 9 * B + 24));
  notifications = 0;
  ppl_Constraint_t invalid = nullptr;
  CHECK(ppl_new_Constraint(&invalid, e.value,
                           static_cast<ppl_enum_Constraint_Type>(5)) ==
        PPL_ERROR_INVALID_ARGUMENT);
  CHECK(invalid == nullptr);
  CHECK(notifications == 1 && notified == PPL_ERROR_INVALID_ARGUMENT);
}

/*! @verifies PPL-SPEC-001526
    @verifies PPL-SPEC-001527
    @verifies PPL-SPEC-001528
    @verifies PPL-SPEC-001529
    @verifies PPL-SPEC-001530
    @verifies PPL-SPEC-001531
    @verifies PPL-SPEC-001532
    @verifies PPL-SPEC-001533
*/
void
descriptors() {
  const Variable A(0), B(1);
  auto e = expression(2 * A + 4 * B + 6);
  auto divisor = coefficient(3);
  HANDLE(Coefficient, got);
  OK(ppl_new_Coefficient(&got.value));
  HANDLE(Constraint, c);
  OK(ppl_new_Constraint(&c.value, e.value,
                        PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL));
  CHECK(to_const(c.value)->is_equivalent_to(2 * A + 4 * B + 6 >= 0));
  CHECK(ppl_Constraint_type(c.value) == PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  OK(ppl_Constraint_coefficient(c.value, 0, got.value));
  CHECK(integer(got.value) == to_const(c.value)->coefficient(A));
  OK(ppl_Constraint_inhomogeneous_term(c.value, got.value));
  CHECK(integer(got.value) == to_const(c.value)->inhomogeneous_term());
  CHECK(ppl_Constraint_OK(c.value) > 0);
  HANDLE(Congruence, q);
  OK(ppl_new_Congruence(&q.value, e.value, divisor.value));
  CHECK(*to_const(q.value) == ((2 * A + 4 * B + 6 %= 0) / 3));
  OK(ppl_Congruence_modulus(q.value, got.value));
  CHECK(integer(got.value) == to_const(q.value)->modulus());
  OK(ppl_Congruence_coefficient(q.value, 1, got.value));
  CHECK(integer(got.value) == to_const(q.value)->coefficient(B));
  OK(ppl_Congruence_inhomogeneous_term(q.value, got.value));
  CHECK(integer(got.value) == to_const(q.value)->inhomogeneous_term());
  CHECK(ppl_Congruence_OK(q.value) > 0);
  auto coordinates = expression(2 * A + 4 * B);
  HANDLE(Generator, g);
  OK(ppl_new_Generator(&g.value, coordinates.value, PPL_GENERATOR_TYPE_POINT,
                       divisor.value));
  CHECK(to_const(g.value)->is_equivalent_to(point(2 * A + 4 * B, 3)));
  CHECK(ppl_Generator_type(g.value) == PPL_GENERATOR_TYPE_POINT);
  OK(ppl_Generator_divisor(g.value, got.value));
  CHECK(integer(got.value) == 3);
  OK(ppl_Generator_coefficient(g.value, 1, got.value));
  CHECK(integer(got.value) == 4);
  CHECK(ppl_Generator_OK(g.value) > 0);
  HANDLE(Grid_Generator, gg);
  OK(ppl_new_Grid_Generator(&gg.value, coordinates.value,
                            PPL_GRID_GENERATOR_TYPE_PARAMETER,
                            divisor.value));
  CHECK(to_const(gg.value)->is_equivalent_to(parameter(2 * A + 4 * B, 3)));
  CHECK(ppl_Grid_Generator_type(gg.value) ==
        PPL_GRID_GENERATOR_TYPE_PARAMETER);
  OK(ppl_Grid_Generator_divisor(gg.value, got.value));
  CHECK(integer(got.value) == 3);
  OK(ppl_Grid_Generator_coefficient(gg.value, 0, got.value));
  CHECK(integer(got.value) == 2);
  CHECK(ppl_Grid_Generator_OK(gg.value) > 0);
}

#define SYSTEM_TEST(T, make_element)                                         \
  do {                                                                       \
    HANDLE(T, element);                                                      \
    make_element;                                                            \
    HANDLE(T##_System, system);                                              \
    OK(ppl_new_##T##_System_from_##T(&system.value, element.value));         \
    HANDLE(T##_System, copy);                                                \
    OK(ppl_new_##T##_System_from_##T##_System(&copy.value, system.value));   \
    CHECK(ppl_##T##_System_empty(copy.value) == 0);                          \
    CHECK(ppl_##T##_System_OK(copy.value) > 0);                              \
    HANDLE(T##_System_const_iterator, i);                                    \
    HANDLE(T##_System_const_iterator, end);                                  \
    OK(ppl_new_##T##_System_const_iterator(&i.value));                       \
    OK(ppl_new_##T##_System_const_iterator(&end.value));                     \
    OK(ppl_##T##_System_begin(copy.value, i.value));                         \
    OK(ppl_##T##_System_end(copy.value, end.value));                         \
    CHECK(ppl_##T##_System_const_iterator_equal_test(i.value, end.value) ==  \
          0);                                                                \
    ppl_const_##T##_t borrowed = nullptr;                                    \
    OK(ppl_##T##_System_const_iterator_dereference(i.value, &borrowed));     \
    CHECK(borrowed != nullptr && ppl_##T##_OK(borrowed) > 0);                \
    HANDLE(T##_System_const_iterator, copied_i);                             \
    OK(ppl_new_##T##_System_const_iterator_from_##T##_System_const_iterator( \
      &copied_i.value, i.value));                                            \
    CHECK(ppl_##T##_System_const_iterator_equal_test(i.value,                \
                                                     copied_i.value) > 0);   \
    OK(ppl_##T##_System_const_iterator_increment(i.value));                  \
    CHECK(ppl_##T##_System_const_iterator_equal_test(i.value, end.value) >   \
          0);                                                                \
    OK(ppl_##T##_System_clear(system.value));                                \
    CHECK(ppl_##T##_System_empty(system.value) > 0);                         \
    CHECK(ppl_##T##_System_empty(copy.value) == 0);                          \
    OK(ppl_##T##_System_insert_##T(system.value, element.value));            \
    CHECK(ppl_##T##_System_empty(system.value) == 0);                        \
  } while (false)

/*! @verifies PPL-SPEC-001534
    @verifies PPL-SPEC-001535
    @verifies PPL-SPEC-001536
    @verifies PPL-SPEC-001537
    @verifies PPL-SPEC-001538
*/
void
systems() {
  const Variable A(0);
  auto e = expression(A + 1);
  auto d = coefficient(3);
  SYSTEM_TEST(Constraint,
              OK(ppl_new_Constraint(&element.value, e.value,
                                    PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL)));
  SYSTEM_TEST(Congruence,
              OK(ppl_new_Congruence(&element.value, e.value, d.value)));
  auto coordinates = expression(A);
  SYSTEM_TEST(Generator,
              OK(ppl_new_Generator(&element.value, coordinates.value,
                                   PPL_GENERATOR_TYPE_POINT, d.value)));
  SYSTEM_TEST(Grid_Generator, OK(ppl_new_Grid_Generator(
                                &element.value, coordinates.value,
                                PPL_GRID_GENERATOR_TYPE_POINT, d.value)));
}

/*! @verifies PPL-SPEC-001539
    @verifies PPL-SPEC-001540
    @verifies PPL-SPEC-001541
    @verifies PPL-SPEC-001542
    @verifies PPL-SPEC-001543
*/
void
mixed_integer() {
  const Variable A(0);
  auto objective = expression(5 * A + 2);
  auto low = expression(A), high = expression(3 - A);
  HANDLE(Constraint, lower);
  HANDLE(Constraint, upper);
  OK(ppl_new_Constraint(&lower.value, low.value,
                        PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL));
  OK(ppl_new_Constraint(&upper.value, high.value,
                        PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL));
  HANDLE(Constraint_System, constraints);
  OK(ppl_new_Constraint_System(&constraints.value));
  OK(ppl_Constraint_System_insert_Constraint(constraints.value, lower.value));
  OK(ppl_Constraint_System_insert_Constraint(constraints.value, upper.value));
  HANDLE(MIP_Problem, problem);
  HANDLE(MIP_Problem, copy);
  OK(ppl_new_MIP_Problem(&problem.value, 1, constraints.value,
                         objective.value,
                         PPL_OPTIMIZATION_MODE_MAXIMIZATION));
  ppl_dimension_type index = 0, count;
  OK(ppl_MIP_Problem_add_to_integer_space_dimensions(problem.value, &index,
                                                     1));
  OK(ppl_new_MIP_Problem_from_MIP_Problem(&copy.value, problem.value));
  OK(ppl_MIP_Problem_space_dimension(copy.value, &count));
  CHECK(count == 1);
  OK(ppl_MIP_Problem_number_of_constraints(copy.value, &count));
  CHECK(count == 2);
  OK(ppl_MIP_Problem_number_of_integer_space_dimensions(copy.value, &count));
  CHECK(count == 1);
  index = not_a_dimension();
  OK(ppl_MIP_Problem_integer_space_dimensions(copy.value, &index));
  CHECK(index == 0);
  ppl_const_Constraint_t borrowed;
  OK(ppl_MIP_Problem_constraint_at_index(copy.value, 0, &borrowed));
  CHECK(to_const(borrowed)->is_equivalent_to(A >= 0));
  ppl_const_Linear_Expression_t borrowed_objective;
  OK(ppl_MIP_Problem_objective_function(copy.value, &borrowed_objective));
  CHECK(to_const(borrowed_objective)->is_equal_to(5 * A + 2));
  CHECK(ppl_MIP_Problem_optimization_mode(copy.value) ==
        PPL_OPTIMIZATION_MODE_MAXIMIZATION);
  CHECK(ppl_MIP_Problem_is_satisfiable(copy.value) > 0);
  CHECK(ppl_MIP_Problem_solve(copy.value) ==
        PPL_MIP_PROBLEM_STATUS_OPTIMIZED);
  auto numerator = coefficient(0), denominator = coefficient(0);
  OK(ppl_MIP_Problem_optimal_value(copy.value, numerator.value,
                                   denominator.value));
  CHECK(integer(numerator.value) == 17 && integer(denominator.value) == 1);
  ppl_const_Generator_t point_handle;
  OK(ppl_MIP_Problem_optimizing_point(copy.value, &point_handle));
  CHECK(to_const(point_handle)->is_equivalent_to(point(3 * A)));
  OK(ppl_MIP_Problem_evaluate_objective_function(
    copy.value, point_handle, numerator.value, denominator.value));
  CHECK(integer(numerator.value) == 17 && integer(denominator.value) == 1);
  OK(ppl_MIP_Problem_set_optimization_mode(
    problem.value, PPL_OPTIMIZATION_MODE_MINIMIZATION));
  CHECK(ppl_MIP_Problem_solve(problem.value) ==
        PPL_MIP_PROBLEM_STATUS_OPTIMIZED);
  OK(ppl_MIP_Problem_optimal_value(problem.value, numerator.value,
                                   denominator.value));
  CHECK(integer(numerator.value) == 2 && integer(denominator.value) == 1);
  CHECK(ppl_MIP_Problem_OK(copy.value) > 0);
  size_t total, external;
  OK(ppl_MIP_Problem_total_memory_in_bytes(copy.value, &total));
  OK(ppl_MIP_Problem_external_memory_in_bytes(copy.value, &external));
  CHECK(total >= external);
  int control = ppl_MIP_Problem_get_control_parameter(
    copy.value, PPL_MIP_PROBLEM_CONTROL_PARAMETER_NAME_PRICING);
  CHECK(control >= 0);
  OK(ppl_MIP_Problem_set_control_parameter(copy.value, control));
  OK(ppl_MIP_Problem_clear(copy.value));
  OK(ppl_MIP_Problem_space_dimension(copy.value, &count));
  CHECK(count == 0);
  OK(ppl_assign_MIP_Problem_from_MIP_Problem(copy.value, problem.value));
  OK(ppl_MIP_Problem_space_dimension(copy.value, &count));
  CHECK(count == 1);
}

/*! @verifies PPL-SPEC-001542 Checks unbounded and infeasible stored problems. */
void
mip_nonoptimal_outcomes() {
  const Variable x(0);
  HANDLE(MIP_Problem, problem);
  OK(ppl_new_MIP_Problem_from_space_dimension(&problem.value, 1));
  ppl_dimension_type integer_dimension = 0;
  OK(ppl_MIP_Problem_add_to_integer_space_dimensions(
    problem.value, &integer_dimension, 1));
  auto objective = expression(x);
  OK(ppl_MIP_Problem_set_objective_function(problem.value, objective.value));
  OK(ppl_MIP_Problem_set_optimization_mode(
    problem.value, PPL_OPTIMIZATION_MODE_MAXIMIZATION));

  HANDLE(Constraint, lower);
  OK(ppl_new_Constraint(&lower.value, objective.value,
                        PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL));
  OK(ppl_MIP_Problem_add_constraint(problem.value, lower.value));
  CHECK(ppl_MIP_Problem_solve(problem.value) ==
        PPL_MIP_PROBLEM_STATUS_UNBOUNDED);
  CHECK(ppl_MIP_Problem_is_satisfiable(problem.value) == 1);
  ppl_const_Generator_t feasible;
  OK(ppl_MIP_Problem_feasible_point(problem.value, &feasible));
  const Generator& witness = *to_const(feasible);
  CHECK(witness.is_point());
  CHECK(witness.coefficient(x) >= 0);
  CHECK(witness.coefficient(x) % witness.divisor() == 0);

  const Generator sentinel = point(2 * x);
  const ppl_const_Generator_t unchanged = to_const(&sentinel);
  ppl_const_Generator_t result = unchanged;
  CHECK(ppl_MIP_Problem_optimizing_point(problem.value, &result) ==
        PPL_ERROR_DOMAIN_ERROR);
  CHECK(result == unchanged);

  // The remaining real solution, x = 1/2, violates integrality.
  auto half = expression(2 * x - 1);
  HANDLE(Constraint, equality);
  OK(ppl_new_Constraint(&equality.value, half.value,
                        PPL_CONSTRAINT_TYPE_EQUAL));
  OK(ppl_MIP_Problem_add_constraint(problem.value, equality.value));
  CHECK(ppl_MIP_Problem_solve(problem.value) ==
        PPL_MIP_PROBLEM_STATUS_UNFEASIBLE);
  CHECK(ppl_MIP_Problem_is_satisfiable(problem.value) == 0);
  CHECK(ppl_MIP_Problem_feasible_point(problem.value, &result) ==
        PPL_ERROR_DOMAIN_ERROR);
  CHECK(result == unchanged);
}

/* @verifies PPL-SPEC-001549
   @verifies PPL-SPEC-001550 */
mpz_class
evaluate(ppl_const_Linear_Expression_t e,
         const std::vector<mpz_class>& values) {
  auto c = coefficient(0);
  OK(ppl_Linear_Expression_inhomogeneous_term(e, c.value));
  mpz_class result = integer(c.value);
  ppl_dimension_type dimension;
  OK(ppl_Linear_Expression_space_dimension(e, &dimension));
  CHECK(dimension <= values.size());
  for (ppl_dimension_type i = 0; i < dimension; ++i) {
    OK(ppl_Linear_Expression_coefficient(e, i, c.value));
    result += integer(c.value) * values[i];
  }
  return result;
}

/*! @verifies PPL-SPEC-001549
    @verifies PPL-SPEC-001550
    @verifies PPL-SPEC-001551
*/
mpz_class
evaluate_tree(ppl_const_PIP_Tree_Node_t node, std::vector<mpz_class> values) {
  CHECK(node && ppl_PIP_Tree_Node_OK(node) > 0);
  HANDLE(Artificial_Parameter_Sequence_const_iterator, i);
  HANDLE(Artificial_Parameter_Sequence_const_iterator, end);
  OK(ppl_new_Artificial_Parameter_Sequence_const_iterator(&i.value));
  OK(ppl_new_Artificial_Parameter_Sequence_const_iterator(&end.value));
  OK(ppl_PIP_Tree_Node_begin(node, i.value));
  OK(ppl_PIP_Tree_Node_end(node, end.value));
  ppl_dimension_type count;
  OK(ppl_PIP_Tree_Node_number_of_artificials(node, &count));
  unsigned traversed = 0;
  while (!ppl_Artificial_Parameter_Sequence_const_iterator_equal_test(
    i.value, end.value)) {
    ppl_const_Artificial_Parameter_t ap = nullptr;
    OK(ppl_Artificial_Parameter_Sequence_const_iterator_dereference(i.value,
                                                                    &ap));
    CHECK(ap);
    HANDLE(Artificial_Parameter_Sequence_const_iterator, copied_i);
    OK(
      ppl_new_Artificial_Parameter_Sequence_const_iterator_from_Artificial_Parameter_Sequence_const_iterator(
        &copied_i.value, i.value));
    CHECK(ppl_Artificial_Parameter_Sequence_const_iterator_equal_test(
            i.value, copied_i.value) > 0);
    auto numerator = expression(Linear_Expression(0));
    OK(ppl_Artificial_Parameter_get_Linear_Expression(ap, numerator.value));
    CHECK(to_const(numerator.value)->is_equal_to(*to_const(ap)));
    auto den = coefficient(0), c = coefficient(0);
    OK(ppl_Artificial_Parameter_denominator(ap, den.value));
    CHECK(integer(den.value) > 0);
    OK(ppl_Artificial_Parameter_inhomogeneous_term(ap, c.value));
    CHECK(integer(c.value) ==
          to_const(numerator.value)->inhomogeneous_term());
    for (dimension_type j = 0;
         j < to_const(numerator.value)->space_dimension(); ++j) {
      OK(ppl_Artificial_Parameter_coefficient(ap, j, c.value));
      CHECK(integer(c.value) ==
            to_const(numerator.value)->coefficient(Variable(j)));
    }
    mpz_class quotient, num = evaluate(numerator.value, values);
    mpz_class denominator = integer(den.value);
    mpz_fdiv_q(quotient.get_mpz_t(), num.get_mpz_t(),
               denominator.get_mpz_t());
    values.push_back(quotient);
    OK(ppl_Artificial_Parameter_Sequence_const_iterator_increment(i.value));
    ++traversed;
  }
  CHECK(traversed == count);
  ppl_const_Constraint_System_t guards;
  OK(ppl_PIP_Tree_Node_get_constraints(node, &guards));
  bool admitted = true;
  for (const auto& guard : *to_const(guards)) {
    mpz_class value;
    assign_r(value, guard.inhomogeneous_term(), ROUND_NOT_NEEDED);
    for (dimension_type j = 0; j < guard.space_dimension(); ++j) {
      mpz_class coefficient;
      assign_r(coefficient, guard.coefficient(Variable(j)), ROUND_NOT_NEEDED);
      value += coefficient * values[j];
    }
    admitted = admitted && (guard.is_equality()            ? value == 0
                            : guard.is_strict_inequality() ? value > 0
                                                           : value >= 0);
  }
  ppl_const_PIP_Decision_Node_t decision = nullptr;
  ppl_const_PIP_Solution_Node_t solution = nullptr;
  OK(ppl_PIP_Tree_Node_as_decision(node, &decision));
  OK(ppl_PIP_Tree_Node_as_solution(node, &solution));
  CHECK((decision != nullptr) != (solution != nullptr));
  if (decision) {
    CHECK(ppl_PIP_Decision_Node_OK(decision) > 0);
    ppl_const_PIP_Tree_Node_t child = nullptr;
    OK(ppl_PIP_Decision_Node_get_child_node(decision, admitted, &child));
    return evaluate_tree(child, std::move(values));
  }
  CHECK(admitted && ppl_PIP_Solution_Node_OK(solution) > 0);
  ppl_const_Linear_Expression_t result = nullptr;
  OK(ppl_PIP_Solution_Node_get_parametric_values(solution, 0, &result));
  CHECK(result);
  return evaluate(result, values);
}

/*! @verifies PPL-SPEC-001544
    @verifies PPL-SPEC-001545
    @verifies PPL-SPEC-001546
    @verifies PPL-SPEC-001547
    @verifies PPL-SPEC-001548
    @verifies PPL-SPEC-001550
*/
void
parametric_integer() {
  const Variable A(0), P(1);
  auto lhs = expression(2 * A - P);
  HANDLE(Constraint, constraint);
  OK(ppl_new_Constraint(&constraint.value, lhs.value,
                        PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL));
  HANDLE(Constraint_System, constraints);
  OK(ppl_new_Constraint_System(&constraints.value));
  OK(ppl_Constraint_System_insert_Constraint(constraints.value,
                                             constraint.value));
  HANDLE(PIP_Problem, problem);
  HANDLE(PIP_Problem, copy);
  OK(ppl_new_PIP_Problem_from_space_dimension(&problem.value, 2));
  ppl_dimension_type parameter = 1, count;
  OK(ppl_PIP_Problem_add_to_parameter_space_dimensions(problem.value,
                                                       &parameter, 1));
  OK(ppl_PIP_Problem_add_constraints(problem.value, constraints.value));
  OK(ppl_new_PIP_Problem_from_PIP_Problem(&copy.value, problem.value));
  OK(ppl_PIP_Problem_space_dimension(copy.value, &count));
  CHECK(count == 2);
  OK(
    ppl_PIP_Problem_number_of_parameter_space_dimensions(copy.value, &count));
  CHECK(count == 1);
  parameter = not_a_dimension();
  OK(ppl_PIP_Problem_parameter_space_dimensions(copy.value, &parameter));
  CHECK(parameter == 1);
  OK(ppl_PIP_Problem_number_of_constraints(copy.value, &count));
  CHECK(count == 1);
  ppl_const_Constraint_t borrowed;
  OK(ppl_PIP_Problem_constraint_at_index(copy.value, 0, &borrowed));
  CHECK(to_const(borrowed)->is_equivalent_to(2 * A >= P));
  CHECK(ppl_PIP_Problem_is_satisfiable(copy.value) > 0);
  CHECK(ppl_PIP_Problem_solve(copy.value) ==
        PPL_PIP_PROBLEM_STATUS_OPTIMIZED);
  ppl_const_PIP_Tree_Node_t tree = nullptr;
  OK(ppl_PIP_Problem_solution(copy.value, &tree));
  CHECK(tree);
  for (unsigned p = 0; p != 12; ++p) {
    CHECK(evaluate_tree(tree, {mpz_class(0), mpz_class(p)}) == (p + 1) / 2);
  }
  auto retained = expression(Linear_Expression(0));
  Linear_Expression saved_numerator;
  {
    ppl_dimension_type artificials;
    OK(ppl_PIP_Tree_Node_number_of_artificials(tree, &artificials));
    CHECK(artificials > 0);
    HANDLE(Artificial_Parameter_Sequence_const_iterator, first);
    OK(ppl_new_Artificial_Parameter_Sequence_const_iterator(&first.value));
    OK(ppl_PIP_Tree_Node_begin(tree, first.value));
    ppl_const_Artificial_Parameter_t ap = nullptr;
    OK(ppl_Artificial_Parameter_Sequence_const_iterator_dereference(
      first.value, &ap));
    saved_numerator = *to_const(ap);
    OK(ppl_Artificial_Parameter_get_Linear_Expression(ap, retained.value));
  }
  size_t total, external;
  OK(ppl_PIP_Problem_total_memory_in_bytes(copy.value, &total));
  OK(ppl_PIP_Problem_external_memory_in_bytes(copy.value, &external));
  CHECK(total >= external);
  CHECK(ppl_PIP_Problem_OK(copy.value) > 0);
  const int control = ppl_PIP_Problem_get_control_parameter(
    copy.value, PPL_PIP_PROBLEM_CONTROL_PARAMETER_NAME_CUTTING_STRATEGY);
  CHECK(control >= 0);
  OK(ppl_PIP_Problem_set_control_parameter(copy.value, control));
  OK(ppl_PIP_Problem_add_space_dimensions_and_embed(copy.value, 0, 1));
  OK(ppl_PIP_Problem_set_big_parameter_dimension(copy.value, 2));
  OK(ppl_PIP_Problem_get_big_parameter_dimension(copy.value, &parameter));
  CHECK(parameter == 2);
  OK(ppl_PIP_Problem_clear(problem.value));
  OK(ppl_PIP_Problem_space_dimension(problem.value, &count));
  CHECK(count == 0);
  OK(ppl_assign_PIP_Problem_from_PIP_Problem(problem.value, copy.value));
  OK(ppl_PIP_Problem_space_dimension(problem.value, &count));
  CHECK(count == 3);
  OK(ppl_delete_PIP_Problem(std::exchange(copy.value, nullptr)));
  CHECK(to_const(retained.value)->is_equal_to(saved_numerator));
}

// A singleton with small integral coordinates is represented exactly in every
// selected domain, independently of coefficient rounding or complexity mode.
/* @verifies PPL-SPEC-001554 */
template <typename Target, typename Source, typename Create, typename Equal,
          typename Delete>
void
check_conversion(Target expected, Source source, Create create, Equal equal,
                 Delete destroy) {
  Target result = nullptr;
  OK(create(&result, source));
  CHECK(equal(result, expected) > 0);
  OK(destroy(result));
}

/* @verifies PPL-SPEC-001554 */
template <typename Target, typename Source, typename Create, typename Equal,
          typename Delete>
void
check_complexity_conversion(Target expected, Source source, Create create,
                            Equal equal, Delete destroy) {
  for (int complexity :
       {PPL_COMPLEXITY_CLASS_POLYNOMIAL, PPL_COMPLEXITY_CLASS_SIMPLEX,
        PPL_COMPLEXITY_CLASS_ANY}) {
    Target result = nullptr;
    OK(create(&result, source, complexity));
    CHECK(equal(result, expected) > 0);
    OK(destroy(result));
  }
  for (int complexity : {-1, 3, 99}) {
    Target result = expected;
    CHECK(create(&result, source, complexity) == PPL_ERROR_INVALID_ARGUMENT);
    CHECK(result == expected);
    CHECK(equal(result, expected) > 0);
  }
}

#define CONVERT(T, target, source, create)                                   \
  check_conversion(target.value, source.value, create, ppl_##T##_equals_##T, \
                   ppl_delete_##T)
#define CONVERT_WITH_COMPLEXITY(T, target, source, create)                   \
  check_complexity_conversion(target.value, source.value, create,            \
                              ppl_##T##_equals_##T, ppl_delete_##T)

/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001565
*/
void
conversion_matrix() {
  const Variable A(0), B(1);
  HANDLE(Constraint_System, singleton);
  OK(ppl_new_Constraint_System(&singleton.value));
  for (const Linear_Expression& coordinate : {A - 1, B - 2}) {
    auto e = expression(coordinate);
    HANDLE(Constraint, c);
    OK(ppl_new_Constraint(&c.value, e.value, PPL_CONSTRAINT_TYPE_EQUAL));
    OK(ppl_Constraint_System_insert_Constraint(singleton.value, c.value));
  }
#ifdef PPL_TEST_Polyhedron
  HANDLE(Polyhedron, c_polyhedron);
  OK(ppl_new_C_Polyhedron_from_Constraint_System(&c_polyhedron.value,
                                                 singleton.value));
#endif
#ifdef PPL_TEST_Polyhedron
  HANDLE(Polyhedron, nnc_polyhedron);
  OK(ppl_new_NNC_Polyhedron_from_Constraint_System(&nnc_polyhedron.value,
                                                   singleton.value));
#endif
#ifdef PPL_TEST_Grid
  HANDLE(Grid, grid);
  OK(ppl_new_Grid_from_Constraint_System(&grid.value, singleton.value));
#endif
#ifdef PPL_TEST_Rational_Box
  HANDLE(Rational_Box, rational_box);
  OK(ppl_new_Rational_Box_from_Constraint_System(&rational_box.value,
                                                 singleton.value));
#endif
#ifdef PPL_TEST_Double_Box
  HANDLE(Double_Box, double_box);
  OK(ppl_new_Double_Box_from_Constraint_System(&double_box.value,
                                               singleton.value));
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  HANDLE(BD_Shape_mpz_class, bd_shape_mpz_class);
  OK(ppl_new_BD_Shape_mpz_class_from_Constraint_System(
    &bd_shape_mpz_class.value, singleton.value));
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  HANDLE(BD_Shape_mpq_class, bd_shape_mpq_class);
  OK(ppl_new_BD_Shape_mpq_class_from_Constraint_System(
    &bd_shape_mpq_class.value, singleton.value));
#endif
#ifdef PPL_TEST_BD_Shape_double
  HANDLE(BD_Shape_double, bd_shape_double);
  OK(ppl_new_BD_Shape_double_from_Constraint_System(&bd_shape_double.value,
                                                    singleton.value));
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  HANDLE(Octagonal_Shape_mpz_class, octagonal_shape_mpz_class);
  OK(ppl_new_Octagonal_Shape_mpz_class_from_Constraint_System(
    &octagonal_shape_mpz_class.value, singleton.value));
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  HANDLE(Octagonal_Shape_mpq_class, octagonal_shape_mpq_class);
  OK(ppl_new_Octagonal_Shape_mpq_class_from_Constraint_System(
    &octagonal_shape_mpq_class.value, singleton.value));
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  HANDLE(Octagonal_Shape_double, octagonal_shape_double);
  OK(ppl_new_Octagonal_Shape_double_from_Constraint_System(
    &octagonal_shape_double.value, singleton.value));
#endif
#ifdef PPL_TEST_Constraints_Product_C_Polyhedron_Grid
  HANDLE(Constraints_Product_C_Polyhedron_Grid,
         constraints_product_c_polyhedron_grid);
  OK(ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Constraint_System(
    &constraints_product_c_polyhedron_grid.value, singleton.value));
#endif
#ifdef PPL_TEST_Pointset_Powerset_C_Polyhedron
  HANDLE(Pointset_Powerset_C_Polyhedron, pointset_powerset_c_polyhedron);
  OK(ppl_new_Pointset_Powerset_C_Polyhedron_from_Constraint_System(
    &pointset_powerset_c_polyhedron.value, singleton.value));
#endif
#ifdef PPL_TEST_Pointset_Powerset_NNC_Polyhedron
  HANDLE(Pointset_Powerset_NNC_Polyhedron, pointset_powerset_nnc_polyhedron);
  OK(ppl_new_Pointset_Powerset_NNC_Polyhedron_from_Constraint_System(
    &pointset_powerset_nnc_polyhedron.value, singleton.value));
#endif
#ifdef PPL_TEST_Polyhedron
#ifdef PPL_TEST_Polyhedron
  CONVERT(Polyhedron, c_polyhedron, c_polyhedron,
          ppl_new_C_Polyhedron_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, c_polyhedron, c_polyhedron,
    ppl_new_C_Polyhedron_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Polyhedron
  CONVERT(Polyhedron, c_polyhedron, nnc_polyhedron,
          ppl_new_C_Polyhedron_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, c_polyhedron, nnc_polyhedron,
    ppl_new_C_Polyhedron_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Grid
  CONVERT(Polyhedron, c_polyhedron, grid, ppl_new_C_Polyhedron_from_Grid);
  CONVERT_WITH_COMPLEXITY(Polyhedron, c_polyhedron, grid,
                          ppl_new_C_Polyhedron_from_Grid_with_complexity);
#endif
#ifdef PPL_TEST_Rational_Box
  CONVERT(Polyhedron, c_polyhedron, rational_box,
          ppl_new_C_Polyhedron_from_Rational_Box);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, c_polyhedron, rational_box,
    ppl_new_C_Polyhedron_from_Rational_Box_with_complexity);
#endif
#ifdef PPL_TEST_Double_Box
  CONVERT(Polyhedron, c_polyhedron, double_box,
          ppl_new_C_Polyhedron_from_Double_Box);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, c_polyhedron, double_box,
    ppl_new_C_Polyhedron_from_Double_Box_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CONVERT(Polyhedron, c_polyhedron, bd_shape_mpz_class,
          ppl_new_C_Polyhedron_from_BD_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, c_polyhedron, bd_shape_mpz_class,
    ppl_new_C_Polyhedron_from_BD_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CONVERT(Polyhedron, c_polyhedron, bd_shape_mpq_class,
          ppl_new_C_Polyhedron_from_BD_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, c_polyhedron, bd_shape_mpq_class,
    ppl_new_C_Polyhedron_from_BD_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CONVERT(Polyhedron, c_polyhedron, bd_shape_double,
          ppl_new_C_Polyhedron_from_BD_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, c_polyhedron, bd_shape_double,
    ppl_new_C_Polyhedron_from_BD_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CONVERT(Polyhedron, c_polyhedron, octagonal_shape_mpz_class,
          ppl_new_C_Polyhedron_from_Octagonal_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, c_polyhedron, octagonal_shape_mpz_class,
    ppl_new_C_Polyhedron_from_Octagonal_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CONVERT(Polyhedron, c_polyhedron, octagonal_shape_mpq_class,
          ppl_new_C_Polyhedron_from_Octagonal_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, c_polyhedron, octagonal_shape_mpq_class,
    ppl_new_C_Polyhedron_from_Octagonal_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CONVERT(Polyhedron, c_polyhedron, octagonal_shape_double,
          ppl_new_C_Polyhedron_from_Octagonal_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, c_polyhedron, octagonal_shape_double,
    ppl_new_C_Polyhedron_from_Octagonal_Shape_double_with_complexity);
#endif
#endif
#ifdef PPL_TEST_Polyhedron
#ifdef PPL_TEST_Polyhedron
  CONVERT(Polyhedron, nnc_polyhedron, c_polyhedron,
          ppl_new_NNC_Polyhedron_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, nnc_polyhedron, c_polyhedron,
    ppl_new_NNC_Polyhedron_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Polyhedron
  CONVERT(Polyhedron, nnc_polyhedron, nnc_polyhedron,
          ppl_new_NNC_Polyhedron_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, nnc_polyhedron, nnc_polyhedron,
    ppl_new_NNC_Polyhedron_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Grid
  CONVERT(Polyhedron, nnc_polyhedron, grid, ppl_new_NNC_Polyhedron_from_Grid);
  CONVERT_WITH_COMPLEXITY(Polyhedron, nnc_polyhedron, grid,
                          ppl_new_NNC_Polyhedron_from_Grid_with_complexity);
#endif
#ifdef PPL_TEST_Rational_Box
  CONVERT(Polyhedron, nnc_polyhedron, rational_box,
          ppl_new_NNC_Polyhedron_from_Rational_Box);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, nnc_polyhedron, rational_box,
    ppl_new_NNC_Polyhedron_from_Rational_Box_with_complexity);
#endif
#ifdef PPL_TEST_Double_Box
  CONVERT(Polyhedron, nnc_polyhedron, double_box,
          ppl_new_NNC_Polyhedron_from_Double_Box);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, nnc_polyhedron, double_box,
    ppl_new_NNC_Polyhedron_from_Double_Box_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CONVERT(Polyhedron, nnc_polyhedron, bd_shape_mpz_class,
          ppl_new_NNC_Polyhedron_from_BD_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, nnc_polyhedron, bd_shape_mpz_class,
    ppl_new_NNC_Polyhedron_from_BD_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CONVERT(Polyhedron, nnc_polyhedron, bd_shape_mpq_class,
          ppl_new_NNC_Polyhedron_from_BD_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, nnc_polyhedron, bd_shape_mpq_class,
    ppl_new_NNC_Polyhedron_from_BD_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CONVERT(Polyhedron, nnc_polyhedron, bd_shape_double,
          ppl_new_NNC_Polyhedron_from_BD_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, nnc_polyhedron, bd_shape_double,
    ppl_new_NNC_Polyhedron_from_BD_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CONVERT(Polyhedron, nnc_polyhedron, octagonal_shape_mpz_class,
          ppl_new_NNC_Polyhedron_from_Octagonal_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, nnc_polyhedron, octagonal_shape_mpz_class,
    ppl_new_NNC_Polyhedron_from_Octagonal_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CONVERT(Polyhedron, nnc_polyhedron, octagonal_shape_mpq_class,
          ppl_new_NNC_Polyhedron_from_Octagonal_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, nnc_polyhedron, octagonal_shape_mpq_class,
    ppl_new_NNC_Polyhedron_from_Octagonal_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CONVERT(Polyhedron, nnc_polyhedron, octagonal_shape_double,
          ppl_new_NNC_Polyhedron_from_Octagonal_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Polyhedron, nnc_polyhedron, octagonal_shape_double,
    ppl_new_NNC_Polyhedron_from_Octagonal_Shape_double_with_complexity);
#endif
#endif
#ifdef PPL_TEST_Grid
#ifdef PPL_TEST_Polyhedron
  CONVERT(Grid, grid, c_polyhedron, ppl_new_Grid_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(Grid, grid, c_polyhedron,
                          ppl_new_Grid_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Polyhedron
  CONVERT(Grid, grid, nnc_polyhedron, ppl_new_Grid_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(Grid, grid, nnc_polyhedron,
                          ppl_new_Grid_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Grid
  CONVERT(Grid, grid, grid, ppl_new_Grid_from_Grid);
  CONVERT_WITH_COMPLEXITY(Grid, grid, grid,
                          ppl_new_Grid_from_Grid_with_complexity);
#endif
#ifdef PPL_TEST_Rational_Box
  CONVERT(Grid, grid, rational_box, ppl_new_Grid_from_Rational_Box);
  CONVERT_WITH_COMPLEXITY(Grid, grid, rational_box,
                          ppl_new_Grid_from_Rational_Box_with_complexity);
#endif
#ifdef PPL_TEST_Double_Box
  CONVERT(Grid, grid, double_box, ppl_new_Grid_from_Double_Box);
  CONVERT_WITH_COMPLEXITY(Grid, grid, double_box,
                          ppl_new_Grid_from_Double_Box_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CONVERT(Grid, grid, bd_shape_mpz_class,
          ppl_new_Grid_from_BD_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Grid, grid, bd_shape_mpz_class,
    ppl_new_Grid_from_BD_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CONVERT(Grid, grid, bd_shape_mpq_class,
          ppl_new_Grid_from_BD_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Grid, grid, bd_shape_mpq_class,
    ppl_new_Grid_from_BD_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CONVERT(Grid, grid, bd_shape_double, ppl_new_Grid_from_BD_Shape_double);
  CONVERT_WITH_COMPLEXITY(Grid, grid, bd_shape_double,
                          ppl_new_Grid_from_BD_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CONVERT(Grid, grid, octagonal_shape_mpz_class,
          ppl_new_Grid_from_Octagonal_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Grid, grid, octagonal_shape_mpz_class,
    ppl_new_Grid_from_Octagonal_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CONVERT(Grid, grid, octagonal_shape_mpq_class,
          ppl_new_Grid_from_Octagonal_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Grid, grid, octagonal_shape_mpq_class,
    ppl_new_Grid_from_Octagonal_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CONVERT(Grid, grid, octagonal_shape_double,
          ppl_new_Grid_from_Octagonal_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Grid, grid, octagonal_shape_double,
    ppl_new_Grid_from_Octagonal_Shape_double_with_complexity);
#endif
#endif
#ifdef PPL_TEST_Rational_Box
#ifdef PPL_TEST_Polyhedron
  CONVERT(Rational_Box, rational_box, c_polyhedron,
          ppl_new_Rational_Box_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Rational_Box, rational_box, c_polyhedron,
    ppl_new_Rational_Box_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Polyhedron
  CONVERT(Rational_Box, rational_box, nnc_polyhedron,
          ppl_new_Rational_Box_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Rational_Box, rational_box, nnc_polyhedron,
    ppl_new_Rational_Box_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Grid
  CONVERT(Rational_Box, rational_box, grid, ppl_new_Rational_Box_from_Grid);
  CONVERT_WITH_COMPLEXITY(Rational_Box, rational_box, grid,
                          ppl_new_Rational_Box_from_Grid_with_complexity);
#endif
#ifdef PPL_TEST_Rational_Box
  CONVERT(Rational_Box, rational_box, rational_box,
          ppl_new_Rational_Box_from_Rational_Box);
  CONVERT_WITH_COMPLEXITY(
    Rational_Box, rational_box, rational_box,
    ppl_new_Rational_Box_from_Rational_Box_with_complexity);
#endif
#ifdef PPL_TEST_Double_Box
  CONVERT(Rational_Box, rational_box, double_box,
          ppl_new_Rational_Box_from_Double_Box);
  CONVERT_WITH_COMPLEXITY(
    Rational_Box, rational_box, double_box,
    ppl_new_Rational_Box_from_Double_Box_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CONVERT(Rational_Box, rational_box, bd_shape_mpz_class,
          ppl_new_Rational_Box_from_BD_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Rational_Box, rational_box, bd_shape_mpz_class,
    ppl_new_Rational_Box_from_BD_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CONVERT(Rational_Box, rational_box, bd_shape_mpq_class,
          ppl_new_Rational_Box_from_BD_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Rational_Box, rational_box, bd_shape_mpq_class,
    ppl_new_Rational_Box_from_BD_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CONVERT(Rational_Box, rational_box, bd_shape_double,
          ppl_new_Rational_Box_from_BD_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Rational_Box, rational_box, bd_shape_double,
    ppl_new_Rational_Box_from_BD_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CONVERT(Rational_Box, rational_box, octagonal_shape_mpz_class,
          ppl_new_Rational_Box_from_Octagonal_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Rational_Box, rational_box, octagonal_shape_mpz_class,
    ppl_new_Rational_Box_from_Octagonal_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CONVERT(Rational_Box, rational_box, octagonal_shape_mpq_class,
          ppl_new_Rational_Box_from_Octagonal_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Rational_Box, rational_box, octagonal_shape_mpq_class,
    ppl_new_Rational_Box_from_Octagonal_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CONVERT(Rational_Box, rational_box, octagonal_shape_double,
          ppl_new_Rational_Box_from_Octagonal_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Rational_Box, rational_box, octagonal_shape_double,
    ppl_new_Rational_Box_from_Octagonal_Shape_double_with_complexity);
#endif
#endif
#ifdef PPL_TEST_Double_Box
#ifdef PPL_TEST_Polyhedron
  CONVERT(Double_Box, double_box, c_polyhedron,
          ppl_new_Double_Box_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Double_Box, double_box, c_polyhedron,
    ppl_new_Double_Box_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Polyhedron
  CONVERT(Double_Box, double_box, nnc_polyhedron,
          ppl_new_Double_Box_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Double_Box, double_box, nnc_polyhedron,
    ppl_new_Double_Box_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Grid
  CONVERT(Double_Box, double_box, grid, ppl_new_Double_Box_from_Grid);
  CONVERT_WITH_COMPLEXITY(Double_Box, double_box, grid,
                          ppl_new_Double_Box_from_Grid_with_complexity);
#endif
#ifdef PPL_TEST_Rational_Box
  CONVERT(Double_Box, double_box, rational_box,
          ppl_new_Double_Box_from_Rational_Box);
  CONVERT_WITH_COMPLEXITY(
    Double_Box, double_box, rational_box,
    ppl_new_Double_Box_from_Rational_Box_with_complexity);
#endif
#ifdef PPL_TEST_Double_Box
  CONVERT(Double_Box, double_box, double_box,
          ppl_new_Double_Box_from_Double_Box);
  CONVERT_WITH_COMPLEXITY(Double_Box, double_box, double_box,
                          ppl_new_Double_Box_from_Double_Box_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CONVERT(Double_Box, double_box, bd_shape_mpz_class,
          ppl_new_Double_Box_from_BD_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Double_Box, double_box, bd_shape_mpz_class,
    ppl_new_Double_Box_from_BD_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CONVERT(Double_Box, double_box, bd_shape_mpq_class,
          ppl_new_Double_Box_from_BD_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Double_Box, double_box, bd_shape_mpq_class,
    ppl_new_Double_Box_from_BD_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CONVERT(Double_Box, double_box, bd_shape_double,
          ppl_new_Double_Box_from_BD_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Double_Box, double_box, bd_shape_double,
    ppl_new_Double_Box_from_BD_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CONVERT(Double_Box, double_box, octagonal_shape_mpz_class,
          ppl_new_Double_Box_from_Octagonal_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Double_Box, double_box, octagonal_shape_mpz_class,
    ppl_new_Double_Box_from_Octagonal_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CONVERT(Double_Box, double_box, octagonal_shape_mpq_class,
          ppl_new_Double_Box_from_Octagonal_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Double_Box, double_box, octagonal_shape_mpq_class,
    ppl_new_Double_Box_from_Octagonal_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CONVERT(Double_Box, double_box, octagonal_shape_double,
          ppl_new_Double_Box_from_Octagonal_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Double_Box, double_box, octagonal_shape_double,
    ppl_new_Double_Box_from_Octagonal_Shape_double_with_complexity);
#endif
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
#ifdef PPL_TEST_Polyhedron
  CONVERT(BD_Shape_mpz_class, bd_shape_mpz_class, c_polyhedron,
          ppl_new_BD_Shape_mpz_class_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpz_class, bd_shape_mpz_class, c_polyhedron,
    ppl_new_BD_Shape_mpz_class_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Polyhedron
  CONVERT(BD_Shape_mpz_class, bd_shape_mpz_class, nnc_polyhedron,
          ppl_new_BD_Shape_mpz_class_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpz_class, bd_shape_mpz_class, nnc_polyhedron,
    ppl_new_BD_Shape_mpz_class_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Grid
  CONVERT(BD_Shape_mpz_class, bd_shape_mpz_class, grid,
          ppl_new_BD_Shape_mpz_class_from_Grid);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpz_class, bd_shape_mpz_class, grid,
    ppl_new_BD_Shape_mpz_class_from_Grid_with_complexity);
#endif
#ifdef PPL_TEST_Rational_Box
  CONVERT(BD_Shape_mpz_class, bd_shape_mpz_class, rational_box,
          ppl_new_BD_Shape_mpz_class_from_Rational_Box);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpz_class, bd_shape_mpz_class, rational_box,
    ppl_new_BD_Shape_mpz_class_from_Rational_Box_with_complexity);
#endif
#ifdef PPL_TEST_Double_Box
  CONVERT(BD_Shape_mpz_class, bd_shape_mpz_class, double_box,
          ppl_new_BD_Shape_mpz_class_from_Double_Box);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpz_class, bd_shape_mpz_class, double_box,
    ppl_new_BD_Shape_mpz_class_from_Double_Box_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CONVERT(BD_Shape_mpz_class, bd_shape_mpz_class, bd_shape_mpz_class,
          ppl_new_BD_Shape_mpz_class_from_BD_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpz_class, bd_shape_mpz_class, bd_shape_mpz_class,
    ppl_new_BD_Shape_mpz_class_from_BD_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CONVERT(BD_Shape_mpz_class, bd_shape_mpz_class, bd_shape_mpq_class,
          ppl_new_BD_Shape_mpz_class_from_BD_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpz_class, bd_shape_mpz_class, bd_shape_mpq_class,
    ppl_new_BD_Shape_mpz_class_from_BD_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CONVERT(BD_Shape_mpz_class, bd_shape_mpz_class, bd_shape_double,
          ppl_new_BD_Shape_mpz_class_from_BD_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpz_class, bd_shape_mpz_class, bd_shape_double,
    ppl_new_BD_Shape_mpz_class_from_BD_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CONVERT(BD_Shape_mpz_class, bd_shape_mpz_class, octagonal_shape_mpz_class,
          ppl_new_BD_Shape_mpz_class_from_Octagonal_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpz_class, bd_shape_mpz_class, octagonal_shape_mpz_class,
    ppl_new_BD_Shape_mpz_class_from_Octagonal_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CONVERT(BD_Shape_mpz_class, bd_shape_mpz_class, octagonal_shape_mpq_class,
          ppl_new_BD_Shape_mpz_class_from_Octagonal_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpz_class, bd_shape_mpz_class, octagonal_shape_mpq_class,
    ppl_new_BD_Shape_mpz_class_from_Octagonal_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CONVERT(BD_Shape_mpz_class, bd_shape_mpz_class, octagonal_shape_double,
          ppl_new_BD_Shape_mpz_class_from_Octagonal_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpz_class, bd_shape_mpz_class, octagonal_shape_double,
    ppl_new_BD_Shape_mpz_class_from_Octagonal_Shape_double_with_complexity);
#endif
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
#ifdef PPL_TEST_Polyhedron
  CONVERT(BD_Shape_mpq_class, bd_shape_mpq_class, c_polyhedron,
          ppl_new_BD_Shape_mpq_class_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpq_class, bd_shape_mpq_class, c_polyhedron,
    ppl_new_BD_Shape_mpq_class_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Polyhedron
  CONVERT(BD_Shape_mpq_class, bd_shape_mpq_class, nnc_polyhedron,
          ppl_new_BD_Shape_mpq_class_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpq_class, bd_shape_mpq_class, nnc_polyhedron,
    ppl_new_BD_Shape_mpq_class_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Grid
  CONVERT(BD_Shape_mpq_class, bd_shape_mpq_class, grid,
          ppl_new_BD_Shape_mpq_class_from_Grid);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpq_class, bd_shape_mpq_class, grid,
    ppl_new_BD_Shape_mpq_class_from_Grid_with_complexity);
#endif
#ifdef PPL_TEST_Rational_Box
  CONVERT(BD_Shape_mpq_class, bd_shape_mpq_class, rational_box,
          ppl_new_BD_Shape_mpq_class_from_Rational_Box);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpq_class, bd_shape_mpq_class, rational_box,
    ppl_new_BD_Shape_mpq_class_from_Rational_Box_with_complexity);
#endif
#ifdef PPL_TEST_Double_Box
  CONVERT(BD_Shape_mpq_class, bd_shape_mpq_class, double_box,
          ppl_new_BD_Shape_mpq_class_from_Double_Box);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpq_class, bd_shape_mpq_class, double_box,
    ppl_new_BD_Shape_mpq_class_from_Double_Box_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CONVERT(BD_Shape_mpq_class, bd_shape_mpq_class, bd_shape_mpz_class,
          ppl_new_BD_Shape_mpq_class_from_BD_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpq_class, bd_shape_mpq_class, bd_shape_mpz_class,
    ppl_new_BD_Shape_mpq_class_from_BD_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CONVERT(BD_Shape_mpq_class, bd_shape_mpq_class, bd_shape_mpq_class,
          ppl_new_BD_Shape_mpq_class_from_BD_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpq_class, bd_shape_mpq_class, bd_shape_mpq_class,
    ppl_new_BD_Shape_mpq_class_from_BD_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CONVERT(BD_Shape_mpq_class, bd_shape_mpq_class, bd_shape_double,
          ppl_new_BD_Shape_mpq_class_from_BD_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpq_class, bd_shape_mpq_class, bd_shape_double,
    ppl_new_BD_Shape_mpq_class_from_BD_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CONVERT(BD_Shape_mpq_class, bd_shape_mpq_class, octagonal_shape_mpz_class,
          ppl_new_BD_Shape_mpq_class_from_Octagonal_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpq_class, bd_shape_mpq_class, octagonal_shape_mpz_class,
    ppl_new_BD_Shape_mpq_class_from_Octagonal_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CONVERT(BD_Shape_mpq_class, bd_shape_mpq_class, octagonal_shape_mpq_class,
          ppl_new_BD_Shape_mpq_class_from_Octagonal_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpq_class, bd_shape_mpq_class, octagonal_shape_mpq_class,
    ppl_new_BD_Shape_mpq_class_from_Octagonal_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CONVERT(BD_Shape_mpq_class, bd_shape_mpq_class, octagonal_shape_double,
          ppl_new_BD_Shape_mpq_class_from_Octagonal_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_mpq_class, bd_shape_mpq_class, octagonal_shape_double,
    ppl_new_BD_Shape_mpq_class_from_Octagonal_Shape_double_with_complexity);
#endif
#endif
#ifdef PPL_TEST_BD_Shape_double
#ifdef PPL_TEST_Polyhedron
  CONVERT(BD_Shape_double, bd_shape_double, c_polyhedron,
          ppl_new_BD_Shape_double_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_double, bd_shape_double, c_polyhedron,
    ppl_new_BD_Shape_double_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Polyhedron
  CONVERT(BD_Shape_double, bd_shape_double, nnc_polyhedron,
          ppl_new_BD_Shape_double_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_double, bd_shape_double, nnc_polyhedron,
    ppl_new_BD_Shape_double_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Grid
  CONVERT(BD_Shape_double, bd_shape_double, grid,
          ppl_new_BD_Shape_double_from_Grid);
  CONVERT_WITH_COMPLEXITY(BD_Shape_double, bd_shape_double, grid,
                          ppl_new_BD_Shape_double_from_Grid_with_complexity);
#endif
#ifdef PPL_TEST_Rational_Box
  CONVERT(BD_Shape_double, bd_shape_double, rational_box,
          ppl_new_BD_Shape_double_from_Rational_Box);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_double, bd_shape_double, rational_box,
    ppl_new_BD_Shape_double_from_Rational_Box_with_complexity);
#endif
#ifdef PPL_TEST_Double_Box
  CONVERT(BD_Shape_double, bd_shape_double, double_box,
          ppl_new_BD_Shape_double_from_Double_Box);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_double, bd_shape_double, double_box,
    ppl_new_BD_Shape_double_from_Double_Box_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CONVERT(BD_Shape_double, bd_shape_double, bd_shape_mpz_class,
          ppl_new_BD_Shape_double_from_BD_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_double, bd_shape_double, bd_shape_mpz_class,
    ppl_new_BD_Shape_double_from_BD_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CONVERT(BD_Shape_double, bd_shape_double, bd_shape_mpq_class,
          ppl_new_BD_Shape_double_from_BD_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_double, bd_shape_double, bd_shape_mpq_class,
    ppl_new_BD_Shape_double_from_BD_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CONVERT(BD_Shape_double, bd_shape_double, bd_shape_double,
          ppl_new_BD_Shape_double_from_BD_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_double, bd_shape_double, bd_shape_double,
    ppl_new_BD_Shape_double_from_BD_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CONVERT(BD_Shape_double, bd_shape_double, octagonal_shape_mpz_class,
          ppl_new_BD_Shape_double_from_Octagonal_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_double, bd_shape_double, octagonal_shape_mpz_class,
    ppl_new_BD_Shape_double_from_Octagonal_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CONVERT(BD_Shape_double, bd_shape_double, octagonal_shape_mpq_class,
          ppl_new_BD_Shape_double_from_Octagonal_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_double, bd_shape_double, octagonal_shape_mpq_class,
    ppl_new_BD_Shape_double_from_Octagonal_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CONVERT(BD_Shape_double, bd_shape_double, octagonal_shape_double,
          ppl_new_BD_Shape_double_from_Octagonal_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    BD_Shape_double, bd_shape_double, octagonal_shape_double,
    ppl_new_BD_Shape_double_from_Octagonal_Shape_double_with_complexity);
#endif
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
#ifdef PPL_TEST_Polyhedron
  CONVERT(Octagonal_Shape_mpz_class, octagonal_shape_mpz_class, c_polyhedron,
          ppl_new_Octagonal_Shape_mpz_class_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpz_class, octagonal_shape_mpz_class, c_polyhedron,
    ppl_new_Octagonal_Shape_mpz_class_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Polyhedron
  CONVERT(Octagonal_Shape_mpz_class, octagonal_shape_mpz_class,
          nnc_polyhedron,
          ppl_new_Octagonal_Shape_mpz_class_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpz_class, octagonal_shape_mpz_class, nnc_polyhedron,
    ppl_new_Octagonal_Shape_mpz_class_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Grid
  CONVERT(Octagonal_Shape_mpz_class, octagonal_shape_mpz_class, grid,
          ppl_new_Octagonal_Shape_mpz_class_from_Grid);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpz_class, octagonal_shape_mpz_class, grid,
    ppl_new_Octagonal_Shape_mpz_class_from_Grid_with_complexity);
#endif
#ifdef PPL_TEST_Rational_Box
  CONVERT(Octagonal_Shape_mpz_class, octagonal_shape_mpz_class, rational_box,
          ppl_new_Octagonal_Shape_mpz_class_from_Rational_Box);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpz_class, octagonal_shape_mpz_class, rational_box,
    ppl_new_Octagonal_Shape_mpz_class_from_Rational_Box_with_complexity);
#endif
#ifdef PPL_TEST_Double_Box
  CONVERT(Octagonal_Shape_mpz_class, octagonal_shape_mpz_class, double_box,
          ppl_new_Octagonal_Shape_mpz_class_from_Double_Box);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpz_class, octagonal_shape_mpz_class, double_box,
    ppl_new_Octagonal_Shape_mpz_class_from_Double_Box_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CONVERT(Octagonal_Shape_mpz_class, octagonal_shape_mpz_class,
          bd_shape_mpz_class,
          ppl_new_Octagonal_Shape_mpz_class_from_BD_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpz_class, octagonal_shape_mpz_class, bd_shape_mpz_class,
    ppl_new_Octagonal_Shape_mpz_class_from_BD_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CONVERT(Octagonal_Shape_mpz_class, octagonal_shape_mpz_class,
          bd_shape_mpq_class,
          ppl_new_Octagonal_Shape_mpz_class_from_BD_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpz_class, octagonal_shape_mpz_class, bd_shape_mpq_class,
    ppl_new_Octagonal_Shape_mpz_class_from_BD_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CONVERT(Octagonal_Shape_mpz_class, octagonal_shape_mpz_class,
          bd_shape_double,
          ppl_new_Octagonal_Shape_mpz_class_from_BD_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpz_class, octagonal_shape_mpz_class, bd_shape_double,
    ppl_new_Octagonal_Shape_mpz_class_from_BD_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CONVERT(Octagonal_Shape_mpz_class, octagonal_shape_mpz_class,
          octagonal_shape_mpz_class,
          ppl_new_Octagonal_Shape_mpz_class_from_Octagonal_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpz_class, octagonal_shape_mpz_class,
    octagonal_shape_mpz_class,
    ppl_new_Octagonal_Shape_mpz_class_from_Octagonal_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CONVERT(Octagonal_Shape_mpz_class, octagonal_shape_mpz_class,
          octagonal_shape_mpq_class,
          ppl_new_Octagonal_Shape_mpz_class_from_Octagonal_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpz_class, octagonal_shape_mpz_class,
    octagonal_shape_mpq_class,
    ppl_new_Octagonal_Shape_mpz_class_from_Octagonal_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CONVERT(Octagonal_Shape_mpz_class, octagonal_shape_mpz_class,
          octagonal_shape_double,
          ppl_new_Octagonal_Shape_mpz_class_from_Octagonal_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpz_class, octagonal_shape_mpz_class,
    octagonal_shape_double,
    ppl_new_Octagonal_Shape_mpz_class_from_Octagonal_Shape_double_with_complexity);
#endif
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
#ifdef PPL_TEST_Polyhedron
  CONVERT(Octagonal_Shape_mpq_class, octagonal_shape_mpq_class, c_polyhedron,
          ppl_new_Octagonal_Shape_mpq_class_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpq_class, octagonal_shape_mpq_class, c_polyhedron,
    ppl_new_Octagonal_Shape_mpq_class_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Polyhedron
  CONVERT(Octagonal_Shape_mpq_class, octagonal_shape_mpq_class,
          nnc_polyhedron,
          ppl_new_Octagonal_Shape_mpq_class_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpq_class, octagonal_shape_mpq_class, nnc_polyhedron,
    ppl_new_Octagonal_Shape_mpq_class_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Grid
  CONVERT(Octagonal_Shape_mpq_class, octagonal_shape_mpq_class, grid,
          ppl_new_Octagonal_Shape_mpq_class_from_Grid);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpq_class, octagonal_shape_mpq_class, grid,
    ppl_new_Octagonal_Shape_mpq_class_from_Grid_with_complexity);
#endif
#ifdef PPL_TEST_Rational_Box
  CONVERT(Octagonal_Shape_mpq_class, octagonal_shape_mpq_class, rational_box,
          ppl_new_Octagonal_Shape_mpq_class_from_Rational_Box);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpq_class, octagonal_shape_mpq_class, rational_box,
    ppl_new_Octagonal_Shape_mpq_class_from_Rational_Box_with_complexity);
#endif
#ifdef PPL_TEST_Double_Box
  CONVERT(Octagonal_Shape_mpq_class, octagonal_shape_mpq_class, double_box,
          ppl_new_Octagonal_Shape_mpq_class_from_Double_Box);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpq_class, octagonal_shape_mpq_class, double_box,
    ppl_new_Octagonal_Shape_mpq_class_from_Double_Box_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CONVERT(Octagonal_Shape_mpq_class, octagonal_shape_mpq_class,
          bd_shape_mpz_class,
          ppl_new_Octagonal_Shape_mpq_class_from_BD_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpq_class, octagonal_shape_mpq_class, bd_shape_mpz_class,
    ppl_new_Octagonal_Shape_mpq_class_from_BD_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CONVERT(Octagonal_Shape_mpq_class, octagonal_shape_mpq_class,
          bd_shape_mpq_class,
          ppl_new_Octagonal_Shape_mpq_class_from_BD_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpq_class, octagonal_shape_mpq_class, bd_shape_mpq_class,
    ppl_new_Octagonal_Shape_mpq_class_from_BD_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CONVERT(Octagonal_Shape_mpq_class, octagonal_shape_mpq_class,
          bd_shape_double,
          ppl_new_Octagonal_Shape_mpq_class_from_BD_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpq_class, octagonal_shape_mpq_class, bd_shape_double,
    ppl_new_Octagonal_Shape_mpq_class_from_BD_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CONVERT(Octagonal_Shape_mpq_class, octagonal_shape_mpq_class,
          octagonal_shape_mpz_class,
          ppl_new_Octagonal_Shape_mpq_class_from_Octagonal_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpq_class, octagonal_shape_mpq_class,
    octagonal_shape_mpz_class,
    ppl_new_Octagonal_Shape_mpq_class_from_Octagonal_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CONVERT(Octagonal_Shape_mpq_class, octagonal_shape_mpq_class,
          octagonal_shape_mpq_class,
          ppl_new_Octagonal_Shape_mpq_class_from_Octagonal_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpq_class, octagonal_shape_mpq_class,
    octagonal_shape_mpq_class,
    ppl_new_Octagonal_Shape_mpq_class_from_Octagonal_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CONVERT(Octagonal_Shape_mpq_class, octagonal_shape_mpq_class,
          octagonal_shape_double,
          ppl_new_Octagonal_Shape_mpq_class_from_Octagonal_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_mpq_class, octagonal_shape_mpq_class,
    octagonal_shape_double,
    ppl_new_Octagonal_Shape_mpq_class_from_Octagonal_Shape_double_with_complexity);
#endif
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
#ifdef PPL_TEST_Polyhedron
  CONVERT(Octagonal_Shape_double, octagonal_shape_double, c_polyhedron,
          ppl_new_Octagonal_Shape_double_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_double, octagonal_shape_double, c_polyhedron,
    ppl_new_Octagonal_Shape_double_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Polyhedron
  CONVERT(Octagonal_Shape_double, octagonal_shape_double, nnc_polyhedron,
          ppl_new_Octagonal_Shape_double_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_double, octagonal_shape_double, nnc_polyhedron,
    ppl_new_Octagonal_Shape_double_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Grid
  CONVERT(Octagonal_Shape_double, octagonal_shape_double, grid,
          ppl_new_Octagonal_Shape_double_from_Grid);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_double, octagonal_shape_double, grid,
    ppl_new_Octagonal_Shape_double_from_Grid_with_complexity);
#endif
#ifdef PPL_TEST_Rational_Box
  CONVERT(Octagonal_Shape_double, octagonal_shape_double, rational_box,
          ppl_new_Octagonal_Shape_double_from_Rational_Box);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_double, octagonal_shape_double, rational_box,
    ppl_new_Octagonal_Shape_double_from_Rational_Box_with_complexity);
#endif
#ifdef PPL_TEST_Double_Box
  CONVERT(Octagonal_Shape_double, octagonal_shape_double, double_box,
          ppl_new_Octagonal_Shape_double_from_Double_Box);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_double, octagonal_shape_double, double_box,
    ppl_new_Octagonal_Shape_double_from_Double_Box_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CONVERT(Octagonal_Shape_double, octagonal_shape_double, bd_shape_mpz_class,
          ppl_new_Octagonal_Shape_double_from_BD_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_double, octagonal_shape_double, bd_shape_mpz_class,
    ppl_new_Octagonal_Shape_double_from_BD_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CONVERT(Octagonal_Shape_double, octagonal_shape_double, bd_shape_mpq_class,
          ppl_new_Octagonal_Shape_double_from_BD_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_double, octagonal_shape_double, bd_shape_mpq_class,
    ppl_new_Octagonal_Shape_double_from_BD_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CONVERT(Octagonal_Shape_double, octagonal_shape_double, bd_shape_double,
          ppl_new_Octagonal_Shape_double_from_BD_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_double, octagonal_shape_double, bd_shape_double,
    ppl_new_Octagonal_Shape_double_from_BD_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CONVERT(Octagonal_Shape_double, octagonal_shape_double,
          octagonal_shape_mpz_class,
          ppl_new_Octagonal_Shape_double_from_Octagonal_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_double, octagonal_shape_double, octagonal_shape_mpz_class,
    ppl_new_Octagonal_Shape_double_from_Octagonal_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CONVERT(Octagonal_Shape_double, octagonal_shape_double,
          octagonal_shape_mpq_class,
          ppl_new_Octagonal_Shape_double_from_Octagonal_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_double, octagonal_shape_double, octagonal_shape_mpq_class,
    ppl_new_Octagonal_Shape_double_from_Octagonal_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CONVERT(Octagonal_Shape_double, octagonal_shape_double,
          octagonal_shape_double,
          ppl_new_Octagonal_Shape_double_from_Octagonal_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Octagonal_Shape_double, octagonal_shape_double, octagonal_shape_double,
    ppl_new_Octagonal_Shape_double_from_Octagonal_Shape_double_with_complexity);
#endif
#endif
#ifdef PPL_TEST_Constraints_Product_C_Polyhedron_Grid
#ifdef PPL_TEST_Polyhedron
  CONVERT(Constraints_Product_C_Polyhedron_Grid,
          constraints_product_c_polyhedron_grid, c_polyhedron,
          ppl_new_Constraints_Product_C_Polyhedron_Grid_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, c_polyhedron,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Polyhedron
  CONVERT(Constraints_Product_C_Polyhedron_Grid,
          constraints_product_c_polyhedron_grid, nnc_polyhedron,
          ppl_new_Constraints_Product_C_Polyhedron_Grid_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, nnc_polyhedron,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Grid
  CONVERT(Constraints_Product_C_Polyhedron_Grid,
          constraints_product_c_polyhedron_grid, grid,
          ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Grid);
  CONVERT_WITH_COMPLEXITY(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, grid,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Grid_with_complexity);
#endif
#ifdef PPL_TEST_Rational_Box
  CONVERT(Constraints_Product_C_Polyhedron_Grid,
          constraints_product_c_polyhedron_grid, rational_box,
          ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Rational_Box);
  CONVERT_WITH_COMPLEXITY(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, rational_box,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Rational_Box_with_complexity);
#endif
#ifdef PPL_TEST_Double_Box
  CONVERT(Constraints_Product_C_Polyhedron_Grid,
          constraints_product_c_polyhedron_grid, double_box,
          ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Double_Box);
  CONVERT_WITH_COMPLEXITY(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, double_box,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Double_Box_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  CONVERT(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, bd_shape_mpz_class,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_BD_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, bd_shape_mpz_class,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_BD_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  CONVERT(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, bd_shape_mpq_class,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_BD_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, bd_shape_mpq_class,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_BD_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_BD_Shape_double
  CONVERT(Constraints_Product_C_Polyhedron_Grid,
          constraints_product_c_polyhedron_grid, bd_shape_double,
          ppl_new_Constraints_Product_C_Polyhedron_Grid_from_BD_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, bd_shape_double,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_BD_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  CONVERT(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, octagonal_shape_mpz_class,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Octagonal_Shape_mpz_class);
  CONVERT_WITH_COMPLEXITY(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, octagonal_shape_mpz_class,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Octagonal_Shape_mpz_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  CONVERT(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, octagonal_shape_mpq_class,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Octagonal_Shape_mpq_class);
  CONVERT_WITH_COMPLEXITY(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, octagonal_shape_mpq_class,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Octagonal_Shape_mpq_class_with_complexity);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  CONVERT(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, octagonal_shape_double,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Octagonal_Shape_double);
  CONVERT_WITH_COMPLEXITY(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid, octagonal_shape_double,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Octagonal_Shape_double_with_complexity);
#endif
#ifdef PPL_TEST_Constraints_Product_C_Polyhedron_Grid
  CONVERT(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid,
    constraints_product_c_polyhedron_grid,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Constraints_Product_C_Polyhedron_Grid);
  CONVERT_WITH_COMPLEXITY(
    Constraints_Product_C_Polyhedron_Grid,
    constraints_product_c_polyhedron_grid,
    constraints_product_c_polyhedron_grid,
    ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Constraints_Product_C_Polyhedron_Grid_with_complexity);
#endif
#endif
#ifdef PPL_TEST_Pointset_Powerset_C_Polyhedron
#ifdef PPL_TEST_Polyhedron
  CONVERT(Pointset_Powerset_C_Polyhedron, pointset_powerset_c_polyhedron,
          c_polyhedron,
          ppl_new_Pointset_Powerset_C_Polyhedron_from_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Pointset_Powerset_C_Polyhedron, pointset_powerset_c_polyhedron,
    c_polyhedron,
    ppl_new_Pointset_Powerset_C_Polyhedron_from_C_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Pointset_Powerset_C_Polyhedron
  CONVERT(
    Pointset_Powerset_C_Polyhedron, pointset_powerset_c_polyhedron,
    pointset_powerset_c_polyhedron,
    ppl_new_Pointset_Powerset_C_Polyhedron_from_Pointset_Powerset_C_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Pointset_Powerset_C_Polyhedron, pointset_powerset_c_polyhedron,
    pointset_powerset_c_polyhedron,
    ppl_new_Pointset_Powerset_C_Polyhedron_from_Pointset_Powerset_C_Polyhedron_with_complexity);
#endif
#endif
#ifdef PPL_TEST_Pointset_Powerset_NNC_Polyhedron
#ifdef PPL_TEST_Polyhedron
  CONVERT(Pointset_Powerset_NNC_Polyhedron, pointset_powerset_nnc_polyhedron,
          nnc_polyhedron,
          ppl_new_Pointset_Powerset_NNC_Polyhedron_from_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Pointset_Powerset_NNC_Polyhedron, pointset_powerset_nnc_polyhedron,
    nnc_polyhedron,
    ppl_new_Pointset_Powerset_NNC_Polyhedron_from_NNC_Polyhedron_with_complexity);
#endif
#ifdef PPL_TEST_Pointset_Powerset_NNC_Polyhedron
  CONVERT(
    Pointset_Powerset_NNC_Polyhedron, pointset_powerset_nnc_polyhedron,
    pointset_powerset_nnc_polyhedron,
    ppl_new_Pointset_Powerset_NNC_Polyhedron_from_Pointset_Powerset_NNC_Polyhedron);
  CONVERT_WITH_COMPLEXITY(
    Pointset_Powerset_NNC_Polyhedron, pointset_powerset_nnc_polyhedron,
    pointset_powerset_nnc_polyhedron,
    ppl_new_Pointset_Powerset_NNC_Polyhedron_from_Pointset_Powerset_NNC_Polyhedron_with_complexity);
#endif
#endif
}

#undef CONVERT
#undef CONVERT_WITH_COMPLEXITY

#define SELECTED_DOMAIN(T, C)                                                \
  do {                                                                       \
    HANDLE(T, value);                                                        \
    OK(ppl_new_##C##_from_space_dimension(&value.value, 2, 0));              \
    ppl_dimension_type dimension;                                            \
    OK(ppl_##T##_space_dimension(value.value, &dimension));                  \
    CHECK(dimension == 2 && ppl_##T##_is_universe(value.value) > 0);         \
  } while (false)

/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001565
*/
void
selected_domains() {
#ifdef PPL_TEST_Polyhedron
  SELECTED_DOMAIN(Polyhedron, C_Polyhedron);
  SELECTED_DOMAIN(Polyhedron, NNC_Polyhedron);
#endif
#ifdef PPL_TEST_Grid
  SELECTED_DOMAIN(Grid, Grid);
#endif
#ifdef PPL_TEST_Rational_Box
  SELECTED_DOMAIN(Rational_Box, Rational_Box);
#endif
#ifdef PPL_TEST_Double_Box
  SELECTED_DOMAIN(Double_Box, Double_Box);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  SELECTED_DOMAIN(BD_Shape_mpz_class, BD_Shape_mpz_class);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  SELECTED_DOMAIN(BD_Shape_mpq_class, BD_Shape_mpq_class);
#endif
#ifdef PPL_TEST_BD_Shape_double
  SELECTED_DOMAIN(BD_Shape_double, BD_Shape_double);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  SELECTED_DOMAIN(Octagonal_Shape_mpz_class, Octagonal_Shape_mpz_class);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  SELECTED_DOMAIN(Octagonal_Shape_mpq_class, Octagonal_Shape_mpq_class);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  SELECTED_DOMAIN(Octagonal_Shape_double, Octagonal_Shape_double);
#endif
#ifdef PPL_TEST_Constraints_Product_C_Polyhedron_Grid
  SELECTED_DOMAIN(Constraints_Product_C_Polyhedron_Grid,
                  Constraints_Product_C_Polyhedron_Grid);
#endif
#ifdef PPL_TEST_Pointset_Powerset_C_Polyhedron
  SELECTED_DOMAIN(Pointset_Powerset_C_Polyhedron,
                  Pointset_Powerset_C_Polyhedron);
#endif
#ifdef PPL_TEST_Pointset_Powerset_NNC_Polyhedron
  SELECTED_DOMAIN(Pointset_Powerset_NNC_Polyhedron,
                  Pointset_Powerset_NNC_Polyhedron);
#endif
}

#ifdef PPL_TEST_Polyhedron
/* @verifies PPL-SPEC-001526
   @verifies PPL-SPEC-001557 */
void
constrain(ppl_Polyhedron_t ph, const Linear_Expression& e,
          ppl_enum_Constraint_Type relation) {
  auto input = expression(e);
  HANDLE(Constraint, c);
  OK(ppl_new_Constraint(&c.value, input.value, relation));
  OK(ppl_Polyhedron_add_constraint(ph, c.value));
}

/*! @verifies PPL-SPEC-001557 */
void
complexity_refinements() {
  const Variable A(0);
  HANDLE(Polyhedron, input);
  HANDLE(Polyhedron, result);
  OK(ppl_new_C_Polyhedron_from_space_dimension(&input.value, 1, 0));
  constrain(input.value, 2*A - 1, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  constrain(input.value, 3 - 2*A, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  OK(ppl_new_C_Polyhedron_from_C_Polyhedron(&result.value, input.value));
  C_Polyhedron before(1);
  before.add_constraint(2*A >= 1);
  before.add_constraint(2*A <= 3);
  ppl_dimension_type coordinate = 0;
  for (int complexity : {-1, 3, 99}) {
    CHECK(ppl_Polyhedron_drop_some_non_integer_points(result.value, complexity)
          == PPL_ERROR_INVALID_ARGUMENT);
    CHECK(*to_const(result.value) == before);
    CHECK(ppl_Polyhedron_drop_some_non_integer_points_2(
              result.value, &coordinate, 1, complexity)
          == PPL_ERROR_INVALID_ARGUMENT);
    CHECK(*to_const(result.value) == before);
  }
  const unsigned codes[] = {PPL_COMPLEXITY_CLASS_POLYNOMIAL,
                            PPL_COMPLEXITY_CLASS_SIMPLEX,
                            PPL_COMPLEXITY_CLASS_ANY};
  const Complexity_Class policies[] = {POLYNOMIAL_COMPLEXITY,
                                      SIMPLEX_COMPLEXITY, ANY_COMPLEXITY};
  Variables_Set selected;
  selected.insert(A);
  for (unsigned i = 0; i != 3; ++i) {
    C_Polyhedron expected(before);
    expected.drop_some_non_integer_points(policies[i]);
    OK(ppl_assign_C_Polyhedron_from_C_Polyhedron(result.value, input.value));
    OK(ppl_Polyhedron_drop_some_non_integer_points(
         result.value, static_cast<int>(codes[i])));
    CHECK(*to_const(result.value) == expected);
    expected = before;
    expected.drop_some_non_integer_points(selected, policies[i]);
    OK(ppl_assign_C_Polyhedron_from_C_Polyhedron(result.value, input.value));
    OK(ppl_Polyhedron_drop_some_non_integer_points_2(
         result.value, &coordinate, 1, static_cast<int>(codes[i])));
    CHECK(*to_const(result.value) == expected);
  }
}

/*! @verifies PPL-SPEC-001557
    @verifies PPL-SPEC-001560
    @verifies PPL-SPEC-001563
    @verifies PPL-SPEC-001564
*/
void
generated_operations() {
  const Variable A(0), B(1);
  HANDLE(Polyhedron, smaller);
  HANDLE(Polyhedron, larger);
  OK(ppl_new_C_Polyhedron_from_space_dimension(&smaller.value, 1, 0));
  constrain(smaller.value, A, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  constrain(smaller.value, 1 - A, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  OK(ppl_new_C_Polyhedron_from_space_dimension(&larger.value, 1, 0));
  constrain(larger.value, A, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  constrain(larger.value, 3 - A, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  OK(ppl_Polyhedron_widening_assign(larger.value, smaller.value));
  C_Polyhedron expected(1);
  expected.add_constraint(A >= 0);
  CHECK(*to_const(larger.value) == expected);
  unsigned tokens = 0;
  OK(ppl_Polyhedron_widening_assign_with_tokens(larger.value, smaller.value,
                                                &tokens));
  CHECK(tokens == 0 && *to_const(larger.value) == expected);
  HANDLE(Polyhedron, transition);
  OK(ppl_new_C_Polyhedron_from_space_dimension(&transition.value, 2, 0));
  // The first block is the post-state: B >= 1 and A = B-1.
  constrain(transition.value, B - 1, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  constrain(transition.value, A - B + 1, PPL_CONSTRAINT_TYPE_EQUAL);
  CHECK(ppl_termination_test_MS_C_Polyhedron(transition.value) > 0);
  CHECK(ppl_termination_test_PR_C_Polyhedron(transition.value) > 0);
  HANDLE(Generator, witness);
  OK(ppl_new_Generator_zero_dim_point(&witness.value));
  CHECK(ppl_one_affine_ranking_function_MS_C_Polyhedron(transition.value,
                                                        witness.value) > 0);
  CHECK(ppl_Generator_type(witness.value) == PPL_GENERATOR_TYPE_POINT);
  const Generator& ranking = *to_const(witness.value);
  // Every transition decreases by one. Its returned slope must be positive.
  CHECK(ranking.coefficient(A) > 0);
  CHECK(ppl_one_affine_ranking_function_PR_C_Polyhedron(transition.value,
                                                        witness.value) > 0);
  CHECK(to_const(witness.value)->coefficient(A) > 0);
#if PPL_GMP_INTEGERS
  HANDLE(Polyhedron, wrapped);
  OK(ppl_new_C_Polyhedron_from_space_dimension(&wrapped.value, 1, 0));
  constrain(wrapped.value, A - 257, PPL_CONSTRAINT_TYPE_EQUAL);
  ppl_dimension_type variable = 0;
  const ppl_const_Constraint_System_t guards = nullptr;
  OK(ppl_Polyhedron_wrap_assign(wrapped.value, &variable, 1, PPL_BITS_8,
                                PPL_UNSIGNED, PPL_OVERFLOW_WRAPS, &guards, 16,
                                0));
  C_Polyhedron singleton(1);
  singleton.add_constraint(A == 1);
  CHECK(*to_const(wrapped.value) == singleton);
#endif
}
#endif

/*! @verifies PPL-SPEC-001541
    @verifies PPL-SPEC-001540 */
void mip_integral_strict_admission() {
  const Variable x(0);
  HANDLE(MIP_Problem, problem);
  OK(ppl_new_MIP_Problem_from_space_dimension(&problem.value, 1));
  ppl_dimension_type selected[] = {0};
  OK(ppl_MIP_Problem_add_to_integer_space_dimensions(problem.value, selected, 1));
  auto e = expression(3*x-2);
  HANDLE(Constraint, row);
  OK(ppl_new_Constraint(&row.value, e.value, PPL_CONSTRAINT_TYPE_GREATER_THAN));
  OK(ppl_MIP_Problem_add_constraint(problem.value, row.value));
  CHECK(ppl_MIP_Problem_is_satisfiable(problem.value) == 1);
  ppl_const_Constraint_t stored;
  OK(ppl_MIP_Problem_constraint_at_index(problem.value, 0, &stored));
  CHECK(ppl_Constraint_type(stored) == PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
}

/*! @verifies PPL-SPEC-001515 */
void
library_sessions() {
  // Keep a native client alive while the C interface owns its own session.
  Init native_owner;
  auto* const native_formatter = Variable::get_output_function();
  CHECK(ppl_finalize() == PPL_ERROR_INVALID_ARGUMENT);
  CHECK(ppl_thread_initialize() == PPL_ERROR_INVALID_ARGUMENT);
  CHECK(ppl_thread_finalize() == PPL_ERROR_INVALID_ARGUMENT);
  OK(ppl_initialize());
  OK(ppl_set_error_handler(error_handler));
  ppl_io_variable_output_function_type* previous;
  OK(ppl_io_get_variable_output_function(&previous));
  OK(ppl_io_set_variable_output_function(custom_variable));
  notifications = 0;
  CHECK(ppl_initialize() == PPL_ERROR_INVALID_ARGUMENT);
  CHECK(notifications == 1 && notified == PPL_ERROR_INVALID_ARGUMENT);
  char* name = nullptr;
  OK(ppl_io_asprint_variable(&name, 0));
  CHECK(name != nullptr && std::strcmp(name, "coordinate") == 0);
  std::free(name);
  OK(ppl_io_set_variable_output_function(previous));
  CHECK(ppl_thread_initialize() == PPL_ERROR_INVALID_ARGUMENT);
  CHECK(ppl_thread_finalize() == PPL_ERROR_INVALID_ARGUMENT);
  runtime();
  output();
  scalar_values();
  descriptors();
  systems();
  mixed_integer();
  mip_nonoptimal_outcomes();
  mip_integral_strict_admission();
  parametric_integer();
  selected_domains();
  conversion_matrix();
#ifdef PPL_TEST_Polyhedron
  complexity_refinements();
  generated_operations();
#endif
  OK(ppl_finalize());
  CHECK(Variable::get_output_function() == native_formatter);
  CHECK(ppl_finalize() == PPL_ERROR_INVALID_ARGUMENT);
  OK(ppl_initialize());
  OK(ppl_finalize());
  CHECK(Variable::get_output_function() == native_formatter);
}

} // namespace

/* @verifies PPL-SPEC-001514
   @verifies PPL-SPEC-001515
   @verifies PPL-SPEC-001516
   @verifies PPL-SPEC-001517
   @verifies PPL-SPEC-001518
   @verifies PPL-SPEC-001519
   @verifies PPL-SPEC-001520
   @verifies PPL-SPEC-001521
   @verifies PPL-SPEC-001522
   @verifies PPL-SPEC-001523
   @verifies PPL-SPEC-001524
   @verifies PPL-SPEC-001525
   @verifies PPL-SPEC-001526
   @verifies PPL-SPEC-001527
   @verifies PPL-SPEC-001528
   @verifies PPL-SPEC-001529
   @verifies PPL-SPEC-001530
   @verifies PPL-SPEC-001531
   @verifies PPL-SPEC-001532
   @verifies PPL-SPEC-001533
   @verifies PPL-SPEC-001534
   @verifies PPL-SPEC-001535
   @verifies PPL-SPEC-001536
   @verifies PPL-SPEC-001537
   @verifies PPL-SPEC-001538
   @verifies PPL-SPEC-001539
   @verifies PPL-SPEC-001540
   @verifies PPL-SPEC-001541
   @verifies PPL-SPEC-001542
   @verifies PPL-SPEC-001543
   @verifies PPL-SPEC-001544
   @verifies PPL-SPEC-001545
   @verifies PPL-SPEC-001546
   @verifies PPL-SPEC-001547
   @verifies PPL-SPEC-001548
   @verifies PPL-SPEC-001549
   @verifies PPL-SPEC-001550
   @verifies PPL-SPEC-001551
   @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001555
   @verifies PPL-SPEC-001557
   @verifies PPL-SPEC-001560
   @verifies PPL-SPEC-001563
   @verifies PPL-SPEC-001564
   @verifies PPL-SPEC-001565 */
int
main() {
  library_sessions();
  return 0;
}
