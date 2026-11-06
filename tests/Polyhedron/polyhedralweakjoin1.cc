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
/*! @verifies PPL-SPEC-001677 Tight bounds in distinct candidate directions.
    @verifies PPL-SPEC-001676 Equality splitting and redundant directions.
*/
bool weak_join_literal_directions() {
  const Variable x(0),y(1);
  auto a=box<C_Polyhedron>(2,0,1);C_Polyhedron diamond(2),expected(2);
  diamond.add_constraint(x+y<=4);diamond.add_constraint(x-y<=4);
  diamond.add_constraint(-x+y<=-2);diamond.add_constraint(-x-y<=-2);
  expected.add_constraint(x>=0);expected.add_constraint(x<=4);
  expected.add_constraint(y>=-1);expected.add_constraint(y<=1);
  expected.add_constraint(x+y<=4);expected.add_constraint(x-y<=4);
  expected.add_constraint(x-y>=-1);expected.add_constraint(x+y>=0);
  check_weak(a,diamond,expected);
  C_Polyhedron p(2),q(2);p.add_constraint(x==0);p.add_constraint(y==0);
  q.add_constraint(x==1);q.add_constraint(y==1);check_weak(p,q,box<C_Polyhedron>(2,0,1));
  C_Polyhedron other(2),wide(2);
  other.add_constraint(x>=2);other.add_constraint(x<=3);other.add_constraint(y>=-1);other.add_constraint(y<=0);
  wide.add_constraint(x>=0);wide.add_constraint(x<=3);wide.add_constraint(y>=-1);wide.add_constraint(y<=1);
  check_weak(a,other,wide);
  a.add_constraint(x+y<=3);C_Polyhedron tighter(wide);tighter.add_constraint(x+y<=3);
  check_weak(a,other,tighter);
  return true;
}
/*! @verifies PPL-SPEC-001677 Exact NNC infima and attained/unattained ties.
    @verifies PPL-SPEC-001674 Closure bounds and original equality-face feasibility.
*/
bool weak_join_endpoint_membership() {
  for(dimension_type n:{dimension_type{1},dimension_type{5}})
    for(int la:{-2,0,2})for(int lb:{-1,0,1})for(unsigned mask=0;mask!=16;++mask) {
      auto a=interval<NNC_Polyhedron>(n,la,la+2,mask&1,mask&2);
      auto b=interval<NNC_Polyhedron>(n,lb,lb+2,mask&4,mask&8);
      const int low=std::min(la,lb),high=std::max(la+2,lb+2);
      const bool lo=(la!=low||(mask&1))&&(lb!=low||(mask&4));
      const bool hi=(la+2!=high||(mask&2))&&(lb+2!=high||(mask&8));
      check_weak(a,b,interval<NNC_Polyhedron>(n,low,high,lo,hi));
    }
  return true;
}
/*! @verifies PPL-SPEC-001677 Rational directional bounds.
    @verifies PPL-SPEC-001678 Comparisons avoid unnecessary bounded products.
*/
bool weak_join_rational_boundaries() {
  const Variable x(0);
  Coefficient maximum;
#if PPL_COEFFICIENT_BITS != 0
  // Keep the complete geometry/reference calculation in the admitted profile.
  const mpz_class value=7;
#else
  const mpz_class value=(mpz_class(1)<<128)-1;
#endif
  assign_r(maximum,value,ROUND_NOT_NEEDED);
  Generator_System ga,gb;ga.insert(point((maximum-2)*x,2));gb.insert(point(maximum*x,2));
  C_Polyhedron a(ga),b(gb),expected(1);
  expected.add_constraint(2*x>=maximum-2);expected.add_constraint(2*x<=maximum);
  check_weak(a,b,expected);
  Generator_System positive;positive.insert(point((maximum-3)*x,3));
  C_Polyhedron positive_source(positive),positive_hull(1);
  positive_hull.add_constraint(3*x>=maximum-3);positive_hull.add_constraint(2*x<=maximum);
  check_weak(b,positive_source,positive_hull);
  Generator_System negative;negative.insert(point(-maximum*x,3));
  C_Polyhedron c(negative),mixed(1);mixed.add_constraint(3*x>=-maximum);mixed.add_constraint(2*x<=maximum);
  check_weak(b,c,mixed);
  return true;
}
/*! @verifies PPL-SPEC-001677 Empty, unbounded, compatibility and cached cases.
    @verifies PPL-SPEC-001675 Backend choices preserve the result.
*/
bool weak_join_special_values_and_caches() {
  const Variable x(0),y(1);
  for(dimension_type n:{dimension_type{0},dimension_type{1},dimension_type{5}}) {
    C_Polyhedron universe(n),empty(n,EMPTY);check_weak(universe,empty,universe);check_weak(empty,empty,empty);
    NNC_Polyhedron nu(n),ne(n,EMPTY);check_weak(nu,ne,nu);
  }
  NNC_Polyhedron empty(5),live=interval<NNC_Polyhedron>(5,0,1);
  empty.add_constraint(x>0);empty.add_constraint(x<=0);check_weak(empty,live,live);
  C_Polyhedron cylinder(5),quarter(5);cylinder.add_constraint(y>=0);quarter.add_constraint(x>=0);quarter.add_constraint(y>=1);
  check_weak(cylinder,quarter,cylinder);
  for(dimension_type n:{dimension_type{2},dimension_type{5},dimension_type{7}})
    for(unsigned cache=0;cache!=4;++cache) {
      auto a=box<C_Polyhedron>(n,0,1),b=box<C_Polyhedron>(n,1,2);
      if(cache&1)(void)a.minimized_generators();if(cache&2)(void)b.minimized_generators();
      check_weak(a,b,box<C_Polyhedron>(n,0,2));
    }
  auto nine=box<C_Polyhedron>(4,0,1);nine.add_constraint(x+y>=0);
  check_weak(nine,box<C_Polyhedron>(4,1,2),box<C_Polyhedron>(4,0,2));
  auto pending=box<C_Polyhedron>(5,0,2);(void)pending.minimized_generators();pending.add_constraint(x<=1);
  check_weak(pending,box<C_Polyhedron>(5,1,2),box<C_Polyhedron>(5,0,2));
  C_Polyhedron receiver(1,EMPTY),wrong(2);const auto before=dump(receiver);bool rejected=false;
  try {receiver.weak_join_assign(wrong);}catch(const std::invalid_argument&){rejected=true;}
  require(rejected&&dump(receiver)==before,"dimensions rejected before empty shortcut");
  NNC_Polyhedron other(1,EMPTY);rejected=false;
  try {receiver.weak_join_assign(other);}catch(const std::invalid_argument&){rejected=true;}
  require(rejected&&dump(receiver)==before,"topology rejected before empty shortcut");
  return true;
}
} // namespace
BEGIN_MAIN
DO_TEST(weak_join_literal_directions);
DO_TEST(weak_join_endpoint_membership);
DO_TEST(weak_join_rational_boundaries);
DO_TEST(weak_join_special_values_and_caches);
END_MAIN
