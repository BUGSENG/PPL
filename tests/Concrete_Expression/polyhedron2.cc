/* Test Polyhedron::refine_fp_interval_abstract_store,
   Polyhedron::refine_with_linear_form_inequality and
   Polyhedron::generalized_refine_with_linear_form_inequality.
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
#include <cmath>
#include <limits>

namespace {

// The binary roundings of one third require denominators beyond the native
// narrow coefficient types. Use an exact dyadic fraction in those profiles.
#if defined(PPL_NATIVE_INTEGERS) && PPL_COEFFICIENT_BITS <= 16
constexpr int fixture_divisor = 4;
#else
constexpr int fixture_divisor = 3;
#endif

// Tests incompatible dimensions.
/*!
  \brief Check polyhedral linear form refinement rejects dimension mismatch.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
polyhedral_linear_form_refinement_rejects_dimension_mismatch() {
  C_Polyhedron pol(1);
  FP_Interval_Abstract_Store store(1);
  store.set_interval(Variable(0), FP_Interval(0));
  try {
    FP_Linear_Form l1(Variable(3));
    FP_Linear_Form l2;
    pol.refine_with_linear_form_inequality(l1, l2);
  }
  catch (std::invalid_argument&) {
    try {
      FP_Linear_Form l1;
      FP_Linear_Form l2(Variable(3));
      pol.refine_with_linear_form_inequality(l1, l2);
    }
    catch (std::invalid_argument&) {
      nout << "incompatible dimensions." << endl;
      return true;
    }
  }

  return false;
}

// Tests A <= [57, 57].
/*!
  \brief Check polyhedral linear form refinement imposes constant upper
  bound.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
polyhedral_linear_form_refinement_imposes_constant_upper_bound() {
  C_Polyhedron ph(1);
  FP_Interval_Abstract_Store store(1);
  store.set_interval(Variable(0), FP_Interval(static_cast<FP_Interval::boundary_type>(1.5)));
  FP_Interval interval(57);
  FP_Linear_Form lf1(Variable(0));
  FP_Linear_Form lf2(interval);
  ph.refine_with_linear_form_inequality(lf1, lf2);
  print_constraints(ph, "*** A <= [57, 57] ***");
  C_Polyhedron known_result(1);
  known_result.refine_with_constraint(Variable(0) <= 57);
  print_constraints(known_result, "*** known_result ***");

  return ph == known_result;
}

// Tests -A <= 0 && A <= 2 && -A <= 1 && -B <= -1 && C = 0.
/*!
  \brief Check polyhedral mixed linear form relations preserve equalities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
polyhedral_mixed_linear_form_relations_preserve_equalities() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  FP_Interval_Abstract_Store store(3);
  FP_Interval tmp(0);
  store.set_interval(A, tmp);
  store.set_interval(B, tmp);
  store.set_interval(C, tmp);

  C_Polyhedron ph(3);
  ph.refine_with_linear_form_inequality(-FP_Linear_Form(A),
                                 FP_Linear_Form(FP_Interval(0)));
  ph.refine_with_linear_form_inequality(FP_Linear_Form(A),
                                 FP_Linear_Form(FP_Interval(2)));
  ph.refine_with_linear_form_inequality(-FP_Linear_Form(A),
                                 FP_Linear_Form(FP_Interval(1)));
  ph.refine_with_linear_form_inequality(-FP_Linear_Form(B),
                                 FP_Linear_Form(FP_Interval(-1)));
  ph.generalized_refine_with_linear_form_inequality(
    FP_Linear_Form(C), FP_Linear_Form(tmp), EQUAL);
  ph.generalized_refine_with_linear_form_inequality(
    FP_Linear_Form(C), FP_Linear_Form(tmp), NOT_EQUAL);
  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B >= 1);
  known_result.add_constraint(C == 0);
  print_constraints(known_result, "*** known_result ***");

  return ph == known_result;
}

// Tests -A <= -1/3 && A <= 2/3 && -B <= 0 && B <= 1/3
// and refine_fp_interval_abstract_store.
/*!
  \brief Check polyhedral rational refinement tightens interval store.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
  @verifies PPL-SPEC-001378
*/
bool
polyhedral_rational_refinement_tightens_interval_store() {
  Variable A(0);
  Variable B(1);
  FP_Interval tmp0(0);
  tmp0.join_assign(10);
  FP_Interval_Abstract_Store store(2);
  store.set_interval(A, tmp0);
  store.set_interval(B, tmp0);
  FP_Linear_Form la(A);
  FP_Linear_Form lb(B);

  FP_Interval tmp(2);
  tmp /= FP_Interval(fixture_divisor);

  C_Polyhedron ph(2);
  ph.generalized_refine_with_linear_form_inequality(
    FP_Linear_Form(tmp), la, GREATER_THAN);
  tmp = -1;
  tmp /= FP_Interval(fixture_divisor);
  ph.generalized_refine_with_linear_form_inequality(
    FP_Linear_Form(tmp), -la, GREATER_OR_EQUAL);
  tmp = 1;
  tmp /= FP_Interval(fixture_divisor);
  ph.generalized_refine_with_linear_form_inequality(
    lb, FP_Linear_Form(tmp), LESS_OR_EQUAL);
  tmp = 0;
  ph.generalized_refine_with_linear_form_inequality(
    -lb, FP_Linear_Form(tmp), LESS_THAN);

  C_Polyhedron known_result1(2);
  known_result1.add_constraint(fixture_divisor*A >= 1);
  known_result1.add_constraint(fixture_divisor*A <= 2);
  known_result1.add_constraint(B >= 0);
  known_result1.add_constraint(fixture_divisor*B <= 1);
  print_constraints(known_result1, "*** known_result1 ***");

  Box<FP_Interval> box(ph);
  print_constraints(ph, "*** ph ***");
  print_constraints(box, "*** box ***");

  bool ok1 = ph.contains(known_result1);

  ph.refine_fp_interval_abstract_store(store);
  nout << "*** FP_Interval_Abstract_Store ***" << endl;

  nout << "tmp0 = " << tmp0 << endl;

  nout << "A = " << store.get_interval(A) << endl;
  bool ok2 = tmp0.contains(store.get_interval(A));

  nout << "B = " << store.get_interval(B) << endl;
  bool ok3 = tmp0.contains(store.get_interval(B));

  return ok1 && ok2 && ok3;

}

