/* Independent integer residue and wrapping-refinement models.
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

#ifndef PPL_TEST_WRAPPING_ORACLE_HH
#define PPL_TEST_WRAPPING_ORACLE_HH 1

#include "boxqueryoracle.hh"

namespace Wrapping_Oracle {

using namespace Box_Query_Oracle;

/*!
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001225
*/
inline mpz_class
period(Bounded_Integer_Type_Width width) {
  unsigned bits = 128;
  switch (width) {
  case BITS_8:
    bits = 8;
    break;
  case BITS_16:
    bits = 16;
    break;
  case BITS_32:
    bits = 32;
    break;
  case BITS_64:
    bits = 64;
    break;
  case BITS_128:
    break;
  }
  mpz_class p = 1;
  p <<= bits;
  return p;
}

/*!
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001043
  @verifies PPL-SPEC-001225
*/
inline Axis
machine_range(Bounded_Integer_Type_Width width,
              Bounded_Integer_Type_Representation r) {
  const mpz_class p = period(width), half = p / 2;
  return r == UNSIGNED ? bounded(0, mpq_class(p - 1))
                       : bounded(mpq_class(-half), mpq_class(half - 1));
}

/*!
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001225
*/
inline mpz_class
residue(const mpz_class& input, Bounded_Integer_Type_Width width,
        Bounded_Integer_Type_Representation r) {
  const mpz_class p = period(width), quotient = input / p;
  mpz_class result = input - quotient * p;
  if (result < 0) {
    result += p;
  }
  if (r == SIGNED_2_COMPLEMENT && result >= p / 2) {
    result -= p;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001042
*/
inline bool
contains(const Axis& a, const mpq_class& x) {
  return member(Product{{a}, false}, {x});
}

/*!
  @verifies PPL-SPEC-001042
*/
inline Axis
integer_image(const Axis& input, const Axis& refinement,
              Bounded_Integer_Type_Representation r) {
  Axis result = bounded(1, 0);
  bool first = true;
  if (empty(input) || empty(refinement)) {
    return result;
  }
  // Truncated endpoint quotients plus two guard integers on each side
  // contain every integer of each finite source, including negative
  // fractions. No PPL rounding or modular helper is used to choose the
  // candidates.
  mpz_class first_candidate = -1024, last_candidate = 1024;
  if (!input.lower_infinite) {
    first_candidate = input.lower.get_num() / input.lower.get_den() - 2;
  }
  if (!input.upper_infinite) {
    last_candidate = input.upper.get_num() / input.upper.get_den() + 2;
  }
  for (mpz_class i = first_candidate; i <= last_candidate; ++i) {
    if (contains(input, mpq_class(i))) {
      const mpz_class v = residue(i, BITS_8, r);
      if (!contains(refinement, mpq_class(v))) {
        continue;
      }
      if (first) {
        result = bounded(mpq_class(v), mpq_class(v));
        first = false;
      } else {
        result.lower = std::min(result.lower, mpq_class(v));
        result.upper = std::max(result.upper, mpq_class(v));
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001043
*/
template <typename I>
I
interval(const Axis& a) {
  I result(0);
  result.assign(UNIVERSE);
  if (empty(a)) {
    result.assign(EMPTY);
    return result;
  }
  if (!a.lower_infinite) {
    result.add_constraint(i_constraint(
      a.lower_open ? GREATER_THAN : GREATER_OR_EQUAL, a.lower, true));
  }
  if (!a.upper_infinite) {
    result.add_constraint(
      i_constraint(a.upper_open ? LESS_THAN : LESS_OR_EQUAL, a.upper, true));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001042
*/
template <typename I>
Axis
axis(const I& value) {
  if (value.is_empty()) {
    return bounded(1, 0);
  }
  Axis a;
  a.lower_infinite = value.lower_is_boundary_infinity();
  a.upper_infinite = value.upper_is_boundary_infinity();
  if (!a.lower_infinite) {
    assign_r(a.lower, value.lower(), ROUND_NOT_NEEDED);
    a.lower_open = value.lower_is_open();
  }
  if (!a.upper_infinite) {
    assign_r(a.upper, value.upper(), ROUND_NOT_NEEDED);
    a.upper_open = value.upper_is_open();
  }
  return a;
}

/* @verifies PPL-SPEC-001043 */
inline bool
rows_hold(const std::vector<Linear>& rows,
          const std::vector<mpq_class>& point) {
  for (const Linear& row : rows) {
    const mpq_class value = evaluate(row, point);
    if (row.relation == 0   ? value != 0
        : row.relation == 1 ? value < 0
                            : value <= 0) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001043 */
inline Axis
concrete_box_image(const Axis& entry, Bounded_Integer_Type_Representation r,
                   Bounded_Integer_Type_Overflow overflow,
                   const std::vector<Linear>& guard) {
  const Axis machine = machine_range(BITS_8, r);
  std::vector<mpq_class> outputs;
  bool may_overflow = entry.lower_infinite || entry.upper_infinite;
  for (int i = -1024; i <= 1024; ++i) {
    if (contains(entry, mpq_class(i))) {
      if (overflow == OVERFLOW_WRAPS) {
        outputs.push_back(mpq_class(residue(mpz_class(i), BITS_8, r)));
      } else if (contains(machine, mpq_class(i))) {
        outputs.push_back(i);
      } else {
        may_overflow = true;
      }
    }
  }
  if (overflow == OVERFLOW_UNDEFINED && may_overflow) {
    for (int i = -128; i <= 255; ++i) {
      if (contains(machine, mpq_class(i))) {
        outputs.push_back(i);
      }
    }
  }
  Axis image = bounded(1, 0);
  bool first = true;
  for (const mpq_class& v : outputs) {
    if (rows_hold(guard, {v, q(1, 2)})) {
      if (first) {
        image = bounded(v, v);
        first = false;
      } else {
        image.lower = std::min(image.lower, v);
        image.upper = std::max(image.upper, v);
      }
    }
  }
  return image;
}
} // namespace Wrapping_Oracle
#endif // !defined(PPL_TEST_WRAPPING_ORACLE_HH)
