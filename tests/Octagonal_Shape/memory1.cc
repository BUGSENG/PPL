/* Test octagonal closure after temporary allocation failures.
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

namespace {

bool
test01() {
  const Variable x(0);
  const Variable y(1);
  for (unsigned reduced = 0; reduced != 2; ++reduced) {
    for (long n = 0; n != 2; ++n) {
      TOctagonal_Shape shape(2);
      shape.add_constraint(x == 1);
      shape.add_constraint(y >= 0);
      if (reduced)
        (void) shape.minimized_constraints();
      const TOctagonal_Shape original(shape);
      bool caught = false;
      // Both a fresh shape and a reduced shape need closure.  The first
      // two allocations acquire its temporary vectors; neither failure
      // may leave zeros on the stored matrix diagonal.
      Test_Allocation::countdown = n;
      try {
        (void) shape.is_empty();
      }
      catch (const std::bad_alloc&) {
        caught = true;
      }
      Test_Allocation::countdown = -1;
      if (!caught || !shape.OK() || !original.OK())
        return false;
      // Retrying closure must succeed and preserve the represented set.
      if (shape.is_empty() || shape != original || !shape.OK())
        return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
END_MAIN
