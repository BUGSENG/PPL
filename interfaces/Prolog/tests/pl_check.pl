%/** @file
% @verifies PPL-SPEC-001695 get_cons, get_gens and large_integers check mathematical term meaning.
% @verifies PPL-SPEC-001696 checks and exception_check_controls distinguish false, outputs and errors.
% @verifies PPL-SPEC-001697 mip_handle_lifetimes checks typed owned MIP handles and failed unification.
% @verifies PPL-SPEC-001698 domain_handle_lifetimes checks read-only views and cursor validity.
% @verifies PPL-SPEC-001699 pip_handle_lifetimes checks tree owner generations.
% @verifies PPL-SPEC-001700 pip_handle_reinitialization checks repeated lifecycle requests and stale handles.
% */
/* Various tests on the Prolog interface.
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


% noisy(F)
% When F = 1, a message is displayed if a time out occurs
% when running the `timeout'` predicate.
% Also, the values of the PPL versions and banner are displayed.
% When F = 0, no 'time out' message or versions are displayed.
% When F = 2, if a test fails and the backtracking returns to a polyhedron
% constructor, the caught error will cause the constraint and generator systems
% for the polyhedron to be displayed.
% noisy/1 can be reset by calling make_noisy/0 or make_quiet/0.

% The build selector replaces this default for a partial interface selection.
legacy_polyhedron_interface(yes). % PPL_TEST_CAPABILITIES
test_coefficient_kind(unbounded). % PPL_TEST_COEFFICIENT_KIND

:- dynamic(noisy/1).

% check_all/0
% This executes all the test predicates which, together, check all
% the ppl interface predicates.

check_all :-
   (noisy(_) -> true ; make_quiet),
   list_groups(Groups),
   catch(run_all(Groups), Exception,
         (print_exception_term(Exception), fail)).

% check_quiet/0
% This also executes all the test predicates with no output.

check_quiet :-
   make_quiet,
   check_all.

% check_noisy/0
% check_extra_noisy/0
%
% These also execute all the test predicates but also outputs
% information including the banner, version numbers and expected
% output from the exception tests.

check_noisy :-
   make_noisy,
   check_all.

check_extra_noisy :-
   make_extra_noisy,
   check_all.

% run_all/1
% This executes all the given list of tests, catching any exceptions.
% If any test fails then an error message is output and then it fails.

run_all([Group|Groups]):-
   ppl_initialize,
   (catch(run_one(Group), Exception, run_exception(Group, Exception)) ->
       ppl_finalize,
       run_all(Groups)
   ;
       run_fail(Group)
   ).
run_all([]).

% run_fail/1
% This is used when a test in run_all/1 fails.
% A message is output saying which group of tests has failed;
% then it finalizes the ppl and fails.

run_fail(Group) :-
   group_predicates(Group, Predicates),
   prolog_system(System),
   error_message(['Error occurred while performing test', Group,
                  'which checks predicates:', Predicates]),
   error_message(['Prolog interface checks failed on', System,
                  'Prolog.']),
   ppl_finalize,
   fail.

% run_exception/2
% This is used when a test in run_all/1 causes an exception to be thrown.
% A message is output saying which group of tests was being run when
% the exception was thrown and then it fails.

run_exception(Group, Exception) :-
        group_predicates(Group, Predicates),
        (Exception = ppl_overflow_error(_) ->
            Kind = 'Overflow exception'
        ;
            Kind = 'Exception'
        ),
        prolog_system(System),
        display_message([Kind, 'occurred while performing test ', Group,
                        'which checks predicates ', nl, Predicates]),
        display_message(['Prolog interface checks failed on', System,
                  'Prolog.']),
        print_exception_term(Exception),
        fail.

% run_one/1
% Runs the named group of tests.

% Tests predicates that return PPL version information and the PPL banner.
% If noisy(0) holds, there is no output but if not,
% all the versions are printed and the banner is pretty printed.
run_one(all_versions_and_banner) :-
  \+ ppl_version_major(-1),
  ppl_version_major(Vmajor),
  ppl_version_minor(Vminor),
  ppl_version_revision(Vrevision),
  ppl_version_beta(Vbeta),
  ppl_version(V),
  ppl_banner(B),
  (noisy(0) -> true ;
     (
      nl,
      write('Version major is '), write(Vmajor), nl,
      write('Version minor is '), write(Vminor), nl,
      write('Version revision is '), write(Vrevision), nl,
      write('Version beta is '), write(Vbeta), nl,
      write('Version is '), write(V), nl,
      banner_pp(B), nl
     )
  ).

% Tests predicates that return the maximum allowed dimension and coefficients.
% If noisy(0) holds, there is no output but if not, the maximums/minimums
% are printed.
run_one(numeric_bounds) :-
  max_dimension,
  coefficient_bounds,
  set_restore_rounding,
  set_restore_irrational_precision.

run_one(linear_expressions) :-
   A = '$VAR'(0), B = '$VAR'(1),
   compare_lin_expressions(2*A + B + 3, A + B + A + 3),
   compare_lin_expressions(-(A-B), B-A),
   compare_lin_expressions(2*(A+1), 2*A+2),
   \+ compare_lin_expressions(A, 2*A),
   \+ compare_lin_expressions(1, 2),
   compare_constraint_systems([2*A >= 4, A+B=1], [2 =< A, 2*A+2*B=2]),
   \+ compare_constraint_systems([A >= 1], [A >= 2]),
   compare_points(point(2*A+4*B, 2), point(A+2*B)),
   \+ compare_points(point(A), point(2*A)).

% PPL_BEGIN_POLYHEDRON
run_one(new_polyhedron_from_dimension) :-
  new_polyhedron_from_dim.

run_one(new_polyhedron_from_polyhedron) :-
  new_polyhedron_from_polyhedron.

run_one(new_polyhedron_from_representations) :-
  new_polyhedron_from_cons,
  new_polyhedron_from_gens.

run_one(swap_polyhedra) :-
  swap.

run_one(polyhedron_dimension) :-
   space,
   affine_dim,
   constrains,
   unconstrain_space_dimension,
   unconstrain_space_dimensions.

run_one(basic_operators) :-
   inters_assign,
   polyhull_assign,
   polydiff_assign,
   time_elapse,
   top_close_assign.

run_one(add_to_system) :-
   add_con,
   add_gen,
   add_cons,
   add_gens.

run_one(revise_dimensions) :-
   project,
   embed,
   conc_assign,
   remove_dim,
   remove_high_dim,
   expand_dim,
   map_dim,
   fold_dims.

run_one(transform_polyhedron) :-
   affine_image,
   affine_preimage,
   bounded_affine_image,
   bounded_affine_preimage,
   affine_image_gen,
   affine_preimage_gen,
   affine_image_genlr,
   affine_preimage_genlr.

run_one(extrapolation_operators) :-
   widen_BHRZ03,
   widen_BHRZ03_with_tokens,
   lim_extrapolate_BHRZ03,
   lim_extrapolate_BHRZ03_with_tokens,
   bound_extrapolate_BHRZ03,
   bound_extrapolate_BHRZ03_with_tokens,
   widen_H79,
   widen_H79_with_tokens,
   lim_extrapolate_H79,
   lim_extrapolate_H79_with_tokens,
   bound_extrapolate_H79,
   bound_extrapolate_H79_with_tokens.

run_one(get_system) :-
   get_cons,
   get_min_cons,
   get_gens,
   get_min_gens.

run_one(check_polyhedron) :-
   rel_cons,
   rel_gens,
   checks,
   bounds_from_above,
   bounds_from_below.

run_one(minmax_polyhedron) :-
   maximize,
   minimize,
   maximize_with_point,
   minimize_with_point.

run_one(compare_polyhedra) :-
   contains,
   strict_contains,
   disjoint_from,
   equals,
   ok.

run_one(catch_time) :-
   time_out.

% PPL_END_POLYHEDRON

run_one(mip_problem) :-
   mip_problem.

run_one(pip_problem) :-
   pip_problem.

% PPL_BEGIN_POLYHEDRON
run_one(termination_test) :-
   termination_test.

% Each runtime executes all values it can represent. Coefficient input
% rejection is checked per value; it must not abort the rest of the group.
run_one(large_integers) :-
   large_integers.

% PPL_END_POLYHEDRON

% Checks the handling of exceptions.
run_one(handle_exceptions) :-
   exception_check_controls,
   exceptions.

%%%%%%%%%%%%%%%%% numeric bounds %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

max_dimension :-
  ppl_max_space_dimension(M),
  (noisy(0) -> true ;
     display_message(['Maximum possible dimension is', M, nl])
  ).

% coefficient_bounds/0
% This is mainly to check ppl_Coefficient_is_bounded/0,
% ppl_Coefficient_max/1, ppl_Coefficient_min/1.
% Each signed C++ coefficient endpoint must be reported exactly when
% representable by a Prolog integer. Build the expected endpoints from the
% configured bit width without overflowing a bounded Prolog runtime.

coefficient_bounds :-
    (pl_check_prolog_flag(bounded, true) ->
     (PLBounded = true,
      pl_check_prolog_flag(max_integer, PLMax),
      pl_check_prolog_flag(min_integer, PLMin))
   ;
     PLBounded = false, PLMax = 0, PLMin = 0
  ),
  (ppl_Coefficient_is_bounded ->
     (ppl_Coefficient_bits(Bits),
      Digits is Bits - 1,
      (coefficient_max_value(Digits, PLBounded, PLMax, 0, ExpectedMax) ->
         (ppl_Coefficient_max(Max), Max =:= ExpectedMax)
       ;
         (\+ ppl_Coefficient_max(_), Max = PLMax)
      ),
      (coefficient_min_value(Digits, PLBounded, PLMin, -1, ExpectedMin) ->
         (ppl_Coefficient_min(Min), Min =:= ExpectedMin)
       ;
         (\+ ppl_Coefficient_min(_), Min = PLMin)
      ))
  ;
     (cpp_unbounded_check, Max = PLMax, Min = PLMin)
  ),
  (noisy(0) -> true ;
     display_message(['Maximum possible coefficient is', Max, nl]),
     display_message(['Minimum possible coefficient is', Min, nl])
  ).

cpp_unbounded_check :-
  \+ ppl_Coefficient_max(_),
  \+ ppl_Coefficient_min(_).

coefficient_max_value(0, _, _, Value, Value).
coefficient_max_value(Digits, Bounded, Limit, Value, Max) :-
  Digits > 0,
  (Bounded == true -> Value =< (Limit - 1) // 2 ; true),
  Next is 2 * Value + 1,
  Remaining is Digits - 1,
  coefficient_max_value(Remaining, Bounded, Limit, Next, Max).

coefficient_min_value(0, _, _, Value, Value).
coefficient_min_value(Digits, Bounded, Limit, Value, Min) :-
  Digits > 0,
  (Bounded == true -> Value >= Limit - Value ; true),
  Next is 2 * Value,
  Remaining is Digits - 1,
  coefficient_min_value(Remaining, Bounded, Limit, Next, Min).

% Check before doubling, adding or negating: bounded Prologs can wrap rather
% than throw. A power outside the runtime range does not end the matrix.
prolog_integer_power(0, 1).
prolog_integer_power(Exp, Power) :-
  Exp > 0,
  Previous is Exp - 1,
  prolog_integer_power(Previous, Half),
  (pl_check_prolog_flag(bounded, true) ->
     pl_check_prolog_flag(max_integer, Max), Half =< Max // 2
   ; true),
  Power is 2 * Half.

set_restore_rounding :-
  ppl_set_rounding_for_PPL,
  ppl_restore_pre_PPL_rounding.

set_restore_irrational_precision :-
  ppl_irrational_precision(Default),
  Default == 128,
  Non_Default = 100,
  ppl_set_irrational_precision(Non_Default),
  ppl_irrational_precision(Changed),
  Changed == Non_Default,
  ppl_set_irrational_precision(Default),
  ppl_irrational_precision(Restored),
  Restored == Default.

% PPL_BEGIN_POLYHEDRON
%%%%%%%%%%%%%%%%% New Polyhedron %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Note that throughout the tests, all "new_Polyhedron_from_...(...,P)" calls
% are made in such a way that, if the test fails, P is deleted.
% This is done by using special "clean_new_Polyhedron_from_...(...,P)"
% forms of the predicates that are defined later.
%
% As we also delete P on success of the test, to prevent trying to
% delete P again when a later test fails, we always have a cut before these
% in-line calls to ppl_Polyhedron_delete(P).

% Tests new_C_Polyhedron_from_space_dimension/3,
%       new_NNC_Polyhedron_from_space_dimension/3 and
%       ppl_delete_Polyhedron/1.
new_polyhedron_from_dim :-
  new_polyhedron_from_dim(c, universe),
  new_polyhedron_from_dim(nnc, universe),
  new_polyhedron_from_dim(c, empty),
  new_polyhedron_from_dim(nnc, empty).

% This also uses ppl_Polyhedron_is_universe/1
% and ppl_Polyhedron_is_empty.
new_polyhedron_from_dim(T, Universe_Or_Empty) :-
  \+ clean_ppl_new_Polyhedron_from_space_dimension(T, 3, Universe_Or_Empty, 0),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, Universe_Or_Empty, P),
  (Universe_Or_Empty = universe ->
      (ppl_Polyhedron_is_universe(P),
      \+ ppl_Polyhedron_is_empty(P))
   ;
      (ppl_Polyhedron_is_empty(P),
      \+ ppl_Polyhedron_is_universe(P))
  ),
  !,
  ppl_delete_Polyhedron(P).

% Tests ppl_new_C_Polyhedron_from_C_Polyhedron/2,
%       ppl_new_C_Polyhedron_from_NNC_Polyhedron/2,
%       ppl_new_NNC_Polyhedron_from_C_Polyhedron/2, and
%       ppl_new_NNC_Polyhedron_from_NNC_Polyhedron/2,
new_polyhedron_from_polyhedron :-
  new_polyhedron_from_polyhedron(c, c),
  new_polyhedron_from_polyhedron(nnc, nnc),
  new_polyhedron_from_polyhedron(c, nnc),
  new_polyhedron_from_polyhedron(nnc, c).

% This also uses ppl_new_Polyhedron_from_constraints/3 and
% ppl_Polyhedron_equals_Polyhedron/2.
new_polyhedron_from_polyhedron(T1, T2) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T1, 3, universe, P1),
  \+ clean_ppl_new_Polyhedron_from_Polyhedron(T1, P1, T2, 0),
  clean_ppl_new_Polyhedron_from_Polyhedron(T1, P1, T2, P2),
  clean_ppl_new_Polyhedron_from_Polyhedron(T2, P2, T1, P1a),
  ppl_Polyhedron_equals_Polyhedron(P1, P1a),
  clean_ppl_new_Polyhedron_from_Polyhedron(T1, P1a, T2, P2a),
  ppl_Polyhedron_equals_Polyhedron(P2, P2a),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P1a),
  ppl_delete_Polyhedron(P2),
  ppl_delete_Polyhedron(P2a),
  make_vars(3, [A, B, C]),
  (T1 = c
          -> CS = [3 >= A, 4 >= A, 4*A + B - 2*C >= 5]
          ;  CS = [3 >= A, 4 >  A, 4*A + B - 2*C >= 5]
  ),
  clean_ppl_new_Polyhedron_from_constraints(T1, CS, P3),
  clean_ppl_new_Polyhedron_from_Polyhedron(T1, P3, T2, P4),
  clean_ppl_new_Polyhedron_from_Polyhedron(T2, P4, T1, P3a),
  clean_ppl_new_Polyhedron_from_Polyhedron(T1, P3a, T2, P4a),
  ppl_Polyhedron_equals_Polyhedron(P3, P3a),
  ppl_Polyhedron_equals_Polyhedron(P4, P4a),
  !,
  ppl_delete_Polyhedron(P3),
  ppl_delete_Polyhedron(P4),
  ppl_delete_Polyhedron(P3a),
  ppl_delete_Polyhedron(P4a).

% Tests ppl_new_Polyhedron_from_constraints/2
%       ppl_new_Polyhedron_from_constraints/2.
new_polyhedron_from_cons :-
  new_polyhedron_from_cons(c, [3 >= '$VAR'(1)]),
  make_vars(4, [A, B, C, D]),
  new_polyhedron_from_cons(c, [3 >= A, 4*A + B - 2*C >= 5, D = 1]),
  new_polyhedron_from_cons(c, [B >= A, 4*A + B - 2*C >= 5, D = 1]),
  new_polyhedron_from_cons(nnc, [3 > A, 4*A + B - 2*C >= 5, D = 1]),
  new_polyhedron_from_cons(nnc, [B > A, 4*A + B - 2*C >= 5, D = 1]).

new_polyhedron_from_cons(T, CS) :-
  clean_ppl_new_Polyhedron_from_constraints(T, [], P),
  \+ clean_ppl_new_Polyhedron_from_constraints(T, [], 0),
  ppl_Polyhedron_is_universe(P),
  clean_ppl_new_Polyhedron_from_constraints(T, CS, Pa),
  \+ ppl_Polyhedron_is_universe(Pa),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Pa).

% Tests ppl_new_Polyhedron_from_generators/2 and
%       ppl_new_Polyhedron_from_generators/2.
new_polyhedron_from_gens :-
  make_vars(3, [A, B, C]),
  new_polyhedron_from_gens(c,[point(A + B + C, 1), point(A + B + C)] ),
  new_polyhedron_from_gens(nnc,  [point(A + B + C), closure_point(A + B + C)]).

new_polyhedron_from_gens(T, GS) :-
  \+ clean_ppl_new_Polyhedron_from_generators(T, [], 0),
  clean_ppl_new_Polyhedron_from_generators(T, [], P),
  ppl_Polyhedron_is_empty(P),
  clean_ppl_new_Polyhedron_from_generators(T, GS, Pa),
  \+ ppl_Polyhedron_is_empty(Pa),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Pa).


%%%%%%%%%%%%%%%%% Swap Polyhedra %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Tests ppl_Polyhedron_swap/2.
swap :-
  swap(c), swap(nnc).

swap(T) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, empty, Q),
  ppl_Polyhedron_swap(P, Q),
  ppl_Polyhedron_is_empty(P),
  ppl_Polyhedron_is_universe(Q),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Q).

%%%%%%%%%%%%%%%%%% Poly Dimension %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Tests ppl_Polyhedron_space_dimension/2.
space :-
 space(c), space(nnc).

space(T) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  ppl_Polyhedron_space_dimension(P, N),
  N = 3,
  \+ ppl_Polyhedron_space_dimension(P, 4),
  clean_ppl_new_Polyhedron_from_generators(T, [], Q),
  ppl_Polyhedron_space_dimension(Q, M),
  M == 0,
  clean_ppl_new_Polyhedron_from_constraints(T, [], Q1),
  ppl_Polyhedron_space_dimension(Q1, M1),
  M1 == 0,
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Q),
  ppl_delete_Polyhedron(Q1).


% Tests ppl_Polyhedron_affine_dimension/2.
affine_dim :-
 affine_dim(c), affine_dim(nnc).

affine_dim(T) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  ppl_Polyhedron_affine_dimension(P, N),
  N == 3,
  \+ ppl_Polyhedron_affine_dimension(P, 2),
  clean_ppl_new_Polyhedron_from_generators(T, [], Q),
  ppl_Polyhedron_affine_dimension(Q, M),
  M == 0,
  clean_ppl_new_Polyhedron_from_constraints(T, [], Q1),
  ppl_Polyhedron_affine_dimension(Q1, M1),
  M1 == 0,
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Q),
  ppl_delete_Polyhedron(Q1),
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_generators(T,
                                     [point(A), ray(B)],
                                     P1),
  ppl_Polyhedron_space_dimension(P1, 2),
  ppl_Polyhedron_affine_dimension(P1, 1),
  clean_ppl_new_Polyhedron_from_generators(T,
                                     [point(A + B, 2)],
                                     P2),
  ppl_Polyhedron_space_dimension(P2, 2),
  ppl_Polyhedron_affine_dimension(P2, 0),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A - B >= 0, B >= 0,
                                       A + B =< 1, B =< 0],
                                      P3),
  ppl_Polyhedron_space_dimension(P3, 2),
  ppl_Polyhedron_affine_dimension(P3, 1),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A - B >= 0, B >= 1,
                                       A + B =< 1],
                                      P4),
  (T = c ->
            ppl_Polyhedron_add_constraint(P4, B =< 0)
         ;
            ppl_Polyhedron_add_constraint(P4, B < 1)
  ),
  ppl_Polyhedron_space_dimension(P4, 2),
  ppl_Polyhedron_affine_dimension(P4, 0),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2),
  ppl_delete_Polyhedron(P3),
  ppl_delete_Polyhedron(P4).

% Tests ppl_Polyhedron_constrains/2.
constrains :-
  constrains(c), constrains(nnc).

constrains(T) :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  ppl_Polyhedron_add_constraints(P, [B >= 0, B - C >= 2]),
  ppl_Polyhedron_constrains(P, B),
  \+ppl_Polyhedron_constrains(P, A),
  ppl_Polyhedron_OK(P),
  !,
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_unconstrain_space_dimension/2.
unconstrain_space_dimension :-
  unconstrain_space_dimension(c), unconstrain_space_dimension(nnc).

unconstrain_space_dimension(T) :-
  make_vars(3, [_A, B, C]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  ppl_Polyhedron_add_constraints(P, [B >= 0, B - C >= 2]),
  ppl_Polyhedron_unconstrain_space_dimension(P, B),
  \+ppl_Polyhedron_constrains(P, B),
  ppl_Polyhedron_OK(P),
  !,
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_unconstrain_space_dimensions/2.
unconstrain_space_dimensions :-
  unconstrain_space_dimensions(c), unconstrain_space_dimensions(nnc).

unconstrain_space_dimensions(T) :-
  make_vars(3, [_A, B, C]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  ppl_Polyhedron_add_constraints(P, [B >= 0, B - C >= 2]),
  ppl_Polyhedron_unconstrain_space_dimensions(P, []),
  ppl_Polyhedron_constrains(P, B),
  ppl_Polyhedron_unconstrain_space_dimensions(P, [B]),
  \+ppl_Polyhedron_constrains(P, B),
  ppl_Polyhedron_unconstrain_space_dimensions(P, [B]),
  \+ppl_Polyhedron_constrains(P, B),
  ppl_Polyhedron_OK(P),
  !,
  ppl_delete_Polyhedron(P).

%%%%%%%%%%%%%%%% Basic Operators %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Tests ppl_Polyhedron_intersection_assign/2.
inters_assign :-
  inters_assign(c), inters_assign(nnc).

inters_assign(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_generators(T,
                                     [point(0), point(B),
                                      point(A), point(A, 2)],
                                     P1),
  clean_ppl_new_Polyhedron_from_generators(T,
                                     [point(0), point(A),
                                      point(A + B), point(A, 2)],
                                     P2),
  ppl_Polyhedron_intersection_assign(P1, P2),
  clean_ppl_new_Polyhedron_from_generators(T,
                                     [point(A + B, 2),
                                      point(A), point(0)],
                                     P1a),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A - B >= 0, B >= 0,
                                       A + B =< 1],
                                      P1b),
  ppl_Polyhedron_equals_Polyhedron(P1, P1a),
  ppl_Polyhedron_equals_Polyhedron(P1, P1b),
  clean_ppl_new_Polyhedron_from_constraints(T, [A =< -1, B =< -1], P3),
  ppl_Polyhedron_intersection_assign(P1, P3),
  ppl_Polyhedron_is_empty(P1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2),
  ppl_delete_Polyhedron(P3),
  ppl_delete_Polyhedron(P1a),
  ppl_delete_Polyhedron(P1b).

% Tests ppl_Polyhedron_concatenate_assign/2.
conc_assign :-
  conc_assign(c), conc_assign(nnc).

conc_assign(T) :-
  make_vars(5, [A, B, C, D, E]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  clean_ppl_new_Polyhedron_from_constraints(T, [A >= 1, B >= 0, C >= 0], Q),
  ppl_Polyhedron_concatenate_assign(P, Q),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [C >= 1, D >= 0, E >= 0],
                                      P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Q).

% Tests ppl_Polyhedron_poly_hull_assign/2.
polyhull_assign :-
  polyhull_assign(c), polyhull_assign(nnc).

polyhull_assign(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_generators(T,
                                     [point(0), point(B),
                                      point(A), point(A,2)],
                                     P1),
  clean_ppl_new_Polyhedron_from_generators(T,
                                     [point(0), point(A),
                                      point(A + B), point(A, 2)],
                                     P2),
  ppl_Polyhedron_poly_hull_assign(P1, P2),
  clean_ppl_new_Polyhedron_from_generators(T,
      [point(1*A+1*B), point(1*A, 2), point(1*A), point(1*B), point(0)], P1a),
  clean_ppl_new_Polyhedron_from_constraints(T,
      [1*A>=0, 1*B>=0, -1*B>= -1, -1*A>= -1], P1b),
  ppl_Polyhedron_equals_Polyhedron(P1, P1a),
  ppl_Polyhedron_equals_Polyhedron(P1, P1b),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2),
  ppl_delete_Polyhedron(P1a),
  ppl_delete_Polyhedron(P1b).

% Tests ppl_Polyhedron_poly_difference_assign/2.
polydiff_assign :-
  make_vars(2, [A, B]),
  GS0 = [point(2*A)],
  GS1 = [point(0), point(2*A)],
  GS2 = [point(0), point(A)],
  GS3 = [point(A), point(2*A)],
  GS4 = [closure_point(A), point(2*A)],
  GS4a = [closure_point(A), point(3*A, 2), closure_point(2*A)],
  polydiff_assign(c, GS1, GS2, GS3),
  polydiff_assign(c, GS1, GS3, GS2),
  polydiff_assign(c, GS3, GS0, GS3),
  polydiff_assign(nnc, GS1, GS2, GS4),
  polydiff_assign(nnc, GS1, GS4, GS2),
  polydiff_assign(nnc, GS4, GS0, GS4a),
  GS5 = [point(0), point(B), point(A)],
  GS6 = [point(0), point(A), point(A + B)],
  GS6a = [point(0), point(A), point(A + B, 2)],
  GS7 = [point(A + B, 2), point(B), point(0)],
  GS8 = [closure_point(A + B, 2), point(B), closure_point(0)],
  polydiff_assign(c, GS5, GS6, GS7),
  polydiff_assign(c, GS5, GS7, GS6a),
  polydiff_assign(nnc, GS5, GS6, GS8),
  polydiff_assign(nnc, GS5, GS8, GS6a),
  GS_empty = [],
  polydiff_assign(c, GS0, GS0, GS_empty),
  polydiff_assign(nnc, GS4, GS4, GS_empty),
  polydiff_assign(nnc, GS4, GS3, GS_empty).

polydiff_assign(T, GS1, GS2, GS3) :-
  clean_ppl_new_Polyhedron_from_generators(T, GS1, P1),
  ppl_Polyhedron_space_dimension(P1, Dim),
  clean_ppl_new_Polyhedron_from_space_dimension(T, Dim, empty, P2),
  ppl_Polyhedron_add_generators(P2, GS2),
  ppl_Polyhedron_poly_difference_assign(P1, P2),
  clean_ppl_new_Polyhedron_from_space_dimension(T, Dim, empty, P3),
  ppl_Polyhedron_add_generators(P3, GS3),
  ppl_Polyhedron_equals_Polyhedron(P1, P3),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2),
  ppl_delete_Polyhedron(P3).

% Tests ppl_Polyhedron_time_elapse_assign/2.
time_elapse :-
  time_elapse(c), time_elapse(nnc).

% Tests ppl_Polyhedron_time_elapse for C Polyhedra.
time_elapse(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_add_constraints(P,
                          [A >= 1, A =< 3, B >= 1, B =< 3]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, Q),
  ppl_Polyhedron_add_constraints(Q, [B = 5]),
  ppl_Polyhedron_time_elapse_assign(P, Q),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, Pa),
  ppl_Polyhedron_add_constraints(Pa, [B >= 1]),
  clean_ppl_new_Polyhedron_from_constraints(T, [B = 5], Qa),
  ppl_Polyhedron_equals_Polyhedron(Q, Qa),
  ppl_Polyhedron_equals_Polyhedron(P, Pa),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Q),
  ppl_delete_Polyhedron(Pa),
  ppl_delete_Polyhedron(Qa).

% Tests ppl_Polyhedron_topological_closure_assign/1.
top_close_assign :-
  make_vars(3, [A, B, C]),
  GS_close = [point(A + B), point(0), ray(A), ray(B)],
  GS_not_close = [point(A + B), closure_point(0), ray(A), ray(B)],
  CS_close = [4*A + B + -2*C >= 5, A =< 3],
  CS_not_close = [4*A + B - 2*C >= 5, A < 3],
  top_close_assign(c, gensys, GS_close, GS_close),
  top_close_assign(nnc, gensys, GS_not_close, GS_close),
  top_close_assign(c, consys, CS_close, CS_close),
  top_close_assign(nnc, consys, CS_not_close, CS_close).

top_close_assign(T, gensys, GS, GS_close) :-
  clean_ppl_new_Polyhedron_from_generators(T, GS, P),
  ppl_Polyhedron_topological_closure_assign(P),
  clean_ppl_new_Polyhedron_from_generators(T, GS_close, Pa),
  ppl_Polyhedron_equals_Polyhedron(P, Pa),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Pa).

top_close_assign(T, consys, CS, CS_close) :-
  clean_ppl_new_Polyhedron_from_constraints(T, CS, P),
  ppl_Polyhedron_topological_closure_assign(P),
  clean_ppl_new_Polyhedron_from_constraints(T, CS_close, Pa),
  ppl_Polyhedron_equals_Polyhedron(P, Pa),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Pa).


%%%%%%%%%%%%%%%%%% Add Constraints or Generators %%%%%%%%%%%%%%%%%%%

% Tests ppl_Polyhedron_add_constraint/2.
add_con :-
  add_con(c), add_con(nnc).

add_con(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_add_constraint(P, A - B >= 1),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A - B >= 1],
                                      Pa),
  ppl_Polyhedron_equals_Polyhedron(P, Pa),
  ppl_Polyhedron_add_constraint(P, A = 0),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A = 0, B =< -1],
                                      Pb),
  ppl_Polyhedron_equals_Polyhedron(P, Pb),
  ppl_Polyhedron_add_constraint(P, A = 1),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, empty, Pc),
  ppl_Polyhedron_equals_Polyhedron(P, Pc),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Pa),
  ppl_delete_Polyhedron(Pb),
  ppl_delete_Polyhedron(Pc).

% Tests ppl_Polyhedron_add_generator/2.
add_gen :-
  add_gen(c), add_gen(nnc).

add_gen(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_add_generator(P, point(A + B)),
  clean_ppl_new_Polyhedron_from_generators(T,
                                     [point(A + B), point(0),
                                      line(A), line(B)], P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(P1).

% Tests ppl_Polyhedron_add_constraints/2.
add_cons :-
  make_vars(3, [A, B, C]),
  add_cons(c, [A >= 1, B >= 0, 4*A + B - 2*C >= 5], [A =< 0]),
  add_cons(nnc, [A > 1, B >= 0, 4*A + B - 2*C > 5], [A < 0]).

add_cons(T, CS, CS1) :-
  copy_term(CS, OriginalCS),
  copy_term(CS1, OriginalCS1),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  ppl_Polyhedron_add_constraints(P, CS),
  CS == OriginalCS,
  clean_ppl_new_Polyhedron_from_constraints(T, CS, P1),
  CS == OriginalCS,
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  ppl_Polyhedron_add_constraints(P, CS1),
  CS1 == OriginalCS1,
  ppl_Polyhedron_is_empty(P),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(P1).

% Tests ppl_Polyhedron_add_generators/2.
add_gens :-
  make_vars(3, [A, B, C]),
  add_gens(c, [point(A + B + C), ray(A), ray(2*A), point(A + B + C, 1),
               point(100*A + 5*B, -8)]),
  add_gens(nnc, [point(A + B + C), ray(A), ray(2*A), point(A + B + C, 1),
                 closure_point(100*A + 5*B, -8)]).

add_gens(T, GS) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, empty, P),
  ppl_Polyhedron_add_generators(P, GS),
  clean_ppl_new_Polyhedron_from_generators(T, GS, P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(P1).

%%%%%%%%%%%%%%%%%% Change Dimensions %%%%%%%%%%%%%%%%%%%%%%%%%%

% Tests ppl_Polyhedron_add_space_dimensions_and_project/2.
project :-
  project(c), project(nnc).

project(T) :-
  make_vars(4, [A, B, C, D]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_add_constraints(P, [A >= 1, B >= 0]),
  ppl_Polyhedron_add_space_dimensions_and_project(P, 0),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A >= 1, B >= 0],
                                      P0),
  ppl_Polyhedron_equals_Polyhedron(P, P0),
  ppl_delete_Polyhedron(P0),
  ppl_Polyhedron_add_space_dimensions_and_project(P, 2),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A >= 1, B >= 0, C = 0, D = 0],
                                      P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_add_space_dimensions_and_embed/2.
embed :-
  embed(c), embed(nnc).

embed(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_add_constraints(P, [A >= 1, B >= 0]),
  ppl_Polyhedron_add_space_dimensions_and_embed(P, 0),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A >= 1, B >= 0],
                                      P0),
  ppl_Polyhedron_equals_Polyhedron(P, P0),
  ppl_delete_Polyhedron(P0),
  ppl_Polyhedron_add_space_dimensions_and_embed(P, 2),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 4, universe, P1),
  ppl_Polyhedron_add_constraints(P1, [A >= 1, B >= 0]),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_remove_space_dimensions/2.
remove_dim :-
  remove_dim(c), remove_dim(nnc).

remove_dim(T) :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  ppl_Polyhedron_add_constraints(P, [A >= 1, B >= 0, C >= 2]),
  ppl_Polyhedron_remove_space_dimensions(P, []),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A >= 1, B >= 0, C >= 2],
                                      P0),
  ppl_Polyhedron_equals_Polyhedron(P, P0),
  ppl_delete_Polyhedron(P0),
  ppl_Polyhedron_remove_space_dimensions(P,[B]),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A >= 1, B >= 2],
                                      P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  ppl_delete_Polyhedron(P1),
  % Note: now 'B' refers to the old 'C' variable.
  ppl_Polyhedron_remove_space_dimensions(P,[A, B]),
  ppl_Polyhedron_space_dimension(P, 0),
  !,
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_remove_higher_space_dimensions/2.
remove_high_dim :-
  remove_high_dim(c), remove_high_dim(nnc).

remove_high_dim(T) :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  ppl_Polyhedron_add_constraints(P, [A >= 1, B >= 0, C >= 0]),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A >= 1, B >= 0, C >= 0],
                                      P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  ppl_Polyhedron_remove_higher_space_dimensions(P, 1),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A >= 1],
                                      P2),
  ppl_Polyhedron_equals_Polyhedron(P, P2),
  ppl_Polyhedron_remove_higher_space_dimensions(P, 1),
  ppl_Polyhedron_equals_Polyhedron(P, P2),
  ppl_Polyhedron_remove_higher_space_dimensions(P, 0),
  ppl_Polyhedron_space_dimension(P, 0),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2),
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_expand_space_dimension/3.
expand_dim :-
  expand_dim(c), expand_dim(nnc).

expand_dim(T) :-
  make_vars(4, [A, B, C, D]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  ppl_Polyhedron_add_constraints(P, [A >= 1, B >= 0, C >= 2]),
  ppl_Polyhedron_expand_space_dimension(P, B, 1),
  ppl_Polyhedron_space_dimension(P, 4),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A >= 1, B >= 0, C >= 2, D >= 0],
                                      P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  ppl_delete_Polyhedron(P1),
  ppl_Polyhedron_remove_higher_space_dimensions(P, 2),
  ppl_Polyhedron_expand_space_dimension(P, A, 2),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [D >= 1, C >= 1, A >= 1, B >= 0],
                                      P2),
  ppl_Polyhedron_equals_Polyhedron(P, P2),
  ppl_delete_Polyhedron(P2),
  ppl_Polyhedron_space_dimension(P, 4),
  !,
  ppl_delete_Polyhedron(P),
% Example taken from [GopanDMDRS04], page 519.
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, empty, Ptacas),
  ppl_Polyhedron_add_generators(Ptacas,
       [point(A + 2*B), point(A + 3*B), point(A + 4*B)]),
  ppl_Polyhedron_expand_space_dimension(Ptacas, B, 1),
  ppl_Polyhedron_space_dimension(Ptacas, 3),
  clean_ppl_new_Polyhedron_from_generators(T,
       [point(A + 2*B + 2*C), point(A + 2*B + 3*C), point(A + 2*B + 4*C),
        point(A + 3*B + 2*C), point(A + 3*B + 3*C), point(A + 3*B + 4*C),
        point(A + 4*B + 2*C), point(A + 4*B + 3*C), point(A + 4*B + 4*C)],
                                      Ptacas1),
  ppl_Polyhedron_equals_Polyhedron(Ptacas, Ptacas1),
  !,
  ppl_delete_Polyhedron(Ptacas1),
  ppl_delete_Polyhedron(Ptacas).

% Tests ppl_Polyhedron_fold_space_dimension/3.
fold_dims :-
  fold_dims(c), fold_dims(nnc).

fold_dims(T) :-
  make_vars(4, [A, B, C, D]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 4, universe, P),
  ppl_Polyhedron_add_constraints(P, [A >= 1, B >= 0, C >= 2, D >= 0]),
  ppl_Polyhedron_fold_space_dimensions(P, [D], B),
  ppl_Polyhedron_space_dimension(P, 3),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P1),
  ppl_Polyhedron_add_constraints(P1, [A >= 1, B >= 0, C >= 2]),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_Polyhedron_fold_space_dimensions(P, [A, C], B),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 1, universe, P2),
  ppl_Polyhedron_add_constraints(P2, [A >= 0]),
  ppl_Polyhedron_equals_Polyhedron(P, P2),
  ppl_delete_Polyhedron(P2),
  ppl_Polyhedron_space_dimension(P, 1),
  !,
  ppl_delete_Polyhedron(P),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, Ptacas),
  ppl_Polyhedron_add_constraints(Ptacas, [A >= 1, A =< 3, B >= 7, B =< 12]),
  ppl_Polyhedron_fold_space_dimensions(Ptacas, [A], B),
  ppl_Polyhedron_space_dimension(Ptacas, 1),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 1, universe, Ptacas1),
  ppl_Polyhedron_add_constraints(Ptacas1, [A >= 1, A =< 12]),
  ppl_Polyhedron_equals_Polyhedron(Ptacas, Ptacas1),
  !,
  ppl_delete_Polyhedron(Ptacas1),
  ppl_delete_Polyhedron(Ptacas).

% Tests ppl_Polyhedron_map_space_dimensions/2.
map_dim:-
  map_dim(c), map_dim(nnc).

map_dim(T) :-
  make_vars(7, [A, B, C, D, E, F, G]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  ppl_Polyhedron_add_constraints(P, [A >= 2, B >= 1, C >= 0]),
  ppl_Polyhedron_map_space_dimensions(P, [A-B, B-C, C-A]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, Q),
  ppl_Polyhedron_add_constraints(Q, [A >= 0, B >= 2, C >= 1]),
  ppl_Polyhedron_equals_Polyhedron(P, Q),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Q),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 4, empty, P0),
  ppl_Polyhedron_add_generators(P0, [point(2*C), line(A+B), ray(A+C)]),
  ppl_delete_Polyhedron(P0),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 4, empty, P1),
  ppl_Polyhedron_add_generators(P1, [point(2*C), line(A+B), ray(A+C)]),
  ppl_Polyhedron_map_space_dimensions(P1, [A-C, C-A, B-B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, empty, Q1),
  ppl_Polyhedron_add_generators(Q1, [point(2*A), ray(A+C), line(B+C)]),
  ppl_Polyhedron_equals_Polyhedron(P1, Q1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(Q1),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 5, universe, P2),
  ppl_Polyhedron_add_constraints(P2, [B = 2, E = 8]),
  ppl_Polyhedron_add_space_dimensions_and_embed(P2, 2),
  ppl_Polyhedron_map_space_dimensions(P2, [A-A, B-B, C-E, D-F, E-G, F-C, G-D]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 7, universe, Q2),
  ppl_Polyhedron_add_constraints(Q2, [B = 2, G = 8]),
  ppl_Polyhedron_equals_Polyhedron(P2, Q2),
  !,
  ppl_delete_Polyhedron(P2),
  ppl_delete_Polyhedron(Q2).


%%%%%%%%%%%%%%%%%% Affine Transformations %%%%%%%%%%%%%%%%%%%

% Tests ppl_Polyhedron_affine_image/4.
affine_image :-
  affine_image(c), affine_image(nnc).

affine_image(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_add_constraint(P, A - B = 1),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A - B = 1],
                                      P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  ppl_Polyhedron_affine_image(P, A, A + 1, 1),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A - B = 2],
                                      P2),
  ppl_Polyhedron_equals_Polyhedron(P, P2),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2),
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_affine_preimage/4.
affine_preimage :-
  affine_preimage(c), affine_preimage(nnc).

affine_preimage(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_add_constraint(P, A + B >= 10),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A + B >= 10],
                                      P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  ppl_Polyhedron_affine_preimage(P, A, A + 1, 1),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A + B >= 9],
                                      P2),
  ppl_Polyhedron_equals_Polyhedron(P, P2),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2),
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_bounded_affine_image/5
bounded_affine_image :-
  bounded_affine_image(c), bounded_affine_image(nnc).

bounded_affine_image(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_add_constraint(P, A - B = 1),
  ppl_Polyhedron_bounded_affine_image(P, B, A - 1, A + 1, 2),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A - 2*B =< 1, 2*B - A =< 1],
                                      P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_bounded_affine_preimage/5
bounded_affine_preimage :-
  bounded_affine_preimage(c), bounded_affine_preimage(nnc).

bounded_affine_preimage(T) :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_Polyhedron_from_constraints(T,
            [A >= 0, A =< 4, B >= 0, B =< 4, A - B =< 2, A - B >= -2],
            P),
  clean_ppl_new_Polyhedron_from_Polyhedron(T, P, T, P1),
  ppl_Polyhedron_add_space_dimensions_and_embed(P1, 1),
  ppl_Polyhedron_bounded_affine_preimage(P, B, 7 - A, A + 3, 1),
  ppl_Polyhedron_add_constraint(P1, 7 - A =< B),
  ppl_Polyhedron_add_constraint(P1, B =< A + 3),
  ppl_Polyhedron_remove_space_dimensions(P1, [B]),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P),
  % The old NNC fixture generated primitive intermediate conversion rows
  % outside int8 even though its final facets were small. Preserve the
  % self-dependent oblique bounds with smaller offsets in that profile.
  (ppl_Coefficient_bits(8) -> Upper = 2, Band = 1, Lower = 3, Offset = 1
   ; Upper = 4, Band = 2, Lower = 7, Offset = 3),
  clean_ppl_new_Polyhedron_from_constraints(T,
            [A >= 0,A =< Upper,B >= 0,B =< Upper,
             A-B =< Band,A-B >= -Band], Q),
  clean_ppl_new_Polyhedron_from_Polyhedron(T, Q, T, Q1),
  ppl_Polyhedron_add_space_dimensions_and_embed(Q1, 1),
  ppl_Polyhedron_bounded_affine_preimage(Q, B,
               Lower - 3*A + 2*B, B + 5*A - Offset, 1),
  ppl_Polyhedron_add_constraint(Q1, Lower - 3*A + 2*C =< B),
  ppl_Polyhedron_add_constraint(Q1, B =< C + 5*A - Offset),
  ppl_Polyhedron_remove_space_dimensions(Q1, [B]),
  ppl_Polyhedron_equals_Polyhedron(Q, Q1),
  % Eliminate the old B by comparing every lower bound (0, A-Band,
  % Lower-3*A+2*B) with every upper bound (Upper, A+Band, B+5*A-Offset).
  clean_ppl_new_Polyhedron_from_constraints(T,
       [A >= 0,A =< Upper,3*A-2*B >= Lower-Upper,
        4*A-2*B >= Lower-Band,8*A-B >= Lower+Offset,
        5*A+B >= Offset,4*A+B >= Offset-Band], Expected),
  ppl_Polyhedron_equals_Polyhedron(Q, Expected),
  !,
  ppl_delete_Polyhedron(Expected),
  ppl_delete_Polyhedron(Q1),
  ppl_delete_Polyhedron(Q).

% Tests ppl_Polyhedron_generalized_affine_image/5.
affine_image_gen :-
  affine_image_gen(c), affine_image_gen(nnc).

affine_image_gen(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_add_constraint(P, A - B = 1),
  ppl_Polyhedron_generalized_affine_image(P, A, =<, A + 1, 1),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [A - B =< 2],
                                      P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_generalized_affine_preimage/5.
affine_preimage_gen :-
  affine_preimage_gen(c), affine_preimage_gen(nnc).

affine_preimage_gen(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_add_constraints(P, [A >= 0, A =< 4, B =< 5, A =< B]),
  ppl_Polyhedron_generalized_affine_preimage(P, B, >=, A+2, 1),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P1),
  ppl_Polyhedron_add_constraints(P1, [A >= 0, A =< 3]),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_generalized_affine_image_lhs_rhs/4.
affine_image_genlr :-
  make_vars(2, [A, B]),
  affine_image_genlr(c, =<, [B - A =< 2], [A,B]),
  affine_image_genlr(c, =, [B - A = 2], [A,B]),
  affine_image_genlr(nnc, <, [B - A < 2], [A,B]),
  affine_image_genlr(nnc, =<, [B - A =< 2], [A,B]).

affine_image_genlr(T, R, CS, [A,B]) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_add_constraint(P, A - B = 1),
  ppl_Polyhedron_generalized_affine_image_lhs_rhs(P, B - 1, R, A + 1),
  clean_ppl_new_Polyhedron_from_constraints(T, CS, P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P).

% % Tests ppl_Polyhedron_generalized_affine_preimage_lhs_rhs/4.
affine_preimage_genlr :-
  make_vars(2, [A, B]),
  affine_preimage_genlr(c, B - 1, =<,  A + 1,
      [A >= 0, A =< 4, B >= 0, B =< A], [A,B]),
  affine_preimage_genlr(c, B + 1, =, A + 1,
      [A >= 0, A =< 4, B >= 0, B =< A], [A,B]),
  affine_preimage_genlr(nnc, B - 1, <, A + 1,
      [A >= 0, A =< 4, B >= 0, B =< A], [A,B]),
  affine_preimage_genlr(nnc, B - 1, =<, A + 1,
      [A >= 0, A =< 4, B >= 0, B =< A], [A,B]).

affine_preimage_genlr(T, LHS, R, RHS, CS, [A,_B]) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_add_constraints(P, CS),
  ppl_Polyhedron_generalized_affine_preimage_lhs_rhs(P, LHS, R, RHS),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P1),
  ppl_Polyhedron_add_constraints(P1, [A >= 0, A =< 4]),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P).

%%%%%%%%%%%%%%%%%% Widen and Extrapolation Operators %%%%%%%%%%%%%%%%%%%

% Tests ppl_Polyhedron_BHRZ03_widening_assign/2.
widen_BHRZ03 :-
  make_vars(2, [A, B]),
  widen_BHRZ03(c, [A >= 1, B >= 0], [A >= 1, B >= 1],
                  [A >= 1],         [A >= 1, B >= 1]
              ),
  widen_BHRZ03(nnc, [A > 1, B > 0], [A > 1, B > 1],
                    [A > 1],        [A > 1, B > 1]
              ).

widen_BHRZ03(Topology, CS_P, CS_Q, CS_Pa, CS_Qa) :-
  widen_extrapolation_init(P, CS_P, Topology),
  widen_extrapolation_init(Q, CS_Q, Topology),
  ppl_Polyhedron_BHRZ03_widening_assign(P, Q),
  widen_extrapolation_final(P, CS_Pa, Topology),
  widen_extrapolation_final(Q, CS_Qa, Topology).

% Tests ppl_Polyhedron_BHRZ03_widening_assign_with_tokens/4.
widen_BHRZ03_with_tokens :-
  make_vars(2, [A, B]),
  widen_BHRZ03_with_tokens(c, [A >= 1], [A >= 1, B >= 1],
                             [A >= 1], [A >= 1, B >= 1], 1, 1
                         ),
  widen_BHRZ03_with_tokens(c, [A >= 1, B >= 0], [A >= 1, B >= 1],
                             [A >= 1], [A >= 1, B >= 1], 1, 0
                         ),
  widen_BHRZ03_with_tokens(nnc, [A > 1], [A > 1, B > 1],
                               [A > 1], [A > 1, B > 1], 2, 2
                         ),
  widen_BHRZ03_with_tokens(nnc, [A > 1, B >= 0], [A > 1, B >= 1],
                               [A > 1, B >= 0], [A > 1, B >= 1], 3, 1
                         ).

widen_BHRZ03_with_tokens(Topology,
                      CS_P, CS_Q, CS_Pa, CS_Qa, Token_i, Token_o) :-
  widen_extrapolation_init(P, CS_P, Topology),
  widen_extrapolation_init(Q, CS_Q, Topology),
  \+ ppl_Polyhedron_BHRZ03_widening_assign_with_tokens(P, Q,
                                            Token_i, 4),
  \+ ppl_Polyhedron_BHRZ03_widening_assign_with_tokens(P, Q,
                                            Token_i, not_a_number),
  ppl_Polyhedron_BHRZ03_widening_assign_with_tokens(P, Q, Token_i, X),
  ppl_Polyhedron_BHRZ03_widening_assign_with_tokens(P, Q, X, Y),
  Y == Token_o,
  widen_extrapolation_final(P, CS_Pa, Topology),
  widen_extrapolation_final(Q, CS_Qa, Topology), !.

% Tests ppl_Polyhedron_limited_BHRZ03_extrapolation_assign/3.
lim_extrapolate_BHRZ03 :-
  make_vars(2, [A, B]),
  lim_extrapolate_BHRZ03(c, [A >= 1, B >= 0], [A >= 2, B >= 1],
                            [A >= 1, B >= 0], [A >= 1, B >= 0]
                        ),
  lim_extrapolate_BHRZ03(c, [A >= 1, B >= 0], [A >= 2, B >= 1],
                            [A >= 2],         []
                        ),
  lim_extrapolate_BHRZ03(nnc, [A > 1, B > 0], [A > 2, B > 1],
                              [A > 1, B > 0], [A > 1, B > 0]
                        ),
  lim_extrapolate_BHRZ03(nnc, [A > 1, B >= 0], [A > 2, B >= 1],
                              [A >= 2],        []
                        ).

lim_extrapolate_BHRZ03(Topology, CS_P, CS_Q, CS_lim, CS_Pa)  :-
  widen_extrapolation_init(P, CS_P, Topology),
  widen_extrapolation_init(Q, CS_Q, Topology),
  ppl_Polyhedron_limited_BHRZ03_extrapolation_assign(P, Q, CS_lim),
  widen_extrapolation_final(P, CS_Pa, Topology),
  !,
  ppl_delete_Polyhedron(Q).

% Tests ppl_Polyhedron_limited_BHRZ03_extrapolation_assign_with_tokens/5.
lim_extrapolate_BHRZ03_with_tokens :-
  make_vars(2, [A, B]),
  lim_extrapolate_BHRZ03_with_tokens(c,
                  [A >= 1, B >= 0], [A >= 1, B >= 1],
                  [A >= 1, B >= 0], [A >= 1, B >= 0], 1, 0
                                   ),
  lim_extrapolate_BHRZ03_with_tokens(nnc,
                    [A > 1, B > 0], [A > 1, B > 1],
                    [A > 1, B > 0], [A > 1, B > 0], 1, 0
                                   ).

lim_extrapolate_BHRZ03_with_tokens(Topology,
                 CS_P, CS_Q, CS_lim, CS_Pa, Token_i, Token_o) :-
  widen_extrapolation_init(P, CS_P, Topology),
  widen_extrapolation_init(Q, CS_Q, Topology),
  Wrong_Token is Token_i + 1,
  \+ ppl_Polyhedron_limited_BHRZ03_extrapolation_assign_with_tokens(P, Q,
                                            CS_lim, Token_i, Wrong_Token),
  \+ ppl_Polyhedron_limited_BHRZ03_extrapolation_assign_with_tokens(P, Q,
                                            CS_lim, Token_i, not_a_number),
  ppl_Polyhedron_limited_BHRZ03_extrapolation_assign_with_tokens(P, Q,
                                            CS_lim, Token_i, X),
  ppl_Polyhedron_limited_BHRZ03_extrapolation_assign_with_tokens(P, Q,
                                            CS_lim, X, Y),
  Y == Token_o,
  widen_extrapolation_final(P, CS_Pa, Topology),
  !,
  ppl_delete_Polyhedron(Q).


% Tests ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign/3.
bound_extrapolate_BHRZ03 :-
  make_vars(2, [A, B]),
  bound_extrapolate_BHRZ03(c, [A >= 1, B >= 0], [A >= 2, B >= 1],
                              [A >= 1, B >= 0], [A >= 1, B >= 0]
                          ),
  bound_extrapolate_BHRZ03(c, [A >= 1, B >= 0], [A >= 2, B >= 1],
                              [A >= 2],         [A >= 1, B >= 0]
                          ),
  bound_extrapolate_BHRZ03(nnc, [A > 1, B > 0], [A > 2, B > 1],
                                [A > 1, B > 0], [A > 1, B > 0]
                          ),
  bound_extrapolate_BHRZ03(nnc, [A > 1, B >= 0], [A > 2, B >= 1],
                                [A >= 2],        [A > 1, B >= 0]
                          ).

bound_extrapolate_BHRZ03(Topology, CS_P, CS_Q, CS_lim, CS_Pa)  :-
  widen_extrapolation_init(P, CS_P, Topology),
  widen_extrapolation_init(Q, CS_Q, Topology),
  ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign(P, Q, CS_lim),
  widen_extrapolation_final(P, CS_Pa, Topology),
  !,
  ppl_delete_Polyhedron(Q).

% Tests ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign_with_tokens/5.
bound_extrapolate_BHRZ03_with_tokens :-
  make_vars(2, [A, B]),
  bound_extrapolate_BHRZ03_with_tokens(c,
                            [A >= 1, B >= 0], [A >= 1, B >= 1],
                            [A >= 1, B >= 0], [A >= 1, B >= 0], 1, 0
                                     ),
  bound_extrapolate_BHRZ03_with_tokens(nnc,
                            [A > 1, B > 0], [A > 1, B > 1],
                            [A > 1, B > 0], [A > 1, B > 0], 1, 0
                                     ).

bound_extrapolate_BHRZ03_with_tokens(Topology,
                 CS_P, CS_Q, CS_lim, CS_Pa, Token_i, Token_o) :-
  widen_extrapolation_init(P, CS_P, Topology),
  widen_extrapolation_init(Q, CS_Q, Topology),
  Wrong_Token is Token_i + 1,
  \+ ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign_with_tokens(P, Q,
                                         CS_lim, Token_i, Wrong_Token),
  \+ ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign_with_tokens(P, Q,
                                         CS_lim, Token_i, not-a_number),
  ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign_with_tokens(P, Q,
                                         CS_lim, Token_i, X),
  ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign_with_tokens(P, Q,
                                         CS_lim, X, Y),
  Y == Token_o,
  widen_extrapolation_final(P, CS_Pa, Topology),
  !,
  ppl_delete_Polyhedron(Q).

% Tests ppl_Polyhedron_H79_widening_assign/2.
widen_H79 :-
  make_vars(2, [A, B]),
  widen_H79(c,   [A >= 1, B >= 0], [A >= 1, B >= 1],
                 [A >= 1],         [A >= 1, B >= 1]
           ),
  widen_H79(nnc, [A > 1, B > 0], [A > 1, B > 1],
                 [A > 1], [A > 1, B > 1]
           ),
  widen_H79(c,   [A >= 0, A =< 1], [A = 0],
                 [A >= 0],         [A = 0]
           ),
  widen_H79(nnc, [A >= 0, A =< 1], [A = 0],
                 [A >= 0],         [A = 0]
           ).

widen_H79(Topology, CS_P, CS_Q, CS_Pa, CS_Qa) :-
  widen_extrapolation_init(P, CS_P, Topology),
  widen_extrapolation_init(Q, CS_Q, Topology),
  ppl_Polyhedron_H79_widening_assign(P, Q),
  widen_extrapolation_final(P, CS_Pa, Topology),
  widen_extrapolation_final(Q, CS_Qa, Topology).

% Tests ppl_Polyhedron_H79_widening_assign_with_tokens/4.
widen_H79_with_tokens :-
  make_vars(2, [A, B]),
  widen_H79_with_tokens(c, [A >= 1], [A >= 1, B >= 1],
                             [A >= 1], [A >= 1, B >= 1], 1, 1
                         ),
  widen_H79_with_tokens(c, [A >= 1, B >= 0], [A >= 1, B >= 1],
                             [A >= 1], [A >= 1, B >= 1], 1, 0
                         ),
  widen_H79_with_tokens(nnc, [A > 1], [A > 1, B > 1],
                               [A > 1], [A > 1, B > 1], 2, 2
                         ),
  widen_H79_with_tokens(nnc, [A > 1, B >= 0], [A > 1, B >= 1],
                               [A > 1, B >= 0], [A > 1, B >= 1], 3, 1
                         ).

widen_H79_with_tokens(Topology,
                      CS_P, CS_Q, CS_Pa, CS_Qa, Token_i, Token_o) :-
  widen_extrapolation_init(P, CS_P, Topology),
  widen_extrapolation_init(Q, CS_Q, Topology),
  \+ ppl_Polyhedron_H79_widening_assign_with_tokens(P, Q,
                                            Token_i, 4),
  \+ ppl_Polyhedron_H79_widening_assign_with_tokens(P, Q,
                                            Token_i, not_a_number),
  ppl_Polyhedron_H79_widening_assign_with_tokens(P, Q, Token_i, X),
  ppl_Polyhedron_H79_widening_assign_with_tokens(P, Q, X, Y),
  Y == Token_o,
  widen_extrapolation_final(P, CS_Pa, Topology),
  widen_extrapolation_final(Q, CS_Qa, Topology), !.

% Tests ppl_Polyhedron_limited_H79_extrapolation_assign/3.
lim_extrapolate_H79 :-
  make_vars(2, [A, B]),
  lim_extrapolate_H79(c,   [A >= 1, B >= 0], [A >= 2, B >= 1],
                           [A >= 1, B >= 0], [A >= 1, B >= 0]
                     ),
  lim_extrapolate_H79(c,   [A >= 1, B >= 0], [A >= 2, B >= 1],
                           [A >= 2],         []
                     ),
  lim_extrapolate_H79(nnc, [A > 1, B > 0], [A > 2, B > 1],
                           [A > 1, B > 0], [A > 1, B > 0]
                     ),
  lim_extrapolate_H79(nnc, [A > 1, B >= 0], [A > 2, B >= 1],
                           [A >= 2],        []
                     ),
  lim_extrapolate_H79(c,   [A >= 0, A =< 1], [A = 0],
                           [A >= 0], [A >= 0]
                     ),
  lim_extrapolate_H79(nnc, [A >= 0, A =< 1], [A = 0],
                           [A >= 0], [A >= 0]
                    ).

lim_extrapolate_H79(Topology, CS_P, CS_Q, CS_lim, CS_Pa)  :-
  widen_extrapolation_init(P, CS_P, Topology),
  widen_extrapolation_init(Q, CS_Q, Topology),
  ppl_Polyhedron_limited_H79_extrapolation_assign(P, Q, CS_lim),
  widen_extrapolation_final(P, CS_Pa, Topology),
  !,
  ppl_delete_Polyhedron(Q).

% Tests ppl_Polyhedron_limited_H79_extrapolation_assign_with_tokens/5.
lim_extrapolate_H79_with_tokens :-
  make_vars(2, [A, B]),
  lim_extrapolate_H79_with_tokens(c,
                  [A >= 1, B >= 0], [A >= 1, B >= 1],
                  [A >= 1, B >= 0], [A >= 1, B >= 0], 1, 0
                                   ),
  lim_extrapolate_H79_with_tokens(nnc,
                    [A > 1, B > 0], [A > 1, B > 1],
                    [A > 1, B > 0], [A > 1, B > 0], 1, 0
                                   ).

lim_extrapolate_H79_with_tokens(Topology,
                 CS_P, CS_Q, CS_lim, CS_Pa, Token_i, Token_o) :-
  widen_extrapolation_init(P, CS_P, Topology),
  widen_extrapolation_init(Q, CS_Q, Topology),
  Wrong_Token is Token_i + 1,
  \+ ppl_Polyhedron_limited_H79_extrapolation_assign_with_tokens(P, Q,
                                            CS_lim, Token_i, Wrong_Token),
  \+ ppl_Polyhedron_limited_H79_extrapolation_assign_with_tokens(P, Q,
                                            CS_lim, Token_i, not_a_number),
  ppl_Polyhedron_limited_H79_extrapolation_assign_with_tokens(P, Q,
                                            CS_lim, Token_i, X),
  ppl_Polyhedron_limited_H79_extrapolation_assign_with_tokens(P, Q,
                                            CS_lim, X, Y),
  Y == Token_o,
  widen_extrapolation_final(P, CS_Pa, Topology),
  !,
  ppl_delete_Polyhedron(Q).


% Tests ppl_Polyhedron_bounded_H79_extrapolation_assign/3.
bound_extrapolate_H79 :-
  make_vars(2, [A, B]),
  bound_extrapolate_H79(c,   [A >= 1, B >= 0], [A >= 2, B >= 1],
                             [A >= 1, B >= 0], [A >= 1, B >= 0]
                       ),
  bound_extrapolate_H79(c,   [A >= 1, B >= 0], [A >= 2, B >= 1],
                             [A >= 2],         [A >= 1, B >= 0]
                       ),
  bound_extrapolate_H79(nnc, [A > 1, B > 0], [A > 2, B > 1],
                             [A > 1, B > 0], [A > 1, B > 0]
                       ),
  bound_extrapolate_H79(nnc, [A > 1, B >= 0], [A > 2, B >= 1],
                             [A >= 2],        [A > 1, B >= 0]
                       ).

bound_extrapolate_H79(Topology, CS_P, CS_Q, CS_lim, CS_Pa)  :-
  widen_extrapolation_init(P, CS_P, Topology),
  widen_extrapolation_init(Q, CS_Q, Topology),
  ppl_Polyhedron_bounded_H79_extrapolation_assign(P, Q, CS_lim),
  widen_extrapolation_final(P, CS_Pa, Topology),
  !,
  ppl_delete_Polyhedron(Q).


% Tests ppl_Polyhedron_bounded_H79_extrapolation_assign_with_tokens/5.
bound_extrapolate_H79_with_tokens :-
  make_vars(2, [A, B]),
  bound_extrapolate_H79_with_tokens(c,
                            [A >= 1, B >= 0], [A >= 1, B >= 1],
                            [A >= 1, B >= 0], [A >= 1, B >= 0], 1, 0
                                     ),
  bound_extrapolate_H79_with_tokens(nnc,
                            [A > 1, B > 0], [A > 1, B > 1],
                            [A > 1, B > 0], [A > 1, B > 0], 1, 0
                                     ).

bound_extrapolate_H79_with_tokens(Topology,
                 CS_P, CS_Q, CS_lim, CS_Pa, Token_i, Token_o) :-
  widen_extrapolation_init(P, CS_P, Topology),
  widen_extrapolation_init(Q, CS_Q, Topology),
  Wrong_Token is Token_i + 1,
  \+ ppl_Polyhedron_bounded_H79_extrapolation_assign_with_tokens(P, Q,
                                         CS_lim, Token_i, Wrong_Token),
  \+ ppl_Polyhedron_bounded_H79_extrapolation_assign_with_tokens(P, Q,
                                         CS_lim, Token_i, not_a_number),
  ppl_Polyhedron_bounded_H79_extrapolation_assign_with_tokens(P, Q,
                                         CS_lim, Token_i, X),
  ppl_Polyhedron_bounded_H79_extrapolation_assign_with_tokens(P, Q,
                                         CS_lim, X, Y),
  Y == Token_o,
  widen_extrapolation_final(P, CS_Pa, Topology),
  !,
  ppl_delete_Polyhedron(Q).

% widen_extrapolation_init/3 and widen_extrapolation_final/3
% are used in the tests for widening and extrapolation predicates.
widen_extrapolation_init(P, CS, Topology):-
  clean_ppl_new_Polyhedron_from_space_dimension(Topology, 2, universe, P),
  ppl_Polyhedron_add_constraints(P, CS).

widen_extrapolation_final(P,CS, Topology):-
  clean_ppl_new_Polyhedron_from_space_dimension(Topology, 2, universe, P1),
  ppl_Polyhedron_add_constraints(P1, CS),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(P1).

%%%%%%%%%%%%%%%%%% Get Constraint or Generator System %%%%%%%%%%%%%%%%%%%

% Tests ppl_Polyhedron_get_constraints/2.
get_cons :-
  get_cons(c), get_cons(nnc).

get_cons(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_get_constraints(P, []),
  ppl_Polyhedron_add_constraint(P, A - B >= 1),
  \+  ppl_Polyhedron_get_constraints(P, []),
  ppl_Polyhedron_get_constraints(P, [C]),
  clean_ppl_new_Polyhedron_from_constraints(T, [C], Q),
  ppl_Polyhedron_equals_Polyhedron(P, Q),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Q).

% Tests ppl_Polyhedron_get_minimized_constraints/2.
get_min_cons :-
  get_min_cons(c), get_min_cons(nnc).

get_min_cons(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, universe, P),
  ppl_Polyhedron_get_minimized_constraints(P, []),
  ppl_Polyhedron_add_constraints(P, [A - B >= 1, A - B >= 0]),
  ppl_Polyhedron_get_minimized_constraints(P, [C]),
  clean_ppl_new_Polyhedron_from_constraints(T, [C], Q),
  ppl_Polyhedron_equals_Polyhedron(P, Q),
  ppl_Polyhedron_add_constraints(P, [A - B =< 0]),
  \+ppl_Polyhedron_get_minimized_constraints(P, [C]),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Q).

% Tests ppl_Polyhedron_get_generators/2.
get_gens :-
  get_gens(c), get_gens(nnc).

get_gens(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, empty, P),
  ppl_Polyhedron_get_generators(P, []),
  \+ ppl_Polyhedron_get_generators(P, [_]),
  ppl_Polyhedron_add_generator(P, point(A+B)),
  ppl_Polyhedron_get_generators(P, [G]),
  clean_ppl_new_Polyhedron_from_generators(T, [G], Q),
  ppl_Polyhedron_equals_Polyhedron(P, Q),
  ppl_Polyhedron_add_generator(P, point(A+B, 2)),
  ppl_Polyhedron_get_generators(P, GS1),
  ppl_Polyhedron_add_generators(Q, GS1),
  ppl_Polyhedron_equals_Polyhedron(P, Q),
  ppl_Polyhedron_add_generator(P, line(A)),
  ppl_Polyhedron_get_generators(P, GS2),
  ppl_Polyhedron_add_generators(Q, GS2),
  ppl_Polyhedron_equals_Polyhedron(P, Q),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Q).

% Tests ppl_Polyhedron_get_minimized_generators/2.
get_min_gens :-
  get_min_gens(c), get_min_gens(nnc).

get_min_gens(T) :-
  make_vars(2, [A, B]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 2, empty, P),
  ppl_Polyhedron_add_generators(P, [point(2*A), point(A+B), point(2*B)]),
  \+ ppl_Polyhedron_get_minimized_generators(P, [_]),
  ppl_Polyhedron_get_minimized_generators(P, [G1, G2]),
  clean_ppl_new_Polyhedron_from_generators(T, [G1, G2], Q),
  ppl_Polyhedron_equals_Polyhedron(P, Q),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Q).


%%%%%%%%%%%%%%%%%% Polyhedral Relations %%%%%%%%%%%%%%%%%%%%%%%%%%

% Tests ppl_Polyhedron_relation_with_constraint/3.
rel_cons :-
  make_vars(3, [A, B, C]),
  rel_cons(c, [A >= 1, B >= 0, C = 0], [A, B, C]),
  rel_cons(nnc, [A > 1, B >= 0, C = 0], [A, B, C]).

rel_cons(T, CS, [A, B, C]) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  ppl_Polyhedron_add_constraints(P, CS),
  \+ ppl_Polyhedron_relation_with_constraint(P, A = 0, x),
  ppl_Polyhedron_relation_with_constraint(P, A = 0, R),
  R = [is_disjoint],
  ppl_Polyhedron_relation_with_constraint(P, B = 0, R1),
  R1 = [strictly_intersects],
  ppl_Polyhedron_relation_with_constraint(P, A >= 0, R2),
  R2 = [is_included],
  ppl_Polyhedron_relation_with_constraint(P, C >= 0, R3),
  (R3 = [is_included, saturates] ; R3 = [saturates, is_included]),
  ppl_Polyhedron_relation_with_constraint(P, A = B, R4),
  R4 = [strictly_intersects],
  ppl_Polyhedron_add_constraint(P, A = B),
  ppl_Polyhedron_relation_with_constraint(P, A = B, R5),
  (R5 = [is_included, saturates] ; R5 = [saturates, is_included]),
  !,
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_relation_with_generator/3.
rel_gens :-
  make_vars(3, [A, B, C]),
  rel_gens(c, [point(A + B + C), ray(A)], [A, B, C]),
  rel_gens(nnc, [point(A + B + C), ray(A)], [A, B, C]).

rel_gens(T, GS, [A, _, _]) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, empty, P),
  ppl_Polyhedron_add_generators(P, GS),
  \+ppl_Polyhedron_relation_with_generator(P, point(A), x),
  ppl_Polyhedron_relation_with_generator(P, point(A), R),
  R = [],
  ppl_Polyhedron_relation_with_generator(P, ray(A), R1),
  R1 = [subsumes],
  !,
  ppl_delete_Polyhedron(P).

%%%%%%%%%%%%%%%%%% Check Properties %%%%%%%%%%%%%%%%%%%%%%%%%%

%  tests ppl_Polyhedron_is_universe/1,
%        ppl_Polyhedron_is_empty/1,
%        ppl_Polyhedron_is_bounded/1,
%        ppl_Polyhedron_is_topologically_closed/1,
%        ppl_Polyhedron_contains_integer_point/2.
checks :-
  checks(c), checks(nnc).

checks(T) :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, empty, P1),
  ppl_Polyhedron_is_universe(P),
  ppl_Polyhedron_is_empty(P1),
  \+ppl_Polyhedron_is_universe(P1),
  \+ppl_Polyhedron_is_empty(P),
  \+ppl_Polyhedron_contains_integer_point(P1),
  ppl_Polyhedron_contains_integer_point(P),
  ppl_Polyhedron_add_generators(P1, [point(A + B + C, 2)]),
  \+ppl_Polyhedron_contains_integer_point(P1),
  ppl_Polyhedron_add_generators(P1, [point(A + B + C)]),
  ppl_Polyhedron_is_bounded(P1),
  ppl_Polyhedron_contains_integer_point(P1),
  ppl_Polyhedron_add_generators(P1, [ray(A + B + C)]),
  \+ ppl_Polyhedron_is_bounded(P1),
  ppl_Polyhedron_add_constraints(P, [A >= 1, B =< 3, A =< 2]),
  ppl_Polyhedron_contains_integer_point(P),
  ppl_Polyhedron_is_topologically_closed(P),
   (T = nnc ->
     (ppl_Polyhedron_add_constraints(P, [A > 1, B =< 3, A =< 2]),
      \+ ppl_Polyhedron_is_topologically_closed(P),
      ppl_Polyhedron_contains_integer_point(P),
      ppl_Polyhedron_add_constraints(P, [A > 2]),
      ppl_Polyhedron_is_topologically_closed(P))
   ; true
   ),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(P1).

% Tests ppl_Polyhedron_contains_Polyhedron/2.
contains :-
  contains(c), contains(nnc).

contains(T) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P1),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, empty, P2),
  ppl_Polyhedron_contains_Polyhedron(P1, P2),
  \+ppl_Polyhedron_contains_Polyhedron(P2, P1),
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2).

% Tests ppl_Polyhedron_strictly_contains_Polyhedron for C/2.
strict_contains :-
  strict_contains(c), strict_contains(nnc).

strict_contains(T) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P1),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, empty, P2),
  ppl_Polyhedron_strictly_contains_Polyhedron(P1, P2),
  \+ppl_Polyhedron_strictly_contains_Polyhedron(P1, P1),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2).

% Tests ppl_Polyhedron_is_disjoint_from_Polyhedron/2.
disjoint_from :-
  disjoint_from(c), disjoint_from(nnc).

disjoint_from(T) :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [3 >= A, 4*A + B - 2*C >= 5],
                                      P1),
  clean_ppl_new_Polyhedron_from_constraints(T,
                                      [4 =< A, 4*A + B - 2*C >= 5],
                                      P2),
  ppl_Polyhedron_is_disjoint_from_Polyhedron(P1, P2),
  \+ppl_Polyhedron_is_disjoint_from_Polyhedron(P1, P1),
  (T = nnc ->
     (clean_ppl_new_Polyhedron_from_constraints(nnc,
                                      [3 < A, 4*A + B - 2*C >= 5],
                                      P2a),
    ppl_Polyhedron_is_disjoint_from_Polyhedron(P1, P2a),
    ppl_delete_Polyhedron(P2a))
  ; true
  ),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2).

% Tests ppl_Polyhedron_equals_Polyhedron/2.
equals :-
  equals(c), equals(nnc).

equals(T) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P1),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P2),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, empty, P3),
  ppl_Polyhedron_equals_Polyhedron(P1, P2),
  \+ ppl_Polyhedron_equals_Polyhedron(P1, P3),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2),
  ppl_delete_Polyhedron(P3).

% Tests ppl_Polyhedron_OK/1.
ok :-
  ok(c), ok(nnc).

ok(T) :-
  clean_ppl_new_Polyhedron_from_space_dimension(T, 0, universe, P1),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, universe, P2),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 0, empty, P3),
  clean_ppl_new_Polyhedron_from_space_dimension(T, 3, empty, P4),
  ppl_Polyhedron_OK(P1),
  ppl_Polyhedron_OK(P2),
  ppl_Polyhedron_OK(P3),
  ppl_Polyhedron_OK(P4),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2),
  ppl_delete_Polyhedron(P3),
  ppl_delete_Polyhedron(P4).

% Tests ppl_termination_test_MC_C_Polyhedron_MS/1,
%       ppl_termination_test_MS_C_Polyhedron_PR/1.
%       ppl_termination_test_MS_NNC_Polyhedron_MS/1,
%       ppl_termination_test_MS_NNC_Polyhedron_PR/1.
termination_test :-
  make_vars(4, [A, B, C, D]),
  clean_ppl_new_Polyhedron_from_constraints(c,
                                            [A - C >= 0,
                                             -A + C >= 0,
                                             -B + D >= 1,
                                             B >= 0,
                                             A >= 1], P1),
  ppl_termination_test_MS_C_Polyhedron(P1),
  ppl_termination_test_PR_C_Polyhedron(P1),
  clean_ppl_new_Polyhedron_from_constraints(nnc,
                                            [A - C >= 0,
                                             -A + C >= 0,
                                             -B + D >= 1,
                                             B >= 0],
                                            P2),
  ppl_termination_test_MS_NNC_Polyhedron(P2),
  ppl_termination_test_PR_NNC_Polyhedron(P2),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2).

%%%%%%%%%%%%%%%%%%%%%%%%% Polyhedron Bounding Values %%%%%%%%%%%%%%%%%%%%%%%

% Tests ppl_Polyhedron_bounds_from_above/2.
bounds_from_above :-
  make_vars(2, [A, B]),
  bounds_from_above(c, [A >= 1, B >= 0], [B =< 2], B),
  bounds_from_above(nnc, [A > 1, B > 0, B < 1], [A < 2], A).

bounds_from_above(T, CS1, CS2, Var) :-
  clean_ppl_new_Polyhedron_from_constraints(T, CS1, P),
  \+ ppl_Polyhedron_bounds_from_above(P, Var),
  ppl_Polyhedron_add_constraints(P, CS2),
  ppl_Polyhedron_bounds_from_above(P, Var),
  !,
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_bounds_from_below/2.
bounds_from_below :-
  make_vars(2, [A, B]),
  bounds_from_below(c, [B >= 0, B =< 1], [A >= 1], A),
  bounds_from_below(nnc, [B > 0, B < 1], [A > 2], A).

bounds_from_below(T, CS1, CS2, Var) :-
  clean_ppl_new_Polyhedron_from_constraints(T, CS1, P),
  \+ ppl_Polyhedron_bounds_from_below(P, Var),
  ppl_Polyhedron_add_constraints(P, CS2),
  ppl_Polyhedron_bounds_from_below(P, Var),
  ppl_delete_Polyhedron(P).

%%%%%%%%%%%%%%%%%%%%%%%%% Maximize and Minimize %%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Tests ppl_Polyhedron_maximize/5.
maximize :-
  make_vars(2, [A, B]),
  maximize(c, [A >= -1, A =< 1, B >= -1, B =< 1], A + B, 2, 1, true),
  maximize(c, [B >= -1, B =< 1], B, 1, 1, true),
  maximize(nnc, [A > -1, A < 1, B > -1, B < 1], A + B -1, 1, 1, false),
  maximize(nnc, [B > -1, B < 1], B, 1, 1, false).

maximize(T, CS, LE, N, D, Max) :-
  clean_ppl_new_Polyhedron_from_constraints(T, CS, P),
  ppl_Polyhedron_maximize(P, LE, N, D, Max),
  ppl_Polyhedron_add_generator(P, ray(LE)),
  \+ ppl_Polyhedron_maximize(P, LE, _, _, _),
  !,
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_maximize_with_point/5.
maximize_with_point :-
  make_vars(2, [A, B]),
  maximize_with_point(c, [A >= -1, A =< 1, B >= -1, B =< 1],
                                        A + B, 2, 1, true, point(A+B)),
  maximize_with_point(c, [A =< 0],
                                        A, 0, 1, true, point(0)),
  maximize_with_point(nnc, [A > -1, A < 1, B > -1, B < 1],
                                        A + B -1, 1, 1, false, point(A+B)).

maximize_with_point(T, CS, LE, N, D, Max, Point) :-
  clean_ppl_new_Polyhedron_from_constraints(T, CS, P),
  ppl_Polyhedron_maximize_with_point(P, LE, N, D, Max, Point_Max),
  (Point_Max = closure_point(E) ; Point_Max = point(E)),
  clean_ppl_new_Polyhedron_from_generators(T, [point(E)], Pm),
  clean_ppl_new_Polyhedron_from_generators(T, [Point], Qm),
  ppl_Polyhedron_equals_Polyhedron(Pm, Qm),
  !,
  ppl_delete_Polyhedron(Pm),
  ppl_delete_Polyhedron(Qm),
  \+ ppl_Polyhedron_maximize_with_point(P, LE, _N, 0, _, _),
  !,
  ppl_delete_Polyhedron(P).


% Tests ppl_Polyhedron_minimize/5.
minimize :-
  make_vars(2, [A, B]),
  minimize(c, [A >= -1, A =< 1, B >= -1, B =< 1], A + B, -2, 1, true),
  minimize(c, [B >= -1, B =< 1], B, -1, 1, true),
  minimize(nnc, [A > -2, A =< 2, B > -2, B =< 2], A + B + 1, -3, 1, false),
  minimize(nnc, [B > -1, B < 1], B, -1, 1, false).

minimize(T, CS, LE, N, D, Min) :-
  clean_ppl_new_Polyhedron_from_constraints(T, CS, P),
  ppl_Polyhedron_minimize(P, LE, N, D, Min),
  ppl_Polyhedron_add_generator(P, ray(-LE)),
  \+ ppl_Polyhedron_minimize(P, LE, _, _, _),
  !,
  ppl_delete_Polyhedron(P).

% Tests ppl_Polyhedron_minimize_with_point/5.
minimize_with_point :-
  make_vars(2, [A, B]),
  minimize_with_point(c, [A >= -1, A =< 1, B >= -1, B =< 1],
                                        A + B, -2, 1, true, point(-A-B)),
  minimize_with_point(c, [A >= 0],
                                        A, 0, 1, true, point(0)),
  minimize_with_point(nnc, [A > -2, A =< 2, B > -2, B =< 2],
                                        A + B, -4, 1, false, point(-2*A-2*B)).

minimize_with_point(T, CS, LE, N, D, Min, Point) :-
  clean_ppl_new_Polyhedron_from_constraints(T, CS, P),
  ppl_Polyhedron_minimize_with_point(P, LE, N, D, Min, Point_Min),
  (Point_Min = closure_point(E) ; Point_Min = point(E)),
  clean_ppl_new_Polyhedron_from_generators(T, [point(E)], Pm),
  clean_ppl_new_Polyhedron_from_generators(T, [Point], Qm),
  ppl_Polyhedron_equals_Polyhedron(Pm, Qm),
  !,
  ppl_delete_Polyhedron(Pm),
  ppl_delete_Polyhedron(Qm),
   \+ ppl_Polyhedron_minimize_with_point(P, LE, _N, 0, _, _),
  !,
  ppl_delete_Polyhedron(P).

%%%%%%%%%%%%%%%%% Watchdog tests %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Tests Watchdog predicates
% ppl_set_timeout/1
% ppl_set_timeout_exception_atom/1
% ppl_timeout_exception_atom/1
% ppl_reset_timeout/0
%

time_out :-
  time_out(c), time_out(nnc).

add_constraints_and_get_minimized_constraints(P, CS) :-
    ppl_Polyhedron_add_constraints(P, CS),
    ppl_Polyhedron_get_minimized_constraints(P, _).

% Find the constraints for a hypercube for a given dimension.
build_hypercube_constraints(0, [], []).
build_hypercube_constraints(Dim, [V|Vars], [V >= 0, V =< 1|CS]) :-
    Dim1 is Dim - 1,
    build_hypercube_constraints(Dim1, Vars, CS).

% Find the dimension and constraints for
% a hypercube that causes a timeout exception.
compute_timeout_hypercube(Csecs, T, Dim_in, Dim_out, CS_out) :-
    Dim_in =< 100,
    clean_ppl_new_Polyhedron_from_space_dimension(T, Dim_in, universe, P),
    make_vars(Dim_in, Vars),
    build_hypercube_constraints(Dim_in, Vars, CS),
    ppl_timeout_exception_atom(Time_Out_Atom),
    catch((ppl_set_timeout(Csecs),
           add_constraints_and_get_minimized_constraints(P, CS)),
          Time_Out_Atom, Catch_Exception = ok),
    ppl_reset_timeout,
    (Catch_Exception == ok ->
        Dim_out = Dim_in,
        ppl_delete_Polyhedron(P),
        CS_out = CS
    ;
        Dim1 is Dim_in+1,
        ppl_delete_Polyhedron(P),
        compute_timeout_hypercube(Csecs, T, Dim1, Dim_out, CS_out)
    ).

time_out(T) :-
  ppl_set_timeout_exception_atom(pl_time_out),
  \+  ppl_timeout_exception_atom(pl_x),
  ppl_timeout_exception_atom(pl_time_out),
  compute_timeout_hypercube(10, T, 1, Dim, CS),
  !,
  N1 is 1,
  clean_ppl_new_Polyhedron_from_space_dimension(T, Dim, universe, P),
  catch((ppl_set_timeout(N1),
         add_constraints_and_get_minimized_constraints(P, CS)),
        pl_time_out, Catch_Exception = ok),
  ppl_reset_timeout,
  (Catch_Exception == ok ->
      display_message(['while testing time_out, polyhedron with topology',
                 T, 'timeout after', N1, centiseconds])
  ;
      display_message(['while testing time_out, polyhedron with topology',
                 T, 'no timeout after', N1, centiseconds]),
      fail
  ),
  ppl_Polyhedron_OK(P),
  !,
  ppl_delete_Polyhedron(P),
  N2 is 40,
  clean_ppl_new_Polyhedron_from_space_dimension(T, Dim, universe, Q),
  catch((ppl_set_timeout(N2),
         ppl_Polyhedron_is_universe(Q)),
        pl_time_out, Catch_Exception = not_ok),
  ppl_reset_timeout,
  (Catch_Exception == not_ok ->
      display_message(['while testing time_out, polyhedron with topology',
                 T, 'timeout after', N2, centiseconds]),
      fail
  ;
      display_message(['while testing time_out, polyhedron with topology',
                 T, 'no timeout after', N2, centiseconds])
  ),
  ppl_Polyhedron_OK(Q),
  !,
  ppl_delete_Polyhedron(Q).

% PPL_END_POLYHEDRON

%%%%%%%%%%%%%%%%% MIP_Problem tests %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

mip_problem :-
  mip_handle_lifetimes,
  mip_from_cons,
  mip_from_mip,
  mip_swap,
  mip_get,
  mip_control_parameters,
  mip_clear,
  mip_satisfiable,
  mip_add,
  mip_set,
  mip_solve,
  mip_eval.

% PPL-LLR-000212: MIP ownership uses the checked numerical-object registry.
mip_handle_lifetimes :-
  catch(mip_handle_cases, E, throw(error(mip_handle_lifetime_failed,E))).

mip_handle_cases :-
  ppl_new_MIP_Problem_from_space_dimension(1,Good),
  mip_reject_handles([_,0,-1,invalid,[],[invalid],ppl_domain(0),
    ppl_domain(-1),ppl_domain(invalid),ppl_domain(2147483646),
    ppl_domain(1,2),ppl_domain_view(1,1,1),ppl_domain_iterator(1)],Good),
  ppl_new_PIP_Problem_from_space_dimension(1,PIP),
  mip_foreign_rejects(PIP,Good),
  pip_expect_invalid(ppl_PIP_Problem_space_dimension(Good,_)),
  pip_expect_invalid(ppl_delete_PIP_Problem(Good)),
  ppl_PIP_Problem_space_dimension(PIP,1),ppl_delete_PIP_Problem(PIP),
  mip_wrong_domain_if_selected('Grid','Grid',Good),
  mip_wrong_domain_if_selected('C_Polyhedron','Polyhedron',Good),
  mip_wrong_domain_if_selected('NNC_Polyhedron','Polyhedron',Good),
  mip_wrong_powerset_if_selected('Pointset_Powerset_Grid',Good),
  mip_wrong_powerset_if_selected('Pointset_Powerset_C_Polyhedron',Good),
  mip_wrong_powerset_if_selected('Pointset_Powerset_NNC_Polyhedron',Good),
  ppl_new_MIP_Problem_from_MIP_Problem(Good,Old),ppl_delete_MIP_Problem(Old),
  ppl_new_MIP_Problem_from_MIP_Problem(Good,Fresh),Old\==Fresh,
  mip_foreign_rejects(Old,Good),ppl_MIP_Problem_space_dimension(Fresh,1),
  ppl_delete_MIP_Problem(Fresh),ppl_delete_MIP_Problem(Good),
  mip_owned_copy_and_updates,
  mip_failed_outputs(300),
  ppl_new_MIP_Problem_from_space_dimension(1,High),
  High=..[_,Id],integer(Id),Id>127,ppl_delete_MIP_Problem(High),
  mip_handle_reinitialization.

mip_reject_handles([],_).
mip_reject_handles([Bad|Rest],Good) :-
  mip_foreign_rejects(Bad,Good),mip_reject_handles(Rest,Good).

% Every handle-taking entry, including both swap operands and copy/delete.
mip_foreign_rejects(Bad,Good) :-
  make_vars(1,[X]),
  pip_expect_invalid(ppl_new_MIP_Problem_from_MIP_Problem(Bad,_)),
  pip_expect_invalid(ppl_MIP_Problem_swap(Bad,Good)),
  pip_expect_invalid(ppl_MIP_Problem_swap(Good,Bad)),
  pip_expect_invalid(ppl_delete_MIP_Problem(Bad)),
  pip_expect_invalid(ppl_MIP_Problem_space_dimension(Bad,_)),
  pip_expect_invalid(ppl_MIP_Problem_integer_space_dimensions(Bad,_)),
  pip_expect_invalid(ppl_MIP_Problem_constraints(Bad,_)),
  pip_expect_invalid(ppl_MIP_Problem_objective_function(Bad,_)),
  pip_expect_invalid(ppl_MIP_Problem_optimization_mode(Bad,_)),
  pip_expect_invalid(ppl_MIP_Problem_clear(Bad)),
  pip_expect_invalid(ppl_MIP_Problem_add_space_dimensions_and_embed(Bad,1)),
  pip_expect_invalid(ppl_MIP_Problem_add_to_integer_space_dimensions(Bad,[X])),
  pip_expect_invalid(ppl_MIP_Problem_add_constraint(Bad,X>=0)),
  pip_expect_invalid(ppl_MIP_Problem_add_constraints(Bad,[X>=0])),
  pip_expect_invalid(ppl_MIP_Problem_set_objective_function(Bad,X)),
  pip_expect_invalid(ppl_MIP_Problem_set_optimization_mode(Bad,min)),
  pip_expect_invalid(ppl_MIP_Problem_set_control_parameter(Bad,pricing_textbook)),
  pip_expect_invalid(ppl_MIP_Problem_get_control_parameter(Bad,pricing,_)),
  pip_expect_invalid(ppl_MIP_Problem_is_satisfiable(Bad)),
  pip_expect_invalid(ppl_MIP_Problem_solve(Bad,_)),
  pip_expect_invalid(ppl_MIP_Problem_feasible_point(Bad,_)),
  pip_expect_invalid(ppl_MIP_Problem_optimizing_point(Bad,_)),
  pip_expect_invalid(ppl_MIP_Problem_optimal_value(Bad,_,_)),
  pip_expect_invalid(ppl_MIP_Problem_evaluate_objective_function(Bad,point(X),_,_)),
  pip_expect_invalid(ppl_MIP_Problem_OK(Bad)),
  pip_expect_invalid(ppl_MIP_Problem_ascii_dump(Bad)),
  ppl_MIP_Problem_space_dimension(Good,1),ppl_MIP_Problem_OK(Good).

mip_wrong_domain_if_selected(Topology,Class,Good) :-
  domain_constructor(Topology,Name),
  (domain_predicate_available(Name,3) ->
    domain_make(Topology,universe,Domain),mip_foreign_rejects(Domain,Good),
    pip_expect_invalid(domain_call(Class,'_space_dimension',[Good,_])),
    pip_expect_invalid(domain_delete(Class,Good)),
    domain_call(Class,'_space_dimension',[Domain,1]),domain_delete(Class,Domain)
  ; true).
mip_wrong_powerset_if_selected(Class,Good) :-
  domain_constructor(Class,Name),
  (domain_predicate_available(Name,3) ->
    domain_make(Class,universe,Set),domain_call(Class,'_begin_iterator',[Set,I]),
    domain_call(Class,'_get_disjunct',[I,View]),
    mip_foreign_rejects(Set,Good),mip_foreign_rejects(I,Good),
    mip_foreign_rejects(View,Good),
    domain_call(Class,'_get_disjunct',[I,View]),
    domain_call(Class,'_size',[Set,1]),domain_call(Class,'_OK',[Set]),
    domain_delete_iterator(Class,I),domain_delete(Class,Set)
  ; true).

mip_owned_copy_and_updates :-
  make_vars(1,[X]),ppl_new_MIP_Problem(1,[X>=0,X=<3],X,max,P),
  ppl_MIP_Problem_add_to_integer_space_dimensions(P,[X]),
  ppl_MIP_Problem_set_control_parameter(P,pricing_textbook),
  ppl_new_MIP_Problem_from_MIP_Problem(P,Q),
  ppl_MIP_Problem_clear(P),ppl_MIP_Problem_space_dimension(P,0),
  ppl_MIP_Problem_space_dimension(Q,1),ppl_MIP_Problem_solve(Q,optimized),
  ppl_MIP_Problem_optimal_value(Q,3,1),
  ppl_MIP_Problem_evaluate_objective_function(Q,point(2*X),2,1),
  ppl_MIP_Problem_integer_space_dimensions(Q,[X]),
  ppl_MIP_Problem_optimization_mode(Q,max),
  ppl_MIP_Problem_get_control_parameter(Q,pricing,pricing_textbook),
  ppl_MIP_Problem_swap(P,Q),ppl_MIP_Problem_swap(P,P),
  ppl_MIP_Problem_space_dimension(P,1),ppl_MIP_Problem_space_dimension(Q,0),
  ppl_MIP_Problem_set_optimization_mode(P,min),
  ppl_MIP_Problem_set_objective_function(P,X),
  ppl_MIP_Problem_add_constraint(P,X>=1),
  ppl_MIP_Problem_add_constraints(P,[X=<2]),
  ppl_MIP_Problem_add_space_dimensions_and_embed(P,0),
  ppl_MIP_Problem_solve(P,optimized),ppl_MIP_Problem_optimal_value(P,1,1),
  ppl_MIP_Problem_OK(P),ppl_MIP_Problem_OK(Q),
  ppl_delete_MIP_Problem(P),ppl_delete_MIP_Problem(Q).

mip_failed_outputs(0) :- !.
mip_failed_outputs(N) :-
  ppl_new_MIP_Problem_from_space_dimension(1,P),
  \+ppl_new_MIP_Problem_from_space_dimension(1,not_a_handle),
  \+ppl_new_MIP_Problem_from_space_dimension(1,P),
  \+ppl_new_MIP_Problem(1,[],0,max,not_a_handle),
  \+ppl_new_MIP_Problem(1,[],0,max,P),
  \+ppl_new_MIP_Problem_from_MIP_Problem(P,not_a_handle),
  \+ppl_new_MIP_Problem_from_MIP_Problem(P,P),
  ppl_MIP_Problem_space_dimension(P,1),ppl_delete_MIP_Problem(P),
  Next is N-1,mip_failed_outputs(Next).

mip_handle_reinitialization :-
  ppl_new_MIP_Problem_from_space_dimension(1,Old),
  ppl_new_MIP_Problem_from_MIP_Problem(Old,Copy),
  ppl_finalize,ppl_initialize,
  ppl_new_MIP_Problem_from_space_dimension(1,Fresh),
  Old\==Fresh,Copy\==Fresh,
  mip_foreign_rejects(Old,Fresh),mip_foreign_rejects(Copy,Fresh),
  ppl_delete_MIP_Problem(Fresh).

mip_from_cons :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_MIP_Problem(3, [A >= -1, B >= 5, C >= 0, C =< 3], C, max, MIP),
  ppl_MIP_Problem_space_dimension(MIP, 3),
  ppl_MIP_Problem_constraints(MIP, CS),
  ppl_MIP_Problem_objective_function(MIP, Obj),
  compare_lin_expressions(Obj, C),
  ppl_MIP_Problem_optimization_mode(MIP, max),
  compare_constraint_systems(CS, [A >= -1, B >= 5, C >= 0, C =< 3]),
  !,
  ppl_delete_MIP_Problem(MIP).

mip_from_mip :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_MIP_Problem(
    3, [A >= -1, B >= 5, C >= 0, C =< 3], C, max, MIP1),
  clean_ppl_new_MIP_Problem_from_MIP_Problem(MIP1, MIP),
  ppl_MIP_Problem_objective_function(MIP, Obj),
  compare_lin_expressions(Obj, C),
  ppl_MIP_Problem_optimization_mode(MIP, max),
  ppl_MIP_Problem_constraints(MIP, CS),
  ppl_MIP_Problem_constraints(MIP1, Expect_CS),
  compare_constraint_systems(CS, Expect_CS),
  !,
  ppl_delete_MIP_Problem(MIP1),
  ppl_delete_MIP_Problem(MIP).

mip_swap :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_MIP_Problem(0, [], 0, max, MIP),
  clean_ppl_new_MIP_Problem(
    3, [A >= -1, B >= 5, C >= 0, C =< 3], C, max, MIP1),
  ppl_MIP_Problem_swap(MIP, MIP1),
  ppl_MIP_Problem_constraints(MIP, CS),
  ppl_MIP_Problem_constraints(MIP1, CS1),
  CS1 == [],
  compare_constraint_systems(CS, [A >= -1, B >= 5, C >= 0, C =< 3]),
  !,
  ppl_delete_MIP_Problem(MIP1),
  ppl_delete_MIP_Problem(MIP).

mip_get :-
  make_vars(3, [A, B, C]),

  ppl_new_MIP_Problem(3, [], A + 3, min, MIP0),
  ppl_MIP_Problem_objective_function(MIP0, Obj0),
  compare_lin_expressions(Obj0, A + 3),

  ppl_new_MIP_Problem(3, [], 3, min, MIP1),
  ppl_MIP_Problem_objective_function(MIP1, Obj1),
  compare_lin_expressions(Obj1, 3),

  clean_ppl_new_MIP_Problem(3, [A >= -1, B >= 5, C >= 0, C =< 3], C, max, MIP),
  ppl_MIP_Problem_constraints(MIP, CS),
  compare_constraint_systems(CS, [A >= -1, B >= 5, C >= 0, C =< 3]),
  ppl_MIP_Problem_objective_function(MIP, Obj),
  compare_lin_expressions(Obj, C),
  ppl_MIP_Problem_optimization_mode(MIP, Opt),
  Opt = max,
  !,
  ppl_delete_MIP_Problem(MIP0),
  ppl_delete_MIP_Problem(MIP1),
  ppl_delete_MIP_Problem(MIP).

mip_control_parameters :-
  make_vars(1, [A]),

  ppl_new_MIP_Problem(3, [], A + 3, min, MIP0),
  clean_ppl_new_MIP_Problem_from_MIP_Problem(MIP0, MIP1),
  ppl_MIP_Problem_get_control_parameter(MIP0, pricing, Cp_value0),
  ppl_MIP_Problem_set_control_parameter(MIP1, Cp_value0),
  ppl_MIP_Problem_get_control_parameter(MIP1, pricing, Cp_value1),
  Cp_value0 == Cp_value1,
  ppl_MIP_Problem_set_control_parameter(MIP0, pricing_steepest_edge_float),
  ppl_MIP_Problem_get_control_parameter(MIP0, pricing, Cp_value2),
  Cp_value2 == pricing_steepest_edge_float,
  ppl_MIP_Problem_set_control_parameter(MIP0, pricing_steepest_edge_exact),
  ppl_MIP_Problem_get_control_parameter(MIP0, pricing, Cp_value3),
  Cp_value3 == pricing_steepest_edge_exact,
  ppl_MIP_Problem_set_control_parameter(MIP0, pricing_textbook),
  ppl_MIP_Problem_get_control_parameter(MIP0, pricing, Cp_value4),
  Cp_value4 == pricing_textbook,
  !,
  ppl_delete_MIP_Problem(MIP0),
  ppl_delete_MIP_Problem(MIP1).

mip_clear :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_MIP_Problem(3, [A >= -1, B >= 5, C >= 0, C =< 3], C, min, MIP),
  ppl_MIP_Problem_clear(MIP),
  ppl_MIP_Problem_space_dimension(MIP, D),
  D == 0,
  ppl_MIP_Problem_constraints(MIP, CS),
  CS == [],
  ppl_MIP_Problem_objective_function(MIP, Obj),
  compare_lin_expressions(Obj, 0),
  ppl_MIP_Problem_optimization_mode(MIP, Opt),
  Opt == max,
  !,
  ppl_delete_MIP_Problem(MIP).

mip_satisfiable :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_MIP_Problem(3, [A >= -1, B >= 5, C >= 0, C =< 3], C, max, MIP),
  ppl_MIP_Problem_is_satisfiable(MIP),
  ppl_MIP_Problem_add_constraint(MIP, A + B =< 0),
  \+ ppl_MIP_Problem_is_satisfiable(MIP),
  !,
  ppl_delete_MIP_Problem(MIP).

mip_add :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_MIP_Problem_from_space_dimension(0, MIP),
  ppl_MIP_Problem_add_space_dimensions_and_embed(MIP, 1),
  ppl_MIP_Problem_add_constraint(MIP, A >= 0),
  ppl_MIP_Problem_add_space_dimensions_and_embed(MIP, 2),
  ppl_MIP_Problem_add_constraints(
    MIP,[A =< 3, A + B + C >= 9, B >= 5, C =< 5]),
  clean_ppl_new_MIP_Problem(
    3, [A >= 0, A =< 3, A + B + C >= 9, B >= 5, C =< 5], 2*B-C, max, MIP1),
  ppl_MIP_Problem_solve(MIP, Status),
  Status == optimized,
  ppl_MIP_Problem_solve(MIP1, Status1),
  Status1 == unbounded,
  ppl_MIP_Problem_optimal_value(MIP, N, D),
  N == 0,
  D == 1,
  ppl_MIP_Problem_constraints(MIP, CS),
  ppl_MIP_Problem_constraints(MIP1, Expect_CS),
  compare_constraint_systems(CS, Expect_CS),
  !,
  ppl_delete_MIP_Problem(MIP),
  ppl_delete_MIP_Problem(MIP1).

mip_set :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_MIP_Problem(
    3, [A >= 0, A =< 3, A + B + C >= 9, B >= 5, C =< 5], 0, max, MIP),
  ppl_MIP_Problem_objective_function(MIP, 0),
  ppl_MIP_Problem_optimization_mode(MIP, max),
  ppl_MIP_Problem_set_objective_function(MIP, 2*B-C),
  ppl_MIP_Problem_set_optimization_mode(MIP, min),
  ppl_MIP_Problem_objective_function(MIP, Obj),
  compare_lin_expressions(Obj, 2*B-C),
  ppl_MIP_Problem_optimization_mode(MIP, min),
  ppl_MIP_Problem_solve(MIP, optimized),
  !,
  ppl_delete_MIP_Problem(MIP).

mip_solve :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_MIP_Problem(
    3, [A >= 0, A =< 3, A + B + C >= 9, B >= 5, C =< 5], 0, max, MIP),
  ppl_MIP_Problem_objective_function(MIP, 0),
  ppl_MIP_Problem_optimization_mode(MIP, max),
  ppl_MIP_Problem_set_objective_function(MIP, 2*B-C),
  ppl_MIP_Problem_set_optimization_mode(MIP, min),
  ppl_MIP_Problem_solve(MIP, optimized),
  ppl_MIP_Problem_set_objective_function(MIP, C),
  ppl_MIP_Problem_solve(MIP, unbounded),
  ppl_MIP_Problem_add_constraint(MIP, B = 0),
  ppl_MIP_Problem_solve(MIP, unfeasible),
  \+ppl_MIP_Problem_solve(MIP, invalid_status),
  !,
  ppl_delete_MIP_Problem(MIP).

mip_eval :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_MIP_Problem(
    3, [A >= 0, A =< 3, A + B + C >= 9, B >= 5, C =< 5], 2*B-C, min, MIP),
  \+ ppl_MIP_Problem_optimizing_point(MIP, closure_point(_X)),
  ppl_MIP_Problem_optimizing_point(MIP, Point),
  ppl_MIP_Problem_feasible_point(MIP, Point),
  \+ ppl_MIP_Problem_feasible_point(MIP, point(B)),
  compare_points(Point, point(5*B+5*C)),
  \+ ppl_MIP_Problem_optimal_value(MIP, 2, 1),
  ppl_MIP_Problem_optimal_value(MIP, N, D),
  \+ ppl_MIP_Problem_evaluate_objective_function(MIP, Point, 2, 1),
  ppl_MIP_Problem_evaluate_objective_function(MIP, Point, N1, D1),
  N == N1,
  D == D1,
  ppl_MIP_Problem_OK(MIP),
  !,
  ppl_delete_MIP_Problem(MIP).

%%%%%%%%%%%%%%%%% PIP_Problem tests %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

pip_problem :-
  domain_handle_lifetimes,
  pip_handle_lifetimes,
  pip_artificial_order,
  pip_from_cons,
  pip_from_pip,
  pip_swap,
  pip_control_parameters,
  pip_clear,
  pip_satisfiable,
  pip_add,
  pip_set,
  pip_solve,
  pip_solution.

pip_from_cons :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_PIP_Problem_from_space_dimension(3, PIP1),
  ppl_PIP_Problem_space_dimension(PIP1, 3),
  ppl_PIP_Problem_OK(PIP1),
  clean_ppl_new_PIP_Problem(3, [A >= -1, B >= 5, C >= 0, C =< 3], [C], PIP),
  ppl_PIP_Problem_space_dimension(PIP, 3),
  ppl_PIP_Problem_parameter_space_dimensions(PIP, [C]),
  ppl_PIP_Problem_constraints(PIP, CS),
  compare_constraint_systems(CS, [A >= -1, B >= 5, C >= 0, C =< 3]),
  !,
  ppl_delete_PIP_Problem(PIP1),
  ppl_delete_PIP_Problem(PIP).

pip_from_pip :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_PIP_Problem(
    3, [A >= -1, B >= 5, C >= 0, C =< 3], [C], PIP1),
  clean_ppl_new_PIP_Problem_from_PIP_Problem(PIP1, PIP),
  ppl_PIP_Problem_constraints(PIP, CS),
  ppl_PIP_Problem_constraints(PIP1, Expect_CS),
  compare_constraint_systems(CS, Expect_CS),
  !,
  ppl_delete_PIP_Problem(PIP1),
  ppl_delete_PIP_Problem(PIP).

pip_swap :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_PIP_Problem_from_space_dimension(0, PIP),
  clean_ppl_new_PIP_Problem(
    3, [A >= -1, B >= 5, C >= 0, C =< 3], [C], PIP1),
  ppl_PIP_Problem_swap(PIP, PIP1),
  ppl_PIP_Problem_constraints(PIP, CS),
  ppl_PIP_Problem_constraints(PIP1, CS1),
  CS1 == [],
  compare_constraint_systems(CS, [A >= -1, B >= 5, C >= 0, C =< 3]),
  !,
  ppl_delete_PIP_Problem(PIP1),
  ppl_delete_PIP_Problem(PIP).

pip_control_parameters :-
  make_vars(1, [A]),

  ppl_new_PIP_Problem(3, [], [A], PIP0),
  clean_ppl_new_PIP_Problem_from_PIP_Problem(PIP0, PIP1),
  ppl_PIP_Problem_get_control_parameter(PIP0, cutting_strategy, Cp_value0),
  ppl_PIP_Problem_set_control_parameter(PIP1, Cp_value0),
  ppl_PIP_Problem_get_control_parameter(PIP1, cutting_strategy, Cp_value1),
  Cp_value0 == Cp_value1,
  ppl_PIP_Problem_set_control_parameter(PIP0, cutting_strategy_first),
  ppl_PIP_Problem_get_control_parameter(PIP0, cutting_strategy, Cp_value2),
  Cp_value2 == cutting_strategy_first,
  ppl_PIP_Problem_set_control_parameter(PIP0, cutting_strategy_deepest),
  ppl_PIP_Problem_get_control_parameter(PIP0, cutting_strategy, Cp_value3),
  Cp_value3 == cutting_strategy_deepest,
  ppl_PIP_Problem_set_control_parameter(PIP0, cutting_strategy_all),
  ppl_PIP_Problem_get_control_parameter(PIP0, cutting_strategy, Cp_value4),
  Cp_value4 == cutting_strategy_all,

  ppl_PIP_Problem_get_control_parameter(PIP0, pivot_row_strategy, Cp_value5),
  ppl_PIP_Problem_set_control_parameter(PIP1, Cp_value5),
  ppl_PIP_Problem_get_control_parameter(PIP1, pivot_row_strategy, Cp_value6),
  Cp_value5 == Cp_value6,
  ppl_PIP_Problem_set_control_parameter(PIP0, pivot_row_strategy_first),
  ppl_PIP_Problem_get_control_parameter(PIP0, pivot_row_strategy, Cp_value7),
  Cp_value7 == pivot_row_strategy_first,
  ppl_PIP_Problem_set_control_parameter(PIP0, pivot_row_strategy_max_column),
  ppl_PIP_Problem_get_control_parameter(PIP0, pivot_row_strategy, Cp_value8),
  Cp_value8 == pivot_row_strategy_max_column,
 !,
  ppl_delete_PIP_Problem(PIP0),
  ppl_delete_PIP_Problem(PIP1).

pip_clear :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_PIP_Problem(3, [A >= -1, B >= 5, C >= 0, C =< 3], [C], PIP),
  ppl_PIP_Problem_clear(PIP),
  ppl_PIP_Problem_space_dimension(PIP, D),
  D == 0,
  ppl_PIP_Problem_constraints(PIP, CS),
  CS == [],
  !,
  ppl_delete_PIP_Problem(PIP).

pip_satisfiable :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_PIP_Problem(3, [A >= -1, B >= 5, C >= 0, C =< 3], [C], PIP),
  ppl_PIP_Problem_is_satisfiable(PIP),
  ppl_PIP_Problem_add_constraint(PIP, A + B =< 0),
  \+ ppl_PIP_Problem_is_satisfiable(PIP),
  !,
  ppl_delete_PIP_Problem(PIP).

pip_add :-
  make_vars(4, [A, B, C, D]),
  clean_ppl_new_PIP_Problem_from_space_dimension(0, PIP),
  ppl_PIP_Problem_add_space_dimensions_and_embed(PIP, 1, 0),
  ppl_PIP_Problem_add_constraint(PIP, A >= 0),
  ppl_PIP_Problem_add_space_dimensions_and_embed(PIP, 2, 1),
  ppl_PIP_Problem_add_constraints(
    PIP, [A =< 3, A + B + C >= 9, B >= 5, C =< 5]),
  clean_ppl_new_PIP_Problem(
    4, [A >= 0, A =< 3, A + B + C >= 9, B >= 5, C =< 5], [D], PIP1),
  ppl_PIP_Problem_constraints(PIP, CS),
  ppl_PIP_Problem_constraints(PIP1, Expect_CS),
  compare_constraint_systems(CS, Expect_CS),
  !,
  ppl_delete_PIP_Problem(PIP),
  ppl_delete_PIP_Problem(PIP1).

pip_set :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_PIP_Problem(
    3, [A >= 0, A =< 3, A + B + C >= 9, B >= 5, C =< 5], [B], PIP),
  \+ ppl_PIP_Problem_has_big_parameter_dimension(PIP, _X),
  ppl_PIP_Problem_solve(PIP, optimized),
  !,
  ppl_delete_PIP_Problem(PIP),

  make_vars(4, [X, Y, P, M]),
  clean_ppl_new_PIP_Problem(
    4, [Y - M >= -2*X + 2*M - 4, 2*Y - 2*M =< X - M + 2*P], [P, M], PIP1),
  ppl_PIP_Problem_set_big_parameter_dimension(PIP1, 3),
  ppl_PIP_Problem_has_big_parameter_dimension(PIP1, 3),
  ppl_PIP_Problem_solve(PIP1, optimized),
  !,
  ppl_delete_PIP_Problem(PIP1).

pip_solve :-
  make_vars(3, [A, B, C]),
  clean_ppl_new_PIP_Problem(
    3, [A >= 0, A =< 3, A + B + C >= 9, B >= 5, C =< 5], [B], PIP),
  ppl_PIP_Problem_solve(PIP, Status),
  Status == optimized,
  clean_ppl_new_PIP_Problem(
    3, [A >= 0, A =< 3, A + B + C >= 9, B >= 5, C =< 5], [B,C], PIP1),
  ppl_PIP_Problem_add_constraint(PIP1, C >= 6),
  ppl_PIP_Problem_solve(PIP1, Status1),
  Status1 == unfeasible,
  ppl_PIP_Problem_add_constraint(PIP, B = 0),
  ppl_PIP_Problem_solve(PIP, unfeasible),
  \+ppl_PIP_Problem_solve(PIP, invalid_status),
  !,
  ppl_delete_PIP_Problem(PIP),
  ppl_delete_PIP_Problem(PIP1).

pip_solution :-
  make_vars(4, [I, J, M, N]),
  clean_ppl_new_PIP_Problem(
    4, [3*J >= -2*I + 8, J =< 4*I - 4, J =< M, I =< N], [M,N], PIP),
  ppl_PIP_Problem_solution(PIP, Node),
  ppl_PIP_Tree_Node_artificials(Node, Artificials),
  Artificials = [],
  \+ ppl_PIP_Tree_Node_is_solution(Node),
  ppl_PIP_Tree_Node_constraints(Node, _CS),
  ppl_PIP_Tree_Node_is_decision(Node),
  ppl_PIP_Tree_Node_constraints(Node, _CS1),
  ppl_PIP_Tree_Node_true_child(Node, TChild),
  ppl_PIP_Tree_Node_false_child(Node, _FChild),
  ppl_PIP_Tree_Node_is_decision(TChild),
  ppl_PIP_Tree_Node_true_child(TChild, TTChild),
  \+ ppl_PIP_Tree_Node_is_decision(TTChild),
  ppl_PIP_Tree_Node_is_solution(TTChild),
  ppl_PIP_Tree_Node_parametric_values(TTChild, I, _TPV),
  ppl_PIP_Tree_Node_false_child(TChild, FTChild),
  ppl_PIP_Tree_Node_artificials(FTChild, FTChild_Artificials),
  FTChild_Artificials = [Art_LinExpr/Art_Den],
  compare_lin_expressions(Art_LinExpr, M),
  Art_Den = 2,
  ppl_PIP_Tree_Node_is_solution(FTChild),
  ppl_PIP_Tree_Node_parametric_values(FTChild, I, _FPV),
  ppl_PIP_Problem_OK(PIP),
  ppl_PIP_Tree_Node_OK(Node),
  !,
  ppl_delete_PIP_Problem(PIP).

% PPL-LLR-000212: generated domain/iterator ownership and read-only views.
domain_handle_lifetimes :-
  catch((domain_view_classes,domain_partition_outputs), E,
        throw(error(domain_handle_lifetime_failed,E))).
domain_view_classes :-
  domain_view_if_selected('Pointset_Powerset_C_Polyhedron','Polyhedron','C_Polyhedron'),
  domain_view_if_selected('Pointset_Powerset_NNC_Polyhedron','Polyhedron','NNC_Polyhedron'),
  domain_view_if_selected('Pointset_Powerset_Grid','Grid','Grid').
domain_call(Class, Suffix, Args) :-
  atom_concat(ppl_,Class,Prefix), atom_concat(Prefix,Suffix,Name),
  Goal=..[Name|Args], call(Goal).
% Ciao keeps imported foreign predicates in their defining module.
domain_predicate_available(Name, Arity) :-
  (prolog_system('Ciao') -> current_predicate(Name/Arity,ppl_ciao)
  ; current_predicate(Name/Arity)).
domain_constructor(Class, Name) :-
  atom_concat(ppl_new_,Class,Prefix),
  atom_concat(Prefix,'_from_space_dimension',Name).
domain_make(Class, Kind, Owner) :-
  domain_constructor(Class,Name), Goal=..[Name,1,Kind,Owner], call(Goal).
domain_view_if_selected(Class, Simple, Topology) :-
  domain_constructor(Class,Name),
  (domain_predicate_available(Name,3) -> domain_view_cases(Class,Simple,Topology) ; true).
domain_bad_iterator(Class, I) :-
  pip_expect_invalid(domain_call(Class,'_increment_iterator',[I])),
  pip_expect_invalid(domain_call(Class,'_iterator_equals_iterator',[I,I])),
  pip_expect_invalid(domain_call(Class,'_get_disjunct',[I,_])).
domain_bad_view(Class, Owner, View) :-
  pip_expect_invalid(domain_call(Class,'_add_disjunct',[Owner,View])).
domain_delete_iterators(_,[]).
domain_delete_iterators(C,[I|Is]) :-
  domain_delete_iterator(C,I),
  domain_delete_iterators(C,Is).
domain_delete_iterator(C,I) :-
  atom_concat(ppl_delete_,C,P),atom_concat(P,'_iterator',Name),
  G=..[Name,I],call(G).
domain_delete(C,O) :- atom_concat(ppl_delete_,C,Name),G=..[Name,O],call(G).

domain_view_cases(C, Simple, Topology) :-
  domain_make(C,universe,P), domain_make(C,universe,Q),
  domain_call(C,'_begin_iterator',[P,I]),
  domain_call(C,'_end_iterator',[P,End]),
  domain_call(C,'_begin_iterator',[Q,Foreign]),
  atom_concat(ppl_new_,C,CopyPrefix),
  atom_concat(CopyPrefix,'_iterator_from_iterator',CopyName),
  CopyGoal=..[CopyName,I,Copy],call(CopyGoal),
  pip_expect_invalid(domain_call(C,'_decrement_iterator',[I])),
  pip_expect_invalid(domain_call(C,'_increment_iterator',[End])),
  pip_expect_invalid(domain_call(C,'_get_disjunct',[End,_])),
  pip_expect_invalid(domain_call(C,'_iterator_equals_iterator',[I,Foreign])),
  pip_expect_invalid(domain_call(C,'_drop_disjunct',[P,Foreign])),
  pip_expect_invalid(domain_call(C,'_drop_disjuncts',[P,End,I])),
  pip_expect_invalid(domain_call(C,'_drop_disjunct',[P,End])),
  domain_call(C,'_get_disjunct',[I,V]),
  domain_call(C,'_get_disjunct',[I,Again]),V==Again,
  domain_readonly_if_selected(C,Simple,Topology,P,V),
  domain_call(C,'_space_dimension',[P,1]),domain_call(C,'_size',[P,1]),
  domain_call(C,'_OK',[P]),
  domain_call(C,'_iterator_equals_iterator',[I,Copy]),
  % Aliased input must be read before invalidating the receiver's generation.
  domain_call(C,'_add_disjunct',[P,V]),domain_call(C,'_size',[P,2]),
  domain_bad_iterator(C,I),domain_bad_iterator(C,End),domain_bad_iterator(C,Copy),
  domain_bad_view(C,Q,V),domain_delete_iterators(C,[I,End,Copy]),
  domain_call(C,'_begin_iterator',[P,BeforeQuery]),
  domain_call(C,'_is_universe',[P]),
  domain_call(C,'_size',[P,1]),
  domain_bad_iterator(C,BeforeQuery),domain_delete_iterator(C,BeforeQuery),
  % Both sides of a swap invalidate, including mathematical no-ops.
  domain_call(C,'_begin_iterator',[P,PI]),
  domain_call(C,'_swap',[P,Q]),
  domain_bad_iterator(C,PI),domain_bad_iterator(C,Foreign),
  domain_delete_iterators(C,[PI,Foreign]),
  domain_call(C,'_begin_iterator',[Q,QI]),
  domain_call(C,'_get_disjunct',[QI,QV]),
  domain_call(C,'_add_disjunct',[P,QV]),
  domain_call(C,'_begin_iterator',[P,Drop]),
  DuplicateGoal=..[CopyName,Drop,Dup],call(DuplicateGoal),
  domain_call(C,'_get_disjunct',[Drop,Removed]),
  domain_call(C,'_drop_disjunct',[P,Drop]),
  domain_call(C,'_size',[P,1]),
  domain_call(C,'_begin_iterator',[P,Fresh]),
  domain_call(C,'_iterator_equals_iterator',[Drop,Fresh]),
  domain_bad_iterator(C,Dup),domain_bad_view(C,Q,Removed),
  domain_delete_iterators(C,[Dup,Fresh]),
  domain_call(C,'_drop_disjuncts',[P,Drop,Drop]),
  domain_bad_iterator(C,Drop),domain_delete_iterator(C,Drop),
  domain_call(C,'_begin_iterator',[P,Retained]),
  domain_call(C,'_get_disjunct',[Retained,Borrowed]),
  domain_delete(C,P),
  domain_bad_iterator(C,Retained),domain_bad_view(C,Q,Borrowed),
  domain_delete_iterator(C,Retained),
  pip_expect_invalid(domain_delete_iterator(C,Retained)),
  pip_expect_invalid(domain_call(C,'_space_dimension',[P,_])),
  domain_delete_iterator(C,QI),domain_delete(C,Q),
  domain_failed_outputs(C,3),
  domain_make(C,universe,Old),domain_call(C,'_begin_iterator',[Old,OldI]),
  domain_call(C,'_get_disjunct',[OldI,OldV]),
  ppl_finalize,ppl_initialize,
  domain_make(C,universe,New),Old\==New,
  domain_bad_iterator(C,OldI),domain_bad_view(C,New,OldV),
  pip_expect_invalid(domain_delete_iterator(C,OldI)),
  domain_delete(C,New).

domain_readonly_if_selected(C,Simple,Topology,P,V) :-
  domain_constructor(Topology,Name),
  (domain_predicate_available(Name,3) ->
    pip_expect_invalid(domain_call(Simple,'_add_space_dimensions_and_embed',[V,1])),
    pip_expect_invalid(domain_delete(Simple,V)),
    atom_concat(ppl_new_,Topology,Prefix),
    atom_concat(Prefix,'_from_',CopyBase),atom_concat(CopyBase,Topology,CopyName),
    G=..[CopyName,V,Owned],call(G),
    pip_expect_invalid(domain_call(Simple,'_swap',[V,Owned])),
    domain_call(Simple,'_add_space_dimensions_and_embed',[Owned,1]),
    domain_call(Simple,'_space_dimension',[Owned,2]),
    domain_call(Simple,'_space_dimension',[V,1]),domain_call(C,'_OK',[P]),
    domain_delete(Simple,Owned)
  ; true).
domain_failed_outputs(_,0) :- !.
domain_failed_outputs(C,N) :-
  domain_make(C,universe,P),
  domain_constructor(C,Name),G=..[Name,1,universe,P],\+call(G),
  domain_call(C,'_space_dimension',[P,1]),
  domain_call(C,'_begin_iterator',[P,I]),
  \+domain_call(C,'_begin_iterator',[P,not_an_iterator]),
  \+domain_call(C,'_get_disjunct',[I,not_a_view]),
  domain_delete_iterator(C,I),domain_delete(C,P),
  Next is N-1,domain_failed_outputs(C,Next).

% Multi-result constructors must release both outputs if either unification fails.
domain_partition_outputs :-
  domain_partition_if_selected('Polyhedron','_linear_partition',4,
    'C_Polyhedron','Polyhedron','Pointset_Powerset_NNC_Polyhedron'),
  domain_partition_if_selected('Polyhedron','_linear_partition',4,
    'NNC_Polyhedron','Polyhedron','Pointset_Powerset_NNC_Polyhedron'),
  domain_partition_if_selected('Grid','_approximate_partition',5,
    'Grid','Grid','Pointset_Powerset_Grid').
domain_partition_if_selected(Class, Suffix, Arity, Topology, Simple, Powerset) :-
  atom_concat(ppl_,Class,Prefix),atom_concat(Prefix,Suffix,Name),
  (domain_predicate_available(Name,Arity) ->
    domain_make(Topology,universe,P),domain_make(Topology,universe,Q),
    domain_partition_call(Name,Arity,P,Q,R,S),
    domain_call(Simple,'_space_dimension',[R,1]),
    domain_call(Powerset,'_space_dimension',[S,1]),
    \+domain_partition_call(Name,Arity,P,Q,not_a_domain,_),
    \+domain_partition_call(Name,Arity,P,Q,_,not_a_domain),
    domain_call(Simple,'_space_dimension',[R,1]),
    domain_delete(Simple,R),domain_delete(Powerset,S),
    domain_delete(Simple,P),domain_delete(Simple,Q)
  ; true).
domain_partition_call(Name,4,P,Q,R,S) :- G=..[Name,P,Q,R,S],call(G).
domain_partition_call(Name,5,P,Q,R,S) :- G=..[Name,P,Q,_,R,S],call(G).

% PPL-LLR-000212: PIP handles are checked independently of allocation tracking.
pip_handle_lifetimes :-
  catch(pip_handle_cases, Exception,
        throw(error(pip_handle_lifetime_failed, Exception))).

pip_handle_cases :-
  pip_handle_invalidators([clear, dimensions, parameters, constraint,
                          constraints, cutting, pivot, big_parameter,
                          rejected_parameter, self_swap, delete]),
  pip_handle_swap,
  pip_handle_queries_and_copies,
  pip_handle_kinds_and_terms,
  pip_handle_unification(300),
  pip_handle_reinitialization.

pip_expect_invalid(Goal) :-
  catch((call(Goal) -> Result=success ; Result=failure),
        Exception, Result=exception(Exception)),
  ( Result=exception(Error), functor(Error,ppl_invalid_argument,_) -> true
  ; throw(error(expected_pip_invalid_argument, Goal-Result)) ).

pip_handle_fixture(branching, Problem) :-
  make_vars(4,[X,Y,P,Q]),
  ppl_new_PIP_Problem(4,[2*X>=P+1,3*Y>=Q,X>=Y],[P,Q],Problem).
pip_handle_fixture(bottom, Problem) :-
  make_vars(4,[_,_,P,Q]),
  ppl_new_PIP_Problem(4,[0>=1],[P,Q],Problem).

pip_handle_nodes(Node,[Node|Children]) :-
  ( ppl_PIP_Tree_Node_is_decision(Node) ->
      ppl_PIP_Tree_Node_true_child(Node,True),
      ppl_PIP_Tree_Node_false_child(Node,False),
      pip_handle_nodes(True,Trues), pip_handle_nodes(False,Falses),
      append(Trues,Falses,Children)
  ; Children=[] ).

pip_handle_invalidators([]).
pip_handle_invalidators([Case|Cases]) :-
  pip_handle_invalidate_case(Case,branching),
  pip_handle_invalidate_case(Case,bottom),
  pip_handle_invalidators(Cases).
pip_handle_invalidate_case(Case,Kind) :-
  pip_handle_fixture(Kind,Problem),
  ppl_PIP_Problem_solution(Problem,Root),
  (Kind=branching -> ppl_PIP_Tree_Node_is_decision(Root)
  ; ppl_PIP_Tree_Node_is_bottom(Root)),
  pip_handle_nodes(Root,Nodes),
  pip_handle_mutate(Case,Problem),
  pip_handles_all_stale(Nodes),
  ( Case=delete ->
      pip_expect_invalid(ppl_PIP_Problem_space_dimension(Problem,_)),
      pip_expect_invalid(ppl_PIP_Problem_solution(Problem,_)),
      pip_expect_invalid(ppl_new_PIP_Problem_from_PIP_Problem(Problem,_)),
      pip_expect_invalid(ppl_delete_PIP_Problem(Problem))
  ; ppl_PIP_Problem_solution(Problem,Fresh),
    (ppl_PIP_Tree_Node_is_bottom(Fresh) -> true
    ; ppl_PIP_Tree_Node_OK(Fresh)),
    ppl_delete_PIP_Problem(Problem) ).

pip_handle_mutate(clear,P) :- ppl_PIP_Problem_clear(P).
pip_handle_mutate(dimensions,P) :- ppl_PIP_Problem_add_space_dimensions_and_embed(P,1,1).
pip_handle_mutate(parameters,P) :-
  make_vars(4,[_,_,A,_]), ppl_PIP_Problem_add_to_parameter_space_dimensions(P,[A]).
pip_handle_mutate(constraint,P) :-
  make_vars(1,[X]), ppl_PIP_Problem_add_constraint(P,X>=0).
pip_handle_mutate(constraints,P) :-
  make_vars(1,[X]), ppl_PIP_Problem_add_constraints(P,[X>=0]).
pip_handle_mutate(cutting,P) :- ppl_PIP_Problem_set_control_parameter(P,cutting_strategy_deepest).
pip_handle_mutate(pivot,P) :- ppl_PIP_Problem_set_control_parameter(P,pivot_row_strategy_max_column).
pip_handle_mutate(big_parameter,P) :-
  (catch(ppl_PIP_Problem_set_big_parameter_dimension(P,2),E,
         (functor(E,ppl_invalid_argument,_) -> true ; throw(E))) -> true ; fail).
pip_handle_mutate(rejected_parameter,P) :-
  make_vars(5,[_,_,_,_,X]),
  % The native operation rejects an out-of-space parameter, after the
  % registry has already invalidated the previous generation.
  pip_expect_invalid(ppl_PIP_Problem_add_to_parameter_space_dimensions(P,[X])).
pip_handle_mutate(self_swap,P) :- ppl_PIP_Problem_swap(P,P).
pip_handle_mutate(delete,P) :- ppl_delete_PIP_Problem(P).

pip_handles_all_stale([]).
pip_handles_all_stale([N|Ns]) :-
  make_vars(1,[X]),
  pip_expect_invalid(ppl_PIP_Tree_Node_is_bottom(N)),
  pip_expect_invalid(ppl_PIP_Tree_Node_is_solution(N)),
  pip_expect_invalid(ppl_PIP_Tree_Node_is_decision(N)),
  pip_expect_invalid(ppl_PIP_Tree_Node_OK(N)),
  pip_expect_invalid(ppl_PIP_Tree_Node_constraints(N,_)),
  pip_expect_invalid(ppl_PIP_Tree_Node_artificials(N,_)),
  pip_expect_invalid(ppl_PIP_Tree_Node_parametric_values(N,X,_)),
  pip_expect_invalid(ppl_PIP_Tree_Node_true_child(N,_)),
  pip_expect_invalid(ppl_PIP_Tree_Node_false_child(N,_)),
  pip_handles_all_stale(Ns).

pip_handle_swap :-
  pip_handle_fixture(branching,A), pip_handle_fixture(bottom,B),
  ppl_PIP_Problem_solution(A,AN), ppl_PIP_Problem_solution(B,BN),
  pip_handle_nodes(AN,As), pip_handle_nodes(BN,Bs),
  ppl_PIP_Problem_swap(A,B),
  pip_handles_all_stale(As), pip_handles_all_stale(Bs),
  ppl_PIP_Problem_solution(A,NewA), ppl_PIP_Problem_solution(B,NewB),
  ppl_PIP_Tree_Node_is_bottom(NewA), ppl_PIP_Tree_Node_is_decision(NewB),
  ppl_delete_PIP_Problem(A), ppl_delete_PIP_Problem(B).

pip_handle_queries_and_copies :-
  pip_handle_fixture(branching,P), ppl_PIP_Problem_solution(P,N),
  ppl_PIP_Problem_is_satisfiable(P), ppl_PIP_Problem_solve(P,optimized),
  ppl_PIP_Problem_solution(P,N1), N==N1,
  ppl_PIP_Problem_optimizing_solution(P,N2), N==N2,
  ppl_PIP_Problem_constraints(P,Rows),
  ppl_PIP_Problem_parameter_space_dimensions(P,Parameters),
  ppl_PIP_Problem_space_dimension(P,4),
  ppl_PIP_Problem_get_control_parameter(P,cutting_strategy,_),
  ppl_PIP_Problem_OK(P),
  pip_expect_invalid(ppl_PIP_Problem_add_space_dimensions_and_embed(P,-1,0)),
  pip_expect_invalid(ppl_PIP_Problem_add_constraints(P,malformed)),
  pip_expect_invalid(ppl_PIP_Problem_set_control_parameter(P,malformed)),
  ppl_PIP_Tree_Node_OK(N),
  ppl_PIP_Tree_Node_constraints(N,NodeRows),
  ppl_PIP_Tree_Node_true_child(N,Child),
  ppl_PIP_Tree_Node_true_child(N,ChildAgain), Child==ChildAgain,
  ppl_new_PIP_Problem_from_PIP_Problem(P,Copy), P\==Copy,
  ppl_PIP_Problem_solution(Copy,CopyNode),
  ppl_delete_PIP_Problem(P),
  pip_handles_all_stale([N,Child]), ppl_PIP_Tree_Node_OK(CopyNode),
  % Copied Prolog values remain usable after owner deletion.
  length(Rows,3), length(Parameters,2), pip_handle_list_like(NodeRows),
  ppl_delete_PIP_Problem(Copy).

% Avoid dependence on the optional is_list/1 predicate of each Prolog system.
pip_handle_list_like([]).
pip_handle_list_like([_|Tail]) :- pip_handle_list_like(Tail).

pip_handle_kinds_and_terms :-
  pip_handle_fixture(bottom,P), ppl_PIP_Problem_solution(P,Bottom),
  ppl_PIP_Tree_Node_is_bottom(Bottom),
  \+ ppl_PIP_Tree_Node_is_solution(Bottom),
  \+ ppl_PIP_Tree_Node_is_decision(Bottom),
  pip_expect_invalid(ppl_PIP_Tree_Node_constraints(Bottom,_)),
  pip_expect_invalid(ppl_PIP_Tree_Node_artificials(Bottom,_)),
  pip_expect_invalid(ppl_PIP_Tree_Node_OK(Bottom)),
  pip_expect_invalid(ppl_PIP_Tree_Node_true_child(Bottom,_)),
  pip_expect_invalid(ppl_PIP_Tree_Node_false_child(Bottom,_)),
  make_vars(1,[X]),
  pip_expect_invalid(ppl_PIP_Tree_Node_parametric_values(Bottom,X,_)),
  ppl_new_PIP_Problem(1,[X>=1],[],Q), ppl_PIP_Problem_solution(Q,Leaf),
  ppl_PIP_Tree_Node_is_solution(Leaf),
  pip_expect_invalid(ppl_PIP_Tree_Node_true_child(Leaf,_)),
  pip_expect_invalid(ppl_PIP_Tree_Node_false_child(Leaf,_)),
  pip_handle_fixture(branching,R), ppl_PIP_Problem_solution(R,Decision),
  pip_expect_invalid(ppl_PIP_Tree_Node_parametric_values(Decision,X,_)),
  pip_expect_invalid(ppl_PIP_Problem_space_dimension(Leaf,_)),
  pip_expect_invalid(ppl_PIP_Tree_Node_is_bottom(P)),
  catch(ppl_PIP_Tree_Node_is_bottom(0), BadHandleError, true),
  BadHandleError=ppl_invalid_argument(found(0),expected(handle),
                                     where('ppl_PIP_Tree_Node_is_bottom/1')),
  pip_expect_invalid(ppl_PIP_Tree_Node_is_bottom(ppl_pip_tree(0,1,1))),
  pip_expect_invalid(ppl_PIP_Problem_space_dimension(ppl_pip_problem(-1),_)),
  pip_expect_invalid(ppl_PIP_Problem_space_dimension(ppl_pip_problem(_),_)),
  pip_expect_invalid(ppl_PIP_Tree_Node_is_bottom(ppl_pip_tree(a,1,1))),
  pip_expect_invalid(ppl_PIP_Tree_Node_is_bottom(ppl_pip_tree(1,1))),
  pip_expect_invalid(ppl_PIP_Problem_space_dimension(ppl_pip_problem(1.0e30),_)),
  Leaf=ppl_pip_tree(Owner,Generation,Node),
  Unknown is Node+10000, WrongGeneration is Generation+1,
  pip_expect_invalid(ppl_PIP_Tree_Node_is_bottom(ppl_pip_tree(Owner,Generation,Unknown))),
  pip_expect_invalid(ppl_PIP_Tree_Node_is_bottom(ppl_pip_tree(Owner,WrongGeneration,Node))),
  pip_expect_invalid(ppl_PIP_Tree_Node_is_bottom(ppl_pip_tree(Owner,Generation,0))),
  ppl_delete_PIP_Problem(P), ppl_delete_PIP_Problem(Q), ppl_delete_PIP_Problem(R).

pip_handle_unification(0) :- !.
pip_handle_unification(N) :-
  ppl_new_PIP_Problem_from_space_dimension(0,P),
  \+ ppl_new_PIP_Problem_from_space_dimension(0,P),
  \+ ppl_new_PIP_Problem(0,[],[],P),
  \+ ppl_new_PIP_Problem_from_PIP_Problem(P,P),
  ppl_PIP_Problem_solution(P,Node),
  \+ ppl_PIP_Problem_solution(P,not_a_handle),
  ppl_PIP_Problem_solution(P,NodeAgain), Node==NodeAgain,
  ppl_PIP_Tree_Node_OK(Node), ppl_delete_PIP_Problem(P),
  Next is N-1, pip_handle_unification(Next).

pip_handle_reinitialization :-
  pip_handle_fixture(branching,P), ppl_PIP_Problem_solution(P,N),
  ppl_finalize, ppl_finalize, ppl_initialize, ppl_initialize,
  ppl_new_PIP_Problem_from_space_dimension(0,Q), P\==Q,
  pip_expect_invalid(ppl_PIP_Problem_space_dimension(P,_)),
  pip_handles_all_stale([N]),
  ppl_delete_PIP_Problem(Q).

% Multiple local artificials and inherited scope must use native coordinate
% order. Evaluate result values independently of any Polyhedron interface.
pip_artificial_order :-
  pip_artificial_order_case(solution, independent),
  pip_artificial_order_case(optimizing, independent),
  pip_artificial_order_case(solution, inherited),
  pip_artificial_order_case(optimizing, inherited).

pip_artificial_order_case(Getter, Case) :-
  make_vars(4, [X,Y,P,Q]),
  (Case == independent -> Rows = [2*X >= P+1,3*Y >= Q+1]
  ; Rows = [2*X >= P+1,3*Y >= Q,X >= Y]),
  clean_ppl_new_PIP_Problem(4, Rows, [P,Q], Problem),
  catch((pip_artificial_order_grid(Getter,Case,Problem,0,0) -> Outcome=ok
         ; Outcome=failed), Error, Outcome=error(Error)),
  ppl_delete_PIP_Problem(Problem),
  % Preserve the original exception as a diagnostic while deleting the owner.
  (Outcome == ok -> true
  ; Outcome=error(Exception) -> throw(error(pip_artificial_order_failed,Exception))
  ; fail).

pip_artificial_get(solution, Problem, Node) :- ppl_PIP_Problem_solution(Problem,Node).
pip_artificial_get(optimizing, Problem, Node) :- ppl_PIP_Problem_optimizing_solution(Problem,Node).

pip_artificial_order_grid(_,_,_,9,_) :- !.
pip_artificial_order_grid(Getter,Case,Problem,P,9) :- !,
  Next is P+1, pip_artificial_order_grid(Getter,Case,Problem,Next,0).
pip_artificial_order_grid(Getter,Case,Problem,P,Q) :-
  pip_artificial_get(Getter,Problem,Node),
  (Case == independent -> ppl_PIP_Tree_Node_artificials(Node,[_,_]) ; true),
  pip_interpret_tree(Node,[0,0,P,Q],X,Y),
  (Case == independent -> Expected_Y is (Q+3)//3, Expected_X is (P+2)//2
  ; Expected_Y is (Q+2)//3, Half is (P+2)//2,
    (Half >= Expected_Y -> Expected_X=Half ; Expected_X=Expected_Y)),
  X =:= Expected_X, Y =:= Expected_Y,
  Next is Q+1, pip_artificial_order_grid(Getter,Case,Problem,P,Next).

pip_interpret_tree(Node,Values,X,Y) :-
  \+ ppl_PIP_Tree_Node_is_bottom(Node),
  ppl_PIP_Tree_Node_artificials(Node,Artificials),
  pip_extend_artificials(Artificials,Values,Extended),
  ppl_PIP_Tree_Node_constraints(Node,Guards),
  (pip_guards(Guards,Extended) -> Admitted=yes ; Admitted=no),
  (ppl_PIP_Tree_Node_is_solution(Node) ->
    Admitted == yes,
    ppl_PIP_Tree_Node_parametric_values(Node,'$VAR'(0),EX),
    ppl_PIP_Tree_Node_parametric_values(Node,'$VAR'(1),EY),
    pip_affine_value(EX,Extended,X), pip_affine_value(EY,Extended,Y)
  ; (Admitted == yes -> ppl_PIP_Tree_Node_true_child(Node,Child)
     ; ppl_PIP_Tree_Node_false_child(Node,Child)),
    pip_interpret_tree(Child,Extended,X,Y)).

pip_extend_artificials([],Values,Values).
pip_extend_artificials([Numerator/Denominator|Rest],Values,Extended) :-
  Denominator > 0, pip_affine_value(Numerator,Values,N),
  Truncated is N//Denominator, Remainder is N-Truncated*Denominator,
  (Remainder < 0 -> Floor is Truncated-1 ; Floor=Truncated),
  append(Values,[Floor],Next), pip_extend_artificials(Rest,Next,Extended).

pip_affine_value(Expression,Values,Value) :-
  expression_coefficients(Expression,1,[],Coefficients),
  pip_affine_coefficients(Coefficients,Values,0,Value).
pip_affine_coefficients([],_,Value,Value).
pip_affine_coefficients([Index-Coefficient|Rest],Values,Acc,Value) :-
  (Index =:= -1 -> Term=Coefficient
  ; pip_value_at(Index,Values,Coordinate), Term is Coefficient*Coordinate),
  Next is Acc+Term, pip_affine_coefficients(Rest,Values,Next,Value).
pip_value_at(0,[Value|_],Value) :- !.
pip_value_at(Index,[_|Rest],Value) :-
  Next is Index-1, pip_value_at(Next,Rest,Value).

pip_guards([],_).
pip_guards([Guard|Rest],Values) :-
  pip_guard(Guard,Values), pip_guards(Rest,Values).
pip_guard(A >= B,Values) :-
  pip_affine_value(A,Values,X),pip_affine_value(B,Values,Y),X >= Y.
pip_guard(A =< B,Values) :-
  pip_affine_value(A,Values,X),pip_affine_value(B,Values,Y),X =< Y.
pip_guard(A = B,Values) :-
  pip_affine_value(A,Values,X),pip_affine_value(B,Values,Y),X =:= Y.

%%%%%%%%%%%%%%%% Tool to compare linear expressions %%%%%%%%%%%%%%%%%%%%%%%

% compare_lin_expressions/2 checks if 2 linear expressions
% are semantically the same.
%
% If we need to compare 2 linear expressions, then this is better
% than a syntactic check, since we want 1*C equal to C.

compare_lin_expressions(LE1, LE2) :-
  expression_coefficients(LE1, 1, [], Coefficients),
  expression_coefficients(LE2, 1, [], Coefficients).

% Normalize integer affine expressions without any domain interface.  Key -1
% denotes the constant; nonnegative keys denote variable dimensions.  Unlike
% comparing zero sets, this distinguishes A from 2*A and 1 from 2.
expression_coefficients(N, Scale, In, Out) :-
  integer(N), !,
  Value is Scale*N,
  add_expression_coefficient(-1, Value, In, Out).
expression_coefficients('$VAR'(Dimension), Scale, In, Out) :- !,
  add_expression_coefficient(Dimension, Scale, In, Out).
expression_coefficients(A+B, Scale, In, Out) :- !,
  expression_coefficients(A, Scale, In, Middle),
  expression_coefficients(B, Scale, Middle, Out).
expression_coefficients(A-B, Scale, In, Out) :- !,
  expression_coefficients(A, Scale, In, Middle),
  Negative is -Scale,
  expression_coefficients(B, Negative, Middle, Out).
expression_coefficients(-A, Scale, In, Out) :- !,
  Negative is -Scale,
  expression_coefficients(A, Negative, In, Out).
expression_coefficients(N*A, Scale, In, Out) :-
  integer(N), !,
  Product is Scale*N,
  expression_coefficients(A, Product, In, Out).
expression_coefficients(A*N, Scale, In, Out) :-
  integer(N),
  Product is Scale*N,
  expression_coefficients(A, Product, In, Out).

add_expression_coefficient(_, 0, Coefficients, Coefficients) :- !.
add_expression_coefficient(Key, Value, [], [Key-Value]).
add_expression_coefficient(Key, Value, [Key-Previous|Rest], Out) :- !,
  Sum is Value+Previous,
  (Sum =:= 0 -> Out = Rest ; Out = [Key-Sum|Rest]).
add_expression_coefficient(Key, Value, [Other-Previous|Rest], Out) :-
  (Key < Other ->
      Out = [Key-Value,Other-Previous|Rest]
  ;
      Out = [Other-Previous|Tail],
      add_expression_coefficient(Key, Value, Rest, Tail)
  ).

% Compare primitive constraint rows, ignoring order and duplicate insertions.
% These getter fixtures retain their input constraints; they do not require
% general geometric equivalence or redundancy elimination.
compare_constraint_systems(Left, Right) :-
  canonical_constraints(Left, L),
  canonical_constraints(Right, R),
  same_constraint_rows(L, R),
  same_constraint_rows(R, L).

canonical_constraints([], []).
canonical_constraints([Constraint|Constraints], [Row|Rows]) :-
  constraint_row(Constraint, Row),
  canonical_constraints(Constraints, Rows).

constraint_row(A >= B, geq-Coefficients) :- !,
  constraint_coefficients(A, B, Raw),
  primitive_coefficients(Raw, Coefficients).
constraint_row(A =< B, geq-Coefficients) :- !,
  constraint_coefficients(B, A, Raw),
  primitive_coefficients(Raw, Coefficients).
constraint_row(A = B, eq-Coefficients) :-
  constraint_coefficients(A, B, Raw),
  primitive_coefficients(Raw, Primitive),
  (Primitive = [_-First|_], First < 0 ->
      divide_coefficients(Primitive, -1, Coefficients)
  ;
      Coefficients = Primitive
  ).

constraint_coefficients(A, B, Coefficients) :-
  expression_coefficients(A, 1, [], First),
  expression_coefficients(B, -1, First, Coefficients).

primitive_coefficients([], []).
primitive_coefficients([Key-Value|Rest], Primitive) :-
  coefficient_gcd([Key-Value|Rest], 0, Divisor),
  divide_coefficients([Key-Value|Rest], Divisor, Primitive).

coefficient_gcd([], GCD, GCD).
coefficient_gcd([_-Value|Rest], Previous, GCD) :-
  Absolute is abs(Value),
  integer_gcd(Previous, Absolute, Next),
  coefficient_gcd(Rest, Next, GCD).
integer_gcd(A, 0, A) :- !.
integer_gcd(A, B, GCD) :-
  Remainder is A mod B,
  integer_gcd(B, Remainder, GCD).

divide_coefficients([], _, []).
divide_coefficients([Key-Value|Rest], Divisor, [Key-Quotient|Tail]) :-
  Quotient is Value // Divisor,
  divide_coefficients(Rest, Divisor, Tail).

same_constraint_rows([], _).
same_constraint_rows([Row|Rows], Other) :-
  member(Row, Other),
  same_constraint_rows(Rows, Other).

compare_points(Left, Right) :-
  point_coordinates(Left, LE1, D1),
  point_coordinates(Right, LE2, D2),
  expression_coefficients(LE1, D2, [], Coefficients),
  expression_coefficients(LE2, D1, [], Coefficients).
point_coordinates(point(LE), LE, 1).
point_coordinates(point(LE, Divisor), LE, Divisor).

% PPL_BEGIN_POLYHEDRON
%%%%%%%%%%%%%%% Check C++ <--> Prolog numbers %%%%%%%%%%%%%%%%%%%%%%%

/*
 This test checks the transfer of large numbers between Prolog and C++.
 We test all numbers (BigNum) which are +/- (2^E +/- A) where E is one of
 the numbers in the list defined by large_integers_exponents/1 and
 A is one of the numbers in the list defined by large_integers_additions/1.

 Thus we pass a BigNum from the Prolog to C++ and construct a polyhedron
 P (space dimension = 1) consisting of a single point A = BigNum.
 We also get the constraint defining P and then construct a second
 polyhedron P1 from this constraint; P is then compared with P1.
 To keep transfer errors from cancelling each other out, independently
 reconstruct BigNum from zero with binary affine steps and check the literal
 exported point as well. The asymmetric integer minimum uses a generator
 round trip, since its equality would require an out-of-range positive
 constant. Inputs outside the coefficient range must be rejected individually.

 To see exactly which numbers are tested, first make the test "extra noisy"
 using make_extra_noisy/0; i.e., type:
 make_extra_noisy, large_integers.
*/

