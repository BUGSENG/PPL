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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <array>
#include <limits>
#include <sstream>
#include <memory>

namespace {
using Form = Linear_Form<rt_r_oc>;

rt_r_oc
interval(const char* lower, const char* upper) {
  rt_r_oc result{mpq_class(lower)};
  result.join_assign(mpq_class(upper));
  return result;
}

bool
has_endpoints(const rt_r_oc& value, const char* lower, const char* upper) {
  return value.OK() && !value.is_empty() && value.is_bounded()
    && !value.lower_is_open() && !value.upper_is_open()
    && value.lower() == mpq_class(lower) && value.upper() == mpq_class(upper);
}

Form
sized_zero(dimension_type dimension) {
  Linear_Expression zero;
  zero.set_space_dimension(dimension);
  return Form(zero);
}

bool
zero_storage_and_queries() {
  for (dimension_type dimension : {0U, 1U, 7U, 31U, 65U}) {
    const Form form = sized_zero(dimension);
    if (!form.OK() || form.space_dimension() != dimension
        || !has_endpoints(form.inhomogeneous_term(), "0", "0"))
      return false;
    for (dimension_type i = 0; i != dimension + 4; ++i)
      if (!has_endpoints(form.coefficient(Variable(i)), "0", "0"))
        return false;
  }
  Form constant(interval("5", "7"));
  return constant.OK() && constant.space_dimension() == 0
    && has_endpoints(constant.inhomogeneous_term(), "5", "7")
    && has_endpoints(constant.coefficient(Variable(127)), "0", "0");
}

bool
unequal_dimension_interval_arithmetic() {
  const Variable A(0), B(1), C(2), G(6);
  Form left(A); left *= interval("-2", "1");
  Form c(C); c *= interval("3", "4");
  left += c; left += interval("-1", "2");
  Form right(B); right *= interval("2", "3");
  Form g(G); g *= interval("-5", "-2");
  right += g; right += interval("4", "6");
  const Form left_saved(left), right_saved(right);
  const Form sum = left + right;
  const Form difference = left - right;
  const Form reverse = right - left;
  if (!sum.OK() || !difference.OK() || !reverse.OK()
      || sum.space_dimension() != 7 || difference.space_dimension() != 7
      || reverse.space_dimension() != 7
      || !has_endpoints(sum.coefficient(A), "-2", "1")
      || !has_endpoints(sum.coefficient(B), "2", "3")
      || !has_endpoints(sum.coefficient(C), "3", "4")
      || !has_endpoints(sum.coefficient(G), "-5", "-2")
      || !has_endpoints(sum.inhomogeneous_term(), "3", "8")
      || !has_endpoints(difference.coefficient(B), "-3", "-2")
      || !has_endpoints(difference.coefficient(G), "2", "5")
      || !has_endpoints(difference.inhomogeneous_term(), "-7", "-2")
      || !has_endpoints(reverse.coefficient(A), "-1", "2")
      || !has_endpoints(reverse.coefficient(C), "-4", "-3")
      || !has_endpoints(reverse.inhomogeneous_term(), "2", "7"))
    return false;
  left += right;
  left -= right;
  // Intervals are independent: [a,b]-[a,b]=[a-b,b-a], not point zero.
  return left.OK() && left.space_dimension() == 7 && right == right_saved
    && has_endpoints(left.coefficient(A), "-2", "1")
    && has_endpoints(left.coefficient(B), "-1", "1")
    && has_endpoints(left.coefficient(C), "3", "4")
    && has_endpoints(left.coefficient(G), "-3", "3")
    && has_endpoints(left.inhomogeneous_term(), "-3", "4")
    && left_saved.space_dimension() == 3;
}

bool
reflected_subtraction_and_variable_growth() {
  const Variable A(0), B(1), D(3), G(6);
  Form source(A); source *= rt_r_oc(mpq_class(2));
  Form d(D); d *= rt_r_oc(mpq_class(-3));
  source += d; source += rt_r_oc(mpq_class(1));
  const Form scalar_difference = rt_r_oc(mpq_class(2)) - source;
  const Form variable_difference = B - source;
  const Form extended_difference = source - G;
  const Form extended_sum = G + source;
  return source.OK() && scalar_difference.OK() && variable_difference.OK()
    && extended_difference.OK() && extended_sum.OK()
    && scalar_difference.space_dimension() == 4
    && has_endpoints(scalar_difference.coefficient(A), "-2", "-2")
    && has_endpoints(scalar_difference.coefficient(D), "3", "3")
    && has_endpoints(scalar_difference.inhomogeneous_term(), "1", "1")
    && has_endpoints(variable_difference.coefficient(A), "-2", "-2")
    && has_endpoints(variable_difference.coefficient(B), "1", "1")
    && has_endpoints(variable_difference.coefficient(D), "3", "3")
    && has_endpoints(variable_difference.inhomogeneous_term(), "-1", "-1")
    && extended_difference.space_dimension() == 7
    && has_endpoints(extended_difference.coefficient(G), "-1", "-1")
    && extended_sum.space_dimension() == 7
    && has_endpoints(extended_sum.coefficient(G), "1", "1")
    && has_endpoints(extended_sum.coefficient(Variable(5)), "0", "0");
}

bool
signed_scaling_and_exact_division() {
  const Variable A(0), D(3);
  Form source(A); source *= interval("-4", "-2");
  Form d(D); d *= interval("3", "9");
  source += d; source += interval("2", "5");
  const Form saved(source);
  const rt_r_oc multiplier(mpq_class(-2));
  const Form product = multiplier * source;
  source /= multiplier;
  return source.OK() && product.OK() && saved.OK()
    && source.space_dimension() == 4 && product.space_dimension() == 4
    && has_endpoints(product.coefficient(A), "4", "8")
    && has_endpoints(product.coefficient(D), "-18", "-6")
    && has_endpoints(product.inhomogeneous_term(), "-10", "-4")
    && has_endpoints(source.coefficient(A), "1", "2")
    && has_endpoints(source.coefficient(D), "-9/2", "-3/2")
    && has_endpoints(source.inhomogeneous_term(), "-5/2", "-1")
    && has_endpoints(saved.inhomogeneous_term(), "2", "5");
}

bool
independent_copy_assignment_and_swap() {
  const Variable A(0), Last(64);
  Form original(Last); original *= rt_r_oc(mpq_class(3));
  original += rt_r_oc(mpq_class(7));
  Form copied(original), assigned(A);
  assigned = original;
  const Form& self = assigned;
  assigned = self;
  copied += A;
  original += rt_r_oc(mpq_class(2));
  Form replacement(interval("-2", "4"));
  assigned.m_swap(replacement);
  return original.OK() && copied.OK() && assigned.OK() && replacement.OK()
    && original.space_dimension() == 65 && copied.space_dimension() == 65
    && assigned.space_dimension() == 0 && replacement.space_dimension() == 65
    && has_endpoints(original.inhomogeneous_term(), "9", "9")
    && has_endpoints(copied.inhomogeneous_term(), "7", "7")
    && has_endpoints(copied.coefficient(A), "1", "1")
    && has_endpoints(original.coefficient(A), "0", "0")
    && has_endpoints(assigned.inhomogeneous_term(), "-2", "4")
    && has_endpoints(replacement.inhomogeneous_term(), "7", "7")
    && has_endpoints(replacement.coefficient(Last), "3", "3");
}

bool
zero_tail_equality_and_memory_lower_bound() {
  const Variable A(0), Last(64);
  Form short_form(A);
  Form long_form(short_form); long_form += Last; long_form -= Last;
  if (!short_form.OK() || !long_form.OK() || short_form != long_form
      || long_form != short_form || short_form.space_dimension() != 1
      || long_form.space_dimension() != 65)
    return false;
  long_form.negate();
  long_form.negate();
  return long_form == short_form
    && long_form.external_memory_in_bytes() >= (65 + 1) * sizeof(rt_r_oc)
    && long_form.total_memory_in_bytes()
       == sizeof(Form) + long_form.external_memory_in_bytes();
}

bool
linear_form_singleton_roundtrip() {
  for (dimension_type dimension : {0U, 1U, 7U, 65U}) {
    Linear_Expression expression(5);
    expression.set_space_dimension(dimension);
    for (dimension_type i = 0; i != dimension; ++i)
      expression.set_coefficient(Variable(i), static_cast<int>(i % 3) - 1);
    const Form original(expression);
    std::ostringstream dump;
    original.ascii_dump(dump);
    Form restored(Variable(127));
    std::istringstream input(dump.str());
    if (!restored.ascii_load(input) || !restored.OK()
        || restored.space_dimension() != dimension
        || !has_endpoints(restored.inhomogeneous_term(), "5", "5"))
      return false;
    for (dimension_type i = 0; i != dimension + 2; ++i) {
      const int expected = i < dimension ? static_cast<int>(i % 3) - 1 : 0;
      if (restored.coefficient(Variable(i)).lower() != expected
          || restored.coefficient(Variable(i)).upper() != expected
          || restored.coefficient(Variable(i)).is_empty())
        return false;
    }
  }
  return true;
}

bool
linear_form_open_nonsingleton_roundtrip() {
  rt_r_oc constant, coefficient;
  std::istringstream constants("(1/2, 3/2]");
  std::istringstream coefficients("[-3/2, 7/4)");
  if (!(constants >> constant) || !(coefficients >> coefficient)
      || !constant.lower_is_open() || constant.upper_is_open()
      || coefficient.lower_is_open() || !coefficient.upper_is_open())
    return false;
  Form source(constant);
  Form variable(Variable(0));
  variable *= coefficient;
  source += variable;
  std::ostringstream dump;
  source.ascii_dump(dump);
  Form restored;
  std::istringstream input(dump.str());
  if (!restored.ascii_load(input) || !restored.OK() || restored.space_dimension() != 1)
    return false;
  const rt_r_oc& actual_constant = restored.inhomogeneous_term();
  const rt_r_oc& actual_coefficient = restored.coefficient(Variable(0));
  return actual_constant.lower() == mpq_class(1,2)
    && actual_constant.upper() == mpq_class(3,2)
    && actual_constant.lower_is_open() && !actual_constant.upper_is_open()
    && actual_coefficient.lower() == mpq_class(-3,2)
    && actual_coefficient.upper() == mpq_class(7,4)
    && !actual_coefficient.lower_is_open() && actual_coefficient.upper_is_open();
}

bool
linear_form_empty_and_unbounded_roundtrip() {
  for (unsigned index = 0; index != 4; ++index) {
    rt_r_oc value(mpq_class(5));
    if (index == 0) value.assign(EMPTY);
    else if (index == 1) value.assign(UNIVERSE);
    else if (index == 2) value.lower_extend();
    else value.upper_extend();
    const Form source(value);
    std::ostringstream dump;
    source.ascii_dump(dump);
    Form restored(Variable(63));
    std::istringstream input(dump.str());
    if (!restored.ascii_load(input) || !restored.OK() || restored.space_dimension() != 0)
      return false;
    const rt_r_oc& result = restored.inhomogeneous_term();
    if (index == 0 && !result.is_empty()) return false;
    if (index == 1 && !result.is_universe()) return false;
    if (index == 2 && (result.is_bounded() || !result.lower_is_boundary_infinity()
                      || result.upper_is_boundary_infinity() || result.upper() != 5))
      return false;
    if (index == 3 && (result.is_bounded() || result.lower_is_boundary_infinity()
                      || !result.upper_is_boundary_infinity() || result.lower() != 5))
      return false;
  }
  return true;
}

bool
linear_form_stream_extent_and_failed_input_reuse() {
  Form receiver(Variable(127));
  for (dimension_type dimension : {7U, 1U, 65U, 0U}) {
    Form source = sized_zero(dimension);
    std::ostringstream dump;
    source.ascii_dump(dump);
    std::istringstream input(dump.str() + "\nK");
    if (!receiver.ascii_load(input) || !receiver.OK()
        || receiver.space_dimension() != dimension || receiver != source)
      return false;
    char suffix = 0;
    input >> suffix;
    if (suffix != 'K') return false;
    std::istringstream truncated("1\ninfo ");
    if (receiver.ascii_load(truncated)) return false;
    // No rollback guarantee is assumed: explicitly replace failed state.
    receiver = Form(rt_r_oc(mpq_class(-3)));
    std::istringstream retry(dump.str());
    if (!receiver.ascii_load(retry) || !receiver.OK() || receiver != source)
      return false;
  }
  return true;
}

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
  if (!restored.ascii_load(input) || !restored.OK()
      || restored.space_dimension() != 3 || restored != source
      || restored.inhomogeneous_term().lower() != Boundary(-2)
      || restored.coefficient(Variable(2)).lower() != Boundary(3)
      || restored.coefficient(Variable(1)).lower() != Boundary(0))
    return false;
  // Start from an initialized finite interval so inactive special bounds
  // have defined representations for every native integer policy.
  Interval_Type unbounded{Boundary(0)};
  unbounded.assign(UNIVERSE);
  const Type_Form universe(unbounded);
  std::ostringstream universe_dump;
  universe.ascii_dump(universe_dump);
  std::istringstream universe_input(universe_dump.str());
  return restored.ascii_load(universe_input) && restored.OK()
    && restored.space_dimension() == 0
    && restored.inhomogeneous_term().is_universe();
}

