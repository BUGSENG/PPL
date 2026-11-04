/* Linear_Expression_Impl class implementation.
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

#include "ppl-config.h"
#include "Linear_Expression_Impl_defs.hh"
#include "Dense_Row_defs.hh"
#include "Sparse_Row_defs.hh"
#include "assertions.hh"
#include <iostream>

namespace Parma_Polyhedra_Library {

/*! @satisfies PPL-SPEC-001628 */
template <>
bool
Linear_Expression_Impl<Dense_Row>::OK() const {
  return (row.size() != 0);
}

/*! @satisfies PPL-SPEC-001628 */
template <>
bool
Linear_Expression_Impl<Sparse_Row>::OK() const {
  // Check the backend invariant: even a constant expression needs slot zero,
  // and the sparse representation must not retain explicitly stored zeroes.
  if (row.size() == 0) {
    return false;
  }
  {
    Sparse_Row::const_iterator i = row.begin();
    for (Sparse_Row::const_iterator i_end = row.end(); i != i_end; ++i) {
      if (*i == 0) {
        std::cerr << "Linear_Expression_Impl<Sparse_Row>::OK() failed."
                  << " row was:\n";
        row.ascii_dump(std::cerr);
        // Found a stored zero.
        return false;
      }
    }
  }
  return true;
}

