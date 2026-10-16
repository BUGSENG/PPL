/* Test bounded powerset concatenation with a pending cancellation request.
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
#include <algorithm>
#include <vector>

namespace {

using Cover = Pointset_Powerset<Rational_Box>;

struct Cancellation : public Throwable {
  mutable unsigned throws = 0;
  void throw_me() const override {
    ++throws;
    throw *this;
  }
};

struct Restore_Abandon {
  const Throwable* saved;
  Restore_Abandon() : saved(abandon_expensive_computations) {
    abandon_expensive_computations = nullptr;
  }
  ~Restore_Abandon() {
    abandon_expensive_computations = saved;
  }
};

Rational_Box
point(int coordinate) {
  Rational_Box result(1);
  result.add_constraint(Variable(0) == coordinate);
  return result;
}

Rational_Box
rectangle(int xmin, int xmax, int ymin, int ymax) {
  const Variable A(0), B(1);
  Rational_Box result(2);
  result.add_constraint(A >= xmin);
  result.add_constraint(A <= xmax);
  result.add_constraint(B >= ymin);
  result.add_constraint(B <= ymax);
  return result;
}

Cover
points(const std::vector<int>& values) {
  Cover result(1, EMPTY);
  for (int value : values)
    result.add_disjunct(point(value));
  result.omega_reduce();
  return result;
}

bool
observed_order(const Cover& owner, const std::vector<int>& literals,
               std::vector<int>& order) {
  for (Cover::const_iterator i = owner.begin(); i != owner.end(); ++i) {
    bool found = false;
    for (int value : literals) {
      if (i->pointset() == point(value)) {
        order.push_back(value);
        found = true;
        break;
      }
    }
    if (!found)
      return false;
  }
  std::vector<int> sorted(order);
  std::sort(sorted.begin(), sorted.end());
  std::vector<int> expected(literals);
  std::sort(expected.begin(), expected.end());
  return sorted == expected;
}

Cover
exact_product(const std::vector<int>& x, const std::vector<int>& y) {
  Cover result(2, EMPTY);
  for (int a : x)
    for (int b : y)
      result.add_disjunct(rectangle(a, a, b, b));
  return result;
}

Cover
interrupted_product(const std::vector<int>& ordered_x,
                    const std::vector<int>& y) {
  Cover expected(2, EMPTY);
  for (int b : y)
    expected.add_disjunct(rectangle(ordered_x.front(), ordered_x.front(), b, b));
  const auto remaining = std::minmax_element(ordered_x.begin() + 1,
                                            ordered_x.end());
  const auto donor = std::minmax_element(y.begin(), y.end());
  expected.add_disjunct(rectangle(*remaining.first, *remaining.second,
                                 *donor.first, *donor.second));
  return expected;
}

bool
interrupted_cartesian_product_keeps_completed_fibres_and_bounds_remainder() {
  Cancellation cancellation;
  Restore_Abandon restore;
  const std::vector<int> xs = {0, 4, 10};
  const std::vector<int> ys = {2, 8};
  Cover x = points(xs);
  const Cover y = points(ys);
  const Cover saved_y(y);
  std::vector<int> order;
  if (!observed_order(x, xs, order))
    return false;
  Cover normal(x);
  normal.concatenate_assign(y);
  const Cover exact = exact_product(xs, ys);
  if (normal != exact || normal.size() != 6)
    return false;
  // Exercise the public cancellation state deterministically. A pending
  // request may already be present at entry, just as after a signal delivery.
  // Boxes have bounded linear primitives, so this powerset operation can
  // finish coarsely without throwing from the quadratic product loop.
  abandon_expensive_computations = &cancellation;
  x.concatenate_assign(y);
  abandon_expensive_computations = nullptr;
  const Cover expected = interrupted_product(order, ys);
  return cancellation.throws == 0 && x == expected
    && x.geometrically_covers(exact) && !exact.geometrically_covers(x)
    && y == saved_y && x.OK() && y.OK();
}

bool
interrupted_self_product_uses_the_original_donor_before_replacing_it() {
  Cancellation cancellation;
  Restore_Abandon restore;
  const std::vector<int> values = {-5, 1, 9};
  Cover x = points(values);
  std::vector<int> order;
  if (!observed_order(x, values, order))
    return false;
  const Cover exact = exact_product(values, values);
  const Cover expected = interrupted_product(order, values);
  abandon_expensive_computations = &cancellation;
  x.concatenate_assign(x);
  abandon_expensive_computations = nullptr;
  return cancellation.throws == 0 && x == expected
    && x.geometrically_covers(exact) && !exact.geometrically_covers(x)
    && x.OK();
}

bool
pending_cancellation_preserves_exact_single_fibres_and_empty_products() {
  Cancellation cancellation;
  Restore_Abandon restore;
  const std::vector<int> xs = {3};
  const std::vector<int> ys = {-2, 5};
  Cover single = points(xs);
  const Cover y = points(ys);
  const Cover empty(1, EMPTY);
  Cover left_empty(empty);
  Cover right_empty = points({0, 4, 10});
  const Cover expected = exact_product(xs, ys);
  abandon_expensive_computations = &cancellation;
  single.concatenate_assign(y);
  left_empty.concatenate_assign(y);
  right_empty.concatenate_assign(empty);
  abandon_expensive_computations = nullptr;
  return cancellation.throws == 0 && single == expected && single.size() == 2
    && left_empty.space_dimension() == 2 && left_empty.is_empty()
    && right_empty.space_dimension() == 2 && right_empty.is_empty()
    && single.OK() && left_empty.OK() && right_empty.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(interrupted_cartesian_product_keeps_completed_fibres_and_bounds_remainder);
  DO_TEST(interrupted_self_product_uses_the_original_donor_before_replacing_it);
  DO_TEST(pending_cancellation_preserves_exact_single_fibres_and_empty_products);
END_MAIN
