/* DB_Row class declaration.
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

#ifndef PPL_DB_ROW_DEFS_HH
#define PPL_DB_ROW_DEFS_HH 1

#include "DB_Row_types.hh"
#include "globals_types.hh"
#include "Ptr_Iterator_defs.hh"
#include <cstddef>
#include <vector>

#ifndef PPL_DB_ROW_EXTRA_DEBUG
#ifdef PPL_ABI_BREAKING_EXTRA_DEBUG
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  When PPL_DB_ROW_EXTRA_DEBUG evaluates to <CODE>true</CODE>, each instance
  of the class DB_Row carries its own capacity; this enables extra
  consistency checks to be performed.
  \ingroup PPL_CXX_interface
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
#define PPL_DB_ROW_EXTRA_DEBUG 1
#else // !defined(PPL_ABI_BREAKING_EXTRA_DEBUG)
#define PPL_DB_ROW_EXTRA_DEBUG 0
#endif // !defined(PPL_ABI_BREAKING_EXTRA_DEBUG)
#endif // !defined(PPL_DB_ROW_EXTRA_DEBUG)


#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  The handler of the actual DB_Row implementation.

  \ingroup PPL_CXX_interface
  Exception-safety is the only responsibility of this class: it has
  to ensure that its \p impl member is correctly deallocated.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000660 Owns implementation cleanup through completed and incomplete row lifetimes. */
template <typename T>
class Parma_Polyhedra_Library::DB_Row_Impl_Handler {
public:
  /*! \brief
    Default constructor.

    @satisfies PPL-SPEC-000660 Starts with no owned row implementation.
  */
  DB_Row_Impl_Handler();

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000660 Releases the owned implementation and every completed coefficient.
  */
  ~DB_Row_Impl_Handler();

  class Impl;

  //! A pointer to the actual implementation.
  Impl* impl;

#if PPL_DB_ROW_EXTRA_DEBUG
  //! The capacity of \p impl (only available during debugging).
  dimension_type capacity_;
#endif // PPL_DB_ROW_EXTRA_DEBUG

private:
  //! Copy construction is not allowed.
  /* @satisfies PPL-SPEC-000660 */
  DB_Row_Impl_Handler(const DB_Row_Impl_Handler&) = delete;

  //! Copy assignment is not allowed.
  /* @satisfies PPL-SPEC-000660 */
  DB_Row_Impl_Handler& operator=(const DB_Row_Impl_Handler&) = delete;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  The base class for the single rows of matrices.

  \ingroup PPL_CXX_interface
  The class template DB_Row<T> allows for the efficient representation of
  the single rows of a DB_Matrix. It contains elements of type T stored
  as a vector. The class T is a family of extended numbers that
  must provide representation for
  \f$ -\infty \f$, \f$0\f$,\f$ +\infty \f$ (and, consequently for <EM>nan</EM>,
  <EM>not a number</EM>, since this arises as the result of
  undefined sums like \f$ +\infty + (-\infty) \f$).

  The class T must provide the following methods:

  \code
    T()
  \endcode
  is the default constructor: no assumption is made on the particular
  object constructed, provided <CODE>T().OK()</CODE> gives <CODE>true</CODE>
  (see below).
  \code
    ~T()
  \endcode
  is the destructor.
  \code
    bool is_nan() const
  \endcode
  returns <CODE>true</CODE> if and only \p *this represents
  the  <EM>not a number</EM> value.
  \code
    bool OK() const
  \endcode
  returns <CODE>true</CODE> if and only if \p *this satisfies all
  its invariants.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000651 Owns an extended-number sequence with separate preconstructed and constructed states. */
template <typename T>
class Parma_Polyhedra_Library::DB_Row : private DB_Row_Impl_Handler<T> {
public:
  /*! \brief
    Pre-constructs a row owning no storage.

    This state may be destroyed, copied, assigned or swapped. Complete
    construction with construct(), or receive a constructed state through
    assignment or m_swap(), before
    querying the size or accessing coefficients.
  */
  /*!
    @satisfies PPL-SPEC-000651 Creates a preconstructed owner with no row storage.
  */
  DB_Row();

  //! \name Post-constructors.
  //@{
  /*! \brief
    Constructs a preconstructed row with positive-infinity entries.

    Builds a row with size \p sz and minimum capacity.
  */
  /*!
    @satisfies PPL-SPEC-000652 Constructs the requested infinity sequence.
      @satisfies PPL-SPEC-000660 Retains the completed coefficient prefix if construction fails.
  */
  void construct(dimension_type sz);

