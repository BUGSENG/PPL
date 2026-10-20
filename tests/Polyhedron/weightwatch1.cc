/* Test the weightwatch (i.e., deterministic timeout) facility of the library.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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

#include "ppl_test.hh"
#include "throw_on_allocation.hh"
#include <limits>
#include <stdexcept>

namespace {

typedef
Parma_Polyhedra_Library::Threshold_Watcher<Weightwatch_Traits> Weightwatch;

class Deterministic_Timeout
  : virtual public std::exception,
    public Parma_Polyhedra_Library::Throwable {
public:
  const char* what() const noexcept override {
    return "deterministic timeout in weightwatch1.cc";
  }

  void throw_me() const override {
    throw *this;
  }
};

void too_fat() {
  throw Deterministic_Timeout();
}

bool relaxed_integer_feasibility_finishes_before_weight_timeout() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);
  Variable H(7);
  Variable I(8);
  Variable J(9);
  Variable K(10);
  Variable L(11);
  Variable M(12);
  Variable N(13);
  Variable O(14);
  Variable P(15);
  Variable Q(16);
  Variable R(17);

  Constraint_System cs;
  cs.insert(B + 8192*D - R == 0);
  cs.insert(Q == 1);
  cs.insert(B + 8192*D - P == 0);
  cs.insert(O == 1);
  cs.insert(B + 8192*D - I - 8192*N == 0);
  cs.insert(I - M == 0);
  cs.insert(L == 0);
  cs.insert(B + 8192*D - I - 8192*K == 0);
  cs.insert(J == 0);
  cs.insert(H == 0);
  cs.insert(D - G == 0);
  cs.insert(B - F == 0);
  cs.insert(E == 0);
  cs.insert(C == 0);
  cs.insert(A == 0);
  // Blind relaxation of strict constraint B - I > 0.
  cs.insert(B - I >= 0);
  cs.insert(-B - 8192*D + I >= -67100672);
  cs.insert(-B >= -8191);
  cs.insert(I >= 0);
  cs.insert(D >= 0);

  C_Polyhedron ph(cs);
  print_constraints(ph, "*** ph ***");

  try {
    Weightwatch ww(5000000, too_fat);
    // Thanks to the blind relaxation of the strict inequality constraint,
    // polyhedron ph is easily seen to contain an integer point.
    const bool contains = ph.contains_integer_point();
    nout << endl << "ph "
         << (contains ? "contains" : "does not contain")
         << " an integer point" << endl;
    return contains;
  }
  // Note: other exceptions are just propagated.
  catch (const Deterministic_Timeout& e) {
    // Unexpected timeout exception.
    nout << endl << e.what() << endl;
    return false;
  }
}

bool strict_integer_infeasibility_reaches_weight_timeout() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);
  Variable H(7);
  Variable I(8);
  Variable J(9);
  Variable K(10);
  Variable L(11);
  Variable M(12);
  Variable N(13);
  Variable O(14);
  Variable P(15);
  Variable Q(16);
  Variable R(17);

  Constraint_System cs;
  cs.insert(B + 8192*D - R == 0);
  cs.insert(Q == 1);
  cs.insert(B + 8192*D - P == 0);
  cs.insert(O == 1);
  cs.insert(B + 8192*D - I - 8192*N == 0);
  cs.insert(I - M == 0);
  cs.insert(L == 0);
  cs.insert(B + 8192*D - I - 8192*K == 0);
  cs.insert(J == 0);
  cs.insert(H == 0);
  cs.insert(D - G == 0);
  cs.insert(B - F == 0);
  cs.insert(E == 0);
  cs.insert(C == 0);
  cs.insert(A == 0);
  // Rewriting the strict constraint B - I > 0.
  cs.insert(B - I >= 1);
  cs.insert(-B - 8192*D + I >= -67100672);
  cs.insert(-B >= -8191);
  cs.insert(I >= 0);
  cs.insert(D >= 0);

  C_Polyhedron ph(cs);
  print_constraints(ph, "*** ph ***");

  try {
    Weightwatch ww(2500000, too_fat);
    // The branch-and-bound heuristics of the MIP solver behaves badly
    // on this particular example, causing timeout to expire.
    const bool contains = ph.contains_integer_point();
    nout << endl
         << "ph " << (contains ? "contains" : "does not contain")
         << " an integer point" << endl;
    return false;
  }
  // Note: other exceptions are just propagated.
  catch (const Deterministic_Timeout& e) {
    // Expected exception.
    nout << endl << e.what() << endl;
    return true;
  }
}

bool projected_integer_infeasibility_reaches_weight_timeout() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(8192*A + B - 8192*C - D == 0);
  cs.insert(D >= 0);
  cs.insert(-B >= -8191);
  cs.insert(B -D >= 1);
  cs.insert(-B + 8192*C + D >= 0);
  cs.insert(-C >= -8191);

  C_Polyhedron ph(cs);
  print_constraints(ph, "*** ph ***");

  try {
    Weightwatch ww(1000000000, too_fat);
    // Polyhedron ph is the projection of the polyehdron of relaxed_integer_feasibility_finishes_before_weight_timeout
    // onto a lower dimensional space: the performance issue of previous
    // test does not depend on high dimension vector space.
    const bool contains = ph.contains_integer_point();
    nout << endl
         << "ph " << (contains ? "contains" : "does not contain")
         << " an integer point" << endl;
    return false;
  }
  // Note: other exceptions are just propagated.
  catch (const Deterministic_Timeout& e) {
    // Expected exception.
    nout << endl << e.what() << endl;
    return true;
  }
}

bool
delta_equals(unsigned long unscaled, unsigned scale,
             Weightwatch_Traits::Delta expected) {
  const Weightwatch_Traits::Delta actual
    = Weightwatch_Traits::compute_delta(unscaled, scale);
  if (actual != expected) {
    nout << "compute_delta(" << unscaled << ", " << scale << ") = "
         << actual << "; expected " << expected << endl;
    return false;
  }
  return true;
}

bool
delta_is_invalid(unsigned long unscaled, unsigned scale) {
  try {
    const Weightwatch_Traits::Delta actual
      = Weightwatch_Traits::compute_delta(unscaled, scale);
    nout << "compute_delta(" << unscaled << ", " << scale << ") = "
         << actual << "; expected invalid_argument" << endl;
    return false;
  }
  catch (const std::invalid_argument&) {
    return true;
  }
}

bool weight_delta_conversion_matches_exact_shift_arithmetic() {
  typedef Weightwatch_Traits::Delta Delta;
  const unsigned width = std::numeric_limits<Delta>::digits;
  const Delta maximum = std::numeric_limits<Delta>::max();
  const unsigned long unscaled_maximum
    = std::numeric_limits<unsigned long>::max();
  const unsigned unscaled_width = std::numeric_limits<unsigned long>::digits;
  const unsigned scale = width - unscaled_width;

  // These expectations use arithmetic independently of the shifted conversion.
  const Delta factor = scale == 0
    ? Delta(1) : maximum / (Delta(unscaled_maximum) + 1) + 1;
  return delta_equals(0, 0, 0)
    && delta_equals(0, width - 1, 0)
    && delta_equals(0, width, 0)
    && delta_equals(0, width + 1, 0)
    && delta_equals(0, std::numeric_limits<unsigned>::max(), 0)
    && delta_equals(1, 0, 1)
    && delta_equals(1, width - 1, maximum / 2 + 1)
    && delta_equals(3, width - 2, maximum - maximum / 4)
    && delta_equals(unscaled_maximum, 0, Delta(unscaled_maximum))
    && delta_equals(unscaled_maximum, scale, maximum - (factor - 1));
}

bool reject_weight_delta_shift_beyond_width() {
  const unsigned width
    = std::numeric_limits<Weightwatch_Traits::Delta>::digits;
  return delta_is_invalid(1, width)
    && delta_is_invalid(1, width + 1)
    && delta_is_invalid(1, std::numeric_limits<unsigned>::max());
}

bool reject_weight_delta_multiplication_overflow() {
  const unsigned width
    = std::numeric_limits<Weightwatch_Traits::Delta>::digits;
  const unsigned unscaled_width = std::numeric_limits<unsigned long>::digits;
  return delta_is_invalid(2, width - 1)
    && delta_is_invalid(4, width - 2)
    && delta_is_invalid(std::numeric_limits<unsigned long>::max(),
                        width - unscaled_width + 1);
}

struct Threshold_Conversion_Failure {
};

// Each instantiation has its own pending list.  In particular, a cached node
// from another test must not hide a pending-node allocation failure.
template <unsigned Id>
struct Watcher_Test_Traits {
  typedef Weightwatch_Traits::Threshold Threshold;
  typedef Weightwatch_Traits::Delta Delta;

  static Threshold weight;
  static bool fail_conversion;
  static void (*check_function)();

  static const Threshold& get() noexcept {
    return weight;
  }

  static bool less_than(const Threshold& a, const Threshold& b) noexcept {
    return Weightwatch_Traits::less_than(a, b);
  }

  static void from_delta(Threshold& threshold, const Delta& delta) {
    if (fail_conversion)
      throw Threshold_Conversion_Failure();
    threshold = weight + delta;
  }
};

template <unsigned Id>
typename Watcher_Test_Traits<Id>::Threshold Watcher_Test_Traits<Id>::weight = 0;

template <unsigned Id>
bool Watcher_Test_Traits<Id>::fail_conversion = false;

template <unsigned Id>
void (*Watcher_Test_Traits<Id>::check_function)() = nullptr;

struct Watcher_Test_Flag {
  int priority() const {
    return 0;
  }
};

unsigned watcher_function_calls = 0;

void
watcher_function() {
  ++watcher_function_calls;
}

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
  if constexpr (Function)
    return Threshold_Watcher<Traits>(delta, watcher_function);
  else
    return Threshold_Watcher<Traits>(delta, holder, flag);
}

class Fail_Allocation {
public:
  explicit Fail_Allocation(long countdown)
    : saved_countdown(Test_Allocation::countdown) {
    Test_Allocation::countdown = countdown;
  }

  ~Fail_Allocation() {
    Test_Allocation::countdown = saved_countdown;
  }

private:
  long saved_countdown;
};

bool virtual_watcher_handlers_release_allocated_storage() {
  // Both virtual deleting destructors must reach the replacement deallocator;
  // otherwise an allocation-balance test would not observe handler ownership.
  namespace Watchdog = Parma_Polyhedra_Library::Implementation::Watchdog;
  const long before = Test_Allocation::outstanding;
  // Explicit allocation calls cannot be elided with the matching deletion.
  void* storage = ::operator new(sizeof(Watchdog::Handler_Function));
  Watchdog::Handler* handler
    = new (storage) Watchdog::Handler_Function(watcher_function);
  const bool function_allocated = Test_Allocation::outstanding == before + 1;
  delete handler;
  const bool function_freed = Test_Allocation::outstanding == before;

  Watcher_Test_Flag flag;
  const Watcher_Test_Flag* volatile holder = nullptr;
  typedef Watchdog::Handler_Flag<Watcher_Test_Flag,
                                Watcher_Test_Flag> Flag_Handler;
  storage = ::operator new(sizeof(Flag_Handler));
  handler = new (storage) Flag_Handler(holder, flag);
  const bool flag_allocated = Test_Allocation::outstanding == before + 1;
  delete handler;
  return function_allocated && function_freed && flag_allocated
    && Test_Allocation::outstanding == before;
}

enum Constructor_Failure {
  INVALID_DEADLINE,
  HANDLER_ALLOCATION,
  PENDING_ALLOCATION,
  THRESHOLD_CONVERSION
};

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
    const long countdown = failure == HANDLER_ALLOCATION ? 0
      : failure == PENDING_ALLOCATION ? 1 : -1;
    Fail_Allocation injection(countdown);
    // A runtime input prevents an always-rejected construction, including its
    // handler allocation, from being folded away by the optimizer.
    volatile typename Traits::Delta requested = failure == INVALID_DEADLINE
      ? std::numeric_limits<typename Traits::Delta>::max() / 2 + 1 : 3;
    auto watcher = make_test_watcher<Traits, Function>(requested, holder, flag);
  }
  catch (const std::bad_alloc&) {
    caught = failure == HANDLER_ALLOCATION || failure == PENDING_ALLOCATION;
  }
  catch (const std::invalid_argument&) {
    caught = failure == INVALID_DEADLINE;
  }
  catch (const Threshold_Conversion_Failure&) {
    caught = failure == THRESHOLD_CONVERSION;
  }
  Traits::fail_conversion = false;
  const bool restored = Test_Allocation::outstanding == before
    && Traits::check_function == nullptr
    && holder == nullptr && watcher_function_calls == 0;
  if (!caught || !restored) {
    nout << "constructor failure " << failure << ", function=" << Function
         << ": caught=" << caught << ", outstanding delta="
         << Test_Allocation::outstanding - before << ", callback set="
         << (Traits::check_function != nullptr) << endl;
  }

  // An old implementation can publish a callback for an empty queue.  Record
  // that failure above, then recover without invoking the empty-queue callback.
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
      recovered = pending && Traits::check_function == nullptr
        && (Function ? watcher_function_calls == 1 : holder == &flag);
    }
  }
  // The successfully used pending node remains cached; its handler does not.
  return caught && restored && recovered
    && Test_Allocation::outstanding == before + 1;
}

bool invalid_deadline_constructor_preserves_ownership() {
  const bool function = constructor_failure<0, true>(INVALID_DEADLINE);
  const bool flag = constructor_failure<1, false>(INVALID_DEADLINE);
  return function && flag;
}

bool handler_allocation_failure_preserves_watcher_state() {
  const bool function = constructor_failure<2, true>(HANDLER_ALLOCATION);
  const bool flag = constructor_failure<3, false>(HANDLER_ALLOCATION);
  return function && flag;
}

bool pending_allocation_failure_preserves_watcher_state() {
  const bool function = constructor_failure<4, true>(PENDING_ALLOCATION);
  const bool flag = constructor_failure<5, false>(PENDING_ALLOCATION);
  return function && flag;
}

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
    void (* const original_check)() = Traits::check_function;
    // Observe the allocations made by the factory, even after optimization.
    const long active_allocations
      = static_cast<const volatile long&>(Test_Allocation::outstanding);
    try {
      // A handler succeeds, then a second pending node cannot be allocated.
      Fail_Allocation injection(1);
      auto second = make_test_watcher<Traits, Function>(3, holder, second_flag);
    }
    catch (const std::bad_alloc&) {
      caught = true;
    }
    preserved = Test_Allocation::outstanding == active_allocations
      && Traits::check_function == original_check && original_check != nullptr
      && holder == nullptr && watcher_function_calls == 0;
    if (original_check != nullptr) {
      Traits::weight = 3;
      original_check();
      active = Traits::check_function == original_check
        && holder == nullptr && watcher_function_calls == 0;
      if (expire) {
        Traits::weight = 6;
        original_check();
        active = active && Traits::check_function == nullptr
          && (Function ? watcher_function_calls == 1 : holder == &first_flag);
      }
    }
  }
  if (!caught || !preserved || !active) {
    nout << "second insertion, function=" << Function
         << ", expire=" << expire << ": caught=" << caught
         << ", preserved=" << preserved << ", active=" << active << endl;
  }
  return caught && preserved && active && Traits::check_function == nullptr
    && Test_Allocation::outstanding == before + 1;
}

bool failed_second_insertion_preserves_expiring_watcher() {
  const bool function = second_insertion_failure<6, true>(true);
  const bool flag = second_insertion_failure<7, false>(true);
  return function && flag;
}

bool failed_second_insertion_preserves_unexpired_watcher() {
  const bool function = second_insertion_failure<8, true>(false);
  const bool flag = second_insertion_failure<9, false>(false);
  return function && flag;
}

bool threshold_conversion_failure_preserves_watcher_state() {
  const bool function = constructor_failure<10, true>(THRESHOLD_CONVERSION);
  const bool flag = constructor_failure<11, false>(THRESHOLD_CONVERSION);
  return function && flag;
}

} // namespace

BEGIN_MAIN
  DO_TEST_F32(relaxed_integer_feasibility_finishes_before_weight_timeout);
  DO_TEST_F32(strict_integer_infeasibility_reaches_weight_timeout);
  DO_TEST_F32(projected_integer_infeasibility_reaches_weight_timeout);
  DO_TEST(weight_delta_conversion_matches_exact_shift_arithmetic);
  DO_TEST(reject_weight_delta_shift_beyond_width);
  DO_TEST(reject_weight_delta_multiplication_overflow);
  DO_TEST(virtual_watcher_handlers_release_allocated_storage);
  DO_TEST(invalid_deadline_constructor_preserves_ownership);
  DO_TEST(handler_allocation_failure_preserves_watcher_state);
  DO_TEST(pending_allocation_failure_preserves_watcher_state);
  DO_TEST(failed_second_insertion_preserves_expiring_watcher);
  DO_TEST(failed_second_insertion_preserves_unexpired_watcher);
  DO_TEST(threshold_conversion_failure_preserves_watcher_state);
END_MAIN
