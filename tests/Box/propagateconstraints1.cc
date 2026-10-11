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

#include <initializer_list>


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

// The NNC intersection and its coordinate projections are independent of
// interval propagation.  Only the small dyadic controls require exact output;
// native arithmetic guard controls require soundness inside the original box.
template <typename Box_Type>
bool
check_projection_propagation(const Rational_Box& input,
                             const Constraint& literal_constraint,
                             const Rational_Box& projection,
                             bool exact_output, const char* label) {
  const Rational_Box saved_input(input);
  NNC_Polyhedron exact(input);
  exact.add_constraint(literal_constraint);
  const Rational_Box exact_hull(exact, ANY_COMPLEXITY);
  const bool oracle = exact_hull == projection && exact.OK();
  bool ok = oracle;
  const std::array<Representation, 2> representations = {{ DENSE, SPARSE }};
  for (Representation representation : representations) {
    Constraint c(literal_constraint);
    c.set_representation(representation);
    const Constraint saved_c(c);
    Constraint_System cs;
    cs.insert(c);
    const Constraint_System saved_cs(cs);
    const Box_Type initial(input);
    const Box_Type saved_initial(initial);
    Box_Type direct(initial);
    Box_Type system(initial);
    direct.propagate_constraint(c);
    system.propagate_constraints(cs, 1);
    const Rational_Box direct_bounds(direct);
    const Rational_Box system_bounds(system);
    const bool sound = direct_bounds.contains(projection)
      && system_bounds.contains(projection)
      && NNC_Polyhedron(direct_bounds).contains(exact)
      && NNC_Polyhedron(system_bounds).contains(exact);
    const bool frame = input.contains(direct_bounds)
      && input.contains(system_bounds);
    const bool precision = !exact_output
      || (direct_bounds == projection && system_bounds == projection);
    const bool invariants = direct.space_dimension() == input.space_dimension()
      && system.space_dimension() == input.space_dimension()
      && direct.OK() && system.OK() && initial == saved_initial
      && initial.OK() && input == saved_input && input.OK()
      && c == saved_c && cs == saved_cs;
    nout << label << ": representation=" << representation
         << " oracle=" << oracle << " sound=" << sound
         << " frame=" << frame << " precision=" << precision
         << " invariants=" << invariants << std::endl;
    ok = sound && frame && precision && invariants && ok;
  }
  return ok;
}

bool
check_exact_projection_propagation(const Rational_Box& input,
                                   const Constraint& c,
                                   const Rational_Box& projection,
                                   const char* label) {
  const bool rational
    = check_projection_propagation<Rational_Box>(input, c, projection, true,
                                                 label);
  const bool configured
    = check_projection_propagation<TBox>(input, c, projection, true, label);
  return rational && configured;
}

bool
check_guard_projection_propagation(const Rational_Box& input,
                                   const Constraint& c,
                                   const Rational_Box& projection,
                                   const char* label) {
  const bool rational
    = check_projection_propagation<Rational_Box>(input, c, projection, true,
                                                 label);
  const bool configured
    = check_projection_propagation<TBox>(input, c, projection, false, label);
  return rational && configured;
}

Coefficient
propagation_power_of_two(unsigned int exponent) {
  Coefficient result = 1;
  result <<= exponent;
  return result;
}

bool
sparse_signed_constraint_projection() {
  const Variable A(0);
  const Variable B(2);
  const Variable C(5);
  Rational_Box input(7);
  input.add_constraint(A >= -8);
  input.add_constraint(A <= 8);
  input.add_constraint(B == 2);
  input.add_constraint(C == -1);
  Rational_Box projection(input);
  // 2A - 4(2) + 2(-1) >= 0 is precisely A >= 5.
  projection.add_constraint(A >= 5);
  return check_exact_projection_propagation(input, 2*A - 4*B + 2*C >= 0,
                                             projection, "sparse signed cut");
}

