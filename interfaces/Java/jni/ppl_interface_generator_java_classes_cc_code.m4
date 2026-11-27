m4_dnl  -*- C++ -*-
m4_define(`dnl', `m4_dnl')
m4_divert(-1)
This m4 file contains the code for generating ppl_java_<CLASS_NAME>.cc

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
site: https://bugseng.com/ppl .

m4_define(`ppl_new_@CLASS@_iterator_from_iterator_code',
`dnl
#include "parma_polyhedra_library_@CLASS@_Iterator.h"

/** @satisfies PPL-SPEC-001691 Binds copied cursor lifetime to its owner. */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_1Iterator_build_1cpp_1object
(JNIEnv* env, jobject j_this, jobject j_y) try {
  // Validate the source and complete fallible binding before native allocation.
  bind_java_view(env, j_this, java_view_owner(env, j_y));
  auto* y_ptr = reinterpret_cast<@CPP_CLASS@::iterator*>(get_ptr(env, j_y));
  set_ptr(env, j_this, new @CPP_CLASS@::iterator(*y_ptr));
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_iterator_equals_iterator_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_1Iterator_equals
(JNIEnv* env, jobject j_this, jobject j_y) {
  try {
    @CPP_CLASS@::iterator* this_ptr
      = reinterpret_cast<@CPP_CLASS@::iterator*>(get_domain_ptr(env, j_this));
    @CPP_CLASS@::iterator* y_ptr
      = reinterpret_cast<@CPP_CLASS@::iterator*>(get_domain_ptr(env, j_y));
    if (!env->IsSameObject(java_view_owner(env, j_this),
                           java_view_owner(env, j_y))) {
      throw std::invalid_argument("Iterators belong to different powersets.");
    }
    return *this_ptr == *y_ptr;
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_@CLASS@_@BEGINEND@_iterator_code',
`dnl
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_@BEGINEND@_1iterator
(JNIEnv* env, jobject j_this) {
  try {
    jclass j_it_class
      = env->FindClass("parma_polyhedra_library/@TOPOLOGY@@CLASS@_Iterator");
    CHECK_RESULT_RETURN(env, j_it_class, 0);
    jmethodID j_it_ctr_id = env->GetMethodID(j_it_class, "<init>", "()V");
    CHECK_RESULT_RETURN(env, j_it_ctr_id, 0);
    jobject j_it = env->NewObject(j_it_class, j_it_ctr_id);
    CHECK_RESULT_RETURN(env, j_it, 0);
    auto* this_ptr = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    using Iterator = @TOPOLOGY@@CPP_CLASS@::iterator;
    std::unique_ptr<Iterator> ppl_it(new Iterator(this_ptr->@BEGINEND@()));
    bind_java_view(env, j_it, j_this);
    set_ptr(env, j_it, ppl_it.release());
    return j_it;
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

')

m4_define(`ppl_delete_@CLASS@_iterator_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_1Iterator_free
(JNIEnv* env, jobject j_this) try {
  release_java_domain<@CPP_CLASS@::iterator>(env, j_this);
}
CATCH_ALL

JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_1Iterator_finalize
(JNIEnv* env, jobject j_this) try {
  release_java_domain<@CPP_CLASS@::iterator>(env, j_this);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_@INCDEC@_iterator_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_1Iterator_@A_INCDEC@
(JNIEnv* env, jobject j_this) try {
  @TOPOLOGY@@CPP_CLASS@::iterator* this_ptr
    = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@::iterator*>(get_domain_ptr(env, j_this));
  jobject owner = java_view_owner(env, j_this);
  auto* container = static_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, owner));
  if ((std::strcmp("@INCDEC@", "increment") == 0 && *this_ptr == container->end())
      || (std::strcmp("@INCDEC@", "decrement") == 0 && *this_ptr == container->begin())) {
    throw std::invalid_argument("Cannot move a powerset iterator past its boundary.");
  }
  m4_@INCDEC@_cpp_name()(*this_ptr);
}
CATCH_ALL

')

m4_define(`m4_increment_cpp_name', `++')
m4_define(`m4_decrement_cpp_name', `--')

m4_define(`ppl_@CLASS@_get_disjunct_code',
`dnl
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_1Iterator_get_1disjunct
(JNIEnv* env, jobject j_this) {
  try {
    @TOPOLOGY@@CPP_CLASS@::iterator* this_ptr
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@::iterator*>(get_domain_ptr(env, j_this));
    jobject owner = java_view_owner(env, j_this);
    auto* container = static_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, owner));
    if (*this_ptr == container->end()) {
      throw std::invalid_argument("Cannot dereference a powerset end iterator.");
    }
    const auto* disjunct = &((*this_ptr)->pointset());
    jclass j_class = env->FindClass("parma_polyhedra_library/@DISJUNCT_TOPOLOGY@@DISJUNCT@");
    CHECK_RESULT_THROW(env, j_class);
    jmethodID j_ctr_id = env->GetMethodID(j_class, "<init>", "()V");
    CHECK_RESULT_THROW(env, j_ctr_id);
    jobject j_obj = env->NewObject(j_class, j_ctr_id);
    CHECK_RESULT_RETURN(env, j_obj, 0);
    // Class initialization/allocation must not hide a reentrant release.
    (void) get_domain_ptr(env, j_this);
    set_ptr(env, j_obj, disjunct, true);
    bind_java_view(env, j_obj, owner);
    return j_obj;
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

')

m4_define(`ppl_@CLASS@_drop_disjunct_code',
`dnl
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_drop_1disjunct
(JNIEnv* env, jobject j_this, jobject j_it) {
  try {
    @TOPOLOGY@@CPP_CLASS@* this_ptr
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    @TOPOLOGY@@CPP_CLASS@::iterator& itr
      = *(reinterpret_cast<@TOPOLOGY@@CPP_CLASS@::iterator*>(get_domain_ptr(env, j_it)));
    require_java_iterator_owner(env, j_it, j_this);
    if (itr == this_ptr->end()) {
      throw std::invalid_argument("Cannot drop a powerset end iterator.");
    }
    const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_it});
    itr = this_ptr->drop_disjunct(itr);
    bind_java_view(env, j_it, j_this);
    return j_it;
  }
  CATCH_ALL;
  return 0;
}

')

m4_define(`ppl_@CLASS@_drop_disjuncts_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_drop_1disjuncts
(JNIEnv* env, jobject j_this, jobject j_first, jobject j_last) try {
  @TOPOLOGY@@CPP_CLASS@::iterator* first_ptr
    = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@::iterator*>(get_domain_ptr(env, j_first));
  @TOPOLOGY@@CPP_CLASS@::iterator* last_ptr
    = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@::iterator*>(get_domain_ptr(env, j_last));
  @TOPOLOGY@@CPP_CLASS@* this_ptr
    = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  require_java_iterator_owner(env, j_first, j_this);
  require_java_iterator_owner(env, j_last, j_this);
  // Validate range order without dereferencing its past-the-end boundary.
  auto scan = *first_ptr;
  while (scan != *last_ptr && scan != this_ptr->end()) ++scan;
  if (scan != *last_ptr) throw std::invalid_argument("Invalid powerset iterator range.");
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_first, j_last});
  this_ptr->drop_disjuncts(*first_ptr, *last_ptr);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_add_disjunct_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_add_1disjunct
(JNIEnv* env, jobject j_this, jobject j_d) try {
  @TOPOLOGY@@CPP_CLASS@* this_ptr
    = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @DISJUNCT_TOPOLOGY@@A_DISJUNCT@* d_ptr
    = reinterpret_cast<@DISJUNCT_TOPOLOGY@@A_DISJUNCT@*>(get_domain_ptr(env, j_d));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_d});
  this_ptr->add_disjunct(*d_ptr);
}
CATCH_ALL

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_build_1cpp_1object__JLparma_1polyhedra_1library_Degenerate_1Element_2
(JNIEnv* env, jobject j_this, jlong j_dim, jobject j_degenerate_element) try {
  dimension_type ppl_dim = jtype_to_unsigned<dimension_type>(j_dim);
  require_java_value(j_degenerate_element, "null degenerate element");
  jint j_degenerate_element_int
    = env->CallIntMethod(j_degenerate_element,
                         cached_FMIDs.Degenerate_Element_ordinal_ID);
  CHECK_EXCEPTION_THROW(env);
  Java_FPU_Guard rounding_guard;
  @TOPOLOGY@@CPP_CLASS@* this_ptr;
  switch (j_degenerate_element_int) {
  case 0:
    this_ptr = new @TOPOLOGY@@CPP_CLASS@(ppl_dim, UNIVERSE);
    break;
  case 1:
    this_ptr = new @TOPOLOGY@@CPP_CLASS@(ppl_dim, EMPTY);
    break;
  default:
    PPL_JAVA_UNEXPECTED;
    break;
  }
  set_ptr(env, j_this, this_ptr);
}
CATCH_ALL

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_build_1cpp_1object__Lparma_1polyhedra_1library_@1FRIEND@_2
(JNIEnv* env, jobject  j_this, jobject j_y) try {
  @B_FRIEND@* y_ptr
    = reinterpret_cast<@B_FRIEND@*>(get_domain_ptr(env, j_y));
  const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_y});
  @TOPOLOGY@@CPP_CLASS@* this_ptr = new @TOPOLOGY@@CPP_CLASS@(*y_ptr);
  set_ptr(env, j_this, this_ptr);
}
CATCH_ALL

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_build_1cpp_1object__Lparma_1polyhedra_1library_@1FRIEND@_2Lparma_1polyhedra_1library_Complexity_1Class_2
(JNIEnv* env, jobject j_this, jobject j_y, jobject j_complexity) try {
  @B_FRIEND@* y_ptr
    = reinterpret_cast<@B_FRIEND@*>(get_domain_ptr(env, j_y));
  require_java_value(j_complexity, "null complexity class");
  jint j_complexity_int
    = env->CallIntMethod(j_complexity,
                         cached_FMIDs.Complexity_Class_ordinal_ID);
  CHECK_EXCEPTION_THROW(env);
  @TOPOLOGY@@CPP_CLASS@* this_ptr;
  const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_y});
  switch (j_complexity_int) {
  case 0:
    this_ptr = new @TOPOLOGY@@CPP_CLASS@(*y_ptr, POLYNOMIAL_COMPLEXITY);
    break;
  case 1:
    this_ptr = new @TOPOLOGY@@CPP_CLASS@(*y_ptr, SIMPLEX_COMPLEXITY);
    break;
  case 2:
    this_ptr = new @TOPOLOGY@@CPP_CLASS@(*y_ptr, ANY_COMPLEXITY);
    break;
  default:
    PPL_JAVA_UNEXPECTED;
    break;
  }
  set_ptr(env, j_this, this_ptr);
}
CATCH_ALL

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_build_1cpp_1object__Lparma_1polyhedra_1library_@1!BUILD_REPRESENT@_1System_2
(JNIEnv* env, jobject j_this, jobject j_iterable) try {
  @!BUILD_REPRESENT@_System cs
    = build_cxx_@BUILD_REPRESENT@_system(env, j_iterable);
  Java_FPU_Guard rounding_guard;
  @TOPOLOGY@@CPP_CLASS@* this_ptr = new @TOPOLOGY@@CPP_CLASS@(std::move(cs));
  set_ptr(env, j_this, this_ptr);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_@UB_EXACT@_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_@1UB_EXACT@
(JNIEnv* env, jobject j_this, jobject j_y) {
  try {
    @TOPOLOGY@@CPP_CLASS@* this_ptr
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    @TOPOLOGY@@CPP_CLASS@* y_ptr
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_y));
    const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_y});
    return this_ptr->@UB_EXACT@(*y_ptr);
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_delete_@CLASS@_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_finalize
(JNIEnv* env, jobject j_this) try {
  release_java_domain<@TOPOLOGY@@CPP_CLASS@>(env, j_this);
}
CATCH_ALL

')

m4_define(`ppl_free_@CLASS@_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_free
(JNIEnv* env, jobject j_this) try {
  release_java_domain<@TOPOLOGY@@CPP_CLASS@>(env, j_this);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_swap_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_swap
(JNIEnv* env, jobject j_this, jobject j_y) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @CPP_CLASS@* y_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_y));
  const auto rounding_guard = prepare_java_domain_call(env, 3, false, {j_this, j_y});
  swap(*this_ptr, *y_ptr);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_@DIMENSION@_code',
`dnl
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1DIMENSION@
(JNIEnv* env, jobject j_this) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    const auto rounding_guard = prepare_java_domain_call(env, 0, std::strcmp("@DIMENSION@", "space_dimension") == 0, {j_this});
    return java_unsigned_value(this_ptr->@DIMENSION@());
  }
  CATCH_ALL;
  return 0;
}

')

m4_define(`ppl_@CLASS@_get_@CLASS_REPRESENT@s_code',
`dnl
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1CLASS_REPRESENT@s
(JNIEnv* env, jobject j_this) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this});
    return build_java_@CLASS_REPRESENT@_system(env, this_ptr->@CLASS_REPRESENT@s());
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

')

m4_define(`ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s_code',
`dnl
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_minimized_1@1CLASS_REPRESENT@s
(JNIEnv* env, jobject j_this) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this});
    return build_java_@CLASS_REPRESENT@_system(env,
             this_ptr->minimized_@CLASS_REPRESENT@s());
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

')

m4_define(`ppl_@CLASS@_relation_with_@RELATION_REPRESENT@_code',
`dnl
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_relation_1with__Lparma_1polyhedra_1library_@1!RELATION_REPRESENT@_2
(JNIEnv* env, jobject j_this, jobject j_c) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    @!RELATION_REPRESENT@ c = build_cxx_@RELATION_REPRESENT@(env, j_c);
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this});
    Poly_@!A_RELATION_REPRESENT@_Relation pcr = this_ptr->relation_with(c);
    return build_java_poly_@A_RELATION_REPRESENT@_relation(env, pcr);
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

')

m4_define(`ppl_@CLASS@_@HAS_PROPERTY@_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1HAS_PROPERTY@
(JNIEnv* env, jobject j_this) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    const auto rounding_guard = prepare_java_domain_call(env, 0, std::strcmp("@HAS_PROPERTY@", "size") == 0, {j_this});
    return this_ptr->@HAS_PROPERTY@();
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_@CLASS@_@SIMPLIFY@_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1SIMPLIFY@
(JNIEnv* env, jobject j_this) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->@SIMPLIFY@();
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimension_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_unconstrain_1space_1dimension
(JNIEnv* env, jobject j_this, jobject j_var) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Variable v = build_cxx_variable(env, j_var);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->unconstrain(v);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimensions_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_unconstrain_1space_1dimensions
(JNIEnv* env, jobject j_this, jobject j_v_set) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Variables_Set v_set = build_cxx_variables_set(env, j_v_set);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->unconstrain(v_set);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_bounds_from_@ABOVEBELOW@_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_bounds_1from_1@1ABOVEBELOW@
(JNIEnv* env, jobject j_this, jobject j_le) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    Linear_Expression le = build_cxx_linear_expression(env, j_le);
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this});
    return this_ptr->bounds_from_@ABOVEBELOW@(le);
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_@CLASS@_has_@UPPERLOWER@_bound_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_has_1@UPPERLOWER@_1bound
(JNIEnv* env, jobject j_this, jobject j_var,
 jobject j_num, jobject j_den, jobject j_ref_boolean) {
  try {
    require_java_value(j_ref_boolean, "null reference");
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    Variable var = build_cxx_variable(env, j_var);
    PPL_DIRTY_TEMP_COEFFICIENT(num);
    PPL_DIRTY_TEMP_COEFFICIENT(den);
    num = build_cxx_coeff(env, j_num);
    den = build_cxx_coeff(env, j_den);
    bool b_value;
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this});
    if (this_ptr->has_@UPPERLOWER@_bound(var, num, den, b_value)) {
      set_coefficient(env, j_num, build_java_coeff(env, num));
      set_coefficient(env, j_den, build_java_coeff(env, den));
      jobject j_boolean = bool_to_j_boolean_class(env, b_value);
      set_by_reference(env, j_ref_boolean, j_boolean);
      return true;
    }
    return false;
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_@CLASS@_@MAXMIN@_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1MAXMIN@__Lparma_1polyhedra_1library_Linear_1Expression_2Lparma_1polyhedra_1library_Coefficient_2Lparma_1polyhedra_1library_Coefficient_2Lparma_1polyhedra_1library_By_1Reference_2
(JNIEnv* env, jobject j_this, jobject j_le,
 jobject j_num, jobject j_den, jobject j_ref_boolean) {
  try {
    require_java_value(j_ref_boolean, "null reference");
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    PPL_DIRTY_TEMP_COEFFICIENT(num);
    PPL_DIRTY_TEMP_COEFFICIENT(den);
    num = build_cxx_coeff(env, j_num);
    den = build_cxx_coeff(env, j_den);
    Linear_Expression le = build_cxx_linear_expression(env, j_le);
    bool b_value;
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this});
    if (this_ptr->@MAXMIN@(le, num, den, b_value)) {
      set_coefficient(env, j_num, build_java_coeff(env, num));
      set_coefficient(env, j_den, build_java_coeff(env, den));
      jobject j_boolean = bool_to_j_boolean_class(env, b_value);
      set_by_reference(env, j_ref_boolean, j_boolean);
      return true;
    }
    return false;
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_@CLASS@_@MAXMIN@_with_point_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1MAXMIN@__Lparma_1polyhedra_1library_Linear_1Expression_2Lparma_1polyhedra_1library_Coefficient_2Lparma_1polyhedra_1library_Coefficient_2Lparma_1polyhedra_1library_By_1Reference_2Lparma_1polyhedra_1library_Generator_2
(JNIEnv* env, jobject j_this, jobject j_le,
 jobject j_num, jobject j_den, jobject j_ref_boolean, jobject j_g) {
  try {
    require_java_value(j_ref_boolean, "null reference");
    require_java_value(j_g, "null generator");
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    PPL_DIRTY_TEMP_COEFFICIENT(num);
    PPL_DIRTY_TEMP_COEFFICIENT(den);
    num = build_cxx_coeff(env, j_num);
    den = build_cxx_coeff(env, j_den);
    Linear_Expression le = build_cxx_linear_expression(env, j_le);
    bool b_value;
    Generator g = point();
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this});
    if (this_ptr->@MAXMIN@(le, num, den, b_value, g)) {
      set_coefficient(env, j_num, build_java_coeff(env, num));
      set_coefficient(env, j_den, build_java_coeff(env, den));
      jobject j_boolean = bool_to_j_boolean_class(env, b_value);
      set_by_reference(env, j_ref_boolean, j_boolean);
      jobject j_g_result = build_java_generator(env, g);
      set_generator(env, j_g, j_g_result);
      return true;
    }
    return false;
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_@CLASS@_frequency_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_frequency
(JNIEnv* env, jobject j_this, jobject j_le,
 jobject j_freqn, jobject j_freqd, jobject j_valn, jobject j_vald) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    PPL_DIRTY_TEMP_COEFFICIENT(freqn);
    PPL_DIRTY_TEMP_COEFFICIENT(freqd);
    PPL_DIRTY_TEMP_COEFFICIENT(valn);
    PPL_DIRTY_TEMP_COEFFICIENT(vald);
    freqn = build_cxx_coeff(env, j_freqn);
    freqd = build_cxx_coeff(env, j_freqd);
    valn = build_cxx_coeff(env, j_valn);
    vald = build_cxx_coeff(env, j_vald);
    Linear_Expression le = build_cxx_linear_expression(env, j_le);
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this});
    if (this_ptr->frequency(le, freqn, freqd, valn, vald)) {
      set_coefficient(env, j_freqn, build_java_coeff(env, freqn));
      set_coefficient(env, j_freqd, build_java_coeff(env, freqd));
      set_coefficient(env, j_valn, build_java_coeff(env, valn));
      set_coefficient(env, j_vald, build_java_coeff(env, vald));
      return true;
    }
    return false;
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_@CLASS@_@COMPARISON@_@CLASS@_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1COMPARISON@
(JNIEnv* env, jobject j_this, jobject j_y) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    @CPP_CLASS@* y_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_y));
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this, j_y});
    return this_ptr->@COMPARISON@(*y_ptr);
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_@CLASS@_equals_@CLASS@_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_equals
(JNIEnv* env, jobject j_this, jobject j_y) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    @CPP_CLASS@* y_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_y));
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this, j_y});
    return *this_ptr == *y_ptr;
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_@CLASS@_hashcode_code',
`dnl
JNIEXPORT jint JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_hashCode
(JNIEnv* env, jobject j_this) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this});
    return this_ptr->hash_code();
  }
  CATCH_ALL;
  return 0;
}

')


m4_define(`ppl_@CLASS@_OK_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_OK
(JNIEnv* env, jobject j_this) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    const auto rounding_guard = prepare_java_domain_call(env, 0, true, {j_this});
    return this_ptr->OK();
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_add_1@1CLASS_REPRESENT@
(JNIEnv* env, jobject j_this, jobject j_c) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @!CLASS_REPRESENT@ c = build_cxx_@CLASS_REPRESENT@(env, j_c);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->add_@CLASS_REPRESENT@(c);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_refine_1with_1@1REFINE_REPRESENT@
(JNIEnv* env, jobject j_this, jobject j_c) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @!REFINE_REPRESENT@ c = build_cxx_@REFINE_REPRESENT@(env, j_c);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->refine_with_@REFINE_REPRESENT@(c);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@s_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_add_1@1CLASS_REPRESENT@s
(JNIEnv* env, jobject j_this, jobject j_cs) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @!CLASS_REPRESENT@_System cs = build_cxx_@CLASS_REPRESENT@_system(env, j_cs);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->add_@CLASS_REPRESENT@s(std::move(cs));
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_refine_1with_1@1REFINE_REPRESENT@s
(JNIEnv* env, jobject j_this, jobject j_cs) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @!REFINE_REPRESENT@_System cs
    = build_cxx_@REFINE_REPRESENT@_system(env, j_cs);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->refine_with_@REFINE_REPRESENT@s(cs);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_@BINOP@_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1BINOP@
