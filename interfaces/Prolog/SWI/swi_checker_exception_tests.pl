/* Check that Prolog test assertions reject unexpected exceptions.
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

:- begin_tests(ppl_checker_exception_policy, [setup(make_quiet)]).

% Resolve the generated selection from the build directory, rather than the
% source test's directory. The controls must work without Polyhedron too.
:- absolute_file_name('../tests/pl_check_selected.pl', Checker, [access(read)]),
   ensure_loaded(Checker).

prolog_system('SWI').

test(unexpected_group_exception,
     [forall(member(Error, [ppl_overflow_error('Positive overflow.'),
                           ppl_invalid_argument('bad argument'),
                           ppl_representation_error(1, where(test)),
                           unexpected_exception]))]) :-
    with_output_to(string(_),
                   \+ run_exception(linear_expressions, Error)).

test(precise_exception_assertions) :-
    exception_check_controls.

test(native_invalid_argument_is_not_overflow,
     [setup(ppl_initialize), cleanup(ppl_finalize)]) :-
    \+ must_catch(ppl_set_irrational_precision(-1), ppl_overflow_error),
    must_catch(ppl_set_irrational_precision(-1), ppl_invalid_argument).

:- end_tests(ppl_checker_exception_policy).
