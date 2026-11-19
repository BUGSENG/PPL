/* Standalone fatal-range controls for watchdog interval values.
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
#include "Time_defs.hh"
#include "throw_on_allocation.hh"
#include <cerrno>
#include <climits>
#include <csignal>
#include <exception>
#include <iostream>

#if defined(__unix__) || defined(__APPLE__)
#include <sys/wait.h>
#include <unistd.h>
namespace Watchdog_Test_Library = Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000823
  @verifies PPL-SPEC-000827
  @verifies PPL-SPEC-000829
*/
bool
check(bool condition, const char* description) {
  if (!condition) {
    std::cerr << description << '\n';
  }
  return condition;
}

/* @verifies PPL-SPEC-000823
   @verifies PPL-SPEC-000827
   @verifies PPL-SPEC-000829 */
class Fail_Allocation {
public:
  /* @verifies PPL-SPEC-000823
     @verifies PPL-SPEC-000827
     @verifies PPL-SPEC-000829 */
  explicit Fail_Allocation(long successful_allocations) {
    Test_Allocation::countdown = successful_allocations;
  }

  /* @verifies PPL-SPEC-000823
     @verifies PPL-SPEC-000827
     @verifies PPL-SPEC-000829 */
  ~Fail_Allocation() {
    Test_Allocation::countdown = -1;
  }
};

/*!
  @verifies PPL-SPEC-000823
  @verifies PPL-SPEC-000827
  @verifies PPL-SPEC-000829
*/
void
time_overflow_abort(int) {
  // This abort is raised synchronously by direct modeled arithmetic.
  _exit(Test_Allocation::countdown == 0 ? 85 : 86);
}

/*!
  @verifies PPL-SPEC-000823
  @verifies PPL-SPEC-000827
  @verifies PPL-SPEC-000829
*/
bool
fatal_time_overflow(int operation) {
  std::cout.flush();
  std::cerr.flush();
  const pid_t child = fork();
  if (child == -1) {
    return check(false, "cannot fork the time-overflow control");
  }
  if (child == 0) {
    std::set_terminate([]() {
      _exit(87);
    });
    if (std::signal(SIGABRT, time_overflow_abort) == SIG_ERR) {
      _exit(88);
    }
    using Watchdog_Test_Library::Implementation::Watchdog::Time;
    Fail_Allocation allocation(0);
    try {
      if (operation == 0) {
        const Time normalized(LONG_MAX, 1000000);
        (void)normalized;
      } else if (operation == 1) {
        const Time sum = Time(LONG_MAX, 0) + Time(1, 0);
        (void)sum;
      } else {
        const Time sum = Time(LONG_MAX, 999999) + Time(0, 1);
        (void)sum;
      }
    } catch (...) {
      _exit(89);
    }
    _exit(90);
  }
  int status;
  pid_t waited;
  do {
    waited = waitpid(child, &status, 0);
  } while (waited == -1 && errno == EINTR);
  return check(waited == child && WIFEXITED(status) &&
                 WEXITSTATUS(status) == 85,
               "unrepresentable time did not abort without allocation");
}

/*! @verifies PPL-SPEC-000823 Checks synchronous abort without allocation or
   C++ exception for excessive normalization and both addition-overflow forms.
    @verifies PPL-SPEC-000827
    @verifies PPL-SPEC-000829
*/
bool
fatal_time_arithmetic_overflow_calls_terminate() {
  return fatal_time_overflow(0) && fatal_time_overflow(1) &&
         fatal_time_overflow(2);
}

} // namespace

/*!
  \brief Run the timedeathlegacy1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000823
  @verifies PPL-SPEC-000827
  @verifies PPL-SPEC-000829
*/
int
main() {
  return fatal_time_arithmetic_overflow_calls_terminate() ? 0 : 1;
}
#else
int
main() {
  return 77;
}
#endif
