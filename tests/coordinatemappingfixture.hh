/* Coordinate-remapping value, query and allocation fixtures.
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

#ifndef PPL_coordinatemappingfixture_hh
#define PPL_coordinatemappingfixture_hh 1

#include "boxallocationfixture.hh"
#include <array>
#include <cfenv>
#include <sstream>
#include <type_traits>

namespace Coordinate_Mapping_Fixture {

/* @verifies PPL-SPEC-000966
   @verifies PPL-SPEC-001106
   @verifies PPL-SPEC-001202
   @verifies PPL-SPEC-001300
   @verifies PPL-SPEC-001357 */
struct Query_Failure {};

//! A stable partial injection with query-order, multiplicity and failure checks.
/* @verifies PPL-SPEC-000966
   @verifies PPL-SPEC-001106
   @verifies PPL-SPEC-001202
   @verifies PPL-SPEC-001300
   @verifies PPL-SPEC-001357 */
struct Map {
  std::array<int, 128> image;
  dimension_type size, extent = 0;
  mutable std::array<unsigned, 128> lookups{};
  mutable unsigned phase = 0, queries = 0;
  mutable bool valid = true;
  bool once;
  int fail_at = -1;

  /* @verifies PPL-SPEC-000966
     @verifies PPL-SPEC-001106
     @verifies PPL-SPEC-001202
     @verifies PPL-SPEC-001300
     @verifies PPL-SPEC-001357 */
  Map(dimension_type n, unsigned kind, bool at_most_once = false)
    : size(n), once(at_most_once) {
    image.fill(-1);
    for (dimension_type i = 0; i < n; ++i) {
      if (kind == 6 || (kind == 5 && i % 2 != 0)) {
        continue;
      }
      dimension_type j = i;
      if (kind == 1) {
        j = n - 1 - i;
      } else if (kind == 2) {
        j = (i + 1) % n;
      } else if (n > 1 && kind == 3) {
        j = i == n - 2 ? n - 1 : i == n - 1 ? n - 2 : i;
      } else if (n > 1 && kind == 4) {
        j = i == 0 ? 1 : i == 1 ? 0 : i;
      } else if (kind == 5) {
        j = i / 2;
      } else if (n > 1 && kind == 7) {
        const dimension_type middle = (n - 2) / 2;
        j = i == middle ? middle + 1 : i == middle + 1 ? middle : i;
      }
      image[i] = static_cast<int>(j);
      extent = std::max(extent, j + 1);
    }
  }

  /* @verifies PPL-SPEC-000966
     @verifies PPL-SPEC-001106
     @verifies PPL-SPEC-001202
     @verifies PPL-SPEC-001300
     @verifies PPL-SPEC-001357 */
  void query() const {
    if (static_cast<int>(queries++) == fail_at) {
      throw Query_Failure();
    }
  }

  /* @verifies PPL-SPEC-000966
     @verifies PPL-SPEC-001106
     @verifies PPL-SPEC-001202
     @verifies PPL-SPEC-001300
     @verifies PPL-SPEC-001357 */
  bool has_empty_codomain() const {
    valid &= phase == 0;
    phase = 1;
    query();
    return extent == 0;
  }

  /* @verifies PPL-SPEC-000966
     @verifies PPL-SPEC-001106
     @verifies PPL-SPEC-001202
     @verifies PPL-SPEC-001300
     @verifies PPL-SPEC-001357 */
  dimension_type max_in_codomain() const {
    valid &= phase == 1 && extent != 0;
    phase = 2;
    query();
    return extent - 1;
  }

  /* @verifies PPL-SPEC-000966
     @verifies PPL-SPEC-001106
     @verifies PPL-SPEC-001202
     @verifies PPL-SPEC-001300
     @verifies PPL-SPEC-001357 */
  bool maps(dimension_type i, dimension_type& j) const {
    valid &= phase == 2 && i < size;
    if (i >= size) {
      return false;
    }
    valid &= !once || lookups[i] == 0;
    ++lookups[i];
    query();
    if (image[i] < 0) {
      return false;
    }
    j = image[i];
    return true;
  }
};

