/* Program-wide identity of immutable public constants.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "constantaddresses.hh"
#include <iostream>

/*! @verifies PPL-SPEC-001584 Checks that format metadata has complete
    definitions and the same immutable objects in independent translation units.
    @verifies PPL-SPEC-000661 Checks shared immutable property defaults.
*/
int
main() {
  const Constant_Addresses local{PPL_TEST_CONSTANT_ADDRESSES};
  if (local != remote_constant_addresses()) {
    std::cerr << "Public constant identities differ between translation units.\n";
    return 1;
  }
  return 0;
}
