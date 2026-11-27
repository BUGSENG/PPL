/* Domain-independent part of the Java interface: inline functions.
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

#ifndef PPL_ppl_java_common_inlines_hh
#define PPL_ppl_java_common_inlines_hh 1

#include <cassert>
#include <ranges>
#include <initializer_list>
#include <cstring>
#include "ppl_java_rounding.hh"

namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace Java {

//! Java-interface specific library initialization.
//! @param env JNI environment of the thread initializing the shared class cache.
//! @satisfies PPL-SPEC-001689
inline void
java_initialize_aux(JNIEnv* env) {
  cached_classes.init_cache(env);
}

/*! @satisfies PPL-SPEC-001689 */
inline void
java_finalize_aux(JNIEnv* env) {
  cached_classes.clear_cache(env);
}

//! Java-interface specific thread initialization.
//! @satisfies PPL-SPEC-001689
inline void
java_thread_initialize_aux(JNIEnv* /* env */) {
  /*
    Currently, nothing to do.
    Keep anyway this helper function for clarity.
  */
}

//! Java-interface specific thread finalization.
//! @param env JNI environment used to release this thread's stringifier reference.
//! @satisfies PPL-SPEC-001689
inline void
java_thread_finalize_aux(JNIEnv* env) {
  reset_deterministic_timeout();
  cached_TLSs.clear_Variable_Stringifier_data(env);
}

inline void
delete_global_ref(JNIEnv* env, jclass& ref) {
  assert(env != NULL);
  if (ref != NULL) {
    env->DeleteGlobalRef(ref);
    ref = NULL;
  }
}

inline void
delete_global_ref(JNIEnv* env, jobject& ref) {
  assert(env != NULL);
  if (ref != NULL) {
    env->DeleteGlobalRef(ref);
    ref = NULL;
  }
}

/*! @satisfies PPL-SPEC-001728 */
template <typename U, typename V>
U
jtype_to_unsigned(const V& value) {
  if (value < 0)
    throw std::invalid_argument("not an unsigned integer.");

  if (sizeof(U) < sizeof(V)) {
    if (value > static_cast<V>(std::numeric_limits<U>::max()))
      throw std::invalid_argument("unsigned integer out of range.");
  }

  return value;
}

template <typename T>
inline void
set_ptr(JNIEnv* env, jobject ppl_object,
        const T* address, bool to_be_marked) {
  const T* ptr = (to_be_marked ? mark(address) : address);
  jlong pointer_value = reinterpret_cast<jlong>(ptr);
  assert(reinterpret_cast<const T*>(pointer_value) == ptr);
  env->SetLongField(ppl_object, cached_FMIDs.PPL_Object_ptr_ID, pointer_value);
}

inline void*
get_ptr(JNIEnv* env, jobject ppl_object) {
  jlong pointer_value
    = env->GetLongField(ppl_object, cached_FMIDs.PPL_Object_ptr_ID);
  void* ptr = reinterpret_cast<void*>(pointer_value);
  assert(reinterpret_cast<jlong>(ptr) == pointer_value);
  return unmark(ptr);
}

inline bool
is_java_marked(JNIEnv* env, jobject ppl_object) {
  jlong pointer_value
    = env->GetLongField(ppl_object, cached_FMIDs.PPL_Object_ptr_ID);
  const void* ptr = reinterpret_cast<const void*>(pointer_value);
  assert(reinterpret_cast<jlong>(ptr) == pointer_value);
  return marked(ptr);
}

//! Domain/iterator access is checked separately from raw access used by
//! finalizers and the PIP-specific ownership implementation.
//! @param env JNI environment used to inspect ownership and generation fields.
//! @param object Domain or iterator wrapper to validate before native access.
//! @return Its live native address after validating any borrowed-view generation.
//! @satisfies PPL-SPEC-001691
inline void*
get_domain_ptr(JNIEnv* env, jobject object) {
  if (object == nullptr) {
    throw std::invalid_argument("PPL Java domain handle is null.");
  }
  jobject owner = env->GetObjectField(object,
                                     cached_FMIDs.PPL_Object_view_owner_ID);
  if (owner != nullptr) {
    jobject captured = env->GetObjectField(object,
                            cached_FMIDs.PPL_Object_view_generation_ID);
    jobject current = env->GetObjectField(owner,
                            cached_FMIDs.PPL_Object_generation_ID);
    if (get_ptr(env, owner) == nullptr || captured == nullptr
        || !env->IsSameObject(captured, current)) {
      throw std::invalid_argument("PPL Java powerset view is no longer valid.");
    }
  }
  void* pointer = get_ptr(env, object);
  if (pointer == nullptr) {
    throw std::invalid_argument("PPL Java domain handle has been released.");
  }
  return pointer;
}

