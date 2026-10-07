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
site: http://bugseng.com/products/ppl/ . */

#include "ppl-config.h"
#include "fpu_gradual_underflow.hh"
#include "fpu_defs.hh"
#include <iostream>

#if PPL_CAN_CONTROL_FPU

using namespace Parma_Polyhedra_Library;

namespace {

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

class Rounding_Guard {
public:
  Rounding_Guard()
    : original(fpu_get_rounding_direction()) {
  }

  ~Rounding_Guard() {
    fpu_set_rounding_direction(original);
  }

private:
  fpu_rounding_direction_type original;
};

bool
test01() {
  Rounding_Guard guard;
  for (const int mode : rounding_modes) {
    fpu_set_rounding_direction(static_cast<fpu_rounding_direction_type>(mode));
    if (static_cast<int>(fpu_get_rounding_direction()) != mode)
      return false;
  }
  return true;
}

bool
test02() {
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

#if defined(PPL_fpu_c99_inlines_hh) || defined(PPL_fpu_sparc_inlines_hh)

bool
test03() {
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

#endif

#if defined(PPL_fpu_c99_inlines_hh) && PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG

bool
test04() {
  fenv_t original;
  if (fegetenv(&original) != 0)
    return false;
  const bool raised = feclearexcept(FE_ALL_EXCEPT) == 0
    && feraiseexcept(FE_INEXACT) == 0;
  fpu_set_rounding_direction(
    static_cast<fpu_rounding_direction_type>(PPL_FPU_UPWARD));
  const fpu_rounding_control_word_type saved
    = fpu_save_rounding_direction(
        static_cast<fpu_rounding_direction_type>(PPL_FPU_DOWNWARD));
  fpu_restore_rounding_direction(saved);
  const bool preserved = fpu_check_inexact() == 1;
  const bool restored = fesetenv(&original) == 0;
  return raised && preserved && restored;
}

#endif

} // namespace

int
main() {
  // Observe startup flags before a backend can change the control word.
  const bool gradual = check_supported_gradual_underflow();
  fpu_initialize_control_functions();
  const bool set_get = test01();
  const bool save_restore = test02();
  bool nested = true;
  bool inexact = true;
#if defined(PPL_fpu_c99_inlines_hh) || defined(PPL_fpu_sparc_inlines_hh)
  nested = test03();
#endif
#if defined(PPL_fpu_c99_inlines_hh) && PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
  inexact = test04();
#endif
  if (gradual && set_get && save_restore && nested && inexact)
    return 0;
  std::cerr << "FPU tests: gradual=" << gradual << ", set/get=" << set_get
            << ", save/restore=" << save_restore
            << ", nested=" << nested << ", inexact=" << inexact << std::endl;
  return 1;
}

#else // !PPL_CAN_CONTROL_FPU

int
main() {
  return check_supported_gradual_underflow() ? 0 : 1;
}

#endif // !PPL_CAN_CONTROL_FPU
