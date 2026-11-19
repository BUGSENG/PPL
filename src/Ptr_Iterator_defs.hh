/* Ptr_Iterator class declaration.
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

#ifndef PPL_PTR_ITERATOR_DEFS_HH
#define PPL_PTR_ITERATOR_DEFS_HH 1

#include "Ptr_Iterator_types.hh"
#include <iterator>

namespace Parma_Polyhedra_Library {

namespace Implementation {

/*! \if Include_Implementation_Details
  \brief
  Compares exact underlying position identity.

  @satisfies PPL-SPEC-000636

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare equal; \c false otherwise.
*/
template<typename P, typename Q>
bool operator==(const Ptr_Iterator<P>& x, const Ptr_Iterator<Q>& y);

/*! \if Include_Implementation_Details
  \brief
  Compares underlying position inequality.

  @satisfies PPL-SPEC-000636

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare unequal; \c false otherwise.
*/
template<typename P, typename Q>
bool operator!=(const Ptr_Iterator<P>& x, const Ptr_Iterator<Q>& y);

/*! \if Include_Implementation_Details
  \brief
  Compares underlying position order.

  @satisfies PPL-SPEC-000636

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare in strictly increasing order; \c false
  otherwise.
*/
template<typename P, typename Q>
bool operator<(const Ptr_Iterator<P>& x, const Ptr_Iterator<Q>& y);

/*! \if Include_Implementation_Details
  \brief
  Compares nonstrict underlying position order.

  @satisfies PPL-SPEC-000636

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare in nondecreasing order; \c false
  otherwise.
*/
template<typename P, typename Q>
bool operator<=(const Ptr_Iterator<P>& x, const Ptr_Iterator<Q>& y);

/*! \if Include_Implementation_Details
  \brief
  Compares reverse underlying position order.

  @satisfies PPL-SPEC-000636

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare in strictly decreasing order; \c false
  otherwise.
*/
template<typename P, typename Q>
bool operator>(const Ptr_Iterator<P>& x, const Ptr_Iterator<Q>& y);

/*! \if Include_Implementation_Details
  \brief
  Compares nonstrict reverse underlying position order.

  @satisfies PPL-SPEC-000636

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare in nonincreasing order; \c false
  otherwise.
*/
template<typename P, typename Q>
bool operator>=(const Ptr_Iterator<P>& x, const Ptr_Iterator<Q>& y);

/*! \if Include_Implementation_Details
  \brief
  Returns the signed difference of compatible underlying pointer types.

  @satisfies PPL-SPEC-000636

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The signed difference of compatible underlying pointer types.
*/
template<typename P, typename Q>
typename Ptr_Iterator<P>::difference_type
operator-(const Ptr_Iterator<P>& x, const Ptr_Iterator<Q>& y);

/*! \if Include_Implementation_Details
  \brief
  Returns a displaced pointer view with the offset on the left.

  @satisfies PPL-SPEC-000635

  \endif

  \param m
  The number of iterator positions by which to advance.
  \param y
  The other input value.
  \return
  A displaced pointer view with the offset on the left.
*/
template<typename P>
Ptr_Iterator<P> operator+(typename Ptr_Iterator<P>::difference_type m,
                          const Ptr_Iterator<P>& y);

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! A class to define STL const and non-const iterators from pointer types.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000631 Adapts pointer operations and traits without taking element ownership.
    @satisfies PPL-SPEC-000632 Retains borrowed positions through implicit ordinary copying, assignment and destruction.
*/
template <typename P>
class Parma_Polyhedra_Library::Implementation::Ptr_Iterator {
public:
  typedef typename std::iterator_traits<P>::iterator_category iterator_category;
  typedef typename std::iterator_traits<P>::value_type value_type;
  typedef typename std::iterator_traits<P>::difference_type difference_type;
  typedef typename std::iterator_traits<P>::pointer pointer;
  typedef typename std::iterator_traits<P>::reference reference;

