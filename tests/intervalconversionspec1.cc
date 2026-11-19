/* Finite interval cutoff conversions and integer normalization.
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

#include "ppl-config.h"
#include "intervals_defs.hh"
#include "checked_numeric_limits.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000686
  @verifies PPL-SPEC-000687
  @verifies PPL-SPEC-000688
*/
bool
satisfies(Result relation, const mpq_class& candidate,
          const mpq_class& cutoff) {
  const bool below = candidate < cutoff, equal = candidate == cutoff;
  switch (relation) {
  case V_EMPTY:
    return false;
  case V_LGE:
    return true;
  case V_EQ:
    return equal;
  case V_LT:
    return below;
  case V_LE:
    return below || equal;
  case V_GT:
    return !below && !equal;
  case V_GE:
    return !below;
  case V_NE:
    return !equal;
  default:
    return false;
  }
}

/*!
  @verifies PPL-SPEC-000686
  @verifies PPL-SPEC-000687
  @verifies PPL-SPEC-000688
*/
template <typename T>
mpq_class
exact(const T& value) {
  if constexpr (std::is_floating_point<T>::value) {
    if (value == T(0)) {
      return mpq_class(0);
    }
    const bool negative = value < T(0);
    int exponent;
    T mantissa = std::frexp(negative ? -value : value, &exponent);
    mpz_class significand(0);
    const int precision = std::numeric_limits<T>::digits;
    for (int k = 0; k != precision; ++k) {
      mantissa *= T(2);
      significand *= 2;
      if (mantissa >= T(1)) {
        ++significand;
        mantissa -= T(1);
      }
    }
    if (negative) {
      significand = -significand;
    }
    mpq_class result(significand);
    if (exponent >= precision) {
      result *= mpz_class(1) << (exponent - precision);
    } else {
      result /= mpz_class(1) << (precision - exponent);
    }
    return result;
  } else if constexpr (std::is_integral<T>::value) {
    return mpq_class(std::to_string(value));
  } else {
    return mpq_class(value);
  }
}

/*!
  @verifies PPL-SPEC-000686
  @verifies PPL-SPEC-000687
  @verifies PPL-SPEC-000688
*/
template <typename T, typename Policy>
mpq_class
exact(const Checked_Number<T, Policy>& value) {
  return exact(value.raw_value());
}

/*!
  \brief Scalar carrier for independent interval cutoff conversion controls.
  \tparam T Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-000686
  @verifies PPL-SPEC-000687
  @verifies PPL-SPEC-000688
*/
template <typename T>
using Checked = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;

/*!
  @verifies PPL-SPEC-000686
  @verifies PPL-SPEC-000687
  @verifies PPL-SPEC-000688
*/
const std::array<Result, 8> relations{
  {V_EMPTY, V_LGE, V_EQ, V_LT, V_LE, V_GT, V_GE, V_NE}};

/*!
  @verifies PPL-SPEC-000686
  @verifies PPL-SPEC-000687
  @verifies PPL-SPEC-000688
*/
std::vector<mpq_class>
cutoffs() {
  std::vector<mpq_class> result;
  for (int numerator = -11; numerator != 12; ++numerator) {
    for (int denominator : {1, 2, 3, 5}) {
      mpq_class value(numerator, denominator);
      value.canonicalize();
      result.push_back(value);
    }
  }
  return result;
}

/*!
  \brief Cutoff control that detects reading an absent boundary value.
  @verifies PPL-SPEC-000686
  @verifies PPL-SPEC-000687
  @verifies PPL-SPEC-000688
*/
struct Absent_Cutoff : I_Constraint_Common<Absent_Cutoff> {
  Result relation;

  /*!
    \brief Cutoff control that detects reading an absent boundary value.
    \param value Value supplied to this contract check.
    @verifies PPL-SPEC-000686
    @verifies PPL-SPEC-000687
    @verifies PPL-SPEC-000688
  */
  explicit Absent_Cutoff(Result value) : relation(value) {
  }

