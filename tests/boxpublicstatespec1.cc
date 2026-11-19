/* Box invariant diagnostics and explicit empty assignment.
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
#include "Box_defs.hh"
#include "Rational_Interval.hh"
#include "Rational_Box.hh"
#include "Integer_Interval.hh"
#include "Init_defs.hh"
#include <array>
#include <iostream>
#include <sstream>
#include <stdexcept>
#if defined(PPL_HAVE_FENV_H)
#include <cfenv>
#endif

namespace Parma_Polyhedra_Library {

// Existing narrow friendship provides safely owned diagnostic fixtures.
/*!
  @verifies PPL-SPEC-001220
*/
struct Box_Status_Test_Access {
  /*!
    @verifies PPL-SPEC-001220
  */
  template <typename I>
  static unsigned
  flags(const Box<I>& value) {
    return value.status.flags;
  }

  /*!
    @verifies PPL-SPEC-001220
  */
  template <typename I>
  static I&
  factor(Box<I>& value, dimension_type i) {
    return value.seq[i];
  }

  /*!
    @verifies PPL-SPEC-001220
  */
  template <typename I>
  static const void*
  data(const Box<I>& value) {
    return value.seq.data();
  }

  /*! \brief
    Observe the underlying box sequence capacity.

    \tparam I
    Interval type stored by the box.

    \return
    The reserved sequence capacity, rather than the number of dimensions.

    \param value
    Box whose reserved sequence storage is inspected.

    @verifies PPL-SPEC-001220
  */
  template <typename I>
  static std::size_t
  capacity(const Box<I>& value) {
    return value.seq.capacity();
  }
};
} // namespace Parma_Polyhedra_Library

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  \brief Observe box public-state callbacks without changing their interval
    values.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-001220
*/
struct Diagnostic_Interval : Rational_Interval {
  using Base = Rational_Interval;
  using Base::Base;
  using Base::assign;
  bool valid = true;
  inline static bool refuse_callbacks = false;
  inline static unsigned callbacks = 0;

  /*!
    \brief Observe box public-state callbacks without changing their interval
      values.
    @verifies PPL-SPEC-000957
    @verifies PPL-SPEC-000958
    @verifies PPL-SPEC-000959
    @verifies PPL-SPEC-001220
  */
  static void
  observe() {
    ++callbacks;
    if (refuse_callbacks) {
      throw std::logic_error("unexpected interval callback");
    }
  }

  /*!
    \brief Observe box public-state callbacks without changing their interval
      values.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-000957
    @verifies PPL-SPEC-000958
    @verifies PPL-SPEC-000959
    @verifies PPL-SPEC-001220
  */
  bool
  OK() const {
    observe();
    return valid && Base::OK();
  }

  /*!
    \brief Observe box public-state callbacks without changing their interval
      values.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-000957
    @verifies PPL-SPEC-000958
    @verifies PPL-SPEC-000959
    @verifies PPL-SPEC-001220
  */
  bool
  is_empty() const {
    observe();
    return Base::is_empty();
  }

  /*!
    \brief Observe box public-state callbacks without changing their interval
      values.
    \param kind Selected finite or special value class.
    \return Arithmetic or interval result flags produced by the selected
      operation.
    @verifies PPL-SPEC-000957
    @verifies PPL-SPEC-000958
    @verifies PPL-SPEC-000959
    @verifies PPL-SPEC-001220
  */
  I_Result
  assign(Degenerate_Element kind) {
    observe();
    return Base::assign(kind);
  }
};

/*!
  \brief Observe box public-state callbacks without changing their interval
    values.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-001220
*/
struct Callback_Guard {
  /*!
    \brief Observe box public-state callbacks without changing their interval
      values.
    @verifies PPL-SPEC-000957
    @verifies PPL-SPEC-000958
    @verifies PPL-SPEC-000959
    @verifies PPL-SPEC-001220
  */
  Callback_Guard() {
    Diagnostic_Interval::refuse_callbacks = true;
  }

  /*!
    \brief Observe box public-state callbacks without changing their interval
      values.
    @verifies PPL-SPEC-000957
    @verifies PPL-SPEC-000958
    @verifies PPL-SPEC-000959
    @verifies PPL-SPEC-001220
  */
  ~Callback_Guard() {
    Diagnostic_Interval::refuse_callbacks = false;
  }
};

/*!
  @verifies PPL-SPEC-001220
*/
struct Diagnostic_Guard {
  std::ostringstream output;
  std::streambuf* previous;

  /*!
    @verifies PPL-SPEC-001220
  */
  Diagnostic_Guard() : previous(std::cerr.rdbuf(output.rdbuf())) {
  }

  /*! \brief
    Restore the standard-error stream buffer saved before diagnostic
    capture.

    @verifies PPL-SPEC-001220
  */
  ~Diagnostic_Guard() {
    std::cerr.rdbuf(previous);
  }
};

