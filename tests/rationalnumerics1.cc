/* Finite rational numeric interface tests.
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
#include "Coefficient_defs.hh"
#include "math_utilities_defs.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000091
  @verifies PPL-SPEC-000092
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000094
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000096
  @verifies PPL-SPEC-000097
*/
const std::array<Rounding_Dir, 8> directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
   ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
   ROUND_IGNORE | ROUND_STRICT_RELATION,
   ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000091
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000094
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000096
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000098
  @verifies PPL-SPEC-000099
*/
mpq_class
fraction(const mpz_class& numerator, const mpz_class& denominator) {
  mpq_class value;
  value.get_num() = numerator;
  value.get_den() = denominator;
  value.canonicalize();
  return value;
}

/*!
  @verifies PPL-SPEC-000091
  @verifies PPL-SPEC-000092
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000094
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000096
  @verifies PPL-SPEC-000097
*/
bool
canonical_components(const mpq_class& value) {
  if (value.get_den() <= 0) {
    return false;
  }
  mpz_class a(value.get_num()), b(value.get_den());
  if (a < 0) {
    a = -a;
  }
  while (b != 0) {
    const mpz_class remainder(a % b);
    a = b;
    b = remainder;
  }
  return a == 1;
}

/*!
  @verifies PPL-SPEC-000091
  @verifies PPL-SPEC-000092
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000094
  @verifies PPL-SPEC-000096
  @verifies PPL-SPEC-000097
*/
bool
matches(const mpq_class& value, const mpz_class& numerator,
        const mpz_class& denominator) {
  return canonical_components(value) &&
         value.get_num() * denominator == numerator * value.get_den();
}

