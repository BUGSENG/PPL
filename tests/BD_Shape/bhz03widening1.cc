/* Test Pointset_Powerset<PH>::BHZ03_widening_assign().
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
 * @verifies PPL-SPEC-001428
 */
bool
powerset_widening_covers_expanding_horizontal_components() {
  Variable A(0);
  Variable B(1);

  typedef Pointset_Powerset<TBD_Shape> PSet;

  TBD_Shape p(2);
  TBD_Shape q(2);
  TBD_Shape r(2);
  TBD_Shape s(2);
  p.add_constraint(A >= 1);
  p.add_constraint(B == 0);
  q.add_constraint(A >= 2);
  q.add_constraint(A <= 7);
  q.add_constraint(B == 1);
  r.add_constraint(A >= 3);
  r.add_constraint(A <= 8);
  r.add_constraint(B == 1);
  s.add_constraint(A >= 1);
  s.add_constraint(A <= 6);
  s.add_constraint(B == 1);
  PSet P(2, EMPTY);
  P.add_disjunct(p);
  P.add_disjunct(q);
  P.add_disjunct(r);
  P.add_disjunct(s);
  PSet Q(2, EMPTY);
  Q.add_disjunct(p);
  Q.add_disjunct(q);
  Q.add_disjunct(s);

  using namespace IO_Operators;
  nout << "P = " << P << endl
       << "Q = " << Q << endl;

  PSet old_P = P;
  P.BHZ03_widening_assign<H79_Certificate>
    (Q, widen_fun_ref(&TBD_Shape::H79_widening_assign));

  nout << "P.BHZ03(Q, H79)" << " = " << P << endl;

  return P.geometrically_covers(old_P) && P.geometrically_covers(Q);
}


// These histories have exact integer bounds for every normal BD instance.
/* @verifies PPL-SPEC-001428 */
typedef Pointset_Powerset<TBD_Shape> Certificate_BD_Set;

/* @verifies PPL-SPEC-001428 */
TBD_Shape
certificate_interval(int lower, int upper) {
  const Variable A(0);
  TBD_Shape result(1);
  result.add_constraint(A >= lower);
  result.add_constraint(A <= upper);
  return result;
}

/* @verifies PPL-SPEC-001428 */
bool
check_certificate_step(Certificate_BD_Set& current,
                       const Certificate_BD_Set& previous,
                       const Certificate_BD_Set& expected) {
  if (!current.OK() || !previous.OK()
      || !previous.definitely_entails(current))
    return false;
  const Certificate_BD_Set input(current);
  const Certificate_BD_Set old(previous);
  current.BHZ03_widening_assign<H79_Certificate>
    (previous, widen_fun_ref(&TBD_Shape::H79_widening_assign));
  using namespace IO_Operators;
  nout << "certificate history result: " << current << endl
       << "literal expected set: " << expected << endl;
  return current.OK() && previous.OK()
    && previous.geometrically_equals(old)
    && current.geometrically_covers(input)
    && current.geometrically_covers(previous)
    && current.geometrically_equals(expected);
}

// Two disconnected donors lose their moving upper endpoints; their
// widened rays absorb one another. A separate previous value checks
// the subsequent stationary step without aliasing the two operands.
/*!
  \brief Check separated rightward growth.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001428
*/
bool
separated_rightward_growth() {
  const Variable A(0);
  Certificate_BD_Set previous(1, EMPTY);
  previous.add_disjunct(certificate_interval(0, 1));
  previous.add_disjunct(certificate_interval(4, 5));
  Certificate_BD_Set current(1, EMPTY);
  current.add_disjunct(certificate_interval(0, 2));
  current.add_disjunct(certificate_interval(4, 6));
  TBD_Shape ray(1);
  ray.add_constraint(A >= 0);
  const Certificate_BD_Set expected(ray);
  if (!check_certificate_step(current, previous, expected))
    return false;
  const Certificate_BD_Set stationary_previous(current);
  return check_certificate_step(current, stationary_previous, expected);
}

// A point-to-segment step is certificate progress, whereas extending
// the segment's upper endpoint invokes widening. The fixed B frame
// must survive both steps and the following stationary ray step.
/*!
  \brief Check point segment ray history.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001428
*/
bool
point_segment_ray_history() {
  const Variable A(0);
  const Variable B(1);
  TBD_Shape origin(2);
  origin.add_constraint(A == 0);
  origin.add_constraint(B == 0);
  const Certificate_BD_Set previous(origin);
  TBD_Shape segment(2);
  segment.add_constraint(A >= 0);
  segment.add_constraint(A <= 2);
  segment.add_constraint(B == 0);
  Certificate_BD_Set current(segment);
  const Certificate_BD_Set expected_segment(segment);
  if (!check_certificate_step(current, previous, expected_segment))
    return false;
  const Certificate_BD_Set segment_previous(current);
  segment = TBD_Shape(2);
  segment.add_constraint(A >= 0);
  segment.add_constraint(A <= 3);
  segment.add_constraint(B == 0);
  current = Certificate_BD_Set(segment);
  TBD_Shape ray(2);
  ray.add_constraint(A >= 0);
  ray.add_constraint(B == 0);
  const Certificate_BD_Set expected_ray(ray);
  if (!check_certificate_step(current, segment_previous, expected_ray))
    return false;
  const Certificate_BD_Set ray_previous(current);
  return check_certificate_step(current, ray_previous, expected_ray);
}

// The hull stays [0,5], but merging only the last two components is
// progress. The gap (1,2) remains, so taking the hull is not acceptable.
/*!
  \brief Check same hull fewer components.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001428
*/
bool
same_hull_fewer_components() {
  Certificate_BD_Set previous(1, EMPTY);
  previous.add_disjunct(certificate_interval(0, 1));
  previous.add_disjunct(certificate_interval(2, 3));
  previous.add_disjunct(certificate_interval(4, 5));
  Certificate_BD_Set current(1, EMPTY);
  current.add_disjunct(certificate_interval(0, 1));
  current.add_disjunct(certificate_interval(2, 5));
  const Certificate_BD_Set expected(current);
  return check_certificate_step(current, previous, expected);
}

// Both operands are distinct bottom values. Bottom definitely entails
// bottom, satisfying the documented widening precondition.
/*!
 * @verifies PPL-SPEC-001428
 */
bool
both_bottom_widening_contract() {
  typedef Pointset_Powerset<TBD_Shape> PSet;
  const PSet previous(2, EMPTY);
  PSet current(2, EMPTY);
  if (!current.OK() || !previous.OK() || !current.is_empty()
      || !previous.is_empty() || !previous.definitely_entails(current))
    return false;
  current.BHZ03_widening_assign<H79_Certificate>
    (previous, widen_fun_ref(&TBD_Shape::H79_widening_assign));
  return current.OK() && previous.OK() && current.is_empty()
    && previous.is_empty() && current.geometrically_equals(previous);
}

} // namespace

BEGIN_MAIN
  DO_TEST(powerset_widening_covers_expanding_horizontal_components);
  DO_TEST(separated_rightward_growth);
  DO_TEST(point_segment_ray_history);
  DO_TEST(same_hull_fewer_components);
  DO_TEST(both_bottom_widening_contract);
END_MAIN
