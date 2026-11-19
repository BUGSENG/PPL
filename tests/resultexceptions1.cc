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
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"

#include <array>
#include <stdexcept>
#include <typeinfo>

namespace {

// Test result translation independently of any particular arithmetic backend.
// The optional representability bit must not change the mathematical cause.
/* @verifies PPL-SPEC-000128 */
template <typename Exception>
bool
throws_exact_exception_class(Result cause) {
  for (Result marker : {V_EMPTY, V_UNREPRESENTABLE}) {
    try {
      throw_result_exception(cause | marker);
    } catch (const std::exception& exception) {
      if (typeid(exception) != typeid(Exception) ||
          exception.what()[0] == '\0') {
        return false;
      }
      continue;
    } catch (...) {
      return false;
    }
    return false;
  }
  return true;
}

/*!
  \brief Check finite relation reports are logic errors.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000128
*/
bool
finite_relation_reports_are_logic_errors() {
  // These relations describe a computable numerical result. Throwing one is
  // a caller logic error, rather than an arithmetic domain or range error.
  for (Result relation : {V_EQ, V_LT, V_GT, V_LE, V_GE, V_NE, V_LGE}) {
    if (!throws_exact_exception_class<std::logic_error>(relation)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check an empty result relation is a domain error.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000128
*/
bool
an_empty_result_relation_is_a_domain_error() {
  return throws_exact_exception_class<std::domain_error>(V_EMPTY);
}

/*!
  \brief Check both exact infinities are overflow errors.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000128
*/
bool
both_exact_infinities_are_overflow_errors() {
  return throws_exact_exception_class<std::overflow_error>(
           V_EQ_MINUS_INFINITY) &&
         throws_exact_exception_class<std::overflow_error>(
           V_EQ_PLUS_INFINITY);
}

/*!
  \brief Check both directions of finite range overflow are range errors.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000128
*/
bool
both_directions_of_finite_range_overflow_are_range_errors() {
  for (Result cause :
       {V_LT_INF, V_GT_SUP, V_GT_MINUS_INFINITY, V_LT_PLUS_INFINITY}) {
    if (!throws_exact_exception_class<std::overflow_error>(cause)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check intermediate overflow remains a range error.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000128
*/
bool
intermediate_overflow_remains_a_range_error() {
  // The final value may be unknown, but the recorded cause is an intermediate
  // computation outside the representable range, in either direction.
  return throws_exact_exception_class<std::overflow_error>(
           V_UNKNOWN_NEG_OVERFLOW) &&
         throws_exact_exception_class<std::overflow_error>(
           V_UNKNOWN_POS_OVERFLOW);
}

/*!
  \brief Check invalid numeric inputs are domain errors.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000128
*/
bool
invalid_numeric_inputs_are_domain_errors() {
  return throws_exact_exception_class<std::domain_error>(V_NAN) &&
         throws_exact_exception_class<std::domain_error>(V_CVT_STR_UNK);
}

/*!
  \brief Check undefined arithmetic operations are domain errors.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000128
*/
bool
undefined_arithmetic_operations_are_domain_errors() {
  for (Result cause :
       {V_DIV_ZERO, V_INF_ADD_INF, V_INF_DIV_INF, V_INF_MOD, V_INF_MUL_ZERO,
        V_INF_SUB_INF, V_MOD_ZERO, V_SQRT_NEG}) {
    if (!throws_exact_exception_class<std::domain_error>(cause)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check the extended policy preserves representable result classes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000554
*/
bool
the_extended_policy_preserves_representable_result_classes() {
  // Extended numbers admit infinities. Their normal/infinite result classes
  // do not by themselves require an exception, even with a rounding relation.
  for (Result result :
       {V_EMPTY, V_EQ, V_LT, V_GT, V_LE, V_GE, V_NE, V_LGE, V_LT_INF,
        V_GT_SUP, V_EQ_MINUS_INFINITY, V_EQ_PLUS_INFINITY,
        V_GT_MINUS_INFINITY, V_LT_PLUS_INFINITY}) {
    for (Result marker : {V_EMPTY, V_UNREPRESENTABLE}) {
      try {
        Extended_Number_Policy::handle_result(result | marker);
      } catch (...) {
        return false;
      }
    }
  }
  // A later successful result is independent of an earlier reported fault.
  try {
    Extended_Number_Policy::handle_result(V_DIV_ZERO);
    return false;
  } catch (const std::domain_error&) {
  } catch (...) {
    return false;
  }
  try {
    Extended_Number_Policy::handle_result(V_EQ);
  } catch (...) {
    return false;
  }
  return true;
}

/*!
  \brief Check named result classes distinguish signed overflow from domain
  causes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000123
*/
bool
named_result_classes_distinguish_signed_overflow_from_domain_causes() {
  struct Cell {
    Result result;
    int signed_overflow;
  };

  const std::array<Cell, 24> cases = {{{V_EMPTY, 0},
                                       {V_EQ, 0},
                                       {V_LT, 0},
                                       {V_GT, 0},
                                       {V_NE, 0},
                                       {V_LE, 0},
                                       {V_GE, 0},
                                       {V_LGE, 0},
                                       {V_NAN, 0},
                                       {V_CVT_STR_UNK, 0},
                                       {V_DIV_ZERO, 0},
                                       {V_MOD_ZERO, 0},
                                       {V_SQRT_NEG, 0},
                                       {V_INF_ADD_INF, 0},
                                       {V_INF_DIV_INF, 0},
                                       {V_INF_MOD, 0},
                                       {V_INF_MUL_ZERO, 0},
                                       {V_INF_SUB_INF, 0},
                                       {V_LT_INF, -1},
                                       {V_GT_MINUS_INFINITY, -1},
                                       {V_EQ_MINUS_INFINITY, -1},
                                       {V_GT_SUP, 1},
                                       {V_LT_PLUS_INFINITY, 1},
                                       {V_EQ_PLUS_INFINITY, 1}}};
  for (const Cell& c : cases) {
    if (result_overflow(c.result) != c.signed_overflow) {
      return false;
    }
  }
  return true;
}

// Obtain the causes from public finite-input operations, retain the NaN
// class, and reset the failed destination before observing or reusing it.
/*!
  \brief Check produced domain causes have no signed overshoot direction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000123
*/
bool
produced_domain_causes_have_no_signed_overshoot_direction() {
  using Number = Checked_Number<mpz_class, Debug_WRD_Extended_Number_Policy>;
  const Number seven(7, ROUND_NOT_NEEDED), zero(0, ROUND_NOT_NEEDED),
    minus_one(-1, ROUND_NOT_NEEDED);
  Number output(19, ROUND_NOT_NEEDED);
  for (unsigned operation = 0; operation != 3; ++operation) {
    const Result result =
      operation == 0   ? div_assign_r(output, seven, zero, ROUND_IGNORE)
      : operation == 1 ? rem_assign_r(output, seven, zero, ROUND_IGNORE)
                       : sqrt_assign_r(output, minus_one, ROUND_IGNORE);
    const Result cause = operation == 0   ? V_DIV_ZERO
                         : operation == 1 ? V_MOD_ZERO
                                          : V_SQRT_NEG;
    if (result != cause || result_class(result) != VC_NAN ||
        result_overflow(result) != 0 || seven.raw_value() != 7 ||
        zero.raw_value() != 0 || minus_one.raw_value() != -1) {
      return false;
    }
    if (assign_r(output, 23, ROUND_NOT_NEEDED) != V_EQ ||
        output.raw_value() != 23 ||
        add_assign_r(output, output, seven, ROUND_NOT_NEEDED) != V_EQ ||
        output.raw_value() != 30) {
      return false;
    }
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
DO_TEST(named_result_classes_distinguish_signed_overflow_from_domain_causes);
DO_TEST(produced_domain_causes_have_no_signed_overshoot_direction);
END_MAIN
