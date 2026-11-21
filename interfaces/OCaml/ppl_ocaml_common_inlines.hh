/* Domain-independent part of the OCaml interface: inline functions.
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

#ifndef PPL_ppl_ocaml_common_inlines_hh
#define PPL_ppl_ocaml_common_inlines_hh 1

namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace OCaml {

/** @satisfies PPL-SPEC-001693 Selects the native custom block of an owner or view. */
inline value
ocaml_domain_native_block(value domain) {
  if (Tag_val(domain) == Custom_tag) return domain;
  return Field(domain, 0);
}

/** @satisfies PPL-SPEC-001693 Checks retained owner generations before native access. */
inline void
check_ocaml_domain_view(value domain) {
  if (Tag_val(domain) == Custom_tag || Wosize_val(domain) == 2) return;
  value owner = Field(domain, 1);
  if (Field(domain, 2) == Val_unit
      || Field(domain, 2) != Field(owner, 1)) {
    throw_invalid_ocaml_domain_view();
  }
}

/*!
  @satisfies PPL-SPEC-001692
*/
template <typename U_Int>
inline U_Int
value_to_unsigned(value v) {
  static_assert(std::numeric_limits<U_Int>::is_integer
                && !std::numeric_limits<U_Int>::is_signed,
                "value_to_unsigned requires an unsigned integer type");
  if (!Is_long(v)) {
    const char* what = "PPL OCaml interface invalid argument error:\n"
      "argument is not an integer (expecting a non-negative integer).";
    throw_ocaml_unsigned_argument_error(what);
  }
  intnat vv = Long_val(v);
  if (vv < 0) {
    const char* what = "PPL OCaml interface invalid argument error:\n"
      "argument is negative (expecting a non-negative integer).";
    throw_ocaml_unsigned_argument_error(what);
  }
  const U_Int u_max = std::numeric_limits<U_Int>::max();
  if (static_cast<uintnat>(vv) > u_max) {
    const char* what = "PPL OCaml interface invalid argument:\n"
      "argument value is too big (expecting a smaller non-negative integer).";
    throw_ocaml_unsigned_argument_error(what);
  }
  return static_cast<U_Int>(vv);
}

/*!
  @satisfies PPL-SPEC-001692
*/
inline dimension_type
value_to_ppl_dimension(value v) {
  return value_to_unsigned<dimension_type>(v);
}

/*!
  @satisfies PPL-SPEC-001692
*/
inline value
ppl_dimension_to_value(dimension_type dim) {
  if (dim > static_cast<uintnat>(Max_long)) {
    throw std::invalid_argument("PPL OCaml interface invalid argument:\n"
                               "dimension is too big for an OCaml integer.");
  }
  return Val_long(dim);
}

/*!
  @satisfies PPL-SPEC-001692
*/
inline Variable
build_ppl_Variable(value caml_var) {
  return Variable(value_to_ppl_dimension(caml_var));
}

} // namespace OCaml

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_ppl_ocaml_common_inlines_hh)
