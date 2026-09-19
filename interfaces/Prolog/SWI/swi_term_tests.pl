/* Test argument conversion and options in the SWI-Prolog interface.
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

:- begin_tests(ppl_terms, [setup(ppl_initialize), cleanup(ppl_finalize)]).

:- meta_predicate invalid_argument(0, ?, +).

/* Check the public exception's offending term and predicate, without
   depending on the order in which alternative values are printed. */
invalid_argument(Goal, Bad, Where) :-
    catch(Goal, Error, true),
    nonvar(Error),
    Error = ppl_invalid_argument(found(Found), _, where(Where)),
    Found == Bad.

bad_option(unknown_option).
bad_option(7).
bad_option(option(7)).

test(unsigned_argument, [forall(member(Bad, [-1, bad, bad(1), 1.5]))]) :-
    ppl_irrational_precision(Old),
    invalid_argument(ppl_set_irrational_precision(Bad), Bad,
                     'ppl_set_irrational_precision/1'),
    ppl_irrational_precision(Old).

test(large_unsigned_argument,
     [condition(\+ ppl_Coefficient_is_bounded),
      forall(member(Sign, [-1, 1]))]) :-
    Bad is Sign * (1 << 100),
    ppl_irrational_precision(Old),
    invalid_argument(ppl_set_irrational_precision(Bad), Bad,
                     'ppl_set_irrational_precision/1'),
    ppl_irrational_precision(Old).

test(mip_pricing_round_trip,
     [forall(member(Value, [pricing_steepest_edge_float,
                            pricing_steepest_edge_exact, pricing_textbook]))]) :-
    setup_call_cleanup(
        ppl_new_MIP_Problem_from_space_dimension(0, MIP),
        (ppl_MIP_Problem_set_control_parameter(MIP, Value),
         ppl_MIP_Problem_get_control_parameter(MIP, pricing, Value),
         \+ ppl_MIP_Problem_get_control_parameter(MIP, pricing, wrong_value)),
        ppl_delete_MIP_Problem(MIP)).

test(mip_invalid_parameter_name, [forall(bad_option(Bad))]) :-
    setup_call_cleanup(
        ppl_new_MIP_Problem_from_space_dimension(0, MIP),
        invalid_argument(ppl_MIP_Problem_get_control_parameter(MIP, Bad, _),
                         Bad, 'ppl_MIP_Problem_get_control_parameter/3'),
        ppl_delete_MIP_Problem(MIP)).

test(mip_invalid_parameter_value, [forall(bad_option(Bad))]) :-
    setup_call_cleanup(
        ppl_new_MIP_Problem_from_space_dimension(0, MIP),
        (ppl_MIP_Problem_get_control_parameter(MIP, pricing, Old),
         invalid_argument(ppl_MIP_Problem_set_control_parameter(MIP, Bad),
                          Bad, 'ppl_MIP_Problem_set_control_parameter/2'),
         ppl_MIP_Problem_get_control_parameter(MIP, pricing, Old)),
        ppl_delete_MIP_Problem(MIP)).

test(mip_invalid_optimization, [forall(bad_option(Bad))]) :-
    setup_call_cleanup(
        ppl_new_MIP_Problem_from_space_dimension(0, MIP),
        (ppl_MIP_Problem_optimization_mode(MIP, Old),
         invalid_argument(ppl_MIP_Problem_set_optimization_mode(MIP, Bad),
                          Bad, 'ppl_MIP_Problem_set_optimization_mode/2'),
         ppl_MIP_Problem_optimization_mode(MIP, Old)),
        ppl_delete_MIP_Problem(MIP)).

pip_parameter(cutting_strategy, cutting_strategy_first).
pip_parameter(cutting_strategy, cutting_strategy_deepest).
pip_parameter(cutting_strategy, cutting_strategy_all).
pip_parameter(pivot_row_strategy, pivot_row_strategy_first).
pip_parameter(pivot_row_strategy, pivot_row_strategy_max_column).

test(pip_parameter_round_trip, [forall(pip_parameter(Name, Value))]) :-
    setup_call_cleanup(
        ppl_new_PIP_Problem_from_space_dimension(0, PIP),
        (ppl_PIP_Problem_set_control_parameter(PIP, Value),
         ppl_PIP_Problem_get_control_parameter(PIP, Name, Value),
         \+ ppl_PIP_Problem_get_control_parameter(PIP, Name, wrong_value)),
        ppl_delete_PIP_Problem(PIP)).

test(pip_invalid_parameter_name, [forall(bad_option(Bad))]) :-
    setup_call_cleanup(
        ppl_new_PIP_Problem_from_space_dimension(0, PIP),
        invalid_argument(ppl_PIP_Problem_get_control_parameter(PIP, Bad, _),
                         Bad, 'ppl_PIP_Problem_get_control_parameter/3'),
        ppl_delete_PIP_Problem(PIP)).

test(pip_invalid_parameter_value, [forall(bad_option(Bad))]) :-
    setup_call_cleanup(
        ppl_new_PIP_Problem_from_space_dimension(0, PIP),
        (ppl_PIP_Problem_get_control_parameter(PIP, cutting_strategy, Old),
         invalid_argument(ppl_PIP_Problem_set_control_parameter(PIP, Bad),
                          Bad, 'ppl_PIP_Problem_set_control_parameter/2'),
         ppl_PIP_Problem_get_control_parameter(PIP, cutting_strategy, Old)),
        ppl_delete_PIP_Problem(PIP)).

:- end_tests(ppl_terms).

:- begin_tests(ppl_wrap_terms,
               [condition(current_predicate(ppl_Polyhedron_wrap_assign/8)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

/* Every accepted option must preserve a point already in range. */
test(valid_options,
     [condition(\+ ppl_Coefficient_is_bounded),
      forall((member(Width, [bits_8, bits_16, bits_32, bits_64, bits_128]),
              member(Representation, [unsigned, signed_2_complement]),
              member(Overflow, [overflow_wraps, overflow_undefined,
                                overflow_impossible]),
              member(Independent, [false, true])))]) :-
    setup_call_cleanup(
        ppl_new_C_Polyhedron_from_constraints(['$VAR'(0) = 7], P),
        (ppl_Polyhedron_wrap_assign(P, ['$VAR'(0)], Width, Representation,
                                   Overflow, [], 16, Independent),
         ppl_Polyhedron_minimize(P, '$VAR'(0), 7, 1, true),
         ppl_Polyhedron_maximize(P, '$VAR'(0), 7, 1, true)),
        ppl_delete_Polyhedron(P)).

wrap_bad_option(Bad, Bad, unsigned, overflow_wraps, true).
wrap_bad_option(Bad, bits_8, Bad, overflow_wraps, true).
wrap_bad_option(Bad, bits_8, unsigned, Bad, true).

test(invalid_options,
     [forall((plunit_ppl_terms:bad_option(Bad),
              wrap_bad_option(Bad, Width, Representation, Overflow,
                              Independent)))]) :-
    setup_call_cleanup(
        ppl_new_C_Polyhedron_from_constraints(['$VAR'(0) = 7], P),
        (plunit_ppl_terms:invalid_argument(
             ppl_Polyhedron_wrap_assign(P, ['$VAR'(0)], Width, Representation,
                                        Overflow, [], 16, Independent),
             Bad, 'ppl_Polyhedron_wrap_assign/8'),
         ppl_Polyhedron_minimize(P, '$VAR'(0), 7, 1, true),
         ppl_Polyhedron_maximize(P, '$VAR'(0), 7, 1, true)),
        ppl_delete_Polyhedron(P)).

:- end_tests(ppl_wrap_terms).
