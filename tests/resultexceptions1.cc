/* Test exception translation for checked arithmetic result classes.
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

#include <stdexcept>
#include <typeinfo>

namespace {

// Test result translation independently of any particular arithmetic backend.
// The optional representability bit must not change the mathematical cause.
template <typename Exception>
bool
throws_exact_exception_class(Result cause) {
  for (Result marker : {V_EMPTY, V_UNREPRESENTABLE}) {
    try {
      throw_result_exception(cause | marker);
    }
    catch (const std::exception& exception) {
      if (typeid(exception) != typeid(Exception) || exception.what()[0] == '\0')
        return false;
      continue;
    }
    catch (...) {
      return false;
    }
    return false;
  }
  return true;
}

bool
finite_relation_reports_are_logic_errors() {
  // These relations describe a computable numerical result. Throwing one is
  // a caller logic error, rather than an arithmetic domain or range error.
  for (Result relation : {V_EQ, V_LT, V_GT, V_LE, V_GE, V_NE, V_LGE}) {
    if (!throws_exact_exception_class<std::logic_error>(relation))
      return false;
  }
  return true;
}

bool
an_empty_result_relation_is_a_domain_error() {
  return throws_exact_exception_class<std::domain_error>(V_EMPTY);
}

bool
both_exact_infinities_are_overflow_errors() {
  return throws_exact_exception_class<std::overflow_error>(V_EQ_MINUS_INFINITY)
    && throws_exact_exception_class<std::overflow_error>(V_EQ_PLUS_INFINITY);
}

bool
both_directions_of_finite_range_overflow_are_range_errors() {
  for (Result cause : {V_LT_INF, V_GT_SUP, V_GT_MINUS_INFINITY,
                       V_LT_PLUS_INFINITY}) {
    if (!throws_exact_exception_class<std::overflow_error>(cause))
      return false;
  }
  return true;
}

bool
intermediate_overflow_remains_a_range_error() {
  // The final value may be unknown, but the recorded cause is an intermediate
  // computation outside the representable range, in either direction.
  return throws_exact_exception_class<std::overflow_error>(V_UNKNOWN_NEG_OVERFLOW)
    && throws_exact_exception_class<std::overflow_error>(V_UNKNOWN_POS_OVERFLOW);
}

bool
invalid_numeric_inputs_are_domain_errors() {
  return throws_exact_exception_class<std::domain_error>(V_NAN)
    && throws_exact_exception_class<std::domain_error>(V_CVT_STR_UNK);
}

bool
undefined_arithmetic_operations_are_domain_errors() {
  for (Result cause : {V_DIV_ZERO, V_INF_ADD_INF, V_INF_DIV_INF, V_INF_MOD,
                       V_INF_MUL_ZERO, V_INF_SUB_INF, V_MOD_ZERO, V_SQRT_NEG}) {
    if (!throws_exact_exception_class<std::domain_error>(cause))
      return false;
  }
  return true;
}

bool
the_extended_policy_preserves_representable_result_classes() {
  // Extended numbers admit infinities. Their normal/infinite result classes
  // do not by themselves require an exception, even with a rounding relation.
  for (Result result : {V_EMPTY, V_EQ, V_LT, V_GT, V_LE, V_GE, V_NE, V_LGE,
                        V_LT_INF, V_GT_SUP, V_EQ_MINUS_INFINITY,
                        V_EQ_PLUS_INFINITY, V_GT_MINUS_INFINITY,
                        V_LT_PLUS_INFINITY}) {
    for (Result marker : {V_EMPTY, V_UNREPRESENTABLE}) {
      try {
        Extended_Number_Policy::handle_result(result | marker);
      }
      catch (...) {
        return false;
      }
    }
  }
  // A later successful result is independent of an earlier reported fault.
  try {
    Extended_Number_Policy::handle_result(V_DIV_ZERO);
    return false;
  }
  catch (const std::domain_error&) {
  }
  catch (...) {
    return false;
  }
  try {
    Extended_Number_Policy::handle_result(V_EQ);
  }
  catch (...) {
    return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(finite_relation_reports_are_logic_errors);
  DO_TEST(an_empty_result_relation_is_a_domain_error);
  DO_TEST(both_exact_infinities_are_overflow_errors);
  DO_TEST(both_directions_of_finite_range_overflow_are_range_errors);
  DO_TEST(intermediate_overflow_remains_a_range_error);
  DO_TEST(invalid_numeric_inputs_are_domain_errors);
  DO_TEST(undefined_arithmetic_operations_are_domain_errors);
  DO_TEST(the_extended_policy_preserves_representable_result_classes);
END_MAIN
