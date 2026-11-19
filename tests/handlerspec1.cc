/* Internal event-action wrapper contracts.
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

#include "ppl-config.h"
#include "Handler_defs.hh"
#include "throw_on_allocation.hh"
#include <iostream>
#include <exception>
#include <type_traits>
#include <utility>
namespace W = Parma_Polyhedra_Library::Implementation::Watchdog;

namespace {

/* @verifies PPL-SPEC-000815
   @verifies PPL-SPEC-000817
   @verifies PPL-SPEC-000818
   @verifies PPL-SPEC-000819 */
struct Failure {
  unsigned identity;
};

/* @verifies PPL-SPEC-000815 */
struct Prefix {
  /* @verifies PPL-SPEC-000815 */
  virtual ~Prefix() = default;
  long padding = 17;
};

/*!
  @verifies PPL-SPEC-000815
*/
struct Flag_Base {
  unsigned marker = 29;
};

/*!
  @verifies PPL-SPEC-000815
*/
struct Flag : Prefix, Flag_Base {
  int level;
  mutable unsigned queries = 0;
  bool fail = false;

  /*!
    @verifies PPL-SPEC-000815
  */
  explicit Flag(int n) : level(n) {
  }

  /*! \brief
    Count a priority lookup and optionally inject its failure.

    \return
    The configured priority level.

    \exception Failure
    The fail flag requests the test sentinel Failure{71}.

    @verifies PPL-SPEC-000815
  */
  int
  priority() const {
    ++queries;
    if (fail) {
      throw Failure{71};
    }
    return level;
  }
};

/*!
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000816
  @verifies PPL-SPEC-000817
*/
using Flag_Handler = W::Handler_Flag<Flag_Base, Flag>;

/* @verifies PPL-SPEC-000816
   @verifies PPL-SPEC-000817
   @verifies PPL-SPEC-000818
   @verifies PPL-SPEC-000819 */
struct Block_Allocation {
  long saved;

  /* @verifies PPL-SPEC-000816
     @verifies PPL-SPEC-000817
     @verifies PPL-SPEC-000818
     @verifies PPL-SPEC-000819 */
  Block_Allocation() : saved(Test_Allocation::countdown) {
    Test_Allocation::countdown = 0;
  }

  /* @verifies PPL-SPEC-000816
     @verifies PPL-SPEC-000817
     @verifies PPL-SPEC-000818
     @verifies PPL-SPEC-000819 */
  ~Block_Allocation() {
    Test_Allocation::countdown = saved;
  }
};

