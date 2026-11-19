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


#ifndef PPL_TEST_COUPLED_PROJECTION_HH
#define PPL_TEST_COUPLED_PROJECTION_HH
#include "projection_test.hh"
namespace coupled_test {
using namespace projection_test;
/*!
  \brief Test access to the coupled equality-projection attempt.
  @verifies PPL-SPEC-001684
*/
struct Coupled_Access_Tag {
  using type = bool (Polyhedron::*)(const Variables_Set&);
  /* @verifies PPL-SPEC-001684 */
  friend type projection_member(Coupled_Access_Tag);
};
/*!
  \brief Test access to the coupled equality-projection attempt.
  \tparam Tag Tag selecting the private member or temporary-storage strategy.
  \tparam Member Private member pointer exposed by this access-control
    fixture.
  @verifies PPL-SPEC-001684
*/
template<class Tag, typename Tag::type Member>
struct Coupled_Access {
  /*!
    \brief Test access to the coupled equality-projection attempt.
    \return Reference value produced by this independent control.
    @verifies PPL-SPEC-001684
  */
  friend typename Tag::type projection_member(Tag) { return Member; }
};
template struct Coupled_Access<Coupled_Access_Tag,
                                 &Polyhedron::try_coupled_equality_projection>;
/*!
  \brief Test access to the coupled equality-projection attempt.
  \param p Receiver whose representation is captured for comparison.
  \param vars Coordinates selected for exact projection.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001684
*/
inline bool coupled_attempt(Polyhedron& p, const Variables_Set& vars) {
  return (p.*projection_member(Coupled_Access_Tag{}))(vars);
}
/*!
  \brief Builds triangular or residual equality systems and independently
    predicts the coupled projection preflight/selection policy.
  \param count Counter recording the observed action.
  \return Coordinates selected for this projection control.
  @verifies PPL-SPEC-001684
*/
inline Variables_Set first_coordinates(dimension_type count) {
  return Variables_Set(Variable(0), Variable(count - 1));
}
/*!
  \brief Builds triangular or residual equality systems and independently
    predicts the coupled projection preflight/selection policy.
  \param count Counter recording the observed action.
  \param coefficient Exact coefficient supplied to the independent model.
  \return Independent literal constraint description for the selected case.
  @verifies PPL-SPEC-001684
*/
inline Constraint_System triangular_rows(dimension_type count = 2,
                                        int coefficient = 1) {
  Constraint_System cs;
  cs.set_space_dimension(6);
  for (dimension_type j = 0; j != count; ++j) {
    Linear_Expression e = Variable(4);
    if (j + 1 != count) { e += Variable(j + 1); }
    cs.insert(coefficient*Variable(j) == e);
  }
  cs.insert(Variable(0) + Variable(1) < Variable(5) + 2);
  cs.insert(Variable(4) >= 0);
  cs.insert(Variable(4) <= 2);
  return cs;
}
/*!
  \brief Builds triangular or residual equality systems and independently
    predicts the coupled projection preflight/selection policy.
  \tparam P Concrete polyhedral/domain type used by the control.
  \param cs Constraint system describing the test input.
  \param vars Coordinates selected for exact projection.
  @verifies PPL-SPEC-001684
*/
template<class P>void expected_policy(const Constraint_System& cs,
                                     const Variables_Set& vars) {
#if PPL_COEFFICIENT_BITS == 0
  accepted_exact(P(cs), vars);
#else
  rejected_unchanged(P(cs), vars);
#endif
}
/*!
  \brief Builds triangular or residual equality systems and independently
    predicts the coupled projection preflight/selection policy.
  \param trials Number of independently generated cases to compare.
  @verifies PPL-SPEC-001684
*/
inline void random_complete(unsigned trials) {
  std::mt19937 random(831546);
  const Variable x(0), y(1);
  for (unsigned trial = 0; trial != trials; ++trial) {
    Constraint_System cs;
    cs.set_space_dimension(6);
    for (dimension_type j = 2; j != 6; ++j) {
      cs.insert(Variable(j) >= -2); cs.insert(Variable(j) <= 2);
    }
    int a = int(random()%5) - 2;
    if (!a) { a = 1; }
    int b = int(random()%5) - 2;
    if (!b) { b = 1; }
    cs.insert(a*x + b*y == int(random()%3) - 1);
    if (trial%3 != 0) {
      cs.insert((trial%2 ? 2 : 1)*y == Variable(2) + int(random()%3) - 1);
    }
    for (unsigned row = 0; row != 3; ++row) {
      Linear_Expression e(int(random()%5) - 2);
      for (unsigned j = 0; j != 6; ++j) { e += (int(random()%5) - 2)*Variable(j); }
      cs.insert(trial%2 ? Constraint(e > 0) : Constraint(e >= 0));
    }
    check_rows<NNC_Polyhedron>(cs, Variables_Set(x, y));
  }
}
/*!
  \brief Builds triangular or residual equality systems and independently
    predicts the coupled projection preflight/selection policy.
  \param negative Select the negative range/overflow case.
  \return Independent literal constraint description for the selected case.
  @verifies PPL-SPEC-001684
*/
inline Constraint_System residual_rows(bool negative = false) {
  Constraint_System cs;
  cs.set_space_dimension(6);
  const Variable x(0), y(1), z(2);
  cs.insert(2*x == Variable(4));
  cs.insert((negative ? -y : y) + x > Variable(5));
  cs.insert((negative ? y : -y) - z < x);
  return cs;
}
/*!
  \brief Builds triangular or residual equality systems and independently
    predicts the coupled projection preflight/selection policy.
  \param trials Number of independently generated cases to compare.
  @verifies PPL-SPEC-001684
*/
inline void random_residual(unsigned trials) {
  std::mt19937 random(612975);
  const Variable x(0), y(1);
  for (unsigned trial = 0; trial != trials; ++trial) {
    Constraint_System cs;
    cs.set_space_dimension(6);
    for (dimension_type j = 2; j != 6; ++j) {
      cs.insert(Variable(j) >= -2); cs.insert(Variable(j) <= 2);
    }
    int a = int(random()%5) - 2;
    if (!a) { a = 1; }
    cs.insert(a*x == Variable(2) + int(random()%3) - 1);
    const int side = trial%2 ? 1 : -1;
    for (unsigned row = 0; row != 3; ++row) {
      Linear_Expression e(int(random()%5) - 2);
      e += side*(1 + int(random()%2))*y;
      e += (1 + int(random()%2))*x;
      for (unsigned j = 2; j != 6; ++j) { e += (int(random()%5) - 2)*Variable(j); }
      cs.insert(trial%2 ? Constraint(e > 0) : Constraint(e >= 0));
    }
    check_rows<NNC_Polyhedron>(cs, Variables_Set(x, y));
  }
}
}
#endif
