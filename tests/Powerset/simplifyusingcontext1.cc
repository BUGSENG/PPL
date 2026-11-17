/* Test Pointset_Powerset::simplify_using_context_assign().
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
#include <initializer_list>

namespace {

/*!
 * @verifies PPL-SPEC-001412
 */
bool
context_disjunction_removes_bounds_beside_fixed_coordinate() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  C_Polyhedron ph(3, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps1(3, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps2(3, EMPTY);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i >= 1);
  ph.add_constraint(i <= 10);
  ph.add_constraint(j >= 1);
  ph.add_constraint(j <= 10);
  ph.add_constraint(k == 0);

  ps1.add_disjunct(ph);
  ps2.add_disjunct(ph);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i >= 1);
  ph.add_constraint(i <= 10);
  ph.add_constraint(j >= 1);
  ph.add_constraint(j <= 10);
  ph.add_constraint(k >= 1);
  ph.add_constraint(k <= 10);

  ps2.add_disjunct(ph);

  Pointset_Powerset<C_Polyhedron> known_result(3, EMPTY);
  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(k == 0);
  known_result.add_disjunct(ph);

  ps1.simplify_using_context_assign(ps2);

  bool ok = (ps1 == known_result);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001412
 */
bool
context_disjunction_removes_bounds_beside_lower_halfspace() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  C_Polyhedron ph(3, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps1(3, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps2(3, EMPTY);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i >= 1);
  ph.add_constraint(i <= 10);
  ph.add_constraint(j >= 1);
  ph.add_constraint(j <= 10);
  ph.add_constraint(k >= 1);
  ph.add_constraint(k <= 10);

  ps1.add_disjunct(ph);
  ps2.add_disjunct(ph);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i >= 1);
  ph.add_constraint(i <= 10);
  ph.add_constraint(j >= 1);
  ph.add_constraint(j <= 10);
  ph.add_constraint(k == 0);

  ps2.add_disjunct(ph);

  Pointset_Powerset<C_Polyhedron> known_result(3, EMPTY);
  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(k >= 1);
  known_result.add_disjunct(ph);

  ps1.simplify_using_context_assign(ps2);

  bool ok = (ps1 == known_result);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001412
 */
bool
disjoint_context_simplifies_single_disjunct_to_universe() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  C_Polyhedron ph(3, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps1(3, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps2(3, EMPTY);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i >= 1);
  ph.add_constraint(i <= 10);
  ph.add_constraint(j >= 1);
  ph.add_constraint(j <= 10);
  ph.add_constraint(k == 0);

  ps1.add_disjunct(ph);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i <= 25);
  ph.add_constraint(j <= 25);
  ph.add_constraint(i + j >= 25);
  ph.add_constraint(k == 0);

  ps2.add_disjunct(ph);

  Pointset_Powerset<C_Polyhedron> known_result(3, EMPTY);

  ps1.simplify_using_context_assign(ps2);

  bool ok = (ps1 == known_result);

  for (const auto& disjunct : std::as_const(ps1))
    print_constraints(disjunct.pointset());

  return ok;
}

/*!
 * @verifies PPL-SPEC-001412
 */
bool
partially_overlapping_context_keeps_needed_interval_bounds() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  C_Polyhedron ph(3, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps1(3, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps2(3, EMPTY);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i >= 1);
  ph.add_constraint(i <= 10);
  ph.add_constraint(j >= 1);
  ph.add_constraint(j <= 10);
  ph.add_constraint(k == 0);

  ps1.add_disjunct(ph);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i <= 25);
  ph.add_constraint(j <= 25);
  ph.add_constraint(i + j >= 25);
  ph.add_constraint(k == 0);

  ps2.add_disjunct(ph);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i >= 0);
  ph.add_constraint(i <= 2);
  ph.add_constraint(j >= 2);
  ph.add_constraint(j <= 9);
  ph.add_constraint(k == 0);

  ps2.add_disjunct(ph);

  Pointset_Powerset<C_Polyhedron> known_result(3, EMPTY);
  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i >= 1);
  ph.add_constraint(i <= 10);
  ph.add_constraint(j <= 10);
  known_result.add_disjunct(ph);

  ps1.simplify_using_context_assign(ps2);

  bool ok = (ps1 == known_result);

  for (const auto& disjunct : std::as_const(ps1))
    print_constraints(disjunct.pointset());

  return ok;
}

/*!
 * @verifies PPL-SPEC-001412
 */
bool
disjoint_disjunct_is_dropped_before_context_simplification() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  C_Polyhedron ph(3, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps1(3, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps2(3, EMPTY);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i >= 1);
  ph.add_constraint(i <= 10);
  ph.add_constraint(j >= 1);
  ph.add_constraint(j <= 10);
  ph.add_constraint(k == 0);

  ps1.add_disjunct(ph);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i >= 28);
  ph.add_constraint(i <= 31);
  ph.add_constraint(j >= 1);
  ph.add_constraint(j <= 10);
  ph.add_constraint(k == 0);

  ps1.add_disjunct(ph);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i <= 25);
  ph.add_constraint(j <= 25);
  ph.add_constraint(i + j >= 25);
  ph.add_constraint(k == 0);

  ps2.add_disjunct(ph);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i >= 30);
  ph.add_constraint(i <= 32);
  ph.add_constraint(j >= 2);
  ph.add_constraint(j <= 9);
  ph.add_constraint(k == 0);

  ps2.add_disjunct(ph);

  Pointset_Powerset<C_Polyhedron> known_result(3, EMPTY);
  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i >= 28);
  ph.add_constraint(i <= 31);
  known_result.add_disjunct(ph);

  ps1.simplify_using_context_assign(ps2);

  bool ok = (ps1 == known_result);

  for (const auto& disjunct : std::as_const(ps1))
    print_constraints(disjunct.pointset());

  return ok;
}

/*!
 * @verifies PPL-SPEC-001412
 */
