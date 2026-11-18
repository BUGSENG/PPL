/* Semantic bounded-difference queries across numerical profiles.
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
#include "Shape_Congruence_Queries.hh"
#include <limits>
#include <vector>

namespace {

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001066
*/
struct Upward_Rounding {
  fpu_rounding_control_word_type saved;

  /*!
    @verifies PPL-SPEC-001066
  */
  Upward_Rounding()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*! \brief
    Restore the PPL rounding direction saved on entry to this fixture.

    @verifies PPL-SPEC-001066
  */
  ~Upward_Rounding() {
    fpu_restore_rounding_direction(saved);
  }
};
#endif

/*!
  @verifies PPL-SPEC-001066
*/
mpq_class
exact(Coefficient_traits::const_reference value) {
  mpq_class result;
  assign_r(result, value, ROUND_NOT_NEEDED);
  return result;
}

/*!
  @verifies PPL-SPEC-001066
*/
template <typename T>
void
add_chain(BD_Shape<T>& shape, dimension_type first,
          Coefficient_traits::const_reference h,
          Coefficient_traits::const_reference k) {
  const Variable a(first + 1), b(first), c(first + 2);
  shape.add_constraint(a <= h);
  shape.add_constraint(b - a <= k);
  shape.add_constraint(c - b <= -h);
}

/*!
  @verifies PPL-SPEC-001066
*/
template <typename T>
bool
redundant_chain(Coefficient_traits::const_reference h,
                Coefficient_traits::const_reference k) {
  const Variable c(2);
  BD_Shape<T> original(3);
  add_chain(original, 0, h, k);
  BD_Shape<T> redundant(original);
  redundant.add_constraint(c <= k);

  // Summing the three original rows gives c <= H+K-H = K. The exact
  // rational point (a,b,c)=(H,H+K,K) attains it and excludes c <= K-1.
  const mpq_class a = exact(h), b = a + exact(k), endpoint = exact(k);
  if (b - a != exact(k) || endpoint - b != -a) {
    return false;
  }
  BD_Shape<T> smaller(redundant);
  smaller.add_constraint(c <= k - 1);
  for (unsigned history = 0; history < 3; ++history) {
    if (history == 1) {
      (void)original.constraints();
    }
    if (history == 2) {
      (void)redundant.constraints();
    }
    if (!redundant.contains(original) || !original.contains(redundant) ||
        !(redundant == original) || redundant != original ||
        redundant.strictly_contains(original) ||
        original.strictly_contains(redundant) ||
        !original.contains(smaller) || smaller.contains(original) ||
        !original.strictly_contains(smaller) ||
        original.hash_code() != redundant.hash_code()) {
      return false;
    }
  }
  return original.OK() && redundant.OK() && smaller.OK();
}

/*!
  @verifies PPL-SPEC-001066
*/
template <typename T>
bool
opposite_redundant_histories(Coefficient_traits::const_reference h,
                             Coefficient_traits::const_reference k) {
  BD_Shape<T> common(6);
  add_chain(common, 0, h, k);
  add_chain(common, 3, h, k);
  BD_Shape<T> left(common), right(common);
  left.add_constraint(Variable(2) <= k);
  right.add_constraint(Variable(5) <= k);
  // Both added rows follow independently by the same literal row sum.
  // Each representation has a tighter cached row in a different component.
  return left == right && !(left != right) && left.contains(right) &&
         right.contains(left) && !left.strictly_contains(right) &&
         !right.strictly_contains(left) &&
         left.hash_code() == right.hash_code() && left.OK() && right.OK();
}

/*!
  @verifies PPL-SPEC-001066
*/
template <typename T>
bool
redundant_rows_reuse_exact_implications(Coefficient_traits::const_reference h,
                                        Coefficient_traits::const_reference k,
                                        bool force_exact_potential = false) {
  BD_Shape<T> common(force_exact_potential ? 16 : 12);
  for (dimension_type first : {0U, 6U}) {
    const Variable z(first), w(first + 1), b(first + 2), a(first + 3);
    const Variable c(first + 4), d(first + 5);
    common.add_constraint(a - z <= h);
    common.add_constraint(a - w <= h);
    common.add_constraint(b - a <= k);
    common.add_constraint(c - b <= -h);
    common.add_constraint(d - b <= -h);
  }
  if (force_exact_potential) {
    // This independent component is feasible at (0,100,200,300).
    // Its required span 300 exceeds every signed-char finite range, so a
    // feasible potential must retain exact values rather than native ones.
    common.add_constraint(Variable(12) - Variable(13) <= -100);
    common.add_constraint(Variable(13) - Variable(14) <= -100);
    common.add_constraint(Variable(14) - Variable(15) <= -100);
  }
  BD_Shape<T> left(common), right(common);
  for (const Variable& anchor : {Variable(0), Variable(1)}) {
    left.add_constraint(Variable(4) - anchor <= k);
    left.add_constraint(Variable(5) - anchor <= k);
  }
  for (const Variable& anchor : {Variable(6), Variable(7)}) {
    right.add_constraint(Variable(10) - anchor <= k);
    right.add_constraint(Variable(11) - anchor <= k);
  }
  // For either free anchor z or w, summing a-anchor<=H, b-a<=K
  // and either terminal row gives terminal-anchor<=K. Both anchors may
  // be zero, with a=H, b=H+K and c=d=K, so every added bound is attained.
  const mpq_class a = exact(h), b = a + exact(k), endpoint = exact(k);
  if (b - a != exact(k) || endpoint - b != -a) {
    return false;
  }
  return left == right && right == left && left.contains(right) &&
         right.contains(left) && !left.strictly_contains(right) &&
         !right.strictly_contains(left) && left.OK() && right.OK();
}