bool
open_equality_endpoint_projection() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box input(3);
  input.add_constraint(B > 0);
  input.add_constraint(B < 2);
  input.add_constraint(C >= -1);
  input.add_constraint(C <= 1);
  Rational_Box projection(input);
  // Both B-C and B+C range over (-1,3), with neither endpoint attained.
  projection.add_constraint(A > -1);
  projection.add_constraint(A < 3);
  const bool positive = check_exact_projection_propagation(
    input, A - B + C == 0, projection, "positive open equality");
  const bool negative = check_exact_projection_propagation(
    input, -A + B + C == 0, projection, "negative open equality");
  return positive && negative;
}

bool
one_infinite_donor_equality() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box input(3);
  input.add_constraint(A >= 0);
  input.add_constraint(A <= 4);
  input.add_constraint(B <= 3);
  input.add_constraint(C >= 1);
  Rational_Box projection(input);
  // C=A+B: B>=1-4=-3 and C<=4+3=7; every endpoint is attained.
  projection.add_constraint(B >= -3);
  projection.add_constraint(C <= 7);
  return check_exact_projection_propagation(input, A + B - C == 0,
                                             projection,
                                             "opposite infinite donors");
}

bool
strict_tangent_inconsistency() {
  const Variable A(0);
  const Variable B(1);
  Rational_Box input(2);
  input.add_constraint(A >= 0);
  input.add_constraint(A <= 1);
  input.add_constraint(B >= 0);
  input.add_constraint(B <= 2);
  const Rational_Box projection(2, EMPTY);
  // The closed rectangle has max(A+B)=3, whereas the cut requires >3.
  return check_exact_projection_propagation(input, A + B > 3, projection,
                                             "strict tangent contradiction");
}

bool
oversized_constant_inequalities() {
  const Variable A(0);
  const Variable B(1);
  const Coefficient huge = propagation_power_of_two(20000);
  Rational_Box input(2);
  input.add_constraint(A >= -1);
  input.add_constraint(A <= 1);
  input.add_constraint(B >= -1);
  input.add_constraint(B <= 1);
  // All four vertices satisfy both rows since huge>2.  The exact
  // intersection is the original box, even when a temporary overflows.
  const bool positive = check_guard_projection_propagation(
    input, A + B + huge >= 0, input, "oversized positive constant");
  const bool negative = check_guard_projection_propagation(
    input, -A - B + huge >= 0, input, "oversized negative coefficient row");
  return positive && negative;
}

bool
oversized_constant_equality() {
  const Variable A(0);
  const Variable B(1);
  const Coefficient huge = propagation_power_of_two(20000);
  Rational_Box input(2);
  input.add_constraint(B >= -1);
  input.add_constraint(B <= 1);
  Rational_Box projection(input);
  // A=huge-B; (huge-1,1) and (huge+1,-1) attain the two extrema.
  projection.add_constraint(A >= huge - 1);
  projection.add_constraint(A <= huge + 1);
  return check_guard_projection_propagation(input, A + B == huge,
                                             projection,
                                             "oversized equality constant");
}

bool
oversized_signed_coefficient_equalities() {
  const Variable A(0);
  const Variable B(1);
  const Coefficient huge = propagation_power_of_two(20000);
  Rational_Box input(2);
  input.add_constraint(A >= -1);
  input.add_constraint(A <= 1);
  input.add_constraint(B >= 1);
  input.add_constraint(B <= 2);
  Rational_Box negative_projection(input);
  negative_projection.add_constraint(huge*A >= -2);
  negative_projection.add_constraint(huge*A <= -1);
  Rational_Box positive_projection(input);
  positive_projection.add_constraint(huge*A >= 1);
  positive_projection.add_constraint(huge*A <= 2);
  // The exact rational controls exercise the same rows without overflow;
  // native guards must keep every point of the narrow diagonal segments.
  const bool positive = check_guard_projection_propagation(
    input, huge*A + B == 0, negative_projection,
    "oversized positive target coefficient");
  const bool opposite_sign = check_guard_projection_propagation(
    input, -huge*A + B == 0, positive_projection,
    "oversized coefficient with opposite donor sign");
  Rational_Box swapped_input(2);
  swapped_input.add_constraint(A >= 1);
  swapped_input.add_constraint(A <= 2);
  swapped_input.add_constraint(B >= -1);
  swapped_input.add_constraint(B <= 1);
  Rational_Box swapped_projection(swapped_input);
  swapped_projection.add_constraint(huge*B >= 1);
  swapped_projection.add_constraint(huge*B <= 2);
  // The first coefficient stays positive under equality normalization;
  // the second, oversized target coefficient is therefore negative.
  const bool negative_target = check_guard_projection_propagation(
    swapped_input, A - huge*B == 0, swapped_projection,
    "oversized negative target coefficient");
  return positive && opposite_sign && negative_target;
}

