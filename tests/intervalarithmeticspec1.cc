/* Ordinary interval arithmetic and independent exact endpoint images.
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

#include "ppl-config.h"
#include "Rational_Interval.hh"
#include "Integer_Interval.hh"
#include <array>
#include <iostream>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000733
*/
struct Model {
  int lo, hi;
  bool open_lo, open_hi, empty;
};

/*!
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
const std::array<mpq_class, 11> samples{{-3, -2, mpq_class(-3, 2), -1,
                                         mpq_class(-1, 2), 0, mpq_class(1, 2),
                                         1, mpq_class(3, 2), 2, 3}};

/*!
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
bool
member(const Model& x, const mpq_class& q) {
  return !x.empty && (x.lo == -3 || q > x.lo || (q == x.lo && !x.open_lo)) &&
         (x.hi == 3 || q < x.hi || (q == x.hi && !x.open_hi));
}

/*!
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
*/
std::vector<Model>
models() {
  std::vector<Model> result{{0, 0, false, false, true}};
  for (int lo = -3; lo <= 2; ++lo) {
    for (int hi = lo; hi <= 3; ++hi) {
      if (hi == -3 || lo == 3) {
        continue;
      }
      for (bool ol : {false, true}) {
        for (bool oh : {false, true}) {
          if ((lo == -3 && ol) || (hi == 3 && oh)) {
            continue;
          }
          result.push_back({lo, hi, ol, oh, lo == hi && (ol || oh)});
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
Rational_Interval
interval(const Model& model) {
  Rational_Interval value(model.empty ? EMPTY : UNIVERSE);
  if (!model.empty) {
    if (model.lo != -3) {
      value.add_constraint(i_constraint(
        model.open_lo ? GREATER_THAN : GREATER_OR_EQUAL, model.lo));
    }
    if (model.hi != 3) {
      value.add_constraint(
        i_constraint(model.open_hi ? LESS_THAN : LESS_OR_EQUAL, model.hi));
    }
  }
  return value;
}

/*!
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
bool
matches(const Rational_Interval& value, const Model& model) {
  if (!value.OK() || value.is_empty() != model.empty) {
    return false;
  }
  if (model.empty) {
    return true;
  }
  if (value.lower_is_boundary_infinity() != (model.lo == -3) ||
      value.upper_is_boundary_infinity() != (model.hi == 3)) {
    return false;
  }
  if (model.lo != -3 &&
      (value.lower() != model.lo || value.lower_is_open() != model.open_lo)) {
    return false;
  }
  if (model.hi != 3 &&
      (value.upper() != model.hi || value.upper_is_open() != model.open_hi)) {
    return false;
  }
  for (const mpq_class& q : samples) {
    if (value.contains(q) != member(model, q)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
struct Image {
  mpq_class lo, hi;
  bool open_lo, open_hi, empty;
};

/*!
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
*/
Image
image(const Model& x) {
  return {x.lo, x.hi, x.open_lo, x.open_hi, x.empty};
}

/*!
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
bool
contains_zero(const Image& x) {
  return !x.empty && (x.lo < 0 || (x.lo == 0 && !x.open_lo)) &&
         (x.hi > 0 || (x.hi == 0 && !x.open_hi));
}

/*!
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
bool
matches(const Rational_Interval& x, const Image& y) {
  return x.OK() && x.is_empty() == y.empty &&
         (y.empty || (!x.lower_is_boundary_infinity() &&
                      !x.upper_is_boundary_infinity() && x.lower() == y.lo &&
                      x.upper() == y.hi && x.lower_is_open() == y.open_lo &&
                      x.upper_is_open() == y.open_hi));
}

/*!
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
*/
std::vector<Model>
finite_models() {
  std::vector<Model> result;
  for (const auto& x : models()) {
    if (x.lo != -3 && x.hi != 3) {
      result.push_back(x);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
Image
binary_image(unsigned op, const Image& x, const Image& y) {
  if (x.empty || y.empty) {
    return {0, 0, false, false, true};
  }
  if (op == 0) {
    return {x.lo + y.lo, x.hi + y.hi, x.open_lo || y.open_lo,
            x.open_hi || y.open_hi, false};
  }
  if (op == 1) {
    return {x.lo - y.hi, x.hi - y.lo, x.open_lo || y.open_hi,
            x.open_hi || y.open_lo, false};
  }
  const std::array<mpq_class, 2> a{{x.lo, x.hi}}, b{{y.lo, y.hi}};
  const std::array<bool, 2> a_open{{x.open_lo, x.open_hi}},
    b_open{{y.open_lo, y.open_hi}};
  Image out{0, 0, true, true, false};
  bool first = true;
  for (unsigned i = 0; i < 2; ++i) {
    for (unsigned j = 0; j < 2; ++j) {
      mpq_class candidate;
      if (op == 2) {
        candidate = a[i] * b[j];
      } else {
        candidate = a[i] / b[j];
      }
      const bool attained =
        (!a_open[i] && !b_open[j]) ||
        (candidate == 0 &&
         (contains_zero(x) || (op == 2 && contains_zero(y))));
      if (first || candidate < out.lo) {
        out.lo = candidate;
        out.open_lo = !attained;
      } else if (candidate == out.lo && attained) {
        out.open_lo = false;
      }
      if (first || candidate > out.hi) {
        out.hi = candidate;
        out.open_hi = !attained;
      } else if (candidate == out.hi && attained) {
        out.open_hi = false;
      }
      first = false;
    }
  }
  return out;
}

/*!
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
*/
void
apply(unsigned op, Rational_Interval& target, const Rational_Interval& x,
      const Rational_Interval& y) {
  switch (op) {
  case 0:
    target.add_assign(x, y);
    break;
  case 1:
    target.sub_assign(x, y);
    break;
  case 2:
    target.mul_assign(x, y);
    break;
  case 3:
    target.div_assign(x, y);
    break;
  }
}

/*! @verifies PPL-SPEC-000729 Checks exact endpoint reversal, empty/scalar
 * cases and receiver aliases. */
bool
additive_inversion() {
  for (const Model& a : finite_models()) {
    const auto x = interval(a);
    auto target = interval({-1, 1, false, false, false});
    const Image expected{-a.hi, -a.lo, a.open_hi, a.open_lo, a.empty};
    target.neg_assign(x);
    if (!matches(target, expected) || !matches(x, a)) {
      return false;
    }
    target = x;
    target.neg_assign(target);
    if (!matches(target, expected)) {
      return false;
    }
  }
  for (int a = -2; a <= 2; ++a) {
    Rational_Interval target;
    target.neg_assign(mpq_class(a));
    if (!matches(target, Image{-a, -a, false, false, false})) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000730
    @verifies PPL-SPEC-000731
    @verifies PPL-SPEC-000732 Checks exact finite extrema with tied/zero
   attainment and every receiver interval alias. */
bool
exact_images_and_aliases() {
  for (unsigned op = 0; op < 4; ++op) {
    for (const Model& a : finite_models()) {
      for (const Model& b : finite_models()) {
        if (op == 3 && !b.empty && !(b.lo > 0 || b.hi < 0)) {
          continue;
        }
        const auto x = interval(a), y = interval(b);
        const Image expected = binary_image(op, image(a), image(b));
        Rational_Interval target(19);
        apply(op, target, x, y);
        if (!matches(target, expected) || !matches(x, a) || !matches(y, b)) {
          return false;
        }
        target = x;
        apply(op, target, target, y);
        if (!matches(target, expected)) {
          return false;
        }
        target = y;
        apply(op, target, x, target);
        if (!matches(target, expected)) {
          return false;
        }
        if (a.lo == b.lo && a.hi == b.hi && a.open_lo == b.open_lo &&
            a.open_hi == b.open_hi && a.empty == b.empty) {
          target = x;
          apply(op, target, target, target);
          if (!matches(target, expected)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000732 Checks the declared conservative crossing
 * abstraction and empty zero-divisor image. */
bool
zero_divisors_and_limits() {
  for (const auto& a : finite_models()) {
    const auto x = interval(a);
    Rational_Interval target;
    target.div_assign(x, Rational_Interval(0));
    if (!target.is_empty()) {
      return false;
    }
    target.div_assign(x, interval({-1, 1, false, false, false}));
    if (a.empty ? !target.is_empty() : !target.is_universe()) {
      return false;
    }
  }
  auto positive = interval({1, 2, false, false, false});
  auto toward_zero = interval({0, 2, true, false, false});
  Rational_Interval target;
  target.div_assign(positive, toward_zero);
  if (!target.OK() || target.lower() != mpq_class(1, 2) ||
      target.lower_is_open() || !target.upper_is_boundary_infinity()) {
    return false;
  }
  target.div_assign(Rational_Interval(0), toward_zero);
  return matches(target, Image{0, 0, false, false, false});
}

/*! @verifies PPL-SPEC-000733 Checks all12 operator forms, asymmetric order
 * and independent endpoint ownership. */
bool
value_operators() {
  const auto x = interval({1, 2, false, true, false});
  const mpq_class scalar = 3;
  const Rational_Interval y(scalar);
  std::array<Rational_Interval, 12> values{
    {x + y, x - y, x * y, x / y, x + scalar, x - scalar, x * scalar,
     x / scalar, scalar + x, scalar - x, scalar * x, scalar / x}};
  for (unsigned n = 0; n < values.size(); ++n) {
    const Image first = n >= 8 ? Image{3, 3, false, false, false}
                               : Image{1, 2, false, true, false};
    const Image second = n >= 8 ? Image{1, 2, false, true, false}
                                : Image{3, 3, false, false, false};
    if (!matches(values[n], binary_image(n % 4, first, second))) {
      return false;
    }
    auto old = values[n];
    values[n].assign(19);
    if (!matches(old, binary_image(n % 4, first, second)) ||
        !matches(x, Model{1, 2, false, true, false}) ||
        !matches(y, Image{3, 3, false, false, false})) {
      return false;
    }
  }
  auto independent = []() {
    Rational_Interval a(3), b(2);
    return a / b;
  }();
  return matches(independent, Image{mpq_class(3, 2), mpq_class(3, 2), false,
                                    false, false});
}

/*! @verifies PPL-SPEC-000729
    @verifies PPL-SPEC-000730
    @verifies PPL-SPEC-000731
    @verifies PPL-SPEC-000732 Checks exact same-family integral operations and
   directed integral quotient endpoints. */
bool
integral_boundaries() {
  for (int a : {-1, 1}) {
    const Integer_Interval x(a), y(3);
    Integer_Interval target;
    target.neg_assign(x);
    if (target.lower() != -a || target.upper() != -a) {
      return false;
    }
    target.add_assign(x, y);
    if (target.lower() != a + 3 || target.upper() != a + 3) {
      return false;
    }
    target.sub_assign(x, y);
    if (target.lower() != a - 3 || target.upper() != a - 3) {
      return false;
    }
    target.mul_assign(x, y);
    if (target.lower() != a * 3 || target.upper() != a * 3) {
      return false;
    }
    target.div_assign(x, y);
    if (target.lower() != (a > 0 ? 0 : -1) ||
        target.upper() != (a > 0 ? 1 : 0)) {
      return false;
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the intervalarithmeticspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000729
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
int
main() {
  const std::array<bool (*)(), 5> groups{
    {additive_inversion, exact_images_and_aliases, zero_divisors_and_limits,
     value_operators, integral_boundaries}};
  for (unsigned n = 0; n < groups.size(); ++n) {
    if (!groups[n]()) {
      std::cerr << "interval arithmetic group " << n + 1 << " failed\n";
      return 1;
    }
  }
  std::cout << "PASS interval arithmetic contracts: " << groups.size()
            << " groups\n";
}
