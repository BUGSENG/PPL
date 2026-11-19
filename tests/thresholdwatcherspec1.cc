/* Generic threshold-watcher notification contracts.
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
#include "Threshold_Watcher_defs.hh"
#include "throw_on_allocation.hh"
#include <array>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <optional>
namespace PPL = Parma_Polyhedra_Library;

namespace {

/*!
  \brief Identified failure injected by watcher construction or notification.
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000860
*/
struct Failure {
  unsigned identity;
};

/*!
  \brief Controlled threshold value for watcher admission and construction
    checks.
  \tparam Id Identity distinguishing otherwise independent test instances.
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000860
*/
template <unsigned Id>
struct Threshold {
  static inline bool fail_default = false;
  long value;

  /*!
    \brief Controlled threshold value for watcher admission and construction
      checks.
    @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000854
    @verifies PPL-SPEC-000860
  */
  Threshold() : value(0) {
    if (fail_default) {
      throw Failure{101};
    }
  }

  /*!
    \brief Controlled threshold value for watcher admission and construction
      checks.
    \param n Literal value or size used to construct this test input.
    @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000854
    @verifies PPL-SPEC-000860
  */
  explicit Threshold(long n) noexcept : value(n) {
  }

  /*!
    \brief Controlled threshold value for watcher admission and construction
      checks.
    @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000854
    @verifies PPL-SPEC-000860
  */
  Threshold(const Threshold&) noexcept = default;
  /*!
    \brief Controlled threshold value for watcher admission and construction
      checks.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000854
    @verifies PPL-SPEC-000860
  */
  Threshold&
  operator=(const Threshold&) noexcept = default;
  /*!
    \brief Controlled threshold value for watcher admission and construction
      checks.
    @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000854
    @verifies PPL-SPEC-000860
  */
  ~Threshold() noexcept = default;
};

/*!
  \brief Distinct delta input for the watcher conversion protocol.
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000854
*/
struct Delta {
  long value;

  /*!
    \brief Distinct delta input for the watcher conversion protocol.
    \param n Literal value or size used to construct this test input.
    @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000854
  */
  explicit Delta(long n) noexcept : value(n) {
  }
};

/*!
  \brief Instrumented trait protocol for deterministic threshold-watcher
    checks.
  \tparam Id Identity distinguishing otherwise independent test instances.
  \tparam Value Whether the current-value provider returns a copy rather than
    a reference.
  @verifies PPL-SPEC-000851
*/
template <unsigned Id, bool Value = false>
struct Traits {
  using Threshold = ::Threshold<Id>;
  using Delta = ::Delta;
  static inline Threshold current{0};
  static inline bool fail_conversion = false, fail_get = false;
  static inline unsigned gets = 0, conversions = 0;
  static inline void (*check_function)() = nullptr;

  /*!
    \brief Count current-value requests and inject the selected provider
      failure.
    \return Reference value produced by this independent control.
    @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000854
    @verifies PPL-SPEC-000860
  */
  static decltype(auto)
  get() {
    ++gets;
    if (fail_get) {
      throw Failure{103};
    }
    if constexpr (Value) {
      return current;
    } else {
      return (current);
    }
  }

  /*!
    \brief Compare controlled absolute threshold values without throwing.
    \param a First source value in the independent comparison.
    \param b Second source value in the independent comparison.
    \return Whether the observation satisfies the independent expected
      result.
    @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000855
  */
  static bool
  less_than(const Threshold& a, const Threshold& b) noexcept {
    return a.value < b.value;
  }

  /*!
    \brief Count deadline conversions and assign current plus delta, or
      inject failure.
    \param out Destination of the controlled conversion or reference result.
    \param delta Relative threshold supplied to the watcher conversion.
    @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000854
    @verifies PPL-SPEC-000860
  */
  static void
  from_delta(Threshold& out, const Delta& delta) {
    ++conversions;
    if (fail_conversion) {
      throw Failure{102};
    }
    out.value = current.value + delta.value;
  }
};

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000860
  @verifies PPL-SPEC-000861
  @verifies PPL-SPEC-000862
*/
std::array<unsigned, 64> log_values{};
/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000860
  @verifies PPL-SPEC-000861
  @verifies PPL-SPEC-000862
*/
unsigned used = 0;
/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000860
  @verifies PPL-SPEC-000861
  @verifies PPL-SPEC-000862
*/
bool throw_notification = false;

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000860
  @verifies PPL-SPEC-000861
  @verifies PPL-SPEC-000862
*/
void
reset_log() {
  used = 0;
  throw_notification = false;
}

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000860
  @verifies PPL-SPEC-000861
  @verifies PPL-SPEC-000862
