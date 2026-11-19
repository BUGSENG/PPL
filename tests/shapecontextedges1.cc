/* Test shape context simplification and degenerate numerical histories.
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

#include <limits>

namespace {

// These constraints describe literal rational geometry independently of
// the shape closure/reduction being checked. Every inserted native bound
// is a power of two or zero, hence is represented exactly.
/* @verifies PPL-SPEC-001101 */
template <typename T>
void
context_rows(unsigned scenario, Constraint_System& input,
             Constraint_System& context) {
  const Variable A(0), B(1), C(2);
  const unsigned precision =
    std::numeric_limits<T>::is_exact
      ? 24U
      : static_cast<unsigned>(std::numeric_limits<T>::digits);
  Coefficient large = 1, denominator = 1;
  mul_2exp_assign(large, large, precision + 4);
  mul_2exp_assign(denominator, denominator, precision + 4);
  if (scenario == 0) {
    // A long parallelogram: 0<=A<=large, 0<=B-A<=1/denominator.
    input.insert(A >= 0);
    input.insert(A <= large);
    input.insert(B - A >= 0);
    input.insert(denominator * (B - A) <= 1);
    context.insert(2 * A >= large);
    context.insert(2 * denominator * (B - A) >= 1);
    context.insert(C <= 1);
  } else if (scenario == 1) {
    // A two-link thin chain. The context clips the sum of its independent
    // nonnegative increments, leaving a triangle in increment coordinates.
    input.insert(A >= 0);
    input.insert(A <= large);
    input.insert(B - A >= 0);
    input.insert(denominator * (B - A) <= 1);
    input.insert(C - B >= 0);
    input.insert(denominator * (C - B) <= 1);
    context.insert(2 * denominator * (C - A) <= 1);
    context.insert(2 * A >= large);
  } else if (scenario == 2) {
    // In U=A+B,V=A-B coordinates this is a rectangle, with C free.
    input.insert(A + B >= 0);
    input.insert(A + B <= large);
    input.insert(A - B >= 0);
    input.insert(denominator * (A - B) <= 1);
    context.insert(2 * (A + B) >= large);
    context.insert(2 * denominator * (A - B) >= 1);
    context.insert(C <= 1);
  } else {
    // Reflect U and supply a cross-coordinate context bound. This retains
    // a proper three-dimensional intersection, rather than an equality.
    input.insert(A + B >= -large);
    input.insert(A + B <= 0);
    input.insert(A - B >= 0);
    input.insert(denominator * (A - B) <= 1);
    context.insert(2 * (A + B) >= -large);
    context.insert(2 * denominator * (A - B) >= 1);
    context.insert(C - A <= 0);
  }
}

