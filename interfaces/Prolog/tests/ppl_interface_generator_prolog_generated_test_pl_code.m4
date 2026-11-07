m4_divert(-1)

dnl This m4 file contains the code for generating the test files
dnl ppl_prolog_generated_test_<CLASS_NAME>.pl, which test
dnl the generated Prolog interface predicates
dnl and the main file ppl_prolog_generated_test_main.pl.

dnl Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
dnl Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
dnl
dnl This file is part of the Parma Polyhedra Library (PPL).
dnl
dnl The PPL is free software; you can redistribute it and/or modify it
dnl under the terms of the GNU Affero General Public License as published by
dnl the Free Software Foundation; version 3 of the License only.
dnl
dnl The PPL is distributed in the hope that it will be useful, but WITHOUT
dnl ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
dnl FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
dnl License for more details.
dnl
dnl You should have received a copy of the GNU Affero General Public License
dnl along with this program; if not, see <https://www.gnu.org/licenses/>.
dnl
dnl For the most up-to-date information see the Parma Polyhedra Library
dnl site: http://bugseng.com/products/ppl/ .

m4_define(`m4_add_build_class_code', `dnl
ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS, Dim) :-
  (clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(Dim, universe, PS),
  ppl_build_test_data(TEST_DATA, t_@TOPOLOGY@, @CONSTRAINER@s, RS),
  ppl_@CLASS@_refine_with_@CONSTRAINER@s(PS, RS)).

