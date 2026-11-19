/* Test Pointset_Powerset<PH>::contains(),
        Pointset_Powerset<PH>::strictly_contains().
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

namespace {

// Powerset of C polyhedra: contains(), strictly_contains().
/*!
 * @verifies PPL-SPEC-001402
 */
bool
empty_universal_containment_and_strictness_relations() {
  Pointset_Powerset<C_Polyhedron> ps1(1, EMPTY);

  Pointset_Powerset<C_Polyhedron> ps2(1, EMPTY);
  bool b = ps1.contains(ps2);
  bool c = ps2.contains(ps1);
  bool bs = ps1.strictly_contains(ps2);
  bool cs = ps2.strictly_contains(ps1);

  ps1.add_disjunct(C_Polyhedron(1));
  bool b1 = ps1.contains(ps2);
  bool c1 = !ps2.contains(ps1);
  bool bs1 = ps1.strictly_contains(ps2);
  bool cs1 = !ps2.strictly_contains(ps1);

  ps2.add_disjunct(C_Polyhedron(1));
  bool b2 = ps1.contains(ps2);
  bool c2 = ps2.contains(ps1);
  bool bs2 = !ps1.strictly_contains(ps2);
  bool cs2 = !ps2.strictly_contains(ps1);

  bool ok = b && c && b1 && c1 && b2 && c2;
  bool oks = bs && cs && bs1 && cs1 && bs2 && cs2;

  return ok && oks;
}

// Powerset of C polyhedra: contains(), strictly_contains().
/*!
 * @verifies PPL-SPEC-001402
 */
