/* Test Polyhedron::add_constrains().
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
#include <sstream>

namespace {

/*!
 * @verifies PPL-SPEC-001338
 */
bool
add_lower_dimensional_nnc_equality_to_closed_cone() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A - B >= 0);
  ph1.add_constraint(B >= 0);

  NNC_Polyhedron ph2(1);
  ph2.add_constraint(A == 0);

  Constraint_System cs = ph2.constraints();

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(cs, "*** cs ***");

  ph1.add_constraints(cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A == 0);
  known_result.add_constraint(B == 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.add_constraints(cs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
add_nnc_bounds_to_larger_closed_space() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(B >= 0);

  Constraint_System cs = ph1.constraints();

  C_Polyhedron ph2(3);
  ph2.add_constraint(A <= 2);

  print_constraints(cs, "*** cs ***");
  print_constraints(ph2, "*** ph2 ***");

  ph2.add_constraints(cs);

  C_Polyhedron known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B >= 0);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** ph2 ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-001338
*/
template <typename Poly>
bool
constraint_copy_histories() {
  const Variable x(0), y(1);
  for (unsigned history = 0; history < 5; ++history) {
    Poly target(2);
    if (history == 3) {
      Generator_System initial;
      initial.insert(point());
      initial.insert(point(4*x));
      initial.insert(line(y));
      target = Poly(initial);
    } else {
      target.add_constraint(x >= 0);
      target.add_constraint(x <= 4);
      if (history == 1 || history == 2) {
        target.minimized_generators();
      }
      if (history == 2) {
        target.add_generator(point(8*x));
      } else if (history == 4) {
        target = Poly(2, EMPTY);
      }
    }
    for (Representation r : {DENSE, SPARSE}) {
      Poly result = target;
      Constraint_System source(r);
      source.insert(x >= 1);
      source.insert(x <= 3);
      source.insert(y >= 0);
      std::ostringstream before, after;
      source.ascii_dump(before);
      result.add_constraints(source);
      source.ascii_dump(after);
      Poly expected(2, history == 4 ? EMPTY : UNIVERSE);
      expected.add_constraint(x >= 1);
      expected.add_constraint(x <= 3);
      expected.add_constraint(y >= 0);
      if (!result.OK() || result != expected || before.str() != after.str()) {
        return false;
      }
      // A borrowed receiver description must be captured before appending.
      const Poly saved = result;
      result.add_constraints(result.constraints());
      if (!result.OK() || result != saved) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks exact conjunction independently of cache history and storage.
    @verifies PPL-SPEC-001338 Checks pending generators, stale/current
    constraints, empty receivers, const input and borrowed-system insertion.
*/
bool
constraint_system_copy_across_cache_histories() {
  return constraint_copy_histories<C_Polyhedron>() &&
         constraint_copy_histories<NNC_Polyhedron>();
}

/*! Checks the unchanged adaptation and strict-topology paths.
    @verifies PPL-SPEC-001338 Checks NNC strictness, dimension padding, empty
    systems and zero-dimensional conjunction.
*/
bool
constraint_system_copy_topology_and_empty_paths() {
  const Variable x(0), y(1);
  NNC_Polyhedron open(2);
  Constraint_System strict;
  strict.insert(x > 1);
  strict.insert(y < 3);
  open.add_constraints(strict);
  NNC_Polyhedron expected(2);
  expected.add_constraint(x > 1);
  expected.add_constraint(y < 3);
  if (open != expected) {
    return false;
  }
  C_Polyhedron closed(2);
  try {
    closed.add_constraints(strict);
    return false;
  } catch (const std::invalid_argument&) {
  }
  Constraint_System lower;
  lower.insert(x >= 2);
  closed.add_constraints(lower);
  C_Polyhedron expected_closed(2);
  expected_closed.add_constraint(x >= 2);
  if (closed != expected_closed) {
    return false;
  }
  Constraint_System empty;
  empty.set_space_dimension(2);
  closed.add_constraints(empty);
  if (closed != expected_closed) {
    return false;
  }
  Constraint_System false_constant;
  false_constant.insert(Linear_Expression(1) == 0);
  C_Polyhedron zero(0);
  zero.add_constraints(false_constant);
  return zero.is_empty() && zero.space_dimension() == 0;
}

} // namespace

BEGIN_MAIN
  DO_TEST(add_lower_dimensional_nnc_equality_to_closed_cone);
  DO_TEST(add_nnc_bounds_to_larger_closed_space);
DO_TEST(constraint_system_copy_across_cache_histories);
DO_TEST(constraint_system_copy_topology_and_empty_paths);
END_MAIN