large_integers_exponents([0, 7, 8, 15, 16, 27, 28, 29, 30, 31, 32, 63, 64]).

large_integers_additions([-3, -2, -1, 0, 1, 2, 3]).

large_integers :-
  large_integers_exponents(Exps),
  large_integers_additions(Adds),
  out(large_int, init),
  large_integers_powers(Exps, Adds),
  (pl_check_prolog_flag(bounded, true) ->
     out(sys_large_int, init),
     large_integers_sys_prolog_cpp(Adds)
   ; true).

prolog_integer_sum(A, B, Sum) :-
  (pl_check_prolog_flag(bounded, true) ->
     (B >= 0 -> pl_check_prolog_flag(max_integer, Max), A =< Max - B
      ; pl_check_prolog_flag(min_integer, Min), A >= Min - B)
   ; true),
  Sum is A + B.

prolog_integer_negation(N, Negated) :-
  (pl_check_prolog_flag(bounded, true) ->
     pl_check_prolog_flag(max_integer, Max), N >= -Max
   ; true),
  Negated is -N.

% A failed endpoint query means that endpoint exceeds the Prolog range.
% Every integer that this runtime can supply then satisfies that bound.
coefficient_contains_integer(N) :-
  (ppl_Coefficient_is_bounded ->
     (ppl_Coefficient_min(Min) -> N >= Min ; true),
     (ppl_Coefficient_max(Max) -> N =< Max ; true)
   ; true).

