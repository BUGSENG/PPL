/* Implementation of PPL assert-like macros.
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

#ifndef PPL_ASSERT_HH
#define PPL_ASSERT_HH 1

// The PPL_UNREACHABLE_MSG macro flags a program point as unreachable.
// Argument `msg_' is added to output when assertions are turned on.
#if defined(NDEBUG)
/*! @satisfies PPL-SPEC-001592 */
#define PPL_UNREACHABLE_MSG(msg_) Parma_Polyhedra_Library::ppl_unreachable()
#else
/*! @satisfies PPL-SPEC-001592 */
#define PPL_UNREACHABLE_MSG(msg_) Parma_Polyhedra_Library:: \
  ppl_unreachable_msg(msg_, __FILE__, __LINE__, __func__)
#endif

// The PPL_UNREACHABLE macro flags a program point as unreachable.
/*! @satisfies PPL-SPEC-001592 */
#define PPL_UNREACHABLE PPL_UNREACHABLE_MSG("unreachable")

// The PPL_ASSERTION_FAILED macro is used to output a message after
// an assertion failure and then cause program termination.
// (It is meant to be used only when assertions are turned on.)
#define PPL_ASSERTION_FAILED(msg_) Parma_Polyhedra_Library:: \
  ppl_assertion_failed(msg_, __FILE__, __LINE__, __func__)

// Helper macro PPL_ASSERT_IMPL_: do not use it directly.
#if defined(NDEBUG)
/*! @satisfies PPL-SPEC-001591 */
#define PPL_ASSERT_IMPL_(cond_) ((void) 0)
#else
#define PPL_STRING_(s) #s
/*! @satisfies PPL-SPEC-001591 */
#define PPL_ASSERT_IMPL_(cond_) \
  ((cond_) ? (void) 0 : PPL_ASSERTION_FAILED(PPL_STRING_(cond_)))
#endif


// Non zero to detect use of PPL_ASSERT instead of PPL_ASSERT_HEAVY
// Note: flag does not affect code built with NDEBUG defined.
#define PPL_DEBUG_PPL_ASSERT 1

// The PPL_ASSERT macro states that Boolean condition cond_ should hold.
// This is meant to replace uses of C assert().
#if defined(NDEBUG) || (!PPL_DEBUG_PPL_ASSERT)
/*! @satisfies PPL-SPEC-001591 */
#define PPL_ASSERT(cond_) PPL_ASSERT_IMPL_(cond_)
#else
// Note: here we have assertions enabled and PPL_DEBUG_PPL_ASSERT is 1.
// Check if the call to PPL_ASSERT should be replaced by PPL_ASSERT_HEAVY
// (i.e., if the former may interfere with computational weights).
/*! @satisfies PPL-SPEC-001591 */
#define PPL_ASSERT(cond_)                                         \
  do {                                                            \
    typedef Parma_Polyhedra_Library::Weightwatch_Traits W_Traits; \
    W_Traits::Threshold old_weight_ = W_Traits::weight;           \
    PPL_ASSERT_IMPL_(cond_);                                      \
    PPL_ASSERT_IMPL_(old_weight_ == W_Traits::weight              \
                     && "PPL_ASSERT_HEAVY has to be used here");  \
  } while (false)
#endif // !defined(NDEBUG) && PPL_DEBUG_PPL_ASSERT


// Macro PPL_ASSERT_HEAVY is meant to be used when the evaluation of
// the assertion may change computational weights (via WEIGHT_ADD).
#if defined(NDEBUG)
/*! @satisfies PPL-SPEC-001591 */
#define PPL_ASSERT_HEAVY(cond_) PPL_ASSERT_IMPL_(cond_)
#else
/*! @satisfies PPL-SPEC-001591 */
#define PPL_ASSERT_HEAVY(cond_)                                 \
  do {                                                          \
    Parma_Polyhedra_Library::In_Assert guard;                   \
    PPL_ASSERT_IMPL_(cond_);                                    \
  } while (false)
#endif // !defined(NDEBUG)


// Macro PPL_EXPECT (resp., PPL_EXPECT_HEAVY) should be used rather than
// PPL_ASSERT (resp., PPL_ASSERT_HEAVY) when the condition is assumed to
// hold but it is not under library control (typically, it depends on
// user provided input).
/*! @satisfies PPL-SPEC-001591 */
#define PPL_EXPECT(cond_) PPL_ASSERT(cond_)
/*! @satisfies PPL-SPEC-001591 */
#define PPL_EXPECT_HEAVY(cond_) PPL_ASSERT_HEAVY(cond_)


namespace Parma_Polyhedra_Library {

// Note: __attribute__((weak)) does not work on 64-bit Cygwin.
// See https://trac.sagemath.org/ticket/16152 and links therein.
// It also does not work on MinGW.
#if PPL_CXX_SUPPORTS_ATTRIBUTE_WEAK \
  && !(defined(__CYGWIN__) && defined(__x86_64__)) \
  && !defined(__MINGW32__)
#define PPL_WEAK_NORETURN __attribute__((weak, noreturn))
#else
#define PPL_WEAK_NORETURN __attribute__((noreturn))
#endif

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Helper function causing program termination by calling \c abort.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
[[noreturn]] void ppl_unreachable();

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Helper function printing message on \c std::cerr and causing program
  termination by calling \c abort.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
[[noreturn]] void ppl_unreachable_msg(const char* msg,
                         const char* file, unsigned int line,
                         const char* function);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Helper function printing an assertion failure message on \c std::cerr
  and causing program termination by calling \c abort.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
[[noreturn]] void ppl_assertion_failed(const char* assertion_text,
                          const char* file, unsigned int line,
                          const char* function);


#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Returns \c true if and only if \p x_copy contains \p y_copy.

  \note
  This is a helper function for debugging purposes, to be used in assertions.
  The two arguments are meant to be passed by value, i.e., <em>copied</em>,
  so that their representations will not be affected by the containment check.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-001593 */
template <typename T>
bool copy_contains(T x_copy, T y_copy) {
  return x_copy.contains(y_copy);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_ASSERT_HH)
