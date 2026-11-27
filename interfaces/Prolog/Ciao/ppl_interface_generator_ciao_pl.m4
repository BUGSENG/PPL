m4_define(`dnl', `m4_dnl')`'dnl
m4_divert(-1)

dnl This m4 file generates the file ppl_ciao.pl.

dnl Copyright (C) 2001-2010 Roberto Bagnara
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
dnl site: https://bugseng.com/ppl .

m4_include(`ppl_interface_generator_prolog_systems.m4')

m4_divert`'dnl
/* Ciao Prolog interface: Ciao Prolog part.
m4_include(`ppl_interface_generator_copyright')dnl
*/

:- module(_, [
m4_divert(1)dnl
], [assertions, basicmodes, regtypes, foreign_interface]).

m4_divert(2)dnl
:- extra_linker_opts('-L.libs').
:- extra_linker_opts('-L`'m4_ciao_library_dir').
m4_ifelse(m4_ciao_needs_rpath, yes, `m4_divert(2)', `m4_divert(-1)')dnl
:- extra_linker_opts('-Wl,-rpath,`'m4_ciao_library_dir').
m4_divert(2)dnl
m4_ifelse(m4_ciao_module_install_name, , `m4_divert(-1)', `m4_divert(2)')dnl
:- extra_linker_opts('-Wl,-install_name,`'m4_ciao_module_install_name').
m4_divert(2)dnl
:- use_foreign_library(ppl_ciao).

m4_divert`'dnl
m4_define(`m4_expanded_procedure_schema', `m4_ifelse($4, 0, , `COMMA
')	  $1/$2')dnl
m4_patsubst(ppl_prolog_sys_code, COMMA, `,')`'dnl
m4_undivert(1)`'dnl
m4_divert`'dnl
m4_define(`check_fail', `m4_ifelse(m4_index($1, nofail), -1, failok, nofail)')
m4_define(`term', `Term$1')dnl
m4_define(`anyterm', `any_term')dnl
m4_define(`interm', `in(Term$1)')dnl
dnl The internal success-result wrappers must not collide with public
dnl predicates ending in _2, such as the two-polyhedron termination tests.
m4_define(`m4_expanded_procedure_schema', `m4_ifelse(check_fail($3), nofail,
  `:- trust pred $1`'m4_ifelse(`$2', 0, ,(`'m4_term_sequence($2, `interm'))
          :: `'m4_term_sequence($2, `anyterm', ` *')) +  foreign.

',
  `:- trust pred $1_ciao_foreign(`'m4_term_sequence($2, `interm')`'m4_ifelse(`$2', 0, `go(Success)', `, go(Success)'))
          :: `'m4_term_sequence($2, `anyterm', ` *')`'m4_ifelse(`$2', 0, ` c_int', ` * c_int')
  + (returns(Success), foreign($1)).

$1`'m4_ifelse(`$2', 0, ,`(m4_term_sequence($2, `term'))') :-
   $1_ciao_foreign(`'m4_term_sequence($2, `term')`'m4_ifelse(`$2', 0, `1', `, 1')).

')')dnl
ppl_prolog_sys_code`'dnl
m4_undivert(2)dnl
dnl
dnl End of file generation.
