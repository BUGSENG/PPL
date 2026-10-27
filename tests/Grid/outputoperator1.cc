/* Test IO_Operators::operator<<(s, gr).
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
#include <sstream>

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

// One dimension universe and empty.
/*! @verifies PPL-SPEC-001260 */
bool
one_dimensional_empty_and_universe_print_differently() {
  Grid gr1(1, EMPTY);

  std::stringstream ss1;
  ss1 << gr1;

  Grid gr2(1);

  std::stringstream ss2;
  ss2 << gr2;

  bool ok = (ss2.str().compare(ss1.str()));

  return ok;
}

// Many dimensioned universe and empty.
/*! @verifies PPL-SPEC-001260 */
bool
multidimensional_empty_and_universe_print_differently() {
  Grid gr1(3, EMPTY);

  std::stringstream ss1;
  ss1 << gr1;

  Grid gr2(3);

  std::stringstream ss2;
  ss2 << gr2;

  bool ok = (ss2.str().compare(ss1.str()));

  return ok;
}

// Universe and empty, mixed dimensions.
/*! @verifies PPL-SPEC-001260 */
bool
mixed_dimension_empty_and_universe_print_differently() {
  Grid gr1(4, EMPTY);

  std::stringstream ss1;
  ss1 << gr1;

  Grid gr2(3);

  std::stringstream ss2;
  ss2 << gr2;

  bool ok = (ss2.str().compare(ss1.str()));

  return ok;
}

// Grids of same dimensions.
/*! @verifies PPL-SPEC-001260 */
bool
distinct_equal_dimension_grids_print_differently() {
  Variable A(0);
  Variable C(2);

  Grid gr1(4, EMPTY);
  gr1.add_grid_generator(grid_point(3*A + C));
  gr1.add_grid_generator(parameter(3*A));

  std::stringstream ss1;
  ss1 << gr1;

  Grid gr2(4);
  gr2.add_constraint(3*A == 0);

  std::stringstream ss2;
  ss2 << gr2;

  bool ok = (ss2.str().compare(ss1.str()));

  return ok;
}

// Grids of mixed dimensions.
/*! @verifies PPL-SPEC-001260 */
bool
distinct_mixed_dimension_grids_print_differently() {
  Variable A(0);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(3*A + C));
  gr1.add_grid_generator(parameter(3*A));

  std::stringstream ss1;
  ss1 << gr1;

  Grid gr2(4);
  gr2.add_constraint(3*A == 0);

  std::stringstream ss2;
  ss2 << gr2;

  bool ok = (ss2.str().compare(ss1.str()));

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(one_dimensional_empty_and_universe_print_differently);
  DO_TEST(multidimensional_empty_and_universe_print_differently);
  DO_TEST(mixed_dimension_empty_and_universe_print_differently);
  DO_TEST(distinct_equal_dimension_grids_print_differently);
  DO_TEST(distinct_mixed_dimension_grids_print_differently);
END_MAIN