/*! @verifies PPL-SPEC-000816
    @verifies PPL-SPEC-000817 Checks all signed priority relations, null
   short-circuit, binding copies and later holder/priority changes.
*/
bool
flag_bindings_use_current_objects_and_strict_priorities() {
  static_assert(!std::is_copy_assignable<Flag_Handler>::value);
  static_assert(!std::is_move_assignable<Flag_Handler>::value);
  for (int old_level = -3; old_level <= 3; ++old_level) {
    for (int new_level = -3; new_level <= 3; ++new_level) {
      Flag old(old_level), next(new_level), later(19);
      const Flag_Base* volatile holder = nullptr;
      {
        Block_Allocation block;
        Flag_Handler original(holder, next), copy(original),
          rvalue(std::move(copy));
        if (holder || old.queries || next.queries) {
          return false;
        }
        // A null holder must not ask a priority query even when it could
        // fail.
        next.fail = true;
        const W::Handler& action = original;
        action.act();
        next.fail = false;
        if (holder != static_cast<const Flag_Base*>(&next) || next.queries) {
          return false;
        }
        holder = &old;
        rvalue.act();
        const Flag_Base* expected = old_level < new_level
                                      ? static_cast<const Flag_Base*>(&next)
                                      : static_cast<const Flag_Base*>(&old);
        if (holder != expected) {
          return false;
        }
        // Both copies still observe the original volatile holder binding.
        holder = &later;
        original.act();
        if (holder != static_cast<const Flag_Base*>(&later)) {
          return false;
        }
        later.level = -21;
        copy.act();
        if (holder != static_cast<const Flag_Base*>(&next)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000815
    @verifies PPL-SPEC-000817 Checks const/base dispatch and propagation of
   priority-query failure without holder rebinding.
*/
bool
priority_failures_preserve_holder_and_allow_retry() {
  for (bool fail_old : {false, true}) {
    Flag old(1), next(2);
    const Flag_Base* volatile holder = &old;
    Flag_Handler handler(holder, next);
    if (fail_old) {
      old.fail = true;
    } else {
      next.fail = true;
    }
    bool caught = false;
    try {
      static_cast<const W::Handler&>(handler).act();
    } catch (const Failure& error) {
      caught = error.identity == 71;
    }
    if (!caught || holder != static_cast<const Flag_Base*>(&old)) {
      return false;
    }
    old.fail = false;
    next.fail = false;
    handler.act();
    if (holder != static_cast<const Flag_Base*>(&next)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000818
  @verifies PPL-SPEC-000819
*/
unsigned calls1 = 0;
/*!
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000818
  @verifies PPL-SPEC-000819
*/
unsigned calls2 = 0;
/*!
  @verifies PPL-SPEC-000818
  @verifies PPL-SPEC-000819
*/
bool throw_from_callback = false;

/*!
  @verifies PPL-SPEC-000818
  @verifies PPL-SPEC-000819
*/
void
callback1() {
  ++calls1;
  if (throw_from_callback) {
    throw Failure{83};
  }
}

/*!
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000818
  @verifies PPL-SPEC-000819
*/
void
callback2() {
  ++calls2;
}

/*! @verifies PPL-SPEC-000818
    @verifies PPL-SPEC-000819 Checks preserved function binding, exact
   invocation count, callback exception identity/effects and retry.
*/
bool
function_binding_copy_and_exception_dispatch() {
  static_assert(!std::is_copy_assignable<W::Handler_Function>::value);
  static_assert(!std::is_move_assignable<W::Handler_Function>::value);
  calls1 = calls2 = 0;
  throw_from_callback = false;
  {
    Block_Allocation block;
    W::Handler_Function first(callback1), copy(first),
      rvalue(std::move(copy)), second(callback2);
    W::Handler_Function null(nullptr), null_copy(null);
    if (calls1 || calls2) {
      return false;
    }
    first.act();
    static_cast<const W::Handler&>(rvalue).act();
    second.act();
    if (calls1 != 2 || calls2 != 1) {
      return false;
    }
    throw_from_callback = true;
    bool caught = false;
    try {
      static_cast<const W::Handler&>(copy).act();
    } catch (const Failure& error) {
      caught = error.identity == 83;
    }
    throw_from_callback = false;
    if (!caught || calls1 != 3 || calls2 != 1) {
      return false;
    }
    copy.act();
  }
  return calls1 == 4 && calls2 == 1;
}

/*!
  @verifies PPL-SPEC-000815
*/
class Owned_Handler : public W::Handler {
  unsigned& calls;
  unsigned& destroyed;

public:
  /*!
    @verifies PPL-SPEC-000815
  */
  Owned_Handler(unsigned& c, unsigned& d) : calls(c), destroyed(d) {
  }

  /*! \brief
    Count destruction of the owned handler for the ownership test.

    @verifies PPL-SPEC-000815
  */
  ~Owned_Handler() override {
    ++destroyed;
  }

  /*! \brief
    Count invocation of the handler action.

    @verifies PPL-SPEC-000815
  */
  void
  act() const override {
    ++calls;
  }
};

/*! @verifies PPL-SPEC-000815 Checks derived cleanup through a base pointer
 * and external callback/flag objects surviving wrapper destruction.
 */
bool
virtual_deletion_releases_only_owned_wrappers() {
  unsigned calls = 0, destroyed = 0;
  W::Handler* owned = new Owned_Handler(calls, destroyed);
  owned->act();
  delete owned;
  if (calls != 1 || destroyed != 1) {
    return false;
  }
  Flag flag(3);
  const Flag_Base* volatile holder = nullptr;
  {
    W::Handler* pointer = new Flag_Handler(holder, flag);
    pointer->act();
    delete pointer;
  }
  if (holder != static_cast<const Flag_Base*>(&flag) || flag.marker != 29) {
    return false;
  }
  const unsigned before = calls2;
  {
    W::Handler* pointer = new W::Handler_Function(callback2);
    pointer->act();
    delete pointer;
  }
  return calls2 == before + 1 && flag.level == 3;
}

/*!
  \brief Run the handlerspec1 contract controls and report their outcome.
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000816
  @verifies PPL-SPEC-000817
  @verifies PPL-SPEC-000818
  @verifies PPL-SPEC-000819
*/
struct Test {
  const char* name;
  bool (*run)();
};
} // namespace

/*!
  \brief Run the handlerspec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000815
  @verifies PPL-SPEC-000816
  @verifies PPL-SPEC-000817
  @verifies PPL-SPEC-000818
  @verifies PPL-SPEC-000819
*/
int
main() {
  const Test tests[] = {
    {"flag_bindings_use_current_objects_and_strict_priorities",
     flag_bindings_use_current_objects_and_strict_priorities},
    {"priority_failures_preserve_holder_and_allow_retry",
     priority_failures_preserve_holder_and_allow_retry},
    {"function_binding_copy_and_exception_dispatch",
     function_binding_copy_and_exception_dispatch},
    {"virtual_deletion_releases_only_owned_wrappers",
     virtual_deletion_releases_only_owned_wrappers}};
  bool success = true;
  for (const Test& test : tests) {
    bool good = false;
    try {
      good = test.run();
    } catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    }
    std::cout << (good ? "PASS: " : "FAIL: ") << test.name << '\n';
    success = good && success;
  }
  return success ? 0 : 1;
}
