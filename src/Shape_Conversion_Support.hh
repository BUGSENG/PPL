/* Exact supports for bounded-difference and octagonal conversions.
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

#ifndef PPL_SHAPE_CONVERSION_SUPPORT_HH
#define PPL_SHAPE_CONVERSION_SUPPORT_HH 1

#include "Grid_defs.hh"
#include "Grid_Generator_inlines.hh"
#include "Grid_Generator_System_inlines.hh"
#include "checked_mpq_inlines.hh"
#include <vector>
#include <type_traits>
#include <utility>

namespace Parma_Polyhedra_Library {

namespace Implementation {

namespace Shape_Conversion_Support {

/*! \brief Certifies lossless embedding of finite source bounds.

  Unbounded exact rational targets admit every finite supported scalar;
  unbounded exact integer targets require integral source values. No raw
  bounded-integer conversion is assumed to preserve a receiving extended
  policy's reserved encodings.

  @satisfies PPL-SPEC-001074
  @satisfies PPL-SPEC-001164
  @satisfies PPL-SPEC-001166
*/
template <typename To, typename From>
struct Lossless_Embedding {
  static constexpr bool value = std::numeric_limits<To>::is_exact &&
                                !std::numeric_limits<To>::is_bounded &&
                                (!std::numeric_limits<To>::is_integer ||
                                 std::numeric_limits<From>::is_integer);
};

/*! \brief Also admits a proved finite floating embedding for BD unary bounds.

  Unlike octagonal doubled-unary entries, BD unary entries do not require
  range for twice a finite source value. Floating extended policies retain
  all finite values of their underlying type. Bounded integral policies
  are excluded because their reserved special encodings reduce that range.

  @satisfies PPL-SPEC-001074
*/
template <typename To, typename From>
struct Lossless_BD_Embedding {
  using Raw_From =
    std::remove_cvref_t<decltype(Native_Checked_From_Wrapper<From>::raw_value(
      std::declval<const From&>()))>;
  static constexpr bool value =
    Lossless_Embedding<To, From>::value ||
    (std::is_floating_point<To>::value &&
     std::is_floating_point<Raw_From>::value &&
     Checked::Safe_Conversion<To, Raw_From>::value);
};

/*! \brief Computes exact signed supports of a minimized grid affine space.

  A valid minimized generator system has one base point followed by line and
  parameter directions. A normal is bounded exactly when it vanishes on
  every such direction. Coordinate index dimension denotes the zero anchor;
  other indices name source coordinates and each sign is +1 or -1.
  The source remains live and synchronized throughout use of this object.

  Only the base point coordinates are copied to exact rationals. No target
  rounding or configured-Coefficient sum/difference is performed here.
  @satisfies PPL-SPEC-001075
  @satisfies PPL-SPEC-001165
*/
class Grid_Affine_Support {
  const Grid_Generator_System& generators;
  dimension_type dimension;
  std::vector<mpq_class> point;

public:
  using value_type = mpq_class;

  /*! \brief Retains minimized source generators and exact base coordinates.
      \param grid A valid live grid satisfying its numerical prerequisites.
      @satisfies PPL-SPEC-001075
      @satisfies PPL-SPEC-001165
  */
  explicit Grid_Affine_Support(const Grid& grid)
    : generators(grid.minimized_grid_generators()),
      dimension(grid.space_dimension()) {
    if (generators.empty()) {
      return;
    }
    const Grid_Generator& base = *generators.begin();
    PPL_ASSERT(base.is_point());
    point.resize(dimension);
    for (dimension_type i = 0; i < dimension; ++i) {
      (void) assign_r(point[i], base.coefficient(Variable(i)), ROUND_NOT_NEEDED);
    }
    if (base.divisor() != 1) {
      PPL_DIRTY_TEMP(mpq_class, divisor);
      (void) assign_r(divisor, base.divisor(), ROUND_NOT_NEEDED);
      for (dimension_type i = 0; i < dimension; ++i) {
        point[i] /= divisor;
      }
    }
  }