// Tests (2/d)*B + [-0.5, 0.5] >= (1/d)*A, with d the fixture divisor.
// where A = B = [-1, 1].
/*!
  \brief Check nnc uncertain rational relation tightens interval store.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
  @verifies PPL-SPEC-001378
*/
bool
nnc_uncertain_rational_relation_tightens_interval_store() {
  Variable A(0);
  Variable B(1);
  FP_Interval tmp0(-1);
  tmp0.join_assign(1);
  FP_Interval_Abstract_Store store(2);
  store.set_interval(A, tmp0);
  store.set_interval(B, tmp0);
  FP_Interval tmp(1);
  tmp /= FP_Interval(fixture_divisor);
  FP_Linear_Form la(A);
  la *= tmp;
  FP_Linear_Form lb(B);
  tmp += tmp;
  lb *= tmp;
  tmp.lower() = static_cast<FP_Interval::boundary_type>(-0.5);
  tmp.upper() = static_cast<FP_Interval::boundary_type>(0.5);
  lb += tmp;

  NNC_Polyhedron ph(2);
  FP_Linear_Form l(tmp0);
  ph.affine_form_image(A, l);
  ph.affine_form_image(B, l);
  ph.generalized_refine_with_linear_form_inequality(
    lb, la, GREATER_OR_EQUAL);
  print_constraints(ph, "*** ph ***");

  NNC_Polyhedron known_result1(2);
  known_result1.add_constraint(2*A <= 4*B + fixture_divisor);
  known_result1.add_constraint(A >= -1);
  known_result1.add_constraint(A <= 1);
  known_result1.add_constraint(B >= -1);
  known_result1.add_constraint(B <= 1);
  print_constraints(known_result1, "*** known_result1 ***");

  bool ok1 = ph.contains(known_result1);

  ph.refine_fp_interval_abstract_store(store);
  nout << "*** FP_Interval_Abstract_Store ***" << endl;

  nout << "A = " << store.get_interval(A) << endl;
  bool ok2 = tmp0.contains(store.get_interval(A));

  nout << "B = " << store.get_interval(B) << endl;
  bool ok3 = tmp0.contains(store.get_interval(B));

  return ok1 && ok2 && ok3;
}


