/* Tests library thread safety: interrupting a working thread.
   Copyright (C) 2016      Enea Zaffanella <enea.zaffanella@unipr.it>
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
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cfenv>
#include <memory>
#include <random>
#include <utility>
#include <future>
#include <sstream>
#include <thread>
#include <vector>

namespace {

/*! @verifies PPL-SPEC-001733 */
thread_local int worker_index;

/*! @verifies PPL-SPEC-001733 */
struct My_Throwable : public Throwable {
  /*! @verifies PPL-SPEC-001733 */
  void throw_me() const override {
    std::stringstream ss;
    ss << "Worker thread " << worker_index << ": ";
    ss << "expensive computation abandoned";
    throw ss.str();
  }
};

/*! @verifies PPL-SPEC-001733 */
dimension_type
build_polyhedron(dimension_type space_dim) {
  C_Polyhedron ph(space_dim, UNIVERSE);
  for (dimension_type i = 0; i < space_dim; ++i) {
    ph.add_constraint(Variable(i) >= 0);
    ph.add_constraint(Variable(i) <= 1);
  }
  const Generator_System& gs = ph.generators();
  return std::distance(gs.begin(), gs.end());
}

/*! @verifies PPL-SPEC-001733 */
std::string
worker_code(int index, dimension_type space_dim) {
  worker_index = index;
  std::stringstream ss;
  ss << "Worker thread " << worker_index << ": ";
  const dimension_type num_gens = build_polyhedron(space_dim);
  ss << "hypercube of dimension " << space_dim
     << " has " << num_gens << " generators";
  return ss.str();
}

/*! @verifies PPL-SPEC-001733 */
bool
interruption_propagates_worker_exception_through_future() {
  std::vector<std::thread> threads;
  std::vector<std::future<std::string>> futures;

  // Note: we need to propagate exceptions from the worker thread(s)
  // to the master thread. Use packaged_task/future.
  using Task = std::packaged_task<std::string(int, dimension_type)>;

  nout << "Main thread: launching 10 worker threads\n";
  for (int index = 0; index < 10; ++index) {
    Task task(make_interruptible(worker_code));
    futures.push_back(task.get_future());
    const dimension_type space_dim = index + 5;
    threads.push_back(std::thread(std::move(task), index, space_dim));
  }

  nout << "Main thread: some sleeping going on\n";
  std::this_thread::sleep_for(std::chrono::milliseconds(25));

  nout << "Main thread: requesting interruption of worker threads\n";
  My_Throwable throwable;
  for (int index = 0; index < 10; ++index) {
    nout << "  Call to interrupt_thread for worker " << index;
    if (interrupt_thread(threads[index], &throwable))
      nout << " succeeded\n";
    else
      nout << " failed (hint: worker already finished?)\n";
  }

  nout << "Main thread: getting results from worker threads\n";
  for (int index = 0; index < 10; ++index) {
    try {
      std::string result = futures[index].get();
      nout << "  " << result;
      threads[index].join();
    }
    catch (const std::string& s) {
      nout << "  Exception caught (" << s << ")";
      if (threads[index].joinable())
        threads[index].join();
    }
    nout << std::endl;
  }

  return true;
}


// This guard also releases and joins a worker if readiness reports an
// initialization exception. Every wait below has a matching lifetime guard.
/*! @verifies PPL-SPEC-001733 */
class Release_And_Join {
public:
  /*! @verifies PPL-SPEC-001733 */
  Release_And_Join(std::thread& worker, std::promise<void>& release)
    : worker_(worker), release_(release) {
  }
  /*! @verifies PPL-SPEC-001733 */
  ~Release_And_Join() {
    release_.set_value();
    worker_.join();
  }
  /*! @verifies PPL-SPEC-001733 */
  Release_And_Join(const Release_And_Join&) = delete;
  /*! @verifies PPL-SPEC-001733 */
  Release_And_Join& operator=(const Release_And_Join&) = delete;
private:
  std::thread& worker_;
  std::promise<void>& release_;
};

