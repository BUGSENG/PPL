/* Test Polyhedron::upper_bound_assign().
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
#include <sstream>

namespace {

/*!
 * @verifies PPL-SPEC-001342
 */
bool
hull_quadrant_with_exterior_vertices() {
  Variable x(0);
  Variable y(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(x));
  gs1.insert(ray(y));

  C_Polyhedron ph1(gs1);

  print_generators(ph1, "*** ph1 ***");

  Generator_System gs2;
  gs2.insert(point(-x + y));
  gs2.insert(point(x + y));
  gs2.insert(point(3*x));

  C_Polyhedron ph2(gs2);

  print_generators(ph2, "*** ph2 ***");

  C_Polyhedron computed_result = ph1;

  computed_result.upper_bound_assign(ph2);

  Generator_System gs_known_result;
  gs_known_result.insert(point());
  gs_known_result.insert(point(-x + y));
  gs_known_result.insert(ray(x));
  gs_known_result.insert(ray(y));

  C_Polyhedron known_result(gs_known_result);

  print_generators(computed_result, "*** ph1.upper_bound_assign(ph2) ***");

  return computed_result == known_result;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
hull_from_empty_recovers_diagonal_ray() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2, EMPTY);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(x + y));
  C_Polyhedron ph2(gs);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  C_Polyhedron computed_result1(ph1);

  computed_result1.upper_bound_assign(ph2);

  C_Polyhedron known_result(ph2);

  bool ok = (computed_result1 == known_result);

  print_generators(computed_result1,
                   "*** after upper_bound_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
hull_adjacent_squares_to_rectangle() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(x >= 0);
  ph1.add_constraint(y >= 0);
  ph1.add_constraint(x <= 2);
  ph1.add_constraint(y <= 2);

  C_Polyhedron ph2(2);
  ph2.add_constraint(y >= 2);
  ph2.add_constraint(y <= 4);
  ph2.add_constraint(x >= 0);
  ph2.add_constraint(x <= 2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.upper_bound_assign(ph2);

  print_generators(ph1, "*** after upper_bound_assign ***");

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point());
  known_result.add_generator(point(2*x));
  known_result.add_generator(point(4*y));
  known_result.add_generator(point(2*x + 4*y));

  bool ok = (ph1 == known_result);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
aux_hull_empty_and_self_alias_combinations(C_Polyhedron& ph1, const C_Polyhedron& ph2,
           // Note intentional call-by-value!
           C_Polyhedron known_result) {
  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.upper_bound_assign(ph2);

  print_generators(ph1, "*** after upper_bound_assign ***");

  return ph1 == known_result;
}

/*!
  \brief Check hull empty and self alias combinations.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
hull_empty_and_self_alias_combinations() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1_1(2);
  ph1_1.add_constraint(x >= 0);
  ph1_1.add_constraint(y >= 0);
  ph1_1.add_constraint(x <= 2);
  ph1_1.add_constraint(y <= 2);
  C_Polyhedron ph1_2(ph1_1);

  C_Polyhedron ph2_1(2);
  ph2_1.add_constraint(x+y <= 0);
  ph2_1.add_constraint(x+y >= 2);
  C_Polyhedron ph2_2(ph2_1);
  C_Polyhedron ph2_3(ph2_1);
  C_Polyhedron ph2_4(ph2_1);

  bool ok = aux_hull_empty_and_self_alias_combinations(ph1_1, ph2_1, ph1_1)
    && aux_hull_empty_and_self_alias_combinations(ph2_2, ph1_2, ph1_2)
    && aux_hull_empty_and_self_alias_combinations(ph2_3, ph2_4, ph2_3);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
hull_generator_cone_with_empty_is_unchanged() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point(A));
  ph1.add_generator(ray(A));
  ph1.add_generator(ray(B));
  C_Polyhedron ph2(2, EMPTY);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  ph1.upper_bound_assign(ph2);

  bool ok = (ph1 == known_result);

  print_generators(ph1,
                   "*** after ph1.upper_bound_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
zero_dimensional_universe_hull_is_idempotent() {
  C_Polyhedron ph1;
  C_Polyhedron ph2;

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  ph1.upper_bound_assign(ph2);

  bool ok = (ph1 == known_result);

  print_generators(ph1,
                   "*** after ph1.upper_bound_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
hull_cached_strip_with_vertical_ray_reaches_quadrant() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(A));
  gs1.insert(point(B));
  C_Polyhedron ph1(gs1);
  ph1.generators();
  ph1.constraints();

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(ray(B));
  C_Polyhedron ph2(gs2);

  print_constraints(ph1, "*** ph1 ***");
  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.upper_bound_assign(ph2);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);

  bool ok = (ph1 == known_result);

  print_generators(ph1,
                   "*** after ph1.upper_bound_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
hull_constraint_halfspace_with_empty_is_unchanged() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A - B >= 0);
  C_Polyhedron ph2(2, EMPTY);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  ph1.upper_bound_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.upper_bound_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
zero_dimensional_hull_preserves_universe() {
  C_Polyhedron ph1;
  C_Polyhedron ph2;

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  ph1.upper_bound_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.upper_bound_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
copied_pending_constraints_have_equal_hulls() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.generators();
  ph1.add_constraint(A == B);
  C_Polyhedron copy_ph1 = ph1;

  C_Polyhedron ph2(2);
  ph2.generators();
  ph2.add_constraint(A >= B + 1);
  C_Polyhedron copy_ph2 = ph2;

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.upper_bound_assign(ph2);
  copy_ph1.upper_bound_assign(copy_ph2);

  bool ok = (ph1 == copy_ph1);

  print_generators(ph1, "*** after upper_bound_assign ***");
  print_generators(copy_ph1,
                    "*** after upper_bound_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
copied_pending_generators_have_equal_hulls() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point());
  ph1.constraints();
  ph1.add_generator(line(A + B));
  C_Polyhedron copy_ph1 = ph1;

  C_Polyhedron ph2(2, EMPTY);
  ph2.add_generator(point());
  ph2.constraints();
  ph2.add_generator(ray(A));
  ph2.add_generator(ray(B));

  C_Polyhedron copy_ph2 = ph2;

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.upper_bound_assign(ph2);
  copy_ph1.upper_bound_assign(copy_ph2);

  bool ok = (ph1 == copy_ph1);

  print_generators(ph1, "*** after upper_bound_assign ***");
  print_generators(copy_ph1,
                    "*** after upper_bound_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
hull_containing_halfspace_absorbs_quadrant() {
  // Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron p(3);
  p.add_constraint(B >= 0);
  p.add_constraint(C >= 0);

  C_Polyhedron q(3);
  q.add_constraint(C >= 0);

  print_constraints(p, "*** p ***");
  print_constraints(q, "*** q ***");

  p.upper_bound_assign(q);

  bool ok = (p == q);

  print_constraints(p, "*** p.upper_bound_assign(q) ***");

  return ok;
}

template <typename PH>
bool
joins_preserve_stored_polyhedron(PH& receiver) {
  const auto dump = [](const PH& polyhedron) {
    std::ostringstream out;
    polyhedron.ascii_dump(out);
    return out.str();
  };
  const std::string before = dump(receiver);
  receiver.upper_bound_assign(receiver);
  if (dump(receiver) != before) {
    return false;
  }
  for (int i = 0; i < 2; ++i) {
    const PH copy(receiver);
    const std::string copy_before = dump(copy);
    receiver.upper_bound_assign(copy);
    if (dump(receiver) != before || dump(copy) != copy_before) {
      return false;
    }
  }
  return true;
}

template <typename PH>
bool
joins_with_matching_descriptions_preserve_hull_storage_aux() {
  const Variable A(0);
  Generator_System gs;
  gs.insert(point(0*A));
  gs.insert(point(4*A));
  PH from_generators(gs);
  PH interval(1);
  interval.add_constraint(A >= 0);
  interval.add_constraint(A <= 4);
  if (!joins_preserve_stored_polyhedron(from_generators)
      || !joins_preserve_stored_polyhedron(interval)
      || from_generators != interval) {
    return false;
  }

  // Pending constraints make the equal generator prefixes insufficient.
  (void) interval.minimized_generators();
  PH lower_half(interval);
  PH upper_half(interval);
  lower_half.add_constraint(A <= 1);
  upper_half.add_constraint(A >= 3);
  if (!joins_preserve_stored_polyhedron(lower_half)) {
    return false;
  }
  lower_half.upper_bound_assign(upper_half);
  if (lower_half != interval) {
    return false;
  }

  // Pending generators make the equal constraint prefixes insufficient.
  PH center(1);
  center.add_constraint(A >= 1);
  center.add_constraint(A <= 3);
  (void) center.minimized_generators();
  PH left(center);
  PH right(center);
  left.add_generator(point(0*A));
  right.add_generator(point(4*A));
  if (!joins_preserve_stored_polyhedron(left)) {
    return false;
  }
  left.upper_bound_assign(right);
  return left == interval;
}

/*! @verifies PPL-SPEC-001342 */
bool
joins_with_matching_descriptions_preserve_hull_storage() {
  return joins_with_matching_descriptions_preserve_hull_storage_aux<C_Polyhedron>()
    && joins_with_matching_descriptions_preserve_hull_storage_aux<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(hull_quadrant_with_exterior_vertices);
  DO_TEST(hull_from_empty_recovers_diagonal_ray);
  DO_TEST(hull_adjacent_squares_to_rectangle);
  DO_TEST(hull_empty_and_self_alias_combinations);
  DO_TEST(hull_generator_cone_with_empty_is_unchanged);
  DO_TEST(zero_dimensional_universe_hull_is_idempotent);
  DO_TEST(hull_cached_strip_with_vertical_ray_reaches_quadrant);
  DO_TEST(hull_constraint_halfspace_with_empty_is_unchanged);
  DO_TEST(zero_dimensional_hull_preserves_universe);
  DO_TEST(copied_pending_constraints_have_equal_hulls);
  DO_TEST(copied_pending_generators_have_equal_hulls);
  DO_TEST(hull_containing_halfspace_absorbs_quadrant);
  DO_TEST(joins_with_matching_descriptions_preserve_hull_storage);
END_MAIN
