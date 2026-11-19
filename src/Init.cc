/* Init class implementation (non-inline functions and static variables).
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

#include "ppl-config.h"
#include "Init_defs.hh"
#include "Init_internal.hh"
#include "Variable_defs.hh"
#include "fpu_defs.hh"
#include "Rounding_Dir_defs.hh"
#include "checked_defs.hh"
#include "Coefficient_defs.hh"
#include "Linear_Expression_defs.hh"
#include "Constraint_defs.hh"
#include "Generator_defs.hh"
#include "Congruence_defs.hh"
#include "Grid_Generator_defs.hh"
#include "Constraint_System_defs.hh"
#include "Generator_System_defs.hh"
#include "Congruence_System_defs.hh"
#include "Grid_Generator_System_defs.hh"
#include "Polyhedron_defs.hh"
#include "Watchdog_defs.hh"
#include <stdexcept>

namespace PPL = Parma_Polyhedra_Library;

namespace {

// Releases a completed initialization stage unless its lifetime is committed.
/*!
  \brief Owns or protects the successful acquisition and rollback stages of
    process/thread numerical initialization.
  @satisfies PPL-SPEC-000031
  @satisfies PPL-SPEC-000033
*/
class Initialization_Stage {
public:
  /*!
      @satisfies PPL-SPEC-000031
  */
  Initialization_Stage(void (*initialize)(), void (*finalize)())
    : finalizer(finalize) {
    initialize();
  }

  /*!
      @satisfies PPL-SPEC-000031
  */
  ~Initialization_Stage() {
    if (finalizer != nullptr) {
      finalizer();
    }
  }

  /*!
      @satisfies PPL-SPEC-000031
  */
  void release() {
    finalizer = nullptr;
  }

  /*!
    \brief Owns or protects the successful acquisition and rollback stages of
      process/thread numerical initialization.
    @satisfies PPL-SPEC-000031
    @satisfies PPL-SPEC-000033
  */
  Initialization_Stage(const Initialization_Stage&) = delete;
  /*!
    \brief Owns or protects the successful acquisition and rollback stages of
      process/thread numerical initialization.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000031
    @satisfies PPL-SPEC-000033
  */
  Initialization_Stage& operator=(const Initialization_Stage&) = delete;

private:
  void (*finalizer)();
};

} // namespace

constinit PPL::Init::counter_type PPL::Init::count;

PPL_TLS constinit PPL::fpu_rounding_direction_type
PPL::Thread_Init::old_rounding_direction;

#if PPL_CAN_CONTROL_FPU \
  && defined(PPL_ARM_CAN_CONTROL_FPU) && PPL_ARM_CAN_CONTROL_FPU

