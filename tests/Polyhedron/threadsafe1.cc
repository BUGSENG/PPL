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
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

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

// Copies of model made by the copy constructor, by assignment, from const
// disjunct views and of one disjunct must own their disjuncts; two workers
// query or refine only their own copies, against references computed first.
template <typename PSET>
bool
copy_paths_stay_independent(const Pointset_Powerset<PSET>& model) {
  using Powerset = Pointset_Powerset<PSET>;
  using Disjunct = typename Powerset::value_type;
  const dimension_type dim = model.space_dimension();
  // References, computed on private copies before any worker starts.
  const auto queries = [](const Powerset& value) {
    std::ostringstream out;
    value.omega_reduce();
    out << value.size() << value.is_empty() << value.is_bounded()
        << value.contains(value) << value.OK()
        << value.relation_with(Variable(0) >= 3)
             .implies(Poly_Con_Relation::is_included());
    for (const auto& disjunct : value) {
      out << disjunct.pointset().affine_dimension()
          << disjunct.pointset().minimized_constraints().empty();
    }
    return out.str();
  };
  const auto refine = [](Powerset& value) {
    value.refine_with_constraint(Variable(0) >= 1);
    value.refine_with_constraint(Variable(1) <= 9);
  };
  std::string expected;
  std::string expected_refined;
  {
    const Powerset reference(model);
    expected = queries(reference);
    Powerset refined(model);
    refine(refined);
    expected_refined = queries(refined);
  }
  // The copies under test; their disjuncts are still unminimized.
  const Powerset by_copy(model);
  Powerset by_assignment(dim, EMPTY);
  by_assignment = model;
  Powerset by_views(dim, EMPTY);
  for (const auto& disjunct : model) {
    by_views.add_disjunct(disjunct.pointset());
  }
  const Disjunct first_disjunct(*model.begin());
  const std::vector<const Powerset*> copies
    = { &model, &by_copy, &by_assignment, &by_views };
  std::set<const PSET*> seen;
  std::size_t views = 0;
  for (const Powerset* value : copies) {
    for (const auto& disjunct : *value) {
      seen.insert(&disjunct.pointset());
      ++views;
    }
  }
  seen.insert(&first_disjunct.pointset());
  if (seen.size() != views + 1) {
    return false;
  }
  bool first_ok = false;
  bool second_ok = false;
  std::barrier ready(2);
  std::thread first([&] {
    Thread_Init thread;
    ready.arrive_and_wait();
    first_ok = queries(by_copy) == expected
      && queries(by_views) == expected
      && !first_disjunct.is_bottom() && first_disjunct.OK();
  });
  std::thread second([&] {
    Thread_Init thread;
    ready.arrive_and_wait();
    refine(by_assignment);
    second_ok = queries(by_assignment) == expected_refined;
  });
  first.join();
  second.join();
  return first_ok && second_ok && model.OK() && by_copy == model
    && by_views == model && queries(model) == expected;
}

template <typename PSET>
Pointset_Powerset<PSET>
copy_paths_model() {
  // Unminimized disjuncts with redundant rows, plus a duplicate disjunct.
  // (Grids keep only the equality; their caches are still exercised.)
  const dimension_type dim = 3;
  Pointset_Powerset<PSET> model(dim, EMPTY);
  for (int k = 0; k < 3; ++k) {
    PSET disjunct(dim);
    for (dimension_type i = 0; i < dim; ++i) {
      const Variable v(i);
      disjunct.refine_with_constraint(v >= 2*k);
      disjunct.refine_with_constraint(v <= 2*k + 1 + static_cast<int>(i));
      disjunct.refine_with_constraint(v <= 2*k + 20);
    }
    disjunct.refine_with_constraint(Variable(0) - Variable(1) <= 1);
    disjunct.refine_with_constraint(Variable(2) == k + 2);
    model.add_disjunct(disjunct);
  }
  model.add_disjunct(model.begin()->pointset());
  return model;
}

/*!
  Every copy path of every powerset kind gives an independent value in a
  thread-safe build: the copies share no disjunct, and concurrent queries and
  refinements of separate copies agree with sequentially computed results.

  @verifies PPL-SPEC-001388
*/
bool
concurrent_copy_paths_of_powerset_kinds_stay_independent() {
  return copy_paths_stay_independent(copy_paths_model<C_Polyhedron>())
    && copy_paths_stay_independent(copy_paths_model<NNC_Polyhedron>())
    && copy_paths_stay_independent(copy_paths_model<BD_Shape<mpq_class>>())
    && copy_paths_stay_independent(copy_paths_model<Octagonal_Shape<mpq_class>>())
    && copy_paths_stay_independent(copy_paths_model<Rational_Box>())
    && copy_paths_stay_independent(copy_paths_model<Grid>());
}

} // namespace

BEGIN_MAIN
  DO_TEST(concurrent_manual_thread_initialization_preserves_polyhedra);
  DO_TEST(concurrent_make_threadable_preserves_polyhedra);
  DO_TEST(concurrent_detachment_preserves_copied_pointsets);
  DO_TEST(concurrent_queries_preserve_copied_pointset_powersets);
  DO_TEST(concurrent_copy_paths_of_powerset_kinds_stay_independent);
#if !defined(NDEBUG) || !PPL_PROFILE_ADD_WEIGHT
  DO_TEST(weight_accounting_is_thread_local);
#endif
#ifndef NDEBUG
  DO_TEST(assertion_guard_is_thread_local);
  DO_TEST(nested_assertion_unwinding_restores_weight_accounting);
#endif
END_MAIN
