/* CO_Tree class implementation: inline functions.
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

#ifndef PPL_CO_TREE_INLINES_HH
#define PPL_CO_TREE_INLINES_HH 1

#include "Coefficient_relocation.hh"
#include <cstddef>
#include <memory>
#include <utility>

namespace Parma_Polyhedra_Library {

inline dimension_type
CO_Tree::dfs_index(const const_iterator itr) const {
  PPL_ASSERT(itr.current_index != nullptr);
  PPL_ASSERT(itr.current_index >= indexes + 1);
  PPL_ASSERT(itr.current_index <= indexes + reserved_size);
  const std::ptrdiff_t index = itr.current_index - indexes;
  return static_cast<dimension_type>(index);
}

inline dimension_type
CO_Tree::dfs_index(const iterator itr) const {
  PPL_ASSERT(itr.current_index != nullptr);
  PPL_ASSERT(itr.current_index >= indexes + 1);
  PPL_ASSERT(itr.current_index <= indexes + reserved_size);
  const std::ptrdiff_t index = itr.current_index - indexes;
  return static_cast<dimension_type>(index);
}

inline
CO_Tree::CO_Tree() {
  init(dimension_type{0});
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-000603 */
inline
CO_Tree::CO_Tree(CO_Tree&& y) noexcept
  : max_depth(0), indexes(nullptr),
    data_allocator(std::move(y.data_allocator)), data(nullptr),
    reserved_size(0), size_(0) {
  if (y.indexes != nullptr) {
    max_depth = std::exchange(y.max_depth, height_t{0});
    indexes = std::exchange(y.indexes, nullptr);
    data = std::exchange(y.data, nullptr);
    reserved_size = std::exchange(y.reserved_size, dimension_type{0});
    size_ = std::exchange(y.size_, dimension_type{0});
    y.refresh_cached_iterators();
  }
  refresh_cached_iterators();
  PPL_ASSERT(structure_OK());
  PPL_ASSERT(y.structure_OK());
}

/*! @satisfies PPL-SPEC-000603 */
inline CO_Tree&
CO_Tree::operator=(CO_Tree&& y) & noexcept {
  // Distinct owners share an array address only when both are empty.
  if (indexes == y.indexes) {
    return *this;
  }
  m_swap(y);
  return *this;
}

inline
CO_Tree::CO_Tree(const CO_Tree& y) {
  PPL_ASSERT(y.OK());
  data_allocator = y.data_allocator;
  init(y.reserved_size);
  copy_data_from(y);
}

inline CO_Tree&
CO_Tree::operator=(const CO_Tree& y) & {
  if (this != &y) {
    destroy();
    data_allocator = y.data_allocator;
    init(y.reserved_size);
    copy_data_from(y);
  }
  return *this;
}

inline void
CO_Tree::clear() {
  const CO_Tree empty;
  *this = empty;
}

inline
CO_Tree::~CO_Tree() {

  destroy();
}

inline bool
CO_Tree::empty() const {
  return size_ == 0;
}

inline dimension_type
CO_Tree::size() const {
  return size_;
}

inline dimension_type
CO_Tree::max_size() {
  // Force all capacity and density calculations to happen at compile time.
  enum : dimension_type { limit = []() constexpr {
    // Both arrays need sentinel slots beyond the occupied complete-tree
    // layout. Account for those before combining allocation bounds with
    // the limit that keeps percentage arithmetic representable.
    constexpr std::size_t index_elements
      = C_Integer<std::size_t>::max/sizeof(dimension_type);
    constexpr std::size_t data_elements
      = C_Integer<std::size_t>::max/sizeof(data_type);
    constexpr std::size_t index_capacity = (index_elements < 2) ? 0 : (index_elements-2);
    constexpr std::size_t data_capacity = (data_elements == 0) ? 0 : (data_elements-1);
    dimension_type bound = C_Integer<dimension_type>::max/percentage_scale;
    // Compare before converting: a wider allocation bound may exceed
    // dimension_type's range and therefore must not be narrowed first.
    if (index_capacity < bound) {
      bound = static_cast<dimension_type>(index_capacity);
    }
    if (data_capacity < bound) {
      bound = static_cast<dimension_type>(data_capacity);
    }
    // Round down to a complete-tree capacity: every level is full in the
    // allocated layout even though only some slots hold live coefficients.
    dimension_type capacity = 0;
    while (bound != 0) {
      capacity = (2*capacity)+1;
      bound = (bound-1)/2;
    }
    // A three-slot tree is the existing density exception.
    return (capacity < minimum_capacity) ? static_cast<dimension_type>(0)
      : (capacity == minimum_capacity) ? minimum_capacity
        : ((max_density_percent*capacity)/percentage_scale);
  }() };
  return limit;
}