  /*! \brief Reports absence of generators in the retained minimized grid.

    @satisfies PPL-SPEC-001075
    @satisfies PPL-SPEC-001165

    \return
    \c true if the represented sequence or set is empty; \c false otherwise.
  */
  bool
  empty() const {
    return generators.empty();
  }

  /*! \brief Returns an exact finite support when the normal is constant.
      \param i First coordinate, or dimension for the zero anchor.
      \param si Its sign, +1 or -1.
      \param j Second coordinate, or dimension for the zero anchor.
      \param sj Its sign, +1 or -1.
      \param result Receives the exact support only on a true result.
      \return Whether si*x_i+sj*x_j is bounded on the nonempty source grid.
      @satisfies PPL-SPEC-001075
      @satisfies PPL-SPEC-001165
  */
  bool
  bound(dimension_type i, int si, dimension_type j, int sj,
        mpq_class& result) const {
    PPL_ASSERT(!empty() && i <= dimension && j <= dimension);
    auto direction = generators.begin();
    for (++direction; direction != generators.end(); ++direction) {
      const Grid_Generator& g = *direction;
      if (i == dimension) {
        if ((j < dimension) && (g.coefficient(Variable(j)) != 0)) {
          return false;
        }
      } else if (j == dimension) {
        if (g.coefficient(Variable(i)) != 0) {
          return false;
        }
      } else {
        const auto& a = g.coefficient(Variable(i));
        const auto& b = g.coefficient(Variable(j));
        if ((si == sj) ? !is_additive_inverse(a, b) : (a != b)) {
          return false;
        }
      }
    }
    result = 0;
    if (i < dimension) {
      result = (si > 0) ? point[i] : -point[i];
    }
    if (j < dimension) {
      if (sj > 0) {
        result += point[j];
      } else {
        result -= point[j];
      }
    }
    return true;
  }
};

/*! \brief Computes exact signed supports from active box endpoints.

  Integral endpoint types use unbounded integers; other endpoint types use
  unbounded rationals. Inactive infinite payloads are never read. Storage
  is allocated only if a finite endpoint is encountered. Coordinate
  dimension denotes the zero anchor; signs are +1 or -1. Openness does not
  change these closed support suprema.
  @satisfies PPL-SPEC-001074
  @satisfies PPL-SPEC-001164
*/
template <typename Interval>
class Box_Support {
public:
  using value_type = std::conditional_t<
    std::numeric_limits<typename Interval::boundary_type>::is_integer,
    mpz_class, mpq_class>;

private:
  dimension_type dimension;
  std::vector<value_type> lower;
  std::vector<value_type> upper;
  std::vector<bool> finite_lower;
  std::vector<bool> finite_upper;

public:
  /*! \brief Captures exact active endpoints of an already validated box.
      \param box Valid nonempty source satisfying its numerical prerequisites.

      The owning constructor has checked emptiness once. This helper reads
      only in-range intervals through its private friendship and does not
      repeat box-wide validation for each endpoint.
      @satisfies PPL-SPEC-001074
      @satisfies PPL-SPEC-001164
  */
  explicit Box_Support(const Box<Interval>& box)
    : dimension(box.space_dimension()) {
    for (dimension_type i = 0; i < dimension; ++i) {
      const Interval& interval = box[i];
      const bool has_lower = !interval.lower_is_boundary_infinity();
      const bool has_upper = !interval.upper_is_boundary_infinity();
      if (!has_lower && !has_upper) {
        continue;
      }
      if (lower.empty()) {
        lower.resize(dimension);
        upper.resize(dimension);
        finite_lower.assign(dimension, false);
        finite_upper.assign(dimension, false);
      }
      if (has_lower) {
        finite_lower[i] = true;
        assign_r(lower[i], interval.lower(), ROUND_NOT_NEEDED);
      }
      if (has_upper) {
        finite_upper[i] = true;
        assign_r(upper[i], interval.upper(), ROUND_NOT_NEEDED);
      }
    }
  }

