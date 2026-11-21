/* Floating-point environment for a native Java domain operation.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#ifndef PPL_ppl_java_rounding_hh
#define PPL_ppl_java_rounding_hh 1

#include "ppl.hh"
#include <cfenv>
#include <stdexcept>

namespace Parma_Polyhedra_Library::Interfaces::Java {

// The JVM can reset SSE rounding independently of x87, even after library
// initialization. Save the complete host environment, establish PPL rounding
// after Java argument conversion, and restore the host on every exit path.
/*! @satisfies PPL-SPEC-001730 */
class Java_FPU_Guard {
#if PPL_CAN_CONTROL_FPU
  std::fenv_t saved;
#endif

public:
  /*! @satisfies PPL-SPEC-001730 */
  Java_FPU_Guard() {
#if PPL_CAN_CONTROL_FPU
    if (std::fegetenv(&saved) != 0) {
      throw std::runtime_error("Cannot save the Java floating-point environment.");
    }
    set_rounding_for_PPL();
#endif
  }

  /*! @satisfies PPL-SPEC-001730 */
  ~Java_FPU_Guard() {
#if PPL_CAN_CONTROL_FPU
    std::fesetenv(&saved);
#endif
  }

  /*! @satisfies PPL-SPEC-001730 */
  Java_FPU_Guard(const Java_FPU_Guard&) = delete;
  /*! @satisfies PPL-SPEC-001730 */
  Java_FPU_Guard& operator=(const Java_FPU_Guard&) = delete;
};

} // namespace Parma_Polyhedra_Library::Interfaces::Java

#endif // !defined(PPL_ppl_java_rounding_hh)
