/* Checked scalar named function and handler dispatch tests.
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
#include <functional>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  \brief Run the selected checked-scalar contract controls.
  \param direction Rounding request passed to the numerical operation.
  \return Rounding request with strict relation checking enabled.
  @verifies PPL-SPEC-000124
*/
constexpr Rounding_Dir
strict(Rounding_Dir direction) {
  return static_cast<Rounding_Dir>(
    static_cast<unsigned>(direction) |
    static_cast<unsigned>(ROUND_STRICT_RELATION));
}

/*!
  @verifies PPL-SPEC-000908
*/
struct Handler_Error : std::runtime_error {
  /*!
    @verifies PPL-SPEC-000908
  */
  Handler_Error()
    : std::runtime_error("named function handler rejected result") {
  }
};

/*!
  @verifies PPL-SPEC-000908
*/
template <typename T>
struct Recording_Policy : Check_Overflow_Policy<T> {
  static constexpr bool convertible = false;
  static inline std::vector<Result> results;
  static inline bool throwing = false, observed = true;
  static inline std::function<bool()> observe;

  /*!
    @verifies PPL-SPEC-000908
  */
  static void
  reset(bool should_throw = false) {
    results.clear();
    throwing = should_throw;
    observed = true;
    observe = {};
  }

  /*!
    @verifies PPL-SPEC-000908
  */
  static void
  handle_result(Result result) {
    results.push_back(result);
    if (observe) {
      observed = observe() && observed;
    }
    if (throwing) {
      throw Handler_Error();
    }
  }
};

/*!
  @verifies PPL-SPEC-000907
  @verifies PPL-SPEC-000908
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-000910
  @verifies PPL-SPEC-000911
  @verifies PPL-SPEC-000912
*/
template <typename T, Rounding_Dir Direction>
struct Function_Policy : Recording_Policy<T> {
  static constexpr Rounding_Dir ROUND_DEFAULT_FUNCTION = strict(Direction);
};

template <typename T>
constexpr bool integral_storage =
  std::is_integral_v<T> || std::is_same_v<T, mpz_class>;

/*!
  @verifies PPL-SPEC-000907
  @verifies PPL-SPEC-000908
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-000910
  @verifies PPL-SPEC-000911
  @verifies PPL-SPEC-000912
*/
template <typename T>
bool
equal_small(const T& value, const mpq_class& expected) {
  if constexpr (std::is_same_v<T, mpq_class>) {
    return value == expected;
  } else if constexpr (std::is_same_v<T, mpz_class>) {
    return expected.get_den() == 1 && value == expected.get_num();
  } else if constexpr (std::is_integral_v<T>) {
    return expected.get_den() == 1 &&
           value == static_cast<T>(expected.get_num().get_si());
  } else {
    return value == static_cast<T>(expected.get_d());
  }
}

/*!
  @verifies PPL-SPEC-000907
  @verifies PPL-SPEC-000908
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-000910
  @verifies PPL-SPEC-000911
  @verifies PPL-SPEC-000912
*/
template <typename T>
T
source_value(bool negative = false) {
  if constexpr (std::is_same_v<T, mpq_class>) {
    return T(negative ? -7 : 7, 2);
  } else if constexpr (std::is_floating_point_v<T>) {
    return negative ? T(-3.5) : T(3.5);
  } else {
    return negative ? T(-7) : T(7);
  }
}

/*!
  @verifies PPL-SPEC-000907
  @verifies PPL-SPEC-000908
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-000910
  @verifies PPL-SPEC-000911
  @verifies PPL-SPEC-000912
*/
bool
exact_status(Result result) {
  return result == V_EQ;
}

/*!
  @verifies PPL-SPEC-000907
  @verifies PPL-SPEC-000908
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-000910
  @verifies PPL-SPEC-000911
  @verifies PPL-SPEC-000912
*/
template <typename T>
bool
arithmetic_status(Result actual, Result exact, Rounding_Dir direction) {
  if constexpr (std::is_floating_point_v<T>) {
    if (fpu_check_inexact() < 0) {
      return actual == exact ||
             actual == (direction == ROUND_UP ? V_LE : V_GE);
    }
  }
  return actual == exact;
}

