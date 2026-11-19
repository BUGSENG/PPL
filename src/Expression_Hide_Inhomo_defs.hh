/* Expression_Hide_Inhomo class declaration.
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

#ifndef PPL_EXPRESSION_HIDE_INHOMO_DEFS_HH
#define PPL_EXPRESSION_HIDE_INHOMO_DEFS_HH 1

#include "Expression_Hide_Inhomo_types.hh"

#include "Expression_Adapter_defs.hh"
#include "Dense_Row_defs.hh"
#include "Sparse_Row_defs.hh"

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  An adapter for Linear_Expression that hides the inhomogeneous term.

  The methods of this class always pretend that the value of the
  inhomogeneous term is zero.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-001566
    @satisfies PPL-SPEC-001569 */
template <typename T>
class Parma_Polyhedra_Library::Expression_Hide_Inhomo
  : public Expression_Adapter<T> {
  typedef Expression_Adapter<T> base_type;
public:
  //! The type of this object.
  typedef Expression_Hide_Inhomo<T> const_reference;
  //! The type obtained by one-level unwrapping.
  typedef typename base_type::inner_type inner_type;
  //! The raw, completely unwrapped type.
  typedef typename base_type::raw_type raw_type;

  /*! \brief
    Borrows expr, exposing zero as the constant without changing expr.

    @satisfies PPL-SPEC-001566
    @satisfies PPL-SPEC-001569
  */
  explicit Expression_Hide_Inhomo(const raw_type& expr);

  //! The borrowed raw expression must be an lvalue.
  /* @satisfies PPL-SPEC-001569 */
  Expression_Hide_Inhomo(const raw_type&& expr) = delete;

public:
  //! The type of const iterators on coefficients.
  typedef typename base_type::const_iterator const_iterator;

  /*! \brief
    Returns the constant zero.

    @satisfies PPL-SPEC-001567
    @satisfies PPL-SPEC-001569
  */
  Coefficient_traits::const_reference inhomogeneous_term() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is zero.

    @satisfies PPL-SPEC-001568
    @satisfies PPL-SPEC-001569
  */
  bool is_zero() const;

  /*! \brief Returns \p true if \p *this is equal to \p y.

    Note that <CODE>(*this == y)</CODE> has a completely different meaning.

  @satisfies PPL-SPEC-001568
      @satisfies PPL-SPEC-001569
  */
  template <typename Expression>
  bool is_equal_to(const Expression& y) const;

  /*! \brief
    Returns the i-th coefficient.

    @satisfies PPL-SPEC-001567
    @satisfies PPL-SPEC-001569
  */
  Coefficient_traits::const_reference get(dimension_type i) const;

  /*! \brief
    Returns the coefficient of v.

    @satisfies PPL-SPEC-001567
    @satisfies PPL-SPEC-001569
  */
  Coefficient_traits::const_reference get(Variable v) const;

  /*! \brief
    Returns <CODE>true</CODE> if the coefficient of each variable in
    \p vars is zero.

  @satisfies PPL-SPEC-001568
      @satisfies PPL-SPEC-001569
  */
  bool all_zeroes(const Variables_Set& vars) const;

  /*! \brief
    Returns <CODE>true</CODE> if (*this)[i] is zero,
    for each i in [start, end).

  @satisfies PPL-SPEC-001568
      @satisfies PPL-SPEC-001569
  */
  bool all_zeroes(dimension_type start, dimension_type end) const;

  /*! \brief
    Returns the number of zero coefficients in [start, end).

  @satisfies PPL-SPEC-001568
      @satisfies PPL-SPEC-001569
  */
  dimension_type num_zeroes(dimension_type start, dimension_type end) const;

  /*! \brief
    Returns the gcd of the nonzero coefficients in [start,end). If all the
    coefficients in this range are zero, returns zero.

  @satisfies PPL-SPEC-001568
      @satisfies PPL-SPEC-001569
  */
  Coefficient gcd(dimension_type start, dimension_type end) const;

  /*! \brief
    Returns the index of the last nonzero element, or zero if there are no
    nonzero elements.

    @satisfies PPL-SPEC-001568
    @satisfies PPL-SPEC-001569
  */
  dimension_type last_nonzero() const;

  /*! \brief
    Returns the index of the last nonzero element in [first,last), or last
    if there are no nonzero elements.

    @satisfies PPL-SPEC-001568
    @satisfies PPL-SPEC-001569
  */
  dimension_type last_nonzero(dimension_type first, dimension_type last) const;

  /*! \brief
    Returns the index of the first nonzero element, or \p last if there are
    no nonzero elements, considering only elements in [first,last).

    @satisfies PPL-SPEC-001568
    @satisfies PPL-SPEC-001569
  */
  dimension_type first_nonzero(dimension_type first, dimension_type last) const;

  /*! \brief
    Returns <CODE>true</CODE> if all coefficients in [start,end),
    except those corresponding to variables in \p vars, are zero.

  @satisfies PPL-SPEC-001568
      @satisfies PPL-SPEC-001569
  */
  bool all_zeroes_except(const Variables_Set& vars,
                         dimension_type start, dimension_type end) const;

  /*! \brief
    Removes from set \p x all the indexes of nonzero elements in \p *this.

    @satisfies PPL-SPEC-001568
    @satisfies PPL-SPEC-001569
  */
  void has_a_free_dimension_helper(std::set<dimension_type>& x) const;

  /*! \brief
    Returns \c true if <CODE>(*this)[i]</CODE> is equal to
    <CODE>y[i]</CODE>, for each i in [start,end).

    @satisfies PPL-SPEC-001568
    @satisfies PPL-SPEC-001569
  */
  template <typename Expression>
  bool is_equal_to(const Expression& y,
                   dimension_type start, dimension_type end) const;

  /*! \brief
    Returns \c true if <CODE>(*this)[i]*c1</CODE> is equal to
    <CODE>y[i]*c2</CODE>, for each i in [start,end).

    @satisfies PPL-SPEC-001568
    @satisfies PPL-SPEC-001569
  */
  template <typename Expression>
  bool is_equal_to(const Expression& y,
                   Coefficient_traits::const_reference c1,
                   Coefficient_traits::const_reference c2,
                   dimension_type start, dimension_type end) const;

  /*! \brief
    Sets \p r to a copy of the row as adapted by \p *this.

    @satisfies PPL-SPEC-001567
    @satisfies PPL-SPEC-001569
  */
  void get_row(Dense_Row& r) const;

  /*! \brief
    Sets \p r to a copy of the row as adapted by \p *this.

    @satisfies PPL-SPEC-001567
    @satisfies PPL-SPEC-001569
  */
  void get_row(Sparse_Row& r) const;
};

#include "Expression_Hide_Inhomo_inlines.hh"

#endif // !defined(PPL_EXPRESSION_HIDE_INHOMO_DEFS_HH)
