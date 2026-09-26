/* Initialization of the SICStus development system.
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
site: http://bugseng.com/products/ppl/ . */

#include <sicstus/sicstus.h>
#include <stdlib.h>

int SPCDECL
SU_initialize(int argc, char* argv[]) {
  (void) argc;
  (void) argv;
#ifdef __APPLE__
  /* A statically linked SICStus cannot locate its boot files relative to
     the runtime library.  Preserve an explicitly configured SP_PATH. */
  return setenv("SP_PATH", PPL_SICSTUS_RUNTIME_DIR, 0);
#else
  return 0;
#endif
}
