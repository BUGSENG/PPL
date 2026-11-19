/* Owner-specific generic threshold-watcher lifecycle checks.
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

#include "ppl_test.hh"
#include <limits>
#include <stdexcept>
#include "throw_on_allocation.hh"

namespace {

/* @verifies PPL-SPEC-000851
   @verifies PPL-SPEC-000852
   @verifies PPL-SPEC-000853
   @verifies PPL-SPEC-000854
   @verifies PPL-SPEC-000860 */
struct Threshold_Conversion_Failure {};

// Each instantiation has its own pending list.  In particular, a cached node
// from another test must not hide a pending-node allocation failure.
/* @verifies PPL-SPEC-000851
   @verifies PPL-SPEC-000852
   @verifies PPL-SPEC-000853
   @verifies PPL-SPEC-000854
   @verifies PPL-SPEC-000855
   @verifies PPL-SPEC-000856
   @verifies PPL-SPEC-000857
   @verifies PPL-SPEC-000859
   @verifies PPL-SPEC-000860 */
template <unsigned Id>
struct Watcher_Test_Traits {
  typedef Weightwatch_Traits::Threshold Threshold;
  typedef Weightwatch_Traits::Delta Delta;

  static Threshold weight;
  static bool fail_conversion;
  static void (*check_function)();

  /* @verifies PPL-SPEC-000851 */
  static const Threshold&
  get() noexcept {
    return weight;
  }

  /* @verifies PPL-SPEC-000851
     @verifies PPL-SPEC-000855 */
  static bool
  less_than(const Threshold& a, const Threshold& b) noexcept {
    return Weightwatch_Traits::less_than(a, b);
  }

  /* @verifies PPL-SPEC-000851
     @verifies PPL-SPEC-000854 */
  static void
  from_delta(Threshold& threshold, const Delta& delta) {
    if (fail_conversion) {
      throw Threshold_Conversion_Failure();
    }
    threshold = weight + delta;
  }
};

template <unsigned Id>
typename Watcher_Test_Traits<Id>::Threshold Watcher_Test_Traits<Id>::weight =
  0;

template <unsigned Id>
bool Watcher_Test_Traits<Id>::fail_conversion = false;

template <unsigned Id>
void (*Watcher_Test_Traits<Id>::check_function)() = nullptr;

/* @verifies PPL-SPEC-000815
   @verifies PPL-SPEC-000851
   @verifies PPL-SPEC-000852
   @verifies PPL-SPEC-000853
   @verifies PPL-SPEC-000854
   @verifies PPL-SPEC-000855
   @verifies PPL-SPEC-000856
   @verifies PPL-SPEC-000857
   @verifies PPL-SPEC-000859
   @verifies PPL-SPEC-000860 */
struct Watcher_Test_Flag {
  /* @verifies PPL-SPEC-000815
     @verifies PPL-SPEC-000852 */
  int
  priority() const {
    return 0;
  }
};

/*!
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000860
*/
unsigned watcher_function_calls = 0;

/*!
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000860
*/
void
watcher_function() {
  ++watcher_function_calls;
}

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000860
*/
template <typename Traits, bool Function>
#if defined(__GNUC__)
// Keep constructor calls separate from the allocator-counter observations:
// inlining can move their accounting updates beyond the first snapshot.
__attribute__((__noinline__))
#endif // defined(__GNUC__)
Threshold_Watcher<Traits>
make_test_watcher(typename Traits::Delta delta,
                  const Watcher_Test_Flag* volatile& holder,
                  Watcher_Test_Flag& flag) {
  if constexpr (Function) {
    return Threshold_Watcher<Traits>(delta, watcher_function);
  } else {
    return Threshold_Watcher<Traits>(delta, holder, flag);
  }
}

/* @verifies PPL-SPEC-000851
   @verifies PPL-SPEC-000852
   @verifies PPL-SPEC-000853
   @verifies PPL-SPEC-000854
   @verifies PPL-SPEC-000855
   @verifies PPL-SPEC-000856
   @verifies PPL-SPEC-000857
   @verifies PPL-SPEC-000859
   @verifies PPL-SPEC-000860 */
class Fail_Allocation {
public:
  /* @verifies PPL-SPEC-000851
     @verifies PPL-SPEC-000852
     @verifies PPL-SPEC-000853
     @verifies PPL-SPEC-000854
     @verifies PPL-SPEC-000855
     @verifies PPL-SPEC-000856
     @verifies PPL-SPEC-000857
     @verifies PPL-SPEC-000859
     @verifies PPL-SPEC-000860 */
  explicit Fail_Allocation(long countdown)
    : saved_countdown(Test_Allocation::countdown) {
    Test_Allocation::countdown = countdown;
  }

