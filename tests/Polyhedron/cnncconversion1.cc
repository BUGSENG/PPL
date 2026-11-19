/* Test conversions between C_Polyhedron and NNC_Polyhedron.
   Copyright (C) 2001-2010 Roberto Bagnara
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

#include "ppl_test.hh"

namespace {

/*!
  \brief Check closed to nnc conversion preserves halfspaces.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001322
*/
bool
closed_to_nnc_conversion_preserves_halfspaces() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A - B >= 0);
  ph1.add_constraint(A >= 0);

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(ph1);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(A - B >= 0);
  known_result.add_constraint(A >= 0);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** ph2 ***");

  return ok;
}

/*!
  \brief Check nnc to closed conversion relaxes strict bound.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001322
*/
bool
nnc_to_closed_conversion_relaxes_strict_bound() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(3);
  ph1.add_constraint(x >= 5);
  ph1.add_constraint(y > x - 3);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(ph1);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(3);
  known_result.add_constraint(x >= 5);
  known_result.add_constraint(y >= x - 3);

  return ph2 == known_result;
}

/*!
  \brief Check close open triangle.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001322
*/
bool
close_open_triangle() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(A < 2);
  ph1.add_constraint(B > 0);
  ph1.add_constraint(A - B > 0);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(ph1);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(2);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A - B >= 0);

  return ph2 == known_result;
}

/*!
  \brief Check convert universe with polynomial complexity.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001322
*/
bool
convert_universe_with_polynomial_complexity() {

  C_Polyhedron ph(4, UNIVERSE);

  NNC_Polyhedron nnc_ph(ph, POLYNOMIAL_COMPLEXITY);

  NNC_Polyhedron known_result(4);

  bool ok = (known_result == nnc_ph);

  print_constraints(nnc_ph, "*** nnc_ph ***");

  return ok;
}

/*!
  \brief Check nnc to closed conversion preserves equalities and relaxes
  facets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001322
*/
bool
nnc_to_closed_conversion_preserves_equalities_and_relaxes_facets() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(A - B > 4);
  cs.insert(-C - D >= 0);
  cs.insert(A + B - C == 0);
  cs.insert(-A + B - C < 4);
  cs.insert(A - B - C + D > 1);
  NNC_Polyhedron ph(cs);

  C_Polyhedron c_ph(ph, SIMPLEX_COMPLEXITY);

  Constraint_System cs1;
  cs1.insert(A - B >= 4);
  cs1.insert(-C - D >= 0);
  cs1.insert(A + B - C == 0);
  cs1.insert(-A + B - C <= 4);
  cs1.insert(A - B - C + D >= 1);
  C_Polyhedron  known_result(cs1);

  bool ok = (known_result == c_ph);

  print_constraints(c_ph, "*** c_ph ***");

  return ok;
}


/*!
  \brief Check closed assignment includes triangle vertices.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001322
*/
bool
closed_assignment_includes_triangle_vertices() {
  const Variable x(0), y(1);
  C_Polyhedron donor(2);
  donor.add_constraint(x >= 0);
  donor.add_constraint(y >= 0);
  donor.add_constraint(x + y <= 1);
  NNC_Polyhedron target(2);
  target.add_constraint(x > 9);
  target.add_constraint(y < -7);
  target = donor;
  // A closed triangle is the convex hull of its three included vertices.
  Generator_System vertices;
  vertices.insert(point(0*x + 0*y));
  vertices.insert(point(x));
  vertices.insert(point(y));
  const NNC_Polyhedron expected(vertices);
  const Poly_Gen_Relation included = Poly_Gen_Relation::subsumes();
  return target == expected && target.space_dimension() == 2
    && target.relation_with(point(0*x + 0*y)).implies(included)
    && target.relation_with(point(x)).implies(included)
    && target.relation_with(point(y)).implies(included)
    && !target.relation_with(point(x + y)).implies(included)
    && target.is_topologically_closed() && donor.OK() && target.OK();
}

/*!
  \brief Check closed assignment replaces dimension and degenerate state.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001322
*/
bool
closed_assignment_replaces_dimension_and_degenerate_state() {
  const Variable x(0);
  NNC_Polyhedron target(2);
  target.add_constraint(x > 1);
  const C_Polyhedron empty(4, EMPTY);
  target = empty;
  if (target.space_dimension() != 4 || !target.is_empty() || !target.OK()) {
    return false;
  }
  const C_Polyhedron universe(3);
  target = universe;
  if (target.space_dimension() != 3 || !target.is_universe() || !target.OK()) {
    return false;
  }
  const C_Polyhedron zero_universe(0);
  target = zero_universe;
  if (target.space_dimension() != 0 || !target.is_universe() || !target.OK()) {
    return false;
  }
  const C_Polyhedron zero_empty(0, EMPTY);
  target = zero_empty;
  return target.space_dimension() == 0 && target.is_empty() && target.OK()
    && empty.is_empty() && universe.is_universe()
    && zero_universe.is_universe() && zero_empty.is_empty();
}

/*!
  \brief Check closed assignment owns an independent result.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001322
*/
bool
closed_assignment_owns_an_independent_result() {
  const Variable x(0), y(1);
  C_Polyhedron donor(2);
  donor.add_constraint(x == 2);
  donor.add_constraint(y == -3);
  NNC_Polyhedron target(1, EMPTY);
  target = donor;
  donor.add_constraint(x <= 1);
  if (!donor.is_empty()) {
    return false;
  }
  Generator_System singleton;
  singleton.insert(point(2*x - 3*y));
  const NNC_Polyhedron expected(singleton);
  if (target != expected || !target.OK()) {
    return false;
  }
  donor = C_Polyhedron(5);
  return target == expected && target.space_dimension() == 2
    && donor.space_dimension() == 5 && donor.is_universe() && target.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(closed_to_nnc_conversion_preserves_halfspaces);
  DO_TEST(nnc_to_closed_conversion_relaxes_strict_bound);
  DO_TEST(close_open_triangle);
  DO_TEST(convert_universe_with_polynomial_complexity);
  DO_TEST(nnc_to_closed_conversion_preserves_equalities_and_relaxes_facets);
  DO_TEST(closed_assignment_includes_triangle_vertices);
  DO_TEST(closed_assignment_replaces_dimension_and_degenerate_state);
  DO_TEST(closed_assignment_owns_an_independent_result);
END_MAIN