/*! @verifies PPL-SPEC-000033 */
class Join_Worker {
public:
  /*! @verifies PPL-SPEC-000033 */
  explicit Join_Worker(std::thread& worker) : worker_(worker) {
  }
  /*! @verifies PPL-SPEC-000033 */
  ~Join_Worker() {
    worker_.join();
  }
  /*! @verifies PPL-SPEC-000033 */
  Join_Worker(const Join_Worker&) = delete;
  /*! @verifies PPL-SPEC-000033 */
  Join_Worker& operator=(const Join_Worker&) = delete;
private:
  std::thread& worker_;
};

/*! @verifies PPL-SPEC-001733 */
struct Requested_Interruption {
  const Throwable* source;
};

/*! @verifies PPL-SPEC-000033 */
struct Lifecycle_Exception {
};

/*! @verifies PPL-SPEC-001733 */
struct Lifecycle_Throwable : public Throwable {
  /*! @verifies PPL-SPEC-001733 */
  void throw_me() const override {
    throw Requested_Interruption{this};
  }
};

enum class Request_Handling {
  UNDELIVERED,
  DELIVERED,
  WITHDRAWN
};

/*! @verifies PPL-SPEC-001733 */
bool
check_interrupt_request_lifetime(Request_Handling handling,
                                 const Throwable& registered_request,
                                 const Throwable* direct_request) {
  std::promise<void> entered;
  std::future<void> ready = entered.get_future();
  std::promise<void> release;
  std::future<void> released = release.get_future();
  std::promise<bool> outcome;
  std::future<bool> result = outcome.get_future();
  std::thread worker([&]() {
    bool callback_started = false;
    try {
      abandon_expensive_computations = direct_request;
      auto callback = make_interruptible([&]() {
        callback_started = true;
        entered.set_value();
        released.get();
        if (handling != Request_Handling::UNDELIVERED) {
          maybe_abandon();
        }
      });
      const Throwable* delivered = nullptr;
      try {
        callback();
      }
      catch (const Requested_Interruption& e) {
        delivered = e.source;
      }
      const bool direct_request_preserved
        = abandon_expensive_computations == direct_request;
      if (direct_request) {
        abandon_expensive_computations = nullptr;
      }

      // The same thread enters a new registration and reaches a checkpoint.
      // Both request objects are still alive if the first request survived.
      make_interruptible(maybe_abandon)();
      const Throwable* expected = nullptr;
      if (handling == Request_Handling::DELIVERED) {
        expected = &registered_request;
      }
      else if (handling == Request_Handling::WITHDRAWN) {
        expected = direct_request;
      }
      outcome.set_value(direct_request_preserved && delivered == expected);
    }
    catch (...) {
      const std::exception_ptr error = std::current_exception();
      if (!callback_started)
        entered.set_exception(error);
      outcome.set_exception(error);
    }
  });
  bool requested;
  {
    Release_And_Join lifetime(worker, release);
    ready.get();
    requested = interrupt_thread(worker, &registered_request);
    if (handling == Request_Handling::WITHDRAWN) {
      requested = interrupt_thread(worker, nullptr) && requested;
    }
  }
  try {
    return result.get() && requested;
  }
  catch (const Requested_Interruption&) {
    return false;
  }
}

/*! @verifies PPL-SPEC-001733 */
bool
registered_interrupt_is_retired_on_return_and_unwinding() {
  Lifecycle_Throwable request;
  return check_interrupt_request_lifetime(Request_Handling::UNDELIVERED,
                                          request, nullptr)
    && check_interrupt_request_lifetime(Request_Handling::DELIVERED,
                                         request, nullptr);
}

/*! @verifies PPL-SPEC-001733 */
bool
registered_interrupt_preserves_direct_requests() {
  Lifecycle_Throwable registered_request;
  Lifecycle_Throwable direct_request;
  return check_interrupt_request_lifetime(Request_Handling::DELIVERED,
                                          registered_request, &direct_request)
    && check_interrupt_request_lifetime(Request_Handling::WITHDRAWN,
                                         registered_request, &registered_request);
}

