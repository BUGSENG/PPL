% Extra test code for the generated tests for the Prolog interfaces.
% Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
% Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
%
% This file is part of the Parma Polyhedra Library (PPL).
%
% The PPL is free software; you can redistribute it and/or modify it
% under the terms of the GNU Affero General Public License as published by
% the Free Software Foundation; version 3 of the License only.
%
% The PPL is distributed in the hope that it will be useful, but WITHOUT
% ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
% FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
% License for more details.
%
% You should have received a copy of the GNU Affero General Public License
% along with this program; if not, see <https://www.gnu.org/licenses/>.
%
% For the most up-to-date information see the Parma Polyhedra Library
% site: http://bugseng.com/products/ppl/ .

% GNU Prolog needs these declarations before the first fixture clause.
:- discontiguous(ppl_build_test_data/4).
:- discontiguous(ppl_dimension_test_data/3).
:- discontiguous(ppl_relation_test_data/4).
:- discontiguous(ppl_property_test_data/4).
:- discontiguous(ppl_bounds_test_data/5).
:- discontiguous(ppl_maxmin_test_data/10).
:- discontiguous(ppl_frequency_test_data/9).
:- discontiguous(ppl_constrains_test_data/3).
:- dynamic(all_class_dependent_predicates/1).
:- discontiguous(all_class_dependent_predicates/1).

:- dynamic(noisy/1).

% check_noisy
% This also executes all the test predicates but also prints some messages
% including the banner, version numbers and expected output from
% the exception tests.

check_noisy :-
   make_noisy,
   check_all,
   make_quiet.

check_extra_noisy :-
   make_extra_noisy,
   check_all,
   make_quiet.

%%%%%%%%%%%% predicates for switching on/off output messages %

make_extra_noisy :-
  (retract(noisy(_)) ->
      make_extra_noisy
  ;
      assertz(noisy(2))
  ).

make_noisy :-
  (retract(noisy(_)) ->
      make_noisy
  ;
      assertz(noisy(1))
  ).

make_quiet :-
  (retract(noisy(_)) ->
      make_quiet
   ; assertz(noisy(0))
  ).

%%%%%%%%%%%% predicates for output messages %%%%%%%%%%%%%%%%%%%%%

error_message(Message):-
   write_all(Message),
   fail.

display_message(Message):-
    noisy(_),
    (noisy(0) -> true ;
     (write_all(Message))
    ).

write_all([]) :- nl.
write_all([Phrase|Phrases]):-
   (Phrase == nl ->
      nl
   ;
      (write(Phrase),
      write(' '))
   ),
   write_all(Phrases).

% Constructor fixtures preserve literal geometry and disjoint alternatives.
ppl_constructor_description(_, empty(0)).
ppl_constructor_description(_, universe(0)).
ppl_constructor_description(_, empty(2)).
ppl_constructor_description(_, universe(2)).
ppl_constructor_description(_, tuple([2,4])).
ppl_constructor_description(Class,
                            disjuncts(1, [singleton(0), singleton(2)])) :-
   atom_concat(ppl_Pointset_Powerset_, _, Class).

%%%%%%%%%%%% predicates for variable generation %%%%%%%%%%%%%%%%%%

% make_var_list(+I,+Dimension,?Variable_List)
% constructs a list of variables with indices from I to Dimension - 1.
% It is assumed that I =< Dimension.

make_vars(Dim, Var_List) :-
  make_var_list(0, Dim, Var_List).
make_var_list(Dim, Dim, []) :- !.
make_var_list(I, Dim, ['$VAR'(I)|Var_List]) :-
  I < Dim,
  (I1 is I + 1,
  make_var_list(I1, Dim, Var_List)).

make_map_vars(Dim, Var_Map_List) :-
  make_map_var_list(0, Dim, Var_Map_List).
make_map_var_list(Dim, Dim, []) :- !.
make_map_var_list(I, Dim, ['$VAR'(I)-'$VAR'(I)|Var_Map_List]) :-
  I < Dim,
  (I1 is I + 1,
  make_map_var_list(I1, Dim, Var_Map_List)).

%%%%%%%%%%%% predicates for success and errors.  %%%%%%%%%%%%%%%%%

write_success(Predicate_name) :-
  display_message([test, for, Predicate_name, 'succeeded.']).

write_error(Predicate_name) :-
  write_all([test, for, Predicate_name, 'failed.']).


%%%%%%%%%%%% test data selection       %%%%%%%%%%%%%%%%%%%%%%%%%%%%

all_tests(0, [zero_dimensional_empty, zero_dimensional_universe]).
all_tests(1, [one_dimensional_empty, one_dimensional_universe, positive_unit_singleton, negative_unit_singleton, upper_unbounded_interval_or_unit_lattice, lower_unbounded_interval_or_even_lattice]).

choose_test(TEST_DATA, Dim) :-
   all_tests(_, Tests),
   member(TEST_DATA, Tests),
   ppl_dimension_test_data(TEST_DATA, space_dimension, Dim).

% Optimization, bound and affine tests also exercise fractional bounds.
% Other test families still assume exactly stored bounds.
choose_maxmin_test(TEST_DATA, Dim) :-
   choose_test(TEST_DATA, Dim).
choose_maxmin_test(fractional_bounded_interval_or_shifted_lattice, 1).

choose_box_bound_test(Test, Dim) :- choose_maxmin_test(Test, Dim).
choose_box_bound_test(open_unit_interval, 1).

% A powerset fixture initially contains one disjunct with the same storage
% policy as its underlying domain.
ppl_test_base_class(Class, Base) :-
   atom(Class),
   (atom_concat(ppl_Pointset_Powerset_, Name, Class)
   -> atom_concat(ppl_, Name, Inner), ppl_test_base_class(Inner, Base)
   ;  Base = Class).

% Grids accept equality only. Strict relations also apply to NNC powersets.
ppl_generalized_affine_test_relation(Class, Topology, Op) :-
   ppl_test_base_class(Class, Base),
   (Base == ppl_Grid
   -> Op = (=)
   ; (Topology == t_NNC_ ; Base == ppl_NNC_Polyhedron)
   -> member(Op, [>=, =<, =, >, <])
   ;  member(Op, [>=, =<, =])
   ).

% These domains store integral interval endpoints or difference bounds;
% their concrete variables are still rational, so 3/2 rounds outward to 1.
ppl_integral_bounds_class(Class) :-
   ppl_test_base_class(Class, Base),
   member(Base, [ppl_Z_Box, ppl_Int8_Box, ppl_Int16_Box,
                  ppl_Int32_Box, ppl_Int64_Box,
                  ppl_BD_Shape_int8_t, ppl_BD_Shape_int16_t,
                  ppl_BD_Shape_int32_t, ppl_BD_Shape_int64_t,
                  ppl_BD_Shape_mpz_class]).
ppl_integral_bounds_class(Class) :-
   ppl_unsigned_box_class(Class).

ppl_unsigned_box_class(Class) :-
   ppl_test_base_class(Class, Base),
   member(Base, [ppl_Uint8_Box, ppl_Uint16_Box, ppl_Uint32_Box, ppl_Uint64_Box]).

% In an unsigned box, {-1} is approximated by (-infinity, 0].
% Reuse the lower half-line fixture's expectations for that represented set.
ppl_represented_test_data(Class, Test, Represented_Test) :-
   (Test == negative_unit_singleton, ppl_unsigned_box_class(Class)
   -> Represented_Test = lower_unbounded_interval_or_even_lattice
   ;  Represented_Test = Test).

% The fractional Grid fixture is the lattice 3/2 + (7/2)Z. Its convex
% interval counterpart contains 5/2, but the lattice does not.
ppl_relation_test_data_for_domain(Class, Test, Kind, R, Expected) :-
   ppl_represented_test_data(Class, Test, Represented_Test),
   (Represented_Test == fractional_bounded_interval_or_shifted_lattice,
    Kind == generator, ppl_test_base_class(Class, ppl_Grid)
   -> make_vars(1, [A]), R = point(5*A, 2), Expected = []
   ;  ppl_relation_test_data(Represented_Test, Kind, R, Flags),
      ppl_relation_flags_for_domain(Class, Flags, Expected)
   ).

% Product descriptors report component-proven inclusion/disjointness/saturation,
% but do not infer strict intersection (PPL-SPEC-001445).
ppl_relation_flags_for_domain(Class, Flags, Expected) :-
   ((atom_concat(ppl_Constraints_Product_, _, Class)
     ; atom_concat(ppl_Shape_Preserving_Product_, _, Class))
   -> ppl_remove_strict_intersection(Flags, Expected)
   ;  Expected = Flags).

ppl_remove_strict_intersection([], []).
ppl_remove_strict_intersection([strictly_intersects|Flags], Expected) :-
   !, ppl_remove_strict_intersection(Flags, Expected).
ppl_remove_strict_intersection([Flag|Flags], [Flag|Expected]) :-
   ppl_remove_strict_intersection(Flags, Expected).

