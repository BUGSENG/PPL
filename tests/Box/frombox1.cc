/* Test Box<Interval>::Box(const Box<Other_Interval>&).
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
  \brief Check copied boxes preserve dimensions and empty/universe meaning.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000953
*/
bool
copy_zero_dimensional_empty_box() {
  TBox src(0, EMPTY);
  TBox dst(src);

  bool ok = (dst == src);

  print_constraints(src, "*** src ***");
  print_constraints(dst, "*** dst ***");

  return ok;
}

/*!
  \brief Check copied boxes preserve dimensions and empty/universe meaning.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000953
*/
bool
copy_zero_dimensional_universe() {
  TBox src(0, UNIVERSE);
  TBox dst(src);

  bool ok = (dst == src);

  print_constraints(src, "*** src ***");
  print_constraints(dst, "*** dst ***");

  return ok;
}

/*!
  \brief Check copied boxes preserve dimensions and empty/universe meaning.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000953
*/
bool
copy_high_dimensional_empty_box() {
  TBox src(24, EMPTY);
  TBox dst(src);

  bool ok = (dst == src);

  print_constraints(src, "*** src ***");
  print_constraints(dst, "*** dst ***");

  return ok;
}

/*!
  \brief Check copied boxes preserve dimensions and empty/universe meaning.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000953
*/
bool
copy_high_dimensional_universe() {
  TBox src(24, UNIVERSE);
  TBox dst(src);

  bool ok = (dst == src);

  print_constraints(src, "*** src ***");
  print_constraints(dst, "*** dst ***");

  return ok;
}

/*!
  \brief Check upward box profile conversion against exact rational inputs.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000954
*/
bool
convert_rational_pi_iteration_singletons() {
  const int DIM = 10;
  typedef Checked_Number<mpq_class, Checked_Number_Transparent_Policy<mpq_class> > Q;
  Rational_Box src(DIM, UNIVERSE);
  Q k;
  Q a;
  k = 2;
  sqrt_assign(a, k);
  Q y = a;
  k = 1;
  y -= k;
  // Now y ~= sqrt(2) - 1.
  k = -4;
  a *= k;
  k = 6;
  a += k;
  // Now a ~= 6 - 4*sqrt(2).
  Q s;
  Q m;
  Q d;
  for (int n = 0; n < DIM; ++n) {
    s = y;
    s *= s;
    s *= s;
    neg_assign(s, s);
    // Now s ~= -y^4.
    k = 1;
    s += k;
    sqrt_assign(s, s);
    sqrt_assign(s, s);
    // Now s ~= sqrt(sqrt(1-y^4)).
    m = k;
    m -= s;
    // Now m ~= 1 - sqrt(sqrt(1-y^4)).
    d = k;
    d += s;
    // Now d ~= 1 + sqrt(sqrt(1-y^4)).
    y = m/d;
    // Now y ~= (1 - sqrt(sqrt(1-y^4)))/(1 + sqrt(sqrt(1-y^4))).
    s = y;
    s += k;
    s *= s;
    s *= s;
    // Now s ~= (1 + y)^4.
    a *= s;
    s = y;
    s *= s;
    s += y;
    s += k;
    s *= y;
    // Now s ~= y*(1 + y + y^2).
    k = 1ULL << (2*n+3);
    s *= k;
    a -= s;
    m = 1;
    m /= a;
    // Store the rational endpoint directly. The conversion under test
    // does not require the global coefficient type to represent it.
    const mpq_class& value = raw_value(m);
    Rational_Interval singleton(EMPTY);
    singleton.build(i_constraint(GREATER_OR_EQUAL, value, true),
                    i_constraint(LESS_OR_EQUAL, value, true));
    src.set_interval(Variable(n), singleton);
  }

  TBox dst(src);

  bool ok = check_result(dst, src, "2.39e-6", "5.51e-7", "1.51e-7");

  print_constraints(src, "*** src ***");
  print_constraints(dst, "*** dst ***");

  return ok;
}


/*!
  \brief Different interval policies must rebuild status, including an empty
    component whose emptiness has not yet been queried on the source box.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000954
*/
bool
cross_policy_conversion_rebuilds_empty_and_open_status() {
  const Variable A(0);
  Rational_Box lazy_empty(1);
  lazy_empty.set_interval(A, Rational_Interval(EMPTY));
  TBox converted_lazy(lazy_empty);
  Rational_Box marked_empty(1, EMPTY);
  TBox converted_marked(marked_empty);
  if (!converted_lazy.OK() || !converted_lazy.is_empty()
      || !converted_marked.OK() || !converted_marked.is_empty()) {
    return false;
  }
  Rational_Box open(1);
  open.add_constraint(A > 0);
  open.add_constraint(A < 1);
  TBox converted_open(open);
  if (!converted_open.OK() || converted_open.is_empty()
      || !Rational_Box(converted_open).contains(open)) {
    return false;
  }
  for (Degenerate_Element kind : {UNIVERSE, EMPTY}) {
    Rational_Box zero(0, kind);
    TBox converted_zero(zero);
    if (!converted_zero.OK() || converted_zero.space_dimension() != 0
        || converted_zero.is_empty() != (kind == EMPTY)) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(copy_zero_dimensional_empty_box);
  DO_TEST(copy_zero_dimensional_universe);
  DO_TEST(copy_high_dimensional_empty_box);
  DO_TEST(copy_high_dimensional_universe);
  DO_TEST(convert_rational_pi_iteration_singletons);
  DO_TEST(cross_policy_conversion_rebuilds_empty_and_open_status);
END_MAIN
