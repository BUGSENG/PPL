/* Test BD_Shape::contains_integer_point().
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

#include "ppl_test.hh"

namespace {

/*! @verifies PPL-SPEC-001065 */
bool
integral_coefficients_round_fractional_bounds_to_include_integers() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  BD_Shape<mpz_class> bds(3);
  bds.add_constraints(cs);

  print_constraints(bds, "*** bds ***");

  bool contains = bds.contains_integer_point();

  nout << "bds.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

/*! @verifies PPL-SPEC-001065 */
bool
rational_coefficients_preserve_integer_free_interval() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  BD_Shape<mpq_class> bds(3);
  bds.add_constraints(cs);

  print_constraints(bds, "*** bds ***");

  bool contains = bds.contains_integer_point();

  nout << "bds.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

/*! @verifies PPL-SPEC-001065 */
bool
integer_feasibility_reflects_coefficient_rounding() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  TBD_Shape bds(3);
  bds.add_constraints(cs);

  print_constraints(bds, "*** bds ***");

  bool contains = bds.contains_integer_point();

  nout << "bds.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  // NOTE: results depends on whether or not the rational constraints
  // on y have been approximated as integral constraints.
  typedef TBD_Shape::coefficient_type_base T;
  return std::numeric_limits<T>::is_integer ? contains : !contains;
}

/*! @verifies PPL-SPEC-001065 */
bool
unbounded_rational_difference_contains_integer_points() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y - 3*z <= 2);
  cs.insert(8*z - 8*y >= 7);

  BD_Shape<mpq_class> bds(3);
  bds.add_constraints(cs);

  print_constraints(bds, "*** bds ***");

  bool contains = bds.contains_integer_point();

  nout << "bds.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

} // namespace

BEGIN_MAIN
  DO_TEST(integral_coefficients_round_fractional_bounds_to_include_integers);
  DO_TEST(rational_coefficients_preserve_integer_free_interval);
  DO_TEST(integer_feasibility_reflects_coefficient_rounding);
  DO_TEST(unbounded_rational_difference_contains_integer_points);
END_MAIN
