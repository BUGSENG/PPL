/* Test BD_Shape::generalized_affine_image().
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
#include <utility>
#include <initializer_list>
#include <array>

namespace {

/*! @verifies PPL-SPEC-001113 */
bool
lower_update_transfers_offset_difference() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A <= B);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(B, GREATER_OR_EQUAL, A+2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(B - A >= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image"
                        "(B, GREATER_OR_EQUAL, A+2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
equality_update_matches_affine_translation() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(B >= 0);
  bds.add_constraint(A - B >= 0);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds);

  bds.generalized_affine_image(A, EQUAL, A + 2);

  known_result.affine_image(A, A + 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image"
                    "(A, EQUAL, A + 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
relational_update_preserves_empty_input() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2, EMPTY);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(A, LESS_OR_EQUAL, B + 1);

  BD_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image"
                    "(A, LESS_OR_EQUAL, B + 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
self_lower_update_preserves_implied_difference_bound() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);

  bds.add_constraint(x >= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(x, GREATER_OR_EQUAL, 2*x - 2, 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x >= 1);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(- y <= 1);
  known_result.add_constraint(x - y >= -1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(x, "
                        "GREATER_OR_EQUAL, 2*x - 2, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
other_axis_lower_update_preserves_source_interval() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x >= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(y, GREATER_OR_EQUAL, 2*x - 2, 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x >= 2);
  known_result.add_constraint(x <= 5);
  known_result.add_constraint(y >= x - 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(y, "
                        "GREATER_OR_EQUAL, 2*x - 2, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
self_expression_lower_update_forgets_upper_bound() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(A);
  Linear_Expression e2(A);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A <= B);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(e1, GREATER_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(A, "
                        "GREATER_OR_EQUAL, A) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
constant_lower_update_forgets_old_target_relations() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A - B <= 0);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(A, GREATER_OR_EQUAL, Linear_Expression(1));

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(A, "
                        "GREATER_OR_EQUAL, 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
negated_lhs_upper_update_imposes_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A - B <= 0);
  bds.add_constraint(B - C == 2);
  bds.add_constraint(C - A <= -2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(-B, LESS_OR_EQUAL, Linear_Expression(1));

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(A - C == 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(B >= -1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(-B, "
                        "LESS_OR_EQUAL, 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
expression_upper_update_transfers_source_offset() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(C);
  Linear_Expression e2(A + 1);

  TBD_Shape bds(3);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);
  bds.add_constraint(C <= 2);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(e1, LESS_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(B <= 5);
  known_result.add_constraint(C - A <= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(C, "
                        "LESS_OR_EQUAL, A + 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
constant_upper_update_replaces_old_target_interval() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(A, LESS_OR_EQUAL, Linear_Expression(1));

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(A, "
                        "LESS_OR_EQUAL, 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
scaled_lhs_upper_update_uses_old_rhs_value() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x == 4);
  bds.add_constraint(y <= 0);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(3*x + 2, LESS_OR_EQUAL, 2*x - 3);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y <= 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_image(3*x + 2, "
                    "LESS_OR_EQUAL, 2*x - 3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
constant_lhs_equality_filters_existing_coordinates() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x - y <= 7);
  bds.add_constraint(y >= 1);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds);

  bds.generalized_affine_image(Linear_Expression(6), EQUAL, 3*x - 4);

  known_result.add_constraint(3*x == 10);

  bool ok = check_result(bds, known_result, "3.98e-7", "2.39e-7", "1.59e-7");

  print_constraints(bds,
                    "*** bds.generalized_affine_image(6, EQUAL, 3*x - 4) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
multivariate_lhs_update_has_universe_difference_hull() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B >= 0);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(2*B + 3*A,
                               LESS_OR_EQUAL, Linear_Expression(1));

  BD_Shape<mpq_class> known_result(2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(3*A + 2*B, "
                         "LESS_OR_EQUAL, 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
negative_lhs_equality_matches_affine_copy() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A == 0);
  bds.add_constraint(B >= 1);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds);

  bds.generalized_affine_image(-2*A + 5, EQUAL, -4*B);

  known_result.affine_image(A, 4*B + 5, 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_image(-2*A + 5, "
                    "EQUAL, -4*B) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
overlapping_multivariate_lower_update_forgets_old_equalities() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(A + 2*B - 5, GREATER_OR_EQUAL, 3*B);

  BD_Shape<mpq_class> known_result(2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(A + 2*B - 5, "
                        "GREATER_OR_EQUAL, 3*B) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
multivariate_upper_update_preserves_untouched_axis_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(2*B + C + 1, LESS_OR_EQUAL, A - 3*B + 2*C);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_image(2*B + C + 1, "
                    "LESS_OR_EQUAL, A - 3*B + 2*C) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
multivariate_lower_update_preserves_untouched_axis_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(2*B + C + 1, GREATER_OR_EQUAL, A - 3*B + 2*C);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(2*B + C + 1, "
                        "GREATER_OR_EQUAL, A - 3*B + 2*C) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
overlapping_negative_lhs_preserves_untouched_derived_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(-2*A - B - 1,
                              GREATER_OR_EQUAL, 3*A + B + 4*C - 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C <= 3);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(-2*A - B - 1, "
                        "GREATER_OR_EQUAL, 3*A + B + 4*C - 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
negative_single_axis_lhs_preserves_other_equality_class() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(-2*C + 3, LESS_OR_EQUAL, -3*B + 4);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A - B == 0);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(A <= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(-2*C + 3, "
                        "LESS_OR_EQUAL, -3*B + 4) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001113 */
bool
false_constant_guard_makes_image_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(Linear_Expression(3),
                               GREATER_OR_EQUAL,
                               Linear_Expression(4));

  BD_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_image(3, "
                    "GREATER_OR_EQUAL, 4) ***");

  return ok;
}

// Compute the exact relation image with a fresh coordinate, then optimize
// each unary/difference form independently to check the proposed BD hull.
// Copy before extracting constraints, so the oracle does not close the
// representation on which the tested operation runs.
/*! @verifies PPL-SPEC-001113 */
bool
check_variable_image(const TBD_Shape& input, const Variable var,
                     const Relation_Symbol rel,
                     const Linear_Expression& expr, const int denominator,
                     const C_Polyhedron& expected,
                     const C_Polyhedron* envelope = nullptr) {
  using namespace IO_Operators;
  TBD_Shape result(input);
  const dimension_type dim = input.space_dimension();
  C_Polyhedron reference(dim);
  reference.add_constraints(input.constraints());
  reference.add_space_dimensions_and_embed(1);
  const Variable fresh(dim);
  if ((rel == LESS_OR_EQUAL) == (denominator > 0)) {
    reference.add_constraint(denominator*fresh <= expr);
  }
  else {
    reference.add_constraint(denominator*fresh >= expr);
  }
  Partial_Function swap;
  for (dimension_type i = 0; i < dim; ++i) {
    swap.insert(i, i == var.id() ? dim : i);
  }
  swap.insert(dim, var.id());
  reference.map_space_dimensions(swap);
  reference.remove_higher_space_dimensions(dim);

  C_Polyhedron hull(dim, reference.is_empty() ? EMPTY : UNIVERSE);
  if (!reference.is_empty()) {
    // Index dim denotes the constant zero, giving unary forms as well.
    for (dimension_type i = 0; i <= dim; ++i) {
      for (dimension_type j = 0; j <= dim; ++j) {
        if (i == j) {
          continue;
        }
        Linear_Expression form;
        if (i < dim) {
          form += Variable(i);
        }
        if (j < dim) {
          form -= Variable(j);
        }
        Coefficient numerator;
        Coefficient divisor;
        bool attained;
        if (reference.maximize(form, numerator, divisor, attained)) {
          hull.add_constraint(divisor*form <= numerator);
        }
      }
    }
  }

  result.generalized_affine_image(var, rel, expr, denominator);
  C_Polyhedron actual(dim);
  actual.add_constraints(result.constraints());
  const bool hull_ok = hull == expected;
  const bool sound = actual.contains(reference);
  const bool precise = envelope != nullptr
    ? envelope->contains(actual) : actual == expected;
  nout << "variable image: " << var
       << (rel == LESS_OR_EQUAL ? " <= (" : " >= (") << expr
       << ")/" << denominator << endl;
  if (!hull_ok || !sound || !precise) {
    nout << "hull_ok = " << hull_ok << ", sound = " << sound
         << ", precise = " << precise << endl;
    print_constraints(input, "*** input ***");
    print_constraints(reference, "*** exact relation image ***");
    print_constraints(hull, "*** independently optimized BD hull ***");
    print_constraints(expected, "*** expected BD hull ***");
    print_constraints(result, "*** computed image ***");
    if (envelope != nullptr) {
      print_constraints(*envelope, "*** precision envelope ***");
    }
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001113
*/
bool
free_contributor_slope_controls_representable_difference_bounds() {
  const Variable v(0), w(1), z(2);
  struct Case {
    int coefficient;
    bool old_target;
  };
  const std::array<Case, 4> cases = {{{1, false}, {1, true},
                                    {-1, false}, {2, false}}};
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  const std::array<int, 2> denominators = {{1, -2}};
  for (const Case& c : cases) {
    for (const Relation_Symbol rel : relations) {
      for (const int d : denominators) {
        TBD_Shape input(3);
        input.add_constraint(z >= 0);
        input.add_constraint(z <= 2);
        if (!c.old_target && c.coefficient == 1) {
          input.minimized_constraints();
        }
        C_Polyhedron expected(3);
        expected.add_constraint(z >= 0);
        expected.add_constraint(z <= 2);
        // Only the slope +1 in the untouched free variable admits a
        // finite difference bound: max(2z+1)=5, min(2z+1)=1.
        // The other slopes make every target difference unbounded;
        // an overwritten free contributor disappears on projection.
        if (!c.old_target && c.coefficient == 1) {
          if (rel == LESS_OR_EQUAL) {
            expected.add_constraint(v - w <= 5);
          }
          else {
            expected.add_constraint(v - w >= 1);
          }
        }
        const Variable contributor = c.old_target ? v : w;
        const Linear_Expression expr
          = d*(c.coefficient*contributor + 2*z + 1);
        if (!check_variable_image(input, v, rel, expr, d, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001113
*/
bool
fractional_multivariate_update_derives_corner_extrema() {
  const Variable v(0), x(1), y(2);
  const std::array<int, 2> signs = {{1, -1}};
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  for (const int sign : signs) {
    for (const Relation_Symbol rel : relations) {
      for (const int denominator_sign : signs) {
        TBD_Shape input(3);
        input.add_constraint(x >= 0);
        input.add_constraint(x <= 2);
        input.add_constraint(y >= 0);
        input.add_constraint(y <= 2);
        C_Polyhedron expected(3);
        expected.add_constraint(x >= 0);
        expected.add_constraint(x <= 2);
        expected.add_constraint(y >= 0);
        expected.add_constraint(y <= 2);
        // For f=(sign*x+3y+2)/2, extrema of f, f-x and f-y
        // occur at box corners.  All BD bounds are integral even
        // though the normalized coefficients include 1/2 and 3/2.
        if (rel == LESS_OR_EQUAL) {
          expected.add_constraint(v <= (sign > 0 ? 5 : 4));
          expected.add_constraint(v - x <= 4);
          expected.add_constraint(v - y <= (sign > 0 ? 3 : 2));
        }
        else {
          expected.add_constraint(v >= (sign > 0 ? 1 : 0));
          expected.add_constraint(x - v <= (sign > 0 ? 0 : 2));
          expected.add_constraint(y - v <= (sign > 0 ? -1 : 0));
        }
        const Linear_Expression expr
          = denominator_sign*(sign*x + 3*y + 2);
        if (!check_variable_image(input, v, rel, expr,
                                  2*denominator_sign, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001113
*/
bool
unbounded_cancellation_preserves_untouched_equality() {
  const Variable v(0), a(1), b(2);
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  const std::array<bool, 2> minimize = {{false, true}};
  for (const Relation_Symbol rel : relations) {
    for (const bool reduced : minimize) {
      TBD_Shape input(3);
      input.add_constraint(a - b == 0);
      input.add_constraint(v - a <= 7);
      if (reduced) {
        input.minimized_constraints();
      }
      C_Polyhedron envelope(3);
      envelope.add_constraint(a - b == 0);
      C_Polyhedron expected(envelope);
      if (rel == LESS_OR_EQUAL) {
        expected.add_constraint(v <= 3);
      }
      else {
        expected.add_constraint(v >= 3);
      }
      // a-b is exactly zero although each contributor is unbounded.
      // The general approximation need not discover this cancellation;
      // require soundness and preservation of the untouched equality.
      if (!check_variable_image(input, v, rel, a - b + 3, 1,
                                expected, &envelope)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001113
*/
bool
reflected_axis_update_uses_opposite_source_bound() {
  const Variable v(0), w(1), z(2);
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  const std::array<bool, 2> choices = {{false, true}};
  for (const Relation_Symbol rel : relations) {
    for (const bool needed_bound : choices) {
      for (const bool reduced : choices) {
        TBD_Shape input(3);
        input.add_constraint(w - z == 2);
        const bool lower_bound = (rel == LESS_OR_EQUAL) == needed_bound;
        if (lower_bound) {
          input.add_constraint(w >= 0);
        }
        else {
          input.add_constraint(w <= 2);
        }
        C_Polyhedron expected(3);
        expected.add_constraint(w - z == 2);
        expected.add_constraint(lower_bound ? w >= 0 : w <= 2);
        if (needed_bound) {
          // Reflection needs the opposite bound on w.  With only that
          // bound, all finite target differences follow by closure.
          expected.add_constraint(rel == LESS_OR_EQUAL ? v <= 1 : v >= -1);
        }
        if (reduced) {
          input.minimized_constraints();
        }
        if (!check_variable_image(input, v, rel, 2*w - 2, -2, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001113
*/
bool
self_offset_update_retains_untouched_difference_chain() {
  const Variable v(0), w(1), z(2);
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  const std::array<bool, 2> minimize = {{false, true}};
  for (const Relation_Symbol rel : relations) {
    for (const bool reduced : minimize) {
      TBD_Shape input(3);
      input.add_constraint(v - w == 2);
      input.add_constraint(w - z == 3);
      input.add_constraint(z >= 0);
      input.add_constraint(z <= 2);
      if (reduced) {
        input.minimized_constraints();
      }
      C_Polyhedron expected(3);
      expected.add_constraint(w - z == 3);
      expected.add_constraint(z >= 0);
      expected.add_constraint(z <= 2);
      // The old target is w+2, so v' rel old(v)-1 is exactly
      // v' rel w+1.  Closure must retain the consequences through z.
      expected.add_constraint(rel == LESS_OR_EQUAL
                              ? v - w <= 1 : v - w >= 1);
      if (!check_variable_image(input, v, rel, -2*v + 2, -2, expected)) {
        return false;
      }
    }
  }
  return true;
}


// These images overwrite only the target. Literal bounds are derived from
// the independent donor intervals; the polyhedral control checks soundness.
/*! @verifies PPL-SPEC-001113 */
bool
check_donor_image(const Constraint_System& input,
                  const Variable target, const Relation_Symbol relation,
                  const Linear_Expression& expression, const int denominator,
                  const Constraint_System& literal,
                  TBD_Shape* completed = nullptr) {
  TBD_Shape actual(input);
  const TBD_Shape original(actual);
  const TBD_Shape expected(literal);
  C_Polyhedron concrete(input);
  concrete.unconstrain(target);
  const Linear_Expression left = denominator*target;
  if (relation == EQUAL) {
    concrete.add_constraint(left == expression);
  }
  else if ((relation == LESS_OR_EQUAL) == (denominator > 0)) {
    concrete.add_constraint(left <= expression);
  }
  else {
    concrete.add_constraint(left >= expression);
  }
  actual.generalized_affine_image(target, relation, expression, denominator);
  const bool shape_ok = actual == expected && actual.OK();
  const bool original_ok = original == TBD_Shape(input) && original.OK();
  const C_Polyhedron represented(actual.constraints());
  const bool sound = represented.contains(concrete);
  nout << "donor image: relation=" << relation
       << ", denominator=" << denominator
       << ", shape_ok=" << shape_ok << ", sound=" << sound
       << ", original_ok=" << original_ok << endl;
  print_constraints(actual, "Actual donor image");
  print_constraints(expected, "Literal donor image");
  if (completed != nullptr) {
    *completed = actual;
  }
  return shape_ok && sound && original_ok;
}

// A free donor leaves only the bounded residual A-C in [-3,7].
/*!
  @verifies PPL-SPEC-001113
*/
bool
free_positive_donor() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  for (const Relation_Symbol relation : relations) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B >= -2);
    input.insert(B <= 3);
    input.insert(D == 5);
    Constraint_System literal;
    literal.insert(B >= -2);
    literal.insert(B <= 3);
    literal.insert(D == 5);
    if (relation != GREATER_OR_EQUAL) {
      literal.insert(A-C <= 7);
    }
    if (relation != LESS_OR_EQUAL) {
      literal.insert(A-C >= -3);
    }
    if (!check_donor_image(input, A, relation, C+2*B+1, 1, literal)) {
      return false;
    }
  }
  return true;
}

// Reflection leaves A+C in [-3,7], which only the octagonal domain retains.
/*!
  @verifies PPL-SPEC-001113
*/
bool
free_negative_donor() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  for (const Relation_Symbol relation : relations) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B >= -2);
    input.insert(B <= 3);
    input.insert(D == 5);
    Constraint_System literal;
    literal.insert(B >= -2);
    literal.insert(B <= 3);
    literal.insert(D == 5);
    // Every bounded-difference target form is unbounded; only donors remain.
    if (!check_donor_image(input, A, relation, -C+2*B+1, 1, literal)) {
      return false;
    }
  }
  return true;
}

// The later target has residual D-A=-2C+3 in [-1,5], for either denominator sign.
/*!
  @verifies PPL-SPEC-001113
*/
bool
reverse_scaled_donor() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  const int signs[] = {-1, 1};
  for (const Relation_Symbol relation : relations) {
    for (const int sign : signs) {
      Constraint_System input;
      input.insert(B == -1);
      input.insert(C >= -1);
      input.insert(C <= 2);
      input.insert(D == 3);
      Constraint_System literal;
      literal.insert(B == -1);
      literal.insert(C >= -1);
      literal.insert(C <= 2);
      if (relation != GREATER_OR_EQUAL) {
        literal.insert(D-A <= 5);
      }
      if (relation != LESS_OR_EQUAL) {
        literal.insert(D-A >= -1);
      }
      if (!check_donor_image(input, D, relation,
                            sign*(2*A-4*C+6), 2*sign, literal)) {
        return false;
      }
    }
  }
  return true;
}

// With C>=0, A-C is bounded and the lower A-B endpoint is -1.
/*!
  @verifies PPL-SPEC-001113
*/
bool
lower_ray_donor() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  for (const Relation_Symbol relation : relations) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B >= -2);
    input.insert(B <= 3);
    input.insert(C >= 0);
    input.insert(D == 5);
    Constraint_System literal;
    literal.insert(B >= -2);
    literal.insert(B <= 3);
    literal.insert(C >= 0);
    literal.insert(D == 5);
    if (relation != GREATER_OR_EQUAL) {
      literal.insert(A-C <= 7);
    }
    if (relation != LESS_OR_EQUAL) {
      literal.insert(A-C >= -3);
      literal.insert(A-B >= -1);
    }
    if (!check_donor_image(input, A, relation, C+2*B+1, 1, literal)) {
      return false;
    }
  }
  return true;
}

// With C<=4, the upper A-B endpoint is 8; no lower target bound is inferred.
/*!
  @verifies PPL-SPEC-001113
*/
bool
upper_ray_donor() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  for (const Relation_Symbol relation : relations) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B >= -2);
    input.insert(B <= 3);
    input.insert(C <= 4);
    input.insert(D == 5);
    Constraint_System literal;
    literal.insert(B >= -2);
    literal.insert(B <= 3);
    literal.insert(C <= 4);
    literal.insert(D == 5);
    if (relation != GREATER_OR_EQUAL) {
      literal.insert(A-C <= 7);
      literal.insert(A-B <= 8);
    }
    if (relation != LESS_OR_EQUAL) {
      literal.insert(A-C >= -3);
    }
    if (!check_donor_image(input, A, relation, C+2*B+1, 1, literal)) {
      return false;
    }
  }
  return true;
}

// Two independent free donors make every unary or binary target form unbounded.
/*!
  @verifies PPL-SPEC-001113
*/
bool
two_free_donors() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  for (const Relation_Symbol relation : relations) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B >= 0);
    input.insert(B <= 2);
    input.set_space_dimension(4);
    Constraint_System literal;
    literal.insert(B >= 0);
    literal.insert(B <= 2);
    literal.set_space_dimension(4);
    if (!check_donor_image(input, A, relation, 2*C-3*D+B+1, 1, literal)) {
      return false;
    }
  }
  return true;
}

// A=2C+B+1 still gives no finite A+/-C bound when C is free.
/*!
  @verifies PPL-SPEC-001113
*/
bool
nonunit_free_donor() {
  const Variable A(0), B(1), C(2), D(3);
  const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL};
  for (const Relation_Symbol relation : relations) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B >= 0);
    input.insert(B <= 2);
    input.insert(D == 5);
    Constraint_System literal;
    literal.insert(B >= 0);
    literal.insert(B <= 2);
    literal.insert(D == 5);
    if (!check_donor_image(input, A, relation, 2*C+B+1, 1, literal)) {
      return false;
    }
  }
  return true;
}

// A=C-1/2 is followed by C=A+1, overwriting the old C and its rounded relation.
/*!
  @verifies PPL-SPEC-001113
*/
bool
fractional_donor_history() {
  const Variable A(0), B(1), C(2), D(3);
  const int signs[] = {-1, 1};
  for (const int sign : signs) {
    Constraint_System input;
    input.insert(A == 3);
    input.insert(B == 1);
    input.insert(D == 5);
    Constraint_System literal;
    literal.insert(B == 1);
    literal.insert(D == 5);
    literal.insert(2*A-2*C == -1);
    TBD_Shape actual(4);
    if (!check_donor_image(input, A, EQUAL,
                          sign*(2*C+B-2), 2*sign, literal, &actual)) {
      return false;
    }
    Constraint_System final_literal;
    final_literal.insert(B == 1);
    final_literal.insert(D == 5);
    final_literal.insert(C-A == 1);
    if (!check_donor_image(actual.constraints(), C, EQUAL,
                          A+1, 1, final_literal)) {
      return false;
    }
  }
  return true;
}

// Give pre-state coordinates separate names. This reference never invokes
// either tested abstract-domain transfer or a Polyhedron affine transfer.
/*!
  @verifies PPL-SPEC-001113
*/
C_Polyhedron
self_donor_exact_image(const Constraint_System& input, const Variable target,
                       const Relation_Symbol relation,
                       const Linear_Expression& expression, int denominator) {
  const dimension_type dim = 6;
  C_Polyhedron reference(2*dim);
  for (const auto& constraint : std::as_const(input)) {
    Linear_Expression lifted(constraint.inhomogeneous_term());
    for (dimension_type j = 0; j != dim; ++j) {
      lifted += constraint.coefficient(Variable(j))*Variable(dim+j);
    }
    reference.add_constraint(constraint.is_equality()
                             ? lifted == 0 : lifted >= 0);
  }
  Linear_Expression old_value(expression.inhomogeneous_term());
  for (dimension_type j = 0; j != dim; ++j) {
    old_value += expression.coefficient(Variable(j))*Variable(dim+j);
    if (j != target.id()) {
      reference.add_constraint(Variable(j) == Variable(dim+j));
    }
  }
  const int magnitude = denominator > 0 ? denominator : -denominator;
  const Linear_Expression transfer = magnitude*target
    - (denominator > 0 ? old_value : -old_value);
  if (relation == EQUAL) reference.add_constraint(transfer == 0);
  else if (relation == LESS_OR_EQUAL) reference.add_constraint(transfer <= 0);
  else reference.add_constraint(transfer >= 0);
  reference.remove_higher_space_dimensions(dim);
  return reference;
}

/*! @verifies PPL-SPEC-001113 */
template <typename Shape>
bool
check_self_donor_image(const Constraint_System& input, const Variable target,
                       const Relation_Symbol relation,
                       const Linear_Expression& expression, int denominator,
                       const Constraint_System& literal,
                       const Constraint_System& frame,
                       const Shape* previous = nullptr,
                       Shape* completed = nullptr) {
  using namespace Parma_Polyhedra_Library::IO_Operators;
  const Shape source = previous == nullptr ? Shape(input) : *previous;
  const Shape saved_source(source);
  const Linear_Expression saved_expression(expression);
  Shape actual(source);
  const C_Polyhedron exact = self_donor_exact_image(input, target, relation,
                                                   expression, denominator);
  const C_Polyhedron expected(literal), unchanged(frame);
  const bool literal_ok = exact == expected && !exact.is_empty();
  actual.generalized_affine_image(target, relation, expression, denominator);
  const C_Polyhedron represented(actual.constraints());
  // For escaping/free self donors, exact == frame, so these two independent
  // containments force equality. For correlated/history cases only soundness
  // and the unchanged donor frame are mandatory; precision is diagnostic.
  const bool sound = represented.contains(exact);
  const bool frame_ok = unchanged.contains(represented);
  const bool preserved = source == saved_source
    && expression.is_equal_to(saved_expression)
    && expression.representation() == saved_expression.representation();
  const bool invariants = actual.space_dimension() == 6 && actual.OK()
    && source.space_dimension() == 6 && source.OK();
  nout << "self-donor image: target=" << target << " relation=" << relation
       << " denominator=" << denominator
       << " representation=" << expression.representation()
       << " literal=" << literal_ok << " sound=" << sound
       << " frame=" << frame_ok << " preserved=" << preserved
       << " invariants=" << invariants
       << " exact_retained=" << (represented == exact) << '\n';
  if (!literal_ok || !sound || !frame_ok || !preserved || !invariants) {
    print_constraints(actual, "Actual self-donor image");
    print_constraints(exact, "Independent exact self-donor image");
    print_constraints(unchanged, "Mandatory unchanged donor frame");
  }
  if (completed != nullptr) *completed = actual;
  return literal_ok && sound && frame_ok && preserved && invariants;
}

/*!
  @verifies PPL-SPEC-001113
*/
Constraint_System
self_donor_frame(bool bounded_donor) {
  const Variable B(1), D(2), C(3), F(5);
  Constraint_System result;
  result.insert(B-D == 1);
  if (bounded_donor) {
    result.insert(B >= -1);
    result.insert(B <= 1);
  }
  result.insert(C == 2);
  result.insert(F == -3);
  return result;
}

/*!
  @verifies PPL-SPEC-001113
*/
Constraint_System
self_donor_followup_frame() {
  const Variable D(2), C(3), F(5);
  Constraint_System result;
  // Old B in [-1,1] and B-D=1 gives D in [-2,0] after overwriting B.
  result.insert(D >= -2);
  result.insert(D <= 0);
  result.insert(C == 2);
  result.insert(F == -3);
  return result;
}

// Models 0/1 have a free old target, 2..5 have an escaping ray, 6 uses
// coefficient 3/2, 7 uses a correlated residual, and 8/9 chain a second image.
/*!
  @verifies PPL-SPEC-001113
*/
bool
self_donor_model(unsigned model) {
  const Variable B(1), C(3);
  for (Representation representation : {DENSE, SPARSE}) {
    for (dimension_type target_id : {dimension_type(0), dimension_type(4)}) {
      const Variable A(target_id);
      for (int sign : {-1, 1}) {
        for (int orientation : {-1, 1}) {
          Constraint_System frame = self_donor_frame(model != 7);
          Constraint_System input(frame);
          const int shift = model == 1 || model == 4 ? -3 : 2;
          const int self_coefficient = model == 1 || model == 4 || model == 5 ? -2 : 2;
          if (model == 2 || model == 4) input.insert(A >= -2);
          if (model == 3 || model == 5) input.insert(A <= 3);
          Linear_Expression normal = self_coefficient*A + orientation*B + shift;
          if (model == 6) normal = 3*A + 2*orientation*B + 1;
          if (model == 7) {
            input.insert(orientation*(A-B) >= 1);
            input.insert(orientation*(A-B) <= 2);
            normal = 2*orientation*(A-B) + C + shift;
          }
          // The fractional case's denominator is 2; the other models are
          // deliberately represented by equivalent signed scaled fractions.
          const Linear_Expression expression
            (sign*(model == 6 ? normal : 2*normal), dimension_type(6),
             representation);
          const int denominator = 2*sign;
          const Relation_Symbol relations[] = {LESS_OR_EQUAL,
                                               GREATER_OR_EQUAL, EQUAL};
          for (Relation_Symbol relation : relations) {
            if ((model == 2 || model == 5) && relation != LESS_OR_EQUAL)
              continue;
            if ((model == 3 || model == 4 || model >= 8)
                && relation != GREATER_OR_EQUAL) continue;
            if (model < 6 && relation == EQUAL) continue;
            Constraint_System literal(frame);
            if (model == 7) {
              // orientation*(old A-B) in[1,2] and C=2 gives [6,8].
              if (relation != GREATER_OR_EQUAL) literal.insert(A <= 6+shift);
              if (relation != LESS_OR_EQUAL) literal.insert(A >= 4+shift);
            }
            TBD_Shape after_first(6);
            if (!check_self_donor_image(input, A, relation, expression,
                                        denominator, literal, frame,
                                        static_cast<const TBD_Shape*>(nullptr),
                                        &after_first)) return false;
            if (model >= 8) {
              const auto final_frame = self_donor_followup_frame();
              Constraint_System final_literal(final_frame);
              const bool reflected = model == 9;
              final_literal.insert(reflected ? B+A >= 1 : B-A == 1);
              const Linear_Expression second(reflected ? -A+1 : A+1,
                                              dimension_type(6),
                                              representation);
              if (!check_self_donor_image(frame, B,
                    reflected ? GREATER_OR_EQUAL : EQUAL, second, 1,
                    final_literal, final_frame, &after_first)) return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001113
*/
bool self_free_positive_multiplier() { return self_donor_model(0); }
/*!
  @verifies PPL-SPEC-001113
*/
bool self_free_negative_multiplier() { return self_donor_model(1); }
/*!
  @verifies PPL-SPEC-001113
*/
bool self_lower_positive_escape() { return self_donor_model(2); }
/*!
  @verifies PPL-SPEC-001113
*/
bool self_upper_positive_escape() { return self_donor_model(3); }
/*!
  @verifies PPL-SPEC-001113
*/
bool self_lower_negative_escape() { return self_donor_model(4); }
/*!
  @verifies PPL-SPEC-001113
*/
bool self_upper_negative_escape() { return self_donor_model(5); }
/*!
  @verifies PPL-SPEC-001113
*/
bool self_fractional_signed_denominators() { return self_donor_model(6); }
/*!
  @verifies PPL-SPEC-001113
*/
bool self_correlated_unbounded_residual() { return self_donor_model(7); }
/*!
  @verifies PPL-SPEC-001113
*/
bool self_image_then_donor_copy() { return self_donor_model(8); }
/*!
  @verifies PPL-SPEC-001113
*/
bool self_image_then_reflected_donor_cut() { return self_donor_model(9); }

} // namespace

BEGIN_MAIN
  DO_TEST(lower_update_transfers_offset_difference);
  DO_TEST(equality_update_matches_affine_translation);
  DO_TEST(relational_update_preserves_empty_input);
  DO_TEST(self_lower_update_preserves_implied_difference_bound);
  DO_TEST(other_axis_lower_update_preserves_source_interval);
  DO_TEST(self_expression_lower_update_forgets_upper_bound);
  DO_TEST(constant_lower_update_forgets_old_target_relations);
  DO_TEST(negated_lhs_upper_update_imposes_lower_bound);
  DO_TEST(expression_upper_update_transfers_source_offset);
  DO_TEST(constant_upper_update_replaces_old_target_interval);
  DO_TEST(scaled_lhs_upper_update_uses_old_rhs_value);
  DO_TEST(constant_lhs_equality_filters_existing_coordinates);
  DO_TEST(multivariate_lhs_update_has_universe_difference_hull);
  DO_TEST(negative_lhs_equality_matches_affine_copy);
  DO_TEST(overlapping_multivariate_lower_update_forgets_old_equalities);
  DO_TEST(multivariate_upper_update_preserves_untouched_axis_bound);
  DO_TEST(multivariate_lower_update_preserves_untouched_axis_bound);
  DO_TEST(overlapping_negative_lhs_preserves_untouched_derived_bound);
  DO_TEST(negative_single_axis_lhs_preserves_other_equality_class);
  DO_TEST(false_constant_guard_makes_image_empty);
  DO_TEST(free_contributor_slope_controls_representable_difference_bounds);
  DO_TEST(fractional_multivariate_update_derives_corner_extrema);
  DO_TEST(unbounded_cancellation_preserves_untouched_equality);
  DO_TEST(reflected_axis_update_uses_opposite_source_bound);
  DO_TEST(self_offset_update_retains_untouched_difference_chain);
  DO_TEST(free_positive_donor);
  DO_TEST(free_negative_donor);
  DO_TEST(reverse_scaled_donor);
  DO_TEST(lower_ray_donor);
  DO_TEST(upper_ray_donor);
  DO_TEST(two_free_donors);
  DO_TEST(nonunit_free_donor);
  DO_TEST(fractional_donor_history);
  DO_TEST(self_free_positive_multiplier);
  DO_TEST(self_free_negative_multiplier);
  DO_TEST(self_lower_positive_escape);
  DO_TEST(self_upper_positive_escape);
  DO_TEST(self_lower_negative_escape);
  DO_TEST(self_upper_negative_escape);
  DO_TEST(self_fractional_signed_denominators);
  DO_TEST(self_correlated_unbounded_residual);
  DO_TEST(self_image_then_donor_copy);
  DO_TEST(self_image_then_reflected_donor_cut);
END_MAIN
