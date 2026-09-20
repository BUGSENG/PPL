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

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
END_MAIN

#else

int
main() {
  return 0;
}

#endif
