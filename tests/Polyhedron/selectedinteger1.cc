/* Test selected-coordinate integer-point queries.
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




#include "ppl_test.hh"
#include <sstream>
#include <vector>
namespace {

/*! @verifies PPL-SPEC-001670 */
bool selected_coordinates_and_old_all_integer_meaning() {
  Variable x(0),y(1);NNC_Polyhedron p(2);p.add_constraint(x==0);p.add_constraint(2*y==1);
  return p.contains_integer_point(Variables_Set(x))&&!p.contains_integer_point(Variables_Set(x,y))&&!p.contains_integer_point()&&p.contains_integer_point(Variables_Set());
}
/*! @verifies PPL-SPEC-001670 */
bool open_boundaries_and_degenerate_values() {
  Variable x(0),y(1);NNC_Polyhedron p(2);p.add_constraint(x>0);p.add_constraint(x<1);p.add_constraint(y==0);
  if(p.contains_integer_point(Variables_Set(x))||!p.contains_integer_point(Variables_Set(y)))return false;
  for(unsigned n : {0u,2u})for(bool empty : {false,true}) {
    C_Polyhedron c(n,empty?EMPTY:UNIVERSE);NNC_Polyhedron q(c);
    Variables_Set all;for(unsigned k=0;k<n;++k)all.insert(Variable(k));
    for(const Variables_Set& selection : {all,Variables_Set()})
      if(c.contains_integer_point(selection)==empty||q.contains_integer_point(selection)==empty)return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001670 */
bool histories_reload_and_validation() {
  Variable x(0),y(1),z(2);NNC_Polyhedron p(2);p.add_constraint(x>=0);p.add_constraint(2*y==1);(void)p.generators();p.add_constraint(x<1);
  const NNC_Polyhedron original(p);const Variables_Set selection(x);
  if(!p.contains_integer_point(selection)||p!=original)return false;
  std::ostringstream out;p.ascii_dump(out);std::istringstream in(out.str());NNC_Polyhedron reloaded;
  if(!reloaded.ascii_load(in)||!reloaded.contains_integer_point(selection))return false;
  bool bad=false;try{p.contains_integer_point(Variables_Set(z));}catch(const std::invalid_argument&){bad=true;}
  if(!bad||p!=original)return false;
  C_Polyhedron closed(p);return closed.contains_integer_point(selection);
}
/*! @verifies PPL-SPEC-001670 */
bool finite_selected_witness_oracle() {
  Variable x(0),y(1);
  for(int a=-2;a<=2;++a)for(int b=-2;b<=2;++b) {
    NNC_Polyhedron p(2);p.add_constraint(2*x==a);p.add_constraint(2*y==b);
    if(p.contains_integer_point(Variables_Set(x))!=(a%2==0)||p.contains_integer_point(Variables_Set(y))!=(b%2==0)||p.contains_integer_point(Variables_Set(x,y))!=(a%2==0&&b%2==0))return false;
  }
  return true;
}
} // namespace
BEGIN_MAIN
DO_TEST(selected_coordinates_and_old_all_integer_meaning);
DO_TEST(open_boundaries_and_degenerate_values);
DO_TEST(histories_reload_and_validation);
DO_TEST(finite_selected_witness_oracle);
END_MAIN