bool
redundant_disjuncts_affect_strict_containment_detection() {
  Variable x(0);
  Pointset_Powerset<C_Polyhedron> c_ps(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  c_ps.add_disjunct(C_Polyhedron(cs));

  cs.clear();
  cs.insert(x >= 1);
  cs.insert(x <= 4);
  c_ps.add_disjunct(C_Polyhedron(cs));

  cs.clear();
  cs.insert(x >= 1);
  cs.insert(x <= 3);
  c_ps.add_disjunct(C_Polyhedron(cs));

  Pointset_Powerset<C_Polyhedron> c_ps1(1, EMPTY);

  cs.clear();
  cs.insert(x >= 1);
  cs.insert(x <= 3);
  c_ps1.add_disjunct(C_Polyhedron(cs));

  bool ok = c_ps.contains(c_ps1)
    && !c_ps1.contains(c_ps)
    && c_ps.strictly_contains(c_ps1)
    && !c_ps1.strictly_contains(c_ps);

  cs.clear();
  cs.insert(x >= 1);
  cs.insert(x <= 4);
  c_ps1.add_disjunct(C_Polyhedron(cs));

  bool ok1 = c_ps.contains(c_ps1)
    && !c_ps1.contains(c_ps)
    && !c_ps.strictly_contains(c_ps1)
    && !c_ps1.strictly_contains(c_ps);

  return ok && ok1;
}


/*!
 * @verifies PPL-SPEC-001403
 */
bool
exact_closed_union_coverage_and_gap() {
  const Variable x(0);
  C_Polyhedron query(1);
  query.add_constraint(x >= 0);
  query.add_constraint(x <= 2);
  C_Polyhedron left(query), right(query);
  left.add_constraint(x <= 1);
  right.add_constraint(x >= 1);
  Pointset_Powerset<C_Polyhedron> cover(1, EMPTY);
  cover.add_disjunct(left);
  cover.add_disjunct(right);
  const C_Polyhedron saved_query(query);
  const Pointset_Powerset<C_Polyhedron> saved_cover(cover);
  if (!check_containment(query, cover)) {
    return false;
  }
  // Neither individual half covers [0,2], but their closed union does.
  // Moving the cutoffs to 3/4 and 5/4 leaves the literal witness x=1 out.
  left.add_constraint(4*x <= 3);
  right.add_constraint(4*x >= 5);
  Pointset_Powerset<C_Polyhedron> gap(1, EMPTY);
  gap.add_disjunct(left);
  gap.add_disjunct(right);
  const Poly_Gen_Relation included = Poly_Gen_Relation::subsumes();
  const Pointset_Powerset<C_Polyhedron> empty_union(1, EMPTY);
  const C_Polyhedron empty_query(1, EMPTY);
  return !check_containment(query, gap)
    && !left.relation_with(point(x)).implies(included)
    && !right.relation_with(point(x)).implies(included)
    && query.relation_with(point(x)).implies(included)
    && !check_containment(query, empty_union)
    && check_containment(empty_query, empty_union)
    && check_containment(empty_query, cover)
    && check_containment(left, gap)
    && query == saved_query && cover == saved_cover
    && query.OK() && cover.OK() && gap.OK();
}

/*!
 * @verifies PPL-SPEC-001403
 */
bool
exact_closed_rectangle_tiling_and_missing_edge() {
  const Variable x(0), y(1);
  C_Polyhedron square(2);
  square.add_constraint(x >= 0);
  square.add_constraint(x <= 2);
  square.add_constraint(y >= 0);
  square.add_constraint(y <= 2);
  Pointset_Powerset<C_Polyhedron> triangles(2, EMPTY);
  C_Polyhedron lower(square), upper(square);
  lower.add_constraint(x + y <= 2);
  upper.add_constraint(x + y >= 2);
  triangles.add_disjunct(lower);
  triangles.add_disjunct(upper);
  if (!check_containment(square, triangles)) {
    return false;
  }
  lower.add_constraint(2*x + 2*y <= 3);
  upper.add_constraint(2*x + 2*y >= 5);
  Pointset_Powerset<C_Polyhedron> gap(2, EMPTY);
  gap.add_disjunct(lower);
  gap.add_disjunct(upper);
  C_Polyhedron diagonal(2);
  diagonal.add_constraint(x + y == 2);
  diagonal.add_constraint(x >= 0);
  diagonal.add_constraint(x <= 2);
  const Poly_Gen_Relation included = Poly_Gen_Relation::subsumes();
  return check_containment(diagonal, triangles)
    && !check_containment(square, gap)
    && !check_containment(diagonal, gap)
    && square.relation_with(point(x + y)).implies(included)
    && !lower.relation_with(point(x + y)).implies(included)
    && !upper.relation_with(point(x + y)).implies(included)
    && square.OK() && triangles.OK() && gap.OK() && diagonal.OK();
}


/* @verifies PPL-SPEC-001401 */
template <typename PH>
Pointset_Powerset<PH>
literal_cylinder_fibers() {
  const Variable A(0), B(1), C(2);
  PH first(3), second(3);
  first.add_constraint(A == B + 1);
  first.add_constraint(B >= 0);
  first.add_constraint(B <= 2);
  first.add_constraint(C == 4);
  second.add_constraint(A == B - 2);
  second.add_constraint(B >= -3);
  second.add_constraint(B <= -1);
  second.add_constraint(C == -5);
  Pointset_Powerset<PH> result(3, EMPTY);
  result.add_disjunct(first);
  result.add_disjunct(second);
  return result;
}

/* @verifies PPL-SPEC-001401
   @verifies PPL-SPEC-001409 */
template <typename PH>
Pointset_Powerset<PH>
literal_forgotten_fibers(bool forget_b, bool forget_c) {
  const Variable B(1), C(2);
  PH first(3), second(3);
  if (!forget_b) {
    first.add_constraint(B >= 0);
    first.add_constraint(B <= 2);
    second.add_constraint(B >= -3);
    second.add_constraint(B <= -1);
  }
  if (!forget_c) {
    first.add_constraint(C == 4);
    second.add_constraint(C == -5);
  }
  Pointset_Powerset<PH> result(3, EMPTY);
  result.add_disjunct(first);
  result.add_disjunct(second);
  return result;
}

/* @verifies PPL-SPEC-001401 */
template <typename PH>
bool disjunctive_structural_cover_queries() {
  const Variable A(0), B(1);
  PH lower(2), upper(2);
  lower.add_constraint(A <= 0); upper.add_constraint(A >= 0);
  Pointset_Powerset<PH> cover(2, EMPTY);
  cover.add_disjunct(lower); cover.add_disjunct(upper);
  const Pointset_Powerset<PH> saved(cover);
  // This is the documented powerset-lattice query, even though the two
  // halfspaces cover every point of R^2. B remains free in each disjunct.
  return cover.constrains(A) && !cover.constrains(B)
    && check_containment(PH(2, UNIVERSE), cover) && cover == saved && cover.OK();
}
/*!
  \brief Check powerset structural constraint query distinguishes geometric
  cover.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001401
*/
bool powerset_structural_constraint_query_distinguishes_geometric_cover() {
  return disjunctive_structural_cover_queries<C_Polyhedron>()
    && disjunctive_structural_cover_queries<NNC_Polyhedron>();
}
/* @verifies PPL-SPEC-001401 */
template <typename PH>
bool disjunctive_redundant_query_reduction() {
  const Variable A(0), B(1);
  PH half(2), redundant(2);
  half.add_constraint(A >= 0);
  redundant.add_constraint(A >= 1); redundant.add_constraint(B == 7);
  Pointset_Powerset<PH> input(2, EMPTY);
  input.add_disjunct(redundant); input.add_disjunct(half);
  if (input.constrains(B) || !input.constrains(A)) return false;
  input.add_disjunct(PH(2, UNIVERSE));
  return !input.constrains(A) && !input.constrains(B)
    && input == Pointset_Powerset<PH>(2, UNIVERSE) && input.OK();
}
/*!
  \brief Check powerset constraint query discards redundant restrictions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001401
*/
bool powerset_constraint_query_discards_redundant_restrictions() {
  return disjunctive_redundant_query_reduction<C_Polyhedron>()
    && disjunctive_redundant_query_reduction<NNC_Polyhedron>();
}
/* @verifies PPL-SPEC-001401
   @verifies PPL-SPEC-001409 */
template <typename PH>
bool disjunctive_released_query_histories() {
  const Variable A(0), B(1), C(2);
  const Pointset_Powerset<PH> saved = literal_cylinder_fibers<PH>();
  Pointset_Powerset<PH> input(saved);
  if (!input.constrains(A) || !input.constrains(B) || !input.constrains(C)) return false;
  input.unconstrain(A);
  if (input.constrains(A) || !input.constrains(B) || !input.constrains(C)) return false;
  input.unconstrain(C);
  return !input.constrains(A) && input.constrains(B) && !input.constrains(C)
    && input == literal_forgotten_fibers<PH>(false, true)
    && saved == literal_cylinder_fibers<PH>() && input.OK();
}
/*!
  \brief Check powerset projection releases one axis and keeps separated
  fibers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001401
  @verifies PPL-SPEC-001409
*/
bool powerset_projection_releases_one_axis_and_keeps_separated_fibers() {
  return disjunctive_released_query_histories<C_Polyhedron>()
    && disjunctive_released_query_histories<NNC_Polyhedron>();
}
/* @verifies PPL-SPEC-001401 */
template <typename PH>
bool disjunctive_query_degenerate_and_rejections() {
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    const Pointset_Powerset<PH> input(3, kind), saved(input);
    for (dimension_type i = 0; i != 3; ++i)
      if (input.constrains(Variable(i)) != (kind == EMPTY)) return false;
    bool caught = false;
    try { input.constrains(Variable(3)); }
    catch (const std::invalid_argument&) { caught = true; }
    if (!caught || input != saved || !input.OK()) return false;
  }
  return true;
}
/*!
  \brief Check powerset constraint queries preserve dimension rejection and
  copies.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001401
*/
bool powerset_constraint_queries_preserve_dimension_rejection_and_copies() {
  return disjunctive_query_degenerate_and_rejections<C_Polyhedron>()
    && disjunctive_query_degenerate_and_rejections<NNC_Polyhedron>();
}


