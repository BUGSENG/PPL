/* Expression_Adapter class declaration.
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

#ifndef PPL_EXPRESSION_ADAPTER_DEFS_HH
#define PPL_EXPRESSION_ADAPTER_DEFS_HH 1

#include "Expression_Adapter_types.hh"
#include "Variable_types.hh"
#include "Variables_Set_types.hh"
#include "Dense_Row_defs.hh"
#include "Sparse_Row_defs.hh"
#include <type_traits>

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Adapters' base type (for template meta-programming).
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000072 */
class Parma_Polyhedra_Library::Expression_Adapter_Base {
};

namespace Parma_Polyhedra_Library {

/*! @satisfies PPL-SPEC-000072 Classifies expression-adapter copy sources. */
template <typename T>
concept Expression_Adapter_Source =
  std::is_convertible_v<const T&, const Expression_Adapter_Base&>;

namespace Implementation {

// Keep the dependent parameter type used by existing constructor symbols.
// Expression_Adapter_Source supplies the public overload constraint.
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Admits an expression-adapter source to the affine value constructor.
  \tparam T Admitted T type used by the selected operation.
  @satisfies PPL-SPEC-000072
*/
#endif
/* @satisfies PPL-SPEC-000072 */
template <typename T>
using Expression_Adapter_Constructor_Argument =
  std::enable_if_t<
    std::is_convertible_v<const T&, const Expression_Adapter_Base&>, void*>;

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  An adapter for Linear_Expression objects.

  The adapters are meant to provide read-only, customized access to the
  Linear_Expression members in Constraint, Generator, Congruence and
  Grid_Generator objects. They typically implement the user-level view
  of these expressions. The adapter borrows its raw expression: that
  expression must outlive the adapter and any borrowed coefficient reference
  or iterator. Changes to the raw expression are visible through the adapter;
  the adapter does not create an independent copy. Mutating the raw expression
  may invalidate coefficient references and iterators previously obtained
  through the adapter.

