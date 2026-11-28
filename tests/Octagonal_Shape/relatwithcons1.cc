/* Test Octagonal_Shape::relation_with(c).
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

namespace {

/*!
    @verifies PPL-SPEC-001157
*/
bool
zero_dimensional_empty_octagon_has_all_constraint_flags() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2, EMPTY);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(A >= 0);

  using namespace IO_Operators;
  nout << "oct.relation_with(A >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included()
    && Poly_Con_Relation::is_disjoint();

 return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
separated_unary_halfspaces_are_disjoint() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(y <= -1);

  print_constraints(oct, "*** oct ***");

  Constraint c(y >= 0);

  print_constraint(c, "*** c ***");

  Poly_Con_Relation rel = oct.relation_with(c);

  using namespace IO_Operators;
  nout << "oct.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
overlapping_unary_halfspaces_strictly_intersect() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(y <= 1);

  print_constraints(oct, "*** oct ***");

  Constraint c(y >= 0);

  print_constraint(c, "*** c ***");

  Poly_Con_Relation rel = oct.relation_with(c);

  using namespace IO_Operators;
  nout << "oct.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
difference_line_crosses_sum_equality() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x - y == 0);

  print_constraints(oct, "*** oct ***");

  Constraint c(x + y == 0);

  print_constraint(c, "*** c ***");

  Poly_Con_Relation rel = oct.relation_with(c);

  using namespace IO_Operators;
  nout << "oct.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
sum_and_difference_closure_implies_sum_halfspace() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  TOctagonal_Shape oct(4);
  oct.add_constraint(x - y == 0);
  oct.add_constraint(w <= 1);
  oct.add_constraint(x + z >= 3);
  oct.add_constraint(z - w <= 2);

  print_constraints(oct, "*** oct ***");

  Constraint c(x + w >= 0);

  print_constraint(c, "*** c ***");

  Poly_Con_Relation rel = oct.relation_with(c);

  using namespace IO_Operators;
  nout << "oct.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
lower_bounded_axis_excludes_external_equality() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x + y >= 1);
  cs.insert(y >= 5);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  // An equality constraint non-intersecting the octagon.
  Constraint c(y == -1);

  print_constraint(c, "*** c ***");

  Poly_Con_Relation rel = oct.relation_with(c);

  using namespace IO_Operators;
  nout << "oct.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
nonempty_octagon_excludes_false_constant_constraint() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A == 0);
  cs.insert(B <= -1);
  cs.insert(A - B <= 2);

  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(Constraint::zero_dim_false());

  using namespace IO_Operators;
  nout << "oct.relation_with(Constraint::zero_dim_false()) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
fixed_axis_saturates_excluded_strict_halfspace() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(x == 1);
  oct.add_constraint(y <= 0);
  oct.add_constraint(z >= 2);

  print_constraints(oct, "*** oct ***");

  Constraint c(x > 1);

  print_constraint(c, "*** c ***");

  Poly_Con_Relation rel = oct.relation_with(c);

  using namespace IO_Operators;
  nout << "oct.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
  \brief Check sparse high dimensional octagon crosses large axis bound.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001157