/*! @satisfies PPL-SPEC-001691 */
inline jobject
java_view_owner(JNIEnv* env, jobject view) {
  (void) get_domain_ptr(env, view);
  jobject owner = env->GetObjectField(view,
                                     cached_FMIDs.PPL_Object_view_owner_ID);
  if (owner == nullptr) {
    throw std::invalid_argument("PPL Java iterator has no owning powerset.");
  }
  return owner;
}

/*! @satisfies PPL-SPEC-001691 */
inline void
bind_java_view(JNIEnv* env, jobject view, jobject owner) {
  (void) get_domain_ptr(env, owner);
  jobject token = env->GetObjectField(owner,
                                     cached_FMIDs.PPL_Object_generation_ID);
  if (token == nullptr) {
    env->CallVoidMethod(owner, cached_FMIDs.PPL_Object_renew_generation_ID);
    CHECK_EXCEPTION_THROW(env);
    token = env->GetObjectField(owner, cached_FMIDs.PPL_Object_generation_ID);
  }
  env->SetObjectField(view, cached_FMIDs.PPL_Object_view_owner_ID, owner);
  env->SetObjectField(view, cached_FMIDs.PPL_Object_view_generation_ID, token);
  CHECK_EXCEPTION_THROW(env);
}

/*! @satisfies PPL-SPEC-001691 */
inline void
require_java_iterator_owner(JNIEnv* env, jobject iterator, jobject owner) {
  if (!env->IsSameObject(java_view_owner(env, iterator), owner)) {
    throw std::invalid_argument("PPL Java iterator belongs to another powerset.");
  }
}

//! All opaque arguments are checked before any token is changed. Native
//! pointers already acquired for this call remain usable during the operation.
//! @param env JNI environment of the calling thread.
//! @param writable Bit mask identifying arguments requiring writable ownership.
//! @param stable Whether the operation preserves existing borrowed-view tokens.
//! @param objects Opaque arguments, in the order represented by the bit mask.
//! @return A guard establishing PPL rounding and restoring the caller's environment.
//! @satisfies PPL-SPEC-001691
inline Java_FPU_Guard
prepare_java_domain_call(JNIEnv* env, unsigned writable, bool stable,
                         std::initializer_list<jobject> objects) {
  unsigned bit = 1;
  for (jobject object : objects) {
    (void) get_domain_ptr(env, object);
    if ((writable & bit) != 0 && is_java_marked(env, object)
        && env->GetObjectField(object,
                              cached_FMIDs.PPL_Object_view_owner_ID) != nullptr) {
      throw std::invalid_argument("Borrowed powerset disjuncts are read-only; "
                                  "make an owned copy to modify one.");
    }
    bit <<= 1;
  }
  if (stable) return Java_FPU_Guard();
  for (auto i = objects.begin(); i != objects.end(); ++i) {
    bool repeated = false;
    for (const auto& previous_object :
         std::ranges::subrange(objects.begin(), i))
      repeated = repeated || env->IsSameObject(*i, previous_object);
    if (!repeated
        && env->GetBooleanField(*i, cached_FMIDs.PPL_Object_view_container_ID)
        && env->GetObjectField(*i, cached_FMIDs.PPL_Object_generation_ID) != nullptr) {
      env->CallVoidMethod(*i, cached_FMIDs.PPL_Object_renew_generation_ID);
      CHECK_EXCEPTION_THROW(env);
    }
  }
  return Java_FPU_Guard();
}