  \note
  A few methods implement low-level access routines and will take
  bare indexes as arguments (rather than Variable objects):
  when such a bare index \c i is zero, the inhomogeneous term is meant;
  when the bare index \c i is greater than zero, the coefficient of the
  variable having id <CODE>i - 1</CODE> is meant.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-001566 */
template <typename T>
class Parma_Polyhedra_Library::Expression_Adapter
  : public Expression_Adapter_Base {
public:
  //! The type of this object.
  typedef Expression_Adapter<T> const_reference;
  //! The type obtained by one-level unwrapping.
  typedef typename T::const_reference inner_type;
  //! The raw, completely unwrapped type.
  typedef typename T::raw_type raw_type;

  /*! \brief
    Returns an adapter after one-level unwrapping.

    @satisfies PPL-SPEC-001566
  */
  inner_type inner() const;

  //! The type of const iterators on coefficients.
  typedef typename raw_type::const_iterator const_iterator;

  /*! \brief
    Returns the current representation of \p *this.

    @satisfies PPL-SPEC-001566
  */
  Representation representation() const;

  //! Visits the nonzero homogeneous terms visible through the inner adapter.
  /* @satisfies PPL-SPEC-001567 */
  template <typename Visitor>
  decltype(auto) visit_nonzero_coefficients(Visitor&& visitor) const {
    return inner().visit_nonzero_coefficients(std::forward<Visitor>(visitor));
  }

  /*! \brief
    Iterator pointing to the first nonzero variable coefficient.

    @satisfies PPL-SPEC-001567
  */
  const_iterator begin() const;

  /*! \brief
    Iterator pointing after the last nonzero variable coefficient.

    @satisfies PPL-SPEC-001567
  */
  const_iterator end() const;

  /*! \brief
    Iterator pointing to the first nonzero variable coefficient of a
    variable bigger than or equal to \p v.

    @satisfies PPL-SPEC-001567
  */
  const_iterator lower_bound(Variable v) const;

  /*! \brief
    Returns the dimension of the vector space enclosing \p *this.

    @satisfies PPL-SPEC-001567
  */
  dimension_type space_dimension() const;

  /*! \brief
    Returns the coefficient of \p v in \p *this.

    @satisfies PPL-SPEC-001567
  */
  Coefficient_traits::const_reference coefficient(Variable v) const;

  /*! \brief
    Returns the inhomogeneous term of \p *this.

    @satisfies PPL-SPEC-001567
  */
  Coefficient_traits::const_reference inhomogeneous_term() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is zero.

    @satisfies PPL-SPEC-001568
  */
  bool is_zero() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if all the homogeneous
    terms of \p *this are zero.

  @satisfies PPL-SPEC-001568
  */
  bool all_homogeneous_terms_are_zero() const;

  /*! \brief Returns \p true if \p *this is equal to \p y.

    Note that <CODE>(*this == y)</CODE> has a completely different meaning.

  @satisfies PPL-SPEC-001568
  */
  template <typename Expression>
  bool is_equal_to(const Expression& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if the coefficient of each variable in
    \p vars is zero.

  @satisfies PPL-SPEC-001568
  */
  bool all_zeroes(const Variables_Set& vars) const;

  /*! \brief
    Returns the \p i -th coefficient.

    @satisfies PPL-SPEC-001567
  */
  Coefficient_traits::const_reference get(dimension_type i) const;

  /*! \brief
    Returns the coefficient of variable \p v.

    @satisfies PPL-SPEC-001567
  */
  Coefficient_traits::const_reference get(Variable v) const;

  /*! \brief
    Returns <CODE>true</CODE> if (*this)[i] is zero,
    for each i in [start, end).

  @satisfies PPL-SPEC-001568
  */
  bool all_zeroes(dimension_type start, dimension_type end) const;

  /*! \brief
    Returns the number of zero coefficients in [start, end).

    @satisfies PPL-SPEC-001568
  */
  dimension_type num_zeroes(dimension_type start, dimension_type end) const;

  /*! \brief
    Returns the gcd of the nonzero coefficients in [start,end).
    Returns zero if all the coefficients in the range are zero.

  @satisfies PPL-SPEC-001568
  */
  Coefficient gcd(dimension_type start, dimension_type end) const;

  /*! \brief
    Returns the index of the last nonzero element, or zero if there are no
    nonzero elements.

    @satisfies PPL-SPEC-001568
  */
  dimension_type last_nonzero() const;

  /*! \brief
    Returns the index of the last nonzero element in [first,last), or \p
    last if there are no nonzero elements.

    @satisfies PPL-SPEC-001568
  */
  dimension_type last_nonzero(dimension_type first, dimension_type last) const;

  /*! \brief
    Returns the index of the first nonzero element, or \p last if there are
    no nonzero elements, considering only elements in [first,last).

    @satisfies PPL-SPEC-001568
  */
  dimension_type first_nonzero(dimension_type first, dimension_type last) const;

  /*! \brief
    Returns <CODE>true</CODE> if all coefficients in [start,end),
    except those corresponding to variables in \p vars, are zero.

  @satisfies PPL-SPEC-001568
  */
  bool all_zeroes_except(const Variables_Set& vars,
                         dimension_type start, dimension_type end) const;

  /*! \brief
    Removes from set \p x all the raw coefficient indices of nonzero elements.

    Each input index must lie between zero and space_dimension(), inclusive.
    Index zero selects the inhomogeneous term; index \c i greater than zero
    selects the coefficient of Variable(i - 1). Thus this routine filters
    coefficient indices, rather than variable identifiers. Empty input remains
    empty, and indices absent from the input are never inserted.

  @satisfies PPL-SPEC-001568
  */
  void has_a_free_dimension_helper(std::set<dimension_type>& x) const;

  /*! \brief
    Returns \c true if <CODE>(*this)[i]</CODE> is equal to
    <CODE>y[i]</CODE>, for each i in [start,end).

    @satisfies PPL-SPEC-001568
  */
  template <typename Expression>
  bool is_equal_to(const Expression& y,
                   dimension_type start, dimension_type end) const;

  /*! \brief
    Returns \c true if <CODE>(*this)[i]*c1</CODE> is equal to
    <CODE>y[i]*c2</CODE>, for each i in [start,end).

    @satisfies PPL-SPEC-001568
  */
  template <typename Expression>
  bool is_equal_to(const Expression& y,
                   Coefficient_traits::const_reference c1,
                   Coefficient_traits::const_reference c2,
                   dimension_type start, dimension_type end) const;

  /*! \brief
    Sets \p r to a copy of the row as adapted by \p *this.

    @satisfies PPL-SPEC-001567
  */
  void get_row(Dense_Row& r) const;

  /*! \brief
    Sets \p r to a copy of the row as adapted by \p *this.

    @satisfies PPL-SPEC-001567
  */
  void get_row(Sparse_Row& r) const;

  /*! \brief
    Returns \c true if there is a variable in [first,last) whose coefficient
    is nonzero in both \p *this and \p y.

    @satisfies PPL-SPEC-001568
  */
  template <typename Expression>
  bool have_a_common_variable(const Expression& y,
                              Variable first, Variable last) const;

protected:
  /*! \brief
    Borrows expr without copying its coefficients.

    @satisfies PPL-SPEC-001566
  */
  explicit Expression_Adapter(const raw_type& expr);

  //! The borrowed raw expression must be an lvalue.
  /* @satisfies PPL-SPEC-001566 */
  Expression_Adapter(const raw_type&& expr) = delete;
  //! The raw, completely unwrapped object subject to adaptation.
  const raw_type& raw_;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! A transparent adapter for Linear_Expression objects.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-001566 */
template <typename T>
class Parma_Polyhedra_Library::Expression_Adapter_Transparent
  : public Expression_Adapter<T> {
  typedef Expression_Adapter<T> base_type;
public:
  //! The type of this object.
  typedef Expression_Adapter_Transparent<T> const_reference;
  //! The type obtained by one-level unwrapping.
  typedef typename base_type::inner_type inner_type;
  //! The raw, completely unwrapped type.
  typedef typename base_type::raw_type raw_type;

  //! The type of const iterators on coefficients.
  typedef typename base_type::const_iterator const_iterator;

  /*! \brief
    Borrows expr and preserves the inner adapter's visible coefficients.

    @satisfies PPL-SPEC-001566
  */
  explicit Expression_Adapter_Transparent(const raw_type& expr);

  //! The borrowed raw expression must be an lvalue.
  /* @satisfies PPL-SPEC-001566 */
  Expression_Adapter_Transparent(const raw_type&& expr) = delete;
};

#include "Expression_Adapter_inlines.hh"

#endif // !defined(PPL_EXPRESSION_ADAPTER_DEFS_HH)