% Optimization expectations describe the represented object.
ppl_maxmin_test_data_for_domain(Class, Test, Topology, Constrainer, Operation,
                               LE, N, D, Included, Point, Success) :-
   ppl_represented_test_data(Class, Test, Represented_Test),
   (Represented_Test == fractional_bounded_interval_or_shifted_lattice,
    Constrainer == constraint, Operation == minimize,
    ppl_integral_bounds_class(Class)
   ->
     make_vars(1, [LE]),
     N = 1, D = 1, Included = true, Point = point(LE), Success = true
   ;
     ppl_maxmin_test_data(Represented_Test, Topology, Constrainer, Operation,
                         LE, N, D, Included, Point, Success)
   ).

ppl_box_bound_test_data(Class, Test, Side, Var, N, D, Closed, Success) :-
   (Side == lower -> Operation = minimize ; Side == upper, Operation = maximize),
   (Test == open_unit_interval
   ->
     make_vars(1, [Var]),
     (Side == lower -> N = 0 ; N = 1),
     D = 1, Success = true,
     (ppl_integral_bounds_class(Class) -> Closed = true ; Closed = false)
   ;
     ppl_maxmin_test_data_for_domain(Class, Test, t_, constraint, Operation,
                                    Var, N, D, Closed, _, Success)
   ).

ppl_build_test_data(open_unit_interval, _, constraints, [A > 0, A < 1]) :-
   make_vars(1, [A]).

ppl_affine_singleton_test_data(affine_image, A, 4*A + 2, 2, [A = 3]) :-
   make_vars(1, [A]).
ppl_affine_singleton_test_data(affine_preimage, A, 4*A - 6, 2, [A = 2]) :-
   make_vars(1, [A]).
ppl_affine_singleton_test_data(affine_image, A, A, 2, [2*A = 1]) :-
   make_vars(1, [A]).
ppl_affine_singleton_test_data(affine_preimage, A, 2*A, 1, [2*A = 1]) :-
   make_vars(1, [A]).

% Integral octagons can store a half-integral unary bound, but the general
% affine algorithm rounds its intermediate bounds to integers.  Check
% sound containment within the unit interval while allowing better precision.
ppl_affine_singleton_envelope(Class, [2*A = 1], [A >= 0, A =< 1]) :-
   ppl_integral_octagon_class(Class).

% Scaling the fractional fixture out and back can similarly round its
% lower endpoint from 3/2 to 1.
ppl_affine_roundtrip_envelope(Class,
                            fractional_bounded_interval_or_shifted_lattice,
                            [A >= 1, A =< 5]) :-
   ppl_integral_octagon_class(Class),
   make_vars(1, [A]).

ppl_integral_octagon_class(Class) :-
   ppl_test_base_class(Class, Base),
   member(Base, [ppl_Octagonal_Shape_int8_t, ppl_Octagonal_Shape_int16_t,
                 ppl_Octagonal_Shape_int32_t, ppl_Octagonal_Shape_int64_t,
                 ppl_Octagonal_Shape_mpz_class]).

% Unsigned interval evaluation of a negative constant can lose the lower
% bound on a translation round trip.  Enclosing the negative constant by
% an interval with upper bound zero permits the translated upper bound;
% tighter results remain acceptable.
ppl_unsigned_translation_constraints(Class, Test, Constraints) :-
   (Test == one_dimensional_empty
   -> Constraints = [0 = 1]
   ;
     ppl_maxmin_test_data_for_domain(Class, Test, t_, constraint, maximize,
                                    A, N, D, _, _, Bounded),
     (Bounded == true
     -> Upper is N + 5*D, Constraints = [D*A =< Upper]
     ;  Constraints = [])
   ).

% Compare witnesses without requiring a Polyhedron interface.  Kind is part
% of the contract: an attained optimum uses point, otherwise closure_point.
% Equivalent homogeneous expressions and divisors denote the same point.
ppl_maxmin_points_equal(Dim, Point1, Point2) :-
   ground(Point1), ground(Point2),
   ppl_maxmin_point_data(Point1, Kind, Expr1, D1),
   ppl_maxmin_point_data(Point2, Kind, Expr2, D2),
   ppl_maxmin_coordinates_equal(0, Dim, Expr1, D1, Expr2, D2).

ppl_maxmin_point_data(point(Expr), point, Expr, 1).
ppl_maxmin_point_data(closure_point(Expr), closure_point, Expr, 1).
ppl_maxmin_point_data(point(Expr, D), point, Expr, D) :-
   integer(D), D > 0.
ppl_maxmin_point_data(closure_point(Expr, D), closure_point, Expr, D) :-
   integer(D), D > 0.

ppl_maxmin_coordinates_equal(I, Dim, Expr1, D1, Expr2, D2) :-
   ppl_maxmin_coefficient(Expr1, Dim, I, N1),
   ppl_maxmin_coefficient(Expr2, Dim, I, N2),
   N1 * D2 =:= N2 * D1,
   Next is I + 1,
   (Next < Dim
   -> ppl_maxmin_coordinates_equal(Next, Dim, Expr1, D1, Expr2, D2)
   ;  true).

% Homogeneous expressions emitted by the interface contain zero, variables,
% integer multiples and sums.  Check once even in dimension zero, so a
% nonzero or out-of-dimension coordinate cannot masquerade as the origin.
ppl_maxmin_coefficient(0, _, _, 0).
ppl_maxmin_coefficient('$VAR'(J), Dim, I, N) :-
   integer(J), J >= 0, J < Dim,
   (I == J -> N = 1 ; N = 0).
ppl_maxmin_coefficient(C * Expr, Dim, I, N) :-
   integer(C),
   ppl_maxmin_coefficient(Expr, Dim, I, M),
   N is C * M.
ppl_maxmin_coefficient(Expr1 + Expr2, Dim, I, N) :-
   ppl_maxmin_coefficient(Expr1, Dim, I, N1),
   ppl_maxmin_coefficient(Expr2, Dim, I, N2),
   N is N1 + N2.

choose_2_tests(TEST_DATA1, TEST_DATA2, Dim) :-
   all_tests(0, Tests0),
   all_tests(1, Tests1),
   (
     (member(TEST_DATA1, Tests0),
      member(TEST_DATA2, Tests0)) ;
     (member(TEST_DATA1, Tests1),
      member(TEST_DATA2, Tests1))
   ),
   ppl_dimension_test_data(TEST_DATA1, space_dimension, Dim),
   ppl_dimension_test_data(TEST_DATA2, space_dimension, Dim).

ppl_initial_test_system(constraint, universe).
ppl_initial_test_system(congruence, universe).
ppl_initial_test_system(generator, empty).
ppl_initial_test_system(grid_generator, empty).

predicate_exists(Predicate) :-
  all_class_dependent_predicates(List_of_Predicates),
  member(Predicate, List_of_Predicates).


%%%%%%%%%%%% predicates for test data %%%%%%%%%%%%%%%%%%%%%%%%%%%%

/* Test data for test zero_dimensional_empty (an empty object in 0 dimensions) */

ppl_build_test_data(zero_dimensional_empty, _Topology, constraints, [0 = 1]).
ppl_build_test_data(zero_dimensional_empty, _Topology, generators, []).
ppl_build_test_data(zero_dimensional_empty, _Topology, congruences, [(0 =:= 1) / 0]).
ppl_build_test_data(zero_dimensional_empty, _Topology, grid_generators, []).

ppl_dimension_test_data(zero_dimensional_empty, _, 0).

ppl_relation_test_data(zero_dimensional_empty, constraint, 0 = 1, Rel) :-
  Rel = [saturates, is_included, is_disjoint]
  ; Rel = [saturates, is_disjoint, is_included]
  ; Rel = [is_included, is_disjoint, saturates]
  ; Rel = [is_included, saturates, is_disjoint]
  ; Rel = [is_disjoint, is_included, saturates]
  ; Rel = [is_disjoint, saturates, is_included]
  ; Rel = [is_disjoint, is_included]
  ; Rel = [is_included, is_disjoint].
ppl_relation_test_data(zero_dimensional_empty, generator, point(0), []).
ppl_relation_test_data(zero_dimensional_empty, congruence, (0 =:= 1) / 0, Rel) :-
  Rel = [saturates, is_included, is_disjoint]
  ; Rel = [saturates, is_disjoint, is_included]
  ; Rel = [is_included, is_disjoint, saturates]
  ; Rel = [is_included, saturates, is_disjoint]
  ; Rel = [is_disjoint, is_included, saturates]
  ; Rel = [is_disjoint, saturates, is_included]
  ; Rel = [is_disjoint, is_included]
  ; Rel = [is_included, is_disjoint].
ppl_relation_test_data(zero_dimensional_empty, grid_generator, grid_point(0), []).

