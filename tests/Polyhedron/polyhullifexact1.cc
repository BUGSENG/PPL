/* Test Polyhedron::upper_bound_assign_if_exact().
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

namespace {

/*!
 * @verifies PPL-SPEC-001342
 */
bool
exact_hull_zero_dimensional_empty_universe_combinations() {
  C_Polyhedron ph_empty(0, EMPTY);
  C_Polyhedron ph_universe(0, UNIVERSE);

  // Testing all combinations for 0-dim polyhedra.
  bool ok = true;
  C_Polyhedron ph;

  // empty, empty
  ph = ph_empty;
  ok &= ph.upper_bound_assign_if_exact(ph_empty);
  ok &= (ph == ph_empty);
  print_constraints(ph, "*** empty union empty ***");

  // empty, universe
  ph = ph_empty;
  ok &= ph.upper_bound_assign_if_exact(ph_universe);
  ok &= (ph == ph_universe);
  print_constraints(ph, "*** empty union universe ***");

  // universe, empty
  ph = ph_universe;
  ok &= ph.upper_bound_assign_if_exact(ph_empty);
  ok &= (ph == ph_universe);
  print_constraints(ph, "*** universe union empty ***");

  // universe, universe
  ph = ph_universe;
  ok &= ph.upper_bound_assign_if_exact(ph_universe);
  ok &= (ph == ph_universe);
  print_constraints(ph, "*** universe union universe ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
reject_exact_hull_of_separated_rectangles() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x >= -2);
  ph1.add_constraint(x <= -1);
  ph1.add_constraint(y >= 0);
  ph1.add_constraint(y <= 2);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x >= 1);
  ph2.add_constraint(x <= 2);
  ph2.add_constraint(y >= 0);
  ph2.add_constraint(y <= 2);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  bool ok = !ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
exact_hull_of_adjacent_closed_rectangles() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x >= -2);
  ph1.add_constraint(x <= 0);
  ph1.add_constraint(y >= 0);
  ph1.add_constraint(y <= 2);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x >= 0);
  ph2.add_constraint(x <= 2);
  ph2.add_constraint(y >= 0);
  ph2.add_constraint(y <= 2);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(2, UNIVERSE);
  known_result.add_constraint(x >= -2);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);

  bool ok = ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
exact_hull_with_contained_singleton() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x == 0);
  ph1.add_constraint(y == 0);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x >= 0);
  ph2.add_constraint(x <= 2);
  ph2.add_constraint(y >= -2);
  ph2.add_constraint(y <= 2);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph2);

  bool ok = ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
reject_exact_hull_of_separated_halfline_and_strip() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x >= 0);
  ph1.add_constraint(y == 0);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x >= 0);
  ph2.add_constraint(y >= 2);
  ph2.add_constraint(y <= 4);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  bool ok = !ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
reject_exact_hull_of_crossing_affine_lines() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x == y);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x == 0);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  bool ok = !ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
reject_exact_hull_of_noncomplementary_halfspaces() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x >= y);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x >= 0);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  bool ok = !ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
exact_hull_of_complementary_closed_halfspaces() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x >= y);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x <= y);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(2, UNIVERSE);

  bool ok = ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
