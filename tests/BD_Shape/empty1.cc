/* Different ways of creating an empty BD_Shape.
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
#include <algorithm>

namespace {

// Bounded global coefficients use representable controls, with headroom for
// the exact-polyhedron oracle. Keep combined scales small in wider bounded
// builds too; GMP retains the native precision/overflow cases.
/*!
  @verifies PPL-SPEC-001065
*/
int
fixture_exponent(int exponent, int spare_bits = 5) {
  if (std::numeric_limits<Coefficient>::is_bounded)
    return std::min(exponent,
                    std::min(3, std::numeric_limits<Coefficient>::digits
                                - spare_bits));
  return exponent;
}

/*! @verifies PPL-SPEC-001065 */
bool
negative_pair_cycle_is_empty() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds1(4);
  TBD_Shape bds2(4);

  bds1.add_constraint(-x <= 4);
  bds1.add_constraint(y - x <= 0);
  bds1.add_constraint(x - y <= -5);

  bool empty = bds1.is_empty();

  nout << "*** bds1.is_empty() ***" << endl;
  nout << (empty ? "true" : "false ") << endl;

  bds2.add_constraint(-x <= 4);
  bds2.add_constraint(y - x <= 0);
  bds2.add_constraint(x - y <= 5);
  bds2.add_constraint(z - x <= 1);

  bool empty1 = bds2.is_empty();

  nout << "*** bds2.is_empty() ***" << endl;
  nout << (empty1 ? "true" : "false") << endl;

  return !empty1 && empty;

}

/*! @verifies PPL-SPEC-001065 */
bool
negative_difference_sum_detects_emptiness() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds1(4);
  TBD_Shape bds2(4);

  bds1.add_constraint(-x <= 2);
  bds1.add_constraint(y - x <= -9);
  bds1.add_constraint(x - y <= -7);

  bool empty = bds1.is_empty();

  print_constraints(bds1, "*** bds1 ***");
  nout << "*** bds1.is_empty() ***" << endl;
  nout << (empty ? "true" : "false") << endl;

  bds2.add_constraint(-x <= 7);
  bds2.add_constraint(y - x <= 1);
  bds2.add_constraint(-y <= 2);
  bds2.add_constraint(z - x <= 1);

  bool empty1 = bds2.is_empty();

  print_constraints(bds2, "*** bds2 ***");
  nout << "*** bds2.is_empty() ***" << endl;
  nout << (empty1 ? "true" : "false") << endl;

  return !empty1 && empty;
}

/*! @verifies PPL-SPEC-001065 */
bool
detect_empty_multi_axis_constraint_graph() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);
  // Variable x6(5);

  TBD_Shape bds1(6);
  TBD_Shape bds2(6);

  bds1.add_constraint(x1 <= 3);
  bds1.add_constraint(x4 <= 3);
  bds1.add_constraint(x2 - x1 <= 0);
  bds1.add_constraint(x3 - x1 <= -2);
  bds1.add_constraint(x5 - x1 <= 2);
  bds1.add_constraint(-x2 <= 0);
  bds1.add_constraint(x3 - x2 <= 5);
  bds1.add_constraint(x4 - x3 <= -6);
  bds1.add_constraint(x1 - x4 <= 5);
  bds1.add_constraint(x5 - x4 <= 2);
  bds1.add_constraint(-x5 <= -5);
  bds1.add_constraint(x3 - x5 <= 7);

  bool empty = bds1.is_empty();

  nout << "*** bds1.is_empty() ***" << endl;
  nout << (empty ? "true" : "false") << endl;

  bds2.add_constraint(x1 <= 3);
  bds2.add_constraint(x4 <= 3);
  bds2.add_constraint(x2 - x1 <= 0);
  bds2.add_constraint(x3 - x1 <= 2);
  bds2.add_constraint(x5 - x1 <= 2);
  bds2.add_constraint(-x2 <= 0);
  bds2.add_constraint(x3 - x2 <= 5);
  bds2.add_constraint(x4 - x3 <= 6);
  bds2.add_constraint(x1 - x4 <= 5);
  bds2.add_constraint(x5 - x4 <= 2);
  bds2.add_constraint(-x5 <= 5);
  bds2.add_constraint(x3 - x5 <= 7);

  bool empty1 = bds2.is_empty();

  nout << "*** bds2.is_empty() ***" << endl;
  nout << (empty1 ? "true" : "false") << endl;

  return !empty1 && empty;
}

/*! @verifies PPL-SPEC-001065 */
bool
fixed_axis_and_one_sided_difference_are_nonempty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);

  bds.add_constraint(A == 0);
  bds.add_constraint(C >= 0);
  bds.add_constraint(B - C >= 1);

  bool empty = bds.is_empty();

  print_constraints(bds, "*** bds ***");
  nout << "*** bds.is_empty() ***"
       << endl
       << (empty ? "true" : "false") << endl;

  return !empty;
}

