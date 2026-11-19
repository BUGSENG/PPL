/* Test Powerset<D>.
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

// Uses every public Powerset method.
/*!
 * @verifies PPL-SPEC-001379
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001387
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001393
 */
bool
generic_powerset_public_operations_and_collapse() {
  typedef Powerset<FCAIBVP> PSET;

  Variable A(0);

  PSET ps1;
  ps1.add_disjunct(FCAIBVP(A));

  PSET ps2 = ps1;

  if (ps2 != ps1 || !(ps2 == ps1))
    return false;

  using IO_Operators::operator<<;
  nout << "ps1:" << endl << ps1 << endl;

  FCAIBVP d(A);
  PSET ps3(d);

  if (!ps1.definitely_entails(ps3))
    return false;

  if (ps3.is_top())
    return false;

  if (ps1.is_bottom())
    return false;

  nout << "Total memory: " << ps3.total_memory_in_bytes() << endl
       << "External memory: " << ps3.external_memory_in_bytes() << endl;

  ps3.omega_reduce();

  if (ps3.size() == 0)
    return false;

  if (ps3.empty())
    return false;

  // Iterator.
  dimension_type count = 0;
  for (PSET::iterator i = ps3.begin(); i != ps3.end(); ++i)
    ++count;
  if (count != 1)
    return false;

  // Constant iterator.
  count = 0;
  for (PSET::const_iterator i = ps3.begin(); i != ps3.end(); ++i)
    ++count;
  if (count != 1)
    return false;

  // Reverse iterator.
  count = 0;
  for (PSET::reverse_iterator i = ps3.rbegin(); i != ps3.rend(); ++i)
    ++count;
  if (count != 1)
    return false;

  // Constant reverse iterator.
  count = 0;
  for (PSET::const_reverse_iterator i = ps3.rbegin(),
         ps3_rend = ps3.rend(); i != ps3_rend; ++i)
    ++count;
  if (count != 1)
    return false;

  ps2 = ps3;
  PSET ps_empty;
  ps2.drop_disjunct(ps2.begin());
  if (ps2 != ps_empty)
    return false;

  ps2 = ps3;
  ps2.drop_disjuncts(ps2.begin(),ps2.end());
  if (ps2 != ps_empty)
    return false;

  ps2 = ps3;
  ps2.clear();
  if (ps2 != ps_empty)
    return false;

  swap(ps3, ps2);
  swap(ps3, ps2);
  if (ps3 != ps1 || ps2 != ps_empty)
    return false;

  ps2 = ps_empty;
  ps2.least_upper_bound_assign(ps3);
  if (ps2 != ps3)
    return false;

  ps2 = ps_empty;
  ps2.upper_bound_assign(ps3);
  if (ps2 != ps3)
    return false;

  Variable B(1);
  ps2 = ps1;
  ps2.meet_assign(ps3);
  if (ps2 != ps3)
    return false;

  ps3.collapse();
  if (ps3.size() != 1)
    return false;

  return true;
}

/*!
 * @verifies PPL-SPEC-001379
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001387
 */
bool
incomparable_then_contained_disjuncts_remain_consistent() {
  Variable X(0);
  Variable Y(1);

  FCAIBVP XY(X);
  XY.meet_assign(FCAIBVP(Y));

  Powerset<FCAIBVP> ps;

  ps.add_disjunct(FCAIBVP(X));
  ps.add_disjunct(XY);
  return ps.OK();
}

/*!
 * @verifies PPL-SPEC-001379
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001387
 */
bool
contained_then_containing_disjuncts_remain_consistent() {
  Variable X(0);
  Variable Y(1);

  FCAIBVP XY(X);
  XY.meet_assign(FCAIBVP(Y));

  Powerset<FCAIBVP> ps;

  ps.add_disjunct(XY);
  ps.add_disjunct(FCAIBVP(X));
  return ps.OK();
}

/*!
 * @verifies PPL-SPEC-001379
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001387
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001393
 */
bool
invariant_checker_distinguishes_permitted_bottom_disjuncts() {
  typedef Determinate<C_Polyhedron> Disjunct;
  typedef Powerset<Disjunct> PSET;

  PSET empty;
  if (!empty.OK() || !empty.OK(true)) {
    return false;
  }

  // The generic powerset can retain a bottom disjunct until reduction.
  PSET ps(Disjunct(C_Polyhedron(1, EMPTY)));
  ps.add_disjunct(Disjunct(C_Polyhedron(1, UNIVERSE)));
  if (!ps.OK() || !ps.OK(false) || ps.OK(true)) {
    return false;
  }

  ps.omega_reduce();
  return ps.size() == 1 && ps.OK() && ps.OK(true);
}

/*!
 * @verifies PPL-SPEC-001379
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001387
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001393
 */
bool
omega_reduction_removes_bottom_disjunct() {
  typedef Determinate<C_Polyhedron> Disjunct;
  Powerset<Disjunct> ps(Disjunct(C_Polyhedron(1, EMPTY)));
  ps.omega_reduce();
  // Disallowing bottom disjuncts does not disallow the bottom powerset.
  return ps.empty() && ps.OK() && ps.OK(true);
}

/* @verifies PPL-SPEC-001383
   @verifies PPL-SPEC-001384 */
class Reduction_Check_Powerset : public Powerset<FCAIBVP> {
public:
  /*!
    @verifies PPL-SPEC-001379
    @verifies PPL-SPEC-001380
    @verifies PPL-SPEC-001387
  */
  void claim_omega_reduced() {
    reduced = true;
  }
};

/*!
 * @verifies PPL-SPEC-001379
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001387
 */