large_integers_powers([], _).
large_integers_powers([Exp|Exps], Adds) :-
  (prolog_integer_power(Exp, Power) ->
     large_integers_offsets(Adds, Power)
   ; true),
  large_integers_powers(Exps, Adds).

large_integers_offsets([], _).
large_integers_offsets([Add|Adds], Power) :-
  (prolog_integer_sum(Power, Add, N) ->
     large_integers_case(N),
     (prolog_integer_negation(N, Negative) -> large_integers_case(Negative)
      ; true)
   ; true),
  large_integers_offsets(Adds, Power).

large_integers_case(N) :-
  out(integer, N),
  make_vars(1, [A]),
  (coefficient_contains_integer(N) ->
     (prolog_integer_negation(N, Negative),
      coefficient_contains_integer(Negative) ->
        large_integers_roundtrip(N, A)
      ; % The asymmetric minimum has a representable generator, but its
        % equality needs an unrepresentable positive constant.
        clean_ppl_new_Polyhedron_from_generators(c, [point(N*A)], P),
        ppl_Polyhedron_get_generators(P, [Actual]),
        compare_points(Actual, point(N*A)),
        !, ppl_delete_Polyhedron(P))
   ; coefficient_range_rejection(
       clean_ppl_new_Polyhedron_from_generators(c, [point(N*A)], _))).