bool
linear_form_serialization_coefficient_types() {
  bool ok = linear_form_serialization_type_control<Rational_Interval>()
    && linear_form_serialization_type_control<Interval<mpz_class, Rational_Interval_Info> >()
    && linear_form_serialization_type_control<Interval<int, Rational_Interval_Info> >();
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
struct Extended_Serialized_Interval_Policy : Floating_Real_Open_Interval_Info_Policy {
  static constexpr bool may_contain_infinity = true;
};
using Extended_Serialized_Info = Interval_Info_Bitset<unsigned int,
                                                    Extended_Serialized_Interval_Policy>;
using Extended_Serialized_Interval = Interval<double, Extended_Serialized_Info>;
#endif

bool
linear_form_infinite_singleton_roundtrip() {
#if PPL_SUPPORTED_DOUBLE
  using Extended_Form = Linear_Form<Extended_Serialized_Interval>;
  for (double sign : {-1.0, 1.0}) {
    const double infinity = sign * std::numeric_limits<double>::infinity();
    const Extended_Form source{Extended_Serialized_Interval(infinity)};
    if (!source.OK() || !source.inhomogeneous_term().is_singleton())
      return false;
    std::ostringstream dump;
    source.ascii_dump(dump);
    Extended_Form restored;
    std::istringstream input(dump.str());
    if (!restored.ascii_load(input) || !restored.OK()
        || !restored.inhomogeneous_term().is_singleton()
        || restored.inhomogeneous_term().lower() != infinity
        || restored.inhomogeneous_term().upper() != infinity
        || restored.inhomogeneous_term().lower_is_open()
        || restored.inhomogeneous_term().upper_is_open())
      return false;
  }
#endif
  return true;
}

struct No_Serialized_Cardinality_Cache_Policy : Rational_Interval_Info_Policy {
  static constexpr bool cache_empty = false;
  static constexpr bool cache_singleton = false;
};
using No_Serialized_Cardinality_Cache_Info
  = Interval_Info_Bitset<unsigned int, No_Serialized_Cardinality_Cache_Policy>;

template <typename Type>
bool
has_expected_integer_interval_state(const Type& value, unsigned state) {
  if (!value.OK()) return false;
  if (state == 3) return value.is_empty();
  if (value.is_empty()) return false;
  if (state == 0) return value.is_universe();
  if (state == 1) return !value.lower_is_boundary_infinity()
    && value.lower() == 5 && !value.lower_is_open()
    && value.upper_is_boundary_infinity();
  if (state == 2) return value.lower_is_boundary_infinity()
    && !value.upper_is_boundary_infinity() && value.upper() == 5
    && !value.upper_is_open();
  if (state == 4) return value.is_bounded() && value.lower() == -3
    && value.upper() == 7 && !value.lower_is_open() && !value.upper_is_open();
  return value.is_singleton() && value.lower() == 5 && value.upper() == 5;
}

template <typename Info>
bool
integer_inactive_bound_codec_control(bool form_codec) {
  using Type = Interval<int, Info>;
  for (unsigned initialized = 0; initialized != 2; ++initialized) {
    for (unsigned state = 0; state != 6; ++state) {
      // Direct UNIVERSE construction reproduces the Memcheck report.
      // The second history gives inactive bounds defined stale values,
      // making canonicalization independently observable without Memcheck.
      const auto value = initialized
        ? std::make_unique<Type>(83)
        : std::make_unique<Type>(state == 3 ? EMPTY : UNIVERSE);
      if (initialized) value->assign(state == 3 ? EMPTY : UNIVERSE);
      if (state == 1) value->refine_existential(GREATER_OR_EQUAL, 5);
      else if (state == 2) value->refine_existential(LESS_OR_EQUAL, 5);
      else if (state == 4) {
        value->refine_existential(GREATER_OR_EQUAL, -3);
        value->refine_existential(LESS_OR_EQUAL, 7);
      }
      else if (state == 5) {
        value->refine_existential(GREATER_OR_EQUAL, 5);
        value->refine_existential(LESS_OR_EQUAL, 5);
      }
      if (!has_expected_integer_interval_state(*value, state)) return false;
      std::ostringstream dump;
      if (form_codec) {
        const Linear_Form<Type> original(*value);
        original.ascii_dump(dump);
        Linear_Form<Type> restored(Variable(63));
        std::istringstream input(dump.str());
        if (!restored.ascii_load(input) || !restored.OK()
            || restored.space_dimension() != 0
            || !has_expected_integer_interval_state(restored.inhomogeneous_term(), state))
          return false;
      }
      else {
        value->ascii_dump(dump);
        Type restored(0);
        std::istringstream input(dump.str());
        if (!restored.ascii_load(input)
            || !has_expected_integer_interval_state(restored, state))
          return false;
      }
      std::istringstream payload(dump.str());
      if (form_codec) {
        dimension_type dimension;
        if (!(payload >> dimension) || dimension != 0) return false;
      }
      std::string info_label, info_bits, lower_label, upper_label;
      int lower_payload, upper_payload;
      if (!(payload >> info_label >> info_bits >> lower_label >> lower_payload
            >> upper_label >> upper_payload)
          || info_label != "info" || lower_label != "lower" || upper_label != "upper")
        return false;
      // Zero is the documented numeric placeholder for a SPECIAL bound;
      // the flags, not the discarded raw payload, carry the infinity.
      if (value->lower_is_boundary_infinity() && lower_payload != 0) return false;
      if (value->upper_is_boundary_infinity() && upper_payload != 0) return false;
    }
  }
  return true;
}

bool
integer_interval_inactive_bound_serialization() {
  return integer_inactive_bound_codec_control<Rational_Interval_Info>(false)
    && integer_inactive_bound_codec_control<No_Serialized_Cardinality_Cache_Info>(false);
}

bool
integer_linear_form_inactive_bound_serialization() {
  return integer_inactive_bound_codec_control<Rational_Interval_Info>(true)
    && integer_inactive_bound_codec_control<No_Serialized_Cardinality_Cache_Info>(true);
}

template <typename Type>
bool
reject_out_of_range_linear_form_dimensions() {
  using Tested_Form = Linear_Form<Type>;
  const dimension_type limit = Tested_Form::max_space_dimension();
  const dimension_type maximum = std::numeric_limits<dimension_type>::max();
  if (limit >= maximum) return false;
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
    if (receiver.ascii_load(input) || !receiver.OK()
        || receiver.space_dimension() != saved.space_dimension()
        || receiver != saved)
      return false;
    std::string tail;
    if (!(input >> tail) || tail != "untouched_tail") return false;
    std::istringstream retry(dump.str());
    if (!receiver.ascii_load(retry) || !receiver.OK()
        || receiver.space_dimension() != saved.space_dimension()
        || receiver != saved)
      return false;
  }
  return true;
}

bool
linear_form_out_of_range_dimension() {
  return reject_out_of_range_linear_form_dimensions<rt_r_oc>()
    && reject_out_of_range_linear_form_dimensions<Rational_Interval>()
    && reject_out_of_range_linear_form_dimensions<Integer_Interval>();
}

}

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
  DO_TEST(integer_interval_inactive_bound_serialization);
  DO_TEST(integer_linear_form_inactive_bound_serialization);
END_MAIN