inline void
CO_Tree::dump_tree() const {
  if (empty()) {
    std::cout << "(empty tree)" << std::endl;
  }
  else {
    dump_subtree(const_tree_iterator(*this));
  }
}

inline CO_Tree::iterator
CO_Tree::insert(const dimension_type key) & {
  // Find or create the key without overwriting an existing coefficient.
  // The empty-tree case delegates storage creation to the value overload;
  // otherwise the node search identifies the entry or its prospective parent.
  if (empty()) {
    return insert(key, Coefficient_zero());
  }
  else {
    tree_iterator itr(*this);
    itr.go_down_searching_key(key);
    if (itr.index() == key) {
      return iterator(itr);
    }
    else {
      // Only an absent key receives a new zero coefficient. Inserting may
      // rebalance storage, so build the result from the returned live node.
      return iterator(insert_precise(key, Coefficient_zero(), itr));
    }
  }
}

inline CO_Tree::iterator
CO_Tree::insert(const dimension_type key, data_type_const_reference value) & {
  // Insert the key/value pair or replace the coefficient at an existing key.
  // Create initial storage separately for an empty tree; the nonempty search
  // passes an exact entry or prospective parent to the shared insertion code.
  if (empty()) {
    insert_in_empty_tree(key, value);
    const tree_iterator itr(*this);
    PPL_ASSERT(itr.index() != unused_index);
    return iterator(itr);
  }
  else {
    tree_iterator itr(*this);
    itr.go_down_searching_key(key);
    return iterator(insert_precise(key, value, itr));
  }
}

inline CO_Tree::iterator
CO_Tree::erase(const dimension_type key) & {
  // Erase an exact key and return the following entry. An absent key must
  // leave the tree unchanged but still return its first greater key, or end.
  // The node search alone does not provide that successor guarantee.
  PPL_ASSERT(key != unused_index);

  if (empty()) {
    return end();
  }

  tree_iterator itr(*this);
  itr.go_down_searching_key(key);

  if (itr.index() == key) {
    return erase(itr);
  }

  // A failed search ends at an adjacent key. Advance a predecessor once;
  // a successor already denotes the insertion gap following the query.
  iterator result(itr);
  if (result.index() < key) {
    ++result;
  }

  PPL_ASSERT(result == end() || result.index() > key);
#ifndef NDEBUG
  iterator last = end();
  --last;
  PPL_ASSERT((result == end()) == (last.index() < key));
#endif

  return result;
}

inline CO_Tree::iterator
CO_Tree::erase(const iterator itr) & {
  PPL_ASSERT(itr != end());
  return erase(tree_iterator(itr, *this));
}

inline void
CO_Tree::m_swap(CO_Tree& x) noexcept {
  // Exchange the complete storage owners and layout metadata. Cached end
  // objects belong to their respective trees, so rebuild their positions
  // after exchanging arrays rather than swapping the cached objects.
  using std::swap;
  swap(max_depth, x.max_depth);
  swap(indexes, x.indexes);
  swap(data_allocator, x.data_allocator);
  swap(data, x.data);
  swap(reserved_size, x.reserved_size);
  swap(size_, x.size_);
  // Cached iterators have been invalidated by the swap,
  // they must be refreshed here.
  refresh_cached_iterators();
  x.refresh_cached_iterators();
  PPL_ASSERT(structure_OK());
  PPL_ASSERT(x.structure_OK());
}

