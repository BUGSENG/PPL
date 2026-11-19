/* Test Pointset_Powerset<PH>::add_space_dimensions(),
        Pointset_Powerset<PH>::remove_higher_space_dimensions(),
        Pointset_Powerset<PH>::remove_space_dimensions(),
        Pointset_Powerset<PH>::expand_space_dimensions(),
        Pointset_Powerset<PH>::fold_space_dimensions().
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

// Powerset of C polyhedra: add_space_dimensions_and_embed(),
// add_space_dimensions_and_project().
/*!
 * @verifies PPL-SPEC-001420
 * @verifies PPL-SPEC-001421
 */
bool
extend_powerset_dimensions_by_embedding_and_projection() {
  Variable x(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(x == 1);

  C_Polyhedron ph2(1);
  ph2.add_constraint(x <= 2);
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);

  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  dimension_type m = 2;

  ps.add_space_dimensions_and_embed(m);
  bool ok = (ps.space_dimension() == 3 && ps.affine_dimension() == 3);

  ps.add_space_dimensions_and_project(m);
  bool ok1 = (ps.space_dimension() == 5 && ps.affine_dimension() == 3);

  ps.remove_higher_space_dimensions(4);
  bool ok2 = (ps.space_dimension() == 4 && ps.affine_dimension() == 3);

  Pointset_Powerset<Rational_Box> psb(7, EMPTY);
  Rational_Box b(7);
  b.add_constraint(x >= 1);
  b.add_constraint(x <= 0);
  psb.add_disjunct(b);
  bool ok3 = (psb.space_dimension() == 7 && psb.affine_dimension() == 0);

  Pointset_Powerset<Grid> psg(7, EMPTY);
  Grid g(7);
  g.add_congruence((x %= 0) / 2);
  g.add_congruence((x %= 1) / 2);
  psg.add_disjunct(g);
  bool ok4 = (psg.space_dimension() == 7 && psg.affine_dimension() == 0);

  return ok && ok1 && ok2 && ok3 && ok4 && ps.OK();
}

// Powerset of C polyhedra: remove_higher_space_dimensions().
/*!
 * @verifies PPL-SPEC-001420
 * @verifies PPL-SPEC-001421
 */
bool
repeat_powerset_embedding_and_projection_dimension_checks() {
  Variable x(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(x == 1);

  C_Polyhedron ph2(1);
  ph2.add_constraint(x <= 2);
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);

  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  dimension_type m = 2;

  ps.add_space_dimensions_and_embed(m);
  bool ok = (ps.space_dimension() == 3 && ps.affine_dimension() == 3);

  ps.add_space_dimensions_and_project(m);
  bool ok1 = (ps.space_dimension() == 5 && ps.affine_dimension() == 3);

  ps.remove_higher_space_dimensions(4);
  bool ok2 = (ps.space_dimension() == 4 && ps.affine_dimension() == 3);

  Pointset_Powerset<Rational_Box> psb(7, EMPTY);
  Rational_Box b(7);
  b.add_constraint(x >= 1);
  b.add_constraint(x <= 0);
  psb.add_disjunct(b);
  bool ok3 = (psb.space_dimension() == 7 && psb.affine_dimension() == 0);

  Pointset_Powerset<Grid> psg(7, EMPTY);
  Grid g(7);
  g.add_congruence((x %= 0) / 2);
  g.add_congruence((x %= 1) / 2);
  psg.add_disjunct(g);
  bool ok4 = (psg.space_dimension() == 7 && psg.affine_dimension() == 0);

  return ok && ok1 && ok2 && ok3 && ok4 && ps.OK();
}

// Powerset of C polyhedra: remove_space_dimensions().
/*!
 * @verifies PPL-SPEC-001421
 */
