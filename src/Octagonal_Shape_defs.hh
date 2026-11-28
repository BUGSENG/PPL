/* Octagonal_Shape class declaration.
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

#ifndef PPL_OCTAGONAL_SHAPE_DEFS_HH
#define PPL_OCTAGONAL_SHAPE_DEFS_HH 1

#include "Octagonal_Shape_types.hh"
#include "globals_types.hh"
#include "Constraint_types.hh"
#include "Generator_types.hh"
#include "Congruence_types.hh"
#include "Linear_Expression_types.hh"
#include "Constraint_System_types.hh"
#include "Generator_System_types.hh"
#include "Congruence_System_types.hh"
#include "OR_Matrix_defs.hh"
#include "Poly_Con_Relation_defs.hh"
#include "Poly_Gen_Relation_defs.hh"
#include "Polyhedron_types.hh"
#include "Box_types.hh"
#include "Grid_types.hh"
#include "BD_Shape_types.hh"
#include "Variable_defs.hh"
#include "Variables_Set_types.hh"
#include "Checked_Number_defs.hh"
#include "WRD_coefficient_types_defs.hh"
#include "Bit_Row_defs.hh"
#include "Interval_types.hh"
#include "Linear_Form_types.hh"
#include <vector>
#include <span>
#include <bit>
#include <cstdint>
#include <limits>
#include <utility>
#include "assertions.hh"
#include <cstddef>
#include <climits>
#include <iosfwd>

namespace Parma_Polyhedra_Library {

namespace Implementation {
namespace Octagonal_Shapes {

/*! \brief A contiguous bit mask for physical coherent matrix entries.

    Rows use the same triangular bounds as OR_Matrix. Each row starts at a
    word boundary; equal-width groups of rows make offsets computable without
    a row directory. The owner allocates one zeroed buffer, including empty
    rows, instead of allocating each nonempty Bit_Row separately. Set bits
    retain the producer's canonical entries, including zero-class cycles.
  @satisfies PPL-SPEC-001176
*/
class Packed_Redundancy {
  using Word = std::uint64_t;
  static constexpr size_t word_bits = std::numeric_limits<Word>::digits;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Stores and manipulates the packed redundancy mask used to select
      an irredundant octagonal constraint description.
    \param row Valid packed row index.
    \return First word offset of the selected packed row.
    @satisfies PPL-SPEC-001154
  */
  #endif
  /* @satisfies PPL-SPEC-001154 */
  static size_t offset(size_t row) {
    const size_t group = row / word_bits;
    return (word_bits / 2) * group * (group + 1)
      + (row % word_bits) * (group + 1);
  }

  std::vector<Word> words;
  size_t num_rows = 0;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Stores and manipulates the packed redundancy mask used to select
      an irredundant octagonal constraint description.
    \param row Packed words whose set bits are counted.
    \return Number of set bits in the packed words.
    @satisfies PPL-SPEC-001154
  */
  #endif
  /* @satisfies PPL-SPEC-001154 */
  static unsigned long count_ones(std::span<const Word> row) {
    unsigned long count = 0;
    for (size_t i = 0; i < row.size(); ++i) {
      count += std::popcount(row[i]);
    }
    return count;
  }

public:
  /*!
    @satisfies PPL-SPEC-001176
  */
  class Const_Row {
    std::span<const Word> words;
  public:
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Stores and manipulates the packed redundancy mask used to select
        an irredundant octagonal constraint description.
      \param data Borrowed packed words for the row view.
      @satisfies PPL-SPEC-001154
    */
    #endif
    /* @satisfies PPL-SPEC-001154 */
    explicit Const_Row(std::span<const Word> data) : words(data) { }
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Stores and manipulates the packed redundancy mask used to select
        an irredundant octagonal constraint description.
      \param bit Bit position within the selected packed row.
      \return True exactly when the selected packed bit is set.
      @satisfies PPL-SPEC-001154
    */
    #endif
    /* @satisfies PPL-SPEC-001154 */
    bool operator[](unsigned long bit) const {
      PPL_ASSERT(bit / word_bits < words.size());
      return (words[bit / word_bits] >> (bit % word_bits)) & 1;
    }
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Stores and manipulates the packed redundancy mask used to select
        an irredundant octagonal constraint description.
      \return Value of the specified query or construction.
      @satisfies PPL-SPEC-001154
    */
    #endif
    /* @satisfies PPL-SPEC-001154 */
    unsigned long count_ones() const {
      return Packed_Redundancy::count_ones(words);
    }
  };

  /*!
    @satisfies PPL-SPEC-001176
  */
  class Row {
    std::span<Word> words;
  public:
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Stores and manipulates the packed redundancy mask used to select
        an irredundant octagonal constraint description.
      \param data Borrowed packed words for the row view.
      @satisfies PPL-SPEC-001154
    */
    #endif
    /* @satisfies PPL-SPEC-001154 */
    explicit Row(std::span<Word> data) : words(data) { }
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Stores and manipulates the packed redundancy mask used to select
        an irredundant octagonal constraint description.
      \param bit Bit position within the selected packed row.
      \return True exactly when the selected packed bit is set.
      @satisfies PPL-SPEC-001154
    */
    #endif
    /* @satisfies PPL-SPEC-001154 */
    bool operator[](unsigned long bit) const {
      return Const_Row(words)[bit];
    }
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Stores and manipulates the packed redundancy mask used to select
        an irredundant octagonal constraint description.
      \param bit Bit position within the selected packed row.
      @satisfies PPL-SPEC-001154
    */
    #endif
    /* @satisfies PPL-SPEC-001154 */
    void set(unsigned long bit) {
      PPL_ASSERT(bit / word_bits < words.size());
      words[bit / word_bits] |= Word(1) << (bit % word_bits);
    }
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Stores and manipulates the packed redundancy mask used to select
        an irredundant octagonal constraint description.
      \param bit Bit position within the selected packed row.
      @satisfies PPL-SPEC-001154
    */
    #endif
    /* @satisfies PPL-SPEC-001154 */
    void clear(unsigned long bit) {
      PPL_ASSERT(bit / word_bits < words.size());
      words[bit / word_bits] &= ~(Word(1) << (bit % word_bits));
    }
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Stores and manipulates the packed redundancy mask used to select
        an irredundant octagonal constraint description.
      \return Value of the specified query or construction.
      @satisfies PPL-SPEC-001154
    */
    #endif
    /* @satisfies PPL-SPEC-001154 */
    unsigned long count_ones() const {
      return Packed_Redundancy::count_ones(words);
    }
  };

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Stores and manipulates the packed redundancy mask used to select
      an irredundant octagonal constraint description.
    @satisfies PPL-SPEC-001154
  */
  #endif
  /* @satisfies PPL-SPEC-001154 */
  Packed_Redundancy() = default;
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Stores and manipulates the packed redundancy mask used to select
      an irredundant octagonal constraint description.
    \param rows Number of packed rows to retain.
    @satisfies PPL-SPEC-001154
  */
  #endif
  /* @satisfies PPL-SPEC-001154 */
  explicit Packed_Redundancy(size_t rows) { resize(rows); }
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Stores and manipulates the packed redundancy mask used to select
      an irredundant octagonal constraint description.
    \return True exactly when the specified predicate holds.
    @satisfies PPL-SPEC-001154
  */
  #endif
  /* @satisfies PPL-SPEC-001154 */
  bool empty() const { return num_rows == 0; }
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Stores and manipulates the packed redundancy mask used to select
      an irredundant octagonal constraint description.
    \return Value of the specified query or construction.
    @satisfies PPL-SPEC-001154
  */
  #endif
  /* @satisfies PPL-SPEC-001154 */
  size_t size() const { return num_rows; }

  // Called with an empty mask and an existing OR_Matrix's even row count.
  // The matrix's allocation bound also bounds the smaller packed mask and
  // the products in offset(). Leave the owner unchanged if allocation fails.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Stores and manipulates the packed redundancy mask used to select
      an irredundant octagonal constraint description.
    \param rows Number of packed rows to retain.
    @satisfies PPL-SPEC-001154
  */
  #endif
  /* @satisfies PPL-SPEC-001154 */
  void resize(size_t rows) {
    PPL_ASSERT(empty() && rows % 2 == 0);
    words.assign(offset(rows), Word(0));
    num_rows = rows;
  }

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Stores and manipulates the packed redundancy mask used to select
      an irredundant octagonal constraint description.
    \param row Valid packed row index.
    \return Writable view borrowing the selected packed row.
    @satisfies PPL-SPEC-001154
  */
  #endif
  /* @satisfies PPL-SPEC-001154 */
  Row operator[](size_t row) {
    PPL_ASSERT(row < num_rows);
    return Row(std::span(words.data() + offset(row), row / word_bits + 1));
  }
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Stores and manipulates the packed redundancy mask used to select
      an irredundant octagonal constraint description.
    \param row Valid packed row index.
    \return Read-only view borrowing the selected packed row.
    @satisfies PPL-SPEC-001154
  */
  #endif
  /* @satisfies PPL-SPEC-001154 */
  Const_Row operator[](size_t row) const {
    PPL_ASSERT(row < num_rows);
    return Const_Row(std::span(words.data() + offset(row), row / word_bits + 1));
  }
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Stores and manipulates the packed redundancy mask used to select
      an irredundant octagonal constraint description.
    \param y Other packed-row owner to exchange with the receiver.
    @satisfies PPL-SPEC-001154
  */
  #endif
  /* @satisfies PPL-SPEC-001154 */
  void swap(Packed_Redundancy& y) noexcept {
    words.swap(y.words);
    std::swap(num_rows, y.num_rows);
  }
};

} // namespace Octagonal_Shapes
} // namespace Implementation


namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Octagonal_Shape
  Writes a textual representation of \p oct on \p s:
  <CODE>false</CODE> is written if \p oct is an empty polyhedron;
  <CODE>true</CODE> is written if \p oct is a universe polyhedron;
  a system of constraints defining \p oct is written otherwise,
  all constraints separated by ", ".

  \param s
  The stream to which the representation is written.
  \param oct
  The octagonal shape operand.
  \return
  The output stream, after insertion.
*/
template <typename T>
std::ostream&
operator<<(std::ostream& s, const Octagonal_Shape<T>& oct);

} // namespace IO_Operators

/*! \brief
  Swaps \p x with \p y.

  \relates Octagonal_Shape

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
template <typename T>
void swap(Octagonal_Shape<T>& x, Octagonal_Shape<T>& y);

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are the same octagon.

  \relates Octagonal_Shape
  Note that \p x and \p y may be dimension-incompatible shapes:
  in this case, the value <CODE>false</CODE> is returned.

  Inequality expressions negate this comparison through C++20 rewriting.

  \param x
  The octagonal shape operand.
  \param y
  The octagonal shape operand.
  \return
  <CODE>true</CODE> if and only if \p x and \p y are the same octagon.
*/
template <typename T>
bool operator==(const Octagonal_Shape<T>& x, const Octagonal_Shape<T>& y);

/*! \brief
  Computes a directed rectilinear distance of selected bound tables.

  For equal dimensions, store a bound on the sum of absolute coordinate
  differences of the strongly closed physical bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Count each physical
  signed normal once, retaining doubled unary bounds; do not add its
  coherent duplicate. Matching positive infinities contribute zero, an
  unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. Use three Checked_Number<To, Extended_Number_Policy> workspaces.
  Rounded closure tables need not be canonical or independent of
  representation history.

  \relates Octagonal_Shape
  @satisfies PPL-SPEC-001231
  @satisfies PPL-SPEC-001230

  \param r
  Receives the computed distance approximation.
  \param x
  The octagonal shape operand.
  \param y
  The octagonal shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  For equal dimensions, store a bound on the sum of absolute coordinate
  differences of the strongly closed physical bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Count each physical
  signed normal once, retaining doubled unary bounds; do not add its
  coherent duplicate. Matching positive infinities contribute zero, an
  unmatched one positive infinity.
*/
template <typename To, typename T>
bool rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const Octagonal_Shape<T>& x,
                                 const Octagonal_Shape<T>& y,
                                 Rounding_Dir dir);

/*! \brief
  Computes a directed rectilinear distance of selected bound tables.

  For equal dimensions, store a bound on the sum of absolute coordinate
  differences of the strongly closed physical bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Count each physical
  signed normal once, retaining doubled unary bounds; do not add its
  coherent duplicate. Matching positive infinities contribute zero, an
  unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. Use three Checked_Number<Temp, Extended_Number_Policy> workspaces.
  Rounded closure tables need not be canonical or independent of
  representation history.

  \relates Octagonal_Shape
  @satisfies PPL-SPEC-001231
  @satisfies PPL-SPEC-001230

  \param r
  Receives the computed distance approximation.
  \param x
  The octagonal shape operand.
  \param y
  The octagonal shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  For equal dimensions, store a bound on the sum of absolute coordinate
  differences of the strongly closed physical bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Count each physical
  signed normal once, retaining doubled unary bounds; do not add its
  coherent duplicate. Matching positive infinities contribute zero, an
  unmatched one positive infinity.
*/
template <typename Temp, typename To, typename T>
bool rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const Octagonal_Shape<T>& x,
                                 const Octagonal_Shape<T>& y,
                                 Rounding_Dir dir);

/*! \brief
  Computes a directed rectilinear distance of selected bound tables.

  For equal dimensions, store a bound on the sum of absolute coordinate
  differences of the strongly closed physical bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Count each physical
  signed normal once, retaining doubled unary bounds; do not add its
  coherent duplicate. Matching positive infinities contribute zero, an
  unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. The supplied workspaces must be pairwise distinct and disjoint
  from source-owned storage. r must also be disjoint from sources, but may
  overlap one workspace or its compatible raw storage. Rounded closure
  tables need not be canonical or independent of representation history.

  \relates Octagonal_Shape
  @satisfies PPL-SPEC-001231
  @satisfies PPL-SPEC-001230

  \param r
  Receives the computed distance approximation.
  \param x
  The octagonal shape operand.
  \param y
  The octagonal shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \param tmp0
  Scratch storage for intermediate arithmetic.
  \param tmp1
  Scratch storage for intermediate arithmetic.
  \param tmp2
  Scratch storage for intermediate arithmetic.
  \return
  For equal dimensions, store a bound on the sum of absolute coordinate
  differences of the strongly closed physical bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Count each physical
  signed normal once, retaining doubled unary bounds; do not add its
  coherent duplicate. Matching positive infinities contribute zero, an
  unmatched one positive infinity.
*/
template <typename Temp, typename To, typename T>
bool rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const Octagonal_Shape<T>& x,
                                 const Octagonal_Shape<T>& y,
                                 Rounding_Dir dir,
                                 Temp& tmp0,
                                 Temp& tmp1,
                                 Temp& tmp2);

