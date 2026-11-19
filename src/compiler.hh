/* C++ compiler related stuff.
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

#ifndef PPL_COMPILER_HH
#define PPL_COMPILER_HH 1

#include <cstddef>
#include <climits>
#include <cassert>
#include <bit>
#include <type_traits>

// Select each operation independently in the consuming compiler. Defining
// PPL_DISABLE_INTEGER_OVERFLOW_BUILTINS exercises the original arithmetic.
#if !defined(PPL_DISABLE_INTEGER_OVERFLOW_BUILTINS)
# if defined(__has_builtin)
#  if __has_builtin(__builtin_add_overflow)
#   define PPL_HAVE_BUILTIN_ADD_OVERFLOW 1
#  endif
#  if __has_builtin(__builtin_sub_overflow)
#   define PPL_HAVE_BUILTIN_SUB_OVERFLOW 1
#  endif
#  if __has_builtin(__builtin_mul_overflow)
#   define PPL_HAVE_BUILTIN_MUL_OVERFLOW 1
#  endif
# endif
#endif
#ifndef PPL_HAVE_BUILTIN_ADD_OVERFLOW
# define PPL_HAVE_BUILTIN_ADD_OVERFLOW 0
#endif
#ifndef PPL_HAVE_BUILTIN_SUB_OVERFLOW
# define PPL_HAVE_BUILTIN_SUB_OVERFLOW 0
#endif
#ifndef PPL_HAVE_BUILTIN_MUL_OVERFLOW
# define PPL_HAVE_BUILTIN_MUL_OVERFLOW 0
#endif

// Keep compiler availability separate from checked-arithmetic selection.
// On i386, changed kernel placement regressed unchanged PIE operations.
// Preserve its established checked code; raw overflow primitives remain usable.
#if defined(__i386__)
# define PPL_USE_CHECKED_INTEGER_OVERFLOW_BUILTINS 0
#else
# define PPL_USE_CHECKED_INTEGER_OVERFLOW_BUILTINS 1
#endif

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  No-op macro that allows to avoid unused variable warnings from
  the compiler.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
#define PPL_USED(v) (void)(v)

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Compiler-specific memory observation, with an unused-argument fallback.

  GNU-compatible compilers observe the argument through a read/write memory
  operand. The fallback only marks the argument used.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
    @satisfies PPL-SPEC-001637
*/
template <typename T>
inline void
PPL_CC_FLUSH(const T& x) {
#if defined(__GNUC__)
  __asm__ __volatile__ ("" : "+m" (const_cast<T&>(x)));
#else
  // This fallback only marks the argument used.
  PPL_USED(x);
#endif
}

#ifndef PPL_SUPPRESS_UNINIT_WARNINGS
#define PPL_SUPPRESS_UNINIT_WARNINGS 1
#endif

#ifndef PPL_SUPPRESS_UNINITIALIZED_WARNINGS
#define PPL_SUPPRESS_UNINITIALIZED_WARNINGS 1
#endif

#if PPL_SUPPRESS_UNINITIALIZED_WARNINGS
#define PPL_UNINITIALIZED(type, name)                                   \
  PPL_U(type) PPL_U(name)                                               \
  = std::type_identity_t<PPL_U(type)>()
#else
#define PPL_UNINITIALIZED(type, name)           \
  PPL_U(type) name
#endif

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Converts native object-byte sizes to the storage-bit widths used by
    native bit scans and checked power-of-two guards.
  \param size Object size in C++ bytes.
  \return Value of the specified query or construction.
  @satisfies PPL-SPEC-001630
  @satisfies PPL-SPEC-000837
*/
#endif
/* @satisfies PPL-SPEC-001630
   @satisfies PPL-SPEC-000837 */
constexpr std::size_t
sizeof_to_bits(const std::size_t size) noexcept {
  return size * static_cast<std::size_t>(CHAR_BIT);
}

// Keep nonzero GNU intrinsics: standard zero handling can add instructions.
// Other compilers use the standard library instead of fixed-width kernels.
/*!
    @satisfies PPL-SPEC-001630
*/
inline unsigned int
clz(unsigned int u) {
  assert(u != 0);
#if defined(__GNUC__) && !defined(PPL_TEST_PORTABLE_BITS)
  return static_cast<unsigned int>(__builtin_clz(u));
#else
  return static_cast<unsigned int>(std::countl_zero(u));
#endif
}

/*!
    @satisfies PPL-SPEC-001630
*/
inline unsigned int
clz(unsigned long ul) {
  assert(ul != 0);
#if defined(__GNUC__) && !defined(PPL_TEST_PORTABLE_BITS)
  return static_cast<unsigned int>(__builtin_clzl(ul));
#else
  return static_cast<unsigned int>(std::countl_zero(ul));
#endif
}

/*!
    @satisfies PPL-SPEC-001630
*/
inline unsigned int
clz(unsigned long long ull) {
  assert(ull != 0);
#if defined(__GNUC__) && !defined(PPL_TEST_PORTABLE_BITS)
  return static_cast<unsigned int>(__builtin_clzll(ull));
#else
  return static_cast<unsigned int>(std::countl_zero(ull));
#endif
}


/*!
    @satisfies PPL-SPEC-001630
*/
inline unsigned int
ctz(unsigned int u) {
  assert(u != 0);
#if defined(__GNUC__) && !defined(PPL_TEST_PORTABLE_BITS)
  return static_cast<unsigned int>(__builtin_ctz(u));
#else
  return static_cast<unsigned int>(std::countr_zero(u));
#endif
}

/*!
    @satisfies PPL-SPEC-001630
*/
inline unsigned int
ctz(unsigned long ul) {
  assert(ul != 0);
#if defined(__GNUC__) && !defined(PPL_TEST_PORTABLE_BITS)
  return static_cast<unsigned int>(__builtin_ctzl(ul));
#else
  return static_cast<unsigned int>(std::countr_zero(ul));
#endif
}

/*!
    @satisfies PPL-SPEC-001630
*/
inline unsigned int
ctz(unsigned long long ull) {
  assert(ull != 0);
#if defined(__GNUC__) && !defined(PPL_TEST_PORTABLE_BITS)
  return static_cast<unsigned int>(__builtin_ctzll(ull));
#else
  return static_cast<unsigned int>(std::countr_zero(ull));
#endif
}

} // namespace Parma_Polyhedra_Library

#define FALLTHROUGH [[fallthrough]]

#endif // !defined(PPL_COMPILER_HH)
