/* Test checked integer arithmetic at power-of-two boundaries.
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
#include <array>
#include <initializer_list>
#include <vector>
#include <string>
#include <utility>

namespace {

/*!
  \brief Compare native modulo with GMP, including masks reaching the sign
    bit and negative inputs whose unsigned remainder cannot fit in the
    result.
  \tparam Type Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename Type>
bool
test_modulo() {
  const Type min = std::numeric_limits<Type>::min();
  const Type max = std::numeric_limits<Type>::max();
  const Type values[] = {min, static_cast<Type>(min + 1), -1, 0, 1, max};
  const unsigned int width
    = static_cast<unsigned int>(std::numeric_limits<Type>::digits) + 1;
  mpz_class limit;
  assign_r(limit, max, ROUND_NOT_NEEDED);
  for (Type x : values) {
    for (unsigned int exp = 0; exp <= width + 1; ++exp) {
      mpz_class expected;
      assign_r(expected, x, ROUND_NOT_NEEDED);
      mpz_fdiv_r_2exp(expected.get_mpz_t(), expected.get_mpz_t(), exp);
      Result expected_result = V_EQ;
      if (expected > limit) {
        expected = limit;
        expected_result = V_GT_SUP;
      }
      Type to;
      const Result result = umod_2exp_assign_r(to, x, exp, ROUND_DOWN);
      mpz_class actual;
      assign_r(actual, to, ROUND_NOT_NEEDED);
      if (result != expected_result || actual != expected) {
        nout << "unsigned modulo: width=" << width
             << ", x=" << static_cast<long long>(x) << ", exp=" << exp
             << ", expected=" << expected << ", actual=" << actual << endl;
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Preserve exact negative powers of two, overflow reporting and both
    rounding directions when native division discards low bits.
  \tparam Type Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
*/
template <typename Type>
bool
test_shifts() {
  const Type min = std::numeric_limits<Type>::min();
  const Type max = std::numeric_limits<Type>::max();
  const unsigned int exp
    = static_cast<unsigned int>(std::numeric_limits<Type>::digits);
  Type to;
  return mul_2exp_assign_r(to, Type(-1), exp, ROUND_DOWN) == V_EQ
    && to == min
    && mul_2exp_assign_r(to, Type(1), exp, ROUND_DOWN) == V_GT_SUP
    && to == max
    && mul_2exp_assign_r(to, min, 0, ROUND_DOWN) == V_EQ
    && to == min
    && div_2exp_assign_r(to, min, exp, ROUND_DOWN) == V_EQ
    && to == -1
    && div_2exp_assign_r(to, max, exp, ROUND_DOWN) == V_GT
    && to == 0
    && div_2exp_assign_r(to, Type(-1), 1, ROUND_DOWN) == V_GT
    && to == -1
    && div_2exp_assign_r(to, Type(-1), 1, ROUND_UP) == V_LT
    && to == 0;
}

// Check both the result relation and the value, including preservation of
// the destination when an overflowing result cannot be represented.
/*!
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
template <typename To, typename From>
bool
check_float_conversion(From from, Rounding_Dir dir,
                       Result expected_result, To expected) {
  To to = 42;
  const Result result = assign_r(to, from, dir);
  if (result != expected_result || to != expected) {
    nout << "floating conversion: integer digits="
         << std::numeric_limits<To>::digits
         << ", floating digits=" << std::numeric_limits<From>::digits
         << ", from=" << from << ", rounding=" << dir
         << ", expected=" << +expected << ", actual=" << +to
         << ", expected result=" << expected_result
         << ", actual result=" << result << endl;
    return false;
  }
  return true;
}

// Integer maxima may round outward when converted to floating point.
// Check the first overflowing power of two and the adjacent integer
// inside the range, as well as signed minima and negative overflow.
/*! @verifies PPL-SPEC-000242
    @verifies PPL-SPEC-000244 */
template <typename To, typename From>
bool
test_float_int_boundaries() {
  const To min = std::numeric_limits<To>::min();
  const To max = std::numeric_limits<To>::max();
  const From upper = std::ldexp(From(1), std::numeric_limits<To>::digits);
  const From inside = std::floor(std::nextafter(upper, From(0)));
  if (!check_float_conversion(upper, ROUND_DOWN, V_GT_SUP, max)
      || !check_float_conversion(inside, ROUND_DOWN, V_EQ,
                                static_cast<To>(inside))
      || !check_float_conversion(upper, ROUND_IGNORE,
                                V_LT_PLUS_INFINITY | V_UNREPRESENTABLE,
                                To(42)))
    return false;
  if (std::numeric_limits<To>::is_signed) {
    const From below = std::nextafter(-upper,
                                      -std::numeric_limits<From>::infinity());
    // A fractional value just below the minimum can round back into range.
    // Wider integer destinations can instead have a source spacing >= 1.
    const Result expected = std::ceil(below) == -upper ? V_LT : V_LT_INF;
    if (!check_float_conversion(-upper, ROUND_DOWN, V_EQ, min)
        || !check_float_conversion(below, ROUND_UP, expected, min))
      return false;
  }
  else if (!check_float_conversion(From(-1), ROUND_UP, V_LT_INF, To(0)))
    return false;

  // Reserved endpoints must also be excluded when their inward bounds
  // are not exactly representable in the floating-point type.
  Checked_Number<To, Extended_Number_Policy> extended;
  if (assign_r(extended, upper, ROUND_DOWN) != V_GT_SUP
      || extended.raw_value()
         != max - (std::numeric_limits<To>::is_signed ? 1 : 3))
    return false;
  return !std::numeric_limits<To>::is_signed
    || (assign_r(extended, -upper, ROUND_UP) == V_LT_INF
        && extended.raw_value() == min + 2);
}

/*!
  \brief Instantiates the already allocated float-to-integral boundary
    checker for every native integer destination.
  \tparam From Source scalar storage type.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
template <typename From>
bool
test_float_conversions() {
  return test_float_int_boundaries<signed char, From>()
    && test_float_int_boundaries<unsigned char, From>()
    && test_float_int_boundaries<short, From>()
    && test_float_int_boundaries<unsigned short, From>()
    && test_float_int_boundaries<int, From>()
    && test_float_int_boundaries<unsigned int, From>()
    && test_float_int_boundaries<long, From>()
    && test_float_int_boundaries<unsigned long, From>()
    && test_float_int_boundaries<long long, From>()
    && test_float_int_boundaries<unsigned long long, From>();
}

/*!
  \brief Use GMP floor/ceiling as an oracle, avoiding native arithmetic on
    values that may overflow. An unrepresentable result has no value to
    compare.
  \tparam Type Native integer storage type under test.
  \param exact Independent exact mathematical result.
  \param dir Rounding request passed to the operation under test.
  \param result Result code returned by the operation under test.
  \param computed Native value observed after the operation under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000165
  @verifies PPL-SPEC-000834
*/
template <typename Type>
bool
check_integer_result(const mpq_class& exact, Rounding_Dir dir,
                     Result result, Type computed) {
  mpz_class lower, upper, rounded;
  assign_r(lower, std::numeric_limits<Type>::min(), ROUND_NOT_NEEDED);
  assign_r(upper, std::numeric_limits<Type>::max(), ROUND_NOT_NEEDED);
  if (round_down(dir))
    mpz_fdiv_q(rounded.get_mpz_t(), exact.get_num_mpz_t(),
               exact.get_den_mpz_t());
  else
    mpz_cdiv_q(rounded.get_mpz_t(), exact.get_num_mpz_t(),
               exact.get_den_mpz_t());

  Result expected_result;
  if (rounded < lower) {
    expected_result = round_up(dir)
      ? V_LT_INF : V_GT_MINUS_INFINITY | V_UNREPRESENTABLE;
    rounded = lower;
  }
  else if (rounded > upper) {
    expected_result = round_down(dir)
      ? V_GT_SUP : V_LT_PLUS_INFINITY | V_UNREPRESENTABLE;
    rounded = upper;
  }
  else
    expected_result = exact == rounded ? V_EQ
      : (exact > rounded ? V_GT : V_LT);

  mpz_class actual;
  assign_r(actual, computed, ROUND_NOT_NEEDED);
  if (result != expected_result
      || ((expected_result & V_UNREPRESENTABLE) == 0 && actual != rounded)) {
    nout << "integer arithmetic: digits=" << std::numeric_limits<Type>::digits
         << ", signed=" << std::numeric_limits<Type>::is_signed
         << ", exact=" << exact << ", rounding=" << dir
         << ", expected=" << rounded << ", actual=" << actual
         << ", expected result=" << expected_result
         << ", actual result=" << result << endl;
    return false;
  }
  return true;
}

/*!
  \brief Conversion can overflow when rounding a fractional remainder even if
    its truncated integer part fits: test both ends and both directions.
  \tparam Type Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000163
  @verifies PPL-SPEC-000166
*/
template <typename Type>
bool
test_rational_int_boundaries() {
  mpz_class min, max;
  assign_r(min, std::numeric_limits<Type>::min(), ROUND_NOT_NEEDED);
  assign_r(max, std::numeric_limits<Type>::max(), ROUND_NOT_NEEDED);
  const mpq_class half(1, 2);
  const mpq_class values[] = {
    min - 3*half, min - half, min, min + half,
    -half, 0, half, max - half, max, max + half, max + 3*half
  };
  const Rounding_Dir directions[] = {
    ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION
  };
  for (const mpq_class& value : values) {
    for (Rounding_Dir dir : directions) {
      Type to = 42;
      const Result result = assign_r(to, value, dir);
      if (!check_integer_result(value, dir, result, to))
        return false;
    }
  }
  return true;
}

/*!
  \brief Exercise both directions independently: the minimum signed integer
    has a magnitude that only fits in the corresponding unsigned type.
  \tparam Type Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
  @verifies PPL-SPEC-000261
  @verifies PPL-SPEC-000091
*/
template <typename Type>
bool
test_gmp_int_boundaries() {
  const Type min = std::numeric_limits<Type>::min();
  const Type max = std::numeric_limits<Type>::max();
  const Type values[] = {min, static_cast<Type>(min + 1), -1, 0, 1, max};
  mpz_class limit = 1;
  mpz_mul_2exp(limit.get_mpz_t(), limit.get_mpz_t(),
               std::numeric_limits<Type>::digits);
  const mpz_class expected[] = {-limit, -limit + 1, -1, 0, 1, limit - 1};
  for (unsigned int i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
    mpz_class integer;
    mpq_class rational;
    Type to = 42;
    if (assign_r(integer, values[i], ROUND_NOT_NEEDED) != V_EQ
        || integer != expected[i]
        || assign_r(rational, values[i], ROUND_NOT_NEEDED) != V_EQ
        || rational != expected[i]
        || assign_r(to, expected[i], ROUND_DOWN) != V_EQ
        || to != values[i]) {
      nout << "GMP conversion: digits=" << std::numeric_limits<Type>::digits
           << ", expected=" << expected[i] << ", integer=" << integer
           << ", rational=" << rational << ", actual=" << +to << endl;
      return false;
    }
  }

  // Extended numbers reserve native endpoints for infinities and NaN.
  Checked_Number<Type, Extended_Number_Policy> extended;
  return assign_r(extended, expected[0], ROUND_UP) == V_LT_INF
    && extended.raw_value() == min + 2
    && assign_r(extended, expected[1], ROUND_UP) == V_LT_INF
    && extended.raw_value() == min + 2
    && assign_r(extended, expected[5], ROUND_DOWN) == V_GT_SUP
    && extended.raw_value() == max - 1;
}