large_integers_roundtrip(N, A) :-
  clean_ppl_new_Polyhedron_from_constraints(c, [A = N], P),
  ppl_Polyhedron_get_constraints(P, CS),
  clean_ppl_new_Polyhedron_from_constraints(c, CS, P1),
  ppl_Polyhedron_equals_Polyhedron(P, P1),
  clean_ppl_new_Polyhedron_from_generators(c, [point(0*A)], P2),
  large_integers_affine_bits(N, P2, A),
  ppl_Polyhedron_equals_Polyhedron(P, P2),
  ppl_Polyhedron_get_generators(P, [Actual]),
  compare_points(Actual, point(N*A)),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2).

% Independent binary reconstruction never leaves the interval between zero
% and N. In particular, constructing 127 must not first construct 128.
large_integers_affine_bits(0, _, _) :- !.
large_integers_affine_bits(N, P, A) :-
  Half is N // 2,
  Bit is N - 2 * Half,
  large_integers_affine_bits(Half, P, A),
  ppl_Polyhedron_affine_image(P, A, 2*A + Bit, 1).

large_integers_sys_prolog_cpp([]).
large_integers_sys_prolog_cpp([Add|Adds]) :-
  pl_check_prolog_flag(max_integer, Max),
  pl_check_prolog_flag(min_integer, Min),
  Positive is (Max - 3) + Add,
  Negative is (Min + 3) - Add,
  large_integers_case(Positive),
  large_integers_case(Negative),
  large_integers_sys_prolog_cpp(Adds).