  /*! \brief
    Constructs a preconstructed row with positive-infinity entries.

    \param sz
    The size of the row that will be constructed.

    \param capacity
    The minimum capacity of the row that will be constructed.

    The row that we are constructing has a minimum capacity of
    (i.e., it can contain at least) \p capacity elements, \p sz of which
    will be constructed now.
  */
  /*!
    @satisfies PPL-SPEC-000652 Constructs the infinity sequence with the requested storage capacity.
      @satisfies PPL-SPEC-000660 Retains the completed coefficient prefix if construction fails.
  */
  void construct(dimension_type sz, dimension_type capacity);

  /*! \brief
    Constructs properly a conservative approximation of \p y.

    \param y
    A row containing the elements whose upward approximations will
    be used to properly construct \p *this.

    \param capacity
    The capacity of the constructed row.

    It is assumed that \p capacity is greater than or equal to the
    size of \p y.
  */
  /*!
    @satisfies PPL-SPEC-000657 Constructs independent coordinatewise upward bounds.
      @satisfies PPL-SPEC-000660 Retains owned storage and the completed prefix on recoverable failure.
  */
  template <typename U>
  void construct_upward_approximation(const DB_Row<U>& y,
                                      dimension_type capacity);

  //@}

  /*! \brief
    Tight constructor: resizing will require reallocation.

    @satisfies PPL-SPEC-000652 Constructs a tight infinity sequence.
    @satisfies PPL-SPEC-000660 Releases incomplete row resources when construction fails.
  */
  DB_Row(dimension_type sz);

  /*! \brief
    Sizing constructor with capacity.

    @satisfies PPL-SPEC-000652 Constructs an infinity sequence with explicit spare capacity.
    @satisfies PPL-SPEC-000660 Releases incomplete row resources when construction fails.
  */
  DB_Row(dimension_type sz, dimension_type capacity);

  /*! \brief
    Ordinary copy constructor.

    @satisfies PPL-SPEC-000653 Copies the construction state and independently owned values.
    @satisfies PPL-SPEC-000660 Releases incomplete row resources when copying fails.
  */
  DB_Row(const DB_Row& y);

  /*! \brief
    Copy constructor with specified capacity.

    It is assumed that \p capacity is greater than or equal to \p y size.
  */
  /*!
    @satisfies PPL-SPEC-000653 Copies values into independently owned explicit-capacity storage.
      @satisfies PPL-SPEC-000660 Releases incomplete row resources when copying fails.
  */
  DB_Row(const DB_Row& y, dimension_type capacity);

  /*! \brief
    Copy constructor with specified size and capacity.

    It is assumed that \p sz is greater than or equal to the size of \p y
    and, of course, that \p sz is less than or equal to \p capacity.
    Any new position is initialized to \f$+\infty\f$.
  */
  /*!
    @satisfies PPL-SPEC-000653 Copies the source prefix and adds an infinity suffix.
      @satisfies PPL-SPEC-000660 Releases incomplete row resources when construction fails.
  */
  DB_Row(const DB_Row& y, dimension_type sz, dimension_type capacity);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000660 Destroys the row owner and its completed coefficient sequence.
  */
  ~DB_Row();

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-000654 Replaces the target by an independently prepared copy.
    @satisfies PPL-SPEC-000660 Preserves the former target when replacement preparation fails.
  */
  DB_Row& operator=(const DB_Row& y);

  /*! \brief
    Exchanges the owned implementations and construction states.

    Either row may be constructed or preconstructed. Swapping makes no
    coefficient copies or allocations; self-swap leaves the state unchanged.
    Pointers and references to coefficients still refer to the same objects,
    now owned by the other row. They remain valid while that storage remains
    alive and unmoved.
  */
  /*!
    @satisfies PPL-SPEC-000654 Exchanges complete row owners and construction states without copying entries.
  */
  void m_swap(DB_Row& y);

  /*! \brief
    Allocates memory for a default constructed DB_Row object,
    allowing for \p capacity coefficients at most.

    It is assumed that no allocation has been performed before
    (otherwise, a memory leak will occur).
    After execution, the size of the DB_Row object is zero.
  */
  /*!
    @satisfies PPL-SPEC-000652 Creates a constructed zero-length row with reserved coefficient slots.
      @satisfies PPL-SPEC-000660 Retains the preconstructed state if first allocation fails.
  */
  void allocate(dimension_type capacity);

