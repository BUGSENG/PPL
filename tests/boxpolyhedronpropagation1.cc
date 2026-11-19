/* Bounded propagation in polynomial Polyhedron-to-Box conversion.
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
#include <vector>

namespace {

/*!
  \brief Box carriers for independent constraint-propagation comparisons.
  @verifies PPL-SPEC-001020
*/
struct Closed_Integer_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_open = false;
};
/*!
  @verifies PPL-SPEC-001049
*/
using Integer_Box = Box<Interval<int,
  Interval_Info_Bitset<unsigned, Closed_Integer_Policy>>>;
/*!
  \brief Box carriers for independent constraint-propagation comparisons.
  \tparam Boundary Scalar or control type selected for this verification
    family.
  @verifies PPL-SPEC-001020
*/
template <typename Boundary>
using Floating_Box =
  Box<Interval<Boundary, Floating_Real_Open_Interval_Info>>;

/*!
  @verifies PPL-SPEC-001049
*/
template <typename Target, typename Polyhedron_Type>
bool
chain(unsigned order, bool upper, bool strict, bool reverse_rows,
      Representation representation) {
  const dimension_type length = 28;
  const dimension_type dimension = length + 1;
  const auto id = [=](dimension_type i) {
    switch (order) {
    case 0: return i;
    case 1: return length - 1 - i;
    case 2: return (5*i) % length;
    default: return (9*i + 3) % length;
    }
  };
  std::vector<Constraint> rows;
  for (dimension_type i = 0; i < length; ++i) {
    const Variable x(id(i));
    rows.push_back(upper ? 3*x >= -1 : 3*x <= 1);
    if (i + 1 < length) {
      const Variable y(id(i + 1));
      rows.push_back(upper ? x <= y : x >= y);
    }
    else if (upper) {
      rows.push_back(strict ? 3*x < 1 : 3*x <= 1);
    }
    else {
      rows.push_back(strict ? 3*x > -1 : 3*x >= -1);
    }
  }
  Constraint_System constraints(representation);
  constraints.set_space_dimension(dimension);
  for (std::size_t i = 0; i < rows.size(); ++i) {
    constraints.insert(rows[reverse_rows ? rows.size() - 1 - i : i]);
  }
  const Polyhedron_Type source(constraints);
  // Convert before any query that could populate the generator cache.
  const Target actual(source, POLYNOMIAL_COMPLEXITY);

  // Every chain coordinate lies between -1/3 and 1/3. Constant tuples
  // approaching either endpoint satisfy every row, so these are the exact
  // coordinate extrema. A strict seed excludes that endpoint throughout
  // the chain. The final ambient coordinate is free.
  Rational_Interval factor(EMPTY);
  factor.build(i_constraint(strict && !upper ? GREATER_THAN : GREATER_OR_EQUAL,
                            mpq_class(-1, 3), true),
               i_constraint(strict && upper ? LESS_THAN : LESS_OR_EQUAL,
                            mpq_class(1, 3), true));
  Rational_Box exact(dimension);
  for (dimension_type i = 0; i < length; ++i) {
    exact.set_interval(Variable(i), factor);
  }
  const Target expected(exact);
  const Rational_Box observed(actual);
  const bool ok = actual.OK() && source.OK()
    && actual.space_dimension() == dimension
    && observed.contains(exact) && actual == expected;
  if (!ok) {
    nout << "chain: order=" << order << " upper=" << upper
         << " strict=" << strict << " reverse rows=" << reverse_rows
         << " representation=" << representation << std::endl;
    print_constraints(actual, "actual");
    print_constraints(expected, "expected");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001049
*/
template <typename Target>
bool
chains() {
  bool ok = true;
  for (unsigned order = 0; order != 4; ++order) {
    for (bool upper : {false, true}) {
      for (bool reverse_rows : {false, true}) {
        for (Representation representation : {DENSE, SPARSE}) {
          ok = chain<Target, C_Polyhedron>(order, upper, false,
                                           reverse_rows, representation) && ok;
          ok = chain<Target, NNC_Polyhedron>(order, upper, true,
                                             reverse_rows, representation) && ok;
        }
      }
    }
  }
  return ok;
}

/*! @verifies PPL-SPEC-001049 */
bool rational_chains() { return chains<Rational_Box>(); }
/*! @verifies PPL-SPEC-001049 */
bool
floating_chains() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = chains<Floating_Box<float>>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = chains<Floating_Box<double>>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = chains<Floating_Box<long double>>() && ok;
#endif
  return ok;
}
/*! @verifies PPL-SPEC-001049 */
bool integer_chains() { return chains<Integer_Box>(); }

/*! @verifies PPL-SPEC-001049 */
bool
contracting_cycle() {
  const Variable x(0), y(1);
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(y >= 0);
  cs.insert(y <= 1);
  cs.insert(2*x <= y);
  cs.insert(2*y <= x);
  const C_Polyhedron source(cs);
  const Rational_Box actual(source, POLYNOMIAL_COMPLEXITY);
  // The origin is the only feasible point. Propagation halves the upper
  // bounds in each pass, but exact rational arithmetic does not attain zero
  // in finitely many passes. Require termination, enclosure, and the useful
  // refinements already obtained with the previous conversion budget.
  Rational_Box origin(2);
  origin.add_constraint(x == 0);
  origin.add_constraint(y == 0);
  Rational_Interval small(EMPTY);
  small.build(i_constraint(GREATER_OR_EQUAL, mpq_class(0), true),
              i_constraint(LESS_OR_EQUAL, mpq_class(1, 1UL << 18), true));
  Rational_Box envelope(2);
  envelope.set_interval(x, small);
  envelope.set_interval(y, small);
  return actual.OK() && source.OK() && actual.contains(origin)
    && envelope.contains(actual);
}

} // namespace

BEGIN_MAIN
  DO_TEST(rational_chains);
  DO_TEST(floating_chains);
  DO_TEST(integer_chains);
  DO_TEST(contracting_cycle);
END_MAIN
