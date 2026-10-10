/* Test Pointset_Powerset::simplify_using_context_assign().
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

bool
test02() {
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

bool
test03() {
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

  for (Pointset_Powerset<C_Polyhedron>::const_iterator it = ps1.begin(),
         ps1_end = ps1.end(); it != ps1_end; ++it)
    print_constraints(it->pointset());

  return ok;
}

bool
test04() {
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

  for (Pointset_Powerset<C_Polyhedron>::const_iterator it = ps1.begin(),
         ps1_end = ps1.end(); it != ps1_end; ++it)
    print_constraints(it->pointset());

  return ok;
}

bool
test05() {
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

  for (Pointset_Powerset<C_Polyhedron>::const_iterator it = ps1.begin(),
         ps1_end = ps1.end(); it != ps1_end; ++it)
    print_constraints(it->pointset());

  return ok;
}

bool
test06() {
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

  for (Pointset_Powerset<C_Polyhedron>::const_iterator it = ps1.begin(),
         ps1_end = ps1.end(); it != ps1_end; ++it)
    print_constraints(it->pointset());

  return ok;
}

bool
test07() {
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

  for (Pointset_Powerset<C_Polyhedron>::const_iterator it = ps1.begin(),
         ps1_end = ps1.end(); it != ps1_end; ++it)
    print_constraints(it->pointset());

  return ok;
}

bool
test08() {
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

  for (Pointset_Powerset<C_Polyhedron>::const_iterator i = ps1.begin(),
         iend = ps1.end(); i != iend; ++i)
    print_constraints(i->pointset());

  return ok;
}

bool
test09() {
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
  for (Pointset_Powerset<C_Polyhedron>::const_iterator i = ps1.begin(),
         iend = ps1.end(); i != iend; ++i) {
    print_constraints(i->pointset());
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
  for (Pointset_Powerset<C_Polyhedron>::const_iterator i = ps2.begin(),
         iend = ps2.end(); i != iend; ++i) {
    print_constraints(i->pointset());
    nout << "\n";
  }

  Pointset_Powerset<C_Polyhedron> known_result(ps1);

  ps1.simplify_using_context_assign(ps2);

  bool ok = (ps1 == known_result);

  for (Pointset_Powerset<C_Polyhedron>::const_iterator i = ps1.begin(),
         iend = ps1.end(); i != iend; ++i) {
    print_constraints(i->pointset());
    nout << "\n";
  }

  return ok;
}


using NNC_Powerset = Pointset_Powerset<NNC_Polyhedron>;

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

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST_F8A(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST(nnc_singleton_context_discards_disjoint_component);
  DO_TEST(nnc_equality_context_keeps_open_unbounded_coordinate);
  DO_TEST(nnc_disconnected_context_preserves_two_rational_pieces);
  DO_TEST(nnc_overlapping_context_covers_open_affine_segment);
  DO_TEST(nnc_strict_context_excludes_tangent_affine_line);
  DO_TEST(nnc_two_halfspace_contexts_clip_embedded_triangle);
END_MAIN