bool
remove_selected_powerset_coordinates() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  C_Polyhedron ph1(4);
  ph1.add_constraint(x == 1);
  ph1.add_constraint(z == 1);

  C_Polyhedron ph2(4);
  ph2.add_constraint(x <= 2);
  ph2.add_constraint(z == 1);
  Pointset_Powerset<C_Polyhedron> ps(4, EMPTY);

  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  Variables_Set to_be_removed;
  to_be_removed.insert(y);
  to_be_removed.insert(w);

  ps.remove_space_dimensions(to_be_removed);
  bool ok = (ps.space_dimension() == 2 && ps.affine_dimension() == 1);

  return ok && ps.OK();
}

// Powerset of C polyhedra: expand_space_dimension().
/*!
 * @verifies PPL-SPEC-001422
 */
bool
expand_powerset_coordinate_and_affine_dimension() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  C_Polyhedron ph1(4);
  ph1.add_constraint(x == 1);
  ph1.add_constraint(z == 1);

  C_Polyhedron ph2(4);
  ph2.add_constraint(x <= 2);
  ph2.add_constraint(z == 1);
  Pointset_Powerset<C_Polyhedron> ps(4, EMPTY);

  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  ps.expand_space_dimension(y, 2);
  bool ok = (ps.space_dimension() == 6 && ps.affine_dimension() == 5);

  return ok && ps.OK();
}

// Powerset of C polyhedra: fold_space_dimensions().
/*!
 * @verifies PPL-SPEC-001422
 */
bool
fold_powerset_coordinates_and_affine_dimension() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  C_Polyhedron ph1(4);
  ph1.add_constraint(x == 1);
  ph1.add_constraint(z == 1);

  C_Polyhedron ph2(4);
  ph2.add_constraint(x <= 2);
  ph2.add_constraint(z == 1);
  Pointset_Powerset<C_Polyhedron> ps(4, EMPTY);

  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  Variables_Set to_be_folded;
  to_be_folded.insert(y);
  to_be_folded.insert(w);

  ps.fold_space_dimensions(to_be_folded, z);
  bool ok = (ps.space_dimension() == 2 && ps.affine_dimension() == 2);

  return ok && ps.OK();
}


/* @verifies PPL-SPEC-001420
   @verifies PPL-SPEC-001421
   @verifies PPL-SPEC-001422 */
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

/* @verifies PPL-SPEC-001420
   @verifies PPL-SPEC-001421
   @verifies PPL-SPEC-001422 */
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

/* @verifies PPL-SPEC-001420
   @verifies PPL-SPEC-001421
   @verifies PPL-SPEC-001422 */
template <typename PH>
bool disjunctive_single_axis_cylinders() {
  const Variable A(0), B(1), C(2);
  const Pointset_Powerset<PH> input = literal_cylinder_fibers<PH>();
  Pointset_Powerset<PH> result(input);
  result.unconstrain(A);
  if (result != literal_forgotten_fibers<PH>(false, false)
      || result.constrains(A) || !result.constrains(B) || !result.constrains(C)) return false;
  result.unconstrain(A);
  return result == literal_forgotten_fibers<PH>(false, false)
    && input == literal_cylinder_fibers<PH>() && result.OK() && input.OK();
}
/*!
  \brief Check powerset single axis cylinders keep disjunctive fibers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001420
  @verifies PPL-SPEC-001421
  @verifies PPL-SPEC-001422
*/
bool powerset_single_axis_cylinders_keep_disjunctive_fibers() {
  return disjunctive_single_axis_cylinders<C_Polyhedron>()
    && disjunctive_single_axis_cylinders<NNC_Polyhedron>();
}
/* @verifies PPL-SPEC-001420
   @verifies PPL-SPEC-001421
   @verifies PPL-SPEC-001422 */