// The input forms always have finite, bounded coefficients.  Only their
// subtraction or their coordinate-box overapproximation can overflow.
// The mandatory oracle is exact_filter <= result <= initial; these cases
// deliberately do not prescribe the precision of an overflow fallback.
/* @verifies PPL-SPEC-001376 */
template <typename PH>
PH
bounded_form_frame() {
  const Variable B(1), C(2), D(3);
  PH result(4);
  result.add_constraint(2*B == 1);
  result.add_constraint(C == -2);
  result.add_constraint(2*D == 3);
  return result;
}

/* @verifies PPL-SPEC-001376 */
FP_Interval
finite_form_coefficient(FP_Interval::boundary_type lower,
                        FP_Interval::boundary_type upper) {
  FP_Interval result(lower);
  result.join_assign(upper);
  return result;
}

/* @verifies PPL-SPEC-001376 */
template <typename PH>
bool
check_bounded_form_enclosure(const PH& initial, const PH& exact_filter,
                             const FP_Linear_Form& left,
                             const FP_Linear_Form& right,
                             Relation_Symbol relation, const char* label) {
  const PH saved_initial(initial);
  const FP_Linear_Form saved_left(left), saved_right(right);
  if (left.overflows() || right.overflows()) {
    nout << "input form is not bounded: " << label << endl;
    return false;
  }
  PH result(initial);
  if (relation == LESS_OR_EQUAL) {
    result.refine_with_linear_form_inequality(left, right);
  }
  else if (relation == LESS_THAN) {
    result.refine_with_linear_form_inequality(left, right, true);
  }
  else {
    result.generalized_refine_with_linear_form_inequality(left, right,
                                                         relation);
  }
  const bool ok = initial.OK() && exact_filter.OK() && result.OK()
    && initial.space_dimension() == result.space_dimension()
    && exact_filter.space_dimension() == result.space_dimension()
    && initial.contains(exact_filter)
    && result.contains(exact_filter) && initial.contains(result)
    && initial == saved_initial
    && left.OK() && right.OK()
    && left.space_dimension() == saved_left.space_dimension()
    && right.space_dimension() == saved_right.space_dimension()
    && left == saved_left && right == saved_right;
  if (!ok) {
    nout << label << endl;
    print_constraints(initial, "*** bounded-form initial frame ***");
    print_constraints(result, "*** bounded-form filter enclosure ***");
    print_constraints(exact_filter, "*** literal exact filter ***");
  }
  return ok;
}

