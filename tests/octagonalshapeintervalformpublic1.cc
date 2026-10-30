/* Installed native interval-form interfaces.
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
#define PPL_INTERVAL_FORM_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
using namespace Parma_Polyhedra_Library;

namespace {

struct Initialization {
  Initialization() {
#ifdef PPL_INTERVAL_FORM_MANUAL_INITIALIZATION
    initialize();
#endif
  }

  ~Initialization() {
#ifdef PPL_INTERVAL_FORM_MANUAL_INITIALIZATION
    finalize();
#endif
  }
};
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#if PPL_SUPPORTED_DOUBLE
using Native = double;
#elif PPL_SUPPORTED_FLOAT
using Native = float;
#else
using Native = long double;
#endif
struct Native_Info_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

using Native_Info = Interval_Info_Bitset<unsigned int, Native_Info_Policy>;
using Interval_Type = Interval<Native, Native_Info>;
using Form = Linear_Form<Interval_Type>;
using Shape = Octagonal_Shape<Native>;

struct Rounding {
  fpu_rounding_control_word_type saved;

  Rounding() : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  ~Rounding() {
    fpu_restore_rounding_direction(saved);
  }
};

template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

Interval_Type
band(int lower, int upper) {
  Interval_Type result{Native(lower)};
  result.join_assign(Native(upper));
  return result;
}

/*! @verifies PPL-SPEC-001236 */
bool
interval_affine_image() {
  const Variable x(0), y(1);
  Shape value(2);
  value.add_constraint(y >= 0);
  value.add_constraint(y <= 2);
  value.add_constraint(x - y == 1);
  Form form(-y);
  form += band(-1, 2);
  const auto saved = record(form);
  value.affine_form_image(x, form);
  Shape expected(2);
  expected.add_constraint(y >= 0);
  expected.add_constraint(y <= 2);
  expected.add_constraint(x + y >= -1);
  expected.add_constraint(x + y <= 2);
  if (!value.OK() || value != expected || record(form) != saved) {
    return false;
  }
  Shape unbounded(1);
  Form uncertain(x);
  uncertain *= band(0, 1);
  unbounded.affine_form_image(x, uncertain);
  return unbounded.OK() && unbounded.is_universe();
}

