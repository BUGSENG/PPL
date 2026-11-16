/* C integers info.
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

#ifndef PPL_C_INTEGER_HH
#define PPL_C_INTEGER_HH 1

#include <limits>
#include <type_traits>

namespace Parma_Polyhedra_Library {

/*! @satisfies PPL-SPEC-000577
    @satisfies PPL-SPEC-001709 */
template <typename T>
struct C_Integer : public std::false_type {};

/*! @satisfies PPL-SPEC-000577
    @satisfies PPL-SPEC-001709 */
template <>
struct C_Integer<char> : public std::true_type {
#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
  static constexpr bool is_signed = true;
#else
  static constexpr bool is_signed = false;
#endif
  typedef void smaller_type;
  typedef void smaller_signed_type;
  typedef void smaller_unsigned_type;
#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
  typedef unsigned char other_type;
#else
  typedef signed char other_type;
#endif
  static constexpr char min
    = (std::numeric_limits<char>::min)();
  static constexpr char max
    = (std::numeric_limits<char>::max)();
};

/*! @satisfies PPL-SPEC-000577
    @satisfies PPL-SPEC-001709 */
template <>
struct C_Integer<signed char> : public std::true_type {
  static constexpr bool is_signed = true;
  typedef void smaller_type;
  typedef void smaller_signed_type;
  typedef void smaller_unsigned_type;
  typedef unsigned char other_type;
  static constexpr signed char min
    = (std::numeric_limits<signed char>::min)();
  static constexpr signed char max
    = (std::numeric_limits<signed char>::max)();
};

/*! @satisfies PPL-SPEC-000577
    @satisfies PPL-SPEC-001709 */
template <>
struct C_Integer<signed short> : public std::true_type {
  static constexpr bool is_signed = true;
  typedef signed char smaller_type;
  typedef signed char smaller_signed_type;
  typedef unsigned char smaller_unsigned_type;
  typedef unsigned short other_type;
  static constexpr signed short min
    = (std::numeric_limits<signed short>::min)();
  static constexpr signed short max
    = (std::numeric_limits<signed short>::max)();
};

/*! @satisfies PPL-SPEC-000577
    @satisfies PPL-SPEC-001709 */
template <>
struct C_Integer<signed int> : public std::true_type {
  static constexpr bool is_signed = true;
  typedef signed short smaller_type;
  typedef signed short smaller_signed_type;
  typedef unsigned short smaller_unsigned_type;
  typedef unsigned int other_type;
  static constexpr signed int min
    = (std::numeric_limits<signed int>::min)();
  static constexpr signed int max
    = (std::numeric_limits<signed int>::max)();
};

/*! @satisfies PPL-SPEC-000577
    @satisfies PPL-SPEC-001709 */
template <>
struct C_Integer<signed long> : public std::true_type {
  static constexpr bool is_signed = true;
  typedef signed int smaller_type;
  typedef signed int smaller_signed_type;
  typedef unsigned int smaller_unsigned_type;
  typedef unsigned long other_type;
  static constexpr signed long min
    = (std::numeric_limits<signed long>::min)();
  static constexpr signed long max
    = (std::numeric_limits<signed long>::max)();
};

/*! @satisfies PPL-SPEC-000577
    @satisfies PPL-SPEC-001709 */
template <>
struct C_Integer<signed long long> : public std::true_type {
  static constexpr bool is_signed = true;
  typedef signed long smaller_type;
  typedef signed long smaller_signed_type;
  typedef unsigned long smaller_unsigned_type;
  typedef unsigned long long other_type;
  static constexpr signed long long min
    = (std::numeric_limits<signed long long>::min)();
  static constexpr signed long long max
    = (std::numeric_limits<signed long long>::max)();
};

/*! @satisfies PPL-SPEC-000577
    @satisfies PPL-SPEC-001709 */
template <>
struct C_Integer<unsigned char> : public std::true_type {
  static constexpr bool is_signed = false;
  typedef void smaller_type;
  typedef void smaller_signed_type;
  typedef void smaller_unsigned_type;
  typedef signed char other_type;
  static constexpr unsigned char min
    = (std::numeric_limits<unsigned char>::min)();
  static constexpr unsigned char max
    = (std::numeric_limits<unsigned char>::max)();
};

/*! @satisfies PPL-SPEC-000577
    @satisfies PPL-SPEC-001709 */
template <>
struct C_Integer<unsigned short> : public std::true_type {
  static constexpr bool is_signed = false;
  typedef unsigned char smaller_type;
  typedef signed char smaller_signed_type;
  typedef unsigned char smaller_unsigned_type;
  typedef signed short other_type;
  static constexpr unsigned short min
    = (std::numeric_limits<unsigned short>::min)();
  static constexpr unsigned short max
    = (std::numeric_limits<unsigned short>::max)();
};

/*! @satisfies PPL-SPEC-000577
    @satisfies PPL-SPEC-001709 */
template <>
struct C_Integer<unsigned int> : public std::true_type {
  static constexpr bool is_signed = false;
  typedef unsigned short smaller_type;
  typedef signed short smaller_signed_type;
  typedef unsigned short smaller_unsigned_type;
  typedef signed int other_type;
  static constexpr unsigned int min
    = (std::numeric_limits<unsigned int>::min)();
  static constexpr unsigned int max
    = (std::numeric_limits<unsigned int>::max)();
};

/*! @satisfies PPL-SPEC-000577
    @satisfies PPL-SPEC-001709 */
template <>
struct C_Integer<unsigned long> : public std::true_type {
  static constexpr bool is_signed = false;
  typedef unsigned int smaller_type;
  typedef signed int smaller_signed_type;
  typedef unsigned int smaller_unsigned_type;
  typedef signed long other_type;
  static constexpr unsigned long min
    = (std::numeric_limits<unsigned long>::min)();
  static constexpr unsigned long max
    = (std::numeric_limits<unsigned long>::max)();
};

/*! @satisfies PPL-SPEC-000577
    @satisfies PPL-SPEC-001709 */
template <>
struct C_Integer<unsigned long long> : public std::true_type {
  static constexpr bool is_signed = false;
  typedef unsigned long smaller_type;
  typedef signed long smaller_signed_type;
  typedef unsigned long smaller_unsigned_type;
  typedef signed long long other_type;
  static constexpr unsigned long long min
    = (std::numeric_limits<unsigned long long>::min)();
  static constexpr unsigned long long max
    = (std::numeric_limits<unsigned long long>::max)();
};

/*! @satisfies PPL-SPEC-000577 Classifies PPL's native integer family. */
template <typename T>
concept C_Integer_Type = bool(C_Integer<T>::value);

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_C_INTEGER_HH)