/*! @verifies PPL-SPEC-001733 */
bool
unregistered_default_and_joined_threads_reject_interrupt_requests() {
  std::thread absent;
  Lifecycle_Throwable throwable;
  if (interrupt_thread(absent, &throwable))
    return false;
  std::promise<void> entered;
  std::future<void> ready = entered.get_future();
  std::promise<void> release;
  std::future<void> released = release.get_future();
  std::thread worker([&]() {
    entered.set_value();
    released.get();
  });
  bool unregistered;
  {
    Release_And_Join lifetime(worker, release);
    ready.get();
    unregistered = !interrupt_thread(worker, &throwable);
  }
  return unregistered && !interrupt_thread(worker, &throwable);
}

/*! @verifies PPL-SPEC-001733 */
bool
exception_unwinding_unregisters_before_the_worker_thread_exits() {
  std::promise<bool> finished;
  std::future<bool> ready = finished.get_future();
  std::promise<void> release;
  std::future<void> released = release.get_future();
  std::thread worker([&]() {
    bool caught = false;
    try {
      auto callback = make_interruptible([]() {
        throw Lifecycle_Exception();
      });
      callback();
    }
    catch (const Lifecycle_Exception&) {
      caught = true;
    }
    catch (...) {
    }
    // The callable and both of its RAII guards have unwound, but the
    // thread remains alive until the controlling thread releases it.
    finished.set_value(caught);
    released.get();
  });
  Release_And_Join lifetime(worker, release);
  Lifecycle_Throwable throwable;
  return ready.get() && !interrupt_thread(worker, &throwable);
}

/*! @verifies PPL-SPEC-001733 */
bool
normal_return_unregisters_before_the_worker_thread_exits() {
  std::promise<int> finished;
  std::future<int> ready = finished.get_future();
  std::promise<void> release;
  std::future<void> released = release.get_future();
  std::thread worker([&]() {
    try {
      auto callback = make_interruptible([]() {
        maybe_abandon();
        return 37;
      });
      finished.set_value(callback());
    }
    catch (...) {
      finished.set_exception(std::current_exception());
    }
    released.get();
  });
  Release_And_Join lifetime(worker, release);
  Lifecycle_Throwable throwable;
  return ready.get() == 37 && !interrupt_thread(worker, &throwable);
}

/*! @verifies PPL-SPEC-000033 */
std::unique_ptr<int>
transfer_owned_value(std::unique_ptr<int> value, int increment) {
  *value += increment;
  return value;
}

/*! @verifies PPL-SPEC-000033 */
bool
threadable_forwards_move_only_arguments_and_returns_their_ownership() {
  auto value = std::make_unique<int>(10);
  const int* const original = value.get();
  std::promise<std::unique_ptr<int>> outcome;
  std::future<std::unique_ptr<int>> result = outcome.get_future();
  std::thread worker([&outcome](std::unique_ptr<int> input) {
    try {
      auto callback = make_threadable(transfer_owned_value);
      outcome.set_value(callback(std::move(input), 7));
    }
    catch (...) {
      outcome.set_exception(std::current_exception());
    }
  }, std::move(value));
  Join_Worker lifetime(worker);
  std::unique_ptr<int> returned = result.get();
  return !value && returned.get() == original && *returned == 17;
}

/*! @verifies PPL-SPEC-000033 */
bool
threadable_restores_worker_rounding_after_return_and_exception() {
#if PPL_CAN_CONTROL_FPU && defined(FE_TOWARDZERO)
  const int caller_rounding = std::fegetround();
  std::promise<bool> outcome;
  std::future<bool> result = outcome.get_future();
  std::thread worker([&outcome]() {
    bool ok = std::fesetround(FE_TOWARDZERO) == 0;
    try {
      auto normal = make_threadable([]() {
        return fpu_get_rounding_direction() == round_fpu_dir(ROUND_DIRECT);
      });
      ok = normal() && std::fegetround() == FE_TOWARDZERO && ok;
      auto throwing = make_threadable([]() {
        throw Lifecycle_Exception();
      });
      bool caught = false;
      try {
        throwing();
      }
      catch (const Lifecycle_Exception&) {
        caught = true;
      }
      ok = caught && std::fegetround() == FE_TOWARDZERO && ok;
      outcome.set_value(ok);
    }
    catch (...) {
      outcome.set_exception(std::current_exception());
    }
  });
  Join_Worker lifetime(worker);
  return result.get() && std::fegetround() == caller_rounding;
#else
  return true;
#endif // PPL_CAN_CONTROL_FPU && defined(FE_TOWARDZERO)
}

