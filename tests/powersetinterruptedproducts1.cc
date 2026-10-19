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

// Derive the interrupted result from the observed iteration order, rather
// than depending on a particular container ordering. The first disjunct is
// retained and the rest are replaced by their coordinatewise box hull. That
// hull can in turn absorb the first disjunct. All bounds come from literal
// integer coordinates, not from a second application of upper_bound_assign.
Cover
literal_reduction_result(const Cover& original,
                         const std::vector<int>& x,
                         const std::vector<int>& y) {
  const bool two_dimensions = !y.empty();
  std::vector<Rational_Box> points;
  for (std::vector<int>::size_type i = 0; i < x.size(); ++i)
    points.push_back(two_dimensions ? rectangle(x[i], x[i], y[i], y[i])
                                   : point(x[i]));
  const Rational_Box& first = original.begin()->pointset();
  int xmin = 0, xmax = 0, ymin = 0, ymax = 0;
  bool initialized = false;
  std::vector<int>::size_type first_index = 0;
  for (std::vector<int>::size_type i = 0; i < x.size(); ++i) {
    if (points[i] == first) {
      first_index = i;
      continue;
    }
    if (!initialized) {
      xmin = xmax = x[i];
      if (two_dimensions)
        ymin = ymax = y[i];
      initialized = true;
    }
    else {
      xmin = std::min(xmin, x[i]);
      xmax = std::max(xmax, x[i]);
      if (two_dimensions) {
        ymin = std::min(ymin, y[i]);
        ymax = std::max(ymax, y[i]);
      }
    }
  }
  Rational_Box hull(two_dimensions ? 2 : 1);
  hull.add_constraint(Variable(0) >= xmin);
  hull.add_constraint(Variable(0) <= xmax);
  if (two_dimensions) {
    hull.add_constraint(Variable(1) >= ymin);
    hull.add_constraint(Variable(1) <= ymax);
  }
  Cover expected(hull);
  const bool absorbed = xmin <= x[first_index] && x[first_index] <= xmax
    && (!two_dimensions
        || (ymin <= y[first_index] && y[first_index] <= ymax));
  if (!absorbed)
    expected.add_disjunct(first);
  return expected;
}

// Each initial point is incomparable with the others. Every ordering is
// tried: the middle point is absorbed by the suffix hull, whereas an
// extreme point survives as an independent disjunct.
bool
interrupted_reduction_discards_absorbed_prefixes_and_keeps_extreme_points() {
  Cancellation cancellation;
  Restore_Abandon restore;
  std::vector<int> values = {0, 5, 10};
  do {
    Cover x(1, EMPTY);
    for (int value : values)
      x.add_disjunct(point(value));
    const Cover original(x);
    const Cover expected = literal_reduction_result(original, values, {});
    abandon_expensive_computations = &cancellation;
    x.omega_reduce();
    abandon_expensive_computations = nullptr;
    if (x != expected || !x.geometrically_covers(original)
        || original.geometrically_covers(x) || !x.OK() || !original.OK())
      return false;
  } while (std::next_permutation(values.begin(), values.end()));
  return cancellation.throws == 0;
}

// Box upper bounds are coordinatewise hulls, rather than convex hulls.
// (0,4) is not on the segment from (-2,0) to (4,6), but it belongs to
// [-2,4] x [0,6] and is absorbed when the other two points form the suffix.
bool
interrupted_reduction_uses_the_box_hull_in_every_coordinate() {
  Cancellation cancellation;
  Restore_Abandon restore;
  std::vector<unsigned> order = {0, 1, 2};
  const std::vector<int> x = {-2, 0, 4};
  const std::vector<int> y = {0, 4, 6};
  do {
    Cover value(2, EMPTY);
    for (unsigned i : order)
      value.add_disjunct(rectangle(x[i], x[i], y[i], y[i]));
    const Cover original(value);
    const Cover expected = literal_reduction_result(original, x, y);
    abandon_expensive_computations = &cancellation;
    value.omega_reduce();
    abandon_expensive_computations = nullptr;
    if (value != expected || !value.geometrically_covers(original)
        || original.geometrically_covers(value)
        || !value.OK() || !original.OK())
      return false;
  } while (std::next_permutation(order.begin(), order.end()));
  return cancellation.throws == 0;
}

