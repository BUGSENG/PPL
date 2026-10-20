/* Test BD_Shape::BD_Shape(const Octagonal_Shape&).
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

namespace {

bool
octagonal_sum_bounds_imply_unary_difference_hull() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B <= 7);
  cs.insert(A - B <= 18);
  TOctagonal_Shape os(cs);
  os.add_constraint(A + B <= 5);
  os.add_constraint(A + B >= -10);

  TBD_Shape bds(os);

  BD_Shape<mpq_class> known_result(cs);
  known_result.add_constraint(2*A <= 23);
  known_result.add_constraint(B >= -14);
  known_result.add_constraint(B <= 5);

  bool ok = (check_result(bds, known_result));

  print_constraints(bds, "*** bds ***");

  return ok;
}

bool
inconsistent_octagonal_sum_bounds_give_empty_shape() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B <= 5);
  cs.insert(A + B >= 10);
  TOctagonal_Shape os(cs);

  TBD_Shape bds(os);

  BD_Shape<mpq_class> known_result(os.space_dimension(), EMPTY);

  bool ok = (check_result(bds, known_result));

  print_constraints(bds, "*** bds ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(octagonal_sum_bounds_imply_unary_difference_hull);
  DO_TEST(inconsistent_octagonal_sum_bounds_give_empty_shape);
END_MAIN
