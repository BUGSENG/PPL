/* Test BD_Shape::affine_image().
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

/*! @verifies PPL-SPEC-001111 */
bool
negate_self_reverses_unary_bound() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 1);
  bds.add_constraint(y <= 2);
  bds.add_constraint(z >= 3);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, -x);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x >= -1);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(z >= 3);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, -x) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
negated_copy_transfers_lower_bound() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 1);
  bds.add_constraint(y <= 2);
  bds.add_constraint(z >= 3);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, -z);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= -3);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(z >= 3);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, -z) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
negated_offset_copy_encloses_interval() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 1);
  bds.add_constraint(y <= 2);
  bds.add_constraint(y >= 1);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, -y + 1);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 0);
  known_result.add_constraint(x >= -1);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, -y + 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
negative_denominator_copy_preserves_difference_equality() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 1);
  bds.add_constraint(y <= 2);
  bds.add_constraint(y >= 1);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, -2*y + 1, -2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*x - 2*y == -1);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, -2*y + 1, -2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
positive_denominator_negated_copy_encloses_interval() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 1);
  bds.add_constraint(y <= 2);
  bds.add_constraint(y >= 1);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, -2*y + 1, 2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*x <= -1);
  known_result.add_constraint(2*x >= -3);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, -2*y + 1, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
positive_self_scaling_preserves_difference_interval() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 1);
  bds.add_constraint(x >= 0);
  bds.add_constraint(y <= 2);
  bds.add_constraint(y >= -1);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, 2*x + y + 1);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 5);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= -1);
  known_result.add_constraint(x - y <= 3);
  known_result.add_constraint(x - y >= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, 2*x + y + 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
negative_self_scaling_reverses_difference_interval() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 1);
  bds.add_constraint(x >= 0);
  bds.add_constraint(y <= 2);
  bds.add_constraint(y >= -1);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, -2*x + y + 1);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 3);
  known_result.add_constraint(x >= -2);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= -1);
  known_result.add_constraint(x - y <= 1);
  known_result.add_constraint(x - y >= -1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, -2*x + y + 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
mixed_sign_positive_denominator_image_encloses_extrema() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 1);
  bds.add_constraint(x >= 0);
  bds.add_constraint(y <= 2);
  bds.add_constraint(y >= -1);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, 2*x - 3*y + 1, 5);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(5*x <= 6);
  known_result.add_constraint(x >= -1);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= -1);

  bool ok = check_result(bds, known_result, "9.54e-8", "6.75e-8", "4.77e-8");

  print_constraints(bds, "*** bds.affine_image(x, 2*x - 3*y + 1, 5) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
negative_self_and_other_coefficients_enclose_extrema() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 1);
  bds.add_constraint(x >= 0);
  bds.add_constraint(y <= 2);
  bds.add_constraint(y >= -1);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, -2*x - 3*y + 1, 5);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(5*x <= 4);
  known_result.add_constraint(5*x >= -7);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= -1);

  bool ok = check_result(bds, known_result, "2.15e-7", "1.36e-7", "9.54e-8");

  print_constraints(bds, "*** bds.affine_image(x, -2*x - 3*y + 1, 5) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
negative_denominator_image_preserves_difference_interval() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 1);
  bds.add_constraint(x >= 0);
  bds.add_constraint(y <= 2);
  bds.add_constraint(y >= -1);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, 2*x - 3*y + 1, -5);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(5*x >= -6);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= -1);
  known_result.add_constraint(5*x - 5*y <= 1);
  known_result.add_constraint(5*x - 5*y >= -7);

  bool ok = check_result(bds, known_result, "1.91e-7", "1.17e-7", "9.54e-8");

  print_constraints(bds, "*** bds.affine_image(x, 2*x - 3*y + 1, -5) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
multi_axis_fractional_image_derives_relational_upper_bounds() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);
  bds.add_constraint(y >= 0);
  bds.add_constraint(y <= 2);
  bds.add_constraint(z <= 3);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, y + 5*z, 3);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*x <= 17);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(z <= 3);
  known_result.add_constraint(x - y <= 5);
  known_result.add_constraint(3*x - 3*z <= 8);

  bool ok = check_result(bds, known_result, "1.12e-6", "6.56e-7", "4.77e-7");

  print_constraints(bds, "*** bds.affine_image(x, y + 5*z, 3) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(negate_self_reverses_unary_bound);
  DO_TEST(negated_copy_transfers_lower_bound);
  DO_TEST(negated_offset_copy_encloses_interval);
  DO_TEST(negative_denominator_copy_preserves_difference_equality);
  DO_TEST(positive_denominator_negated_copy_encloses_interval);
  DO_TEST(positive_self_scaling_preserves_difference_interval);
  DO_TEST(negative_self_scaling_reverses_difference_interval);
  DO_TEST(mixed_sign_positive_denominator_image_encloses_extrema);
  DO_TEST(negative_self_and_other_coefficients_enclose_extrema);
  DO_TEST(negative_denominator_image_preserves_difference_interval);
  DO_TEST(multi_axis_fractional_image_derives_relational_upper_bounds);
END_MAIN
