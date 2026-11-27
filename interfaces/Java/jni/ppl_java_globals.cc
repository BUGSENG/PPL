/* PPL Java interface: domain-independent functions.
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
#include <ranges>
#include "parma_polyhedra_library_Artificial_Parameter.h"
#include "parma_polyhedra_library_Artificial_Parameter_Sequence.h"
#include "parma_polyhedra_library_Bounded_Integer_Type_Overflow.h"
#include "parma_polyhedra_library_Bounded_Integer_Type_Representation.h"
#include "parma_polyhedra_library_Bounded_Integer_Type_Width.h"
#include "parma_polyhedra_library_By_Reference.h"
#include "parma_polyhedra_library_Coefficient.h"
#include "parma_polyhedra_library_Complexity_Class.h"
#include "parma_polyhedra_library_Congruence.h"
#include "parma_polyhedra_library_Congruence_System.h"
#include "parma_polyhedra_library_Constraint.h"
#include "parma_polyhedra_library_Constraint_System.h"
#include "parma_polyhedra_library_Degenerate_Element.h"
#include "parma_polyhedra_library_Generator.h"
#include "parma_polyhedra_library_Generator_System.h"
#include "parma_polyhedra_library_Generator_Type.h"
#include "parma_polyhedra_library_Grid_Generator.h"
#include "parma_polyhedra_library_Grid_Generator_System.h"
#include "parma_polyhedra_library_Grid_Generator_Type.h"
#include "parma_polyhedra_library_IO.h"
#include "parma_polyhedra_library_Linear_Expression.h"
#include "parma_polyhedra_library_Linear_Expression_Coefficient.h"
#include "parma_polyhedra_library_Linear_Expression_Difference.h"
#include "parma_polyhedra_library_Linear_Expression_Sum.h"
#include "parma_polyhedra_library_Linear_Expression_Times.h"
#include "parma_polyhedra_library_Linear_Expression_Unary_Minus.h"
#include "parma_polyhedra_library_Linear_Expression_Variable.h"
#include "parma_polyhedra_library_MIP_Problem.h"
#include "parma_polyhedra_library_MIP_Problem_Status.h"
#include "parma_polyhedra_library_Optimization_Mode.h"
#include "parma_polyhedra_library_Pair.h"
#include "parma_polyhedra_library_Parma_Polyhedra_Library.h"
#include "parma_polyhedra_library_Partial_Function.h"
#include "parma_polyhedra_library_PIP_Problem.h"
#include "parma_polyhedra_library_PIP_Problem_Status.h"
#include "parma_polyhedra_library_PIP_Decision_Node.h"
#include "parma_polyhedra_library_PIP_Solution_Node.h"
#include "parma_polyhedra_library_PIP_Tree_Node.h"
#include "parma_polyhedra_library_Poly_Con_Relation.h"
#include "parma_polyhedra_library_Poly_Gen_Relation.h"
#include "parma_polyhedra_library_PPL_Object.h"
#include "parma_polyhedra_library_Relation_Symbol.h"
#include "parma_polyhedra_library_Variable.h"
#include "parma_polyhedra_library_Variables_Set.h"

using namespace Parma_Polyhedra_Library;
using namespace Parma_Polyhedra_Library::Interfaces::Java;

/*! @satisfies PPL-SPEC-001689 Establishes native state and JNI caches. */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_initialize_1library
(JNIEnv* env, jclass /* ppl_class */) {
  initialize();
  java_initialize_aux(env);
  java_thread_initialize_aux(env);
}

/*! @satisfies PPL-SPEC-001689 Releases JNI caches and native lifecycle resources. */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_finalize_1library
(JNIEnv* env, jclass /* ppl_class */) {
  java_thread_finalize_aux(env);
  java_finalize_aux(env);
  finalize();
}

/*! @satisfies PPL-SPEC-000033
    @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_initialize_1thread
(JNIEnv* env, jclass /* ppl_class */) {
  thread_initialize();
  java_thread_initialize_aux(env);
}