/*!
  @verifies PPL-SPEC-000091
*/
template <typename T>
bool
integer_assignment_type() {
  const T values[] = {T(0), T(7), std::numeric_limits<T>::min(),
                      std::numeric_limits<T>::max()};
  for (T value : values) {
    const mpz_class expected(std::to_string(value));
    for (Rounding_Dir direction : directions) {
      mpq_class output(7, 13);
      if (assign_r(output, value, direction) != V_EQ ||
          output.get_num() != expected || output.get_den() != 1) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000091 Checks integral source types and endpoints,
    exact rational assignment, self-aliasing and independent source values. */
bool
exact_assignments() {
  if (!integer_assignment_type<char>() ||
      !integer_assignment_type<signed char>() ||
      !integer_assignment_type<unsigned char>() ||
      !integer_assignment_type<short>() ||
      !integer_assignment_type<unsigned short>() ||
      !integer_assignment_type<int>() ||
      !integer_assignment_type<unsigned int>() ||
      !integer_assignment_type<long>() ||
      !integer_assignment_type<unsigned long>() ||
      !integer_assignment_type<long long>() ||
      !integer_assignment_type<unsigned long long>()) {
    return false;
  }
  const mpz_class integer("-340282366920938463463374607431768211507");
  const mpq_class source(fraction(integer, mpz_class(37)));
  for (Rounding_Dir direction : directions) {
    mpq_class output(7, 13);
    if (assign_r(output, integer, direction) != V_EQ ||
        output.get_num() != integer || output.get_den() != 1) {
      return false;
    }
    if (assign_r(output, source, direction) != V_EQ ||
        !matches(output, integer, mpz_class(37))) {
      return false;
    }
    if (assign_r(output, output, direction) != V_EQ ||
        !matches(output, integer, mpz_class(37))) {
      return false;
    }
    output = 11;
    if (!matches(source, integer, mpz_class(37))) {
      return false;
    }
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-000092
*/
template <typename Float>
bool
floating_type_assignments() {
  static_assert(std::numeric_limits<Float>::radix == 2);
  const int digits = std::numeric_limits<Float>::digits;
  const int maximum_exponent = std::numeric_limits<Float>::max_exponent;
  const int minimum_exponent = std::numeric_limits<Float>::min_exponent;

  struct Case {
    Float source;
    mpz_class numerator;
    mpz_class denominator;
  };

  const mpz_class significand((mpz_class(1) << digits) - 1);
  const mpz_class maximum(significand << (maximum_exponent - digits));
  const mpz_class successor_denominator(mpz_class(1) << (digits - 1));
  const Case cases[] = {
    {Float(0), mpz_class(0), mpz_class(1)},
    {-Float(0), mpz_class(0), mpz_class(1)},
    {Float(0.375), mpz_class(3), mpz_class(8)},
    {Float(-0.375), mpz_class(-3), mpz_class(8)},
    {Float(7.5), mpz_class(15), mpz_class(2)},
    {std::nextafter(Float(1), Float(2)), successor_denominator + 1,
     successor_denominator},
    {std::numeric_limits<Float>::min(), mpz_class(1),
     mpz_class(1) << (1 - minimum_exponent)},
    {std::numeric_limits<Float>::max(), maximum, mpz_class(1)},
    {std::numeric_limits<Float>::lowest(), -maximum, mpz_class(1)}};
  for (const Case& item : cases) {
    for (Rounding_Dir direction : directions) {
      mpq_class output(7, 13);
      if (assign_r(output, item.source, direction) != V_EQ ||
          !matches(output, item.numerator, item.denominator)) {
        return false;
      }
    }
  }
  if (std::numeric_limits<Float>::has_denorm == std::denorm_present) {
    const Float source = std::numeric_limits<Float>::denorm_min();
    const mpz_class denominator(mpz_class(1) << (digits - minimum_exponent));
    for (Rounding_Dir direction : directions) {
      mpq_class output;
      if (assign_r(output, source, direction) != V_EQ ||
          !matches(output, mpz_class(1), denominator)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000092
*/
class Rounding_State {
public:
  /*!
    @verifies PPL-SPEC-000092
  */
  Rounding_State() : previous(std::fegetround()) {
  }

  /*! \brief
    Restore the saved C rounding mode if fegetround supplied one.

    @verifies PPL-SPEC-000092
  */
  ~Rounding_State() {
    if (previous != -1) {
      std::fesetround(previous);
    }
  }

private:
  int previous;
};

/*! @verifies PPL-SPEC-000092 Checks exact significand/power-of-two
    answers for all finite native formats and supported hardware roundings. */
bool
finite_floating_assignments() {
  const Rounding_State saved;
  const int states[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  for (int state : states) {
    if (std::fesetround(state) != 0) {
      continue;
    }
#if PPL_SUPPORTED_FLOAT
    if (!floating_type_assignments<float>()) {
      return false;
    }
#endif
#if PPL_SUPPORTED_DOUBLE
    if (!floating_type_assignments<double>()) {
      return false;
    }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    if (!floating_type_assignments<long double>()) {
      return false;
    }
#endif
    if (std::fegetround() != state) {
      return false;
    }
  }
  return true;
}

#endif

/*!
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000097
*/
using Binary_Operation = Result (*)(mpq_class&, const mpq_class&,
                                    const mpq_class&, Rounding_Dir);

/*! @verifies PPL-SPEC-000093 Checks exact status and integer
    cross-product answers for binary rational arithmetic and every alias. */
bool
binary_arithmetic() {
  const mpq_class samples[] = {
    fraction(-11, 7),
    fraction(-1, 3),
    fraction(0, 1),
    fraction(1, 3),
    fraction(3, 2),
    fraction(11, 7),
    fraction(mpz_class("340282366920938463463374607431768211507"), 37)};
  const Binary_Operation operations[] = {
    add_assign_r<mpq_class, mpq_class, mpq_class>,
    sub_assign_r<mpq_class, mpq_class, mpq_class>,
    mul_assign_r<mpq_class, mpq_class, mpq_class>,
    div_assign_r<mpq_class, mpq_class, mpq_class>};
  for (const mpq_class& a : samples) {
    for (const mpq_class& b : samples) {
      const mpz_class na(a.get_num()), da(a.get_den());
      const mpz_class nb(b.get_num()), db(b.get_den());
      const mpz_class numerators[] = {mpz_class(na * db + nb * da),
                                      mpz_class(na * db - nb * da),
                                      mpz_class(na * nb), mpz_class(na * db)};
      const mpz_class denominators[] = {
        mpz_class(da * db), mpz_class(da * db), mpz_class(da * db),
        mpz_class(da * nb)};
      for (unsigned kind = 0; kind != 4; ++kind) {
        if (kind == 3 && nb == 0) {
          continue;
        }
        for (Rounding_Dir direction : directions) {
          mpq_class output(7, 13);
          if (operations[kind](output, a, b, direction) != V_EQ ||
              !matches(output, numerators[kind], denominators[kind])) {
            return false;
          }
          output = a;
          if (operations[kind](output, output, b, direction) != V_EQ ||
              !matches(output, numerators[kind], denominators[kind])) {
            return false;
          }
          output = b;
          if (operations[kind](output, a, output, direction) != V_EQ ||
              !matches(output, numerators[kind], denominators[kind]) ||
              a.get_num() != na || a.get_den() != da || b.get_num() != nb ||
              b.get_den() != db) {
            return false;
          }
        }
      }
    }
    for (unsigned kind = 0; kind != 4; ++kind) {
      if (kind == 3 && a == 0) {
        continue;
      }
      mpq_class output(a);
      const mpq_class expected(kind == 0   ? mpq_class(2 * a)
                               : kind == 1 ? mpq_class(0)
                               : kind == 2 ? mpq_class(a * a)
                                           : mpq_class(1));
      if (operations[kind](output, output, output, ROUND_NOT_NEEDED) !=
            V_EQ ||
          output != expected || !canonical_components(output)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000094
*/
using Unary_Operation = Result (*)(mpq_class&, const mpq_class&,
                                   Rounding_Dir);

/*! @verifies PPL-SPEC-000094 Checks literal sign/floor/ceiling/truncation
    answers, integral result denominators, exact statuses and in-place use. */
bool
signs_and_integral_rounding() {
  struct Case {
    int n, d, floor, ceil, trunc;
  };

  const Case cases[] = {
    {-11, 3, -4, -3, -3}, {-7, 2, -4, -3, -3}, {-3, 1, -3, -3, -3},
    {-1, 3, -1, 0, 0},    {0, 1, 0, 0, 0},     {1, 3, 0, 1, 0},
    {3, 1, 3, 3, 3},      {7, 2, 3, 4, 3},     {11, 3, 3, 4, 3}};
  const Unary_Operation operations[] = {
    neg_assign_r<mpq_class, mpq_class>, abs_assign_r<mpq_class, mpq_class>,
    floor_assign_r<mpq_class, mpq_class>, ceil_assign_r<mpq_class, mpq_class>,
    trunc_assign_r<mpq_class, mpq_class>};
  for (const Case& item : cases) {
    const mpq_class source(fraction(item.n, item.d));
    const mpq_class expected[] = {
      fraction(-item.n, item.d),
      fraction(item.n < 0 ? -item.n : item.n, item.d), mpq_class(item.floor),
      mpq_class(item.ceil), mpq_class(item.trunc)};
    for (unsigned kind = 0; kind != 5; ++kind) {
      for (Rounding_Dir direction : directions) {
        mpq_class output(7, 13);
        if (operations[kind](output, source, direction) != V_EQ ||
            output != expected[kind] || !canonical_components(output)) {
          return false;
        }
        output = source;
        if (operations[kind](output, output, direction) != V_EQ ||
            output != expected[kind] || !canonical_components(output) ||
            !matches(source, mpz_class(item.n), mpz_class(item.d))) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000095 Checks signed rational quotient/remainder
    literal answers, reconstruction, bounds and destination/input aliases. */
bool
quotients_and_remainders() {
  struct Case {
    int an, ad, bn, bd, q, rn, rd;
  };

  const Case cases[] = {{7, 3, 2, 5, 5, 1, 3},   {-7, 3, 2, 5, -5, -1, 3},
                        {7, 3, -2, 5, -5, 1, 3}, {-7, 3, -2, 5, 5, -1, 3},
                        {1, 3, 7, 5, 0, 1, 3},   {-1, 3, 7, 5, 0, -1, 3},
                        {3, 2, 1, 2, 3, 0, 1},   {0, 1, -7, 5, 0, 0, 1}};
  const Binary_Operation operations[] = {
    idiv_assign_r<mpq_class, mpq_class, mpq_class>,
    rem_assign_r<mpq_class, mpq_class, mpq_class>};
  for (const Case& item : cases) {
    const mpq_class a(fraction(item.an, item.ad)),
      b(fraction(item.bn, item.bd));
    const mpq_class remainder(fraction(item.rn, item.rd));
    if (a != b * item.q + remainder || abs(remainder) >= abs(b) ||
        (remainder != 0 && ::sgn(remainder) != ::sgn(a))) {
      return false;
    }
    for (unsigned kind = 0; kind != 2; ++kind) {
      const mpq_class expected(kind == 0 ? mpq_class(item.q) : remainder);
      for (Rounding_Dir direction : directions) {
        mpq_class output(7, 13);
        if (operations[kind](output, a, b, direction) != V_EQ ||
            output != expected || !canonical_components(output)) {
          return false;
        }
        output = a;
        if (operations[kind](output, output, b, direction) != V_EQ ||
            output != expected || !canonical_components(output)) {
          return false;
        }
        output = b;
        if (operations[kind](output, a, output, direction) != V_EQ ||
            output != expected || !canonical_components(output)) {
          return false;
        }
      }
    }
  }
  for (unsigned kind = 0; kind != 2; ++kind) {
    mpq_class same(fraction(-7, 3));
    if (operations[kind](same, same, same, ROUND_NOT_NEEDED) != V_EQ ||
        same != (kind == 0 ? 1 : 0)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000096
*/
using Dyadic_Operation = Result (*)(mpq_class&, const mpq_class&,
                                    unsigned int, Rounding_Dir);

/*! @verifies PPL-SPEC-000096 Checks dyadic arithmetic and both residue
    conventions, half-period ties, canonicalization and in-place evaluation.
 */
bool
dyadic_operations() {
  const Dyadic_Operation operations[] = {
    add_2exp_assign_r<mpq_class, mpq_class>,
    sub_2exp_assign_r<mpq_class, mpq_class>,
    mul_2exp_assign_r<mpq_class, mpq_class>,
    div_2exp_assign_r<mpq_class, mpq_class>,
    umod_2exp_assign_r<mpq_class, mpq_class>,
    smod_2exp_assign_r<mpq_class, mpq_class>};
  for (unsigned exponent : {0U, 1U, 7U, 65U, 129U}) {
    const mpz_class m(mpz_class(1) << exponent);
    const mpq_class samples[] = {
      fraction(0, 1),      fraction(-7, 3),        fraction(7, 3),
      fraction(-m, 2),     fraction(m, 2),         fraction(m * 3, 2),
      fraction(-m * 3, 2), fraction(m * 3 + 1, 2), fraction(m * 3 - 1, 2)};
    for (const mpq_class& source : samples) {
      const mpz_class n(source.get_num()), d(source.get_den());
      mpz_class unsigned_quotient, centered_quotient;
      const mpz_class period_denominator(d * m);
      mpz_fdiv_q(unsigned_quotient.get_mpz_t(), n.get_mpz_t(),
                 period_denominator.get_mpz_t());
      const mpz_class centered_numerator(n * 2 + period_denominator);
      const mpz_class centered_denominator(period_denominator * 2);
      mpz_fdiv_q(centered_quotient.get_mpz_t(),
                 centered_numerator.get_mpz_t(),
                 centered_denominator.get_mpz_t());
      const mpz_class numerators[] = {
        mpz_class(n + d * m),
        mpz_class(n - d * m),
        mpz_class(n * m),
        n,
        mpz_class(n - d * m * unsigned_quotient),
        mpz_class(n - d * m * centered_quotient)};
      const mpz_class denominators[] = {d, d, d, mpz_class(d * m), d, d};
      for (unsigned kind = 0; kind != 6; ++kind) {
        for (Rounding_Dir direction : directions) {
          mpq_class output(7, 13);
          if (operations[kind](output, source, exponent, direction) != V_EQ ||
              !matches(output, numerators[kind], denominators[kind])) {
            return false;
          }
          output = source;
          if (operations[kind](output, output, exponent, direction) != V_EQ ||
              !matches(output, numerators[kind], denominators[kind]) ||
              source.get_num() != n || source.get_den() != d) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000097 Checks exact rational product accumulation
    for every source/destination alias partition and large fractional values.
 */
bool
product_accumulation() {
  const Binary_Operation operations[] = {
    add_mul_assign_r<mpq_class, mpq_class, mpq_class>,
    sub_mul_assign_r<mpq_class, mpq_class, mpq_class>};
  const mpq_class a(fraction(-7, 3)), b(fraction(2, 5)), d(fraction(11, 7));
  for (unsigned kind = 0; kind != 2; ++kind) {
    const int sign = kind == 0 ? 1 : -1;
    for (Rounding_Dir direction : directions) {
      mpq_class output(d);
      if (operations[kind](output, a, b, direction) != V_EQ ||
          !matches(output, mpz_class(11 * 15 - sign * 14 * 7),
                   mpz_class(105))) {
        return false;
      }
      output = a;
      const mpq_class left_alias(a + sign * a * b);
      if (operations[kind](output, output, b, direction) != V_EQ ||
          output != left_alias || !canonical_components(output)) {
        return false;
      }
      output = b;
      const mpq_class right_alias(b + sign * a * b);
      if (operations[kind](output, a, output, direction) != V_EQ ||
          output != right_alias || !canonical_components(output)) {
        return false;
      }
      output = d;
      const mpq_class equal_inputs(d + sign * a * a);
      if (operations[kind](output, a, a, direction) != V_EQ ||
          output != equal_inputs || !canonical_components(output)) {
        return false;
      }
      output = a;
      const mpq_class same(a + sign * a * a);
      if (operations[kind](output, output, output, direction) != V_EQ ||
          output != same || !canonical_components(output) ||
          !matches(a, mpz_class(-7), mpz_class(3)) ||
          !matches(b, mpz_class(2), mpz_class(5))) {
        return false;
      }
    }
  }
  const mpq_class huge(
    fraction(mpz_class("340282366920938463463374607431768211507"), 37));
  mpq_class output(-huge);
  if (add_mul_assign_r(output, huge, huge, ROUND_NOT_NEEDED) != V_EQ ||
      output != huge * huge - huge) {
    return false;
  }
  return sub_mul_assign_r(output, huge, huge, ROUND_NOT_NEEDED) == V_EQ &&
         output == -huge && canonical_components(output);
}

/*!
  @verifies PPL-SPEC-000098
*/
mpz_class
exact_coefficient(const Coefficient& value) {
#ifdef PPL_GMP_INTEGERS
  return value;
#else
  return mpz_class(std::to_string(value.raw_value()));
#endif
}

/*! @verifies PPL-SPEC-000098 Checks canonical-form inspection without
    mutation and exact numerator/denominator extraction in the selected
   profile. */
bool
canonical_form_and_components() {
  struct Case {
    int numerator, denominator;
    bool canonical;
  };

  const Case cases[] = {{0, 1, true},   {7, 3, true},   {-7, 3, true},
                        {2, 4, false},  {-2, 4, false}, {0, 7, false},
                        {7, -3, false}, {1, 0, false},  {0, 0, false}};
  for (const Case& item : cases) {
    mpq_class source;
    source.get_num() = item.numerator;
    source.get_den() = item.denominator;
    if (is_canonical(source) != item.canonical ||
        source.get_num() != item.numerator ||
        source.get_den() != item.denominator) {
      return false;
    }
    if (item.canonical) {
      Coefficient numerator(17), denominator(19);
      numer_denom(source, numerator, denominator);
      if (numerator != item.numerator || denominator != item.denominator) {
        return false;
      }
    }
  }
#ifdef PPL_GMP_INTEGERS
  const mpz_class n("340282366920938463463374607431768211507");
  const mpz_class d("18446744073709551617");
  const mpq_class source(fraction(n, d));
  Coefficient numerator, denominator;
  numer_denom(source, numerator, denominator);
  if (exact_coefficient(numerator) != source.get_num() ||
      exact_coefficient(denominator) != source.get_den()) {
    return false;
  }
#endif
#ifdef PPL_CHECKED_INTEGERS
  const mpz_class outside(mpz_class(1) << (PPL_COEFFICIENT_BITS - 1));
  for (bool denominator_overflow : {false, true}) {
    const mpq_class source(denominator_overflow ? fraction(1, outside)
                                                : fraction(outside, 1));
    Coefficient numerator(17), denominator(19);
    bool reported = false;
    try {
      numer_denom(source, numerator, denominator);
    } catch (const std::overflow_error&) {
      reported = true;
      numerator = 7;
      denominator = 3;
    }
    if (!reported || numerator != 7 || denominator != 3) {
      return false;
    }
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000099 Checks finite rational sign, ordering,
    integrality and absence of nonfinite classifications without conversion.
 */
bool
finite_classification() {
  const mpq_class samples[] = {
    fraction(-11, 7),
    fraction(-1, 1),
    fraction(0, 1),
    fraction(1, 3),
    fraction(1, 1),
    fraction(11, 7),
    fraction(mpz_class("340282366920938463463374607431768211507"), 37)};
  for (const mpq_class& a : samples) {
    const mpz_class na(a.get_num()), da(a.get_den());
    const int expected_sign = na < 0 ? -1 : na == 0 ? 0 : 1;
    if (Parma_Polyhedra_Library::sgn(a) != expected_sign ||
        is_integer(a) != (da == 1) || is_not_a_number(a) ||
        is_minus_infinity(a) || is_plus_infinity(a)) {
      return false;
    }
    for (const mpq_class& b : samples) {
      const mpz_class difference(na * b.get_den() - b.get_num() * da);
      const int expected_order = difference < 0    ? -1
                                 : difference == 0 ? 0
                                                   : 1;
      const int order = Parma_Polyhedra_Library::cmp(a, b);
      if ((order < 0    ? -1
           : order == 0 ? 0
                        : 1) != expected_order ||
          a.get_num() != na || a.get_den() != da) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Run the rationalnumerics1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000091
  @verifies PPL-SPEC-000092
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000094
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000096
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000098
  @verifies PPL-SPEC-000099
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the rationalnumerics1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000091
  @verifies PPL-SPEC-000092
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000094
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000096
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000098
  @verifies PPL-SPEC-000099
*/
int
main() {
  const Test tests[] = {
    {"exact_assignments", exact_assignments},
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    {"finite_floating_assignments", finite_floating_assignments},
#endif
    {"binary_arithmetic", binary_arithmetic},
    {"signs_and_integral_rounding", signs_and_integral_rounding},
    {"quotients_and_remainders", quotients_and_remainders},
    {"dyadic_operations", dyadic_operations},
    {"product_accumulation", product_accumulation},
    {"canonical_form_and_components", canonical_form_and_components},
    {"finite_classification", finite_classification},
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
}
