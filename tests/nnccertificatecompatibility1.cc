/* NNC widening certificate compatibility and epsilon reconciliation.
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
#include "H79_Certificate_defs.hh"
#include "BHRZ03_Certificate_defs.hh"
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001365
  @verifies PPL-SPEC-001366
  @verifies PPL-SPEC-001371
  @verifies PPL-SPEC-001372
*/
NNC_Polyhedron
history(const NNC_Polyhedron& source, unsigned choice) {
  if (choice == 0) return NNC_Polyhedron(source.constraints());
  if (choice == 1) return NNC_Polyhedron(source.generators());
  NNC_Polyhedron result(source);
  (void) result.minimized_constraints();
  (void) result.minimized_generators();
  result.add_constraint(Linear_Expression(1) >= 0);
  return result;
}

/*! @verifies PPL-SPEC-001365
 * @verifies PPL-SPEC-001366
 * @verifies PPL-SPEC-001371
 * @verifies PPL-SPEC-001372 */
bool
check(const NNC_Polyhedron& old, const NNC_Polyhedron& current) {
  if (!current.strictly_contains(old)) return false;
  NNC_Polyhedron snapshot(old);
  const H79_Certificate coarse(snapshot);
  const BHRZ03_Certificate fine(snapshot);
  for (unsigned cache = 0; cache != 3; ++cache) {
    for (bool use_bhrz03 : {false, true}) {
      const NNC_Polyhedron previous = history(old, cache);
      NNC_Polyhedron result = history(current, cache);
      if (use_bhrz03) result.BHRZ03_widening_assign(previous);
      else result.H79_widening_assign(previous);
      if (!result.OK() || !result.contains(current) || previous != old
          || result.space_dimension() != old.space_dimension()
          || fine.compare(result) != 1
          || (!use_bhrz03 && coarse.compare(result) != 1)) {
        std::cerr << "NNC widening: cache=" << cache
                  << ", BHRZ03=" << use_bhrz03 << std::endl;
        print_constraints(old, "*** previous ***");
        print_constraints(current, "*** current ***");
        print_constraints(result, "*** widening ***");
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001371
   @verifies PPL-SPEC-001372 */
bool
strict_facets_and_excluded_vertices() {
  const Variable x(0), y(1);
  for (unsigned mask = 0; mask != 16; ++mask) {
    NNC_Polyhedron old(2);
    old.add_constraint(mask & 1 ? x > -1 : x >= -1);
    old.add_constraint(mask & 2 ? x < 1 : x <= 1);
    old.add_constraint(mask & 4 ? y > -1 : y >= -1);
    old.add_constraint(mask & 8 ? y < 1 : y <= 1);
    for (bool exclude_vertex : {false, true}) {
      NNC_Polyhedron source(old);
      if (exclude_vertex) source.add_constraint(x + 2*y > -3);
      const Constraint_System rows(source.minimized_constraints());
      std::vector<Constraint> constraints(rows.begin(), rows.end());
      for (unsigned omit = 0; omit != constraints.size(); ++omit) {
        NNC_Polyhedron larger(2);
        for (unsigned at = 0; at != constraints.size(); ++at)
          if (at != omit) larger.add_constraint(constraints[at]);
        if (larger.strictly_contains(source) && !check(source, larger))
          return false;
      }
      NNC_Polyhedron closed(source);
      closed.topological_closure_assign();
      if (closed.strictly_contains(source) && !check(source, closed))
        return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001371
   @verifies PPL-SPEC-001372 */
bool
affine_and_lineality_growth() {
  const Variable x(0), y(1), z(2);
  NNC_Polyhedron point(3);
  point.add_constraint(x == 0);
  point.add_constraint(y == 0);
  point.add_constraint(z == 0);
  NNC_Polyhedron strip(3);
  strip.add_constraint(x > -1);
  strip.add_constraint(x < 1);
  strip.add_constraint(z == 0);
  NNC_Polyhedron plane(3);
  plane.add_constraint(z == 0);
  const NNC_Polyhedron universe(3);
  return check(point, strip) && check(strip, plane) && check(plane, universe);
}

/*! @verifies PPL-SPEC-001366
 * @verifies PPL-SPEC-001372 */
bool
four_dimensional_strict_slopes_need_epsilon_reconciliation() {
  const Variable x(0), y(1), z(2), w(3);
  NNC_Polyhedron old(4);
  old.add_constraint(x >= 0);
  old.add_constraint(y >= 0);
  old.add_constraint(z >= 0);
  old.add_constraint(w >= 0);
  old.add_constraint(x + 2*y + 2*z + 2*w > 0);
  NNC_Polyhedron current(4);
  current.add_constraint(y >= 0);
  current.add_constraint(z >= 0);
  current.add_constraint(w >= 0);
  const Linear_Expression slopes[] = {
    x + y + 2*z + 2*w, x + 2*y + z + 2*w, x + 2*y + 2*z + w
  };
  for (const auto& slope : slopes) current.add_constraint(slope > 0);
  // Independent face counts: the old orthant excludes just its origin;
  // the enlarged cone has three distinct excluded facets instead.
  const Constraint_System& old_rows = old.minimized_constraints();
  const Constraint_System& current_rows = current.minimized_constraints();
  if (std::distance(old_rows.begin(), old_rows.end()) != 5
      || std::distance(current_rows.begin(), current_rows.end()) != 6)
    return false;
  if (!check(old, current)) return false;
  for (unsigned cache = 0; cache != 3; ++cache) {
    const NNC_Polyhedron previous = history(old, cache);
    NNC_Polyhedron result = history(current, cache);
    result.BHRZ03_widening_assign(previous);
    bool retained_strict_bound = false;
    for (const auto& slope : slopes) {
      NNC_Polyhedron outer(4);
      outer.add_constraint(y >= 0);
      outer.add_constraint(z >= 0);
      outer.add_constraint(w >= 0);
      outer.add_constraint(slope > 0);
      retained_strict_bound = retained_strict_bound || outer.contains(result);
    }
    if (!retained_strict_bound) return false;
  }
  // H79 keeps the common facets y, z, w >= 0 (the canonical lift of old
  // has the strict row x + y + z + w > 0, which no strict facet of current
  // matches); BHRZ03 must stay inside H79; neither result may depend on the
  // representation history (PPL-SPEC-001365, PPL-SPEC-001366).
  NNC_Polyhedron common_facets(4);
  common_facets.add_constraint(y >= 0);
  common_facets.add_constraint(z >= 0);
  common_facets.add_constraint(w >= 0);
  NNC_Polyhedron first_h79(4, EMPTY);
  NNC_Polyhedron first_bhrz03(4, EMPTY);
  for (unsigned cache = 0; cache != 3; ++cache) {
    const NNC_Polyhedron previous = history(old, cache);
    NNC_Polyhedron h79 = history(current, cache);
    h79.H79_widening_assign(previous);
    NNC_Polyhedron bhrz03 = history(current, cache);
    bhrz03.BHRZ03_widening_assign(previous);
    if (!common_facets.contains(h79) || !h79.contains(bhrz03)) return false;
    if (cache == 0) {
      first_h79 = h79;
      first_bhrz03 = bhrz03;
    }
    else if (h79 != first_h79 || bhrz03 != first_bhrz03) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001371
   @verifies PPL-SPEC-001372 */
bool
ascending_histories_and_nonprogressing_join_control() {
  const Variable x(0);
  NNC_Polyhedron initial(1);
  initial.add_constraint(x > 0);
  initial.add_constraint(x < 1);
  NNC_Polyhedron moved(1);
  moved.add_constraint(x > 0);
  moved.add_constraint(x < 2);
  const H79_Certificate coarse(initial);
  const BHRZ03_Certificate fine(initial);
  // A moving facet has no certificate progress: replacing widening with
  // ordinary convex join must not satisfy the compatibility assertion.
  if (!moved.strictly_contains(initial) || coarse.compare(moved) != 0
      || fine.compare(moved) != 0) return false;
  for (bool use_bhrz03 : {false, true}) {
    NNC_Polyhedron value(initial);
    unsigned unchanged_tail = 0;
    // Eight strictly growing proposals cover both topology changes and a
    // stable tail while keeping checked 8-bit intermediates representable.
    for (unsigned step = 2; step != 10; ++step) {
      NNC_Polyhedron target(1);
      target.add_constraint(step < 4 ? x > 0 : x >= 0);
      target.add_constraint(x < step);
      NNC_Polyhedron previous(value);
      NNC_Polyhedron snapshot(previous);
      const H79_Certificate h(snapshot);
      const BHRZ03_Certificate b(snapshot);
      value.upper_bound_assign(target);
      const NNC_Polyhedron joined(value);
      if (use_bhrz03) value.BHRZ03_widening_assign(previous);
      else value.H79_widening_assign(previous);
      if (!value.OK() || !value.contains(joined) || !value.contains(previous))
        return false;
      if (value != previous
          && (b.compare(value) != 1 || (!use_bhrz03 && h.compare(value) != 1)))
        return false;
      unchanged_tail = value == previous ? unchanged_tail + 1 : 0;
    }
    if (unchanged_tail < 4) return false;
  }
  return true;
}


/*! @verifies PPL-SPEC-001371
 * @verifies PPL-SPEC-001372 */
template <typename Certificate, typename Widening>
bool
powerset_history(Widening widening) {
  const Variable x(0);
  Pointset_Powerset<NNC_Polyhedron> value(1, EMPTY);
  for (int offset : {0, 2}) {
    NNC_Polyhedron interval(1);
    interval.add_constraint(x > offset);
    interval.add_constraint(x < offset + 1);
    value.add_disjunct(interval);
  }
  unsigned unchanged_tail = 0;
  for (int step = 2; step != 10; ++step) {
    Pointset_Powerset<NNC_Polyhedron> previous(value), target(1, EMPTY);
    const Pointset_Powerset<NNC_Polyhedron> saved(previous);
    for (int offset : {0, 2}) {
      NNC_Polyhedron interval(1);
      interval.add_constraint(step < 4 || offset != 0 ? x > offset
                                                     : x >= offset);
      interval.add_constraint(x < offset + step);
      target.add_disjunct(interval);
    }
    value.upper_bound_assign(target);
    const Pointset_Powerset<NNC_Polyhedron> joined(value);
    value.template BHZ03_widening_assign<Certificate>(previous, widening);
    if (!value.OK() || !value.geometrically_covers(joined)
        || !previous.geometrically_equals(saved)) return false;
    unchanged_tail = value.geometrically_equals(previous)
      ? unchanged_tail + 1 : 0;
  }
  return unchanged_tail >= 4;
}

/* @verifies PPL-SPEC-001428 */
bool
nnc_powerset_ascending_histories() {
  return powerset_history<H79_Certificate>(
           widen_fun_ref<Polyhedron>(&Polyhedron::H79_widening_assign))
    && powerset_history<BHRZ03_Certificate>(
           widen_fun_ref<Polyhedron>(&Polyhedron::H79_widening_assign))
    && powerset_history<BHRZ03_Certificate>(
           widen_fun_ref<Polyhedron>(&Polyhedron::BHRZ03_widening_assign));
}

} // namespace

BEGIN_MAIN
  DO_TEST(strict_facets_and_excluded_vertices);
  DO_TEST(affine_and_lineality_growth);
  DO_TEST(four_dimensional_strict_slopes_need_epsilon_reconciliation);
  DO_TEST(ascending_histories_and_nonprogressing_join_control);
  DO_TEST(nnc_powerset_ascending_histories);
END_MAIN
