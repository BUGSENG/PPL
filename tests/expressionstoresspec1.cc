/* Affine-store operations checked against independent literal mappings.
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
#include "Rational_Interval.hh"
#include "Float_defs.hh"
#include "Linear_Form_templates.hh"
#include <array>
#include <map>
#include <iostream>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000988
  @verifies PPL-SPEC-000989
  @verifies PPL-SPEC-000990
*/
using Interval = Rational_Interval;
/*!
  @verifies PPL-SPEC-000988
  @verifies PPL-SPEC-000989
  @verifies PPL-SPEC-000990
*/
using Form = Linear_Form<Interval>;
/*!
  @verifies PPL-SPEC-000988
  @verifies PPL-SPEC-000989
  @verifies PPL-SPEC-000990
*/
using Store = std::map<dimension_type, Form>;
/*!
  @verifies PPL-SPEC-000988
  @verifies PPL-SPEC-000989
  @verifies PPL-SPEC-000990
*/
using Values = std::array<mpq_class, 5>;

/*!
  @verifies PPL-SPEC-000988
  @verifies PPL-SPEC-000989
  @verifies PPL-SPEC-000990
*/
Form
form(const Values& v, unsigned dimension = 4) {
  Form out{Interval(v[0])};
  for (unsigned i = 0; i < dimension; ++i) {
    Form term{Variable(i)};
    term *= Interval(v[i + 1]);
    out += term;
  }
  return out;
}

/*!
  @verifies PPL-SPEC-000988
  @verifies PPL-SPEC-000989
  @verifies PPL-SPEC-000990
*/
bool
matches(const Form& value, const Values& expected) {
  if (!value.OK() || value.inhomogeneous_term() != Interval(expected[0])) {
    return false;
  }
  for (unsigned i = 0; i < 4; ++i) {
    if (value.coefficient(Variable(i)) != Interval(expected[i + 1])) {
      return false;
    }
  }
  return value.coefficient(Variable(21)) == Interval(0);
}

/*!
  @verifies PPL-SPEC-000988
  @verifies PPL-SPEC-000989
  @verifies PPL-SPEC-000990
*/
bool
matches(const Store& actual,
        const std::map<dimension_type, Values>& expected) {
  if (actual.size() != expected.size()) {
    return false;
  }
  for (const auto& entry : expected) {
    const auto i = actual.find(entry.first);
    if (i == actual.end() || !matches(i->second, entry.second)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000988
  @verifies PPL-SPEC-000989
  @verifies PPL-SPEC-000990
*/
const Values independent = {{3, 0, 0, mpq_class(2, 3), 0}};
/*!
  @verifies PPL-SPEC-000988
  @verifies PPL-SPEC-000989
  @verifies PPL-SPEC-000990
*/
const Values dependent = {{-7, 0, mpq_class(-5, 2), 0, 0}};
/*!
  @verifies PPL-SPEC-000988
  @verifies PPL-SPEC-000989
  @verifies PPL-SPEC-000990
*/
const Values constant = {{11, 0, 0, 0, 0}};

/*! @verifies PPL-SPEC-000988 Checks only syntactically nonzero coefficients
 * trigger removal, including interval uncertainty, absent/trailing
 * coordinates and consecutive erasures. */
bool
invalidation_uses_coefficient_dependence() {
  Store empty;
  discard_occurrences(empty, Variable(1));
  if (!empty.empty()) {
    return false;
  }
  Store store = {{0, form(dependent)},
                 {1, form(dependent)},
                 {4, form(independent)},
                 {9, form(constant, 0)}};
  Form uncertain{Variable(1)};
  Interval coefficient(-1);
  coefficient.join_assign(1);
  uncertain *= coefficient;
  store.emplace(2, uncertain);
  discard_occurrences(store, Variable(1));
  if (!matches(store, {{4, independent}, {9, constant}})) {
    return false;
  }
  discard_occurrences(store, Variable(21));
  if (!matches(store, {{4, independent}, {9, constant}})) {
    return false;
  }
  discard_occurrences(store, Variable(2));
  return matches(store, {{9, constant}});
}

/*! @verifies PPL-SPEC-000989 Checks insertion/replacement, copied and
 * borrowed input forms, self-dependent results and every affected preexisting
 * key. */
bool
assignment_copies_entry_values_before_invalidating() {
  Store store = {{0, form(dependent)},
                 {1, form(dependent)},
                 {4, form(independent)},
                 {9, form(constant, 0)}};
  const Form donor = form(independent);
  affine_form_image(store, Variable(1), donor);
  if (!matches(store, {{1, independent}, {4, independent}, {9, constant}}) ||
      !matches(donor, independent)) {
    return false;
  }
  affine_form_image(store, Variable(2), store.at(1));
  if (!matches(store, {{9, constant}})) {
    return false;
  }
  store.emplace(4, form(independent));
  affine_form_image(store, Variable(0), store.at(4));
  if (!matches(store, {{0, independent}, {4, independent}, {9, constant}})) {
    return false;
  }
  affine_form_image(store, Variable(0), store.at(0));
  if (!matches(store, {{0, independent}, {4, independent}, {9, constant}})) {
    return false;
  }
  affine_form_image(store, Variable(1), form(dependent));
  return matches(store, {{0, independent}, {4, independent}, {9, constant}});
}

/*! @verifies PPL-SPEC-000990 Checks intersection by key and equal affine
 * value, missing right keys, unequal constants/coefficients, explicit zero
 * tails and self-join. */
bool
join_retains_exactly_common_equal_bindings() {
  Store left = {{0, form(independent)},
                {1, form(dependent)},
                {4, form(constant, 4)},
                {9, form(constant, 0)}};
  Store right = {{0, form(independent)},
                 {1, form(independent)},
                 {4, form(constant, 0)},
                 {12, form(dependent)}};
  const Store snapshot = right;
  upper_bound_assign(left, right);
  if (!matches(left, {{0, independent}, {4, constant}}) ||
      right != snapshot) {
    return false;
  }
  upper_bound_assign(left, left);
  if (!matches(left, {{0, independent}, {4, constant}})) {
    return false;
  }
  Store altered = {{0, form(independent)}, {4, form(constant)}};
  altered.at(0) += Interval(1);
  upper_bound_assign(left, altered);
  if (!matches(left, {{4, constant}})) {
    return false;
  }
  Store empty;
  upper_bound_assign(empty, altered);
  if (!empty.empty()) {
    return false;
  }
  upper_bound_assign(left, empty);
  return left.empty();
}
} // namespace

/*!
  \brief Run the expressionstoresspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000988
  @verifies PPL-SPEC-000989
  @verifies PPL-SPEC-000990
*/
int
main() {
  struct Test {
    const char* name;
    bool (*run)();
  };

  const Test tests[] = {
    {"invalidation", invalidation_uses_coefficient_dependence},
    {"assignment", assignment_copies_entry_values_before_invalidating},
    {"join", join_retains_exactly_common_equal_bindings}};
  for (const auto& test : tests) {
    if (!test.run()) {
      std::cerr << test.name << " failed\n";
      return 1;
    }
  }
  return 0;
}
