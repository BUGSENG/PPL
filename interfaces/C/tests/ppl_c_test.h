/* Header file for C test programs.
   Copyright (C) 2001-2010 Roberto Bagnara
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

#ifndef PPL_ppl_c_test_h
#define PPL_ppl_c_test_h 1

#include "ppl_c.h"

#ifdef __cplusplus
extern "C" {
#endif

/*!
  @satisfies PPL-SPEC-001719
*/
int check_noisy(void);

/*!
  @satisfies PPL-SPEC-001719
*/
int check_very_noisy(void);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* !defined(PPL_ppl_c_test_h) */