(JNIEnv* env, jobject j_this, jobject j_y) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @CPP_CLASS@* y_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_y));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_y});
  this_ptr->@BINOP@(*y_ptr);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_positive_time_elapse_assign_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_positive_1time_1elapse_1assign
(JNIEnv* env, jobject j_this, jobject j_y) try {
  @TOPOLOGY@@CPP_CLASS@* this_ptr
    = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @TOPOLOGY@@CPP_CLASS@* y_ptr
    = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_y));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_y});
  this_ptr->positive_time_elapse_assign(*y_ptr);
}
CATCH_ALL;

')

m4_define(`ppl_@CLASS@_simplify_using_context_assign_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_simplify_1using_1context_1assign
(JNIEnv* env, jobject j_this, jobject j_y) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    @CPP_CLASS@* y_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_y));
    const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_y});
    return this_ptr->simplify_using_context_assign(*y_ptr);
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_@CLASS@_@AFFIMAGE@_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1AFFIMAGE@
(JNIEnv* env, jobject j_this, jobject j_v, jobject j_le, jobject j_c) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Variable v = build_cxx_variable(env, j_v);
  Linear_Expression le = build_cxx_linear_expression(env, j_le);
  PPL_DIRTY_TEMP_COEFFICIENT(c);
  c = build_cxx_coeff(env, j_c);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->@AFFIMAGE@(v, le, c);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_generalized_1@1AFFIMAGE@__Lparma_1polyhedra_1library_Linear_1Expression_2Lparma_1polyhedra_1library_Relation_1Symbol_2Lparma_1polyhedra_1library_Linear_1Expression_2
(JNIEnv* env, jobject j_this,
 jobject j_lhs, jobject j_relsym, jobject j_rhs) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Linear_Expression lhs = build_cxx_linear_expression(env, j_lhs);
  Linear_Expression rhs = build_cxx_linear_expression(env, j_rhs);
  Relation_Symbol relsym = build_cxx_relsym(env, j_relsym);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->generalized_@AFFIMAGE@(lhs, relsym, rhs);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_generalized_1@1AFFIMAGE@__Lparma_1polyhedra_1library_Variable_2Lparma_1polyhedra_1library_Relation_1Symbol_2Lparma_1polyhedra_1library_Linear_1Expression_2Lparma_1polyhedra_1library_Coefficient_2
(JNIEnv* env, jobject j_this,
 jobject j_v, jobject j_relsym, jobject j_le, jobject j_c) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Variable v = build_cxx_variable(env, j_v);
  Relation_Symbol relsym = build_cxx_relsym(env, j_relsym);
  Linear_Expression le = build_cxx_linear_expression(env, j_le);
  PPL_DIRTY_TEMP_COEFFICIENT(c);
  c = build_cxx_coeff(env, j_c);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->generalized_@AFFIMAGE@(v, relsym, le, c);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_generalized_1@1AFFIMAGE@_1lhs_1rhs_1with_1congruence
(JNIEnv* env, jobject j_this,
 jobject j_lhs, jobject j_relsym, jobject j_rhs, jobject j_modulus) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Linear_Expression lhs = build_cxx_linear_expression(env, j_lhs);
  Linear_Expression rhs = build_cxx_linear_expression(env, j_rhs);
  Relation_Symbol relsym = build_cxx_relsym(env, j_relsym);
  PPL_DIRTY_TEMP_COEFFICIENT(modulus);
  modulus = build_cxx_coeff(env, j_modulus);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->generalized_@AFFIMAGE@(lhs, relsym, rhs, modulus);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@CLASS@_generalized_1@1AFFIMAGE@_1with_1congruence
(JNIEnv* env, jobject j_this,
 jobject j_v, jobject j_relsym, jobject j_le, jobject j_c,
 jobject j_modulus) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Variable v = build_cxx_variable(env, j_v);
  Relation_Symbol relsym = build_cxx_relsym(env, j_relsym);
  Linear_Expression le = build_cxx_linear_expression(env, j_le);
  PPL_DIRTY_TEMP_COEFFICIENT(c);
  PPL_DIRTY_TEMP_COEFFICIENT(modulus);
  c = build_cxx_coeff(env, j_c);
  modulus = build_cxx_coeff(env, j_modulus);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->generalized_@AFFIMAGE@(v, relsym, le, c, modulus);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_bounded_@AFFIMAGE@_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_bounded_1@1AFFIMAGE@
(JNIEnv* env, jobject j_this,
 jobject j_v, jobject j_lhs, jobject j_rhs, jobject j_c) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Variable v = build_cxx_variable(env, j_v);
  Linear_Expression lhs = build_cxx_linear_expression(env, j_lhs);
  Linear_Expression rhs = build_cxx_linear_expression(env, j_rhs);
  PPL_DIRTY_TEMP_COEFFICIENT(c);
  c = build_cxx_coeff(env, j_c);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->bounded_@AFFIMAGE@(v, lhs, rhs, c);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_wrap_assign_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_wrap_1assign
(JNIEnv* env, jobject j_this, jobject j_vars,
 jobject j_w, jobject j_r, jobject j_o, jobject j_cs,
 jlong j_cx, jboolean j_wrap_individually) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Variables_Set vars = build_cxx_variables_set(env, j_vars);
  Bounded_Integer_Type_Width w = build_cxx_bounded_width(env, j_w);
  Bounded_Integer_Type_Representation r = build_cxx_bounded_rep(env, j_r);
  Bounded_Integer_Type_Overflow o = build_cxx_bounded_overflow(env, j_o);
  Constraint_System cs = build_cxx_constraint_system(env, j_cs);
  unsigned cx = jtype_to_unsigned<unsigned int>(j_cx);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->wrap_assign(vars, w, r, o, &cs, cx, j_wrap_individually);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1WIDEN@_1widening_1assign
(JNIEnv* env, jobject j_this, jobject j_y, jobject j_by_ref_int) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @CPP_CLASS@* y_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_y));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_y});
  if (j_by_ref_int == nullptr) {
    this_ptr->@WIDEN@_widening_assign(*y_ptr);
  }
  else {
    jobject j_integer = get_by_reference(env, j_by_ref_int);
    unsigned int tokens =
      jtype_to_unsigned<unsigned int>(j_integer_to_j_int(env, j_integer));
    this_ptr->@WIDEN@_widening_assign(*y_ptr, &tokens);
    j_integer = j_int_to_j_integer(env, tokens);
    set_by_reference(env, j_by_ref_int, j_integer);
  }
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_widening_assign_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_widening_1assign
(JNIEnv* env, jobject j_this, jobject j_y, jobject j_by_ref_int) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @CPP_CLASS@* y_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_y));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_y});
  if (j_by_ref_int == nullptr)
    this_ptr->widening_assign(*y_ptr);
  else {
    jobject j_integer = get_by_reference(env, j_by_ref_int);
    unsigned int tokens =
      jtype_to_unsigned<unsigned int>(j_integer_to_j_int(env, j_integer));
    this_ptr->widening_assign(*y_ptr, &tokens);
    j_integer = j_int_to_j_integer(env, tokens);
    set_by_reference(env, j_by_ref_int, j_integer);
  }
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1EXTRAPOLATION@_1extrapolation_1assign
(JNIEnv* env, jobject j_this, jobject j_y, jobject j_by_ref_int) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @CPP_CLASS@* y_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_y));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_y});
  if (j_by_ref_int == nullptr)
    this_ptr->@EXTRAPOLATION@_extrapolation_assign(*y_ptr);
  else {
    jobject j_integer = get_by_reference(env, j_by_ref_int);
    unsigned int tokens =
      jtype_to_unsigned<unsigned int>(j_integer_to_j_int(env, j_integer));
    this_ptr->@EXTRAPOLATION@_extrapolation_assign(*y_ptr, &tokens);
    j_integer = j_int_to_j_integer(env, tokens);
    set_by_reference(env, j_by_ref_int, j_integer);
  }
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1EXTRAPOLATION@_1narrowing_1assign
(JNIEnv* env, jobject j_this, jobject j_y) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @CPP_CLASS@* y_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_y));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_y});
  this_ptr->@EXTRAPOLATION@_narrowing_assign(*y_ptr);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1LIMITEDBOUNDED@_1@1WIDENEXPN@_1extrapolation_1assign
(JNIEnv* env, jobject j_this, jobject j_y,
 jobject j_cs, jobject j_by_ref_int) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @CPP_CLASS@* y_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_y));
  @!CONSTRAINER@_System cs = build_cxx_@CONSTRAINER@_system(env, j_cs);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_y});
  if (j_by_ref_int == nullptr)
    this_ptr->@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign(*y_ptr, cs);
  else {
    jobject j_integer = get_by_reference(env, j_by_ref_int);
    unsigned int tokens =
      jtype_to_unsigned<unsigned int>(j_integer_to_j_int(env, j_integer));
    this_ptr->@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign
      (*y_ptr, cs, &tokens);
    j_integer = j_int_to_j_integer(env, tokens);
    set_by_reference(env, j_by_ref_int, j_integer);
  }
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_BGP99_1@1DISJUNCT_WIDEN@_1extrapolation_1assign
(JNIEnv* env, jobject j_this, jobject j_y, jobject j_disjuncts) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @CPP_CLASS@* y_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_y));
  unsigned int disjuncts =
    jtype_to_unsigned<unsigned int>(j_integer_to_j_int(env, j_disjuncts));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_y});
  this_ptr->BGP99_extrapolation_assign
    (*y_ptr,
     widen_fun_ref(&@DISJUNCT_TOPOLOGY@@A_DISJUNCT@::@DISJUNCT_WIDEN@_widening_assign),
     disjuncts);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_BHZ03_1@1A_DISJUNCT_WIDEN@_1@1DISJUNCT_WIDEN@_1widening_1assign
(JNIEnv* env, jobject j_this, jobject j_y) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  @CPP_CLASS@* y_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_y));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_y});
  this_ptr->BHZ03_widening_assign<@A_DISJUNCT_WIDEN@_Certificate>
    (*y_ptr,
     widen_fun_ref<@A_DISJUNCT@>(
       &@DISJUNCT_TOPOLOGY@@A_DISJUNCT@::@DISJUNCT_WIDEN@_widening_assign));
}
CATCH_ALL

')


m4_define(`ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_add_1space_1dimensions_1@1EMBEDPROJECT@
(JNIEnv* env, jobject j_this, jlong dim) try {
  dimension_type ppl_dim = jtype_to_unsigned<dimension_type>(dim);
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->add_space_dimensions_@EMBEDPROJECT@(ppl_dim);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_remove_space_dimensions_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_remove_1space_1dimensions
(JNIEnv* env, jobject j_this, jobject j_v_set) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Variables_Set v_set = build_cxx_variables_set(env, j_v_set);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->remove_space_dimensions(v_set);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_remove_higher_space_dimensions_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_remove_1higher_1space_1dimensions
(JNIEnv* env, jobject j_this, jlong dim) try {
  dimension_type ppl_dim = jtype_to_unsigned<dimension_type>(dim);
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->remove_higher_space_dimensions(ppl_dim);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_expand_space_dimension_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_expand_1space_1dimension
(JNIEnv* env, jobject j_this, jobject j_variable, jlong dim) try {
  dimension_type ppl_dim = jtype_to_unsigned<dimension_type>(dim);
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Variable v = build_cxx_variable(env, j_variable);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->expand_space_dimension(v, ppl_dim);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_fold_space_dimensions_code',
`dnl
JNIEXPORT void JNICALL Java_parma_1polyhedra_1library_@1CLASS@_fold_1space_1dimensions
(JNIEnv* env, jobject j_this, jobject j_v_set, jobject j_var) try {
  Variables_Set v_set = build_cxx_variables_set(env, j_v_set);
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Variable v = build_cxx_variable(env, j_var);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  this_ptr->fold_space_dimensions(v_set, v);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_map_space_dimensions_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_map_1space_1dimensions
(JNIEnv* env, jobject j_this, jobject j_p_func) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Partial_Function* p_func_ptr
    = reinterpret_cast<Partial_Function*>(get_domain_ptr(env, j_p_func));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this, j_p_func});
  this_ptr->map_space_dimensions(*p_func_ptr);
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_code',
`dnl
JNIEXPORT void JNICALL Java_parma_1polyhedra_1library_@1CLASS@_drop_1some_1non_1integer_1points__Lparma_1polyhedra_1library_Complexity_1Class_2
(JNIEnv* env, jobject j_this, jobject j_complexity) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  require_java_value(j_complexity, "null complexity class");
  jint j_complexity_int
    = env->CallIntMethod(j_complexity,
                         cached_FMIDs.Complexity_Class_ordinal_ID);
  CHECK_EXCEPTION_THROW(env);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  switch (j_complexity_int) {
  case 0:
    this_ptr->drop_some_non_integer_points(POLYNOMIAL_COMPLEXITY);
    break;
  case 1:
    this_ptr->drop_some_non_integer_points(SIMPLEX_COMPLEXITY);
    break;
  case 2:
    this_ptr->drop_some_non_integer_points(ANY_COMPLEXITY);
    break;
  default:
    PPL_JAVA_UNEXPECTED;
    break;
  }
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_2_code',
`dnl
JNIEXPORT void JNICALL Java_parma_1polyhedra_1library_@1CLASS@_drop_1some_1non_1integer_1points__Lparma_1polyhedra_1library_Variables_1Set_2Lparma_1polyhedra_1library_Complexity_1Class_2
(JNIEnv* env, jobject j_this, jobject j_v_set, jobject j_complexity) try {
  @CPP_CLASS@* this_ptr
    = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
  Variables_Set v_set = build_cxx_variables_set(env, j_v_set);
  require_java_value(j_complexity, "null complexity class");
  jint j_complexity_int
    = env->CallIntMethod(j_complexity,
                         cached_FMIDs.Complexity_Class_ordinal_ID);
  CHECK_EXCEPTION_THROW(env);
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {j_this});
  switch (j_complexity_int) {
  case 0:
    this_ptr->drop_some_non_integer_points(v_set, POLYNOMIAL_COMPLEXITY);
    break;
  case 1:
    this_ptr->drop_some_non_integer_points(v_set, SIMPLEX_COMPLEXITY);
    break;
  case 2:
    this_ptr->drop_some_non_integer_points(v_set, ANY_COMPLEXITY);
    break;
  default:
    PPL_JAVA_UNEXPECTED;
    break;
  }
}
CATCH_ALL

')

m4_define(`ppl_@CLASS@_string_code',
`dnl
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_toString
(JNIEnv* env, jobject j_this) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    std::ostringstream s;
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this});
    s << *this_ptr;
    std::string str = s.str();
    return env->NewStringUTF(str.c_str());
  }
  CATCH_ALL;
  return 0;
}

')

m4_define(`ppl_@CLASS@_@MEMBYTES@_code',
`dnl
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_@1MEMBYTES@
(JNIEnv* env, jobject j_this) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    const auto rounding_guard = prepare_java_domain_call(env, 0, true, {j_this});
    return java_unsigned_value(this_ptr->@MEMBYTES@());
  }
  CATCH_ALL;
  return 0;
}

')

m4_define(`ppl_@CLASS@_constrains_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_constrains
(JNIEnv* env, jobject j_this, jobject j_var) {
  try {
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    Variable v = build_cxx_variable(env, j_var);
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_this});
    return this_ptr->constrains(v);
  }
  CATCH_ALL;
  return false;
}

')

m4_define(`ppl_@CLASS@_ascii_dump_code',
`dnl
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    @CPP_CLASS@* this_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_this));
    std::ostringstream s;
    const auto rounding_guard = prepare_java_domain_call(env, 0, true, {j_this});
    this_ptr->ascii_dump(s);
    std::string str = s.str();
    return env->NewStringUTF(str.c_str());
  }
  CATCH_ALL;
  return 0;
}