% PPL_END_POLYHEDRON

%%%%%%%%%%%%%%%%% Exceptions %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% exceptions/0 tests both Prolog and C++ exceptions using:
%
% exception_prolog(+N, +V)
% exception_sys_prolog(+N, +V)
% exception_cplusplus(+N, +V)
%
% N is the number of the test while V is a list of 3 PPL variables
%
% In exceptions/0, the calls to these predicates should fail
% so that all the tests are tried on backtracking.
% When all the tests have been tried,
% (and, for the Prolog interface, providing the correct
% exception message),
% the call to exceptions/0 succeeds.
% If one of the tests succeeds or a Prolog interface exception
% has a wrong exception message, then exceptions/0 will fail.

exceptions :-
   dimension_range_boundaries,
% PPL_BEGIN_POLYHEDRON
   pl_check_prolog_flag(bounded, Y),
   make_vars(3, V),
   exception_prolog(V),
   (Y == true -> exception_sys_prolog(V) ; true),
   exception_cplusplus(V),
% PPL_END_POLYHEDRON
% PPL_NO_POLYHEDRON:   exception_prolog(3, []),
% PPL_NO_POLYHEDRON:   exception_prolog(13, []),
% PPL_NO_POLYHEDRON:   exception_prolog(14, []),
   !.
