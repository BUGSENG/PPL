/* Test Polyhedron::constrains().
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
#include <initializer_list>

#define TEST_PREDICATE_TRUE(pred)               \
  do {                                          \
    if (!pred) {                                \
      nout << "!" #pred << endl;                \
      ok = false;                               \
    }                                           \
  } while (false)

#define TEST_PREDICATE_FALSE(pred)              \
  do {                                          \
    if (pred) {                                 \
      nout << #pred << endl;                    \
      ok = false;                               \
    }                                           \
  } while (false)

namespace {

/*!
 * @verifies PPL-SPEC-001335
 */
bool
coordinate_dependence_through_constraint_and_generator_history() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(0*A == 0);

  bool ok = true;

  TEST_PREDICATE_FALSE(ph.constrains(A));
  TEST_PREDICATE_FALSE(ph.constrains(B));

  ph.add_constraint(0*A == 1);

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  ph.add_generator(point());
  ph.add_generator(line(A+B));

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  ph.add_generator(line(A-B));

  TEST_PREDICATE_FALSE(ph.constrains(A));
  TEST_PREDICATE_FALSE(ph.constrains(B));

  ph.add_constraint(A >= 1);

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_FALSE(ph.constrains(B));

  ph.add_constraint(B >= 2);

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  ph.add_constraint(A <= B);

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  return ok;
}

/*!
 * @verifies PPL-SPEC-001335
 */
bool
empty_constrains_all_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3, EMPTY);

  bool ok = true;

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));
  TEST_PREDICATE_TRUE(ph.constrains(C));

  return ok;
}

/*!
 * @verifies PPL-SPEC-001335
 */
bool
reject_out_of_range_constrains_query() {
  Variable A(0);

  C_Polyhedron ph(0);
  ph.add_constraint(Linear_Expression::zero() == 1);

  try {
    (void) ph.constrains(A);
  }
  catch (std::invalid_argument&) {
    return true;
  }
  catch (...) {
    return false;
  }

  return false;
}

/*!
 * @verifies PPL-SPEC-001335
 */
bool
pending_tighter_bound_constrains_only_its_coordinate() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(B >= 0);
  ph.generators();
  ph.add_constraint(B >= 7);

  bool ok = true;

  TEST_PREDICATE_FALSE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  return ok;
}

/*!
 * @verifies PPL-SPEC-001335
 */
bool
opposite_pending_rays_free_one_coordinate() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  ph.constraints();
  ph.add_generator(ray(A));
  ph.add_generator(ray(-A));

  bool ok = true;

  TEST_PREDICATE_FALSE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  return ok;
}

/*!
 * @verifies PPL-SPEC-001335
 */
bool
relational_bound_constrains_both_coordinates() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);

  bool ok = true;

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_FALSE(ph.constrains(B));

  ph.add_constraint(B >= A);

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  return ok;
}

/*!
 * @verifies PPL-SPEC-001335
 */
bool
inconsistent_relational_bounds_constrain_every_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(A >= B+1);
  ph.add_constraint(A <= B);

  bool ok = true;

  TEST_PREDICATE_TRUE(ph.constrains(C));
  TEST_PREDICATE_TRUE(ph.constrains(B));
  TEST_PREDICATE_TRUE(ph.constrains(A));

  return ok;
}

/*!
 * @verifies PPL-SPEC-001335
 */
bool
pending_constraint_contradiction_constrains_free_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(A >= B);
  ph.add_generator(point());
  ph.generators();
  ph.add_constraint(A <= B-1);

  bool ok = true;

  TEST_PREDICATE_TRUE(ph.constrains(C));
  TEST_PREDICATE_TRUE(ph.constrains(B));
  TEST_PREDICATE_TRUE(ph.constrains(A));

  return ok;
}


// An axis line leaves its coordinate free even before constraints exist.
/*!
 * @verifies PPL-SPEC-001335
 */
bool
axis_line_generator_history() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (const unsigned axis : {0u, 1u, 2u}) {
    Generator_System gs;
    gs.insert(point(A + 2*B + 3*C, 6));
    gs.insert(line(Variable(axis)));
    C_Polyhedron ph(gs);
    const bool before = ph.constrains(Variable(axis));
    nout << "axis line " << axis << ": before constraints = " << before << endl;
    ok = !before && ok;
    ph.constraints();
    ok = !ph.constrains(Variable(axis)) && ok;
    C_Polyhedron expected(3);
    for (const unsigned fixed : {0u, 1u, 2u}) {
      if (fixed != axis) {
        expected.add_constraint(6*Variable(fixed) == fixed + 1);
        ok = ph.constrains(Variable(fixed)) && ok;
      }
    }
    ok = ph == expected && ph.OK() && ok;
  }
  return ok;
}