bool
finite_coefficient_product_overflow() {
  const Variable A(0);
  const Variable B(1);
  // huge is finite in the supported binary80/binary128 formats, but
  // multiplication by the donor bound 4 exceeds their finite range.
  // For binary32/binary64 the coefficient conversion may overflow first.
  const Coefficient huge = propagation_power_of_two(16382);
  const Coefficient next = huge + 1;
  Rational_Box negative_input(2);
  negative_input.add_constraint(A >= -8);
  negative_input.add_constraint(A <= -4);
  negative_input.add_constraint(B >= 4);
  negative_input.add_constraint(B <= 8);
  Rational_Box negative_projection(negative_input);
  negative_projection.add_constraint(huge*A <= -4*next);
  negative_projection.add_constraint(next*B <= 8*huge);
  Rational_Box positive_input(2);
  positive_input.add_constraint(A >= 4);
  positive_input.add_constraint(A <= 8);
  positive_input.add_constraint(B >= 4);
  positive_input.add_constraint(B <= 8);
  Rational_Box positive_projection(positive_input);
  positive_projection.add_constraint(huge*A >= 4*next);
  positive_projection.add_constraint(next*B <= 8*huge);
  const bool positive = check_guard_projection_propagation(
    negative_input, huge*A + next*B == 0, negative_projection,
    "overflow after positive donor multiplication");
  const bool negative = check_guard_projection_propagation(
    positive_input, -huge*A + next*B == 0, positive_projection,
    "overflow after negative donor multiplication");
  return positive && negative;
}



// Small-exponent diagnostics isolate coefficient-conversion rounding from
// overflow. The exact rational projection is independent of propagation;
// configured floating bounds need only remain a sound enclosure.
template <typename Box_Type>
bool
check_finite_rounding_propagation(const Rational_Box& input,
                                  const Constraint& c,
                                  const Rational_Box& projection,
                                  bool exact_output, const char* label) {
  NNC_Polyhedron exact(input);
  exact.add_constraint(c);
  const Rational_Box exact_hull(exact, ANY_COMPLEXITY);
  const bool oracle = !exact.is_empty() && !projection.is_empty()
    && exact_hull == projection && exact.OK();
  bool ok = oracle;
  for (Representation representation : { DENSE, SPARSE }) {
    Constraint row(c);
    row.set_representation(representation);
    const Constraint saved_row(row);
    Constraint_System rows;
    rows.insert(row);
    const Constraint_System saved_rows(rows);
    const Box_Type initial(input);
    const Box_Type saved_initial(initial);
    Box_Type direct(initial), system(initial);
    direct.propagate_constraint(row);
    system.propagate_constraints(rows, 1);
    const Rational_Box direct_bounds(direct), system_bounds(system);
    const bool sound = direct_bounds.contains(projection)
      && system_bounds.contains(projection)
      && NNC_Polyhedron(direct_bounds).contains(exact)
      && NNC_Polyhedron(system_bounds).contains(exact);
    const bool frame = input.contains(direct_bounds)
      && input.contains(system_bounds);
    const bool precision = !exact_output
      || (direct_bounds == projection && system_bounds == projection);
    const bool invariants = direct.OK() && system.OK()
      && direct.space_dimension() == 2 && system.space_dimension() == 2
      && initial == saved_initial && initial.OK()
      && row == saved_row && rows == saved_rows;
    nout << label << ": representation=" << representation
         << " oracle=" << oracle << " sound=" << sound
         << " frame=" << frame << " precision=" << precision
         << " invariants=" << invariants << std::endl;
    if (!(oracle && sound && frame && precision && invariants)) {
      // These four cases use only a 54-bit coefficient: retain useful
      // first-call output without printing the huge guard-case projections.
      print_constraints(direct, "*** finite-rounding direct output ***");
      print_constraints(system, "*** finite-rounding system output ***");
      print_constraints(projection, "*** exact finite-rounding projection ***");
    }
    ok = sound && frame && precision && invariants && ok;
  }
  return ok;
}