  /*! \brief
    Expands the row to size \p new_size.

    Adds new positions to the implementation of the row
    obtaining a new row with size \p new_size.
    It is assumed that \p new_size is between the current size
    and capacity of the row. The new positions are initialized
    to \f$+\infty\f$.
  */
  /*!
    @satisfies PPL-SPEC-000656 Adds an infinity suffix while preserving the old prefix.
      @satisfies PPL-SPEC-000660 Records the successfully constructed prefix on element failure.
  */
  void expand_within_capacity(dimension_type new_size);

  /*! \brief
    Shrinks the row by erasing elements at the end.

    Destroys elements of the row implementation
    from position \p new_size to the end.
    It is assumed that \p new_size is not greater than the current size.
  */
  /*!
    @satisfies PPL-SPEC-000656 Destroys the removed suffix while preserving prefix objects and storage.
  */
  void shrink(dimension_type new_size);

  /*! \brief
    Returns the size() of the largest possible DB_Row.

    @satisfies PPL-SPEC-000655 Reports a metadata-inclusive byte-safe element-count limit.
  */
  static dimension_type max_size();

  /*! \brief
    Gives the number of coefficients currently in use.

    @satisfies PPL-SPEC-000655 Returns the constructed logical entry count.
  */
  dimension_type size() const;

  //! \name Subscript operators.
  //@{
  /*! \brief
    Returns a reference to the element of the row indexed by \p k.

    @satisfies PPL-SPEC-000655 Borrows the exact indexed mutable entry.
  */
  T& operator[](dimension_type k) &;

  /*! @satisfies PPL-SPEC-000655 Requires a live lvalue owner for the borrowed result. */
  T& operator[](dimension_type k) && = delete;

  /*! \brief
    Returns a constant reference to the element of the row indexed by \p k.

    @satisfies PPL-SPEC-000655 Borrows the exact indexed const entry.
  */
  const T& operator[](dimension_type k) const &;

  /*! @satisfies PPL-SPEC-000655 Requires a live lvalue owner for the borrowed result. */
  const T& operator[](dimension_type k) const && = delete;
  //@}

  /*! \brief
    A (non const) random access iterator to access the row's elements.

    @satisfies PPL-SPEC-000655 Provides the mutable random-access coefficient range.
  */
  typedef Implementation::Ptr_Iterator<T*> iterator;

  /*! \brief
    A const random access iterator to access the row's elements.

    @satisfies PPL-SPEC-000655 Provides the const random-access coefficient range.
  */
  typedef Implementation::Ptr_Iterator<const T*> const_iterator;

  /*! \brief
    Returns the mutable iterator to the first logical element,
    or the past-the-end iterator for a constructed empty row.
  */
  /*!
    @satisfies PPL-SPEC-000655 Returns the first mutable logical position.
  */
  iterator begin() &;

  /*! @satisfies PPL-SPEC-000655 Requires a live lvalue owner for the borrowed result. */
  iterator begin() && = delete;

  /*! \brief
    Returns the past-the-end iterator.

    @satisfies PPL-SPEC-000655 Returns the mutable one-past logical position.
  */
  iterator end() &;

  /*! @satisfies PPL-SPEC-000655 Requires a live lvalue owner for the borrowed result. */
  iterator end() && = delete;

  /*! \brief
    Returns the const iterator pointing to the first element,
    if \p *this is not empty;
    otherwise, returns the past-the-end const iterator.
  */
  /*!
    @satisfies PPL-SPEC-000655 Returns the first const logical position.
  */
  const_iterator begin() const &;

  /*! @satisfies PPL-SPEC-000655 Requires a live lvalue owner for the borrowed result. */
  const_iterator begin() const && = delete;

  /*! \brief
    Returns the past-the-end const iterator.

    @satisfies PPL-SPEC-000655 Returns the const one-past logical position.
  */
  const_iterator end() const &;

  /*! @satisfies PPL-SPEC-000655 Requires a live lvalue owner for the borrowed result. */
  const_iterator end() const && = delete;