// Clear fields even for a borrowed or already invalidated view. This releases
// Java ownership links, and makes explicit release and finalization idempotent.
/** @satisfies PPL-SPEC-001691 Clears wrapper ownership links and deletes only owned native storage. */
template <typename Domain>
inline void
release_java_domain(JNIEnv* env, jobject object) {
  Domain* pointer = static_cast<Domain*>(get_ptr(env, object));
  bool borrowed = is_java_marked(env, object);
  set_ptr(env, object, static_cast<Domain*>(nullptr));
  env->SetObjectField(object, cached_FMIDs.PPL_Object_view_owner_ID, nullptr);
  env->SetObjectField(object, cached_FMIDs.PPL_Object_view_generation_ID, nullptr);
  env->SetObjectField(object, cached_FMIDs.PPL_Object_generation_ID, nullptr);
  if (!borrowed) delete pointer;
}

inline void
require_java_value(jobject value, const char* message) {
  if (value == nullptr) {
    throw std::invalid_argument(message);
  }
}

inline void
set_coefficient(JNIEnv* env, jobject dst, jobject src) {
  require_java_value(dst, "null coefficient");
  jobject src_bi
    = env->GetObjectField(src, cached_FMIDs.Coefficient_value_ID);
  env->SetObjectField(dst, cached_FMIDs.Coefficient_value_ID, src_bi);
}

/*! @satisfies PPL-SPEC-001728 */
inline void
set_by_reference(JNIEnv* env, jobject by_ref_dst, jobject src) {
  require_java_value(by_ref_dst, "null reference");
  env->SetObjectField(by_ref_dst,
                      cached_FMIDs.By_Reference_obj_ID,
                      src);
}

/*! @satisfies PPL-SPEC-001728 */
inline jobject
get_by_reference(JNIEnv* env, jobject by_reference) {
  require_java_value(by_reference, "null reference");
  return env->GetObjectField(by_reference, cached_FMIDs.By_Reference_obj_ID);
}

/*! @satisfies PPL-SPEC-001728 */
template <typename R>
jobject
build_linear_expression(JNIEnv* env, const R& r) {
  const auto zero = [&]() {
    jobject coefficient = build_java_coeff(env, Coefficient(0));
    jobject result = env->NewObject(cached_classes.Linear_Expression_Coefficient,
      cached_FMIDs.Linear_Expression_Coefficient_init_ID, coefficient);
    CHECK_RESULT_THROW(env, result);
    return result;
  };
  const auto term = [&](Coefficient_traits::const_reference coefficient,
                        Variable variable) {
    jobject j_coefficient = build_java_coeff(env, coefficient);
    jobject j_variable = build_java_variable(env, variable);
    jobject result = env->NewObject(cached_classes.Linear_Expression_Times,
      cached_FMIDs.Linear_Expression_Times_init_from_coeff_var_ID,
      j_coefficient, j_variable);
    CHECK_EXCEPTION_THROW(env);
    return result;
  };
  // Empty and single-coordinate descriptors need no iterator setup.
  const dimension_type dimension = r.space_dimension();
  if (dimension == 0) {
    return zero();
  }
  if (dimension == 1) {
    Coefficient_traits::const_reference coefficient = r.coefficient(Variable(0));
    return coefficient == 0 ? zero() : term(coefficient, Variable(0));
  }
  const auto& expression = [&]() -> decltype(auto) {
    if constexpr (requires { r.expression(); }) {
      return r.expression();
    }
    else {
      return (r);
    }
  }();
  return expression.visit_nonzero_coefficients([&](auto coefficients) {
    auto i = coefficients.begin();
    const auto end = coefficients.end();
    if (i == end) {
      return zero();
    }
    jobject result = term(*i, i.variable());
    for (++i; i != end; ++i) {
      jobject addendum = term(*i, i.variable());
      result = env->CallObjectMethod(result,
        cached_FMIDs.Linear_Expression_sum_ID, addendum);
      CHECK_EXCEPTION_THROW(env);
    }
    return result;
  });
}

/*! @satisfies PPL-SPEC-001728 */
template <typename R>
inline jobject
build_affine_expression(JNIEnv* env, const R& r) {
  jobject homogeneous = build_linear_expression(env, r);
  if (r.inhomogeneous_term() == 0) {
    return homogeneous;
  }
  jobject constant
    = build_java_linear_expression_coefficient(env, r.inhomogeneous_term());
  jobject result = env->CallObjectMethod(homogeneous,
                                         cached_FMIDs.Linear_Expression_sum_ID,
                                         constant);
  CHECK_EXCEPTION_THROW(env);
  return result;
}