/*!
  \brief Cover all sign combinations, cancellation, zero, and overflow next
    to native bounds. GMP computes the exact answers without native overflow.
  \tparam Type Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
template <typename Type>
bool
test_signed_arithmetic() {
  const Type values[] = {
    std::numeric_limits<Type>::min(), -2, -1, 0, 1, 2,
    std::numeric_limits<Type>::max()
  };
  const Rounding_Dir directions[] = {
    ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION
  };
  for (Type x : values) {
    for (Type y : values) {
      mpz_class gx, gy;
      assign_r(gx, x, ROUND_NOT_NEEDED);
      assign_r(gy, y, ROUND_NOT_NEEDED);
      for (Rounding_Dir dir : directions) {
        Type to = 42;
        Result result = add_assign_r(to, x, y, dir);
        if (!check_integer_result(mpq_class(gx + gy), dir, result, to)) {
          nout << "addition: " << gx << ", " << gy << endl;
          return false;
        }
        to = 42;
        result = sub_assign_r(to, x, y, dir);
        if (!check_integer_result(mpq_class(gx - gy), dir, result, to)) {
          nout << "subtraction: " << gx << ", " << gy << endl;
          return false;
        }
        to = 42;
        result = mul_assign_r(to, x, y, dir);
        if (!check_integer_result(mpq_class(gx * gy), dir, result, to)) {
          nout << "multiplication: " << gx << ", " << gy << endl;
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief GMP's integer square root supplies independent floor and remainder
    values; a nonzero remainder puts the exact root strictly between the two
    consecutive integer bounds. No native square can overflow here.
  \tparam Type Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000840
*/
template <typename Type>
bool
check_native_square_roots() {
  using Number = Checked_Number<Type, Check_Overflow_Policy<Type>>;
  const Type values[] = {0, 1, 2, 3, 4, 8, 9, 15, 16, 17,
                         std::numeric_limits<Type>::max()};
  for (Type source : values) {
    mpz_class exact, floor, remainder;
    assign_r(exact, source, ROUND_NOT_NEEDED);
    mpz_sqrtrem(floor.get_mpz_t(), remainder.get_mpz_t(), exact.get_mpz_t());
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                             ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION}) {
      Number output;
      const Result result = sqrt_assign_r(output, source, dir);
      mpz_class actual;
      assign_r(actual, output.raw_value(), ROUND_NOT_NEEDED);
      const mpz_class expected = remainder == 0 || dir == ROUND_IGNORE
        || round_down(dir) ? floor : mpz_class(floor + 1);
      const Result relation = dir == ROUND_IGNORE ? V_GE
        : remainder == 0 ? V_EQ : round_up(dir) ? V_LT : V_GT;
      if (result != relation || actual != expected) {
        nout << "native square root: source=" << exact << ", dir=" << dir
             << ", actual=" << actual << "/" << result
             << ", expected=" << expected << "/" << relation << endl;
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Uses GMP root and remainder to check both native integer square-root
    bounds.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000840
*/
bool
native_square_root_bounds() {
  return check_native_square_roots<signed char>()
    && check_native_square_roots<unsigned char>()
    && check_native_square_roots<long long>()
    && check_native_square_roots<unsigned long long>();
}

/*!
  \brief Unknown numerical results have no finite payload contract. Check
    their class and directed cause before asking the existing value oracle to
    read a successfully represented finite result.
  \tparam Type Native integer storage type under test.
  \param output Observed destination whose value and result status are
    checked.
  \param exact Independent exact mathematical result.
  \param dir Rounding request passed to the operation under test.
  \param result Result code returned by the operation under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
template <typename Type>
bool
check_accumulator_result(
  const Checked_Number<Type, Check_Overflow_Policy<Type>>& output,
  const mpq_class& exact, Rounding_Dir dir, Result result) {
  if (result_class(result) == VC_NAN) {
    return false;
  }
  if (!result_representable(result)) {
    mpz_class low, high;
    assign_r(low, std::numeric_limits<Type>::min(), ROUND_NOT_NEEDED);
    assign_r(high, std::numeric_limits<Type>::max(), ROUND_NOT_NEEDED);
    return (round_down(dir) && exact < low
            && result == (V_GT_MINUS_INFINITY | V_UNREPRESENTABLE))
      || (round_up(dir) && exact > high
          && result == (V_LT_PLUS_INFINITY | V_UNREPRESENTABLE));
  }
  return check_integer_result(exact, dir, result, output.raw_value());
}

/*!
  \brief Keep the product representable to test the final accumulator
    operation independently. GMP supplies exact answers at both native
    endpoints.
  \tparam Type Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
template <typename Type>
bool
check_native_accumulator_bounds() {
  using Number = Checked_Number<Type, Check_Overflow_Policy<Type>>;
  const Type accumulators[] = {std::numeric_limits<Type>::min(), 0, 1,
                                std::numeric_limits<Type>::max()};
  const Type products[][2] = {{0, 7}, {1, 1}, {3, 4}};
  for (Type accumulator : accumulators) {
    for (const auto& [left, right] : products) {
      mpz_class initial, x, y;
      assign_r(initial, accumulator, ROUND_NOT_NEEDED);
      assign_r(x, left, ROUND_NOT_NEEDED);
      assign_r(y, right, ROUND_NOT_NEEDED);
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
        for (bool subtract : {false, true}) {
          Number output;
          assign_r(output, accumulator, ROUND_NOT_NEEDED);
          const Result result = subtract
            ? sub_mul_assign_r(output, left, right, dir)
            : add_mul_assign_r(output, left, right, dir);
          const mpq_class exact = subtract ? mpq_class(initial - x*y)
                                           : mpq_class(initial + x*y);
          if (!check_accumulator_result(output, exact, dir, result)) {
            nout << "native accumulator: subtract=" << subtract
                 << ", initial=" << initial << ", operands=" << x << ", "
                 << y << endl;
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Checks accumulated products against an exact oracle, including the
    explicitly permitted conservative intermediate-overflow causes.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
bool
native_accumulator_bounds() {
  return check_native_accumulator_bounds<signed char>()
    && check_native_accumulator_bounds<unsigned char>()
    && check_native_accumulator_bounds<long long>()
    && check_native_accumulator_bounds<unsigned long long>();
}

/*!
  \brief Cancellation after an overflowing intermediate product may yield an
    explicit unknown cause. Check that conservative diagnostic without
    imposing it on an implementation able to supply a precise safe bound.
  \tparam Type Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
template <typename Type>
bool
check_native_accumulator_unknown_causes() {
  using Number = Checked_Number<Type, Check_Overflow_Policy<Type>>;
  const Type low = std::numeric_limits<Type>::min();
  const Type high = std::numeric_limits<Type>::max();
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
    for (bool subtract : {false, true}) {
      for (bool negative_product : {false, true}) {
        const Type initial = negative_product ? high : low;
        const Type operand = negative_product ? low : high;
        mpz_class accumulator, product;
        assign_r(accumulator, initial, ROUND_NOT_NEEDED);
        assign_r(product, operand, ROUND_NOT_NEEDED);
        product *= 2;
        const mpq_class exact = subtract ? mpq_class(accumulator - product)
                                         : mpq_class(accumulator + product);
        Number output;
        assign_r(output, initial, ROUND_NOT_NEEDED);
        const Result result = subtract
          ? sub_mul_assign_r(output, operand, Type(2), dir)
          : add_mul_assign_r(output, operand, Type(2), dir);
        const Result unknown = negative_product ? V_UNKNOWN_NEG_OVERFLOW
                                                : V_UNKNOWN_POS_OVERFLOW;
        if (result != unknown && result != (unknown | V_UNREPRESENTABLE)
            && !check_accumulator_result(output, exact, dir, result)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Checks accumulated products against an exact oracle, including the
    explicitly permitted conservative intermediate-overflow causes.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
bool
native_accumulator_unknown_causes() {
  return check_native_accumulator_unknown_causes<signed char>()
    && check_native_accumulator_unknown_causes<long long>();
}


/*!
  \brief Form every expected power/result in GMP. Checking the Result before
    the payload also covers directed overflow without imposing value
    retention.
  \tparam T Scalar or element type selected for this control.
  \param multiply Also exercise binary multiplication in addition to power
    offsets.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000837
*/
template <typename T>
bool
check_native_power_offsets(bool multiply) {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const unsigned width = std::numeric_limits<T>::digits
    + (std::numeric_limits<T>::is_signed ? 1 : 0);
  const std::array<unsigned, 4> exponents = {{0, width-2, width-1, width}};
  std::vector<T> values = {std::numeric_limits<T>::min(), T(0), T(1),
                          std::numeric_limits<T>::max()};
  if constexpr (std::numeric_limits<T>::is_signed)
    values.push_back(T(-1));
  for (unsigned exponent : exponents) {
    mpz_class power = 1;
    power <<= exponent;
    for (T x : values) {
      mpz_class exact_x;
      assign_r(exact_x, x, ROUND_NOT_NEEDED);
      for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                               ROUND_UP | ROUND_STRICT_RELATION}) {
        Number output;
        if (assign_r(output, T(7), ROUND_NOT_NEEDED) != V_EQ)
          return false;
        Result result = add_2exp_assign_r(output, x, exponent, dir);
        if (!check_accumulator_result(output, mpq_class(exact_x+power),
                                      dir, result))
          return false;
        result = sub_2exp_assign_r(output, x, exponent, dir);
        if (!check_accumulator_result(output, mpq_class(exact_x-power),
                                      dir, result))
          return false;
        if (multiply) {
          result = mul_2exp_assign_r(output, x, exponent, dir);
          if (!check_accumulator_result(output, mpq_class(exact_x*power),
                                        dir, result))
            return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Exercises native addition/subtraction/multiplication by powers of
    two, with checked endpoints or admitted unchecked inputs; it does not
    test dyadic division.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000837
*/
bool
native_signed_power_offsets() {
  return check_native_power_offsets<signed char>(false)
    && check_native_power_offsets<short>(false)
    && check_native_power_offsets<int>(false)
    && check_native_power_offsets<long long>(false);
}

/*!
  \brief Exercises native addition/subtraction/multiplication by powers of
    two, with checked endpoints or admitted unchecked inputs; it does not
    test dyadic division.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000837
*/
bool
native_unsigned_binary_scales() {
  return check_native_power_offsets<unsigned char>(true)
    && check_native_power_offsets<unsigned short>(true)
    && check_native_power_offsets<unsigned int>(true)
    && check_native_power_offsets<unsigned long long>(true);
}

/*!
  \brief Transparent arithmetic has no overflow detection. These inputs keep
    both the mathematical result and the native expression representable, and
    never shift a signed one into its sign bit or use an exponent at/above
    the width.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000837
*/
template <typename T>
bool
check_valid_unchecked_binary_scales() {
  using Number = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;
  const unsigned width = std::numeric_limits<T>::digits
    + (std::numeric_limits<T>::is_signed ? 1 : 0);
  mpz_class low, high;
  assign_r(low, std::numeric_limits<T>::min(), ROUND_NOT_NEEDED);
  assign_r(high, std::numeric_limits<T>::max(), ROUND_NOT_NEEDED);
  for (unsigned exponent : {0U, width-2}) {
    mpz_class power = 1;
    power <<= exponent;
    // These translated endpoints give exact finite results at both ends of
    // the range, independently of native promotion or narrowing arithmetic.
    for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE}) {
      Number input, output;
      const auto equals_literal = [&](Result result,
                                      const mpz_class& expected) {
        if (result != V_EQ)
          return false;
        mpz_class observed;
        assign_r(observed, output.raw_value(), ROUND_NOT_NEEDED);
        return observed == expected;
      };
      if (assign_r(input, low, ROUND_NOT_NEEDED) != V_EQ
          || !equals_literal(add_2exp_assign_r(output, input, exponent, dir),
                              mpz_class(low+power))
          || assign_r(input, mpz_class(high-power), ROUND_NOT_NEEDED) != V_EQ
          || !equals_literal(add_2exp_assign_r(output, input, exponent, dir),
                              high)
          || assign_r(input, mpz_class(low+power), ROUND_NOT_NEEDED) != V_EQ
          || !equals_literal(sub_2exp_assign_r(output, input, exponent, dir),
                              low)
          || assign_r(input, high, ROUND_NOT_NEEDED) != V_EQ
          || !equals_literal(sub_2exp_assign_r(output, input, exponent, dir),
                              mpz_class(high-power))
          || assign_r(input, T(1), ROUND_NOT_NEEDED) != V_EQ
          || !equals_literal(mul_2exp_assign_r(output, input, exponent, dir),
                              power))
        return false;
    }
  }
  return true;
}

/*!
  \brief Exercises native addition/subtraction/multiplication by powers of
    two, with checked endpoints or admitted unchecked inputs; it does not
    test dyadic division.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000837
*/
bool
valid_unchecked_binary_scales() {
  return check_valid_unchecked_binary_scales<signed char>()
    && check_valid_unchecked_binary_scales<unsigned char>()
    && check_valid_unchecked_binary_scales<short>()
    && check_valid_unchecked_binary_scales<unsigned short>()
    && check_valid_unchecked_binary_scales<int>()
    && check_valid_unchecked_binary_scales<unsigned int>()
    && check_valid_unchecked_binary_scales<long long>()
    && check_valid_unchecked_binary_scales<unsigned long long>();
}

/*!
  \brief Construct x = q*2^e+r, 0 <= r < 2^e. The literal q is the floor,
    independently of the binary-division routine under test.
  @verifies PPL-SPEC-000515
*/
using GMP_Binary_Number
  = Checked_Number<mpz_class, Check_Overflow_Policy<mpz_class>>;

/*!
  \brief Checks exact integer binary multiplication and directed division
    against independent GMP quotient/remainder values, including
    alias/history cases.
  \param output Observed destination whose value and result status are
    checked.
  \param result Result code returned by the operation under test.
  \param expected Independent expected value used for comparison.
  \param numerator Exact dividend used by the independent quotient model.
  \param exponent Exponent of the exact power of two.
  \param direction Rounding request passed to the operation under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000515
*/
bool
check_gmp_binary_observation(const GMP_Binary_Number& output, Result result,
                             const mpz_class& expected,
                             const mpz_class& numerator, unsigned exponent,
                             Rounding_Dir direction) {
  if (result_class(result) != VC_NORMAL || result_overflow(result) != 0
      || (result & V_UNREPRESENTABLE) != 0)
    return false;
  const mpz_class power = mpz_class(1) << exponent;
  const mpz_class difference = numerator - expected*power;
  const Result_Relation exact_relation
    = difference == 0 ? VR_EQ : (difference > 0 ? VR_GT : VR_LT);
  const unsigned relation = static_cast<unsigned>(result_relation(result));
  bool ok = output.raw_value() == expected
    && (relation & static_cast<unsigned>(exact_relation)) != 0;
  if (round_strict_relation(direction))
    ok &= relation == static_cast<unsigned>(exact_relation);
  if (!ok)
    nout << "binary GMP division: exponent=" << exponent
         << ", direction=" << direction << ", numerator=" << numerator
         << ", expected=" << expected << ", output=" << output.raw_value()
         << ", result=" << result << endl;
  return ok;
}

/*!
  \brief Checks exact integer binary multiplication and directed division
    against independent GMP quotient/remainder values, including
    alias/history cases.
  \param floor Independently calculated lower integral bound.
  \param remainder Independent residue in the half-open binary modulus cell.
  \param exponent Exponent of the exact power of two.
  \param alias Whether the destination reuses the source object.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000515
*/
bool
check_gmp_binary_cell(const mpz_class& floor, const mpz_class& remainder,
                      unsigned exponent, bool alias = false) {
  const mpz_class power = mpz_class(1) << exponent;
  if (remainder < 0 || remainder >= power)
    return false;
  const mpz_class numerator = floor*power + remainder;
  const mpz_class ceiling = floor + (remainder != 0 ? 1 : 0);
  const mpz_class truncated
    = numerator < 0 && remainder != 0 ? ceiling : floor;
  std::vector<Rounding_Dir> directions = {
    ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
    ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE
  };
  if (remainder == 0)
    directions.push_back(ROUND_NOT_NEEDED);
  for (Rounding_Dir direction : directions) {
    GMP_Binary_Number input;
    GMP_Binary_Number output;
    if (assign_r(input, numerator, ROUND_NOT_NEEDED) != V_EQ)
      return false;
    const Result result = alias
      ? div_2exp_assign_r(input, input, exponent, direction)
      : div_2exp_assign_r(output, input, exponent, direction);
    const mpz_class& expected = round_not_requested(direction) ? truncated
      : (round_down(direction) ? floor : ceiling);
    if (!check_gmp_binary_observation(alias ? input : output, result,
                                      expected, numerator, exponent,
                                      direction)
        || (!alias && input.raw_value() != numerator))
      return false;
  }
  return true;
}

/*!
  \brief Checks exact integer binary multiplication and directed division
    against independent GMP quotient/remainder values, including
    alias/history cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000515
*/
bool
gmp_binary_zero_exponent_identity() {
  for (int value : {-13, -1, 0, 1, 13})
    if (!check_gmp_binary_cell(mpz_class(value), mpz_class(0), 0))
      return false;
  return true;
}

/*!
  \brief Checks exact integer binary multiplication and directed division
    against independent GMP quotient/remainder values, including
    alias/history cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000515
*/
bool
gmp_binary_positive_residue_rounding() {
  for (unsigned exponent : {3U, 7U}) {
    const mpz_class power = mpz_class(1) << exponent;
    const std::array<mpz_class, 3> remainders
      = {{mpz_class(1), power/2, power-1}};
    for (int quotient : {0, 1, 5})
      for (const mpz_class& remainder : remainders)
        if (!check_gmp_binary_cell(mpz_class(quotient), remainder, exponent))
          return false;
  }
  return true;
}

/*!
  \brief Checks exact integer binary multiplication and directed division
    against independent GMP quotient/remainder values, including
    alias/history cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000515
*/
bool
gmp_binary_negative_residue_rounding() {
  for (unsigned exponent : {3U, 7U}) {
    const mpz_class power = mpz_class(1) << exponent;
    const std::array<mpz_class, 3> remainders
      = {{mpz_class(1), power/2, power-1}};
    for (int quotient : {-6, -2, -1})
      for (const mpz_class& remainder : remainders)
        if (!check_gmp_binary_cell(mpz_class(quotient), remainder, exponent))
          return false;
  }
  return true;
}

/*!
  \brief Checks exact integer binary multiplication and directed division
    against independent GMP quotient/remainder values, including
    alias/history cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000515
*/
bool
gmp_binary_zero_neighbor_cutoffs() {
  for (unsigned exponent : {1U, 31U, 257U}) {
    const mpz_class power = mpz_class(1) << exponent;
    if (!check_gmp_binary_cell(mpz_class(-1), power-1, exponent)
        || !check_gmp_binary_cell(mpz_class(0), mpz_class(0), exponent)
        || !check_gmp_binary_cell(mpz_class(0), mpz_class(1), exponent))
      return false;
  }
  return true;
}

/*!
  \brief Checks exact integer binary multiplication and directed division
    against independent GMP quotient/remainder values, including
    alias/history cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000515
*/
bool
gmp_binary_large_exact_multiples() {
  const mpz_class magnitude = (mpz_class(1) << 211) + 17;
  for (unsigned exponent : {1U, 130U, 257U})
    for (int sign : {-1, 1})
      if (!check_gmp_binary_cell(sign*magnitude, mpz_class(0), exponent))
        return false;
  return true;
}

/*!
  \brief Checks exact integer binary multiplication and directed division
    against independent GMP quotient/remainder values, including
    alias/history cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000515
*/
bool
gmp_binary_large_fractional_quotients() {
  const mpz_class magnitude = (mpz_class(1) << 211) + 17;
  for (unsigned exponent : {130U, 257U}) {
    const mpz_class power = mpz_class(1) << exponent;
    const std::array<mpz_class, 3> remainders
      = {{mpz_class(1), power/2, power-1}};
    for (int sign : {-1, 1})
      for (const mpz_class& remainder : remainders)
        if (!check_gmp_binary_cell(sign*magnitude, remainder, exponent))
          return false;
  }
  return true;
}

/*!
  \brief Checks exact integer binary multiplication and directed division
    against independent GMP quotient/remainder values, including
    alias/history cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000515
*/
bool
gmp_binary_division_aliases() {
  for (int quotient : {-6, -1, 0, 5})
    for (int remainder : {0, 1, 7})
      if (!check_gmp_binary_cell(mpz_class(quotient), mpz_class(remainder),
                                 3, true))
        return false;
  return true;
}

/*!
  \brief Checks exact integer binary multiplication and directed division
    against independent GMP quotient/remainder values, including
    alias/history cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000515
*/
bool
gmp_binary_sequential_rounding_history() {
  struct Case {
    int input;
    Rounding_Dir first;
    Rounding_Dir second;
    int middle;
    int final;
  };
  const Case cases[] = {
    {13, ROUND_DOWN | ROUND_STRICT_RELATION,
     ROUND_DOWN | ROUND_STRICT_RELATION, 3, 1},
    {-13, ROUND_DOWN | ROUND_STRICT_RELATION,
     ROUND_DOWN | ROUND_STRICT_RELATION, -4, -2},
    {13, ROUND_UP | ROUND_STRICT_RELATION,
     ROUND_UP | ROUND_STRICT_RELATION, 4, 2},
    {-13, ROUND_UP | ROUND_STRICT_RELATION,
     ROUND_UP | ROUND_STRICT_RELATION, -3, -1},
    {13, ROUND_IGNORE, ROUND_IGNORE, 3, 1},
    {-13, ROUND_IGNORE, ROUND_IGNORE, -3, -1},
    {13, ROUND_UP | ROUND_STRICT_RELATION,
     ROUND_DOWN | ROUND_STRICT_RELATION, 4, 2},
    {-13, ROUND_DOWN | ROUND_STRICT_RELATION,
     ROUND_UP | ROUND_STRICT_RELATION, -4, -2}
  };
  for (const Case& c : cases) {
    GMP_Binary_Number value;
    if (assign_r(value, mpz_class(c.input), ROUND_NOT_NEEDED) != V_EQ)
      return false;
    Result result = div_2exp_assign_r(value, value, 2, c.first);
    if (!check_gmp_binary_observation(value, result, mpz_class(c.middle),
                                      mpz_class(c.input), 2, c.first))
      return false;
    result = div_2exp_assign_r(value, value, 1, c.second);
    if (!check_gmp_binary_observation(value, result, mpz_class(c.final),
                                      mpz_class(c.middle), 1, c.second))
      return false;
    result = mul_2exp_assign_r(value, value, 3, ROUND_NOT_NEEDED);
    if (result_class(result) != VC_NORMAL || result_overflow(result) != 0
        || (result & V_UNREPRESENTABLE) != 0
        || value.raw_value() != mpz_class(c.final)*8
        || (static_cast<unsigned>(result_relation(result))
            & static_cast<unsigned>(VR_EQ)) == 0)
      return false;
  }
  return true;
}

/*!
  \brief Uses only representable literal products with checking disabled,
    testing exact values and alias/source preservation.
  \tparam T Scalar or element type selected for this control.
  \param signed_values Whether the reference family includes negative values.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
*/
template <typename T>
bool
unchecked_literal_products(bool signed_values) {
  using Number = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;
  struct Product { int x; int y; int exact; };
  const std::array<Product, 7> cases = {{
    {-13, -7, 91}, {-13, 7, -91}, {13, -7, -91},
    {13, 7, 91}, {-13, 0, 0}, {0, -7, 0}, {1, -1, -1}
  }};
  const std::array<Product, 5> unsigned_cases = {{
    {13, 7, 91}, {7, 13, 91}, {13, 0, 0}, {0, 13, 0}, {1, 1, 1}
  }};
  const auto check = [](const Product& c) {
    Number x, y, result;
    if (assign_r(x, c.x, ROUND_NOT_NEEDED) != V_EQ
        || assign_r(y, c.y, ROUND_NOT_NEEDED) != V_EQ)
      return false;
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_NOT_NEEDED}) {
      if (mul_assign_r(result, x, y, dir) != V_EQ
          || result.raw_value() != static_cast<T>(c.exact)
          || x.raw_value() != static_cast<T>(c.x)
          || y.raw_value() != static_cast<T>(c.y))
        return false;
    }
    return true;
  };
  if (signed_values) {
    for (const Product& c : cases)
      if (!check(c))
        return false;
  }
  else {
    for (const Product& c : unsigned_cases)
      if (!check(c))
        return false;
  }
  return true;
}

/*!
  \brief Uses only representable literal products with checking disabled,
    testing exact values and alias/source preservation.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
*/
bool
unchecked_signed_literal_products() {
  return unchecked_literal_products<signed char>(true)
    && unchecked_literal_products<short>(true)
    && unchecked_literal_products<int>(true)
    && unchecked_literal_products<long>(true)
    && unchecked_literal_products<long long>(true);
}

/*!
  \brief Uses only representable literal products with checking disabled,
    testing exact values and alias/source preservation.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
*/
bool
unchecked_unsigned_literal_products() {
  return unchecked_literal_products<unsigned char>(false)
    && unchecked_literal_products<unsigned short>(false)
    && unchecked_literal_products<unsigned int>(false)
    && unchecked_literal_products<unsigned long>(false)
    && unchecked_literal_products<unsigned long long>(false);
}

/*!
  \brief Checks unsigned multiplication at native range limits and the
    documented checked range status.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
template <typename T>
bool
unsigned_product_boundaries() {
  const T maximum = std::numeric_limits<T>::max();
  const std::array<std::pair<T, T>, 6> cases = {{
    {T(0), maximum}, {maximum, T(0)}, {T(0), T(0)},
    {T(5), T(7)}, {maximum, T(1)}, {maximum, T(2)}
  }};
  for (const auto& c : cases) {
    const mpz_class x(std::to_string(c.first));
    const mpz_class y(std::to_string(c.second));
    for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION}) {
      T actual = 42;
      const Result r = mul_assign_r(actual, c.first, c.second, dir);
      if (!check_integer_result(mpq_class(x*y), dir, r, actual))
        return false;
    }
  }
  return true;
}

/*!
  \brief Checks unsigned multiplication at native range limits and the
    documented checked range status.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
bool
checked_unsigned_product_boundaries() {
  return unsigned_product_boundaries<unsigned char>()
    && unsigned_product_boundaries<unsigned short>()
    && unsigned_product_boundaries<unsigned int>()
    && unsigned_product_boundaries<unsigned long>()
    && unsigned_product_boundaries<unsigned long long>();
}

/*!
  \brief Exercises admitted exact quotient by minus one without overflowing
    the native minimum.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
*/
template <typename T>
bool
unchecked_negating_divisor() {
  using Number = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;
  Number divisor;
  if (assign_r(divisor, -1, ROUND_NOT_NEEDED) != V_EQ)
    return false;
  for (int literal : {-13, -1, 0, 1, 13}) {
    Number source, result;
    if (assign_r(source, literal, ROUND_NOT_NEEDED) != V_EQ)
      return false;
    for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION,
                             ROUND_NOT_NEEDED}) {
      const Result r = div_assign_r(result, source, divisor, dir);
      // ROUND_NOT_NEEDED permits lazy relation information in release builds.
      if (result_class(r) != VC_NORMAL
          || (result_relation(r) & VR_EQ) == 0
          || (!round_not_requested(dir) && r != V_EQ)
          || result.raw_value() != -literal || source.raw_value() != literal)
        return false;
    }
  }
  return true;
}