/*!
  @verifies PPL-SPEC-000907
  @verifies PPL-SPEC-000908
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-000910
  @verifies PPL-SPEC-000911
  @verifies PPL-SPEC-000912
*/
enum class Transform {
  Floor,
  Ceiling,
  Truncate,
  Negate,
  Absolute
};
/*!
  @verifies PPL-SPEC-000907
  @verifies PPL-SPEC-000908
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-000910
  @verifies PPL-SPEC-000911
  @verifies PPL-SPEC-000912
*/
const std::array<Transform, 5> transforms = {
  Transform::Floor, Transform::Ceiling, Transform::Truncate,
  Transform::Negate, Transform::Absolute};

/*!
  @verifies PPL-SPEC-000907
  @verifies PPL-SPEC-000908
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-000910
  @verifies PPL-SPEC-000911
  @verifies PPL-SPEC-000912
*/
template <typename N>
void
transform(Transform op, N& x, const N& y, bool in_place) {
  static_assert(std::is_same_v<decltype(floor_assign(x)), void>);
  static_assert(std::is_same_v<decltype(ceil_assign(x, y)), void>);
  switch (op) {
  case Transform::Floor:
    if (in_place) {
      floor_assign(x);
    } else {
      floor_assign(x, y);
    }
    break;
  case Transform::Ceiling:
    if (in_place) {
      ceil_assign(x);
    } else {
      ceil_assign(x, y);
    }
    break;
  case Transform::Truncate:
    if (in_place) {
      trunc_assign(x);
    } else {
      trunc_assign(x, y);
    }
    break;
  case Transform::Negate:
    if (in_place) {
      neg_assign(x);
    } else {
      neg_assign(x, y);
    }
    break;
  case Transform::Absolute:
    if (in_place) {
      abs_assign(x);
    } else {
      abs_assign(x, y);
    }
    break;
  }
}

/*!
  @verifies PPL-SPEC-000907
*/
template <typename T, Rounding_Dir Direction>
bool
unary_type() {
  using P = Function_Policy<T, Direction>;
  using N = Checked_Number<T, P>;
  for (bool negative : {false, true}) {
    if (negative && std::is_integral_v<T> &&
        !std::numeric_limits<T>::is_signed) {
      continue;
    }
    const T source = source_value<T>(negative);
    for (Transform op : transforms) {
      if (op == Transform::Negate && std::is_integral_v<T> &&
          !std::numeric_limits<T>::is_signed) {
        continue;
      }
      mpq_class answer;
      if (op == Transform::Negate) {
        answer = negative ? mpq_class(7) : mpq_class(-7);
      } else if (op == Transform::Absolute) {
        answer = 7;
      } else {
        answer = negative ? -7 : 7;
      }
      if constexpr (!integral_storage<T>) {
        if (op == Transform::Negate) {
          answer /= 2;
        } else if (op == Transform::Absolute) {
          answer /= 2;
        } else {
          answer = op == Transform::Floor     ? (negative ? -4 : 3)
                   : op == Transform::Ceiling ? (negative ? -3 : 4)
                                              : (negative ? -3 : 3);
        }
      }
      for (unsigned form = 0; form != 3; ++form) {
        N x, y;
        x.raw_value() = form == 0 ? T(19) : source;
        y.raw_value() = source;
        P::reset();
        P::observe = [&] {
          return equal_small(x.raw_value(), answer);
        };
        transform(op, x, form == 2 ? x : y, form == 1);
        if (P::results.size() != 1 || !exact_status(P::results[0]) ||
            !P::observed || !equal_small(x.raw_value(), answer) ||
            y.raw_value() != source) {
          return false;
        }
        x.raw_value() = form == 0 ? T(19) : source;
        P::reset(true);
        bool caught = false;
        try {
          transform(op, x, form == 2 ? x : y, form == 1);
        } catch (const Handler_Error&) {
          caught = true;
        }
        if (!caught || P::results.size() != 1 || y.raw_value() != source) {
          return false;
        }
        x.raw_value() = T(7);
      }
    }
  }
  if constexpr (std::is_floating_point_v<T>) {
    for (bool negative : {false, true}) {
      for (Transform op : transforms) {
        const T zero = std::copysign(T(0), negative ? T(-1) : T(1));
        const bool wanted_sign = op == Transform::Negate     ? !negative
                                 : op == Transform::Absolute ? false
                                                             : negative;
        for (unsigned form = 0; form != 3; ++form) {
          N x, y;
          x.raw_value() = form == 0 ? T(19) : zero;
          y.raw_value() = zero;
          P::reset();
          transform(op, x, form == 2 ? x : y, form == 1);
          if (P::results != std::vector<Result>{V_EQ} ||
              x.raw_value() != T(0) ||
              std::signbit(x.raw_value()) != wanted_sign ||
              std::signbit(y.raw_value()) != negative) {
            return false;
          }
        }
      }
    }
  }
  P::reset();
  return true;
}