/*! \brief
  Computes a directed Euclidean distance of selected bound tables.

  For equal dimensions, store a bound on the square root of the sum of
  squared coordinate differences of the strongly closed physical bound
  tables. Return true on successful numerical completion; this does not
  certify exactness. Different dimensions return false before changing r or
  caller-supplied workspaces. Two empty values have distance zero; exactly
  one empty value gives positive infinity, including in dimension zero.
  Count each physical signed normal once, retaining doubled unary bounds; do
  not add its coherent duplicate. Matching positive infinities contribute
  zero, an unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. Use three Checked_Number<To, Extended_Number_Policy> workspaces.
  Rounded closure tables need not be canonical or independent of
  representation history.

  \relates Octagonal_Shape
  @satisfies PPL-SPEC-001232
  @satisfies PPL-SPEC-001230

  \param r
  Receives the computed distance approximation.
  \param x
  The octagonal shape operand.
  \param y
  The octagonal shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  For equal dimensions, store a bound on the square root of the sum of
  squared coordinate differences of the strongly closed physical bound
  tables. Return true on successful numerical completion; this does not
  certify exactness. Different dimensions return false before changing r or
  caller-supplied workspaces. Two empty values have distance zero; exactly
  one empty value gives positive infinity, including in dimension zero.
  Count each physical signed normal once, retaining doubled unary bounds; do
  not add its coherent duplicate. Matching positive infinities contribute
  zero, an unmatched one positive infinity.
*/
template <typename To, typename T>
bool euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                               const Octagonal_Shape<T>& x,
                               const Octagonal_Shape<T>& y,
                               Rounding_Dir dir);

/*! \brief
  Computes a directed Euclidean distance of selected bound tables.

  For equal dimensions, store a bound on the square root of the sum of
  squared coordinate differences of the strongly closed physical bound
  tables. Return true on successful numerical completion; this does not
  certify exactness. Different dimensions return false before changing r or
  caller-supplied workspaces. Two empty values have distance zero; exactly
  one empty value gives positive infinity, including in dimension zero.
  Count each physical signed normal once, retaining doubled unary bounds; do
  not add its coherent duplicate. Matching positive infinities contribute
  zero, an unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. Use three Checked_Number<Temp, Extended_Number_Policy> workspaces.
  Rounded closure tables need not be canonical or independent of
  representation history.

  \relates Octagonal_Shape
  @satisfies PPL-SPEC-001232
  @satisfies PPL-SPEC-001230

  \param r
  Receives the computed distance approximation.
  \param x
  The octagonal shape operand.
  \param y
  The octagonal shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  For equal dimensions, store a bound on the square root of the sum of
  squared coordinate differences of the strongly closed physical bound
  tables. Return true on successful numerical completion; this does not
  certify exactness. Different dimensions return false before changing r or
  caller-supplied workspaces. Two empty values have distance zero; exactly
  one empty value gives positive infinity, including in dimension zero.
  Count each physical signed normal once, retaining doubled unary bounds; do
  not add its coherent duplicate. Matching positive infinities contribute
  zero, an unmatched one positive infinity.
*/
template <typename Temp, typename To, typename T>
bool euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                               const Octagonal_Shape<T>& x,
                               const Octagonal_Shape<T>& y,
                               Rounding_Dir dir);

/*! \brief
  Computes a directed Euclidean distance of selected bound tables.

  For equal dimensions, store a bound on the square root of the sum of
  squared coordinate differences of the strongly closed physical bound
  tables. Return true on successful numerical completion; this does not
  certify exactness. Different dimensions return false before changing r or
  caller-supplied workspaces. Two empty values have distance zero; exactly
  one empty value gives positive infinity, including in dimension zero.
  Count each physical signed normal once, retaining doubled unary bounds; do
  not add its coherent duplicate. Matching positive infinities contribute
  zero, an unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. The supplied workspaces must be pairwise distinct and disjoint
  from source-owned storage. r must also be disjoint from sources, but may
  overlap one workspace or its compatible raw storage. Rounded closure
  tables need not be canonical or independent of representation history.

  \relates Octagonal_Shape
  @satisfies PPL-SPEC-001232
  @satisfies PPL-SPEC-001230

  \param r
  Receives the computed distance approximation.
  \param x
  The octagonal shape operand.
  \param y
  The octagonal shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \param tmp0
  Scratch storage for intermediate arithmetic.
  \param tmp1
  Scratch storage for intermediate arithmetic.
  \param tmp2
  Scratch storage for intermediate arithmetic.
  \return
  For equal dimensions, store a bound on the square root of the sum of
  squared coordinate differences of the strongly closed physical bound
  tables. Return true on successful numerical completion; this does not
  certify exactness. Different dimensions return false before changing r or
  caller-supplied workspaces. Two empty values have distance zero; exactly
  one empty value gives positive infinity, including in dimension zero.
  Count each physical signed normal once, retaining doubled unary bounds; do
  not add its coherent duplicate. Matching positive infinities contribute
  zero, an unmatched one positive infinity.
*/
template <typename Temp, typename To, typename T>
bool euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                               const Octagonal_Shape<T>& x,
                               const Octagonal_Shape<T>& y,
                               Rounding_Dir dir,
                               Temp& tmp0,
                               Temp& tmp1,
                               Temp& tmp2);

/*! \brief
  Computes a directed maximum-coordinate distance of selected bound tables.

  For equal dimensions, store a bound on the largest absolute coordinate
  difference of the strongly closed physical bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Count each physical
  signed normal once, retaining doubled unary bounds; do not add its
  coherent duplicate. Matching positive infinities contribute zero, an
  unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. Use three Checked_Number<To, Extended_Number_Policy> workspaces.
  Rounded closure tables need not be canonical or independent of
  representation history.

  \relates Octagonal_Shape
  @satisfies PPL-SPEC-001233
  @satisfies PPL-SPEC-001230

  \param r
  Receives the computed distance approximation.
  \param x
  The octagonal shape operand.
  \param y
  The octagonal shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  For equal dimensions, store a bound on the largest absolute coordinate
  difference of the strongly closed physical bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Count each physical
  signed normal once, retaining doubled unary bounds; do not add its
  coherent duplicate. Matching positive infinities contribute zero, an
  unmatched one positive infinity.
*/
template <typename To, typename T>
bool l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                const Octagonal_Shape<T>& x,
                                const Octagonal_Shape<T>& y,
                                Rounding_Dir dir);

/*! \brief
  Computes a directed maximum-coordinate distance of selected bound tables.

  For equal dimensions, store a bound on the largest absolute coordinate
  difference of the strongly closed physical bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Count each physical
  signed normal once, retaining doubled unary bounds; do not add its
  coherent duplicate. Matching positive infinities contribute zero, an
  unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. Use three Checked_Number<Temp, Extended_Number_Policy> workspaces.
  Rounded closure tables need not be canonical or independent of
  representation history.

  \relates Octagonal_Shape
  @satisfies PPL-SPEC-001233
  @satisfies PPL-SPEC-001230

  \param r
  Receives the computed distance approximation.
  \param x
  The octagonal shape operand.
  \param y
  The octagonal shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  For equal dimensions, store a bound on the largest absolute coordinate
  difference of the strongly closed physical bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Count each physical
  signed normal once, retaining doubled unary bounds; do not add its
  coherent duplicate. Matching positive infinities contribute zero, an
  unmatched one positive infinity.
*/
template <typename Temp, typename To, typename T>
bool l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                const Octagonal_Shape<T>& x,
                                const Octagonal_Shape<T>& y,
                                Rounding_Dir dir);

/*! \brief
  Computes a directed maximum-coordinate distance of selected bound tables.

  For equal dimensions, store a bound on the largest absolute coordinate
  difference of the strongly closed physical bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Count each physical
  signed normal once, retaining doubled unary bounds; do not add its
  coherent duplicate. Matching positive infinities contribute zero, an
  unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. The supplied workspaces must be pairwise distinct and disjoint
  from source-owned storage. r must also be disjoint from sources, but may
  overlap one workspace or its compatible raw storage. Rounded closure
  tables need not be canonical or independent of representation history.

  \relates Octagonal_Shape
  @satisfies PPL-SPEC-001233
  @satisfies PPL-SPEC-001230

  \param r
  Receives the computed distance approximation.
  \param x
  The octagonal shape operand.
  \param y
  The octagonal shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \param tmp0
  Scratch storage for intermediate arithmetic.
  \param tmp1
  Scratch storage for intermediate arithmetic.
  \param tmp2
  Scratch storage for intermediate arithmetic.
  \return
  For equal dimensions, store a bound on the largest absolute coordinate
  difference of the strongly closed physical bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Count each physical
  signed normal once, retaining doubled unary bounds; do not add its
  coherent duplicate. Matching positive infinities contribute zero, an
  unmatched one positive infinity.
*/
template <typename Temp, typename To, typename T>
bool l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                const Octagonal_Shape<T>& x,
                                const Octagonal_Shape<T>& y,
                                Rounding_Dir dir,
                                Temp& tmp0,
                                Temp& tmp1,
                                Temp& tmp2);

// This class contains some helper functions that need to be friends of
// Linear_Expression.
/*!
  @satisfies PPL-SPEC-001151
  @satisfies PPL-SPEC-001167
*/
class Octagonal_Shape_Helper {
public:
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    Decodes a row into the signed indices of the stored octagonal matrix.

    Require a matching c_space_dim and initially zero count/index outputs.
    Accept at most two nonzero homogeneous coefficients with equal absolute
    values. Unary rows use complementary signed indices and a doubled
    constant; binary rows put the larger variable first to address the
    stored matrix half. False can leave partial outputs. Required
    coefficient negations and doubling must be representable.

    \return
    True for the admitted homogeneous syntax, false otherwise.

    \param c
    The live valid constraint whose public expression is inspected.

    \param c_space_dim
    The actual public dimension of c.

    \param c_num_vars
    Receives zero, one or two on success.

    \param c_first_var
    On nonconstant success, receives a signed matrix row index, not a
    Variable identifier.

    \param c_second_var
    On nonconstant success, receives the corresponding signed matrix column
    index.

    \param c_coeff
    Receives the first selected coefficient, including its sign; for a
    binary row the selected variable is the larger-index variable.

    \param c_term
    Receives the original constant for a constant or binary row, and twice
    that constant for a unary row.

    \relates Octagonal_Shape
  */
  #endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  static bool extract_octagonal_difference(const Constraint& c,
                                           dimension_type c_space_dim,
                                           dimension_type& c_num_vars,
                                           dimension_type& c_first_var,
                                           dimension_type& c_second_var,
                                           Coefficient& c_coeff,
                                           Coefficient& c_term);

  //! Identifies the signed matrix indices without scaling the row constant.
  static bool extract_octagonal_difference(const Constraint& c,
                                           dimension_type c_space_dim,
                                           dimension_type& c_num_vars,
                                           dimension_type& c_first_var,
                                           dimension_type& c_second_var,
                                           Coefficient& c_coeff);
};

} // namespace Parma_Polyhedra_Library

/*! \brief
  An octagonal shape.

  \ingroup PPL_CXX_interface
  The class template Octagonal_Shape<T> allows for the efficient
  representation of a restricted kind of <EM>topologically closed</EM>
  convex polyhedra called <EM>octagonal shapes</EM> (OSs, for short).
  The name comes from the fact that, in a vector space of dimension 2,
  bounded OSs are polygons with at most eight sides.
  The closed affine half-spaces that characterize the OS can be expressed
  by constraints of the form
  \f[
    ax_i + bx_j \leq k
  \f]
  where \f$a, b \in \{-1, 0, 1\}\f$ and \f$k\f$ is a rational number,
  which are called <EM>octagonal constraints</EM>.

  Based on the class template type parameter \p T, a family of extended
  numbers is built and used to approximate the inhomogeneous term of
  octagonal constraints. These extended numbers provide a representation
  for the value \f$+\infty\f$, as well as <EM>rounding-aware</EM>
  implementations for several arithmetic functions.
  The value of the type parameter \p T may be one of the following:
    - a bounded precision integer type (e.g., \c int32_t or \c int64_t);
    - a bounded precision floating point type (e.g., \c float or \c double);
    - an unbounded integer or rational type, as provided by GMP
      (i.e., \c mpz_class or \c mpq_class).

  The user interface for OSs is meant to be as similar as possible to
  the one developed for the polyhedron class C_Polyhedron.

  The OS domain <EM>optimally supports</EM>:
    - tautological and inconsistent constraints and congruences;
    - octagonal constraints;
    - non-proper congruences (i.e., equalities) that are expressible
      as octagonal constraints.

  Depending on the method, using a constraint or congruence that is not
  optimally supported by the domain will either raise an exception or
  result in a (possibly non-optimal) upward approximation.

  A constraint is octagonal if it has the form
    \f[
      \pm a_i x_i \pm a_j x_j \relsym b
    \f]
  where \f$\mathord{\relsym} \in \{ \leq, =, \geq \}\f$ and
  \f$a_i\f$, \f$a_j\f$, \f$b\f$ are integer coefficients such that
  \f$a_i = 0\f$, or \f$a_j = 0\f$, or \f$a_i = a_j\f$.
  The user is warned that the above octagonal Constraint object
  will be mapped into a \e correct and \e optimal approximation that,
  depending on the expressive power of the chosen template argument \p T,
  may loose some precision.
  Also note that strict constraints are not octagonal.

  For instance, a Constraint object encoding \f$3x + 3y \leq 1\f$ will be
  approximated by:
    - \f$x + y \leq 1\f$,
      if \p T is a (bounded or unbounded) integer type;
    - \f$x + y \leq \frac{1}{3}\f$,
      if \p T is the unbounded rational type \c mpq_class;
    - \f$x + y \leq k\f$, where \f$k > \frac{1}{3}\f$,
      if \p T is a floating point type (having no exact representation
      for \f$\frac{1}{3}\f$).

  On the other hand, depending from the context, a Constraint object
  encoding \f$3x - y \leq 1\f$ will be either upward approximated
  (e.g., by safely ignoring it) or it will cause an exception.

  In the following examples it is assumed that the type argument \p T
  is one of the possible instances listed above and that variables
  \c x, \c y and \c z are defined (where they are used) as follows:
  \code
    Variable x(0);
    Variable y(1);
    Variable z(2);
  \endcode

  \par Example 1
  The following code builds an OS corresponding to a cube in \f$\Rset^3\f$,
  given as a system of constraints:
  \code
    Constraint_System cs;
    cs.insert(x >= 0);
    cs.insert(x <= 3);
    cs.insert(y >= 0);
    cs.insert(y <= 3);
    cs.insert(z >= 0);
    cs.insert(z <= 3);
    Octagonal_Shape<T> oct(cs);
  \endcode
  In contrast, the following code will raise an exception,
  since constraints 7, 8, and 9 are not octagonal:
  \code
    Constraint_System cs;
    cs.insert(x >= 0);
    cs.insert(x <= 3);
    cs.insert(y >= 0);
    cs.insert(y <= 3);
    cs.insert(z >= 0);
    cs.insert(z <= 3);
    cs.insert(x - 3*y <= 5);    // (7)
    cs.insert(x - y + z <= 5);  // (8)
    cs.insert(x + y + z <= 5);  // (9)
    Octagonal_Shape<T> oct(cs);
  \endcode
  @satisfies PPL-SPEC-001146
*/
template <typename T>
class Parma_Polyhedra_Library::Octagonal_Shape {
private:
  /*! \brief
    The (extended) numeric type of the inhomogeneous term of
    the inequalities defining an OS.
  */
#ifndef NDEBUG
  typedef Checked_Number<T, Debug_WRD_Extended_Number_Policy> N;
#else
  typedef Checked_Number<T, WRD_Extended_Number_Policy> N;
#endif

public:

