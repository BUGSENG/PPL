/* Test Pointset_Powerset<PH>::equals(),
        Pointset_Powerset<PH>::geometrically_equals().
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
#include <vector>

namespace {

// geometrically_equals().
/*!
 * @verifies PPL-SPEC-001403
 */
bool
contradictory_box_disjunct_equals_empty_union() {
  Variable x(0);
  Pointset_Powerset<TBox> pps_box(1);
  Constraint_System cs;
  cs.insert(x >= 5);
  cs.insert(x <= 3);
  pps_box.add_constraints(cs);

  Pointset_Powerset<TBox> pps_box1(1, EMPTY);

  // pps_box.ascii_dump();
  // pps_box1.ascii_dump();

  bool ok = pps_box.geometrically_equals(pps_box1);
  bool ok1 = pps_box.geometrically_equals(pps_box1);

  return ok && ok1;
}

// geometrically_equals().
/*!
 * @verifies PPL-SPEC-001403
 */
bool
redundant_box_bounds_preserve_geometric_equality() {
  Variable x(0);
  Pointset_Powerset<TBox> pps_box(1);
  Constraint_System cs;
  cs.insert(x >= 5);
  cs.insert(x >= 8);
  pps_box.add_constraints(cs);

  Pointset_Powerset<TBox> pps_box1(1);
  cs.clear();
  cs.insert(x >= 8);
  pps_box1.add_constraints(cs);

  // pps_box.ascii_dump();
  // pps_box1.ascii_dump();

  bool ok = pps_box.geometrically_equals(pps_box1);
  bool ok1 = pps_box.geometrically_equals(pps_box1);

  return ok && ok1;
}


// Each union below has an elementary literal set oracle. Reduction/warming
// may change a decomposition, but cannot fill a gap in the represented union.
/*!
  @verifies PPL-SPEC-001403
*/
template <typename D>
Pointset_Powerset<D>
geometric_union(const std::vector<Constraint_System>& pieces) {
  Pointset_Powerset<D> value(2, EMPTY);
  for (const auto& cs : pieces) {
    D piece(2, UNIVERSE);
    piece.add_constraints(cs);
    value.add_disjunct(piece);
  }
  return value;
}

/*!
  @verifies PPL-SPEC-001403
*/
Constraint_System
geometric_rectangle(int lo, int hi, int bottom, int top) {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(A >= lo);
  cs.insert(A <= hi);
  cs.insert(B >= bottom);
  cs.insert(B <= top);
  return cs;
}

