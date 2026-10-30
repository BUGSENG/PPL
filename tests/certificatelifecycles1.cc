/* Test certificate defaults, snapshots and ascending geometric histories.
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
#include "H79_Certificate_defs.hh"
#include "Grid_Certificate_defs.hh"
#include <algorithm>
#include <vector>

namespace {

/*! @verifies PPL-SPEC-001371 */
bool
h79_default_is_the_zero_dimensional_universe_certificate() {
  const H79_Certificate initial;
  const H79_Certificate copied(initial);
  const C_Polyhedron scalar(0, UNIVERSE);
  const NNC_Polyhedron nnc_scalar(0, UNIVERSE);
  const H79_Certificate closed(scalar);
  const H79_Certificate nnc(nnc_scalar);
  const H79_Certificate::Compare before;
  return initial.compare(closed) == 0 && closed.compare(initial) == 0 &&
         copied.compare(initial) == 0 && initial.compare(nnc) == 0 &&
         initial.compare(scalar) == 0 && initial.compare(nnc_scalar) == 0 &&
         !before(initial, copied) && !before(copied, initial);
}

bool
grid_default_is_the_zero_dimensional_universe_certificate() {
  const Grid_Certificate initial;
  const Grid_Certificate copied(initial);
  const Grid scalar(0, UNIVERSE);
  const Grid_Certificate explicit_scalar(scalar);
  const Grid_Certificate::Compare before;
  return initial.OK() && copied.OK() && explicit_scalar.OK() &&
         initial.compare(explicit_scalar) == 0 &&
         explicit_scalar.compare(initial) == 0 &&
         copied.compare(scalar) == 0 && !initial.is_stabilizing(scalar) &&
         !before(initial, copied) && !before(copied, initial);
}

/*! @verifies PPL-SPEC-001371 */
bool
h79_affine_growth_certifies_a_containing_chain() {
  const Variable A(0), B(1);
  C_Polyhedron point(2);
  point.add_constraint(A == 0);
  point.add_constraint(B == 0);
  const H79_Certificate point_certificate(point);
  const H79_Certificate saved(point_certificate);
  C_Polyhedron line(2);
  line.add_constraint(A == 0);
  const H79_Certificate line_certificate(line);
  const C_Polyhedron plane(2);
  // The compare(Polyhedron) overload is a convergence query on an
  // ascending chain; each argument here contains the original geometry.
  return line.contains(point) && plane.contains(line) &&
         point.affine_dimension() == 0 && line.affine_dimension() == 1 &&
         plane.affine_dimension() == 2 &&
         point_certificate.compare(line) == 1 &&
         point_certificate.compare(plane) == 1 &&
         line_certificate.compare(plane) == 1 &&
         saved.compare(point_certificate) == 0 && saved.compare(point) == 0;
}

/*! @verifies PPL-SPEC-001371 */
bool
h79_dropping_facets_differs_from_moving_facets() {
  const Variable A(0);
  C_Polyhedron interval(1);
  interval.add_constraint(A >= -2);
  interval.add_constraint(A <= 3);
  const H79_Certificate certificate(interval);
  const H79_Certificate snapshot(certificate);
  C_Polyhedron extended(1);
  extended.add_constraint(A >= -2);
  extended.add_constraint(A <= 7);
  C_Polyhedron ray(1);
  ray.add_constraint(A >= -2);
  const H79_Certificate ray_certificate(ray);
  const C_Polyhedron universe(1);
  return extended.contains(interval) && ray.contains(extended) &&
         universe.contains(ray) && certificate.compare(extended) == 0 &&
         certificate.compare(ray) == 1 &&
         ray_certificate.compare(universe) == 1 &&
         snapshot.compare(certificate) == 0 &&
         snapshot.compare(interval) == 0;
}

/*! @verifies PPL-SPEC-001371 */
bool
h79_closed_box_adapters_preserve_the_same_certificate() {
  const Variable A(0);
  Rational_Box interval(1);
  interval.add_constraint(2 * A >= -3);
  interval.add_constraint(2 * A <= 5);
  const Rational_Box saved(interval);
  const H79_Certificate adapted(interval);
  C_Polyhedron literal(1);
  literal.add_constraint(2 * A >= -3);
  literal.add_constraint(2 * A <= 5);
  const H79_Certificate direct(literal);
  Rational_Box larger(1);
  larger.add_constraint(2 * A >= -3);
  larger.add_constraint(2 * A <= 11);
  Rational_Box ray(1);
  ray.add_constraint(2 * A >= -3);
  return adapted.compare(direct) == 0 && direct.compare(adapted) == 0 &&
         adapted.compare(interval) == 0 && adapted.compare(larger) == 0 &&
         adapted.compare(ray) == 1 && interval == saved;
}

