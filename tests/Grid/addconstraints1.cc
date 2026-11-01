/* Test adding constraints to a grid.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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

#include "ppl_test.hh"

namespace {

// add_constraints(1 == 0) to an empty 0-dimensional grid
/*! addconstraints1 behavior checks.
 * @verifies PPL-SPEC-001278
 */
bool
false_constraint_system_preserves_empty_zero_dimensional_grid() {

  Grid gr(0, EMPTY);

  print_congruences(gr, "*** gr ***");

  Constraint_System cs;
  cs.insert(Linear_Expression(1) == 0);

  gr.add_constraints(cs);

  Grid known_gr(0, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_constraints(cs) ***");

  return ok;
}

// add_constraints
/*! addconstraints1 behavior checks.
 * @verifies PPL-SPEC-001278
 */
bool
add_lower_dimensional_coordinate_equality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(B == 0);

  Grid gr(3);

  print_congruences(gr, "*** gr ***");

  gr.add_constraints(cs);

  Grid known_gr(3);
  known_gr.add_congruence((B == 0) / 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_constraints(cs) ***");

  return ok;
}

// add_constraints, resulting grid empty.
/*! addconstraints1 behavior checks.
 * @verifies PPL-SPEC-001278
 */
bool
empty_constraint_system_preserves_universe() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;

  Grid gr(3);

  print_congruences(gr, "*** gr ***");

  gr.add_constraints(cs);

  Grid known_gr(3);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_constraints(cs) ***");

  return ok;
}

// add_constraints with inconsistency
/*! addconstraints1 behavior checks.
 * @verifies PPL-SPEC-001278
 */
bool
add_coordinate_equality_to_universe() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(A == 0);

  Grid gr(3);

  print_congruences(gr, "*** gr ***");

  gr.add_constraints(cs);

  Grid known_gr(3);
  known_gr.add_congruence((A %= 0) / 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cs) ***");

  return ok;
}

// add_constraints with inconsistency
/*! addconstraints1 behavior checks.
 * @verifies PPL-SPEC-001278
 */
bool
inconsistent_constant_constraint_makes_grid_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(Linear_Expression(1) >= 3);

  Grid gr(3);

  print_congruences(gr, "*** gr ***");

  gr.add_constraints(cs);

  Grid known_gr(3, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_recycled_congruences(cs) ***");

  return ok;
}

// refine_with_constraints
/*! addconstraints1 behavior checks.
 * @verifies PPL-SPEC-001278
 */
bool
refinement_with_false_constant_makes_grid_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(B >= 3);
  cs.insert(0*B >= 7);

  Grid gr(3);

  print_congruences(gr, "*** gr ***");

  gr.refine_with_constraints(cs);

  Grid known_gr(3, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.refine_with_constraints(cs) ***");

  return ok;
}

// add_recycled_constraints
/*! addconstraints1 behavior checks.
 * @verifies PPL-SPEC-001278
 */
bool
recycle_scaled_coupled_equality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(2*C == 6*D);

  Grid gr(4);

  print_congruences(gr, "*** gr ***");

  gr.add_recycled_constraints(cs);

  Grid known_gr(4);
  known_gr.add_congruence((C == 3*D) / 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_recycled_constraints(cs) ***");

  return ok;
}


// add_recycled_constraints(cs) -- space dimension exception
/*! addconstraints1 behavior checks.
 * @verifies PPL-SPEC-001278
 */