*/
bool
sparse_high_dimensional_octagon_crosses_large_axis_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);
  Variable H(7);
  Variable I(8);
  Variable J(9);
  Variable K(10);
  Variable L(11);
  Variable M(12);
  Variable N(13);
  Variable O(14);
  Variable P(15);
  Variable Q(16);
  Variable R(17);
  Variable S(18);
  Variable T(19);
  Variable U(20);
  Variable V(21);
  Variable W(22);
  Variable X(23);
  Variable Y(24);
  Variable Z(25);
  Variable A1(26);
  Variable B1(27);
  Variable C1(28);
  Variable D1(29);
  Variable E1(30);
  Variable F1(31);
  Variable G1(32);
  Variable H1(33);

  // Unary octagonal bounds are doubled in the matrix.
  const int limit = PPL_COEFFICIENT_BITS == 8 ? 31 : 511;
  TOctagonal_Shape oct(34);
  oct.add_constraint(C >= 4);
  oct.add_constraint(D >= 1);
  oct.add_constraint(G == 0);
  oct.add_constraint(L >= 5);
  oct.add_constraint(O >= 1);
  oct.add_constraint(A1 >= -1);
  oct.add_constraint(A1 <= limit);
  oct.add_constraint(C1 >= 0);
  oct.add_constraint(H1 >= 1);
  oct.add_constraint(C + D >= 5);
  oct.add_constraint(E - F == 0);
  oct.add_constraint(C - G >= 4);
  oct.add_constraint(C + G >= 4);
  oct.add_constraint(D - G >= 1);
  oct.add_constraint(D + G >= 1);
  oct.add_constraint(J - K == 0);
  oct.add_constraint(L - C >= 1);
  oct.add_constraint(C + L >= 9);
  oct.add_constraint(D + L >= 6);
  oct.add_constraint(L - G >= 5);
  oct.add_constraint(G + L >= 5);
  oct.add_constraint(M - N == 0);
  oct.add_constraint(C + O >= 5);
  oct.add_constraint(D + O >= 2);
  oct.add_constraint(O - G >= 1);
  oct.add_constraint(G + O >= 1);
  oct.add_constraint(L + O >= 6);
  oct.add_constraint(R - S == 0);
  oct.add_constraint(U - V == 0);
  oct.add_constraint(W - X == 0);
  oct.add_constraint(Y - Z == 0);
  oct.add_constraint(A1 - C <= limit - 4);
  oct.add_constraint(C + A1 >= 3);
  oct.add_constraint(A1 - D <= limit - 1);
  oct.add_constraint(D + A1 >= 0);
  oct.add_constraint(G - A1 <= 1);
  oct.add_constraint(A1 - G <= limit);
  oct.add_constraint(G + A1 >= -1);
  oct.add_constraint(G + A1 <= limit);
  oct.add_constraint(A1 - L <= limit - 5);
  oct.add_constraint(L + A1 >= 4);
  oct.add_constraint(A1 - O <= limit - 1);
  oct.add_constraint(O + A1 >= 0);
  oct.add_constraint(C + C1 >= 4);
  oct.add_constraint(D + C1 >= 1);
  oct.add_constraint(G -C1 <= 0);
  oct.add_constraint(G + C1 >= 0);
  oct.add_constraint(L + C1 >= 5);
  oct.add_constraint(C1 - O <= 0);
  oct.add_constraint(O + C1 >= 1);
  oct.add_constraint(A1 - C1 <= limit);
  oct.add_constraint(A1 + C1 >= -1);
  oct.add_constraint(D1 - E1 == 0);
  oct.add_constraint(C + H1 >= 5);
  oct.add_constraint(D + H1 >= 2);
  oct.add_constraint(H1 - G >= 1);
  oct.add_constraint(G + H1 >= 1);
  oct.add_constraint(L + H1 >= 6);
  oct.add_constraint(O + H1 >= 2);
  oct.add_constraint(A1 - H1 <= limit - 1);
  oct.add_constraint(A1 + H1 >= 0);
  oct.add_constraint(C1 + H1 >= 1);
  print_constraints(oct, "*** oct ***");

  Constraint c(C1 >= limit);

  print_constraint(c, "*** c ***");

  Poly_Con_Relation rel = oct.relation_with(c);

  using namespace IO_Operators;
  nout << "oct.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
negative_difference_interval_excludes_positive_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A == 0);
  cs.insert(B <= -1);
  cs.insert(A - B <= 2);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(B - A == 1);

  using namespace IO_Operators;
  nout << "oct.relation_with(B - A == 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
