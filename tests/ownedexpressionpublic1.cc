/* Installed concrete-expression and affine-store interfaces.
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

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_OWNED_EXPRESSION_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <cfenv>
#include <memory>
#include <iostream>
#include <limits>
namespace PPL = Parma_Polyhedra_Library;

namespace {

/*! @verifies PPL-SPEC-001014 Uses the installed finite-value inclusion query
 * independently of native arithmetic. */
bool
installed_format_relation() {
  return !PPL::is_less_precise_than(PPL::IEEE754_SINGLE, PPL::IEEE754_HALF) &&
         PPL::is_less_precise_than(PPL::IBM_SINGLE, PPL::IEEE754_SINGLE) &&
         PPL::is_less_precise_than(PPL::IEEE754_SINGLE, PPL::IBM_SINGLE);
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#if PPL_SUPPORTED_DOUBLE
using N = double;
#elif PPL_SUPPORTED_FLOAT
using N = float;
#else
using N = long double;
#endif
struct Policy : public PPL::Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

using I = PPL::Interval<N, PPL::Interval_Info_Bitset<unsigned int, Policy>>;
using Base = PPL::Floating_Point_Expression<I, PPL::float_ieee754_single>;
using Form = Base::FP_Linear_Form;
using Box = Base::FP_Interval_Abstract_Store;
using Store = Base::FP_Linear_Form_Abstract_Store;
using Constant =
  PPL::Constant_Floating_Point_Expression<I, PPL::float_ieee754_single>;
using Variable =
  PPL::Variable_Floating_Point_Expression<I, PPL::float_ieee754_single>;
using Opposite =
  PPL::Opposite_Floating_Point_Expression<I, PPL::float_ieee754_single>;
using Cast =
  PPL::Cast_Floating_Point_Expression<I, PPL::float_ieee754_single>;
using Sum = PPL::Sum_Floating_Point_Expression<I, PPL::float_ieee754_single>;
using Difference =
  PPL::Difference_Floating_Point_Expression<I, PPL::float_ieee754_single>;
using Product =
  PPL::Multiplication_Floating_Point_Expression<I, PPL::float_ieee754_single>;
using Quotient =
  PPL::Division_Floating_Point_Expression<I, PPL::float_ieee754_single>;

template <class Node>
void
exchange(Node& x, Node& y) {
  x.m_swap(y);
  swap(x, y);
}

bool
contains(const Form& f, long numerator, long denominator = 1) {
  I value = f.inhomogeneous_term();
  value += f.coefficient(PPL::Variable(0));
  I second = f.coefficient(PPL::Variable(1));
  second *= I(2);
  value += second;
  return value.contains(mpq_class(numerator, denominator));
}

/*! @verifies PPL-SPEC-001000 Uses the installed owning base and virtual
   destruction.
    @verifies PPL-SPEC-001001 Uses both constant constructors.
    @verifies PPL-SPEC-001002 Uses indexed symbolic fallback.
    @verifies PPL-SPEC-001003 Uses exact opposite nodes.
    @verifies PPL-SPEC-001004 Uses an explicit rounding node.
    @verifies PPL-SPEC-001005 Uses owned addition.
    @verifies PPL-SPEC-001006 Uses owned subtraction.
    @verifies PPL-SPEC-001007 Uses owned multiplication.
    @verifies PPL-SPEC-001008 Uses owned division.
    @verifies PPL-SPEC-001009 Instantiates every concrete member/free
   exchange.
    @verifies PPL-SPEC-001010 Uses the descriptor relative-error helper.
    @verifies PPL-SPEC-001011 Uses Box-based affine intervalization.
    @verifies PPL-SPEC-001012 Reads and restores the public descriptor error
   field.
    @verifies PPL-SPEC-001013 Uses a stable cached error reference and
   explicit unsupported format.
    @verifies PPL-SPEC-001015 Uses symbolic assignment and dependency
   invalidation.
*/
bool
installed_owned_interfaces() {
  Box box(2);
  box.set_interval(PPL::Variable(0), I(1));
  box.set_interval(PPL::Variable(1), I(2));
  Store store;
  Form out;
  Constant first(3, 3), second("7");
  exchange(first, second);
  if (!first.linearize(box, store, out) || out != Form(I(3))) {
    return false;
  }
  Variable x(0), y(1);
  exchange(x, y);
  if (!x.linearize(box, store, out) || out != Form(PPL::Variable(0))) {
    return false;
  }
  Opposite negative(new Variable(0)), other_negative(new Constant(7, 7));
  exchange(negative, other_negative);
  Cast cast(new Variable(0)), other_cast(new Constant(7, 7));
  exchange(cast, other_cast);
  Sum sum(new Variable(0), new Variable(1)),
    other_sum(new Constant(3, 3), new Constant(7, 7));
  exchange(sum, other_sum);
  Difference difference(new Variable(0), new Variable(1)),
    other_difference(new Constant(3, 3), new Constant(7, 7));
  exchange(difference, other_difference);
  Product product(new Variable(0), new Variable(1)),
    other_product(new Constant(3, 3), new Constant(7, 7));
  exchange(product, other_product);
  Quotient quotient(new Variable(0), new Variable(1)),
    other_quotient(new Constant(3, 3), new Constant(7, 7));
  exchange(quotient, other_quotient);
  if (!negative.linearize(box, store, out) || !contains(out, -1) ||
      !cast.linearize(box, store, out) || !contains(out, 1) ||
      !sum.linearize(box, store, out) || !contains(out, 3) ||
      !difference.linearize(box, store, out) || !contains(out, -1) ||
      !product.linearize(box, store, out) || !contains(out, 2) ||
      !quotient.linearize(box, store, out) || !contains(out, 1, 2)) {
    return false;
  }
  Form form(PPL::Variable(0)), error;
  Base::relative_error(form, error);
  if (Base::overflows(error) || error.coefficient(PPL::Variable(0)) == 0) {
    return false;
  }
  I interval;
  Base::intervalize(form, box, interval);
  if (interval != 1) {
    return false;
  }
  const I saved = Base::absolute_error;
  Base::absolute_error = saved;
  const I& cached = PPL::compute_absolute_error<I>(PPL::IEEE754_SINGLE);
  if (&cached != &PPL::compute_absolute_error<I>(PPL::IEEE754_SINGLE)) {
    return false;
  }
  try {
    PPL::compute_absolute_error<I>(PPL::IBM_DOUBLE);
    return false;
  } catch (const std::invalid_argument&) {
  }
  store.emplace(1, form);
  x.linear_form_assign(Form(I(9)), store);
  if (store.size() != 1 || store.at(0) != Form(I(9))) {
    return false;
  }
  auto first_child = std::make_unique<Constant>(2, 2);
  auto second_child = std::make_unique<Constant>(3, 3);
  auto typed_owner = std::make_unique<Sum>(std::move(first_child),
                                          std::move(second_child));
  if (first_child || second_child ||
      !typed_owner->linearize(box, store, out) || !contains(out, 5)) {
    return false;
  }
  Base* owned = new Sum(new Constant(2, 2), new Constant(3, 3));
  const bool result = owned->linearize(box, store, out) && contains(out, 5);
  delete owned;
  return result;
}

struct Installed_Custom_Decimal {
  static constexpr unsigned BASE = 10, MANTISSA_BITS = 2;
  static constexpr int EXPONENT_BIAS = 1;
};

struct Installed_Custom_Ternary {
  static constexpr unsigned BASE = 3, MANTISSA_BITS = 1;
  static constexpr int EXPONENT_BIAS = 1;
};

template <typename Format>
bool
installed_custom_error(const mpq_class& radius) {
  using Custom = PPL::Floating_Point_Expression<I, Format>;
  const auto encloses = [&radius](const I& value) {
    if (value.is_empty() || !value.is_bounded()) {
      return false;
    }
    mpq_class lower, upper;
    PPL::assign_r(lower, value.lower(), PPL::ROUND_NOT_NEEDED);
    PPL::assign_r(upper, value.upper(), PPL::ROUND_NOT_NEEDED);
    return lower <= -radius && upper >= radius;
  };
  const int hardware = std::fegetround();
  const I saved_absolute(Custom::absolute_error);
  Form source(I(1)), separate(PPL::Variable(3));
  Custom::relative_error(source, separate);
  if (!encloses(separate.inhomogeneous_term()) || source != Form(I(1))) {
    return false;
  }
  Custom::relative_error(source, source);
  return encloses(source.inhomogeneous_term()) && encloses(saved_absolute) &&
         Custom::absolute_error == saved_absolute &&
         std::fegetround() == hardware;
}

/*! @verifies PPL-SPEC-001010
    @verifies PPL-SPEC-001012 */
bool
installed_custom_radix_errors() {
  return installed_custom_error<Installed_Custom_Decimal>(
           mpq_class(1, 100)) &&
         installed_custom_error<Installed_Custom_Ternary>(mpq_class(1, 3));
}

/*! @verifies PPL-SPEC-001004
    @verifies PPL-SPEC-001005
    @verifies PPL-SPEC-001006
    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008 */
bool
installed_unbounded_rounded_parents() {
  const N infinity = std::numeric_limits<N>::infinity();
  Box intervals(0);
  const Store store;
  Form output;
  for (unsigned kind = 0; kind != 3; ++kind) {
    const N lower = kind == 1 ? N(2) : -infinity;
    const N upper = kind == 2 ? N(-2) : infinity;
    Cast cast(new Constant(lower, upper));
    if (cast.linearize(intervals, store, output)) {
      return false;
    }
    Quotient quotient(new Constant(lower, upper), new Constant(3, 3));
    if (quotient.linearize(intervals, store, output)) {
      return false;
    }
    for (bool reverse : {false, true}) {
      Sum sum(new Constant(reverse ? lower : N(3), reverse ? upper : N(3)),
              new Constant(reverse ? N(3) : lower, reverse ? N(3) : upper));
      Difference difference(
        new Constant(reverse ? lower : N(3), reverse ? upper : N(3)),
        new Constant(reverse ? N(3) : lower, reverse ? N(3) : upper));
      if (sum.linearize(intervals, store, output) ||
          difference.linearize(intervals, store, output)) {
        return false;
      }
      Product zero_product(
        new Constant(reverse ? lower : N(0), reverse ? upper : N(0)),
        new Constant(reverse ? N(0) : lower, reverse ? N(0) : upper));
      if (!zero_product.linearize(intervals, store, output) ||
          Base::overflows(output) || output.space_dimension() != 0 ||
          !contains(output, 0)) {
        return false;
      }
      Product nonzero_product(
        new Constant(reverse ? lower : N(2), reverse ? upper : N(2)),
        new Constant(reverse ? N(2) : lower, reverse ? N(2) : upper));
      if (nonzero_product.linearize(intervals, store, output)) {
        return false;
      }
    }
  }
  return true;
}

#endif
} // namespace

int
main() {
#ifdef PPL_OWNED_EXPRESSION_MANUAL_INITIALIZATION
  PPL::initialize();
#endif
  bool passed = installed_format_relation();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  passed = installed_owned_interfaces() && passed;
  passed = installed_custom_radix_errors() && passed;
  passed = installed_unbounded_rounded_parents() && passed;
#endif
#ifdef PPL_OWNED_EXPRESSION_MANUAL_INITIALIZATION
  PPL::finalize();
#endif
  if (!passed) {
    std::cerr << "Installed owning expression interfaces failed.\n";
  }
  return passed ? 0 : 1;
}
