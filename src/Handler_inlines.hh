/* Handler and derived classes' implementation: inline functions.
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

#ifndef PPL_HANDLER_INLINES_HH
#define PPL_HANDLER_INLINES_HH 1

namespace Parma_Polyhedra_Library {

namespace Implementation {

namespace Watchdog {

template <typename Flag_Base, typename Flag>
Handler_Flag<Flag_Base, Flag>::Handler_Flag(const Flag_Base* volatile& holder,
                                            Flag& flag)
  : h(holder), f(flag) {
}

template <typename Flag_Base, typename Flag>
void
Handler_Flag<Flag_Base, Flag>::act() const {
  if ((h == nullptr) || (static_cast<const Flag&>(*h).priority() < f.priority())) {
    h = &f;
  }
}

#ifdef PPL_THREAD_SAFE
template <typename Flag_Base>
Handler_Atomic_Flag<Flag_Base>
::Handler_Atomic_Flag(std::atomic<const Flag_Base*>& holder,
                       const Flag_Base& flag)
  : h(holder), f(&flag) {
}

template <typename Flag_Base>
void Handler_Atomic_Flag<Flag_Base>::act() const {
  const Flag_Base* empty = nullptr;
  h.compare_exchange_strong(empty, f, std::memory_order_release,
                            std::memory_order_relaxed);
}

template <typename Flag_Base>
Handler_Atomic_Timeout_Flag<Flag_Base>
::Handler_Atomic_Timeout_Flag(std::atomic<const Flag_Base*>& holder,
                               const Flag_Base& flag)
  : h(holder), f(&flag) {
}

template <typename Flag_Base>
void Handler_Atomic_Timeout_Flag<Flag_Base>::publish() const noexcept {
  const Flag_Base* empty = nullptr;
  h.compare_exchange_strong(empty, f, std::memory_order_release,
                            std::memory_order_relaxed);
}
#endif // defined(PPL_THREAD_SAFE)

inline
Handler_Function::Handler_Function(void (* const function)())
  : f(function) {
}

} // namespace Watchdog

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_HANDLER_INLINES_HH)
