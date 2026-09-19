/* Main program for SWI-Prolog with the PPL statically linked.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_swiprolog.hh"
#include "swi_cfli.hh"

int
main(int argc, char **argv) {
#if PLVERSION > 50643
  // Tell SWI-Prolog not to fiddle with GMP allocation functions.
  PL_action(PL_GMP_SET_ALLOC_FUNCTIONS, FALSE);
#endif

  static char swi_home_dir[] = "SWI_HOME_DIR=" SWI_PROLOG_BASE;
  putenv(swi_home_dir);
  if (!PL_initialise(argc, argv))
    PL_halt(1);

  install_libppl_swiprolog();
  int ret_val = PL_toplevel();
  uninstall_libppl_swiprolog();
  PL_halt(ret_val ? 0 : 1);
}
