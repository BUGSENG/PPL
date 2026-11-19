/* Allocation-failure checks for Polyhedron cache ordering.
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
#include "polyhedroncachefixture.hh"

namespace {

/* @verifies PPL-SPEC-001318 */
NNC_Polyhedron
pending_generator_cache_source() {
  const Variable x(0), y(1);
  NNC_Polyhedron source(2);
  source.add_constraint(x + y > 1);
  source.add_constraint(x <= 3);
  source.add_constraint(y <= 2);
  (void)source.minimized_constraints();
  (void)source.minimized_generators();
  Partial_Function permutation;
  permutation.insert(0, 1);
  permutation.insert(1, 0);
  source.map_space_dimensions(permutation);
  source.add_generator(point(4 * x + 4 * y));
  return source;
}

/* @verifies PPL-SPEC-001318 */
C_Polyhedron
constraint_cache_source(bool pending_constraint) {
  const Variable x(0);
  C_Polyhedron source(2);
  source.add_constraint(x >= 0);
  source.add_constraint(x <= 3);
  (void)source.minimized_constraints();
  (void)source.minimized_generators();
  if (pending_constraint) {
    source.add_constraint(x <= 2);
    (void)source.minimized_generators();
  }
  Partial_Function permutation;
  permutation.insert(0, 1);
  permutation.insert(1, 0);
  source.map_space_dimensions(permutation);
  return source;
}

/*!
  \brief Check pending generator cache allocation preservation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001318
*/
bool
pending_generator_cache_allocation_preservation() {
  const auto operation = [](const NNC_Polyhedron& source,
                            const NNC_Polyhedron&, bool& completed) {
    (void)source.constraints();
    completed = true;
  };
  return Polyhedron_Cache_Fixture::frontier<bool>(
    "pending generator cache", pending_generator_cache_source, operation,
    [](bool completed) {
      return completed;
    });
}

/*!
  \brief Check constraint cache allocation preservation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001318
*/
bool
constraint_cache_allocation_preservation() {
  for (bool pending_constraint : {false, true}) {
    const auto make = [pending_constraint] {
      return constraint_cache_source(pending_constraint);
    };
    const auto operation = [](const C_Polyhedron& source,
                              const C_Polyhedron& peer, bool& equal) {
      equal = source == peer;
    };
    if (!Polyhedron_Cache_Fixture::frontier<bool>(
          pending_constraint ? "constraint cache from pending constraints"
                             : "constraint cache from generators",
          make, operation, [](bool equal) {
            return equal;
          })) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001318 */
C_Polyhedron
duplicate_pending_generator_cache_source() {
  const Variable x(0);
  C_Polyhedron source(2);
  source.add_constraint(x >= 0);
  source.add_constraint(x <= 3);
  (void)source.minimized_constraints();
  (void)source.minimized_generators();
  Partial_Function permutation;
  permutation.insert(0, 1);
  permutation.insert(1, 0);
  source.map_space_dimensions(permutation);
  source.add_generator(point());
  return source;
}

/*!
  \brief Check duplicate pending generator cache allocation preservation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001318
*/
bool
duplicate_pending_generator_cache_allocation_preservation() {
  const auto operation = [](const C_Polyhedron& source, const C_Polyhedron&,
                            bool& completed) {
    (void)source.constraints();
    completed = true;
  };
  return Polyhedron_Cache_Fixture::frontier<bool>(
    "duplicate pending generator cache",
    duplicate_pending_generator_cache_source, operation, [](bool completed) {
      return completed;
    });
}
} // namespace

BEGIN_MAIN
DO_TEST(pending_generator_cache_allocation_preservation);
DO_TEST(constraint_cache_allocation_preservation);
DO_TEST(duplicate_pending_generator_cache_allocation_preservation);
END_MAIN
