/* Prolog main program for the toy PPL/CIAO-Prolog CLP(Q) interpreter.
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

:- module(_, [main/0], []).
:- use_module(library(debugger)).
:- use_package(dynamic).
:- use_module(library(lists)).
:- use_module(engine(runtime_control)).
:- use_module(library(streams)).
:- use_module(library(read)).
:- use_module(library(write)).
:- use_module(ppl_ciao,
              [
               ppl_initialize/0,
               ppl_finalize/0,
               ppl_new_C_Polyhedron_from_space_dimension/3,
               ppl_new_NNC_Polyhedron_from_space_dimension/3,
               ppl_new_C_Polyhedron_from_C_Polyhedron/2,
               ppl_new_C_Polyhedron_from_NNC_Polyhedron/2,
               ppl_new_NNC_Polyhedron_from_C_Polyhedron/2,
               ppl_new_NNC_Polyhedron_from_NNC_Polyhedron/2,
               ppl_delete_Polyhedron/1,
               ppl_Polyhedron_space_dimension/2,
               ppl_Polyhedron_get_constraints/2,
               ppl_Polyhedron_add_constraints/2,
               ppl_Polyhedron_is_empty/1,
               ppl_Polyhedron_add_space_dimensions_and_embed/2,
               ppl_Polyhedron_remove_higher_space_dimensions/2
              ]).

:- set_prolog_flag(multi_arity_warnings, off).

eat_eol.

:- include('clpq.pl').

main :-
    ppl_initialize,
    common_main.
