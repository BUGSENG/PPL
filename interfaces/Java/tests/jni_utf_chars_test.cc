/* JNI character-lease boundary regressions.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */
#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl.hh"
#include "ppl_java_utf_chars.hh"
#include <cstdlib>
#include <cstdio>
#include <exception>
#include <new>
#include <streambuf>
#include <ostream>

namespace {
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
thread_local bool fail_next_allocation = false;
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
thread_local bool allocation_failed = false;
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
struct Observer {
  const JNINativeInterface_* original = nullptr;
  JNINativeInterface_ hooks{};
  jlong acquired = 0;
  jlong released = 0;
  jstring watched = nullptr;
  jstring string = nullptr;
  const char* chars = nullptr;
  jint mode = 0;
  bool valid = true;
};
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
thread_local Observer observer;
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
const char* JNICALL get_chars(JNIEnv* env, jstring string, jboolean* copy) {
  const bool watched = observer.original->IsSameObject(env, string, observer.watched);
  if (watched && observer.mode == 1) {
    jclass error = env->FindClass("java/lang/OutOfMemoryError");
    if (error) env->ThrowNew(error, "injected UTF acquisition failure");
    return nullptr;
  }
  const char* chars = observer.original->GetStringUTFChars(env, string, copy);
  if (chars && watched) {
    ++observer.acquired;
    observer.valid = observer.valid && observer.chars == nullptr;
    observer.string = string;
    observer.chars = chars;
    if (observer.mode == 2) fail_next_allocation = true;
  }
  return chars;
}
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
void JNICALL release_chars(JNIEnv* env, jstring string, const char* chars) {
  if (chars == observer.chars) {
    ++observer.released;
    observer.valid = observer.valid && string == observer.string;
    observer.chars = nullptr;
  }
  observer.original->ReleaseStringUTFChars(env, string, chars);
}
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
struct Formatter_Stream_Failure {};

/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
class Failing_Buffer : public std::streambuf {
public:
  unsigned writes = 0;

private:
  /*! @verifies PPL-SPEC-001690
      @verifies PPL-SPEC-001707 */
  std::streamsize xsputn(const char*, std::streamsize) override {
    ++writes;
    throw Formatter_Stream_Failure();
  }
  /*! @verifies PPL-SPEC-001690
      @verifies PPL-SPEC-001707 */
  int_type overflow(int_type) override {
    ++writes;
    throw Formatter_Stream_Failure();
  }
};
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
thread_local int fake_acquisitions = 0;
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
thread_local int fake_releases = 0;
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
const char* JNICALL fake_get(JNIEnv*, jstring, jboolean*) { ++fake_acquisitions; return "lease"; }
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
void JNICALL fake_release(JNIEnv*, jstring, const char*) { ++fake_releases; }
}

// Fault injection is confined to the observer's current thread and one
// allocation after a successful UTF acquisition. It is inactive otherwise.
void* operator new(std::size_t size) {
  if (fail_next_allocation) {
    fail_next_allocation = false;
    allocation_failed = true;
    throw std::bad_alloc();
  }
  void* p = std::malloc(size ? size : 1);
  if (!p) throw std::bad_alloc();
  return p;
}
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
void* operator new[](std::size_t n) { return ::operator new(n); }
void operator delete[](void* p) noexcept { std::free(p); }
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
void operator delete[](void* p, std::size_t) noexcept { std::free(p); }