exact_hull_of_overlapping_icosahedral_prisms() {
  Variable w(0);
  Variable x(1);
  Variable y(2);
  Variable z(3);

  Constraint_System cs;
  cs.insert(4*x - 2*y - z + 14 >= 0);
  cs.insert(4*x + 2*y - z + 2 >= 0);
  cs.insert(x + y - 1 >= 0);
  cs.insert(x + y + 2*z - 5 >= 0);
  cs.insert(x + 1 >= 0);
  cs.insert(x + z - 1 >= 0);
  cs.insert(2*x + y -2*z + 7 >= 0);
  cs.insert(x - y + 2*z + 1 >= 0);
  cs.insert(x - y + 5 >= 0);
  cs.insert(2*x - y - 2*z + 13 >= 0);
  cs.insert(-2*x - y + 2*z + 1 >= 0);
  cs.insert(-x + y - 1 >= 0);
  cs.insert(-x + y -2*z + 7 >= 0);
  cs.insert(-4*x + 2*y + z - 4 >= 0);
  cs.insert(-2*x + y + 2*z - 5 >= 0);
  cs.insert(-x + 1 >= 0);
  cs.insert(-x - z + 5 >= 0);
  cs.insert(-4*x - 2*y + z + 8 >= 0);
  cs.insert(-x - y + 5 >= 0);
  cs.insert(-x - y -2*z +13 >= 0);

  C_Polyhedron icosahedron1(4);
  icosahedron1.add_constraints(cs);
  icosahedron1.add_constraint(w >= 0);
  icosahedron1.add_constraint(w <= 5);

  C_Polyhedron icosahedron2(4);
  icosahedron2.add_constraints(cs);
  icosahedron2.add_constraint(w >= -7);
  icosahedron2.add_constraint(w <= 2);

  C_Polyhedron known_result(4);
  known_result.add_constraints(cs);
  known_result.add_constraint(w >= -7);
  known_result.add_constraint(w <= 5);

  C_Polyhedron computed_result = icosahedron1;
  bool ok = computed_result.poly_hull_assign_if_exact(icosahedron2);
  ok &= (computed_result == known_result);

  print_constraints(icosahedron1, "*** icosahedron1 ***");
  print_constraints(icosahedron2, "*** icosahedron2 ***");
  print_constraints(computed_result, "*** computed_result ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
exact_hull_large_coefficient_high_dimensional_inputs() {
  Variable X01(0);
  Variable X02(1);
  Variable X03(2);
  Variable X04(3);
  Variable X05(4);
  Variable X06(5);
  Variable X07(6);
  Variable X08(7);
  Variable X09(8);
  Variable X10(9);
  Variable X11(10);
  Variable X12(11);
  Variable X13(12);
  Variable X14(13);
  Variable X15(14);
  Variable X16(15);
  Variable X17(16);
  Variable X18(17);
  Variable X19(18);
  Variable X20(19);
  Variable X21(20);
  Variable X22(21);
  Variable X23(22);
  Variable X24(23);
  Variable X25(24);
  Variable X26(25);
  Variable X27(26);
  Variable X28(27);
  Variable X29(28);
  Variable X30(29);
  Variable X31(30);
  Variable X32(31);
  Variable X33(32);
  Variable X34(33);
  Variable X35(34);
  Variable X36(35);
  Variable X37(36);
  Variable X38(37);
  Variable X39(38);

  Constraint_System cs;
  cs.insert(X01 - X02 - X03 + 0*X39 == 0);
  cs.insert(Coefficient("2386907802506363")*X01 - X04 == 0);
  cs.insert(-X01 >= -80);
  cs.insert(X02 - Coefficient("3152519739159347")*X14 >= 0);
  cs.insert(X06 + X07 + X08 + X09 - X14 - X15 == 0);
  cs.insert(Coefficient("2386907802506363")*X06
            + Coefficient("2386907802506363")*X07
            + Coefficient("1080863910568919")*X08
            + Coefficient("7746191359077253")*X09
            - X16 == 0);
  cs.insert(-X06 + X10 >= -80);
  cs.insert(-X07 + X11 >= 0);
  cs.insert(-X08 + X12 >= 0);
  cs.insert(-X09 + X13 >= 0);
  cs.insert(X22 - X23 - X24 - X25 == 0);
  cs.insert(Coefficient("7746191359077253")*X22 - X26 == 0);
  cs.insert(-X22 >= -500);
  cs.insert(X23 - Coefficient("3152519739159347")*X36 >= 0);
  cs.insert(Coefficient("7746191359077253")*X28
            + Coefficient("7746191359077253")*X29
            + Coefficient("3512807709348987")*X30
            + Coefficient("3332663724254167")*X31
            - X38 == 0);
  cs.insert(X28 + X29 + X30 + X31 - X36 + X37 + X39 == 44);
  cs.insert(-X28 + X32 >= -500);
  cs.insert(-X29 + X33 >= 0);
  cs.insert(-X30 + X34 >= 0);
  cs.insert(-X31 + X35 >= 0);
  cs.insert(Coefficient("-2661627379775963")*X10
            - Coefficient("2686397177726501")*X11
            - Coefficient("5422333951354077")*X12
            - Coefficient("5469621747441467")*X13
            + X25
            - Coefficient("2466846695892189")*X32
            - Coefficient("4996743786567565")*X33
            - Coefficient("5064297780978123")*X34
            - Coefficient("641481471923585")*X35 >= 0);
  cs.insert(X03 - Coefficient("7854277750134145")*X22 >= 0);
  cs.insert(X15
            - Coefficient("7854277750134145")*X28
            - Coefficient("7782220156096217")*X29
            - Coefficient("7782220156096217")*X30
            - Coefficient("7710162562058289")*X31 >= 0);
  cs.insert(Coefficient("-5422333951354077")*X01 + X24 >= 0);
  cs.insert(X21 >= 2);
  cs.insert(-X16 - X38 >= -300);
  for (dimension_type i = X01.id(); i <= X39.id(); ++i)
    cs.insert(Variable(i) >= 0);

  C_Polyhedron ph1(cs);
  ph1.add_constraint(X25 - X22 <= 5);

  C_Polyhedron ph2(cs);
  ph1.add_constraint(X25 - X22 >= 1);

  C_Polyhedron known_result(cs);

  bool ok = ph1.poly_hull_assign_if_exact(ph2);
  ok &= (ph1 == known_result);
  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
exact_hull_of_overlapping_intervals() {
  const dimension_type dim = 5;
  Constraint_System cs;
  for (dimension_type i = 1; i < dim; ++i) {
    Variable x(i);
    cs.insert(x >= 0);
    cs.insert(x <= 4);
  }

  Variable x(0);

  C_Polyhedron hypercube1(cs);
  hypercube1.add_constraint(x >= 0);
  hypercube1.add_constraint(x <= 4);

  C_Polyhedron hypercube2(cs);
  hypercube2.add_constraint(x >= 2);
  hypercube2.add_constraint(x <= 6);

  bool ok = hypercube1.upper_bound_assign_if_exact(hypercube2);

  print_generators(hypercube1, "*** hyp1 ***");
  print_generators(hypercube2, "*** hyp2 ***");

  return ok;
}


// Opposing half-lines have the whole real line as their exact union.
/*!
 * @verifies PPL-SPEC-001342
 */
bool
opposing_recession_rays() {
  Variable A(0);
  C_Polyhedron positive(1, EMPTY);
  positive.add_generator(point());
  positive.add_generator(ray(A));
  C_Polyhedron negative(1, EMPTY);
  negative.add_generator(point());
  negative.add_generator(ray(-A));
  const C_Polyhedron universe(1, UNIVERSE);
  C_Polyhedron forward(positive);
  const bool exact_forward = forward.upper_bound_assign_if_exact(negative);
  C_Polyhedron reverse(negative);
  const bool exact_reverse = reverse.upper_bound_assign_if_exact(positive);
  return exact_forward && exact_reverse && forward == universe
    && reverse == universe && forward.contains(positive)
    && forward.contains(negative) && forward.OK() && reverse.OK()
    && positive.OK() && negative.OK();
}

// Two included points have a midpoint outside this nonconvex union.
/*!
 * @verifies PPL-SPEC-001342
 */
bool
halfplane_quadrant_nonconvex_union() {
  Variable A(0), B(1);
  C_Polyhedron upper(2, UNIVERSE);
  upper.add_constraint(B >= 0);
  C_Polyhedron lower_right(2, UNIVERSE);
  lower_right.add_constraint(A >= 0);
  lower_right.add_constraint(B <= 0);
  const C_Polyhedron known_upper(upper);
  const C_Polyhedron known_lower_right(lower_right);
  C_Polyhedron forward(upper);
  const bool exact_forward = forward.upper_bound_assign_if_exact(lower_right);
  C_Polyhedron reverse(lower_right);
  const bool exact_reverse = reverse.upper_bound_assign_if_exact(upper);

  C_Polyhedron first(2, EMPTY);
  first.add_generator(point(-2*A));
  C_Polyhedron second(2, EMPTY);
  second.add_generator(point(-2*B));
  C_Polyhedron midpoint(2, EMPTY);
  midpoint.add_generator(point(-A - B));
  return !exact_forward && !exact_reverse && forward == known_upper
    && reverse == known_lower_right && upper == known_upper
    && lower_right == known_lower_right && upper.contains(first)
    && lower_right.contains(second) && !upper.contains(midpoint)
    && !lower_right.contains(midpoint) && forward.OK() && reverse.OK()
    && upper.OK() && lower_right.OK();
}

// Discover inconsistent constraint-only operands during the hull query.
/*!
 * @verifies PPL-SPEC-001342
 */
bool
latent_empty_exact_unions() {
  Variable A(0);
  C_Polyhedron expected(1, UNIVERSE);
  expected.add_constraint(A >= 1);
  expected.add_constraint(A <= 2);
  C_Polyhedron empty_left(1, UNIVERSE);
  empty_left.add_constraint(A >= 1);
  empty_left.add_constraint(A <= 0);
  C_Polyhedron interval_right(expected);
  const bool exact_left
    = empty_left.upper_bound_assign_if_exact(interval_right);

  C_Polyhedron interval_left(expected);
  C_Polyhedron empty_right(1, UNIVERSE);
  empty_right.add_constraint(A >= 1);
  empty_right.add_constraint(A <= 0);
  const bool exact_right
    = interval_left.upper_bound_assign_if_exact(empty_right);
  return exact_left && exact_right && empty_left == expected
    && interval_left == expected && interval_right == expected
    && empty_right == C_Polyhedron(1, EMPTY)
    && empty_left.OK() && interval_left.OK()
    && interval_right.OK() && empty_right.OK();
}


#if !defined(DERIVED_TEST)
// The public C dispatcher selects BFT00.  Ordinary inheritance also lets
// this fixture exercise the compiled, protected closed BHZ09 algorithm
// and its generic topology dispatcher. The direct closed entry uses nonempty,
// equal positive-dimensional operands; the generic entry handles empty and
// zero-dimensional closed operands as well.
/*!
  @verifies PPL-SPEC-001342
*/
class Closed_BHZ09_Test_Adapter : public C_Polyhedron {
public:
  /*!
    @verifies PPL-SPEC-001342
  */
  explicit Closed_BHZ09_Test_Adapter(const C_Polyhedron& source)
    : C_Polyhedron(source) {
  }

  /*!
    @verifies PPL-SPEC-001342
  */
  bool exact_union_bhz09(const C_Polyhedron& other) {
    return BHZ09_C_poly_hull_assign_if_exact(other);
  }

  /*!
    @verifies PPL-SPEC-001342
  */
  bool exact_union_generic_bhz09(const C_Polyhedron& other) {
    return BHZ09_poly_hull_assign_if_exact(other);
  }
};

/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_closed_direction(const C_Polyhedron& left,
                       const C_Polyhedron& right,
                       bool expected_exact,
                       const C_Polyhedron& literal_union) {
  if (left.space_dimension() == 0
      || left.space_dimension() != right.space_dimension()
      || left.is_empty() || right.is_empty()) {
    return false;
  }
  const C_Polyhedron saved_receiver(left);
  const C_Polyhedron saved_donor(right);
  Closed_BHZ09_Test_Adapter receiver(left);
  C_Polyhedron donor(right);
  const bool exact = receiver.exact_union_bhz09(donor);
  bool ok = (exact == expected_exact);
  ok &= receiver == (expected_exact ? literal_union : saved_receiver);
  ok &= donor == saved_donor;
  ok &= receiver.OK() && donor.OK();
  if (!ok) {
    nout << "BHZ09 expected exact = " << expected_exact
         << ", returned " << exact << "\n";
    print_constraints(receiver, "*** BHZ09 receiver ***");
    print_constraints(donor, "*** BHZ09 donor ***");
    print_constraints(expected_exact ? literal_union : saved_receiver,
                      "*** literal expected receiver ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_exact_union(const C_Polyhedron& left, const C_Polyhedron& right,
                  const C_Polyhedron& literal_union) {
  if (literal_union.space_dimension() != left.space_dimension()
      || literal_union.is_empty()) {
    return false;
  }
  bool ok = bhz09_closed_direction(left, right, true, literal_union);
  ok &= bhz09_closed_direction(right, left, true, literal_union);
  return ok;
}

/*!
  @verifies PPL-SPEC-001342
*/
C_Polyhedron
bhz09_point_2d(int a_numerator, int b_numerator, int denominator = 1) {
  Variable A(0), B(1);
  C_Polyhedron singleton(2, EMPTY);
  singleton.add_generator(point(a_numerator*A + b_numerator*B, denominator));
  return singleton;
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_nonconvex_union(const C_Polyhedron& left, const C_Polyhedron& right,
                      const C_Polyhedron& first,
                      const C_Polyhedron& second,
                      const C_Polyhedron& midpoint) {
  // The literal points have midpoint = (first + second)/2.  A convex hull
  // contains it, whereas these independently specified operands do not.
  if (first.is_empty() || second.is_empty() || midpoint.is_empty()
      || !left.contains(first) || !right.contains(second)
      || left.contains(midpoint) || right.contains(midpoint)) {
    return false;
  }
  bool ok = bhz09_closed_direction(left, right, false, left);
  ok &= bhz09_closed_direction(right, left, false, right);
  return ok;
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_reject_history(Closed_BHZ09_Test_Adapter& receiver,
                     const C_Polyhedron& separated,
                     const C_Polyhedron& literal_receiver) {
  if (receiver.space_dimension() == 0
      || receiver.space_dimension() != separated.space_dimension()
      || receiver.is_empty() || separated.is_empty()) {
    return false;
  }
  C_Polyhedron donor(separated);
  const bool exact = receiver.exact_union_bhz09(donor);
  bool ok = !exact && receiver == literal_receiver && donor == separated;
  ok &= receiver.OK() && donor.OK();
  if (!ok) {
    print_constraints(receiver, "*** rejected-history receiver ***");
    print_constraints(literal_receiver, "*** literal history receiver ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_join_then_reject(const C_Polyhedron& left, const C_Polyhedron& right,
                       const C_Polyhedron& literal_union,
                       const C_Polyhedron& separated) {
  if (left.space_dimension() == 0
      || left.space_dimension() != right.space_dimension()
      || left.is_empty() || right.is_empty()) {
    return false;
  }
  bool ok = true;
  for (unsigned order = 0; order != 2; ++order) {
    for (unsigned preparation = 0; preparation != 3; ++preparation) {
      Closed_BHZ09_Test_Adapter receiver(order == 0 ? left : right);
      C_Polyhedron donor(order == 0 ? right : left);
      const C_Polyhedron saved_donor(donor);
      const bool exact = receiver.exact_union_bhz09(donor);
      const bool first_ok = exact && receiver == literal_union
        && donor == saved_donor && receiver.OK() && donor.OK();
      ok &= first_ok;
      if (!first_ok) {
        return false;
      }
      if (preparation == 1) {
        Closed_BHZ09_Test_Adapter copied(receiver);
        ok &= bhz09_reject_history(copied, separated, literal_union);
        ok &= receiver == literal_union;
      }
      else {
        if (preparation == 2) {
          (void) receiver.constraints();
          (void) receiver.generators();
        }
        ok &= bhz09_reject_history(receiver, separated, literal_union);
      }
    }
  }
  return ok;
}

// The shared endpoint fills the A interval [0,2], with the same B interval.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_adjacent_closed_rectangles() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-A <= 0);
  left.add_constraint(A <= 1);
  left.add_constraint(-B <= 0);
  left.add_constraint(B <= 1);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(-A <= -1);
  right.add_constraint(A <= 2);
  right.add_constraint(-B <= 0);
  right.add_constraint(B <= 1);
  C_Polyhedron literal_union(2, UNIVERSE);
  literal_union.add_constraint(-A <= 0);
  literal_union.add_constraint(A <= 2);
  literal_union.add_constraint(-B <= 0);
  literal_union.add_constraint(B <= 1);
  return bhz09_exact_union(left, right, literal_union);
}

// The overlapping A intervals have no gap, so their union is a rectangle.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_overlapping_closed_rectangles() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-A <= 0);
  left.add_constraint(2*A <= 3);
  left.add_constraint(-B <= 0);
  left.add_constraint(B <= 1);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(-2*A <= -1);
  right.add_constraint(A <= 2);
  right.add_constraint(-B <= 0);
  right.add_constraint(B <= 1);
  C_Polyhedron literal_union(2, UNIVERSE);
  literal_union.add_constraint(-A <= 0);
  literal_union.add_constraint(A <= 2);
  literal_union.add_constraint(-B <= 0);
  literal_union.add_constraint(B <= 1);
  return bhz09_exact_union(left, right, literal_union);
}

// The inner rectangle is included in the unit square, in either order.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_strict_rectangle_inclusion() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-4*A <= -1);
  left.add_constraint(4*A <= 3);
  left.add_constraint(-4*B <= -1);
  left.add_constraint(4*B <= 3);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(-A <= 0);
  right.add_constraint(A <= 1);
  right.add_constraint(-B <= 0);
  right.add_constraint(B <= 1);
  C_Polyhedron literal_union(2, UNIVERSE);
  literal_union.add_constraint(-A <= 0);
  literal_union.add_constraint(A <= 1);
  literal_union.add_constraint(-B <= 0);
  literal_union.add_constraint(B <= 1);
  return bhz09_exact_union(left, right, literal_union);
}

// The segment B=0, -1/2<=A<=1/2 is included in the square. Reversing
// operands grows the affine dimension from one to two.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_full_rectangle_and_interior_segment() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-A <= 1);
  left.add_constraint(A <= 1);
  left.add_constraint(-B <= 1);
  left.add_constraint(B <= 1);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(B <= 0);
  right.add_constraint(-B <= 0);
  right.add_constraint(-2*A <= 1);
  right.add_constraint(2*A <= 1);
  C_Polyhedron literal_union(2, UNIVERSE);
  literal_union.add_constraint(-A <= 1);
  literal_union.add_constraint(A <= 1);
  literal_union.add_constraint(-B <= 1);
  literal_union.add_constraint(B <= 1);
  return bhz09_exact_union(left, right, literal_union);
}

// X=(3,0)+cone((0,1),(1,2)); Y=cone((-1,1),(1,1)). The X rays belong to
// recession(Y), but neither Y extreme ray belongs to recession(X). The two
// apices have a midpoint outside both sets.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_asymmetric_recession_cone_inclusion() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-A <= -3);
  left.add_constraint(2*A - B <= 6);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(A - B <= 0);
  right.add_constraint(-A - B <= 0);
  const C_Polyhedron first(bhz09_point_2d(3, 0, 1));
  const C_Polyhedron second(bhz09_point_2d(0, 0, 1));
  const C_Polyhedron midpoint(bhz09_point_2d(3, 0, 2));
  return bhz09_nonconvex_union(left, right, first, second, midpoint);
}

// The midpoint B=3/2 lies above the square and below the segment B=2.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_full_rectangle_and_external_segment() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-A <= 1);
  left.add_constraint(A <= 1);
  left.add_constraint(-B <= 1);
  left.add_constraint(B <= 1);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(B <= 2);
  right.add_constraint(-B <= -2);
  right.add_constraint(-2*A <= 1);
  right.add_constraint(2*A <= 1);
  const C_Polyhedron first(bhz09_point_2d(0, 1, 1));
  const C_Polyhedron second(bhz09_point_2d(0, 2, 1));
  const C_Polyhedron midpoint(bhz09_point_2d(0, 3, 2));
  return bhz09_nonconvex_union(left, right, first, second, midpoint);
}

// The gap 1<A<2 is outside both segments in the affine line B=0.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_collinear_segment_gap() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(B <= 0);
  left.add_constraint(-B <= 0);
  left.add_constraint(-A <= 0);
  left.add_constraint(A <= 1);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(B <= 0);
  right.add_constraint(-B <= 0);
  right.add_constraint(-A <= -2);
  right.add_constraint(A <= 3);
  const C_Polyhedron first(bhz09_point_2d(1, 0, 1));
  const C_Polyhedron second(bhz09_point_2d(2, 0, 1));
  const C_Polyhedron midpoint(bhz09_point_2d(3, 0, 2));
  return bhz09_nonconvex_union(left, right, first, second, midpoint);
}

// The shared endpoint fills the interval; the affine dimension stays one.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_collinear_segments_meeting_at_endpoint() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(B <= 0);
  left.add_constraint(-B <= 0);
  left.add_constraint(-A <= 0);
  left.add_constraint(A <= 1);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(B <= 0);
  right.add_constraint(-B <= 0);
  right.add_constraint(-A <= -1);
  right.add_constraint(A <= 2);
  C_Polyhedron literal_union(2, UNIVERSE);
  literal_union.add_constraint(-A <= 0);
  literal_union.add_constraint(A <= 2);
  literal_union.add_constraint(-B <= 0);
  literal_union.add_constraint(B <= 0);
  return bhz09_exact_union(left, right, literal_union);
}

// The midpoint A=1 is on neither line, despite a shared B recession line.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_parallel_affine_lines() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(A <= 0);
  left.add_constraint(-A <= 0);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(A <= 2);
  right.add_constraint(-A <= -2);
  const C_Polyhedron first(bhz09_point_2d(0, 0, 1));
  const C_Polyhedron second(bhz09_point_2d(2, 0, 1));
  const C_Polyhedron midpoint(bhz09_point_2d(1, 0, 1));
  return bhz09_nonconvex_union(left, right, first, second, midpoint);
}

