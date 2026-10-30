% A toy, non-ground meta-interpreter for CLP(Q)
% for testing the Parma Polyhedra Library and its Prolog interface.
%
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

% Object-level clauses are stored as user_clause(Head, Body) facts.
:- dynamic(user_clause/2).

% solve_query(+Goals, +Variable_Name_Table, -Polyhedra)
%
% Tries to solve the query 'Goals'.
% 'Variable_Name_Table' is a list of input variable names and
% the corresponding variable.
% 'Polyhedra' are the live polyhedra; the head of the list
% represents the result of the computation.

solve_query(Goals, VN, Polys_Out) :-
  % The initial polyhedron is initialised with 0 dimensions
  % We use the NNC topology so that we can handle strict constraints.
  Topology = nnc,
  ppl_new_NNC_Polyhedron_from_space_dimension(0, universe, Poly),
  % On backtracking, clean up the unwanted polyhedron
  cleanup(Poly),

  % Try to reduce `Goals'.
  solve(Topology, Goals, [Poly], Polys_Out2),

  % Use the last polyhedron `Poly_Out' that has been added to the list
  % for generating the resulting set of constraints.
  Polys_Out2 = [Poly_Out|_],
  ppl_new_NNC_Polyhedron_from_NNC_Polyhedron(Poly_Out, Q),
  % On backtracking, clean up the unwanted polyhedron
  cleanup(Q),

  % Now find and sort all the PPL dimensions for variables
  % that occur in bindings to external variables.
  terms_to_wanted_dims(VN, [], Num_List),
  sort(Num_List, Sorted_Num_List),

  % We want to remove (project away) all other dimensions.
  ppl_Polyhedron_space_dimension(Q, Dims),
  get_unwanted_dims(Sorted_Num_List, Dims, Unwanted_PPL_Vars),
  ppl_Polyhedron_remove_space_dimensions(Q, Unwanted_PPL_Vars),

  % Get the constraints.
  ppl_Polyhedron_get_constraints(Q, CS),

  % Print the result.
  write_bindings(VN, Sorted_Num_List),
  write_constraints(CS, Sorted_Num_List, VN),
  Polys_Out = [Q|Polys_Out2].

solve(_, true, Polys, Polys) :-
  % If the goal is true, we can return the input list of
  % non-empty polyhedron as output.
  % The head of the list will contain the solution to the query.
  !.

solve(T, (A, B), Polys_In, Polys_Out) :-
  !,
  % Conjunction is solved using the output list of non-empty
  % polyhedra from the first component for input to the second.
  solve(T, A, Polys_In, Polys_Tmp),
  solve(T, B, Polys_Tmp, Polys_Out).

solve(T, (A; B), Polys_In, Polys_Out) :-
  !,
  % Disjunction is dealt with by making a copy of the polyhedron
  % before starting each branch.
  Polys_In = [Poly|_],
  (
    (
      ppl_new_NNC_Polyhedron_from_NNC_Polyhedron(Poly, Q),
      % On backtracking, clean up the unwanted polyhedron
      cleanup(Q),
      solve(T, A, [Q|Polys_In], Polys_Out)
    )
  ;
    (
      ppl_new_NNC_Polyhedron_from_NNC_Polyhedron(Poly, Q),
      % On backtracking, we clean up the unwanted polyhedron
      cleanup(Q),
      solve(T, B, [Q|Polys_In], Polys_Out)
    )
  ).

solve(_, {}, Polys, Polys) :-
  % If the goal is an empty set of constraints, then this is
  % the same as for `true' and we can return the input list of
  % non-empty polyhedron as output.
  !.

solve(_, { Constraints }, [Poly|Polys], [Poly|Polys]) :-
  !,
  % Solve the constraints using the constraint solver.
  % Rename the selected clause apart and extend the polyhedron.
  ppl_Polyhedron_space_dimension(Poly, Dims),

  % Change any free variables into PPL variables.
  term_to_PPL_term(Constraints, Dims, New_Dims),
  Added_Dims is New_Dims - Dims,
  ppl_Polyhedron_add_space_dimensions_and_embed(Poly, Added_Dims),

  % Make the sequence of constraints into a list
  % and check we do have constraints.
  constraints_to_list(Constraints, Constraints_List),

  ppl_Polyhedron_add_constraints(Poly, Constraints_List),

  % Fail if `Poly' became empty.
  \+ ppl_Polyhedron_is_empty(Poly).

% Built-ins may be added here.

% read/1
solve(_, read(N), Polys, Polys) :-
  !,
  read(N),
  get_code(user_input, _C).

% write/1
solve(_, write(Message), Polys, Polys) :-
  !,
  write(Message).

% nl/0
solve(_, nl, Polys, Polys) :-
  !,
  nl.

solve(Topology, Atom, [Poly|Polys], Polys_Out) :-
  % Here is a choicepoint: possibly different clauses
  % will be selected on backtracking.
  % NOTE: we may fail to find (another) clause,
  %       but we have allocated nothing yet.
  select_clause(Atom, Head, Body),
  ppl_Polyhedron_space_dimension(Poly, Dims),

  % Copy the current polyhedron and work on the copy.
  ppl_new_NNC_Polyhedron_from_NNC_Polyhedron(Poly, Poly_Copy),
  % On backtracking, clean up the unwanted polyhedron
  cleanup(Poly_Copy),

  % Parameter passing.
  parameter_passing(Atom, Head, Binding_Constraints),

  % Change any free variables into PPL variables.
  terms_to_PPL_terms(Binding_Constraints, Dims, New_Dims),
  Added_Dims is New_Dims - Dims,
  ppl_Polyhedron_add_space_dimensions_and_embed(Poly_Copy, Added_Dims),

  % First solve the parameter passing equations.
  ppl_Polyhedron_add_constraints(Poly_Copy, Binding_Constraints),
  \+ ppl_Polyhedron_is_empty(Poly_Copy),
  % Then solve the body.
  solve(Topology, Body, [Poly_Copy, Poly|Polys], Polys_Soln_Out),

  % Now remove any dimensions that are higher than
  % previously and higher than any PPL variables in the atom.
  term_to_wanted_dims(Atom, [], Num_List),
  Max_Wanted1 is Dims - 1,
  max(Num_List, Max_Wanted1, Max_Wanted),
  Un_Wanted is Max_Wanted + 1,

  % Copy the current polyhedron and work on the copy.
  Polys_Soln_Out = [Poly_Soln|_],
  ppl_new_C_Polyhedron_from_C_Polyhedron(Poly_Soln, Poly_Soln_Copy),
  % On backtracking, clean up the unwanted polyhedron
  cleanup(Poly_Soln_Copy),

  % We want to remove (project away) all other dimensions.
  ppl_Polyhedron_remove_higher_space_dimensions(Poly_Soln_Copy, Un_Wanted),

  % The list of live polyhedra must be returned.
  Polys_Out = [Poly_Soln_Copy|Polys_Soln_Out].

parameter_passing(Atom, Head, Bindings) :-
  Atom =.. [_|Actuals],
  Head =.. [_|Formals],
  parameter_passing_terms(Actuals, Formals, Bindings).

% When the direct binding exists, we use unification.
% Otherwise, we add the constraint.
% By only adding new variables when needed, the computation
% is much more efficient.
parameter_passing_terms([], [], []).
parameter_passing_terms([A|Actuals], [F|Formals], New_Bindings) :-
  parameter_passing_terms(Actuals, Formals, Bindings),
  (int_expr(F) ->
    F1 is F
  ;
    F1 = F
  ),
  (A = F1 ->
    New_Bindings = Bindings
  ;
    parameter_passing_term(A, F1, Bindings, New_Bindings)
  ).

parameter_passing_term(A, F, Bindings, New_Bindings) :-
  ((int_expr(A) ; int_expr(F) ; A = '$VAR'(_) ; F = '$VAR'(_)) ->
    New_Bindings = [(A = F)|Bindings]
  ;
    A =.. [AFunct|Aargs],
    F =.. [FFunct|Fargs],
    (AFunct == FFunct ->
      % Functors agree so we process the arguments.
      parameter_passing_terms(Aargs, Fargs, Bindings1),
      append(Bindings1, Bindings, New_Bindings)
    ;
      % Unification fails so we force the constraints to fail.
      New_Bindings = [0 = 1]
    )
  ).