inline CO_Tree::iterator
CO_Tree::begin() & {
  return iterator(*this);
}

inline const CO_Tree::iterator&
CO_Tree::end() & {
  return cached_end;
}

inline CO_Tree::const_iterator
CO_Tree::begin() const & {
  return const_iterator(*this);
}

inline const CO_Tree::const_iterator&
CO_Tree::end() const & {
  return cached_const_end;
}

inline CO_Tree::const_iterator
CO_Tree::cbegin() const & {
  return const_iterator(*this);
}

inline const CO_Tree::const_iterator&
CO_Tree::cend() const & {
  return cached_const_end;
}

inline CO_Tree::iterator
CO_Tree::bisect(const dimension_type key) & {
  if (empty()) {
    return end();
  }
  iterator last = end();
  --last;
  return bisect_in(begin(), last, key);
}

inline CO_Tree::const_iterator
CO_Tree::bisect(const dimension_type key) const & {
  if (empty()) {
    return end();
  }
  const_iterator last = end();
  --last;
  return bisect_in(begin(), last, key);
}

inline CO_Tree::iterator
CO_Tree::bisect_in(const iterator first, const iterator last,
                   const dimension_type key) & {
  // Search the inclusive occupied-entry window by translating its endpoints
  // to physical slots. Reconstruct the iterator from the shared search result,
  // which may be an adjacent key inside that window when the key is absent.
  PPL_ASSERT(first != end());
  PPL_ASSERT(last != end());
  const dimension_type index
    = bisect_in(dfs_index(first), dfs_index(last), key);
  return iterator(*this, index);
}

inline CO_Tree::const_iterator
CO_Tree::bisect_in(const const_iterator first, const const_iterator last,
                   const dimension_type key) const & {
  // Search the inclusive occupied-entry window by translating its endpoints
  // to physical slots. Reconstruct the iterator from the shared search result,
  // which may be an adjacent key inside that window when the key is absent.
  PPL_ASSERT(first != end());
  PPL_ASSERT(last != end());
  const dimension_type index
    = bisect_in(dfs_index(first), dfs_index(last), key);
  return const_iterator(*this, index);
}

inline CO_Tree::iterator
CO_Tree::bisect_near(const iterator hint, const dimension_type key) & {
  if (hint == end()) {
    return bisect(key);
  }
  const dimension_type index
    = bisect_near(dfs_index(hint), key);
  return iterator(*this, index);
}

inline CO_Tree::const_iterator
CO_Tree::bisect_near(const const_iterator hint, const dimension_type key) const & {
  if (hint == end()) {
    return bisect(key);
  }
  const dimension_type index = bisect_near(dfs_index(hint), key);
  return const_iterator(*this, index);
}

inline void
CO_Tree::fast_shift(const dimension_type i, const iterator itr) {
  PPL_ASSERT(itr != end());
  PPL_ASSERT(i <= itr.index());
  indexes[dfs_index(itr)] = i;
  PPL_ASSERT(OK());
}

inline void
CO_Tree::insert_in_empty_tree(const dimension_type key,
                              data_type_const_reference value) {
  // Allocate the initial complete-tree layout, then construct the first
  // coefficient at its root. The slot must remain marked unused until that
  // construction succeeds, so failure cannot expose an unconstructed value.
  PPL_ASSERT(empty());
  rebuild_bigger_tree();
  tree_iterator itr(*this);
  PPL_ASSERT(itr.index() == unused_index);
  std::construct_at(data + itr.dfs_index(), value);
  // Set the index afterwards, so that if the constructor above throws
  // the tree's structure is consistent.
  itr.index() = key;
  ++size_;

  PPL_ASSERT(OK());
}

inline bool
CO_Tree::is_less_than_ratio(const dimension_type numer,
                            const dimension_type denom,
                            const dimension_type ratio) {
  // Compare occupancy with a percentage threshold using exact integer cross
  // products. The documented size bounds keep both products representable;
  // a ratio equal to the threshold must not satisfy this strict comparison.
  PPL_ASSERT(ratio <= percentage_scale);
  // If these are true, no overflows are possible.
  PPL_ASSERT(denom <= unused_index/percentage_scale);
  PPL_ASSERT(numer <= unused_index/percentage_scale);
  return (percentage_scale*numer) < (ratio*denom);
}

