/* Test Polyhedron::add_generators().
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

namespace {

/*!
 * @verifies PPL-SPEC-001340
 */
bool
add_nnc_boundary_points_to_open_square() {
  Variable x(0);
  Variable y(1);

  Generator_System gs1;
  gs1.insert(closure_point());
  gs1.insert(closure_point(4*x));
  gs1.insert(closure_point(4*y));
  gs1.insert(closure_point(4*x + 4*y));
  gs1.insert(point(2*x));
  gs1.insert(point(4*x + y));
  gs1.insert(point(x + 4*y));
  gs1.insert(point(3*y));

  NNC_Polyhedron ph(gs1);

  print_generators(ph, "*** ph ***");

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(point(4*x));
  gs2.insert(point(4*y));
  gs2.insert(point(4*x + 4*y));

  ph.add_generators(gs2);

  Generator_System gs3;
  gs3.insert(point());
  gs3.insert(point(4*x));
  gs3.insert(point(4*y));
  gs3.insert(point(4*x + 4*y));

  NNC_Polyhedron known_result(gs3);

  C_Polyhedron closed_ph(ph);
  C_Polyhedron closed_known_result(known_result);

  bool ok = (ph == known_result
             && closed_ph == closed_known_result);

  print_generators(ph, "*** after add_generators(gs) ***");
  print_generators(closed_ph, "*** closed_ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
nnc_singleton_keeps_ambient_dimension() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  NNC_Polyhedron ph1(3, EMPTY);

  ph1.add_generator(point(x));

  Generator_System gs;
  gs.insert(point(1*x + 0*y + 0*z));
  NNC_Polyhedron known_result(gs);

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** ph1 ***");
  print_generators(known_result, "*** known_result ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
import_closed_nnc_quadrant_generators() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point(A + B));
  gs1.insert(closure_point());
  gs1.insert(ray(A));
  gs1.insert(ray(B));
  NNC_Polyhedron ph1(gs1);

  print_generators(ph1, "*** ph1 ***");

  ph1.topological_closure_assign();
  Generator_System gs2 = ph1.minimized_generators();

  print_generators(gs2, "*** gs2 ***");

  C_Polyhedron ph2(2, EMPTY);
  ph2.add_generators(gs2);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);

  bool ok = (ph2 == known_result);

  print_generators(known_result, "*** known_result ***");

  return ok;
}


