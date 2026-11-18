/* Sparse_Row class implementation: inline functions.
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

#ifndef PPL_SPARSE_ROW_INLINES_HH
#define PPL_SPARSE_ROW_INLINES_HH 1

#include <algorithm>

namespace Parma_Polyhedra_Library {

inline Sparse_Row::Stored_Entries_View<false>
Sparse_Row::stored_entries() & {
  return Stored_Entries_View<false>(*this);
}

inline Sparse_Row::Stored_Entries_View<true>
Sparse_Row::stored_entries() const & {
  return Stored_Entries_View<true>(*this);
}


inline
Sparse_Row::Sparse_Row(dimension_type n)
  : size_(n) {
  PPL_ASSERT(OK());
}

inline
Sparse_Row::Sparse_Row(dimension_type n, dimension_type)
  : size_(n) {
  PPL_ASSERT(OK());
}

inline
Sparse_Row::Sparse_Row(const Sparse_Row& y, dimension_type)
  : tree(y.tree), size_(y.size_) {
}

inline
Sparse_Row::Sparse_Row(const Sparse_Row& y, dimension_type sz, dimension_type)
  : tree(y.begin(),
         static_cast<dimension_type>(
           std::distance(y.begin(), y.lower_bound(std::min(y.size(), sz))))),
    size_(sz) {
  PPL_ASSERT(OK());
}

inline void
Sparse_Row::m_swap(Sparse_Row& x) noexcept {
  // Exchange both stored entries and logical extent. The tree alone does not
  // encode trailing implicit zeroes, so its owner must travel with the size.
  using std::swap;
  swap(tree, x.tree);
  swap(size_, x.size_);
  PPL_ASSERT(OK());
  PPL_ASSERT(x.OK());
}

inline dimension_type
Sparse_Row::size() const {
  return size_;
}

inline dimension_type
Sparse_Row::num_stored_elements() const {
  return tree.size();
}

inline void
Sparse_Row::resize(dimension_type n) {
  if (n < size_) {
    reset_after(n);
  }
  size_ = n;
  PPL_ASSERT(OK());
}

inline void
Sparse_Row::shrink(dimension_type n) {
  PPL_ASSERT(size() >= n);
  resize(n);
}

inline void
Sparse_Row::expand_within_capacity(dimension_type n) {
  PPL_ASSERT(size() <= n);
  resize(n);
}

inline void
Sparse_Row::delete_element_and_shift(dimension_type i) {
  PPL_ASSERT(i < size_);
  tree.erase_element_and_shift_left(i);
  --size_;
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-000294 */
inline void
Sparse_Row::erase_and_reindex(const std::vector<dimension_type>& index_map,
                        dimension_type new_size) {
  // Let the tree delete and remap stored entries, then install the new logical
  // extent. Implicit zeroes require no entries during this coordinate change.
  PPL_ASSERT(index_map.size() == size());
  PPL_ASSERT(new_size <= size());
  tree.erase_and_reindex(index_map);
  size_ = new_size;
  PPL_ASSERT(OK());
}

inline void
Sparse_Row::add_zeroes_and_shift(dimension_type n, dimension_type i) {
  PPL_ASSERT(i <= size_);
  tree.increase_keys_from(i, n);
  size_ += n;
  PPL_ASSERT(OK());
}

inline Sparse_Row::iterator
Sparse_Row::begin() & {
  return tree.begin();
}

inline const Sparse_Row::iterator&
Sparse_Row::end() & {
  return tree.end();
}

inline Sparse_Row::const_iterator
Sparse_Row::begin() const & {
  return tree.cbegin();
}

inline const Sparse_Row::const_iterator&
Sparse_Row::end() const & {
  return tree.cend();
}

inline Sparse_Row::const_iterator
Sparse_Row::cbegin() const & {
  return tree.cbegin();
}

inline const Sparse_Row::const_iterator&
Sparse_Row::cend() const & {
  return tree.cend();
}

inline dimension_type
Sparse_Row::max_size() {
  return CO_Tree::max_size();
}

inline void
Sparse_Row::clear() {
  tree.clear();
}

inline Coefficient&
Sparse_Row::operator[](dimension_type i) & {
  PPL_ASSERT(i < size_);
  iterator itr = insert(i);
  return *itr;
}

inline Coefficient_traits::const_reference
Sparse_Row::operator[](dimension_type i) const & {
  return get(i);
}

inline Coefficient_traits::const_reference
Sparse_Row::get(dimension_type i) const & {
  // Read a coefficient without inserting an entry. Missing positions share
  // the immutable zero object, whereas an explicitly stored zero still
  // belongs to its tree entry. This preserves const access without allocation.
  PPL_ASSERT(i < size_);
  if (tree.empty()) {
    return Coefficient_zero();
  }
  const const_iterator itr = find(i);
  if (itr != end()) {
    return *itr;
  }
  else {
    return Coefficient_zero();
  }
}

inline Sparse_Row::iterator
Sparse_Row::find(dimension_type i) & {
  PPL_ASSERT(i < size());

  const iterator itr = tree.bisect(i);

  if ((itr != end()) && (itr.index() == i)) {
    return itr;
  }
  return end();
}

inline Sparse_Row::iterator
Sparse_Row::find(iterator hint, dimension_type i) & {
  // Use the hint to find a nearby stored position, then require an exact key.
  // Bisection may return a neighbour when the key is absent; find must turn
  // that candidate into end rather than return a different coefficient.
  PPL_ASSERT(i < size());

  const iterator itr = tree.bisect_near(hint, i);

  if ((itr != end()) && (itr.index() == i)) {
    return itr;
  }
  return end();
}

