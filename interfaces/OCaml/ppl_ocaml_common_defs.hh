/* Domain-independent part of the OCaml interface: declarations.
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

#ifndef PPL_ppl_ocaml_common_defs_hh
#define PPL_ppl_ocaml_common_defs_hh 1

#include "ppl.hh"
#include "interfaced_polyhedra.hh"
#include "interfaced_boxes.hh"
#include "marked_pointers.hh"

// Note: throw exception if the error is at the OCaml interface level.
#define PPL_OCAML_UNEXPECTED \
  throw std::runtime_error("PPL OCaml interface internal error")
#define PPL_OCAML_UNEXPECTED_MSG(msg) \
  throw std::runtime_error("PPL OCaml interface internal error:\n" msg)


// OCaml include files.
extern "C" {

#define CAML_NAME_SPACE
#include "caml/mlvalues.h"
#include "caml/memory.h"
#include "caml/custom.h"
#include "caml/fail.h"
#include "caml/callback.h"
#include "caml/alloc.h"
#include "zarith.h"
#undef CAML_NAME_SPACE

} // extern "C"

#include <initializer_list>
#include <cstring>
#include <utility>

namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace OCaml {

inline value ocaml_domain_native_block(value domain);
inline void check_ocaml_domain_view(value domain);
[[noreturn]] void throw_invalid_ocaml_domain_view();
[[noreturn]] void throw_ocaml_unsigned_argument_error(const char* message);
value ocaml_powerset_token(value owner);
value wrap_ocaml_domain_view(value native, value owner, value token,
                             bool read_only);
void require_ocaml_iterator_owner(value iterator, value owner);
void prepare_ocaml_domain_call(unsigned writable, bool stable,
                               std::initializer_list<value> domains);

/** @satisfies PPL-SPEC-001693 Initializes native custom data before publication. */
template <typename Domain>
inline value
allocate_native_ocaml_owner(struct custom_operations* operations) {
  value native = caml_alloc_custom(operations, sizeof(Domain*), 0, 1);
  *reinterpret_cast<Domain**>(Data_custom_val(native)) = nullptr;
  return native;
}

/** @satisfies PPL-SPEC-001693 Allocates a complete single-block native owner. */
template <typename Domain>
inline value
allocate_owned_ocaml_domain(struct custom_operations* operations, const Domain*) {
  return allocate_native_ocaml_owner<Domain>(operations);
}

/** @satisfies PPL-SPEC-001693 Roots the native slot while allocating its scanned powerset owner. */
template <typename Domain>
inline value
allocate_owned_ocaml_domain(struct custom_operations* operations,
                            const Pointset_Powerset<Domain>*) {
  CAMLparam0();
  CAMLlocal1(native);
  native = allocate_native_ocaml_owner<Pointset_Powerset<Domain>>(operations);
  value owner = caml_alloc_small(2, 0);
  Field(owner, 0) = native;
  Field(owner, 1) = Val_unit;
  CAMLreturn(owner);
}

template <typename U_Int>
U_Int value_to_unsigned(value v);

value
ppl_dimension_to_value(dimension_type dim);

dimension_type
value_to_ppl_dimension(value dim);

Variable
build_ppl_Variable(value var);

/*! @satisfies PPL-SPEC-001731 */
Degenerate_Element
build_ppl_Degenerate_Element(value de);

/*! @satisfies PPL-SPEC-001731 */
Complexity_Class
build_ppl_Complexity_Class(value cc);

Relation_Symbol
build_ppl_relsym(value caml_relsym);

/*! @satisfies PPL-SPEC-001731 */
Bounded_Integer_Type_Overflow
build_ppl_bounded_integer_type_overflow(value caml_oflow);

/*! @satisfies PPL-SPEC-001731 */
Bounded_Integer_Type_Representation
build_ppl_bounded_integer_type_representation(value caml_rep);

/*! @satisfies PPL-SPEC-001731 */
Bounded_Integer_Type_Width
build_ppl_bounded_integer_type_width(value caml_width);

/** @satisfies PPL-SPEC-001692 Preserves the exchanged mathematical value. */
Coefficient
build_ppl_Coefficient(value coeff);

Variable
build_ppl_Variable(value caml_var);

Variables_Set
build_ppl_Variables_Set(value caml_vset);

/** @satisfies PPL-SPEC-001692 Preserves the exchanged mathematical value. */
Linear_Expression
build_ppl_Linear_Expression(value e);

/** @satisfies PPL-SPEC-001692 Preserves the exchanged mathematical value. */
Constraint
build_ppl_Constraint(value c);

/** @satisfies PPL-SPEC-001692 Preserves the exchanged mathematical value. */
Congruence
build_ppl_Congruence(value c);