bool
check_finite_rounding_pair(const Rational_Box& input, const Constraint& c,
                          const Rational_Box& projection, const char* label) {
  const bool rational = check_finite_rounding_propagation<Rational_Box>(
    input, c, projection, true, label);
  const bool configured = check_finite_rounding_propagation<TBox>(
    input, c, projection, false, label);
  return rational && configured;
}

bool
finite_rounded_negative_quotient() {
  const Variable A(0), B(1);
  const Coefficient a = propagation_power_of_two(53) + 1;
  Rational_Box input(2);
  input.add_constraint(A >= -1);
  input.add_constraint(A <= 1);
  input.add_constraint(B == 1);
  Rational_Box projection(input);
  projection.add_constraint(a*A == -1);
  // The exact intersection is the nonempty point (-1/a,1).
  return check_finite_rounding_pair(input, a*A + B == 0, projection,
                                    "finite negative quotient");
}

bool
finite_rounded_positive_quotient() {
  const Variable A(0), B(1);
  const Coefficient a = propagation_power_of_two(53) + 1;
  Rational_Box input(2);
  input.add_constraint(A >= -1);
  input.add_constraint(A <= 1);
  input.add_constraint(B == 1);
  Rational_Box projection(input);
  projection.add_constraint(a*A == 1);
  // The exact intersection is the nonempty point (1/a,1).
  return check_finite_rounding_pair(input, a*A - B == 0, projection,
                                    "finite positive quotient");
}

bool
finite_positive_coefficient_negative_donor() {
  const Variable A(0), B(1);
  const Coefficient a = propagation_power_of_two(53) + 1;
  Rational_Box input(2);
  input.add_constraint(A == -1);
  input.add_constraint(B >= -1);
  input.add_constraint(B <= 1);
  // Substituting A=-1 gives B+1>=0, already true on the entire frame.
  return check_finite_rounding_pair(input, a*A + B + (a+1) >= 0, input,
                                    "positive coefficient, negative donor");
}

bool
finite_negative_coefficient_positive_donor() {
  const Variable A(0), B(1);
  const Coefficient a = propagation_power_of_two(53) + 1;
  Rational_Box input(2);
  input.add_constraint(A == 1);
  input.add_constraint(B >= -1);
  input.add_constraint(B <= 1);
  // Substituting A=1 gives the same inclusive cutoff B>=-1.
  return check_finite_rounding_pair(input, -a*A + B + (a+1) >= 0, input,
                                    "negative coefficient, positive donor");
}