namespace {

#if PPL_SUPPORTED_FLOAT
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
const float nf1 = -3.0F;
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
const float pf1 = 3.0F;
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
const volatile float f2 = 5.0F;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
const double nd1 = -7.0;
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
const double pd1 = 7.0;
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
const volatile double d2 = 11.0;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
const long double nl1 = -13.0L;
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
const long double pl1 = 13.0L;
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
const volatile long double l2 = 17.0L;
#endif // PPL_SUPPORTED_LONG_DOUBLE

#if PPL_SUPPORTED_FLOAT
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
PPL_TLS float nf[2];
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
PPL_TLS float pf[2];
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
PPL_TLS double nd[2];
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
PPL_TLS double pd[2];
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
PPL_TLS long double nl[2];
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
PPL_TLS long double pl[2];
#endif // PPL_SUPPORTED_LONG_DOUBLE

/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
int
ppl_check_function() {
  int r = 0;
#if PPL_SUPPORTED_FLOAT
  if (nf[0] == nf[1] || pf[0] == pf[1] || -nf[0] != pf[1] || -nf[1] != pf[0]) {
    r |= 1;
  }
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if (nd[0] == nd[1] || pd[0] == pd[1] || -nd[0] != pd[1] || -nd[1] != pd[0]) {
    r |= 2;
  }
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if (nl[0] == nl[1] || pl[0] == pl[1] || -nl[0] != pl[1] || -nl[1] != pl[0]) {
    r |= 4;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return r;
}

/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
int
ppl_setround_function(int rounding_mode) {
  return fesetround(rounding_mode);
}

} // namespace

namespace Parma_Polyhedra_Library {

namespace Implementation {

/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
PPL_TLS constinit int (* volatile ppl_check_function_p)() = ppl_check_function;
/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
PPL_TLS constinit int (* volatile ppl_setround_function_p)(int) = ppl_setround_function;

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

namespace {

/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033
   @satisfies PPL-SPEC-001638 */
int
ppl_test_rounding() {
  if ((*PPL::Implementation::ppl_setround_function_p)(FE_DOWNWARD) != 0) {
    return 255;
  }

#if PPL_SUPPORTED_FLOAT
  nf[0] = nf1 / f2;
  pf[0] = pf1 / f2;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  nd[0] = nd1 / d2;
  pd[0] = pd1 / d2;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  nl[0] = nl1 / l2;
  pl[0] = pl1 / l2;
#endif // PPL_SUPPORTED_LONG_DOUBLE

  if ((*PPL::Implementation::ppl_setround_function_p)(FE_UPWARD) != 0) {
    return 255;
  }

#if PPL_SUPPORTED_FLOAT
  nf[1] = nf1 / f2;
  pf[1] = pf1 / f2;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  nd[1] = nd1 / d2;
  pd[1] = pd1 / d2;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  nl[1] = nl1 / l2;
  pl[1] = pl1 / l2;
#endif // PPL_SUPPORTED_LONG_DOUBLE

  return (*PPL::Implementation::ppl_check_function_p)();
}

} // namespace

#endif // PPL_CAN_CONTROL_FPU
       // && defined(PPL_ARM_CAN_CONTROL_FPU) && PPL_ARM_CAN_CONTROL_FPU


namespace Parma_Polyhedra_Library {

namespace Implementation {

namespace {

/*!
  \brief Owns or protects the successful acquisition and rollback stages of
    process/thread numerical initialization.
  @satisfies PPL-SPEC-000031
  @satisfies PPL-SPEC-000033
*/
static constinit Parma_Polyhedra_Library::Init*
Parma_Polyhedra_Library_initializer_p;

/*!
  \brief Owns or protects the successful acquisition and rollback stages of
    process/thread numerical initialization.
  @satisfies PPL-SPEC-000031
  @satisfies PPL-SPEC-000033
*/
static PPL_TLS constinit Parma_Polyhedra_Library::Thread_Init*
Parma_Polyhedra_Library_thread_initializer_p;

} // namespace

/*!
    @satisfies PPL-SPEC-000032
*/
void
initialize_aux() {
  if (Parma_Polyhedra_Library_initializer_p == nullptr) {
    Parma_Polyhedra_Library_initializer_p = new Init();
  }
}

/*!
    @satisfies PPL-SPEC-000032
*/
void
finalize_aux() {
  PPL_ASSERT(Parma_Polyhedra_Library_initializer_p != nullptr);
  delete Parma_Polyhedra_Library_initializer_p;
  Parma_Polyhedra_Library_initializer_p = nullptr;
}

/*!
    @satisfies PPL-SPEC-000033
*/
void
thread_initialize_aux() {
  if (Parma_Polyhedra_Library_thread_initializer_p == nullptr) {
    Parma_Polyhedra_Library_thread_initializer_p = new Thread_Init();
  }
}

/*!
    @satisfies PPL-SPEC-000033
*/
void
thread_finalize_aux() {
  PPL_ASSERT(Parma_Polyhedra_Library_thread_initializer_p != nullptr);
  delete Parma_Polyhedra_Library_thread_initializer_p;
  Parma_Polyhedra_Library_thread_initializer_p = nullptr;
}

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

PPL::Init::Init() {
  // Only when the first Init object is constructed...
  if (count++ == 0) {
    try {
      // ... the GMP memory allocation functions are set, ...
      ppl_set_GMP_memory_allocation_functions();

#if PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK
      // First-owner initialization is serialized by the caller.
      // ... the Watchdog subsystem is initialized, ...
      Initialization_Stage watchdog(
        Watchdog::Watchdog::initialize,
        Implementation::rollback_watchdog_initialization);
#endif // PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK

      // Perform thread-specific initialization.
      Implementation::thread_initialize_aux();

#if PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK
      watchdog.release();
#endif // PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK
    }
    catch (...) {
      --count;
      throw;
    }
  }
}

PPL::Init::~Init() {
  // Only when the last Init object is destroyed...
  if (--count == 0) {
    // Perform thread-specific finalization.
    Implementation::thread_finalize_aux();

#if PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK
    // Last-owner finalization follows completion of all other threads' PPL use.
    // ... the Watchdog subsystem is finalized, ...
    Watchdog::Watchdog::finalize();
#endif // PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK

  }
}

PPL::Thread_Init::Thread_Init() {
  Variable::output_function_type* const previous_output_function
    = Variable::get_output_function();
  const unsigned previous_precision = irrational_precision();

#if PPL_CAN_CONTROL_FPU
  const fpu_rounding_direction_type previous_saved_rounding_direction
    = old_rounding_direction;
  const fpu_rounding_direction_type previous_rounding_direction
    = fpu_get_rounding_direction();
  bool rounding_control_started = false;
#endif // PPL_CAN_CONTROL_FPU

  try {
    Variable::set_output_function(&Variable::default_output_function);

    // Completed stages unwind in reverse dependency order on failure.
    Initialization_Stage coefficients(Coefficient_constants_initialize,
                                      Coefficient_constants_finalize);
    Initialization_Stage expression(Linear_Expression::initialize,
                                    Linear_Expression::finalize);
    Initialization_Stage constraint(Constraint::initialize,
                                    Constraint::finalize);
    Initialization_Stage generator(Generator::initialize,
                                   Generator::finalize);
    Initialization_Stage congruence(Congruence::initialize,
                                    Congruence::finalize);
    Initialization_Stage grid_generator(Grid_Generator::initialize,
                                        Grid_Generator::finalize);
    Initialization_Stage constraint_system(Constraint_System::initialize,
                                           Constraint_System::finalize);
    Initialization_Stage generator_system(Generator_System::initialize,
                                          Generator_System::finalize);
    Initialization_Stage congruence_system(Congruence_System::initialize,
                                           Congruence_System::finalize);
    Initialization_Stage grid_generator_system(Grid_Generator_System::initialize,
                                               Grid_Generator_System::finalize);
    Initialization_Stage polyhedron(Polyhedron::initialize,
                                    Polyhedron::finalize);

#if PPL_CAN_CONTROL_FPU
    rounding_control_started = true;
    fpu_initialize_control_functions();
    old_rounding_direction = previous_rounding_direction;
    fpu_set_rounding_direction(round_fpu_dir(ROUND_DIRECT));

#if defined(PPL_ARM_CAN_CONTROL_FPU) && PPL_ARM_CAN_CONTROL_FPU
    if (ppl_test_rounding() != 0) {
      throw std::logic_error("PPL configuration error:"
                             " PPL_ARM_CAN_CONTROL_FPU evaluates to true,"
                             " but rounding does not work.");
    }
#endif // defined(PPL_ARM_CAN_CONTROL_FPU) && PPL_ARM_CAN_CONTROL_FPU

#endif // PPL_CAN_CONTROL_FPU

    // The default exceeds the most precise IEC 559 mantissa (112 bits).
    set_irrational_precision(DEFAULT_IRRATIONAL_PRECISION);

    polyhedron.release();
    grid_generator_system.release();
    congruence_system.release();
    generator_system.release();
    constraint_system.release();
    grid_generator.release();
    congruence.release();
    generator.release();
    constraint.release();
    expression.release();
    coefficients.release();
  }
  catch (...) {
#if PPL_CAN_CONTROL_FPU
    if (rounding_control_started) {
      fpu_set_rounding_direction(previous_rounding_direction);
    }
    old_rounding_direction = previous_saved_rounding_direction;
#endif // PPL_CAN_CONTROL_FPU
    set_irrational_precision(previous_precision);
    Variable::set_output_function(previous_output_function);
    throw;
  }
}

PPL::Thread_Init::~Thread_Init() {
#if PPL_CAN_CONTROL_FPU
  // ... the FPU rounding direction is restored, ...
  fpu_set_rounding_direction(old_rounding_direction);
#endif

  // ... the Polyhedron, Grid_Generator_System, Congruence_System,
  // Generator_System, Constraint_System, Grid_Generator,
  // Congruence, Generator and Constraint classes are finalized
  // IN THAT ORDER, ...
  Polyhedron::finalize();
  Grid_Generator_System::finalize();
  Congruence_System::finalize();
  Generator_System::finalize();
  Constraint_System::finalize();
  Grid_Generator::finalize();
  Congruence::finalize();
  Generator::finalize();
  Constraint::finalize();
  // ... the Linear_Expression class is finalized, ...
  Linear_Expression::finalize();
  // ... and the Coefficient constants are finalized.
  Coefficient_constants_finalize();
}
