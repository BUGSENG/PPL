/* Control public scalar text construction of actual infinity points.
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

#include "ppl_test.hh"
#include <array>
#include <sstream>
#include <string>

namespace {

/*!
  \brief This existing supported policy includes actual infinity points,
    rather than merely using infinity to mark an excluded unbounded real
    endpoint.
  @verifies PPL-SPEC-000726
*/
struct Extended_Point_Info_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
  static constexpr bool may_contain_infinity = true;
};

/*!
  @verifies PPL-SPEC-000724
*/
struct Extended_Point_Number_Policy
  : Checked_Number_Transparent_Policy<mpq_class> {
  static constexpr bool has_infinity = true;
  static constexpr bool has_nan = true;
};

/*!
  @verifies PPL-SPEC-000724
*/
using Extended_Boundary =
  Checked_Number<mpq_class, Extended_Point_Number_Policy>;
/*!
  @verifies PPL-SPEC-000724
*/
using Extended_Interval =
  Interval<Extended_Boundary,
           Interval_Info_Bitset<unsigned, Extended_Point_Info_Policy>>;

/*!
  @verifies PPL-SPEC-000724
*/
Extended_Interval
infinity_point(int sign) {
  Extended_Interval result(EMPTY);
  if (sign < 0) {
    result.assign(MINUS_INFINITY);
  } else {
    result.assign(PLUS_INFINITY);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000724
*/
bool
is_infinity_point(const Extended_Interval& value, int sign) {
  return value.OK() && !value.is_empty() && value.is_singleton() &&
         infinity_sign(value) == sign && !value.contains(mpq_class(0));
}

/*!
  @verifies PPL-SPEC-000724
*/
bool
scalar_literals_have_the_expected_point(int sign) {
  const std::array<const char*, 3> positive = {{"inf", "+inf", "+INF"}};
  const std::array<const char*, 3> negative = {{"-inf", "-INF", "-Inf"}};
  const Extended_Interval expected = infinity_point(sign);
  bool all_ok = is_infinity_point(expected, sign);
  for (const char* literal : sign > 0 ? positive : negative) {
    // The public char* constructor promises the smallest containing interval.
    const Extended_Interval actual(literal);
    const bool good = is_infinity_point(actual, sign) && actual == expected;
    std::ostringstream printed;
    printed << actual;
    nout << "constructor literal=" << literal << ", actual=" << printed.str()
         << ", singleton=" << actual.is_singleton()
         << ", expected_point=" << good << '\n';
    all_ok = good && all_ok;
  }
  nout << "constructor-sign-completed=" << sign << '\n';
  return all_ok;
}

/*! @verifies PPL-SPEC-000724 Checks an admitted signed-infinity scalar
 * literal against its literal singleton. */
bool
positive_infinity_scalar_text_is_the_positive_point() {
  return scalar_literals_have_the_expected_point(1);
}

/*! @verifies PPL-SPEC-000724 Checks an admitted signed-infinity scalar
 * literal against its literal singleton. */
bool
negative_infinity_scalar_text_is_the_negative_point() {
  return scalar_literals_have_the_expected_point(-1);
}

} // namespace

BEGIN_MAIN
DO_TEST(positive_infinity_scalar_text_is_the_positive_point);
DO_TEST(negative_infinity_scalar_text_is_the_negative_point);
END_MAIN