/*!
  @verifies PPL-SPEC-001220
  @verifies PPL-SPEC-001221
*/
template <typename I>
bool
ordinary_states() {
  for (dimension_type n :
       {dimension_type(0), dimension_type(1), dimension_type(3)}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      Box<I> value(n, kind);
      if (n != 0 && kind == UNIVERSE) {
        value.set_interval(Variable(n - 1), I(2));
      }
      const Box<I> independent(value);
      const unsigned flags = Box_Status_Test_Access::flags(value);
      const void* const data = Box_Status_Test_Access::data(value);
      const std::size_t capacity = Box_Status_Test_Access::capacity(value);
      if (!value.OK() || Box_Status_Test_Access::flags(value) != flags ||
          Box_Status_Test_Access::data(value) != data ||
          Box_Status_Test_Access::capacity(value) != capacity ||
          value != independent) {
        return false;
      }
      const Box<I> before(value);
      value.set_empty();
      value.set_empty();
      if (!value.OK() || !value.is_empty() || value.space_dimension() != n ||
          value != Box<I>(n, EMPTY) || independent != before ||
          Box_Status_Test_Access::data(value) != data ||
          Box_Status_Test_Access::capacity(value) != capacity) {
        return false;
      }
      for (dimension_type i = 0; i < n; ++i) {
        if (!value.get_interval(Variable(i)).is_empty()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001220 Checks valid zero-dimensional and
   positive-dimensional products with stable caches, ownership and copies.
    @verifies PPL-SPEC-001221 Checks explicit empty assignment, ambient
   dimension, empty-aware access, retained storage and repeated calls.
*/
bool
ordinary_box_states_and_empty_assignment() {
  return ordinary_states<Rational_Interval>() &&
         ordinary_states<Integer_Interval>() &&
         ordinary_states<Interval<int, Integer_Interval_Info>>();
}

/*! @verifies PPL-SPEC-001220 Checks rejection of a current nonempty claim
 * when a safely owned factor is empty, with the receiver unchanged.
 */
bool
contradictory_nonempty_cache_is_diagnosed() {
  Rational_Box value(2, UNIVERSE);
  Box_Status_Test_Access::factor(value, 1).assign(EMPTY);
  const unsigned flags = Box_Status_Test_Access::flags(value);
  const void* const data = Box_Status_Test_Access::data(value);
  const Diagnostic_Guard diagnostics;
  const bool result = value.OK();
  const bool preserved = Box_Status_Test_Access::flags(value) == flags &&
                         Box_Status_Test_Access::data(value) == data &&
                         Box_Status_Test_Access::factor(value, 1).is_empty();
  value.set_empty();
  return !result && preserved && value.OK();
}

/*! @verifies PPL-SPEC-001220 Checks active-factor invariant rejection,
   inactive-factor admission and interval callback exceptions.
    @verifies PPL-SPEC-001221 Checks that explicit empty assignment neither
   invokes factor callbacks nor replaces their storage.
*/
bool
active_and_inactive_factor_diagnostics() {
  Box<Diagnostic_Interval> value(2, UNIVERSE);
  auto& factor = Box_Status_Test_Access::factor(value, 0);
  factor.valid = false;
  const unsigned flags = Box_Status_Test_Access::flags(value);
  if (value.OK() || Box_Status_Test_Access::flags(value) != flags) {
    return false;
  }
  bool propagated = false;
  try {
    const Callback_Guard guard;
    value.OK();
  } catch (const std::logic_error&) {
    propagated = true;
  }
  if (!propagated || Box_Status_Test_Access::flags(value) != flags) {
    return false;
  }
  const void* const data = Box_Status_Test_Access::data(value);
  const unsigned callbacks = Diagnostic_Interval::callbacks;
  {
    const Callback_Guard guard;
    value.set_empty();
    value.set_empty();
    if (!value.OK()) {
      return false;
    }
  }
  return Diagnostic_Interval::callbacks == callbacks && !factor.valid &&
         data == Box_Status_Test_Access::data(value) && value.is_empty();
}

/*! @verifies PPL-SPEC-001221 Checks explicit empty assignment preserves the
 * caller's hardware rounding mode.
 */
bool
empty_assignment_preserves_rounding() {
#if PPL_CAN_CONTROL_FPU && defined(PPL_HAVE_FENV_H)
  const int entry = std::fegetround();

  struct Restore {
    int mode;

    ~Restore() {
      std::fesetround(mode);
    }
  } restore{entry};

  // Valid rounding constants can be negative, as on SPARC GNU/Linux.
  if (entry != FE_TONEAREST && entry != FE_DOWNWARD && entry != FE_UPWARD &&
      entry != FE_TOWARDZERO) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    Rational_Box value(2, UNIVERSE);
    value.set_empty();
    if (std::fegetround() != mode || !value.is_empty()) {
      return false;
    }
  }
#endif
  return true;
}
} // namespace

/*!
  \brief Run the boxpublicstatespec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000959
  @verifies PPL-SPEC-001220
*/
int
main() {
  const Init initialized;
  const bool result = ordinary_box_states_and_empty_assignment() &&
                      contradictory_nonempty_cache_is_diagnosed() &&
                      active_and_inactive_factor_diagnostics() &&
                      empty_assignment_preserves_rounding();
  if (!result) {
    std::cerr << "Box state contracts failed.\n";
  }
  return result ? 0 : 1;
}