*/
void
record(unsigned value) {
  if (used < log_values.size()) {
    log_values[used++] = value;
  }
}

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000860
  @verifies PPL-SPEC-000861
  @verifies PPL-SPEC-000862
*/
void
first() {
  record(1);
}

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000861
  @verifies PPL-SPEC-000862
*/
void
second() {
  record(2);
}

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000861
*/
void
third() {
  record(3);
}

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000861
*/
void
fourth() {
  record(4);
}

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000861
*/
void
throwing() {
  record(9);
  if (throw_notification) {
    throw Failure{109};
  }
}

/*!
  \brief Priority-bearing flag used to check deferred watcher notification.
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000857
*/
struct Flag {
  int level;
  mutable unsigned queries = 0;

  /*!
    \brief Priority-bearing flag used to check deferred watcher notification.
    \param n Literal value or size used to construct this test input.
    @verifies PPL-SPEC-000852
    @verifies PPL-SPEC-000857
  */
  explicit Flag(int n) : level(n) {
  }

  /*!
    \brief Priority-bearing flag used to check deferred watcher notification.
    \return Reference value produced by this independent control.
    @verifies PPL-SPEC-000852
    @verifies PPL-SPEC-000857
  */
  int
  priority() const {
    ++queries;
    return level;
  }
};

/*!
  \brief Controlled allocation failure for watcher construction cleanup.
  @verifies PPL-SPEC-000860
*/
struct Allocation_Failure {
  long old;

  /*!
    \brief Controlled allocation failure for watcher construction cleanup.
    \param n Literal value or size used to construct this test input.
    @verifies PPL-SPEC-000860
  */
  explicit Allocation_Failure(long n) : old(Test_Allocation::countdown) {
    Test_Allocation::countdown = n;
  }

  /*!
    \brief Controlled allocation failure for watcher construction cleanup.
    @verifies PPL-SPEC-000860
  */
  ~Allocation_Failure() {
    Test_Allocation::countdown = old;
  }
};

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000860
*/
template <class T, bool Function>
#if defined(__GNUC__)
__attribute__((__noinline__))
#endif
PPL::Threshold_Watcher<T>
construct(const Delta& delta, const Flag* volatile& holder, Flag& flag) {
  if constexpr (Function) {
    return PPL::Threshold_Watcher<T>(delta, first);
  } else {
    return PPL::Threshold_Watcher<T>(delta, holder, flag);
  }
}

/*! @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000853
    @verifies PPL-SPEC-000855
    @verifies PPL-SPEC-000856
    @verifies PPL-SPEC-000857
    @verifies PPL-SPEC-000859
    @verifies PPL-SPEC-000861 Checks independent strict-order traits, exact
   deadlines, duplicate event multiplicity, queue order, cancellation, expired
   destruction and pooled-node reuse while the expired owner remains alive.
*/
bool
exact_deadlines_duplicates_order_and_cancellation() {
  using T = Traits<1>;
  using Watcher = PPL::Threshold_Watcher<T>;
  static_assert(!std::is_default_constructible<Delta>::value);
  static_assert(!std::is_default_constructible<Watcher>::value);
  static_assert(!std::is_copy_constructible<Watcher>::value);
  static_assert(!std::is_move_constructible<Watcher>::value);
  static_assert(!std::is_copy_assignable<Watcher>::value);
  static_assert(!std::is_move_assignable<Watcher>::value);
  static_assert(std::is_nothrow_copy_constructible<T::Threshold>::value);
  reset_log();
  T::current.value = 0;
  if (T::check_function) {
    return false;
  }
  {
    Watcher c(Delta(3), third), a(Delta(1), first), b(Delta(2), second),
      d(Delta(2), fourth);
    auto hook = T::check_function;
    if (!hook || used) {
      return false;
    }
    {
      Watcher cancelled(Delta(5), throwing);
    }
    if (T::check_function != hook) {
      return false;
    }
    hook();
    if (used || T::check_function != hook) {
      return false;
    }
    T::current.value = 1;
    hook();
    if (used != 1 || log_values[0] != 1 || T::check_function != hook) {
      return false;
    }
    T::current.value = 2;
    hook();
    if (used != 3 ||
        !((log_values[1] == 2 && log_values[2] == 4) ||
          (log_values[1] == 4 && log_values[2] == 2)) ||
        T::check_function != hook) {
      return false;
    }
    T::current.value = 3;
    hook();
    if (used != 4 || log_values[3] != 3 || T::check_function) {
      return false;
    }
  }
  if (used != 4 || T::check_function) {
    return false;
  }
  {
    Watcher cancelled(Delta(1), first);
    if (!T::check_function) {
      return false;
    }
  }
  if (used != 4 || T::check_function) {
    return false;
  }
  // Reuse a sole pooled node while its expired former owner remains alive.
  using Reuse = Traits<6>;
  using Reuse_Watcher = PPL::Threshold_Watcher<Reuse>;
  reset_log();
  Reuse::current.value = 0;
  std::optional<Reuse_Watcher> expired_owner;
  expired_owner.emplace(Delta(1), first);
  Reuse::current.value = 1;
  Reuse::check_function();
  if (used != 1 || log_values[0] != 1 || Reuse::check_function) {
    return false;
  }
  {
    Reuse_Watcher replacement(Delta(2), second);
    auto hook = Reuse::check_function;
    if (!hook) {
      return false;
    }
    expired_owner.reset();
    if (Reuse::check_function != hook || used != 1) {
      return false;
    }
    Reuse::current.value = 3;
    hook();
    if (used != 2 || log_values[1] != 2 || Reuse::check_function) {
      return false;
    }
  }
  return !Reuse::check_function;
}