/*!
  @verifies PPL-SPEC-000907
  @verifies PPL-SPEC-000908
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-000910
  @verifies PPL-SPEC-000911
  @verifies PPL-SPEC-000912
*/
template <typename T>
bool
exact_division_type() {
  using P = Recording_Policy<T>;
  using N = Checked_Number<T, P>;
  N x, y, z;
  y.raw_value() = T(21);
  z.raw_value() = T(3);
  static_assert(std::is_same_v<decltype(exact_div_assign(x, y, z)), void>);
  for (unsigned alias = 0; alias != 3; ++alias) {
    x.raw_value() = T(19);
    y.raw_value() = T(21);
    z.raw_value() = T(3);
    N& to = alias == 1 ? y : alias == 2 ? z : x;
    P::reset();
    P::observe = [&] {
      return to.raw_value() == T(7);
    };
    exact_div_assign(to, y, z);
    const auto status_matches = [](Result result) {
#ifdef NDEBUG
      return result == V_EQ || result == V_LE || result == V_GE ||
             result == V_LGE;
#else
      return result == V_EQ;
#endif
    };
    if (P::results.size() != 1 || !status_matches(P::results[0]) ||
        !P::observed || to.raw_value() != T(7) ||
        (alias != 1 && y.raw_value() != T(21)) ||
        (alias != 2 && z.raw_value() != T(3))) {
      return false;
    }
    y.raw_value() = T(21);
    z.raw_value() = T(3);
    P::reset(true);
    bool caught = false;
    try {
      exact_div_assign(to, y, z);
    } catch (const Handler_Error&) {
      caught = true;
    }
    if (!caught || P::results.size() != 1 || !status_matches(P::results[0])) {
      return false;
    }
    to.raw_value() = T(7);
  }
  y.raw_value() = T(7);
  P::reset();
  exact_div_assign(y, y, y);
  const bool passed = y.raw_value() == T(1) && P::results.size() == 1;
  P::reset();
  return passed;
}

/*!
  @verifies PPL-SPEC-000908
*/
template <typename T, Rounding_Dir Direction>
bool
remainder_type() {
  using P = Function_Policy<T, Direction>;
  using N = Checked_Number<T, P>;
  N x, y, z;
  static_assert(std::is_same_v<decltype(rem_assign(x, y, z)), void>);
  for (unsigned alias = 0; alias != 4; ++alias) {
    x.raw_value() = T(19);
    y.raw_value() = T(7);
    z.raw_value() = T(3);
    if (alias == 3) {
      z.raw_value() = T(7);
    }
    N& to = alias == 1 || alias == 3 ? y : alias == 2 ? z : x;
    const T answer(alias == 3 ? 0 : 1);
    P::reset();
    P::observe = [&] {
      return to.raw_value() == answer;
    };
    rem_assign(to, y, alias == 3 ? y : z);
    if (P::results != std::vector<Result>{V_EQ} || !P::observed ||
        to.raw_value() != answer ||
        (alias != 1 && alias != 3 && y.raw_value() != T(7)) ||
        (alias != 2 && z.raw_value() != (alias == 3 ? T(7) : T(3)))) {
      return false;
    }
    y.raw_value() = T(7);
    z.raw_value() = T(3);
    P::reset(true);
    bool caught = false;
    try {
      rem_assign(to, y, z);
    } catch (const Handler_Error&) {
      caught = true;
    }
    if (!caught || P::results != std::vector<Result>{V_EQ}) {
      return false;
    }
    to.raw_value() = T(7);
  }
  P::reset();
  return true;
}