// Endpoints provide a scalar oracle for each disjunct match; this deliberately
// checks structural strictness, including the vacuous empty-collection case.
/*!
 * @verifies PPL-SPEC-001402
 */
template <class Base>
bool
structural_interval_antichains() {
  const Variable v(0);
  const int lower[] = {0, 1, 2, 0, 1, 0};
  const int upper[] = {0, 1, 2, 1, 2, 2};
  for (unsigned order = 0; order != 2; ++order) {
    for (unsigned lhs = 0; lhs != 64; ++lhs) {
      for (unsigned rhs = 0; rhs != 64; ++rhs) {
        Pointset_Powerset<Base> left(1, EMPTY), right(1, EMPTY);
        for (unsigned position = 0; position != 6; ++position) {
          const unsigned i = order == 0 ? position : 5-position;
          Base interval(1);
          interval.add_constraint(v >= lower[i]);
          interval.add_constraint(v <= upper[i]);
          if ((lhs & (1U << i)) != 0) left.add_disjunct(interval);
          if ((rhs & (1U << i)) != 0) right.add_disjunct(interval);
        }
        bool contained = true, strict = true;
        for (unsigned j = 0; j != 6; ++j) {
          if ((rhs & (1U << j)) == 0) continue;
          bool found = false, proper = false;
          for (unsigned i = 0; i != 6; ++i) {
            if ((lhs & (1U << i)) == 0) continue;
            const bool included = lower[i] <= lower[j] && upper[j] <= upper[i];
            found |= included;
            proper |= included && (lower[i] < lower[j] || upper[j] < upper[i]);
          }
          contained &= found;
          strict &= proper;
        }
        // Calling strict containment first also tests unreduced receivers.
        if (left.strictly_contains(right) != strict
            || left.contains(right) != contained || !left.OK() || !right.OK()) {
          nout << "containment masks=" << lhs << ',' << rhs
               << " order=" << order << '\n';
          return false;
        }
        left.omega_reduce(); right.omega_reduce();
        if (left.strictly_contains(right) != strict
            || left.contains(right) != contained)
          return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001402 */
bool
structural_strictness_matches_interval_antichains_across_domains() {
  return structural_interval_antichains<C_Polyhedron>()
    && structural_interval_antichains<NNC_Polyhedron>()
    && structural_interval_antichains<Rational_Box>()
    && structural_interval_antichains<BD_Shape<mpq_class>>()
    && structural_interval_antichains<Octagonal_Shape<mpq_class>>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_universal_containment_and_strictness_relations);
  DO_TEST(redundant_disjuncts_affect_strict_containment_detection);
  DO_TEST(exact_closed_union_coverage_and_gap);
  DO_TEST(exact_closed_rectangle_tiling_and_missing_edge);
  DO_TEST(powerset_structural_constraint_query_distinguishes_geometric_cover);
  DO_TEST(powerset_constraint_query_discards_redundant_restrictions);
  DO_TEST(powerset_projection_releases_one_axis_and_keeps_separated_fibers);
  DO_TEST(powerset_constraint_queries_preserve_dimension_rejection_and_copies);
  DO_TEST(structural_strictness_matches_interval_antichains_across_domains);
END_MAIN