  /* @verifies PPL-SPEC-000851
     @verifies PPL-SPEC-000852
     @verifies PPL-SPEC-000853
     @verifies PPL-SPEC-000854
     @verifies PPL-SPEC-000855
     @verifies PPL-SPEC-000856
     @verifies PPL-SPEC-000857
     @verifies PPL-SPEC-000859
     @verifies PPL-SPEC-000860 */
  ~Fail_Allocation() {
    Test_Allocation::countdown = saved_countdown;
  }

private:
  long saved_countdown;
};

/*! @verifies PPL-SPEC-000815
    @verifies PPL-SPEC-000859 */
bool
virtual_watcher_handlers_release_allocated_storage() {
  // Both virtual deleting destructors must reach the replacement deallocator;
  // otherwise an allocation-balance test would not observe handler ownership.
  namespace Watchdog = Parma_Polyhedra_Library::Implementation::Watchdog;
  const long before = Test_Allocation::outstanding;
  // Explicit allocation calls cannot be elided with the matching deletion.
  void* storage = ::operator new(sizeof(Watchdog::Handler_Function));
  Watchdog::Handler* handler =
    new (storage) Watchdog::Handler_Function(watcher_function);
  const bool function_allocated = Test_Allocation::outstanding == before + 1;
  delete handler;
  const bool function_freed = Test_Allocation::outstanding == before;

  Watcher_Test_Flag flag;
  const Watcher_Test_Flag* volatile holder = nullptr;
  typedef Watchdog::Handler_Flag<Watcher_Test_Flag, Watcher_Test_Flag>
    Flag_Handler;
  storage = ::operator new(sizeof(Flag_Handler));
  handler = new (storage) Flag_Handler(holder, flag);
  const bool flag_allocated = Test_Allocation::outstanding == before + 1;
  delete handler;
  return function_allocated && function_freed && flag_allocated &&
         Test_Allocation::outstanding == before;
}