inline bool
CO_Tree::is_greater_than_ratio(const dimension_type numer,
                               const dimension_type denom,
                               const dimension_type ratio) {
  // Compare occupancy with a percentage threshold using exact integer cross
  // products. The documented size bounds keep both products representable;
  // a ratio equal to the threshold must not satisfy this strict comparison.
  PPL_ASSERT(ratio <= percentage_scale);
  // If these are true, no overflows are possible.
  PPL_ASSERT(denom <= unused_index/percentage_scale);
  PPL_ASSERT(numer <= unused_index/percentage_scale);
  return (percentage_scale*numer) > (ratio*denom);
}

inline void
CO_Tree::rebuild_smaller_tree() {
  // Move live coefficients into the next smaller complete-tree layout.
  // The temporary receives the old arrays after the swap and releases them;
  // each tree refreshes its own cached end positions during that exchange.
  PPL_ASSERT(reserved_size > 3);
  CO_Tree new_tree;
  new_tree.init(reserved_size / 2);
  new_tree.move_data_from(*this);
  m_swap(new_tree);
  PPL_ASSERT(new_tree.structure_OK());
  PPL_ASSERT(structure_OK());
}

inline void
CO_Tree::refresh_cached_iterators() {
  cached_end = iterator(*this, reserved_size + 1);
  cached_const_end = const_iterator(*this, reserved_size + 1);
}

inline void
CO_Tree::move_data_element(data_type* to, data_type* from) noexcept {
  relocate_coefficient(to, from);
}

inline
CO_Tree::const_iterator::const_iterator()
  : current_index(nullptr), current_data(nullptr) {
#if PPL_CO_TREE_EXTRA_DEBUG
  tree = 0;
#endif
  PPL_ASSERT(OK());
}

inline
CO_Tree::const_iterator::const_iterator(const CO_Tree& source_tree)
  : current_index(source_tree.indexes ? (source_tree.indexes + 1) : nullptr),
    current_data(source_tree.data ? (source_tree.data + 1) : nullptr) {
#if PPL_CO_TREE_EXTRA_DEBUG
  tree = &source_tree;
#endif
  if (!source_tree.empty()) {
    while (*current_index == unused_index) {
      ++current_index;
      ++current_data;
    }
  }
  PPL_ASSERT(OK());
}

inline
CO_Tree::const_iterator::const_iterator(const CO_Tree& source_tree,
                                        const dimension_type i)
  : current_index(source_tree.indexes ? (source_tree.indexes + i) : nullptr),
    current_data(source_tree.data ? (source_tree.data + i) : nullptr) {
#if PPL_CO_TREE_EXTRA_DEBUG
  tree = &source_tree;
#endif
  PPL_ASSERT(i != 0);
  PPL_ASSERT(i <= source_tree.reserved_size + 1);
  PPL_ASSERT(source_tree.empty() || source_tree.indexes[i] != unused_index);
  PPL_ASSERT(OK());
}

inline
CO_Tree::const_iterator::const_iterator(const const_iterator& itr)
  : current_index(itr.current_index), current_data(itr.current_data)
#if PPL_CO_TREE_EXTRA_DEBUG
  , tree(itr.tree)
#endif
{
  PPL_ASSERT(OK());
}

inline
CO_Tree::const_iterator::const_iterator(const iterator& itr)
  : current_index(itr.current_index), current_data(itr.current_data)
#if PPL_CO_TREE_EXTRA_DEBUG
  , tree(itr.tree)
#endif
{
  PPL_ASSERT(OK());
}

inline void
CO_Tree::const_iterator::m_swap(const_iterator& itr) noexcept {
  using std::swap;
  swap(current_data, itr.current_data);
  swap(current_index, itr.current_index);
#if PPL_CO_TREE_EXTRA_DEBUG
  swap(tree, itr.tree);
#endif
  PPL_ASSERT(OK());
  PPL_ASSERT(itr.OK());
}

