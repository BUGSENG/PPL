/* Test checked integer arithmetic at power-of-two boundaries.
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
#include <cmath>
#include <limits>
#include <array>
#include <initializer_list>
#include <vector>

namespace {

// Compare native modulo with GMP, including masks reaching the sign bit
// and negative inputs whose unsigned remainder cannot fit in the result.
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

// Preserve exact negative powers of two, overflow reporting and both
// rounding directions when native division discards low bits.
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
    if (!check_float_conversion(-upper, ROUND_DOWN, V_EQ, min)
        || !check_float_conversion(below, ROUND_UP, V_LT_INF, min))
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

// Use GMP floor/ceiling as an oracle, avoiding native arithmetic on values
// that may overflow. An unrepresentable result has no value to compare.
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

// Conversion can overflow when rounding a fractional remainder even if
// its truncated integer part fits: test both ends and both directions.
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

// Exercise both directions independently: the minimum signed integer has
// a magnitude that only fits in the corresponding unsigned type.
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

// Cover all sign combinations, cancellation, zero, and overflow next to
// native bounds. GMP computes the exact answers without native overflow.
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

// GMP's integer square root supplies independent floor and remainder
// values; a nonzero remainder puts the exact root strictly between the
// two consecutive integer bounds. No native square can overflow here.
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

bool
native_square_root_bounds() {
  return check_native_square_roots<signed char>()
    && check_native_square_roots<unsigned char>()
    && check_native_square_roots<long long>()
    && check_native_square_roots<unsigned long long>();
}

// Unknown numerical results have no finite payload contract. Check their
// class and directed cause before asking the existing value oracle to
// read a successfully represented finite result.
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

// Keep the product representable to test the final accumulator operation
// independently. GMP supplies exact answers at both native endpoints.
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

bool
native_accumulator_bounds() {
  return check_native_accumulator_bounds<signed char>()
    && check_native_accumulator_bounds<unsigned char>()
    && check_native_accumulator_bounds<long long>()
    && check_native_accumulator_bounds<unsigned long long>();
}

// Cancellation after an overflowing intermediate product may yield an
// explicit unknown cause. Check that conservative diagnostic without
// imposing it on an implementation able to supply a precise safe bound.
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

bool
native_accumulator_unknown_causes() {
  return check_native_accumulator_unknown_causes<signed char>()
    && check_native_accumulator_unknown_causes<long long>();
}


// Form every expected power/result in GMP. Checking the Result before the
// payload also covers directed overflow without imposing value retention.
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

bool
native_signed_power_offsets() {
  return check_native_power_offsets<signed char>(false)
    && check_native_power_offsets<short>(false)
    && check_native_power_offsets<int>(false)
    && check_native_power_offsets<long long>(false);
}

bool
native_unsigned_binary_scales() {
  return check_native_power_offsets<unsigned char>(true)
    && check_native_power_offsets<unsigned short>(true)
    && check_native_power_offsets<unsigned int>(true)
    && check_native_power_offsets<unsigned long long>(true);
}

// Transparent arithmetic has no overflow detection. These inputs keep both
// the mathematical result and the native expression representable, and never
// shift a signed one into its sign bit or use an exponent at/above the width.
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

// Construct x = q*2^e+r, 0 <= r < 2^e. The literal q is the floor,
// independently of the binary-division routine under test.
using GMP_Binary_Number
  = Checked_Number<mpz_class, Check_Overflow_Policy<mpz_class>>;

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

bool
gmp_binary_zero_exponent_identity() {
  for (int value : {-13, -1, 0, 1, 13})
    if (!check_gmp_binary_cell(mpz_class(value), mpz_class(0), 0))
      return false;
  return true;
}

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

bool
gmp_binary_large_exact_multiples() {
  const mpz_class magnitude = (mpz_class(1) << 211) + 17;
  for (unsigned exponent : {1U, 130U, 257U})
    for (int sign : {-1, 1})
      if (!check_gmp_binary_cell(sign*magnitude, mpz_class(0), exponent))
        return false;
  return true;
}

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

bool
gmp_binary_division_aliases() {
  for (int quotient : {-6, -1, 0, 5})
    for (int remainder : {0, 1, 7})
      if (!check_gmp_binary_cell(mpz_class(quotient), mpz_class(remainder),
                                 3, true))
        return false;
  return true;
}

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
END_MAIN