/*!
  @verifies PPL-SPEC-000851
  @verifies PPL-SPEC-000852
  @verifies PPL-SPEC-000853
  @verifies PPL-SPEC-000854
  @verifies PPL-SPEC-000860
*/
enum Constructor_Failure {
  INVALID_DEADLINE,
  HANDLER_ALLOCATION,
  PENDING_ALLOCATION,
  THRESHOLD_CONVERSION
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
constructor_failure(Constructor_Failure failure) {
  typedef Watcher_Test_Traits<Id> Traits;
  Watcher_Test_Flag flag;
  const Watcher_Test_Flag* volatile holder = nullptr;
  watcher_function_calls = 0;
  const long before = Test_Allocation::outstanding;
  bool caught = false;
  Traits::fail_conversion = failure == THRESHOLD_CONVERSION;
  try {
    const long countdown = failure == HANDLER_ALLOCATION   ? 0
                           : failure == PENDING_ALLOCATION ? 1
                                                           : -1;
    Fail_Allocation injection(countdown);
    // A runtime input prevents an always-rejected construction, including its
    // handler allocation, from being folded away by the optimizer.
    volatile typename Traits::Delta requested =
      failure == INVALID_DEADLINE
        ? std::numeric_limits<typename Traits::Delta>::max() / 2 + 1
        : 3;
    auto watcher =
      make_test_watcher<Traits, Function>(requested, holder, flag);
  } catch (const std::bad_alloc&) {
    caught = failure == HANDLER_ALLOCATION || failure == PENDING_ALLOCATION;
  } catch (const std::invalid_argument&) {
    caught = failure == INVALID_DEADLINE;
  } catch (const Threshold_Conversion_Failure&) {
    caught = failure == THRESHOLD_CONVERSION;
  }
  Traits::fail_conversion = false;
  const bool restored = Test_Allocation::outstanding == before &&
                        Traits::check_function == nullptr &&
                        holder == nullptr && watcher_function_calls == 0;
  if (!caught || !restored) {
    nout << "constructor failure " << failure << ", function=" << Function
         << ": caught=" << caught
         << ", outstanding delta=" << Test_Allocation::outstanding - before
         << ", callback set=" << (Traits::check_function != nullptr) << endl;
  }

  // An old implementation can publish a callback for an empty queue.  Record
  // that failure above, then recover without invoking the empty-queue
  // callback.
  Traits::check_function = nullptr;
  bool recovered = false;
  {
    auto watcher = make_test_watcher<Traits, Function>(3, holder, flag);
    if (Traits::check_function != nullptr) {
      Traits::weight = 2;
      Traits::check_function();
      const bool pending = holder == nullptr && watcher_function_calls == 0;
      Traits::weight = 4;
      Traits::check_function();
      recovered = pending && Traits::check_function == nullptr &&
                  (Function ? watcher_function_calls == 1 : holder == &flag);
    }
  }
  // The successfully used pending node remains cached; its handler does not.
  return caught && restored && recovered &&
         Test_Allocation::outstanding == before + 1;
}

/*! @verifies PPL-SPEC-000852
    @verifies PPL-SPEC-000853
    @verifies PPL-SPEC-000854
    @verifies PPL-SPEC-000860 */
bool
invalid_deadline_constructor_preserves_ownership() {
  const bool function = constructor_failure<0, true>(INVALID_DEADLINE);
  const bool flag = constructor_failure<1, false>(INVALID_DEADLINE);
  return function && flag;
}

/*! @verifies PPL-SPEC-000852
    @verifies PPL-SPEC-000853
    @verifies PPL-SPEC-000860 */
bool
handler_allocation_failure_preserves_watcher_state() {
  const bool function = constructor_failure<2, true>(HANDLER_ALLOCATION);
  const bool flag = constructor_failure<3, false>(HANDLER_ALLOCATION);
  return function && flag;
}

/*! @verifies PPL-SPEC-000852
    @verifies PPL-SPEC-000853
    @verifies PPL-SPEC-000860 */
bool
pending_allocation_failure_preserves_watcher_state() {
  const bool function = constructor_failure<4, true>(PENDING_ALLOCATION);
  const bool flag = constructor_failure<5, false>(PENDING_ALLOCATION);
  return function && flag;
}

/*!
  @verifies PPL-SPEC-000855
  @verifies PPL-SPEC-000856
  @verifies PPL-SPEC-000857
  @verifies PPL-SPEC-000859
  @verifies PPL-SPEC-000860
*/
template <unsigned Id, bool Function>
bool
second_insertion_failure(bool expire) {
  typedef Watcher_Test_Traits<Id> Traits;
  Watcher_Test_Flag first_flag;
  Watcher_Test_Flag second_flag;
  const Watcher_Test_Flag* volatile holder = nullptr;
  watcher_function_calls = 0;
  const long before = Test_Allocation::outstanding;
  bool caught = false;
  bool preserved = false;
  bool active = false;
  {
    auto first = make_test_watcher<Traits, Function>(5, holder, first_flag);
    void (*const original_check)() = Traits::check_function;
    // Observe the allocations made by the factory, even after optimization.
    const long active_allocations =
      static_cast<const volatile long&>(Test_Allocation::outstanding);
    try {
      // A handler succeeds, then a second pending node cannot be allocated.
      Fail_Allocation injection(1);
      auto second =
        make_test_watcher<Traits, Function>(3, holder, second_flag);
    } catch (const std::bad_alloc&) {
      caught = true;
    }
    preserved = Test_Allocation::outstanding == active_allocations &&
                Traits::check_function == original_check &&
                original_check != nullptr && holder == nullptr &&
                watcher_function_calls == 0;
    if (original_check != nullptr) {
      Traits::weight = 3;
      original_check();
      active = Traits::check_function == original_check &&
               holder == nullptr && watcher_function_calls == 0;
      if (expire) {
        Traits::weight = 6;
        original_check();
        active =
          active && Traits::check_function == nullptr &&
          (Function ? watcher_function_calls == 1 : holder == &first_flag);
      }
    }
  }
  if (!caught || !preserved || !active) {
    nout << "second insertion, function=" << Function << ", expire=" << expire
         << ": caught=" << caught << ", preserved=" << preserved
         << ", active=" << active << endl;
  }
  return caught && preserved && active && Traits::check_function == nullptr &&
         Test_Allocation::outstanding == before + 1;
}

/*! @verifies PPL-SPEC-000855
    @verifies PPL-SPEC-000856
    @verifies PPL-SPEC-000857
    @verifies PPL-SPEC-000860 */
bool
failed_second_insertion_preserves_expiring_watcher() {
  const bool function = second_insertion_failure<6, true>(true);
  const bool flag = second_insertion_failure<7, false>(true);
  return function && flag;
}

/*! @verifies PPL-SPEC-000855
    @verifies PPL-SPEC-000856
    @verifies PPL-SPEC-000859
    @verifies PPL-SPEC-000860 */
bool
failed_second_insertion_preserves_unexpired_watcher() {
  const bool function = second_insertion_failure<8, true>(false);
  const bool flag = second_insertion_failure<9, false>(false);
  return function && flag;
}

/*! @verifies PPL-SPEC-000851
    @verifies PPL-SPEC-000852
    @verifies PPL-SPEC-000853
    @verifies PPL-SPEC-000854
    @verifies PPL-SPEC-000860 */
bool
threshold_conversion_failure_preserves_watcher_state() {
  const bool function = constructor_failure<10, true>(THRESHOLD_CONVERSION);
  const bool flag = constructor_failure<11, false>(THRESHOLD_CONVERSION);
  return function && flag;
}

} // namespace

BEGIN_MAIN
DO_TEST(virtual_watcher_handlers_release_allocated_storage);
DO_TEST(invalid_deadline_constructor_preserves_ownership);
DO_TEST(handler_allocation_failure_preserves_watcher_state);
DO_TEST(pending_allocation_failure_preserves_watcher_state);
DO_TEST(failed_second_insertion_preserves_expiring_watcher);
DO_TEST(failed_second_insertion_preserves_unexpired_watcher);
DO_TEST(threshold_conversion_failure_preserves_watcher_state);
END_MAIN