/*! @verifies PPL-SPEC-000852
    @verifies PPL-SPEC-000855
    @verifies PPL-SPEC-000857
    @verifies PPL-SPEC-000859 Checks borrowed flag bindings, no
   registration-time priority query and exact-deadline priority selection.
*/
bool
flag_notification_is_deferred_and_uses_live_holder() {
  using T = Traits<2>;
  using Watcher = PPL::Threshold_Watcher<T>;
  T::current.value = 0;
  Flag low(1), high(2), later(3);
  const Flag* volatile holder = nullptr;
  {
    Watcher a(Delta(1), holder, low), b(Delta(2), holder, high);
    if (holder || low.queries || high.queries) {
      return false;
    }
    T::check_function();
    if (holder || low.queries || high.queries) {
      return false;
    }
    T::current.value = 1;
    T::check_function();
    if (holder != &low || low.queries || high.queries) {
      return false;
    }
    holder = &later;
    T::current.value = 2;
    T::check_function();
    if (holder != &later || T::check_function || later.queries != 1 ||
        high.queries != 1) {
      return false;
    }
  }
  if (holder != &later) {
    return false;
  }
  holder = nullptr;
  {
    Watcher cancelled(Delta(1), holder, low);
  }
  return !holder && !T::check_function && low.queries == 0;
}

/*! @verifies PPL-SPEC-000853
    @verifies PPL-SPEC-000856
    @verifies PPL-SPEC-000857
    @verifies PPL-SPEC-000858
    @verifies PPL-SPEC-000859 Checks completed-prefix removal, throwing-event
   retry, later-event preservation and failed current-value provision.
*/
bool
notification_and_get_exceptions_preserve_pending_events() {
  using T = Traits<3>;
  using Watcher = PPL::Threshold_Watcher<T>;
  reset_log();
  T::current.value = 0;
  {
    Watcher a(Delta(1), first), b(Delta(2), throwing), c(Delta(3), third);
    auto hook = T::check_function;
    T::current.value = 3;
    T::fail_get = true;
    bool caught = false;
    try {
      hook();
    } catch (const Failure& f) {
      caught = f.identity == 103;
    }
    T::fail_get = false;
    if (!caught || used || T::check_function != hook) {
      return false;
    }
    throw_notification = true;
    caught = false;
    try {
      hook();
    } catch (const Failure& f) {
      caught = f.identity == 109;
    }
    if (!caught || used != 2 || log_values[0] != 1 || log_values[1] != 9 ||
        T::check_function != hook) {
      return false;
    }
    throw_notification = false;
    hook();
    if (used != 4 || log_values[2] != 9 || log_values[3] != 3 ||
        T::check_function) {
      return false;
    }
  }
  reset_log();
  T::current.value = 10;
  {
    Watcher a(Delta(1), throwing), b(Delta(2), second);
    T::current.value = 11;
    throw_notification = true;
    bool caught = false;
    try {
      T::check_function();
    } catch (const Failure& f) {
      caught = f.identity == 109;
    }
    if (!caught || used != 1) {
      return false;
    }
  }
  throw_notification = false;
  return !T::check_function && used == 1;
}

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000857
*/
template <unsigned Id, bool Value>
void
advancing() {
  record(1);
  Traits<Id, Value>::current.value = 4;
}

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000857
*/
template <unsigned Id, bool Value>
bool
snapshot_case() {
  using T = Traits<Id, Value>;
  using Watcher = PPL::Threshold_Watcher<T>;
  reset_log();
  T::current.value = 0;
  Watcher a(Delta(1), advancing<Id, Value>), b(Delta(4), second);
  T::current.value = 1;
  const unsigned before = T::gets;
  T::check_function();
  if (T::gets != before + 1 || used != (Value ? 1U : 2U) ||
      log_values[0] != 1) {
    return false;
  }
  if constexpr (Value) {
    if (!T::check_function) {
      return false;
    }
    T::check_function();
  }
  return used == 2 && log_values[1] == 2 && !T::check_function;
}

