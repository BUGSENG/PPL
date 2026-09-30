/* Test CO_Tree recovery when either backing allocation fails.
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

#include "ppl_test.hh"
#include "throw_on_allocation.hh"

#if PPL_USE_SPARSE_MATRIX

namespace {

bool
is_expected_singleton(const CO_Tree& tree) {
  CO_Tree::const_iterator i = tree.begin();
  if (tree.size() != 1 || i == tree.end() || i.index() != 3 || *i != 5)
    return false;
  return ++i == tree.end();
}

bool
test01() {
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

bool
test02() {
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

bool
test03() {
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

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
END_MAIN

#else

int
main() {
  return 0;
}

#endif
