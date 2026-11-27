dnl  -*- C++ -*-
m4_divert(-1)

This m4 file contains the program implementation code for generating the
files ppl_ocaml_DOMAIN.cc for each interface domain DOMAIN
in ppl_interface instantiations.m4.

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

dnl No code is needed for these procedure schemas in the OCaml interface.
dnl
m4_define(`ppl_delete_@CLASS@_code', `')
m4_define(`ppl_delete_@CLASS@_iterator_code', `')

dnl There is no code at present for these procedures in the OCaml interface.
dnl Remove the macro if its definition is added.

m4_define(`m4_custom_operations_class_code',
`dnl

namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace OCaml {

struct custom_operations m4_current_interface`'_custom_operations = {
  "com.bugseng.ppl" "." PPL_VERSION "." "m4_current_interface"|COMMA|
  custom_`'m4_current_interface`'_finalize|COMMA|
  custom_compare_default|COMMA|
  custom_hash_default|COMMA|
  custom_serialize_default|COMMA|
  custom_deserialize_default|COMMA|
  custom_compare_ext_default
};

} // namespace OCaml

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension_code',
`dnl
extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(value d, value caml_de) {
  CAMLparam0();
  PPL_OCAML_TRY {
    const dimension_type dd = value_to_ppl_dimension(d);
    const Degenerate_Element ppl_de = build_ppl_Degenerate_Element(caml_de);
    // No managed allocation follows: the completed owner needs no local root.
    value result = allocate_owned_@CLASS@();
    actual_p_@CLASS@_val(result) = new @TOPOLOGY@@CPP_CLASS@(dd, ppl_de);
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_code',
`dnl
extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s(value cl) {
  value result = Val_unit;
  CAMLparam2(cl, result);
  PPL_OCAML_TRY {
    result = allocate_owned_@CLASS@();
    @!BUILD_REPRESENT@_System cs = build_ppl_@!BUILD_REPRESENT@_System(cl);
    actual_p_@CLASS@_val(result) = new @TOPOLOGY@@CPP_CLASS@(cs);
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_relation_with_@RELATION_REPRESENT@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_relation_with_@RELATION_REPRESENT@(value ph, value c) {
  CAMLparam2(ph, c);
  PPL_OCAML_TRY {
    const @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    @!RELATION_REPRESENT@ ppl_c = build_ppl_@!RELATION_REPRESENT@(c);
    prepare_ocaml_domain_call(0, false, {ph});
    Poly_@!A_RELATION_REPRESENT@_Relation r = pph.relation_with(ppl_c);
    CAMLreturn(build_ocaml_poly_@A_RELATION_REPRESENT@_relation(r));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@DIMENSION@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@DIMENSION@(value ph) {
  CAMLparam1(ph);
  PPL_OCAML_TRY {
    const @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(0, std::strcmp("@DIMENSION@", "space_dimension") == 0, {ph});
    dimension_type d = pph.@DIMENSION@();
    CAMLreturn(ppl_dimension_to_value(d));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@HAS_PROPERTY@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@HAS_PROPERTY@(value ph) {
  CAMLparam1(ph);
  PPL_OCAML_TRY {
    const @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(0, std::strcmp("@HAS_PROPERTY@", "size") == 0, {ph});
    CAMLreturn(Val_bool(pph.@HAS_PROPERTY@()));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@SIMPLIFY@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@SIMPLIFY@(value ph) {
  CAMLparam1(ph);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.@SIMPLIFY@();
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_bounds_from_@ABOVEBELOW@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_bounds_from_@ABOVEBELOW@(value ph, value le) {
  CAMLparam2(ph, le);
  PPL_OCAML_TRY {
    const @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    Linear_Expression ple = build_ppl_Linear_Expression(le);
    prepare_ocaml_domain_call(0, false, {ph});
    CAMLreturn(Val_bool(pph.bounds_from_@ABOVEBELOW@(ple)));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_add_@CLASS_REPRESENT@(value ph, value c) {
  CAMLparam2(ph, c);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    @!CLASS_REPRESENT@ pc = build_ppl_@!CLASS_REPRESENT@(c);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.add_@CLASS_REPRESENT@(pc);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@s_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_add_@CLASS_REPRESENT@s(value ph, value cs) {
  CAMLparam2(ph, cs);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    @!CLASS_REPRESENT@_System pcs = build_ppl_@!CLASS_REPRESENT@_System(cs);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.add_@CLASS_REPRESENT@s(std::move(pcs));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_refine_with_@REFINE_REPRESENT@(value ph, value c) {
  CAMLparam2(ph, c);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    @!REFINE_REPRESENT@ pc = build_ppl_@!REFINE_REPRESENT@(c);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.refine_with_@REFINE_REPRESENT@(pc);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s(value ph, value cs) {
  CAMLparam2(ph, cs);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    @!REFINE_REPRESENT@_System pcs = build_ppl_@!REFINE_REPRESENT@_System(cs);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.refine_with_@REFINE_REPRESENT@s(pcs);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@COMPARISON@_@CLASS@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@COMPARISON@_@CLASS@(value ph1, value ph2) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
    const @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    prepare_ocaml_domain_call(0, false, {ph1, ph2});
    CAMLreturn(Val_bool(pph1.@COMPARISON@(pph2)));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_equals_@CLASS@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_equals_@CLASS@(value ph1, value ph2) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
    const @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    prepare_ocaml_domain_call(0, false, {ph1, ph2});
    CAMLreturn(Val_bool(pph1 == pph2));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@BINOP@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@BINOP@(value ph1, value ph2) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    pph1.@BINOP@(pph2);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_positive_time_elapse_assign_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_positive_time_elapse_assign(value ph1, value ph2) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
    if (Interfaces::is_necessarily_closed_for_interfaces
          (*p_Polyhedron_val(ph1))) {
      C_Polyhedron& xx
        = static_cast<C_Polyhedron&>(*p_Polyhedron_val(ph1));
      const C_Polyhedron& yy
        = static_cast<const C_Polyhedron&>(*p_Polyhedron_val(ph2));
      prepare_ocaml_domain_call(1, false, {ph1, ph2});
      xx.positive_time_elapse_assign(yy);
    }
    else {
      NNC_Polyhedron& xx
        = static_cast<NNC_Polyhedron&>(*p_Polyhedron_val(ph1));
      const NNC_Polyhedron& yy
        = static_cast<const NNC_Polyhedron&>(*p_Polyhedron_val(ph2));
      prepare_ocaml_domain_call(1, false, {ph1, ph2});
      xx.positive_time_elapse_assign(yy);
    }
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_simplify_using_context_assign_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_simplify_using_context_assign(value ph1, value ph2) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    CAMLreturn(Val_bool(pph1.simplify_using_context_assign(pph2)));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@
(value ph, value d) {
  CAMLparam2(ph, d);
  PPL_OCAML_TRY {
    const dimension_type dd = value_to_ppl_dimension(d);
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.add_space_dimensions_@EMBEDPROJECT@(dd);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_remove_space_dimensions_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_remove_space_dimensions(value ph, value caml_vset) {
  CAMLparam2(ph, caml_vset);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.remove_space_dimensions(build_ppl_Variables_Set(caml_vset));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_remove_higher_space_dimensions_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_remove_higher_space_dimensions(value ph, value d) {
  CAMLparam2(ph, d);
  PPL_OCAML_TRY {
    const dimension_type dd = value_to_ppl_dimension(d);
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.remove_higher_space_dimensions(dd);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_fold_space_dimensions_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_fold_space_dimensions
(value ph, value caml_vset, value caml_dim) {
  CAMLparam1(ph);
  PPL_OCAML_TRY {
    const dimension_type ppl_dim = Int_val(caml_dim);
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    Variables_Set ppl_vset;
    if (Int_val(caml_vset) == 0)
      CAMLreturn(Val_unit);
    while (true) {
      ppl_vset.insert(Int_val(Field(caml_vset, 0)));
      if (Int_val(Field(caml_vset, 1)) == 0)
        break;
      caml_vset = Field(caml_vset, 1);
    }
    prepare_ocaml_domain_call(1, false, {ph});
    pph.fold_space_dimensions(ppl_vset, Variable(ppl_dim));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_map_space_dimensions_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_map_space_dimensions(value ph, value caml_mapped_dims) {
  CAMLparam2(ph, caml_mapped_dims);
  CAMLlocal1(head);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    Partial_Function pfunc;
    while (caml_mapped_dims != Val_emptylist) {
      head = Field(caml_mapped_dims, 0);
      const dimension_type domain_dim = value_to_ppl_dimension(Field(head, 0));
      const dimension_type codomain_dim = value_to_ppl_dimension(Field(head, 1));
      pfunc.insert(domain_dim, codomain_dim);
      caml_mapped_dims = Field(caml_mapped_dims, 1);
    }
    prepare_ocaml_domain_call(1, false, {ph});
    pph.map_space_dimensions(pfunc);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')


m4_define(`ppl_@CLASS@_expand_space_dimension_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_expand_space_dimension
(value ph, value var_index, value m) {
  CAMLparam3(ph, var_index, m);
  PPL_OCAML_TRY {
    const Variable var = build_ppl_Variable(var_index);
    const dimension_type c_m = value_to_ppl_dimension(m);
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.expand_space_dimension(var, c_m);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_drop_some_non_integer_points
(value ph, value caml_cc) {
  CAMLparam1(ph);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    const Complexity_Class ppl_cc = build_ppl_Complexity_Class(caml_cc);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.drop_some_non_integer_points(ppl_cc);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_2_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_drop_some_non_integer_points_2
(value ph, value caml_vset, value caml_cc) {
  CAMLparam1(ph);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    Variables_Set ppl_vset;
    if (Int_val(caml_vset) == 0)
      CAMLreturn(Val_unit);
    while (true) {
      ppl_vset.insert(Int_val(Field(caml_vset, 0)));
      if (Int_val(Field(caml_vset, 1)) == 0)
        break;
      caml_vset = Field(caml_vset, 1);
    }
    const Complexity_Class ppl_cc = build_ppl_Complexity_Class(caml_cc);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.drop_some_non_integer_points(ppl_vset, ppl_cc);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_get_@CLASS_REPRESENT@s_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_get_@CLASS_REPRESENT@s(value ph) {
  CAMLparam1(ph);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(0, false, {ph});
    CAMLreturn(build_ocaml_@CLASS_REPRESENT@_system(pph.@CLASS_REPRESENT@s()));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s(value ph) {
  CAMLparam1(ph);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(0, false, {ph});
    CAMLreturn(build_ocaml_@CLASS_REPRESENT@_system(pph.minimized_@CLASS_REPRESENT@s()));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_constrains_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_constrains(value ph, value var) {
  CAMLparam2(ph, var);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(0, false, {ph});
    CAMLreturn(Val_bool(pph.constrains(build_ppl_Variable(var))));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimension_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_unconstrain_space_dimension(value ph, value var) {
  CAMLparam2(ph, var);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.unconstrain(build_ppl_Variable(var));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimensions_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_unconstrain_space_dimensions(value ph, value caml_vset) {
  CAMLparam2(ph, caml_vset);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.unconstrain(build_ppl_Variables_Set(caml_vset));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_bounded_@AFFIMAGE@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_bounded_@AFFIMAGE@(value ph, value var, value lb_expr,
				    value ub_expr, value coeff) {
  CAMLparam5(ph, var, lb_expr, ub_expr, coeff);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.bounded_@AFFIMAGE@(build_ppl_Variable(var),
                           build_ppl_Linear_Expression(lb_expr),
                           build_ppl_Linear_Expression(ub_expr),
                           build_ppl_Coefficient(coeff));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@AFFIMAGE@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@AFFIMAGE@
(value ph, value var, value expr, value coeff) {
  CAMLparam4(ph, var, expr, coeff);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    build_ppl_Linear_Expression(expr);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.@AFFIMAGE@(build_ppl_Variable(var),
                   build_ppl_Linear_Expression(expr),
                   build_ppl_Coefficient(coeff));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_generalized_@AFFIMAGE@1
(value ph, value le1, value rel_sym, value le2) {
  CAMLparam4(ph, le1, rel_sym, le2);
  PPL_OCAML_TRY {
    build_ppl_relsym(rel_sym);
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.generalized_@AFFIMAGE@(build_ppl_Linear_Expression(le1),
                               build_ppl_relsym(rel_sym),
                               build_ppl_Linear_Expression(le2));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_generalized_@AFFIMAGE@2
(value ph, value int_val, value rel_sym, value le, value caml_coeff) {
  CAMLparam5(ph, int_val, rel_sym, le, caml_coeff);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.generalized_@AFFIMAGE@(build_ppl_Variable(int_val),
                               build_ppl_relsym(rel_sym),
                               build_ppl_Linear_Expression(le),
                               build_ppl_Coefficient(caml_coeff));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_generalized_@AFFIMAGE@1_with_congruence
(value ph, value int_val, value rel_sym, value le,
 value caml_coeff, value caml_modulus) {
  CAMLparam5(ph, int_val, rel_sym, le, caml_coeff);
  CAMLxparam1(caml_modulus);
  PPL_OCAML_TRY {
    build_ppl_relsym(rel_sym);
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.generalized_@AFFIMAGE@(build_ppl_Variable(int_val),
                               build_ppl_relsym(rel_sym),
                               build_ppl_Linear_Expression(le),
                               build_ppl_Coefficient(caml_coeff),
                               build_ppl_Coefficient(caml_modulus));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
CAMLprim value
ppl_@CLASS@_generalized_@AFFIMAGE@1_with_congruence_bytecode
(value* argv, int /*argn*/) {
  return ppl_@CLASS@_generalized_@AFFIMAGE@1_with_congruence
    (argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_generalized_@AFFIMAGE@1_lhs_rhs_with_congruence
(value ph, value le1, value rel_sym, value le2, value caml_modulus) {
  CAMLparam5(ph, le1, rel_sym, le2, caml_modulus);
  PPL_OCAML_TRY {
    build_ppl_relsym(rel_sym);
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.generalized_@AFFIMAGE@(build_ppl_Linear_Expression(le1),
                             build_ppl_relsym(rel_sym),
                             build_ppl_Linear_Expression(le2),
                             build_ppl_Coefficient(caml_modulus));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@WIDEN@_widening_assign(value ph1, value ph2) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    pph1.@WIDEN@_widening_assign(pph2);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')


m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens
(value ph1, value ph2, value tokens) {
  CAMLparam3(ph1, ph2, tokens);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    unsigned u_tokens = value_to_unsigned<unsigned>(tokens);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    pph1.@WIDEN@_widening_assign(pph2, &u_tokens);
    CAMLreturn(Val_long(u_tokens));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_widening_assign_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_widening_assign(value ph1, value ph2) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    pph1.widening_assign(pph2);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_widening_assign_with_tokens_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_widening_assign_with_tokens
(value ph1, value ph2, value tokens) {
  CAMLparam3(ph1, ph2, tokens);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    unsigned u_tokens = value_to_unsigned<unsigned>(tokens);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    pph1.widening_assign(pph2, &u_tokens);
    CAMLreturn(Val_long(u_tokens));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens
(value ph1, value ph2, value caml_cs, value tokens) {
  CAMLparam4(ph1, ph2, caml_cs, tokens);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    const @!CONSTRAINER@_System ppl_cs = build_ppl_@!CONSTRAINER@_System(caml_cs);
    unsigned u_tokens = value_to_unsigned<unsigned>(tokens);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    pph1.@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign(pph2, ppl_cs,
                                                         &u_tokens);
    CAMLreturn(Val_long(u_tokens));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign(value ph1,
						   value ph2,
						   value caml_cs) {
  CAMLparam3(ph1, ph2, caml_cs);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    const @!CONSTRAINER@_System ppl_cs = build_ppl_@!CONSTRAINER@_System(caml_cs);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    pph1.@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign(pph2, ppl_cs);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_has_@UPPERLOWER@_bound_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_has_@UPPERLOWER@_bound(value ph, value var) {
  CAMLparam2(ph, var);
  CAMLlocal1(caml_return_value);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    Variable vv = build_ppl_Variable(var);
    PPL_DIRTY_TEMP_COEFFICIENT(num);
    PPL_DIRTY_TEMP_COEFFICIENT(den);
    bool is_closed = false;
    prepare_ocaml_domain_call(0, false, {ph});
    bool ppl_return_value = pph.has_@UPPERLOWER@_bound(vv, num, den, is_closed);
    caml_return_value = caml_alloc(4, 0);
    Store_field(caml_return_value, 0, Val_bool(ppl_return_value));
    Store_field(caml_return_value, 1, build_ocaml_coefficient(num));
    Store_field(caml_return_value, 2, build_ocaml_coefficient(den));
    Store_field(caml_return_value, 3, Val_bool(is_closed));
    CAMLreturn(caml_return_value);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@MAXMIN@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@MAXMIN@(value ph, value caml_le) {
  CAMLparam2(ph, caml_le);
  CAMLlocal1(caml_return_value);
  PPL_OCAML_TRY {
    PPL_DIRTY_TEMP_COEFFICIENT(num);
    PPL_DIRTY_TEMP_COEFFICIENT(den);
    bool is_supremum = false;
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(0, false, {ph});
    bool ppl_return_value = pph.@MAXMIN@(build_ppl_Linear_Expression(caml_le),
                                      num, den, is_supremum);
    caml_return_value = caml_alloc(4, 0);
    Store_field(caml_return_value, 0, Val_bool(ppl_return_value));
    Store_field(caml_return_value, 1, build_ocaml_coefficient(num));
    Store_field(caml_return_value, 2, build_ocaml_coefficient(den));
    Store_field(caml_return_value, 3, Val_bool(is_supremum));
    CAMLreturn(caml_return_value);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@MAXMIN@_with_point_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@MAXMIN@_with_point(value ph, value caml_le) {
  CAMLparam2(ph, caml_le);
  CAMLlocal1(caml_return_value);
  PPL_OCAML_TRY {
    PPL_DIRTY_TEMP_COEFFICIENT(num);
    PPL_DIRTY_TEMP_COEFFICIENT(den);
    bool is_supremum = false;
    Generator g = point();
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(0, false, {ph});
    bool ppl_return_value = pph.@MAXMIN@(build_ppl_Linear_Expression(caml_le),
                                      num, den, is_supremum, g);
    caml_return_value = caml_alloc(5, 0);
    Store_field(caml_return_value, 0, Val_bool(ppl_return_value));
    Store_field(caml_return_value, 1, build_ocaml_coefficient(num));
    Store_field(caml_return_value, 2, build_ocaml_coefficient(den));
    Store_field(caml_return_value, 3, Val_bool(is_supremum));
    Store_field(caml_return_value, 4, build_ocaml_generator(g));
    CAMLreturn(caml_return_value);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_frequency_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_frequency(value ph, value caml_le) {
  CAMLparam2(ph, caml_le);
  CAMLlocal1(caml_return_value);
  PPL_OCAML_TRY {
    PPL_DIRTY_TEMP_COEFFICIENT(f_num);
    PPL_DIRTY_TEMP_COEFFICIENT(f_den);
    PPL_DIRTY_TEMP_COEFFICIENT(v_num);
    PPL_DIRTY_TEMP_COEFFICIENT(v_den);
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(0, false, {ph});
    bool ppl_return_value = pph.frequency(build_ppl_Linear_Expression(caml_le),
                                        f_num, f_den, v_num, v_den);
    caml_return_value = caml_alloc(5, 0);
    Store_field(caml_return_value, 0, Val_bool(ppl_return_value));
    Store_field(caml_return_value, 1, build_ocaml_coefficient(f_num));
    Store_field(caml_return_value, 2, build_ocaml_coefficient(f_den));
    Store_field(caml_return_value, 3, build_ocaml_coefficient(v_num));
    Store_field(caml_return_value, 4, build_ocaml_coefficient(v_den));
    CAMLreturn(caml_return_value);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_OK_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_OK(value ph) {
  CAMLparam1(ph);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(0, true, {ph});
    CAMLreturn(Val_bool(pph.OK()));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@MEMBYTES@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@MEMBYTES@(value ph) {
  CAMLparam1(ph);
  PPL_OCAML_TRY {
    const @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    prepare_ocaml_domain_call(0, true, {ph});
    CAMLreturn(Val_long(pph.@MEMBYTES@()));
  }
  PPL_OCAML_CATCH
}

 ')

m4_define(`ppl_@CLASS@_swap_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_swap(value ph1, value ph2) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    prepare_ocaml_domain_call(3, false, {ph1, ph2});
    swap(pph1, pph2);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_code',
`dnl
extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@(value ph) {
  value result = Val_unit;
  CAMLparam2(ph, result);
  PPL_OCAML_TRY {
    prepare_ocaml_domain_call(0, false, {ph});
    result = allocate_owned_@CLASS@();
    actual_p_@CLASS@_val(result) = new @TOPOLOGY@@CPP_CLASS@(
      *reinterpret_cast<@B_FRIEND@*>(p_@A_FRIEND@_val(ph)));
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_code',
`dnl
extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity(value ph, value caml_cc) {
  value result = Val_unit;
  CAMLparam2(ph, result);
  PPL_OCAML_TRY {
    const Complexity_Class ppl_cc = build_ppl_Complexity_Class(caml_cc);
    result = allocate_owned_@CLASS@();
    // Validate after managed allocation and reuse the validated native slot.
    prepare_ocaml_domain_call(0, false, {ph});
    actual_p_@CLASS@_val(result) = new @TOPOLOGY@@CPP_CLASS@(
      *reinterpret_cast<@B_FRIEND@*>(unmark(actual_p_@A_FRIEND@_val(ph))), ppl_cc);
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

')


m4_define(`ppl_@CLASS@_@UB_EXACT@_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@UB_EXACT@(value ph1, value ph2) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
  `m4_ifelse(m4_current_interface, `Polyhedron',
            `m4_ub_exact_for_polyhedron_domains',
            `m4_ub_exact_for_non_polyhedron_domains')'dnl
  }
  PPL_OCAML_CATCH
}

')

m4_define(`m4_ub_exact_for_polyhedron_domains',
`dnl
  const bool ph1_closed
    = Interfaces::is_necessarily_closed_for_interfaces(*p_Polyhedron_val(ph1));
  if (ph1_closed
      != Interfaces::is_necessarily_closed_for_interfaces(*p_Polyhedron_val(ph2))) {
    throw std::invalid_argument("ppl_@CLASS@_@UB_EXACT@: "
                                "incompatible topologies");
  }
  if (ph1_closed) {
    C_Polyhedron& xx
      = static_cast<C_Polyhedron&>(*p_Polyhedron_val(ph1));
    const C_Polyhedron& yy
      = static_cast<const C_Polyhedron&>(*p_Polyhedron_val(ph2));
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    CAMLreturn(Val_bool(xx.upper_bound_assign_if_exact(yy)));
  }
  else {
    NNC_Polyhedron& xx
      = static_cast<NNC_Polyhedron&>(*p_Polyhedron_val(ph1));
    const NNC_Polyhedron& yy
      = static_cast<const NNC_Polyhedron&>(*p_Polyhedron_val(ph2));
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    CAMLreturn(Val_bool(xx.upper_bound_assign_if_exact(yy)));
  }
')

m4_define(`m4_ub_exact_for_non_polyhedron_domains',
`dnl
  @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
  const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);

  prepare_ocaml_domain_call(1, false, {ph1, ph2});
  CAMLreturn(Val_bool(pph1.@UB_EXACT@(pph2)));
')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign
(value ph1, value ph2) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    pph1.@EXTRAPOLATION@_extrapolation_assign(pph2);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')


m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens
(value ph1, value ph2, value tokens) {
  CAMLparam3(ph1, ph2, tokens);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    unsigned u_tokens = value_to_unsigned<unsigned>(tokens);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    pph1.@EXTRAPOLATION@_extrapolation_assign(pph2, &u_tokens);
    CAMLreturn(Val_long(u_tokens));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign(value ph1,
                                                       value ph2) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    const @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    pph1.@EXTRAPOLATION@_narrowing_assign(pph2);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@BEGINEND@_iterator_code',
`dnl
extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_@CLASS@_@BEGINEND@_iterator(value t_pps) {
  value result = Val_unit;
  CAMLparam2(t_pps, result);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pps = *p_@CLASS@_val(t_pps);
    ocaml_powerset_token(t_pps);
    result = wrap_ocaml_domain_view(Val_unit, t_pps, Field(t_pps, 1), false);
    value native = allocate_@CLASS@_iterator();
    Store_field(result, 0, native);
    actual_p_@CLASS@_iterator_val(Field(result, 0))
      = new @CPP_CLASS@::iterator(pps.@BEGINEND@());
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

')


m4_define(`ppl_@CLASS@_get_disjunct_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_get_disjunct(value caml_it) {
  CAMLparam1(caml_it);
  CAMLlocal1(caml_return_value);
  PPL_OCAML_TRY {
    @CPP_CLASS@::iterator& cpp_it  = *p_@CLASS@_iterator_val(caml_it);
    auto& container = *p_@CLASS@_val(Field(caml_it, 1));
    if (cpp_it == container.end()) {
      throw std::invalid_argument("Cannot dereference a powerset end iterator.");
    }
    const @DISJUNCT_TOPOLOGY@@A_DISJUNCT@& disjunct = cpp_it->pointset();
    caml_return_value = allocate_owned_@DISJUNCT@();
    actual_p_@DISJUNCT@_val(caml_return_value)
      = const_cast<@DISJUNCT_TOPOLOGY@@A_DISJUNCT@*>(mark(&disjunct));
    CAMLreturn(wrap_ocaml_domain_view(caml_return_value, Field(caml_it, 1),
                                       Field(caml_it, 2), true));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_add_disjunct_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_add_disjunct(value t_pps, value caml_item_to_add) {
  CAMLparam2(t_pps, caml_item_to_add);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pps = *p_@CLASS@_val(t_pps);
    @DISJUNCT_TOPOLOGY@@A_DISJUNCT@& item
      = *(reinterpret_cast<@DISJUNCT_TOPOLOGY@@A_DISJUNCT@*>
            (p_@DISJUNCT@_val(caml_item_to_add)));
    prepare_ocaml_domain_call(1, false, {t_pps, caml_item_to_add});
    pps.add_disjunct(item);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_drop_disjunct_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_drop_disjunct(value t_pps, value caml_item_to_drop) {
  CAMLparam2(t_pps, caml_item_to_drop);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pps = *p_@CLASS@_val(t_pps);
    @CPP_CLASS@::iterator& itr = *p_@CLASS@_iterator_val(caml_item_to_drop);
    require_ocaml_iterator_owner(caml_item_to_drop, t_pps);
    if (itr == pps.end()) {
      throw std::invalid_argument("Cannot drop a powerset end iterator.");
    }
    prepare_ocaml_domain_call(1, false, {t_pps, caml_item_to_drop});
    itr = pps.drop_disjunct(itr);
    Store_field(caml_item_to_drop, 2, Field(t_pps, 1));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_drop_disjuncts_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_drop_disjuncts
(value t_pps, value caml_item1_to_drop, value caml_item2_to_drop) {
  CAMLparam3(t_pps, caml_item1_to_drop, caml_item2_to_drop);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pps = *p_@CLASS@_val(t_pps);
    @CPP_CLASS@::iterator& itr1 = *p_@CLASS@_iterator_val(caml_item1_to_drop);
    @CPP_CLASS@::iterator& itr2 = *p_@CLASS@_iterator_val(caml_item2_to_drop);
    require_ocaml_iterator_owner(caml_item1_to_drop, t_pps);
    require_ocaml_iterator_owner(caml_item2_to_drop, t_pps);
    auto scan = itr1;
    while (scan != itr2 && scan != pps.end()) ++scan;
    if (scan != itr2) throw std::invalid_argument("Invalid powerset iterator range.");
    prepare_ocaml_domain_call(1, false, {t_pps, caml_item1_to_drop, caml_item2_to_drop});
    pps.drop_disjuncts(itr1, itr2);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_new_@CLASS@_iterator_from_iterator_code',
`dnl
/** @satisfies PPL-SPEC-001693 Accesses native iterator custom data without interpreting it as a view. */
inline @CPP_CLASS@::iterator*&
actual_p_@CLASS@_iterator_val(value native) {
  return *reinterpret_cast<@CPP_CLASS@::iterator**>(Data_custom_val(native));
}

//! Give access to the embedded @CLASS@* in \p v.
inline @CPP_CLASS@::iterator*&
p_@CLASS@_iterator_val(value v) {
  check_ocaml_domain_view(v);
  return actual_p_@CLASS@_iterator_val(ocaml_domain_native_block(v));
}

void
custom_@CLASS@_iterator_finalize(value v) {
  delete actual_p_@CLASS@_iterator_val(v);
}

struct custom_operations @CLASS@_iterator_custom_operations = {
  "com.bugseng.ppl" "." PPL_VERSION "." "@CLASS@_iterator"|COMMA|
  custom_@CLASS@_iterator_finalize|COMMA|
  custom_compare_default|COMMA|
  custom_hash_default|COMMA|
  custom_serialize_default|COMMA|
  custom_deserialize_default|COMMA|
  custom_compare_ext_default
};

/** @satisfies PPL-SPEC-001693 Initializes an empty native cursor owner. */
inline value
allocate_@CLASS@_iterator() {
  return allocate_native_ocaml_owner<@CPP_CLASS@::iterator>(
    &@CLASS@_iterator_custom_operations);
}

extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_new_@CLASS@_iterator_from_iterator(value y) {
  value result = Val_unit;
  CAMLparam2(y, result);
  PPL_OCAML_TRY {
    @CPP_CLASS@::iterator& yy = *p_@CLASS@_iterator_val(y);
    result = wrap_ocaml_domain_view(Val_unit, Field(y, 1), Field(y, 2), false);
    value native = allocate_@CLASS@_iterator();
    Store_field(result, 0, native);
    actual_p_@CLASS@_iterator_val(Field(result, 0)) = new @CPP_CLASS@::iterator(yy);
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_@INCDEC@_iterator_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_@INCDEC@_iterator(value caml_itr) {
  CAMLparam1(caml_itr);
  PPL_OCAML_TRY {
    @CPP_CLASS@::iterator& itr = *p_@CLASS@_iterator_val(caml_itr);
    auto& container = *p_@CLASS@_val(Field(caml_itr, 1));
    if ((std::strcmp("@INCDEC@", "increment") == 0 && itr == container.end())
        || (std::strcmp("@INCDEC@", "decrement") == 0 && itr == container.begin())) {
      throw std::invalid_argument("Cannot move a powerset iterator past its boundary.");
    }
    m4_@INCDEC@_cpp_name()itr;
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`m4_increment_cpp_name', `++')
m4_define(`m4_decrement_cpp_name', `--')

m4_define(`ppl_@CLASS@_iterator_equals_iterator_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_iterator_equals_iterator(value caml_itr1, value caml_itr2) {
  CAMLparam2(caml_itr1, caml_itr2);
  PPL_OCAML_TRY {
    @CPP_CLASS@::iterator& itr1 = *p_@CLASS@_iterator_val(caml_itr1);
    @CPP_CLASS@::iterator& itr2 = *p_@CLASS@_iterator_val(caml_itr2);
    if (Field(caml_itr1, 1) != Field(caml_itr2, 1)) {
      throw std::invalid_argument("Iterators belong to different powersets.");
    }
    if (itr1 == itr2)
      CAMLreturn(Val_bool(true));
    else
      CAMLreturn(Val_bool(false));
  }
  PPL_OCAML_CATCH
}

')


m4_define(`ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign
(value ph1, value ph2) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    pph1.BHZ03_widening_assign<@A_DISJUNCT_WIDEN@_Certificate>
      (pph2,
       widen_fun_ref<@A_DISJUNCT@>(&@DISJUNCT_TOPOLOGY@@A_DISJUNCT@::@DISJUNCT_WIDEN@_widening_assign));;
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign
(value ph1, value ph2, value max_disj) {
  CAMLparam2(ph1, ph2);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    @CPP_CLASS@& pph2 = *p_@CLASS@_val(ph2);
    unsigned cpp_max_disj
      = value_to_unsigned<unsigned>(max_disj);
    prepare_ocaml_domain_call(1, false, {ph1, ph2});
    pph1.BGP99_extrapolation_assign
      (pph2,
       widen_fun_ref(&@DISJUNCT_TOPOLOGY@@A_DISJUNCT@::@DISJUNCT_WIDEN@_widening_assign),
       cpp_max_disj);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')


m4_define(`ppl_@CLASS@_ascii_dump_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_ascii_dump(value ph1) {
  CAMLparam1(ph1);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph1 = *p_@CLASS@_val(ph1);
    std::ostringstream s;
    prepare_ocaml_domain_call(0, true, {ph1});
    pph1.ascii_dump(s);
    CAMLreturn(caml_copy_string(s.str().c_str()));
  }
  PPL_OCAML_CATCH
}

')


m4_define(`ppl_@CLASS@_linear_@PARTITION@_code',
`dnl
extern "C"
/** @satisfies PPL-SPEC-001693 Attaches both native partition results to their preallocated managed owners. */
CAMLprim value
ppl_@CLASS@_linear_@PARTITION@(value ph1, value ph2) {
  value first = Val_unit;
  value second = Val_unit;
  CAMLparam4(ph1, ph2, first, second);
  PPL_OCAML_TRY {
    first = allocate_owned_@CLASS@();
    second = allocate_owned_Pointset_Powerset_NNC_Polyhedron();
    {
      @CPP_CLASS@* rfh;
      Pointset_Powerset<NNC_Polyhedron>* rsh;
`m4_ifelse(m4_current_interface, `Polyhedron',
           `m4_linear_partition_for_polyhedron_domains',
           `m4_linear_partition_for_non_polyhedron_domains')'dnl
    }
    value result = caml_alloc_small(2, 0);
    Field(result, 0) = first;
    Field(result, 1) = second;
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`m4_linear_partition_for_polyhedron_domains',
`dnl
      prepare_ocaml_domain_call(0, false, {ph1, ph2});
      const Polyhedron& first_input = *unmark(actual_p_@CLASS@_val(ph1));
      const Polyhedron& second_input = *unmark(actual_p_@CLASS@_val(ph2));
      if (Interfaces::is_necessarily_closed_for_interfaces(first_input)) {
        const C_Polyhedron& pph1
          = reinterpret_cast<const C_Polyhedron&>(first_input);
        const C_Polyhedron& pph2
          = reinterpret_cast<const C_Polyhedron&>(second_input);
        std::pair<C_Polyhedron|COMMA| Pointset_Powerset<NNC_Polyhedron> >
          r = linear_partition(pph1, pph2);
        rfh = new C_Polyhedron(0, EMPTY);
        actual_p_@CLASS@_val(first) = rfh;
        rsh = new Pointset_Powerset<NNC_Polyhedron>(0, EMPTY);
        actual_p_Pointset_Powerset_NNC_Polyhedron_val(second) = rsh;
        swap(*rfh, r.first);
        swap(*rsh, r.second);
      }
      else {
        const NNC_Polyhedron& pph1
          = reinterpret_cast<const NNC_Polyhedron&>(first_input);
        const NNC_Polyhedron& pph2
          = reinterpret_cast<const NNC_Polyhedron&>(second_input);
        std::pair<NNC_Polyhedron|COMMA| Pointset_Powerset<NNC_Polyhedron> >
          r = linear_partition(pph1, pph2);
        rfh = new NNC_Polyhedron(0, EMPTY);
        actual_p_@CLASS@_val(first) = rfh;
        rsh = new Pointset_Powerset<NNC_Polyhedron>(0, EMPTY);
        actual_p_Pointset_Powerset_NNC_Polyhedron_val(second) = rsh;
        swap(*rfh, r.first);
        swap(*rsh, r.second);
      }
')

m4_define(`m4_linear_partition_for_non_polyhedron_domains',
`dnl
      prepare_ocaml_domain_call(0, false, {ph1, ph2});
      @CPP_CLASS@& pph1
        = reinterpret_cast<@CPP_CLASS@&>(*unmark(actual_p_@CLASS@_val(ph1)));
      @CPP_CLASS@& pph2
        = reinterpret_cast<@CPP_CLASS@&>(*unmark(actual_p_@CLASS@_val(ph2)));
      std::pair<@CPP_CLASS@|COMMA| Pointset_Powerset<NNC_Polyhedron> >
        r = linear_partition(pph1, pph2);
      rfh = new @CPP_CLASS@(0, EMPTY);
      actual_p_@CLASS@_val(first) = rfh;
      rsh = new Pointset_Powerset<NNC_Polyhedron>(0, EMPTY);
      actual_p_Pointset_Powerset_NNC_Polyhedron_val(second) = rsh;
      swap(*rfh, r.first);
      swap(*rsh, r.second);
')

m4_define(`ppl_@CLASS@_approximate_@PARTITION@_code',
`dnl
extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_@CLASS@_approximate_@PARTITION@(value ph1, value ph2) {
  value first = Val_unit;
  value second = Val_unit;
  CAMLparam4(ph1, ph2, first, second);
  PPL_OCAML_TRY {
    first = allocate_owned_@CLASS@();
    second = allocate_owned_Pointset_Powerset_Grid();
    bool is_finite = false;
    {
      prepare_ocaml_domain_call(0, false, {ph1, ph2});
      @CPP_CLASS@& pph1 = *unmark(actual_p_@CLASS@_val(ph1));
      @CPP_CLASS@& pph2 = *unmark(actual_p_@CLASS@_val(ph2));
      auto r = approximate_partition(pph1, pph2, is_finite);
      auto* rfh = new @CPP_CLASS@(0, EMPTY);
      actual_p_@CLASS@_val(first) = rfh;
      auto* rsh = new Pointset_Powerset<Grid>(0, EMPTY);
      actual_p_Pointset_Powerset_Grid_val(second) = rsh;
      swap(*rfh, r.first);
      swap(*rsh, r.second);
    }
    value result = caml_alloc_small(3, 0);
    Field(result, 0) = first;
    Field(result, 1) = second;
    Field(result, 2) = Val_bool(is_finite);
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
extern "C"
CAMLprim value
ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@(value pset) {
  CAMLparam1(pset);
  PPL_OCAML_TRY {
    const @TOPOLOGY@@CPP_CLASS@& ppset
       = *(reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(p_@CLASS@_val(pset)));
    prepare_ocaml_domain_call(0, false, {pset});
    CAMLreturn(Val_bool(termination_test_@TERMINATION_ID@(ppset)));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
extern "C"
CAMLprim value
  ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2(value pset_before,
                                                            value pset_after) {
  CAMLparam2(pset_before, pset_after);
  PPL_OCAML_TRY {
    const @TOPOLOGY@@CPP_CLASS@& ppset_before
       = *(reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(p_@CLASS@_val(pset_before)));
    const @TOPOLOGY@@CPP_CLASS@& ppset_after
       = *(reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(p_@CLASS@_val(pset_after)));
    prepare_ocaml_domain_call(0, false, {pset_before, pset_after});
    CAMLreturn(Val_bool(termination_test_@TERMINATION_ID@_2(ppset_before,
                                                            ppset_after)));
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
extern "C"
CAMLprim value
  ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@
    (value pset) {
  CAMLparam1(pset);
  CAMLlocal1(caml_return_value);
  PPL_OCAML_TRY {
    const @TOPOLOGY@@CPP_CLASS@& ppset
       = *(reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(p_@CLASS@_val(pset)));
    Generator g(point());
    prepare_ocaml_domain_call(0, false, {pset});
    bool ppl_return_value = one_affine_ranking_function_@TERMINATION_ID@
      (ppset, g);
    caml_return_value = caml_alloc(2, 0);
    Store_field(caml_return_value, 0, Val_bool(ppl_return_value));
    Store_field(caml_return_value, 1, build_ocaml_generator(g));
    CAMLreturn(caml_return_value);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
extern "C"
CAMLprim value
  ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2
  (value pset_before, value pset_after) {
  CAMLparam2(pset_before, pset_after);
  CAMLlocal1(caml_return_value);
  PPL_OCAML_TRY {
    const @TOPOLOGY@@CPP_CLASS@& ppset_before
       = *(reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(p_@CLASS@_val(pset_before)));
    const @TOPOLOGY@@CPP_CLASS@& ppset_after
       = *(reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(p_@CLASS@_val(pset_after)));
    Generator g(point());
    prepare_ocaml_domain_call(0, false, {pset_before, pset_after});
    bool ppl_return_value = one_affine_ranking_function_@TERMINATION_ID@_2
      (ppset_before, ppset_after, g);
    caml_return_value = caml_alloc(2, 0);
    Store_field(caml_return_value, 0, Val_bool(ppl_return_value));
    Store_field(caml_return_value, 1, build_ocaml_generator(g));
    CAMLreturn(caml_return_value);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@(value pset) {
  value result = Val_unit;
  CAMLparam2(pset, result);
  PPL_OCAML_TRY {
    result = allocate_owned_Polyhedron();
    prepare_ocaml_domain_call(0, false, {pset});
    const @TOPOLOGY@@CPP_CLASS@& ppset
      = *reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(unmark(actual_p_@CLASS@_val(pset)));
    auto* ph = new @A_TERMINATION_ID@Polyhedron();
    actual_p_Polyhedron_val(result) = ph;
    all_affine_ranking_functions_@TERMINATION_ID@(ppset, *ph);
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2(value pset_before, value pset_after) {
  value result = Val_unit;
  CAMLparam3(pset_before, pset_after, result);
  PPL_OCAML_TRY {
    result = allocate_owned_Polyhedron();
    prepare_ocaml_domain_call(0, false, {pset_before, pset_after});
    const @TOPOLOGY@@CPP_CLASS@& ppset_before
      = *reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(unmark(actual_p_@CLASS@_val(pset_before)));
    const @TOPOLOGY@@CPP_CLASS@& ppset_after
      = *reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(unmark(actual_p_@CLASS@_val(pset_after)));
    auto* ph = new @A_TERMINATION_ID@Polyhedron();
    actual_p_Polyhedron_val(result) = ph;
    all_affine_ranking_functions_@TERMINATION_ID@_2(ppset_before, ppset_after, *ph);
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_code',
`dnl
extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@(value pset) {
  value first = Val_unit;
  value second = Val_unit;
  CAMLparam3(pset, first, second);
  PPL_OCAML_TRY {
    first = allocate_owned_Polyhedron();
    second = allocate_owned_Polyhedron();
    prepare_ocaml_domain_call(0, false, {pset});
    const @TOPOLOGY@@CPP_CLASS@& ppset
      = *reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(unmark(actual_p_@CLASS@_val(pset)));
    auto* decreasing = new C_Polyhedron();
    actual_p_Polyhedron_val(first) = decreasing;
    auto* bounded = new C_Polyhedron();
    actual_p_Polyhedron_val(second) = bounded;
    all_affine_quasi_ranking_functions_MS(ppset, *decreasing, *bounded);
    value result = caml_alloc_small(2, 0);
    Field(result, 0) = first;
    Field(result, 1) = second;
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2_code',
`dnl
extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2(value pset_before, value pset_after) {
  value first = Val_unit;
  value second = Val_unit;
  CAMLparam4(pset_before, pset_after, first, second);
  PPL_OCAML_TRY {
    first = allocate_owned_Polyhedron();
    second = allocate_owned_Polyhedron();
    prepare_ocaml_domain_call(0, false, {pset_before, pset_after});
    const @TOPOLOGY@@CPP_CLASS@& ppset_before
      = *reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(unmark(actual_p_@CLASS@_val(pset_before)));
    const @TOPOLOGY@@CPP_CLASS@& ppset_after
      = *reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(unmark(actual_p_@CLASS@_val(pset_after)));
    auto* decreasing = new C_Polyhedron();
    actual_p_Polyhedron_val(first) = decreasing;
    auto* bounded = new C_Polyhedron();
    actual_p_Polyhedron_val(second) = bounded;
    all_affine_quasi_ranking_functions_MS_2(ppset_before, ppset_after, *decreasing, *bounded);
    value result = caml_alloc_small(2, 0);
    Field(result, 0) = first;
    Field(result, 1) = second;
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

')

m4_define(`ppl_@CLASS@_wrap_assign_code',
`dnl
extern "C"
CAMLprim value
ppl_@CLASS@_wrap_assign_native
  (value ph, value caml_vset, value width, value rep, value oflow,
   value cs, value complexity, value wrap_ind) {
  CAMLparam5(ph, caml_vset, width, rep, oflow);
  CAMLxparam3(cs, complexity, wrap_ind);
  PPL_OCAML_TRY {
    @CPP_CLASS@& pph = *p_@CLASS@_val(ph);
    Variables_Set ppl_vset;
    if (Int_val(caml_vset) == 0)
      CAMLreturn(Val_unit);
    while (true) {
      ppl_vset.insert(Int_val(Field(caml_vset, 0)));
      if (Int_val(Field(caml_vset, 1)) == 0)
        break;
      caml_vset = Field(caml_vset, 1);
    }
    build_ppl_bounded_integer_type_representation(rep);
    build_ppl_bounded_integer_type_overflow(oflow);
    const Constraint_System ppl_cs = build_ppl_Constraint_System(cs);
    const unsigned ppl_complexity = value_to_unsigned<unsigned>(complexity);
    const bool ppl_wrap_ind = Bool_val(wrap_ind);
    prepare_ocaml_domain_call(1, false, {ph});
    pph.wrap_assign(ppl_vset,
                    build_ppl_bounded_integer_type_width(width),
                    build_ppl_bounded_integer_type_representation(rep),
                    build_ppl_bounded_integer_type_overflow(oflow),
                    &ppl_cs, ppl_complexity, ppl_wrap_ind);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
CAMLprim value
ppl_@CLASS@_wrap_assign_bytecode(value * argv, int)
{
  return ppl_@CLASS@_wrap_assign_native(argv[0], argv[1], argv[2], argv[3],
                                        argv[4], argv[5], argv[6], argv[7]);
}

')


m4_define(`ppl_C_@CLASS@_HH95_extrapolation_assign_code',
`dnl
extern "C" CAMLprim value
ppl_C_@CLASS@_HH95_extrapolation_assign(value lhs, value rhs) {
  CAMLparam2(lhs, rhs);
  PPL_OCAML_TRY {
    C_Polyhedron& ph = Interfaces::closed_polyhedron_for_interfaces(*p_@CLASS@_val(lhs));
    prepare_ocaml_domain_call(1, false, {lhs, rhs});
    ph.HH95_extrapolation_assign(Interfaces::closed_polyhedron_for_interfaces(*p_@CLASS@_val(rhs)));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')


m4_define(`ppl_C_@CLASS@_HPW01_extrapolation_assign_code',
`dnl
extern "C" CAMLprim value
ppl_C_@CLASS@_HPW01_extrapolation_assign(value lhs, value rhs) {
  CAMLparam2(lhs, rhs);
  PPL_OCAML_TRY {
    C_Polyhedron& ph = Interfaces::closed_polyhedron_for_interfaces(*p_@CLASS@_val(lhs));
    prepare_ocaml_domain_call(1, false, {lhs, rhs});
    ph.HPW01_extrapolation_assign(Interfaces::closed_polyhedron_for_interfaces(*p_@CLASS@_val(rhs)));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')


m4_define(`ppl_C_@CLASS@_refine_with_chvatal_cuts_code',
`dnl
extern "C" CAMLprim value
ppl_C_@CLASS@_refine_with_chvatal_cuts(value lhs, value rhs) {
  CAMLparam2(lhs, rhs);
  PPL_OCAML_TRY {
    C_Polyhedron& ph = Interfaces::closed_polyhedron_for_interfaces(*p_@CLASS@_val(lhs));
    prepare_ocaml_domain_call(1, false, {lhs});
    ph.refine_with_chvatal_cuts(value_to_ppl_dimension(rhs));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')


m4_define(`ppl_@CLASS@_time_elapse_assign_with_generators_code',
`dnl
extern "C" CAMLprim value
ppl_@CLASS@_time_elapse_assign_with_generators(value ph, value rates) {
  CAMLparam2(ph, rates);
  PPL_OCAML_TRY {
    Polyhedron& domain = *p_@CLASS@_val(ph);
    Generator_System gs = build_ppl_Generator_System(rates);
    Interfaces::complete_generator_space_for_interfaces(gs, domain.space_dimension());
    prepare_ocaml_domain_call(1, false, {ph});
    domain.time_elapse_assign(gs);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

')


m4_define(`ppl_@CLASS@_contains_integer_point_in_dimensions_code',
`dnl
extern "C" CAMLprim value
ppl_@CLASS@_contains_integer_point_in_dimensions(value ph, value integers) {
  CAMLparam2(ph, integers);
  PPL_OCAML_TRY {
    const Variables_Set indices = build_ppl_Variables_Set(integers);
    prepare_ocaml_domain_call(0, false, {ph});
    CAMLreturn(Val_bool(p_@CLASS@_val(ph)->contains_integer_point(indices)));
  }
  PPL_OCAML_CATCH
}

')
