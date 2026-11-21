/* Scoped release of JNI modified UTF-8 character leases.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */
#ifndef PPL_ppl_java_utf_chars_hh
#define PPL_ppl_java_utf_chars_hh 1
#include <jni.h>

namespace Parma_Polyhedra_Library {
namespace Interfaces {
namespace Java {

/** Owns one non-null GetStringUTFChars result on its acquiring thread.
    The associated JNI environment and string remain valid until destruction.
    @satisfies PPL-SPEC-001707 Releases an adopted JNI UTF-character lease on scope exit.
*/
class UTF_Chars_Lease {
public:
  /*! @satisfies PPL-SPEC-001707 */
  UTF_Chars_Lease(JNIEnv* env, jstring string, const char* chars) noexcept
    : env_(env), string_(string), chars_(chars) { }
  /*! @satisfies PPL-SPEC-001707 */
  ~UTF_Chars_Lease() {
    env_->ReleaseStringUTFChars(string_, chars_);
  }
  /*! @satisfies PPL-SPEC-001707 */
  UTF_Chars_Lease(const UTF_Chars_Lease&) = delete;
  /*! @satisfies PPL-SPEC-001707 */
  UTF_Chars_Lease& operator=(const UTF_Chars_Lease&) = delete;
private:
  JNIEnv* const env_;
  const jstring string_;
  const char* const chars_;
};

} // namespace Java
} // namespace Interfaces
} // namespace Parma_Polyhedra_Library
#endif
