/* Test rejected Boolean wrapping options in the SWI-Prolog interface.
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

:- use_module(library(plunit)).

:- begin_tests(ppl_boolean_errors,
               [condition(current_predicate(ppl_Polyhedron_wrap_assign/8)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(invalid_boolean,
     [forall(member(Bad, [unknown_option, 7, option(7)]))]) :-
    setup_call_cleanup(
        ppl_new_C_Polyhedron_from_constraints(['$VAR'(0) = 7], P),
        (catch(ppl_Polyhedron_wrap_assign(P, ['$VAR'(0)], bits_8, unsigned,
                                          overflow_wraps, [], 16, Bad),
               Error, true),
         nonvar(Error),
         Error = ppl_invalid_argument(found(Bad), expected(Choices),
                                      where('ppl_Polyhedron_wrap_assign/8')),
         sort(Choices, [false, true]),
         ppl_Polyhedron_minimize(P, '$VAR'(0), 7, 1, true),
         ppl_Polyhedron_maximize(P, '$VAR'(0), 7, 1, true)),
        ppl_delete_Polyhedron(P)).

:- end_tests(ppl_boolean_errors).
