/* Target-adapted numerical expression contracts with exact rounding oracles.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl-config.h"
#include "Init_defs.hh"
#include "expressionprotocolfixture.hh"
#include "Linear_Form_templates.hh"
#include "linearize.hh"
#include <algorithm>
#include <array>
#include <iostream>
#include <map>
#include <stdexcept>
using namespace Parma_Polyhedra_Library;

namespace {

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000992
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
using Target = PPL_Test_Expression::Target;
/* @verifies PPL-SPEC-000991
   @verifies PPL-SPEC-000994
   @verifies PPL-SPEC-000995
   @verifies PPL-SPEC-000996
   @verifies PPL-SPEC-000997
   @verifies PPL-SPEC-000998 */
using Base = Concrete_Expression<Target>;
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
*/
using Binary = Binary_Operator<Target>;
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
*/
using Unary = Unary_Operator<Target>;
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
*/
using Cast = Cast_Operator<Target>;
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000998
*/
using Integer = Integer_Constant<Target>;
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000992
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
*/
using Constant = Floating_Point_Constant<Target>;
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
using Reference = Approximable_Reference<Target>;
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000992
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
const auto single = Concrete_Expression_Type::floating_point(IEEE754_SINGLE);
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
*/
const auto wide = Concrete_Expression_Type::floating_point(IEEE754_QUAD);

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000992
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
*/
mpq_class
pow2(int exponent) {
  mpq_class out(1);
  if (exponent < 0) {
    out.get_den() <<= -exponent;
  } else {
    out.get_num() <<= exponent;
  }
  return out;
}

// Quantize a finite rational to binary32, nearest with ties to an even
// significand.
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000992
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
*/
mpq_class
binary32(const mpq_class& input) {
  if (input == 0) {
    return 0;
  }
  const bool negative = input < 0;
  const mpq_class magnitude = negative ? -input : input;
  int exponent = 0;
  while (magnitude < pow2(exponent)) {
    --exponent;
  }
  while (magnitude >= pow2(exponent + 1)) {
    ++exponent;
  }
  const mpq_class step = pow2(std::max(exponent - 23, -149));
  const mpq_class scaled = magnitude / step;
  mpz_class integer, remainder;
  mpz_fdiv_qr(integer.get_mpz_t(), remainder.get_mpz_t(),
              scaled.get_num_mpz_t(), scaled.get_den_mpz_t());
  const mpz_class twice = 2 * remainder;
  if (twice > scaled.get_den() ||
      (twice == scaled.get_den() && mpz_odd_p(integer.get_mpz_t()))) {
    ++integer;
  }
  const mpq_class out = integer * step;
  return negative ? -out : out;
}

/*!
  \brief Check rounding oracle controls.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000992
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
*/
bool
rounding_oracle_controls() {
  return binary32(1 + pow2(-24)) == 1 &&
         binary32(1 + 3 * pow2(-24)) == 1 + pow2(-22) &&
         binary32(pow2(-150)) == 0 &&
         binary32(3 * pow2(-150)) == 2 * pow2(-149);
}

/* @verifies PPL-SPEC-000991
   @verifies PPL-SPEC-000994
   @verifies PPL-SPEC-000995
   @verifies PPL-SPEC-000996
   @verifies PPL-SPEC-000997
   @verifies PPL-SPEC-000998 */
struct Native_Policy : public Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

/* @verifies PPL-SPEC-000991
   @verifies PPL-SPEC-000992
   @verifies PPL-SPEC-000993
   @verifies PPL-SPEC-000994
   @verifies PPL-SPEC-000995
   @verifies PPL-SPEC-000996
   @verifies PPL-SPEC-000997
   @verifies PPL-SPEC-000998
   @verifies PPL-SPEC-000999 */
template <typename Number>
struct Model {
  using I =
    Interval<Number, Interval_Info_Bitset<unsigned int, Native_Policy>>;
  using F = Linear_Form<I>;
  using Store = std::map<dimension_type, F>;

  /* @verifies PPL-SPEC-000991
     @verifies PPL-SPEC-000992
     @verifies PPL-SPEC-000993
     @verifies PPL-SPEC-000994
     @verifies PPL-SPEC-000995
     @verifies PPL-SPEC-000996
     @verifies PPL-SPEC-000997
     @verifies PPL-SPEC-000998
     @verifies PPL-SPEC-000999 */
  class Oracle final : public FP_Oracle<Target, I> {
  public:
    std::map<dimension_type, I> coordinates;
    std::set<dimension_type> refused_coordinates, refused_associations;
    const Constant* special_constant = nullptr;
    I special_value;
    bool refuse_constant = false, refuse_integer = false,
         refuse_association = false, throw_constant = false;
    mutable std::array<unsigned, 4> calls = {{0, 0, 0, 0}};

    /* @verifies PPL-SPEC-000991
       @verifies PPL-SPEC-000994
       @verifies PPL-SPEC-000995 */
    bool
    get_interval(dimension_type id, I& out) const override {
      ++calls[0];
      const auto i = coordinates.find(id);
      if (i == coordinates.end() || refused_coordinates.count(id)) {
        return false;
      }
      out = i->second;
      return true;
    }

    /* @verifies PPL-SPEC-000991
       @verifies PPL-SPEC-000994
       @verifies PPL-SPEC-000995 */
    bool
    get_fp_constant_value(const Constant& x, I& out) const override {
      ++calls[1];
      if (throw_constant) {
        throw std::runtime_error("oracle refusal");
      }
      if (refuse_constant) {
        return false;
      }
      if (&x == special_constant) {
        out = special_value;
      } else if (x.value.is_universe()) {
        out = I(UNIVERSE);
      } else {
        out = I(x.value.lower());
        out.join_assign(x.value.upper());
      }
      return true;
    }

