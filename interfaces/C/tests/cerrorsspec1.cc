/* C interface error propagation and timer ownership contracts.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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
#include "ppl_c_implementation_common_defs.hh"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
#include <sys/time.h>
#endif

using namespace Parma_Polyhedra_Library;
using namespace Parma_Polyhedra_Library::Interfaces::C;

namespace {

/* @verifies PPL-SPEC-001516 */
bool fail_new = false;
/* @verifies PPL-SPEC-001516 */
bool fail_strdup = false;
/* @verifies PPL-SPEC-001516 */
unsigned notifications = 0;
/* @verifies PPL-SPEC-001516 */
int notified = 0;

#define CHECK(c)                                                             \
  do {                                                                       \
    if (!(c)) {                                                              \
      std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #c);           \
      std::abort();                                                          \
    }                                                                        \
  } while (false)
#define OK(c) CHECK((c) == 0)

/* @verifies PPL-SPEC-001516 */
void
handler(ppl_enum_error_code code, const char* description) {
  CHECK(description != nullptr && *description != '\0');
  ++notifications;
  notified = code;
  // A client handler must not destroy errno supplied by a direct I/O failure.
  errno = EDOM;
}

/* @verifies PPL-SPEC-001516 */
const char*
failed_formatter(ppl_dimension_type) {
  errno = EIO;
  return nullptr;
}
} // namespace

// Fail one allocation and disable injection before the error handler runs.
/* @verifies PPL-SPEC-001516 */
void*
operator new(std::size_t n) {
  if (fail_new) {
    fail_new = false;
    throw std::bad_alloc();
  }
  if (void* p = std::malloc(n != 0 ? n : 1)) {
    return p;
  }
  throw std::bad_alloc();
}

/* @verifies PPL-SPEC-001516 */
void*
operator new[](std::size_t n) {
  return ::operator new(n);
}
/* @verifies PPL-SPEC-001516 */
#if defined(__GNUC__)
__attribute__((__noinline__))
#endif
void
operator delete(void* p) noexcept {
  std::free(p);
}

/* @verifies PPL-SPEC-001516 */
void
operator delete[](void* p) noexcept {
  ::operator delete(p);
}
/* @verifies PPL-SPEC-001516 */
void
operator delete(void* p, std::size_t) noexcept {
  ::operator delete(p);
}

/* @verifies PPL-SPEC-001516 */
void
operator delete[](void* p, std::size_t) noexcept {
  ::operator delete(p);
}

extern "C" /* @verifies PPL-SPEC-001516 */ char*
strdup(const char* s) noexcept(noexcept(::strdup(s))) {
  if (fail_strdup) {
    fail_strdup = false;
    errno = ENOMEM;
    return nullptr;
  }
  const std::size_t n = std::strlen(s) + 1;
  char* const p = static_cast<char*>(std::malloc(n));
  if (p != nullptr) {
    std::memcpy(p, s, n);
  }
  return p;
}

