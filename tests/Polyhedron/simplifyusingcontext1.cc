/* Test Polyhedron::simplify_using_context_assign().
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
#include <initializer_list>
#include <array>
#include <iterator>

namespace {

/*!
 * @verifies PPL-SPEC-001344
 */
bool
simplify_icosahedron_under_column_context() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  C_Polyhedron icosahedron(3);
  icosahedron.add_constraint(4*x - 2*y - z + 14 >= 0);
  icosahedron.add_constraint(4*x + 2*y - z + 2 >= 0);
  icosahedron.add_constraint(x + y - 1 >= 0);
  icosahedron.add_constraint(x + y + 2*z - 5 >= 0);
  icosahedron.add_constraint(x + 1 >= 0);
  icosahedron.add_constraint(x + z - 1 >= 0);
  icosahedron.add_constraint(2*x + y -2*z + 7 >= 0);
  icosahedron.add_constraint(x - y + 2*z + 1 >= 0);
  icosahedron.add_constraint(x - y + 5 >= 0);
  icosahedron.add_constraint(2*x - y - 2*z + 13 >= 0);
  icosahedron.add_constraint(-2*x - y + 2*z + 1 >= 0);
  icosahedron.add_constraint(-x + y - 1 >= 0);
  icosahedron.add_constraint(-x + y -2*z + 7 >= 0);
  icosahedron.add_constraint(-4*x + 2*y + z - 4 >= 0);
  icosahedron.add_constraint(-2*x + y + 2*z - 5 >= 0);
  icosahedron.add_constraint(-x + 1 >= 0);
  icosahedron.add_constraint(-x - z + 5 >= 0);
  icosahedron.add_constraint(-4*x - 2*y + z + 8 >= 0);
  icosahedron.add_constraint(-x - y + 5 >= 0);
  icosahedron.add_constraint(-x - y -2*z +13 >= 0);

  C_Polyhedron column(3);
  column.add_constraint(y >= 2);
  column.add_constraint(y <= 4);
  column.add_constraint(x >= 0);
  column.add_constraint(x <= 1);

  C_Polyhedron computed_result = icosahedron;
  computed_result.simplify_using_context_assign(column);

  C_Polyhedron known_result(3);
  known_result.add_constraint(-4*x - 2*y + z >= -8);
  known_result.add_constraint(-4*x + 2*y + z >= 4);
  known_result.add_constraint(-2*x - y + 2*z >= -1);
  known_result.add_constraint(-2*x + y + 2*z >= 5);
  known_result.add_constraint(-x - y - 2*z >= -13);
  known_result.add_constraint(-x - z >= -5);
  known_result.add_constraint(-x + y - 2*z >= -7);

  bool ok = (computed_result == known_result);

  print_constraints(icosahedron, "*** icosahedron ***");
  print_constraints(column, "*** column ***");
  print_constraints(computed_result, "*** computed_result ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
simplify_polyhedron_under_overlapping_icosahedral_context() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  C_Polyhedron icosahedron1(3);
  icosahedron1.add_constraint(4*x - 2*y - z + 14 >= 0);
  icosahedron1.add_constraint(4*x + 2*y - z + 2 >= 0);
  icosahedron1.add_constraint(x + y - 1 >= 0);
  icosahedron1.add_constraint(x + y + 2*z - 5 >= 0);
  icosahedron1.add_constraint(x + 1 >= 0);
  icosahedron1.add_constraint(x + z - 1 >= 0);
  icosahedron1.add_constraint(2*x + y -2*z + 7 >= 0);
  icosahedron1.add_constraint(x - y + 2*z + 1 >= 0);
  icosahedron1.add_constraint(x - y + 5 >= 0);
  icosahedron1.add_constraint(2*x - y - 2*z + 13 >= 0);
  icosahedron1.add_constraint(-2*x - y + 2*z + 1 >= 0);
  icosahedron1.add_constraint(-x + y - 1 >= 0);
  icosahedron1.add_constraint(-x + y -2*z + 7 >= 0);
  icosahedron1.add_constraint(-4*x + 2*y + z - 4 >= 0);
  icosahedron1.add_constraint(-2*x + y + 2*z - 5 >= 0);
  icosahedron1.add_constraint(-x + 1 >= 0);
  icosahedron1.add_constraint(-x - z + 5 >= 0);
  icosahedron1.add_constraint(-4*x - 2*y + z + 8 >= 0);
  icosahedron1.add_constraint(-x - y + 5 >= 0);
  icosahedron1.add_constraint(-x - y -2*z +13 >= 0);

  C_Polyhedron icosahedron2 = icosahedron1;
  icosahedron2.affine_image(x, x+5);


  C_Polyhedron computed_result = icosahedron1;
  computed_result.simplify_using_context_assign(icosahedron2);

  C_Polyhedron known_result(3);
  known_result.add_constraint(-4*x - 2*y + z >= -8);

  bool ok = (computed_result == known_result);

  print_constraints(icosahedron1, "*** icosahedron1 ***");
  print_constraints(icosahedron2, "*** icosahedron2 ***");
  print_constraints(computed_result, "*** computed_result ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
redundant_interval_context_allows_universe() {
  Variable x(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(x >= 0);
  ph1.add_constraint(x <= 6);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(1);
  ph2.add_constraint(x >= 0);
  ph2.add_constraint(x <= 5);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron computed_result = ph1;

  computed_result.simplify_using_context_assign(ph2);

  C_Polyhedron known_result(1);

  bool ok = (computed_result == known_result);

  print_constraints(computed_result,
                    "*** ph1.simplify_using_context_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
simplify_three_variable_bounds_to_one_halfspace() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  C_Polyhedron ph1 = C_Polyhedron(3, UNIVERSE);
  ph1.add_constraint(i >= 1);
  ph1.add_constraint(i <= 10);
  ph1.add_constraint(j >= 1);
  ph1.add_constraint(j <= 10);
  ph1.add_constraint(k == 0);

  C_Polyhedron ph2 = C_Polyhedron(3, UNIVERSE);
  ph2.add_constraint(i >= 0);
  ph2.add_constraint(i <= 2);
  ph2.add_constraint(j >= 2);
  ph2.add_constraint(j <= 9);
  ph2.add_constraint(k == 0);

  print_constraints(ph1, "=== ph1 ===");
  print_constraints(ph2, "=== ph2 ===");

  C_Polyhedron known_result = C_Polyhedron(3, UNIVERSE);
  known_result.add_constraint(i >= 1);

  ph1.simplify_using_context_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "=== ph1.simplify_using_context_assign(ph2) ===");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
context_removes_dependent_equality() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  C_Polyhedron ph1(3, UNIVERSE);
  ph1.add_constraint(i == 1);
  ph1.add_constraint(j + 1 == 0);
  ph1.add_constraint(k == 3);

  C_Polyhedron ph2(3, UNIVERSE);
  ph2.add_constraint(i == 1);
  ph2.add_constraint(j + k == 2);
  ph2.add_constraint(k >= 0);
  ph2.add_constraint(k <= 3);

  C_Polyhedron known_result(3, UNIVERSE);
  known_result.add_constraint(k == 3);
  // PolyLib 5.22.3 does not simplify away the following equality.
  // known_result.add_constraint(j + 1 == 0);

  ph1.simplify_using_context_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "=== ph1.simplify_using_context_assign(ph2) ===");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
context_retains_required_coordinate_equality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph1(3, UNIVERSE);
  ph1.add_constraint(A == 0);
  ph1.add_constraint(B == C);
  ph1.add_constraint(B >= 2);
  print_constraints(ph1, "\n=== ph1 ===");

  C_Polyhedron ph2(3, UNIVERSE);
  ph2.add_constraint(A == 0);
  ph2.add_constraint(C >= 2);
  print_constraints(ph2, "\n=== ph2 ===");

  ph1.simplify_using_context_assign(ph2);

  C_Polyhedron known_result(3, UNIVERSE);
  known_result.add_constraint(B == C);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "\n=== ph1.simplify_using_context_assign(ph2) ===");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
singleton_context_simplification_keeps_equalities() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron p(2);
  p.add_constraint(x == 0);
  p.add_constraint(y == 0);

  C_Polyhedron q(2);
  q.add_constraint(x >= 0);
  q.add_constraint(y >= 0);

  C_Polyhedron known_result(p);

  print_constraints(p, "*** p ***");
  print_constraints(q, "*** q ***");

  (void) p.simplify_using_context_assign(q);

  bool ok = (p == known_result);

  print_constraints(p, "*** p.simplify_using_context_assign(q) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
opposite_quadrants_keep_touching_bounds() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron p(2);
  p.add_constraint(x <= 0);
  p.add_constraint(y <= 0);

  C_Polyhedron q(2);
  q.add_constraint(x >= 0);
  q.add_constraint(y >= 0);

  C_Polyhedron known_result(p);

  print_constraints(p, "*** p ***");
  print_constraints(q, "*** q ***");

  (void) p.simplify_using_context_assign(q);

  bool ok = (p == known_result);

  print_constraints(p, "*** p.simplify_using_context_assign(q) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
universe_under_equality_context_is_unchanged() {
  Variable A(0);

  C_Polyhedron ph1(1);
  C_Polyhedron ph2(1);

  ph2.add_constraint(A == 0);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result = ph1;

  ph1.simplify_using_context_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1,
                    "*** after ph1.simplify_using_context_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
disjoint_context_removes_redundant_lower_bounds() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  C_Polyhedron ph1(3, UNIVERSE);
  ph1.add_constraint(i >= 1);
  ph1.add_constraint(i <= 10);
  ph1.add_constraint(j >= 1);
  ph1.add_constraint(j <= 10);
  ph1.add_constraint(k == 0);

  C_Polyhedron ph2(3, UNIVERSE);
  ph2.add_constraint(i <= 25);
  ph2.add_constraint(j <= 25);
  ph2.add_constraint(i + j >= 25);
  ph2.add_constraint(k == 0);

  C_Polyhedron known_result(3, UNIVERSE);
  known_result.add_constraint(i <= 10);
  known_result.add_constraint(j <= 10);

  ph1.simplify_using_context_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
zero_dimensional_empty_under_universe_stays_empty() {
  C_Polyhedron ph1(0, EMPTY);
  C_Polyhedron ph2;

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result = ph1;

  ph1.simplify_using_context_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1,
            "*** after ph1.simplify_using_context_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
zero_dimensional_empty_under_empty_simplifies_to_universe() {

  C_Polyhedron ph1(0, EMPTY);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(0, EMPTY);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(0, UNIVERSE);

  bool ok = !ph1.simplify_using_context_assign(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1,
                   "*** ph1.simplify_using_context_assign(ph2) ***");
  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
zero_dimensional_empty_under_universe_reports_disjoint() {

  C_Polyhedron ph1(0, EMPTY);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(0, UNIVERSE);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(0, EMPTY);

  bool ok = !ph1.simplify_using_context_assign(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1,
                   "*** ph1.simplify_using_context_assign(ph2) ***");
  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
zero_dimensional_universe_under_empty_reports_disjoint() {

  C_Polyhedron ph1(0, UNIVERSE);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(0, EMPTY);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(0, UNIVERSE);

  bool ok = !ph1.simplify_using_context_assign(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1,
                   "*** ph1.simplify_using_context_assign(ph2) ***");
  return ok;
}

/*!
 * @verifies PPL-SPEC-001344
 */
bool
zero_dimensional_universe_under_universe_reports_intersection() {

  C_Polyhedron ph1(0, UNIVERSE);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(0, UNIVERSE);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(0, UNIVERSE);

  bool ok = ph1.simplify_using_context_assign(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1,
                   "*** ph1.simplify_using_context_assign(ph2) ***");
  return ok;
}

// Check the semantic contract without choosing a simplified constraint basis.
/*!
 * @verifies PPL-SPEC-001344
 */
bool
check_simplification(const char* label, C_Polyhedron& actual,
                     const C_Polyhedron& context,
                     const C_Polyhedron& expected_meet) {
  const C_Polyhedron original(actual), saved_context(context);
  const dimension_type dimension = original.space_dimension();
  C_Polyhedron original_meet(original);
  original_meet.intersection_assign(saved_context);
  const bool returned = actual.simplify_using_context_assign(context);
  const bool valid = actual.OK() && context.OK();
  const bool dimensions_ok = actual.space_dimension() == dimension
    && context.space_dimension() == dimension
    && expected_meet.space_dimension() == dimension;
  const bool context_ok = context == saved_context;
  // These public operations also check compatible topology.
  C_Polyhedron simplified_meet(actual);
  simplified_meet.intersection_assign(saved_context);
  const bool meet_ok = original_meet == expected_meet
    && simplified_meet == expected_meet;
  const bool enlargement_ok = actual.contains(original);
  const Constraint_System& original_cs = original.minimized_constraints();
  const Constraint_System& simplified_cs = actual.minimized_constraints();
  const auto original_count
    = std::distance(original_cs.begin(), original_cs.end());
  const auto simplified_count
    = std::distance(simplified_cs.begin(), simplified_cs.end());
  const bool count_ok = simplified_count <= original_count;
  // An empty meet need not cause false; false must imply an empty meet.
  const bool return_ok = returned || expected_meet.is_empty();
  nout << label << ": returned=" << returned << ", meet_ok=" << meet_ok
       << ", enlargement_ok=" << enlargement_ok
       << ", context_ok=" << context_ok << ", dimensions_ok=" << dimensions_ok
       << ", valid=" << valid
       << ", constraints=" << original_count << " -> " << simplified_count
       << '\n';
  return valid && dimensions_ok && context_ok && meet_ok
    && enlargement_ok && count_ok && return_ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
generator_halfspace_context_detects_inconsistent_equalities() {
  const Variable A(0), B(1);
  C_Polyhedron context(2, EMPTY);
  context.add_generator(point(0*A + 0*B));
  context.add_generator(ray(A));
  context.add_generator(line(B));
  C_Polyhedron halfspace(2);
  halfspace.add_constraint(A >= 0);
  const bool context_ok = context == halfspace;

  C_Polyhedron actual(2);
  actual.add_constraint(A == -1);
  actual.add_constraint(B == 0);
  const C_Polyhedron empty(2, EMPTY);
  // The free B line saturates one equality and violates the other; the
  // origin and positive A ray do the reverse.  The meet is empty.
  return check_simplification("halfspace generators and equalities", actual,
                              context, empty) && context_ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
context_removes_shared_explicit_equality() {
  const Variable A(0), B(1);
  C_Polyhedron origin(2);
  origin.add_constraint(A == 0);
  origin.add_constraint(B == 0);
  const std::array<Constraint, 2> context_equalities = {{A == 0, B == 0}};
  bool ok = true;
  // Both contexts preserve the origin.  One shares the first equality of
  // the minimized input, whichever coordinate order is chosen.
  for (const Constraint& equality : context_equalities) {
    C_Polyhedron actual(origin), context(2);
    context.add_constraint(equality);
    ok = check_simplification("dependent explicit equality", actual,
                               context, origin) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
context_removes_dependent_masked_equalities() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron nonnegative(3);
  nonnegative.add_constraint(A >= 0);
  nonnegative.add_constraint(B >= 0);
  nonnegative.add_constraint(C >= 0);
  C_Polyhedron origin(3);
  origin.add_constraint(A == 0);
  origin.add_constraint(B == 0);
  origin.add_constraint(C == 0);
  const std::array<Constraint, 3> context_equalities
    = {{A == B, A == C, B == C}};
  bool ok = true;
  // Each context has equality rank one; the meet has rank three.  Each
  // input bound masks an equality.  Linking every pair exercises a
  // dependent candidate while another independent equality is still needed.
  for (const Constraint& equality : context_equalities) {
    C_Polyhedron actual(nonnegative), context(3);
    context.add_constraint(A <= 0);
    context.add_constraint(B <= 0);
    context.add_constraint(C <= 0);
    context.add_constraint(equality);
    ok = check_simplification("dependent masked equality", actual,
                               context, origin) && ok;
  }
  return ok;
}


// Only the contextual meet is prescribed: no particular deleted facet,
// basis cardinality, or cache representation is part of this oracle.
/*!
 * @verifies PPL-SPEC-001344
 */
template <typename PH>
bool
matrix_context_meet(PH& actual, const PH& context,
                    const NNC_Polyhedron& expected, const char* label) {
  const PH original(actual), saved_context(context);
  NNC_Polyhedron original_meet(original);
  original_meet.intersection_assign(NNC_Polyhedron(saved_context));
  const bool returned = actual.simplify_using_context_assign(context);
  NNC_Polyhedron simplified_meet(actual);
  simplified_meet.intersection_assign(NNC_Polyhedron(saved_context));
  const bool ok = actual.OK() && context.OK()
    && actual.space_dimension() == original.space_dimension()
    && context.space_dimension() == original.space_dimension()
    && context == saved_context && original_meet == expected
    && simplified_meet == expected && (returned || expected.is_empty());
  if (!ok) {
    nout << label << ": returned " << returned << '\n';
    print_constraints(original, "*** original receiver ***");
    print_constraints(context, "*** context ***");
    print_constraints(actual, "*** simplified receiver ***");
    print_constraints(expected, "*** literal contextual meet ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
template <typename PH>
void
matrix_context_cache(PH& input, int cache) {
  if (cache == 1) {
    PH generated(input.minimized_generators());
    input = generated;
  }
  else if (cache == 2) {
    input.minimized_constraints();
    input.minimized_generators();
  }
}

/*!
  @verifies PPL-SPEC-001344
*/
template <typename PH>
bool
matrix_interval_context(int sign, int shift, int lower, int upper,
                        bool receiver_open, bool context_open) {
  const Variable A(0), B(1);
  const Linear_Expression X(sign*(2*A - B) + shift);
  PH receiver(2), context(2);
  receiver.add_constraint(X >= 0);
  if (receiver_open) receiver.add_constraint(X < 6);
  else receiver.add_constraint(X <= 6);
  receiver.add_constraint(B >= -1);
  receiver.add_constraint(B <= 1);
  if (context_open) context.add_constraint(X > lower);
  else context.add_constraint(X >= lower);
  context.add_constraint(X <= upper);
  NNC_Polyhedron expected(2);
  const int meet_lower = lower > 0 ? lower : 0;
  const int meet_upper = upper < 6 ? upper : 6;
  const bool low_open = context_open && lower >= 0;
  const bool high_open = receiver_open && upper >= 6;
  if (low_open) expected.add_constraint(X > meet_lower);
  else expected.add_constraint(X >= meet_lower);
  if (high_open) expected.add_constraint(X < meet_upper);
  else expected.add_constraint(X <= meet_upper);
  expected.add_constraint(B >= -1);
  expected.add_constraint(B <= 1);
  return matrix_context_meet(receiver, context, expected, "dyadic interval context");
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
dyadic_crossing_interval_context_matrix() {
  bool ok = true;
  const int lowers[] = {-2, 1, 3, 6, 7};
  const int uppers[] = {8, 5, 8, 9, 9};
  for (int sign : {-1, 1})
    for (int shift : {-3, 1})
      for (unsigned i = 0; i != 5; ++i) {
        for (bool receiver_open : {false, true})
          for (bool context_open : {false, true})
            ok = matrix_interval_context<NNC_Polyhedron>
              (sign, shift, lowers[i], uppers[i], receiver_open, context_open)
              && ok;
        ok = matrix_interval_context<C_Polyhedron>
          (sign, shift, lowers[i], uppers[i], false, false) && ok;
      }
  return ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
template <typename PH>
bool
matrix_polygon_context(int sx, int sy, int shift, unsigned open) {
  const Variable A(0), B(1);
  const Linear_Expression X(2*sx*A + shift), Y(2*sy*B - shift);
  PH receiver(2), context(2);
  receiver.add_constraint(X >= 0);
  receiver.add_constraint(X <= 3);
  receiver.add_constraint(Y >= 0);
  receiver.add_constraint(Y <= 3);
  if (open & 1) context.add_constraint(X > 2);
  else context.add_constraint(X >= 2);
  if (open & 2) context.add_constraint(Y > 1);
  else context.add_constraint(Y >= 1);
  if (open & 4) context.add_constraint(X + Y < 4);
  else context.add_constraint(X + Y <= 4);
  NNC_Polyhedron expected(2);
  if (open & 1) expected.add_constraint(X > 2);
  else expected.add_constraint(X >= 2);
  if (open & 2) expected.add_constraint(Y > 1);
  else expected.add_constraint(Y >= 1);
  if (open & 4) expected.add_constraint(X + Y < 4);
  else expected.add_constraint(X + Y <= 4);
  // X>=2,Y>=1,X+Y<=4 already implies both coordinates lie in [0,3].
  return matrix_context_meet(receiver, context, expected, "reflected polygon context");
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
reflected_dyadic_polygon_contexts() {
  bool ok = true;
  for (int sx : {-1, 1})
    for (int sy : {-1, 1})
      for (int shift : {-1, 2}) {
        for (unsigned open = 0; open != 8; ++open)
          ok = matrix_polygon_context<NNC_Polyhedron>(sx, sy, shift, open) && ok;
        ok = matrix_polygon_context<C_Polyhedron>(sx, sy, shift, 0) && ok;
      }
  return ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
template <typename PH>
bool
matrix_equality_context(int sum, int difference, unsigned open) {
  const Variable A(0), B(1);
  PH receiver(2), context(2);
  if (open & 1) {
    receiver.add_constraint(A > 0);
    receiver.add_constraint(B > 0);
  }
  else {
    receiver.add_constraint(A >= 0);
    receiver.add_constraint(B >= 0);
  }
  if (open & 2) {
    receiver.add_constraint(A < 3);
    receiver.add_constraint(B < 3);
  }
  else {
    receiver.add_constraint(A <= 3);
    receiver.add_constraint(B <= 3);
  }
  context.add_constraint(A + B == sum);
  context.add_constraint(A - B == difference);
  const int twice_a = sum + difference, twice_b = sum - difference;
  const bool feasible = (open & 1 ? twice_a > 0 && twice_b > 0
                                          : twice_a >= 0 && twice_b >= 0)
    && (open & 2 ? twice_a < 6 && twice_b < 6
                 : twice_a <= 6 && twice_b <= 6);
  NNC_Polyhedron expected(2, feasible ? UNIVERSE : EMPTY);
  if (feasible) {
    expected.add_constraint(2*A == twice_a);
    expected.add_constraint(2*B == twice_b);
  }
  return matrix_context_meet(receiver, context, expected, "rational equality slice");
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
rational_equality_slice_contexts() {
  bool ok = true;
  for (int sum : {-1, 0, 2, 6, 7})
    for (int difference : {-1, 0, 1}) {
      for (unsigned open = 0; open != 4; ++open)
        ok = matrix_equality_context<NNC_Polyhedron>(sum, difference, open) && ok;
      ok = matrix_equality_context<C_Polyhedron>(sum, difference, 0) && ok;
    }
  return ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
scaled_redundant_context_facets() {
  const Variable A(0), B(1);
  bool ok = true;
  for (int scale : {1, 3, 7})
    for (bool reverse : {false, true})
      for (bool strict : {false, true}) {
        NNC_Polyhedron receiver(2), context(2);
        if (reverse) {
          receiver.add_constraint(scale*(A + B) <= 4*scale);
          receiver.add_constraint(2*A + 2*B <= 8);
        }
        receiver.add_constraint(A >= 0);
        receiver.add_constraint(A <= 3);
        receiver.add_constraint(B >= 0);
        receiver.add_constraint(B <= 3);
        receiver.add_constraint(A + B <= 4);
        if (!reverse) receiver.add_constraint(scale*(A + B) <= 4*scale);
        if (strict) {
          context.add_constraint(A > 1);
          context.add_constraint(B > 1);
        }
        else {
          context.add_constraint(A >= 1);
          context.add_constraint(B >= 1);
        }
        NNC_Polyhedron expected(2);
        if (strict) {
          expected.add_constraint(A > 1);
          expected.add_constraint(B > 1);
        }
        else {
          expected.add_constraint(A >= 1);
          expected.add_constraint(B >= 1);
        }
        expected.add_constraint(A + B <= 4);
        ok = matrix_context_meet(receiver, context, expected,
                                 "scaled redundant facets") && ok;
      }
  return ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
free_coordinate_context_histories() {
  const Variable A(0), B(1), C(2), D(3);
  bool ok = true;
  for (int cache : {0, 1, 2})
    for (unsigned open = 0; open != 4; ++open) {
      NNC_Polyhedron receiver(4), context(4);
      receiver.add_constraint(A - B == 1);
      if (open & 1) receiver.add_constraint(C > 0);
      else receiver.add_constraint(C >= 0);
      context.add_constraint(B >= 0);
      context.add_constraint(A <= 3);
      if (open & 2) context.add_constraint(C < 2);
      else context.add_constraint(C <= 2);
      matrix_context_cache(receiver, cache);
      matrix_context_cache(context, 2 - cache);
      NNC_Polyhedron expected(4);
      expected.add_constraint(A - B == 1);
      expected.add_constraint(B >= 0);
      expected.add_constraint(B <= 2);
      if (open & 1) expected.add_constraint(C > 0);
      else expected.add_constraint(C >= 0);
      if (open & 2) expected.add_constraint(C < 2);
      else expected.add_constraint(C <= 2);
      // D is deliberately free throughout; no constraint mentions it.
      (void) D;
      ok = matrix_context_meet(receiver, context, expected,
                               "free coordinate context history") && ok;
    }
  return ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
pending_context_update_histories() {
  const Variable A(0), B(1);
  bool ok = true;
  for (int cache : {0, 1, 2})
    for (bool excluded : {false, true}) {
      NNC_Polyhedron receiver(2), context(2);
      receiver.add_constraint(A >= 0);
      receiver.add_constraint(A <= 3);
      receiver.add_constraint(B == 2*A);
      context.add_constraint(A >= 1);
      context.add_constraint(B <= 6);
      matrix_context_cache(receiver, cache);
      matrix_context_cache(context, 2 - cache);
      // A new contextual cutoff either retains the endpoint or excludes
      // it, after generator/constraint caches have been materialized.
      if (excluded) context.add_constraint(B > 6);
      else context.add_constraint(B >= 6);
      NNC_Polyhedron expected(2, excluded ? EMPTY : UNIVERSE);
      if (!excluded) {
        expected.add_constraint(A == 3);
        expected.add_constraint(B == 6);
      }
      ok = matrix_context_meet(receiver, context, expected,
                               "pending contextual endpoint update") && ok;
    }
  return ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
nnc_generator_equality_saturation_contexts() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (int sx : {-1, 1})
    for (int sy : {-1, 1})
      for (int shift : {-1, 2}) {
        const Linear_Expression X(2*sx*A + shift), Y(2*sy*B - shift);
        NNC_Polyhedron context(3, EMPTY);
        for (int x : {0, 1})
          for (int y : {1, 2})
            context.add_generator(point(sx*(x-shift)*A + sy*(y+shift)*B, 2));
        context.add_generator(ray(sy*B));
        context.add_generator(line(C));
        NNC_Polyhedron literal_context(3);
        literal_context.add_constraint(X >= 0);
        literal_context.add_constraint(X <= 1);
        literal_context.add_constraint(Y >= 1);
        const bool context_oracle = context == literal_context;
        NNC_Polyhedron receiver(3);
        receiver.add_constraint(X == 0);
        receiver.add_constraint(Y == 0);
        // Some points saturate X=0; others violate it. All violate Y=0.
        // The C line saturates both, while the Y ray violates one.
        const NNC_Polyhedron expected(3, EMPTY);
        ok = matrix_context_meet(receiver, context, expected,
                                 "NNC point equality saturation")
          && context_oracle && ok;
      }
  return ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
nnc_strict_feasible_prefix_contexts() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (int sx : {-1, 1})
    for (int sy : {-1, 1})
      for (int shift : {-1, 2}) {
        const Linear_Expression X(2*sx*A + shift), Y(2*sy*B - shift), Z(2*C);
        NNC_Polyhedron context(3, EMPTY);
        // The three vertices lie on X+Y+Z=0. Each has two positive
        // coordinates, so every pair of strict receiver cuts is feasible.
        for (int negative : {0, 1, 2}) {
          const int x = negative == 0 ? -2 : 1;
          const int y = negative == 1 ? -2 : 1;
          const int z = negative == 2 ? -2 : 1;
          context.add_generator(point(sx*(x-shift)*A + sy*(y+shift)*B + z*C, 2));
        }
        NNC_Polyhedron literal_context(3);
        literal_context.add_constraint(X <= 1);
        literal_context.add_constraint(Y <= 1);
        literal_context.add_constraint(Z <= 1);
        literal_context.add_constraint(X + Y + Z == 0);
        const bool context_oracle = context == literal_context;
        NNC_Polyhedron receiver(3);
        receiver.add_constraint(X > 0);
        receiver.add_constraint(Y > 0);
        receiver.add_constraint(Z > 0);
        // The receiver itself is nonempty. Only its contextual meet is
        // empty: three positive coordinates cannot sum to zero.
        const NNC_Polyhedron expected(3, EMPTY);
        ok = matrix_context_meet(receiver, context, expected,
                                 "NNC strict feasible prefixes")
          && context_oracle && ok;
      }
  return ok;
}

/*!
  @verifies PPL-SPEC-001344
*/
bool
context_inequalities_contribute_rank_without_restricting_the_receiver() {
  const Variable A(0), B(1);
  C_Polyhedron receiver(2);
  receiver.add_constraint(-A - B >= 2);
  const C_Polyhedron original(receiver);
  C_Polyhedron context(2);
  context.add_constraint(-2*A >= 1);
  context.add_constraint(A >= -1);
  context.add_constraint(B >= -1);
  context.add_constraint(-B >= -2);
  NNC_Polyhedron expected(2);
  expected.add_constraint(A == -1);
  expected.add_constraint(B == -1);
  return matrix_context_meet(receiver, context, expected, "masked context inequalities")
    && receiver.contains(original);
}

} // namespace

BEGIN_MAIN
  DO_TEST(simplify_icosahedron_under_column_context);
  DO_TEST_F8(simplify_polyhedron_under_overlapping_icosahedral_context);
  DO_TEST(redundant_interval_context_allows_universe);
  DO_TEST(simplify_three_variable_bounds_to_one_halfspace);
  DO_TEST(context_removes_dependent_equality);
  DO_TEST(context_retains_required_coordinate_equality);
  DO_TEST(singleton_context_simplification_keeps_equalities);
  DO_TEST(opposite_quadrants_keep_touching_bounds);
  DO_TEST(universe_under_equality_context_is_unchanged);
  DO_TEST(disjoint_context_removes_redundant_lower_bounds);
  DO_TEST(zero_dimensional_empty_under_universe_stays_empty);
  DO_TEST(zero_dimensional_empty_under_empty_simplifies_to_universe);
  DO_TEST(zero_dimensional_empty_under_universe_reports_disjoint);
  DO_TEST(zero_dimensional_universe_under_empty_reports_disjoint);
  DO_TEST(zero_dimensional_universe_under_universe_reports_intersection);
  DO_TEST(generator_halfspace_context_detects_inconsistent_equalities);
  DO_TEST(context_removes_shared_explicit_equality);
  DO_TEST(context_removes_dependent_masked_equalities);
  DO_TEST(dyadic_crossing_interval_context_matrix);
  DO_TEST(reflected_dyadic_polygon_contexts);
  DO_TEST(rational_equality_slice_contexts);
  DO_TEST(scaled_redundant_context_facets);
  DO_TEST(free_coordinate_context_histories);
  DO_TEST(pending_context_update_histories);
  DO_TEST(nnc_generator_equality_saturation_contexts);
  DO_TEST(nnc_strict_feasible_prefix_contexts);
  DO_TEST(context_inequalities_contribute_rank_without_restricting_the_receiver);
END_MAIN
