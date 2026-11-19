/* Computational-weight and cooperative-checkpoint contracts.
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
#include <gmpxx.h>
#include <array>
#include <limits>
#include <type_traits>
#include <stdexcept>

#ifdef PPL_THREAD_SAFE
#include <barrier>
#include <thread>
#include "make_threadable.hh"
#endif

namespace {

/*!
  @verifies PPL-SPEC-000866
  @verifies PPL-SPEC-000867
*/
using Traits = Parma_Polyhedra_Library::Weightwatch_Traits;
/*!
  @verifies PPL-SPEC-000866
  @verifies PPL-SPEC-000867
*/
using Weight = Traits::Threshold;
/*!
  @verifies PPL-SPEC-000866
  @verifies PPL-SPEC-000867
*/
using Delta = Traits::Delta;
/* @verifies PPL-SPEC-000863
   @verifies PPL-SPEC-000864
   @verifies PPL-SPEC-000866 */
const unsigned bits = std::numeric_limits<Weight>::digits;
/* @verifies PPL-SPEC-000863
   @verifies PPL-SPEC-000865
   @verifies PPL-SPEC-000866
   @verifies PPL-SPEC-000867
   @verifies PPL-SPEC-000868 */
const Weight maximum = std::numeric_limits<Weight>::max();

/*!
  @verifies PPL-SPEC-000866
  @verifies PPL-SPEC-000867
*/
mpz_class
integer(Weight n) {
  mpz_class value;
  mpz_import(value.get_mpz_t(), 1, 1, sizeof(n), 0, 0, &n);
  return value;
}

/*!
  @verifies PPL-SPEC-000866
*/
mpz_class
modulus() {
  mpz_class n = 1;
  return n << bits;
}

/*!
  @verifies PPL-SPEC-000866
  @verifies PPL-SPEC-000867
*/
Weight
native_modulo(mpz_class value) {
  value %= modulus();
  if (value < 0) {
    value += modulus();
  }
  Weight result = 0;
  std::size_t count = 0;
  mpz_export(&result, &count, 1, sizeof(result), 0, 0, value.get_mpz_t());
  return result;
}

/*!
  @verifies PPL-SPEC-000866
  @verifies PPL-SPEC-000867
*/
struct State {
  Weight old_weight = Traits::weight;
  void (*old_hook)() = Traits::check_function;
  const Throwable* old_request = abandon_expensive_computations;

  /*!
    @verifies PPL-SPEC-000866
    @verifies PPL-SPEC-000867
  */
  State() {
    Traits::weight = 0;
    Traits::check_function = nullptr;
    abandon_expensive_computations = nullptr;
  }

  /*! \brief
    Restore the saved weight, weightwatch hook and pending abandonment
    request.

    @verifies PPL-SPEC-000866
    @verifies PPL-SPEC-000867
  */
  ~State() {
    Traits::weight = old_weight;
    Traits::check_function = old_hook;
    abandon_expensive_computations = old_request;
  }
};

/* @verifies PPL-SPEC-000866
   @verifies PPL-SPEC-000869
   @verifies PPL-SPEC-000870 */
std::array<unsigned, 64> events{};
/* @verifies PPL-SPEC-000863
   @verifies PPL-SPEC-000865
   @verifies PPL-SPEC-000866
   @verifies PPL-SPEC-000867
   @verifies PPL-SPEC-000868
   @verifies PPL-SPEC-000869
   @verifies PPL-SPEC-000870 */
unsigned used = 0;

/*!
  @verifies PPL-SPEC-000866
*/
void
event(unsigned n) {
  if (used < events.size()) {
    events[used++] = n;
  }
}

/*!
  @verifies PPL-SPEC-000867
*/
void
notification() {
  event(1);
}

/* @verifies PPL-SPEC-000869
   @verifies PPL-SPEC-000870 */
struct Failure {
  unsigned identity;
};

/* @verifies PPL-SPEC-000869
   @verifies PPL-SPEC-000870 */
struct Request : Throwable {
  mutable unsigned calls = 0;
  unsigned identity;
  bool fails = false;
  static inline unsigned destroyed = 0;

  /* @verifies PPL-SPEC-000869
     @verifies PPL-SPEC-000870 */
  explicit Request(unsigned n) : identity(n) {
  }

  /* @verifies PPL-SPEC-000869
     @verifies PPL-SPEC-000870 */
  void
  throw_me() const override {
    ++calls;
    event(identity);
    if (fails) {
      throw Failure{identity};
    }
  }