// The midpoint (1,1) is on neither coordinate axis.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_crossing_affine_lines() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(B <= 0);
  left.add_constraint(-B <= 0);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(A <= 0);
  right.add_constraint(-A <= 0);
  const C_Polyhedron first(bhz09_point_2d(2, 0, 1));
  const C_Polyhedron second(bhz09_point_2d(0, 2, 1));
  const C_Polyhedron midpoint(bhz09_point_2d(1, 1, 1));
  return bhz09_nonconvex_union(left, right, first, second, midpoint);
}

// The two signs of A cover the whole affine line B=0.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_opposed_half_lines_complete_line() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(B <= 0);
  left.add_constraint(-B <= 0);
  left.add_constraint(-A <= 0);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(B <= 0);
  right.add_constraint(-B <= 0);
  right.add_constraint(A <= 0);
  C_Polyhedron literal_union(2, UNIVERSE);
  literal_union.add_constraint(B <= 0);
  literal_union.add_constraint(-B <= 0);
  return bhz09_exact_union(left, right, literal_union);
}

// Overlapping B intervals cover the strip; the unbounded A line is retained.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_overlapping_unbounded_strips() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-B <= 0);
  left.add_constraint(B <= 1);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(-2*B <= -1);
  right.add_constraint(B <= 2);
  C_Polyhedron literal_union(2, UNIVERSE);
  literal_union.add_constraint(-B <= 0);
  literal_union.add_constraint(B <= 2);
  return bhz09_exact_union(left, right, literal_union);
}