/*! @satisfies PPL-SPEC-000033
    @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_finalize_1thread
(JNIEnv* env, jclass /* ppl_class */) {
  java_thread_finalize_aux(env);
  thread_finalize();
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_By_1Reference_initIDs
(JNIEnv* env, jclass j_by_ref_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_by_ref_class, "obj", "Ljava/lang/Object;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.By_Reference_obj_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_by_ref_class, "<init>", "(Ljava/lang/Object;)V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.By_Reference_init_ID = mID;
}

/*! @satisfies PPL-SPEC-001688 */
JNIEXPORT jint JNICALL
Java_parma_1polyhedra_1library_Coefficient_bits(JNIEnv*, jclass) {
  return PPL_COEFFICIENT_BITS;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Coefficient_initIDs
(JNIEnv* env, jclass j_coeff_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_coeff_class, "value", "Ljava/math/BigInteger;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Coefficient_value_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_coeff_class, "<init>", "(Ljava/lang/String;)V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Coefficient_init_from_String_ID = mID;
  mID = env->GetMethodID(j_coeff_class, "toString", "()Ljava/lang/String;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Coefficient_toString_ID = mID;
  // Boolean.
  mID = env->GetStaticMethodID(cached_classes.Boolean, "valueOf",
                               "(Z)Ljava/lang/Boolean;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Boolean_valueOf_ID = mID;
  // Integer.
  mID = env->GetStaticMethodID(cached_classes.Integer, "valueOf",
                               "(I)Ljava/lang/Integer;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Integer_valueOf_ID = mID;
  mID = env->GetMethodID(cached_classes.Integer, "intValue", "()I");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Integer_intValue_ID = mID;
  // Long.
  mID = env->GetStaticMethodID(cached_classes.Long, "valueOf",
                               "(J)Ljava/lang/Long;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Long_valueOf_ID = mID;
  mID = env->GetMethodID(cached_classes.Long, "longValue", "()J");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Long_longValue_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Complexity_1Class_initIDs
(JNIEnv* env, jclass j_complexity_class) {
  jmethodID mID = env->GetMethodID(j_complexity_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Complexity_Class_ordinal_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Congruence_initIDs
(JNIEnv* env, jclass j_congruence_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_congruence_class, "mod",
                        "Lparma_polyhedra_library/Coefficient;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Congruence_mod_ID = fID;
  fID = env->GetFieldID(j_congruence_class, "lhs",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Congruence_lhs_ID = fID;
  fID = env->GetFieldID(j_congruence_class, "rhs",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Congruence_rhs_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_congruence_class, "<init>",
                         "(Lparma_polyhedra_library/Linear_Expression;"
                         "Lparma_polyhedra_library/Linear_Expression;"
                         "Lparma_polyhedra_library/Coefficient;)V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Congruence_init_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Congruence_1System_initIDs
(JNIEnv* env, jclass j_con_sys_class) {
  jmethodID mID;
  mID = env->GetMethodID(j_con_sys_class, "<init>", "()V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Congruence_System_init_ID = mID;
  mID = env->GetMethodID(j_con_sys_class, "add", "(Ljava/lang/Object;)Z");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Congruence_System_add_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Constraint_initIDs
(JNIEnv* env, jclass j_constraint_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_constraint_class, "lhs",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Constraint_lhs_ID = fID;
  fID = env->GetFieldID(j_constraint_class, "rhs",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Constraint_rhs_ID = fID;
  fID = env->GetFieldID(j_constraint_class, "kind",
                        "Lparma_polyhedra_library/Relation_Symbol;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Constraint_kind_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_constraint_class, "<init>",
                         "(Lparma_polyhedra_library/Linear_Expression;"
                         "Lparma_polyhedra_library/Relation_Symbol;"
                         "Lparma_polyhedra_library/Linear_Expression;)V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Constraint_init_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Constraint_1System_initIDs
(JNIEnv* env, jclass j_con_sys_class) {
  jmethodID mID;
  mID = env->GetMethodID(j_con_sys_class, "<init>", "()V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Constraint_System_init_ID = mID;
  mID = env->GetMethodID(j_con_sys_class, "add", "(Ljava/lang/Object;)Z");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Constraint_System_add_ID = mID;
  // NOTE: initialize the iterator method IDs common to all *_System classes.
  mID = env->GetMethodID(j_con_sys_class, "iterator",
                         "()Ljava/util/Iterator;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.System_iterator_ID = mID;
  mID = env->GetMethodID(cached_classes.Iterator, "hasNext", "()Z");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.System_Iterator_has_next_ID = mID;
  assert(cached_classes.Iterator != nullptr);
  mID = env->GetMethodID(cached_classes.Iterator, "next",
                         "()Ljava/lang/Object;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.System_Iterator_next_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Degenerate_1Element_initIDs
(JNIEnv* env, jclass j_degenerate_class) {
  jmethodID mID = env->GetMethodID(j_degenerate_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Degenerate_Element_ordinal_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Generator_initIDs
(JNIEnv* env, jclass j_generator_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_generator_class, "gt",
                        "Lparma_polyhedra_library/Generator_Type;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Generator_gt_ID = fID;
  fID = env->GetFieldID(j_generator_class, "le",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Generator_le_ID = fID;
  fID = env->GetFieldID(j_generator_class, "div",
                        "Lparma_polyhedra_library/Coefficient;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Generator_div_ID = fID;
  jmethodID mID;
  mID = env->GetStaticMethodID(j_generator_class, "line",
                               "(Lparma_polyhedra_library/Linear_Expression;)"
                               "Lparma_polyhedra_library/Generator;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Generator_line_ID = mID;
  mID = env->GetStaticMethodID(j_generator_class, "ray",
                               "(Lparma_polyhedra_library/Linear_Expression;)"
                               "Lparma_polyhedra_library/Generator;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Generator_ray_ID = mID;
  mID = env->GetStaticMethodID(j_generator_class, "point",
                               "(Lparma_polyhedra_library/Linear_Expression;"
                               "Lparma_polyhedra_library/Coefficient;)"
                               "Lparma_polyhedra_library/Generator;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Generator_point_ID = mID;
  mID = env->GetStaticMethodID(j_generator_class, "closure_point",
                               "(Lparma_polyhedra_library/Linear_Expression;"
                               "Lparma_polyhedra_library/Coefficient;)"
                               "Lparma_polyhedra_library/Generator;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Generator_closure_point_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Generator_1System_initIDs
(JNIEnv* env, jclass j_gen_sys_class) {
  jmethodID mID;
  mID = env->GetMethodID(j_gen_sys_class, "<init>", "()V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Generator_System_init_ID = mID;
  mID = env->GetMethodID(j_gen_sys_class, "add", "(Ljava/lang/Object;)Z");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Generator_System_add_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Generator_1Type_initIDs
(JNIEnv* env, jclass j_gen_type_class) {
  jmethodID mID;
  mID = env->GetMethodID(j_gen_type_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Generator_Type_ordinal_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Grid_1Generator_initIDs
(JNIEnv* env, jclass j_grid_generator_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_grid_generator_class, "gt",
                        "Lparma_polyhedra_library/Grid_Generator_Type;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Grid_Generator_gt_ID = fID;
  fID = env->GetFieldID(j_grid_generator_class, "le",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Grid_Generator_le_ID = fID;
  fID = env->GetFieldID(j_grid_generator_class, "div",
                        "Lparma_polyhedra_library/Coefficient;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Grid_Generator_div_ID = fID;
  jmethodID mID;
  mID = env->GetStaticMethodID(j_grid_generator_class, "grid_line",
                               "(Lparma_polyhedra_library/Linear_Expression;)"
                               "Lparma_polyhedra_library/Grid_Generator;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Grid_Generator_grid_line_ID = mID;
  mID = env->GetStaticMethodID(j_grid_generator_class, "parameter",
                               "(Lparma_polyhedra_library/Linear_Expression;"
                               "Lparma_polyhedra_library/Coefficient;)"
                               "Lparma_polyhedra_library/Grid_Generator;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Grid_Generator_parameter_ID = mID;
  mID = env->GetStaticMethodID(j_grid_generator_class, "grid_point",
                               "(Lparma_polyhedra_library/Linear_Expression;"
                               "Lparma_polyhedra_library/Coefficient;)"
                               "Lparma_polyhedra_library/Grid_Generator;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Grid_Generator_grid_point_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Grid_1Generator_1System_initIDs
(JNIEnv* env, jclass j_gen_sys_class) {
  jmethodID mID;
  mID = env->GetMethodID(j_gen_sys_class, "<init>", "()V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Grid_Generator_System_init_ID = mID;
  mID = env->GetMethodID(j_gen_sys_class, "add", "(Ljava/lang/Object;)Z");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Grid_Generator_System_add_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Grid_1Generator_1Type_initIDs
(JNIEnv* env, jclass j_grid_gen_type_class) {
  jmethodID mID;
  mID = env->GetMethodID(j_grid_gen_type_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Grid_Generator_Type_ordinal_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Linear_1Expression_initIDs
(JNIEnv* env, jclass j_le_class) {
  jmethodID mID;
  mID = env->GetMethodID(j_le_class, "sum",
                         "(Lparma_polyhedra_library/Linear_Expression;)"
                         "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Linear_Expression_sum_ID = mID;
  mID = env->GetMethodID(j_le_class, "times",
                         "(Lparma_polyhedra_library/Coefficient;)"
                         "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Linear_Expression_times_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Linear_1Expression_1Coefficient_initIDs
(JNIEnv* env, jclass j_le_coeff_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_le_coeff_class, "coeff",
                        "Lparma_polyhedra_library/Coefficient;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Linear_Expression_Coefficient_coeff_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_le_coeff_class, "<init>",
                         "(Lparma_polyhedra_library/Coefficient;)V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Linear_Expression_Coefficient_init_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Linear_1Expression_1Difference_initIDs
(JNIEnv* env, jclass j_le_diff_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_le_diff_class, "lhs",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Linear_Expression_Difference_lhs_ID = fID;
  fID = env->GetFieldID(j_le_diff_class, "rhs",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Linear_Expression_Difference_rhs_ID = fID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Linear_1Expression_1Sum_initIDs
(JNIEnv* env, jclass j_le_sum_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_le_sum_class, "lhs",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Linear_Expression_Sum_lhs_ID = fID;
  fID = env->GetFieldID(j_le_sum_class, "rhs",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Linear_Expression_Sum_rhs_ID = fID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Linear_1Expression_1Times_initIDs
(JNIEnv* env, jclass j_le_times_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_le_times_class, "coeff",
                        "Lparma_polyhedra_library/Coefficient;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Linear_Expression_Times_coeff_ID = fID;
  fID = env->GetFieldID(j_le_times_class, "lin_expr",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Linear_Expression_Times_lin_expr_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_le_times_class, "<init>",
                         "(Lparma_polyhedra_library/Coefficient;"
                         "Lparma_polyhedra_library/Variable;)V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Linear_Expression_Times_init_from_coeff_var_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Linear_1Expression_1Unary_1Minus_initIDs
(JNIEnv* env, jclass j_le_uminus_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_le_uminus_class, "arg",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Linear_Expression_Unary_Minus_arg_ID = fID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Linear_1Expression_1Variable_initIDs
(JNIEnv* env, jclass j_le_var_class) {
  jmethodID mID;
  mID = env->GetMethodID(j_le_var_class, "<init>",
                         "(Lparma_polyhedra_library/Variable;)V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Linear_Expression_Variable_init_ID = mID;
  mID = env->GetMethodID(j_le_var_class, "var_id", "()J");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Linear_Expression_Variable_var_id_ID = mID;
}

/*! @satisfies PPL-SPEC-000071 */
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_Linear_1Expression_is_1zero
(JNIEnv* env, jobject j_this) {
  try {
    return build_cxx_linear_expression(env, j_this).is_zero();
  }
  CATCH_ALL
  return false;
}

/*! @satisfies PPL-SPEC-000071 */
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_Linear_1Expression_all_1homogeneous_1terms_1are_1zero
(JNIEnv* env, jobject j_this) {
  try {
    return build_cxx_linear_expression(env, j_this).all_homogeneous_terms_are_zero();
  }
  CATCH_ALL
  return false;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_1Status_initIDs
(JNIEnv* env, jclass j_mip_status_class) {
  jfieldID fID;
  fID = env->GetStaticFieldID(j_mip_status_class, "UNFEASIBLE_MIP_PROBLEM",
                              "Lparma_polyhedra_library/MIP_Problem_Status;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.MIP_Problem_Status_UNFEASIBLE_MIP_PROBLEM_ID = fID;
  fID = env->GetStaticFieldID(j_mip_status_class, "UNBOUNDED_MIP_PROBLEM",
                              "Lparma_polyhedra_library/MIP_Problem_Status;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.MIP_Problem_Status_UNBOUNDED_MIP_PROBLEM_ID = fID;
  fID = env->GetStaticFieldID(j_mip_status_class, "OPTIMIZED_MIP_PROBLEM",
                              "Lparma_polyhedra_library/MIP_Problem_Status;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.MIP_Problem_Status_OPTIMIZED_MIP_PROBLEM_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_mip_status_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.MIP_Problem_Status_ordinal_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_1Status_initIDs
(JNIEnv* env, jclass j_mip_status_class) {
  jfieldID fID;
  fID = env->GetStaticFieldID(j_mip_status_class, "UNFEASIBLE_PIP_PROBLEM",
                              "Lparma_polyhedra_library/PIP_Problem_Status;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.PIP_Problem_Status_UNFEASIBLE_PIP_PROBLEM_ID = fID;
  fID = env->GetStaticFieldID(j_mip_status_class, "OPTIMIZED_PIP_PROBLEM",
                              "Lparma_polyhedra_library/PIP_Problem_Status;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.PIP_Problem_Status_OPTIMIZED_PIP_PROBLEM_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_mip_status_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.PIP_Problem_Status_ordinal_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Optimization_1Mode_initIDs
(JNIEnv* env, jclass j_opt_mode_class) {
  jfieldID fID;
  fID = env->GetStaticFieldID(j_opt_mode_class, "MAXIMIZATION",
                              "Lparma_polyhedra_library/Optimization_Mode;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Optimization_Mode_MAXIMIZATION_ID = fID;
  fID = env->GetStaticFieldID(j_opt_mode_class, "MINIMIZATION",
                              "Lparma_polyhedra_library/Optimization_Mode;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Optimization_Mode_MINIMIZATION_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_opt_mode_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Optimization_Mode_ordinal_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Pair_initIDs
(JNIEnv* env, jclass j_pair_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_pair_class, "first", "Ljava/lang/Object;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Pair_first_ID = fID;
  fID = env->GetFieldID(j_pair_class, "second", "Ljava/lang/Object;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Pair_second_ID = fID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Poly_1Con_1Relation_initIDs
(JNIEnv* env, jclass j_poly_con_relation_class) {
  jmethodID mID;
  mID = env->GetMethodID(j_poly_con_relation_class, "<init>", "(I)V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Poly_Con_Relation_init_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Poly_1Gen_1Relation_initIDs
(JNIEnv* env, jclass j_poly_gen_relation_class) {
  jmethodID mID;
  mID = env->GetMethodID(j_poly_gen_relation_class, "<init>", "(I)V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Poly_Gen_Relation_init_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PPL_1Object_initIDs
(JNIEnv* env, jclass j_ppl_object_class) {
  jfieldID fID = env->GetFieldID(j_ppl_object_class, "ptr", "J");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.PPL_Object_ptr_ID = fID;
  cached_FMIDs.PPL_Object_view_owner_ID = env->GetFieldID(
    j_ppl_object_class, "view_owner", "Lparma_polyhedra_library/PPL_Object;");
  CHECK_RESULT_ASSERT(env, cached_FMIDs.PPL_Object_view_owner_ID);
  cached_FMIDs.PPL_Object_view_generation_ID = env->GetFieldID(
    j_ppl_object_class, "view_generation", "Ljava/lang/Object;");
  CHECK_RESULT_ASSERT(env, cached_FMIDs.PPL_Object_view_generation_ID);
  cached_FMIDs.PPL_Object_generation_ID = env->GetFieldID(
    j_ppl_object_class, "generation", "Ljava/lang/Object;");
  CHECK_RESULT_ASSERT(env, cached_FMIDs.PPL_Object_generation_ID);
  cached_FMIDs.PPL_Object_view_container_ID = env->GetFieldID(
    j_ppl_object_class, "view_container", "Z");
  CHECK_RESULT_ASSERT(env, cached_FMIDs.PPL_Object_view_container_ID);
  cached_FMIDs.PPL_Object_renew_generation_ID = env->GetMethodID(
    j_ppl_object_class, "renew_generation", "()V");
  CHECK_RESULT_ASSERT(env, cached_FMIDs.PPL_Object_renew_generation_ID);

}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Relation_1Symbol_initIDs
(JNIEnv* env, jclass j_rel_sym_class) {
  jfieldID fID;
  fID = env->GetStaticFieldID(j_rel_sym_class, "EQUAL",
                              "Lparma_polyhedra_library/Relation_Symbol;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Relation_Symbol_EQUAL_ID = fID;
  fID = env->GetStaticFieldID(j_rel_sym_class, "GREATER_THAN",
                              "Lparma_polyhedra_library/Relation_Symbol;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Relation_Symbol_GREATER_THAN_ID = fID;
  fID = env->GetStaticFieldID(j_rel_sym_class, "GREATER_OR_EQUAL",
                              "Lparma_polyhedra_library/Relation_Symbol;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Relation_Symbol_GREATER_OR_EQUAL_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_rel_sym_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Relation_Symbol_ordinal_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Bounded_1Integer_1Type_1Overflow_initIDs
(JNIEnv* env, jclass j_bounded_overflow_class) {
  jfieldID fID;
  fID = env->GetStaticFieldID(j_bounded_overflow_class, "OVERFLOW_WRAPS",
                              "Lparma_polyhedra_library/Bounded_Integer_Type_Overflow;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Bounded_Integer_Type_Overflow_OVERFLOW_WRAPS_ID = fID;
  fID = env->GetStaticFieldID(j_bounded_overflow_class, "OVERFLOW_UNDEFINED",
                              "Lparma_polyhedra_library/Bounded_Integer_Type_Overflow;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Bounded_Integer_Type_Overflow_OVERFLOW_UNDEFINED_ID = fID;
  fID = env->GetStaticFieldID(j_bounded_overflow_class, "OVERFLOW_IMPOSSIBLE",
                              "Lparma_polyhedra_library/Bounded_Integer_Type_Overflow;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Bounded_Integer_Type_Overflow_OVERFLOW_IMPOSSIBLE_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_bounded_overflow_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Bounded_Integer_Type_Overflow_ordinal_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Bounded_1Integer_1Type_1Representation_initIDs
(JNIEnv* env, jclass j_bounded_rep_class) {
  jfieldID fID;
  fID = env->GetStaticFieldID(j_bounded_rep_class, "UNSIGNED",
                              "Lparma_polyhedra_library/Bounded_Integer_Type_Representation;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Bounded_Integer_Type_Representation_UNSIGNED_ID = fID;
  fID = env->GetStaticFieldID(j_bounded_rep_class, "SIGNED_2_COMPLEMENT",
                              "Lparma_polyhedra_library/Bounded_Integer_Type_Representation;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Bounded_Integer_Type_Representation_SIGNED_2_COMPLEMENT_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_bounded_rep_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Bounded_Integer_Type_Representation_ordinal_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Bounded_1Integer_1Type_1Width_initIDs
(JNIEnv* env, jclass j_bounded_width_class) {
  jfieldID fID;
  fID = env->GetStaticFieldID(j_bounded_width_class, "BITS_8",
                              "Lparma_polyhedra_library/Bounded_Integer_Type_Width;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Bounded_Integer_Type_Width_BITS_8_ID = fID;
  fID = env->GetStaticFieldID(j_bounded_width_class, "BITS_16",
                              "Lparma_polyhedra_library/Bounded_Integer_Type_Width;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Bounded_Integer_Type_Width_BITS_16_ID = fID;
  fID = env->GetStaticFieldID(j_bounded_width_class, "BITS_32",
                              "Lparma_polyhedra_library/Bounded_Integer_Type_Width;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Bounded_Integer_Type_Width_BITS_32_ID = fID;
  fID = env->GetStaticFieldID(j_bounded_width_class, "BITS_64",
                              "Lparma_polyhedra_library/Bounded_Integer_Type_Width;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Bounded_Integer_Type_Width_BITS_64_ID = fID;
  fID = env->GetStaticFieldID(j_bounded_width_class, "BITS_128",
                              "Lparma_polyhedra_library/Bounded_Integer_Type_Width;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Bounded_Integer_Type_Width_BITS_128_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_bounded_width_class, "ordinal", "()I");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Bounded_Integer_Type_Width_ordinal_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Variable_initIDs
(JNIEnv* env, jclass j_variable_class) {
  jfieldID fID = env->GetFieldID(j_variable_class, "varid", "J");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Variable_varid_ID = fID;
  jmethodID mID = env->GetMethodID(j_variable_class, "<init>", "(J)V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Variable_init_ID = mID;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Variables_1Set_initIDs
(JNIEnv* env, jclass j_vset_class) {
  jmethodID mID;
  mID = env->GetMethodID(j_vset_class, "<init>", "()V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Variables_Set_init_ID = mID;
  mID = env->GetMethodID(j_vset_class, "add", "(Ljava/lang/Object;)Z");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Variables_Set_add_ID = mID;
  mID = env->GetMethodID(j_vset_class, "iterator", "()Ljava/util/Iterator;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Variables_Set_iterator_ID = mID;
  // Iterator on Variables_Set.
  jclass j_vset_iter_class = env->FindClass("java/util/Iterator");
  CHECK_RESULT_ASSERT(env, j_vset_iter_class);
  mID = env->GetMethodID(j_vset_iter_class, "hasNext", "()Z");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Variables_Set_Iterator_has_next_ID = mID;
  mID = env->GetMethodID(j_vset_iter_class, "next", "()Ljava/lang/Object;");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Variables_Set_Iterator_next_ID = mID;
}


/*! @satisfies PPL-SPEC-001578 */
JNIEXPORT jint JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_version_1major
(JNIEnv *, jclass) {
  return version_major();
}

/*! @satisfies PPL-SPEC-001578 */
JNIEXPORT jint JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_version_1minor
(JNIEnv *, jclass)  {
  return version_minor();
}

/*! @satisfies PPL-SPEC-001578 */
JNIEXPORT jint JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_version_1revision
(JNIEnv *, jclass) {
  return version_revision();
}

/*! @satisfies PPL-SPEC-001578 */
JNIEXPORT jint JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_version_1beta
(JNIEnv *, jclass) {
  return version_beta();
}

/*! @satisfies PPL-SPEC-001578 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_version
(JNIEnv* env, jclass) {
#if defined(__sun) || defined(__sun__)

  // Some versions of Solaris declare a version() function that causes
  // the following function call to be ambiguous.
  return env->NewStringUTF(Parma_Polyhedra_Library::version());

#else // !(defined(__sun) || defined(__sun__))

  return env->NewStringUTF(version());

#endif // !(defined(__sun) || defined(__sun__))
}

/*! @satisfies PPL-SPEC-001578 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_banner
(JNIEnv* env, jclass) {
  return env->NewStringUTF(banner());
}

/*! @satisfies PPL-SPEC-000034 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_set_1rounding_1for_1PPL
(JNIEnv* env, jclass) {
  try {
    set_rounding_for_PPL();
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-000034 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_restore_1pre_1PPL_1rounding
(JNIEnv* env, jclass) {
  try {
    restore_pre_PPL_rounding();
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-000503 */
JNIEXPORT jint JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_irrational_1precision
(JNIEnv* env , jclass) {
  try {
    return irrational_precision();
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000503 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_set_1irrational_1precision
(JNIEnv* env , jclass, jint p) {
  try {
    unsigned cxx_p = jtype_to_unsigned<unsigned>(p);
    set_irrational_precision(cxx_p);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-000863
    @satisfies PPL-SPEC-001690 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_set_1timeout
(JNIEnv* env, jclass, jint /* csecs */) {
  try {
    throw std::logic_error("set_timeout is not supported by the Java interface");
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-000863
    @satisfies PPL-SPEC-001690 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_reset_1timeout
(JNIEnv* env, jclass) {
  try {
    throw std::logic_error("reset_timeout is not supported by the Java interface");
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-000863
    @satisfies PPL-SPEC-001690 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_set_1deterministic_1timeout
(JNIEnv* env, jclass, jint unscaled_weight, jint scale) {
  try {
    // In case a timeout was already set.
    reset_deterministic_timeout();
    // Note: let `unscaled_weight == 0' result in an exception.
    unsigned long cxx_unscaled_weight
      = jtype_to_unsigned<unsigned long>(unscaled_weight);
    unsigned cxx_scale = jtype_to_unsigned<unsigned>(scale);
    typedef Parma_Polyhedra_Library::Weightwatch_Traits Traits;
    p_deterministic_timeout_object
      = new Weightwatch(Traits::compute_delta(cxx_unscaled_weight, cxx_scale),
                        abandon_expensive_computations,
                        get_deterministic_timeout_flag());
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-000863
    @satisfies PPL-SPEC-001690 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_reset_1deterministic_1timeout
(JNIEnv* env, jclass) {
  try {
    reset_deterministic_timeout();
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001690 Contains native failures.
    @satisfies PPL-SPEC-001691 Rejects released native wrappers. */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_max_1space_1dimension
(JNIEnv* env , jobject j_this_mip_problem) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    return java_dimension_limit(mip->max_space_dimension());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001468
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_space_1dimension
(JNIEnv* env , jobject j_this_mip_problem) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    return java_unsigned_value(mip->space_dimension());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001473
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_integer_1space_1dimensions
(JNIEnv* env , jobject j_this_mip_problem) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    return build_java_variables_set(env, mip->integer_space_dimensions());
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001471
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_objective_1function
(JNIEnv* env , jobject j_this_mip_problem) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    PPL_DIRTY_TEMP_COEFFICIENT(inhomogeneous_term);
    inhomogeneous_term = mip->objective_function().inhomogeneous_term();
    jobject j_coeff_inhomogeneous_term
      = build_java_coeff(env, inhomogeneous_term);
    jobject j_le_coeff
      = env->NewObject(cached_classes.Linear_Expression_Coefficient,
                       cached_FMIDs.Linear_Expression_Coefficient_init_ID,
                       j_coeff_inhomogeneous_term);
    CHECK_RESULT_RETURN(env, j_le_coeff, 0);

    jobject j_le = build_linear_expression(env, mip->objective_function());
    return env->CallObjectMethod(j_le,
                                 cached_FMIDs.Linear_Expression_sum_ID,
                                 j_le_coeff);
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001471
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_optimization_1mode
(JNIEnv* env , jobject j_this_mip_problem) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    return build_java_optimization_mode(env, mip->optimization_mode());
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001480
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_get_1control_1parameter
(JNIEnv* env , jobject j_this_mip_problem,
 jobject j_cpn) {
  try {
    MIP_Problem::Control_Parameter_Name cpn
      = build_cxx_control_parameter_name(env, j_cpn);
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    return
      build_java_control_parameter_value(env,
                                         mip->get_control_parameter(cpn));
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001480
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_set_1control_1parameter
(JNIEnv* env , jobject j_this_mip_problem,
 jobject j_cpv) {
  try {
    MIP_Problem::Control_Parameter_Value cpv
      = build_cxx_control_parameter_value(env, j_cpv);
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    mip->set_control_parameter(cpv);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001471
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_constraints
(JNIEnv* env, jobject j_this_mip_problem) {
  try {
    jobject j_cs = env->NewObject(cached_classes.Constraint_System,
                                  cached_FMIDs.Constraint_System_init_ID);
    CHECK_RESULT_RETURN(env, j_cs, 0);

    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    for (const auto& constraint :
         std::ranges::subrange(mip->constraints_begin(),
                               mip->constraints_end())) {
      jobject j_constraint = build_java_constraint(env, constraint);
      env->CallBooleanMethod(j_cs,
                             cached_FMIDs.Constraint_System_add_ID,
                             j_constraint);
      CHECK_EXCEPTION_RETURN(env, 0);
    }
    return j_cs;
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001470
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_clear
(JNIEnv* env , jobject j_this_mip_problem) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    mip->clear();
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001472
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_add_1space_1dimensions_1and_1embed
(JNIEnv* env , jobject j_this_mip_problem, jlong j_dim) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    dimension_type ppl_dim = jtype_to_unsigned<dimension_type>(j_dim);
    check_java_dimension_growth(mip->space_dimension(), ppl_dim,
                                dimension_type{0}, mip->max_space_dimension());
    mip->add_space_dimensions_and_embed(ppl_dim);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001473
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_add_1to_1integer_1space_1dimensions
(JNIEnv* env , jobject j_this_mip_problem, jobject j_vset) {
  try {
    Variables_Set v_set = build_cxx_variables_set(env, j_vset);
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    mip->add_to_integer_space_dimensions(v_set);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001472
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_add_1constraint
(JNIEnv* env , jobject j_this_mip_problem, jobject j_c) {
  try {
    Constraint c = build_cxx_constraint(env, j_c);
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    mip->add_constraint(c);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001472
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_add_1constraints
(JNIEnv* env , jobject j_this_mip_problem, jobject j_cs) {
  try {
    Constraint_System cs = build_cxx_constraint_system(env, j_cs);
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    mip->add_constraints(cs);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001474
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_set_1objective_1function
(JNIEnv* env , jobject j_this_mip_problem, jobject j_le) {
  try {
    Linear_Expression le = build_cxx_linear_expression(env, j_le);
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    mip->set_objective_function(le);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001474
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_set_1optimization_1mode
(JNIEnv* env , jobject j_this_mip_problem, jobject j_opt_mode) {
  try {
    Optimization_Mode opt_mode = build_cxx_optimization_mode(env, j_opt_mode);
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    mip->set_optimization_mode(opt_mode);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001475
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_is_1satisfiable
(JNIEnv* env , jobject j_this_mip_problem) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    return mip->is_satisfiable();
  }
  CATCH_ALL;
  return false;
}

/*! @satisfies PPL-SPEC-001476
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL Java_parma_1polyhedra_1library_MIP_1Problem_solve
(JNIEnv* env , jobject j_this_mip_problem) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    return build_java_mip_status(env, mip->solve());
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001477
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_evaluate_1objective_1function
(JNIEnv* env, jobject j_this_mip_problem, jobject j_gen,
 jobject j_coeff_num, jobject j_coeff_den) {
  try {
    require_java_value(j_coeff_num, "null coefficient");
    require_java_value(j_coeff_den, "null coefficient");
    Generator g = build_cxx_generator(env, j_gen);
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    PPL_DIRTY_TEMP_COEFFICIENT(num);
    PPL_DIRTY_TEMP_COEFFICIENT(den);
    mip->evaluate_objective_function(g, num, den);
    set_coefficient(env, j_coeff_num, build_java_coeff(env, num));
    set_coefficient(env, j_coeff_den, build_java_coeff(env, den));
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001478
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_feasible_1point
(JNIEnv* env , jobject j_this_mip_problem) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    Generator g = mip->feasible_point();
    return build_java_generator(env, g);
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001479
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_optimizing_1point
(JNIEnv* env , jobject j_this_mip_problem) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    Generator g = mip->optimizing_point();
    return build_java_generator(env, g);
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001479
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_optimal_1value
(JNIEnv* env, jobject j_this_mip_problem,
 jobject j_coeff_num, jobject j_coeff_den) {
  try {
    require_java_value(j_coeff_num, "null coefficient");
    require_java_value(j_coeff_den, "null coefficient");
    PPL_DIRTY_TEMP_COEFFICIENT(coeff_num);
    PPL_DIRTY_TEMP_COEFFICIENT(coeff_den);
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    mip->optimal_value(coeff_num, coeff_den);
    set_coefficient(env, j_coeff_num, build_java_coeff(env, coeff_num));
    set_coefficient(env, j_coeff_den, build_java_coeff(env, coeff_den));
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001482
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_OK
(JNIEnv* env , jobject j_this_mip_problem) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    return mip->OK();
  }
  CATCH_ALL;
  return false;
}

/*! @satisfies PPL-SPEC-001468
    @satisfies PPL-SPEC-001469
    @satisfies PPL-SPEC-001470
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_build_1cpp_1object__J
(JNIEnv* env, jobject j_this_mip_problem, jlong j_dim) {
  try {
    dimension_type ppl_dim = jtype_to_unsigned<dimension_type>(j_dim);
    MIP_Problem* mip_ptr = new MIP_Problem(ppl_dim);
    set_ptr(env, j_this_mip_problem,  mip_ptr);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001468
    @satisfies PPL-SPEC-001469
    @satisfies PPL-SPEC-001470
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_build_1cpp_1object__JLparma_1polyhedra_1library_Constraint_1System_2Lparma_1polyhedra_1library_Linear_1Expression_2Lparma_1polyhedra_1library_Optimization_1Mode_2
(JNIEnv* env , jobject j_this_mip_problem, jlong j_dim, jobject j_cs,
 jobject j_le, jobject j_opt_mode) {
  try {
    dimension_type ppl_dim = jtype_to_unsigned<dimension_type>(j_dim);
    Constraint_System cs = build_cxx_constraint_system(env, j_cs);
    Linear_Expression le = build_cxx_linear_expression(env, j_le);
    Optimization_Mode opt_mode =  build_cxx_optimization_mode(env, j_opt_mode);
    MIP_Problem* mip_ptr = new MIP_Problem(ppl_dim, cs, le, opt_mode);
    set_ptr(env, j_this_mip_problem, mip_ptr);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001468
    @satisfies PPL-SPEC-001469
    @satisfies PPL-SPEC-001470
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_build_1cpp_1object__Lparma_1polyhedra_1library_MIP_1Problem_2
(JNIEnv* env, jobject  j_this, jobject j_y)
{
  try {
    MIP_Problem* y_ptr
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_y));
    MIP_Problem* this_ptr = new MIP_Problem(*y_ptr);
    set_ptr(env, j_this, this_ptr);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_free
(JNIEnv* env, jobject j_this) {
  try {
    release_java_domain<MIP_Problem>(env, j_this);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_finalize
(JNIEnv* env, jobject j_this) {
  try {
    release_java_domain<MIP_Problem>(env, j_this);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001482
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_total_1memory_1in_1bytes
(JNIEnv* env , jobject j_this_mip_problem) {
  try {
    MIP_Problem* mip
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this_mip_problem));
    return java_unsigned_value(mip->total_memory_in_bytes());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001482
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_toString
(JNIEnv* env, jobject j_this) {
  try {
    MIP_Problem* this_ptr
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this));
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::ostringstream s;
    s << *this_ptr;
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return nullptr;
}

/*! @satisfies PPL-SPEC-001481
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_MIP_1Problem_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    MIP_Problem* this_ptr
      = reinterpret_cast<MIP_Problem*>(get_domain_ptr(env, j_this));
    std::ostringstream s;
    this_ptr->ascii_dump(s);
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000018 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Variable_toString
(JNIEnv* env, jobject j_this) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    Variable ppl_var = build_cxx_variable(env, j_this);
    std::ostringstream s;
    s << ppl_var;
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000017
    @satisfies PPL-SPEC-001690 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Variable_setStringifier
(JNIEnv* env, jclass /* j_variable_class */, jobject j_stringifier) {
  if (j_stringifier == nullptr) {
    // Clear cache entries.
    cached_TLSs.clear_Variable_Stringifier_data(env);
    // Reset default C++ output function.
    Variable::set_output_function(&Variable::default_output_function);
  }
  else {
    // (Re-) Set cache entries to match new object.
    cached_TLSs.set_Variable_Stringifier_data(env, j_stringifier);
    // Set C++ output function to the Java wrapper.
    Variable::set_output_function(&Java_Variable_output_function);
  }
}

/*! @satisfies PPL-SPEC-000084 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Linear_1Expression_toString
(JNIEnv* env, jobject j_this) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    Linear_Expression ppl_le = build_cxx_linear_expression(env, j_this);
    std::ostringstream s;
    s << ppl_le;
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000083 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Linear_1Expression_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    std::ostringstream s;
    Linear_Expression le = build_cxx_linear_expression(env, j_this);
    le.ascii_dump(s);
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000193 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Generator_toString
(JNIEnv* env, jobject g) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::ostringstream s;
    Generator ppl_g = build_cxx_generator(env, g);
    s << ppl_g;
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000192 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Generator_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    std::ostringstream s;
    Generator g = build_cxx_generator(env, j_this);
    g.ascii_dump(s);
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000112 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Constraint_toString
(JNIEnv* env, jobject c) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::ostringstream s;
    Constraint ppl_c = build_cxx_constraint(env, c);
    s << ppl_c;
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000111 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Constraint_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    std::ostringstream s;
    Constraint c = build_cxx_constraint(env, j_this);
    c.ascii_dump(s);
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000234 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Grid_1Generator_toString
(JNIEnv* env, jobject g) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::ostringstream s;
    Grid_Generator ppl_g = build_cxx_grid_generator(env, g);
    s << ppl_g;
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000233 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Grid_1Generator_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    std::ostringstream s;
    Grid_Generator g = build_cxx_grid_generator(env, j_this);
    g.ascii_dump(s);
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000154 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Congruence_toString
(JNIEnv* env, jobject g) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::ostringstream s;
    Congruence ppl_g = build_cxx_congruence(env, g);
    s << ppl_g;
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000153 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Congruence_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    std::ostringstream s;
    Congruence c = build_cxx_congruence(env, j_this);
    c.ascii_dump(s);
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000234 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Grid_1Generator_1System_toString
(JNIEnv* env, jobject ggs) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::ostringstream s;
    Grid_Generator_System ppl_ggs = build_cxx_grid_generator_system(env, ggs);
    s << ppl_ggs;
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000240 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Grid_1Generator_1System_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    std::ostringstream s;
    Grid_Generator_System gs = build_cxx_grid_generator_system(env, j_this);
    gs.ascii_dump(s);
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000193 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Generator_1System_toString
(JNIEnv* env, jobject gs) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::ostringstream s;
    Generator_System ppl_gs = build_cxx_generator_system(env, gs);
    s << ppl_gs;
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000200 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Generator_1System_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    std::ostringstream s;
    Generator_System gs = build_cxx_generator_system(env, j_this);
    gs.ascii_dump(s);
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000112 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Constraint_1System_toString
(JNIEnv* env, jobject cs) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::ostringstream s;
    Constraint_System ppl_cs = build_cxx_constraint_system(env, cs);
    s << ppl_cs;
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}


/*! @satisfies PPL-SPEC-000119 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Constraint_1System_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    std::ostringstream s;
    Constraint_System cs = build_cxx_constraint_system(env, j_this);
    cs.ascii_dump(s);
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000154 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Congruence_1System_toString
(JNIEnv* env, jobject cgs) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::ostringstream s;
    Congruence_System ppl_cgs = build_cxx_congruence_system(env, cgs);
    s << ppl_cgs;
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000160 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Congruence_1System_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    std::ostringstream s;
    Congruence_System cs = build_cxx_congruence_system(env, j_this);
    cs.ascii_dump(s);
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/** @satisfies PPL-SPEC-001707 Releases wrapping characters before result creation or on failure. */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_IO_wrap_1string
(JNIEnv* env, jclass, jstring str, jint indent_depth,
 jint preferred_first_line_length, jint preferred_line_length) {
  try {
    unsigned ind = jtype_to_unsigned<unsigned int>(indent_depth);
    unsigned pfll = jtype_to_unsigned<unsigned int>
      (preferred_first_line_length);
    unsigned pll = jtype_to_unsigned<unsigned int>(preferred_line_length);
    require_java_value(str, "null string to wrap");
    const char* chars = env->GetStringUTFChars(str, 0);
    CHECK_RESULT_RETURN(env, chars, 0);
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::string s = [&] {
      const UTF_Chars_Lease lease(env, str, chars);
      return wrap_string(chars, ind, pfll, pll);
    }();
    return env->NewStringUTF(s.c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_initIDs
(JNIEnv* env, jclass problem_class) {
  cached_FMIDs.PIP_Problem_tree_token_ID
    = env->GetFieldID(problem_class, "tree_token", "Ljava/lang/Object;");
  CHECK_RESULT_ASSERT(env, cached_FMIDs.PIP_Problem_tree_token_ID);
  cached_FMIDs.PIP_Problem_invalidate_tree_views_ID
    = env->GetMethodID(problem_class, "invalidate_tree_views", "()V");
  CHECK_RESULT_ASSERT(env, cached_FMIDs.PIP_Problem_invalidate_tree_views_ID);
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Tree_1Node_initIDs
(JNIEnv* env, jclass node_class) {
  cached_FMIDs.PIP_Tree_Node_owner_ID
    = env->GetFieldID(node_class, "owner",
                      "Lparma_polyhedra_library/PIP_Problem;");
  CHECK_RESULT_ASSERT(env, cached_FMIDs.PIP_Tree_Node_owner_ID);
  cached_FMIDs.PIP_Tree_Node_owner_token_ID
    = env->GetFieldID(node_class, "owner_token", "Ljava/lang/Object;");
  CHECK_RESULT_ASSERT(env, cached_FMIDs.PIP_Tree_Node_owner_token_ID);
}

namespace {

/*! @satisfies PPL-SPEC-001690
    @satisfies PPL-SPEC-001691 */
PIP_Problem*
get_java_pip_problem(JNIEnv* env, jobject problem) {
  if (problem == nullptr) {
    throw std::invalid_argument("PPL Java PIP problem is null.");
  }
  PIP_Problem* pointer = static_cast<PIP_Problem*>(get_ptr(env, problem));
  if (pointer == nullptr) {
    throw std::invalid_argument("PPL Java PIP problem has been released.");
  }
  return pointer;
}

/*! @satisfies PPL-SPEC-001691 */
void
invalidate_java_pip_views(JNIEnv* env, jobject problem) {
  // Allocate the new token before entering native code. Failure preserves
  // the old token and problem; tokens cannot wrap while old views exist.
  env->CallVoidMethod(problem,
                      cached_FMIDs.PIP_Problem_invalidate_tree_views_ID);
  CHECK_EXCEPTION_THROW(env);
}

/** @satisfies PPL-SPEC-001691 Invalidates tree tokens and releases an owned PIP problem once. */
void
release_java_pip_problem(JNIEnv* env, jobject problem) {
  PIP_Problem* pointer = static_cast<PIP_Problem*>(get_ptr(env, problem));
  if (!is_java_marked(env, problem)) {
    env->SetObjectField(problem, cached_FMIDs.PIP_Problem_tree_token_ID, 0);
    set_ptr(env, problem, static_cast<PIP_Problem*>(nullptr));
    delete pointer;
  }
}

/** @satisfies PPL-SPEC-001691 Checks the retained PIP owner and captured tree generation. */
const PIP_Tree_Node*
get_java_pip_tree_node(JNIEnv* env, jobject view, bool allow_bottom = false) {
  jobject owner = env->GetObjectField(view, cached_FMIDs.PIP_Tree_Node_owner_ID);
  if (owner == nullptr) {
    throw std::invalid_argument("PPL Java PIP tree handle has no owning problem.");
  }
  jobject captured = env->GetObjectField(view,
                         cached_FMIDs.PIP_Tree_Node_owner_token_ID);
  jobject current = env->GetObjectField(owner,
                         cached_FMIDs.PIP_Problem_tree_token_ID);
  if (get_ptr(env, owner) == nullptr || captured == nullptr
      || !env->IsSameObject(captured, current)) {
    throw std::invalid_argument("PPL Java PIP tree handle is no longer valid: "
                                "the owning problem was modified or released.");
  }
  const auto* node = static_cast<const PIP_Tree_Node*>(get_ptr(env, view));
  if (node == nullptr && !allow_bottom) {
    throw std::invalid_argument("PPL Java PIP tree handle is bottom.");
  }
  return node;
}

/*! @satisfies PPL-SPEC-001691 */
jobject
build_java_pip_tree_view(JNIEnv* env, const PIP_Tree_Node* node,
                         jobject owner, jobject token, const char* class_name) {
  jclass node_class = env->FindClass(class_name);
  CHECK_RESULT_THROW(env, node_class);
  jmethodID constructor = env->GetMethodID(node_class, "<init>", "()V");
  CHECK_RESULT_THROW(env, constructor);
  jobject view = env->NewObject(node_class, constructor);
  CHECK_RESULT_THROW(env, view);
  set_ptr(env, view, node, true);
  env->SetObjectField(view, cached_FMIDs.PIP_Tree_Node_owner_ID, owner);
  env->SetObjectField(view, cached_FMIDs.PIP_Tree_Node_owner_token_ID, token);
  CHECK_EXCEPTION_THROW(env);
  return view;
}

/*! @satisfies PPL-SPEC-001691 */
jobject
build_java_pip_child_view(JNIEnv* env, const PIP_Tree_Node* node,
                          jobject parent, const char* kind) {
  jobject owner = env->GetObjectField(parent,
                                     cached_FMIDs.PIP_Tree_Node_owner_ID);
  jobject token = env->GetObjectField(parent,
                                     cached_FMIDs.PIP_Tree_Node_owner_token_ID);
  return build_java_pip_tree_view(env, node, owner, token, kind);
}

} // namespace

/*! @satisfies PPL-SPEC-001484
    @satisfies PPL-SPEC-001485
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_build_1cpp_1object__J
(JNIEnv* env, jobject j_this_pip_problem, jlong j_dim) {
  try {
    dimension_type ppl_dim = jtype_to_unsigned<dimension_type>(j_dim);
    PIP_Problem* pip_ptr = new PIP_Problem(ppl_dim);
    set_ptr(env, j_this_pip_problem,  pip_ptr);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001484
    @satisfies PPL-SPEC-001485
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_build_1cpp_1object__JLparma_1polyhedra_1library_Constraint_1System_2Lparma_1polyhedra_1library_Variables_1Set_2
(JNIEnv* env , jobject j_this_pip_problem, jlong j_dim,
 jobject j_cs, jobject j_vars) {
  try {
    dimension_type p_dim = jtype_to_unsigned<dimension_type>(j_dim);
    Constraint_System p_cs = build_cxx_constraint_system(env, j_cs);
    Variables_Set p_vars = build_cxx_variables_set(env, j_vars);
    PIP_Problem* pip_ptr = new PIP_Problem(p_dim, p_cs.begin(),
                                           p_cs.end(), p_vars);
    set_ptr(env, j_this_pip_problem, pip_ptr);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001484
    @satisfies PPL-SPEC-001485
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_build_1cpp_1object__Lparma_1polyhedra_1library_PIP_1Problem_2
(JNIEnv* env, jobject j_this, jobject j_y) {
  try {
    PIP_Problem* source = get_java_pip_problem(env, j_y);
    PIP_Problem* copy = new PIP_Problem(*source);
    set_ptr(env, j_this, copy);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001495
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_OK
(JNIEnv* env , jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    return pip->OK();
  }
  CATCH_ALL;
  return false;
}

/*! @satisfies PPL-SPEC-001495
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_total_1memory_1in_1bytes
(JNIEnv* env , jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    return java_unsigned_value(pip->total_memory_in_bytes());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001495
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_external_1memory_1in_1bytes
(JNIEnv* env , jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    return java_unsigned_value(pip->external_memory_in_bytes());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001493
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_toString
(JNIEnv* env, jobject j_this) {
  try {
    PIP_Problem* pip = get_java_pip_problem(env, j_this);
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::ostringstream stream;
    stream << *pip;
    return env->NewStringUTF(stream.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001494
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    PIP_Problem* this_ptr
      = get_java_pip_problem(env, j_this);
    std::ostringstream s;
    this_ptr->ascii_dump(s);
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_free
(JNIEnv* env, jobject j_this) {
  release_java_pip_problem(env, j_this);
}

/*! @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_finalize
(JNIEnv* env, jobject j_this) {
  release_java_pip_problem(env, j_this);
}

/*! @satisfies PPL-SPEC-001484
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_max_1space_1dimension
(JNIEnv* env , jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    return java_dimension_limit(pip->max_space_dimension());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001484
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_space_1dimension
(JNIEnv* env , jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    return java_unsigned_value(pip->space_dimension());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001492
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_get_1big_1parameter_1dimension
(JNIEnv* env , jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    return pip->get_big_parameter_dimension();
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001487
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_parameter_1space_1dimensions
(JNIEnv* env , jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    return build_java_variables_set(env, pip->parameter_space_dimensions());
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001492
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_set_1big_1parameter_1dimension
(JNIEnv* env , jobject j_this_pip_problem, jlong j_dim) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    dimension_type ppl_dim = jtype_to_unsigned<dimension_type>(j_dim);
    invalidate_java_pip_views(env, j_this_pip_problem);
    pip->set_big_parameter_dimension(ppl_dim);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001729 */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_number_1of_1parameter_1space_1dimensions
(JNIEnv* env , jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    return java_unsigned_value(pip->parameter_space_dimensions().size());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001485
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_clear
(JNIEnv* env, jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    invalidate_java_pip_views(env, j_this_pip_problem);
    pip->clear();
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001486
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_add_1space_1dimensions_1and_1embed
(JNIEnv* env , jobject j_this_pip_problem, jlong j_dim_vars, jlong j_dim_pars) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    dimension_type ppl_dim_vars = jtype_to_unsigned<dimension_type>(j_dim_vars);
    dimension_type ppl_dim_pars = jtype_to_unsigned<dimension_type>(j_dim_pars);
    check_java_dimension_growth(pip->space_dimension(), ppl_dim_vars,
                                ppl_dim_pars, pip->max_space_dimension());
    invalidate_java_pip_views(env, j_this_pip_problem);
    pip->add_space_dimensions_and_embed(ppl_dim_vars, ppl_dim_pars);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001487
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_add_1to_1parameter_1space_1dimensions
(JNIEnv* env , jobject j_this_pip_problem, jobject j_vars) {
  try {
    Variables_Set ppl_vars = build_cxx_variables_set(env, j_vars);
    PIP_Problem* pip = get_java_pip_problem(env, j_this_pip_problem);
    invalidate_java_pip_views(env, j_this_pip_problem);
    pip->add_to_parameter_space_dimensions(ppl_vars);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001729 */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_number_1of_1constraints
(JNIEnv* env , jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    return pip->constraints_end() - pip->constraints_begin();
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001488
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_add_1constraint
(JNIEnv* env , jobject j_this_pip_problem, jobject j_c) {
  try {
    Constraint c = build_cxx_constraint(env, j_c);
    PIP_Problem* pip = get_java_pip_problem(env, j_this_pip_problem);
    invalidate_java_pip_views(env, j_this_pip_problem);
    pip->add_constraint(c);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001488
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_add_1constraints
(JNIEnv* env , jobject j_this_pip_problem, jobject j_cs) {
  try {
    Constraint_System cs = build_cxx_constraint_system(env, j_cs);
    PIP_Problem* pip = get_java_pip_problem(env, j_this_pip_problem);
    invalidate_java_pip_views(env, j_this_pip_problem);
    pip->add_constraints(cs);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001489
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_is_1satisfiable
(JNIEnv* env , jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    return pip->is_satisfiable();
  }
  CATCH_ALL;
  return false;
}

/*! @satisfies PPL-SPEC-001489
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL Java_parma_1polyhedra_1library_PIP_1Problem_solve
(JNIEnv* env , jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    return build_java_pip_status(env, pip->solve());
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001490
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL Java_parma_1polyhedra_1library_PIP_1Problem_solution
(JNIEnv* env, jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip = get_java_pip_problem(env, j_this_pip_problem);
    const PIP_Tree_Node* node = pip->solution();
    jobject token = env->GetObjectField(j_this_pip_problem,
                                        cached_FMIDs.PIP_Problem_tree_token_ID);
    return build_java_pip_tree_view(env, node, j_this_pip_problem, token,
                                    "parma_polyhedra_library/PIP_Tree_Node");
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001490
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_optimizing_1solution
(JNIEnv* env, jobject j_this_pip_problem) {
  try {
    PIP_Problem* pip = get_java_pip_problem(env, j_this_pip_problem);
    const PIP_Tree_Node* node = pip->optimizing_solution();
    jobject token = env->GetObjectField(j_this_pip_problem,
                                        cached_FMIDs.PIP_Problem_tree_token_ID);
    return build_java_pip_tree_view(env, node, j_this_pip_problem, token,
                                    "parma_polyhedra_library/PIP_Tree_Node");
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_get_1pip_1problem_1control_1parameter
(JNIEnv* env , jobject j_this_pip_problem,
 jobject j_cpn) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    PIP_Problem::Control_Parameter_Name ppl_cpn
      = build_cxx_pip_problem_control_parameter_name(env, j_cpn);
    return
      build_java_pip_problem_control_parameter_value
        (env, pip->get_control_parameter(ppl_cpn));
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001487
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_constraint_1at_1index
(JNIEnv* env, jobject j_this_pip_problem, jlong j_index) {
  try {
    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    dimension_type p_index = jtype_to_unsigned<dimension_type>(j_index);
    const auto begin = pip->constraints_begin();
    const auto count = static_cast<dimension_type>(pip->constraints_end() - begin);
    if (p_index >= count) {
      throw std::invalid_argument("PIP_Problem.constraint_at_index: "
                                  "constraint index out of range");
    }
    return build_java_constraint(env, *(begin + p_index));
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001487
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_constraints
(JNIEnv* env, jobject j_this_pip_problem) {
  try {
    jobject j_cs = env->NewObject(cached_classes.Constraint_System,
                                  cached_FMIDs.Constraint_System_init_ID);
    CHECK_RESULT_RETURN(env, j_cs, 0);

    PIP_Problem* pip
      = get_java_pip_problem(env, j_this_pip_problem);
    for (const auto& constraint :
         std::ranges::subrange(pip->constraints_begin(),
                               pip->constraints_end())) {
      jobject j_constraint = build_java_constraint(env, constraint);
      env->CallBooleanMethod(j_cs,
                             cached_FMIDs.Constraint_System_add_ID,
                             j_constraint);
      CHECK_EXCEPTION_RETURN(env, 0);
    }
    return j_cs;
  }
  CATCH_ALL;
  jobject null = 0;
  return null;
}

/*! @satisfies PPL-SPEC-001491
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_PIP_1Problem_set_1pip_1problem_1control_1parameter
(JNIEnv* env, jobject j_this_pip_problem, jobject j_cpv) {
  try {
    PIP_Problem::Control_Parameter_Value ppl_cpv
      = build_cxx_pip_problem_control_parameter_value(env, j_cpv);
    PIP_Problem* pip = get_java_pip_problem(env, j_this_pip_problem);
    invalidate_java_pip_views(env, j_this_pip_problem);
    pip->set_control_parameter(ppl_cpv);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001505
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_PIP_1Tree_1Node_OK
(JNIEnv* env, jobject j_this) {
  try {
    return get_java_pip_tree_node(env, j_this)->OK();
  }
  CATCH_ALL;
  return false;
}

/*! @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_PIP_1Tree_1Node_constraints
(JNIEnv* env, jobject j_this) {
  try {
    return build_java_constraint_system(env,
             get_java_pip_tree_node(env, j_this)->constraints());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001503
    @satisfies PPL-SPEC-001504
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_PIP_1Tree_1Node_as_1solution
(JNIEnv* env, jobject j_this) {
  try {
    const PIP_Tree_Node* node = get_java_pip_tree_node(env, j_this, true);
    const PIP_Solution_Node* solution = node == nullptr
      ? nullptr : node->as_solution();
    if (solution == nullptr) {
      return 0;
    }
    return build_java_pip_child_view(env, solution, j_this, "parma_polyhedra_library/PIP_Solution_Node");
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001503
    @satisfies PPL-SPEC-001504
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_PIP_1Tree_1Node_as_1decision
(JNIEnv* env, jobject j_this) {
  try {
    const PIP_Tree_Node* node = get_java_pip_tree_node(env, j_this, true);
    const PIP_Decision_Node* decision = node == nullptr
      ? nullptr : node->as_decision();
    if (decision == nullptr) {
      return 0;
    }
    return build_java_pip_child_view(env, decision, j_this, "parma_polyhedra_library/PIP_Decision_Node");
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001729 */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_PIP_1Tree_1Node_number_1of_1artificials
(JNIEnv* env, jobject j_this) {
  try {
    return java_unsigned_value(
             get_java_pip_tree_node(env, j_this)->art_parameter_count());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_PIP_1Tree_1Node_artificials
(JNIEnv* env, jobject j_this) {
  try {
    const PIP_Tree_Node* node = get_java_pip_tree_node(env, j_this);
    jobject result = env->NewObject(cached_classes.Artificial_Parameter_Sequence,
                        cached_FMIDs.Artificial_Parameter_Sequence_init_ID);
    CHECK_RESULT_THROW(env, result);
    for (auto& value :
         std::ranges::subrange(node->art_parameter_begin(),
                               node->art_parameter_end())) {
      jobject parameter = build_java_artificial_parameter(env, value);
      env->CallBooleanMethod(result,
                             cached_FMIDs.Artificial_Parameter_Sequence_add_ID,
                             parameter);
      CHECK_EXCEPTION_THROW(env);
    }
    return result;
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001505
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_PIP_1Tree_1Node_toString
(JNIEnv* env, jobject j_this) {
  try {
    const PIP_Tree_Node* node = get_java_pip_tree_node(env, j_this);
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::ostringstream stream;
    stream << *node;
    return env->NewStringUTF(stream.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001504
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_PIP_1Decision_1Node_child_1node
(JNIEnv* env, jobject j_this, jboolean j_branch) {
  try {
    const PIP_Decision_Node* node
      = get_java_pip_tree_node(env, j_this)->as_decision();
    if (node == nullptr) {
      throw std::invalid_argument("PIP tree node is not a decision node.");
    }
    const PIP_Tree_Node* child = node->child_node(j_branch);
    if (child == nullptr) {
      return 0;
    }
    return build_java_pip_child_view(env, child, j_this, "parma_polyhedra_library/PIP_Tree_Node");
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001503
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jobject JNICALL
Java_parma_1polyhedra_1library_PIP_1Solution_1Node_parametric_1values
(JNIEnv* env, jobject j_this, jobject j_var) {
  try {
    // Validate the variable before borrowing the native pointer.
    Variable variable = build_cxx_variable(env, j_var);
    const PIP_Solution_Node* node
      = get_java_pip_tree_node(env, j_this)->as_solution();
    if (node == nullptr) {
      throw std::invalid_argument("PIP tree node is not a solution node.");
    }
    return build_affine_expression(env, node->parametric_values(variable));
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Artificial_1Parameter_initIDs
(JNIEnv* env, jclass j_artificial_parameter_class) {
  jfieldID fID;
  fID = env->GetFieldID(j_artificial_parameter_class, "le",
                        "Lparma_polyhedra_library/Linear_Expression;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Artificial_Parameter_le_ID = fID;
  fID = env->GetFieldID(j_artificial_parameter_class, "den",
                        "Lparma_polyhedra_library/Coefficient;");
  CHECK_RESULT_ASSERT(env, fID);
  cached_FMIDs.Artificial_Parameter_den_ID = fID;
  jmethodID mID;
  mID = env->GetMethodID(j_artificial_parameter_class, "<init>",
                         "(Lparma_polyhedra_library/Linear_Expression;"
                         "Lparma_polyhedra_library/Coefficient;)V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Artificial_Parameter_init_ID = mID;
}

/*! @satisfies PPL-SPEC-001501 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Artificial_1Parameter_ascii_1dump
(JNIEnv* env, jobject j_this) {
  try {
    std::ostringstream s;
    PIP_Tree_Node::Artificial_Parameter art
      = build_cxx_artificial_parameter(env, j_this);
    art.ascii_dump(s);
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001501 */
JNIEXPORT jstring JNICALL
Java_parma_1polyhedra_1library_Artificial_1Parameter_toString
(JNIEnv* env, jobject j_this) {
  try {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    std::ostringstream s;
    PIP_Tree_Node::Artificial_Parameter ppl_art
      = build_cxx_artificial_parameter(env, j_this);
    s << ppl_art;
    return env->NewStringUTF(s.str().c_str());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-001689 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Artificial_1Parameter_1Sequence_initIDs
(JNIEnv* env, jclass j_aps_class) {
  jmethodID mID;
  mID = env->GetMethodID(j_aps_class, "<init>", "()V");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Artificial_Parameter_Sequence_init_ID = mID;
  mID = env->GetMethodID(j_aps_class, "add", "(Ljava/lang/Object;)Z");
  CHECK_RESULT_ASSERT(env, mID);
  cached_FMIDs.Artificial_Parameter_Sequence_add_ID = mID;
}


/*! @satisfies PPL-SPEC-001690 Contains native failures.
    @satisfies PPL-SPEC-001691 Rejects released native wrappers. */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Partial_1Function_build_1cpp_1object
(JNIEnv* env, jobject j_this_pfunc) {
  try {
    Partial_Function* pfunc_ptr = new Partial_Function;
    set_ptr(env, j_this_pfunc,  pfunc_ptr);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-000005
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_Partial_1Function_has_1empty_1codomain
(JNIEnv* env , jobject j_this_pfunc) {
  try {
    Partial_Function* pfunc
      = reinterpret_cast<Partial_Function*>(get_domain_ptr(env, j_this_pfunc));
    return pfunc->has_empty_codomain();
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000006
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_Partial_1Function_max_1in_1codomain
(JNIEnv* env , jobject j_this_pfunc) {
  try {
    Partial_Function* pfunc
      = reinterpret_cast<Partial_Function*>(get_domain_ptr(env, j_this_pfunc));
    return java_unsigned_value(pfunc->max_in_codomain());
  }
  CATCH_ALL;
  return 0;
}

/*! @satisfies PPL-SPEC-000004
    @satisfies PPL-SPEC-001691 */
JNIEXPORT jlong JNICALL
Java_parma_1polyhedra_1library_Partial_1Function_maps
(JNIEnv* env, jobject j_this_pfunc, jlong j_i) {
  try {
    Partial_Function* pfunc
      = reinterpret_cast<Partial_Function*>(get_domain_ptr(env, j_this_pfunc));
    dimension_type i = jtype_to_unsigned<dimension_type>(j_i);
    dimension_type j;
    return pfunc->maps(i, j) ? java_unsigned_value(j) : -1;
  }
  CATCH_ALL;
  return -1;
}

/*! @satisfies PPL-SPEC-000003
    @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Partial_1Function_insert
(JNIEnv* env , jobject j_this_pfunc, jlong i, jlong j) {
  try {
    Partial_Function* pfunc
      = reinterpret_cast<Partial_Function*>(get_domain_ptr(env, j_this_pfunc));
    const dimension_type source = jtype_to_unsigned<dimension_type>(i);
    const dimension_type target = jtype_to_unsigned<dimension_type>(j);
    pfunc->insert(source, target);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Partial_1Function_free
(JNIEnv* env, jobject j_this) {
  try {
    release_java_domain<Partial_Function>(env, j_this);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001691 */
JNIEXPORT void JNICALL
Java_parma_1polyhedra_1library_Partial_1Function_finalize
(JNIEnv* env, jobject j_this) {
  try {
    release_java_domain<Partial_Function>(env, j_this);
  }
  CATCH_ALL;
}

/*! @satisfies PPL-SPEC-001669 */
JNIEXPORT jboolean JNICALL
Java_parma_1polyhedra_1library_Parma_1Polyhedra_1Library_is_1mixed_1integer_1satisfiable
(JNIEnv* env, jclass, jlong dimension, jobject constraints, jobject integers) {
  try {
    const dimension_type dim = jtype_to_unsigned<dimension_type>(dimension);
    return Interfaces::mixed_integer_satisfiable_for_interfaces(
      dim, build_cxx_constraint_system(env, constraints),
      build_cxx_variables_set(env, integers));
  }
  CATCH_ALL;
  return false;
}
