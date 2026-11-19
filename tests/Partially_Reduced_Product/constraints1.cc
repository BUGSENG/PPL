/* Test constraints().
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

using namespace Parma_Polyhedra_Library::IO_Operators;
#define REVERSED_TEST
#include "partially_reduced_product_test.hh"

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// constraints()
/*!
 * @verifies PPL-SPEC-001436
 * @verifies PPL-SPEC-001443
 */
bool
extract_constraints_shared_between_product_components() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_congruence((B + C %= 3) / 0);
  dp.refine_with_constraint(A > 9);
  dp.refine_with_constraint(A <= 11);

  NNC_Polyhedron ph(dp.space_dimension());
  ph.refine_with_constraints(dp.constraints());

  NNC_Polyhedron known_ph(dp.space_dimension());
  known_ph.refine_with_constraint(B + C == 3);
  known_ph.refine_with_constraint(A <= 11);
  known_ph.refine_with_constraint(A > 9);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok && dp.OK();
}

// minimized_constraints()
/*!
 * @verifies PPL-SPEC-001436
 * @verifies PPL-SPEC-001443
 */
bool
extract_minimized_constraints_after_product_reduction() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_congruence((B + C %= 3) / 0);
  dp.refine_with_constraint(A > 9);
  dp.refine_with_constraint(A <= 11);

  DOMAIN1x ph(dp.space_dimension());
  ph.refine_with_constraints(dp.minimized_constraints());

  DOMAIN1x known_ph(dp.space_dimension());
  known_ph.refine_with_constraint(B + C == 3);
  known_ph.refine_with_constraint(A > 9);
  known_ph.refine_with_constraint(A <= 11);

  bool ok = (ph == known_ph);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok && dp.OK();
}


/*!
  @verifies PPL-SPEC-001444
*/
Product literal_separated_product() {
  const Variable A(0), B(1), C(2);
  Product result(4);
  result.refine_with_constraint(A >= 0);
  result.refine_with_constraint(A <= 3);
  result.refine_with_constraint(B == A + 1);
  result.refine_with_congruence((C %= 1) / 2);
  return result;
}

/*!
  @verifies PPL-SPEC-001444
*/
bool product_constraint_queries_separate_interval_discrete_and_free_axes() {
  const Product input = literal_separated_product(), saved(input);
  return input.constrains(Variable(0)) && input.constrains(Variable(1))
    && input.constrains(Variable(2)) && !input.constrains(Variable(3))
    && input == saved && input.OK();
}
/*!
  @verifies PPL-SPEC-001444
*/
bool product_queries_follow_single_and_multi_axis_release() {
  Product input = literal_separated_product();
  input.unconstrain(Variable(2));
  if (input.constrains(Variable(2)) || !input.constrains(Variable(0))) return false;
  Variables_Set release; release.insert(Variable(0)); release.insert(Variable(1));
  input.unconstrain(release);
  for (dimension_type i = 0; i != 4; ++i)
    if (input.constrains(Variable(i))) return false;
  return input == Product(4, UNIVERSE) && input.OK();
}
/*!
  @verifies PPL-SPEC-001444
*/
bool product_queries_distinguish_constant_equalities_and_finite_lattices() {
  const Variable A(0), B(1), C(2);
  Product input(4);
  input.refine_with_constraint(A == 2);
  input.refine_with_constraint(B >= -2);
  input.refine_with_constraint(B <= 2);
  input.refine_with_congruence((B %= 0) / 2);
  if (!input.constrains(A) || !input.constrains(B)
      || input.constrains(C) || input.constrains(Variable(3))) return false;
  input.unconstrain(A);
  return !input.constrains(A) && input.constrains(B) && !input.constrains(C)
    && input.OK();
}
/*!
  @verifies PPL-SPEC-001444
*/
bool product_free_axis_queries_survive_reduction_copy_and_intersection() {
  const Variable A(0), C(2), D(3);
  const Product original = literal_separated_product();
  Product input(original);
  Product independent(4);
  independent.refine_with_constraint(D == -7);
  input.intersection_assign(independent);
  if (!input.constrains(D) || original.constrains(D)) return false;
  input.unconstrain(D);
  if (input != original || input.constrains(D) || !input.constrains(A)
      || !input.constrains(C)) return false;
  const Product empty(4, EMPTY);
  return empty.constrains(A) && empty.constrains(D)
    && input == original && input.OK() && original.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(extract_constraints_shared_between_product_components);
  DO_TEST(extract_minimized_constraints_after_product_reduction);
  DO_TEST(product_constraint_queries_separate_interval_discrete_and_free_axes);
  DO_TEST(product_queries_follow_single_and_multi_axis_release);
  DO_TEST(product_queries_distinguish_constant_equalities_and_finite_lattices);
  DO_TEST(product_free_axis_queries_survive_reduction_copy_and_intersection);
END_MAIN
