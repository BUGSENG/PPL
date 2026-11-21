/* Worker output-name boundaries, allocation and stream ownership.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
The PPL is free software; you can redistribute it and/or modify it under
the terms of the GNU Affero General Public License as published by the Free
Software Foundation; version 3 of the License only. The PPL is distributed
WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public
License for more details. A copy is available in the project's COPYING file. */

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*! @verifies PPL-SPEC-001705 */
static unsigned allocations;
/*! @verifies PPL-SPEC-001705 */
static unsigned releases;
/*! @verifies PPL-SPEC-001705 */
static unsigned opens;
/*! @verifies PPL-SPEC-001705 */
static int fail_allocation;
/*! @verifies PPL-SPEC-001705 */
static int fail_open;
/*! @verifies PPL-SPEC-001705 */
static int invalid_release;
/*! @verifies PPL-SPEC-001705 */
static void* live_name;
/*! @verifies PPL-SPEC-001705 */
static FILE* stream;
/*! @verifies PPL-SPEC-001705 */
static char opened_name[128];

/*! @verifies PPL-SPEC-001705 */
static void*
name_malloc(size_t size) {
  ++allocations;
  if (fail_allocation)
    return NULL;
  live_name = malloc(size);
  return live_name;
}

/*! @verifies PPL-SPEC-001705 */
static void
name_free(void* pointer) {
  ++releases;
  if (pointer == NULL || pointer != live_name)
    invalid_release = 1;
  free(pointer);
  live_name = NULL;
  /* A cleanup must not obscure the actual fopen failure. */
  errno = EINTR;
}

/*! @verifies PPL-SPEC-001705 */
static FILE*
name_fopen(const char* path, const char* mode) {
  ++opens;
  if (path != live_name || strcmp(mode, "a") != 0
      || strlen(path) >= sizeof(opened_name))
    abort();
  strcpy(opened_name, path);
  if (fail_open) {
    errno = EACCES;
    return NULL;
  }
  return stream;
}

#define malloc name_malloc
#define free name_free
#define fopen name_fopen
#include "output_name.h"
#undef malloc
#undef free
#undef fopen

/*! @verifies PPL-SPEC-001705 */
static void
reset(void) {
  if (live_name != NULL)
    abort();
  allocations = releases = opens = 0;
  fail_allocation = fail_open = invalid_release = 0;
  opened_name[0] = '\0';
}

/*! @verifies PPL-SPEC-001705 */
static int
check_name(const char* directory, const char* input, const char* expected) {
  char* name;
  int okay;
  reset();
  name = ppl_lpsol_make_output_name(directory, input);
  if (name == NULL)
    return 0;
  okay = strcmp(name, expected) == 0 && allocations == 1 && opens == 0;
  name_free(name);
  return okay && releases == 1 && live_name == NULL && !invalid_release;
}

/*! @verifies PPL-SPEC-001705 */
static int
invalid_name(const char* directory, const char* input) {
  reset();
  errno = 0;
  return ppl_lpsol_make_output_name(directory, input) == NULL
    && errno == EINVAL && allocations == 0 && opens == 0 && releases == 0;
}

int
main(void) {
  size_t size;
  int okay = 1;
  char empty[1] = {0};
  stream = tmpfile();
  if (stream == NULL)
    return 1;
#if PPL_LPSOL_WINDOWS_PATHS
  okay &= check_name("out", "a/b.mps", "out\\b.mps.out");
  okay &= check_name("C:\\out\\", "D:\\a\\b.mps", "C:\\out\\b.mps.out");
  okay &= check_name("C:/out/", "D:/a/b.mps", "C:/out/b.mps.out");
  okay &= check_name("out", "D:b.mps", "out\\b.mps.out");
  okay &= check_name("C:", "b.mps", "C:b.mps.out");
  okay &= check_name("\\\\host\\share", "a\\b.mps",
                      "\\\\host\\share\\b.mps.out");
  okay &= invalid_name("out", "D:");
#else
  okay &= check_name("out", "a/b.mps", "out/b.mps.out");
  okay &= check_name("out/", "b.mps", "out/b.mps.out");
  okay &= check_name("/", "/a/b.mps", "/b.mps.out");
  okay &= check_name("out", "a\\b.mps", "out/a\\b.mps.out");
  okay &= check_name("out\\", "b.mps", "out\\/b.mps.out");
  okay &= check_name("C:", "D:b.mps", "C:/D:b.mps.out");
#endif
  okay &= check_name("out/", "dir with spaces/a b.mps", "out/a b.mps.out");
  okay &= invalid_name(NULL, "b.mps") && invalid_name(empty, "b.mps")
    && invalid_name("out", NULL) && invalid_name("out", empty)
    && invalid_name("out", "dir/");

  errno = 0;
  okay &= !ppl_lpsol_output_name_size(SIZE_MAX, 1, 0, &size)
    && errno == ENAMETOOLONG;
  okay &= ppl_lpsol_output_name_size(SIZE_MAX - 6, 1, 0, &size)
    && size == SIZE_MAX;
  errno = 0;
  okay &= !ppl_lpsol_output_name_size(SIZE_MAX - 6, 1, 1, &size)
    && errno == ENAMETOOLONG;

  reset();
  fail_allocation = 1;
  okay &= ppl_lpsol_open_output_file("out", "b.mps") == NULL
    && errno == ENOMEM && allocations == 1 && opens == 0 && releases == 0;
  reset();
  fail_open = 1;
  okay &= ppl_lpsol_open_output_file("out/", "a/b.mps") == NULL
    && errno == EACCES && allocations == 1 && opens == 1 && releases == 1
    && live_name == NULL && !invalid_release
    && strcmp(opened_name, "out/b.mps.out") == 0;
  reset();
  okay &= ppl_lpsol_open_output_file("out/", "a/b.mps") == stream
    && allocations == 1 && opens == 1 && releases == 1 && live_name == NULL
    && !invalid_release && strcmp(opened_name, "out/b.mps.out") == 0;
  if (fclose(stream) != 0)
    okay = 0;
  if (!okay)
    fprintf(stderr, "Worker output-name checks failed.\n");
  return okay ? 0 : 1;
}