namespace {

/*! @verifies PPL-SPEC-001516
 */
int
translated_exception(unsigned which) try {
  switch (which) {
  case 0:
    throw std::bad_alloc();
  case 1:
    throw std::invalid_argument("invalid argument");
  case 2:
    throw std::domain_error("domain error");
  case 3:
    throw std::length_error("length error");
  case 4:
    throw std::logic_error("logic error");
  case 5:
    throw std::overflow_error("overflow error");
  case 6:
    throw std::runtime_error("runtime error");
  case 7:
    throw std::exception();
  default:
    throw 1;
  }
}

CATCH_ALL

/*! @verifies PPL-SPEC-001516
 */
void
exception_categories() {
  const int expected[] = {
    PPL_ERROR_OUT_OF_MEMORY,   PPL_ERROR_INVALID_ARGUMENT,
    PPL_ERROR_DOMAIN_ERROR,    PPL_ERROR_LENGTH_ERROR,
    PPL_ERROR_LOGIC_ERROR,     PPL_ARITHMETIC_OVERFLOW,
    PPL_ERROR_INTERNAL_ERROR,  PPL_ERROR_UNKNOWN_STANDARD_EXCEPTION,
    PPL_ERROR_UNEXPECTED_ERROR};
  for (unsigned i = 0; i != sizeof(expected) / sizeof(expected[0]); ++i) {
    notifications = 0;
    CHECK(translated_exception(i) == expected[i]);
    CHECK(notifications == 1 && notified == expected[i]);
  }
  OK(ppl_set_error_handler(nullptr));
  notifications = 0;
  CHECK(translated_exception(1) == PPL_ERROR_INVALID_ARGUMENT);
  CHECK(notifications == 0);
  OK(ppl_set_error_handler(handler));
}

/*! @verifies PPL-SPEC-001516
    @verifies PPL-SPEC-001519
    @verifies PPL-SPEC-001520
    @verifies PPL-SPEC-001522
*/
void
formatter_failures() {
  ppl_io_variable_output_function_type* previous;
  OK(ppl_io_get_variable_output_function(&previous));
  OK(ppl_io_set_variable_output_function(failed_formatter));
  char* text = nullptr;
  notifications = 0;
  CHECK(ppl_io_asprint_variable(&text, 0) == PPL_STDIO_ERROR);
  CHECK(text == nullptr && notifications == 1 && notified == PPL_STDIO_ERROR);
  CHECK(errno == EIO);
  notifications = 0;
  CHECK(ppl_io_print_variable(0) == PPL_STDIO_ERROR);
  CHECK(notifications == 1 && notified == PPL_STDIO_ERROR && errno == EIO);
  FILE* const file = std::tmpfile();
  CHECK(file != nullptr);
  notifications = 0;
  CHECK(ppl_io_fprint_variable(file, 0) == PPL_STDIO_ERROR);
  CHECK(notifications == 1 && notified == PPL_STDIO_ERROR && errno == EIO);
  CHECK(std::fclose(file) == 0);

  mpz_class one(1);
  ppl_Coefficient_t c;
  ppl_Linear_Expression_t e;
  OK(ppl_new_Coefficient_from_mpz_t(&c, one.get_mpz_t()));
  OK(ppl_new_Linear_Expression_with_dimension(&e, 1));
  OK(ppl_Linear_Expression_add_to_coefficient(e, 0, c));
  notifications = 0;
  CHECK(ppl_io_asprint_Linear_Expression(&text, e) == PPL_STDIO_ERROR);
  CHECK(text == nullptr && notifications == 1 && notified == PPL_STDIO_ERROR);
  CHECK(errno == EIO);
  OK(ppl_io_set_variable_output_function(previous));
  notifications = 0;
  fail_strdup = true;
  const int status = ppl_io_asprint_Linear_Expression(&text, e);
  if (!fail_strdup) {
    CHECK(status == PPL_ERROR_OUT_OF_MEMORY && text == nullptr);
    CHECK(notifications == 1 && notified == status && errno == ENOMEM);
  } else {
    fail_strdup = false;
    CHECK(status == 0 && text != nullptr && notifications == 0);
    std::free(text);
  }
  FILE* const invalid = std::tmpfile();
  CHECK(invalid != nullptr);
  CHECK(std::fputs("invalid expression", invalid) >= 0);
  std::rewind(invalid);
  notifications = 0;
  CHECK(ppl_Linear_Expression_ascii_load(e, invalid) == PPL_STDIO_ERROR);
  CHECK(notifications == 1 && notified == PPL_STDIO_ERROR);
  CHECK(std::fclose(invalid) == 0);
  OK(ppl_delete_Linear_Expression(e));
  OK(ppl_delete_Coefficient(c));
}

/*! @verifies PPL-SPEC-001516
    @verifies PPL-SPEC-001520
    @verifies PPL-SPEC-001521
*/
void
allocation_failures() {
  const char* const input =
    "This input exceeds the small string buffer so that text wrapping "
    "requires allocation without an excessively large input.";
  notifications = 0;
  fail_new = true;
  char* text = nullptr;
  bool escaped = false;
  try {
    text = ppl_io_wrap_string(input, 2, 24, 24);
  } catch (...) {
    escaped = true;
  }
  const bool injection_consumed = !fail_new;
  fail_new = false;
  if (!injection_consumed || escaped || text != nullptr) {
    std::fprintf(stderr,
                 "C wrap-string allocation: consumed=%d escaped=%d text=%p "
                 "notifications=%u notified=%d errno=%d\n",
                 int(injection_consumed), int(escaped),
                 static_cast<void*>(text), notifications, notified, errno);
  }
  CHECK(injection_consumed);
  CHECK(!escaped && text == nullptr);
  CHECK(notifications == 1 && notified == PPL_ERROR_OUT_OF_MEMORY);

  // Some shared-library platforms bind strdup directly to the C runtime.
  // Exercise allocation failure when executable interposition is available.
  notifications = 0;
  fail_strdup = true;
  int status = ppl_io_asprint_variable(&text, 0);
  if (!fail_strdup) {
    CHECK(status == PPL_ERROR_OUT_OF_MEMORY && text == nullptr);
    CHECK(notifications == 1 && notified == status && errno == ENOMEM);
  } else {
    fail_strdup = false;
    CHECK(status == 0 && text != nullptr && notifications == 0);
    std::free(text);
  }
  text = nullptr;
  notifications = 0;
  fail_strdup = true;
  text = ppl_io_wrap_string(input, 2, 24, 24);
  if (!fail_strdup) {
    CHECK(text == nullptr && notifications == 1);
    CHECK(notified == PPL_ERROR_OUT_OF_MEMORY && errno == ENOMEM);
  } else {
    fail_strdup = false;
    CHECK(text != nullptr && notifications == 0);
    std::free(text);
  }
}

#ifdef PPL_THREAD_SAFE
/*! @verifies PPL-SPEC-001516
    @verifies PPL-SPEC-001552
    @verifies PPL-SPEC-001553
*/
void
unsupported_timers() {
  notifications = 0;
  CHECK(ppl_set_timeout(100) == PPL_ERROR_LOGIC_ERROR);
  CHECK(notifications == 1 && notified == PPL_ERROR_LOGIC_ERROR);
  notifications = 0;
  OK(ppl_set_deterministic_timeout(1, 0));
  OK(ppl_reset_deterministic_timeout());
  CHECK(notifications == 0);
}
#endif

#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED && !defined(PPL_THREAD_SAFE)
/* @verifies PPL-SPEC-001552 */
bool
signal_timer_armed() {
  struct itimerval timer;
#if defined(__CYGWIN__) || defined(__gnu_hurd__) || defined(PPL_PROFILING)
  const int which = ITIMER_REAL;
#else
  const int which = ITIMER_PROF;
#endif
  CHECK(getitimer(which, &timer) == 0);
  return timer.it_value.tv_sec != 0 || timer.it_value.tv_usec != 0;
}
#endif

/*! @verifies PPL-SPEC-001516
    @verifies PPL-SPEC-001552
    @verifies PPL-SPEC-001553
*/
void
deterministic_cleanup() {
  // Two independent, initially unsolved problems must not share a timeout.
  const Variable A(0), B(1);
  MIP_Problem first(2), second(2);
  first.add_constraint(A + B >= 1);
  second.add_constraint(A + B >= 1);
  const auto p = reinterpret_cast<ppl_const_MIP_Problem_t>(&first);
  const auto q = reinterpret_cast<ppl_const_MIP_Problem_t>(&second);
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED && !defined(PPL_THREAD_SAFE)
  OK(ppl_set_timeout(1000000));
  CHECK(signal_timer_armed());
#endif
  OK(ppl_set_deterministic_timeout(1, 0));
  Weightwatch_Traits::weight += 10;
  notifications = 0;
  CHECK(ppl_MIP_Problem_is_satisfiable(p) == PPL_TIMEOUT_EXCEPTION);
  CHECK(notifications == 1 && notified == PPL_TIMEOUT_EXCEPTION);
  CHECK(abandon_expensive_computations == nullptr);
  CHECK(ppl_MIP_Problem_is_satisfiable(q) == 1);
  CHECK(notifications == 1);
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED && !defined(PPL_THREAD_SAFE)
  CHECK(signal_timer_armed());
#endif
  OK(ppl_reset_timeout());
  OK(ppl_reset_deterministic_timeout());
}

/*! @verifies PPL-SPEC-001515
    @verifies PPL-SPEC-001552
    @verifies PPL-SPEC-001553
*/
void
finalization_cleanup() {
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED && !defined(PPL_THREAD_SAFE)
  OK(ppl_set_timeout(1000000));
  CHECK(signal_timer_armed());
#endif
  OK(ppl_set_deterministic_timeout(1, 0));
  OK(ppl_finalize());
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED && !defined(PPL_THREAD_SAFE)
  CHECK(!signal_timer_armed());
#endif
  OK(ppl_initialize());
  OK(ppl_set_error_handler(handler));
  Weightwatch_Traits::weight += 10;
  CHECK(abandon_expensive_computations == nullptr);
  maybe_abandon();
  // Reinstalling timers must also work after finalization and
  // reinitialization.
  OK(ppl_set_deterministic_timeout(1, 0));
  OK(ppl_reset_deterministic_timeout());
#if PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED && !defined(PPL_THREAD_SAFE)
  OK(ppl_set_timeout(1000000));
  OK(ppl_reset_timeout());
#endif
}
} // namespace

/* @verifies PPL-SPEC-001515
   @verifies PPL-SPEC-001516
   @verifies PPL-SPEC-001519
   @verifies PPL-SPEC-001520
   @verifies PPL-SPEC-001521
   @verifies PPL-SPEC-001522
   @verifies PPL-SPEC-001552
   @verifies PPL-SPEC-001553 */
int
main() {
  OK(ppl_initialize());
  OK(ppl_set_error_handler(handler));
  exception_categories();
  formatter_failures();
  allocation_failures();
#ifdef PPL_THREAD_SAFE
  unsupported_timers();
#endif
  deterministic_cleanup();
  finalization_cleanup();
  OK(ppl_finalize());
  return 0;
}
