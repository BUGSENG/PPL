/* Test constraint-description polyhedral approximations.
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

#include "joins_test.hh"
using namespace joins_test;
namespace {
/*! @verifies PPL-SPEC-001672 Literal retained half-spaces and equalities.
    @verifies PPL-SPEC-001673 Candidate orientations and redundant descriptions.
*/
bool envelope_literal_descriptions() {
  const Variable x(0), y(1);
  C_Polyhedron a = box<C_Polyhedron>(2, 0, 1), diamond(2), expected(2);
  diamond.add_constraint(x+y <= 4); diamond.add_constraint(x-y <= 4);
  diamond.add_constraint(-x+y <= -2); diamond.add_constraint(-x-y <= -2);
  expected.add_constraint(x >= 0); expected.add_constraint(y <= 1);
  expected.add_constraint(x+y <= 4); expected.add_constraint(x-y <= 4);
  check_envelope(a, diamond, expected);
  C_Polyhedron p(2), q(2), rectangle = box<C_Polyhedron>(2, 0, 1);
  p.add_constraint(x == 0); p.add_constraint(y == 0);
  q.add_constraint(x == 1); q.add_constraint(y == 1);
  check_envelope(p, q, rectangle);
  C_Polyhedron plain = box<C_Polyhedron>(2, 0, 1), extra(plain), other(2), wide(2);
  other.add_constraint(x >= 2); other.add_constraint(x <= 3);
  other.add_constraint(y >= -1); other.add_constraint(y <= 0);
  wide.add_constraint(x >= 0); wide.add_constraint(x <= 3);
  wide.add_constraint(y >= -1); wide.add_constraint(y <= 1);
  check_envelope(plain, other, wide);
  extra.add_constraint(x+y <= 3);
  C_Polyhedron cut(wide); cut.add_constraint(x+y <= 3);
  check_envelope(extra, other, cut);
  require(cut != wide, "redundant diagonal changes envelope precision");
  C_Polyhedron affine(2), alternate(2), point_q(2), square = box<C_Polyhedron>(2,0,1);
  affine.add_constraint(x == 0); affine.add_constraint(y >= 0); affine.add_constraint(y <= 1);
  alternate.add_constraint(x == 0); alternate.add_constraint(y >= 0); alternate.add_constraint(x+y <= 1);
  point_q.add_constraint(x == 1); point_q.add_constraint(y == 0);
  check_envelope(affine, point_q, square);
  C_Polyhedron triangle(square); triangle.add_constraint(x+y <= 1);
  check_envelope(alternate, point_q, triangle);
  return true;
}
/*! @verifies PPL-SPEC-001672 Open and closed endpoint membership.
    @verifies PPL-SPEC-001674 Generator/LP validity and attainment sign cases.
*/
bool envelope_scalar_and_lp_endpoints() {
  for (dimension_type n : {dimension_type{1}, dimension_type{5}})
    for (int lower_a : {-2, 0, 2}) for (int lower_b : {-1, 0, 1})
      for (unsigned mask = 0; mask != 16; ++mask) {
        auto a = interval<NNC_Polyhedron>(n, lower_a, lower_a+2, mask&1, mask&2);
        auto b = interval<NNC_Polyhedron>(n, lower_b, lower_b+2, mask&4, mask&8);
        const int low = std::min(lower_a, lower_b), high = std::max(lower_a+2, lower_b+2);
        const bool open_low = (lower_a != low || (mask&1)) && (lower_b != low || (mask&4));
        const bool open_high = (lower_a+2 != high || (mask&2)) && (lower_b+2 != high || (mask&8));
        check_envelope(a, b, interval<NNC_Polyhedron>(n,low,high,open_low,open_high));
      }
  return true;
}
/*! @verifies PPL-SPEC-001672 Neutral elements, compatibility and aliasing.
    @verifies PPL-SPEC-001674 Original emptiness differs from closure emptiness.
*/
bool envelope_empty_unbounded_and_rejections() {
  const Variable x(0), y(1);
  for (dimension_type n : {dimension_type{0},dimension_type{1},dimension_type{5}}) {
    C_Polyhedron univ(n), empty(n,EMPTY);
    check_envelope(univ, empty, univ); check_envelope(empty, empty, empty);
    NNC_Polyhedron nuniv(n), nempty(n,EMPTY);
    check_envelope(nuniv,nempty,nuniv);
  }
  for (dimension_type n : {dimension_type{1},dimension_type{5}}) {
    C_Polyhedron empty(n), live=interval<C_Polyhedron>(n,0,1);
    empty.add_constraint(x>=1); empty.add_constraint(x<=0);
    check_envelope(empty,live,live);
    NNC_Polyhedron strict_empty(n), closed_empty(n), nlive=interval<NNC_Polyhedron>(n,0,1);
    strict_empty.add_constraint(x>0); strict_empty.add_constraint(x<=0);
    closed_empty.add_constraint(x>1); closed_empty.add_constraint(x<=0);
    check_envelope(strict_empty,nlive,nlive); check_envelope(closed_empty,nlive,nlive);
  }
  C_Polyhedron cylinder(5), quarter(5);
  cylinder.add_constraint(y>=0); quarter.add_constraint(x>=0); quarter.add_constraint(y>=1);
  check_envelope(cylinder,quarter,cylinder);
  C_Polyhedron receiver(1,EMPTY), wrong_dimension(2);
  const auto before=dump(receiver);
  bool rejected=false;
  try { receiver.envelope_assign(wrong_dimension); } catch(const std::invalid_argument&) { rejected=true; }
  require(rejected && dump(receiver)==before,"dimensions rejected before empty shortcut");
  NNC_Polyhedron wrong_topology(1,EMPTY); rejected=false;
  try { receiver.envelope_assign(wrong_topology); } catch(const std::invalid_argument&) { rejected=true; }
  require(rejected && dump(receiver)==before,"topology rejected before empty shortcut");
  return true;
}
/*! @verifies PPL-SPEC-001672 Candidate capture across materialized and pending histories.
    @verifies PPL-SPEC-001675 Small/current generator and larger LP routes.
*/
bool envelope_cache_routes() {
  for (dimension_type n : {dimension_type{2},dimension_type{5},dimension_type{7}}) {
    for (unsigned cache=0;cache!=4;++cache) {
      auto a=box<C_Polyhedron>(n,0,1), b=box<C_Polyhedron>(n,1,2);
      if(cache&1)(void)a.minimized_generators();
      if(cache&2)(void)b.minimized_generators();
      check_envelope(a,b,box<C_Polyhedron>(n,0,2));
    }
  }
  const Variable x(0);
  auto nine=box<C_Polyhedron>(4,0,1);
  nine.add_constraint(x+Variable(1)>=0);
  check_envelope(nine,box<C_Polyhedron>(4,1,2),box<C_Polyhedron>(4,0,2));
  auto larger_pending=box<C_Polyhedron>(5,0,2);
  (void)larger_pending.minimized_generators();
  larger_pending.add_constraint(x<=1);
  check_envelope(larger_pending,box<C_Polyhedron>(5,1,2),box<C_Polyhedron>(5,0,2));
  C_Polyhedron pending=interval<C_Polyhedron>(1,0,2);
  (void)pending.minimized_generators(); pending.add_constraint(x<=1);
  check_envelope(pending,interval<C_Polyhedron>(1,1,2),interval<C_Polyhedron>(1,0,2));
  C_Polyhedron generators(1,EMPTY); generators.add_generator(point()); generators.add_generator(point(x));
  check_envelope(generators,interval<C_Polyhedron>(1,1,2),interval<C_Polyhedron>(1,0,2));
  return true;
}
} // namespace
BEGIN_MAIN
DO_TEST(envelope_literal_descriptions);
DO_TEST(envelope_scalar_and_lp_endpoints);
DO_TEST(envelope_empty_unbounded_and_rejections);
DO_TEST(envelope_cache_routes);
END_MAIN
