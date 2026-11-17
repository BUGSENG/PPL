/* Test bounded Chvatal half-pair refinement.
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
  @verifies PPL-SPEC-001666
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
  @verifies PPL-SPEC-001666
*/
std::string dump(const C_Polyhedron& p) {
  std::ostringstream out;
  p.ascii_dump(out);
  return out.str();
}
/*!
  @verifies PPL-SPEC-001666
*/
C_Polyhedron reload(const C_Polyhedron& p) {
  std::istringstream input(dump(p));
  C_Polyhedron q;
  if (!q.ascii_load(input)) throw std::runtime_error("reload failed");
  return q;
}

/*!
  @verifies PPL-SPEC-001666
*/
mpz_class integer(Coefficient_traits::const_reference c) {
  mpz_class v; assign_r(v,c,ROUND_NOT_NEEDED);return v;
}
/*!
  @verifies PPL-SPEC-001666
*/
Coefficient coefficient(const mpz_class& z) {
  Coefficient c;assign_r(c,z,ROUND_NOT_NEEDED);return c;
}
// Unbounded integer arithmetic and an explicit examined-prefix counter.
/*!
  @verifies PPL-SPEC-001666
*/
C_Polyhedron reference(C_Polyhedron p, dimension_type budget) {
  p.drop_some_non_integer_points();
  if (p.is_empty()) return p;
  const Constraint_System entry(p.minimized_constraints());
  Constraint_System cuts;
  dimension_type count=0;
  for(auto i=entry.begin();i!=entry.end();++i) {
    if (i->is_equality()) continue;
    auto j=i;
    for(++j;j!=entry.end();++j) {
      if (j->is_equality()) continue;
      if(count==budget) {p.add_constraints(cuts);return p;}
      ++count;
      const mpz_class b=integer(i->inhomogeneous_term())+integer(j->inhomogeneous_term());
      if(mpz_even_p(b.get_mpz_t())) continue;
      Linear_Expression e; e.set_space_dimension(p.space_dimension());
      bool eligible=true;
      for(dimension_type k=0;k<p.space_dimension();++k) {
        const Variable v(k);const mpz_class a=integer(i->coefficient(v))+integer(j->coefficient(v));
        if(mpz_odd_p(a.get_mpz_t())) {eligible=false;break;}
        e.set_coefficient(v,coefficient(mpz_class(a/2)));
      }
      if(eligible) {
        mpz_class rounded;mpz_fdiv_q_2exp(rounded.get_mpz_t(),b.get_mpz_t(),1);
        e.set_inhomogeneous_term(coefficient(rounded));cuts.insert(e>=0);
      }
    }
  }
  p.add_constraints(cuts);return p;
}
/*!
  @verifies PPL-SPEC-001666
*/
C_Polyhedron triangle() {
  Variable x(0),y(1);C_Polyhedron p(2);
  p.add_constraint(x>=0);p.add_constraint(y>=0);p.add_constraint(x+y<=1);p.add_constraint(-x+y<=0);return p;
}
/*!
  @verifies PPL-SPEC-001666
*/
bool compare(const C_Polyhedron& p,dimension_type budget) {
  C_Polyhedron q(p);q.refine_with_chvatal_cuts(budget);
  return q==reference(p,budget)&&p.contains(q)&&q.OK();
}
/*! @verifies PPL-SPEC-001666 */
bool literal_integer_hull_gain() {
  Variable x(0),y(1);C_Polyhedron p=triangle(),existing=p;
  existing.drop_some_non_integer_points();p.refine_with_chvatal_cuts(100);
  C_Polyhedron exact(2);exact.add_constraint(y==0);exact.add_constraint(x>=0);exact.add_constraint(x<=1);
  return p==exact&&existing!=exact&&existing.contains(p);
}
/*! @verifies PPL-SPEC-001666 */
bool negative_floor_and_integer_witnesses() {
  Variable x(0),y(1);
  for(int sign : {-1,1})for(int offset : {-2,-1,0,1,2}) {
    C_Polyhedron p=triangle();p.affine_image(x,sign*x+offset);C_Polyhedron q(p);
    q.refine_with_chvatal_cuts(100);
    if(!p.contains(q)||!compare(p,100))return false;
    for(int a=-4;a<=4;++a)for(int b=-2;b<=2;++b) {
      const Generator g=point(a*x+b*y);
      if(p.relation_with(g).implies(Poly_Gen_Relation::subsumes())
         !=q.relation_with(g).implies(Poly_Gen_Relation::subsumes()))return false;
    }
  }
  return true;
}
/*! @verifies PPL-SPEC-001666 */
bool budgets_and_rejected_pairs() {
  Variable x(0),y(1);
  C_Polyhedron p=triangle();
  for(dimension_type n : {0u,1u,2u,3u,4u,100u})if(!compare(p,n))return false;
  for(unsigned d : {1u,2u})for(int hi : {1,2})
    for(dimension_type n : {0u,1u,2u,100u})if(!compare(make_box(d,0,hi),n))return false;
  C_Polyhedron slab(2);slab.add_constraint(x+y>=0);slab.add_constraint(x-y>=-1);slab.add_constraint(x<=2);
  return compare(slab,100);
}
/*! @verifies PPL-SPEC-001666 */
bool equalities_unbounded_and_degenerate_sets() {
  Variable x(0),y(1),z(2),w(3);
  const C_Polyhedron base=triangle();
  C_Polyhedron affine(4);affine.add_constraint(z==0);affine.add_constraint(w==0);
  for(const Constraint& c:base.constraints())affine.add_constraint(c);
  if(!compare(affine,100))return false;
  for(unsigned d : {0u,1u,2u})for(bool empty : {false,true})
    for(dimension_type budget : {0u,1u,100u})if(!compare(C_Polyhedron(d,empty?EMPTY:UNIVERSE),budget))return false;
  C_Polyhedron plane(3);plane.add_constraint(z==0);
  if(!compare(plane,100))return false;
  C_Polyhedron unbounded(3);for(const Constraint& c:base.constraints())unbounded.add_constraint(c);
  if(!compare(unbounded,100))return false;
  C_Polyhedron half(2);half.add_constraint(x>=0);
  return compare(half,100);
}
/*! @verifies PPL-SPEC-001666 */
bool pending_reload_and_repeated_refinement() {
  Variable x(0),y(1);C_Polyhedron p=triangle();(void)p.generators();p.add_constraint(x<=1);
  if(!compare(p,100)||!compare(reload(p),100))return false;
  C_Polyhedron first(p);first.refine_with_chvatal_cuts(1);
  C_Polyhedron second(first);second.refine_with_chvatal_cuts(100);
  if(!first.contains(second)||!compare(first,100))return false;
  C_Polyhedron fractional(1);fractional.add_constraint(2*x==1);
  return compare(fractional,100);
}
} // namespace
BEGIN_MAIN
DO_TEST(literal_integer_hull_gain);
DO_TEST(negative_floor_and_integer_witnesses);
DO_TEST(budgets_and_rejected_pairs);
DO_TEST(equalities_unbounded_and_degenerate_sets);
DO_TEST(pending_reload_and_repeated_refinement);
END_MAIN
