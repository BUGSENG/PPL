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
/*! @verifies PPL-SPEC-001680 */
bool witnesses_preserve_strict_boundaries() {
  const Variables_Set integers(Variable(0));
  for(unsigned kind=0;kind<4;++kind)witness_case(fixture(kind),integers,kind!=1);
  for(bool positive:{false,true}) {
    Constraint_System cs;cs.set_space_dimension(2);
    cs.insert(positive?Constraint(Variable(1)>0):Constraint(Variable(1)<0));
    witness_case(cs,Variables_Set(),true);
    cs.insert(positive?Constraint(Variable(1)<=0):Constraint(Variable(1)>=0));
    witness_case(cs,Variables_Set(),false);
  }
  return true;
}
/*! @verifies PPL-SPEC-001680 */
bool witnesses_cover_integral_and_closed_rows() {
  const Variable z(0),y(1);Constraint_System cs;cs.set_space_dimension(2);
  cs.insert(2*z>1);cs.insert(z<=2);cs.insert(y==z);
  witness_case(cs,Variables_Set(z),true);
  cs.insert(z<1);witness_case(cs,Variables_Set(z),false);
  Constraint_System closed;closed.set_space_dimension(2);closed.insert(y==1);closed.insert(z>=0);
  witness_case(closed,Variables_Set(z),true);closed.insert(y<=0);witness_case(closed,Variables_Set(z),false);
  Constraint_System trailing;trailing.set_space_dimension(8);trailing.insert(y>0);
  witness_case(trailing,Variables_Set(z),true);
  return true;
}
/*! @verifies PPL-SPEC-001680 */
bool witnesses_cover_constants_and_input_validation() {
  for(unsigned kind=0;kind<3;++kind) {
    Constraint_System cs;if(kind==1)cs.insert(Linear_Expression(0)>0);if(kind==2)cs.insert(Linear_Expression(1)>0);
    witness_case(cs,Variables_Set(),kind!=1);
  }
  Constraint_System cs;cs.set_space_dimension(2);Generator p(point());const auto before=dump(p);
  bool caught=false;try{is_mixed_integer_satisfiable(cs,Variables_Set(Variable(2)),p);}
  catch(const std::invalid_argument&){caught=true;}
  require(caught&&dump(p)==before,"invalid integer index preserves witness");
  return true;
}
/*! @verifies PPL-SPEC-001680 */
bool witnesses_match_independent_fibers() {
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64
  std::mt19937 random(246801);
  for(unsigned trial=0;trial<250;++trial) {
    Constraint_System cs;cs.set_space_dimension(3);const Variables_Set integers(Variable(0));
    cs.insert(Variable(0)>=-2);cs.insert(Variable(0)<=2);
    for(unsigned j=1;j<3;++j){cs.insert(Variable(j)>=-3);cs.insert(Variable(j)<=3);}
    for(unsigned row=0;row<5;++row){Linear_Expression e(int(random()%7)-3);
      for(unsigned j=0;j<3;++j)e+=(int(random()%5)-2)*Variable(j);
      unsigned kind=random()%8;cs.insert(kind==0?Constraint(e==0):kind<4?Constraint(e>0):Constraint(e>=0));}
    witness_case(cs,integers,reference_feasible(cs,integers));
  }
#endif
  return true;
}
}
BEGIN_MAIN
DO_TEST(witnesses_preserve_strict_boundaries);
DO_TEST(witnesses_cover_integral_and_closed_rows);
DO_TEST(witnesses_cover_constants_and_input_validation);
DO_TEST(witnesses_match_independent_fibers);
END_MAIN
