/* Installed Box affine transfer interfaces.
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
site: http://bugseng.com/products/ppl/ . */

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_BOX_AFFINE_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
using namespace Parma_Polyhedra_Library;

namespace {

Rational_Interval
interval(mpq_class lower, mpq_class upper) {
  Rational_Interval result(lower);
  result.join_assign(upper);
  return result;
}

Rational_Box
input() {
  Rational_Box result(2);
  result.set_interval(Variable(0), interval(-1, 2));
  result.set_interval(Variable(1), interval(3, 5));
  return result;
}

/*! @verifies PPL-SPEC-001021 Uses rational forward assignment through the
   installed header.
    @verifies PPL-SPEC-001022 Uses an invertible rational predecessor.
    @verifies PPL-SPEC-001023 Uses a one-sided forward assignment.
    @verifies PPL-SPEC-001024 Uses a signed existential predecessor.
    @verifies PPL-SPEC-001025 Uses simultaneous updated coordinates.
    @verifies PPL-SPEC-001026 Uses a simultaneous predecessor with an
   unchanged frame.
    @verifies PPL-SPEC-001027 Uses divided constant bounds with a negative
   denominator.
    @verifies PPL-SPEC-001028 Uses a boundary successor witness and an
   unconstrained predecessor coordinate.
*/
bool
installed_affine_transfers() {
  const Variable a(0), b(1);
  const Linear_Expression expr = 2 * a - 3 * b + 2;
  Rational_Box result = input();
  result.affine_image(a, expr, 3);
  if (!result.OK() || result.get_interval(a) != interval(-5, -1) ||
      result.get_interval(b) != interval(3, 5)) {
    return false;
  }
  result = input();
  result.affine_preimage(a, expr, 3);
  if (result.get_interval(a) != interval(2, mpq_class(19, 2))) {
    return false;
  }
  result = input();
  result.generalized_affine_image(a, LESS_OR_EQUAL, expr, 3);
  const auto& upper = result.get_interval(a);
  if (!upper.lower_is_boundary_infinity() ||
      upper.upper_is_boundary_infinity() || upper.upper() != -1 ||
      upper.upper_is_open()) {
    return false;
  }
  result = input();
  result.generalized_affine_preimage(a, GREATER_OR_EQUAL, expr, 3);
  const auto& back = result.get_interval(a);
  if (!back.lower_is_boundary_infinity() ||
      back.upper() != mpq_class(19, 2) || back.upper_is_open()) {
    return false;
  }
  result = input();
  result.generalized_affine_image(a + b, EQUAL, a - b);
  if (!result.is_universe()) {
    return false;
  }
  result = input();
  result.generalized_affine_preimage(Linear_Expression(a), EQUAL, b + 1);
  if (!result.is_empty()) {
    return false;
  }
  result = input();
  result.bounded_affine_image(a, Linear_Expression(-4), Linear_Expression(-8),
                              -2);
  if (result.get_interval(a) != interval(2, 4) ||
      result.get_interval(b) != interval(3, 5)) {
    return false;
  }
  result = input();
  result.bounded_affine_preimage(a, Linear_Expression(-4),
                                 Linear_Expression(-8), -2);
  return result.OK() && result.get_interval(a).is_universe() &&
         result.get_interval(b) == interval(3, 5);
}

/*! @verifies PPL-SPEC-001027
    @verifies PPL-SPEC-001028 */
bool
installed_receiver_borrowed_denominators() {
  using I = Interval<Coefficient, Integer_Interval_Info>;
  using B = Box<I>;
  const Variable x(0), y(1);
  auto factor = [](int lower, int upper) {
    I result{Coefficient(lower)};
    result.join_assign(Coefficient(upper));
    return result;
  };
  for (int sign : {-1, 1}) {
    B image(1);
    image.set_interval(x, sign > 0 ? factor(2, 3) : factor(-3, -2));
    const Coefficient& image_denominator = sign > 0
                                             ? image.get_interval(x).lower()
                                             : image.get_interval(x).upper();
    const Coefficient image_copy(image_denominator);
    B control(image);
    const Linear_Expression lower(sign > 0 ? -8 : -4),
      upper(sign > 0 ? -4 : -8);
    image.bounded_affine_image(x, lower, upper, image_denominator);
    control.bounded_affine_image(x, lower, upper, image_copy);
    if (!image.OK() || image != control ||
        image.get_interval(x) != (sign > 0 ? factor(-4, -2) : factor(2, 4))) {
      return false;
    }
    B preimage(2);
    preimage.set_interval(x, I(Coefficient(2)));
    preimage.set_interval(y, sign > 0 ? factor(2, 10) : factor(-10, -2));
    const Coefficient& preimage_denominator =
      sign > 0 ? preimage.get_interval(y).lower()
               : preimage.get_interval(y).upper();
    const Coefficient preimage_copy(preimage_denominator);
    B preimage_control(preimage);
    const Linear_Expression frame = y + (sign > 0 ? -3 : 3);
    preimage.bounded_affine_preimage(x, Linear_Expression(0), frame,
                                     preimage_denominator);
    preimage_control.bounded_affine_preimage(x, Linear_Expression(0), frame,
                                             preimage_copy);
    const I& result = preimage.get_interval(y);
    if (!preimage.OK() || preimage != preimage_control ||
        !preimage.get_interval(x).is_universe() ||
        result.lower_is_boundary_infinity() ||
        result.upper_is_boundary_infinity() ||
        !result.contains(Coefficient(sign > 0 ? 7 : -10)) ||
        !result.contains(Coefficient(sign > 0 ? 10 : -7)) ||
        result.lower() < Coefficient(sign > 0 ? 2 : -10) ||
        result.upper() > Coefficient(sign > 0 ? 10 : -2)) {
      return false;
    }
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#if PPL_SUPPORTED_DOUBLE
using Number = double;
#elif PPL_SUPPORTED_FLOAT
using Number = float;
#else
using Number = long double;
#endif
struct Policy : public Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

/*! @verifies PPL-SPEC-001029 Uses the installed native-boundary interval-form
 * assignment. */
bool
installed_interval_form_transfer() {
  using I = Interval<Number, Interval_Info_Bitset<unsigned int, Policy>>;
  Box<I> result(2);
  result.set_interval(Variable(0), I(1));
  result.set_interval(Variable(1), I(2));
  Linear_Form<I> form(Variable(0));
  form *= I(2);
  form += I(1);
  result.affine_form_image(Variable(0), form);
  return result.OK() && result.get_interval(Variable(0)).contains(3) &&
         result.get_interval(Variable(1)) == 2 &&
         form.coefficient(Variable(0)) == 2;
}
#endif
} // namespace

int
main() {
#ifdef PPL_BOX_AFFINE_MANUAL_INITIALIZATION
  initialize();
#endif
  bool result = installed_affine_transfers() &&
                installed_receiver_borrowed_denominators();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  result = installed_interval_form_transfer() && result;
#endif
#ifdef PPL_BOX_AFFINE_MANUAL_INITIALIZATION
  finalize();
#endif
  if (!result) {
    std::cerr << "Installed Box affine interfaces failed.\n";
  }
  return result ? 0 : 1;
}
