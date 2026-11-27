/* PPL Java interface common routines implementation.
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

#include "ppl_java_common_defs.hh"

#include <deque>
#include <memory>
#include <type_traits>
#include <vector>

namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace Java {

//! Define class and field/method ID caches.
//! @satisfies PPL-SPEC-001689
Java_Class_Cache cached_classes;
/*! @satisfies PPL-SPEC-001689 */
Java_FMID_Cache cached_FMIDs;
/*! @satisfies PPL-SPEC-001689 */
PPL_TLS Java_TLS_Cache cached_TLSs;

/*! @satisfies PPL-SPEC-001689 */
Java_Class_Cache::Java_Class_Cache() {
  // Java Virtual Machine pointer.
  jvm = nullptr;
  // Non-PPL classes.
  Boolean = nullptr;
  Integer = nullptr;
  Long = nullptr;
  Iterator = nullptr;
  // PPL classes.
  Artificial_Parameter = nullptr;
  Artificial_Parameter_Sequence = nullptr;
  Bounded_Integer_Type_Overflow = nullptr;
  Bounded_Integer_Type_Representation = nullptr;
  Bounded_Integer_Type_Width = nullptr;
  By_Reference = nullptr;
  Coefficient = nullptr;
  Congruence = nullptr;
  Constraint = nullptr;
  Generator = nullptr;
  Grid_Generator = nullptr;
  Generator_Type = nullptr;
  Grid_Generator_Type = nullptr;
  Constraint_System = nullptr;
  Congruence_System = nullptr;
  Generator_System = nullptr;
  Grid_Generator_System = nullptr;
  Linear_Expression = nullptr;
  Linear_Expression_Coefficient = nullptr;
  Linear_Expression_Difference = nullptr;
  Linear_Expression_Sum = nullptr;
  Linear_Expression_Times = nullptr;
  Linear_Expression_Unary_Minus = nullptr;
  Linear_Expression_Variable = nullptr;
  MIP_Problem_Status = nullptr;
  Optimization_Mode = nullptr;
  Pair = nullptr;
  PIP_Problem_Control_Parameter_Name = nullptr;
  PIP_Problem_Control_Parameter_Value = nullptr;
  PIP_Problem_Status = nullptr;
  Poly_Con_Relation = nullptr;
  Poly_Gen_Relation = nullptr;
  PPL_Object = nullptr;
  Relation_Symbol = nullptr;
  Variable = nullptr;
  Variables_Set = nullptr;
}

/*! @satisfies PPL-SPEC-001689 */
void
Java_Class_Cache::init_cache(JNIEnv* env, jclass& field, const char* name) {
  delete_global_ref(env, field);
  jclass jni_class = env->FindClass(name);
  CHECK_RESULT_ASSERT(env, jni_class);
  field = (jclass) env->NewGlobalRef(jni_class);
  CHECK_RESULT_ASSERT(env, field);
}

/*! @satisfies PPL-SPEC-001689 */
void
Java_Class_Cache::init_cache(JNIEnv* env) {
  assert(env != nullptr);
  // Java Virtual Machine pointer.
  env->GetJavaVM(&jvm);
  // Non-PPL classes.
  init_cache(env, Boolean, "java/lang/Boolean");
  init_cache(env, Integer, "java/lang/Integer");
  init_cache(env, Long, "java/lang/Long");
  init_cache(env, Iterator, "java/util/Iterator");
  // PPL classes.
  init_cache(env, Artificial_Parameter,
             "parma_polyhedra_library/Artificial_Parameter");
  init_cache(env, Artificial_Parameter_Sequence,
             "parma_polyhedra_library/Artificial_Parameter_Sequence");
  init_cache(env, Bounded_Integer_Type_Overflow,
             "parma_polyhedra_library/Bounded_Integer_Type_Overflow");
  init_cache(env, Bounded_Integer_Type_Representation,
             "parma_polyhedra_library/Bounded_Integer_Type_Representation");
  init_cache(env, Bounded_Integer_Type_Width,
             "parma_polyhedra_library/Bounded_Integer_Type_Width");
  init_cache(env, By_Reference, "parma_polyhedra_library/By_Reference");
  init_cache(env, Coefficient, "parma_polyhedra_library/Coefficient");
  init_cache(env, Congruence, "parma_polyhedra_library/Congruence");
  init_cache(env, Constraint, "parma_polyhedra_library/Constraint");
  init_cache(env, Generator, "parma_polyhedra_library/Generator");
  init_cache(env, Grid_Generator, "parma_polyhedra_library/Grid_Generator");
  init_cache(env, Generator_Type, "parma_polyhedra_library/Generator_Type");
  init_cache(env, Grid_Generator_Type,
             "parma_polyhedra_library/Grid_Generator_Type");
  init_cache(env, Constraint_System,
             "parma_polyhedra_library/Constraint_System");
  init_cache(env, Congruence_System,
             "parma_polyhedra_library/Congruence_System");
  init_cache(env, Generator_System,
             "parma_polyhedra_library/Generator_System");
  init_cache(env, Grid_Generator_System,
             "parma_polyhedra_library/Grid_Generator_System");
  init_cache(env, Linear_Expression,
             "parma_polyhedra_library/Linear_Expression");
  init_cache(env, Linear_Expression_Coefficient,
             "parma_polyhedra_library/Linear_Expression_Coefficient");
  init_cache(env, Linear_Expression_Difference,
             "parma_polyhedra_library/Linear_Expression_Difference");
  init_cache(env, Linear_Expression_Sum,
             "parma_polyhedra_library/Linear_Expression_Sum");
  init_cache(env, Linear_Expression_Times,
             "parma_polyhedra_library/Linear_Expression_Times");
  init_cache(env, Linear_Expression_Unary_Minus,
             "parma_polyhedra_library/Linear_Expression_Unary_Minus");
  init_cache(env, Linear_Expression_Variable,
             "parma_polyhedra_library/Linear_Expression_Variable");
  init_cache(env, MIP_Problem_Status,
             "parma_polyhedra_library/MIP_Problem_Status");
  init_cache(env, Optimization_Mode,
             "parma_polyhedra_library/Optimization_Mode");
  init_cache(env, Pair, "parma_polyhedra_library/Pair");
  init_cache(env, PIP_Problem_Control_Parameter_Name,
             "parma_polyhedra_library/PIP_Problem_Control_Parameter_Name");
  init_cache(env, PIP_Problem_Control_Parameter_Value,
             "parma_polyhedra_library/PIP_Problem_Control_Parameter_Value");
  init_cache(env, PIP_Problem_Status,
             "parma_polyhedra_library/PIP_Problem_Status");
  init_cache(env, Poly_Con_Relation,
             "parma_polyhedra_library/Poly_Con_Relation");
  init_cache(env, Poly_Gen_Relation,
             "parma_polyhedra_library/Poly_Gen_Relation");
  init_cache(env, PPL_Object, "parma_polyhedra_library/PPL_Object");
  init_cache(env, Relation_Symbol, "parma_polyhedra_library/Relation_Symbol");
  init_cache(env, Variable, "parma_polyhedra_library/Variable");
  init_cache(env, Variables_Set, "parma_polyhedra_library/Variables_Set");
}

