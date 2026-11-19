/* Polyhedral interval-form filtering, image and store controls.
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

#include "ppl_test.hh"
#include <limits>

namespace {

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#if PPL_SUPPORTED_DOUBLE
/*!
  @verifies PPL-SPEC-001376
  @verifies PPL-SPEC-001377
  @verifies PPL-SPEC-001378
*/
using Native = double;
#elif PPL_SUPPORTED_FLOAT
using Native = float;
#else
using Native = long double;
#endif
/* @verifies PPL-SPEC-001376
   @verifies PPL-SPEC-001377
   @verifies PPL-SPEC-001378 */
struct Native_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

/*!
  @verifies PPL-SPEC-001376
  @verifies PPL-SPEC-001377
  @verifies PPL-SPEC-001378
*/
using Info = Interval_Info_Bitset<unsigned int, Native_Policy>;
/*!
  @verifies PPL-SPEC-001376
  @verifies PPL-SPEC-001377
  @verifies PPL-SPEC-001378
*/
using I = Interval<Native, Info>;
/*!
  @verifies PPL-SPEC-001376
  @verifies PPL-SPEC-001377
*/
using F = Linear_Form<I>;
/*!
  @verifies PPL-SPEC-001376
  @verifies PPL-SPEC-001377
  @verifies PPL-SPEC-001378
*/
const Variable x(0);
/*!
  @verifies PPL-SPEC-001376
  @verifies PPL-SPEC-001377
  @verifies PPL-SPEC-001378
*/
const Variable y(1);

/*!
  @verifies PPL-SPEC-001376
  @verifies PPL-SPEC-001377
  @verifies PPL-SPEC-001378
*/
I
band(Native a, Native b) {
  I result(a);
  result.join_assign(b);
  return result;
}

/*!
  @verifies PPL-SPEC-001376
  @verifies PPL-SPEC-001377
*/
NNC_Polyhedron
square() {
  NNC_Polyhedron p(2);
  p.add_constraint(x >= -2);
  p.add_constraint(x <= 2);
  p.add_constraint(y >= -2);
  p.add_constraint(y <= 2);
  return p;
}

/*!
  @verifies PPL-SPEC-001376
  @verifies PPL-SPEC-001377
  @verifies PPL-SPEC-001378
*/
struct Rounding {
  fpu_rounding_control_word_type saved;

  /*!
    @verifies PPL-SPEC-001376
    @verifies PPL-SPEC-001377
    @verifies PPL-SPEC-001378
  */
  Rounding() : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*! \brief
    Restore the PPL rounding direction saved on entry to this fixture.

    @verifies PPL-SPEC-001376
    @verifies PPL-SPEC-001377
    @verifies PPL-SPEC-001378
  */
  ~Rounding() {
    fpu_restore_rounding_direction(saved);
  }
};

/*! Literal dyadic filters retain strictness and all uncertain instantiations.
 * @verifies PPL-SPEC-001376
 */