// A suffix can contain several maximal disjuncts. Its hull must include
// every one; cancellation must neither omit a coordinate extremum nor
// accidentally retain a previously absorbed prefix.
bool
interrupted_reduction_hulls_a_longer_suffix_without_losing_extrema() {
  Cancellation cancellation;
  Restore_Abandon restore;
  const std::vector<int> x = {0, -6, 9, 2, 4};
  const std::vector<int> y = {0, 2, 3, -8, 12};
  Cover value(2, EMPTY);
  for (std::vector<int>::size_type i = 0; i < x.size(); ++i)
    value.add_disjunct(rectangle(x[i], x[i], y[i], y[i]));
  const Cover original(value);
  const Cover expected = literal_reduction_result(original, x, y);
  abandon_expensive_computations = &cancellation;
  value.omega_reduce();
  abandon_expensive_computations = nullptr;
  return cancellation.throws == 0 && value == expected
    && value.geometrically_covers(original)
    && !original.geometrically_covers(value) && value.OK() && original.OK();
}

// Containment can finish the reduction before a remainder needs coarsening.
// Empty disjuncts must be removed before the cancellation checkpoint.
bool
interrupted_reduction_keeps_exact_containment_and_empty_results() {
  Cancellation cancellation;
  Restore_Abandon restore;
  Cover nested(2, EMPTY);
  nested.add_disjunct(Rational_Box(2, EMPTY));
  nested.add_disjunct(rectangle(0, 0, 0, 0));
  nested.add_disjunct(rectangle(-2, 4, -3, 6));
  nested.add_disjunct(rectangle(-1, 2, 0, 5));
  const Cover expected(rectangle(-2, 4, -3, 6));
  Cover empty(2, EMPTY);
  empty.add_disjunct(Rational_Box(2, EMPTY));
  abandon_expensive_computations = &cancellation;
  nested.omega_reduce();
  empty.omega_reduce();
  abandon_expensive_computations = nullptr;
  return cancellation.throws == 0 && nested == expected && nested.size() == 1
    && empty.is_empty() && empty.space_dimension() == 2
    && nested.OK() && empty.OK();
}

// The reduced flag makes the second reduction stable even while another
// request is pending, and a copied input keeps its own exact disjunction.
bool
interrupted_reduction_is_stable_without_modifying_an_independent_copy() {
  Cancellation cancellation;
  Restore_Abandon restore;
  const std::vector<int> values = {5, 0, 10};
  Cover x(1, EMPTY);
  for (int value : values)
    x.add_disjunct(point(value));
  const Cover saved(x);
  const Cover expected = literal_reduction_result(saved, values, {});
  abandon_expensive_computations = &cancellation;
  x.omega_reduce();
  abandon_expensive_computations = nullptr;
  const memory_size_type bytes = x.total_memory_in_bytes();
  abandon_expensive_computations = &cancellation;
  x.omega_reduce();
  abandon_expensive_computations = nullptr;
  Cover expected_saved(1, EMPTY);
  for (int value : values)
    expected_saved.add_disjunct(point(value));
  return cancellation.throws == 0 && x == expected
    && x.total_memory_in_bytes() == bytes && saved == expected_saved
    && saved.size() == 3 && !saved.geometrically_covers(x)
    && x.geometrically_covers(saved) && x.OK() && saved.OK();
}

// With at most one nonempty disjunct, the exact answer needs no suffix hull.
bool
interrupted_reduction_preserves_zero_dimensional_and_single_disjuncts() {
  Cancellation cancellation;
  Restore_Abandon restore;
  Cover zero(0, EMPTY);
  zero.add_disjunct(Rational_Box(0, EMPTY));
  zero.add_disjunct(Rational_Box(0));
  Cover single(rectangle(-3, 7, 2, 8));
  const Cover expected_single(single);
  abandon_expensive_computations = &cancellation;
  zero.omega_reduce();
  single.omega_reduce();
  abandon_expensive_computations = nullptr;
  return cancellation.throws == 0 && zero.space_dimension() == 0
    && zero.size() == 1 && zero.is_universe()
    && single == expected_single && single.size() == 1
    && zero.OK() && single.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(interrupted_cartesian_product_keeps_completed_fibres_and_bounds_remainder);
  DO_TEST(interrupted_self_product_uses_the_original_donor_before_replacing_it);
  DO_TEST(pending_cancellation_preserves_exact_single_fibres_and_empty_products);
  DO_TEST(interrupted_reduction_discards_absorbed_prefixes_and_keeps_extreme_points);
  DO_TEST(interrupted_reduction_uses_the_box_hull_in_every_coordinate);
  DO_TEST(interrupted_reduction_hulls_a_longer_suffix_without_losing_extrema);
  DO_TEST(interrupted_reduction_keeps_exact_containment_and_empty_results);
  DO_TEST(interrupted_reduction_is_stable_without_modifying_an_independent_copy);
  DO_TEST(interrupted_reduction_preserves_zero_dimensional_and_single_disjuncts);
END_MAIN
