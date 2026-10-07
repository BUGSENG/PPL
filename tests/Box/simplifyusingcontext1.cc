/* Test Box::simplify_using_context_assign().
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

namespace {

bool
test01() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x >= 0);
  box1.add_constraint(x <= 2);
  box1.add_constraint(y >= 0);
  box1.add_constraint(y <= 2);

  print_constraints(box1, "*** box1 ***");

  TBox box2(box1);
  box2.affine_image(x, x + 6);

  print_constraints(box2, "*** box2 ***");

  TBox known_result(2);
  known_result.add_constraint(x <= 2);

  bool ok = !box1.simplify_using_context_assign(box2);
  ok &= (box1 == known_result);

  print_constraints(box1,
                    "*** box1.simplify_using_context_assign(box2) ***");
  return ok;
}

bool
test02() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x >= 0);
  box1.add_constraint(x <= 2);
  box1.add_constraint(y >= 0);
  box1.add_constraint(y <= 2);

  print_constraints(box1, "*** box1 ***");

  TBox box2(box1);
  box2.affine_image(x, x + 1);
  box2.affine_image(y, y + 6);

  print_constraints(box2, "*** box2 ***");

  // The half-line y <= 2 alone keeps the meet empty: the context has
  // y >= 6, so the other coordinate can be forgotten.
  TBox known_result(2);
  known_result.add_constraint(y <= 2);

  bool ok = !box1.simplify_using_context_assign(box2);
  ok &= (box1 == known_result);

  print_constraints(box1,
                    "*** box1.simplify_using_context_assign(box2) ***");
  return ok;
}

bool
test03() {
  Variable x(0);

  TBox box1(1);
  box1.add_constraint(x >= 0);
  box1.add_constraint(x <= 6);

  print_constraints(box1, "*** box1 ***");

  TBox box2(1);
  box2.add_constraint(x >= 0);
  box2.add_constraint(x <= 5);

  print_constraints(box2, "*** box2 ***");

  TBox computed_result = box1;

  computed_result.simplify_using_context_assign(box2);

  TBox known_result(1);

  bool ok = (computed_result == known_result);

  print_constraints(computed_result,
                    "*** box1.simplify_using_context_assign ***");

  return ok;
}

bool
test04() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  TBox box1 = TBox(3, UNIVERSE);
  box1.add_constraint(i >= 1);
  box1.add_constraint(i <= 10);
  box1.add_constraint(j >= 1);
  box1.add_constraint(j <= 10);
  box1.add_constraint(k == 0);

  TBox box2 = TBox(3, UNIVERSE);
  box2.add_constraint(i >= 0);
  box2.add_constraint(i <= 2);
  box2.add_constraint(j >= 2);
  box2.add_constraint(j <= 9);
  box2.add_constraint(k == 0);

  print_constraints(box1, "=== box1 ===");
  print_constraints(box2, "=== box2 ===");

  TBox known_result = TBox(3, UNIVERSE);
  known_result.add_constraint(i >= 1);

  box1.simplify_using_context_assign(box2);

  bool ok = (box1 == known_result);

  print_constraints(box1, "=== box1.simplify_using_context_assign(box2) ===");

  return ok;
}

bool
test05() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  TBox box1(3, UNIVERSE);
  box1.add_constraint(i == 1);
  box1.add_constraint(j + 1 == 0);
  box1.add_constraint(k == 3);

  TBox box2(3, UNIVERSE);
  box2.add_constraint(i == 1);
  box2.add_constraint(k >= 0);
  box2.add_constraint(k <= 3);

  TBox known_result(3, UNIVERSE);
  known_result.add_constraint(k >= 3);
  known_result.add_constraint(j + 1 == 0);

  box1.simplify_using_context_assign(box2);

  bool ok = (box1 == known_result);

  print_constraints(box1.minimized_constraints(),
                    "=== box1.simplify_using_context_assign(box2) ===");
  print_constraints(known_result.minimized_constraints(),
                    "=== known_result ===");

  return ok;
}

bool
test06() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box1(3, UNIVERSE);
  box1.add_constraint(A == 0);
  box1.add_constraint(B >= 2);
  box1.add_constraint(C >= 2);
  print_constraints(box1, "\n=== box1 ===");

  TBox box2(3, UNIVERSE);
  box2.add_constraint(A == 0);
  box2.add_constraint(C >= 2);
  print_constraints(box2, "\n=== box2 ===");

  box1.simplify_using_context_assign(box2);

  TBox known_result(3, UNIVERSE);
  known_result.add_constraint(B >= 2);

  bool ok = (box1 == known_result);

  print_constraints(box1, "\n=== box1.simplify_using_context_assign(box2) ===");

  return ok;
}

bool
test07() {
  TBox box1(0, EMPTY);
  TBox box2;

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  TBox known_result = box1;

  box1.simplify_using_context_assign(box2);

  bool ok = (box1 == known_result);

  print_constraints(box1,
                    "*** box1.simplify_using_context_assign(box2) ***");

  return ok;
}

bool
test08() {
  Variable A(0);

  TBox box1(1);
  TBox box2(1);

  box2.add_constraint(A == 0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  TBox known_result = box1;

  box1.simplify_using_context_assign(box2);

  bool ok = (box1 == known_result);

  print_constraints(box1,
                    "*** box1.simplify_using_context_assign(box2) ***");

  return ok;
}

bool
test09() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  TBox box1(3, UNIVERSE);
  box1.add_constraint(i >= 1);
  box1.add_constraint(i <= 10);
  box1.add_constraint(j >= 1);
  box1.add_constraint(j <= 10);
  box1.add_constraint(k == 0);

  TBox box2(3, UNIVERSE);
  box2.add_constraint(i <= 25);
  box2.add_constraint(j <= 25);
  box2.add_constraint(k == 0);

  TBox known_result(3, UNIVERSE);
  known_result.add_constraint(i >= 1);
  known_result.add_constraint(i <= 10);
  known_result.add_constraint(j >= 1);
  known_result.add_constraint(j <= 10);

  box1.simplify_using_context_assign(box2);

  bool ok = (box1 == known_result);

  print_constraints(box1);

  return ok;
}

// Compare the original and simplified meets exactly, without prescribing
// the simplification heuristic.  Keep raw copies before constructing the
// oracle, since converting a box can update its cached emptiness state.
bool
check_context(const TBox& input, const TBox& context,
              const Rational_Box* expected = nullptr, bool alias = false) {
  TBox actual(input);
  TBox actual_context(context);
  const NNC_Polyhedron original(input);
  const NNC_Polyhedron saved_context(context);
  NNC_Polyhedron original_meet(original);
  original_meet.intersection_assign(saved_context);

  const bool intersects
    = actual.simplify_using_context_assign(alias ? actual : actual_context);
  const NNC_Polyhedron simplified(actual);
  NNC_Polyhedron simplified_meet(simplified);
  simplified_meet.intersection_assign(saved_context);
  nout << "context meet oracle: dimension=" << input.space_dimension()
       << ", alias=" << alias << '\n';
  print_constraints(actual, "*** simplified box ***");
  return simplified_meet == original_meet
    && simplified.contains(original)
    && (intersects || original_meet.is_empty())
    && (!expected || simplified == NNC_Polyhedron(*expected));
}

bool
test10() {
  // Every other coordinate overlaps but retains a bound until the
  // separating coordinate is found.  Its retained half-line alone must
  // prove disjointness, whether it is first, intermediate, or last.
  for (dimension_type separating = 0; separating < 3; ++separating) {
    for (bool context_above : {false, true}) {
      TBox input(3);
      TBox context(3);
      for (dimension_type i = 0; i < 3; ++i) {
        const Variable v(i);
        input.add_constraint(v >= 0);
        input.add_constraint(v <= 2);
        if (i == separating) {
          context.add_constraint(v >= (context_above ? 6 : -8));
          context.add_constraint(v <= (context_above ? 8 : -6));
        }
        else {
          context.add_constraint(v >= 1);
          context.add_constraint(v <= 3);
        }
      }
      Rational_Box expected(3);
      const Variable v(separating);
      expected.add_constraint(context_above ? v <= 2 : v >= 0);
      if (!check_context(input, context, &expected)) {
        return false;
      }
    }
  }
  return true;
}

bool
test11() {
  // Empty and zero-dimensional operands use earlier paths: the index fix
  // must preserve their meet and return-value contract too.
  for (unsigned dim : {0U, 3U}) {
    for (Degenerate_Element input_kind : {EMPTY, UNIVERSE}) {
      for (Degenerate_Element context_kind : {EMPTY, UNIVERSE}) {
        if (!check_context(TBox(dim, input_kind), TBox(dim, context_kind))) {
          return false;
        }
      }
    }
  }
  const Variable B(1);
  TBox context(3);
  context.add_constraint(B >= 0);
  context.add_constraint(B <= 2);
  // This bounded context exercises searching for a separating interval
  // when the input is empty, without demanding a precision improvement.
  if (!check_context(TBox(3, EMPTY), context)) {
    return false;
  }
  return check_context(context, context, nullptr, true);
}

bool
test12() {
  // Enlarge an empty input in a bounded context by retaining only a maximal
  // separating half-line. The other coordinates can become unconstrained.
  const Variable B(1);
  TBox context(3), result(3, EMPTY), expected(3);
  context.add_constraint(B >= 0);
  context.add_constraint(B <= 2);
  expected.add_constraint(B < 0);
  return !result.simplify_using_context_assign(context)
    && !result.is_empty() && result == expected && result.is_disjoint_from(context);
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST(test10);
  DO_TEST(test11);
  DO_TEST(test12);
END_MAIN
