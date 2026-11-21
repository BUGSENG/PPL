/* Test rounding of the solver's elapsed CPU time.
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
#include <inttypes.h>

/* Exercise both assertion modes, independently of the library configuration. */
#undef NDEBUG
#ifdef PPL_LPSOL_TEST_NDEBUG
# define NDEBUG 1
#endif

/* Include the system declaration before replacing calls to getrusage. */
#include <time.h>
#ifdef PPL_HAVE_SYS_TIME_H
# include <sys/time.h>
#endif
#ifdef PPL_HAVE_SYS_RESOURCE_H
# include <sys/resource.h>
#endif

#if PPL_HAVE_DECL_GETRUSAGE
/*! @verifies PPL-SPEC-001705 */
static int test_getrusage(int who, struct rusage* usage);
# define getrusage test_getrusage
#endif

/* Test the actual static timing functions without running the solver. */
int ppl_lpsol_main(int argc, char* argv[]);
#define main ppl_lpsol_main
#include "ppl_lpsol.c"
#undef main
#undef getrusage

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS

/*! @verifies PPL-SPEC-001705 */
static struct timeval test_utime;
/*! @verifies PPL-SPEC-001705 */
static unsigned clock_calls;

static int
test_getrusage(int who, struct rusage* usage) {
  if (who != RUSAGE_SELF) {
    errno = EINVAL;
    return -1;
  }
  memset(usage, 0, sizeof(*usage));
  usage->ru_utime = test_utime;
  ++clock_calls;
  return 0;
}

/*! @verifies PPL-SPEC-001705 */
static int
check_time(struct timeval start, struct timeval finish, const char* expected) {
  struct timeval saved;
  char obtained[32];
  size_t count;
  int ok;
  FILE* output = tmpfile();
  if (output == NULL) {
    perror("tmpfile");
    return 0;
  }

  clock_calls = 0;
  test_utime = start;
  start_clock(&saved);
  test_utime = finish;
  print_clock(output, &saved);
  rewind(output);
  count = fread(obtained, 1, sizeof(obtained) - 1, output);
  obtained[count] = '\0';
  ok = !ferror(output) && feof(output) && strcmp(obtained, expected) == 0
    && clock_calls == 2
    && saved.tv_sec == start.tv_sec && saved.tv_usec == start.tv_usec;
  if (fclose(output) != 0)
    ok = 0;
  if (!ok)
    fprintf(stderr, "expected elapsed time %s, obtained %s\n",
            expected, obtained);
  return ok;
}

int
main(void) {
  static const struct {
    struct timeval start;
    struct timeval finish;
    const char* expected;
  } cases[] = {
    { { 10, 0 }, { 10, 0 }, "0.00" },
    { { 10, 120000 }, { 12, 460000 }, "2.34" },
    { { 10, 0 }, { 10, 4999 }, "0.00" },
    { { 10, 0 }, { 10, 5000 }, "0.01" },
    { { 10, 0 }, { 10, 994999 }, "0.99" },
    { { 10, 0 }, { 10, 995000 }, "1.00" },
    { { 10, 0 }, { 10, 999999 }, "1.00" },
    { { 10, 900000 }, { 11, 100000 }, "0.20" },
    { { 10, 500000 }, { 11, 494999 }, "0.99" },
    { { 10, 500000 }, { 11, 495000 }, "1.00" },
    { { 10, 100000 }, { 11, 99999 }, "1.00" },
    { { 10, 0 }, { 14, 995000 }, "5.00" }
  };
  size_t i;
  int ok = 1;
  struct timeval start = { 0, 0 };
  struct timeval finish = { INT_MAX, 995000 };
  char expected[64];
  for (i = 0; i < sizeof(cases)/sizeof(cases[0]); ++i)
    if (!check_time(cases[i].start, cases[i].finish, cases[i].expected))
      ok = 0;

  /* Rounding must not overflow an int even when time_t has that width. */
  snprintf(expected, sizeof(expected), "%" PRIuMAX ".00",
           (uintmax_t) INT_MAX + 1);
  if (!check_time(start, finish, expected))
    ok = 0;

  /* Also exercise elapsed whole seconds that cannot be represented by int. */
  if (sizeof(time_t) > sizeof(int)) {
    finish.tv_sec = (time_t) ((uintmax_t) INT_MAX + 1);
    finish.tv_usec = 530000;
    snprintf(expected, sizeof(expected), "%" PRIuMAX ".53",
             (uintmax_t) INT_MAX + 1);
    if (!check_time(start, finish, expected))
      ok = 0;
  }
  return ok ? 0 : 1;
}

#else /* !defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

int
main(void) {
  return 77;
}

#endif /* !defined(PPL_LPSOL_SUPPORTS_TIMINGS) */
