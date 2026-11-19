/* Bounded-difference coordinate operations with independent rational models.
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
#include <cstdint>
#include <functional>

namespace {

namespace O = BD_Shape_Coordinate_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using O::Set;
using O::Linear;
/*!
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
using B = BD_Shape<mpq_class>;

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
template <typename T>
constexpr unsigned
cache_states() {
  return std::is_same<T, mpq_class>::value ? 3 : 1;
}

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
template <typename T>
constexpr unsigned
largest_dimension() {
  return std::is_same<T, mpq_class>::value ? 3 : 2;
}

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
template <typename T>
std::string
record(const T& x) {
  std::ostringstream out;
  x.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
template <typename T>
std::vector<std::vector<Linear>>
input_systems(unsigned n) {
  auto result = O::systems(n);
  if constexpr (!std::is_same<T, mpq_class>::value) {
    result.erase(std::remove_if(result.begin(), result.end(),
                                [](const auto& rows) {
                                  for (const auto& r : rows) {
                                    for (int a : r.a) {
                                      if (a != 0 && a != 1 && a != -1) {
                                        return true;
                                      }
                                    }
                                  }
                                  return false;
                                }),
                 result.end());
  }
  if constexpr (!std::numeric_limits<T>::is_integer) {
    if (n > 1) {
      std::vector<int> a(n);
      a[0] = 2;
      a[1] = -2;
      result.push_back({{a, -1, 0}});
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
template <typename T>
BD_Shape<T>
make(unsigned n, const std::vector<Linear>& rows, unsigned cache) {
  BD_Shape<T> result(V::constraints(n, rows));
  if (cache == 1) {
    (void)result.constraints();
  }
  if (cache == 2) {
    (void)result.minimized_constraints();
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
template <typename T>
bool
matches(const BD_Shape<T>& actual, const Set& expected) {
  return C::matches(actual, O::hull(expected));
}

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
std::vector<unsigned>
survivor_order(unsigned n, unsigned removed) {
  std::vector<unsigned> result;
  for (unsigned i = 0; i < n; ++i) {
    if (!(removed & (1U << i))) {
      result.push_back(i);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
Variables_Set
selection(unsigned n, unsigned mask) {
  Variables_Set result;
  for (unsigned i = 0; i < n; ++i) {
    if (mask & (1U << i)) {
      result.insert(Variable(i));
    }
  }
  return result;
}

/*! @verifies PPL-SPEC-001102 */
template <typename T>
bool
free_extensions_type() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& rows : input_systems<T>(n)) {
      for (unsigned cache = 0; cache != cache_states<T>(); ++cache) {
        for (unsigned count = 0; count != 3; ++count) {
          auto value = make<T>(n, rows, cache);
          const Set entry = O::model(n, rows);
          if (!matches(value, entry)) {
            return false;
          }
          value.add_space_dimensions_and_embed(count);
          if (!matches(value, O::lift(entry, count, false))) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001103 */
template <typename T>
bool
zero_extensions_type() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& rows : input_systems<T>(n)) {
      for (unsigned cache = 0; cache != cache_states<T>(); ++cache) {
        for (unsigned count = 0; count != 3; ++count) {
          auto value = make<T>(n, rows, cache);
          const Set entry = O::model(n, rows);
          value.add_space_dimensions_and_project(count);
          if (!matches(value, O::lift(entry, count, true))) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001104 */
template <typename T>
bool
ordered_products_type() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (unsigned m = 0; m <= 2; ++m) {
      for (const auto& left : input_systems<T>(n)) {
        for (const auto& right : input_systems<T>(m)) {
          for (unsigned cache = 0; cache != cache_states<T>(); ++cache) {
            auto value = make<T>(n, left, cache);
            const auto other = make<T>(m, right, cache);
            const auto before = O::model(m, right).rows;
            value.concatenate_assign(other);
            if (!matches(value,
                         O::product(O::model(n, left), O::model(m, right))) ||
                !C::subset(m, before, C::observe(other.constraints())) ||
                !C::subset(m, C::observe(other.constraints()), before)) {
              return false;
            }
          }
        }
      }
    }
  }
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& rows : input_systems<T>(n)) {
      auto value = make<T>(n, rows, 0);
      value.concatenate_assign(value);
      if (!matches(value, O::product(O::model(n, rows), O::model(n, rows)))) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001105 */
template <typename T>
bool
projections_type() {
  for (unsigned n = 0; n <= largest_dimension<T>(); ++n) {
    for (const auto& rows : input_systems<T>(n)) {
      for (unsigned cache = 0; cache != cache_states<T>(); ++cache) {
        const Set entry = O::model(n, rows);
        for (unsigned mask = 0; mask != (1U << n); ++mask) {
          auto value = make<T>(n, rows, cache);
          const auto vars = selection(n, mask);
          const auto before = record(vars);
          value.remove_space_dimensions(vars);
          if (!matches(value, O::project(entry, survivor_order(n, mask))) ||
              record(vars) != before) {
            return false;
          }
        }
        for (unsigned count = 0; count <= n; ++count) {
          auto value = make<T>(n, rows, cache);
          value.remove_higher_space_dimensions(count);
          std::vector<unsigned> order;
          for (unsigned i = 0; i < count; ++i) {
            order.push_back(i);
          }
          if (!matches(value, O::project(entry, order))) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001106
*/
struct Mapping {
  std::vector<unsigned> inverse;
  mutable std::vector<char> queries;

  /*!
    @verifies PPL-SPEC-001106
  */
  bool
  has_empty_codomain() const {
    queries.push_back('E');
    return inverse.empty();
  }

  /*!
    @verifies PPL-SPEC-001106
  */
  dimension_type
  max_in_codomain() const {
    queries.push_back('X');
    return inverse.size() - 1;
  }

  /*!
    @verifies PPL-SPEC-001106
  */
  bool
  maps(dimension_type source, dimension_type& target) const {
    queries.push_back('M');
    const auto p = std::find(inverse.begin(), inverse.end(), source);
    if (p == inverse.end()) {
      return false;
    }
    target = p - inverse.begin();
    return true;
  }

  /*!
    @verifies PPL-SPEC-001106
  */
  bool
  protocol(unsigned n) const {
    if (!n) {
      return queries.empty();
    }
    if (queries.empty() || queries[0] != 'E') {
      return false;
    }
    if (inverse.empty()) {
      return queries.size() == 1;
    }
    return queries.size() >= 2 && queries[1] == 'X' &&
           std::all_of(queries.begin() + 2, queries.end(), [](char c) {
             return c == 'M';
           });
  }
};

/*! @verifies PPL-SPEC-001106 */
template <typename T>
bool
mappings_type() {
  for (unsigned n = 0; n <= largest_dimension<T>(); ++n) {
    for (const auto& rows : input_systems<T>(n)) {
      for (unsigned mask = 0; mask != (1U << n); ++mask) {
        auto order = survivor_order(n, ((1U << n) - 1) ^ mask);
        do {
          for (unsigned cache = 0; cache != cache_states<T>(); ++cache) {
            auto value = make<T>(n, rows, cache);
            Mapping map{order, {}};
            value.map_space_dimensions(map);
            if (!matches(value, O::project(O::model(n, rows), order)) ||
                map.inverse != order || !map.protocol(n)) {
              return false;
            }
          }
        } while (std::next_permutation(order.begin(), order.end()));
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001106
*/
struct Mapping_Failure {};

/*!
  @verifies PPL-SPEC-001106
*/
struct Throwing_Mapping : Mapping {
  unsigned stage;
  unsigned throw_at = 0;
  mutable unsigned calls = 0;

  /*!
    @verifies PPL-SPEC-001106
  */
  bool
  has_empty_codomain() const {
    if (stage == 0) {
      throw Mapping_Failure();
    }
    return Mapping::has_empty_codomain();
  }

  /*!
    @verifies PPL-SPEC-001106
  */
  dimension_type
  max_in_codomain() const {
    if (stage == 1) {
      throw Mapping_Failure();
    }
    return Mapping::max_in_codomain();
  }

  /*!
    @verifies PPL-SPEC-001106
  */
  bool
  maps(dimension_type i, dimension_type& j) const {
    if (stage == 2 && calls++ == throw_at) {
      throw Mapping_Failure();
    }
    return Mapping::maps(i, j);
  }
};

/*! @verifies PPL-SPEC-001106 */
bool
mapping_query_failures() {
  const std::vector<Linear> rows{{{1, -1, 0}, -1, 0}, {{0, 1, -1}, -2, 1}};
  const B original(V::constraints(3, rows));
  for (unsigned stage = 0; stage != 3; ++stage) {
    B value = original;
    Throwing_Mapping map{{{2, 0, 1}, {}}, stage};
    bool propagated = false;
    try {
      value.map_space_dimensions(map);
    } catch (const Mapping_Failure&) {
      propagated = true;
    }
    if (!propagated || map.inverse != std::vector<unsigned>({2, 0, 1}) ||
        !matches(value, O::model(3, rows))) {
      return false;
    }
    value = original;
    Mapping recovery{{2, 0, 1}, {}};
    value.map_space_dimensions(recovery);
    if (!matches(value, O::project(O::model(3, rows), {2, 0, 1}))) {
      return false;
    }
  }
  for (unsigned position = 1; position != 9; ++position) {
    B value = original;
    Throwing_Mapping map{{{2, 0, 1}, {}}, 2, position, 0};
    bool propagated = false;
    try {
      value.map_space_dimensions(map);
    } catch (const Mapping_Failure&) {
      propagated = true;
    }
    if (!propagated || map.inverse != std::vector<unsigned>({2, 0, 1})) {
      return false;
    }
    value = original;
    Mapping recovery{{2, 0, 1}, {}};
    value.map_space_dimensions(recovery);
    if (!matches(value, O::project(O::model(3, rows), {2, 0, 1}))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001107 */
template <typename T>
bool
expansion_type() {
  for (unsigned n = 1; n <= largest_dimension<T>(); ++n) {
    for (const auto& rows : input_systems<T>(n)) {
      for (unsigned axis = 0; axis < n; ++axis) {
        for (unsigned replicas = 0; replicas <= 2; ++replicas) {
          for (unsigned cache = 0; cache != cache_states<T>(); ++cache) {
            auto value = make<T>(n, rows, cache);
            const Set entry = O::model(n, rows);
            value.expand_space_dimension(Variable(axis), replicas);
            const Set expected = O::expanded(entry, axis, replicas);
            if (!matches(value, expected) ||
                !C::subset(n + replicas,
                           O::expanded(entry, axis, replicas, true).rows,
                           C::observe(value.constraints()))) {
              return false;
            }
          }
        }
      }
    }
  }
  const std::vector<Linear> interval{{{1}, 0, 1}, {{-1}, 2, 1}};
  auto independent = make<T>(1, interval, 0);
  independent.expand_space_dimension(Variable(0), 2);
  const Set observed{3, C::observe(independent.constraints())};
  return O::member(observed, {0, 1, 2}) && O::member(observed, {2, 0, 1}) &&
         !O::member(observed, {0, 3, 1});
}

/*! @verifies PPL-SPEC-001108 */
template <typename T>
bool
folding_type() {
  for (unsigned n = 1; n <= largest_dimension<T>(); ++n) {
    for (const auto& rows : input_systems<T>(n)) {
      for (unsigned dest = 0; dest < n; ++dest) {
        for (unsigned mask = 0; mask != (1U << n); ++mask) {
          if (!(mask & (1U << dest))) {
            for (unsigned cache = 0; cache != cache_states<T>(); ++cache) {
              auto value = make<T>(n, rows, cache);
              const auto vars = selection(n, mask);
              const auto before = record(vars);
              std::vector<unsigned> removed;
              for (unsigned i = 0; i < n; ++i) {
                if (mask & (1U << i)) {
                  removed.push_back(i);
                }
              }
              value.fold_space_dimensions(vars, Variable(dest));
              if (!C::matches(value,
                              O::folded(O::model(n, rows), removed, dest)) ||
                  record(vars) != before) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001105
    @verifies PPL-SPEC-001107
    @verifies PPL-SPEC-001108 */
bool
invalid_coordinates_and_expansion_limits() {
  for (bool empty : {false, true}) {
    const B original(2, empty ? EMPTY : UNIVERSE);
    for (unsigned operation = 0; operation != 7; ++operation) {
      B value = original;
      const auto before = C::observe(value.constraints());
      bool rejected = false;
      try {
        const Variable outside(2), inside(0);
        Variables_Set vars;
        if (operation == 0) {
          vars.insert(outside);
          value.remove_space_dimensions(vars);
        } else if (operation == 1) {
          value.remove_higher_space_dimensions(3);
        } else if (operation == 2) {
          value.expand_space_dimension(outside, 0);
        } else if (operation == 3) {
          value.expand_space_dimension(outside, 1);
        } else if (operation == 4) {
          value.fold_space_dimensions(vars, outside);
        } else if (operation == 5) {
          vars.insert(outside);
          value.fold_space_dimensions(vars, inside);
        } else {
          vars.insert(inside);
          value.fold_space_dimensions(vars, inside);
        }
      } catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (!rejected || !matches(value, {2, before})) {
        return false;
      }
    }
    B value = original;
    bool rejected = false;
    try {
      value.expand_space_dimension(Variable(0), B::max_space_dimension());
    } catch (const std::length_error&) {
      rejected = true;
    }
    if (!rejected ||
        !matches(value, {2, C::observe(original.constraints())})) {
      return false;
    }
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
rational_coordinates() {
  return free_extensions_type<mpq_class>() &&
         zero_extensions_type<mpq_class>() &&
         ordered_products_type<mpq_class>() &&
         projections_type<mpq_class>() && mappings_type<mpq_class>() &&
         expansion_type<mpq_class>() && folding_type<mpq_class>();
}

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
template <typename T>
bool
additional_profile() {
  return free_extensions_type<T>() && zero_extensions_type<T>() &&
         ordered_products_type<T>() && projections_type<T>() &&
         mappings_type<T>() && expansion_type<T>() && folding_type<T>();
}

/*! @verifies PPL-SPEC-001102
    @verifies PPL-SPEC-001103
    @verifies PPL-SPEC-001104
    @verifies PPL-SPEC-001105
    @verifies PPL-SPEC-001106
    @verifies PPL-SPEC-001107
    @verifies PPL-SPEC-001108 */
bool
integral_coordinate_profiles() {
  return additional_profile<mpz_class>() &&
         additional_profile<std::int32_t>() &&
         additional_profile<std::int64_t>();
}

/*! @verifies PPL-SPEC-001102
    @verifies PPL-SPEC-001103
    @verifies PPL-SPEC-001104
    @verifies PPL-SPEC-001105
    @verifies PPL-SPEC-001106
    @verifies PPL-SPEC-001107
    @verifies PPL-SPEC-001108 */
bool
native_coordinate_profiles() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const auto saved = fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));
#if PPL_SUPPORTED_FLOAT
  okay = additional_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = additional_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = additional_profile<long double>() && okay;
#endif
  if (fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    okay = false;
  }
  fpu_restore_rounding_direction(saved);
#endif
  return okay;
}
} // namespace

namespace {

/*! @verifies PPL-SPEC-001105 */
bool
nonadjacent_native_projection() {
  const std::vector<Linear> rows{
    {{1, 0, 0}, 1, 0}, {{0, 1, 0}, -2, 0}, {{0, 0, 1}, -5, 0}};
  const Set entry = O::model(3, rows);
  for (unsigned cache = 0; cache != 3; ++cache) {
    auto value = make<std::int32_t>(3, rows, cache);
    const auto vars = selection(3, 5);
    const auto before = record(vars);
    value.remove_space_dimensions(vars);
    if (!matches(value, O::project(entry, {1})) || record(vars) != before) {
      return false;
    }
  }
  return true;
}
/*! @verifies PPL-SPEC-001655 Checks preservation of arbitrary old bits,
    complete new redundant rows and columns, zero sizes and limb boundaries. */
bool
redundancy_bitmap_extension_preserves_old_bits() {
  for (dimension_type old_rows : {0U, 1U, 2U, 63U, 64U, 65U, 127U})
    for (dimension_type added : {0U, 1U, 2U, 63U, 64U, 65U}) {
      Bit_Matrix bitmap(old_rows, old_rows);
      for (dimension_type i = 0; i != old_rows; ++i)
        for (dimension_type j = 0; j != old_rows; ++j)
          if ((i + 3 * j) % 5 == 0) bitmap[i].set(j);
      const Bit_Matrix before(bitmap);
      const dimension_type size = old_rows + added;
      if (!Implementation::extend_bd_redundancy(bitmap, size)
          || bitmap.num_rows() != size || bitmap.num_columns() != size)
        return false;
      for (dimension_type i = 0; i != size; ++i)
        for (dimension_type j = 0; j != size; ++j)
          if (bool(bitmap[i][j]) != ((i < old_rows && j < old_rows)
                                     ? bool(before[i][j]) : true)) return false;
    }
  Bit_Matrix value(1, 1);
  const Bit_Matrix before(value);
  if (Bit_Matrix::max_num_rows() < std::numeric_limits<dimension_type>::max()) {
    if (Implementation::extend_bd_redundancy(value, Bit_Matrix::max_num_rows() + 1)
        || value != before) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001102
*/
template <typename T>
bool
free_embedding_cache_for_type() {
  for (dimension_type n : {0U, 1U, 3U})
    for (bool empty : {false, true})
      for (bool reduced : {false, true})
        for (dimension_type added : {0U, 1U, 8U}) {
          BD_Shape<T> value(n, empty ? EMPTY : UNIVERSE);
          if (n && !empty) value.add_constraint(Variable(0) >= -2);
          if (n > 1 && !empty) value.add_constraint(Variable(n - 1) - Variable(0) <= 1);
          if (reduced) (void)value.minimized_constraints();
          const Constraint_System old(value.constraints());
          const bool had_reduction = record(value).find("+SPR") != std::string::npos;
          value.add_space_dimensions_and_embed(added);
          if (had_reduction && record(value).find("+SPR") == std::string::npos)
            return false;
          BD_Shape<T> expected(n + added, empty ? EMPTY : UNIVERSE);
          if (!empty) expected.add_constraints(old);
          if (!value.OK() || value != expected
              || value.space_dimension() != n + added) return false;
          const auto cs = value.minimized_constraints();
          if (BD_Shape<T>(cs) != expected) return false;
          std::istringstream input(record(value));
          BD_Shape<T> loaded;
          if (!loaded.ascii_load(input) || loaded != expected || !loaded.OK())
            return false;
          value.add_space_dimensions_and_embed(1);
          expected.add_space_dimensions_and_embed(1);
          if (!value.OK() || value != expected) return false;
        }
  return true;
}

/*! @verifies PPL-SPEC-001102 Checks repeated free embedding, reduction
    histories, independent lifted rows and reloadable cached representations. */
bool
free_embedding_preserves_cached_geometry() {
  bool okay = free_embedding_cache_for_type<mpq_class>()
           && free_embedding_cache_for_type<std::int64_t>();
#if PPL_SUPPORTED_DOUBLE
  okay = free_embedding_cache_for_type<double>() && okay;
#endif
  return okay;
}

/*! Projected bounds survive removal of their former redundancy witnesses.
 * @verifies PPL-SPEC-001105 Checks general and suffix removal after reduction.
 * @verifies PPL-SPEC-001106 Checks projecting maps and reordered equality classes.
 */
template <typename T>
bool
projected_reduction_history() {
  const Variable a(0), b(1), c(2);
  BD_Shape<T> source(2), expected(1);
  source.add_constraint(b <= 1);
  source.add_constraint(a - b <= 1);
  source.minimized_constraints();
  expected.add_constraint(a <= 2);
  BD_Shape<T> suffix(source);
  suffix.remove_higher_space_dimensions(1);
  if (BD_Shape<T>(suffix.minimized_constraints()) != expected) {
    return false;
  }
  BD_Shape<T> general(2);
  general.add_constraint(a <= 1);
  general.add_constraint(b - a <= 1);
  general.minimized_constraints();
  general.remove_space_dimensions(Variables_Set(a));
  if (BD_Shape<T>(general.minimized_constraints()) != expected) {
    return false;
  }
  Partial_Function project;
  project.insert(0, 0);
  source.map_space_dimensions(project);
  if (BD_Shape<T>(source.minimized_constraints()) != expected) {
    return false;
  }
  BD_Shape<T> reordered(3), wanted(3);
  reordered.add_constraint(a - b == 1);
  reordered.add_constraint(b - c == 2);
  reordered.add_constraint(a <= 4);
  reordered.minimized_constraints();
  Partial_Function reverse;
  reverse.insert(0, 2);
  reverse.insert(1, 1);
  reverse.insert(2, 0);
  reordered.map_space_dimensions(reverse);
  wanted.add_constraint(c - b == 1);
  wanted.add_constraint(b - a == 2);
  wanted.add_constraint(c <= 4);
  return BD_Shape<T>(reordered.minimized_constraints()) == wanted
    && reordered.OK();
}

/*!
  \brief Check projected reduction cache histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
*/
bool
projected_reduction_cache_histories() {
  bool okay = projected_reduction_history<mpq_class>()
           && projected_reduction_history<mpz_class>()
           && projected_reduction_history<std::int64_t>();
#if PPL_SUPPORTED_DOUBLE
  okay = projected_reduction_history<double>() && okay;
#endif
  return okay;
}

} // namespace

BEGIN_MAIN
DO_TEST(projected_reduction_cache_histories);
DO_TEST(rational_coordinates);
DO_TEST(integral_coordinate_profiles);
DO_TEST(native_coordinate_profiles);
DO_TEST(invalid_coordinates_and_expansion_limits);
DO_TEST(mapping_query_failures);
DO_TEST(nonadjacent_native_projection);
DO_TEST(redundancy_bitmap_extension_preserves_old_bits);
DO_TEST(free_embedding_preserves_cached_geometry);
END_MAIN
