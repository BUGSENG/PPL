/* Test conversion of the solver's memory limit to bytes.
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

/*! Exercise the actual option parser, without applying any resource limit
   or opening an input/output file: those operations are performed by main.

  @verifies PPL-SPEC-001705
*/
int ppl_lpsol_main(int argc, char* argv[]);
#define main ppl_lpsol_main
#include "ppl_lpsol.c"
#undef main

#define BYTES_PER_MIB (1024UL * 1024)

/*! @verifies PPL-SPEC-001705 */
static int
check_memory(char* argument, unsigned long expected) {
  char* argv[] = { "memory1", "-R", NULL, "-ounused", "unused", NULL };
  argv[2] = argument;
  optind = 1;
  max_bytes_of_virtual_memory = 1;
  process_options(5, argv);
  if (max_bytes_of_virtual_memory != expected) {
    fprintf(stderr, "-R %s: expected %lu bytes, obtained %lu\n",
            argument, expected, max_bytes_of_virtual_memory);
    return 0;
  }
  return 1;
}

/*! @verifies PPL-SPEC-001705 */
static int
check_megabytes(unsigned long megabytes, unsigned long expected) {
  char argument[sizeof(long) * CHAR_BIT + 2];
  snprintf(argument, sizeof(argument), "%lu", megabytes);
  return check_memory(argument, expected);
}

int
main(void) {
  char argument[sizeof(long) * CHAR_BIT + 2];
  int ok = 1;
  program_name = "memory1";
  if (ppl_initialize() < 0)
    return 1;
  ok &= check_megabytes(0, 0);
  ok &= check_megabytes(1, BYTES_PER_MIB);
  ok &= check_megabytes(LONG_MAX / BYTES_PER_MIB,
                        LONG_MAX - (BYTES_PER_MIB - 1));
  ok &= check_megabytes(LONG_MAX / BYTES_PER_MIB + 1,
                        (unsigned long) LONG_MAX + 1);
  ok &= check_megabytes(ULONG_MAX / BYTES_PER_MIB,
                        ULONG_MAX - (BYTES_PER_MIB - 1));
  ok &= check_megabytes(ULONG_MAX / BYTES_PER_MIB + 1, ULONG_MAX);
  ok &= check_megabytes(LONG_MAX, ULONG_MAX);

  /* A positive strtol overflow must retain the existing saturation behavior. */
  snprintf(argument, sizeof(argument), "%ld0", LONG_MAX);
  if (!check_memory(argument, ULONG_MAX))
    ok = 0;
  if (ppl_finalize() < 0)
    ok = 0;
  return ok ? 0 : 1;
}
