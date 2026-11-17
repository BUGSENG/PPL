/* Test Polyhedron::difference_assign().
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
#include <type_traits>

namespace {

/*!
 * @verifies PPL-SPEC-001343
 */
bool
nnc_square_minus_boundary_line_opens_facet() {
  Variable x(0);
  Variable y(1);

  Generator_System gs1;
  gs1.insert(point(0*x + 0*y));
  gs1.insert(point(0*x + 3*y));
  gs1.insert(point(3*x + 0*y));
  gs1.insert(point(3*x + 3*y));

  NNC_Polyhedron ph1(gs1);

  print_constraints(ph1, "*** ph1 ***");

  Constraint_System cs2;
  cs2.insert(1*x + 0*y == 0);

  NNC_Polyhedron ph2(cs2);

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron computed_result = ph1;

  computed_result.difference_assign(ph2);

  Generator_System gs_known_result;
  gs_known_result.insert(closure_point(0*x + 0*y));
  gs_known_result.insert(closure_point(0*x + 3*y));
  gs_known_result.insert(point(3*x + 0*y));
  gs_known_result.insert(point(3*x + 3*y));

  NNC_Polyhedron known_result(gs_known_result);

  bool ok = (computed_result == known_result);

  print_generators(computed_result, "*** after difference_assign ***");
  print_generators(known_result, "*** known_result ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001343
 */
bool
quadrant_minus_open_halfspace_keeps_closed_cut() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(B >= 0);

  NNC_Polyhedron ph2(2);
  ph2.add_constraint(A > 2);
  ph2.add_constraint(B >= 0);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.difference_assign(ph2);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B >= 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.difference_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001343
 */
bool
unbounded_polygon_difference_keeps_upper_wedge() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs1;
  cs1.insert(x >= 0);
  cs1.insert(y >= 0);
  cs1.insert(x <= 4);
  cs1.insert(x - 2*y <= 2);

  C_Polyhedron ph1(cs1);

  print_constraints(ph1, "*** ph1 ***");

  Constraint_System cs2;
  cs2.insert(x >= 0);
  cs2.insert(y >= 0);
  cs2.insert(x <= 4);
  cs2.insert(y <= 5);
  cs2.insert(x - 2*y <= 2);
  cs2.insert(x + y <= 7);

  C_Polyhedron ph2(cs2);

  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron computed_result = ph1;
  computed_result.difference_assign(ph2);

  Generator_System gs_known_result;
  gs_known_result.insert(point(0*x + 5*y));
  gs_known_result.insert(point(4*x + 3*y));
  gs_known_result.insert(ray(0*x + 1*y));

  C_Polyhedron known_result(gs_known_result);

  bool ok = (computed_result == known_result);

  print_constraints(computed_result, "*** after difference_assign ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001343
 */
bool
universe_minus_latent_empty_is_unchanged() {
  Variable A(0);

  C_Polyhedron ph1(1);

  C_Polyhedron ph2(1);
  ph2.add_constraint(A >= 1);
  ph2.add_constraint(A <= 0);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.difference_assign(ph2);

  C_Polyhedron known_result(1);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.difference_assign(ph2) ***");

  return ok;
}


// Literal halfspace complements and restored hulls provide independent oracles.
/*!
  @verifies PPL-SPEC-001343
*/
template <typename PH>
bool
difference_result_for_topology() {
  for (const Representation rep : {DENSE, SPARSE}) {
    for (const dimension_type dim : {1U, 2U, 8U, 16U}) {
      const Variable a(0);
      for (unsigned kind = 0; kind < 8; ++kind) {
        Constraint_System cs(rep);
        cs.set_space_dimension(dim);
        if (kind == 7) {
          for (dimension_type i = 0; i < dim; ++i) {
            cs.insert(Variable(i) == 0);
          }
        }
        else if (kind != 6) {
          cs.insert(a >= -1);
          cs.insert(a <= 2);
          if (dim > 1) {
            cs.insert(Variable(1) >= -1);
            cs.insert(Variable(1) <= 2);
          }
        }
        const PH entry = kind == 0 ? PH(dim, EMPTY) : PH(cs);
        for (unsigned history = 0; history < 3; ++history) {
          PH actual(entry), alias(entry), expected(entry);
          {
            PH operand(dim);
            if (kind == 1) {
              operand = PH(dim, EMPTY);
            }
            else if (kind == 3 || kind == 7) {
              operand.add_constraint(a >= 3);
            }
            else if (kind == 5) {
              operand.add_constraint(a == 0);
            }
            else if (kind != 2) {
              operand.add_constraint(a >= 0);
            }
            if (kind == 2) {
              expected = PH(dim, EMPTY);
            }
            else if (kind == 4 || kind == 6) {
              if constexpr (std::is_same_v<PH, C_Polyhedron>) {
                expected.add_constraint(a <= 0);
              }
              else {
                expected.add_constraint(a < 0);
              }
            }
            if (history != 0) {
              actual.minimized_constraints();
              actual.minimized_generators();
              operand.minimized_constraints();
              operand.minimized_generators();
            }
            if (history == 2) {
              actual.add_constraint(a >= -2);
              if (kind == 6) {
                expected.add_constraint(a >= -2);
              }
            }
            alias = actual;
            const PH operand_copy(operand);
            actual.poly_difference_assign(operand);
            alias.difference_assign(operand);
            if (operand != operand_copy) {
              return false;
            }
          }
          // Both the operand and the implementation's temporary are gone.
          if (actual != expected || alias != expected || !actual.OK()
              || !alias.OK() || actual.space_dimension() != dim) {
            return false;
          }
          PH self(actual);
          self.poly_difference_assign(self);
          if (!self.is_empty() || !self.OK()) {
            return false;
          }
          actual.intersection_assign(PH(dim, EMPTY));
          if (!actual.is_empty() || alias != expected) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001343
 */
bool
closed_difference_results_own_their_representations() {
  return difference_result_for_topology<C_Polyhedron>();
}

/*!
 * @verifies PPL-SPEC-001343
 */
bool
nnc_difference_results_own_their_representations() {
  return difference_result_for_topology<NNC_Polyhedron>();
}


/*!
  @verifies PPL-SPEC-001343
*/
template <typename PH>
bool
difference_rejects_operand(PH& receiver, const Polyhedron& operand) {
  const PH before(receiver);
  for (const bool alias : {false, true}) {
    bool rejected = false;
    try {
      if (alias) {
        receiver.difference_assign(operand);
      }
      else {
        receiver.poly_difference_assign(operand);
      }
    }
    catch (const std::invalid_argument&) {
      rejected = true;
    }
    if (!rejected || receiver != before) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001343
 */
bool
difference_rejects_incompatible_operands_before_mutation() {
  for (const Degenerate_Element kind : {UNIVERSE, EMPTY}) {
    C_Polyhedron closed(2, kind), closed_larger(3, kind);
    NNC_Polyhedron nnc(2, kind), nnc_larger(3, kind);
    if (!difference_rejects_operand(closed, nnc)
        || !difference_rejects_operand(closed, closed_larger)
        || !difference_rejects_operand(nnc, closed)
        || !difference_rejects_operand(nnc, nnc_larger)) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(difference_rejects_incompatible_operands_before_mutation);
  DO_TEST(closed_difference_results_own_their_representations);
  DO_TEST(nnc_difference_results_own_their_representations);
  DO_TEST(nnc_square_minus_boundary_line_opens_facet);
  DO_TEST(quadrant_minus_open_halfspace_keeps_closed_cut);
  DO_TEST(unbounded_polygon_difference_keeps_upper_wedge);
  DO_TEST(universe_minus_latent_empty_is_unchanged);
END_MAIN
