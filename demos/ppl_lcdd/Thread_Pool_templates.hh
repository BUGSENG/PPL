/* This implementation accompanies the adaptation of Anthony Williams's
   examples cited in Thread_Pool_defs.hh.

   Distributed under the Boost Software License, Version 1.0.
   See COPYING.BSL-1.0 or https://www.boost.org/LICENSE_1_0.txt. */

#ifndef ppl_lcdd_Thread_Pool_templates_hh
#define ppl_lcdd_Thread_Pool_templates_hh 1

/*! @satisfies PPL-SPEC-001735 */
template <typename T>
bool
Threadsafe_Queue<T>::empty() const {
  std::lock_guard<std::mutex> lock(mut);
  return data_queue.empty();
}

template <typename T>
void Threadsafe_Queue<T>::push(T new_value) {
  std::lock_guard<std::mutex> lock(mut);
  data_queue.push(std::move(new_value));
}

/*! @satisfies PPL-SPEC-001735 */
template <typename T>
bool
Threadsafe_Queue<T>::try_pop(T& value) {
  std::lock_guard<std::mutex> lock(mut);
  if (data_queue.empty())
    return false;
  value = data_queue.front();
  data_queue.pop();
  return true;
}

/*! @satisfies PPL-SPEC-001735 */
template <typename Work>
Thread_Pool<Work>::Thread_Pool(const unsigned num_tasks)
  : done(false) {
  unsigned thread_count = std::thread::hardware_concurrency();
  if (thread_count == 0)
    thread_count = 1;
  if (num_tasks > 0 && num_tasks < thread_count)
    thread_count = num_tasks;
  try {
    // Reserve first: a started worker is then never left outside threads.
    threads.reserve(thread_count);
    for (unsigned i = 0; i < thread_count; ++i) {
      threads.emplace_back(&Thread_Pool::worker_thread, this);
    }
  }
  catch (...) {
    // The destructor does not run for a failed constructor: stop and join
    // the workers already started, or their destruction calls terminate.
    done = true;
    for (auto& t : threads) {
      if (t.joinable())
        t.join();
    }
    throw;
  }
}

/*! @satisfies PPL-SPEC-001735 */
template <typename Work>
void
Thread_Pool<Work>::worker_thread() {
  while (!done || !work_queue.empty()) {
    work_type work;
    if (work_queue.try_pop(work)) {
      work();
    }
    else {
      std::this_thread::yield();
    }
  }
}

/*! @satisfies PPL-SPEC-001735 */
template <typename Work>
Thread_Pool<Work>::~Thread_Pool() {
  done = true;
  // Join all threads.
  for (auto& t : threads) {
    if (t.joinable())
      t.join();
  }
}

/*! @satisfies PPL-SPEC-001735 */
template <typename Work>
void
Thread_Pool<Work>::submit(work_type work) {
  work_queue.push(work);
}

/*! @satisfies PPL-SPEC-001735 */
template <typename Work>
void
Thread_Pool<Work>::finalize() {
  done = true;
}

#endif // !defined(ppl_lcdd_Thread_Pool_templates_hh)