/*!
  @verifies PPL-SPEC-001066
*/
bool
improved_path_replaces_a_finite_tentative_distance() {
  const Variable c(0), b(1), a(2), z(3);
  BD_Shape<signed char> original(4);
  original.add_constraint(a - z <= 100);
  original.add_constraint(b - a <= 100);
  original.add_constraint(c - b <= -100);
  original.add_constraint(c - z <= 110);
  BD_Shape<signed char> redundant(original);
  redundant.add_constraint(c - z <= 100);
  // Summing the first three rows proves c-z<=100. The exact rational
  // witness (z,a,b,c)=(0,100,200,100) attains it; 200 is not stored in
  // configured Coefficient or in the bounded native cache.
  const mpq_class az(100), ba(100), cb(-100), cz(100);
  const mpq_class witness_z(0), witness_a(100), witness_b(200),
    witness_c(100);
  if (witness_a - witness_z != az || witness_b - witness_a != ba ||
      witness_c - witness_b != cb || witness_c - witness_z != cz ||
      az + ba + cb != cz) {
    return false;
  }
  return redundant.contains(original) && original.contains(redundant) &&
         redundant == original && original == redundant &&
         !original.strictly_contains(redundant) &&
         !redundant.strictly_contains(original) && original.OK() &&
         redundant.OK();
}

/*! @verifies PPL-SPEC-001066 Checks implication across a native overflow
 * and mutual equality between different redundant presentations. */
bool
bounded_paths_preserve_redundant_set_relations() {
  // Each input row fits signed char. The intermediate 100+50 does not,
  // whereas the exact three-edge consequence is the representable bound 50.
  return redundant_chain<signed char>(100, 50) &&
         opposite_redundant_histories<signed char>(100, 50) &&
         redundant_rows_reuse_exact_implications<signed char>(100, 50,
                                                              true) &&
         improved_path_replaces_a_finite_tentative_distance();
}

#if PPL_COEFFICIENT_BITS == 0
// Large literals require unbounded configured Coefficient storage; the small
// bounded-profile regression above remains active in every configuration.
/*!
  @verifies PPL-SPEC-001066
*/
template <typename T>
bool
floating_chain() {
  Coefficient h = 1;
  mul_2exp_assign(h, h, std::numeric_limits<T>::digits + 2);
  return redundant_chain<T>(h, 1) && opposite_redundant_histories<T>(h, 1) &&
         redundant_rows_reuse_exact_implications<T>(h, 1);
}
#endif

/*! @verifies PPL-SPEC-001066 Checks exact cancellation after a rounded
 * intermediate for each supported native floating format. */
bool
floating_paths_preserve_redundant_set_relations() {
#if PPL_COEFFICIENT_BITS == 0 &&                                             \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
  Upward_Rounding rounding;
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = floating_chain<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = floating_chain<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = floating_chain<long double>() && ok;
#endif
  return ok;
#else
  return true;
#endif
}

/*!
  @verifies PPL-SPEC-001066
*/
template <typename T>
bool
elementary_relations() {
  const Variable x(0), y(1);
  BD_Shape<T> a(2);
  a.add_constraint(x - y <= 1);
  a.add_constraint(y <= 2);
  const BD_Shape<T> equal(a);
  BD_Shape<T> proper(a);
  proper.add_constraint(y <= 1);
  const BD_Shape<T> empty(2, EMPTY), universe(2, UNIVERSE);
  const BD_Shape<T> zero(0), zero_empty(0, EMPTY);
  return a == equal && !(a != equal) && a.contains(a) && a.contains(equal) &&
         equal.contains(a) && a.contains(proper) && !proper.contains(a) &&
         !(a == proper) && !(proper == a) && a != proper && proper != a &&
         a.strictly_contains(proper) && !proper.strictly_contains(a) &&
         a.contains(empty) && !empty.contains(a) &&
         a.strictly_contains(empty) && !empty.strictly_contains(empty) &&
         empty == BD_Shape<T>(2, EMPTY) && universe.contains(a) &&
         !a.contains(universe) && !(a == universe) && !(universe == a) &&
         a != universe && universe != a && zero.contains(zero_empty) &&
         !zero_empty.contains(zero) && zero.strictly_contains(zero_empty) &&
         zero != zero_empty && zero == BD_Shape<T>(0) &&
         zero_empty == BD_Shape<T>(0, EMPTY) &&
         a.hash_code() == equal.hash_code() && a.OK() && proper.OK();
}

