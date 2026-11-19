/* Checked_Number class implementation: non-inline template functions.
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

#ifndef PPL_CHECKED_NUMBER_TEMPLATES_HH
#define PPL_CHECKED_NUMBER_TEMPLATES_HH 1

#include "assertions.hh"
#include <iomanip>
#include <istream>
#include <limits>
#include <type_traits>

namespace Parma_Polyhedra_Library {

namespace Implementation {

/*! \if Include_Implementation_Details
  \brief
  Accumulates two or three addends with the requested direction.

  Write to independent sum storage. Return true exactly when every addition
  reports V_EQ; false alone does not prove an inexact mathematical sum.
  Later filtering retains the original addends for an exact fallback.

  @satisfies PPL-SPEC-001635

  \endif

  \param sum
  Receives or retains the running sum.
  \param addends
  The sequence of values to add.
  \param dir
  The rounding direction and associated checking flags.
  \return
  Write to independent sum storage. Return true exactly when every addition
  reports V_EQ; false alone does not prove an inexact mathematical sum.
  Later filtering retains the original addends for an exact fallback.
*/
template <unsigned Count, typename N>
bool
checked_sum_assign(N& sum, const N* const* addends, Rounding_Dir dir) {
  // -E> deliberate B.NOMAGICC 1 Count is the documented number of addends.
  static_assert((Count == 2) || (Count == 3), "two or three addends required");
  bool exact = add_assign_r(sum, *addends[0], *addends[1], dir) == V_EQ;
  // -E> deliberate B.NOMAGICC 1 Three addends require the second addition.
  if constexpr (Count == 3) {
    exact = (add_assign_r(sum, sum, *addends[2], dir) == V_EQ) && exact;
  }
  return exact;
}

/*! \if Include_Implementation_Details
  \brief
  Tests original right addends for positive infinity before addition.

  Require finite left addends and right addends that are finite or positive
  infinity; all pointers designate live admitted scalars. A finite
  arithmetic overflow is distinct from an original unbounded operand.

  @satisfies PPL-SPEC-001635

  \endif

  \param left
  The left operand.
  \param right
  The right operand.
  \return
  \c true if an original right-hand addend is positive infinity; \c false
  otherwise.
*/
template <unsigned Left_Count, unsigned Right_Count, typename N>
bool
checked_sum_has_infinite_right(const N* const* left, const N* const* right) {
  // The left operands occur only in debug checks in this classifier.
  (void) left;
  for (unsigned i = 0; i < Left_Count; ++i) {
    PPL_ASSERT(!is_plus_infinity(*left[i]));
    PPL_ASSERT(!is_minus_infinity(*left[i]));
    PPL_ASSERT(!is_not_a_number(*left[i]));
  }
  // Classify original bounds before adding: finite overflow is not an
  // unbounded operand, and a later +infinity dominates any finite prefix.
  for (unsigned i = 0; i < Right_Count; ++i) {
    PPL_ASSERT(!is_minus_infinity(*right[i]));
    PPL_ASSERT(!is_not_a_number(*right[i]));
    if (is_plus_infinity(*right[i])) {
      return true;
    }
  }
  return false;
}

/*! \if Include_Implementation_Details
  \brief
  Decides exact strict ordering of finite short sums using directed filters.

  lhs and lhs_exact must describe the upward left sum produced from these
  same original addends. Try supported monotone or directed-bound
  comparisons first; an ambiguous result is resolved by exact rational
  arithmetic on original operands, never by converting an already rounded or
  overflowed sum.

  @satisfies PPL-SPEC-001635

  \endif

  \param left
  The left operand.
  \param right
  The right operand.
  \param lhs
  The left-hand side of the comparison or assignment.
  \param lhs_exact
  Whether the left-hand side is known exactly.
  \return
  \c true if the exact first finite sum is less than the second; \c false
  otherwise.
*/
template <unsigned Left_Count, unsigned Right_Count, typename N>
bool
checked_finite_sum_less(const N* const* left, const N* const* right,
                        const N& lhs, bool lhs_exact) {
  N rhs;
  const bool rhs_exact = checked_sum_assign<Right_Count>(rhs, right, ROUND_UP);
  if constexpr ((Left_Count == 2) && (Right_Count == 2)) {
    // A single identical monotone rounding map preserves strict order
    // whenever its images differ.  Equal images need a separate check.
    using Raw = std::remove_cvref_t<decltype
      (Native_Checked_From_Wrapper<N>::raw_value(lhs))>;
    if constexpr (Checked::native_value_needs_materialization<Raw>) {
      const Raw canonical_lhs = Checked::materialize_native_value
        (Native_Checked_From_Wrapper<N>::raw_value(lhs));
      const Raw canonical_rhs = Checked::materialize_native_value
        (Native_Checked_From_Wrapper<N>::raw_value(rhs));
      if (canonical_lhs != canonical_rhs) {
        return canonical_lhs < canonical_rhs;
      }
    }
    else if (lhs != rhs) {
      return lhs < rhs;
    }
    else {
      // Equal stored values need the exact comparison below.
    }
  }
  N lower;
  if (lhs < rhs) {
    if (rhs_exact) {
      return true;
    }
    checked_sum_assign<Right_Count>(lower, right, ROUND_DOWN);
    if (lhs < lower) {
      return true;
    }
  }
  else {
    if (lhs_exact) {
      return false;
    }
    checked_sum_assign<Left_Count>(lower, left, ROUND_DOWN);
    if (lower >= rhs) {
      return false;
    }
  }
  // All original addends are finite, including when their bounded sums
  // overflowed.  Convert the originals, never an already rounded sum.
  typedef Checked_Number<mpq_class, Extended_Number_Policy> Q;
  Q difference;
  Q term;
  assign_r(difference, *left[0], ROUND_NOT_NEEDED);
  for (unsigned i = 1; i < Left_Count; ++i) {
    assign_r(term, *left[i], ROUND_NOT_NEEDED);
    add_assign_r(difference, difference, term, ROUND_NOT_NEEDED);
  }
  for (unsigned i = 0; i < Right_Count; ++i) {
    assign_r(term, *right[i], ROUND_NOT_NEEDED);
    sub_assign_r(difference, difference, term, ROUND_NOT_NEEDED);
  }
  return difference < 0;
}