  /* @verifies PPL-SPEC-000867
     @verifies PPL-SPEC-000868
     @verifies PPL-SPEC-000869
     @verifies PPL-SPEC-000870 */
  ~Request() override {
    ++destroyed;
  }
};

/*!
  @verifies PPL-SPEC-000869
  @verifies PPL-SPEC-000870
*/
Request* publish = nullptr;
/*!
  @verifies PPL-SPEC-000869
  @verifies PPL-SPEC-000870
*/
bool clear_request = false;
/*!
  @verifies PPL-SPEC-000869
  @verifies PPL-SPEC-000870
*/
bool fail_hook = false;

/*!
  @verifies PPL-SPEC-000869
  @verifies PPL-SPEC-000870
*/
void
checkpoint_hook() {
  event(1);
  if (clear_request) {
    abandon_expensive_computations = nullptr;
  } else if (publish) {
    abandon_expensive_computations = publish;
  }
  if (fail_hook) {
    throw Failure{77};
  }
}

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000864 Checks complete representability boundaries
   against exact shifted integers and preservation of current/hook state.
*/
bool
scaled_deltas_match_arbitrary_precision_shifts() {
  static_assert(std::is_same<Weight, unsigned long long>::value);
  static_assert(std::is_same<Delta, unsigned long long>::value);
  static_assert(std::is_same<decltype(Traits::get()), const Weight&>::value);
  State state;
  Traits::weight = 19;
  Traits::check_function = notification;
  const Weight& borrowed = Traits::get();
  if (&borrowed != &Traits::weight || borrowed != 19) {
    return false;
  }
  Traits::weight = 23;
  if (borrowed != 23) {
    return false;
  }
  const unsigned long largest = std::numeric_limits<unsigned long>::max();
  for (unsigned long unscaled :
       {0UL, 1UL, 2UL, 3UL, 7UL, largest / 2, largest}) {
    for (unsigned scale = 0; scale <= bits + 1; ++scale) {
      const mpz_class expected = mpz_class(unscaled) << scale;
      const bool representable = expected < modulus();
      bool caught = false;
      Delta result = 0;
      try {
        result = Traits::compute_delta(unscaled, scale);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (caught == representable ||
          (!caught && integer(result) != expected) || borrowed != 23 ||
          Traits::check_function != notification) {
        return false;
      }
    }
  }
  if (Traits::compute_delta(0, std::numeric_limits<unsigned>::max()) != 0) {
    return false;
  }
  bool rejected = false;
  try {
    (void)Traits::compute_delta(1, std::numeric_limits<unsigned>::max());
  } catch (const std::invalid_argument&) {
    rejected = true;
  }
  return rejected && borrowed == 23 && Traits::check_function == notification;
}

/*! @verifies PPL-SPEC-000863
    @verifies PPL-SPEC-000865 Checks exact modular sums, preserved operands
   and output/delta/current aliases including wraparound.
*/
bool
threshold_conversion_preserves_modular_alias_meaning() {
  State state;
  used = 0;
  Traits::check_function = notification;
  for (Weight current :
       {0ULL, 1ULL, 7ULL, maximum / 2, maximum - 1, maximum}) {
    for (Weight delta :
         {0ULL, 1ULL, 3ULL, maximum / 2, maximum - 1, maximum}) {
      const Weight expected =
        native_modulo(integer(current) + integer(delta));
      Traits::weight = current;
      Delta increment = delta;
      Weight out = 91;
      Traits::from_delta(out, increment);
      if (out != expected || increment != delta ||
          Traits::weight != current) {
        return false;
      }
      Traits::from_delta(increment, increment);
      if (increment != expected || Traits::weight != current) {
        return false;
      }
      increment = delta;
      Traits::from_delta(Traits::weight, increment);
      if (Traits::weight != expected || increment != delta) {
        return false;
      }
      Traits::weight = current;
      Traits::from_delta(Traits::weight, Traits::weight);
      if (Traits::weight != native_modulo(integer(current) * 2)) {
        return false;
      }
    }
  }
  return used == 0 && Traits::check_function == notification;
}

/*! @verifies PPL-SPEC-000866 Checks distinct values, exact half-range
 * ambiguity and wrapping modular-distance boundaries independently of native
 * subtraction.
 */
bool
distinct_weight_order_uses_modular_distance() {
  State state;
  const Weight half = Weight(1) << (bits - 1);
  for (Weight a : {0ULL, 1ULL, 7ULL, half - 1, half, maximum - 1, maximum}) {
    for (Weight distance :
         {1ULL, 2ULL, half - 1, half, half + 1, maximum - 1, maximum}) {
      const Weight b = native_modulo(integer(a) + integer(distance));
      const bool expected = integer(distance) < integer(half);
      const Weight old_a = a, old_b = b;
      if (Traits::less_than(a, b) != expected || a != old_a || b != old_b) {
        return false;
      }
    }
  }
  return Traits::weight == 0 && Traits::check_function == nullptr;
}

/*! @verifies PPL-SPEC-000867 Checks normal direct/product increments against
 * modular arithmetic, each argument evaluation count and no implicit
 * notification.
 */
bool
instrumentation_adds_weights_without_dispatch() {
#if PPL_PROFILE_ADD_WEIGHT
  return true;
#else
  State state;
  used = 0;
  Traits::check_function = notification;
  for (Weight initial : {0ULL, 7ULL, maximum - 2, maximum}) {
    for (Weight a : {0ULL, 1ULL, 3ULL, maximum / 2, maximum}) {
      for (Weight b : {0ULL, 1ULL, 5ULL, maximum / 2, maximum}) {
        Traits::weight = initial;
        WEIGHT_BEGIN();
        if (Traits::weight != initial) {
          return false;
        }
        unsigned first_calls = 0, second_calls = 0;
        WEIGHT_ADD((++first_calls, a));
        const Weight first_sum = native_modulo(integer(initial) + integer(a));
        if (first_calls != 1 || Traits::weight != first_sum) {
          return false;
        }
        WEIGHT_ADD_MUL((++first_calls, a), (++second_calls, b));
        const Weight expected =
          native_modulo(integer(first_sum) + integer(a) * integer(b));
        if (first_calls != 2 || second_calls != 1 ||
            Traits::weight != expected || used) {
          return false;
        }
      }
    }
  }
  Traits::weight = 10;
  {
    Threshold_Watcher<Traits> watcher(Delta(3), notification);
    WEIGHT_ADD(2);
    if (Traits::weight != 12 || used) {
      return false;
    }
    maybe_abandon();
    if (used || !Traits::check_function) {
      return false;
    }
    WEIGHT_ADD_MUL(1, 2);
    if (Traits::weight != 14 || used) {
      return false;
    }
    maybe_abandon();
    if (used != 1 || Traits::check_function) {
      return false;
    }
  }
  return used == 1 && !Traits::check_function;
#endif
}

/*! @verifies PPL-SPEC-000869
    @verifies PPL-SPEC-000870 Checks null/present hook/request ordering,
   borrowed persistent requests, serial publication/clearing, exception
   identity and virtual deletion.
*/
bool
checkpoints_observe_current_requests_after_weight_hooks() {
  Request first(2), second(3);
  State state;
  used = 0;
  publish = nullptr;
  clear_request = fail_hook = false;
  maybe_abandon();
  if (used) {
    return false;
  }
  Traits::check_function = checkpoint_hook;
  maybe_abandon();
  if (used != 1 || events[0] != 1) {
    return false;
  }
  used = 0;
  Traits::check_function = nullptr;
  abandon_expensive_computations = &first;
  maybe_abandon();
  maybe_abandon();
  if (used != 2 || events[0] != 2 || events[1] != 2 || first.calls != 2 ||
      abandon_expensive_computations != &first) {
    return false;
  }
  used = 0;
  Traits::check_function = checkpoint_hook;
  maybe_abandon();
  if (used != 2 || events[0] != 1 || events[1] != 2) {
    return false;
  }
  used = 0;
  publish = &second;
  maybe_abandon();
  if (used != 2 || events[0] != 1 || events[1] != 3 ||
      abandon_expensive_computations != &second) {
    return false;
  }
  used = 0;
  publish = nullptr;
  clear_request = true;
  maybe_abandon();
  if (used != 1 || events[0] != 1 || abandon_expensive_computations) {
    return false;
  }
  clear_request = false;
  abandon_expensive_computations = &first;
  used = 0;
  fail_hook = true;
  bool caught = false;
  const unsigned previous = first.calls;
  try {
    maybe_abandon();
  } catch (const Failure& f) {
    caught = f.identity == 77;
  }
  fail_hook = false;
  if (!caught || used != 1 || events[0] != 1 || first.calls != previous ||
      abandon_expensive_computations != &first) {
    return false;
  }
  used = 0;
  Traits::check_function = nullptr;
  first.fails = true;
  caught = false;
  try {
    maybe_abandon();
  } catch (const Failure& f) {
    caught = f.identity == 2;
  }
  if (!caught || used != 1 || events[0] != 2 || first.calls != previous + 1 ||
      abandon_expensive_computations != &first) {
    return false;
  }
  first.fails = false;
  maybe_abandon();
  if (first.calls != previous + 2 ||
      abandon_expensive_computations != &first) {
    return false;
  }
  abandon_expensive_computations = nullptr;
  const unsigned before = Request::destroyed;
  Throwable* owned = new Request(4);
  delete owned;
  return Request::destroyed == before + 1;
}

/*! @verifies PPL-SPEC-000867
    @verifies PPL-SPEC-000868
    @verifies PPL-SPEC-000870 Checks nested assertion scopes suppress
   weight-expression side effects and both notification mechanisms, including
   exception unwinding.
*/
bool
assertion_scopes_suppress_instrumentation_and_abandonment() {
  // ppl_header.hh restores caller NDEBUG; use the configured library
  // assertion API.
#ifndef PPL_NDEBUG
  Request request(2);
  State state;
  used = 0;
  publish = nullptr;
  clear_request = fail_hook = false;
  abandon_expensive_computations = &request;
  Traits::check_function = checkpoint_hook;
  Traits::weight = 19;
  unsigned effects = 0, factors = 0;
  if (In_Assert::asserting()) {
    return false;
  }
  try {
    In_Assert outer;
    if (!In_Assert::asserting()) {
      return false;
    }
    WEIGHT_ADD((++effects, 3));
    WEIGHT_ADD_MUL((++effects, 2), (++factors, 7));
    maybe_abandon();
    {
      In_Assert inner;
      if (!In_Assert::asserting()) {
        return false;
      }
      WEIGHT_ADD((++effects, 1));
      maybe_abandon();
    }
    if (!In_Assert::asserting() || effects || factors || used ||
        Traits::weight != 19 || request.calls) {
      return false;
    }
    throw Failure{91};
  } catch (const Failure& failure) {
    if (failure.identity != 91) {
      return false;
    }
  }
  if (In_Assert::asserting() || effects || factors || used ||
      Traits::weight != 19) {
    return false;
  }
  maybe_abandon();
  return used == 2 && events[0] == 1 && events[1] == 2 && request.calls == 1;
#else
  return true;
#endif // !defined(PPL_NDEBUG)
}

/*! @verifies PPL-SPEC-000867
    @verifies PPL-SPEC-000868 Checks unparenthesized expression arguments as
    values, exact modular additions and nested assertion-scope suppression. */
bool
product_instrumentation_uses_argument_values() {
#if PPL_PROFILE_ADD_WEIGHT
  return true;
#else
  State state;
  used = 0;
  Traits::check_function = notification;
  for (Weight initial : {0ULL, 7ULL, maximum - 2}) {
    const auto expected = [&](unsigned increment) {
      return Traits::weight == native_modulo(integer(initial) + increment) &&
             used == 0 && Traits::check_function == notification;
    };
    Traits::weight = initial;
    WEIGHT_ADD_MUL(2, 3);
    if (!expected(6)) {
      return false;
    }
    Traits::weight = initial;
    WEIGHT_ADD_MUL(2 + 3, 5);
    if (!expected(25)) {
      return false;
    }
    Traits::weight = initial;
    WEIGHT_ADD_MUL(5, 2 + 3);
    if (!expected(25)) {
      return false;
    }
    Traits::weight = initial;
    WEIGHT_ADD_MUL(2 + 3, 4 + 5);
    if (!expected(45)) {
      return false;
    }
    Traits::weight = initial;
    WEIGHT_ADD_MUL(2 + 3, 0);
    if (!expected(0)) {
      return false;
    }
    Traits::weight = initial;
    WEIGHT_ADD_MUL(1 << 2, 3);
    if (!expected(12)) {
      return false;
    }
  }
#ifndef PPL_NDEBUG
  Traits::weight = 19;
  {
    In_Assert outer;
    WEIGHT_ADD_MUL(2 + 3, 4 + 5);
    {
      In_Assert inner;
      WEIGHT_ADD_MUL(1 << 2, 3);
    }
    if (!In_Assert::asserting() || Traits::weight != 19 || used != 0) {
      return false;
    }
  }
  if (In_Assert::asserting() || Traits::weight != 19 || used != 0) {
    return false;
  }
#endif // !defined(PPL_NDEBUG)
  return Traits::check_function == notification;
#endif
}

/*! @verifies PPL-SPEC-000866 Checks equal weights and modular half-window
    boundaries against an independent arbitrary-precision strict-distance
   oracle. */
bool
equal_weight_order_is_strict() {
  State state;
  const Weight half = Weight(1) << (bits - 1);
  for (Weight a : {0ULL, 1ULL, 7ULL, half - 1, half, maximum - 1, maximum}) {
    for (Weight distance : {0ULL, 1ULL, half - 1, half, half + 1, maximum}) {
      const Weight b = native_modulo(integer(a) + integer(distance));
      const mpz_class d = (integer(b) - integer(a) + modulus()) % modulus();
      const bool expected = d > 0 && d < integer(half);
      if (Traits::less_than(a, b) != expected || Traits::less_than(a, a) ||
          Traits::weight != 0 || Traits::check_function != nullptr) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000866
*/
void
first_equal_deadline() {
  event(11);
}

/*!
  @verifies PPL-SPEC-000866
*/
void
second_equal_deadline() {
  event(12);
}

/*! @verifies PPL-SPEC-000866 Checks zero-delay refusal, equal-deadline
    multiplicity and exact-deadline dispatch within an admitted circular
   window. */
bool
equal_deadlines_expire_at_the_reached_weight() {
  State state;
  for (Weight start : {Weight(0), maximum - 1}) {
    Traits::weight = start;
    used = 0;
    bool rejected = false;
    try {
      Threshold_Watcher<Traits> invalid(Delta(0), first_equal_deadline);
    } catch (const std::invalid_argument&) {
      rejected = true;
    }
    if (!rejected || Traits::check_function != nullptr || used != 0) {
      return false;
    }
    {
      Threshold_Watcher<Traits> first(Delta(3), first_equal_deadline);
      Threshold_Watcher<Traits> second(Delta(3), second_equal_deadline);
      Traits::weight = native_modulo(integer(start) + 2);
      maybe_abandon();
      if (used != 0 || Traits::check_function == nullptr) {
        return false;
      }
      Traits::weight = native_modulo(integer(start) + 3);
      maybe_abandon();
      if (used != 2 || Traits::check_function != nullptr ||
          !((events[0] == 11 && events[1] == 12) ||
            (events[0] == 12 && events[1] == 11))) {
        return false;
      }
      maybe_abandon();
      if (used != 2) {
        return false;
      }
    }
    if (Traits::weight != native_modulo(integer(start) + 3) ||
        Traits::check_function != nullptr) {
      return false;
    }
  }
  return true;
}


#ifdef PPL_THREAD_SAFE
thread_local unsigned independent_calls = 0;
void count_independent_expiry() { ++independent_calls; }

/*! @verifies PPL-SPEC-000862
 * @verifies PPL-SPEC-000863 Checks concurrent owner-local queues, counters,
 * cancellation and hooks without serializing PPL work between threads. */
bool concurrent_weightwatch_queues_are_independent() {
  std::barrier phase(2);
  bool passed[2] = {true, true};
  std::thread workers[2];
  for (unsigned id = 0; id < 2; ++id) {
    workers[id] = std::thread(make_threadable([&, id] {
      for (unsigned round = 0; round < 32; ++round) {
        Traits::weight = 0;
        independent_calls = 0;
        {
          Threshold_Watcher<Traits> outer(Delta(7), count_independent_expiry);
          {
            Threshold_Watcher<Traits> inner(Delta(2), count_independent_expiry);
            phase.arrive_and_wait();
            // Thread zero cancels its inner event; the other expires it.
            if (id != 0) {
              Traits::weight = 2;
              maybe_abandon();
              passed[id] = passed[id] && independent_calls == 1;
            }
          }
          phase.arrive_and_wait();
          Traits::weight = 7;
          maybe_abandon();
          passed[id] = passed[id] && independent_calls == id + 1
            && Traits::check_function == nullptr;
          phase.arrive_and_wait();
        }
        passed[id] = passed[id] && Traits::check_function == nullptr
          && abandon_expensive_computations == nullptr;
      }
    }));
  }
  for (auto& worker : workers) worker.join();
  return passed[0] && passed[1];
}
#endif // defined(PPL_THREAD_SAFE)

} // namespace

BEGIN_MAIN
DO_TEST(scaled_deltas_match_arbitrary_precision_shifts);
DO_TEST(threshold_conversion_preserves_modular_alias_meaning);
DO_TEST(distinct_weight_order_uses_modular_distance);
DO_TEST(instrumentation_adds_weights_without_dispatch);
DO_TEST(checkpoints_observe_current_requests_after_weight_hooks);
DO_TEST(assertion_scopes_suppress_instrumentation_and_abandonment);
DO_TEST(product_instrumentation_uses_argument_values);
DO_TEST(equal_weight_order_is_strict);
DO_TEST(equal_deadlines_expire_at_the_reached_weight);
#ifdef PPL_THREAD_SAFE
DO_TEST(concurrent_weightwatch_queues_are_independent);
#endif
END_MAIN
