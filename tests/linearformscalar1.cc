/* Test Linear_Form subtraction of scalar intervals.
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
namespace {
/*! @verifies PPL-SPEC-000931
    @verifies PPL-SPEC-000925 */
bool
scalar_subtraction_owns_result() {
  using Form = Linear_Form<rt_r_oc>;
  const Variable A(0);
  rt_r_oc constant(mpq_class(3));
  constant.join_assign(mpq_class(5));
  Form source(A);
  source += constant;
  rt_r_oc scalar(mpq_class(1));
  scalar.join_assign(mpq_class(2));
  const Form saved(source);
  const Form difference = source - scalar;
  const rt_r_oc &c = difference.inhomogeneous_term();
  return source == saved && difference.OK() &&
         difference.space_dimension() == 1 && c.lower() == 1 &&
         c.upper() == 4 && difference.coefficient(A).lower() == 1 &&
         difference.coefficient(A).upper() == 1;
}
/*! @verifies PPL-SPEC-000931 */
bool
borrowed_constant_survives_independent_result() {
  using Form = Linear_Form<rt_r_oc>;
  Form source(Variable(2));
  source += rt_r_oc(mpq_class(7));
  const Form difference = source - source.inhomogeneous_term();
  return difference.OK() && difference.inhomogeneous_term().lower() == 0 &&
         difference.inhomogeneous_term().upper() == 0 &&
         difference.coefficient(Variable(2)).lower() == 1 &&
         source.inhomogeneous_term().lower() == 7;
}
}
BEGIN_MAIN
  DO_TEST(scalar_subtraction_owns_result);
  DO_TEST(borrowed_constant_survives_independent_result);
END_MAIN