% @verifies PPL-SPEC-001669
% The feasibility interface validates the ambient dimension before building
% a model. It exercises the same variable parser without allocating a huge
% expression. Test both companion indices from the old diagnostic. The
% large index becomes the valid index 3 if incorrectly narrowed to 32 bits.
dimension_range_boundaries :-
  (prolog_integer_power(35, Power) -> Large is Power + 3 ; Large = 4),
  must_catch(ppl_is_mixed_integer_satisfiable(4, [],
               ['$VAR'(Large),'$VAR'(3)]), ppl_invalid_argument),
  must_catch(ppl_is_mixed_integer_satisfiable(4, [],
               ['$VAR'(Large),'$VAR'(0)]), ppl_invalid_argument),
  ppl_is_mixed_integer_satisfiable(4, [], ['$VAR'(3),'$VAR'(0)]).

% PPL_BEGIN_POLYHEDRON
% Indices larger than every native unsigned type are rejected before an
% expression is allocated. Bounded Prologs exercise their own range above.
oversized_generator_identifiers :-
  (pl_check_prolog_flag(bounded, false), \+ test_coefficient_kind(native) ->
     Huge is 1 << 128,
     (coefficient_contains_integer(Huge) -> Expected = ppl_invalid_argument
      ; Expected = ppl_overflow_error),
     must_catch(ppl_new_C_Polyhedron_from_generators(
                  [point('$VAR'(Huge)),point('$VAR'(3))], _), Expected),
     must_catch(ppl_new_C_Polyhedron_from_generators(
                  [point('$VAR'(Huge)),point('$VAR'(0))], _), Expected)
   ; true).