/*! @verifies PPL-SPEC-001065 */
bool
large_cycle_bounds_remain_feasible() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);

  TBD_Shape bds(5);

  Coefficient a;
  if (std::numeric_limits<Coefficient>::is_bounded)
    a = -(std::numeric_limits<Coefficient>::min()/2) + 1;
  else
    a = 1300000000;

  bds.add_constraint(x1 - x2 <= -a);
  bds.add_constraint(x2 - x3 <= -a);
  bds.add_constraint(x3 - x4 <= a);
  bds.add_constraint(x4 - x5 <= a);
  bds.add_constraint(x5 - x1 <= a);

  print_constraints(bds, "*** bds ***");

  bool empty = bds.is_empty();

  nout << "*** bds.is_empty() ***" << endl;
  nout << (empty ? "true" : "false") << endl;

  return !empty;
}


// Compare the Boolean query before asking an exact domain any questions.
// In particular, do not let reduction discover emptiness on its behalf.
/*!
  @verifies PPL-SPEC-001065
*/
bool
check_feasibility(TBD_Shape& actual, const C_Polyhedron& expected) {
  const bool empty = actual.is_empty();
  const bool repeated = actual.is_empty();
  const bool same_set = C_Polyhedron(actual.constraints()) == expected;
  nout << "empty=" << empty << ", expected=" << expected.is_empty()
       << ", repeated=" << repeated << ", same_set=" << same_set << '\n';
  return empty == expected.is_empty() && repeated == empty && same_set
    && actual.OK();
}

