/* Test human-readable linear forms against literal output strings.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <locale>
#include <sstream>
#include <string>

namespace {

using namespace Parma_Polyhedra_Library::IO_Operators;

/*!
  @verifies PPL-SPEC-000938
*/
template <typename C>
C
closed_interval(int lower, int upper) {
  C result{typename C::boundary_type(lower)};
  result.join_assign(typename C::boundary_type(upper));
  return result;
}

/*!
  @verifies PPL-SPEC-000938
*/
template <typename C>
bool
has_text(const Linear_Form<C>& form, const char* literal) {
  const Linear_Form<C> saved(form);
  const dimension_type dimension = form.space_dimension();
  std::ostringstream text;
  text.imbue(std::locale::classic());
  std::ostream& result = text << form;
  const bool ok = &result == &text && text.good() && text.str() == literal &&
                  form.OK() && form == saved &&
                  form.space_dimension() == dimension;
  if (!ok) {
    nout << "Expected: " << literal << "\nObtained: " << text.str() << '\n';
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-000938
*/
template <typename C>
bool
output_case(unsigned int which) {
  using Form = Linear_Form<C>;
  const Variable A(0), B(1), C_var(2), H(7);
  if (which == 0) {
    Form positive(A);
    positive += closed_interval<C>(1, 1);
    Form negative = -Form(C_var);
    negative += closed_interval<C>(2, 2);
    Form negative_constant(A);
    negative_constant += closed_interval<C>(-2, -2);
    return has_text(positive, "A + 1") && has_text(negative, "-C + 2") &&
           has_text(negative_constant, "A + -2");
  }
  if (which == 1) {
    Form point(A);
    point *= closed_interval<C>(2, 2);
    point += closed_interval<C>(-3, -3);
    Form negative(A);
    negative *= closed_interval<C>(-2, -2);
    negative += closed_interval<C>(3, 3);
    Form uncertain(A);
    uncertain *= closed_interval<C>(2, 3);
    uncertain += closed_interval<C>(-4, -2);
    return has_text(point, "2*A + -3") && has_text(negative, "-2*A + 3") &&
           has_text(uncertain, "[2, 3]*A + [-4, -2]");
  }
  if (which == 2) {
    Form units = -Form(A);
    units += B;
    units -= C_var;
    units += closed_interval<C>(3, 3);
    Form mixed(A);
    mixed *= closed_interval<C>(2, 2);
    mixed -= B;
    Form last(C_var);
    last *= closed_interval<C>(3, 3);
    mixed += last;
    mixed += closed_interval<C>(4, 4);
    Form negative_later(A);
    Form second(B);
    second *= closed_interval<C>(-2, -2);
    negative_later += second;
    negative_later += closed_interval<C>(1, 1);
    return has_text(units, "-A + B - C + 3") &&
           has_text(mixed, "2*A - B + 3*C + 4") &&
           has_text(negative_later, "A + -2*B + 1");
  }
  if (which == 3) {
    const Form point(closed_interval<C>(-3, -3));
    const Form uncertain(closed_interval<C>(-2, 4));
    const Form empty_dimension;
    Linear_Expression zeros;
    zeros.set_space_dimension(8);
    const Form reserved_dimension(zeros);
    Form cancelled(A);
    cancelled += H;
    cancelled -= A;
    cancelled -= H;
    cancelled += closed_interval<C>(5, 5);
    cancelled -= closed_interval<C>(5, 5);
    return has_text(point, "-3") && has_text(uncertain, "[-2, 4]") &&
           has_text(empty_dimension, "0") &&
           reserved_dimension.space_dimension() == 8 &&
           has_text(reserved_dimension, "0") &&
           cancelled.space_dimension() == 8 && has_text(cancelled, "0");
  }
  if (which == 4) {
    Form sparse(A);
    sparse += H;
    sparse += closed_interval<C>(1, 1);
    Form leading_gap(H);
    leading_gap *= closed_interval<C>(-1, -1);
    leading_gap += closed_interval<C>(2, 2);
    Form erased(sparse);
    erased -= A;
    erased -= H;
    return sparse.space_dimension() == 8 && has_text(sparse, "A + H + 1") &&
           has_text(leading_gap, "-H + 2") && erased.space_dimension() == 8 &&
           has_text(erased, "1");
  }
  Form source(A);
  source *= closed_interval<C>(2, 2);
  source += C_var;
  source += closed_interval<C>(3, 3);
  Form copied(source);
  copied += B;
  Form other(closed_interval<C>(-4, -4));
  if (!has_text(source, "2*A + C + 3") ||
      !has_text(copied, "2*A + B + C + 3") || !has_text(other, "-4")) {
    return false;
  }
  copied.m_swap(other);
  return has_text(source, "2*A + C + 3") && has_text(copied, "-4") &&
         copied.space_dimension() == 0 &&
         has_text(other, "2*A + B + C + 3") && other.space_dimension() == 3;
}

/*!
  @verifies PPL-SPEC-000938
*/
bool
all_supported_coefficients(unsigned int which) {
  bool ok = output_case<rt_r_oc>(which);
#if PPL_SUPPORTED_FLOAT
  ok = output_case<fl_r_oc>(which) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = output_case<db_r_oc>(which) && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

/*! @verifies PPL-SPEC-000938 */
bool
affine_constants_have_literal_separators() {
  return all_supported_coefficients(0);
}

/*! @verifies PPL-SPEC-000938 */
bool
nonunit_and_interval_coefficients_have_literal_products() {
  return all_supported_coefficients(1);
}

/*! @verifies PPL-SPEC-000938 */
bool
first_and_later_coefficient_signs_have_literal_text() {
  return all_supported_coefficients(2);
}

/*! @verifies PPL-SPEC-000938 */
bool
constant_and_cancelled_forms_have_literal_zero_text() {
  return all_supported_coefficients(3);
}

/*! @verifies PPL-SPEC-000938 */
bool
sparse_dimension_histories_skip_only_zero_coefficients() {
  return all_supported_coefficients(4);
}

/*! @verifies PPL-SPEC-000938 */
bool
copies_and_swaps_preserve_independent_output_values() {
  return all_supported_coefficients(5);
}

} // namespace

BEGIN_MAIN
DO_TEST(affine_constants_have_literal_separators);
DO_TEST(nonunit_and_interval_coefficients_have_literal_products);
DO_TEST(first_and_later_coefficient_signs_have_literal_text);
DO_TEST(constant_and_cancelled_forms_have_literal_zero_text);
DO_TEST(sparse_dimension_histories_skip_only_zero_coefficients);
DO_TEST(copies_and_swaps_preserve_independent_output_values);
END_MAIN