  /*! \brief
    Returns a lower bound to the total size in bytes of the memory
    occupied by \p *this.
  */
  /*!
    @satisfies PPL-SPEC-000658 Returns the total memory lower bound using available capacity information.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns a lower bound to the size in bytes of the memory
    managed by \p *this.
  */
  /*!
    @satisfies PPL-SPEC-000658 Returns the external memory lower bound using available capacity information.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this,
    provided the capacity of \p *this is given by \p capacity.
  */
  /*!
    @satisfies PPL-SPEC-000658 Accounts for the wrapper and the known-capacity owned allocation.
  */
  memory_size_type total_memory_in_bytes(dimension_type capacity) const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this,
    provided the capacity of \p *this is given by \p capacity.
  */
  /*!
    @satisfies PPL-SPEC-000658 Accounts for known-capacity implementation storage and coefficient payload.
  */
  memory_size_type external_memory_in_bytes(dimension_type capacity) const;

  /*! \brief
    Tests expected size, element validity and absence of NaN.

    The row must own live inspectable storage. Extra-debug configurations
    also compare capacity metadata and check that size fits capacity.
    Ordinary builds need not retain that metadata; this query cannot
    validate unconstructed storage or repair bad entries.

    @satisfies PPL-SPEC-000659 Checks logical metadata, configured capacity metadata and non-NaN element validity.
  */
  bool OK(dimension_type row_size, dimension_type row_capacity) const;

private:
  template <typename U> friend class Parma_Polyhedra_Library::DB_Row;

  /*! \brief
    Exception-safe copy construction mechanism for coefficients.

    @satisfies PPL-SPEC-000653 Copies the source coefficient sequence into fresh owned storage.
    @satisfies PPL-SPEC-000660 Records completed coefficient lifetimes for cleanup on failure.
  */
  void copy_construct_coefficients(const DB_Row& y);

#if PPL_DB_ROW_EXTRA_DEBUG
  //! Returns the capacity of the row (only available during debugging).
  dimension_type capacity() const;
#endif // PPL_DB_ROW_EXTRA_DEBUG
};

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps \p x with \p y.

  \relates DB_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000654 Exchanges complete row owners without copying coefficient values. */
template <typename T>
void swap(DB_Row<T>& x, DB_Row<T>& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps objects referred by \p x and \p y.

  \relates DB_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000654 Exchanges the complete row owners at two vector positions. */
template <typename T>
void iter_swap(typename std::vector<DB_Row<T> >::iterator x,
               typename std::vector<DB_Row<T> >::iterator y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! \name Classical comparison operators.
//@{
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! \relates DB_Row */
/*!
  @satisfies PPL-SPEC-000655 Compares constructed logical sequences by size and pairwise values.
  Inequality expressions negate this comparison through C++20 rewriting.
*/
template <typename T>
bool operator==(const DB_Row<T>& x, const DB_Row<T>& y);


#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//@}
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)

} // namespace Parma_Polyhedra_Library


#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  The real implementation of a DB_Row object.

  \ingroup PPL_CXX_interface
  The class DB_Row_Impl_Handler::Impl provides the implementation of
  DB_Row objects and, in particular, of the corresponding memory
  allocation functions.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000660 Tracks complete coefficient lifetimes within the owned row allocation. */
template <typename T>
class Parma_Polyhedra_Library::DB_Row_Impl_Handler<T>::Impl {
public:
  //! \name Custom allocator and deallocator.
  //@{

  /*! \brief
    Allocates a chunk of memory able to contain \p capacity T objects
    beyond the specified \p fixed_size and returns a pointer to the new
    allocated memory.
  */
  /*!
    @satisfies PPL-SPEC-000660 Allocates metadata plus the admitted coefficient-slot extent.
  */
  static void* operator new(size_t fixed_size, dimension_type capacity);

  /*! \brief
    Uses the standard delete operator to free the memory \p p points to.

    @satisfies PPL-SPEC-000660 Releases row backing storage after coefficient cleanup.
  */
  static void operator delete(void* p);

  /*! \brief
    Placement version: uses the standard operator delete to free
    the memory \p p points to.
  */
  /*!
    @satisfies PPL-SPEC-000660 Releases incomplete placement-allocation storage.
  */
  static void operator delete(void* p, dimension_type capacity);
  //@}

  /*! \brief
    Default constructor.

    @satisfies PPL-SPEC-000652 Starts the implementation with zero logical coefficients.
  */
  Impl();