inline Sparse_Row::const_iterator
Sparse_Row::find(dimension_type i) const & {
  PPL_ASSERT(i < size());

  const const_iterator itr = tree.bisect(i);

  if ((itr != end()) && (itr.index() == i)) {
    return itr;
  }

  return end();
}

inline Sparse_Row::const_iterator
Sparse_Row::find(const_iterator hint, dimension_type i) const & {
  // Use the hint to find a nearby stored position, then require an exact key.
  // Bisection may return a neighbour when the key is absent; find must turn
  // that candidate into end rather than return a different coefficient.
  PPL_ASSERT(i < size());

  const const_iterator itr = tree.bisect_near(hint, i);

  if ((itr != end()) && (itr.index() == i)) {
    return itr;
  }
  return end();
}

inline Sparse_Row::iterator
Sparse_Row::lower_bound(dimension_type i) & {
  // Convert the tree's exact-or-neighbour result to the first stored key at
  // least i. A preceding candidate needs one increment; an exact or succeeding
  // candidate is already the lower bound. Preserve end for an empty tree.
  PPL_ASSERT(i <= size());

  iterator itr = tree.bisect(i);

  if (itr == end()) {
    return end();
  }

  if (itr.index() < i) {
    ++itr;
  }

  PPL_ASSERT(itr == end() || itr.index() >= i);

  return itr;
}

inline Sparse_Row::iterator
Sparse_Row::lower_bound(iterator hint, dimension_type i) & {
  // Convert the tree's exact-or-neighbour result to the first stored key at
  // least i. A preceding candidate needs one increment; an exact or succeeding
  // candidate is already the lower bound. Preserve end for an empty tree.
  PPL_ASSERT(i <= size());

  iterator itr = tree.bisect_near(hint, i);

  if (itr == end()) {
    return end();
  }

  if (itr.index() < i) {
    ++itr;
  }

  PPL_ASSERT(itr == end() || itr.index() >= i);

  return itr;
}

inline Sparse_Row::const_iterator
Sparse_Row::lower_bound(dimension_type i) const & {
  // Convert the tree's exact-or-neighbour result to the first stored key at
  // least i. A preceding candidate needs one increment; an exact or succeeding
  // candidate is already the lower bound. Preserve end for an empty tree.
  PPL_ASSERT(i <= size());

  const_iterator itr = tree.bisect(i);

  if (itr == end()) {
    return end();
  }

  if (itr.index() < i) {
    ++itr;
  }

  PPL_ASSERT(itr == end() || itr.index() >= i);

  return itr;
}

inline Sparse_Row::const_iterator
Sparse_Row::lower_bound(const_iterator hint, dimension_type i) const & {
  // Convert the tree's exact-or-neighbour result to the first stored key at
  // least i. A preceding candidate needs one increment; an exact or succeeding
  // candidate is already the lower bound. Preserve end for an empty tree.
  PPL_ASSERT(i <= size());

  const_iterator itr = tree.bisect_near(hint, i);

  if (itr == end()) {
    return end();
  }

  if (itr.index() < i) {
    ++itr;
  }

  PPL_ASSERT(itr == end() || itr.index() >= i);

  return itr;
}

inline Sparse_Row::iterator
Sparse_Row::insert(dimension_type i, Coefficient_traits::const_reference x) & {
  PPL_ASSERT(i < size_);
  return tree.insert(i, x);
}

inline Sparse_Row::iterator
Sparse_Row::insert(iterator itr, dimension_type i,
                   Coefficient_traits::const_reference x) & {
  PPL_ASSERT(i < size_);
  return tree.insert(itr, i, x);
}

inline Sparse_Row::iterator
Sparse_Row::insert(dimension_type i) & {
  PPL_ASSERT(i < size_);
  return tree.insert(i);
}

inline Sparse_Row::iterator
Sparse_Row::insert(iterator itr, dimension_type i) & {
  PPL_ASSERT(i < size_);
  return tree.insert(itr, i);
}

inline void
Sparse_Row::swap_coefficients(iterator i, iterator j) {
  // Exchange the two stored values without moving their keys or tree slots.
  // An explicitly stored zero remains a legitimate sparse-row entry after
  // the swap; it need not be erased as in a sparse expression backend.
  PPL_ASSERT(i != end());
  PPL_ASSERT(j != end());
  using std::swap;
  swap(*i, *j);
  PPL_ASSERT(OK());
}

inline void
Sparse_Row::fast_swap(dimension_type i, iterator itr) {
  PPL_ASSERT(lower_bound(i) == itr);
  PPL_ASSERT(itr != end());
  tree.fast_shift(i, itr);
  PPL_ASSERT(OK());
}

inline Sparse_Row::iterator
Sparse_Row::reset(iterator i) & {
  const iterator res = tree.erase(i);
  PPL_ASSERT(OK());
  return res;
}

inline void
Sparse_Row::reset(dimension_type i) {
  PPL_ASSERT(i < size());

  (void) tree.erase(i);
  PPL_ASSERT(OK());
}

inline memory_size_type
Sparse_Row::external_memory_in_bytes() const {
  return tree.external_memory_in_bytes();
}

inline memory_size_type
Sparse_Row::external_memory_in_bytes(dimension_type /* capacity */) const {
  return external_memory_in_bytes();
}

inline memory_size_type
Sparse_Row::total_memory_in_bytes() const {
  return external_memory_in_bytes() + sizeof(*this);
}

inline memory_size_type
Sparse_Row::total_memory_in_bytes(dimension_type /* capacity */) const {
  return total_memory_in_bytes();
}

/*! \if Include_Implementation_Details
  \relates Sparse_Row
    @satisfies PPL-SPEC-000285 Exchanges complete sparse row owners.

  \endif

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
inline void
swap(Sparse_Row& x, Sparse_Row& y) noexcept {
  x.m_swap(y);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_SPARSE_ROW_INLINES_HH)
