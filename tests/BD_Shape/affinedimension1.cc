/* Test BD_Shape::affine_dimension().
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
  @verifies PPL-SPEC-001063
*/
int
fixture_exponent(int exponent, int spare_bits = 5) {
  if (std::numeric_limits<Coefficient>::is_bounded)
    return std::min(exponent,
                    std::min(3, std::numeric_limits<Coefficient>::digits
                                - spare_bits));
  return exponent;
}

/*! @verifies PPL-SPEC-001063 */
bool
single_difference_equality_reduces_affine_dimension() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);

  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y == 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  dimension_type affine_dim = bds.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `bds' "
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
independent_difference_equalities_reduce_affine_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);

  bds.add_constraint(A <= 5);
  bds.add_constraint(A - B == 3);
  bds.add_constraint(C <= 2);
  bds.add_constraint(E - D == 2);

  print_constraints(bds, "*** bds ***");

  dimension_type affine_dim = bds.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `bds' "
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 3);

  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
fixed_axis_and_difference_classes_determine_rank() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);

  bds.add_constraint(A == 5);
  bds.add_constraint(A - B == 3);
  bds.add_constraint(C <= 2);
  bds.add_constraint(E - D == 2);

  print_constraints(bds, "*** bds ***");

  dimension_type affine_dim = bds.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `bds' "
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
opposing_cycle_bounds_force_zero_affine_dimension() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A <= 3);
  bds.add_constraint(B - A <= -5);
  bds.add_constraint(-B <= 2);

  print_constraints(bds, "*** bds ***");

  dimension_type affine_dim = bds.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `bds' "
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 0);

  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