/*! @verifies PPL-SPEC-001066 Checks unchanged exact paths, native-identical
 * equality, strict inclusion, self queries and empty/zero-dimensional rules.
 */
bool
exact_and_degenerate_set_relations() {
  bool ok = elementary_relations<mpz_class>() &&
            elementary_relations<mpq_class>() &&
            elementary_relations<signed char>();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Upward_Rounding rounding;
#if PPL_SUPPORTED_FLOAT
  ok = elementary_relations<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = elementary_relations<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = elementary_relations<long double>() && ok;
#endif
#endif
  return ok;
}

/*! @verifies PPL-SPEC-001066 Checks dimension errors before normalization
 * and equality's dimension mismatch result. */
bool
incompatible_dimensions_preserve_operands() {
  const Variable x(0);
  BD_Shape<mpq_class> a(1), b(2);
  a.add_constraint(x <= 1);
  const BD_Shape<mpq_class> saved_a(a), saved_b(b);
  bool contains_rejected = false, proper_rejected = false;
  try {
    (void)a.contains(b);
  } catch (const std::invalid_argument&) {
    contains_rejected = true;
  }
  try {
    (void)a.strictly_contains(b);
  } catch (const std::invalid_argument&) {
    proper_rejected = true;
  }
  return contains_rejected && proper_rejected && !(a == b) && a != b &&
         a == saved_a && b == saved_b && a.OK() && b.OK();
}

/*! @verifies PPL-SPEC-001068 Checks the shared exact graph endpoint
 * wrapper's unbounded exit without querying the unused opposite row. */
bool
proper_congruence_preserves_unbounded_exit() {
  using N = Checked_Number<signed char, Extended_Number_Policy>;
  N edges[3][3];
  for (auto& row : edges) {
    for (auto& cell : row) {
      assign_r(cell, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
  }
  assign_r(edges[1][2], 1, ROUND_NOT_NEEDED);
  unsigned reads = 0;
  const auto get_bound = [&](dimension_type i, dimension_type j) -> const N& {
    ++reads;
    return edges[i][j];
  };
  const auto relation =
    Implementation::Shape_Congruence_Queries::graph_relation<false>(
      3, get_bound, 1, 0, 1, Coefficient_one(), Coefficient_zero(),
      Coefficient_one());
  // Seven getter calls certify feasibility, then two inspect source 0.
  // Its unbounded endpoint settles the congruence without a source-1 row.
  if (relation != Poly_Con_Relation::strictly_intersects() || reads != 9) {
    return false;
  }
  // A negative cycle is empty even when it is unrelated to an objective.
  assign_r(edges[0][1], -1, ROUND_NOT_NEEDED);
  assign_r(edges[1][0], 0, ROUND_NOT_NEEDED);
  const auto empty_flags = Poly_Con_Relation::saturates() &&
                           Poly_Con_Relation::is_included() &&
                           Poly_Con_Relation::is_disjoint();
  if (Implementation::Shape_Congruence_Queries::graph_relation<false>(
        3, get_bound, 1, 0, 1, Coefficient_one(), Coefficient_zero(),
        Coefficient_one()) != empty_flags) {
    return false;
  }
  for (auto& row : edges) {
    for (auto& cell : row) {
      assign_r(cell, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
  }
  if (Implementation::Shape_Congruence_Queries::graph_relation<false>(
        3, get_bound, 0, 0, 0, Coefficient_one(), Coefficient(2),
        Coefficient(2)) != (Poly_Con_Relation::saturates() &&
                            Poly_Con_Relation::is_included()) ||
      Implementation::Shape_Congruence_Queries::graph_relation<false>(
        3, get_bound, 0, 0, 0, Coefficient_one(), Coefficient(3),
        Coefficient(2)) != Poly_Con_Relation::is_disjoint()) {
    return false;
  }
  const Variable x(0);
  BD_Shape<signed char> halfline(1);
  halfline.add_constraint(x >= 1);
  return halfline.relation_with((x %= 0) / 2) ==
           Poly_Con_Relation::strictly_intersects() &&
         halfline.OK();
}

} // namespace

BEGIN_MAIN
DO_TEST(bounded_paths_preserve_redundant_set_relations);
DO_TEST(floating_paths_preserve_redundant_set_relations);
DO_TEST(exact_and_degenerate_set_relations);
DO_TEST(incompatible_dimensions_preserve_operands);
DO_TEST(proper_congruence_preserves_unbounded_exit);
END_MAIN
