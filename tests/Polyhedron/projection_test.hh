/* Removing space dimensions from a polyhedron.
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

#ifndef PPL_TEST_CONSTRAINT_PROJECTION_HH
#define PPL_TEST_CONSTRAINT_PROJECTION_HH
#include "ppl_test.hh"
#include <random>
#include <sstream>
#include <vector>
namespace projection_test {
/*!
  \brief Fail with the supplied diagnostic if an independent projection check
    is false.
  \param b Property that the independent projection check requires.
  \param message Diagnostic identifying a failed independent check.
  @verifies PPL-SPEC-001356
*/
inline void require(bool b,const char* message) {
  if(!b)throw std::runtime_error(message);
}
/*!
  \brief Capture the receiver representation for exact unchanged-state
    comparisons.
  \tparam P Concrete polyhedral/domain type used by the control.
  \param p Receiver whose representation is captured for comparison.
  \return Captured representation used to compare unchanged state or output.
  @verifies PPL-SPEC-001356
*/
template<class P>std::string dump(const P& p) {
  std::ostringstream out;p.ascii_dump(out);return out.str();
}
/*!
  \brief Build literal box constraints for the independent projection
    baseline.
  \param n Literal value or size used to construct this test input.
  \param lo Lower endpoint of the independently specified range.
  \param hi Upper endpoint of the independently specified range.
  \return Independent literal constraint description for the selected case.
  @verifies PPL-SPEC-001356
*/
inline Constraint_System box_rows(dimension_type n,int lo=0,int hi=2) {
  Constraint_System cs;cs.set_space_dimension(n);
  for(dimension_type i=0;i<n;++i) {
    cs.insert(Variable(i)>=lo);cs.insert(Variable(i)<=hi);
  }
  return cs;
}
/*!
  \brief Compare projection of a prepared value with the independent exact
    baseline.
  \tparam P Concrete polyhedral/domain type used by the control.
  \param seed Independent seed value for the projection comparison.
  \param vars Coordinates selected for exact projection.
  \param literal Optional independently constructed expected projected value.
  @verifies PPL-SPEC-001356
*/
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
/*!
  \brief Build a receiver from literal rows and compare its exact projection.
  \tparam P Concrete polyhedral/domain type used by the control.
  \param cs Constraint system describing the test input.
  \param vars Coordinates selected for exact projection.
  \param literal Optional independently constructed expected projected value.
  @verifies PPL-SPEC-001356
*/
template<class P>void check_rows(const Constraint_System& cs,const Variables_Set& vars,
                                const P* literal=nullptr) {
  check_seed(P(cs),vars,literal);
}
/*!
  \brief Builds constraint sign/equality patterns that distinguish the
    documented one-sided projection acceptance and rejection cases.
  \return Independent literal constraint description for the selected case.
  @verifies PPL-SPEC-001679
*/
inline Constraint_System one_sided_rows() {
  Constraint_System cs;cs.set_space_dimension(5);
  for(dimension_type i=1;i<5;++i) {
    cs.insert(Variable(i)>=0);cs.insert(Variable(i)<=2);
  }
  cs.insert(Variable(0)>Variable(1)+1);
  return cs;
}
/*!
  \brief Test access to the bounded constraint-projection attempt.
  @verifies PPL-SPEC-001679
*/
struct Projection_Access_Tag {
  using type=bool(Polyhedron::*)(const Variables_Set&);
  /* @verifies PPL-SPEC-001356 */
  friend type projection_member(Projection_Access_Tag);
};
/*!
  \brief Test access to the bounded constraint-projection attempt.
  \tparam Tag Tag selecting the private member or temporary-storage strategy.
  \tparam Member Private member pointer exposed by this access-control
    fixture.
  @verifies PPL-SPEC-001679
*/
template<class Tag,typename Tag::type Member>
struct Projection_Access {
  /*!
    \brief Test access to the bounded constraint-projection attempt.
    \return Reference value produced by this independent control.
    @verifies PPL-SPEC-001679
  */
  friend typename Tag::type projection_member(Tag) {return Member;}
};
template struct Projection_Access<Projection_Access_Tag,
  &Polyhedron::try_constraint_projection>;
/*!
  \brief Test access to the bounded constraint-projection attempt.
  \param p Receiver whose representation is captured for comparison.
  \param vars Coordinates selected for exact projection.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001679
*/
inline bool attempt(Polyhedron& p,const Variables_Set& vars) {
  return (p.*projection_member(Projection_Access_Tag{}))(vars);
}
/*!
  \brief Shared private-attempt checker verifies rejection preserves the
    complete receiver representation for the actual fast-path callers.
  \tparam P Concrete polyhedral/domain type used by the control.
  \param p Receiver whose representation is captured for comparison.
  \param vars Coordinates selected for exact projection.
  @verifies PPL-SPEC-001679
  @verifies PPL-SPEC-001684
  @verifies PPL-SPEC-001685
  @verifies PPL-SPEC-001686
  @verifies PPL-SPEC-001687
*/
template<class P>void rejected_unchanged(P p,const Variables_Set& vars) {
  const std::string before=dump(p);
  require(!attempt(p,vars)&&dump(p)==before,"exact rejection state");
}
/*!
  \brief Shared private-attempt checker compares the accepted projection with
    an independent exact projection baseline.
  \tparam P Concrete polyhedral/domain type used by the control.
  \param p Receiver whose representation is captured for comparison.
  \param vars Coordinates selected for exact projection.
  @verifies PPL-SPEC-001356
*/
template<class P>void accepted_exact(P p,const Variables_Set& vars) {
  P reference(p);(void)reference.minimized_generators();
  reference.remove_space_dimensions(vars);
  require(attempt(p,vars)&&p==reference&&p.OK(),"accepted exact projection");
}
/*!
  \brief Builds constraint sign/equality patterns that distinguish the
    documented one-sided projection acceptance and rejection cases.
  \return Independent literal constraint description for the selected case.
  @verifies PPL-SPEC-001679
*/
inline Constraint_System equality_rows() {
  Constraint_System cs;cs.set_space_dimension(5);
  cs.insert(2*Variable(0)-Variable(1)+1==0);
  cs.insert(3*Variable(0)+Variable(2)>0);
  return cs;
}
/*!
  \brief Builds constraint sign/equality patterns that distinguish the
    documented one-sided projection acceptance and rejection cases.
  \return Independent literal constraint description for the selected case.
  @verifies PPL-SPEC-001679
*/
inline Constraint_System pair_rows() {
  Constraint_System cs;cs.set_space_dimension(5);
  cs.insert(Variable(0)>=2*Variable(1));cs.insert(3*Variable(0)<Variable(2));
  return cs;
}
}
#endif