select_clause(Atom, Head, Body) :-
  functor(Atom, F, N),
  functor(Head, F, N),
  user_clause(Head, Body).

delete_all_polyhedra([]).
delete_all_polyhedra([Polyhedron|Polyhedra]):-
  ppl_delete_Polyhedron(Polyhedron),
  delete_all_polyhedra(Polyhedra).

% To prevent leaks:
% First succeed and then, on backtracking,
% remove the unwanted polyhedron before failing.
cleanup(_Polyhedron).
cleanup(Polyhedron) :-
  ppl_delete_Polyhedron(Polyhedron),
  fail.

%%%%%%%%%%%%%%%%%% Query the User for More Solutions %%%%%%%%%%%%%%%%%%%

query_next_solution :-
  write(' more? '),
  repeat,
  flush_output(user_output),
  get_code(user_input, C),
  (
    C == 59,
    % Get rid of the EOL character.
    get_code(user_input, _EOL)
  ;
    C == 10
  ;
    write('Action (";" for more choices, otherwise <return>): '),
    eat_to_eol,
    fail
  ),
  !,
  C = 10.

eat_to_eol :-
  get_code(user_input, C),
  (C == 10 ->
    true
  ;
    eat_to_eol
  ).

%%%%%%%%%%%%%%%%%%%%%%%%%%% Reading Programs %%%%%%%%%%%%%%%%%%%%%%%%%%%

open_file_for_reading(File, Stream) :-
  catch(open(File, read, Stream), _, fail).

read_programs([]).
read_programs([P|Ps]) :-
  read_program(P),
  read_programs(Ps).

read_program(Program) :-
  (atom(Program) ->
    true
  ;
    write_error(['read_program/1 - arg 1: expected file name, found ',
                 Program]),
    fail
  ),
  (open_file_for_reading(Program, Stream) ->
    File_Name = Program
  ;
    atom_concat(Program, '.clpq', File_Name),
    (open_file_for_reading(File_Name, Stream) ->
      true
    ;
      write_error(['read_program/1 - arg 1: file ',
                   Program, ' does not exist']),
      fail
    )
  ),
  (read_clauses(Stream) ->
    close(Stream)
  ;
    write_error(['read_program/1 - arg 1: syntax error reading ', Program]),
    close(Stream),
    fail
  ).

read_clauses(Stream) :-
  read(Stream, Clause),
  (Clause \== end_of_file ->
    (Clause = (Head :- Body) ->
      assertz(user_clause(Head, Body))
    ;
      assertz(user_clause(Clause, true))
    ),
    read_clauses(Stream)
  ;
    true
  ).

%%%%%%%%%%%%%%%%%%%%% The Interaction Loop %%%%%%%%%%%%%%%%%%%%%%

write_error(Message) :-
  write('clpq error: '),
  write_error_aux(Message).

write_error_aux([]) :-
  nl.
write_error_aux([H|T]) :-
  write(H),
  write_error_aux(T).

main_loop :-
  write('PPL clpq ?- '),
  read_term(Command, [variable_names(VN)]),
  eat_eol,
  catch(do_command(Command, VN),
        Exception,
        (print_exception_term(Exception), main_loop_no)).

print_exception_term(ppl_overflow_error(Cause)) :-
  nl,
  write('Error: an overflow has been detected by the PPL: '),
  write(Cause),
  nl,
  !.

print_exception_term(Exception) :-
  nl,
  writeq(Exception),
  nl.

clear_program :-
  retract(user_clause(_, _)),
  fail.
clear_program.

list_program :-
  user_clause(Head, Body),
  pp(Head, Body),
  fail.
list_program.

pp(Head, Body) :-
  (Body == true ->
    portray_clause(Head)
  ;
    portray_clause((Head :- Body))
  ),
  nl.

do_command(end_of_file, _VN) :-
  !.
do_command(halt, _VN) :-
  !,
  clear_program.
do_command(warranty, _VN) :-
  !,
  show_warranty,
  main_loop_yes.
do_command(copying, _VN) :-
  !,
  show_copying,
  main_loop_yes.
do_command(trace, _VN) :-
  !,
  trace,
  main_loop_yes.
do_command(notrace, _VN) :-
  !,
  notrace,
  main_loop_yes.
do_command(debug, _VN) :-
  !,
  debug,
  main_loop_yes.
do_command(nodebug, _VN) :-
  !,
  nodebug,
  main_loop_yes.
do_command(spy(Spec), _VN) :-
  !,
  spy(Spec),
  main_loop_yes.
do_command(nospy(Spec), _VN) :-
  !,
  nospy(Spec),
  main_loop_yes.
do_command(nospyall, _VN) :-
  !,
  nospyall,
  main_loop_yes.
do_command([], _VN) :-
  !,
  (read_programs([]) ; true),
  main_loop_yes.
do_command([H|T], _VN) :-
  !,
  (read_programs([H|T]); true),
  main_loop_yes.
do_command(consult(Program), _VN) :-
  !,
  (read_program(Program) ; true),
  main_loop_yes.
do_command(reconsult(Program), VN) :-
  !,
  clear_program,
  do_command(consult(Program), VN).
do_command(listing, _VN) :-
  !,
  list_program,
  main_loop_yes.
do_command(statistics, _VN) :-
  !,
  statistics,
  main_loop_yes.

do_command(Query, VN) :-
  solve_query(Query, VN, Polys_Out),
  % See if the user wants to look for more solutions.
  query_next_solution,
  % When finished, remove remaining polyhedra.
  delete_all_polyhedra(Polys_Out),
  main_loop_yes.

do_command(_, _VN) :-
  main_loop_no.

main_loop_no :-
  write(no),
  nl,
  main_loop.

main_loop_yes :-
  write(yes),
  nl,
  main_loop.

%%%%%%%%%%%%%%%%% Writing Computed Answer Constraints %%%%%%%%%%%%%%%%%%

write_var('$VAR'(N), _Name_List) :-
  write('_'),
  write('$VAR'(N)).

negate_expr(Num*Var, Neg_Expr) :-
  (Num < 0 ->
    Neg_Num is -Num,
    Neg_Expr = Neg_Num*Var
  ;
    Neg_Expr = Num*Var
  ).
negate_expr(Expr1 + Expr2, Neg_Expr1 + Neg_Expr2) :-
  negate_expr(Expr1, Neg_Expr1),
  negate_expr(Expr2, Neg_Expr2).

write_expr('$VAR'(N), Var_List, VN) :-
  !,
  position2element(N, Var_List, M),
  (member((A = '$VAR'(M)), VN) ->
    write(A)
  ;
    write('_'),
    write('$VAR'(N))
  ).
write_expr(Num*Var, Variable_Names, VN) :-
  (Num =:= 1 ->
    true
  ;
    (Num =:= -1 ->
      write('-')
    ;
      write(Num),
      write('*')
    )
  ),
  write_expr(Var, Variable_Names, VN).
write_expr(E + Num*Var, Variable_Names, VN) :-
  write_expr(E, Variable_Names, VN),
  (Num < 0 ->
    write(' - '),
    Neg_Num is -Num,
    write_expr(Neg_Num*Var, Variable_Names, VN)
  ;
    write(' + '),
    write_expr(Num*Var, Variable_Names, VN)
  ).

write_constraint(Expr = Num, Variable_Names, VN) :-
  (var(Num) ->
    fail
  ;
    write_expr(Expr, Variable_Names, VN),
    write(' = '),
    (integer(Num) ->
      write(Num)
    ;
      Num = rat(Int, 1),
      write(Int)
    )
  ).
write_constraint(Expr >= Num, Variable_Names, VN) :-
  (Num < 0 ->
    negate_expr(Expr, Neg_Expr),
    write_expr(Neg_Expr, Variable_Names, VN),
    write(' =< '),
      Neg_Num is -Num,
    write(Neg_Num)
  ;
    write_expr(Expr, Variable_Names, VN),
    write(' >= '),
    write(Num)
  ).
