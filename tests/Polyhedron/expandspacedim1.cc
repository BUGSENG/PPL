/* Test Polyhedron::expand_space_dimension().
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
#include <initializer_list>
#include <type_traits>

namespace {

// Test with a universe polyhedron.
/*!
 * @verifies PPL-SPEC-001358
 */
bool
expand_universe_adds_free_coordinate() {
  Variable A(0);

  C_Polyhedron ph1(3);

  print_constraints(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(A, 1);

  C_Polyhedron known_result(4);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.expand_space_dimension(A, 1) ***");

  return ok;
}

// Test with an empty polyhedron.
/*!
 * @verifies PPL-SPEC-001358
 */
bool
expand_empty_preserves_emptiness() {
  //  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(3, EMPTY);

  print_constraints(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(B, 1);

  C_Polyhedron known_result(4, EMPTY);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.expand_space_dimension(B, 1) ***");

  return ok;
}

// Test trivial expansion.
/*!
 * @verifies PPL-SPEC-001358
 */
bool
zero_expansion_preserves_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A + B <= 2);

  print_constraints(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(A, 0);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A + B <= 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.expand_space_dimension(A, 0) ***");

  return ok;
}

// Test with given generators.
/*!
 * @verifies PPL-SPEC-001358
 */
bool
expand_generator_triangle_matches_literal_vertices() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point(A));
  ph1.add_generator(point(A + B));
  ph1.add_generator(point(B));

  print_generators(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(A, 1);

  C_Polyhedron known_result(3, EMPTY);
  known_result.add_generator(point(A + C));
  known_result.add_generator(point(A + B));
  known_result.add_generator(point(A + B + C));
  known_result.add_generator(point(B));
  known_result.add_generator(point(B + C));

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** after ph1.expand_space_dimension(A, 1) ***");

  return ok;
}

// Test with given constraints.
/*!
 * @verifies PPL-SPEC-001358
 */
bool
expand_coupled_inequalities_into_one_copy() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A + B <= 2);

  print_constraints(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(A, 1);

  C_Polyhedron known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A + B <= 2);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(C + B <= 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.expand_space_dimension(A, 1) ***");

  return ok;
}

// Test using constraints expanding 2 dimensions.
/*!
 * @verifies PPL-SPEC-001358
 */
bool
expand_coupled_inequalities_into_two_copies() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A + B <= 2);

  print_constraints(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(A, 2);

  C_Polyhedron known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A + B <= 2);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(C + B <= 2);
  known_result.add_constraint(D >= 0);
  known_result.add_constraint(D + B <= 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.expand_space_dimension(A, 2) ***");

  return ok;
}

// Test using constraints with equality constraint.
/*!
 * @verifies PPL-SPEC-001358
 */
bool
expand_equalities_and_folded_relations() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  C_Polyhedron ph1(3);
  ph1.add_constraint(A <= 1);
  ph1.add_constraint(C == 1);
  ph1.add_constraint(A + B >= 1);
  ph1.add_constraint(B <= 1);

  print_constraints(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(A, 1);
  ph1.expand_space_dimension(C, 1);

  C_Polyhedron known_result(5);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(A + B >= 1);
  known_result.add_constraint(C == 1);
  known_result.add_constraint(E == 1);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(D <= 1);
  known_result.add_constraint(D + B >= 1);

  bool ok = (ph1 == known_result);

  print_constraints(ph1,
                    "*** after ph1.expand_space_dimension(A, 1);"
                    " ph1.expand_space_dimension(C, 1) ***");

  return ok;
}

// Test as given in [GopanDMDRS04] on page 519.
/*!
 * @verifies PPL-SPEC-001358
 */
bool
expand_interval_matches_gopan_example() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point(A + 2*B));
  ph1.add_generator(point(A + 3*B));
  ph1.add_generator(point(A + 4*B));

  print_generators(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(B, 1);

  C_Polyhedron known_result(3, EMPTY);
  known_result.add_generator(point(A + 2*B + 2*C));
  known_result.add_generator(point(A + 2*B + 3*C));
  known_result.add_generator(point(A + 2*B + 4*C));
  known_result.add_generator(point(A + 3*B + 2*C));
  known_result.add_generator(point(A + 3*B + 3*C));
  known_result.add_generator(point(A + 3*B + 4*C));
  known_result.add_generator(point(A + 4*B + 2*C));
  known_result.add_generator(point(A + 4*B + 3*C));
  known_result.add_generator(point(A + 4*B + 4*C));

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** after ph1.expand_space_dimension(A, 2) ***");

  return ok;
}



