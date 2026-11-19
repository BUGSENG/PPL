/* Public affine linear-expression contracts.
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

#include "checked_test_conversions.hh"
#include "ppl_test.hh"
#include "throw_on_allocation.hh"
#include <ranges>
#include <algorithm>
#include <array>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000076
  @verifies PPL-SPEC-000077
  @verifies PPL-SPEC-000078
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-000080
  @verifies PPL-SPEC-000081
  @verifies PPL-SPEC-000082
  @verifies PPL-SPEC-000083
  @verifies PPL-SPEC-000084
  @verifies PPL-SPEC-000085
*/
using Terms = std::vector<int>;
/* @verifies PPL-SPEC-000071
   @verifies PPL-SPEC-000072
   @verifies PPL-SPEC-000073
   @verifies PPL-SPEC-000074
   @verifies PPL-SPEC-000075
   @verifies PPL-SPEC-000076
   @verifies PPL-SPEC-000077
   @verifies PPL-SPEC-000078
   @verifies PPL-SPEC-000079
   @verifies PPL-SPEC-000080
   @verifies PPL-SPEC-000081
   @verifies PPL-SPEC-000082
   @verifies PPL-SPEC-000083
   @verifies PPL-SPEC-000084
   @verifies PPL-SPEC-000085 */
const Representation representations[] = {DENSE, SPARSE};

/*!
  @verifies PPL-SPEC-000076
  @verifies PPL-SPEC-000077
  @verifies PPL-SPEC-000078
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-000080
  @verifies PPL-SPEC-000081
  @verifies PPL-SPEC-000082
  @verifies PPL-SPEC-000083
  @verifies PPL-SPEC-000084
  @verifies PPL-SPEC-000085
*/
mpz_class
integer_value(Coefficient_traits::const_reference value) {
#ifdef PPL_GMP_INTEGERS
  return value;
#else
  return mpz_class(std::to_string(value.raw_value()));
#endif
}

