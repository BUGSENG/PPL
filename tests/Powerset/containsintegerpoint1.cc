/* Test Pointset_Powerset<PH>::contains_integer_point(),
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

// Powerset of C polyhedra: contains_integer_point() returns false.
/*!
 * @verifies PPL-SPEC-001401
 */
bool
fractional_box_strip_has_no_integer_point() {
  Variable x(0);
  Variable y(1);

  Pointset_Powerset<C_Polyhedron> ps(2);
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(4*y <= 3);
  cs.insert(4*y >= 1);

  ps.refine_with_constraints(cs);

  bool contains = ps.contains_integer_point();

  print_constraints(ps, "*** ps ***");
  nout << "ps.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

// Powerset of C polyhedra: contains_integer_point() returns true.
/*!
 * @verifies PPL-SPEC-001401
 */
bool
unbounded_difference_halfspace_contains_integer_point() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Pointset_Powerset<C_Polyhedron> ps(3);
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(4*z - 4*y >= 3);

  ps.refine_with_constraints(cs);

  print_constraints(ps, "*** ps ***");

  bool contains = ps.contains_integer_point();

  nout << "ps.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

// Empty 0-dimensional powerset of C polyhedra: contains_integer_point().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
zero_dimensional_empty_union_has_no_integer_point() {
  Pointset_Powerset<C_Polyhedron> ps(0, EMPTY);

  print_constraints(ps, "*** ps ***");

  bool contains = ps.contains_integer_point();

  nout << "ps.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

// Universe 0-dimensional powerset of C polyhedra: contains_integer_point().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
zero_dimensional_universal_union_contains_integer_tuple() {
  Pointset_Powerset<C_Polyhedron> ps(0);

  bool contains = ps.contains_integer_point();

  print_constraints(ps, "*** ps ***");

  nout << "ps.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

// Empty 1-dimensional powerset of C polyhedra: contains_integer_point().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
scalar_contradiction_empties_integer_point_candidates() {
  Pointset_Powerset<C_Polyhedron> ps(1);

  ps.refine_with_constraint(Linear_Expression(0) == 1);

  bool contains = ps.contains_integer_point();

  print_constraints(ps, "*** ps ***");

  nout << "ps.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

} // namespace

BEGIN_MAIN
  DO_TEST(fractional_box_strip_has_no_integer_point);
  DO_TEST(unbounded_difference_halfspace_contains_integer_point);
  DO_TEST(zero_dimensional_empty_union_has_no_integer_point);
  DO_TEST(zero_dimensional_universal_union_contains_integer_tuple);
  DO_TEST(scalar_contradiction_empties_integer_point_candidates);
END_MAIN
