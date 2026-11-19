/* Test the public DB_Row implementation allocation and lifetime contracts.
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
#include <memory>
#include <new>
#include <vector>
#include <initializer_list>

namespace {

/*!
  \brief Count row element lifetimes across allocation and construction
    failures.
  \tparam Number Scalar or control type selected for this verification
    family.
  @verifies PPL-SPEC-000652
  @verifies PPL-SPEC-000660
*/
template <typename Number>
using Row_Impl = typename DB_Row_Impl_Handler<Number>::Impl;

/*!
  @verifies PPL-SPEC-000652
  @verifies PPL-SPEC-000656
  @verifies PPL-SPEC-000658
  @verifies PPL-SPEC-000660
*/
template <typename Number>
size_t
storage_bytes(dimension_type capacity) {
  // sizeof(Impl) includes the inline coefficient in the one-element
  // fallback. With a zero-length tail it includes no coefficient storage.
  return sizeof(Row_Impl<Number>) + capacity * sizeof(Number)
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
         - sizeof(Number)
#endif // !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
    ;
}

/*!
  @verifies PPL-SPEC-000660
*/
template <typename Number>
class Allocation {
  using Impl = Row_Impl<Number>;
  dimension_type capacity_;
  void* storage_;
  Impl* object_;

public:
  /*!
    @verifies PPL-SPEC-000660
  */
  explicit Allocation(dimension_type capacity)
    : capacity_(capacity),
      storage_(Impl::operator new(sizeof(Impl), capacity)), object_(nullptr) {
  }

  /*!
    @verifies PPL-SPEC-000660
  */
  Allocation(const Allocation&) = delete;
  /*!
    @verifies PPL-SPEC-000660
  */
  Allocation&
  operator=(const Allocation&) = delete;

  /*! \brief
    Destroy a constructed row implementation and release its raw storage.

    Call the implementation destructor only after successful construction,
    then use the allocator family deallocation without destroying the object
    a second time.

    @verifies PPL-SPEC-000660
  */
  ~Allocation() {
    if (object_ != nullptr) {
      object_->~Impl();
    }
    // This is the allocator family's documented matching raw-storage
    // deallocation. It must not run an Impl destructor a second time.
    Impl::operator delete(storage_, capacity_);
  }

  /*!
    @verifies PPL-SPEC-000660
  */
  void*
  storage() const {
    return storage_;
  }

  /*! \brief
    Begin the row implementation lifetime in the owned raw storage.

    Retain the returned object pointer so this fixture can destroy it before
    releasing storage.

    \return
    A reference to the newly placement-constructed implementation.

    @verifies PPL-SPEC-000660
  */
  Impl&
  construct() {
    // Retain the pointer returned after the object's lifetime has begun.
    // No pointer to a pre-existing object or C++20 implicit creation is used.
    object_ = ::new (storage_) Impl();
    return *object_;
  }
};

/*!
  @verifies PPL-SPEC-000660
*/
template <typename Number>
bool
raw_capacity_contract() {
  for (dimension_type capacity : {1U, 2U, 7U, 17U}) {
    Allocation<Number> allocation(capacity);
    void* aligned = allocation.storage();
    size_t available = storage_bytes<Number>(capacity);
    const size_t original_available = available;
    // std::align preserves capability pointers on CHERI. No address is
    // narrowed to uintptr_t, and no uninitialized object bytes are read.
    if (std::align(alignof(Row_Impl<Number>), sizeof(Row_Impl<Number>),
                   aligned, available) != allocation.storage() ||
        aligned != allocation.storage() || available != original_available) {
      return false;
    }
  }
#if PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
  // The fallback has an explicit capacity>=1 precondition. Only the
  // zero-tail configuration can allocate an empty implementation span.
  Allocation<Number> empty(0);
  void* aligned = empty.storage();
  size_t available = sizeof(Row_Impl<Number>);
  if (std::align(alignof(Row_Impl<Number>), sizeof(Row_Impl<Number>), aligned,
                 available) != empty.storage()) {
    return false;
  }
#endif // PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
  return true;
}

