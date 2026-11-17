/* Test exact feasibility of strict mixed-integer systems.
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
#include <sstream>
#include <vector>
namespace {

// Independent always-slack encoding, including integer-supported strict rows.
/*!
  @verifies PPL-SPEC-001669
  @verifies PPL-SPEC-001671
*/
bool reference(const Constraint_System& cs,const Variables_Set& integers) {
  const dimension_type n=cs.space_dimension();const Variable slack(n);MIP_Problem m(n+1);m.add_to_integer_space_dimensions(integers);
  for(const Constraint& c:cs) {
    if(c.is_strict_inequality()){Linear_Expression e(c.expression());e.set_space_dimension(n+1);e.set_coefficient(slack,-1);m.add_constraint(e>=0);}
    else m.add_constraint(c);
  }
  m.add_constraint(slack>=0);m.add_constraint(slack<=1);m.set_objective_function(slack);
  if(m.solve()==UNFEASIBLE_MIP_PROBLEM)return false;Coefficient n1,d1;m.optimal_value(n1,d1);return n1>0;
}
/*! @verifies PPL-SPEC-001669 */
bool open_closed_and_mixed_layers() {
  Variable x(0),y(1);Variables_Set ix(x),both(x,y);
  Constraint_System interval;interval.insert(x>0);interval.insert(x<1);
  if(!is_mixed_integer_satisfiable(interval,Variables_Set())||is_mixed_integer_satisfiable(interval,ix))return false;
  Constraint_System layers;layers.insert(x>=0);layers.insert(x<=1);layers.insert(y>0);layers.insert(y<1-x);
  if(!is_mixed_integer_satisfiable(layers,ix))return false;layers.insert(x==1);
  if(is_mixed_integer_satisfiable(layers,ix))return false;
  Constraint_System separated;separated.insert(y>1);separated.insert(y<0);
  if(is_mixed_integer_satisfiable(separated,ix))return false;
  Constraint_System point;point.insert(x==0);point.insert(2*y==1);
  return is_mixed_integer_satisfiable(point,ix)&&!is_mixed_integer_satisfiable(point,both);
}
/*! @verifies PPL-SPEC-001669
    @verifies PPL-SPEC-001671 */
bool slack_routes_and_independent_reference() {
  Variable x(0),y(1);Variables_Set ix(x),none;
  for(bool reverse : {false,true})for(bool integer_support : {false,true}) {
    Constraint_System cs;cs.set_space_dimension(2);
    cs.insert(x>=-1);cs.insert(x<=2);cs.insert(y<=2);
    cs.insert(integer_support?Constraint(x>0):Constraint(x>=0));
    cs.insert(reverse?Constraint(y<0):Constraint(y>0));
    if(is_mixed_integer_satisfiable(cs,ix)!=reference(cs,ix))return false;
  }
  // Both strict rows need one shared continuous slack coordinate.
  Constraint_System two;two.insert(y>0);two.insert(y<1);two.insert(x>0);two.insert(x<2);
  for(const Variables_Set& selected : {none,ix,Variables_Set(x,y)})
    if(is_mixed_integer_satisfiable(two,selected)!=reference(two,selected))return false;
  for(int shift=-2;shift<=2;++shift) {
    Constraint_System cs;cs.insert(2*x>2*shift);cs.insert(2*x<2*shift+2);
    for(const Variables_Set& selected : {none,ix})if(is_mixed_integer_satisfiable(cs,selected)!=reference(cs,selected))return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001669 */
bool constants_empty_and_source_preservation() {
  Variable x(0);for(unsigned n : {0u,2u})for(bool truth : {false,true}) {
    Constraint_System cs;cs.set_space_dimension(n);cs.insert(truth?Constraint(0*x+1>0):Constraint(0*x>0));
    std::ostringstream before;cs.ascii_dump(before);
    if(is_mixed_integer_satisfiable(cs,Variables_Set())!=truth)return false;
    std::ostringstream after;cs.ascii_dump(after);if(after.str()!=before.str())return false;
  }
  Constraint_System empty;if(!is_mixed_integer_satisfiable(empty,Variables_Set()))return false;
  bool rejected=false;try{is_mixed_integer_satisfiable(empty,Variables_Set(x));}catch(const std::invalid_argument&){rejected=true;}
  return rejected;
}
/*! @verifies PPL-SPEC-001669 */
bool rational_slacks_and_integral_normalization() {
  Variable x(0),y(1);Constraint_System cs;cs.insert(3*x>1);cs.insert(2*x<1);
  if(!is_mixed_integer_satisfiable(cs,Variables_Set()))return false;
  if(is_mixed_integer_satisfiable(cs,Variables_Set(x)))return false;
  Constraint_System integral;integral.insert(x>0);integral.insert(x<2);integral.insert(2*y==1);
  return is_mixed_integer_satisfiable(integral,Variables_Set(x))&&!is_mixed_integer_satisfiable(integral,Variables_Set(x,y));
}
} // namespace
BEGIN_MAIN
DO_TEST(open_closed_and_mixed_layers);
DO_TEST(slack_routes_and_independent_reference);
DO_TEST(constants_empty_and_source_preservation);
DO_TEST(rational_slacks_and_integral_normalization);
END_MAIN