/*! \if Include_Implementation_Details
  \brief
  Compares exact short sums, accepting positive-infinite right addends.

  A positive-infinite original right addend makes the result true before sum
  arithmetic. Otherwise delegate to the finite directed filter and exact
  fallback. The cached overload requires the matching upward left sum and
  exactness flag; the other computes them here. Inputs remain unchanged.

  @satisfies PPL-SPEC-001635

  \endif

  \param left
  The left operand.
  \param right
  The right operand.
  \param lhs
  The left-hand side of the comparison or assignment.
  \param lhs_exact
  Whether the left-hand side is known exactly.
  \return
  \c true if the exact left sum is less than the admitted right sum; \c
  false otherwise.
*/
template <unsigned Left_Count, unsigned Right_Count, typename N>
bool
checked_sum_less(const N* const* left, const N* const* right,
                 const N& lhs, bool lhs_exact) {
  if (checked_sum_has_infinite_right<Left_Count, Right_Count>(left, right)) {
    return true;
  }
  return checked_finite_sum_less<Left_Count, Right_Count>
    (left, right, lhs, lhs_exact);
}

/*! \if Include_Implementation_Details
  \brief
  Compares exact short sums, accepting positive-infinite right addends.

  A positive-infinite original right addend makes the result true before sum
  arithmetic. Otherwise delegate to the finite directed filter and exact
  fallback. The cached overload requires the matching upward left sum and
  exactness flag; the other computes them here. Inputs remain unchanged.

  @satisfies PPL-SPEC-001635

  \endif

  \param left
  The left operand.
  \param right
  The right operand.
  \return
  \c true if the exact left sum is less than the admitted right sum; \c
  false otherwise.
*/
template <unsigned Left_Count, unsigned Right_Count, typename N>
bool
checked_sum_less(const N* const* left, const N* const* right) {
  if (checked_sum_has_infinite_right<Left_Count, Right_Count>(left, right)) {
    return true;
  }
  N lhs;
  const bool lhs_exact = checked_sum_assign<Left_Count>(lhs, left, ROUND_UP);
  return checked_finite_sum_less<Left_Count, Right_Count>
    (left, right, lhs, lhs_exact);
}

} // namespace Implementation

/*! \brief Writes raw character scalars as numeric tokens after integral
    promotion. Other exact and byte-authoritative floating formats retain
    their existing representations and stream prerequisites.

  \param s
  The stream to which the representation is written.
  \param t
  The value whose representation is written.
*/
/*!
    @satisfies PPL-SPEC-000571
    @satisfies PPL-SPEC-000572
    @satisfies PPL-SPEC-000574
*/
template <Native_Or_Checked_Number T>
void
ascii_dump(std::ostream& s, const T& t) {
  if constexpr (std::is_same<T, char>::value
                || std::is_same<T, signed char>::value
                || std::is_same<T, unsigned char>::value) {
    s << +t;
  }
  else if constexpr (std::numeric_limits<T>::is_exact) {
    // An exact data type: pretty printer is accurate.
    s << t;
  }
  else {
    // An inexact data type (probably floating point):
    // first dump its hexadecimal representation ...
    const std::ios::fmtflags old_flags = s.setf(std::ios::hex,
                                                std::ios::basefield);
    const unsigned char* p = reinterpret_cast<const unsigned char*>(&t);
    for (unsigned i = 0; i < sizeof(T); ++i) {
      s << std::setw(2) << std::setfill('0') << static_cast<unsigned>(p[i]);
    }
    s.flags(old_flags);
    // ... and then pretty print it for readability.
    s << " (" << t << ")";
  }
}

