/* Linear_Expression_Impl class implementation: non-inline template functions.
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

#ifndef PPL_LINEAR_EXPRESSION_IMPL_TEMPLATES_HH
#define PPL_LINEAR_EXPRESSION_IMPL_TEMPLATES_HH 1

#include "Dense_Row_defs.hh"
#include "Exact_Arithmetic.hh"
#include "Coefficient_Row_Products.hh"
#include "Sparse_Row_defs.hh"

#include "Constraint_defs.hh"
#include "Generator_defs.hh"
#include "Grid_Generator_defs.hh"
#include "Congruence_defs.hh"
#include <memory>
#include <stdexcept>
#include <iostream>
#include <type_traits>

namespace Parma_Polyhedra_Library {

/*!
  @satisfies PPL-SPEC-001622 */
template <typename Row>
inline bool
Linear_Expression_Impl<Row>
::coefficient_is_owned(const Coefficient& n) const {
#if !defined(NDEBUG)
  if constexpr (std::is_reference<Coefficient_traits::const_reference>::value) {
    for (typename Row::const_iterator i = row.begin(), i_end = row.end();
         i != i_end; ++i) {
      if (std::addressof(*i) == std::addressof(n)) {
        return true;
      }
    }
  }
#else
  (void) n;
#endif // !defined(NDEBUG)
  return false;
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
Linear_Expression_Impl<Row>
::Linear_Expression_Impl(const Linear_Expression_Impl& e) {
  construct(e);
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
template <typename Row2>
Linear_Expression_Impl<Row>
::Linear_Expression_Impl(const Linear_Expression_Impl<Row2>& e) {
  construct(e);
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
Linear_Expression_Impl<Row>
::Linear_Expression_Impl(const Linear_Expression_Interface& e) {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&e); p != nullptr) {
    construct(*p);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&e);
           sparse_p != nullptr) {
    construct(*sparse_p);
  }
  else {
    // Add implementations for other derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
Linear_Expression_Impl<Row>
::Linear_Expression_Impl(const Linear_Expression_Interface& e,
                         dimension_type space_dim) {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&e); p != nullptr) {
    construct(*p, space_dim);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&e);
           sparse_p != nullptr) {
    construct(*sparse_p, space_dim);
  }
  else {
    // Add implementations for other derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
template <typename Row2>
void
Linear_Expression_Impl<Row>
::linear_combine(const Linear_Expression_Impl<Row2>& y, Variable i) {
  PPL_EXPECT(static_cast<const void*>(this) != static_cast<const void*>(&y));
  PPL_ASSERT(space_dimension() == y.space_dimension());
  PPL_ASSERT(i.space_dimension() <= space_dimension());
  linear_combine(y, i.space_dimension());
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
template <typename Row2>
void
Linear_Expression_Impl<Row>
::linear_combine(const Linear_Expression_Impl<Row2>& y, dimension_type i) {
  PPL_EXPECT(static_cast<const void*>(this) != static_cast<const void*>(&y));
  const Linear_Expression_Impl& x = *this;
  PPL_ASSERT(i < x.space_dimension() + 1);
  PPL_ASSERT(x.space_dimension() == y.space_dimension());
  Coefficient_traits::const_reference x_i = x.row.get(i);
  Coefficient_traits::const_reference y_i = y.row.get(i);
  PPL_ASSERT(x_i != 0);
  PPL_ASSERT(y_i != 0);
  PPL_DIRTY_TEMP_COEFFICIENT(normalized_x_v);
  PPL_DIRTY_TEMP_COEFFICIENT(normalized_y_v);
  // Divide both pivots by their gcd before cross-multiplying: the
  // resulting integer combination cancels slot i with smaller factors.
  normalize2(x_i, y_i, normalized_x_v, normalized_y_v);
  neg_assign(normalized_x_v);
  linear_combine(y, normalized_y_v, normalized_x_v);
  // We cannot use x_i here because it may have been invalidated by
  // linear_combine().
  assert(x.row.get(i) == 0);
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
template <typename Row2>
void
Linear_Expression_Impl<Row>
::linear_combine(const Linear_Expression_Impl<Row2>& y,
                 Coefficient_traits::const_reference c1,
                 Coefficient_traits::const_reference c2) {
  // Combine the shared coordinate prefix, then handle coefficients beyond
  // the shorter expression with the appropriate target or source scale.
  PPL_EXPECT(static_cast<const void*>(this) != static_cast<const void*>(&y));
  PPL_EXPECT(!coefficient_is_owned(c1));
  PPL_EXPECT(!coefficient_is_owned(c2));
  PPL_ASSERT(c1 != 0);
  PPL_ASSERT(c2 != 0);
  const dimension_type x_space_dim = space_dimension();
  const dimension_type y_space_dim = y.space_dimension();
  if (x_space_dim != y_space_dim) {
    if (x_space_dim < y_space_dim) {
      set_space_dimension(y_space_dim);
    }
    else if (c1 != 1) {
      mul_assign(c1, y_space_dim + 1, x_space_dim + 1);
    }
    else {
      // The extra coefficients already have unit scaling and need no change.
    }
  }
  linear_combine(y, c1, c2, dimension_type{0}, y_space_dim + 1);
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
template <typename Row2>
void
Linear_Expression_Impl<Row>
::linear_combine_lax(const Linear_Expression_Impl<Row2>& y,
                     Coefficient_traits::const_reference c1,
                     Coefficient_traits::const_reference c2) {
  // Combine the shared coordinate prefix, then handle coefficients beyond
  // the shorter expression with the appropriate target or source scale.
  PPL_EXPECT(static_cast<const void*>(this) != static_cast<const void*>(&y));
  PPL_EXPECT(!coefficient_is_owned(c1));
  PPL_EXPECT(!coefficient_is_owned(c2));
  const dimension_type x_space_dim = space_dimension();
  const dimension_type y_space_dim = y.space_dimension();
  if (x_space_dim != y_space_dim) {
    if (x_space_dim < y_space_dim) {
      set_space_dimension(y_space_dim);
    }
    else if (c1 != 1) {
      mul_assign(c1, y_space_dim + 1, x_space_dim + 1);
    }
    else {
      // The extra coefficients already have unit scaling and need no change.
    }
  }
  linear_combine_lax(y, c1, c2, dimension_type{0}, y_space_dim + 1);
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001626 */
template <typename Row>
template <typename Row2>
int
Linear_Expression_Impl<Row>
::compare(const Linear_Expression_Impl<Row2>& y) const {
  const Linear_Expression_Impl& x = *this;
  // Compare all the coefficients of the row starting from position 1.
  // NOTE: x and y may be of different size.
  typename Row::const_iterator i = x.row.lower_bound(1);
  typename Row::const_iterator i_end = x.row.end();
  typename Row2::const_iterator j = y.row.lower_bound(1);
  typename Row2::const_iterator j_end = y.row.end();
  while ((i != i_end) && (j != j_end)) {
    if (i.index() < j.index()) {
      const int s = sgn(*i);
      if (s != 0) {
        return 2*s;
      }
      ++i;
      continue;
    }
    if (i.index() > j.index()) {
      const int s = sgn(*j);
      if (s != 0) {
        return -2*s;
      }
      ++j;
      continue;
    }
    PPL_ASSERT(i.index() == j.index());
    const int s = cmp(*i, *j);
    if (s < 0) {
      return -2;
    }
    if (s > 0) {
      return 2;
    }
    PPL_ASSERT(s == 0);
    ++i;
    ++j;
  }
  for ( ; i != i_end; ++i) {
    const int s = sgn(*i);
    if (s != 0) {
      return 2*s;
    }
  }
  for ( ; j != j_end; ++j) {
    const int s = sgn(*j);
    if (s != 0) {
      return -2*s;
    }
  }

  // If all the coefficients in `x' equal all the coefficients in `y'
  // (starting from position 1) we compare coefficients in position 0,
  // i.e., inhomogeneous terms.
  const int comp = cmp(x.row.get(0), y.row.get(0));
  if (comp > 0) {
    return 1;
  }
  if (comp < 0) {
    return -1;
  }
  PPL_ASSERT(comp == 0);

  // `x' and `y' are equal.
  return 0;
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
Linear_Expression_Impl<Row>::Linear_Expression_Impl(const Variable v) {
  if (v.space_dimension() > max_space_dimension()) {
    throw std::length_error("Linear_Expression_Impl::"
                            "Linear_Expression_Impl(v):\n"
                            "v exceeds the maximum allowed "
                            "space dimension.");
  }
  set_space_dimension(v.space_dimension());
  (*this) += v;
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001626 */
template <typename Row>
template <typename Row2>
bool
Linear_Expression_Impl<Row>
::is_equal_to(const Linear_Expression_Impl<Row2>& x) const {
  return row == x.row;
}

/*!
  @satisfies PPL-SPEC-001628 */
template <typename Row>
void
Linear_Expression_Impl<Row>::get_row(Dense_Row& r) const {
  r = this->row;
}

/*!
  @satisfies PPL-SPEC-001628 */
template <typename Row>
void
Linear_Expression_Impl<Row>::get_row(Sparse_Row& r) const {
  r = this->row;
}

/*!
  @satisfies PPL-SPEC-001622 */
template <typename Row>
void
Linear_Expression_Impl<Row>
::permute_space_dimensions(const std::vector<Variable>& cycle) {
  // Rotate coefficients through the supplied variable cycle. A two-element
  // cycle needs only a swap; longer cycles preserve one coefficient while
  // shifting the rest, erasing the saved value if it is zero.
  const dimension_type n = cycle.size();
  if (n < 2) {
    return;
  }

  if (n == 2) {
    row.swap_coefficients(cycle[0].space_dimension(),
                          cycle[1].space_dimension());
  }
  else {
    PPL_DIRTY_TEMP_COEFFICIENT(tmp);
    tmp = row.get(cycle.back().space_dimension());
    for (dimension_type i = n - 1; i-- > 0; ) {
      row.swap_coefficients(cycle[i + 1].space_dimension(),
                            cycle[i].space_dimension());
    }
    if (tmp == 0) {
      row.reset(cycle[0].space_dimension());
    }
    else {
      using std::swap;
      swap(tmp, row[cycle[0].space_dimension()]);
    }
  }
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
template <typename Row2>
Linear_Expression_Impl<Row>&
Linear_Expression_Impl<Row>::operator+=(const Linear_Expression_Impl<Row2>& e) & {
  // Handle self-addition in place before using the distinct-source linear
  // combination path.
  if (static_cast<const void*>(this) == static_cast<const void*>(&e)) {
    {
      typename Row::iterator i = row.begin();
      for (typename Row::iterator i_end = row.end(); i != i_end; ++i) {
        *i += *i;
      }
    }
    PPL_ASSERT(OK());
    return *this;
  }
  linear_combine(e, Coefficient_one(), Coefficient_one());
  return *this;
}

/*! \relates Parma_Polyhedra_Library::Linear_Expression_Impl
    @satisfies PPL-SPEC-001623
*/
template <typename Row>
Linear_Expression_Impl<Row>&
Linear_Expression_Impl<Row>::operator+=(const Variable v) & {
  // Extend the expression if the variable lies beyond its current dimension.
  // After updating its coefficient, erase a cancelled entry so the sparse
  // backend does not retain an unnecessary stored zero.
  const dimension_type v_space_dim = v.space_dimension();
  if (v_space_dim > Linear_Expression_Impl<Row>::max_space_dimension()) {
    throw std::length_error("Linear_Expression_Impl& "
                            "operator+=(e, v):\n"
                            "v exceeds the maximum allowed space dimension.");
  }
  if (space_dimension() < v_space_dim) {
    set_space_dimension(v_space_dim);
  }
  typename Row::iterator itr = row.insert(v_space_dim);
  ++(*itr);
  if (*itr == 0) {
    (void) row.reset(itr);
  }
  PPL_ASSERT(OK());
  return *this;
}

/*! \relates Parma_Polyhedra_Library::Linear_Expression_Impl
    @satisfies PPL-SPEC-001623
*/
template <typename Row>
template <typename Row2>
Linear_Expression_Impl<Row>&
Linear_Expression_Impl<Row>::operator-=(const Linear_Expression_Impl<Row2>& e2) & {
  // Self-subtraction clears the row directly; other sources use the shared
  // linear combination path.
  if (static_cast<const void*>(this) == static_cast<const void*>(&e2)) {
    row.clear();
    PPL_ASSERT(OK());
    return *this;
  }
  linear_combine(e2, Coefficient_one(), -1);
  return *this;
}

/*! \relates Parma_Polyhedra_Library::Linear_Expression_Impl
    @satisfies PPL-SPEC-001623
*/
template <typename Row>
Linear_Expression_Impl<Row>&
Linear_Expression_Impl<Row>::operator-=(const Variable v) & {
  // Extend the expression if the variable lies beyond its current dimension.
  // After updating its coefficient, erase a cancelled entry so the sparse
  // backend does not retain an unnecessary stored zero.
  const dimension_type v_space_dim = v.space_dimension();
  if (v_space_dim > Linear_Expression_Impl<Row>::max_space_dimension()) {
    throw std::length_error("Linear_Expression_Impl& "
                            "operator-=(e, v):\n"
                            "v exceeds the maximum allowed space dimension.");
  }
  if (space_dimension() < v_space_dim) {
    set_space_dimension(v_space_dim);
  }
  typename Row::iterator itr = row.insert(v_space_dim);
  --(*itr);
  if (*itr == 0) {
    (void) row.reset(itr);
  }
  PPL_ASSERT(OK());
  return *this;
}

/*! \relates Parma_Polyhedra_Library::Linear_Expression_Impl
    @satisfies PPL-SPEC-001623
*/
template <typename Row>
Linear_Expression_Impl<Row>&
Linear_Expression_Impl<Row>::operator*=(Coefficient_traits::const_reference n) & {
  // Multiplication by zero clears the row; otherwise scale its stored
  // coefficients, using the caller's non-aliasing factor.
  PPL_EXPECT(!coefficient_is_owned(n));
  if (n == 0) {
    row.clear();
    PPL_ASSERT(OK());
    return *this;
  }
  {
    typename Row::iterator i = row.begin();
    for (typename Row::iterator i_end = row.end(); i != i_end; ++i) {
      (*i) *= n;
    }
  }
  PPL_ASSERT(OK());
  return *this;
}

/*! \relates Parma_Polyhedra_Library::Linear_Expression_Impl
    @satisfies PPL-SPEC-001623
*/
template <typename Row>
Linear_Expression_Impl<Row>&
Linear_Expression_Impl<Row>::operator/=(Coefficient_traits::const_reference n) & {
  // Integer division may turn a stored coefficient into zero. Use the
  // erasure result as the next iterator because removal invalidates the
  // previous row position.
  PPL_EXPECT(!coefficient_is_owned(n));
  typename Row::iterator i = row.begin();
  const typename Row::iterator& i_end = row.end();
  while (i != i_end) {
    (*i) /= n;
    if (*i == 0) {
      i = row.reset(i);
    }
    else {
      ++i;
    }
  }
  PPL_ASSERT(OK());
  return *this;
}

/*! \relates Parma_Polyhedra_Library::Linear_Expression_Impl
    @satisfies PPL-SPEC-001623
*/
template <typename Row>
void
Linear_Expression_Impl<Row>::negate() {
  {
    typename Row::iterator i = row.begin();
    for (typename Row::iterator i_end = row.end(); i != i_end; ++i) {
      neg_assign(*i);
    }
  }
  PPL_ASSERT(OK());
}

/*! \relates Parma_Polyhedra_Library::Linear_Expression_Impl
    @satisfies PPL-SPEC-001623
*/
template <typename Row>
Linear_Expression_Impl<Row>&
Linear_Expression_Impl<Row>::add_mul_assign(Coefficient_traits::const_reference n,
                                            const Variable v) & {
  // Extend the expression if the variable lies beyond its current dimension.
  // After updating its coefficient, erase a cancelled entry so the sparse
  // backend does not retain an unnecessary stored zero.
  PPL_EXPECT(!coefficient_is_owned(n));
  const dimension_type v_space_dim = v.space_dimension();
  if (v_space_dim > Linear_Expression_Impl<Row>::max_space_dimension()) {
    throw std::length_error("Linear_Expression_Impl& "
                            "add_mul_assign(e, n, v):\n"
                            "v exceeds the maximum allowed space dimension.");
  }
  if (space_dimension() < v_space_dim) {
    set_space_dimension(v_space_dim);
  }
  if (n == 0) {
    return *this;
  }
  typename Row::iterator itr = row.insert(v_space_dim);
  (*itr) += n;
  if (*itr == 0) {
    (void) row.reset(itr);
  }
  PPL_ASSERT(OK());
  return *this;
}

/*! \relates Parma_Polyhedra_Library::Linear_Expression_Impl
    @satisfies PPL-SPEC-001623
*/
template <typename Row>
Linear_Expression_Impl<Row>&
Linear_Expression_Impl<Row>
::sub_mul_assign(Coefficient_traits::const_reference n,
                 const Variable v) & {
  // Extend the expression if the variable lies beyond its current dimension.
  // After updating its coefficient, erase a cancelled entry so the sparse
  // backend does not retain an unnecessary stored zero.
  PPL_EXPECT(!coefficient_is_owned(n));
  const dimension_type v_space_dim = v.space_dimension();
  if (v_space_dim > Linear_Expression_Impl<Row>::max_space_dimension()) {
    throw std::length_error("Linear_Expression_Impl& "
                            "sub_mul_assign(e, n, v):\n"
                            "v exceeds the maximum allowed space dimension.");
  }
  if (space_dimension() < v_space_dim) {
    set_space_dimension(v_space_dim);
  }
  if (n == 0) {
    return *this;
  }
  typename Row::iterator itr = row.insert(v_space_dim);
  (*itr) -= n;
  if (*itr == 0) {
    (void) row.reset(itr);
  }
  PPL_ASSERT(OK());
  return *this;
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
template <typename Row2>
void
Linear_Expression_Impl<Row>
::add_mul_assign(Coefficient_traits::const_reference factor,
                 const Linear_Expression_Impl<Row2>& y) {
  PPL_EXPECT(static_cast<const void*>(this) != static_cast<const void*>(&y));
  PPL_EXPECT(!coefficient_is_owned(factor));
  if (factor != 0) {
    linear_combine(y, Coefficient_one(), factor);
  }
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
template <typename Row2>
void
Linear_Expression_Impl<Row>
::sub_mul_assign(Coefficient_traits::const_reference factor,
                 const Linear_Expression_Impl<Row2>& y) {
  PPL_EXPECT(static_cast<const void*>(this) != static_cast<const void*>(&y));
  PPL_EXPECT(!coefficient_is_owned(factor));
  if (factor != 0) {
    linear_combine(y, Coefficient_one(), -factor);
  }
}

/*!
  @satisfies PPL-SPEC-001628 */
template <typename Row>
void
Linear_Expression_Impl<Row>::print(std::ostream& s) const {
  PPL_DIRTY_TEMP_COEFFICIENT(ev);
  bool first = true;
  {
    typename Row::const_iterator i = row.lower_bound(1);
    for (typename Row::const_iterator i_end = row.end(); i != i_end; ++i) {
      ev = *i;
      if (ev == 0) {
        continue;
      }
      if (!first) {
        if (ev > 0) {
          s << " + ";
        }
        else {
          s << " - ";
          neg_assign(ev);
        }
      }
      else {
        first = false;
      }
      if (ev == -1) {
        s << "-";
      }
      else if (ev != 1) {
        s << ev << "*";
      }
      else {
        // A coefficient of one is implicit in the variable's printed form.
      }
      (void) IO_Operators::operator<<(s, Variable(i.index() - 1));
    }
  }
  // Inhomogeneous term.
  PPL_DIRTY_TEMP_COEFFICIENT(it);
  it = row[0];
  if (it != 0) {
    if (!first) {
      if (it > 0) {
        s << " + ";
      }
      else {
        s << " - ";
        neg_assign(it);
      }
    }
    else {
      first = false;
    }
    s << it;
  }

  if (first) {
    // The null linear expression.
    s << Coefficient_zero();
  }
}

/*!
  @satisfies PPL-SPEC-001624 */
template <typename Row>
Coefficient_traits::const_reference
Linear_Expression_Impl<Row>::get(dimension_type i) const {
  return row.get(i);
}

/*!
  @satisfies PPL-SPEC-001624 */
template <typename Row>
void
Linear_Expression_Impl<Row>
::set(dimension_type i, Coefficient_traits::const_reference n) {
  // A zero coefficient can be represented by an absent row entry.
  // Erase it through the row abstraction rather than forcing stored zeroes.
  if (n == 0) {
    row.reset(i);
  }
  else {
    (void) row.insert(i, n);
  }
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
void
Linear_Expression_Impl<Row>
::exact_div_assign(Coefficient_traits::const_reference c,
                   dimension_type start, dimension_type end) {
  PPL_EXPECT(!coefficient_is_owned(c));
  // NOTE: Since all coefficients in [start,end) are multiple of c,
  // each of the resulting coefficients will be nonzero iff the initial
  // coefficient was.
  {
    typename Row::iterator i = row.lower_bound(start);
    for (typename Row::iterator i_end = row.lower_bound(end); i != i_end; ++i) {
      Parma_Polyhedra_Library::exact_div_assign(*i, *i, c);
    }
  }
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
void
Linear_Expression_Impl<Row>
::mul_assign(Coefficient_traits::const_reference n,
                   dimension_type start, dimension_type end) {
  // Treat zero scaling as erasure of the selected window; otherwise visit
  // only retained entries between its bounds.
  PPL_EXPECT(!coefficient_is_owned(n));
  if (n == 0) {
    typename Row::iterator i = row.lower_bound(start);
    const typename Row::iterator& i_end = row.end();
    while ((i != i_end) && (i.index() < end)) {
      i = row.reset(i);
    }
  }
  else {
    {
      typename Row::iterator i = row.lower_bound(start);
      for (typename Row::iterator i_end = row.lower_bound(end); i != i_end; ++i) {
        (*i) *= n;
      }
    }
  }
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
template <typename Row2>
void
Linear_Expression_Impl<Row>
::linear_combine(const Linear_Expression_Impl<Row2>& y,
                 Coefficient_traits::const_reference c1,
                 Coefficient_traits::const_reference c2,
                 dimension_type start, dimension_type end) {
  // Form c1*x_i + c2*y_i over raw slots [start, end) in the row backend.
  // The distinct source and scalars that do not alias target coefficients
  // remain stable while target entries are overwritten.
  PPL_EXPECT(static_cast<const void*>(this) != static_cast<const void*>(&y));
  PPL_EXPECT(!coefficient_is_owned(c1));
  PPL_EXPECT(!coefficient_is_owned(c2));
  Parma_Polyhedra_Library::linear_combine(row, y.row, c1, c2, start, end);
  PPL_ASSERT(OK());
}

/*! \brief Replaces the selected range by a scaled linear combination,
    preserving sparse storage without explicit zero entries.
    @satisfies PPL-SPEC-000079
*/
template <typename Row>
template <typename Row2>
void
Linear_Expression_Impl<Row>
::linear_combine_lax(const Linear_Expression_Impl<Row2>& y,
                     Coefficient_traits::const_reference c1,
                     Coefficient_traits::const_reference c2,
                     dimension_type start, dimension_type end) {
  PPL_EXPECT(static_cast<const void*>(this) != static_cast<const void*>(&y));
  PPL_EXPECT(!coefficient_is_owned(c1));
  PPL_EXPECT(!coefficient_is_owned(c2));
  PPL_ASSERT(start <= end);
  PPL_ASSERT(end <= row.size());
  PPL_ASSERT(end <= y.row.size());
  // Zero factors need separate paths: sparse rows cannot retain explicit
  // zeros, and replacing a window must also erase target-only positions.
  if (c1 == 0) {
    if (c2 == 0) {
      PPL_ASSERT(c1 == 0);
      PPL_ASSERT(c2 == 0);
      typename Row::iterator i = row.lower_bound(start);
      const typename Row::iterator& i_end = row.end();
      while ((i != i_end) && (i.index() < end)) {
        i = row.reset(i);
      }
    }
    else {
      PPL_ASSERT(c1 == 0);
      PPL_ASSERT(c2 != 0);

      typename Row::iterator i = row.lower_bound(start);
      const typename Row::iterator& i_end = row.end();
      typename Row2::const_iterator j = y.row.lower_bound(start);
      typename Row2::const_iterator j_last = y.row.lower_bound(end);

      while ((i != i_end) && (i.index() < end) && (j != j_last)) {
        if constexpr (std::is_same_v<Row, Sparse_Row>
                      && std::is_same_v<Row2, Dense_Row>) {
          if (*j == 0) {
            ++j;
            continue;
          }
        }
        if (i.index() < j.index()) {
          i = row.reset(i);
          continue;
        }
        if (i.index() > j.index()) {
          i = row.insert(i, j.index(), *j);
          (*i) *= c2;
          ++i;
          ++j;
          continue;
        }
        PPL_ASSERT(i.index() == j.index());
        (*i) = (*j);
        (*i) *= c2;
        ++i;
        ++j;
      }
      while ((i != i_end) && (i.index() < end)) {
        i = row.reset(i);
      }
      while (j != j_last) {
        if constexpr (std::is_same_v<Row, Sparse_Row>
                      && std::is_same_v<Row2, Dense_Row>) {
          if (*j == 0) {
            ++j;
            continue;
          }
        }
        i = row.insert(i, j.index(), *j);
        (*i) *= c2;
        // No need to increment i here.
        ++j;
      }
    }
  }
  else {
    if (c2 == 0) {
      PPL_ASSERT(c1 != 0);
      PPL_ASSERT(c2 == 0);
      {
        typename Row::iterator i = row.lower_bound(start);
        for (typename Row::iterator i_end = row.lower_bound(end); i != i_end; ++i) {
          (*i) *= c1;
        }
      }
    }
    else {
      PPL_ASSERT(c1 != 0);
      PPL_ASSERT(c2 != 0);
      Parma_Polyhedra_Library::linear_combine(row, y.row, c1, c2, start, end);
    }
  }
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
void
Linear_Expression_Impl<Row>::sign_normalize() {
  // Use the first nonzero homogeneous coefficient to choose the row sign;
  // when it is negative, negate the constant slot as well.
  typename Row::iterator i = row.lower_bound(1);
  typename Row::iterator i_end = row.end();

  for ( ; i != i_end; ++i) {
    if (*i != 0) {
      break;
    }
  }

  if ((i != i_end) && (*i < 0)) {
    for ( ; i != i_end; ++i) {
      neg_assign(*i);
    }
    // Negate the first coefficient, too.
    typename Row::iterator first = row.begin();
    if ((first != row.end()) && (first.index() == 0)) {
      neg_assign(*first);
    }
  }
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
void
Linear_Expression_Impl<Row>::negate(dimension_type first, dimension_type last) {
  // Negate the selected coefficient window through the row interface;
  // unstored zeroes require no work.
  PPL_ASSERT(first <= last);
  PPL_ASSERT(last <= row.size());
  typename Row::iterator i = row.lower_bound(first);
  typename Row::iterator i_end = row.lower_bound(last);
  for ( ; i != i_end; ++i) {
    neg_assign(*i);
  }
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
template <typename Row2>
void
Linear_Expression_Impl<Row>::construct(const Linear_Expression_Impl<Row2>& e) {
  row = e.row;
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
template <typename Row2>
void
Linear_Expression_Impl<Row>::construct(const Linear_Expression_Impl<Row2>& e,
                                       dimension_type space_dim) {
  Row x(e.row, space_dim + 1, space_dim + 1);
  swap(row, x);
  PPL_ASSERT(OK());
}

template <typename Row>
template <typename Row2>
void
Linear_Expression_Impl<Row>
::scalar_product_assign(Coefficient& result,
                        const Linear_Expression_Impl<Row2>& y,
                        dimension_type start, dimension_type end) const {
  const Linear_Expression_Impl<Row>& x = *this;
  PPL_ASSERT(start <= end);
  PPL_ASSERT(end <= x.row.size());
  PPL_ASSERT(end <= y.row.size());
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  Implementation::Exact_Arithmetic sum;
  Implementation::visit_coefficient_products(x.row, y.row, start, end,
    [&](Coefficient_traits::const_reference a,
        Coefficient_traits::const_reference b) {
      sum.add_product(a, b);
      return true;
    });
  sum.assign_to(result);
#else
  result = 0;
  typename Row ::const_iterator x_i = x.row.lower_bound(start);
  typename Row ::const_iterator x_end = x.row.lower_bound(end);
  typename Row2::const_iterator y_i = y.row.lower_bound(start);
  typename Row2::const_iterator y_end = y.row.lower_bound(end);
  while ((x_i != x_end) && (y_i != y_end)) {
    if (x_i.index() == y_i.index()) {
      Parma_Polyhedra_Library::add_mul_assign(result, *x_i, *y_i);
      ++x_i;
      ++y_i;
    }
    else {
      if (x_i.index() < y_i.index()) {
        PPL_ASSERT(y.row.get(x_i.index()) == 0);
        // (*x_i) * 0 == 0, nothing to do.
        ++x_i;
      }
      else {
        PPL_ASSERT(x.row.get(y_i.index()) == 0);
        // 0 * (*y_i) == 0, nothing to do.
        ++y_i;
      }
    }
  }
  // In the remaining positions (if any) at most one row is nonzero, so
  // there's nothing left to do.
#endif
}

template <typename Row>
template <typename Row2>
int
Linear_Expression_Impl<Row>
::scalar_product_sign(const Linear_Expression_Impl<Row2>& y,
                      dimension_type start, dimension_type end) const {
  // Accumulate the scalar product exactly before taking its sign, so
  // individual term signs cannot incorrectly decide the sum's sign.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  PPL_ASSERT(start <= end && end <= row.size() && end <= y.row.size());
  Implementation::Exact_Arithmetic sum;
  Implementation::visit_coefficient_products(row, y.row, start, end,
    [&](Coefficient_traits::const_reference a,
        Coefficient_traits::const_reference b) {
      sum.add_product(a, b);
      return true;
    });
  return sum.sign();
#else
  PPL_DIRTY_TEMP_COEFFICIENT(result);
  scalar_product_assign(result, y, start, end);
  return sgn(result);
#endif
}

/*!
  @satisfies PPL-SPEC-001626 */
template <typename Row>
template <typename Row2>
bool
Linear_Expression_Impl<Row>
::is_equal_to(const Linear_Expression_Impl<Row2>& y,
              dimension_type start, dimension_type end) const {
  // Merge the ordered coefficient streams. An index absent from one row
  // contributes zero; check unmatched tails rather than requiring identical
  // storage patterns.
  const Linear_Expression_Impl<Row>& x = *this;
  PPL_ASSERT(start <= end);
  PPL_ASSERT(end <= x.row.size());
  PPL_ASSERT(end <= y.row.size());

  typename Row::const_iterator i = x.row.lower_bound(start);
  typename Row::const_iterator i_end = x.row.lower_bound(end);
  typename Row2::const_iterator j = y.row.lower_bound(start);
  typename Row2::const_iterator j_end = y.row.lower_bound(end);
  while ((i != i_end) && (j != j_end)) {
    if (i.index() == j.index()) {
      if (*i != *j) {
        return false;
      }
      ++i;
      ++j;
    }
    else {
      if (i.index() < j.index()) {
        if (*i != 0) {
          return false;
        }
        ++i;
      }
      else {
        PPL_ASSERT(i.index() > j.index());
        if (*j != 0) {
          return false;
        }
        ++j;
      }
    }
  }
  for ( ; i != i_end; ++i) {
    if (*i != 0) {
      return false;
    }
  }
  for ( ; j != j_end; ++j) {
    if (*j != 0) {
      return false;
    }
  }
  return true;
}

/*!
  @satisfies PPL-SPEC-001626 */
template <typename Row>
template <typename Row2>
bool
Linear_Expression_Impl<Row>
::is_equal_to(const Linear_Expression_Impl<Row2>& y,
              Coefficient_traits::const_reference c1,
              Coefficient_traits::const_reference c2,
              dimension_type start, dimension_type end) const {
  // Merge the ordered coefficient streams. An index absent from one row
  // contributes zero; check unmatched tails rather than requiring identical
  // storage patterns.
  const Linear_Expression_Impl<Row>& x = *this;
  PPL_ASSERT(start <= end);
  PPL_ASSERT(end <= x.row.size());
  PPL_ASSERT(end <= y.row.size());

  // Deal with trivial cases.
  if (c1 == 0) {
    if (c2 == 0) {
      return true;
    }
    else {
      return y.all_zeroes(start, end);
    }
  }
  if (c2 == 0) {
    return x.all_zeroes(start, end);
  }

  PPL_ASSERT(c1 != 0);
  PPL_ASSERT(c2 != 0);
  typename Row::const_iterator i = x.row.lower_bound(start);
  typename Row::const_iterator i_end = x.row.lower_bound(end);
  typename Row2::const_iterator j = y.row.lower_bound(start);
  typename Row2::const_iterator j_end = y.row.lower_bound(end);
  while ((i != i_end) && (j != j_end)) {
    if (i.index() == j.index()) {
      if ((*i) * c1 != (*j) * c2) {
        return false;
      }
      ++i;
      ++j;
    }
    else {
      if (i.index() < j.index()) {
        if (*i != 0) {
          return false;
        }
        ++i;
      }
      else {
        PPL_ASSERT(i.index() > j.index());
        if (*j != 0) {
          return false;
        }
        ++j;
      }
    }
  }
  for ( ; i != i_end; ++i) {
    if (*i != 0) {
      return false;
    }
  }
  for ( ; j != j_end; ++j) {
    if (*j != 0) {
      return false;
    }
  }
  return true;
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
void
Linear_Expression_Impl<Row>
::linear_combine(const Linear_Expression_Interface& y, Variable v) {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&y); p != nullptr) {
    linear_combine(*p, v);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&y);
           sparse_p != nullptr) {
    linear_combine(*sparse_p, v);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
void
Linear_Expression_Impl<Row>
::linear_combine(const Linear_Expression_Interface& y,
                 Coefficient_traits::const_reference c1,
                 Coefficient_traits::const_reference c2) {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&y); p != nullptr) {
    linear_combine(*p, c1, c2);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&y);
           sparse_p != nullptr) {
    linear_combine(*sparse_p, c1, c2);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
void
Linear_Expression_Impl<Row>
::linear_combine_lax(const Linear_Expression_Interface& y,
                     Coefficient_traits::const_reference c1,
                     Coefficient_traits::const_reference c2) {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&y); p != nullptr) {
    linear_combine_lax(*p, c1, c2);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&y);
           sparse_p != nullptr) {
    linear_combine_lax(*sparse_p, c1, c2);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001626 */
template <typename Row>
bool
Linear_Expression_Impl<Row>
::is_equal_to(const Linear_Expression_Interface& x) const {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&x); p != nullptr) {
    return is_equal_to(*p);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&x);
           sparse_p != nullptr) {
    return is_equal_to(*sparse_p);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
Linear_Expression_Impl<Row>&
Linear_Expression_Impl<Row>
::operator+=(const Linear_Expression_Interface& e2) & {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&e2); p != nullptr) {
    return operator+=(*p);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&e2);
           sparse_p != nullptr) {
    return operator+=(*sparse_p);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
Linear_Expression_Impl<Row>&
Linear_Expression_Impl<Row>
::operator-=(const Linear_Expression_Interface& e2) & {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&e2); p != nullptr) {
    return operator-=(*p);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&e2);
           sparse_p != nullptr) {
    return operator-=(*sparse_p);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
void
Linear_Expression_Impl<Row>
::add_mul_assign(Coefficient_traits::const_reference factor,
                 const Linear_Expression_Interface& e2) {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&e2); p != nullptr) {
    add_mul_assign(factor, *p);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&e2);
           sparse_p != nullptr) {
    add_mul_assign(factor, *sparse_p);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001623 */
template <typename Row>
void
Linear_Expression_Impl<Row>
::sub_mul_assign(Coefficient_traits::const_reference factor,
                 const Linear_Expression_Interface& e2) {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&e2); p != nullptr) {
    sub_mul_assign(factor, *p);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&e2);
           sparse_p != nullptr) {
    sub_mul_assign(factor, *sparse_p);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
void
Linear_Expression_Impl<Row>
::linear_combine(const Linear_Expression_Interface& y, dimension_type i) {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&y); p != nullptr) {
    linear_combine(*p, i);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&y);
           sparse_p != nullptr) {
    linear_combine(*sparse_p, i);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
void
Linear_Expression_Impl<Row>
::linear_combine(const Linear_Expression_Interface& y,
                 Coefficient_traits::const_reference c1,
                 Coefficient_traits::const_reference c2,
                 dimension_type start, dimension_type end) {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&y); p != nullptr) {
    linear_combine(*p, c1, c2, start, end);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&y);
           sparse_p != nullptr) {
    linear_combine(*sparse_p, c1, c2, start, end);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001625 */
template <typename Row>
void
Linear_Expression_Impl<Row>
::linear_combine_lax(const Linear_Expression_Interface& y,
                     Coefficient_traits::const_reference c1,
                     Coefficient_traits::const_reference c2,
                     dimension_type start, dimension_type end) {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&y); p != nullptr) {
    linear_combine_lax(*p, c1, c2, start, end);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&y);
           sparse_p != nullptr) {
    linear_combine_lax(*sparse_p, c1, c2, start, end);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001626 */
template <typename Row>
int
Linear_Expression_Impl<Row>
::compare(const Linear_Expression_Interface& y) const {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&y); p != nullptr) {
    return compare(*p);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&y);
           sparse_p != nullptr) {
    return compare(*sparse_p);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}


template <typename Row>
void
Linear_Expression_Impl<Row>
::scalar_product_assign(Coefficient& result,
                        const Linear_Expression_Interface& y,
                        dimension_type start, dimension_type end) const {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&y); p != nullptr) {
    scalar_product_assign(result, *p, start, end);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&y);
           sparse_p != nullptr) {
    scalar_product_assign(result, *sparse_p, start, end);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

template <typename Row>
int
Linear_Expression_Impl<Row>
::scalar_product_sign(const Linear_Expression_Interface& y,
                      dimension_type start, dimension_type end) const {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&y); p != nullptr) {
    return scalar_product_sign(*p, start, end);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&y);
           sparse_p != nullptr) {
    return scalar_product_sign(*sparse_p, start, end);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001626 */
template <typename Row>
bool
Linear_Expression_Impl<Row>
::is_equal_to(const Linear_Expression_Interface& x,
              dimension_type start, dimension_type end) const {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&x); p != nullptr) {
    return is_equal_to(*p, start, end);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&x);
           sparse_p != nullptr) {
    return is_equal_to(*sparse_p, start, end);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001626 */
template <typename Row>
bool
Linear_Expression_Impl<Row>
::is_equal_to(const Linear_Expression_Interface& x,
              Coefficient_traits::const_reference c1,
              Coefficient_traits::const_reference c2,
              dimension_type start, dimension_type end) const {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&x); p != nullptr) {
    return is_equal_to(*p, c1, c2, start, end);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&x);
           sparse_p != nullptr) {
    return is_equal_to(*sparse_p, c1, c2, start, end);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001626 */
template <typename Row>
bool
Linear_Expression_Impl<Row>
::have_a_common_variable(const Linear_Expression_Interface& x,
                         Variable first, Variable last) const {
  typedef const Linear_Expression_Impl<Dense_Row>* Dense_Ptr;
  typedef const Linear_Expression_Impl<Sparse_Row>* Sparse_Ptr;
  if (const Dense_Ptr p = dynamic_cast<Dense_Ptr>(&x); p != nullptr) {
    return have_a_common_variable(*p, first, last);
  }
  else if (const Sparse_Ptr sparse_p = dynamic_cast<Sparse_Ptr>(&x);
           sparse_p != nullptr) {
    return have_a_common_variable(*sparse_p, first, last);
  }
  else {
    // Add implementations for new derived classes here.
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-001627 */
template <typename Row>
Linear_Expression_Interface::const_iterator_interface*
Linear_Expression_Impl<Row>::begin() const {
  return new const_iterator(row, dimension_type{1});
}

/*!
  @satisfies PPL-SPEC-001627 */
template <typename Row>
Linear_Expression_Interface::const_iterator_interface*
Linear_Expression_Impl<Row>::end() const {
  return new const_iterator(row, row.size());
}

/*!
  @satisfies PPL-SPEC-001627 */
template <typename Row>
Linear_Expression_Interface::const_iterator_interface*
Linear_Expression_Impl<Row>::lower_bound(Variable v) const {
  return new const_iterator(row, v.space_dimension());
}

/*!
  @satisfies PPL-SPEC-001627 */
template <typename Row>
Linear_Expression_Impl<Row>::const_iterator
::const_iterator(const Row& source_row, dimension_type i)
  : row(&source_row), itr(source_row.lower_bound(i)) {
  skip_zeroes_forward();
}

/*!
  @satisfies PPL-SPEC-001627 */
template <typename Row>
Linear_Expression_Interface::const_iterator_interface*
Linear_Expression_Impl<Row>::const_iterator
::clone() const {
  return new const_iterator(*this);
}

/*!
  @satisfies PPL-SPEC-001627 */
template <typename Row>
void
Linear_Expression_Impl<Row>::const_iterator
::operator++() {
  ++itr;
  skip_zeroes_forward();
}

/*!
  @satisfies PPL-SPEC-001627 */
template <typename Row>
void
Linear_Expression_Impl<Row>::const_iterator
::operator--() {
  --itr;
  skip_zeroes_backward();
}

/*!
  @satisfies PPL-SPEC-001627 */
template <typename Row>
typename Linear_Expression_Impl<Row>::const_iterator::reference
Linear_Expression_Impl<Row>::const_iterator
::operator*() const {
  return *itr;
}

/*!
  @satisfies PPL-SPEC-001627 */
template <typename Row>
Variable
Linear_Expression_Impl<Row>::const_iterator
::variable() const {
  const dimension_type i = itr.index();
  PPL_ASSERT(i != 0);
  return Variable(i - 1);
}

/*!
  @satisfies PPL-SPEC-001627 */
template <typename Row>
dimension_type
Linear_Expression_Impl<Row>::const_iterator::index() const {
  return itr.index();
}

/*!
  @satisfies PPL-SPEC-001627 */
template <typename Row>
bool
Linear_Expression_Impl<Row>::const_iterator
::operator==(const const_iterator_interface& x) const {
  const const_iterator* const p = dynamic_cast<const const_iterator*>(&x);
  // Comparing iterators belonging to different rows is forbidden.
  PPL_ASSERT(p != nullptr);
  PPL_ASSERT(row == p->row);
  return itr == p->itr;
}

/*!
  @satisfies PPL-SPEC-001628 */
template <typename Row>
void
Linear_Expression_Impl<Row>::ascii_dump(std::ostream& s) const {
  // Write the logical dimensions and coefficients in serialization order,
  // including zero positions needed to reconstruct the complete value.
  s << "size " << (space_dimension() + 1) << " ";
  for (dimension_type i = 0; i < row.size(); ++i) {
    s << row.get(i);
    if (i != row.size() - 1) {
      s << ' ';
    }
  }
}

/*!
  @satisfies PPL-SPEC-000083
    @satisfies PPL-SPEC-001628 */
template <typename Row>
bool
Linear_Expression_Impl<Row>::ascii_load(std::istream& s) {
  std::string str;

  if (!(s >> str)) {
    return false;
  }
  if (str != "size") {
    return false;
  }

  dimension_type new_size{};
  if (!(s >> new_size)) {
    return false;
  }

  if (new_size == 0) {
    return false;
  }

  // Loading replaces the row as fields arrive. A later extraction failure
  // can leave a partial value; callers must restore validity before use.
  row.resize(0);
  row.resize(new_size);

  PPL_DIRTY_TEMP_COEFFICIENT(c);

  for (dimension_type j = 0; j < new_size; ++j) {
    if (!(s >> c)) {
      return false;
    }
    if (c != 0) {
      (void) row.insert(j, c);
    }
  }

  PPL_ASSERT(OK());
  return true;
}

/*!
  @satisfies PPL-SPEC-001628 */
template <typename Row>
bool
Linear_Expression_Impl<Row>::OK() const {
  return row.OK();
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_LINEAR_EXPRESSION_IMPL_TEMPLATES_HH)