/*! @verifies PPL-SPEC-001065 */
bool
tiny_contradiction_in_equalities_survives_rounding() {
  const Variable A(0), B(1), C(2), D(3);
  typedef TBD_Shape::coefficient_type N;
  Coefficient scale = 1;
  if (!std::numeric_limits<N>::is_exact)
    mul_2exp_assign(scale, scale,
                    fixture_exponent(std::numeric_limits<N>::digits + 2));
  else if (!std::numeric_limits<N>::is_integer)
    scale = 4;

  bool ok = true;
  for (int sign : {-1, 1}) {
    Constraint_System input;
    input.insert(B-A == sign);
    input.insert(C-A == sign);
    input.insert(D-A == sign);
    TBD_Shape cached(4);
    cached.add_constraints(input);
    C_Polyhedron expected(4);
    expected.add_constraints(input);
    ok = check_feasibility(cached, expected) && ok;
    // The equality component entails B=C. A tiny negative bound is
    // inconsistent even when adding it to the unit bounds rounds away.
    const Constraint contradiction = sign*scale*(B-C) <= -1;
    cached.add_constraint(contradiction);
    expected.add_constraint(contradiction);
    input.insert(contradiction);
    TBD_Shape fresh(4);
    fresh.add_constraints(input);
    TBD_Shape projected(fresh);
    ok = check_feasibility(fresh, expected) && ok;
    ok = expected.is_empty() && check_feasibility(cached, expected) && ok;
    projected.remove_space_dimensions(Variables_Set(A));
    expected.remove_space_dimensions(Variables_Set(A));
    ok = check_feasibility(projected, expected) && ok;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
negative_cycle_survives_bounded_intermediate_overflow() {
  const Variable A(0), B(1), C(2), D(3);
  typedef TBD_Shape::coefficient_type N;
  Coefficient k = 4;
  if (std::numeric_limits<N>::is_integer
      && std::numeric_limits<N>::is_bounded) {
    k = 1;
    mul_2exp_assign(k, k,
                    fixture_exponent(std::numeric_limits<N>::digits - 1));
  }
  bool ok = true;
  for (int sign : {-1, 1}) {
    Constraint_System input;
    input.insert(sign*(A-C) <= k);
    input.insert(sign*(C-B) <= k);
    input.insert(sign*(B-D) <= -k);
    input.insert(sign*(D-A) <= -k);
    TBD_Shape cached(4);
    cached.add_constraints(input);
    C_Polyhedron expected(4);
    expected.add_constraints(input);
    ok = !expected.is_empty() && check_feasibility(cached, expected) && ok;
    // Each edge is representable; summing all four strengthened inequalities
    // gives 0 <= -1. Native intermediate sums can overflow bounded integers.
    const Constraint contradiction = sign*(D-A) <= -k-1;
    cached.add_constraint(contradiction);
    expected.add_constraint(contradiction);
    input.insert(contradiction);
    TBD_Shape fresh(4);
    fresh.add_constraints(input);
    TBD_Shape projected(fresh);
    ok = check_feasibility(fresh, expected) && ok;
    ok = expected.is_empty() && check_feasibility(cached, expected) && ok;
    projected.remove_space_dimensions(Variables_Set(D));
    expected.remove_space_dimensions(Variables_Set(D));
    ok = check_feasibility(projected, expected) && ok;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
affine_preimage_detects_hidden_negative_cycle() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  typedef TBD_Shape::coefficient_type N;
  const bool bounded_integer = std::numeric_limits<N>::is_integer
    && std::numeric_limits<N>::is_bounded;
  Coefficient k = 4, scale = 1;
  if (bounded_integer) {
    k = 1;
    mul_2exp_assign(k, k,
                    fixture_exponent(std::numeric_limits<N>::digits - 1));
  }
  else if (!std::numeric_limits<N>::is_exact)
    mul_2exp_assign(scale, scale,
                    fixture_exponent(std::numeric_limits<N>::digits + 2));
  else if (!std::numeric_limits<N>::is_integer)
    scale = 4;

  bool ok = true;
  for (int excess : {0, 1}) {
    Constraint_System input;
    if (bounded_integer) {
      input.insert(A-C <= k);
      input.insert(C-B <= k);
      input.insert(B-D <= -k);
      input.insert(D-E <= -k-excess);
    }
    else {
      input.insert(B-A == 1);
      input.insert(C-A == 1);
      input.insert(D-A == 1);
      input.insert(scale*(B-E) <= -excess);
    }
    TBD_Shape actual(5);
    actual.add_constraints(input);
    C_Polyhedron expected(5);
    expected.add_constraints(input);
    ok = !expected.is_empty() && check_feasibility(actual, expected) && ok;
    // Merging E with the target closes the cycle. This public operation
    // exercises the incremental closure path after a unit substitution.
    const Variable target = bounded_integer ? A : C;
    actual.affine_preimage(E, target);
    expected.affine_preimage(E, target);
    ok = (expected.is_empty() == (excess != 0))
      && check_feasibility(actual, expected) && ok;
  }
  return ok;
}


/*! @verifies PPL-SPEC-001065 */
bool
widely_separated_narrow_intervals_remain_feasible() {
  const Variable A(0), B(1);
  typedef TBD_Shape::coefficient_type N;
  Coefficient denominator = 1;
  mul_2exp_assign(denominator, denominator,
                  fixture_exponent(12, 6));
  Coefficient k = 4;
  if (!std::numeric_limits<N>::is_exact) {
    k = 1;
    mul_2exp_assign(k, k,
                    fixture_exponent(std::numeric_limits<N>::digits + 7));
  }
  Constraint_System input;
  input.insert(denominator*A >= -1);
  input.insert(denominator*A <= 1);
  input.insert(denominator*B >= denominator*k-1);
  input.insert(denominator*B <= denominator*k+1);
  const C_Polyhedron original(input);
  if (!original.relation_with(point(k*B))
        .implies(Poly_Gen_Relation::subsumes()))
    return false;

  C_Polyhedron expected(2);
  if (std::numeric_limits<N>::is_integer) {
    expected.add_constraint(A >= -1);
    expected.add_constraint(A <= 1);
    expected.add_constraint(B >= k-1);
    expected.add_constraint(B <= k+1);
  }
  else {
    expected.add_constraint(denominator*A >= -1);
    expected.add_constraint(denominator*A <= 1);
    if (std::numeric_limits<N>::is_exact
        || std::numeric_limits<Coefficient>::is_bounded) {
      // Bounded controls have dyadic exponents at most three, so both
      // endpoints are exactly representable in every supported float format.
      expected.add_constraint(denominator*B >= denominator*k-1);
      expected.add_constraint(denominator*B <= denominator*k+1);
    }
    else {
      // With GMP coefficients, the adjacent floating values at 2^(digits+7)
      // differ from it by 128 and 256, respectively.
      expected.add_constraint(B >= k-128);
      expected.add_constraint(B <= k+256);
    }
  }
  TBD_Shape actual(input);
  // Widely separated magnitudes must remain feasible: a poor choice of
  // floating potential cannot establish inconsistency of this box.
  return check_feasibility(actual, expected);
}

} // namespace

BEGIN_MAIN
  DO_TEST(negative_pair_cycle_is_empty);
  DO_TEST(negative_difference_sum_detects_emptiness);
  DO_TEST(detect_empty_multi_axis_constraint_graph);
  DO_TEST(fixed_axis_and_one_sided_difference_are_nonempty);
  DO_TEST(large_cycle_bounds_remain_feasible);
  DO_TEST(tiny_contradiction_in_equalities_survives_rounding);
  DO_TEST(negative_cycle_survives_bounded_intermediate_overflow);
  DO_TEST(affine_preimage_detects_hidden_negative_cycle);
  DO_TEST(widely_separated_narrow_intervals_remain_feasible);
END_MAIN