ppl_property_test_data(zero_dimensional_empty, _, _, is_empty).
ppl_property_test_data(zero_dimensional_empty, _, _, is_bounded).
ppl_property_test_data(zero_dimensional_empty, _, _, is_topologically_closed).
ppl_property_test_data(zero_dimensional_empty, _, _, is_discrete).

ppl_bounds_test_data(zero_dimensional_empty, _, 0, _, true).

ppl_maxmin_test_data(zero_dimensional_empty, _Topology, _, _, 0, _, _, _, _, false).

ppl_frequency_test_data(zero_dimensional_empty, _Topology, _, 0, _, _, _, _, false).

/* Test data for test one_dimensional_empty (an empty object in 1 dimension) */

ppl_build_test_data(one_dimensional_empty, _Topology, constraints, CS) :-
  (make_vars(1, [A]),
   CS = [A >= 1, A =< 0]).
ppl_build_test_data(one_dimensional_empty, _Topology, generators, []).
ppl_build_test_data(one_dimensional_empty, _Topology, congruences, CS) :-
  (make_vars(1, [A]),
   CS = [(A =:= 1) / 2, (A =:= 0) / 2]).
ppl_build_test_data(one_dimensional_empty, _Topology, grid_generators, []).

ppl_dimension_test_data(one_dimensional_empty, space_dimension, 1).
ppl_dimension_test_data(one_dimensional_empty, affine_dimension, 0).

ppl_relation_test_data(one_dimensional_empty, constraint, 0 = 1, Rel) :-
  Rel = [saturates, is_included, is_disjoint]
  ; Rel = [saturates, is_disjoint, is_included]
  ; Rel = [is_included, is_disjoint, saturates]
  ; Rel = [is_included, saturates, is_disjoint]
  ; Rel = [is_disjoint, is_included, saturates]
  ; Rel = [is_disjoint, saturates, is_included]
  ; Rel = [is_disjoint, is_included]
  ; Rel = [is_included, is_disjoint].
ppl_relation_test_data(one_dimensional_empty, generator, point(0), []).
ppl_relation_test_data(one_dimensional_empty, congruence, (0 =:= 1) / 0, Rel) :-
  Rel = [saturates, is_included, is_disjoint]
  ; Rel = [saturates, is_disjoint, is_included]
  ; Rel = [is_included, is_disjoint, saturates]
  ; Rel = [is_included, saturates, is_disjoint]
  ; Rel = [is_disjoint, is_included, saturates]
  ; Rel = [is_disjoint, saturates, is_included]
  ; Rel = [is_disjoint, is_included]
  ; Rel = [is_included, is_disjoint].
ppl_relation_test_data(one_dimensional_empty, grid_generator, grid_point(0), []).

ppl_property_test_data(one_dimensional_empty, _, _, is_empty).
ppl_property_test_data(one_dimensional_empty, _, _, is_bounded).
ppl_property_test_data(one_dimensional_empty, _, _, is_topologically_closed).
ppl_property_test_data(one_dimensional_empty, _, _, is_discrete).

ppl_bounds_test_data(one_dimensional_empty, _, A, _, true) :-
  make_vars(1, [A]).

ppl_maxmin_test_data(one_dimensional_empty, _Topology, _, _, 0, _, _, _, _, false).

ppl_frequency_test_data(one_dimensional_empty, _Topology, _, 0, _, _, _, _, false).

ppl_constrains_test_data(one_dimensional_empty, _, true).

/* Test data for test zero_dimensional_universe (a universe object in 0 dimensions) */

ppl_build_test_data(zero_dimensional_universe, _Topology, constraints, []).
ppl_build_test_data(zero_dimensional_universe, _Topology, generators, [point(0)]).
ppl_build_test_data(zero_dimensional_universe, _Topology, congruences, []).
ppl_build_test_data(zero_dimensional_universe, _Topology, grid_generators, [grid_point(0)]).

ppl_dimension_test_data(zero_dimensional_universe, _, 0).

ppl_relation_test_data(zero_dimensional_universe, constraint, 0 = 0, Rel) :-
  Rel = [saturates, is_included] ; Rel = [is_included, saturates]
  ; Rel = [is_included].
ppl_relation_test_data(zero_dimensional_universe, generator, point(0), [subsumes]).
ppl_relation_test_data(zero_dimensional_universe, congruence, (0 =:= 0) / 0, Rel) :-
  Rel = [saturates, is_included] ; Rel = [is_included, saturates]
  ; Rel = [is_included].
ppl_relation_test_data(zero_dimensional_universe, grid_generator, grid_point(0), [subsumes]).

ppl_property_test_data(zero_dimensional_universe, _, _, is_universe).
ppl_property_test_data(zero_dimensional_universe, _, _, is_bounded).
ppl_property_test_data(zero_dimensional_universe, _, _, is_topologically_closed).
ppl_property_test_data(zero_dimensional_universe, _, _, is_discrete).
ppl_property_test_data(zero_dimensional_universe, _, _, contains_integer_point).

ppl_bounds_test_data(zero_dimensional_universe, _, 0, _, true).

ppl_maxmin_test_data(zero_dimensional_universe, _Topology, constraint, _, 0, 0, 1, true,
                     point(0), true).
ppl_maxmin_test_data(zero_dimensional_universe, _Topology, congruence, _, 0, 0, 1, true,
                     point(0), true).

ppl_frequency_test_data(zero_dimensional_universe, _Topology, _, 0, 0, 1, 0, 1, true).

/* Test data for test one_dimensional_universe (a universe object in 1 dimension) */

ppl_build_test_data(one_dimensional_universe, _Topology, constraints, CS) :-
  (make_vars(1, [A]),
   CS = [A = A]).
ppl_build_test_data(one_dimensional_universe, _Topology, generators, GS) :-
  (make_vars(1, [A]),
   GS = [point(0), line(A)]).
ppl_build_test_data(one_dimensional_universe, _Topology, congruences, CS) :-
  (make_vars(1, [A]),
   CS = [(A =:= A) / 0]).
ppl_build_test_data(one_dimensional_universe, _Topology, grid_generators, GS) :-
  (make_vars(1, [A]),
   GS = [grid_point(0), grid_line(A)]).

ppl_dimension_test_data(one_dimensional_universe, _, 1).

ppl_relation_test_data(one_dimensional_universe, constraint, A = 0, [strictly_intersects]) :-
  make_vars(1, [A]).
ppl_relation_test_data(one_dimensional_universe, generator, point(0), [subsumes]).
ppl_relation_test_data(one_dimensional_universe, congruence, (A =:= 0) / 0, [strictly_intersects]) :-
  make_vars(1, [A]).
ppl_relation_test_data(one_dimensional_universe, grid_generator, grid_point(0), [subsumes]).

ppl_property_test_data(one_dimensional_universe, _, _, is_universe).
ppl_property_test_data(one_dimensional_universe, _, _, is_topologically_closed).
ppl_property_test_data(one_dimensional_universe, _, _, contains_integer_point).

ppl_bounds_test_data(one_dimensional_universe, _, A, _, false) :-
  make_vars(1, [A]).

ppl_maxmin_test_data(one_dimensional_universe, _Topology, _, _, A, _, _, _, _, false) :-
   make_vars(1, [A]).

ppl_frequency_test_data(one_dimensional_universe, _Topology, _, 0, 0, 1, 0, 1, true).

ppl_constrains_test_data(one_dimensional_universe, _, false).

/* Test data for test positive_unit_singleton and negative_unit_singleton
   (an object in 1 dimension with a single point) */

ppl_build_test_data(positive_unit_singleton, _Topology, constraints, CS) :-
  (make_vars(1, [A]),
   CS = [A = 1]).

ppl_build_test_data(positive_unit_singleton, _Topology, generators, GS) :-
  (make_vars(1, [A]),
   GS = [point(1*A)]).
ppl_build_test_data(positive_unit_singleton, _Topology, congruences, CS) :-
  (make_vars(1, [A]),
   CS = [(A =:= 1) / 0]).
ppl_build_test_data(positive_unit_singleton, _Topology, grid_generators, GS) :-
  (make_vars(1, [A]),
   GS = [grid_point(1*A)]).

ppl_dimension_test_data(positive_unit_singleton, space_dimension, 1).
ppl_dimension_test_data(positive_unit_singleton, affine_dimension, 0).

ppl_relation_test_data(positive_unit_singleton, constraint, A = 0, [is_disjoint]) :-
  make_vars(1, [A]).
ppl_relation_test_data(positive_unit_singleton, generator, point(0), []).
ppl_relation_test_data(positive_unit_singleton, congruence, (A =:= 0) / 0, [is_disjoint]) :-
  make_vars(1, [A]).
ppl_relation_test_data(positive_unit_singleton, grid_generator, grid_point(0), []).

ppl_property_test_data(positive_unit_singleton, _, _, is_bounded).
ppl_property_test_data(positive_unit_singleton, _, _, is_topologically_closed).
ppl_property_test_data(positive_unit_singleton, _, _, contains_integer_point).
ppl_property_test_data(positive_unit_singleton, _, _, is_discrete).

