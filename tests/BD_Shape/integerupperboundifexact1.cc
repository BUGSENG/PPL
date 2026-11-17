/* Test BD_Shape::integer_upper_bound_assign_if_exact().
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
#include <limits>
#include <initializer_list>

namespace {

/*! @verifies PPL-SPEC-001099 */
bool
zero_dimensional_integer_hulls_handle_all_degenerate_pairs() {
  BD_Shape<mpz_class> bds_empty(0, EMPTY);
  BD_Shape<mpz_class> bds_universe(0, UNIVERSE);

  // Testing all combinations for 0-dim polyhedra.
  bool ok = true;
  BD_Shape<mpz_class> bds;

  // empty, empty
  bds = bds_empty;
  ok &= bds.integer_upper_bound_assign_if_exact(bds_empty);
  ok &= (bds == bds_empty);
  print_constraints(bds, "*** empty union empty ***");

  // empty, universe
  bds = bds_empty;
  ok &= bds.integer_upper_bound_assign_if_exact(bds_universe);
  ok &= (bds == bds_universe);
  print_constraints(bds, "*** empty union universe ***");

  // universe, empty
  bds = bds_universe;
  ok &= bds.integer_upper_bound_assign_if_exact(bds_empty);
  ok &= (bds == bds_universe);
  print_constraints(bds, "*** universe union empty ***");

  // universe, universe
  bds = bds_universe;
  ok &= bds.integer_upper_bound_assign_if_exact(bds_universe);
  ok &= (bds == bds_universe);
  print_constraints(bds, "*** universe union universe ***");

  return ok;
}

/*! @verifies PPL-SPEC-001099 */
bool
separated_integer_rectangles_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  BD_Shape<mpz_class> bds1(2, UNIVERSE);
  bds1.add_constraint(x >= -2);
  bds1.add_constraint(x <= -1);
  bds1.add_constraint(y >= 0);
  bds1.add_constraint(y <= 2);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpz_class> bds2(2, UNIVERSE);
  bds2.add_constraint(x >= 1);
  bds2.add_constraint(x <= 2);
  bds2.add_constraint(y >= 0);
  bds2.add_constraint(y <= 2);

  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpz_class> known_result(bds1);

  bool ok = !bds1.integer_upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1,
                    "*** bds1.integer_upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001099 */
bool
touching_integer_rectangles_have_exact_hull() {
  Variable x(0);
  Variable y(1);

  BD_Shape<mpz_class> bds1(2, UNIVERSE);
  bds1.add_constraint(x >= -2);
  bds1.add_constraint(x <= 0);
  bds1.add_constraint(y >= 0);
  bds1.add_constraint(y <= 2);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpz_class> bds2(2, UNIVERSE);
  bds2.add_constraint(x >= 0);
  bds2.add_constraint(x <= 2);
  bds2.add_constraint(y >= 0);
  bds2.add_constraint(y <= 2);

  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpz_class> known_result(2, UNIVERSE);
  known_result.add_constraint(x >= -2);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);

  bool ok = bds1.integer_upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1,
                    "*** bds1.integer_upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001099 */
