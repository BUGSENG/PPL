/* Compound-domain mathematical value controls.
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
  @verifies PPL-SPEC-001383
  @verifies PPL-SPEC-001423
*/
struct Request : Throwable {
  /*! \brief
    Interrupt the test computation by throwing the integer sentinel 17.

    @verifies PPL-SPEC-001383
    @verifies PPL-SPEC-001423
  */
  void
  throw_me() const override {
    throw 17;
  }
};

/*!
  @verifies PPL-SPEC-001383
*/
struct D {
  unsigned bits;

  /*!
    @verifies PPL-SPEC-001383
  */
  explicit D(unsigned p) : bits(1U << p) {
  }

  /*!
    @verifies PPL-SPEC-001383
  */
  bool
  is_bottom() const {
    return bits == 0;
  }

  /*!
    @verifies PPL-SPEC-001383
  */
  bool
  definitely_entails(const D& y) const {
    return (bits & ~y.bits) == 0;
  }

  /*! \brief
    Provide the intentionally unconditional invariant of the mock domain.

    \return
    True; this mock does not validate a production-domain invariant.

    @verifies PPL-SPEC-001383
  */
  bool
  OK() const {
    return true;
  }

  /*! \brief
    Take the interval hull of the two mock bit-set domains.

    Union the endpoint bits, then fill every position between the first and
    last set bits. The union must contain at least one set bit.

    \param y
    Other bit-set domain to join.

    @verifies PPL-SPEC-001383
  */
  void
  upper_bound_assign(const D& y) {
    bits |= y.bits;
    unsigned first = 0, last = 7;
    while (!(bits & (1U << first))) {
      ++first;
    }
    while (!(bits & (1U << last))) {
      --last;
    }
    for (unsigned i = first; i <= last; ++i) {
      bits |= 1U << i;
    }
  }
};

/*!
  @verifies PPL-SPEC-001383
  @verifies PPL-SPEC-001423
*/
struct Pending_Request {
  const Throwable* previous;

  /*!
    @verifies PPL-SPEC-001383
    @verifies PPL-SPEC-001423
  */
  explicit Pending_Request(const Throwable* request)
    : previous(abandon_expensive_computations) {
    abandon_expensive_computations = request;
  }

  /*! \brief
    Restore the pending abandonment request saved before the cancellation
    test.

    @verifies PPL-SPEC-001383
    @verifies PPL-SPEC-001423
  */
  ~Pending_Request() {
    abandon_expensive_computations = previous;
  }
};

/*! Exact reduction dispatches cancellation instead of convexifying a suffix.
 * @verifies PPL-SPEC-001383
 */
bool
reduction_cancellation() {
  Powerset<D> p(D(0));
  p.add_disjunct(D(2));
  p.add_disjunct(D(4));
  Request request;
  Pending_Request pending(&request);
  try {
    p.omega_reduce();
  } catch (int value) {
    return value == 17;
  }
  return false;
}

/*! Concatenation dispatches cancellation before replacing a Cartesian product
 * by hulls.
 * @verifies PPL-SPEC-001423
 */
bool
concatenation_cancellation() {
  using Set = Pointset_Powerset<NNC_Polyhedron>;
  Variable x(0);
  NNC_Polyhedron p(1), q(1);
  p.add_constraint(x == 0);
  q.add_constraint(x == 2);
  Set a(p);
  a.add_disjunct(q);
  Set b(a);
  // Establish reduction before requesting cancellation so concatenation
  // itself is exercised.
  a.omega_reduce();
  b.omega_reduce();
  Request request;
  Pending_Request pending(&request);
  try {
    a.concatenate_assign(b);
  } catch (int value) {
    return value == 17;
  }
  return false;
}

} // namespace

BEGIN_MAIN
DO_TEST(reduction_cancellation);
DO_TEST(concatenation_cancellation);
END_MAIN
