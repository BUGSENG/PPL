/* Test Box::relation_with().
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

#include "../checked_test_conversions.hh"
#include "ppl_test.hh"
#include "rationalreference.hh"

namespace {

/*! @verifies PPL-SPEC-000974 */
bool
fixed_axis_with_free_axis_intersects_proper_congruence() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A == 3);
  TBox box(2);
  box.add_constraints(cs);

  Poly_Con_Relation rel = box.relation_with(A + B %= 3);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + B %= 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
closed_square_crosses_equality_congruence() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 0);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with((A + B %= 2) / 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A + B %= 2) / 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
nonnegative_square_excludes_negative_equality_congruence() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 0);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with((A + B %= -7) / 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A + B %= 7 / 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
open_coordinate_excludes_maximal_sum_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A < 3);
  cs.insert(A >= 0);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with((A + B %= 6) / 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A + B %= 6 / 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
singleton_sum_saturates_periodic_congruence() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 3);
  cs.insert(B <= 3);
  cs.insert(B >= 3);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with((A + B %= 0) / 6);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A + B %= 0) / 6) == " << rel << endl;

  Poly_Con_Relation known_result
    = Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
false_constant_congruence_is_disjoint_from_universe() {

  TBox box(0);

  Poly_Con_Relation rel = box.relation_with((Linear_Expression(1) %= 0) / 2);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((Linear_Expression(1) %= 0) / 2) == "
       << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
empty_box_has_all_congruence_relation_flags() {
  Variable A(0);
  Variable B(1);

  TBox box(2, EMPTY);

  Poly_Con_Relation rel = box.relation_with(A - 2*B %= 1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + 2*B %= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
open_fractional_objective_intersects_interior_lattice_value() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A > 0);
  cs.insert(3*A < 1);
  cs.insert(B < 1);
  cs.insert(2*B > 1);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(2*B - 3*A  %= 1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(2*B - 3*A  %= 1) == " << rel << endl;

  // The expression ranges over (0, 2), which contains the lattice value 1.
  // The excluded lower endpoint 0 must not decide the whole relation.
  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result
    && rel == Rational_Reference::Polyhedron(box).relation_with(2*B - 3*A %= 1);
}

/*! @verifies PPL-SPEC-000974 */
bool
zero_dimensional_universe_saturates_equality_congruence() {
  // The zero-dim universe box.
  TBox box(0);

  Congruence c(Linear_Expression(0) == 0);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(0 %= 0) == " << rel << endl;

  Poly_Con_Relation known_result
    = Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
odd_singleton_sum_excludes_even_lattice() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(B == 0);

  Poly_Con_Relation rel = box.relation_with((A + B %= 0) / 2);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A %= 2) / 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
bounded_sum_between_lattice_layers_is_disjoint() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 2);
  box.add_constraint(B >= 1);
  box.add_constraint(B <= 2);

  Poly_Con_Relation rel = box.relation_with((A + B %= 0) / 5);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A %= 2) / 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
interval_endpoint_touches_shifted_lattice_layer() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A >= 4);
  box.add_constraint(A <= 7);
  box.add_constraint(B == 0);

  Poly_Con_Relation rel = box.relation_with((A + B %= 2) / 5);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A + B %= 2) / 5) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
shifted_lattice_singleton_is_included_and_saturates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 6);
  box.add_constraint(B == 0);

  Poly_Con_Relation rel = box.relation_with((A + B %= 1) / 5);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A + B %= 1) / 5) == " << rel << endl;

  Poly_Con_Relation known_result
    = Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
negative_weight_objective_lies_between_lattice_layers() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 6);
  box.add_constraint(B >= 0);
  box.add_constraint(B <= 3);

  Poly_Con_Relation rel = box.relation_with((A - 2*B %= -9) / 8);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A + B %= 1) / 5) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
bounded_sum_touches_positive_residue_layer() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 6);
  box.add_constraint(B >= 0);
  box.add_constraint(B <= 3);

  Poly_Con_Relation rel = box.relation_with((A + B %= 4) / 5);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A + B %= 1) / 5) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
large_equivalent_residue_preserves_intersection_relation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 6);
  box.add_constraint(B >= 0);
  box.add_constraint(B <= 3);

  Poly_Con_Relation rel = box.relation_with((A + B %= 24) / 5);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A + B %= 1) / 5) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
