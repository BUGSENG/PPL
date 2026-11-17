/* Test Linear_Form scalar interval arithmetic.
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
#include <algorithm>
#include <array>

namespace {

/*! @verifies PPL-SPEC-000931
    @verifies PPL-SPEC-000925 */
bool
scalar_subtraction_owns_result() {
  using Form = Linear_Form<rt_r_oc>;
  const Variable A(0);
  rt_r_oc constant(mpq_class(3));
  constant.join_assign(mpq_class(5));
  Form source(A);
  source += constant;
  rt_r_oc scalar(mpq_class(1));
  scalar.join_assign(mpq_class(2));
  const Form saved(source);
  const Form difference = source - scalar;
  const rt_r_oc& c = difference.inhomogeneous_term();
  return source == saved && difference.OK() &&
         difference.space_dimension() == 1 && c.lower() == 1 &&
         c.upper() == 4 && difference.coefficient(A).lower() == 1 &&
         difference.coefficient(A).upper() == 1;
}

/*! @verifies PPL-SPEC-000931 */
bool
borrowed_constant_survives_independent_result() {
  using Form = Linear_Form<rt_r_oc>;
  Form source(Variable(2));
  source += rt_r_oc(mpq_class(7));
  const Form difference = source - source.inhomogeneous_term();
  return difference.OK() && difference.inhomogeneous_term().lower() == 0 &&
         difference.inhomogeneous_term().upper() == 0 &&
         difference.coefficient(Variable(2)).lower() == 1 &&
         source.inhomogeneous_term().lower() == 7;
}

/*!
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
using Scalar_Cell = std::array<mpq_class, 2>;
/*!
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
using Scalar_Row = std::array<Scalar_Cell, 4>;
/*!
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
using Scalar_Form = Linear_Form<rt_r_oc>;

/*!
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
rt_r_oc
scalar_interval(const Scalar_Cell& cell) {
  rt_r_oc result(cell[0]);
  result.join_assign(cell[1]);
  return result;
}

/*!
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
Scalar_Form
scalar_form(const Scalar_Row& row) {
  Scalar_Form result(scalar_interval(row[0]));
  for (dimension_type i = 0; i != 3; ++i) {
    Scalar_Form term{Variable(i)};
    term *= scalar_interval(row[i + 1]);
    result += term;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
bool
scalar_matches(const rt_r_oc& actual, const Scalar_Cell& expected) {
  return actual.OK() && !actual.is_empty() && actual.is_bounded() &&
         !actual.lower_is_open() && !actual.upper_is_open() &&
         actual.lower() == expected[0] && actual.upper() == expected[1];
}

/*!
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
bool
scalar_matches(const Scalar_Form& actual, const Scalar_Row& expected) {
  if (!actual.OK() || actual.space_dimension() != 3 ||
      !scalar_matches(actual.inhomogeneous_term(), expected[0])) {
    return false;
  }
  for (dimension_type i = 0; i != 3; ++i) {
    if (!scalar_matches(actual.coefficient(Variable(i)), expected[i + 1])) {
      return false;
    }
  }
  return scalar_matches(actual.coefficient(Variable(3)), Scalar_Cell{{0, 0}});
}

/*!
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
Scalar_Cell
scalar_image(const Scalar_Cell& coefficient, const Scalar_Cell& scalar,
             bool divide) {
  // A rectangle's bilinear product or zero-free quotient has its extrema
  // at corners. These exact rationals do not use interval arithmetic.
  std::array<mpq_class, 4> corners;
  for (unsigned i = 0; i != 2; ++i) {
    for (unsigned j = 0; j != 2; ++j) {
      if (divide) {
        corners[2 * i + j] = coefficient[i] / scalar[j];
      } else {
        corners[2 * i + j] = coefficient[i] * scalar[j];
      }
    }
  }
  return {{*std::min_element(corners.begin(), corners.end()),
           *std::max_element(corners.begin(), corners.end())}};
}

/*!
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
bool
borrowed_scalar_image(const Scalar_Cell& scalar, unsigned borrowed,
                      bool divide) {
  Scalar_Row row = {{{{mpq_class(5, 3), mpq_class(8, 3)}},
                     {{mpq_class(-7, 2), mpq_class(-1, 2)}},
                     {{0, mpq_class(3, 2)}},
                     {{-4, 5}}}};
  row[borrowed] = scalar;
  Scalar_Form actual = scalar_form(row);
  if (!scalar_matches(actual, row)) {
    return false;
  }
  const rt_r_oc& argument = borrowed == 0
                              ? actual.inhomogeneous_term()
                              : actual.coefficient(Variable(borrowed - 1));
  Scalar_Row expected;
  for (unsigned i = 0; i != 4; ++i) {
    expected[i] = scalar_image(row[i], scalar, divide);
  }
  Scalar_Form& returned =
    divide ? (actual /= argument) : (actual *= argument);
  return &returned == &actual && scalar_matches(actual, expected);
}

/*! @verifies PPL-SPEC-000932 */
bool
borrowed_scalar_products_use_entry_interval() {
  for (const Scalar_Cell& scalar :
       {Scalar_Cell{{2, 2}}, Scalar_Cell{{-3, -3}}, Scalar_Cell{{2, 4}},
        Scalar_Cell{{-4, -2}}, Scalar_Cell{{-2, 3}}, Scalar_Cell{{0, 0}}}) {
    for (unsigned borrowed = 0; borrowed != 4; ++borrowed) {
      if (!borrowed_scalar_image(scalar, borrowed, false)) {
        return false;
      }
    }
  }
  Scalar_Form constant(scalar_interval(Scalar_Cell{{-2, 3}}));
  Scalar_Form& returned = constant *= constant.inhomogeneous_term();
  return &returned == &constant && constant.OK() &&
         constant.space_dimension() == 0 &&
         scalar_matches(constant.inhomogeneous_term(), Scalar_Cell{{-6, 9}});
}

/*! @verifies PPL-SPEC-000933 */
bool
borrowed_scalar_quotients_use_entry_interval() {
  for (const Scalar_Cell& scalar :
       {Scalar_Cell{{2, 2}}, Scalar_Cell{{-3, -3}}, Scalar_Cell{{2, 4}},
        Scalar_Cell{{-4, -2}}}) {
    for (unsigned borrowed = 0; borrowed != 4; ++borrowed) {
      if (!borrowed_scalar_image(scalar, borrowed, true)) {
        return false;
      }
    }
  }
  Scalar_Form constant(scalar_interval(Scalar_Cell{{2, 4}}));
  Scalar_Form& returned = constant /= constant.inhomogeneous_term();
  return &returned == &constant && constant.OK() &&
         constant.space_dimension() == 0 &&
         scalar_matches(constant.inhomogeneous_term(),
                        Scalar_Cell{{mpq_class(1, 2), 2}});
}
} // namespace

BEGIN_MAIN
DO_TEST(scalar_subtraction_owns_result);
DO_TEST(borrowed_constant_survives_independent_result);
DO_TEST(borrowed_scalar_products_use_entry_interval);
DO_TEST(borrowed_scalar_quotients_use_entry_interval);
END_MAIN
