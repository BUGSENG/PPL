/* Test Grid_Generator IO operators.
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

// Point.
/*! @verifies PPL-SPEC-001260 */
bool
equivalent_points_have_identical_text() {
  std::stringstream ss1;
  ss1 << grid_point();

  std::stringstream ss2;
  ss2 << Grid_Generator::zero_dim_point();

  bool ok = (!ss2.str().compare(ss1.str()));

  return ok;
}

// Point type.
/*! @verifies PPL-SPEC-001260 */
bool
point_kind_text_is_coordinate_independent() {
  std::stringstream ss1;
  ss1 << grid_point().type();

  std::stringstream ss2;
  ss2 << Grid_Generator::zero_dim_point().type();

  bool ok = (!ss2.str().compare(ss1.str()));

  return ok;
}

// Parameter type.
/*! @verifies PPL-SPEC-001260 */
bool
parameter_kind_text_is_coordinate_independent() {
  Variable A(0);
  Variable B(1);

  std::stringstream ss1;
  ss1 << parameter(B).type();

  std::stringstream ss2;
  ss2 << parameter(A).type();

  bool ok = (!ss2.str().compare(ss1.str()));

  return ok;
}

// Line type.
/*! @verifies PPL-SPEC-001260 */
bool
line_kind_text_is_scale_independent() {
  Variable A(0);
  Variable B(1);

  std::stringstream ss1;
  ss1 << grid_line(2*A).type();

  std::stringstream ss2;
  ss2 << grid_line(3*A).type();

  bool ok = (!ss2.str().compare(ss1.str()));

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(equivalent_points_have_identical_text);
  DO_TEST(point_kind_text_is_coordinate_independent);
  DO_TEST(parameter_kind_text_is_coordinate_independent);
  DO_TEST(line_kind_text_is_scale_independent);
END_MAIN
