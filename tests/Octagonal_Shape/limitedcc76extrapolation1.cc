/* Test Octagonal_Shape::limited_CC76_extrapolation_assign().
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

  Constraint_System cs1;
  cs1.insert(x <= 1);
  cs1.insert(y >= 4);
  TOctagonal_Shape oct1(cs1);

  Constraint_System cs2;
  cs2.insert(x == 0);
  cs2.insert(y >= 5);
  TOctagonal_Shape oct2(cs2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(x >= 20);
  cs.insert(y >= 3);

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y >= 3);
  known_result.add_constraint(y - x >= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test02() {
  TOctagonal_Shape oct1(0);
  TOctagonal_Shape oct2(0);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(0);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test03() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A == -2);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A == -2);
  oct2.add_constraint(B == 3);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(A <= 0);
  cs.insert(A - B <= 6);

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A == -2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test04() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A <= 4);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A == -2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(A <= 0);
  cs.insert(A - B <= 6);

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(2);


  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test05() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(3);
  oct1.add_constraint(A <= 4);
  oct1.add_constraint(B >= 1);

  TOctagonal_Shape oct2(3);
  oct2.add_constraint(A <= -2);
  oct2.add_constraint(B >= 4);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(A <= 5);

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 5);
  known_result.add_constraint(B >= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test06() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A <= 4);
  oct1.add_constraint(B >= 1);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A <= -2);
  oct2.add_constraint(B >= 4);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A + B <= 6);

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test07() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A <= 4);
  oct1.add_constraint(B >= 1);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A <= -2);
  oct2.add_constraint(B >= 4);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A - B <= 6);

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 1);
  known_result.add_constraint(A - B <= 6);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test08() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A <= 4);
  oct1.add_constraint(A >= 5);
  oct1.add_constraint(B >= 1);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A <= -2);
  oct2.add_constraint(A >= 3);
  oct2.add_constraint(B >= 4);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A - B <= 6);

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test09() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A <= 4);
  oct1.add_constraint(B >= 1);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A <= -2);
  oct2.add_constraint(A >= 3);
  oct2.add_constraint(B >= 4);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A - B <= 6);

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(B >= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test10() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TOctagonal_Shape oct1(4);
  oct1.add_constraint(A <= 4);
  oct1.add_constraint(B <= 6);
  oct1.add_constraint(C - D == 5);

  TOctagonal_Shape oct2(4);
  oct2.add_constraint(A <= 4);
  oct2.add_constraint(C - D == 5);
  oct2.add_constraint(B <= 5);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(A == 4);
  cs.insert(C - D == 5);
  cs.insert(A - B <= 6);

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(C - D == 5);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test11() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A <= 4);
  oct1.add_constraint(B >= 1);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A <= -2);
  oct2.add_constraint(A >= 3);
  oct2.add_constraint(B >= 4);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A - 2*B <= 6);

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(B >= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test12() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A <= 2);
  oct1.add_constraint(A >= 3);

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A <= 1);
  oct2.add_constraint(B == -1);
  oct2.add_constraint(A >= 4);
  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(A <= 2);

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test13() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct1(3);
  oct1.add_constraint(C <= 4);
  oct1.add_constraint(B >= 2);

  TOctagonal_Shape oct2(3);
  oct2.add_constraint(C <= 3);
  oct2.add_constraint(B >= 3);
  oct2.add_constraint(A <= 3);
  oct2.add_constraint(A >= 5);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(C <= 2);

  print_constraints(cs, "*** cs ***");

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C <= 4);
  known_result.add_constraint(B >= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

   return ok;
}

bool
test14() {
  Variable y(1);

  TOctagonal_Shape oc1(1);
  TOctagonal_Shape oc2(2);

  Constraint_System cs;
  cs.insert(y <= 9);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::limited_CC76_extrapolation_assign(oc2, cs): it is
    // illegal to apply this method to two polyhedra that are not
    // dimension-compatible.
    oc2.limited_CC76_extrapolation_assign(oc1, cs);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

bool
test15() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(x - y >= 0);
  oc1.add_constraint(x >= 0);
  oc1.add_constraint(x <= 2);

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(x - y >= 0);
  oc2.add_constraint(x >= 0);
  oc2.add_constraint(x <= 5);

  Constraint_System cs;
  cs.insert(z <= 5);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::limited_CC76_extrapolation_assign(oc, cs): it is
    // illegal to apply this method to a system of constraints that
    // is not dimension-compatible with the two polyhedra.
    oc2.limited_CC76_extrapolation_assign(oc1, cs);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

bool
test16() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(x - y >= 0);
  oc1.add_constraint(x >= 0);
  oc1.add_constraint(x <= 2);

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(x - y >= 0);
  oc2.add_constraint(x >= 0);
  oc2.add_constraint(x <= 5);

  Constraint_System cs;
  cs.insert(x < 5);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::limited_CC76_extrapolation_assign(bd, cs): it is
    // illegal to apply this method to a system of constraints that
    // has a strict-inequality.
    oc2.limited_CC76_extrapolation_assign(oc1, cs);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

bool
test17() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(3, EMPTY);
  TOctagonal_Shape oct2(3, EMPTY);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(A + B <= 0);

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

  return ok;
}

bool
test18() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(3);
  oct1.add_constraint(A - B <= 1);

  TOctagonal_Shape oct2(3, EMPTY);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Constraint_System cs;
  cs.insert(A - B <= 2);

  oct1.limited_CC76_extrapolation_assign(oct2, cs);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A - B <= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1,
                    "*** oct1.limited_CC76_extrapolation_assign(oct2) ***");

  return ok;
}

bool
check_limited_result(const TOctagonal_Shape& result,
                     const TOctagonal_Shape& previous,
                     const TOctagonal_Shape& current,
                     const C_Polyhedron& known_result) {
  print_constraints(result, "*** limited CC76 result ***");
  print_constraints(known_result, "*** known_result ***");

  return result.OK()
    && known_result.OK()
    && C_Polyhedron(result.constraints()) == known_result
    && result.contains(previous)
    && result.contains(current);
}

bool
test_redundant_fractional_interval_limits() {
  Variable A(0);

  TOctagonal_Shape previous(1);
  previous.add_constraint(A >= -1);
  previous.add_constraint(2*A <= -1);

  TOctagonal_Shape current(1);
  current.add_constraint(A >= -1);
  current.add_constraint(A <= 0);
  const TOctagonal_Shape before(current);

  Constraint_System limits;
  limits.insert(4*A <= 1);
  limits.insert(3*A <= 1);

  // The default zero stop point retains the growing upper bound at zero.
  C_Polyhedron known_result(1);
  known_result.add_constraint(A >= -1);
  known_result.add_constraint(A <= 0);

  current.limited_CC76_extrapolation_assign(previous, limits);
  return check_limited_result(current, previous, before, known_result);
}

bool
test_fractional_limits_with_stable_equality() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape previous(2);
  previous.add_constraint(A == 0);
  previous.add_constraint(B >= 0);
  previous.add_constraint(B <= 3);

  TOctagonal_Shape current(2);
  current.add_constraint(A == 0);
  current.add_constraint(B >= 0);
  current.add_constraint(B <= 4);
  const TOctagonal_Shape before(current);

  Constraint_System limits;
  limits.insert(4*A <= 1);
  limits.insert(3*A <= 1);
  limits.insert(-4*A <= 1);
  limits.insert(-3*A <= 1);
  limits.insert(B <= 5);

  // Both signs of the fractional limits leave the affine equality intact.
  C_Polyhedron known_result(2);
  known_result.add_constraint(A == 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 5);

  current.limited_CC76_extrapolation_assign(previous, limits);
  return check_limited_result(current, previous, before, known_result);
}

bool
test_mixed_representable_limits() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape previous(2);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 3);
  previous.add_constraint(B >= 0);
  previous.add_constraint(B <= 5);

  TOctagonal_Shape current(2);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 4);
  current.add_constraint(B >= 0);
  current.add_constraint(B <= 6);
  const TOctagonal_Shape before(current);

  Constraint_System limits;
  limits.insert(A <= 5);
  limits.insert(B <= 7);
  limits.insert(A + B <= 10);
  limits.insert(A + B <= 9);
  limits.insert(A + B == 10);

  // Only the first three limits hold throughout the current rectangle.
  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A <= 5);
  known_result.add_constraint(B <= 7);
  known_result.add_constraint(A + B <= 10);

  current.limited_CC76_extrapolation_assign(previous, limits);
  return check_limited_result(current, previous, before, known_result);
}

// The current rectangle satisfies this supplied limit, but its unequal
// coefficients are outside the octagonal fragment.
bool
test_satisfied_non_fragment_limit() {
  const Variable A(0), B(1);

  TOctagonal_Shape previous(2);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 3);
  previous.add_constraint(B >= 0);
  previous.add_constraint(B <= 5);
  TOctagonal_Shape current(2);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 4);
  current.add_constraint(B >= 0);
  current.add_constraint(B <= 6);
  const C_Polyhedron before(current.constraints()), old(previous.constraints());

  const Constraint non_fragment_limit(A + 2*B <= 16);
  if (!before.contains(old)
      || !before.relation_with(non_fragment_limit)
          .implies(Poly_Con_Relation::is_included())) {
    return false;
  }
  Constraint_System limits;
  limits.insert(A <= 5);
  limits.insert(B <= 7);
  limits.insert(non_fragment_limit);
  current.limited_CC76_extrapolation_assign(previous, limits);

  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 5);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 7);
  const C_Polyhedron after(current.constraints());

  // The result includes (5,7), where A + 2*B = 19 > 16.
  const Generator corner(point(5*A + 7*B));
  C_Polyhedron witness(2, EMPTY);
  witness.add_generator(corner);
  print_constraints(current, "*** satisfied non-fragment limit ***");
  print_constraints(expected, "*** expected rectangle ***");
  return current.OK() && previous.OK() && before.OK() && old.OK()
    && after.OK() && expected.OK() && witness.OK()
    && after == expected && after.contains(before) && after.contains(old)
    && after.relation_with(corner).implies(Poly_Gen_Relation::subsumes())
    && witness.relation_with(non_fragment_limit)
         .implies(Poly_Con_Relation::is_disjoint())
    && !after.relation_with(non_fragment_limit)
          .implies(Poly_Con_Relation::is_included());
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
  DO_TEST(test13);
  DO_TEST(test14);
  DO_TEST(test15);
  DO_TEST(test16);
  DO_TEST(test17);
  DO_TEST(test18);
  DO_TEST(test_redundant_fractional_interval_limits);
  DO_TEST(test_fractional_limits_with_stable_equality);
  DO_TEST(test_mixed_representable_limits);
  DO_TEST(test_satisfied_non_fragment_limit);
END_MAIN

