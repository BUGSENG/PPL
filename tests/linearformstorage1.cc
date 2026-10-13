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
integer_inactive_bound_codec_control() {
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
      value->ascii_dump(dump);
      Type restored(0);
      std::istringstream input(dump.str());
      if (!restored.ascii_load(input)
          || !has_expected_integer_interval_state(restored, state))
        return false;
      std::istringstream payload(dump.str());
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
  return integer_inactive_bound_codec_control<Rational_Interval_Info>()
    && integer_inactive_bound_codec_control<No_Serialized_Cardinality_Cache_Info>();
}

}

BEGIN_MAIN
  DO_TEST(zero_storage_and_queries);
  DO_TEST(unequal_dimension_interval_arithmetic);
  DO_TEST(reflected_subtraction_and_variable_growth);
  DO_TEST(signed_scaling_and_exact_division);
  DO_TEST(independent_copy_assignment_and_swap);
  DO_TEST(zero_tail_equality_and_memory_lower_bound);
  DO_TEST(integer_interval_inactive_bound_serialization);
END_MAIN
