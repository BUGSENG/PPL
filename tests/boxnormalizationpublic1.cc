/* Installed public box closure, time progression and integer normalization.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include <ppl.hh>
namespace PPL = Parma_Polyhedra_Library;

namespace {

PPL::Rational_Interval
interval(mpq_class lower, mpq_class upper, bool lo = false, bool up = false) {
  PPL::Rational_Interval result(lower);
  result.join_assign(upper);
  result.info().set_boundary_property(PPL::LOWER, PPL::OPEN, lo);
  result.info().set_boundary_property(PPL::UPPER, PPL::OPEN, up);
  return result;
}

/*! @verifies PPL-SPEC-001038 */
bool
closure() {
  const PPL::Variable x(0);
  PPL::Rational_Box value(1);
  value.set_interval(x,
                     interval(mpq_class(-1, 2), mpq_class(3, 2), true, true));
  value.topological_closure_assign();
  const auto& factor = value.get_interval(x);
  if (factor.lower() != mpq_class(-1, 2) ||
      factor.upper() != mpq_class(3, 2) || factor.lower_is_open() ||
      factor.upper_is_open()) {
    return false;
  }
  value.topological_closure_assign();
  return value.OK() && value.is_topologically_closed();
}

/*! @verifies PPL-SPEC-001039 */
bool
progression() {
  const PPL::Variable x(0);
  PPL::Rational_Box value(1), rate(1);
  value.set_interval(x,
                     interval(mpq_class(1, 2), mpq_class(3, 2), true, true));
  rate.set_interval(x, interval(0, 1, true, true));
  value.time_elapse_assign(rate);
  const auto& factor = value.get_interval(x);
  if (factor.lower() != mpq_class(1, 2) || !factor.lower_is_open() ||
      !factor.upper_is_boundary_infinity() ||
      rate.get_interval(x).lower() != 0 ||
      rate.get_interval(x).upper() != 1) {
    return false;
  }
  value.time_elapse_assign(value);
  return value.OK() && value.get_interval(x).lower() == mpq_class(1, 2);
}

/*! @verifies PPL-SPEC-001040 */
bool
integer_tightening() {
  const PPL::Variable x(0), y(1);
  PPL::Rational_Box value(2);
  value.set_interval(x, interval(0, 2, true, true));
  value.set_interval(y,
                     interval(mpq_class(1, 2), mpq_class(3, 2), true, true));
  const PPL::Variables_Set selected(x);
  value.drop_some_non_integer_points(selected, PPL::POLYNOMIAL_COMPLEXITY);
  if (!value.get_interval(x).is_singleton() ||
      value.get_interval(x).lower() != 1 ||
      value.get_interval(y).lower() != mpq_class(1, 2) ||
      !value.get_interval(y).lower_is_open()) {
    return false;
  }
  value.drop_some_non_integer_points();
  return value.OK() && value.get_interval(x).is_singleton() &&
         value.get_interval(y).is_singleton() &&
         value.get_interval(y).lower() == 1;
}
} // namespace

int
main() {
  return closure() && progression() && integer_tightening() ? 0 : 1;
}
