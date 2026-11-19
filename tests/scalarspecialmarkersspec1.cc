/* Typed scalar special-marker assignment tests.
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
#include "Checked_Number_defs.hh"
#include "WRD_coefficient_types_defs.hh"
#include <algorithm>
#include <array>
#include <cfenv>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
*/
template <typename I, bool Infinity, bool Nan>
struct Marker_Policy : Check_Overflow_Policy<I> {
  static constexpr bool has_infinity = Infinity;
  static constexpr bool has_nan = Nan;

  /*! \brief
    Reject an unexpected arithmetic-handler invocation.

    The status argument is deliberately ignored: reaching this callback is
    itself the test failure.

    \exception std::runtime_error
    This handler is called.

    @verifies PPL-SPEC-000844
    @verifies PPL-SPEC-000845
  */
  static void
  handle_result(Result) {
    throw std::runtime_error("unexpected special-marker handler");
  }
};

/*!
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
*/
template <typename I>
struct Number_Info {
  using Type = I;
  static constexpr bool overflow = true, infinity = false, nan = false;

  /*!
    @verifies PPL-SPEC-000121
    @verifies PPL-SPEC-000844
    @verifies PPL-SPEC-000845
  */
  static I&
  value(I& number) {
    return number;
  }

  /*!
    @verifies PPL-SPEC-000844
    @verifies PPL-SPEC-000845
  */
  static const I&
  value(const I& number) {
    return number;
  }
};

/*!
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
*/
template <typename I, typename Policy>
struct Number_Info<Checked_Number<I, Policy>> {
  using Type = I;
  static constexpr bool overflow = Policy::check_overflow;
  static constexpr bool infinity = Policy::has_infinity,
                        nan = Policy::has_nan;

  /*!
    @verifies PPL-SPEC-000121
    @verifies PPL-SPEC-000844
    @verifies PPL-SPEC-000845
  */
  static I&
  value(Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }

  /*!
    @verifies PPL-SPEC-000844
    @verifies PPL-SPEC-000845
  */
  static const I&
  value(const Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }
};

/*!
  @verifies PPL-SPEC-000844
*/
template <typename I>
mpz_class
integer(I source) {
  using U = std::make_unsigned_t<I>;
  const bool negative = std::numeric_limits<I>::is_signed && source < I(0);
  const U bits = static_cast<U>(source);
  U magnitude = negative ? static_cast<U>(U(0) - bits) : bits;
  mpz_class value(0);
  for (int bit = 0; bit != std::numeric_limits<U>::digits; ++bit) {
    if ((magnitude & U(1)) != 0) {
      mpz_setbit(value.get_mpz_t(), bit);
    }
    magnitude = static_cast<U>(magnitude >> 1);
  }
  return negative ? mpz_class(-value) : value;
}

/*!
  @verifies PPL-SPEC-000844
*/
template <typename Number>
const std::pair<mpz_class, mpz_class>&
bounds() {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  static const std::pair<mpz_class, mpz_class> endpoints = [] {
    mpz_class lower(integer(std::numeric_limits<I>::min()));
    mpz_class upper(integer(std::numeric_limits<I>::max()));
    if constexpr (std::numeric_limits<I>::is_signed) {
      lower += unsigned(Info::infinity) + unsigned(Info::nan);
      upper -= unsigned(Info::infinity);
    } else {
      upper -= 2 * unsigned(Info::infinity) + unsigned(Info::nan);
    }
    return std::pair<mpz_class, mpz_class>{lower, upper};
  }();
  return endpoints;
}

/*!
  @verifies PPL-SPEC-000844
*/
template <typename I>
bool
equals_integer(I actual, const mpz_class& expected) {
  if constexpr (std::numeric_limits<I>::is_signed &&
                sizeof(I) <= sizeof(long)) {
    return mpz_cmp_si(expected.get_mpz_t(), static_cast<long>(actual)) == 0;
  } else if constexpr (!std::numeric_limits<I>::is_signed &&
                       sizeof(I) <= sizeof(unsigned long)) {
    return mpz_cmp_ui(expected.get_mpz_t(),
                      static_cast<unsigned long>(actual)) == 0;
  } else {
    return integer(actual) == expected;
  }
}