    /* @verifies PPL-SPEC-000991
       @verifies PPL-SPEC-000994
       @verifies PPL-SPEC-000995 */
    bool
    get_integer_expr_value(const Base& x, I& out) const override {
      ++calls[2];
      if (refuse_integer || !x.template is<Integer_Constant>()) {
        return false;
      }
      out = I(x.template as<Integer_Constant>()->value);
      return true;
    }

    /* @verifies PPL-SPEC-000991
       @verifies PPL-SPEC-000994
       @verifies PPL-SPEC-000995 */
    bool
    get_associated_dimensions(const Reference& x,
                              std::set<dimension_type>& out) const override {
      ++calls[3];
      if (refuse_association) {
        return false;
      }
      for (auto id : x.dimensions) {
        if (refused_associations.count(id)) {
          return false;
        }
      }
      out = x.dimensions;
      return true;
    }
  };

  /* @verifies PPL-SPEC-000991
     @verifies PPL-SPEC-000992
     @verifies PPL-SPEC-000994
     @verifies PPL-SPEC-000995
     @verifies PPL-SPEC-000996
     @verifies PPL-SPEC-000997
     @verifies PPL-SPEC-000998 */
  static mpq_class
  exact(Number x) {
    mpq_class out;
    Checked::assign_mpq_numeric_float(out, x);
    return out;
  }

  /*!
    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000992
    @verifies PPL-SPEC-000998
  */
  static bool
  contains(const I& i, const mpq_class& q) {
    return !i.is_empty() && (!i.is_bounded() || (exact(i.lower()) <= q &&
                                                 q <= exact(i.upper())));
  }

  /* @verifies PPL-SPEC-000991
     @verifies PPL-SPEC-000994
     @verifies PPL-SPEC-000995
     @verifies PPL-SPEC-000996
     @verifies PPL-SPEC-000997
     @verifies PPL-SPEC-000998 */
  static bool
  encloses(const F& f, const std::array<mpq_class, 3>& x,
           const mpq_class& expected) {
    if (f.overflows() || f.space_dimension() > 3) {
      return false;
    }
    mpq_class lower = exact(f.inhomogeneous_term().lower()),
              upper = exact(f.inhomogeneous_term().upper());
    for (unsigned j = 0; j < 3; ++j) {
      const I& c = f.coefficient(Variable(j));
      const mpq_class a = exact(c.lower()) * x[j],
                      b = exact(c.upper()) * x[j];
      lower += std::min(a, b);
      upper += std::max(a, b);
    }
    return lower <= expected && expected <= upper;
  }

  /* @verifies PPL-SPEC-000991
     @verifies PPL-SPEC-000994
     @verifies PPL-SPEC-000995
     @verifies PPL-SPEC-000996
     @verifies PPL-SPEC-000997 */
  static bool
  absolute_error_present(const F& f) {
    const I& c = f.inhomogeneous_term();
    return c.is_bounded() && exact(c.lower()) <= -pow2(-149) &&
           pow2(-149) <= exact(c.upper());
  }

