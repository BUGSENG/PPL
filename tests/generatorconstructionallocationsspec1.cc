/* Generator-constructor allocation bounds and failure cleanup.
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
#include "generatorconstructionfixture.hh"
#include "boxallocationfixture.hh"
#include <optional>

namespace {
namespace G = Generator_Construction_Fixture;

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001162
*/
template<class Shape>
long allocation_count(unsigned n, const Generator_System* gs) {
  std::optional<Shape> value;
  const long limit = 1L << 20;
  long count;
  {
    Box_Allocation::Observe observe;
    Box_Allocation::fail_after = limit;
    if (gs) value.emplace(*gs);
    else value.emplace(n, UNIVERSE);
    count = limit - Box_Allocation::fail_after;
    Box_Allocation::fail_after = -1;
  }
  value.reset();
  return Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0
    ? -1 : count;
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001162
*/
template<class Shape>
bool allocation_cases() {
  for (unsigned n : {63u, 64u, 65u}) {
    const auto model = G::points(n, 1, true);
    auto sparse = G::system(n, SPARSE, model);
    auto dense = G::system(n, DENSE, model);
    // Warm existing numeric temporary pools before observing owned allocations.
    { Shape warm(sparse); Shape other(dense); }
    const long storage = allocation_count<Shape>(n, nullptr);
    const long dense_calls = allocation_count<Shape>(n, &dense);
    const long sparse_calls = allocation_count<Shape>(n, &sparse);
    const long allowance = n >= 64 &&
      std::is_lvalue_reference_v<Coefficient_traits::const_reference> ? 1 : 0;
    if (storage < 0 || dense_calls < 0 || sparse_calls < 0 ||
        dense_calls > storage || sparse_calls > storage + allowance)
      return false;
  }
  const auto model = G::points(64, 1, true);
  auto gs = G::system(64, SPARSE, model);
  const auto before = G::record(gs);
  { Shape warm(gs); }
  const long sites = allocation_count<Shape>(64, &gs);
  if (sites < 0) return false;
  for (long position = 0; position <= sites; ++position) {
    bool completed = false, injected = false;
    {
      Box_Allocation::Observe observe;
      Box_Allocation::fail_after = position;
      try { Shape value(gs); completed = true; }
      catch (const std::bad_alloc&) { injected = true; }
      Box_Allocation::fail_after = -1;
    }
    if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0 ||
        G::record(gs) != before ||
        completed != (position == sites) || injected != (position < sites))
      return false;
  }
  return true;
}


/*! @verifies PPL-SPEC-001072 */
bool
bd_generator_point_boundary_profiles() {
  return G::point_cases<BD_Shape<double>>() &&
         G::point_cases<BD_Shape<std::int64_t>>();
}

/*! @verifies PPL-SPEC-001072 */
bool
bd_generator_point_allocation_cleanup() {
  return allocation_cases<BD_Shape<mpq_class>>() &&
         allocation_cases<BD_Shape<double>>() &&
         allocation_cases<BD_Shape<std::int64_t>>();
}


/*! @verifies PPL-SPEC-001162 */
bool
octagonal_generator_point_boundary_profiles() {
  return G::point_cases<Octagonal_Shape<double>>() &&
         G::point_cases<Octagonal_Shape<std::int64_t>>();
}

/*! @verifies PPL-SPEC-001162 */
bool
octagonal_generator_point_allocation_cleanup() {
  return allocation_cases<Octagonal_Shape<mpq_class>>() &&
         allocation_cases<Octagonal_Shape<double>>() &&
         allocation_cases<Octagonal_Shape<std::int64_t>>();
}


/*! @verifies PPL-SPEC-001072 */
bool
bd_generator_direction_boundary_profiles() {
  return G::direction_cases<BD_Shape<double>>() &&
         G::direction_cases<BD_Shape<std::int64_t>>();
}


/*! @verifies PPL-SPEC-001162 */
bool
octagonal_generator_direction_boundary_profiles() {
  return G::direction_cases<Octagonal_Shape<double>>() &&
         G::direction_cases<Octagonal_Shape<std::int64_t>>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(bd_generator_point_boundary_profiles);
  DO_TEST(bd_generator_point_allocation_cleanup);
  DO_TEST(octagonal_generator_point_boundary_profiles);
  DO_TEST(octagonal_generator_point_allocation_cleanup);
  DO_TEST(bd_generator_direction_boundary_profiles);
  DO_TEST(octagonal_generator_direction_boundary_profiles);
END_MAIN
