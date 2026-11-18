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

#include "ppl_test.hh"
#include <initializer_list>

namespace {

/*! @verifies PPL-SPEC-000973 */
bool
zero_dimensional_universe_saturates_false_strict_zero_constraint() {
  // The zero-dim universe BDS.
  TBox box(0);
  Poly_Con_Relation rel = box.relation_with(Linear_Expression(0) > 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(0 > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
zero_dimensional_universe_is_disjoint_from_false_strict_constant() {
  // The zero-dim universe box.
  TBox box(0);
  Poly_Con_Relation rel = box.relation_with(Linear_Expression(0) > 1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(0 > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
zero_dimensional_universe_implies_true_strict_constant() {
  // The zero-dim universe box.
  TBox box(0);
  Poly_Con_Relation rel = box.relation_with(Linear_Expression(1) > 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(1 > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
hidden_empty_shape_has_all_strict_constraint_flags() {
  // An empty box.
  TBox box(1);
  box.add_constraint(Linear_Expression(0) >= 1);

  Variable A(0);

  Poly_Con_Relation rel = box.relation_with(A > 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A > 0) = " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
boundary_hyperplane_saturates_excluded_strict_halfspace() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A == 3);
  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A > 3);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A > 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
separated_equality_is_disjoint_from_strict_halfspace() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A <= 3);
  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A > 3);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A > 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
upper_bounded_axis_crosses_strict_lower_halfspace() {
  Variable A(0);

  Constraint_System cs;
  cs.insert(A <= 1);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A > 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
lower_bounded_region_crosses_stricter_relation() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A > 1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A - B > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
positive_axis_bound_implies_strict_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A > 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
negative_axis_bound_excludes_positive_strict_relation() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A == 0);
  cs.insert(B <= -1);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(B > 1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(B - A > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
nonempty_shape_saturates_constant_nonstrict_equality() {
  Variable A(0);

  TBox box(1);
  box.add_constraint(A >= 0);

  Poly_Con_Relation rel = box.relation_with(Linear_Expression(1) >= 1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(1 >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
nonempty_shape_saturates_false_strict_constant() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A == 1);
  box.add_constraint(B >= 2);

  Poly_Con_Relation rel = box.relation_with(Linear_Expression(1) > 1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(1 > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
nonempty_shape_saturates_constant_equality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(B >= 2);
  box.add_constraint(C <= 1);

  Poly_Con_Relation rel = box.relation_with(Linear_Expression(1) == 1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(1 == 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000975 */
bool
points_on_wrong_sides_of_fixed_relation_are_not_subsumed() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(B == 0);

  Poly_Gen_Relation rel1 = box.relation_with(point(B));
  Poly_Gen_Relation rel2 = box.relation_with(point(-B));

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(point(B)) == " << rel1 << endl;
  nout << "box.relation_with(point(-B)) == " << rel2 << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel1 == known_result && rel2 == known_result;
}

/*! @verifies PPL-SPEC-000975 */
bool
negative_ray_is_not_subsumed_by_nonnegative_halfspace() {
  Variable A(0);

  TBox box(2);
  box.add_constraint(A >= 0);

  Poly_Gen_Relation rel = box.relation_with(ray(-A));

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(ray(-A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000975 */
bool
axis_line_is_not_subsumed_by_nonnegative_halfspace() {
  Variable A(0);

  TBox box(2);
  box.add_constraint(A >= 0);

  Poly_Gen_Relation rel = box.relation_with(line(A));

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(line(A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000975 */
bool
external_closure_point_is_not_subsumed_by_origin() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A == 0);
  box.add_constraint(B == 0);

  Poly_Gen_Relation rel = box.relation_with(closure_point(A));

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(closure_point(A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000975 */
bool
diagonal_ray_violates_fixed_coordinate() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 2);
  box.add_constraint(B == 0);

  Poly_Gen_Relation rel = box.relation_with(ray(A + B));

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(ray(A + B)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000975 */
bool
external_point_violates_equality_hyperplane() {
  // The system of constraints of the box contains only
  // an equality and the generator `g' is a point.
  Variable A(0);

  TBox box(2);
  box.add_constraint(A == 0);

  Poly_Gen_Relation rel = box.relation_with(point(2*A));

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(point(2*A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-000973 */
bool
strict_relation_checks_nonfirst_coordinate() {
  // The relation is on a variable (B) other than the first.
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(B >= 0);

  Poly_Con_Relation rel = box.relation_with(B > 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(B > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}


/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000975
*/
struct Literal_Generator_Case {
  Generator generator;
  bool subsumed;
  const char* label;

  /*! \brief
    Store a literal generator-relation test case.

    \param g
    Generator whose relation is tested.

    \param expected
    Expected subsumption result.

    \param text
    Label used to identify the case in diagnostics.

    @verifies PPL-SPEC-000973
    @verifies PPL-SPEC-000975
  */
  Literal_Generator_Case(const Generator& g, bool expected, const char* text)
    : generator(g), subsumed(expected), label(text) {
  }
};

// Literal answers are checked independently in the exact NNC polyhedron.
// Full-dimensional generators keep omitted-coordinate behavior a separate test.
/*!
  @verifies PPL-SPEC-000975
*/
bool
check_literal_generator_cases(const TBox& box, const NNC_Polyhedron& exact,
                              std::initializer_list<Literal_Generator_Case> cases) {
  bool ok = true;
  for (const Literal_Generator_Case& item : cases) {
    const Generator& g = item.generator;
    if (g.space_dimension() != box.space_dimension()) {
      nout << item.label << ": generator dimension differs from box" << endl;
      ok = false;
      continue;
    }
    const Poly_Gen_Relation expected = item.subsumed
      ? Poly_Gen_Relation::subsumes() : Poly_Gen_Relation::nothing();
    const Poly_Gen_Relation actual = box.relation_with(g);
    const Poly_Gen_Relation control = exact.relation_with(g);
    using namespace IO_Operators;
    nout << item.label << ": box=" << actual << ", exact=" << control
         << ", expected=" << expected << endl;
    ok &= actual == expected && control == expected;
  }
  return ok && box.OK() && exact.OK();
}

/*!
  @verifies PPL-SPEC-000975
*/
bool
check_literal_generator_box(dimension_type dim,
                            std::initializer_list<Constraint> bounds,
                            std::initializer_list<Literal_Generator_Case> cases) {
  Constraint_System constraints;
  constraints.set_space_dimension(dim);
  for (const Constraint& c : bounds) {
    constraints.insert(c);
  }
  const TBox box(constraints);
  const TBox saved(box);
  const NNC_Polyhedron exact(constraints);
  const NNC_Polyhedron saved_exact(exact);
  const bool ok = check_literal_generator_cases(box, exact, cases);
  return ok && !box.is_empty() && !exact.is_empty()
    && box == saved && exact == saved_exact;
}

// Closed dyadic corners include points; rational points beyond them do not.
/*! @verifies PPL-SPEC-000973 */
bool
closed_dyadic_corner_generators() {
  const Variable A(0), B(1);
  return check_literal_generator_box(2,
    {2*A >= -1, 2*A <= 3, B >= -1, B <= 2},
    {{point(-A - 2*B, 2), true, "closed lower corner"},
     {point(3*A + 4*B, 2), true, "closed upper corner"},
     {closure_point(-A - 2*B, 2), true, "closed lower closure point"},
     {closure_point(3*A + 4*B, 2), true, "closed upper closure point"},
     {point(-3*A - 2*B, 2), false, "point below lower corner"},
     {point(5*A + 4*B, 2), false, "point above upper corner"}});
}

// Open faces exclude their points but contain their limiting closure points.
/*! @verifies PPL-SPEC-000973 */
bool
open_faces_point_and_closure_generators() {
  const Variable A(0), B(1);
  return check_literal_generator_box(2,
    {A > -1, A < 2, B >= 0, B <= 1},
    {{point(-A + 0*B), false, "open lower face point"},
     {closure_point(-A + 0*B), true, "open lower face closure point"},
     {point(2*A + B), false, "open upper face point"},
     {closure_point(2*A + B), true, "open upper face closure point"},
     {closure_point(-2*A + 0*B), false, "closure point below open face"},
     {closure_point(3*A + B), false, "closure point above open face"},
     {point(A + B), true, "interior on closed second face"}});
}

// A fixed third coordinate must still hold at mixed open and closed corners.
/*! @verifies PPL-SPEC-000973 */
bool
mixed_open_corner_and_singleton_generators() {
  const Variable A(0), B(1), C(2);
  return check_literal_generator_box(3,
    {2*A > 1, 2*A <= 3, B >= -2, B < 0, C == 3},
    {{point(A - 4*B + 6*C, 2), false, "mixed lower open point"},
     {closure_point(A - 4*B + 6*C, 2), true, "mixed lower closure point"},
     {point(3*A + 6*C, 2), false, "mixed upper open point"},
     {closure_point(3*A + 6*C, 2), true, "mixed upper closure point"},
     {point(3*A - 2*B + 6*C, 2), true, "closed first face and interior second"},
     {point(A - B + 4*C), false, "point outside fixed coordinate"},
     {closure_point(A - B + 4*C), false, "closure outside fixed coordinate"}});
}

// Directions must lead towards the unbounded side in every active coordinate.
/*! @verifies PPL-SPEC-000973 */
bool
opposing_halfline_ray_generators() {
  const Variable A(0), B(1);
  return check_literal_generator_box(2, {A >= 1, B <= -2},
    {{ray(A - B), true, "positive A and negative B ray"},
     {ray(2*A - 3*B), true, "scaled admissible ray"},
     {ray(-A - B), false, "ray crosses finite A lower bound"},
     {ray(A + B), false, "ray crosses finite B upper bound"},
     {ray(-B), true, "zero A component and negative B ray"},
     {line(A - B), false, "opposite half-lines do not give a line"}});
}

// Openness does not change recession signs; a singleton forbids motion.
/*! @verifies PPL-SPEC-000973 */
bool
strict_halfline_and_singleton_ray_generators() {
  const Variable A(0), B(1), C(2);
  return check_literal_generator_box(3, {A > 0, B < 2, C == 1},
    {{ray(A - B + 0*C), true, "strict admissible ray"},
     {ray(-A - B + 0*C), false, "strict lower side wrong direction"},
     {ray(A + B + 0*C), false, "strict upper side wrong direction"},
     {ray(A - B + C), false, "motion in a fixed coordinate"},
     {ray(-B + 0*C), true, "strict donor ray with other components zero"}});
}

// A bounded coordinate with zero direction does not obstruct free lineality.
/*! @verifies PPL-SPEC-000973 */
bool
free_coordinate_line_generators() {
  const Variable A(0), B(1), C(2);
  return check_literal_generator_box(3, {A >= -1, A <= 1},
    {{line(B + C), true, "line in free coordinates"},
     {line(3*B - 2*C), true, "nonunit line in free coordinates"},
     {line(A + B + 0*C), false, "line crosses bounded first coordinate"},
     {line(-A + 2*C), false, "reflected bounded line component"}});
}

// Infinite interval bounds impose no finite cutoff, but the remaining sides do.
/*! @verifies PPL-SPEC-000973 */
bool
unbounded_point_coordinate_generators() {
  const Variable A(0), B(1), C(2);
  return check_literal_generator_box(3, {A >= -1, C <= 2},
    {{point(-A + 10*B + 2*C), true, "point on both finite faces"},
     {point(4*A - 10*B - 3*C), true, "point towards unbounded sides"},
     {closure_point(-A + 2*C), true, "closure on finite faces with free B"},
     {point(-2*A + 100*B + 2*C), false, "point crosses finite lower bound"},
     {point(10*A - 100*B + 3*C), false, "point crosses finite upper bound"},
     {closure_point(10*A - 100*B + 3*C), false, "closure crosses finite upper bound"}});
}

// Empty sets subsume no generator; R^0 subsumes its point and closure point.
/*! @verifies PPL-SPEC-000973 */
bool
empty_and_zero_dimension_generator_relations() {
  const Variable A(0), B(1);
  const TBox empty(2, EMPTY);
  const NNC_Polyhedron exact_empty(2, EMPTY);
  bool ok = check_literal_generator_cases(empty, exact_empty,
    {{point(A - B), false, "empty point relation"},
     {closure_point(A + B), false, "empty closure relation"},
     {ray(A + B), false, "empty ray relation"},
     {line(A - B), false, "empty line relation"}});
  const TBox zero(0), zero_empty(0, EMPTY);
  const NNC_Polyhedron exact_zero(0), exact_zero_empty(0, EMPTY);
  ok &= check_literal_generator_cases(zero, exact_zero,
    {{point(), true, "R^0 point relation"},
     {closure_point(), true, "R^0 closure relation"}});
  ok &= check_literal_generator_cases(zero_empty, exact_zero_empty,
    {{point(), false, "empty R^0 point relation"},
     {closure_point(), false, "empty R^0 closure relation"}});
  return ok;
}


// A shorter generator is zero in omitted coordinates. The origin is not in
// the singleton A=1, whether supplied as a point or as a closure point.
/*! @verifies PPL-SPEC-000975 */
bool
short_origin_generator_rejection() {
  const Variable A(0);
  TBox box(1);
  box.add_constraint(A == 1);
  const Generator p = point();
  const Generator c = closure_point();
  const Poly_Gen_Relation none = Poly_Gen_Relation::nothing();
  bool ok = box.relation_with(p) == none;
  ok &= box.relation_with(c) == none;
  return ok && box.OK() && p.space_dimension() == 0
    && c.space_dimension() == 0;
}

// The shorter point has coordinates (1,0,0), excluded by C>=1.
// Explicitly zero-extending it must leave the answer unchanged.
/*! @verifies PPL-SPEC-000975 */
bool
short_point_constrained_suffix_rejection() {
  const Variable A(0), C(2);
  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(C >= 1);
  const Generator short_point = point(A);
  Generator extended(short_point);
  extended.set_space_dimension(3);
  const Poly_Gen_Relation none = Poly_Gen_Relation::nothing();
  bool ok = box.relation_with(short_point) == none;
  ok &= box.relation_with(extended) == none;
  return ok && box.OK() && short_point.space_dimension() == 1;
}

// Omitted zero coordinates are also admissible on closed singleton faces.
/*! @verifies PPL-SPEC-000975 */
bool
short_generator_closed_zero_suffix_acceptance() {
  const Variable A(0), B(1), C(2);
  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(B >= -2);
  box.add_constraint(B <= 2);
  box.add_constraint(C == 0);
  const TBox saved(box);
  const Generator p = point(A);
  const Generator c = closure_point(A);
  Generator extended_p(p), extended_c(c);
  extended_p.set_space_dimension(3);
  extended_c.set_space_dimension(3);
  const Poly_Gen_Relation subsumes = Poly_Gen_Relation::subsumes();
  bool ok = box.relation_with(p) == subsumes;
  ok &= box.relation_with(c) == subsumes;
  ok &= box.relation_with(extended_p) == subsumes;
  ok &= box.relation_with(extended_c) == subsumes;
  TBox zero(3);
  zero.add_constraint(A == 0);
  zero.add_constraint(B == 0);
  zero.add_constraint(C == 0);
  ok &= zero.relation_with(point()) == subsumes;
  ok &= zero.relation_with(closure_point()) == subsumes;
  return ok && box == saved && box.OK() && zero.OK()
    && p.space_dimension() == 1 && c.space_dimension() == 1;
}

// On an omitted open face at zero, a point is outside but its closure point
// is a limit. Moving either face beyond zero excludes both generators.
/*! @verifies PPL-SPEC-000975 */
bool
short_generator_open_and_excluded_zero_suffix() {
  const Variable A(0), C(2);
  const Generator p = point(A);
  const Generator c = closure_point(A);
  const Poly_Gen_Relation none = Poly_Gen_Relation::nothing();
  const Poly_Gen_Relation subsumes = Poly_Gen_Relation::subsumes();
  bool ok = true;
  for (int side : {-1, 1}) {
    TBox open(3);
    open.add_constraint(A == 1);
    open.add_constraint(side*C > 0);
    const TBox saved_open(open);
    ok &= open.relation_with(p) == none;
    ok &= open.relation_with(c) == subsumes;
    TBox excluded(3);
    excluded.add_constraint(A == 1);
    excluded.add_constraint(side*C >= 1);
    const TBox saved_excluded(excluded);
    ok &= excluded.relation_with(p) == none;
    ok &= excluded.relation_with(c) == none;
    ok &= open == saved_open && excluded == saved_excluded
      && open.OK() && excluded.OK();
  }
  return ok && p.space_dimension() == 1 && c.space_dimension() == 1;
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_universe_saturates_false_strict_zero_constraint);
  DO_TEST(zero_dimensional_universe_is_disjoint_from_false_strict_constant);
  DO_TEST(zero_dimensional_universe_implies_true_strict_constant);
  DO_TEST(hidden_empty_shape_has_all_strict_constraint_flags);
  DO_TEST(boundary_hyperplane_saturates_excluded_strict_halfspace);
  DO_TEST(separated_equality_is_disjoint_from_strict_halfspace);
  DO_TEST(upper_bounded_axis_crosses_strict_lower_halfspace);
  DO_TEST(lower_bounded_region_crosses_stricter_relation);
  DO_TEST(positive_axis_bound_implies_strict_halfspace);
  DO_TEST(negative_axis_bound_excludes_positive_strict_relation);
  DO_TEST(nonempty_shape_saturates_constant_nonstrict_equality);
  DO_TEST(nonempty_shape_saturates_false_strict_constant);
  DO_TEST(nonempty_shape_saturates_constant_equality);
  DO_TEST(points_on_wrong_sides_of_fixed_relation_are_not_subsumed);
  DO_TEST(negative_ray_is_not_subsumed_by_nonnegative_halfspace);
  DO_TEST(axis_line_is_not_subsumed_by_nonnegative_halfspace);
  DO_TEST(external_closure_point_is_not_subsumed_by_origin);
  DO_TEST(diagonal_ray_violates_fixed_coordinate);
  DO_TEST(external_point_violates_equality_hyperplane);
  DO_TEST(strict_relation_checks_nonfirst_coordinate);
  DO_TEST(closed_dyadic_corner_generators);
  DO_TEST(open_faces_point_and_closure_generators);
  DO_TEST(mixed_open_corner_and_singleton_generators);
  DO_TEST(opposing_halfline_ray_generators);
  DO_TEST(strict_halfline_and_singleton_ray_generators);
  DO_TEST(free_coordinate_line_generators);
  DO_TEST(unbounded_point_coordinate_generators);
  DO_TEST(empty_and_zero_dimension_generator_relations);
  DO_TEST(short_origin_generator_rejection);
  DO_TEST(short_point_constrained_suffix_rejection);
  DO_TEST(short_generator_closed_zero_suffix_acceptance);
  DO_TEST(short_generator_open_and_excluded_zero_suffix);
END_MAIN
