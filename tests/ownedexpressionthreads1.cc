/* Thread ownership of floating-expression error state.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl-config.h"
#include "Init_defs.hh"
#include "Linear_Form_templates.hh"
#include "Constant_Floating_Point_Expression_defs.hh"
#include "Cast_Floating_Point_Expression_defs.hh"
#include "Cast_Floating_Point_Expression_templates.hh"
#include "Box_defs.hh"
#include "Box_templates.hh"
#include <iostream>
#include <thread>
using namespace Parma_Polyhedra_Library;

namespace {

#if defined(PPL_THREAD_SAFE) &&                                              \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
#if PPL_SUPPORTED_DOUBLE
/*! @verifies PPL-SPEC-001012
    @verifies PPL-SPEC-001013 */
using Number = double;
#elif PPL_SUPPORTED_FLOAT
using Number = float;
#else
using Number = long double;
#endif
/*! @verifies PPL-SPEC-001012
    @verifies PPL-SPEC-001013 */
struct Policy : public Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

/*! @verifies PPL-SPEC-001012
    @verifies PPL-SPEC-001013 */
using I = Interval<Number, Interval_Info_Bitset<unsigned int, Policy>>;
/*! @verifies PPL-SPEC-001012
    @verifies PPL-SPEC-001013 */
using Base = Floating_Point_Expression<I, float_ieee754_single>;

/*! @verifies PPL-SPEC-001012 Checks per-thread descriptor ownership, a sound
   worker override and fresh later-worker initialization.
    @verifies PPL-SPEC-001013 Checks independent stable cached error objects
   for overlapping thread lifetimes. */
bool
independent_thread_errors() {
  const I original = Base::absolute_error;
  const I cached = compute_absolute_error<I>(IEEE754_SINGLE);
  const I* const main_descriptor = &Base::absolute_error;
  const I* const main_cache = &compute_absolute_error<I>(IEEE754_SINGLE);
  bool result = true;
  for (unsigned repetition = 0; repetition < 2; ++repetition) {
    bool worker_ok = false;
    std::thread worker([&]() {
      Thread_Init lifetime;
      const I* const descriptor = &Base::absolute_error;
      const I* const cache = &compute_absolute_error<I>(IEEE754_SINGLE);
      if (descriptor == main_descriptor || cache == main_cache ||
          *descriptor != original || *cache != cached) {
        return;
      }
      Base::absolute_error.join_assign(-9);
      Base::absolute_error.join_assign(9);
      Box<I> intervals(0);
      const Base::FP_Linear_Form_Abstract_Store symbols;
      Base::FP_Linear_Form out;
      Cast_Floating_Point_Expression<I, float_ieee754_single> cast(
        new Constant_Floating_Point_Expression<I, float_ieee754_single>(0,
                                                                        0));
      worker_ok = cast.linearize(intervals, symbols, out) &&
                  out.inhomogeneous_term() == Base::absolute_error &&
                  Base::absolute_error != original && *cache == cached &&
                  cache == &compute_absolute_error<I>(IEEE754_SINGLE);
    });
    worker.join();
    result = worker_ok && Base::absolute_error == original &&
             *main_cache == cached && result;
  }
  return result;
}

/*! @verifies PPL-SPEC-001012
    @verifies PPL-SPEC-001013 */
struct Thread_Custom_Ternary {
  static constexpr unsigned BASE = 3, MANTISSA_BITS = 1;
  static constexpr int EXPONENT_BIAS = 1;
};

/*! @verifies PPL-SPEC-001012 */
bool
custom_radix_thread_first_use() {
  using Decimal = Floating_Point_Expression<I, Thread_Custom_Ternary>;
  const auto encloses = [](const I& value) {
    if (value.is_empty() || !value.is_bounded()) {
      return false;
    }
    mpq_class lower, upper;
    assign_r(lower, value.lower(), ROUND_NOT_NEEDED);
    assign_r(upper, value.upper(), ROUND_NOT_NEEDED);
    return lower <= mpq_class(-1, 3) && upper >= mpq_class(1, 3);
  };
  const I original(Decimal::absolute_error);
  const I* const main_address = &Decimal::absolute_error;
  if (!encloses(original)) {
    return false;
  }
  for (unsigned repetition = 0; repetition != 2; ++repetition) {
    bool worker_ok = false;
    std::thread worker([&]() {
      Thread_Init lifetime;
      I& first = Decimal::absolute_error;
      if (&first == main_address || !encloses(first)) {
        return;
      }
      first.join_assign(Number(9));
      worker_ok = &Decimal::absolute_error == &first && first != original;
    });
    worker.join();
    if (!worker_ok || Decimal::absolute_error != original) {
      return false;
    }
  }
  return true;
}

#endif
} // namespace

/*!
  @satisfies PPL-SPEC-001726
*/
int
main() {
#if defined(PPL_THREAD_SAFE) &&                                              \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
  Init lifetime;
  const bool result =
    independent_thread_errors() && custom_radix_thread_first_use();
  if (!result) {
    std::cerr << "Independent floating-error thread state failed.\n";
  }
  return result ? 0 : 1;
#else
  return 77;
#endif
}