/*!
 * @verifies PPL-SPEC-001358
 */
bool
expansion_pending_constraint_fiber() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron actual(2), expected(4);
  actual.add_constraint(A >= 0);
  actual.add_constraint(B >= 0);
  actual.add_constraint(A+B <= 3);
  actual.minimized_constraints();
  actual.minimized_generators();
  actual.add_constraint(A <= 1);
  actual.expand_space_dimension(A, 2);
  expected.add_constraint(B >= 0);
  for (Variable v : {A, C, D}) {
    expected.add_constraint(v >= 0);
    expected.add_constraint(v <= 1);
    expected.add_constraint(v+B <= 3);
  }
  return actual == expected && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001358
 */
bool
expansion_pending_generator_fiber() {
  const Variable A(0), B(1), C(2), D(3);
  Generator_System gs;
  gs.insert(point());
  gs.insert(point(2*A));
  gs.insert(point(2*B));
  C_Polyhedron actual(gs), expected(4);
  actual.minimized_constraints();
  actual.minimized_generators();
  actual.add_generator(point(4*A));
  actual.expand_space_dimension(A, 2);
  // The enlarged source triangle is A+2*B<=4. Each independent
  // copy has that same bound against B, with no constraint between copies.
  expected.add_constraint(B >= 0);
  for (Variable v : {A, C, D}) {
    expected.add_constraint(v >= 0);
    expected.add_constraint(v+2*B <= 4);
  }
  return actual == expected && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001358
 */
bool
expansion_free_line_coordinates() {
  const Variable A(0), B(1), C(2), D(3);
  Generator_System gs;
  gs.insert(point(2*B));
  gs.insert(line(A));
  C_Polyhedron actual(gs), expected(4);
  actual.expand_space_dimension(A, 2);
  expected.add_constraint(B == 2);
  // A,C,D remain independent lines, not a single shared line.
  Generator_System literal;
  literal.insert(point(2*B));
  literal.insert(line(A));
  literal.insert(line(C));
  literal.insert(line(D));
  return actual == expected && actual == C_Polyhedron(literal) && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001358
 */
bool
expansion_sequential_relational_copies() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron actual(2), expected(4);
  actual.add_constraint(A >= 0);
  actual.add_constraint(B >= 0);
  actual.add_constraint(A+B <= 2);
  actual.expand_space_dimension(A, 1);
  actual.minimized_generators();
  actual.expand_space_dimension(B, 1);
  for (Variable v : {A, B, C, D}) {
    expected.add_constraint(v >= 0);
  }
  for (Variable first : {A, C}) {
    for (Variable second : {B, D}) {
      expected.add_constraint(first+second <= 2);
    }
  }
  return actual == expected && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001358
 */
bool
expansion_affine_copy_then_project_original() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  C_Polyhedron actual(3);
  actual.add_constraint(A-B == 1);
  actual.add_constraint(B-C == 2);
  actual.add_constraint(C >= -1);
  actual.add_constraint(C <= 3);
  actual.minimized_generators();
  actual.expand_space_dimension(B, 2);
  actual.remove_space_dimensions(Variables_Set(B));
  // Old C,D,E now occupy B,C,D. Eliminating old B keeps A=oldC+3
  // and both copies equal to oldC+2.
  C_Polyhedron expected(4);
  expected.add_constraint(A-B == 3);
  expected.add_constraint(C-B == 2);
  expected.add_constraint(D-B == 2);
  expected.add_constraint(B >= -1);
  expected.add_constraint(B <= 3);
  return actual == expected && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001358
 */
bool
expansion_mixed_sign_equality() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron actual(2), expected(3);
  actual.add_constraint(A-B == 0);
  actual.expand_space_dimension(A, 1);
  // Independent substitution replaces A by C in the copied equality.
  expected.add_constraint(A-B == 0);
  expected.add_constraint(C-B == 0);
  return actual == expected && actual.OK();
}

/*!
 * @verifies PPL-SPEC-001358
 */
bool
expansion_cached_affine_equality() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron actual(2), expected(4);
  actual.add_constraint(3*A-2*B == 1);
  actual.add_constraint(B >= 0);
  actual.add_constraint(B <= 3);
  actual.minimized_constraints();
  actual.minimized_generators();
  actual.expand_space_dimension(A, 2);
  expected.add_constraint(3*A-2*B == 1);
  expected.add_constraint(3*C-2*B == 1);
  expected.add_constraint(3*D-2*B == 1);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 3);
  // Each copy is the same unique affine value (1+2*B)/3.
  return actual == expected && actual.OK();
}

} // namespace


