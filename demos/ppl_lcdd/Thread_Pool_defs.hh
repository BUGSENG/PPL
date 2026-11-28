#ifndef ppl_lcdd_Thread_Pool_hh
#define ppl_lcdd_Thread_Pool_hh 1

#include <atomic>
#include <memory>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

/*
  The classes defined in this file are mostly based on the corresponding
  ones presented by Anthony Williams in Chapters 6 and 9 of his book:

    C++ Concurrency in Action: Practical Multithreading
    Manning Publications, February 2012, ISBN 9781933988771

  Manning's first-edition companion archive includes those examples and
  their Boost Software License 1.0 text:
  https://www.manning.com/downloads/355

  Distributed under the Boost Software License, Version 1.0.
  See COPYING.BSL-1.0 or https://www.boost.org/LICENSE_1_0.txt.

  Note: these are significantly abridged versions, removing all
  functionalities except those directly used in the multi-threaded
  version of the PPL.
*/

/*! @satisfies PPL-SPEC-001735 */
template <typename T>
class Threadsafe_Queue {
private:
  mutable std::mutex mut;
  std::queue<T> data_queue;

public:
  /*! @satisfies PPL-SPEC-001735 */
  Threadsafe_Queue() = default;
  /*! @satisfies PPL-SPEC-001735 */
  ~Threadsafe_Queue() = default;

  /*! @satisfies PPL-SPEC-001735 */
  Threadsafe_Queue(Threadsafe_Queue const&) = delete;
  /*! @satisfies PPL-SPEC-001735 */
  Threadsafe_Queue(Threadsafe_Queue&&) = delete;
  /*! @satisfies PPL-SPEC-001735 */
  Threadsafe_Queue& operator=(Threadsafe_Queue const&) = delete;
  /*! @satisfies PPL-SPEC-001735 */
  Threadsafe_Queue& operator=(Threadsafe_Queue&&) = delete;

  /*! @satisfies PPL-SPEC-001735 */
  bool empty() const;
  /*! @satisfies PPL-SPEC-001735 */
  void push(T value);
  /*! @satisfies PPL-SPEC-001735 */
  bool try_pop(T& value);
}; // class Threadsafe_Queue


/*! @satisfies PPL-SPEC-001735 */
template <typename Work>
class Thread_Pool {
public:
   /*! @satisfies PPL-SPEC-001735 */
   explicit Thread_Pool(const unsigned num_tasks = 0);
  /*! @satisfies PPL-SPEC-001735 */
  ~Thread_Pool();

  /*! @satisfies PPL-SPEC-001735 */
  Thread_Pool(const Thread_Pool&) = delete;
  /*! @satisfies PPL-SPEC-001735 */
  Thread_Pool(Thread_Pool&&) = delete;
  /*! @satisfies PPL-SPEC-001735 */
  Thread_Pool& operator=(const Thread_Pool&) = delete;
  /*! @satisfies PPL-SPEC-001735 */
  Thread_Pool& operator=(Thread_Pool&&) = delete;

  typedef Work work_type;
  /*! @satisfies PPL-SPEC-001735 */
  void submit(work_type work);

  /*! @satisfies PPL-SPEC-001735 */
  void finalize();

private:
  std::atomic_bool done;
  std::vector<std::thread> threads;
  Threadsafe_Queue<work_type> work_queue;
  /*! @satisfies PPL-SPEC-001735 */
  void worker_thread();
}; // class Thread_Pool

#include "Thread_Pool_templates.hh"

#endif // !defined(ppl_lcdd_Thread_Pool_hh)
