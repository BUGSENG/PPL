/* Copyright (C) 2001-2010 Roberto Bagnara
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE. */

#ifndef PPL_HANDLER_TYPES_HH
#define PPL_HANDLER_TYPES_HH 1

#include "thread_safe.hh"
#ifdef PPL_THREAD_SAFE
#include <atomic>
#endif // defined(PPL_THREAD_SAFE)

namespace Parma_Polyhedra_Library {

namespace Implementation {

namespace Watchdog {

class Handler;

template <typename Flag_Base, typename Flag>
class Handler_Flag;

class Handler_Function;

#ifdef PPL_THREAD_SAFE
//! Value-like deterministic hook snapshots are independent. The library's
//! live hook is thread-local; the shared signal-notification gate contains
//! only wall-watchdog dispatch, never a thread's deterministic checker.
//! @satisfies PPL-SPEC-000863
class Checkpoint_Hook {
public:
  using Function = void (*)();
  // Function-pointer atomics need not share the lock-free guarantees of
  // object-pointer atomics. Only these admitted types run in signal context.
  // Keep this selector identical in the library and every including client.
  static constexpr bool use_fast_path
    = std::atomic<bool>::is_always_lock_free
      && std::atomic<Function>::is_always_lock_free;
  /*! @satisfies PPL-SPEC-000863 */
  constexpr Checkpoint_Hook(Function f = nullptr) noexcept : function(f) {}
  /*! @satisfies PPL-SPEC-000863 */
  Checkpoint_Hook(const Checkpoint_Hook& x) noexcept : function(x.function) {}
  Checkpoint_Hook& operator=(Function) noexcept;
  /*! @satisfies PPL-SPEC-000863 */
  Checkpoint_Hook& operator=(const Checkpoint_Hook& x) noexcept {
    return *this = x.function;
  }
  /*! @satisfies PPL-SPEC-000863 */
  operator Function() const noexcept { return function; }
  /*! @satisfies PPL-SPEC-000863 */
  static Function load() noexcept {
    if constexpr (use_fast_path)
      return target.load(std::memory_order_relaxed);
    else
      return fallback_check;
  }
  /*! @satisfies PPL-SPEC-000863 */
  static bool needs_check() noexcept { return load() != nullptr; }
  static void dispatch();
private:
  Function function;
  static constinit std::atomic<Function> target;
  static constinit std::atomic<bool> timer_pending;
  // The portable path installs this only in ordinary owner code. Its signal
  // action touches neither this TLS slot nor the borrowed request holder.
  // The slot reserves one pointer per thread but is not accessed in fast mode.
  static PPL_TLS constinit Function fallback_check;
  static void refresh() noexcept;
  friend class Handler_Atomic_Timeout;
};

class Handler_Atomic_Timeout;
template <typename Flag_Base> class Handler_Atomic_Flag;
template <typename Flag_Base> class Handler_Atomic_Timeout_Flag;
#endif // defined(PPL_THREAD_SAFE)

} // namespace Watchdog

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_HANDLER_TYPES_HH)
