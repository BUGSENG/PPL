/* Test Polyhedron::drop_some_non_integer_points().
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
#include <array>
#include <vector>

namespace {

bool
test01() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(2*A >= 1);
  ph.add_constraint(2*B >= -1);
  ph.add_constraint(6*A - 3*B >= 7);

  print_constraints(ph, "*** ph ***");

  ph.drop_some_non_integer_points();

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(2*A - B >= 3);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.drop_some_non_integer_points() ***");

  return ok;
}

bool
test02() {
  C_Polyhedron ph1;
  C_Polyhedron ph2(2, EMPTY);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result1(0, UNIVERSE);
  C_Polyhedron known_result2(ph2);

  ph1.drop_some_non_integer_points();
  ph2.drop_some_non_integer_points();

  bool ok = (ph1 == known_result1 && ph2 == known_result2);

  print_constraints(ph1, "*** after ph1.drop_some_non_integer_points() ***");
  print_constraints(ph2, "*** after ph2.drop_some_non_integer_points() ***");

  return ok;
}

bool
test03() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A - B == 0);
  ph.add_constraint(A >= 0);

  C_Polyhedron known_result(ph);

  print_constraints(ph, "*** ph ***");

  ph.drop_some_non_integer_points();

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.drop_some_non_integer_points() ***");

  return ok;
}

bool
test04() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.generators();
  ph.add_constraint(A >= 0);
  ph.add_constraint(A == B);

  print_constraints(ph, "*** ph ***");

  ph.drop_some_non_integer_points();

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A == B);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.drop_some_non_integer_points() ***");

  return ok;
}

bool
test05() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point(A+B, 2));
  ph.add_generator(line(B));

  print_constraints(ph, "*** ph ***");

  ph.drop_some_non_integer_points();

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.drop_some_non_integer_points() ***");

  return ok;
}

bool
test06() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(2*A <= 1);
  ph.add_constraint(2*B <= -1);
  ph.add_constraint(6*A - 3*B <= 7);

  print_constraints(ph, "*** ph ***");

  ph.drop_some_non_integer_points();

  bool ok = true; //(ph1 == ph2);

  print_constraints(ph, "*** after ph.drop_some_non_integer_points() ***");

  return ok;
}

// The empty coordinate tuple is an integer point. Tightening all zero
// coordinates agrees with explicitly selecting no coordinates.
bool
test07() {
  const Complexity_Class complexities[] = {
    ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY
  };
  const C_Polyhedron known_result(0, UNIVERSE);
  for (const Complexity_Class complexity : complexities) {
    C_Polyhedron all_coordinates(0, UNIVERSE);
    all_coordinates.drop_some_non_integer_points(complexity);
    C_Polyhedron no_coordinates(0, UNIVERSE);
    no_coordinates.drop_some_non_integer_points(Variables_Set(), complexity);
    C_Polyhedron empty(0, EMPTY);
    empty.drop_some_non_integer_points(complexity);
    C_Polyhedron no_empty_coordinates(0, EMPTY);
    no_empty_coordinates.drop_some_non_integer_points(Variables_Set(),
                                                     complexity);
    if (all_coordinates != known_result
        || no_coordinates != known_result
        || !all_coordinates.contains_integer_point()
        || !no_coordinates.contains_integer_point()
        || !empty.is_empty() || empty.contains_integer_point()
        || !no_empty_coordinates.is_empty()
        || no_empty_coordinates.contains_integer_point()
        || !all_coordinates.OK() || !no_coordinates.OK()
        || !empty.OK() || !no_empty_coordinates.OK())
      return false;
  }
  return true;
}

// These exact reference hulls are enumerated from scalar integer levels,
// including endpoints of unselected continuous coordinates.  Tightening
// promises preservation and containment, not optimality at any complexity.
template <typename Poly, std::size_t N>
Poly
literal_tightening_hull(const std::vector<std::array<int, N>>& rows,
                        int denominator = 1) {
  Poly hull(static_cast<dimension_type>(N), EMPTY);
  for (const std::array<int, N>& row : rows) {
    Linear_Expression expression(0);
    for (std::size_t j = 0; j < N; ++j) {
      expression += row[j]*Variable(static_cast<dimension_type>(j));
    }
    hull.add_generator(point(expression, denominator));
  }
  return hull;
}

template <typename Poly>
bool
check_selected_tightening(Poly& actual, const Poly& literal_input,
                          const Poly& integer_hull,
                          const Variables_Set* selected,
                          Complexity_Class complexity, const char* label,
                          const Poly* independent_frame = nullptr) {
  // An owned copy preserves the prepared cache without a geometric query.
  const Poly prepared(actual);
  if (selected == nullptr) {
    actual.drop_some_non_integer_points(complexity);
  }
  else {
    actual.drop_some_non_integer_points(*selected, complexity);
  }
  const bool sound = actual.contains(integer_hull);
  const bool monotone = prepared.contains(actual);
  const bool literal_enclosure = literal_input.contains(actual);
  bool frame = true;
  if (independent_frame != nullptr) {
    if (selected == nullptr) {
      return false;
    }
    Poly projected(actual);
    projected.remove_space_dimensions(*selected);
    frame = projected == *independent_frame;
  }
  const bool valid = actual.OK();
  nout << label << ": integer-hull-contained=" << sound
       << ", monotone=" << monotone << ", literal-enclosure="
       << literal_enclosure << ", independent-frame=" << frame
       << ", OK=" << valid << ", exact-hull-diagnostic="
       << (actual == integer_hull) << '\n';
  return sound && monotone && literal_enclosure && frame && valid;
}

bool
generator_only_fractional_unselected_frame() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(4*A >= 1);
  cs.insert(4*A <= 9);
  cs.insert(3*B == 1);
  const C_Polyhedron input(cs);
  const C_Polyhedron hull = literal_tightening_hull<C_Polyhedron, 2>(
    {{{3, 1}}, {{6, 1}}}, 3);
  C_Polyhedron frame(1);
  frame.add_constraint(3*A == 1);
  Variables_Set selected;
  selected.insert(A);
  bool ok = true;
  for (const Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    Generator_System gs;
    gs.insert(point(3*A + 4*B, 12));
    gs.insert(point(27*A + 4*B, 12));
    C_Polyhedron actual(gs);
    ok = check_selected_tightening(actual, input, hull, &selected, complexity,
                                   "generator-only A levels1,2; B=1/3", &frame)
      && ok;
  }
  return ok;
}

bool
cached_generators_pending_diagonal_cuts() {
  const Variable A(0), B(1);
  Constraint_System frame;
  frame.insert(4*A >= -5);
  frame.insert(4*A <= 11);
  frame.insert(4*B >= -3);
  frame.insert(4*B <= 9);
  Constraint_System cs(frame);
  cs.insert(3*A + 2*B >= 1);
  cs.insert(3*A + 2*B <= 7);
  const C_Polyhedron input(cs);
  const C_Polyhedron hull = literal_tightening_hull<C_Polyhedron, 2>(
    {{{-1, 2}}, {{0, 1}}, {{0, 2}}, {{1, 0}}, {{1, 1}}, {{1, 2}}, {{2, 0}}});
  Variables_Set selected;
  selected.insert(A);
  selected.insert(B);
  bool ok = true;
  for (const Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    C_Polyhedron actual(frame);
    (void) actual.minimized_generators();
    actual.add_constraint(3*A + 2*B >= 1);
    actual.add_constraint(3*A + 2*B <= 7);
    ok = check_selected_tightening(actual, input, hull, &selected, complexity,
                                   "cached box then pending diagonal band") && ok;
  }
  return ok;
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
  DO_TEST(generator_only_fractional_unselected_frame);
  DO_TEST(cached_generators_pending_diagonal_cuts);
END_MAIN
