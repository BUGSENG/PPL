/* Implementation of some math utility functions: inline functions.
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

#ifndef PPL_MATH_UTILITIES_INLINES_HH
#define PPL_MATH_UTILITIES_INLINES_HH 1

#include "Coefficient_defs.hh"
#include "assertions.hh"
#include <limits>
#include <type_traits>

namespace Parma_Polyhedra_Library {

inline void
normalize2(Coefficient_traits::const_reference x,
           Coefficient_traits::const_reference y,
           Coefficient& n_x, Coefficient& n_y) {
  // Divide both coefficients by their positive gcd to obtain a primitive
  // pair; the caller excludes the all-zero pair, whose gcd would be zero.
  PPL_DIRTY_TEMP_COEFFICIENT(gcd);
  gcd_assign(gcd, x, y);
  exact_div_assign(n_x, x, gcd);
  exact_div_assign(n_y, y, gcd);
}

template <typename T>
inline T
low_bits_mask(const unsigned n) {
  PPL_ASSERT(n < unsigned(std::numeric_limits<T>::digits));
  return static_cast<T>((static_cast<T>(1) << n) - 1);
}

template <typename T>
inline std::enable_if_t<Is_Native_Or_Checked<T>::value, void>
numer_denom(const T& from, Coefficient& numer, Coefficient& denom) {
  // Convert through an exact rational before extracting numerator and
  // denominator, avoiding a rounded intermediate representation.
  PPL_ASSERT(!is_not_a_number(from)
         && !is_minus_infinity(from)
         && !is_plus_infinity(from));
  PPL_DIRTY_TEMP(mpq_class, q);
  assign_r(q, from, ROUND_NOT_NEEDED);
  numer = q.get_num();
  denom = q.get_den();
}

template <typename T>
inline std::enable_if_t<Is_Native_Or_Checked<T>::value, void>
div_round_up(T& to, Coefficient_traits::const_reference x,
             Coefficient_traits::const_reference y) {
  PPL_DIRTY_TEMP(mpq_class, q_x);
  PPL_DIRTY_TEMP(mpq_class, q_y);
  // Note: this code assumes that a Coefficient is always convertible
  // to an mpq_class without loss of precision.
  assign_r(q_x, x, ROUND_NOT_NEEDED);
  assign_r(q_y, y, ROUND_NOT_NEEDED);
  div_assign_r(q_x, q_x, q_y, ROUND_NOT_NEEDED);
  assign_r(to, q_x, ROUND_UP);
}

template <typename N>
inline void
min_assign(N& x, const N& y) {
  if (x > y) {
    x = y;
  }
}

template <typename N>
inline void
max_assign(N& x, const N& y) {
  if (x < y) {
    x = y;
  }
}

template <typename T>
inline std::enable_if_t<Is_Native_Or_Checked<T>::value, bool>
is_even(const T& x) {
  T mod;
  return (umod_2exp_assign_r(mod, x, 1, ROUND_DIRECT | ROUND_STRICT_RELATION) == V_EQ)
    && (mod == 0);
}

template <typename T>
inline std::enable_if_t<Is_Native_Or_Checked<T>::value, bool>
is_additive_inverse(const T& x, const T& y) {
  // For bounded native integers, negate only a nonnegative signed operand
  // and compare the other side, avoiding negation of the minimum value.
  // Unsigned values can be additive inverses only when both are zero.
  using Raw = std::remove_cvref_t<decltype
    (Native_Checked_From_Wrapper<T>::raw_value(x))>;
  using Policy = typename Native_Checked_From_Wrapper<T>::Policy;
  if constexpr (std::numeric_limits<Raw>::is_integer
                && std::numeric_limits<Raw>::is_bounded
                && !Policy::has_infinity && !Policy::has_nan) {
    const auto& raw_x = Native_Checked_From_Wrapper<T>::raw_value(x);
    const auto& raw_y = Native_Checked_From_Wrapper<T>::raw_value(y);
    if constexpr (std::numeric_limits<Raw>::is_signed) {
      return (raw_x >= 0) ? (-raw_x == raw_y)
        : ((raw_y >= 0) && (raw_x == -raw_y));
    }
    else {
      return (raw_x == 0) && (raw_y == 0);
    }
  }
  else {
    T negated_x;
    return (neg_assign_r(negated_x, x, ROUND_DIRECT | ROUND_STRICT_RELATION) == V_EQ)
      && (negated_x == y);
  }
}

inline bool
is_canonical(const mpq_class& x) {
  // For a positive denominator, canonicalization preserves that
  // denominator exactly when the original fraction is already reduced.
  // Normalize a copy so the test does not change its argument.
  if (x.get_den() <= 0) {
    return false;
  }
  PPL_DIRTY_TEMP(mpq_class, temp);
  temp = x;
  temp.canonicalize();
  return temp.get_den() == x.get_den();
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_MATH_UTILITIES_INLINES_HH)
