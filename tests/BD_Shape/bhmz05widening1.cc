/* Test BD_Shape::BHMZ05_widening_assign().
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
#include <algorithm>

namespace {

// Bounded global coefficients use representable controls, with headroom for
// the exact-polyhedron oracle. Keep combined scales small in wider bounded
// builds too; GMP retains the native precision/overflow cases.
/*!
  @verifies PPL-SPEC-001122
*/
int
fixture_exponent(int exponent, int spare_bits = 5) {
  if (std::numeric_limits<Coefficient>::is_bounded)
    return std::min(exponent,
                    std::min(3, std::numeric_limits<Coefficient>::digits
                                - spare_bits));
  return exponent;
}

/*! @verifies PPL-SPEC-001122 Checks widening keeps stable difference bound. */
bool
widening_keeps_stable_difference_bound() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x <= 1);
  bds1.add_constraint(x - y <= 2);
  bds1.add_constraint(y - x <= 7);

  TBD_Shape bds2(2);
  bds2.add_constraint(x - y <= 2);
  bds2.add_constraint(-x <= 3);
  bds2.add_constraint(x <= 0);
  bds2.add_constraint(y - x <= 2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.BHMZ05_widening_assign(bds2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x - y <= 2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.BHMZ05_widening_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001122 Checks zero dimensional widening with empty history preserves universe. */
bool
zero_dimensional_widening_with_empty_history_preserves_universe() {
  TBD_Shape bds1;
  TBD_Shape bds2(0, EMPTY);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.BHMZ05_widening_assign(bds2);

  BD_Shape<mpq_class> known_result;

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** after bds1.BHMZ05_widening_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001122 Checks widening retains equal axes and stable lower bounds. */
bool
widening_retains_equal_axes_and_stable_lower_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds1(5);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(B >= 0);
  bds1.add_constraint(C >= 1);
  bds1.add_constraint(D >= 0);
  bds1.add_constraint(E >= 0);
  bds1.add_constraint(C - D <= 76);
  bds1.add_constraint(C - E <= 76);
  bds1.add_constraint(E - D == 0);

  TBD_Shape bds2(5);
  bds2.add_constraint(A >= 0);
  bds2.add_constraint(B >= 0);
  bds2.add_constraint(C >= 1);
  bds2.add_constraint(D >= 0);
  bds2.add_constraint(E >= 0);
  bds2.add_constraint(C - D <= 75);
  bds2.add_constraint(C - E <= 75);
  bds2.add_constraint(E - D == 0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.BHMZ05_widening_assign(bds2);

  BD_Shape<mpq_class> known_result(5);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 1);
  known_result.add_constraint(D >= 0);
  known_result.add_constraint(E - D == 0);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.BHMZ05_widening_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001122 Checks reduced history can drop redundantly implied difference bound. */
bool
reduced_history_can_drop_redundantly_implied_difference_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(A - B <= 1);

  TBD_Shape bds2(3);
  bds2.add_constraint(A - B <= 1);
  bds2.add_constraint(A - C <= 1);
  bds2.add_constraint(C - B <= 0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.BHMZ05_widening_assign(bds2);

  BD_Shape<mpq_class> known_result(3);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.BHMZ05_widening_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001122 Checks widening two hidden empty shapes stays empty. */
bool
widening_two_hidden_empty_shapes_stays_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(A - B <= 1);
  bds1.add_constraint(A - B >= 2);

  TBD_Shape bds2(3);
  bds2.add_constraint(A - B <= 1);
  bds2.add_constraint(A - B >= 2);
  bds2.add_constraint(A - C <= 1);
  bds2.add_constraint(C - B <= 0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.BHMZ05_widening_assign(bds2);

  BD_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.BHMZ05_widening_assign(bds2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001122
*/
TBD_Shape
make_growing_difference_strip(int i, Variable a, Variable b, Variable c) {
  TBD_Shape bds(3);
  if (i == 0) {
    bds.add_constraint(0 <= a-b);
    bds.add_constraint(     a-b <= 0);
    bds.add_constraint(-1 <= b-c);
    bds.add_constraint(      b-c <= 1);
  }
  else {
    bds.add_constraint(-i <= a-b);
    bds.add_constraint(      a-b <= i);
    bds.add_constraint(-1 <= b-c);
    bds.add_constraint(      b-c <= 1);
    bds.add_constraint(-i <= a-c);
    bds.add_constraint(      a-c <= i);
  }

  using namespace IO_Operators;
  nout << "*** n_" << i << " ***" << endl
       << bds << endl;

  // Force closure.
  (void) (bds == bds);
  return bds;
}

/*! @verifies PPL-SPEC-001122 Checks reclosed widening history converges on difference strip. */
bool
reclosed_widening_history_converges_on_difference_strip() {
  Variable a(0);
  Variable b(1);
  Variable c(2);
  unsigned i = 0;
  TBD_Shape m_i = make_growing_difference_strip(i, a, b, c);
  TBD_Shape m_i_next;
  while (i < 100) {

    using namespace IO_Operators;
    nout << "*** m_" << i << " ***" << endl
         << m_i << endl;

    m_i_next = make_growing_difference_strip(++i, a, b, c);
    m_i_next.upper_bound_assign(m_i);
    m_i_next.BHMZ05_widening_assign(m_i);
    // Force closure.
    (void) (m_i_next == m_i_next);
    if (m_i == m_i_next) {
      BD_Shape<mpq_class> known_result(3);
      known_result.add_constraint(-1 <= b-c);
      known_result.add_constraint(      b-c <= 1);

      bool ok = (BD_Shape<mpq_class>(m_i) == known_result);

      nout << "*** m_" << i << " (fixpoint) ***" << endl
           << m_i << endl;
      print_constraints(known_result, "*** known_result ***");

      return ok;
    }
    m_i = m_i_next;
  }

  return false;
}

/*! @verifies PPL-SPEC-001122 Checks empty previous shape preserves current shape. */
bool
empty_previous_shape_preserves_current_shape() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(A - B <= 1);

  TBD_Shape bds2(3);
  bds2.add_constraint(A - B <= 1);
  bds2.add_constraint(A - B >= 2);
  bds2.add_constraint(A - C <= 1);
  bds2.add_constraint(C - B <= 0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpq_class> known_result(bds1);

  bds1.BHMZ05_widening_assign(bds2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.BHMZ05_widening_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001122 Checks affine dimension increase preserves current geometry. */
bool
affine_dimension_increase_preserves_current_geometry() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs1;
  cs1.insert(x >= 0);
  cs1.insert(x <= 1);
  cs1.insert(y == 0);

  TBD_Shape bds1(cs1);

  Constraint_System cs2;
  cs2.insert(x <= 1);
  cs2.insert(y >= 0);
  cs2.insert(y - x <= 0);

  TBD_Shape bds2(cs2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpq_class> known_result(bds2);

  bds2.BHMZ05_widening_assign(bds1);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds2,
                    "*** bds2.BHMZ05_widening_assign(bds1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001122 Checks reject widening between different dimensions. */
bool
reject_widening_between_different_dimensions() {
  TBD_Shape bds1(5);
  TBD_Shape bds2(10);

  try {
    // This is an invalid use of the method
    // BD_Shape::BHMZ05_widening_assign(bds1): it is illegal to apply
    // the method to two polyhedra that are not dimensional
    // compatible.
    bds2.BHMZ05_widening_assign(bds1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}


/*! @verifies PPL-SPEC-001122 Checks large equality class survives unstable translation bound. */
bool
large_equality_class_survives_unstable_translation_bound() {
  typedef TBD_Shape::coefficient_type N;
  Coefficient large = 4, small = 1;
  if (!std::numeric_limits<N>::is_exact) {
    large = 1;
    mul_2exp_assign(large, large,
                    fixture_exponent(std::numeric_limits<N>::digits));
  }
  else if (std::numeric_limits<N>::is_bounded) {
    large = 1;
    mul_2exp_assign(large, large,
                    fixture_exponent(std::numeric_limits<N>::digits - 1));
    small = large;
  }
  const Variable A(0), B(1), C(2);
  for (int sign : {-1, 1}) {
    Constraint_System equalities;
    equalities.insert(A-C == sign*large);
    equalities.insert(C-B == sign*small);
    TBD_Shape previous(3), current(3);
    previous.add_constraints(equalities);
    current.add_constraints(equalities);
    previous.add_constraint(B <= 0);
    current.add_constraint(B <= 1);
    const C_Polyhedron before(current);
    C_Polyhedron expected(3);
    expected.add_constraints(equalities);
    current.BHMZ05_widening_assign(previous);
    const C_Polyhedron widened(current);
    // The only changing direction is the common translation of the
    // equality component. Drop its unstable upper bound, retain its hull.
    if (!current.OK() || !widened.contains(before) || widened != expected)
      return false;
    current.BHMZ05_widening_assign(current);
    if (!current.OK() || C_Polyhedron(current) != expected)
      return false;
  }
  return true;
}


/*! @verifies PPL-SPEC-001122 Checks tokens delay loss of translation upper bound. */
bool
tokens_delay_loss_of_translation_upper_bound() {
  const Variable A(0), B(1);
  TBD_Shape previous(2);
  previous.add_constraint(A - B == 1);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);
  TBD_Shape current(2);
  current.add_constraint(A - B == 1);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 3);
  const C_Polyhedron before(current), old(previous);

  unsigned tokens = 2;
  for (unsigned remaining : {1U, 0U}) {
    current.BHMZ05_widening_assign(previous, &tokens);
    if (tokens != remaining || !current.OK()
        || C_Polyhedron(current) != before)
      return false;
  }

  current.BHMZ05_widening_assign(previous, &tokens);
  C_Polyhedron expected(2);
  expected.add_constraint(A - B == 1);
  expected.add_constraint(A >= 0);
  const C_Polyhedron after(current);
  // The translation grows after token exhaustion. Its stable lower
  // bound and the correlated affine hull are retained.
  print_constraints(current, "*** exhausted BHMZ05 tokens ***");
  return tokens == 0 && current.OK() && after == expected
    && after.contains(before) && after.contains(old);
}

/*! @verifies PPL-SPEC-001122 Checks exact or dimension growing steps preserve tokens. */
bool
exact_or_dimension_growing_steps_preserve_tokens() {
  const Variable A(0), B(1);
  TBD_Shape previous(2);
  previous.add_constraint(A - B == 1);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 3);
  const C_Polyhedron old(previous);

  TBD_Shape unchanged(previous);
  unsigned tokens = 2;
  unchanged.BHMZ05_widening_assign(previous, &tokens);
  if (tokens != 2 || !unchanged.OK() || C_Polyhedron(unchanged) != old)
    return false;

  TBD_Shape line(2);
  line.add_constraint(A - B == 1);
  TBD_Shape strip(2);
  strip.add_constraint(A - B >= 0);
  strip.add_constraint(A - B <= 2);
  C_Polyhedron expected(2);
  expected.add_constraint(A - B >= 0);
  expected.add_constraint(A - B <= 2);
  strip.BHMZ05_widening_assign(line, &tokens);
  // An increase in affine dimension is already a widening step and
  // does not spend a token intended to delay a loss of precision.
  print_constraints(strip, "*** BHMZ05 affine dimension growth ***");
  return tokens == 2 && strip.OK() && C_Polyhedron(strip) == expected
    && expected.contains(C_Polyhedron(line));
}

} // namespace

BEGIN_MAIN
  DO_TEST(widening_keeps_stable_difference_bound);
  DO_TEST(zero_dimensional_widening_with_empty_history_preserves_universe);
  DO_TEST(widening_retains_equal_axes_and_stable_lower_bounds);
  DO_TEST(reduced_history_can_drop_redundantly_implied_difference_bound);
  DO_TEST(widening_two_hidden_empty_shapes_stays_empty);
  DO_TEST(reclosed_widening_history_converges_on_difference_strip);
  DO_TEST(empty_previous_shape_preserves_current_shape);
  DO_TEST(affine_dimension_increase_preserves_current_geometry);
  DO_TEST(reject_widening_between_different_dimensions);
  DO_TEST(large_equality_class_survives_unstable_translation_bound);
  DO_TEST(tokens_delay_loss_of_translation_upper_bound);
  DO_TEST(exact_or_dimension_growing_steps_preserve_tokens);
END_MAIN
