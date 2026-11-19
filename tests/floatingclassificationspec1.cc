/* Native floating-point classification and special-value tests.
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
#include <array>
#include <cfenv>
#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
class Environment_Guard {
public:
  /*! \brief
    Save the floating environment and record whether feholdexcept succeeded.

    @verifies PPL-SPEC-000321
    @verifies PPL-SPEC-000322
    @verifies PPL-SPEC-000323
    @verifies PPL-SPEC-000324
  */
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  /* @verifies PPL-SPEC-000321
     @verifies PPL-SPEC-000322
     @verifies PPL-SPEC-000323
     @verifies PPL-SPEC-000324 */
  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /*! \brief
    Check whether this fixture successfully saved the floating environment.

    \return
    True exactly when feholdexcept succeeded during construction.

    @verifies PPL-SPEC-000321
    @verifies PPL-SPEC-000322
    @verifies PPL-SPEC-000323
    @verifies PPL-SPEC-000324
  */
  bool
  valid() const {
    return held;
  }

private:
  std::fenv_t saved;
  bool held;
};

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename F>
struct Cell {
  F value;
  int special;
};

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename F>
std::vector<Cell<F>>
cells() {
  const F infinity = std::numeric_limits<F>::infinity();
  const F nan = std::numeric_limits<F>::quiet_NaN();
  const int precision = std::numeric_limits<F>::digits;
  const F boundary = std::ldexp(F(1), precision);
  return {{F(0), 0},
          {F(-0.0), 0},
          {F(1), 0},
          {F(-1), 0},
          {F(0.25), 0},
          {F(-0.25), 0},
          {F(1.5), 0},
          {F(-1.5), 0},
          {std::numeric_limits<F>::denorm_min(), 0},
          {-std::numeric_limits<F>::denorm_min(), 0},
          {std::numeric_limits<F>::min(), 0},
          {-std::numeric_limits<F>::min(), 0},
          {std::nextafter(boundary, F(0)), 0},
          {boundary, 0},
          {-boundary, 0},
          {std::numeric_limits<F>::max(), 0},
          {std::numeric_limits<F>::lowest(), 0},
          {-infinity, -1},
          {infinity, 1},
          {std::copysign(nan, F(1)), 2},
          {std::copysign(nan, F(-1)), 2}};
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename Number, typename F>
bool
preserved(const Number& source, F entry) {
  const F value = Native_Checked_From_Wrapper<Number>::raw_value(source);
  return (std::isnan(entry) ? std::isnan(value) : value == entry) &&
         std::signbit(value) == std::signbit(entry);
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename Number, typename F>
bool
predicates_number(const Cell<F>& cell) {
  Number source;
  Native_Checked_To_Wrapper<Number>::raw_value(source) = cell.value;
  const int hardware = std::fegetround();
  return is_not_a_number(source) == (cell.special == 2) &&
         is_minus_infinity(source) == (cell.special == -1) &&
         is_plus_infinity(source) == (cell.special == 1) &&
         infinity_sign(source) == (cell.special == 2 ? 0 : cell.special) &&
         preserved(source, cell.value) && std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename F>
bool
predicates_type() {
  for (const Cell<F>& cell : cells<F>()) {
    if (!predicates_number<F>(cell) ||
        !predicates_number<Checked_Number<F, Check_Overflow_Policy<F>>>(
          cell) ||
        !predicates_number<
          Checked_Number<F, Checked_Number_Transparent_Policy<F>>>(cell) ||
        !predicates_number<Checked_Number<F, Extended_Number_Policy>>(cell)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename F>
Result
classification_answer(const Cell<F>& cell, bool nan, bool inf, bool sign) {
  if (cell.special == 2 && (nan || sign)) {
    return V_NAN;
  }
  if (inf && cell.special == -1) {
    return V_EQ_MINUS_INFINITY;
  }
  if (inf && cell.special == 1) {
    return V_EQ_PLUS_INFINITY;
  }
  if (!sign) {
    return V_LGE;
  }
  return cell.value < 0 ? V_LT : cell.value > 0 ? V_GT : V_EQ;
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename F, typename Policy>
bool
classification_policy() {
  for (const Cell<F>& cell : cells<F>()) {
    Checked_Number<F, Policy> source;
    source.raw_value() = cell.value;
    const int hardware = std::fegetround();
    for (unsigned flags = 0; flags != 8; ++flags) {
      const bool nan = (flags & 1) != 0;
      const bool inf = (flags & 2) != 0;
      const bool sign = (flags & 4) != 0;
      if (source.classify(nan, inf, sign) !=
            classification_answer(cell, nan, inf, sign) ||
          !preserved(source, cell.value) || std::fegetround() != hardware) {
        return false;
      }
    }
    if (source.classify() != classification_answer(cell, true, true, true)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename F>
bool
classification_type() {
  return classification_policy<F, Check_Overflow_Policy<F>>() &&
         classification_policy<F, Checked_Number_Transparent_Policy<F>>() &&
         classification_policy<F, Extended_Number_Policy>();
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename F>
bool
integral_oracle(F source) {
  if (source == F(0)) {
    return true;
  }
  int exponent;
  F mantissa = std::frexp(source < 0 ? -source : source, &exponent);
  const int precision = std::numeric_limits<F>::digits;
  mpz_class significand(0);
  for (int bit = 0; bit != precision; ++bit) {
    mantissa *= F(2);
    significand <<= 1;
    if (mantissa >= F(1)) {
      ++significand;
      mantissa -= F(1);
    }
  }
  const int power = exponent - precision;
  return power >= 0 || significand % (mpz_class(1) << -power) == 0;
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename Number, typename F>
bool
integrality_number(const Cell<F>& cell, bool expected) {
  Number source;
  Native_Checked_To_Wrapper<Number>::raw_value(source) = cell.value;
  const int hardware = std::fegetround();
  return is_integer(source) == expected && preserved(source, cell.value) &&
         std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename F>
bool
integrality_type() {
  for (const Cell<F>& cell : cells<F>()) {
    const bool expected = cell.special == -1 || cell.special == 1 ||
                          (cell.special != 2 && integral_oracle(cell.value));
    if (!integrality_number<F>(cell, expected) ||
        !integrality_number<Checked_Number<F, Check_Overflow_Policy<F>>>(
          cell, expected) ||
        !integrality_number<
          Checked_Number<F, Checked_Number_Transparent_Policy<F>>>(
          cell, expected) ||
        !integrality_number<Checked_Number<F, Extended_Number_Policy>>(
          cell, expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename Number, typename F, typename Special>
bool
special_marker(const Special& marker, Result expected) {
  const std::array<Rounding_Dir, 8> directions{
    {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
     ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
     ROUND_IGNORE | ROUND_STRICT_RELATION,
     ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}};
  for (const Cell<F>& cell : cells<F>()) {
    for (Rounding_Dir direction : directions) {
      if constexpr (std::is_same<Special, Not_A_Number>::value) {
        if (round_not_needed(direction)) {
          continue;
        }
      }
      Number output;
      Native_Checked_To_Wrapper<Number>::raw_value(output) = cell.value;
      const int hardware = std::fegetround();
      const Result status = assign_r(output, marker, direction);
      const F value = Native_Checked_From_Wrapper<Number>::raw_value(output);
      if (status != expected || !result_representable(status) ||
          std::fegetround() != hardware) {
        return false;
      }
      if constexpr (std::is_same<Special, Not_A_Number>::value) {
        if (!std::isnan(value)) {
          return false;
        }
      } else if (!std::isinf(value) ||
                 std::signbit(value) !=
                   std::is_same<Special, Minus_Infinity>::value) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename Number, typename F>
bool
special_number() {
  const Minus_Infinity minus;
  const Plus_Infinity plus;
  const Not_A_Number nan;
  return special_marker<Number, F>(minus, V_EQ_MINUS_INFINITY) &&
         special_marker<Number, F>(plus, V_EQ_PLUS_INFINITY) &&
         special_marker<Number, F>(nan, V_NAN);
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename F>
bool
special_type() {
  return special_number<F, F>() &&
         special_number<Checked_Number<F, Check_Overflow_Policy<F>>, F>() &&
         special_number<
           Checked_Number<F, Checked_Number_Transparent_Policy<F>>, F>() &&
         special_number<Checked_Number<F, Extended_Number_Policy>, F>();
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename Function>
bool
all_formats(Function function) {
#if PPL_SUPPORTED_FLOAT
  if (!function.template operator()<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!function.template operator()<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!function.template operator()<long double>()) {
    return false;
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
template <typename Function>
bool
all_modes(Function function) {
  const Environment_Guard saved;
  if (!saved.valid()) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    if (!all_formats(function) || std::fegetround() != mode) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000321 Checks NaN and signed-infinity predicates,
    signed zeros and finite endpoints for raw and all admitted checked
   policies. */
bool
special_predicates() {
  return all_modes([]<typename F>() {
    return predicates_type<F>();
  });
}

/*! @verifies PPL-SPEC-000322 Exhausts all eight Boolean classification
    requests and default arguments against an independent Result decision
   table. */
bool
selective_classification() {
  return all_modes([]<typename F>() {
    return classification_type<F>();
  });
}

/*! @verifies PPL-SPEC-000323 Checks finite integrality with an independent
    integer-significand oracle, admitted signed infinities and quiet-NaN
    rejection in every hardware mode. */
bool
extended_integrality() {
  return all_modes([]<typename F>() {
    return integrality_type<F>();
  });
}

/*! @verifies PPL-SPEC-000324 Checks typed special assignment for raw and
    checked destinations, valid directions, exact classes and
   representability. */
bool
typed_special_assignment() {
  return all_modes([]<typename F>() {
    return special_type<F>();
  });
}

#endif

/*!
  \brief Run the floatingclassificationspec1 contract controls and report
    their outcome.
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the floatingclassificationspec1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000323
  @verifies PPL-SPEC-000324
*/
int
main() {
#if !PPL_SUPPORTED_FLOAT && !PPL_SUPPORTED_DOUBLE &&                         \
  !PPL_SUPPORTED_LONG_DOUBLE
  std::cout << "Native floating-point classification is not configured.\n";
  return 77;
#else
  const Test tests[] = {
    {"special_predicates", special_predicates},
    {"selective_classification", selective_classification},
    {"extended_integrality", extended_integrality},
    {"typed_special_assignment", typed_special_assignment},
  };
  bool all_succeeded = true;
  for (const Test& test : tests) {
    bool succeeded = false;
    try {
      succeeded = test.function();
    } catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    } catch (...) {
      std::cerr << test.name << ": unexpected exception\n";
    }
    if (!succeeded) {
      std::cerr << test.name << ": failed\n";
      all_succeeded = false;
    }
  }
  return all_succeeded ? 0 : 1;
#endif
}
