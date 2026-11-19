/* Test operator<<(ostream&, const Octagonal_Shape&).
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

#include "ppl_test.hh"

using namespace IO_Operators;

namespace {

/*!
  \brief Check format difference before positive sum equality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
format_difference_before_positive_sum_equality() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc(3);
  oc.add_constraint(x + y == 3);
  oc.add_constraint(x - y == 4);

  std::stringstream s;
  s << oc;

  nout << "*** s << oc ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "A - B = 4, A + B = 3";
}

/*!
  \brief Check format negative sum equality after difference.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
format_negative_sum_equality_after_difference() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc(3);
  oc.add_constraint(x - y == 5);
  oc.add_constraint(x + y == -1);

  std::stringstream s;
  s << oc;

  nout << "*** s << oc ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "A - B = 5, A + B = -1";
}

/*!
  \brief Check format reversed difference and sum lower bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
format_reversed_difference_and_sum_lower_bounds() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc(3);
  oc.add_constraint(-x - y <= 3);
  oc.add_constraint(-x + y <= 4);

  std::stringstream s;
  s << oc;

  nout << "*** s << oc ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "B - A <= 4, A + B >= -3";
}

/*!
  \brief Check format difference and sum upper bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
format_difference_and_sum_upper_bounds() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc(3);
  oc.add_constraint(x - y <= 3);
  oc.add_constraint(x + y <= 4);

  std::stringstream s;
  s << oc;

  nout << "*** s << oc ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "A - B <= 3, A + B <= 4";
}

/*!
  \brief Check format opposing difference bounds as equality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
format_opposing_difference_bounds_as_equality() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc(3);

  oc.add_constraint(x - y >= 4);
  oc.add_constraint(x - y <= 4);

  std::stringstream s;
  s << oc;

  nout << "*** s << oc ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "A - B = 4";
}

/*!
  \brief Check format opposing sum bounds as equality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
format_opposing_sum_bounds_as_equality() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc(3);

  oc.add_constraint(x + y <= 3);
  oc.add_constraint(x + y >= 3);

  std::stringstream s;
  s << oc;

  nout << "*** s << oc ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "A + B = 3";
}

/*!
  \brief Check format high dimensional universe.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
format_high_dimensional_universe() {
  TOctagonal_Shape oc(32, UNIVERSE);

  std::stringstream s;
  s << oc;

  nout << "*** s << oc ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "true";
}

/*!
  \brief Check format high dimensional empty octagon.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
format_high_dimensional_empty_octagon() {
  TOctagonal_Shape oc(32, EMPTY);

  std::stringstream s;
  s << oc;

  nout << "*** s << oc ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "false";
}

/*!
  \brief Check format integral coefficients with fractional fixed
  coordinates.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
format_integral_coefficients_with_fractional_fixed_coordinates() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oc(2);

  oc.add_constraint(x + y == 2);
  oc.add_constraint(x - y == 1);

  (void) oc.is_empty();

  std::stringstream s;
  s << oc;

  nout << "*** s << oc ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "2*A = 3, 2*B = 1, A - B = 1, A + B = 2";
}

/*!
  \brief Check format rational coefficients with fractional fixed
  coordinates.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
format_rational_coefficients_with_fractional_fixed_coordinates() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpq_class> oc(2);

  oc.add_constraint(x + y == 2);
  oc.add_constraint(x - y == 1);

  (void) oc.is_empty();

  std::stringstream s;
  s << oc;

  nout << "*** s << oc ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "A = 3/2, B = 1/2, A - B = 1, A + B = 2";
}

} // namespace

BEGIN_MAIN
  DO_TEST(format_difference_before_positive_sum_equality);
  DO_TEST(format_negative_sum_equality_after_difference);
  DO_TEST(format_reversed_difference_and_sum_lower_bounds);
  DO_TEST(format_difference_and_sum_upper_bounds);
  DO_TEST(format_opposing_difference_bounds_as_equality);
  DO_TEST(format_opposing_sum_bounds_as_equality);
  DO_TEST(format_high_dimensional_universe);
  DO_TEST(format_high_dimensional_empty_octagon);
  DO_TEST(format_integral_coefficients_with_fractional_fixed_coordinates);
  DO_TEST(format_rational_coefficients_with_fractional_fixed_coordinates);
END_MAIN
