/* Test floating point unit rounding control.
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

#include "ppl-config.h"
#include "fpu_gradual_underflow.hh"
#include "fpu_defs.hh"
#include <iostream>

#if defined(PPL_FPU_IA32_INLINES_HH) && defined(PPL_FPMATH_MAY_USE_SSE)
#if PPL_HAVE_DECL_SIGACTION
#include <signal.h>
#endif
namespace Parma_Polyhedra_Library {
extern PPL_TLS bool have_sse_unit;
}
#endif // defined(PPL_FPU_IA32_INLINES_HH) && defined(PPL_FPMATH_MAY_USE_SSE)

#ifdef PPL_HAVE_FENV_H
#include <fenv.h>
#endif // defined(PPL_HAVE_FENV_H)

#if (defined(PPL_FPU_C99_INLINES_HH) || defined(PPL_FPU_SPARC_INLINES_HH)) \
  && defined(PPL_HAVE_FENV_H) && PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG \
  && defined(FE_ALL_EXCEPT) && defined(FE_INEXACT)
#define PPL_TEST_FENV_INEXACT 1
#endif // (defined(PPL_FPU_C99_INLINES_HH) || defined(PPL_FPU_SPARC_INLINES_HH))
       // && defined(PPL_HAVE_FENV_H) && PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
       // && defined(FE_ALL_EXCEPT) && defined(FE_INEXACT)

#if PPL_CAN_CONTROL_FPU

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-001638
*/
const int rounding_modes[] = {
#ifdef PPL_FPU_TONEAREST
  PPL_FPU_TONEAREST,
#endif
  PPL_FPU_UPWARD,
  PPL_FPU_DOWNWARD,
#ifdef PPL_FPU_TOWARDZERO
  PPL_FPU_TOWARDZERO,
#endif
};

/*!
  @verifies PPL-SPEC-001638
*/
class Rounding_Guard {
public:
  /*!
    @verifies PPL-SPEC-001638
  */
  Rounding_Guard()
    : original(fpu_get_rounding_direction()) {
  }

  /*!
    @verifies PPL-SPEC-001638
  */
  ~Rounding_Guard() {
    fpu_set_rounding_direction(original);
  }

private:
  fpu_rounding_direction_type original;
};

/* @verifies PPL-SPEC-001638 */
template <typename T>
bool
native_division_respects_both_rounding_directions() {
  Rounding_Guard guard;
  volatile T negative = -13, positive = 13, denominator = 17;
  fpu_set_rounding_direction(
    static_cast<fpu_rounding_direction_type>(PPL_FPU_DOWNWARD));
  volatile T negative_down = negative / denominator;
  volatile T positive_down = positive / denominator;
  fpu_set_rounding_direction(
    static_cast<fpu_rounding_direction_type>(PPL_FPU_UPWARD));
  volatile T negative_up = negative / denominator;
  volatile T positive_up = positive / denominator;
  // 13/17 has no finite binary expansion. Both directions must differ,
  // and sign reversal exchanges the lower and upper endpoints.
  return negative_down < negative_up && positive_down < positive_up
    && -negative_down == positive_up && -negative_up == positive_down;
}

/*!
  \brief Check supported native divisions respect both rounding directions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001638
*/
bool
supported_native_divisions_respect_both_rounding_directions() {
  bool correct = true;
#if PPL_SUPPORTED_FLOAT
  correct = native_division_respects_both_rounding_directions<float>()
    && correct;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  correct = native_division_respects_both_rounding_directions<double>()
    && correct;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  correct = native_division_respects_both_rounding_directions<long double>()
    && correct;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return correct;
}