/* @verifies PPL-SPEC-001101 */
template <typename Shape>
bool
context_history(const Constraint_System& input,
                const Constraint_System& context) {
  const dimension_type dimension = 3;
  C_Polyhedron literal_input(dimension), literal_context(dimension);
  literal_input.add_constraints(input);
  literal_context.add_constraints(context);
  C_Polyhedron target(literal_input);
  target.intersection_assign(literal_context);
  if (target.is_empty() || target.affine_dimension() != dimension) {
    return false;
  }
  for (unsigned history = 0; history != 3; ++history) {
    Shape x(dimension), y(dimension);
    x.add_constraints(input);
    y.add_constraints(context);
    if (history != 0) {
      x.minimized_constraints();
    }
    if (history == 2) {
      // A prior reduction followed by a redundant insertion invalidates
      // caches without changing either represented set.
      for (const Constraint& c : input) {
        x.add_constraint(c);
      }
      y.minimized_constraints();
    }
    if (C_Polyhedron(x) != literal_input ||
        C_Polyhedron(y) != literal_context) {
      return false;
    }
    const Shape saved_context(y);
    const bool intersects = x.simplify_using_context_assign(y);
    C_Polyhedron actual(x);
    if (!intersects || !actual.contains(literal_input) ||
        y != saved_context || !x.OK() || !y.OK()) {
      return false;
    }
    actual.intersection_assign(literal_context);
    if (actual != target) {
      return false;
    }
    // Export/reconstruct the simplified result and simplify it a second
    // time: the exact context intersection must remain the same.
    const Constraint_System reduced = x.minimized_constraints();
    Shape reconstructed(dimension);
    reconstructed.add_constraints(reduced);
    C_Polyhedron exported(dimension);
    exported.add_constraints(reduced);
    if (exported != C_Polyhedron(x) ||
        C_Polyhedron(reconstructed) != exported ||
        !reconstructed.simplify_using_context_assign(y)) {
      return false;
    }
    C_Polyhedron repeated(reconstructed);
    repeated.intersection_assign(literal_context);
    if (repeated != target || !reconstructed.OK() || y != saved_context) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001101 */
template <typename T>
bool
run_context(unsigned scenario) {
#if defined(PPL_GMP_INTEGERS)
  Constraint_System input, context;
  context_rows<T>(scenario, input, context);
  return scenario < 2 ? context_history<BD_Shape<T>>(input, context)
                      : context_history<Octagonal_Shape<T>>(input, context);
#else
  // These large exact geometry/oracle coefficients need unbounded storage.
  // The four separate public edge groups remain meaningful with bounded
  // Coefficient configurations.
  (void)scenario;
  nout << "Wide-scale context body requires unbounded Coefficient.\n";
  return true;
#endif // defined(PPL_GMP_INTEGERS)
}

/* @verifies PPL-SPEC-001065
   @verifies PPL-SPEC-001155 */
template <template <typename> class Shape, typename T>
bool
integer_point_edges() {
  const Variable A(0), B(1);
  for (dimension_type dimension : {dimension_type(0), dimension_type(3)}) {
    Shape<T> empty(dimension, EMPTY), universe(dimension, UNIVERSE);
    if (empty.contains_integer_point() ||
        !universe.contains_integer_point() || !empty.OK() || !universe.OK()) {
      return false;
    }
    Shape<T> copied_empty(empty);
    copied_empty.minimized_constraints();
    if (copied_empty.contains_integer_point() || copied_empty != empty) {
      return false;
    }
  }
  Shape<T> latent(2);
  latent.add_constraint(A - B <= 0);
  latent.add_constraint(B - A <= -1);
  return !latent.contains_integer_point() && latent.is_empty() && latent.OK();
}

/* @verifies PPL-SPEC-001093
   @verifies PPL-SPEC-001170 */
template <template <typename> class Shape, typename T>
bool
proper_congruence_edges() {
  const Variable A(0), B(1);
  const Congruence impossible = (Linear_Expression(0) %= 1) / 2;
  const Congruence tautology = (Linear_Expression(0) %= 0) / 2;
  const Congruence parity = (A %= 0) / 2;
  if (!impossible.is_proper_congruence() || !impossible.is_inconsistent() ||
      !tautology.is_tautological()) {
    return false;
  }
  for (bool system : {false, true}) {
    Shape<T> x(2);
    x.add_constraint(A - B <= 2);
    const Shape<T> before(x);
    x.refine_with_congruence(tautology);
    x.refine_with_congruence(parity);
    if (x != before) {
      return false;
    }
    if (system) {
      Congruence_System rows;
      rows.insert(tautology);
      rows.insert(impossible);
      rows.insert((B %= 1) / 0);
      x.refine_with_congruences(rows);
    } else {
      x.refine_with_congruence(impossible);
    }
    if (!x.is_empty() || !x.OK() || x.space_dimension() != 2 ||
        before.is_empty()) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001213 */
template <template <typename> class Shape, typename T>
bool
empty_preimage_edges() {
  const Variable A(0), B(1);
  for (bool latent : {false, true}) {
    for (int sign : {-1, 1}) {
      Shape<T> x(2, latent ? UNIVERSE : EMPTY);
      if (latent) {
        x.add_constraint(A - B <= 0);
        x.add_constraint(B - A <= -1);
      }
      x.bounded_affine_preimage(A, B - 2, B + 3, sign * 2);
      if (!x.is_empty() || !x.OK() || x.space_dimension() != 2) {
        return false;
      }
      // Repeating the operation after a reduced export also keeps bottom.
      x.minimized_constraints();
      x.bounded_affine_preimage(B, A - 1, A + 1);
      if (!x.is_empty() || !x.OK()) {
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001123
   @verifies PPL-SPEC-001156 */
template <typename T>
bool
empty_widening_and_equality_edges() {
  const Variable A(0);
  Constraint_System limits;
  limits.insert(A <= 10);
  for (bool empty_left : {false, true}) {
    BD_Shape<T> x(1, empty_left ? EMPTY : UNIVERSE);
    if (!empty_left) {
      x.add_constraint(A >= 0);
    }
    const BD_Shape<T> before(x), empty(1, EMPTY);
    unsigned tokens = 2;
    x.limited_BHMZ05_extrapolation_assign(empty, limits, &tokens);
    if (x != before || !x.OK() || tokens != 2) {
      return false;
    }
  }
  const Octagonal_Shape<T> nonempty(2), empty(2, EMPTY);
  const Octagonal_Shape<T> other_dimension(3);
  return !(nonempty == empty) && !(empty == nonempty) &&
         !(nonempty == other_dimension) && !(other_dimension == nonempty) &&
         empty == Octagonal_Shape<T>(2, EMPTY) &&
         nonempty == Octagonal_Shape<T>(2);
}

/* @verifies PPL-SPEC-001065
   @verifies PPL-SPEC-001093
   @verifies PPL-SPEC-001101
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001123
   @verifies PPL-SPEC-001155
   @verifies PPL-SPEC-001156
   @verifies PPL-SPEC-001170
   @verifies PPL-SPEC-001176
   @verifies PPL-SPEC-001213 */
template <typename T>
bool
run_edge_case(unsigned scenario) {
  if (scenario == 4) {
    return integer_point_edges<BD_Shape, T>() &&
           integer_point_edges<Octagonal_Shape, T>();
  }
  if (scenario == 5) {
    return proper_congruence_edges<BD_Shape, T>() &&
           proper_congruence_edges<Octagonal_Shape, T>();
  }
  if (scenario == 6) {
    return empty_preimage_edges<BD_Shape, T>() &&
           empty_preimage_edges<Octagonal_Shape, T>();
  }
  return empty_widening_and_equality_edges<T>();
}

/* @verifies PPL-SPEC-001065
   @verifies PPL-SPEC-001093
   @verifies PPL-SPEC-001101
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001123
   @verifies PPL-SPEC-001155
   @verifies PPL-SPEC-001156
   @verifies PPL-SPEC-001170
   @verifies PPL-SPEC-001176
   @verifies PPL-SPEC-001213 */
template <typename T>
bool
run_case(unsigned scenario) {
  return scenario < 4 ? run_context<T>(scenario) : run_edge_case<T>(scenario);
}

/* @verifies PPL-SPEC-001065
   @verifies PPL-SPEC-001093
   @verifies PPL-SPEC-001101
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001123
   @verifies PPL-SPEC-001155
   @verifies PPL-SPEC-001156
   @verifies PPL-SPEC-001170
   @verifies PPL-SPEC-001176
   @verifies PPL-SPEC-001213 */
bool
all_supported_types(unsigned scenario) {
  bool ok = run_case<mpq_class>(scenario);
  if (scenario >= 4) {
    ok = run_edge_case<mpz_class>(scenario) && ok;
  }
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  ok = run_case<float>(scenario) && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  ok = run_case<double>(scenario) && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  ok = run_case<long double>(scenario) && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check bd wide thin parallelogram context.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001101
*/
bool
bd_wide_thin_parallelogram_context() {
  return all_supported_types(0);
}

/*!
  \brief Check bd thin chain context.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001101
*/
bool
bd_thin_chain_context() {
  return all_supported_types(1);
}

/*!
  \brief Check oct wide thin signed rectangle context.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001176
*/
bool
oct_wide_thin_signed_rectangle_context() {
  return all_supported_types(2);
}

/*!
  \brief Check oct reflected cross coordinate context.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001176
*/
bool
oct_reflected_cross_coordinate_context() {
  return all_supported_types(3);
}

/*!
  \brief Check integer point bottom and zero dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001155
*/
bool
integer_point_bottom_and_zero_dimension() {
  return all_supported_types(4);
}

/*!
  \brief Check inconsistent proper congruence refinement.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001170
*/
bool
inconsistent_proper_congruence_refinement() {
  return all_supported_types(5);
}

/*!
  \brief Check empty bounded preimage histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001213
*/
bool
empty_bounded_preimage_histories() {
  return all_supported_types(6);
}

/*!
  \brief Check empty widening and equality histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001156
*/
bool
empty_widening_and_equality_histories() {
  return all_supported_types(7);
}

} // namespace

BEGIN_MAIN
DO_TEST(bd_wide_thin_parallelogram_context);
DO_TEST(bd_thin_chain_context);
DO_TEST(oct_wide_thin_signed_rectangle_context);
DO_TEST(oct_reflected_cross_coordinate_context);
DO_TEST(integer_point_bottom_and_zero_dimension);
DO_TEST(inconsistent_proper_congruence_refinement);
DO_TEST(empty_bounded_preimage_histories);
DO_TEST(empty_widening_and_equality_histories);
END_MAIN
