/* Test Pointset_Powerset<PH>::BGP99_extrapolation_assign().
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
 * @verifies PPL-SPEC-001427
 */
bool
bounded_powerset_extrapolation_widens_newest_strip() {
  typedef Pointset_Powerset<TBD_Shape> BDS_Set;

  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(-A + B >= 2);
  bds1.add_constraint(A - B >= -4);
  bds1.add_constraint(A >= 0);
  TBD_Shape bds2(2);
  bds2.add_constraint(-A + B >= 3);
  bds2.add_constraint(A - B >= -8);
  bds2.add_constraint(A >= 1);
  TBD_Shape bds3(2);
  bds3.add_constraint(-A + B >= 4);
  bds3.add_constraint(A - B >= -12);
  bds3.add_constraint(A >= 2);
  TBD_Shape bds4(2);
  bds4.add_constraint(-A + B >= 6);
  bds4.add_constraint(A - B >= -16);
  bds4.add_constraint(A >= 3);

  BDS_Set bdss1(2, EMPTY);
  bdss1.add_disjunct(bds1);
  bdss1.add_disjunct(bds2);
  bdss1.add_disjunct(bds3);

  BDS_Set bdss2(bdss1);
  bdss1.add_disjunct(bds4);

  using namespace IO_Operators;
  nout << "*** bdss1 ***" << endl
       << bdss1 << endl;
  nout << "*** bdss2 ***" << endl
       << bdss2 << endl;

  TBD_Shape bds5(2);
  bds5.add_constraint(-A + B >= 4);
  bds5.add_constraint(A >= 2);
  bds5.add_constraint(B >= 6);

  BDS_Set known_result(2, EMPTY);
  known_result.add_disjunct(bds1);
  known_result.add_disjunct(bds2);
  known_result.add_disjunct(bds5);

  bdss1.BGP99_extrapolation_assign
    (bdss2, widen_fun_ref(&TBD_Shape::H79_widening_assign), 3);

  bool ok = bdss1.geometrically_equals(known_result);

  nout
    << "*** bdss1.BGP99_extrapolation_assign"
    << "(bdss2, widen_fun_ref(&H79_widening_assign), 3) ***"
    << endl
    << bdss1 << endl;

  return ok;
}


/* @verifies PPL-SPEC-001427 */
typedef Pointset_Powerset<TBD_Shape> Extrapolation_BD_Set;

/* @verifies PPL-SPEC-001427 */
TBD_Shape
extrapolation_interval(int lower, int upper) {
  const Variable A(0);
  TBD_Shape result(1);
  result.add_constraint(A >= lower);
  result.add_constraint(A <= upper);
  return result;
}

/* @verifies PPL-SPEC-001427 */
bool
check_extrapolation_step(Extrapolation_BD_Set& current,
                         const Extrapolation_BD_Set& previous,
                         unsigned budget,
                         const Extrapolation_BD_Set& expected) {
  if (!current.OK() || !previous.OK()
      || !previous.definitely_entails(current))
    return false;
  const Extrapolation_BD_Set input(current);
  const Extrapolation_BD_Set old(previous);
  current.BGP99_extrapolation_assign
    (previous, widen_fun_ref(&TBD_Shape::H79_widening_assign), budget);
  using namespace IO_Operators;
  nout << "extrapolation budget " << budget << ": " << current << endl
       << "literal expected set: " << expected << endl;
  return current.OK() && previous.OK()
    && previous.geometrically_equals(old)
    && current.geometrically_covers(input)
    && current.geometrically_covers(previous)
    && current.geometrically_equals(expected);
}

// With no budget, three separated intervals remain separate. A budget
// of one first joins them; widening against the interior donor drops
// both endpoints, so the resulting union is the whole line.
/*!
  \brief Check unlimited and single component budgets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001427
*/
bool
unlimited_and_single_component_budgets() {
  Extrapolation_BD_Set previous(1, EMPTY);
  previous.add_disjunct(extrapolation_interval(-4, -3));
  previous.add_disjunct(extrapolation_interval(2, 3));
  Extrapolation_BD_Set current(previous);
  current.add_disjunct(extrapolation_interval(7, 8));
  const Extrapolation_BD_Set original(current);
  if (!check_extrapolation_step(current, previous, 0, original))
    return false;
  current = original;
  const Extrapolation_BD_Set universe(1);
  return check_extrapolation_step(current, previous, 1, universe);
}

// Only B=0 has an old donor. Its upper A bound moves, while the newly
// introduced B=1 component has no donor and retains both endpoints.
/*!
  \brief Check matched growth and unmatched row.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001427
*/
bool
matched_growth_and_unmatched_row() {
  const Variable A(0);
  const Variable B(1);
  TBD_Shape donor(2);
  donor.add_constraint(A >= 0);
  donor.add_constraint(A <= 1);
  donor.add_constraint(B == 0);
  const Extrapolation_BD_Set previous(donor);
  TBD_Shape growing(2);
  growing.add_constraint(A >= 0);
  growing.add_constraint(A <= 2);
  growing.add_constraint(B == 0);
  TBD_Shape new_row(2);
  new_row.add_constraint(A >= 4);
  new_row.add_constraint(A <= 5);
  new_row.add_constraint(B == 1);
  Extrapolation_BD_Set current(growing);
  current.add_disjunct(new_row);
  TBD_Shape ray(2);
  ray.add_constraint(A >= 0);
  ray.add_constraint(B == 0);
  Extrapolation_BD_Set expected(ray);
  expected.add_disjunct(new_row);
  return check_extrapolation_step(current, previous, 0, expected);
}

// One current rectangle contains two separated donors. Widening against
// them independently gives opposite quadrants, not their convex hull.
/*!
  \brief Check one rectangle two donors.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001427
*/
bool
one_rectangle_two_donors() {
  const Variable A(0);
  const Variable B(1);
  TBD_Shape first(2);
  first.add_constraint(A >= 0);
  first.add_constraint(A <= 1);
  first.add_constraint(B >= 0);
  first.add_constraint(B <= 1);
  TBD_Shape second(2);
  second.add_constraint(A >= 4);
  second.add_constraint(A <= 5);
  second.add_constraint(B >= 2);
  second.add_constraint(B <= 3);
  Extrapolation_BD_Set previous(first);
  previous.add_disjunct(second);
  TBD_Shape rectangle(2);
  rectangle.add_constraint(A >= 0);
  rectangle.add_constraint(A <= 5);
  rectangle.add_constraint(B >= 0);
  rectangle.add_constraint(B <= 3);
  Extrapolation_BD_Set current(rectangle);
  TBD_Shape upper_quadrant(2);
  upper_quadrant.add_constraint(A >= 0);
  upper_quadrant.add_constraint(B >= 0);
  TBD_Shape lower_quadrant(2);
  lower_quadrant.add_constraint(A <= 5);
  lower_quadrant.add_constraint(B <= 3);
  Extrapolation_BD_Set expected(upper_quadrant);
  expected.add_disjunct(lower_quadrant);
  return check_extrapolation_step(current, previous, 0, expected);
}

} // namespace

BEGIN_MAIN
  DO_TEST(bounded_powerset_extrapolation_widens_newest_strip);
  DO_TEST(unlimited_and_single_component_budgets);
  DO_TEST(matched_growth_and_unmatched_row);
  DO_TEST(one_rectangle_two_donors);
END_MAIN