/*!
  @verifies PPL-SPEC-001403
*/
template <typename D>
bool
geometric_union_answers(const Pointset_Powerset<D>& left,
                        const Pointset_Powerset<D>& right, bool left_covers,
                        bool right_covers) {
  for (unsigned warm = 0; warm != 4; ++warm) {
    Pointset_Powerset<D> x(left), y(right);
    if (warm & 1U)
      x.omega_reduce();
    if (warm & 2U)
      y.omega_reduce();
    if (x.geometrically_covers(y) != left_covers ||
        y.geometrically_covers(x) != right_covers ||
        x.geometrically_equals(y) != (left_covers && right_covers) ||
        y.geometrically_equals(x) != (left_covers && right_covers) ||
        !x.OK() || !y.OK() || x.space_dimension() != 2 ||
        y.space_dimension() != 2)
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001403
*/
template <typename D>
bool
closed_union_geometry(unsigned family) {
  const Variable A(0), B(1);
  const Constraint_System whole = geometric_rectangle(-2, 2, -1, 3);
  std::vector<Constraint_System> x, y;
  bool xc = true, yc = true;
  switch (family) {
  case 0:
    x = {whole};
    y = {geometric_rectangle(-2, 0, -1, 3), geometric_rectangle(0, 2, -1, 3)};
    break;
  case 1:
    x = {geometric_rectangle(-2, 0, -1, 3)};
    y = {whole};
    xc = false;
    break;
  case 2:
    x = {geometric_rectangle(-1, 1, -2, 2),
         geometric_rectangle(-2, 2, -1, 1)};
    y = {geometric_rectangle(-2, 2, -2, 2)};
    xc = false;
    break;
  case 3:
    x = {geometric_rectangle(-2, 0, 1, 1), geometric_rectangle(0, 3, 1, 1)};
    y = {geometric_rectangle(-2, 3, 1, 1)};
    break;
  case 4:
    x = {geometric_rectangle(-2, -1, 1, 1), geometric_rectangle(1, 3, 1, 1)};
    y = {geometric_rectangle(-2, 3, 1, 1)};
    xc = false;
    break;
  case 5: {
    Constraint_System a, b;
    a.insert(A == 0);
    b.insert(B == 0);
    x = {a, b};
    y = {Constraint_System()};
    xc = false;
    break;
  }
  case 6: {
    Constraint_System a, b;
    a.insert(A >= 1);
    b.insert(A <= 1);
    x = {a, b};
    y = {Constraint_System()};
    break;
  }
  case 7:
    x = {geometric_rectangle(0, 0, -1, 2), geometric_rectangle(2, 2, -1, 2)};
    y = {geometric_rectangle(0, 2, -1, 2)};
    xc = false;
    break;
  default:
    return false;
  }
  return geometric_union_answers(geometric_union<D>(x), geometric_union<D>(y),
                                 xc, yc);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
closed_geometry_family(unsigned family) {
  return closed_union_geometry<BD_Shape<mpq_class>>(family) &&
         closed_union_geometry<Rational_Box>(family) &&
         closed_union_geometry<NNC_Polyhedron>(family);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
closed_rectangular_partitions_cover_same_box() {
  return closed_geometry_family(0);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
proper_rectangular_subunions_fail_mutual_coverage() {
  return closed_geometry_family(1);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
overlapping_strips_preserve_corner_holes() {
  return closed_geometry_family(2);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
closed_interval_seams_cover_literal_segment() {
  return closed_geometry_family(3);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
separated_intervals_preserve_middle_gap() {
  return closed_geometry_family(4);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
orthogonal_lines_do_not_fill_affine_hull() {
  return closed_geometry_family(5);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
complementary_closed_halfplanes_cover_universe() {
  return closed_geometry_family(6);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
separated_thin_faces_do_not_fill_their_hull() {
  return closed_geometry_family(7);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
open_halfplanes_preserve_missing_boundary() {
  const Variable A(0);
  Constraint_System a, b;
  a.insert(A < 1);
  b.insert(A > 1);
  const auto x = geometric_union<NNC_Polyhedron>({a, b});
  const auto y = geometric_union<NNC_Polyhedron>({Constraint_System()});
  return geometric_union_answers(x, y, false, true);
}

/*!
  @verifies PPL-SPEC-001403
*/
Grid
geometric_lattice_piece(int residue, int modulus, int scale) {
  const Variable A(0), B(1);
  Grid g(2, UNIVERSE);
  g.add_congruence((scale* A %= residue) / modulus);
  g.add_constraint(B == 0);
  return g;
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
lattice_union_geometry(int kind) {
  Pointset_Powerset<Grid> x(2, EMPTY), y(2, EMPTY);
  if (kind == 0) {
    x.add_disjunct(geometric_lattice_piece(0, 2, 1));
    x.add_disjunct(geometric_lattice_piece(1, 2, 1));
    y.add_disjunct(geometric_lattice_piece(0, 1, 1));
  } else if (kind == 1) {
    x.add_disjunct(geometric_lattice_piece(0, 3, 1));
    x.add_disjunct(geometric_lattice_piece(1, 3, 1));
    y.add_disjunct(geometric_lattice_piece(0, 1, 1));
  } else {
    x.add_disjunct(geometric_lattice_piece(0, 2, 2));
    x.add_disjunct(geometric_lattice_piece(1, 2, 2));
    y.add_disjunct(geometric_lattice_piece(0, 1, 2));
  }
  // Residues0,1 exhaust parity; modulo3 the residue2 is genuinely absent.
  return geometric_union_answers(x, y, kind != 1, true);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
parity_cosets_cover_the_integer_lattice() {
  return lattice_union_geometry(0);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
incomplete_cosets_preserve_missing_modular_residue() {
  return lattice_union_geometry(1);
}

/*!
  @verifies PPL-SPEC-001403
*/
bool
rational_cosets_cover_the_half_integer_lattice() {
  return lattice_union_geometry(2);
}

} // namespace

BEGIN_MAIN
  DO_TEST(contradictory_box_disjunct_equals_empty_union);
  DO_TEST(redundant_box_bounds_preserve_geometric_equality);
  DO_TEST(closed_rectangular_partitions_cover_same_box);
  DO_TEST(proper_rectangular_subunions_fail_mutual_coverage);
  DO_TEST(overlapping_strips_preserve_corner_holes);
  DO_TEST(closed_interval_seams_cover_literal_segment);
  DO_TEST(separated_intervals_preserve_middle_gap);
  DO_TEST(orthogonal_lines_do_not_fill_affine_hull);
  DO_TEST(complementary_closed_halfplanes_cover_universe);
  DO_TEST(separated_thin_faces_do_not_fill_their_hull);
  DO_TEST(open_halfplanes_preserve_missing_boundary);
  DO_TEST(parity_cosets_cover_the_integer_lattice);
  DO_TEST(incomplete_cosets_preserve_missing_modular_residue);
  DO_TEST(rational_cosets_cover_the_half_integer_lattice);
END_MAIN
