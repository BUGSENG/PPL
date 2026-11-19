/* Finite native floating-point unary and ordering tests.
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
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
class Environment_Guard {
public:
  /*! \brief
    Save the floating environment and record whether feholdexcept succeeded.

    @verifies PPL-SPEC-000325
    @verifies PPL-SPEC-000326
    @verifies PPL-SPEC-000327
    @verifies PPL-SPEC-000328
  */
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  /* @verifies PPL-SPEC-000325
     @verifies PPL-SPEC-000326
     @verifies PPL-SPEC-000327
     @verifies PPL-SPEC-000328 */
  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /*! \brief
    Check whether this fixture successfully saved the floating environment.

    \return
    True exactly when feholdexcept succeeded during construction.

    @verifies PPL-SPEC-000325
    @verifies PPL-SPEC-000326
    @verifies PPL-SPEC-000327
    @verifies PPL-SPEC-000328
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
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
const std::array<Rounding_Dir, 8> directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
   ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
   ROUND_IGNORE | ROUND_STRICT_RELATION,
   ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename F>
mpq_class
exact_native(F source) {
  if (source == F(0)) {
    return mpq_class(0);
  }
  const bool negative = source < 0;
  int exponent;
  F mantissa = std::frexp(negative ? -source : source, &exponent);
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
  if (negative) {
    significand = -significand;
  }
  mpq_class value;
  const int power = exponent - precision;
  if (power >= 0) {
    value.get_num() = significand << power;
    value.get_den() = 1;
  } else {
    value.get_num() = significand;
    value.get_den() = mpz_class(1) << -power;
  }
  value.canonicalize();
  return value;
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename F>
std::vector<F>
values() {
  const int precision = std::numeric_limits<F>::digits;
  const F boundary = std::ldexp(F(1), precision);
  return {F(0),
          F(-0.0),
          F(1),
          F(-1),
          F(0.25),
          F(-0.25),
          F(1.5),
          F(-1.5),
          F(7.75),
          F(-7.75),
          std::numeric_limits<F>::denorm_min(),
          -std::numeric_limits<F>::denorm_min(),
          std::numeric_limits<F>::min(),
          -std::numeric_limits<F>::min(),
          std::nextafter(F(1), F(0)),
          std::nextafter(F(1), F(2)),
          std::nextafter(boundary, F(0)),
          boundary,
          -boundary,
          std::numeric_limits<F>::max(),
          std::numeric_limits<F>::lowest()};
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename Number, typename F>
void
put(Number& output, F source) {
  Native_Checked_To_Wrapper<Number>::raw_value(output) = source;
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename Number>
auto
stored(const Number& source) {
  return Native_Checked_From_Wrapper<Number>::raw_value(source);
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename Number, typename F>
bool
preserved(const Number& source, F entry) {
  return stored(source) == entry &&
         std::signbit(stored(source)) == std::signbit(entry);
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
mpq_class
unary_oracle(const mpq_class& source, unsigned operation) {
  if (operation == 3) {
    return mpq_class(-source);
  }
  if (operation == 4) {
    return source < 0 ? mpq_class(-source) : source;
  }
  mpz_class integer(source.get_num() / source.get_den());
  const mpz_class remainder(source.get_num() - integer * source.get_den());
  if (operation == 0 && remainder < 0) {
    --integer;
  } else if (operation == 1 && remainder > 0) {
    ++integer;
  }
  return mpq_class(integer);
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename To, typename From>
Result
unary(unsigned operation, To& output, const From& source,
      Rounding_Dir direction) {
  switch (operation) {
  case 0:
    return floor_assign_r(output, source, direction);
  case 1:
    return ceil_assign_r(output, source, direction);
  case 2:
    return trunc_assign_r(output, source, direction);
  case 3:
    return neg_assign_r(output, source, direction);
  default:
    return abs_assign_r(output, source, direction);
  }
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename Number, typename F>
bool
unary_result(const Number& output, const mpq_class& expected, F entry,
             unsigned operation) {
  if (exact_native(stored(output)) != expected) {
    return false;
  }
  if (expected != 0) {
    return true;
  }
  const bool expected_sign = operation == 3   ? !std::signbit(entry)
                             : operation == 4 ? false
                                              : std::signbit(entry);
  return std::signbit(stored(output)) == expected_sign;
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename To, typename From, typename F>
bool
unary_pair(unsigned first_operation, unsigned end_operation) {
  for (F value : values<F>()) {
    const mpq_class exact(exact_native(value));
    const int hardware = std::fegetround();
    if (first_operation == 0 && exact.get_den() != 1 &&
        hardware != FE_UPWARD) {
      continue;
    }
    From source;
    put(source, value);
    for (unsigned operation = first_operation; operation != end_operation;
         ++operation) {
      const mpq_class expected(unary_oracle(exact, operation));
      for (Rounding_Dir direction : directions) {
        To output;
        put(output, F(7));
        if (unary(operation, output, source, direction) != V_EQ ||
            !unary_result(output, expected, value, operation) ||
            !preserved(source, value) || std::fegetround() != hardware) {
          return false;
        }
        if constexpr (std::is_same<To, From>::value) {
          To alias;
          put(alias, value);
          if (unary(operation, alias, alias, direction) != V_EQ ||
              !unary_result(alias, expected, value, operation)) {
            return false;
          }
        }
        if constexpr (Is_Checked<To>::value && std::is_same<From, F>::value) {
          To alias;
          put(alias, value);
          if (unary(operation, alias, alias.raw_value(), direction) != V_EQ ||
              !unary_result(alias, expected, value, operation)) {
            return false;
          }
        }
        if constexpr (std::is_same<To, F>::value && Is_Checked<From>::value) {
          From alias;
          put(alias, value);
          if (unary(operation, alias.raw_value(), alias, direction) != V_EQ ||
              !unary_result(alias, expected, value, operation)) {
            return false;
          }
        }
        if (std::fegetround() != hardware) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename F, typename Function>
bool
all_types(Function function) {
  return function.template operator()<F>() &&
         function.template
         operator()<Checked_Number<F, Check_Overflow_Policy<F>>>() &&
         function.template operator()<
           Checked_Number<F, Checked_Number_Transparent_Policy<F>>>() &&
         function
           .template operator()<Checked_Number<F, Extended_Number_Policy>>();
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename F, typename Function>
bool
all_pairs(Function function) {
  return all_types<F>([&]<typename Left>() {
    return all_types<F>([&]<typename Right>() {
      return function.template operator()<Left, Right>();
    });
  });
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename F, unsigned Begin, unsigned End>
bool
unary_type() {
  return all_pairs<F>([]<typename To, typename From>() {
    return unary_pair<To, From, F>(Begin, End);
  });
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename F>
bool
sign_type() {
  return all_types<F>([]<typename Number>() {
    for (F value : values<F>()) {
      const mpq_class exact(exact_native(value));
      const int expected = exact < 0 ? -1 : exact > 0 ? 1 : 0;
      Number source;
      put(source, value);
      const int hardware = std::fegetround();
      if (Parma_Polyhedra_Library::sgn(source) != expected ||
          !preserved(source, value) || std::fegetround() != hardware) {
        return false;
      }
    }
    return true;
  });
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename Left, typename Right>
bool
ordering(const Left& left, const Right& right, int expected) {
  const int comparison = cmp(left, right);
  if ((comparison < 0) != (expected < 0) ||
      (comparison == 0) != (expected == 0) ||
      (comparison > 0) != (expected > 0) ||
      equal(left, right) != (expected == 0) ||
      not_equal(left, right) != (expected != 0) ||
      less_than(left, right) != (expected < 0) ||
      less_or_equal(left, right) != (expected <= 0) ||
      greater_than(left, right) != (expected > 0) ||
      greater_or_equal(left, right) != (expected >= 0)) {
    return false;
  }
  if constexpr (Is_Checked<Left>::value || Is_Checked<Right>::value) {
    if ((left == right) != (expected == 0) ||
        (left != right) != (expected != 0) ||
        (left < right) != (expected < 0) ||
        (left <= right) != (expected <= 0) ||
        (left > right) != (expected > 0) ||
        (left >= right) != (expected >= 0)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename Left, typename Right, typename F>
bool
ordering_pair() {
  const std::vector<F> sources(values<F>());
  std::vector<mpq_class> exact;
  for (F value : sources) {
    exact.push_back(exact_native(value));
  }
  const int hardware = std::fegetround();
  for (unsigned i = 0; i != sources.size(); ++i) {
    Left left;
    put(left, sources[i]);
    if (!ordering(left, left, 0)) {
      return false;
    }
    if constexpr (Is_Checked<Left>::value) {
      if (!ordering(left, left.raw_value(), 0) ||
          !ordering(left.raw_value(), left, 0)) {
        return false;
      }
    }
    for (unsigned j = 0; j != sources.size(); ++j) {
      Right right;
      put(right, sources[j]);
      const int expected = exact[i] < exact[j]   ? -1
                           : exact[i] > exact[j] ? 1
                                                 : 0;
      if (!ordering(left, right, expected) || !preserved(left, sources[i]) ||
          !preserved(right, sources[j]) || std::fegetround() != hardware) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
template <typename F>
bool
ordering_type() {
  return all_pairs<F>([]<typename Left, typename Right>() {
    return ordering_pair<Left, Right, F>();
  });
}

/*!
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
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
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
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

/*! @verifies PPL-SPEC-000325 Checks floor/ceiling/truncation against exact
    rational integer oracles, result statuses, zero signs and storage aliases.
 */