  /* @verifies PPL-SPEC-000991
     @verifies PPL-SPEC-000994
     @verifies PPL-SPEC-000995
     @verifies PPL-SPEC-000996
     @verifies PPL-SPEC-000997 */
  static bool
  coefficient_covers(const F& f, unsigned variable, const mpq_class& lower,
                     const mpq_class& upper) {
    const I& c = f.coefficient(Variable(variable));
    return c.is_bounded() && exact(c.lower()) <= lower &&
           upper <= exact(c.upper());
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000992 Checks leaf replacement, oracle interpretation
     and explicit refusal/exception recovery. */
  static bool
  constants() {
    Oracle oracle;
    Store store;
    F out{Variable(2)};
    const Constant literal(single, Rational_Interval(mpq_class(3, 7)));
    oracle.special_constant = &literal;
    oracle.special_value = I(binary32(mpq_class(3, 7)));
    if (!linearize(literal, oracle, store, out) ||
        out.space_dimension() != 0 ||
        !contains(out.inhomogeneous_term(), binary32(mpq_class(3, 7))) ||
        oracle.calls[0] != 0) {
      return false;
    }
    oracle.refuse_constant = true;
    if (linearize(literal, oracle, store, out)) {
      return false;
    }
    oracle.refuse_constant = false;
    oracle.throw_constant = true;
    try {
      linearize(literal, oracle, store, out);
      return false;
    } catch (const std::runtime_error&) {
    }
    oracle.throw_constant = false;
    const Constant unbounded(single, Rational_Interval(UNIVERSE));
    if (!linearize(unbounded, oracle, store, out) ||
        out.space_dimension() != 0 ||
        !out.inhomogeneous_term().is_universe()) {
      return false;
    }
    return linearize(literal, oracle, store, out) && out.OK() &&
           store.empty();
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000993 Checks exact sign changes and every named
     unsupported operator, preserving the input snapshot. */
  static bool
  unary_and_unsupported() {
    Oracle oracle;
    const Reference leaf(single, {1});
    Store store = {{1, F{Variable(0)}}};
    store.at(1) += I(3);
    const Store before = store;
    F out;
    const Unary plus(single, Unary::UPLUS, &leaf),
      minus(single, Unary::UMINUS, &leaf);
    if (!linearize(plus, oracle, store, out) || out != store.at(1) ||
        !linearize(minus, oracle, store, out) || out != -store.at(1)) {
      return false;
    }
    for (auto op : {Binary::REM, Binary::BAND, Binary::BOR, Binary::BXOR,
                    Binary::LSHIFT, Binary::RSHIFT}) {
      const Binary unsupported(single, op, &leaf, &leaf);
      if (linearize(unsupported, oracle, store, out)) {
        return false;
      }
    }
    const Unary not_supported(single, Unary::BNOT, &leaf);
    try {
      linearize(not_supported, oracle, store, out);
      return false;
    } catch (const std::runtime_error&) {
    }
    oracle.refuse_association = true;
    if (linearize(minus, oracle, store, out)) {
      return false;
    }
    return store == before && oracle.calls[0] == 0;
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000994
      @verifies PPL-SPEC-000995 Compares affine error coefficients and exact
     independently quantized binary32 sums/differences. */
  static bool
  sums_and_differences() {
    Oracle oracle;
    const Reference x(single, {0}), y(single, {1});
    const Store store;
    F out;
    const std::array<std::array<mpq_class, 2>, 5> values = {
      {{{1, pow2(-24)}},
       {{1, 3 * pow2(-24)}},
       {{1 + pow2(-23), -1}},
       {{-1, -3 * pow2(-24)}},
       {{mpq_class(3, 2), mpq_class(-5, 4)}}}};
    const mpq_class u = pow2(-23);
    for (bool subtract : {false, true}) {
      const Binary expression(single, subtract ? Binary::SUB : Binary::ADD,
                              &x, &y);
      const bool success = subtract
                             ? sub_linearize(expression, oracle, store, out)
                             : add_linearize(expression, oracle, store, out);
      if (!success || out.space_dimension() != 2 ||
          !absolute_error_present(out) ||
          !coefficient_covers(out, 0, 1 - u, 1 + u) ||
          !coefficient_covers(out, 1, (subtract ? -1 : 1) - u,
                              (subtract ? -1 : 1) + u)) {
        return false;
      }
      for (const auto& v : values) {
        const mpq_class expected = binary32(
          subtract ? mpq_class(v[0] - v[1]) : mpq_class(v[0] + v[1]));
        if (!encloses(out, {{v[0], v[1], 0}}, expected)) {
          return false;
        }
      }
      F dispatched;
      if (!linearize(expression, oracle, store, dispatched) ||
          dispatched != out) {
        return false;
      }
      for (unsigned failed : {0U, 1U}) {
        oracle.refused_associations = {failed};
        if (linearize(expression, oracle, store, out)) {
          return false;
        }
      }
      oracle.refused_associations.clear();
    }
    return store.empty() && oracle.calls[0] == 0;
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000996 Checks both scalar-selection orientations,
     exact product rounding and all necessary oracle refusals. */
  static bool
  multiplication() {
    Oracle oracle;
    Reference x(single, {0}), y(single, {1});
    const Store store;
    F out;
    const Binary expression(single, Binary::MUL, &x, &y);
    const mpq_class a = 1 + pow2(-23), b = 1 + pow2(-23);
    oracle.coordinates = {{0, I(a)}, {1, I(b)}};
    if (!mul_linearize(expression, oracle, store, out) ||
        !encloses(out, {{a, b, 0}}, binary32(a * b)) ||
        out.coefficient(Variable(1)).is_singleton()) {
      return false;
    }
    for (unsigned narrow : {0U, 1U}) {
      oracle.coordinates[0] = I(2);
      oracle.coordinates[1] = I(2);
      oracle.coordinates[1 - narrow].join_assign(4);
      if (!linearize(expression, oracle, store, out) ||
          !absolute_error_present(out) ||
          !coefficient_covers(out, 1 - narrow, 2 * (1 - pow2(-23)),
                              2 * (1 + pow2(-23)))) {
        return false;
      }
      for (int p : {2, 3, 4}) {
        if (!encloses(out,
                      {{narrow == 0 ? mpq_class(2) : mpq_class(p),
                        narrow == 1 ? mpq_class(2) : mpq_class(p), 0}},
                      4 + 2 * (p - 2))) {
          return false;
        }
      }
    }
    for (unsigned failed : {0U, 1U}) {
      oracle.refused_coordinates = {failed};
      if (linearize(expression, oracle, store, out)) {
        return false;
      }
    }
    oracle.refused_coordinates.clear();
    for (unsigned failed : {0U, 1U}) {
      oracle.refused_associations = {failed};
      if (linearize(expression, oracle, store, out)) {
        return false;
      }
    }
    oracle.refused_associations.clear();
    oracle.coordinates[0] = I(UNIVERSE);
    oracle.coordinates[1] = I(UNIVERSE);
    if (linearize(expression, oracle, store, out)) {
      return false;
    }
    oracle.coordinates[1] = I(3);
    if (!linearize(expression, oracle, store, out) ||
        out.coefficient(Variable(0)) == 0) {
      return false;
    }
    return store.empty();
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000997 Checks nonzero divisor enclosures, quotient
     rounding and conservative rejection at open zero endpoints. */
  static bool
  division() {
    Oracle oracle;
    Reference x(single, {0}), y(single, {1});
    const Store store;
    F out;
    const Binary expression(single, Binary::DIV, &x, &y);
    const mpq_class u = pow2(-23);
    oracle.coordinates = {{0, I(1)}, {1, I(3)}};
    if (!div_linearize(expression, oracle, store, out) ||
        !absolute_error_present(out) ||
        !encloses(out, {{1, 3, 0}}, binary32(mpq_class(1, 3))) ||
        !coefficient_covers(out, 0, (1 - u) / 3, (1 + u) / 3)) {
      return false;
    }
    oracle.coordinates[1] = I(-4);
    oracle.coordinates[1].join_assign(-2);
    if (!linearize(expression, oracle, store, out) ||
        !encloses(out, {{1, -3, 0}}, binary32(mpq_class(-1, 3)))) {
      return false;
    }
    for (bool open : {false, true}) {
      I divisor;
      if (open) {
        divisor.build(i_constraint(GREATER_THAN, 0),
                      i_constraint(LESS_OR_EQUAL, 2));
      } else {
        divisor = I(-1);
        divisor.join_assign(1);
      }
      oracle.coordinates[1] = divisor;
      const unsigned before = oracle.calls[3];
      if (linearize(expression, oracle, store, out) ||
          oracle.calls[3] != before + 1) {
        return false;
      }
    }
    oracle.coordinates[1] = I(UNIVERSE);
    if (linearize(expression, oracle, store, out)) {
      return false;
    }
    I halfline;
    halfline.build(i_constraint(GREATER_OR_EQUAL, 1));
    oracle.coordinates[1] = halfline;
    if (!linearize(expression, oracle, store, out) ||
        !encloses(out, {{1, 4, 0}}, mpq_class(1, 4))) {
      return false;
    }
    halfline.build(i_constraint(LESS_OR_EQUAL, -1));
    oracle.coordinates[1] = halfline;
    if (!linearize(expression, oracle, store, out) ||
        !encloses(out, {{1, -4, 0}}, mpq_class(-1, 4))) {
      return false;
    }
    oracle.refused_coordinates = {1};
    if (linearize(expression, oracle, store, out)) {
      return false;
    }
    oracle.refused_coordinates.clear();
    oracle.coordinates[1] = I(2);
    for (unsigned failed : {0U, 1U}) {
      oracle.refused_associations = {failed};
      if (linearize(expression, oracle, store, out)) {
        return false;
      }
    }
    oracle.refused_associations.clear();
    return linearize(expression, oracle, store, out) &&
           encloses(out, {{1, 2, 0}}, mpq_class(1, 2));
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000998 Checks exact widening/safe constants,
     nonrepresentable integer casts and explicit oracle refusal. */
  static bool
  casts() {
    Oracle oracle;
    Store store;
    F out;
    const Constant zero(wide, Rational_Interval(0)),
      one(wide, Rational_Interval(1)), three(single, Rational_Interval(3));
    for (const Constant* c : {&zero, &one}) {
      const Cast cast(single, c);
      if (!cast_linearize(cast, oracle, store, out) ||
          out != F(I(c->value.lower()))) {
        return false;
      }
    }
    const Cast widening(wide, &three);
    if (!linearize(widening, oracle, store, out) || out != F(I(3))) {
      return false;
    }
    oracle.refuse_constant = true;
    if (linearize(widening, oracle, store, out)) {
      return false;
    }
    oracle.refuse_constant = false;
    const Constant exact_wide(wide,
                              Rational_Interval(mpq_class(1 + pow2(-24))));
    const Cast narrowing(single, &exact_wide);
    if (!linearize(narrowing, oracle, store, out) ||
        !encloses(out, {{0, 0, 0}}, 1)) {
      return false;
    }
    const mpq_class relative_value = 3 + pow2(-25);
    const Constant relative_sample(wide, Rational_Interval(relative_value));
    const Cast relative_cast(single, &relative_sample);
    const mpq_class u = pow2(-23);
    if (!linearize(relative_cast, oracle, store, out) ||
        !contains(out.inhomogeneous_term(), relative_value * (1 - u)) ||
        !contains(out.inhomogeneous_term(), relative_value * (1 + u))) {
      return false;
    }
    const mpq_class tiny = pow2(-149);
    const mpq_class absolute_value = 3 * pow2(-150);
    const Constant absolute_sample(wide, Rational_Interval(absolute_value));
    const Cast absolute_cast(single, &absolute_sample);
    if (!linearize(absolute_cast, oracle, store, out) ||
        !contains(out.inhomogeneous_term(), absolute_value * (1 - u) - tiny) ||
        !contains(out.inhomogeneous_term(), absolute_value * (1 + u) + tiny)) {
      return false;
    }
    const auto integer_type = Concrete_Expression_Type::bounded_integer(
      BITS_128, UNSIGNED, OVERFLOW_IMPOSSIBLE);
    for (long value : {0L, 1L}) {
      const Integer safe(integer_type, mpz_class(value));
      const Cast safe_cast(single, &safe);
      if (!linearize(safe_cast, oracle, store, out) || out != F(I(value))) {
        return false;
      }
    }
    const Integer integer(integer_type, mpz_class(16777217));
    const Cast integer_cast(single, &integer);
    if (!linearize(integer_cast, oracle, store, out) ||
        !encloses(out, {{0, 0, 0}}, mpq_class(16777216))) {
      return false;
    }
    oracle.refuse_integer = true;
    if (linearize(integer_cast, oracle, store, out)) {
      return false;
    }
    oracle.refuse_integer = false;
    const Cast integer_widening(wide, &integer);
    return linearize(integer_widening, oracle, store, out) &&
           contains(out.inhomogeneous_term(), mpq_class(integer.value));
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000999 Checks symbolic substitution and
     multiple-reference hulls, every required coordinate refusal and
     independent copied outputs. */
  static bool
  references() {
    Oracle oracle;
    Store store;
    F out;
    Reference reference(single, {2});
    if (!linearize(reference, oracle, store, out) ||
        out.space_dimension() != 3 || out.coefficient(Variable(2)) != 1 ||
        oracle.calls[0] != 0) {
      return false;
    }
    store.emplace(2, F{Variable(0)});
    store.at(2) *= I(2);
    store.at(2) += I(3);
    const Store before = store;
    if (!linearize(reference, oracle, store, out) || out != store.at(2)) {
      return false;
    }
    out += I(5);
    if (store != before) {
      return false;
    }
    store.at(2) = F{I(UNIVERSE)};
    if (linearize(reference, oracle, store, out)) {
      return false;
    }
    store = before;
    reference.dimensions = {};
    if (linearize(reference, oracle, store, out)) {
      return false;
    }
    reference.dimensions = {0, 1, 2};
    oracle.coordinates = {{0, I(-3)}, {1, I(2)}, {2, I(9)}};
    if (!linearize(reference, oracle, store, out) ||
        out.space_dimension() != 0 ||
        out.inhomogeneous_term().lower() != -3 ||
        out.inhomogeneous_term().upper() != 9) {
      return false;
    }
    for (unsigned failed : {0U, 1U, 2U}) {
      oracle.refused_coordinates = {failed};
      if (linearize(reference, oracle, store, out)) {
        return false;
      }
    }
    oracle.refused_coordinates.clear();
    oracle.refuse_association = true;
    if (linearize(reference, oracle, store, out)) {
      return false;
    }
    oracle.refuse_association = false;
    return linearize(reference, oracle, store, out) && store == before;
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000994
      @verifies PPL-SPEC-000995
      @verifies PPL-SPEC-000996
      @verifies PPL-SPEC-000997 Checks finite native inputs whose operation
     cannot yield a bounded output form. */
  static bool
  finite_overflow_refuses() {
    Oracle oracle;
    const Store store;
    F out;
    const auto type = Concrete_Expression_Type::floating_point(
      Float<Number>::Binary::floating_point_format);
    const mpq_class maximum = exact(std::numeric_limits<Number>::max());
    const mpq_class minimum =
      exact(std::numeric_limits<Number>::denorm_min());
    const Constant large(type, Rational_Interval(maximum)),
      negative(type, Rational_Interval(mpq_class(-maximum))),
      tiny(type, Rational_Interval(minimum));
    for (auto operation :
         {Binary::ADD, Binary::SUB, Binary::MUL, Binary::DIV}) {
      const Base* right =
        operation == Binary::SUB   ? static_cast<const Base*>(&negative)
        : operation == Binary::DIV ? static_cast<const Base*>(&tiny)
                                   : static_cast<const Base*>(&large);
      const Binary expression(type, operation, &large, right);
      if (linearize(expression, oracle, store, out)) {
        return false;
      }
    }
    return store.empty();
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000994
      @verifies PPL-SPEC-000995 */
  static bool
  store_alias_images(bool subtract) {
    const Reference first(single, {0}), second(single, {1});
    const Constant three(single, Rational_Interval(3));
    const auto op = subtract ? Binary::SUB : Binary::ADD;
    const Binary left(single, op, &first, &three);
    const Binary right(single, op, &three, &first);
    const Binary both(single, op, &first, &first);
    const Binary paired(single, op, &first, &second);
    const Binary inner_left(single, Binary::ADD, &three, &first);
    const Binary nested_left(single, op, &inner_left, &first);
    const Binary inner_right(single, Binary::SUB, &second, &three);
    const Binary nested_right(single, op, &first, &inner_right);
    const std::array<const Binary*, 6> expressions = {
      &left, &right, &both, &paired, &nested_left, &nested_right};
    F first_value{Variable(2)};
    first_value *= I(2);
    first_value += I(3);
    F second_value{Variable(2)};
    second_value.negate();
    second_value += I(5);
    const Store entry = {{0, first_value}, {1, second_value}, {3, F(I(11))}};
    for (unsigned scenario = 0; scenario != expressions.size(); ++scenario) {
      for (bool direct : {false, true}) {
        Oracle oracle;
        oracle.coordinates = {
          {0, I(-1)}, {1, I(mpq_class(7, 2))}, {2, I(-2)}, {3, I(11)}};
        oracle.coordinates[0].join_assign(6);
        oracle.coordinates[1].join_assign(7);
        oracle.coordinates[2].join_assign(mpq_class(3, 2));
        const auto evaluate = [&](const Store& store, F& out) {
          return direct
                   ? (subtract ? sub_linearize(*expressions[scenario], oracle,
                                               store, out)
                               : add_linearize(*expressions[scenario], oracle,
                                               store, out))
                   : linearize(*expressions[scenario], oracle, store, out);
        };
        const auto matches = [&](const F& out) {
          if (!out.OK() || out.space_dimension() != 3) {
            return false;
          }
          for (const mpq_class& z :
               {mpq_class(-2), mpq_class(1), mpq_class(3, 2)}) {
            const mpq_class a = 2 * z + 3, b = 5 - z;
            mpq_class l, r;
            switch (scenario) {
            case 0:
              l = a;
              r = 3;
              break;
            case 1:
              l = 3;
              r = a;
              break;
            case 2:
              l = a;
              r = a;
              break;
            case 3:
              l = a;
              r = b;
              break;
            case 4:
              l = binary32(3 + a);
              r = a;
              break;
            default:
              l = a;
              r = binary32(b - 3);
              break;
            }
            const mpq_class value =
              subtract ? mpq_class(l - r) : mpq_class(l + r);
            if (!encloses(out, {{a, b, z}}, binary32(value))) {
              return false;
            }
          }
          return true;
        };
        Store distinct_store(entry);
        F distinct{Variable(6)};
        distinct += I(19);
        if (!evaluate(distinct_store, distinct) || !matches(distinct) ||
            distinct_store != entry) {
          return false;
        }
        Store aliased_store(entry);
        const dimension_type output = scenario == 3 ? 1 : 0;
        if (!evaluate(aliased_store, aliased_store.at(output)) ||
            !matches(aliased_store.at(output)) ||
            aliased_store.size() != entry.size()) {
          return false;
        }
        for (const auto& binding : entry) {
          if (binding.first != output &&
              aliased_store.at(binding.first) != binding.second) {
            return false;
          }
        }
      }
    }
    return first.dimensions == std::set<dimension_type>{0} &&
           second.dimensions == std::set<dimension_type>{1} &&
           three.value == Rational_Interval(3);
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000994
      @verifies PPL-SPEC-000995 */
  static bool
  store_alias_refusal_and_callback_order() {
    class Recording_Oracle final : public FP_Oracle<Target, I> {
    public:
      mutable std::array<unsigned, 2> order{};
      mutable unsigned used = 0;
      unsigned refused = 0;
      bool throwing = false;

      bool
      accept(unsigned id) const {
        if (used < order.size()) {
          order[used] = id;
        }
        ++used;
        if (id == refused && throwing) {
          throw std::runtime_error("aliased expression callback");
        }
        return id != refused;
      }

      bool
      get_interval(dimension_type, I&) const override {
        return false;
      }

      bool
      get_integer_expr_value(const Base&, I&) const override {
        return false;
      }

      bool
      get_fp_constant_value(const Constant&, I& out) const override {
        if (!accept(1)) {
          return false;
        }
        out = I(3);
        return true;
      }

      bool
      get_associated_dimensions(
        const Reference& x, std::set<dimension_type>& out) const override {
        if (!accept(2)) {
          return false;
        }
        out = x.dimensions;
        return true;
      }
    };

    const Constant three(single, Rational_Interval(3));
    const Reference seven(single, {0});
    const Store entry = {{0, F(I(7))}, {1, F(I(13))}};
    for (bool subtract : {false, true}) {
      for (bool direct : {false, true}) {
        for (unsigned refused : {1U, 2U}) {
          for (bool throwing : {false, true}) {
            Recording_Oracle oracle;
            oracle.refused = refused;
            oracle.throwing = throwing;
            const Binary expression(
              single, subtract ? Binary::SUB : Binary::ADD, &three, &seven);
            const auto evaluate = [&](Store& store) {
              return direct
                       ? (subtract ? sub_linearize(expression, oracle, store,
                                                   store.at(0))
                                   : add_linearize(expression, oracle, store,
                                                   store.at(0)))
                       : linearize(expression, oracle, store, store.at(0));
            };
            Store store(entry);
            bool success = false, caught = false;
            try {
              success = evaluate(store);
            } catch (const std::runtime_error&) {
              caught = true;
            }
            if (success || caught != throwing || oracle.used != refused ||
                oracle.order[0] != 1 ||
                (refused == 2 && oracle.order[1] != 2) ||
                store.size() != entry.size() || store.at(1) != entry.at(1)) {
              return false;
            }
            // The failed output need not preserve its value. Replace the
            // store completely before reuse, then require the successful
            // enclosure.
            store = entry;
            oracle.refused = 0;
            oracle.throwing = false;
            oracle.used = 0;
            if (!evaluate(store) || oracle.used != 2 ||
                oracle.order[0] != 1 || oracle.order[1] != 2 ||
                store.at(1) != entry.at(1) ||
                !encloses(store.at(0), {{7, 13, 0}}, subtract ? -4 : 10)) {
              return false;
            }
          }
        }
      }
    }
    return true;
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000994
      @verifies PPL-SPEC-000995 */
  static bool
  store_alias_parent_contexts() {
    const Constant three(single, Rational_Interval(3)),
      two(single, Rational_Interval(2));
    const Reference seven(single, {0});
    const Binary sum(single, Binary::ADD, &three, &seven);
    const Binary difference(single, Binary::SUB, &three, &seven);
    const Binary product(single, Binary::MUL, &sum, &two);
    const Binary quotient(single, Binary::DIV, &difference, &two);
    const Cast cast(wide, &sum);
    const Unary opposite(single, Unary::UMINUS, &difference);
    const std::array<const Base*, 4> expressions = {&product, &quotient,
                                                    &cast, &opposite};
    const std::array<int, 4> expected = {20, -2, 10, 4};
    const Store entry = {{0, F(I(7))}, {1, F(I(13))}};
    for (unsigned scenario = 0; scenario != expressions.size(); ++scenario) {
      for (bool alias : {false, true}) {
        Oracle oracle;
        oracle.coordinates = {{0, I(7)}, {1, I(13)}};
        Store store(entry);
        F distinct(I(19));
        F& output = alias ? store.at(0) : distinct;
        if (!linearize(*expressions[scenario], oracle, store, output) ||
            !output.OK() || output.space_dimension() != 0 ||
            !encloses(output, {{7, 13, 0}}, expected[scenario]) ||
            store.at(1) != entry.at(1) || (!alias && store != entry)) {
          return false;
        }
      }
    }
    return true;
  }

  /* @verifies PPL-SPEC-000991
     @verifies PPL-SPEC-000994
     @verifies PPL-SPEC-000995
     @verifies PPL-SPEC-000996
     @verifies PPL-SPEC-000997
     @verifies PPL-SPEC-000998 */
  static I
  unbounded_interval(unsigned kind) {
    I value(UNIVERSE);
    if (kind == 1) {
      value.build(i_constraint(GREATER_OR_EQUAL, 2));
    } else if (kind == 2) {
      value.build(i_constraint(LESS_OR_EQUAL, -2));
    }
    return value;
  }

  /* @verifies PPL-SPEC-000991
     @verifies PPL-SPEC-000994
     @verifies PPL-SPEC-000995
     @verifies PPL-SPEC-000996
     @verifies PPL-SPEC-000997
     @verifies PPL-SPEC-000998 */
  static Rational_Interval
  unbounded_literal(unsigned kind) {
    Rational_Interval value(UNIVERSE);
    if (kind == 1) {
      value.build(i_constraint(GREATER_OR_EQUAL, 2));
    } else if (kind == 2) {
      value.build(i_constraint(LESS_OR_EQUAL, -2));
    }
    return value;
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000994
      @verifies PPL-SPEC-000995
      @verifies PPL-SPEC-000997
      @verifies PPL-SPEC-000998 */
  static bool
  unbounded_rounded_parent_refusals() {
    const Reference three(single, {0});
    const Store entry = {{0, F(I(3))}, {1, F(I(13))}};
    for (unsigned kind = 0; kind != 3; ++kind) {
      for (unsigned operation = 0; operation != 4; ++operation) {
        for (unsigned side = 0; side != (operation < 2 ? 2U : 1U); ++side) {
          for (bool direct : {false, true}) {
            for (bool alias : {false, true}) {
              Constant bad(operation == 3 ? wide : single,
                           unbounded_literal(kind));
              const Rational_Interval literal(bad.value);
              const auto code = operation == 0   ? Binary::ADD
                                : operation == 1 ? Binary::SUB
                                                 : Binary::DIV;
              const Binary binary(
                single, code,
                side == 0 ? static_cast<const Base*>(&bad) : &three,
                side == 0 ? static_cast<const Base*>(&three) : &bad);
              const Cast cast(single, &bad);
              Oracle oracle;
              oracle.special_constant = &bad;
              oracle.special_value = unbounded_interval(kind);
              Store store(entry);
              F separate{Variable(5)};
              separate += I(19);
              const auto evaluate = [&]() {
                F& output = alias ? store.at(0) : separate;
                if (!direct) {
                  return operation == 3
                           ? linearize(cast, oracle, store, output)
                           : linearize(binary, oracle, store, output);
                }
                switch (operation) {
                case 0:
                  return add_linearize(binary, oracle, store, output);
                case 1:
                  return sub_linearize(binary, oracle, store, output);
                case 2:
                  return div_linearize(binary, oracle, store, output);
                default:
                  return cast_linearize(cast, oracle, store, output);
                }
              };
              // Closed constant rays and universe are already closed under
              // the destination rounding; the arithmetic parents need error.
              const bool error_free_cast = operation == 3;
              if (evaluate() != error_free_cast || bad.value != literal ||
                  store.at(1) != entry.at(1) || (!alias && store != entry)) {
                return false;
              }
              // Replace the failed output before retry; it need not roll
              // back.
              store = entry;
              separate = F(I(19));
              bad.value = Rational_Interval(6);
              oracle.special_value = I(6);
              if (!evaluate() || store.at(1) != entry.at(1) ||
                  (!alias && store != entry)) {
                return false;
              }
              const int expected = operation == 0   ? 9
                                   : operation == 1 ? (side == 0 ? 3 : -3)
                                   : operation == 2 ? 2
                                                    : 6;
              if (!encloses(alias ? store.at(0) : separate, {{3, 13, 0}},
                            expected)) {
                return false;
              }
            }
          }
        }
      }
    }
    return true;
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000996 */
  static bool
  zero_times_unbounded_values() {
    const Store entry = {{0, F(I(7))}, {1, F(I(13))}};
    for (unsigned kind = 0; kind != 3; ++kind) {
      for (int scalar : {-2, 0, 3}) {
        for (bool reverse : {false, true}) {
          for (bool direct : {false, true}) {
            for (bool alias : {false, true}) {
              const Constant bad(single, unbounded_literal(kind));
              const Constant finite(single, Rational_Interval(scalar));
              const Binary product(single, Binary::MUL,
                                   reverse ? &bad : &finite,
                                   reverse ? &finite : &bad);
              Oracle oracle;
              oracle.special_constant = &bad;
              oracle.special_value = unbounded_interval(kind);
              Store store(entry);
              F separate{Variable(5)};
              const auto evaluate = [&]() {
                F& output = alias ? store.at(0) : separate;
                return direct ? mul_linearize(product, oracle, store, output)
                              : linearize(product, oracle, store, output);
              };
              const bool succeeded = evaluate();
              if (succeeded != (scalar == 0) || store.at(1) != entry.at(1) ||
                  (!alias && store != entry) ||
                  bad.value != unbounded_literal(kind) ||
                  finite.value != Rational_Interval(scalar)) {
                return false;
              }
              if (succeeded) {
                const F& output = alias ? store.at(0) : separate;
                if (!output.OK() || output.space_dimension() != 0 ||
                    !absolute_error_present(output) ||
                    !encloses(output, {{0, 0, 0}}, 0)) {
                  return false;
                }
              }
            }
          }
        }
      }
    }
    // Bounded coefficients over an unbounded coordinate remain admissible;
    // this is the ordinary symbolic path, not an unbounded stored form.
    const Reference symbolic(single, {2});
    const Constant zero(single, Rational_Interval(0));
    for (unsigned kind = 0; kind != 3; ++kind) {
      for (bool reverse : {false, true}) {
        for (bool direct : {false, true}) {
          Oracle oracle;
          oracle.coordinates = {
            {0, I(13)}, {1, I(1)}, {2, unbounded_interval(kind)}};
          Store store = {{2, F(Variable(2))}, {0, F(I(13))}};
          const Store saved(store);
          const Binary product(
            single, Binary::MUL,
            reverse ? static_cast<const Base*>(&symbolic) : &zero,
            reverse ? static_cast<const Base*>(&zero) : &symbolic);
          F& output = store.at(2);
          if (!(direct ? mul_linearize(product, oracle, store, output)
                       : linearize(product, oracle, store, output)) ||
              !output.OK() || output.space_dimension() != 3 ||
              !absolute_error_present(output) || store.at(0) != saved.at(0)) {
            return false;
          }
          for (unsigned i = 0; i != 3; ++i) {
            if (output.coefficient(Variable(i)) != 0) {
              return false;
            }
          }
        }
      }
    }
    return true;
  }

  /*! @verifies PPL-SPEC-000991
      @verifies PPL-SPEC-000997
      @verifies PPL-SPEC-000998 */
  static bool
  unbounded_divisors_and_no_error_casts() {
    const Constant one(single, Rational_Interval(1));
    const Store store;
    for (unsigned kind : {1U, 2U}) {
      const Constant ray(single, unbounded_literal(kind));
      Oracle oracle;
      oracle.special_constant = &ray;
      oracle.special_value = unbounded_interval(kind);
      const Binary quotient(single, Binary::DIV, &one, &ray);
      for (bool direct : {false, true}) {
        F output;
        if (!(direct ? div_linearize(quotient, oracle, store, output)
                     : linearize(quotient, oracle, store, output))) {
          return false;
        }
        for (int denominator : {2, 4, 16}) {
          if (!encloses(output, {{0, 0, 0}},
                        mpq_class(kind == 1 ? 1 : -1, denominator))) {
            return false;
          }
        }
      }
    }
    for (unsigned kind = 0; kind != 3; ++kind) {
      const Constant bad(single, unbounded_literal(kind));
      Oracle oracle;
      oracle.special_constant = &bad;
      oracle.special_value = unbounded_interval(kind);
      const I saved(oracle.special_value);
      for (const auto type : {single, wide}) {
        const Cast cast(type, &bad);
        for (bool direct : {false, true}) {
          F output;
          if (!(direct ? cast_linearize(cast, oracle, store, output)
                       : linearize(cast, oracle, store, output)) ||
              output.space_dimension() != 0 ||
              output.inhomogeneous_term() != saved ||
              bad.value != unbounded_literal(kind)) {
            return false;
          }
        }
      }
    }
    return true;
  }

  /* @verifies PPL-SPEC-000991
     @verifies PPL-SPEC-000992
     @verifies PPL-SPEC-000993
     @verifies PPL-SPEC-000994
     @verifies PPL-SPEC-000995
     @verifies PPL-SPEC-000996
     @verifies PPL-SPEC-000997
     @verifies PPL-SPEC-000998
     @verifies PPL-SPEC-000999 */
  static bool
  run() {
    struct Test {
      const char* name;
      bool (*run)();
    };

    const Test tests[] = {
      {"constants", constants},
      {"unary", unary_and_unsupported},
      {"sum/difference", sums_and_differences},
      {"multiplication", multiplication},
      {"division", division},
      {"casts", casts},
      {"references", references},
      {"overflow", finite_overflow_refuses},
      {"aliased sums",
       []() {
         return store_alias_images(false);
       }},
      {"aliased differences",
       []() {
         return store_alias_images(true);
       }},
      {"aliased refusals", store_alias_refusal_and_callback_order},
      {"aliased parent contexts", store_alias_parent_contexts},
      {"unbounded rounded parents", unbounded_rounded_parent_refusals},
      {"zero times unbounded", zero_times_unbounded_values},
      {"unbounded divisors/casts", unbounded_divisors_and_no_error_casts}};
    for (const auto& test : tests) {
      if (!test.run()) {
        std::cerr << test.name << " failed for " << sizeof(Number)
                  << "-byte boundary\n";
        return false;
      }
    }
    return true;
  }
};
#endif
} // namespace

/*!
  \brief Run the expressionlinearizationspec1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000992
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
int
main() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Init lifetime;
  bool passed = rounding_oracle_controls();
#if PPL_SUPPORTED_FLOAT
  passed = passed && Model<float>::run();
#endif
#if PPL_SUPPORTED_DOUBLE
  passed = passed && Model<double>::run();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  passed = passed && Model<long double>::run();
#endif
  if (!passed) {
    std::cerr << "Expression linearization contract failed.\n";
  }
  return passed ? 0 : 1;
#else
  std::cout
    << "Native floating-point expression linearization unavailable.\n";
  return 77;
#endif
}