bool
recycled_constraints_reject_oversized_system() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B == 0);

  Grid gr(1);

  try {
    gr.add_recycled_constraints(cs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// add_constraints(cs) -- space dimension exception
/*! addconstraints1 behavior checks.
 * @verifies PPL-SPEC-001278
 */
bool
copied_constraints_reject_oversized_system() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B == 0);

  Grid gr(1);

  try {
    gr.add_constraints(cs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// add_recycled_constraints(cs) -- space dimension exception
/*! addconstraints1 behavior checks.
 * @verifies PPL-SPEC-001278
 */
bool
recycled_coupled_equality_reports_dimension_mismatch() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B == 0);

  Grid gr(1);

  try {
    gr.add_recycled_constraints(cs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Construct a congruence system from a constraint system
/*! addconstraints1 behavior checks.
 * @verifies PPL-SPEC-001278
 */
bool
copied_equalities_match_individual_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(B == 0);
  cs.insert(2*C + A == 3);

  Congruence_System cgs(cs);

  Grid gr(3);
  Grid gr1(3);

  gr.add_constraints(cs);
  gr1.add_congruences(cgs);
  print_congruences(gr, "*** gr.add_constraints(cs) ***");
  print_congruences(gr1, "*** gr1.add_congruences(cgs) ***");
  bool ok = (gr1 == gr);

  Grid known_gr(3);
  known_gr.add_congruence((B == 0) / 0);
                          known_gr.add_congruence((2*C + A == 3) / 0);

  ok &= (gr == known_gr);

  print_congruences(gr, "*** gr.add_constraints(cs) ***");

  return ok;
}

// add_constraints(cs) -- non-equality constraint in constraint system.
/*! addconstraints1 behavior checks.
 * @verifies PPL-SPEC-001278
 */
bool
reject_inequality_with_matching_grid_dimension() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B == 0);
  cs.insert(A + B >= 0);

  // Match dimensions so that the inequality is the reason for rejection.
  Grid gr(2);

  try {
    gr.add_constraints(cs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}


/*! @verifies PPL-SPEC-001277
    @verifies PPL-SPEC-001278 */
bool
equality_insertions_preserve_scaled_rational_intersections() {
  const Variable x(0), y(1), z(2);
  for (dimension_type n : {3, 6}) {
    for (auto target : {DENSE, SPARSE}) {
      for (auto source : {DENSE, SPARSE}) {
        for (unsigned history = 0; history != 3; ++history) {
          for (unsigned form = 0; form != 3; ++form) {
            Congruence_System initial(n, target);
            initial.insert((2*x == 1) / 0);
            Grid value(initial, Recycle_Input());
            if (history == 1) {
              value.add_grid_generator(grid_point(x, 2));
            } else if (history == 2) {
              value.minimized_congruences();
            }
            Constraint_System input(source);
            input.insert(-4*y + 2*x == -2);
            input.insert(2*z + y == 2);
            std::ostringstream before;
            input.ascii_dump(before);
            if (form == 0) {
              for (const auto& row : input) {
                value.add_constraint(row);
              }
            } else if (form == 1) {
              value.add_constraints(input);
            } else {
              value.add_recycled_constraints(input);
            }
            // The intersection fixes (x,y,z)=(1/2,3/4,5/8).
            Grid_Generator_System generators(n);
            generators.insert(grid_point(4*x + 6*y + 5*z, 8));
            for (dimension_type i = 3; i < n; ++i) {
              generators.insert(grid_line(Variable(i)));
            }
            std::ostringstream after;
            if (form != 2) {
              input.ascii_dump(after);
            }
            if (!value.OK() || value != Grid(generators)
                || value.space_dimension() != n
                || (form != 2 && before.str() != after.str())) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001277
    @verifies PPL-SPEC-001278 */
bool
zero_dimensional_equalities_and_supported_inequalities_keep_their_meaning() {
  for (bool empty : {false, true}) {
    for (bool truth : {false, true}) {
      Grid value(0, empty ? EMPTY : UNIVERSE);
      const Constraint equality(Linear_Expression(truth ? 0 : 1) == 0);
      value.add_constraint(equality);
      if (!value.OK() || value.is_empty() != (empty || !truth)) {
        return false;
      }
    }
  }
  const Variable x(0);
  Grid value(1);
  value.add_constraint(Linear_Expression(1) >= 0);
  if (!value.is_universe()) {
    return false;
  }
  bool rejected = false;
  try {
    value.add_constraint(x >= 0);
  } catch (const std::invalid_argument&) {
    rejected = true;
  }
  if (!rejected) {
    return false;
  }
  Grid other(1);
  other.add_constraint(Linear_Expression(-1) >= 0);
  return other.is_empty() && other.OK();
}

/*! @verifies PPL-SPEC-001278 */
bool
recycled_systems_preserve_constant_and_inequality_handling() {
  const Variable x(0), y(1);
  for (auto representation : {DENSE, SPARSE}) {
    for (dimension_type dimension : {0, 2}) {
      for (bool empty : {false, true}) {
        for (bool truth : {false, true}) {
          for (bool equality : {false, true}) {
            Constraint_System donor(representation);
            donor.set_space_dimension(dimension);
            const Linear_Expression constant(truth ? 0 : -1);
            donor.insert(equality ? constant == 0 : constant >= 0);
            Grid value(dimension, empty ? EMPTY : UNIVERSE);
            value.add_recycled_constraints(donor);
            if (!value.OK() || value.space_dimension() != dimension
                || value.is_empty() != (empty || !truth)) {
              return false;
            }
          }
        }
      }
    }
    for (bool strict : {false, true}) {
      Constraint_System donor(representation);
      donor.insert(x == 0);
      donor.insert(strict ? y > 0 : y >= 0);
      Grid value(2);
      bool rejected = false;
      try {
        value.add_recycled_constraints(donor);
      } catch (const std::invalid_argument&) {
        rejected = true;
      }
      // A consumed donor and a receiver after an exception are destroyed
      // without querying their state.
      if (!rejected) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(false_constraint_system_preserves_empty_zero_dimensional_grid);
  DO_TEST(add_lower_dimensional_coordinate_equality);
  DO_TEST(empty_constraint_system_preserves_universe);
  DO_TEST(add_coordinate_equality_to_universe);
  DO_TEST(inconsistent_constant_constraint_makes_grid_empty);
  DO_TEST(refinement_with_false_constant_makes_grid_empty);
  DO_TEST(recycle_scaled_coupled_equality);
  DO_TEST(recycled_constraints_reject_oversized_system);
  DO_TEST(copied_constraints_reject_oversized_system);
  DO_TEST(recycled_coupled_equality_reports_dimension_mismatch);
  DO_TEST(copied_equalities_match_individual_congruences);
  DO_TEST(reject_inequality_with_matching_grid_dimension);
  DO_TEST(equality_insertions_preserve_scaled_rational_intersections);
  DO_TEST(zero_dimensional_equalities_and_supported_inequalities_keep_their_meaning);
  DO_TEST(recycled_systems_preserve_constant_and_inequality_handling);
END_MAIN