  /*! \brief
    Value-initializes the underlying pointer object.

    @satisfies PPL-SPEC-000632 Value-initializes the stored pointer, including null for raw pointers.
  */
  Ptr_Iterator();

  /*! \brief
    Construct an iterator pointing at \p q.

    @satisfies PPL-SPEC-000632 Copies the supplied underlying borrowed position.
  */
  explicit Ptr_Iterator(const P& q);

  /*! \brief
    Copy constructor allowing the construction of a const_iterator
    from a non-const iterator.

  @satisfies PPL-SPEC-000632 Converts compatible underlying pointer positions without copying elements.
  */
  template<typename Q>
  Ptr_Iterator(const Ptr_Iterator<Q>& q);

  /*! \brief
    Dereference operator.

    @satisfies PPL-SPEC-000633 Returns the exact underlying element reference.
  */
  reference operator*() const;

  /*! \brief
    Indirect member selector.

    @satisfies PPL-SPEC-000633 Returns the underlying element pointer with its declared qualification.
  */
  pointer operator->() const;

  /*! \brief
    Subscript operator.

    @satisfies PPL-SPEC-000633 Returns the element at the valid signed displacement.
  */
  reference operator[](const difference_type m) const;

  /*! \brief
    Prefix increment operator.

    @satisfies PPL-SPEC-000634 Advances one position and returns this wrapper.
  */
  Ptr_Iterator& operator++();

  /*! \brief
    Postfix increment operator.

    @satisfies PPL-SPEC-000634 Advances one position while returning the preceding position.
  */
  Ptr_Iterator operator++(int);

  /*! \brief
    Prefix decrement operator

    @satisfies PPL-SPEC-000634 Retreats one position and returns this wrapper.
  */
  Ptr_Iterator& operator--();

  /*! \brief
    Postfix decrement operator.

    @satisfies PPL-SPEC-000634 Retreats one position while returning the preceding position.
  */
  Ptr_Iterator operator--(int);

  /*! \brief
    Assignment-increment operator.

    @satisfies PPL-SPEC-000635 Applies the admitted signed forward displacement.
  */
  Ptr_Iterator& operator+=(const difference_type m);

  /*! \brief
    Assignment-decrement operator.

    @satisfies PPL-SPEC-000635 Applies the admitted signed backward displacement.
  */
  Ptr_Iterator& operator-=(const difference_type m);

  /*! \brief
    Returns the difference between \p *this and \p y.

    @satisfies PPL-SPEC-000635 Returns the signed difference of compatible positions.
  */
  difference_type operator-(const Ptr_Iterator& y) const;

  /*! \brief
    Returns the sum of \p *this and \p m.

    @satisfies PPL-SPEC-000635 Returns the position at the admitted signed forward displacement.
  */
  Ptr_Iterator operator+(const difference_type m) const;

  /*! \brief
    Returns the difference of \p *this and \p m.

    @satisfies PPL-SPEC-000635 Returns the position at the admitted signed backward displacement.
  */
  Ptr_Iterator operator-(const difference_type m) const;

private:
  template <typename Q> friend class Ptr_Iterator;

  //! The base pointer implementing the iterator.
  P p;