template <typename P>
constexpr bool once = std::is_same_v<P, Grid>;

//! Build a literal Cartesian oracle, independently of the remapping operation.
/* @verifies PPL-SPEC-000966
   @verifies PPL-SPEC-001106
   @verifies PPL-SPEC-001202
   @verifies PPL-SPEC-001300
   @verifies PPL-SPEC-001357 */
template <typename P>
P literal(dimension_type n, unsigned pattern, const Map* map = nullptr) {
  const dimension_type dimension = map ? map->extent : n;
  P value(dimension, pattern == 1 || (pattern == 4 && (map || n == 0))
                       ? EMPTY : UNIVERSE);
  if (pattern == 1 || (pattern == 4 && (map || n == 0))) {
    return value;
  }
  if (pattern == 4) {
    if constexpr (std::is_same_v<P, Grid>) {
      value.add_constraint(Variable(0) == 0);
      value.add_constraint(Variable(0) == 1);
    } else {
      value.add_constraint(Variable(0) <= -1);
      value.add_constraint(Variable(0) >= 0);
    }
    return value;
  }
  for (dimension_type i = 0; i < n; ++i) {
    const int j = map ? map->image[i] : static_cast<int>(i);
    if (j < 0) {
      continue;
    }
    const Variable variable(j);
    if (pattern == 2 || (pattern == 3 && i % 2 == 0)) {
      value.add_constraint(2 * variable == static_cast<int>(i % 3) - 1);
    } else if (pattern == 3) {
      if constexpr (!std::is_same_v<P, Grid>) {
        value.add_constraint(variable >= -2);
        value.add_constraint(variable <= 3);
      }
    }
  }
  return value;
}

/* @verifies PPL-SPEC-000966
   @verifies PPL-SPEC-001106
   @verifies PPL-SPEC-001202
   @verifies PPL-SPEC-001300
   @verifies PPL-SPEC-001357 */
template <typename P>
void cache(P& value) {
  if constexpr (std::is_same_v<P, Grid>) {
    (void) value.minimized_congruences();
    (void) value.minimized_grid_generators();
  } else {
    (void) value.minimized_constraints();
  }
}

/* @verifies PPL-SPEC-000966
   @verifies PPL-SPEC-001106
   @verifies PPL-SPEC-001202
   @verifies PPL-SPEC-001300
   @verifies PPL-SPEC-001357 */
template <typename P>
std::string dump(const P& value) {
  std::ostringstream stream;
  value.ascii_dump(stream);
  return stream.str();
}

//! Check identity semantics, cache preservation and already-owned capacity.
/* @verifies PPL-SPEC-000966
   @verifies PPL-SPEC-001106
   @verifies PPL-SPEC-001202
   @verifies PPL-SPEC-001300
   @verifies PPL-SPEC-001357 */
template <typename P>
bool identities() {
  for (dimension_type n : {1U, 2U, 6U, 64U, 128U}) {
    for (unsigned history = 0; history != 3; ++history) {
      P value(n);
      if (history == 1) {
        P copy(value);
        using std::swap;
        swap(value, copy);
      } else if (history == 2) {
        value.add_space_dimensions_and_embed(n);
        value.remove_higher_space_dimensions(n);
      }
      (void) value.is_empty();
      const std::string before = dump(value);
      const auto bytes = value.external_memory_in_bytes();
      const Map map(n, 0, once<P>);
      const int rounding = std::fegetround();
      const int flags = std::fetestexcept(FE_ALL_EXCEPT);
      value.map_space_dimensions(map);
      if (std::fegetround() != rounding ||
          std::fetestexcept(FE_ALL_EXCEPT) != flags || !map.valid ||
          dump(value) != before || value.external_memory_in_bytes() != bytes ||
          value != P(n) || !value.OK()) {
        return false;
      }
      for (dimension_type i = 0; i < n; ++i) {
        if (map.lookups[i] != 1) {
          return false;
        }
      }
    }
  }
  for (unsigned cached = 0; cached != 2; ++cached) {
    P value = literal<P>(6, 2);
    if (cached) {
      cache(value);
    }
    (void) value.is_empty();
    const std::string before = dump(value);
    const Map map(6, 0, once<P>);
    value.map_space_dimensions(map);
    if (!map.valid || dump(value) != before || value != literal<P>(6, 2)) {
      return false;
    }
    value.add_constraint(Variable(0) == 1);
    if (!value.is_empty()) {
      return false;
    }
  }
  return true;
}

