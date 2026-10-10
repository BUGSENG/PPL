/* Test exact long-double to integer conversion and result relations.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include <cmath>
#include <limits>
#include <stdexcept>

namespace {

#if PPL_SUPPORTED_LONG_DOUBLE

mpq_class
power_of_two(int exponent) {
  mpq_class result(1);
  if (exponent >= 0) {
    result.get_num() <<= static_cast<unsigned>(exponent);
  }
  else {
    result.get_den() <<= static_cast<unsigned>(-exponent);
  }
  return result;
}

bool
check_conversion(long double source, const mpq_class& exact) {
  const bool integer = exact.get_den() == 1;
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP,
                           ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION,
                           ROUND_IGNORE, ROUND_NOT_NEEDED}) {
    // ROUND_NOT_NEEDED requires an integer source.
    if (dir == ROUND_NOT_NEEDED && !integer) {
      continue;
    }
    mpz_class expected;
    Result relation;
    if (dir == ROUND_IGNORE || dir == ROUND_NOT_NEEDED) {
      mpz_tdiv_q(expected.get_mpz_t(), exact.get_num().get_mpz_t(),
                 exact.get_den().get_mpz_t());
      relation = V_LGE;
    }
    else {
      const bool up = (dir & ROUND_DIR_MASK) == ROUND_UP;
      if (up) {
        mpz_cdiv_q(expected.get_mpz_t(), exact.get_num().get_mpz_t(),
                   exact.get_den().get_mpz_t());
      }
      else {
        mpz_fdiv_q(expected.get_mpz_t(), exact.get_num().get_mpz_t(),
                   exact.get_den().get_mpz_t());
      }
      relation = (dir & ROUND_STRICT_RELATION) != 0
        ? (integer ? V_EQ : up ? V_LT : V_GT) : up ? V_LE : V_GE;
    }
    mpz_class actual(99);
#if PPL_CAN_CONTROL_FPU
    const auto saved = fpu_get_rounding_direction();
#endif
    const Result result = Checked::assign_mpz_long_double
      <Checked_Number_Transparent_Policy<mpz_class>,
       Checked_Number_Transparent_Policy<long double>>(actual, source, dir);
    if (actual != expected || result != relation) {
      nout << "long double integer conversion: " << source << ", direction "
           << dir << ", actual " << actual << "/" << result
           << ", expected " << expected << "/" << relation << endl;
      return false;
    }
#if PPL_CAN_CONTROL_FPU
    if (fpu_get_rounding_direction() != saved) {
      return false;
    }
#endif
    actual = 99;
    Result public_relation = relation;
#ifdef DEBUG_ROUND_NOT_NEEDED
    // The public debug wrapper verifies ROUND_NOT_NEEDED with ROUND_CHECK.
    if (dir == ROUND_NOT_NEEDED) {
      public_relation = V_EQ;
    }
#endif
    const Result public_result = assign_r(actual, source, dir);
    if (public_result != public_relation || actual != expected) {
      nout << "public long double integer conversion: direction " << dir
           << ", relation " << public_result << ", expected "
           << public_relation << endl;
      return false;
    }
  }
  return true;
}

#endif

bool
finite_conversions() {
#if PPL_SUPPORTED_LONG_DOUBLE
  for (const auto& item : {std::pair<long double, mpq_class>(0.0L, 0),
                           {-0.0L, 0}, {1.0L, 1}, {-1.0L, -1},
                           {1.5L, mpq_class(3, 2)},
                           {-1.5L, mpq_class(-3, 2)},
                           {2.75L, mpq_class(11, 4)},
                           {-2.75L, mpq_class(-11, 4)}}) {
    if (!check_conversion(item.first, item.second)) {
      return false;
    }
  }
  if (std::numeric_limits<long double>::radix == 2) {
    const int digits = std::numeric_limits<long double>::digits;
    const int max_exp = std::numeric_limits<long double>::max_exponent;
    const int min_exp = std::numeric_limits<long double>::min_exponent;
    mpq_class largest((mpz_class(1) << digits) - 1);
    largest *= power_of_two(max_exp - digits);
    for (int sign : {-1, 1}) {
      if (!check_conversion(sign*std::nextafter(1.0L, 2.0L),
                            sign*(1 + power_of_two(1 - digits)))
          || !check_conversion(sign*std::nextafter(1.0L, 0.0L),
                               sign*(1 - power_of_two(-digits)))
          || !check_conversion(sign*std::numeric_limits<long double>::max(),
                               sign*largest)
          || !check_conversion(sign*std::numeric_limits<long double>::min(),
                               sign*power_of_two(min_exp - 1))) {
        return false;
      }
      if (std::numeric_limits<long double>::has_denorm == std::denorm_present
          && !check_conversion(
               sign*std::numeric_limits<long double>::denorm_min(),
               sign*power_of_two(min_exp - digits))) {
        return false;
      }
    }
  }
#endif
  return true;
}

bool
special_conversions() {
#if PPL_SUPPORTED_LONG_DOUBLE
  typedef Checked_Number<mpz_class, Extended_Number_Policy> Extended_Integer;
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP,
                           ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION,
                           ROUND_IGNORE, ROUND_NOT_NEEDED}) {
    if (std::numeric_limits<long double>::has_infinity) {
      for (int sign : {-1, 1}) {
        const long double source
          = sign*std::numeric_limits<long double>::infinity();
        const Result expected = sign < 0 ? V_EQ_MINUS_INFINITY
                                         : V_EQ_PLUS_INFINITY;
        Extended_Integer stored;
        const Result result = Checked::assign_mpz_long_double
          <Extended_Number_Policy, Extended_Number_Policy>
            (stored.raw_value(), source, dir);
        if (result != expected || stored.classify() != expected) {
          return false;
        }
        mpz_class finite;
        if (Checked::assign_mpz_long_double
              <Checked_Number_Transparent_Policy<mpz_class>,
               Extended_Number_Policy>(finite, source, dir)
            != (expected | V_UNREPRESENTABLE)) {
          return false;
        }
      }
    }
    if (std::numeric_limits<long double>::has_quiet_NaN) {
      const long double source
        = std::numeric_limits<long double>::quiet_NaN();
      Extended_Integer stored;
      if (Checked::assign_mpz_long_double
            <Extended_Number_Policy, Extended_Number_Policy>
              (stored.raw_value(), source, dir) != V_NAN
          || !is_not_a_number(stored)) {
        return false;
      }
      mpz_class finite;
      if (Checked::assign_mpz_long_double
            <Checked_Number_Transparent_Policy<mpz_class>,
             Extended_Number_Policy>(finite, source, dir) != V_NAN) {
        return false;
      }
    }
  }
#endif
  return true;
}

template <typename T>
bool
check_limit_comparisons() {
  const T low = std::numeric_limits<T>::min();
  const T high = std::numeric_limits<T>::max();
  const T zero = 0;
  return !PPL_LT_SILENT(zero, low) && !PPL_GT_SILENT(zero, high)
    && PPL_LT_SILENT(low, high) && PPL_GT_SILENT(high, low)
    && !PPL_LT_SILENT(low, low) && !PPL_GT_SILENT(high, high);
}

bool
integer_limit_comparisons() {
  int left = 0, right = 1;
  if (!PPL_LT_SILENT(++left, ++right) || left != 1 || right != 2) {
    return false;
  }
  return check_limit_comparisons<int8_t>()
    && check_limit_comparisons<uint8_t>()
    && check_limit_comparisons<int16_t>()
    && check_limit_comparisons<uint16_t>()
    && check_limit_comparisons<int32_t>()
    && check_limit_comparisons<uint32_t>()
    && check_limit_comparisons<int64_t>()
    && check_limit_comparisons<uint64_t>();
}

#if PPL_SUPPORTED_LONG_DOUBLE

using Checked_Long_Double = Checked_Number<long double, Extended_Number_Policy>;
using Finite_Checked_Integer = Checked_Number<mpz_class,
                                               Check_Overflow_Policy<mpz_class>>;
using Extended_Checked_Integer = Checked_Number<mpz_class, Extended_Number_Policy>;

#endif // PPL_SUPPORTED_LONG_DOUBLE

bool
checked_long_double_precision() {
#if PPL_SUPPORTED_LONG_DOUBLE
  if (std::numeric_limits<long double>::radix != 2) {
    return true;
  }
  const long double adjacent = std::nextafter(1.0L, 2.0L);
  const Checked_Long_Double source(adjacent, ROUND_NOT_NEEDED);
  const mpq_class exact = 1 + power_of_two(
                       1 - std::numeric_limits<long double>::digits);
  Finite_Checked_Integer finite;
  Extended_Checked_Integer extended;
  if (!(exact > 1 && exact < 2)
      || assign_r(finite, source, ROUND_DOWN | ROUND_STRICT_RELATION) != V_GT
      || finite.raw_value() != 1
      || assign_r(extended, source, ROUND_UP | ROUND_STRICT_RELATION) != V_LT
      || extended.raw_value() != 2) {
    return false;
  }
  // Reuse both destinations with a checked source of the opposite sign;
  // the source retains the long-double value, including bits beyond double.
  const Checked_Long_Double negative(-adjacent, ROUND_NOT_NEEDED);
  if (assign_r(finite, negative, ROUND_UP | ROUND_STRICT_RELATION) != V_LT
      || finite.raw_value() != -1
      || assign_r(extended, negative, ROUND_DOWN | ROUND_STRICT_RELATION) != V_GT
      || extended.raw_value() != -2) {
    return false;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

bool
checked_long_double_special_destination_policies() {
#if PPL_SUPPORTED_LONG_DOUBLE
  Checked_Long_Double source;
  Finite_Checked_Integer finite;
  Extended_Checked_Integer extended;
  if (std::numeric_limits<long double>::has_infinity) {
    for (int sign : {-1, 1}) {
      const Result expected = sign < 0 ? V_EQ_MINUS_INFINITY
                                       : V_EQ_PLUS_INFINITY;
      const Result source_result = sign < 0
        ? assign_r(source, Minus_Infinity(), ROUND_IGNORE)
        : assign_r(source, Plus_Infinity(), ROUND_IGNORE);
      if (source_result != expected
          || assign_r(extended, source, ROUND_IGNORE) != expected
          || extended.classify() != expected
          || assign_r(finite, source, ROUND_IGNORE)
               != (expected | V_UNREPRESENTABLE)) {
        return false;
      }
      // A reported unrepresentable result is not read as a numerical value.
      // Explicitly assign a fresh finite source before inspecting the payload.
      if (assign_r(source, 23.0L, ROUND_NOT_NEEDED) != V_EQ
          || assign_r(finite, source, ROUND_DOWN | ROUND_STRICT_RELATION) != V_EQ
          || finite.raw_value() != 23
          || assign_r(extended, source, ROUND_DOWN | ROUND_STRICT_RELATION) != V_EQ
          || extended.raw_value() != 23) {
        return false;
      }
    }
  }
  if (std::numeric_limits<long double>::has_quiet_NaN) {
    if (assign_r(source, Not_A_Number(), ROUND_IGNORE) != V_NAN
        || assign_r(extended, source, ROUND_IGNORE) != V_NAN
        || !is_not_a_number(extended)
        || assign_r(finite, source, ROUND_IGNORE) != V_NAN) {
      return false;
    }
    if (assign_r(source, -19.0L, ROUND_NOT_NEEDED) != V_EQ
        || assign_r(finite, source, ROUND_DOWN | ROUND_STRICT_RELATION) != V_EQ
        || finite.raw_value() != -19
        || assign_r(extended, source, ROUND_DOWN | ROUND_STRICT_RELATION) != V_EQ
        || extended.raw_value() != -19) {
      return false;
    }
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

#if PPL_SUPPORTED_LONG_DOUBLE

struct Long_Double_Exception_Policy : Extended_Number_Policy {
  static const bool check_div_zero = true;
  static const bool check_inf_div_inf = true;
  static const bool check_inf_mul_zero = true;
  static const bool check_sqrt_neg = true;
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = ROUND_IGNORE;
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_IGNORE;
  static constexpr Rounding_Dir ROUND_DEFAULT_FUNCTION = ROUND_IGNORE;
  static Result last_result;
  static void handle_result(Result result) {
    last_result = result;
    Extended_Number_Policy::handle_result(result);
  }
};

Result Long_Double_Exception_Policy::last_result = V_EQ;

struct Finite_Integer_Exception_Policy : Check_Overflow_Policy<mpz_class> {
  static Result last_result;
  static void handle_result(Result result) {
    last_result = result;
    if (!result_representable(result) || result_class(result) == VC_NAN) {
      throw_result_exception(result);
    }
  }
};

Result Finite_Integer_Exception_Policy::last_result = V_EQ;

template <typename Policy, typename Exception, typename Action>
bool
has_long_double_policy_cause(Action action, Result expected) {
  Policy::last_result = V_EQ;
  try {
    action();
  }
  catch (const Exception&) {
    return Policy::last_result == expected;
  }
  catch (...) {
  }
  return false;
}

#endif // PPL_SUPPORTED_LONG_DOUBLE

bool
checked_long_double_exception_routing() {
#if PPL_SUPPORTED_LONG_DOUBLE
  using Number = Checked_Number<long double, Long_Double_Exception_Policy>;
  using Finite = Checked_Number<mpz_class, Finite_Integer_Exception_Policy>;
  const Number twelve(12.0L), zero(0.0L), negative(-1.0L);
  if (!has_long_double_policy_cause<Long_Double_Exception_Policy,
                                   std::domain_error>(
                       [&]() { (void) (twelve/zero); }, V_DIV_ZERO)
      || !has_long_double_policy_cause<Long_Double_Exception_Policy,
                                      std::domain_error>(
                       [&]() { Number root; sqrt_assign(root, negative); },
                       V_SQRT_NEG)) {
    return false;
  }
  Checked_Long_Double source;
  if (std::numeric_limits<long double>::has_infinity) {
    const Number infinity(Plus_Infinity(), ROUND_IGNORE);
    if (!has_long_double_policy_cause<Long_Double_Exception_Policy,
                                     std::domain_error>(
                        [&]() { (void) (infinity/infinity); }, V_INF_DIV_INF)
        || !has_long_double_policy_cause<Long_Double_Exception_Policy,
                                        std::domain_error>(
                        [&]() { (void) (infinity*zero); }, V_INF_MUL_ZERO)) {
      return false;
    }
    for (int sign : {-1, 1}) {
      const Result expected = sign < 0 ? V_EQ_MINUS_INFINITY
                                       : V_EQ_PLUS_INFINITY;
      const Result created = sign < 0
        ? assign_r(source, Minus_Infinity(), ROUND_IGNORE)
        : assign_r(source, Plus_Infinity(), ROUND_IGNORE);
      if (created != expected
          || !has_long_double_policy_cause<Finite_Integer_Exception_Policy,
                                          std::overflow_error>(
                       [&]() { (void) Finite(source, ROUND_IGNORE); },
                       expected | V_UNREPRESENTABLE)) {
        return false;
      }
    }
  }
  if (std::numeric_limits<long double>::has_quiet_NaN
      && (assign_r(source, Not_A_Number(), ROUND_IGNORE) != V_NAN
          || !has_long_double_policy_cause<Finite_Integer_Exception_Policy,
                                          std::domain_error>(
                       [&]() { (void) Finite(source, ROUND_IGNORE); }, V_NAN))) {
    return false;
  }
  // A later successful construction is a fresh object; this makes no
  // promise about reading the payload of a failed conversion.
  if (assign_r(source, 29.0L, ROUND_NOT_NEEDED) != V_EQ
      || Finite(source, ROUND_DOWN | ROUND_STRICT_RELATION).raw_value() != 29) {
    return false;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

bool
checked_long_double_rational_precision() {
#if PPL_SUPPORTED_LONG_DOUBLE
  if (std::numeric_limits<long double>::radix != 2) {
    return true;
  }
  using Rational = Checked_Number<mpq_class, Extended_Number_Policy>;
  const int digits = std::numeric_limits<long double>::digits;
  const long double lower = std::nextafter(1.0L, 2.0L);
  const long double upper = std::nextafter(lower, 2.0L);
  const mpq_class exact_lower = 1 + power_of_two(1 - digits);
  const mpq_class exact_upper = 1 + power_of_two(2 - digits);
  const mpq_class midpoint = (exact_lower + exact_upper)/2;
  for (int sign : {-1, 1}) {
    const Checked_Long_Double native(sign*lower, ROUND_NOT_NEEDED);
    Rational exact;
#if PPL_CAN_CONTROL_FPU
    const auto saved = fpu_get_rounding_direction();
#endif // PPL_CAN_CONTROL_FPU
    if (assign_r(exact, native, ROUND_NOT_NEEDED) != V_EQ
        || exact.raw_value() != sign*exact_lower) {
      return false;
    }
    // The midpoint is not representable in this native format.  Construct
    // it exactly in GMP, then require the two adjacent directed results.
    const mpq_class signed_midpoint = sign*midpoint;
    const Rational between(signed_midpoint, ROUND_NOT_NEEDED);
    Checked_Long_Double down, up;
    const long double expected_down = sign < 0 ? -upper : lower;
    const long double expected_up = sign < 0 ? -lower : upper;
    if (assign_r(down, between, ROUND_DOWN | ROUND_STRICT_RELATION) != V_GT
        || down.raw_value() != expected_down
        || assign_r(up, between, ROUND_UP | ROUND_STRICT_RELATION) != V_LT
        || up.raw_value() != expected_up) {
      return false;
    }
    const mpq_class expected_lower_exact = sign < 0
      ? mpq_class(-exact_upper) : exact_lower;
    const mpq_class expected_upper_exact = sign < 0
      ? mpq_class(-exact_lower) : exact_upper;
    Rational lower_exact, upper_exact;
    if (assign_r(lower_exact, down, ROUND_NOT_NEEDED) != V_EQ
        || assign_r(upper_exact, up, ROUND_NOT_NEEDED) != V_EQ
        || lower_exact.raw_value() != expected_lower_exact
        || upper_exact.raw_value() != expected_upper_exact
        || !(lower_exact.raw_value() < signed_midpoint
             && signed_midpoint < upper_exact.raw_value())) {
      return false;
    }
#if PPL_CAN_CONTROL_FPU
    if (fpu_get_rounding_direction() != saved) {
      return false;
    }
#endif // PPL_CAN_CONTROL_FPU
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(finite_conversions);
  DO_TEST(special_conversions);
  DO_TEST(integer_limit_comparisons);
  DO_TEST(checked_long_double_precision);
  DO_TEST(checked_long_double_special_destination_policies);
  DO_TEST(checked_long_double_exception_routing);
  DO_TEST(checked_long_double_rational_precision);
END_MAIN