/*!
  @verifies PPL-SPEC-000910
*/
template <typename T, Rounding_Dir Direction>
bool
accumulation_type() {
  using P = Function_Policy<T, Direction>;
  using N = Checked_Number<T, P>;
  N x, y, z;
  static_assert(std::is_same_v<decltype(add_mul_assign(x, y, z)), void>);
  static_assert(std::is_same_v<decltype(sub_mul_assign(x, y, z)), void>);
  for (bool subtract : {false, true}) {
    for (unsigned alias = 0; alias != 5; ++alias) {
      x.raw_value() = T(9);
      y.raw_value() = T(2);
      z.raw_value() = T(3);
      if (alias == 4) {
        x.raw_value() = T(1);
      }
      N& a = alias == 1 || alias == 4 ? x : y;
      N& b = alias == 2 || alias == 4 ? x : alias == 3 ? y : z;
      const int av = alias == 4 ? 1 : alias == 1 ? 9 : 2;
      const int bv = alias == 4 ? 1 : alias == 2 ? 9 : alias == 3 ? 2 : 3;
      const int entry = alias == 4 ? 1 : 9;
      if (subtract && std::is_integral_v<T> &&
          !std::numeric_limits<T>::is_signed && entry < av * bv) {
        continue;
      }
      const T answer(subtract ? entry - av * bv : entry + av * bv);
      P::reset();
      P::observe = [&] {
        return x.raw_value() == answer;
      };
      if (subtract) {
        sub_mul_assign(x, a, b);
      } else {
        add_mul_assign(x, a, b);
      }
      if (P::results.size() != 1 ||
          !arithmetic_status<T>(P::results[0], V_EQ, Direction) ||
          !P::observed || x.raw_value() != answer || y.raw_value() != T(2) ||
          z.raw_value() != T(3)) {
        return false;
      }
      x.raw_value() = T(entry);
      P::reset(true);
      bool caught = false;
      try {
        if (subtract) {
          sub_mul_assign(x, a, b);
        } else {
          add_mul_assign(x, a, b);
        }
      } catch (const Handler_Error&) {
        caught = true;
      }
      if (!caught || P::results.size() != 1 || y.raw_value() != T(2) ||
          z.raw_value() != T(3)) {
        return false;
      }
      x.raw_value() = T(7);
    }
  }
  if constexpr (std::is_integral_v<T>) {
    const T endpoint = Direction == ROUND_DOWN
                         ? std::numeric_limits<T>::max()
                         : std::numeric_limits<T>::min();
    const Result status = Direction == ROUND_DOWN ? V_GT_SUP : V_LT_INF;
    for (bool throwing : {false, true}) {
      x.raw_value() = endpoint;
      y.raw_value() = T(1);
      z.raw_value() = T(1);
      P::reset(throwing);
      P::observe = [&] {
        return x.raw_value() == endpoint;
      };
      bool caught = false;
      try {
        if (Direction == ROUND_DOWN) {
          add_mul_assign(x, y, z);
        } else {
          sub_mul_assign(x, y, z);
        }
      } catch (const Handler_Error&) {
        caught = true;
      }
      if (caught != throwing || P::results != std::vector<Result>{status} ||
          !P::observed || x.raw_value() != endpoint ||
          y.raw_value() != T(1) || z.raw_value() != T(1)) {
        return false;
      }
      x.raw_value() = T(7);
    }
  }
  P::reset();
  return true;
}

/*!
  @verifies PPL-SPEC-000911
*/
template <typename T, Rounding_Dir Direction>
bool
dyadic_type() {
  using P = Function_Policy<T, Direction>;
  using N = Checked_Number<T, P>;
  N x, y;
  static_assert(std::is_same_v<decltype(mul_2exp_assign(x, y, 1)), void>);
  static_assert(std::is_same_v<decltype(div_2exp_assign(x, y, 1)), void>);
  for (bool divide : {false, true}) {
    for (unsigned exponent : {0U, 1U}) {
      for (bool alias : {false, true}) {
        x.raw_value() = T(19);
        y.raw_value() = T(7);
        N& to = alias ? y : x;
        mpq_class answer =
          divide ? mpq_class(7, 1U << exponent) : mpq_class(7U << exponent);
        Result status = V_EQ;
        if constexpr (integral_storage<T>) {
          if (divide && exponent != 0) {
            answer = Direction == ROUND_UP ? 4 : 3;
            status = Direction == ROUND_UP ? V_LT : V_GT;
          }
        }
        P::reset();
        P::observe = [&] {
          return equal_small(to.raw_value(), answer);
        };
        if (divide) {
          div_2exp_assign(to, y, exponent);
        } else {
          mul_2exp_assign(to, y, exponent);
        }
        if (P::results != std::vector<Result>{status} || !P::observed ||
            !equal_small(to.raw_value(), answer) ||
            (!alias && y.raw_value() != T(7))) {
          return false;
        }
        y.raw_value() = T(7);
        P::reset(true);
        bool caught = false;
        try {
          if (divide) {
            div_2exp_assign(to, y, exponent);
          } else {
            mul_2exp_assign(to, y, exponent);
          }
        } catch (const Handler_Error&) {
          caught = true;
        }
        if (!caught || P::results != std::vector<Result>{status}) {
          return false;
        }
        to.raw_value() = T(7);
      }
    }
  }
  P::reset();
  return true;
}

