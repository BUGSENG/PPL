/* Assertion-macro expression evaluation tests.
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

#include "ppl-config.h"
#include "assertions.hh"
#include "ppl_test.hh"
#include <cstring>

#if PPL_CXX_SUPPORTS_ATTRIBUTE_WEAK &&                                       \
  !(defined(__CYGWIN__) && defined(__x86_64__)) && !defined(__MINGW32__)
namespace {

/* @verifies PPL-SPEC-001590
   @verifies PPL-SPEC-001592 */
struct Diagnostic_Call {};

/*!
  @verifies PPL-SPEC-001590
  @verifies PPL-SPEC-001592
*/
unsigned expressions = 0;
/*!
  @verifies PPL-SPEC-001590
  @verifies PPL-SPEC-001592
*/
unsigned calls = 0;
/*!
  @verifies PPL-SPEC-001590
  @verifies PPL-SPEC-001592
*/
const char* message = nullptr;
/*!
  @verifies PPL-SPEC-001590
  @verifies PPL-SPEC-001592
*/
const char* file = nullptr;
/*!
  @verifies PPL-SPEC-001590
  @verifies PPL-SPEC-001592
*/
const char* function = nullptr;
/*!
  @verifies PPL-SPEC-001590
  @verifies PPL-SPEC-001592
*/
unsigned location = 0;

/* @verifies PPL-SPEC-001590
   @verifies PPL-SPEC-001592 */
[[maybe_unused]] const char*
text() {
  ++expressions;
  return "computed marker";
}
} // namespace
#if defined(__has_attribute)
#if __has_attribute(no_profile_instrument_function)
#define PPL_TEST_NO_PROFILE __attribute__((no_profile_instrument_function))
#endif
#endif
#ifndef PPL_TEST_NO_PROFILE
#define PPL_TEST_NO_PROFILE
#endif
/// @cond PPL_TEST_DIAGNOSTIC_REPLACEMENTS
namespace Parma_Polyhedra_Library {

// Strong test replacements exercise the documented weak-replacement
// interface. The default abort definitions are tested in assertionsspec1.cc.
// Exclude these replacements from profiling: identical library symbol names
// must not attribute replacement execution to the default abort bodies.
[[noreturn]] PPL_TEST_NO_PROFILE void
ppl_unreachable() {
  ++calls;
  throw Diagnostic_Call();
}

[[noreturn]] PPL_TEST_NO_PROFILE void
ppl_unreachable_msg(const char* msg, const char* path, unsigned line,
                    const char* fun) {
  ++calls;
  message = msg;
  file = path;
  location = line;
  function = fun;
  throw Diagnostic_Call();
}
} // namespace Parma_Polyhedra_Library

/// @endcond
namespace {

/*! @verifies PPL-SPEC-001590
    @verifies PPL-SPEC-001592 */
bool
unreachable_macro_evaluates_only_the_selected_message() {
  [[maybe_unused]] constexpr unsigned line = __LINE__ + 3;
  bool caught = false;
  try {
    PPL_UNREACHABLE_MSG(text());
  } catch (const Diagnostic_Call&) {
    caught = true;
  }
  if (!caught || calls != 1) {
    return false;
  }
#ifdef NDEBUG
  if (expressions != 0 || message || file || function || location) {
    return false;
  }
#else
  if (expressions != 1 || std::strcmp(message, "computed marker") ||
      std::strcmp(file, __FILE__) || location != line ||
      std::strcmp(function, __func__)) {
    return false;
  }
#endif
  caught = false;
  try {
    PPL_UNREACHABLE;
  } catch (const Diagnostic_Call&) {
    caught = true;
  }
  if (!caught || calls != 2) {
    return false;
  }
#ifndef NDEBUG
  if (std::strcmp(message, "unreachable")) {
    return false;
  }
#endif
  return true;
}
} // namespace
#else
namespace {

/*! @verifies PPL-SPEC-001590
    @verifies PPL-SPEC-001592 */
bool
unreachable_macro_evaluates_only_the_selected_message() {
  nout
    << "Weak diagnostic replacement is unavailable in this configuration.\n";
  return true;
}
} // namespace
#endif
BEGIN_MAIN
DO_TEST(unreachable_macro_evaluates_only_the_selected_message);
END_MAIN