write_constraint(Expr > Num, Variable_Names, VN) :-
  (Num < 0 ->
    negate_expr(Expr, Neg_Expr),
    write_expr(Neg_Expr, Variable_Names, VN),
    write(' < '),
    Neg_Num is -Num,
    write(Neg_Num)
  ;
    write_expr(Expr, Variable_Names, VN),
    write(' > '),
    write(Num)
  ).

write_constraints([], _Variable_Names, _VN).
write_constraints([C|CS], Variable_Names, VN) :-
  (write_constraint(C, Variable_Names, VN) ->
    nl
  ;
    true
  ),
  write_constraints(CS, Variable_Names, VN).

write_bindings([], _Var_List).
write_bindings([(A = Term)|VN], Var_List) :-
  (var(Term) ->
    (write(A), write(' = '), write(Term),
    nl)
  ;
    (Term = '$VAR'(_) ->
      true
    ;
      (write(A),
      write(' = '),
      write_termexpr(Term, Var_List),
      nl)
    )
  ),
  write_bindings(VN, Var_List).

write_termexpr('$VAR'(N), Var_List) :-
  !,
  element2position(N, Var_List, M),
  write('_'),
  write('$VAR'(M)).
write_termexpr(Term, _Var_List) :-
  int_expr(Term),
  !,
  % Retain the historical XSB arithmetic workaround until the minimum
  % supported XSB version is established and tested.
  % See http://www.cs.unipr.it/pipermail/ppl-devel/2007-September/011126.html
  call(N is Term),
  write(N).
write_termexpr(Term, Var_List) :-
  Term = [_|_],
  !,
  write('['),
  write_listexprs(Term, Var_List),
  write(']').
write_termexpr(Term, Var_List) :-
  Term =.. [F|Args],
  (Args = [] ->
    write(F)
  ;
    write(F),
    write('('),
    write_termexprs(Args, Var_List),
    write(')')
  ).
write_termexprs([], _Var_List).
write_termexprs([Term|Terms], Var_List) :-
  write_termexpr(Term, Var_List),
  (Terms \= [] ->
    write(',')
  ;
    true
  ),
  write_termexprs(Terms, Var_List).

write_listexprs(Terms, _Var_List) :-
  var(Terms),
  !,
  write('|'),
  write(Terms).
write_listexprs([], _Var_List) :-
  !.
write_listexprs([Term|Terms], Var_List) :-
  write_termexpr(Term, Var_List),
  ((Terms == []; var(Terms)) ->
    true
  ;
    write(',')
  ),
  write_listexprs(Terms, Var_List).

int_expr(I) :-
  nonvar(I),
  int_expr_aux(I).
int_expr_aux(I) :-
  integer(I),
  !.
int_expr_aux(I+J) :-
  !,
  int_expr(I),
  int_expr(J).
int_expr_aux(I-J) :-
  !,
  int_expr(I),
  int_expr(J).

%%%%%%%%%%%%%%%%%%%%%%%%%% Utility Predicates %%%%%%%%%%%%%%%%%%%%%%%%%%

% term_to_wanted_dims(?Term, -List_of_Integers)
%
% Takes a term and returns list of numbers in the PPL variables
% of the form '$VAR'(k).

term_to_wanted_dims(V, Ns, Ns) :-
  var(V),
  !.
term_to_wanted_dims('$VAR'(N), Ns, [N|Ns]) :-
  !.
term_to_wanted_dims(Term, Ns_In, Ns_Out) :-
  Term =.. [_F|Args],
  terms_to_wanted_dims(Args, Ns_In, Ns_Out).

terms_to_wanted_dims([], Ns, Ns).
terms_to_wanted_dims([Arg|Args], Ns_In, Ns_Out) :-
  term_to_wanted_dims(Arg, Ns_In, Ns1),
  terms_to_wanted_dims(Args, Ns1, Ns_Out).

constraints_to_list(C, LC) :-
  constraints_to_list(C, [], LC).

constraints_to_list((A, B), Rest, LC) :-
  !,
  constraints_to_list(B, Rest, BRest),
  constraints_to_list(A, BRest, LC).
constraints_to_list(C, Rest, Rest1) :-
  (check_constraint(C) ->
    Rest1 = [C|Rest]
  ;
    Rest1 = [0 = 1]
  ).


% term_to_PPL_term(?Term, +In_N, ?Out_N)
%
% Unifies each of the variables in Term with the special terms
% '$VAR'(k), where k ranges from In_N to Out_N-1.

term_to_PPL_term('$VAR'(In_N), In_N, Out_N) :-
  !,
  Out_N is In_N + 1.
term_to_PPL_term(Term, In_N, Out_N) :-
  Term =.. [_|Args],
  terms_to_PPL_terms(Args, In_N, Out_N).

terms_to_PPL_terms([], In_N, In_N).
terms_to_PPL_terms([Arg|Args], In_N, Out_N) :-
  term_to_PPL_term(Arg, In_N, Tmp_N),
  terms_to_PPL_terms(Args, Tmp_N, Out_N).

build_equality_constraints([], []).
build_equality_constraints([Var = Num|Eqs], All_Eq_Constrs) :-
  build_equality_constraints(Eqs, Eq_Constrs),
  (nonvar(Num) ->
    Num = rat(Int, 1),
    All_Eq_Constrs = [Var = Int|Eq_Constrs]
  ;
    All_Eq_Constrs = Eq_Constrs
  ).

check_expr('$VAR'(_)).
check_expr(Num) :-
  integer(Num).
check_expr(Num*Var) :-
  integer(Num),
  check_expr(Var).
check_expr(Var*Num) :-
  integer(Num),
  check_expr(Var).
check_expr(E + F) :-
  check_expr(E),
  check_expr(F).
check_expr(E - F) :-
  check_expr(E),
  check_expr(F).

check_constraint(Expr = Expr1) :-
  check_expr(Expr),
  check_expr(Expr1).
check_constraint(Expr >= Expr1) :-
  check_expr(Expr),
  check_expr(Expr1).
check_constraint(Expr > Expr1) :-
  check_expr(Expr),
  check_expr(Expr1).
check_constraint(Expr =< Expr1) :-
  check_expr(Expr),
  check_expr(Expr1).
check_constraint(Expr < Expr1) :-
  check_expr(Expr),
  check_expr(Expr1).

get_unwanted_dims(Wanted, D, Unwanted) :-
  get_unwanted_dims(Wanted, 0, D, Unwanted).

get_unwanted_dims(_, S, D, []) :-
  S >= D,
  !.
get_unwanted_dims(Wanted, S, D, Unwanted) :-
  S1 is S + 1,
  get_unwanted_dims(Wanted, S1, D, Unwanted1),
  (member(S, Wanted) ->
    Unwanted = Unwanted1
  ;
    Unwanted = ['$VAR'(S)|Unwanted1]
  ).

element2position(N, Ns, I) :-
  element2position(N, Ns, 0, I).
element2position(N, [N|_], I, I) :-
  !.
element2position(N, [_M|Ns], Iin, Iout) :-
  I1 is Iin + 1,
  element2position(N, Ns, I1, Iout).

position2element(0, [N|_], N) :-
  !.
position2element(I, [_M|Ns], N) :-
  I1 is I - 1,
  position2element(I1, Ns, N).

max([], M, M) :- !.
max([L|Ls], M, Max) :-
  L =< M,
  !,
  max(Ls, M, Max).
max([L|Ls], M, Max) :-
  L > M,
  max(Ls, L, Max).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% Legalese %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

next_or_quit :-
  write('---Type <return> to continue, or q <return> to quit---'),
  flush_output(user_output),
  get_code(user_input, C),
  (
    C == 10
  ;
    eat_eol
  ),
  !,
  C \== 113.

