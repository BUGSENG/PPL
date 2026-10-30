m4_divert(-1)

dnl This m4 file defines the list of procedures
dnl for the OCaml interface; this includes:
dnl - the list in the imported file and any OCaml specific procedures.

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

dnl Include the language independent macros.
m4_include(`ppl_interface_generator_common_procedure_generators.m4')
m4_include(`ppl_interface_generator_common.m4')
m4_include(`ppl_interface_generator_common_dat.m4')

dnl
dnl m4_procedure_list
dnl This class extends the m4_common_procedure_list
dnl and all procedures common to the all the interfaces should go there.
dnl
dnl Note that the code for the schema "<name>_code" must be defined
dnl in the ppl_interface_generator_*_code.m4 file.
dnl The <name> must be exactly as written here.
dnl

dnl Ranking results need their Polyhedron interface for inspection/deletion.
m4_define(`m4_requires_polyhedron',
          `m4_ifelse(m4_get_interface_name_counter(`Polyhedron'), `', `-all')')

m4_define(`m4_procedure_list',
  `m4_echo_unquoted(ppl_new_@CLASS@_iterator +pointset_powerset,
`m4_common_procedure_list',
ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@ +simple,
ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@ +simple,
ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@ +simple m4_requires_polyhedron,
ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@ +simple m4_requires_polyhedron,
ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2 +simple,
ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2 +simple,
ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2 +simple m4_requires_polyhedron,
ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2 +simple m4_requires_polyhedron,
)
')