/*! @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000857 Checks a single get call per check and the
   distinct lifetime-correct reference-current and value-snapshot trait
   protocols.
*/
bool
current_value_is_obtained_once_and_retains_trait_binding() {
  return snapshot_case<4, false>() && snapshot_case<5, true>();
}

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000860
*/
enum Failure_Stage {
  HANDLER = 0,
  PENDING = 1,
  DEFAULT = 2,
  CONVERSION = 3,
  GET = 4,
  INVALID = 5
};

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000860
*/
template <unsigned Id, bool Function>
bool
first_failure(Failure_Stage stage) {
  using T = Traits<Id>;
  reset_log();
  T::current.value = 0;
  Flag flag(1);
  const Flag* volatile holder = nullptr;
  const long before = Test_Allocation::observed_outstanding();
  T::Threshold::fail_default = stage == DEFAULT;
  T::fail_conversion = stage == CONVERSION;
  T::fail_get = stage == GET;
  bool caught = false;
  try {
    Allocation_Failure fault(stage == HANDLER   ? 0
                             : stage == PENDING ? 1
                                                : -1);
    volatile long amount = stage == INVALID ? 0 : 3;
    auto watcher = construct<T, Function>(Delta(amount), holder, flag);
  } catch (const std::bad_alloc&) {
    caught = stage == HANDLER || stage == PENDING;
  } catch (const std::invalid_argument&) {
    caught = stage == INVALID;
  } catch (const Failure& f) {
    caught = (stage == DEFAULT && f.identity == 101) ||
             (stage == CONVERSION && f.identity == 102) ||
             (stage == GET && f.identity == 103);
  }
  T::Threshold::fail_default = false;
  T::fail_conversion = T::fail_get = false;
  if (!caught || Test_Allocation::observed_outstanding() != before ||
      holder || used || T::check_function) {
    return false;
  }
  {
    auto watcher = construct<T, Function>(Delta(3), holder, flag);
    if (!T::check_function) {
      return false;
    }
    T::current.value = 3;
    T::check_function();
    if (T::check_function ||
        (Function ? (used != 1 || holder) : (used != 0 || holder != &flag))) {
      return false;
    }
  }
  // The inactive node is owned by this trait's queue until static
  // destruction.
  return Test_Allocation::observed_outstanding() == before + 1;
}

/*! @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000852
    @verifies PPL-SPEC-000853
    @verifies PPL-SPEC-000854
    @verifies PPL-SPEC-000860 Checks handler/node allocation failure, throwing
   local default/get/conversion and invalid-deadline cleanup for both
   constructor forms, followed by successful retry.
*/
bool
every_pre_registration_failure_releases_handler_and_permits_retry() {
  return first_failure<10, true>(HANDLER) &&
         first_failure<11, false>(HANDLER) &&
         first_failure<12, true>(PENDING) &&
         first_failure<13, false>(PENDING) &&
         first_failure<14, true>(DEFAULT) &&
         first_failure<15, false>(DEFAULT) &&
         first_failure<16, true>(CONVERSION) &&
         first_failure<17, false>(CONVERSION) &&
         first_failure<18, true>(GET) && first_failure<19, false>(GET) &&
         first_failure<20, true>(INVALID) &&
         first_failure<21, false>(INVALID);
}

