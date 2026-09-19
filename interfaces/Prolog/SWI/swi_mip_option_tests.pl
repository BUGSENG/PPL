/* Test rejection of PIP options by MIP predicates in the SWI-Prolog interface.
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

:- begin_tests(ppl_mip_option_errors,
               [setup(ppl_initialize), cleanup(ppl_finalize)]).

test(pip_parameter_name) :-
    setup_call_cleanup(
        ppl_new_MIP_Problem_from_space_dimension(0, MIP),
        (catch(ppl_MIP_Problem_get_control_parameter(MIP, cutting_strategy, _),
               Error, true),
         nonvar(Error),
         Error = ppl_invalid_argument(found(cutting_strategy), [pricing],
                         where('ppl_MIP_Problem_get_control_parameter/3')),
         ppl_MIP_Problem_get_control_parameter(MIP, pricing, _)),
        ppl_delete_MIP_Problem(MIP)).

test(pip_parameter_value,
     [forall(member(Bad, [cutting_strategy_first, cutting_strategy_deepest]))]) :-
    setup_call_cleanup(
        ppl_new_MIP_Problem_from_space_dimension(0, MIP),
        (ppl_MIP_Problem_get_control_parameter(MIP, pricing, Old),
         catch(ppl_MIP_Problem_set_control_parameter(MIP, Bad), Error, true),
         nonvar(Error),
         Error = ppl_invalid_argument(found(Bad), Choices,
                           where('ppl_MIP_Problem_set_control_parameter/2')),
         sort(Choices, [pricing_steepest_edge_exact, pricing_steepest_edge_float,
                        pricing_textbook]),
         ppl_MIP_Problem_get_control_parameter(MIP, pricing, Old)),
        ppl_delete_MIP_Problem(MIP)).

:- end_tests(ppl_mip_option_errors).
