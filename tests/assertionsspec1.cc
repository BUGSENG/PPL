/* Assertion, fatal-diagnostic and containment-copy tests.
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
#include <cerrno>
#include <cstdlib>
#include <sstream>
#include <string>
#if defined(__unix__) || defined(__APPLE__)
#include <csignal>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace {

/*!
  @verifies PPL-SPEC-001593
*/
struct Marker {};

/*!
  @verifies PPL-SPEC-000868
  @verifies PPL-SPEC-001591
  @verifies PPL-SPEC-001593
*/
Marker marker;

/* @verifies PPL-SPEC-001590
   @verifies PPL-SPEC-001591
   @verifies PPL-SPEC-001592 */
[[maybe_unused]] constexpr unsigned unreachable_line = __LINE__ + 9;

/*!
  @verifies PPL-SPEC-001590
  @verifies PPL-SPEC-001591
  @verifies PPL-SPEC-001592
*/
void
macro_unreachable() {
  PPL_UNREACHABLE_MSG("test marker");
}

/* @verifies PPL-SPEC-001590
   @verifies PPL-SPEC-001591
   @verifies PPL-SPEC-001592 */
[[maybe_unused]] constexpr unsigned assertion_line = __LINE__ + 9;

/*!
  @verifies PPL-SPEC-001590
  @verifies PPL-SPEC-001591
  @verifies PPL-SPEC-001592
*/
void
macro_assertion() {
  PPL_ASSERT(false);
}

#if defined(__unix__) || defined(__APPLE__)
/*!
  @verifies PPL-SPEC-001590
  @verifies PPL-SPEC-001591
  @verifies PPL-SPEC-001592
*/
bool
aborts(unsigned mode, const std::string& expected, bool exact = true) {
  int descriptors[2];
  if (pipe(descriptors) != 0) {
    return false;
  }
  std::cout.flush();
  std::cerr.flush();
  const pid_t child = fork();
  if (child < 0) {
    close(descriptors[0]);
    close(descriptors[1]);
    return false;
  }
  if (child == 0) {
    close(descriptors[0]);
    if (dup2(descriptors[1], STDERR_FILENO) < 0) {
      _exit(91);
    }
    close(descriptors[1]);
    const rlimit limit = {0, 0};
    if (setrlimit(RLIMIT_CORE, &limit) != 0) {
      _exit(92);
    }
    try {
      switch (mode) {
      case 0:
        ppl_unreachable();
      case 1:
        ppl_unreachable_msg("test marker", "fixture.cc", 17, "probe");
      case 2:
        ppl_assertion_failed("x == y", "fixture.cc", 19, "probe");
      case 3:
        macro_unreachable();
        break;
      case 4:
        macro_assertion();
        break;
#ifndef NDEBUG
      case 5:
        PPL_EXPECT(false);
        break;
      case 6:
        PPL_ASSERT_HEAVY(false);
        break;
      case 7:
        PPL_EXPECT_HEAVY(false);
        break;
      case 8:
        PPL_ASSERT((++Weightwatch_Traits::weight, true));
        break;
#endif
      }
    } catch (...) {
      _exit(93);
    }
    _exit(94);
  }
  close(descriptors[1]);
  std::string output;
  char buffer[512];
  for (;;) {
    const ssize_t count = read(descriptors[0], buffer, sizeof(buffer));
    if (count > 0) {
      output.append(buffer, static_cast<size_t>(count));
    } else if (count < 0 && errno == EINTR) {
      continue;
    } else {
      break;
    }
  }
  close(descriptors[0]);
  int status;
  pid_t waited;
  do {
    waited = waitpid(child, &status, 0);
  } while (waited < 0 && errno == EINTR);
  const bool message =
    exact ? output == expected : output.find(expected) != std::string::npos;
  return waited == child && WIFSIGNALED(status) &&
         WTERMSIG(status) == SIGABRT && message;
}
#endif

/*! @verifies PPL-SPEC-001590 */
bool
default_fatal_helpers_abort_with_exact_diagnostics() {
#if defined(__unix__) || defined(__APPLE__)
  return aborts(0, "") &&
         aborts(
           1,
           "fixture.cc:17: probe: Latent fault detected: test marker.\n") &&
         aborts(2, "fixture.cc:19: probe: Assertion `x == y' failed.\n");
#else
  nout << "Fatal-helper subprocess checks require POSIX process support.\n";
  return true;
#endif
}

/*! @verifies PPL-SPEC-001591
    @verifies PPL-SPEC-001592 */
bool
macro_failure_paths_use_the_selected_diagnostic_form() {
#if defined(__unix__) || defined(__APPLE__)
#ifdef NDEBUG
  return aborts(3, "");
#else
  return aborts(
           3,
           std::string(__FILE__) + ":" + std::to_string(unreachable_line) +
             ": macro_unreachable: Latent fault detected: test marker.\n") &&
         aborts(4, std::string(__FILE__) + ":" +
                     std::to_string(assertion_line) +
                     ": macro_assertion: Assertion `false' failed.\n") &&
         aborts(5, "Assertion `false' failed.", false) &&
         aborts(6, "Assertion `false' failed.", false) &&
         aborts(7, "Assertion `false' failed.", false) &&
         aborts(8, "PPL_ASSERT_HEAVY has to be used here", false);
#endif
#else
  nout << "Assertion subprocess checks require POSIX process support.\n";
  return true;
#endif
}