')

m4_define(`ppl_@CLASS@_linear_@PARTITION@_code',
`dnl
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_@1TOPOLOGY@@1CLASS@_linear_1@PARTITION@
(JNIEnv* env, jclass, jobject j_p, jobject j_q) {
  try {
    @TOPOLOGY@@CPP_CLASS@* p_ptr
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p));
    @TOPOLOGY@@CPP_CLASS@* q_ptr
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_q));
      const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_p, j_q});
    std::pair<@TOPOLOGY@@CPP_CLASS@|COMMA|
              Pointset_Powerset<NNC_Polyhedron> >
      r = linear_partition(*p_ptr, *q_ptr);

    auto r1 = std::make_unique<@TOPOLOGY@@CPP_CLASS@>(0, EMPTY);
    auto r2 = std::make_unique<Pointset_Powerset<NNC_Polyhedron>>(0, EMPTY);
    swap(*r1, r.first);
    swap(*r2, r.second);

    jclass j_pair_class = env->FindClass("parma_polyhedra_library/Pair");
    CHECK_RESULT_THROW(env, j_pair_class);
    jmethodID j_ctr_id_pair = env->GetMethodID(j_pair_class, "<init>", "()V");
    CHECK_RESULT_THROW(env, j_ctr_id_pair);
    jobject j_pair_obj = env->NewObject(j_pair_class, j_ctr_id_pair);
    CHECK_RESULT_RETURN(env, j_pair_obj, 0);

    jclass j_class_r1 = env->FindClass("parma_polyhedra_library/@TOPOLOGY@@CLASS@");
    CHECK_RESULT_THROW(env, j_class_r1);
    jmethodID j_ctr_id_r1 = env->GetMethodID(j_class_r1, "<init>", "()V");
    CHECK_RESULT_THROW(env, j_ctr_id_r1);
    jobject j_obj_r1 = env->NewObject(j_class_r1, j_ctr_id_r1);
    CHECK_RESULT_RETURN(env, j_obj_r1, 0);

    jclass j_class_r2 = env->FindClass("parma_polyhedra_library/Pointset_Powerset_NNC_Polyhedron");
    CHECK_RESULT_THROW(env, j_class_r2);
    jmethodID j_ctr_id_r2 = env->GetMethodID(j_class_r2, "<init>", "()V");
    CHECK_RESULT_THROW(env, j_ctr_id_r2);
    jobject j_obj_r2 = env->NewObject(j_class_r2, j_ctr_id_r2);
    CHECK_RESULT_RETURN(env, j_obj_r2, 0);
    set_pair_element(env, j_pair_obj, 0, j_obj_r1);
    set_pair_element(env, j_pair_obj, 1, j_obj_r2);
    set_ptr(env, j_obj_r1, r1.release());
    set_ptr(env, j_obj_r2, r2.release());
    return j_pair_obj;
  }
  CATCH_ALL;
  return 0;
}