/*! @verifies PPL-SPEC-001236 @verifies PPL-SPEC-001119 */
bool
derived_infinite_coefficients() {
  const Variable x(0), y(1);
  for (int sign : {-1, 1}) {
    const Native maximum = Native(sign) * std::numeric_limits<Native>::max();
    Form form(y);
    form *= Interval_Type(maximum);
    const auto saved = record(form);
    Shape octagon(2), origin(2);
    BD_Shape<Native> difference(2), bd_origin(2);
    octagon.add_constraint(x == 0);
    octagon.add_constraint(y == 0);
    difference.add_constraint(x == 0);
    difference.add_constraint(y == 0);
    origin.add_constraint(x == 0);
    origin.add_constraint(y == 0);
    bd_origin.add_constraint(x == 0);
    bd_origin.add_constraint(y == 0);
    octagon.affine_form_image(x, form);
    difference.affine_form_image(x, form);
    if (!octagon.OK() || !difference.OK() || !octagon.contains(origin) ||
        !difference.contains(bd_origin) || record(form) != saved) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001236 @verifies PPL-SPEC-001237 */
bool
empty_choices() {
  const Variable x(0);
  Interval_Type zero{Native(0)}, one{Native(1)}, empty{Native(0)};
  empty.assign(EMPTY);
  std::ostringstream encoded;
  encoded << 3 << '\n';
  zero.ascii_dump(encoded);
  empty.ascii_dump(encoded);
  one.ascii_dump(encoded);
  one.ascii_dump(encoded);
  Form form;
  std::istringstream input(encoded.str());
  if (!form.ascii_load(input) || !form.OK() ||
      !form.coefficient(x).is_empty()) {
    return false;
  }
  const auto saved = record(form);
  Shape image(3), filtered(3);
  image.affine_form_image(x, form);
  filtered.refine_with_linear_form_inequality(form, Form());
  return image.OK() && image.is_empty() && filtered.OK() &&
         filtered.is_universe() && record(form) == saved;
}

/*! @verifies PPL-SPEC-001237 */
bool
basic_refinement() {
  const Variable x(0), y(1);
  Shape value(2);
  value.add_constraint(x >= -2);
  value.add_constraint(x <= 2);
  value.add_constraint(y >= -2);
  value.add_constraint(y <= 2);
  Shape expected(value);
  expected.add_constraint(x + y <= 2);
  Form left(x), right(-y);
  right += Interval_Type(Native(2));
  const auto saved_left = record(left), saved_right = record(right);
  value.refine_with_linear_form_inequality(left, right);
  if (!value.OK() || value != expected || record(left) != saved_left ||
      record(right) != saved_right) {
    return false;
  }
  Shape empty(2, EMPTY);
  empty.refine_with_linear_form_inequality(left, right);
  if (!empty.OK() || !empty.is_empty()) {
    return false;
  }
  try {
    empty.refine_with_linear_form_inequality(Form(Variable(2)), right);
  } catch (const std::invalid_argument&) {
    return empty.OK() && empty.is_empty();
  }
  return false;
}

/*! @verifies PPL-SPEC-001238 */
bool
generalized_refinement() {
  const Variable x(0);
  Shape source(1);
  source.add_constraint(x >= 0);
  source.add_constraint(x <= 3);
  const Form left(x), right{Interval_Type(Native(2))};
  const auto saved_left = record(left), saved_right = record(right);
  for (const auto relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                              GREATER_OR_EQUAL, GREATER_THAN, NOT_EQUAL}) {
    Shape value(source), expected(source);
    if (relation == LESS_THAN || relation == LESS_OR_EQUAL) {
      expected.add_constraint(x <= 2);
    } else if (relation == EQUAL) {
      expected.add_constraint(x == 2);
    } else if (relation == GREATER_THAN || relation == GREATER_OR_EQUAL) {
      expected.add_constraint(x >= 2);
    }
    value.generalized_refine_with_linear_form_inequality(left, right,
                                                         relation);
    if (!value.OK() || value != expected) {
      return false;
    }
  }
  for (int unnamed : {0, 7}) {
    Shape value(source);
    bool rejected = false;
    try {
      value.generalized_refine_with_linear_form_inequality(
        left, right, static_cast<Relation_Symbol>(unnamed));
    } catch (const std::runtime_error&) {
      rejected = true;
    }
    if (!rejected || !value.OK() || value != source) {
      return false;
    }
  }
  Shape value(source);
  bool rejected = false;
  try {
    value.generalized_refine_with_linear_form_inequality(Form(Variable(1)),
                                                         right, NOT_EQUAL);
  } catch (const std::invalid_argument&) {
    rejected = true;
  }
  return rejected && value.OK() && value == source &&
         record(left) == saved_left && record(right) == saved_right;
}

/*! @verifies PPL-SPEC-001239 */
bool
interval_store() {
  const Variable x(0), y(1);
  Shape source(2);
  source.add_constraint(y >= 0);
  source.add_constraint(y <= 2);
  source.add_constraint(x - y == 1);
  const Shape saved(source);
  Box<Interval_Type> store(2), expected(2);
  store.add_constraint(x >= 2);
  store.add_constraint(y <= 1);
  expected.add_constraint(x >= 2);
  expected.add_constraint(x <= 3);
  expected.add_constraint(y >= 0);
  expected.add_constraint(y <= 1);
  source.refine_fp_interval_abstract_store(store);
  if (!store.OK() || store != expected || source != saved) {
    return false;
  }
  Box<Interval_Type> incompatible(1), old(incompatible);
  bool rejected = false;
  try {
    source.refine_fp_interval_abstract_store(incompatible);
  } catch (const std::invalid_argument&) {
    rejected = true;
  }
  return rejected && incompatible == old && source == saved && source.OK();
}
#endif
} // namespace

int
main() {
  Initialization initialized;
  try {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    Rounding rounding;
    if (!interval_affine_image() || !derived_infinite_coefficients() ||
        !empty_choices() || !basic_refinement() ||
        !generalized_refinement() || !interval_store() ||
        fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
      return 1;
    }
#endif
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
  }
  return 1;
}