template <typename PH>
bool disjunctive_multi_axis_cylinders() {
  const Variable A(0), B(1), C(2);
  const Pointset_Powerset<PH> input = literal_cylinder_fibers<PH>();
  Variables_Set release;
  release.insert(A); release.insert(B);
  Pointset_Powerset<PH> result(input);
  result.unconstrain(release);
  if (result != literal_forgotten_fibers<PH>(true, false)
      || result.constrains(A) || result.constrains(B) || !result.constrains(C)) return false;
  release.insert(C);
  result.unconstrain(release);
  return result == Pointset_Powerset<PH>(3, UNIVERSE)
    && !result.constrains(A) && !result.constrains(C)
    && input == literal_cylinder_fibers<PH>() && result.OK();
}
/*!
  \brief Check powerset multi axis cylinders and reduction merge visible
  fibers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001420
  @verifies PPL-SPEC-001421
  @verifies PPL-SPEC-001422
*/
bool powerset_multi_axis_cylinders_and_reduction_merge_visible_fibers() {
  return disjunctive_multi_axis_cylinders<C_Polyhedron>()
    && disjunctive_multi_axis_cylinders<NNC_Polyhedron>();
}
/* @verifies PPL-SPEC-001420
   @verifies PPL-SPEC-001421
   @verifies PPL-SPEC-001422 */
template <typename PH>
bool disjunctive_literal_maps() {
  const Variable A(0), B(1), C(2);
  const Pointset_Powerset<PH> input = literal_cylinder_fibers<PH>();
  Partial_Function rotate;
  rotate.insert(0, 2); rotate.insert(1, 0); rotate.insert(2, 1);
  Pointset_Powerset<PH> rotated(input);
  rotated.map_space_dimensions(rotate);
  PH first(3), second(3);
  first.add_constraint(C == A + 1); first.add_constraint(A >= 0);
  first.add_constraint(A <= 2); first.add_constraint(B == 4);
  second.add_constraint(C == A - 2); second.add_constraint(A >= -3);
  second.add_constraint(A <= -1); second.add_constraint(B == -5);
  Pointset_Powerset<PH> expected(3, EMPTY);
  expected.add_disjunct(first); expected.add_disjunct(second);
  if (rotated != expected) return false;
  Partial_Function select;
  select.insert(0, 1); select.insert(2, 0);
  Pointset_Powerset<PH> projected(input);
  projected.map_space_dimensions(select);
  PH left(2), right(2);
  left.add_constraint(A == 4); left.add_constraint(B >= 1); left.add_constraint(B <= 3);
  right.add_constraint(A == -5); right.add_constraint(B >= -5); right.add_constraint(B <= -3);
  Pointset_Powerset<PH> expected_projection(2, EMPTY);
  expected_projection.add_disjunct(left); expected_projection.add_disjunct(right);
  return projected == expected_projection && projected.space_dimension() == 2
    && input == literal_cylinder_fibers<PH>() && projected.OK() && rotated.OK();
}
/*!
  \brief Check powerset full permutations and partial maps have literal
  images.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001420
  @verifies PPL-SPEC-001421
  @verifies PPL-SPEC-001422
*/
bool powerset_full_permutations_and_partial_maps_have_literal_images() {
  return disjunctive_literal_maps<C_Polyhedron>()
    && disjunctive_literal_maps<NNC_Polyhedron>();
}
/* @verifies PPL-SPEC-001420
   @verifies PPL-SPEC-001421
   @verifies PPL-SPEC-001422 */
template <typename PH>
bool disjunctive_degenerate_cylinders() {
  const Variable A(0), C(2);
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    Pointset_Powerset<PH> x(3, kind);
    x.unconstrain(A);
    Variables_Set selected; selected.insert(A); selected.insert(C);
    x.unconstrain(selected);
    Partial_Function map; map.insert(0, 1); map.insert(2, 0);
    x.map_space_dimensions(map);
    if (x != Pointset_Powerset<PH>(2, kind) || x.space_dimension() != 2) return false;
    Partial_Function drop;
    x.map_space_dimensions(drop);
    if (x != Pointset_Powerset<PH>(0, kind) || x.space_dimension() != 0) return false;
    x.unconstrain(Variables_Set());
    if (!x.OK()) return false;
  }
  return true;
}
/*!
  \brief Check powerset empty and zero dimensional cylinders and maps.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001420
  @verifies PPL-SPEC-001421
  @verifies PPL-SPEC-001422
*/
bool powerset_empty_and_zero_dimensional_cylinders_and_maps() {
  return disjunctive_degenerate_cylinders<C_Polyhedron>()
    && disjunctive_degenerate_cylinders<NNC_Polyhedron>();
}


