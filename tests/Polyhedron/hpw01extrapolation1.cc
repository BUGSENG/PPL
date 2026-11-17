/* Test HPW01 closed-polyhedron extrapolation.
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
/*!
  @verifies PPL-SPEC-001665
*/
C_Polyhedron make_box(unsigned n, int lo, int hi) {
  C_Polyhedron p(n);
  for (unsigned i = 0; i < n; ++i) {
    p.add_constraint(Variable(i) >= lo);
    p.add_constraint(Variable(i) <= hi);
  }
  return p;
}
/*!
  @verifies PPL-SPEC-001665
*/
std::string dump(const C_Polyhedron& p) {
  std::ostringstream out;
  p.ascii_dump(out);
  return out.str();
}
/*!
  @verifies PPL-SPEC-001665
*/
C_Polyhedron reload(const C_Polyhedron& p) {
  std::istringstream input(dump(p));
  C_Polyhedron q;
  if (!q.ascii_load(input)) throw std::runtime_error("reload failed");
  return q;
}

// Independent boundary-intersection definition, using only public operations.
/*!
  @verifies PPL-SPEC-001665
*/
C_Polyhedron reference(const C_Polyhedron& p, const C_Polyhedron& q) {
  if (p.is_empty()) return q;
  if (q.is_empty()) return p;
  C_Polyhedron h(p);
  h.upper_bound_assign(q);
  Constraint_System keep;
  keep.set_space_dimension(p.space_dimension());
  for (const Constraint& c : h.minimized_constraints()) {
    C_Polyhedron face(p);
    face.add_constraint(Linear_Expression(c.expression()) == 0);
    if (c.is_equality() || !face.is_empty()) keep.insert(c);
  }
  return C_Polyhedron(keep);
}
/*!
  @verifies PPL-SPEC-001665
*/
bool compare(const C_Polyhedron& p, const C_Polyhedron& q) {
  const C_Polyhedron old_q(q);
  C_Polyhedron result(p), expected = reference(p, q);
  result.HPW01_extrapolation_assign(q);
  return result == expected && result.contains(p) && result.contains(q)
    && q == old_q && result.OK();
}
/*! @verifies PPL-SPEC-001665 */
bool literal_contact_and_equalities() {
  Variable x(0), y(1), z(2);
  C_Polyhedron origin(2, EMPTY);
  origin.add_generator(point(0*y));
  C_Polyhedron triangle(2);
  triangle.add_constraint(x >= 0);
  triangle.add_constraint(y >= 0);
  triangle.add_constraint(x+y <= 1);
  C_Polyhedron actual(origin), expected(2);
  expected.add_constraint(x >= 0);
  expected.add_constraint(y >= 0);
  actual.HPW01_extrapolation_assign(triangle);
  if (actual != expected || !compare(origin, triangle)) return false;
  C_Polyhedron inside=make_box(2,0,1), outside=make_box(2,-1,2);
  inside.HPW01_extrapolation_assign(outside);
  if (!inside.is_universe()) return false;
  C_Polyhedron line(3); line.add_constraint(y == 0); line.add_constraint(z == 0);
  C_Polyhedron strip(3); strip.add_constraint(y >= 0); strip.add_constraint(y <= 1); strip.add_constraint(z == 0);
  actual = line; actual.HPW01_extrapolation_assign(strip);
  expected = C_Polyhedron(3); expected.add_constraint(y >= 0); expected.add_constraint(z == 0);
  return actual == expected && compare(line, strip);
}
/*! @verifies PPL-SPEC-001665 */
bool independent_geometry_and_rational_points() {
  Variable x(0), y(1);
  for (unsigned d=1;d<=2;++d)
    if (!compare(make_box(d,0,1),make_box(d,0,2))
        || !compare(make_box(d,0,1),make_box(d,-1,2))) return false;
  for (int seed=0;seed<4;++seed) {
    Generator_System a,b;
    a.insert(point(0*y)); b.insert(point(x+y));
    for (int k=0;k<4;++k) {
      a.insert(point(((seed+k)%3-1)*x+((seed+2*k)%3-1)*y));
      b.insert(point(((seed+2*k+1)%3-1)*x+((seed+k+1)%3-1)*y));
    }
    if (!compare(C_Polyhedron(a),C_Polyhedron(b))) return false;
  }
  Generator_System a(point(0*y)),b(point(x,2));
  a.insert(point(y,2)); b.insert(point(x+y,2));
  return compare(C_Polyhedron(a),C_Polyhedron(b));
}
/*! @verifies PPL-SPEC-001665 */
bool empty_zero_self_and_validation() {
  for (unsigned n : {0u,2u}) for (bool ep : {false,true}) for(bool eq : {false,true}) {
    C_Polyhedron p(n,ep?EMPTY:UNIVERSE),q(n,eq?EMPTY:UNIVERSE);
    if (!compare(p,q)) return false;
    C_Polyhedron alias(p); alias.HPW01_extrapolation_assign(alias);
    if (alias != p) return false;
    for(bool other_empty : {false,true}) {
      const std::string before=dump(p); bool rejected=false;
      try {p.HPW01_extrapolation_assign(C_Polyhedron(n+1,other_empty?EMPTY:UNIVERSE));}
      catch(const std::invalid_argument&) {rejected=true;}
      if (!rejected || dump(p)!=before) return false;
    }
  }
  return true;
}
/*! @verifies PPL-SPEC-001665 */
bool pending_redundant_and_reloaded_descriptions() {
  Variable x(0),y(1);
  C_Polyhedron p=make_box(2,0,1),q=make_box(2,0,2);
  (void)p.generators();p.add_constraint(x+y<=1);
  (void)q.constraints();q.add_generator(point(-x));
  if (!compare(p,q) || !compare(reload(p),reload(q))) return false;
  C_Polyhedron a(p),b(q);a.add_constraint(2*x>=0);b.add_constraint(y<=3);
  a.HPW01_extrapolation_assign(b);p.HPW01_extrapolation_assign(q);
  return a==p;
}
/*! @verifies PPL-SPEC-001665 */
bool ascending_cones_need_not_stabilize() {
  Variable x(0),y(1);
  for (int i=1;i<=3;++i) {
    C_Polyhedron p(2);p.add_constraint(x>=0);p.add_constraint(y>=0);p.add_constraint(y<=i*x);
    C_Polyhedron q(2);q.add_constraint(x>=0);q.add_constraint(y>=0);q.add_constraint(y<=(i+1)*x);
    C_Polyhedron old(p);p.HPW01_extrapolation_assign(q);
    if (p!=q || p==old) return false;
  }
  return true;
}
} // namespace
BEGIN_MAIN
DO_TEST(literal_contact_and_equalities);
DO_TEST(independent_geometry_and_rational_points);
DO_TEST(empty_zero_self_and_validation);
DO_TEST(pending_redundant_and_reloaded_descriptions);
DO_TEST(ascending_cones_need_not_stabilize);
END_MAIN