zero_dimensional_universe_saturates_tautological_inequality() {
  // The zero-dim universe octagon.
  TOctagonal_Shape oct(0);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(Linear_Expression(0) >= 0);

  using namespace IO_Operators;
  nout << "oct.relation_with(0 >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
zero_dimensional_universe_excludes_false_inequality() {
  // The zero-dim universe octagon.
  TOctagonal_Shape oct(0);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(Linear_Expression(0) >= 1);

  using namespace IO_Operators;
  nout << "oct.relation_with(0 >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
zero_dimensional_universe_implies_positive_constant() {
  // The zero-dim universe octagon.
  TOctagonal_Shape oct(0);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(Linear_Expression(1) >= 0);

  using namespace IO_Operators;
  nout << "oct.relation_with(1 >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
positive_dimensional_empty_octagon_has_all_constraint_flags() {
  Variable A(0);

  // An empty octagon.
  TOctagonal_Shape oct(1, EMPTY);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(A >= 0);

  using namespace IO_Operators;
  nout << "oct.relation_with(A >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
sum_equality_saturates_closed_lower_halfspace() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A + B == 3);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(A + B >= 3);

  using namespace IO_Operators;
  nout << "oct.relation_with(A + B >= 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
sum_upper_halfspace_crosses_closed_lower_halfspace() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A + B <= 3);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(A + B >= 3);

  using namespace IO_Operators;
  nout << "oct.relation_with(A + B >= 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
triangle_implies_weaker_sum_upper_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A + B <= 3);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(A + B <= 10);

  using namespace IO_Operators;
  nout << "oct.relation_with(A + B <= 10) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
triangle_implies_attained_sum_lower_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A + B <= 3);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(A + B >= 1);

  using namespace IO_Operators;
  nout << "oct.relation_with(A + B >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
triangle_touches_difference_lower_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A + B <= 3);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(B - A >= 1);

  using namespace IO_Operators;
  nout << "oct.relation_with(B - A >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
negative_difference_interval_excludes_strict_positive_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A == 0);
  cs.insert(B <= -1);
  cs.insert(A - B <= 2);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(B - A > 1);

  using namespace IO_Operators;
  nout << "oct.relation_with(B - A > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}


