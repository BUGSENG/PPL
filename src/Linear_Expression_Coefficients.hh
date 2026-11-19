/* Allocation-free borrowed views of nonzero expression coefficients.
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

#ifndef PPL_LINEAR_EXPRESSION_COEFFICIENTS_HH
#define PPL_LINEAR_EXPRESSION_COEFFICIENTS_HH 1

#include "Dense_Row_defs.hh"
#include "Sparse_Row_defs.hh"
#include "Variable_defs.hh"
#include <iterator>
#include <ranges>

namespace Parma_Polyhedra_Library {

/*! \brief A borrowed, allocation-free view of homogeneous nonzero terms.

  The row must include its constant slot and outlive this view and its
  iterators. Mutation invalidates them. Iteration preserves coordinate order
  and omits zero coefficients and the constant. A prefix view also omits
  descriptor metadata beyond its visible space dimension. Initial positions
  are found once when constructing the view; begin() and end() then take
  constant time.
  @satisfies PPL-SPEC-000081
*/
template <typename Row>
class Linear_Expression_Coefficients
  : public std::ranges::view_interface<Linear_Expression_Coefficients<Row>> {
public:
  /*! @satisfies PPL-SPEC-000081 */
  class iterator {
  public:
    using value_type = Coefficient;
    using reference = Coefficient_traits::const_reference;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;
    using iterator_concept = std::bidirectional_iterator_tag;

    /* @satisfies PPL-SPEC-000081 */
    iterator() = default;

    /* @satisfies PPL-SPEC-000081 */
    reference operator*() const { return *position_; }

    /* @satisfies PPL-SPEC-000081 */
    iterator& operator++() {
      ++position_;
      skip_forward();
      return *this;
    }
    /* @satisfies PPL-SPEC-000081 */
    iterator operator++(int) { auto old = *this; ++*this; return old; }
    /* @satisfies PPL-SPEC-000081 */
    iterator& operator--() {
      do { --position_; } while (*position_ == 0);
      PPL_ASSERT(position_.index() != 0);
      return *this;
    }
    /* @satisfies PPL-SPEC-000081 */
    iterator operator--(int) { auto old = *this; --*this; return old; }

    /* @satisfies PPL-SPEC-000081 */
    Variable variable() const { return Variable(index() - 1); }
    /* @satisfies PPL-SPEC-000081 */
    dimension_type index() const { return position_.index(); }

    /* @satisfies PPL-SPEC-000081 */
    bool operator==(const iterator& other) const {
      PPL_ASSERT(row_ == other.row_);
      return row_ == nullptr || position_ == other.position_;
    }

  private:
    friend class Linear_Expression_Coefficients;
    /* @satisfies PPL-SPEC-000081 */
    iterator(const Row& row, dimension_type index)
      : row_(&row), position_(row.lower_bound(index)) {
      skip_forward();
    }
    /* @satisfies PPL-SPEC-000081 */
    iterator(const Row& row, const typename Row::const_iterator& position)
      : row_(&row), position_(position) {
    }
    /* @satisfies PPL-SPEC-000081 */
    void skip_forward() {
      const auto end = row_->end();
      while (position_ != end && *position_ == 0) { ++position_; }
    }
    const Row* row_ = nullptr;
    typename Row::const_iterator position_;
  };

  /* @satisfies PPL-SPEC-000081 */
  Linear_Expression_Coefficients() = default;
  /* @satisfies PPL-SPEC-000081 */
  explicit Linear_Expression_Coefficients(const Row& row)
    : row_(&row), dimension_(row.size() - 1),
      first_(row.lower_bound(1)), last_(row.end()) {
    PPL_ASSERT(row.size() != 0);
    while (first_ != last_ && *first_ == 0) { ++first_; }
  }
  /* @satisfies PPL-SPEC-000081 */
  Linear_Expression_Coefficients(const Row&&) = delete;

  /* @satisfies PPL-SPEC-000081 */
  dimension_type space_dimension() const { return dimension_; }

  /* @satisfies PPL-SPEC-000081 */
  iterator begin() const {
    return row_ == nullptr ? iterator() : iterator(*row_, first_);
  }
  /* @satisfies PPL-SPEC-000081 */
  iterator end() const {
    return row_ == nullptr ? iterator() : iterator(*row_, last_);
  }
  /* @satisfies PPL-SPEC-000081 */
  iterator lower_bound(Variable v) const {
    PPL_ASSERT(v.space_dimension() <= dimension_ + 1);
    return row_ == nullptr ? iterator() : iterator(*row_, v.space_dimension());
  }

  //! Borrows the same row, exposing only its first n variable coefficients.
  /*!
    \param n
    The requested number of space dimensions.
    \return
    A borrowed coefficient view restricted to the selected initial
    dimensions.
  */
  /* @satisfies PPL-SPEC-000081 */
  Linear_Expression_Coefficients first_dimensions(dimension_type n) const {
    PPL_ASSERT(n <= dimension_);
    auto result = *this;
    if (n != dimension_) {
      result.dimension_ = n;
      result.last_ = iterator(*row_, n + 1).position_;
    }
    return result;
  }

private:
  const Row* row_ = nullptr;
  dimension_type dimension_ = 0;
  typename Row::const_iterator first_;
  typename Row::const_iterator last_;
};

// Deduction deliberately preserves the borrowed row's concrete storage type.
/* @satisfies PPL-SPEC-000081 */
template <typename Row>
Linear_Expression_Coefficients(const Row&) -> Linear_Expression_Coefficients<Row>;

} // namespace Parma_Polyhedra_Library

namespace std::ranges {
template <typename Row>
inline constexpr bool enable_borrowed_range<
  Parma_Polyhedra_Library::Linear_Expression_Coefficients<Row>> = true;
}

#endif // !defined(PPL_LINEAR_EXPRESSION_COEFFICIENTS_HH)