/*!
  \brief Check finite max difference preserves negative halfline.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
finite_max_difference_preserves_negative_halfline() {
  const Variable A(0);
  const FP_Interval::boundary_type maximum
    = std::numeric_limits<FP_Interval::boundary_type>::max();
  FP_Linear_Form left(A), right(A);
  left *= FP_Interval(maximum);
  right *= FP_Interval(-maximum);
  const C_Polyhedron initial = bounded_form_frame<C_Polyhedron>();
  C_Polyhedron exact(initial);
  exact.add_constraint(A <= 0);
  return check_bounded_form_enclosure(initial, exact, left, right,
                                      LESS_OR_EQUAL, "2*maximum*A <= 0");
}

/*!
  \brief Check finite max difference preserves positive halfline.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
finite_max_difference_preserves_positive_halfline() {
  const Variable A(0);
  const FP_Interval::boundary_type maximum
    = std::numeric_limits<FP_Interval::boundary_type>::max();
  FP_Linear_Form left(A), right(A);
  left *= FP_Interval(-maximum);
  right *= FP_Interval(maximum);
  const C_Polyhedron initial = bounded_form_frame<C_Polyhedron>();
  C_Polyhedron exact(initial);
  exact.add_constraint(A >= 0);
  return check_bounded_form_enclosure(initial, exact, left, right,
                                      LESS_OR_EQUAL, "-2*maximum*A <= 0");
}

/*!
  \brief Check finite max difference preserves strict negative halfline.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
finite_max_difference_preserves_strict_negative_halfline() {
  const Variable A(0);
  const FP_Interval::boundary_type maximum
    = std::numeric_limits<FP_Interval::boundary_type>::max();
  FP_Linear_Form left(A), right(A);
  left *= FP_Interval(maximum);
  right *= FP_Interval(-maximum);
  const NNC_Polyhedron initial = bounded_form_frame<NNC_Polyhedron>();
  NNC_Polyhedron exact(initial);
  exact.add_constraint(A < 0);
  return check_bounded_form_enclosure(initial, exact, left, right,
                                      LESS_THAN, "2*maximum*A < 0");
}

/*!
  \brief Check finite max reversed filter preserves strict positive halfline.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
finite_max_reversed_filter_preserves_strict_positive_halfline() {
  const Variable A(0);
  const FP_Interval::boundary_type maximum
    = std::numeric_limits<FP_Interval::boundary_type>::max();
  FP_Linear_Form left(A), right(A);
  left *= FP_Interval(maximum);
  right *= FP_Interval(-maximum);
  const NNC_Polyhedron initial = bounded_form_frame<NNC_Polyhedron>();
  NNC_Polyhedron exact(initial);
  exact.add_constraint(A > 0);
  return check_bounded_form_enclosure(initial, exact, left, right,
                                      GREATER_THAN, "2*maximum*A > 0");
}

/*!
  \brief Check finite constant difference preserves tautological filter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
finite_constant_difference_preserves_tautological_filter() {
  const Variable A(0);
  const FP_Interval::boundary_type maximum
    = std::numeric_limits<FP_Interval::boundary_type>::max();
  FP_Linear_Form left(A);
  left *= FP_Interval(maximum);
  FP_Linear_Form right(left);
  left += FP_Interval(-maximum);
  right += FP_Interval(maximum);
  const NNC_Polyhedron initial = bounded_form_frame<NNC_Polyhedron>();
  // maximum*A-maximum < maximum*A+maximum for every real A.
  bool ok = check_bounded_form_enclosure(initial, initial, left, right,
                                         LESS_THAN, "constant difference < 0");
  ok &= check_bounded_form_enclosure(initial, initial, left, right,
                                     LESS_OR_EQUAL, "constant difference <= 0");
  return ok;
}

/*!
  \brief Check finite max difference retains a rational correlated filter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
finite_max_difference_retains_a_rational_correlated_filter() {
  const Variable A(0), B(1);
  const FP_Interval::boundary_type maximum
    = std::numeric_limits<FP_Interval::boundary_type>::max();
  FP_Linear_Form left(A + B), right(A + B);
  left *= FP_Interval(maximum);
  right *= FP_Interval(-maximum);
  NNC_Polyhedron initial = bounded_form_frame<NNC_Polyhedron>();
  initial.add_constraint(A >= -2);
  initial.add_constraint(A <= 2);
  NNC_Polyhedron exact(initial);
  exact.add_constraint(2*A <= -1);
  bool ok = check_bounded_form_enclosure(initial, exact, left, right,
                                         LESS_OR_EQUAL, "maximum*(A+B) <= -maximum*(A+B)");
  exact.add_constraint(2*A < -1);
  ok &= check_bounded_form_enclosure(initial, exact, left, right,
                                     LESS_THAN, "strict correlated difference");
  return ok;
}

/*!
  \brief Check bounded positive coefficient on free coordinate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
bounded_positive_coefficient_on_free_coordinate() {
  const Variable A(0);
  FP_Linear_Form left(A);
  left *= finite_form_coefficient(1, 2);
  const FP_Linear_Form right(FP_Interval(0));
  const NNC_Polyhedron initial = bounded_form_frame<NNC_Polyhedron>();
  NNC_Polyhedron exact(initial);
  exact.add_constraint(A <= 0);
  bool ok = check_bounded_form_enclosure(initial, exact, left, right,
                                         LESS_OR_EQUAL, "[1,2]*A <= 0 with free A");
  exact.add_constraint(A < 0);
  ok &= check_bounded_form_enclosure(initial, exact, left, right,
                                     LESS_THAN, "[1,2]*A < 0 with free A");
  return ok;
}

/*!
  \brief Check bounded negative coefficient on free coordinate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
bounded_negative_coefficient_on_free_coordinate() {
  const Variable A(0);
  FP_Linear_Form left(A);
  left *= finite_form_coefficient(-2, -1);
  const FP_Linear_Form right(FP_Interval(0));
  const NNC_Polyhedron initial = bounded_form_frame<NNC_Polyhedron>();
  NNC_Polyhedron exact(initial);
  exact.add_constraint(A >= 0);
  bool ok = check_bounded_form_enclosure(initial, exact, left, right,
                                         LESS_OR_EQUAL, "[-2,-1]*A <= 0 with free A");
  exact.add_constraint(A > 0);
  ok &= check_bounded_form_enclosure(initial, exact, left, right,
                                     LESS_THAN, "[-2,-1]*A < 0 with free A");
  return ok;
}

/*!
  \brief Check bounded zero lower coefficient on free coordinate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
bounded_zero_lower_coefficient_on_free_coordinate() {
  const Variable A(0);
  FP_Linear_Form left(A);
  left *= finite_form_coefficient(0, 2);
  const FP_Linear_Form right(FP_Interval(-1));
  const NNC_Polyhedron initial = bounded_form_frame<NNC_Polyhedron>();
  NNC_Polyhedron exact(initial);
  exact.add_constraint(2*A <= -1);
  // For negative A the smallest selected product is 2*A; for A>=0
  // all selected products are nonnegative.  Coefficient 2 is a witness.
  bool ok = check_bounded_form_enclosure(initial, exact, left, right,
                                         LESS_OR_EQUAL, "[0,2]*A <= -1");
  exact.add_constraint(2*A < -1);
  ok &= check_bounded_form_enclosure(initial, exact, left, right,
                                     LESS_THAN, "[0,2]*A < -1");
  return ok;
}

/*!
  \brief Check bounded interval coefficients on one sided coordinates.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
bounded_interval_coefficients_on_one_sided_coordinates() {
  const Variable A(0);
  const FP_Linear_Form right(FP_Interval(-1));
  FP_Linear_Form positive(A);
  positive *= finite_form_coefficient(1, 2);
  C_Polyhedron lower_bounded = bounded_form_frame<C_Polyhedron>();
  lower_bounded.add_constraint(A >= -2);
  C_Polyhedron lower_exact(lower_bounded);
  lower_exact.add_constraint(2*A <= -1);
  bool ok = check_bounded_form_enclosure(lower_bounded, lower_exact,
                                         positive, right, LESS_OR_EQUAL,
                                         "[1,2]*A <= -1 with A>=-2");
  FP_Linear_Form negative(A);
  negative *= finite_form_coefficient(-2, -1);
  C_Polyhedron upper_bounded = bounded_form_frame<C_Polyhedron>();
  upper_bounded.add_constraint(A <= 2);
  C_Polyhedron upper_exact(upper_bounded);
  upper_exact.add_constraint(2*A >= 1);
  ok &= check_bounded_form_enclosure(upper_bounded, upper_exact,
                                     negative, right, LESS_OR_EQUAL,
                                     "[-2,-1]*A <= -1 with A<=2");
  return ok;
}

/*!
  \brief Check finite coordinate box overflows coefficient residual.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
finite_coordinate_box_overflows_coefficient_residual() {
  const Variable A(0);
  typedef FP_Interval::boundary_type Boundary;
  const Boundary maximum = std::numeric_limits<Boundary>::max();
  const Boundary half_maximum = maximum*Boundary(0.5);
  FP_Linear_Form left(A);
  left *= finite_form_coefficient(half_maximum, maximum);
  const FP_Linear_Form right(FP_Interval(0));
  NNC_Polyhedron initial = bounded_form_frame<NNC_Polyhedron>();
  initial.add_constraint(A >= -8);
  initial.add_constraint(A <= 8);
  NNC_Polyhedron exact(initial);
  exact.add_constraint(A <= 0);
  // All selected coefficients are positive, although residual multiplication
  // by the finite [-8,8] coordinate box cannot remain finite.
  bool ok = check_bounded_form_enclosure(initial, exact, left, right,
                                         LESS_OR_EQUAL, "[maximum/2,maximum]*A <= 0");
  exact.add_constraint(A < 0);
  ok &= check_bounded_form_enclosure(initial, exact, left, right,
                                     LESS_THAN, "[maximum/2,maximum]*A < 0");
  return ok;
}

/*!
  \brief Check finite correlated boxes overflow residual accumulation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001376
*/
bool
finite_correlated_boxes_overflow_residual_accumulation() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  typedef FP_Interval::boundary_type Boundary;
  const Boundary scale
    = std::ldexp(Boundary(1), std::numeric_limits<Boundary>::max_exponent-2);
  const Boundary three_scale = Boundary(3)*scale;
  FP_Linear_Form left(A + D + E);
  left *= finite_form_coefficient(scale, three_scale);
  const FP_Linear_Form right(FP_Interval(0));
  NNC_Polyhedron initial(5);
  initial.add_constraint(A >= -2);
  initial.add_constraint(A <= 2);
  initial.add_constraint(2*B == 1);
  initial.add_constraint(C == -2);
  initial.add_constraint(D == A);
  initial.add_constraint(E == A);
  NNC_Polyhedron exact(initial);
  exact.add_constraint(A <= 0);
  // Here A=D=E.  Every selected sum coefficient lies in [3*scale,9*scale]
  // and is positive, so the exact filter is still A<=0 (or A<0).
  // Each box residual [-2*scale,2*scale] is finite, but their accumulated
  // enclosure reaches 4*scale, beyond the largest finite boundary.
  bool ok = check_bounded_form_enclosure(initial, exact, left, right,
                                         LESS_OR_EQUAL, "correlated finite residual sum <= 0");
  exact.add_constraint(A < 0);
  ok &= check_bounded_form_enclosure(initial, exact, left, right,
                                     LESS_THAN, "correlated finite residual sum < 0");
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(polyhedral_linear_form_refinement_rejects_dimension_mismatch);
  DO_TEST(polyhedral_linear_form_refinement_imposes_constant_upper_bound);
  DO_TEST(polyhedral_mixed_linear_form_relations_preserve_equalities);