//! Compare identity, permutations and projections with literal factor oracles.
/* @verifies PPL-SPEC-000966
   @verifies PPL-SPEC-001106
   @verifies PPL-SPEC-001202
   @verifies PPL-SPEC-001300
   @verifies PPL-SPEC-001357 */
template <typename P>
bool fallback_values() {
  for (dimension_type n : {0U, 1U, 2U, 6U}) {
    for (unsigned pattern = 0; pattern != 5; ++pattern) {
      for (unsigned cached = 0; cached != 2; ++cached) {
        for (unsigned kind = 0; kind != 8; ++kind) {
          P value = literal<P>(n, pattern);
          if (cached) {
            cache(value);
          }
          const Map map(n, kind, once<P>);
          const auto image = map.image;
          const P expected = literal<P>(n, pattern, &map);
          value.map_space_dimensions(map);
          if (!map.valid || map.image != image || value != expected ||
              value.space_dimension() != map.extent || !value.OK() ||
              (n == 0 && map.queries != 0) ||
              (n != 0 && map.extent == 0 && map.queries != 1)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

//! Inject each query exception and check propagation, replacement and cleanup.
/* @verifies PPL-SPEC-000966
   @verifies PPL-SPEC-001106
   @verifies PPL-SPEC-001202
   @verifies PPL-SPEC-001300
   @verifies PPL-SPEC-001357 */
template <typename P>
bool query_failures() {
  P original = literal<P>(6, 3);
  cache(original);
  for (unsigned kind : {0U, 3U, 4U, 5U, 6U}) {
    Map successful(6, kind, once<P>);
    {
      P value(original);
      value.map_space_dimensions(successful);
      if (!successful.valid) {
        return false;
      }
    }
    for (unsigned failure = 0; failure < successful.queries; ++failure) {
      Map map(6, kind, once<P>);
      map.fail_at = static_cast<int>(failure);
      bool caught = false, valid = true;
      {
        Box_Allocation::Observe observe;
        P value(original);
        try {
          value.map_space_dimensions(map);
        } catch (const Query_Failure&) {
          caught = true;
          value = original;
          valid = value == original && value.OK();
        }
      }
      if (!caught || !valid || !map.valid || Box_Allocation::exhausted ||
          Box_Allocation::live_bytes() != 0) {
        return false;
      }
    }
  }
  return true;
}

//! Make any temporary C++ allocation fail during a verified identity mapping.
/* @verifies PPL-SPEC-000966
   @verifies PPL-SPEC-001106
   @verifies PPL-SPEC-001202
   @verifies PPL-SPEC-001300
   @verifies PPL-SPEC-001357 */
template <typename P>
bool allocation_free_identity() {
  for (dimension_type n : {1U, 6U, 64U, 128U}) {
    P value(n);
    const Map map(n, 0, once<P>);
    bool completed = false;
    {
      Box_Allocation::Observe observe;
      Box_Allocation::fail_after = 0;
      try {
        value.map_space_dimensions(map);
        completed = true;
      } catch (const std::bad_alloc&) {
      }
      Box_Allocation::fail_after = -1;
    }
    if (!completed || !map.valid || value != P(n) || !value.OK() ||
        Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
      return false;
    }
  }
  return true;
}

} // namespace Coordinate_Mapping_Fixture
#endif // !defined(PPL_coordinatemappingfixture_hh)
