/* Test Pointset_Powerset<PH>::is_universe().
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

// Powerset of C polyhedra: is_universe().
/*!
 * @verifies PPL-SPEC-001399
 */
bool
zero_dimensional_universe_detected_after_disjunct_insertion() {
  Pointset_Powerset<C_Polyhedron> ps(0, EMPTY);
  bool b = !ps.is_universe();

  ps.add_disjunct(C_Polyhedron(0));
  bool b1 = ps.is_universe();
  return b && b1;
}

// Powerset of NNC polyhedra: is_universe().
/*!
 * @verifies PPL-SPEC-001399
 */
bool
strict_halfline_disjunction_is_not_universal() {
  Variable x(0);
  Constraint_System cs;
  Pointset_Powerset<NNC_Polyhedron> ps(1, EMPTY);

  cs.clear();
  cs.insert(x > 0);
  cs.insert(x <= 1);
  ps.add_disjunct(NNC_Polyhedron(cs));

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x < 1);
  ps.add_disjunct(NNC_Polyhedron(cs));

  bool b = !ps.is_universe();
  return b;
}

// Powerset of C polyhedra: is_universe().
/*!
 * @verifies PPL-SPEC-001399
 */
bool
universal_disjunct_makes_positive_dimensional_union_universal() {
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);
  bool b = !ps.is_universe();

  ps.add_disjunct(C_Polyhedron(1));

  bool b1 = ps.is_universe();
  return b && b1;
}

// Powerset of grids: is_universe().
/*!
 * @verifies PPL-SPEC-001399
 */
bool
periodic_grid_union_becomes_universal_with_free_grid() {
  Variable A(0);
  Variable B(1);
  Pointset_Powerset<Grid> ps(2, EMPTY);
  bool b0 = !ps.is_universe();

  Grid g(2);
  g.add_congruence((A %= 0) / 2);
  ps.add_disjunct(g);
  bool b1 = !ps.is_universe();

  g = Grid(2);
  g.add_congruence((A + B %= 0) / 2);
  ps.add_disjunct(g);
  bool b2 = !ps.is_universe();

  g = Grid(2);
  ps.add_disjunct(g);
  bool b3 = ps.is_universe();

  return b0 && b1 && b2 && b3;
}

// A late universe disjunct absorbs the preceding proper components.
/*!
  @verifies PPL-SPEC-001399
*/
template <typename PH>
bool
check_universe_disjunct_reduction() {
  const Variable A(0);
  PH point_shape(1);
  point_shape.add_constraint(A == 0);
  PH interval(1);
  interval.add_constraint(A >= 2);
  interval.add_constraint(A <= 3);
  const PH universe(1);
  Pointset_Powerset<PH> ps(1, EMPTY);
  ps.add_disjunct(point_shape);
  ps.add_disjunct(interval);
  ps.add_disjunct(universe);
  if (ps.size() != 3 || !ps.OK() || !ps.is_universe()) {
    return false;
  }

  ps.omega_reduce();
  const Pointset_Powerset<PH> known_result(1, UNIVERSE);
  return ps.space_dimension() == 1 && ps.size() == 1 && ps.OK()
    && ps == known_result && ps.is_universe();
}

/*!
  @verifies PPL-SPEC-001399
*/
bool
universe_disjunct_reduction() {
  return check_universe_disjunct_reduction<C_Polyhedron>()
    && check_universe_disjunct_reduction<NNC_Polyhedron>();
}

// A contained point makes the representation unreduced, but stays proper.
/*!
  @verifies PPL-SPEC-001399
*/
template <typename PH>
bool
check_proper_unreduced_disjunction() {
  const Variable A(0);
  PH point_shape(1);
  point_shape.add_constraint(A == 0);
  PH first_interval(1);
  first_interval.add_constraint(A >= -1);
  first_interval.add_constraint(A <= 1);
  PH second_interval(1);
  second_interval.add_constraint(A >= 2);
  second_interval.add_constraint(A <= 3);
  Pointset_Powerset<PH> ps(1, EMPTY);
  ps.add_disjunct(point_shape);
  ps.add_disjunct(first_interval);
  ps.add_disjunct(second_interval);
  if (ps.size() != 3 || !ps.OK() || ps.is_universe()) {
    return false;
  }

  Pointset_Powerset<PH> known_result(1, EMPTY);
  known_result.add_disjunct(first_interval);
  known_result.add_disjunct(second_interval);
  ps.omega_reduce();
  return ps.space_dimension() == 1 && ps.size() == 2 && ps.OK()
    && ps == known_result && !ps.is_universe();
}

/*!
  @verifies PPL-SPEC-001399
*/
bool
proper_unreduced_disjunction() {
  return check_proper_unreduced_disjunction<C_Polyhedron>()
    && check_proper_unreduced_disjunction<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_universe_detected_after_disjunct_insertion);
  DO_TEST(strict_halfline_disjunction_is_not_universal);
  DO_TEST(universal_disjunct_makes_positive_dimensional_union_universal);
  DO_TEST(periodic_grid_union_becomes_universal_with_free_grid);
  DO_TEST(universe_disjunct_reduction);
  DO_TEST(proper_unreduced_disjunction);
END_MAIN