  /*! \brief
    The numeric base type upon which OSs are built.
    @satisfies PPL-SPEC-001146
  */
  typedef T coefficient_type_base;

  /*! \brief
    The (extended) numeric type of the inhomogeneous term of the
    inequalities defining an OS.
  */
  //! @satisfies PPL-SPEC-001146
  typedef N coefficient_type;

  //! Returns the maximum space dimension that an OS can handle.
  /*!
    \return
    The maximum space dimension that an OS can handle.
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns false indicating that this domain cannot recycle constraints

    \return
    False indicating that this domain cannot recycle constraints
  */
  static bool can_recycle_constraint_systems();

  /*! \brief
    Returns false indicating that this domain cannot recycle congruences

    \return
    False indicating that this domain cannot recycle congruences
  */
  static bool can_recycle_congruence_systems();

  //! \name Constructors, Assignment, Swap and Destructor
  //@{

  /*! \brief
    Builds an universe or empty OS of the specified space dimension.

    \param num_dimensions
    The number of dimensions of the vector space enclosing the OS;

    \param kind
    Specifies whether the universe or the empty OS has to be built.

    \exception std::length_error
    Thrown if \p num_dimensions exceeds the maximum allowed space dimension.
  */
  explicit Octagonal_Shape(dimension_type num_dimensions = 0,
                           Degenerate_Element kind = UNIVERSE);