ppl_bounds_test_data(positive_unit_singleton, _, A, _, true) :-
  make_vars(1, [A]).

ppl_maxmin_test_data(positive_unit_singleton, _Topology, constraint, _, A, 1, 1, true,
                     point(A), true) :-
   make_vars(1, [A]).
ppl_maxmin_test_data(positive_unit_singleton, _Topology, congruence, _, A, 1, 1, true,
             point(A), true) :-
   make_vars(1, [A]).

ppl_frequency_test_data(positive_unit_singleton, _Topology, _, A, 0, 1, 1, 1, true) :-
   make_vars(1, [A]).

ppl_constrains_test_data(positive_unit_singleton, _, true).

ppl_build_test_data(negative_unit_singleton, _Topology, constraints, CS) :-
  (make_vars(1, [A]),
   CS = [A = -1]).
ppl_build_test_data(negative_unit_singleton, _Topology, generators, GS) :-
  (make_vars(1, [A]),
   GS = [point(-1*A)]).
ppl_build_test_data(negative_unit_singleton, _Topology, congruences, CS) :-
  (make_vars(1, [A]),
   CS = [(A =:= -1) / 0]).
ppl_build_test_data(negative_unit_singleton, _Topology, grid_generators, GS) :-
  (make_vars(1, [A]),
   GS = [grid_point(-1*A)]).

ppl_dimension_test_data(negative_unit_singleton, space_dimension, 1).
ppl_dimension_test_data(negative_unit_singleton, affine_dimension, 0).

ppl_relation_test_data(negative_unit_singleton, constraint, A = 0, [is_disjoint]) :-
  make_vars(1, [A]).
ppl_relation_test_data(negative_unit_singleton, generator, point(0), []).
ppl_relation_test_data(negative_unit_singleton, congruence, (A =:= 0) / 0, [is_disjoint]) :-
  make_vars(1, [A]).
ppl_relation_test_data(negative_unit_singleton, grid_generator, grid_point(0), []).

ppl_property_test_data(negative_unit_singleton, _, _, is_bounded).
ppl_property_test_data(negative_unit_singleton, _, _, is_topologically_closed).
ppl_property_test_data(negative_unit_singleton, _, _, contains_integer_point).
ppl_property_test_data(negative_unit_singleton, _, _, is_discrete).

ppl_bounds_test_data(negative_unit_singleton, _, A, _, true) :-
  make_vars(1, [A]).

ppl_maxmin_test_data(negative_unit_singleton, _Topology, constraint, _, A, -1, 1, true,
                     point(-1*A), true) :-
   make_vars(1, [A]).
ppl_maxmin_test_data(negative_unit_singleton, _Topology, congruence, _, A, -1, 1, true,
             point(-1*A), true) :-
   make_vars(1, [A]).

ppl_frequency_test_data(negative_unit_singleton, _Topology, _, A, 0, 1, -1, 1, true) :-
   make_vars(1, [A]).

ppl_constrains_test_data(negative_unit_singleton, _, true).

/* Test data for test upper_unbounded_interval_or_unit_lattice,
            a non-universe object in 1 dimension with no upper bound */

ppl_build_test_data(upper_unbounded_interval_or_unit_lattice, T, constraints, CS) :-
  (\+ T == t_NNC_,
   make_vars(1, [A]),
   CS = [A >= 0]).
ppl_build_test_data(upper_unbounded_interval_or_unit_lattice, T, generators, GS) :-
  (\+ T == t_NNC_,
   make_vars(1, [A]),
   GS = [point(0*A), ray(A)]).
ppl_build_test_data(upper_unbounded_interval_or_unit_lattice, t_NNC_, constraints, CS) :-
  (make_vars(1, [A]),
   CS = [A > 0]).
ppl_build_test_data(upper_unbounded_interval_or_unit_lattice, t_NNC_, generators, GS) :-
  (make_vars(1, [A]),
   GS = [point(A), closure_point(0*A), ray(A)]).
ppl_build_test_data(upper_unbounded_interval_or_unit_lattice, _Topology, congruences, CS) :-
  (make_vars(1, [A]),
   CS = [A =:= 0]).
ppl_build_test_data(upper_unbounded_interval_or_unit_lattice, _Topology, grid_generators, GS) :-
  (make_vars(1, [A]),
   GS = [grid_point(0*A), parameter(1*A)]).

ppl_dimension_test_data(upper_unbounded_interval_or_unit_lattice, _, 1).

ppl_relation_test_data(upper_unbounded_interval_or_unit_lattice, constraint, A =< 3, [strictly_intersects]) :-
  make_vars(1, [A]).
ppl_relation_test_data(upper_unbounded_interval_or_unit_lattice, generator, point(3*A), [subsumes]) :-
  make_vars(1, [A]).
ppl_relation_test_data(upper_unbounded_interval_or_unit_lattice, congruence, (2*A =:= 1) / 3,
                                              [strictly_intersects]) :-
  make_vars(1, [A]).
ppl_relation_test_data(upper_unbounded_interval_or_unit_lattice, grid_generator, grid_point(3*A), [subsumes]) :-
  make_vars(1, [A]).

ppl_property_test_data(upper_unbounded_interval_or_unit_lattice, T, _, is_topologically_closed) :-
  \+ T == t_NNC_.
ppl_property_test_data(upper_unbounded_interval_or_unit_lattice, _, _, contains_integer_point).
ppl_property_test_data(upper_unbounded_interval_or_unit_lattice, _, congruence, is_discrete).

ppl_bounds_test_data(upper_unbounded_interval_or_unit_lattice, _, A, above, false) :-
  make_vars(1, [A]).
ppl_bounds_test_data(upper_unbounded_interval_or_unit_lattice, constraint, A, below, true) :-
  make_vars(1, [A]).
ppl_bounds_test_data(upper_unbounded_interval_or_unit_lattice, congruence, A, below, false) :-
  make_vars(1, [A]).

ppl_maxmin_test_data(upper_unbounded_interval_or_unit_lattice, T, constraint, maximize, A, _, _, _, _, false) :-
   (T = t_ ; T = t_C_), make_vars(1, [A]).

ppl_maxmin_test_data(upper_unbounded_interval_or_unit_lattice, T, constraint, minimize, A, 0, 1, true,
                     point(0), true) :-
   (T = t_ ; T = t_C_), make_vars(1, [A]).
ppl_maxmin_test_data(upper_unbounded_interval_or_unit_lattice, t_NNC_, constraint, maximize, A, _, _, _,
                     _, false) :-
   make_vars(1, [A]).
ppl_maxmin_test_data(upper_unbounded_interval_or_unit_lattice, t_NNC_, constraint, minimize, A, 0, 1, false,
                     closure_point(0), true) :-
   make_vars(1, [A]).
ppl_maxmin_test_data(upper_unbounded_interval_or_unit_lattice, _, congruence, _, A, _, _, _, _, false) :-
   make_vars(1, [A]).

ppl_frequency_test_data(upper_unbounded_interval_or_unit_lattice, _Topology, constraint, A, _, _, _, _, false) :-
   make_vars(1, [A]).

ppl_frequency_test_data(upper_unbounded_interval_or_unit_lattice, _Topology, congruence, A, 1, 1, 0, 1, true) :-
   make_vars(1, [A]).

ppl_constrains_test_data(upper_unbounded_interval_or_unit_lattice, _, true).

/* Test data for test lower_unbounded_interval_or_even_lattice,
    a non-universe object in 1 dimension with no lower bound */

ppl_build_test_data(lower_unbounded_interval_or_even_lattice, T, constraints, CS) :-
  (\+ T == t_NNC_,
   make_vars(1, [A]),
   CS = [A =< 0]).
ppl_build_test_data(lower_unbounded_interval_or_even_lattice, T, generators, GS) :-
  (\+ T == t_NNC_,
   make_vars(1, [A]),
   GS = [point(0*A), ray(-1*A)]).
ppl_build_test_data(lower_unbounded_interval_or_even_lattice, t_NNC_, constraints, CS) :-
  (make_vars(1, [A]),
   CS = [A < 0]).
ppl_build_test_data(lower_unbounded_interval_or_even_lattice, t_NNC_, generators, GS) :-
  (make_vars(1, [A]),
   GS = [point(A), closure_point(0*A), ray(-1*A)]).
ppl_build_test_data(lower_unbounded_interval_or_even_lattice, _Topology, congruences, CS) :-
  (make_vars(1, [A]),
   CS = [(A =:= 0) / 2]).
ppl_build_test_data(lower_unbounded_interval_or_even_lattice, _Topology, grid_generators, GS) :-
  (make_vars(1, [A]),
   GS = [grid_point(0*A), parameter(-2*A)]).

ppl_dimension_test_data(lower_unbounded_interval_or_even_lattice, _, 1).

ppl_relation_test_data(lower_unbounded_interval_or_even_lattice, constraint, A >= -3, [strictly_intersects]) :-
  make_vars(1, [A]).
