/* Test exact powerset operations with pending cancellation requests.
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
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001383
  @verifies PPL-SPEC-001423
*/
using Cover = Pointset_Powerset<Rational_Box>;

/*!
  @verifies PPL-SPEC-001383
  @verifies PPL-SPEC-001423
*/
struct Cancellation : Throwable {
  mutable unsigned throws = 0;

  /*! \brief
    Count the cancellation callback and throw this request object.

    @verifies PPL-SPEC-001383
    @verifies PPL-SPEC-001423
  */
  void
  throw_me() const override {
    ++throws;
    throw *this;
  }
};

/*!
  @verifies PPL-SPEC-001383
  @verifies PPL-SPEC-001423
*/
struct Pending_Request {
  const Throwable* saved;

  /*!
    @verifies PPL-SPEC-001383
    @verifies PPL-SPEC-001423
  */
  explicit Pending_Request(const Throwable* request = nullptr)
    : saved(abandon_expensive_computations) {
    abandon_expensive_computations = request;
  }

  /*! \brief
    Restore the pending abandonment request saved before the cancellation
    test.

    @verifies PPL-SPEC-001383
    @verifies PPL-SPEC-001423
  */
  ~Pending_Request() {
    abandon_expensive_computations = saved;
  }
};

/*!
  @verifies PPL-SPEC-001383
  @verifies PPL-SPEC-001423
*/
template <typename Operation>
bool
dispatched(Cancellation& request, Operation operation) {
  const unsigned before = request.throws;
  bool caught = false;
  {
    Pending_Request pending(&request);
    try {
      operation();
    } catch (const Cancellation&) {
      caught = true;
    }
  }
  // Restore the preceding request before callers inspect or resume a value.
  return caught && request.throws == before + 1;
}

/*!
  @verifies PPL-SPEC-001383
  @verifies PPL-SPEC-001423
*/
Rational_Box
point(int coordinate) {
  Rational_Box result(1);
  result.add_constraint(Variable(0) == coordinate);
  return result;
}

/*!
  @verifies PPL-SPEC-001383
  @verifies PPL-SPEC-001423
*/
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

/*!
  @verifies PPL-SPEC-001383
  @verifies PPL-SPEC-001423
*/
Cover
points(const std::vector<int>& values) {
  Cover result(1, EMPTY);
  for (int value : values) {
    result.add_disjunct(point(value));
  }
  result.omega_reduce();
  return result;
}

/*!
  @verifies PPL-SPEC-001423
*/
Cover
exact_product(const std::vector<int>& x, const std::vector<int>& y) {
  Cover result(2, EMPTY);
  for (int a : x) {
    for (int b : y) {
      result.add_disjunct(rectangle(a, a, b, b));
    }
  }
  return result;
}

