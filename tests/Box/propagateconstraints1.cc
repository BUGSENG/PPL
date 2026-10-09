/* Test Box::propagate_constraints().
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

#include <array>

namespace {

bool
test01() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= A);
  cs.insert(11*A < 127);
  cs.insert(7*A - 15*B > 8);
  cs.insert(3*B > 2*A);
  cs.insert(A == B);

  print_constraints(cs, "*** cs ***");

  TBox box(2);
  box.propagate_constraints(cs);

  bool ok = box.is_empty();

  print_constraints(box, "*** box.propagate_constraints(cs) ***");

  return ok;
}

bool
test02() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);
  Variable H(7);
  Variable I(8);
  Variable J(9);
  Variable K(10);
  Variable L(11);
  Variable M(12);
  Variable N(13);
  Variable O(14);
  Variable P(15);
  Variable Q(16);
  Variable R(17);
  Variable S(18);
  Variable T(19);
  Variable U(20);
  Variable V(21);
  Variable W(22);
  Variable X(23);
  Variable Y(24);
  Variable Z(25);
  Variable A1(26);
  Variable B1(27);
  Variable C1(28);
  Variable D1(29);
  Variable E1(30);
  Variable F1(31);
  Variable G1(32);
  Variable H1(33);

  Constraint_System cs;
  cs.insert(A + C - Q == 130);
  cs.insert(B + D - R == 190);
  cs.insert(-450*A1 - 45*B1 >= -4);
  cs.insert(-90*C1 - 9*D1 >= -8000);
  cs.insert(-30*E1 - 3*F1 >= -3500);
  cs.insert(-30*G1 - 3*H1 >= -3500);
  cs.insert(-E - G >= -1000);
  cs.insert(-F - H >= -1000);
  cs.insert(E + I - 6*A1 == 0);
  cs.insert(G + K - 6*E1 == 0);
  cs.insert(F + J - 6*C1 == 0);
  cs.insert(H + L - 6*G1 == 0);
  cs.insert(A + W - A1 == 5);
  cs.insert(B - W + X - C1 == 0);
  cs.insert(C + Y - E1 == 2);
  cs.insert(D - Y + Z - G1 == 0);
  cs.insert(M + S + A1 - B1 == 6);
  cs.insert(N - O - S + T + C1 - D1 == 0);
  cs.insert(O + U + E1 - F1 == 4);
  cs.insert(M - P + U - V - G1 + H1 == 0);
  cs.insert(A >= 0);
  cs.insert(B >= 0);
  cs.insert(C >= 0);
  cs.insert(D >= 0);
  cs.insert(E >= 0);
  cs.insert(F >= 0);
  cs.insert(G >= 0);
  cs.insert(H >= 0);
  cs.insert(I >= 0);
  cs.insert(J >= 0);
  cs.insert(K >= 0);
  cs.insert(L >= 0);
  cs.insert(M >= 0);
  cs.insert(N >= 0);
  cs.insert(O >= 0);
  cs.insert(P >= 0);
  cs.insert(Q >= 0);
  cs.insert(R >= 0);
  cs.insert(S >= 0);
  cs.insert(T >= 0);
  cs.insert(U >= 0);
  cs.insert(V >= 0);
  cs.insert(W >= 0);
  cs.insert(X >= 0);
  cs.insert(Y >= 0);
  cs.insert(Z >= 0);
  cs.insert(A1 >= 0);
  cs.insert(B1 >= 0);
  cs.insert(C1 >= 0);
  cs.insert(D1 >= 0);
  cs.insert(E1 >= 0);
  cs.insert(F1 >= 0);
  cs.insert(G1 >= 0);
  cs.insert(H1 >= 0);
  print_constraints(cs, "*** cs ***");

  TBox box(cs.space_dimension());
  box.propagate_constraints(cs);

  bool ok = box.is_empty();

  print_constraints(box, "*** box.propagate_constraints(cs) ***");

  return ok;
}

bool
test03() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);
  Variable H(7);

  Constraint_System cs;
  cs.insert(-A >= -20);
  cs.insert(-B - C >= -20);
  cs.insert(-D >= -20);
  cs.insert(A + B - E - F == 0);
  cs.insert(C + D - G - H == 0);
  cs.insert(E >= 10);
  cs.insert(F + G >= 20);
  cs.insert(H >= 30);
  cs.insert(A >= 0);
  cs.insert(-A >= -30);
  cs.insert(B >= 0);
  cs.insert(-B >= -20);
  cs.insert(C >= 0);
  cs.insert(-C >= -10);
  cs.insert(D >= 0);
  cs.insert(-D >= -10);
  cs.insert(E >= 0);
  cs.insert(-E >= -10);
  cs.insert(F >= 0);
  cs.insert(-F >= -2);
  cs.insert(G >= 0);
  cs.insert(-G >= -20);
  cs.insert(H >= 0);
  cs.insert(-H >= -30);
  print_constraints(cs, "*** cs ***");

  TBox box(cs.space_dimension());
  box.propagate_constraints(cs);

  bool ok = box.is_empty();

  print_constraints(box, "*** box.propagate_constraints(cs) ***");

  return ok;
}

bool
constant_constraint_propagation() {
  const Variable A(0);
  TBox bounded(1);
  bounded.add_constraint(A >= 0);
  bounded.add_constraint(A <= 1);

  const std::array<TBox, 4> inputs = {{
    bounded, TBox(1, EMPTY), TBox(0, UNIVERSE), TBox(0, EMPTY)
  }};
  const std::array<Constraint, 9> constraints = {{
    Linear_Expression(0) == 0,
    Linear_Expression(0) == 1,
    Linear_Expression(1) == 0,
    Linear_Expression(0) >= 0,
    Linear_Expression(0) > 0,
    Linear_Expression(1) >= 0,
    Linear_Expression(-1) >= 0,
    Linear_Expression(1) > 0,
    Linear_Expression(-1) > 0
  }};
  // These truth values are independent of the constraint classifiers.
  const std::array<bool, 9> truths = {{
    true, false, false, true, false, true, false, true, false
  }};

  bool ok = true;
  for (std::size_t i = 0; i < inputs.size(); ++i) {
    const TBox& input = inputs[i];
    const TBox snapshot(input);
    const dimension_type dim = input.space_dimension();
    for (std::size_t j = 0; j < constraints.size(); ++j) {
      const Constraint& c = constraints[j];
      const Constraint saved_constraint(c);
      const TBox expected = truths[j] ? input : TBox(dim, EMPTY);

      TBox direct(input);
      direct.propagate_constraint(c);
      Constraint_System cs;
      cs.insert(c);
      const Constraint_System saved_system(cs);
      TBox system(input);
      system.propagate_constraints(cs, 1);
      TBox refined(input);
      refined.refine_with_constraint(c);

      const bool direct_ok = direct == expected;
      const bool system_ok = system == expected;
      const bool refine_ok = refined == expected;
      const bool invariants = direct.space_dimension() == dim
        && system.space_dimension() == dim
        && refined.space_dimension() == dim
        && direct.OK() && system.OK() && refined.OK()
        && input == snapshot && input.OK()
        && c == saved_constraint && cs == saved_system;
      nout << "constant box propagation: input=" << i << " case=" << j
           << " direct=" << direct_ok << " system=" << system_ok
           << " refine=" << refine_ok << " invariants=" << invariants
           << std::endl;
      ok = direct_ok && system_ok && refine_ok && invariants && ok;
    }
  }
  return ok;
}

template <typename Box_Type>
bool
bounded_propagation_history(const char* policy) {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);

  Box_Type chain(3);
  chain.add_constraint(C >= 0);
  chain.add_constraint(C <= 1);
  const Box_Type chain_input(chain);
  Constraint_System chain_constraints;
  chain_constraints.insert(A - B == 1);
  chain_constraints.insert(B - C == 1);
  const Constraint_System saved_chain_constraints(chain_constraints);

  // The relational intersection is the segment from (2,1,0) to (3,2,1).
  NNC_Polyhedron segment(3, EMPTY);
  segment.add_generator(point(2*A + B));
  segment.add_generator(point(3*A + 2*B + C));
  Rational_Box projection(3);
  projection.add_constraint(A >= 2);
  projection.add_constraint(A <= 3);
  projection.add_constraint(B >= 1);
  projection.add_constraint(B <= 2);
  projection.add_constraint(C >= 0);
  projection.add_constraint(C <= 1);
  Rational_Box first_envelope(3);
  first_envelope.add_constraint(B >= 1);
  first_envelope.add_constraint(B <= 2);
  first_envelope.add_constraint(C >= 0);
  first_envelope.add_constraint(C <= 1);

  bool ok = true;
  const std::array<dimension_type, 3> caps = {{ 1, 8, 8 }};
  for (std::size_t i = 0; i < caps.size(); ++i) {
    const Box_Type previous(chain);
    chain.propagate_constraints(chain_constraints, caps[i]);
    const Rational_Box actual(chain);
    // B is bounded after one pass regardless of row order; A may need two.
    const bool geometry = actual.contains(projection)
      && NNC_Polyhedron(actual).contains(segment)
      && previous.contains(chain)
      && (i == 0 ? first_envelope.contains(actual) : actual == projection);
    const bool invariants = chain.space_dimension() == 3 && chain.OK()
      && chain_input.space_dimension() == 3 && chain_input.OK()
      && chain_constraints == saved_chain_constraints;
    nout << "bounded box chain: policy=" << policy << " stage=" << i
         << " geometry=" << geometry << " invariants=" << invariants
         << std::endl;
    ok = geometry && invariants && ok;
  }

  Box_Type cycle(2);
  cycle.add_constraint(A >= 0);
  cycle.add_constraint(A <= 1);
  cycle.add_constraint(B >= 0);
  cycle.add_constraint(B <= 1);
  const Box_Type cycle_input(cycle);
  Constraint_System cycle_constraints;
  cycle_constraints.insert(2*A <= B);
  cycle_constraints.insert(2*B <= A);
  const Constraint_System saved_cycle_constraints(cycle_constraints);
  Rational_Box origin(2);
  origin.add_constraint(A == 0);
  origin.add_constraint(B == 0);

  Coefficient denominator = 1;
  // Each complete pass halves both upper bounds, independently of row order.
  // Limit every call: exact rational bounds need not reach zero in finite time.
  for (unsigned int i = 1; i <= 4; ++i) {
    const Box_Type previous(cycle);
    cycle.propagate_constraints(cycle_constraints, 1);
    denominator *= 2;
    Rational_Box envelope(2);
    envelope.add_constraint(A >= 0);
    envelope.add_constraint(denominator*A <= 1);
    envelope.add_constraint(B >= 0);
    envelope.add_constraint(denominator*B <= 1);
    const Rational_Box actual(cycle);
    const bool geometry = actual.contains(origin)
      && envelope.contains(actual) && previous.contains(cycle);
    const bool invariants = cycle.space_dimension() == 2 && cycle.OK()
      && cycle_input.space_dimension() == 2 && cycle_input.OK()
      && cycle_constraints == saved_cycle_constraints;
    nout << "bounded box cycle: policy=" << policy << " step=" << i
         << " geometry=" << geometry << " invariants=" << invariants
         << std::endl;
    ok = geometry && invariants && ok;
  }
  return ok;
}

bool
bounded_constraint_propagation() {
  const bool canonical = bounded_propagation_history<Rational_Box>("canonical");
  const bool configured = bounded_propagation_history<TBox>("configured");
  return canonical && configured;
}

template <typename Box_Type>
bool
mixed_contradiction_propagation(const char* policy) {
  const Variable A(0);
  const Constraint contradiction = Linear_Expression(0) > 0;
  const Constraint ordinary = A >= 0;
  Box_Type interval(1);
  interval.add_constraint(A >= 0);
  interval.add_constraint(A <= 1);
  const std::array<Box_Type, 2> inputs = {{ interval, Box_Type(1, EMPTY) }};
  const Box_Type empty(1, EMPTY);

  bool ok = true;
  for (unsigned int order = 0; order != 2; ++order) {
    Constraint_System cs;
    if (order == 0) {
      cs.insert(contradiction);
      cs.insert(ordinary);
    }
    else {
      cs.insert(ordinary);
      cs.insert(contradiction);
    }
    const Constraint_System saved_system(cs);
    unsigned int row = 0;
    for (Constraint_System::const_iterator i = cs.begin(); i != cs.end(); ++i) {
      // Record the actual public iteration order without requiring it as an
      // interface contract: either order denotes the empty intersection.
      nout << "mixed box row: policy=" << policy << " insertion=" << order
           << " row=" << row << " constant=" << (i->coefficient(A) == 0)
           << std::endl;
      ++row;
    }
    for (std::size_t input = 0; input < inputs.size(); ++input) {
      const Box_Type snapshot(inputs[input]);
      Box_Type actual(inputs[input]);
      actual.propagate_constraints(cs, 1);
      // 0 > 0 is false at every point, independently of the other row.
      const bool geometry = actual.is_empty() && actual == empty;
      const bool invariants = row == 2 && actual.space_dimension() == 1
        && actual.OK() && inputs[input] == snapshot && inputs[input].OK()
        && cs == saved_system;
      nout << "mixed box propagation: policy=" << policy
           << " insertion=" << order << " input=" << input
           << " geometry=" << geometry << " invariants=" << invariants
           << std::endl;
      ok = geometry && invariants && ok;
    }
  }

  Box_Type initial(1);
  initial.add_constraint(A >= -1);
  initial.add_constraint(A <= 1);
  const Box_Type snapshot(initial);
  Box_Type nonnegative(1);
  nonnegative.add_constraint(A >= 0);
  nonnegative.add_constraint(A <= 1);
  const std::array<Constraint, 2> controls = {{ ordinary, contradiction }};
  const std::array<Box_Type, 2> expected = {{ nonnegative, empty }};
  for (std::size_t control = 0; control < controls.size(); ++control) {
    Constraint_System cs;
    cs.insert(controls[control]);
    const Constraint_System saved_system(cs);
    Box_Type actual(initial);
    actual.propagate_constraints(cs, 1);
    const bool geometry = actual == expected[control];
    const bool invariants = actual.space_dimension() == 1 && actual.OK()
      && initial == snapshot && initial.OK() && cs == saved_system;
    nout << "mixed box control: policy=" << policy << " case=" << control
         << " geometry=" << geometry << " invariants=" << invariants
         << std::endl;
    ok = geometry && invariants && ok;
  }
  return ok;
}

bool
mixed_system_contradictions() {
  const bool canonical
    = mixed_contradiction_propagation<Rational_Box>("canonical");
  const bool configured
    = mixed_contradiction_propagation<TBox>("configured");
  return canonical && configured;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST_F8(test02);
  DO_TEST(test03);
  DO_TEST(constant_constraint_propagation);
  DO_TEST(bounded_constraint_propagation);
  DO_TEST(mixed_system_contradictions);
END_MAIN
