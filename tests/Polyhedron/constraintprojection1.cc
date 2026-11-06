/* Removing space dimensions from a polyhedron.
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

#include "projection_test.hh"
using namespace projection_test;
namespace {
/*! @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001679
*/
bool one_sided_projection_matches_literals() {
  const Variable x(0),y(1),z(2);
  for(bool negative:{false,true})for(bool strict:{false,true}) {
    Constraint_System cs;cs.set_space_dimension(5);
    cs.insert(y>=0);cs.insert(y<=2);
    const Linear_Expression e=negative?Linear_Expression(-x+y):Linear_Expression(x-y);
    cs.insert(strict?Constraint(e>1):Constraint(e>=1));
    NNC_Polyhedron expected(4);expected.add_constraint(Variable(0)>=0);expected.add_constraint(Variable(0)<=2);
    check_rows<NNC_Polyhedron>(cs,Variables_Set(x),&expected);
    if(!strict){C_Polyhedron ce(4);ce.add_constraint(Variable(0)>=0);ce.add_constraint(Variable(0)<=2);check_rows<C_Polyhedron>(cs,Variables_Set(x),&ce);}
  }
  for(bool strict:{false,true}) {
    Constraint_System cs;cs.set_space_dimension(5);
    cs.insert(strict?Constraint(x-y>z):Constraint(x-y>=z));
    cs.insert(x>=0);cs.insert(y<=0);
    Variables_Set vars(x,y);NNC_Polyhedron expected(3);
    check_rows<NNC_Polyhedron>(cs,vars,&expected);
    if(!strict){C_Polyhedron ce(3);check_rows<C_Polyhedron>(cs,vars,&ce);}
  }
  Constraint_System cs;cs.set_space_dimension(5);cs.insert(y>0);
  NNC_Polyhedron expected(4);expected.add_constraint(Variable(0)>0);
  check_rows<NNC_Polyhedron>(cs,Variables_Set(x),&expected);
  return true;
}
/*! @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001679
*/
bool projection_keeps_constant_meanings() {
  const Variable x(0);
  Constraint_System cs;cs.set_space_dimension(5);cs.insert(x>=0);cs.insert(0*x>=1);
  check_rows<C_Polyhedron>(cs,Variables_Set(x));
  Constraint_System none;none.set_space_dimension(5);
  Variables_Set all;for(dimension_type i=0;i<5;++i)all.insert(i);
  C_Polyhedron zero(0);check_rows<C_Polyhedron>(none,all,&zero);
  return true;
}
/*! @verifies PPL-SPEC-001356 */
bool projection_preserves_entry_checks() {
  for(dimension_type n:{dimension_type{0},dimension_type{1},dimension_type{5}}) {
    C_Polyhedron p(n),empty(n,EMPTY);const auto before=dump(p);
    p.remove_space_dimensions(Variables_Set());require(dump(p)==before,"empty selection no cache work");
    Variables_Set all;for(dimension_type i=0;i<n;++i)all.insert(i);
    p.remove_space_dimensions(all);empty.remove_space_dimensions(all);
    require(p.is_universe()&&empty.is_empty()&&p.space_dimension()==0&&empty.space_dimension()==0,"all-coordinate projection");
  }
  C_Polyhedron p(5,EMPTY);const auto before=dump(p);bool caught=false;
  try{p.remove_space_dimensions(Variables_Set(Variable(5)));}catch(const std::invalid_argument&){caught=true;}
  require(caught&&dump(p)==before,"invalid indices precede empty shortcut");
  return true;
}
/*! @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001679
*/
bool projection_preserves_cache_histories() {
  const Variable x(0);
  NNC_Polyhedron p(one_sided_rows());check_seed(p,Variables_Set(x));
  (void)p.minimized_generators();check_seed(p,Variables_Set(x));
  p.add_constraint(Variable(1)<=1);check_seed(p,Variables_Set(x));
  C_Polyhedron g(box_rows(5));(void)g.minimized_generators();g.add_generator(point(3*x));check_seed(g,Variables_Set(x));
  return true;
}
/*! @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001679
    @verifies PPL-SPEC-001683
*/
bool equality_projection_preserves_relations() {
  const Variable x(0),y(1),z(2);
  for(int a:{-6,-2,-1,1,2,6})for(int b:{-3,-1,1,3,9})for(unsigned kind=0;kind<3;++kind) {
    Constraint_System cs;cs.set_space_dimension(5);cs.insert(a*z+y-1==0);
    const Linear_Expression e=b*z+x;
    cs.insert(kind==0?Constraint(e==0):kind==1?Constraint(e>=0):Constraint(e>0));
    check_rows<NNC_Polyhedron>(cs,Variables_Set(z));
    if(kind!=2)check_rows<C_Polyhedron>(cs,Variables_Set(z));
  }
  Constraint_System duplicates;duplicates.set_space_dimension(5);
  duplicates.insert(x-y==0);duplicates.insert(x-y==0);duplicates.insert(x-y>=0);
  check_rows<C_Polyhedron>(duplicates,Variables_Set(x));
  duplicates.insert(x-y>0);check_rows<NNC_Polyhedron>(duplicates,Variables_Set(x));
  return true;
}
/*! @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001679
*/
bool pair_projection_preserves_open_boundaries() {
  const Variable x(0),y(1),z(2);
  for(unsigned mask=0;mask<4;++mask) {
    Constraint_System cs;cs.set_space_dimension(5);
    cs.insert(mask&1?Constraint(x>2*y):Constraint(x>=2*y));
    cs.insert(mask&2?Constraint(3*x<z):Constraint(3*x<=z));
    NNC_Polyhedron expected(4);expected.add_constraint(mask?Constraint(Variable(1)>6*Variable(0)):Constraint(Variable(1)>=6*Variable(0)));
    check_rows<NNC_Polyhedron>(cs,Variables_Set(x),&expected);
    if(!mask){C_Polyhedron c(4);c.add_constraint(Variable(1)>=6*Variable(0));check_rows<C_Polyhedron>(cs,Variables_Set(x),&c);}
  }
  for(bool strict:{false,true}) {
    Constraint_System cs;cs.set_space_dimension(5);cs.insert(x>=0);cs.insert(strict?Constraint(x<0):Constraint(x<=-1));check_rows<NNC_Polyhedron>(cs,Variables_Set(x));
  }
  for(dimension_type n:{dimension_type{5},dimension_type{8}}) {
    auto cs=box_rows(n);Variables_Set vars;for(dimension_type i=0;i<n/2;++i)vars.insert(i);
    C_Polyhedron expected(box_rows(n-vars.size()));check_rows<C_Polyhedron>(cs,vars,&expected);
  }
  return true;
}
/*! @verifies PPL-SPEC-001356
    @verifies PPL-SPEC-001679
*/
bool randomized_projection_matches_generators() {
#if PPL_COEFFICIENT_BITS == 0
  std::mt19937 rng(20261106);
  for(unsigned trial=0;trial<600;++trial) {
    Constraint_System closed,open;closed.set_space_dimension(5);open.set_space_dimension(5);
    for(unsigned row=0;row<8;++row) {
      Linear_Expression e(int(rng()%7)-3);
      for(unsigned v=0;v<3;++v)e+=(int(rng()%5)-2)*Variable(v);
      const unsigned kind=rng()%5;closed.insert(kind==0?Constraint(e==0):Constraint(e>=0));
      open.insert(kind==0?Constraint(e==0):kind==1?Constraint(e>0):Constraint(e>=0));
    }
    Variables_Set vars;vars.insert(0);if(trial%2)vars.insert(2);
    if(trial%7==0){vars.insert(1);vars.insert(3);vars.insert(4);}
    check_rows<C_Polyhedron>(closed,vars);check_rows<NNC_Polyhedron>(open,vars);
  }
#endif
  return true;
}
}
BEGIN_MAIN
DO_TEST(one_sided_projection_matches_literals);
DO_TEST(projection_keeps_constant_meanings);
DO_TEST(projection_preserves_entry_checks);
DO_TEST(projection_preserves_cache_histories);
DO_TEST(equality_projection_preserves_relations);
DO_TEST(pair_projection_preserves_open_boundaries);
DO_TEST(randomized_projection_matches_generators);
END_MAIN
