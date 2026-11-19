/* Controlled unavailable-platform watchdog contracts.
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
#ifndef PPL_WATCHDOG_MISSING_FEATURE
#define PPL_WATCHDOG_MISSING_FEATURE 0
#endif
#if PPL_WATCHDOG_MISSING_FEATURE == 0
#undef PPL_HAVE_DECL_SETITIMER
#define PPL_HAVE_DECL_SETITIMER 0
#elif PPL_WATCHDOG_MISSING_FEATURE == 1
#undef PPL_HAVE_DECL_SIGACTION
#define PPL_HAVE_DECL_SIGACTION 0
#else
#undef PPL_HAVE_PTHREAD_SIGMASK
#define PPL_HAVE_PTHREAD_SIGMASK 0
#endif
#include "Watchdog_defs.hh"
#include <climits>
#include <iostream>
#include <stdexcept>
#include <type_traits>
namespace PPL = Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000871
  @verifies PPL-SPEC-000872
  @verifies PPL-SPEC-000873
  @verifies PPL-SPEC-000874
*/
unsigned calls = 0;

/*!
  @verifies PPL-SPEC-000871
  @verifies PPL-SPEC-000872
  @verifies PPL-SPEC-000873
  @verifies PPL-SPEC-000874
*/
void
callback() {
  ++calls;
}

/* @verifies PPL-SPEC-000871
   @verifies PPL-SPEC-000872
   @verifies PPL-SPEC-000873
   @verifies PPL-SPEC-000874 */
struct Flag {
  mutable unsigned queries = 0;

  /* @verifies PPL-SPEC-000871
     @verifies PPL-SPEC-000872 */
  int
  priority() const {
    ++queries;
    return 1;
  }
};
template <class T>
concept Has_Initialize = requires { T::initialize(); };

/*! @verifies PPL-SPEC-000871 Checks each controlled missing-capability
   configuration and both unavailable constructor forms.
    @verifies PPL-SPEC-000872 Checks flag/holder objects remain unmodified on
   unavailable construction.
    @verifies PPL-SPEC-000873 Checks unavailable construction does not invoke
   callbacks.
    @verifies PPL-SPEC-000874 Checks unavailable-configuration logic_error
   precedence over duration validation.
*/
bool
unavailable_watchdogs_reject_without_notification() {
  static_assert(!Has_Initialize<PPL::Watchdog>);
  static_assert(std::is_nothrow_destructible<PPL::Watchdog>::value);
  Flag old, flag;
  const Flag* volatile holder = &old;
  for (long duration : {LONG_MIN, -1L, 0L, 1L, 100L, LONG_MAX}) {
    bool caught = false;
    try {
      PPL::Watchdog watchdog(duration, callback);
    } catch (const std::invalid_argument&) {
    } catch (const std::logic_error& error) {
      caught = error.what()[0] != '\0';
    }
    if (!caught || calls || holder != &old || old.queries || flag.queries) {
      return false;
    }
    caught = false;
    try {
      PPL::Watchdog watchdog(duration, holder, flag);
    } catch (const std::invalid_argument&) {
    } catch (const std::logic_error& error) {
      caught = error.what()[0] != '\0';
    }
    if (!caught || calls || holder != &old || old.queries || flag.queries) {
      return false;
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the watchdogunavailablespec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000871
  @verifies PPL-SPEC-000872
  @verifies PPL-SPEC-000873
  @verifies PPL-SPEC-000874
*/
int
main() {
  const bool result = unavailable_watchdogs_reject_without_notification();
  if (!result) {
    std::cerr << "Unavailable watchdog contract failed.\n";
  }
  return result ? 0 : 1;
}