')

m4_define(`ppl_@CLASS@_approximate_@PARTITION@_code',
`dnl
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_approximate_1@PARTITION@
(JNIEnv* env, jclass, jobject j_p, jobject j_q, jobject j_ref_finite_bool) {
  try {
    require_java_value(j_ref_finite_bool, "null reference");
    @CPP_CLASS@* p_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_p));
    @CPP_CLASS@* q_ptr
      = reinterpret_cast<@CPP_CLASS@*>(get_domain_ptr(env, j_q));
    bool b_finite_val;
      const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_p, j_q});
    std::pair<@CPP_CLASS@|COMMA| Pointset_Powerset<Grid> >
      r = approximate_partition(*p_ptr, *q_ptr, b_finite_val);

    auto r1 = std::make_unique<@CPP_CLASS@>(0, EMPTY);
    auto r2 = std::make_unique<Pointset_Powerset<Grid>>(0, EMPTY);
    swap(*r1, r.first);
    swap(*r2, r.second);

    jclass j_pair_class = env->FindClass("parma_polyhedra_library/Pair");
    CHECK_RESULT_THROW(env, j_pair_class);
    jmethodID j_ctr_id_pair = env->GetMethodID(j_pair_class, "<init>", "()V");
    CHECK_RESULT_THROW(env, j_ctr_id_pair);
    jobject j_pair_obj = env->NewObject(j_pair_class, j_ctr_id_pair);
    CHECK_RESULT_RETURN(env, j_pair_obj, 0);

    jclass j_class_r1 = env->FindClass("parma_polyhedra_library/@CLASS@");
    CHECK_RESULT_THROW(env, j_class_r1);
    jmethodID j_ctr_id_r1 = env->GetMethodID(j_class_r1, "<init>", "()V");
    CHECK_RESULT_THROW(env, j_ctr_id_r1);
    jobject j_obj_r1 = env->NewObject(j_class_r1, j_ctr_id_r1);
    CHECK_RESULT_RETURN(env, j_obj_r1, 0);

    jclass j_class_r2
      = env->FindClass("parma_polyhedra_library/Pointset_Powerset_Grid");
    CHECK_RESULT_THROW(env, j_class_r2);
    jmethodID j_ctr_id_r2 = env->GetMethodID(j_class_r2, "<init>", "()V");
    CHECK_RESULT_THROW(env, j_ctr_id_r2);
    jobject j_obj_r2 = env->NewObject(j_class_r2, j_ctr_id_r2);
    CHECK_RESULT_RETURN(env, j_obj_r2, 0);
    set_pair_element(env, j_pair_obj, 0, j_obj_r1);
    set_pair_element(env, j_pair_obj, 1, j_obj_r2);
    jobject j_finite_bool = bool_to_j_boolean_class(env, b_finite_val);
    set_by_reference(env, j_ref_finite_bool, j_finite_bool);
    set_ptr(env, j_obj_r1, r1.release());
    set_ptr(env, j_obj_r2, r2.release());
    return j_pair_obj;
  }
  CATCH_ALL;
  return 0;
}