/* @verifies PPL-SPEC-000868
   @verifies PPL-SPEC-001591 */
[[maybe_unused]] bool
heavy_condition(unsigned& calls) {
  ++calls;
#ifndef NDEBUG
  if (!In_Assert::asserting()) {
    return false;
  }
#endif
  WEIGHT_ADD(7);
  return true;
}

/*!
  \brief Check throwing condition.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000868
  @verifies PPL-SPEC-001591
*/
[[maybe_unused]] bool
throwing_condition() {
  throw &marker;
}

/*! @verifies PPL-SPEC-001591
    @verifies PPL-SPEC-000868 */
bool
assertion_evaluation_and_heavy_scope_are_balanced() {
  unsigned calls = 0;
  const auto weight = Weightwatch_Traits::weight;
  PPL_ASSERT(++calls == 1);
  PPL_EXPECT(++calls == 2);
  PPL_ASSERT_HEAVY(heavy_condition(calls));
  PPL_EXPECT_HEAVY(heavy_condition(calls));
  bool caught = false;
  try {
    PPL_ASSERT_HEAVY(throwing_condition());
  } catch (const Marker* value) {
    caught = value == &marker;
  }
#ifndef NDEBUG
  return calls == 4 && caught && !In_Assert::asserting() &&
         Weightwatch_Traits::weight == weight;
#else
  return calls == 0 && !caught && Weightwatch_Traits::weight == weight;
#endif
}

/*!
  @verifies PPL-SPEC-001593
*/
struct Recording_Value {
  static unsigned live;
  static unsigned queries;
  int value;
  bool copy_throws = false;
  bool query_throws = false;
  mutable unsigned cache = 0;

  /*!
    @verifies PPL-SPEC-001593
  */
  explicit Recording_Value(int v) : value(v) {
    ++live;
  }

  /*!
    @verifies PPL-SPEC-001593
  */
  Recording_Value(const Recording_Value& x)
    : value(x.value), copy_throws(x.copy_throws),
      query_throws(x.query_throws), cache(x.cache) {
    if (copy_throws) {
      throw &marker;
    }
    ++live;
  }

  /*! \brief
    Remove this object from the fixture live-object count.

    @verifies PPL-SPEC-001593
  */
  ~Recording_Value() {
    --live;
  }

  /*!
    @verifies PPL-SPEC-001593
  */
  bool
  contains(const Recording_Value& y) const {
    ++queries;
    ++cache;
    ++y.cache;
    if (query_throws) {
      throw &marker;
    }
    return value >= y.value;
  }
};

unsigned Recording_Value::live = 0;
unsigned Recording_Value::queries = 0;

/*!
  @verifies PPL-SPEC-001593
*/
std::string
state(const C_Polyhedron& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*! @verifies PPL-SPEC-001593 */
bool
containment_copies_preserve_source_caches_and_release_resources() {
  const Variable a(0);
  C_Polyhedron x(1);
  x.add_constraint(a >= 0);
  x.add_constraint(a <= 1);
  C_Polyhedron inside(1), outside(1);
  inside.add_constraint(2 * a == 1);
  outside.add_constraint(a == 2);
  const std::string sx = state(x), si = state(inside), so = state(outside);
  if (!copy_contains(x, inside) || copy_contains(x, outside) ||
      state(x) != sx || state(inside) != si || state(outside) != so) {
    return false;
  }
  {
    Recording_Value left(3), right(2);
    const bool contained = copy_contains(left, right);
    if (!contained || Recording_Value::live != 2 || left.cache ||
        right.cache || Recording_Value::queries != 1) {
      return false;
    }
    left.query_throws = true;
    bool caught = false;
    try {
      (void)copy_contains(left, right);
    } catch (const Marker* value) {
      caught = value == &marker;
    }
    if (!caught || Recording_Value::live != 2 || left.cache || right.cache ||
        Recording_Value::queries != 2) {
      return false;
    }
    left.query_throws = false;
    left.copy_throws = true;
    caught = false;
    try {
      (void)copy_contains(left, right);
    } catch (const Marker* value) {
      caught = value == &marker;
    }
    if (!caught || Recording_Value::live != 2 || left.cache || right.cache ||
        Recording_Value::queries != 2) {
      return false;
    }
  }
  return Recording_Value::live == 0;
}
} // namespace

BEGIN_MAIN
DO_TEST(default_fatal_helpers_abort_with_exact_diagnostics);
DO_TEST(macro_failure_paths_use_the_selected_diagnostic_form);
DO_TEST(assertion_evaluation_and_heavy_scope_are_balanced);
DO_TEST(containment_copies_preserve_source_caches_and_release_resources);
END_MAIN
