/* @verifies PPL-SPEC-001691 Checks native ownership publication and cleanup.
   Fault injection for native ownership publication.
   Copyright (C) 2026 BUGSENG srl (https://bugseng.com).
   Distributed under the GNU Affero General Public License, version 3 only. */
#include <jni.h>
#include <atomic>
#include <cstdlib>
#include <new>
#include <cstdarg>

namespace {
/*! @verifies PPL-SPEC-001691 */
thread_local bool observing_cpp_allocations = false;
/*! @verifies PPL-SPEC-001691 */
thread_local unsigned allocations = 0;
/*! @verifies PPL-SPEC-001691 */
thread_local unsigned fail_allocation = 0;
/*! @verifies PPL-SPEC-001691 */
thread_local unsigned objects = 0;
/*! @verifies PPL-SPEC-001691 */
thread_local unsigned fail_object = 0;
/*! @verifies PPL-SPEC-001691 */
thread_local unsigned lookups = 0;
/*! @verifies PPL-SPEC-001691 */
thread_local unsigned fail_lookup = 0;
/*! @verifies PPL-SPEC-001691 */
thread_local bool failed = false;
/*! @verifies PPL-SPEC-001691 */
thread_local bool fail_generation = false;
/*! @verifies PPL-SPEC-001691 */
thread_local const JNINativeInterface_* original = nullptr;
/*! @verifies PPL-SPEC-001691 */
thread_local JNINativeInterface_ hooks{};
/*! @verifies PPL-SPEC-001691 */
thread_local jmethodID renew_generation = nullptr;
/*! @verifies PPL-SPEC-001691 */
std::atomic_flag records_lock = ATOMIC_FLAG_INIT;
/*! @verifies PPL-SPEC-001691 */
void* records[65536]{};
/*! @verifies PPL-SPEC-001691 */
unsigned live = 0;
/*! @verifies PPL-SPEC-001691 */
bool exhausted = false;
/*! @verifies PPL-SPEC-001691 */
struct Lock {
  /*! @verifies PPL-SPEC-001691 */
  Lock() { while (records_lock.test_and_set(std::memory_order_acquire)) {} }
  /*! @verifies PPL-SPEC-001691 */
  ~Lock() { records_lock.clear(std::memory_order_release); }
};
/*! @verifies PPL-SPEC-001691 */
void record(void* p) {
  Lock lock;
  if (live == 65536) exhausted = true;
  else records[live++] = p;
}
/*! @verifies PPL-SPEC-001691 */
void forget(void* p) {
  if (!p) return;
  Lock lock;
  for (unsigned i = 0; i < live; ++i) if (records[i] == p) {
    records[i] = records[--live]; return;
  }
}
/*! @verifies PPL-SPEC-001691 */
void out_of_memory(JNIEnv* env) {
  failed = true;
  jclass error = original->FindClass(env, "java/lang/OutOfMemoryError");
  if (error) original->ThrowNew(env, error, "injected publication failure");
}
/*! @verifies PPL-SPEC-001691 */
jclass JNICALL find_class(JNIEnv* env, const char* name) {
  if (++lookups == fail_lookup) { out_of_memory(env); return nullptr; }
  return original->FindClass(env, name);
}
/*! @verifies PPL-SPEC-001691 */
jmethodID JNICALL get_method(JNIEnv* env, jclass cls, const char* name, const char* signature) {
  if (++lookups == fail_lookup) { out_of_memory(env); return nullptr; }
  return original->GetMethodID(env, cls, name, signature);
}
/*! @verifies PPL-SPEC-001691 */
jobject JNICALL new_object(JNIEnv* env, jclass cls, jmethodID ctor, va_list args) {
  if (++objects == fail_object) { out_of_memory(env); return nullptr; }
  return original->NewObjectV(env, cls, ctor, args);
}
/*! @verifies PPL-SPEC-001691 */
void JNICALL call_void(JNIEnv* env, jobject object, jmethodID method, va_list args) {
  if (fail_generation && method == renew_generation) {
    out_of_memory(env);
    return;
  }
  original->CallVoidMethodV(env, object, method, args);
}
}

/*! @verifies PPL-SPEC-001691 */
void* operator new(std::size_t n) {
  if (observing_cpp_allocations && ++allocations == fail_allocation) {
    failed = true;
    throw std::bad_alloc();
  }
  void* p = std::malloc(n ? n : 1);
  if (!p) throw std::bad_alloc();
  if (observing_cpp_allocations) record(p);
  return p;
}
/*! @verifies PPL-SPEC-001691 */
void operator delete(void* p) noexcept { forget(p); std::free(p); }
/*! @verifies PPL-SPEC-001691 */
void operator delete(void* p, std::size_t) noexcept { ::operator delete(p); }
/*! @verifies PPL-SPEC-001691 */
void* operator new[](std::size_t n) { return ::operator new(n); }
/*! @verifies PPL-SPEC-001691 */
void operator delete[](void* p) noexcept { ::operator delete(p); }
/*! @verifies PPL-SPEC-001691 */
void operator delete[](void* p, std::size_t) noexcept { ::operator delete(p); }

/** @verifies PPL-SPEC-001691 Injects JNI wrapper and owner-token allocation failures. */
extern "C" JNIEXPORT void JNICALL
Java_Native_1Publication_1test1_begin(JNIEnv* env, jclass, jint native_n,
                                     jint object_n, jboolean generation, jint lookup_n,
                                     jboolean observe_cpp) {
  original = env->functions;
  jclass base = env->FindClass("parma_polyhedra_library/PPL_Object");
  renew_generation = env->GetMethodID(base, "renew_generation", "()V");
  hooks = *original;
  hooks.FindClass = find_class;
  hooks.GetMethodID = get_method;
  hooks.NewObjectV = new_object;
  hooks.CallVoidMethodV = call_void;
  allocations = objects = lookups = 0;
  fail_allocation = native_n;
  fail_object = object_n;
  fail_lookup = lookup_n;
  fail_generation = generation;
  failed = false;
  env->functions = &hooks;
  // JNI hooks remain active in both modes. A late-loaded test DSO may
  // intercept only some native allocations/deallocations, so raw allocation
  // accounting is valid only when the launcher enables its preload contract.
  observing_cpp_allocations = observe_cpp != JNI_FALSE;
}
/** @verifies PPL-SPEC-001691 Reports native allocation balance after public operations. */
extern "C" JNIEXPORT jlongArray JNICALL
Java_Native_1Publication_1test1_end(JNIEnv* env, jclass) {
  observing_cpp_allocations = false;
  env->functions = original;
  jlong result[] = {allocations, objects, failed, live, exhausted, lookups};
  jlongArray array = env->NewLongArray(6);
  if (array) env->SetLongArrayRegion(array, 0, 6, result);
  return array;
}
