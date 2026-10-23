/* Installed public box representation and affine queries.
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


#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_BOX_QUERY_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
namespace PPL=Parma_Polyhedra_Library;
namespace {
/*! @verifies PPL-SPEC-001030 */
bool coordinate_fraction() {
  const PPL::Variable x(0);PPL::Rational_Box value(1);
  PPL::Rational_Interval factor(mpq_class(1,2));factor.join_assign(mpq_class(3,2));
  factor.info().set_boundary_property(PPL::UPPER,PPL::OPEN,true);value.set_interval(x,factor);
  PPL::Coefficient n(17),d(19);bool closed=false;
  if(!value.has_lower_bound(x,n,d,closed)||n!=1||d!=2||!closed)return false;
  return value.has_upper_bound(x,n,d,closed)&&n==3&&d==2&&!closed;
}
/*! @verifies PPL-SPEC-001031
    @verifies PPL-SPEC-001032
    @verifies PPL-SPEC-001033 */
bool initialized_queries() {
  const PPL::Variable x(0),y(1);PPL::Rational_Box value(2);
  value.set_interval(x,PPL::Rational_Interval(mpq_class(1,2)));
  PPL::Rational_Interval open;open.build(PPL::i_constraint(PPL::GREATER_THAN,1),
                                        PPL::i_constraint(PPL::LESS_THAN,3));
  value.set_interval(y,open);
  const PPL::Constraint_System cs=value.constraints(),minimal=value.minimized_constraints();
  if(cs.space_dimension()!=2||minimal.space_dimension()!=2
      ||PPL::Rational_Box(cs)!=value||PPL::Rational_Box(minimal)!=value)return false;
  const PPL::Congruence_System cgs=value.congruences(),reduced=value.minimized_congruences();
  if(cgs.space_dimension()!=2||reduced.space_dimension()!=2
      ||PPL::Rational_Box(cgs).get_interval(x).lower()!=mpq_class(1,2)
      ||PPL::Rational_Box(reduced).get_interval(x).upper()!=mpq_class(1,2))return false;
  PPL::Coefficient n(17),d(19);bool attained=true;
  const PPL::Linear_Expression objective(2*x+y);
  if(!value.bounds_from_above(objective)||!value.bounds_from_below(objective)
      ||!value.maximize(objective,n,d,attained)||n!=4||d!=1||attained
      ||!value.minimize(objective,n,d,attained)||n!=2||d!=1||attained)return false;
  PPL::Generator g(PPL::point());
  if(!value.maximize(PPL::Linear_Expression(x),n,d,attained,g)||n!=1||d!=2||!attained
      ||!g.is_point()||!value.relation_with(g).implies(PPL::Poly_Gen_Relation::subsumes()))return false;
  PPL::Coefficient fn(17),fd(19);
  return value.frequency(PPL::Linear_Expression(x),fn,fd,n,d)
    &&fn==0&&fd==1&&n==1&&d==2&&value.OK();
}
}
int main() {
  if(!coordinate_fraction())return 1;
#ifdef PPL_BOX_QUERY_MANUAL_INITIALIZATION
  PPL::Init initialized;
#endif
  return initialized_queries()?0:1;
}
