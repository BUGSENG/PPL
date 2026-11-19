/* Test vector-backed linear-form storage with exact rational intervals.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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
#include "inactiveboundcodec.hh"
#include <array>
#include <limits>
#include <sstream>
#include <memory>
#include <algorithm>
#include <string>
#include <vector>
#if PPL_SUPPORTED_DOUBLE
#define ANALYZED_FP_FORMAT IEEE754_DOUBLE
#include "Concrete_Expression/C_Expr_defs.hh"
#undef ANALYZED_FP_FORMAT
#include <set>
#endif // PPL_SUPPORTED_DOUBLE

namespace {

/*!
  @verifies PPL-SPEC-000924
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000935
  @verifies PPL-SPEC-000937
  @verifies PPL-SPEC-000938
*/
using Form = Linear_Form<rt_r_oc>;

/*!
  @verifies PPL-SPEC-000921
  @verifies PPL-SPEC-000922
  @verifies PPL-SPEC-000923
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000926
  @verifies PPL-SPEC-000927
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000935
*/
rt_r_oc
interval(const char* lower, const char* upper) {
  rt_r_oc result{mpq_class(lower)};
  result.join_assign(mpq_class(upper));
  return result;
}

/*!
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000935
  @verifies PPL-SPEC-000937
*/
bool
has_endpoints(const rt_r_oc& value, const char* lower, const char* upper) {
  return value.OK() && !value.is_empty() && value.is_bounded() &&
         !value.lower_is_open() && !value.upper_is_open() &&
         value.lower() == mpq_class(lower) &&
         value.upper() == mpq_class(upper);
}

/*!
  @verifies PPL-SPEC-000922
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000926
  @verifies PPL-SPEC-000927
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000935
  @verifies PPL-SPEC-000937
  @verifies PPL-SPEC-000938
*/
Form
sized_zero(dimension_type dimension) {
  Linear_Expression zero;
  zero.set_space_dimension(dimension);
  return Form(zero);
}

/*! @verifies PPL-SPEC-000922
    @verifies PPL-SPEC-000926 */
bool
zero_storage_and_queries() {
  for (dimension_type dimension : {0U, 1U, 7U, 31U, 65U}) {
    const Form form = sized_zero(dimension);
    if (!form.OK() || form.space_dimension() != dimension ||
        !has_endpoints(form.inhomogeneous_term(), "0", "0")) {
      return false;
    }
    for (dimension_type i = 0; i != dimension + 4; ++i) {
      if (!has_endpoints(form.coefficient(Variable(i)), "0", "0")) {
        return false;
      }
    }
  }
  Form constant(interval("5", "7"));
  return constant.OK() && constant.space_dimension() == 0 &&
         has_endpoints(constant.inhomogeneous_term(), "5", "7") &&
         has_endpoints(constant.coefficient(Variable(127)), "0", "0");
}

/*! @verifies PPL-SPEC-000928
    @verifies PPL-SPEC-000929 */
bool
unequal_dimension_interval_arithmetic() {
  const Variable A(0), B(1), C(2), G(6);
  Form left(A);
  left *= interval("-2", "1");
  Form c(C);
  c *= interval("3", "4");
  left += c;
  left += interval("-1", "2");
  Form right(B);
  right *= interval("2", "3");
  Form g(G);
  g *= interval("-5", "-2");
  right += g;
  right += interval("4", "6");
  const Form left_saved(left), right_saved(right);
  const Form sum = left + right;
  const Form difference = left - right;
  const Form reverse = right - left;
  if (!sum.OK() || !difference.OK() || !reverse.OK() ||
      sum.space_dimension() != 7 || difference.space_dimension() != 7 ||
      reverse.space_dimension() != 7 ||
      !has_endpoints(sum.coefficient(A), "-2", "1") ||
      !has_endpoints(sum.coefficient(B), "2", "3") ||
      !has_endpoints(sum.coefficient(C), "3", "4") ||
      !has_endpoints(sum.coefficient(G), "-5", "-2") ||
      !has_endpoints(sum.inhomogeneous_term(), "3", "8") ||
      !has_endpoints(difference.coefficient(B), "-3", "-2") ||
      !has_endpoints(difference.coefficient(G), "2", "5") ||
      !has_endpoints(difference.inhomogeneous_term(), "-7", "-2") ||
      !has_endpoints(reverse.coefficient(A), "-1", "2") ||
      !has_endpoints(reverse.coefficient(C), "-4", "-3") ||
      !has_endpoints(reverse.inhomogeneous_term(), "2", "7")) {
    return false;
  }
  left += right;
  left -= right;
  // Intervals are independent: [a,b]-[a,b]=[a-b,b-a], not point zero.
  return left.OK() && left.space_dimension() == 7 && right == right_saved &&
         has_endpoints(left.coefficient(A), "-2", "1") &&
         has_endpoints(left.coefficient(B), "-1", "1") &&
         has_endpoints(left.coefficient(C), "3", "4") &&
         has_endpoints(left.coefficient(G), "-3", "3") &&
         has_endpoints(left.inhomogeneous_term(), "-3", "4") &&
         left_saved.space_dimension() == 3;
}

/*! @verifies PPL-SPEC-000930
    @verifies PPL-SPEC-000931 */
bool
reflected_subtraction_and_variable_growth() {
  const Variable A(0), B(1), D(3), G(6);
  Form source(A);
  source *= rt_r_oc(mpq_class(2));
  Form d(D);
  d *= rt_r_oc(mpq_class(-3));
  source += d;
  source += rt_r_oc(mpq_class(1));
  const Form scalar_difference = rt_r_oc(mpq_class(2)) - source;
  const Form variable_difference = B - source;
  const Form extended_difference = source - G;
  const Form extended_sum = G + source;
  return source.OK() && scalar_difference.OK() && variable_difference.OK() &&
         extended_difference.OK() && extended_sum.OK() &&
         scalar_difference.space_dimension() == 4 &&
         has_endpoints(scalar_difference.coefficient(A), "-2", "-2") &&
         has_endpoints(scalar_difference.coefficient(D), "3", "3") &&
         has_endpoints(scalar_difference.inhomogeneous_term(), "1", "1") &&
         has_endpoints(variable_difference.coefficient(A), "-2", "-2") &&
         has_endpoints(variable_difference.coefficient(B), "1", "1") &&
         has_endpoints(variable_difference.coefficient(D), "3", "3") &&
         has_endpoints(variable_difference.inhomogeneous_term(), "-1",
                       "-1") &&
         extended_difference.space_dimension() == 7 &&
         has_endpoints(extended_difference.coefficient(G), "-1", "-1") &&
         extended_sum.space_dimension() == 7 &&
         has_endpoints(extended_sum.coefficient(G), "1", "1") &&
         has_endpoints(extended_sum.coefficient(Variable(5)), "0", "0");
}

/*! @verifies PPL-SPEC-000932
    @verifies PPL-SPEC-000933 */
