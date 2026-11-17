/* Test Octagonal_Shape::integer_upper_bound_assign_if_exact().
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
#include <array>
#include <cstdint>
#include <initializer_list>

namespace {

/*!
    @verifies PPL-SPEC-001174
*/
bool
zero_dimensional_exact_hulls_handle_all_degenerate_pairs() {
  Octagonal_Shape<mpz_class> oct_empty(0, EMPTY);
  Octagonal_Shape<mpz_class> oct_universe(0, UNIVERSE);

  // Testing all combinations for 0-dim polyhedra.
  bool ok = true;
  Octagonal_Shape<mpz_class> oct;

  // empty, empty
  oct = oct_empty;
  ok &= oct.integer_upper_bound_assign_if_exact(oct_empty);
  ok &= (oct == oct_empty);
  print_constraints(oct, "*** empty union empty ***");

  // empty, universe
  oct = oct_empty;
  ok &= oct.integer_upper_bound_assign_if_exact(oct_universe);
  ok &= (oct == oct_universe);
  print_constraints(oct, "*** empty union universe ***");

  // universe, empty
  oct = oct_universe;
  ok &= oct.integer_upper_bound_assign_if_exact(oct_empty);
  ok &= (oct == oct_universe);
  print_constraints(oct, "*** universe union empty ***");

  // universe, universe
  oct = oct_universe;
  ok &= oct.integer_upper_bound_assign_if_exact(oct_universe);
  ok &= (oct == oct_universe);
  print_constraints(oct, "*** universe union universe ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
separated_rectangles_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= -2);
  oct1.add_constraint(x <= -1);
  oct1.add_constraint(y >= 0);
  oct1.add_constraint(y <= 2);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 1);
  oct2.add_constraint(x <= 2);
  oct2.add_constraint(y >= 0);
  oct2.add_constraint(y <= 2);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(oct1);

  bool ok = !oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
touching_rectangles_have_exact_hull() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= -2);
  oct1.add_constraint(x <= 0);
  oct1.add_constraint(y >= 0);
  oct1.add_constraint(y <= 2);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 0);
  oct2.add_constraint(x <= 2);
  oct2.add_constraint(y >= 0);
  oct2.add_constraint(y <= 2);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(2, UNIVERSE);
  known_result.add_constraint(x >= -2);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
contained_singleton_has_exact_hull() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x == 0);
  oct1.add_constraint(y == 0);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 0);
  oct2.add_constraint(x <= 2);
  oct2.add_constraint(y >= -2);
  oct2.add_constraint(y <= 2);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(oct2);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
separated_horizontal_components_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= 0);
  oct1.add_constraint(y == 0);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 0);
  oct2.add_constraint(y >= 2);
  oct2.add_constraint(y <= 4);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(oct1);

  bool ok = !oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
crossing_lines_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x == y);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x == 0);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(oct1);

  bool ok = !oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
incomparable_halfspaces_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= y);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 0);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(oct1);

  bool ok = !oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
opposite_difference_halfspaces_cover_universe() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= y);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x <= y);

  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(2, UNIVERSE);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
complementary_difference_cuts_restore_exact_hull() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Octagonal_Shape<mpz_class> oct(3, UNIVERSE);
  oct.add_constraint(x >= 0);
  oct.add_constraint(x <= 2);
  oct.add_constraint(y >= 0);
  oct.add_constraint(y <= 4);
  oct.add_constraint(z >= 0);
  oct.add_constraint(z <= 4);
  oct.add_constraint(x - y <= 2);
  oct.add_constraint(z - y <= 2);

  Octagonal_Shape<mpz_class> oct1(oct);
  oct1.add_constraint(z <= 3);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(oct);
  oct2.add_constraint(x - y <= 1);

  Octagonal_Shape<mpz_class> known_result(oct);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2);

  ok &= (oct1 == oct);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