inline CO_Tree::const_iterator&
CO_Tree::const_iterator::operator=(const const_iterator& itr) & {
  current_index = itr.current_index;
  current_data = itr.current_data;
#if PPL_CO_TREE_EXTRA_DEBUG
  tree = itr.tree;
#endif
  PPL_ASSERT(OK());
  return *this;
}

inline CO_Tree::const_iterator&
CO_Tree::const_iterator::operator=(const iterator& itr) & {
  current_index = itr.current_index;
  current_data = itr.current_data;
#if PPL_CO_TREE_EXTRA_DEBUG
  tree = itr.tree;
#endif
  PPL_ASSERT(OK());
  return *this;
}

inline CO_Tree::const_iterator&
CO_Tree::const_iterator::operator++() & {
  // Advance both parallel-array pointers past unused slots to the next
  // greater stored key. The right sentinel terminates a scan past the last
  // entry; that sentinel carries no dereferenceable coefficient.
  PPL_ASSERT(current_index != nullptr);
  PPL_ASSERT(current_data != nullptr);
#if PPL_CO_TREE_EXTRA_DEBUG
  PPL_ASSERT(current_index != &(tree->indexes[tree->reserved_size + 1]));
#endif
  ++current_index;
  ++current_data;
  while (*current_index == unused_index) {
    ++current_index;
    ++current_data;
  }
  PPL_ASSERT(OK());
  return *this;
}

inline CO_Tree::const_iterator&
CO_Tree::const_iterator::operator--() & {
  // Move both parallel-array pointers backwards past holes to the preceding
  // stored key. The caller must supply an entry after begin or a nonempty
  // end position, so the scan reaches a live slot before the left sentinel.
  PPL_ASSERT(current_index != nullptr);
  PPL_ASSERT(current_data != nullptr);
  --current_index;
  --current_data;
  while (*current_index == unused_index) {
    --current_index;
    --current_data;
  }
  PPL_ASSERT(OK());
  return *this;
}

inline CO_Tree::const_iterator
CO_Tree::const_iterator::operator++(int) {
  const const_iterator itr(*this);
  ++(*this);
  return itr;
}

inline CO_Tree::const_iterator
CO_Tree::const_iterator::operator--(int) {
  const const_iterator itr(*this);
  --(*this);
  return itr;
}

inline CO_Tree::data_type_const_reference
CO_Tree::const_iterator::operator*() const {
  PPL_ASSERT(current_index != nullptr);
  PPL_ASSERT(current_data != nullptr);
  PPL_ASSERT(OK());
#if PPL_CO_TREE_EXTRA_DEBUG
  PPL_ASSERT(current_index != &(tree->indexes[tree->reserved_size + 1]));
#endif
  return *current_data;
}

inline dimension_type
CO_Tree::const_iterator::index() const {
  PPL_ASSERT(current_index != nullptr);
  PPL_ASSERT(current_data != nullptr);
  PPL_ASSERT(OK());
#if PPL_CO_TREE_EXTRA_DEBUG
  PPL_ASSERT(current_index != &(tree->indexes[tree->reserved_size + 1]));
#endif
  return *current_index;
}

inline bool
CO_Tree::const_iterator::operator==(const const_iterator& x) const {
  PPL_ASSERT((current_index == x.current_index)
             == (current_data == x.current_data));
  PPL_ASSERT(OK());
  return (current_index == x.current_index);
}

inline bool
CO_Tree::const_iterator::operator!=(const const_iterator& x) const {
  return !(*this == x);
}


inline
CO_Tree::iterator::iterator()
  : current_index(nullptr), current_data(nullptr) {
#if PPL_CO_TREE_EXTRA_DEBUG
  tree = 0;
#endif
  PPL_ASSERT(OK());
}

inline
CO_Tree::iterator::iterator(CO_Tree& source_tree)
  : current_index(source_tree.indexes ? (source_tree.indexes + 1) : nullptr),
    current_data(source_tree.data ? (source_tree.data + 1) : nullptr) {
#if PPL_CO_TREE_EXTRA_DEBUG
  tree = &source_tree;
#endif
  if (!source_tree.empty()) {
    while (*current_index == unused_index) {
      ++current_index;
      ++current_data;
    }
  }
  PPL_ASSERT(OK());
}