')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ ppl_java_Termination.cc << ___END_OF_FILE___

// javac -h emits this header only when Termination has native methods.
`#'include "parma_polyhedra_library_Termination.h"

JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_Termination_termination_1test_1@TERMINATION_ID@_1@1TOPOLOGY@@1CLASS@
(JNIEnv* env, jclass, jobject j_p) {
  try {
    @TOPOLOGY@@CPP_CLASS@* p_ptr
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p));
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_p});
    return termination_test_@TERMINATION_ID@(*p_ptr);
  }
  CATCH_ALL;
  return 0;
}

')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ ppl_java_Termination.cc << ___END_OF_FILE___

JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_Termination_termination_1test_1@TERMINATION_ID@_1@1TOPOLOGY@@1CLASS@_12
(JNIEnv* env, jclass, jobject j_p_before, jobject j_p_after) {
  try {
    @TOPOLOGY@@CPP_CLASS@* p_ptr_before
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p_before));
    @TOPOLOGY@@CPP_CLASS@* p_ptr_after
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p_after));
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_p_before, j_p_after});
    return termination_test_@TERMINATION_ID@_2(*p_ptr_before, *p_ptr_after);
  }
  CATCH_ALL;
  return 0;
}

')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ ppl_java_Termination.cc << ___END_OF_FILE___

JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_Termination_one_1affine_1ranking_1function_1@TERMINATION_ID@_1@1TOPOLOGY@@1CLASS@
(JNIEnv* env, jclass, jobject j_p, jobject j_g) {
  try {
    @TOPOLOGY@@CPP_CLASS@* p_ptr
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p));
    Generator g(point());
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_p});
    if (one_affine_ranking_function_@TERMINATION_ID@(*p_ptr, g)) {
      jobject j_g_result = build_java_generator(env, g);;
      set_generator(env, j_g, j_g_result);
      return true;
    }
    return false;
  }
  CATCH_ALL;
  return 0;
}

')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ ppl_java_Termination.cc << ___END_OF_FILE___

JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_Termination_one_1affine_1ranking_1function_1@TERMINATION_ID@_1@1TOPOLOGY@@1CLASS@_12
(JNIEnv* env, jclass, jobject j_p_before, jobject j_p_after, jobject j_g) {
  try {
    @TOPOLOGY@@CPP_CLASS@* p_ptr_before
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p_before));
    @TOPOLOGY@@CPP_CLASS@* p_ptr_after
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p_after));
    Generator g(point());
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {j_p_before, j_p_after});
    if (one_affine_ranking_function_@TERMINATION_ID@_2(*p_ptr_before, *p_ptr_after, g)) {
      jobject j_g_result = build_java_generator(env, g);;
      set_generator(env, j_g, j_g_result);
      return true;
    }
    return false;
  }
  CATCH_ALL;
  return 0;
}

')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ ppl_java_Termination.cc << ___END_OF_FILE___

JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Termination_all_1affine_1ranking_1functions_1@TERMINATION_ID@_1@1TOPOLOGY@@1CLASS@
(JNIEnv* env, jclass, jobject j_p, jobject j_ph) {
  try {
    @TOPOLOGY@@CPP_CLASS@* p_ptr
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p));
    const auto rounding_guard = prepare_java_domain_call(env, 2, false, {j_p, j_ph});
    @A_TERMINATION_ID@Polyhedron result;
    all_affine_ranking_functions_@TERMINATION_ID@(*p_ptr, result);
    swap(result, *static_cast<Polyhedron*>(get_ptr(env, j_ph)));
  }
  CATCH_ALL;
}

')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ ppl_java_Termination.cc << ___END_OF_FILE___

JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Termination_all_1affine_1ranking_1functions_1@TERMINATION_ID@_1@1TOPOLOGY@@1CLASS@_12
(JNIEnv* env, jclass, jobject j_p_before, jobject j_p_after, jobject j_ph) {
  try {
    @TOPOLOGY@@CPP_CLASS@* p_ptr_before
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p_before));
    @TOPOLOGY@@CPP_CLASS@* p_ptr_after
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p_after));
    const auto rounding_guard = prepare_java_domain_call(env, 4, false, {j_p_before, j_p_after, j_ph});
    @A_TERMINATION_ID@Polyhedron result;
    all_affine_ranking_functions_@TERMINATION_ID@_2(*p_ptr_before, *p_ptr_after, result);
    swap(result, *static_cast<Polyhedron*>(get_ptr(env, j_ph)));
  }
  CATCH_ALL;
}

')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ ppl_java_Termination.cc << ___END_OF_FILE___

JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Termination_all_1affine_1quasi_1ranking_1functions_1MS_1@1TOPOLOGY@@1CLASS@
(JNIEnv* env, jclass, jobject j_p,
 jobject j_ph_decreasing, jobject j_ph_bounded) {
  try {
    @TOPOLOGY@@CPP_CLASS@* p_ptr
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p));
    const auto rounding_guard = prepare_java_domain_call(env, 6, false, {j_p, j_ph_decreasing, j_ph_bounded});
    auto& decreasing = Interfaces::closed_polyhedron_for_interfaces(
      *static_cast<Polyhedron*>(get_ptr(env, j_ph_decreasing)));
    auto& bounded = Interfaces::closed_polyhedron_for_interfaces(
      *static_cast<Polyhedron*>(get_ptr(env, j_ph_bounded)));
    C_Polyhedron new_decreasing;
    C_Polyhedron new_bounded;
    all_affine_quasi_ranking_functions_MS(*p_ptr, new_decreasing, new_bounded);
    swap(decreasing, new_decreasing);
    swap(bounded, new_bounded);
  }
  CATCH_ALL;
}

')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ ppl_java_Termination.cc << ___END_OF_FILE___

JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Termination_all_1affine_1quasi_1ranking_1functions_1MS_1@1TOPOLOGY@@1CLASS@_12
(JNIEnv* env, jclass, jobject j_p_before, jobject j_p_after,
 jobject j_ph_decreasing, jobject j_ph_bounded) {
  try {
    @TOPOLOGY@@CPP_CLASS@* p_ptr_before
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p_before));
    @TOPOLOGY@@CPP_CLASS@* p_ptr_after
      = reinterpret_cast<@TOPOLOGY@@CPP_CLASS@*>(get_domain_ptr(env, j_p_after));
    const auto rounding_guard = prepare_java_domain_call(env, 12, false, {j_p_before, j_p_after, j_ph_decreasing, j_ph_bounded});
    auto& decreasing = Interfaces::closed_polyhedron_for_interfaces(
      *static_cast<Polyhedron*>(get_ptr(env, j_ph_decreasing)));
    auto& bounded = Interfaces::closed_polyhedron_for_interfaces(
      *static_cast<Polyhedron*>(get_ptr(env, j_ph_bounded)));
    C_Polyhedron new_decreasing;
    C_Polyhedron new_bounded;
    all_affine_quasi_ranking_functions_MS_2(*p_ptr_before, *p_ptr_after, new_decreasing, new_bounded);
    swap(decreasing, new_decreasing);
    swap(bounded, new_bounded);
  }
  CATCH_ALL;
}

')

m4_define(`ppl_C_@CLASS@_HH95_extrapolation_assign_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_C_1@1CLASS@_HH95_1extrapolation_1assign
(JNIEnv* env, jobject self, jobject rhs) try {
  C_Polyhedron& value = Interfaces::closed_polyhedron_for_interfaces(
    *reinterpret_cast<Polyhedron*>(get_domain_ptr(env, self)));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {self, rhs});
  value.HH95_extrapolation_assign(
    Interfaces::closed_polyhedron_for_interfaces(
      *reinterpret_cast<Polyhedron*>(get_domain_ptr(env, rhs))));
}
CATCH_ALL

