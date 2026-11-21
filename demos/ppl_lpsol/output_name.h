/* Worker output-file names for ppl_lpsol.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details. A copy is available in the project's COPYING file. */

#ifndef PPL_LPSOL_OUTPUT_NAME_H
#define PPL_LPSOL_OUTPUT_NAME_H 1

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Cygwin uses POSIX paths. Allow the tests to select either path policy. */
#ifndef PPL_LPSOL_WINDOWS_PATHS
# if defined(_WIN32) && !defined(__CYGWIN__)
#  define PPL_LPSOL_WINDOWS_PATHS 1
# else
#  define PPL_LPSOL_WINDOWS_PATHS 0
# endif
#endif

/*! @satisfies PPL-SPEC-001705 */
static int
ppl_lpsol_is_separator(char c) {
  return c == '/' || (PPL_LPSOL_WINDOWS_PATHS && c == '\\');
}

#if PPL_LPSOL_WINDOWS_PATHS
/*! @satisfies PPL-SPEC-001705 */
static int
ppl_lpsol_has_drive(const char* path) {
  return ((path[0] >= 'A' && path[0] <= 'Z')
          || (path[0] >= 'a' && path[0] <= 'z')) && path[1] == ':';
}
#endif

/*! Include the separator, suffix and terminating null in the checked size.

  @satisfies PPL-SPEC-001705
*/
static int
ppl_lpsol_output_name_size(size_t directory, size_t name, int separator,
                           size_t* size) {
  const size_t tail = sizeof(".out") + (separator != 0);
  if (directory > SIZE_MAX - name || directory + name > SIZE_MAX - tail) {
    errno = ENAMETOOLONG;
    return 0;
  }
  *size = directory + name + tail;
  return 1;
}

/*! Return an owned name, or NULL with errno set.

  @satisfies PPL-SPEC-001705
*/
static char*
ppl_lpsol_make_output_name(const char* directory, const char* input) {
  size_t directory_length, name_length, size;
  int separator;
  char* result;
  char* next;
  const char* name;
  if (directory == NULL || directory[0] == '\0'
      || input == NULL || input[0] == '\0') {
    errno = EINVAL;
    return NULL;
  }
  name = input;
#if PPL_LPSOL_WINDOWS_PATHS
  if (ppl_lpsol_has_drive(name))
    name += 2;
#endif
  for (const char* p = name; *p != '\0'; ++p)
    if (ppl_lpsol_is_separator(*p))
      name = p + 1;
  if (name[0] == '\0') {
    errno = EINVAL;
    return NULL;
  }
  directory_length = strlen(directory);
  name_length = strlen(name);
  separator = !ppl_lpsol_is_separator(directory[directory_length - 1]);
#if PPL_LPSOL_WINDOWS_PATHS
  /* C: denotes the drive's current directory, whereas C:\ denotes its root. */
  if (directory_length == 2 && ppl_lpsol_has_drive(directory))
    separator = 0;
#endif
  if (!ppl_lpsol_output_name_size(directory_length, name_length, separator,
                                 &size))
    return NULL;
  result = (char*) malloc(size);
  if (result == NULL) {
    errno = ENOMEM;
    return NULL;
  }
  memcpy(result, directory, directory_length);
  next = result + directory_length;
  if (separator)
    *next++ = PPL_LPSOL_WINDOWS_PATHS ? '\\' : '/';
  memcpy(next, name, name_length);
  memcpy(next + name_length, ".out", sizeof(".out"));
  return result;
}

/*! @satisfies PPL-SPEC-001705 */
static FILE*
ppl_lpsol_open_output_file(const char* directory, const char* input) {
  char* name = ppl_lpsol_make_output_name(directory, input);
  FILE* file;
  int saved_errno;
  if (name == NULL)
    return NULL;
  file = fopen(name, "a");
  saved_errno = errno;
  free(name);
  errno = saved_errno;
  return file;
}

#endif /* !defined(PPL_LPSOL_OUTPUT_NAME_H) */