/*! @satisfies PPL-SPEC-001689 */
void
Java_Class_Cache::clear_cache(JNIEnv* env, jclass& field) {
  delete_global_ref(env, field);
}

/*! @satisfies PPL-SPEC-001689 */
void
Java_Class_Cache::clear_cache(JNIEnv* env) {
  assert(env != nullptr);
  // Clearing the JVM pointer.
  jvm = nullptr;
  // Non-PPL classes.
  clear_cache(env, Boolean);
  clear_cache(env, Integer);
  clear_cache(env, Long);
  clear_cache(env, Iterator);
  // PPL classes.
  clear_cache(env, Artificial_Parameter);
  clear_cache(env, Artificial_Parameter_Sequence);
  clear_cache(env, Bounded_Integer_Type_Overflow);
  clear_cache(env, Bounded_Integer_Type_Representation);
  clear_cache(env, Bounded_Integer_Type_Width);
  clear_cache(env, By_Reference);
  clear_cache(env, Coefficient);
  clear_cache(env, Congruence);
  clear_cache(env, Constraint);
  clear_cache(env, Generator);
  clear_cache(env, Grid_Generator);
  clear_cache(env, Generator_Type);
  clear_cache(env, Grid_Generator_Type);
  clear_cache(env, Constraint_System);
  clear_cache(env, Congruence_System);
  clear_cache(env, Generator_System);
  clear_cache(env, Grid_Generator_System);
  clear_cache(env, Linear_Expression);
  clear_cache(env, Linear_Expression_Coefficient);
  clear_cache(env, Linear_Expression_Difference);
  clear_cache(env, Linear_Expression_Sum);
  clear_cache(env, Linear_Expression_Times);
  clear_cache(env, Linear_Expression_Unary_Minus);
  clear_cache(env, Linear_Expression_Variable);
  clear_cache(env, MIP_Problem_Status);
  clear_cache(env, Optimization_Mode);
  clear_cache(env, PIP_Problem_Status);
  clear_cache(env, Pair);
  clear_cache(env, Poly_Con_Relation);
  clear_cache(env, Poly_Gen_Relation);
  clear_cache(env, PPL_Object);
  clear_cache(env, Relation_Symbol);
  clear_cache(env, Variable);
  clear_cache(env, Variables_Set);
}

/*! @satisfies PPL-SPEC-001689 */
Java_TLS_Cache::Java_TLS_Cache() {
  // Variable_Stringifier.
  Variable_Stringifier_stringify_ID = nullptr;
  current_stringifier = nullptr;
}

/*! @satisfies PPL-SPEC-001689 */
void
Java_TLS_Cache::clear_Variable_Stringifier_data(JNIEnv* env) {
  cached_TLSs.Variable_Stringifier_stringify_ID = nullptr;
  delete_global_ref(env, cached_TLSs.current_stringifier);
}

/*! @satisfies PPL-SPEC-001689 */
void
Java_TLS_Cache::set_Variable_Stringifier_data(JNIEnv* env,
                                              jobject j_stringifier) {
  assert(j_stringifier != nullptr);
  // Delete previously cached values (if any).
  clear_Variable_Stringifier_data(env);
  // Compute new values for j_stringifier.
  jclass vs_class = env->GetObjectClass(j_stringifier);
  CHECK_RESULT_ASSERT(env, vs_class);
  jmethodID mID = env->GetMethodID(vs_class, "stringify",
                                   "(J)Ljava/lang/String;");
  CHECK_RESULT_ASSERT(env, mID);
  env->DeleteLocalRef(vs_class);
  jobject vs = (jobject) env->NewGlobalRef(j_stringifier);
  CHECK_RESULT_ASSERT(env, vs);
  // This global reference also keeps the class and its method ID alive.
  cached_TLSs.Variable_Stringifier_stringify_ID = mID;
  cached_TLSs.current_stringifier = vs;
}

/*! @satisfies PPL-SPEC-001689 */
Java_TLS_Cache::~Java_TLS_Cache() {
  if (current_stringifier != nullptr) {
    // Use cached Java Virtual Machine pointer to retrieve JNI env.
    JavaVM* jvm = cached_classes.jvm;
    JNIEnv *env = 0;
    jvm->AttachCurrentThread((void **)&env, nullptr);
    CHECK_EXCEPTION_ASSERT(env);
    clear_Variable_Stringifier_data(env);
  }
}

/*! @satisfies PPL-SPEC-001690 */
void
handle_exception(JNIEnv* env, const std::overflow_error& e) {
  jclass newExcCls
    = env->FindClass("parma_polyhedra_library/Overflow_Error_Exception");
  CHECK_RESULT_ASSERT(env, newExcCls);
  jint ret = env->ThrowNew(newExcCls, e.what());
  CHECK_RESULT_ABORT(env, ret == 0);
}

/*! @satisfies PPL-SPEC-001690 */
void
handle_exception(JNIEnv* env, const std::invalid_argument& e) {
  jclass newExcCls
    = env->FindClass("parma_polyhedra_library/Invalid_Argument_Exception");
  CHECK_RESULT_ASSERT(env, newExcCls);
  jint ret = env->ThrowNew(newExcCls, e.what());
  CHECK_RESULT_ABORT(env, ret == 0);
}

/*! @satisfies PPL-SPEC-001690 */
void
handle_exception(JNIEnv* env, const std::logic_error& e) {
  jclass newExcCls
    = env->FindClass("parma_polyhedra_library/Logic_Error_Exception");
  CHECK_RESULT_ASSERT(env, newExcCls);
  jint ret = env->ThrowNew(newExcCls, e.what());
  CHECK_RESULT_ABORT(env, ret == 0);
}

/*! @satisfies PPL-SPEC-001690 */
void
handle_exception(JNIEnv* env, const std::length_error& e) {
  jclass newExcCls
    = env->FindClass("parma_polyhedra_library/Length_Error_Exception");
  CHECK_RESULT_ASSERT(env, newExcCls);
  jint ret = env->ThrowNew(newExcCls, e.what());
  CHECK_RESULT_ABORT(env, ret == 0);
}

/*! @satisfies PPL-SPEC-001690 */
void
handle_exception(JNIEnv* env, const std::domain_error& e) {
  jclass newExcCls
    = env->FindClass("parma_polyhedra_library/Domain_Error_Exception");
  CHECK_RESULT_ASSERT(env, newExcCls);
  jint ret = env->ThrowNew(newExcCls, e.what());
  CHECK_RESULT_ABORT(env, ret == 0);
}

/*! @satisfies PPL-SPEC-001690 */
void
handle_exception(JNIEnv* env, const std::bad_alloc&) {
  jclass newExcCls
    = env->FindClass("java/lang/RuntimeException");
  CHECK_RESULT_ASSERT(env, newExcCls);
  jint ret = env->ThrowNew(newExcCls, "Out of memory");
  CHECK_RESULT_ABORT(env, ret == 0);
}

/*! @satisfies PPL-SPEC-001690 */
void
handle_exception(JNIEnv* env, const std::exception& e) {
  jclass newExcCls = env->FindClass("java/lang/RuntimeException");
  CHECK_RESULT_ASSERT(env, newExcCls);
  jint ret = env->ThrowNew(newExcCls, e.what());
  CHECK_RESULT_ABORT(env, ret == 0);
}

