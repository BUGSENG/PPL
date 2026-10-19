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
site: http://bugseng.com/products/ppl/ . */

// This translation unit owns the whole library lifetime.  A test helper
// compiled with automatic initialization would invalidate these checks.
#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl_header.hh"
#include <array>
#include <exception>
#include <iostream>
#include <type_traits>

using namespace Parma_Polyhedra_Library;

namespace {

bool
coefficient_and_expression_constants() {
  const Variable A(0), B(1), C(2);
  const Coefficient seventeen(17);
  Linear_Expression expression = 3*A - 2*B + seventeen;
  expression.set_space_dimension(3);
  const Linear_Expression copy(expression);
  Linear_Expression zero;
  zero.set_space_dimension(3);
  return Coefficient_zero() == 0 && Coefficient_one() == 1
    && expression.coefficient(A) == 3 && expression.coefficient(B) == -2
    && expression.coefficient(C) == 0
    && expression.inhomogeneous_term() == 17 && expression.is_equal_to(copy)
    && zero.is_zero() && expression.OK() && copy.OK() && zero.OK();
}

bool
constraint_and_generator_descriptions() {
  const Variable A(0), B(1);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(B >= 0);
  constraints.insert(3*A + 2*B <= 6);
  const C_Polyhedron actual(constraints);
  Generator_System vertices;
  vertices.insert(point(0*B));
  vertices.insert(point(2*A));
  vertices.insert(point(3*B));
  const C_Polyhedron expected(vertices);
  // The intercept triangle has vertices (0,0), (2,0) and (0,3).
  return actual == expected && actual.space_dimension() == 2
    && actual.affine_dimension() == 2 && actual.OK() && expected.OK()
    && constraints.OK() && vertices.OK();
}

bool
congruence_and_grid_generator_descriptions() {
  const Variable A(0), B(1), C(2);
  Congruence_System congruences;
  congruences.insert((B - 2*A %= -2) / 0);
  congruences.insert((A %= 1) / 2);
  congruences.set_space_dimension(3);
  const Grid actual(congruences);
  Grid_Generator_System generators;
  generators.insert(grid_point(A));
  generators.insert(parameter(2*A + 4*B));
  generators.insert(grid_line(C));
  const Grid expected(generators);
  // (A,B,C)=(1+2k,4k,t), where k is integral and t is real.
  return actual == expected && actual.space_dimension() == 3
    && actual.affine_dimension() == 2 && actual.OK() && expected.OK()
    && congruences.OK() && generators.OK();
}

bool
strict_points_closure_points_and_rays() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(closure_point(0*B));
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
  return actual == expected && !actual.is_topologically_closed()
    && actual.OK() && expected.OK() && !actual.contains(origin);
}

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
  return closed_empty.is_empty() && nnc_empty.is_empty()
    && grid_empty.is_empty()
    && closed_universe.is_universe() && nnc_universe.is_universe()
    && grid_universe.is_universe() && from_constraints == closed_universe
    && from_generators == nnc_empty && from_congruences == grid_universe
    && from_grid_generators == grid_empty && closed_empty.OK()
    && closed_universe.OK() && nnc_empty.OK() && nnc_universe.OK()
    && grid_empty.OK() && grid_universe.OK();
}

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
      if (!coefficient_and_expression_constants()
          || !congruence_and_grid_generator_descriptions()) {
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
  expected_vertices.insert(point(2*A + B));
  expected_vertices.insert(point(3*A + 2*B));
  const C_Polyhedron expected(expected_vertices);
  return model == expected && model.OK() && original.OK();
}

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
  return model == expected && model.space_dimension() == 2
    && model.OK() && expected.OK();
}


void
thread_local_variable_name(std::ostream& stream, const Variable variable) {
  stream << "axis" << variable.id();
}