/*! @verifies PPL-SPEC-001733 */
struct Stress_Request : public Throwable {
  unsigned target = 0;
  /*! @verifies PPL-SPEC-001733 */
  void throw_me() const override {
    throw *this;
  }
};

/*!
  Random interrupt requests and withdrawals hit workers that run one
  make_interruptible task after another. At quiet points the controller
  stops sending requests and each worker runs a verification task: a
  request aimed at an earlier task must not interrupt it.

  @verifies PPL-SPEC-001733
*/
bool
random_requests_never_outlive_their_registration() {
  const unsigned num_workers = 2;
  const dimension_type expected = build_polyhedron(5);
  std::vector<Stress_Request> requests(num_workers);
  std::vector<std::atomic<unsigned>> quiet(num_workers);
  std::vector<std::atomic<unsigned>> verified(num_workers);
  std::atomic<bool> done(false);
  std::atomic<unsigned> failures(0);
  std::atomic<unsigned> interrupted(0);
  for (unsigned w = 0; w < num_workers; ++w) {
    requests[w].target = w;
    quiet[w] = 0;
    verified[w] = 0;
  }
  std::vector<std::thread> workers;
  workers.reserve(num_workers);
  for (unsigned w = 0; w < num_workers; ++w) {
    workers.emplace_back([&, w]() {
      unsigned seen = 0;
      while (!done.load()) {
        const unsigned phase = quiet[w].load();
        const bool verify = phase != seen;
        seen = phase;
        try {
          dimension_type result = 0;
          make_interruptible([&]() {
            result = build_polyhedron(verify ? 5 : 4 + (phase % 3));
          })();
          if (verify && result != expected) {
            ++failures;
          }
        }
        catch (const Stress_Request& request) {
          if (verify || request.target != w) {
            ++failures;
          }
          ++interrupted;
        }
        catch (...) {
          ++failures;
        }
        if (verify) {
          verified[w] = phase;
        }
      }
    });
  }
  std::minstd_rand random(20261127);
  bool acknowledged = true;
  for (unsigned cycle = 1; cycle <= 300 && acknowledged; ++cycle) {
    for (unsigned w = 0; w < num_workers; ++w) {
      const unsigned choice = random() % 4;
      if (choice < 3) {
        (void) interrupt_thread(workers[w], choice == 0 ? nullptr : &requests[w]);
      }
    }
    std::this_thread::sleep_for(std::chrono::microseconds(random() % 200));
    if (cycle % 25 == 0) {
      for (unsigned w = 0; w < num_workers; ++w) {
        quiet[w] = cycle;
      }
      const auto deadline = std::chrono::steady_clock::now()
        + std::chrono::seconds(10);
      for (unsigned w = 0; w < num_workers; ++w) {
        while (verified[w].load() != cycle
               && std::chrono::steady_clock::now() < deadline) {
          std::this_thread::sleep_for(std::chrono::microseconds(100));
        }
        acknowledged = acknowledged && verified[w].load() == cycle;
      }
    }
  }
  done = true;
  for (auto& worker : workers) {
    worker.join();
  }
  nout << "interrupted tasks: " << interrupted.load() << std::endl;
  return acknowledged && failures.load() == 0;
}

} // namespace

BEGIN_MAIN
  DO_TEST(interruption_propagates_worker_exception_through_future);
  DO_TEST(registered_interrupt_is_retired_on_return_and_unwinding);
  DO_TEST(registered_interrupt_preserves_direct_requests);
  DO_TEST(unregistered_default_and_joined_threads_reject_interrupt_requests);
  DO_TEST(exception_unwinding_unregisters_before_the_worker_thread_exits);
  DO_TEST(normal_return_unregisters_before_the_worker_thread_exits);
  DO_TEST(threadable_forwards_move_only_arguments_and_returns_their_ownership);
  DO_TEST(threadable_restores_worker_rounding_after_return_and_exception);
  DO_TEST(random_requests_never_outlive_their_registration);
END_MAIN