show_copying :-
  write('The PPL is licensed under the GNU Affero General Public License, version 3 only.\n'),
  write('\n'),
  write('                    GNU AFFERO GENERAL PUBLIC LICENSE\n'),
  write('                       Version 3, 19 November 2007\n'),
  write('\n'),
  write(' Copyright (C) 2007 Free Software Foundation, Inc. <https://fsf.org/>\n'),
  write(' Everyone is permitted to copy and distribute verbatim copies\n'),
  write(' of this license document, but changing it is not allowed.\n'),
  write('\n'),
  write('                            Preamble\n'),
  write('\n'),
  write('  The GNU Affero General Public License is a free, copyleft license for\n'),
  write('software and other kinds of works, specifically designed to ensure\n'),
  write('cooperation with the community in the case of network server software.\n'),
  write('\n'),
  write('  The licenses for most software and other practical works are designed\n'),
  write('to take away your freedom to share and change the works.  By contrast,\n'),
  write('our General Public Licenses are intended to guarantee your freedom to\n'),
  write('share and change all versions of a program--to make sure it remains free\n'),
  write('software for all its users.\n'),
  write('\n'),
  write('  When we speak of free software, we are referring to freedom, not\n'),
  write('price.  Our General Public Licenses are designed to make sure that you\n'),
  write('have the freedom to distribute copies of free software (and charge for\n'),
  write('them if you wish), that you receive source code or can get it if you\n'),
  write('want it, that you can change the software or use pieces of it in new\n'),
  write('free programs, and that you know you can do these things.\n'),
  write('\n'),
  write('  Developers that use our General Public Licenses protect your rights\n'),
  write('with two steps: (1) assert copyright on the software, and (2) offer\n'),
  write('you this License which gives you legal permission to copy, distribute\n'),
  write('and/or modify the software.\n'),
  write('\n'),
  write('  A secondary benefit of defending all users\' freedom is that\n'),
  write('improvements made in alternate versions of the program, if they\n'),
  write('receive widespread use, become available for other developers to\n'),
  write('incorporate.  Many developers of free software are heartened and\n'),
  write('encouraged by the resulting cooperation.  However, in the case of\n'),
  write('software used on network servers, this result may fail to come about.\n'),
  write('The GNU General Public License permits making a modified version and\n'),
  write('letting the public access it on a server without ever releasing its\n'),
  write('source code to the public.\n'),
  write('\n'),
  write('  The GNU Affero General Public License is designed specifically to\n'),
  write('ensure that, in such cases, the modified source code becomes available\n'),
  write('to the community.  It requires the operator of a network server to\n'),
  write('provide the source code of the modified version running there to the\n'),
  write('users of that server.  Therefore, public use of a modified version, on\n'),
  write('a publicly accessible server, gives the public access to the source\n'),
  write('code of the modified version.\n'),
  write('\n'),
  write('  An older license, called the Affero General Public License and\n'),
  write('published by Affero, was designed to accomplish similar goals.  This is\n'),
  write('a different license, not a version of the Affero GPL, but Affero has\n'),
  write('released a new version of the Affero GPL which permits relicensing under\n'),
  write('this license.\n'),
  write('\n'),
  write('  The precise terms and conditions for copying, distribution and\n'),
  write('modification follow.\n'),
  write('\n'),
  write('                       TERMS AND CONDITIONS\n'),
  write('\n'),
  write('  0. Definitions.\n'),
  write('\n'),
  write('  "This License" refers to version 3 of the GNU Affero General Public License.\n'),
  write('\n'),
  write('  "Copyright" also means copyright-like laws that apply to other kinds of\n'),
  write('works, such as semiconductor masks.\n'),
  write('\n'),
  write('  "The Program" refers to any copyrightable work licensed under this\n'),
  write('License.  Each licensee is addressed as "you".  "Licensees" and\n'),
  write('"recipients" may be individuals or organizations.\n'),
  write('\n'),
  write('  To "modify" a work means to copy from or adapt all or part of the work\n'),
  write('in a fashion requiring copyright permission, other than the making of an\n'),
  write('exact copy.  The resulting work is called a "modified version" of the\n'),
  write('earlier work or a work "based on" the earlier work.\n'),
  write('\n'),
  write('  A "covered work" means either the unmodified Program or a work based\n'),
  write('on the Program.\n'),
  write('\n'),
  write('  To "propagate" a work means to do anything with it that, without\n'),
  write('permission, would make you directly or secondarily liable for\n'),
  write('infringement under applicable copyright law, except executing it on a\n'),
  write('computer or modifying a private copy.  Propagation includes copying,\n'),
  write('distribution (with or without modification), making available to the\n'),
  write('public, and in some countries other activities as well.\n'),
  write('\n'),
  write('  To "convey" a work means any kind of propagation that enables other\n'),
  write('parties to make or receive copies.  Mere interaction with a user through\n'),
  write('a computer network, with no transfer of a copy, is not conveying.\n'),
  write('\n'),
  write('  An interactive user interface displays "Appropriate Legal Notices"\n'),
  write('to the extent that it includes a convenient and prominently visible\n'),
  write('feature that (1) displays an appropriate copyright notice, and (2)\n'),
  write('tells the user that there is no warranty for the work (except to the\n'),
  write('extent that warranties are provided), that licensees may convey the\n'),
  write('work under this License, and how to view a copy of this License.  If\n'),
  write('the interface presents a list of user commands or options, such as a\n'),
  write('menu, a prominent item in the list meets this criterion.\n'),
  write('\n'),
  write('  1. Source Code.\n'),
  write('\n'),
  write('  The "source code" for a work means the preferred form of the work\n'),
  write('for making modifications to it.  "Object code" means any non-source\n'),
  write('form of a work.\n'),
  write('\n'),
  write('  A "Standard Interface" means an interface that either is an official\n'),
  write('standard defined by a recognized standards body, or, in the case of\n'),
  write('interfaces specified for a particular programming language, one that\n'),
  write('is widely used among developers working in that language.\n'),
  write('\n'),
  write('  The "System Libraries" of an executable work include anything, other\n'),
  write('than the work as a whole, that (a) is included in the normal form of\n'),
  write('packaging a Major Component, but which is not part of that Major\n'),
  write('Component, and (b) serves only to enable use of the work with that\n'),
  write('Major Component, or to implement a Standard Interface for which an\n'),
  write('implementation is available to the public in source code form.  A\n'),
  write('"Major Component", in this context, means a major essential component\n'),
  write('(kernel, window system, and so on) of the specific operating system\n'),
  write('(if any) on which the executable work runs, or a compiler used to\n'),
  write('produce the work, or an object code interpreter used to run it.\n'),
  write('\n'),
  write('  The "Corresponding Source" for a work in object code form means all\n'),
  write('the source code needed to generate, install, and (for an executable\n'),
  write('work) run the object code and to modify the work, including scripts to\n'),
  write('control those activities.  However, it does not include the work\'s\n'),
  write('System Libraries, or general-purpose tools or generally available free\n'),
  write('programs which are used unmodified in performing those activities but\n'),
  write('which are not part of the work.  For example, Corresponding Source\n'),
  write('includes interface definition files associated with source files for\n'),
  write('the work, and the source code for shared libraries and dynamically\n'),
  write('linked subprograms that the work is specifically designed to require,\n'),
  write('such as by intimate data communication or control flow between those\n'),
  write('subprograms and other parts of the work.\n'),
  write('\n'),
  write('  The Corresponding Source need not include anything that users\n'),
  write('can regenerate automatically from other parts of the Corresponding\n'),
  write('Source.\n'),
  write('\n'),
  write('  The Corresponding Source for a work in source code form is that\n'),
  write('same work.\n'),
  write('\n'),
  write('  2. Basic Permissions.\n'),
  write('\n'),
  write('  All rights granted under this License are granted for the term of\n'),
  write('copyright on the Program, and are irrevocable provided the stated\n'),
  write('conditions are met.  This License explicitly affirms your unlimited\n'),
  write('permission to run the unmodified Program.  The output from running a\n'),
  write('covered work is covered by this License only if the output, given its\n'),
  write('content, constitutes a covered work.  This License acknowledges your\n'),
  write('rights of fair use or other equivalent, as provided by copyright law.\n'),
  write('\n'),
  write('  You may make, run and propagate covered works that you do not\n'),
  write('convey, without conditions so long as your license otherwise remains\n'),
  write('in force.  You may convey covered works to others for the sole purpose\n'),
  write('of having them make modifications exclusively for you, or provide you\n'),
  write('with facilities for running those works, provided that you comply with\n'),
  write('the terms of this License in conveying all material for which you do\n'),
  write('not control copyright.  Those thus making or running the covered works\n'),
  write('for you must do so exclusively on your behalf, under your direction\n'),
  write('and control, on terms that prohibit them from making any copies of\n'),
  write('your copyrighted material outside their relationship with you.\n'),
  write('\n'),
  write('  Conveying under any other circumstances is permitted solely under\n'),
  write('the conditions stated below.  Sublicensing is not allowed; section 10\n'),
  write('makes it unnecessary.\n'),
  write('\n'),
  write('  3. Protecting Users\' Legal Rights From Anti-Circumvention Law.\n'),
  write('\n'),
  write('  No covered work shall be deemed part of an effective technological\n'),
  write('measure under any applicable law fulfilling obligations under article\n'),
  write('11 of the WIPO copyright treaty adopted on 20 December 1996, or\n'),
  write('similar laws prohibiting or restricting circumvention of such\n'),
  write('measures.\n'),
  write('\n'),
  write('  When you convey a covered work, you waive any legal power to forbid\n'),
  write('circumvention of technological measures to the extent such circumvention\n'),
  write('is effected by exercising rights under this License with respect to\n'),
  write('the covered work, and you disclaim any intention to limit operation or\n'),
  write('modification of the work as a means of enforcing, against the work\'s\n'),
  write('users, your or third parties\' legal rights to forbid circumvention of\n'),
  write('technological measures.\n'),
  write('\n'),
  write('  4. Conveying Verbatim Copies.\n'),
  write('\n'),
  write('  You may convey verbatim copies of the Program\'s source code as you\n'),
  write('receive it, in any medium, provided that you conspicuously and\n'),
  write('appropriately publish on each copy an appropriate copyright notice;\n'),
  write('keep intact all notices stating that this License and any\n'),
  write('non-permissive terms added in accord with section 7 apply to the code;\n'),
  write('keep intact all notices of the absence of any warranty; and give all\n'),
  write('recipients a copy of this License along with the Program.\n'),
  write('\n'),
  write('  You may charge any price or no price for each copy that you convey,\n'),
  write('and you may offer support or warranty protection for a fee.\n'),
  write('\n'),
  write('  5. Conveying Modified Source Versions.\n'),
  write('\n'),
  write('  You may convey a work based on the Program, or the modifications to\n'),
  write('produce it from the Program, in the form of source code under the\n'),
  write('terms of section 4, provided that you also meet all of these conditions:\n'),
  write('\n'),
  write('    a) The work must carry prominent notices stating that you modified\n'),
  write('    it, and giving a relevant date.\n'),
  write('\n'),
  write('    b) The work must carry prominent notices stating that it is\n'),
  write('    released under this License and any conditions added under section\n'),
  write('    7.  This requirement modifies the requirement in section 4 to\n'),
  write('    "keep intact all notices".\n'),
  write('\n'),
  write('    c) You must license the entire work, as a whole, under this\n'),
  write('    License to anyone who comes into possession of a copy.  This\n'),
  write('    License will therefore apply, along with any applicable section 7\n'),
  write('    additional terms, to the whole of the work, and all its parts,\n'),
  write('    regardless of how they are packaged.  This License gives no\n'),
  write('    permission to license the work in any other way, but it does not\n'),
  write('    invalidate such permission if you have separately received it.\n'),
  write('\n'),
  write('    d) If the work has interactive user interfaces, each must display\n'),
  write('    Appropriate Legal Notices; however, if the Program has interactive\n'),
  write('    interfaces that do not display Appropriate Legal Notices, your\n'),
  write('    work need not make them do so.\n'),
  write('\n'),
  write('  A compilation of a covered work with other separate and independent\n'),
  write('works, which are not by their nature extensions of the covered work,\n'),
  write('and which are not combined with it such as to form a larger program,\n'),
  write('in or on a volume of a storage or distribution medium, is called an\n'),
  write('"aggregate" if the compilation and its resulting copyright are not\n'),
  write('used to limit the access or legal rights of the compilation\'s users\n'),
  write('beyond what the individual works permit.  Inclusion of a covered work\n'),
  write('in an aggregate does not cause this License to apply to the other\n'),
  write('parts of the aggregate.\n'),
  write('\n'),
  write('  6. Conveying Non-Source Forms.\n'),
  write('\n'),
  write('  You may convey a covered work in object code form under the terms\n'),
  write('of sections 4 and 5, provided that you also convey the\n'),
  write('machine-readable Corresponding Source under the terms of this License,\n'),
  write('in one of these ways:\n'),
  write('\n'),
  write('    a) Convey the object code in, or embodied in, a physical product\n'),
  write('    (including a physical distribution medium), accompanied by the\n'),
  write('    Corresponding Source fixed on a durable physical medium\n'),
  write('    customarily used for software interchange.\n'),
  write('\n'),
  write('    b) Convey the object code in, or embodied in, a physical product\n'),
  write('    (including a physical distribution medium), accompanied by a\n'),
  write('    written offer, valid for at least three years and valid for as\n'),
  write('    long as you offer spare parts or customer support for that product\n'),
  write('    model, to give anyone who possesses the object code either (1) a\n'),
  write('    copy of the Corresponding Source for all the software in the\n'),
  write('    product that is covered by this License, on a durable physical\n'),
  write('    medium customarily used for software interchange, for a price no\n'),
  write('    more than your reasonable cost of physically performing this\n'),
  write('    conveying of source, or (2) access to copy the\n'),
  write('    Corresponding Source from a network server at no charge.\n'),
  write('\n'),
  write('    c) Convey individual copies of the object code with a copy of the\n'),
  write('    written offer to provide the Corresponding Source.  This\n'),
  write('    alternative is allowed only occasionally and noncommercially, and\n'),
  write('    only if you received the object code with such an offer, in accord\n'),
  write('    with subsection 6b.\n'),
  write('\n'),
  write('    d) Convey the object code by offering access from a designated\n'),
  write('    place (gratis or for a charge), and offer equivalent access to the\n'),
  write('    Corresponding Source in the same way through the same place at no\n'),
  write('    further charge.  You need not require recipients to copy the\n'),
  write('    Corresponding Source along with the object code.  If the place to\n'),
  write('    copy the object code is a network server, the Corresponding Source\n'),
  write('    may be on a different server (operated by you or a third party)\n'),
  write('    that supports equivalent copying facilities, provided you maintain\n'),
  write('    clear directions next to the object code saying where to find the\n'),
  write('    Corresponding Source.  Regardless of what server hosts the\n'),
  write('    Corresponding Source, you remain obligated to ensure that it is\n'),
  write('    available for as long as needed to satisfy these requirements.\n'),
  write('\n'),
  write('    e) Convey the object code using peer-to-peer transmission, provided\n'),
  write('    you inform other peers where the object code and Corresponding\n'),
  write('    Source of the work are being offered to the general public at no\n'),
  write('    charge under subsection 6d.\n'),
  write('\n'),
  write('  A separable portion of the object code, whose source code is excluded\n'),
  write('from the Corresponding Source as a System Library, need not be\n'),
  write('included in conveying the object code work.\n'),
  write('\n'),
  write('  A "User Product" is either (1) a "consumer product", which means any\n'),
  write('tangible personal property which is normally used for personal, family,\n'),
  write('or household purposes, or (2) anything designed or sold for incorporation\n'),
  write('into a dwelling.  In determining whether a product is a consumer product,\n'),
  write('doubtful cases shall be resolved in favor of coverage.  For a particular\n'),
  write('product received by a particular user, "normally used" refers to a\n'),
  write('typical or common use of that class of product, regardless of the status\n'),
  write('of the particular user or of the way in which the particular user\n'),
  write('actually uses, or expects or is expected to use, the product.  A product\n'),
  write('is a consumer product regardless of whether the product has substantial\n'),
  write('commercial, industrial or non-consumer uses, unless such uses represent\n'),
  write('the only significant mode of use of the product.\n'),
  write('\n'),
  write('  "Installation Information" for a User Product means any methods,\n'),
  write('procedures, authorization keys, or other information required to install\n'),
  write('and execute modified versions of a covered work in that User Product from\n'),
  write('a modified version of its Corresponding Source.  The information must\n'),
  write('suffice to ensure that the continued functioning of the modified object\n'),
  write('code is in no case prevented or interfered with solely because\n'),
  write('modification has been made.\n'),
  write('\n'),
  write('  If you convey an object code work under this section in, or with, or\n'),
  write('specifically for use in, a User Product, and the conveying occurs as\n'),
  write('part of a transaction in which the right of possession and use of the\n'),
  write('User Product is transferred to the recipient in perpetuity or for a\n'),
  write('fixed term (regardless of how the transaction is characterized), the\n'),
  write('Corresponding Source conveyed under this section must be accompanied\n'),
  write('by the Installation Information.  But this requirement does not apply\n'),
  write('if neither you nor any third party retains the ability to install\n'),
  write('modified object code on the User Product (for example, the work has\n'),
  write('been installed in ROM).\n'),
  write('\n'),
  write('  The requirement to provide Installation Information does not include a\n'),
  write('requirement to continue to provide support service, warranty, or updates\n'),
  write('for a work that has been modified or installed by the recipient, or for\n'),
  write('the User Product in which it has been modified or installed.  Access to a\n'),
  write('network may be denied when the modification itself materially and\n'),
  write('adversely affects the operation of the network or violates the rules and\n'),
  write('protocols for communication across the network.\n'),
  write('\n'),
  write('  Corresponding Source conveyed, and Installation Information provided,\n'),
  write('in accord with this section must be in a format that is publicly\n'),
  write('documented (and with an implementation available to the public in\n'),
  write('source code form), and must require no special password or key for\n'),
  write('unpacking, reading or copying.\n'),
  write('\n'),
  write('  7. Additional Terms.\n'),
  write('\n'),
  write('  "Additional permissions" are terms that supplement the terms of this\n'),
  write('License by making exceptions from one or more of its conditions.\n'),
  write('Additional permissions that are applicable to the entire Program shall\n'),
  write('be treated as though they were included in this License, to the extent\n'),
  write('that they are valid under applicable law.  If additional permissions\n'),
  write('apply only to part of the Program, that part may be used separately\n'),
  write('under those permissions, but the entire Program remains governed by\n'),
  write('this License without regard to the additional permissions.\n'),
  write('\n'),
  write('  When you convey a copy of a covered work, you may at your option\n'),
  write('remove any additional permissions from that copy, or from any part of\n'),
  write('it.  (Additional permissions may be written to require their own\n'),
  write('removal in certain cases when you modify the work.)  You may place\n'),
  write('additional permissions on material, added by you to a covered work,\n'),
  write('for which you have or can give appropriate copyright permission.\n'),
  write('\n'),
  write('  Notwithstanding any other provision of this License, for material you\n'),
  write('add to a covered work, you may (if authorized by the copyright holders of\n'),
  write('that material) supplement the terms of this License with terms:\n'),
  write('\n'),
  write('    a) Disclaiming warranty or limiting liability differently from the\n'),
  write('    terms of sections 15 and 16 of this License; or\n'),
  write('\n'),
  write('    b) Requiring preservation of specified reasonable legal notices or\n'),
  write('    author attributions in that material or in the Appropriate Legal\n'),
  write('    Notices displayed by works containing it; or\n'),
  write('\n'),
  write('    c) Prohibiting misrepresentation of the origin of that material, or\n'),
  write('    requiring that modified versions of such material be marked in\n'),
  write('    reasonable ways as different from the original version; or\n'),
  write('\n'),
  write('    d) Limiting the use for publicity purposes of names of licensors or\n'),
  write('    authors of the material; or\n'),
  write('\n'),
  write('    e) Declining to grant rights under trademark law for use of some\n'),
  write('    trade names, trademarks, or service marks; or\n'),
  write('\n'),
  write('    f) Requiring indemnification of licensors and authors of that\n'),
  write('    material by anyone who conveys the material (or modified versions of\n'),
  write('    it) with contractual assumptions of liability to the recipient, for\n'),
  write('    any liability that these contractual assumptions directly impose on\n'),
  write('    those licensors and authors.\n'),
  write('\n'),
  write('  All other non-permissive additional terms are considered "further\n'),
  write('restrictions" within the meaning of section 10.  If the Program as you\n'),
  write('received it, or any part of it, contains a notice stating that it is\n'),
  write('governed by this License along with a term that is a further\n'),
  write('restriction, you may remove that term.  If a license document contains\n'),
  write('a further restriction but permits relicensing or conveying under this\n'),
  write('License, you may add to a covered work material governed by the terms\n'),
  write('of that license document, provided that the further restriction does\n'),
  write('not survive such relicensing or conveying.\n'),
  write('\n'),
  write('  If you add terms to a covered work in accord with this section, you\n'),
  write('must place, in the relevant source files, a statement of the\n'),
  write('additional terms that apply to those files, or a notice indicating\n'),
  write('where to find the applicable terms.\n'),
  write('\n'),
  write('  Additional terms, permissive or non-permissive, may be stated in the\n'),
  write('form of a separately written license, or stated as exceptions;\n'),
  write('the above requirements apply either way.\n'),
  write('\n'),
  write('  8. Termination.\n'),
  write('\n'),
  write('  You may not propagate or modify a covered work except as expressly\n'),
  write('provided under this License.  Any attempt otherwise to propagate or\n'),
  write('modify it is void, and will automatically terminate your rights under\n'),
  write('this License (including any patent licenses granted under the third\n'),
  write('paragraph of section 11).\n'),
  write('\n'),
  write('  However, if you cease all violation of this License, then your\n'),
  write('license from a particular copyright holder is reinstated (a)\n'),
  write('provisionally, unless and until the copyright holder explicitly and\n'),
  write('finally terminates your license, and (b) permanently, if the copyright\n'),
  write('holder fails to notify you of the violation by some reasonable means\n'),
  write('prior to 60 days after the cessation.\n'),
  write('\n'),
  write('  Moreover, your license from a particular copyright holder is\n'),
  write('reinstated permanently if the copyright holder notifies you of the\n'),
  write('violation by some reasonable means, this is the first time you have\n'),
  write('received notice of violation of this License (for any work) from that\n'),
  write('copyright holder, and you cure the violation prior to 30 days after\n'),
  write('your receipt of the notice.\n'),
  write('\n'),
  write('  Termination of your rights under this section does not terminate the\n'),
  write('licenses of parties who have received copies or rights from you under\n'),
  write('this License.  If your rights have been terminated and not permanently\n'),
  write('reinstated, you do not qualify to receive new licenses for the same\n'),
  write('material under section 10.\n'),
  write('\n'),
  write('  9. Acceptance Not Required for Having Copies.\n'),
  write('\n'),
  write('  You are not required to accept this License in order to receive or\n'),
  write('run a copy of the Program.  Ancillary propagation of a covered work\n'),
  write('occurring solely as a consequence of using peer-to-peer transmission\n'),
  write('to receive a copy likewise does not require acceptance.  However,\n'),
  write('nothing other than this License grants you permission to propagate or\n'),
  write('modify any covered work.  These actions infringe copyright if you do\n'),
  write('not accept this License.  Therefore, by modifying or propagating a\n'),
  write('covered work, you indicate your acceptance of this License to do so.\n'),
  write('\n'),
  write('  10. Automatic Licensing of Downstream Recipients.\n'),
  write('\n'),
  write('  Each time you convey a covered work, the recipient automatically\n'),
  write('receives a license from the original licensors, to run, modify and\n'),
  write('propagate that work, subject to this License.  You are not responsible\n'),
  write('for enforcing compliance by third parties with this License.\n'),
  write('\n'),
  write('  An "entity transaction" is a transaction transferring control of an\n'),
  write('organization, or substantially all assets of one, or subdividing an\n'),
  write('organization, or merging organizations.  If propagation of a covered\n'),
  write('work results from an entity transaction, each party to that\n'),
  write('transaction who receives a copy of the work also receives whatever\n'),
  write('licenses to the work the party\'s predecessor in interest had or could\n'),
  write('give under the previous paragraph, plus a right to possession of the\n'),
  write('Corresponding Source of the work from the predecessor in interest, if\n'),
  write('the predecessor has it or can get it with reasonable efforts.\n'),
  write('\n'),
  write('  You may not impose any further restrictions on the exercise of the\n'),
  write('rights granted or affirmed under this License.  For example, you may\n'),
  write('not impose a license fee, royalty, or other charge for exercise of\n'),
  write('rights granted under this License, and you may not initiate litigation\n'),
  write('(including a cross-claim or counterclaim in a lawsuit) alleging that\n'),
  write('any patent claim is infringed by making, using, selling, offering for\n'),
  write('sale, or importing the Program or any portion of it.\n'),
  write('\n'),
  write('  11. Patents.\n'),
  write('\n'),
  write('  A "contributor" is a copyright holder who authorizes use under this\n'),
  write('License of the Program or a work on which the Program is based.  The\n'),
  write('work thus licensed is called the contributor\'s "contributor version".\n'),
  write('\n'),
  write('  A contributor\'s "essential patent claims" are all patent claims\n'),
  write('owned or controlled by the contributor, whether already acquired or\n'),
  write('hereafter acquired, that would be infringed by some manner, permitted\n'),
  write('by this License, of making, using, or selling its contributor version,\n'),
  write('but do not include claims that would be infringed only as a\n'),
  write('consequence of further modification of the contributor version.  For\n'),
  write('purposes of this definition, "control" includes the right to grant\n'),
  write('patent sublicenses in a manner consistent with the requirements of\n'),
  write('this License.\n'),
  write('\n'),
  write('  Each contributor grants you a non-exclusive, worldwide, royalty-free\n'),
  write('patent license under the contributor\'s essential patent claims, to\n'),
  write('make, use, sell, offer for sale, import and otherwise run, modify and\n'),
  write('propagate the contents of its contributor version.\n'),
  write('\n'),
  write('  In the following three paragraphs, a "patent license" is any express\n'),
  write('agreement or commitment, however denominated, not to enforce a patent\n'),
  write('(such as an express permission to practice a patent or covenant not to\n'),
  write('sue for patent infringement).  To "grant" such a patent license to a\n'),
  write('party means to make such an agreement or commitment not to enforce a\n'),
  write('patent against the party.\n'),
  write('\n'),
  write('  If you convey a covered work, knowingly relying on a patent license,\n'),
  write('and the Corresponding Source of the work is not available for anyone\n'),
  write('to copy, free of charge and under the terms of this License, through a\n'),
  write('publicly available network server or other readily accessible means,\n'),
  write('then you must either (1) cause the Corresponding Source to be so\n'),
  write('available, or (2) arrange to deprive yourself of the benefit of the\n'),
  write('patent license for this particular work, or (3) arrange, in a manner\n'),
  write('consistent with the requirements of this License, to extend the patent\n'),
  write('license to downstream recipients.  "Knowingly relying" means you have\n'),
  write('actual knowledge that, but for the patent license, your conveying the\n'),
  write('covered work in a country, or your recipient\'s use of the covered work\n'),
  write('in a country, would infringe one or more identifiable patents in that\n'),
  write('country that you have reason to believe are valid.\n'),
  write('\n'),
  write('  If, pursuant to or in connection with a single transaction or\n'),
  write('arrangement, you convey, or propagate by procuring conveyance of, a\n'),
  write('covered work, and grant a patent license to some of the parties\n'),
  write('receiving the covered work authorizing them to use, propagate, modify\n'),
  write('or convey a specific copy of the covered work, then the patent license\n'),
  write('you grant is automatically extended to all recipients of the covered\n'),
  write('work and works based on it.\n'),
  write('\n'),
  write('  A patent license is "discriminatory" if it does not include within\n'),
  write('the scope of its coverage, prohibits the exercise of, or is\n'),
  write('conditioned on the non-exercise of one or more of the rights that are\n'),
  write('specifically granted under this License.  You may not convey a covered\n'),
  write('work if you are a party to an arrangement with a third party that is\n'),
  write('in the business of distributing software, under which you make payment\n'),
  write('to the third party based on the extent of your activity of conveying\n'),
  write('the work, and under which the third party grants, to any of the\n'),
  write('parties who would receive the covered work from you, a discriminatory\n'),
  write('patent license (a) in connection with copies of the covered work\n'),
  write('conveyed by you (or copies made from those copies), or (b) primarily\n'),
  write('for and in connection with specific products or compilations that\n'),
  write('contain the covered work, unless you entered into that arrangement,\n'),
  write('or that patent license was granted, prior to 28 March 2007.\n'),
  write('\n'),
  write('  Nothing in this License shall be construed as excluding or limiting\n'),
  write('any implied license or other defenses to infringement that may\n'),
  write('otherwise be available to you under applicable patent law.\n'),
  write('\n'),
  write('  12. No Surrender of Others\' Freedom.\n'),
  write('\n'),
  write('  If conditions are imposed on you (whether by court order, agreement or\n'),
  write('otherwise) that contradict the conditions of this License, they do not\n'),
  write('excuse you from the conditions of this License.  If you cannot convey a\n'),
  write('covered work so as to satisfy simultaneously your obligations under this\n'),
  write('License and any other pertinent obligations, then as a consequence you may\n'),
  write('not convey it at all.  For example, if you agree to terms that obligate you\n'),
  write('to collect a royalty for further conveying from those to whom you convey\n'),
  write('the Program, the only way you could satisfy both those terms and this\n'),
  write('License would be to refrain entirely from conveying the Program.\n'),
  write('\n'),
  write('  13. Remote Network Interaction; Use with the GNU General Public License.\n'),
  write('\n'),
  write('  Notwithstanding any other provision of this License, if you modify the\n'),
  write('Program, your modified version must prominently offer all users\n'),
  write('interacting with it remotely through a computer network (if your version\n'),
  write('supports such interaction) an opportunity to receive the Corresponding\n'),
  write('Source of your version by providing access to the Corresponding Source\n'),
  write('from a network server at no charge, through some standard or customary\n'),
  write('means of facilitating copying of software.  This Corresponding Source\n'),
  write('shall include the Corresponding Source for any work covered by version 3\n'),
  write('of the GNU General Public License that is incorporated pursuant to the\n'),
  write('following paragraph.\n'),
  write('\n'),
  write('  Notwithstanding any other provision of this License, you have\n'),
  write('permission to link or combine any covered work with a work licensed\n'),
  write('under version 3 of the GNU General Public License into a single\n'),
  write('combined work, and to convey the resulting work.  The terms of this\n'),
  write('License will continue to apply to the part which is the covered work,\n'),
  write('but the work with which it is combined will remain governed by version\n'),
  write('3 of the GNU General Public License.\n'),
  write('\n'),
  write('  14. Revised Versions of this License.\n'),
  write('\n'),
  write('  The Free Software Foundation may publish revised and/or new versions of\n'),
  write('the GNU Affero General Public License from time to time.  Such new versions\n'),
  write('will be similar in spirit to the present version, but may differ in detail to\n'),
  write('address new problems or concerns.\n'),
  write('\n'),
  write('  Each version is given a distinguishing version number.  If the\n'),
  write('Program specifies that a certain numbered version of the GNU Affero General\n'),
  write('Public License "or any later version" applies to it, you have the\n'),
  write('option of following the terms and conditions either of that numbered\n'),
  write('version or of any later version published by the Free Software\n'),
  write('Foundation.  If the Program does not specify a version number of the\n'),
  write('GNU Affero General Public License, you may choose any version ever published\n'),
  write('by the Free Software Foundation.\n'),
  write('\n'),
  write('  If the Program specifies that a proxy can decide which future\n'),
  write('versions of the GNU Affero General Public License can be used, that proxy\'s\n'),
  write('public statement of acceptance of a version permanently authorizes you\n'),
  write('to choose that version for the Program.\n'),
  write('\n'),
  write('  Later license versions may give you additional or different\n'),
  write('permissions.  However, no additional obligations are imposed on any\n'),
  write('author or copyright holder as a result of your choosing to follow a\n'),
  write('later version.\n'),
  write('\n'),
  write('  15. Disclaimer of Warranty.\n'),
  write('\n'),
  write('  THERE IS NO WARRANTY FOR THE PROGRAM, TO THE EXTENT PERMITTED BY\n'),
  write('APPLICABLE LAW.  EXCEPT WHEN OTHERWISE STATED IN WRITING THE COPYRIGHT\n'),
  write('HOLDERS AND/OR OTHER PARTIES PROVIDE THE PROGRAM "AS IS" WITHOUT WARRANTY\n'),
  write('OF ANY KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING, BUT NOT LIMITED TO,\n'),
  write('THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR\n'),
  write('PURPOSE.  THE ENTIRE RISK AS TO THE QUALITY AND PERFORMANCE OF THE PROGRAM\n'),
  write('IS WITH YOU.  SHOULD THE PROGRAM PROVE DEFECTIVE, YOU ASSUME THE COST OF\n'),
  write('ALL NECESSARY SERVICING, REPAIR OR CORRECTION.\n'),
  write('\n'),
  write('  16. Limitation of Liability.\n'),
  write('\n'),
  write('  IN NO EVENT UNLESS REQUIRED BY APPLICABLE LAW OR AGREED TO IN WRITING\n'),
  write('WILL ANY COPYRIGHT HOLDER, OR ANY OTHER PARTY WHO MODIFIES AND/OR CONVEYS\n'),
  write('THE PROGRAM AS PERMITTED ABOVE, BE LIABLE TO YOU FOR DAMAGES, INCLUDING ANY\n'),
  write('GENERAL, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES ARISING OUT OF THE\n'),
  write('USE OR INABILITY TO USE THE PROGRAM (INCLUDING BUT NOT LIMITED TO LOSS OF\n'),
  write('DATA OR DATA BEING RENDERED INACCURATE OR LOSSES SUSTAINED BY YOU OR THIRD\n'),
  write('PARTIES OR A FAILURE OF THE PROGRAM TO OPERATE WITH ANY OTHER PROGRAMS),\n'),
  write('EVEN IF SUCH HOLDER OR OTHER PARTY HAS BEEN ADVISED OF THE POSSIBILITY OF\n'),
  write('SUCH DAMAGES.\n'),
  write('\n'),
  write('  17. Interpretation of Sections 15 and 16.\n'),
  write('\n'),
  write('  If the disclaimer of warranty and limitation of liability provided\n'),
  write('above cannot be given local legal effect according to their terms,\n'),
  write('reviewing courts shall apply local law that most closely approximates\n'),
  write('an absolute waiver of all civil liability in connection with the\n'),
  write('Program, unless a warranty or assumption of liability accompanies a\n'),
  write('copy of the Program in return for a fee.\n'),
  write('\n'),
  write('                     END OF TERMS AND CONDITIONS\n'),
  write('\n'),
  write('            How to Apply These Terms to Your New Programs\n'),
  write('\n'),
  write('  If you develop a new program, and you want it to be of the greatest\n'),
  write('possible use to the public, the best way to achieve this is to make it\n'),
  write('free software which everyone can redistribute and change under these terms.\n'),
  write('\n'),
  write('  To do so, attach the following notices to the program.  It is safest\n'),
  write('to attach them to the start of each source file to most effectively\n'),
  write('state the exclusion of warranty; and each file should have at least\n'),
  write('the "copyright" line and a pointer to where the full notice is found.\n'),
  write('\n'),
  write('    <one line to give the program\'s name and a brief idea of what it does.>\n'),
  write('    Copyright (C) <year>  <name of author>\n'),
  write('\n'),
  write('    This program is free software: you can redistribute it and/or modify\n'),
  write('    it under the terms of the GNU Affero General Public License as published by\n'),
  write('    the Free Software Foundation, either version 3 of the License, or\n'),
  write('    (at your option) any later version.\n'),
  write('\n'),
  write('    This program is distributed in the hope that it will be useful,\n'),
  write('    but WITHOUT ANY WARRANTY; without even the implied warranty of\n'),
  write('    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the\n'),
  write('    GNU Affero General Public License for more details.\n'),
  write('\n'),
  write('    You should have received a copy of the GNU Affero General Public License\n'),
  write('    along with this program.  If not, see <https://www.gnu.org/licenses/>.\n'),
  write('\n'),
  write('Also add information on how to contact you by electronic and paper mail.\n'),
  write('\n'),
  write('  If your software can interact with users remotely through a computer\n'),
  write('network, you should also make sure that it provides a way for users to\n'),
  write('get its source.  For example, if your program is a web application, its\n'),
  write('interface could display a "Source" link that leads users to an archive\n'),
  write('of the code.  There are many ways you could offer source, and different\n'),
  write('solutions will be better for different programs; see section 13 for the\n'),
  write('specific requirements.\n'),
  write('\n'),
  write('  You should also get your employer (if you work as a programmer) or school,\n'),
  write('if any, to sign a "copyright disclaimer" for the program, if necessary.\n'),
  write('For more information on this, and how to apply and follow the GNU AGPL, see\n'),
  write('<https://www.gnu.org/licenses/>.\n').

