/* Test Product<>::is_topologically_closed().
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

// is_topologically_closed() where the NNC Polyhedron is topologically
// open.
bool
componentwise_closedness_keeps_open_polyhedron_status() {
  Variable A(0);

  Product prp(3);
  prp.refine_with_constraint(A < 3);
  prp.refine_with_congruence((A %= 0) / 3);

  bool ok = !prp.is_topologically_closed();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// is_topologically_closed() where the Polyhedron is topologically
// closed.
bool
closed_polyhedron_component_gives_closed_product() {
  Variable A(0);

  Product prp(3);
  prp.refine_with_constraint(A <= 3);
  prp.refine_with_congruence((A %= 0) / 3);

  bool ok = prp.is_topologically_closed();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// is_topologically_closed() where the Polyhedron is topologically
// open and the intersection is closed.
bool
componentwise_closedness_can_miss_closed_intersection() {
  Variable A(0);

  Product prp(3);
  prp.refine_with_congruence((A %= 0) / 4);
  prp.refine_with_constraint(A < 3);

  bool ok = !prp.is_topologically_closed();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(componentwise_closedness_keeps_open_polyhedron_status);
  DO_TEST(closed_polyhedron_component_gives_closed_product);
  DO_TEST(componentwise_closedness_can_miss_closed_intersection);
END_MAIN
