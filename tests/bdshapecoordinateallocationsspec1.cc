/* Bounded-difference coordinate-allocation failure cleanup.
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
#include "bdshapecoordinateoracle.hh"
#include "boxallocationfixture.hh"

namespace {

namespace O = BD_Shape_Coordinate_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001655
*/
using B = BD_Shape<mpq_class>;

/* @verifies PPL-SPEC-001106 */
struct Map {
  /* @verifies PPL-SPEC-001106 */
  bool
  has_empty_codomain() const {
    return false;
  }

  /* @verifies PPL-SPEC-001106 */
  dimension_type
  max_in_codomain() const {
    return 1;
  }

  /* @verifies PPL-SPEC-001106 */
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
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
bool
operation(unsigned which, B& value, const B& other,
          const Variables_Set& removed, const Map& map) {
  if (which == 0) {
    value.add_space_dimensions_and_embed(2);
  } else if (which == 1) {
    value.add_space_dimensions_and_project(2);
  } else if (which == 2) {
    value.concatenate_assign(other);
  } else if (which == 3) {
    value.remove_space_dimensions(removed);
  } else if (which == 4) {
    value.remove_higher_space_dimensions(1);
  } else if (which == 5) {
    value.map_space_dimensions(map);
  } else if (which == 6) {
    value.expand_space_dimension(Variable(1), 2);
  } else {
    value.fold_space_dimensions(removed, Variable(1));
  }
  return true;
}

/*! @verifies PPL-SPEC-001102
    @verifies PPL-SPEC-001103
    @verifies PPL-SPEC-001104
    @verifies PPL-SPEC-001105
    @verifies PPL-SPEC-001106
    @verifies PPL-SPEC-001107
    @verifies PPL-SPEC-001108 */
bool
coordinate_allocation_cleanup_and_retry() {
  const std::vector<O::Linear> rows{
    {{1, -1, 0}, -1, 0}, {{0, 1, -1}, -2, 1}, {{0, 0, 1}, 2, 1}};
  const O::Set source = O::model(3, rows);
  const B original(V::constraints(3, rows)), other(V::constraints(3, rows));
  Variables_Set removed;
  removed.insert(Variable(0));
  removed.insert(Variable(2));
  const Map map;
  for (unsigned which = 0; which != 8; ++which) {
    const auto expected = which == 0   ? O::hull(O::lift(source, 2, false))
                          : which == 1 ? O::hull(O::lift(source, 2, true))
                          : which == 2 ? O::hull(O::product(source, source))
                          : which == 3 ? O::hull(O::project(source, {1}))
                          : which == 4 ? O::hull(O::project(source, {0}))
                          : which == 5 ? O::hull(O::project(source, {2, 0}))
                          : which == 6 ? O::hull(O::expanded(source, 1, 2))
                                       : O::folded(source, {0, 2}, 1);
    bool completed = false;
    for (long position = 0; position != 128; ++position) {
      {
        B value = original;
        {
          Box_Allocation::Observe observation;
          Box_Allocation::fail_after = position;
          try {
            operation(which, value, other, removed, map);
            Box_Allocation::fail_after = -1;
            completed = true;
          } catch (const std::bad_alloc&) {
          }
          Box_Allocation::fail_after = -1;
        }
        if (completed && !C::matches(value, expected)) {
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
  }
  return C::matches(other, O::hull(source));
}
/*! @verifies PPL-SPEC-001102 Checks allocation failures when extending an
    existing reduction cache, retaining ownership and the unchanged source.
    @verifies PPL-SPEC-001655 */
bool
reduced_embedding_allocation_cleanup() {
  B source(3);
  source.add_constraint(Variable(0) >= -2);
  source.add_constraint(Variable(1) - Variable(0) <= 1);
  (void)source.minimized_constraints();
  const std::string saved = [&] { std::ostringstream s; source.ascii_dump(s); return s.str(); }();
  B expected(5);
  expected.add_constraint(Variable(0) >= -2);
  expected.add_constraint(Variable(1) - Variable(0) <= 1);
  bool completed = false;
  for (long position = 0; position != 128; ++position) {
    {
      B value(source);
      {
        Box_Allocation::Observe observation;
        Box_Allocation::fail_after = position;
        try {
          value.add_space_dimensions_and_embed(2);
          completed = true;
        } catch (const std::bad_alloc&) {
        }
        Box_Allocation::fail_after = -1;
      }
      if (completed && (!value.OK() || value != expected)) return false;
    }
    if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0)
      return false;
    if (completed) break;
  }
  std::ostringstream after;
  source.ascii_dump(after);
  return completed && saved == after.str();
}

} // namespace

BEGIN_MAIN
DO_TEST(coordinate_allocation_cleanup_and_retry);
DO_TEST(reduced_embedding_allocation_cleanup);
END_MAIN