// This oracle concerns the image of a nonempty set under one scalar linear
// functional: a closed finite interval, a closed ray, or all of R. It does
// not inspect a DBM or ask another numerical abstraction for a relation.
/*!
  @verifies PPL-SPEC-001157
*/
Poly_Con_Relation literal_scalar_relation(bool has_lower, int lower,
                                         bool has_upper, int upper,
                                         Relation_Symbol relation, int cut) {
  const bool saturates = has_lower && has_upper && lower == cut && upper == cut;
  bool included, disjoint;
  if (relation == EQUAL) {
    included = saturates;
    disjoint = (has_lower && lower > cut) || (has_upper && upper < cut);
  }
  else if (relation == GREATER_THAN) {
    included = has_lower && lower > cut;
    disjoint = has_upper && upper <= cut;
  }
  else {
    included = has_lower && lower >= cut;
    disjoint = has_upper && upper < cut;
  }
  Poly_Con_Relation result = included ? Poly_Con_Relation::is_included()
    : disjoint ? Poly_Con_Relation::is_disjoint()
               : Poly_Con_Relation::strictly_intersects();
  if (saturates) result = result && Poly_Con_Relation::saturates();
  return result;
}
/*!
  @verifies PPL-SPEC-001157
*/
bool check_literal_scalar_relations(const TOctagonal_Shape& source,
                                    const Linear_Expression& expression,
                                    bool has_lower, int lower,
                                    bool has_upper, int upper) {
  const TOctagonal_Shape saved(source);
  for (int cut : {-11, -10, -4, -3, -2, 0, 3, 8, 12, 13})
    for (Relation_Symbol relation : {EQUAL, GREATER_OR_EQUAL, GREATER_THAN}) {
      const Constraint query = relation == EQUAL ? expression == cut
        : relation == GREATER_THAN ? expression > cut : expression >= cut;
      if (source.relation_with(query) != literal_scalar_relation(
             has_lower, lower, has_upper, upper, relation, cut)) return false;
    }
  return source.OK() && source == saved;
}
/*!
    @verifies PPL-SPEC-001157
*/
bool positive_dimensional_constant_constraints_obey_vacuous_and_literal_truth() {
  const Variable A(0), B(1), D(3);
  TOctagonal_Shape universe(4), slice(4), empty(4, EMPTY);
  slice.add_constraint(A - B == 2); slice.add_constraint(B >= -1);
  const Poly_Con_Relation empty_relation = Poly_Con_Relation::is_disjoint()
    && Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();
  for (int value : {-1, 0, 1}) {
    const Linear_Expression expression(value + 0*D);
    for (Relation_Symbol relation : {EQUAL, GREATER_OR_EQUAL, GREATER_THAN}) {
      const Constraint query = relation == EQUAL ? expression == 0
        : relation == GREATER_THAN ? expression > 0 : expression >= 0;
      const Poly_Con_Relation expected = literal_scalar_relation(
        true, value, true, value, relation, 0);
      if (universe.relation_with(query) != expected
          || slice.relation_with(query) != expected
          || empty.relation_with(query) != empty_relation) return false;
    }
  }
  return universe.is_universe() && !slice.is_empty() && empty.is_empty();
}
/*!
    @verifies PPL-SPEC-001157
*/
bool finite_binary_strips_distinguish_strict_boundary_disjointness() {
  const Variable A(0), B(1), D(3);
  TOctagonal_Shape source(4);
  source.add_constraint(A + B >= -2); source.add_constraint(A + B <= 3);
  source.add_constraint(D == 0);
  // All values in[-2,3] occur, with both endpoints attained. Strict cuts
  // exactly at an endpoint exclude that face rather than its hyperplane.
  return check_literal_scalar_relations(source, A + B, true, -2, true, 3);
}
/*!
    @verifies PPL-SPEC-001157
*/
bool three_term_functional_has_literal_box_vertex_extrema() {
  const Variable A(0), B(1), C(2);
  TOctagonal_Shape source(4);
  source.add_constraint(A >= -1); source.add_constraint(A <= 2);
  source.add_constraint(B >= 0); source.add_constraint(B <= 2);
  source.add_constraint(C >= -2); source.add_constraint(C <= 1);
  //2A+3B-C is minimized at(-1,0,1), maximized at(2,2,-2).
  return check_literal_scalar_relations(source, 2*A + 3*B - C,
                                         true, -3, true, 12);
}
/*!
    @verifies PPL-SPEC-001157
*/
bool three_term_functionals_distinguish_two_real_rays_and_free_support() {
  const Variable A(0), B(1), C(2);
  TOctagonal_Shape lower_ray(4), upper_ray(4), all(4);
  lower_ray.add_constraint(A >= -1); lower_ray.add_constraint(B <= 2);
  lower_ray.add_constraint(C >= -2);
  upper_ray.add_constraint(A <= 2); upper_ray.add_constraint(B >= -1);
  upper_ray.add_constraint(C <= 1);
  return check_literal_scalar_relations(lower_ray, 2*A - 3*B + C,
                                         true, -10, false, 0)
    && check_literal_scalar_relations(upper_ray, 2*A - 3*B + C,
                                       false, 0, true, 8)
    && check_literal_scalar_relations(all, 2*A - 3*B + C,
                                       false, 0, false, 0);
}

