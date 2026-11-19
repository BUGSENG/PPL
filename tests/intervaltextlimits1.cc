/* Test interval text with reversed infinite limits and nonnumeric NaN.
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
#include <cmath>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  @verifies PPL-SPEC-000726
*/
struct Native_Real_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \tparam T Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-000726
*/
template <typename T>
using Native_Real =
  Interval<T, Interval_Info_Bitset<unsigned, Native_Real_Policy>>;

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \tparam Interval_Type Interval or geometric-domain type selected for the
    reference comparison.
  \param lower Lower endpoint of the reference interval.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
template <typename Interval_Type>
bool
reversed_infinite_limits(bool lower) {
  const std::array<const char*, 3> lower_cases = {
    {"[+inf,0]", "(+inf,-3/2]", "[+inf,-inf)"}};
  const std::array<const char*, 3> upper_cases = {
    {"[0,-inf]", "(-3/2,-inf)", "[+inf,-inf]"}};
  for (const char* literal : lower ? lower_cases : upper_cases) {
    Interval_Type value;
    std::istringstream input(std::string(literal) + " frame_end");
    std::string suffix;
    if (!(input >> value) || !(input >> suffix) || suffix != "frame_end" ||
        !value.OK() || !value.is_empty()) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \tparam Interval_Type Interval or geometric-domain type selected for the
    reference comparison.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
template <typename Interval_Type>
bool
nan_is_not_an_interval_number() {
  for (const char* literal : {"nan", "NaN", "NAN"}) {
    bool rejected = false;
    try {
      const Interval_Type invalid(literal);
      (void)invalid;
    } catch (const std::invalid_argument&) {
      rejected = true;
    }
    if (!rejected) {
      return false;
    }
  }
  for (const char* literal : {"[nan,0]", "[0,nan]", "(NaN,NaN)"}) {
    Interval_Type rejected;
    std::istringstream input(literal);
    input >> rejected;
    if (!input.fail()) {
      return false;
    }
    // No assertion about the partial destination after failed extraction.
  }
  return true;
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \tparam Operation Callable type applying the selected operation or
    independent check.
  \param operation Operation index selected by the independent model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
template <typename Operation>
bool
supported_text_types(const Operation& operation) {
  if (!operation.template check<Rational_Interval>()) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!operation.template check<Native_Real<float>>()) {
    return false;
  }
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if (!operation.template check<Native_Real<double>>()) {
    return false;
  }
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!operation.template check<Native_Real<long double>>()) {
    return false;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  @verifies PPL-SPEC-000726
*/
struct Reversed_Lower {
  /*!
    \brief Check interval text conversion against exact native range-boundary
      models.
    \tparam T Scalar or control type selected for this verification family.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-000726
  */
  template <typename T>
  bool
  check() const {
    return reversed_infinite_limits<T>(true);
  }
};

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  @verifies PPL-SPEC-000726
*/
struct Reversed_Upper {
  /*!
    \brief Check interval text conversion against exact native range-boundary
      models.
    \tparam T Scalar or control type selected for this verification family.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-000726
  */
  template <typename T>
  bool
  check() const {
    return reversed_infinite_limits<T>(false);
  }
};

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  @verifies PPL-SPEC-000726
*/
struct Reject_Nan {
  /*!
    \brief Check interval text conversion against exact native range-boundary
      models.
    \tparam T Scalar or control type selected for this verification family.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-000726
  */
  template <typename T>
  bool
  check() const {
    return nan_is_not_an_interval_number<T>();
  }
};

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
reversed_positive_infinite_lower_limits_are_empty() {
  return supported_text_types(Reversed_Lower());
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
reversed_negative_infinite_upper_limits_are_empty() {
  return supported_text_types(Reversed_Upper());
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
nan_text_is_rejected_instead_of_becoming_an_interval() {
  return supported_text_types(Reject_Nan());
}

/*!
  \brief Read finite rational text far outside a native format's exponent
    range. The rational model is constructed independently of the text
    reader.
  \param exponent Exponent of the exact power of two.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-000726
*/
mpq_class
text_power_of_two(int exponent) {
  mpz_class value = 1;
  const unsigned long magnitude =
    static_cast<unsigned long>(exponent < 0 ? -exponent : exponent);
  mpz_mul_2exp(value.get_mpz_t(), value.get_mpz_t(), magnitude);
  return exponent < 0 ? mpq_class(1, value) : mpq_class(value);
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-000726
*/
template <typename T>
mpq_class
exact_native_text_boundary(T value) {
  if (value == T(0)) {
    return 0;
  }
  const bool negative = value < T(0);
  int exponent;
  T fraction = std::frexp(negative ? -value : value, &exponent);
  mpz_class significand = 0;
  const int digits = std::numeric_limits<T>::digits;
  // Each operation is exact in radix two; accumulate the bits in GMP.
  for (int i = 0; i != digits; ++i) {
    fraction *= T(2);
    significand *= 2;
    if (fraction >= T(1)) {
      ++significand;
      fraction -= T(1);
    }
  }
  if (fraction != T(0)) {
    throw std::logic_error("incomplete native boundary decomposition");
  }
  const mpq_class result =
    mpq_class(significand) * text_power_of_two(exponent - digits);
  return negative ? -result : result;
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \param history Selected sequence of ownership or state transitions.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
template <typename T>
bool
prepare_native_text_history(Native_Real<T>& value, unsigned history) {
  switch (history) {
  case 0:
    value.assign(UNIVERSE);
    return !value.is_empty() && !value.is_bounded();
  case 1:
    value.assign(EMPTY);
    return value.is_empty();
  case 2:
    value.assign(2);
    return value.is_singleton();
  default:
    value.build(i_constraint(GREATER_THAN, -3), i_constraint(LESS_THAN, 4));
    return value.is_bounded() && !value.is_singleton() && !value.is_empty();
  }
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param lower_open Whether the lower endpoint is excluded.
  \param upper_open Whether the upper endpoint is excluded.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
template <typename T>
bool
read_native_finite_text(Native_Real<T>& value, const mpq_class& lower,
                        const mpq_class& upper, bool lower_open,
                        bool upper_open) {
  const std::string text = std::string(lower_open ? "(" : "[") +
                           lower.get_str() + "," + upper.get_str() +
                           (upper_open ? ")" : "]") + " frame_end";
  std::istringstream input(text);
#if PPL_CAN_CONTROL_FPU
  const auto saved = fpu_get_rounding_direction();
#endif // PPL_CAN_CONTROL_FPU
  std::string frame;
  input >> value >> frame;
  return !input.fail() && frame == "frame_end" && value.OK() &&
         !value.is_empty()
#if PPL_CAN_CONTROL_FPU
         && fpu_get_rounding_direction() == saved
#endif // PPL_CAN_CONTROL_FPU
    ;
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  @verifies PPL-SPEC-000726
*/
enum Finite_Native_Text_Case {
  NEGATIVE_OVERFLOW,
  POSITIVE_OPEN_OVERFLOW,
  POSITIVE_CLOSED_OVERFLOW,
  SPANNING_OPEN_OVERFLOW,
  SPANNING_CLOSED_OVERFLOW,
  NEGATIVE_OVERFLOW_POINT,
  POSITIVE_OVERFLOW_POINT,
  UNDERFLOW_POINT,
  UNDERFLOW_SEGMENT
};

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \tparam T Scalar or control type selected for this verification family.
  \param kind Selected finite or special value class.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
template <typename T>
bool
finite_native_text_case(Finite_Native_Text_Case kind) {
  if (std::numeric_limits<T>::radix != 2) {
    return true;
  }
  const mpq_class huge =
    text_power_of_two(std::numeric_limits<T>::max_exponent + 4);
  const T least = std::numeric_limits<T>::has_denorm == std::denorm_present
                    ? std::numeric_limits<T>::denorm_min()
                    : std::numeric_limits<T>::min();
  const int least_exponent =
    std::numeric_limits<T>::has_denorm == std::denorm_present
      ? std::numeric_limits<T>::min_exponent - std::numeric_limits<T>::digits
      : std::numeric_limits<T>::min_exponent - 1;
  const mpq_class exact_least = text_power_of_two(least_exponent);
  const mpq_class tiny = exact_least / 16;
  if (!(least > T(0)) || exact_native_text_boundary(least) != exact_least) {
    return false;
  }
  for (unsigned history = 0; history != 4; ++history) {
    for (bool lower_open : {false, true}) {
      for (bool upper_open : {false, true}) {
        if (((kind == POSITIVE_OPEN_OVERFLOW ||
              kind == SPANNING_OPEN_OVERFLOW) &&
             !upper_open) ||
            ((kind == POSITIVE_CLOSED_OVERFLOW ||
              kind == SPANNING_CLOSED_OVERFLOW) &&
             upper_open) ||
            ((kind == NEGATIVE_OVERFLOW_POINT ||
              kind == POSITIVE_OVERFLOW_POINT || kind == UNDERFLOW_POINT) &&
             (lower_open || upper_open))) {
          continue;
        }
        Native_Real<T> value;
        if (!prepare_native_text_history(value, history)) {
          return false;
        }
        if (kind == NEGATIVE_OVERFLOW || kind == POSITIVE_OPEN_OVERFLOW ||
            kind == POSITIVE_CLOSED_OVERFLOW) {
          // [-H,0] and [0,H] have one infinite native boundary.  The
          // exactly representable zero retains its requested bracket.
          // A finite H rounds strictly below +infinity, so a closed
          // source upper bracket still needs an open native upper bound.
          const mpq_class lower =
            kind == NEGATIVE_OVERFLOW ? -huge : mpq_class(0);
          const mpq_class upper =
            kind == NEGATIVE_OVERFLOW ? mpq_class(0) : huge;
          if (!read_native_finite_text(value, lower, upper, lower_open,
                                       upper_open) ||
              value.is_bounded() || value.is_singleton() ||
              value.lower_is_boundary_infinity() !=
                (kind == NEGATIVE_OVERFLOW) ||
              value.upper_is_boundary_infinity() !=
                (kind != NEGATIVE_OVERFLOW) ||
              !value.contains(mpq_class((lower + upper) / 2))) {
            return false;
          }
          if (kind == NEGATIVE_OVERFLOW) {
            if (value.upper() != T(0) ||
                value.upper_is_open() != upper_open ||
                value.contains(mpq_class(0)) == upper_open ||
                value.contains(mpq_class(1))) {
              return false;
            }
          } else if (value.lower() != T(0) || !value.upper_is_open() ||
                     value.lower_is_open() != lower_open ||
                     value.contains(mpq_class(0)) == lower_open ||
                     value.contains(mpq_class(-1))) {
            return false;
          }
        } else if (kind == SPANNING_OPEN_OVERFLOW ||
                   kind == SPANNING_CLOSED_OVERFLOW) {
          // Both source endpoints are finite; neither rounded infinite
          // boundary is a member of the enclosing real interval.
          if (!read_native_finite_text(value, -huge, huge, lower_open,
                                       upper_open) ||
              !value.is_universe() || value.is_singleton() ||
              !value.lower_is_boundary_infinity() ||
              !value.upper_is_boundary_infinity() || !value.lower_is_open() ||
              !value.upper_is_open() || !value.contains(mpq_class(-huge)) ||
              !value.contains(huge)) {
            return false;
          }
        } else {
          for (int sign : {-1, 1}) {
            if ((kind == NEGATIVE_OVERFLOW_POINT && sign > 0) ||
                (kind == POSITIVE_OVERFLOW_POINT && sign < 0)) {
              continue;
            }
            // Reset the same cached history before each sign as well.
            if (!prepare_native_text_history(value, history)) {
              return false;
            }
            if (kind == NEGATIVE_OVERFLOW_POINT ||
                kind == POSITIVE_OVERFLOW_POINT) {
              // The original is the finite singleton {sign*H}.  Directed
              // conversion yields the literal max-to-infinity ray.
              if (!read_native_finite_text(value, sign * huge, sign * huge,
                                           false, false) ||
                  value.is_bounded() || value.is_singleton() ||
                  value.lower_is_boundary_infinity() != (sign < 0) ||
                  value.upper_is_boundary_infinity() != (sign > 0) ||
                  !value.contains(mpq_class(sign * huge))) {
                return false;
              }
              const T finite = sign < 0 ? value.upper() : value.lower();
              if (finite !=
                    static_cast<T>(sign) * std::numeric_limits<T>::max() ||
                  !(exact_native_text_boundary(finite) * sign < huge)) {
                return false;
              }
              if (kind == POSITIVE_OVERFLOW_POINT) {
                // M < H < +inf forces the native enclosure (M,+inf),
                // including both strict boundary relations even though
                // the original singleton was written with two brackets.
                const mpq_class exact_max =
                  exact_native_text_boundary(std::numeric_limits<T>::max());
                if (!value.lower_is_open() || !value.upper_is_open() ||
                    value.contains(exact_max) ||
                    !value.contains(mpq_class(2 * huge))) {
                  return false;
                }
              }
            } else {
              // For a singleton or a short nonempty segment strictly
              // inside (0,least), both directed bounds are forced.
              const mpq_class lower =
                sign < 0 ? -tiny * (kind == UNDERFLOW_POINT ? 1 : 3) : tiny;
              const mpq_class upper =
                sign < 0
                  ? mpq_class(-tiny)
                  : mpq_class(tiny * (kind == UNDERFLOW_POINT ? 1 : 3));
              const bool singleton = kind == UNDERFLOW_POINT;
              if (!read_native_finite_text(value, lower, upper,
                                           singleton ? false : lower_open,
                                           singleton ? false : upper_open) ||
                  !value.is_bounded() || value.is_singleton() ||
                  value.lower() != (sign < 0 ? -least : T(0)) ||
                  value.upper() != (sign < 0 ? T(0) : least) ||
                  !(exact_native_text_boundary(value.lower()) < lower) ||
                  !(upper < exact_native_text_boundary(value.upper())) ||
                  !value.contains(mpq_class((lower + upper) / 2))) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \tparam Kind Selected expression classification tag.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
template <Finite_Native_Text_Case Kind>
bool
supported_finite_native_text() {
#if PPL_SUPPORTED_FLOAT
  if (!finite_native_text_case<float>(Kind)) {
    return false;
  }
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if (!finite_native_text_case<double>(Kind)) {
    return false;
  }
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!finite_native_text_case<long double>(Kind)) {
    return false;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
finite_negative_overflow_input_replaces_cached_history() {
  return supported_finite_native_text<NEGATIVE_OVERFLOW>();
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
finite_positive_open_overflow_input_replaces_cached_history() {
  return supported_finite_native_text<POSITIVE_OPEN_OVERFLOW>();
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
finite_spanning_open_overflow_input_encloses_the_original_segment() {
  return supported_finite_native_text<SPANNING_OPEN_OVERFLOW>();
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
finite_negative_overflow_singleton_input_has_literal_native_ray_bounds() {
  return supported_finite_native_text<NEGATIVE_OVERFLOW_POINT>();
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
finite_positive_closed_overflow_input_preserves_the_finite_lower_bracket() {
  return supported_finite_native_text<POSITIVE_CLOSED_OVERFLOW>();
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
finite_positive_overflow_singleton_input_has_an_open_native_ray() {
  return supported_finite_native_text<POSITIVE_OVERFLOW_POINT>();
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
finite_spanning_closed_overflow_input_has_open_infinite_bounds() {
  return supported_finite_native_text<SPANNING_CLOSED_OVERFLOW>();
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
finite_underflow_singleton_input_has_adjacent_native_bounds() {
  return supported_finite_native_text<UNDERFLOW_POINT>();
}

/*!
  \brief Check interval text conversion against exact native range-boundary
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
finite_underflow_segment_input_preserves_exact_enclosure_and_frame() {
  return supported_finite_native_text<UNDERFLOW_SEGMENT>();
}

} // namespace

BEGIN_MAIN
DO_TEST(reversed_positive_infinite_lower_limits_are_empty);
DO_TEST(reversed_negative_infinite_upper_limits_are_empty);
DO_TEST(nan_text_is_rejected_instead_of_becoming_an_interval);
DO_TEST(finite_negative_overflow_input_replaces_cached_history);
DO_TEST(finite_positive_open_overflow_input_replaces_cached_history);
DO_TEST(finite_spanning_open_overflow_input_encloses_the_original_segment);
DO_TEST(
  finite_negative_overflow_singleton_input_has_literal_native_ray_bounds);
DO_TEST(
  finite_positive_closed_overflow_input_preserves_the_finite_lower_bracket);
DO_TEST(finite_positive_overflow_singleton_input_has_an_open_native_ray);
DO_TEST(finite_spanning_closed_overflow_input_has_open_infinite_bounds);
DO_TEST(finite_underflow_singleton_input_has_adjacent_native_bounds);
DO_TEST(finite_underflow_segment_input_preserves_exact_enclosure_and_frame);
END_MAIN