// Opposite pure rays have the same free-coordinate semantics as a line.
/*!
 * @verifies PPL-SPEC-001335
 */
bool
opposing_rays_generator_history() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (const unsigned axis : {0u, 1u, 2u}) {
    for (const bool reverse : {false, true}) {
      const Linear_Expression direction{Variable(axis)};
      Generator_System gs;
      gs.insert(point(A + 2*B + 3*C, 6));
      gs.insert(ray(reverse ? -direction : direction));
      gs.insert(ray(reverse ? direction : -direction));
      C_Polyhedron ph(gs);
      const bool before = ph.constrains(Variable(axis));
      nout << "opposing rays " << axis << ", reversed " << reverse
           << ": before constraints = " << before << endl;
      ok = !before && ok;
      ph.constraints();
      ok = !ph.constrains(Variable(axis)) && ok;
      C_Polyhedron expected(3);
      for (const unsigned fixed : {0u, 1u, 2u}) {
        if (fixed != axis) {
          expected.add_constraint(6*Variable(fixed) == fixed + 1);
          ok = ph.constrains(Variable(fixed)) && ok;
        }
      }
      ok = ph == expected && ph.OK() && ok;
    }
  }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001335
 */
bool
non_axis_and_one_sided_generator_controls() {
  const Variable A(0), B(1), C(2);
  Generator_System diagonal;
  diagonal.insert(point());
  diagonal.insert(line(A + C));
  C_Polyhedron coupled(diagonal);
  bool ok = coupled.constrains(A) && coupled.constrains(C)
    && coupled.constrains(B);
  C_Polyhedron diagonal_expected(3);
  diagonal_expected.add_constraint(A == C);
  diagonal_expected.add_constraint(B == 0);
  ok = coupled == diagonal_expected && coupled.OK() && ok;

  Generator_System halfline;
  halfline.insert(point(B, 3));
  halfline.insert(ray(A));
  C_Polyhedron one_sided(halfline);
  ok = one_sided.constrains(A) && one_sided.constrains(B) && ok;
  C_Polyhedron halfline_expected(2);
  halfline_expected.add_constraint(A >= 0);
  halfline_expected.add_constraint(3*B == 1);
  return one_sided == halfline_expected && one_sided.OK() && ok;
}

/*!
 * @verifies PPL-SPEC-001335
 */
bool
full_lineality_and_empty_generator_controls() {
  const Variable A(0), B(1);
  Generator_System axes;
  axes.insert(point());
  axes.insert(line(A));
  axes.insert(line(B));
  C_Polyhedron full(axes);
  bool ok = !full.constrains(A) && !full.constrains(B);
  ok = full.is_universe() && full.OK() && ok;
  C_Polyhedron empty(2, EMPTY);
  ok = empty.constrains(A) && empty.constrains(B) && empty.OK() && ok;
  C_Polyhedron latent(2);
  latent.add_constraint(A + B >= 2);
  latent.add_constraint(A + B <= 1);
  return latent.constrains(A) && latent.constrains(B)
    && latent.is_empty() && latent.OK() && ok;
}


/*!
 * @verifies PPL-SPEC-001335
 */
