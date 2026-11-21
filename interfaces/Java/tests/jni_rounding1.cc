/* Regression for floating-point rounding across JNI domain calls.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_java_rounding.hh"
#include "interfaced_boxes.hh"
#include <cfenv>
#include <iostream>

using namespace Parma_Polyhedra_Library;
using Parma_Polyhedra_Library::Interfaces::Java::Java_FPU_Guard;

#if PPL_CAN_CONTROL_FPU
namespace {

/*! @verifies PPL-SPEC-001730 */
bool
half_has_no_integer() {
  Double_Box half(1);
  half.add_constraint(2*Variable(0) == 1);
  return half.is_discrete() && !half.contains_integer_point();
}

/*! @verifies PPL-SPEC-001730 */
bool
check_modes() {
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) return false;
    {
      Java_FPU_Guard guard;
      if (std::fegetround() != FE_UPWARD || !half_has_no_integer()) return false;
    }
    if (std::fegetround() != mode) return false;
    try {
      Java_FPU_Guard guard;
      throw 1;
    }
    catch (int) {
      if (std::fegetround() != mode) return false;
    }
  }

#if (defined(__i386__) || defined(__x86_64__)) && defined(__SSE__)
  // HotSpot can leave x87 upward but reset SSE to nearest. Looking only at
  // the x87 direction misses precisely the state that broke Double_Box.
  if (std::fesetround(FE_UPWARD) != 0) return false;
  unsigned int original_sse;
  __asm__ __volatile__("stmxcsr %0" : "=m" (original_sse));
  const unsigned int nearest_sse = original_sse & ~0x6000U;
  __asm__ __volatile__("ldmxcsr %0" : : "m" (nearest_sse) : "memory");
  {
    Java_FPU_Guard guard;
    if (!half_has_no_integer()) return false;
  }
  unsigned int restored_sse;
  __asm__ __volatile__("stmxcsr %0" : "=m" (restored_sse));
  if ((restored_sse & 0x6000U) != 0
      || std::fegetround() != FE_UPWARD) return false;
#endif
  return true;
}

} // namespace
#endif

int
main() {
#if PPL_CAN_CONTROL_FPU
  std::fenv_t original;
  if (std::fegetenv(&original) != 0) return 1;
  bool ok = false;
  try {
    ok = check_modes();
  }
  catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
  }
  std::fesetenv(&original);
  if (!ok) std::cerr << "JNI domain rounding or host restoration failed.\n";
  return ok ? 0 : 1;
#else
  return 77;
#endif
}