bool
context_relations_remove_dependent_singleton_equalities() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  C_Polyhedron ph(3, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps1(3, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps2(3, EMPTY);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i == 1);
  ph.add_constraint(j + 1 == 0);
  ph.add_constraint(k == 3);

  ps1.add_disjunct(ph);

  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(i == 1);
  ph.add_constraint(j + k == 2);
  ph.add_constraint(k >= 0);
  ph.add_constraint(k <= 3);

  ps2.add_disjunct(ph);

  Pointset_Powerset<C_Polyhedron> known_result(3, EMPTY);
  ph = C_Polyhedron(3, UNIVERSE);
  ph.add_constraint(k == 3);
  // ph.add_constraint(j + 1 == 0);
  known_result.add_disjunct(ph);

  ps1.simplify_using_context_assign(ps2);

  bool ok = (ps1 == known_result);

  for (const auto& disjunct : std::as_const(ps1))
    print_constraints(disjunct.pointset());

  return ok;
}

/*!
 * @verifies PPL-SPEC-001412
 */
bool
context_equality_makes_halfspace_redundant() {
  Variable i(0);
  Variable j(1);

  C_Polyhedron ph(2, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps1(2, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps2(2, EMPTY);

  ph = C_Polyhedron(2, UNIVERSE);
  ph.add_constraint(i <= j);

  ps1.add_disjunct(ph);

  ph = C_Polyhedron(2, UNIVERSE);
  ph.add_constraint(i == j);

  ps2.add_disjunct(ph);

  Pointset_Powerset<C_Polyhedron> known_result(2, UNIVERSE);

  ps1.simplify_using_context_assign(ps2);

  bool ok = (ps1 == known_result);

  for (const auto& disjunct : std::as_const(ps1))
    print_constraints(disjunct.pointset());

  return ok;
}

/*!
 * @verifies PPL-SPEC-001412
 */
bool
union_context_preserves_required_separating_halfspace() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps1(2, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps2(2, EMPTY);

  ph = C_Polyhedron(2, UNIVERSE);
  ph.add_constraint(A >= 0);

  ps1.add_disjunct(ph);

  ph = C_Polyhedron(2, UNIVERSE);
  ph.add_constraint(A <= 0);

  ps2.add_disjunct(ph);

  ph = C_Polyhedron(2, UNIVERSE);
  ph.add_constraint(B >= 0);

  ps2.add_disjunct(ph);

  Pointset_Powerset<C_Polyhedron> known_result(2, EMPTY);
  ph = C_Polyhedron(2, UNIVERSE);
  ph.add_constraint(A >= 0);
  known_result.add_disjunct(ph);

  ps1.simplify_using_context_assign(ps2);

  bool ok = (ps1 == known_result);

  for (const auto& disjunct : std::as_const(ps1))
    print_constraints(disjunct.pointset());

  return ok;
}

/*!
 * @verifies PPL-SPEC-001412
 */
bool
nonconvex_context_preserves_original_rectangle() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps1(2, EMPTY);
  Pointset_Powerset<C_Polyhedron> ps2(2, EMPTY);

  // Populate ps1 with a single square.
  ph = C_Polyhedron(2, UNIVERSE);
  ph.add_constraint(A >= 10);
  ph.add_constraint(A <= 40);
  ph.add_constraint(B >= 10);
  ph.add_constraint(B <= 40);

  ps1.add_disjunct(ph);

  nout << "Pointset_Powerset to be simplified:\n";
  for (const auto& disjunct : std::as_const(ps1)) {
    print_constraints(disjunct.pointset());
    nout << "\n";
  }

  // Populate ps2 with four squares intersecting the single square above.
  ph = C_Polyhedron(2, UNIVERSE);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 20);
  ph.add_constraint(B >= 0);
  ph.add_constraint(B <= 20);

  ps2.add_disjunct(ph);

  ph.affine_image(B, B + 30);
  ps2.add_disjunct(ph);

  ph.affine_image(A, A + 30);
  ps2.add_disjunct(ph);

  ph.affine_image(B, B - 30);
  ps2.add_disjunct(ph);

  nout << "\nPointset_Powerset to be used as context:\n";
  for (const auto& disjunct : std::as_const(ps2)) {
    print_constraints(disjunct.pointset());
    nout << "\n";
  }

  Pointset_Powerset<C_Polyhedron> known_result(ps1);

  ps1.simplify_using_context_assign(ps2);

  bool ok = (ps1 == known_result);

  for (const auto& disjunct : std::as_const(ps1)) {
    print_constraints(disjunct.pointset());
    nout << "\n";
  }

  return ok;
}


/*!
  @verifies PPL-SPEC-001412
*/
using NNC_Powerset = Pointset_Powerset<NNC_Polyhedron>;

