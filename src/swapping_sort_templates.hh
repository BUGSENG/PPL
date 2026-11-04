/* Sorting objects for which copies cost more than swaps.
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

#ifndef PPL_SWAPPING_SORT_TEMPLATES_HH
#define PPL_SWAPPING_SORT_TEMPLATES_HH 1

#include "globals_defs.hh"
#include <vector>
#include <algorithm>

namespace Parma_Polyhedra_Library {

namespace Implementation {

/*!
  @satisfies PPL-SPEC-000531 Borrows offset entries for comparisons with a stored comparator. */
template <typename RA_Container, typename Compare>
struct Indirect_Sort_Compare {
  typedef typename RA_Container::size_type size_type;

  /*!
    @satisfies PPL-SPEC-000531 Stores the borrowed container, base and comparator copy. */
  Indirect_Sort_Compare(const RA_Container& cont,
                        size_type base = size_type{0},
                        Compare comp = Compare())
    : container(cont), base_index(base), compare(comp) {
  }

  /*!
    @satisfies PPL-SPEC-000531 Compares the current values at the computed offset indices. */
  bool operator()(size_type i, size_type j) const {
    return compare(container[base_index + i], container[base_index + j]);
  }

  const RA_Container& container;
  const size_type base_index;
  const Compare compare;
}; // struct Indirect_Sort_Compare

/*!
  @satisfies PPL-SPEC-000532 Borrows offset entries for equality comparisons. */
template <typename RA_Container>
struct Indirect_Unique_Compare {
  typedef typename RA_Container::size_type size_type;

  /*!
    @satisfies PPL-SPEC-000532 Stores the borrowed container and base. */
  Indirect_Unique_Compare(const RA_Container& cont, size_type base = size_type{0})
    : container(cont), base_index(base) {
  }

  /*!
    @satisfies PPL-SPEC-000532 Compares current offset entries for equality. */
  bool operator()(size_type i, size_type j) const {
    return container[base_index + i] == container[base_index + j];
  }

  const RA_Container& container;
  const size_type base_index;
}; // struct Indirect_Unique_Compare

/*!
  @satisfies PPL-SPEC-000533 Exchanges indexed values through standard and argument-dependent swap lookup. */
template <typename RA_Container>
struct Indirect_Swapper {
  typedef typename RA_Container::size_type size_type;

  /*!
    @satisfies PPL-SPEC-000533 Stores a mutable borrowing and base. */
  Indirect_Swapper(RA_Container& cont, size_type base = size_type{0})
    : container(cont), base_index(base) {
  }

  /*! \brief Swaps the two entries selected relative to the stored base index.

    The borrowed container must be live and both translated indices valid.
    Use unqualified swap with std::swap available; element self-swap and
    exception behavior apply.

    @satisfies PPL-SPEC-000533
  */
  void operator()(size_type i, size_type j) const {
    using std::swap;
    swap(container[base_index + i], container[base_index + j]);
  }

  RA_Container& container;
  const size_type base_index;
}; // struct Indirect_Swapper

/*!
  @satisfies PPL-SPEC-000534 Applies the same sequential indexed swaps to two borrowed containers. */
template <typename RA_Container1, typename RA_Container2>
struct Indirect_Swapper2 {
  typedef typename RA_Container1::size_type size_type;

  /*!
    @satisfies PPL-SPEC-000534 Stores both mutable container borrows. */
  Indirect_Swapper2(RA_Container1& cont1, RA_Container2& cont2)
    : container1(cont1), container2(cont2) {
  }

  /*!
    @satisfies PPL-SPEC-000534 Swaps first-container entries and then second-container entries. */
  void operator()(size_type i, size_type j) const {
    using std::swap;
    swap(container1[i], container1[j]);
    swap(container2[i], container2[j]);
  }

  RA_Container1& container1;
  RA_Container2& container2;
}; // struct Indirect_Swapper2

/*!
  @satisfies PPL-SPEC-000535 Establishes the sorted distinct prefix while retaining every complete owned record.
    @satisfies PPL-SPEC-000536 Checks abandonment while only private indices change and preserves owned permutations on comparator failures.
*/
template <typename Sort_Comparer, typename Unique_Comparer, typename Swapper>
typename Sort_Comparer::size_type
indirect_sort_and_unique(typename Sort_Comparer::size_type num_elems,
                         Sort_Comparer sort_cmp,
                         Unique_Comparer unique_cmp,
                         Swapper indirect_swap) {
  typedef typename Sort_Comparer::size_type index_type;
  // `iv' is a vector of indices for the portion of rows to be sorted.
  PPL_ASSERT(num_elems >= 2);
  maybe_abandon();
  std::vector<index_type> iv;
  iv.reserve(num_elems);
  {
    index_type i = 0;
    for (index_type i_end = num_elems; i != i_end; ++i) {
      iv.push_back(i);
    }
  }

  typedef typename std::vector<index_type>::iterator Iter;
  const Iter iv_begin = iv.begin();
  Iter iv_end = iv.end();

  // Sort `iv' by comparing the rows indexed by its elements.
  // Only the private index vector changes here, so cancellation preserves
  // the indexed rows and any associated saturation matrix.  Share the
  // countdown across comparator copies and amortize the cancellation check.
  //! Comparisons between abandonment checks during index sorting.
  constexpr unsigned int comparisons_per_abandon_check = 1024;
  unsigned int comparisons_until_check = comparisons_per_abandon_check;
  std::sort(iv_begin, iv_end,
            [&sort_cmp, &comparisons_until_check](index_type i, index_type j) {
              if (--comparisons_until_check == 0) {
                comparisons_until_check = comparisons_per_abandon_check;
                maybe_abandon();
              }
              return sort_cmp(i, j);
            });
  // Check again before the first mutation of the indexed containers.
  maybe_abandon();

  // Swap the indexed rows according to `iv':
  // for each index `i', the element that should be placed in
  // position dst = i is the one placed in position src = iv[i].
  for (index_type i = num_elems; i-- > 0; ) {
    if (i != iv[i]) {
      index_type dst = i;
      index_type src = iv[i];
      do {
        indirect_swap(src, dst);
        iv[dst] = dst;
        dst = src;
        src = iv[dst];
      } while (i != src);
      iv[dst] = dst;
    }
  }

  // Restore `iv' indices to 0 .. num_elems-1 for the call to unique.
  for (index_type i = num_elems; i-- > 0; ) {
    iv[i] = i;
  }

  // Unique `iv' by comparing the rows indexed by its elements.
  iv_end = std::unique(iv_begin, iv_end, unique_cmp);

  const index_type num_sorted = static_cast<index_type>(iv_end - iv_begin);
  const index_type num_duplicates = num_elems - num_sorted;
  if (num_duplicates == 0) {
    return 0;
  }

  // There were duplicates: swap the rows according to `iv'.
  index_type dst = 0;
  while ((dst < num_sorted) && (dst == iv[dst])) {
    ++dst;
  }
  if (dst == num_sorted) {
    return num_duplicates;
  }
  do {
    const index_type src = iv[dst];
    indirect_swap(src, dst);
    ++dst;
  }
  while (dst < num_sorted);
  return num_duplicates;
}

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_SWAPPING_SORT_TEMPLATES_HH)
