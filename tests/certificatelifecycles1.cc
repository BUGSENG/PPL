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
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <utility>
#include "H79_Certificate_defs.hh"
#include "BHRZ03_Certificate_defs.hh"
#include "Grid_Certificate_defs.hh"
#include <algorithm>
#include <vector>

namespace {

template <typename PH>
concept Has_Adapted_Certificate_Comparison = requires(const H79_Certificate& c,
                                                    const PH& ph) {
  c.template compare<PH>(ph);
};

static_assert(Has_Adapted_Certificate_Comparison<Rational_Box>);
static_assert(!Has_Adapted_Certificate_Comparison<C_Polyhedron>);
static_assert(!Has_Adapted_Certificate_Comparison<NNC_Polyhedron>);

template <typename T>
concept Has_Box_Extrapolation = requires(Rational_Box& box, const T& y,
                                        const mpq_class* thresholds) {
  box.CC76_widening_assign(y);
  box.CC76_widening_assign(y, thresholds, thresholds);
  box.CC76_narrowing_assign(y);
};

/* @verifies PPL-SPEC-001371 */
struct Derived_Box : Rational_Box {};
static_assert(Has_Box_Extrapolation<Rational_Box>);
static_assert(!Has_Box_Extrapolation<Derived_Box>);
static_assert(!Has_Box_Extrapolation<int>);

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

/* @verifies PPL-SPEC-001311 */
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

/* @verifies PPL-SPEC-001311 */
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

/* @verifies PPL-SPEC-001311 */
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

/*!
 * @verifies PPL-SPEC-001371
 * @verifies PPL-SPEC-001372
 */
bool
nnc_statistics_survive_equivalent_representations_and_cache_histories() {
  const Variable A(0), B(1);
  for (unsigned topology = 0; topology != 3; ++topology) {
    NNC_Polyhedron constraints(2);
    constraints.add_constraint(topology == 2 ? A > 0 : A >= 0);
    constraints.add_constraint(topology == 0 ? A <= 1 : A < 1);
    Generator_System generators;
    generators.insert(line(B));
    generators.insert(topology == 2 ? closure_point(0*A) : point(0*A));
    generators.insert(topology == 0 ? point(A) : closure_point(A));
    if (topology == 2) {
      generators.insert(point(A, 2));
    }
    NNC_Polyhedron generated(generators);
    if (generated != constraints) {
      return false;
    }
    const H79_Certificate coarse(constraints);
    const BHRZ03_Certificate fine(constraints);
    const NNC_Polyhedron saved(constraints);
    // Alternate public normalization paths and pending redundant input. The
    // certificate must describe geometry rather than its cache history.
    for (unsigned history = 0; history != 4; ++history) {
      if (history % 2 == 0) {
        (void) generated.minimized_generators();
      }
      else {
        (void) generated.minimized_constraints();
      }
      generated.add_constraint(2*A >= -2);
      const H79_Certificate h79(generated);
      const BHRZ03_Certificate bhrz03(generated);
      if (coarse.compare(h79) != 0 || fine.compare(bhrz03) != 0
          || fine.compare(generated) != 0 || coarse.compare(generated) != 0
          || generated != saved || !generated.OK()) {
        return false;
      }
      unsigned points = 0, closure_points = 0, lines = 0, rays = 0;
      const Generator_System& gs = generated.minimized_generators();
      for (const auto& generator : std::as_const(gs)) {
        if (generator.is_point()) ++points;
        else if (generator.is_closure_point()) ++closure_points;
        else if (generator.is_line()) ++lines;
        else if (generator.is_ray()) ++rays;
      }
      // Literal descriptions: closed strip has two boundary points;
      // half-open has one point and one closure point; open has an interior
      // point plus two closure points. Every strip has one free direction.
      const unsigned expected_points = topology == 0 ? 2 : 1;
      const unsigned expected_closure_points = topology;
      if (points != expected_points || closure_points != expected_closure_points
          || lines != 1 || rays != 0) {
        return false;
      }
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001371
 * @verifies PPL-SPEC-001372
 */
bool
nnc_strict_inclusions_need_not_advance_certificate_values() {
  const Variable A(0);
  NNC_Polyhedron open(1);
  open.add_constraint(A > 0);
  open.add_constraint(A < 1);
  NNC_Polyhedron half_open(1);
  half_open.add_constraint(A >= 0);
  half_open.add_constraint(A < 1);
  NNC_Polyhedron closed(1);
  closed.add_constraint(A >= 0);
  closed.add_constraint(A <= 1);
  const H79_Certificate coarse(open);
  const BHRZ03_Certificate fine(open), half(half_open);
  // Point/closure-point count changes 3 -> 2 -> 2; visible facet count
  // stays two. A strict NNC inclusion can therefore leave both tuples equal.
  return half_open.strictly_contains(open) && closed.strictly_contains(half_open)
    && coarse.compare(half_open) == 0 && coarse.compare(closed) == 0
    && fine.compare(half_open) == 1 && fine.compare(closed) == 1
    && half.compare(closed) == 0;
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
DO_TEST(nnc_statistics_survive_equivalent_representations_and_cache_histories);
DO_TEST(nnc_strict_inclusions_need_not_advance_certificate_values);
END_MAIN
