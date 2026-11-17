/* Test HH95 closed-polyhedron edge extrapolation.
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
  @verifies PPL-SPEC-001667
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
  @verifies PPL-SPEC-001667
*/
std::string dump(const C_Polyhedron& p) {
  std::ostringstream out;
  p.ascii_dump(out);
  return out.str();
}
/*!
  @verifies PPL-SPEC-001667
*/
C_Polyhedron reload(const C_Polyhedron& p) {
  std::istringstream input(dump(p));
  C_Polyhedron q;
  if (!q.ascii_load(input)) throw std::runtime_error("reload failed");
  return q;
}

// Mathematical coefficient sums in unbounded integers, not configured Coefficient.
/*!
  @verifies PPL-SPEC-001667
*/
bool saturated(const Constraint& c,const Generator& g) {
  mpz_class v,a,b,d;assign_r(d,g.is_point()?g.divisor():Coefficient_zero(),ROUND_NOT_NEEDED);
  assign_r(b,c.inhomogeneous_term(),ROUND_NOT_NEEDED);v=b*d;
  for(dimension_type k=0;k<c.space_dimension();++k) {
    assign_r(a,c.coefficient(Variable(k)),ROUND_NOT_NEEDED);assign_r(b,g.coefficient(Variable(k)),ROUND_NOT_NEEDED);v+=a*b;
  }
  return v==0;
}
// Independent edge test: construct the pair's minimal face and find its dimension.
/*!
  @verifies PPL-SPEC-001667
*/
C_Polyhedron reference(const C_Polyhedron& p,const C_Polyhedron& q) {
  if(p.is_empty())return q;if(q.is_empty())return p;
  C_Polyhedron h(p);h.upper_bound_assign(q);
  const Generator_System gs(h.minimized_generators());
  const Constraint_System cs(h.minimized_constraints());
  C_Polyhedron old(p);dimension_type lineality=0;
  std::vector<Generator> vertices;
  for(const Generator& g:gs) {
    if(g.is_line()){old.add_generator(g);++lineality;}
    else if(g.is_point())vertices.push_back(g);
  }
  Generator_System rays;rays.set_space_dimension(p.space_dimension());
  for(const Generator& a:vertices)if(old.relation_with(a).implies(Poly_Gen_Relation::subsumes()))
    for(const Generator& b:vertices)if(!old.relation_with(b).implies(Poly_Gen_Relation::subsumes())) {
      C_Polyhedron face(h);
      for(const Constraint& c:cs)if(saturated(c,a)&&saturated(c,b))face.add_constraint(Linear_Expression(c.expression())==0);
      if(face.affine_dimension()==lineality+1) {
        // Small fixtures admit this independent direct rational difference.
        Linear_Expression av(a.expression()),bv(b.expression());
        av.set_inhomogeneous_term(0);bv.set_inhomogeneous_term(0);
        rays.insert(ray(a.divisor()*bv-b.divisor()*av));
      }
    }
  if(!rays.empty())h.add_generators(rays);return h;
}
/*!
  @verifies PPL-SPEC-001667
*/
bool compare(const C_Polyhedron& p,const C_Polyhedron& q) {
  const C_Polyhedron source(q);C_Polyhedron result(p);result.HH95_extrapolation_assign(q);
  return result==reference(p,q)&&result.contains(p)&&result.contains(q)&&q==source&&result.OK();
}
/*! @verifies PPL-SPEC-001667 */
bool literal_edges_and_rational_directions() {
  Variable x(0),y(1);C_Polyhedron origin(2,EMPTY);origin.add_generator(point(0*y));
  C_Polyhedron triangle(2);triangle.add_constraint(x>=0);triangle.add_constraint(y>=0);triangle.add_constraint(x+y<=1);
  C_Polyhedron actual(origin);actual.HH95_extrapolation_assign(triangle);
  C_Polyhedron expected(2);expected.add_constraint(x>=0);expected.add_constraint(y>=0);
  if(actual!=expected||!compare(origin,triangle))return false;
  C_Polyhedron a(2,EMPTY);a.add_generator(point(0*y));C_Polyhedron b(2,EMPTY);b.add_generator(point(3*x+2*y,6));
  actual=a;actual.HH95_extrapolation_assign(b);expected=C_Polyhedron(2);expected.add_constraint(2*x==3*y);expected.add_constraint(y>=0);
  if(actual!=expected||!compare(a,b))return false;
  a=C_Polyhedron(1,EMPTY);a.add_generator(point(x,2));b=C_Polyhedron(1,EMPTY);b.add_generator(point(x,3));
  actual=a;actual.HH95_extrapolation_assign(b);expected=C_Polyhedron(1);expected.add_constraint(2*x<=1);
  return actual==expected&&compare(a,b)&&compare(b,a);
}
/*! @verifies PPL-SPEC-001667 */
bool nonsimple_edges_diagonals_and_unbounded_faces() {
  Variable x(0),y(1),z(2);
  Generator_System pyramid(point(z));
  for(int a : {-1,1})for(int b : {-1,1})pyramid.insert(point(a*x+b*y));
  C_Polyhedron p(3,EMPTY);p.add_generator(point(z));
  if(!compare(p,C_Polyhedron(pyramid)))return false;
  Generator_System octa;
  for(int sign : {-1,1}){octa.insert(point(sign*x));octa.insert(point(sign*y));octa.insert(point(sign*z));}
  if(!compare(p,C_Polyhedron(octa)))return false;
  C_Polyhedron corner(2,EMPTY);corner.add_generator(point(0*y));
  C_Polyhedron box=make_box(2,0,1);
  if(!compare(corner,box))return false;
  box.add_generator(ray(x));
  return compare(corner,box);
}
/*! @verifies PPL-SPEC-001667 */
bool quotient_lineality_is_geometric() {
  Variable x(0),y(1),z(2),w(3);
  C_Polyhedron p(4,EMPTY);p.add_generator(point(2*x));
  Generator_System gs(point(0*w));gs.insert(point(z));gs.insert(line(x));gs.insert(line(y));
  C_Polyhedron q(gs),actual(p);actual.HH95_extrapolation_assign(q);
  C_Polyhedron expected(4);expected.add_constraint(w==0);expected.add_constraint(z>=0);
  return actual==expected&&compare(p,q)&&compare(C_Polyhedron(4),q);
}
/*! @verifies PPL-SPEC-001667 */
bool empty_zero_self_and_bad_dimensions() {
  for(unsigned n : {0u,2u})for(bool ep : {false,true})for(bool eq : {false,true}) {
    C_Polyhedron p(n,ep?EMPTY:UNIVERSE),q(n,eq?EMPTY:UNIVERSE);
    if(!compare(p,q))return false;
    C_Polyhedron alias(p);alias.HH95_extrapolation_assign(alias);if(alias!=p)return false;
    for(bool empty : {false,true}) {
      const std::string before=dump(p);bool caught=false;
      try{p.HH95_extrapolation_assign(C_Polyhedron(n+1,empty?EMPTY:UNIVERSE));}
      catch(const std::invalid_argument&){caught=true;}
      if(!caught||dump(p)!=before)return false;
    }
  }
  return true;
}
/*! @verifies PPL-SPEC-001667 */
bool representation_histories_and_clouds() {
  Variable x(0),y(1);C_Polyhedron p=make_box(2,0,1),q=make_box(2,0,2);
  (void)p.generators();p.add_constraint(x+y<=1);(void)q.constraints();q.add_generator(point(-x));
  if(!compare(p,q)||!compare(reload(p),reload(q)))return false;
  for(int seed=0;seed<4;++seed) {
    Generator_System a(point(0*y)),b(point(x+y));
    for(int k=0;k<3;++k){a.insert(point(((seed+k)%3-1)*x+((seed+2*k)%3-1)*y));b.insert(point(((seed+2*k+1)%3-1)*x+((seed+k+1)%3-1)*y));}
    if(!compare(C_Polyhedron(a),C_Polyhedron(b)))return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001667
    @verifies PPL-SPEC-001665 */
bool extrapolation_precision_and_nonstabilization() {
  Variable x(0),y(1);C_Polyhedron old=make_box(2,0,1),next=make_box(2,-1,2),hh(old),hpw(old);
  hh.HH95_extrapolation_assign(next);hpw.HPW01_extrapolation_assign(next);
  if(hh!=next||!hpw.is_universe())return false;
  // The reverse ordering also fails: the edge (1,1)->(2,0) crosses y=0,
  // while HPW01 retains that boundary because it meets the old square.
  C_Polyhedron tip(2,EMPTY);tip.add_generator(point(2*x));
  C_Polyhedron other_hh(old),other_hpw(old),hull(old);hull.upper_bound_assign(tip);
  other_hh.HH95_extrapolation_assign(tip);other_hpw.HPW01_extrapolation_assign(tip);
  if(other_hpw!=hull||other_hpw.contains(other_hh))return false;
  C_Polyhedron h79(next);h79.H79_widening_assign(old);if(!h79.contains(hh)||h79==hh)return false;
  for(int i=1;i<=3;++i) {
    C_Polyhedron p(2);p.add_constraint(x>=0);p.add_constraint(y>=0);p.add_constraint(y<=i*x);
    C_Polyhedron q(2);q.add_constraint(x>=0);q.add_constraint(y>=0);q.add_constraint(y<=(i+1)*x);
    C_Polyhedron entry(p);p.HH95_extrapolation_assign(q);if(p!=q||p==entry)return false;
  }
  return true;
}
} // namespace
BEGIN_MAIN
DO_TEST(literal_edges_and_rational_directions);
DO_TEST(nonsimple_edges_diagonals_and_unbounded_faces);
DO_TEST(quotient_lineality_is_geometric);
DO_TEST(empty_zero_self_and_bad_dimensions);
DO_TEST(representation_histories_and_clouds);
DO_TEST(extrapolation_precision_and_nonstabilization);
END_MAIN
