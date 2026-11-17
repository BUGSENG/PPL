/* Test Pointset_Powerset<PH>::collapse().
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

namespace {

// Powerset of polyhedra: collapse().
/*!
 * @verifies PPL-SPEC-001386
 */
bool
collapse_overlapping_polyhedral_intervals_to_hull() {
  Variable x(0);
  Pointset_Powerset<C_Polyhedron> c_ps(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  c_ps.add_disjunct(C_Polyhedron(cs));

  cs.clear();
  cs.insert(x >= 1);
  cs.insert(x <= 3);
  c_ps.add_disjunct(C_Polyhedron(cs));

  c_ps.collapse();

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x <= 3);
  Pointset_Powerset<C_Polyhedron> c_ps_expected(1, EMPTY);
  c_ps_expected.add_disjunct(C_Polyhedron(cs));

  bool ok = c_ps.definitely_entails(c_ps_expected);
  bool ok1 = c_ps_expected.definitely_entails(c_ps);
  bool ok2 = (c_ps.size() == 1);

  return ok && ok1 && ok2;
}

// Powerset of boxes: collapse().
/*!
 * @verifies PPL-SPEC-001386
 */
bool
collapse_overlapping_box_intervals_to_hull() {
  Variable x(0);
  Pointset_Powerset<TBox> pps_box(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  pps_box.add_disjunct(TBox(cs));

  cs.clear();
  cs.insert(x >= 1);
  cs.insert(x <= 3);
  pps_box.add_disjunct(TBox(cs));

  pps_box.collapse();

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x <= 3);
  Pointset_Powerset<TBox> pps_box_expected(1, EMPTY);
  pps_box_expected.add_disjunct(TBox(cs));

  bool ok = pps_box.definitely_entails(pps_box_expected);
  bool ok1 = pps_box_expected.definitely_entails(pps_box);
  bool ok2 = (pps_box.size() == 1);

  return ok && ok1 && ok2;
}


// Expose the protected bounded-collapse interface without changing its code.
#ifndef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  @verifies PPL-SPEC-001386
*/
template <class Base>
class Limited_Collapse : public Pointset_Powerset<Base> {
public:
  /*!
    @verifies PPL-SPEC-001386
  */
  Limited_Collapse() : Pointset_Powerset<Base>(1, EMPTY) {}
  /*!
    @verifies PPL-SPEC-001386
  */
  void limit(unsigned count) {
    Pointset_Powerset<Base>::collapse(count);
  }
};
#endif // PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS

/*! A hull of the suffix can newly subsume a preceding disjunct.
 * @verifies PPL-SPEC-001386
 */
template <class Base>
bool
suffix_collapse_removes_exactly_the_newly_redundant_prefix() {
  const Variable v(0);
  for (bool subsumed : {false, true}) {
    Limited_Collapse<Base> actual;
    const int prefix = subsumed ? 1 : -1;
    for (int coordinate : {prefix, 0, 2}) {
      Base singleton(1);
      singleton.add_constraint(v == coordinate);
      actual.add_disjunct(singleton);
    }
    actual.limit(2);
    Pointset_Powerset<Base> expected(1, EMPTY);
    Base suffix(1);
    suffix.add_constraint(v >= 0);
    suffix.add_constraint(v <= 2);
    expected.add_disjunct(suffix);
    if (!subsumed) {
      Base preceding(1);
      preceding.add_constraint(v == -1);
      expected.add_disjunct(preceding);
    }
    if (!actual.OK() || actual.size() != (subsumed ? 1U : 2U)
        || !actual.contains(expected) || !expected.contains(actual))
      return false;
    actual.limit(2);
    if (actual.size() != (subsumed ? 1U : 2U)
        || !actual.contains(expected) || !expected.contains(actual))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001386 */
bool
bounded_collapse_reduces_the_prefix_across_domains() {
  return suffix_collapse_removes_exactly_the_newly_redundant_prefix<C_Polyhedron>()
    && suffix_collapse_removes_exactly_the_newly_redundant_prefix<NNC_Polyhedron>()
    && suffix_collapse_removes_exactly_the_newly_redundant_prefix<Rational_Box>()
    && suffix_collapse_removes_exactly_the_newly_redundant_prefix<BD_Shape<mpq_class>>()
    && suffix_collapse_removes_exactly_the_newly_redundant_prefix<Octagonal_Shape<mpq_class>>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(collapse_overlapping_polyhedral_intervals_to_hull);
  DO_TEST(collapse_overlapping_box_intervals_to_hull);
  DO_TEST(bounded_collapse_reduces_the_prefix_across_domains);
END_MAIN
