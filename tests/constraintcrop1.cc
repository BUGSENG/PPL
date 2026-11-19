/* Test canonical constraints after removing coordinates.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"

namespace {

/*!
  \brief Check constraint cropping restores normalized exact predicates.
  \param label Diagnostic label identifying the selected control.
  \param actual Observed value to compare with the independent expectation.
  \param removed Coordinates or rows selected for removal.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000106
*/
bool
cropped_constraint_check(const char* label, Constraint actual,
                         const Variables_Set& removed,
                         const Constraint& expected) {
  const Constraint saved(actual);
  const bool before = actual.OK();
  const bool returned = actual.remove_space_dimensions(removed);
  const bool after = actual.OK();
  const bool equivalent = actual == expected;
  nout << label << ": before=" << before << ", returned=" << returned
       << ", invariant_after=" << after
       << ", literal_equivalent=" << equivalent
       << ", dimension=" << actual.space_dimension() << "\n";
  actual.ascii_dump(nout);
  return before && returned && after && equivalent && saved.OK();
}

/*!
  \brief Check constraint cropping restores normalized exact predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000106
*/
bool
crop_to_constant_keeps_constraint_invariant() {
  const Variable x(0), y(1);
  bool ok = true;
  Variables_Set both(x);
  both.insert(y);
  for (Representation representation : {DENSE, SPARSE}) {
    ok =
      cropped_constraint_check(
        "equality 0=5", Constraint(2 * x + 3 * y == 5, representation), both,
        Constraint(Linear_Expression::zero() == 5, representation)) &&
      ok;
    ok =
      cropped_constraint_check(
        "nonstrict 0>=-5", Constraint(2 * x + 3 * y >= -5, representation),
        both, Constraint(Linear_Expression::zero() >= -5, representation)) &&
      ok;
    ok = cropped_constraint_check(
           "strict 0>0", Constraint(2 * x + 3 * y > 0, representation), both,
           Constraint(Linear_Expression::zero() > 0, representation)) &&
         ok;
    ok =
      cropped_constraint_check(
        "strict 0>-1", Constraint(2 * x + 3 * y > -1, representation), both,
        Constraint(Linear_Expression::zero() > -1, representation)) &&
      ok;
  }
  return ok;
}

/*!
  \brief Check constraint cropping restores normalized exact predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000106
*/
bool
crop_equality_restores_first_coefficient_sign() {
  const Variable x(0), y(1);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    ok = cropped_constraint_check(
           "equality -x=0", Constraint(x - y == 0, representation),
           Variables_Set(x), Constraint(x == 0, representation)) &&
         ok;
  }
  return ok;
}

/*!
  \brief Check constraint cropping restores normalized exact predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000106
*/
bool
nonempty_crop_restores_coefficient_gcd() {
  const Variable x(0), y(1);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    ok = cropped_constraint_check(
           "nonstrict 2*x>=4", Constraint(2 * x + 3 * y >= 4, representation),
           Variables_Set(y), Constraint(x >= 2, representation)) &&
         ok;
  }
  return ok;
}

/*!
  \brief Check constraint cropping restores normalized exact predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000106
*/
bool
noop_and_strict_crop_controls() {
  const Variable x(0), y(1);
  bool ok = true;
  for (Representation representation : {DENSE, SPARSE}) {
    ok =
      cropped_constraint_check(
        "empty removed set", Constraint(2 * x + 3 * y >= 4, representation),
        Variables_Set(), Constraint(2 * x + 3 * y >= 4, representation)) &&
      ok;
    ok = cropped_constraint_check(
           "remove zero coefficient",
           Constraint(2 * x + 0 * y >= 3, representation), Variables_Set(y),
           Constraint(2 * x >= 3, representation)) &&
         ok;
    ok = cropped_constraint_check("negative strict direction",
                                  Constraint(x - 2 * y > 0, representation),
                                  Variables_Set(x),
                                  Constraint(-x > 0, representation)) &&
         ok;
  }
  return ok;
}

} // namespace

BEGIN_MAIN
DO_TEST(crop_to_constant_keeps_constraint_invariant);
DO_TEST(crop_equality_restores_first_coefficient_sign);
DO_TEST(nonempty_crop_restores_coefficient_gcd);
DO_TEST(noop_and_strict_crop_controls);
END_MAIN
