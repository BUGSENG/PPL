/* Test Pointset_Powerset<PH>::
          Pointset_Powerset(dimension_type, Degenerate_Element).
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

/*!
 * @verifies PPL-SPEC-001392
 */
bool
construct_zero_dimensional_empty_union() {
  Pointset_Powerset<C_Polyhedron> ps(0, EMPTY);

  bool ok = (ps.OK() && ps.is_empty() && ps.space_dimension() == 0);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001392
 */
bool
construct_zero_dimensional_universal_union() {
  Pointset_Powerset<C_Polyhedron> ps(0, UNIVERSE);

  bool ok = (ps.OK() && ps.is_universe() && ps.space_dimension() == 0);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001392
 */
bool
construct_positive_dimensional_empty_union() {
  Pointset_Powerset<C_Polyhedron> ps(4, EMPTY);

  bool ok = (ps.OK() && ps.is_empty() && ps.space_dimension() == 4);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001392
 */
bool
construct_positive_dimensional_universal_union() {
  Pointset_Powerset<C_Polyhedron> ps(4, UNIVERSE);

  bool ok = (ps.OK() && ps.is_universe() && ps.space_dimension() == 4);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001392
 */
bool
default_kind_constructs_positive_dimensional_universe() {
  Pointset_Powerset<C_Polyhedron> ps(4);

  bool ok = (ps.OK() && ps.is_universe() && ps.space_dimension() == 4);

  return ok;
}

// Construct powerset from zero dimension empty constraint system.
/*!
 * @verifies PPL-SPEC-001392
 */
bool
zero_dimensional_empty_constraints_construct_box_union() {
  Constraint_System cs = Constraint_System::zero_dim_empty();
  Pointset_Powerset<TBox> ps(cs);

  print_constraints(ps, "*** ps ***");

  return ps.OK();
}

/*!
 * @verifies PPL-SPEC-001392
 */
bool
empty_box_powerset_retains_requested_dimension() {
  Pointset_Powerset<TBox> pps_box(1, EMPTY);
  bool ok = (pps_box.space_dimension() == 1);
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(construct_zero_dimensional_empty_union);
  DO_TEST(construct_zero_dimensional_universal_union);
  DO_TEST(construct_positive_dimensional_empty_union);
  DO_TEST(construct_positive_dimensional_universal_union);
  DO_TEST(default_kind_constructs_positive_dimensional_universe);
  DO_TEST(zero_dimensional_empty_constraints_construct_box_union);
  DO_TEST(empty_box_powerset_retains_requested_dimension);
END_MAIN