/** @satisfies PPL-SPEC-001692 Preserves the exchanged mathematical value. */
Generator
build_ppl_Generator(value g);

/** @satisfies PPL-SPEC-001692 Preserves the exchanged mathematical value. */
Grid_Generator
build_ppl_Grid_Generator(value gg);

Constraint_System
build_ppl_Constraint_System(value cl);

Congruence_System
build_ppl_Congruence_System(value cgl);

Generator_System
build_ppl_Generator_System(value gl);

Grid_Generator_System
build_ppl_Grid_Generator_System(value ggs);

value
build_ocaml_poly_con_relation(Poly_Con_Relation& r);

value
build_ocaml_poly_gen_relation(Poly_Gen_Relation& r);

/** @satisfies PPL-SPEC-001692 Preserves the exchanged mathematical value. */
value
build_ocaml_coefficient(const Coefficient& c);

/** @satisfies PPL-SPEC-001692 Preserves the exchanged mathematical value. */
value
build_ocaml_constraint(const Constraint& c);

/** @satisfies PPL-SPEC-001692 Preserves the exchanged mathematical value. */
value
build_ocaml_congruence(const Congruence& cg);

/** @satisfies PPL-SPEC-001692 Preserves the exchanged mathematical value. */
value
build_ocaml_generator(const Generator& g);

value
build_ocaml_constraint_system(const Constraint_System& cs);

value
build_ocaml_congruence_system(const Congruence_System& cgs);

/** @satisfies PPL-SPEC-001692 Preserves the exchanged mathematical value. */
value
build_ocaml_grid_generator(const Grid_Generator& gg);

value
build_ocaml_generator_system(const Generator_System& gs);

value
build_ocaml_grid_generator_system(const Grid_Generator_System& ggs);

/*! @satisfies PPL-SPEC-001694 */
class timeout_exception
  : public Parma_Polyhedra_Library::Throwable {
public:
  /*! @satisfies PPL-SPEC-001694 */
  void throw_me() const {
    throw *this;
  }
  /*! @satisfies PPL-SPEC-001694 */
  int priority() const {
    return 0;
  }
};

/*! @satisfies PPL-SPEC-001694 */
class deterministic_timeout_exception
  : public Parma_Polyhedra_Library::Throwable {
public:
  /*! @satisfies PPL-SPEC-001694 */
  void throw_me() const {
    throw *this;
  }
  /*! @satisfies PPL-SPEC-001694 */
  int priority() const {
    return 0;
  }
};

void reset_timeout();

void reset_deterministic_timeout();

} // namespace OCaml

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library

/** @satisfies PPL-SPEC-001694 Contains and translates supported native exceptions. */
#define CATCH_ALL                                                       \
catch(std::bad_alloc&) {                                                \
  caml_raise_out_of_memory();                                           \
}                                                                       \
catch(std::invalid_argument& e) {                                       \
  caml_invalid_argument(const_cast<char*>(e.what()));                   \
}                                                                       \
catch(std::overflow_error& e) {                                         \
  caml_raise_with_string(*caml_named_value("PPL_arithmetic_overflow"),  \
                         (const_cast<char*>(e.what())));                \
}                                                                       \
catch(std::domain_error& e) {                                   \
  caml_raise_with_string(*caml_named_value("PPL_domain_error"),  \
                         (const_cast<char*>(e.what())));                \
}                                                                       \
catch(std::length_error& e) {                                   \
  caml_raise_with_string(*caml_named_value("PPL_length_error"),  \
                         (const_cast<char*>(e.what())));                \
}                                                                       \
catch(std::logic_error& e) {                                            \
  caml_raise_with_string(*caml_named_value("PPL_logic_error"),          \
                         (const_cast<char*>(e.what())));                \
}                                                                       \
catch(std::runtime_error& e) {                                          \
  caml_raise_with_string(*caml_named_value("PPL_internal_error"),       \
                         (const_cast<char*>(e.what())));                \
}                                                                       \
catch(std::exception& e) {                                              \
  caml_raise_with_string(*caml_named_value("PPL_unknown_standard_exception"), \
                         (const_cast<char*>(e.what())));                \
}                                                                       \
catch(timeout_exception&) {                                             \
  reset_timeout();                                                      \
  caml_raise_constant(*caml_named_value("PPL_timeout_exception"));      \
}                                                                       \
catch(deterministic_timeout_exception&) {                               \
  reset_deterministic_timeout();                                        \
  caml_raise_constant(*caml_named_value("PPL_timeout_exception"));      \
}                                                                       \
catch(...) {                                                            \
  caml_raise_with_string(*caml_named_value("PPL_unexpected_error"),       \
                        "Unexpected non-standard C++ exception");         \
}

#include "ppl_ocaml_common_inlines.hh"

#endif // !defined(PPL_ppl_prolog_common_defs_hh)
