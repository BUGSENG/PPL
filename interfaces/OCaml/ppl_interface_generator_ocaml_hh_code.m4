dnl Used by ppl_interfaces_generator_ocaml_hh_files.m4
dnl for generating the access code for the OCaml interface.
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

m4_define(`m4_access_class_code',
`dnl
namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace OCaml {

//! Give access to the embedded @CLASS@* in \p v.
inline @CPP_CLASS@*
p_@CLASS@_val(value v) {
  check_ocaml_domain_view(v);
  return unmark(*reinterpret_cast<@CPP_CLASS@**>(
                  Data_custom_val(ocaml_domain_native_block(v))));
}

//! Give access to the embedded @CLASS@* in \p v.
inline @CPP_CLASS@*&
actual_p_@CLASS@_val(value v) {
  return *reinterpret_cast<@CPP_CLASS@**>(
            Data_custom_val(ocaml_domain_native_block(v)));
}

/** @satisfies PPL-SPEC-001693 Deletes owned domain pointers and preserves borrowed storage. */
inline void
custom_@CLASS@_finalize(value v) {
  // A custom finalizer receives the native custom block.
  auto* pointer = *reinterpret_cast<@CPP_CLASS@**>(Data_custom_val(v));
  if (!marked(pointer)) delete pointer;
}

/** @satisfies PPL-SPEC-001693 Allocates the complete managed owner before native construction. */
inline value
allocate_owned_@CLASS@() {
  extern struct custom_operations @CLASS@_custom_operations;
  return allocate_owned_ocaml_domain(&@CLASS@_custom_operations,
                                     static_cast<const @CPP_CLASS@*>(nullptr));
}

} // namespace OCaml

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library

')