inline
CO_Tree::iterator::iterator(CO_Tree& source_tree, const dimension_type i)
  : current_index(source_tree.indexes ? (source_tree.indexes + i) : nullptr),
    current_data(source_tree.data ? (source_tree.data + i) : nullptr) {
#if PPL_CO_TREE_EXTRA_DEBUG
  tree = &source_tree;
#endif
  PPL_ASSERT(i != 0);
  PPL_ASSERT(i <= source_tree.reserved_size + 1);
  PPL_ASSERT(source_tree.empty() || source_tree.indexes[i] != unused_index);
  PPL_ASSERT(OK());
}

inline
CO_Tree::iterator::iterator(const tree_iterator& itr)
  : current_index(&(itr.tree.indexes[itr.dfs_index()])),
    current_data(&(itr.tree.data[itr.dfs_index()]))
#if PPL_CO_TREE_EXTRA_DEBUG
  , tree(&(itr.tree))
#endif
{
  PPL_ASSERT(OK());
}

inline
CO_Tree::iterator::iterator(const iterator& itr)
  : current_index(itr.current_index), current_data(itr.current_data)
#if PPL_CO_TREE_EXTRA_DEBUG
  , tree(itr.tree)
#endif
{
  PPL_ASSERT(OK());
}

inline void
CO_Tree::iterator::m_swap(iterator& itr) noexcept {
  using std::swap;
  swap(current_data, itr.current_data);
  swap(current_index, itr.current_index);
#if PPL_CO_TREE_EXTRA_DEBUG
  swap(tree, itr.tree);
#endif
  PPL_ASSERT(OK());
  PPL_ASSERT(itr.OK());
}

inline CO_Tree::iterator&
CO_Tree::iterator::operator=(const tree_iterator& itr) & {
  current_index = &(itr.tree.indexes[itr.dfs_index()]);
  current_data = &(itr.tree.data[itr.dfs_index()]);
#if PPL_CO_TREE_EXTRA_DEBUG
  tree = &(itr.tree);
#endif
  PPL_ASSERT(OK());
  return *this;
}

inline CO_Tree::iterator&
CO_Tree::iterator::operator=(const iterator& itr) & {
  current_index = itr.current_index;
  current_data = itr.current_data;
#if PPL_CO_TREE_EXTRA_DEBUG
  tree = itr.tree;
#endif
  PPL_ASSERT(OK());
  return *this;
}

inline CO_Tree::iterator&
CO_Tree::iterator::operator++() & {
  // Advance both parallel-array pointers past unused slots to the next
  // greater stored key. The right sentinel terminates a scan past the last
  // entry; that sentinel carries no dereferenceable coefficient.
  PPL_ASSERT(current_index != nullptr);
  PPL_ASSERT(current_data != nullptr);
#if PPL_CO_TREE_EXTRA_DEBUG
  PPL_ASSERT(current_index != &(tree->indexes[tree->reserved_size + 1]));
#endif
  ++current_index;
  ++current_data;
  while (*current_index == unused_index) {
    ++current_index;
    ++current_data;
  }

  PPL_ASSERT(OK());
  return *this;
}

inline CO_Tree::iterator&
CO_Tree::iterator::operator--() & {
  // Move both parallel-array pointers backwards past holes to the preceding
  // stored key. The caller must supply an entry after begin or a nonempty
  // end position, so the scan reaches a live slot before the left sentinel.
  PPL_ASSERT(current_index != nullptr);
  PPL_ASSERT(current_data != nullptr);
  --current_index;
  --current_data;
  while (*current_index == unused_index) {
    --current_index;
    --current_data;
  }

  PPL_ASSERT(OK());
  return *this;
}

inline CO_Tree::iterator
CO_Tree::iterator::operator++(int) {
  const iterator itr(*this);
  ++(*this);
  return itr;
}