ppl_relation_test_data(lower_unbounded_interval_or_even_lattice, generator, point(-4*A), [subsumes]) :-
  make_vars(1, [A]).
ppl_relation_test_data(lower_unbounded_interval_or_even_lattice, congruence, (2*A =:= 1) / 3,
                                              [strictly_intersects]) :-
  make_vars(1, [A]).
ppl_relation_test_data(lower_unbounded_interval_or_even_lattice, grid_generator, grid_point(6*A), [subsumes]) :-
  make_vars(1, [A]).

ppl_property_test_data(lower_unbounded_interval_or_even_lattice, T, _, is_topologically_closed) :-
  \+ T == t_NNC_.
ppl_property_test_data(lower_unbounded_interval_or_even_lattice, _, _, contains_integer_point).
ppl_property_test_data(lower_unbounded_interval_or_even_lattice, _, congruence, is_discrete).

ppl_bounds_test_data(lower_unbounded_interval_or_even_lattice, _, A, below, false) :-
  make_vars(1, [A]).
ppl_bounds_test_data(lower_unbounded_interval_or_even_lattice, constraint, A, above, true) :-
  make_vars(1, [A]).
ppl_bounds_test_data(lower_unbounded_interval_or_even_lattice, congruence, A, above, false) :-
  make_vars(1, [A]).

ppl_maxmin_test_data(lower_unbounded_interval_or_even_lattice, T, constraint, minimize, A, _, _, _, _, false) :-
   (T = t_ ; T = t_C_), make_vars(1, [A]).

ppl_maxmin_test_data(lower_unbounded_interval_or_even_lattice, T, constraint, maximize, A, 0, 1, true,
                     point(0), true) :-
   (T = t_ ; T = t_C_), make_vars(1, [A]).
ppl_maxmin_test_data(lower_unbounded_interval_or_even_lattice, t_NNC_, constraint, minimize, A, _, _, _,
                     _, false) :-
   make_vars(1, [A]).
ppl_maxmin_test_data(lower_unbounded_interval_or_even_lattice, t_NNC_, constraint, maximize, A, 0, 1, false,
                     closure_point(0), true) :-
   make_vars(1, [A]).
ppl_maxmin_test_data(lower_unbounded_interval_or_even_lattice, _, congruence, _, A, _, _, _, _, false) :-
   make_vars(1, [A]).

ppl_frequency_test_data(lower_unbounded_interval_or_even_lattice, _Topology, constraint, A, _, _, _, _, false) :-
   make_vars(1, [A]).

ppl_frequency_test_data(lower_unbounded_interval_or_even_lattice, _Topology, congruence, A, 2, 1, 0, 1, true) :-
   make_vars(1, [A]).

ppl_constrains_test_data(lower_unbounded_interval_or_even_lattice, _, true).

/* Test data for test fractional_bounded_interval_or_shifted_lattice,
    a non-universe bounded object in 1 dimension */

ppl_build_test_data(fractional_bounded_interval_or_shifted_lattice, T, constraints, CS) :-
  (\+ T == t_NNC_,
   make_vars(1, [A]),
   CS = [2*A >= 3, A =< 5]).
ppl_build_test_data(fractional_bounded_interval_or_shifted_lattice, T, generators, GS) :-
  (\+ T == t_NNC_,
   make_vars(1, [A]),
   GS = [point(3*A, 2), point(5*A)]).
ppl_build_test_data(fractional_bounded_interval_or_shifted_lattice, t_NNC_, constraints, CS) :-
  (make_vars(1, [A]),
   CS = [2*A > 3, A < 5]).
ppl_build_test_data(fractional_bounded_interval_or_shifted_lattice, t_NNC_, generators, GS) :-
  (make_vars(1, [A]),
   GS = [point(2*A), closure_point(3*A, 2), closure_point(5*A)]).
ppl_build_test_data(fractional_bounded_interval_or_shifted_lattice, _Topology, congruences, CS) :-
  (make_vars(1, [A]),
   CS = [(2*A =:= 3) / 7]).
ppl_build_test_data(fractional_bounded_interval_or_shifted_lattice, _Topology, grid_generators, GS) :-
  (make_vars(1, [A]),
   GS = [grid_point(3*A, 2), parameter(7*A, 2)]).

ppl_dimension_test_data(fractional_bounded_interval_or_shifted_lattice, _, 1).

ppl_relation_test_data(fractional_bounded_interval_or_shifted_lattice, constraint, A >= 3, [strictly_intersects]) :-
  make_vars(1, [A]).
ppl_relation_test_data(fractional_bounded_interval_or_shifted_lattice, generator, point(5*A, 2), [subsumes]) :-
  make_vars(1, [A]).
ppl_relation_test_data(fractional_bounded_interval_or_shifted_lattice, congruence, (2*A =:= 1) / 3,
                                              [strictly_intersects]) :-
  make_vars(1, [A]).
ppl_relation_test_data(fractional_bounded_interval_or_shifted_lattice, grid_generator, grid_point(5*A), [subsumes]) :-
  make_vars(1, [A]).

ppl_property_test_data(fractional_bounded_interval_or_shifted_lattice, T, _, is_topologically_closed) :-
  \+ T == t_NNC_.
ppl_property_test_data(fractional_bounded_interval_or_shifted_lattice, _, _, contains_integer_point).
ppl_property_test_data(fractional_bounded_interval_or_shifted_lattice, _, congruence, is_discrete).

ppl_bounds_test_data(fractional_bounded_interval_or_shifted_lattice, constraint, A, above, true) :-
  make_vars(1, [A]).
ppl_bounds_test_data(fractional_bounded_interval_or_shifted_lattice, congruence, A, above, false) :-
  make_vars(1, [A]).
ppl_bounds_test_data(fractional_bounded_interval_or_shifted_lattice, constraint, A, below, true) :-
  make_vars(1, [A]).
ppl_bounds_test_data(fractional_bounded_interval_or_shifted_lattice, congruence, A, below, false) :-
  make_vars(1, [A]).

ppl_maxmin_test_data(fractional_bounded_interval_or_shifted_lattice, T, constraint, minimize, A, 3, 2, true,
                     point(3*A, 2), true) :-
   (T = t_ ; T = t_C_), make_vars(1, [A]).

ppl_maxmin_test_data(fractional_bounded_interval_or_shifted_lattice, T, constraint, maximize, A, 5, 1, true,
                     point(5*A), true) :-
   (T = t_ ; T = t_C_), make_vars(1, [A]).
ppl_maxmin_test_data(fractional_bounded_interval_or_shifted_lattice, t_NNC_, constraint, minimize, A, 3, 2, false,
                     closure_point(3*A, 2), true) :-
   make_vars(1, [A]).
ppl_maxmin_test_data(fractional_bounded_interval_or_shifted_lattice, t_NNC_, constraint, maximize, A, 5, 1, false,
                     closure_point(5*A), true) :-
   make_vars(1, [A]).
ppl_maxmin_test_data(fractional_bounded_interval_or_shifted_lattice, _, congruence, _, A, _, _, _, _, false) :-
   make_vars(1, [A]).

ppl_frequency_test_data(lower_unbounded_interval_or_even_lattice, _Topology, constraint, A, _, _, _, _, false) :-
   make_vars(1, [A]).

ppl_frequency_test_data(lower_unbounded_interval_or_even_lattice, _Topology, congruence, A, 7, 2, 3, 2, true) :-
   make_vars(1, [A]).

ppl_constrains_test_data(fractional_bounded_interval_or_shifted_lattice, _, true).

/* boxes  */

ppl_dimension_test_data(opposite_fractional_halfline_box, _, 2).
ppl_dimension_test_data(bounded_rectangle_box, _, 2).
ppl_dimension_test_data(opposite_unit_halfline_box, _, 2).

ppl_build_test_data(zero_dimensional_empty, _Topology, box, [empty]).
ppl_build_test_data(one_dimensional_empty, _Topology, box, [empty]).
ppl_build_test_data(zero_dimensional_universe, _Topology, box, []).
ppl_build_test_data(one_dimensional_universe, _Topology, box, [i(o(minf), o(pinf))]).
ppl_build_test_data(positive_unit_singleton, _Topology, box, [i(c(1), c(1))]).
ppl_build_test_data(negative_unit_singleton, _Topology, box, [i(c(-1), c(-1))]).
ppl_build_test_data(upper_unbounded_interval_or_unit_lattice, _Topology, box, [i(c(0), o(pinf))]).
ppl_build_test_data(lower_unbounded_interval_or_even_lattice, _Topology, box, [i(o(minf), c(0))]).
ppl_build_test_data(fractional_bounded_interval_or_shifted_lattice, _Topology, box, [i(c(3/2), c(5))]).
ppl_build_test_data(opposite_fractional_halfline_box, _Topology, box,
                               [i(c(1/2), o(pinf)), i(o(minf), c(-1/2))]).