bool
contained_singleton_has_exact_integer_hull() {
  Variable x(0);
  Variable y(1);

  BD_Shape<mpz_class> bds1(2, UNIVERSE);
  bds1.add_constraint(x == 0);
  bds1.add_constraint(y == 0);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpz_class> bds2(2, UNIVERSE);
  bds2.add_constraint(x >= 0);
  bds2.add_constraint(x <= 2);
  bds2.add_constraint(y >= -2);
  bds2.add_constraint(y <= 2);

  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpz_class> known_result(bds2);

  bool ok = bds1.integer_upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1,
                    "*** bds1.integer_upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001099 */
bool
separated_horizontal_integer_components_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  BD_Shape<mpz_class> bds1(2, UNIVERSE);
  bds1.add_constraint(x >= 0);
  bds1.add_constraint(y == 0);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpz_class> bds2(2, UNIVERSE);
  bds2.add_constraint(x >= 0);
  bds2.add_constraint(y >= 2);
  bds2.add_constraint(y <= 4);

  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpz_class> known_result(bds1);

  bool ok = !bds1.integer_upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1,
                    "*** bds1.integer_upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001099 */
bool
crossing_integer_lines_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  BD_Shape<mpz_class> bds1(2, UNIVERSE);
  bds1.add_constraint(x == y);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpz_class> bds2(2, UNIVERSE);
  bds2.add_constraint(x == 0);

  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpz_class> known_result(bds1);

  bool ok = !bds1.integer_upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1,
                    "*** bds1.integer_upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001099 */
bool
incomparable_integer_halfspaces_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  BD_Shape<mpz_class> bds1(2, UNIVERSE);
  bds1.add_constraint(x >= y);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpz_class> bds2(2, UNIVERSE);
  bds2.add_constraint(x >= 0);

  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpz_class> known_result(bds1);

  bool ok = !bds1.integer_upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1,
                    "*** bds1.integer_upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001099 */
bool
opposite_integer_difference_halfspaces_cover_universe() {
  Variable x(0);
  Variable y(1);

  BD_Shape<mpz_class> bds1(2, UNIVERSE);
  bds1.add_constraint(x >= y);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpz_class> bds2(2, UNIVERSE);
  bds2.add_constraint(x <= y);

  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpz_class> known_result(2, UNIVERSE);

  bool ok = bds1.integer_upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1,
                    "*** bds1.integer_upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001099 */
bool
complementary_integer_cuts_restore_exact_hull() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  BD_Shape<mpz_class> bds(3, UNIVERSE);
  bds.add_constraint(x >= 0);
  bds.add_constraint(x <= 2);
  bds.add_constraint(y >= 0);
  bds.add_constraint(y <= 4);
  bds.add_constraint(z >= 0);
  bds.add_constraint(z <= 4);
  bds.add_constraint(x - y <= 2);
  bds.add_constraint(z - y <= 2);

  BD_Shape<mpz_class> bds1(bds);
  bds1.add_constraint(z <= 3);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpz_class> bds2(bds);
  bds2.add_constraint(x - y <= 1);

  bool ok = bds1.integer_upper_bound_assign_if_exact(bds2);

  ok &= (bds1 == bds);

  print_constraints(bds1,
                    "*** bds1.integer_upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001099 */
bool
high_dimensional_integer_cubes_have_exact_overlap_hull() {
  // const dimension_type dim = 500;
  const dimension_type dim = 50;
  Constraint_System cs;
  for (dimension_type i = 1; i < dim; ++i) {
    Variable x(i);
    cs.insert(x >= 0);
    cs.insert(x <= 4);
  }

  Variable x(0);

  BD_Shape<mpz_class> hypercube1(cs);
  hypercube1.add_constraint(x >= 0);
  hypercube1.add_constraint(x <= 4);

  BD_Shape<mpz_class> hypercube2(cs);
  hypercube2.add_constraint(x >= 2);
  hypercube2.add_constraint(x <= 6);

  BD_Shape<mpz_class> known_result(cs);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 6);

  bool ok = hypercube1.integer_upper_bound_assign_if_exact(hypercube2);

  ok &= (hypercube1 == known_result);

  print_constraints(hypercube1, "*** hyp1 ***");
  print_constraints(hypercube2, "*** hyp2 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001099 */
bool
adjacent_integer_pieces_fill_difference_cut() {
  Variable x(0);
  Variable y(1);

  BD_Shape<mpz_class> bds1(2, UNIVERSE);
  bds1.add_constraint(x >= 0);
  bds1.add_constraint(x <= 3);
  bds1.add_constraint(y >= 0);
  bds1.add_constraint(y <= 2);
  bds1.add_constraint(x - y <= 2);

  BD_Shape<mpz_class> bds2(2, UNIVERSE);
  bds2.add_constraint(x >= 3);
  bds2.add_constraint(x <= 6);
  bds2.add_constraint(y >= 0);
  bds2.add_constraint(y <= 2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpz_class> known_result(2, UNIVERSE);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 6);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);

  bool ok = bds1.integer_upper_bound_assign_if_exact(bds2);

  ok &= (bds1 == known_result);

  print_constraints(bds1,
                    "*** bds1.integer_upper_bound_assign_if_exact(bds2) ***");
  return ok;
}


/*! @verifies PPL-SPEC-001099 */
bool
exact_integer_hull_discovers_overflow_hidden_emptiness() {
  const Variable A(0), B(1), C(2), D(3);
  BD_Shape<int8_t> empty(4);
  empty.add_constraint(A-C <= 64);
  empty.add_constraint(C-B <= 64);
  empty.add_constraint(B-D <= -64);
  empty.add_constraint(D-A <= -65);
  // These four bounds sum to -1. Native closure can miss the contradiction
  // after bounded arithmetic overflows; exact reduction must discover it.
  if (!Rational_Reference::Polyhedron(empty).is_empty())
    return false;
  BD_Shape<int8_t> nonempty(4);
  nonempty.add_constraint(A >= 0);
  nonempty.add_constraint(A <= 1);
  nonempty.add_constraint(B-C == 2);
  const Rational_Reference::Polyhedron expected(nonempty);
  for (bool reverse : {false, true}) {
    BD_Shape<int8_t> x(reverse ? nonempty : empty);
    const BD_Shape<int8_t> y(reverse ? empty : nonempty);
    if (!x.integer_upper_bound_assign_if_exact(y) || !x.OK()
        || Rational_Reference::Polyhedron(x) != expected)
      return false;
  }
  BD_Shape<int8_t> both(empty);
  return both.integer_upper_bound_assign_if_exact(empty) && both.OK()
    && Rational_Reference::Polyhedron(both).is_empty();
}

/*!
  @verifies PPL-SPEC-001099
*/
template <typename T>
bool
check_integer_join_bounds(const char* label, unsigned kind) {
  using Reference = Rational_Reference::Polyhedron;
  const unsigned exponent = std::numeric_limits<T>::is_bounded
    ? std::numeric_limits<T>::digits - 2 : 1023;
  const mpz_class h = mpz_class(1) << exponent;
  const mpz_class large = 2 * h;
  const Variable A(0), B(1);
  bool ok = true;
  if (kind == 0) {
    for (int distance : {1, 2}) for (bool reverse : {false, true}) {
      Reference left(1), right(1), hull(1);
      left.add_bound(A, EQUAL, h);
      right.add_bound(A, EQUAL, h + distance);
      hull.add_bound(A, GREATER_OR_EQUAL, h);
      hull.add_bound(A, LESS_OR_EQUAL, h + distance);
      const Reference before_x(reverse ? right : left);
      const Reference before_y(reverse ? left : right);
      auto x = before_x.template bd_shape<T>();
      const auto y = before_y.template bd_shape<T>();
      const bool exact_inputs = Reference(x) == before_x
        && Reference(y) == before_y;
      const bool answer = x.integer_upper_bound_assign_if_exact(y);
      const bool expected = distance == 1;
      const bool correct = answer == expected
        && Reference(x) == (expected ? hull : before_x)
        && Reference(y) == before_y && x.OK() && y.OK() && exact_inputs;
      nout << label << ": integer_points distance=" << distance
           << ", reverse=" << reverse << ", expected=" << expected
           << ", answer=" << answer << ", pass=" << correct << '\n';
      ok = correct && ok;
    }
  }
  if (kind == 1) {
    for (bool capped : {false, true}) for (bool reverse : {false, true}) {
      Reference left(2), right(2);
      left.add_bound(A, LESS_OR_EQUAL, large);
      right.add_bound(B, LESS_OR_EQUAL, large);
      if (capped) {
        left.add_bound(B, LESS_OR_EQUAL, mpq_class(large) * 3 / 2);
        right.add_bound(A, LESS_OR_EQUAL, mpq_class(large) * 3 / 2);
      }
      const Reference before_x(reverse ? right : left);
      const Reference before_y(reverse ? left : right);
      auto x = before_x.template bd_shape<T>();
      const auto y = before_y.template bd_shape<T>();
      const bool exact_inputs = Reference(x) == before_x
        && Reference(y) == before_y;
      const bool answer = x.integer_upper_bound_assign_if_exact(y);
      // (large,large+2) and (large+2,large) have an integral midpoint
      // outside both operands, with or without the caps.
      const bool correct = !answer && Reference(x) == before_x
        && Reference(y) == before_y && x.OK() && y.OK() && exact_inputs;
      nout << label << ": integer_overflow capped=" << capped
           << ", reverse=" << reverse << ", answer=" << answer
           << ", pass=" << correct << '\n';
      ok = correct && ok;
    }
  }
  if (kind == 2) {
    for (bool reverse : {false, true}) {
      Reference left(2), right(2);
      const mpq_class cap = mpq_class(large) * 3 / 2;
      left.add_bound(A, LESS_OR_EQUAL, large);
      left.add_bound(B, LESS_OR_EQUAL, cap);
      right.add_bound(A, LESS_OR_EQUAL, cap);
      right.add_bound(B, LESS_OR_EQUAL, large - 1);
      const Reference before_x(reverse ? right : left);
      const Reference before_y(reverse ? left : right);
      auto x = before_x.template bd_shape<T>();
      const auto y = before_y.template bd_shape<T>();
      const bool exact_inputs = Reference(x) == before_x
        && Reference(y) == before_y;
      const bool answer = x.integer_upper_bound_assign_if_exact(y);
      // (large,large+1) and (large+2,large-1) have the integral
      // midpoint (large+1,large), violating both selected owners.
      const bool correct = !answer && Reference(x) == before_x
        && Reference(y) == before_y && x.OK() && y.OK() && exact_inputs;
      nout << label << ": integer_offset_overflow reverse=" << reverse
           << ", answer=" << answer << ", pass=" << correct << '\n';
      ok = correct && ok;
    }
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001099
*/
bool
integer_join_adjacent_and_separated_points() {
  return check_integer_join_bounds<mpz_class>("mpz", 0)
    && check_integer_join_bounds<int>("int", 0)
    && check_integer_join_bounds<long long>("long long", 0);
}

/*!
  @verifies PPL-SPEC-001099
*/
bool
integer_join_overflowed_owners() {
  return check_integer_join_bounds<mpz_class>("mpz", 1)
    && check_integer_join_bounds<int>("int", 1)
    && check_integer_join_bounds<long long>("long long", 1);
}

/*!
  @verifies PPL-SPEC-001099
*/
bool
integer_join_overflowed_offset() {
  return check_integer_join_bounds<mpz_class>("mpz", 2)
    && check_integer_join_bounds<int>("int", 2)
    && check_integer_join_bounds<long long>("long long", 2);
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_integer_hulls_handle_all_degenerate_pairs);
  DO_TEST(separated_integer_rectangles_reject_exact_hull);
  DO_TEST(touching_integer_rectangles_have_exact_hull);
  DO_TEST(contained_singleton_has_exact_integer_hull);
  DO_TEST(separated_horizontal_integer_components_reject_exact_hull);
  DO_TEST(crossing_integer_lines_reject_exact_hull);
  DO_TEST(incomparable_integer_halfspaces_reject_exact_hull);
  DO_TEST(opposite_integer_difference_halfspaces_cover_universe);
  DO_TEST(complementary_integer_cuts_restore_exact_hull);
  DO_TEST(high_dimensional_integer_cubes_have_exact_overlap_hull);
  DO_TEST(adjacent_integer_pieces_fill_difference_cut);
  DO_TEST(exact_integer_hull_discovers_overflow_hidden_emptiness);
  DO_TEST(integer_join_adjacent_and_separated_points);
  DO_TEST(integer_join_overflowed_owners);
  DO_TEST(integer_join_overflowed_offset);
END_MAIN
