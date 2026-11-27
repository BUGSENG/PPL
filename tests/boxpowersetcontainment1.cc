/* Test exact containment in finite unions of rational boxes.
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

/* @verifies PPL-SPEC-001403 */
using Boxes = Pointset_Powerset<Rational_Box>;

/* @verifies PPL-SPEC-001403 */
bool
unchanged_query(const Rational_Box& query, const Boxes& cover,
                bool expected) {
  const Rational_Box saved_query(query);
  const Boxes saved_cover(cover);
  const bool actual = check_containment(query, cover);
  return actual == expected && query == saved_query && cover == saved_cover &&
         query.OK() && cover.OK();
}

/*!
  \brief Check scalar unions respect empty and nonempty queries.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001403
*/
bool
scalar_unions_respect_empty_and_nonempty_queries() {
  const Rational_Box scalar(0), empty_scalar(0, EMPTY);
  const Boxes empty_union(0, EMPTY);
  Boxes universe(0, EMPTY);
  universe.add_disjunct(scalar);
  return unchanged_query(scalar, empty_union, false) &&
         unchanged_query(empty_scalar, empty_union, true) &&
         unchanged_query(empty_scalar, universe, true) &&
         unchanged_query(scalar, universe, true);
}

/*!
  \brief Check touching rational intervals cover without a single containing
  disjunct.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001403
*/
bool
touching_rational_intervals_cover_without_a_single_containing_disjunct() {
  const Variable A(0);
  Rational_Box query(1);
  query.add_constraint(3 * A >= -2);
  query.add_constraint(3 * A <= 5);
  Rational_Box left(query), right(query);
  left.add_constraint(2 * A <= 1);
  right.add_constraint(2 * A >= 1);
  Boxes cover(1, EMPTY);
  cover.add_disjunct(left);
  cover.add_disjunct(right);
  return !left.contains(query) && !right.contains(query) &&
         unchanged_query(query, cover, true);
}

/*!
  \brief Check a rational gap cannot be filled by the box hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001403
*/
bool
a_rational_gap_cannot_be_filled_by_the_box_hull() {
  const Variable A(0);
  Rational_Box query(1);
  query.add_constraint(A >= -1);
  query.add_constraint(A <= 2);
  Rational_Box left(query), right(query), witness(1);
  left.add_constraint(3 * A <= 1);
  right.add_constraint(3 * A >= 2);
  witness.add_constraint(2 * A == 1);
  Boxes gap(1, EMPTY);
  gap.add_disjunct(left);
  gap.add_disjunct(right);
  return query.contains(witness) && left.is_disjoint_from(witness) &&
         right.is_disjoint_from(witness) &&
         unchanged_query(query, gap, false) &&
         unchanged_query(witness, gap, false) &&
         unchanged_query(left, gap, true);
}

/*!
  \brief Check four rectangles cover the square including all seams.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001403
*/
bool
four_rectangles_cover_the_square_including_all_seams() {
  const Variable A(0), B(1);
  Rational_Box square(2);
  square.add_constraint(A >= -1);
  square.add_constraint(A <= 2);
  square.add_constraint(B >= -2);
  square.add_constraint(B <= 1);
  Boxes cover(2, EMPTY);
  for (unsigned quadrant = 0; quadrant != 4; ++quadrant) {
    Rational_Box piece(square);
    if ((quadrant & 1U) == 0) {
      piece.add_constraint(2 * A <= 1);
    } else {
      piece.add_constraint(2 * A >= 1);
    }
    if ((quadrant & 2U) == 0) {
      piece.add_constraint(2 * B <= -1);
    } else {
      piece.add_constraint(2 * B >= -1);
    }
    if (piece.contains(square)) {
      return false;
    }
    cover.add_disjunct(piece);
  }
  Rational_Box seam(2);
  seam.add_constraint(2 * A == 1);
  seam.add_constraint(B >= -2);
  seam.add_constraint(B <= 1);
  return unchanged_query(square, cover, true) &&
         unchanged_query(seam, cover, true);
}

/*!
  \brief Check diagonal pieces do not cover the off diagonal rectangles.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001403
*/
bool
diagonal_pieces_do_not_cover_the_off_diagonal_rectangles() {
  const Variable A(0), B(1);
  Rational_Box square(2);
  square.add_constraint(A >= 0);
  square.add_constraint(A <= 2);
  square.add_constraint(B >= 0);
  square.add_constraint(B <= 2);
  Rational_Box lower(square), upper(square), missing(2), seam(2);
  lower.add_constraint(A <= 1);
  lower.add_constraint(B <= 1);
  upper.add_constraint(A >= 1);
  upper.add_constraint(B >= 1);
  missing.add_constraint(2 * A == 1);
  missing.add_constraint(2 * B == 3);
  seam.add_constraint(A == 1);
  seam.add_constraint(B == 1);
  Boxes diagonal(2, EMPTY);
  diagonal.add_disjunct(lower);
  diagonal.add_disjunct(upper);
  return square.contains(missing) && lower.is_disjoint_from(missing) &&
         upper.is_disjoint_from(missing) &&
         unchanged_query(square, diagonal, false) &&
         unchanged_query(missing, diagonal, false) &&
         unchanged_query(seam, diagonal, true);
}

/*!
  \brief Check free coordinate cylinders and hashes preserve geometric
  queries.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001403
*/
bool
free_coordinate_cylinders_and_hashes_preserve_geometric_queries() {
  const Variable A(0), B(1), C(2);
  Rational_Box cylinder(3);
  cylinder.add_constraint(2 * A >= -1);
  cylinder.add_constraint(2 * A <= 3);
  cylinder.add_constraint(3 * C == -2);
  Rational_Box left(cylinder), right(cylinder);
  left.add_constraint(A <= 0);
  right.add_constraint(A >= 0);
  Boxes partition(3, EMPTY), whole(3, EMPTY);
  partition.add_disjunct(left);
  partition.add_disjunct(right);
  whole.add_disjunct(cylinder);
  // A different partition has equal geometry. A geometric hash must
  // agree; the test makes no claim that unequal sets have unequal hashes.
  if (!unchanged_query(cylinder, partition, true) ||
      partition.hash_code() != whole.hash_code()) {
    return false;
  }
  Rational_Box far_slice(cylinder);
  // The coordinate is free before refinement; any positive slice witnesses it.
#if PPL_COEFFICIENT_BITS != 0 && PPL_COEFFICIENT_BITS <= 16
  far_slice.add_constraint(B == 1);
#else
  far_slice.add_constraint(B == 1000001);
#endif
  const Boxes snapshot(partition);
  partition.add_constraint(B <= 0);
  return unchanged_query(far_slice, snapshot, true) &&
         unchanged_query(far_slice, partition, false) &&
         unchanged_query(cylinder, whole, true);
}

} // namespace

BEGIN_MAIN
DO_TEST(scalar_unions_respect_empty_and_nonempty_queries);
DO_TEST(
  touching_rational_intervals_cover_without_a_single_containing_disjunct);
DO_TEST(a_rational_gap_cannot_be_filled_by_the_box_hull);
DO_TEST(four_rectangles_cover_the_square_including_all_seams);
DO_TEST(diagonal_pieces_do_not_cover_the_off_diagonal_rectangles);
DO_TEST(free_coordinate_cylinders_and_hashes_preserve_geometric_queries);
END_MAIN