ppl_build_test_data(bounded_rectangle_box, _Topology, box, [i(c(-4), c(1)), i(c(-1), c(1))]).
ppl_build_test_data(opposite_unit_halfline_box, T, box, [i(c(0/2), o(pinf)), i(o(minf), c(1))]) :-
  \+ T == t_NNC_.
ppl_build_test_data(opposite_unit_halfline_box, t_NNC_, box, [i(o(0/2), o(pinf)), i(o(minf), o(1))]).

% Literal fixtures describe mathematical sets independently of query results.
ppl_literal_spec(empty(Dim), Dim, empty, [], []).
ppl_literal_spec(universe(Dim), Dim, universe, [], []).
ppl_literal_spec(singleton(Value), 1, universe, [A = Value], []) :-
   make_vars(1, [A]).
ppl_literal_spec(tuple(Values), Dim, universe, Constraints, []) :-
   length(Values, Dim), make_vars(Dim, Vars),
   ppl_coordinate_equalities(Vars, Values, Constraints).
ppl_literal_spec(interval(Lower, Upper), 1, universe,
                 [A >= Lower, A =< Upper], []) :- make_vars(1, [A]).
ppl_literal_spec(lattice(Residue, Modulus), 1, universe, [],
                 [(A =:= Residue) / Modulus]) :- make_vars(1, [A]).
ppl_literal_spec(constraints(Dim, Constraints), Dim, universe, Constraints, []).
ppl_literal_spec(system(Dim, Constraints, Congruences),
                 Dim, universe, Constraints, Congruences).

ppl_coordinate_equalities([], [], []).
ppl_coordinate_equalities([Var|Vars], [Value|Values], [Var = Value|Constraints]) :-
   ppl_coordinate_equalities(Vars, Values, Constraints).

% Post-state coordinates precede pre-state coordinates. In paired cases the
% after relation leaves the pre-state free, so ignoring before changes the answer.
ppl_rank_case(single, descending, true).
ppl_rank_case(single, stuttering, false).
ppl_rank_case(single, empty, true).
ppl_rank_case(single, universe, false).
ppl_rank_case(pair, descending, true).
ppl_rank_case(pair, stuttering, false).
ppl_rank_case(pair, empty_before, true).
ppl_rank_case(pair, empty_after, true).
ppl_rank_case(pair, universe, false).

ppl_rank_inputs(single, descending, none, tuple([1, 2])).
ppl_rank_inputs(single, stuttering, none, tuple([2, 2])).
ppl_rank_inputs(single, empty, none, empty(2)).
ppl_rank_inputs(single, universe, none, universe(2)).
ppl_rank_inputs(pair, descending, singleton(2), constraints(2, [Post = 1])) :-
   make_vars(2, [Post, _]).
ppl_rank_inputs(pair, stuttering, singleton(2), constraints(2, [Post = 2])) :-
   make_vars(2, [Post, _]).
ppl_rank_inputs(pair, empty_before, empty(1), constraints(2, [Post = 1])) :-
   make_vars(2, [Post, _]).
ppl_rank_inputs(pair, empty_after, singleton(2), empty(2)).
ppl_rank_inputs(pair, universe, universe(1), universe(2)).

ppl_rank_empty_case(empty).
ppl_rank_empty_case(empty_before).
ppl_rank_empty_case(empty_after).

ppl_rank_witness(Algorithm, Case, Witness) :-
   ground(Witness), ppl_maxmin_point_data(Witness, point, Expression, Divisor),
   ppl_maxmin_coefficient(Expression, 2, 0, Slope),
   ppl_maxmin_coefficient(Expression, 2, 1, Constant),
   (ppl_rank_empty_case(Case)
   -> true
   ;  Slope > 0,
      (Algorithm == a_MS
      -> Slope >= Divisor, 2*Slope + Constant >= 0
      ;  Algorithm == a_PR)
   ).

% On 2 -> 1, MS needs a >= 1 and 2*a+b >= 0. PR permits arbitrary
% positive scaling and a free constant. Self-loops admit neither kind.
ppl_rank_space(Algorithm, Case, Kind, Constraints) :-
   (ppl_rank_empty_case(Case)
   -> Kind = universe, Constraints = []
   ; Case == descending
   -> Kind = universe, make_vars(2, [A, B]),
      (Algorithm == a_MS -> Constraints = [A >= 1, 2*A+B >= 0]
      ; Algorithm == a_PR, Constraints = [A > 0])
   ; Kind = empty, Constraints = []
   ).

ppl_rank_quasi_space(Case, Part, Kind, Constraints) :-
   (ppl_rank_empty_case(Case)
   -> Kind = universe, Constraints = []
   ; Part == decreasing
   -> (Case == descending
      -> Kind = universe, make_vars(2, [A, _]), Constraints = [A >= 1]
      ; Kind = empty, Constraints = [])
   ; Part == bounded, Kind = universe, make_vars(2, [A, B]),
     (Case == universe -> Constraints = [A = 0, B >= 0]
     ; Constraints = [2*A+B >= 0])
   ).

% Equal unions can have different disjunct containment relationships.
ppl_comparison_case(_, universe_contains_point).
ppl_comparison_case(_, point_with_universe).
ppl_comparison_case(_, equal_points).
ppl_comparison_case(_, separated_points).
ppl_comparison_case(_, nonempty_with_empty).
ppl_comparison_case(_, empty_with_nonempty).
ppl_comparison_case(_, equal_empty).
ppl_comparison_case(_, zero_universes).
ppl_comparison_case(_, zero_empty).
ppl_comparison_case(Class, whole_with_parts) :- ppl_test_powerset(Class).
ppl_comparison_case(Class, parts_with_whole) :- ppl_test_powerset(Class).

ppl_test_powerset(Class) :- atom_concat(ppl_Pointset_Powerset_, _, Class).

ppl_comparison_inputs(_, universe_contains_point, universe(1), singleton(2)).
ppl_comparison_inputs(_, point_with_universe, singleton(2), universe(1)).
ppl_comparison_inputs(_, equal_points, singleton(2), singleton(2)).
ppl_comparison_inputs(_, separated_points, singleton(2), singleton(4)).
ppl_comparison_inputs(_, nonempty_with_empty, singleton(2), empty(1)).
ppl_comparison_inputs(_, empty_with_nonempty, empty(1), singleton(2)).
ppl_comparison_inputs(_, equal_empty, empty(1), empty(1)).
ppl_comparison_inputs(_, zero_universes, universe(0), universe(0)).
ppl_comparison_inputs(_, zero_empty, empty(0), empty(0)).
ppl_comparison_inputs(Class, whole_with_parts, Whole, Parts) :-
   ppl_comparison_union(Class, Whole, Parts).
ppl_comparison_inputs(Class, parts_with_whole, Parts, Whole) :-
   ppl_comparison_union(Class, Whole, Parts).
ppl_comparison_union(Class, Whole, Parts) :-
   (ppl_test_base_class(Class, ppl_Grid)
   -> Whole = lattice(0, 1), Parts = union(lattice(0, 2), lattice(1, 2))
   ;  Whole = interval(0, 4), Parts = union(interval(0, 2), interval(2, 4))).

% Columns: containment, strict containment, disjointness, geometric equality.
ppl_comparison_values(universe_contains_point, true, true, false, false).
ppl_comparison_values(point_with_universe, false, false, false, false).
ppl_comparison_values(equal_points, true, false, false, true).
ppl_comparison_values(separated_points, false, false, true, false).
ppl_comparison_values(nonempty_with_empty, true, true, true, false).
ppl_comparison_values(empty_with_nonempty, false, false, true, false).
ppl_comparison_values(equal_empty, true, empty_strictness, true, true).
ppl_comparison_values(zero_universes, true, false, false, true).
ppl_comparison_values(zero_empty, true, empty_strictness, true, true).
ppl_comparison_values(whole_with_parts, true, true, false, true).
ppl_comparison_values(parts_with_whole, false, false, false, true).

ppl_comparison_answer(Operation, Class, Case, Expected) :-
   ppl_comparison_values(Case, Contains, Strict, Disjoint, Equal),
   (Operation == contains -> Expected = Contains
   ; Operation == strictly_contains
   -> (Strict == empty_strictness
      -> (ppl_test_powerset(Class) -> Expected = true ; Expected = false)
      ; Expected = Strict)
   ; Operation == is_disjoint_from -> Expected = Disjoint
   ; Operation == geometrically_equals -> Expected = Equal
   ; Operation == geometrically_covers
   -> (Case == parts_with_whole -> Expected = true ; Expected = Contains)).

ppl_context_case(same, singleton(2), singleton(2), singleton(2), true).
ppl_context_case(separated, singleton(2), singleton(4), empty(1), false).
ppl_context_case(frame, tuple([2,4]), constraints(2, [A = 2]),
                 tuple([2,4]), true) :- make_vars(2, [A, _]).
