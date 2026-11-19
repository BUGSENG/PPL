/* Independent checks of the rational reference used by tests.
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
#include "rationalreference.hh"

namespace {
/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001332
   @verifies PPL-SPEC-001333
   @verifies PPL-SPEC-001356
   @verifies PPL-SPEC-001357 */
using Reference = Rational_Reference::Polyhedron;

/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001332
   @verifies PPL-SPEC-001333
   @verifies PPL-SPEC-001356
   @verifies PPL-SPEC-001357 */
bool strict_projection_and_coordinate_renaming() {
  const Variable A(0), B(1), C(2);
  Reference relation(3);
  relation.add_constraint(A > 0);
  relation.add_constraint(A < 1);
  relation.add_constraint(B == 2 * A);
  relation.add_constraint(C == 7);
  relation.remove_space_dimensions(Variables_Set(A));
  Reference expected(2);
  expected.add_constraint(A > 0);
  expected.add_constraint(A < 2);
  expected.add_constraint(B == 7);
  if (relation != expected || !relation.OK()) return false;
  const auto range = relation.range(A);
  return !range.empty && range.axis.lower == 0 && range.axis.upper == 2
    && range.axis.lower_open && range.axis.upper_open;
}

/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001332
   @verifies PPL-SPEC-001333
   @verifies PPL-SPEC-001356
   @verifies PPL-SPEC-001357 */
bool infeasible_constants_and_zero_extended_points() {
  Reference universe(0), bottom(0, EMPTY);
  if (universe.is_empty() || !bottom.is_empty() || universe == bottom
      || !universe.contains(bottom) || bottom.contains(universe)) return false;
  const Variable A(0);
  Reference interval(1);
  interval.add_constraint(A >= 0);
  interval.add_constraint(A <= 1);
  if (!interval.relation_with(point()).implies(Poly_Gen_Relation::subsumes()))
    return false;
  interval.add_constraint(A < 0);
  return interval.is_empty();
}

/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001332
   @verifies PPL-SPEC-001333
   @verifies PPL-SPEC-001356
   @verifies PPL-SPEC-001357 */
bool native_large_and_fractional_records_keep_their_mathematical_values() {
  Reference input(2);
  input.add_halfspace({{1, -1}, mpq_class(mpz_class(1) << 30), false});
  input.add_halfspace({{-1, 1}, -mpq_class(mpz_class(1) << 30), false});
  input.add_halfspace({{0, 1}, mpq_class(1, 16), false});
  input.add_halfspace({{0, -1}, mpq_class(-1, 16), false});
  const auto native = input.bd_shape<mpq_class>();
  const Reference observed(native);
  return observed == input && observed.box() == input.box() && native.OK();
}

/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001332
   @verifies PPL-SPEC-001333
   @verifies PPL-SPEC-001356
   @verifies PPL-SPEC-001357 */
bool rational_reference_matches_independent_literal_polyhedra() {
  const Variable A(0), B(1);
  for (bool strict : {false, true}) {
    Constraint_System rows;
    rows.insert(A >= 0);
    rows.insert(strict ? A < 2 : A <= 2);
    rows.insert(B == A + 1);
    Reference reference(rows);
    NNC_Polyhedron native(rows);
    for (const Constraint& query : {A >= 0, A < 2, A == 0, B > 4}) {
      if (reference.relation_with(query) != native.relation_with(query))
        return false;
    }
    reference.remove_space_dimensions(Variables_Set(A));
    native.remove_space_dimensions(Variables_Set(A));
    if (reference != Reference(native)) return false;
  }
  return true;
}
/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001332
   @verifies PPL-SPEC-001333
   @verifies PPL-SPEC-001356
   @verifies PPL-SPEC-001357 */
bool generator_references_match_literal_closed_and_open_hulls() {
  const Variable A(0), B(1), C(2);
  Generator_System vertices;
  vertices.set_space_dimension(3);
  vertices.insert(point());
  vertices.insert(point(2 * A + B, 2));
  vertices.insert(point(A + 2 * B, 2));
  vertices.insert(line(C));
  Reference expected(3);
  expected.add_constraint(2 * A - B >= 0);
  expected.add_constraint(2 * B - A >= 0);
  expected.add_constraint(2 * A + 2 * B <= 3);
  if (Reference(vertices) != expected) return false;
  Generator_System half_open;
  half_open.insert(point());
  half_open.insert(closure_point(A));
  Reference interval(1);
  interval.add_constraint(A >= 0);
  interval.add_constraint(A < 1);
  return Reference(half_open) == interval;
}
/* @verifies PPL-SPEC-001316
   @verifies PPL-SPEC-001319
   @verifies PPL-SPEC-001320
   @verifies PPL-SPEC-001332
   @verifies PPL-SPEC-001333
   @verifies PPL-SPEC-001356
   @verifies PPL-SPEC-001357 */
bool generator_point_membership_and_zero_dimensional_native_hulls() {
  const Variable A(0);
  Generator_System vertices;
  vertices.insert(point());
  vertices.insert(closure_point(A));
  const Reference half_open(vertices);
  if (!half_open.relation_with(point(A, 2))
        .implies(Poly_Gen_Relation::subsumes())
      || half_open.relation_with(point(A))
        .implies(Poly_Gen_Relation::subsumes())) return false;
  Generator_System none;
  const Reference bottom(none);
  if (!bottom.bd_shape<mpq_class>().is_empty()
      || !bottom.octagonal_shape<mpq_class>().is_empty()) return false;
  none.insert(point());
  const Reference origin(none);
  return !origin.bd_shape<mpq_class>().is_empty()
    && !origin.octagonal_shape<mpq_class>().is_empty()
    && origin.bd_shape<mpq_class>().space_dimension() == 0;
}
} // namespace
BEGIN_MAIN
DO_TEST(generator_point_membership_and_zero_dimensional_native_hulls);
DO_TEST(generator_references_match_literal_closed_and_open_hulls);
DO_TEST(strict_projection_and_coordinate_renaming);
DO_TEST(infeasible_constants_and_zero_extended_points);
DO_TEST(native_large_and_fractional_records_keep_their_mathematical_values);
DO_TEST(rational_reference_matches_independent_literal_polyhedra);
END_MAIN