  /*!
    \brief Cutoff control that detects reading an absent boundary value.
    \return Reference value produced by this independent control.
    @verifies PPL-SPEC-000686
    @verifies PPL-SPEC-000687
    @verifies PPL-SPEC-000688
  */
  Result
  rel() const {
    return relation;
  }

  /*!
    \brief Cutoff control that detects reading an absent boundary value.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000686
    @verifies PPL-SPEC-000687
    @verifies PPL-SPEC-000688
  */
  const mpq_class&
  value() const {
    throw std::logic_error("unused cutoff was read");
  }
};

/*! @verifies PPL-SPEC-000686 Checks empty/unconstrained conversion without
   reading a cutoff.
    @verifies PPL-SPEC-000687 Checks unchanged paired outputs when neither
   cutoff is needed.
    @verifies PPL-SPEC-000688 Checks degenerate integer normalization without
   reading a cutoff.
*/
bool
absent_cutoffs() {
  for (Result relation : {V_EMPTY, V_LGE}) {
    const Absent_Cutoff source(relation);
    int first = 17, second = 19;
    Result rel2 = V_EQ;
    if (source.convert_real(first) != relation || first != 17 ||
        source.convert_real(first, rel2, second) != V_LGE ||
        rel2 != relation || first != 17 || second != 19 ||
        source.convert_integer(first) != relation || first != 17) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000686
  @verifies PPL-SPEC-000687
  @verifies PPL-SPEC-000688
*/
template <typename T>
bool
single_cutoffs() {
  for (const mpq_class& cutoff : cutoffs()) {
    if constexpr (std::is_integral<T>::value && std::is_unsigned<T>::value) {
      if (cutoff < 2) {
        continue;
      }
    }
    for (Result relation : relations) {
      const auto source = i_constraint(relation, cutoff, By_Value());
      T target(17);
      const Result converted = source.convert_real(target);
      if (converted != V_EMPTY && converted != V_LGE &&
          result_class(converted) != VC_NORMAL) {
        return false;
      }
      if ((relation == V_EMPTY || relation == V_LGE) &&
          (converted != relation || exact(target) != 17)) {
        return false;
      }
      for (int numerator = -48; numerator != 49; ++numerator) {
        T candidate(numerator);
        if constexpr (std::is_floating_point<T>::value ||
                      std::is_same<T, mpq_class>::value) {
          candidate /= T(4);
        }
        const mpq_class value = exact(candidate);
        if (satisfies(relation, value, cutoff) !=
            satisfies(converted, value, exact(target))) {
          return false;
        }
      }
      if (source.rel() != relation || source.value() != cutoff) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000686 Checks exact represented-carrier predicates for
 * finite single-cut conversions. */
bool
single_exact_carriers() {
#define CHECK_NATIVE(T)                                                      \
  if (!single_cutoffs<T>())                                                  \
  return false
  CHECK_NATIVE(char);
  CHECK_NATIVE(signed char);
  CHECK_NATIVE(unsigned char);
  CHECK_NATIVE(short);
  CHECK_NATIVE(unsigned short);
  CHECK_NATIVE(int);
  CHECK_NATIVE(unsigned int);
  CHECK_NATIVE(long);
  CHECK_NATIVE(unsigned long);
  CHECK_NATIVE(long long);
  CHECK_NATIVE(unsigned long long);
#undef CHECK_NATIVE
  return single_cutoffs<Checked<int>>() &&
         single_cutoffs<Checked<mpz_class>>() &&
         single_cutoffs<Checked<mpq_class>>() &&
         single_cutoffs<mpz_class>() && single_cutoffs<mpq_class>();
}

/*!
  @verifies PPL-SPEC-000686
  @verifies PPL-SPEC-000687
  @verifies PPL-SPEC-000688
*/
template <typename T>
bool
paired_cutoffs() {
  for (const mpq_class& cutoff : cutoffs()) {
    if constexpr (std::is_integral<T>::value && std::is_unsigned<T>::value) {
      if (cutoff < 2) {
        continue;
      }
    }
    for (Result relation : relations) {
      const auto source = i_constraint(relation, cutoff, By_Value());
      T first(17), second(19);
      Result second_relation = V_EMPTY;
      const Result first_relation =
        source.convert_real(first, second_relation, second);
      if (relation != V_EQ &&
          (first_relation != V_LGE || exact(first) != 17)) {
        return false;
      }
      if (relation == V_EQ && exact(second) == cutoff &&
          (first_relation != V_LGE || second_relation != V_EQ)) {
        return false;
      }
      if constexpr (std::is_same<T, mpq_class>::value) {
        if (relation == V_EQ && cutoff.get_den() == 1 && exact(first) != 17) {
          return false;
        }
      }
      if constexpr (std::is_integral<T>::value ||
                    std::is_same<T, mpz_class>::value) {
        if (relation == V_EQ && cutoff.get_den() != 1) {
          mpz_class floor, ceil;
          mpz_fdiv_q(floor.get_mpz_t(), cutoff.get_num_mpz_t(),
                     cutoff.get_den_mpz_t());
          mpz_cdiv_q(ceil.get_mpz_t(), cutoff.get_num_mpz_t(),
                     cutoff.get_den_mpz_t());
          if (exact(first) != floor || exact(second) != ceil ||
              (first_relation != V_GT && first_relation != V_GE) ||
              (second_relation != V_LT && second_relation != V_LE)) {
            return false;
          }
        }
      }
      for (int n = -64; n != 65; ++n) {
        mpq_class candidate(n, 7);
        candidate.canonicalize();
        const bool included =
          satisfies(first_relation, candidate, exact(first)) &&
          satisfies(second_relation, candidate, exact(second));
        if (satisfies(relation, candidate, cutoff) && !included) {
          return false;
        }
      }
      if (relation == V_EQ &&
          !(satisfies(first_relation, cutoff, exact(first)) &&
            satisfies(second_relation, cutoff, exact(second)))) {
        return false;
      }
      if (source.rel() != relation || source.value() != cutoff) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000687 Checks finite paired-cut enclosures and
 * preserved unused output for exact rational and quantized integer
 * destinations. */
bool
paired_real_cutoffs() {
#define CHECK_NATIVE(T)                                                      \
  if (!paired_cutoffs<T>())                                                  \
  return false
  CHECK_NATIVE(char);
  CHECK_NATIVE(signed char);
  CHECK_NATIVE(unsigned char);
  CHECK_NATIVE(short);
  CHECK_NATIVE(unsigned short);
  CHECK_NATIVE(int);
  CHECK_NATIVE(unsigned int);
  CHECK_NATIVE(long);
  CHECK_NATIVE(unsigned long);
  CHECK_NATIVE(long long);
  CHECK_NATIVE(unsigned long long);
#undef CHECK_NATIVE
  return paired_cutoffs<Checked<int>>() &&
         paired_cutoffs<Checked<mpz_class>>() &&
         paired_cutoffs<Checked<mpq_class>>() &&
         paired_cutoffs<mpz_class>() && paired_cutoffs<mpq_class>();
}

/*!
  @verifies PPL-SPEC-000686
  @verifies PPL-SPEC-000687
  @verifies PPL-SPEC-000688
*/
template <typename T>
bool
integral_cutoffs() {
  for (const mpq_class& cutoff : cutoffs()) {
    if constexpr (std::is_integral<T>::value && std::is_unsigned<T>::value) {
      if (cutoff < 2) {
        continue;
      }
    }
    for (Result relation : relations) {
      const auto source = i_constraint(relation, cutoff, By_Value());
      T target(17);
      const Result converted = source.convert_integer(target);
      const mpq_class boundary = exact(target);
      if (converted != V_EMPTY && converted != V_LGE &&
          result_class(converted) != VC_NORMAL) {
        return false;
      }
      for (int value = -15; value != 16; ++value) {
        if (satisfies(relation, mpq_class(value), cutoff) !=
            satisfies(converted, mpq_class(value), boundary)) {
          return false;
        }
      }
      if (converted == V_LT || converted == V_GT) {
        return false;
      }
      if ((converted != V_EMPTY && converted != V_LGE) &&
          boundary.get_den() != 1) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000688 Checks integer-valued constraints against
 * independent exact rational predicates. */
bool
normalized_integer_cutoffs() {
#define CHECK_NATIVE(T)                                                      \
  if (!integral_cutoffs<T>())                                                \
  return false
  CHECK_NATIVE(char);
  CHECK_NATIVE(signed char);
  CHECK_NATIVE(unsigned char);
  CHECK_NATIVE(short);
  CHECK_NATIVE(unsigned short);
  CHECK_NATIVE(int);
  CHECK_NATIVE(unsigned int);
  CHECK_NATIVE(long);
  CHECK_NATIVE(unsigned long);
  CHECK_NATIVE(long long);
  CHECK_NATIVE(unsigned long long);
#undef CHECK_NATIVE
  return integral_cutoffs<Checked<int>>() &&
         integral_cutoffs<Checked<mpz_class>>() &&
         integral_cutoffs<Checked<mpq_class>>() &&
         integral_cutoffs<mpz_class>() && integral_cutoffs<mpq_class>();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-000686
  @verifies PPL-SPEC-000687
  @verifies PPL-SPEC-000688
*/
template <typename F>
bool
floating_cases() {
  if (!single_cutoffs<F>() || !paired_cutoffs<F>() ||
      !integral_cutoffs<F>()) {
    return false;
  }
  if (!single_cutoffs<Checked<F>>() || !paired_cutoffs<Checked<F>>() ||
      !integral_cutoffs<Checked<F>>()) {
    return false;
  }
  const F one(1), next = std::nextafter(one, F(2));
  const mpq_class middle = (exact(one) + exact(next)) / 2;
  for (Result relation : relations) {
    const auto source = i_constraint(relation, middle, By_Value());
    F target(17);
    const Result converted = source.convert_real(target);
    for (F value :
         {std::nextafter(one, F(0)), one, next, std::nextafter(next, F(2))}) {
      if (satisfies(relation, exact(value), middle) !=
          satisfies(converted, exact(value), exact(target))) {
        return false;
      }
    }
    if (relation == V_EQ) {
      F first(17), second(19);
      Result rel2 = V_EMPTY;
      const Result rel1 = source.convert_real(first, rel2, second);
      if (!satisfies(rel1, middle, exact(first)) ||
          !satisfies(rel2, middle, exact(second)) || first != one ||
          second != next) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000686 Checks finite native representable-carrier
   equivalence, including half-ULP cutoffs.
    @verifies PPL-SPEC-000687 Checks outward two-cut point enclosure at
   adjacent native values.
    @verifies PPL-SPEC-000688 Checks integer normalization where unit
   adjustments are representable.
*/
bool
native_cutoffs() {
  const int previous = std::fegetround();

  struct Restore {
    int direction;

    ~Restore() {
      std::fesetround(direction);
    }
  } restore{previous};

  if (previous == -1 || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!floating_cases<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!floating_cases<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!floating_cases<long double>()) {
    return false;
  }
#endif
  return std::fegetround() == FE_UPWARD;
}
#endif
} // namespace

/*!
  \brief Run the intervalconversionspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000686
  @verifies PPL-SPEC-000687
  @verifies PPL-SPEC-000688
*/
int
main() {
#define RUN_CASE(name)                                                       \
  do {                                                                       \
    if (!name()) {                                                           \
      std::cerr << #name << " failed\n";                                     \
      return 1;                                                              \
    }                                                                        \
  } while (false)
  RUN_CASE(absent_cutoffs);
  RUN_CASE(single_exact_carriers);
  RUN_CASE(paired_real_cutoffs);
  RUN_CASE(normalized_integer_cutoffs);
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  RUN_CASE(native_cutoffs);
#endif
#undef RUN_CASE
  return 0;
}
