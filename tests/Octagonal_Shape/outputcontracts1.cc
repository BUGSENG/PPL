/* Test the exact semantics of human octagonal output.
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

#include <sstream>
#include <string>

using namespace IO_Operators;

namespace {

// Read only the documented human constraint notation needed below.  This is
// deliberately separate from ascii_load(), whose input is a machine dump.
// Fractions and finite decimals are converted to exact rational coefficients.
/* @verifies PPL-SPEC-001234 */
bool
read_bound(const std::string& text, mpq_class& value) {
  const std::string::size_type dot = text.find('.');
  if (dot == std::string::npos) {
    return value.set_str(text, 10) == 0;
  }
  std::string digits(text);
  digits.erase(dot, 1);
  mpz_class numerator;
  if (numerator.set_str(digits, 10) != 0) {
    return false;
  }
  mpz_class denominator(1);
  for (std::string::size_type i = dot + 1; i != text.size(); ++i) {
    denominator *= 10;
  }
  value = mpq_class(numerator, denominator);
  value.canonicalize();
  return true;
}

/* @verifies PPL-SPEC-001234 */
bool
add_printed_constraint(C_Polyhedron& parsed, const std::string& text) {
  std::istringstream words(text);
  std::string token;
  Linear_Expression lhs;
  int sign = 1;
  std::string relation;
  while (words >> token) {
    if (token == "=" || token == "<=" || token == ">=") {
      relation = token;
      break;
    }
    if (token == "+" || token == "-") {
      sign = token == "+" ? 1 : -1;
      continue;
    }
    int multiplier = 1;
    if (token.size() == 3 && token[0] == '2' && token[1] == '*') {
      multiplier = 2;
      token.erase(0, 2);
    }
    if (token.size() != 1 || token[0] < 'A' || token[0] > 'D') {
      return false;
    }
    const dimension_type index = static_cast<dimension_type>(token[0] - 'A');
    lhs += sign * multiplier * Variable(index);
    sign = 1;
  }
  std::string bound, extra;
  mpq_class value;
  if (relation.empty() || !(words >> bound) || words >> extra ||
      !read_bound(bound, value)) {
    return false;
  }
  value.canonicalize();
  lhs *= Coefficient(value.get_den());
  const Coefficient rhs(value.get_num());
  if (relation == "=") {
    parsed.add_constraint(lhs == rhs);
  } else if (relation == "<=") {
    parsed.add_constraint(lhs <= rhs);
  } else {
    parsed.add_constraint(lhs >= rhs);
  }
  return true;
}

/* @verifies PPL-SPEC-001234 */
bool
output_means(const Constraint_System& constraints) {
  TOctagonal_Shape octagon(4);
  octagon.add_constraints(constraints);
  const C_Polyhedron expected(constraints);
  std::ostringstream output;
  output << octagon;
  nout << "*** human octagonal constraints ***" << endl
       << output.str() << endl;

  C_Polyhedron parsed(4);
  const std::string text(output.str());
  std::string::size_type start = 0;
  do {
    const std::string::size_type comma = text.find(',', start);
    if (!add_printed_constraint(parsed, text.substr(start, comma - start))) {
      return false;
    }
    if (comma == std::string::npos) {
      break;
    }
    start = comma + 1;
  } while (start < text.size());
  return octagon.OK() && !expected.is_empty() &&
         C_Polyhedron(octagon) == expected && parsed == expected;
}

/*!
  \brief Check half integral equalities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
half_integral_equalities() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.set_space_dimension(4);
  cs.insert(2 * A == 3);
  cs.insert(2 * B == -5);
  return output_means(cs);
}

/*!
  \brief Check half integral lower bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
half_integral_lower_bounds() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.set_space_dimension(4);
  cs.insert(2 * A >= -3);
  cs.insert(2 * B >= 5);
  return output_means(cs);
}

/*!
  \brief Check half integral upper bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
half_integral_upper_bounds() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.set_space_dimension(4);
  cs.insert(2 * A <= 5);
  cs.insert(2 * B <= -7);
  return output_means(cs);
}

/*!
  \brief Check signed difference equalities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
signed_difference_equalities() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System cs(A - B == 2);
  cs.insert(C - D == -2);
  return output_means(cs);
}

/*!
  \brief Check signed sum equalities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
signed_sum_equalities() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System cs(A + B == 3);
  cs.insert(C + D == -3);
  return output_means(cs);
}

/*!
  \brief Check signed difference upper bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
signed_difference_upper_bounds() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System cs(A - B <= -2);
  cs.insert(C - D <= 2);
  return output_means(cs);
}

/*!
  \brief Check signed difference lower bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
signed_difference_lower_bounds() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System cs(A - B >= -2);
  cs.insert(C - D >= 2);
  return output_means(cs);
}

/*!
  \brief Check signed sum bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001234
*/
bool
signed_sum_bounds() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System cs(A + B >= -3);
  cs.insert(C + D <= 3);
  return output_means(cs);
}

} // namespace

BEGIN_MAIN
DO_TEST(half_integral_equalities);
DO_TEST(half_integral_lower_bounds);
DO_TEST(half_integral_upper_bounds);
DO_TEST(signed_difference_equalities);
DO_TEST(signed_sum_equalities);
DO_TEST(signed_difference_upper_bounds);
DO_TEST(signed_difference_lower_bounds);
DO_TEST(signed_sum_bounds);
END_MAIN
