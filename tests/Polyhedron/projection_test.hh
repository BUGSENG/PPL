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

#ifndef PPL_TEST_CONSTRAINT_PROJECTION_HH
#define PPL_TEST_CONSTRAINT_PROJECTION_HH
#include "ppl_test.hh"
#include <random>
#include <sstream>
#include <vector>
namespace projection_test {
inline void require(bool b,const char* message) {
  if(!b)throw std::runtime_error(message);
}
template<class P>std::string dump(const P& p) {
  std::ostringstream out;p.ascii_dump(out);return out.str();
}
inline Constraint_System box_rows(dimension_type n,int lo=0,int hi=2) {
  Constraint_System cs;cs.set_space_dimension(n);
  for(dimension_type i=0;i<n;++i) {
    cs.insert(Variable(i)>=lo);cs.insert(Variable(i)<=hi);
  }
  return cs;
}
template<class P>void check_seed(const P& seed,const Variables_Set& vars,
                                const P* literal=nullptr) {
  const std::string before=dump(seed);
  P p(seed),reference(seed);(void)reference.minimized_generators();
  reference.remove_space_dimensions(vars);p.remove_space_dimensions(vars);
  require(p==reference,"exact generator-reference projection");
  if(literal)require(p==*literal,"literal projection");
  require(p.OK()&&dump(seed)==before,"valid result and unchanged seed");
  P loaded(p.space_dimension(),EMPTY);std::istringstream in(dump(p));
  require(loaded.ascii_load(in)&&loaded==p,"reloadable projection");
}
template<class P>void check_rows(const Constraint_System& cs,const Variables_Set& vars,
                                const P* literal=nullptr) {
  check_seed(P(cs),vars,literal);
}
inline Constraint_System one_sided_rows() {
  Constraint_System cs;cs.set_space_dimension(5);
  for(dimension_type i=1;i<5;++i) {
    cs.insert(Variable(i)>=0);cs.insert(Variable(i)<=2);
  }
  cs.insert(Variable(0)>Variable(1)+1);
  return cs;
}
struct Projection_Access_Tag {
  using type=bool(Polyhedron::*)(const Variables_Set&);
  friend type projection_member(Projection_Access_Tag);
};
template<class Tag,typename Tag::type Member>
struct Projection_Access {
  friend typename Tag::type projection_member(Tag) {return Member;}
};
template struct Projection_Access<Projection_Access_Tag,
  &Polyhedron::try_constraint_projection>;
inline bool attempt(Polyhedron& p,const Variables_Set& vars) {
  return (p.*projection_member(Projection_Access_Tag{}))(vars);
}
template<class P>void rejected_unchanged(P p,const Variables_Set& vars) {
  const std::string before=dump(p);
  require(!attempt(p,vars)&&dump(p)==before,"exact rejection state");
}
template<class P>void accepted_exact(P p,const Variables_Set& vars) {
  P reference(p);(void)reference.minimized_generators();
  reference.remove_space_dimensions(vars);
  require(attempt(p,vars)&&p==reference&&p.OK(),"accepted exact projection");
}
inline Constraint_System equality_rows() {
  Constraint_System cs;cs.set_space_dimension(5);
  cs.insert(2*Variable(0)-Variable(1)+1==0);
  cs.insert(3*Variable(0)+Variable(2)>0);
  return cs;
}
inline Constraint_System pair_rows() {
  Constraint_System cs;cs.set_space_dimension(5);
  cs.insert(Variable(0)>=2*Variable(1));cs.insert(3*Variable(0)<Variable(2));
  return cs;
}
}
#endif
