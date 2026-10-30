/* Box invariant diagnostics and explicit empty assignment.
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

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include <ppl.hh>
#include <iostream>
using namespace Parma_Polyhedra_Library;

namespace {

/*! @verifies PPL-SPEC-001220 Checks direct public invariant queries without
   automatic or explicit library initialization.
    @verifies PPL-SPEC-001221 Checks direct public empty assignment without
   initialization, including zero dimensions and independent copies.
*/
bool
states_without_initialization() {
  Rational_Box nonempty(2, UNIVERSE), zero(0, UNIVERSE);
  const Rational_Box independent(nonempty);
  if (!nonempty.OK() || !zero.OK() || !independent.OK()) {
    return false;
  }
  nonempty.set_empty();
  zero.set_empty();
  return nonempty.OK() && zero.OK() && independent.OK() &&
         nonempty.is_empty() && zero.is_empty() && !independent.is_empty() &&
         nonempty.space_dimension() == 2 && zero.space_dimension() == 0;
}
} // namespace

int
main() {
  const bool result = states_without_initialization();
  if (!result) {
    std::cerr << "Public Box state contracts failed.\n";
  }
  return result ? 0 : 1;
}
