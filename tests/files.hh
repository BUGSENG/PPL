/* Declaration of simple helper functions to open and close files.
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

#ifndef PPL_files_hh
#define PPL_files_hh 1

#include <iostream>
#include <fstream>

/*! \brief Open a test file or terminate with a path diagnostic on failure.
    @satisfies PPL-SPEC-001721 */
void
open(std::fstream& s, const char* path, std::ios_base::openmode mode);

/*! \brief Close a test file whose entry stream state has not failed.
    @satisfies PPL-SPEC-001721 */
void
close(std::fstream& s);

#endif // !defined(PPL_files_hh)
