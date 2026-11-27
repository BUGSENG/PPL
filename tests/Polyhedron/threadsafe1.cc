/* Tests library thread safety.
   Copyright (C) 2014-2016 Enea Zaffanella <enea.zaffanella@unipr.it>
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
#include <barrier>
#include <future>
#include <thread>

namespace {

C_Polyhedron
build_polyhedron() {
  const dimension_type space_dim = 10;
  C_Polyhedron ph(space_dim, UNIVERSE);
  for (dimension_type i = 0; i < space_dim; ++i) {
    ph.add_constraint(Variable(i) >= 0);
    ph.add_constraint(Variable(i) <= 1);
  }
  return ph;
}

// The work to be done in a separate thread.
void
compute_image(C_Polyhedron* ph) {
  ph->affine_image(Variable(0), Linear_Expression(5));
}

void
concurrent_manual_thread_initialization_preserves_polyhedra_aux(C_Polyhedron* ph) {
  // Perform thread initialization (and finalization on exit).
  Parma_Polyhedra_Library::Thread_Init thread_init;
  compute_image(ph);
}

bool
concurrent_manual_thread_initialization_preserves_polyhedra() {
  C_Polyhedron ph1 = build_polyhedron();
  C_Polyhedron ph2(ph1);
  C_Polyhedron ph3(ph1);
  C_Polyhedron ph4(ph1);

  std::thread t1(concurrent_manual_thread_initialization_preserves_polyhedra_aux, &ph1);
  std::thread t2(concurrent_manual_thread_initialization_preserves_polyhedra_aux, &ph2);
  std::thread t3(concurrent_manual_thread_initialization_preserves_polyhedra_aux, &ph3);
  std::thread t4(concurrent_manual_thread_initialization_preserves_polyhedra_aux, &ph4);
  t1.join();
  t2.join();
  t3.join();
  t4.join();
  const bool ok = (ph1 == ph2) && (ph2 == ph3) && (ph3 == ph4);
  return ok;
}

// Same as concurrent_manual_thread_initialization_preserves_polyhedra, but using make_threadable helper.
bool
concurrent_make_threadable_preserves_polyhedra() {
  C_Polyhedron ph1 = build_polyhedron();
  C_Polyhedron ph2(ph1);
  C_Polyhedron ph3(ph1);
  C_Polyhedron ph4(ph1);

  std::thread t1(make_threadable(compute_image), &ph1);
  std::thread t2(make_threadable(compute_image), &ph2);
  std::thread t3(make_threadable(compute_image), &ph3);
  std::thread t4(make_threadable(compute_image), &ph4);
  t1.join();
  t2.join();
  t3.join();
  t4.join();
  const bool ok = (ph1 == ph2) && (ph2 == ph3) && (ph3 == ph4);
  return ok;
}

#if !defined(NDEBUG) || !PPL_PROFILE_ADD_WEIGHT

// Another thread's work must not change the calling thread's weight.
bool
weight_accounting_is_thread_local() {
  const Weightwatch_Traits::Threshold before = Weightwatch_Traits::get();
  std::future<bool> worker = std::async(std::launch::async, []() {
    Thread_Init thread_init;
    const Weightwatch_Traits::Threshold start = Weightwatch_Traits::get();
    WEIGHT_ADD(5);
    WEIGHT_ADD_MUL(3, 4);
    return Weightwatch_Traits::get() == start + 17;
  });
  const bool worker_ok = worker.get();
  const bool isolated = Weightwatch_Traits::get() == before;
  const Weightwatch_Traits::Threshold start = Weightwatch_Traits::get();
  WEIGHT_ADD(7);
  return worker_ok && isolated && Weightwatch_Traits::get() == start + 7;
}

#endif // !defined(NDEBUG) || !PPL_PROFILE_ADD_WEIGHT

#ifndef NDEBUG

// Always unblock the worker before destruction of its async future, also
// when waiting for readiness propagates an initialization exception.
class Release_Worker {
public:
  explicit Release_Worker(std::promise<void>& release) : release_(release) {
  }
  ~Release_Worker() {
    release_.set_value();
  }
  Release_Worker(const Release_Worker&) = delete;
  Release_Worker& operator=(const Release_Worker&) = delete;
private:
  std::promise<void>& release_;
};

// An assertion in another thread must not suppress ordinary accounting.
bool
assertion_guard_is_thread_local() {
  std::promise<void> entered;
  std::future<void> ready = entered.get_future();
  std::promise<void> release;
  std::future<void> released = release.get_future();
  std::future<bool> worker = std::async(std::launch::async,
    [notify_ready = std::move(entered),
     wait_release = std::move(released)]() mutable {
      std::promise<void> notify(std::move(notify_ready));
      Thread_Init thread_init;
      const Weightwatch_Traits::Threshold before = Weightwatch_Traits::get();
      In_Assert guard;
      notify.set_value();
      wait_release.wait();
      WEIGHT_ADD(13);
      return In_Assert::asserting() && Weightwatch_Traits::get() == before;
    });
  bool isolated;
  {
    Release_Worker release_worker(release);
    ready.get();
    const Weightwatch_Traits::Threshold before = Weightwatch_Traits::get();
    const bool outside_assertion = !In_Assert::asserting();
    WEIGHT_ADD(11);
    isolated = outside_assertion && Weightwatch_Traits::get() == before + 11;
  }
  const bool worker_ok = worker.get();
  return isolated && worker_ok && !In_Assert::asserting();
}

// Nested assertion guards and exception unwinding must restore accounting.
bool
nested_assertion_unwinding_restores_weight_accounting() {
  const Weightwatch_Traits::Threshold before = Weightwatch_Traits::get();
  bool ok = !In_Assert::asserting();
  {
    In_Assert outer;
    ok = In_Assert::asserting() && ok;
    WEIGHT_ADD(5);
    {
      In_Assert inner;
      WEIGHT_ADD_MUL(3, 4);
      ok = In_Assert::asserting() && Weightwatch_Traits::get() == before && ok;
    }
    WEIGHT_ADD(7);
    ok = In_Assert::asserting() && Weightwatch_Traits::get() == before && ok;
  }
  ok = !In_Assert::asserting() && Weightwatch_Traits::get() == before && ok;

  struct Assertion_Exception {
  };
  try {
    In_Assert outer;
    In_Assert inner;
    WEIGHT_ADD(17);
    throw Assertion_Exception();
  }
  catch (const Assertion_Exception&) {
  }
  ok = !In_Assert::asserting() && Weightwatch_Traits::get() == before && ok;
  WEIGHT_ADD_MUL(2, 3);
  return ok && Weightwatch_Traits::get() == before + 6;
}

#endif // !defined(NDEBUG)

/*!
  @verifies PPL-SPEC-001388
*/
bool
concurrent_detachment_preserves_copied_pointsets() {
  Determinate<C_Polyhedron> first(build_polyhedron());
  Determinate<C_Polyhedron> second(first);
  std::barrier ready(2);
  const auto restrict = [&ready](Determinate<C_Polyhedron>& value, int bound) {
    Thread_Init thread;
    ready.arrive_and_wait();
    value.pointset().add_constraint(Variable(0) == bound);
  };
  std::thread low(restrict, std::ref(first), 0);
  std::thread high(restrict, std::ref(second), 1);
  low.join();
  high.join();
  C_Polyhedron expected_low = build_polyhedron();
  C_Polyhedron expected_high(expected_low);
  expected_low.add_constraint(Variable(0) == 0);
  expected_high.add_constraint(Variable(0) == 1);
  return first.pointset() == expected_low && second.pointset() == expected_high;
}