// A common A recession line does not fill the missing interval 1<B<2.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_unbounded_strip_gap() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-B <= 0);
  left.add_constraint(B <= 1);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(-B <= -2);
  right.add_constraint(B <= 3);
  const C_Polyhedron first(bhz09_point_2d(0, 1, 1));
  const C_Polyhedron second(bhz09_point_2d(0, 2, 1));
  const C_Polyhedron midpoint(bhz09_point_2d(0, 3, 2));
  return bhz09_nonconvex_union(left, right, first, second, midpoint);
}

// The alternatives A<=0 and A>=0 cover the whole plane.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_opposed_halfspaces_complete_plane() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(A <= 0);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(-A <= 0);
  C_Polyhedron literal_union(2, UNIVERSE);
  return bhz09_exact_union(left, right, literal_union);
}

// The strip -1<A<1 is absent from both halfspaces.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_separated_halfspaces() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(A <= -1);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(-A <= -1);
  const C_Polyhedron first(bhz09_point_2d(-1, 0, 1));
  const C_Polyhedron second(bhz09_point_2d(1, 0, 1));
  const C_Polyhedron midpoint(bhz09_point_2d(0, 0, 1));
  return bhz09_nonconvex_union(left, right, first, second, midpoint);
}

// For each B>=0, the two signs of A cover a horizontal line. The shared apex
// and vertical ray do not duplicate the horizontal extreme rays.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_adjacent_quadrants_complete_halfplane() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-A <= 0);
  left.add_constraint(-B <= 0);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(A <= 0);
  right.add_constraint(-B <= 0);
  C_Polyhedron literal_union(2, UNIVERSE);
  literal_union.add_constraint(-B <= 0);
  return bhz09_exact_union(left, right, literal_union);
}

// The midpoint (1,-1) is in neither quadrant.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_opposite_quadrants_are_not_convex() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-A <= 0);
  left.add_constraint(-B <= 0);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(A <= 0);
  right.add_constraint(B <= 0);
  const C_Polyhedron first(bhz09_point_2d(2, 0, 1));
  const C_Polyhedron second(bhz09_point_2d(0, -2, 1));
  const C_Polyhedron midpoint(bhz09_point_2d(1, -1, 1));
  return bhz09_nonconvex_union(left, right, first, second, midpoint);
}

// The alternatives A+B<=1 and A+B>=1 partition the closed unit square.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_triangles_partition_closed_square() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-A <= 0);
  left.add_constraint(A <= 1);
  left.add_constraint(-B <= 0);
  left.add_constraint(B <= 1);
  left.add_constraint(A + B <= 1);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(-A <= 0);
  right.add_constraint(A <= 1);
  right.add_constraint(-B <= 0);
  right.add_constraint(B <= 1);
  right.add_constraint(-A - B <= -1);
  C_Polyhedron literal_union(2, UNIVERSE);
  literal_union.add_constraint(-A <= 0);
  literal_union.add_constraint(A <= 1);
  literal_union.add_constraint(-B <= 0);
  literal_union.add_constraint(B <= 1);
  return bhz09_exact_union(left, right, literal_union);
}

// The midpoint (3/2,3/2) is in the missing corner of this L-shaped union.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_l_shaped_rectangular_union() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-A <= 0);
  left.add_constraint(A <= 2);
  left.add_constraint(-B <= 0);
  left.add_constraint(B <= 1);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(-A <= 0);
  right.add_constraint(A <= 1);
  right.add_constraint(-B <= 0);
  right.add_constraint(B <= 2);
  const C_Polyhedron first(bhz09_point_2d(2, 1, 1));
  const C_Polyhedron second(bhz09_point_2d(1, 2, 1));
  const C_Polyhedron midpoint(bhz09_point_2d(3, 3, 2));
  return bhz09_nonconvex_union(left, right, first, second, midpoint);
}

// Cutting the sum at one partitions the tetrahedron with vertices 0, 2A, 2B
// and 2C.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_simplex_and_frustum_partition_tetrahedron() {
  Variable A(0), B(1), C(2);
  C_Polyhedron left(3, UNIVERSE);
  left.add_constraint(-A <= 0);
  left.add_constraint(-B <= 0);
  left.add_constraint(-C <= 0);
  left.add_constraint(A + B + C <= 2);
  left.add_constraint(A + B + C <= 1);
  C_Polyhedron right(3, UNIVERSE);
  right.add_constraint(-A <= 0);
  right.add_constraint(-B <= 0);
  right.add_constraint(-C <= 0);
  right.add_constraint(A + B + C <= 2);
  right.add_constraint(-A - B - C <= -1);
  C_Polyhedron literal_union(3, UNIVERSE);
  literal_union.add_constraint(-A <= 0);
  literal_union.add_constraint(-B <= 0);
  literal_union.add_constraint(-C <= 0);
  literal_union.add_constraint(A + B + C <= 2);
  return bhz09_exact_union(left, right, literal_union);
}