// A zero-dimensional nonempty shape consists of the unique empty tuple.
// A constant expression is true or false there by its literal integer value;
// saturation means that value is zero, independently of strictness.
/*!
  @verifies PPL-SPEC-001157
*/
bool
constant_relation_matrix(unsigned kind, bool empty) {
  for (dimension_type dim : {dimension_type(0), dimension_type(1),
                             dimension_type(3)}) {
    for (int constant : {-11, -1, 0, 1, 13}) {
      TOctagonal_Shape shape(dim, empty ? EMPTY : UNIVERSE);
      const TOctagonal_Shape original(shape);
      const Linear_Expression expression(constant);
      Constraint constraint(expression == 0);
      if (kind == 1)
        constraint = (expression >= 0);
      else if (kind == 2)
        constraint = (expression > 0);
      const bool truth = kind == 0 ? constant == 0
                        : kind == 1 ? constant >= 0 : constant > 0;
      Poly_Con_Relation expected = empty
        ? Poly_Con_Relation::is_included()
            && Poly_Con_Relation::is_disjoint()
            && Poly_Con_Relation::saturates()
        : truth ? Poly_Con_Relation::is_included()
                : Poly_Con_Relation::is_disjoint();
      if (!empty && constant == 0)
        expected = expected && Poly_Con_Relation::saturates();
      for (unsigned repetition = 0; repetition != 2; ++repetition) {
        const Poly_Con_Relation actual = shape.relation_with(constraint);
        if (actual != expected || !shape.OK() || shape != original) {
          nout << "constant relation kind=" << kind << " dimension=" << dim
               << " constant=" << constant << " empty=" << empty << '\n';
          return false;
        }
      }
    }
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
constant_equalities_use_literal_truth_and_zero_saturation() {
  return constant_relation_matrix(0, false);
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
constant_weak_inequalities_use_literal_truth_and_zero_saturation() {
  return constant_relation_matrix(1, false);
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
constant_strict_inequalities_separate_saturation_from_inclusion() {
  return constant_relation_matrix(2, false);
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
empty_shapes_satisfy_every_constant_constraint_relation() {
  return constant_relation_matrix(0, true)
    && constant_relation_matrix(1, true)
    && constant_relation_matrix(2, true);
}

template <typename T>
bool
check_large_unary_constraint_thresholds() {
  const Variable A(0), B(1);
  Octagonal_Shape<T> range(2);
  range.add_constraint(A >= -100);
  range.add_constraint(A <= 100);
  range.add_constraint(B >= 0);
  return range.relation_with(A <= 100) == Poly_Con_Relation::is_included()
    && range.relation_with(A >= -100) == Poly_Con_Relation::is_included()
    && range.relation_with(A < 100) == Poly_Con_Relation::strictly_intersects()
    && range.relation_with(A > 100) == Poly_Con_Relation::is_disjoint()
    && range.bounds_from_above(A-100)
    && range.bounds_from_below(A+100)
    && !range.bounds_from_above(B-100)
    && range.OK();
}

/*!
    @verifies PPL-SPEC-001157
    @verifies PPL-SPEC-001160
*/
bool
unary_queries_allow_bounds_with_large_doubles() {
  return check_large_unary_constraint_thresholds<int64_t>()
    && check_large_unary_constraint_thresholds<mpq_class>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_empty_octagon_has_all_constraint_flags);
  DO_TEST(separated_unary_halfspaces_are_disjoint);
  DO_TEST(overlapping_unary_halfspaces_strictly_intersect);
  DO_TEST(difference_line_crosses_sum_equality);
  DO_TEST(sum_and_difference_closure_implies_sum_halfspace);
  DO_TEST(lower_bounded_axis_excludes_external_equality);
  DO_TEST(nonempty_octagon_excludes_false_constant_constraint);
  DO_TEST(fixed_axis_saturates_excluded_strict_halfspace);
  DO_TEST(sparse_high_dimensional_octagon_crosses_large_axis_bound);
  DO_TEST(negative_difference_interval_excludes_positive_equality);
  DO_TEST(zero_dimensional_universe_saturates_tautological_inequality);
  DO_TEST(zero_dimensional_universe_excludes_false_inequality);
  DO_TEST(zero_dimensional_universe_implies_positive_constant);
  DO_TEST(positive_dimensional_empty_octagon_has_all_constraint_flags);
  DO_TEST(sum_equality_saturates_closed_lower_halfspace);
  DO_TEST(sum_upper_halfspace_crosses_closed_lower_halfspace);
  DO_TEST(triangle_implies_weaker_sum_upper_bound);
  DO_TEST(triangle_implies_attained_sum_lower_bound);
  DO_TEST(triangle_touches_difference_lower_halfspace);
  DO_TEST(negative_difference_interval_excludes_strict_positive_bound);
  DO_TEST(positive_dimensional_constant_constraints_obey_vacuous_and_literal_truth);
  DO_TEST(finite_binary_strips_distinguish_strict_boundary_disjointness);
  DO_TEST(three_term_functional_has_literal_box_vertex_extrema);
  DO_TEST(three_term_functionals_distinguish_two_real_rays_and_free_support);
  DO_TEST(constant_equalities_use_literal_truth_and_zero_saturation);
  DO_TEST(constant_weak_inequalities_use_literal_truth_and_zero_saturation);
  DO_TEST(constant_strict_inequalities_separate_saturation_from_inclusion);
  DO_TEST(empty_shapes_satisfy_every_constant_constraint_relation);
  DO_TEST(unary_queries_allow_bounds_with_large_doubles);
END_MAIN