/*!
  @verifies PPL-SPEC-000909
*/
template <typename T, Rounding_Dir Direction>
bool
divisor_type() {
  using P = Function_Policy<T, Direction>;
  using N = Checked_Number<T, P>;
  N x, y, z, s, t;
  static_assert(std::is_same_v<decltype(gcd_assign(x, y, z)), void>);
  static_assert(std::is_same_v<decltype(gcdext_assign(x, s, t, y, z)), void>);
  for (bool lcm : {false, true}) {
    for (unsigned alias = 0; alias != 3; ++alias) {
      x.raw_value() = T(19);
      y.raw_value() = T(6);
      z.raw_value() = T(4);
      N& to = alias == 1 ? y : alias == 2 ? z : x;
      const T answer(lcm ? 12 : 2);
      P::reset();
      P::observe = [&] {
        return to.raw_value() == answer;
      };
      if (lcm) {
        lcm_assign(to, y, z);
      } else {
        gcd_assign(to, y, z);
      }
      if (P::results != std::vector<Result>{V_EQ} || !P::observed ||
          to.raw_value() != answer) {
        return false;
      }
      y.raw_value() = T(6);
      z.raw_value() = T(4);
      P::reset(true);
      bool caught = false;
      try {
        if (lcm) {
          lcm_assign(to, y, z);
        } else {
          gcd_assign(to, y, z);
        }
      } catch (const Handler_Error&) {
        caught = true;
      }
      if (!caught || P::results != std::vector<Result>{V_EQ}) {
        return false;
      }
      to.raw_value() = T(7);
    }
  }
  const bool unsigned_storage =
    std::is_integral_v<T> && !std::numeric_limits<T>::is_signed;
  y.raw_value() = T(unsigned_storage ? 0 : 6);
  z.raw_value() = T(4);
  const T a(y.raw_value()), b(z.raw_value());
  auto identity = [&] {
    if constexpr (std::is_same_v<T, mpz_class>) {
      return s.raw_value() * a + t.raw_value() * b == x.raw_value();
    } else {
      return static_cast<long>(s.raw_value()) * static_cast<long>(a) +
               static_cast<long>(t.raw_value()) * static_cast<long>(b) ==
             static_cast<long>(x.raw_value());
    }
  };
  P::reset();
  P::observe = [&] {
    return x.raw_value() == T(unsigned_storage ? 4 : 2) && identity();
  };
  gcdext_assign(x, s, t, y, z);
  if (P::results != std::vector<Result>{V_EQ} || !P::observed ||
      !identity() || y.raw_value() != a || z.raw_value() != b) {
    return false;
  }
  P::reset(true);
  bool caught = false;
  try {
    gcdext_assign(x, s, t, y, z);
  } catch (const Handler_Error&) {
    caught = true;
  }
  if (!caught || P::results != std::vector<Result>{V_EQ} ||
      y.raw_value() != a || z.raw_value() != b) {
    return false;
  }
  x.raw_value() = T(7);
  s.raw_value() = T(7);
  t.raw_value() = T(7);
  P::reset();
  return true;
}