/*!
  @verifies PPL-SPEC-001399
  @verifies PPL-SPEC-001422
*/
template <typename Shape>
bool folded_reduced_universes(bool reduce_first) {
  const Variable x(0), y(1);
  Shape p(2, UNIVERSE), q(2, UNIVERSE);
  p.add_constraint(x >= 0); p.add_constraint(y <= 0);
  q.add_constraint(x <= -1); q.add_constraint(y >= 1);
  Pointset_Powerset<Shape> value(2, EMPTY);
  value.add_disjunct(p); value.add_disjunct(q);
  if (reduce_first) value.omega_reduce();
  value.fold_space_dimensions(Variables_Set(y), x);
  return value.space_dimension() == 1 && value.is_universe() && value.OK();
}

/*! @verifies PPL-SPEC-001422
    @verifies PPL-SPEC-001399 */
bool folded_disjuncts_invalidate_reduction() {
  for (bool reduced : {false, true}) {
    if (!folded_reduced_universes<C_Polyhedron>(reduced)
        || !folded_reduced_universes<NNC_Polyhedron>(reduced)
        || !folded_reduced_universes<BD_Shape<mpq_class>>(reduced)
        || !folded_reduced_universes<Octagonal_Shape<mpq_class>>(reduced)
        || !folded_reduced_universes<Rational_Box>(reduced)) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001422 */
bool folding_empty_and_invalid_coordinate_sets() {
  const Variable x(0), y(1), outside(2);
  Pointset_Powerset<C_Polyhedron> universe(2, UNIVERSE);
  universe.fold_space_dimensions(Variables_Set(), x);
  if (universe.space_dimension() != 2 || !universe.is_universe()) return false;
  Pointset_Powerset<C_Polyhedron> empty(2, EMPTY);
  empty.fold_space_dimensions(Variables_Set(y), x);
  if (empty.space_dimension() != 1 || !empty.is_empty()) return false;
  return true;
}

/*! @verifies PPL-SPEC-001422 */
bool invalid_fold_coordinates_are_rejected() {
  const Variable x(0), outside(2);
  unsigned rejected = 0;
  for (unsigned which = 0; which < 3; ++which) {
    Pointset_Powerset<C_Polyhedron> value(2, UNIVERSE);
    try {
      if (which == 0) value.fold_space_dimensions(Variables_Set(), outside);
      else if (which == 1) value.fold_space_dimensions(Variables_Set(x), x);
      else value.fold_space_dimensions(Variables_Set(outside), x);
    }
    catch (const std::invalid_argument&) { ++rejected; }
  }
  return rejected == 3;
}

} // namespace

BEGIN_MAIN
  DO_TEST(extend_powerset_dimensions_by_embedding_and_projection);
  DO_TEST(repeat_powerset_embedding_and_projection_dimension_checks);
  DO_TEST(remove_selected_powerset_coordinates);
  DO_TEST(expand_powerset_coordinate_and_affine_dimension);
  DO_TEST(fold_powerset_coordinates_and_affine_dimension);
  DO_TEST(powerset_single_axis_cylinders_keep_disjunctive_fibers);
  DO_TEST(powerset_multi_axis_cylinders_and_reduction_merge_visible_fibers);
  DO_TEST(powerset_full_permutations_and_partial_maps_have_literal_images);
  DO_TEST(powerset_empty_and_zero_dimensional_cylinders_and_maps);
  DO_TEST(folded_disjuncts_invalidate_reduction);
  DO_TEST(folding_empty_and_invalid_coordinate_sets);
  DO_TEST(invalid_fold_coordinates_are_rejected);
END_MAIN