show_warranty :-
  write('15. Disclaimer of Warranty.\n'),
  write('\n'),
  write('  THERE IS NO WARRANTY FOR THE PROGRAM, TO THE EXTENT PERMITTED BY\n'),
  write('APPLICABLE LAW.  EXCEPT WHEN OTHERWISE STATED IN WRITING THE COPYRIGHT\n'),
  write('HOLDERS AND/OR OTHER PARTIES PROVIDE THE PROGRAM "AS IS" WITHOUT WARRANTY\n'),
  write('OF ANY KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING, BUT NOT LIMITED TO,\n'),
  write('THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR\n'),
  write('PURPOSE.  THE ENTIRE RISK AS TO THE QUALITY AND PERFORMANCE OF THE PROGRAM\n'),
  write('IS WITH YOU.  SHOULD THE PROGRAM PROVE DEFECTIVE, YOU ASSUME THE COST OF\n'),
  write('ALL NECESSARY SERVICING, REPAIR OR CORRECTION.\n'),
  write('\n'),
  write('  16. Limitation of Liability.\n'),
  write('\n'),
  write('  IN NO EVENT UNLESS REQUIRED BY APPLICABLE LAW OR AGREED TO IN WRITING\n'),
  write('WILL ANY COPYRIGHT HOLDER, OR ANY OTHER PARTY WHO MODIFIES AND/OR CONVEYS\n'),
  write('THE PROGRAM AS PERMITTED ABOVE, BE LIABLE TO YOU FOR DAMAGES, INCLUDING ANY\n'),
  write('GENERAL, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES ARISING OUT OF THE\n'),
  write('USE OR INABILITY TO USE THE PROGRAM (INCLUDING BUT NOT LIMITED TO LOSS OF\n'),
  write('DATA OR DATA BEING RENDERED INACCURATE OR LOSSES SUSTAINED BY YOU OR THIRD\n'),
  write('PARTIES OR A FAILURE OF THE PROGRAM TO OPERATE WITH ANY OTHER PROGRAMS),\n'),
  write('EVEN IF SUCH HOLDER OR OTHER PARTY HAS BEEN ADVISED OF THE POSSIBILITY OF\n'),
  write('SUCH DAMAGES.\n'),
  write('\n').


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% Startup %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

common_main :-
  write('\
Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>\n\
Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)\n\
this program is free software, covered by the GNU Affero General Public License, version 3 only,\n\
and you are welcome to change it and/or distribute copies of it\n\
under certain conditions.\n\
Type "copying" to see the conditions.\n\
There is ABSOLUTELY NO WARRANTY for this program.\n\
Type "warranty" for details.\n'),
  main_loop.
