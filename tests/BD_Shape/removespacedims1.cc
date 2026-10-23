/* Remove some variables from the space.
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

/*! @verifies PPL-SPEC-001105 */
bool
remove_intermediate_axes_preserves_implied_bounds() {
  // Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);
  Variable x6(5);

  TBD_Shape bds(6);
  bds.add_constraint(x2 - x3 <= 0);
  bds.add_constraint(x3 <= 2);
  bds.add_constraint(x6 - x5 <= 2);
  bds.add_constraint(x5 <= 3);

  print_constraints(bds, "*** bds ***");

  // This is the set of the variables that we want to remove.
  Variables_Set to_be_removed;
  to_be_removed.insert(x3);
  to_be_removed.insert(x5);

  bds.remove_space_dimensions(to_be_removed);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(x2 <= 2);
  known_result.add_constraint(x4 <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.remove_space_dimensions({x3, x5}) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001105 */
bool
remove_every_axis_of_nonempty_shape() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);
  Variable x6(5);
  Variable x7(6);
  Variable x8(7);

  TBD_Shape bds(8);
  bds.add_constraint(x7 - x3 <= 0);
  bds.add_constraint(x1 <= 2);
  bds.add_constraint(x4 - x8 <= 2);
  bds.add_constraint(x5 <= 7);
  bds.add_constraint(x2 <= 10);
  bds.add_constraint(x6 - x8 <= 4);

  print_constraints(bds, "*** bds ***");

  // This is the set of the variables that we want to remove.
  Variables_Set to_be_removed;
  to_be_removed.insert(x1);
  to_be_removed.insert(x2);
  to_be_removed.insert(x3);
  to_be_removed.insert(x4);
  to_be_removed.insert(x5);
  to_be_removed.insert(x6);
  to_be_removed.insert(x7);
  to_be_removed.insert(x8);

  bds.remove_space_dimensions(to_be_removed);

  BD_Shape<mpq_class> known_result(0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.remove_space_dimensions"
                    "({x1, x2, x3, x4, x5, x6, x7, x8}) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001105 */
bool
removing_contradictory_axes_preserves_emptiness() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);

  TBD_Shape bds(4);
  bds.add_constraint(x1 - x2 <=1);
  bds.add_constraint(x2 - x3 <= -2);
  bds.add_constraint(x3 - x1 <= 0);
  bds.add_constraint(x2 >= 5);
  bds.add_constraint(x4 >= 3);

  print_constraints(bds, "*** bds ***");

  Variables_Set to_be_removed;
  to_be_removed.insert(x1);
  to_be_removed.insert(x3);
  to_be_removed.insert(x4);

  bds.remove_space_dimensions(to_be_removed);

  BD_Shape<mpq_class> known_result(1, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.remove_space_dimensions({x1, x3, x4}) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001105 */
bool
remove_higher_axes_down_to_zero_dimensions() {
  Variable x1(0);
  Variable x2(1);

  TBD_Shape bds(2);
  bds.add_constraint(x1 <= 2);
  bds.add_constraint(x2 <= 10);

  print_constraints(bds, "*** bds ***");

  bds.remove_higher_space_dimensions(0);

  BD_Shape<mpq_class> known_result(0, UNIVERSE);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.remove_higher_space_dimensions(0) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001105 */
bool
remove_higher_axes_preserves_hidden_emptiness() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);

  TBD_Shape bds(4);
  bds.add_constraint(x1 - x2 <=1);
  bds.add_constraint(x2 - x3 <= -2);
  bds.add_constraint(x3 - x1 <= 0);
  bds.add_constraint(x2 >= 5);
  bds.add_constraint(x4 >= 3);

  print_constraints(bds, "*** bds ***");

  bds.remove_higher_space_dimensions(1);

  BD_Shape<mpq_class> known_result(1, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.remove_higher_space_dimensions(1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001105 */
bool
remove_suffix_preserves_prefix_constraints() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);

  TBD_Shape bds(5);
  bds.add_constraint(x1 - x2 <=1);
  bds.add_constraint(x2 - x3 <= 2);
  bds.add_constraint(x3 - x1 <= 0);
  bds.add_constraint(x2 >= 5);
  bds.add_constraint(x4 >= 3);
  bds.add_constraint(x5 - x3 == 2);

  print_constraints(bds, "*** bds ***");

  bds.remove_higher_space_dimensions(3);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x1 - x2 <=1);
  known_result.add_constraint(x2 - x3 <= 2);
  known_result.add_constraint(x3 - x1 <= 0);
  known_result.add_constraint(x2 >= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.remove_higher_space_dimensions(3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001105 */
bool
removing_empty_suffix_is_identity() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);

  TBD_Shape bds(3);
  bds.add_constraint(x1 - x2 <=1);
  bds.add_constraint(x2 - x3 <= 2);
  bds.add_constraint(x3 - x1 <= 0);
  bds.add_constraint(x2 >= 5);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds);

  bds.remove_higher_space_dimensions(3);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.remove_higher_space_dimensions(3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001105 */
bool
reject_suffix_start_beyond_space_dimension() {
  TBD_Shape bds(5);

  try {
    // This is an invalid use of the method
    // BD_Shape::remove_higher_dimensions(n): it is illegal to erase
    // a variable that is not in the space of the polyhedron.
    bds.remove_higher_space_dimensions(7);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001105 */
bool
reject_stale_axis_after_previous_projection() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x <= 3);
  cs.insert(y - z <= 2);
  TBD_Shape bds(cs);

  Variables_Set to_be_removed;
  to_be_removed.insert(z);

  bds.remove_space_dimensions(to_be_removed);

  try {
    to_be_removed.insert(x);
    // This is an incorrect use use of method
    // BD_Shape::remove_dimensions(to_be_remove).
    // Here the set `to_be_removed' still contains variable `z'.
    // This variable is now beyond the space dimension,
    // so that a dimension-incompatibility exception is obtained.
    bds.remove_space_dimensions(to_be_removed);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001105 */
bool
remove_suffix_after_constraint_minimization() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);

  Constraint_System cs;
  cs.insert(x1 - x2 <= 1);
  cs.insert(x2 - x3 <= 3);
  cs.insert(x3 - x1 <= 0);
  cs.insert(x2 >= 6);
  cs.insert(x4 >= 4);
  cs.insert(x5 - x3 == 3);
  TBD_Shape bds(cs);

  print_constraints(bds, "*** bds ***");

  cs = bds.minimized_constraints();
  bds.remove_higher_space_dimensions(3);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x1 - x2 <=1);
  known_result.add_constraint(x2 - x3 <= 3);
  known_result.add_constraint(x3 - x1 <= 0);
  known_result.add_constraint(x2 >= 6);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.remove_higher_space_dimensions(3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001105 */
bool
remove_explicit_suffix_set_after_minimization() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);

  Constraint_System cs;
  cs.insert(x1 - x2 <= 1);
  cs.insert(x2 - x3 <= 3);
  cs.insert(x3 - x1 <= 0);
  cs.insert(x2 >= 6);
  cs.insert(x4 >= 4);
  cs.insert(x5 - x3 == 3);
  TBD_Shape bds(cs);

  print_constraints(bds, "*** bds ***");

  Variables_Set to_be_removed;
  to_be_removed.insert(x4);
  to_be_removed.insert(x5);

  cs = bds.minimized_constraints();
  bds.remove_space_dimensions(to_be_removed);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x1 - x2 <=1);
  known_result.add_constraint(x2 - x3 <= 3);
  known_result.add_constraint(x3 - x1 <= 0);
  known_result.add_constraint(x2 >= 6);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.remove_space_dimensions({x4, x5}) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001105 */
bool
empty_dimension_removal_preserves_lazy_and_reduced_affine_bands() {
  using Shape = BD_Shape<mpq_class>;
  const Variable A(0), B(1), C(2), D(3);
  Shape source(4);
  source.add_constraint(A - B == 2);
  source.add_constraint(C - B >= 1);
  source.add_constraint(C - B <= 3);
  C_Polyhedron literal(4, EMPTY);
  literal.add_generator(point(2*A + C));
  literal.add_generator(point(2*A + 3*C));
  literal.add_generator(line(A + B + C));
  literal.add_generator(line(D));
  const Variables_Set none;
  for (unsigned history = 0; history != 3; ++history) {
    Shape actual(source);
    if (history == 1)
      (void) actual.minimized_constraints();
    else if (history == 2) {
      Shape cached(source);
      (void) cached.constraints();
      actual = cached;
    }
    const Shape saved(actual);
    const dimension_type dimension = actual.space_dimension();
    actual.remove_space_dimensions(none);
    actual.remove_space_dimensions(none);
    if (actual.space_dimension() != dimension || actual != saved
        || C_Polyhedron(actual.constraints()) != literal || !actual.OK())
      return false;
  }
  // Empty removal is also the only legal removal in zero dimensions.
  for (dimension_type dimension : {dimension_type(0), dimension_type(3)}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      Shape actual(dimension, kind);
      const Shape saved(actual);
      actual.remove_space_dimensions(none);
      if (actual != saved || actual.space_dimension() != dimension
          || !actual.OK())
        return false;
    }
  }
  return C_Polyhedron(source.constraints()) == literal && source.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(remove_intermediate_axes_preserves_implied_bounds);
  DO_TEST(remove_every_axis_of_nonempty_shape);
  DO_TEST(removing_contradictory_axes_preserves_emptiness);
  DO_TEST(remove_higher_axes_down_to_zero_dimensions);
  DO_TEST(remove_higher_axes_preserves_hidden_emptiness);
  DO_TEST(remove_suffix_preserves_prefix_constraints);
  DO_TEST(removing_empty_suffix_is_identity);
  DO_TEST(reject_suffix_start_beyond_space_dimension);
  DO_TEST(reject_stale_axis_after_previous_projection);
  DO_TEST(remove_suffix_after_constraint_minimization);
  DO_TEST(remove_explicit_suffix_set_after_minimization);
  DO_TEST(empty_dimension_removal_preserves_lazy_and_reduced_affine_bands);
END_MAIN