bool
invariant_checker_rejects_false_reduction_claim() {
  Reduction_Check_Powerset ps;
  ps.add_disjunct(FCAIBVP(Variable(0)));
  ps.add_disjunct(FCAIBVP(Variable(0)));
  if (!ps.OK() || !ps.OK(true)) {
    return false;
  }

  // The invariant checker must detect a false reduction claim, regardless
  // of whether bottom disjuncts are allowed.
  ps.claim_omega_reduced();
  return !ps.OK() && !ps.OK(true);
}


// A derived domain is an intended caller of the protected reduction query.
// Unlike the diagnostic fixture above, this observer never writes flags directly.
/* @verifies PPL-SPEC-001383
   @verifies PPL-SPEC-001384 */
class Observed_Attribute_Powerset : public Powerset<FCAIBVP> {
public:
  /*!
    \brief Check observes omega reduced.
    \return True when the stated verification or condition succeeds.
    @verifies PPL-SPEC-001383
    @verifies PPL-SPEC-001384
  */
  bool observes_omega_reduced() const { return is_omega_reduced(); }
};

/* @verifies PPL-SPEC-001383
   @verifies PPL-SPEC-001384 */
FCAIBVP literal_attribute_conjunction(unsigned mask) {
  Variables_Set attributes;
  for (unsigned bit = 0; bit != 3; ++bit)
    if (mask & (1U << bit)) attributes.insert(Variable(bit));
  return FCAIBVP(attributes);
}

/* @verifies PPL-SPEC-001383
   @verifies PPL-SPEC-001384 */
bool attribute_antichain_cells(bool triples, bool check_snapshots) {
  for (unsigned first = 0; first != 8; ++first)
    for (unsigned second = 0; second != 8; ++second)
      for (unsigned third = 0; third != (triples ? 8U : 1U); ++third) {
        Observed_Attribute_Powerset current;
        current.add_disjunct(literal_attribute_conjunction(first));
        current.add_disjunct(literal_attribute_conjunction(second));
        if (triples) current.add_disjunct(literal_attribute_conjunction(third));
        const bool first_entails_second = (first & second) == second;
        const bool second_entails_first = (first & second) == first;
        bool expected_reduced = !first_entails_second && !second_entails_first;
        if (triples)
          expected_reduced = expected_reduced
            && (first & third) != first && (first & third) != third
            && (second & third) != second && (second & third) != third;
        if (current.observes_omega_reduced() != expected_reduced
            || current.size() != (triples ? 3U : 2U) || !current.OK())
          return false;
        const Observed_Attribute_Powerset snapshot(current);
        unsigned expected_size = 0;
        // Conjunction i entails j exactly when its bit set includes j.
        // In their disjunction, retain the minimal property sets.
        for (unsigned value = 0; value != 8; ++value) {
          bool present = value == first || value == second
            || (triples && value == third);
          for (unsigned weaker = 0; weaker != 8; ++weaker)
            if (weaker != value && (value & weaker) == weaker
                && (weaker == first || weaker == second
                    || (triples && weaker == third)))
              present = false;
          if (present) ++expected_size;
        }
        current.omega_reduce();
        if (!current.observes_omega_reduced() || current.size() != expected_size
            || !current.OK(true) || current.is_bottom()
            || current.is_top() != (first == 0 || second == 0
                                    || (triples && third == 0)))
          return false;
        for (unsigned value = 0; value != 8; ++value) {
          bool present = value == first || value == second
            || (triples && value == third);
          for (unsigned weaker = 0; weaker != 8; ++weaker)
            if (weaker != value && (value & weaker) == weaker
                && (weaker == first || weaker == second
                    || (triples && weaker == third)))
              present = false;
          unsigned matches = 0;
          for (const FCAIBVP& disjunct : current)
            if (disjunct == literal_attribute_conjunction(value)) ++matches;
          if (matches != (present ? 1U : 0U)) return false;
        }
        if (check_snapshots) {
          current.clear();
          if (!current.is_bottom() || current.is_top()
              || !current.observes_omega_reduced()
              || snapshot.size() != (triples ? 3U : 2U)
              || snapshot.observes_omega_reduced() != expected_reduced)
            return false;
        }
      }
  return true;
}

/*!
  \brief Check protected reduction queries match two attribute conjunctions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001383
  @verifies PPL-SPEC-001384
*/
bool protected_reduction_queries_match_two_attribute_conjunctions() {
  return attribute_antichain_cells(false, false);
}
/*!
  \brief Check protected reduction queries match three attribute
  conjunctions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001383
  @verifies PPL-SPEC-001384
*/
bool protected_reduction_queries_match_three_attribute_conjunctions() {
  return attribute_antichain_cells(true, false);
}
/*!
  \brief Check reduced attribute antichains keep independent unreduced
  snapshots.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001383
  @verifies PPL-SPEC-001384
*/
bool reduced_attribute_antichains_keep_independent_unreduced_snapshots() {
  return attribute_antichain_cells(true, true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(generic_powerset_public_operations_and_collapse);
  DO_TEST(incomparable_then_contained_disjuncts_remain_consistent);
  DO_TEST(contained_then_containing_disjuncts_remain_consistent);
  DO_TEST(invariant_checker_distinguishes_permitted_bottom_disjuncts);
  DO_TEST(omega_reduction_removes_bottom_disjunct);
  DO_TEST(invariant_checker_rejects_false_reduction_claim);
  DO_TEST(protected_reduction_queries_match_two_attribute_conjunctions);
  DO_TEST(protected_reduction_queries_match_three_attribute_conjunctions);
  DO_TEST(reduced_attribute_antichains_keep_independent_unreduced_snapshots);
END_MAIN
