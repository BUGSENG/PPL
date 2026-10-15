/* Test replacement of closed and NNC polyhedron status when loading valid dumps.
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
#include <sstream>
#include <vector>
namespace {
template <typename Domain>
bool replaces_empty_domain_and_zero_dimensional_history() {
  const Variable A(0);
  Domain affine_plane(2);
  affine_plane.add_constraint(A == 1);
  const std::vector<Domain> sources = {
    affine_plane, Domain(0, EMPTY), Domain(0), Domain(3, EMPTY),
    affine_plane, Domain(3), Domain(0), Domain(0, EMPTY), affine_plane
  };
  Domain destination(2, EMPTY);
  for (const Domain& source : sources) {
    std::ostringstream output;
    source.ascii_dump(output);
    Domain fresh;
    std::istringstream control(output.str());
    if (!fresh.ascii_load(control) || !fresh.OK() || fresh != source)
      return false;
    std::istringstream input(output.str());
    if (!destination.ascii_load(input) || !destination.OK() || destination != source)
      return false;
  }
  // The last source is A=1, so its image is the nonempty plane A=3.
  destination.affine_image(A, 2*A+1);
  Domain expected(2);
  expected.add_constraint(A == 3);
  return destination.OK() && destination == expected;
}
bool closed_polyhedron_load_replaces_previous_empty_status() {
  return replaces_empty_domain_and_zero_dimensional_history<C_Polyhedron>();
}
bool nnc_polyhedron_load_replaces_previous_empty_status() {
  return replaces_empty_domain_and_zero_dimensional_history<NNC_Polyhedron>();
}
}
BEGIN_MAIN
  DO_TEST(closed_polyhedron_load_replaces_previous_empty_status);
  DO_TEST(nnc_polyhedron_load_replaces_previous_empty_status);
END_MAIN