% PPL_END_POLYHEDRON

% exception_prolog(+N, +V) checks exceptions thrown by the Prolog interface.
% It does not check those that are dependent on a specific Prolog system.

% PPL_BEGIN_POLYHEDRON
exception_prolog(V) :-
   exception_prolog1(14, V).

exception_prolog1(0, _) :- !.
exception_prolog1(N, V) :-
   exception_prolog(N, V),
   N1 is N - 1,
   exception_prolog1(N1, V).

exception_prolog(1, _) :-
  oversized_generator_identifiers.

%% TEST: not_unsigned_integer
exception_prolog(2, _) :-
  must_catch(ppl_new_C_Polyhedron_from_space_dimension(n, universe, _),
             ppl_invalid_argument),
  must_catch(ppl_new_C_Polyhedron_from_space_dimension(-1, universe,  _),
             ppl_invalid_argument),
  must_catch(ppl_new_C_Polyhedron_from_generators([point('$VAR'(n))], _),
             ppl_invalid_argument),
  must_catch(ppl_new_C_Polyhedron_from_generators([point('$VAR'(-1))], _),
             ppl_invalid_argument).

% PPL_END_POLYHEDRON

%% TEST: timeout_arguments
exception_prolog(3, _) :-
  must_catch(ppl_set_timeout(-1), ppl_invalid_argument),
  catch((ppl_set_timeout(100), Supported = true),
        ppl_logic_error(_), Supported = false),
  ppl_reset_timeout,
  (Supported == true ->
    must_catch(ppl_set_timeout(0), cpp_error),
    ppl_reset_timeout,
    ((pl_check_prolog_flag(bounded, false),
      \+ ppl_Coefficient_is_bounded) ->
      timeout_range_boundaries
    ;
      true
    ),
    ppl_set_timeout(100),
    ppl_reset_timeout
  ;
    true
  ).

% PPL_BEGIN_POLYHEDRON
%% TEST: not_unsigned_integer
exception_prolog(4, _) :-
  clean_ppl_new_Polyhedron_from_space_dimension(c, 3, universe, P),
  clean_ppl_new_Polyhedron_from_space_dimension(c, 3, universe, Q),
  must_catch(ppl_Polyhedron_BHRZ03_widening_assign_with_tokens(
             Q, P, -1, _), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_limited_BHRZ03_extrapolation_assign_with_tokens(
             Q, P, [], -1, _), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign_with_tokens(
             Q, P, [], -1, _), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_H79_widening_assign_with_tokens(
             Q, P, -1, _), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_limited_H79_extrapolation_assign_with_tokens(
             Q, P, [], -1, _), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_bounded_H79_extrapolation_assign_with_tokens(
             Q, P, [], -1, _), ppl_invalid_argument),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Q).

%% TEST: non_linear
exception_prolog(5, [A,B,C]) :-
  must_catch(ppl_new_C_Polyhedron_from_generators([point(B + A*C)], _),
             ppl_invalid_argument),
  must_catch(ppl_new_C_Polyhedron_from_generators(
                     [point(C), ray(B + C, 1)], _), ppl_invalid_argument),
  must_catch(ppl_new_C_Polyhedron_from_generators(
                     [point], _), ppl_invalid_argument),
  must_catch(ppl_new_C_Polyhedron_from_generators(
                     [point(_D)], _), ppl_invalid_argument),
  must_catch(ppl_new_C_Polyhedron_from_constraints(
                     [_E >= 3], _), ppl_invalid_argument),
  must_catch(ppl_new_C_Polyhedron_from_constraints(
                     [A*B = 0], _), ppl_invalid_argument),
  must_catch(ppl_new_C_Polyhedron_from_constraints(
                     [A], _), ppl_invalid_argument).

%% TEST: not_a_variable
exception_prolog(6, [A,_,_]) :-
  clean_ppl_new_Polyhedron_from_space_dimension(c, 3, universe, P),
  must_catch(ppl_Polyhedron_remove_space_dimensions(P, [A,1]),
             ppl_invalid_argument),
  !,
  ppl_delete_Polyhedron(P).

%% TEST: not_an_integer
exception_prolog(7, [A,B,_]) :-
  clean_ppl_new_Polyhedron_from_generators(c,
               [point(A + B), ray(A), ray(B)], P),
  must_catch(ppl_Polyhedron_affine_image(P, A, A + B + 1, i),
             ppl_invalid_argument),
  !,
  ppl_delete_Polyhedron(P).

%% TEST: not_a_polyhedron_handle
exception_prolog(8, _) :-
  must_catch(ppl_Polyhedron_space_dimension(_, _N), ppl_invalid_argument).

%% TEST: not_a_complexity_class
exception_prolog(9, [A, _, _]) :-
   clean_ppl_new_Polyhedron_from_generators(c,
               [point(A)], P),
   must_catch(
     clean_ppl_new_Polyhedron_from_Polyhedron_with_complexity(a, c, P,
                                                              c, _P_copy),
              ppl_invalid_argument),
   !,
   ppl_delete_Polyhedron(P).

%% TEST: not_universe_or_empty
exception_prolog(10, _) :-
  must_catch(ppl_new_C_Polyhedron_from_space_dimension(3, xxx, _),
             ppl_invalid_argument).

%% TEST: not_relation
exception_prolog(11, [A, B, _]) :-
  clean_ppl_new_Polyhedron_from_generators(c,
               [point(A)], P),
  must_catch(ppl_Polyhedron_generalized_affine_image(P, A, x, A + 1, 1),
             ppl_invalid_argument),
  must_catch(
     ppl_Polyhedron_generalized_affine_image_lhs_rhs(P, B - 1, x, A + 1),
             ppl_invalid_argument),
  must_catch(
     ppl_Polyhedron_generalized_affine_image_lhs_rhs(P, B - 1, x + y, A + 1),
             ppl_invalid_argument),
   !,
   ppl_delete_Polyhedron(P).

%% TEST: not_a_nil_terminated_list
exception_prolog(12, [A, B, C]) :-
  must_catch(ppl_new_C_Polyhedron_from_generators(
     [point(A + B + C, 1) | not_a_list], _), ppl_invalid_argument),
  must_catch(ppl_new_C_Polyhedron_from_constraints(
     [A = 0, B >= C | not_a_list], _), ppl_invalid_argument),
  clean_ppl_new_Polyhedron_from_space_dimension(nnc, 3, universe, P),
  must_catch(ppl_Polyhedron_add_constraints(P, _), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_add_constraints(P, not_a_list),
             ppl_invalid_argument),
  must_catch(ppl_Polyhedron_add_generators(P, not_a_list),
             ppl_invalid_argument),
  must_catch(ppl_Polyhedron_add_generators(P, _), ppl_invalid_argument),
  clean_ppl_new_Polyhedron_from_space_dimension(c, 3, empty, Q),
  must_catch(ppl_Polyhedron_map_space_dimensions(Q, not_a_list),
             ppl_invalid_argument),
  must_catch(ppl_Polyhedron_fold_space_dimensions(Q, not_a_list, B),
             ppl_invalid_argument),
  must_catch(ppl_Polyhedron_remove_space_dimensions(Q, not_a_list),
             ppl_invalid_argument),
  must_catch(ppl_Polyhedron_limited_H79_extrapolation_assign(
             Q, P, not_a_list), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_limited_H79_extrapolation_assign_with_tokens(
             Q, P, not_a_list, 1, _), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_bounded_H79_extrapolation_assign(
             Q, P, not_a_list), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_bounded_H79_extrapolation_assign_with_tokens(
             Q, P, not_a_list, 1, _), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_limited_BHRZ03_extrapolation_assign(
             Q, P, not_a_list), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_limited_BHRZ03_extrapolation_assign_with_tokens(
             Q, P, not_a_list, 1, _), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign(
             Q, P, not_a_list), ppl_invalid_argument),
  must_catch(ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign_with_tokens(
             Q, P, not_a_list, 1, _), ppl_invalid_argument),
  !,
  ppl_delete_Polyhedron(P),
  ppl_delete_Polyhedron(Q).

% PPL_END_POLYHEDRON

%% TEST: not_an_mip_problem_handle
exception_prolog(13, _) :-
  must_catch(ppl_MIP_Problem_space_dimension(_, _N), ppl_invalid_argument),
  must_catch(ppl_MIP_Problem_constraints(p, []), ppl_invalid_argument).

%% TEST: not_an_pip_problem_handle
exception_prolog(14, _) :-
  must_catch(ppl_PIP_Problem_space_dimension(_, _N), ppl_invalid_argument),
  must_catch(ppl_PIP_Problem_constraints(p, []), ppl_invalid_argument).

timeout_range_boundaries :-
  Huge is 1 << 128,
  catch(ppl_set_timeout(Huge),
        ppl_invalid_argument(found(Huge),
                             expected(unsigned_integer_less_or_equal(Candidate)),
                             where('ppl_set_timeout/1')),
        Caught = true),
  ppl_reset_timeout,
  Caught == true,
  integer(Candidate), Candidate > 0, Candidate < Huge,
  catch((ppl_set_timeout(Candidate), Maximum = Candidate),
        ppl_invalid_argument(found(Candidate),
                             expected(unsigned_integer_less_or_equal(Bound)),
                             where('ppl_set_timeout/1')),
        (integer(Bound), Bound > 0, Bound < Candidate, Maximum = Bound)),
  ppl_reset_timeout,
  ppl_set_timeout(Maximum),
  Above is Maximum + 1,
  catch(ppl_set_timeout(Above),
        ppl_invalid_argument(found(Above),
                             expected(unsigned_integer_less_or_equal(Maximum)),
                             where('ppl_set_timeout/1')),
        Rejected = true),
  Rejected == true,
  ppl_reset_timeout,
  ppl_set_timeout(Maximum),
  ppl_reset_timeout.

% PPL_BEGIN_POLYHEDRON
% exception_sys_prolog(+N, +V) checks exceptions thrown by Prolog interfaces
% that are dependent on a specific Prolog system.
% These are only checked if current_prolog_flag(bounded, true) holds.

exception_sys_prolog(V) :-
   exception_sys_prolog1(4, V).

exception_sys_prolog1(0, _) :- !.
exception_sys_prolog1(N, V) :-
   exception_sys_prolog(N, V),
   N1 is N - 1,
   exception_sys_prolog1(N1, V).

% The doubled coordinate is outside the Prolog range. Distinguish an
% unrepresentable input, an unrepresentable C++ result, and output conversion.
exception_sys_prolog(1, [A,B,_]) :-
  pl_check_prolog_flag(max_integer, Max),
  doubled_integer_export(Max, A, B).

exception_sys_prolog(2, [A,B,_]) :-
  pl_check_prolog_flag(min_integer, Min),
  N is Min + 1,
  doubled_integer_export(N, A, B).

exception_sys_prolog(3, [A,_,_]) :-
  pl_check_prolog_flag(max_integer, Max),
  shifted_integer_export(Max, 1, A).

% In XSB's symmetric integer range, Min-1 can fit C++ long and still require
% a representation exception. This must not abort coefficient export.
exception_sys_prolog(4, [A,_,_]) :-
  pl_check_prolog_flag(min_integer, Min),
  shifted_integer_export(Min, -1, A).

doubled_integer_export(N, A, B) :-
  (coefficient_contains_integer(N),
   prolog_integer_negation(N, Negative), coefficient_contains_integer(Negative) ->
     clean_ppl_new_Polyhedron_from_constraints(c, [2*A-B = 0,A = N], P),
     % The half-range fits even when the full negative endpoint cannot be
     % exported to a symmetric runtime such as XSB.
     (ppl_Coefficient_is_bounded, ppl_Coefficient_bits(Bits),
      Exponent is Bits - 2, prolog_integer_power(Exponent, Half),
      (N >= Half ; N < -Half) ->
        Expected = ppl_overflow_error
      ; Expected = ppl_sys_prolog_error),
     (Expected == ppl_overflow_error ->
        coefficient_range_rejection(ppl_Polyhedron_get_generators(P, _))
      ; must_catch(ppl_Polyhedron_get_generators(P, _), Expected)),
     !, ppl_delete_Polyhedron(P)
   ; coefficient_range_rejection(clean_ppl_new_Polyhedron_from_constraints(c,
                           [2*A-B = 0,A = N], _))).

shifted_integer_export(N, Shift, A) :-
  (coefficient_contains_integer(N) ->
     clean_ppl_new_Polyhedron_from_generators(c, [point(N*A)], P),
     (ppl_Coefficient_is_bounded,
      ((Shift == 1, ppl_Coefficient_max(Max), N == Max)
       ; (Shift == -1, ppl_Coefficient_min(Min), N == Min)) ->
        coefficient_range_rejection(
          ppl_Polyhedron_affine_image(P, A, A + Shift, 1))
      ; ppl_Polyhedron_affine_image(P, A, A + Shift, 1),
        must_catch(ppl_Polyhedron_get_generators(P, _), ppl_sys_prolog_error)),
     !, ppl_delete_Polyhedron(P)
   ; coefficient_range_rejection(
       clean_ppl_new_Polyhedron_from_generators(c, [point(N*A)], _))).

% exception_cplusplus(+N, +V) checks exceptions thrown by the C++
% interface for the PPL.

exception_cplusplus(V) :-
   exception_cplusplus1(10, V).

exception_cplusplus1(0, _) :- !.
exception_cplusplus1(N, V) :-
   exception_cplusplus(N, V),
   N1 is N - 1,
   exception_cplusplus1(N1, V).

exception_cplusplus(1, [A, B, C]) :-
  must_catch(ppl_new_C_Polyhedron_from_generators([point(A + B + C, 0)], _),
             cpp_error).

exception_cplusplus(2, [A, B, _]) :-
  clean_ppl_new_Polyhedron_from_generators(c,
               [point(A + B), ray(A), ray(B)], P),
  must_catch(ppl_Polyhedron_affine_image(P, A, A + B + 1, 0),
             cpp_error),
  !,
  ppl_delete_Polyhedron(P).

exception_cplusplus(3, [A, B, _]) :-
  clean_ppl_new_Polyhedron_from_space_dimension(c, 0, universe, P1),
  clean_ppl_new_Polyhedron_from_generators(c,
               [point(A + B)], P2),
  must_catch(ppl_Polyhedron_poly_hull_assign(P1, P2),
             cpp_error),
  !,
  ppl_delete_Polyhedron(P1),
  ppl_delete_Polyhedron(P2).