inline CO_Tree::iterator
CO_Tree::iterator::operator--(int) {
  const iterator itr(*this);
  --(*this);
  return itr;
}

inline CO_Tree::data_type&
CO_Tree::iterator::operator*() const {
  PPL_ASSERT(current_index != nullptr);
  PPL_ASSERT(current_data != nullptr);
  PPL_ASSERT(OK());
#if PPL_CO_TREE_EXTRA_DEBUG
  PPL_ASSERT(current_index != &(tree->indexes[tree->reserved_size + 1]));
#endif
  return *current_data;
}

inline dimension_type
CO_Tree::iterator::index() const {
  PPL_ASSERT(current_index != nullptr);
  PPL_ASSERT(current_data != nullptr);
  PPL_ASSERT(OK());
#if PPL_CO_TREE_EXTRA_DEBUG
  PPL_ASSERT(current_index != &(tree->indexes[tree->reserved_size + 1]));
#endif
  return *current_index;
}

inline bool
CO_Tree::iterator::operator==(const iterator& x) const {
  PPL_ASSERT((current_index == x.current_index)
             == (current_data == x.current_data));
  PPL_ASSERT(OK());
  return (current_index == x.current_index);
}

inline bool
CO_Tree::iterator::operator!=(const iterator& x) const {
  return !(*this == x);
}


template <bool Const>
template <bool Other>
  requires (Const && !Other)