// These finite sign controls require soundness, not an optimal propagated
// box. The literal coordinate hull and NNC intersection are independent
// oracles; the donor and unused-coordinate frame must remain unchanged.
template <typename Box_Type>
bool
check_finite_sign_zero_propagation(const Rational_Box& input,
                                   const Constraint& c,
                                   const Rational_Box& projection,
                                   const char* label) {
  const Variable target(1);
  const Rational_Box saved_input(input);
  const Rational_Box saved_projection(projection);
  NNC_Polyhedron exact(input);
  exact.add_constraint(c);
  const Rational_Box exact_hull(exact, ANY_COMPLEXITY);
  const bool oracle = !exact.is_empty() && !projection.is_empty()
    && exact_hull == projection && exact.OK();
  Rational_Box donor_frame(input);
  donor_frame.remove_space_dimensions(Variables_Set(target));
  bool ok = oracle;
  const std::array<Representation, 2> representations = {{ DENSE, SPARSE }};
  for (Representation representation : representations) {
    Constraint row(c);
    row.set_representation(representation);
    const Constraint saved_row(row);
    Constraint_System rows;
    rows.insert(row);
    const Constraint_System saved_rows(rows);
    const Box_Type initial(input);
    const Box_Type saved_initial(initial);
    const Rational_Box initial_bounds(initial);
    Box_Type direct(initial), system(initial);
    direct.propagate_constraint(row);
    system.propagate_constraints(rows, 1);
    const Rational_Box direct_bounds(direct), system_bounds(system);
    const bool sound = direct_bounds.contains(projection)
      && system_bounds.contains(projection)
      && NNC_Polyhedron(direct_bounds).contains(exact)
      && NNC_Polyhedron(system_bounds).contains(exact);
    Rational_Box direct_frame(direct_bounds), system_frame(system_bounds);
    direct_frame.remove_space_dimensions(Variables_Set(target));
    system_frame.remove_space_dimensions(Variables_Set(target));
    const bool frame = input.contains(direct_bounds)
      && input.contains(system_bounds)
      && direct_frame == donor_frame && system_frame == donor_frame;
    const bool invariants = direct.OK() && system.OK()
      && direct.space_dimension() == 3 && system.space_dimension() == 3
      && initial_bounds == input && initial == saved_initial && initial.OK()
      && input == saved_input && projection == saved_projection
      && row == saved_row && rows == saved_rows;
    nout << label << ": representation=" << representation
         << " oracle=" << oracle << " sound=" << sound
         << " frame=" << frame << " invariants=" << invariants
         << std::endl;
    if (!(oracle && sound && frame && invariants)) {
      print_constraints(direct, "*** finite sign/zero direct output ***");
      print_constraints(system, "*** finite sign/zero system output ***");
      print_constraints(projection, "*** literal sign/zero projection ***");
    }
    ok = sound && frame && invariants && ok;
  }
  return ok;
}

bool
check_finite_sign_zero_pair(const Rational_Box& input, const Constraint& c,
                            const Rational_Box& projection,
                            const char* label) {
  const bool rational = check_finite_sign_zero_propagation<Rational_Box>(
    input, c, projection, label);
  const bool configured = check_finite_sign_zero_propagation<TBox>(
    input, c, projection, label);
  return rational && configured;
}

bool
check_finite_signed_numerator(int target_sign, int numerator_sign,
                              const char* label) {
  const Variable donor(0), target(1), unused(2);
  const Coefficient a = propagation_power_of_two(53) + 1;
  const Coefficient coefficient = target_sign*a;
  const Coefficient numerator = numerator_sign;
  Rational_Box input(3);
  input.add_constraint(donor == -numerator);
  input.add_constraint(target >= -1);
  input.add_constraint(target <= 1);
  input.add_constraint(unused >= -3);
  input.add_constraint(unused <= 2);
  const Linear_Expression expression = donor + coefficient*target;
  bool ok = true;
  for (bool greater : { false, true }) {
    // With donor=-numerator, the exact cut is coefficient*target
    // <= numerator or >= numerator. Its quotient has the indicated
    // numerator sign before division, independently of native rounding.
    const Constraint row = greater ? expression >= 0 : expression <= 0;
    Rational_Box projection(input);
    if (greater) {
      projection.add_constraint(coefficient*target >= numerator);
    }
    else {
      projection.add_constraint(coefficient*target <= numerator);
    }
    nout << "finite quotient: target_sign=" << target_sign
         << " numerator_sign=" << numerator_sign
         << " greater=" << greater << std::endl;
    const bool case_ok = check_finite_sign_zero_pair(
      input, row, projection, label);
    ok = case_ok && ok;
  }
  return ok;
}

bool
finite_positive_target_positive_numerator() {
  return check_finite_signed_numerator(1, 1,
                                       "positive target/positive numerator");
}

bool
finite_positive_target_negative_numerator() {
  return check_finite_signed_numerator(1, -1,
                                       "positive target/negative numerator");
}

bool
finite_negative_target_positive_numerator() {
  return check_finite_signed_numerator(-1, 1,
                                       "negative target/positive numerator");
}

