/* Test ambient dimensions of row-empty input systems.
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
#include <initializer_list>

namespace {

/*!
  \brief Check oversized empty constraint systems are rejected.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
*/
bool
oversized_empty_constraint_systems_are_rejected() {
  bool all = true;
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      for (bool recycle : {false, true}) {
        TBD_Shape actual(dim, kind);
        Constraint_System source;
        source.set_space_dimension(dim + 1);
        bool caught = false;
        try {
          if (recycle) {
            actual.add_recycled_constraints(source);
          } else {
            actual.add_constraints(source);
          }
        } catch (const std::invalid_argument&) {
          caught = true;
        }
        nout << "constraints dim=" << dim << " empty=" << (kind == EMPTY)
             << " recycle=" << recycle << " rejected=" << caught << std::endl;
        all = caught && all;
      }
    }
  }
  return all;
}

/*!
  \brief Check oversized empty congruence systems are rejected.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
*/
bool
oversized_empty_congruence_systems_are_rejected() {
  bool all = true;
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      for (bool recycle : {false, true}) {
        TBD_Shape actual(dim, kind);
        Congruence_System source;
        source.set_space_dimension(dim + 1);
        bool caught = false;
        try {
          if (recycle) {
            actual.add_recycled_congruences(source);
          } else {
            actual.add_congruences(source);
          }
        } catch (const std::invalid_argument&) {
          caught = true;
        }
        nout << "congruences dim=" << dim << " empty=" << (kind == EMPTY)
             << " recycle=" << recycle << " rejected=" << caught << std::endl;
        all = caught && all;
      }
    }
  }
  return all;
}
} // namespace

BEGIN_MAIN
DO_TEST(oversized_empty_constraint_systems_are_rejected);
DO_TEST(oversized_empty_congruence_systems_are_rejected);
END_MAIN