/*!
  \brief Exercises admitted exact quotient by minus one without overflowing
    the native minimum.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
*/
bool
unchecked_signed_exact_divisor_minus_one() {
  return unchecked_negating_divisor<signed char>()
    && unchecked_negating_divisor<short>()
    && unchecked_negating_divisor<int>()
    && unchecked_negating_divisor<long>()
    && unchecked_negating_divisor<long long>();
}

/*!
  \brief Checks the explicit truncation-toward-zero convention for delegated
    native division.
  \tparam T Scalar or element type selected for this control.
  \param signed_values Whether the reference family includes negative values.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000832
*/
template <typename T>
bool
ignored_quotient_cells(bool signed_values) {
  struct Cell { int x; int y; int truncated; };
  const std::array<Cell, 6> signed_cases = {{
    {-13, 5, -2}, {13, -5, -2}, {-13, -5, 2},
    {13, 5, 2}, {0, 5, 0}, {-15, 5, -3}
  }};
  const std::array<Cell, 4> unsigned_cases = {{
    {13, 5, 2}, {15, 5, 3}, {0, 5, 0}, {3, 7, 0}
  }};
  const auto check = [](const Cell& c) {
    using Number = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;
    Number x, y, result;
    if (assign_r(x, c.x, ROUND_NOT_NEEDED) != V_EQ
        || assign_r(y, c.y, ROUND_NOT_NEEDED) != V_EQ)
      return false;
    const Result r = div_assign_r(result, x, y, ROUND_IGNORE);
    const mpq_class exact = mpq_class(c.x)/c.y;
    const Result_Relation truth = exact == c.truncated ? VR_EQ
      : exact > c.truncated ? VR_GT : VR_LT;
    return result_class(r) == VC_NORMAL
      && (r & (V_UNREPRESENTABLE | V_OVERFLOW)) == 0
      && (result_relation(r) & truth) != 0
      && result.raw_value() == static_cast<T>(c.truncated)
      && x.raw_value() == static_cast<T>(c.x)
      && y.raw_value() == static_cast<T>(c.y);
  };
  if (signed_values) {
    for (const Cell& c : signed_cases)
      if (!check(c))
        return false;
  }
  else {
    for (const Cell& c : unsigned_cases)
      if (!check(c))
        return false;
  }
  return true;
}

/*!
  \brief Checks the explicit truncation-toward-zero convention for delegated
    native division.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000832
*/
bool
signed_native_ignored_quotient_cells() {
  return ignored_quotient_cells<signed char>(true)
    && ignored_quotient_cells<short>(true)
    && ignored_quotient_cells<int>(true)
    && ignored_quotient_cells<long>(true)
    && ignored_quotient_cells<long long>(true);
}

/*!
  \brief Checks the explicit truncation-toward-zero convention for delegated
    native division.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000832
*/
bool
unsigned_native_ignored_quotient_cells() {
  return ignored_quotient_cells<unsigned char>(false)
    && ignored_quotient_cells<unsigned short>(false)
    && ignored_quotient_cells<unsigned int>(false)
    && ignored_quotient_cells<unsigned long>(false)
    && ignored_quotient_cells<unsigned long long>(false);
}

/*!
  \brief Checks delegated dyadic integer quotient behavior at both native
    bounds.
  \tparam T Scalar or element type selected for this control.
  \param signed_values Whether the reference family includes negative values.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000838
*/
template <typename T>
bool
ignored_dyadic_bounds(bool signed_values) {
  using Number = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;
  struct Cell { int numerator; unsigned exponent; int lower; int upper; };
  const std::array<Cell, 6> cells = {{
    {13, 1, 6, 7}, {13, 2, 3, 4}, {13, 3, 1, 2},
    {-13, 1, -7, -6}, {-13, 2, -4, -3}, {-13, 3, -2, -1}
  }};
  for (const Cell& c : cells) {
    if (!signed_values && c.numerator < 0)
      continue;
    Number source, result;
    if (assign_r(source, c.numerator, ROUND_NOT_NEEDED) != V_EQ)
      return false;
    const Result r = div_2exp_assign_r(result, source, c.exponent, ROUND_IGNORE);
    const auto actual = result.raw_value();
    const mpq_class exact(c.numerator, 1U << c.exponent);
    const mpq_class observed(std::to_string(actual));
    const Result_Relation truth = exact == observed ? VR_EQ
      : exact > observed ? VR_GT : VR_LT;
    if (result_class(r) != VC_NORMAL
        || (r & (V_UNREPRESENTABLE | V_OVERFLOW)) != 0
        || (result_relation(r) & truth) == 0
        || observed < c.lower || observed > c.upper
        || source.raw_value() != static_cast<T>(c.numerator))
      return false;
  }
  return true;
}

/*!
  \brief Checks delegated dyadic integer quotient behavior at both native
    bounds.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000838
*/
bool
signed_ignored_dyadic_bounds() {
  return ignored_dyadic_bounds<signed char>(true)
    && ignored_dyadic_bounds<short>(true)
    && ignored_dyadic_bounds<int>(true)
    && ignored_dyadic_bounds<long>(true)
    && ignored_dyadic_bounds<long long>(true);
}

/*!
  \brief Checks delegated dyadic integer quotient behavior at both native
    bounds.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000838
*/
bool
unsigned_ignored_dyadic_bounds() {
  return ignored_dyadic_bounds<unsigned char>(false)
    && ignored_dyadic_bounds<unsigned short>(false)
    && ignored_dyadic_bounds<unsigned int>(false)
    && ignored_dyadic_bounds<unsigned long>(false)
    && ignored_dyadic_bounds<unsigned long long>(false);
}

/*!
  \brief Exercises representable negative power-of-two products with overflow
    checking disabled.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000837
*/
template <typename T>
bool
unchecked_negative_binary_products() {
  using Number = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;
  for (int literal : {-13, -1}) {
    Number source, result;
    if (assign_r(source, literal, ROUND_NOT_NEEDED) != V_EQ)
      return false;
    for (unsigned exponent : {0U, 1U, 2U, 3U}) {
      // The largest magnitude is104, within even the signed-char range.
      const mpz_class expected = mpz_class(literal) * (mpz_class(1) << exponent);
      const Result r
        = mul_2exp_assign_r(result, source, exponent, ROUND_NOT_NEEDED);
      const mpz_class observed(std::to_string(result.raw_value()));
      if (r != V_EQ || observed != expected
          || source.raw_value() != literal)
        return false;
    }
  }
  return true;
}

/*!
  \brief Exercises representable negative power-of-two products with overflow
    checking disabled.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000837
*/
bool
unchecked_negative_binary_scaling() {
  return unchecked_negative_binary_products<signed char>()
    && unchecked_negative_binary_products<short>()
    && unchecked_negative_binary_products<int>()
    && unchecked_negative_binary_products<long>()
    && unchecked_negative_binary_products<long long>();
}

/*!
  \brief Checks delegated rational-to-integral truncation and result-relation
    requests.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000164
*/
template <typename T>
bool
ignored_rational_integral_cells() {
  struct Cell { int numerator; unsigned denominator; int truncated; };
  const std::array<Cell, 7> cells = {{
    {-13, 4, -3}, {-1, 2, 0}, {0, 1, 0}, {1, 2, 0},
    {13, 4, 3}, {-12, 4, -3}, {12, 4, 3}
  }};
  for (const Cell& c : cells) {
    const mpq_class source(c.numerator, c.denominator);
    T result = 42;
    const Result r = assign_r(result, source, ROUND_IGNORE);
    const Result_Relation truth = source == c.truncated ? VR_EQ
      : source > c.truncated ? VR_GT : VR_LT;
    if (result_class(r) != VC_NORMAL
        || (r & (V_UNREPRESENTABLE | V_OVERFLOW)) != 0
        || (result_relation(r) & truth) == 0 || result != c.truncated
        || source != mpq_class(c.numerator, c.denominator))
      return false;
  }
  return true;
}

/*!
  \brief Checks delegated rational-to-integral truncation and result-relation
    requests.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000164
*/
bool
native_ignored_rational_conversion_cells() {
  return ignored_rational_integral_cells<signed char>()
    && ignored_rational_integral_cells<short>()
    && ignored_rational_integral_cells<int>()
    && ignored_rational_integral_cells<long>()
    && ignored_rational_integral_cells<long long>();
}

/*!
  \brief Checks unbounded integer to unsigned native endpoint assignment and
    source preservation.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
template <typename T>
bool
unsigned_gmp_assignment_cells() {
  const mpz_class maximum
    = (mpz_class(1) << std::numeric_limits<T>::digits) - 1;
  const std::array<mpz_class, 3> values = {{mpz_class(0), mpz_class(17), maximum}};
  for (const mpz_class& value : values) {
    T result = 0;
    if (assign_r(result, value, ROUND_NOT_NEEDED) != V_EQ
        || mpz_class(std::to_string(result)) != value)
      return false;
  }
  return true;
}

/*!
  \brief Checks unbounded integer to unsigned native endpoint assignment and
    source preservation.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
unsigned_gmp_native_assignment_endpoints() {
  return unsigned_gmp_assignment_cells<unsigned char>()
    && unsigned_gmp_assignment_cells<unsigned short>()
    && unsigned_gmp_assignment_cells<unsigned int>()
    && unsigned_gmp_assignment_cells<unsigned long>()
    && unsigned_gmp_assignment_cells<unsigned long long>();
}

/*!
  \brief Checks native unsigned-to-signed narrowing at finite endpoint seams.
  \tparam Signed Signed native integer storage type.
  \tparam Unsigned Corresponding unsigned native integer storage type.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
template <typename Signed, typename Unsigned>
bool
unsigned_to_signed_narrowing_cells() {
  const Unsigned maximum_signed
    = static_cast<Unsigned>(std::numeric_limits<Signed>::max());
  const std::array<Unsigned, 3> values = {{
    maximum_signed, static_cast<Unsigned>(maximum_signed + 1),
    std::numeric_limits<Unsigned>::max()
  }};
  for (const Unsigned value : values) {
    const mpq_class exact(std::to_string(value));
    for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION}) {
      Signed result = 42;
      const Result r = assign_r(result, value, dir);
      if (!check_integer_result(exact, dir, r, result))
        return false;
    }
  }
  return true;
}

/*!
  \brief Checks native unsigned-to-signed narrowing at finite endpoint seams.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
unsigned_to_signed_narrowing_endpoints() {
  return unsigned_to_signed_narrowing_cells<signed char, unsigned char>()
    && unsigned_to_signed_narrowing_cells<short, unsigned short>()
    && unsigned_to_signed_narrowing_cells<int, unsigned int>()
    && unsigned_to_signed_narrowing_cells<long, unsigned long>()
    && unsigned_to_signed_narrowing_cells<long long, unsigned long long>();
}

/*!
  \brief Check diagnosed native integer zero-divisor arithmetic.
  \tparam T Scalar or control type selected for this verification family.
  \param negative_root Select the negative square-root diagnostic case.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
template <typename T>
bool
checked_invalid_integer_operation(bool negative_root) {
  using Number = Checked_Number<T, Debug_WRD_Extended_Number_Policy>;
  Number source, zero, result;
  if (assign_r(source, negative_root ? -1 : 7, ROUND_NOT_NEEDED) != V_EQ
      || assign_r(zero, 0, ROUND_NOT_NEEDED) != V_EQ)
    return false;
  const Result r = negative_root
    ? sqrt_assign_r(result, source, ROUND_IGNORE)
    : div_assign_r(result, source, zero, ROUND_IGNORE);
  const Result cause = negative_root ? V_SQRT_NEG : V_DIV_ZERO;
  if (r != cause || !is_not_a_number(result))
    return false;
  return assign_r(result, 3, ROUND_NOT_NEEDED) == V_EQ
    && result.raw_value() == 3 && !is_not_a_number(result)
    && source.raw_value() == (negative_root ? -1 : 7)
    && zero.raw_value() == 0;
}

/*!
  \brief Check diagnosed native integer zero-divisor arithmetic.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
bool
checked_native_zero_divisor_causes() {
  return checked_invalid_integer_operation<signed char>(false)
    && checked_invalid_integer_operation<short>(false)
    && checked_invalid_integer_operation<int>(false)
    && checked_invalid_integer_operation<long>(false)
    && checked_invalid_integer_operation<long long>(false);
}

/*!
  \brief Check diagnosed negative native integer square roots.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001715
*/
bool
checked_native_negative_square_root_causes() {
  return checked_invalid_integer_operation<signed char>(true)
    && checked_invalid_integer_operation<short>(true)
    && checked_invalid_integer_operation<int>(true)
    && checked_invalid_integer_operation<long>(true)
    && checked_invalid_integer_operation<long long>(true);
}

/*!
  \brief Checks rational values half a unit beyond the extended destination
    finite bounds, including directed infinity outcomes.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000166
*/
template <typename T>
bool
checked_integer_fractional_limit_rounding() {
  using Number = Checked_Number<T, Debug_WRD_Extended_Number_Policy>;
  const Number low = std::numeric_limits<Number>::min();
  const Number high = std::numeric_limits<Number>::max();
  const mpq_class lower = mpq_class(std::to_string(low.raw_value())) - mpq_class(1, 2);
  const mpq_class upper = mpq_class(std::to_string(high.raw_value())) + mpq_class(1, 2);
  Number result;
  if (assign_r(result, lower, ROUND_DOWN) != V_GT_MINUS_INFINITY
      || infinity_sign(result) != -1
      || assign_r(result, lower, ROUND_UP) != V_LT
      || result.raw_value() != low.raw_value()
      || assign_r(result, upper, ROUND_DOWN) != V_GT
      || result.raw_value() != high.raw_value()
      || assign_r(result, upper, ROUND_UP) != V_LT_PLUS_INFINITY
      || infinity_sign(result) != 1)
    return false;
  return !is_not_a_number(low) && !is_not_a_number(high)
    && infinity_sign(low) == 0 && infinity_sign(high) == 0;
}

/*!
  \brief Checks rational values half a unit beyond the extended destination
    finite bounds, including directed infinity outcomes.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000166
*/
bool
checked_extended_integer_fractional_limits() {
  return checked_integer_fractional_limit_rounding<signed char>()
    && checked_integer_fractional_limit_rounding<short>()
    && checked_integer_fractional_limit_rounding<int>()
    && checked_integer_fractional_limit_rounding<long>()
    && checked_integer_fractional_limit_rounding<long long>();
}