/*! @satisfies PPL-SPEC-001690 */
void
handle_exception(JNIEnv* env, const timeout_exception&) {
  jclass newExcCls
    = env->FindClass("parma_polyhedra_library/Timeout_Exception");
  CHECK_RESULT_ASSERT(env, newExcCls);
  jint ret = env->ThrowNew(newExcCls, "PPL timeout expired");
  CHECK_RESULT_ABORT(env, (ret == 0));
}

/*! @satisfies PPL-SPEC-001690 */
void
handle_exception(JNIEnv* env, const deterministic_timeout_exception&) {
  reset_deterministic_timeout();
  jclass newExcCls
    = env->FindClass("parma_polyhedra_library/Timeout_Exception");
  CHECK_RESULT_ASSERT(env, newExcCls);
  jint ret = env->ThrowNew(newExcCls, "PPL deterministic timeout expired");
  CHECK_RESULT_ABORT(env, (ret == 0));
}

/*! @satisfies PPL-SPEC-001690 */
void
handle_exception(JNIEnv* env) {
  jclass newExcCls = env->FindClass("java/lang/RuntimeException");
  CHECK_RESULT_ASSERT(env, newExcCls);
  jint ret = env->ThrowNew(newExcCls, "PPL bug: unknown exception raised");
  CHECK_RESULT_ABORT(env, ret == 0);
}

/*! @satisfies PPL-SPEC-001690 */
PPL_TLS Weightwatch* p_deterministic_timeout_object = nullptr;
//! Immutable notification identity, shared safely by independent TLS holders.
//! @satisfies PPL-SPEC-001690
static deterministic_timeout_exception deterministic_timeout_flag;

/*! @satisfies PPL-SPEC-001690 */
void
reset_deterministic_timeout() {
  delete p_deterministic_timeout_object;
  p_deterministic_timeout_object = nullptr;
  if (abandon_expensive_computations == &deterministic_timeout_flag) {
    abandon_expensive_computations = nullptr;
  }
}

