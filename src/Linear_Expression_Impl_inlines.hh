/* Linear_Expression_Impl class implementation: inline functions.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#ifndef PPL_LINEAR_EXPRESSION_IMPL_INLINES_HH
#define PPL_LINEAR_EXPRESSION_IMPL_INLINES_HH 1

#include "math_utilities_defs.hh"
#include <stdexcept>

namespace Parma_Polyhedra_Library {

template <typename Row>
inline const Row&
Linear_Expression_Impl<Row>::row_data() const {
  return row;
}

/*! @satisfies PPL-SPEC-001622 */
template <typename Row>
inline dimension_type
Linear_Expression_Impl<Row>::max_space_dimension() {
  return Row::max_size() - 1;
}

/*! @satisfies PPL-SPEC-001623 */
template <typename Row>
inline
Linear_Expression_Impl<Row>::Linear_Expression_Impl()
  : row(dimension_type{1}) {
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001623 */
template <typename Row>
inline
Linear_Expression_Impl<Row>
::Linear_Expression_Impl(dimension_type space_dim, bool)
  : row(space_dim + 1) {
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001623 */
template <typename Row>
inline
Linear_Expression_Impl<Row>::~Linear_Expression_Impl() {
}

/*! @satisfies PPL-SPEC-001623 */
template <typename Row>
inline
Linear_Expression_Impl<Row>
::Linear_Expression_Impl(Coefficient_traits::const_reference n)
  : row(dimension_type{1}) {
  if (n != 0) {
    (void) row.insert(dimension_type{0}, n);
  }
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001622 */
template <typename Row>
inline dimension_type
Linear_Expression_Impl<Row>::space_dimension() const {
  return row.size() - 1;
}

/*! @satisfies PPL-SPEC-001622 */
template <typename Row>
inline void
Linear_Expression_Impl<Row>::set_space_dimension(dimension_type n) {
  row.resize(n + 1);
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001622 */
template <typename Row>
inline Coefficient_traits::const_reference
Linear_Expression_Impl<Row>::coefficient(Variable v) const {
  if (v.space_dimension() > space_dimension()) {
    return Coefficient_zero();
  }
  return row.get(v.id() + 1);
}

/*! @satisfies PPL-SPEC-001622 */
template <typename Row>
inline void
Linear_Expression_Impl<Row>
::set_coefficient(Variable v, Coefficient_traits::const_reference n) {
  // A zero coefficient can be represented by an absent row entry.
  // Erase it through the row abstraction rather than forcing stored zeroes.
  PPL_ASSERT(v.space_dimension() <= space_dimension());
  const dimension_type i = v.space_dimension();
  if (n == 0) {
    row.reset(i);
  }
  else {
    (void) row.insert(i, n);
  }
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001622 */
template <typename Row>
inline Coefficient_traits::const_reference
Linear_Expression_Impl<Row>::inhomogeneous_term() const {
  return row.get(0);
}

/*! @satisfies PPL-SPEC-001622 */
template <typename Row>
inline void
Linear_Expression_Impl<Row>
::set_inhomogeneous_term(Coefficient_traits::const_reference n) {
  // A zero coefficient can be represented by an absent row entry.
  // Erase it through the row abstraction rather than forcing stored zeroes.
  if (n == 0) {
    row.reset(dimension_type{0});
  }
  else {
    (void) row.insert(dimension_type{0}, n);
  }
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001622 */
template <typename Row>
inline void
Linear_Expression_Impl<Row>::swap_space_dimensions(Variable v1, Variable v2) {
  row.swap_coefficients(v1.space_dimension(), v2.space_dimension());
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001622 */
template <typename Row>
inline void
Linear_Expression_Impl<Row>::shift_space_dimensions(Variable v,
                                                    dimension_type n) {
  row.add_zeroes_and_shift(n, v.space_dimension());
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001628 */
template <typename Row>
inline memory_size_type
Linear_Expression_Impl<Row>::external_memory_in_bytes() const {
  return row.external_memory_in_bytes();
}

/*! @satisfies PPL-SPEC-001628 */
template <typename Row>
inline memory_size_type
Linear_Expression_Impl<Row>::total_memory_in_bytes() const {
  return external_memory_in_bytes() + sizeof(*this);
}

/*! @satisfies PPL-SPEC-001623 */
template <typename Row>
inline Linear_Expression_Impl<Row>&
Linear_Expression_Impl<Row>::operator+=(Coefficient_traits::const_reference n) & {
  // Update the constant slot and erase it if cancellation produces zero,
  // keeping sparse and dense backends behind the same row interface.
  typename Row::iterator itr = row.insert(0);
  (*itr) += n;
  if (*itr == 0) {
    (void) row.reset(itr);
  }
  PPL_ASSERT(OK());
  return *this;
}

/*! @satisfies PPL-SPEC-001623 */
template <typename Row>
inline Linear_Expression_Impl<Row>&
Linear_Expression_Impl<Row>::operator-=(Coefficient_traits::const_reference n) & {
  // Update the constant slot and erase it if cancellation produces zero,
  // keeping sparse and dense backends behind the same row interface.
  typename Row::iterator itr = row.insert(0);
  (*itr) -= n;
  if (*itr == 0) {
    (void) row.reset(itr);
  }
  PPL_ASSERT(OK());
  return *this;
}

/*! @satisfies PPL-SPEC-001623 */
template <typename Row>
inline void
Linear_Expression_Impl<Row>::normalize() {
  row.normalize();
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001624 */
template <>
inline bool
Linear_Expression_Impl<Sparse_Row>::is_zero() const {
  return row.num_stored_elements() == 0;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
inline bool
Linear_Expression_Impl<Sparse_Row>::all_homogeneous_terms_are_zero() const {
  return row.lower_bound(1) == row.end();
}

/*! @satisfies PPL-SPEC-001624 */
template <>
inline bool
Linear_Expression_Impl<Sparse_Row>::all_zeroes(dimension_type start,
                                               dimension_type end) const {
  return row.lower_bound(start) == row.lower_bound(end);
}

/*! @satisfies PPL-SPEC-001624 */
template <>
inline dimension_type
Linear_Expression_Impl<Sparse_Row>::num_zeroes(dimension_type start,
                                               dimension_type end) const {
  PPL_ASSERT(start <= end);
  return (end - start)
    - static_cast<dimension_type>(
        std::distance(row.lower_bound(start), row.lower_bound(end)));
}

/*! @satisfies PPL-SPEC-001624 */
template <>
inline dimension_type
Linear_Expression_Impl<Sparse_Row>::last_nonzero() const {
  if (row.num_stored_elements() == 0) {
    return 0;
  }
  Sparse_Row::const_iterator i = row.end();
  --i;
  return i.index();
}

/*! @satisfies PPL-SPEC-001624 */
template <>
inline dimension_type
Linear_Expression_Impl<Sparse_Row>
::first_nonzero(dimension_type first, dimension_type last) const {
  // Use the first stored entry at or after the lower bound; the upper bound
  // itself is the sentinel when the half-open window has no nonzero entry.
  PPL_ASSERT(first <= last);
  PPL_ASSERT(last <= row.size());
  const Sparse_Row::const_iterator i = row.lower_bound(first);

  if ((i != row.end()) && (i.index() < last)) {
    return i.index();
  }
  else {
    return last;
  }
}

/*! @satisfies PPL-SPEC-001624 */
template <>
inline dimension_type
Linear_Expression_Impl<Sparse_Row>
::last_nonzero(dimension_type first, dimension_type last) const {
  // The predecessor of the upper-bound position is the last stored entry
  // in the window, unless both boundary searches select the same position.
  PPL_ASSERT(first <= last);
  PPL_ASSERT(last <= row.size());
  const Sparse_Row::const_iterator itr1 = row.lower_bound(first);
  Sparse_Row::const_iterator itr2 = row.lower_bound(last);

  if (itr1 == itr2) {
    return last;
  }

  --itr2;
  return itr2.index();
}

/*! @satisfies PPL-SPEC-001622 */
template <>
inline Representation
Linear_Expression_Impl<Dense_Row>::representation() const {
  return DENSE;
}

/*! @satisfies PPL-SPEC-001622 */
template <>
inline Representation
Linear_Expression_Impl<Sparse_Row>::representation() const {
  return SPARSE;
}

/*! @satisfies PPL-SPEC-001627 */
template <>
inline void
Linear_Expression_Impl<Sparse_Row>::const_iterator
::skip_zeroes_forward() {
  // Nothing to do.
}

/*! @satisfies PPL-SPEC-001627 */
template <>
inline void
Linear_Expression_Impl<Sparse_Row>::const_iterator
::skip_zeroes_backward() {
  // Nothing to do.
}

namespace IO_Operators {

/*! @satisfies PPL-SPEC-001628 */
template <typename Row>
inline std::ostream&
operator<<(std::ostream& s, const Linear_Expression_Impl<Row>& e) {
  e.print(s);
  return s;
}

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_LINEAR_EXPRESSION_IMPL_INLINES_HH)
