/* Internal temporary-cache ownership and lifetime contracts.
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
#include "Temp_defs.hh"
#include "tempcacheallocation.hh"
#include <array>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <memory>
#include <type_traits>
#include <utility>
#ifdef PPL_THREAD_SAFE
#include <thread>
#endif
namespace PPL = Parma_Polyhedra_Library;

template <typename T>
concept Has_Temporary_Item = requires(T&& value) {
  std::forward<T>(value).item();
};

static_assert(Has_Temporary_Item<PPL::Temp_Reference_Holder<int>&>);
static_assert(!Has_Temporary_Item<PPL::Temp_Reference_Holder<int>>);
static_assert(!Has_Temporary_Item<const PPL::Temp_Reference_Holder<int>&>);
static_assert(Has_Temporary_Item<PPL::Dirty_Temp<int>&>);
static_assert(!Has_Temporary_Item<PPL::Dirty_Temp<int>>);

/*!
  \brief Element tag distinguishing pooled and local temporary strategies.
  @verifies PPL-SPEC-000892
  @verifies PPL-SPEC-000899
*/
struct Slow_Tag {};

/*!
  \brief Element tag distinguishing pooled and local temporary strategies.
  @verifies PPL-SPEC-000892
  @verifies PPL-SPEC-000899
*/
struct Fast_Tag {};

/*!
  \brief Identified element-construction failure for cache cleanup checks.
  @verifies PPL-SPEC-000901
*/
struct Constructor_Failure {
  unsigned identity;
};

/* @verifies PPL-SPEC-000891
   @verifies PPL-SPEC-000893
   @verifies PPL-SPEC-000894
   @verifies PPL-SPEC-000896
   @verifies PPL-SPEC-000901 */
static std::atomic<unsigned> all_live{0};

/*!
  \brief Counted noncopyable payload for temporary-cache lease checks.
  \tparam Tag Tag selecting the private member or temporary-storage strategy.
  \tparam Id Identity distinguishing otherwise independent test instances.
  @verifies PPL-SPEC-000891
  @verifies PPL-SPEC-000893
  @verifies PPL-SPEC-000894
  @verifies PPL-SPEC-000896
  @verifies PPL-SPEC-000901
*/
template <class Tag, unsigned Id>
struct alignas(64) Owned {
  static inline std::atomic<unsigned> live{0}, constructed{0}, destroyed{0};
  // Keep TLS byte flags off the final segment offset: Valgrind 3.24 on
  // i386 faults on a valid %gs:-1 byte access. Retain thread-local state.
  alignas(unsigned) static inline thread_local bool fail_default = false;
  std::unique_ptr<unsigned> payload;

  /*!
    \brief Counted noncopyable payload for temporary-cache lease checks.
    @verifies PPL-SPEC-000891
    @verifies PPL-SPEC-000893
    @verifies PPL-SPEC-000894
    @verifies PPL-SPEC-000896
    @verifies PPL-SPEC-000901
  */
  Owned() : payload(new unsigned(17 + Id)) {
    if (fail_default) {
      throw Constructor_Failure{Id};
    }
    ++live;
    ++constructed;
    ++all_live;
  }

  /*!
    \brief Counted noncopyable payload for temporary-cache lease checks.
    @verifies PPL-SPEC-000891
    @verifies PPL-SPEC-000893
    @verifies PPL-SPEC-000894
    @verifies PPL-SPEC-000896
    @verifies PPL-SPEC-000901
  */
  Owned(const Owned&) = delete;
  /*!
    \brief Counted noncopyable payload for temporary-cache lease checks.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000891
    @verifies PPL-SPEC-000893
    @verifies PPL-SPEC-000894
    @verifies PPL-SPEC-000896
    @verifies PPL-SPEC-000901
  */
  Owned&
  operator=(const Owned&) = delete;

  /*!
    \brief Counted noncopyable payload for temporary-cache lease checks.
    @verifies PPL-SPEC-000891
    @verifies PPL-SPEC-000893
    @verifies PPL-SPEC-000894
    @verifies PPL-SPEC-000896
    @verifies PPL-SPEC-000901
  */
  ~Owned() noexcept {
    --live;
    ++destroyed;
    --all_live;
  }
};