bool
grid_losing_equalities_certifies_affine_growth() {
  const Variable A(0), B(1);
  Grid point(2);
  point.add_constraint(2 * A == 1);
  point.add_constraint(3 * B == -1);
  const Grid_Certificate point_certificate(point);
  const Grid_Certificate snapshot(point_certificate);
  Grid line(2);
  line.add_constraint(2 * A == 1);
  const Grid_Certificate line_certificate(line);
  const Grid plane(2);
  return line.contains(point) && plane.contains(line) &&
         point.affine_dimension() == 0 && line.affine_dimension() == 1 &&
         plane.affine_dimension() == 2 &&
         point_certificate.compare(line) == 1 &&
         point_certificate.is_stabilizing(line) &&
         line_certificate.compare(plane) == 1 &&
         line_certificate.is_stabilizing(plane) &&
         snapshot.compare(point_certificate) == 0 &&
         snapshot.compare(point) == 0 && snapshot.OK();
}

bool
grid_modulus_changes_and_losing_discreteness_are_distinct() {
  const Variable A(0);
  Grid evens(1);
  evens.add_congruence((A %= 0) / 2);
  Grid integers(1);
  integers.add_congruence(A %= 0);
  const Grid rational_line(1);
  const Grid_Certificate certificate(evens);
  const Grid_Certificate integer_certificate(integers);
  const Grid_Certificate snapshot(certificate);
  // 2Z is properly contained in Z, which is properly contained in Q.
  // Both discrete grids have one independent proper congruence. Changing
  // its modulus alone does not certify progress; dropping it does.
  return integers.strictly_contains(evens) &&
         rational_line.strictly_contains(integers) &&
         certificate.compare(integer_certificate) == 0 &&
         certificate.compare(integers) == 0 &&
         !certificate.is_stabilizing(integers) &&
         certificate.compare(rational_line) == 1 &&
         certificate.is_stabilizing(rational_line) &&
         snapshot.compare(certificate) == 0 && snapshot.compare(evens) == 0;
}

/*! @verifies PPL-SPEC-001371 */
bool
certificate_sorting_preserves_total_order_and_equivalence() {
  const Variable A(0);
  C_Polyhedron interval(1);
  interval.add_constraint(A >= 0);
  interval.add_constraint(A <= 1);
  C_Polyhedron ray(1);
  ray.add_constraint(A >= 0);
  const C_Polyhedron scalar(0), line(1);
  std::vector<H79_Certificate> certificates;
  certificates.emplace_back(interval);
  certificates.emplace_back();
  certificates.emplace_back(line);
  certificates.emplace_back(ray);
  certificates.emplace_back(scalar);
  const H79_Certificate::Compare before;
  std::sort(certificates.begin(), certificates.end(), before);
  unsigned equivalent_pairs = 0;
  for (std::size_t i = 0; i != certificates.size(); ++i) {
    if (before(certificates[i], certificates[i])) {
      return false;
    }
    for (std::size_t j = i + 1; j != certificates.size(); ++j) {
      const int forward = certificates[i].compare(certificates[j]);
      const int backward = certificates[j].compare(certificates[i]);
      if (forward != -backward || before(certificates[j], certificates[i]) ||
          before(certificates[i], certificates[j]) != (forward == 1)) {
        return false;
      }
      if (forward == 0) {
        ++equivalent_pairs;
      }
    }
  }
  // Only the default and explicit zero-dimensional universe coincide.
  return equivalent_pairs == 1;
}

} // namespace

BEGIN_MAIN
DO_TEST(h79_default_is_the_zero_dimensional_universe_certificate);
DO_TEST(grid_default_is_the_zero_dimensional_universe_certificate);
DO_TEST(h79_affine_growth_certifies_a_containing_chain);
DO_TEST(h79_dropping_facets_differs_from_moving_facets);
DO_TEST(h79_closed_box_adapters_preserve_the_same_certificate);
DO_TEST(grid_losing_equalities_certifies_affine_growth);
DO_TEST(grid_modulus_changes_and_losing_discreteness_are_distinct);
DO_TEST(certificate_sorting_preserves_total_order_and_equivalence);
END_MAIN