/*!
  \brief Checks both directed unsigned quotient bounds against exact rational
    answers.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000832
*/
template <typename T>
bool
unsigned_directed_quotient_cells() {
  const T high = std::numeric_limits<T>::max();
  for (T x : {T(0), T(3), T(13), high}) {
    for (T y : {T(2), T(5), T(7), high}) {
      const mpq_class exact = mpq_class(std::to_string(x))
        /mpq_class(std::to_string(y));
      for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                               ROUND_UP | ROUND_STRICT_RELATION}) {
        T output = 42;
        const Result r = div_assign_r(output, x, y, dir);
        if (!check_integer_result(exact, dir, r, output))
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks both directed unsigned quotient bounds against exact rational
    answers.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000832
*/
bool
unsigned_directed_quotient_residues() {
  return unsigned_directed_quotient_cells<unsigned char>()
    && unsigned_directed_quotient_cells<unsigned short>()
    && unsigned_directed_quotient_cells<unsigned int>()
    && unsigned_directed_quotient_cells<unsigned long>()
    && unsigned_directed_quotient_cells<unsigned long long>();
}

/*!
  \brief Checks both directed unsigned binary quotient bounds against exact
    rational answers.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000838
*/
template <typename T>
bool
unsigned_directed_binary_quotients() {
  const unsigned width = std::numeric_limits<T>::digits;
  for (T input : {T(0), T(3), std::numeric_limits<T>::max()}) {
    for (unsigned exponent : {0U, 1U, 3U, width-1, width, width+1}) {
      mpq_class exact(mpz_class(std::to_string(input)),
                      mpz_class(1) << exponent);
      exact.canonicalize();
      for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                               ROUND_UP | ROUND_STRICT_RELATION}) {
        T output = 42;
        const Result r = div_2exp_assign_r(output, input, exponent, dir);
        if (!check_integer_result(exact, dir, r, output))
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks both directed unsigned binary quotient bounds against exact
    rational answers.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000838
*/
bool
unsigned_directed_dyadic_residues() {
  return unsigned_directed_binary_quotients<unsigned char>()
    && unsigned_directed_binary_quotients<unsigned short>()
    && unsigned_directed_binary_quotients<unsigned int>()
    && unsigned_directed_binary_quotients<unsigned long>()
    && unsigned_directed_binary_quotients<unsigned long long>();
}

/*!
  \brief Check diagnosed unsigned native zero-divisor arithmetic.
  \tparam T Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
template <typename T>
struct Checked_Zero_Divisor_Policy : Check_Overflow_Policy<T> {
  static constexpr bool check_div_zero = true;
};

/*!
  \brief Check diagnosed unsigned native zero-divisor arithmetic.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
template <typename T>
bool
unsigned_zero_divisor_operations() {
  using Number = Checked_Number<T, Checked_Zero_Divisor_Policy<T>>;
  Number source, zero, result;
  if (assign_r(source, T(7), ROUND_NOT_NEEDED) != V_EQ
      || assign_r(zero, T(0), ROUND_NOT_NEEDED) != V_EQ)
    return false;
  for (unsigned operation = 0; operation != 3; ++operation) {
    const Result r = operation == 0
      ? div_assign_r(result, source, zero, ROUND_UP)
      : operation == 1 ? idiv_assign_r(result, source, zero, ROUND_UP)
                       : rem_assign_r(result, source, zero, ROUND_UP);
    // Native unsigned integers have no NaN payload. Check the cause,
    // allowing a representability flag, without inspecting the failed output.
    const Result expected = operation == 2 ? V_MOD_ZERO : V_DIV_ZERO;
    if ((r != expected && r != (expected | V_UNREPRESENTABLE))
        || source.raw_value() != T(7) || zero.raw_value() != T(0)
        || assign_r(result, T(3), ROUND_NOT_NEEDED) != V_EQ
        || result.raw_value() != T(3))
      return false;
  }
  return true;
}

/*!
  \brief Check diagnosed unsigned native zero-divisor arithmetic.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
bool
unsigned_checked_zero_divisor_causes() {
  return unsigned_zero_divisor_operations<unsigned char>()
    && unsigned_zero_divisor_operations<unsigned short>()
    && unsigned_zero_divisor_operations<unsigned int>()
    && unsigned_zero_divisor_operations<unsigned long>()
    && unsigned_zero_divisor_operations<unsigned long long>();
}

/*!
  \brief Checks zero truncated remainder for division by minus one, including
    native minimum input.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
*/
template <typename T>
bool
signed_remainder_negating_divisor() {
  using Number = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;
  for (T literal : {std::numeric_limits<T>::min(), T(-13), T(-1),
                     T(0), T(1), T(13), std::numeric_limits<T>::max()}) {
    Number input, divisor, output;
    if (assign_r(input, literal, ROUND_NOT_NEEDED) != V_EQ
        || assign_r(divisor, T(-1), ROUND_NOT_NEEDED) != V_EQ)
      return false;
    if (rem_assign_r(output, input, divisor, ROUND_NOT_NEEDED) != V_EQ
        || output.raw_value() != T(0) || input.raw_value() != literal
        || divisor.raw_value() != T(-1))
      return false;
  }
  return true;
}

/*!
  \brief Checks zero truncated remainder for division by minus one, including
    native minimum input.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
*/
bool
signed_minimum_remainder_minus_one() {
  return signed_remainder_negating_divisor<signed char>()
    && signed_remainder_negating_divisor<short>()
    && signed_remainder_negating_divisor<int>()
    && signed_remainder_negating_divisor<long>()
    && signed_remainder_negating_divisor<long long>();
}

/*!
  \brief Checks finite negative binary products crossing the policy finite
    lower bound and the directed resulting status.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000834
*/
template <typename T>
bool
extended_negative_binary_product_limits() {
  using Number = Checked_Number<T, Debug_WRD_Extended_Number_Policy>;
  const Number low = std::numeric_limits<Number>::min();
  const unsigned digits = std::numeric_limits<T>::digits;
  const mpz_class finite_low(std::to_string(low.raw_value()));
  for (T literal : {T(-1), T(-3), low.raw_value()}) {
    for (unsigned exponent : {0U, digits-1, digits, digits+1}) {
      const mpz_class exact
        = mpz_class(std::to_string(literal)) * (mpz_class(1) << exponent);
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
        Number input, output;
        if (assign_r(input, literal, ROUND_NOT_NEEDED) != V_EQ)
          return false;
        const Result r = mul_2exp_assign_r(output, input, exponent, dir);
        if (exact < finite_low) {
          if (round_down(dir)) {
            if (r != V_GT_MINUS_INFINITY || infinity_sign(output) != -1)
              return false;
          }
          else if (r != V_LT_INF || infinity_sign(output) != 0
                   || output.raw_value() != low.raw_value())
            return false;
        }
        else if (r != V_EQ || infinity_sign(output) != 0
                 || mpz_class(std::to_string(output.raw_value())) != exact)
          return false;
        if (input.raw_value() != literal)
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks finite negative binary products crossing the policy finite
    lower bound and the directed resulting status.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000834
*/
bool
checked_negative_binary_product_limits() {
  return extended_negative_binary_product_limits<signed char>()
    && extended_negative_binary_product_limits<short>()
    && extended_negative_binary_product_limits<int>()
    && extended_negative_binary_product_limits<long>()
    && extended_negative_binary_product_limits<long long>();
}

/*!
  \brief Checks accumulated products against an exact oracle, including the
    explicitly permitted conservative intermediate-overflow causes.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
template <typename T>
bool
subtractive_accumulator_cancellation_causes() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const T low = std::numeric_limits<T>::min();
  const T high = std::numeric_limits<T>::max();
  for (bool negative_product : {false, true}) {
    const T operand = negative_product ? low : high;
    const mpz_class initial(std::to_string(operand));
    const mpq_class exact(-initial);
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
      Number output;
      if (assign_r(output, operand, ROUND_NOT_NEEDED) != V_EQ)
        return false;
      const Result r = sub_mul_assign_r(output, operand, T(2), dir);
      const Result unknown = negative_product
        ? V_UNKNOWN_NEG_OVERFLOW : V_UNKNOWN_POS_OVERFLOW;
      // A conservative unknown cause is permitted after an unrepresentable
      // intermediate product. A precise answer must satisfy the GMP oracle.
      if (r != unknown && r != (unknown | V_UNREPRESENTABLE)
          && !check_accumulator_result(output, exact, dir, r))
        return false;
    }
  }
  return true;
}

/*!
  \brief Checks accumulated products against an exact oracle, including the
    explicitly permitted conservative intermediate-overflow causes.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
bool
native_subtractive_cancellation_causes() {
  return subtractive_accumulator_cancellation_causes<signed char>()
    && subtractive_accumulator_cancellation_causes<short>()
    && subtractive_accumulator_cancellation_causes<int>()
    && subtractive_accumulator_cancellation_causes<long>()
    && subtractive_accumulator_cancellation_causes<long long>();
}


/*!
  \brief Recognizes the exact finite result class used by the divisor and
    Bezout independent oracles.
  \param result Result code returned by the operation under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-000843
*/
bool
exact_native_number_result(Result result) {
  return result_class(result) == VC_NORMAL
    && (result & (V_UNREPRESENTABLE | V_OVERFLOW)) == 0
    && (result_relation(result) & VR_EQ) != 0;
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \tparam T Scalar or element type selected for this control.
  \param a First source value in the independent comparison.
  \param b Second source value in the independent comparison.
  \param least_multiple Select least common multiple rather than greatest
    common divisor.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template<typename T>
bool
finite_native_gcd_case(T a, T b, bool least_multiple) {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  Number left, right, output;
  if (assign_r(left, a, ROUND_NOT_NEEDED) != V_EQ
      || assign_r(right, b, ROUND_NOT_NEEDED) != V_EQ
      || assign_r(output, T(17), ROUND_NOT_NEEDED) != V_EQ)
    return false;
  const Result result = least_multiple
    ? lcm_assign_r(output, left, right, ROUND_IGNORE)
    : gcd_assign_r(output, left, right, ROUND_IGNORE);
  if (!exact_native_number_result(result))
    return false;
  const mpz_class x(std::to_string(a)), y(std::to_string(b));
  mpz_class expected;
  if (least_multiple)
    mpz_lcm(expected.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
  else
    mpz_gcd(expected.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
  return mpz_class(std::to_string(output.raw_value())) == expected
    && left.raw_value() == a && right.raw_value() == b;
}

/*!
  \brief Checks nonnegative gcd and the Bezout identity with nonaliased
    outputs and admitted finite native inputs.
  \tparam T Scalar or element type selected for this control.
  \param a First source value in the independent comparison.
  \param b Second source value in the independent comparison.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
template<typename T>
bool
finite_native_bezout_case(T a, T b) {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  // Every output and input is a distinct live object.
  Number left, right, gcd, s, t;
  if (assign_r(left, a, ROUND_NOT_NEEDED) != V_EQ
      || assign_r(right, b, ROUND_NOT_NEEDED) != V_EQ
      || assign_r(gcd, T(17), ROUND_NOT_NEEDED) != V_EQ
      || assign_r(s, T(-11), ROUND_NOT_NEEDED) != V_EQ
      || assign_r(t, T(29), ROUND_NOT_NEEDED) != V_EQ)
    return false;
  const Result result = gcdext_assign_r(gcd, s, t, left, right, ROUND_IGNORE);
  if (!exact_native_number_result(result))
    return false;
  const mpz_class x(std::to_string(a)), y(std::to_string(b));
  const mpz_class observed(std::to_string(gcd.raw_value()));
  const mpz_class first(std::to_string(s.raw_value()));
  const mpz_class second(std::to_string(t.raw_value()));
  mpz_class expected;
  mpz_gcd(expected.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
  // Bezout coefficients are not unique: check only the exact identity.
  return observed == expected && first*x + second*y == expected
    && left.raw_value() == a && right.raw_value() == b;
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template<typename T>
bool
small_native_gcd_pairs() {
  const int lower = std::numeric_limits<T>::is_signed ? -20 : 0;
  for (int a = lower; a <= 20; ++a)
    for (int b = lower; b <= 20; ++b)
      if (!finite_native_gcd_case(static_cast<T>(a), static_cast<T>(b), false))
        return false;
  return true;
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template<typename T>
bool
native_gcd_zero_history() {
  const T zero = T(0);
  const T high = std::numeric_limits<T>::max();
  const T low = std::numeric_limits<T>::min();
  return finite_native_gcd_case(high, zero, false)
    && finite_native_gcd_case(zero, high, false)
    && finite_native_gcd_case(zero, zero, false)
    // Absolute minimum is unrepresentable for signed T; use -1 instead.
    && finite_native_gcd_case(std::numeric_limits<T>::is_signed ? T(-1) : low,
                              zero, false);
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template<typename T>
bool
small_native_lcm_pairs() {
  const int lower = std::numeric_limits<T>::is_signed ? -8 : 0;
  for (int a = lower; a <= 8; ++a)
    for (int b = lower; b <= 8; ++b)
      if (!finite_native_gcd_case(static_cast<T>(a), static_cast<T>(b), true))
        return false;
  return true;
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template<typename T>
bool
native_lcm_zero_history() {
  // Zero annihilates even the signed minimum without taking its absolute value.
  return finite_native_gcd_case(std::numeric_limits<T>::min(), T(0), true)
    && finite_native_gcd_case(T(0), std::numeric_limits<T>::min(), true)
    && finite_native_gcd_case(std::numeric_limits<T>::max(), T(0), true)
    && finite_native_gcd_case(T(0), std::numeric_limits<T>::max(), true);
}

/*!
  \brief Checks nonnegative gcd and the Bezout identity with nonaliased
    outputs and admitted finite native inputs.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
template<typename T>
bool
native_positive_bezout_pairs() {
  for (int a = 1; a <= 20; ++a)
    for (int b = 1; b <= 20; ++b)
      if (!finite_native_bezout_case(static_cast<T>(a), static_cast<T>(b)))
        return false;
  return true;
}

/*!
  \brief Checks nonnegative gcd and the Bezout identity with nonaliased
    outputs and admitted finite native inputs.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
template<typename T>
bool
native_mixed_sign_bezout_pairs() {
  for (int a : {-20, -13, -1, 0, 1, 13, 20})
    for (int b : {-20, -13, -1, 0, 1, 13, 20})
      if ((a != 0 || b != 0)
          && !finite_native_bezout_case(static_cast<T>(a), static_cast<T>(b)))
        return false;
  return true;
}

/*!
  \brief Checks nonnegative gcd and the Bezout identity with nonaliased
    outputs and admitted finite native inputs.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
template<typename T>
bool
native_equal_magnitude_bezout_pairs() {
  for (int magnitude : {1, 7, 17, 84})
    for (int first_sign : {-1, 1})
      for (int second_sign : {-1, 1})
        if (!finite_native_bezout_case(static_cast<T>(first_sign*magnitude),
                                       static_cast<T>(second_sign*magnitude)))
          return false;
  return true;
}

/*!
  \brief Checks nonnegative gcd and the Bezout identity with nonaliased
    outputs and admitted finite native inputs.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
template<typename T>
bool
native_single_zero_bezout_pairs() {
  for (int value : {-84, -1, 1, 84})
    if (!finite_native_bezout_case(static_cast<T>(value), T(0))
        || !finite_native_bezout_case(T(0), static_cast<T>(value)))
      return false;
  return true;
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template<typename T>
bool
native_minimum_gcd_units() {
  for (int unit : {-1, 1})
    if (!finite_native_gcd_case(std::numeric_limits<T>::min(),
                                static_cast<T>(unit), false)
        || !finite_native_gcd_case(static_cast<T>(unit),
                                    std::numeric_limits<T>::min(), false))
      return false;
  return true;
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template<typename T>
bool
native_adjacent_maximum_gcd_pair() {
  const T high = std::numeric_limits<T>::max();
  const T previous = static_cast<T>(high - T(1));
  return finite_native_gcd_case(high, previous, false)
    && finite_native_gcd_case(previous, high, false);
}

/*!
  \brief Checks nonnegative gcd and the Bezout identity with nonaliased
    outputs and admitted finite native inputs.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
template<typename T>
bool
native_fibonacci_bezout_pairs() {
  for (const auto& pair : std::array<std::array<int, 2>, 3>{{
         {{21, 34}}, {{34, 55}}, {{55, 89}}}})
    for (int first_sign : {-1, 1})
      for (int second_sign : {-1, 1})
        if (!finite_native_bezout_case(static_cast<T>(first_sign*pair[0]),
                                       static_cast<T>(second_sign*pair[1])))
          return false;
  return true;
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
plain_char_finite_gcd_lcm() {
  for (int a = 0; a <= 10; ++a)
    for (int b = 0; b <= 10; ++b)
      if (!finite_native_gcd_case(static_cast<char>(a), static_cast<char>(b),
                                  false)
          || !finite_native_gcd_case(static_cast<char>(a), static_cast<char>(b),
                                     true))
        return false;
  return true;
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_small_gcd_pairs() {
  return small_native_gcd_pairs<signed char>()
    && small_native_gcd_pairs<short>()
    && small_native_gcd_pairs<int>()
    && small_native_gcd_pairs<long>()
    && small_native_gcd_pairs<long long>();
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
unsigned_small_gcd_pairs() {
  return small_native_gcd_pairs<unsigned char>()
    && small_native_gcd_pairs<unsigned short>()
    && small_native_gcd_pairs<unsigned int>()
    && small_native_gcd_pairs<unsigned long>()
    && small_native_gcd_pairs<unsigned long long>();
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_gcd_zero_histories() {
  return native_gcd_zero_history<signed char>()
    && native_gcd_zero_history<short>()
    && native_gcd_zero_history<int>()
    && native_gcd_zero_history<long>()
    && native_gcd_zero_history<long long>();
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
unsigned_gcd_zero_histories() {
  return native_gcd_zero_history<unsigned char>()
    && native_gcd_zero_history<unsigned short>()
    && native_gcd_zero_history<unsigned int>()
    && native_gcd_zero_history<unsigned long>()
    && native_gcd_zero_history<unsigned long long>();
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_small_lcm_pairs() {
  return small_native_lcm_pairs<signed char>()
    && small_native_lcm_pairs<short>()
    && small_native_lcm_pairs<int>()
    && small_native_lcm_pairs<long>()
    && small_native_lcm_pairs<long long>();
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
unsigned_small_lcm_pairs() {
  return small_native_lcm_pairs<unsigned char>()
    && small_native_lcm_pairs<unsigned short>()
    && small_native_lcm_pairs<unsigned int>()
    && small_native_lcm_pairs<unsigned long>()
    && small_native_lcm_pairs<unsigned long long>();
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_lcm_zero_histories() {
  return native_lcm_zero_history<signed char>()
    && native_lcm_zero_history<short>()
    && native_lcm_zero_history<int>()
    && native_lcm_zero_history<long>()
    && native_lcm_zero_history<long long>();
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
unsigned_lcm_zero_histories() {
  return native_lcm_zero_history<unsigned char>()
    && native_lcm_zero_history<unsigned short>()
    && native_lcm_zero_history<unsigned int>()
    && native_lcm_zero_history<unsigned long>()
    && native_lcm_zero_history<unsigned long long>();
}

/*!
  \brief Checks nonnegative gcd and the Bezout identity with nonaliased
    outputs and admitted finite native inputs.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
bool
signed_positive_bezout_pairs() {
  return native_positive_bezout_pairs<signed char>()
    && native_positive_bezout_pairs<short>()
    && native_positive_bezout_pairs<int>()
    && native_positive_bezout_pairs<long>()
    && native_positive_bezout_pairs<long long>();
}

/*!
  \brief Checks nonnegative gcd and the Bezout identity with nonaliased
    outputs and admitted finite native inputs.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
bool
signed_mixed_sign_bezout_pairs() {
  return native_mixed_sign_bezout_pairs<signed char>()
    && native_mixed_sign_bezout_pairs<short>()
    && native_mixed_sign_bezout_pairs<int>()
    && native_mixed_sign_bezout_pairs<long>()
    && native_mixed_sign_bezout_pairs<long long>();
}

/*!
  \brief Checks nonnegative gcd and the Bezout identity with nonaliased
    outputs and admitted finite native inputs.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
bool
signed_equal_magnitude_bezout_pairs() {
  return native_equal_magnitude_bezout_pairs<signed char>()
    && native_equal_magnitude_bezout_pairs<short>()
    && native_equal_magnitude_bezout_pairs<int>()
    && native_equal_magnitude_bezout_pairs<long>()
    && native_equal_magnitude_bezout_pairs<long long>();
}

/*!
  \brief Checks nonnegative gcd and the Bezout identity with nonaliased
    outputs and admitted finite native inputs.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
bool
signed_single_zero_bezout_pairs() {
  return native_single_zero_bezout_pairs<signed char>()
    && native_single_zero_bezout_pairs<short>()
    && native_single_zero_bezout_pairs<int>()
    && native_single_zero_bezout_pairs<long>()
    && native_single_zero_bezout_pairs<long long>();
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_minimum_gcd_units() {
  return native_minimum_gcd_units<signed char>()
    && native_minimum_gcd_units<short>()
    && native_minimum_gcd_units<int>()
    && native_minimum_gcd_units<long>()
    && native_minimum_gcd_units<long long>();
}

/*!
  \brief Checks finite native gcd/lcm values against independent GMP
    divisors, with zero, sign and alias cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
native_adjacent_maximum_gcd_pairs() {
  return native_adjacent_maximum_gcd_pair<signed char>()
    && native_adjacent_maximum_gcd_pair<short>()
    && native_adjacent_maximum_gcd_pair<int>()
    && native_adjacent_maximum_gcd_pair<long>()
    && native_adjacent_maximum_gcd_pair<long long>()
    && native_adjacent_maximum_gcd_pair<unsigned char>()
    && native_adjacent_maximum_gcd_pair<unsigned short>()
    && native_adjacent_maximum_gcd_pair<unsigned int>()
    && native_adjacent_maximum_gcd_pair<unsigned long>()
    && native_adjacent_maximum_gcd_pair<unsigned long long>();
}

/*!
  \brief Checks nonnegative gcd and the Bezout identity with nonaliased
    outputs and admitted finite native inputs.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
bool
signed_fibonacci_bezout_pairs() {
  return native_fibonacci_bezout_pairs<signed char>()
    && native_fibonacci_bezout_pairs<short>()
    && native_fibonacci_bezout_pairs<int>()
    && native_fibonacci_bezout_pairs<long>()
    && native_fibonacci_bezout_pairs<long long>();
}


/*!
  \brief GMP supplies the exact nonnegative gcd/lcm. Native endpoints are
    imported as decimal integers, so the oracle never overflows or negates a
    native min.
  \tparam T Scalar or element type selected for this control.
  \param output Observed destination whose value and result status are
    checked.
  \param a First source value in the independent comparison.
  \param b Second source value in the independent comparison.
  \param least_multiple Select least common multiple rather than greatest
    common divisor.
  \param dir Rounding request passed to the operation under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template <typename T>
bool
directed_native_divisor_case(
  Checked_Number<T, Check_Overflow_Policy<T>>& output, T a, T b,
  bool least_multiple, Rounding_Dir dir) {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  Number left, right;
  if (assign_r(left, a, ROUND_NOT_NEEDED) != V_EQ
      || assign_r(right, b, ROUND_NOT_NEEDED) != V_EQ)
    return false;
  const mpz_class x(std::to_string(a)), y(std::to_string(b));
  mpz_class exact;
  if (least_multiple)
    mpz_lcm(exact.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
  else
    mpz_gcd(exact.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
  const Result r = least_multiple
    ? lcm_assign_r(output, left, right, dir)
    : gcd_assign_r(output, left, right, dir);
  // An unrepresentable result has no payload to inspect.
  const T observed = result_representable(r) ? output.raw_value() : T(0);
  if (!check_integer_result(mpq_class(exact), dir, r, observed)
      || left.raw_value() != a || right.raw_value() != b) {
    nout << (least_multiple ? "lcm" : "gcd") << " operands=" << x
         << ", " << y << ", direction=" << dir << endl;
    return false;
  }
  return true;
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \tparam T Scalar or element type selected for this control.
  \param a First source value in the independent comparison.
  \param b Second source value in the independent comparison.
  \param least_multiple Select least common multiple rather than greatest
    common divisor.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template <typename T>
bool
directed_native_divisor_pair(T a, T b, bool least_multiple) {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
    Number output;
    if (assign_r(output, T(17), ROUND_NOT_NEEDED) != V_EQ
        || !directed_native_divisor_case(output, a, b, least_multiple, dir)
        || !directed_native_divisor_case(output, b, a, least_multiple, dir))
      return false;
  }
  return true;
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template <typename T>
bool
native_minimum_gcd_zero_bounds() {
  return directed_native_divisor_pair(std::numeric_limits<T>::min(), T(0),
                                      false);
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template <typename T>
bool
native_minimum_gcd_equal_bounds() {
  return directed_native_divisor_pair(std::numeric_limits<T>::min(),
                                      std::numeric_limits<T>::min(), false);
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template <typename T>
bool
native_minimum_gcd_power_divisors() {
  for (unsigned int exp = 1;
       exp < static_cast<unsigned int>(std::numeric_limits<T>::digits); ++exp) {
    const T power = static_cast<T>(T(1) << exp);
    if (!directed_native_divisor_pair(std::numeric_limits<T>::min(), power,
                                     false)
        || !directed_native_divisor_pair(std::numeric_limits<T>::min(),
                                        static_cast<T>(-power), false))
      return false;
  }
  return true;
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template <typename T>
bool
unsigned_gcd_large_power_divisors() {
  const unsigned int exp = std::numeric_limits<T>::digits - 1;
  const T power = static_cast<T>(T(1) << exp);
  const T three_quarters = static_cast<T>((power / 4) * 3);
  const T high = std::numeric_limits<T>::max();
  return directed_native_divisor_pair(power, three_quarters, false)
    && directed_native_divisor_pair(power, high, false)
    && directed_native_divisor_pair(high, high, false);
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template <typename T>
bool
native_lcm_adjacent_overflow() {
  const T high = std::numeric_limits<T>::max();
  return directed_native_divisor_pair(high, static_cast<T>(high - 1), true);
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template <typename T>
bool
native_lcm_endpoint_identities() {
  const T high = std::numeric_limits<T>::max();
  if (!directed_native_divisor_pair(high, high, true)
      || !directed_native_divisor_pair(high, T(1), true))
    return false;
  if constexpr (std::numeric_limits<T>::is_signed)
    return directed_native_divisor_pair(static_cast<T>(-high), high, true)
      && directed_native_divisor_pair(static_cast<T>(-high), T(-1), true);
  return true;
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template <typename T>
bool
native_lcm_shared_factor_overflow() {
  const T high = std::numeric_limits<T>::max();
  return directed_native_divisor_pair(static_cast<T>(high - 1),
                                      static_cast<T>(high - 3), true);
}

/*!
  \brief These lcms fit, although multiplying the operands before dividing by
    the gcd would exceed the native range.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template <typename T>
bool
native_lcm_factor_cancellation() {
  const T even = static_cast<T>(std::numeric_limits<T>::max() - 1);
  const T half = static_cast<T>(even / 2);
  if (!directed_native_divisor_pair(even, half, true))
    return false;
  if constexpr (std::numeric_limits<T>::is_signed)
    return directed_native_divisor_pair(even, static_cast<T>(-half), true)
      && directed_native_divisor_pair(static_cast<T>(-even), half, true)
      && directed_native_divisor_pair(static_cast<T>(-even),
                                      static_cast<T>(-half), true);
  return true;
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template <typename T>
bool
native_lcm_overflow_recovery_history() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const T high = std::numeric_limits<T>::max();
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
    Number output;
    if (assign_r(output, T(17), ROUND_NOT_NEEDED) != V_EQ
        || !directed_native_divisor_case(output, high,
                                         static_cast<T>(high - 1), true, dir)
        || !directed_native_divisor_case(output, high, high, true, dir)
        || !directed_native_divisor_case(output, std::numeric_limits<T>::min(),
                                         T(0), true, dir)
        || !directed_native_divisor_case(output, T(6), T(10), true, dir))
      return false;
  }
  return true;
}

/*!
  \brief Reserved sentinel encodings reduce the finite range. Derive the
    finite endpoints from the policy's documented native representation
    rather than treating a sentinel payload as an ordinary integer.
  \tparam T Scalar or element type selected for this control.
  \param a First source value in the independent comparison.
  \param b Second source value in the independent comparison.
  \param least_multiple Select least common multiple rather than greatest
    common divisor.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
template <typename T>
bool
extended_native_divisor_case(T a, T b, bool least_multiple) {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  const T high = static_cast<T>(std::numeric_limits<T>::max()
    - (std::numeric_limits<T>::is_signed ? 1 : 3));
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
    Number left, right, output;
    if (assign_r(left, a, ROUND_NOT_NEEDED) != V_EQ
        || assign_r(right, b, ROUND_NOT_NEEDED) != V_EQ
        || assign_r(output, T(17), ROUND_NOT_NEEDED) != V_EQ)
      return false;
    const mpz_class x(std::to_string(a)), y(std::to_string(b));
    mpz_class exact;
    if (least_multiple)
      mpz_lcm(exact.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
    else
      mpz_gcd(exact.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
    const Result r = least_multiple
      ? lcm_assign_r(output, left, right, dir)
      : gcd_assign_r(output, left, right, dir);
    const mpz_class maximum(std::to_string(high));
    if (exact > maximum) {
      if (round_down(dir)) {
        if (r != V_GT_SUP || infinity_sign(output) != 0
            || output.raw_value() != high)
          return false;
      }
      else if (r != V_LT_PLUS_INFINITY || infinity_sign(output) != 1)
        return false;
    }
    else if (r != V_EQ || infinity_sign(output) != 0
             || mpz_class(std::to_string(output.raw_value())) != exact)
      return false;
    if (left.raw_value() != a || right.raw_value() != b)
      return false;
  }
  return true;
}

/*!
  \brief Checks finite-input gcd/lcm with source-specific extended policies
    and directed destination representability.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
template <typename T>
bool
extended_native_lcm_large_overflow() {
  const T high = static_cast<T>(std::numeric_limits<T>::max()
    - (std::numeric_limits<T>::is_signed ? 1 : 3));
  return extended_native_divisor_case(high, static_cast<T>(high - 1), true)
    && extended_native_divisor_case(static_cast<T>(high - 1), high, true);
}

/*!
  \brief Checks finite-input gcd/lcm with source-specific extended policies
    and directed destination representability.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
template <typename T>
bool
extended_native_gcd_edges() {
  const T high = static_cast<T>(std::numeric_limits<T>::max()
    - (std::numeric_limits<T>::is_signed ? 1 : 3));
  const T low = std::numeric_limits<T>::is_signed
    ? static_cast<T>(std::numeric_limits<T>::min() + 2) : T(0);
  return extended_native_divisor_case(low, high, false)
    && extended_native_divisor_case(high, low, false)
    && extended_native_divisor_case(high, high, false)
    && extended_native_divisor_case(high, static_cast<T>(high - 1), false);
}


/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_gcd_minimum_zero_bounds() {
  return native_minimum_gcd_zero_bounds<signed char>()
    && native_minimum_gcd_zero_bounds<short>()
    && native_minimum_gcd_zero_bounds<int>()
    && native_minimum_gcd_zero_bounds<long>()
    && native_minimum_gcd_zero_bounds<long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_gcd_minimum_equal_bounds() {
  return native_minimum_gcd_equal_bounds<signed char>()
    && native_minimum_gcd_equal_bounds<short>()
    && native_minimum_gcd_equal_bounds<int>()
    && native_minimum_gcd_equal_bounds<long>()
    && native_minimum_gcd_equal_bounds<long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_gcd_minimum_power_divisors() {
  return native_minimum_gcd_power_divisors<signed char>()
    && native_minimum_gcd_power_divisors<short>()
    && native_minimum_gcd_power_divisors<int>()
    && native_minimum_gcd_power_divisors<long>()
    && native_minimum_gcd_power_divisors<long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
unsigned_gcd_power_endpoints() {
  return unsigned_gcd_large_power_divisors<unsigned char>()
    && unsigned_gcd_large_power_divisors<unsigned short>()
    && unsigned_gcd_large_power_divisors<unsigned int>()
    && unsigned_gcd_large_power_divisors<unsigned long>()
    && unsigned_gcd_large_power_divisors<unsigned long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_lcm_adjacent_maximum_overflow() {
  return native_lcm_adjacent_overflow<signed char>()
    && native_lcm_adjacent_overflow<short>()
    && native_lcm_adjacent_overflow<int>()
    && native_lcm_adjacent_overflow<long>()
    && native_lcm_adjacent_overflow<long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
unsigned_lcm_adjacent_maximum_overflow() {
  return native_lcm_adjacent_overflow<unsigned char>()
    && native_lcm_adjacent_overflow<unsigned short>()
    && native_lcm_adjacent_overflow<unsigned int>()
    && native_lcm_adjacent_overflow<unsigned long>()
    && native_lcm_adjacent_overflow<unsigned long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_lcm_endpoint_identities() {
  return native_lcm_endpoint_identities<signed char>()
    && native_lcm_endpoint_identities<short>()
    && native_lcm_endpoint_identities<int>()
    && native_lcm_endpoint_identities<long>()
    && native_lcm_endpoint_identities<long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
unsigned_lcm_endpoint_identities() {
  return native_lcm_endpoint_identities<unsigned char>()
    && native_lcm_endpoint_identities<unsigned short>()
    && native_lcm_endpoint_identities<unsigned int>()
    && native_lcm_endpoint_identities<unsigned long>()
    && native_lcm_endpoint_identities<unsigned long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_lcm_shared_factor_overflow() {
  return native_lcm_shared_factor_overflow<signed char>()
    && native_lcm_shared_factor_overflow<short>()
    && native_lcm_shared_factor_overflow<int>()
    && native_lcm_shared_factor_overflow<long>()
    && native_lcm_shared_factor_overflow<long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
unsigned_lcm_shared_factor_overflow() {
  return native_lcm_shared_factor_overflow<unsigned char>()
    && native_lcm_shared_factor_overflow<unsigned short>()
    && native_lcm_shared_factor_overflow<unsigned int>()
    && native_lcm_shared_factor_overflow<unsigned long>()
    && native_lcm_shared_factor_overflow<unsigned long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_lcm_factor_cancellation() {
  return native_lcm_factor_cancellation<signed char>()
    && native_lcm_factor_cancellation<short>()
    && native_lcm_factor_cancellation<int>()
    && native_lcm_factor_cancellation<long>()
    && native_lcm_factor_cancellation<long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
unsigned_lcm_factor_cancellation() {
  return native_lcm_factor_cancellation<unsigned char>()
    && native_lcm_factor_cancellation<unsigned short>()
    && native_lcm_factor_cancellation<unsigned int>()
    && native_lcm_factor_cancellation<unsigned long>()
    && native_lcm_factor_cancellation<unsigned long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
signed_lcm_overflow_recovery() {
  return native_lcm_overflow_recovery_history<signed char>()
    && native_lcm_overflow_recovery_history<short>()
    && native_lcm_overflow_recovery_history<int>()
    && native_lcm_overflow_recovery_history<long>()
    && native_lcm_overflow_recovery_history<long long>();
}

/*!
  \brief Checks directed gcd/lcm range outcomes, cancellation, source aliases
    and reusable destination histories against GMP.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool
unsigned_lcm_overflow_recovery() {
  return native_lcm_overflow_recovery_history<unsigned char>()
    && native_lcm_overflow_recovery_history<unsigned short>()
    && native_lcm_overflow_recovery_history<unsigned int>()
    && native_lcm_overflow_recovery_history<unsigned long>()
    && native_lcm_overflow_recovery_history<unsigned long long>();
}

/*!
  \brief Checks finite-input gcd/lcm with source-specific extended policies
    and directed destination representability.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
bool
signed_extended_lcm_overflow() {
  return extended_native_lcm_large_overflow<signed char>()
    && extended_native_lcm_large_overflow<short>()
    && extended_native_lcm_large_overflow<int>()
    && extended_native_lcm_large_overflow<long>()
    && extended_native_lcm_large_overflow<long long>();
}

/*!
  \brief Checks finite-input gcd/lcm with source-specific extended policies
    and directed destination representability.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
bool
unsigned_extended_lcm_overflow() {
  return extended_native_lcm_large_overflow<unsigned char>()
    && extended_native_lcm_large_overflow<unsigned short>()
    && extended_native_lcm_large_overflow<unsigned int>()
    && extended_native_lcm_large_overflow<unsigned long>()
    && extended_native_lcm_large_overflow<unsigned long long>();
}

/*!
  \brief Checks finite-input gcd/lcm with source-specific extended policies
    and directed destination representability.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
bool
signed_extended_gcd_endpoints() {
  return extended_native_gcd_edges<signed char>()
    && extended_native_gcd_edges<short>()
    && extended_native_gcd_edges<int>()
    && extended_native_gcd_edges<long>()
    && extended_native_gcd_edges<long long>();
}

/*!
  \brief Checks finite-input gcd/lcm with source-specific extended policies
    and directed destination representability.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
bool
unsigned_extended_gcd_endpoints() {
  return extended_native_gcd_edges<unsigned char>()
    && extended_native_gcd_edges<unsigned short>()
    && extended_native_gcd_edges<unsigned int>()
    && extended_native_gcd_edges<unsigned long>()
    && extended_native_gcd_edges<unsigned long long>();
}

/*!
  \brief The signed representative modulo 2^k belongs to [-2^(k-1),2^(k-1)).
    Models below use only positive k. GMP powers are bounded by native
    widths; huge exponents are passed only to the native constant-time
    identity arms.
  \tparam T Scalar or element type selected for this control.
  \param x First source value in the independent comparison.
  \param k Coordinate or case index selected by the control.
  \return Exact unbounded integer reference value.
  @verifies PPL-SPEC-000839
*/
template <typename T>
mpz_class
balanced_residue_model(const T x, const unsigned k) {
  mpz_class r(std::to_string(x));
  mpz_fdiv_r_2exp(r.get_mpz_t(), r.get_mpz_t(), k);
  const mpz_class modulus = mpz_class(1) << k;
  if (r >= modulus/2)
    r -= modulus;
  return r;
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \tparam T Scalar or element type selected for this control.
  \param literal Literal finite source value used by the independent oracle.
  \param k Coordinate or case index selected by the control.
  \param expected Independent expected value used for comparison.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename T>
bool
balanced_residue_exact_cell(const T literal, const unsigned k,
                            const mpz_class& expected) {
  using Checked = Checked_Number<T, Check_Overflow_Policy<T>>;
  Checked source;
  if (assign_r(source, literal, ROUND_NOT_NEEDED) != V_EQ)
    return false;
  for (const Rounding_Dir direction :
       {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
        ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION}) {
    Checked actual;
    if (assign_r(actual, T(17), ROUND_NOT_NEEDED) != V_EQ)
      return false;
    Checked alias(source);
    T native = T(17);
    if (smod_2exp_assign_r(actual, source, k, direction) != V_EQ
        || smod_2exp_assign_r(alias, alias, k, direction) != V_EQ
        || smod_2exp_assign_r(native, literal, k, direction) != V_EQ
        || mpz_class(std::to_string(actual.raw_value())) != expected
        || mpz_class(std::to_string(alias.raw_value())) != expected
        || mpz_class(std::to_string(native)) != expected
        || source.raw_value() != literal)
      return false;
  }
  return true;
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename T>
bool
signed_balanced_residue_cells() {
  const unsigned width = static_cast<unsigned>(std::numeric_limits<T>::digits)+1;
  for (const T x : {std::numeric_limits<T>::min(),
                    static_cast<T>(std::numeric_limits<T>::min()+1),
                    T(-17), T(-8), T(-1), T(0), T(1), T(8), T(17),
                    static_cast<T>(std::numeric_limits<T>::max()-1),
                    std::numeric_limits<T>::max()}) {
    for (unsigned k = 1; k < width; ++k) {
      if (!balanced_residue_exact_cell(x, k, balanced_residue_model(x, k)))
        return false;
    }
  }
  return true;
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename T>
bool
signed_balanced_width_identity() {
  const unsigned width = static_cast<unsigned>(std::numeric_limits<T>::digits)+1;
  for (const T x : {std::numeric_limits<T>::min(), T(-17), T(-1), T(0),
                    T(1), T(17), std::numeric_limits<T>::max()}) {
    const mpz_class expected(std::to_string(x));
    if (!balanced_residue_exact_cell(x, width, expected))
      return false;
  }
  return true;
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename T>
bool
native_balanced_large_exponent_identity() {
  const unsigned width = static_cast<unsigned>(std::numeric_limits<T>::digits)
    + (std::numeric_limits<T>::is_signed ? 1U : 0U);
  for (const T x : {std::numeric_limits<T>::min(), T(0), T(1), T(17),
                    std::numeric_limits<T>::max()}) {
    const mpz_class expected(std::to_string(x));
    for (const unsigned k :
         {width+1, 2*width, std::numeric_limits<unsigned>::max()}) {
      // No 2^k is materialized: the native value is already in the
      // signed canonical range once k is strictly larger than its width.
      if (!balanced_residue_exact_cell(x, k, expected))
        return false;
    }
  }
  return true;
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename T>
bool
signed_balanced_composition() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const unsigned width = static_cast<unsigned>(std::numeric_limits<T>::digits)+1;
  for (const T x : {std::numeric_limits<T>::min(), T(-17), T(-1), T(0),
                    T(1), T(17), std::numeric_limits<T>::max()}) {
    for (const unsigned first : {1U, 3U, width-1, width, width+1}) {
      for (const unsigned second : {1U, 2U, width-1, width, width+1}) {
        Number value;
        if (assign_r(value, x, ROUND_NOT_NEEDED) != V_EQ)
          return false;
        const unsigned model_k = std::min(first, second);
        const mpz_class expected = model_k >= width
          ? mpz_class(std::to_string(x)) : balanced_residue_model(x, model_k);
        if (smod_2exp_assign_r(value, value, first, ROUND_UP) != V_EQ
            || smod_2exp_assign_r(value, value, second, ROUND_DOWN) != V_EQ
            || mpz_class(std::to_string(value.raw_value())) != expected)
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename T>
bool
signed_balanced_translated_representatives() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const unsigned digits = static_cast<unsigned>(std::numeric_limits<T>::digits);
  for (const unsigned k : {1U, 3U, digits-2}) {
    const T modulus = static_cast<T>(T(1) << k);
    // The native products here fit: k <= digits-2 and the largest
    // magnitude is 3*2^k, below 2^digits. No signed overflow is assumed.
    for (const T offset : {T(-1), T(0), T(1)}) {
      for (const T multiplier : {T(-2), T(-1), T(0), T(1), T(2)}) {
        const T x = static_cast<T>(multiplier*modulus+offset);
        Number input, output;
        if (assign_r(input, x, ROUND_NOT_NEEDED) != V_EQ
            || assign_r(output, T(17), ROUND_NOT_NEEDED) != V_EQ)
          return false;
        const mpz_class expected = balanced_residue_model(offset, k);
        if (smod_2exp_assign_r(output, input, k, ROUND_NOT_NEEDED) != V_EQ
            || mpz_class(std::to_string(output.raw_value())) != expected
            || input.raw_value() != x)
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename T>
bool
unsigned_balanced_representable_cells() {
  const unsigned width = static_cast<unsigned>(std::numeric_limits<T>::digits);
  for (const T x : {T(0), T(1), T(3), T(7), T(17),
                    static_cast<T>(std::numeric_limits<T>::max()-1),
                    std::numeric_limits<T>::max()}) {
    for (unsigned k = 1; k <= width; ++k) {
      const mpz_class expected = balanced_residue_model(x, k);
      if (expected >= 0 && !balanced_residue_exact_cell(x, k, expected))
        return false;
    }
  }
  return true;
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename T>
bool
unsigned_balanced_negative_cells() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const unsigned width = static_cast<unsigned>(std::numeric_limits<T>::digits);
  for (const T x : {T(1), T(3), T(7), T(17),
                    static_cast<T>(std::numeric_limits<T>::max()-1),
                    std::numeric_limits<T>::max()}) {
    for (unsigned k = 1; k <= width; ++k) {
      const mpz_class expected = balanced_residue_model(x, k);
      if (expected >= 0)
        continue;
      Number input;
      if (assign_r(input, x, ROUND_NOT_NEEDED) != V_EQ)
        return false;
      for (const Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
        Number output;
        if (assign_r(output, T(17), ROUND_NOT_NEEDED) != V_EQ)
          return false;
        const Result result = smod_2exp_assign_r(output, input, k, direction);
        if (direction == ROUND_DOWN) {
          if (result != (V_GT_MINUS_INFINITY | V_UNREPRESENTABLE))
            return false;
          // The reported unrepresentable output is not read.
        }
        else if (result != V_LT_INF || output.raw_value() != T(0))
          return false;
        if (input.raw_value() != x
            || smod_2exp_assign_r(output, input, width+1, ROUND_UP) != V_EQ
            || output.raw_value() != x)
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename T>
bool
extended_finite_balanced_cells() {
  using Number = Checked_Number<T, Debug_WRD_Extended_Number_Policy>;
  const Number low = std::numeric_limits<Number>::min();
  const Number high = std::numeric_limits<Number>::max();
  const unsigned width = static_cast<unsigned>(std::numeric_limits<T>::digits)
    + (std::numeric_limits<T>::is_signed ? 1U : 0U);
  for (const T x : {low.raw_value(), T(0), T(1), T(17), high.raw_value()}) {
    Number input;
      if (assign_r(input, x, ROUND_NOT_NEEDED) != V_EQ)
        return false;
    for (const unsigned k : {1U, 3U, width-1, width, width+1}) {
      const mpz_class expected = balanced_residue_model(x, k);
      for (const Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
        Number output;
        if (assign_r(output, T(17), ROUND_NOT_NEEDED) != V_EQ)
          return false;
        const Result result = smod_2exp_assign_r(output, input, k, direction);
        if (!std::numeric_limits<T>::is_signed && expected < 0) {
          if (direction == ROUND_DOWN) {
            if (result != V_GT_MINUS_INFINITY || infinity_sign(output) != -1)
              return false;
          }
          else if (result != V_LT_INF || output.raw_value() != T(0)
                   || infinity_sign(output) != 0)
            return false;
        }
        else if (result != V_EQ || infinity_sign(output) != 0
                 || mpz_class(std::to_string(output.raw_value())) != expected)
          return false;
        if (input.raw_value() != x
            || smod_2exp_assign_r(output, input, width+1, direction) != V_EQ
            || infinity_sign(output) != 0 || output.raw_value() != x)
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool
signed_balanced_gmp_residue_cells() {
  return signed_balanced_residue_cells<signed char>()
    && signed_balanced_residue_cells<short>()
    && signed_balanced_residue_cells<int>()
    && signed_balanced_residue_cells<long>()
    && signed_balanced_residue_cells<long long>();
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool
signed_balanced_full_width_identity() {
  return signed_balanced_width_identity<signed char>()
    && signed_balanced_width_identity<short>()
    && signed_balanced_width_identity<int>()
    && signed_balanced_width_identity<long>()
    && signed_balanced_width_identity<long long>();
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool
signed_balanced_huge_exponent_identity() {
  return native_balanced_large_exponent_identity<signed char>()
    && native_balanced_large_exponent_identity<short>()
    && native_balanced_large_exponent_identity<int>()
    && native_balanced_large_exponent_identity<long>()
    && native_balanced_large_exponent_identity<long long>();
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool
signed_balanced_nested_moduli() {
  return signed_balanced_composition<signed char>()
    && signed_balanced_composition<short>()
    && signed_balanced_composition<int>()
    && signed_balanced_composition<long>()
    && signed_balanced_composition<long long>();
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool
signed_balanced_translated_modulus_cells() {
  return signed_balanced_translated_representatives<signed char>()
    && signed_balanced_translated_representatives<short>()
    && signed_balanced_translated_representatives<int>()
    && signed_balanced_translated_representatives<long>()
    && signed_balanced_translated_representatives<long long>();
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool
unsigned_balanced_gmp_residue_cells() {
  return unsigned_balanced_representable_cells<unsigned char>()
    && unsigned_balanced_representable_cells<unsigned short>()
    && unsigned_balanced_representable_cells<unsigned int>()
    && unsigned_balanced_representable_cells<unsigned long>()
    && unsigned_balanced_representable_cells<unsigned long long>();
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool
unsigned_balanced_negative_residue_bounds() {
  return unsigned_balanced_negative_cells<unsigned char>()
    && unsigned_balanced_negative_cells<unsigned short>()
    && unsigned_balanced_negative_cells<unsigned int>()
    && unsigned_balanced_negative_cells<unsigned long>()
    && unsigned_balanced_negative_cells<unsigned long long>();
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool
unsigned_balanced_huge_exponent_identity() {
  return native_balanced_large_exponent_identity<unsigned char>()
    && native_balanced_large_exponent_identity<unsigned short>()
    && native_balanced_large_exponent_identity<unsigned int>()
    && native_balanced_large_exponent_identity<unsigned long>()
    && native_balanced_large_exponent_identity<unsigned long long>();
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool
extended_finite_balanced_residue_histories() {
  return extended_finite_balanced_cells<signed char>()
    && extended_finite_balanced_cells<short>()
    && extended_finite_balanced_cells<int>()
    && extended_finite_balanced_cells<long>()
    && extended_finite_balanced_cells<long long>()
    && extended_finite_balanced_cells<unsigned char>()
    && extended_finite_balanced_cells<unsigned short>()
    && extended_finite_balanced_cells<unsigned int>()
    && extended_finite_balanced_cells<unsigned long>()
    && extended_finite_balanced_cells<unsigned long long>();
}

/*!
  \brief Checks the native centered dyadic residue against GMP-derived
    representatives, including width, huge exponents, aliases and directed
    negative residues.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool
plain_char_balanced_residue_signedness() {
  if constexpr (std::numeric_limits<char>::is_signed)
    return signed_balanced_residue_cells<char>()
      && signed_balanced_width_identity<char>();
  return unsigned_balanced_representable_cells<char>()
    && unsigned_balanced_negative_cells<char>();
}


/*!
  \brief HELD TEST DRAFT: requires an approved natural exponent-zero
    contract.
  \tparam Type Native integer storage type under test.
  \tparam N Compile-time input dimension or number of reference coordinates.
  \param values Independent literal values used to form the expected result.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename Type, size_t N>
bool
smod_zero_exact_values(const std::array<Type, N>& values) {
  for (const Type& source : values) {
    for (const Rounding_Dir direction
           : std::array<Rounding_Dir, 4>{{ROUND_DOWN, ROUND_UP,
                                        ROUND_IGNORE, ROUND_NOT_NEEDED}}) {
      Type destination(37);
      if (smod_2exp_assign_r(destination, source, 0, direction) != V_EQ
          || destination != 0)
        return false;
    }
  }
  return true;
}

/*!
  \brief Checks exponent-zero native dyadic residue and subsequent
    alias/recovery histories.
  \tparam Type Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename Type>
bool smod_zero_signed_values() {
  return smod_zero_exact_values(std::array<Type, 5>{{
    std::numeric_limits<Type>::min(), static_cast<Type>(-3),
    Type(0), Type(3), std::numeric_limits<Type>::max()}});
}

/*!
  \brief Checks exponent-zero native dyadic residue and subsequent
    alias/recovery histories.
  \tparam Type Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename Type>
bool smod_zero_unsigned_values() {
  return smod_zero_exact_values(std::array<Type, 5>{{
    std::numeric_limits<Type>::min(), Type(3),
    static_cast<Type>(std::numeric_limits<Type>::max() - 2),
    static_cast<Type>(std::numeric_limits<Type>::max() - 1),
    std::numeric_limits<Type>::max()}});
}

/*!
  \brief Checks exponent-zero native dyadic residue and subsequent
    alias/recovery histories.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool smod_zero_finite_signed_integer_endpoints() {
  return smod_zero_signed_values<signed char>()
    && smod_zero_signed_values<short>()
    && smod_zero_signed_values<int>()
    && smod_zero_signed_values<long>()
    && smod_zero_signed_values<long long>();
}

/*!
  \brief Checks exponent-zero native dyadic residue and subsequent
    alias/recovery histories.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool smod_zero_finite_unsigned_integer_endpoints() {
  return smod_zero_unsigned_values<unsigned char>()
    && smod_zero_unsigned_values<unsigned short>()
    && smod_zero_unsigned_values<unsigned int>()
    && smod_zero_unsigned_values<unsigned long>()
    && smod_zero_unsigned_values<unsigned long long>();
}

/*!
  \brief Checks exponent-zero dyadic residue for the unbounded-integer
    carrier.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000516
*/
bool smod_zero_finite_gmp_integer_values() {
  mpz_class large(1);
  large <<= 130;
  large += 3;
  return smod_zero_exact_values(std::array<mpz_class, 5>{{
    mpz_class(-large), mpz_class(-3), mpz_class(0), mpz_class(3), large}});
}

/*!
  \brief Checks exponent-zero native dyadic residue and subsequent
    alias/recovery histories.
  \tparam Type Native integer storage type under test.
  \tparam N Compile-time input dimension or number of reference coordinates.
  \param inputs Independent generator inputs to apply to the reference coset.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename Type, size_t N>
bool
smod_zero_alias_recovery_history(const std::array<Type, N>& inputs) {
  for (const Type& source : inputs) {
    Type value(source);
    if (smod_2exp_assign_r(value, value, 0, ROUND_DOWN) != V_EQ || value != 0)
      return false;
    if (assign_r(value, Type(3), ROUND_NOT_NEEDED) != V_EQ
        || umod_2exp_assign_r(value, value, 2, ROUND_DOWN) != V_EQ
        || value != 3)
      return false;
    if (smod_2exp_assign_r(value, value, 0, ROUND_UP) != V_EQ || value != 0)
      return false;
  }
  return true;
}

/*!
  \brief Checks exponent-zero native dyadic residue and subsequent
    alias/recovery histories.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool smod_zero_alias_histories_preserve_positive_neighbor_operations() {
  mpz_class large(1);
  large <<= 130;
  large += 3;
  return smod_zero_alias_recovery_history(std::array<int, 5>{{
      std::numeric_limits<int>::min(), -3, 0, 3,
      std::numeric_limits<int>::max()}})
    && smod_zero_alias_recovery_history(std::array<unsigned long long, 4>{{
      0, 3, std::numeric_limits<unsigned long long>::max()-2,
      std::numeric_limits<unsigned long long>::max()}})
    && smod_zero_alias_recovery_history(std::array<mpz_class, 5>{{
      mpz_class(-large), mpz_class(-3), mpz_class(0), mpz_class(3), large}});
}

/*!
  \brief Zero divisors are deliberately handled by the selected checked
    policy. A failure result carries a cause, not a usable numerical output;
    restore the destination before observing its payload or doing more
    arithmetic.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
using Checked_GMP_Zero = Checked_Number<mpz_class,
  Checked_Zero_Divisor_Policy<mpz_class>>;

/*!
  \brief Check GMP zero-divisor causes and reusable destination storage.
  \param operation Operation index selected by the independent model.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
bool
gmp_checked_zero_divisor_recovery(unsigned operation) {
  const mpz_class big = (mpz_class(1) << 130) + 17;
  const std::array<mpz_class, 5> values
    = {{mpz_class(-big), mpz_class(-1), mpz_class(0), mpz_class(1), big}};
  for (const mpz_class& value : values) {
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      Checked_GMP_Zero source, zero, output;
      if (assign_r(source, value, ROUND_NOT_NEEDED) != V_EQ
          || assign_r(zero, 0, ROUND_NOT_NEEDED) != V_EQ
          || assign_r(output, 42, ROUND_NOT_NEEDED) != V_EQ)
        return false;
      const Result r = operation == 0
        ? rem_assign_r(output, source, zero, dir)
        : operation == 1 ? div_assign_r(output, source, zero, dir)
                         : idiv_assign_r(output, source, zero, dir);
      const Result cause = operation == 0 ? V_MOD_ZERO : V_DIV_ZERO;
      if (r != cause || source.raw_value() != value || zero.raw_value() != 0)
        return false;
      // No observation of output occurs before this explicit recovery.
      if (assign_r(output, -7, ROUND_NOT_NEEDED) != V_EQ
          || output.raw_value() != -7
          || add_assign_r(output, output, source, ROUND_NOT_NEEDED) != V_EQ
          || output.raw_value() != value - 7)
        return false;
    }
  }
  return true;
}

/*!
  \brief Check GMP zero-divisor causes and reusable destination storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
bool
gmp_checked_remainder_zero_divisor_recovery() {
  return gmp_checked_zero_divisor_recovery(0);
}

/*!
  \brief Check GMP zero-divisor causes and reusable destination storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
bool
gmp_checked_division_zero_divisor_recovery() {
  return gmp_checked_zero_divisor_recovery(1);
}

/*!
  \brief Check GMP zero-divisor causes and reusable destination storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
bool
gmp_checked_integer_division_zero_divisor_recovery() {
  return gmp_checked_zero_divisor_recovery(2);
}

/*!
  \brief Checks nonzero-divisor truncated unbounded integer
    quotient/remainder with both source aliases and input preservation.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000514
*/
bool
gmp_checked_remainder_operand_ownership() {
  const mpz_class big = (mpz_class(1) << 130) + 17;
  const std::array<mpz_class, 5> values
    = {{mpz_class(-big), mpz_class(-13), mpz_class(0), mpz_class(13), big}};
  for (const mpz_class& x : values) {
    for (int divisor : {-7, -2, 1, 2, 7}) {
      const mpz_class y(divisor);
      mpz_class expected;
      mpz_tdiv_r(expected.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
      Checked_GMP_Zero source, denominator, output;
      assign_r(source, x, ROUND_NOT_NEEDED);
      assign_r(denominator, y, ROUND_NOT_NEEDED);
      if (rem_assign_r(output, source, denominator, ROUND_IGNORE) != V_EQ
          || output.raw_value() != expected || source.raw_value() != x
          || denominator.raw_value() != y)
        return false;
      // Mutating one owner must not change either saved operand.
      if (add_assign_r(output, output, mpz_class(1), ROUND_NOT_NEEDED) != V_EQ
          || output.raw_value() != expected + 1 || source.raw_value() != x
          || denominator.raw_value() != y)
        return false;
    }
  }
  return true;
}

/*!
  \brief Checks both directed unbounded integer quotient bounds and ownership
    against an independent Euclidean oracle.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000513
*/
bool
gmp_checked_division_euclidean_bounds() {
  const mpz_class big = (mpz_class(1) << 130) + 17;
  const std::array<mpz_class, 5> values
    = {{mpz_class(-big), mpz_class(-13), mpz_class(0), mpz_class(13), big}};
  for (const mpz_class& x : values) {
    for (int divisor : {-7, -2, 1, 2, 7}) {
      const mpz_class y(divisor);
      const bool exact = mpz_divisible_p(x.get_mpz_t(), y.get_mpz_t()) != 0;
      for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                               ROUND_UP | ROUND_STRICT_RELATION}) {
        mpz_class expected;
        if (round_down(dir))
          mpz_fdiv_q(expected.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
        else
          mpz_cdiv_q(expected.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
        Checked_GMP_Zero source, denominator, output;
        assign_r(source, x, ROUND_NOT_NEEDED);
        assign_r(denominator, y, ROUND_NOT_NEEDED);
        const Result r = div_assign_r(output, source, denominator, dir);
        const Result relation = exact ? V_EQ : round_down(dir) ? V_GT : V_LT;
        if (r != relation || output.raw_value() != expected
            || source.raw_value() != x || denominator.raw_value() != y)
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks nonzero-divisor truncated unbounded integer
    quotient/remainder with both source aliases and input preservation.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000514
*/
bool
gmp_checked_integer_division_truncating_ownership() {
  const mpz_class big = (mpz_class(1) << 130) + 17;
  const std::array<mpz_class, 5> values
    = {{mpz_class(-big), mpz_class(-13), mpz_class(0), mpz_class(13), big}};
  for (const mpz_class& x : values) {
    for (int divisor : {-7, -2, 1, 2, 7}) {
      const mpz_class y(divisor);
      mpz_class expected, residue;
      mpz_tdiv_qr(expected.get_mpz_t(), residue.get_mpz_t(),
                  x.get_mpz_t(), y.get_mpz_t());
      Checked_GMP_Zero source, denominator, output;
      assign_r(source, x, ROUND_NOT_NEEDED);
      assign_r(denominator, y, ROUND_NOT_NEEDED);
      if (idiv_assign_r(output, source, denominator, ROUND_UP) != V_EQ
          || output.raw_value() != expected || source.raw_value() != x
          || denominator.raw_value() != y
          || expected*y + residue != x || abs(residue) >= abs(y)
          || (residue != 0 && sgn(residue) != sgn(x)))
        return false;
    }
  }
  return true;
}



/*!
  \brief Model integer division as the exact truncating quotient, not as a
    rounded bound on a rational ratio. Native inputs are decoded
    independently in GMP.
  \tparam Raw Native integer storage type under test.
  \param value Value supplied to this contract check.
  \return Exact unbounded integer reference value.
  @verifies PPL-SPEC-000833
*/
template <typename Raw>
mpz_class idiv_exact_integer(Raw value) {
  return mpz_class(std::to_string(value));
}

/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \tparam Raw Native integer storage type under test.
  \param actual Observed value produced by the operation under test.
  \param numerator Exact dividend used by the independent quotient model.
  \param denominator Nonzero divisor used by the independent quotient model.
  \param status Result/status value observed after the operation under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
template <typename Raw>
bool idiv_matches_truncating_model(Raw actual, Raw numerator, Raw denominator,
                                   Result status) {
  if (status != V_EQ || denominator == 0) return false;
  const mpz_class n = idiv_exact_integer(numerator);
  const mpz_class d = idiv_exact_integer(denominator);
  mpz_class quotient, remainder;
  mpz_tdiv_qr(quotient.get_mpz_t(), remainder.get_mpz_t(),
              n.get_mpz_t(), d.get_mpz_t());
  const mpz_class q = idiv_exact_integer(actual);
  const mpz_class magnitude_r = remainder < 0 ? -remainder : remainder;
  const mpz_class magnitude_d = d < 0 ? -d : d;
  return q == quotient && n == q*d + remainder && magnitude_r < magnitude_d
    && (remainder == 0 || ::sgn(remainder) == ::sgn(n));
}

/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \tparam Raw Native integer storage type under test.
  \param all_directions Whether to exercise every admitted rounding request.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
template <typename Raw>
bool native_idiv_small_cells(bool all_directions) {
  for (int numerator = std::numeric_limits<Raw>::is_signed ? -31 : 0;
       numerator <= 31; ++numerator) {
    for (int denominator = std::numeric_limits<Raw>::is_signed ? -9 : 1;
         denominator <= 9; ++denominator) {
      if (denominator == 0) continue;
      const Raw x = static_cast<Raw>(numerator), y = static_cast<Raw>(denominator);
      const std::array<Rounding_Dir, 7> directions{{ROUND_DOWN, ROUND_UP,
        ROUND_IGNORE, ROUND_CHECK, ROUND_NOT_NEEDED,
        ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION}};
      const std::size_t count = all_directions ? directions.size() : 1;
      for (std::size_t i = 0; i != count; ++i) {
        Raw result = 17;
        const Result status = idiv_assign_r(result, x, y, directions.at(i));
        if (!idiv_matches_truncating_model(result, x, y, status)
            || x != static_cast<Raw>(numerator) || y != static_cast<Raw>(denominator)) return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \tparam Raw Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
template <typename Raw>
bool native_idiv_endpoint_cells() {
  const Raw least = std::numeric_limits<Raw>::min();
  const Raw greatest = std::numeric_limits<Raw>::max();
  const std::array<Raw, 6> values{{least, static_cast<Raw>(least+1), Raw(0),
                                  Raw(1), static_cast<Raw>(greatest-1), greatest}};
  for (Raw x : values) {
    for (int literal : {-7, -3, -1, 1, 2, 7}) {
      if (!std::numeric_limits<Raw>::is_signed && literal < 0) continue;
      const Raw y = static_cast<Raw>(literal);
      // The only unrepresentable signed native quotient is covered in the
      // separate checked-overflow group, never by unchecked native division.
      if (std::numeric_limits<Raw>::is_signed && x == least && literal == -1) continue;
      Raw result = 17;
      const Result status = idiv_assign_r(result, x, y, ROUND_NOT_NEEDED);
      if (!idiv_matches_truncating_model(result, x, y, status)) return false;
    }
  }
  Raw result = 17;
  const Result status = idiv_assign_r(result, greatest, greatest, ROUND_NOT_NEEDED);
  return idiv_matches_truncating_model(result, greatest, greatest, status);
}

/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \tparam Raw Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
template <typename Raw>
bool native_idiv_checked_ownership() {
  using Number = Checked_Number<Raw, Checked_Number_Transparent_Policy<Raw>>;
  for (int n : {-17, -1, 0, 1, 17}) {
    if (!std::numeric_limits<Raw>::is_signed && n < 0) continue;
    for (int d : {-5, -1, 1, 5}) {
      if (!std::numeric_limits<Raw>::is_signed && d < 0) continue;
      Number x(static_cast<Raw>(n), ROUND_NOT_NEEDED);
      Number y(static_cast<Raw>(d), ROUND_NOT_NEEDED);
      const Number x_snapshot(x), y_snapshot(y);
      Number quotient;
      const Result status = idiv_assign_r(quotient, x, y, ROUND_NOT_NEEDED);
      if (!idiv_matches_truncating_model(quotient.raw_value(),
                                         x.raw_value(), y.raw_value(), status)) return false;
      const Number saved(quotient);
      x = Raw(7); y = Raw(2);
      if (x_snapshot.raw_value() != static_cast<Raw>(n)
          || y_snapshot.raw_value() != static_cast<Raw>(d)
          || quotient.raw_value() != saved.raw_value()) return false;
      quotient = Raw(3);
      const mpz_class expected = idiv_exact_integer(saved.raw_value());
      mpz_class model;
      const mpz_class n_model = idiv_exact_integer(x_snapshot.raw_value());
      const mpz_class d_model = idiv_exact_integer(y_snapshot.raw_value());
      mpz_tdiv_q(model.get_mpz_t(), n_model.get_mpz_t(), d_model.get_mpz_t());
      if (expected != model || quotient.raw_value() != 3) return false;
    }
  }
  return true;
}

/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \tparam Raw Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
template <typename Raw>
bool native_idiv_positive_overflow_recovery() {
  static_assert(std::numeric_limits<Raw>::is_signed, "Only signed minimum/-1 can overflow.");
  const Raw x = std::numeric_limits<Raw>::min(), y = Raw(-1);
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    Raw result = 17;
    const Result status = idiv_assign_r(result, x, y, direction);
    if (direction == ROUND_DOWN) {
      if (status != V_GT_SUP || result != std::numeric_limits<Raw>::max())
        return false;
    }
    else {
      // The exact positive quotient is outside the finite native range.
      // The unrepresentable destination payload is not read.
      if (result_class(status) != VC_PLUS_INFINITY
          || result_representable(status)) return false;
    }
    if (idiv_assign_r(result, Raw(21), Raw(3), ROUND_NOT_NEEDED) != V_EQ
        || result != 7 || x != std::numeric_limits<Raw>::min() || y != -1)
      return false;
  }
  return true;
}

/*!
  \brief Check native integer quotient faults and subsequent finite recovery.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000833
*/
template <typename Raw>
bool native_idiv_checked_zero_recovery() {
  using Number = Checked_Number<Raw, Debug_WRD_Extended_Number_Policy>;
  const Number x(Raw(17), ROUND_NOT_NEEDED), zero(Raw(0), ROUND_NOT_NEEDED);
  Number result(Raw(7), ROUND_NOT_NEEDED);
  const Result status = idiv_assign_r(result, x, zero, ROUND_UP);
  // Inspect the reported cause, not a failed destination's native payload.
  if (status != V_DIV_ZERO || x.raw_value() != 17 || zero.raw_value() != 0)
    return false;
  if (assign_r(result, 9, ROUND_NOT_NEEDED) != V_EQ || result.raw_value() != 9)
    return false;
  const Number nine(Raw(9), ROUND_NOT_NEEDED), three(Raw(3), ROUND_NOT_NEEDED);
  return idiv_assign_r(result, nine, three, ROUND_NOT_NEEDED) == V_EQ
    && result.raw_value() == 3;
}

/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \tparam Raw Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
template <typename Raw>
bool native_idiv_exact_product_histories() {
  for (int a = std::numeric_limits<Raw>::is_signed ? -5 : 0; a <= 5; ++a) {
    for (int b = std::numeric_limits<Raw>::is_signed ? -5 : 1; b <= 5; ++b) {
      if (b == 0) continue;
      // These literal products lie in[-25,25], inside every native type tested.
      const Raw numerator = static_cast<Raw>(a*b), denominator = static_cast<Raw>(b);
      Raw result = 17;
      const Result status = idiv_assign_r(result, numerator, denominator, ROUND_NOT_NEEDED);
      if (!idiv_matches_truncating_model(result, numerator, denominator, status)
          || result != static_cast<Raw>(a) || numerator != static_cast<Raw>(a*b)
          || denominator != static_cast<Raw>(b)) return false;
    }
  }
  return true;
}

/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \tparam Raw Native integer storage type under test.
  \param family Scalar/operation family selected by this test driver.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
template <typename Raw>
bool native_idiv_family(unsigned family) {
  switch (family) {
  case 0: return native_idiv_small_cells<Raw>(false);
  case 1: return native_idiv_endpoint_cells<Raw>();
  case 2: return native_idiv_small_cells<Raw>(true);
  case 3: return native_idiv_checked_ownership<Raw>();
  case 4: return native_idiv_checked_zero_recovery<Raw>();
  default: return native_idiv_exact_product_histories<Raw>();
  }
}

/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \param family Scalar/operation family selected by this test driver.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool signed_idiv_family(unsigned family) {
  return native_idiv_family<signed char>(family)
    && native_idiv_family<short>(family) && native_idiv_family<int>(family)
    && native_idiv_family<long>(family) && native_idiv_family<long long>(family)
    && (!std::numeric_limits<char>::is_signed || native_idiv_family<char>(family));
}
/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \param family Scalar/operation family selected by this test driver.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool unsigned_idiv_family(unsigned family) {
  return native_idiv_family<unsigned char>(family)
    && native_idiv_family<unsigned short>(family) && native_idiv_family<unsigned int>(family)
    && native_idiv_family<unsigned long>(family) && native_idiv_family<unsigned long long>(family)
    && (std::numeric_limits<char>::is_signed || native_idiv_family<char>(family));
}

/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool signed_native_truncating_quotient_cells() { return signed_idiv_family(0); }
/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool unsigned_native_truncating_quotient_cells() { return unsigned_idiv_family(0); }
/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool signed_native_truncating_quotient_endpoints() { return signed_idiv_family(1); }
/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool unsigned_native_truncating_quotient_endpoints() { return unsigned_idiv_family(1); }
/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool signed_native_integer_quotient_rounding_modes() { return signed_idiv_family(2); }
/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool unsigned_native_integer_quotient_rounding_modes() { return unsigned_idiv_family(2); }
/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool signed_checked_integer_quotient_ownership() { return signed_idiv_family(3); }
/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool unsigned_checked_integer_quotient_ownership() { return unsigned_idiv_family(3); }
/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool signed_native_integer_quotient_overflow_recovery() {
  return native_idiv_positive_overflow_recovery<signed char>()
    && native_idiv_positive_overflow_recovery<short>()
    && native_idiv_positive_overflow_recovery<int>()
    && native_idiv_positive_overflow_recovery<long>()
    && native_idiv_positive_overflow_recovery<long long>();
}
/*!
  \brief Check native integer quotient faults and subsequent finite recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000833
*/
bool checked_native_integer_quotient_zero_recovery() {
  return signed_idiv_family(4) && unsigned_idiv_family(4);
}
/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool signed_native_integer_quotient_inverse_histories() { return signed_idiv_family(5); }
/*!
  \brief Checks truncated native quotient values, rounding-request
    independence, range outcomes and alias/recovery behavior; zero-divisor
    tests are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
bool unsigned_native_integer_quotient_inverse_histories() { return unsigned_idiv_family(5); }


/*!
  \brief Checks native finite Bezout zero-pair results or minimum-input range
    rejection and subsequent valid reuse.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
template <typename T>
bool
zero_pair_bezout() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  Number x, y, gcd, s, t;
  if (assign_r(x, T(0), ROUND_NOT_NEEDED) != V_EQ
      || assign_r(y, T(0), ROUND_NOT_NEEDED) != V_EQ
      || assign_r(gcd, T(17), ROUND_NOT_NEEDED) != V_EQ
      || assign_r(s, T(11), ROUND_NOT_NEEDED) != V_EQ
      || assign_r(t, T(29), ROUND_NOT_NEEDED) != V_EQ)
    return false;
  const Result result = gcdext_assign_r(gcd, s, t, x, y, ROUND_IGNORE);
  if (!result_representable(result) || result != V_EQ)
    return false;
  // With x=y=0, Bezout's identity forces gcd to zero independently of s,t.
  nout << "digits=" << std::numeric_limits<T>::digits
       << " gcd=" << static_cast<long long>(gcd.raw_value()) << std::endl;
  return gcd.raw_value() == 0 && x.raw_value() == 0 && y.raw_value() == 0;
}

/*!
  \brief Checks native finite Bezout zero-pair results or minimum-input range
    rejection and subsequent valid reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
bool
native_zero_pair_overwrites_previous_gcd() {
  return zero_pair_bezout<signed char>() && zero_pair_bezout<short>()
    && zero_pair_bezout<int>() && zero_pair_bezout<long>()
    && zero_pair_bezout<long long>();
}


/*!
  \brief Checks native minimum-source lcm handling, zero shortcuts and
    checked finite range outcomes.
  \tparam T Scalar or element type selected for this control.
  \param minimum_first Place the native minimum in the left rather than right
    source.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
template <typename T>
bool one_minimum_lcm(bool minimum_first) {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  bool ok = true;
  for (T unit : {T(-1), T(1)}) {
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
      Number left, right, output;
      const T a = minimum_first ? std::numeric_limits<T>::min() : unit;
      const T b = minimum_first ? unit : std::numeric_limits<T>::min();
      if (assign_r(left, a, ROUND_NOT_NEEDED) != V_EQ
          || assign_r(right, b, ROUND_NOT_NEEDED) != V_EQ
          || assign_r(output, T(17), ROUND_NOT_NEEDED) != V_EQ)
        return false;
      const Result r = lcm_assign_r(output, left, right, dir);
      const Result expected = round_down(dir) ? V_GT_SUP
        : (V_LT_PLUS_INFINITY | V_UNREPRESENTABLE);
      const bool payload_ok = !result_representable(expected)
        || output.raw_value() == std::numeric_limits<T>::max();
      const bool passed = r == expected && payload_ok
        && left.raw_value() == a && right.raw_value() == b;
      nout << "bits=" << std::numeric_limits<T>::digits
           << ", minimum_first=" << minimum_first
           << ", unit=" << std::to_string(unit) << ", dir=" << dir
           << ", result=" << r << ", expected_result=" << expected;
      if (result_representable(r))
        nout << ", payload=" << std::to_string(output.raw_value())
             << ", expected_payload="
             << std::to_string(std::numeric_limits<T>::max());
      nout << ", passed=" << passed << endl;
      ok = passed && ok;
    }
  }
  return ok;
}
/*!
  \brief Checks native minimum-source lcm handling, zero shortcuts and
    checked finite range outcomes.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool minimum_left_lcm() {
  const bool a=one_minimum_lcm<signed char>(true);
  const bool b=one_minimum_lcm<int>(true);
  const bool c=one_minimum_lcm<long long>(true);
  return a && b && c;
}
/*!
  \brief Checks native minimum-source lcm handling, zero shortcuts and
    checked finite range outcomes.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
*/
bool minimum_right_lcm() {
  const bool a=one_minimum_lcm<signed char>(false);
  const bool b=one_minimum_lcm<int>(false);
  const bool c=one_minimum_lcm<long long>(false);
  return a && b && c;
}

/*!
  \brief Infinity-only policy for finite divisor range and policy-matrix
    checks.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
struct Infinity_Only_Policy : Extended_Number_Policy {
  static constexpr bool has_nan = false;
};

/*!
  \brief Checked bounded carrier for exact finite least-common-multiple
    controls.
  \tparam P Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-000841
*/
template <typename P>
using Small_LCM_Number = Checked_Number<signed char, P>;

/*!
  \brief Checks finite gcd/lcm under independently selected source and
    destination policies, including asymmetric reserved endpoints.
  \tparam PX Policy interpreting the first numerical source.
  \tparam PY Policy interpreting the second numerical source.
  \tparam PO Policy interpreting the numerical destination.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
template <typename PX, typename PY, typename PO>
bool
finite_policy_pair_matrix() {
  for (int x = -8; x <= 8; ++x) {
    for (int y = -8; y <= 8; ++y) {
      Small_LCM_Number<PX> left;
      Small_LCM_Number<PY> right;
      Small_LCM_Number<PO> to;
      if (assign_r(left, x, ROUND_NOT_NEEDED) != V_EQ
          || assign_r(right, y, ROUND_NOT_NEEDED) != V_EQ
          || assign_r(to, 17, ROUND_NOT_NEEDED) != V_EQ)
        return false;
      const int a = x < 0 ? -x : x;
      const int b = y < 0 ? -y : y;
      int gcd = a;
      int remainder = b;
      while (remainder != 0) {
        const int next = gcd % remainder;
        gcd = remainder;
        remainder = next;
      }
      const int expected = (a == 0 || b == 0) ? 0 : (a / gcd) * b;
      if (lcm_assign_r(to, left, right, ROUND_DOWN) != V_EQ
          || to.raw_value() != expected
          || left.raw_value() != x || right.raw_value() != y)
        return false;
    }
  }
  return true;
}

/*!
  \brief Checks finite gcd/lcm under independently selected source and
    destination policies, including asymmetric reserved endpoints.
  \tparam PX Policy interpreting the first numerical source.
  \tparam PY Policy interpreting the second numerical source.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
template <typename PX, typename PY>
bool
three_lcm_destinations() {
  return finite_policy_pair_matrix<PX, PY, Check_Overflow_Policy<signed char>>()
    && finite_policy_pair_matrix<PX, PY, Extended_Number_Policy>()
    && finite_policy_pair_matrix<PX, PY, Infinity_Only_Policy>();
}

/*!
  \brief Checks finite gcd/lcm under independently selected source and
    destination policies, including asymmetric reserved endpoints.
  \tparam PX Policy interpreting the first numerical source.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
template <typename PX>
bool
three_lcm_sources() {
  return three_lcm_destinations<PX, Check_Overflow_Policy<signed char>>()
    && three_lcm_destinations<PX, Extended_Number_Policy>()
    && three_lcm_destinations<PX, Infinity_Only_Policy>();
}

/*!
  \brief Checks finite gcd/lcm under independently selected source and
    destination policies, including asymmetric reserved endpoints.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
bool
distinct_policy_finite_lcm_matrix() {
  return three_lcm_sources<Check_Overflow_Policy<signed char>>()
    && three_lcm_sources<Extended_Number_Policy>()
    && three_lcm_sources<Infinity_Only_Policy>();
}

/*!
  \brief Checks finite gcd/lcm under independently selected source and
    destination policies, including asymmetric reserved endpoints.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000841
  @verifies PPL-SPEC-001660
*/
bool
source_finite_asymmetric_minimum_is_not_only_abs() {
  const int maximum = std::numeric_limits<signed char>::max();
  const mpz_class exact_maximum(static_cast<long>(maximum));
  for (bool reversed : {false, true}) {
    for (int factor : {-3, -2, -1, 1, 2, 3}) {
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
        Small_LCM_Number<Infinity_Only_Policy> left, right;
        Small_LCM_Number<Check_Overflow_Policy<signed char>> to;
        const int x = reversed ? factor : -maximum;
        const int y = reversed ? -maximum : factor;
        if (assign_r(left, x, ROUND_NOT_NEEDED) != V_EQ
            || assign_r(right, y, ROUND_NOT_NEEDED) != V_EQ
            || assign_r(to, 17, ROUND_NOT_NEEDED) != V_EQ)
          return false;
        const Result r = lcm_assign_r(to, left, right, dir);
        mpz_class exact_lcm;
        mpz_lcm_ui(exact_lcm.get_mpz_t(), exact_maximum.get_mpz_t(),
                   static_cast<unsigned long>(factor < 0 ? -factor : factor));
        const Result expected = exact_lcm <= exact_maximum ? V_EQ
          : (round_down(dir) ? V_GT_SUP
             : (V_LT_PLUS_INFINITY | V_UNREPRESENTABLE));
        if (r != expected
            || (result_representable(r) && to.raw_value() != maximum))
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks native finite Bezout zero-pair results or minimum-input range
    rejection and subsequent valid reuse.
  \tparam T Scalar or element type selected for this control.
  \param minimum_first Place the native minimum in the left rather than right
    source.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
template <typename T>
bool
native_minimum_bezout_overflow_recovery(bool minimum_first) {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const T minimum = std::numeric_limits<T>::min();
  const T a = minimum_first ? minimum : T(0);
  const T b = minimum;
  const mpz_class literal_minimum(std::to_string(minimum));
  const mpz_class exact_gcd(-literal_minimum);
  const mpz_class native_maximum(std::to_string(std::numeric_limits<T>::max()));
  const bool exact_fits = exact_gcd <= native_maximum;
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
    // Each input and output is a distinct object. A failure need not
    // provide usable Bezout coefficients, so inspect them only on V_EQ.
    Number left, right, gcd, s, t;
    if (assign_r(left, a, ROUND_NOT_NEEDED) != V_EQ
        || assign_r(right, b, ROUND_NOT_NEEDED) != V_EQ
        || assign_r(gcd, T(17), ROUND_NOT_NEEDED) != V_EQ
        || assign_r(s, T(11), ROUND_NOT_NEEDED) != V_EQ
        || assign_r(t, T(29), ROUND_NOT_NEEDED) != V_EQ)
      return false;
    const Result r = gcdext_assign_r(gcd, s, t, left, right, dir);
    // gcd(MIN,MIN)=gcd(0,MIN)=abs(MIN). Its exact GMP value makes
    // no assumption about the representation of a signed native integer.
    const Result expected = exact_fits ? V_EQ : round_down(dir) ? V_GT_SUP
      : (V_LT_PLUS_INFINITY | V_UNREPRESENTABLE);
    bool matched = r == expected && left.raw_value() == a
      && right.raw_value() == b;
    if (matched && result_representable(r)) {
      const mpz_class observed(std::to_string(gcd.raw_value()));
      matched = exact_fits ? observed == exact_gcd
        : observed >= 0 && observed < exact_gcd;
      if (exact_fits) {
        const mpz_class first(std::to_string(s.raw_value()));
        const mpz_class second(std::to_string(t.raw_value()));
        matched = matched && first*mpz_class(std::to_string(a))
          + second*literal_minimum == exact_gcd;
      }
    }
    nout << "minimum Bezout: digits=" << std::numeric_limits<T>::digits
         << " minimum_first=" << minimum_first << " direction=" << dir
         << " exact_fits=" << exact_fits << " result=" << r
         << " expected=" << expected << " matched=" << matched << '\n';
    if (!matched)
      return false;

    // Reset every output after the unsuccessful operation. The recovery
    // oracle uses the exact identity, not a particular pair of coefficients.
    if (assign_r(left, T(24), ROUND_NOT_NEEDED) != V_EQ
        || assign_r(right, T(18), ROUND_NOT_NEEDED) != V_EQ
        || assign_r(gcd, T(17), ROUND_NOT_NEEDED) != V_EQ
        || assign_r(s, T(11), ROUND_NOT_NEEDED) != V_EQ
        || assign_r(t, T(29), ROUND_NOT_NEEDED) != V_EQ
        || gcdext_assign_r(gcd, s, t, left, right, ROUND_IGNORE) != V_EQ)
      return false;
    const mpz_class first(std::to_string(s.raw_value()));
    const mpz_class second(std::to_string(t.raw_value()));
    if (gcd.raw_value() != 6 || first*24 + second*18 != 6
        || left.raw_value() != 24 || right.raw_value() != 18)
      return false;
  }
  return true;
}

/*!
  \brief Checks native finite Bezout zero-pair results or minimum-input range
    rejection and subsequent valid reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
bool
signed_minimum_pair_bezout_overflow_recovery() {
  return native_minimum_bezout_overflow_recovery<signed char>(true)
    && native_minimum_bezout_overflow_recovery<short>(true)
    && native_minimum_bezout_overflow_recovery<int>(true)
    && native_minimum_bezout_overflow_recovery<long>(true)
    && native_minimum_bezout_overflow_recovery<long long>(true);
}

/*!
  \brief Checks native finite Bezout zero-pair results or minimum-input range
    rejection and subsequent valid reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000843
*/
bool
signed_zero_minimum_bezout_overflow_recovery() {
  return native_minimum_bezout_overflow_recovery<signed char>(false)
    && native_minimum_bezout_overflow_recovery<short>(false)
    && native_minimum_bezout_overflow_recovery<int>(false)
    && native_minimum_bezout_overflow_recovery<long>(false)
    && native_minimum_bezout_overflow_recovery<long long>(false);
}

} // namespace

BEGIN_MAIN
  DO_TEST(test_modulo<signed char>);
  DO_TEST(test_modulo<short>);
  DO_TEST(test_modulo<int>);
  DO_TEST(test_modulo<long>);
  DO_TEST(test_modulo<long long>);
  DO_TEST(test_shifts<signed char>);
  DO_TEST(test_shifts<short>);
  DO_TEST(test_shifts<int>);
  DO_TEST(test_shifts<long>);
  DO_TEST(test_shifts<long long>);
#if PPL_SUPPORTED_FLOAT
  DO_TEST(test_float_conversions<float>);
#endif
#if PPL_SUPPORTED_DOUBLE
  DO_TEST(test_float_conversions<double>);
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  DO_TEST(test_float_conversions<long double>);
#endif
  DO_TEST(test_rational_int_boundaries<signed char>);
  DO_TEST(test_rational_int_boundaries<unsigned char>);
  DO_TEST(test_rational_int_boundaries<short>);
  DO_TEST(test_rational_int_boundaries<unsigned short>);
  DO_TEST(test_rational_int_boundaries<int>);
  DO_TEST(test_rational_int_boundaries<unsigned int>);
  DO_TEST(test_rational_int_boundaries<long>);
  DO_TEST(test_rational_int_boundaries<unsigned long>);
  DO_TEST(test_rational_int_boundaries<long long>);
  DO_TEST(test_rational_int_boundaries<unsigned long long>);
  DO_TEST(test_gmp_int_boundaries<signed char>);
  DO_TEST(test_gmp_int_boundaries<short>);
  DO_TEST(test_gmp_int_boundaries<int>);
  DO_TEST(test_gmp_int_boundaries<long>);
  DO_TEST(test_gmp_int_boundaries<long long>);
  DO_TEST(test_signed_arithmetic<signed char>);
  DO_TEST(test_signed_arithmetic<short>);
  DO_TEST(test_signed_arithmetic<int>);
  DO_TEST(test_signed_arithmetic<long>);
  DO_TEST(test_signed_arithmetic<long long>);
  DO_TEST(native_square_root_bounds);
  DO_TEST(native_accumulator_bounds);
  DO_TEST(native_accumulator_unknown_causes);
  DO_TEST(native_signed_power_offsets);
  DO_TEST(native_unsigned_binary_scales);
  DO_TEST(valid_unchecked_binary_scales);
  DO_TEST(gmp_binary_zero_exponent_identity);
  DO_TEST(gmp_binary_positive_residue_rounding);
  DO_TEST(gmp_binary_negative_residue_rounding);
  DO_TEST(gmp_binary_zero_neighbor_cutoffs);
  DO_TEST(gmp_binary_large_exact_multiples);
  DO_TEST(gmp_binary_large_fractional_quotients);
  DO_TEST(gmp_binary_division_aliases);
  DO_TEST(gmp_binary_sequential_rounding_history);
  DO_TEST(unchecked_signed_literal_products);
  DO_TEST(unchecked_unsigned_literal_products);
  DO_TEST(checked_unsigned_product_boundaries);
  DO_TEST(unchecked_signed_exact_divisor_minus_one);
  DO_TEST(signed_native_ignored_quotient_cells);
  DO_TEST(unsigned_native_ignored_quotient_cells);
  DO_TEST(signed_ignored_dyadic_bounds);
  DO_TEST(unsigned_ignored_dyadic_bounds);
  DO_TEST(unchecked_negative_binary_scaling);
  DO_TEST(native_ignored_rational_conversion_cells);
  DO_TEST(unsigned_gmp_native_assignment_endpoints);
  DO_TEST(unsigned_to_signed_narrowing_endpoints);
  DO_TEST(checked_native_zero_divisor_causes);
  DO_TEST(checked_native_negative_square_root_causes);
  DO_TEST(checked_extended_integer_fractional_limits);
  DO_TEST(unsigned_directed_quotient_residues);
  DO_TEST(unsigned_directed_dyadic_residues);
  DO_TEST(unsigned_checked_zero_divisor_causes);
  DO_TEST(signed_minimum_remainder_minus_one);
  DO_TEST(checked_negative_binary_product_limits);
  DO_TEST(native_subtractive_cancellation_causes);
  DO_TEST(signed_small_gcd_pairs);
  DO_TEST(unsigned_small_gcd_pairs);
  DO_TEST(signed_gcd_zero_histories);
  DO_TEST(unsigned_gcd_zero_histories);
  DO_TEST(signed_small_lcm_pairs);
  DO_TEST(unsigned_small_lcm_pairs);
  DO_TEST(signed_lcm_zero_histories);
  DO_TEST(unsigned_lcm_zero_histories);
  DO_TEST(signed_positive_bezout_pairs);
  DO_TEST(signed_mixed_sign_bezout_pairs);
  DO_TEST(signed_equal_magnitude_bezout_pairs);
  DO_TEST(signed_single_zero_bezout_pairs);
  DO_TEST(signed_minimum_gcd_units);
  DO_TEST(native_adjacent_maximum_gcd_pairs);
  DO_TEST(signed_fibonacci_bezout_pairs);
  DO_TEST(plain_char_finite_gcd_lcm);
  DO_TEST(signed_gcd_minimum_zero_bounds);
  DO_TEST(signed_gcd_minimum_equal_bounds);
  DO_TEST(signed_gcd_minimum_power_divisors);
  DO_TEST(unsigned_gcd_power_endpoints);
  DO_TEST(signed_lcm_adjacent_maximum_overflow);
  DO_TEST(unsigned_lcm_adjacent_maximum_overflow);
  DO_TEST(signed_lcm_endpoint_identities);
  DO_TEST(unsigned_lcm_endpoint_identities);
  DO_TEST(signed_lcm_shared_factor_overflow);
  DO_TEST(unsigned_lcm_shared_factor_overflow);
  DO_TEST(signed_lcm_factor_cancellation);
  DO_TEST(unsigned_lcm_factor_cancellation);
  DO_TEST(signed_lcm_overflow_recovery);
  DO_TEST(unsigned_lcm_overflow_recovery);
  DO_TEST(signed_extended_lcm_overflow);
  DO_TEST(unsigned_extended_lcm_overflow);
  DO_TEST(signed_extended_gcd_endpoints);
  DO_TEST(unsigned_extended_gcd_endpoints);
  DO_TEST(signed_balanced_gmp_residue_cells);
  DO_TEST(signed_balanced_full_width_identity);
  DO_TEST(signed_balanced_huge_exponent_identity);
  DO_TEST(signed_balanced_nested_moduli);
  DO_TEST(signed_balanced_translated_modulus_cells);
  DO_TEST(unsigned_balanced_gmp_residue_cells);
  DO_TEST(unsigned_balanced_negative_residue_bounds);
  DO_TEST(unsigned_balanced_huge_exponent_identity);
  DO_TEST(extended_finite_balanced_residue_histories);
  DO_TEST(plain_char_balanced_residue_signedness);
  DO_TEST(smod_zero_finite_signed_integer_endpoints);
  DO_TEST(smod_zero_finite_unsigned_integer_endpoints);
  DO_TEST(smod_zero_finite_gmp_integer_values);
  DO_TEST(smod_zero_alias_histories_preserve_positive_neighbor_operations);
  DO_TEST(gmp_checked_remainder_zero_divisor_recovery);
  DO_TEST(gmp_checked_division_zero_divisor_recovery);
  DO_TEST(gmp_checked_integer_division_zero_divisor_recovery);
  DO_TEST(gmp_checked_remainder_operand_ownership);
  DO_TEST(gmp_checked_division_euclidean_bounds);
  DO_TEST(gmp_checked_integer_division_truncating_ownership);
  DO_TEST(signed_native_truncating_quotient_cells);
  DO_TEST(unsigned_native_truncating_quotient_cells);
  DO_TEST(signed_native_truncating_quotient_endpoints);
  DO_TEST(unsigned_native_truncating_quotient_endpoints);
  DO_TEST(signed_native_integer_quotient_rounding_modes);
  DO_TEST(unsigned_native_integer_quotient_rounding_modes);
  DO_TEST(signed_checked_integer_quotient_ownership);
  DO_TEST(unsigned_checked_integer_quotient_ownership);
  DO_TEST(signed_native_integer_quotient_overflow_recovery);
  DO_TEST(checked_native_integer_quotient_zero_recovery);
  DO_TEST(signed_native_integer_quotient_inverse_histories);
  DO_TEST(unsigned_native_integer_quotient_inverse_histories);
  DO_TEST(native_zero_pair_overwrites_previous_gcd);
  DO_TEST(minimum_left_lcm);
  DO_TEST(minimum_right_lcm);
  DO_TEST(distinct_policy_finite_lcm_matrix);
  DO_TEST(source_finite_asymmetric_minimum_is_not_only_abs);
  DO_TEST(signed_minimum_pair_bezout_overflow_recovery);
  DO_TEST(signed_zero_minimum_bezout_overflow_recovery);
END_MAIN