/*!
  @verifies PPL-SPEC-000912
*/
template <typename T, Rounding_Dir Direction>
bool
root_type() {
  using P = Function_Policy<T, Direction>;
  using N = Checked_Number<T, P>;
  N x, y;
  static_assert(std::is_same_v<decltype(sqrt_assign(x, y)), void>);
  for (unsigned input : {0U, 9U, 2U}) {
    for (bool alias : {false, true}) {
      x.raw_value() = T(19);
      y.raw_value() = T(input);
      N& to = alias ? y : x;
      if constexpr (std::is_floating_point_v<T>) {
        if (input == 2) {
          continue;
        }
      }
      mpq_class answer(input == 0              ? 0
                       : input == 9            ? 3
                       : Direction == ROUND_UP ? 2
                                               : 1);
      if constexpr (std::is_same_v<T, mpq_class>) {
        if (input == 2) {
          answer = Direction == ROUND_UP ? mpq_class(3, 2) : mpq_class(5, 4);
        }
      }
      const Result status =
        input == 2 ? (Direction == ROUND_UP ? V_LT : V_GT) : V_EQ;
      P::reset();
      P::observe = [&] {
        return equal_small(to.raw_value(), answer);
      };
      sqrt_assign(to, y);
      if (P::results.size() != 1 ||
          !arithmetic_status<T>(P::results[0], status, Direction) ||
          !P::observed || !equal_small(to.raw_value(), answer) ||
          (!alias && y.raw_value() != T(input))) {
        return false;
      }
      y.raw_value() = T(input);
      P::reset(true);
      bool caught = false;
      try {
        sqrt_assign(to, y);
      } catch (const Handler_Error&) {
        caught = true;
      }
      if (!caught || P::results.size() != 1) {
        return false;
      }
      to.raw_value() = T(7);
    }
  }
  P::reset();
  return true;
}

/*!
  @verifies PPL-SPEC-000907
*/
template <typename I, Rounding_Dir Direction>
bool
unary_range_type() {
  using P = Function_Policy<I, Direction>;
  using N = Checked_Number<I, P>;
  for (bool absolute : {false, true}) {
    for (bool in_place : {false, true}) {
      if (absolute && !std::numeric_limits<I>::is_signed) {
        continue;
      }
      N x, y;
      const I source = std::numeric_limits<I>::is_signed
                         ? std::numeric_limits<I>::min()
                         : I(1);
      const Result answer =
        std::numeric_limits<I>::is_signed
          ? (Direction == ROUND_DOWN ? V_GT_SUP
                                     : V_LT_PLUS_INFINITY | V_UNREPRESENTABLE)
          : (Direction == ROUND_UP ? V_LT_INF
                                   : V_GT_MINUS_INFINITY | V_UNREPRESENTABLE);
      for (bool throwing : {false, true}) {
        y.raw_value() = source;
        x.raw_value() = I(7);
        P::reset(throwing);
        N& to = in_place ? y : x;
        bool caught = false;
        try {
          transform(absolute ? Transform::Absolute : Transform::Negate, to, y,
                    in_place);
        } catch (const Handler_Error&) {
          caught = true;
        }
        if (caught != throwing || P::results != std::vector<Result>{answer} ||
            (!in_place && y.raw_value() != source)) {
          return false;
        }
        if (!throwing && Direction == ROUND_DOWN &&
            std::numeric_limits<I>::is_signed &&
            to.raw_value() != std::numeric_limits<I>::max()) {
          return false;
        }
        if (!throwing && Direction == ROUND_UP &&
            !std::numeric_limits<I>::is_signed && to.raw_value() != I(0)) {
          return false;
        }
        to.raw_value() = I(7);
      }
    }
  }
  P::reset();
  return true;
}

/*!
  @verifies PPL-SPEC-000907
  @verifies PPL-SPEC-000908
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-000910
  @verifies PPL-SPEC-000911
  @verifies PPL-SPEC-000912
*/
template <typename T>
bool
scalar_type() {
  bool passed = unary_type<T, ROUND_UP>() && unary_type<T, ROUND_DOWN>() &&
                exact_division_type<T>() && remainder_type<T, ROUND_UP>() &&
                remainder_type<T, ROUND_DOWN>() &&
                accumulation_type<T, ROUND_UP>() &&
                accumulation_type<T, ROUND_DOWN>() &&
                dyadic_type<T, ROUND_UP>() && dyadic_type<T, ROUND_DOWN>() &&
                root_type<T, ROUND_UP>() && root_type<T, ROUND_DOWN>();
  if constexpr (integral_storage<T>) {
    passed =
      divisor_type<T, ROUND_UP>() && divisor_type<T, ROUND_DOWN>() && passed;
  }
  if constexpr (std::is_integral_v<T>) {
    passed = unary_range_type<T, ROUND_UP>() &&
             unary_range_type<T, ROUND_DOWN>() && passed;
  }
  return passed;
}

/*! @verifies PPL-SPEC-000907
    @verifies PPL-SPEC-000908
    @verifies PPL-SPEC-000909
    @verifies PPL-SPEC-000910
    @verifies PPL-SPEC-000911
    @verifies PPL-SPEC-000912 Checks all standard integer widths, absent
    unrelated defaults, function result dispatch, aliases and exceptions. */