/*! @satisfies PPL-SPEC-001690 */
deterministic_timeout_exception&
get_deterministic_timeout_flag() {
  return deterministic_timeout_flag;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_poly_gen_relation(JNIEnv* env, Poly_Gen_Relation& r) {
  jint j_value = 0;
  while (r != Poly_Gen_Relation::nothing()) {
    if (r.implies(Poly_Gen_Relation::subsumes())) {
      j_value += 1;
      r = r - Poly_Gen_Relation::subsumes();
    }
  }
  jobject ret = env->NewObject(cached_classes.Poly_Gen_Relation,
                               cached_FMIDs.Poly_Gen_Relation_init_ID,
                               j_value);
  CHECK_RESULT_THROW(env, ret);
  return ret;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_poly_con_relation(JNIEnv* env, Poly_Con_Relation& r) {
  jint j_value = 0;
  while (r != Poly_Con_Relation::nothing()) {
    if (r.implies(Poly_Con_Relation::is_disjoint())) {
      j_value += 1;
      r = r - Poly_Con_Relation::is_disjoint();
    }
    else if (r.implies(Poly_Con_Relation::strictly_intersects())) {
      j_value += 2;
      r = r - Poly_Con_Relation::strictly_intersects();
    }
    else if (r.implies(Poly_Con_Relation::is_included())) {
      j_value += 4;
      r = r - Poly_Con_Relation::is_included();
    }
    else if (r.implies(Poly_Con_Relation::saturates())) {
      j_value += 8;
      r = r - Poly_Con_Relation::saturates();
    }
  }
  jobject ret = env->NewObject(cached_classes.Poly_Con_Relation,
                               cached_FMIDs.Poly_Con_Relation_init_ID,
                               j_value);
  CHECK_RESULT_THROW(env, ret);
  return ret;
}


/*! @satisfies PPL-SPEC-001728 */
Congruence
build_cxx_congruence(JNIEnv* env, jobject j_congruence) {
  require_java_value(j_congruence, "null congruence");
  jobject j_mod
    = env->GetObjectField(j_congruence, cached_FMIDs.Congruence_mod_ID);
  jobject j_lhs
    = env->GetObjectField(j_congruence, cached_FMIDs.Congruence_lhs_ID);
  jobject j_rhs
    = env->GetObjectField(j_congruence, cached_FMIDs.Congruence_rhs_ID);
  PPL_DIRTY_TEMP_COEFFICIENT(ppl_modulus);
  ppl_modulus = build_cxx_coeff(env, j_mod);
  Linear_Expression lhs = build_cxx_linear_expression(env, j_lhs);
  Linear_Expression rhs = build_cxx_linear_expression(env, j_rhs);
  return (lhs %= rhs) / ppl_modulus;
}

/*! @satisfies PPL-SPEC-001728 */
PIP_Tree_Node::Artificial_Parameter
build_cxx_artificial_parameter(JNIEnv* env, jobject j_artificial_parameter) {
  require_java_value(j_artificial_parameter, "null artificial parameter");
  jobject j_le
    = env->GetObjectField(j_artificial_parameter,
                          cached_FMIDs.Artificial_Parameter_le_ID);
  jobject j_den
    = env->GetObjectField(j_artificial_parameter,
                          cached_FMIDs.Artificial_Parameter_den_ID);
  PPL_DIRTY_TEMP_COEFFICIENT(ppl_den);
  ppl_den = build_cxx_coeff(env, j_den);
  Linear_Expression le = build_cxx_linear_expression(env, j_le);
  PIP_Tree_Node::Artificial_Parameter art_param(le, ppl_den);
  return art_param;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
bool_to_j_boolean_class(JNIEnv* env, const bool value) {
  jobject ret = env->CallStaticObjectMethod(cached_classes.Boolean,
                                            cached_FMIDs.Boolean_valueOf_ID,
                                            static_cast<jboolean>(value));
  CHECK_EXCEPTION_THROW(env);
  return ret;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
j_long_to_j_long_class(JNIEnv* env, jlong jlong_value) {
  jobject ret = env->CallStaticObjectMethod(cached_classes.Long,
                                            cached_FMIDs.Long_valueOf_ID,
                                            jlong_value);
  CHECK_EXCEPTION_THROW(env);
  return ret;
}

/*! @satisfies PPL-SPEC-001728 */
jlong
j_long_class_to_j_long(JNIEnv* env, jobject j_long) {
  jlong ret = env->CallLongMethod(j_long, cached_FMIDs.Long_longValue_ID);
  CHECK_EXCEPTION_ASSERT(env);
  return ret;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
j_int_to_j_integer(JNIEnv* env, jint jint_value) {
  jobject ret = env->CallStaticObjectMethod(cached_classes.Integer,
                                            cached_FMIDs.Integer_valueOf_ID,
                                            jint_value);
  CHECK_EXCEPTION_THROW(env);
  return ret;
}

/*! @satisfies PPL-SPEC-001728 */
jint
j_integer_to_j_int(JNIEnv* env, jobject j_integer) {
  require_java_value(j_integer, "null integer");
  jint ret = env->CallIntMethod(j_integer, cached_FMIDs.Integer_intValue_ID);
  CHECK_EXCEPTION_THROW(env);
  return ret;
}

/*! @satisfies PPL-SPEC-001728 */
Variables_Set
build_cxx_variables_set(JNIEnv* env, jobject j_v_set) {
  require_java_value(j_v_set, "null variable set");
  // Get the iterator.
  jobject j_iter
    = env->CallObjectMethod(j_v_set, cached_FMIDs.Variables_Set_iterator_ID);
  CHECK_EXCEPTION_THROW(env);
  // Get method IDs from cache.
  jmethodID has_next_ID = cached_FMIDs.Variables_Set_Iterator_has_next_ID;
  jmethodID next_ID = cached_FMIDs.Variables_Set_Iterator_next_ID;
  // Initialize an empty set of variables.
  Variables_Set v_set;
  jobject j_variable;
  jboolean has_next_value = env->CallBooleanMethod(j_iter, has_next_ID);
  CHECK_EXCEPTION_THROW(env);
  while (has_next_value) {
    j_variable = env->CallObjectMethod(j_iter, next_ID);
    CHECK_EXCEPTION_THROW(env);
    v_set.insert(build_cxx_variable(env, j_variable));
    has_next_value = env->CallBooleanMethod(j_iter, has_next_ID);
    CHECK_EXCEPTION_THROW(env);
  }
  return v_set;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_variables_set(JNIEnv* env, const Variables_Set& v_set) {
  jobject j_vs = env->NewObject(cached_classes.Variables_Set,
                                cached_FMIDs.Variables_Set_init_ID);
  CHECK_RESULT_THROW(env, j_vs);
  for (const auto variable_id : v_set) {
    Variable var(variable_id);
    jobject j_variable = build_java_variable(env, var);
    env->CallBooleanMethod(j_vs,
                           cached_FMIDs.Variables_Set_add_ID,
                           j_variable);
    CHECK_EXCEPTION_THROW(env);
  }
  return j_vs;
}

/*! @satisfies PPL-SPEC-001728 */
Bounded_Integer_Type_Overflow
build_cxx_bounded_overflow(JNIEnv* env, jobject j_bounded_overflow) {
  require_java_value(j_bounded_overflow, "null bounded-integer overflow mode");
  jint bounded_overflow
    = env->CallIntMethod(j_bounded_overflow, cached_FMIDs.Bounded_Integer_Type_Overflow_ordinal_ID);
  CHECK_EXCEPTION_THROW(env);
  switch (bounded_overflow) {
  case 0:
    return OVERFLOW_WRAPS;
  case 1:
    return OVERFLOW_UNDEFINED;
  case 2:
    return OVERFLOW_IMPOSSIBLE;
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

/*! @satisfies PPL-SPEC-001728 */
Bounded_Integer_Type_Representation
build_cxx_bounded_rep(JNIEnv* env, jobject j_bounded_rep) {
  require_java_value(j_bounded_rep, "null bounded-integer representation");
  jint bounded_rep
    = env->CallIntMethod(j_bounded_rep, cached_FMIDs.Bounded_Integer_Type_Representation_ordinal_ID);
  CHECK_EXCEPTION_THROW(env);
  switch (bounded_rep) {
  case 0:
    return UNSIGNED;
  case 1:
    return SIGNED_2_COMPLEMENT;
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

/*! @satisfies PPL-SPEC-001728 */
Bounded_Integer_Type_Width
build_cxx_bounded_width(JNIEnv* env, jobject j_bounded_width) {
  require_java_value(j_bounded_width, "null bounded-integer width");
  jint bounded_width
    = env->CallIntMethod(j_bounded_width, cached_FMIDs.Bounded_Integer_Type_Width_ordinal_ID);
  CHECK_EXCEPTION_THROW(env);
  switch (bounded_width) {
  case 0:
    return BITS_8;
  case 1:
    return BITS_16;
  case 2:
    return BITS_32;
  case 3:
    return BITS_64;
  case 4:
    return BITS_128;
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

/*! @satisfies PPL-SPEC-001728 */
Relation_Symbol
build_cxx_relsym(JNIEnv* env, jobject j_relsym) {
  require_java_value(j_relsym, "null relation symbol");
  jint rel_sym
    = env->CallIntMethod(j_relsym, cached_FMIDs.Relation_Symbol_ordinal_ID);
  CHECK_EXCEPTION_THROW(env);
  switch (rel_sym) {
  case 0:
    return LESS_THAN;
  case 1:
    return LESS_OR_EQUAL;
  case 2:
    return EQUAL;
  case 3:
    return GREATER_OR_EQUAL;
  case 4:
    return GREATER_THAN;
  case 5:
    return NOT_EQUAL;
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

/*! @satisfies PPL-SPEC-001728 */
Optimization_Mode
build_cxx_optimization_mode(JNIEnv* env, jobject j_opt_mode) {
  require_java_value(j_opt_mode, "null optimization mode");
  jint opt_mode
    = env->CallIntMethod(j_opt_mode, cached_FMIDs.Optimization_Mode_ordinal_ID);
  CHECK_EXCEPTION_THROW(env);
  switch (opt_mode) {
  case 0:
    return MINIMIZATION;
  case 1:
    return MAXIMIZATION;
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_mip_status(JNIEnv* env, const MIP_Problem_Status& mip_status) {
  jfieldID fID;
  switch (mip_status) {
  case UNFEASIBLE_MIP_PROBLEM:
    fID = cached_FMIDs.MIP_Problem_Status_UNFEASIBLE_MIP_PROBLEM_ID;
    break;
  case UNBOUNDED_MIP_PROBLEM:
    fID = cached_FMIDs.MIP_Problem_Status_UNBOUNDED_MIP_PROBLEM_ID;
    break;
  case OPTIMIZED_MIP_PROBLEM:
    fID = cached_FMIDs.MIP_Problem_Status_OPTIMIZED_MIP_PROBLEM_ID;
    break;
  default:
    PPL_UNREACHABLE;
  }
  return env->GetStaticObjectField(cached_classes.MIP_Problem_Status, fID);
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_pip_status(JNIEnv* env, const PIP_Problem_Status& pip_status) {
  jfieldID fID;
  switch (pip_status) {
  case UNFEASIBLE_PIP_PROBLEM:
    fID = cached_FMIDs.PIP_Problem_Status_UNFEASIBLE_PIP_PROBLEM_ID;
    break;
  case OPTIMIZED_PIP_PROBLEM:
    fID = cached_FMIDs.PIP_Problem_Status_OPTIMIZED_PIP_PROBLEM_ID;
    break;
  default:
    PPL_UNREACHABLE;
  }
  return env->GetStaticObjectField(cached_classes.PIP_Problem_Status, fID);
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_optimization_mode(JNIEnv* env, const Optimization_Mode& opt_mode) {
  jfieldID fID;
  switch (opt_mode) {
  case MINIMIZATION:
    fID = cached_FMIDs.Optimization_Mode_MINIMIZATION_ID;
    break;
  case MAXIMIZATION:
    fID = cached_FMIDs.Optimization_Mode_MAXIMIZATION_ID;
    break;
  default:
    PPL_UNREACHABLE;
  }
  return env->GetStaticObjectField(cached_classes.Optimization_Mode, fID);
}

/*! @satisfies PPL-SPEC-001728 */
MIP_Problem::Control_Parameter_Name
build_cxx_control_parameter_name(JNIEnv* env, jobject j_cp_name) {
  require_java_value(j_cp_name, "null MIP control parameter name");
  jclass cp_name_class = env->GetObjectClass(j_cp_name);
  CHECK_RESULT_ASSERT(env, cp_name_class);
  jmethodID cp_name_ordinal_id
    = env->GetMethodID(cp_name_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, cp_name_ordinal_id);
  jint cp_name = env->CallIntMethod(j_cp_name, cp_name_ordinal_id);
  CHECK_EXCEPTION_THROW(env);
  if (cp_name == 0)
    return MIP_Problem::PRICING;
  else
    PPL_JAVA_UNEXPECTED;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_control_parameter_name
(JNIEnv* env,const MIP_Problem::Control_Parameter_Name& cp_name) {
  jclass j_cp_name_class
    = env->FindClass("parma_polyhedra_library/Control_Parameter_Name");
  CHECK_RESULT_ASSERT(env, j_cp_name_class);
  jfieldID cp_name_pricing_get_id
    = env->GetStaticFieldID(j_cp_name_class, "PRICING",
                            "Lparma_polyhedra_library/Control_Parameter_Name;");
  CHECK_RESULT_ASSERT(env, cp_name_pricing_get_id);
  if (cp_name == MIP_Problem::PRICING)
    return env->GetStaticObjectField(j_cp_name_class,
                                     cp_name_pricing_get_id);
  else
    PPL_UNREACHABLE;
}

/*! @satisfies PPL-SPEC-001728 */
MIP_Problem::Control_Parameter_Value
build_cxx_control_parameter_value(JNIEnv* env, jobject j_cp_value) {
  require_java_value(j_cp_value, "null MIP control parameter value");
  jclass cp_value_class = env->GetObjectClass(j_cp_value);
  CHECK_RESULT_ASSERT(env, cp_value_class);
  jmethodID cp_value_ordinal_id
    = env->GetMethodID(cp_value_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, cp_value_ordinal_id);
  jint cp_value = env->CallIntMethod(j_cp_value, cp_value_ordinal_id);
  CHECK_EXCEPTION_THROW(env);
  switch (cp_value) {
  case 0:
    return MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT;
  case 1:
    return MIP_Problem::PRICING_STEEPEST_EDGE_EXACT;
  case 2:
    return MIP_Problem::PRICING_TEXTBOOK;
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_control_parameter_value
(JNIEnv* env, const MIP_Problem::Control_Parameter_Value& cp_value) {
  jclass j_cp_value_class
    = env->FindClass("parma_polyhedra_library/Control_Parameter_Value");
  CHECK_RESULT_ASSERT(env, j_cp_value_class);
  const char* field_name;
  switch (cp_value) {
  case MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT:
    field_name = "PRICING_STEEPEST_EDGE_FLOAT";
    break;
  case MIP_Problem::PRICING_STEEPEST_EDGE_EXACT:
    field_name = "PRICING_STEEPEST_EDGE_EXACT";
    break;
  case MIP_Problem::PRICING_TEXTBOOK:
    field_name = "PRICING_TEXTBOOK";
    break;
  default:
    PPL_UNREACHABLE;
  }
  jfieldID fID = env->GetStaticFieldID(j_cp_value_class, field_name,
                                       "Lparma_polyhedra_library/Control_Parameter_Value;");
  CHECK_RESULT_ASSERT(env, fID);
  return env->GetStaticObjectField(j_cp_value_class, fID);
}

/*! @satisfies PPL-SPEC-001728 */
PIP_Problem::Control_Parameter_Name
build_cxx_pip_problem_control_parameter_name(JNIEnv* env, jobject j_cp_name) {
  require_java_value(j_cp_name, "null PIP control parameter name");
  jclass cp_name_class = env->GetObjectClass(j_cp_name);
  CHECK_RESULT_ASSERT(env, cp_name_class);
  jmethodID cp_name_ordinal_id
    = env->GetMethodID(cp_name_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, cp_name_ordinal_id);
  jint cp_name = env->CallIntMethod(j_cp_name, cp_name_ordinal_id);
  CHECK_EXCEPTION_THROW(env);
  switch (cp_name) {
  case 0:
    return PIP_Problem::CUTTING_STRATEGY;
  case 1:
    return PIP_Problem::PIVOT_ROW_STRATEGY;
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_pip_problem_control_parameter_name
(JNIEnv* env, const PIP_Problem::Control_Parameter_Name& cp_name) {
  jclass j_cp_name_class
    = env->FindClass("parma_polyhedra_library/PIP_Problem_Control_Parameter_Name");
  CHECK_RESULT_ASSERT(env, j_cp_name_class);
  jfieldID cp_name_cutting_strategy_get_id
    = env->GetStaticFieldID(j_cp_name_class, "CUTTING_STRATEGY",
                            "Lparma_polyhedra_library/PIP_Problem_Control_Parameter_Name;");
  CHECK_RESULT_ASSERT(env, cp_name_cutting_strategy_get_id);
  jfieldID cp_name_pivot_row_strategy_get_id
    = env->GetStaticFieldID(j_cp_name_class, "PIVOT_ROW_STRATEGY",
                            "Lparma_polyhedra_library/PIP_Problem_Control_Parameter_Name;");
  CHECK_RESULT_ASSERT(env, cp_name_pivot_row_strategy_get_id);
  switch (cp_name) {
  case PIP_Problem::CUTTING_STRATEGY:
    return env->GetStaticObjectField(j_cp_name_class,
                                     cp_name_cutting_strategy_get_id);
  case PIP_Problem::PIVOT_ROW_STRATEGY:
    return env->GetStaticObjectField(j_cp_name_class,
                                     cp_name_pivot_row_strategy_get_id);
  default:
    PPL_UNREACHABLE;
  }
}

/*! @satisfies PPL-SPEC-001728 */
PIP_Problem::Control_Parameter_Value
build_cxx_pip_problem_control_parameter_value(JNIEnv* env, jobject j_cp_value) {
  require_java_value(j_cp_value, "null PIP control parameter value");
  jclass cp_value_class = env->GetObjectClass(j_cp_value);
  CHECK_RESULT_ASSERT(env, cp_value_class);
  jmethodID cp_value_ordinal_id
    = env->GetMethodID(cp_value_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, cp_value_ordinal_id);
  jint cp_value = env->CallIntMethod(j_cp_value, cp_value_ordinal_id);
  CHECK_EXCEPTION_THROW(env);
  switch (cp_value) {
  case 0:
    return PIP_Problem::CUTTING_STRATEGY_FIRST;
  case 1:
    return PIP_Problem::CUTTING_STRATEGY_DEEPEST;
  case 2:
    return PIP_Problem::CUTTING_STRATEGY_ALL;
  case 3:
    return PIP_Problem::PIVOT_ROW_STRATEGY_FIRST;
  case 4:
    return PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN;
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_pip_problem_control_parameter_value
(JNIEnv* env, const PIP_Problem::Control_Parameter_Value& cp_value) {
  jclass j_cp_value_class
    = env->FindClass("parma_polyhedra_library/PIP_Problem_Control_Parameter_Value");
  CHECK_RESULT_ASSERT(env, j_cp_value_class);
  const char* field_name;
  switch (cp_value) {
  case PIP_Problem::CUTTING_STRATEGY_FIRST:
    field_name = "CUTTING_STRATEGY_FIRST";
    break;
  case PIP_Problem::CUTTING_STRATEGY_DEEPEST:
    field_name = "CUTTING_STRATEGY_DEEPEST";
    break;
  case PIP_Problem::CUTTING_STRATEGY_ALL:
    field_name = "CUTTING_STRATEGY_ALL";
    break;
  case PIP_Problem::PIVOT_ROW_STRATEGY_FIRST:
    field_name = "PIVOT_ROW_STRATEGY_FIRST";
    break;
  case PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN:
    field_name = "PIVOT_ROW_STRATEGY_MAX_COLUMN";
    break;
  default:
    PPL_UNREACHABLE;
  }
  jfieldID fID = env->GetStaticFieldID(j_cp_value_class, field_name,
                                       "Lparma_polyhedra_library/PIP_Problem_Control_Parameter_Value;");
  CHECK_RESULT_ASSERT(env, fID);
  return env->GetStaticObjectField(j_cp_value_class, fID);
}

/*! @satisfies PPL-SPEC-001728 */
Constraint
build_cxx_constraint(JNIEnv* env, jobject j_constraint) {
  require_java_value(j_constraint, "null constraint");
  jobject lhs_value
    = env->GetObjectField(j_constraint, cached_FMIDs.Constraint_lhs_ID);
  jobject rhs_value
    = env->GetObjectField(j_constraint, cached_FMIDs.Constraint_rhs_ID);
  jobject kind
    = env->GetObjectField(j_constraint, cached_FMIDs.Constraint_kind_ID);
  require_java_value(kind, "null relation symbol");
  Linear_Expression first_le = build_cxx_linear_expression(env, lhs_value);
  Linear_Expression second_le = build_cxx_linear_expression(env, rhs_value);
  jint rel_sym
    = env->CallIntMethod(kind, cached_FMIDs.Relation_Symbol_ordinal_ID);
  CHECK_EXCEPTION_THROW(env);
  switch (rel_sym) {
  case 0:
    return Constraint(first_le < second_le);
  case 1:
    return Constraint(first_le <= second_le);
  case 2:
    return Constraint(first_le == second_le);
  case 3:
    return Constraint(first_le >= second_le);
  case 4:
    return Constraint(first_le > second_le);
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

namespace {

// Traversal work outlives individual local reference frames. Retain pending
// Java nodes with global references and release them even if conversion throws.
struct Expression_Reference_Deleter {
  JNIEnv* env = nullptr;

  void operator()(jobject ref) const noexcept {
    env->DeleteGlobalRef(ref);
  }
};

using Expression_Reference
  = std::unique_ptr<std::remove_pointer_t<jobject>, Expression_Reference_Deleter>;

class Expression_Local_Frame {
public:
  explicit Expression_Local_Frame(JNIEnv* env) : env_(env) {
    if (env_->PushLocalFrame(8) < 0) {
      CHECK_EXCEPTION_THROW(env_);
      throw std::bad_alloc();
    }
  }

  ~Expression_Local_Frame() {
    env_->PopLocalFrame(nullptr);
  }

  Expression_Local_Frame(const Expression_Local_Frame&) = delete;
  Expression_Local_Frame& operator=(const Expression_Local_Frame&) = delete;

private:
  JNIEnv* const env_;
};

enum class Expression_Action {
  VISIT, SUM, DIFFERENCE, SCALE, NEGATE
};

struct Expression_Job {
  Expression_Action action;
  Expression_Reference node;
  Coefficient factor = 0;
};

} // namespace

/*! @satisfies PPL-SPEC-001728 */
Linear_Expression
build_cxx_linear_expression(JNIEnv* env, jobject j_le) {
  CHECK_EXCEPTION_THROW(env);
  using Action = Expression_Action;
  std::vector<Expression_Job> work;
  std::deque<Linear_Expression> values;
  const auto schedule = [&](jobject node) {
    require_java_value(node, "null linear expression");
    Expression_Reference reference(env->NewGlobalRef(node), {env});
    CHECK_EXCEPTION_THROW(env);
    if (!reference) {
      throw std::bad_alloc();
    }
    work.push_back({Action::VISIT, std::move(reference)});
  };

  schedule(j_le);
  while (!work.empty()) {
    const Expression_Job job = std::move(work.back());
    work.pop_back();

    // Apply the original operators to each complete pair of operands. In
    // particular, keep the same intermediate arithmetic for bounded profiles.
    switch (job.action) {
    case Action::SUM:
    case Action::DIFFERENCE: {
      const auto& rhs = values.back();
      const auto& lhs = values[values.size() - 2];
      Linear_Expression result = job.action == Action::SUM ? lhs + rhs : lhs - rhs;
      values.pop_back();
      values.back().m_swap(result);
      continue;
    }
    case Action::SCALE:
      values.back() *= job.factor;
      continue;
    case Action::NEGATE:
      neg_assign(values.back());
      continue;
    case Action::VISIT:
      break;
    }

    const Expression_Local_Frame local_frame(env);
    const jobject node = job.node.get();
    if (env->IsInstanceOf(node, cached_classes.Linear_Expression_Variable)) {
      const jlong var_id
        = env->CallLongMethod(node, cached_FMIDs.Linear_Expression_Variable_var_id_ID);
      CHECK_EXCEPTION_THROW(env);
      values.emplace_back(Variable(jtype_to_unsigned<dimension_type>(var_id)));
      continue;
    }
    if (env->IsInstanceOf(node, cached_classes.Linear_Expression_Coefficient)) {
      jobject coeff
        = env->GetObjectField(node, cached_FMIDs.Linear_Expression_Coefficient_coeff_ID);
      CHECK_EXCEPTION_THROW(env);
      values.emplace_back(build_cxx_coeff(env, coeff));
      continue;
    }
    const bool is_sum = env->IsInstanceOf(node, cached_classes.Linear_Expression_Sum);
    if (is_sum || env->IsInstanceOf(node, cached_classes.Linear_Expression_Difference)) {
      const jfieldID rhs_id = is_sum ? cached_FMIDs.Linear_Expression_Sum_rhs_ID
                                    : cached_FMIDs.Linear_Expression_Difference_rhs_ID;
      const jfieldID lhs_id = is_sum ? cached_FMIDs.Linear_Expression_Sum_lhs_ID
                                    : cached_FMIDs.Linear_Expression_Difference_lhs_ID;
      work.push_back({is_sum ? Action::SUM : Action::DIFFERENCE, {}});
      jobject rhs = env->GetObjectField(node, rhs_id);
      CHECK_EXCEPTION_THROW(env);
      schedule(rhs);
      jobject lhs = env->GetObjectField(node, lhs_id);
      CHECK_EXCEPTION_THROW(env);
      schedule(lhs);
      continue;
    }
    if (env->IsInstanceOf(node, cached_classes.Linear_Expression_Times)) {
      jobject coeff
        = env->GetObjectField(node, cached_FMIDs.Linear_Expression_Times_coeff_ID);
      CHECK_EXCEPTION_THROW(env);
      work.push_back({Action::SCALE, {}, build_cxx_coeff(env, coeff)});
      jobject operand
        = env->GetObjectField(node, cached_FMIDs.Linear_Expression_Times_lin_expr_ID);
      CHECK_EXCEPTION_THROW(env);
      schedule(operand);
      continue;
    }
    if (env->IsInstanceOf(node, cached_classes.Linear_Expression_Unary_Minus)) {
      work.push_back({Action::NEGATE, {}});
      jobject operand
        = env->GetObjectField(node, cached_FMIDs.Linear_Expression_Unary_Minus_arg_ID);
      CHECK_EXCEPTION_THROW(env);
      schedule(operand);
      continue;
    }
    PPL_JAVA_UNEXPECTED;
  }

  PPL_ASSERT(values.size() == 1);
  return values.back();
}

/*! @satisfies PPL-SPEC-001728 */
Generator
build_cxx_generator(JNIEnv* env, jobject j_generator) {
  require_java_value(j_generator, "null generator");
  jobject j_le
    = env->GetObjectField(j_generator, cached_FMIDs.Generator_le_ID);
  jobject generator_type
    = env->GetObjectField(j_generator, cached_FMIDs.Generator_gt_ID);
  jint generator_type_ordinal
    = env->CallIntMethod(generator_type,
                         cached_FMIDs.Generator_Type_ordinal_ID);
  CHECK_EXCEPTION_THROW(env);
  switch (generator_type_ordinal) {
  case 0:
    return line(build_cxx_linear_expression(env, j_le));
  case 1:
    return ray(build_cxx_linear_expression(env, j_le));
  case 2:
    {
      jobject j_div
        = env->GetObjectField(j_generator, cached_FMIDs.Generator_div_ID);
      return point(build_cxx_linear_expression(env, j_le),
                   build_cxx_coeff(env, j_div));
    }
  case 3:
    {
      jobject j_div
        = env->GetObjectField(j_generator, cached_FMIDs.Generator_div_ID);
      return closure_point(build_cxx_linear_expression(env, j_le),
                           build_cxx_coeff(env, j_div));
    }
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

/*! @satisfies PPL-SPEC-001728 */
Grid_Generator
build_cxx_grid_generator(JNIEnv* env, jobject j_grid_generator) {
  require_java_value(j_grid_generator, "null grid generator");
  jobject j_le
    = env->GetObjectField(j_grid_generator, cached_FMIDs.Grid_Generator_le_ID);
  jobject grid_generator_type
    = env->GetObjectField(j_grid_generator, cached_FMIDs.Grid_Generator_gt_ID);
  jint grid_generator_type_ordinal
    = env->CallIntMethod(grid_generator_type,
                         cached_FMIDs.Grid_Generator_Type_ordinal_ID);
  CHECK_EXCEPTION_THROW(env);
  switch (grid_generator_type_ordinal) {
  case 0:
    return grid_line(build_cxx_linear_expression(env, j_le));
  case 1:
    {
      jobject j_div = env->GetObjectField(j_grid_generator,
                                          cached_FMIDs.Grid_Generator_div_ID);
      return parameter(build_cxx_linear_expression(env, j_le),
                       build_cxx_coeff(env, j_div));
    }
  case 2:
    {
      jobject j_div = env->GetObjectField(j_grid_generator,
                                          cached_FMIDs.Grid_Generator_div_ID);
      return grid_point(build_cxx_linear_expression(env, j_le),
                        build_cxx_coeff(env, j_div));
    }
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

/*! @satisfies PPL-SPEC-001688 */
jobject
build_java_linear_expression_coefficient(JNIEnv* env, const Coefficient& c) {
  jobject j_coeff = build_java_coeff(env, c);
  jobject ret
    = env->NewObject(cached_classes.Linear_Expression_Coefficient,
                     cached_FMIDs.Linear_Expression_Coefficient_init_ID,
                     j_coeff);
  CHECK_RESULT_THROW(env, ret);
  return ret;
}

/*! @satisfies PPL-SPEC-001728 */
void
set_generator(JNIEnv* env, jobject dst, jobject src) {
  require_java_value(dst, "null generator");
  jobject src_gt = env->GetObjectField(src, cached_FMIDs.Generator_gt_ID);
  env->SetObjectField(dst, cached_FMIDs.Generator_gt_ID, src_gt);
  jobject src_le = env->GetObjectField(src, cached_FMIDs.Generator_le_ID);
  env->SetObjectField(dst, cached_FMIDs.Generator_le_ID, src_le);
  jobject src_div = env->GetObjectField(src, cached_FMIDs.Generator_div_ID);
  env->SetObjectField(dst, cached_FMIDs.Generator_div_ID, src_div);
}

/*! @satisfies PPL-SPEC-001728 */
void
set_pair_element(JNIEnv* env, jobject dst_pair, int arg, jobject src) {
  require_java_value(dst_pair, "null pair");
  switch (arg) {
  case 0:
    env->SetObjectField(dst_pair, cached_FMIDs.Pair_first_ID, src);
    break;
  case 1:
    env->SetObjectField(dst_pair, cached_FMIDs.Pair_second_ID, src);
    break;
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

/*! @satisfies PPL-SPEC-001728 */
jobject
get_pair_element(JNIEnv* env, int arg, jobject j_pair) {
  switch (arg) {
  case 0:
    return env->GetObjectField(j_pair, cached_FMIDs.Pair_first_ID);
  case 1:
    return env->GetObjectField(j_pair, cached_FMIDs.Pair_second_ID);
  default:
    PPL_JAVA_UNEXPECTED;
  }
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_constraint(JNIEnv* env, const Constraint& c) {
  jobject lhs = build_linear_expression(env, c);
  jobject rhs
    = build_java_linear_expression_coefficient(env, -c.inhomogeneous_term());
  jfieldID fID;
  switch (c.type()) {
  case Constraint::EQUALITY:
    fID = cached_FMIDs.Relation_Symbol_EQUAL_ID;
    break;
  case Constraint::NONSTRICT_INEQUALITY:
    fID = cached_FMIDs.Relation_Symbol_GREATER_OR_EQUAL_ID;
    break;
  case Constraint::STRICT_INEQUALITY:
    fID = cached_FMIDs.Relation_Symbol_GREATER_THAN_ID;
    break;
  default:
    PPL_UNREACHABLE;
  }
  jobject relation
    = env->GetStaticObjectField(cached_classes.Relation_Symbol, fID);
  jobject ret = env->NewObject(cached_classes.Constraint,
                               cached_FMIDs.Constraint_init_ID,
                               lhs, relation, rhs);
  CHECK_RESULT_THROW(env, ret);
  return ret;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_congruence(JNIEnv* env, const Congruence& cg) {
  jobject j_mod = build_java_coeff(env, cg.modulus());
  jobject j_lhs = build_linear_expression(env, cg);
  jobject j_rhs
    = build_java_linear_expression_coefficient(env, -cg.inhomogeneous_term());
  jobject ret = env->NewObject(cached_classes.Congruence,
                               cached_FMIDs.Congruence_init_ID,
                               j_lhs, j_rhs, j_mod);
  CHECK_RESULT_THROW(env, ret);
  return ret;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_generator(JNIEnv* env, const Generator& g) {
  jobject j_g_le = build_linear_expression(env, g);
  jobject ret;
  switch (g.type()) {
  case Generator::LINE:
    ret = env->CallStaticObjectMethod(cached_classes.Generator,
                                      cached_FMIDs.Generator_line_ID,
                                      j_g_le);
    break;
  case Generator::RAY:
    ret = env->CallStaticObjectMethod(cached_classes.Generator,
                                      cached_FMIDs.Generator_ray_ID,
                                      j_g_le);
    break;
  case Generator::POINT:
    {
      const Coefficient& divisor = g.divisor();
      jobject j_div = build_java_coeff(env, divisor);
      ret = env->CallStaticObjectMethod(cached_classes.Generator,
                                        cached_FMIDs.Generator_point_ID,
                                        j_g_le, j_div);
      break;
    }
  case Generator::CLOSURE_POINT:
    {
      const Coefficient& divisor = g.divisor();
      jobject j_div = build_java_coeff(env, divisor);
      ret = env->CallStaticObjectMethod(cached_classes.Generator,
                                        cached_FMIDs.Generator_closure_point_ID,
                                        j_g_le, j_div);
      break;
    }
  default:
    PPL_UNREACHABLE;
  }
  CHECK_EXCEPTION_THROW(env);
  return ret;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_grid_generator(JNIEnv* env, const Grid_Generator& g) {
  jobject j_g_le = build_linear_expression(env, g);
  jobject ret;
  switch (g.type()) {
  case Grid_Generator::LINE:
    ret = env->CallStaticObjectMethod(cached_classes.Grid_Generator,
                                      cached_FMIDs.Grid_Generator_grid_line_ID,
                                      j_g_le);
    break;
  case Grid_Generator::PARAMETER:
    {
      const Coefficient& divisor = g.divisor();
      jobject j_div = build_java_coeff(env, divisor);
      ret = env->CallStaticObjectMethod(cached_classes.Grid_Generator,
                                        cached_FMIDs.Grid_Generator_parameter_ID,
                                        j_g_le, j_div);
      break;
    }
  case Grid_Generator::POINT:
    {
      const Coefficient& divisor = g.divisor();
      jobject j_div = build_java_coeff(env, divisor);
      ret = env->CallStaticObjectMethod(cached_classes.Grid_Generator,
                                        cached_FMIDs.Grid_Generator_grid_point_ID,
                                        j_g_le, j_div);
      break;
    }
  default:
    PPL_UNREACHABLE;
  }
  CHECK_EXCEPTION_THROW(env);
  return ret;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_constraint_system(JNIEnv* env, const Constraint_System& cs) {
  jobject j_cs = env->NewObject(cached_classes.Constraint_System,
                                cached_FMIDs.Constraint_System_init_ID);
  CHECK_RESULT_THROW(env, j_cs);
  for (const auto& constraint : cs) {
    maybe_abandon();
    jobject j_constraint = build_java_constraint(env, constraint);
    env->CallBooleanMethod(j_cs,
                           cached_FMIDs.Constraint_System_add_ID,
                           j_constraint);
    CHECK_EXCEPTION_THROW(env);
  }
  return j_cs;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_generator_system(JNIEnv* env, const Generator_System& gs) {
  jobject j_gs = env->NewObject(cached_classes.Generator_System,
                                cached_FMIDs.Generator_System_init_ID);
  CHECK_RESULT_THROW(env, j_gs);
  for (const auto& generator : gs) {
    maybe_abandon();
    jobject j_generator = build_java_generator(env, generator);
    env->CallBooleanMethod(j_gs,
                           cached_FMIDs.Generator_System_add_ID,
                           j_generator);
    CHECK_EXCEPTION_THROW(env);
  }
  return j_gs;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_grid_generator_system(JNIEnv* env,
                                 const Grid_Generator_System& gs) {
  jobject j_gs = env->NewObject(cached_classes.Grid_Generator_System,
                                cached_FMIDs.Grid_Generator_System_init_ID);
  CHECK_RESULT_THROW(env, j_gs);
  for (const auto& grid_generator : gs) {
    maybe_abandon();
    jobject j_generator = build_java_grid_generator(env, grid_generator);
    env->CallBooleanMethod(j_gs,
                           cached_FMIDs.Grid_Generator_System_add_ID,
                           j_generator);
    CHECK_EXCEPTION_THROW(env);
  }
  return j_gs;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_congruence_system(JNIEnv* env, const Congruence_System& cgs) {
  jobject j_cgs = env->NewObject(cached_classes.Congruence_System,
                                 cached_FMIDs.Congruence_System_init_ID);
  CHECK_RESULT_THROW(env, j_cgs);
  for (const auto& congruence : cgs) {
    maybe_abandon();
    jobject j_congruence = build_java_congruence(env,congruence);
    env->CallBooleanMethod(j_cgs,
                           cached_FMIDs.Congruence_System_add_ID,
                           j_congruence);
    CHECK_EXCEPTION_THROW(env);
  }
  return j_cgs;
}

/*! @satisfies PPL-SPEC-001728 */
jobject
build_java_artificial_parameter
(JNIEnv* env, const PIP_Tree_Node::Artificial_Parameter& art) {
  jobject j_le = build_affine_expression(env, art);
  jobject j_den = build_java_coeff(env, art.denominator());
  jobject ret = env->NewObject(cached_classes.Artificial_Parameter,
                               cached_FMIDs.Artificial_Parameter_init_ID,
                               j_le, j_den);
  CHECK_RESULT_THROW(env, ret);
  return ret;
}

void
Java_Variable_output_function(std::ostream& s, Variable v) {
  // Use cached Java Virtual Machine pointer to retrieve JNI env.
  JavaVM* jvm = cached_classes.jvm;
  JNIEnv *env = 0;
  jvm->AttachCurrentThread((void **)&env, nullptr);
  CHECK_EXCEPTION_ASSERT(env);
  // Retrieve stringifier object.
  jobject stringifier = cached_TLSs.current_stringifier;
  CHECK_RESULT_THROW(env, stringifier);
  // Use it to get the Java string for the variable.
  jmethodID mID = cached_TLSs.Variable_Stringifier_stringify_ID;
#ifndef NDEBUG
  {
    // Dynamically retrieve stringifier class and use it to compute
    // the corresponding method ID, so as to compare it with cached one.
    jclass dyn_class = env->GetObjectClass(stringifier);
    jmethodID dyn_mID = env->GetMethodID(dyn_class, "stringify",
                                         "(J)Ljava/lang/String;");
    CHECK_RESULT_ASSERT(env, mID == dyn_mID);
  }
#endif // #ifndef NDEBUG
  jlong j_var_id = v.id();
  jstring bi_string
    = (jstring) env->CallObjectMethod(stringifier, mID, j_var_id);
  CHECK_EXCEPTION_THROW(env);
  require_java_value(bi_string, "variable stringifier returned null");
  // Convert the string and print it on C++ stream.
  const char* nativeString = env->GetStringUTFChars(bi_string, 0);
  CHECK_RESULT_THROW(env, nativeString);
  const UTF_Chars_Lease lease(env, bi_string, nativeString);
  s << nativeString;
}

} // namespace Java

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library