/*! \brief Reads raw character values through a sufficiently wide integer
    and rejects values outside the destination range before assignment.

    Signed parsing is used whenever it covers the character value range.
    A wider unsigned parser rejects a leading minus before extraction, so
    unsigned formatted-input wraparound cannot manufacture an in-range
    character. Ordinary stream flags and exception handling apply; no
    general destination or stream rollback is promised on failure. */
/*!
    @satisfies PPL-SPEC-000571
    @satisfies PPL-SPEC-000573
    @satisfies PPL-SPEC-000574

  \param s
  The stream from which the representation is read.
  \param t
  The destination value populated from the input stream.
  \return
  \c true if a complete valid representation was read; \c false otherwise.
*/
template <Native_Or_Checked_Number T>
bool
ascii_load(std::istream& s, T& t) {
  if constexpr (std::is_same<T, char>::value
                || std::is_same<T, signed char>::value
                || std::is_same<T, unsigned char>::value) {
    using Wide = typename std::conditional
      <(std::numeric_limits<T>::digits
        <= std::numeric_limits<long long>::digits),
       long long, unsigned long long>::type;
    if constexpr (!std::numeric_limits<Wide>::is_signed) {
      std::istream::sentry guard(s);
      if (!guard) {
        return false;
      }
      if (s.peek() == '-') {
        s.setstate(std::ios::failbit);
        return false;
      }
    }
    Wide value;
    if (!(s >> value)) {
      return false;
    }
    if ((value < static_cast<Wide>(std::numeric_limits<T>::min()))
        || (value > static_cast<Wide>(std::numeric_limits<T>::max()))) {
      s.setstate(std::ios::failbit);
      return false;
    }
    t = static_cast<T>(value);
    return true;
  }
  else if constexpr (std::numeric_limits<T>::is_exact) {
    // An exact data type: input from pretty printed version is accurate.
    s >> t;
    return !s.fail();
  }
  else {
    // An inexact data type (probably floating point):
    // first load its hexadecimal representation ...
    std::string str;
    if (!(s >> str) || (str.size() != (2*sizeof(T)))) {
      return false;
    }
    unsigned char* p = reinterpret_cast<unsigned char*>(&t);
    // Decode each nibble explicitly to accept either letter case and
    // reject invalid digits without relying on formatted extraction.
    // Binary digits encoded by one hexadecimal digit.
    constexpr unsigned int bits_per_hex_digit = 4;
    for (unsigned i = 0; i < sizeof(T); ++i) {
      unsigned byte_value = 0;
      for (unsigned j = 0; j < 2; ++j) {
        byte_value <<= bits_per_hex_digit;
        unsigned half_byte_value;
        // Interpret single hex character.
        switch (str[(2*i) + j]) {
        // -E> deliberate B.NOMAGICC :HEX_DIGITS These cases encode the hexadecimal digit values.
        case '0':
          half_byte_value = 0;
          break;
        case '1':
          half_byte_value = 1;
          break;
        case '2':
          half_byte_value = 2;
          break;
        case '3':
          half_byte_value = 3;
          break;
        case '4':
          half_byte_value = 4;
          break;
        case '5':
          half_byte_value = 5;
          break;
        case '6':
          half_byte_value = 6;
          break;
        case '7':
          half_byte_value = 7;
          break;
        case '8':
          half_byte_value = 8;
          break;
        case '9':
          half_byte_value = 9;
          break;
        case 'A':
        case 'a':
          half_byte_value = 10;
          break;
        case 'B':
        case 'b':
          half_byte_value = 11;
          break;
        case 'C':
        case 'c':
          half_byte_value = 12;
          break;
        case 'D':
        case 'd':
          half_byte_value = 13;
          break;
        case 'E':
        case 'e':
          half_byte_value = 14;
          break;
        case 'F':
        case 'f':
          half_byte_value = 15;
          break; // -E> L:HEX_DIGITS
        default:
          return false;
        }
        byte_value += half_byte_value;
      }
      PPL_ASSERT(byte_value <= 255);
      p[i] = static_cast<unsigned char>(byte_value);
    }
    // ... then read and discard pretty printed value.
    if (!(s >> str)) {
      return false;
    }
    const std::string::size_type sz = str.size();
    return (sz > 2) && (str[0] == '(') && (str[sz-1] == ')');
  }
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CHECKED_NUMBER_TEMPLATES_HH)