')


m4_define(`ppl_C_@CLASS@_HPW01_extrapolation_assign_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_C_1@1CLASS@_HPW01_1extrapolation_1assign
(JNIEnv* env, jobject self, jobject rhs) try {
  C_Polyhedron& value = Interfaces::closed_polyhedron_for_interfaces(
    *reinterpret_cast<Polyhedron*>(get_domain_ptr(env, self)));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {self, rhs});
  value.HPW01_extrapolation_assign(
    Interfaces::closed_polyhedron_for_interfaces(
      *reinterpret_cast<Polyhedron*>(get_domain_ptr(env, rhs))));
}
CATCH_ALL

')


m4_define(`ppl_C_@CLASS@_refine_with_chvatal_cuts_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_C_1@1CLASS@_refine_1with_1chvatal_1cuts
(JNIEnv* env, jobject self, jlong budget) try {
  C_Polyhedron& value = Interfaces::closed_polyhedron_for_interfaces(
    *reinterpret_cast<Polyhedron*>(get_domain_ptr(env, self)));
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {self});
  value.refine_with_chvatal_cuts(jtype_to_unsigned<dimension_type>(budget));
}
CATCH_ALL

')


m4_define(`ppl_@CLASS@_time_elapse_assign_with_generators_code',
`dnl
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_time_1elapse_1assign_1with_1generators
(JNIEnv* env, jobject self, jobject rates) try {
  Polyhedron& ph = *reinterpret_cast<Polyhedron*>(get_domain_ptr(env, self));
  Generator_System gs = build_cxx_generator_system(env, rates);
  Interfaces::complete_generator_space_for_interfaces(gs, ph.space_dimension());
  const auto rounding_guard = prepare_java_domain_call(env, 1, false, {self});
  ph.time_elapse_assign(gs);
}
CATCH_ALL

')


m4_define(`ppl_@CLASS@_contains_integer_point_in_dimensions_code',
`dnl
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_@1CLASS@_contains_1integer_1point_1in_1dimensions
(JNIEnv* env, jobject self, jobject integers) {
  try {
    const Polyhedron& ph = *reinterpret_cast<Polyhedron*>(get_domain_ptr(env, self));
    const auto rounding_guard = prepare_java_domain_call(env, 0, false, {self});
    return ph.contains_integer_point(build_cxx_variables_set(env, integers));
  }
  CATCH_ALL;
  return false;
}

')