  /*! \brief Whether the source has any finite endpoint.
      @satisfies PPL-SPEC-001074
      @satisfies PPL-SPEC-001164

    \return
    \c true if the object has finite bound; \c false otherwise.
  */
  bool
  has_finite_bound() const {
    return !lower.empty();
  }

  /*! \brief Returns the exact supremum of a signed unary or binary normal.
      \param i First coordinate or dimension for the zero anchor.
      \param si First sign, +1 or -1.
      \param j Second coordinate or dimension for the zero anchor.
      \param sj Second sign, +1 or -1.
      \param result Receives the exact finite support on a true result.
      \return False if a contributing endpoint is unbounded.
      @satisfies PPL-SPEC-001074
      @satisfies PPL-SPEC-001164
  */
  bool
  bound(dimension_type i, int si, dimension_type j, int sj,
        value_type& result) const {
    result = 0;
    for (unsigned term = 0; term < 2; ++term) {
      const dimension_type k = (term == 0) ? i : j;
      const int sign = (term == 0) ? si : sj;
      if (k == dimension) {
        continue;
      }
      if (sign > 0) {
        if (!finite_upper[k]) {
          return false;
        }
        result += upper[k];
      } else {
        if (!finite_lower[k]) {
          return false;
        }
        result -= lower[k];
      }
    }
    return true;
  }
};

/*! \brief Installs outward-rounded exact supported difference bounds.
    \param matrix A universe-initialized native DB matrix of dimension+1 rows.
    \param dimension The coordinate dimension, validated by its owning shape.
    \param support Supplies exact finite support or false for an unbounded
   normal. Diagonal +infinity storage is retained. Native numerical/rounding
   and resource prerequisites apply. Each installed value is the least native
    upper bound of its exact support. Any sound native closure candidate
    is another representable upper bound, so cannot improve that value.
    The caller may certify closure after installing all supported normals.
    @satisfies PPL-SPEC-001074
    @satisfies PPL-SPEC-001075
*/
template <typename Matrix, typename Support>
void
assign_bd_bounds(Matrix& matrix, dimension_type dimension,
                 const Support& support) {
  PPL_DIRTY_TEMP(typename Support::value_type, exact);
  for (dimension_type i = 0; i <= dimension; ++i) {
    for (dimension_type j = 0; j <= dimension; ++j) {
      if (i != j && support.bound((i == 0) ? dimension : (i - 1), -1,
                                  (j == 0) ? dimension : (j - 1), 1, exact)) {
        assign_r(matrix[i][j], exact, ROUND_UP);
      }
    }
  }
}

/*! \brief Installs outward-rounded exact signed octagonal supports.
    \param matrix A universe-initialized coherent octagonal matrix.
    \param dimension The validated coordinate dimension.
    \param support Supplies exact finite support or false for an unbounded
   normal. Unary entries use the exact doubled source support before rounding.
    Native numerical/rounding and resource prerequisites apply. Every
    entry is the least native upper bound of its exact support. A sound
    path or half-sum candidate is another representable upper bound, so
    cannot improve that entry. The caller may therefore certify strong
    closure after all coherent stored normals have been installed.
    @satisfies PPL-SPEC-001164
    @satisfies PPL-SPEC-001165
*/
template <typename Matrix, typename Support>
void
assign_octagonal_bounds(Matrix& matrix, dimension_type dimension,
                        const Support& support) {
  PPL_DIRTY_TEMP(typename Support::value_type, exact);
  for (dimension_type i = 0; i < (2 * dimension); ++i) {
    for (dimension_type j = 0; j < matrix.row_size(i); ++j) {
      if (i != j && support.bound(i / 2, ((i % 2) != 0) ? 1 : -1, j / 2,
                                  ((j % 2) != 0) ? -1 : 1, exact)) {
        assign_r(matrix[i][j], exact, ROUND_UP);
      }
    }
  }
}

} // namespace Shape_Conversion_Support
} // namespace Implementation
} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_SHAPE_CONVERSION_SUPPORT_HH)