namespace Parma_Polyhedra_Library {

/*!
  \brief Select pooled temporary storage for the instrumented slow-copy
    payload.
  \tparam Id Identity distinguishing otherwise independent test instances.
  @verifies PPL-SPEC-000892
  @verifies PPL-SPEC-000899
*/
template <unsigned Id>
struct Slow_Copy<::Owned<Slow_Tag, Id>> : std::true_type {};
} // namespace Parma_Polyhedra_Library

namespace {

/* @verifies PPL-SPEC-000891
   @verifies PPL-SPEC-000892
   @verifies PPL-SPEC-000893
   @verifies PPL-SPEC-000894
   @verifies PPL-SPEC-000895
   @verifies PPL-SPEC-000896
   @verifies PPL-SPEC-000897
   @verifies PPL-SPEC-000898
   @verifies PPL-SPEC-000901
   @verifies PPL-SPEC-000902 */
template <class T>
using Item = PPL::Temp_Item<T>;
/*!
  @verifies PPL-SPEC-000891
  @verifies PPL-SPEC-000892
  @verifies PPL-SPEC-000893
  @verifies PPL-SPEC-000894
  @verifies PPL-SPEC-000895
  @verifies PPL-SPEC-000896
  @verifies PPL-SPEC-000897
  @verifies PPL-SPEC-000898
  @verifies PPL-SPEC-000899
  @verifies PPL-SPEC-000900
  @verifies PPL-SPEC-000901
  @verifies PPL-SPEC-000902
*/
using Block = Cache_Allocation::Failure;

/*! @verifies PPL-SPEC-000891
    @verifies PPL-SPEC-000892
    @verifies PPL-SPEC-000893
    @verifies PPL-SPEC-000895
    @verifies PPL-SPEC-000896 Checks noncopyable/over-aligned elements,
   disjoint active leases, exact reference identities and independent value
   histories.
*/
bool
raw_leases_are_unique_and_preserve_owned_values() {
  using T = Owned<Slow_Tag, 1>;
  static_assert(!std::is_copy_constructible<T>::value);
  static_assert(!std::is_default_constructible<Item<T>>::value);
  static_assert(!std::is_copy_constructible<Item<T>>::value);
  static_assert(!std::is_move_constructible<Item<T>>::value);
  static_assert(!std::is_copy_assignable<Item<T>>::value);
  static_assert(!std::is_move_assignable<Item<T>>::value);
  static_assert(PPL::Slow_Copy<T>::value);
  static_assert(!PPL::Slow_Copy<int>::value);
  static_assert(PPL::Slow_Copy<mpz_class>::value);
  static_assert(PPL::Slow_Copy<mpq_class>::value);
  std::array<Item<T>*, 8> leases{};
  for (unsigned i = 0; i < leases.size(); ++i) {
    leases[i] = &Item<T>::obtain();
    if (reinterpret_cast<std::uintptr_t>(leases[i]) % alignof(Item<T>) ||
        reinterpret_cast<std::uintptr_t>(&leases[i]->item()) % alignof(T)) {
      return false;
    }
    for (unsigned j = 0; j < i; ++j) {
      if (leases[i] == leases[j]) {
        return false;
      }
    }
    T& ref = leases[i]->item();
    if (&ref != &leases[i]->item() || *ref.payload != 18) {
      return false;
    }
    *ref.payload = 3 * i + 1;
  }
  if (T::live != 8 || T::constructed != 8 || T::destroyed != 0) {
    return false;
  }
  for (unsigned i = 0; i < leases.size(); ++i) {
    if (*leases[i]->item().payload != 3 * i + 1) {
      return false;
    }
  }
  {
    Block blocked(0);
    for (auto* lease : leases) {
      Item<T>::release(*lease);
    }
  }
  auto& constant = Item<const unsigned>::obtain();
  static_assert(
    std::is_same<decltype(constant.item()), const unsigned&>::value);
  if (constant.item() != 0) {
    return false;
  }
  Item<const unsigned>::release(constant);
  return T::live == 8 && T::constructed == 8 && T::destroyed == 0;
}

/*! @verifies PPL-SPEC-000893
    @verifies PPL-SPEC-000894
    @verifies PPL-SPEC-000895 Checks pool reuse as an independent
   address/value set over multiple return orders with allocation disabled.
*/
bool
retained_objects_reuse_without_reset_or_allocation() {
  using T = Owned<Slow_Tag, 2>;
  std::array<Item<T>*, 6> original{};
  for (unsigned i = 0; i < original.size(); ++i) {
    original[i] = &Item<T>::obtain();
    *original[i]->item().payload = 31 + 7 * i;
  }
  for (const std::array<unsigned, 6>& order :
       {std::array<unsigned, 6>{0, 1, 2, 3, 4, 5},
        std::array<unsigned, 6>{5, 3, 1, 4, 2, 0},
        std::array<unsigned, 6>{2, 0, 4, 1, 5, 3}}) {
    {
      Block blocked(0);
      for (unsigned i : order) {
        Item<T>::release(*original[i]);
      }
    }
    std::array<Item<T>*, 6> active{};
    std::array<bool, 6> found{};
    {
      Block blocked(0);
      for (unsigned i = 0; i < active.size(); ++i) {
        active[i] = &Item<T>::obtain();
        unsigned index = 0;
        while (index < original.size() && active[i] != original[index]) {
          ++index;
        }
        if (index == original.size() || found[index] ||
            *active[i]->item().payload != 31 + 7 * index) {
          return false;
        }
        found[index] = true;
      }
    }
    if (T::constructed != 6 || T::destroyed) {
      return false;
    }
  }
  {
    Block blocked(0);
    for (auto* p : original) {
      Item<T>::release(*p);
    }
  }
  // Fresh native pool allocation value-initializes its item; reuse keeps
  // writes.
  auto& native = Item<unsigned>::obtain();
  if (native.item() != 0) {
    return false;
  }
  native.item() = 91;
  auto* identity = &native;
  Item<unsigned>::release(native);
  {
    Block blocked(0);
    auto& reused = Item<unsigned>::obtain();
    if (&reused != identity || reused.item() != 91) {
      return false;
    }
    Item<unsigned>::release(reused);
  }
  return T::live == 6;
}

/*! @verifies PPL-SPEC-000897
    @verifies PPL-SPEC-000899 Checks reference-holder cleanup through nested
   and throwing scopes, stable borrowing and inaccessible copy/move.
*/
bool
reference_holders_return_leases_on_every_scope_exit() {
  using T = Owned<Slow_Tag, 3>;
  using Holder = PPL::Temp_Reference_Holder<T>;
  static_assert(Has_Temporary_Item<PPL::Dirty_Temp<T>&>);
  static_assert(!Has_Temporary_Item<PPL::Dirty_Temp<T>>);
  static_assert(!std::is_copy_constructible<Holder>::value &&
                !std::is_move_constructible<Holder>::value);
  static_assert(!std::is_copy_assignable<Holder>::value &&
                !std::is_move_assignable<Holder>::value);
  static_assert(std::is_base_of<Holder, PPL::Dirty_Temp<T>>::value);
  const void* first = nullptr;
  const void* second = nullptr;
  {
    Holder outer;
    first = &outer.item();
    *outer.item().payload = 71;
    try {
      Holder inner;
      second = &inner.item();
      if (first == second) {
        return false;
      }
      *inner.item().payload = 83;
      throw Constructor_Failure{93};
    } catch (const Constructor_Failure& f) {
      if (f.identity != 93) {
        return false;
      }
    }
    if (*outer.item().payload != 71 || T::live != 2 || T::constructed != 2 ||
        T::destroyed) {
      return false;
    }
    {
      Block blocked(0);
      Holder reused;
      if (&reused.item() != second || *reused.item().payload != 83) {
        return false;
      }
    }
  }
  {
    Block blocked(0);
    Holder one, two;
    if (&one.item() == &two.item() ||
        !((&one.item() == first && &two.item() == second) ||
          (&one.item() == second && &two.item() == first))) {
      return false;
    }
  }
  return T::live == 2 && T::constructed == 2 && T::destroyed == 0;
}

/*! @verifies PPL-SPEC-000898
    @verifies PPL-SPEC-000899 Checks local value ownership, no shared pool,
   class default construction/destruction and native values assigned before
   reading.
*/
bool
fast_holders_own_local_values_with_independent_lifetimes() {
  using T = Owned<Fast_Tag, 4>;
  using Holder = PPL::Temp_Value_Holder<T>;
  static_assert(!PPL::Slow_Copy<T>::value);
  static_assert(std::is_base_of<Holder, PPL::Dirty_Temp<T>>::value);
  static_assert(!std::is_copy_constructible<Holder>::value &&
                !std::is_move_constructible<Holder>::value);
  static_assert(!std::is_copy_assignable<Holder>::value &&
                !std::is_move_assignable<Holder>::value);
  {
    Holder first, second;
    PPL::Dirty_Temp<T> third;
    if (T::live != 3 || T::constructed != 3 ||
        &first.item() == &second.item()) {
      return false;
    }
    if (*first.item().payload != 21 || *second.item().payload != 21 ||
        *third.item().payload != 21) {
      return false;
    }
    *first.item().payload = 3;
    *second.item().payload = 5;
    if (*first.item().payload != 3 || *second.item().payload != 5 ||
        *third.item().payload != 21) {
      return false;
    }
  }
  if (T::live || T::constructed != 3 || T::destroyed != 3) {
    return false;
  }
  try {
    PPL::Dirty_Temp<T> throwing_scope;
    *throwing_scope.item().payload = 59;
    throw Constructor_Failure{94};
  } catch (const Constructor_Failure& f) {
    if (f.identity != 94) {
      return false;
    }
  }
  if (T::live || T::constructed != 4 || T::destroyed != 4) {
    return false;
  }
  {
    Block blocked(0);
    PPL::Temp_Value_Holder<unsigned> direct;
    direct.item() = 19;
    if (direct.item() != 19) {
      return false;
    }
    PPL::Dirty_Temp<unsigned> fast;
    fast.item() = 23;
    if (fast.item() != 23) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000899
    @verifies PPL-SPEC-000900 Checks declaration types, comma-bearing types
   through aliases and nested/throwing lexical scopes for both holder
   strategies.
*/
bool
declaration_macros_keep_reference_types_and_scope_ownership() {
  using Slow = Owned<Slow_Tag, 5>;
  using Fast = Owned<Fast_Tag, 6>;
  static_assert(std::is_base_of<PPL::Temp_Reference_Holder<Slow>,
                                PPL::Dirty_Temp<Slow>>::value);
  {
    PPL_DIRTY_TEMP(Slow, pooled);
    PPL_DIRTY_TEMP(Fast, local);
    static_assert(std::is_same<decltype(pooled), Slow&>::value);
    static_assert(std::is_same<decltype(local), Fast&>::value);
    *pooled.payload = 37;
    *local.payload = 41;
    try {
      PPL_DIRTY_TEMP(Slow, pooled);
      if (Slow::live != 2 || *pooled.payload != 22) {
        return false;
      }
      *pooled.payload = 43;
      throw Constructor_Failure{95};
    } catch (const Constructor_Failure& f) {
      if (f.identity != 95) {
        return false;
      }
    }
    if (*pooled.payload != 37 || *local.payload != 41 || Slow::destroyed ||
        Fast::destroyed) {
      return false;
    }
  }
  if (Slow::live != 2 || Fast::live || Fast::destroyed != 1) {
    return false;
  }
  {
    Block blocked(0);
    PPL_DIRTY_TEMP(unsigned, native);
    native = 47;
    if (native != 47) {
      return false;
    }
    PPL_DIRTY_TEMP(Slow, reuse);
    if (*reuse.payload != 37 && *reuse.payload != 43) {
      return false;
    }
  }
  return Slow::constructed == 2 && Slow::destroyed == 0;
}

/*!
  @verifies PPL-SPEC-000893
  @verifies PPL-SPEC-000897
  @verifies PPL-SPEC-000898
  @verifies PPL-SPEC-000901
*/
template <unsigned Id>
bool
failure_case(bool holder, long budget, bool fail_element) {
  using T = Owned<Slow_Tag, Id>;
  const long before = Cache_Allocation::live();
  bool caught = false;
  T::fail_default = fail_element;
  try {
    Block fault(budget);
    if (holder) {
      PPL::Temp_Reference_Holder<T> value;
    } else {
      auto& value = Item<T>::obtain();
      Item<T>::release(value);
    }
  } catch (const std::bad_alloc&) {
    caught = !fail_element;
  } catch (const Constructor_Failure& f) {
    caught = fail_element && f.identity == Id;
  }
  T::fail_default = false;
  if (!caught || T::live || T::constructed || T::destroyed ||
      Cache_Allocation::live() != before) {
    return false;
  }
  auto& retry = Item<T>::obtain();
  if (*retry.item().payload != 17 + Id || T::live != 1) {
    return false;
  }
  Item<T>::release(retry);
  {
    Block blocked(0);
    PPL::Temp_Reference_Holder<T> reused;
    if (T::constructed != 1) {
      return false;
    }
  }
  return T::live == 1 && T::destroyed == 0;
}

/*! @verifies PPL-SPEC-000893
    @verifies PPL-SPEC-000897
    @verifies PPL-SPEC-000898
    @verifies PPL-SPEC-000901 Checks item/payload allocation and throwing
   member-acquiring default construction, exact balance and retry through
   raw/reference/local paths.
*/
bool
allocation_and_default_failures_preserve_resources_and_retry() {
  if (!failure_case<10>(false, 0, false) ||
      !failure_case<11>(false, 1, false) ||
      !failure_case<12>(false, -1, true) ||
      !failure_case<13>(true, 0, false) ||
      !failure_case<14>(true, 1, false) ||
      !failure_case<15>(true, -1, true)) {
    return false;
  }
  using T = Owned<Fast_Tag, 16>;
  const long before = Cache_Allocation::live();
  for (bool fail_element : {false, true}) {
    T::fail_default = fail_element;
    bool caught = false;
    try {
      Block fault(fail_element ? -1 : 0);
      PPL::Temp_Value_Holder<T> value;
    } catch (const std::bad_alloc&) {
      caught = !fail_element;
    } catch (const Constructor_Failure& f) {
      caught = fail_element && f.identity == 16;
    }
    T::fail_default = false;
    if (!caught || T::live || Cache_Allocation::live() != before) {
      return false;
    }
  }
  {
    PPL::Temp_Value_Holder<T> retry;
    if (*retry.item().payload != 33 || T::live != 1) {
      return false;
    }
  }
  if (T::live || T::constructed != 1 || T::destroyed != 1 ||
      Cache_Allocation::live() != before) {
    return false;
  }
  using Active = Owned<Slow_Tag, 17>;
  auto& original = Item<Active>::obtain();
  *original.item().payload = 133;
  for (unsigned stage = 0; stage != 3; ++stage) {
    const long balance = Cache_Allocation::live();
    bool caught = false;
    Active::fail_default = stage == 2;
    try {
      Block fault(stage == 2 ? -1 : long(stage));
      PPL::Temp_Reference_Holder<Active> failed;
    } catch (const std::bad_alloc&) {
      caught = stage < 2;
    } catch (const Constructor_Failure& f) {
      caught = stage == 2 && f.identity == 17;
    }
    Active::fail_default = false;
    if (!caught || Cache_Allocation::live() != balance || Active::live != 1 ||
        Active::constructed != 1 || Active::destroyed ||
        *original.item().payload != 133) {
      return false;
    }
  }
  auto& second = Item<Active>::obtain();
  *second.item().payload = 149;
  Item<Active>::release(second);
  const long balance = Cache_Allocation::live();
  Active::fail_default = true;
  bool caught = false;
  try {
    PPL::Temp_Value_Holder<Active> failed;
  } catch (const Constructor_Failure& f) {
    caught = f.identity == 17;
  }
  if (!caught || Cache_Allocation::live() != balance || Active::live != 2 ||
      Active::constructed != 2 || Active::destroyed ||
      *original.item().payload != 133) {
    return false;
  }
  {
    Block blocked(0);
    PPL::Temp_Reference_Holder<Active> reused;
    if (*reused.item().payload != 149 || Active::constructed != 2) {
      return false;
    }
  }
  Active::fail_default = false;
  Item<Active>::release(original);
  return Active::live == 2 && Active::destroyed == 0;
}

/*! @verifies PPL-SPEC-000891
    @verifies PPL-SPEC-000894
    @verifies PPL-SPEC-000902 Checks independent type pools, thread-local
   retained cleanup and a synchronized lease surviving origin-thread teardown.
*/
bool
type_and_context_pools_respect_active_lease_ownership() {
  using A = Owned<Slow_Tag, 20>;
  using B = Owned<Slow_Tag, 21>;
  auto& a = Item<A>::obtain();
  auto& b = Item<B>::obtain();
  *a.item().payload = 101;
  *b.item().payload = 103;
  if (static_cast<const void*>(&a) == static_cast<const void*>(&b)) {
    return false;
  }
  Item<A>::release(a);
  Item<B>::release(b);
  {
    Block blocked(0);
    auto& aa = Item<A>::obtain();
    auto& bb = Item<B>::obtain();
    if (*aa.item().payload != 101 || *bb.item().payload != 103) {
      return false;
    }
    Item<A>::release(aa);
    Item<B>::release(bb);
  }
#ifdef PPL_THREAD_SAFE
  using T = Owned<Slow_Tag, 22>;
  {
    PPL::Temp_Reference_Holder<T> main;
    *main.item().payload = 107;
    std::uintptr_t worker_address = 0;
    bool worker_ok = false;
    std::thread worker([&]() {
      {
        PPL::Temp_Reference_Holder<T> one, two;
        worker_address = reinterpret_cast<std::uintptr_t>(&one.item());
        worker_ok = &one.item() != &two.item();
        *one.item().payload = 109;
        *two.item().payload = 113;
      }
    });
    worker.join();
    if (!worker_ok ||
        worker_address == reinterpret_cast<std::uintptr_t>(&main.item()) ||
        *main.item().payload != 107 || T::live != 1 || T::constructed != 3 ||
        T::destroyed != 2) {
      return false;
    }
  }
  if (T::live != 1 || T::destroyed != 2) {
    return false;
  }
  using H = Owned<Slow_Tag, 23>;
  Item<H>* transferred = nullptr;
  std::thread origin([&]() {
    transferred = &Item<H>::obtain();
    *transferred->item().payload = 127;
  });
  origin.join();
  if (!transferred || H::live != 1 || H::destroyed ||
      *transferred->item().payload != 127) {
    return false;
  }
  Item<H>::release(*transferred);
  {
    Block blocked(0);
    auto& reused = Item<H>::obtain();
    if (&reused != transferred || *reused.item().payload != 127) {
      return false;
    }
    Item<H>::release(reused);
  }
#endif
  return true;
}

/*!
  \brief Check verify all returned elements are destroyed at exit.
  @verifies PPL-SPEC-000902
*/
void
verify_all_returned_elements_are_destroyed_at_exit() {
  if (all_live.load(std::memory_order_relaxed) != 0) {
    std::fputs("Temporary-cache process cleanup retained live elements.\n",
               stderr);
    std::_Exit(97);
  }
}

/*!
  \brief Run the tempcachespec1 contract controls and report their outcome.
  @verifies PPL-SPEC-000891
  @verifies PPL-SPEC-000892
  @verifies PPL-SPEC-000893
  @verifies PPL-SPEC-000894
  @verifies PPL-SPEC-000895
  @verifies PPL-SPEC-000896
  @verifies PPL-SPEC-000897
  @verifies PPL-SPEC-000898
  @verifies PPL-SPEC-000899
  @verifies PPL-SPEC-000900
  @verifies PPL-SPEC-000901
  @verifies PPL-SPEC-000902
*/
struct Test {
  const char* name;
  bool (*run)();
};
} // namespace

/*!
  \brief Run the tempcachespec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000891
  @verifies PPL-SPEC-000892
  @verifies PPL-SPEC-000893
  @verifies PPL-SPEC-000894
  @verifies PPL-SPEC-000895
  @verifies PPL-SPEC-000896
  @verifies PPL-SPEC-000897
  @verifies PPL-SPEC-000898
  @verifies PPL-SPEC-000899
  @verifies PPL-SPEC-000900
  @verifies PPL-SPEC-000901
  @verifies PPL-SPEC-000902
*/
int
main() {
  if (std::atexit(verify_all_returned_elements_are_destroyed_at_exit) != 0) {
    return 2;
  }
  const Test tests[] = {
    {"raw_leases_are_unique_and_preserve_owned_values",
     raw_leases_are_unique_and_preserve_owned_values},
    {"retained_objects_reuse_without_reset_or_allocation",
     retained_objects_reuse_without_reset_or_allocation},
    {"reference_holders_return_leases_on_every_scope_exit",
     reference_holders_return_leases_on_every_scope_exit},
    {"fast_holders_own_local_values_with_independent_lifetimes",
     fast_holders_own_local_values_with_independent_lifetimes},
    {"declaration_macros_keep_reference_types_and_scope_ownership",
     declaration_macros_keep_reference_types_and_scope_ownership},
    {"allocation_and_default_failures_preserve_resources_and_retry",
     allocation_and_default_failures_preserve_resources_and_retry},
    {"type_and_context_pools_respect_active_lease_ownership",
     type_and_context_pools_respect_active_lease_ownership}};
  for (const Test& t : tests) {
    bool good = false;
    try {
      good = t.run();
    } catch (const std::exception& e) {
      std::cerr << e.what() << '\n';
    } catch (...) {
      std::cerr << "Unexpected temporary-cache exception.\n";
    }
    std::cout << (good ? "PASS: " : "FAIL: ") << t.name << '\n';
    if (!good) {
      return 1;
    }
  }
  return 0;
}