ppl_context_case(different_frame, tuple([2,4]), tuple([2,6]), empty(2), false).
ppl_context_case(empty_receiver, empty(1), universe(1), empty(1), false).
ppl_context_case(empty_context, singleton(2), empty(1), empty(1), false).

% The generic wrapping algorithm constructs 2^8 in Coefficient. Boxes use
% unbounded intermediate limits instead. Check the precise overflow case;
% an overflow in any other case must fail the test.
ppl_wrap_case(_, empty_selection, tuple([10,4]), tuple([10,4]), [], completed).
ppl_wrap_case(_, empty_domain, empty(2), empty(2), [A], completed) :-
   make_vars(1, [A]).
ppl_wrap_case(Class, in_range, tuple([10,4]), tuple([10,4]), [A], Outcome) :-
   make_vars(1, [A]), ppl_test_base_class(Class, Base),
   (ppl_Coefficient_is_bounded, ppl_Coefficient_max(Max), Max < 256,
    \+ atom_concat(_, '_Box', Base)
   -> Outcome = overflow
   ; Outcome = completed).
% The literal 258 itself requires a sufficiently wide coefficient even when
% the domain boundary type is narrower.
ppl_wrap_case(Class, overflow, tuple([258,4]), Known, [A], completed) :-
   (ppl_Coefficient_is_bounded -> ppl_Coefficient_max(Max), Max >= 258 ; true),
   make_vars(2, [A,B]),
   ppl_test_base_class(Class, Base),
   (member(Base, [ppl_Int8_Box, ppl_Uint8_Box,
                  ppl_BD_Shape_int8_t, ppl_Octagonal_Shape_int8_t])
   -> Known = constraints(2, [A >= 0, A =< 255, B = 4])
   ; Known = tuple([2,4])).

ppl_integer_filter_case(_, tuple([2,4]), tuple([2,4]), exact).
ppl_integer_filter_case(Class, constraints(2, [2*A = 1, B = 4]),
                        Known, Comparison) :-
   make_vars(2, [A,B]),
   (ppl_integral_bounds_class(Class)
   -> Known = constraints(2, [A >= 0, A =< 1, B = 4]), Comparison = exact
   ; ppl_integer_filter_may_retain_half(Class)
   -> Known = constraints(2, [2*A = 1, B = 4]), Comparison = contains
   ; Known = empty(2), Comparison = exact).

% Integral octagonal bounds can store halves. Integer restriction promises
% containment and preservation of integer points, without a strict improvement
% (PPL-SPEC-001223/001224), so either the half point or empty is permitted.
ppl_integer_filter_may_retain_half(Class) :-
   ppl_test_base_class(Class, Base),
   member(Base, [ppl_Octagonal_Shape_int8_t, ppl_Octagonal_Shape_int16_t,
                  ppl_Octagonal_Shape_int32_t, ppl_Octagonal_Shape_int64_t,
                  ppl_Octagonal_Shape_mpz_class]).

% Affine fixtures use positive integral frames, also representable by unsigned
% boxes. Refining the expected inequalities naturally gives the documented
% cylindrification for Grid and the appropriate abstraction for other domains.
ppl_bounded_affine_case(Direction, Description, Lower, Upper, Denominator, Known) :-
   member(Kind, [range, denominator, equal_bounds, empty]),
   make_vars(2, [A,B]),
   (Kind == equal_bounds
   -> Lower = 3*A, Upper = 3*A, Denominator = 2,
      (Direction == affine_image -> Value = 4, Lo = 6, Hi = 6
      ; Value = 6, Lo = 4, Hi = 4)
   ; Lower = 2*A, Upper = 4*A,
     (Kind == denominator -> Denominator = 2 ; Denominator = 1),
     (Direction == affine_image
     -> Value = 4, Lo is 8 // Denominator, Hi is 16 // Denominator
     ; Value = 4, Lo = Denominator, Hi is 2 * Denominator)),
   (Kind == empty -> Description = empty(2), Known = empty(2)
   ; Description = tuple([Value,6]),
     Known = constraints(2, [A >= Lo, A =< Hi, B = 6])).

ppl_generalized_affine_case(Direction, _, _, Description, =, Expression, 2, Known) :-
   make_vars(2, [A,_]), Expression = 3*A,
   (Direction == affine_image -> Description = tuple([4,6]), Known = tuple([6,6])
   ; Description = tuple([6,6]), Known = tuple([4,6])).
ppl_generalized_affine_case(Direction, _, _, tuple([4,6]), =, B, 2, Known) :-
   make_vars(2, [_,B]),
   (Direction == affine_image -> Known = tuple([3,6]) ; Known = empty(2)).
ppl_generalized_affine_case(Direction, _, _, tuple([3,6]), =, B, 2, Known) :-
   make_vars(2, [_,B]),
   (Direction == affine_image -> Known = tuple([3,6])
   ; Known = constraints(2, [B = 6])).
ppl_generalized_affine_case(Direction, Topology, Class, Description, Op, 2*A, 1, Known) :-
   ppl_ordered_affine_relation(Topology, Class, Op), make_vars(2, [A,B]),
   (Direction == affine_image
   -> Description = tuple([2,6]), Bound = 4, Result_Op = Op
   ; Description = tuple([4,6]), Bound = 2, ppl_reverse_relation(Op, Result_Op)),
   Constraint =.. [Result_Op, A, Bound], Known = constraints(2, [Constraint, B = 6]).
ppl_generalized_affine_case(_, _, _, empty(2), =, A, 1, empty(2)) :-
   make_vars(1, [A]).

ppl_ordered_affine_relation(_, _, >=).
ppl_ordered_affine_relation(_, _, =<).
ppl_ordered_affine_relation(Topology, Class, Op) :-
   (Topology == t_NNC_ ; ppl_test_base_class(Class, ppl_NNC_Polyhedron)),
   member(Op, [>, <]).
ppl_reverse_relation(>=, =<).
ppl_reverse_relation(=<, >=).
ppl_reverse_relation(>, <).
ppl_reverse_relation(<, >).

% The affine specifications permit nonleast enclosures for these profiles.
% Keep the concrete-result lower bound and the full unchanged-coordinate
% frame as an upper bound; improvements in precision remain admissible.
ppl_affine_envelope(Form, Direction, Class, Description, Op, Expression,
                     Known, Envelope) :-
   ppl_test_base_class(Class, Base),
   make_vars(3, [_,B,C]),
   (Description = empty(_) -> Envelope = Known
   ; Form == variable, Direction == affine_preimage,
     ppl_unsigned_box_class(Class), member(Op, [>=, =<])
   -> Envelope = constraints(2, [B = 6])
   ; Form == variable, Direction == affine_preimage, Expression == B,
     (atom_concat(ppl_BD_Shape_, _, Base); atom_concat(ppl_Octagonal_Shape_, _, Base))
   -> Envelope = constraints(2, [B = 6])
   ; Form == expression,
     (Direction == affine_preimage, atom_concat(ppl_BD_Shape_, _, Base)
     ; atom_concat(ppl_Octagonal_Shape_, _, Base), Expression == 2*'$VAR'(0)+1)
   -> Envelope = constraints(3, [C = 6])
   ; Envelope = Known).

% A modular variable assignment: x' = (2*x+4)/2 + m*k. Nonzero
% positive and negative moduli denote the same period; zero means equality.
ppl_modular_affine_case(Direction, Description, 2*A+4, 2, Modulus, Known) :-
   member(Modulus, [3, -3, 0]), make_vars(2, [A,B]),
   (Direction == affine_image -> Description = tuple([2,6])
   ; Description = tuple([6,6])),
   Known = system(2, [B = 6], [(A =:= 4)/Modulus]).
ppl_modular_affine_case(_, empty(2), A, 1, 3, empty(2)) :- make_vars(1, [A]).

% Expression assignments can change several coordinates simultaneously.
% The overlap case distinguishes old-state RHS coordinates from new LHS ones.
ppl_expression_affine_case(Direction, Modulus, Description, A+B, RHS, Known) :-
   member(Kind, [constant, overlap, inconsistent, empty]),
   make_vars(3, [A,B,C]),
   (Kind == overlap
   -> RHS = 2*A+1,
      (Direction == affine_image
      -> Description = tuple([2,4,6]), Congruences = [(A+B =:= 5)/Modulus]
      ; Description = tuple([3,4,6]), Congruences = [(2*A =:= 6)/Modulus]),
      Known = system(3, [C = 6], Congruences)
   ; RHS = 7,
     (Kind == empty -> Description = empty(3), Known = empty(3)
     ; Kind == inconsistent, Direction == affine_preimage
     -> Description = tuple([2,4,6]), Known = empty(3)
     ; (Direction == affine_image
       -> Description = tuple([2,4,6]),
          Known = system(3, [C = 6], [(A+B =:= 7)/Modulus])
       ; Description = tuple([3,4,6]), Known = constraints(3, [C = 6])))).

