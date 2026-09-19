/* Test generated SWI-Prolog domain predicates and output unification.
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

% On x=2 the objective 3*x+1 has the attained extremum 7, with witness x=2.
% Reject each incompatible output independently, keeping the preceding
% outputs correct so a failure at a later position is actually reached.
swi_domain_bound_outputs(Predicate, Handle, Expression) :-
    call(Predicate, Handle, Expression, 7, 1, true),
    assertion(\+ call(Predicate, Handle, Expression, wrong, _, _)),
    assertion(\+ call(Predicate, Handle, Expression, 7, wrong, _)),
    assertion(\+ call(Predicate, Handle, Expression, 7, 1, false)).

swi_domain_witness_outputs(Predicate, Handle, Expression, X) :-
    call(Predicate, Handle, Expression, 7, 1, true, Witness),
    assertion(Witness == point(2*X)),
    assertion(\+ call(Predicate, Handle, Expression, wrong, _, _, _)),
    assertion(\+ call(Predicate, Handle, Expression, 7, wrong, _, _)),
    assertion(\+ call(Predicate, Handle, Expression, 7, 1, false, _)),
    assertion(\+ call(Predicate, Handle, Expression, 7, 1, true, wrong)).

swi_domain_frequency_outputs(Predicate, Handle, Expression) :-
    % A constant expression has zero frequency and the constant value 7.
    call(Predicate, Handle, Expression, 0, 1, 7, 1),
    assertion(\+ call(Predicate, Handle, Expression, wrong, _, _, _)),
    assertion(\+ call(Predicate, Handle, Expression, 0, wrong, _, _)),
    assertion(\+ call(Predicate, Handle, Expression, 0, 1, wrong, _)),
    assertion(\+ call(Predicate, Handle, Expression, 0, 1, 7, wrong)).

swi_domain_singleton_outputs(New, Delete, Prefix) :-
    X = '$VAR'(0),
    assertion(\+ call(New, [X=2], not_a_handle)),
    setup_call_cleanup(
        call(New, [X=2], Handle),
        ( % An incompatible handle output must not replace or destroy Handle.
          assertion(\+ call(New, [X=3], Handle)),
          atom_concat(Prefix, '_maximize', Maximum),
          swi_domain_bound_outputs(Maximum, Handle, 3*X+1),
          atom_concat(Prefix, '_minimize', Minimum),
          swi_domain_bound_outputs(Minimum, Handle, 3*X+1),
          atom_concat(Prefix, '_maximize_with_point', Maximum_Point),
          swi_domain_witness_outputs(Maximum_Point, Handle, 3*X+1, X),
          atom_concat(Prefix, '_minimize_with_point', Minimum_Point),
          swi_domain_witness_outputs(Minimum_Point, Handle, 3*X+1, X),
          atom_concat(Prefix, '_frequency', Frequency),
          ( current_predicate(Frequency/6) ->
              swi_domain_frequency_outputs(Frequency, Handle, 3*X+1)
          ; true
          ),
          % Failed output unifications must also undo earlier bindings.
          \+ call(Maximum, Handle, X, Numerator, wrong, Attained),
          assertion(var(Numerator)),
          assertion(var(Attained)),
          call(Maximum, Handle, X, 2, 1, true)
        ),
        call(Delete, Handle)).

:- begin_tests(swi_polyhedron_domains,
               [condition(current_predicate(ppl_new_C_Polyhedron_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_C_Polyhedron_from_constraints,
                                 ppl_delete_Polyhedron, ppl_Polyhedron).

test(open_rational_extrema) :-
    X = '$VAR'(0),
    setup_call_cleanup(
        ppl_new_NNC_Polyhedron_from_constraints([2*X > -1, 2*X < 3], P),
        ( ppl_Polyhedron_maximize(P, X, 3, 2, false),
          ppl_Polyhedron_minimize(P, X, -1, 2, false),
          assertion(\+ ppl_Polyhedron_maximize(P, X, 3, 2, true)),
          assertion(\+ ppl_Polyhedron_minimize(P, X, -1, 2, true)),
          ppl_Polyhedron_maximize_with_point(P, X, 3, 2, false, Maximum),
          assertion(Maximum == closure_point(3*X, 2)),
          ppl_Polyhedron_minimize_with_point(P, X, -1, 2, false, Minimum),
          assertion(Minimum == closure_point(-1*X, 2)),
          ppl_Polyhedron_topological_closure_assign(P),
          ppl_Polyhedron_maximize(P, X, 3, 2, true),
          ppl_Polyhedron_minimize(P, X, -1, 2, true)
        ),
        ppl_delete_Polyhedron(P)).

test(no_extremum, [forall(member(State, [empty, universe]))]) :-
    X = '$VAR'(0),
    setup_call_cleanup(
        ppl_new_C_Polyhedron_from_space_dimension(1, State, P),
        ( assertion(\+ ppl_Polyhedron_maximize(P, X, _, _, _)),
          assertion(\+ ppl_Polyhedron_minimize(P, X, _, _, _)),
          assertion(\+ ppl_Polyhedron_maximize_with_point(P, X, _, _, _, _)),
          assertion(\+ ppl_Polyhedron_minimize_with_point(P, X, _, _, _, _))
        ),
        ppl_delete_Polyhedron(P)).

test(copy_output_ownership) :-
    X = '$VAR'(0),
    setup_call_cleanup(
        ppl_new_C_Polyhedron_from_constraints([X >= 0, X =< 2], Original),
        ( assertion(\+ ppl_new_C_Polyhedron_from_C_Polyhedron(Original, Original)),
          setup_call_cleanup(
              ppl_new_C_Polyhedron_from_C_Polyhedron(Original, Copy),
              ( ppl_Polyhedron_add_constraint(Copy, X = 1),
                ppl_Polyhedron_maximize(Copy, X, 1, 1, true),
                ppl_Polyhedron_minimize(Copy, X, 1, 1, true),
                ppl_Polyhedron_maximize(Original, X, 2, 1, true),
                ppl_Polyhedron_minimize(Original, X, 0, 1, true)
              ),
              ppl_delete_Polyhedron(Copy)),
          ppl_Polyhedron_maximize(Original, X, 2, 1, true)
        ),
        ppl_delete_Polyhedron(Original)).

test(nonidentity_dimension_mapping) :-
    X = '$VAR'(0), Y = '$VAR'(1), Z = '$VAR'(2),
    Mapping = [X-Y, Y-X],
    copy_term(Mapping, Saved_Mapping),
    setup_call_cleanup(
        ppl_new_C_Polyhedron_from_constraints([X=1, Y=2, Z=3], Original),
        setup_call_cleanup(
            ppl_new_C_Polyhedron_from_constraints([X=2, Y=1], Expected),
            ( ppl_Polyhedron_map_space_dimensions(Original, Mapping),
              assertion(Mapping == Saved_Mapping),
              ppl_Polyhedron_space_dimension(Original, 2),
              ppl_Polyhedron_equals_Polyhedron(Original, Expected)
            ),
            ppl_delete_Polyhedron(Expected)),
        ppl_delete_Polyhedron(Original)).

:- end_tests(swi_polyhedron_domains).

:- begin_tests(swi_grid_domains,
               [condition(current_predicate(ppl_new_Grid_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_Grid_from_constraints,
                                 ppl_delete_Grid, ppl_Grid).

test(nonzero_frequency) :-
    X = '$VAR'(0),
    setup_call_cleanup(
        ppl_new_Grid_from_congruences([(X =:= 1)/3], Grid),
        ( ppl_Grid_frequency(Grid, X, 3, 1, 1, 1),
          assertion(\+ ppl_Grid_frequency(Grid, X, 0, 1, 1, 1)),
          assertion(\+ ppl_Grid_maximize(Grid, X, _, _, _)),
          assertion(\+ ppl_Grid_minimize(Grid, X, _, _, _))
        ),
        ppl_delete_Grid(Grid)).

:- end_tests(swi_grid_domains).

:- begin_tests(swi_rational_box_domains,
               [condition(current_predicate(ppl_new_Rational_Box_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_Rational_Box_from_constraints,
                                 ppl_delete_Rational_Box, ppl_Rational_Box).

:- end_tests(swi_rational_box_domains).

:- begin_tests(swi_bd_mpz_domains,
               [condition(current_predicate(ppl_new_BD_Shape_mpz_class_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_BD_Shape_mpz_class_from_constraints,
                                 ppl_delete_BD_Shape_mpz_class, ppl_BD_Shape_mpz_class).

:- end_tests(swi_bd_mpz_domains).

:- begin_tests(swi_bd_mpq_domains,
               [condition(current_predicate(ppl_new_BD_Shape_mpq_class_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_BD_Shape_mpq_class_from_constraints,
                                 ppl_delete_BD_Shape_mpq_class, ppl_BD_Shape_mpq_class).

:- end_tests(swi_bd_mpq_domains).

:- begin_tests(swi_octagonal_mpz_domains,
               [condition(current_predicate(ppl_new_Octagonal_Shape_mpz_class_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_Octagonal_Shape_mpz_class_from_constraints,
                                 ppl_delete_Octagonal_Shape_mpz_class, ppl_Octagonal_Shape_mpz_class).

:- end_tests(swi_octagonal_mpz_domains).

:- begin_tests(swi_octagonal_mpq_domains,
               [condition(current_predicate(ppl_new_Octagonal_Shape_mpq_class_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_Octagonal_Shape_mpq_class_from_constraints,
                                 ppl_delete_Octagonal_Shape_mpq_class, ppl_Octagonal_Shape_mpq_class).

:- end_tests(swi_octagonal_mpq_domains).

:- begin_tests(swi_product_domains,
               [condition(current_predicate(ppl_new_Constraints_Product_C_Polyhedron_Grid_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_Constraints_Product_C_Polyhedron_Grid_from_constraints,
                                 ppl_delete_Constraints_Product_C_Polyhedron_Grid,
                                 ppl_Constraints_Product_C_Polyhedron_Grid).

:- end_tests(swi_product_domains).

:- begin_tests(swi_closed_powerset_domains,
               [condition(current_predicate(ppl_new_Pointset_Powerset_C_Polyhedron_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_Pointset_Powerset_C_Polyhedron_from_constraints,
                                 ppl_delete_Pointset_Powerset_C_Polyhedron,
                                 ppl_Pointset_Powerset_C_Polyhedron).

:- end_tests(swi_closed_powerset_domains).

:- begin_tests(swi_nnc_powerset_domains,
               [condition(current_predicate(ppl_new_Pointset_Powerset_NNC_Polyhedron_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_Pointset_Powerset_NNC_Polyhedron_from_constraints,
                                 ppl_delete_Pointset_Powerset_NNC_Polyhedron,
                                 ppl_Pointset_Powerset_NNC_Polyhedron).

:- end_tests(swi_nnc_powerset_domains).

:- begin_tests(swi_double_box_domains,
               [condition(current_predicate(ppl_new_Double_Box_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_Double_Box_from_constraints,
                                 ppl_delete_Double_Box, ppl_Double_Box).

:- end_tests(swi_double_box_domains).

:- begin_tests(swi_bd_double_domains,
               [condition(current_predicate(ppl_new_BD_Shape_double_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_BD_Shape_double_from_constraints,
                                 ppl_delete_BD_Shape_double, ppl_BD_Shape_double).

:- end_tests(swi_bd_double_domains).

:- begin_tests(swi_octagonal_double_domains,
               [condition(current_predicate(ppl_new_Octagonal_Shape_double_from_constraints/2)),
                setup(ppl_initialize), cleanup(ppl_finalize)]).

test(singleton_outputs) :-
    swi_domain_singleton_outputs(ppl_new_Octagonal_Shape_double_from_constraints,
                                 ppl_delete_Octagonal_Shape_double, ppl_Octagonal_Shape_double).

:- end_tests(swi_octagonal_double_domains).