  /*! \brief
    Destructor.

    Uses <CODE>shrink()</CODE> method with argument \f$0\f$
    to delete all the row elements.
  */
  /*!
    @satisfies PPL-SPEC-000660 Destroys every recorded coefficient before releasing the allocation.
  */
  ~Impl();

  /*! \brief
    Expands the row to size \p new_size.

    It is assumed that \p new_size is between the current size and capacity.
  */
  /*!
    @satisfies PPL-SPEC-000656 Constructs and records a positive-infinity suffix.
  */
  void expand_within_capacity(dimension_type new_size);

  /*! \brief
    Shrinks the row by erasing elements at the end.

    It is assumed that \p new_size is not greater than the current size.
  */
  /*!
    @satisfies PPL-SPEC-000656 Destroys the logical suffix in reverse construction order.
  */
  void shrink(dimension_type new_size);

  /*! \brief
    Exception-safe copy construction mechanism for coefficients.

    @satisfies PPL-SPEC-000653 Copies source coefficients into newly owned slots.
    @satisfies PPL-SPEC-000660 Records every completed coefficient lifetime.
  */
  void copy_construct_coefficients(const Impl& y);

  /*! \brief
    Exception-safe upward approximation construction mechanism
    for coefficients.
  */
  /*!
    @satisfies PPL-SPEC-000657 Constructs coordinatewise upward-converted coefficients.
      @satisfies PPL-SPEC-000660 Records every completed converted coefficient lifetime.
  */
  template <typename U>
  void construct_upward_approximation(const U& y);

  /*! \brief
    Returns the size() of the largest possible Impl.

    @satisfies PPL-SPEC-000655 Includes implementation metadata in the representable allocation bound.
  */
  static dimension_type max_size();

  //! \name Size accessors.
  //@{
  /*! \brief
    Returns the actual size of \p this.

    @satisfies PPL-SPEC-000655 Reports the logical coefficient count.
  */
  dimension_type size() const;

  /*! \brief
    Sets to \p new_sz the actual size of \p *this.

    @satisfies PPL-SPEC-000656 Records the live logical prefix after suffix removal.
  */
  void set_size(dimension_type new_sz);

  /*! \brief
    Increments the size of \p *this by 1.

    @satisfies PPL-SPEC-000660 Records a newly completed coefficient lifetime.
  */
  void bump_size();
  //@}

  //! \name Subscript operators.
  //@{
  /*! \brief
    Returns a reference to the element of \p *this indexed by \p k.

    @satisfies PPL-SPEC-000655 Borrows an occupied mutable coefficient.
  */
  T& operator[](dimension_type k);

  /*! \brief
    Returns a constant reference to the element of \p *this indexed by \p k.

    @satisfies PPL-SPEC-000655 Borrows an occupied const coefficient.
  */
  const T& operator[](dimension_type k) const;
  //@}

  /*! \brief
    Returns a lower bound to the total size in bytes of the memory
    occupied by \p *this.
  */
  /*!
    @satisfies PPL-SPEC-000658 Accounts for implementation bytes using logical size as a lower capacity bound.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-000658 Accounts for known-capacity implementation bytes and coefficient payload.
  */
  memory_size_type total_memory_in_bytes(dimension_type capacity) const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000658 Sums live coefficient external payload.
  */
  memory_size_type external_memory_in_bytes() const;

private:
  friend class DB_Row<T>;

  //! The number of coefficients in the row.
  dimension_type size_;

  //! The vector of coefficients.
#if PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
  // A zero-length trailing array is a GNU extension.  This header is
  // installed, so keep -Wpedantic clients of GCC and Clang quiet.
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wzero-length-array"
#endif
#if defined(__GNUC__)
  __extension__
#endif
  T vec_[0];
#if defined(__clang__)
#pragma clang diagnostic pop
#endif
#else
  T vec_[1];
#endif

  //! Copy construction is not allowed.
  /* @satisfies PPL-SPEC-000660 */
  Impl(const Impl& y) = delete;

  //! Assignment is not allowed.
  /* @satisfies PPL-SPEC-000660 */
  Impl& operator=(const Impl&) = delete;

  //! Exception-safe copy construction mechanism.
  /* @satisfies PPL-SPEC-000653
     @satisfies PPL-SPEC-000660 */
  void copy_construct(const Impl& y);
};

#include "DB_Row_inlines.hh"
#include "DB_Row_templates.hh"

#endif // !defined(PPL_DB_ROW_DEFS_HH)