// The A cut at one partitions a prism with a common B recession line.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_adjacent_prisms_with_free_line() {
  Variable A(0), B(1), C(2);
  C_Polyhedron left(3, UNIVERSE);
  left.add_constraint(-A <= 0);
  left.add_constraint(A <= 2);
  left.add_constraint(-C <= 0);
  left.add_constraint(C <= 1);
  left.add_constraint(A <= 1);
  C_Polyhedron right(3, UNIVERSE);
  right.add_constraint(-A <= 0);
  right.add_constraint(A <= 2);
  right.add_constraint(-C <= 0);
  right.add_constraint(C <= 1);
  right.add_constraint(-A <= -1);
  C_Polyhedron literal_union(3, UNIVERSE);
  literal_union.add_constraint(-A <= 0);
  literal_union.add_constraint(A <= 2);
  literal_union.add_constraint(-C <= 0);
  literal_union.add_constraint(C <= 1);
  return bhz09_exact_union(left, right, literal_union);
}

// An adjacent-rectangle union gives [0,2]x[0,1]. A later rectangle
// [4,5]x[0,1] leaves midpoint (3,1/2) outside both sets. Direct, copied and
// observed receiver histories must preserve the same result.
/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_exact_then_inexact_union_history() {
  Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE);
  left.add_constraint(-A <= 0);
  left.add_constraint(A <= 1);
  left.add_constraint(-B <= 0);
  left.add_constraint(B <= 1);
  C_Polyhedron right(2, UNIVERSE);
  right.add_constraint(-A <= -1);
  right.add_constraint(A <= 2);
  right.add_constraint(-B <= 0);
  right.add_constraint(B <= 1);
  C_Polyhedron literal_union(2, UNIVERSE);
  literal_union.add_constraint(-A <= 0);
  literal_union.add_constraint(A <= 2);
  literal_union.add_constraint(-B <= 0);
  literal_union.add_constraint(B <= 1);
  C_Polyhedron separated(2, UNIVERSE);
  separated.add_constraint(-A <= -4);
  separated.add_constraint(A <= 5);
  separated.add_constraint(-B <= 0);
  separated.add_constraint(B <= 1);
  const C_Polyhedron first(bhz09_point_2d(4, 1, 2));
  const C_Polyhedron second(bhz09_point_2d(8, 1, 2));
  const C_Polyhedron midpoint(bhz09_point_2d(6, 1, 2));
  bool ok = !first.is_empty() && !second.is_empty()
    && !midpoint.is_empty() && literal_union.contains(first)
    && separated.contains(second) && !literal_union.contains(midpoint)
    && !separated.contains(midpoint);
  ok &= bhz09_join_then_reject(left, right, literal_union, separated);
  return ok;
}

// Exercise a legitimate protected subclass entry independently of the public
// C dispatcher, which deliberately selects the BFT00 algorithm.
/*!
 * @verifies PPL-SPEC-001342
 */
