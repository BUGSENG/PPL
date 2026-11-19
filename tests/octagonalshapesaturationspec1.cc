/* Independent rational models for octagonal bound tuples.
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
#include "octagonalshapevalueoracle.hh"
#include <array>
#include <cstdint>
#include <limits>
#include <sstream>
#include <type_traits>

namespace Parma_Polyhedra_Library {

struct Octagonal_Shape_Status_Test_Access {
  /*!
    @verifies PPL-SPEC-001229
  */
  template <typename T>
  static bool
  rejects_violated_native_coherence() {
    const Variable x(0), y(1);
    Octagonal_Shape<T> value(2);
    value.add_constraint(x == 0);
    value.add_constraint(y == 0);
    if (value.is_empty() || !value.OK()) {
      return false;
    }
    // Preserve live owned storage while weakening one binary entry beyond
    // the zero bound required by its two unchanged doubled unary bounds.
    const auto saved = value.matrix[2][0];
    assign_r(value.matrix[2][0], 1, ROUND_NOT_NEEDED);
    const bool rejected = !value.OK();
    value.matrix[2][0] = saved;
    return rejected && value.OK();
  }

  /* @verifies PPL-SPEC-001146
     @verifies PPL-SPEC-001229
     @verifies PPL-SPEC-001230
     @verifies PPL-SPEC-001231 */
  template <typename T>
  static bool
  strongly_closed(const Octagonal_Shape<T>& x) {
    return x.marked_strongly_closed();
  }
};
} // namespace Parma_Polyhedra_Library

