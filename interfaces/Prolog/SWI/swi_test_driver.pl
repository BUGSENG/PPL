/* Driver for the SWI-Prolog interface unit tests.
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

swi_run_tests :-
    % ppl_pl registers its foreign predicates after PL_initialise().
    % Load the tests at the top level, when their availability guards can
    % see those predicates, rather than as command-line startup files.
    use_module(library(plunit)),
    current_prolog_flag(argv, Test_Files),
    load_files(Test_Files, []),
    % Loading reports syntax errors and missing files without failing.
    statistics(errors, 0),
    run_tests.