bool
finite_negative_target_negative_numerator() {
  return check_finite_signed_numerator(-1, -1,
                                       "negative target/negative numerator");
}

bool
finite_zero_numerator_target_signs() {
  const Variable donor(0), target(1), unused(2);
  const Coefficient a = propagation_power_of_two(53) + 1;
  Rational_Box input(3);
  input.add_constraint(donor == 0);
  input.add_constraint(target >= -1);
  input.add_constraint(target <= 1);
  input.add_constraint(unused >= -3);
  input.add_constraint(unused <= 2);
  Rational_Box projection(input);
  projection.add_constraint(target == 0);
  bool ok = true;
  for (int sign : { -1, 1 }) {
    // The positive first coefficient keeps the negative target sign
    // visible under equality normalization. Both quotients are exactly 0.
    const Constraint row = donor + sign*a*target == 0;
    const bool case_ok = check_finite_sign_zero_pair(
      input, row, projection, "zero numerator with finite target coefficient");
    ok = case_ok && ok;
  }
  return ok;
}

bool
finite_open_zero_donor_endpoint_limits() {
  const Variable donor(0), target(1), unused(2);
  const Coefficient a = propagation_power_of_two(53) + 1;
  bool ok = true;
  for (int donor_side : { -1, 1 }) {
    Rational_Box input(3);
    if (donor_side < 0) {
      input.add_constraint(donor >= -1);
      input.add_constraint(donor < 0);
    }
    else {
      input.add_constraint(donor > 0);
      input.add_constraint(donor <= 1);
    }
    input.add_constraint(unused >= -3);
    input.add_constraint(unused <= 2);
    for (int donor_sign : { -1, 1 }) {
      for (int target_sign : { -1, 1 }) {
        const Linear_Expression expression
          = donor_sign*a*donor + target_sign*target;
        // The donor term tends to 0 without attaining it. If negative,
        // the >= cut projects to target_sign*target>0; if positive,
        // the <= cut projects to target_sign*target<0. Every donor
        // and unused-coordinate value still has a feasible target.
        const bool negative_donor_term = donor_sign*donor_side < 0;
        const Constraint row = negative_donor_term
          ? expression >= 0 : expression <= 0;
        Rational_Box projection(input);
        if (negative_donor_term) {
          projection.add_constraint(target_sign*target > 0);
        }
        else {
          projection.add_constraint(target_sign*target < 0);
        }
        nout << "finite open zero donor: side=" << donor_side
             << " donor_sign=" << donor_sign
             << " target_sign=" << target_sign << std::endl;
        const bool case_ok = check_finite_sign_zero_pair(
          input, row, projection, "unattained zero donor endpoint");
        ok = case_ok && ok;
      }
    }
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST_F8(test02);
  DO_TEST(test03);
  DO_TEST(constant_constraint_propagation);
  DO_TEST(bounded_constraint_propagation);
  DO_TEST(mixed_system_contradictions);
  DO_TEST(sparse_signed_constraint_projection);
  DO_TEST(open_equality_endpoint_projection);
  DO_TEST(one_infinite_donor_equality);
  DO_TEST(strict_tangent_inconsistency);
  DO_TEST(oversized_constant_inequalities);
  DO_TEST(oversized_constant_equality);
  DO_TEST(oversized_signed_coefficient_equalities);
  DO_TEST(finite_coefficient_product_overflow);
  DO_TEST(finite_rounded_negative_quotient);
  DO_TEST(finite_rounded_positive_quotient);
  DO_TEST(finite_positive_coefficient_negative_donor);
  DO_TEST(finite_negative_coefficient_positive_donor);
  DO_TEST(finite_positive_target_positive_numerator);
  DO_TEST(finite_positive_target_negative_numerator);
  DO_TEST(finite_negative_target_positive_numerator);
  DO_TEST(finite_negative_target_negative_numerator);
  DO_TEST(finite_zero_numerator_target_signs);
  DO_TEST(finite_open_zero_donor_endpoint_limits);
END_MAIN