bool
thread_initialize_preserves_active_thread_state() {
  const unsigned saved_precision = irrational_precision();
  Variable::output_function_type* const saved_output
    = Variable::get_output_function();
  // Only reference-returning coefficients expose a storage identity.
  const auto identity = [](auto&& value) -> const Coefficient* {
    if constexpr (std::is_lvalue_reference<decltype(value)>::value)
      return &value;
    else
      return nullptr;
  };
  const Coefficient* const zero = identity(Coefficient_zero());
  set_irrational_precision(96);
  Variable::set_output_function(thread_local_variable_name);
  thread_initialize();
  thread_initialize();
  const bool retained = irrational_precision() == 96
    && Variable::get_output_function() == thread_local_variable_name
    && identity(Coefficient_zero()) == zero;
  Variable::set_output_function(saved_output);
  set_irrational_precision(saved_precision);
  return retained && coefficient_and_expression_constants()
    && independent_projection_after_initialization();
}

bool
balanced_thread_lifetimes_rebuild_independent_models() {
  for (unsigned cycle = 0; cycle != 3; ++cycle) {
    // Each helper destroys all its PPL objects before the next finalization.
    thread_finalize();
    thread_initialize();
    if (!coefficient_and_expression_constants()
        || !constraint_and_generator_descriptions()
        || !congruence_and_grid_generator_descriptions()
        || !strict_points_closure_points_and_rays()
        || !zero_dimensional_constants())
      return false;
  }
  // Leave the thread active for the enclosing global lifetime's finalizer.
  return true;
}

struct Test {
  const char* name;
  bool (*run)();
};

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
    ok = test.run();
  }
  catch (const std::exception& error) {
    std::cerr << test.name << ": " << error.what() << '\n';
  }
  if (initialized) {
    finalize();
  }
#if PPL_CAN_CONTROL_FPU
  ok = ok && fpu_get_rounding_direction() == before;
#endif // PPL_CAN_CONTROL_FPU
  std::cout << (ok ? "PASS: " : "FAIL: ") << test.name << '\n';
  return ok;
}

bool
rounding_lifetimes() {
#if PPL_CAN_CONTROL_FPU
  const fpu_rounding_direction_type original = fpu_get_rounding_direction();
  const std::array<Rounding_Dir, 2> modes = {{ROUND_UP, ROUND_DOWN}};
  bool ok = true;
  for (const Rounding_Dir mode : modes) {
    const auto initial = round_fpu_dir(mode);
    fpu_set_rounding_direction(initial);
    initialize();
    ok = ok && fpu_get_rounding_direction()
      == round_fpu_dir(ROUND_UP);
    {
      const Init nested;
      restore_pre_PPL_rounding();
      ok = ok && fpu_get_rounding_direction() == initial;
      set_rounding_for_PPL();
      ok = ok && fpu_get_rounding_direction()
        == round_fpu_dir(ROUND_UP);
    }
    ok = ok && fpu_get_rounding_direction()
      == round_fpu_dir(ROUND_UP);
    finalize();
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

int
main() {
  const std::array<Test, 9> tests = {{
    {"coefficient_and_expression_constants",
     coefficient_and_expression_constants},
    {"constraint_and_generator_descriptions",
     constraint_and_generator_descriptions},
    {"congruence_and_grid_generator_descriptions",
     congruence_and_grid_generator_descriptions},
    {"strict_points_closure_points_and_rays",
     strict_points_closure_points_and_rays},
    {"zero_dimensional_constants",
     zero_dimensional_constants},
    {"nested_initializers_preserve_live_models",
     nested_initializers_preserve_live_models},
    {"independent_projection_after_initialization",
     independent_projection_after_initialization},
    {"thread_initialize_preserves_active_thread_state",
     thread_initialize_preserves_active_thread_state},
    {"balanced_thread_lifetimes_rebuild_independent_models",
     balanced_thread_lifetimes_rebuild_independent_models}
  }};
  bool ok = true;
  for (const Test& test : tests) {
    ok = run_lifetime(test) && ok;
  }
  ok = rounding_lifetimes() && ok;
  return ok ? 0 : 1;
}