rational_coordinate_sum_crosses_lattice_layer() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(3*A >= 1);
  box.add_constraint(7*A <= 20);
  box.add_constraint(11*B >= 5);
  box.add_constraint(B <= 3);

  Poly_Con_Relation rel = box.relation_with((A + B %= 1) / 9);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A + B %= 1) / 9) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}


/*! @verifies PPL-SPEC-000974 */
bool
rational_coordinate_sum_misses_widely_spaced_lattice() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(3*A >= 1);
  box.add_constraint(7*A <= 20);
  box.add_constraint(11*B >= 5);
  box.add_constraint(B <= 3);

  Poly_Con_Relation rel = box.relation_with((A + B %= 0) / 10);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A + B %= 1) / 5) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000974 */
bool
reject_congruence_relation_outside_space() {
  Variable A(0);
  Variable B(1);

  TBox box(1);
  box.add_constraint(A >= 1);

  try {
    // This tests the space dimension exception..
   Poly_Con_Relation rel = box.relation_with((A + B %= 1) / 9);
   (void) rel;
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-000974 */
bool
zero_dimensional_empty_box_has_all_congruence_flags() {
  // The zero-dim empty box.
  TBox box(0, EMPTY);
  Poly_Con_Relation rel = box.relation_with((Linear_Expression(0) %= 1) / 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(0 %= 1) == " << rel << endl;

  Poly_Con_Relation known_result
    =  Poly_Con_Relation::saturates()
      && Poly_Con_Relation::is_included()
      && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}


/*!
  @verifies PPL-SPEC-000974
*/
bool
literal_residue_meets_interval(int lower, int upper,
                               bool lower_open, bool upper_open,
                               int residue, int modulus) {
  // All callers have |endpoints|<=8, |residue|<=12, modulus>=1.
  // Thus a lattice point in the interval has its integer multiplier in
  // [-20,20]; the wider finite range below is a complete literal oracle.
  for (int k = -32; k <= 32; ++k) {
    const int value = residue+modulus*k;
    if ((value > lower || (value == lower && !lower_open))
        && (value < upper || (value == upper && !upper_open)))
      return true;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-000974
*/
bool
check_literal_box_congruence_relation(const TBox& box,
                                      const Rational_Reference::Polyhedron& literal,
                                      const Congruence& query,
                                      const Poly_Con_Relation& expected) {
  return box.relation_with(query) == expected && box.OK()
    && Rational_Reference::Polyhedron(box) == literal;
}

/*! @verifies PPL-SPEC-000974 */
bool
unbounded_box_affine_images_meet_every_proper_residue() {
  const Variable A(0), B(1);
  for (int sign : {-1, 0, 1}) {
    TBox box(3);
    Rational_Reference::Polyhedron literal(3);
    if (sign != 0) {
      box.add_constraint(sign*A >= 1);
      literal.add_constraint(sign*A >= 1);
    }
    box.add_constraint(B == 1); literal.add_constraint(B == 1);
    for (int modulus : {1, 3, 5})
      for (int residue : {-4, 0, 4})
        for (int coefficient : {-2, 2})
          if (!check_literal_box_congruence_relation(box, literal,
                (coefficient*A+3*B %= residue) / modulus,
                Poly_Con_Relation::strictly_intersects()))
            return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000974 */
bool
positive_mixed_box_forms_match_literal_residue_witnesses() {
  const Variable A(0), B(1);
  TBox box(3);
  box.add_constraint(2*A >= 1); box.add_constraint(A <= 1);
  box.add_constraint(2*B >= -1); box.add_constraint(B <= 0);
  Rational_Reference::Polyhedron literal(3);
  literal.add_constraint(2*A >= 1); literal.add_constraint(A <= 1);
  literal.add_constraint(2*B >= -1); literal.add_constraint(B <= 0);
  // 6A-4B has exact continuous image [3,8]. The independent oracle
  // enumerates every possible residue level in that finite interval.
  for (int residue = -12; residue <= 12; ++residue) {
    const bool meets =
      literal_residue_meets_interval(3, 8, false, false, residue, 10);
    const Poly_Con_Relation expected = meets
      ? Poly_Con_Relation::strictly_intersects()
      : Poly_Con_Relation::is_disjoint();
    if (!check_literal_box_congruence_relation(box, literal,
          (6*A-4*B %= residue) / 10, expected))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000974 */
bool
open_box_affine_endpoints_exclude_only_their_residue_levels() {
  const Variable A(0), B(1);
  for (int mask : {0, 1, 2, 3}) {
    const bool lower_open = (mask & 1) != 0;
    const bool upper_open = (mask & 2) != 0;
    TBox box(3);
    Rational_Reference::Polyhedron literal(3);
    const Constraint lower = lower_open ? 2*A > 1 : 2*A >= 1;
    const Constraint upper = upper_open ? A < 1 : A <= 1;
    box.add_constraint(lower); box.add_constraint(upper);
    box.add_constraint(B == -1);
    literal.add_constraint(lower); literal.add_constraint(upper);
    literal.add_constraint(B == -1);
    // 2A has image with endpoints1 and2, with the selected openness.
    for (int modulus : {1, 2, 3, 5})
      for (int residue = -12; residue <= 12; ++residue) {
        const bool meets = literal_residue_meets_interval(
          1, 2, lower_open, upper_open, residue, modulus);
        const Poly_Con_Relation expected = meets
          ? Poly_Con_Relation::strictly_intersects()
          : Poly_Con_Relation::is_disjoint();
        if (!check_literal_box_congruence_relation(box, literal,
              (2*A %= residue) / modulus, expected))
          return false;
      }
  }
  return true;
}

/*! @verifies PPL-SPEC-000974 */
bool
constant_box_residues_have_zero_dimensional_and_singleton_oracles() {
  const Variable A(0), B(1), C(2);
  for (dimension_type dim : {0U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const TBox box(dim, kind);
      const Rational_Reference::Polyhedron literal(PPL_Test::checked_integer_cast<unsigned>(dim), kind);
      for (int value : {-3, 0, 3})
        for (int modulus : {1, 3, 5})
          for (int residue : {-4, 0, 4}) {
            const bool holds = (value-residue) % modulus == 0;
            Poly_Con_Relation expected = holds
              ? Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates()
              : Poly_Con_Relation::is_disjoint();
            if (kind == EMPTY)
              expected = Poly_Con_Relation::is_included()
                && Poly_Con_Relation::saturates()
                && Poly_Con_Relation::is_disjoint();
            if (!check_literal_box_congruence_relation(box, literal,
                  (Linear_Expression(value) %= residue) / modulus, expected))
              return false;
          }
    }
  }
  TBox box(3);
  box.add_constraint(A == 2); box.add_constraint(C == 3);
  Rational_Reference::Polyhedron literal(3);
  literal.add_constraint(A == 2); literal.add_constraint(C == 3);
  for (int residue : {-4, 0, 3, 4}) {
    const bool holds = (3-residue) % 5 == 0;
    const Poly_Con_Relation expected = holds
      ? Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates()
      : Poly_Con_Relation::is_disjoint();
    if (!check_literal_box_congruence_relation(box, literal,
          (3*A-C %= residue) / 5, expected))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000974 */
bool
box_congruence_dimension_rejections_precede_empty_and_tautology_checks() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const TBox box(dim, kind);
      const Rational_Reference::Polyhedron literal(PPL_Test::checked_integer_cast<unsigned>(dim), kind);
      Congruence oversized = (Linear_Expression(0) %= 0) / 3;
      oversized.set_space_dimension(dim+1);
      for (const Congruence& query :
           {(Variable(dim) %= 0) / 3, oversized}) {
        bool caught = false;
        try { box.relation_with(query); }
        catch (const std::invalid_argument&) { caught = true; }
        if (!caught || !box.OK() || Rational_Reference::Polyhedron(box) != literal)
          return false;
      }
      Poly_Con_Relation expected = Poly_Con_Relation::is_included()
        && Poly_Con_Relation::saturates();
      if (kind == EMPTY)
        expected = expected && Poly_Con_Relation::is_disjoint();
      if (!check_literal_box_congruence_relation(box, literal,
            (Linear_Expression(0) %= 0) / 3, expected))
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000974 */
bool
box_residue_queries_follow_release_projection_and_empty_assignment() {
  const Variable A(0), B(1), C(2);
  TBox box(3);
  box.add_constraint(2*A == 1);
  box.add_constraint(B >= 0); box.add_constraint(2*B <= 1);
  box.add_constraint(C == 2);
  Rational_Reference::Polyhedron literal(3);
  literal.add_constraint(2*A == 1);
  literal.add_constraint(B >= 0); literal.add_constraint(2*B <= 1);
  literal.add_constraint(C == 2);
  if (!check_literal_box_congruence_relation(box, literal,
        (2*A+2*B-C %= 0) / 2, Poly_Con_Relation::strictly_intersects()))
    return false;
  box.unconstrain(B); literal.unconstrain(B);
  if (!check_literal_box_congruence_relation(box, literal,
        (2*A+2*B-C %= 1) / 3, Poly_Con_Relation::strictly_intersects()))
    return false;
  Variables_Set removed;
  removed.insert(A);
  box.remove_space_dimensions(removed);
  Rational_Reference::Polyhedron projected(2);
  projected.add_constraint(B == 2);
  if (!check_literal_box_congruence_relation(box, projected,
        (2*A-B %= 0) / 2, Poly_Con_Relation::strictly_intersects()))
    return false;
  box.add_constraint(A == 1); projected.add_constraint(A == 1);
  if (!check_literal_box_congruence_relation(box, projected,
        (2*A-B %= 0) / 2,
        Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates()))
    return false;
  box = TBox(2, EMPTY);
  return check_literal_box_congruence_relation(box, Rational_Reference::Polyhedron(2, EMPTY),
    (2*A-B %= 0) / 2, Poly_Con_Relation::is_included()
      && Poly_Con_Relation::saturates() && Poly_Con_Relation::is_disjoint());
}


/*!
  @verifies PPL-SPEC-000974
*/
bool
literal_residue_meets_doubled_interval(int lower_twice, int upper_twice,
                                      bool lower_open, bool upper_open,
                                      int residue, int modulus) {
  // These callers keep both endpoints in [-256,256]. Enumerating all
  // integer levels, rather than computing a first level, is independent
  // of the implementation's ceiling and remainder calculation.
  for (int level = -256; level <= 256; ++level) {
    const int twice = 2*level;
    if ((twice > lower_twice || (twice == lower_twice && !lower_open))
        && (twice < upper_twice || (twice == upper_twice && !upper_open))
        && (level-residue) % modulus == 0) {
      return true;
    }
  }
  return false;
}

/*! @verifies PPL-SPEC-000974 */
bool
negative_mixed_box_forms_match_literal_residue_witnesses() {
  const Variable A(0), B(1);
  TBox box(3);
  box.add_constraint(2*A >= 1); box.add_constraint(A <= 1);
  box.add_constraint(2*B >= -1); box.add_constraint(B <= 0);
  Rational_Reference::Polyhedron literal(3);
  literal.add_constraint(2*A >= 1); literal.add_constraint(A <= 1);
  literal.add_constraint(2*B >= -1); literal.add_constraint(B <= 0);
  // -6A+4B has exact image[-8,-3]. In particular(1,-1/2)
  // gives-8, congruent to2 modulo10, whereas(1/2,0) gives-3.
  for (int residue = -12; residue <= 12; ++residue) {
    const bool meets = literal_residue_meets_interval(
      -8, -3, false, false, residue, 10);
    const Poly_Con_Relation expected = meets
      ? Poly_Con_Relation::strictly_intersects()
      : Poly_Con_Relation::is_disjoint();
    if (!check_literal_box_congruence_relation(box, literal,
          (-6*A+4*B %= residue) / 10, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000974 */
bool
translated_signed_box_forms_have_the_same_residue_oracle() {
  const Variable A(0), B(1);
  for (int translation : {-7, 0, 9}) {
    for (int sign : {-1, 1}) {
      TBox box(2);
      Rational_Reference::Polyhedron literal(2);
      for (const Constraint& c : {2*A >= 3, 2*A <= 7, B == translation}) {
        box.add_constraint(c);
        literal.add_constraint(c);
      }
      const int lower = translation + (sign > 0 ? 3 : -7);
      const int upper = translation + (sign > 0 ? 7 : -3);
      for (int modulus : {1, 3, 5, 10}) {
        for (int residue : {-13, -3, 0, 3, 13}) {
          const bool meets = literal_residue_meets_doubled_interval(
            2*lower, 2*upper, false, false, residue, modulus);
          const Poly_Con_Relation expected = meets
            ? Poly_Con_Relation::strictly_intersects()
            : Poly_Con_Relation::is_disjoint();
          if (!check_literal_box_congruence_relation(box, literal,
                (2*sign*A+B %= residue) / modulus, expected)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000974 */
bool
negative_integral_box_endpoints_keep_the_next_residue_level() {
  const Variable A(0);
  for (int mask : {0, 1, 2, 3}) {
    const bool lower_open = (mask & 1) != 0;
    const bool upper_open = (mask & 2) != 0;
    TBox box(1);
    Rational_Reference::Polyhedron literal(1);
    const Constraint lower = lower_open ? A > -8 : A >= -8;
    const Constraint upper = upper_open ? A < -3 : A <= -3;
    box.add_constraint(lower); box.add_constraint(upper);
    literal.add_constraint(lower); literal.add_constraint(upper);
    for (int modulus : {2, 5, 10}) {
      for (int residue : {-8, -3, 2, 7}) {
        const bool meets = literal_residue_meets_doubled_interval(
          -16, -6, lower_open, upper_open, residue, modulus);
        const Poly_Con_Relation expected = meets
          ? Poly_Con_Relation::strictly_intersects()
          : Poly_Con_Relation::is_disjoint();
        if (!check_literal_box_congruence_relation(box, literal,
              (A %= residue) / modulus, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000974 */
bool
negative_fractional_box_endpoints_round_before_residue_selection() {
  const Variable A(0);
  for (int mask : {0, 1, 2, 3}) {
    const bool lower_open = (mask & 1) != 0;
    const bool upper_open = (mask & 2) != 0;
    TBox box(1);
    Rational_Reference::Polyhedron literal(1);
    const Constraint lower = lower_open ? 2*A > -7 : 2*A >= -7;
    const Constraint upper = upper_open ? 2*A < -3 : 2*A <= -3;
    box.add_constraint(lower); box.add_constraint(upper);
    literal.add_constraint(lower); literal.add_constraint(upper);
    for (int modulus : {1, 2, 3}) {
      for (int residue : {-4, -3, -2, -1, 0, 1, 2, 3, 4}) {
        const bool meets = literal_residue_meets_doubled_interval(
          -7, -3, lower_open, upper_open, residue, modulus);
        const Poly_Con_Relation expected = meets
          ? Poly_Con_Relation::strictly_intersects()
          : Poly_Con_Relation::is_disjoint();
        if (!check_literal_box_congruence_relation(box, literal,
              (A %= residue) / modulus, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000974 */
bool
singleton_box_residue_levels_keep_inclusion_and_saturation_flags() {
  const Variable A(0);
  for (int value : {-9, -1, 0, 1, 9}) {
    TBox box(2);
    box.add_constraint(A == value);
    Rational_Reference::Polyhedron literal(2);
    literal.add_constraint(A == value);
    for (int modulus : {1, 2, 5}) {
      for (int residue : {-11, -1, 0, 1, 11}) {
        const Poly_Con_Relation expected = (value-residue) % modulus == 0
          ? Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates()
          : Poly_Con_Relation::is_disjoint();
        if (!check_literal_box_congruence_relation(box, literal,
              (A %= residue) / modulus, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000974 */
bool
box_residue_selection_does_not_narrow_a_coefficient_sum() {
  const Variable A(0);
  // Every query coefficient fits signed8 bits, but127+ceil(lower)
  // need not. The eligible level is3, with no large represented output.
  const Congruence query = (A %= -127) / 5;
  for (int lower : {2, 3}) {
    for (int upper : {3, 4}) {
      Rational_Interval interval;
      interval.build(i_constraint(GREATER_OR_EQUAL, lower),
                     i_constraint(LESS_OR_EQUAL, upper));
      Rational_Box box(1);
      box.set_interval(A, interval);
      const Poly_Con_Relation expected = lower == upper
        ? Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates()
        : Poly_Con_Relation::strictly_intersects();
      if (box.relation_with(query) != expected || !box.OK()
          || box.get_interval(A) != interval) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000974 */
bool
box_residue_selection_does_not_negate_a_bounded_minimum() {
  const Variable A(0);
  Rational_Interval interval(mpq_class(-128));
  Rational_Box box(1);
  box.set_interval(A, interval);
  const Poly_Con_Relation included = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
  return box.relation_with((A %= 0) / 2) == included
    && box.relation_with((A %= 1) / 2) == Poly_Con_Relation::is_disjoint()
    && box.OK() && box.get_interval(A) == interval;
}

/*! @verifies PPL-SPEC-000974 */
bool
box_residue_queries_accept_bounds_beyond_the_coefficient_range() {
  const Variable A(0);
  Rational_Interval interval;
  interval.build(i_constraint(GREATER_OR_EQUAL, 128),
                 i_constraint(LESS_OR_EQUAL, 130));
  Rational_Box box(1);
  box.set_interval(A, interval);
  return box.relation_with((A %= 0) / 2)
      == Poly_Con_Relation::strictly_intersects()
    && box.relation_with((A %= 1) / 2)
      == Poly_Con_Relation::strictly_intersects()
    && box.relation_with((A %= 0) / 127)
      == Poly_Con_Relation::is_disjoint()
    && box.OK() && box.get_interval(A) == interval;
}

} // namespace

BEGIN_MAIN
  DO_TEST(fixed_axis_with_free_axis_intersects_proper_congruence);
  DO_TEST(closed_square_crosses_equality_congruence);
  DO_TEST(nonnegative_square_excludes_negative_equality_congruence);
  DO_TEST(open_coordinate_excludes_maximal_sum_equality);
  DO_TEST(singleton_sum_saturates_periodic_congruence);
  DO_TEST(false_constant_congruence_is_disjoint_from_universe);
  DO_TEST(empty_box_has_all_congruence_relation_flags);
  DO_TEST(open_fractional_objective_intersects_interior_lattice_value);
  DO_TEST(zero_dimensional_universe_saturates_equality_congruence);
  DO_TEST(odd_singleton_sum_excludes_even_lattice);
  DO_TEST(bounded_sum_between_lattice_layers_is_disjoint);
  DO_TEST(interval_endpoint_touches_shifted_lattice_layer);
  DO_TEST(shifted_lattice_singleton_is_included_and_saturates);
  DO_TEST(negative_weight_objective_lies_between_lattice_layers);
  DO_TEST(bounded_sum_touches_positive_residue_layer);
  DO_TEST(large_equivalent_residue_preserves_intersection_relation);
  DO_TEST(rational_coordinate_sum_crosses_lattice_layer);
  DO_TEST(rational_coordinate_sum_misses_widely_spaced_lattice);
  DO_TEST(reject_congruence_relation_outside_space);
  DO_TEST(zero_dimensional_empty_box_has_all_congruence_flags);
  DO_TEST(unbounded_box_affine_images_meet_every_proper_residue);
  DO_TEST(positive_mixed_box_forms_match_literal_residue_witnesses);
  DO_TEST(open_box_affine_endpoints_exclude_only_their_residue_levels);
  DO_TEST(constant_box_residues_have_zero_dimensional_and_singleton_oracles);
  DO_TEST(box_congruence_dimension_rejections_precede_empty_and_tautology_checks);
  DO_TEST(box_residue_queries_follow_release_projection_and_empty_assignment);
  DO_TEST(negative_mixed_box_forms_match_literal_residue_witnesses);
  DO_TEST(translated_signed_box_forms_have_the_same_residue_oracle);
  DO_TEST(negative_integral_box_endpoints_keep_the_next_residue_level);
  DO_TEST(negative_fractional_box_endpoints_round_before_residue_selection);
  DO_TEST(singleton_box_residue_levels_keep_inclusion_and_saturation_flags);
  DO_TEST(box_residue_selection_does_not_narrow_a_coefficient_sum);
  DO_TEST(box_residue_selection_does_not_negate_a_bounded_minimum);
  DO_TEST(box_residue_queries_accept_bounds_beyond_the_coefficient_range);
END_MAIN