/*!
  @verifies PPL-SPEC-000076
  @verifies PPL-SPEC-000077
  @verifies PPL-SPEC-000078
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-000080
  @verifies PPL-SPEC-000081
  @verifies PPL-SPEC-000082
  @verifies PPL-SPEC-000083
  @verifies PPL-SPEC-000084
  @verifies PPL-SPEC-000085
*/
Linear_Expression
expression(const Terms& terms, Representation representation) {
  Linear_Expression result(representation);
  result.set_space_dimension(terms.size() - 1);
  result.set_inhomogeneous_term(Coefficient(terms[0]));
  for (dimension_type i = 1; i < terms.size(); ++i) {
    result.set_coefficient(Variable(i - 1), Coefficient(terms[i]));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000076
  @verifies PPL-SPEC-000077
  @verifies PPL-SPEC-000078
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-000080
  @verifies PPL-SPEC-000081
  @verifies PPL-SPEC-000082
  @verifies PPL-SPEC-000083
  @verifies PPL-SPEC-000084
  @verifies PPL-SPEC-000085
*/
mpq_class
valuation(dimension_type coordinate, unsigned point) {
  // Deliberately rational and coordinate-sensitive; no PPL arithmetic.
  mpq_class value(int((point + 3 * coordinate) % 9) - 4,
                  1 + int((point + coordinate) % 3));
  value.canonicalize();
  return value;
}

/*!
  @verifies PPL-SPEC-000076
  @verifies PPL-SPEC-000077
  @verifies PPL-SPEC-000078
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-000080
  @verifies PPL-SPEC-000081
  @verifies PPL-SPEC-000082
  @verifies PPL-SPEC-000083
  @verifies PPL-SPEC-000084
  @verifies PPL-SPEC-000085
*/
bool
matches(const Linear_Expression& actual, const Terms& expected) {
  if (actual.space_dimension() + 1 != expected.size() || !actual.OK() ||
      integer_value(actual.inhomogeneous_term()) != expected[0]) {
    return false;
  }
  for (dimension_type i = 1; i < expected.size(); ++i) {
    if (integer_value(actual.coefficient(Variable(i - 1))) != expected[i]) {
      return false;
    }
  }
  for (unsigned point = 0; point < 18; ++point) {
    mpq_class observed(integer_value(actual.inhomogeneous_term()));
    mpq_class wanted(expected[0]);
    for (dimension_type i = 1; i < expected.size(); ++i) {
      const mpq_class x = valuation(i - 1, point);
      observed +=
        mpq_class(integer_value(actual.coefficient(Variable(i - 1)))) * x;
      wanted += mpq_class(expected[i]) * x;
    }
    if (observed != wanted) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000077
  @verifies PPL-SPEC-000078
  @verifies PPL-SPEC-000079
*/
Terms
combine(const Terms& left, int left_factor, const Terms& right,
        int right_factor) {
  Terms result(std::max(left.size(), right.size()), 0);
  for (std::size_t i = 0; i < result.size(); ++i) {
    result[i] = (i < left.size() ? left[i] * left_factor : 0) +
                (i < right.size() ? right[i] * right_factor : 0);
  }
  return result;
}

/*! @verifies PPL-SPEC-000071 Checks affine meaning, shared zero and storage
   choices.
    @verifies PPL-SPEC-000072 Checks constructors and dimensioned independent
   copies.
    @verifies PPL-SPEC-000075 Checks dimension retention, extension and
   truncation. */
bool
construction_and_dimensions() {
  static_assert(Linear_Expression::default_representation == SPARSE);
  if (!matches(Linear_Expression::zero(), Terms{0})) {
    return false;
  }
  for (Representation representation : representations) {
    if (!matches(Linear_Expression(representation), Terms{0}) ||
        !matches(Linear_Expression(Coefficient(-7), representation),
                 Terms{-7}) ||
        !matches(Linear_Expression(Variable(3), representation),
                 Terms{0, 0, 0, 0, 1})) {
      return false;
    }
    const Terms terms{-4, 2, 0, -3, 0, 0};
    Linear_Expression original = expression(terms, representation);
    Linear_Expression copied(original);
    if (copied.representation() != representation ||
        !matches(copied, terms)) {
      return false;
    }
    for (Representation other : representations) {
      Linear_Expression changed(original, other);
      Linear_Expression shrunk(original, dimension_type(2), other);
      Linear_Expression extended(original, dimension_type(7), other);
      if (changed.representation() != other || !matches(changed, terms) ||
          !matches(shrunk, Terms{-4, 2, 0}) ||
          !matches(extended, Terms{-4, 2, 0, -3, 0, 0, 0, 0})) {
        return false;
      }
    }
    Linear_Expression same(original, dimension_type(5));
    Linear_Expression truncated(original, dimension_type(0));
    if (same.representation() != representation || !matches(same, terms) ||
        !matches(truncated, Terms{-4})) {
      return false;
    }
    original.set_space_dimension(5);
    if (!matches(original, terms)) {
      return false;
    }
    original.set_space_dimension(2);
    original.set_space_dimension(6);
    if (original.representation() != representation ||
        !matches(original, Terms{-4, 2, 0, 0, 0, 0, 0}) ||
        !matches(copied, terms)) {
      return false;
    }
    original.set_space_dimension(0);
    if (!matches(original, Terms{-4})) {
      return false;
    }
    try {
      Linear_Expression rejected(
        Variable(Linear_Expression::max_space_dimension()), representation);
      return false;
    } catch (const std::length_error&) {
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000073 Checks assignment, rvalue copies, ownership and
   swaps.
    @verifies PPL-SPEC-000074 Checks dense/sparse conversion preserves affine
   values. */
bool
copy_assignment_conversion_and_swap() {
  const Terms a{3, -2, 0, 4, 0}, b{-5, 0, 1};
  for (Representation first_representation : representations) {
    for (Representation second_representation : representations) {
      Linear_Expression first = expression(a, first_representation);
      Linear_Expression second = expression(b, second_representation);
      if (&(second = first) != &second || !matches(second, a) ||
          second.representation() != first_representation ||
          !matches(first, a)) {
        return false;
      }
      Linear_Expression& alias = second;
      if (&(second = alias) != &second || !matches(second, a)) {
        return false;
      }
      Linear_Expression from_rvalue(std::move(first));
      if (!matches(from_rvalue, a) || !matches(first, a) ||
          &(second = std::move(first)) != &second || !matches(first, a)) {
        return false;
      }
      first.set_coefficient(Variable(0), Coefficient(7));
      if (!matches(second, a) || !matches(from_rvalue, a)) {
        return false;
      }
      first = expression(a, first_representation);
      second = expression(b, second_representation);
      first.m_swap(second);
      if (!matches(first, b) || !matches(second, a) ||
          first.representation() != second_representation ||
          second.representation() != first_representation) {
        return false;
      }
      swap(first, second);
      first.m_swap(first);
      swap(second, second);
      if (!matches(first, a) || !matches(second, b)) {
        return false;
      }
      for (Representation target : representations) {
        first.set_representation(target);
        first.set_representation(target);
        if (first.representation() != target || !matches(first, a)) {
          return false;
        }
      }
      std::unique_ptr<Linear_Expression> surviving;
      {
        const Linear_Expression owner = expression(a, first_representation);
        surviving.reset(new Linear_Expression(owner));
      }
      if (!matches(*surviving, a)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000076 Checks coefficient replacement and exact zero
 * predicates. */
bool
coefficient_access_and_zero_predicates() {
  for (Representation representation : representations) {
    Linear_Expression e = expression(Terms{5, 0, -3, 0, 0}, representation);
    if (e.coefficient(Variable(9)) != 0 || e.is_zero() ||
        e.all_homogeneous_terms_are_zero()) {
      return false;
    }
    Variables_Set selected;
    if (!e.all_zeroes(selected)) {
      return false;
    }
    selected.insert(Variable(0));
    selected.insert(Variable(3));
    if (!e.all_zeroes(selected)) {
      return false;
    }
    selected.insert(Variable(1));
    if (e.all_zeroes(selected)) {
      return false;
    }
    const Coefficient borrowed_copy(e.coefficient(Variable(1)));
    e.set_coefficient(Variable(1), Coefficient(0));
    if (borrowed_copy != -3 || !e.all_homogeneous_terms_are_zero() ||
        e.is_zero() || !matches(e, Terms{5, 0, 0, 0, 0})) {
      return false;
    }
    e.set_inhomogeneous_term(Coefficient(0));
    if (!e.is_zero() || !e.all_zeroes(selected)) {
      return false;
    }
    e.set_coefficient(Variable(3), Coefficient(4));
    e.set_inhomogeneous_term(Coefficient(-2));
    if (!matches(e, Terms{-2, 0, 0, 0, 4}) ||
        e.representation() != representation) {
      return false;
    }
    for (Representation other : representations) {
      const Linear_Expression equal =
        expression(Terms{-2, 0, 0, 0, 4}, other);
      const Linear_Expression scaled =
        expression(Terms{-4, 0, 0, 0, 8}, other);
      const Linear_Expression different =
        expression(Terms{-1, 0, 0, 0, 4}, other);
      const Linear_Expression trailing =
        expression(Terms{-2, 0, 0, 0, 4, 0}, other);
      if (!e.is_equal_to(equal) || !equal.is_equal_to(e) ||
          e.is_equal_to(scaled) || e.is_equal_to(different) ||
          e.is_equal_to(trailing)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000076 Checks setters consume borrowed coefficient
 * entry values. */
bool
borrowed_scalar_setters() {
  for (Representation r : representations) {
    Linear_Expression e = expression(Terms{5, 0, -3, 2, 0}, r);
    e.set_coefficient(Variable(0), e.coefficient(Variable(1)));
    if (!matches(e, Terms{5, -3, -3, 2, 0})) {
      return false;
    }
    e.set_coefficient(Variable(2), e.coefficient(Variable(1)));
    e.set_inhomogeneous_term(e.coefficient(Variable(0)));
    if (!matches(e, Terms{-3, -3, -3, -3, 0})) {
      return false;
    }
    e.set_coefficient(Variable(1), e.inhomogeneous_term());
    e.set_coefficient(Variable(0), e.coefficient(Variable(0)));
    e.set_inhomogeneous_term(e.inhomogeneous_term());
    if (!matches(e, Terms{-3, -3, -3, -3, 0})) {
      return false;
    }
    e.set_coefficient(Variable(2), e.coefficient(Variable(3)));
    e.set_inhomogeneous_term(e.coefficient(Variable(3)));
    if (!matches(e, Terms{0, -3, -3, 0, 0})) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000077 Checks every arithmetic overload using
 * independent affine vectors. */
bool
addition_subtraction_and_negation() {
  const Terms values[] = {{-2, 3, 0, -1, 0}, {4, 0, -2}, {0}, {5}};
  const Variable x(1), y(4);
  const Terms xt{0, 0, 1}, yt{0, 0, 0, 0, 0, 1};
  const Coefficient n(-3);
  for (Representation left_representation : representations) {
    for (Representation right_representation : representations) {
      for (const Terms& a : values) {
        const Linear_Expression e = expression(a, left_representation);
        if (!matches(+e, a) || !matches(-e, combine(a, -1, Terms{0}, 0)) ||
            !matches(e + x, combine(a, 1, xt, 1)) ||
            !matches(x + e, combine(a, 1, xt, 1)) ||
            !matches(e - x, combine(a, 1, xt, -1)) ||
            !matches(x - e, combine(xt, 1, a, -1)) ||
            !matches(e + n, combine(a, 1, Terms{-3}, 1)) ||
            !matches(n + e, combine(a, 1, Terms{-3}, 1)) ||
            !matches(e - n, combine(a, 1, Terms{-3}, -1)) ||
            !matches(n - e, combine(Terms{-3}, 1, a, -1))) {
          return false;
        }
        Linear_Expression update(e);
        if (&(update += x) != &update ||
            !matches(update, combine(a, 1, xt, 1)) ||
            &(update -= x) != &update ||
            !matches(update, combine(a, 1, xt, 0)) ||
            &(update += n) != &update || &(update -= n) != &update ||
            !matches(update, combine(a, 1, xt, 0))) {
          return false;
        }
        neg_assign(update);
        if (!matches(update,
                     combine(combine(a, 1, xt, 0), -1, Terms{0}, 0))) {
          return false;
        }
        for (const Terms& b : values) {
          const Linear_Expression f = expression(b, right_representation);
          if (!matches(e + f, combine(a, 1, b, 1)) ||
              !matches(e - f, combine(a, 1, b, -1))) {
            return false;
          }
          update = e;
          if (&(update += f) != &update ||
              !matches(update, combine(a, 1, b, 1)) ||
              update.representation() != left_representation ||
              !matches(f, b)) {
            return false;
          }
          update = e;
          if (&(update -= f) != &update ||
              !matches(update, combine(a, 1, b, -1))) {
            return false;
          }
        }
        update = e;
        if (&(update += update) != &update ||
            !matches(update, combine(a, 2, Terms{0}, 0))) {
          return false;
        }
        update = e;
        if (&(update -= update) != &update ||
            !matches(update, Terms(a.size(), 0))) {
          return false;
        }
        if (Linear_Expression::max_space_dimension() <
            Variable::max_space_dimension()) {
          const Variable oversized(Linear_Expression::max_space_dimension());
          for (bool add : {false, true}) {
            update = e;
            try {
              if (add) {
                update += oversized;
              } else {
                update -= oversized;
              }
              return false;
            } catch (const std::length_error&) {
            }
            if (!matches(update, a)) {
              return false;
            }
          }
        }
      }
    }
  }
  return matches(x + y, combine(xt, 1, yt, 1)) &&
         matches(y + x, combine(yt, 1, xt, 1)) &&
         matches(x - y, combine(xt, 1, yt, -1)) &&
         matches(y - x, combine(yt, 1, xt, -1));
}

/*! @verifies PPL-SPEC-000078 Checks scaled affine values and independently
 * truncated quotients. */
bool
scaling_and_integral_division() {
  const Terms a{-7, 6, 0, -5, 0};
  for (Representation representation : representations) {
    const Linear_Expression e = expression(a, representation);
    for (int factor : {-3, -1, 0, 1, 2}) {
      const Coefficient n(factor);
      const Terms expected = combine(a, factor, Terms{0}, 0);
      Linear_Expression update(e);
      if (!matches(e * n, expected) || !matches(n * e, expected) ||
          &(update *= n) != &update || !matches(update, expected) ||
          update.representation() != representation || !matches(e, a)) {
        return false;
      }
    }
    for (int divisor : {-3, -1, 1, 2, 3}) {
      Terms expected;
      for (int term : a) {
        mpz_class quotient;
        const mpz_class numerator(term), denominator(divisor);
        mpz_tdiv_q(quotient.get_mpz_t(), numerator.get_mpz_t(),
                   denominator.get_mpz_t());
        expected.push_back(static_cast<int>(quotient.get_si()));
      }
      Linear_Expression update(e);
      if (&(update /= Coefficient(divisor)) != &update ||
          !matches(update, expected) ||
          update.representation() != representation) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000079 Checks scaled accumulation, lax factors and
 * exact elimination. */
bool
scaled_combinations_and_elimination() {
  const Terms a{2, -3, 0, 4}, b{-1, 2, 5};
  for (Representation r : representations) {
    for (Representation s : representations) {
      const Linear_Expression e = expression(a, r), f = expression(b, s);
      for (int c : {-2, -1, 0, 1, 2}) {
        for (int d : {-2, -1, 0, 1, 2}) {
          Linear_Expression update(e);
          update.linear_combine_lax(f, Coefficient(c), Coefficient(d));
          if (!matches(update, combine(a, c, b, d)) ||
              update.representation() != r) {
            return false;
          }
          if (c != 0 && d != 0) {
            update = e;
            update.linear_combine(f, Coefficient(c), Coefficient(d));
            if (!matches(update, combine(a, c, b, d))) {
              return false;
            }
          }
        }
      }
      Linear_Expression update(e);
      add_mul_assign(update, Coefficient(-2), f);
      if (!matches(update, combine(a, 1, b, -2))) {
        return false;
      }
      update = e;
      sub_mul_assign(update, Coefficient(-2), f);
      if (!matches(update, combine(a, 1, b, 2))) {
        return false;
      }
      const Terms v{0, 0, 0, 0, 0, 1};
      update = e;
      if (&add_mul_assign(update, Coefficient(2), Variable(4)) != &update ||
          !matches(update, combine(a, 1, v, 2)) ||
          &sub_mul_assign(update, Coefficient(2), Variable(4)) != &update ||
          !matches(update, combine(a, 1, v, 0))) {
        return false;
      }
      for (int left : {-6, 6}) {
        for (int right : {-4, 4}) {
          const Terms l{2, left, 3, 0}, t{-1, right, 1, 0};
          update = expression(l, r);
          const Linear_Expression other = expression(t, s);
          update.linear_combine(other, Variable(0));
          if (!matches(update, combine(l, right / 2, t, -left / 2)) ||
              !matches(other, t)) {
            return false;
          }
        }
      }
      if (!matches(e, a) || !matches(f, b)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000080 Checks exact normalization scales and sign
 * rules. */
bool
normalization_changes_values_by_its_declared_scale() {
  const Terms inputs[] = {
    {0, 0, 0},        {-6},          {6},          {-6, 0, -4, 8, 0},
    {6, 0, 4, -8, 0}, {3, -2, 0, 5}, {0, 0, 0, -1}};
  for (Representation r : representations) {
    for (const Terms& a : inputs) {
      mpz_class divisor(0);
      for (int term : a) {
        const mpz_class value(term);
        mpz_gcd(divisor.get_mpz_t(), divisor.get_mpz_t(), value.get_mpz_t());
      }
      Terms normalized = a;
      if (divisor != 0) {
        for (int& term : normalized) {
          term /= divisor.get_si();
        }
      }
      Linear_Expression e = expression(a, r);
      e.normalize();
      e.normalize();
      if (!matches(e, normalized) || e.representation() != r) {
        return false;
      }
      Terms sign = a;
      auto leading = std::find_if(sign.begin() + 1, sign.end(), [](int c) {
        return c != 0;
      });
      if (leading != sign.end() && *leading < 0) {
        for (int& term : sign) {
          term = -term;
        }
      }
      e = expression(a, r);
      e.sign_normalize();
      e.sign_normalize();
      if (!matches(e, sign) || e.representation() != r) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000081 Checks nonzero iteration, offsets, lower bounds
 * and owned positions. */
bool
logical_coefficient_iterators() {
  for (Representation r : representations) {
    const Linear_Expression e = expression(Terms{5, 0, -2, 0, 3, 0}, r);
    auto it = e.begin(), end = e.end();
    if (it == end || it.variable().id() != 1 || it.index() != 2 ||
        *it != -2) {
      return false;
    }
    auto copied(it);
    Linear_Expression::const_iterator assigned;
    assigned = it;
    if (&++it != &it || it.variable().id() != 3 || *it != 3 ||
        copied.variable().id() != 1 || assigned != copied) {
      return false;
    }
    auto last(end);
    if (&--last != &last || last != it || &--last != &last ||
        last != copied) {
      return false;
    }
    copied.m_swap(it);
    if (copied.variable().id() != 3 || it.variable().id() != 1) {
      return false;
    }
    ++copied;
    if (copied != end) {
      return false;
    }
    for (dimension_type i = 0; i <= 5; ++i) {
      const auto lower = e.lower_bound(Variable(i));
      if (i <= 1   ? lower == end || lower.variable().id() != 1
          : i <= 3 ? lower == end || lower.variable().id() != 3
                   : lower != end) {
        return false;
      }
    }
    for (const Terms& zero : {Terms{0}, Terms{4}, Terms{0, 0, 0, 0}}) {
      const Linear_Expression empty = expression(zero, r);
      if (empty.begin() != empty.end()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000082 Checks independent coefficient permutations,
 * erasure and insertion. */
bool
coordinate_transformations() {
  const Terms a{5, -1, 0, 2, -3, 0};
  for (Representation r : representations) {
    Linear_Expression e = expression(a, r);
    e.swap_space_dimensions(Variable(0), Variable(3));
    if (!matches(e, Terms{5, -3, 0, 2, -1, 0})) {
      return false;
    }
    e.swap_space_dimensions(Variable(2), Variable(2));
    e = expression(a, r);
    e.permute_space_dimensions({Variable(0), Variable(2), Variable(3)});
    if (!matches(e, Terms{5, -3, 0, -1, 2, 0})) {
      return false;
    }
    e.permute_space_dimensions({});
    e.permute_space_dimensions({Variable(1)});
    if (!matches(e, Terms{5, -3, 0, -1, 2, 0})) {
      return false;
    }
    Variables_Set removed;
    removed.insert(Variable(1));
    removed.insert(Variable(3));
    e = expression(a, r);
    e.remove_space_dimensions(removed);
    if (!matches(e, Terms{5, -1, 2, 0})) {
      return false;
    }
    e.remove_space_dimensions(Variables_Set());
    if (!matches(e, Terms{5, -1, 2, 0})) {
      return false;
    }
    removed = Variables_Set(Variable(0), Variable(2));
    e.remove_space_dimensions(removed);
    if (!matches(e, Terms{5})) {
      return false;
    }
    for (dimension_type start :
         {dimension_type(0), dimension_type(2), dimension_type(5)}) {
      e = expression(a, r);
      e.shift_space_dimensions(Variable(start), 0);
      if (!matches(e, a)) {
        return false;
      }
      e.shift_space_dimensions(Variable(start), 2);
      Terms expected = a;
      expected.insert(expected.begin() + start + 1, 2, 0);
      if (!matches(e, expected) || e.representation() != r) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000083
  @verifies PPL-SPEC-000084
*/
class Error_Output {
public:
  /*!
    @verifies PPL-SPEC-000083
    @verifies PPL-SPEC-000084
  */
  explicit Error_Output(std::ostream& sink)
    : saved(std::cerr.rdbuf(sink.rdbuf())) {
  }

  /*! \brief
    Restore the standard-error stream buffer saved before diagnostic
    capture.

    @verifies PPL-SPEC-000083
    @verifies PPL-SPEC-000084
  */
  ~Error_Output() {
    std::cerr.rdbuf(saved);
  }

  /*!
    @verifies PPL-SPEC-000083
    @verifies PPL-SPEC-000084
  */
  Error_Output(const Error_Output&) = delete;
  /*!
    @verifies PPL-SPEC-000083
    @verifies PPL-SPEC-000084
  */
  Error_Output&
  operator=(const Error_Output&) = delete;

private:
  std::streambuf* saved;
};

/*! @verifies PPL-SPEC-000083 Checks token layout, cross-representation reload
 * and malformed input. */
bool
reloadable_affine_coefficients() {
  const Terms cases[] = {{0}, {-5}, {5, -1, 0, 2, -3, 0}, {0, 0, 0, 0}};
  for (Representation producer : representations) {
    for (Representation consumer : representations) {
      for (const Terms& terms : cases) {
        const Linear_Expression source = expression(terms, producer);
        std::ostringstream dump;
        source.ascii_dump(dump);
        std::ostringstream expected;
        expected << "size " << terms.size();
        for (int term : terms) {
          expected << ' ' << term;
        }
        if (dump.str() != expected.str() || !matches(source, terms)) {
          return false;
        }
        std::ostringstream error;
        {
          Error_Output redirect(error);
          source.ascii_dump();
        }
        if (error.str() != dump.str()) {
          return false;
        }
        std::istringstream input(dump.str() + " trailing");
        Linear_Expression target = expression(Terms{9, 1}, consumer);
        std::string trailing;
        if (!target.ascii_load(input) || !matches(target, terms) ||
            target.representation() != consumer || !(input >> trailing) ||
            trailing != "trailing") {
          return false;
        }
      }
    }
  }
  for (Representation r : representations) {
    for (const Terms& terms :
         {Terms{5}, Terms{0, 0, 0}, Terms{-7, 0, 2, -3, 0}}) {
      for (const char* zero_row :
           {"size 0", "size 0 trailing", "size 0 9 8"}) {
        Linear_Expression target = expression(terms, r);
        std::istringstream input(zero_row);
        if (target.ascii_load(input) || target.representation() != r ||
            !matches(target, terms)) {
          return false;
        }
        std::istringstream replacement("size 3 -4 2 0");
        if (!target.ascii_load(replacement) || target.representation() != r ||
            !matches(target, Terms{-4, 2, 0})) {
          return false;
        }
      }
    }
  }
  for (Representation r : representations) {
    for (const char* invalid : {"", "sizes 1 0", "size", "size bad",
                                "size 2 3", "size 2 3 banana"}) {
      Linear_Expression target = expression(Terms{2, 1, -1}, r);
      std::istringstream input(invalid);
      if (target.ascii_load(input)) {
        return false;
      }
      std::istringstream replacement("size 3 -4 2 0");
      if (!target.ascii_load(replacement) ||
          !matches(target, Terms{-4, 2, 0})) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000084
*/
void
indexed_formatter(std::ostream& stream, Variable variable) {
  stream << 'v' << variable.id();
}

/*!
  @verifies PPL-SPEC-000084
*/
class Coordinate_Formatter {
public:
  /*!
    @verifies PPL-SPEC-000084
  */
  Coordinate_Formatter() : saved(Variable::get_output_function()) {
    Variable::set_output_function(indexed_formatter);
  }

  /*! \brief
    Restore the variable-output formatter saved before the formatting test.

    @verifies PPL-SPEC-000084
  */
  ~Coordinate_Formatter() {
    Variable::set_output_function(saved);
  }

private:
  Variable::output_function_type* saved;
};

/*! @verifies PPL-SPEC-000084 Checks literal pretty printing, formatter
 * dispatch and stream identity. */
bool
readable_affine_output() {
  Coordinate_Formatter names;
  const std::pair<Terms, const char*> cases[] = {
    {{0}, "0"},
    {{-5}, "-5"},
    {{4}, "4"},
    {{-3, 0, -1, 0, 2}, "-v1 + 2*v3 - 3"},
    {{3, 1, 0, -2, 1}, "v0 - 2*v2 + v3 + 3"},
    {{0, -2, 0, -1, 0}, "-2*v0 - v2"}};
  for (Representation r : representations) {
    for (const auto& item : cases) {
      const Linear_Expression e = expression(item.first, r);
      std::ostringstream output, error;
      if (&IO_Operators::operator<<(output, e) != &output ||
          output.str() != item.second) {
        return false;
      }
      {
        Error_Output redirect(error);
        e.print();
      }
      if (error.str() != item.second || !matches(e, item.first)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000085 Checks storage invariants and the
 * memory-accounting identity. */
bool
invariant_and_memory_queries() {
  for (Representation r : representations) {
    for (const Terms& terms :
         {Terms{0}, Terms{-4}, Terms{2, 0, -3, 0, 1, 0}}) {
      Linear_Expression e = expression(terms, r);
      const memory_size_type external = e.external_memory_in_bytes();
      if (!e.OK() || external == 0 ||
          e.total_memory_in_bytes() != sizeof(e) + external ||
          !matches(e, terms) || e.representation() != r) {
        return false;
      }
      e.set_representation(r == DENSE ? SPARSE : DENSE);
      if (!e.OK() ||
          e.total_memory_in_bytes() !=
            sizeof(e) + e.external_memory_in_bytes() ||
          !matches(e, terms)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000079 Checks zero target factors against literal
    dense zero coefficients, compact sparse invariants and owned source
   values. */
bool
zero_target_factor_filters_dense_zeros() {
  const std::pair<Terms, Terms> cases[]{
    {{0}, {0}},
    {{5, 0, 4, 0, 3, 9}, {0, 2, 0, 0, -1, 0}},
    {{0, 0, 0, 0, 0, 0}, {0, 2, 0, 0, -1, 0}},
    {{5, 0, 4, 0, 3, 9, 0, 7}, {0, 2, 0, 0, -1, 0}},
    {{5, 4}, {0, 2, 0, 0, -1, 0}},
    {{3, 1, 0, 8}, {0, 0, 0, 0}}};
  for (const auto& input : cases) {
    for (int factor : {-2, 2}) {
      Linear_Expression target = expression(input.first, SPARSE);
      const Linear_Expression source = expression(input.second, DENSE);
      const Coefficient zero(0), scale(factor);
      target.linear_combine_lax(source, zero, scale);
      if (!matches(target, combine(input.first, 0, input.second, factor)) ||
          target.representation() != SPARSE ||
          !matches(source, input.second) ||
          source.representation() != DENSE) {
        return false;
      }
    }
  }
  const Terms target_terms{5, 0, 4, 0, 3, 9}, source_terms{0, 2, 0, 0, -1, 0};
  for (auto target_representation : representations) {
    for (auto source_representation : representations) {
      if (target_representation == SPARSE && source_representation == DENSE) {
        continue;
      }
      Linear_Expression target =
        expression(target_terms, target_representation);
      const Linear_Expression source =
        expression(source_terms, source_representation);
      const Coefficient zero(0), scale(2);
      target.linear_combine_lax(source, zero, scale);
      if (!matches(target, combine(target_terms, 0, source_terms, 2)) ||
          target.representation() != target_representation ||
          !matches(source, source_terms) ||
          source.representation() != source_representation) {
        return false;
      }
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-000081
*/
struct Count_Coefficients {
  /*!
    @verifies PPL-SPEC-000081
  */
  template <typename View>
  unsigned operator()(View coefficients) const {
    unsigned count = 0;
    for (auto i = coefficients.begin(), end = coefficients.end(); i != end; ++i) {
      count += i.variable().id() + unsigned(*i != 0);
    }
    return count;
  }
};

template <typename T>
concept Can_Visit_Coefficients = requires(T&& value) {
  std::forward<T>(value).visit_nonzero_coefficients(Count_Coefficients());
};
static_assert(Can_Visit_Coefficients<const Linear_Expression&>);
static_assert(!Can_Visit_Coefficients<Linear_Expression>);
static_assert(!Can_Visit_Coefficients<const Linear_Expression>);
static_assert(std::ranges::bidirectional_range<
              Linear_Expression_Coefficients<Dense_Row>>);
static_assert(std::ranges::bidirectional_range<
              Linear_Expression_Coefficients<Sparse_Row>>);
static_assert(std::ranges::borrowed_range<
              Linear_Expression_Coefficients<Dense_Row>>);
static_assert(std::ranges::borrowed_range<
              Linear_Expression_Coefficients<Sparse_Row>>);
static_assert(!std::is_constructible_v<
              Linear_Expression_Coefficients<Dense_Row>, Dense_Row&&>);

/*! @verifies PPL-SPEC-000081 Checks typed traversal and borrowed views. */
bool
concrete_coefficient_visitors() {
  const Terms examples[] = {{0}, {7}, {3, 0, 0}, {1, 2, 0, -3, 0, 4, 0}};
  for (auto rep : representations) {
    for (const auto& terms : examples) {
      const auto e = expression(terms, rep);
      unsigned calls = 0;
      const bool correct = e.visit_nonzero_coefficients([&](auto coefficients) {
        ++calls;
        auto position = coefficients.begin();
        for (dimension_type i = 1; i < terms.size(); ++i) {
          if (terms[i] == 0) { continue; }
          if (position == coefficients.end() || *position != terms[i] ||
              position.variable().id() != i - 1 || position.index() != i) {
            return false;
          }
          const auto copy = position++;
          if (copy.index() != i) { return false; }
        }
        if (position != coefficients.end()) { return false; }
        for (dimension_type i = terms.size(); --i > 0;) {
          if (terms[i] == 0) { continue; }
          if (*--position != terms[i] || position.index() != i) { return false; }
        }
        if (position != coefficients.begin()) { return false; }
        for (dimension_type i = 0; i < terms.size(); ++i) {
          auto actual = coefficients.lower_bound(Variable(i));
          dimension_type expected = i + 1;
          while (expected < terms.size() && terms[expected] == 0) { ++expected; }
          if (expected == terms.size()) {
            if (actual != coefficients.end()) { return false; }
          }
          else if (actual.index() != expected) { return false; }
        }
        return true;
      });
      if (!correct || calls != 1) { return false; }
      // Construction and forward traversal must leave an armed C++
      // allocation failure untouched.
      Test_Allocation::countdown = 0;
      const unsigned count = e.visit_nonzero_coefficients(Count_Coefficients());
      const long remaining = Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
      unsigned expected = 0;
      for (dimension_type i = 1; i < terms.size(); ++i) {
        if (terms[i] != 0) { expected += i; }
      }
      if (remaining != 0 || count != expected) { return false; }
      bool propagated = false;
      try {
        e.visit_nonzero_coefficients([](auto) -> void { throw 17; });
      }
      catch (int value) { propagated = value == 17; }
      if (!propagated || !matches(e, terms)) { return false; }
      // Hidden trailing coordinates must not reappear through nested views.
      using Hidden = Expression_Hide_Last<Linear_Expression>;
      if (e.space_dimension() != 0) {
        Hidden hidden(e, true);
        const unsigned hidden_count = hidden.visit_nonzero_coefficients(
          Count_Coefficients());
        const unsigned last = PPL_Test::checked_integer_cast<unsigned>(terms.back() != 0 ? terms.size() - 1 : 0);
        if (hidden_count != expected - last) { return false; }
        // Also exercise the independent homogeneous-only adapter.
        Expression_Hide_Inhomo<Linear_Expression> homogeneous(e);
        if (homogeneous.visit_nonzero_coefficients(Count_Coefficients()) !=
            expected) { return false; }
      }
    }
  }
  // Raw stored zeroes are skipped too; this does not rely on sparse
  // expression normalization to remove explicit zero entries.
  Sparse_Row row(6);
  row.insert(0, Coefficient(9));
  row.insert(1, Coefficient(0));
  row.insert(2, Coefficient(3));
  row.insert(4, Coefficient(0));
  row.insert(5, Coefficient(-2));
  Linear_Expression_Coefficients view(row);
  if (std::ranges::distance(view) != 2 || view.begin().index() != 2) {
    return false;
  }
  auto last = view.end();
  if ((--last).index() != 5 || (--last).index() != 2) { return false; }
  auto prefix = view.first_dimensions(3);
  return std::ranges::distance(prefix) == 1 &&
         (--prefix.end()).index() == 2;
}

} // namespace

BEGIN_MAIN
DO_TEST(concrete_coefficient_visitors);
DO_TEST(construction_and_dimensions);
DO_TEST(copy_assignment_conversion_and_swap);
DO_TEST(coefficient_access_and_zero_predicates);
DO_TEST(borrowed_scalar_setters);
DO_TEST(addition_subtraction_and_negation);
DO_TEST(scaling_and_integral_division);
DO_TEST(scaled_combinations_and_elimination);
DO_TEST(normalization_changes_values_by_its_declared_scale);
DO_TEST(logical_coefficient_iterators);
DO_TEST(coordinate_transformations);
DO_TEST(reloadable_affine_coefficients);
DO_TEST(readable_affine_output);
DO_TEST(invariant_and_memory_queries);
DO_TEST(zero_target_factor_filters_dense_zeros);
END_MAIN