bool
signed_scaling_and_exact_division() {
  const Variable A(0), D(3);
  Form source(A);
  source *= interval("-4", "-2");
  Form d(D);
  d *= interval("3", "9");
  source += d;
  source += interval("2", "5");
  const Form saved(source);
  const rt_r_oc multiplier(mpq_class(-2));
  const Form product = multiplier * source;
  source /= multiplier;
  return source.OK() && product.OK() && saved.OK() &&
         source.space_dimension() == 4 && product.space_dimension() == 4 &&
         has_endpoints(product.coefficient(A), "4", "8") &&
         has_endpoints(product.coefficient(D), "-18", "-6") &&
         has_endpoints(product.inhomogeneous_term(), "-10", "-4") &&
         has_endpoints(source.coefficient(A), "1", "2") &&
         has_endpoints(source.coefficient(D), "-9/2", "-3/2") &&
         has_endpoints(source.inhomogeneous_term(), "-5/2", "-1") &&
         has_endpoints(saved.inhomogeneous_term(), "2", "5");
}

/*! @verifies PPL-SPEC-000925
    @verifies PPL-SPEC-000935 */
bool
independent_copy_assignment_and_swap() {
  const Variable A(0), Last(64);
  Form original(Last);
  original *= rt_r_oc(mpq_class(3));
  original += rt_r_oc(mpq_class(7));
  Form copied(original), assigned(A);
  assigned = original;
  const Form& self = assigned;
  assigned = self;
  copied += A;
  original += rt_r_oc(mpq_class(2));
  Form replacement(interval("-2", "4"));
  assigned.m_swap(replacement);
  return original.OK() && copied.OK() && assigned.OK() && replacement.OK() &&
         original.space_dimension() == 65 && copied.space_dimension() == 65 &&
         assigned.space_dimension() == 0 &&
         replacement.space_dimension() == 65 &&
         has_endpoints(original.inhomogeneous_term(), "9", "9") &&
         has_endpoints(copied.inhomogeneous_term(), "7", "7") &&
         has_endpoints(copied.coefficient(A), "1", "1") &&
         has_endpoints(original.coefficient(A), "0", "0") &&
         has_endpoints(assigned.inhomogeneous_term(), "-2", "4") &&
         has_endpoints(replacement.inhomogeneous_term(), "7", "7") &&
         has_endpoints(replacement.coefficient(Last), "3", "3");
}

/*! @verifies PPL-SPEC-000934
    @verifies PPL-SPEC-000939 */
bool
zero_tail_equality_and_memory_lower_bound() {
  const Variable A(0), Last(64);
  Form short_form(A);
  Form long_form(short_form);
  long_form += Last;
  long_form -= Last;
  if (!short_form.OK() || !long_form.OK() || short_form != long_form ||
      long_form != short_form || short_form.space_dimension() != 1 ||
      long_form.space_dimension() != 65) {
    return false;
  }
  long_form.negate();
  long_form.negate();
  return long_form == short_form &&
         long_form.external_memory_in_bytes() >= (65 + 1) * sizeof(rt_r_oc) &&
         long_form.total_memory_in_bytes() ==
           sizeof(Form) + long_form.external_memory_in_bytes();
}