  /*! \brief
    Ordinary copy constructor.

    The complexity argument is ignored.

    \param y
    The source value used to initialize this object.
    \param complexity
    The requested complexity bound for the conversion.
  */
  Octagonal_Shape(const Octagonal_Shape& y,
                  Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a conservative, upward approximation of \p y.

    The complexity argument is ignored.

    \exception std::length_error
    Thrown if the space dimension of \p y exceeds the maximum
    allowed space dimension.

    \param y
    The source value used to initialize this object.
    \param complexity
    The requested complexity bound for the conversion.
  */
  template <typename U>
  explicit Octagonal_Shape(const Octagonal_Shape<U>& y,
                           Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds an OS from the system of constraints \p cs.

    The OS inherits the space dimension of \p cs.

    \param cs
    A system of octagonal constraints.

    \exception std::length_error
    Thrown if the space dimension of \p cs exceeds the maximum
    allowed space dimension.

    \exception std::invalid_argument
    Thrown if \p cs contains a constraint which is not optimally supported
    by the Octagonal shape domain.
  */
  explicit Octagonal_Shape(const Constraint_System& cs);

  /*! \brief
    Builds an OS from a system of congruences.

    The OS inherits the space dimension of \p cgs

    \param cgs
    A system of congruences.

    \exception std::length_error
    Thrown if the space dimension of \p cgs exceeds the maximum
    allowed space dimension.

    \exception std::invalid_argument
    Thrown if \p cgs contains a congruence which is not optimally supported
    by the Octagonal shape domain.
  */
  explicit Octagonal_Shape(const Congruence_System& cgs);

  /*! \brief
    Builds an OS from the system of generators \p gs.

    Builds the smallest OS containing the polyhedron defined by \p gs.
    The OS inherits the space dimension of \p gs.

    The result is topologically closed, so closure points can determine
    included boundary points. For each supported unary or binary normal,
    points and closure points determine its finite upper bound; a ray with
    a positive scalar product or a line with a nonzero scalar product
    makes that bound unbounded. The result can lose relationships that
    are not expressible in the OS domain. Bounds are rounded outwards
    when the coefficient type cannot represent them exactly.

    \exception std::length_error
    Thrown if the space dimension of \p gs exceeds the maximum
    allowed space dimension.

    \exception std::invalid_argument
    Thrown if the system of generators is not empty but has no points.

    \param gs
    The source generator system used to construct the object.
  */
  explicit Octagonal_Shape(const Generator_System& gs);

  /*! \brief
    Builds an OS from the polyhedron \p ph.

    Builds an OS containing \p ph using algorithms whose complexity
    does not exceed the one specified by \p complexity.  If
    \p complexity is \p ANY_COMPLEXITY, then the OS built is the
    smallest one containing \p ph.

    \exception std::length_error
    Thrown if the space dimension of \p ph exceeds the maximum
    allowed space dimension.

    \param ph
    The source polyhedron used to construct the object.
    \param complexity
    The requested complexity bound for the conversion.
  */
  explicit Octagonal_Shape(const Polyhedron& ph,
                           Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds an OS out of a box.

    The OS inherits the space dimension of the box.
    The built OS is the most precise OS that includes the box.

    \param box
    The box representing the OS to be built.

    \param complexity
    This argument is ignored as the algorithm used has
    polynomial complexity.

    \exception std::length_error
    Thrown if the space dimension of \p box exceeds the maximum
    allowed space dimension.
  */
  template <typename Interval>
  explicit Octagonal_Shape(const Box<Interval>& box,
                           Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds an OS that approximates a grid.

    The OS inherits the space dimension of the grid.
    The built OS is the most precise OS that includes the grid.

    \param grid
    The grid used to build the OS.

    \param complexity
    This argument is ignored as the algorithm used has
    polynomial complexity.

    \exception std::length_error
    Thrown if the space dimension of \p grid exceeds the maximum
    allowed space dimension.
  */
  explicit Octagonal_Shape(const Grid& grid,
                           Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds an OS from a BD shape.

    The OS inherits the space dimension of the BD shape.
    The built OS is the most precise OS that includes the BD shape.

    \param bd
    The BD shape used to build the OS.

    \param complexity
    This argument is ignored as the algorithm used has
    polynomial complexity.

    \exception std::length_error
    Thrown if the space dimension of \p bd exceeds the maximum
    allowed space dimension.
  */
  template <typename U>
  explicit Octagonal_Shape(const BD_Shape<U>& bd,
                           Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    The assignment operator.
    (\p *this and \p y can be dimension-incompatible.)

    \param y
    The octagonal shape operand.
    \return
    A reference to \p *this after the update.
  */
  Octagonal_Shape& operator=(const Octagonal_Shape& y);

  /*! \brief
    Swaps \p *this with octagon \p y.
    (\p *this and \p y can be dimension-incompatible.)

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Octagonal_Shape& y);

  //! Destructor.
  ~Octagonal_Shape();

  //@} Constructors, Assignment, Swap and Destructor

  //! \name Member Functions that Do Not Modify the Octagonal_Shape
  //@{

  //! Returns the dimension of the vector space enclosing \p *this.
  /*!
    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Returns \f$0\f$, if \p *this is empty; otherwise, returns the
    \ref Affine_Independence_and_Affine_Dimension "affine dimension"
    of \p *this.

    \return
    \f$0\f$, if \p *this is empty; otherwise, returns the \ref
    Affine_Independence_and_Affine_Dimension "affine dimension" of \p *this.
  */
  dimension_type affine_dimension() const;

  /*! \brief
    Returns an independently owned defining system of octagonal constraints.

    Preserves ambient dimension and the exact mathematical values of stored
    finite bounds. Emits doubled unary coefficients when needed, so
    fractional coordinates remain possible under integer storage. Opposing
    inverse bounds may be combined into one equality. The returned rows
    survive later source mutation or destruction.

    \return
    An independently owned defining system of octagonal constraints.
  */
  Constraint_System constraints() const;

  /*! \brief
    Returns a minimized system of constraints defining \p *this.

    When arithmetic can round, including integer halving, exact graph
    traversal may be needed. Its worst-case complexity is \f$O(n^4)\f$
    time, with \f$O(n)\f$ rational temporary storage and \f$O(n^2)\f$
    bits for entry selection. A native integer certificate may additionally
    use \f$O(n^2)\f$ temporary integer storage. Here \f$n\f$ is the
    space dimension.

    \return
    A minimized system of constraints defining \p *this.
  */
  Constraint_System minimized_constraints() const;

  //! Returns a system of (equality) congruences satisfied by \p *this.
  /*!
    \return
    A system of (equality) congruences satisfied by \p *this.
  */
  Congruence_System congruences() const;

  /*! \brief
    Returns a minimal system of (equality) congruences
    satisfied by \p *this with the same affine dimension as \p *this.

    \return
    A minimal system of (equality) congruences satisfied by \p *this with
    the same affine dimension as \p *this.
  */
  Congruence_System minimized_congruences() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this contains \p y.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    \param y
    The octagonal shape operand.
    \return
    \c true if this represented set includes the other operand; \c false
    otherwise.
  */
  bool contains(const Octagonal_Shape& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this strictly contains \p
    y.

    This is proper set inclusion: every point of \p y belongs to \p *this,
    and some point of \p *this does not belong to \p y. Equal sets never
    strictly contain one another. A nonempty set strictly contains the empty
    set, also in the zero-dimensional space.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    \param y
    The octagonal shape operand.
    \return
    \c true if this represented set properly includes the other operand; \c
    false otherwise.
  @satisfies PPL-SPEC-001156
  */
  bool strictly_contains(const Octagonal_Shape& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this and \p y are disjoint.

    \exception std::invalid_argument
    Thrown if \p x and \p y are topology-incompatible or
    dimension-incompatible.
  */
  bool is_disjoint_from(const Octagonal_Shape& y) const;

  /*! \brief
    Returns the relations holding between \p *this and the constraint \p c.

    \exception std::invalid_argument
    Thrown if \p *this and constraint \p c are dimension-incompatible.

    \param c
    The constraint operand.
    \return
    The relations holding between \p *this and the constraint \p c.
  */
  Poly_Con_Relation relation_with(const Constraint& c) const;

  /*! \brief
    Returns the relations holding between \p *this and the congruence \p cg.

    \exception std::invalid_argument
    Thrown if \p *this and \p cg are dimension-incompatible.

    \param cg
    The congruence operand.
    \return
    The relations holding between \p *this and the congruence \p cg.
  */
  Poly_Con_Relation relation_with(const Congruence& cg) const;

  /*! \brief
    Returns the relations holding between \p *this and the generator \p g.

    \exception std::invalid_argument
    Thrown if \p *this and generator \p g are dimension-incompatible.

    \param g
    The generator operand.
    \return
    The relations holding between \p *this and the generator \p g.
  */
  Poly_Gen_Relation relation_with(const Generator& g) const;

  //! Returns <CODE>true</CODE> if and only if \p *this is an empty OS.
  /*!
    \return
    <CODE>true</CODE> if and only if \p *this is an empty OS.
  */
  bool is_empty() const;

  //! Returns <CODE>true</CODE> if and only if \p *this is a universe OS.
  /*!
    \return
    <CODE>true</CODE> if and only if \p *this is a universe OS.
  */
  bool is_universe() const;

  //! Returns <CODE>true</CODE> if and only if \p *this is discrete.
  /*!
    \return
    <CODE>true</CODE> if and only if \p *this is discrete.
  */
  bool is_discrete() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this
    is a bounded OS.

    \exception std::bad_alloc
    Thrown if temporary graph workspace cannot be allocated when finite
    unary bounds do not settle boundedness.

    @satisfies PPL-SPEC-001155

    \return
    <CODE>true</CODE> if and only if \p *this is a bounded OS.
  */
  bool is_bounded() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this
    is a topologically closed subset of the vector space.

    \return
    <CODE>true</CODE> if and only if \p *this is a topologically closed
    subset of the vector space.
  */
  bool is_topologically_closed() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this
    contains (at least) an integer point.

    \return
    \c true if a finite integer belongs to the represented set; \c false
    otherwise.
  */
  bool contains_integer_point() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p var is constrained in
    \p *this.

    \exception std::invalid_argument
    Thrown if \p var is not a space dimension of \p *this.

    \param var
    The variable whose coefficient or dimension is selected.
    \return
    <CODE>true</CODE> if and only if \p var is constrained in \p *this.
  */
  bool constrains(Variable var) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p expr is
    bounded from above in \p *this.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    \param expr
    The linear expression operand.
    \return
    <CODE>true</CODE> if and only if \p expr is bounded from above in \p
    *this.
  */
  bool bounds_from_above(const Linear_Expression& expr) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p expr is
    bounded from below in \p *this.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    \param expr
    The linear expression operand.
    \return
    <CODE>true</CODE> if and only if \p expr is bounded from below in \p
    *this.
  */
  bool bounds_from_below(const Linear_Expression& expr) const;

  /*! \brief
    Attempts to compute the supremum of \p expr in \p *this.
    Returns <CODE>true</CODE> when \p *this is not empty and a finite
    upper bound is obtained, subject to the approximation guarantees below.

    \param expr
    The linear expression to be maximized subject to \p *this;

    \param sup_n
    The numerator of the computed upper bound on the supremum;

    \param sup_d
    The denominator of the computed upper bound on the supremum;

    \param maximum
    <CODE>true</CODE> if and only if the actual supremum is also the maximum
    value; this does not certify that an approximate bound is attained.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty, \p expr is not bounded from above,
    or overflow during closure prevents boundedness from being detected,
    <CODE>false</CODE> is returned and \p sup_n, \p sup_d
    and \p maximum are left untouched.

    This overload evaluates octagonal expressions using the computed strong
    closure. The result is exact with unbounded exact rational arithmetic.
    Floating-point and bounded arithmetic can round or overflow; integral
    strong closure can also round when halving odd bounds. The returned
    value may then be an upper approximation of the supremum, and
    overflow may prevent boundedness from being detected. The \p maximum
    flag refers to attainment of the actual supremum, not necessarily of
    its approximation. When successful, the overload returning a witness
    computes its value and witness using exact optimization of the
    represented constraint system.

    \return
    Attempts to compute the supremum of \p expr in \p *this. Returns
    <CODE>true</CODE> when \p *this is not empty and a finite upper bound is
    obtained, subject to the approximation guarantees below.
  */
  bool maximize(const Linear_Expression& expr,
                Coefficient& sup_n, Coefficient& sup_d, bool& maximum) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is not empty
    and \p expr is bounded from above in \p *this, in which case
    the supremum value and a point where \p expr reaches it are computed.

    \param expr
    The linear expression to be maximized subject to \p *this;

    \param sup_n
    The numerator of the supremum value;

    \param sup_d
    The denominator of the supremum value;

    \param maximum
    <CODE>true</CODE> if and only if the supremum is also the maximum value;

    \param g
    When maximization succeeds, will be assigned the point or
    closure point where \p expr reaches its supremum value.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty or \p expr is not bounded from above,
    <CODE>false</CODE> is returned and \p sup_n, \p sup_d, \p maximum
    and \p g are left untouched.

    \return
    <CODE>true</CODE> if and only if \p *this is not empty and \p expr is
    bounded from above in \p *this, in which case the supremum value and a
    point where \p expr reaches it are computed.
  */
  bool maximize(const Linear_Expression& expr,
                Coefficient& sup_n, Coefficient& sup_d, bool& maximum,
                Generator& g) const;

  /*! \brief
    Attempts to compute the infimum of \p expr in \p *this.
    Returns <CODE>true</CODE> when \p *this is not empty and a finite
    lower bound is obtained, subject to the approximation guarantees below.

    \param expr
    The linear expression to be minimized subject to \p *this;

    \param inf_n
    The numerator of the computed lower bound on the infimum;

    \param inf_d
    The denominator of the computed lower bound on the infimum;

    \param minimum
    <CODE>true</CODE> if and only if the actual infimum is also the minimum
    value; this does not certify that an approximate bound is attained.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty, \p expr is not bounded from below,
    or overflow during closure prevents boundedness from being detected,
    <CODE>false</CODE> is returned and \p inf_n, \p inf_d
    and \p minimum are left untouched.

    This overload evaluates octagonal expressions using the computed strong
    closure. The result is exact with unbounded exact rational arithmetic.
    Floating-point and bounded arithmetic can round or overflow; integral
    strong closure can also round when halving odd bounds. The returned
    value may then be a lower approximation of the infimum, and
    overflow may prevent boundedness from being detected. The \p minimum
    flag refers to attainment of the actual infimum, not necessarily of
    its approximation. When successful, the overload returning a witness
    computes its value and witness using exact optimization of the
    represented constraint system.

    \return
    Attempts to compute the infimum of \p expr in \p *this. Returns
    <CODE>true</CODE> when \p *this is not empty and a finite lower bound is
    obtained, subject to the approximation guarantees below.
  */
  bool minimize(const Linear_Expression& expr,
                Coefficient& inf_n, Coefficient& inf_d, bool& minimum) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is not empty
    and \p expr is bounded from below in \p *this, in which case
    the infimum value and a point where \p expr reaches it are computed.

    \param expr
    The linear expression to be minimized subject to \p *this;

    \param inf_n
    The numerator of the infimum value;

    \param inf_d
    The denominator of the infimum value;

    \param minimum
    <CODE>true</CODE> if and only if the infimum is also the minimum value;

    \param g
    When minimization succeeds, will be assigned a point or
    closure point where \p expr reaches its infimum value.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty or \p expr is not bounded from below,
    <CODE>false</CODE> is returned and \p inf_n, \p inf_d, \p minimum
    and \p g are left untouched.

    \return
    <CODE>true</CODE> if and only if \p *this is not empty and \p expr is
    bounded from below in \p *this, in which case the infimum value and a
    point where \p expr reaches it are computed.
  */
  bool minimize(const Linear_Expression& expr,
                Coefficient& inf_n, Coefficient& inf_d, bool& minimum,
                Generator& g) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if there exist a
    unique value \p val such that \p *this
    saturates the equality <CODE>expr = val</CODE>.

    \param expr
    The linear expression for which the frequency is needed;

    \param freq_n
    If <CODE>true</CODE> is returned, the value is set to \f$0\f$;
    Present for interface compatibility with class Grid, where
    the \ref Grid_Frequency "frequency" can have a non-zero value;

    \param freq_d
    If <CODE>true</CODE> is returned, the value is set to \f$1\f$;

    \param val_n
    The numerator of \p val;

    \param val_d
    The denominator of \p val;

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If <CODE>false</CODE> is returned, then \p freq_n, \p freq_d,
    \p val_n and \p val_d are left untouched.

    \return
    <CODE>true</CODE> if and only if there exist a unique value \p val such
    that \p *this saturates the equality <CODE>expr = val</CODE>.
  */
  bool frequency(const Linear_Expression& expr,
                 Coefficient& freq_n, Coefficient& freq_d,
                 Coefficient& val_n, Coefficient& val_d) const;

  /*! \brief Checks whether the stored octagonal representation is valid.
      @satisfies PPL-SPEC-001229

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

  //@} Member Functions that Do Not Modify the Octagonal_Shape

  //! \name Space-Dimension Preserving Member Functions that May Modify the Octagonal_Shape
  //@{

  /*! \brief
    Adds a copy of constraint \p c to the system of constraints
    defining \p *this.

    \param c
    The constraint to be added.

    \exception std::invalid_argument
    Thrown if \p *this and constraint \p c are dimension-incompatible,
    or \p c is not optimally supported by the OS domain.
  */
  void add_constraint(const Constraint& c);

  /*! \brief
    Adds the constraints in \p cs to the system of constraints
    defining \p *this.

    \param  cs
    The constraints that will be added.

    \exception std::invalid_argument
    Thrown if \p *this and \p cs are dimension-incompatible,
    or \p cs contains a constraint which is not optimally supported
    by the OS domain.
  */
  void add_constraints(const Constraint_System& cs);

  /*! \brief
    Adds the constraints in \p cs to the system of constraints
    of \p *this.

    \param cs
    The constraint system to be added to \p *this.  The constraints in
    \p cs may be recycled.

    \exception std::invalid_argument
    Thrown if \p *this and \p cs are dimension-incompatible,
    or \p cs contains a constraint which is not optimally supported
    by the OS domain.

    \warning
    The only assumption that can be made on \p cs upon successful or
    exceptional return is that it can be safely destroyed.
  */
  void add_recycled_constraints(Constraint_System& cs);

  /*! \brief
    Adds to \p *this a constraint equivalent to the congruence \p cg.

    \param cg
    The congruence to be added.

    \exception std::invalid_argument
    Thrown if \p *this and congruence \p cg are dimension-incompatible,
    or \p cg is not optimally supported by the OS domain.
  */
  void add_congruence(const Congruence& cg);

  /*! \brief
    Adds to \p *this constraints equivalent to the congruences in \p cgs.

    \param cgs
    The congruences to be added.

    \exception std::invalid_argument
    Thrown if \p *this and \p cgs are dimension-incompatible,
    or \p cgs contains a congruence which is not optimally supported
    by the OS domain.
  */
  void add_congruences(const Congruence_System& cgs);

  /*! \brief
    Adds to \p *this constraints equivalent to the congruences in \p cgs.

    \param cgs
    The congruence system to be added to \p *this.  The congruences in
    \p cgs may be recycled.

    \exception std::invalid_argument
    Thrown if \p *this and \p cgs are dimension-incompatible,
    or \p cgs contains a congruence which is not optimally supported
    by the OS domain.

    \warning
    The only assumption that can be made on \p cgs upon successful or
    exceptional return is that it can be safely destroyed.
  */
  void add_recycled_congruences(Congruence_System& cgs);

  /*! \brief
    Uses a copy of constraint \p c to refine the system of octagonal
    constraints defining \p *this.

    \param c
    The constraint. If it is not octagonal, it will be ignored.
    A nonconstant strict constraint is relaxed to its non-strict counterpart.
    An inconsistent constant constraint makes \p *this empty.

    \exception std::invalid_argument
    Thrown if \p *this and constraint \p c are dimension-incompatible.
  */
  void refine_with_constraint(const Constraint& c);

  /*! \brief
    Uses a copy of congruence \p cg to refine the system of
    octagonal constraints  of \p *this.

    \param cg
    The congruence. Octagonal equalities refine \p *this.
    Inconsistent proper congruences make \p *this empty; other proper
    congruences and unsupported equalities are ignored.

    \exception std::invalid_argument
    Thrown if \p *this and congruence \p cg are dimension-incompatible.
  */
  void refine_with_congruence(const Congruence& cg);

  /*! \brief
    Uses a copy of the constraints in \p cs to refine the system of
    octagonal constraints defining \p *this.

    \param  cs
    The constraint system to be used. Constraints that are not octagonal
    are ignored. Nonconstant strict constraints are relaxed to their
    non-strict counterparts; inconsistent constant constraints make
    \p *this empty.

    \exception std::invalid_argument
    Thrown if \p *this and \p cs are dimension-incompatible.
  */
  void refine_with_constraints(const Constraint_System& cs);

  /*! \brief
    Uses a copy of the congruences in \p cgs to refine the system of
    octagonal constraints defining \p *this.

    \param  cgs
    The congruence system to be used. Congruences that are not octagonal
    equalities are ignored, except that inconsistent proper congruences
    make \p *this empty.

    \exception std::invalid_argument
    Thrown if \p *this and \p cgs are dimension-incompatible.
  */
  void refine_with_congruences(const Congruence_System& cgs);

  /*! \brief
    Refines the system of octagonal constraints defining \p *this using
    the constraint expressed by \p left \f$\leq\f$ \p right.

    \param left
    The linear form on intervals with floating point boundaries that
    is at the left of the comparison operator. All of its coefficients
    MUST be bounded.

    \param right
    The linear form on intervals with floating point boundaries that
    is at the right of the comparison operator. All of its coefficients
    MUST be bounded.

    \exception std::invalid_argument
    Thrown if \p left (or \p right) is dimension-incompatible with \p *this.

    This function is used in abstract interpretation to model a filter
    that is generated by a comparison of two expressions that are correctly
    approximated by \p left and \p right respectively.
  @satisfies PPL-SPEC-001237 */
  template <typename Interval_Info>
  void refine_with_linear_form_inequality(
                   const Linear_Form< Interval<T, Interval_Info> >& left,
                   const Linear_Form< Interval<T, Interval_Info> >& right);

  /*! \brief
    Refines the system of octagonal constraints defining \p *this using
    the constraint expressed by \p left \f$\relsym\f$ \p right, where
    \f$\relsym\f$ is the relation symbol specified by \p relsym.

    \param left
    The linear form on intervals with floating point boundaries that
    is at the left of the comparison operator. All of its coefficients
    MUST be bounded.

    \param right
    The linear form on intervals with floating point boundaries that
    is at the right of the comparison operator. All of its coefficients
    MUST be bounded.

    \param relsym
    The relation symbol.

    \exception std::invalid_argument
    Thrown if \p left (or \p right) is dimension-incompatible with \p *this.

    \exception std::runtime_error
    Thrown if \p relsym is not a valid relation symbol.

    This function is used in abstract interpretation to model a filter
    that is generated by a comparison of two expressions that are correctly
    approximated by \p left and \p right respectively.
  @satisfies PPL-SPEC-001238 */
  template <typename Interval_Info>
  void generalized_refine_with_linear_form_inequality(
                   const Linear_Form< Interval<T, Interval_Info> >& left,
                   const Linear_Form< Interval<T, Interval_Info> >& right,
                   Relation_Symbol relsym);

  /*! \brief
    Computes the \ref Cylindrification "cylindrification" of \p *this with
    respect to space dimension \p var, assigning the result to \p *this.

    \param var
    The space dimension that will be unconstrained.

    \exception std::invalid_argument
    Thrown if \p var is not a space dimension of \p *this.
  @satisfies PPL-SPEC-001205 */
  void unconstrain(Variable var);

  /*! \brief
    Computes the \ref Cylindrification "cylindrification" of \p *this with
    respect to the set of space dimensions \p vars,
    assigning the result to \p *this.

    \param vars
    The set of space dimension that will be unconstrained.

    \exception std::invalid_argument
    Thrown if \p *this is dimension-incompatible with one of the
    Variable objects contained in \p vars.
  @satisfies PPL-SPEC-001205 */
  void unconstrain(const Variables_Set& vars);

  /*! \brief
    Assigns to \p *this the intersection of \p *this and \p y.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    \param y
    The octagonal shape operand.
  */
  void intersection_assign(const Octagonal_Shape& y);

  /*! \brief
    Assigns to \p *this an OS containing the union of \p *this
    and \p y. With exact arithmetic, this is the smallest such OS.
    Rounded computations may produce a less precise upper bound.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    \param y
    The octagonal shape operand.
  */
  void upper_bound_assign(const Octagonal_Shape& y);

  /*! \brief
    Attempts to assign to \p *this the set-theoretic union of \p *this
    and \p y. Returns <CODE>true</CODE> only when that union is represented
    exactly. Otherwise, returns <CODE>false</CODE> and leaves the represented
    set unchanged. Closure and reduction may update internal representations
    of either argument.

    With \c mpq_class coefficients, returns <CODE>true</CODE>
    if and only if the union is an OS. With other supported coefficients,
    rounded computations may prevent an exactness certificate, even when
    the union is an OS. A <CODE>false</CODE> result is then inconclusive.

    This includes rounding of halving operations with \c mpz_class.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    Implementation is based on Theorem 6.3 of \ref BHZ09b "[BHZ09b]".

    \param y
    The octagonal shape operand.
    \return
    Attempts to assign to \p *this the set-theoretic union of \p *this and
    \p y. Returns <CODE>true</CODE> only when that union is represented
    exactly. Otherwise, returns <CODE>false</CODE> and leaves the
    represented set unchanged. Closure and reduction may update internal
    representations of either argument.
  */
  [[nodiscard("check whether the requested update succeeded")]]
  bool upper_bound_assign_if_exact(const Octagonal_Shape& y);

  /*! \brief
    If the \e integer upper bound of \p *this and \p y is exact,
    it is assigned to \p *this and <CODE>true</CODE> is returned;
    otherwise <CODE>false</CODE> is returned.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    \note
    This operator is only available when the class template parameter
    \c T is bound to an integer data type.

    \note
    The integer upper bound of two rational OS is the smallest
    rational OS containing all the integral points in the two arguments.
    In general, the result is \e not an upper bound for the two input
    arguments, as it may cut away non-integral portions of the two
    rational shapes.

    Implementation is based on Theorem 6.8 of \ref BHZ09b "[BHZ09b]".

    \param y
    The octagonal shape operand.
    \return
    If the \e integer upper bound of \p *this and \p y is exact, it is
    assigned to \p *this and <CODE>true</CODE> is returned; otherwise
    <CODE>false</CODE> is returned.
  */
  [[nodiscard("check whether the requested update succeeded")]]
  bool integer_upper_bound_assign_if_exact(const Octagonal_Shape& y);

  /*! \brief
    Assigns to \p *this the smallest octagon containing
    the set difference of \p *this and \p y.

    The result is a closed convex abstraction of the concrete difference.
    In particular, it may contain boundary points removed by subtraction,
    and convexity may fill a gap between surviving parts. For example,
    subtracting the equality \f$A+B=0\f$ from
    \f$0\leq A+B\leq 2\f$ leaves the same closed octagon.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    \param y
    The octagonal shape operand.
  */
  void difference_assign(const Octagonal_Shape& y);

  /*! \brief
    Assigns to \p *this a \ref Meet_Preserving_Simplification
    "meet-preserving simplification" of \p *this with respect to \p y.
    If \c false is returned, then the intersection is empty.

    When arithmetic can round, including integer halving, exact graph
    traversal may be needed. Its worst-case complexity is \f$O(n^4)\f$
    time, with \f$O(n)\f$ rational temporary storage and \f$O(n^2)\f$
    bits for entry selection. A native integer certificate may additionally
    use \f$O(n^2)\f$ temporary integer storage. Here \f$n\f$ is the
    space dimension.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are topology-incompatible or
    dimension-incompatible.

    \param y
    The octagonal shape operand.
    \return
    Assigns to \p *this a \ref Meet_Preserving_Simplification
    "meet-preserving simplification" of \p *this with respect to \p y. If \c
    false is returned, then the intersection is empty.
  */
  bool simplify_using_context_assign(const Octagonal_Shape& y);

  /*! \brief
    Assigns to \p *this the \ref affine_relation "affine image"
    of \p *this under the function mapping variable \p var into the
    affine expression specified by \p expr and \p denominator.

    \param var
    The variable to which the affine expression is assigned.

    \param expr
    The numerator of the affine expression.

    \param denominator
    The denominator of the affine expression.

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this
    are dimension-incompatible or if \p var is not a dimension of \p *this.
  @satisfies PPL-SPEC-001206 */
  void affine_image(Variable var,
                    const Linear_Expression& expr,
                    Coefficient_traits::const_reference  denominator
                    = Coefficient_one());

  /*! \brief
    Assigns to \p *this the \ref affine_form_relation "affine form image"
    of \p *this under the function mapping variable \p var into the
    affine expression(s) specified by \p lf.

    \param var
    The variable to which the affine expression is assigned.

    \param lf
    The linear form on intervals with floating point boundaries that
    defines the affine expression(s). ALL of its coefficients MUST be bounded.

    \exception std::invalid_argument
    Thrown if \p lf and \p *this are dimension-incompatible or if \p var
    is not a dimension of \p *this.

    This function is used in abstract interpretation to model an assignment
    of a value that is correctly overapproximated by \p lf to the
    floating point variable represented by \p var.

    \p T must be a supported floating point type; this requirement is
    checked when the method is instantiated. The coefficients and
    inhomogeneous term of \p lf must be bounded intervals. The result
    overapproximates the affine form image using octagonal constraints and
    outward-rounded arithmetic. It need not be the smallest such octagon:
    interval coefficients and expressions outside the octagonal domain
    can cause loss of precision. Other coordinates retain their old
    values. An empty shape remains empty, after dimension checks.
  @satisfies PPL-SPEC-001236 */
  template <typename Interval_Info>
  void affine_form_image(Variable var,
                        const Linear_Form< Interval<T, Interval_Info> >& lf);

  /*! \brief
    Assigns to \p *this the \ref affine_relation "affine preimage"
    of \p *this under the function mapping variable \p var into the
    affine expression specified by \p expr and \p denominator.

    \param var
    The variable to which the affine expression is substituted.

    \param expr
    The numerator of the affine expression.

    \param denominator
    The denominator of the affine expression.

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this
    are dimension-incompatible or if \p var is not a dimension of \p *this.
  @satisfies PPL-SPEC-001207 */
  void affine_preimage(Variable var,
                       const Linear_Expression& expr,
                       Coefficient_traits::const_reference denominator
                       = Coefficient_one());

  /*! \brief
    Assigns to \p *this the image of \p *this with respect to the
    \ref Generalized_Affine_Relations "generalized affine transfer function"
    \f$\mathrm{var}' \relsym \frac{\mathrm{expr}}{\mathrm{denominator}}\f$,
    where \f$\mathord{\relsym}\f$ is the relation symbol encoded
    by \p relsym.

    \param var
    The left hand side variable of the generalized affine transfer function.

    \param relsym
    The relation symbol.

    \param expr
    The numerator of the right hand side affine expression.

    \param denominator
    The denominator of the right hand side affine expression.

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this
    are dimension-incompatible or if \p var is not a dimension of \p *this
    or if \p relsym is a strict relation symbol.
  @satisfies PPL-SPEC-001208 */
  void generalized_affine_image(Variable var,
                                Relation_Symbol relsym,
                                const Linear_Expression& expr,
                                Coefficient_traits::const_reference denominator
                                = Coefficient_one());

  /*! \brief
    Assigns to \p *this the image of \p *this with respect to the
    \ref Generalized_Affine_Relations "generalized affine transfer function"
    \f$\mathrm{lhs}' \relsym \mathrm{rhs}\f$, where
    \f$\mathord{\relsym}\f$ is the relation symbol encoded by \p relsym.

    If the homogeneous part of \p lhs is a two-variable octagonal
    expression up to scaling, finite bounds on the old \p rhs are retained
    on the new \p lhs in the directions admitted by \p relsym. These bounds
    are computed before resetting any coordinates, including when the two
    expressions have common variables.

    A constant left expression is a guard. Nonrepresentable guards receive
    a finite pass of native-direction isolation and residual optimization;
    a least abstract intersection is not promised.

    \param lhs
    The left hand side affine expression.

    \param relsym
    The relation symbol.

    \param rhs
    The right hand side affine expression.

    \exception std::invalid_argument
    Thrown if \p *this is dimension-incompatible with \p lhs or \p rhs
    or if \p relsym is a strict relation symbol.
  @satisfies PPL-SPEC-001210 */
  void generalized_affine_image(const Linear_Expression& lhs,
                                Relation_Symbol relsym,
                                const Linear_Expression& rhs);

    /*!
    \brief
    Assigns to \p *this the image of \p *this with respect to the
    \ref Single_Update_Bounded_Affine_Relations "bounded affine relation"
    \f$\frac{\mathrm{lb\_expr}}{\mathrm{denominator}}
         \leq \mathrm{var}'
           \leq \frac{\mathrm{ub\_expr}}{\mathrm{denominator}}\f$.

    \param var
    The variable updated by the affine relation;

    \param lb_expr
    The numerator of the lower bounding affine expression;

    \param ub_expr
    The numerator of the upper bounding affine expression;

    \param denominator
    The (common) denominator for the lower and upper bounding
    affine expressions (optional argument with default value 1).

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p lb_expr (resp., \p ub_expr)
    and \p *this are dimension-incompatible or if \p var is not a space
    dimension of \p *this.
  @satisfies PPL-SPEC-001212 */
  void bounded_affine_image(Variable var,
                            const Linear_Expression& lb_expr,
                            const Linear_Expression& ub_expr,
                            Coefficient_traits::const_reference denominator
                            = Coefficient_one());

/*! \brief
    Assigns to \p *this the preimage of \p *this with respect to the
    \ref Generalized_Affine_Relations "affine relation"
    \f$\mathrm{var}' \relsym \frac{\mathrm{expr}}{\mathrm{denominator}}\f$,
    where \f$\mathord{\relsym}\f$ is the relation symbol encoded
    by \p relsym.

    \param var
    The left hand side variable of the generalized affine transfer function.

    \param relsym
    The relation symbol.

    \param expr
    The numerator of the right hand side affine expression.

    \param denominator
    The denominator of the right hand side affine expression.

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this
    are dimension-incompatible or if \p var is not a dimension
    of \p *this or if \p relsym is a strict relation symbol.
  @satisfies PPL-SPEC-001209 */
  void generalized_affine_preimage(Variable var,
                                   Relation_Symbol relsym,
                                   const Linear_Expression& expr,
                                   Coefficient_traits::const_reference
                                   denominator = Coefficient_one());

  /*! \brief
    Assigns to \p *this the preimage of \p *this with respect to the
    \ref Generalized_Affine_Relations "generalized affine relation"
    \f$\mathrm{lhs}' \relsym \mathrm{rhs}\f$, where
    \f$\mathord{\relsym}\f$ is the relation symbol encoded by \p relsym.

    For a left expression with several variables, finite target-state
    bounds on \p lhs provide necessary old-state guards on \p rhs.
    Nonrepresentable guards are approximated by native-direction isolation
    and residual optimization with outward matrix insertion. This need not compute a least enclosure.

    \param lhs
    The left hand side affine expression;

    \param relsym
    The relation symbol;

    \param rhs
    The right hand side affine expression.

    \exception std::invalid_argument
    Thrown if \p *this is dimension-incompatible with \p lhs or \p rhs
    or if \p relsym is a strict relation symbol.
  @satisfies PPL-SPEC-001211 */
  void generalized_affine_preimage(const Linear_Expression& lhs,
                                   Relation_Symbol relsym,
                                   const Linear_Expression& rhs);

  /*!
    \brief
    Assigns to \p *this the preimage of \p *this with respect to the
    \ref Single_Update_Bounded_Affine_Relations "bounded affine relation"
    \f$\frac{\mathrm{lb\_expr}}{\mathrm{denominator}}
         \leq \mathrm{var}'
         \leq \frac{\mathrm{ub\_expr}}{\mathrm{denominator}}\f$.

    \param var
    The variable updated by the affine relation;

    \param lb_expr
    The numerator of the lower bounding affine expression;

    \param ub_expr
    The numerator of the upper bounding affine expression;

    \param denominator
    The (common) denominator for the lower and upper bounding
    affine expressions (optional argument with default value 1).

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p lb_expr (resp., \p ub_expr)
    and \p *this are dimension-incompatible or if \p var is not a space
    dimension of \p *this.
  @satisfies PPL-SPEC-001213 */
  void bounded_affine_preimage(Variable var,
                               const Linear_Expression& lb_expr,
                               const Linear_Expression& ub_expr,
                               Coefficient_traits::const_reference denominator
                               = Coefficient_one());

  /*! \brief
    Assigns to \p *this the result of computing the
    \ref Time_Elapse_Operator "time-elapse" between \p *this and \p y.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
  @satisfies PPL-SPEC-001222

    \param y
    The octagonal shape operand.
  */
  void time_elapse_assign(const Octagonal_Shape& y);

  /*! \brief
    \ref Wrapping_Operator "Wraps" the specified dimensions of the
    vector space.

    \param vars
    The set of Variable objects corresponding to the space dimensions
    to be wrapped.

    \param w
    The width of the bounded integer type corresponding to
    all the dimensions to be wrapped.

    \param r
    The representation of the bounded integer type corresponding to
    all the dimensions to be wrapped.

    \param o
    The overflow behavior of the bounded integer type corresponding to
    all the dimensions to be wrapped.

    \param cs_p
    Possibly null pointer to a constraint system whose variables
    are contained in \p vars.  If <CODE>*cs_p</CODE> depends on
    variables not in \p vars, the behavior is undefined.
    When non-null, the pointed-to constraint system is assumed to
    represent the conditional or looping construct guard with respect
    to which wrapping is performed.  Since wrapping requires the
    computation of upper bounds and due to non-distributivity of
    constraint refinement over upper bounds, passing a constraint
    system in this way can be more precise than refining the result of
    the wrapping operation with the constraints in <CODE>*cs_p</CODE>.

    \param complexity_threshold
    A precision parameter of the \ref Wrapping_Operator "wrapping operator":
    higher values result in possibly improved precision.

    \param wrap_individually
    <CODE>true</CODE> if the dimensions should be wrapped individually
    (something that results in much greater efficiency to the detriment of
    precision).

    \exception std::invalid_argument
    Thrown if <CODE>*cs_p</CODE> is dimension-incompatible with
    \p vars, or if \p *this is dimension-incompatible \p vars or with
    <CODE>*cs_p</CODE>.
  @satisfies PPL-SPEC-001225 */
  void wrap_assign(const Variables_Set& vars,
                   Bounded_Integer_Type_Width w,
                   Bounded_Integer_Type_Representation r,
                   Bounded_Integer_Type_Overflow o,
                   const Constraint_System* cs_p = nullptr,
                   unsigned complexity_threshold = default_wrap_complexity_threshold,
                   bool wrap_individually = true);

  /*! \brief
    Possibly tightens \p *this by dropping some points with non-integer
    coordinates.

    \param complexity
    The maximal complexity of any algorithms used.

    \note
    Currently there is no optimality guarantee, not even if
    \p complexity is <CODE>ANY_COMPLEXITY</CODE>.
  @satisfies PPL-SPEC-001223 */
  void drop_some_non_integer_points(Complexity_Class complexity
                                    = ANY_COMPLEXITY);

  /*! \brief
    Possibly tightens \p *this by dropping some points with non-integer
    coordinates for the space dimensions corresponding to \p vars.

    \param vars
    Points with non-integer coordinates for these variables/space-dimensions
    can be discarded.

    \param complexity
    The maximal complexity of any algorithms used.

    \note
    Currently there is no optimality guarantee, not even if
    \p complexity is <CODE>ANY_COMPLEXITY</CODE>.
  @satisfies PPL-SPEC-001224 */
  void drop_some_non_integer_points(const Variables_Set& vars,
                                    Complexity_Class complexity
                                    = ANY_COMPLEXITY);

  /*! Assigns to \p *this its topological closure.
    @satisfies PPL-SPEC-001226 */
  void topological_closure_assign();

  /*! \brief
    Assigns to \p *this the result of computing the
    \ref CC76_extrapolation "CC76-extrapolation" between \p *this and \p y.

    \param y
    An OS that <EM>must</EM> be contained in \p *this.

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
  @satisfies PPL-SPEC-001214 */
  void CC76_extrapolation_assign(const Octagonal_Shape& y, unsigned* tp = nullptr);

  /*! \brief
    Assigns to \p *this the result of computing the
    \ref CC76_extrapolation "CC76-extrapolation" between \p *this and \p y.

    \param y
    An OS that <EM>must</EM> be contained in \p *this.

    \param first
    An iterator that points to the first stop_point.

    \param last
    An iterator that points to the last stop_point.

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
  @satisfies PPL-SPEC-001215 */
  template <typename Iterator>
  void CC76_extrapolation_assign(const Octagonal_Shape& y,
                                 Iterator first, Iterator last,
                                 unsigned* tp = nullptr);

  /*! \brief
    Assigns to \p *this the result of computing the
    \ref BHMZ05_widening "BHMZ05-widening" between \p *this and \p y.

    \param y
    An OS that <EM>must</EM> be contained in \p *this.

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
  @satisfies PPL-SPEC-001216 */
  void BHMZ05_widening_assign(const Octagonal_Shape& y, unsigned* tp = nullptr);

  //! Same as BHMZ05_widening_assign(y, tp). @satisfies PPL-SPEC-001216
  /*!
    \param y
    The octagonal shape operand.
    \param tp
    The optional widening-token counter; a null pointer disables tokens.
  */
  void widening_assign(const Octagonal_Shape& y, unsigned* tp = nullptr);

  /*! \brief
    Improves the result of the \ref BHMZ05_widening "BHMZ05-widening"
    computation using selected bounds from \p cs; see
    \ref WR_Limited_Extrapolation "limiting-constraint selection".

    \param y
    An OS that <EM>must</EM> be contained in \p *this.

    \param cs
    The system of constraints used to improve the widened OS.

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).

    \exception std::invalid_argument
    Thrown if \p *this, \p y and \p cs are dimension-incompatible or
    if there is in \p cs a strict inequality.
  @satisfies PPL-SPEC-001217 */
  void limited_BHMZ05_extrapolation_assign(const Octagonal_Shape& y,
                                           const Constraint_System& cs,
                                           unsigned* tp = nullptr);

  /*! \brief
    Restores from \p y the constraints of \p *this, lost by
    \ref CC76_extrapolation "CC76-extrapolation" applications.

    \param y
    An OS that <EM>must</EM> contain \p *this.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
  @satisfies PPL-SPEC-001218 */
  void CC76_narrowing_assign(const Octagonal_Shape& y);

  /*! \brief
    Improves the result of the \ref CC76_extrapolation "CC76-extrapolation"
    computation using selected bounds from \p cs; see
    \ref WR_Limited_Extrapolation "limiting-constraint selection".

    \param y
    An OS that <EM>must</EM> be contained in \p *this.

    \param cs
    The system of constraints used to improve the widened OS.

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).

    \exception std::invalid_argument
    Thrown if \p *this, \p y and \p cs are dimension-incompatible or
    if \p cs contains a strict inequality.
  @satisfies PPL-SPEC-001219 */
  void limited_CC76_extrapolation_assign(const Octagonal_Shape& y,
                                         const Constraint_System& cs,
                                         unsigned* tp = nullptr);

  //@} Space-Dimension Preserving Member Functions that May Modify [...]

  //! \name Member Functions that May Modify the Dimension of the Vector Space
  //@{

  /*! \brief
    Adds \p m new dimensions and embeds the old OS into the new space.

    \param m
      The number of dimensions to add.

      The new dimensions will be those having the highest indexes in the new OS,
      which is characterized by a system of constraints in which the variables
      running through the new dimensions are not constrained.
      For instance, when starting from the OS \f$\cO \sseq \Rset^2\f$
      and adding a third dimension, the result will be the OS
      \f[
        \bigl\{\,
          (x, y, z)^\transpose \in \Rset^3
        \bigm|
          (x, y)^\transpose \in \cO
        \,\bigr\}.
      \f]
    @satisfies PPL-SPEC-001198
  */
  void add_space_dimensions_and_embed(dimension_type m);

  /*! \brief
    Adds \p m new dimensions to the OS
    and does not embed it in the new space.

    \param m
    The number of dimensions to add.

    The new dimensions will be those having the highest indexes
    in the new OS, which is characterized by a system
    of constraints in which the variables running through
    the new dimensions are all constrained to be equal to 0.
    For instance, when starting from the OS \f$\cO \sseq \Rset^2\f$
    and adding a third dimension, the result will be the OS
    \f[
      \bigl\{\,
        (x, y, 0)^\transpose \in \Rset^3
      \bigm|
        (x, y)^\transpose \in \cO
      \,\bigr\}.
    \f]
  @satisfies PPL-SPEC-001199 */
  void add_space_dimensions_and_project(dimension_type m);

  /*! \brief
    Assigns to \p *this the \ref Concatenating_Polyhedra "concatenation"
    of \p *this and \p y, taken in this order.

    \exception std::length_error
    Thrown if the concatenation would cause the vector space
    to exceed dimension <CODE>max_space_dimension()</CODE>.
  */
  void concatenate_assign(const Octagonal_Shape& y);

  /*! \brief
    Removes all the specified dimensions.

    \param vars
      The set of Variable objects corresponding to the dimensions to be removed.

      \exception std::invalid_argument
      Thrown if \p *this is dimension-incompatible with one of the Variable
      objects contained in \p vars.
    @satisfies PPL-SPEC-001200
  */
  void remove_space_dimensions(const Variables_Set& vars);

  /*! \brief
    Removes the higher dimensions so that the resulting space
    will have dimension \p new_dimension.

    \exception std::invalid_argument
    Thrown if \p new_dimension is greater than the space dimension
    of \p *this.
  @satisfies PPL-SPEC-001201

    \param new_dimension
    The new dimension of the enclosing vector space.
  */
  void remove_higher_space_dimensions(dimension_type new_dimension);

  /*! \brief
    Remaps the dimensions of the vector space according to
    a \ref Mapping_the_Dimensions_of_the_Vector_Space "partial function".

    \param pfunc
    The partial function specifying the destiny of each dimension.

    Dimensions outside the domain of \p pfunc are existentially quantified.
    Its image must be exactly the interval of target indices from 0 to
    \f$m-1\f$, with \f$m\f$ no greater than the original space dimension.

    The template type parameter Partial_Function must provide
    the following methods.
    \code
      bool has_empty_codomain() const
    \endcode
    returns <CODE>true</CODE> if and only if the represented partial
    function has an empty codomain (i.e., it is always undefined).
    The <CODE>has_empty_codomain()</CODE> method will always be called
    before the methods below.  However, if
    <CODE>has_empty_codomain()</CODE> returns <CODE>true</CODE>, none
    of the functions below will be called.
    \code
      dimension_type max_in_codomain() const
    \endcode
    returns the maximum value that belongs to the codomain
    of the partial function.
    \code
      bool maps(dimension_type i, dimension_type& j) const
    \endcode
    Let \f$f\f$ be the represented function and \f$k\f$ be the value
    of \p i.  If \f$f\f$ is defined in \f$k\f$, then \f$f(k)\f$ is
    assigned to \p j and <CODE>true</CODE> is returned.
    If \f$f\f$ is undefined in \f$k\f$, then <CODE>false</CODE> is
    returned.

    The result is undefined if \p pfunc does not encode a partial
    function with the properties described in the
    \ref Mapping_the_Dimensions_of_the_Vector_Space "specification of the mapping operator".
  @satisfies PPL-SPEC-001202 */
  template <typename Partial_Function>
  void map_space_dimensions(const Partial_Function& pfunc);

  /*! \brief
    Creates \p m copies of the space dimension corresponding to \p var.

    \param var
      The variable corresponding to the space dimension to be replicated;

      \param m
      The number of replicas to be created.

      \exception std::invalid_argument
      Thrown if \p var does not correspond to a dimension of the vector space.

      \exception std::length_error
      Thrown if adding \p m new space dimensions would cause the
      vector space to exceed dimension <CODE>max_space_dimension()</CODE>.

      If \p *this has space dimension \f$n\f$, with \f$n > 0\f$,
      and <CODE>var</CODE> has space dimension \f$k \leq n\f$,
      then the \f$k\f$-th space dimension is
      \ref expand_space_dimension "expanded" to \p m new space dimensions
      \f$n\f$, \f$n+1\f$, \f$\dots\f$, \f$n+m-1\f$.
    @satisfies PPL-SPEC-001203
  */
  void expand_space_dimension(Variable var, dimension_type m);

  /*! \brief
    Folds the space dimensions in \p vars into \p dest.

    \param vars
      The set of Variable objects corresponding to the space dimensions
      to be folded;

      \param dest
      The variable corresponding to the space dimension that is the
      destination of the folding operation.

      \exception std::invalid_argument
      Thrown if \p *this is dimension-incompatible with \p dest or with
      one of the Variable objects contained in \p vars.
      Also thrown if \p dest is contained in \p vars.

      If \p *this has space dimension \f$n\f$, with \f$n > 0\f$,
      <CODE>dest</CODE> has space dimension \f$k \leq n\f$,
      \p vars is a set of variables whose maximum space dimension
      is also less than or equal to \f$n\f$, and \p dest is not a member
      of \p vars, then the space dimensions corresponding to
      variables in \p vars are \ref fold_space_dimensions "folded"
      into the \f$k\f$-th space dimension.
    @satisfies PPL-SPEC-001204
  */
  void fold_space_dimensions(const Variables_Set& vars, Variable dest);

  /*! \brief
    Applies to \p dest the interval constraints embedded in \p *this.

    \param dest
    The object to which the constraints will be added.

    \exception std::invalid_argument
    Thrown if \p *this is dimension-incompatible with \p dest.

    The template type parameter U must provide the following methods.
    \code
      dimension_type space_dimension() const
    \endcode
    returns the space dimension of the object.
    \code
      void set_empty()
    \endcode
    sets the object to an empty object.
    \code
      bool restrict_lower(dimension_type dim, const T& lb)
    \endcode
    restricts the object by applying the lower bound \p lb to the space
    dimension \p dim and returns <CODE>false</CODE> if and only if the
    object becomes empty.
    \code
      bool restrict_upper(dimension_type dim, const T& ub)
    \endcode
    restricts the object by applying the upper bound \p ub to the space
    dimension \p dim and returns <CODE>false</CODE> if and only if the
    object becomes empty.
    @satisfies PPL-SPEC-001240
  */
  template <typename U>
  void export_interval_constraints(U& dest) const;

  /*! \brief
    Refines \p store with the constraints defining \p *this.

    \param store
      The interval floating point abstract store to refine.
    @satisfies PPL-SPEC-001239
  */
  template <typename Interval_Info>
  void refine_fp_interval_abstract_store(
                          Box< Interval<T, Interval_Info> >& store) const;

  //@} // Member Functions that May Modify the Dimension of the Vector Space
  /*! @fn void print() const
      @satisfies PPL-SPEC-001234 */
  /*! @fn void ascii_dump() const
      @satisfies PPL-SPEC-001227 */
  /*! @fn void ascii_dump(std::ostream& s) const
      @satisfies PPL-SPEC-001227
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Restores an octagonal shape from a complete compatible valid record.

    Reads the dimension, status and packed matrix, requiring their
    dimensions to agree. Rounded or bounded profiles can recheck feasibility
    of a stored closure claim. This is not exhaustive semantic validation of
    arbitrary text; additional invariant checks may assert in debug builds.
    On false or an exception, fields may already have changed and only safe
    destruction is guaranteed until a valid replacement is installed.

    @satisfies PPL-SPEC-001228

    \param s
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! Returns the total owned-memory estimate.
    @satisfies PPL-SPEC-001235

    \return
    The total owned-memory estimate.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! Returns the external owned-memory estimate.
    @satisfies PPL-SPEC-001235

    \return
    The external owned-memory estimate.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Returns a 32-bit hash code for \p *this.

    If \p x and \p y are such that <CODE>x == y</CODE>,
    then <CODE>x.hash_code() == y.hash_code()</CODE>.

    \return
    A 32-bit hash code for \p *this.
  */
  int32_t hash_code() const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements the named octagonal set relation, distance or
      presentation contract.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return True exactly when the indicated comparison holds.
    @satisfies PPL-SPEC-001156
  */
  #endif
  /* @satisfies PPL-SPEC-001156 */
  friend bool
  operator==<T>(const Octagonal_Shape<T>& x, const Octagonal_Shape<T>& y);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements the named octagonal set relation, distance or
      presentation contract.
    \tparam Temp Admitted Temp type used by the selected operation.
    \tparam To Admitted To type used by the selected operation.
    \tparam U Admitted U type used by the selected operation.
    \param r Receives the distance rounded in the requested direction.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \param dir Rounding direction for the numerical result.
    \param tmp0 Reusable scratch value for the distance calculation.
    \param tmp1 Reusable scratch value for the distance calculation.
    \param tmp2 Reusable scratch value for the distance calculation.
    \return False for incompatible ambient dimensions; true after assigning
      the distance.
    @satisfies PPL-SPEC-001231
  */
  #endif
  /* @satisfies PPL-SPEC-001231 */
  template <typename Temp, typename To, typename U>
  friend bool Parma_Polyhedra_Library
  ::rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                const Octagonal_Shape<U>& x,
                                const Octagonal_Shape<U>& y,
                                const Rounding_Dir dir,
                                Temp& tmp0, Temp& tmp1, Temp& tmp2);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements the named octagonal set relation, distance or
      presentation contract.
    \tparam Temp Admitted Temp type used by the selected operation.
    \tparam To Admitted To type used by the selected operation.
    \tparam U Admitted U type used by the selected operation.
    \param r Receives the distance rounded in the requested direction.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \param dir Rounding direction for the numerical result.
    \param tmp0 Reusable scratch value for the distance calculation.
    \param tmp1 Reusable scratch value for the distance calculation.
    \param tmp2 Reusable scratch value for the distance calculation.
    \return False for incompatible ambient dimensions; true after assigning
      the distance.
    @satisfies PPL-SPEC-001232
  */
  #endif
  /* @satisfies PPL-SPEC-001232 */
  template <typename Temp, typename To, typename U>
  friend bool Parma_Polyhedra_Library
  ::euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                              const Octagonal_Shape<U>& x,
                              const Octagonal_Shape<U>& y,
                              const Rounding_Dir dir,
                              Temp& tmp0, Temp& tmp1, Temp& tmp2);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements the named octagonal set relation, distance or
      presentation contract.
    \tparam Temp Admitted Temp type used by the selected operation.
    \tparam To Admitted To type used by the selected operation.
    \tparam U Admitted U type used by the selected operation.
    \param r Receives the distance rounded in the requested direction.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \param dir Rounding direction for the numerical result.
    \param tmp0 Reusable scratch value for the distance calculation.
    \param tmp1 Reusable scratch value for the distance calculation.
    \param tmp2 Reusable scratch value for the distance calculation.
    \return False for incompatible ambient dimensions; true after assigning
      the distance.
    @satisfies PPL-SPEC-001233
  */
  #endif
  /* @satisfies PPL-SPEC-001233 */
  template <typename Temp, typename To, typename U>
  friend bool Parma_Polyhedra_Library
  ::l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                               const Octagonal_Shape<U>& x,
                               const Octagonal_Shape<U>& y,
                               const Rounding_Dir dir,
                               Temp& tmp0, Temp& tmp1, Temp& tmp2);

private:
  friend struct Octagonal_Shape_Status_Test_Access;

  template <typename U> friend class Parma_Polyhedra_Library::Octagonal_Shape;
  template <typename Interval> friend class Parma_Polyhedra_Library::Box;

  //! Rejects an excessive dimension before constructing matrix storage.
  static dimension_type checked_space_dimension(dimension_type dimension,
                                                const char* method);

  //! Copies stored bounds before computing closure in destination arithmetic.
  struct Unclosed_Copy {};

  template <typename U>
  Octagonal_Shape(const Octagonal_Shape<U>& y, Unclosed_Copy);

  //! Projects the overwritten coordinate before adding a signed copy equality.
  void affine_unit_copy(dimension_type target, dimension_type source,
                        std::int32_t offset);

  //! Uses wider bound arithmetic when a native transfer may overflow.
  template <typename Transfer>
  bool
  affine_transfer_with_wider_bounds(const Linear_Expression& e1,
                                  const Linear_Expression& e2,
                                  Coefficient_traits::const_reference d,
                                  Transfer transfer);

  //! The matrix that represents the octagonal shape.
  OR_Matrix<N> matrix;

  //! Dimension of the space of the octagonal shape.
  dimension_type space_dim;

  // Please, do not move the following include directive:
  // `Og_Status_idefs.hh' must be included exactly at this point.
  // And please do not remove the space separating `#' from `include':
  // this ensures that the directive will not be moved during the
  // procedure that automatically creates the library's include file
  // (see `Makefile.am' in the `src' directory).
#define PPL_IN_OCTAGONAL_SHAPE_CLASS
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  // Doxygen reads the nested definition from its own input file.
  class Status;
#else
#include "Og_Status_idefs.hh"
#endif
#undef PPL_IN_OCTAGONAL_SHAPE_CLASS

  //! The status flags to keep track of the internal state.
  Status status;

  //! Returns <CODE>true</CODE> if the OS is the zero-dimensional universe.
  /* @satisfies PPL-SPEC-001618 */
  bool marked_zero_dim_univ() const;

  /*! \brief
    Returns <CODE>true</CODE> if the OS is known to be empty.

    The return value <CODE>false</CODE> does not necessarily
    implies that \p *this is non-empty.
  @satisfies PPL-SPEC-001618
  */
  bool marked_empty() const;

  /*! \brief
    Returns <CODE>true</CODE> if \c this->matrix is known to be
    strongly closed.

    The return value <CODE>false</CODE> does not necessarily
    implies that \c this->matrix is not strongly closed.

    Rounded or saturated closure is approximate, but a closed matrix
    is nevertheless known to be exactly feasible.
  @satisfies PPL-SPEC-001618
  */
  bool marked_strongly_closed() const;

  //! Turns \p *this into a zero-dimensional universe OS.
  /* @satisfies PPL-SPEC-001618 */
  void set_zero_dim_univ();

  //! Turns \p *this into an empty OS.
  /* @satisfies PPL-SPEC-001618 */
  void set_empty();

  //! Marks \p *this as strongly closed.
  /* @satisfies PPL-SPEC-001618 */
  void set_strongly_closed();

  //! Marks \p *this as possibly not strongly closed.
  /* @satisfies PPL-SPEC-001618 */
  void reset_strongly_closed();

  /*! \brief Borrows the mutable bound at logical matrix coordinates i,j.

    Both coordinates must be below the physical row count. A coordinate
    outside the stored pseudo-triangle borrows its coherently equivalent
    entry with both signs reversed; no second coefficient is created.
  @satisfies PPL-SPEC-001146
  */
  coefficient_type& matrix_at(dimension_type i, dimension_type j);

  //! Borrows the read-only logical bound, using the same coherent mapping.
  /* @satisfies PPL-SPEC-001146 */
  const coefficient_type& matrix_at(dimension_type i, dimension_type j) const;

  /*! \brief
    Computes an outward support bound from the current unary enclosure.

    Requires a dimension-compatible form with valid nonempty coefficient
    intervals. Original input forms have bounded coefficients; derived forms
    may have infinite endpoints under the selected numerical policies. Uses
    directed interval products and treats zero endpoint products as zero.
    The output must not overlap the form or receiver storage. This unary
    evaluation need not be the least relational support bound.

    @satisfies PPL-SPEC-001236
    @satisfies PPL-SPEC-001237
  */
  template <typename Interval_Info>
  void linear_form_upper_bound(
                   const Linear_Form< Interval<T, Interval_Info> >& lf,
                   N& result) const;

  /*! \brief
    Uses the constraint \p c to refine \p *this.

    \param c
    The constraint to be added. Non-octagonal constraints are ignored.

    \warning
    If \p c and \p *this are dimension-incompatible,
    the behavior is undefined.
  @satisfies PPL-SPEC-001169
  */
  void refine_no_check(const Constraint& c);

  /*! \brief
    Refines an affine guard, approximating nonrepresentable constraints.

    Uses one pass of native-direction isolation and residual optimization.
    @satisfies PPL-SPEC-001210
    @satisfies PPL-SPEC-001211
  */
  void refine_affine_guard(const Constraint& c);

  /*! \brief
    Uses the congruence \p cg to refine \p *this.

    \param cg
    The congruence to be added.
    Nontrivial proper congruences are ignored.
    Non-octagonal equalities are ignored.

    \warning
    If \p cg and \p *this are dimension-incompatible,
    the behavior is undefined.
  */
  void refine_no_check(const Congruence& cg);

  //! Adds the constraint <CODE>matrix[i][j] <= k</CODE>.
  /* @satisfies PPL-SPEC-001167 */
  void add_octagonal_constraint(dimension_type i,
                                dimension_type j,
                                const N& k);

  //! Inserts the outward bounds of an accepted octagonal constraint.
  void add_extracted_octagonal_constraint(dimension_type i,
                                           dimension_type j,
                                           dimension_type num_vars,
                                           Coefficient_traits::const_reference coefficient,
                                           const Constraint& c);

  //! Adds the selected unary bounds for an affine constant image.
  void add_affine_constant_bounds(dimension_type var_id,
                                  Coefficient_traits::const_reference numer,
                                  Coefficient_traits::const_reference denom,
                                  Relation_Symbol relsym);

  //! Adds the constraint <CODE>matrix[i][j] <= numer/denom</CODE>.
  /* @satisfies PPL-SPEC-001167 */
  void add_octagonal_constraint(dimension_type i,
                                dimension_type j,
                                Coefficient_traits::const_reference numer,
                                Coefficient_traits::const_reference denom);

  /*! \brief
    Adds to the Octagonal_Shape the constraint
    \f$\mathrm{var} \relsym \frac{\mathrm{expr}}{\mathrm{denominator}}\f$.

    Note that the coefficient of \p var in \p expr is null.

    Current affine-preimage callers pass only non-strict inequalities:
    equality is handled by affine_preimage() before reaching this helper.

    Positive coefficient magnitudes and the positive denominator are
    approximated in directions selected by the signed endpoint and numerator.
    An infinite outward sum supplies no finite relational deduction.

    @satisfies PPL-SPEC-001209
    @satisfies PPL-SPEC-001213
  */
  void refine(Variable var,
              Relation_Symbol relsym,
              const Linear_Expression& expr,
              Coefficient_traits::const_reference denominator
              = Coefficient_one());

  /*! \brief
    Removes every stored bound involving one coordinate.

    Requires an in-range zero-based coordinate index. Replaces its two
    signed rows and columns by positive infinity, retaining constraints
    between other coordinates. Does not compute closure or update cache
    flags; callers establish the projection preconditions and invalidate
    affected claims.
  @satisfies PPL-SPEC-001205
  */
  void forget_all_octagonal_constraints(dimension_type v_id);

  /*! \brief
    An helper function for the computation of affine relations.

    For each variable index \c u_id (less than or equal to \p last_id
    and different from \p v_id), deduce constraints of the form
    <CODE>v - u \<= k</CODE> and <CODE>v + u \<= k</CODE>,
    starting from \p ub_v, which is an upper bound for \c v
    computed according to \p sc_expr and \p sc_denom.

    Strong-closure will be able to deduce the constraints
    <CODE>v - u \<= ub_v - lb_u</CODE> and <CODE>v + u \<= ub_v + ub_u</CODE>.
    We can be more precise if variable \c u played an active role in the
    computation of the upper bound for \c v.

    Namely, if the corresponding coefficient
    <CODE>q == sc_expr[u]/sc_denom</CODE> of \c u in \p sc_expr
    is greater than zero, we can improve the bound for <CODE>v - u</CODE>.
    In particular:
      - if <CODE>q \>= 1</CODE>, then <CODE>v - u \<= ub_v - ub_u</CODE>;
      - if <CODE>0 \< q \< 1</CODE>, then
        <CODE>v - u \<= ub_v - (q*ub_u + (1-q)*lb_u)</CODE>.

    Conversely, if \c q is less than zero, we can improve the bound for
    <CODE>v + u</CODE>. In particular:
      - if <CODE>q \<= -1</CODE>, then <CODE>v + u \<= ub_v + lb_u</CODE>;
      - if <CODE>-1 \< q \< 0</CODE>, then
        <CODE>v + u \<= ub_v + ((-q)*lb_u + (1+q)*ub_u)</CODE>.
  @satisfies PPL-SPEC-001206
    @satisfies PPL-SPEC-001208
  */
  void deduce_v_pm_u_bounds(dimension_type v_id,
                            dimension_type last_id,
                            const Linear_Expression& sc_expr,
                            Coefficient_traits::const_reference sc_denom,
                            const N& ub_v);

  /*! \brief
    An helper function for the computation of affine relations.

    For each variable index \c u_id (less than or equal to \p last_id
    and different from \p v_id), deduce constraints of the form
    <CODE>-v + u \<= k</CODE> and <CODE>-v - u \<= k</CODE>,
    starting from \p minus_lb_v, which is the negation of a lower bound
    for \c v computed according to \p sc_expr and \p sc_denom.

    Strong-closure will be able to deduce the constraints
    <CODE>-v - u \<= -lb_v - lb_u</CODE> and
    <CODE>-v + u \<= -lb_v + ub_u</CODE>.
    We can be more precise if variable \c u played an active role in the
    computation of (the negation of) the lower bound for \c v.

    Namely, if the corresponding coefficient
    <CODE>q == sc_expr[u]/sc_denom</CODE> of \c u in \p sc_expr
    is greater than zero, we can improve the bound for <CODE>-v + u</CODE>.
    In particular:
      - if <CODE>q \>= 1</CODE>, then <CODE>-v + u \<= -lb_v + lb_u</CODE>;
      - if <CODE>0 \< q \< 1</CODE>, then
        <CODE>-v + u \<= -lb_v + (q*lb_u + (1-q)*ub_u)</CODE>.

    Conversely, if \c q is less than zero, we can improve the bound for
    <CODE>-v - u</CODE>. In particular:
      - if <CODE>q \<= -1</CODE>, then <CODE>-v - u \<= -lb_v - ub_u</CODE>;
      - if <CODE>-1 \< q \< 0</CODE>, then
        <CODE>-v - u \<= -lb_v - ((-q)*ub_u + (1+q)*lb_u)</CODE>.
  @satisfies PPL-SPEC-001206
    @satisfies PPL-SPEC-001208
  */
  void deduce_minus_v_pm_u_bounds(dimension_type v_id,
                                  dimension_type last_id,
                                  const Linear_Expression& sc_expr,
                                  Coefficient_traits::const_reference sc_denom,
                                  const N& minus_lb_v);

  /*! \brief
    Adds selected outward octagonal inequality limits to a destination.

    Requires a dimension-compatible non-strict input system and a separate
    same-dimensional \p limiting_octagon. Ignores constants, equalities and
    unsupported linear forms. Adds a normalized unary or signed binary
    inequality only when the receiver's closed-table bound implies its
    outward normalization. A normalized limit can be weaker than its
    original row. Invalidates the destination's closure flag when a bound
    changes.

    @satisfies PPL-SPEC-001217
    @satisfies PPL-SPEC-001219
  */
  void get_limiting_octagon(const Constraint_System& cs,
                            Octagonal_Shape& limiting_octagon) const;
  //! Certify that native unary bounds imply every stored binary bound.
  bool native_box_certificate() const;

  /*! \brief
    Tries a strict coherent interior point on a binary64 quarter grid.

    Requires a dimension-compatible finite candidate vector. Only the
    supported binary128/binary64 layout combination enables this shortcut.
    Rounds a candidate to the quarter grid, restores opposite signed
    coordinates, then compares exact differences against the original
    bounds, rejecting unordered encodings. True proves full dimension; false
    only means this sufficient certificate failed.
  */
  bool native_quarter_grid_certificate(const std::vector<N>& point) const;

  /*! \brief
    Tries a strict coherent interior point derived from unary midpoints.

    Requires the owning shape's valid representation. Missing or fixed
    unary bounds reject this candidate. Candidate construction may round,
    but acceptance certifies every original inequality strictly, using exact
    scaled integers, native comparisons or directed arithmetic as
    appropriate. True proves full affine dimension; false is inconclusive.
  */
  bool native_interior_certificate() const;

  //! Certify a complete system of native equality components.
  bool native_affine_certificate(
    std::vector<dimension_type>* certified_leaders = nullptr) const;

  /*! \brief
    Tries an equality-forest certificate with no fixed-coordinate
    components.

    Requires a certified nonempty shape. Original inverse edges must connect
    complementary nonsingular components, and every finite constraint must
    stay within its component. On true, assigns the affine dimension and
    optionally appends an equality basis to an initially empty, same-
    dimensional \p cgs or replaces \p non_redundant with a physical entry
    mask. A set mask bit means retained. False leaves these outputs
    uncommitted.
  */
  bool native_affine_forest_certificate(
    Congruence_System* cgs, dimension_type& affine_dim,
    std::vector<Bit_Row>* non_redundant = nullptr) const;

  // Share the equality-forest analysis with both physical mask owners.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Computes exact affine components and a sufficient physical
      constraint certificate for octagonal affine dimension and equality
      export.
    \tparam Redundancy Admitted Redundancy type used by the selected
      operation.
    \param cgs Optional receiver for the certified affine equalities.
    \param affine_dim Receives the affine dimension certified by the forest.
    \param non_redundant Optional receiver for the selected nonredundant
      octagonal edges.
    \return True when the fast path constructs a complete certificate; false
      when it cannot certify the result.
    @satisfies PPL-SPEC-001153
    @satisfies PPL-SPEC-001154
  */
  #endif
  /* @satisfies PPL-SPEC-001153
     @satisfies PPL-SPEC-001154 */
  template <typename Redundancy>
  bool native_affine_forest_certificate_impl(
    Congruence_System* cgs, dimension_type& affine_dim,
    Redundancy* non_redundant) const;

  /*! \brief
    Certifies the exact triangle and strong-coherence closure inequalities.

    Requires a nonempty shape after strong_closure_assign(). Downward native
    path approximations can prove that each stored bound is no larger than
    its exact derived path or half-sum. A failed or unrepresentable check
    returns false for fallback, without proving that exact closure fails.
    Integer unbounded triangles are already certified by closure, while
    their half-sums still require checking.
  */
  bool native_exact_closure_certificate() const;

  /*!
    \brief Transient affine-hull information; no rational matrix is materialized.

    @satisfies PPL-SPEC-001153
  */
  struct Rounded_Affine_Analysis {
    std::vector<N> potential;
    std::vector<mpq_class> exact_potential;
    std::vector<dimension_type> component;
    std::vector<dimension_type> leaders;
    bool native;
  };

  /*! \brief
    Finds exact equality components without relying on rounded opposite
    bounds.

    Requires a certified nonempty strongly closed shape and a fresh \p
    analysis. Certifies a native feasible potential or obtains an exact
    rational one, then finds strongly connected components of exactly tight
    signed-coordinate edges. The potential need not itself be a coherent
    point; its tight-edge components determine the affine restrictions.
  */
  void compute_rounded_affine_analysis(Rounded_Affine_Analysis& analysis) const;

  /*! \brief
    Computes exact affine dimension and optionally exports an equality
    basis.

    Can classify latent emptiness and update normalization caches. An
    optional \p cgs must be an initially empty system of matching dimension.
    Interior, box and native equality certificates avoid the general tight-
    edge analysis where sufficient. Exact rational offsets preserve
    fractional fixed coordinates even when their halves are not
    representable in the stored bound type.
  */
  dimension_type rounded_affine_hull(Congruence_System* cgs) const;

  /*! \brief
    Tests exact implication of a finite bound by a retained coherent graph.

    Requires dimension-compatible entry masks and a feasible exact potential
    for the graph searched, including \p context when nonnull. A set bit in
    \p retained keeps the physical entry and its coherent counterpart. With
    a context, each edge uses the tighter available bound. Exact shortest
    paths and the two-unary half-sum decide whether the bound from \p source
    to \p target follows; the original target bound is not automatically
    retained.
  */
  template <typename Redundancy>
  bool rounded_entry_implied(const Redundancy& retained,
                             const std::vector<mpq_class>& potential,
                             dimension_type source, dimension_type target,
                             const Octagonal_Shape* context) const;

  /*! \brief
    Selects an irredundant equivalent subset of original physical entries.

    Requires a certified nonempty shape and an initially empty output
    mask. A set bit in \p retained keeps an entry and its coherent
    counterpart. Greedy deletion uses exact retained-graph implication, so a
    bound indispensable at its turn remains indispensable as other bounds
    are removed. Worst-case time is \f$O(n^4)\f$, with linear rational
    workspace and a quadratic mask.
  */
  template <typename Redundancy>
  void compute_rounded_non_redundant_entries(
    Redundancy& retained) const;

  /*! \brief
    Checks equivalence and irredundancy of a supplied physical entry mask.

    Requires dimension-compatible live mask storage. Tests the represented
    graph for exact feasibility, then removes each finite bound in turn. An
    omitted bound must follow from the retained graph; a retained one must
    cease to follow when removed. Operates on a copy of the mask and does
    not trust the producer's deletion order.
  @satisfies PPL-SPEC-001229
  */
  bool is_rounded_reduction_valid(std::vector<Bit_Row> retained) const;

  /*! \brief
    Drops bounds while preserving the intersection with a fixed context.

    Requires compatible shapes; \p box must certify that the receiver's
    unary bounds imply all its binary bounds. For boxes uses direct unary
    dominance. Otherwise greedily removes only entries implied by the
    remaining entries together with \p context, using an exactly feasible
    intersection potential. Resets strong-closure status after deletion.
    Returns false only for a disjoint intersection; an unchanged receiver is
    permitted.
  */
  bool rounded_simplify_using_context_assign(const Octagonal_Shape& context,
                                             bool box);

  /*! \brief
    Compute the (zero-equivalence classes) successor relation.

    It is assumed that the octagon is not empty and strongly closed.
  */
  void compute_successors(std::vector<dimension_type>& successor) const;

  /*! \brief
    Compute the leaders of zero-equivalence classes.

    It is assumed that the OS is not empty and strongly closed.
  */
  void compute_leaders(std::vector<dimension_type>& successor,
                       std::vector<dimension_type>& no_sing_leaders,
                       bool& exist_sing_class,
                       dimension_type& sing_leader) const;

  /*! \brief
    Compute the leaders of zero-equivalence classes.

    It is assumed that the OS is not empty and strongly closed.
  */
  void compute_leaders(std::vector<dimension_type>& leaders) const;

  /*! \brief
    Stores into \p non_redundant information about the matrix entries
    that are non-redundant (i.e., they will occur in the strongly
    reduced matrix).

    It is assumed that the OS is not empty and strongly closed;
    moreover, argument \p non_redundant is assumed to be empty.
  */
  template <typename Redundancy>
  void non_redundant_matrix_entries(Redundancy& non_redundant) const;

  /*! \brief
    Tries an exact native-word certificate for original irredundant facets.

    Requires a certified nonempty shape. Converts finite weights to a common
    exact dyadic scale, using a wider integer word for supported extended
    mantissas. Rejects equality components, unrepresentable scales,
    arithmetic overflow and collisions with the infinity sentinel. Exact
    triangle and strong-half margins select original facet bounds. Replaces
    \p mask only on true; false requests another reduction path and leaves
    the mask uncommitted.
  */
  template <typename Redundancy>
  bool native_strict_reduction_certificate(Redundancy& mask) const;

  /*! \brief Removes the redundant constraints from \c this->matrix.
    @satisfies PPL-SPEC-001154 Supplies the reduced matrix for minimized constraints.
    @satisfies PPL-SPEC-001216 Reduces the previous iterate before widening.
  */
  void strong_reduction_assign() const;

  /*! \brief
    Tests whether the stored physical constraints are irredundant.

    An empty shape is reduced. For rounded, bounded or integer-half-sum
    profiles, checks exact retained-graph implication. For exact rational
    closure, independently removes each finite physical constraint and tests
    whether the represented set changes. This may allocate substantial
    temporary storage; it is an invariant check rather than a cache-flag
    query.
  @satisfies PPL-SPEC-001229
  */
  bool is_strongly_reduced() const;

  /*! \brief
    Returns <CODE>true</CODE> if in the octagon taken two at a time
    unary constraints, there is also the constraint that represent their sum.
  @satisfies PPL-SPEC-001229
  */
  bool is_strong_coherent() const;

  bool tight_coherence_would_make_empty() const;

  /*! \brief
    Assigns to \c this->matrix its strong closure.

    Records implied path and strong-coherence bounds while preserving the
    represented real set. Exact unbounded rational arithmetic exposes the
    canonical strong closure. Rounded sums, saturation or integer half-sums
    can leave a noncanonical outward closure; the cache flag records that the
    selected normalization and feasibility checks have completed.
  */
  void strong_closure_assign() const;

  //! Applies the strong-coherence step to \c this->matrix.
  void strong_coherence_assign();

  /*! \brief
    Checks feasibility when native closure can round or saturate.

    The main diagonal must contain PLUS_INFINITY. Native potentials
    certify common cases; exact graph relaxation detects hidden negative
    cycles when this certificate fails. Unbounded exact types need no
    further check after shortest-path closure.
  */
  void check_rounded_feasibility();

  /*! \brief Tests containment when native closure leaves a disputed bound.

    Both matrices have been closed and checked for emptiness. The supplied
    cell is the first whose native bounds do not prove containment.
    Exact signed supports decide the remaining inequalities.
  */
  bool contains_with_exact_supports(const Octagonal_Shape& y,
                                    dimension_type first_row,
                                    dimension_type first_column) const;

  /*! \brief
    Assigns to \c this->matrix its tight closure.

    \note
    This is \e not marked as a <code>const</code> method,
    as it may modify the rational-valued geometric shape by cutting away
    non-integral points. The method is only available if the template
    parameter \c T is bound to an integer data type. A strongly closed
    value whose finite unary bounds are all even is already tightly closed;
    otherwise tightened unary bounds must be propagated by strong coherence.
  */
  void tight_closure_assign();

  /*! \brief
    Incrementally computes strong closure, assuming that only
    constraints affecting variable \p var need to be considered.

    \note
    It is assumed that \c *this, which was strongly closed, has only been
    modified by adding constraints affecting variable \p var. If this
    assumption is not satisfied, i.e., if a non-redundant constraint not
    affecting variable \p var has been added, the behavior is undefined.
    Worst-case complexity is \f$O(n^2)\f$ for unbounded exact coefficient
    types. Rounded or bounded types can require an exact feasibility check
    with worst-case complexity \f$O(n^3)\f$ and \f$O(n)\f$ temporary space.
  @satisfies PPL-SPEC-001146
  */
  void incremental_strong_closure_assign(Variable var) const;

  /*! \brief
    Checks if and how \p expr is bounded in \p *this.

    Returns <CODE>true</CODE> if and only if \p from_above is
    <CODE>true</CODE> and \p expr is bounded from above in \p *this,
    or \p from_above is <CODE>false</CODE> and \p expr is bounded
    from below in \p *this.

    \param expr
    The linear expression to test;

    \param from_above
    <CODE>true</CODE> if and only if the boundedness of interest is
    "from above".

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.
  */
  bool bounds(const Linear_Expression& expr, bool from_above) const;

  /*! \brief
    Maximizes or minimizes \p expr subject to \p *this.

    For an octagonal objective, rounded or saturating strong closure may
    provide an outward bound: an upper approximation when maximizing and a
    lower approximation when minimizing. The attainment flag describes the
    actual finite extremum, and does not certify that this approximate bound
    is attained. General affine objectives use exact optimization of the
    represented constraints.

    \param expr
    The linear expression to be maximized or minimized subject to \p
    *this;

    \param maximize
    <CODE>true</CODE> if maximization is what is wanted;

    \param ext_n
    The numerator of the extremum value;

    \param ext_d
    The denominator of the extremum value;

    \param included
    <CODE>true</CODE> if and only if the extremum of \p expr can
    actually be reached in \p *this;

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty or \p expr is not bounded in the appropriate
    direction, <CODE>false</CODE> is returned and \p ext_n, \p ext_d and
    \p included are left untouched.
  */
  bool max_min(const Linear_Expression& expr,
               bool maximize,
               Coefficient& ext_n, Coefficient& ext_d, bool& included) const;

  /*! \brief
    Maximizes or minimizes \p expr subject to \p *this.

    Uses exact optimization of the represented constraints. On success the
    witness is an ordinary included point attaining the exact returned
    rational extremum, even when native closure is rounded. Coefficient
    outputs and witness storage must be independent of the expression and
    one another.

    \param expr
    The linear expression to be maximized or minimized subject to \p
    *this;

    \param maximize
    <CODE>true</CODE> if maximization is what is wanted;

    \param ext_n
    The numerator of the extremum value;

    \param ext_d
    The denominator of the extremum value;

    \param included
    <CODE>true</CODE> if and only if the extremum of \p expr can
    actually be reached in \p *this;

    \param g
    When maximization or minimization succeeds, will be assigned
    an ordinary point where \p expr reaches the
    corresponding extremum value.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty or \p expr is not bounded in the appropriate
    direction, <CODE>false</CODE> is returned and \p ext_n, \p ext_d,
    \p included and \p g are left untouched.
  */
  bool max_min(const Linear_Expression& expr,
               bool maximize,
               Coefficient& ext_n, Coefficient& ext_d, bool& included,
               Generator& g) const;

  /*! \brief Floors a nonintegral bound and invalidates strong closure.

    elem must be an admitted bound value. Integers and positive infinity
    are left unchanged; NaN is outside the domain. The scalar floor is
    exact as an integer-valued operation, even when it changes the bound.
  */
  void drop_some_non_integer_points_helper(N& elem);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements the named octagonal set relation, distance or
      presentation contract.
    \param s Stream receiving the readable representation.
    \param c Geometric value whose readable description is emitted.
    \return The output stream supplied by the caller.
    @satisfies PPL-SPEC-001234
  */
  #endif
  /* @satisfies PPL-SPEC-001234 */
  friend std::ostream&
  Parma_Polyhedra_Library::IO_Operators
  ::operator<<<>(std::ostream& s, const Octagonal_Shape<T>& c);

  //! \name Exception Throwers
  //@{
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers operation guard failures under the common octagonal
      argument and dimension prerequisites.
    \param method Public operation name included in the exception diagnostic.
    \param y Other object whose ambient dimension is incompatible with the
      receiver.
    @satisfies PPL-SPEC-001146
  */
  #endif
  /* @satisfies PPL-SPEC-001146 */
  void throw_dimension_incompatible(const char* method,
                                    const Octagonal_Shape& y) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers operation guard failures under the common octagonal
      argument and dimension prerequisites.
    \param method Public operation name included in the exception diagnostic.
    \param required_dim Ambient dimension required by the attempted
      operation.
    @satisfies PPL-SPEC-001146
  */
  #endif
  /* @satisfies PPL-SPEC-001146 */
  void throw_dimension_incompatible(const char* method,
                                    dimension_type required_dim) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers operation guard failures under the common octagonal
      argument and dimension prerequisites.
    \param method Public operation name included in the exception diagnostic.
    \param c Argument whose dimension, topology or kind fails the operation
      prerequisite.
    @satisfies PPL-SPEC-001146
  */
  #endif
  /* @satisfies PPL-SPEC-001146 */
  void throw_dimension_incompatible(const char* method,
                                    const Constraint& c) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers operation guard failures under the common octagonal
      argument and dimension prerequisites.
    \param method Public operation name included in the exception diagnostic.
    \param cg Argument whose dimension, topology or kind fails the operation
      prerequisite.
    @satisfies PPL-SPEC-001146
  */
  #endif
  /* @satisfies PPL-SPEC-001146 */
  void throw_dimension_incompatible(const char* method,
                                    const Congruence& cg) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers operation guard failures under the common octagonal
      argument and dimension prerequisites.
    \param method Public operation name included in the exception diagnostic.
    \param g Argument whose dimension, topology or kind fails the operation
      prerequisite.
    @satisfies PPL-SPEC-001146
  */
  #endif
  /* @satisfies PPL-SPEC-001146 */
  void throw_dimension_incompatible(const char* method,
                                    const Generator& g) const;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    Throws std::invalid_argument with the method name and the dimensions
    of this shape and the named linear expression.
  */
#endif
  /* @satisfies PPL-SPEC-001146 */
  void throw_dimension_incompatible(const char* method,
                                    const char* le_name,
                                    const Linear_Expression& le) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers operation guard failures under the common octagonal
      argument and dimension prerequisites.
    \tparam C Admitted C type used by the selected operation.
    \param method Public operation name included in the exception diagnostic.
    \param lf_name Name of the linear-form argument included in the
      diagnostic.
    \param lf Linear-form argument whose ambient dimension is being checked.
    @satisfies PPL-SPEC-001146
  */
  #endif
  /* @satisfies PPL-SPEC-001146 */
  template <typename C>
  void throw_dimension_incompatible(const char* method,
                                    const char* lf_name,
                                    const Linear_Form<C>& lf) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers operation guard failures under the common octagonal
      argument and dimension prerequisites.
    \param method Public operation name included in the exception diagnostic.
    @satisfies PPL-SPEC-001146
  */
  #endif
  /* @satisfies PPL-SPEC-001146 */
  static void throw_constraint_incompatible(const char* method);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers operation guard failures under the common octagonal
      argument and dimension prerequisites.
    \param method Public operation name included in the exception diagnostic.
    \param reason Explanation of the rejected argument.
    @satisfies PPL-SPEC-001146
  */
  #endif
  /* @satisfies PPL-SPEC-001146 */
  static void throw_invalid_argument(const char* method, const char* reason);
  //@} // Exception Throwers
};

#include "Og_Status_inlines.hh"
#include "Octagonal_Shape_inlines.hh"
#include "Octagonal_Shape_templates.hh"

#endif // !defined(PPL_OCTAGONAL_SHAPE_DEFS_HH)