ppl_exact_join_case(_, singleton(2), universe(1), universe(1), true).
ppl_exact_join_case(_, empty(1), singleton(2), singleton(2), true).
ppl_exact_join_case(_, singleton(2), empty(1), singleton(2), true).
ppl_exact_join_case(_, singleton(2), singleton(2), singleton(2), true).
ppl_exact_join_case(Class, Left, singleton(3), Known, Expected) :-
   (ppl_test_base_class(Class, ppl_Grid) -> Left = singleton(0)
   ; Left = interval(0,1)),
   (ppl_test_powerset(Class)
   -> Expected = true, Known = disjuncts(1, [Left, singleton(3)])
   ; Expected = false, Known = Left).

ppl_binary_case(minkowski_sum_assign, _, tuple([2,4]), tuple([1,3]), tuple([3,7])).
ppl_binary_case(minkowski_sum_assign, _, empty(1), singleton(2), empty(1)).
ppl_binary_case(minkowski_sum_assign, _, singleton(2), empty(1), empty(1)).
ppl_binary_case(intersection_assign, _, singleton(2), singleton(2), singleton(2)).
ppl_binary_case(intersection_assign, _, singleton(2), singleton(4), empty(1)).
ppl_binary_case(intersection_assign, _, universe(1), singleton(4), singleton(4)).
ppl_binary_case(intersection_assign, _, interval(0,4), interval(2,6), interval(2,4)).
ppl_binary_case(intersection_assign, _, singleton(2), empty(1), empty(1)).
ppl_binary_case(Operation, Class, singleton(2), singleton(4), Known) :-
   member(Operation, [upper_bound_assign, poly_hull_assign]),
   (ppl_test_powerset(Class)
   -> Known = disjuncts(1, [singleton(2),singleton(4)])
   ; make_vars(1, [A]), Known = system(1, [A >= 2, A =< 4], [(A =:= 0)/2])).
ppl_binary_case(Operation, _, singleton(2), universe(1), universe(1)) :-
   member(Operation, [upper_bound_assign, poly_hull_assign]).
ppl_binary_case(Operation, _, empty(1), singleton(4), singleton(4)) :-
   member(Operation, [upper_bound_assign, poly_hull_assign]).
ppl_binary_case(Operation, _, singleton(2), singleton(2), empty(1)) :-
   member(Operation, [difference_assign, poly_difference_assign]).
ppl_binary_case(Operation, _, singleton(2), singleton(4), singleton(2)) :-
   member(Operation, [difference_assign, poly_difference_assign]).
ppl_binary_case(Operation, _, empty(1), singleton(4), empty(1)) :-
   member(Operation, [difference_assign, poly_difference_assign]).
ppl_binary_case(Operation, _, singleton(2), empty(1), singleton(2)) :-
   member(Operation, [difference_assign, poly_difference_assign]).
ppl_binary_case(concatenate_assign, _, singleton(2), tuple([4,6]), tuple([2,4,6])).
ppl_binary_case(concatenate_assign, _, universe(0), tuple([4,6]), tuple([4,6])).
ppl_binary_case(concatenate_assign, _, empty(1), singleton(4), empty(2)).
ppl_binary_case(time_elapse_assign, _, tuple([2,4]), tuple([1,0]),
                 system(2, [A >= 2, B = 4], [(A =:= 0)/1])) :- make_vars(2, [A,B]).
ppl_binary_case(time_elapse_assign, _, tuple([2,4]), tuple([0,0]), tuple([2,4])).
ppl_binary_case(time_elapse_assign, _, empty(2), tuple([1,0]), empty(2)).
ppl_binary_case(time_elapse_assign, _, tuple([2,4]), empty(2), empty(2)).

ppl_unconstrain_case(single, tuple([2,4,6]), [B], constraints(3, [A = 2,C = 6])) :-
   make_vars(3, [A,B,C]).
ppl_unconstrain_case(many, tuple([2,4,6]), [], tuple([2,4,6])).
ppl_unconstrain_case(many, tuple([2,4,6]), [A,C], constraints(3, [B = 4])) :-
   make_vars(3, [A,B,C]).
ppl_unconstrain_case(Kind, empty(3), [B], empty(3)) :-
   member(Kind, [single,many]), make_vars(3, [_,B,_]).
ppl_unconstrain_case(many, empty(0), [], empty(0)).
ppl_unconstrain_case(many, universe(0), [], universe(0)).

ppl_remove_higher_case(tuple([2,4,6]), 2, tuple([2,4])).
ppl_remove_higher_case(tuple([2,4,6]), 0, universe(0)).
ppl_remove_higher_case(empty(3), 2, empty(2)).
ppl_remove_higher_case(empty(3), 0, empty(0)).
ppl_remove_higher_case(universe(3), 2, universe(2)).
ppl_remove_dimensions_case(tuple([2,4,6]), [B], tuple([2,6])) :- make_vars(2, [_,B]).
ppl_remove_dimensions_case(tuple([2,4,6]), Vars, universe(0)) :- make_vars(3, Vars).
ppl_remove_dimensions_case(empty(3), [B], empty(2)) :- make_vars(2, [_,B]).
ppl_remove_dimensions_case(empty(3), Vars, empty(0)) :- make_vars(3, Vars).

ppl_expand_case(tuple([2,4]), tuple([2,4,2,2])).
ppl_expand_case(empty(2), empty(4)).
ppl_expand_case(universe(2), universe(4)).
ppl_expand_case(system(2, [A >= 2,A =< 4,B = 6], [(A =:= 0)/2]),
                system(4, [A >= 2,A =< 4,B = 6,C >= 2,C =< 4,D >= 2,D =< 4],
                       [(A =:= 0)/2,(C =:= 0)/2,(D =:= 0)/2])) :- make_vars(4, [A,B,C,D]).
ppl_fold_case(tuple([2,4,6]), [B,C], A,
              system(1, [A >= 2,A =< 6], [(A =:= 0)/2])) :- make_vars(3, [A,B,C]).
ppl_fold_case(tuple([2,4,6,8]), [B,C], D,
              system(2, [A = 2,B >= 4,B =< 8], [(B =:= 0)/2])) :- make_vars(4, [A,B,C,D]).
ppl_fold_case(empty(3), [B,C], A, empty(1)) :- make_vars(3, [A,B,C]).

ppl_simplify_case(topological_closure_assign, _, _, empty(1), empty(1), none, none).
ppl_simplify_case(topological_closure_assign, _, _, singleton(2), singleton(2), none, none).
ppl_simplify_case(topological_closure_assign, Class, Topology, Description,
                   interval(2,4), none, none) :-
   (Topology == t_NNC_ ; ppl_test_base_class(Class, ppl_NNC_Polyhedron)),
   make_vars(1, [A]), Description = constraints(1, [A > 2,A < 4]).
ppl_simplify_case(omega_reduce, Class, _, disjuncts(1, [Whole,Part,Whole]), Whole, 3, 1) :-
   ppl_test_powerset(Class),
   (ppl_test_base_class(Class, ppl_Grid)
   -> Whole = lattice(0,1), Part = lattice(0,2)
   ; Whole = interval(0,4), Part = interval(1,2)).
ppl_simplify_case(pairwise_reduce, Class, _, disjuncts(1, [Left,Right]), Whole, 2, 1) :-
   ppl_test_powerset(Class),
   (ppl_test_base_class(Class, ppl_Grid)
   -> Left = lattice(0,2), Right = lattice(1,2), Whole = lattice(0,1)
   ; Left = interval(0,2), Right = interval(2,4), Whole = interval(0,4)).

% Standalone coverage runs with every selected-domain configuration.
ppl_check_strict_mixed_integer_feasibility :-
  make_vars(2, [A,B]),
  (ppl_is_mixed_integer_satisfiable(2, [A > 0,A < 1], [B]),
   \+ ppl_is_mixed_integer_satisfiable(2, [A > 0,A < 1], [A,B]),
   ppl_is_mixed_integer_satisfiable(2, [], [A,B]),
   ppl_is_mixed_integer_satisfiable(0, [], []),
   ppl_expect_invalid_argument(ppl_is_mixed_integer_satisfiable(1, [], [A,B])),
   ppl_expect_invalid_argument(ppl_is_mixed_integer_satisfiable(-1, [], [])),
   ppl_expect_invalid_argument(ppl_is_mixed_integer_satisfiable(2, [A > 0|bad_tail], [])),
   \+ ppl_expect_invalid_argument(throw(ppl_overflow_error('Positive overflow.'))),
   \+ ppl_expect_invalid_argument(true),
   \+ ppl_expect_invalid_argument(fail)
  -> write_success(ppl_is_mixed_integer_satisfiable)
  ; write_error(ppl_is_mixed_integer_satisfiable)).

% Wrong exceptions must not turn argument-validation regressions into passes.
ppl_expect_invalid_argument(Goal) :-
  catch(Goal, Error, true),
  nonvar(Error),
  functor(Error, ppl_invalid_argument, _).
