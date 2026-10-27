/* Test Polyhedron::minimized_generators().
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

#include "ppl_test.hh"

namespace {

/*!
 * @verifies PPL-SPEC-001327
 */
bool
minimized_generators_roundtrip_zero_dimensional_nnc_universe() {
  NNC_Polyhedron ph1;

  Generator_System gs = ph1.minimized_generators();

  NNC_Polyhedron ph2(gs);

  bool ok = (ph1 == ph2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(gs, "*** gs ***");
  print_generators(ph2, "*** ph2 ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(minimized_generators_roundtrip_zero_dimensional_nnc_universe);
END_MAIN