/*!
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
*/
constexpr Rounding_Dir
strict(Rounding_Dir direction) {
  return static_cast<Rounding_Dir>(
    static_cast<unsigned>(direction) |
    static_cast<unsigned>(ROUND_STRICT_RELATION));
}

/*!
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
*/
const std::array<Rounding_Dir, 8> exact_requests = {
  ROUND_DOWN,           ROUND_UP,
  ROUND_IGNORE,         ROUND_NOT_NEEDED,
  strict(ROUND_DOWN),   strict(ROUND_UP),
  strict(ROUND_IGNORE), strict(ROUND_NOT_NEEDED)};

/*!
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
*/
enum class Marker {
  NegativeInfinity,
  PositiveInfinity,
  Nan
};

/*!
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
*/
template <typename Number>
Result
assign_marker(Number& output, Marker marker, Rounding_Dir direction) {
  switch (marker) {
  case Marker::NegativeInfinity:
    return assign_r(output, MINUS_INFINITY, direction);
  case Marker::PositiveInfinity:
    return assign_r(output, PLUS_INFINITY, direction);
  case Marker::Nan:
    return assign_r(output, NOT_A_NUMBER, direction);
  }
  throw std::logic_error("unknown marker");
}

/*!
  @verifies PPL-SPEC-000844
*/
template <typename I>
I
reserved(Marker marker, bool infinity) {
  if (marker == Marker::PositiveInfinity) {
    return std::numeric_limits<I>::max();
  }
  if (marker == Marker::NegativeInfinity) {
    return std::numeric_limits<I>::is_signed
             ? std::numeric_limits<I>::min()
             : static_cast<I>(std::numeric_limits<I>::max() - 1);
  }
  return std::numeric_limits<I>::is_signed
           ? static_cast<I>(std::numeric_limits<I>::min() +
                            unsigned(infinity))
           : static_cast<I>(std::numeric_limits<I>::max() -
                            2 * unsigned(infinity));
}

/*!
  @verifies PPL-SPEC-000844
*/
template <typename Number>
bool
native_number() {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  std::vector<int> initial_classes = {0};
  if constexpr (Info::infinity) {
    initial_classes.push_back(1);
    initial_classes.push_back(2);
  }
  if constexpr (Info::nan) {
    initial_classes.push_back(3);
  }
  for (Marker marker :
       {Marker::NegativeInfinity, Marker::PositiveInfinity, Marker::Nan}) {
    for (Rounding_Dir direction : exact_requests) {
      if (round_not_needed(direction) &&
          (marker == Marker::Nan || !Info::infinity)) {
        continue;
      }
      for (int initial : initial_classes) {
        Number output;
        Info::value(output) =
          initial == 0 ? I(7)
                       : reserved<I>(initial == 1   ? Marker::NegativeInfinity
                                     : initial == 2 ? Marker::PositiveInfinity
                                                    : Marker::Nan,
                                     Info::infinity);
        const Result result = assign_marker(output, marker, direction);
        Result expected;
        if (marker == Marker::Nan) {
          expected = Info::nan ? V_NAN : V_NAN | V_UNREPRESENTABLE;
          if constexpr (Info::nan) {
            if (Info::value(output) != reserved<I>(marker, Info::infinity) ||
                !is_not_a_number(output)) {
              return false;
            }
          }
        } else if constexpr (Info::infinity) {
          expected = marker == Marker::NegativeInfinity ? V_EQ_MINUS_INFINITY
                                                        : V_EQ_PLUS_INFINITY;
          if (Info::value(output) != reserved<I>(marker, true) ||
              infinity_sign(output) !=
                (marker == Marker::NegativeInfinity ? -1 : 1)) {
            return false;
          }
        } else {
          const bool negative = marker == Marker::NegativeInfinity;
          const bool inward =
            negative ? round_up(direction) : round_down(direction);
          if (inward) {
            expected = negative ? V_LT_INF : V_GT_SUP;
            if (!equals_integer(Info::value(output),
                                negative ? bounds<Number>().first
                                         : bounds<Number>().second)) {
              return false;
            }
          } else {
            expected = (negative ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY) |
                       V_UNREPRESENTABLE;
          }
        }
        if (result != expected) {
          return false;
        }
        Info::value(output) = I(7);
        if (Info::value(output) != I(7)) {
          return false;
        }
      }
    }
  }
  Number local;
  const Minus_Infinity minus;
  const Plus_Infinity plus;
  const Not_A_Number nan;
  Info::value(local) = I(7);
  const Result a = assign_r(local, minus, ROUND_UP);
  const Result b = assign_r(local, plus, ROUND_DOWN);
  const Result c = assign_r(local, nan, ROUND_IGNORE);
  Info::value(local) = I(7);
  return a == (Info::infinity ? V_EQ_MINUS_INFINITY : V_LT_INF) &&
         b == (Info::infinity ? V_EQ_PLUS_INFINITY : V_GT_SUP) &&
         c == (Info::nan ? V_NAN : V_NAN | V_UNREPRESENTABLE);
}

