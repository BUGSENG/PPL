/* Test copy construction and assignment for grids.
   Copyright (C) 2001-2010 Roberto Bagnara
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

namespace {

// Assignment for universe and empty grids of the first ten dimensions.

/*!
  \brief Check assignment preserves empty and universe grid dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001243
*/
bool
assignment_preserves_empty_and_universe_grid_dimensions() {
  bool ok = true;
  for (unsigned int dim = 0; dim < 10; ++dim) {

    nout << "dimension: " << dim << endl;
    // Universe.
    Grid gr(dim);
    print_congruences(gr, "*** gr ***");

    Grid gr_copy(0);
    gr_copy = gr;

    Grid known_gr(dim);
    ok &= (gr_copy == known_gr);
    print_congruences(gr_copy, "*** gr_copy ***");

    if (ok) {
      // Empty.
      gr = Grid(dim, EMPTY);
      print_generators(gr, "*** gr ***");

      Grid empty_copy(0);
      empty_copy = gr;

      Grid known_empty(dim, EMPTY);
      ok &= (empty_copy == known_empty);
      print_generators(empty_copy, "*** empty_copy ***");
    }
  }

  return ok;
}

// Copy construct for universe and empty grids of the first ten dimensions.
/*!
  \brief Check copy construction preserves empty and universe grid
  dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001243
*/
bool
copy_construction_preserves_empty_and_universe_grid_dimensions() {
  bool ok = true;
  for (unsigned int dim = 0; dim < 10; ++dim) {

    nout << "dimension: " << dim << endl;
    // Universe.
    Grid gr(dim);
    print_congruences(gr, "*** gr ***");

    Grid gr_copy(gr);

    Grid known_gr(dim);
    ok &= (gr_copy == known_gr);
    print_congruences(gr_copy, "*** gr_copy ***");

    if (ok) {
      // Empty.
      gr = Grid(dim, EMPTY);
      print_generators(gr, "*** gr ***");

      Grid empty_copy(gr);

      Grid known_empty(dim, EMPTY);
      ok &= (empty_copy == known_empty);
      print_generators(empty_copy, "*** empty_copy ***");
    }
  }

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(assignment_preserves_empty_and_universe_grid_dimensions);
  DO_TEST(copy_construction_preserves_empty_and_universe_grid_dimensions);
END_MAIN