/*! @verifies PPL-SPEC-000937 */
bool
linear_form_singleton_roundtrip() {
  for (dimension_type dimension : {0U, 1U, 7U, 65U}) {
    Linear_Expression expression(5);
    expression.set_space_dimension(dimension);
    for (dimension_type i = 0; i != dimension; ++i) {
      expression.set_coefficient(Variable(i), static_cast<int>(i % 3) - 1);
    }
    const Form original(expression);
    std::ostringstream dump;
    original.ascii_dump(dump);
    Form restored(Variable(127));
    std::istringstream input(dump.str());
    if (!restored.ascii_load(input) || !restored.OK() ||
        restored.space_dimension() != dimension ||
        !has_endpoints(restored.inhomogeneous_term(), "5", "5")) {
      return false;
    }
    for (dimension_type i = 0; i != dimension + 2; ++i) {
      const int expected = i < dimension ? static_cast<int>(i % 3) - 1 : 0;
      if (restored.coefficient(Variable(i)).lower() != expected ||
          restored.coefficient(Variable(i)).upper() != expected ||
          restored.coefficient(Variable(i)).is_empty()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000937 */
bool
linear_form_open_nonsingleton_roundtrip() {
  rt_r_oc constant, coefficient;
  std::istringstream constants("(1/2, 3/2]");
  std::istringstream coefficients("[-3/2, 7/4)");
  if (!(constants >> constant) || !(coefficients >> coefficient) ||
      !constant.lower_is_open() || constant.upper_is_open() ||
      coefficient.lower_is_open() || !coefficient.upper_is_open()) {
    return false;
  }
  Form source(constant);
  Form variable(Variable(0));
  variable *= coefficient;
  source += variable;
  std::ostringstream dump;
  source.ascii_dump(dump);
  Form restored;
  std::istringstream input(dump.str());
  if (!restored.ascii_load(input) || !restored.OK() ||
      restored.space_dimension() != 1) {
    return false;
  }
  const rt_r_oc& actual_constant = restored.inhomogeneous_term();
  const rt_r_oc& actual_coefficient = restored.coefficient(Variable(0));
  return actual_constant.lower() == mpq_class(1, 2) &&
         actual_constant.upper() == mpq_class(3, 2) &&
         actual_constant.lower_is_open() &&
         !actual_constant.upper_is_open() &&
         actual_coefficient.lower() == mpq_class(-3, 2) &&
         actual_coefficient.upper() == mpq_class(7, 4) &&
         !actual_coefficient.lower_is_open() &&
         actual_coefficient.upper_is_open();
}

/*! @verifies PPL-SPEC-000937 */
bool
linear_form_empty_and_unbounded_roundtrip() {
  for (unsigned index = 0; index != 4; ++index) {
    rt_r_oc value(mpq_class(5));
    if (index == 0) {
      value.assign(EMPTY);
    } else if (index == 1) {
      value.assign(UNIVERSE);
    } else if (index == 2) {
      value.lower_extend();
    } else {
      value.upper_extend();
    }
    const Form source(value);
    std::ostringstream dump;
    source.ascii_dump(dump);
    Form restored(Variable(63));
    std::istringstream input(dump.str());
    if (!restored.ascii_load(input) || !restored.OK() ||
        restored.space_dimension() != 0) {
      return false;
    }
    const rt_r_oc& result = restored.inhomogeneous_term();
    if (index == 0 && !result.is_empty()) {
      return false;
    }
    if (index == 1 && !result.is_universe()) {
      return false;
    }
    if (index == 2 &&
        (result.is_bounded() || !result.lower_is_boundary_infinity() ||
         result.upper_is_boundary_infinity() || result.upper() != 5)) {
      return false;
    }
    if (index == 3 &&
        (result.is_bounded() || result.lower_is_boundary_infinity() ||
         !result.upper_is_boundary_infinity() || result.lower() != 5)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000937 */
bool
linear_form_stream_extent_and_failed_input_reuse() {
  Form receiver(Variable(127));
  for (dimension_type dimension : {7U, 1U, 65U, 0U}) {
    Form source = sized_zero(dimension);
    std::ostringstream dump;
    source.ascii_dump(dump);
    std::istringstream input(dump.str() + "\nK");
    if (!receiver.ascii_load(input) || !receiver.OK() ||
        receiver.space_dimension() != dimension || receiver != source) {
      return false;
    }
    char suffix = 0;
    input >> suffix;
    if (suffix != 'K') {
      return false;
    }
    std::istringstream truncated("1\ninfo ");
    if (receiver.ascii_load(truncated)) {
      return false;
    }
    // No rollback guarantee is assumed: explicitly replace failed state.
    receiver = Form(rt_r_oc(mpq_class(-3)));
    std::istringstream retry(dump.str());
    if (!receiver.ascii_load(retry) || !receiver.OK() || receiver != source) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000937
*/
template <typename Interval_Type>
bool
linear_form_serialization_type_control() {
  using Type_Form = Linear_Form<Interval_Type>;
  using Boundary = typename Interval_Type::boundary_type;
  Interval_Type constant{Boundary(-2)};
  Type_Form source(Variable(2));
  source *= Interval_Type(Boundary(3));
  source += constant;
  std::ostringstream dump;
  source.ascii_dump(dump);
  Type_Form restored;
  std::istringstream input(dump.str());
  if (!restored.ascii_load(input) || !restored.OK() ||
      restored.space_dimension() != 3 || restored != source ||
      restored.inhomogeneous_term().lower() != Boundary(-2) ||
      restored.coefficient(Variable(2)).lower() != Boundary(3) ||
      restored.coefficient(Variable(1)).lower() != Boundary(0)) {
    return false;
  }
  // Start from an initialized finite interval so inactive special bounds
  // have defined representations for every native integer policy.
  Interval_Type unbounded{Boundary(0)};
  unbounded.assign(UNIVERSE);
  const Type_Form universe(unbounded);
  std::ostringstream universe_dump;
  universe.ascii_dump(universe_dump);
  std::istringstream universe_input(universe_dump.str());
  return restored.ascii_load(universe_input) && restored.OK() &&
         restored.space_dimension() == 0 &&
         restored.inhomogeneous_term().is_universe();
}

/*! @verifies PPL-SPEC-000937 */
bool
linear_form_serialization_coefficient_types() {
  bool ok = linear_form_serialization_type_control<Rational_Interval>() &&
            linear_form_serialization_type_control<
              Interval<mpz_class, Rational_Interval_Info>>() &&
            linear_form_serialization_type_control<
              Interval<int, Rational_Interval_Info>>();
#if PPL_SUPPORTED_FLOAT
  ok &= linear_form_serialization_type_control<fl_r_oc>();
#endif
#if PPL_SUPPORTED_DOUBLE
  ok &= linear_form_serialization_type_control<db_r_oc>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok &= linear_form_serialization_type_control<ld_r_oc>();
#endif
  return ok;
}

#if PPL_SUPPORTED_DOUBLE
/*!
  \brief Extended interval policy for affine-form serialization controls.
  @verifies PPL-SPEC-000937
*/
struct Extended_Serialized_Interval_Policy
  : Floating_Real_Open_Interval_Info_Policy {
  static constexpr bool may_contain_infinity = true;
};

/*!
  @verifies PPL-SPEC-000937
*/
using Extended_Serialized_Info =
  Interval_Info_Bitset<unsigned int, Extended_Serialized_Interval_Policy>;
/*!
  @verifies PPL-SPEC-000937
*/
using Extended_Serialized_Interval =
  Interval<double, Extended_Serialized_Info>;
#endif

/*! @verifies PPL-SPEC-000937 */
bool
linear_form_infinite_singleton_roundtrip() {
#if PPL_SUPPORTED_DOUBLE
  using Extended_Form = Linear_Form<Extended_Serialized_Interval>;
  for (double sign : {-1.0, 1.0}) {
    const double infinity = sign * std::numeric_limits<double>::infinity();
    const Extended_Form source{Extended_Serialized_Interval(infinity)};
    if (!source.OK() || !source.inhomogeneous_term().is_singleton()) {
      return false;
    }
    std::ostringstream dump;
    source.ascii_dump(dump);
    Extended_Form restored;
    std::istringstream input(dump.str());
    if (!restored.ascii_load(input) || !restored.OK() ||
        !restored.inhomogeneous_term().is_singleton() ||
        restored.inhomogeneous_term().lower() != infinity ||
        restored.inhomogeneous_term().upper() != infinity ||
        restored.inhomogeneous_term().lower_is_open() ||
        restored.inhomogeneous_term().upper_is_open()) {
      return false;
    }
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000937 */
bool
integer_linear_form_inactive_bound_serialization() {
  return PPL_Test_Inactive_Bound_Codec::integer_inactive_bound_codec_control<
           Rational_Interval_Info>(true) &&
         PPL_Test_Inactive_Bound_Codec::integer_inactive_bound_codec_control<
           PPL_Test_Inactive_Bound_Codec::
             No_Serialized_Cardinality_Cache_Info>(true);
}

/*!
  @verifies PPL-SPEC-000923
  @verifies PPL-SPEC-000926
  @verifies PPL-SPEC-000930
*/
template <typename Type>
bool
reject_out_of_range_linear_form_dimensions() {
  using Tested_Form = Linear_Form<Type>;
  const dimension_type limit = Tested_Form::max_space_dimension();
  const dimension_type maximum = std::numeric_limits<dimension_type>::max();
  if (limit >= maximum) {
    return false;
  }
  // The first two counts exceed vector::max_size(), so the old decoder
  // throws before allocating. The final count wraps dimension + 1 to zero.
  for (dimension_type dimension : {limit + 1, maximum - 1, maximum}) {
    Tested_Form receiver(Variable(2));
    receiver += Type(3);
    const Tested_Form saved(receiver);
    std::ostringstream dump;
    saved.ascii_dump(dump);
    std::ostringstream malformed;
    malformed << dimension << "\nuntouched_tail";
    std::istringstream input(malformed.str());
    if (receiver.ascii_load(input) || !receiver.OK() ||
        receiver.space_dimension() != saved.space_dimension() ||
        receiver != saved) {
      return false;
    }
    std::string tail;
    if (!(input >> tail) || tail != "untouched_tail") {
      return false;
    }
    std::istringstream retry(dump.str());
    if (!receiver.ascii_load(retry) || !receiver.OK() ||
        receiver.space_dimension() != saved.space_dimension() ||
        receiver != saved) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000923
    @verifies PPL-SPEC-000926
    @verifies PPL-SPEC-000930 */
bool
linear_form_out_of_range_dimension() {
  return reject_out_of_range_linear_form_dimensions<rt_r_oc>() &&
         reject_out_of_range_linear_form_dimensions<Rational_Interval>() &&
         reject_out_of_range_linear_form_dimensions<Integer_Interval>();
}

/*!
  @verifies PPL-SPEC-000924
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000938
*/
struct Literal_Form_Bounds {
  mpq_class lower, upper;

  /*!
    @verifies PPL-SPEC-000924
    @verifies PPL-SPEC-000925
    @verifies PPL-SPEC-000931
    @verifies PPL-SPEC-000932
    @verifies PPL-SPEC-000933
    @verifies PPL-SPEC-000938
  */
  Literal_Form_Bounds(const char* l = "0", const char* u = "0")
    : lower(l), upper(u) {
    lower.canonicalize();
    upper.canonicalize();
  }

  /*!
    @verifies PPL-SPEC-000931
  */
  Literal_Form_Bounds(const mpq_class& l, const mpq_class& u)
    : lower(l), upper(u) {
  }
};

/*!
  @verifies PPL-SPEC-000924
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000927
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000935
  @verifies PPL-SPEC-000940
*/
using Literal_Form_Row = std::array<Literal_Form_Bounds, 4>;

/*!
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000927
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000935
  @verifies PPL-SPEC-000938
*/
rt_r_oc
rational_form_interval(const Literal_Form_Bounds& b) {
  rt_r_oc result(b.lower);
  result.join_assign(b.upper);
  return result;
}

/*!
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000927
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000935
*/
Form
literal_rational_form(const Literal_Form_Row& row) {
  Form result = sized_zero(3);
  for (dimension_type i = 0; i != 3; ++i) {
    Form term{Variable(i)};
    term *= rational_form_interval(row.at(i));
    result += term;
  }
  result += rational_form_interval(row.at(3));
  return result;
}

/*!
  @verifies PPL-SPEC-000924
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000927
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000935
*/
bool
matches_literal_row(const Form& form, const Literal_Form_Row& row) {
  if (!form.OK() || form.space_dimension() != 3) {
    return false;
  }
  for (dimension_type i = 0; i != 4; ++i) {
    const rt_r_oc& actual =
      i == 3 ? form.inhomogeneous_term() : form.coefficient(Variable(i));
    const auto& expected = row.at(i);
    if (actual.is_empty() || !actual.is_bounded() || actual.lower_is_open() ||
        actual.upper_is_open() || actual.lower() != expected.lower ||
        actual.upper() != expected.upper) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
Literal_Form_Bounds
literal_endpoint_product(const Literal_Form_Bounds& a,
                         const Literal_Form_Bounds& b, bool divide = false) {
  std::array<mpq_class, 4> values;
  if (divide) {
    values = {{mpq_class(a.lower / b.lower), mpq_class(a.lower / b.upper),
               mpq_class(a.upper / b.lower), mpq_class(a.upper / b.upper)}};
  } else {
    values = {{mpq_class(a.lower * b.lower), mpq_class(a.lower * b.upper),
               mpq_class(a.upper * b.lower), mpq_class(a.upper * b.upper)}};
  }
  return Literal_Form_Bounds(*std::min_element(values.begin(), values.end()),
                             *std::max_element(values.begin(), values.end()));
}

/*!
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000927
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000935
  @verifies PPL-SPEC-000940
*/
Literal_Form_Row
literal_form_coefficients() {
  return {{Literal_Form_Bounds("-3/2", "1/2"),
           Literal_Form_Bounds("2", "7/2"), Literal_Form_Bounds("-2", "-1/4"),
           Literal_Form_Bounds("-1/2", "3/4")}};
}

/*! @verifies PPL-SPEC-000924 */
bool
rational_forms_from_expression_representations() {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression source(3 * A - 2 * B + 5 * C - 7, representation);
    const Linear_Expression snapshot(source);
    const Form form(source);
    const Literal_Form_Row expected = {
      {Literal_Form_Bounds("3", "3"), Literal_Form_Bounds("-2", "-2"),
       Literal_Form_Bounds("5", "5"), Literal_Form_Bounds("-7", "-7")}};
    if (!matches_literal_row(form, expected) ||
        !source.is_equal_to(snapshot)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000928
    @verifies PPL-SPEC-000929 */
bool
rational_form_add_subtract_endpoint_models() {
  const Literal_Form_Row left = literal_form_coefficients();
  const Literal_Form_Row right = {
    {Literal_Form_Bounds("1/4", "3/4"), Literal_Form_Bounds("-4", "-3"),
     Literal_Form_Bounds("0", "1/2"), Literal_Form_Bounds("2", "5/2")}};
  const Form a = literal_rational_form(left),
             b = literal_rational_form(right);
  Literal_Form_Row plus, minus;
  for (std::size_t i = 0; i != 4; ++i) {
    plus.at(i) =
      Literal_Form_Bounds(mpq_class(left.at(i).lower + right.at(i).lower),
                          mpq_class(left.at(i).upper + right.at(i).upper));
    minus.at(i) =
      Literal_Form_Bounds(mpq_class(left.at(i).lower - right.at(i).upper),
                          mpq_class(left.at(i).upper - right.at(i).lower));
  }
  return matches_literal_row(a + b, plus) &&
         matches_literal_row(a - b, minus) && matches_literal_row(a, left) &&
         matches_literal_row(b, right);
}

/*! @verifies PPL-SPEC-000932 */
bool
rational_form_scaling_cartesian_endpoint_models() {
  const Literal_Form_Row row = literal_form_coefficients();
  const Form source = literal_rational_form(row);
  for (const Literal_Form_Bounds& scalar :
       {Literal_Form_Bounds("2", "4"), Literal_Form_Bounds("-4", "-2"),
        Literal_Form_Bounds("-2", "3"), Literal_Form_Bounds("0", "0")}) {
    Literal_Form_Row expected;
    for (std::size_t i = 0; i != 4; ++i) {
      expected.at(i) = literal_endpoint_product(row.at(i), scalar);
    }
    Form result(source);
    result *= rational_form_interval(scalar);
    if (!matches_literal_row(result, expected) ||
        !matches_literal_row(source, row)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000933 */
bool
rational_form_division_nonzero_endpoint_models() {
  const Literal_Form_Row row = literal_form_coefficients();
  const Form source = literal_rational_form(row);
  for (const Literal_Form_Bounds& scalar :
       {Literal_Form_Bounds("2", "4"), Literal_Form_Bounds("-4", "-2")}) {
    Literal_Form_Row expected;
    for (std::size_t i = 0; i != 4; ++i) {
      expected.at(i) = literal_endpoint_product(row.at(i), scalar, true);
    }
    Form result(source);
    result /= rational_form_interval(scalar);
    if (!matches_literal_row(result, expected) ||
        !matches_literal_row(source, row)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000925 */
bool
rational_form_assignment_growth_retains_snapshots() {
  const Literal_Form_Row row = literal_form_coefficients();
  Form donor = literal_rational_form(row);
  Form snapshot(donor), assigned(Variable(0));
  assigned = donor;
  donor += Variable(6);
  donor += rational_form_interval(Literal_Form_Bounds("1", "2"));
  return donor.OK() && donor.space_dimension() == 7 &&
         matches_literal_row(snapshot, row) &&
         matches_literal_row(assigned, row) &&
         has_endpoints(donor.coefficient(Variable(6)), "1", "1") &&
         has_endpoints(donor.coefficient(Variable(5)), "0", "0") &&
         has_endpoints(donor.inhomogeneous_term(), "1/2", "11/4");
}

/*! @verifies PPL-SPEC-000927
    @verifies PPL-SPEC-000931 */
bool
rational_form_unary_reflection_endpoint_models() {
  const Literal_Form_Row row = literal_form_coefficients();
  const Form source = literal_rational_form(row);
  Literal_Form_Row reflected;
  for (std::size_t i = 0; i != 4; ++i) {
    reflected.at(i) = Literal_Form_Bounds(mpq_class(-row.at(i).upper),
                                          mpq_class(-row.at(i).lower));
  }
  return matches_literal_row(+source, row) &&
         matches_literal_row(-source, reflected) &&
         matches_literal_row(source, row);
}

/*!
  @verifies PPL-SPEC-000937
*/
template <typename Interval_Type>
bool
malformed_form_header_then_complete_recovery(const std::string& malformed) {
  using Tested_Form = Linear_Form<Interval_Type>;
  Tested_Form source(Variable(2));
  source += Interval_Type(7);
  std::ostringstream record;
  source.ascii_dump(record);
  Tested_Form receiver(Variable(0));
  std::istringstream bad(malformed);
  if (receiver.ascii_load(bad)) {
    return false;
  }
  // Failure has no general strong-state guarantee. Inspect only after a
  // complete, independently valid machine record has been loaded.
  std::istringstream valid(record.str());
  return receiver.ascii_load(valid) && receiver.OK() && receiver == source &&
         receiver.space_dimension() == source.space_dimension();
}

/*! @verifies PPL-SPEC-000937 */
bool
linear_form_empty_dimension_header_recovery() {
  for (const std::string& text : {std::string(), std::string(" \t\n")}) {
    if (!malformed_form_header_then_complete_recovery<rt_r_oc>(text) ||
        !malformed_form_header_then_complete_recovery<Rational_Interval>(
          text) ||
        !malformed_form_header_then_complete_recovery<Integer_Interval>(
          text)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000937 */
bool
linear_form_nonnumeric_dimension_header_recovery() {
  for (const std::string& text :
       {std::string("dimension"), std::string("? 3")}) {
    if (!malformed_form_header_then_complete_recovery<rt_r_oc>(text) ||
        !malformed_form_header_then_complete_recovery<Rational_Interval>(
          text) ||
        !malformed_form_header_then_complete_recovery<Integer_Interval>(
          text)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000938 */
bool
linear_form_zero_and_unit_human_composition() {
  using namespace IO_Operators;
  std::ostringstream expected_zero;
  expected_zero << rt_r_oc(mpq_class(0));
  for (dimension_type dimension : {0U, 1U, 7U}) {
    std::ostringstream actual;
    actual << sized_zero(dimension);
    if (actual.str() != expected_zero.str()) {
      return false;
    }
  }
  for (dimension_type id : {0U, 2U, 7U}) {
    const Variable variable(id);
    const Form form(variable);
    std::ostringstream expected, positive, negative;
    expected << variable;
    positive << form;
    negative << -form;
    if (positive.str() != expected.str() ||
        negative.str() != "-" + expected.str()) {
      return false;
    }
  }
  return true;
}

#if PPL_SUPPORTED_DOUBLE
/*!
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000940
*/
using Native_Form_Interval =
  Interval<double, Floating_Real_Open_Interval_Info>;
/*!
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000940
*/
using Native_Form = Linear_Form<Native_Form_Interval>;

/*!
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000940
*/
Native_Form_Interval
native_form_interval(const Literal_Form_Bounds& b) {
  Native_Form_Interval result(b.lower.get_d());
  result.join_assign(b.upper.get_d());
  return result;
}

/*!
  @verifies PPL-SPEC-000940
*/
class Native_Form_Oracle final
  : public FP_Oracle<C_Expr, Native_Form_Interval> {
public:
  std::array<Native_Form_Interval, 3> coordinates;
  std::array<bool, 3> available = {{true, true, true}};

  /*! \brief
    Convert three independently specified coordinate bands to native
    intervals.

    \param bounds
    Rational bounds for the three coordinates to store.

    @verifies PPL-SPEC-000940
  */
  explicit Native_Form_Oracle(
    const std::array<Literal_Form_Bounds, 3>& bounds) {
    for (std::size_t i = 0; i != 3; ++i) {
      coordinates.at(i) = native_form_interval(bounds.at(i));
    }
  }

  /*!
    \brief Supply controlled oracle values for affine-form enclosure checks.
    \param dim Ambient dimension of the independent geometric model.
    \param result Numerical result code produced by the selected operation.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-000940
  */
  bool
  get_interval(dimension_type dim,
               Native_Form_Interval& result) const override {
    if (dim >= coordinates.size() || !available.at(dim)) {
      return false;
    }
    result = coordinates.at(dim);
    return true;
  }

  /*!
    \brief Supply controlled oracle values for affine-form enclosure checks.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-000940
  */
  bool
  get_fp_constant_value(const Floating_Point_Constant<C_Expr>&,
                        Native_Form_Interval&) const override {
    return false;
  }

  /*!
    \brief Supply controlled oracle values for affine-form enclosure checks.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-000940
  */
  bool
  get_integer_expr_value(const Concrete_Expression<C_Expr>&,
                         Native_Form_Interval&) const override {
    return false;
  }

  /*!
    \brief Supply controlled oracle values for affine-form enclosure checks.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-000940
  */
  bool
  get_associated_dimensions(const Approximable_Reference<C_Expr>&,
                            std::set<dimension_type>&) const override {
    return false;
  }
};

/*!
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000940
*/
Native_Form
native_literal_form(const Literal_Form_Row& row, unsigned dimensions) {
  Linear_Expression zero;
  zero.set_space_dimension(dimensions);
  Native_Form result(zero);
  for (unsigned i = 0; i != dimensions; ++i) {
    Native_Form term{Variable(i)};
    term *= native_form_interval(row.at(i));
    result += term;
  }
  result += native_form_interval(row.at(3));
  return result;
}

// Coefficients, coordinates and the constant vary independently. Enumerate
// their endpoint corners (at most128) with exact rationals.
/*!
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000940
*/
Literal_Form_Bounds
native_form_corner_range(
  const Literal_Form_Row& row,
  const std::array<Literal_Form_Bounds, 3>& coordinates,
  unsigned dimensions) {
  mpq_class lower, upper;
  for (unsigned mask = 0; mask != (1U << (2 * dimensions + 1)); ++mask) {
    mpq_class value = (mask & 1U) ? row.at(3).upper : row.at(3).lower;
    for (unsigned i = 0; i != dimensions; ++i) {
      const auto& c = row.at(i);
      const auto& x = coordinates.at(i);
      const mpq_class& coefficient =
        mask & (1U << (2 * i + 1)) ? c.upper : c.lower;
      const mpq_class& coordinate =
        mask & (1U << (2 * i + 2)) ? x.upper : x.lower;
      value += coefficient * coordinate;
    }
    if (mask == 0 || value < lower) {
      lower = value;
    }
    if (mask == 0 || value > upper) {
      upper = value;
    }
  }
  return Literal_Form_Bounds(lower, upper);
}

/*!
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000940
*/
bool
native_form_matches_range(const Native_Form_Interval& value,
                          const Literal_Form_Bounds& expected) {
  return value.OK() && !value.is_empty() && value.is_bounded() &&
         !value.lower_is_open() && !value.upper_is_open() &&
         mpq_class(value.lower()) == expected.lower &&
         mpq_class(value.upper()) == expected.upper;
}

/*!
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000940
*/
bool
native_form_model(unsigned mode) {
  Literal_Form_Row row = literal_form_coefficients();
  std::array<Literal_Form_Bounds, 3> coordinates = {
    {Literal_Form_Bounds("-2", "3/2"), Literal_Form_Bounds("1/2", "2"),
     Literal_Form_Bounds("-3/4", "1/4")}};
  const unsigned dimensions = mode == 0 ? 1 : 3;
  Native_Form form = native_literal_form(row, dimensions);
  const Native_Form saved(form);
  Native_Form_Oracle oracle(coordinates);
  Native_Form_Interval result(17);
  if (mode == 3) {
    oracle.available.at(1) = false;
    if (form.intervalize(oracle, result) || form != saved) {
      return false;
    }
    // No result payload is promised on refusal.
    oracle.available.at(1) = true;
  }
  if (!form.intervalize(oracle, result) ||
      !native_form_matches_range(
        result, native_form_corner_range(row, coordinates, dimensions)) ||
      form != saved) {
    return false;
  }
  if (mode == 2) {
    const Native_Form_Interval snapshot(result);
    const auto previous =
      native_form_corner_range(row, coordinates, dimensions);
    form += Variable(2);
    coordinates.at(0) = Literal_Form_Bounds("-1/2", "1/2");
    oracle.coordinates.at(0) = native_form_interval(coordinates.at(0));
    Native_Form_Interval refreshed;
    if (!saved.intervalize(oracle, refreshed) ||
        !native_form_matches_range(
          refreshed,
          native_form_corner_range(row, coordinates, dimensions)) ||
        !native_form_matches_range(snapshot, previous) || form == saved) {
      return false;
    }
  }
  return true;
}
#endif // PPL_SUPPORTED_DOUBLE

/*! @verifies PPL-SPEC-000940 */
bool
native_form_single_variable_corner_model() {
#if PPL_SUPPORTED_DOUBLE
  return native_form_model(0);
#else  // !PPL_SUPPORTED_DOUBLE
  return true;
#endif // PPL_SUPPORTED_DOUBLE
}

/*! @verifies PPL-SPEC-000940 */
bool
native_form_three_variable_corner_model() {
#if PPL_SUPPORTED_DOUBLE
  return native_form_model(1);
#else  // !PPL_SUPPORTED_DOUBLE
  return true;
#endif // PPL_SUPPORTED_DOUBLE
}

/*! @verifies PPL-SPEC-000925
    @verifies PPL-SPEC-000940 */
bool
native_form_donor_copy_histories() {
#if PPL_SUPPORTED_DOUBLE
  return native_form_model(2);
#else  // !PPL_SUPPORTED_DOUBLE
  return true;
#endif // PPL_SUPPORTED_DOUBLE
}

/*! @verifies PPL-SPEC-000940 */
bool
native_form_missing_coordinate_recovery() {
#if PPL_SUPPORTED_DOUBLE
  return native_form_model(3);
#else  // !PPL_SUPPORTED_DOUBLE
  return true;
#endif // PPL_SUPPORTED_DOUBLE
}

/*! @verifies PPL-SPEC-000938 */
bool
linear_form_affine_human_composition() {
  using namespace IO_Operators;
  const Variable variable(2);
  for (const Literal_Form_Bounds& bound :
       {Literal_Form_Bounds("3", "3"), Literal_Form_Bounds("1/2", "3/4")}) {
    const rt_r_oc constant = rational_form_interval(bound);
    for (int sign : {-1, 1}) {
      Form form(variable);
      if (sign < 0) {
        form = -form;
      }
      form += constant;
      std::ostringstream expected, actual;
      if (sign < 0) {
        expected << "-";
      }
      expected << variable << " + " << constant;
      actual << form;
      if (!form.OK() || actual.str() != expected.str()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000925
  @verifies PPL-SPEC-000931
*/
Literal_Form_Row
operator_scalar_expected(const Literal_Form_Row& source,
                         const Literal_Form_Bounds& scalar) {
  Literal_Form_Row expected = source;
  expected.at(3) =
    Literal_Form_Bounds(mpq_class(source.at(3).lower - scalar.upper),
                        mpq_class(source.at(3).upper - scalar.lower));
  return expected;
}

/*!
  @verifies PPL-SPEC-000931
*/
std::array<Literal_Form_Bounds, 7>
operator_scalar_cells() {
  return {{Literal_Form_Bounds("0", "0"), Literal_Form_Bounds("2", "2"),
           Literal_Form_Bounds("-3", "-3"), Literal_Form_Bounds("-2", "4"),
           Literal_Form_Bounds("1/3", "2/3"),
           Literal_Form_Bounds("-7/2", "-1/2"),
           Literal_Form_Bounds("1267650600228229401496703205376/3",
                               "1267650600228229401496703205380/3")}};
}

/*! @verifies PPL-SPEC-000931 */
bool
rational_form_scalar_subtract_update_model() {
  const Literal_Form_Row row = literal_form_coefficients();
  for (const Literal_Form_Bounds& cell : operator_scalar_cells()) {
    Form result = literal_rational_form(row);
    const rt_r_oc scalar = rational_form_interval(cell);
    result -= scalar;
    if (!matches_literal_row(result, operator_scalar_expected(row, cell)) ||
        scalar.lower() != cell.lower || scalar.upper() != cell.upper) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000931 */
bool
rational_form_scalar_update_returns_original_object() {
  for (dimension_type dimension : {0U, 1U, 3U, 7U, 65U}) {
    Form result = sized_zero(dimension);
    result += interval("-2", "5");
    const rt_r_oc scalar = interval("1", "3");
    Form& returned = (result -= scalar);
    if (&returned != &result || !result.OK() ||
        result.space_dimension() != dimension ||
        !has_endpoints(result.inhomogeneous_term(), "-5", "4")) {
      return false;
    }
    for (dimension_type i = 0; i != dimension + 2; ++i) {
      if (!has_endpoints(result.coefficient(Variable(i)), "0", "0")) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000931
*/
rt_r_oc
operator_open_interval(bool lower_open, bool upper_open, const char* lower,
                       const char* upper) {
  rt_r_oc result = interval(lower, upper);
  if (lower_open) {
    result.refine_existential(GREATER_THAN, rt_r_oc(mpq_class(lower)));
  }
  if (upper_open) {
    result.refine_existential(LESS_THAN, rt_r_oc(mpq_class(upper)));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000931
*/
bool
operator_open_scalar_update() {
  for (unsigned flags = 0; flags != 16; ++flags) {
    const bool flo = (flags & 1) != 0, fhi = (flags & 2) != 0;
    const bool slo = (flags & 4) != 0, shi = (flags & 8) != 0;
    Form original(operator_open_interval(flo, fhi, "-2", "5"));
    original += Variable(2);
    const rt_r_oc scalar = operator_open_interval(slo, shi, "1", "3");
    Form actual(original);
    actual -= scalar;
    const rt_r_oc& constant = actual.inhomogeneous_term();
    if (!actual.OK() || actual.space_dimension() != 3 ||
        constant.is_empty() || !constant.is_bounded() ||
        constant.lower() != mpq_class(-5) ||
        constant.upper() != mpq_class(4) ||
        constant.lower_is_open() != (flo || shi) ||
        constant.upper_is_open() != (fhi || slo) ||
        !has_endpoints(actual.coefficient(Variable(2)), "1", "1") ||
        original.inhomogeneous_term().lower() != mpq_class(-2) ||
        original.inhomogeneous_term().upper() != mpq_class(5) ||
        original.inhomogeneous_term().lower_is_open() != flo ||
        original.inhomogeneous_term().upper_is_open() != fhi) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000931 */
bool
rational_form_scalar_update_open_endpoint_model() {
  return operator_open_scalar_update();
}

/*! @verifies PPL-SPEC-000931 */
bool
rational_form_repeated_scalar_subtractions_keep_independent_widths() {
  const Literal_Form_Row row = literal_form_coefficients();
  Form actual = literal_rational_form(row);
  mpq_class lower = row.at(3).lower, upper = row.at(3).upper;
  for (const Literal_Form_Bounds& cell : operator_scalar_cells()) {
    actual -= rational_form_interval(cell);
    lower -= cell.upper;
    upper -= cell.lower;
    Literal_Form_Row expected = row;
    expected.at(3) = Literal_Form_Bounds(lower, upper);
    if (!matches_literal_row(actual, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000931 */
bool
rational_form_scalar_translation_preserves_ambient_dimension() {
  for (dimension_type dimension : {0U, 1U, 2U, 7U, 65U}) {
    Linear_Expression expression(-3);
    expression.set_space_dimension(dimension);
    if (dimension != 0) {
      expression += 2 * Variable(dimension - 1);
    }
    const Form source(expression);
    Form actual(source);
    actual -= interval("-2", "4");
    if (!actual.OK() || actual.space_dimension() != dimension ||
        !has_endpoints(actual.inhomogeneous_term(), "-7", "-1") ||
        !has_endpoints(source.inhomogeneous_term(), "-3", "-3")) {
      return false;
    }
    for (dimension_type i = 0; i != dimension + 2; ++i) {
      const char* expected = dimension != 0 && i == dimension - 1 ? "2" : "0";
      if (!has_endpoints(actual.coefficient(Variable(i)), expected,
                         expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000931 */
bool
rational_form_scalar_update_preserves_signed_coefficient_cells() {
  const Literal_Form_Row row = {
    {Literal_Form_Bounds("-9", "-2"), Literal_Form_Bounds("-1", "5"),
     Literal_Form_Bounds("3", "7"), Literal_Form_Bounds("-11/3", "-7/3")}};
  const Form source = literal_rational_form(row);
  for (const Literal_Form_Bounds& scalar : operator_scalar_cells()) {
    Form actual(source);
    actual -= rational_form_interval(scalar);
    if (!matches_literal_row(actual, operator_scalar_expected(row, scalar))) {
      return false;
    }
  }
  return matches_literal_row(source, row);
}

/*!
  @verifies PPL-SPEC-000935
*/
Form
operator_dimensional_source(dimension_type dimension, int constant) {
  Linear_Expression expression(constant);
  expression.set_space_dimension(dimension);
  if (dimension != 0) {
    expression += 2 * Variable(dimension - 1);
  }
  return Form(expression);
}

/*!
  @verifies PPL-SPEC-000935
*/
bool
operator_dimensional_matches(const Form& actual, dimension_type dimension,
                             int constant) {
  if (!actual.OK() || actual.space_dimension() != dimension ||
      actual.inhomogeneous_term().lower() != mpq_class(constant) ||
      actual.inhomogeneous_term().upper() != mpq_class(constant)) {
    return false;
  }
  for (dimension_type i = 0; i != dimension + 2; ++i) {
    const mpq_class expected(dimension != 0 && i == dimension - 1 ? 2 : 0);
    const rt_r_oc& coefficient = actual.coefficient(Variable(i));
    if (coefficient.is_empty() || !coefficient.is_bounded() ||
        coefficient.lower_is_open() || coefficient.upper_is_open() ||
        coefficient.lower() != expected || coefficient.upper() != expected) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000935 */
bool
qualified_form_swap_transfers_distinct_dimensions() {
  for (dimension_type left : {0U, 1U, 7U, 65U}) {
    for (dimension_type right : {0U, 2U, 8U, 66U}) {
      Form a = operator_dimensional_source(left, -3);
      Form b = operator_dimensional_source(right, 5);
      Parma_Polyhedra_Library::swap(a, b);
      if (!operator_dimensional_matches(a, right, 5) ||
          !operator_dimensional_matches(b, left, -3)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000935 */
bool
qualified_form_swap_transfers_interval_constants() {
  Form a(interval("-2", "5")), b(interval("1/3", "7/3"));
  Parma_Polyhedra_Library::swap(a, b);
  return a.OK() && b.OK() && a.space_dimension() == 0 &&
         b.space_dimension() == 0 &&
         has_endpoints(a.inhomogeneous_term(), "1/3", "7/3") &&
         has_endpoints(b.inhomogeneous_term(), "-2", "5");
}

/*! @verifies PPL-SPEC-000935 */
bool
qualified_form_self_swap_preserves_literal_coefficients() {
  const Literal_Form_Row row = literal_form_coefficients();
  Form actual = literal_rational_form(row);
  Parma_Polyhedra_Library::swap(actual, actual);
  return matches_literal_row(actual, row);
}

/*! @verifies PPL-SPEC-000935 */
bool
qualified_form_swap_cycles_keep_all_owned_values() {
  Form a = operator_dimensional_source(1, -3);
  Form b = operator_dimensional_source(7, 5);
  Form c = operator_dimensional_source(0, 11);
  Parma_Polyhedra_Library::swap(a, b);
  Parma_Polyhedra_Library::swap(b, c);
  if (!operator_dimensional_matches(a, 7, 5) ||
      !operator_dimensional_matches(b, 0, 11) ||
      !operator_dimensional_matches(c, 1, -3)) {
    return false;
  }
  Parma_Polyhedra_Library::swap(b, c);
  Parma_Polyhedra_Library::swap(a, b);
  return operator_dimensional_matches(a, 1, -3) &&
         operator_dimensional_matches(b, 7, 5) &&
         operator_dimensional_matches(c, 0, 11);
}

/*! @verifies PPL-SPEC-000925
    @verifies PPL-SPEC-000931 */
bool
rational_form_scalar_and_source_donors_remain_independent() {
  const Literal_Form_Row row = literal_form_coefficients();
  const Literal_Form_Bounds cell("-2", "4");
  Form source = literal_rational_form(row);
  rt_r_oc scalar = rational_form_interval(cell);
  Form result(source);
  result -= scalar;
  Form updated(source), snapshot(result);
  updated -= scalar;
  scalar -= rt_r_oc(mpq_class(3));
  source -= rt_r_oc(mpq_class(2));
  return matches_literal_row(result, operator_scalar_expected(row, cell)) &&
         matches_literal_row(snapshot, operator_scalar_expected(row, cell)) &&
         matches_literal_row(updated, operator_scalar_expected(row, cell)) &&
         has_endpoints(scalar, "-5", "1") &&
         matches_literal_row(source, operator_scalar_expected(
                                       row, Literal_Form_Bounds("2", "2")));
}

/*!
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000935
*/
Integer_Interval
operator_integer_cell(int lower, int upper) {
  Integer_Interval result(lower);
  result.join_assign(upper);
  return result;
}

/*!
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000935
*/
bool
operator_integer_matches(const Linear_Form<Integer_Interval>& actual,
                         int lower, int upper) {
  return actual.OK() && actual.space_dimension() == 3 &&
         actual.inhomogeneous_term().is_bounded() &&
         !actual.inhomogeneous_term().is_empty() &&
         actual.inhomogeneous_term().lower() == lower &&
         actual.inhomogeneous_term().upper() == upper &&
         actual.coefficient(Variable(0)).lower() == -3 &&
         actual.coefficient(Variable(0)).upper() == -3 &&
         actual.coefficient(Variable(1)).lower() == 0 &&
         actual.coefficient(Variable(1)).upper() == 0 &&
         actual.coefficient(Variable(2)).lower() == 2 &&
         actual.coefficient(Variable(2)).upper() == 2;
}

/*!
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000935
*/
Linear_Form<Integer_Interval>
operator_integer_source() {
  Linear_Form<Integer_Interval> source(Variable(0));
  source *= Integer_Interval(-3);
  Linear_Form<Integer_Interval> last(Variable(2));
  last *= Integer_Interval(2);
  source += last;
  source += operator_integer_cell(-2, 5);
  return source;
}

/*! @verifies PPL-SPEC-000931 */
bool
integer_interval_form_scalar_update_model() {
  for (int lower : {-3, -1, 0, 2}) {
    for (int width : {0, 2}) {
      Linear_Form<Integer_Interval> actual = operator_integer_source();
      const Integer_Interval scalar =
        operator_integer_cell(lower, lower + width);
      Linear_Form<Integer_Interval>& result = (actual -= scalar);
      if (&result != &actual ||
          !operator_integer_matches(actual, -2 - lower - width, 5 - lower) ||
          scalar.lower() != lower || scalar.upper() != lower + width) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000935 */
bool
integer_interval_qualified_swap_retains_dimensions_and_snapshots() {
  Linear_Form<Integer_Interval> a = operator_integer_source();
  Linear_Form<Integer_Interval> b(operator_integer_cell(7, 9));
  const Linear_Form<Integer_Interval> snapshot(a);
  Parma_Polyhedra_Library::swap(a, b);
  return a.OK() && a.space_dimension() == 0 &&
         a.inhomogeneous_term().lower() == 7 &&
         a.inhomogeneous_term().upper() == 9 &&
         operator_integer_matches(b, -2, 5) &&
         operator_integer_matches(snapshot, -2, 5);
}

/*! @verifies PPL-SPEC-000921
    @verifies PPL-SPEC-000923
    @verifies PPL-SPEC-000927
    @verifies PPL-SPEC-000928
    @verifies PPL-SPEC-000931
    @verifies PPL-SPEC-000932 */
bool
linear_form_documented_interval_composition() {
  const Variable x2(2), x5(5);
  const rt_r_oc x5_coefficient = interval("2", "3");
  const rt_r_oc inhomogeneous = interval("4", "8");
  Form form(x2);
  if (form.space_dimension() != 3) {
    return false;
  }
  form = -form;
  form += inhomogeneous;
  Form last(x5);
  last *= x5_coefficient;
  form += last;
  if (!form.OK() || form.space_dimension() != 6 ||
      !has_endpoints(form.coefficient(x2), "-1", "-1") ||
      !has_endpoints(form.coefficient(x5), "2", "3") ||
      !has_endpoints(form.inhomogeneous_term(), "4", "8")) {
    return false;
  }
  for (dimension_type i : {0U, 1U, 3U, 4U, 6U, 7U}) {
    if (!has_endpoints(form.coefficient(Variable(i)), "0", "0")) {
      return false;
    }
  }
  return true;
}

} // namespace

namespace {

/*!
  @verifies PPL-SPEC-000924
  @verifies PPL-SPEC-000926
*/
template <typename Interval_Type>
bool
reject_sparse_expression_above_form_dimension_limit() {
  using Tested_Form = Linear_Form<Interval_Type>;
  const dimension_type form_limit = Tested_Form::max_space_dimension();
  const dimension_type expression_limit =
    Linear_Expression::max_space_dimension();
  if (form_limit >= expression_limit) {
    nout
      << "The expression limit leaves no dimension above this form limit.\n";
    return true;
  }
  for (dimension_type dimension : {form_limit + 1, expression_limit}) {
    // A sparse expression records its ambient dimension without allocating
    // a dense coefficient vector. Both counts are valid expression sizes.
    Linear_Expression expression(SPARSE);
    expression.set_inhomogeneous_term(3);
    expression.set_space_dimension(dimension);
    bool rejected = false;
    try {
      const Tested_Form too_large(expression);
      (void)too_large;
    } catch (const std::length_error&) {
      rejected = true;
    }
    if (!rejected || !expression.OK() ||
        expression.space_dimension() != dimension ||
        expression.inhomogeneous_term() != 3) {
      return false;
    }
    // The rejected source remains usable. A small dimension must convert
    // to the literal coefficient vector [3,2,0,0] immediately afterward.
    expression.set_space_dimension(3);
    expression.set_coefficient(Variable(0), 2);
    const Tested_Form small(expression);
    if (!small.OK() || small.space_dimension() != 3 ||
        small.inhomogeneous_term() != Interval_Type(3) ||
        small.coefficient(Variable(0)) != Interval_Type(2) ||
        small.coefficient(Variable(1)) != Interval_Type(0) ||
        small.coefficient(Variable(2)) != Interval_Type(0)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000924
    @verifies PPL-SPEC-000926 */
bool
linear_form_rejects_valid_sparse_expressions_above_its_vector_limit() {
  return reject_sparse_expression_above_form_dimension_limit<rt_r_oc>() &&
         reject_sparse_expression_above_form_dimension_limit<
           Rational_Interval>() &&
         reject_sparse_expression_above_form_dimension_limit<
           Integer_Interval>();
}

} // namespace

BEGIN_MAIN
DO_TEST(zero_storage_and_queries);
DO_TEST(unequal_dimension_interval_arithmetic);
DO_TEST(reflected_subtraction_and_variable_growth);
DO_TEST(signed_scaling_and_exact_division);
DO_TEST(independent_copy_assignment_and_swap);
DO_TEST(zero_tail_equality_and_memory_lower_bound);
DO_TEST(linear_form_out_of_range_dimension);
DO_TEST(linear_form_singleton_roundtrip);
DO_TEST(linear_form_open_nonsingleton_roundtrip);
DO_TEST(linear_form_empty_and_unbounded_roundtrip);
DO_TEST(linear_form_stream_extent_and_failed_input_reuse);
DO_TEST(linear_form_serialization_coefficient_types);
DO_TEST(linear_form_infinite_singleton_roundtrip);
DO_TEST(integer_linear_form_inactive_bound_serialization);
DO_TEST(rational_forms_from_expression_representations);
DO_TEST(rational_form_add_subtract_endpoint_models);
DO_TEST(rational_form_scaling_cartesian_endpoint_models);
DO_TEST(rational_form_division_nonzero_endpoint_models);
DO_TEST(rational_form_assignment_growth_retains_snapshots);
DO_TEST(rational_form_unary_reflection_endpoint_models);
DO_TEST(linear_form_empty_dimension_header_recovery);
DO_TEST(linear_form_nonnumeric_dimension_header_recovery);
DO_TEST(linear_form_zero_and_unit_human_composition);
DO_TEST(native_form_single_variable_corner_model);
DO_TEST(native_form_three_variable_corner_model);
DO_TEST(native_form_donor_copy_histories);
DO_TEST(native_form_missing_coordinate_recovery);
DO_TEST(linear_form_affine_human_composition);
DO_TEST(rational_form_scalar_subtract_update_model);
DO_TEST(rational_form_scalar_update_returns_original_object);
DO_TEST(rational_form_scalar_update_open_endpoint_model);
DO_TEST(rational_form_repeated_scalar_subtractions_keep_independent_widths);
DO_TEST(rational_form_scalar_translation_preserves_ambient_dimension);
DO_TEST(rational_form_scalar_update_preserves_signed_coefficient_cells);
DO_TEST(qualified_form_swap_transfers_distinct_dimensions);
DO_TEST(qualified_form_swap_transfers_interval_constants);
DO_TEST(qualified_form_self_swap_preserves_literal_coefficients);
DO_TEST(qualified_form_swap_cycles_keep_all_owned_values);
DO_TEST(rational_form_scalar_and_source_donors_remain_independent);
DO_TEST(integer_interval_form_scalar_update_model);
DO_TEST(integer_interval_qualified_swap_retains_dimensions_and_snapshots);
DO_TEST(linear_form_documented_interval_composition);
DO_TEST(linear_form_rejects_valid_sparse_expressions_above_its_vector_limit);
END_MAIN