exception_cplusplus(4, [A, B, C]) :-
   must_catch(ppl_new_C_Polyhedron_from_generators([line(A + B + C)], _),
             cpp_error).

exception_cplusplus(5, [A,B,C]) :-
  clean_ppl_new_Polyhedron_from_generators(c, [point(B + 2*C)], P),
  ppl_Polyhedron_remove_space_dimensions(P, [C]),
  must_catch(ppl_Polyhedron_remove_space_dimensions(P, [A, C]),
             cpp_error),
  !,
  ppl_delete_Polyhedron(P).

exception_cplusplus(6, [A, B, _]) :-
  clean_ppl_new_Polyhedron_from_constraints(c,
               [A >= 1], P),
  must_catch(ppl_Polyhedron_affine_image(P, B, A + 1, 1),
             cpp_error),
  !,
  ppl_delete_Polyhedron(P).

exception_cplusplus(7, [A, B, C]) :-
  clean_ppl_new_Polyhedron_from_constraints(c,
               [A >= 1, B>= 1], P),
  must_catch(ppl_Polyhedron_affine_image(P, B, A + C + 1, 1),
             cpp_error),
  !,
  ppl_delete_Polyhedron(P).

exception_cplusplus(8, [A, B, _]) :-
  clean_ppl_new_Polyhedron_from_constraints(c,
               [A >= B], P),
  must_catch(ppl_Polyhedron_affine_preimage(P, A, A + B + 1, 0),
             cpp_error),
  !,
  ppl_delete_Polyhedron(P).

exception_cplusplus(9, [A, B, C]) :-
  clean_ppl_new_Polyhedron_from_generators(c,
               [point(0), ray(A + B), ray(A)], P),
  must_catch(ppl_Polyhedron_affine_preimage(P, C, A + 1, 1),
             cpp_error),
  !,
  ppl_delete_Polyhedron(P).


exception_cplusplus(10, [A, B, C]) :-
  clean_ppl_new_Polyhedron_from_generators(c,
               [point(0), point(A), line(A + B)], P),
  must_catch(ppl_Polyhedron_affine_preimage(P, B, A + C, 1),
             cpp_error),
  !,
  ppl_delete_Polyhedron(P).

% PPL_END_POLYHEDRON

% must_catch(+Call, +Expected) checks the precise exception category.
% If expected exception is caught, it succeeds and fails if not.

must_catch(Call, cpp_error) :-
    !,
    catch( Call, Message, format_exception_message( cpp_error(Message) ) ),
    ( ( \+ var(Message),
          functor(Message, ppl_invalid_argument, _) ) ->
        true
    ;
        fail
    ).
must_catch(Call, ppl_sys_prolog_error) :-
    !,
    catch( Call, Message, format_exception_message(Message) ),
    ( ( \+ var(Message),
          (Message =.. [ppl_representation_error|_] )) ->
        true
    ;
        fail
    ).
must_catch(Call, Expected) :-
    catch(Call, Message, format_exception_message(Message)),
    nonvar(Message),
    functor(Message, Expected, _).

% Unchecked native coefficients require representable inputs and results.
% Only checked profiles can exercise a deliberate coefficient range error.
coefficient_range_rejection(Call) :-
  (test_coefficient_kind(native) -> true
   ; must_catch(Call, ppl_overflow_error)).

% Exercise the assertion machinery with injected outcomes. An overflow must
% never satisfy an invalid-argument or representation-error expectation.
exception_check_controls :-
  Invalid = ppl_invalid_argument(found(-1), expected(unsigned_integer),
                                 where(exception_check_controls)),
  Representation = ppl_representation_error(1, where(exception_check_controls)),
  Overflow = ppl_overflow_error('Positive overflow.'),
  must_catch(throw(Invalid), ppl_invalid_argument),
  must_catch(throw(Invalid), cpp_error),
  must_catch(throw(ppl_invalid_argument('invalid native argument')),
             ppl_invalid_argument),
  must_catch(throw(Representation), ppl_sys_prolog_error),
  must_catch(throw(Overflow), ppl_overflow_error),
  \+ must_catch(throw(Overflow), ppl_invalid_argument),
  \+ must_catch(throw(Overflow), cpp_error),
  \+ must_catch(throw(Overflow), ppl_sys_prolog_error),
  \+ must_catch(throw(Invalid), ppl_representation_error),
  \+ must_catch(true, ppl_invalid_argument),
  \+ must_catch(fail, ppl_invalid_argument).

%%%%%%%%%%%% predicate for making list of ppl variables %%%%%%

% make_var_list(+I,+Dimension,?Variable_List)
% constructs a list of variables with indices from I to Dimension - 1.
% It is assumed that I =< Dimension.

make_vars(Dim, Var_List):-
  make_var_list(0, Dim, Var_List).
make_var_list(Dim,Dim,[]):- !.
make_var_list(I,Dim,['$VAR'(I)|Var_List]):-
  I1 is I + 1,
  make_var_list(I1,Dim,Var_List).

%%%%%%%%%%%% predicate for safely deleting polyhedra on failure %

% PPL_BEGIN_POLYHEDRON
cleanup_ppl_Polyhedron(_).
cleanup_ppl_Polyhedron(P) :-
  out(cs, P),
  out(gs, P),
  ppl_delete_Polyhedron(P), fail.

cleanup_ppl_Polyhedra([]).
cleanup_ppl_Polyhedra([_|_]).
cleanup_ppl_Polyhedra([P|Ps]) :-
  delete_all_ppl_Polyhedra([P|Ps]).

delete_all_ppl_Polyhedra([]).
delete_all_ppl_Polyhedra([P|Ps]) :-
  ppl_delete_Polyhedron(P),
  delete_all_ppl_Polyhedra(Ps).

% PPL_END_POLYHEDRON

cleanup_ppl_MIP_Problem(_).
cleanup_ppl_MIP_Problem(MIP) :-
  out(mip, MIP),
  ppl_delete_MIP_Problem(MIP), fail.

cleanup_ppl_PIP_Problem(_).
cleanup_ppl_PIP_Problem(PIP) :-
  out(pip, PIP),
  ppl_delete_PIP_Problem(PIP), fail.

% PPL_BEGIN_POLYHEDRON
out(cs, P):-
  ((noisy(N), N < 2) -> true ;
    ppl_Polyhedron_get_constraints(P, CS),
    nl, write(CS), nl
  ).

out(gs, P):-
  ((noisy(N), N < 2) -> true ;
    ppl_Polyhedron_get_generators(P, GS),
    nl, write(GS), nl
  ).

% PPL_END_POLYHEDRON

out(mip, MIP):-
  ((noisy(N), N < 2) -> true ;
    ppl_MIP_Problem_constraints(MIP, CS),
    ppl_MIP_Problem_objective_function(MIP, Obj),
    ppl_MIP_Problem_optimization_mode(MIP, Opt),
    ppl_MIP_Problem_get_control_parameter(MIP, pricing, Cp_value),
    nl,
    write(' constraint system is: '), write(CS), nl,
    write(' objective function is: '), write(Obj), nl,
    write(' optimization mode is: '), write(Opt),
    write(' control_parameter_value is: '), write(Cp_value),
    nl
  ).

out(pip, PIP):-
  ((noisy(N), N < 2) -> true ;
    ppl_PIP_Problem_constraints(PIP, CS),
    ppl_PIP_Problem_parameter_space_dimensions(PIP, Dims),
    ppl_PIP_Problem_get_control_parameter(PIP, cutting_strategy, Cp_value),
    nl,
    write(' constraint system is: '), write(CS), nl,
    write(' parameter space dimensions are: '), write(Dims), nl,
    write(' control_parameter_value is: '), write(Cp_value),
    nl
  ).

out(sys_large_int, init):-
  !,
  prolog_system(System),
  ((noisy(N), N < 2) -> true ;
    nl, write_all([' At the Prolog/C++ interface, for', System, 'Prolog', nl,
       ' the extra numbers tested are: ']),
    nl
  ).

out(integer, Num):-
  ((noisy(N), N < 2) -> true ;
      write_all([Num, ',  '])
  ).

out(large_int, init):-
  !,
  ((noisy(N), N < 2) -> true ;
    nl, write(' At the Prolog/C++ interface, the numbers tested are: '),
    nl
  ).

%%% predicates for ensuring new polyhedra are always deleted on failure %

% PPL_BEGIN_POLYHEDRON
clean_ppl_new_Polyhedron_from_space_dimension(T, D, Universe_or_Empty, P) :-
  (T = c ->
    ppl_new_C_Polyhedron_from_space_dimension(D, Universe_or_Empty, P)
  ;
    ppl_new_NNC_Polyhedron_from_space_dimension(D, Universe_or_Empty, P)
  ),
  cleanup_ppl_Polyhedron(P).

clean_ppl_new_Polyhedron_from_constraints(T, CS, P) :-
  (T = c ->
    ppl_new_C_Polyhedron_from_constraints(CS, P)
   ;
    ppl_new_NNC_Polyhedron_from_constraints(CS, P)
  ),
  cleanup_ppl_Polyhedron(P).

clean_ppl_new_Polyhedron_from_generators(T, GS, P) :-
  (T = c ->
    ppl_new_C_Polyhedron_from_generators(GS, P)
   ;
    ppl_new_NNC_Polyhedron_from_generators(GS, P)
  ),
  cleanup_ppl_Polyhedron(P).

clean_ppl_new_Polyhedron_from_Polyhedron(TQ, Q, TP, P) :-
  ((TP == c, TQ == c) ->
    ppl_new_C_Polyhedron_from_C_Polyhedron(Q, P)
   ;
    ((TP == c, TQ == nnc) ->
      ppl_new_C_Polyhedron_from_NNC_Polyhedron(Q, P)
    ;
      ((TP == nnc, TQ == c) ->
        ppl_new_NNC_Polyhedron_from_C_Polyhedron(Q, P)
      ;
        ppl_new_NNC_Polyhedron_from_NNC_Polyhedron(Q, P)
      )
    )
  ),
  cleanup_ppl_Polyhedron(P).

clean_ppl_new_Polyhedron_from_Polyhedron_with_complexity(C, TQ, Q, TP, P) :-
  ((TP == c, TQ == c) ->
    ppl_new_C_Polyhedron_from_C_Polyhedron_with_complexity(C, Q, P)
   ;
    ((TP == c, TQ == nnc) ->
      ppl_new_C_Polyhedron_from_NNC_Polyhedron_with_complexity(C, Q, P)
    ;
      ((TP == nnc, TQ == c) ->
        ppl_new_NNC_Polyhedron_from_C_Polyhedron_with_complexity(C, Q, P)
      ;
        ppl_new_NNC_Polyhedron_from_NNC_Polyhedron_with_complexity(C, Q, P)
      )
    )
  ),
  cleanup_ppl_Polyhedron(P).

% PPL_END_POLYHEDRON

clean_ppl_new_MIP_Problem_from_space_dimension(Dim, MIP) :-
  ppl_new_MIP_Problem_from_space_dimension(Dim, MIP),
  cleanup_ppl_MIP_Problem(MIP).

clean_ppl_new_MIP_Problem(Dim, CS, Obj, Opt, MIP) :-
  ppl_new_MIP_Problem(Dim, CS, Obj, Opt, MIP),
  cleanup_ppl_MIP_Problem(MIP).

clean_ppl_new_MIP_Problem_from_MIP_Problem(MIP1, MIP) :-
  ppl_new_MIP_Problem_from_MIP_Problem(MIP1, MIP),
  cleanup_ppl_MIP_Problem(MIP).

clean_ppl_new_PIP_Problem_from_space_dimension(Dim, PIP) :-
  ppl_new_PIP_Problem_from_space_dimension(Dim, PIP),
  cleanup_ppl_PIP_Problem(PIP).

clean_ppl_new_PIP_Problem(Dim, CS, Vars, PIP) :-
  ppl_new_PIP_Problem(Dim, CS, Vars, PIP),
  cleanup_ppl_PIP_Problem(PIP).

clean_ppl_new_PIP_Problem_from_PIP_Problem(PIP1, PIP) :-
  ppl_new_PIP_Problem_from_PIP_Problem(PIP1, PIP),
  cleanup_ppl_PIP_Problem(PIP).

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

%%%%%%%%%%%% predicates for pretty printing the PPL banner %%%%%%%%%%
%
% The banner is read as an atom with"/n" denoting where there should
% new lines. Here we print the banner as intended with new lines instead
% of "/n".
%

banner_pp(B) :-
  name(B,Bcodes),
  nl,
  !,
  format_banner(Bcodes).

format_banner([]) :- nl.
format_banner([C]) :- put_code(C), nl.
format_banner([C,C1|Chars]):-
  ([C,C1] == "/n" ->
     (nl,
     format_banner(Chars))
   ;
     (put_code(C),
     format_banner([C1|Chars]))
  ).

%%%%%%%%%%%% predicate for handling an unintended exception %%%%

print_exception_term(ppl_overflow_error(Cause)) :-
  nl,
  write('Error: an overflow has been detected by the PPL: '),
  write(Cause),
  nl,
  !.

print_exception_term(Exception) :-
  write('exception'), nl,
  nl,
  writeq(Exception),
  nl.

%%%%%%%%%%%% predicate for printing exception messages %%%%%%%%%%

format_exception_message(
             ppl_invalid_argument( found(F), expected(E), where(W))
                        ) :-
  !,
  display_message(['PPL Prolog Interface Exception:', nl, '   ',
                   F, 'is an invalid argument for', W, nl, '   ',
                  F, 'should be', E, '.']).

format_exception_message(ppl_invalid_argument(Error)) :-
  !,
  display_message(['PPL C++ Interface Exception:', nl, '   ', Error]).

format_exception_message(ppl_length_error(Error)) :-
  !,
  display_message(['PPL Prolog Interface Exception: ', nl, '   ',
                   'ppl_length_error', Error]).

format_exception_message(
             ppl_representation_error(I, where(W))
                        ) :-
  !,
  display_message(['PPL Prolog Interface Exception:', nl, '   ',
                   'This Prolog system has bounded integers', nl, '   ',
                   I, 'is not in the allowed range of integers', nl, '   ',
                   'in call to', W, '.']).

format_exception_message(out_of_memory) :-
  !,
  display_message(['PPL Prolog Interface Exception: ', nl, '   ',
                   'out of memory']).

format_exception_message(ppl_overflow_error(Type)) :-
  !,
  display_message(['PPL Prolog Interface Exception: ', nl, '   ',
                   'ppl_overflow_error: ', Type]).

format_exception_message(cpp_error(Error)) :-
  !,
  display_message(['PPL C++ Interface Exception:', nl, '   ', Error]).

format_exception_message(Error) :-
  display_message(['Unknown exception: ', Error]), fail.

%%%%%%%%%%%% predicates for output messages %%%%%%%%%%%%%%%%%%

error_message(Message):-
   write_all(Message).

display_message(Message):-
    noisy(_),
    (noisy(0) -> true ;
     (nl, write_all(Message))
    ).

write_all([]) :- nl.
write_all([Phrase|Phrases]):-
   (Phrase == nl ->
      nl
   ;
      write(Phrase),
      write(' ')
   ),
   write_all(Phrases).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% list_groups(G)
% The interface predicates are partitioned into related sets called
% groups and here is a list of the groups.

list_groups(Groups) :-
   all_groups(All),
   selected_groups(All, Groups).

selected_groups([], []).
selected_groups([Group|Groups], Selected) :-
   (legacy_polyhedron_interface(no), polyhedron_group(Group) ->
       Selected = Rest
   ;
       Selected = [Group|Rest]
   ),
   selected_groups(Groups, Rest).

polyhedron_group(Group) :-
   member(Group, [large_integers, new_polyhedron_from_dimension,
      new_polyhedron_from_polyhedron, new_polyhedron_from_representations,
      swap_polyhedra, polyhedron_dimension, basic_operators,
      extrapolation_operators, get_system, revise_dimensions, check_polyhedron,
      minmax_polyhedron, compare_polyhedra, transform_polyhedron, add_to_system,
      catch_time, termination_test]).

all_groups( [
   large_integers,
   all_versions_and_banner,
   numeric_bounds,
   linear_expressions,
   new_polyhedron_from_dimension,
   new_polyhedron_from_polyhedron,
   new_polyhedron_from_representations,
   swap_polyhedra,
   polyhedron_dimension,
   basic_operators,
%   transform_polyhedron,
   extrapolation_operators,
   get_system,
%   add_to_system,
   revise_dimensions,
   check_polyhedron,
   minmax_polyhedron,
   compare_polyhedra,
   mip_problem,
   pip_problem,
   transform_polyhedron,
   add_to_system,
   catch_time,
   handle_exceptions,
   termination_test
             ] ).

% group_predicates(G, P)
% P is a list of the interface predicates checked by test for group G.
% This is used to generate more informative error and exception messages.

group_predicates(all_versions_and_banner,
  [ppl_version_major/1,
   ppl_version_minor/1,
   ppl_version_revision/1,
   ppl_version_beta/1,
   ppl_version/1,
   ppl_banner/1
  ]).

group_predicates(linear_expressions, ['integer affine-expression normalization']).

group_predicates(numeric_bounds,
  [ppl_max_space_dimension/1,
   ppl_Coefficient_is_bounded/0,
   ppl_Coefficient_max/1,
   ppl_Coefficient_min/1,
   ppl_set_rounding_for_PPL/0,
   ppl_restore_pre_PPL_rounding/0
  ]).

% PPL_BEGIN_POLYHEDRON
group_predicates(new_polyhedron_from_dimension,
  [ppl_new_C_Polyhedron_from_space_dimension/4,
   ppl_new_NNC_Polyhedron_from_space_dimension/4,
   ppl_Polyhedron_is_universe/1,
   ppl_Polyhedron_is_empty/1,
   ppl_delete_polyhedron/1
  ]).

group_predicates(new_polyhedron_from_polyhedron,
  [ppl_new_C_Polyhedron_from_C_Polyhedron/3,
   ppl_new_C_Polyhedron_from_NNC_Polyhedron/3,
   ppl_new_NNC_Polyhedron_from_C_Polyhedron/3,
   ppl_new_NNC_Polyhedron_from_NNC_Polyhedron/3,
   ppl_new_C_Polyhedron_from_constraints/2,
   ppl_new_NNC_Polyhedron_from_constraints/2,
   ppl_Polyhedron_equals_Polyhedron/2
  ]).

group_predicates(new_polyhedron_from_representations,
  [ppl_new_C_Polyhedron_from_constraints/2,
   ppl_new_NNC_Polyhedron_from_constraints/2,
   ppl_new_C_Polyhedron_from_generators/2,
   ppl_new_NNC_Polyhedron_from_generators/2
  ]).

group_predicates(swap_polyhedra,
  [ppl_Polyhedron_swap/2
  ]).

group_predicates(polyhedron_dimension,
  [ppl_Polyhedron_affine_dimension/2,
   ppl_Polyhedron_space_dimension/2,
   ppl_Polyhedron_constrains/2,
   ppl_Polyhedron_unconstrain_space_dimension/2,
   ppl_Polyhedron_unconstrain_space_dimensions/2]).

group_predicates(basic_operators,
  [ppl_Polyhedron_intersection_assign/2,
   ppl_Polyhedron_poly_hull_assign/2,
   ppl_Polyhedron_poly_difference_assign/2,
   ppl_Polyhedron_time_elapse_assign/2,
   ppl_Polyhedron_topological_closure_assign/1
  ]).

group_predicates(add_to_system,
  [ppl_Polyhedron_add_constraint/2,
   ppl_Polyhedron_add_generator/2,
   ppl_Polyhedron_add_constraints/2,
   ppl_Polyhedron_add_generators/2
  ]).

group_predicates(revise_dimensions,
  [ppl_Polyhedron_remove_space_dimensions/2,
   ppl_Polyhedron_remove_higher_space_dimensions/2,
   ppl_Polyhedron_expand_space_dimension/3,
   ppl_Polyhedron_fold_space_dimensions/3,
   ppl_Polyhedron_map_space_dimensions/2,
   ppl_Polyhedron_concatenate_assign/2
  ]).

group_predicates(transform_polyhedron,
  [ppl_Polyhedron_affine_image/4,
   ppl_Polyhedron_affine_preimage/4,
   ppl_Polyhedron_bounded_affine_image/5,
   ppl_Polyhedron_bounded_affine_preimage/5,
   ppl_Polyhedron_generalized_affine_image/5,
   ppl_Polyhedron_generalized_affine_preimage/5,
   ppl_Polyhedron_generalized_affine_image_lhs_rhs/4,
   ppl_Polyhedron_generalized_affine_preimage_lhs_rhs/4
  ]).

group_predicates(extrapolation_operators,
  [ppl_Polyhedron_BHRZ03_widening_assign_with_token/3,
   ppl_Polyhedron_BHRZ03_widening_assign/2,
   ppl_Polyhedron_limited_BHRZ03_extrapolation_assign_with_token/4,
   ppl_Polyhedron_limited_BHRZ03_extrapolation_assign/3,
   ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign_with_token/4,
   ppl_Polyhedron_bounded_BHRZ03_extrapolation_assign/3,
   ppl_Polyhedron_H79_widening_assign_with_token/3,
   ppl_Polyhedron_H79_widening_assign/2,
   ppl_Polyhedron_limited_H79_extrapolation_assign_with_token/4,
   ppl_Polyhedron_limited_H79_extrapolation_assign/3,
   ppl_Polyhedron_bounded_H79_extrapolation_assign_with_token/4,
   ppl_Polyhedron_bounded_H79_extrapolation_assign/3
  ]).

group_predicates(get_system,
  [ppl_Polyhedron_get_constraints/2,
   ppl_Polyhedron_get_minimized_constraints/2,
   ppl_Polyhedron_get_generators/2,
   ppl_Polyhedron_get_minimized_generators/2
  ]).

group_predicates(check_polyhedron,
  [ppl_Polyhedron_relation_with_constraint/3,
   ppl_Polyhedron_relation_with_generator/3,
   ppl_Polyhedron_is_topologically_closed/1,
   ppl_Polyhedron_is_universe,
   ppl_Polyhedron_is_empty,
   ppl_Polyhedron_is_bounded,
   ppl_Polyhedron_contains_integer_point,
   ppl_Polyhedron_contains_Polyhedron/2,
   ppl_Polyhedron_strictly_contains_Polyhedron/2,
   ppl_Polyhedron_is_disjoint_from_Polyhedron/2,
   ppl_Polyhedron_equals_Polyhedron/2,
   ppl_Polyhedron_termination_test_MS/2,
   ppl_Polyhedron_termination_test_PR/2,
   ppl_Polyhedron_OK/1
  ]).

group_predicates(minmax_polyhedron,
  [ppl_Polyhedron_maximize/5,
   ppl_Polyhedron_maximize_with_point/6,
   ppl_Polyhedron_minimize/5,
   ppl_Polyhedron_minimize_with_point/6
  ]).

group_predicates(compare_polyhedra,
  [ppl_Polyhedron_contains_Polyhedron/2,
   ppl_Polyhedron_strictly_contains_Polyhedron/2,
   ppl_Polyhedron_is_disjoint_from_Polyhedron/2,
   ppl_Polyhedron_equals_Polyhedron/2
  ]).

group_predicates(catch_time,
  [ppl_set_timeout_exception_atom/1,
   ppl_timeout_exception_atom/1,
   ppl_set_timeout/1,
   ppl_reset_timeout/0
  ]).

% PPL_END_POLYHEDRON

group_predicates(mip_problem,
  ['all MIP_Prolog predicates'
  ]).

group_predicates(pip_problem,
  ['all PIP_Prolog predicates'
  ]).

% PPL_BEGIN_POLYHEDRON
group_predicates(large_integers,
  ['large integer tests '
  ]).

% PPL_END_POLYHEDRON

group_predicates(handle_exceptions,
  'all predicates'' exception handling.'
  ).

%%%%%%%%%%%%%%%%%%%%%%% System flags %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% pl_check_prolog_flag/2
% returns true or false (if the 1st argument is 'bounded')
% or (if the 1st argument is 'max_integer' or  'min_integer')
% the maximum or minimum integer for Prolog
% systems that have bounded integers.

pl_check_prolog_flag(Flag, Value) :-
  current_prolog_flag(Flag, Value).
