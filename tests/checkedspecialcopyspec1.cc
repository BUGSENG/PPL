/* Checked scalar special-value copy tests.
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
#include <algorithm>
#include <array>
#include <cfenv>
#include <iostream>
#include <limits>
#include <cmath>
#include <stdexcept>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000850
*/
template <typename T, bool Infinity, bool Nan>
struct Copy_Policy : Check_Overflow_Policy<T> {
  static constexpr bool has_infinity = Infinity, has_nan = Nan;

  /*! \brief
    Reject an unexpected arithmetic-handler invocation.

    The status argument is deliberately ignored: reaching this callback is
    itself the test failure.

    \exception std::runtime_error
    This handler is called.

    @verifies PPL-SPEC-000850
  */
  static void
  handle_result(Result) {
    throw std::runtime_error("unexpected copy handler");
  }
};

/*!
  @verifies PPL-SPEC-000850
*/
template <typename T, typename Policy>
bool
initialize(Checked_Number<T, Policy>& value, int kind) {
  if constexpr (std::is_integral_v<T>) {
    if (kind == 2) {
      value.raw_value() = T(7);
    } else if (kind == 1) {
      value.raw_value() = std::numeric_limits<T>::max();
    } else if (kind == -1) {
      value.raw_value() =
        std::numeric_limits<T>::is_signed
          ? std::numeric_limits<T>::min()
          : static_cast<T>(std::numeric_limits<T>::max() - 1);
    } else {
      value.raw_value() =
        std::numeric_limits<T>::is_signed
          ? static_cast<T>(std::numeric_limits<T>::min() +
                           unsigned(Policy::has_infinity))
          : static_cast<T>(std::numeric_limits<T>::max() -
                           2 * unsigned(Policy::has_infinity));
    }
  } else if constexpr (std::is_floating_point_v<T>) {
    value.raw_value() = kind == 2    ? T(7)
                        : kind == -1 ? -std::numeric_limits<T>::infinity()
                        : kind == 1  ? std::numeric_limits<T>::infinity()
                                     : std::numeric_limits<T>::quiet_NaN();
  } else {
    const mpz_class large(mpz_class(1) << 521);
    value.raw_value() = T(large);
    if constexpr (std::is_same_v<T, mpq_class>) {
      if (kind == 2) {
        value.raw_value() = T(7);
      } else {
        value.raw_value().get_num() = kind;
        value.raw_value().get_den() = 0;
      }
    } else if (kind == 2) {
      value.raw_value() = T(7);
    } else {
      const Result result =
        kind == -1  ? assign_r(value, MINUS_INFINITY, ROUND_IGNORE)
        : kind == 1 ? assign_r(value, PLUS_INFINITY, ROUND_IGNORE)
                    : assign_r(value, NOT_A_NUMBER, ROUND_IGNORE);
      if (result != (kind == -1  ? V_EQ_MINUS_INFINITY
                     : kind == 1 ? V_EQ_PLUS_INFINITY
                                 : V_NAN)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000850
*/
template <typename T, typename Policy>
bool
special_matches(const Checked_Number<T, Policy>& value, int kind) {
  if (kind == 0) {
    if (!is_not_a_number(value) || infinity_sign(value) != 0) {
      return false;
    }
  } else if (is_not_a_number(value) || infinity_sign(value) != kind) {
    return false;
  }
  if constexpr (std::is_integral_v<T>) {
    const T expected =
      kind == 1    ? std::numeric_limits<T>::max()
      : kind == -1 ? (std::numeric_limits<T>::is_signed
                        ? std::numeric_limits<T>::min()
                        : static_cast<T>(std::numeric_limits<T>::max() - 1))
      : std::numeric_limits<T>::is_signed
        ? static_cast<T>(std::numeric_limits<T>::min() +
                         unsigned(Policy::has_infinity))
        : static_cast<T>(std::numeric_limits<T>::max() -
                         2 * unsigned(Policy::has_infinity));
    if (value.raw_value() != expected) {
      return false;
    }
  } else if constexpr (std::is_floating_point_v<T>) {
    if (kind == 0) {
      if (!std::isnan(value.raw_value())) {
        return false;
      }
    } else if (!std::isinf(value.raw_value()) ||
               std::signbit(value.raw_value()) != (kind < 0)) {
      return false;
    }
  } else if constexpr (std::is_same_v<T, mpq_class>) {
    if (value.raw_value().get_num() != kind ||
        value.raw_value().get_den() != 0) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000850
*/
template <typename T, bool Infinity, bool Nan>
bool
configuration() {
  using P = Copy_Policy<T, Infinity, Nan>;
  using N = Checked_Number<T, P>;
  std::vector<int> kinds;
  if constexpr (Infinity) {
    kinds.push_back(-1);
    kinds.push_back(1);
  }
  if constexpr (Nan) {
    kinds.push_back(0);
  }
  for (int kind : kinds) {
    N retained;
    {
      N source;
      if (!initialize(source, kind)) {
        return false;
      }
      const N& alias = source;
      N& self = (source = alias);
      if (&self != &source || !special_matches(source, kind)) {
        return false;
      }
      N copied(source);
      if (!special_matches(copied, kind) || !special_matches(source, kind)) {
        return false;
      }
      if (&(retained = copied) != &retained ||
          !special_matches(retained, kind) ||
          !special_matches(copied, kind)) {
        return false;
      }
      source.raw_value() = T(7);
      if (!special_matches(copied, kind) ||
          !special_matches(retained, kind)) {
        return false;
      }
      copied.raw_value() = T(9);
      if (!special_matches(retained, kind) || source.raw_value() != 7) {
        return false;
      }
      source.raw_value() = T(11);
    }
    if (!special_matches(retained, kind)) {
      return false;
    }
    retained.raw_value() = T(7);
    for (int destination_kind : kinds) {
      N source, destination;
      if (!initialize(source, kind) ||
          !initialize(destination, destination_kind)) {
        return false;
      }
      if (&(destination = source) != &destination ||
          !special_matches(destination, kind) ||
          !special_matches(source, kind)) {
        return false;
      }
      source.raw_value() = T(7);
      if (!special_matches(destination, kind)) {
        return false;
      }
      destination.raw_value() = T(9);
      if (source.raw_value() != 7) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000850
*/
template <typename T>
bool
scalar_type() {
  return configuration<T, true, false>() && configuration<T, false, true>() &&
         configuration<T, true, true>();
}

/*! @verifies PPL-SPEC-000850 Checks native special copies, self/distinct
    assignment, all destination states, reference identity and ownership. */
bool
native_copies() {
  return scalar_type<char>() && scalar_type<signed char>() &&
         scalar_type<unsigned char>() && scalar_type<short>() &&
         scalar_type<unsigned short>() && scalar_type<int>() &&
         scalar_type<unsigned int>() && scalar_type<long>() &&
         scalar_type<unsigned long>() && scalar_type<long long>() &&
         scalar_type<unsigned long long>();
}

/*! @verifies PPL-SPEC-000850 Checks both GMP special families, including
    rational NaNs, large prior allocations, no handler/default requirements
    and retained values after source mutation/destruction. */
bool
gmp_copies() {
  return scalar_type<mpz_class>() && scalar_type<mpq_class>();
}

/*! @verifies PPL-SPEC-000850 Checks supported floating special copies and
    policy-independent same-type assignment across native formats. */
bool
floating_copies() {
  bool passed = true;
#if PPL_SUPPORTED_FLOAT
  passed = configuration<float, true, true>() && passed;
#endif
#if PPL_SUPPORTED_DOUBLE
  passed = configuration<double, true, true>() && passed;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  passed = configuration<long double, true, true>() && passed;
#endif
  return passed;
}

/*!
  @verifies PPL-SPEC-000850
*/
template <typename T>
struct No_Handler_Policy : Check_Overflow_Policy<T> {
  static constexpr bool has_infinity = true, has_nan = true;
};

/*!
  @verifies PPL-SPEC-000850
*/
template <typename T>
bool
no_handler_type() {
  using N = Checked_Number<T, No_Handler_Policy<T>>;
  for (int kind : {-1, 0, 1}) {
    N source;
    if (!initialize(source, kind)) {
      return false;
    }
    N copied(source), assigned;
    if (&(assigned = copied) != &assigned) {
      return false;
    }
    const N& alias = assigned;
    if (&(assigned = alias) != &assigned || !special_matches(source, kind) ||
        !special_matches(copied, kind) || !special_matches(assigned, kind)) {
      return false;
    }
    source.raw_value() = T(7);
    copied.raw_value() = T(9);
    if (!special_matches(assigned, kind)) {
      return false;
    }
    assigned.raw_value() = T(11);
  }
  return true;
}

/*! @verifies PPL-SPEC-000850 Checks special copying and self/distinct
    assignment with policies declaring neither handlers nor defaults. */
bool
absent_policy_capabilities() {
  bool passed =
    no_handler_type<char>() && no_handler_type<signed char>() &&
    no_handler_type<unsigned char>() && no_handler_type<short>() &&
    no_handler_type<unsigned short>() && no_handler_type<int>() &&
    no_handler_type<unsigned int>() && no_handler_type<long>() &&
    no_handler_type<unsigned long>() && no_handler_type<long long>() &&
    no_handler_type<unsigned long long>() && no_handler_type<mpz_class>() &&
    no_handler_type<mpq_class>();
#if PPL_SUPPORTED_FLOAT
  passed = no_handler_type<float>() && passed;
#endif
#if PPL_SUPPORTED_DOUBLE
  passed = no_handler_type<double>() && passed;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  passed = no_handler_type<long double>() && passed;
#endif
  return passed;
}

/*!
  \brief Run the selected checked-scalar contract controls.
  @verifies PPL-SPEC-000850
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the selected checked-scalar contract controls.
  \return Independent sign, classification or size selected by this reference
    model.
  @verifies PPL-SPEC-000850
*/
int
main() {
  const Test tests[] = {
    {"native_copies", native_copies},
    {"gmp_copies", gmp_copies},
    {"floating_copies", floating_copies},
    {"absent_policy_capabilities", absent_policy_capabilities}};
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