/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
extern "C" JNIEXPORT void JNICALL
Java_JNI_1UTF_1Chars_1test1_begin(JNIEnv* env, jclass, jint mode, jstring watched) {
  observer.original = env->functions;
  observer.watched = static_cast<jstring>(env->NewGlobalRef(watched));
  observer.hooks = *env->functions;
  observer.hooks.GetStringUTFChars = get_chars;
  observer.hooks.ReleaseStringUTFChars = release_chars;
  observer.acquired = observer.released = 0;
  observer.chars = nullptr;
  observer.valid = true;
  observer.mode = mode;
  fail_next_allocation = allocation_failed = false;
  env->functions = &observer.hooks;
}
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
extern "C" JNIEXPORT jlong JNICALL
Java_JNI_1UTF_1Chars_1test1_end(JNIEnv* env, jclass) {
  fail_next_allocation = false;
  env->functions = observer.original;
  env->DeleteGlobalRef(observer.watched);
  observer.watched = nullptr;
  if (!observer.valid) return -1;
  return (observer.acquired << 32) | observer.released;
}
/*! @verifies PPL-SPEC-001690
    @verifies PPL-SPEC-001707 */
extern "C" JNIEXPORT jboolean JNICALL
Java_JNI_1UTF_1Chars_1test1_allocationFailed(JNIEnv*, jclass) {
  return allocation_failed ? JNI_TRUE : JNI_FALSE;
}
/** @verifies PPL-SPEC-001707 Checks ordinary scope exit and bad_alloc unwinding. */
extern "C" JNIEXPORT jboolean JNICALL
Java_JNI_1UTF_1Chars_1test1_guardCleanup(JNIEnv*, jclass) {
  JNINativeInterface_ functions{};
  functions.GetStringUTFChars = fake_get;
  functions.ReleaseStringUTFChars = fake_release;
  JNIEnv env{&functions};
  char cookie;
  auto string = reinterpret_cast<jstring>(&cookie);
  for (bool exceptional : {false, true}) {
    fake_acquisitions = fake_releases = 0;
    try {
      const char* chars = env.GetStringUTFChars(string, nullptr);
      const Parma_Polyhedra_Library::Interfaces::Java::UTF_Chars_Lease
        lease(&env, string, chars);
      if (exceptional) throw std::bad_alloc();
    } catch (const std::bad_alloc&) { }
    if (fake_acquisitions != 1 || fake_releases != 1) return JNI_FALSE;
  }
  return JNI_TRUE;
}
/** @verifies PPL-SPEC-001707 Checks cleanup when the public Variable output stream fails. */
extern "C" JNIEXPORT jboolean JNICALL
Java_JNI_1UTF_1Chars_1test1_writeVariableToFailingStream(JNIEnv*, jclass) {
  Failing_Buffer buffer;
  std::ostream stream(&buffer);
  try {
    stream.exceptions(std::ios_base::badbit);
    using namespace Parma_Polyhedra_Library::IO_Operators;
    stream << Parma_Polyhedra_Library::Variable(0);
  } catch (const Formatter_Stream_Failure&) {
    // Require the exact injected exception after a real failed write.
    if (buffer.writes != 0 && stream.bad()) return JNI_TRUE;
    std::fprintf(stderr,
                 "formatter stream fault: writes=%u bad=%d\n",
                 buffer.writes, int(stream.bad()));
    return JNI_FALSE;
  } catch (const std::exception& error) {
    std::fprintf(stderr,
                 "formatter stream unexpected exception: %s; writes=%u bad=%d\n",
                 error.what(), buffer.writes, int(stream.bad()));
    return JNI_FALSE;
  } catch (...) {
    std::fprintf(stderr,
                 "formatter stream unknown exception: writes=%u bad=%d\n",
                 buffer.writes, int(stream.bad()));
    return JNI_FALSE;
  }
  std::fprintf(stderr,
               "formatter stream fault not raised: writes=%u bad=%d\n",
               buffer.writes, int(stream.bad()));
  return JNI_FALSE;
}

/** @verifies PPL-SPEC-001707 Checks that release preserves a pending Java exception. */
extern "C" JNIEXPORT void JNICALL
Java_JNI_1UTF_1Chars_1test1_releaseWhilePending(JNIEnv* env, jclass, jstring string, jthrowable error) {
  const char* chars = env->GetStringUTFChars(string, nullptr);
  if (!chars) return;
  const Parma_Polyhedra_Library::Interfaces::Java::UTF_Chars_Lease lease(env, string, chars);
  env->Throw(error);
}