/*!
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000845
*/
template <typename Number>
void
unbounded_initial(Number& output, int initial) {
  using Info = Number_Info<Number>;
  using T = typename Info::Type;
  Info::value(output) = T(7);
  if (initial == 0) {
    return;
  }
  if constexpr (std::is_same_v<T, mpq_class>) {
    Info::value(output).get_num() = initial == 1 ? -1 : initial == 2 ? 1 : 0;
    Info::value(output).get_den() = 0;
  } else {
    const Result result =
      assign_marker(output,
                    initial == 1   ? Marker::NegativeInfinity
                    : initial == 2 ? Marker::PositiveInfinity
                                   : Marker::Nan,
                    ROUND_IGNORE);
    const Result expected = initial == 1   ? V_EQ_MINUS_INFINITY
                            : initial == 2 ? V_EQ_PLUS_INFINITY
                                           : V_NAN;
    if (result != expected) {
      throw std::logic_error("special fixture assignment failed");
    }
  }
}

/*!
  @verifies PPL-SPEC-000845
*/
template <typename Number>
bool
unbounded_infinities() {
  using Info = Number_Info<Number>;
  using T = typename Info::Type;
  std::vector<int> initial_classes = {0};
  if constexpr (Info::infinity) {
    initial_classes.push_back(1);
    initial_classes.push_back(2);
  }
  if constexpr (Info::nan) {
    initial_classes.push_back(3);
  }
  for (Marker marker : {Marker::NegativeInfinity, Marker::PositiveInfinity}) {
    for (Rounding_Dir direction : exact_requests) {
      if (round_not_needed(direction) && !Info::infinity) {
        continue;
      }
      for (int initial : initial_classes) {
        Number output;
        unbounded_initial(output, initial);
        const Result result = assign_marker(output, marker, direction);
        Result expected = marker == Marker::NegativeInfinity
                            ? V_EQ_MINUS_INFINITY
                            : V_EQ_PLUS_INFINITY;
        if constexpr (Info::infinity) {
          if (infinity_sign(output) !=
                (marker == Marker::NegativeInfinity ? -1 : 1) ||
              is_not_a_number(output)) {
            return false;
          }
          if constexpr (std::is_same_v<T, mpq_class>) {
            if (Info::value(output).get_den() != 0 ||
                Info::value(output).get_num() !=
                  (marker == Marker::NegativeInfinity ? -1 : 1)) {
              return false;
            }
          }
        } else {
          expected = expected | V_UNREPRESENTABLE;
        }
        Info::value(output) = T(7);
        if (result != expected || Info::value(output) != 7) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000845
*/
template <typename Number>
bool
unbounded_nan() {
  using Info = Number_Info<Number>;
  using T = typename Info::Type;
  std::vector<int> initial_classes = {0};
  if constexpr (Info::infinity) {
    initial_classes.push_back(1);
    initial_classes.push_back(2);
  }
  if constexpr (Info::nan) {
    initial_classes.push_back(3);
  }
  for (Rounding_Dir direction : exact_requests) {
    if (round_not_needed(direction)) {
      continue;
    }
    for (int initial : initial_classes) {
      Number output;
      unbounded_initial(output, initial);
      const Result result = assign_r(output, NOT_A_NUMBER, direction);
      if (result_class(result) != VC_NAN ||
          result_relation(result) != VR_EMPTY) {
        return false;
      }
      if constexpr (Info::nan) {
        if (result != V_NAN || !is_not_a_number(output)) {
          return false;
        }
      }
      Info::value(output) = T(7);
      if (Info::value(output) != 7) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000844
*/
template <typename I, typename Function>
bool
storage_forms(Function function) {
  return function.template operator()<I>() &&
         function.template
         operator()<Checked_Number<I, Check_Overflow_Policy<I>>>() &&
         function.template operator()<
           Checked_Number<I, Checked_Number_Transparent_Policy<I>>>() &&
         function.template
         operator()<Checked_Number<I, Marker_Policy<I, false, false>>>() &&
         function.template
         operator()<Checked_Number<I, Marker_Policy<I, true, false>>>() &&
         function.template
         operator()<Checked_Number<I, Marker_Policy<I, false, true>>>() &&
         function.template
         operator()<Checked_Number<I, Marker_Policy<I, true, true>>>();
}

/*!
  @verifies PPL-SPEC-000844
*/
template <typename Function>
bool
integer_types(Function function) {
  return storage_forms<char>(function) &&
         storage_forms<signed char>(function) &&
         storage_forms<unsigned char>(function) &&
         storage_forms<short>(function) &&
         storage_forms<unsigned short>(function) &&
         storage_forms<int>(function) &&
         storage_forms<unsigned int>(function) &&
         storage_forms<long>(function) &&
         storage_forms<unsigned long>(function) &&
         storage_forms<long long>(function) &&
         storage_forms<unsigned long long>(function);
}

/*! @verifies PPL-SPEC-000844 Checks the three typed marker classes and
    Is_Special trait independently of destination storage and policy. */
bool
marker_types() {
  static_assert(Is_Special<Minus_Infinity>::value);
  static_assert(Is_Special<Plus_Infinity>::value);
  static_assert(Is_Special<Not_A_Number>::value);
  static_assert(!Is_Special<int>::value);
  static_assert(!Is_Special<mpz_class>::value);
  static_assert(!Is_Special<mpq_class>::value);
  return Minus_Infinity::vclass == VC_MINUS_INFINITY &&
         Plus_Infinity::vclass == VC_PLUS_INFINITY &&
         Not_A_Number::vclass == VC_NAN &&
         decltype(MINUS_INFINITY)::vclass == VC_MINUS_INFINITY &&
         decltype(PLUS_INFINITY)::vclass == VC_PLUS_INFINITY &&
         decltype(NOT_A_NUMBER)::vclass == VC_NAN;
}

/*! @verifies PPL-SPEC-000844 Checks all integer destinations, reserved
    patterns, unsupported markers, inward endpoints and exact Result flags. */
bool
native_markers() {
  return integer_types([]<typename Number>() {
    return native_number<Number>();
  });
}

/*!
  @verifies PPL-SPEC-000845
*/
template <typename T>
bool
infinity_type() {
  return unbounded_infinities<T>() &&
         unbounded_infinities<
           Checked_Number<T, Check_Overflow_Policy<T>>>() &&
         unbounded_infinities<
           Checked_Number<T, Checked_Number_Transparent_Policy<T>>>() &&
         unbounded_infinities<
           Checked_Number<T, Marker_Policy<T, false, false>>>() &&
         unbounded_infinities<
           Checked_Number<T, Marker_Policy<T, true, false>>>() &&
         unbounded_infinities<
           Checked_Number<T, Marker_Policy<T, false, true>>>() &&
         unbounded_infinities<
           Checked_Number<T, Marker_Policy<T, true, true>>>();
}

/*! @verifies PPL-SPEC-000845 Checks GMP infinity markers, admitted special
    replacement states, exact classes and unsupported destination results. */
bool
gmp_infinity_markers() {
  return infinity_type<mpz_class>() && infinity_type<mpq_class>();
}

/*! @verifies PPL-SPEC-000845 Checks supported GMP integer NaNs, empty
    relations, policy-independent result delivery and unsupported GMP NaNs. */
bool
gmp_nan_markers() {
  return unbounded_nan<mpz_class>() && unbounded_nan<mpq_class>() &&
         unbounded_nan<
           Checked_Number<mpz_class, Check_Overflow_Policy<mpz_class>>>() &&
         unbounded_nan<
           Checked_Number<mpq_class, Check_Overflow_Policy<mpq_class>>>() &&
         unbounded_nan<Checked_Number<
           mpz_class, Marker_Policy<mpz_class, false, false>>>() &&
         unbounded_nan<Checked_Number<
           mpz_class, Marker_Policy<mpz_class, true, false>>>() &&
         unbounded_nan<Checked_Number<
           mpz_class, Marker_Policy<mpz_class, false, true>>>() &&
         unbounded_nan<Checked_Number<
           mpz_class, Marker_Policy<mpz_class, true, true>>>() &&
         unbounded_nan<Checked_Number<
           mpq_class, Marker_Policy<mpq_class, false, false>>>() &&
         unbounded_nan<Checked_Number<
           mpq_class, Marker_Policy<mpq_class, true, false>>>();
}

/*!
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000845
*/
template <typename Number>
bool
supported_nan_result_type() {
  using Info = Number_Info<Number>;
  using Raw = typename Info::Type;
  static_assert(Info::nan);
  std::vector<int> initial_classes{0, 3};
  if constexpr (Info::infinity) {
    initial_classes.push_back(1);
    initial_classes.push_back(2);
  }
  for (Rounding_Dir direction : exact_requests) {
    if (round_not_needed(direction)) {
      continue;
    }
    for (int initial : initial_classes) {
      Number output;
      unbounded_initial(output, initial);
      const Result result = assign_r(output, NOT_A_NUMBER, direction);
      const bool stored = is_not_a_number(output);
      bool representation = true;
      if constexpr (std::is_same_v<Raw, mpq_class>) {
        representation = output.raw_value().get_num() == 0 &&
                         output.raw_value().get_den() == 0;
      }
      const bool correct =
        result == V_NAN && result_class(result) == VC_NAN &&
        result_relation(result) == VR_EMPTY && result_representable(result) &&
        stored && representation;
      Info::value(output) = Raw(7);
      if (!correct || Info::value(output) != 7) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000845 Checks supported rational/integer NaN storage
    from every admitted prior class without policy-handler dispatch.
    @verifies PPL-SPEC-000121 Checks the empty relation/class and truthful
    representability of the successfully stored supported NaN. */
bool
supported_gmp_nan_is_representable() {
  return supported_nan_result_type<Checked_Number<
           mpq_class, Marker_Policy<mpq_class, false, true>>>() &&
         supported_nan_result_type<Checked_Number<
           mpq_class, Marker_Policy<mpq_class, true, true>>>() &&
         supported_nan_result_type<Checked_Number<
           mpz_class, Marker_Policy<mpz_class, false, true>>>() &&
         supported_nan_result_type<Checked_Number<
           mpz_class, Marker_Policy<mpz_class, true, true>>>() &&
         supported_nan_result_type<
           Checked_Number<mpq_class, Extended_Number_Policy>>() &&
         supported_nan_result_type<
           Checked_Number<mpq_class, WRD_Extended_Number_Policy>>() &&
         supported_nan_result_type<
           Checked_Number<mpq_class, Debug_WRD_Extended_Number_Policy>>();
}

/*!
  \brief Run the scalarspecialmarkersspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the scalarspecialmarkersspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
*/
int
main() {
  const Test tests[] = {{"marker_types", marker_types},
                        {"native_markers", native_markers},
                        {"gmp_infinity_markers", gmp_infinity_markers},
                        {"gmp_nan_markers", gmp_nan_markers},
                        {"supported_gmp_nan_is_representable",
                         supported_gmp_nan_is_representable}};
  const int original = std::fegetround();
  bool passed = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return 1;
    }
    for (const Test& test : tests) {
      bool result = false;
      try {
        result = test.function();
      } catch (const std::exception& error) {
        std::cerr << test.name << ": " << error.what() << '\n';
      }
      if (!result || std::fegetround() != mode) {
        std::cerr << test.name << " failed in hardware mode " << mode << '\n';
        passed = false;
      }
    }
  }
  if (std::fesetround(original) != 0) {
    return 1;
  }
  return passed ? 0 : 1;
}