bool
native_functions() {
  return scalar_type<char>() && scalar_type<signed char>() &&
         scalar_type<unsigned char>() && scalar_type<short>() &&
         scalar_type<unsigned short>() && scalar_type<int>() &&
         scalar_type<unsigned int>() && scalar_type<long>() &&
         scalar_type<unsigned long>() && scalar_type<long long>() &&
         scalar_type<unsigned long long>();
}

/*! @verifies PPL-SPEC-000907
    @verifies PPL-SPEC-000908
    @verifies PPL-SPEC-000909
    @verifies PPL-SPEC-000910
    @verifies PPL-SPEC-000911
    @verifies PPL-SPEC-000912 Checks GMP function wrappers, exact quotient
    with handler-only policy and rational roots at an explicit precision. */
bool
gmp_functions() {
  return scalar_type<mpz_class>() && scalar_type<mpq_class>();
}

/*! @verifies PPL-SPEC-000907
    @verifies PPL-SPEC-000908
    @verifies PPL-SPEC-000910
    @verifies PPL-SPEC-000911
    @verifies PPL-SPEC-000912 Checks configured floating wrappers with the
    admitted hardware mode and function-only result policy. */
bool
floating_functions() {
  bool passed = true;
#if PPL_SUPPORTED_FLOAT
  passed = scalar_type<float>() && passed;
#endif
#if PPL_SUPPORTED_DOUBLE
  passed = scalar_type<double>() && passed;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  passed = scalar_type<long double>() && passed;
#endif
  return passed;
}

/*!
  @verifies PPL-SPEC-000908
*/
template <typename I>
bool
checked_exact_range_type() {
  if constexpr (!std::numeric_limits<I>::is_signed) {
    return true;
  } else {
    using P = Recording_Policy<I>;
    using N = Checked_Number<I, P>;
    const I minimum = std::numeric_limits<I>::min();
    for (unsigned alias = 0; alias != 3; ++alias) {
      for (bool throwing : {false, true}) {
        N output, numerator, denominator;
        output.raw_value() = I(19);
        numerator.raw_value() = minimum;
        denominator.raw_value() = I(-1);
        N& result = alias == 1   ? numerator
                    : alias == 2 ? denominator
                                 : output;
        P::reset(throwing);
        bool caught = false;
        try {
          exact_div_assign(result, numerator, denominator);
        } catch (const Handler_Error&) {
          caught = true;
        }
        if (caught != throwing || P::results.size() != 1 ||
            result_overflow(P::results.front()) != 1 ||
            (alias != 1 && numerator.raw_value() != minimum) ||
            (alias != 2 && denominator.raw_value() != I(-1))) {
          return false;
        }
        result.raw_value() = I(6);
        numerator.raw_value() = I(6);
        denominator.raw_value() = I(3);
        P::reset();
        exact_div_assign(result, numerator, denominator);
        if (result.raw_value() != I(2) || P::results.size() != 1 ||
            result_overflow(P::results.front()) != 0) {
          return false;
        }
      }
    }
    P::reset();
    return true;
  }
}

/*! @verifies PPL-SPEC-000908 Checks that exact quotient range failures
    reach the handler once, including aliases and throwing-handler reuse. */
bool
exact_division_range_dispatch() {
  return checked_exact_range_type<char>() &&
         checked_exact_range_type<signed char>() &&
         checked_exact_range_type<short>() &&
         checked_exact_range_type<int>() &&
         checked_exact_range_type<long>() &&
         checked_exact_range_type<long long>();
}