/*!
  Two readers query separate copies without forcing either copy to detach.
  The generator queries update caches of constraint-built disjuncts.

  @verifies PPL-SPEC-001388
*/
bool
concurrent_queries_preserve_copied_pointset_powersets() {
  using Powerset = Pointset_Powerset<C_Polyhedron>;
  const dimension_type dim = 3;
  Powerset source(dim, EMPTY);
  for (int i = 0; i < 3; ++i) {
    C_Polyhedron disjunct(dim);
    for (dimension_type j = 0; j < dim; ++j) {
      const Variable v(j);
      disjunct.add_constraint(v >= 3*i);
      disjunct.add_constraint(v <= 3*i + 1 + static_cast<int>(j));
    }
    source.add_disjunct(disjunct);
  }

  const Powerset copy(source);
  Powerset assigned(dim, EMPTY);
  assigned.add_disjunct(C_Polyhedron(dim));
  assigned = source;
  const Powerset& assigned_copy = assigned;
  if (copy.size() != source.size() || assigned_copy.size() != source.size()) {
    return false;
  }
  // Check both copy paths before any cache access can race.
  auto first_disjunct = copy.begin();
  auto second_disjunct = assigned_copy.begin();
  for (const auto& original : std::as_const(source)) {
    const auto* first = &first_disjunct->pointset();
    const auto* second = &second_disjunct->pointset();
    if (first == second || first == &original.pointset()
        || second == &original.pointset()) {
      return false;
    }
    ++first_disjunct;
    ++second_disjunct;
  }

  bool copy_ok = false;
  bool assignment_ok = false;
  std::barrier ready(2);
  const auto query = [&ready](const Powerset& value, bool& result) {
    Thread_Init thread;
    ready.arrive_and_wait();
    for (const auto& disjunct : value) {
      if (disjunct.pointset().minimized_generators().empty()) {
        return;
      }
    }
    result = !value.is_empty() && value.OK();
  };
  std::thread first(query, std::cref(copy), std::ref(copy_ok));
  std::thread second(query, std::cref(assigned_copy), std::ref(assignment_ok));
  first.join();
  second.join();
  return copy_ok && assignment_ok && source.OK()
    && copy == source && assigned_copy == source;
}

} // namespace

BEGIN_MAIN
  DO_TEST(concurrent_manual_thread_initialization_preserves_polyhedra);
  DO_TEST(concurrent_make_threadable_preserves_polyhedra);
  DO_TEST(concurrent_detachment_preserves_copied_pointsets);
  DO_TEST(concurrent_queries_preserve_copied_pointset_powersets);
#if !defined(NDEBUG) || !PPL_PROFILE_ADD_WEIGHT
  DO_TEST(weight_accounting_is_thread_local);
#endif
#ifndef NDEBUG
  DO_TEST(assertion_guard_is_thread_local);
  DO_TEST(nested_assertion_unwinding_restores_weight_accounting);
#endif
END_MAIN
