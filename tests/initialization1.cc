/* Test explicit library initialization and finalization.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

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

// This translation unit owns the whole library lifetime.  A test helper
// compiled with automatic initialization would invalidate these checks.
#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl_header.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <exception>
#include <iostream>
#include <limits>
#include <sstream>
#ifdef PPL_THREAD_SAFE
#include <future>
#endif
#include <type_traits>

using namespace Parma_Polyhedra_Library;
using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
// This process installs one forwarding allocator family before any GMP or
// PPL value exists, and keeps it installed through all finalization
// lifetimes.
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
void* (*original_allocate)(std::size_t);
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
void* (*original_reallocate)(void*, std::size_t, std::size_t);
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
void (*original_free)(void*, std::size_t);
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
unsigned long allocation_calls;
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
bool allocation_counting_armed;

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
void*
counted_allocate(std::size_t bytes) {
  if (allocation_counting_armed) {
    ++allocation_calls;
  }
  return original_allocate(bytes);
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
void*
counted_reallocate(void* address, std::size_t old_bytes,
                   std::size_t new_bytes) {
  if (allocation_counting_armed) {
    ++allocation_calls;
  }
  return original_reallocate(address, old_bytes, new_bytes);
}

/*!
  \brief Check install gmp allocation counter.
  @verifies PPL-SPEC-000506
*/
void
install_gmp_allocation_counter() {
  mp_get_memory_functions(&original_allocate, &original_reallocate,
                          &original_free);
  mp_set_memory_functions(counted_allocate, counted_reallocate,
                          original_free);
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
bool
gmp_allocation_counter_is_installed() {
  void* (*allocate)(std::size_t);
  void* (*reallocate)(void*, std::size_t, std::size_t);
  void (*free)(void*, std::size_t);
  mp_get_memory_functions(&allocate, &reallocate, &free);
  return allocate == counted_allocate && reallocate == counted_reallocate &&
         free == original_free;
}

/* @verifies PPL-SPEC-000506 */
class Count_GMP_Allocations {
public:
  /* @verifies PPL-SPEC-000506 */
  Count_GMP_Allocations() {
    PPL_ASSERT(!allocation_counting_armed);
    allocation_calls = 0;
    allocation_counting_armed = true;
  }

  /* @verifies PPL-SPEC-000506 */
  ~Count_GMP_Allocations() {
    allocation_counting_armed = false;
  }

  /* @verifies PPL-SPEC-000506 */
  Count_GMP_Allocations(const Count_GMP_Allocations&) = delete;
  /* @verifies PPL-SPEC-000506 */
  Count_GMP_Allocations&
  operator=(const Count_GMP_Allocations&) = delete;
};

/*!
  \brief Check allocation measurement dispatch and scope.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000506
*/
bool
allocation_measurement_dispatch_and_scope() {
  // Establish actual GMP dispatch, rather than relying on a vacuous zero.
  {
    const Count_GMP_Allocations count;
    mpz_t probe;
    mpz_init2(probe, 64);
    mpz_clear(probe);
  }
  if (allocation_counting_armed || allocation_calls == 0) {
    return false;
  }
  const auto early_return = []() {
    const Count_GMP_Allocations count;
    return false;
  };
  if (early_return() || allocation_counting_armed) {
    return false;
  }

  struct Measurement_Exit {};

  try {
    const Count_GMP_Allocations count;
    throw Measurement_Exit();
  } catch (const Measurement_Exit&) {
  }
  return !allocation_counting_armed && gmp_allocation_counter_is_installed();
}

/* @verifies PPL-SPEC-000506 */
template <typename T>
struct Integer_Division_Allocation_Policy : public Check_Overflow_Policy<T> {
  static const bool check_inf_add_inf = true;
  static const bool check_inf_sub_inf = true;
  static const bool check_inf_mul_zero = true;
  static const bool check_inf_div_inf = true;
  static const bool check_div_zero = true;
};

/* @verifies PPL-SPEC-000506 */
template <typename T>
bool
check_integer_division_allocations() {
  typedef Integer_Division_Allocation_Policy<T> Policy;
  for (Rounding_Dir dir :
       {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
        ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION}) {
    for (bool checked : {false, true}) {
      for (unsigned index = 0; index != 4; ++index) {
        // Generate the four exact inputs at runtime, outside the measured
        // loop.
        volatile int magnitude = index < 2 ? 6 : 0;
        T numerator = static_cast<T>(magnitude);
        if (index % 2 != 0) {
          numerator = -numerator;
        }
        volatile T dividend = numerator;
        volatile T divisor = 3;
        T output;
        Result result;
        const auto call = [&]() {
          if (checked) {
            Checked_Number<T, Policy> value;
            result = idiv_assign_r(value, T(dividend), T(divisor), dir);
            output = value.raw_value();
          } else {
            result = idiv_assign_r(output, T(dividend), T(divisor), dir);
          }
        };
        call();
        {
          const Count_GMP_Allocations count;
          for (unsigned repetition = 0; repetition != 100; ++repetition) {
            call();
          }
        }
        const unsigned long calls = allocation_calls;
        if (output != numerator / T(3) ||
            std::signbit(output) != std::signbit(numerator)) {
          std::cerr
            << "integer division allocation check value mismatch: dir=" << dir
            << ", checked=" << checked << '\n';
          return false;
        }
        if (calls != 0 || result != V_EQ) {
          std::cerr << "integer division allocated: " << calls << '\n';
          return false;
        }
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
        if (checked && numerator != 0 && round_strict_relation(dir)) {
          std::feraiseexcept(FE_INEXACT);
          call();
          if (result != V_EQ) {
            std::cerr << "integer division inexact flag mismatch: dir=" << dir
                      << ", result=" << result << '\n';
            return false;
          }
        }
#endif // PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
      }
    }
  }
  return true;
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE

/*!
  \brief Check integer division allocations.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000506
*/
bool
integer_division_allocations() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  result = allocation_measurement_dispatch_and_scope();
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
#if PPL_SUPPORTED_FLOAT
  result = result && check_integer_division_allocations<float>();
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  result = result && check_integer_division_allocations<double>();
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  result = result && check_integer_division_allocations<long double>();
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return result;
}

/* @verifies PPL-SPEC-001636 */
template <typename T>
T
staged_native_copy_source(unsigned index) {
  // A runtime scalar store avoids a merged aggregate table of mixed-width
  // extrema. Keep all payload construction outside the operation under test.
  volatile T value = T(0);
  switch (index) {
  case 0:
    value = std::numeric_limits<T>::min();
    break;
  case 1:
    value = std::numeric_limits<T>::lowest();
    break;
  case 2:
    value = T(0);
    break;
  case 3: {
    volatile T zero = T(0);
    value = static_cast<T>(-T(zero));
    break;
  }
  case 4:
    value = T(1);
    break;
  case 5:
    value = T(-1);
    break;
  case 6:
    value = std::numeric_limits<T>::max();
    break;
  default:
    value = std::numeric_limits<T>::denorm_min();
    break;
  }
  return value;
}

/* @verifies PPL-SPEC-001636 */
template <typename T>
bool
same_native_copy_construction() {
  typedef Check_Overflow_Policy<T> Policy;
  // Include both signed zeros and each finite-format extremum. Native
  // integer conversions here are explicit and all expected copies are exact.
  const int saved_direction = std::fegetround();
  for (unsigned index = 0; index != 8; ++index) {
    const T source = staged_native_copy_source<T>(index);
    T output = T(17);
    const T saved = source;
    for (const Rounding_Dir direction :
         {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
          ROUND_DOWN | ROUND_STRICT_RELATION,
          ROUND_UP | ROUND_STRICT_RELATION}) {
      if (Checked::construct<Policy, Policy>(output, source, direction) !=
            V_EQ ||
          output != saved || source != saved ||
          std::fegetround() != saved_direction) {
        return false;
      }
      if constexpr (std::is_floating_point<T>::value) {
        if (output == T(0) && std::signbit(output) != std::signbit(saved)) {
          return false;
        }
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000849
   @verifies PPL-SPEC-001636 */
template <typename T>
bool
special_native_construction() {
  // Replacing a live trivially destructible native scalar of the same type
  // needs no destructor call, raw-storage cast or user-defined policy.
  T output = T(17);
  const int saved_direction = std::fegetround();
  for (const Rounding_Dir direction :
       {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
        ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION}) {
    if (construct(output, PLUS_INFINITY, direction) != V_EQ_PLUS_INFINITY ||
        !std::isinf(output) || std::signbit(output) ||
        std::fegetround() != saved_direction) {
      return false;
    }
    if (construct(output, MINUS_INFINITY, direction) != V_EQ_MINUS_INFINITY ||
        !std::isinf(output) || !std::signbit(output) ||
        std::fegetround() != saved_direction) {
      return false;
    }
    // ROUND_NOT_NEEDED promises an exact ordered result, excluding NaN.
    if (direction != ROUND_NOT_NEEDED &&
        (construct(output, NOT_A_NUMBER, direction) != V_NAN ||
         !std::isnan(output) || std::fegetround() != saved_direction)) {
      return false;
    }
  }
  return same_native_copy_construction<T>();
}

/*!
  \brief Check native integer copy construction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001636
*/
bool
native_integer_copy_construction() {
  return same_native_copy_construction<signed char>() &&
         same_native_copy_construction<unsigned char>() &&
         same_native_copy_construction<short>() &&
         same_native_copy_construction<unsigned short>() &&
         same_native_copy_construction<int>() &&
         same_native_copy_construction<unsigned int>() &&
         same_native_copy_construction<long>() &&
         same_native_copy_construction<unsigned long>() &&
         same_native_copy_construction<long long>() &&
         same_native_copy_construction<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
*/
bool
coefficient_and_expression_constants() {
  const Variable A(0), B(1), C(2);
  const Coefficient seventeen(17);
  Linear_Expression expression = 3 * A - 2 * B + seventeen;
  expression.set_space_dimension(3);
  const Linear_Expression copy(expression);
  Linear_Expression zero;
  zero.set_space_dimension(3);
  return Coefficient_zero() == 0 && Coefficient_one() == 1 &&
         expression.coefficient(A) == 3 && expression.coefficient(B) == -2 &&
         expression.coefficient(C) == 0 &&
         expression.inhomogeneous_term() == 17 &&
         expression.is_equal_to(copy) && zero.is_zero() && expression.OK() &&
         copy.OK() && zero.OK();
}

/*!
  @verifies PPL-SPEC-000033
*/
bool
constraint_and_generator_descriptions() {
  const Variable A(0), B(1);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(B >= 0);
  constraints.insert(3 * A + 2 * B <= 6);
  const C_Polyhedron actual(constraints);
  Generator_System vertices;
  vertices.insert(point(0 * B));
  vertices.insert(point(2 * A));
  vertices.insert(point(3 * B));
  const C_Polyhedron expected(vertices);
  // The intercept triangle has vertices (0,0), (2,0) and (0,3).
  return actual == expected && actual.space_dimension() == 2 &&
         actual.affine_dimension() == 2 && actual.OK() && expected.OK() &&
         constraints.OK() && vertices.OK();
}

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000033
*/
bool
congruence_and_grid_generator_descriptions() {
  const Variable A(0), B(1), C(2);
  Congruence_System congruences;
  congruences.insert((B - 2 * A %= -2) / 0);
  congruences.insert((A %= 1) / 2);
  congruences.set_space_dimension(3);
  const Grid actual(congruences);
  Grid_Generator_System generators;
  generators.insert(grid_point(A));
  generators.insert(parameter(2 * A + 4 * B));
  generators.insert(grid_line(C));
  const Grid expected(generators);
  // (A,B,C)=(1+2k,4k,t), where k is integral and t is real.
  return actual == expected && actual.space_dimension() == 3 &&
         actual.affine_dimension() == 2 && actual.OK() && expected.OK() &&
         congruences.OK() && generators.OK();
}

/*!
  @verifies PPL-SPEC-000033
*/
bool
strict_points_closure_points_and_rays() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(closure_point(0 * B));
  generators.insert(point(A));
  generators.insert(ray(B));
  const NNC_Polyhedron actual(generators);
  NNC_Polyhedron expected(2);
  expected.add_constraint(A > 0);
  expected.add_constraint(A <= 1);
  expected.add_constraint(B >= 0);
  // The included point has positive A, so A=0 is a closure facet only.
  NNC_Polyhedron origin(2, EMPTY);
  origin.add_generator(point());
  return actual == expected && !actual.is_topologically_closed() &&
         actual.OK() && expected.OK() && !actual.contains(origin);
}

/*!
  @verifies PPL-SPEC-000033
*/
bool
zero_dimensional_constants() {
  const C_Polyhedron closed_empty(0, EMPTY), closed_universe(0, UNIVERSE);
  const NNC_Polyhedron nnc_empty(0, EMPTY), nnc_universe(0, UNIVERSE);
  const Grid grid_empty(0, EMPTY), grid_universe(0, UNIVERSE);
  const Constraint_System no_constraints;
  const Congruence_System no_congruences;
  const Generator_System no_generators;
  const Grid_Generator_System no_grid_generators;
  const C_Polyhedron from_constraints(no_constraints);
  const NNC_Polyhedron from_generators(no_generators);
  const Grid from_congruences(no_congruences);
  const Grid from_grid_generators(no_grid_generators);
  // R^0 has exactly two polyhedra/grids: the empty set and its singleton.
  return closed_empty.is_empty() && nnc_empty.is_empty() &&
         grid_empty.is_empty() && closed_universe.is_universe() &&
         nnc_universe.is_universe() && grid_universe.is_universe() &&
         from_constraints == closed_universe &&
         from_generators == nnc_empty && from_congruences == grid_universe &&
         from_grid_generators == grid_empty && closed_empty.OK() &&
         closed_universe.OK() && nnc_empty.OK() && nnc_universe.OK() &&
         grid_empty.OK() && grid_universe.OK();
}

/*! \brief Checks nested owners preserve initialized numerical models.
  @verifies PPL-SPEC-000031 Checks first-owner retention through nested
  destruction.
*/
bool
nested_initializers_preserve_live_models() {
  const Variable A(0), B(1);
  C_Polyhedron model(2);
  model.add_constraint(A - B == 1);
  model.add_constraint(B >= 0);
  model.add_constraint(B <= 2);
  const C_Polyhedron original(model);
  {
    const Init first;
    {
      const Init second;
      if (!coefficient_and_expression_constants() ||
          !congruence_and_grid_generator_descriptions()) {
        return false;
      }
    }
    if (model != original || !model.OK()) {
      return false;
    }
  }
  // Destruction of either nested guard must leave the outer lifetime active.
  model.add_constraint(B >= 1);
  Generator_System expected_vertices;
  expected_vertices.insert(point(2 * A + B));
  expected_vertices.insert(point(3 * A + 2 * B));
  const C_Polyhedron expected(expected_vertices);
  return model == expected && model.OK() && original.OK();
}

/*!
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
*/
bool
independent_projection_after_initialization() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron model(3);
  model.add_constraint(A - B == 1);
  model.add_constraint(B - C == 2);
  model.add_constraint(C >= 0);
  model.add_constraint(C <= 3);
  Variables_Set removed(B);
  model.remove_space_dimensions(removed);
  C_Polyhedron expected(2);
  expected.add_constraint(A - B == 3);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 3);
  // Eliminating old B renames old C to B, leaving A=C+3.
  return model == expected && model.space_dimension() == 2 && model.OK() &&
         expected.OK();
}

/*!
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
*/
void
thread_local_variable_name(std::ostream& stream, const Variable variable) {
  stream << "axis" << variable.id();
}

/*! \brief Checks repeated entry preserves active formatter and numerical
  state.
  @verifies PPL-SPEC-000032 Checks repeated library entry does not reset
  active state.
  @verifies PPL-SPEC-000033 Checks idempotent thread entry preserves active
  state.
*/
bool
thread_initialize_preserves_active_thread_state() {
  const unsigned saved_precision = irrational_precision();
  Variable::output_function_type* const saved_output =
    Variable::get_output_function();
  // Only reference-returning coefficients expose a storage identity.
  const auto identity = [](auto&& value) -> const Coefficient* {
    if constexpr (std::is_lvalue_reference<decltype(value)>::value) {
      return &value;
    } else {
      return nullptr;
    }
  };
  const Coefficient* const zero = identity(Coefficient_zero());
  set_irrational_precision(96);
  Variable::set_output_function(thread_local_variable_name);
  initialize();
  initialize();
  thread_initialize();
  thread_initialize();
  const bool retained =
    irrational_precision() == 96 &&
    Variable::get_output_function() == thread_local_variable_name &&
    identity(Coefficient_zero()) == zero;
  Variable::set_output_function(saved_output);
  set_irrational_precision(saved_precision);
  return retained && coefficient_and_expression_constants() &&
         independent_projection_after_initialization();
}

/*! \brief Checks fresh state and usable models after balanced thread reentry.
  @verifies PPL-SPEC-000033 Checks reentry establishes default formatter and
  precision.
*/
bool
balanced_thread_lifetimes_rebuild_independent_models() {
  for (unsigned cycle = 0; cycle != 3; ++cycle) {
    // Each helper destroys all its PPL objects before the next finalization.
    Variable::set_output_function(thread_local_variable_name);
    set_irrational_precision(64);
    thread_finalize();
    thread_initialize();
    if (Variable::get_output_function() !=
          Variable::default_output_function ||
        irrational_precision() != 128 ||
        !coefficient_and_expression_constants() ||
        !constraint_and_generator_descriptions() ||
        !congruence_and_grid_generator_descriptions() ||
        !strict_points_closure_points_and_rays() ||
        !zero_dimensional_constants()) {
      return false;
    }
  }
  // Leave the thread active for the enclosing global lifetime's finalizer.
  return true;
}

#ifdef PPL_THREAD_SAFE
void
worker_variable_name(std::ostream& stream, const Variable variable) {
  stream << "worker" << variable.id();
}

/*! \brief Checks explicit worker entry, reentry, exit and state isolation.
  @verifies PPL-SPEC-000033 Checks manual worker lifetime defaults and
  isolation.
  @verifies PPL-SPEC-000034 Checks rounding restoration after manual worker
  exit.
*/
bool
manual_worker_lifetimes_isolate_state() {
  const auto saved_output = Variable::get_output_function();
  const unsigned saved_precision = irrational_precision();
  Variable::set_output_function(thread_local_variable_name);
  set_irrational_precision(96);
  const auto work = [](unsigned precision) {
    bool ok = true;
    for (unsigned cycle = 0; cycle != 2; ++cycle) {
#if PPL_CAN_CONTROL_FPU
      if (std::fesetround(FE_DOWNWARD) != 0)
        return false;
      const int before = std::fegetround();
#endif
      thread_initialize();
      {
        std::ostringstream output;
        output << Variable(26);
        ok = Variable::get_output_function() ==
               Variable::default_output_function &&
             irrational_precision() == 128 && output.str() == "A1" &&
             coefficient_and_expression_constants() && ok;
#if PPL_CAN_CONTROL_FPU
        ok = std::fegetround() == FE_UPWARD && ok;
#endif
        Variable::set_output_function(worker_variable_name);
        set_irrational_precision(precision);
        thread_initialize();
        thread_initialize();
        ok = Variable::get_output_function() == worker_variable_name &&
             irrational_precision() == precision && ok;
      }
      thread_finalize();
#if PPL_CAN_CONTROL_FPU
      ok = std::fegetround() == before && ok;
#endif
    }
    return ok;
  };
  auto first = std::async(std::launch::async, work, 64U);
  auto second = std::async(std::launch::async, work, 80U);
  const bool first_ok = first.get();
  const bool second_ok = second.get();
  const bool isolated =
    Variable::get_output_function() == thread_local_variable_name &&
    irrational_precision() == 96;
  Variable::set_output_function(saved_output);
  set_irrational_precision(saved_precision);
  return first_ok && second_ok && isolated;
}
#endif

/*!
  \brief Run the initialization1 contract controls and report their outcome.
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
struct Test {
  const char* name;
  bool (*run)();
};

/*! \brief Runs a test in a fresh explicitly owned library lifetime.
  @verifies PPL-SPEC-000031 Checks balanced complete initialization lifetimes.
  @verifies PPL-SPEC-000032 Checks explicit acquisition and release without
  automatic owners.
  @verifies PPL-SPEC-000033 Checks each fresh lifetime establishes default
  thread state.
*/
bool
run_lifetime(const Test& test) {
#if PPL_CAN_CONTROL_FPU
  const fpu_rounding_direction_type before = fpu_get_rounding_direction();
#endif // PPL_CAN_CONTROL_FPU
  bool initialized = false;
  bool ok = false;
  try {
    initialize();
    initialized = true;
    // Each test's objects die when its call returns, before finalization.
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    if (!gmp_allocation_counter_is_installed() || allocation_counting_armed) {
      std::cerr << test.name
                << ": GMP allocation counter was replaced or armed\n";
    } else
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
      ok = Variable::get_output_function() ==
             Variable::default_output_function &&
           irrational_precision() == 128 && test.run();
  } catch (const std::exception& error) {
    std::cerr << test.name << ": " << error.what() << '\n';
  }
  if (initialized) {
    finalize();
  }
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  ok =
    gmp_allocation_counter_is_installed() && !allocation_counting_armed && ok;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
#if PPL_CAN_CONTROL_FPU
  ok = ok && fpu_get_rounding_direction() == before;
#endif // PPL_CAN_CONTROL_FPU
  std::cout << (ok ? "PASS: " : "FAIL: ") << test.name << '\n';
  return ok;
}

/*! \brief Checks saved rounding, repeated exchanges and final restoration.
  @verifies PPL-SPEC-000031 Checks nested owners preserve the saved rounding
  lifetime.
  @verifies PPL-SPEC-000034 Checks every standard incoming rounding direction.
*/
bool
rounding_lifetimes() {
#if PPL_CAN_CONTROL_FPU
  const fpu_rounding_direction_type original = fpu_get_rounding_direction();
  const std::array<int, 4> modes = {
    {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}};
  bool ok = true;
  for (const int mode : modes) {
    if (std::fesetround(mode) != 0) {
      ok = false;
      continue;
    }
    const auto initial = fpu_get_rounding_direction();
    initialize();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    ok = gmp_allocation_counter_is_installed() &&
         !allocation_counting_armed && ok;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
    ok = ok && fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
    {
      const Init nested;
      for (unsigned exchange = 0; exchange != 3; ++exchange) {
        restore_pre_PPL_rounding();
        ok = ok && fpu_get_rounding_direction() == initial;
        set_rounding_for_PPL();
        ok = ok && fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
#if PPL_SUPPORTED_DOUBLE
        volatile double one = 1.0;
        volatile double half_epsilon =
          std::numeric_limits<double>::epsilon() / 2;
        const double rounded_up = one + half_epsilon;
        ok = rounded_up > 1.0 && ok;
#endif
      }
    }
    ok = ok && fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
    finalize();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    ok = gmp_allocation_counter_is_installed() &&
         !allocation_counting_armed && ok;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
    ok = ok && fpu_get_rounding_direction() == initial;
  }
  fpu_set_rounding_direction(original);
  std::cout << (ok ? "PASS: " : "FAIL: ") << "rounding_lifetimes\n";
  return ok;
#else
  std::cout << "SKIP: rounding_lifetimes (no configured FPU control)\n";
  return true;
#endif // PPL_CAN_CONTROL_FPU
}

} // namespace

/*!
  \brief Run the initialization1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
int
main() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  install_gmp_allocation_counter();
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
  const std::array<Test, 11 + PPL_SUPPORTED_FLOAT + PPL_SUPPORTED_DOUBLE +
                           PPL_SUPPORTED_LONG_DOUBLE
#ifdef PPL_THREAD_SAFE
                           + 1
#endif
                   >
    tests = {
      {{"integer_division_allocations", integer_division_allocations},
       {"native_integer_copy_construction", native_integer_copy_construction},
#if PPL_SUPPORTED_FLOAT
       {"native_float_special_and_copy_construction",
        special_native_construction<float>},
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
       {"native_double_special_and_copy_construction",
        special_native_construction<double>},
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
       {"native_long_double_special_and_copy_construction",
        special_native_construction<long double>},
#endif // PPL_SUPPORTED_LONG_DOUBLE
       {"coefficient_and_expression_constants",
        coefficient_and_expression_constants},
       {"constraint_and_generator_descriptions",
        constraint_and_generator_descriptions},
       {"congruence_and_grid_generator_descriptions",
        congruence_and_grid_generator_descriptions},
       {"strict_points_closure_points_and_rays",
        strict_points_closure_points_and_rays},
       {"zero_dimensional_constants", zero_dimensional_constants},
       {"nested_initializers_preserve_live_models",
        nested_initializers_preserve_live_models},
       {"independent_projection_after_initialization",
        independent_projection_after_initialization},
       {"thread_initialize_preserves_active_thread_state",
        thread_initialize_preserves_active_thread_state},
       {"balanced_thread_lifetimes_rebuild_independent_models",
        balanced_thread_lifetimes_rebuild_independent_models}
#ifdef PPL_THREAD_SAFE
       ,
       {"manual_worker_lifetimes_isolate_state",
        manual_worker_lifetimes_isolate_state}
#endif
      }};
  bool ok = true;
  for (const Test& test : tests) {
    ok = run_lifetime(test) && ok;
  }
  ok = rounding_lifetimes() && ok;
  return ok ? 0 : 1;
}