/*!
  @verifies PPL-SPEC-000842
  @verifies PPL-SPEC-000910
*/
template <typename I, Rounding_Dir Direction>
bool
named_positive_product_overflow_type() {
  if constexpr (!std::numeric_limits<I>::is_signed) {
    return true;
  } else {
    using P = Function_Policy<I, Direction>;
    using N = Checked_Number<I, P>;
    const I maximum = std::numeric_limits<I>::max();
    mpz_class bound(1);
    mpz_mul_2exp(bound.get_mpz_t(), bound.get_mpz_t(),
                 std::numeric_limits<I>::digits);
    --bound;
    const mpz_class product(bound * bound);
    if (product <= bound) {
      return false;
    }
    for (I entry : {I(0), I(-1)}) {
      const mpz_class exact(mpz_class(entry == I(0) ? 0 : -1) - product);
      if (exact >= -bound - 1) {
        return false;
      }
      for (bool throwing : {false, true}) {
        N output, left, right;
        output.raw_value() = entry;
        left.raw_value() = maximum;
        right.raw_value() = maximum;
        const auto accepted_result = [&](Result result) {
          if (result == V_UNKNOWN_POS_OVERFLOW ||
              result == (V_UNKNOWN_POS_OVERFLOW | V_UNREPRESENTABLE)) {
            return true;
          }
          if constexpr (Direction == ROUND_UP) {
            return result == V_LT_INF &&
                   output.raw_value() == std::numeric_limits<I>::min();
          } else {
            return result == (V_GT_MINUS_INFINITY | V_UNREPRESENTABLE);
          }
        };
        P::reset(throwing);
        P::observe = [&] {
          return P::results.size() == 1 &&
                 accepted_result(P::results.front());
        };
        bool caught = false;
        try {
          sub_mul_assign(output, left, right);
        } catch (const Handler_Error&) {
          caught = true;
        }
        if (caught != throwing || P::results.size() != 1 || !P::observed ||
            !accepted_result(P::results.front()) ||
            left.raw_value() != maximum || right.raw_value() != maximum) {
          return false;
        }
        output.raw_value() = I(6);
        left.raw_value() = I(2);
        right.raw_value() = I(2);
        P::reset();
        P::observe = [&] {
          return output.raw_value() == I(2);
        };
        sub_mul_assign(output, left, right);
        if (P::results != std::vector<Result>{V_EQ} || !P::observed ||
            output.raw_value() != I(2) || left.raw_value() != I(2) ||
            right.raw_value() != I(2)) {
          return false;
        }
      }
    }
    P::reset();
    return true;
  }
}

/*! @verifies PPL-SPEC-000910 Checks one named default-direction handler
    dispatch for intermediate product failure and surviving destination reuse.
    @verifies PPL-SPEC-000842 Checks truthful range or intermediate-product
    outcomes for zero and negative entry destinations against unbounded
   bounds. */
bool
named_positive_product_overflow_dispatch() {
  return named_positive_product_overflow_type<char, ROUND_UP>() &&
         named_positive_product_overflow_type<char, ROUND_DOWN>() &&
         named_positive_product_overflow_type<signed char, ROUND_UP>() &&
         named_positive_product_overflow_type<signed char, ROUND_DOWN>() &&
         named_positive_product_overflow_type<short, ROUND_UP>() &&
         named_positive_product_overflow_type<short, ROUND_DOWN>() &&
         named_positive_product_overflow_type<int, ROUND_UP>() &&
         named_positive_product_overflow_type<int, ROUND_DOWN>() &&
         named_positive_product_overflow_type<long, ROUND_UP>() &&
         named_positive_product_overflow_type<long, ROUND_DOWN>() &&
         named_positive_product_overflow_type<long long, ROUND_UP>() &&
         named_positive_product_overflow_type<long long, ROUND_DOWN>();
}

} // namespace

/*!
  \brief Run the selected checked-scalar contract controls.
  \return Independent sign, classification or size selected by this reference
    model.
  @verifies PPL-SPEC-000907
  @verifies PPL-SPEC-000908
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-000910
  @verifies PPL-SPEC-000911
  @verifies PPL-SPEC-000912
*/
int
main() {
  const int original = std::fegetround();
  const unsigned precision = irrational_precision();
  set_irrational_precision(2);
  bool passed = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return 1;
    }
    if (!native_functions() || !gmp_functions() ||
        !exact_division_range_dispatch() ||
        !named_positive_product_overflow_dispatch() ||
        irrational_precision() != 2 || std::fegetround() != mode) {
      std::cerr << "integral/GMP named functions failed in hardware mode "
                << mode << '\n';
      passed = false;
    }
  }
  if (std::fesetround(FE_UPWARD) != 0) {
    return 1;
  }
  if (!floating_functions() || std::fegetround() != FE_UPWARD ||
      irrational_precision() != 2) {
    std::cerr << "floating named functions failed\n";
    passed = false;
  }
  set_irrational_precision(precision);
  if (std::fesetround(original) != 0) {
    return 1;
  }
  return passed ? 0 : 1;
}
