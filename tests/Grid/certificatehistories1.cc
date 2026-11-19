/* Test Grid certificates with minimized generators and dual representations.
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
#include "Grid_Certificate_defs.hh"
#include <array>
#include <vector>

namespace {

/* @verifies PPL-SPEC-001311 */
bool
certificate_from_box_generators(unsigned fixed_coordinates) {
  Box<rt_r_oc> box(4);
  Grid literal(4);
  const std::array<int, 4> numerators = {1, -2, 7, -4};
  const std::array<int, 4> denominators = {2, 3, 2, 3};
  for (dimension_type i = 0; i != 4; ++i) {
    const Variable coordinate(i);
    if (i < fixed_coordinates) {
      box.add_constraint(denominators.at(i) * coordinate == numerators.at(i));
      literal.add_constraint(denominators.at(i) * coordinate ==
                             numerators.at(i));
    } else {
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
  const Grid_Generator_System& generators =
    actual.minimized_grid_generators();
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
  const bool certificates =
    certificate.compare(reference) == 0 && reference.compare(actual) == 0 &&
    copy.compare(certificate) == 0 &&
    certificate.compare(universe_certificate) == expected_order;
  // Exercise the complementary public history: minimize only congruences,
  // then let a geometric query minimize the already current generators.
  Grid reverse(box);
  const Grid congruence_geometry(reverse.minimized_congruences());
  const bool upper_bound = reverse.bounds_from_above(Variable(0));
  const bool lower_bound = reverse.bounds_from_below(Variable(0));
  const bool expected_bound = fixed_coordinates != 0;
  const Grid_Certificate reverse_certificate(reverse);
  const bool reverse_history = congruence_geometry == literal &&
                               upper_bound == expected_bound &&
                               lower_bound == expected_bound &&
                               reverse_certificate.compare(reference) == 0;
  const bool preserved =
    actual == literal && reverse == literal && box == saved_box;
  const bool invariants = certificate.OK() && actual.OK() && reverse.OK() &&
                          actual.space_dimension() == 4 &&
                          reverse.space_dimension() == 4;
  nout << "certificate dual history: fixed=" << fixed_coordinates
       << " certificates=" << certificates << " reverse=" << reverse_history
       << " preserved=" << preserved << " invariants=" << invariants << '\n';
  return certificates && reverse_history && preserved && invariants;
}

/*!
  \brief Check dual history universe certificate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001311
*/
bool
dual_history_universe_certificate() {
  return certificate_from_box_generators(0);
}

/*!
  \brief Check dual history rational hyperplane certificate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001311
*/
bool
dual_history_rational_hyperplane_certificate() {
  return certificate_from_box_generators(1);
}

/*!
  \brief Check dual history rational plane certificate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001311
*/
bool
dual_history_rational_plane_certificate() {
  return certificate_from_box_generators(2);
}

/*!
  \brief Check dual history rational point certificate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001311
*/
bool
dual_history_rational_point_certificate() {
  return certificate_from_box_generators(4);
}

/*!
  \brief Check box grid is certified before either current system is
  minimized.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001311
*/
bool
box_grid_is_certified_before_either_current_system_is_minimized() {
  for (dimension_type fixed = 0; fixed != 5; ++fixed) {
    Box<rt_r_oc> box(4);
    Grid literal(4);
    for (dimension_type i = 0; i != 4; ++i) {
      const Variable coordinate(i);
      if (i < fixed) {
        box.add_constraint((int(i) + 2) * coordinate == 2 * int(i) + 1);
        literal.add_constraint((int(i) + 2) * coordinate == 2 * int(i) + 1);
      } else {
        box.add_constraint(coordinate > -2);
        box.add_constraint(coordinate < 3);
      }
    }
    Grid actual(box);
    // No query is allowed before this certificate: Grid(box) has two current
    // representations and neither has been declared minimized.
    const Grid_Certificate actual_certificate(actual);
    const Grid_Certificate literal_certificate(literal);
    if (actual_certificate.compare(literal_certificate) != 0 ||
        literal_certificate.compare(actual) != 0 || actual != literal ||
        !actual.OK() || !literal.OK()) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001311 */
Grid
literal_rank_grid(unsigned equalities, unsigned discrete_axes) {
  Grid value(4);
  const int periods[] = {3, 5, 5, 3};
  for (dimension_type i = 0; i != 4; ++i) {
    const Variable coordinate(i);
    if (i < equalities) {
      value.add_constraint((int(i) + 2) * coordinate == 2 * int(i) + 1);
    } else if (i < equalities + discrete_axes) {
      value.add_congruence(((int(i) + 2)* coordinate %= 1) /
                           periods[i]);
    }
  }
  return value;
}

/*!
  \brief Check certificate comparisons follow affine codimension then
  discrete rank.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001311
*/
bool
certificate_comparisons_follow_affine_codimension_then_discrete_rank() {
  std::vector<Grid> grids;
  std::vector<Grid_Certificate> certificates;
  std::vector<std::pair<unsigned, unsigned>> ranks;
  for (unsigned fixed = 0; fixed != 5; ++fixed) {
    for (unsigned discrete = 0; discrete != 5 - fixed; ++discrete) {
      grids.push_back(literal_rank_grid(fixed, discrete));
      certificates.emplace_back(grids.back());
      ranks.emplace_back(fixed, discrete);
    }
  }
  for (unsigned i = 0; i != ranks.size(); ++i) {
    for (unsigned j = 0; j != ranks.size(); ++j) {
      const int expected = ranks[i] < ranks[j]    ? -1
                           : ranks[i] == ranks[j] ? 0
                                                  : 1;
      if (certificates[i].compare(certificates[j]) != expected ||
          certificates[i].compare(grids[j]) != expected ||
          certificates[j].compare(certificates[i]) != -expected) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(dual_history_universe_certificate);
DO_TEST(dual_history_rational_hyperplane_certificate);
DO_TEST(dual_history_rational_plane_certificate);
DO_TEST(dual_history_rational_point_certificate);
DO_TEST(box_grid_is_certified_before_either_current_system_is_minimized);
DO_TEST(certificate_comparisons_follow_affine_codimension_then_discrete_rank);
END_MAIN