/*! @verifies PPL-SPEC-001638 */
bool
set_and_get_every_supported_rounding_direction() {
  Rounding_Guard guard;
  for (const int mode : rounding_modes) {
    fpu_set_rounding_direction(static_cast<fpu_rounding_direction_type>(mode));
    if (static_cast<int>(fpu_get_rounding_direction()) != mode)
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001638 */
bool
saved_rounding_control_restores_the_default_upward_direction() {
  Rounding_Guard guard;
  // All backends restore the default rounding direction in this case.
  // The IA-32 backend specifically relies on this entry condition.
  fpu_set_rounding_direction(
    static_cast<fpu_rounding_direction_type>(PPL_FPU_UPWARD));
  for (const int mode : rounding_modes) {
    const fpu_rounding_control_word_type saved
      = fpu_save_rounding_direction(
          static_cast<fpu_rounding_direction_type>(mode));
    if (static_cast<int>(fpu_get_rounding_direction()) != mode)
      return false;
    fpu_restore_rounding_direction(saved);
    if (static_cast<int>(fpu_get_rounding_direction()) != PPL_FPU_UPWARD)
      return false;
  }
  return true;
}

#if defined(PPL_FPU_IA32_INLINES_HH) && defined(PPL_FPMATH_MAY_USE_SSE)

#if PPL_HAVE_DECL_SIGACTION
/*! @verifies PPL-SPEC-001638 */
bool
sse_detection_preserves_the_sigill_action() {
  struct sigaction custom = {};
  custom.sa_handler = SIG_IGN;
  sigemptyset(&custom.sa_mask);
  sigaddset(&custom.sa_mask, SIGUSR1);
  struct sigaction previous;
  if (sigaction(SIGILL, &custom, &previous) != 0)
    return false;
  fpu_initialize_control_functions();
  struct sigaction current;
  const bool queried = sigaction(SIGILL, nullptr, &current) == 0;
  const bool restored = sigaction(SIGILL, &previous, nullptr) == 0;
  return queried && restored && current.sa_handler == SIG_IGN
    && sigismember(&current.sa_mask, SIGUSR1) == 1;
}
#endif // PPL_HAVE_DECL_SIGACTION

/*! @verifies PPL-SPEC-001638 */
bool
sse_rounding_restore_preserves_every_arithmetic_status_combination() {
  if (!have_sse_unit)
    return true;
  const int original_x87 = fpu_get_control();
  const unsigned original_sse = sse_get_control();
  bool correct = true;
  // Seed each combination directly, with traps masked. No arithmetic is
  // needed to raise flags, including the denormal-operand status bit.
  for (unsigned flags = 0; flags != 64; ++flags) {
    sse_set_control(PPL_SSE_CONTROL_DEFAULT_BASE
                    | (PPL_FPU_DOWNWARD << 3) | flags);
    fpu_restore_rounding_direction(
      static_cast<fpu_rounding_control_word_type>(0));
    const unsigned actual = sse_get_control();
    correct = (actual & 0x3fU) == flags
      && (actual & ~0x3fU) == PPL_SSE_CONTROL_DEFAULT && correct;
  }
  sse_set_control(original_sse);
  fpu_set_control(original_x87);
  return correct;
}

#endif // defined(PPL_FPU_IA32_INLINES_HH) && defined(PPL_FPMATH_MAY_USE_SSE)

#if defined(PPL_FPU_C99_INLINES_HH) || defined(PPL_FPU_SPARC_INLINES_HH)

/*! @verifies PPL-SPEC-001638 */
bool
nested_rounding_changes_restore_both_saved_directions() {
  Rounding_Guard guard;
  // These backends save the actual previous direction, so nested changes
  // must restore both saved directions, including every nonzero encoding.
  for (const int outer : rounding_modes) {
    fpu_set_rounding_direction(static_cast<fpu_rounding_direction_type>(outer));
    for (const int inner : rounding_modes) {
      const fpu_rounding_control_word_type saved_outer
        = fpu_save_rounding_direction(
            static_cast<fpu_rounding_direction_type>(inner));
      const fpu_rounding_control_word_type saved_inner
        = fpu_save_rounding_direction(
            static_cast<fpu_rounding_direction_type>(PPL_FPU_UPWARD));
      if (static_cast<int>(fpu_get_rounding_direction()) != PPL_FPU_UPWARD)
        return false;
      fpu_restore_rounding_direction(saved_inner);
      if (static_cast<int>(fpu_get_rounding_direction()) != inner)
        return false;
      fpu_restore_rounding_direction(saved_outer);
      if (static_cast<int>(fpu_get_rounding_direction()) != outer)
        return false;
    }
  }
  return true;
}

#endif // defined(PPL_FPU_C99_INLINES_HH) || defined(PPL_FPU_SPARC_INLINES_HH)

#if defined(PPL_TEST_FENV_INEXACT)

// Every status test runs with traps disabled and restores the complete
// environment, including original exception flags, enables and rounding.
/*!
  @verifies PPL-SPEC-001638
*/
class Exception_Guard {
public:
  /*!
    @verifies PPL-SPEC-001638
  */
  Exception_Guard()
    : saved(fegetenv(&original) == 0), held(false) {
    if (saved) {
      fenv_t ignored;
      held = feholdexcept(&ignored) == 0;
    }
  }

  /*!
    @verifies PPL-SPEC-001638
  */
  ~Exception_Guard() {
    if (saved)
      fesetenv(&original);
  }

  /*!
    @verifies PPL-SPEC-001638
  */
  bool valid() const { return held; }

  /*!
    @verifies PPL-SPEC-001638
  */
  bool restore() {
    if (!saved)
      return false;
    const bool restored = fesetenv(&original) == 0;
    if (restored)
      saved = false;
    return restored;
  }

private:
  fenv_t original;
  bool saved;
  bool held;
};

/*! @verifies PPL-SPEC-001638 */
bool
rounding_save_restore_preserves_the_inexact_status_flag() {
  Exception_Guard guard;
  if (!guard.valid())
    return false;
  const bool raised = feclearexcept(FE_ALL_EXCEPT) == 0
    && feraiseexcept(FE_INEXACT) == 0;
  fpu_set_rounding_direction(
    static_cast<fpu_rounding_direction_type>(PPL_FPU_UPWARD));
  const fpu_rounding_control_word_type saved
    = fpu_save_rounding_direction(
        static_cast<fpu_rounding_direction_type>(PPL_FPU_DOWNWARD));
  fpu_restore_rounding_direction(saved);
  const bool preserved = fpu_check_inexact() == 1
    && (fetestexcept(FE_INEXACT) & FE_INEXACT) != 0;
  return guard.restore() && raised && preserved;
}

#ifdef FE_DIVBYZERO

/*! @verifies PPL-SPEC-001638 */
bool
reset_inexact_preserves_other_exceptions_and_rounding() {
  Exception_Guard guard;
  if (!guard.valid())
    return false;
  bool correct = true;
  for (const int mode : rounding_modes) {
    fpu_set_rounding_direction(static_cast<fpu_rounding_direction_type>(mode));
    const bool cleared = feclearexcept(FE_ALL_EXCEPT) == 0;
#if PPL_SUPPORTED_DOUBLE
    typedef double Type;
#elif PPL_SUPPORTED_FLOAT
    typedef float Type;
#elif PPL_SUPPORTED_LONG_DOUBLE
    typedef long double Type;
#else // !(PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_LONG_DOUBLE)
    // With no supported payload type, exercise the exception API directly.
    const bool raised = feraiseexcept(FE_DIVBYZERO | FE_INEXACT) == 0;
    fpu_reset_inexact();
    const bool reset = fpu_check_inexact() == 0
      && (fetestexcept(FE_INEXACT) & FE_INEXACT) == 0
      && (fetestexcept(FE_DIVBYZERO) & FE_DIVBYZERO) != 0
      && static_cast<int>(fpu_get_rounding_direction()) == mode;
    correct = correct && cleared && raised && reset;
    continue;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    volatile Type dividend = 1;
    volatile Type divisor = 2;
    volatile Type quotient = dividend / divisor;
    (void)quotient;
    // 1/2 has an exact finite binary representation in every rounding mode.
    const bool exact = fpu_check_inexact() == 0
      && (fetestexcept(FE_INEXACT) & FE_INEXACT) == 0;
    dividend = 2;
    divisor = 3;
    quotient = dividend / divisor;
    // 2/3 has a nonterminating binary expansion, so every finite result
    // differs from the exact rational, independently of rounding direction.
    const bool inexact = fpu_check_inexact() == 1
      && (fetestexcept(FE_INEXACT) & FE_INEXACT) != 0;
    const bool raised = feraiseexcept(FE_DIVBYZERO) == 0;
    fpu_reset_inexact();
    const bool reset = fpu_check_inexact() == 0
      && (fetestexcept(FE_INEXACT) & FE_INEXACT) == 0
      && (fetestexcept(FE_DIVBYZERO) & FE_DIVBYZERO) != 0
      && static_cast<int>(fpu_get_rounding_direction()) == mode;
    correct = correct && cleared && exact && inexact && raised && reset;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  }
  return guard.restore() && correct;
}

#endif // defined(FE_DIVBYZERO)

#if defined(PPL_FPU_SPARC_INLINES_HH)

bool
sparc_inexact_status_is_independent_of_the_trap_enable() {
  Exception_Guard guard;
  if (!guard.valid())
    return false;
  fpsetmask(0);
  fpsetsticky(0);
  // This tests the distinction between exception enables and accumulated
  // status. Do not perform any floating arithmetic or formatting while
  // the inexact trap is enabled. Disable it explicitly before reporting.
  fpsetmask(FP_X_IMP);
  const fp_except enabled = fpgetmask();
  const int status = fpu_check_inexact();
  fpu_reset_inexact();
  const fp_except preserved = fpgetmask();
  const fp_except sticky = fpgetsticky();
  fpsetmask(0);
  const bool correct = (enabled & FP_X_IMP) != 0 && status == 0
    && preserved == enabled && (sticky & FP_X_IMP) == 0;
  return guard.restore() && correct;
}

#endif // defined(PPL_FPU_SPARC_INLINES_HH)

#endif // defined(PPL_TEST_FENV_INEXACT)

#if defined(PPL_FPU_IA32_INLINES_HH)
/*! @verifies PPL-SPEC-001638 */
bool selected_x87_status_bits_are_cleared() {
  ia32_fenv_t original;
  __asm__ __volatile__("fnstenv %0" : "=m" (original));
  __asm__ __volatile__("fldenv %0" : : "m" (original) : "memory");
  fpu_set_control(PPL_FPU_CONTROL_DEFAULT);
  ia32_fenv_t seeded;
  __asm__ __volatile__("fnstenv %0" : "=m" (seeded));
  seeded.status_word = FPU_INEXACT | FPU_DIVBYZERO;
  __asm__ __volatile__("fldenv %0" : : "m" (seeded) : "memory");
  const int before = fpu_get_status();
  fpu_clear_status(FPU_INEXACT);
  const int after = fpu_get_status();
  const bool correct = (before & (FPU_INEXACT | FPU_DIVBYZERO))
      == (FPU_INEXACT | FPU_DIVBYZERO)
    && (after & FPU_INEXACT) == 0 && (after & FPU_DIVBYZERO) != 0
    && fpu_get_control() == PPL_FPU_CONTROL_DEFAULT;
  fpu_clear_exceptions();
  const bool cleared = (fpu_get_status() & FPU_ALL_EXCEPT) == 0;
  __asm__ __volatile__("fldenv %0" : : "m" (original) : "memory");
  return correct && cleared;
}
#endif

} // namespace

/*!
  \brief Run the fpu1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001638
*/
int
main() {
  // Observe startup flags before a backend can change the control word.
  const bool gradual = check_supported_gradual_underflow();
  fpu_initialize_control_functions();
  const bool set_get = set_and_get_every_supported_rounding_direction();
  const bool arithmetic
    = supported_native_divisions_respect_both_rounding_directions();
  const bool save_restore = saved_rounding_control_restores_the_default_upward_direction();
  bool nested = true;
  bool inexact = true;
  bool reset = true;
  bool masks = true;
  bool sse_status = true;
  bool sigill_action = true;
  bool x87_status = true;
#if defined(PPL_FPU_IA32_INLINES_HH)
  x87_status = selected_x87_status_bits_are_cleared();
#endif
#if defined(PPL_FPU_IA32_INLINES_HH) && defined(PPL_FPMATH_MAY_USE_SSE)
  sse_status = sse_rounding_restore_preserves_every_arithmetic_status_combination();
#if PPL_HAVE_DECL_SIGACTION
  sigill_action = sse_detection_preserves_the_sigill_action();
#endif
#endif // defined(PPL_FPU_IA32_INLINES_HH) && defined(PPL_FPMATH_MAY_USE_SSE)
#if defined(PPL_FPU_C99_INLINES_HH) || defined(PPL_FPU_SPARC_INLINES_HH)
  nested = nested_rounding_changes_restore_both_saved_directions();
#endif // defined(PPL_FPU_C99_INLINES_HH) || defined(PPL_FPU_SPARC_INLINES_HH)
#if defined(PPL_TEST_FENV_INEXACT)
  inexact = rounding_save_restore_preserves_the_inexact_status_flag();
#ifdef FE_DIVBYZERO
  reset = reset_inexact_preserves_other_exceptions_and_rounding();
#endif // defined(FE_DIVBYZERO)
#if defined(PPL_FPU_SPARC_INLINES_HH)
  masks = sparc_inexact_status_is_independent_of_the_trap_enable();
#endif // defined(PPL_FPU_SPARC_INLINES_HH)
#endif // defined(PPL_TEST_FENV_INEXACT)
  if (gradual && set_get && arithmetic && save_restore && nested && inexact && reset && masks
      && sse_status && sigill_action && x87_status)
    return 0;
  std::cerr << "FPU tests: gradual=" << gradual << ", set/get=" << set_get
            << ", directed arithmetic=" << arithmetic
            << ", save/restore=" << save_restore
            << ", nested=" << nested << ", inexact=" << inexact
            << ", reset=" << reset << ", masks=" << masks
            << ", SSE status=" << sse_status
            << ", SIGILL action=" << sigill_action
            << ", x87 status=" << x87_status << std::endl;
  return 1;
}

#else // !PPL_CAN_CONTROL_FPU

int
main() {
  return check_supported_gradual_underflow() ? 0 : 1;
}

#endif // !PPL_CAN_CONTROL_FPU