  //! Returns the hidden pointer.
  /* @satisfies PPL-SPEC-000632 */
  const P& base() const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements compatible mutable/const pointer-position comparisons
      without changing the borrowed storage.
    \tparam Q Admitted Q type used by the selected operation.
    \tparam R Admitted R type used by the selected operation.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return True exactly when the indicated comparison holds.
    @satisfies PPL-SPEC-000636
  */
  #endif
  /* @satisfies PPL-SPEC-000636 */
  template <typename Q, typename R>
  friend bool Parma_Polyhedra_Library::Implementation::
  operator==(const Ptr_Iterator<Q>& x, const Ptr_Iterator<R>& y);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements compatible mutable/const pointer-position comparisons
      without changing the borrowed storage.
    \tparam Q Admitted Q type used by the selected operation.
    \tparam R Admitted R type used by the selected operation.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return True exactly when the indicated comparison holds.
    @satisfies PPL-SPEC-000636
  */
  #endif
  /* @satisfies PPL-SPEC-000636 */
  template <typename Q, typename R>
  friend bool Parma_Polyhedra_Library::Implementation::
  operator!=(const Ptr_Iterator<Q>& x, const Ptr_Iterator<R>& y);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements compatible mutable/const pointer-position comparisons
      without changing the borrowed storage.
    \tparam Q Admitted Q type used by the selected operation.
    \tparam R Admitted R type used by the selected operation.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return True exactly when the indicated comparison holds.
    @satisfies PPL-SPEC-000636
  */
  #endif
  /* @satisfies PPL-SPEC-000636 */
  template<typename Q, typename R>
  friend bool Parma_Polyhedra_Library::Implementation::
  operator<(const Ptr_Iterator<Q>& x, const Ptr_Iterator<R>& y);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements compatible mutable/const pointer-position comparisons
      without changing the borrowed storage.
    \tparam Q Admitted Q type used by the selected operation.
    \tparam R Admitted R type used by the selected operation.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return True exactly when the indicated comparison holds.
    @satisfies PPL-SPEC-000636
  */
  #endif
  /* @satisfies PPL-SPEC-000636 */
  template<typename Q, typename R>
  friend bool Parma_Polyhedra_Library::Implementation::
  operator<=(const Ptr_Iterator<Q>& x, const Ptr_Iterator<R>& y);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements compatible mutable/const pointer-position comparisons
      without changing the borrowed storage.
    \tparam Q Admitted Q type used by the selected operation.
    \tparam R Admitted R type used by the selected operation.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return True exactly when the indicated comparison holds.
    @satisfies PPL-SPEC-000636
  */
  #endif
  /* @satisfies PPL-SPEC-000636 */
  template<typename Q, typename R>
  friend bool Parma_Polyhedra_Library::Implementation::
  operator>(const Ptr_Iterator<Q>& x, const Ptr_Iterator<R>& y);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements compatible mutable/const pointer-position comparisons
      without changing the borrowed storage.
    \tparam Q Admitted Q type used by the selected operation.
    \tparam R Admitted R type used by the selected operation.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return True exactly when the indicated comparison holds.
    @satisfies PPL-SPEC-000636
  */
  #endif
  /* @satisfies PPL-SPEC-000636 */
  template<typename Q, typename R>
  friend bool Parma_Polyhedra_Library::Implementation::
  operator>=(const Ptr_Iterator<Q>& x, const Ptr_Iterator<R>& y);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements compatible pointer-adapter displacement or difference
      on the admitted borrowed array.
    \tparam Q Admitted Q type used by the selected operation.
    \tparam R Admitted R type used by the selected operation.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return Signed displacement between the two iterator positions.
    @satisfies PPL-SPEC-000635
    @satisfies PPL-SPEC-000636
  */
  #endif
  /* @satisfies PPL-SPEC-000635
     @satisfies PPL-SPEC-000636 */
  template<typename Q, typename R>
  friend typename Ptr_Iterator<Q>::difference_type
  Parma_Polyhedra_Library::Implementation::
  operator-(const Ptr_Iterator<Q>& x, const Ptr_Iterator<R>& y);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements compatible pointer-adapter displacement or difference
      on the admitted borrowed array.
    \param m Signed iterator displacement.
    \param y Right operand of the comparison or arithmetic operation.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000635
    @satisfies PPL-SPEC-000636
  */
  #endif
  /* @satisfies PPL-SPEC-000635
     @satisfies PPL-SPEC-000636 */
  friend Ptr_Iterator<P>
  Parma_Polyhedra_Library::Implementation::
  operator+<>(typename Ptr_Iterator<P>::difference_type m,
              const Ptr_Iterator<P>& y);
};

#include "Ptr_Iterator_inlines.hh"

#endif // !defined(PPL_PTR_ITERATOR_DEFS_HH)