/*! @satisfies PPL-SPEC-001622 */
template <>
void
Linear_Expression_Impl<Dense_Row>
::remove_space_dimensions(const Variables_Set& vars) {
  PPL_ASSERT(vars.space_dimension() <= space_dimension());
  if (vars.empty()) {
    return;
  }

  // For each variable to be removed, replace the corresponding coefficient
  // by shifting left the coefficient to the right that will be kept.
  Variables_Set::const_iterator vsi = vars.begin();
  Variables_Set::const_iterator vsi_end = vars.end();
  dimension_type dst_col = *vsi+1;
  dimension_type src_col = dst_col + 1;
  for (++vsi; vsi != vsi_end; ++vsi) {
    const dimension_type vsi_col = *vsi+1;
    // Move all columns in between to the left.
    while (src_col < vsi_col) {
      row.swap_coefficients(dst_col++, src_col++);
    }
    ++src_col;
  }
  // Move any remaining columns.
  const dimension_type sz = row.size();
  while (src_col < sz) {
    row.swap_coefficients(dst_col++, src_col++);
  }

  // The number of remaining coefficients is `dst_col'.
  row.resize(dst_col);
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001622 */
template <>
void
Linear_Expression_Impl<Sparse_Row>
::remove_space_dimensions(const Variables_Set& vars) {
  PPL_ASSERT(vars.space_dimension() <= space_dimension());
  if (vars.empty()) {
    return;
  }

  // For each variable to be removed, replace the corresponding coefficient
  // by shifting left the coefficient to the right that will be kept.
  Variables_Set::const_iterator vsi = vars.begin();
  Variables_Set::const_iterator vsi_end = vars.end();
  Sparse_Row::iterator src = row.lower_bound(*vsi + 1);
  const Sparse_Row::iterator& row_end = row.end();
  dimension_type num_removed = 0;
  while (vsi != vsi_end) {
    // Delete the element.
    if ((src != row_end) && (src.index() == (*vsi + 1))) {
      src = row.reset(src);
    }
    ++num_removed;
    ++vsi;
    if (vsi != vsi_end) {
      // Shift left the coefficients in [src.index(), *vsi + 1) by num_removed
      // positions.
      while ((src != row_end) && (src.index() < (*vsi + 1))) {
        row.fast_swap(src.index() - num_removed, src);
        ++src;
      }
    }
    else {
      // Shift left the coefficients in [src.index(), row.size()) by
      // num_removed positions.
      while (src != row_end) {
        row.fast_swap(src.index() - num_removed, src);
        ++src;
      }
    }
  }

  PPL_ASSERT(num_removed == vars.size());

  row.resize(row.size() - num_removed);
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001624 */
template <>
bool
Linear_Expression_Impl<Dense_Row>::is_zero() const {
  for (dimension_type i = row.size(); i-- > 0; ) {
    if (row[i] != 0) {
      return false;
    }
  }
  return true;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
bool
Linear_Expression_Impl<Dense_Row>::all_homogeneous_terms_are_zero() const {
  for (dimension_type i = 1; i < row.size(); ++i) {
    if (row[i] != 0) {
      return false;
    }
  }
  return true;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
bool
Linear_Expression_Impl<Dense_Row>::all_zeroes(dimension_type start,
                                              dimension_type end) const {
  // Test the raw coefficient window, including the constant if start is zero.
  // The end index is excluded; an empty window therefore satisfies the test.
  for (dimension_type i = start; i < end; ++i) {
    if (row[i] != 0) {
      return false;
    }
  }
  return true;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
dimension_type
Linear_Expression_Impl<Dense_Row>::num_zeroes(dimension_type start,
                                              dimension_type end) const {
  // Count zero coefficients in the half-open raw window, rather than counting
  // missing variables. Slot zero is the constant and participates if selected.
  PPL_ASSERT(start <= end);
  dimension_type result = 0;
  for (dimension_type i = start; i < end; ++i) {
    if (row[i] == 0) {
      ++result;
    }
  }
  return result;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
Coefficient
Linear_Expression_Impl<Dense_Row>::gcd(dimension_type start,
                                       dimension_type end) const {
  // Compute the nonnegative gcd of the raw coefficient window. Find a nonzero
  // seed first so that an empty or all-zero window can return zero directly.
  dimension_type i{};

  for (i = start; i < end; ++i) {
    if (row[i] != 0) {
      break;
    }
  }

  if (i == end) {
    return 0;
  }

  PPL_ASSERT(row[i] != 0);

  // Start from a positive magnitude; subsequent gcd steps preserve it.
  Coefficient result = row[i];
  ++i;

  if (result < 0) {
    neg_assign(result);
  }

  // Zero coefficients do not affect the gcd. Once it is one, no remaining
  // coefficient can reduce it, so the rest of the window need not be read.
  for ( ; i < end; ++i) {
    if (row[i] == 0) {
      continue;
    }
    gcd_assign(result, row[i], result);
    if (result == 1) {
      return result;
    }
  }

  return result;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
Coefficient
Linear_Expression_Impl<Sparse_Row>::gcd(dimension_type start,
                                        dimension_type end) const {
  // Compute the gcd using only stored coefficients in the half-open window.
  // Sparse backend entries are nonzero, so an empty iterator range is exactly
  // the all-zero case, and no zero coefficients need to be materialized.
  Sparse_Row::const_iterator i = row.lower_bound(start);
  Sparse_Row::const_iterator i_end = row.lower_bound(end);

  if (i == i_end) {
    return 0;
  }

  PPL_ASSERT(*i != 0);

  // Normalize the seed's sign, then stop as soon as the gcd reaches one:
  // later entries can no longer change that result.
  Coefficient result = *i;
  ++i;

  if (result < 0) {
    neg_assign(result);
  }

  for ( ; i != i_end; ++i) {
    gcd_assign(result, *i, result);
    if (result == 1) {
      return result;
    }
  }

  return result;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
bool
Linear_Expression_Impl<Dense_Row>
::all_zeroes(const Variables_Set& vars) const {
  // Test only the selected variable coefficients. Variable identifiers are
  // shifted by one to skip the raw slot reserved for the constant.
  Variables_Set::const_iterator j = vars.begin();
  Variables_Set::const_iterator j_end = vars.end();

  for ( ; j != j_end; ++j) {
    if (row[*j + 1] != 0) {
      return false;
    }
  }

  return true;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
bool
Linear_Expression_Impl<Sparse_Row>
::all_zeroes(const Variables_Set& vars) const {
  // Walk the sorted variable set against stored nonzero coefficients. Reuse
  // the preceding search position as a hint; an exact stored key proves that
  // the selected variable has a nonzero coefficient.
  Sparse_Row::const_iterator i = row.begin();
  Sparse_Row::const_iterator i_end = row.end();
  Variables_Set::const_iterator j = vars.begin();
  Variables_Set::const_iterator j_end = vars.end();

  for ( ; j != j_end; ++j) {
    i = row.lower_bound(i, *j + 1);
    if (i == i_end) {
      // This and all later selected variables lie beyond the stored support.
      break;
    }
    if (i.index() == (*j + 1)) {
      return false;
    }
  }

  return true;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
bool
Linear_Expression_Impl<Dense_Row>
::all_zeroes_except(const Variables_Set& vars,
                    dimension_type start, dimension_type end) const {
  // Check that every nonzero coefficient in the raw window is among the
  // excluded variable coefficients. The constant has no variable identifier
  // and must still be tested when the window starts at slot zero.
  if (start == end) {
    return true;
  }
  if (start == 0) {
    if (row[0] != 0) {
      return false;
    }
    ++start;
  }
  // Only homogeneous slots remain, so subtract one to look up variable IDs.
  for (dimension_type i = start; i < end; ++i) {
    if ((row[i] != 0) && (vars.count(i - 1) == 0)) {
      return false;
    }
  }
  return true;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
bool
Linear_Expression_Impl<Sparse_Row>
::all_zeroes_except(const Variables_Set& vars,
                    dimension_type start, dimension_type end) const {
  // Check the nonzero support in the raw window, ignoring selected variables.
  // Implicit sparse coefficients already satisfy the zero test. Handle the
  // constant separately because no variable set may exempt slot zero.
  PPL_ASSERT(start <= end);
  if (start == end) {
    return true;
  }
  if (start == 0) {
    if (row.find(0) != row.end()) {
      return false;
    }

    start = 1;
  }

  // Every stored entry is nonzero; each remaining key must therefore name
  // an excluded variable. Raw coefficient keys are one above variable IDs.
  PPL_ASSERT(start != 0);
  PPL_ASSERT(start <= end);
  {
    Sparse_Row::const_iterator i = row.lower_bound(start);
    for (Sparse_Row::const_iterator i_end = row.lower_bound(end); i != i_end; ++i) {
      if (vars.count(i.index() - 1) == 0) {
        return false;
      }
    }
  }

  return true;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
dimension_type
Linear_Expression_Impl<Dense_Row>::last_nonzero() const {
  for (dimension_type i = row.size(); i-- > 0; ) {
    if (row[i] != 0) {
      return i;
    }
  }
  return 0;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
dimension_type
Linear_Expression_Impl<Dense_Row>
::first_nonzero(dimension_type first, dimension_type last) const {
  // Search the half-open raw coefficient window from its low end. Return
  // last when the window is empty or all its coefficients are zero; that
  // sentinel must not be confused with a coefficient position.
  PPL_ASSERT(first <= last);
  PPL_ASSERT(last <= row.size());
  for (dimension_type i = first; i < last; ++i) {
    if (row[i] != 0) {
      return i;
    }
  }

  return last;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
dimension_type
Linear_Expression_Impl<Dense_Row>
::last_nonzero(dimension_type first, dimension_type last) const {
  // Search the half-open raw coefficient window backwards. The failure
  // sentinel is last, even when first is nonzero; unlike the no-argument
  // overload, this overload does not use zero to denote absence.
  PPL_ASSERT(first <= last);
  PPL_ASSERT(last <= row.size());
  for (dimension_type i = last; i-- > first; ) {
    if (row[i] != 0) {
      return i;
    }
  }

  return last;
}

/*! @satisfies PPL-SPEC-001624 */
template <>
void
Linear_Expression_Impl<Dense_Row>
::has_a_free_dimension_helper(std::set<dimension_type>& x) const {
  // Retain only candidate raw indices whose coefficients are zero. Build a
  // separate set so that iteration over the input candidates remains valid;
  // the final swap discards the nonzero positions without adding new ones.
  typedef std::set<dimension_type> set_t;
  set_t result;
  {
    set_t::const_iterator i = x.begin();
    for (set_t::const_iterator i_end = x.end(); i != i_end; ++i) {
      if (row[*i] == 0) {
        (void) result.insert(*i);
      }
    }
  }
  using std::swap;
  swap(x, result);
}

/*! @satisfies PPL-SPEC-001624 */
template <>
void
Linear_Expression_Impl<Sparse_Row>
::has_a_free_dimension_helper(std::set<dimension_type>& x) const {
  // Filter the candidate raw indices against the sorted nonzero support.
  // Keep a candidate when its coefficient is absent from sparse storage.
  // Build the result separately so the input set remains stable during scans.
  typedef std::set<dimension_type> set_t;
  set_t result;
  Sparse_Row::const_iterator itr = row.end();
  Sparse_Row::const_iterator itr_end = row.end();
  set_t::const_iterator i = x.begin();
  set_t::const_iterator i_end = x.end();
  for ( ; i != i_end; ++i) {
    itr = row.lower_bound(itr, *i);
    if (itr == itr_end) {
      break;
    }
    if (itr.index() != *i) {
      (void) result.insert(*i);
    }
  }
  // Once the stored support is exhausted, all remaining candidates denote
  // implicit zeroes and can be retained without further tree searches.
  for ( ; i != i_end; ++i) {
    (void) result.insert(*i);
  }
  using std::swap;
  swap(x, result);
}

/*! @satisfies PPL-SPEC-001626 */
template <>
template <>
bool
Linear_Expression_Impl<Dense_Row>
::have_a_common_variable(const Linear_Expression_Impl<Dense_Row>& y,
                         Variable first, Variable last) const {
  // Look for a variable with nonzero coefficients in both expressions.
  // The variable endpoints map to raw slots one above their identifiers,
  // so the constant is excluded and the upper endpoint remains open.
  const dimension_type start = first.space_dimension();
  const dimension_type end = last.space_dimension();
  PPL_ASSERT(start <= end);
  PPL_ASSERT(end <= row.size());
  PPL_ASSERT(end <= y.row.size());
  for (dimension_type i = start; i < end; ++i) {
    if ((row[i] != 0) && (y.row[i] != 0)) {
      return true;
    }
  }
  return false;
}

/*! @satisfies PPL-SPEC-001626 */
template <>
template <>
bool
Linear_Expression_Impl<Sparse_Row>
::have_a_common_variable(const Linear_Expression_Impl<Dense_Row>& y,
                         Variable first, Variable last) const {
  // Look for shared nonzero support within the half-open variable range.
  // Every stored sparse coefficient is nonzero, so only those positions need
  // probing in the dense operand; implicit sparse zeroes cannot contribute.
  const dimension_type start = first.space_dimension();
  const dimension_type end = last.space_dimension();
  PPL_ASSERT(start <= end);
  PPL_ASSERT(end <= row.size());
  PPL_ASSERT(end <= y.row.size());
  {
    Sparse_Row::const_iterator i = row.lower_bound(start);
    for (Sparse_Row::const_iterator i_end = row.lower_bound(end); i != i_end; ++i) {
      if (y.row[i.index()] != 0) {
        return true;
      }
    }
  }
  return false;
}

/*! @satisfies PPL-SPEC-001626 */
template <>
template <>
bool
Linear_Expression_Impl<Dense_Row>
::have_a_common_variable(const Linear_Expression_Impl<Sparse_Row>& y,
                         Variable first, Variable last) const {
  return y.have_a_common_variable(*this, first, last);
}

/*! @satisfies PPL-SPEC-001626 */
template <>
template <>
bool
Linear_Expression_Impl<Sparse_Row>
::have_a_common_variable(const Linear_Expression_Impl<Sparse_Row>& y,
                         Variable first, Variable last) const {
  // Intersect the two sorted nonzero supports within the variable range.
  // Equal stored keys prove a common variable without reading its coefficient,
  // because sparse expression backends never retain explicitly stored zeroes.
  const dimension_type start = first.space_dimension();
  const dimension_type end = last.space_dimension();
  PPL_ASSERT(start <= end);
  PPL_ASSERT(end <= row.size());
  PPL_ASSERT(end <= y.row.size());
  Sparse_Row::const_iterator i = row.lower_bound(start);
  Sparse_Row::const_iterator i_end = row.lower_bound(end);
  Sparse_Row::const_iterator j = y.row.lower_bound(start);
  Sparse_Row::const_iterator j_end = y.row.lower_bound(end);
  while ((i != i_end) && (j != j_end)) {
    if (i.index() == j.index()) {
      return true;
    }
    // The smaller key cannot match this or any later key in the other
    // support. Advance only that iterator to retain all possible matches.
    if (i.index() < j.index()) {
      ++i;
    }
    else {
      ++j;
    }
  }
  return false;
}

/*! @satisfies PPL-SPEC-001627 */
template <>
void
Linear_Expression_Impl<Dense_Row>::const_iterator
::skip_zeroes_forward() {
  while ((itr != row->end()) && (*itr == 0)) {
    ++itr;
  }
}

/*! @satisfies PPL-SPEC-001627 */
template <>
void
Linear_Expression_Impl<Dense_Row>::const_iterator
::skip_zeroes_backward() {
  PPL_ASSERT(itr.index() > 0);
  while (*itr == 0) {
    PPL_ASSERT(itr.index() > 1);
    --itr;
  }
}

} // namespace Parma_Polyhedra_Library