/*!
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000860
*/
template <unsigned Id, bool Function>
bool
second_failure(Failure_Stage stage) {
  using T = Traits<Id>;
  T::current.value = 0;
  reset_log();
  Flag flag(2);
  const Flag* volatile holder = nullptr;
  {
    auto existing = construct<T, Function>(Delta(5), holder, flag);
    auto hook = T::check_function;
    const long before = Test_Allocation::observed_outstanding();
    T::Threshold::fail_default = stage == DEFAULT;
    T::fail_conversion = stage == CONVERSION;
    T::fail_get = stage == GET;
    bool caught = false;
    try {
      Allocation_Failure fault(stage == HANDLER   ? 0
                               : stage == PENDING ? 1
                                                  : -1);
      volatile long amount = stage == INVALID ? -1 : 3;
      auto failed = construct<T, Function>(Delta(amount), holder, flag);
    } catch (const std::bad_alloc&) {
      caught = stage == HANDLER || stage == PENDING;
    } catch (const std::invalid_argument&) {
      caught = stage == INVALID;
    } catch (const Failure& f) {
      caught = (stage == DEFAULT && f.identity == 101) ||
               (stage == CONVERSION && f.identity == 102) ||
               (stage == GET && f.identity == 103);
    }
    T::Threshold::fail_default = false;
    T::fail_conversion = T::fail_get = false;
    if (!caught || Test_Allocation::observed_outstanding() != before ||
        T::check_function != hook || holder || used) {
      return false;
    }
    T::current.value = 4;
    hook();
    if (holder || used || T::check_function != hook) {
      return false;
    }
    T::current.value = 5;
    hook();
    if (T::check_function ||
        (Function ? (used != 1 || holder) : (used != 0 || holder != &flag))) {
      return false;
    }
  }
  return !T::check_function;
}

/*! @verifies PPL-SPEC-000854
    @verifies PPL-SPEC-000855
    @verifies PPL-SPEC-000856
    @verifies PPL-SPEC-000860 Checks every supported failed second
   registration preserves original hook, event identity, ownership and
   exact-deadline dispatch.
*/
bool
failed_second_registration_preserves_existing_queue_and_hook() {
  return second_failure<30, true>(HANDLER) &&
         second_failure<31, false>(HANDLER) &&
         second_failure<32, true>(PENDING) &&
         second_failure<33, false>(PENDING) &&
         second_failure<34, true>(DEFAULT) &&
         second_failure<35, false>(DEFAULT) &&
         second_failure<36, true>(CONVERSION) &&
         second_failure<37, false>(CONVERSION) &&
         second_failure<38, true>(GET) && second_failure<39, false>(GET) &&
         second_failure<40, true>(INVALID) &&
         second_failure<41, false>(INVALID);
}

/*! @verifies PPL-SPEC-000855
    @verifies PPL-SPEC-000856
    @verifies PPL-SPEC-000862 Checks independent trait queues and cancellation
   leaving another trait's pending events untouched.
*/
bool
trait_specializations_keep_independent_queues() {
  using A = Traits<50>;
  using B = Traits<51>;
  reset_log();
  A::current.value = B::current.value = 0;
  PPL::Threshold_Watcher<A> first_watcher(Delta(1), first);
  auto hook = A::check_function;
  {
    PPL::Threshold_Watcher<B> second_watcher(Delta(1), second);
    if (!B::check_function || A::check_function != hook) {
      return false;
    }
    B::current.value = 1;
    B::check_function();
    if (B::check_function || A::check_function != hook || used != 1 ||
        log_values[0] != 2) {
      return false;
    }
  }
  A::current.value = 1;
  hook();
  return used == 2 && log_values[1] == 1 && !A::check_function &&
         !B::check_function;
}

/*!
  \brief Run the thresholdwatcherspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000860
  @verifies PPL-SPEC-000861
  @verifies PPL-SPEC-000862
*/
struct Test {
  const char* name;
  bool (*run)();
};
} // namespace

/*!
  \brief Run the thresholdwatcherspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000858
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000860
  @verifies PPL-SPEC-000861
  @verifies PPL-SPEC-000862
*/
int
main() {
  const Test tests[] = {
    {"exact_deadlines_duplicates_order_and_cancellation",
     exact_deadlines_duplicates_order_and_cancellation},
    {"flag_notification_is_deferred_and_uses_live_holder",
     flag_notification_is_deferred_and_uses_live_holder},
    {"notification_and_get_exceptions_preserve_pending_events",
     notification_and_get_exceptions_preserve_pending_events},
    {"current_value_is_obtained_once_and_retains_trait_binding",
     current_value_is_obtained_once_and_retains_trait_binding},
    {"every_pre_registration_failure_releases_handler_and_permits_retry",
     every_pre_registration_failure_releases_handler_and_permits_retry},
    {"failed_second_registration_preserves_existing_queue_and_hook",
     failed_second_registration_preserves_existing_queue_and_hook},
    {"trait_specializations_keep_independent_queues",
     trait_specializations_keep_independent_queues}};
  bool success = true;
  for (const Test& test : tests) {
    bool good = false;
    try {
      good = test.run();
    } catch (const std::exception& e) {
      std::cerr << test.name << ": " << e.what() << '\n';
    } catch (...) {
      std::cerr << test.name << ": unexpected exception\n";
    }
    std::cout << (good ? "PASS: " : "FAIL: ") << test.name << '\n';
    success = good && success;
  }
  return success ? 0 : 1;
}
