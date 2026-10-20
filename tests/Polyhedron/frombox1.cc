/* Test C_Polyhedron::C_Polyhedron(const Box<Interval>&)
   and NNC_Polyhedron::NNC_Polyhedron(const Box<Interval>&).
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

// Constructs the polyhedron { x >= 0, x <= 1/2, y >= 0 }
// from the corresponding box.
bool
convert_fractional_box_strip() {
  Variable x(0);
  Variable y(1);

  Rational_Box box(2);
  box.add_constraint(x >= 0);
  box.add_constraint(2*x <= 1);
  box.add_constraint(y >= 0);

  C_Polyhedron ph(box);


  C_Polyhedron known_ph(box.space_dimension());
  known_ph.add_constraint(x >= 0);
  known_ph.add_constraint(2*x <= 1);
  known_ph.add_constraint(y >= 0);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// The box is the xy plane.
bool
convert_universal_box() {
  Rational_Box box(2);

  C_Polyhedron ph(box);

  C_Polyhedron known_ph(box.space_dimension());

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// This box is the closed +ve quadrant.
bool
convert_positive_quadrant_box() {
  Variable x(0);
  Variable y(1);

  Rational_Box box(2);
  box.add_constraint(x >= 0);
  box.add_constraint(y >= 0);

  C_Polyhedron ph(box);

  C_Polyhedron known_ph(box.space_dimension());
  known_ph.add_constraint(x >= 0);
  known_ph.add_constraint(y >= 0);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// A bounded box in 2D.
bool
convert_bounded_rational_box() {
  Variable x(0);
  Variable y(1);


  Rational_Box box(2);
  box.add_constraint(3*x >= -2);
  box.add_constraint(x <= 4);
  box.add_constraint(y >= -10);
  box.add_constraint(3*y <= 12);

  C_Polyhedron ph(box);

  C_Polyhedron known_ph(box.space_dimension());
  known_ph.add_constraint(3*x >= -2);
  known_ph.add_constraint(x <= 4);
  known_ph.add_constraint(y <= 4);
  known_ph.add_constraint(y >= -10);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// An unbounded closed box in 4D but bounded in 2D.
bool
convert_partly_bounded_four_dimensional_box() {
  Variable x(1);
  Variable y(2);
  Variable z(3);

  Rational_Box box(4);
  box.add_constraint(3*x >= -2);
  box.add_constraint(x <= 4);
  box.add_constraint(y >= -10);
  box.add_constraint(3*y <= 12);
  box.add_constraint(3*z >= 15);

  C_Polyhedron ph(box);

  C_Polyhedron known_ph(box.space_dimension());
  known_ph.add_constraint(3*x >= -2);
  known_ph.add_constraint(x <= 4);
  known_ph.add_constraint(y <= 4);
  known_ph.add_constraint(y >= -10);
  known_ph.add_constraint(z >= 5);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// A zero-dimensional box.
bool
convert_zero_dimensional_box() {
  Rational_Box box(0);

  C_Polyhedron ph(box);

  C_Polyhedron known_ph;

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// An empty closed box in 2D.
bool
convert_empty_box() {
  Rational_Box box(2);
  box.set_empty();

  C_Polyhedron ph(box);

  C_Polyhedron known_ph(2, EMPTY);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// A single point.
bool
convert_singleton_box() {
  Variable x(0);
  Variable y(1);

  Rational_Box box(2);
  box.add_constraint(x == 2);
  box.add_constraint(y == 4);

  C_Polyhedron ph(box);

  C_Polyhedron known_ph(box.space_dimension());
  known_ph.add_constraint(x == 2);
  known_ph.add_constraint(y == 4);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// A closed unit square.
bool
convert_closed_unit_box() {
  Variable x(0);
  Variable y(1);

  Rational_Box box(2);
  box.add_constraint(x >= 0);
  box.add_constraint(x <= 1);
  box.add_constraint(y >= 0);
  box.add_constraint(y <= 1);

  C_Polyhedron ph(box);

  Constraint_System known_cs;
  known_cs.insert(x >= 0);
  known_cs.insert(x <= 1);
  known_cs.insert(y >= 0);
  known_cs.insert(y <= 1);

  C_Polyhedron known_ph(known_cs);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph generators ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}


// A nonempty product of intervals has a closed hull obtained by relaxing
// each strict endpoint.  The NNC conversion retains the strict endpoints.
// Both expected systems below are written from the literal rational cuts.
bool
check_rational_box_conversion(const Rational_Box& box,
                              const Constraint_System& expected) {
  const Rational_Box original(box);
  const Complexity_Class complexities[] = {
    POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY
  };
  C_Polyhedron known(box.space_dimension());
  known.add_constraints(expected);
  for (const Complexity_Class complexity : complexities) {
    const C_Polyhedron converted(box, complexity);
    if (!(converted == known) || !converted.OK() || !(box == original)) {
      print_constraints(converted, "*** converted rational box ***");
      print_constraints(known, "*** literal expected conversion ***");
      return false;
    }
  }
  return true;
}

Constraint
conversion_lower_cut(const Linear_Expression& expression,
                     const Coefficient& numerator, bool open) {
#ifdef DERIVED_TEST
  if (open) {
    return expression > numerator;
  }
#else
  (void) open;
#endif // defined(DERIVED_TEST)
  return expression >= numerator;
}

Constraint
conversion_upper_cut(const Linear_Expression& expression,
                     const Coefficient& numerator, bool open) {
#ifdef DERIVED_TEST
  if (open) {
    return expression < numerator;
  }
#else
  (void) open;
#endif // defined(DERIVED_TEST)
  return expression <= numerator;
}

bool
same_positive_numerator_distinct_denominators() {
  const Variable A(0);
  Rational_Box box(1);
  box.add_constraint(3*A >= 1);
  box.add_constraint(2*A <= 1);
  Constraint_System expected;
  expected.insert(3*A >= 1);
  expected.insert(2*A <= 1);
  return check_rational_box_conversion(box, expected);
}

bool
same_negative_numerator_distinct_denominators() {
  const Variable A(0);
  Rational_Box box(1);
  box.add_constraint(2*A >= -1);
  box.add_constraint(3*A <= -1);
  Constraint_System expected;
  expected.insert(2*A >= -1);
  expected.insert(3*A <= -1);
  return check_rational_box_conversion(box, expected);
}

bool
open_lower_rational_cut_with_closed_upper() {
  const Variable A(0);
  Rational_Box box(1);
  box.add_constraint(3*A > 1);
  box.add_constraint(2*A <= 1);
  Constraint_System expected;
  expected.insert(conversion_lower_cut(3*A, 1, true));
  expected.insert(2*A <= 1);
  return check_rational_box_conversion(box, expected);
}

bool
closed_lower_rational_cut_with_open_upper() {
  const Variable A(0);
  Rational_Box box(1);
  box.add_constraint(3*A >= 1);
  box.add_constraint(2*A < 1);
  Constraint_System expected;
  expected.insert(3*A >= 1);
  expected.insert(conversion_upper_cut(2*A, 1, true));
  return check_rational_box_conversion(box, expected);
}

bool
both_open_negative_rational_cuts() {
  const Variable A(0);
  Rational_Box box(1);
  box.add_constraint(2*A > -1);
  box.add_constraint(3*A < -1);
  Constraint_System expected;
  expected.insert(conversion_lower_cut(2*A, -1, true));
  expected.insert(conversion_upper_cut(3*A, -1, true));
  return check_rational_box_conversion(box, expected);
}

bool
open_rational_half_lines_preserve_free_coordinate() {
  const Variable A(0), C(2);
  Rational_Box box(4);
  box.add_constraint(3*A > -2);
  box.add_constraint(5*C < 3);
  Constraint_System expected;
  expected.insert(conversion_lower_cut(3*A, -2, true));
  expected.insert(conversion_upper_cut(5*C, 3, true));
  return check_rational_box_conversion(box, expected);
}

bool
sparse_singleton_and_half_open_rational_interval() {
  const Variable B(1), D(3);
  Rational_Box box(6);
  box.add_constraint(7*B == 2);
  box.add_constraint(3*D > -5);
  box.add_constraint(4*D <= -5);
  Constraint_System expected;
  expected.insert(7*B == 2);
  expected.insert(conversion_lower_cut(3*D, -5, true));
  expected.insert(4*D <= -5);
  return check_rational_box_conversion(box, expected);
}

bool
mixed_open_closed_rational_rectangle() {
  const Variable A(0), B(1), C(2);
  Rational_Box box(3);
  box.add_constraint(3*A > 1);
  box.add_constraint(2*A <= 1);
  box.add_constraint(5*B >= -2);
  box.add_constraint(7*B < 3);
  box.add_constraint(11*C == -4);
  Constraint_System expected;
  expected.insert(conversion_lower_cut(3*A, 1, true));
  expected.insert(2*A <= 1);
  expected.insert(5*B >= -2);
  expected.insert(conversion_upper_cut(7*B, 3, true));
  expected.insert(11*C == -4);
  return check_rational_box_conversion(box, expected);
}

} // namespace

BEGIN_MAIN
  DO_TEST(convert_fractional_box_strip);
  DO_TEST(convert_universal_box);
  DO_TEST(convert_positive_quadrant_box);
  DO_TEST(convert_bounded_rational_box);
  DO_TEST(convert_partly_bounded_four_dimensional_box);
  DO_TEST(convert_zero_dimensional_box);
  DO_TEST(convert_empty_box);
  DO_TEST(convert_singleton_box);
  DO_TEST(convert_closed_unit_box);
  DO_TEST(same_positive_numerator_distinct_denominators);
  DO_TEST(same_negative_numerator_distinct_denominators);
  DO_TEST(open_lower_rational_cut_with_closed_upper);
  DO_TEST(closed_lower_rational_cut_with_open_upper);
  DO_TEST(both_open_negative_rational_cuts);
  DO_TEST(open_rational_half_lines_preserve_free_coordinate);
  DO_TEST(sparse_singleton_and_half_open_rational_interval);
  DO_TEST(mixed_open_closed_rational_rectangle);
END_MAIN