/*! Checks the closed matching-layout path and its cache fallbacks.
    @verifies PPL-SPEC-001340 Checks hull/recession semantics, pending
    descriptions, unchanged source encodings and borrowed-system insertion.
*/
bool
generator_system_copy_across_cache_histories() {
  const Variable x(0), y(1);
  for (unsigned history = 0; history < 6; ++history) {
    for (Representation r : {DENSE, SPARSE}) {
      C_Polyhedron target(2, EMPTY);
      if (history == 0 || history == 1) {
        Generator_System initial;
        initial.insert(point());
        initial.insert(point(2*x));
        initial.insert(line(y));
        target = C_Polyhedron(initial);
        if (history == 1) {
          target.minimized_constraints();
        }
      } else if (history < 5) {
        target = C_Polyhedron(2);
        target.add_constraint(x >= 0);
        target.add_constraint(x <= 2);
        if (history == 2 || history == 3) {
          target.minimized_generators();
          target.add_constraint(x <= 1);
        }
        if (history == 3) {
          target.add_constraint(x <= -1);
        }
      }
      Generator_System source(r);
      source.insert(point(4*x));
      source.insert(ray(x));
      source.insert(line(y));
      std::ostringstream before, after;
      source.ascii_dump(before);
      target.add_generators(source);
      source.ascii_dump(after);
      C_Polyhedron expected(2);
      expected.add_constraint(x >= ((history == 3 || history == 5) ? 4 : 0));
      if (!target.OK() || target != expected || before.str() != after.str()) {
        return false;
      }
      const C_Polyhedron saved = target;
      target.add_generators(target.generators());
      if (!target.OK() || target != saved) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks topology/dimension adaptation and the no-row matching path.
    @verifies PPL-SPEC-001340 Checks NNC closure support without membership,
    lower-dimensional input, empty systems and zero-dimensional insertion.
*/
bool
generator_system_copy_topology_and_empty_paths() {
  const Variable x(0), y(1);
  C_Polyhedron closed(2, EMPTY);
  closed.add_generator(point());
  closed.minimized_constraints();
  Generator_System empty;
  empty.set_space_dimension(2);
  closed.add_generators(empty);
  C_Polyhedron origin(2, EMPTY);
  origin.add_generator(point());
  if (closed != origin) {
    return false;
  }
  Generator_System lower;
  lower.insert(point(2*x));
  closed.add_generators(lower);
  C_Polyhedron segment(2);
  segment.add_constraint(x >= 0);
  segment.add_constraint(x <= 2);
  segment.add_constraint(y == 0);
  if (closed != segment) {
    return false;
  }
  NNC_Polyhedron open(2, EMPTY);
  Generator_System nnc;
  nnc.insert(closure_point());
  nnc.insert(closure_point(2*x));
  nnc.insert(point(x));
  open.add_generators(nnc);
  NNC_Polyhedron expected(2);
  expected.add_constraint(x > 0);
  expected.add_constraint(x < 2);
  expected.add_constraint(y == 0);
  if (open != expected) {
    return false;
  }
  C_Polyhedron zero(0, EMPTY);
  Generator_System zero_point;
  zero_point.insert(point());
  zero.add_generators(zero_point);
  return zero.is_universe() && zero.space_dimension() == 0;
}

/*! Checks matched companions beside unmatched fractional boundary support.
    @verifies PPL-SPEC-001340 Checks copying/recycled NNC insertion across
   companion orders and pending-generator histories.
    @verifies PPL-SPEC-001364 Checks that companion reuse does not hide an
   unmatched boundary point during closure.
*/
bool
matching_companions_preserve_fractional_boundary_support() {
  const Variable x(0), y(1);
  for (const Representation representation : {SPARSE, DENSE}) {
    for (unsigned order = 0; order != 3; ++order) {
      Generator_System rows(representation);
      rows.insert(closure_point(3*x, 2, representation));
      for (const int numerator : {-2, -1, 1, 2}) {
        if (order != 1) {
          rows.insert(closure_point(numerator*x, 2, representation));
        }
        rows.insert(point(numerator*x, 2, representation));
        if (order == 1) {
          rows.insert(closure_point(numerator*x, 2, representation));
        }
      }
      if (order == 2) {
        // Exercise a final unpaired row as well as the adjacent-pair history.
        rows.insert(closure_point(x, 3, representation));
      }
      rows.set_space_dimension(2);
      std::ostringstream entry;
      rows.ascii_dump(entry);
      NNC_Polyhedron expected(2);
      expected.add_constraint(x >= -1);
      expected.add_constraint(2*x < 3);
      expected.add_constraint(y == 0);
      NNC_Polyhedron closed(2);
      closed.add_constraint(x >= -1);
      closed.add_constraint(2*x <= 3);
      closed.add_constraint(y == 0);
      for (unsigned history = 0; history != 4; ++history) {
        NNC_Polyhedron actual(2, EMPTY);
        if (history == 0) {
          actual = NNC_Polyhedron(rows);
        } else if (history == 1) {
          Generator_System recycled(rows);
          actual.add_recycled_generators(recycled);
        } else {
          actual.add_generator(point());
          if (history == 3) {
            actual.minimized_constraints();
            actual.minimized_generators();
          }
          actual.add_generators(rows);
        }
        // Close before any query can integrate the pending-generator suffix.
        NNC_Polyhedron closure(actual);
        actual.topological_closure_assign();
        if (!actual.OK(true) || actual != closed || closure != expected) {
          return false;
        }
        actual.topological_closure_assign();
        if (actual != closed) {
          return false;
        }
      }
      std::ostringstream after;
      rows.ascii_dump(after);
      if (entry.str() != after.str()) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(matching_companions_preserve_fractional_boundary_support);
  DO_TEST(add_nnc_boundary_points_to_open_square);
  DO_TEST(nnc_singleton_keeps_ambient_dimension);
  DO_TEST(import_closed_nnc_quadrant_generators);
DO_TEST(generator_system_copy_across_cache_histories);
DO_TEST(generator_system_copy_topology_and_empty_paths);
END_MAIN