m4_ifelse(m4_current_group, pointset_powerset, `dnl
% Append borrowed disjuncts without joining or reducing them. This also keeps
% expected unions independent of the binary operation being tested.
ppl_@TOPOLOGY@@CLASS@_build_literal(disjuncts(Dim, Descriptions), PS) :-
  (
   !,
   clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(Dim, empty, PS),
   ppl_@CLASS@_add_literal_disjuncts(Descriptions, PS)
  ).

')`'dnl
ppl_@TOPOLOGY@@CLASS@_build_literal(union(Left, Right), PS) :-
  (
   !,
   ppl_@TOPOLOGY@@CLASS@_build_literal(Left, PS),
   ppl_@TOPOLOGY@@CLASS@_build_literal(Right, Other),
   ppl_@CLASS@_upper_bound_assign(PS, Other),
   ppl_delete_@CLASS@(Other)
  ).
ppl_@TOPOLOGY@@CLASS@_build_literal(Description, PS) :-
  (
   ppl_literal_spec(Description, Dim, Kind, Constraints, Congruences),
   clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(Dim, Kind, PS),
   ppl_@CLASS@_refine_with_constraints(PS, Constraints),
   ppl_@CLASS@_refine_with_congruences(PS, Congruences)
  ).

m4_ifelse(m4_current_group, pointset_powerset, `dnl
ppl_@CLASS@_add_literal_disjuncts([], _).
ppl_@CLASS@_add_literal_disjuncts([Description|Descriptions], PS) :-
  (
   ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Source)
  ->
   (ppl_@CLASS@_is_empty(Source)
   -> true
   ; ppl_@CLASS@_begin_iterator(Source, It),
     ppl_@CLASS@_get_disjunct(It, Disjunct),
     ppl_@CLASS@_add_disjunct(PS, Disjunct),
     ppl_delete_@CLASS@_iterator(It)),
   ppl_delete_@CLASS@(Source),
   ppl_@CLASS@_add_literal_disjuncts(Descriptions, PS)
  ).
')`'dnl

% Commit constructor cleanup alternatives before releasing their handles.
ppl_@TOPOLOGY@@CLASS@_has_literal(PS, Description) :-
  (
   ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Known)
  ->
   (m4_ifelse(m4_current_group, pointset_powerset,
      `ppl_@CLASS@_geometrically_equals_@CLASS@(PS, Known)',
      `ppl_@CLASS@_equals_@CLASS@(PS, Known)')
   -> Same = true ; Same = false),
   ppl_delete_@CLASS@(Known),
   Same == true
  ).

ppl_@TOPOLOGY@@CLASS@_has_size(_, none).
m4_ifelse(m4_current_group, pointset_powerset, `dnl
ppl_@TOPOLOGY@@CLASS@_has_size(PS, Size) :-
  (integer(Size), ppl_@CLASS@_size(PS, Size)).
')`'dnl

% Retain both semantic bounds when the domain permits a nonleast enclosure.
ppl_@TOPOLOGY@@CLASS@_has_enclosed_literal(PS, Required, Envelope) :-
  (
   Required == Envelope
  -> ppl_@TOPOLOGY@@CLASS@_has_literal(PS, Required)
  ; (ppl_@TOPOLOGY@@CLASS@_build_literal(Required, Lower),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Envelope, Upper)
    ->
     (m4_ifelse(m4_current_group, pointset_powerset,
       `ppl_@CLASS@_geometrically_covers_@CLASS@(PS, Lower),
        ppl_@CLASS@_geometrically_covers_@CLASS@(Upper, PS)',
       `ppl_@CLASS@_contains_@CLASS@(PS, Lower),
        ppl_@CLASS@_contains_@CLASS@(Upper, PS)')
     -> Included = true ; Included = false),
     ppl_delete_@CLASS@(Lower),
     ppl_delete_@CLASS@(Upper),
     Included == true)
  ).

')


m4_define(`m4_add_wdn_exn_class_code', `dnl
ppl_@CLASS@_wdn_exn_check_code(PS1, PS1_Copy, PS2, PS2_Copy) :-
  (
     ppl_@CLASS@_contains_@CLASS@(PS1, PS1_Copy),
     ppl_@CLASS@_contains_@CLASS@(PS1, PS2),
     ppl_@CLASS@_equals_@CLASS@(PS2, PS2_Copy),
     ppl_@CLASS@_OK(PS1),
     ppl_@CLASS@_OK(PS2),
     ppl_delete_@CLASS@(PS1),
     ppl_delete_@CLASS@(PS1_Copy),
     ppl_delete_@CLASS@(PS2),
     ppl_delete_@CLASS@(PS2_Copy)
  ).

ppl_@CLASS@_wdn_exn_with_tokens_check_code(PS1, PS1a, PS1_Copy, PS2, PS2_Copy,
                                           T, T1) :-
  (
     ppl_@CLASS@_contains_@CLASS@(PS1, PS1_Copy),
     ppl_@CLASS@_contains_@CLASS@(PS1a, PS1_Copy),
     ppl_@CLASS@_contains_@CLASS@(PS1, PS2),
     ppl_@CLASS@_contains_@CLASS@(PS1a, PS1),
     ppl_@CLASS@_equals_@CLASS@(PS2, PS2_Copy),
     (T == 1
     ->
       ppl_@CLASS@_equals_@CLASS@(PS1, PS1a)
     ;
       T == 0,
       ppl_@CLASS@_equals_@CLASS@(PS1, PS1_Copy)
     ),
     T1 == 0,
     ppl_@CLASS@_OK(PS1),
     ppl_@CLASS@_OK(PS1a),
     ppl_@CLASS@_OK(PS2),
     ppl_delete_@CLASS@(PS1),
     ppl_delete_@CLASS@(PS1a),
     ppl_delete_@CLASS@(PS1_Copy),
     ppl_delete_@CLASS@(PS2),
     ppl_delete_@CLASS@(PS2_Copy)
  ).

')

m4_define(`m4_add_cleanup_class_code', `dnl
ppl_cleanup_@CLASS@(_).
ppl_cleanup_@CLASS@(P) :-
  (out_@CLASS@(P), fail).

ppl_cleanup_all_@CLASS@([]).
ppl_cleanup_all_@CLASS@([_|_]).
ppl_cleanup_all_@CLASS@([P|Ps]) :-
  ppl_delete_all_@CLASS@([P|Ps]).

ppl_delete_all_@CLASS@([]).
ppl_delete_all_@CLASS@([P|Ps]) :-
  (ppl_delete_@CLASS@(P),
  ppl_delete_all_@CLASS@(Ps)).

')

m4_define(`m4_add_out_class_code', `dnl
out_@CLASS@(P):-
  ((noisy(N), N < 2) -> true ;
    m4_ifelse(m4_current_group, pointset_powerset,
      `display_message([nl, @!CLASS@, P, representation,
                       cannot ,be, displayed, nl]),',
              m4_current_group, product,
      `display_message([nl, @!CLASS@, P, representation,
                       cannot ,be, displayed, nl]),',
`     ppl_@CLASS@_get_@CLASS_REPRESENT@s(P, RS),
      display_message([nl, @CLASS_REPRESENT@s, are, nl, RS, nl]),')
    fail
  ).

')

m4_define(`m4_add_out_extra_class_code', `dnl
out_@CLASS@(P) :-
  ppl_delete_@CLASS@(P).

')

dnl Note that to avoid m4 treating commas as m4 argument separators,
dnl all tests must be between `(' and `)'.
m4_divert(-1)
m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension_code',
`
ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension_3_test :-
  (
   clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(0, empty, PS),
   clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(1, empty, PS1),
   clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(0, universe, PS2),
   clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(1, universe, PS3),
   ppl_delete_@CLASS@(PS),
   ppl_delete_@CLASS@(PS1),
   ppl_delete_@CLASS@(PS2),
   ppl_delete_@CLASS@(PS3)
  ->
   fail ; true).

')

m4_define(`ppl_C_Polyhedron_OK', ppl_Polyhedron_OK`'$1)
m4_define(`ppl_NNC_Polyhedron_OK', ppl_Polyhedron_OK`'$1)

m4_define(`ppl_delete_C_Polyhedron', ppl_delete_Polyhedron`'$1)
m4_define(`ppl_delete_NNC_Polyhedron', ppl_delete_Polyhedron`'$1)

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_code',
`
ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_2_test :-
  (
   ppl_constructor_description(ppl_@FRIEND@, Description),
  (
   ppl_@FRIEND@_build_literal(Description, PS),
   clean_ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@(PS, PS1),
   ppl_@A_FRIEND@_OK(PS),
   ppl_@CLASS@_OK(PS1),
   ppl_@TOPOLOGY@@CLASS@_has_literal(PS1, Description),
   ppl_@CLASS@_refine_with_constraint(PS1, 0 = 1),
   ppl_@CLASS@_is_empty(PS1),
   ppl_@FRIEND@_has_literal(PS, Description),
   ppl_delete_@A_FRIEND@(PS),
   ppl_delete_@CLASS@(PS1)
  ->
   fail ; true)
  ).

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_code',
`
ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_3_test :-
  (
   member(Complexity, [polynomial, simplex, any]),
   ppl_constructor_description(ppl_@FRIEND@, Description),
  (
   ppl_@FRIEND@_build_literal(Description, PS),
   clean_ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity(PS, PS1,
                                                          Complexity),
   ppl_@A_FRIEND@_OK(PS),
   ppl_@CLASS@_OK(PS1),
   ppl_@TOPOLOGY@@CLASS@_has_literal(PS1, Description),
   ppl_@CLASS@_refine_with_constraint(PS1, 0 = 1),
   ppl_@CLASS@_is_empty(PS1),
   ppl_@FRIEND@_has_literal(PS, Description),
   ppl_delete_@A_FRIEND@(PS),
   ppl_delete_@CLASS@(PS1)
  ->
   fail ; true)
  ).

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_code',
`
ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_2_test :-
  (
   member(TEST_DATA, [zero_dimensional_empty, zero_dimensional_universe, one_dimensional_universe, positive_unit_singleton, negative_unit_singleton]),
   (
    ppl_build_test_data(TEST_DATA, t_@TOPOLOGY@,
                        @BUILD_REPRESENT@s, RS1),
    clean_ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s(RS1, PS1),
    ppl_build_test_data(TEST_DATA, t_@TOPOLOGY@,
                        @A_BUILD_REPRESENT@s, RS1a),
    clean_ppl_new_@TOPOLOGY@@CLASS@_from_@A_BUILD_REPRESENT@s(RS1a, PS1a),
%%    ppl_@CLASS@_equals_@CLASS@(PS1, PS1a),
    ppl_delete_@CLASS@(PS1),
    ppl_delete_@CLASS@(PS1a)
    ->
    fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_@UB_EXACT@_code', `
ppl_@CLASS@_@UB_EXACT@_2_test :-
  (
   ppl_exact_join_case(ppl_@CLASS@, Description, Right_Description,
                       Known, Expected),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Right_Description, Right),
    ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Right, Saved_Right)
   ->
    ((ppl_@CLASS@_@UB_EXACT@(Domain, Right) -> Actual = true ; Actual = false),
     Actual == Expected,
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_equals_@CLASS@(Right, Saved_Right),
     ppl_@CLASS@_OK(Domain),
     ppl_@CLASS@_OK(Right)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Saved_Right),
    ppl_delete_@CLASS@(Right),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_swap_code',
`
ppl_@CLASS@_swap_2_test :-
  (
   (
    clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(3, universe, PS),
    clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(3, empty, PS1),
    ppl_@CLASS@_swap(PS, PS1),
    (predicate_exists(ppl_@CLASS@_is_empty)
    ->
      ppl_@CLASS@_is_empty(PS),
      ppl_@CLASS@_is_universe(PS1)
    ;
      true
    ),
    ppl_@CLASS@_OK(PS),
    ppl_@CLASS@_OK(PS1),
    ppl_delete_@CLASS@(PS),
    ppl_delete_@CLASS@(PS1)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_@DIMENSION@_code',
`
ppl_@CLASS@_@DIMENSION@_2_test :-
  (
   choose_test(TEST_DATA, Space_Dim), TEST_DATA \= lower_unbounded_interval_or_even_lattice,
    (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS, Space_Dim),
     \+ppl_@CLASS@_@DIMENSION@(PS, 3),
     ppl_@CLASS@_@DIMENSION@(PS, Dim),
     ppl_dimension_test_data(TEST_DATA, @DIMENSION@, Dim1),
     ((TEST_DATA == negative_unit_singleton, @DIMENSION@ == affine_dimension)
     ->
       true
     ;
       Dim == Dim1
     ),
     ppl_delete_@CLASS@(PS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_get_@CLASS_REPRESENT@s_code', `
% Fix every coordinate so each supported representation describes the full set.
ppl_@CLASS@_get_@CLASS_REPRESENT@s_2_test :-
  (
   true,
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(tuple([2,4]), Domain),
    ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Domain, Saved),
    ppl_@CLASS@_get_@CLASS_REPRESENT@s(Domain, System),
    clean_ppl_new_@TOPOLOGY@@CLASS@_from_@CLASS_REPRESENT@s(System, Reconstructed)
   ->
    (ppl_@CLASS@_equals_@CLASS@(Domain, Reconstructed),
     ppl_@CLASS@_equals_@CLASS@(Domain, Saved),
     ppl_@CLASS@_OK(Reconstructed)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Reconstructed),
    ppl_delete_@CLASS@(Saved),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s_code', `
% Fix every coordinate so each supported representation describes the full set.
ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s_2_test :-
  (
   true,
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(tuple([2,4]), Domain),
    ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Domain, Saved),
    ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s(Domain, System),
    clean_ppl_new_@TOPOLOGY@@CLASS@_from_@CLASS_REPRESENT@s(System, Reconstructed)
   ->
    (ppl_@CLASS@_equals_@CLASS@(Domain, Reconstructed),
     ppl_@CLASS@_equals_@CLASS@(Domain, Saved),
     ppl_@CLASS@_OK(Reconstructed)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Reconstructed),
    ppl_delete_@CLASS@(Saved),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_@MEMBYTES@_code',
`
ppl_@CLASS@_@MEMBYTES@_2_test :-
  (
   choose_test(TEST_DATA, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PH, Space_Dim),
     ppl_@CLASS@_@MEMBYTES@(PH, S),
     ((noisy(N), N < 2) -> true ;
       display_message([nl, for, TEST_DATA, the, @MEMBYTES@, is, S, nl])
     ),
     ppl_delete_@CLASS@(PH)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_@BEGINEND@_iterator_code',
`
ppl_@CLASS@_@BEGINEND@_iterator_2_test :-
  (
   choose_test(TEST_DATA, _Space_Dim),
   ppl_build_test_data(TEST_DATA, t_@DISJUNCT_TOPOLOGY@, @CONSTRAINER@s, RS),
   (
     clean_ppl_new_@CLASS@_from_@CONSTRAINER@s(RS, PPS),
     ppl_@CLASS@_@BEGINEND@_iterator(PPS, It_x),
     ppl_@CLASS@_OK(PPS),
     ppl_delete_@CLASS@_iterator(It_x),
     ppl_delete_@CLASS@(PPS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_iterator_equals_iterator_code',
`
ppl_@CLASS@_iterator_equals_iterator_2_test :-
  (
   choose_test(TEST_DATA, _Space_Dim),
   ppl_build_test_data(TEST_DATA, t_@DISJUNCT_TOPOLOGY@, @CONSTRAINER@s, RS),
   (
     clean_ppl_new_@CLASS@_from_@CONSTRAINER@s(RS, PPS),
     ppl_@CLASS@_begin_iterator(PPS, It),
     ppl_@CLASS@_begin_iterator(PPS, It_begin),
     ppl_@CLASS@_iterator_equals_iterator(It, It_begin),
     ppl_@CLASS@_OK(PPS),
     ppl_delete_@CLASS@_iterator(It),
     ppl_delete_@CLASS@_iterator(It_begin),
     ppl_delete_@CLASS@(PPS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_@INCDEC@_iterator_code',
`
ppl_@CLASS@_@INCDEC@_iterator_1_test :-
  (
   choose_test(TEST_DATA, _Space_Dim),
   ppl_build_test_data(TEST_DATA, t_@DISJUNCT_TOPOLOGY@, @CONSTRAINER@s, RS),
   (
     clean_ppl_new_@CLASS@_from_@CONSTRAINER@s(RS, PPS),
     ppl_@CLASS@_begin_iterator(PPS, Itb),
     ppl_@CLASS@_begin_iterator(PPS, It_begin),
     ppl_@CLASS@_size(PPS, S),
     (S > 0
     ->
       ppl_@CLASS@_increment_iterator(Itb),
       ppl_@CLASS@_decrement_iterator(Itb)
     ),
     ppl_@CLASS@_iterator_equals_iterator(Itb, It_begin),
     ppl_@CLASS@_end_iterator(PPS, Ite),
     ppl_@CLASS@_end_iterator(PPS, It_end),
     (S > 0
     ->
       ppl_@CLASS@_decrement_iterator(Ite),
       ppl_@CLASS@_increment_iterator(Ite)
     ),
     ppl_@CLASS@_iterator_equals_iterator(Ite, It_end),
     ppl_@CLASS@_OK(PPS),
     ppl_delete_@CLASS@_iterator(Itb),
     ppl_delete_@CLASS@_iterator(It_begin),
     ppl_delete_@CLASS@_iterator(Ite),
     ppl_delete_@CLASS@_iterator(It_end),
     ppl_delete_@CLASS@(PPS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_new_@CLASS@_iterator_from_iterator_code',
`
ppl_new_@CLASS@_iterator_from_iterator_2_test :-
  (
   (
     ppl_@CLASS@_build_two_disjunct_test_object(PPS),
     ppl_@CLASS@_begin_iterator(PPS, It_begin),
     ppl_new_@CLASS@_iterator_from_iterator(It_begin, It1),
     ppl_@CLASS@_increment_iterator(It1),
     \+ppl_@CLASS@_iterator_equals_iterator(It1, It_begin),
     ppl_@CLASS@_OK(PPS),
     ppl_delete_@CLASS@_iterator(It_begin),
     ppl_delete_@CLASS@_iterator(It1),
     ppl_delete_@CLASS@(PPS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_drop_disjunct_code',
`
ppl_@CLASS@_drop_disjunct_2_test :-
  (
   (
     ppl_@CLASS@_build_two_disjunct_test_object(PPS),
     ppl_@CLASS@_size(PPS, S),
     S > 1,
     ppl_@CLASS@_begin_iterator(PPS, It),
     ppl_@CLASS@_increment_iterator(It),
     ppl_@CLASS@_drop_disjunct(PPS, It),
     S1 is S - 1,
     ppl_@CLASS@_size(PPS, S1),
     ppl_@CLASS@_decrement_iterator(It),
     ppl_@CLASS@_drop_disjunct(PPS, It),
     S2 is S1 - 1,
     ppl_@CLASS@_size(PPS, S2),
     ppl_@CLASS@_OK(PPS),
     ppl_delete_@CLASS@_iterator(It),
     ppl_delete_@CLASS@(PPS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_drop_disjuncts_code',
`
ppl_@CLASS@_drop_disjuncts_3_test :-
  (
   (
     ppl_@CLASS@_build_two_disjunct_test_object(PPS),
     ppl_@CLASS@_size(PPS, S),
     ppl_@CLASS@_begin_iterator(PPS, It_begin),
     ppl_new_@CLASS@_iterator_from_iterator(It_begin, It1),
     (S > 1
     ->
         ppl_@CLASS@_increment_iterator(It1),
         S1 is S - 1
     ;
         S1 = S
     ),
     ppl_@CLASS@_drop_disjuncts(PPS, It_begin, It1),
     S1 is S - 1,
     ppl_@CLASS@_size(PPS, S1),
     ppl_@CLASS@_OK(PPS),
     ppl_delete_@CLASS@_iterator(It_begin),
     ppl_delete_@CLASS@_iterator(It1),
     ppl_delete_@CLASS@(PPS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_get_disjunct_code',
`
ppl_@CLASS@_get_disjunct_2_test :-
  (
   all_tests(Space_Dim, Tests),
   (
     clean_ppl_new_@CLASS@_from_space_dimension(Space_Dim, empty, PPS),
     ppl_@CLASS@_add_fixture_disjuncts(PPS, Tests, Space_Dim),
     ppl_@CLASS@_begin_iterator(PPS, It),
     ppl_@CLASS@_end_iterator(PPS, It_end),
     ppl_@CLASS@_check_disjunct_iterator_range(PPS, It, It_end, Space_Dim),
     ppl_@CLASS@_OK(PPS),
     ppl_delete_@CLASS@_iterator(It),
     ppl_delete_@CLASS@_iterator(It_end),
     ppl_delete_@CLASS@(PPS)
   ->
     fail ; true)
  ).

% Construct source disjuncts through their powersets so no standalone
% subdomain interface is needed. The borrowed handle lives until copied.
ppl_@CLASS@_add_fixture_disjunct(PPS, Test, Dim) :-
  (
   clean_ppl_new_@CLASS@_from_space_dimension(Dim, universe, Source),
   ppl_build_test_data(Test, t_@DISJUNCT_TOPOLOGY@, @CONSTRAINER@s, RS),
   ppl_@CLASS@_refine_with_@CONSTRAINER@s(Source, RS),
   (ppl_@CLASS@_is_empty(Source)
   -> true
   ;
     ppl_@CLASS@_begin_iterator(Source, It),
     ppl_@CLASS@_get_disjunct(It, PS),
     ppl_@CLASS@_add_disjunct(PPS, PS),
     ppl_delete_@CLASS@_iterator(It)
   ),
   ppl_delete_@CLASS@(Source)
  ).

ppl_@CLASS@_build_two_disjunct_test_object(PPS) :-
  (
   clean_ppl_new_@CLASS@_from_space_dimension(1, empty, PPS),
   ppl_@CLASS@_add_fixture_disjunct(PPS, positive_unit_singleton, 1),
   ppl_@CLASS@_add_fixture_disjunct(PPS, negative_unit_singleton, 1),
   ppl_@CLASS@_size(PPS, 2)
  ).

ppl_@CLASS@_add_fixture_disjuncts(_, [], _).
ppl_@CLASS@_add_fixture_disjuncts(PPS, [Test|Tests], Dim) :-
  (
   ppl_@CLASS@_add_fixture_disjunct(PPS, Test, Dim),
   ppl_@CLASS@_add_fixture_disjuncts(PPS, Tests, Dim),
   !
  ).

ppl_@CLASS@_check_disjunct_iterator_range(PPS, It, It_end, Space_Dim) :-
  (
   (ppl_@CLASS@_iterator_equals_iterator(It, It_end)
   ->
     true
   ;
     ppl_@CLASS@_get_disjunct(It, PS),
     clean_ppl_new_@CLASS@_from_space_dimension(Space_Dim, empty, Check),
     ppl_@CLASS@_add_disjunct(Check, PS),
     ppl_@CLASS@_OK(Check),
     ppl_@CLASS@_space_dimension(Check, Space_Dim),
     ppl_@CLASS@_size(Check, 1),
     ppl_delete_@CLASS@(Check),
     ppl_@CLASS@_increment_iterator(It),
     ppl_@CLASS@_check_disjunct_iterator_range(PPS, It, It_end, Space_Dim)
   )
  ).

')

m4_define(`ppl_@CLASS@_linear_@PARTITION@_code',
`dnl
ppl_@CLASS@_linear_@PARTITION@_4_test :-
  (
   choose_maxmin_test(TEST_DATA1, Space_Dim),
   choose_maxmin_test(TEST_DATA2, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA1, PS1, Space_Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA2, PS2, Space_Dim),
     ppl_@CLASS@_linear_partition(PS1, PS2, PS3, PPS),
     ppl_@CLASS@_OK(PS3),
     ppl_Pointset_Powerset_NNC_Polyhedron_OK(PPS),
     ppl_@CLASS@_space_dimension(PS3, Space_Dim),
     ppl_Pointset_Powerset_NNC_Polyhedron_space_dimension(PPS, Space_Dim),
     % Compare both outputs with exact operations on the represented inputs.
     ppl_@CLASS@_get_constraints(PS1, CS1),
     ppl_@CLASS@_get_constraints(PS2, CS2),
     ppl_@CLASS@_get_constraints(PS3, CS3),
     clean_ppl_new_Pointset_Powerset_NNC_Polyhedron_from_space_dimension(
       Space_Dim, universe, P),
     clean_ppl_new_Pointset_Powerset_NNC_Polyhedron_from_space_dimension(
       Space_Dim, universe, Q),
     clean_ppl_new_Pointset_Powerset_NNC_Polyhedron_from_space_dimension(
       Space_Dim, universe, Actual_Intersection),
     ppl_Pointset_Powerset_NNC_Polyhedron_refine_with_constraints(P, CS1),
     ppl_Pointset_Powerset_NNC_Polyhedron_refine_with_constraints(Q, CS2),
     ppl_Pointset_Powerset_NNC_Polyhedron_refine_with_constraints(
       Actual_Intersection, CS3),
     clean_ppl_new_Pointset_Powerset_NNC_Polyhedron_from_Pointset_Powerset_NNC_Polyhedron(
       Q, Expected_Intersection),
     ppl_Pointset_Powerset_NNC_Polyhedron_intersection_assign(
       Expected_Intersection, P),
     ppl_Pointset_Powerset_NNC_Polyhedron_geometrically_equals_Pointset_Powerset_NNC_Polyhedron(
       Actual_Intersection, Expected_Intersection),
     ppl_Pointset_Powerset_NNC_Polyhedron_difference_assign(Q, P),
     ppl_Pointset_Powerset_NNC_Polyhedron_geometrically_equals_Pointset_Powerset_NNC_Polyhedron(
       PPS, Q),
     ppl_@CLASS@_OK(PS1),
     ppl_@CLASS@_OK(PS2),
     ppl_delete_Pointset_Powerset_NNC_Polyhedron(P),
     ppl_delete_Pointset_Powerset_NNC_Polyhedron(Q),
     ppl_delete_Pointset_Powerset_NNC_Polyhedron(Actual_Intersection),
     ppl_delete_Pointset_Powerset_NNC_Polyhedron(Expected_Intersection),
     ppl_delete_@CLASS@(PS1),
     ppl_delete_@CLASS@(PS2),
     ppl_delete_@CLASS@(PS3),
     ppl_delete_Pointset_Powerset_NNC_Polyhedron(PPS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_approximate_@PARTITION@_code',
`dnl
ppl_@CLASS@_approximate_@PARTITION@_5_test :-
  (
   choose_2_tests(TEST_DATA1, TEST_DATA2, Space_Dim),
   (
     ppl_@CLASS@_build_test_object(TEST_DATA1, PS1, Space_Dim),
     ppl_@CLASS@_build_test_object(TEST_DATA2, PS2, Space_Dim),
     \+ ppl_@CLASS@_approximate_partition(PS1, PS2, not_a_boolean, _, _),
     \+ ppl_@CLASS@_approximate_partition(PS1, PS2, _, PS1, _),
     \+ ppl_@CLASS@_approximate_partition(PS1, PS2, _, _, PS1),
     ppl_@CLASS@_approximate_partition(PS1, PS2, _Is_finite, PS3, PPS),
     ppl_@CLASS@_OK(PS3),
     ppl_Pointset_Powerset_Grid_OK(PPS),
     ppl_delete_@CLASS@(PS1),
     ppl_delete_@CLASS@(PS2),
     ppl_delete_@CLASS@(PS3),
     ppl_delete_Pointset_Powerset_Grid(PPS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_relation_with_@RELATION_REPRESENT@_code',
`
ppl_@CLASS@_relation_with_@RELATION_REPRESENT@_3_test :-
  (
   choose_maxmin_test(TEST_DATA, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS, Space_Dim),
     ppl_relation_test_data_for_domain(ppl_@CLASS@, TEST_DATA,
                                      @RELATION_REPRESENT@, R, Rel_Expected),
     ppl_@CLASS@_relation_with_@RELATION_REPRESENT@(PS, R, Rel),
     Rel = Rel_Expected,
     ppl_@CLASS@_OK(PS),
     ppl_delete_@CLASS@(PS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_@HAS_PROPERTY@_code',
`
ppl_@CLASS@_@HAS_PROPERTY@_1_test :-
  (
   choose_test(TEST_DATA, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS, Space_Dim),
    ppl_represented_test_data(ppl_@CLASS@, TEST_DATA, REPRESENTED_TEST_DATA),
    (ppl_property_test_data(REPRESENTED_TEST_DATA, t_@TOPOLOGY@,
                            @CONSTRAINER@, @HAS_PROPERTY@)
    ->
      ppl_@CLASS@_@HAS_PROPERTY@(PS)
    ;
      \+ ppl_@CLASS@_@HAS_PROPERTY@(PS)
    ),
    ppl_delete_@CLASS@(PS)
   ->
    fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_@SIMPLIFY@_code', `
ppl_@CLASS@_@SIMPLIFY@_1_test :-
  (
   ppl_simplify_case(@SIMPLIFY@, ppl_@CLASS@, t_@TOPOLOGY@, Description, Known, Before_Count, After_Count),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain)
   ->
    (ppl_@TOPOLOGY@@CLASS@_has_size(Domain, Before_Count),
     ppl_@CLASS@_@SIMPLIFY@(Domain),
     ppl_@TOPOLOGY@@CLASS@_has_size(Domain, After_Count),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_@SIMPLIFY@(Domain),
     ppl_@TOPOLOGY@@CLASS@_has_size(Domain, After_Count),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_unconstrain_space_dimensions_code', `
ppl_@CLASS@_unconstrain_space_dimensions_2_test :-
  (
   ppl_unconstrain_case(many, Description, Variables, Known),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain)
   ->
    (ppl_@CLASS@_unconstrain_space_dimensions(Domain, Variables),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_unconstrain_space_dimension_code', `
ppl_@CLASS@_unconstrain_space_dimension_2_test :-
  (
   ppl_unconstrain_case(single, Description, [Var], Known),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain)
   ->
    (ppl_@CLASS@_unconstrain_space_dimension(Domain, Var),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_constrains_code',
`
ppl_@CLASS@_constrains_2_test :-
  (
   choose_test(TEST_DATA, Space_Dim),
   \+ TEST_DATA = zero_dimensional_empty, \+ TEST_DATA = zero_dimensional_universe,
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS, Space_Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS1, Space_Dim),
     make_vars(Space_Dim, [Var| _Var_List]),
     ppl_constrains_test_data(TEST_DATA, _, Bool),
     (ppl_@CLASS@_constrains(PS, Var)
        -> Bool = true
        ; Bool = false
     ),
     ppl_@CLASS@_OK(PS),
     ppl_delete_@CLASS@(PS1),
     ppl_delete_@CLASS@(PS)
   ->
    fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_bounds_from_@ABOVEBELOW@_code',
`
ppl_@CLASS@_bounds_from_@ABOVEBELOW@_2_test :-
  (
   choose_maxmin_test(TEST_DATA, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS, Space_Dim),
     ppl_represented_test_data(ppl_@CLASS@, TEST_DATA, REPRESENTED_TEST_DATA),
     ppl_bounds_test_data(REPRESENTED_TEST_DATA, @CONSTRAINER@, LE,
                          @ABOVEBELOW@, Expected),
     (Expected == true
     ->
       ppl_@CLASS@_bounds_from_@ABOVEBELOW@(PS, LE)
     ;
       \+ ppl_@CLASS@_bounds_from_@ABOVEBELOW@(PS, LE)
     ),
     ppl_@CLASS@_OK(PS),
     ppl_delete_@CLASS@(PS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_has_@UPPERLOWER@_bound_code',
`
ppl_@CLASS@_has_@UPPERLOWER@_bound_5_test :-
  (
   choose_box_bound_test(TEST_DATA, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS, Space_Dim),
     ((
       Space_Dim = 0
      ;
       ppl_@CLASS@_is_empty(PS)
      ) ->
       true
     ;
       ppl_box_bound_test_data(ppl_@CLASS@, TEST_DATA, @UPPERLOWER@,
                               Var, Expected_N, Expected_D, Expected_Closed,
                               Success),
       (Success == true
       ->
         ppl_@CLASS@_has_@UPPERLOWER@_bound(PS, Var, N, D, Closed),
         N == Expected_N, D == Expected_D, Closed == Expected_Closed
       ;
         \+ ppl_@CLASS@_has_@UPPERLOWER@_bound(PS, Var, _, _, _)
       )
     ),
     ppl_@CLASS@_OK(PS),
     ppl_delete_@CLASS@(PS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_@MAXMIN@_code',
`
ppl_@CLASS@_@MAXMIN@_5_test :-
  (
   choose_maxmin_test(TEST_DATA, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS, Space_Dim),
     ppl_maxmin_test_data_for_domain(ppl_@CLASS@, TEST_DATA, t_@TOPOLOGY@,
                                    @CONSTRAINER@, @MAXMIN@,
                                    LE, Nexptd, Dexptd, Bexptd, _, SuccessFlag),
     (SuccessFlag == true
     ->
       (ppl_@CLASS@_@MAXMIN@(PS, LE, N, D, B),
        B == Bexptd, N == Nexptd, D == Dexptd)
     ;
       \+ ppl_@CLASS@_@MAXMIN@(PS, LE, N, D, B)
     ),
     ppl_@CLASS@_OK(PS),
     ppl_delete_@CLASS@(PS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_@MAXMIN@_with_point_code',
`
ppl_@CLASS@_@MAXMIN@_with_point_6_test :-
  (
   choose_maxmin_test(TEST_DATA, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS, Space_Dim),
     ppl_maxmin_test_data_for_domain(ppl_@CLASS@, TEST_DATA, t_@TOPOLOGY@,
                                    @CONSTRAINER@, @MAXMIN@,
                                    LE, Nexptd, Dexptd, Bexptd, Gexptd,
                                    SuccessFlag),
     (SuccessFlag == true
     ->
       (ppl_@CLASS@_@MAXMIN@_with_point(PS, LE, N, D, B, G),
        B == Bexptd, N == Nexptd, D == Dexptd,
        ppl_maxmin_points_equal(Space_Dim, G, Gexptd))
     ;
        \+ ppl_@CLASS@_@MAXMIN@_with_point(PS, LE, _, _, _, _)
     ),
     ppl_@CLASS@_OK(PS),
     ppl_delete_@CLASS@(PS)
   ->
     fail ; true)
  ).

')
m4_define(`ppl_@CLASS@_frequency_code',
`
ppl_@CLASS@_frequency_6_test :-
  (
   choose_test(TEST_DATA, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS, Space_Dim),
     ppl_represented_test_data(ppl_@CLASS@, TEST_DATA, REPRESENTED_TEST_DATA),
     ppl_frequency_test_data(REPRESENTED_TEST_DATA, t_@TOPOLOGY@, @CONSTRAINER@,
                             LE, F_Nexptd, F_Dexptd, V_Nexptd, V_Dexptd,
                             SuccessFlag),
     (SuccessFlag == true
     ->
       (ppl_@CLASS@_frequency(PS, LE, F_N, F_D, V_N, V_D),
        F_N == F_Nexptd, F_D == F_Dexptd,
        V_N == V_Nexptd, V_D == V_Dexptd)
     ;
       \+ ppl_@CLASS@_frequency(PS, LE, _F_N, _F_D, _V_N, _V_D)
     ),
     ppl_@CLASS@_OK(PS),
     ppl_delete_@CLASS@(PS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_@COMPARISON@_@CLASS@_code', `
ppl_@CLASS@_@COMPARISON@_@CLASS@_2_test :-
  (
   ppl_comparison_case(ppl_@CLASS@, Case),
   (
    ppl_comparison_inputs(ppl_@CLASS@, Case, Left_Description, Right_Description),
    ppl_comparison_answer(@COMPARISON@, ppl_@CLASS@, Case, Expected),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Left_Description, Left),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Right_Description, Right),
    ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Left, Saved_Left),
    ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Right, Saved_Right)
   ->
    ((Expected == true -> ppl_@CLASS@_@COMPARISON@_@CLASS@(Left, Right)
     ; \+ ppl_@CLASS@_@COMPARISON@_@CLASS@(Left, Right)),
     ppl_@CLASS@_equals_@CLASS@(Left, Saved_Left),
     ppl_@CLASS@_equals_@CLASS@(Right, Saved_Right),
     ppl_@CLASS@_OK(Left),
     ppl_@CLASS@_OK(Right)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Saved_Left),
    ppl_delete_@CLASS@(Saved_Right),
    ppl_delete_@CLASS@(Left),
    ppl_delete_@CLASS@(Right),
    Status == failed
   ; true
   )
  ).
')

dnl Shared by C and NNC topology tests; emitted once by the shared-helper pass.
m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_shared_code',
`
:- discontiguous(ppl_@CLASS@_add_@CLASS_REPRESENT@_individually_and_compare_with_batch/3).

ppl_@CLASS@_add_@CLASS_REPRESENT@_individually_and_compare_with_batch(PS, PS1, []) :-
  (
   (predicate_exists(ppl_@CLASS@_equals_@CLASS@)
      ->
     ppl_@CLASS@_equals_@CLASS@(PS, PS1)
   ;
     true
   ),
   ppl_delete_@CLASS@(PS),
   ppl_delete_@CLASS@(PS1)
  ).
ppl_@CLASS@_add_@CLASS_REPRESENT@_individually_and_compare_with_batch(PS, PS1, [R | RS]) :-
  (
     ppl_@CLASS@_add_@CLASS_REPRESENT@(PS1, R),
     ppl_@CLASS@_add_@CLASS_REPRESENT@_individually_and_compare_with_batch(PS, PS1, RS)
  ).

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_code',
`
ppl_@CLASS@_add_@CLASS_REPRESENT@_2_test :-
  (
   member(TEST_DATA, [zero_dimensional_empty, zero_dimensional_universe, one_dimensional_universe, positive_unit_singleton, negative_unit_singleton]),
   choose_test(TEST_DATA, Space_Dim),
   ppl_build_test_data(TEST_DATA, t_@TOPOLOGY@, @CLASS_REPRESENT@s, RS),
   ppl_initial_test_system(@CLASS_REPRESENT@, U_or_E),
   ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(Space_Dim, U_or_E, PS),
   ppl_@CLASS@_add_@CLASS_REPRESENT@s(PS, RS),
   ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(Space_Dim, U_or_E, PS1),
   (ppl_@CLASS@_add_@CLASS_REPRESENT@_individually_and_compare_with_batch(PS, PS1, RS)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@s_code',
`
ppl_@CLASS@_add_@CLASS_REPRESENT@s_2_test :-
  (
   member(TEST_DATA1, [zero_dimensional_empty, zero_dimensional_universe, one_dimensional_universe, positive_unit_singleton, negative_unit_singleton]),
   member(TEST_DATA2, [zero_dimensional_empty, zero_dimensional_universe, one_dimensional_universe, positive_unit_singleton, negative_unit_singleton]),
   choose_2_tests(TEST_DATA1, TEST_DATA2, Space_Dim),
   (
     ppl_build_test_data(TEST_DATA1, t_@TOPOLOGY@, @CLASS_REPRESENT@s, RS),
     ppl_build_test_data(TEST_DATA2, t_@TOPOLOGY@, @CLASS_REPRESENT@s, RS1),
     ppl_initial_test_system(@CLASS_REPRESENT@, U_or_E),
     ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(Space_Dim, U_or_E, PS),
     ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(Space_Dim, U_or_E, PS1),
     ppl_@CLASS@_add_@CLASS_REPRESENT@s(PS, RS),
     ppl_@CLASS@_add_@CLASS_REPRESENT@s(PS, RS1),
     ppl_@CLASS@_add_@CLASS_REPRESENT@s(PS1, RS1),
     ppl_@CLASS@_add_@CLASS_REPRESENT@s(PS1, RS),
     (predicate_exists(ppl_@CLASS@_equals_@CLASS@)
     ->
       ppl_@CLASS@_equals_@CLASS@(PS, PS1)
     ;
       true
     ),
     ppl_delete_@CLASS@(PS),
     ppl_delete_@CLASS@(PS1)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_add_disjunct_code',
`
ppl_@CLASS@_add_disjunct_2_test :-
  (
   choose_2_tests(TEST_DATA1, TEST_DATA2, Space_Dim),
   % A borrowed source disjunct requires a nonempty source powerset.
   \+ ppl_property_test_data(TEST_DATA2, t_@TOPOLOGY@, @CONSTRAINER@, is_empty),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA1, PPS1, Space_Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA2, PPS2, Space_Dim),
     clean_ppl_new_@CLASS@_from_@CLASS@(PPS1, Expected),
     ppl_@CLASS@_upper_bound_assign(Expected, PPS2),
     ppl_@CLASS@_begin_iterator(PPS2, It),
     ppl_@CLASS@_get_disjunct(It, PS2),
     ppl_@CLASS@_add_disjunct(PPS1, PS2),
     ppl_@CLASS@_equals_@CLASS@(PPS1, Expected),
     ppl_@CLASS@_OK(PPS1),
     ppl_@CLASS@_OK(PPS2),
     ppl_delete_@CLASS@_iterator(It),
     ppl_delete_@CLASS@(Expected),
     ppl_delete_@CLASS@(PPS2),
     ppl_delete_@CLASS@(PPS1)
   ->
     fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_@BINOP@_code', `
ppl_@CLASS@_@BINOP@_2_test :-
  (
   ppl_binary_case(@BINOP@, ppl_@CLASS@, Description, Right_Description, Known),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Right_Description, Right),
    ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Right, Saved_Right)
   ->
    (ppl_@CLASS@_@BINOP@(Domain, Right),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_equals_@CLASS@(Right, Saved_Right),
     ppl_@CLASS@_OK(Domain),
     ppl_@CLASS@_OK(Right)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Saved_Right),
    ppl_delete_@CLASS@(Right),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_simplify_using_context_assign_code', `
ppl_@CLASS@_simplify_using_context_assign_3_test :-
  (
   ppl_context_case(_, Description, Context_Description, Known_Description, Expected),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Context_Description, Context),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Known_Description, Known),
    ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Context, Saved_Context),
    ppl_@CLASS@_simplify_using_context_assign(Domain, Context, Actual),
    ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Domain, Intersection),
    ppl_@CLASS@_intersection_assign(Intersection, Context)
   ->
    (Actual == Expected,
     ppl_@CLASS@_equals_@CLASS@(Intersection, Known),
     ppl_@CLASS@_equals_@CLASS@(Context, Saved_Context),
     ppl_@CLASS@_OK(Domain),
     ppl_@CLASS@_OK(Intersection)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Saved_Context),
    ppl_delete_@CLASS@(Intersection),
    ppl_delete_@CLASS@(Known),
    ppl_delete_@CLASS@(Domain),
    ppl_delete_@CLASS@(Context),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_@AFFIMAGE@_code',
`ppl_@CLASS@_@AFFIMAGE@_4_test :-
  (
   choose_maxmin_test(TEST_DATA, Space_Dim),
   Space_Dim > 0,
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS, Space_Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS_Copy, Space_Dim),
     make_vars(Space_Dim, [Var| _Var_List]),
     % Unsigned evaluation of negative constants may lose a lower bound.
     (@AFFIMAGE@ == affine_image
     ->
       ppl_@CLASS@_@AFFIMAGE@(PS, Var, Var + 5, 1),
       ppl_@CLASS@_@AFFIMAGE@(PS, Var, Var - 5, 1)
     ;
       ppl_@CLASS@_@AFFIMAGE@(PS, Var, Var - 5, 1),
       ppl_@CLASS@_@AFFIMAGE@(PS, Var, Var + 5, 1)
     ),
     (ppl_unsigned_box_class(ppl_@CLASS@)
     ->
       ppl_unsigned_translation_constraints(ppl_@CLASS@, TEST_DATA, Constraints),
       clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(Space_Dim,
                                                         universe, Expected),
       ppl_@CLASS@_refine_with_constraints(Expected, Constraints),
       ppl_@CLASS@_contains_@CLASS@(PS, PS_Copy),
       ppl_@CLASS@_contains_@CLASS@(Expected, PS),
       ppl_delete_@CLASS@(Expected)
     ;
       ppl_@CLASS@_equals_@CLASS@(PS, PS_Copy)
     ),
     clean_ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS, Scale_Copy),
     (@AFFIMAGE@ == affine_image
     ->
       ppl_@CLASS@_@AFFIMAGE@(PS, Var, 2*Var, 1),
       ppl_@CLASS@_@AFFIMAGE@(PS, Var, Var, 2)
     ;
       ppl_@CLASS@_@AFFIMAGE@(PS, Var, Var, 2),
       ppl_@CLASS@_@AFFIMAGE@(PS, Var, 2*Var, 1)
     ),
     (ppl_affine_roundtrip_envelope(ppl_@CLASS@, TEST_DATA, Scale_Constraints)
     ->
       clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(Space_Dim,
                                                         universe, Scale_Envelope),
       ppl_@CLASS@_refine_with_constraints(Scale_Envelope, Scale_Constraints),
       ppl_@CLASS@_contains_@CLASS@(PS, Scale_Copy),
       ppl_@CLASS@_contains_@CLASS@(Scale_Envelope, PS),
       ppl_delete_@CLASS@(Scale_Envelope)
     ;
       ppl_@CLASS@_equals_@CLASS@(PS, Scale_Copy)
     ),
     ppl_@CLASS@_OK(PS),
     ppl_delete_@CLASS@(PS),
     ppl_delete_@CLASS@(PS_Copy),
     ppl_delete_@CLASS@(Scale_Copy)
   -> fail ; true)
  ).

% Independent singleton expectations test a nontrivial denominator and
% rounding of 1/2 to the closed unit interval in integral storage.
ppl_@CLASS@_@AFFIMAGE@_4_test :-
  (
   ppl_affine_singleton_test_data(@AFFIMAGE@, Var, Expr, Denom, Constraints),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(positive_unit_singleton, PS, 1),
     clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(1, universe, Expected),
     ppl_@CLASS@_refine_with_constraints(Expected, Constraints),
     ppl_@CLASS@_@AFFIMAGE@(PS, Var, Expr, Denom),
     (ppl_affine_singleton_envelope(ppl_@CLASS@, Constraints, Envelope_Constraints)
     ->
       clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(1, universe, Envelope),
       ppl_@CLASS@_refine_with_constraints(Envelope, Envelope_Constraints),
       ppl_@CLASS@_contains_@CLASS@(PS, Expected),
       ppl_@CLASS@_contains_@CLASS@(Envelope, PS),
       ppl_delete_@CLASS@(Envelope)
     ;
       ppl_@CLASS@_equals_@CLASS@(PS, Expected)
     ),
     ppl_@CLASS@_OK(PS),
     ppl_delete_@CLASS@(PS),
     ppl_delete_@CLASS@(Expected)
   -> fail ; true)
  ).

% Preserve the original unsigned preimage precision-loss scenario using
% a rounded half-line envelope instead of an exact-inverse claim.
ppl_@CLASS@_@AFFIMAGE@_4_test :-
  (
   ppl_unsigned_box_class(ppl_@CLASS@), @AFFIMAGE@ == affine_preimage,
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(positive_unit_singleton, PS, 1),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(positive_unit_singleton, Original, 1),
     clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(1, universe, Expected),
     make_vars(1, [Var]),
     ppl_@CLASS@_refine_with_constraints(Expected, [Var =< 6]),
     ppl_@CLASS@_@AFFIMAGE@(PS, Var, Var + 5, 1),
     ppl_@CLASS@_@AFFIMAGE@(PS, Var, Var - 5, 1),
     ppl_@CLASS@_contains_@CLASS@(PS, Original),
     ppl_@CLASS@_contains_@CLASS@(Expected, PS),
     ppl_@CLASS@_OK(PS),
     ppl_delete_@CLASS@(PS),
     ppl_delete_@CLASS@(Original),
     ppl_delete_@CLASS@(Expected)
   -> fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_bounded_@AFFIMAGE@_code', `
ppl_@CLASS@_bounded_@AFFIMAGE@_5_test :-
  (
   ppl_bounded_affine_case(@AFFIMAGE@, Description, Lower, Upper,
                           Denominator, Known),
   (
    make_vars(1, [Var]),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain)
   ->
    (ppl_@CLASS@_bounded_@AFFIMAGE@(Domain, Var, Lower, Upper, Denominator),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_code', `
ppl_@CLASS@_generalized_@AFFIMAGE@_5_test :-
  (
   ppl_generalized_affine_case(@AFFIMAGE@, t_@TOPOLOGY@, ppl_@CLASS@,
                               Description, Op, Expression, Denominator, Known),
   (
    make_vars(1, [Var]),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain),
    ppl_affine_envelope(variable, @AFFIMAGE@, ppl_@CLASS@,
                         Description, Op, Expression, Known, Envelope)
   ->
    (ppl_@CLASS@_generalized_@AFFIMAGE@(Domain, Var, Op, Expression, Denominator),
     ppl_@TOPOLOGY@@CLASS@_has_enclosed_literal(Domain, Known, Envelope),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence_code', `
ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence_6_test :-
  (
   ppl_modular_affine_case(@AFFIMAGE@, Description, Expression,
                           Denominator, Modulus, Known),
   (
    make_vars(1, [Var]),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain)
   ->
    (ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence(
                          Domain, Var, =, Expression, Denominator, Modulus),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_code',
`
ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_4_test :-
  (
   choose_test(TEST_DATA, Space_Dim),
   Space_Dim > 0,
   ppl_generalized_affine_test_relation(ppl_@CLASS@, t_@TOPOLOGY@, Op),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS, Space_Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA, PS_Copy, Space_Dim),
     make_vars(Space_Dim, [Var| _Var_List]),
     ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs(PS, 2*Var, Op, 2*(Var + 2)),
     ppl_@CLASS@_OK(PS),
     ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs(PS_Copy, Var, Op, Var + 2),
     ppl_@CLASS@_equals_@CLASS@(PS, PS_Copy),
     ppl_@CLASS@_OK(PS_Copy),
     ppl_delete_@CLASS@(PS_Copy),
     ppl_delete_@CLASS@(PS)
   ->
     fail ; true)
 ).

% An independent expected value also rejects an implementation that does nothing.
ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_4_test :-
  (
   ppl_@TOPOLOGY@@CLASS@_build_test_object(positive_unit_singleton, PS, 1),
   clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(1, universe, Expected),
   make_vars(1, [Var]),
   ppl_@CLASS@_refine_with_constraints(Expected, [Var = 3]),
   (@AFFIMAGE@ == affine_image -> RHS = Var + 2 ; RHS = Var - 2),
   ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs(PS, 2*Var, =, 2*RHS),
   ppl_@CLASS@_equals_@CLASS@(PS, Expected),
   ppl_@CLASS@_OK(PS),
   ppl_delete_@CLASS@(PS),
   ppl_delete_@CLASS@(Expected)
  -> fail ; true).

% Literal multi-coordinate images and inconsistent preimages.
ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_4_test :-
  (
   ppl_expression_affine_case(@AFFIMAGE@, 0, Description, LHS, RHS, Known),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain),
    ppl_affine_envelope(expression, @AFFIMAGE@, ppl_@CLASS@,
                         Description, =, RHS, Known, Envelope)
   ->
    (ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs(Domain, LHS, =, RHS),
     ppl_@TOPOLOGY@@CLASS@_has_enclosed_literal(Domain, Known, Envelope),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence_code', `
ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence_5_test :-
  (
   (member(Modulus, [3, -3, 0]),
    ppl_expression_affine_case(@AFFIMAGE@, Modulus, Description, LHS, RHS, Known)),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain)
   ->
    (ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence(Domain, LHS, =, RHS, Modulus),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_code',
`
ppl_@CLASS@_@WIDEN@_widening_assign_2_test :-
  (
   choose_2_tests(TEST_DATA1, TEST_DATA2, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA1, PS1, Space_Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA2, PS2, Space_Dim),
     ppl_@CLASS@_upper_bound_assign(PS1, PS2),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS1, PS1_Copy),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS2, PS2_Copy),
     ppl_@CLASS@_@WIDEN@_widening_assign(PS1, PS2),
     ppl_@CLASS@_wdn_exn_check_code(PS1, PS1_Copy, PS2, PS2_Copy)
   ->
     fail ; true)
 ).

')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens_code',
`
ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens_4_test :-
  (
   choose_2_tests(TEST_DATA1, TEST_DATA2, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA1, PS1, Space_Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA2, PS2, Space_Dim),
     ppl_@CLASS@_upper_bound_assign(PS1, PS2),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS1, PS1_Copy),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS2, PS2_Copy),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS1, PS1a),
     ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens(PS1, PS2, 1, T),
     ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens(PS1a, PS2, 0, T1),
     ppl_@CLASS@_wdn_exn_with_tokens_check_code(PS1, PS1a, PS1_Copy,
                                                PS2, PS2_Copy, T, T1)
   ->
     fail ; true)
 ).

')

m4_define(`ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_code',
`
ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_2_test :-
 (
  ("@A_DISJUNCT_WIDEN@" == "CC76",
   (
    make_vars(1, [Var]),
    clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(1, universe, Previous),
    ppl_@CLASS@_refine_with_constraints(Previous, [Var = 0]),
    clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(1, universe, Fixed),
    ppl_@CLASS@_refine_with_constraints(Fixed, [Var =< -4]),
    ppl_@CLASS@_upper_bound_assign(Previous, Fixed),
    ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_history(Previous, Fixed, 1),
    ppl_delete_@CLASS@(Previous),
    ppl_delete_@CLASS@(Fixed)
   -> fail ; true)
  )
 ;
  (
   choose_2_tests(TEST_DATA1, TEST_DATA2, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA1, PS1, Space_Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA2, PS2, Space_Dim),
     ppl_@CLASS@_upper_bound_assign(PS1, PS2),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS1, PS1_Copy),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS2, PS2_Copy),
     ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign(
                                                           PS1, PS2),
     ppl_@CLASS@_wdn_exn_check_code(PS1, PS1_Copy, PS2, PS2_Copy)
   ->
     fail ; true)
 )
 ).

ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_history(Previous, Fixed, Step) :-
 (
  Step =< 12,
  make_vars(1, [Var]),
  ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Previous, Current),
  clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(1, universe, Input),
  ppl_@CLASS@_refine_with_constraints(Input, [Var >= 0, Var =< Step]),
  ppl_@CLASS@_upper_bound_assign(Current, Input),
  ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Current, Before),
  ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Previous, Saved),
  ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign(Current, Previous),
  ppl_@CLASS@_contains_@CLASS@(Current, Before),
  ppl_@CLASS@_equals_@CLASS@(Previous, Saved),
  ppl_@CLASS@_OK(Current),
  (ppl_@CLASS@_geometrically_equals_@CLASS@(Current, Previous) ->
    clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(1, universe, Expected),
    ppl_@CLASS@_refine_with_constraints(Expected, [Var >= 0]),
    ppl_@CLASS@_upper_bound_assign(Expected, Fixed),
    ppl_@CLASS@_geometrically_covers_@CLASS@(Current, Expected),
    ppl_delete_@CLASS@(Expected)
   ; Next is Step + 1,
     ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_history(Current, Fixed, Next)),
  ppl_delete_@CLASS@(Current),
  ppl_delete_@CLASS@(Input),
  ppl_delete_@CLASS@(Before),
  ppl_delete_@CLASS@(Saved)
 ).

')

m4_define(`ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign_code',
`
ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign_3_test :-
  (
   choose_2_tests(TEST_DATA1, TEST_DATA2, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA1, PS1, Space_Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA2, PS2, Space_Dim),
     ppl_@CLASS@_upper_bound_assign(PS1, PS2),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS1, PS1_Copy),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS2, PS2_Copy),
     ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign(
                                                           PS1, PS2, 3),
     ppl_@CLASS@_wdn_exn_check_code(PS1, PS1_Copy, PS2, PS2_Copy)
   ->
     fail ; true)
 ).

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_code',
`
ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_3_test :-
  (
   choose_2_tests(TEST_DATA1, TEST_DATA2, Dim),
   Dim > 0,
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA1, PS1, Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA2, PS2, Dim),
     ppl_@CLASS@_upper_bound_assign(PS1, PS2),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS1, PS1_Copy),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS2, PS2_Copy),
     make_vars(Dim, [Var|_]),
     ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign(
           PS1, PS2, [Var = 1]),
     ppl_@CLASS@_wdn_exn_check_code(PS1, PS1_Copy, PS2, PS2_Copy)
   ->
     fail ; true)
 ).

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens_code',
`
ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens_5_test :-
  (
   choose_2_tests(TEST_DATA1, TEST_DATA2, Dim),
   Dim > 0,
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA1, PS1, Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA2, PS2, Dim),
     ppl_@CLASS@_upper_bound_assign(PS1, PS2),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS1, PS1_Copy),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS2, PS2_Copy),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS1, PS1a),
     make_vars(Dim, [Var|_]),
     ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens(
                                                  PS1, PS2, [Var = 1], 1, T),
     ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens(
                                                  PS1a, PS2, [Var = 1], 0, T1),
     ppl_@CLASS@_wdn_exn_with_tokens_check_code(PS1, PS1a, PS1_Copy,
                                                PS2, PS2_Copy, T, T1)
   ->
     fail ; true)
 ).

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_code',
`
ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_2_test :-
  (
   choose_2_tests(TEST_DATA1, TEST_DATA2, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA1, PS1, Space_Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA2, PS2, Space_Dim),
     ppl_@CLASS@_upper_bound_assign(PS1, PS2),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS1, PS1_Copy),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS2, PS2_Copy),
     ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign(PS1, PS2),
     ppl_@CLASS@_wdn_exn_check_code(PS1, PS1_Copy, PS2, PS2_Copy)
   ->
     fail ; true)
 ).

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens_code',
`
ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens_4_test :-
  (
   choose_2_tests(TEST_DATA1, TEST_DATA2, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA1, PS1, Space_Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA2, PS2, Space_Dim),
     ppl_@CLASS@_upper_bound_assign(PS1, PS2),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS1, PS1_Copy),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS2, PS2_Copy),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS1, PS1a),
     ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens(PS1, PS2,
                                                                  1, T),
     ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens(PS1a, PS2,
                                                                  0, T1),
     ppl_@CLASS@_wdn_exn_with_tokens_check_code(PS1, PS1a, PS1_Copy,
                                                PS2, PS2_Copy, T, T1)
   ->
     fail ; true)
 ).

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign_code',
`
ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign_2_test :-
  (
   choose_2_tests(TEST_DATA1, TEST_DATA2, Space_Dim),
   (
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA1, PS1, Space_Dim),
     ppl_@TOPOLOGY@@CLASS@_build_test_object(TEST_DATA2, PS2, Space_Dim),
     ppl_@CLASS@_upper_bound_assign(PS1, PS2),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS1, PS1_Copy),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(PS2, PS2_Copy),
     ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign(PS2, PS1),
     ppl_@CLASS@_contains_@CLASS@(PS2, PS2_Copy),
     ppl_@CLASS@_contains_@CLASS@(PS1, PS2),
     ppl_@CLASS@_equals_@CLASS@(PS1, PS1_Copy),
     ppl_@CLASS@_OK(PS1),
     ppl_@CLASS@_OK(PS2),
     ppl_delete_@CLASS@(PS1),
     ppl_delete_@CLASS@(PS1_Copy),
     ppl_delete_@CLASS@(PS2),
     ppl_delete_@CLASS@(PS2_Copy)
   ->
     fail ; true)
 ).

')

m4_define(`ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_code',
`
ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_2_test :-
  (
    (
      clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(1, universe, PS),
      ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@(PS, 1),
      ppl_@CLASS@_OK(PS),
      ppl_@CLASS@_space_dimension(PS, 2),
      (@EMBEDPROJECT@ == and_embed
      ->
        clean_ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(2, universe, PS1)
      ;
        make_vars(2, [Var0, Var1]),
        clean_ppl_new_@TOPOLOGY@@CLASS@_from_@CONSTRAINER@s(
                            [Var0 = Var0, Var1 = 0], PS1)
      ),
      (predicate_exists(ppl_@CLASS@_equals_@CLASS@)
      ->
        ppl_@CLASS@_equals_@CLASS@(PS, PS1),
        ppl_@CLASS@_OK(PS1),
        ppl_@CLASS@_OK(PS)
      ;
        true
      ),
      ppl_delete_@CLASS@(PS1),
      ppl_delete_@CLASS@(PS)

   ->
    fail ; true)
  ).

')

m4_define(`ppl_@CLASS@_remove_higher_space_dimensions_code', `
ppl_@CLASS@_remove_higher_space_dimensions_2_test :-
  (
   ppl_remove_higher_case(Description, Dim, Known),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain)
   ->
    (ppl_@CLASS@_remove_higher_space_dimensions(Domain, Dim),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_remove_space_dimensions_code', `
ppl_@CLASS@_remove_space_dimensions_2_test :-
  (
   ppl_remove_dimensions_case(Description, Variables, Known),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain)
   ->
    (ppl_@CLASS@_remove_space_dimensions(Domain, []),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Description),
     ppl_@CLASS@_remove_space_dimensions(Domain, Variables),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_expand_space_dimension_code', `
ppl_@CLASS@_expand_space_dimension_3_test :-
  (
   ppl_expand_case(Description, Known),
   (
    make_vars(1, [Var]),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain)
   ->
    (ppl_@CLASS@_expand_space_dimension(Domain, Var, 0),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Description),
     ppl_@CLASS@_expand_space_dimension(Domain, Var, 2),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_fold_space_dimensions_code', `
ppl_@CLASS@_fold_space_dimensions_3_test :-
  (
   ppl_fold_case(Description, Variables, Destination, Known),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain)
   ->
    (ppl_@CLASS@_fold_space_dimensions(Domain, [], Destination),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Description),
     ppl_@CLASS@_fold_space_dimensions(Domain, Variables, Destination),
     ppl_@TOPOLOGY@@CLASS@_has_literal(Domain, Known),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_map_space_dimensions_code', `
ppl_@CLASS@_map_space_dimensions_2_test :-
  (
   make_vars(3, [A,B,C]),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(tuple([2,4,6]), Domain),
    ppl_@TOPOLOGY@@CLASS@_build_literal(tuple([6,2,4]), Permuted),
    ppl_@TOPOLOGY@@CLASS@_build_literal(tuple([6,4]), Projected),
    ppl_@TOPOLOGY@@CLASS@_build_literal(universe(0), Zero_Dimensional)
   ->
    (ppl_@CLASS@_map_space_dimensions(Domain, [A-B, B-C, C-A]),
     ppl_@CLASS@_equals_@CLASS@(Domain, Permuted),
     ppl_@CLASS@_map_space_dimensions(Domain, [A-A, C-B]),
     ppl_@CLASS@_equals_@CLASS@(Domain, Projected),
     ppl_@CLASS@_map_space_dimensions(Domain, []),
     ppl_@CLASS@_equals_@CLASS@(Domain, Zero_Dimensional),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Zero_Dimensional),
    ppl_delete_@CLASS@(Projected),
    ppl_delete_@CLASS@(Permuted),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_wrap_assign_code', `
ppl_@CLASS@_wrap_assign_8_test :-
  (
   ppl_wrap_case(ppl_@CLASS@, _, Description, Known_Description, Variables, Expected),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Known_Description, Known),
    catch((ppl_@CLASS@_wrap_assign(Domain, Variables, bits_8, unsigned, overflow_wraps, [], 16, true),
           Actual = completed), ppl_overflow_error(_), Actual = overflow)
   ->
    (Actual == Expected,
     ppl_@CLASS@_equals_@CLASS@(Domain, Known),
     ppl_@CLASS@_space_dimension(Domain, 2),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Known),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_code', `
ppl_@CLASS@_drop_some_non_integer_points_2_test :-
  (
   ppl_integer_filter_case(ppl_@CLASS@, Description, Known_Description, Comparison),
   (
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Known_Description, Known)
   ->
    (ppl_@CLASS@_drop_some_non_integer_points(Domain, any),
     (Comparison == contains
     -> ppl_@CLASS@_contains_@CLASS@(Known, Domain)
     ; ppl_@CLASS@_equals_@CLASS@(Domain, Known)),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Known),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code', `
ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_1_test :-
  (
   ppl_rank_case(single, Case, Expected),
   (
     ppl_rank_inputs(single, Case, _, Transition_Description),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Transition_Description, Transition),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Transition, Saved_Transition)
   ->
     ((Expected == true
      -> ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@(Transition)
      ; \+ ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@(Transition)),
      ppl_@CLASS@_equals_@CLASS@(Transition, Saved_Transition),
      ppl_@CLASS@_OK(Transition)
     -> Status = passed ; Status = failed),
     ppl_delete_@CLASS@(Saved_Transition),
     ppl_delete_@CLASS@(Transition),
     Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code', `
ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_2_test :-
  (
   ppl_rank_case(pair, Case, Expected),
   (
     ppl_rank_inputs(pair, Case, Before_Description, Transition_Description),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Before_Description, Before),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Before, Saved_Before),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Transition_Description, Transition),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Transition, Saved_Transition)
   ->
     ((Expected == true
      -> ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2(Before, Transition)
      ; \+ ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2(Before, Transition)),
      ppl_@CLASS@_equals_@CLASS@(Transition, Saved_Transition),
      ppl_@CLASS@_OK(Transition),
      ppl_@CLASS@_equals_@CLASS@(Before, Saved_Before),
      ppl_@CLASS@_OK(Before)
     -> Status = passed ; Status = failed),
     ppl_delete_@CLASS@(Saved_Transition),
     ppl_delete_@CLASS@(Transition),
     ppl_delete_@CLASS@(Saved_Before),
     ppl_delete_@CLASS@(Before),
     Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code', `
ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_test :-
  (
   ppl_rank_case(single, Case, Expected),
   (
     ppl_rank_inputs(single, Case, _, Transition_Description),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Transition_Description, Transition),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Transition, Saved_Transition)
   ->
     ((Expected == true
      -> ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@(Transition, Witness),
         ppl_rank_witness(a_@TERMINATION_ID@, Case, Witness)
      ; \+ ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@(Transition, _)),
      ppl_@CLASS@_equals_@CLASS@(Transition, Saved_Transition),
      ppl_@CLASS@_OK(Transition)
     -> Status = passed ; Status = failed),
     ppl_delete_@CLASS@(Saved_Transition),
     ppl_delete_@CLASS@(Transition),
     Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code', `
ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_3_test :-
  (
   ppl_rank_case(pair, Case, Expected),
   (
     ppl_rank_inputs(pair, Case, Before_Description, Transition_Description),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Before_Description, Before),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Before, Saved_Before),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Transition_Description, Transition),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Transition, Saved_Transition)
   ->
     ((Expected == true
      -> ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2(Before, Transition, Witness),
         ppl_rank_witness(a_@TERMINATION_ID@, Case, Witness)
      ; \+ ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2(Before, Transition, _)),
      ppl_@CLASS@_equals_@CLASS@(Transition, Saved_Transition),
      ppl_@CLASS@_OK(Transition),
      ppl_@CLASS@_equals_@CLASS@(Before, Saved_Before),
      ppl_@CLASS@_OK(Before)
     -> Status = passed ; Status = failed),
     ppl_delete_@CLASS@(Saved_Transition),
     ppl_delete_@CLASS@(Transition),
     ppl_delete_@CLASS@(Saved_Before),
     ppl_delete_@CLASS@(Before),
     Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code', `
ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_test :-
  (
   ppl_rank_case(single, Case, _),
   (
     ppl_rank_inputs(single, Case, _, Transition_Description),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Transition_Description, Transition),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Transition, Saved_Transition),
     ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@(Transition, Actual),
     ppl_rank_space(a_@TERMINATION_ID@, Case, Kind, Constraints),
     clean_ppl_new_@A_TERMINATION_ID@Polyhedron_from_space_dimension(2, Kind, Known),
     ppl_Polyhedron_refine_with_constraints(Known, Constraints)
   ->
     (ppl_Polyhedron_equals_Polyhedron(Actual, Known),
      ppl_Polyhedron_space_dimension(Actual, 2),
      ppl_Polyhedron_OK(Actual),
      ppl_@CLASS@_equals_@CLASS@(Transition, Saved_Transition),
      ppl_@CLASS@_OK(Transition)
     -> Status = passed ; Status = failed),
     ppl_delete_Polyhedron(Known),
     ppl_delete_Polyhedron(Actual),
     ppl_delete_@CLASS@(Saved_Transition),
     ppl_delete_@CLASS@(Transition),
     Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code', `
ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_3_test :-
  (
   ppl_rank_case(pair, Case, _),
   (
     ppl_rank_inputs(pair, Case, Before_Description, Transition_Description),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Before_Description, Before),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Before, Saved_Before),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Transition_Description, Transition),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Transition, Saved_Transition),
     ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2(Before, Transition, Actual),
     ppl_rank_space(a_@TERMINATION_ID@, Case, Kind, Constraints),
     clean_ppl_new_@A_TERMINATION_ID@Polyhedron_from_space_dimension(2, Kind, Known),
     ppl_Polyhedron_refine_with_constraints(Known, Constraints)
   ->
     (ppl_Polyhedron_equals_Polyhedron(Actual, Known),
      ppl_Polyhedron_space_dimension(Actual, 2),
      ppl_Polyhedron_OK(Actual),
      ppl_@CLASS@_equals_@CLASS@(Transition, Saved_Transition),
      ppl_@CLASS@_OK(Transition),
      ppl_@CLASS@_equals_@CLASS@(Before, Saved_Before),
      ppl_@CLASS@_OK(Before)
     -> Status = passed ; Status = failed),
     ppl_delete_Polyhedron(Known),
     ppl_delete_Polyhedron(Actual),
     ppl_delete_@CLASS@(Saved_Transition),
     ppl_delete_@CLASS@(Transition),
     ppl_delete_@CLASS@(Saved_Before),
     ppl_delete_@CLASS@(Before),
     Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_code', `
ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_3_test :-
  (
   ppl_rank_case(single, Case, _),
   (
     ppl_rank_inputs(single, Case, _, Transition_Description),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Transition_Description, Transition),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Transition, Saved_Transition),
     ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@(Transition, Decreasing, Bounded),
     ppl_rank_quasi_space(Case, decreasing, D_Kind, D_Constraints),
     ppl_rank_quasi_space(Case, bounded, B_Kind, B_Constraints),
     clean_ppl_new_C_Polyhedron_from_space_dimension(2, D_Kind, Known_Decreasing),
     clean_ppl_new_C_Polyhedron_from_space_dimension(2, B_Kind, Known_Bounded),
     ppl_Polyhedron_refine_with_constraints(Known_Decreasing, D_Constraints),
     ppl_Polyhedron_refine_with_constraints(Known_Bounded, B_Constraints)
   ->
     (ppl_Polyhedron_equals_Polyhedron(Decreasing, Known_Decreasing),
      ppl_Polyhedron_equals_Polyhedron(Bounded, Known_Bounded),
      ppl_Polyhedron_OK(Decreasing),
      ppl_Polyhedron_OK(Bounded),
      ppl_@CLASS@_equals_@CLASS@(Transition, Saved_Transition),
      ppl_@CLASS@_OK(Transition)
     -> Status = passed ; Status = failed),
     ppl_delete_Polyhedron(Known_Decreasing),
     ppl_delete_Polyhedron(Known_Bounded),
     ppl_delete_Polyhedron(Decreasing),
     ppl_delete_Polyhedron(Bounded),
     ppl_delete_@CLASS@(Saved_Transition),
     ppl_delete_@CLASS@(Transition),
     Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2_code', `
ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2_4_test :-
  (
   ppl_rank_case(pair, Case, _),
   (
     ppl_rank_inputs(pair, Case, Before_Description, Transition_Description),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Before_Description, Before),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Before, Saved_Before),
     ppl_@TOPOLOGY@@CLASS@_build_literal(Transition_Description, Transition),
     ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Transition, Saved_Transition),
     ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2(Before, Transition, Decreasing, Bounded),
     ppl_rank_quasi_space(Case, decreasing, D_Kind, D_Constraints),
     ppl_rank_quasi_space(Case, bounded, B_Kind, B_Constraints),
     clean_ppl_new_C_Polyhedron_from_space_dimension(2, D_Kind, Known_Decreasing),
     clean_ppl_new_C_Polyhedron_from_space_dimension(2, B_Kind, Known_Bounded),
     ppl_Polyhedron_refine_with_constraints(Known_Decreasing, D_Constraints),
     ppl_Polyhedron_refine_with_constraints(Known_Bounded, B_Constraints)
   ->
     (ppl_Polyhedron_equals_Polyhedron(Decreasing, Known_Decreasing),
      ppl_Polyhedron_equals_Polyhedron(Bounded, Known_Bounded),
      ppl_Polyhedron_OK(Decreasing),
      ppl_Polyhedron_OK(Bounded),
      ppl_@CLASS@_equals_@CLASS@(Transition, Saved_Transition),
      ppl_@CLASS@_OK(Transition),
      ppl_@CLASS@_equals_@CLASS@(Before, Saved_Before),
      ppl_@CLASS@_OK(Before)
     -> Status = passed ; Status = failed),
     ppl_delete_Polyhedron(Known_Decreasing),
     ppl_delete_Polyhedron(Known_Bounded),
     ppl_delete_Polyhedron(Decreasing),
     ppl_delete_Polyhedron(Bounded),
     ppl_delete_@CLASS@(Saved_Transition),
     ppl_delete_@CLASS@(Transition),
     ppl_delete_@CLASS@(Saved_Before),
     ppl_delete_@CLASS@(Before),
     Status == failed
   ; true
   )
  ).
')

dnl ppl_@CLASS@_@NARROWING@_narrowing_assign/2,

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_2_code', `
ppl_@CLASS@_drop_some_non_integer_points_2_3_test :-
  (
   ppl_integer_filter_case(ppl_@CLASS@, Description, Known_Description, Comparison),
   (
    make_vars(2, [A,B]),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Description, Domain),
    ppl_@TOPOLOGY@@CLASS@_build_literal(Known_Description, Known),
    ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(Domain, Before)
   ->
    (ppl_@CLASS@_drop_some_non_integer_points_2(Domain, [], any),
     ppl_@CLASS@_equals_@CLASS@(Domain, Before),
     ppl_@CLASS@_drop_some_non_integer_points_2(Domain, [B], any),
     ppl_@CLASS@_equals_@CLASS@(Domain, Before),
     ppl_@CLASS@_drop_some_non_integer_points_2(Domain, [A], any),
     (Comparison == contains
     -> ppl_@CLASS@_contains_@CLASS@(Known, Domain)
     ; ppl_@CLASS@_equals_@CLASS@(Domain, Known)),
     ppl_@CLASS@_OK(Domain)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Before),
    ppl_delete_@CLASS@(Known),
    ppl_delete_@CLASS@(Domain),
    Status == failed
   ; true
   )
  ).
')

m4_define(`ppl_C_@CLASS@_HH95_extrapolation_assign_code',
`
ppl_C_@CLASS@_HH95_extrapolation_assign_2_test :-
  (
   make_vars(1, [A]),
   (ppl_new_C_@CLASS@_from_constraints([A >= 0, A =< 1], Left),
    ppl_new_C_@CLASS@_from_constraints([A = 2], Right)
   ->
    (ppl_C_@CLASS@_HH95_extrapolation_assign(Left, Right),
     ppl_C_@CLASS@_has_literal(Left, constraints(1, [A >= 0])),
     ppl_C_@CLASS@_has_literal(Right, singleton(2))
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Right), ppl_delete_@CLASS@(Left),
    Status == failed
   ; true
   )
  ).

')


m4_define(`ppl_C_@CLASS@_HPW01_extrapolation_assign_code',
`
ppl_C_@CLASS@_HPW01_extrapolation_assign_2_test :-
  (
   make_vars(1, [A]),
   (ppl_new_C_@CLASS@_from_constraints([A >= 0, A =< 1], Left),
    ppl_new_C_@CLASS@_from_constraints([A = 2], Right)
   ->
    (ppl_C_@CLASS@_HPW01_extrapolation_assign(Left, Right),
     ppl_C_@CLASS@_has_literal(Left, constraints(1, [A >= 0])),
     ppl_C_@CLASS@_has_literal(Right, singleton(2))
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(Right), ppl_delete_@CLASS@(Left),
    Status == failed
   ; true
   )
  ).

')


m4_define(`ppl_C_@CLASS@_refine_with_chvatal_cuts_code',
`
ppl_C_@CLASS@_refine_with_chvatal_cuts_2_test :-
  (
   make_vars(2, [A,B]),
   (ppl_new_C_@CLASS@_from_constraints([A+B >= 0, A-B >= 1], P)
   ->
    (ppl_C_@CLASS@_refine_with_chvatal_cuts(P, 0),
     ppl_C_@CLASS@_has_literal(P, constraints(2, [A+B >= 0, A-B >= 1])),
     ppl_C_@CLASS@_refine_with_chvatal_cuts(P, 1),
     ppl_C_@CLASS@_has_literal(P, constraints(2, [A+B >= 0, A-B >= 1, A >= 1]))
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(P),
    Status == failed
   ; true
   )
  ).

')


m4_define(`ppl_@CLASS@_time_elapse_assign_with_generators_code',
`
ppl_@CLASS@_time_elapse_assign_with_generators_2_test :-
  (
   make_vars(2, [A,B]),
   (ppl_@TOPOLOGY@@CLASS@_build_literal(tuple([2,4]), P)
   ->
    (ppl_@CLASS@_time_elapse_assign_with_generators(P, [point(A)]),
     ppl_@TOPOLOGY@@CLASS@_has_literal(P, constraints(2, [A >= 2, B = 4])),
     ppl_@CLASS@_time_elapse_assign_with_generators(P, []), ppl_@CLASS@_is_empty(P)
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(P),
    Status == failed
   ; true
   )
  ).

')


m4_define(`ppl_@CLASS@_contains_integer_point_in_dimensions_code',
`
ppl_@CLASS@_contains_integer_point_in_dimensions_2_test :-
  (
   make_vars(2, [A,B]),
   (ppl_new_@TOPOLOGY@@CLASS@_from_constraints([2*A = 1, B = 1], P)
   ->
    (ppl_@CLASS@_contains_integer_point_in_dimensions(P, [B]),
     \+ ppl_@CLASS@_contains_integer_point_in_dimensions(P, [A,B]),
     ppl_@CLASS@_contains_integer_point_in_dimensions(P, []),
     ppl_@TOPOLOGY@@CLASS@_has_literal(P, constraints(2, [2*A = 1, B = 1]))
    -> Status = passed ; Status = failed),
    ppl_delete_@CLASS@(P),
    Status == failed
   ; true
   )
  ).

')