complementary_four_axis_cuts_restore_exact_hull() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Octagonal_Shape<mpz_class> oct(4, UNIVERSE);
  oct.add_constraint(x - y <= 4);
  oct.add_constraint(z - w <= 4);
  oct.add_constraint(x - w <= 5);
  oct.add_constraint(z <= 0);
  oct.add_constraint(z - y <= 1);
  oct.add_constraint(y + w >= -1);

  Octagonal_Shape<mpz_class> oct1(oct);
  oct1.add_constraint(x - y <= 2);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpz_class> oct2(oct);
  oct2.add_constraint(z - w <= 2);

  Octagonal_Shape<mpz_class> known_result(oct);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == oct);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
high_dimensional_cubes_have_exact_overlap_hull() {
  //  const dimension_type dim = 200;
  const dimension_type dim = 50;
  Constraint_System cs;
  for (dimension_type i = 1; i < dim; ++i) {
    Variable x(i);
    cs.insert(x >= 0);
    cs.insert(x <= 4);
  }

  Variable x(0);

  Octagonal_Shape<mpz_class> hypercube1(cs);
  hypercube1.add_constraint(x >= 0);
  hypercube1.add_constraint(x <= 4);

  Octagonal_Shape<mpz_class> hypercube2(cs);
  hypercube2.add_constraint(x >= 2);
  hypercube2.add_constraint(x <= 6);

  Octagonal_Shape<mpz_class> known_result(cs);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 6);

  bool ok = hypercube1.integer_upper_bound_assign_if_exact(hypercube2);

  ok &= (hypercube1 == known_result);

  print_constraints(hypercube1, "*** hyp1 ***");
  print_constraints(hypercube2, "*** hyp2 ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
adjacent_integer_pieces_fill_difference_cut() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= 0);
  oct1.add_constraint(x <= 3);
  oct1.add_constraint(y >= 0);
  oct1.add_constraint(y <= 2);
  oct1.add_constraint(x - y <= 2);

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 3);
  oct2.add_constraint(x <= 6);
  oct2.add_constraint(y >= 0);
  oct2.add_constraint(y <= 2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(2, UNIVERSE);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 6);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2)
    && (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*
  The following test shows that method
  Octagonal_Shape<T>::integer_upper_bound_assign_if_exact
  is not an upper bound operator (on the domain of rational shapes).
*/
/*!
    @verifies PPL-SPEC-001174
*/
bool
integer_tight_closure_joins_translated_diagonal_strips() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x + y <= 2);
  oct1.add_constraint(x - y <= 2);
  oct1.add_constraint(x + y >= 1);
  oct1.add_constraint(x - y >= 1);

  Octagonal_Shape<mpz_class> oct2(oct1);
  oct2.affine_image(x, x + 2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(2, UNIVERSE);
  known_result.add_constraint(x >= 1);
  known_result.add_constraint(x <= 4);
  known_result.add_constraint(y == 0);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2)
    && (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001174
*/
template <typename T>
bool
check_tight_integer_closure_with_lattice_enumeration() {
  const Variable x(0);
  const Variable y(1);
  const std::array<Linear_Expression, 4> directions = {{x, y, x + y, x - y}};
  const std::array<int, 4> bounds[] = {
    {0, 1, 0, 1}, {1, 2, 1, 2}, {-2, -1, -2, -1},
    {1, 1, 0, 0}, {0, 0, 1, 1}, {-2, 2, -1, 1},
    {-3, -1, 0, 2}, {-1, 3, -2, 0},
    {-4, 4, -4, 4}, {0, 0, -4, 4}
  };
  const Octagonal_Shape<T> empty(2, EMPTY);
  unsigned row = 0;
  for (const auto& b : bounds) {
    Octagonal_Shape<T> original(2);
    original.add_constraint(x >= -2);
    original.add_constraint(x <= 2);
    original.add_constraint(y >= -2);
    original.add_constraint(y <= 2);
    original.add_constraint(x + y >= b[0]);
    original.add_constraint(x + y <= b[1]);
    original.add_constraint(x - y >= b[2]);
    original.add_constraint(x - y <= b[3]);

    // Bagnara, Hill and Zaffanella, "An Improved Tight Closure Algorithm
    // for Integer Octagonal Constraints", VMCAI 2008, Theorems 2 and 3.
    // Tight closure gives the best octagonal bounds of the integer
    // solutions.  Compute these independently by exhaustive enumeration,
    // rather than by reproducing the graph algorithm or its rounding.
    bool has_point = false;
    std::array<int, 4> minima = {{0, 0, 0, 0}};
    std::array<int, 4> maxima = {{0, 0, 0, 0}};
    for (int vx = -2; vx <= 2; ++vx) {
      for (int vy = -2; vy <= 2; ++vy) {
        if (vx + vy < b[0] || vx + vy > b[1]
            || vx - vy < b[2] || vx - vy > b[3])
          continue;
        const std::array<int, 4> values = {{vx, vy, vx + vy, vx - vy}};
        for (unsigned j = 0; j < 4; ++j) {
          if (!has_point || values[j] < minima[j])
            minima[j] = values[j];
          if (!has_point || values[j] > maxima[j])
            maxima[j] = values[j];
        }
        has_point = true;
      }
    }
    Octagonal_Shape<T> expected(2, has_point ? UNIVERSE : EMPTY);
    if (has_point) {
      for (unsigned j = 0; j < 4; ++j) {
        expected.add_constraint(directions[j] >= minima[j]);
        expected.add_constraint(directions[j] <= maxima[j]);
      }
    }

    // Exercise both cold and cached closure, including the case where
    // all unary bounds are already even and no propagation is required.
    for (bool warm : {false, true}) {
      Octagonal_Shape<T> input(original);
      if (warm) {
        (void)input.is_empty();
      }
      // Joining with empty invokes tight closure in either operand order.
      Octagonal_Shape<T> forward(input), reverse(empty), alias(input);
      if (!forward.integer_upper_bound_assign_if_exact(empty)
          || forward != expected
          || !reverse.integer_upper_bound_assign_if_exact(input)
          || reverse != expected || input != original
          || !alias.integer_upper_bound_assign_if_exact(alias)
          || alias != expected
          // Tight closure must also be idempotent.
          || !forward.integer_upper_bound_assign_if_exact(empty)
          || forward != expected || !forward.OK() || !reverse.OK()
          || !alias.OK()) {
        nout << "Wrong enumerated integer hull for bounds row " << row
             << ", warm=" << warm << ", type=" << typeid(T).name() << endl;
        return false;
      }
    }
    ++row;
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
tight_integer_closure_matches_exhaustive_lattice_enumeration() {
  return check_tight_integer_closure_with_lattice_enumeration<mpz_class>()
    && check_tight_integer_closure_with_lattice_enumeration<std::int8_t>()
    && check_tight_integer_closure_with_lattice_enumeration<std::int16_t>()
    && check_tight_integer_closure_with_lattice_enumeration<std::int32_t>()
    && check_tight_integer_closure_with_lattice_enumeration<std::int64_t>();
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
integer_hull_handles_empty_and_nonintegral_singleton_operands() {
  const Variable x(0);
  const Variable y(1);
  Octagonal_Shape<mpz_class> target(2);
  target.add_constraint(x + y >= 1);
  target.add_constraint(x + y <= 2);
  target.add_constraint(x - y >= 1);
  target.add_constraint(x - y <= 2);
  Octagonal_Shape<mpz_class> expected(2);
  expected.add_constraint(x >= 1);
  expected.add_constraint(x <= 2);
  expected.add_constraint(y == 0);

  for (unsigned i = 0; i < 2; ++i) {
    Octagonal_Shape<mpz_class> no_integer_points(2);
    if (i == 0) {
      // Rationally nonempty, but x = y = 1/2 is not integral.
      no_integer_points.add_constraint(x + y == 1);
      no_integer_points.add_constraint(x - y == 0);
    }
    else {
      // Rationally empty, but not yet closed: detect the contradiction
      // during the join rather than passing an already marked empty.
      no_integer_points.add_constraint(x + y <= 0);
      no_integer_points.add_constraint(x + y >= 1);
    }
    Octagonal_Shape<mpz_class> forward(target);
    Octagonal_Shape<mpz_class> reverse(no_integer_points);
    if (!forward.integer_upper_bound_assign_if_exact(no_integer_points)
        || forward != expected
        || !reverse.integer_upper_bound_assign_if_exact(target)
        || reverse != expected) {
      nout << "Wrong join with integer-infeasible operand " << i << endl;
      return false;
    }
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
odd_unary_bounds_tighten_in_opposite_directions() {
  const Variable x(0);
  const Variable y(1);
  Octagonal_Shape<mpz_class> original(3);
  original.add_constraint(2*x <= 1);
  original.add_constraint(2*y >= 3);
  Octagonal_Shape<mpz_class> expected(3);
  expected.add_constraint(x <= 0);
  expected.add_constraint(y >= 2);
  const Octagonal_Shape<mpz_class> empty(3, EMPTY);
  // Positive and negative odd unary bounds tighten in opposite
  // directions.  The opposite bounds and the third variable stay free.
  return original.integer_upper_bound_assign_if_exact(empty)
    && original == expected;
}



// Evaluate literal constraints on a small lattice, rather than using the
// integer octagonal closure or exact-join algorithm as the reference.
/*!
  @verifies PPL-SPEC-001174
*/
bool
lattice_satisfies(const Constraint_System& cs, int a, int b, int c) {
  const std::array<int, 3> point_values = {{a, b, c}};
  if (cs.space_dimension() > point_values.size())
    return false;
  for (const Constraint& constraint : cs) {
    Coefficient value = constraint.inhomogeneous_term();
    for (dimension_type i = 0; i < constraint.space_dimension(); ++i)
      value += constraint.coefficient(Variable(i))*point_values.at(i);
    if (constraint.is_equality() ? value != 0 : value < 0)
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001174
*/
bool
integer_join_oracle(const Constraint_System& left_cs,
                    const Constraint_System& right_cs,
                    const Constraint_System& hull_cs, bool exact) {
  const Variable A(0), B(1), C(2);
  const std::array<Linear_Expression, 9> directions
    = {{A, B, C, A+B, A-B, A+C, A-C, B+C, B-C}};
  std::array<int, 9> minima = {{}}, maxima = {{}};
  bool found = false, missing_point = false;
  for (int a = -2; a <= 2; ++a) {
    for (int b = -2; b <= 2; ++b) {
      for (int c = -2; c <= 2; ++c) {
        const bool in_union = lattice_satisfies(left_cs, a, b, c)
          || lattice_satisfies(right_cs, a, b, c);
        const bool in_hull = lattice_satisfies(hull_cs, a, b, c);
        if (in_union && !in_hull)
          return false;
        missing_point = (in_hull && !in_union) || missing_point;
        if (!in_union)
          continue;
        const std::array<int, 9> values
          = {{a, b, c, a+b, a-b, a+c, a-c, b+c, b-c}};
        for (std::size_t i = 0; i < values.size(); ++i) {
          if (!found || values.at(i) < minima.at(i))
            minima.at(i) = values.at(i);
          if (!found || values.at(i) > maxima.at(i))
            maxima.at(i) = values.at(i);
        }
        found = true;
      }
    }
  }
  if (!found || exact != !missing_point)
    return false;
  const C_Polyhedron hull(hull_cs);
  std::size_t i = 0;
  for (const Linear_Expression& direction : directions) {
    Coefficient ln, ld, un, ud;
    bool minimum = false, maximum = false;
    if (!hull.minimize(direction, ln, ld, minimum)
        || !hull.maximize(direction, un, ud, maximum)
        || !minimum || !maximum
        || ln != minima.at(i)*ld || un != maxima.at(i)*ud)
      return false;
    // These three coordinate extrema prove that the finite enumeration
    // also covers all lattice points of the literal hull.
    if (i < 3 && (minima.at(i) < -2 || maxima.at(i) > 2))
      return false;
    ++i;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001174
*/
bool
check_integer_join(const char* label, const Constraint_System& left_cs,
                   const Constraint_System& right_cs,
                   const Constraint_System& hull_cs, bool exact) {
  const C_Polyhedron left(left_cs), right(right_cs), hull(hull_cs);
  const bool oracle_ok = integer_join_oracle(left_cs, right_cs, hull_cs, exact);
  Octagonal_Shape<mpz_class> forward(left_cs), right_donor(right_cs);
  Octagonal_Shape<mpz_class> reverse(right_cs), left_donor(left_cs);
  const bool forward_exact
    = forward.integer_upper_bound_assign_if_exact(right_donor);
  const bool reverse_exact
    = reverse.integer_upper_bound_assign_if_exact(left_donor);
  const bool geometry_ok
    = C_Polyhedron(forward.constraints()) == (exact ? hull : left)
      && C_Polyhedron(reverse.constraints()) == (exact ? hull : right)
      && C_Polyhedron(left_donor.constraints()) == left
      && C_Polyhedron(right_donor.constraints()) == right;
  nout << label << ": exact=" << forward_exact << '/' << reverse_exact
       << ", oracle_ok=" << oracle_ok << ", geometry_ok=" << geometry_ok
       << '\n';
  return oracle_ok && geometry_ok && forward_exact == exact
    && reverse_exact == exact && forward.OK() && reverse.OK()
    && left_donor.OK() && right_donor.OK();
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
integer_join_adjacent_layers() {
  const Variable A(0), B(1), C(2);
  Constraint_System hull_cs;
  hull_cs.insert(A >= 0);
  hull_cs.insert(A <= 1);
  hull_cs.insert(B >= -1);
  hull_cs.insert(B <= 1);
  hull_cs.insert(C >= -1);
  hull_cs.insert(C <= 1);
  Constraint_System left_cs(hull_cs), right_cs(hull_cs);
  left_cs.insert(A == 0);
  right_cs.insert(A == 1);
  // Every integral coordinate in [0,1] lies on one of the two layers.
  return check_integer_join("adjacent integral layers", left_cs, right_cs,
                            hull_cs, true);
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
integer_join_opposite_parity_endpoints() {
  const Variable A(0), B(1), C(2);
  Constraint_System hull_cs;
  hull_cs.insert(A >= 0);
  hull_cs.insert(A <= 1);
  hull_cs.insert(B >= 0);
  hull_cs.insert(B <= 1);
  hull_cs.insert(A+B == 1);
  hull_cs.insert(C >= -1);
  hull_cs.insert(C <= 1);
  Constraint_System left_cs(hull_cs), right_cs(hull_cs);
  left_cs.insert(A-B == 1);
  right_cs.insert(A-B == -1);
  // A+B and A-B have the same parity on the integer lattice. The
  // rational middle A=B=1/2 introduces no additional integral point.
  return check_integer_join("opposite parity endpoints", left_cs, right_cs,
                            hull_cs, true);
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
integer_join_ordered_cube_edges() {
  const Variable A(0), B(1), C(2);
  Constraint_System frame;
  for (const Variable& v : {A, B, C}) {
    frame.insert(v >= 0);
    frame.insert(v <= 1);
  }
  Constraint_System left_cs(frame), right_cs(frame), hull_cs(frame);
  left_cs.insert(A+B <= 0);
  right_cs.insert(A+C >= 2);
  hull_cs.insert(B <= A);
  hull_cs.insert(A <= C);
  // The ordered binary triples are exactly 000,001,101,111; the
  // two input edges already contain all four of them.
  return check_integer_join("ordered cube edges", left_cs, right_cs,
                            hull_cs, true);
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
integer_join_diagonal_gap() {
  const Variable A(0), B(1), C(2);
  Constraint_System hull_cs;
  hull_cs.insert(A >= 0);
  hull_cs.insert(A <= 2);
  hull_cs.insert(A-B == 0);
  hull_cs.insert(C-A == 0);
  Constraint_System left_cs(hull_cs), right_cs(hull_cs);
  left_cs.insert(A == 0);
  right_cs.insert(A == 2);
  // The integer midpoint (1,1,1) is in the smallest octagon, but
  // in neither input singleton. Failure must preserve both operands.
  return check_integer_join("diagonal integral gap", left_cs, right_cs,
                            hull_cs, false);
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
integer_join_binary_pigeonhole_cover() {
  const Variable A(0), B(1), C(2);
  Constraint_System hull_cs;
  for (const Variable& v : {A, B, C}) {
    hull_cs.insert(v >= 0);
    hull_cs.insert(v <= 1);
  }
  Constraint_System left_cs(hull_cs), right_cs(hull_cs);
  left_cs.insert(B <= A);
  right_cs.insert(C <= B);
  // An omitted lattice point would require A<B<C with three strictly
  // increasing binary values. Rational points can still violate both.
  return check_integer_join("binary pigeonhole cover", left_cs, right_cs,
                            hull_cs, true);
}


// The literal integer generators certify that each rational frame is the
// convex hull of its integer points. The complement of the two cuts is tested
// with ordinary NNC polyhedra, independently of the integer join criterion.
/*!
  @verifies PPL-SPEC-001174
*/
bool
check_weighted_integer_cover(const char* label,
                             const Constraint_System& hull_cs,
                             const Generator_System& integer_generators,
                             const Linear_Expression& first_cut,
                             const Linear_Expression& second_cut) {
  Constraint_System left_cs(hull_cs), right_cs(hull_cs);
  left_cs.insert(first_cut <= 0);
  right_cs.insert(second_cut <= 0);
  const C_Polyhedron hull(hull_cs), generated(integer_generators);
  const C_Polyhedron left(left_cs), right(right_cs);
  C_Polyhedron convex_union(left);
  convex_union.poly_hull_assign(right);
  NNC_Polyhedron missing(hull);
  missing.add_constraint(first_cut > 0);
  missing.add_constraint(second_cut > 0);
  const bool oracle_ok = !hull.is_empty() && !left.is_empty()
    && !right.is_empty() && generated == hull && convex_union == hull
    && missing.is_empty();

  Octagonal_Shape<mpz_class> forward(left_cs), right_donor(right_cs);
  Octagonal_Shape<mpz_class> reverse(right_cs), left_donor(left_cs);
  const bool forward_exact
    = forward.integer_upper_bound_assign_if_exact(right_donor);
  const bool reverse_exact
    = reverse.integer_upper_bound_assign_if_exact(left_donor);
  const bool geometry_ok
    = C_Polyhedron(forward.constraints()) == hull
      && C_Polyhedron(reverse.constraints()) == hull
      && C_Polyhedron(left_donor.constraints()) == left
      && C_Polyhedron(right_donor.constraints()) == right;
  nout << label << ": exact=" << forward_exact << '/' << reverse_exact
       << ", oracle_ok=" << oracle_ok << ", geometry_ok=" << geometry_ok
       << '\n';
  return oracle_ok && geometry_ok && forward_exact && reverse_exact
    && forward.OK() && reverse.OK() && left_donor.OK() && right_donor.OK();
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
integer_weighted_cover_lower_unary() {
  const Variable A(3), B(0), C(2), D(1);
  Constraint_System hull_cs;
  hull_cs.insert(A-D <= 0);
  hull_cs.insert(A+C <= 0);
  hull_cs.insert(B >= 0);
  Generator_System generators;
  generators.insert(point());
  generators.insert(line(A-C+D));
  generators.insert(ray(B));
  generators.insert(ray(-C));
  generators.insert(ray(D));
  // Every point is (t,b,-t-c,t+d), with b,c,d>=0. The generators
  // are integral, and 2(A-B)+(C-D)<=0 covers the integer frame too.
  return check_weighted_integer_cover("integer weighted lower cover", hull_cs,
                                       generators, A-B, C-D);
}

/*!
    @verifies PPL-SPEC-001174
*/
bool
integer_weighted_cover_second_upper_unary() {
  const Variable A(3), B(0), C(2), D(1);
  Constraint_System hull_cs;
  hull_cs.insert(A-D <= 0);
  hull_cs.insert(-B-D <= 0);
  hull_cs.insert(C <= 0);
  Generator_System generators;
  generators.insert(point());
  generators.insert(line(A-B+D));
  generators.insert(ray(-A));
  generators.insert(ray(B));
  generators.insert(ray(-C));
  // Every point is (t-d,-t+b,-c,t), with b,c,d>=0. All generator
  // coordinates are integral, and (A-B)+2(C-D)<=0 covers this frame.
  return check_weighted_integer_cover("integer weighted second cover", hull_cs,
                                       generators, A-B, C-D);
}


/*! @verifies PPL-SPEC-001174 Checks gaps and adjacent integer pieces whose
    distinguishing facets cross packed-word boundaries. */
bool
integer_join_checks_high_coordinate_facets_and_cycles() {
  for (dimension_type dim : {33U, 65U}) {
    const Variable last(dim - 1), previous(dim - 2);
    for (bool tied : {false, true}) {
      Octagonal_Shape<mpz_class> frame(dim, UNIVERSE);
      for (dimension_type i = 0; i < dim; ++i) {
        frame.add_constraint(Variable(i) >= 0);
        frame.add_constraint(Variable(i) <= 4);
      }
      if (tied) {
        frame.add_constraint(previous == last);
      }
      Octagonal_Shape<mpz_class> left(frame), right(frame);
      left.add_constraint(last <= 1);
      right.add_constraint(last >= 3);
      const Octagonal_Shape<mpz_class> saved_left(left), saved_right(right);
      if (left.integer_upper_bound_assign_if_exact(right)
          || left != saved_left || right != saved_right) {
        return false;
      }
      left = frame;
      right = frame;
      left.add_constraint(last <= 1);
      right.add_constraint(last >= 2);
      const Octagonal_Shape<mpz_class> saved_touching_right(right);
      if (!left.integer_upper_bound_assign_if_exact(right) || left != frame
          || right != saved_touching_right || !left.OK() || !right.OK()) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(integer_join_checks_high_coordinate_facets_and_cycles);
  DO_TEST(zero_dimensional_exact_hulls_handle_all_degenerate_pairs);
  DO_TEST(separated_rectangles_reject_exact_hull);
  DO_TEST(touching_rectangles_have_exact_hull);
  DO_TEST(contained_singleton_has_exact_hull);
  DO_TEST(separated_horizontal_components_reject_exact_hull);
  DO_TEST(crossing_lines_reject_exact_hull);
  DO_TEST(incomparable_halfspaces_reject_exact_hull);
  DO_TEST(opposite_difference_halfspaces_cover_universe);
  DO_TEST(complementary_difference_cuts_restore_exact_hull);
  DO_TEST(complementary_four_axis_cuts_restore_exact_hull);
  DO_TEST(high_dimensional_cubes_have_exact_overlap_hull);
  DO_TEST(adjacent_integer_pieces_fill_difference_cut);
  DO_TEST(integer_tight_closure_joins_translated_diagonal_strips);
  DO_TEST(tight_integer_closure_matches_exhaustive_lattice_enumeration);
  DO_TEST(integer_hull_handles_empty_and_nonintegral_singleton_operands);
  DO_TEST(odd_unary_bounds_tighten_in_opposite_directions);
  DO_TEST(integer_join_adjacent_layers);
  DO_TEST(integer_join_opposite_parity_endpoints);
  DO_TEST(integer_join_ordered_cube_edges);
  DO_TEST(integer_join_diagonal_gap);
  DO_TEST(integer_join_binary_pigeonhole_cover);
  DO_TEST(integer_weighted_cover_lower_unary);
  DO_TEST(integer_weighted_cover_second_upper_unary);
END_MAIN
