/* Test zero-dimensional mapping and projection of pending constraints.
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

namespace {

/* @verifies PPL-SPEC-001357 */
template <typename Domain>
bool
zero_dimension_identity() {
  const Partial_Function identity;
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    Domain value(0, kind);
    const Domain expected(0, kind);
    value.map_space_dimensions(identity);
    if (value.space_dimension() != 0 || !value.OK() || value != expected) {
      return false;
    }
    value.map_space_dimensions(identity);
    if (value.space_dimension() != 0 || !value.OK() || value != expected) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check empty mapping is an identity on both zero dimensional sets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001357
*/
bool
empty_mapping_is_an_identity_on_both_zero_dimensional_sets() {
  return zero_dimension_identity<C_Polyhedron>() &&
         zero_dimension_identity<NNC_Polyhedron>();
}

/* @verifies PPL-SPEC-001357 */
template <typename Domain>
bool
pending_closed_projection(dimension_type dimension, bool empty) {
  const Variable last(dimension - 1);
  Domain value(dimension);
  (void)value.minimized_generators();
  value.add_constraint(last >= 1);
  value.add_constraint(last <= (empty ? 0 : 2));
  std::ostringstream before;
  value.ascii_dump(before);
  if (before.str().find("+CP") == std::string::npos || !value.OK()) {
    return false;
  }
  // The existential projection onto no coordinates is {()} iff P is nonempty.
  const Partial_Function erase_all;
  value.map_space_dimensions(erase_all);
  const Domain expected(0, empty ? EMPTY : UNIVERSE);
  return value.space_dimension() == 0 && value.OK() && value == expected;
}

/* @verifies PPL-SPEC-001357 */
bool
pending_strict_projection(bool empty) {
  const Variable A(0);
  NNC_Polyhedron value(2);
  (void)value.minimized_generators();
  value.add_constraint(A > 0);
  if (empty) {
    value.add_constraint(A <= 0);
  } else {
    value.add_constraint(A < 1);
  }
  std::ostringstream before;
  value.ascii_dump(before);
  if (before.str().find("+CP") == std::string::npos || !value.OK()) {
    return false;
  }
  const Partial_Function erase_all;
  value.map_space_dimensions(erase_all);
  const NNC_Polyhedron expected(0, empty ? EMPTY : UNIVERSE);
  return value.space_dimension() == 0 && value.OK() && value == expected;
}

/*!
  \brief Check erasing every coordinate preserves pending emptiness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001357
*/
bool
erasing_every_coordinate_preserves_pending_emptiness() {
  for (const dimension_type dimension : {2U, 6U}) {
    for (bool empty : {false, true}) {
      if (!pending_closed_projection<C_Polyhedron>(dimension, empty) ||
          !pending_closed_projection<NNC_Polyhedron>(dimension, empty)) {
        return false;
      }
    }
  }
  return pending_strict_projection(false) && pending_strict_projection(true);
}

} // namespace

BEGIN_MAIN
DO_TEST(empty_mapping_is_an_identity_on_both_zero_dimensional_sets);
DO_TEST(erasing_every_coordinate_preserves_pending_emptiness);
END_MAIN
