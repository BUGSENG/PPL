/* Bit_Row class declaration.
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

#ifndef PPL_BIT_ROW_DEFS_HH
#define PPL_BIT_ROW_DEFS_HH 1

#include "Bit_Row_types.hh"
#include "globals_types.hh"
#include <iosfwd>
#include <gmpxx.h>
#include <vector>

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps \p x with \p y.

  \relatesalso Bit_Row
  @satisfies PPL-SPEC-000449
*/
void swap(Bit_Row& x, Bit_Row& y);
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps objects referred by \p x and \p y.

  \relatesalso Bit_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000449 */
void
iter_swap(std::vector<Bit_Row>::iterator x,
          std::vector<Bit_Row>::iterator y);

// Put them in the namespace here to declare them friends later.

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are equal.

  \relatesalso Bit_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000447 */
bool operator==(const Bit_Row& x, const Bit_Row& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are not equal.

  \relatesalso Bit_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000447 */
bool operator!=(const Bit_Row& x, const Bit_Row& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Orders bit sets by their least differing position.

  \relatesalso Bit_Row
  Compares \p x with \p y starting from the least significant bits.
  The ordering is total and has the following property: if \p x and \p y
  are two rows seen as sets of naturals, if \p x is a strict subset
  of \p y, then \p x comes before \p y.

  Returns
  - -1 if \p x comes before \p y in the ordering;
  -  0 if \p x and \p y are equal;
  -  1 if \p x comes after \p y in the ordering.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000448 */
int compare(const Bit_Row& x, const Bit_Row& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Set-theoretic inclusion test.

  \relatesalso Bit_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000447 */
bool subset_or_equal(const Bit_Row& x, const Bit_Row& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Set-theoretic inclusion test: sets \p strict_subset to a Boolean
  indicating whether the inclusion is strict or not.

  \relatesalso Bit_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000447   On a true result strict_subset states whether inclusion is proper.
  On false its value is unspecified; do not use it as a second result.

  \param x
  The bit row operand.
  \param y
  The bit row operand.
  \param strict_subset
  Whether strict rather than non-strict inclusion is required.
  \return
  \c true if the first represented set is included in the second; \c false
  otherwise.
*/
bool subset_or_equal(const Bit_Row& x, const Bit_Row& y,
                     bool& strict_subset);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Set-theoretic strict inclusion test.

  \relatesalso Bit_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000447 */
bool strict_subset(const Bit_Row& x, const Bit_Row& y);

} // namespace Parma_Polyhedra_Library

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  A row in a matrix of bits.

  \ingroup PPL_CXX_interface
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000441 */
class Parma_Polyhedra_Library::Bit_Row {
public:
  /*! \brief
    Default constructor.

    @satisfies PPL-SPEC-000442
  */
  Bit_Row();

  /*! \brief
    Copy constructor.

    @satisfies PPL-SPEC-000442
  */
  Bit_Row(const Bit_Row& y);

  /*! \brief
    Set-union constructor.

    Constructs an object containing the set-union of \p y and \p z.

    @satisfies PPL-SPEC-000445
  */
  Bit_Row(const Bit_Row& y, const Bit_Row& z);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000442
  */
  ~Bit_Row();

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-000442
  */
  Bit_Row& operator=(const Bit_Row& y) &;

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000449
  */
  void m_swap(Bit_Row& y) noexcept;

  /*! \brief
    Returns the truth value corresponding to the bit in position \p k.

    @satisfies PPL-SPEC-000443
  */
  bool operator[](unsigned long k) const;

  /*! \brief
    Sets the bit in position \p k.

    @satisfies PPL-SPEC-000443
  */
  void set(unsigned long k);

  /*! \brief
    Sets bits up to position \p k (excluded).

    @satisfies PPL-SPEC-000444
  */
  void set_until(unsigned long k);

  /*! \brief
    Clears the bit in position \p k.

    @satisfies PPL-SPEC-000443
  */
  void clear(unsigned long k);

  /*! \brief
    Clears bits from position \p k (included) onward.

    @satisfies PPL-SPEC-000444
  */
  void clear_from(unsigned long k);

  /*! \brief Translates each set-bit index by \p count.

    Bit \f$k+\mathrm{count}\f$ receives the old value of bit \f$k\f$;
    all lower bits become zero. The number of set bits is preserved.
    The caller shall ensure that every resulting set-bit index is less
    than \c ULONG_MAX, which is reserved as the scan sentinel.
    @satisfies PPL-SPEC-001648
  */
  void shift_left(unsigned long count);

  /*! \brief
    Clears all the bits of the row.

    @satisfies PPL-SPEC-000444
  */
  void clear();

  /*! \brief
    Assigns to \p *this the set-theoretic union of \p x and \p y.

    @satisfies PPL-SPEC-000445
  */
  void union_assign(const Bit_Row& x, const Bit_Row& y);

  /*! \brief
    Assigns the union of \p x and \p y and returns its number of set bits.

    @satisfies PPL-SPEC-000445
  */
  unsigned long union_assign_and_count(const Bit_Row& x, const Bit_Row& y);

  /*! \brief
    Assigns to \p *this the set-theoretic intersection of \p x and \p y.

    @satisfies PPL-SPEC-000445
  */
  void intersection_assign(const Bit_Row& x, const Bit_Row& y);

  /*! \brief
    Assigns to \p *this the set-theoretic difference of \p x and \p y.

    Use the operand sets on entry, allowing either or both operands to be
    this row. The complement is held in a pooled unbounded-integer temporary;
    a non-thread-safe build requires serialization with other pool users.

    @satisfies PPL-SPEC-000445
  */
  void difference_assign(const Bit_Row& x, const Bit_Row& y);


  friend int compare(const Bit_Row& x, const Bit_Row& y);
  friend bool operator==(const Bit_Row& x, const Bit_Row& y);
  friend bool operator!=(const Bit_Row& x, const Bit_Row& y);
  friend bool subset_or_equal(const Bit_Row& x, const Bit_Row& y);
  friend bool subset_or_equal(const Bit_Row& x, const Bit_Row& y,
                              bool& strict_subset);
  friend bool strict_subset(const Bit_Row& x, const Bit_Row& y);

  /*! \brief
    Returns the index of the first set bit or ULONG_MAX if no bit is set.

    @satisfies PPL-SPEC-000446
  */
  unsigned long first() const;

  /*! \brief
    Returns the index of the first set bit after \p position
    or ULONG_MAX if no bit after \p position is set.

  @satisfies PPL-SPEC-000446
  */
  unsigned long next(unsigned long position) const;

  /*! \brief
    Returns the index of the last set bit or ULONG_MAX if no bit is set.

    @satisfies PPL-SPEC-000446
  */
  unsigned long last() const;

  /*! \brief
    Returns the index of the first set bit before \p position
    or ULONG_MAX if no bits before \p position is set.

  @satisfies PPL-SPEC-000446
  */
  unsigned long prev(unsigned long position) const;

  /*! \brief
    Returns the number of set bits in the row.

    @satisfies PPL-SPEC-000446
  */
  unsigned long count_ones() const;

  /*! \brief
    Returns <CODE>true</CODE> if no bit is set in the row.

    @satisfies PPL-SPEC-000446
  */
  bool empty() const;

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-000450
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000450
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Checks if all the invariants are satisfied

    @satisfies PPL-SPEC-000450
  */
  bool OK() const;

private:
  //! Bit-vector representing the row.
  mpz_t vec;

  /*! \brief
    Assigns to \p *this the union of \p y and \p z.

    The size of \p y must be be less than or equal to the size of \p z.
    Upon entry, \p vec must have allocated enough space to contain the result.
  */
  void union_helper(const Bit_Row& y, const Bit_Row& z);
};

#include "Bit_Row_inlines.hh"

#endif // !defined(PPL_BIT_ROW_DEFS_HH)