empty_shape_has_zero_affine_dimension() {
  TBD_Shape bds(2, EMPTY);

  print_constraints(bds, "*** bds ***");

  dimension_type affine_dim = bds.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `bds' "
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 0);

  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
universe_has_full_affine_dimension() {
  TBD_Shape bds(2);

  print_constraints(bds, "*** bds ***");

  dimension_type affine_dim = bds.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `bds' "
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
offset_equality_with_free_axes_reduces_rank_once() {
  Variable A(0);
  Variable B(1);
  Variable D(3);

  TBD_Shape bds(4);
  bds.add_constraint(A <= 1);
  bds.add_constraint(A - D == 8);
  bds.add_constraint(B <= 7);

  print_constraints(bds, "*** bds ***");

  dimension_type affine_dim = bds.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `bds' "
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 3);

  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
fixed_coordinates_and_offset_equality_combine_ranks() {
  Variable A(0);
  Variable B(1);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);
  bds.add_constraint(A == 1);
  bds.add_constraint(E == 1);
  bds.add_constraint(A - D == 8);
  bds.add_constraint(B <= 7);

  print_constraints(bds, "*** bds ***");

  dimension_type affine_dim = bds.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `bds' "
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
singleton_has_zero_affine_dimension() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A == 0);
  bds.add_constraint(B == 2);

  print_constraints(bds, "*** bds ***");

  dimension_type affine_dim = bds.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `bds' "
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 0);

  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
inconsistent_difference_bounds_have_zero_affine_dimension() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(7);
  bds.add_constraint(A <= 1);
  bds.add_constraint(B == 2);
  bds.add_constraint(B - A <= -6);

  print_constraints(bds, "*** bds ***");

  dimension_type affine_dim = bds.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `bds' "
       << endl
       << affine_dim
       << endl;

   bool ok = (affine_dim == 0);

  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
zero_dimensional_universe_has_zero_affine_dimension() {
  TBD_Shape bds(0, UNIVERSE);

  const dimension_type affine_dim = bds.affine_dimension();

  print_constraints(bds, "*** bds ***");

  return affine_dim == 0;
}

/*!
  @verifies PPL-SPEC-001063
*/
bool
check_equality_hull(const char* fixture, dimension_type space_dim,
                    const Constraint_System& original,
                    const Constraint_System& hull_constraints,
                    dimension_type known_affine_dim,
                    Degenerate_Element kind = UNIVERSE) {
  C_Polyhedron reference(space_dim, kind), expected_hull(space_dim, kind);
  reference.add_constraints(original);
  expected_hull.add_constraints(hull_constraints);
  TBD_Shape actual(space_dim, kind);
  actual.add_constraints(original);

  // The independent oracle uses the original constraints and the
  // mathematically expected equalities, not the BD closure algorithm.
  const bool oracle_ok = reference.affine_dimension() == known_affine_dim
    && expected_hull.affine_dimension() == known_affine_dim
    && expected_hull.contains(reference);
  const dimension_type affine_dim = actual.affine_dimension();
  const C_Polyhedron exported_hull(actual.minimized_congruences());
  const C_Polyhedron alias_hull(actual.congruences());
  const bool valid = exported_hull.contains(reference);
  const bool complete = exported_hull == expected_hull;
  const bool rank_ok = affine_dim == known_affine_dim
    && exported_hull.affine_dimension() == known_affine_dim;
  // Use only the full constraint export: constraint minimization is a
  // separate operation and is not needed to assess either rank query.
  const bool same_set = C_Polyhedron(actual.constraints()) == reference;
  const bool alias_ok = alias_hull == exported_hull;
  const bool state_ok = actual.OK();
  nout << fixture << ": expected affine dimension=" << known_affine_dim
       << ", actual=" << affine_dim << ", oracle_ok=" << oracle_ok
       << ", valid=" << valid << ", complete=" << complete
       << ", rank_ok=" << rank_ok << ", same_set=" << same_set
       << ", alias_ok=" << alias_ok << ", state_ok=" << state_ok << '\n';
  if (!complete || !rank_ok)
    print_constraints(original, "*** rank fixture ***");
  return oracle_ok && valid && complete && rank_ok && same_set && alias_ok
    && state_ok;
}

/*!
  @verifies PPL-SPEC-001063
*/
void
equality_chain_constants(Coefficient& large, Coefficient& small) {
  typedef TBD_Shape::coefficient_type Coeff;
  const bool bounded_integer = std::numeric_limits<Coeff>::is_integer
    && std::numeric_limits<Coeff>::is_bounded;
  const int exponent = bounded_integer
    ? std::numeric_limits<Coeff>::digits - 1
    : (!std::numeric_limits<Coeff>::is_exact
       ? std::numeric_limits<Coeff>::digits : 25);
  large = 1;
  mul_2exp_assign(large, large,
                  fixture_exponent(exponent));
  small = bounded_integer ? large : Coefficient(1);
}

/*! @verifies PPL-SPEC-001063 */
bool
large_equality_chains_preserve_exact_rank_across_permutations() {
  Coefficient large, small;
  equality_chain_constants(large, small);
  const int orders[6][3]
    = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2},
       {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
  bool ok = true;
  for (const auto& order : orders) {
    const Variable A(order[0]), B(order[1]);
    const Variable C(order[2]);
    for (int large_sign = -1; large_sign <= 1; large_sign += 2)
      for (int small_sign = -1; small_sign <= 1; small_sign += 2) {
        Constraint_System chain;
        chain.insert(A-B == large_sign*large);
        chain.insert(B-C == small_sign*small);
        // The two original equalities are exact, even when their sum
        // cannot be stored exactly in a single matrix entry.
        ok = check_equality_hull("chain", 3, chain, chain, 1) && ok;
      }
  }
  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
anchored_and_partial_equality_classes_preserve_rank() {
  Coefficient large, small;
  equality_chain_constants(large, small);
  const int orders[2][3] = {{0, 1, 2}, {0, 2, 1}};
  bool ok = true;
  for (const auto& order : orders) {
    const Variable A(order[0]), B(order[1]);
    const Variable C(order[2]), D(3);
    for (int sign = -1; sign <= 1; sign += 2) {
      Constraint_System chain;
      chain.insert(A-B == sign*large);
      chain.insert(B-C == sign*small);
      Constraint_System anchor(chain);
      anchor.insert(C == 0);
      ok = check_equality_hull("anchored chain", 3, anchor, anchor, 0) && ok;
      Constraint_System mixed(chain);
      mixed.insert(D >= -1);
      mixed.insert(D <= 2);
      // Bounding the independent coordinate leaves it free in the hull.
      ok = check_equality_hull("partial equality class", 4, mixed, chain, 2)
        && ok;
    }
  }
  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
zero_and_negative_cycles_determine_equality_hull() {
  Coefficient large, small;
  equality_chain_constants(large, small);
  const int orders[3][4] = {{0, 1, 2, 3}, {1, 0, 2, 3}, {0, 2, 1, 3}};
  typedef TBD_Shape::coefficient_type Coeff;
  bool ok = true;
  for (const auto& order : orders) {
    const Variable A(order[0]), B(order[1]);
    const Variable C(order[2]), D(order[3]);
    for (int sign = -1; sign <= 1; sign += 2)
      for (int negative_cycle = 0; negative_cycle != 2; ++negative_cycle) {
        const Coefficient k = negative_cycle
          && !std::numeric_limits<Coeff>::is_exact
          ? Coefficient(2*large) : large;
        Constraint_System cycle, hull;
        cycle.insert(sign*(A-B) <= k);
        cycle.insert(sign*(B-C) <= small);
        cycle.insert(sign*(C-D) <= -k);
        cycle.insert(sign*(D-A) <= -small-negative_cycle);
        hull.insert(sign*(A-B) == k);
        hull.insert(sign*(B-C) == small);
        hull.insert(sign*(C-D) == -k);
        hull.insert(sign*(D-A) == -small-negative_cycle);
        // If the bounds sum to zero, every nonnegative slack is zero:
        // all four inequalities are equalities. A negative sum is empty.
        // Rounded closure need not reveal all these equalities directly.
        ok = check_equality_hull(negative_cycle ? "negative cycle" : "zero cycle",
                                4, cycle, hull, negative_cycle ? 0 : 1) && ok;
      }
  }
  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
degenerate_and_small_equality_hulls_have_expected_rank() {
  Constraint_System none;
  bool ok = true;
  for (dimension_type dim = 0; dim <= 3; dim += 3) {
    ok = check_equality_hull("empty", dim, none, none, 0, EMPTY) && ok;
    ok = check_equality_hull("universe", dim, none, none, dim) && ok;
  }
  const Variable A(0), B(1), C(2);
  Constraint_System box;
  box.insert(A >= -1);
  box.insert(A <= 1);
  box.insert(B >= -1);
  box.insert(B <= 1);
  box.insert(C >= -1);
  box.insert(C <= 1);
  ok = check_equality_hull("full-dimensional box", 3, box, none, 3) && ok;
  Constraint_System equality;
  equality.insert(A-B == 1);
  Constraint_System strip(equality);
  strip.insert(C >= 0);
  strip.insert(C <= 2);
  ok = check_equality_hull("small partial equality class", 3, strip, equality, 2)
    && ok;
  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
large_fixed_coordinates_distinguish_singletons_and_emptiness() {
  Coefficient large, small;
  equality_chain_constants(large, small);
  typedef TBD_Shape::coefficient_type Coeff;
  const bool bounded_integer = std::numeric_limits<Coeff>::is_integer
    && std::numeric_limits<Coeff>::is_bounded;
  if (!std::numeric_limits<Coeff>::is_exact)
    large *= 2;
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (int sign = -1; sign <= 1; sign += 2)
    for (int mode = 0; mode != 4; ++mode) {
      Constraint_System input;
      input.insert(A == sign*large);
      Coefficient b = -sign*large;
      if (mode == 3)
        b = sign*large;
      else if (mode == 2 && !bounded_integer)
        b = -sign;
      input.insert(B == b);
      if (mode == 1) {
        input.insert(C >= 0);
        input.insert(C <= 2);
      }
      else
        input.insert(C == 3);
      if (mode == 2)
        input.insert(sign*(A-B) <= large);
      if (mode == 3)
        input.insert(A-B <= -1);
      Constraint_System hull(input);
      if (mode == 1) {
        hull.clear();
        hull.insert(A == sign*large);
        hull.insert(B == -sign*large);
      }
      // Opposite unary bounds can fix every coordinate even when another
      // inequality makes the represented set empty. Both have rank zero,
      // but the exported equality hull must distinguish them.
      ok = check_equality_hull("fixed coordinates", 3, input, hull,
                               mode == 1 ? 1 : 0) && ok;
    }
  return ok;
}

/*! @verifies PPL-SPEC-001063 */
bool
projected_tiny_contradiction_exports_empty_equality_hull() {
  typedef TBD_Shape::coefficient_type Coeff;
  if (std::numeric_limits<Coeff>::is_exact)
    return true;
  const Variable A(0), B(1), C(2), D(3);
  Coefficient denominator = 1;
  mul_2exp_assign(denominator, denominator,
                  fixture_exponent(std::numeric_limits<Coeff>::digits + 2));
  Constraint_System input;
  input.insert(B-A == 1);
  input.insert(C-A == 1);
  input.insert(D-A == 1);
  input.insert(denominator*(B-C) <= -1);
  TBD_Shape actual(input);
  // Projection can preserve the closed flag while leaving a zero-offset
  // equality forest contradicted by another, very small, stored bound.
  actual.remove_space_dimensions(Variables_Set(A));
  const C_Polyhedron reference(actual.constraints());
  const dimension_type affine_dim = actual.affine_dimension();
  const C_Polyhedron hull(actual.minimized_congruences());
  const C_Polyhedron alias_hull(actual.congruences());
  return reference.is_empty() && affine_dim == 0 && hull.is_empty()
    && alias_hull.is_empty() && actual.OK();
}

/*! @verifies PPL-SPEC-001063 */
bool
bounded_equality_ray_preserves_rank_near_coefficient_limit() {
  Coefficient large, small;
  equality_chain_constants(large, small);
  const Variable A(0), B(1);
  Constraint_System hull;
  hull.insert(A-B == -small);
  Constraint_System input(hull);
  input.insert(B <= -large);
  // The implied upper bound on A need not fit the coefficient type. In
  // the exact tight-edge graph, the constant node then reaches this
  // equality component through B, although A is its representative.
  return check_equality_hull("bounded equality ray", 2, input, hull, 1);
}

} // namespace

BEGIN_MAIN
  DO_TEST(single_difference_equality_reduces_affine_dimension);
  DO_TEST(independent_difference_equalities_reduce_affine_dimension);
  DO_TEST(fixed_axis_and_difference_classes_determine_rank);
  DO_TEST(opposing_cycle_bounds_force_zero_affine_dimension);
  DO_TEST(empty_shape_has_zero_affine_dimension);
  DO_TEST(universe_has_full_affine_dimension);
  DO_TEST(offset_equality_with_free_axes_reduces_rank_once);
  DO_TEST(fixed_coordinates_and_offset_equality_combine_ranks);
  DO_TEST(singleton_has_zero_affine_dimension);
  DO_TEST(inconsistent_difference_bounds_have_zero_affine_dimension);
  DO_TEST(zero_dimensional_universe_has_zero_affine_dimension);
  DO_TEST(large_equality_chains_preserve_exact_rank_across_permutations);
  DO_TEST(anchored_and_partial_equality_classes_preserve_rank);
  DO_TEST(zero_and_negative_cycles_determine_equality_hull);
  DO_TEST(degenerate_and_small_equality_hulls_have_expected_rank);
  DO_TEST(large_fixed_coordinates_distinguish_singletons_and_emptiness);
  DO_TEST(projected_tiny_contradiction_exports_empty_equality_hull);
  DO_TEST(bounded_equality_ray_preserves_rank_near_coefficient_limit);
END_MAIN