bool
integer_valued_rounding() {
  return all_modes([]<typename F>() {
    return unary_type<F, 0, 3>();
  });
}

/*! @verifies PPL-SPEC-000326 Checks exact negation and absolute value for
    finite extrema/subnormals, all policies, zero signs, directions and
   aliases. */
bool
sign_assignments() {
  return all_modes([]<typename F>() {
    return unary_type<F, 3, 5>();
  });
}

/*! @verifies PPL-SPEC-000327 Checks finite signs independently of coefficient
    width and hardware direction, including both signed zeros and subnormals.
 */
bool
finite_signs() {
  return all_modes([]<typename F>() {
    return sign_type<F>();
  });
}

/*! @verifies PPL-SPEC-000328 Checks all finite operand-policy pairs, cmp
   sign, six named/checked comparisons and self/raw-storage aliases. */
bool
finite_ordering() {
  return all_modes([]<typename F>() {
    return ordering_type<F>();
  });
}

#endif

/*!
  \brief Run the floatingunaryspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the floatingunaryspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-000327
  @verifies PPL-SPEC-000328
*/
int
main() {
#if !PPL_SUPPORTED_FLOAT && !PPL_SUPPORTED_DOUBLE &&                         \
  !PPL_SUPPORTED_LONG_DOUBLE
  std::cout << "Native floating-point unary operations are not configured.\n";
  return 77;
#else
  const Test tests[] = {
    {"integer_valued_rounding", integer_valued_rounding},
    {"sign_assignments", sign_assignments},
    {"finite_signs", finite_signs},
    {"finite_ordering", finite_ordering},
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