namespace {
/*!
 * @verifies PPL-SPEC-001358
 */
bool expansion_rejects_invalid_axes_even_for_zero_copies_or_empty_inputs() {
  for (dimension_type dim : {0U,1U,3U}) for (Degenerate_Element kind : {EMPTY,UNIVERSE})
    for (dimension_type copies : {0U,2U}) {
      C_Polyhedron actual(dim,kind);const C_Polyhedron before(actual);
      bool caught=false;try { actual.expand_space_dimension(Variable(dim),copies); }
      catch (const std::invalid_argument&) { caught=true; }
      if (!caught || actual!=before)return false;
      if (dim>0) {
        actual.expand_space_dimension(Variable(dim-1),copies);
        if (actual!=C_Polyhedron(dim+copies,kind) || !actual.OK())return false;
      }
    }
  return true;
}
/*!
 * @verifies PPL-SPEC-001358
 */
bool expansion_overflow_is_rejected_before_allocating_and_preserves_the_source() {
  const Variable A(0);
  for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    C_Polyhedron actual(2,kind);const C_Polyhedron before(actual);
    bool caught=false;
    try { actual.expand_space_dimension(A,C_Polyhedron::max_space_dimension()-1); }
    catch (const std::length_error&) { caught=true; }
    if (!caught || actual!=before)return false;
    actual.expand_space_dimension(A,1);
    if (actual!=C_Polyhedron(3,kind) || !actual.OK())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001358
 */
bool strict_relational_fibers_expand_into_independent_copies_with_shared_parameters() {
  const Variable A(0),B(1),C(2),D(3),E(4);
  for (bool lower_open : {false,true}) for (bool upper_open : {false,true}) {
    NNC_Polyhedron actual(3),expected(5);
    actual.add_constraint(lower_open ? A+B>0 : A+B>=0);
    actual.add_constraint(upper_open ? A-B<2 : A-B<=2);
    actual.add_constraint(B>=-1);actual.add_constraint(B<=1);actual.add_constraint(C==7);
    actual.expand_space_dimension(A,2);
    for (Variable v : {A,D,E}) {
      expected.add_constraint(lower_open ? v+B>0 : v+B>=0);
      expected.add_constraint(upper_open ? v-B<2 : v-B<=2);
    }
    expected.add_constraint(B>=-1);expected.add_constraint(B<=1);expected.add_constraint(C==7);
    // At B=0, copies1/2 and3/2 coexist: expansion does not impose equality.
    const Generator independent=point(A+14*C+3*D+E,2);
    if (actual!=expected || !actual.relation_with(independent).implies(Poly_Gen_Relation::subsumes())
        || !actual.OK())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001358
 */
bool latent_empty_and_signed_affine_expansion_histories_keep_literal_dimensions() {
  const Variable A(0),B(1),C(2),D(3),E(4);
  for (dimension_type copies : {0U,1U,2U}) {
    C_Polyhedron empty(3);empty.add_constraint(A==1);empty.add_constraint(A==2);
    empty.expand_space_dimension(B,copies);
    if (empty!=C_Polyhedron(3+copies,EMPTY) || !empty.OK())return false;
  }
  for (int sign : {-1,1}) {
    NNC_Polyhedron actual(3),expected(5);
    actual.add_constraint(sign*(A-2*B-3)==0);actual.add_constraint(B>-1);actual.add_constraint(B<2);
    actual.minimized_generators();actual.expand_space_dimension(A,2);
    for (Variable v : {A,D,E})expected.add_constraint(v-2*B==3);
    expected.add_constraint(B>-1);expected.add_constraint(B<2);
    if (actual!=expected || !actual.OK())return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001358
*/
template <typename PH>
bool
literal_replication_cases() {
  for (Representation repr : {DENSE, SPARSE}) {
    for (dimension_type axis : {0U, 1U, 2U}) {
      const Variable source(axis), parameter((axis + 1) % 3), fixed((axis + 2) % 3);
      for (bool equality : {false, true}) {
        for (dimension_type copies : {1U, 2U, 4U}) {
          for (unsigned history : {0U, 1U, 2U}) {
            Constraint_System rows(repr);
            rows.set_space_dimension(3);
            rows.insert(parameter >= 0); rows.insert(parameter <= 1);
            rows.insert(fixed == 1);
            if (equality) {
              rows.insert((axis == 2 ? -1 : 1)
                            * (source - 2*parameter - 1) == 0);
            }
            else {
              rows.insert(source >= parameter);
              if constexpr (std::is_same_v<PH, NNC_Polyhedron>) {
                rows.insert(source < parameter + 1);
              }
              else { rows.insert(source <= parameter + 1); }
            }
            PH actual(rows), expected(3 + copies);
            if (history != 0) {
              actual.minimized_generators();
              if (history == 1) { actual.add_constraint(parameter <= 1); }
              else {
                actual.add_generator(point(fixed + (equality
                                        ? Linear_Expression(source)
                                        : Linear_Expression(0))));
              }
            }
            expected.add_constraint(parameter >= 0);
            expected.add_constraint(parameter <= 1);
            expected.add_constraint(fixed == 1);
            for (dimension_type id = 0; id <= copies; ++id) {
              const Variable image(id == 0 ? axis : 2 + id);
              if (equality) {
                expected.add_constraint(image == 2*parameter + 1);
              }
              else {
                expected.add_constraint(image >= parameter);
                if constexpr (std::is_same_v<PH, NNC_Polyhedron>) {
                  expected.add_constraint(image < parameter + 1);
                }
                else { expected.add_constraint(image <= parameter + 1); }
              }
            }
            actual.expand_space_dimension(source, copies);
            if (actual != expected || !actual.OK()) { return false; }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001358 */
bool
replicated_coefficients_keep_literal_fibers_across_storage_and_histories() {
  return literal_replication_cases<C_Polyhedron>()
      && literal_replication_cases<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(replicated_coefficients_keep_literal_fibers_across_storage_and_histories);
  DO_TEST(expand_universe_adds_free_coordinate);
  DO_TEST(expand_empty_preserves_emptiness);
  DO_TEST(zero_expansion_preserves_constraints);
  DO_TEST(expand_generator_triangle_matches_literal_vertices);
  DO_TEST(expand_coupled_inequalities_into_one_copy);
  DO_TEST(expand_coupled_inequalities_into_two_copies);
  DO_TEST(expand_equalities_and_folded_relations);
  DO_TEST(expand_interval_matches_gopan_example);
  DO_TEST(expansion_pending_constraint_fiber);
  DO_TEST(expansion_pending_generator_fiber);
  DO_TEST(expansion_free_line_coordinates);
  DO_TEST(expansion_sequential_relational_copies);
  DO_TEST(expansion_affine_copy_then_project_original);
  DO_TEST(expansion_mixed_sign_equality);
  DO_TEST(expansion_cached_affine_equality);
  DO_TEST(expansion_rejects_invalid_axes_even_for_zero_copies_or_empty_inputs);
  DO_TEST(expansion_overflow_is_rejected_before_allocating_and_preserves_the_source);
  DO_TEST(strict_relational_fibers_expand_into_independent_copies_with_shared_parameters);
  DO_TEST(latent_empty_and_signed_affine_expansion_histories_keep_literal_dimensions);
END_MAIN
