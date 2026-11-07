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
    @verifies PPL-SPEC-001681
    @verifies PPL-SPEC-001680
*/
bool strict_optimization_classifies_integer_layers() {
  const Variables_Set integers(Variable(0));const Variable z(0),y(1);
  for(unsigned kind=0;kind<4;++kind)for(unsigned objective=0;objective<3;++objective)
    for(auto mode:{MAXIMIZATION,MINIMIZATION}){
      auto cs=fixture(kind);const Linear_Expression f=objective==0?Linear_Expression(-z):objective==1?Linear_Expression(y-2*z):Linear_Expression(y);
      auto expected=reference_optimization(cs,integers,f,mode);optimization_case(cs,integers,f,mode,expected.status,expected.value);
    }
  optimization_case(fixture(0),integers,-z,MAXIMIZATION,Status::ATTAINED,mpq_class(-1));
  optimization_case(fixture(0),integers,y-2*z,MAXIMIZATION,Status::UNATTAINED,mpq_class(-1));
  return true;
}
/*! @verifies PPL-SPEC-001682
    @verifies PPL-SPEC-001681
*/
bool strict_optimization_handles_unbounded_integer_ranges() {
  const Variable z(0),y(1);const Variables_Set integers(z);
  Constraint_System cs;cs.set_space_dimension(2);cs.insert(z>=0);cs.insert(y>0);cs.insert(y<1);
  optimization_case(cs,integers,z,MAXIMIZATION,Status::UNBOUNDED);
  optimization_case(cs,integers,z,MINIMIZATION,Status::ATTAINED,mpq_class(0));
  cs.clear();cs.set_space_dimension(2);cs.insert(z>=1);cs.insert(y>0);cs.insert(y<z);
  optimization_case(cs,integers,y-z,MAXIMIZATION,Status::UNATTAINED,mpq_class(0));
  cs.clear();cs.set_space_dimension(2);cs.insert(z>=1);cs.insert(y>z);
  optimization_case(cs,integers,y,MINIMIZATION,Status::UNATTAINED,mpq_class(1));
  return true;
}
/*! @verifies PPL-SPEC-001682
    @verifies PPL-SPEC-001681
*/
bool strict_optimization_preserves_rational_faces() {
  const Variable x(0),y(1);Constraint_System cs;cs.set_space_dimension(2);
  cs.insert(x>=0);cs.insert(2*x<=1);cs.insert(y==x);
  optimization_case(cs,Variables_Set(),3*x+1,MAXIMIZATION,Status::ATTAINED,mpq_class(5,2));
  cs.insert(2*x<1);optimization_case(cs,Variables_Set(),3*x+1,MAXIMIZATION,Status::UNATTAINED,mpq_class(5,2));
  optimization_case(cs,Variables_Set(),-x-1,MINIMIZATION,Status::UNATTAINED,mpq_class(-3,2));
  optimization_case(cs,Variables_Set(x,y),x,MAXIMIZATION,Status::ATTAINED,mpq_class(0));
  return true;
}
/*! @verifies PPL-SPEC-001682
    @verifies PPL-SPEC-001681
*/
bool strict_optimization_matches_independent_fibers() {
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64
  std::mt19937 random(246801);
  for(unsigned trial=0;trial<1000;++trial){Constraint_System cs;cs.set_space_dimension(4);Variables_Set integers(Variable(0),Variable(1));
    for(unsigned j=0;j<2;++j){cs.insert(Variable(j)>=-2);cs.insert(Variable(j)<=2);}
    for(unsigned j=2;j<4;++j){cs.insert(Variable(j)>=-3);cs.insert(Variable(j)<=3);}
    for(unsigned i=0;i<6;++i){Linear_Expression e(int(random()%7)-3);for(unsigned j=0;j<4;++j)e+=(int(random()%5)-2)*Variable(j);unsigned kind=random()%8;cs.insert(kind==0?Constraint(e==0):kind<4?Constraint(e>0):Constraint(e>=0));}
    Linear_Expression f(int(random()%5)-2);for(unsigned j=0;j<4;++j)f+=(int(random()%5)-2)*Variable(j);
    for(auto mode:{MAXIMIZATION,MINIMIZATION}){auto expected=reference_optimization(cs,integers,f,mode);optimization_case(cs,integers,f,mode,expected.status,expected.value);}
  }
#endif
  return true;
}
}
BEGIN_MAIN
DO_TEST(strict_optimization_classifies_integer_layers);
DO_TEST(strict_optimization_handles_unbounded_integer_ranges);
DO_TEST(strict_optimization_preserves_rational_faces);
DO_TEST(strict_optimization_matches_independent_fibers);
END_MAIN