/*!
  @verifies PPL-SPEC-000652
  @verifies PPL-SPEC-000656
  @verifies PPL-SPEC-000658
*/
template <typename Number, typename Make_Number>
bool
constructed_capacity_contract(Make_Number make_number) {
  for (dimension_type capacity : {1U, 2U, 7U, 17U}) {
    Allocation<Number> allocation(capacity);
    Row_Impl<Number>& row = allocation.construct();
    const size_t raw_bytes = storage_bytes<Number>(capacity);
    memory_size_type initial_bytes = raw_bytes;
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
    // The preconstructed first coefficient can already own GMP payload.
    initial_bytes += external_memory_in_bytes(Number());
#endif
    if (row.size() != 0 || row.total_memory_in_bytes(capacity) != initial_bytes) {
      return false;
    }
    row.expand_within_capacity(capacity);
    if (row.size() != capacity) {
      return false;
    }
    std::vector<Number> expected;
    for (dimension_type i = 0; i < capacity; ++i) {
      expected.push_back(make_number(i));
      row[i] = expected.back();
    }
    memory_size_type external = 0;
    for (dimension_type i = 0; i < capacity; ++i) {
      if (row[i] != expected[i] || !row[i].OK()) {
        return false;
      }
      external += external_memory_in_bytes(row[i]);
    }
    // Full-capacity coefficient construction, assignment and reads include
    // the last promised slot, so ASan/CHERI also check the allocation span.
    if (row.total_memory_in_bytes(capacity) != raw_bytes + external) {
      return false;
    }
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
    const Number* const physical_first = &row[0];
#endif
    const dimension_type retained = capacity / 2;
    row.shrink(retained);
    external = 0;
    for (dimension_type i = 0; i < retained; ++i) {
      if (row[i] != expected[i]) {
        return false;
      }
      external += external_memory_in_bytes(row[i]);
    }
    bool retained_memory_ok =
      row.total_memory_in_bytes(capacity) == raw_bytes + external;
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
    if (retained == 0) {
      retained_memory_ok =
        row.total_memory_in_bytes() <=
        raw_bytes + external_memory_in_bytes(*physical_first);
    }
#endif
    if (row.size() != retained || !retained_memory_ok) {
      return false;
    }
    row.shrink(0);
    if (row.size() != 0) {
      return false;
    }
#if PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
    if (row.external_memory_in_bytes() != 0 ||
        row.total_memory_in_bytes(capacity) != raw_bytes) {
      return false;
    }
#else
    if (row.total_memory_in_bytes() >
        raw_bytes + external_memory_in_bytes(*physical_first)) {
      return false;
    }
#endif
    // Destruction now sees a live, empty Impl and then frees its original
    // raw allocation once, including on any early false return above.
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000652
  @verifies PPL-SPEC-000656
  @verifies PPL-SPEC-000658
*/
using Rational_Number = Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000652
  @verifies PPL-SPEC-000656
  @verifies PPL-SPEC-000658
*/
using Integer_Number = Checked_Number<mpz_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000652
  @verifies PPL-SPEC-000656
  @verifies PPL-SPEC-000658
*/
using Native_Number = Checked_Number<long long, Extended_Number_Policy>;

/*! @verifies PPL-SPEC-000660 Checks raw backing allocation spans and
 * alignment for rational storage.
 */
bool
rational_raw_storage_has_the_promised_capacity_and_alignment() {
  return raw_capacity_contract<Rational_Number>();
}

/*! @verifies PPL-SPEC-000660 Checks raw backing allocation spans and
 * alignment for integer storage.
 */
bool
integer_raw_storage_has_the_promised_capacity_and_alignment() {
  return raw_capacity_contract<Integer_Number>();
}

/*! @verifies PPL-SPEC-000660 Checks raw backing allocation spans and
 * alignment for native storage.
 */
bool
native_raw_storage_has_the_promised_capacity_and_alignment() {
  return raw_capacity_contract<Native_Number>();
}

/*! @verifies PPL-SPEC-000652 Checks construction occupies every promised
   coefficient slot.
    @verifies PPL-SPEC-000656 Checks prefix preservation through shrinkage.
    @verifies PPL-SPEC-000658 Checks known-capacity rational storage and live
   payload accounting.
*/
bool
rational_impl_capacity_preserves_fractional_values_and_ownership() {
  return constructed_capacity_contract<Rational_Number>([](dimension_type i) {
    return Rational_Number(mpq_class(2 * i + 1, i + 1), ROUND_NOT_NEEDED);
  });
}

/*! @verifies PPL-SPEC-000652 Checks every integer slot is usable.
    @verifies PPL-SPEC-000656 Checks large owned integer prefixes survive
   shrinkage.
    @verifies PPL-SPEC-000658 Checks known-capacity owned payload accounting.
*/
bool
integer_impl_capacity_preserves_owned_large_values() {
  return constructed_capacity_contract<Integer_Number>([](dimension_type i) {
    mpz_class value(1);
    value <<= 256;
    value += i;
    if (i % 2 != 0) {
      value = -value;
    }
    return Integer_Number(value, ROUND_NOT_NEEDED);
  });
}

/*! @verifies PPL-SPEC-000652 Checks every native coefficient slot is usable.
    @verifies PPL-SPEC-000656 Checks retained exact native prefixes.
    @verifies PPL-SPEC-000658 Checks metadata/slot accounting at known
   capacity.
*/
bool
native_impl_capacity_preserves_exact_small_values() {
  return constructed_capacity_contract<Native_Number>([](dimension_type i) {
    return Native_Number(3 * static_cast<int>(i) - 7, ROUND_NOT_NEEDED);
  });
}

/*!
  \brief Count row element lifetimes across allocation and construction
    failures.
  @verifies PPL-SPEC-000652
  @verifies PPL-SPEC-000660
*/
class Lifetime_Number : public Native_Number {
public:
  static unsigned live;
  static unsigned constructions;
  static unsigned destructions;
  static unsigned copies;

  /*!
    \brief Count row element lifetimes across allocation and construction
      failures.
    @verifies PPL-SPEC-000652
    @verifies PPL-SPEC-000660
  */
  [[maybe_unused]] Lifetime_Number() : Native_Number() {
    ++live;
    ++constructions;
  }

  /*!
    \brief Count row element lifetimes across allocation and construction
      failures.
    \param value Input value inspected or supplied by this control.
    \param direction Rounding request passed to the numerical operation.
    @verifies PPL-SPEC-000652
    @verifies PPL-SPEC-000660
  */
  Lifetime_Number(const Plus_Infinity& value, Rounding_Dir direction)
    : Native_Number(value, direction) {
    ++live;
    ++constructions;
  }

  /*!
    \brief Count row element lifetimes across allocation and construction
      failures.
    \param value Input value inspected or supplied by this control.
    @verifies PPL-SPEC-000652
    @verifies PPL-SPEC-000660
  */
  [[maybe_unused]] Lifetime_Number(const Lifetime_Number& value)
    : Native_Number(value) {
    ++live;
    ++copies;
    ++constructions;
  }

  /*!
    \brief Count row element lifetimes across allocation and construction
      failures.
    @verifies PPL-SPEC-000652
    @verifies PPL-SPEC-000660
  */
  ~Lifetime_Number() {
    --live;
    ++destructions;
  }
};

unsigned Lifetime_Number::live = 0;
unsigned Lifetime_Number::constructions = 0;
unsigned Lifetime_Number::destructions = 0;
unsigned Lifetime_Number::copies = 0;

/*!
  \brief The one-element fallback reuses its already-live first coefficient.
    Supply the scalar protocol by forwarding assignment to the checked base;
    assigning a value must not start or end a Lifetime_Number lifetime.
  \param to Destination value, carrier or reference range endpoint.
  \param value Input value inspected or supplied by this control.
  \param direction Rounding request passed to the numerical operation.
  \return Arithmetic or interval result flags produced by the selected
    operation.
  @verifies PPL-SPEC-000652
  @verifies PPL-SPEC-000660
*/
[[maybe_unused]] Result
assign_r(Lifetime_Number& to, const Plus_Infinity& value,
         Rounding_Dir direction) {
  return Parma_Polyhedra_Library::assign_r(static_cast<Native_Number&>(to),
                                           value, direction);
}

/*! @verifies PPL-SPEC-000656 Checks exact construction/destruction counts
   through shrink/regrowth.
    @verifies PPL-SPEC-000660 Checks fallback first-object and complete-owner
   lifetime balance.
*/
bool
impl_capacity_growth_balances_every_coefficient_lifetime() {
  if (Lifetime_Number::live != 0) {
    return false;
  }
  Lifetime_Number::constructions = 0;
  Lifetime_Number::destructions = 0;
  Lifetime_Number::copies = 0;
  bool ok = true;
  {
    Allocation<Lifetime_Number> allocation(7);
    Row_Impl<Lifetime_Number>& row = allocation.construct();
    const unsigned inline_live = PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS ? 0 : 1;
    ok = row.size() == 0 && Lifetime_Number::live == inline_live;
    row.expand_within_capacity(7);
    ok = ok && row.size() == 7 && Lifetime_Number::live == 7;
    row.shrink(3);
    ok = ok && row.size() == 3 && Lifetime_Number::live == 3;
    row.expand_within_capacity(7);
    ok = ok && row.size() == 7 && Lifetime_Number::live == 7;
    row.shrink(0);
    ok = ok && row.size() == 0 && Lifetime_Number::live == inline_live;
  }
  return ok && Lifetime_Number::live == 0 && Lifetime_Number::copies == 0 &&
         Lifetime_Number::constructions == Lifetime_Number::destructions;
}

} // namespace

BEGIN_MAIN
DO_TEST(rational_raw_storage_has_the_promised_capacity_and_alignment);
DO_TEST(integer_raw_storage_has_the_promised_capacity_and_alignment);
DO_TEST(native_raw_storage_has_the_promised_capacity_and_alignment);
DO_TEST(rational_impl_capacity_preserves_fractional_values_and_ownership);
DO_TEST(integer_impl_capacity_preserves_owned_large_values);
DO_TEST(native_impl_capacity_preserves_exact_small_values);
DO_TEST(impl_capacity_growth_balances_every_coefficient_lifetime);
END_MAIN