#if defined(PPL_NATIVE_INTEGERS) && PPL_COEFFICIENT_BITS <= 16
  DO_TEST(polyhedral_rational_refinement_tightens_interval_store);
  DO_TEST(nnc_uncertain_rational_relation_tightens_interval_store);
#else
  if (sizeof(ANALYZER_FP_FORMAT) == 4) {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 32
    DO_TEST(polyhedral_rational_refinement_tightens_interval_store);
    DO_TEST(nnc_uncertain_rational_relation_tightens_interval_store);
#else
    DO_TEST_F32A(polyhedral_rational_refinement_tightens_interval_store);
#ifdef NDEBUG
    DO_TEST_F16(nnc_uncertain_rational_relation_tightens_interval_store);
#else
    DO_TEST_F64A(nnc_uncertain_rational_relation_tightens_interval_store);
#endif
#endif
  }
  else if (sizeof(ANALYZER_FP_FORMAT) == 8) {
    DO_TEST_F64(polyhedral_rational_refinement_tightens_interval_store);
    DO_TEST_F64A(nnc_uncertain_rational_relation_tightens_interval_store);
  }
  else {
    DO_TEST_F64(polyhedral_rational_refinement_tightens_interval_store);
    DO_TEST_F64(nnc_uncertain_rational_relation_tightens_interval_store);
  }
#endif
  DO_TEST(finite_max_difference_preserves_negative_halfline);
  DO_TEST(finite_max_difference_preserves_positive_halfline);
  DO_TEST(finite_max_difference_preserves_strict_negative_halfline);
  DO_TEST(finite_max_reversed_filter_preserves_strict_positive_halfline);
  DO_TEST(finite_constant_difference_preserves_tautological_filter);
  DO_TEST(finite_max_difference_retains_a_rational_correlated_filter);
  DO_TEST(bounded_positive_coefficient_on_free_coordinate);
  DO_TEST(bounded_negative_coefficient_on_free_coordinate);
  DO_TEST(bounded_zero_lower_coefficient_on_free_coordinate);
  DO_TEST(bounded_interval_coefficients_on_one_sided_coordinates);
  DO_TEST(finite_coordinate_box_overflows_coefficient_residual);
  DO_TEST(finite_correlated_boxes_overflow_residual_accumulation);
END_MAIN
