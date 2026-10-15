/* Test Grid certificates with minimized generators and dual representations.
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
#include "Grid_Certificate_defs.hh"
#include <array>

namespace {

bool
certificate_from_box_generators(unsigned fixed_coordinates) {
  Box<rt_r_oc> box(4);
  Grid literal(4);
  const std::array<int, 4> numerators = {1, -2, 7, -4};
  const std::array<int, 4> denominators = {2, 3, 2, 3};
  for (dimension_type i = 0; i != 4; ++i) {
    const Variable coordinate(i);
    if (i < fixed_coordinates) {
      box.add_constraint(denominators.at(i)*coordinate == numerators.at(i));
      literal.add_constraint(denominators.at(i)*coordinate == numerators.at(i));
    }
    else {
      // A nondegenerate interval generates the entire real coordinate
      // line in the least containing grid, including points outside it.
      box.add_constraint(coordinate > -3);
      box.add_constraint(coordinate < 4);
    }
  }
  const Box<rt_r_oc> saved_box(box);
  Grid actual(box);
  // Grid(box) builds both systems without claiming either minimized.
  // Query only the generators, retaining current nonminimal congruences.
  const Grid_Generator_System& generators = actual.minimized_grid_generators();
  const Grid generator_geometry(generators);
  if (generator_geometry != literal) {
    return false;
  }
  const Grid_Certificate certificate(actual);
  const Grid_Certificate reference(literal);
  const Grid_Certificate copy(certificate);
  Grid universe(4);
  const Grid_Certificate universe_certificate(universe);
  const int expected_order = fixed_coordinates == 0 ? 0 : 1;
  const bool certificates = certificate.compare(reference) == 0
    && reference.compare(actual) == 0 && copy.compare(certificate) == 0
    && certificate.compare(universe_certificate) == expected_order;
  // Exercise the complementary public history: minimize only congruences,
  // then let a geometric query minimize the already current generators.
  Grid reverse(box);
  const Grid congruence_geometry(reverse.minimized_congruences());
  const bool upper_bound = reverse.bounds_from_above(Variable(0));
  const bool lower_bound = reverse.bounds_from_below(Variable(0));
  const bool expected_bound = fixed_coordinates != 0;
  const Grid_Certificate reverse_certificate(reverse);
  const bool reverse_history = congruence_geometry == literal
    && upper_bound == expected_bound && lower_bound == expected_bound
    && reverse_certificate.compare(reference) == 0;
  const bool preserved = actual == literal && reverse == literal
    && box == saved_box;
  const bool invariants = certificate.OK() && actual.OK() && reverse.OK()
    && actual.space_dimension() == 4 && reverse.space_dimension() == 4;
  nout << "certificate dual history: fixed=" << fixed_coordinates
       << " certificates=" << certificates << " reverse=" << reverse_history
       << " preserved=" << preserved
       << " invariants=" << invariants << '\n';
  return certificates && reverse_history && preserved && invariants;
}

bool dual_history_universe_certificate() {
  return certificate_from_box_generators(0);
}
bool dual_history_rational_hyperplane_certificate() {
  return certificate_from_box_generators(1);
}
bool dual_history_rational_plane_certificate() {
  return certificate_from_box_generators(2);
}
bool dual_history_rational_point_certificate() {
  return certificate_from_box_generators(4);
}

} // namespace

BEGIN_MAIN
  DO_TEST(dual_history_universe_certificate);
  DO_TEST(dual_history_rational_hyperplane_certificate);
  DO_TEST(dual_history_rational_plane_certificate);
  DO_TEST(dual_history_rational_point_certificate);
END_MAIN