/*!
  @verifies PPL-SPEC-001412
*/
bool
check_nnc_context(const NNC_Powerset& source, const NNC_Powerset& context,
                  const NNC_Powerset& expected_meet) {
  const NNC_Powerset saved_context(context);
  NNC_Powerset literal_check(source);
  literal_check.intersection_assign(context);
  if (!literal_check.geometrically_equals(expected_meet))
    return false;
  NNC_Powerset actual(source);
  const bool nonempty = actual.simplify_using_context_assign(context);
  NNC_Powerset resulting_meet(actual);
  resulting_meet.intersection_assign(context);
  // Disjoint source disjuncts may be discarded.  Check the preserved
  // meet and disjunct count, without assuming optimality or a global
  // enlargement outside the context.
  return (nonempty || expected_meet.is_empty())
    && resulting_meet.geometrically_equals(expected_meet)
    && actual.size() <= source.size()
    && context.geometrically_equals(saved_context) && actual.OK() && context.OK();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
nnc_singleton_context_discards_disjoint_component() {
  const Variable A(0);
  NNC_Polyhedron left(1), right(1), window(1), overlap(1);
  left.add_constraint(A >= 0);
  left.add_constraint(A <= 1);
  right.add_constraint(A >= 3);
  right.add_constraint(A <= 4);
  window.add_constraint(2*A > 1);
  window.add_constraint(2*A < 3);
  overlap.add_constraint(2*A > 1);
  overlap.add_constraint(A <= 1);
  NNC_Powerset source(1, EMPTY);
  source.add_disjunct(left);
  source.add_disjunct(right);
  return check_nnc_context(source, NNC_Powerset(window), NNC_Powerset(overlap));
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
nnc_equality_context_keeps_open_unbounded_coordinate() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(2), context(2), overlap(2);
  source.add_constraint(A >= 0);
  source.add_constraint(A <= 1);
  source.add_constraint(B < 2);
  context.add_constraint(3*A == 1);
  overlap.add_constraint(3*A == 1);
  overlap.add_constraint(B < 2);
  return check_nnc_context(NNC_Powerset(source), NNC_Powerset(context),
                           NNC_Powerset(overlap));
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
nnc_disconnected_context_preserves_two_rational_pieces() {
  const Variable A(0);
  NNC_Polyhedron source(1), first(1), second(1), first_meet(1), second_meet(1);
  source.add_constraint(2*A >= 1);
  source.add_constraint(2*A <= 7);
  first.add_constraint(A >= 0);
  first.add_constraint(A <= 1);
  second.add_constraint(A >= 3);
  second.add_constraint(A <= 4);
  first_meet.add_constraint(2*A >= 1);
  first_meet.add_constraint(A <= 1);
  second_meet.add_constraint(A >= 3);
  second_meet.add_constraint(2*A <= 7);
  NNC_Powerset context(1, EMPTY), expected(1, EMPTY);
  context.add_disjunct(first);
  context.add_disjunct(second);
  expected.add_disjunct(first_meet);
  expected.add_disjunct(second_meet);
  return check_nnc_context(NNC_Powerset(source), context, expected);
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
nnc_overlapping_context_covers_open_affine_segment() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(2), first(2), second(2);
  source.add_constraint(A == B);
  source.add_constraint(2*A > 1);
  source.add_constraint(2*A < 5);
  first.add_constraint(A >= 0);
  first.add_constraint(A <= 2);
  first.add_constraint(B >= 0);
  first.add_constraint(B <= 2);
  second.add_constraint(A >= 1);
  second.add_constraint(A <= 3);
  second.add_constraint(B >= 1);
  second.add_constraint(B <= 3);
  NNC_Powerset context(2, EMPTY);
  context.add_disjunct(first);
  context.add_disjunct(second);
  return check_nnc_context(NNC_Powerset(source), context, NNC_Powerset(source));
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
nnc_strict_context_excludes_tangent_affine_line() {
  const Variable A(0), B(1);
  Generator_System source_gs;
  source_gs.insert(point(0*A + 0*B));
  source_gs.insert(line(B));
  const NNC_Polyhedron source(source_gs);
  NNC_Polyhedron context(2);
  context.add_constraint(A > 0);
  context.add_constraint(B >= 0);
  const NNC_Powerset empty(2, EMPTY);
  bool ok = check_nnc_context(NNC_Powerset(source), NNC_Powerset(context), empty);
  // The same routing must not confuse the zero-dimensional universe
  // with an empty disjunct sequence or an empty context.
  const NNC_Powerset zero_universe(0), zero_empty(0, EMPTY);
  ok = check_nnc_context(zero_universe, zero_empty, zero_empty) && ok;
  ok = check_nnc_context(zero_empty, zero_universe, zero_empty) && ok;
  return check_nnc_context(zero_universe, zero_universe, zero_universe) && ok;
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
nnc_two_halfspace_contexts_clip_embedded_triangle() {
  const Variable A(0), B(1), C(2);
  Generator_System triangle_gs;
  triangle_gs.insert(point(C, 3));
  triangle_gs.insert(point(9*A + C, 3));
  triangle_gs.insert(point(9*B + C, 3));
  const NNC_Polyhedron source(triangle_gs);
  NNC_Polyhedron first(3), second(3), first_meet(3), second_meet(3);
  first.add_constraint(A >= 1);
  second.add_constraint(B >= 1);
  first_meet.add_constraint(A >= 1);
  first_meet.add_constraint(B >= 0);
  first_meet.add_constraint(A + B <= 3);
  first_meet.add_constraint(3*C == 1);
  second_meet.add_constraint(A >= 0);
  second_meet.add_constraint(B >= 1);
  second_meet.add_constraint(A + B <= 3);
  second_meet.add_constraint(3*C == 1);
  NNC_Powerset context(3, EMPTY), expected(3, EMPTY);
  context.add_disjunct(first);
  context.add_disjunct(second);
  expected.add_disjunct(first_meet);
  expected.add_disjunct(second_meet);
  return check_nnc_context(NNC_Powerset(source), context, expected);
}


/*!
  @verifies PPL-SPEC-001412
*/
using Grid_Powerset = Pointset_Powerset<Grid>;

/*!
  @verifies PPL-SPEC-001412
*/
Grid
residue_grid(dimension_type dimension, Variable var, int residue, int modulus) {
  Grid result(dimension);
  result.add_congruence((var %= residue) / modulus);
  return result;
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
check_grid_context(const Grid_Powerset& source, const Grid_Powerset& context,
                   const Grid_Powerset& expected_meet) {
  const Grid_Powerset saved_context(context);
  Grid_Powerset before_meet(source);
  before_meet.intersection_assign(context);
  if (!before_meet.geometrically_equals(expected_meet)) {
    return false;
  }
  Grid_Powerset actual(source);
  const bool nonempty = actual.simplify_using_context_assign(context);
  Grid_Powerset actual_meet(actual);
  actual_meet.intersection_assign(context);
  // The oracle specifies the meet, not an optimal simplification outside
  // the context. Grid's geometric comparison retains the residue classes.
  return (nonempty || expected_meet.is_empty())
    && actual_meet.geometrically_equals(expected_meet)
    && actual.size() <= source.size()
    && context.geometrically_equals(saved_context)
    && actual.OK() && context.OK() && actual_meet.OK();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
grid_context_coprime_residues() {
  const Variable A(0);
  Grid_Powerset source(residue_grid(1, A, 1, 4));
  Grid_Powerset expected(1, EMPTY);
  expected.add_disjunct(residue_grid(1, A, 9, 12));
  expected.add_disjunct(residue_grid(1, A, 5, 12));
  // A=1 mod4 and A=0/2 mod3 give exactly 9/5 mod12.
  bool ok = true;
  for (bool reverse : {false, true}) {
    Grid_Powerset context(1, EMPTY);
    context.add_disjunct(residue_grid(1, A, reverse ? 2 : 0, 3));
    context.add_disjunct(residue_grid(1, A, reverse ? 0 : 2, 3));
    ok = check_grid_context(source, context, expected) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
grid_context_disjoint_then_relevant() {
  const Variable A(0);
  Grid_Powerset source(residue_grid(1, A, 1, 2));
  Grid_Powerset expected(residue_grid(1, A, 3, 4));
  bool ok = true;
  for (bool reverse : {false, true}) {
    Grid_Powerset context(1, EMPTY);
    context.add_disjunct(residue_grid(1, A, reverse ? 3 : 0, 4));
    context.add_disjunct(residue_grid(1, A, reverse ? 0 : 3, 4));
    // Odd integers cannot meet 0 mod4, but meet 3 mod4 entirely.
    ok = check_grid_context(source, context, expected) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
grid_context_all_components_disjoint() {
  const Variable A(0);
  Grid_Powerset source(residue_grid(1, A, 1, 4));
  Grid_Powerset context(1, EMPTY), expected(1, EMPTY);
  context.add_disjunct(residue_grid(1, A, 0, 4));
  context.add_disjunct(residue_grid(1, A, 2, 4));
  return check_grid_context(source, context, expected);
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
grid_context_skew_half_lattices() {
  const Variable A(0), B(1);
  Grid diagonal(2);
  diagonal.add_congruence((A-B %= 1) / 2);
  Grid even_sum(2), odd_sum(2);
  even_sum.add_congruence((A+B %= 0) / 2);
  odd_sum.add_congruence((A+B %= 1) / 2);
  Grid_Generator_System first, second;
  first.insert(grid_point(A-B, 2));
  first.insert(parameter(A+B));
  first.insert(parameter(A-B));
  second.insert(grid_point(A));
  second.insert(parameter(A+B));
  second.insert(parameter(A-B));
  Grid_Powerset context(2, EMPTY), expected(2, EMPTY);
  context.add_disjunct(even_sum);
  context.add_disjunct(odd_sum);
  expected.add_disjunct(Grid(first));
  expected.add_disjunct(Grid(second));
  // Solving sum=2m and difference=1+2k gives
  // (A,B)=(1/2,-1/2)+m(1,1)+k(1,-1). Odd sum shifts the point to (1,0).
  return check_grid_context(Grid_Powerset(diagonal), context, expected);
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
grid_context_equality_slice_and_free_line() {
  const Variable A(0), B(1), C(2);
  Grid source(3);
  source.add_congruence(Congruence(A-B == 1));
  source.add_congruence((B %= 0) / 2);
  Grid first(3), second(3), first_meet(3), second_meet(3);
  first.add_congruence(Congruence(B == 2));
  second.add_congruence(Congruence(C == 0));
  first_meet.add_congruence(Congruence(A == 3));
  first_meet.add_congruence(Congruence(B == 2));
  second_meet.add_congruence(Congruence(A-B == 1));
  second_meet.add_congruence((B %= 0) / 2);
  second_meet.add_congruence(Congruence(C == 0));
  Grid_Powerset context(3, EMPTY), expected(3, EMPTY);
  context.add_disjunct(first);
  context.add_disjunct(second);
  expected.add_disjunct(first_meet);
  expected.add_disjunct(second_meet);
  return check_grid_context(Grid_Powerset(source), context, expected);
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
grid_context_multiple_source_residues() {
  const Variable A(0);
  Grid_Powerset source(1, EMPTY), context(1, EMPTY), expected(1, EMPTY);
  source.add_disjunct(residue_grid(1, A, 0, 4));
  source.add_disjunct(residue_grid(1, A, 1, 4));
  // A redundant point must not introduce a third simplified component.
  source.add_disjunct(residue_grid(1, A, 12, 0));
  context.add_disjunct(residue_grid(1, A, 0, 3));
  context.add_disjunct(residue_grid(1, A, 2, 3));
  for (int residue : {0, 5, 8, 9}) {
    expected.add_disjunct(residue_grid(1, A, residue, 12));
  }
  return check_grid_context(source, context, expected);
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
grid_context_late_equality_after_caching() {
  const Variable A(0);
  Grid source = residue_grid(1, A, 0, 4);
  Grid first = residue_grid(1, A, 0, 3);
  source.minimized_congruences();
  source.minimized_grid_generators();
  first.minimized_congruences();
  first.minimized_grid_generators();
  first.add_congruence(Congruence(A == 12));
  Grid_Powerset context(1, EMPTY), expected(1, EMPTY);
  context.add_disjunct(first);
  context.add_disjunct(residue_grid(1, A, 2, 3));
  expected.add_disjunct(residue_grid(1, A, 12, 0));
  expected.add_disjunct(residue_grid(1, A, 8, 12));
  return check_grid_context(Grid_Powerset(source), context, expected);
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
grid_context_rational_residue_scaling() {
  const Variable A(0);
  Grid source(1), first(1), second(1), first_meet(1), second_meet(1);
  source.add_congruence((2*A %= 1) / 4);
  first.add_congruence((2*A %= 0) / 3);
  second.add_congruence((2*A %= 2) / 3);
  first_meet.add_congruence((2*A %= 9) / 12);
  second_meet.add_congruence((2*A %= 5) / 12);
  Grid_Powerset context(1, EMPTY), expected(1, EMPTY);
  context.add_disjunct(first);
  context.add_disjunct(second);
  expected.add_disjunct(first_meet);
  expected.add_disjunct(second_meet);
  // Apply the same CRT calculation to t=2*A: points are half-integral.
  return check_grid_context(Grid_Powerset(source), context, expected);
}


// All intervals below lie in B-A=1 (BD shapes) or B+A=1 (octagons).
// Their intersections therefore reduce to literal one-dimensional interval
// intersections.  Use polyhedra for the expected sets, independently of
// the simplification chosen by either shape domain.
/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape, bool sum_frame>
Shape
context_affine_frame() {
  const Variable A(0), B(1);
  Shape result(2);
  if (sum_frame) {
    result.add_constraint(B + A == 1);
  }
  else {
    result.add_constraint(B - A == 1);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape, bool sum_frame>
Shape
context_affine_segment(int lower, int upper, int denominator = 1) {
  const Variable A(0);
  Shape result = context_affine_frame<Shape, sum_frame>();
  result.add_constraint(denominator*A >= lower);
  result.add_constraint(denominator*A <= upper);
  return result;
}

/*!
  @verifies PPL-SPEC-001412
*/
template <bool sum_frame>
C_Polyhedron
literal_context_segment(int lower, int upper, int denominator = 1) {
  return context_affine_segment<C_Polyhedron, sum_frame>(lower, upper,
                                                         denominator);
}

/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape>
bool
check_shape_context(const Pointset_Powerset<Shape>& source,
                    const Pointset_Powerset<Shape>& context,
                    const Pointset_Powerset<C_Polyhedron>& expected_meet,
                    bool require_empty_certificate = false) {
  Pointset_Powerset<Shape> reduced_source(source);
  reduced_source.omega_reduce();
  const Pointset_Powerset<C_Polyhedron> saved_context(context);
  Pointset_Powerset<C_Polyhedron> before_meet(source);
  before_meet.intersection_assign(saved_context);
  if (!before_meet.geometrically_equals(expected_meet)) {
    nout << "The literal context oracle does not match the input meet.\n";
    return false;
  }

  Pointset_Powerset<Shape> actual(source);
  const bool result = actual.simplify_using_context_assign(context);
  Pointset_Powerset<C_Polyhedron> actual_meet(actual);
  actual_meet.intersection_assign(saved_context);
  const Pointset_Powerset<C_Polyhedron> resulting_context(context);
  // False certifies an empty meet.  The converse is not a general promise.
  // In particular, do not require a global enlargement outside the context
  // or any particular simplifying basis for the surviving disjuncts.
  return (result || expected_meet.is_empty())
    && (!require_empty_certificate || (!result && actual.is_empty()))
    && actual_meet.geometrically_equals(expected_meet)
    && actual.size() <= reduced_source.size()
    && resulting_context.geometrically_equals(saved_context)
    && actual.OK() && context.OK() && actual_meet.OK();
}

/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape, bool sum_frame>
bool
shape_context_multiple_relevant_and_disjoint() {
  Pointset_Powerset<Shape> source(2, EMPTY);
  source.add_disjunct(context_affine_segment<Shape, sum_frame>(-2, 2));
  source.add_disjunct(context_affine_segment<Shape, sum_frame>(4, 5));
  Pointset_Powerset<C_Polyhedron> expected(2, EMPTY);
  expected.add_disjunct(literal_context_segment<sum_frame>(-2, -1));
  expected.add_disjunct(literal_context_segment<sum_frame>(1, 2));
  bool ok = true;
  for (bool reverse : {false, true}) {
    Pointset_Powerset<Shape> context(2, EMPTY);
    // Place the irrelevant context before and after both relevant ones.
    context.add_disjunct(context_affine_segment<Shape, sum_frame>
                         (reverse ? 7 : -3, reverse ? 8 : -1));
    context.add_disjunct(context_affine_segment<Shape, sum_frame>(1, 3));
    context.add_disjunct(context_affine_segment<Shape, sum_frame>
                         (reverse ? -3 : 7, reverse ? -1 : 8));
    ok = check_shape_context(source, context, expected) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape, bool sum_frame>
bool
shape_context_rational_endpoint_contacts() {
  const Pointset_Powerset<Shape> source
    (context_affine_segment<Shape, sum_frame>(-3, 5, 2));
  Pointset_Powerset<Shape> context(2, EMPTY);
  context.add_disjunct(context_affine_segment<Shape, sum_frame>(-4, -3, 2));
  context.add_disjunct(context_affine_segment<Shape, sum_frame>(1, 3, 2));
  context.add_disjunct(context_affine_segment<Shape, sum_frame>(5, 6, 2));
  Pointset_Powerset<C_Polyhedron> expected(2, EMPTY);
  expected.add_disjunct(literal_context_segment<sum_frame>(-3, -3, 2));
  expected.add_disjunct(literal_context_segment<sum_frame>(1, 3, 2));
  expected.add_disjunct(literal_context_segment<sum_frame>(5, 5, 2));
  return check_shape_context(source, context, expected);
}

/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape, bool sum_frame>
bool
shape_context_overlaps_and_omega_reduction() {
  Pointset_Powerset<Shape> source(2, EMPTY);
  source.add_disjunct(context_affine_segment<Shape, sum_frame>(-3, 3));
  source.add_disjunct(context_affine_segment<Shape, sum_frame>(-1, 1));
  source.add_disjunct(context_affine_segment<Shape, sum_frame>(0, 0));
  const Pointset_Powerset<C_Polyhedron> expected
    (literal_context_segment<sum_frame>(-3, 3));
  bool ok = true;
  for (bool reverse : {false, true}) {
    Pointset_Powerset<Shape> context(2, EMPTY);
    context.add_disjunct(context_affine_segment<Shape, sum_frame>
                         (reverse ? 1 : -4, reverse ? 4 : -1));
    context.add_disjunct(context_affine_segment<Shape, sum_frame>(-2, 2));
    context.add_disjunct(context_affine_segment<Shape, sum_frame>
                         (reverse ? -4 : 1, reverse ? -1 : 4));
    context.add_disjunct(context_affine_segment<Shape, sum_frame>(-1, 1));
    ok = check_shape_context(source, context, expected) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape, bool sum_frame>
bool
shape_context_all_disjoint_certificate() {
  Pointset_Powerset<Shape> source(2, EMPTY), context(2, EMPTY);
  source.add_disjunct(context_affine_segment<Shape, sum_frame>(-4, -3));
  source.add_disjunct(context_affine_segment<Shape, sum_frame>(3, 4));
  context.add_disjunct(context_affine_segment<Shape, sum_frame>(-2, -1));
  context.add_disjunct(context_affine_segment<Shape, sum_frame>(0, 1));
  const Pointset_Powerset<C_Polyhedron> empty(2, EMPTY);
  const bool ok = check_shape_context(source, context, empty, true);
  // The singleton context takes a different public routing path. Both source
  // components are still disjoint, so this path must also certify emptiness.
  const Pointset_Powerset<Shape> singleton
    (context_affine_segment<Shape, sum_frame>(-2, -1));
  return check_shape_context(source, singleton, empty, true) && ok;
}

/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape, bool sum_frame>
bool
shape_context_empty_and_universe() {
  const Pointset_Powerset<Shape> zero_universe(0), zero_empty(0, EMPTY);
  const Pointset_Powerset<C_Polyhedron> zero_point(0), no_zero_point(0, EMPTY);
  bool ok = check_shape_context(zero_universe, zero_universe, zero_point);
  ok = check_shape_context(zero_universe, zero_empty, no_zero_point, true) && ok;
  ok = check_shape_context(zero_empty, zero_universe, no_zero_point, true) && ok;
  ok = check_shape_context(zero_empty, zero_empty, no_zero_point, true) && ok;

  const Pointset_Powerset<Shape> universe(2), empty(2, EMPTY);
  const Pointset_Powerset<C_Polyhedron> no_points(2, EMPTY);
  Pointset_Powerset<Shape> windows(2, EMPTY);
  windows.add_disjunct(context_affine_segment<Shape, sum_frame>(-2, -1));
  windows.add_disjunct(context_affine_segment<Shape, sum_frame>(1, 2));
  Pointset_Powerset<C_Polyhedron> expected(2, EMPTY);
  expected.add_disjunct(literal_context_segment<sum_frame>(-2, -1));
  expected.add_disjunct(literal_context_segment<sum_frame>(1, 2));
  ok = check_shape_context(universe, windows, expected) && ok;
  ok = check_shape_context(windows, universe, expected) && ok;
  ok = check_shape_context(empty, windows, no_points, true) && ok;
  return check_shape_context(windows, empty, no_points, true) && ok;
}

/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape, bool sum_frame>
bool
shape_context_unbounded_tails() {
  const Variable A(0);
  Shape source = context_affine_frame<Shape, sum_frame>();
  source.add_constraint(A >= 0);
  Shape left = context_affine_frame<Shape, sum_frame>();
  left.add_constraint(A <= 1);
  Shape right = context_affine_frame<Shape, sum_frame>();
  right.add_constraint(A >= 3);
  Pointset_Powerset<Shape> context(2, EMPTY);
  context.add_disjunct(left);
  context.add_disjunct(right);
  Pointset_Powerset<C_Polyhedron> expected(2, EMPTY);
  expected.add_disjunct(literal_context_segment<sum_frame>(0, 1));
  C_Polyhedron right_tail = context_affine_frame<C_Polyhedron, sum_frame>();
  right_tail.add_constraint(A >= 3);
  expected.add_disjunct(right_tail);
  return check_shape_context(Pointset_Powerset<Shape>(source), context, expected);
}

/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape, bool sum_frame>
bool
shape_context_refinement_after_closure() {
  const Variable A(0);
  Shape source = context_affine_segment<Shape, sum_frame>(-3, 4);
  Shape left = context_affine_segment<Shape, sum_frame>(-4, 0);
  Shape right = context_affine_segment<Shape, sum_frame>(0, 5);
  // The emptiness queries establish closure before the later bound updates.
  if (source.is_empty() || left.is_empty() || right.is_empty()) {
    return false;
  }
  source.add_constraint(2*A >= -5);
  source.add_constraint(2*A <= 7);
  left.add_constraint(2*A <= -1);
  right.add_constraint(2*A >= 5);
  Pointset_Powerset<Shape> context(2, EMPTY);
  context.add_disjunct(left);
  context.add_disjunct(right);
  Pointset_Powerset<C_Polyhedron> expected(2, EMPTY);
  expected.add_disjunct(literal_context_segment<sum_frame>(-5, -1, 2));
  expected.add_disjunct(literal_context_segment<sum_frame>(5, 7, 2));
  return check_shape_context(Pointset_Powerset<Shape>(source), context, expected);
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
bd_context_multiple_relevant_and_disjoint() {
  return shape_context_multiple_relevant_and_disjoint<BD_Shape<mpq_class>, false>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
bd_context_rational_endpoint_contacts() {
  return shape_context_rational_endpoint_contacts<BD_Shape<mpq_class>, false>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
bd_context_overlaps_and_omega_reduction() {
  return shape_context_overlaps_and_omega_reduction<BD_Shape<mpq_class>, false>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
bd_context_all_disjoint_certificate() {
  return shape_context_all_disjoint_certificate<BD_Shape<mpq_class>, false>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
bd_context_empty_and_universe() {
  return shape_context_empty_and_universe<BD_Shape<mpq_class>, false>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
bd_context_unbounded_tails() {
  return shape_context_unbounded_tails<BD_Shape<mpq_class>, false>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
bd_context_refinement_after_closure() {
  return shape_context_refinement_after_closure<BD_Shape<mpq_class>, false>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
octagonal_context_multiple_relevant_and_disjoint() {
  return shape_context_multiple_relevant_and_disjoint<Octagonal_Shape<mpq_class>, true>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
octagonal_context_rational_endpoint_contacts() {
  return shape_context_rational_endpoint_contacts<Octagonal_Shape<mpq_class>, true>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
octagonal_context_overlaps_and_omega_reduction() {
  return shape_context_overlaps_and_omega_reduction<Octagonal_Shape<mpq_class>, true>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
octagonal_context_all_disjoint_certificate() {
  return shape_context_all_disjoint_certificate<Octagonal_Shape<mpq_class>, true>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
octagonal_context_empty_and_universe() {
  return shape_context_empty_and_universe<Octagonal_Shape<mpq_class>, true>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
octagonal_context_unbounded_tails() {
  return shape_context_unbounded_tails<Octagonal_Shape<mpq_class>, true>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
octagonal_context_refinement_after_closure() {
  return shape_context_refinement_after_closure<Octagonal_Shape<mpq_class>, true>();
}


/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape>
Shape
literal_window(int al, int au, int bl, int bu) {
  const Variable A(0), B(1);
  Shape shape(2);
  shape.add_constraint(A >= al);
  shape.add_constraint(A <= au);
  shape.add_constraint(B >= bl);
  shape.add_constraint(B <= bu);
  return shape;
}

/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape>
bool
multi_context_progress() {
  using Cover = Pointset_Powerset<Shape>;
  const Variable A(0), B(1);
  const Shape square = literal_window<Shape>(0, 1, 0, 1);
  {
    Cover source(square), context(2, EMPTY);
    context.add_disjunct(literal_window<Shape>(-1, 2, -1, 2));
    context.add_disjunct(literal_window<Shape>(3, 4, 0, 1));
    context.add_disjunct(literal_window<Shape>(5, 6, 2, 3));
    const Pointset_Powerset<C_Polyhedron> expected(
      literal_window<C_Polyhedron>(0, 1, 0, 1));
    if (!check_shape_context(source, context, expected)) {
      return false;
    }
  }
  {
    // No individual simplified result is the original square; the first
    // two context intersections together restore all four source bounds.
    Shape vertical(2), horizontal(2);
    vertical.add_constraint(A >= 0);
    vertical.add_constraint(A <= 1);
    horizontal.add_constraint(B >= 0);
    horizontal.add_constraint(B <= 1);
    Cover context(vertical);
    context.add_disjunct(horizontal);
    context.add_disjunct(literal_window<Shape>(3, 4, 3, 4));
    context.add_disjunct(literal_window<Shape>(5, 6, 5, 6));
    if (!check_shape_context(Cover(square), context,
          Pointset_Powerset<C_Polyhedron>(
            literal_window<C_Polyhedron>(0, 1, 0, 1)))) {
      return false;
    }
  }
  {
    // The first two contexts make the C bounds redundant, while retaining
    // complementary A and B bounds. The third context needs the original
    // C bounds again: a reused candidate must be reset to the source.
    const Variable C(2);
    Shape cube(3), first(3), second(3), third(3);
    cube.add_constraint(A >= 0);
    cube.add_constraint(A <= 1);
    cube.add_constraint(B >= 0);
    cube.add_constraint(B <= 1);
    cube.add_constraint(C >= 0);
    cube.add_constraint(C <= 1);
    first.add_constraint(A >= 0);
    first.add_constraint(A <= 1);
    first.add_constraint(C >= 0);
    first.add_constraint(C <= 1);
    second.add_constraint(B >= 0);
    second.add_constraint(B <= 1);
    second.add_constraint(C >= 0);
    second.add_constraint(C <= 1);
    third.add_constraint(A == 0);
    third.add_constraint(B == 0);
    Cover context(first);
    context.add_disjunct(second);
    context.add_disjunct(third);
    C_Polyhedron expected(3);
    expected.add_constraint(A >= 0);
    expected.add_constraint(A <= 1);
    expected.add_constraint(B >= 0);
    expected.add_constraint(B <= 1);
    expected.add_constraint(C >= 0);
    expected.add_constraint(C <= 1);
    if (!check_shape_context(Cover(cube), context,
          Pointset_Powerset<C_Polyhedron>(expected))) {
      return false;
    }
  }
  for (bool reverse : {false, true}) {
    // The first disjoint context can leave the source halfspace unchanged.
    // That fixed geometry cannot justify a false result before the final
    // overlapping context has been considered.
    Shape ray(2);
    ray.add_constraint(A >= 0);
    Cover context(2, EMPTY);
    for (int k = 0; k < 3; ++k) {
      const int j = reverse ? 2 - k : k;
      Shape piece(2);
      piece.add_constraint(B == j);
      if (j < 2) {
        piece.add_constraint(A <= -1 - j);
      }
      else {
        piece.add_constraint(A >= 0);
        piece.add_constraint(A <= 1);
      }
      context.add_disjunct(piece);
    }
    if (!check_shape_context(Cover(ray), context,
          Pointset_Powerset<C_Polyhedron>(
            literal_window<C_Polyhedron>(0, 1, 2, 2)))) {
      return false;
    }
  }
  {
    Shape strip(2);
    strip.add_constraint(A >= 0);
    strip.add_constraint(A <= 1);
    Cover context(2, EMPTY);
    context.add_disjunct(literal_window<Shape>(-1, 0, 0, 0));
    context.add_disjunct(literal_window<Shape>(-3, -2, 1, 1));
    context.add_disjunct(literal_window<Shape>(0, 2, 2, 2));
    Pointset_Powerset<C_Polyhedron> expected(
      literal_window<C_Polyhedron>(0, 0, 0, 0));
    expected.add_disjunct(literal_window<C_Polyhedron>(0, 1, 2, 2));
    if (!check_shape_context(Cover(strip), context, expected)) {
      return false;
    }
  }
  {
    Cover source(square);
    source.add_disjunct(literal_window<Shape>(3, 4, 3, 4));
    const Pointset_Powerset<C_Polyhedron> original(source);
    const auto original_count = source.size();
    if (!source.simplify_using_context_assign(source) || !source.OK()
        || source.size() > original_count) {
      return false;
    }
    Pointset_Powerset<C_Polyhedron> meet(source);
    meet.intersection_assign(original);
    if (!meet.geometrically_equals(original)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001412 Checks immediate and accumulated fixed points,
 * restored source bounds, a disjoint prefix followed by an overlap,
 * empty effective contexts, unchanged distinct contexts, copy-on-write
 * aliases and literal meets. */
bool
multi_context_progress_cases() {
  return multi_context_progress<C_Polyhedron>()
    && multi_context_progress<NNC_Polyhedron>()
    && multi_context_progress<Rational_Box>()
    && multi_context_progress<BD_Shape<mpq_class>>()
    && multi_context_progress<Octagonal_Shape<mpq_class>>();
}

/*!
  @verifies PPL-SPEC-001412
*/
bool
grid_disjoint_prefix_has_late_overlap() {
  const Variable A(0);
  Grid_Powerset source(residue_grid(1, A, 1, 4)), context(1, EMPTY),
    expected(residue_grid(1, A, 1, 12));
  context.add_disjunct(residue_grid(1, A, 0, 4));
  context.add_disjunct(residue_grid(1, A, 2, 4));
  context.add_disjunct(residue_grid(1, A, 3, 4));
  context.add_disjunct(residue_grid(1, A, 1, 6));
  return check_grid_context(source, context, expected);
}

/*!
  @verifies PPL-SPEC-001412
*/
template <typename Shape>
bool
require_dimension_exception(bool empty_source) {
  Pointset_Powerset<Shape> source(empty_source ? 0 : 1,
                                  empty_source ? EMPTY : UNIVERSE);
  const Pointset_Powerset<Shape> context(empty_source ? 1 : 0,
                                         empty_source ? UNIVERSE : EMPTY);
  const Pointset_Powerset<Shape> original(source);
  bool threw = false;
  try {
    const bool result = source.simplify_using_context_assign(context);
    nout << "returned=" << result << ", initial_dimension="
         << original.space_dimension() << ", resulting_dimension="
         << source.space_dimension() << ", empty=" << source.is_empty()
         << "\n";
  }
  catch (const std::invalid_argument&) {
    threw = true;
  }
  return threw && source.space_dimension() == original.space_dimension()
    && source == original;
}

/*!
  @verifies PPL-SPEC-001412
*/
bool bd_empty_source() {
  return require_dimension_exception<BD_Shape<mpq_class>>(true);
}
/*!
  @verifies PPL-SPEC-001412
*/
bool bd_empty_context() {
  return require_dimension_exception<BD_Shape<mpq_class>>(false);
}
/*!
  @verifies PPL-SPEC-001412
*/
bool octagonal_empty_source() {
  return require_dimension_exception<Octagonal_Shape<mpq_class>>(true);
}
/*!
  @verifies PPL-SPEC-001412
*/
bool octagonal_empty_context() {
  return require_dimension_exception<Octagonal_Shape<mpq_class>>(false);
}


} // namespace

BEGIN_MAIN
  DO_TEST(context_disjunction_removes_bounds_beside_fixed_coordinate);
  DO_TEST(context_disjunction_removes_bounds_beside_lower_halfspace);
  DO_TEST(disjoint_context_simplifies_single_disjunct_to_universe);
  DO_TEST(partially_overlapping_context_keeps_needed_interval_bounds);
  DO_TEST_F8A(disjoint_disjunct_is_dropped_before_context_simplification);
  DO_TEST(context_relations_remove_dependent_singleton_equalities);
  DO_TEST(context_equality_makes_halfspace_redundant);
  DO_TEST(union_context_preserves_required_separating_halfspace);
  DO_TEST(nonconvex_context_preserves_original_rectangle);
  DO_TEST(nnc_singleton_context_discards_disjoint_component);
  DO_TEST(nnc_equality_context_keeps_open_unbounded_coordinate);
  DO_TEST(nnc_disconnected_context_preserves_two_rational_pieces);
  DO_TEST(nnc_overlapping_context_covers_open_affine_segment);
  DO_TEST(nnc_strict_context_excludes_tangent_affine_line);
  DO_TEST(nnc_two_halfspace_contexts_clip_embedded_triangle);
  DO_TEST(grid_context_coprime_residues);
  DO_TEST(grid_context_disjoint_then_relevant);
  DO_TEST(grid_context_all_components_disjoint);
  DO_TEST(grid_context_skew_half_lattices);
  DO_TEST(grid_context_equality_slice_and_free_line);
  DO_TEST(grid_context_multiple_source_residues);
  DO_TEST(grid_context_late_equality_after_caching);
  DO_TEST(grid_context_rational_residue_scaling);
  DO_TEST(bd_context_multiple_relevant_and_disjoint);
  DO_TEST(bd_context_rational_endpoint_contacts);
  DO_TEST(bd_context_overlaps_and_omega_reduction);
  DO_TEST(bd_context_all_disjoint_certificate);
  DO_TEST(bd_context_empty_and_universe);
  DO_TEST(bd_context_unbounded_tails);
  DO_TEST(bd_context_refinement_after_closure);
  DO_TEST(octagonal_context_multiple_relevant_and_disjoint);
  DO_TEST(octagonal_context_rational_endpoint_contacts);
  DO_TEST(octagonal_context_overlaps_and_omega_reduction);
  DO_TEST(octagonal_context_all_disjoint_certificate);
  DO_TEST(octagonal_context_empty_and_universe);
  DO_TEST(octagonal_context_unbounded_tails);
  DO_TEST(octagonal_context_refinement_after_closure);
  DO_TEST(multi_context_progress_cases);
  DO_TEST(grid_disjoint_prefix_has_late_overlap);
  DO_TEST(bd_empty_source);
  DO_TEST(bd_empty_context);
  DO_TEST(octagonal_empty_source);
  DO_TEST(octagonal_empty_context);
END_MAIN
