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


#ifndef PPL_TEST_ADVANCED_PROJECTION_HH
#define PPL_TEST_ADVANCED_PROJECTION_HH
#include "projection_test.hh"
namespace advanced_test {
using namespace projection_test;
/*!
  \brief Typed access to the advanced private projection attempts.
  \tparam Tag Tag selecting the private member or temporary-storage strategy.
  \tparam Member Private member pointer exposed by this access-control
    fixture.
  @verifies PPL-SPEC-001685
  @verifies PPL-SPEC-001686
  @verifies PPL-SPEC-001687
*/
template<class Tag, typename Tag::type Member> struct Access {
  /*!
    \brief Typed access to the advanced private projection attempts.
    \return Reference value produced by this independent control.
    @verifies PPL-SPEC-001685
    @verifies PPL-SPEC-001686
    @verifies PPL-SPEC-001687
  */
  friend typename Tag::type advanced_member(Tag) { return Member; }
};
/*!
  \brief Return the coordinate pair selected by the advanced projection
    controls.
  \return Coordinates selected for this projection control.
  @verifies PPL-SPEC-001356
*/
inline Variables_Set selected() { return Variables_Set(Variable(0), Variable(1)); }
/*!
  \brief Builds full-rank and rank-deficient equality inputs used by the
    opportunistic two-coordinate rank-projection checks.
  \return Independent literal constraint description for the selected case.
  @verifies PPL-SPEC-001685
*/
inline Constraint_System rank_rows() {
  Constraint_System cs; cs.set_space_dimension(6);
  cs.insert(Variable(0)-Variable(1)==Variable(2));
  cs.insert(Variable(0)+Variable(1)==Variable(3));
  cs.insert(Variable(0)+Variable(1)>Variable(4));
  return cs;
}
/*!
  \brief Builds inequality-only sign/pair-count inputs used by the bounded
    two-coordinate pair-projection checks.
  \param strictness Relation/strictness variant selected for the literal
    constraint rows.
  \return Independent literal constraint description for the selected case.
  @verifies PPL-SPEC-001686
*/
inline Constraint_System pair_rows(unsigned strictness=0) {
  Constraint_System cs; cs.set_space_dimension(6);
  const Variable x(0),y(1);
  cs.insert(strictness&1 ? Constraint(x-y>Variable(2)) : Constraint(x-y>=Variable(2)));
  cs.insert(strictness&2 ? Constraint(-x+y>Variable(3)) : Constraint(-x+y>=Variable(3)));
  cs.insert(strictness&4 ? Constraint(x+y>Variable(4)) : Constraint(x+y>=Variable(4)));
  cs.insert(strictness&8 ? Constraint(-x-y>Variable(5)) : Constraint(-x-y>=Variable(5)));
  return cs;
}
/*!
  \brief Builds selected-coordinate sets and independently checks exact
    public projection of the same input constraints.
  \tparam P Concrete polyhedral/domain type used by the control.
  \param cs Constraint system describing the test input.
  \param vars Coordinates selected for exact projection.
  \param expected Independent expected value used for comparison.
  @verifies PPL-SPEC-001356
*/
template<class P>void public_case(const Constraint_System& cs,const Variables_Set& vars,
                                 const P* expected=nullptr) { check_rows<P>(cs,vars,expected); }
/*!
  \brief Builds full-rank and rank-deficient equality inputs used by the
    opportunistic two-coordinate rank-projection checks.
  \tparam P Concrete polyhedral/domain type used by the control.
  \param count Counter recording the observed action.
  \param equations Equality rows used by the projection reference input.
  @verifies PPL-SPEC-001685
*/
template<class P>void random_cases(unsigned count, bool equations) {
  std::mt19937 random(equations?425113:837124);
  for(unsigned trial=0;trial<count;++trial) {
    Constraint_System cs; cs.set_space_dimension(6);
    for(dimension_type j=2;j<6;++j) { cs.insert(Variable(j)>=-2); cs.insert(Variable(j)<=2); }
    for(unsigned row=0;row<4;++row) {
      Linear_Expression e(int(random()%5)-2);
      for(dimension_type j=0;j<6;++j) e+=(int(random()%5)-2)*Variable(j);
      cs.insert(equations&&row<2 ? Constraint(e==0)
                : trial%2 ? Constraint(e>0) : Constraint(e>=0));
    }
    public_case<P>(cs,selected());
  }
}
/*!
  \brief Builds admitted-dimensional weak-row inputs for the continuous-LP
    projection checks.
  \param n Literal value or size used to construct this test input.
  \param keep Optional independently prepared expected projected value.
  \return Independent literal constraint description for the selected case.
  @verifies PPL-SPEC-001687
*/
inline Constraint_System interval_rows(dimension_type n=10,dimension_type keep=9) {
  Constraint_System cs; cs.set_space_dimension(n); Linear_Expression sum;
  for(dimension_type j=0;j<n;++j) if(j!=keep) {
    cs.insert(Variable(j)>=0); cs.insert(Variable(j)<=1); sum+=Variable(j);
  }
  cs.insert(sum<=Variable(keep)); cs.insert(2*sum>=Variable(keep));
  return cs;
}
/*!
  \brief Test access to the full-rank equality projection attempt.
  @verifies PPL-SPEC-001685
*/
struct rank_attempt_Tag {
  using type=bool(Polyhedron::*)(const Variables_Set&);
  /* @verifies PPL-SPEC-001685 */
  friend type advanced_member(rank_attempt_Tag);
};
template struct Access<rank_attempt_Tag,&Polyhedron::try_binary_equality_projection>;
/*!
  \brief Test access to the full-rank equality projection attempt.
  \param p Receiver whose representation is captured for comparison.
  \param vars Coordinates selected for exact projection.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001685
*/
inline bool rank_attempt(Polyhedron& p,const Variables_Set& vars) {
  return (p.*advanced_member(rank_attempt_Tag{}))(vars);
}
/*!
  \brief Test access to the bounded pair projection attempt.
  @verifies PPL-SPEC-001686
*/
struct pair_attempt_Tag {
  using type=bool(Polyhedron::*)(const Variables_Set&);
  /* @verifies PPL-SPEC-001686 */
  friend type advanced_member(pair_attempt_Tag);
};
template struct Access<pair_attempt_Tag,&Polyhedron::try_binary_pair_projection>;
/*!
  \brief Test access to the bounded pair projection attempt.
  \param p Receiver whose representation is captured for comparison.
  \param vars Coordinates selected for exact projection.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001686
*/
inline bool pair_attempt(Polyhedron& p,const Variables_Set& vars) {
  return (p.*advanced_member(pair_attempt_Tag{}))(vars);
}
/*!
  \brief Test access to the one-dimensional LP projection attempt.
  @verifies PPL-SPEC-001687
*/
struct interval_attempt_Tag {
  using type=bool(Polyhedron::*)(const Variables_Set&);
  /* @verifies PPL-SPEC-001687 */
  friend type advanced_member(interval_attempt_Tag);
};
template struct Access<interval_attempt_Tag,&Polyhedron::try_interval_projection>;
/*!
  \brief Test access to the one-dimensional LP projection attempt.
  \param p Receiver whose representation is captured for comparison.
  \param vars Coordinates selected for exact projection.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001687
*/
inline bool interval_attempt(Polyhedron& p,const Variables_Set& vars) {
  return (p.*advanced_member(interval_attempt_Tag{}))(vars);
}

}
#endif