bool
constrains_rejects_outside_each_current_dimension() {
  for (const dimension_type dimension : {0u, 3u}) {
    for (const Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      C_Polyhedron actual(dimension, kind);
      const C_Polyhedron saved(actual);
      for (const dimension_type index : {dimension, dimension + 2}) {
        bool rejected = false;
        try { (void) actual.constrains(Variable(index)); }
        catch (const std::invalid_argument&) { rejected = true; }
        catch (...) { return false; }
        if (!rejected || actual != saved
            || actual.space_dimension() != dimension || !actual.OK())
          return false;
      }
      if (dimension != 0 && actual.constrains(Variable(0)) != (kind == EMPTY))
        return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001335
 */
bool
coupled_free_projections_become_full_lineality() {
  const Variable x(0), y(1), z(2);
  Generator_System generators;
  generators.insert(point(z));
  generators.insert(line(x - y));
  generators.insert(line(y - z));
  C_Polyhedron actual(generators);
  C_Polyhedron expected(3);
  expected.add_constraint(x + y + z == 1);
  // Every coordinate projection is R, but translating only one coordinate
  // breaks the equality. Thus all coordinates are constrained.
  for (const Variable variable : {x, y, z})
    if (!actual.constrains(variable)) return false;
  if (actual != expected || !actual.OK()) return false;
  actual.minimized_constraints();
  actual.add_generator(line(z));
  actual.minimized_generators();
  // Adding the third independent line spans R^3, not merely a half-space.
  for (const Variable variable : {x, y, z})
    if (actual.constrains(variable)) return false;
  return actual.is_universe() && actual.OK()
    && actual.relation_with(point(31*x - 17*y + 9*z))
         .implies(Poly_Gen_Relation::subsumes());
}

/*!
 * @verifies PPL-SPEC-001335
 */
bool
constrained_coordinates_follow_dimension_changes() {
  const Variable x(0), y(1), z(2), w(3);
  Generator_System generators;
  generators.insert(point(x - 4*y + 6*z, 2));
  generators.insert(line(z));
  C_Polyhedron actual(generators);
  const C_Polyhedron saved(actual);
  if (!actual.constrains(x) || !actual.constrains(y) || actual.constrains(z))
    return false;
  actual.remove_space_dimensions(Variables_Set(y));
  if (!actual.constrains(x) || actual.constrains(y)
      || actual.space_dimension() != 2) return false;
  actual.add_space_dimensions_and_embed(1);
  if (!actual.constrains(x) || actual.constrains(y) || actual.constrains(z))
    return false;
  actual.add_space_dimensions_and_project(1);
  C_Polyhedron expected(4);
  expected.add_constraint(2*x == 1);
  expected.add_constraint(w == 0);
  if (!actual.constrains(x) || actual.constrains(y) || actual.constrains(z)
      || !actual.constrains(w) || actual != expected || !actual.OK())
    return false;
  C_Polyhedron original_expected(3);
  original_expected.add_constraint(2*x == 1);
  original_expected.add_constraint(y == -2);
  return saved == original_expected && saved.OK();
}


/*!
 * @verifies PPL-SPEC-001335
 */
bool
pending_redundant_generators_preserve_full_lineality() {
  for (const dimension_type dimension : {1u, 3u}) {
    for (const bool add_point : {false, true}) {
      C_Polyhedron actual(dimension);
      (void) actual.minimized_generators();
      // Existing independent lines already span the whole space. Neither
      // this point nor this ray changes the universe, even while pending.
      const Linear_Expression displacement
        = 2*Variable(0) - 3*Variable(dimension - 1);
      if (add_point) {
        actual.add_generator(point(displacement, 5));
      }
      else {
        actual.add_generator(ray(displacement));
      }
      for (dimension_type i = 0; i < dimension; ++i) {
        if (actual.constrains(Variable(i))) {
          nout << "Pending redundant " << (add_point ? "point" : "ray")
               << ", dimension = " << dimension
               << ": coordinate " << i << " was constrained." << endl;
          print_generators(actual, "*** actual universe generators ***");
          return false;
        }
      }
      // A later genuine restriction distinguishes the constrained axis
      // from the remaining free coordinates after the pending history.
      actual.add_constraint(3*Variable(0) >= 1);
      C_Polyhedron expected(dimension);
      expected.add_constraint(3*Variable(0) >= 1);
      for (dimension_type i = 0; i < dimension; ++i) {
        if (actual.constrains(Variable(i)) != (i == 0)) {
          nout << "After restricting coordinate 0, dimension = " << dimension
               << ", coordinate = " << i << endl;
          print_constraints(actual, "*** actual halfspace ***");
          return false;
        }
      }
      if (actual != expected || !actual.OK()) {
        print_constraints(actual, "*** actual halfspace ***");
        print_constraints(expected, "*** expected halfspace ***");
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(coordinate_dependence_through_constraint_and_generator_history);
  DO_TEST(empty_constrains_all_coordinates);
  DO_TEST(reject_out_of_range_constrains_query);
  DO_TEST(pending_tighter_bound_constrains_only_its_coordinate);
  DO_TEST(opposite_pending_rays_free_one_coordinate);
  DO_TEST(relational_bound_constrains_both_coordinates);
  DO_TEST(inconsistent_relational_bounds_constrain_every_coordinate);
  DO_TEST(pending_constraint_contradiction_constrains_free_coordinate);
  DO_TEST(axis_line_generator_history);
  DO_TEST(opposing_rays_generator_history);
  DO_TEST(non_axis_and_one_sided_generator_controls);
  DO_TEST(full_lineality_and_empty_generator_controls);
  DO_TEST(constrains_rejects_outside_each_current_dimension);
  DO_TEST(coupled_free_projections_become_full_lineality);
  DO_TEST(constrained_coordinates_follow_dimension_changes);
  DO_TEST(pending_redundant_generators_preserve_full_lineality);
END_MAIN
