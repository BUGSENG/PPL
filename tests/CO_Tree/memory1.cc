/* Test CO_Tree recovery from allocation and range-construction failures.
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
#include "throw_on_allocation.hh"
#include <array>


namespace {

/*!
  @verifies PPL-SPEC-000603
*/
bool
is_expected_singleton(const CO_Tree& tree) {
  CO_Tree::const_iterator i = tree.begin();
  if (tree.size() != 1 || i == tree.end() || i.index() != 3 || *i != 5)
    return false;
  return ++i == tree.end();
}

/*! @verifies PPL-SPEC-000603 Checks cleanup, source preservation and retry after each copy backing allocation fails.
*/
bool
copy_allocation_failures_preserve_the_source_and_allow_retry() {
  CO_Tree source;
  source.insert(3, 5);
  for (long n = 0; n != 2; ++n) {
    bool caught = false;
    Test_Allocation::countdown = n;
    try {
      CO_Tree copy(source);
    }
    catch (const std::bad_alloc&) {
      caught = true;
    }
    const long remaining = Test_Allocation::countdown;
    Test_Allocation::countdown = -1;
    if (!caught) {
      nout << "copy construction: allocation failure not caught; countdown="
           << n << ", remaining=" << remaining << endl;
      return false;
    }
    if (!is_expected_singleton(source)) {
      nout << "copy construction: source changed after allocation failure "
           << n << endl;
      return false;
    }
    CO_Tree copy(source);
    if (!is_expected_singleton(copy)) {
      nout << "copy construction: retry failed after allocation failure "
           << n << endl;
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000603 Checks reusable empty assignment failure states and later successful retry.
*/
bool
assignment_allocation_failures_leave_a_reusable_empty_target() {
  CO_Tree source;
  source.insert(3, 5);
  for (long n = 0; n != 2; ++n) {
    CO_Tree target;
    target.insert(0, 1);
    bool caught = false;
    Test_Allocation::countdown = n;
    try {
      target = source;
    }
    catch (const std::bad_alloc&) {
      caught = true;
    }
    const long remaining = Test_Allocation::countdown;
    Test_Allocation::countdown = -1;
    if (!caught) {
      nout << "copy assignment: allocation failure not caught; countdown="
           << n << ", remaining=" << remaining << endl;
      return false;
    }
    // Assignment may clear the target, but must preserve a valid empty
    // tree, including both its cached end iterators.
    if (!is_expected_singleton(source) || !target.empty()
        || target.begin() != target.end()
        || target.cbegin() != target.cend()) {
      nout << "copy assignment: invalid tree after allocation failure "
           << n << endl;
      return false;
    }
    target = source;
    if (!is_expected_singleton(target)) {
      nout << "copy assignment: retry failed after allocation failure "
           << n << endl;
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000624 Checks both growth/shrink array failures preserve values and limb owners before retry.
*/
bool
resize_allocation_failures_preserve_values_and_limb_ownership() {
  // Both growth and shrinking allocate the two new backing arrays before
  // consuming any coefficient. Failure at either allocation must preserve
  // every value and its owner, and leave the operation safe to retry.
  Coefficient values[] = { 5, -7, 11 };
#if PPL_COEFFICIENT_BITS == 0
  for (unsigned k = 0; k != 3; ++k)
    mpz_mul_2exp(values[k].get_mpz_t(), values[k].get_mpz_t(), 1024 + 17*k);
#endif
  for (unsigned growing = 0; growing != 2; ++growing) {
    const unsigned original_size = growing ? 2 : 3;
    for (long n = 0; n != 2; ++n) {
      CO_Tree tree;
#if PPL_COEFFICIENT_BITS == 0
      const mp_limb_t* limbs[3];
#endif
      for (unsigned k = 0; k != original_size; ++k) {
        tree.insert(2*k + 1, values[k]);
#if PPL_COEFFICIENT_BITS == 0
        limbs[k] = mpz_limbs_read((*tree.bisect(2*k + 1)).get_mpz_t());
#endif
      }
      bool caught = false;
      Test_Allocation::countdown = n;
      try {
        if (growing)
          tree.insert(5, values[2]);
        else
          tree.erase(5);
      }
      catch (const std::bad_alloc&) {
        caught = true;
      }
      const long remaining = Test_Allocation::countdown;
      Test_Allocation::countdown = -1;
      if (!caught) {
        nout << "tree rebuild: allocation failure not caught; growing="
             << growing << ", countdown=" << n
             << ", remaining=" << remaining << endl;
        return false;
      }
      if (tree.size() != original_size)
        return false;
      CO_Tree::const_iterator i = tree.begin();
      for (unsigned k = 0; k != original_size; ++k, ++i) {
        if (i == tree.end() || i.index() != 2*k + 1 || *i != values[k])
          return false;
#if PPL_COEFFICIENT_BITS == 0
        if (mpz_limbs_read((*i).get_mpz_t()) != limbs[k])
          return false;
#endif
      }
      if (i != tree.end())
        return false;

      if (growing)
        tree.insert(5, values[2]);
      else
        tree.erase(5);
      const unsigned final_size = growing ? 3 : 2;
      if (tree.size() != final_size)
        return false;
      i = tree.begin();
      for (unsigned k = 0; k != final_size; ++k, ++i) {
        if (i == tree.end() || i.index() != 2*k + 1 || *i != values[k])
          return false;
#if PPL_COEFFICIENT_BITS == 0
        if (k < 2 && mpz_limbs_read((*i).get_mpz_t()) != limbs[k])
          return false;
#endif
      }
      if (i != tree.end())
        return false;
    }
  }
  return true;
}


// These iterator operations may throw without relying on GMP allocation hooks.
/*!
  @verifies PPL-SPEC-000604
*/
struct Iterator_Failure {};

/*!
  @verifies PPL-SPEC-000604
*/
class Throwing_Iterator {
public:
  typedef std::input_iterator_tag iterator_category;
  typedef Coefficient value_type;
  typedef std::ptrdiff_t difference_type;
  typedef const Coefficient* pointer;
  typedef const Coefficient& reference;
  /*!
    @verifies PPL-SPEC-000604
  */
  enum Operation { READ_INDEX, DEREFERENCE, INCREMENT };

  /*!
    @verifies PPL-SPEC-000604
  */
  Throwing_Iterator(const std::array<Coefficient, 7>& values,
                    Operation operation,
                    dimension_type failure)
    : values_(&values), position_(0), operation_(operation), failure_(failure) {
  }

  /*!
    @verifies PPL-SPEC-000604
  */
  dimension_type index() const {
    fail(READ_INDEX);
    return 2*position_ + 1;
  }

  /*!
    @verifies PPL-SPEC-000604
  */
  reference operator*() const {
    fail(DEREFERENCE);
    return values_->at(position_);
  }

  // Complete the input-iterator interface, including operations not used
  // by the range constructor.
  /*! \brief
    Access the element at the current input position by pointer.

    Dereferencing performs the same checks and can raise the same injected
    failure as operator*().

    \return
    The address of the element obtained by dereferencing this iterator.

    @verifies PPL-SPEC-000604
  */
  [[maybe_unused]] pointer operator->() const {
    return &operator*();
  }

  /*!
    @verifies PPL-SPEC-000604
  */
  Throwing_Iterator& operator++() {
    fail(INCREMENT);
    ++position_;
    return *this;
  }

  /*!
    @verifies PPL-SPEC-000604
  */
  [[maybe_unused]] Throwing_Iterator operator++(int) {
    Throwing_Iterator previous(*this);
    ++*this;
    return previous;
  }

  /*! \brief
    Compare the source and position of two throwing input iterators.

    \return
    True when both the source pointer and position agree.

    \param other
    Iterator whose source and position are compared.

    @verifies PPL-SPEC-000604
  */
  bool operator==(const Throwing_Iterator& other) const {
    return values_ == other.values_ && position_ == other.position_;
  }

  /*! \brief
    Compare two input-iterator positions for inequality.

    \return
    True exactly when the iterators compare unequal.

    \param other
    Iterator to compare with this one.

    @verifies PPL-SPEC-000604
  */
  [[maybe_unused]] bool operator!=(const Throwing_Iterator& other) const {
    return !(*this == other);
  }

private:
  /*! \brief
    Inject an iterator failure at the configured operation and position.

    \param operation
    Iterator operation being attempted.

    \exception Iterator_Failure
    Both the operation and current position match the configured failure.

    @verifies PPL-SPEC-000604
  */
  void fail(Operation operation) const {
    if (operation_ == operation && position_ == failure_)
      throw Iterator_Failure();
  }

  const std::array<Coefficient, 7>* values_;
  dimension_type position_;
  Operation operation_;
  dimension_type failure_;
};

/*! @verifies PPL-SPEC-000604 Checks cleanup after key, dereference and advancement exceptions in counted input.
*/
bool
range_construction_releases_allocations_after_iterator_exceptions() {
  std::array<Coefficient, 7> values = {{5, -7, 11, -13, 17, -19, 23}};
#if PPL_COEFFICIENT_BITS == 0
  for (unsigned k = 0; k != 7; ++k)
    mpz_mul_2exp(values[k].get_mpz_t(), values[k].get_mpz_t(), 1024 + 17*k);
#endif
  const dimension_type sizes[] = {0, 1, 2, 3, 7};
  const Throwing_Iterator::Operation operations[] = {
    Throwing_Iterator::READ_INDEX,
    Throwing_Iterator::DEREFERENCE,
    Throwing_Iterator::INCREMENT
  };
  for (dimension_type n : sizes) {
    // Warm up any diagnostic/cache state before checking allocation balance.
    {
      CO_Tree tree(Throwing_Iterator(values, operations[0], n), n);
      CO_Tree::const_iterator i = tree.begin();
      for (dimension_type k = 0; k != n; ++k, ++i)
        if (i == tree.end() || i.index() != 2*k + 1 || *i != values[k])
          return false;
      if (tree.size() != n || i != tree.end())
        return false;
    }
    for (Throwing_Iterator::Operation operation : operations) {
      for (dimension_type failure = 0; failure != n; ++failure) {
        const long before = Test_Allocation::outstanding;
        bool caught = false;
        try {
          CO_Tree tree(Throwing_Iterator(values, operation, failure), n);
        }
        catch (const Iterator_Failure&) {
          caught = true;
        }
        const long after = Test_Allocation::outstanding;
        if (!caught || before != after) {
          nout << "range construction: n=" << n
               << ", operation=" << operation << ", failure=" << failure
               << ", outstanding delta=" << after - before << endl;
          return false;
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(copy_allocation_failures_preserve_the_source_and_allow_retry);
  DO_TEST(assignment_allocation_failures_leave_a_reusable_empty_target);
  DO_TEST(resize_allocation_failures_preserve_values_and_limb_ownership);
  DO_TEST(range_construction_releases_allocations_after_iterator_exceptions);
END_MAIN