bool
interval_form_filters() {
  const Rounding rounding;
  const F left(x), right{I(Native(1))};
  for (Relation_Symbol rel : {EQUAL, LESS_THAN, LESS_OR_EQUAL, GREATER_THAN,
                              GREATER_OR_EQUAL, NOT_EQUAL}) {
    NNC_Polyhedron actual = square(), expected = square();
    actual.generalized_refine_with_linear_form_inequality(left, right, rel);
    if (rel == EQUAL) {
      expected.add_constraint(x == 1);
    }
    if (rel == LESS_THAN) {
      expected.add_constraint(x < 1);
    }
    if (rel == LESS_OR_EQUAL) {
      expected.add_constraint(x <= 1);
    }
    if (rel == GREATER_THAN) {
      expected.add_constraint(x > 1);
    }
    if (rel == GREATER_OR_EQUAL) {
      expected.add_constraint(x >= 1);
    }
    if (actual != expected) {
      return false;
    }
  }
  C_Polyhedron closed(square()), expected(closed);
  closed.refine_with_linear_form_inequality(left, right, true);
  expected.add_constraint(x <= 1);
  if (closed != expected) {
    return false;
  }
  F uncertain(x);
  uncertain *= band(Native(1), Native(2));
  uncertain += band(Native(-1), Native(1));
  NNC_Polyhedron actual = square(), feasible = square();
  feasible.add_constraint(x <= 1);
  actual.refine_with_linear_form_inequality(uncertain, F());
  if (!actual.contains(feasible) || !square().contains(actual)) {
    return false;
  }
  try {
    actual.refine_with_linear_form_inequality(F(Variable(2)), right);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return true;
}

/*! Invalid relation values use the documented exception and preserve the set.
 * @verifies PPL-SPEC-001376
 */
bool
invalid_interval_form_relation() {
  const Rounding rounding;
  NNC_Polyhedron actual = square();
  const NNC_Polyhedron before(actual);
  try {
    actual.generalized_refine_with_linear_form_inequality(
      F(x), F(I(Native(1))), static_cast<Relation_Symbol>(0));
    return false;
  } catch (const std::runtime_error&) {
    return actual == before;
  }
}

/*! Exact dyadic images and uncertain families preserve every concrete
 * outcome.
 * @verifies PPL-SPEC-001377
 */
bool
interval_form_images() {
  const Rounding rounding;
  NNC_Polyhedron entry(2);
  // Leave headroom for NNC bounded-image intermediates in checked-int8.
  entry.add_constraint(x >= 0);
  entry.add_constraint(x <= 1);
  entry.add_constraint(y >= -1);
  entry.add_constraint(y <= 1);
  F exact(x);
  exact *= I(Native(2));
  exact += F(y);
  exact += I(Native(0.5));
  NNC_Polyhedron actual(entry), expected(2);
  actual.affine_form_image(x, exact);
  // For x' = 2*x+y+1/2, the exact range of x'-y is [1/2, 5/2].
  expected.add_constraint(y >= -1);
  expected.add_constraint(y <= 1);
  expected.add_constraint(2 * x - 2 * y >= 1);
  expected.add_constraint(2 * x - 2 * y <= 5);
  if (actual != expected) {
    return false;
  }
  F uncertain(x);
  uncertain *= band(Native(1), Native(2));
  uncertain += F(y);
  uncertain += band(Native(0.5), Native(1));
  actual = entry;
  actual.affine_form_image(x, uncertain);
  // For x' = a*x+y+b, a in [1,2], b in [1/2,1], every value of
  // x'-y in [1/2,3] is attainable, independently of y in [-1,1].
  expected = NNC_Polyhedron(2);
  expected.add_constraint(y >= -1);
  expected.add_constraint(y <= 1);
  expected.add_constraint(2 * x - 2 * y >= 1);
  expected.add_constraint(x - y <= 3);
  if (!actual.contains(expected)) {
    return false;
  }
  try {
    actual.affine_form_image(Variable(2), exact);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return true;
}

/*! Finite inputs whose difference or enclosure overflows use sound fallback.
 * @verifies PPL-SPEC-001376
 * @verifies PPL-SPEC-001377
 */
bool
interval_form_overflow_and_subnormal() {
  const Rounding rounding;
  const Native largest = std::numeric_limits<Native>::max();
  const F positive{I(largest)}, negative{I(-largest)};
  NNC_Polyhedron actual = square();
  const NNC_Polyhedron before(actual);
  actual.refine_with_linear_form_inequality(positive, negative);
  if (actual != before) {
    return false;
  }
  F uncertain(x);
  uncertain *= band(-largest, largest);
  actual.refine_with_linear_form_inequality(uncertain, F());
  if (actual != before) {
    return false;
  }
  actual.affine_form_image(x, uncertain);
  if (!actual.is_universe() || actual.space_dimension() != 2) {
    return false;
  }
  actual = before;
  try {
    actual.refine_with_linear_form_inequality(F(x), F(Variable(2)));
    return false;
  } catch (const std::invalid_argument&) {
  }
  try {
    actual.affine_form_image(x, F(Variable(2)));
    return false;
  } catch (const std::invalid_argument&) {
  }
  if (actual != before) {
    return false;
  }
  const Native tiny = std::numeric_limits<Native>::denorm_min();
  if (tiny != Native(0) && !std::numeric_limits<Coefficient>::is_bounded) {
    Coefficient divisor(1);
    const auto shift =
      static_cast<unsigned>(std::numeric_limits<Native>::digits -
                            std::numeric_limits<Native>::min_exponent);
    mul_2exp_assign(divisor, divisor, shift);
    NNC_Polyhedron expected(2);
    expected.add_constraint(divisor * x == 1);
    expected.add_constraint(y >= -2);
    expected.add_constraint(y <= 2);
    actual.affine_form_image(x, F(I(tiny)));
    if (actual != expected) {
      return false;
    }
  }
  return true;
}

/*! Store intersection retains every receiver point and preserves its source.
 * @verifies PPL-SPEC-001378
 */
bool
floating_store_refinement() {
  const Rounding rounding;
  NNC_Polyhedron source(2);
  source.add_constraint(x - y == 0);
  source.add_constraint(x >= 0);
  source.add_constraint(x <= 1);
  const NNC_Polyhedron before(source);
  Box<I> store(2);
  store.set_interval(x, band(Native(-2), Native(2)));
  store.set_interval(y, band(Native(-2), Native(2)));
  source.refine_fp_interval_abstract_store(store);
  if (source != before) {
    return false;
  }
  for (Variable v : {x, y}) {
    const I& interval = store.get_interval(v);
    if (interval.lower_is_boundary_infinity() ||
        interval.upper_is_boundary_infinity() ||
        interval.lower() != Native(0) || interval.upper() != Native(1)) {
      return false;
    }
  }
  Box<I> invalid(1);
  try {
    source.refine_fp_interval_abstract_store(invalid);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return true;
}
#else
bool
interval_form_filters() {
  return true;
}

bool
interval_form_images() {
  return true;
}

bool
invalid_interval_form_relation() {
  return true;
}

bool
interval_form_overflow_and_subnormal() {
  return true;
}

bool
floating_store_refinement() {
  return true;
}
#endif
} // namespace

BEGIN_MAIN
DO_TEST(interval_form_filters);
DO_TEST(invalid_interval_form_relation);
DO_TEST(interval_form_images);
DO_TEST(interval_form_overflow_and_subnormal);
DO_TEST(floating_store_refinement);
END_MAIN