bool
bhz09_generic_closed_pair(const C_Polyhedron& left,
                           const C_Polyhedron& right, bool expected_exact,
                           const C_Polyhedron& literal_hull) {
  const C_Polyhedron saved_left(left), saved_right(right);
  Closed_BHZ09_Test_Adapter forward(left), backward(right);
  C_Polyhedron ordinary(left);
  const bool forward_exact = forward.exact_union_generic_bhz09(right);
  const bool backward_exact = backward.exact_union_generic_bhz09(left);
  ordinary.poly_hull_assign(right);
  const bool ok = forward_exact == expected_exact
    && backward_exact == expected_exact && ordinary == literal_hull
    && forward == (expected_exact ? literal_hull : saved_left)
    && backward == (expected_exact ? literal_hull : saved_right)
    && left == saved_left && right == saved_right
    && forward.OK() && backward.OK() && ordinary.OK()
    && left.OK() && right.OK() && literal_hull.OK();
  if (!ok) {
    nout << "Generic closed BHZ09 expected exact = " << expected_exact
         << ", forward = " << forward_exact
         << ", backward = " << backward_exact << endl;
    print_constraints(forward, "*** generic forward result ***");
    print_constraints(backward, "*** generic backward result ***");
    print_constraints(ordinary, "*** ordinary closed hull ***");
    print_constraints(literal_hull, "*** independent literal hull ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_generic_closed_adjacent_rational_segments_are_exact() {
  const Variable A(0), B(1);
  C_Polyhedron left(2), right(2), hull(2);
  left.add_constraint(B == 2*A + 1);
  left.add_constraint(2*A >= -1);
  left.add_constraint(3*A <= 1);
  right.add_constraint(B == 2*A + 1);
  right.add_constraint(3*A >= 1);
  right.add_constraint(4*A <= 5);
  hull.add_constraint(B == 2*A + 1);
  hull.add_constraint(2*A >= -1);
  hull.add_constraint(4*A <= 5);
  // [-1/2,1/3] and [1/3,5/4] partition this literal affine segment.
  return bhz09_generic_closed_pair(left, right, true, hull);
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_generic_closed_crossing_rays_are_inexact() {
  const Variable A(0), B(1);
  C_Polyhedron left(2), right(2), hull(2);
  left.add_constraint(A >= 0);
  left.add_constraint(B == 0);
  right.add_constraint(A == 0);
  right.add_constraint(B >= 0);
  hull.add_constraint(A >= 0);
  hull.add_constraint(B >= 0);
  const C_Polyhedron gap = bhz09_point_2d(1, 1);
  // (1,1) is the midpoint of (2,0) and (0,2), but is on neither ray.
  return !left.contains(gap) && !right.contains(gap) && hull.contains(gap)
    && bhz09_generic_closed_pair(left, right, false, hull);
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_generic_closed_lower_rank_inclusion_is_exact() {
  const Variable A(0), B(1);
  C_Polyhedron halfstrip(2), ray(2);
  halfstrip.add_constraint(A >= 0);
  halfstrip.add_constraint(B >= 0);
  halfstrip.add_constraint(B <= 1);
  ray.add_constraint(A >= 1);
  ray.add_constraint(2*B == 1);
  // The lower-rank ray is a subset of the halfstrip, so union is identity.
  return bhz09_generic_closed_pair(halfstrip, ray, true, halfstrip);
}

/*!
  \brief Check bhz09 generic closed self union is idempotent.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
bhz09_generic_closed_self_union_is_idempotent() {
  const Variable A(0), B(1);
  C_Polyhedron segment(2);
  segment.add_constraint(B == 2*A + 1);
  segment.add_constraint(2*A >= -1);
  segment.add_constraint(4*A <= 5);
  Closed_BHZ09_Test_Adapter actual(segment);
  if (!actual.exact_union_generic_bhz09(actual) || actual != segment
      || !actual.OK())
    return false;
  // The generic entry requires compatible topology/dimension and imposes
  // no distinct-object precondition; self-union remains identity at zero
  // dimension and for empty operands too.
  for (dimension_type dimension : {dimension_type(0), dimension_type(2)}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const C_Polyhedron expected(dimension, kind);
      Closed_BHZ09_Test_Adapter self(expected);
      if (!self.exact_union_generic_bhz09(self) || self != expected
          || !self.OK())
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_generic_closed_zero_and_empty_pairs_follow_union_laws() {
  const Variable A(0), B(1);
  C_Polyhedron segment(2);
  segment.add_constraint(B == 2*A + 1);
  segment.add_constraint(2*A >= -1);
  segment.add_constraint(4*A <= 5);
  const C_Polyhedron empty(2, EMPTY);
  if (!bhz09_generic_closed_pair(segment, empty, true, segment)
      || !bhz09_generic_closed_pair(empty, empty, true, empty))
    return false;
  // Keep contradictory pending constraints latent until the generic entry
  // discovers emptiness; no private flags are changed or assumed.
  C_Polyhedron latent_empty(2);
  latent_empty.add_constraint(A <= 0);
  latent_empty.add_constraint(A >= 1);
  if (!bhz09_generic_closed_pair(segment, latent_empty, true, segment))
    return false;
  for (Degenerate_Element left_kind : {EMPTY, UNIVERSE}) {
    for (Degenerate_Element right_kind : {EMPTY, UNIVERSE}) {
      const C_Polyhedron left(0, left_kind), right(0, right_kind);
      const C_Polyhedron expected(0,
        left_kind == EMPTY && right_kind == EMPTY ? EMPTY : UNIVERSE);
      if (!bhz09_generic_closed_pair(left, right, true, expected))
        return false;
    }
  }
  return true;
}


// Construct the rectangle [low_a/2,high_a/2] x [-1/2,upper_b/4]
// from its four vertices, leaving conversion to constraints to the query.
// Small common denominators keep conversion and invariant checks representable
// with checked-int8 while retaining a fractional seam and midpoint gap.
/*!
  @verifies PPL-SPEC-001342
*/
C_Polyhedron
bhz09_rational_generator_rectangle(int low_a, int high_a, int upper_b,
                                    Representation representation) {
  const Variable A(0), B(1);
  Generator_System gs(representation);
  gs.insert(point(2*low_a*A - 2*B, 4));
  gs.insert(point(2*high_a*A - 2*B, 4));
  gs.insert(point(2*low_a*A + upper_b*B, 4));
  gs.insert(point(2*high_a*A + upper_b*B, 4));
  return C_Polyhedron(gs);
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
bhz09_generator_built_rectangles_have_an_exact_rational_union() {
  const Variable A(0), B(1);
  C_Polyhedron literal(2);
  literal.add_constraint(2*A >= -1);
  literal.add_constraint(2*A <= 3);
  literal.add_constraint(2*B >= -1);
  literal.add_constraint(2*B <= 1);
  // The vertical seam A=1/2 partitions this literal rectangle.
  // Generator-first inputs initially obtain their dual description by
  // update_constraints(), unlike the existing constraint-first examples.
  for (Representation representation : {DENSE, SPARSE}) {
    const C_Polyhedron left
      = bhz09_rational_generator_rectangle(-1, 1, 2, representation);
    const C_Polyhedron right
      = bhz09_rational_generator_rectangle(1, 3, 2, representation);
    if (!bhz09_exact_union(left, right, literal))
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
bhz09_generator_built_rectangles_reject_a_partial_rational_seam() {
  const Variable A(0), B(1);
  C_Polyhedron literal_hull(2);
  literal_hull.add_constraint(2*A >= -1);
  literal_hull.add_constraint(2*A <= 3);
  literal_hull.add_constraint(2*B >= -1);
  literal_hull.add_constraint(2*B <= 1);
  literal_hull.add_constraint(2*A + 4*B <= 3);
  C_Polyhedron first(2, EMPTY), second(2, EMPTY), gap(2, EMPTY);
  first.add_generator(point(A + B, 2));
  second.add_generator(point(3*A, 2));
  gap.add_generator(point(4*A + B, 4));
  // (1,1/4) is the midpoint of (1/2,1/2) and (3/2,0).
  // It has A>1/2 and B>0, so belongs to neither rectangle.
  // The literal hull has the two bottom endpoints, the two upper left
  // endpoints, and the upper right endpoint as its five vertices.
  for (Representation representation : {DENSE, SPARSE}) {
    const C_Polyhedron left
      = bhz09_rational_generator_rectangle(-1, 1, 2, representation);
    const C_Polyhedron right
      = bhz09_rational_generator_rectangle(1, 3, 0, representation);
    if (!bhz09_nonconvex_union(left, right, first, second, gap))
      return false;
    C_Polyhedron ordinary(left);
    ordinary.upper_bound_assign(right);
    if (ordinary != literal_hull || !literal_hull.contains(gap)
        || !ordinary.OK())
      return false;
  }
  return true;
}

#endif // !defined(DERIVED_TEST)

// Invoke the free generic algorithm explicitly: no member exact-hull
// dispatcher or another hull result supplies these expected unions.
/* @verifies PPL-SPEC-001342 */
template <typename PH>
bool
free_hull_exact_pair(const PH& left, const PH& right, const PH& literal_union) {
  const PH old_left(left), old_right(right);
  PH forward(left), backward(right);
  const bool forward_exact
    = Parma_Polyhedra_Library::poly_hull_assign_if_exact(forward, right);
  const bool backward_exact
    = Parma_Polyhedra_Library::poly_hull_assign_if_exact(backward, left);
  return forward_exact && backward_exact && forward == literal_union
    && backward == literal_union && left == old_left && right == old_right
    && forward.OK() && backward.OK() && left.OK() && right.OK();
}

/* @verifies PPL-SPEC-001342 */
template <typename PH>
bool
free_hull_inexact_pair(const PH& left, const PH& right,
                       const PH& first, const PH& second,
                       const PH& segment_midpoint) {
  // Two union members whose midpoint is outside the union disprove convexity
  // independently of either implementation of exact polyhedral hull.
  if (first.is_empty() || second.is_empty() || segment_midpoint.is_empty()
      || !left.contains(first) || !right.contains(second)
      || left.contains(segment_midpoint) || right.contains(segment_midpoint))
    return false;
  const PH old_left(left), old_right(right);
  PH forward(left), backward(right);
  const bool forward_exact
    = Parma_Polyhedra_Library::poly_hull_assign_if_exact(forward, right);
  const bool backward_exact
    = Parma_Polyhedra_Library::poly_hull_assign_if_exact(backward, left);
  return !forward_exact && !backward_exact && forward == old_left
    && backward == old_right && left == old_left && right == old_right
    && forward.OK() && backward.OK() && left.OK() && right.OK();
}

/* @verifies PPL-SPEC-001342 */
C_Polyhedron
free_hull_interval(int lower, int upper) {
  const Variable A(0);
  C_Polyhedron p(1, UNIVERSE);
  p.add_constraint(A >= lower);
  p.add_constraint(A <= upper);
  return p;
}

/* @verifies PPL-SPEC-001342 */
C_Polyhedron
free_hull_rectangle(int x_lower, int x_upper, int y_lower, int y_upper) {
  const Variable A(0), B(1);
  C_Polyhedron p(2, UNIVERSE);
  p.add_constraint(A >= x_lower);
  p.add_constraint(A <= x_upper);
  p.add_constraint(B >= y_lower);
  p.add_constraint(B <= y_upper);
  return p;
}

/* @verifies PPL-SPEC-001342 */
C_Polyhedron
free_hull_singleton(dimension_type dimension, int x, int y = 0,
                     int denominator = 1) {
  const Variable A(0), B(1);
  Linear_Expression e = x*A;
  if (dimension > 1)
    e += y*B;
  e.set_space_dimension(dimension);
  C_Polyhedron p(dimension, EMPTY);
  p.add_generator(point(e, denominator));
  return p;
}

/*!
  \brief Check free hull exact interval unions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
free_hull_exact_interval_unions() {
  struct Case { int a, b, c, d, lower, upper; };
  const Case cases[] = {
    {-3, -1, -1, 2, -3, 2}, // Adjacent at -1.
    {-3, 1, -1, 3, -3, 3},  // A nondegenerate overlap.
    {-4, 4, -1, 2, -4, 4},  // Proper containment.
    {2, 3, 2, 3, 2, 3}      // Equal values, distinct objects.
  };
  for (const Case& k : cases) {
    if (!free_hull_exact_pair(free_hull_interval(k.a, k.b),
                              free_hull_interval(k.c, k.d),
                              free_hull_interval(k.lower, k.upper)))
      return false;
  }
  return true;
}

/*!
  \brief Check free hull exact rectangular unions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
free_hull_exact_rectangular_unions() {
  // In the first two cases the y interval is common, so the union is the
  // Cartesian product of that interval and a connected x-interval union.
  return free_hull_exact_pair(free_hull_rectangle(0, 1, -1, 2),
                              free_hull_rectangle(1, 3, -1, 2),
                              free_hull_rectangle(0, 3, -1, 2))
    && free_hull_exact_pair(free_hull_rectangle(0, 2, 0, 3),
                            free_hull_rectangle(1, 4, 0, 3),
                            free_hull_rectangle(0, 4, 0, 3))
    && free_hull_exact_pair(free_hull_rectangle(-2, 4, -3, 3),
                            free_hull_rectangle(-1, 1, -1, 2),
                            free_hull_rectangle(-2, 4, -3, 3));
}

/*!
  \brief Check free hull rejects interval gaps.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
free_hull_rejects_interval_gaps() {
  // -1 and 1 belong to the respective operands, but midpoint 0 is missing.
  return free_hull_inexact_pair(free_hull_interval(-2, -1),
                                free_hull_interval(1, 3),
                                free_hull_singleton(1, -1),
                                free_hull_singleton(1, 1),
                                free_hull_singleton(1, 0));
}

/*!
  \brief Check free hull rejects l shaped rectangles.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
free_hull_rejects_l_shaped_rectangles() {
  // (2,1) and (1,2) are present; their midpoint (3/2,3/2) is outside
  // [0,2]x[0,1] and [0,1]x[0,2].
  return free_hull_inexact_pair(free_hull_rectangle(0, 2, 0, 1),
                                free_hull_rectangle(0, 1, 0, 2),
                                free_hull_singleton(2, 2, 1),
                                free_hull_singleton(2, 1, 2),
                                free_hull_singleton(2, 3, 3, 2));
}

/*!
  \brief Check free hull empty positive dimensional pairs.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
free_hull_empty_positive_dimensional_pairs() {
  const Variable A(0);
  for (dimension_type dim : {dimension_type(1), dimension_type(2),
                              dimension_type(3)}) {
    C_Polyhedron p(dim, UNIVERSE);
    p.add_constraint(A >= -2);
    p.add_constraint(A <= 3);
    const C_Polyhedron literal(p), empty(dim, EMPTY);
    C_Polyhedron latent_empty(dim, UNIVERSE);
    latent_empty.add_constraint(A >= 1);
    latent_empty.add_constraint(A <= 0);
    if (!free_hull_exact_pair(empty, p, literal)
        || !free_hull_exact_pair(latent_empty, p, literal)
        || !free_hull_exact_pair(empty, latent_empty, empty))
      return false;
  }
  return true;
}

/*!
  \brief Check free hull zero dimensional pairs.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
free_hull_zero_dimensional_pairs() {
  // R^0 has exactly one point; these four unions are boolean disjunction.
  for (bool left_nonempty : {false, true}) {
    for (bool right_nonempty : {false, true}) {
      const C_Polyhedron left(0, left_nonempty ? UNIVERSE : EMPTY);
      const C_Polyhedron right(0, right_nonempty ? UNIVERSE : EMPTY);
      const C_Polyhedron expected(0, left_nonempty || right_nonempty
                                    ? UNIVERSE : EMPTY);
      if (!free_hull_exact_pair(left, right, expected))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check free hull opposed unbounded halflines.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
free_hull_opposed_unbounded_halflines() {
  const Variable A(0);
  for (dimension_type dim : {dimension_type(1), dimension_type(2),
                              dimension_type(3)}) {
    C_Polyhedron left(dim, UNIVERSE), right(dim, UNIVERSE);
    left.add_constraint(A <= 0);
    right.add_constraint(A >= 0);
    if (!free_hull_exact_pair(left, right, C_Polyhedron(dim, UNIVERSE)))
      return false;
    left.add_constraint(A <= -1);
    right.add_constraint(A >= 1);
    if (!free_hull_inexact_pair(left, right,
                                free_hull_singleton(dim, -1),
                                free_hull_singleton(dim, 1),
                                free_hull_singleton(dim, 0)))
      return false;
  }
  return true;
}

/*!
  \brief Check free hull affine line segment unions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
free_hull_affine_line_segment_unions() {
  const Variable A(0), B(1);
  C_Polyhedron left(2, UNIVERSE), adjacent(2, UNIVERSE);
  left.add_constraint(B == 2*A + 1);
  left.add_constraint(A >= 0);
  left.add_constraint(A <= 1);
  adjacent.add_constraint(B == 2*A + 1);
  adjacent.add_constraint(A >= 1);
  adjacent.add_constraint(A <= 3);
  C_Polyhedron literal(2, UNIVERSE);
  literal.add_constraint(B == 2*A + 1);
  literal.add_constraint(A >= 0);
  literal.add_constraint(A <= 3);
  if (!free_hull_exact_pair(left, adjacent, literal))
    return false;
  C_Polyhedron separated(adjacent);
  separated.add_constraint(A >= 2);
  // The missing midpoint (3/2,4) joins (1,3) and (2,5) on the line.
  return free_hull_inexact_pair(left, separated,
                                free_hull_singleton(2, 1, 3),
                                free_hull_singleton(2, 2, 5),
                                free_hull_singleton(2, 3, 8, 2));
}

#if defined(DERIVED_TEST)
/*! Checks all sixteen outer-endpoint and shared-boundary combinations.
    \return True when both operand orders give the expected exact-union result.
    @verifies PPL-SPEC-001342
*/
bool
free_hull_nnc_common_boundary_truth_table() {
  const Variable A(0);
  // The outer endpoints may independently be open. The union is convex
  // precisely when at least one operand supplies the common point zero.
  for (bool open_left_outer : {false, true}) {
    for (bool open_right_outer : {false, true}) {
      for (bool include_left_zero : {false, true}) {
        for (bool include_right_zero : {false, true}) {
          NNC_Polyhedron left(1, UNIVERSE), right(1, UNIVERSE);
          left.add_constraint(open_left_outer ? A > -1 : A >= -1);
          left.add_constraint(include_left_zero ? A <= 0 : A < 0);
          right.add_constraint(include_right_zero ? A >= 0 : A > 0);
          right.add_constraint(open_right_outer ? A < 1 : A <= 1);
          if (include_left_zero || include_right_zero) {
            NNC_Polyhedron literal(1, UNIVERSE);
            literal.add_constraint(open_left_outer ? A > -1 : A >= -1);
            literal.add_constraint(open_right_outer ? A < 1 : A <= 1);
            if (!free_hull_exact_pair(left, right, literal))
              return false;
          }
          else {
            // -1/2 and 1/2 are always present; zero is absent from both.
            if (!free_hull_inexact_pair(left, right,
                                        free_hull_singleton(1, -1, 0, 2),
                                        free_hull_singleton(1, 1, 0, 2),
                                        free_hull_singleton(1, 0)))
              return false;
          }
        }
      }
    }
  }
  return true;
}
#endif // defined(DERIVED_TEST)


/*!
 * @verifies PPL-SPEC-001342
 */
bool
member_exact_union_of_known_empty_receiver_keeps_literal_domain() {
  const Variable x(0), y(1), z(2);
  for (const dimension_type dimension : {1u, 3u}) {
    Generator_System generators;
    generators.insert(point(x, 3));
    generators.insert(point(5*x, 3));
    if (dimension == 3) {
      generators.insert(line(y));
      generators.insert(line(z));
    }
    const C_Polyhedron nonempty(generators);
    C_Polyhedron literal(dimension);
    literal.add_constraint(3*x >= 1);
    literal.add_constraint(3*x <= 5);
    if (nonempty != literal) {
      print_generators(nonempty, "*** independent donor generators ***");
      print_constraints(literal, "*** literal rational slab ***");
      return false;
    }
    for (const bool empty_receiver : {false, true}) {
      const C_Polyhedron empty(dimension, EMPTY);
      C_Polyhedron actual(empty_receiver ? empty : nonempty);
      const C_Polyhedron donor(empty_receiver ? nonempty : empty);
      const C_Polyhedron saved_donor(donor);
      const bool exact = actual.upper_bound_assign_if_exact(donor);
      if (!exact || actual != literal || donor != saved_donor
          || !actual.OK() || !donor.OK()) {
        nout << "Member exact union with known empty operand, dimension = "
             << dimension << ", empty receiver = " << empty_receiver
             << ", exact = " << exact << endl;
        print_constraints(actual, "*** actual union ***");
        print_constraints(literal, "*** expected rational slab ***");
        return false;
      }
    }
  }
  return true;
}


#if !defined(DERIVED_TEST)
// Two nonparallel proper closed halfplanes leave an open angular gap in
// their convex hull. Equal normals give containment; opposite normals give
// the whole plane exactly when their two scalar thresholds overlap.
/*! @verifies PPL-SPEC-001342 */
bool
closed_halfplane_unions_match_the_scalar_normal_oracle() {
  const Variable A(0), B(1);
  const int normals[][2] = {
    {1, 0}, {0, 1}, {-1, 0}, {0, -1},
    {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
  };
  for (const auto& first : normals) {
    for (const auto& second : normals) {
      for (int c : {-1, 0, 1}) {
        for (int d : {-1, 0, 1}) {
          const bool same = first[0] == second[0] && first[1] == second[1];
          const bool opposite = first[0] == -second[0] && first[1] == -second[1];
          const bool expected_exact = same || (opposite && c+d <= 0);
          C_Polyhedron left(2), right(2), literal_union(2);
          left.add_constraint(first[0]*A + first[1]*B >= c);
          right.add_constraint(second[0]*A + second[1]*B >= d);
          if (same)
            literal_union.add_constraint(first[0]*A + first[1]*B >= std::min(c, d));
          for (unsigned history = 0; history != 3; ++history) {
            C_Polyhedron actual(left), donor(right);
            if (history == 1) {
              (void) actual.minimized_generators();
              (void) donor.minimized_generators();
            }
            else if (history == 2) {
              actual.add_constraint(Linear_Expression(1) >= 0);
              donor.add_constraint(Linear_Expression(1) >= 0);
            }
            if (actual.poly_hull_assign_if_exact(donor) != expected_exact
                || actual != (expected_exact ? literal_union : left)
                || donor != right || !actual.OK() || !donor.OK())
              return false;
          }
        }
      }
    }
  }
  return true;
}
#endif // !defined(DERIVED_TEST)


#if !defined(DERIVED_TEST)
/*! Opposing halfplanes meeting at a threshold cover the plane exactly
 * when at least one of them includes the common boundary.
 * @verifies PPL-SPEC-001342
 */
bool
nnc_halfplane_unions_distinguish_open_and_closed_seams() {
  const Variable A(0), B(1);
  const int normals[][2] = {
    {1, 0}, {0, 1}, {-1, 0}, {0, -1},
    {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
  };
  for (const auto& first : normals) {
    for (const auto& second : normals) {
      const Linear_Expression a(first[0]*A + first[1]*B);
      const Linear_Expression b(second[0]*A + second[1]*B);
      const bool same = first[0] == second[0] && first[1] == second[1];
      const bool opposite = first[0] == -second[0] && first[1] == -second[1];
      for (int c : {-1, 0, 1}) {
        for (int d : {-1, 0, 1}) {
          for (bool first_open : {false, true}) {
            for (bool second_open : {false, true}) {
              const bool expected_exact = same || (opposite
                && (c+d < 0 || (c+d == 0 && (!first_open || !second_open))));
              NNC_Polyhedron left(2), right(2), literal_union(2);
              left.add_constraint(first_open ? a > c : a >= c);
              right.add_constraint(second_open ? b > d : b >= d);
              if (same) {
                const bool open = c < d ? first_open
                  : c > d ? second_open : first_open && second_open;
                const int threshold = std::min(c, d);
                literal_union.add_constraint(open ? a > threshold : a >= threshold);
              }
              for (unsigned history = 0; history != 3; ++history) {
                NNC_Polyhedron actual(left), donor(right);
                if (history == 1) {
                  (void) actual.minimized_generators();
                  (void) donor.minimized_generators();
                }
                else if (history == 2) {
                  actual.add_constraint(Linear_Expression(1) >= 0);
                  donor.add_constraint(Linear_Expression(1) >= 0);
                }
                if (actual.poly_hull_assign_if_exact(donor) != expected_exact
                    || actual != (expected_exact ? literal_union : left)
                    || donor != right || !actual.OK() || !donor.OK())
                  return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}
#endif // !defined(DERIVED_TEST)

} // namespace

BEGIN_MAIN
  DO_TEST(exact_hull_zero_dimensional_empty_universe_combinations);
  DO_TEST(reject_exact_hull_of_separated_rectangles);
  DO_TEST(exact_hull_of_adjacent_closed_rectangles);
  DO_TEST(exact_hull_with_contained_singleton);
  DO_TEST(reject_exact_hull_of_separated_halfline_and_strip);
  DO_TEST(reject_exact_hull_of_crossing_affine_lines);
  DO_TEST(reject_exact_hull_of_noncomplementary_halfspaces);
  DO_TEST(exact_hull_of_complementary_closed_halfspaces);
  DO_TEST_F8(exact_hull_of_overlapping_icosahedral_prisms);
// Overflowing fixtures require unbounded or checked coefficients.
#ifndef PPL_NATIVE_INTEGERS
  DO_TEST_F64(exact_hull_large_coefficient_high_dimensional_inputs);
#endif
  DO_TEST(exact_hull_of_overlapping_intervals);
  DO_TEST(opposing_recession_rays);
  DO_TEST(halfplane_quadrant_nonconvex_union);
  DO_TEST(latent_empty_exact_unions);
  DO_TEST(member_exact_union_of_known_empty_receiver_keeps_literal_domain);
#if !defined(DERIVED_TEST)
  DO_TEST(bhz09_adjacent_closed_rectangles);
  DO_TEST(bhz09_overlapping_closed_rectangles);
  DO_TEST(bhz09_strict_rectangle_inclusion);
  DO_TEST(bhz09_full_rectangle_and_interior_segment);
  DO_TEST(bhz09_asymmetric_recession_cone_inclusion);
  DO_TEST(bhz09_full_rectangle_and_external_segment);
  DO_TEST(bhz09_collinear_segment_gap);
  DO_TEST(bhz09_collinear_segments_meeting_at_endpoint);
  DO_TEST(bhz09_parallel_affine_lines);
  DO_TEST(bhz09_crossing_affine_lines);
  DO_TEST(bhz09_opposed_half_lines_complete_line);
  DO_TEST(bhz09_overlapping_unbounded_strips);
  DO_TEST(bhz09_unbounded_strip_gap);
  DO_TEST(bhz09_opposed_halfspaces_complete_plane);
  DO_TEST(bhz09_separated_halfspaces);
  DO_TEST(bhz09_adjacent_quadrants_complete_halfplane);
  DO_TEST(bhz09_opposite_quadrants_are_not_convex);
  DO_TEST(bhz09_triangles_partition_closed_square);
  DO_TEST(bhz09_l_shaped_rectangular_union);
  DO_TEST(bhz09_simplex_and_frustum_partition_tetrahedron);
  DO_TEST(bhz09_adjacent_prisms_with_free_line);
  DO_TEST(bhz09_exact_then_inexact_union_history);
  DO_TEST(bhz09_generic_closed_adjacent_rational_segments_are_exact);
  DO_TEST(bhz09_generic_closed_crossing_rays_are_inexact);
  DO_TEST(bhz09_generic_closed_lower_rank_inclusion_is_exact);
  DO_TEST(bhz09_generic_closed_self_union_is_idempotent);
  DO_TEST(bhz09_generic_closed_zero_and_empty_pairs_follow_union_laws);
  DO_TEST(bhz09_generator_built_rectangles_have_an_exact_rational_union);
  DO_TEST(bhz09_generator_built_rectangles_reject_a_partial_rational_seam);
#endif // !defined(DERIVED_TEST)
  DO_TEST(free_hull_exact_interval_unions);
  DO_TEST(free_hull_exact_rectangular_unions);
  DO_TEST(free_hull_rejects_interval_gaps);
  DO_TEST(free_hull_rejects_l_shaped_rectangles);
  DO_TEST(free_hull_empty_positive_dimensional_pairs);
  DO_TEST(free_hull_zero_dimensional_pairs);
  DO_TEST(free_hull_opposed_unbounded_halflines);
  DO_TEST(free_hull_affine_line_segment_unions);
#if defined(DERIVED_TEST)
  DO_TEST(free_hull_nnc_common_boundary_truth_table);
#endif // defined(DERIVED_TEST)
#if !defined(DERIVED_TEST)
  DO_TEST(closed_halfplane_unions_match_the_scalar_normal_oracle);
  DO_TEST(nnc_halfplane_unions_distinguish_open_and_closed_seams);
#endif // !defined(DERIVED_TEST)
END_MAIN
