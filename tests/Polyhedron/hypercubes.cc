/* Hypercube conversion tests.
   Copyright (C) 2015-2026 BUGSENG srl (http://bugseng.com)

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
#include "timings.hh"

namespace {

/*!
  \brief Check enumerate high dimensional unit hypercube vertices.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
enumerate_high_dimensional_unit_hypercube_vertices() {
  const dimension_type first_dim = 10;
  const dimension_type last_dim = 16;

  for (dimension_type dim = first_dim; dim <= last_dim; ++dim) {
    Constraint_System cs;
    for (dimension_type i = 0; i < dim; ++i) {
      cs.insert(Variable(i) >= 0);
      cs.insert(Variable(i) <= 1);
    }
    nout << "Converting hypercube of dim " << dim << " | ";
    C_Polyhedron ph(cs);
    start_clock();
    (void) ph.generators();
    print_clock(nout);
    const Constraint_System& min_cs = ph.minimized_constraints();
    nout << " " << std::distance(min_cs.begin(), min_cs.end());
    const Generator_System& min_gs = ph.minimized_generators();
    nout << " " << std::distance(min_gs.begin(), min_gs.end());
    nout << endl;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(enumerate_high_dimensional_unit_hypercube_vertices);
END_MAIN
