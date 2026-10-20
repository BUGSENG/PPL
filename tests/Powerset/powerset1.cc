/* Test Powerset<D>.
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

// Uses every public Powerset method.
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

bool
omega_reduction_removes_bottom_disjunct() {
  typedef Determinate<C_Polyhedron> Disjunct;
  Powerset<Disjunct> ps(Disjunct(C_Polyhedron(1, EMPTY)));
  ps.omega_reduce();
  // Disallowing bottom disjuncts does not disallow the bottom powerset.
  return ps.empty() && ps.OK() && ps.OK(true);
}

class Reduction_Check_Powerset : public Powerset<FCAIBVP> {
public:
  void claim_omega_reduced() {
    reduced = true;
  }
};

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

} // namespace

BEGIN_MAIN
  DO_TEST(generic_powerset_public_operations_and_collapse);
  DO_TEST(incomparable_then_contained_disjuncts_remain_consistent);
  DO_TEST(contained_then_containing_disjuncts_remain_consistent);
  DO_TEST(invariant_checker_distinguishes_permitted_bottom_disjuncts);
  DO_TEST(omega_reduction_removes_bottom_disjunct);
  DO_TEST(invariant_checker_rejects_false_reduction_claim);
END_MAIN
