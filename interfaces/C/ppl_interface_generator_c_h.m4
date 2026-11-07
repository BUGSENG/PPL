m4_define(`dnl', `m4_dnl')`'dnl
m4_divert(-1)

dnl This m4 file generates the file ppl_c_domains.h
dnl using the code in ppl_interface_generator_c_h_code.m4.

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

dnl Include files defining macros that generate the non-fixed part.
m4_include(`ppl_interface_generator_c_h_code.m4')
m4_include(`ppl_interface_generator_c_procedure_generators.m4')

dnl m4_one_class_code(Class)
m4_pushdef(`m4_one_class_code', `dnl
PPL_TYPE_DECLARATION(m4_interface_class$1)
')

dnl -----------------------------------------------------------------
dnl Output conversion declarations for all the classes.
dnl -----------------------------------------------------------------
m4_divert`'dnl
/*C interface code: header file.
m4_include(`ppl_interface_generator_copyright')dnl
*/

m4_all_code`'dnl
m4_divert(-1)
m4_popdef(`m4_one_class_code')

dnl Ensure any schematic procedure macro that is not defined
dnl in the code file outputs a warning message.
m4_define(`m4_default_code', `m4_dumpdef($1`'_code)')
dnl m4_pre_all_classes_code
m4_define(`m4_pre_extra_class_code', `
/*! \interface ppl_`'m4_interface_class$1`'_tag
  \brief Types and functions for ppl_`'m4_interface_class$1`'_tag

  See \ref C_Generated_Domain_Operations for shared result and argument contracts.
*/
/*! \name Domain Operations */
/*@{*/

')

dnl m4_post_extra_class_code(Class, CPP_Class, Class_Kind)
dnl Postfix extra code for each class.
m4_define(`m4_post_extra_class_code', `dnl
/*@}*/ /* Domain Operations */
PPL_DECLARE_AND_DOCUMENT_IO_FUNCTIONS(m4_interface_class$1)

/* End of Functions Related to ppl_`'m4_interface_class$1`'_tag */
')

m4_divert`'dnl
m4_all_code`'dnl
dnl
dnl End of file generation.
