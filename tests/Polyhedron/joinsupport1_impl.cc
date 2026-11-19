/* Test constraint-description polyhedral approximations.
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

#include "../../src/Polyhedron_joins.cc"
#include "joinsupport1_test.hh"
#include "C_Polyhedron_defs.hh"
#include "C_Polyhedron_inlines.hh"
#include "NNC_Polyhedron_defs.hh"
#include "NNC_Polyhedron_inlines.hh"
namespace {
/* @verifies PPL-SPEC-001674
   @verifies PPL-SPEC-001675 */
template<class Tag,typename Tag::type Member>
struct Join_Access { /* @verifies PPL-SPEC-001674
   @verifies PPL-SPEC-001675 */ friend typename Tag::type member(Tag) { return Member; } };
/*!
  @verifies PPL-SPEC-001675
*/
struct Join_Backend {
  using type=bool(PPL::Polyhedron::*)(size_t) const;
  /* @verifies PPL-SPEC-001675 */
  friend type member(Join_Backend);
};
template struct Join_Access<Join_Backend,&PPL::Polyhedron::use_generator_support_for_join>;
}

/*! @verifies PPL-SPEC-001673 Captured rows, duplicates and equality orientations. */
bool join_candidates_preserve_rows() {
  using namespace PPL;
  const Variable x(0);
  Constraint_System cs;
  cs.insert(0*x>=0); cs.insert(x==1); cs.insert(x>0); cs.insert(x>0);
  const auto rows=polyhedron_join_inequalities(cs);
  if(rows.size()!=3 || rows.count(Constraint(x>=1))!=1
      || rows.count(Constraint(x<=1))!=1 || rows.count(Constraint(x>0))!=1)return false;
  cs.insert(x>=2);
  if(rows.size()!=3)return false;
  Constraint_System inconsistent; inconsistent.insert(0*x>=1);
  return polyhedron_join_inequalities(inconsistent).size()==1;
}
/*! @verifies PPL-SPEC-001674 Both support backends and exact face membership. */
bool join_support_matches_literal_bounds() {
  using namespace PPL;
  const Variable x(0), y(1);
  for(bool use_generators:{false,true}) {
    NNC_Polyhedron p(2); p.add_constraint(2*x>1);p.add_constraint(2*x<3);p.add_constraint(y>=0);
    Polyhedron_Join_Support support(p,use_generators);
    if(support.empty())return false;
    auto lower=support.minimum(Linear_Expression(x));
    if(!lower.finite||2*lower.numerator!=lower.denominator
        ||support.attained(Linear_Expression(x),lower))return false;
    auto upper=support.minimum(Linear_Expression(-x));
    if(!upper.finite||2*upper.numerator!=-3*upper.denominator
        ||support.attained(Linear_Expression(-x),upper))return false;
    auto zero=support.minimum(Linear_Expression(y));
    if(!zero.finite||zero.numerator!=0||!support.attained(Linear_Expression(y),zero))return false;
    auto unbounded=support.minimum(Linear_Expression(-y));
    if(unbounded.finite)return false;
    if(!support.includes(Constraint(x>0))||!support.includes(Constraint(2*x>1))
       ||support.includes(Constraint(x>=1))||!support.includes(Constraint(y>=0))
       ||support.includes(Constraint(y>0))||support.includes(Constraint(y<=1)))return false;
    C_Polyhedron closed(1);closed.add_constraint(x>=0);
    Polyhedron_Join_Support closed_support(closed,use_generators);
    auto bound=closed_support.minimum(Linear_Expression(x));
    if(!bound.finite||!closed_support.attained(Linear_Expression(x),bound))return false;
    for(bool feasible_closure:{false,true}) {
      NNC_Polyhedron empty(1);empty.add_constraint(x>1);
      empty.add_constraint(x<=(feasible_closure?1:0));
      Polyhedron_Join_Support empty_support(empty,use_generators);
      if(!empty_support.empty())return false;
    }
  }
  return true;
}
/*! @verifies PPL-SPEC-001675 Exact candidate/dimension cutoffs and pending states. */
bool join_backend_thresholds() {
  using namespace PPL;
  const Variable x(0);
  C_Polyhedron four(4);four.add_constraint(x>=0);
  if(!(four.*member(Join_Backend{}))(8)||(four.*member(Join_Backend{}))(9))return false;
  C_Polyhedron five(5);five.add_constraint(x>=0);
  if((five.*member(Join_Backend{}))(8))return false;
  (void)five.minimized_generators();
  if(!(five.*member(Join_Backend{}))(9))return false;
  five.add_constraint(x<=1);
  if((five.*member(Join_Backend{}))(9))return false;
#if PPL_USE_SPARSE_MATRIX
  // A declared sparse dimension needs no generator enumeration here.
  Constraint_System ceiling(SPARSE);
  ceiling.set_space_dimension(Polyhedron::max_space_dimension());
  ceiling.insert(x>=0);
  C_Polyhedron capped(ceiling);
  if(!(capped.*member(Join_Backend{}))(9))return false;
#endif
  return true;
}

/*! @verifies PPL-SPEC-001676 Homogeneous normalization preserves orientations. */
bool join_directions_are_distinct() {
  using namespace PPL;
  const Variable x(0),y(1);Constraint_System a,b;
  a.insert(2*x+4*y>=3);a.insert(x+2*y<=5);b.insert(3*x+6*y>=2);
  const auto xs=polyhedron_join_inequalities(a),ys=polyhedron_join_inequalities(b);
  const auto ds=polyhedron_join_directions(xs,ys);
  return ds.size()==2&&ds.count(Constraint(x+2*y>=0))==1&&ds.count(Constraint(x+2*y<=0))==1;
}
/*! @verifies PPL-SPEC-001678 Rational comparison against arbitrary-precision quotients. */
bool join_bound_comparisons_match_rationals() {
  using namespace PPL;
  for(int xn:{-7,-1,0,1,7})for(int yn:{-7,-1,0,1,7})
    for(int xd:{1,2,3})for(int yd:{1,2,3}) {
      Polyhedron_Join_Bound a{true,Coefficient(xn),Coefficient(xd),true};
      Polyhedron_Join_Bound b{true,Coefficient(yn),Coefficient(yd),true};
      const int actual=polyhedron_join_compare_bounds(a,b);
      mpq_class av(xn,xd),bv(yn,yd);av.canonicalize();bv.canonicalize();
      if((actual<0)!=(av<bv)||(actual>0)!=(av>bv))return false;
    }
#if PPL_COEFFICIENT_BITS != 0
  Coefficient largest;
  const mpz_class z=(mpz_class(1)<<(PPL_COEFFICIENT_BITS-1))-1;
  assign_r(largest,z,ROUND_NOT_NEEDED);
  Polyhedron_Join_Bound a{true,largest,Coefficient(3),true};
  Polyhedron_Join_Bound b{true,Coefficient(largest-1),Coefficient(3),true};
  if(polyhedron_join_compare_bounds(a,b)<=0)return false;
  b.numerator=-largest;b.denominator=2;
  if(polyhedron_join_compare_bounds(a,b)<=0||polyhedron_join_compare_bounds(b,a)>=0)return false;
#endif
  return true;
}