inline
CO_Tree::basic_tree_iterator<Const>::basic_tree_iterator(
  const basic_tree_iterator<Other>& itr)
  : tree(itr.tree), i(itr.i), offset(itr.offset) {
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline
CO_Tree::basic_tree_iterator<Const>::basic_tree_iterator(tree_type& source_tree)
  : tree(source_tree),
    i((tree.reserved_size / 2) + 1),
    offset(i) {
  PPL_ASSERT(tree.reserved_size != 0);
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline
CO_Tree::basic_tree_iterator<Const>::basic_tree_iterator(tree_type& source_tree, const dimension_type node_index)
  : tree(source_tree),
    i(node_index),
    offset(least_significant_one_mask(i)) {
  PPL_ASSERT(tree.reserved_size != 0);
  PPL_ASSERT(node_index <= tree.reserved_size + 1);
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline
CO_Tree::basic_tree_iterator<Const>::basic_tree_iterator(const iterator& itr, tree_type& source_tree)
  : tree(source_tree),
    i(tree.dfs_index(itr)),
    offset(least_significant_one_mask(i)) {
  PPL_ASSERT(tree.reserved_size != 0);
  PPL_ASSERT(itr != tree.end());
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline
CO_Tree::basic_tree_iterator<Const>::basic_tree_iterator(const basic_tree_iterator& itr)
  : tree(itr.tree),
    i(itr.i),
    offset(itr.offset) {
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline CO_Tree::basic_tree_iterator<Const>&
CO_Tree::basic_tree_iterator<Const>::operator=(const basic_tree_iterator& itr) & {
  PPL_ASSERT(&tree == &(itr.tree));
  i = itr.i;
  offset = itr.offset;
  return *this;
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline CO_Tree::basic_tree_iterator<Const>&
CO_Tree::basic_tree_iterator<Const>::operator=(const iterator& itr) & {
  PPL_ASSERT(itr != tree.end());
  i = tree.dfs_index(itr);
  offset = least_significant_one_mask(i);
  return *this;
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline bool
CO_Tree::basic_tree_iterator<Const>::operator==(const basic_tree_iterator& itr) const {
  return i == itr.i;
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline bool
CO_Tree::basic_tree_iterator<Const>::operator!=(const basic_tree_iterator& itr) const {
  return !(*this == itr);
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline void
CO_Tree::basic_tree_iterator<Const>::get_root() {
  i = (tree.reserved_size / 2) + 1;
  offset = i;
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline void
CO_Tree::basic_tree_iterator<Const>::get_left_child() {
  PPL_ASSERT(offset != 0);
  PPL_ASSERT(offset != 1);
  offset /= 2;
  i -= offset;
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline void
CO_Tree::basic_tree_iterator<Const>::get_right_child() {
  PPL_ASSERT(offset != 0);
  PPL_ASSERT(offset != 1);
  offset /= 2;
  i += offset;
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline void
CO_Tree::basic_tree_iterator<Const>::get_parent() {
  PPL_ASSERT(!is_root());
  PPL_ASSERT(offset != 0);
  // In the in-order layout, the least significant set bit is the child
  // offset. Replace it by the next bit to select the complete-tree parent.
  i &= ~offset;
  offset *= 2;
  i |= offset;
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline void
CO_Tree::basic_tree_iterator<Const>::follow_left_children_with_value() {
  // Find the minimum-key occupied node in the current complete subtree.
  // Its in-order storage interval starts offset minus one slots to the left;
  // the current occupied root guarantees that scanning right finds a value.
  PPL_ASSERT(index() != unused_index);
  const dimension_type* p = tree.indexes;
  p += i;
  p -= (offset - 1);
  while (*p == unused_index) {
    ++p;
  }
  const std::ptrdiff_t distance = p - tree.indexes;
  PPL_ASSERT(distance >= 0);
  i = static_cast<dimension_type>(distance);
  offset = least_significant_one_mask(i);
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline void
CO_Tree::basic_tree_iterator<Const>::follow_right_children_with_value() {
  // Find the maximum-key occupied node in the current complete subtree.
  // Its in-order storage interval ends offset minus one slots to the right;
  // the current occupied root guarantees that scanning left finds a value.
  PPL_ASSERT(index() != unused_index);
  const dimension_type* p = tree.indexes;
  p += i;
  p += (offset - 1);
  while (*p == unused_index) {
    --p;
  }
  const std::ptrdiff_t distance = p - tree.indexes;
  PPL_ASSERT(distance >= 0);
  i = static_cast<dimension_type>(distance);
  offset = least_significant_one_mask(i);
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline bool
CO_Tree::basic_tree_iterator<Const>::is_root() const {
  // This is implied by OK(), it is here for reference only.
  PPL_ASSERT(offset <= (tree.reserved_size / 2 + 1));
  return offset == ((tree.reserved_size / 2) + 1);
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline bool
CO_Tree::basic_tree_iterator<Const>::is_right_child() const {
  if (is_root()) {
    return false;
  }
  return (i & (2*offset)) != 0;
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline bool
CO_Tree::basic_tree_iterator<Const>::is_leaf() const {
  return offset == 1;
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline CO_Tree::data_type&
CO_Tree::basic_tree_iterator<Const>::operator*() requires (!Const) {
  return tree.data[i];
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline Coefficient_traits::const_reference
CO_Tree::basic_tree_iterator<Const>::operator*() const {
  return tree.data[i];
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline dimension_type&
CO_Tree::basic_tree_iterator<Const>::index() requires (!Const) {
  return tree.indexes[i];
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline dimension_type
CO_Tree::basic_tree_iterator<Const>::index() const {
  return tree.indexes[i];
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline dimension_type
CO_Tree::basic_tree_iterator<Const>::dfs_index() const {
  return i;
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline dimension_type
CO_Tree::basic_tree_iterator<Const>::get_offset() const {
  return offset;
}

/*!
  @satisfies PPL-SPEC-001629 */
template <bool Const>
inline CO_Tree::height_t
CO_Tree::basic_tree_iterator<Const>::depth() const {
  return integer_log2((tree.reserved_size + 1) / offset);
}

/*!
  @satisfies PPL-SPEC-000605 */
inline void
swap(CO_Tree& x, CO_Tree& y) noexcept {
  x.m_swap(y);
}

/*!
  @satisfies PPL-SPEC-000606 */
inline void
swap(CO_Tree::const_iterator& x, CO_Tree::const_iterator& y) noexcept {
  x.m_swap(y);
}

/*!
  @satisfies PPL-SPEC-000606 */
inline void
swap(CO_Tree::iterator& x, CO_Tree::iterator& y) noexcept {
  x.m_swap(y);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CO_TREE_INLINES_HH)
