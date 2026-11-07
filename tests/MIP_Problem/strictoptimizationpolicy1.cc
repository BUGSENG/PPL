/* Exact strict mixed-integer queries.
 Test exact feasibility of strict mixed-integer systems.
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





#include "strict_mip_test.hh"
using namespace strict_mip_test;
namespace {
/*! @verifies PPL-SPEC-001682
    @verifies PPL-SPEC-001680
*/
bool strict_optimization_constants_and_closed_support() {
  for(unsigned kind=0;kind<3;++kind){Constraint_System cs;if(kind==1)cs.insert(Linear_Expression(0)>0);if(kind==2)cs.insert(Linear_Expression(1)>0);
    for(auto mode:{MAXIMIZATION,MINIMIZATION})optimization_case(cs,Variables_Set(),Linear_Expression(7),mode,kind==1?Status::INFEASIBLE:Status::ATTAINED,mpq_class(7));}
  for(unsigned kind:{0U,1U,3U})optimization_case(fixture(kind),Variables_Set(Variable(0)),Linear_Expression(-3),MAXIMIZATION,kind==1?Status::INFEASIBLE:Status::ATTAINED,mpq_class(-3));
  Constraint_System cs;cs.set_space_dimension(2);cs.insert(Variable(0)>0);cs.insert(Variable(0)<=2);
  optimization_case(cs,Variables_Set(Variable(0)),Variable(0),MINIMIZATION,Status::ATTAINED,mpq_class(1));
  cs.insert(Variable(0)<1);optimization_case(cs,Variables_Set(Variable(0)),Variable(0),MAXIMIZATION,Status::INFEASIBLE);
  cs.clear();cs.set_space_dimension(2);cs.insert(Variable(0)>=0);
  optimization_case(cs,Variables_Set(Variable(0)),Variable(0),MAXIMIZATION,Status::UNBOUNDED);
  return true;
}
/*! @verifies PPL-SPEC-001682 */
bool strict_optimization_rejects_incompatible_dimensions() {
  auto cs=fixture(0);Coefficient n=53,d=7;Generator p(point());const auto entry=dump(p);
  for(bool integer:{false,true}){bool caught=false;try{optimize_mixed_integer(cs,integer?Variables_Set(Variable(2)):Variables_Set(),integer?Linear_Expression(Variable(0)):Linear_Expression(Variable(2)),MAXIMIZATION,n,d,p);}catch(const std::invalid_argument&){caught=true;}
    require(caught&&n==53&&d==7&&dump(p)==entry,"dimension rejection preserves outputs");}
  return true;
}
/*! @verifies PPL-SPEC-001682
    @verifies PPL-SPEC-001681
*/
bool strict_optimization_checks_capacity_before_workspace() {
  Constraint_System cs;cs.set_space_dimension(MIP_Problem::max_space_dimension()/2+1);cs.insert(Variable(0)>0);
  Coefficient n=53,d=7;Generator p(point());const auto entry=dump(p);bool caught=false;
  try{optimize_mixed_integer(cs,Variables_Set(),Variable(0),MAXIMIZATION,n,d,p);}catch(const std::length_error&){caught=true;}
  require(caught&&n==53&&d==7&&dump(p)==entry,"capacity rejection preserves outputs");
  return true;
}
/*! @verifies PPL-SPEC-001681
    @verifies PPL-SPEC-001682
*/
bool strict_optimization_checks_margin_range() {
  Constraint_System cs;
  const dimension_type dimension=PPL_COEFFICIENT_BITS>64?24:12;cs.set_space_dimension(dimension);
  const Variables_Set integers(Variable(0));cs.insert(Variable(0)>=0);cs.insert(Variable(0)<=1);
  for(dimension_type j=1;j<dimension;++j)cs.insert(98*Variable(j)+3*Variable(j+1==dimension?1:j+1)>0);
  Coefficient n=53,d=7;Generator p(point());const auto entry=dump(p);bool overflow=false;
  try{const auto status=optimize_mixed_integer(cs,integers,Variable(1),MAXIMIZATION,n,d,p);require(status==Status::UNBOUNDED,"unbounded GMP wide-margin system");}
  catch(const std::overflow_error&){overflow=true;}
#if PPL_COEFFICIENT_BITS == 0
  require(!overflow,"GMP has no fixed denominator limit");
#else
  require(overflow,"bounded denominator range rejection");
#endif
  require(n==53&&d==7&&dump(p)==entry,"range/terminal outcome preserves outputs");
  return true;
}
/*! @verifies PPL-SPEC-001681
    @verifies PPL-SPEC-001682
    @verifies PPL-SPEC-001671
*/
bool strict_optimization_preserves_support_and_norms() {
  const Variable z(0),x(1),y(2);Constraint_System cs;cs.set_space_dimension(3);
  cs.insert(z>=0);cs.insert(z<=1);cs.insert(x>0);cs.insert(x<1);cs.insert(y==z);
  optimization_case(cs,Variables_Set(z),x,MAXIMIZATION,Status::UNATTAINED,mpq_class(1));
  cs.insert(y>=0);cs.insert(y<2);Variables_Set selected(z);selected.insert(y);
  optimization_case(cs,selected,x,MAXIMIZATION,Status::UNATTAINED,mpq_class(1));
  // A contradiction is exposed only after a continuously strict row is seen.
#if PPL_COEFFICIENT_BITS != 8
  cs.insert(x>=-1);cs.insert(x<=2);cs.set_space_dimension(4);
  optimization_case(cs,Variables_Set(z),x,MAXIMIZATION,Status::UNATTAINED,mpq_class(1));
#endif
  cs.insert(Linear_Expression(0)==1);optimization_case(cs,Variables_Set(z),x,MAXIMIZATION,Status::INFEASIBLE);
  return true;
}
}
BEGIN_MAIN
DO_TEST(strict_optimization_constants_and_closed_support);
DO_TEST(strict_optimization_rejects_incompatible_dimensions);
DO_TEST(strict_optimization_checks_capacity_before_workspace);
DO_TEST(strict_optimization_checks_margin_range);
DO_TEST(strict_optimization_preserves_support_and_norms);
END_MAIN