/*! @satisfies PPL-SPEC-001728 */
inline Variable
build_cxx_variable(JNIEnv* env, jobject j_var) {
  require_java_value(j_var, "null variable");
  return Variable(jtype_to_unsigned<dimension_type>
                  (env->GetLongField(j_var, cached_FMIDs.Variable_varid_ID)));
}

/*! @satisfies PPL-SPEC-001728 */
inline jobject
build_java_variable(JNIEnv* env, const Variable var) {
  jlong j_var_id = var.id();
  jobject ret = env->NewObject(cached_classes.Variable,
                               cached_FMIDs.Variable_init_ID,
                               j_var_id);
  CHECK_RESULT_THROW(env, ret);
  return ret;
}

inline Coefficient
build_cxx_coeff(JNIEnv* env, jobject j_coeff) {
  require_java_value(j_coeff, "null coefficient");
  jstring bi_string
    = (jstring) env->CallObjectMethod(j_coeff,
                                      cached_FMIDs.Coefficient_toString_ID);
  CHECK_EXCEPTION_THROW(env);
  const char* nativeString = env->GetStringUTFChars(bi_string, 0);
  CHECK_RESULT_THROW(env, nativeString);
  const UTF_Chars_Lease lease(env, bi_string, nativeString);
  return Coefficient(nativeString);
}

inline jobject
build_java_coeff(JNIEnv* env, const Coefficient& ppl_coeff) {
  std::ostringstream s;
  s << ppl_coeff;
  std::string str = s.str();
  jstring coeff_string = env->NewStringUTF(str.c_str());
  CHECK_RESULT_THROW(env, coeff_string);
  jobject ret = env->NewObject(cached_classes.Coefficient,
                               cached_FMIDs.Coefficient_init_from_String_ID,
                               coeff_string);
  CHECK_RESULT_THROW(env, ret);
  return ret;
}

/*! @satisfies PPL-SPEC-001728 */
template <typename System, typename Elem_Builder>
System
build_cxx_system(JNIEnv* env, jobject j_iterable, Elem_Builder build_cxx_elem) {
  require_java_value(j_iterable, "null system");
  // Get the iterator.
  jobject j_iter
    = env->CallObjectMethod(j_iterable, cached_FMIDs.System_iterator_ID);
  CHECK_EXCEPTION_THROW(env);
  // Get the iterator method IDs.
  jmethodID has_next_mID = cached_FMIDs.System_Iterator_has_next_ID;
  jmethodID next_mID = cached_FMIDs.System_Iterator_next_ID;
  // Initialize an empty system.
  System cxx_sys;
  jobject j_element;
  jboolean has_next_value = env->CallBooleanMethod(j_iter, has_next_mID);
  CHECK_EXCEPTION_THROW(env);
  while (has_next_value) {
    j_element = env->CallObjectMethod(j_iter, next_mID);
    CHECK_EXCEPTION_THROW(env);
    cxx_sys.insert(build_cxx_elem(env, j_element));
    has_next_value = env->CallBooleanMethod(j_iter, has_next_mID);
    CHECK_EXCEPTION_THROW(env);
  }
  return cxx_sys;
}

/*! @satisfies PPL-SPEC-001728 */
inline Congruence_System
build_cxx_congruence_system(JNIEnv* env, jobject j_iterable) {
  return
    build_cxx_system<Congruence_System>(env, j_iterable, build_cxx_congruence);
}

/*! @satisfies PPL-SPEC-001728 */
inline Constraint_System
build_cxx_constraint_system(JNIEnv* env, jobject j_iterable) {
  return
    build_cxx_system<Constraint_System>(env, j_iterable, build_cxx_constraint);
}

/*! @satisfies PPL-SPEC-001728 */
inline Generator_System
build_cxx_generator_system(JNIEnv* env, jobject j_iterable) {
  return
    build_cxx_system<Generator_System>(env, j_iterable, build_cxx_generator);
}

/*! @satisfies PPL-SPEC-001728 */
inline Grid_Generator_System
build_cxx_grid_generator_system(JNIEnv* env, jobject j_iterable) {
  return build_cxx_system<Grid_Generator_System> (env, j_iterable,
                                                  build_cxx_grid_generator);
}

} // namespace Java

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_ppl_java_common_inlines_hh)
