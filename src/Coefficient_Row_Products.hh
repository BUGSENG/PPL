/* Read-only coefficient-row product traversal.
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

#ifndef PPL_COEFFICIENT_ROW_PRODUCTS_HH
#define PPL_COEFFICIENT_ROW_PRODUCTS_HH 1

#include <cstddef>
#include "globals_types.hh"
#include "Dense_Row_types.hh"
#include <type_traits>

namespace Parma_Polyhedra_Library {
namespace Implementation {

// Visit common coefficient positions in [start,end), stopping if the
// accumulator returns false. Both rows must admit that range. The rows are
// borrowed read-only and no iterator or coefficient is retained afterwards.
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Visits exactly the common nonzero coefficient products required by
    the exact scalar-product traversal.
  \tparam Left_Row Admitted Left Row type used by the selected operation.
  \tparam Right_Row Admitted Right Row type used by the selected operation.
  \tparam Accumulate Admitted Accumulate type used by the selected operation.
  \param left Left row supplying coefficients for the product traversal.
  \param right Right row supplying coefficients for the product traversal.
  \param start First included coefficient position.
  \param end One-past-last coefficient position.
  \param accumulate Callback receiving each selected pair of nonzero
    coefficients.
  \return True exactly when the specified predicate holds.
  @satisfies PPL-SPEC-000567
*/
#endif
/* @satisfies PPL-SPEC-000567 */
template <typename Left_Row, typename Right_Row, typename Accumulate>
bool
visit_coefficient_products(const Left_Row& left, const Right_Row& right,
                           dimension_type start, dimension_type end,
                           Accumulate&& accumulate) {
  // A dense row supports direct indexing. Mixed representations traverse
  // only the sparse side; two sparse rows merge their ordered coordinates.
  // Full-range endpoints use begin()/end(), without tree searches.
  if (start == end) return true;
  if constexpr (std::is_same_v<Left_Row, Dense_Row>
                && std::is_same_v<Right_Row, Dense_Row>) {
    for (dimension_type k = start; k < end; ++k) {
      if (!accumulate(left[k], right[k])) {
        return false;
      }
    }
  }
  else if constexpr (std::is_same_v<Left_Row, Dense_Row>) {
    const auto last = end == right.size() ? right.end() : right.lower_bound(end);
    for (auto j = (start == 0 ? right.begin() : right.lower_bound(start)); j != last; ++j) {
      if (!accumulate(left[j.index()], *j)) {
        return false;
      }
    }
  }
  else if constexpr (std::is_same_v<Right_Row, Dense_Row>) {
    const auto last = end == left.size() ? left.end() : left.lower_bound(end);
    for (auto i = (start == 0 ? left.begin() : left.lower_bound(start)); i != last; ++i) {
      if (!accumulate(*i, right[i.index()])) {
        return false;
      }
    }
  }
  else {
    auto i = (start == 0 ? left.begin() : left.lower_bound(start));
    auto j = (start == 0 ? right.begin() : right.lower_bound(start));
    const auto i_end = end == left.size() ? left.end() : left.lower_bound(end);
    const auto j_end = end == right.size() ? right.end() : right.lower_bound(end);
    while (i != i_end && j != j_end) {
      if (i.index() == j.index()) {
        if (!accumulate(*i, *j)) {
          return false;
        }
        ++i;
        ++j;
      }
      else if (i.index() < j.index()) {
        ++i;
      }
      else {
        ++j;
      }
    }
  }
  return true;
}

} // namespace Implementation
} // namespace Parma_Polyhedra_Library
#endif // !defined(PPL_COEFFICIENT_ROW_PRODUCTS_HH)
