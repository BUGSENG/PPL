/* Powerset context simplification ownership and interrupted reduction.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include "boxallocationfixture.hh"

namespace {
/*!
  @verifies PPL-SPEC-001412
*/
const Variable A(0);
/*!
  @verifies PPL-SPEC-001412
*/
const Variable B(1);

/*!
  @verifies PPL-SPEC-001412
*/
template<class S>
S window(int lower, int upper) {
  S value(2);
  value.add_constraint(A >= lower);
  value.add_constraint(A <= upper);
  value.add_constraint(B >= lower);
  value.add_constraint(B <= upper);
  return value;
}

/*!
  @verifies PPL-SPEC-001412
*/
template<class S>
bool exercise() {
  using Cover = Pointset_Powerset<S>;
  Cover seed(window<S>(0, 2));
  seed.add_disjunct(window<S>(4, 5));
  Cover context(2, EMPTY);
  for (int i : {0, 1, 2}) {
    S piece(2);
    piece.add_constraint(A == i);
    piece.add_constraint(B >= 0);
    piece.add_constraint(B <= 2);
    context.add_disjunct(piece);
  }
  seed.omega_reduce();
  context.omega_reduce();
  const Pointset_Powerset<C_Polyhedron> expected_context(context);
  Pointset_Powerset<C_Polyhedron> expected_meet(context);
  const long unlimited = std::numeric_limits<long>::max();
  // Numerical scratch belongs to the library; prime it before observing
  // operation-owned allocations, as in the other allocation fixtures.
  {
    Cover value(seed), source(context);
    if (!value.simplify_using_context_assign(source)) {
      return false;
    }
  }
  long total = 0;
  bool saw_failure_after_enlargement = false;
  for (long position = -1;; ++position) {
    bool completed = false, result = false;
    {
      Cover value(seed), source(context);
      {
        Box_Allocation::Observe observe;
        Box_Allocation::fail_after = position < 0 ? unlimited : position;
        try {
          result = value.simplify_using_context_assign(source);
          if (position < 0) {
            total = unlimited - Box_Allocation::fail_after;
          }
          Box_Allocation::fail_after = -1;
          completed = true;
        }
        catch (const std::bad_alloc&) {
        }
        Box_Allocation::fail_after = -1;
      }
      if (!value.OK() || !source.OK() || source != context) {
        std::cerr << "invalid powerset context owner " << typeid(S).name()
                  << " position " << position << '\n';
        return false;
      }
      if (!completed && value.begin()->pointset().is_universe()) {
        saw_failure_after_enlargement = true;
      }
      if (completed) {
        Pointset_Powerset<C_Polyhedron> meet(value);
        meet.intersection_assign(expected_context);
        if (!result || !meet.geometrically_equals(expected_meet)
            || value.size() > seed.size()) {
          return false;
        }
      }
    }
    if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
      std::cerr << "orphan powerset context " << typeid(S).name()
                << " position " << position << " bytes "
                << Box_Allocation::live_bytes() << '\n';
      return false;
    }
    if (position >= 0 && completed) {
      std::cout << typeid(S).name() << " sites " << total
                << " partial enlargement " << saw_failure_after_enlargement
                << std::endl;
      return saw_failure_after_enlargement;
    }
    if (position >= total) {
      return false;
    }
  }
}

/*! @verifies PPL-SPEC-001412 Checks ownership and invalidated reduction
 * certificates after allocation failures, including a completed enlargement
 * that subsumes a later disjunct before the later disjunct is processed. */
bool interrupted_context_simplification() {
  return exercise<Rational_Box>() && exercise<BD_Shape<mpq_class>>()
    && exercise<Octagonal_Shape<mpq_class>>() && exercise<C_Polyhedron>()
    && exercise<NNC_Polyhedron>();
}

/*!
  @verifies PPL-SPEC-001412
*/
template <typename S>
bool original_reduced_cardinality() {
  using Cover = Pointset_Powerset<S>;
  const Variable axis(0);
  S weak(1), strong(1), context_piece(1);
  weak.add_constraint(axis >= 0);
  weak.add_constraint(axis <= 1);
  strong.add_constraint(axis >= 0);
  strong.add_constraint(axis <= 2);
  context_piece.add_constraint(axis >= 0);
  context_piece.add_constraint(2 * axis <= 3);
  const Cover context(context_piece);
  for (bool reverse : {false, true}) {
    Cover value(1, EMPTY);
    value.add_disjunct(reverse ? strong : weak);
    value.add_disjunct(reverse ? weak : strong);
    Cover reduced_original(value);
    reduced_original.omega_reduce();
    const auto bound = reduced_original.size();
    Cover expected(value);
    expected.intersection_assign(context);
    if (bound != 1 || !value.simplify_using_context_assign(context)) {
      return false;
    }
    // Inspect the raw size before any query that might reduce the result.
    if (value.size() > bound) {
      return false;
    }
    Cover actual(value);
    actual.intersection_assign(context);
    if (!actual.geometrically_equals(expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001412 */
bool context_simplification_bounds_original_reduced_cardinality() {
  return original_reduced_cardinality<Rational_Box>()
    && original_reduced_cardinality<C_Polyhedron>()
    && original_reduced_cardinality<NNC_Polyhedron>()
    && original_reduced_cardinality<BD_Shape<mpq_class>>()
    && original_reduced_cardinality<Octagonal_Shape<mpq_class>>();
}
} // namespace

BEGIN_MAIN
DO_TEST(interrupted_context_simplification);
DO_TEST(context_simplification_bounds_original_reduced_cardinality);
END_MAIN