namespace {

namespace V = Octagonal_Shape_Value_Oracle;
/*!
  @verifies PPL-SPEC-001229
*/
using Access = Parma_Polyhedra_Library::Octagonal_Shape_Status_Test_Access;

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
*/
bool
failure(int line) {
  nout << "saturating normalization check at line " << line << '\n';
  return false;
}

/*!
  @verifies PPL-SPEC-001146
*/
template <typename T>
bool
finite_value(const typename Octagonal_Shape<T>::coefficient_type& value) {
  return !is_plus_infinity(value) && !is_minus_infinity(value) &&
         !is_not_a_number(value);
}

/*!
  @verifies PPL-SPEC-001146
*/
template <typename T>
bool
exhaustive_average() {
  using N = typename Octagonal_Shape<T>::coefficient_type;
  static_assert(sizeof(T) == 1 && std::numeric_limits<T>::is_integer);
  unsigned pairs = 0;
  for (int i = std::numeric_limits<T>::lowest();
       i <= std::numeric_limits<T>::max(); ++i) {
    N a;
    raw_value(a) = static_cast<T>(i);
    if (!finite_value<T>(a)) {
      continue;
    }
    for (int j = std::numeric_limits<T>::lowest();
         j <= std::numeric_limits<T>::max(); ++j) {
      N b, result;
      raw_value(b) = static_cast<T>(j);
      if (!finite_value<T>(b)) {
        continue;
      }
      // Widening to int makes the literal sum exact for every 8-bit pair.
      const int sum = i + j;
      const int ceiling = sum / 2 + (sum > 0 && sum % 2 != 0);
      Implementation::Octagonal_Shapes::finite_upward_average_assign(result,
                                                                     a, b);
      if (raw_value(result) != ceiling) {
        return failure(__LINE__);
      }
      N left = a, right = b;
      Implementation::Octagonal_Shapes::finite_upward_average_assign(left,
                                                                     left, b);
      Implementation::Octagonal_Shapes::finite_upward_average_assign(right, a,
                                                                     right);
      if (raw_value(left) != ceiling || raw_value(right) != ceiling) {
        return failure(__LINE__);
      }
      ++pairs;
    }
  }
  // Three encodings are reserved for the two infinities and NaN.
  return pairs == 253U * 253U;
}

/*! @verifies PPL-SPEC-001146 Checks all admitted signed and unsigned 8-bit
 * finite averages against an exact widened-sum oracle, both operand orders,
 * odd signs, range endpoints and overlap with either input. */
bool
complete_finite_eight_bit_averages() {
  return exhaustive_average<std::int8_t>() &&
         exhaustive_average<std::uint8_t>();
}

/*!
  @verifies PPL-SPEC-001146
*/
template <typename T>
bool
endpoint_average() {
  using N = typename Octagonal_Shape<T>::coefficient_type;
  const T low = std::numeric_limits<T>::lowest();
  const T high = std::numeric_limits<T>::max();
  const std::array<T, 12> values = {
    low,  T(low + 1),  T(low + 2),  T(low / 2),  T(-1),       T(0),
    T(1), T(high / 2), T(high - 3), T(high - 2), T(high - 1), high};
  for (const T a_value : values) {
    for (const T b_value : values) {
      N a, b, result;
      raw_value(a) = a_value;
      raw_value(b) = b_value;
      if (!finite_value<T>(a) || !finite_value<T>(b)) {
        continue;
      }
      // Quotients cannot overflow their sum. Only the two small remainders
      // remain to be combined, independently of midpoint's difference
      // formula.
      const int remainder = int(a_value % 2) + int(b_value % 2);
      const int carry = remainder / 2 + (remainder > 0 && remainder % 2 != 0);
      const T ceiling = a_value / 2 + b_value / 2 + carry;
      Implementation::Octagonal_Shapes::finite_upward_average_assign(result,
                                                                     a, b);
      if (raw_value(result) != ceiling) {
        return failure(__LINE__);
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001146
*/
template <typename T, typename = void>
struct Has_Checked_Integer_Specials : std::false_type {};

/* @verifies PPL-SPEC-001146 */
template <typename T>
struct Has_Checked_Integer_Specials<
  T,
  std::void_t<
    decltype(sizeof(
      Checked::is_pinf_function_struct<WRD_Extended_Number_Policy, T>)),
    decltype(sizeof(
      Checked::is_minf_function_struct<WRD_Extended_Number_Policy, T>)),
    decltype(sizeof(
      Checked::is_nan_function_struct<WRD_Extended_Number_Policy, T>)),
    decltype(sizeof(
      Checked::is_pinf_function_struct<Debug_WRD_Extended_Number_Policy, T>)),
    decltype(sizeof(
      Checked::is_minf_function_struct<Debug_WRD_Extended_Number_Policy, T>)),
    decltype(sizeof(
      Checked::is_nan_function_struct<Debug_WRD_Extended_Number_Policy, T>))>>
  : std::true_type {};

/*!
  @verifies PPL-SPEC-001146
*/
template <typename T>
bool
configured_endpoint_average() {
  if constexpr (Has_Checked_Integer_Specials<T>::value) {
    return endpoint_average<T>();
  } else {
    return true;
  }
}

/*! @verifies PPL-SPEC-001146 Checks larger native finite endpoints using
 * exact quotient/remainder arithmetic; 128-bit wrappers participate only
 * when their checked-number backend is actually available. */
bool
wider_finite_endpoint_averages() {
  return endpoint_average<std::int16_t>() &&
         endpoint_average<std::uint16_t>() &&
         endpoint_average<std::int32_t>() &&
         endpoint_average<std::uint32_t>() &&
         endpoint_average<std::int64_t>() && endpoint_average<std::uint64_t>()
#if defined(__SIZEOF_INT128__)
         && configured_endpoint_average<__int128_t>() &&
         configured_endpoint_average<__uint128_t>()
#endif
    ;
}

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
*/
template <typename T>
bool
half_sum_normalization(int lower, int step) {
  const Variable x(0), y(1), z(2);
  Octagonal_Shape<T> value(3);
  value.add_constraint(x >= lower);
  value.add_constraint(y <= 0);
  value.add_constraint(z - y <= step);
  const auto before = V::observe(value);
  if (!value.OK()) {
    return failure(__LINE__);
  }
  Checked_Number<mpq_class, Extended_Number_Policy> result;
  if (!rectilinear_distance_assign(result, value, value, ROUND_UP) ||
      result != 0 || !value.OK() || !Access::strongly_closed(value)) {
    return failure(__LINE__);
  }
  const auto after = V::observe(value);
  if (!V::same(3, before.rows, after.rows)) {
    return failure(__LINE__);
  }
  // The finite implied signed sum is supplied independently by the source
  // halfspaces, even when the old native unary sum overflowed before /2.
  const auto range = V::range(3, after.rows, {{-1, 0, 1}, 0, 1});
  return !range.axis.upper_infinite && range.axis.upper == step - lower;
}

/*! @verifies PPL-SPEC-001146
 * @verifies PPL-SPEC-001229
 * @verifies PPL-SPEC-001230
 * @verifies PPL-SPEC-001231 Checks public normalization with finite signed
 * and unsigned half-sums whose intermediate doubled sum exceeds the range;
 * independent rational rows retain the exact represented source set. */
bool
finite_half_sums_keep_normalized_sources_valid() {
  return half_sum_normalization<std::int8_t>(-63, 33)
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 16
         && half_sum_normalization<unsigned char>(-126, 64)
#endif
    ;
}

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
*/
template <typename T>
bool
saturating_nonfixed_cache(int lower, int link) {
  const Variable a(0), b(1), c(2);
  Octagonal_Shape<T> value(3);
  value.add_constraint(a >= 0);
  value.add_constraint(c >= -lower);
  value.add_constraint(c - b <= link);
  const auto before = V::observe(value);
  Checked_Number<mpq_class, Extended_Number_Policy> result;
  if (!rectilinear_distance_assign(result, value, value, ROUND_UP) ||
      result != 0 || !value.OK() || !Access::strongly_closed(value)) {
    return failure(__LINE__);
  }
  const auto after = V::observe(value);
  if (!V::same(3, before.rows, after.rows)) {
    return failure(__LINE__);
  }
  // Inserting an entailed row permits another safe closure pass. It may
  // tighten stored entries without making the first representation invalid.
  const int implied_bound = lower + link;
  value.add_constraint(a + b >= -implied_bound);
  if (value.is_empty() || !value.OK()) {
    return failure(__LINE__);
  }
  return V::same(3, before.rows, V::observe(value).rows);
}

/*! @verifies PPL-SPEC-001146
 * @verifies PPL-SPEC-001229
 * @verifies PPL-SPEC-001230
 * @verifies PPL-SPEC-001231 Checks saturating signed/unsigned closure that
 * need not be a fixed point while preserving native coherence and geometry.
 */
bool
saturating_nonidempotence_is_not_an_invariant_failure() {
  return saturating_nonfixed_cache<std::int8_t>(62, 40)
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 16
         && saturating_nonfixed_cache<unsigned char>(125, 78)
#endif
    ;
}

/*! @verifies PPL-SPEC-001146
 * @verifies PPL-SPEC-001155
 * @verifies PPL-SPEC-001156
 * @verifies PPL-SPEC-001206
 * @verifies PPL-SPEC-001229 Checks that signed translation retains the
 * required semantic-query answers after a doubled bound becomes finite. */
bool
translated_caches_keep_required_query_answers() {
  const Variable x(0), y(1);
  Octagonal_Shape<std::int8_t> value(2);
  value.add_constraint(y == 0);
  value.add_constraint(x >= 50);
  value.add_constraint(x + y <= 64);
  value.add_constraint(x - y <= 64);
  value.affine_image(x, x - 1);
  Octagonal_Shape<std::int8_t> expected(2);
  expected.add_constraint(y == 0);
  expected.add_constraint(x >= 49);
  expected.add_constraint(x <= 63);
  return value.OK() && value.is_bounded() && value.bounds_from_above(x) &&
         value.bounds_from_below(x) && value == expected &&
         expected == value && value.contains(expected) &&
         expected.contains(value);
}

/*! @verifies PPL-SPEC-001229 Checks that bounded integer certification
 * still rejects violated native strong coherence with safely owned storage
 * and complete restoration before ordinary use. */
bool
native_coherence_remains_a_checked_invariant() {
  std::ostringstream diagnostics;

  struct Restore_Cerr {
    std::streambuf* saved;

    explicit Restore_Cerr(std::streambuf* target)
      : saved(std::cerr.rdbuf(target)) {
    }

    ~Restore_Cerr() {
      std::cerr.rdbuf(saved);
    }
  } restore(diagnostics.rdbuf());

  return Access::rejects_violated_native_coherence<std::int8_t>() &&
         Access::rejects_violated_native_coherence<std::int16_t>() &&
         Access::rejects_violated_native_coherence<std::int32_t>() &&
         Access::rejects_violated_native_coherence<std::int64_t>() &&
         Access::rejects_violated_native_coherence<unsigned char>();
}
} // namespace

BEGIN_MAIN
DO_TEST(complete_finite_eight_bit_averages);
DO_TEST(wider_finite_endpoint_averages);
DO_TEST(finite_half_sums_keep_normalized_sources_valid);
DO_TEST(saturating_nonidempotence_is_not_an_invariant_failure);
DO_TEST(native_coherence_remains_a_checked_invariant);
DO_TEST(translated_caches_keep_required_query_answers);
END_MAIN