// Inspect the literal singleton union without implicitly completing
// reduction.
/*!
  @verifies PPL-SPEC-001383
*/
bool
same_singletons(const Cover& value,
                const std::vector<Rational_Box>& expected) {
  if (value.size() != expected.size()) {
    return false;
  }
  std::vector<bool> seen(expected.size(), false);
  for (const auto& disjunct : value) {
    bool found = false;
    for (std::size_t i = 0; i != expected.size(); ++i) {
      if (!seen[i] && disjunct.pointset() == expected[i]) {
        seen[i] = true;
        found = true;
        break;
      }
    }
    if (!found) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001423 */
bool
cartesian_product_dispatches_cancellation_and_completes_exactly() {
  Pending_Request restore;
  Cancellation request;
  const std::vector<int> xs = {0, 4, 10}, ys = {2, 8};
  Cover x = points(xs);
  const Cover y = points(ys), saved_y(y);
  const Cover exact = exact_product(xs, ys);
  if (!dispatched(request,
                  [&] {
                    x.concatenate_assign(y);
                  }) ||
      !x.OK() || y != saved_y) {
    return false;
  }
  // Complete from the original operands; cancellation promises no result.
  x = points(xs);
  x.concatenate_assign(y);
  return x == exact && x.size() == 6 && y == saved_y && x.OK() && y.OK();
}

/*! @verifies PPL-SPEC-001423 */
bool
self_product_dispatches_cancellation_and_uses_the_original_donor() {
  Pending_Request restore;
  Cancellation request;
  const std::vector<int> values = {-5, 1, 9};
  Cover x = points(values);
  const Cover original(x), exact = exact_product(values, values);
  if (!dispatched(request,
                  [&] {
                    x.concatenate_assign(x);
                  }) ||
      !x.OK()) {
    return false;
  }
  x = original;
  x.concatenate_assign(x);
  return x == exact && x.size() == 9 && original == points(values) && x.OK();
}

/*! @verifies PPL-SPEC-001423 */
bool
pending_cancellation_preserves_exact_single_fibres_and_empty_products() {
  Pending_Request restore;
  Cancellation request;
  Cover single = points({3});
  const Cover y = points({-2, 5}), empty(1, EMPTY);
  Cover left_empty(empty), right_empty = points({0, 4, 10});
  const Cover expected = exact_product({3}, {-2, 5});
  {
    Pending_Request pending(&request);
    single.concatenate_assign(y);
    left_empty.concatenate_assign(y);
    right_empty.concatenate_assign(empty);
  }
  return request.throws == 0 && single == expected && single.size() == 2 &&
         left_empty.space_dimension() == 2 && left_empty.is_empty() &&
         right_empty.space_dimension() == 2 && right_empty.is_empty() &&
         single.OK() && left_empty.OK() && right_empty.OK();
}

/*! @verifies PPL-SPEC-001383 */
bool
interrupted_reduction_preserves_distinct_points_in_every_order() {
  Pending_Request restore;
  Cancellation request;
  std::vector<int> values = {0, 5, 10};
  do {
    Cover x(1, EMPTY);
    std::vector<Rational_Box> literal;
    for (int value : values) {
      literal.push_back(point(value));
      x.add_disjunct(literal.back());
    }
    const Cover original(x);
    if (!dispatched(request,
                    [&] {
                      x.omega_reduce();
                    }) ||
        !same_singletons(x, literal) || !x.OK()) {
      return false;
    }
    x.omega_reduce();
    if (x != original || !same_singletons(x, literal) || !x.OK()) {
      return false;
    }
  } while (std::next_permutation(values.begin(), values.end()));
  return request.throws == 6;
}

/*! @verifies PPL-SPEC-001383 */
bool
interrupted_reduction_preserves_coordinate_correlations() {
  Pending_Request restore;
  Cancellation request;
  std::vector<unsigned> order = {0, 1, 2};
  const std::vector<int> x = {-2, 0, 4}, y = {0, 4, 6};
  std::vector<Rational_Box> literal;
  for (unsigned i : order) {
    literal.push_back(rectangle(x[i], x[i], y[i], y[i]));
  }
  do {
    Cover value(2, EMPTY);
    for (unsigned i : order) {
      value.add_disjunct(literal[i]);
    }
    if (!dispatched(request,
                    [&] {
                      value.omega_reduce();
                    }) ||
        !same_singletons(value, literal) || !value.OK()) {
      return false;
    }
    value.omega_reduce();
    if (!same_singletons(value, literal) || !value.OK()) {
      return false;
    }
  } while (std::next_permutation(order.begin(), order.end()));
  return request.throws == 6;
}

/*! @verifies PPL-SPEC-001383 */
bool
interrupted_reduction_preserves_extrema_in_a_longer_union() {
  Pending_Request restore;
  Cancellation request;
  const std::vector<int> x = {0, -6, 9, 2, 4}, y = {0, 2, 3, -8, 12};
  Cover value(2, EMPTY);
  std::vector<Rational_Box> literal;
  for (std::size_t i = 0; i != x.size(); ++i) {
    literal.push_back(rectangle(x[i], x[i], y[i], y[i]));
    value.add_disjunct(literal.back());
  }
  if (!dispatched(request,
                  [&] {
                    value.omega_reduce();
                  }) ||
      !same_singletons(value, literal) || !value.OK()) {
    return false;
  }
  value.omega_reduce();
  return same_singletons(value, literal) && value.OK();
}

/*! @verifies PPL-SPEC-001383 */
bool
containment_reduction_can_be_interrupted_before_completion() {
  Pending_Request restore;
  Cancellation request;
  Cover nested(2, EMPTY);
  nested.add_disjunct(Rational_Box(2, EMPTY));
  nested.add_disjunct(rectangle(0, 0, 0, 0));
  nested.add_disjunct(rectangle(-2, 4, -3, 6));
  nested.add_disjunct(rectangle(-1, 2, 0, 5));
  const Cover expected(rectangle(-2, 4, -3, 6));
  if (!dispatched(request,
                  [&] {
                    nested.omega_reduce();
                  }) ||
      !nested.OK()) {
    return false;
  }
  nested.omega_reduce();
  Cover empty(2, EMPTY);
  empty.add_disjunct(Rational_Box(2, EMPTY));
  {
    Pending_Request pending(&request);
    empty.omega_reduce();
  }
  return request.throws == 1 && nested == expected && nested.size() == 1 &&
         empty.is_empty() && empty.space_dimension() == 2 && nested.OK() &&
         empty.OK();
}

/*! @verifies PPL-SPEC-001383 */
bool
completed_reduction_is_stable_and_leaves_independent_copies_unchanged() {
  Pending_Request restore;
  Cancellation request;
  Cover x(1, EMPTY);
  for (int value : {5, 0, 10}) {
    x.add_disjunct(point(value));
  }
  const Cover saved(x), expected = points({0, 5, 10});
  if (!dispatched(request,
                  [&] {
                    x.omega_reduce();
                  }) ||
      !x.OK()) {
    return false;
  }
  x.omega_reduce();
  const memory_size_type bytes = x.total_memory_in_bytes();
  {
    Pending_Request pending(&request);
    x.omega_reduce();
  }
  return request.throws == 1 && x == expected &&
         x.total_memory_in_bytes() == bytes && saved == expected &&
         saved.size() == 3 && x.OK() && saved.OK();
}

/*! @verifies PPL-SPEC-001383 */
bool
pending_cancellation_preserves_zero_dimensional_and_single_disjuncts() {
  Pending_Request restore;
  Cancellation request;
  Cover zero(0, EMPTY);
  zero.add_disjunct(Rational_Box(0, EMPTY));
  zero.add_disjunct(Rational_Box(0));
  Cover single(rectangle(-3, 7, 2, 8));
  const Cover expected_single(single);
  {
    Pending_Request pending(&request);
    zero.omega_reduce();
    single.omega_reduce();
  }
  return request.throws == 0 && zero.space_dimension() == 0 &&
         zero.size() == 1 && zero.is_universe() &&
         single == expected_single && single.size() == 1 && zero.OK() &&
         single.OK();
}
} // namespace

BEGIN_MAIN
DO_TEST(cartesian_product_dispatches_cancellation_and_completes_exactly);
DO_TEST(self_product_dispatches_cancellation_and_uses_the_original_donor);
DO_TEST(
  pending_cancellation_preserves_exact_single_fibres_and_empty_products);
DO_TEST(interrupted_reduction_preserves_distinct_points_in_every_order);
DO_TEST(interrupted_reduction_preserves_coordinate_correlations);
DO_TEST(interrupted_reduction_preserves_extrema_in_a_longer_union);
DO_TEST(containment_reduction_can_be_interrupted_before_completion);
DO_TEST(
  completed_reduction_is_stable_and_leaves_independent_copies_unchanged);
DO_TEST(pending_cancellation_preserves_zero_dimensional_and_single_disjuncts);
END_MAIN
