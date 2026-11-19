/* Octagonal coordinate-allocation failure cleanup.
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
#include "octagonalshapecoordinateoracle.hh"
#include "boxallocationfixture.hh"

namespace {

namespace M = Octagonal_Shape_Coordinate_Oracle;
namespace O = Octagonal_Shape_Value_Oracle;
/*!
  @verifies PPL-SPEC-001198
  @verifies PPL-SPEC-001199
  @verifies PPL-SPEC-001200
  @verifies PPL-SPEC-001201
  @verifies PPL-SPEC-001202
  @verifies PPL-SPEC-001203
  @verifies PPL-SPEC-001204
  @verifies PPL-SPEC-001205
*/
using Shape = Octagonal_Shape<mpq_class>;

/* @verifies PPL-SPEC-001202 */
struct Mapping {
  /* @verifies PPL-SPEC-001202 */
  bool
  has_empty_codomain() const {
    return false;
  }

  /* @verifies PPL-SPEC-001202 */
  dimension_type
  max_in_codomain() const {
    return 1;
  }

  /* @verifies PPL-SPEC-001202 */
  bool
  maps(dimension_type i, dimension_type& j) const {
    if (i == 1) {
      return false;
    }
    j = i == 0 ? 1 : 0;
    return true;
  }
};

/*!
  @verifies PPL-SPEC-001198
  @verifies PPL-SPEC-001199
  @verifies PPL-SPEC-001200
  @verifies PPL-SPEC-001201
  @verifies PPL-SPEC-001202
  @verifies PPL-SPEC-001203
  @verifies PPL-SPEC-001204
  @verifies PPL-SPEC-001205
*/
void
apply(unsigned operation, Shape& value, const Variables_Set& removed,
      const Mapping& mapping) {
  switch (operation) {
  case 0:
    value.add_space_dimensions_and_embed(2);
    break;
  case 1:
    value.add_space_dimensions_and_project(2);
    break;
  case 2:
    value.remove_space_dimensions(removed);
    break;
  case 3:
    value.remove_higher_space_dimensions(1);
    break;
  case 4:
    value.map_space_dimensions(mapping);
    break;
  case 5:
    value.expand_space_dimension(Variable(1), 2);
    break;
  case 6:
    value.fold_space_dimensions(removed, Variable(1));
    break;
  case 7:
    value.unconstrain(removed);
    break;
  default:
    value.unconstrain(Variable(1));
    break;
  }
}

/*!
  @verifies PPL-SPEC-001198
  @verifies PPL-SPEC-001199
  @verifies PPL-SPEC-001200
  @verifies PPL-SPEC-001201
  @verifies PPL-SPEC-001202
  @verifies PPL-SPEC-001203
  @verifies PPL-SPEC-001204
  @verifies PPL-SPEC-001205
*/
M::Hull
expected(unsigned operation, const M::Set& entry) {
  if (operation == 6) {
    return M::folded(entry, {0, 2}, 1);
  }
  const M::Set set = operation == 0   ? M::lift(entry, 2, false)
                     : operation == 1 ? M::lift(entry, 2, true)
                     : operation == 2 ? M::project(entry, {1})
                     : operation == 3 ? M::project(entry, {0})
                     : operation == 4 ? M::project(entry, {2, 0})
                     : operation == 5 ? M::expanded(entry, 1, 2)
                     : operation == 7 ? M::forget(entry, {1})
                                      : M::forget(entry, {0, 2});
  return M::O::from_rows(set.dimension, set.rows);
}

/*! @verifies PPL-SPEC-001198
    @verifies PPL-SPEC-001199
    @verifies PPL-SPEC-001200
    @verifies PPL-SPEC-001201
    @verifies PPL-SPEC-001202
    @verifies PPL-SPEC-001203
    @verifies PPL-SPEC-001204
    @verifies PPL-SPEC-001205 */
bool
allocation_failure_cleanup_and_successful_retry() {
  const std::vector<M::Linear> rows{
    {{1, 1, 0}, -1, 0}, {{0, 1, -1}, 2, 1}, {{0, 0, 1}, 2, 1}};
  const M::Set entry = M::model<mpq_class>(3, rows);
  const Shape original(O::constraints(3, rows));
  Variables_Set removed;
  removed.insert(Variable(0));
  removed.insert(Variable(2));
  const Mapping mapping;
  for (unsigned operation = 0; operation != 9; ++operation) {
    const auto result = expected(operation, entry);
    // Retained temporary-cache items have context lifetime, not call
    // lifetime. Acquire those items before observing operation-owned
    // allocations.
    {
      Shape warm(original);
      apply(operation, warm, removed, mapping);
      if (!M::matches(warm, result)) {
        return false;
      }
    }
    bool completed = false;
    for (long position = 0; position != 128; ++position) {
      {
        Shape value(original);
        {
          Box_Allocation::Observe observation;
          Box_Allocation::fail_after = position;
          try {
            apply(operation, value, removed, mapping);
            Box_Allocation::fail_after = -1;
            completed = true;
          } catch (const std::bad_alloc&) {
          }
          Box_Allocation::fail_after = -1;
        }
        if (completed && !M::matches(value, result)) {
          return false;
        }
      }
      if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
        return false;
      }
      if (completed) {
        break;
      }
    }
    if (!completed) {
      return false;
    }
    Shape retry(original);
    apply(operation, retry, removed, mapping);
    if (!M::matches(retry, result) || !M::matches(original, entry)) {
      return false;
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(allocation_failure_cleanup_and_successful_retry);
END_MAIN
