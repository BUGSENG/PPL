/* Test Box::propagate_constraints().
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
#include <utility>
#include "boxrefinementoracle.hh"

#include <array>
#include <cmath>

#include <initializer_list>
#include <limits>


namespace {

/*! @verifies PPL-SPEC-001020 */
bool
propagation_detects_inconsistent_strict_relational_system() {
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

/*! @verifies PPL-SPEC-001020 */
bool
nonnegative_flow_network_detects_capacity_contradiction() {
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
#if PPL_COEFFICIENT_BITS == 8
  // Keep the network and its infeasible demand in the coefficient range.
  // A <= 5 + 4/10 and C <= 2 + 35/10 imply A + C < 13.
  cs.insert(A + C - Q == 13);
  cs.insert(B + D - R == 19);
  cs.insert(-10*A1 - B1 >= -4);
  cs.insert(-10*C1 - D1 >= -80);
  cs.insert(-10*E1 - F1 >= -35);
  cs.insert(-10*G1 - H1 >= -35);
  cs.insert(-E - G >= -100);
  cs.insert(-F - H >= -100);
#else
  cs.insert(A + C - Q == 130);
  cs.insert(B + D - R == 190);
  cs.insert(-450*A1 - 45*B1 >= -4);
  cs.insert(-90*C1 - 9*D1 >= -8000);
  cs.insert(-30*E1 - 3*F1 >= -3500);
  cs.insert(-30*G1 - 3*H1 >= -3500);
  cs.insert(-E - G >= -1000);
  cs.insert(-F - H >= -1000);
#endif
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

/*! @verifies PPL-SPEC-001020 */
bool
bounded_flow_network_detects_inconsistent_demand() {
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

/*! @verifies PPL-SPEC-001020 */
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

/*!
  @verifies PPL-SPEC-001020
*/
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

/*! @verifies PPL-SPEC-001020 */
bool
bounded_constraint_propagation() {
  const bool canonical = bounded_propagation_history<Rational_Box>("canonical");
  const bool configured = bounded_propagation_history<TBox>("configured");
  return canonical && configured;
}

/*!
  @verifies PPL-SPEC-001020
*/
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
    for (const auto& constraint : std::as_const(cs)) {
      // Record the actual public iteration order without requiring it as an
      // interface contract: either order denotes the empty intersection.
      nout << "mixed box row: policy=" << policy << " insertion=" << order
           << " row=" << row << " constant=" << (constraint.coefficient(A) == 0)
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

/*! @verifies PPL-SPEC-001020 */
bool
mixed_system_contradictions() {
  const bool canonical
    = mixed_contradiction_propagation<Rational_Box>("canonical");
  const bool configured
    = mixed_contradiction_propagation<TBox>("configured");
  return canonical && configured;
}

// Eliminate the literal halfspace with GMP rationals, independently of PPL
// propagation and polyhedral generators. Narrow Coefficients must not limit
// the arithmetic of this oracle.
/*!
  @verifies PPL-SPEC-001020
*/
Box_Refinement_Oracle::Product
literal_projection(const Rational_Box& input, const Constraint_System& cs) {
  using namespace Box_Refinement_Oracle;
  std::vector<Halfspace> rows;
  for (const Constraint& c : cs) {
    Halfspace row{std::vector<mpq_class>(input.space_dimension()), 0,
                  c.is_strict_inequality()};
    assign_r(row.b, c.inhomogeneous_term(), ROUND_NOT_NEEDED);
    for (dimension_type i = 0; i < c.space_dimension(); ++i) {
      assign_r(row.a[i], c.coefficient(Variable(i)), ROUND_NOT_NEEDED);
      row.a[i] = -row.a[i];
    }
    rows.push_back(row);
    if (c.is_equality()) {
      for (mpq_class& a : row.a) {
        a = -a;
      }
      row.b = -row.b;
      rows.push_back(row);
    }
  }
  return halfspace_hull(observe(input), rows);
}

/*!
  @verifies PPL-SPEC-001020
*/
Box_Refinement_Oracle::Product
literal_projection(const Rational_Box& input, const Constraint& c) {
  return literal_projection(input, Constraint_System(c));
}

// The literal intersection and its coordinate projections are independent of
// interval propagation. Only the small dyadic controls require exact output;
// native arithmetic guard controls require soundness inside the original box.
/*!
  @verifies PPL-SPEC-001020
*/
template <typename Box_Type>
bool
check_projection_propagation(const Rational_Box& input,
                             const Constraint& literal_constraint,
                             const Rational_Box& projection,
                             bool exact_output, const char* label) {
  const Rational_Box saved_input(input);
  const auto exact_hull = literal_projection(input, literal_constraint);
  const bool oracle = Box_Refinement_Oracle::same(
    exact_hull, Box_Refinement_Oracle::observe(projection));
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
      && Box_Refinement_Oracle::subset(
           exact_hull, Box_Refinement_Oracle::observe(direct))
      && Box_Refinement_Oracle::subset(
           exact_hull, Box_Refinement_Oracle::observe(system));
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

/*!
  @verifies PPL-SPEC-001020
*/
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

/*!
  @verifies PPL-SPEC-001020
*/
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

// Exercise the oversized guards when coefficients can encode them; bounded
// profiles run the same geometric controls with smaller coefficients. Leave
// room for the fixture's products by eight and neighboring constants.
/*!
  @verifies PPL-SPEC-001020
*/
Coefficient
propagation_fixture_power_of_two(unsigned int exponent) {
#if PPL_COEFFICIENT_BITS != 0
  exponent = std::min(exponent, unsigned(PPL_COEFFICIENT_BITS - 5));
#endif
  Coefficient result = 1;
  mul_2exp_assign(result, result, exponent);
  return result;
}

/*! @verifies PPL-SPEC-001020 */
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

/*! @verifies PPL-SPEC-001020 */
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

/*! @verifies PPL-SPEC-001020 */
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

/*! @verifies PPL-SPEC-001020 */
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

/*! @verifies PPL-SPEC-001020 */
bool
oversized_constant_inequalities() {
  const Variable A(0);
  const Variable B(1);
  const Coefficient huge = propagation_fixture_power_of_two(20000);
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

/*! @verifies PPL-SPEC-001020 */
bool
oversized_constant_equality() {
  const Variable A(0);
  const Variable B(1);
  const Coefficient huge = propagation_fixture_power_of_two(20000);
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

/*! @verifies PPL-SPEC-001020 */
bool
oversized_signed_coefficient_equalities() {
  const Variable A(0);
  const Variable B(1);
  const Coefficient huge = propagation_fixture_power_of_two(20000);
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

/*! @verifies PPL-SPEC-001020 */
bool
finite_coefficient_product_overflow() {
  const Variable A(0);
  const Variable B(1);
  // huge is finite in the supported binary80/binary128 formats, but
  // multiplication by the donor bound 4 exceeds their finite range.
  // For binary32/binary64 the coefficient conversion may overflow first.
  const Coefficient huge = propagation_fixture_power_of_two(16382);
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

/*!
  \brief Finite integer policy for exact constraint-propagation range
    controls.
  @verifies PPL-SPEC-001020
*/
struct Finite_Integer_Propagation_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_open = false;
  static constexpr bool store_special = false;
};
/*!
  @verifies PPL-SPEC-001020
*/
using Finite_Integer_Propagation_Interval = Interval<int,
  Interval_Info_Bitset<unsigned, Finite_Integer_Propagation_Policy>>;

/*!
  @verifies PPL-SPEC-001020
*/
template <typename ITV>
bool
native_finite_product_overflow(unsigned model) {
  typedef typename Select_Temp_Boundary_Type
    <typename ITV::boundary_type>::type Temporary;
  if constexpr (std::numeric_limits<Temporary>::radix != 2
                || (!std::numeric_limits<Temporary>::is_integer
                    && std::numeric_limits<Temporary>::max_exponent < 4)) {
    return true;
  }
  else {
    // H and H+1 convert to finite temporary values, whereas 4H and 8H
    // exceed their range. For integer temporaries the range comes from
    // digits; for floating temporaries it comes from the maximum exponent.
    // Coefficient conversion is finite even when long double is double.
    const int range = std::numeric_limits<Temporary>::is_integer
      ? std::numeric_limits<Temporary>::digits
      : std::numeric_limits<Temporary>::max_exponent;
    const Coefficient h = propagation_fixture_power_of_two(range - 2);
    const Coefficient next = h + 1;
    Temporary converted_h, converted_next;
    const Result h_result = assign_r(converted_h, h, ROUND_UP);
    const Result next_result = assign_r(converted_next, next, ROUND_UP);
    if (!result_representable(h_result) || !result_representable(next_result)
        || !std::isfinite(converted_h) || !std::isfinite(converted_next)) {
      return false;
    }

    const bool negative_pivots = model == 3;
    const Variable anchor(0), X(negative_pivots ? 1 : 0);
    const Variable Y(negative_pivots ? 2 : 1);
    const int x_sign = model == 1 ? 1 : -1;
    const int y_sign = model == 2 ? -1 : 1;
    Rational_Box input(negative_pivots ? 3 : 2);
    input.add_constraint(X >= (x_sign > 0 ? 4 : -8));
    input.add_constraint(X <= (x_sign > 0 ? 8 : -4));
    input.add_constraint(Y >= (y_sign > 0 ? 4 : -8));
    input.add_constraint(Y <= (y_sign > 0 ? 8 : -4));
    if (negative_pivots) {
      input.add_constraint(anchor == 0);
    }
    const Constraint row = negative_pivots
      ? anchor - h*X - next*Y == 0
      : h*X + (model == 0 ? 1 : -1)*next*Y == 0;

    // These are the two endpoints of the exact line/box intersection.
    // The first has |Y|=4; the second has |X|=8. The unused anchor in
    // the fourth model is zero at both points.
    Generator_System endpoints;
    endpoints.insert(point(x_sign*4*next*X + y_sign*4*h*Y, h));
    endpoints.insert(point(x_sign*8*next*X + y_sign*8*h*Y, next));
    const C_Polyhedron segment(endpoints);
    C_Polyhedron exact(input);
    exact.add_constraint(row);
    if (exact != segment || exact.is_empty()) {
      return false;
    }
    const Rational_Box projection(segment, ANY_COMPLEXITY);
    const char* const labels[] = {
      "finite products on an opposite-sign segment",
      "finite products on a positive diagonal segment",
      "finite products on a negative diagonal segment",
      "finite products with two negative pivots"
    };
    nout << labels[model] << ": temporary range=" << range << std::endl;
    return check_projection_propagation<Box<ITV>>(
      input, row, projection, false, labels[model]);
  }
}

/*!
  @verifies PPL-SPEC-001020
*/
bool
all_native_finite_product_overflow(unsigned model) {
  bool ok = true;
  PPL_USED(model);
#if PPL_COEFFICIENT_BITS == 0
#if PPL_SUPPORTED_FLOAT
  ok = native_finite_product_overflow<fl_r_oc>(model) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_finite_product_overflow<db_r_oc>(model) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = native_finite_product_overflow<ld_r_oc>(model) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
#endif // PPL_COEFFICIENT_BITS == 0
  return ok;
}

/*! @verifies PPL-SPEC-001020 */
bool
native_opposite_sign_segment_product_overflow() {
  return all_native_finite_product_overflow(0);
}

/*! @verifies PPL-SPEC-001020 */
bool
native_positive_diagonal_product_overflow() {
  return all_native_finite_product_overflow(1);
}

/*! @verifies PPL-SPEC-001020 */
bool
native_negative_diagonal_product_overflow() {
  return all_native_finite_product_overflow(2);
}

/*! @verifies PPL-SPEC-001020 */
bool
native_negative_pivots_product_overflow() {
  return all_native_finite_product_overflow(3);
}

/*!
  @verifies PPL-SPEC-001020
*/
bool
integer_finite_product_overflow(unsigned model) {
#if PPL_COEFFICIENT_BITS == 0
  return native_finite_product_overflow<Finite_Integer_Propagation_Interval>
    (model);
#else
  PPL_USED(model);
  return true;
#endif // PPL_COEFFICIENT_BITS == 0
}

/*! @verifies PPL-SPEC-001020 */
bool
integer_opposite_sign_segment_product_overflow() {
  return integer_finite_product_overflow(0);
}

/*! @verifies PPL-SPEC-001020 */
bool
integer_positive_diagonal_product_overflow() {
  return integer_finite_product_overflow(1);
}

/*! @verifies PPL-SPEC-001020 */
bool
integer_negative_diagonal_product_overflow() {
  return integer_finite_product_overflow(2);
}

/*!
  @verifies PPL-SPEC-001020
*/
bool
integer_unknown_product_overflow(bool positive) {
#if PPL_COEFFICIENT_BITS == 0
  const unsigned exponent = std::numeric_limits<long long>::digits - 2;
  const Coefficient h = propagation_fixture_power_of_two(exponent) + 1;
  const Coefficient next = h + 1;
  const Variable Z(0), X(1), Y(2);
  typedef Box<Finite_Integer_Propagation_Interval> Integer_Box;
  Integer_Box expected(3);
  expected.add_constraint(Z == 0);
  expected.add_constraint(X >= (positive ? 4 : -8));
  expected.add_constraint(X <= (positive ? 8 : -4));
  expected.add_constraint(Y >= (positive ? -8 : 4));
  expected.add_constraint(Y <= (positive ? -4 : 8));
  const Integer_Box input(expected);
  const Integer_Box saved_input(input);
  const Rational_Box literal(input);
  const Constraint equality = Z - h*X - next*Y == 0;

  // Write |Y|=t. The equality gives |X|=next*t/h, hence the
  // intersection is exactly 4<=t<=8*h/next. These two endpoints
  // independently describe that nonempty segment. Since h>8, its
  // smallest closed integer-endpoint box is the literal box above.
  const int x_sign = positive ? 1 : -1;
  const int y_sign = -x_sign;
  Generator_System endpoints;
  endpoints.insert(point(x_sign*4*next*X + y_sign*4*h*Y, h));
  endpoints.insert(point(x_sign*8*next*X + y_sign*8*h*Y, next));
  const C_Polyhedron segment(endpoints);
  C_Polyhedron exact(literal);
  exact.add_constraint(equality);
  const Rational_Box projection(segment, ANY_COMPLEXITY);
  const bool oracle = exact == segment && !segment.is_empty()
    && exact.OK() && segment.OK();
  bool ok = oracle;
  const std::array<Representation, 2> representations = {{ DENSE, SPARSE }};
  for (Representation representation : representations) {
    Constraint row(equality);
    row.set_representation(representation);
    const Constraint saved_row(row);
    Constraint_System rows;
    rows.insert(row);
    const Constraint_System saved_rows(rows);
    Integer_Box direct(input);
    Integer_Box system(input);

    // Z is processed first. The unrounded attempted numerator is
    // -(2^digits+12) for the positive case and +(2^digits+12) for
    // the negative case; neither is a useful representable bound.
    direct.propagate_constraint(row);
    system.propagate_constraints(rows, 1);

    const bool sound = Rational_Box(direct).contains(projection)
      && Rational_Box(system).contains(projection);
    const bool literal_result = direct == expected && system == expected;
    const bool invariants = direct.OK() && system.OK() && input.OK()
      && input == saved_input && row == saved_row && rows == saved_rows;
    nout << "integer unknown " << (positive ? "positive" : "negative")
         << " product overflow: representation=" << representation
         << " oracle=" << oracle << " sound=" << sound
         << " literal=" << literal_result << " invariants=" << invariants
         << std::endl;
    ok = sound && literal_result && invariants && ok;
  }
  return ok;
#else
  PPL_USED(positive);
  return true;
#endif // PPL_COEFFICIENT_BITS == 0
}

/*! @verifies PPL-SPEC-001020 */
bool
integer_unknown_negative_product_overflow() {
  return integer_unknown_product_overflow(false);
}

/*! @verifies PPL-SPEC-001020 */
bool
integer_unknown_positive_product_overflow() {
  return integer_unknown_product_overflow(true);
}

// Metadata distinguishes infinity from both finite endpoints of the native
// integer range. These boxes still represent real points, not a lattice.
/*!
  @verifies PPL-SPEC-001020
*/
struct Closed_Native_Integer_Propagation_Policy
  : Rational_Interval_Info_Policy {
  static constexpr bool store_open = false;
};

/*!
  @verifies PPL-SPEC-001020
*/
template <typename Boundary>
bool
check_integer_guard_projection(const Rational_Box& input,
                               const Constraint& row,
                               const Rational_Box& projection,
                               const Rational_Box& literal_closed_hull,
                               bool exact_output, const char* label) {
  typedef Interval<Boundary, Interval_Info_Bitset<unsigned,
    Closed_Native_Integer_Propagation_Policy>> Native_Interval;
  typedef Box<Native_Interval> Native_Box;
  const Native_Box initial(input);
  const Native_Box minimum(projection);
  const bool endpoint_oracle = Rational_Box(initial) == input
    && Rational_Box(minimum) == literal_closed_hull
    && literal_closed_hull.contains(projection) && minimum.OK();
  nout << label << ": literal closed endpoint hull=" << endpoint_oracle
       << std::endl;
  // Overflow may abandon a refinement: only the unchanged-projection cases
  // require the result itself to equal the smallest closed endpoint hull.
  return check_projection_propagation<Native_Box>(
    input, row, projection, exact_output, label) && endpoint_oracle;
}

/*!
  @verifies PPL-SPEC-001020
*/
bool
native_integer_boundary_guard(unsigned model) {
#if PPL_COEFFICIENT_BITS == 0
  const std::array<const char*, 11> labels = {{
    "unsigned upper donor with positive target and donor",
    "unsigned upper donor with positive target and negative donor",
    "unsigned upper donor with negative target and positive donor",
    "unsigned upper donor with negative target and donor",
    "minimum signed constant with positive targets",
    "minimum signed constant with a negative target",
    "minimum quotient upper overflow with a closed cut",
    "minimum quotient upper overflow with an open cut",
    "minimum quotient upper overflow with an equality",
    "negative target coefficient beyond the temporary range",
    "negative constant beyond the temporary range"
  }};
  const Variable A(0), B(1), C(2);
  Coefficient k = propagation_fixture_power_of_two(
    std::numeric_limits<long long>::digits);
  if (std::numeric_limits<long long>::min()
      == -std::numeric_limits<long long>::max()) {
    --k;
  }
  const Coefficient k_minus_one = k - 1;
  const Coefficient next = k + 1;
  Rational_Box input(model == 3 ? 3 : 2), projection(input);
  if (model == 0 || model == 1) {
    input.add_constraint(A >= 0);
    input.add_constraint(A <= 4);
    input.add_constraint(B >= k - 4);
    input.add_constraint(B <= k + 4);
    projection = input;
    if (model == 0) {
      // A+B=k and 0<=A<=4 give exactly k-4<=B<=k.
      projection.add_constraint(B <= k);
      return check_integer_guard_projection<unsigned long long>(
        input, A + B == k, projection, projection, false, labels.at(model));
    }
    // A-B=-k and 0<=A<=4 give exactly k<=B<=k+4.
    projection.add_constraint(B >= k);
    return check_integer_guard_projection<unsigned long long>(
      input, A - B == -k, projection, projection, false, labels.at(model));
  }
  if (model == 2) {
    input.add_constraint(A >= k - 4);
    input.add_constraint(A <= k + 4);
    input.add_constraint(B >= 0);
    input.add_constraint(B <= 4);
    projection = input;
    // A=B+k and 0<=B<=4 give exactly k<=A<=k+4.
    projection.add_constraint(A >= k);
    return check_integer_guard_projection<unsigned long long>(
      input, A - B == k, projection, projection, false, labels.at(model));
  }
  if (model == 3) {
    input.add_constraint(A == k);
    input.add_constraint(B >= k - 4);
    input.add_constraint(B <= k + 4);
    input.add_constraint(C >= 0);
    input.add_constraint(C <= 4);
    projection = input;
    // B=k-C, so 0<=C<=4 gives exactly k-4<=B<=k.
    projection.add_constraint(B <= k);
    return check_integer_guard_projection<unsigned long long>(
      input, A - B - C == 0, projection, projection, false, labels.at(model));
  }
  if (model == 4) {
    input.add_constraint(A >= k_minus_one - 3);
    input.add_constraint(A <= k_minus_one);
    input.add_constraint(B >= 1);
    input.add_constraint(B <= 4);
    // A=k-B attains both original coordinate intervals.
    return check_integer_guard_projection<long long>(
      input, A + B == k, input, input, true, labels.at(model));
  }
  if (model == 5) {
    input.add_constraint(A >= 0);
    input.add_constraint(A <= 4);
    input.add_constraint(B >= -k);
    input.add_constraint(B <= -k + 4);
    // A=B+k attains both original coordinate intervals, including LL_MIN.
    return check_integer_guard_projection<long long>(
      input, A - B == k, input, input, true, labels.at(model));
  }
  if (model >= 6 && model <= 8) {
    input.add_constraint(A == k_minus_one);
    input.add_constraint(B >= k - 2);
    input.add_constraint(B <= k + 2);
    projection = input;
    // The exact numerator for B's upper bound is -1-(k-1)=-k,
    // the minimum signed value. Dividing by -1 overflows on asymmetric
    // signed ranges; symmetric ranges retain a finite control.
    if (model == 6) {
      projection.add_constraint(B <= k);
      return check_integer_guard_projection<unsigned long long>(
        input, A - B + 1 >= 0, projection, projection, false, labels.at(model));
    }
    if (model == 7) {
      projection.add_constraint(B < k);
      Rational_Box closed_hull(input);
      // Integer endpoints describe real values: closing B<k retains k,
      // rather than rounding its upper bound to the previous integer.
      closed_hull.add_constraint(B <= k);
      return check_integer_guard_projection<unsigned long long>(
        input, A - B + 1 > 0, projection, closed_hull, false, labels.at(model));
    }
    projection.add_constraint(B == k);
    return check_integer_guard_projection<unsigned long long>(
      input, A - B + 1 == 0, projection, projection, false, labels.at(model));
  }
  if (model == 9) {
    input.add_constraint(A == -2);
    input.add_constraint(B >= -1);
    input.add_constraint(B <= 1);
    projection = input;
    projection.add_constraint(next*B == -2);
    Rational_Box closed_hull(input);
    // -1<-2/next<0, so [-1,0] is the literal smallest closed interval
    // with native integer endpoints containing the exact B singleton.
    closed_hull.add_constraint(B <= 0);
    return check_integer_guard_projection<long long>(
      input, A - next*B == 0, projection, closed_hull, false, labels.at(model));
  }
  input.add_constraint(A >= next);
  input.add_constraint(A <= next + 4);
  input.add_constraint(B >= 0);
  input.add_constraint(B <= 4);
  // A=B+next attains both original coordinate intervals.
  return check_integer_guard_projection<unsigned long long>(
    input, A - B == next, input, input, true, labels.at(model));
#else
  PPL_USED(model);
  return true;
#endif // PPL_COEFFICIENT_BITS == 0
}

/*! @verifies PPL-SPEC-001020 */
bool
unsigned_upper_donor_positive_target_positive_donor() {
  return native_integer_boundary_guard(0);
}

/*! @verifies PPL-SPEC-001020 */
bool
unsigned_upper_donor_positive_target_negative_donor() {
  return native_integer_boundary_guard(1);
}

/*! @verifies PPL-SPEC-001020 */
bool
unsigned_upper_donor_negative_target_positive_donor() {
  return native_integer_boundary_guard(2);
}

/*! @verifies PPL-SPEC-001020 */
bool
unsigned_upper_donor_negative_target_negative_donor() {
  return native_integer_boundary_guard(3);
}

/*! @verifies PPL-SPEC-001020 */
bool
signed_minimum_constant_positive_targets() {
  return native_integer_boundary_guard(4);
}

/*! @verifies PPL-SPEC-001020 */
bool
signed_minimum_constant_negative_target() {
  return native_integer_boundary_guard(5);
}

/*! @verifies PPL-SPEC-001020 */
bool
unsigned_minimum_quotient_upper_overflow_nonstrict() {
  return native_integer_boundary_guard(6);
}

/*! @verifies PPL-SPEC-001020 */
bool
unsigned_minimum_quotient_upper_overflow_strict() {
  return native_integer_boundary_guard(7);
}

/*! @verifies PPL-SPEC-001020 */
bool
unsigned_minimum_quotient_upper_overflow_equality() {
  return native_integer_boundary_guard(8);
}

/*! @verifies PPL-SPEC-001020 */
bool
signed_negative_coefficient_beyond_temporary_range() {
  return native_integer_boundary_guard(9);
}

/*! @verifies PPL-SPEC-001020 */
bool
unsigned_negative_constant_beyond_temporary_range() {
  return native_integer_boundary_guard(10);
}

// Small-exponent diagnostics isolate coefficient-conversion rounding from
// overflow. The exact rational projection is independent of propagation;
// configured floating bounds need only remain a sound enclosure.
/*!
  @verifies PPL-SPEC-001020
*/
template <typename Box_Type>
bool
check_finite_rounding_propagation(const Rational_Box& input,
                                  const Constraint& c,
                                  const Rational_Box& projection,
                                  bool exact_output, const char* label) {
  const auto exact_hull = literal_projection(input, c);
  const bool oracle = !Box_Refinement_Oracle::empty(exact_hull)
    && !projection.is_empty()
    && Box_Refinement_Oracle::same(
         exact_hull, Box_Refinement_Oracle::observe(projection));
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
      && Box_Refinement_Oracle::subset(
           exact_hull, Box_Refinement_Oracle::observe(direct))
      && Box_Refinement_Oracle::subset(
           exact_hull, Box_Refinement_Oracle::observe(system));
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
      // These cases use at most a 54-bit coefficient: retain useful first-call
      // output without printing the huge guard-case projections.
      print_constraints(direct, "*** finite-rounding direct output ***");
      print_constraints(system, "*** finite-rounding system output ***");
      print_constraints(projection, "*** exact finite-rounding projection ***");
    }
    ok = sound && frame && precision && invariants && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001020
*/
bool
check_finite_rounding_pair(const Rational_Box& input, const Constraint& c,
                          const Rational_Box& projection, const char* label) {
  const bool rational = check_finite_rounding_propagation<Rational_Box>(
    input, c, projection, true, label);
  const bool configured = check_finite_rounding_propagation<TBox>(
    input, c, projection, false, label);
  return rational && configured;
}

/*! @verifies PPL-SPEC-001020 */
bool
finite_rounded_negative_quotient() {
  const Variable A(0), B(1);
  const Coefficient a = propagation_fixture_power_of_two(53) + 1;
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

/*! @verifies PPL-SPEC-001020 */
bool
finite_rounded_positive_quotient() {
  const Variable A(0), B(1);
  const Coefficient a = propagation_fixture_power_of_two(53) + 1;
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

/*! @verifies PPL-SPEC-001020 */
bool
finite_positive_coefficient_negative_donor() {
  const Variable A(0), B(1);
  const Coefficient a = propagation_fixture_power_of_two(53) + 1;
  Rational_Box input(2);
  input.add_constraint(A == -1);
  input.add_constraint(B >= -1);
  input.add_constraint(B <= 1);
  // Substituting A=-1 gives B+1>=0, already true on the entire frame.
  return check_finite_rounding_pair(input, a*A + B + (a+1) >= 0, input,
                                    "positive coefficient, negative donor");
}

/*! @verifies PPL-SPEC-001020 */
bool
finite_negative_coefficient_positive_donor() {
  const Variable A(0), B(1);
  const Coefficient a = propagation_fixture_power_of_two(53) + 1;
  Rational_Box input(2);
  input.add_constraint(A == 1);
  input.add_constraint(B >= -1);
  input.add_constraint(B <= 1);
  // Substituting A=1 gives the same inclusive cutoff B>=-1.
  return check_finite_rounding_pair(input, -a*A + B + (a+1) >= 0, input,
                                    "negative coefficient, positive donor");
}

// These finite sign controls require soundness, not an optimal propagated
// box. The literal coordinate hull and GMP elimination are independent
// oracles; the donor and unused-coordinate frame must remain unchanged.
/*!
  @verifies PPL-SPEC-001020
*/
template <typename Box_Type>
bool
check_finite_sign_zero_propagation(const Rational_Box& input,
                                   const Constraint& c,
                                   const Rational_Box& projection,
                                   const char* label) {
  const Variable target(1);
  const Rational_Box saved_input(input);
  const Rational_Box saved_projection(projection);
  const auto exact_hull = literal_projection(input, c);
  const bool oracle = !Box_Refinement_Oracle::empty(exact_hull)
    && !projection.is_empty()
    && Box_Refinement_Oracle::same(
         exact_hull, Box_Refinement_Oracle::observe(projection));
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
      && Box_Refinement_Oracle::subset(
           exact_hull, Box_Refinement_Oracle::observe(direct))
      && Box_Refinement_Oracle::subset(
           exact_hull, Box_Refinement_Oracle::observe(system));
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

/*!
  @verifies PPL-SPEC-001020
*/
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

/*!
  @verifies PPL-SPEC-001020
*/
bool
check_finite_signed_numerator(int target_sign, int numerator_sign,
                              const char* label) {
  const Variable donor(0), target(1), unused(2);
  const Coefficient a = propagation_fixture_power_of_two(53) + 1;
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

/*! @verifies PPL-SPEC-001020 */
bool
finite_positive_target_positive_numerator() {
  return check_finite_signed_numerator(1, 1,
                                       "positive target/positive numerator");
}

/*! @verifies PPL-SPEC-001020 */
bool
finite_positive_target_negative_numerator() {
  return check_finite_signed_numerator(1, -1,
                                       "positive target/negative numerator");
}

/*! @verifies PPL-SPEC-001020 */
bool
finite_negative_target_positive_numerator() {
  return check_finite_signed_numerator(-1, 1,
                                       "negative target/positive numerator");
}

/*! @verifies PPL-SPEC-001020 */
bool
finite_negative_target_negative_numerator() {
  return check_finite_signed_numerator(-1, -1,
                                       "negative target/negative numerator");
}

/*! @verifies PPL-SPEC-001020 */
bool
finite_zero_numerator_target_signs() {
  const Variable donor(0), target(1), unused(2);
  const Coefficient a = propagation_fixture_power_of_two(53) + 1;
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

/*! @verifies PPL-SPEC-001020 */
bool
finite_open_zero_donor_endpoint_limits() {
  const Variable donor(0), target(1), unused(2);
  const Coefficient a = propagation_fixture_power_of_two(53) + 1;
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

// The following systems have independently known coordinate hulls. A finite
// pass may leave a wider interval: its required contract is enclosure. Every
// dependency path has at most 24 edges, so 26 passes suffice for these systems.
// Exact rational arithmetic avoids making a claim about native rounding here.
/*!
  @verifies PPL-SPEC-001020
*/
bool
check_long_constraint_propagation(const Constraint_System& rows,
                                  const Rational_Box& input,
                                  const Rational_Box& hull,
                                  const char* label,
                                  dimension_type first_budget) {
  const Constraint_System saved_rows(rows);
  const Rational_Box saved_input(input);
  Rational_Box finite(input);
  finite.propagate_constraints(rows, first_budget);
  bool ok = finite.contains(hull) && input.contains(finite) && finite.OK();
  nout << "long propagation: " << label << " budget=" << first_budget
       << " exact=" << (finite == hull) << " sound=" << ok << std::endl;

  // Separate calls must retain all earlier refinements. Reaching the literal
  // hull is stronger than merely reaching a self-consistent interval state.
  Rational_Box repeated(input);
  for (unsigned int pass = 0; pass != 26; ++pass) {
    const Rational_Box previous(repeated);
    repeated.propagate_constraints(rows, 1);
    ok = previous.contains(repeated) && repeated.contains(hull)
      && repeated.OK() && ok;
  }
  ok = repeated == hull && ok;
  const Rational_Box fixed_point(repeated);
  repeated.propagate_constraints(rows, 1);
  ok = repeated == fixed_point && ok;

  Rational_Box unrestricted(input);
  unrestricted.propagate_constraints(rows);
  ok = unrestricted == hull && unrestricted.OK() && ok;

  const bool invariants = rows == saved_rows && input == saved_input
    && input.space_dimension() == hull.space_dimension()
    && finite.space_dimension() == input.space_dimension()
    && repeated.space_dimension() == input.space_dimension();
  nout << "long propagation: " << label << " fixed=" << (repeated == hull)
       << " unrestricted=" << (unrestricted == hull)
       << " invariants=" << invariants << std::endl;
  return ok && invariants;
}

/*!
  @verifies PPL-SPEC-001020
*/
bool
check_long_propagation_chain(const Constraint_System& rows,
                             const Rational_Box& input,
                             const Rational_Box& hull,
                             const char* label,
                             dimension_type first_budget = 20,
                             bool use_generators = false) {
  const bool propagation = check_long_constraint_propagation(
    rows, input, hull, label, first_budget);
  // Conversion is checked against the literal hull, not a second interval
  // propagation. ANY_COMPLEXITY is used only for equality chains with small
  // generators. Unit-band chains can have exponentially many vertices, so
  // their closed coordinate hull is checked with polynomial-time simplex.
  NNC_Polyhedron intersection(input.constraints());
  intersection.add_constraints(rows);
  Rational_Box expected(hull);
  if (!use_generators) {
    expected.topological_closure_assign();
  }
  const Rational_Box exact(intersection, use_generators
                           ? ANY_COMPLEXITY : SIMPLEX_COMPLEXITY);
  const bool conversion = exact == expected && exact.OK();
  nout << "long propagation: " << label << " conversion=" << conversion
       << std::endl;
  return propagation && conversion;
}

// 0 <= x_anchor <= 1 and |x_i-x_(i-1)| <= 1 give exactly
// -(distance) <= x_i <= 1+distance. Constant slopes +/-1 from the
// anchor attain every endpoint. Reversing coordinates changes iteration
// dependencies without changing this independent geometric argument.
/*!
  @verifies PPL-SPEC-001020
*/
void
make_unit_propagation_chain(dimension_type edges, dimension_type anchor,
                            bool reverse, Constraint_System& rows,
                            Rational_Box& hull) {
  const dimension_type dim = edges + 1;
  const Variable root(reverse ? edges - anchor : anchor);
  rows.insert(root >= 0);
  rows.insert(root <= 1);
  for (dimension_type i = 0; i != dim; ++i) {
    const dimension_type distance = i < anchor ? anchor - i : i - anchor;
    const Coefficient d(distance);
    const Variable current(reverse ? edges - i : i);
    hull.add_constraint(current >= -d);
    hull.add_constraint(current <= d + 1);
  }
  // Insert distant edges first, so a bound established near the root may
  // require later passes to reach them. Correctness does not depend on the
  // public iterator retaining this order: every finite result must enclose
  // the same literal hull, regardless of the number of passes it needs.
  for (dimension_type i = dim; --i != 0; ) {
    const Variable current(reverse ? edges - i : i);
    const Variable previous(reverse ? edges - i + 1 : i - 1);
    rows.insert(current - previous >= -1);
    rows.insert(current - previous <= 1);
  }
}

/*! @verifies PPL-SPEC-001020 */
bool
long_chain_budget_boundaries() {
  bool ok = true;
  // Boundaries around the constructor's current heuristic are data points,
  // not a promise that its private budget will always have this value.
  for (dimension_type edges : { 19U, 20U, 21U, 24U }) {
    Constraint_System rows;
    Rational_Box hull(edges + 1);
    make_unit_propagation_chain(edges, 0, false, rows, hull);
    nout << "long chain edges=" << edges << std::endl;
    ok = check_long_propagation_chain(rows, Rational_Box(edges + 1), hull,
                                      "forward unit chain", 20) && ok;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001020 */
bool
long_chain_reversed_dependencies() {
  Constraint_System rows;
  Rational_Box hull(25);
  make_unit_propagation_chain(24, 0, true, rows, hull);
  return check_long_propagation_chain(rows, Rational_Box(25), hull,
                                      "reversed unit chain", 20);
}

/*! @verifies PPL-SPEC-001020 */
bool
long_chain_interior_anchor() {
  Constraint_System rows;
  Rational_Box hull(25);
  make_unit_propagation_chain(24, 12, false, rows, hull);
  // Bounds must travel in both coordinate directions from the same anchor.
  return check_long_propagation_chain(rows, Rational_Box(25), hull,
                                      "interior anchor", 1);
}

/*! @verifies PPL-SPEC-001020 */
bool
long_chain_two_anchor_intersection() {
  Constraint_System rows;
  Rational_Box ignored(25);
  make_unit_propagation_chain(24, 0, false, rows, ignored);
  const Variable last(24);
  rows.insert(last >= 24);
  rows.insert(last <= 25);
  Rational_Box hull(25);
  for (dimension_type i = 0; i != 25; ++i) {
    const Coefficient index(i);
    hull.add_constraint(Variable(i) >= index);
    hull.add_constraint(Variable(i) <= index + 1);
  }
  // The first anchor gives x_i <= i+1; the last gives x_i >= i.
  // x_i=i and x_i=i+1 attain the two endpoints simultaneously.
  return check_long_propagation_chain(rows, Rational_Box(25), hull,
                                      "two endpoint anchors", 1);
}

/*! @verifies PPL-SPEC-001020 */
bool
long_chain_seeded_equality_segment() {
  Constraint_System rows;
  Rational_Box input(25);
  input.add_constraint(Variable(24) >= 0);
  input.add_constraint(Variable(24) <= 1);
  Rational_Box hull(25);
  for (dimension_type i = 0; i != 25; ++i) {
    const Coefficient offset(24 - i);
    hull.add_constraint(Variable(i) >= offset);
    hull.add_constraint(Variable(i) <= offset + 1);
    if (i != 24) {
      rows.insert(Variable(i) - Variable(i + 1) == 1);
    }
  }
  // The relational intersection is x_i=t+24-i, 0<=t<=1.
  return check_long_propagation_chain(rows, input, hull,
                                      "seeded equality segment", 1, true);
}

/*! @verifies PPL-SPEC-001020 */
bool
long_chain_alternating_signs() {
  Constraint_System rows;
  rows.insert(Variable(0) >= 2);
  rows.insert(Variable(0) <= 3);
  Rational_Box hull(25);
  for (dimension_type i = 0; i != 25; ++i) {
    if (i % 2 == 0) {
      hull.add_constraint(Variable(i) >= 2);
      hull.add_constraint(Variable(i) <= 3);
    }
    else {
      hull.add_constraint(Variable(i) >= -2);
      hull.add_constraint(Variable(i) <= -1);
    }
    if (i != 0) {
      rows.insert(Variable(i) + Variable(i - 1) == 1);
    }
  }
  // x_i=t for even i and 1-t for odd i, with 2<=t<=3.
  return check_long_propagation_chain(rows, Rational_Box(25), hull,
                                      "alternating signs", 1, true);
}

/*! @verifies PPL-SPEC-001020 */
bool
long_chain_dyadic_contraction() {
  Constraint_System rows;
  rows.insert(Variable(0) >= 0);
  rows.insert(Variable(0) <= 2);
  Rational_Box hull(25);
  mpq_class radius = 1;
  for (dimension_type i = 0; i != 25; ++i) {
    Rational_Interval factor(EMPTY);
    factor.build(i_constraint(GREATER_OR_EQUAL, mpq_class(1 - radius), true),
                 i_constraint(LESS_OR_EQUAL, mpq_class(1 + radius), true));
    hull.set_interval(Variable(i), factor);
    if (i != 0) {
      rows.insert(2*Variable(i) - Variable(i - 1) == 1);
    }
    radius /= 2;
  }
  // x_i=1+(t-1)/2^i for 0<=t<=2; endpoints are rational and attained.
  // This is an acyclic chain, unlike the existing asymptotic coupled cycle.
  // The literal interval oracle supports the 2^24 denominators even
  // with checked-int8 constraints. A polyhedral generator oracle cannot
  // encode the segment's endpoints in that coefficient profile.
  const Rational_Box input(25);
  const auto exact = literal_projection(input, rows);
  const bool oracle = Box_Refinement_Oracle::same(
    exact, Box_Refinement_Oracle::observe(hull));
  return check_long_constraint_propagation(rows, input, hull,
                                           "dyadic contraction", 1) && oracle;
}

/*! @verifies PPL-SPEC-001020 */
bool
long_chain_disconnected_components() {
  Constraint_System rows;
  Rational_Box input(29);
  input.add_constraint(Variable(0) >= 0);
  input.add_constraint(Variable(0) <= 1);
  input.add_constraint(Variable(25) >= -2);
  input.add_constraint(Variable(25) <= -1);
  Rational_Box hull(29);
  for (dimension_type i = 0; i != 13; ++i) {
    const Coefficient offset(i);
    hull.add_constraint(Variable(i) >= offset);
    hull.add_constraint(Variable(i) <= offset + 1);
    hull.add_constraint(Variable(25 - i) >= -2 - offset);
    hull.add_constraint(Variable(25 - i) <= -1 - offset);
    if (i != 0) {
      rows.insert(Variable(i) - Variable(i - 1) == 1);
      rows.insert(Variable(26 - i) - Variable(25 - i) == 1);
    }
  }
  rows.insert(Variable(27) - Variable(26) == 1);
  // The two rooted components have t+i and u-i coordinates. The unanchored
  // pair (v,v+1) and coordinate 28 have all-real projections and stay free.
  return check_long_propagation_chain(rows, input, hull,
                                      "disconnected anchored and free parts", 1, true);
}

/*! @verifies PPL-SPEC-001020 */
bool
long_chain_open_endpoint_hulls() {
  Constraint_System rows;
  rows.insert(Variable(0) > 0);
  rows.insert(Variable(0) < 1);
  Rational_Box hull(25);
  for (dimension_type i = 0; i != 25; ++i) {
    const Coefficient index(i);
    hull.add_constraint(Variable(i) > -index);
    hull.add_constraint(Variable(i) < index + 1);
    if (i != 0) {
      rows.insert(Variable(i) - Variable(i - 1) >= -1);
      rows.insert(Variable(i) - Variable(i - 1) <= 1);
    }
  }
  // Slopes +/-1 approach each endpoint as the root approaches 0 or 1.
  // No endpoint is attained because the root interval is open.
  return check_long_propagation_chain(rows, Rational_Box(25), hull,
                                      "open endpoint limits", 1);
}

/*! @verifies PPL-SPEC-001020 */
bool
long_chain_distant_contradiction() {
  Constraint_System rows;
  Rational_Box ignored(25);
  make_unit_propagation_chain(24, 0, false, rows, ignored);
  rows.insert(Variable(24) >= 26);
  // The root's upper bound and 24 steps of at most one imply x_24<=25.
  return check_long_propagation_chain(rows, Rational_Box(25),
                                      Rational_Box(25, EMPTY),
                                      "distant contradictory anchor", 1);
}

/*! @verifies PPL-SPEC-001020 */
bool
long_chain_polynomial_constructor_enclosure() {
  bool ok = true;
  for (bool reverse : { false, true }) {
    Constraint_System rows;
    const Variable root(reverse ? 24 : 0);
    rows.insert(root >= 0);
    rows.insert(root <= 1);
    Rational_Box hull(25);
    for (dimension_type i = 0; i != 25; ++i) {
      const Variable current(reverse ? 24 - i : i);
      const Coefficient offset(i % 2);
      hull.add_constraint(current >= offset);
      hull.add_constraint(current <= offset + 1);
      if (i != 0) {
        const Variable previous(reverse ? 25 - i : i - 1);
        rows.insert(current - previous == (i % 2 == 0 ? -1 : 1));
      }
    }
    // The segment is x_i=t+(i mod 2), 0<=t<=1. The alternating offsets
    // keep generator arithmetic small even for checked-int8 coefficients,
    // while preserving all 24 dependency edges and both variable orders.
    // Keep separate copies so an exact constructor's cache updates cannot
    // select the polynomial constructor's generator-system fast path.
    NNC_Polyhedron bounded_source(rows);
    NNC_Polyhedron exact_source(rows);
    const Rational_Box approximate(bounded_source, POLYNOMIAL_COMPLEXITY);
    const Rational_Box exact(exact_source, ANY_COMPLEXITY);
    const bool sound = approximate.contains(hull) && approximate.OK();
    const bool optimal = exact == hull && exact.OK();
    nout << "polynomial long chain: reverse=" << reverse
         << " sound=" << sound << " exact=" << (approximate == hull)
         << " unrestricted=" << optimal << std::endl;
    ok = sound && optimal && ok;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001020 */
bool
long_chain_cached_and_pending_constructor() {
  Constraint_System rows;
  rows.insert(Variable(0) >= 0);
  rows.insert(Variable(0) <= 1);
  for (dimension_type i = 1; i != 25; ++i) {
    rows.insert(Variable(i) - Variable(i - 1) == (i % 2 == 0 ? -1 : 1));
  }
  NNC_Polyhedron source(rows);
  // Equality constraints make this a segment with only two endpoints, so
  // obtaining generators does not enumerate the unit-band chain's vertices.
  const Generator_System saved_generators(source.generators());
  const Rational_Box before(source, POLYNOMIAL_COMPLEXITY);
  Rational_Box old_hull(25);
  Rational_Box new_hull(25);
  for (dimension_type i = 0; i != 25; ++i) {
    const Coefficient offset(i % 2);
    old_hull.add_constraint(Variable(i) >= offset);
    old_hull.add_constraint(Variable(i) <= offset + 1);
    new_hull.add_constraint(Variable(i) >= offset);
    new_hull.add_constraint(2*Variable(i) <= 2*offset + 1);
  }
  // Adding x_24<=1/2 restricts the segment parameter to 0<=t<=1/2.
  source.add_constraint(2*Variable(24) <= 1);
  NNC_Polyhedron source_for_exact(source);
  const Rational_Box approximate(source, POLYNOMIAL_COMPLEXITY);
  const Rational_Box exact(source_for_exact, ANY_COMPLEXITY);
  const bool ok = before == old_hull && approximate.contains(new_hull)
    && exact == new_hull
    && before.OK() && approximate.OK() && exact.OK()
    && saved_generators.space_dimension() == 25;
  nout << "cached long segment: initial=" << (before == old_hull)
       << " pending_sound=" << approximate.contains(new_hull)
       << " pending_exact=" << (exact == new_hull) << std::endl;
  return ok;
}

// All donor endpoints are valid unsigned boundaries. The propagation
// temporary is signed long long and cannot represent the high lower bound.
/*!
  @verifies PPL-SPEC-001020
*/
bool
unsigned_lower_donor_projection(unsigned model) {
#if PPL_COEFFICIENT_BITS == 0
  Coefficient high;
  assign_r(high, std::numeric_limits<long long>::max(), ROUND_NOT_NEEDED);
  ++high;
  const Variable Z(0), X(model == 2 ? 1 : 0);
  const Variable Y(model == 2 ? 2 : 1), S(model == 2 ? 3 : 2);
  Rational_Box input(model == 0 ? 2 : model == 1 ? 3 : 4);
  input.add_constraint(X >= high + 1);
  input.add_constraint(X <= high + 5);
  Generator_System vertices;
  Constraint row(Constraint::zero_dim_positivity());
  const char* label;
  if (model == 0) {
    input.add_constraint(Y >= high + 1);
    input.add_constraint(Y <= high + 5);
    row = X - Y == 0;
    vertices.insert(point((high+1)*(X+Y)));
    vertices.insert(point((high+5)*(X+Y)));
    label = "unsigned high lower donors on an exact diagonal";
  }
  else {
    input.add_constraint(Y >= 1);
    input.add_constraint(Y <= 5);
    input.add_constraint(S >= high + 2);
    input.add_constraint(S <= high + 6);
    if (model == 2) {
      input.add_constraint(Z == 0);
      // The first positive anchor preserves this sign pattern under
      // equality normalization. For target Y the high negative donor X
      // precedes the high positive donor S in the source-expression order.
      row = Z - X - Y + S == 0;
    }
    else {
      row = X + Y - S == 0;
    }
    vertices.insert(point((high+1)*X + Y + (high+2)*S));
    vertices.insert(point((high+5)*X + Y + (high+6)*S));
    vertices.insert(point((high+1)*X + 5*Y + (high+6)*S));
    label = model == 1 ? "unsigned mixed high and low positive donors"
      : "unsigned negative pivot with an earlier high negative donor";
  }
  C_Polyhedron exact(input);
  exact.add_constraint(row);
  // The segment or triangle supplies every original coordinate endpoint.
  // Its exact coordinate projection is therefore the unchanged input box.
  if (exact != C_Polyhedron(vertices)
      || Rational_Box(C_Polyhedron(vertices), ANY_COMPLEXITY) != input)
    return false;
  return check_integer_guard_projection<unsigned long long>(
    input, row, input, input, true, label);
#else
  PPL_USED(model);
  return true;
#endif // PPL_COEFFICIENT_BITS == 0
}

/*! @verifies PPL-SPEC-001020 */
bool
unsigned_lower_donors_cross_the_temporary_limit() {
  return unsigned_lower_donor_projection(0);
}

/*! @verifies PPL-SPEC-001020 */
bool
unsigned_mixed_sum_preserves_all_coordinate_projections() {
  return unsigned_lower_donor_projection(1);
}

/*! @verifies PPL-SPEC-001020 */
bool
unsigned_negative_pivot_reads_a_high_lower_donor_first() {
  return unsigned_lower_donor_projection(2);
}

// The intersection A=0, 0<=B<=1, -1<=C<=0, A-H*B-C=0 is exactly
// the segment (0,0,0)--(0,1/H,-1).  The C pivot has an earlier negative
// coefficient whose upper donor is positive, unlike a two-term equality.
// Its coefficient conversion can overflow before the product is formed.
/*!
  @verifies PPL-SPEC-001020
*/
template <typename Box_Type>
bool three_term_oversized_negative_donor(bool exact_output) {
#if PPL_COEFFICIENT_BITS == 0
  const Variable A(0), B(1), C(2);
  const Coefficient h = propagation_fixture_power_of_two(20000);
  Rational_Box input(3);
  input.add_constraint(A == 0);
  input.add_constraint(B >= 0);
  input.add_constraint(B <= 1);
  input.add_constraint(C >= -1);
  input.add_constraint(C <= 0);
  const Constraint equality(A - h*B - C == 0);
  Generator_System endpoints;
  endpoints.insert(point(0*A + 0*B + 0*C));
  endpoints.insert(point(B - h*C, h));
  const C_Polyhedron segment(endpoints);
  C_Polyhedron intersection(input);
  intersection.add_constraint(equality);
  Rational_Box projection(input);
  projection.add_constraint(h*B <= 1);
  if (intersection != segment
      || Rational_Box(segment, ANY_COMPLEXITY) != projection)
    return false;
  return check_projection_propagation<Box_Type>(
    input, equality, projection, exact_output,
    "three-term equality with an oversized negative upper donor");
#else
  PPL_USED(exact_output);
  return true;
#endif // PPL_COEFFICIENT_BITS == 0
}

/*! @verifies PPL-SPEC-001020 */
bool three_term_equality_preserves_the_segment_after_donor_conversion_overflow() {
  if (!three_term_oversized_negative_donor<Rational_Box>(true))
    return false;
#if PPL_SUPPORTED_FLOAT
  if (!three_term_oversized_negative_donor<Box<fl_r_oc>>(false))
    return false;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if (!three_term_oversized_negative_donor<Box<db_r_oc>>(false))
    return false;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!three_term_oversized_negative_donor<Box<ld_r_oc>>(false))
    return false;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(propagation_detects_inconsistent_strict_relational_system);
  DO_TEST(nonnegative_flow_network_detects_capacity_contradiction);
  DO_TEST(bounded_flow_network_detects_inconsistent_demand);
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
  DO_TEST(native_opposite_sign_segment_product_overflow);
  DO_TEST(native_positive_diagonal_product_overflow);
  DO_TEST(native_negative_diagonal_product_overflow);
  DO_TEST(native_negative_pivots_product_overflow);
  DO_TEST(integer_opposite_sign_segment_product_overflow);
  DO_TEST(integer_positive_diagonal_product_overflow);
  DO_TEST(integer_negative_diagonal_product_overflow);
  DO_TEST(integer_unknown_negative_product_overflow);
  DO_TEST(integer_unknown_positive_product_overflow);
  DO_TEST(unsigned_upper_donor_positive_target_positive_donor);
  DO_TEST(unsigned_upper_donor_positive_target_negative_donor);
  DO_TEST(unsigned_upper_donor_negative_target_positive_donor);
  DO_TEST(unsigned_upper_donor_negative_target_negative_donor);
  DO_TEST(signed_minimum_constant_positive_targets);
  DO_TEST(signed_minimum_constant_negative_target);
  DO_TEST(unsigned_minimum_quotient_upper_overflow_nonstrict);
  DO_TEST(unsigned_minimum_quotient_upper_overflow_strict);
  DO_TEST(unsigned_minimum_quotient_upper_overflow_equality);
  DO_TEST(signed_negative_coefficient_beyond_temporary_range);
  DO_TEST(unsigned_negative_constant_beyond_temporary_range);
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
  DO_TEST(long_chain_budget_boundaries);
  DO_TEST(long_chain_reversed_dependencies);
  DO_TEST(long_chain_interior_anchor);
  DO_TEST(long_chain_two_anchor_intersection);
  DO_TEST(long_chain_seeded_equality_segment);
  DO_TEST(long_chain_alternating_signs);
  DO_TEST(long_chain_dyadic_contraction);
  DO_TEST(long_chain_disconnected_components);
  DO_TEST(long_chain_open_endpoint_hulls);
  DO_TEST(long_chain_distant_contradiction);
  DO_TEST(long_chain_polynomial_constructor_enclosure);
  DO_TEST(long_chain_cached_and_pending_constructor);
  DO_TEST(unsigned_lower_donors_cross_the_temporary_limit);
  DO_TEST(unsigned_mixed_sum_preserves_all_coordinate_projections);
  DO_TEST(unsigned_negative_pivot_reads_a_high_lower_donor_first);
  DO_TEST(three_term_equality_preserves_the_segment_after_donor_conversion_overflow);
END_MAIN
