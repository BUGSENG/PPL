/* Test Product<>::is_discrete().
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

using namespace Parma_Polyhedra_Library::IO_Operators;
#include "partially_reduced_product_test.hh"

typedef NNC_Polyhedron DOMAIN1;
typedef Grid DOMAIN2;
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// is_discrete(), due to grid.
bool
discrete_grid_component_makes_reduced_product_discrete() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp(3);
  prp.refine_with_constraint(A == 1);
  prp.refine_with_constraint(B == 2);
  prp.refine_with_constraint(C <= 3);
  prp.refine_with_congruence((C %= 0) / 3);

  bool ok = prp.is_discrete();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// is_discrete(), due to polyhedron.
bool
singleton_polyhedron_component_makes_reduced_product_discrete() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
  prp.refine_with_constraint(A <= 3);
  prp.refine_with_constraint(A >= 3);
  prp.refine_with_constraint(B == 0);

  bool ok = prp.is_discrete();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// is_discrete() is false, as the components are not discrete
// although the intersection is discrete..
bool
componentwise_discreteness_can_miss_discrete_intersection() {
  Variable A(0);
  Variable B(1);

  Product prp(3);
  prp.refine_with_congruence((A - B %= 0) / 0);
  prp.refine_with_constraint(B >= 0);
  prp.refine_with_constraint(B <= 0);

  bool ok = !prp.is_discrete();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(discrete_grid_component_makes_reduced_product_discrete);
  DO_TEST(singleton_polyhedron_component_makes_reduced_product_discrete);
  DO_TEST(componentwise_discreteness_can_miss_discrete_intersection);
END_MAIN
