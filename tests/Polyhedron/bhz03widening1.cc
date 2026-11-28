/* Test Pointset_Powerset<PH>::BHZ03_widening_assign().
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
#include <vector>

namespace {

using namespace Parma_Polyhedra_Library::IO_Operators;

/*!
  @verifies PPL-SPEC-001428
*/
const C_Polyhedron&
aux1_bhz_disjunctive_chain_stabilizes(unsigned n) {
  Variable x(0);
  Variable y(1);

  static std::vector<C_Polyhedron> p;
  if (p.size() < 5) {
    p.resize(5, C_Polyhedron(2));
    p[2].add_constraint(0 <= x);
    p[2].add_constraint(x <= 4);
    p[2].add_constraint(0 <= y);
    p[2].add_constraint(y <= 4);
    p[1] = p[2];
    p[1].add_constraint(x-y <= 3);
    p[0] = p[1];
    p[0].add_constraint(x+y >= 1);

    p[3].add_constraint(0 <= x);
    p[3].add_constraint(x <= 8);
    p[3].add_constraint(0 <= y);
    p[3].add_constraint(y <= 8);
    p[3].add_constraint(x+y <= 14);
    p[3].add_constraint(x-y >= -6);
    p[4] = p[3];
    p[3].add_constraint(5*x-y >= -2);
    p[3].add_constraint(x+3*y >= 3);
    p[4].add_constraint(4*x-y >= -3);
    p[4].add_constraint(x+2*y >= 2);
  }

  if (n >= p.size()) {
    std::vector<C_Polyhedron>::size_type new_size = p.size();
    while (n >= new_size)
      new_size *= 2;
    p.resize(new_size);
  }

  if (p[n].is_universe()) {
    p[n] = aux1_bhz_disjunctive_chain_stabilizes(n-4);
    p[n].affine_image(x, 2*x);
    p[n].affine_image(y, 8 - 2*y);
  }

  return p[n];
}

/*!
  @verifies PPL-SPEC-001428
*/
Pointset_Powerset<C_Polyhedron>
aux2_bhz_disjunctive_chain_stabilizes(unsigned n) {
  Pointset_Powerset<C_Polyhedron> s(2, EMPTY);
  if (n == 0) {

    nout << "S0 = { P0 }" << endl;

    s.add_disjunct(aux1_bhz_disjunctive_chain_stabilizes(0));
    return s;
  }

  const int p_base = (n-1)/3*4;

  switch (n % 3) {
  case 1:

    nout << "S" << n << " = { "
         << "P" << p_base + 1 << ", "
         << "P" << p_base + 3 << " }" << endl;

    s.add_disjunct(aux1_bhz_disjunctive_chain_stabilizes(p_base + 1));
    s.add_disjunct(aux1_bhz_disjunctive_chain_stabilizes(p_base + 3));
    break;
  case 2:

    nout << "S" << n << " = { "
         << "P" << p_base + 2 << ", "
         << "P" << p_base + 3 << " }" << endl;

    s.add_disjunct(aux1_bhz_disjunctive_chain_stabilizes(p_base + 2));
    s.add_disjunct(aux1_bhz_disjunctive_chain_stabilizes(p_base + 3));
    break;
  case 0:

    nout << "S" << n << " = { "
         << "P" << p_base + 2 << ", "
         << "P" << p_base + 4 << " }" << endl;

    s.add_disjunct(aux1_bhz_disjunctive_chain_stabilizes(p_base + 2));
    s.add_disjunct(aux1_bhz_disjunctive_chain_stabilizes(p_base + 4));
    break;
  }
  return s;
}

/*!
  @verifies PPL-SPEC-001428
*/
void
aux3_bhz_disjunctive_chain_stabilizes(std::ostream& s, const Variable v) {
  s << char('x' + v.id());
}

/*!
 * @verifies PPL-SPEC-001428
 */
bool
bhz_disjunctive_chain_stabilizes() {
  // Install the alternate output function.
  Variable::set_output_function(aux3_bhz_disjunctive_chain_stabilizes);

  Pointset_Powerset<C_Polyhedron> T = aux2_bhz_disjunctive_chain_stabilizes(0);

  nout << "T0 = " << T << endl;

  bool converged = false;
  for (unsigned n = 1; !converged && n <= 20; ++n) {
    Pointset_Powerset<C_Polyhedron> Sn = aux2_bhz_disjunctive_chain_stabilizes(n);

    nout << "S" << n << " = " << Sn << endl;

    Sn.upper_bound_assign(T);
    Sn.BHZ03_widening_assign<BHRZ03_Certificate>
      (T, widen_fun_ref(&Polyhedron::H79_widening_assign));

    nout << "T" << n << " = " << Sn << endl;

    if (Sn.definitely_entails(T))
      converged = true;
    else
      swap(Sn, T);
  }

  return converged;
}

/*!
 * @verifies PPL-SPEC-001428
 */
bool
bhz_widening_covers_staggered_segments() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron p(2);
  C_Polyhedron q(2);
  C_Polyhedron r(2);
  C_Polyhedron s(2);
  p.add_constraint(A >= 1);
  p.add_constraint(B == 0);
  q.add_constraint(A >= 2);
  q.add_constraint(A <= 7);
  q.add_constraint(B == 1);
  r.add_constraint(A >= 3);
  r.add_constraint(A <= 8);
  r.add_constraint(B == 1);
  s.add_constraint(A >= 1);
  s.add_constraint(A <= 6);
  s.add_constraint(B == 1);
  Pointset_Powerset<C_Polyhedron> P(2, EMPTY);
  P.add_disjunct(p);
  P.add_disjunct(q);
  P.add_disjunct(r);
  P.add_disjunct(s);
  Pointset_Powerset<C_Polyhedron> Q(2, EMPTY);
  Q.add_disjunct(p);
  Q.add_disjunct(q);
  Q.add_disjunct(s);

  nout << "P = " << P << endl
       << "Q = " << Q << endl;

  Pointset_Powerset<C_Polyhedron> old_P = P;
  P.BHZ03_widening_assign<BHRZ03_Certificate>
    (Q, widen_fun_ref(&Polyhedron::H79_widening_assign));

  nout << "P.BHZ03(Q, H79)" << " = " << P << endl;

  return P.geometrically_covers(old_P) && P.geometrically_covers(Q);
}

/*!
 * @verifies PPL-SPEC-001428
 */
bool
bhz_widening_adds_expected_residual_disjunct() {
  Variable X(0);
  Variable Y(1);

  C_Polyhedron p1(2);
  p1.add_constraint(X >= 0);
  p1.add_constraint(Y >= 0);
  p1.add_constraint(X <= 2);
  p1.add_constraint(Y <= 1);

  C_Polyhedron p2(2);
  p2.add_constraint(X >= 0);
  p2.add_constraint(Y >= 2);
  p2.add_constraint(X <= 1);
  p2.add_constraint(Y <= 3);

  C_Polyhedron p3(2);
  p3.add_constraint(X >= 3);
  p3.add_constraint(Y >= 1);
  p3.add_constraint(X <= 4);
  p3.add_constraint(Y <= 3);

  Pointset_Powerset<C_Polyhedron> T1(2, EMPTY);
  T1.add_disjunct(p1);
  T1.add_disjunct(p2);
  T1.add_disjunct(p3);

  C_Polyhedron p4(2);
  p4.add_constraint(X >= 0);
  p4.add_constraint(Y >= 4);
  p4.add_constraint(X <= 2);
  p4.add_constraint(Y <= 5);

  Pointset_Powerset<C_Polyhedron> T2(2, EMPTY);
  T2.add_disjunct(p1);
  T2.add_disjunct(p2);
  T2.add_disjunct(p3);
  T2.add_disjunct(p4);

  nout << "T1 = " << T1 << endl
       << "T2 = " << T2 << endl;

  Pointset_Powerset<C_Polyhedron> old_T2 = T2;
  T2.BHZ03_widening_assign<BHRZ03_Certificate>
    (T1, widen_fun_ref(&Polyhedron::H79_widening_assign));

  C_Polyhedron pd(2);
  pd.add_constraint(X >= 0);
  pd.add_constraint(X <= 4);
  pd.add_constraint(X + 2*Y >= 10);

  Pointset_Powerset<C_Polyhedron> known_result = old_T2;
  known_result.add_disjunct(pd);

  nout << "T2.BHZ03(T1, H79)" << " = " << T2 << endl;
  nout << "known result" << " = " << known_result << endl;

  return T2 == known_result
    && T2.geometrically_covers(old_T2)
    && T2.geometrically_covers(T1);
}

/*!
  @verifies PPL-SPEC-001428
*/
const C_Polyhedron&
aux1_bhz_alternate_chain_stabilizes(unsigned n) {
  Variable x(0);
  Variable y(1);
  static std::vector<C_Polyhedron> p;
  if (p.size() < 5) {
    p.resize(5, C_Polyhedron(2));
    p[2].add_constraint(0 <= x);
    p[2].add_constraint(x <= 4);
    p[2].add_constraint(0 <= y);
    p[2].add_constraint(y <= 4);
    p[1] = p[2];
    p[1].add_constraint(x-y <= 3);
    p[0] = p[1];
    p[0].add_constraint(x+y >= 1);

    p[3].add_constraint(0 <= x);
    p[3].add_constraint(x <= 8);
    p[3].add_constraint(0 <= y);
    p[3].add_constraint(y <= 8);
    p[3].add_constraint(x+y <= 14);
    p[3].add_constraint(x-y >= -6);
    p[4] = p[3];
    p[3].add_constraint(5*x-y >= -2);
    p[3].add_constraint(x+3*y >= 3);
    p[4].add_constraint(4*x-y >= -3);
    p[4].add_constraint(x+2*y >= 2);
  }

  if (n >= p.size()) {
    std::vector<C_Polyhedron>::size_type new_size = p.size();
    while (n >= new_size)
      new_size *= 2;
    p.resize(new_size);
  }

  if (p[n].is_universe()) {
    p[n] = aux1_bhz_alternate_chain_stabilizes(n-4);
    p[n].affine_image(x, 2*x);
    p[n].affine_image(y, 8 - 2*y);
  }

  return p[n];
}

/*!
  @verifies PPL-SPEC-001428
*/
Pointset_Powerset<C_Polyhedron>
aux2_bhz_alternate_chain_stabilizes(unsigned n) {
  Pointset_Powerset<C_Polyhedron> s(2, EMPTY);
  if (n == 0) {

    nout << "S0 = { P0 }" << endl;

    s.add_disjunct(aux1_bhz_alternate_chain_stabilizes(0));
    return s;
  }

  const int p_base = (n-1)/3*4;

  switch (n % 3) {
  case 1:

    nout << "S" << n << " = { "
         << "P" << p_base + 1 << ", "
         << "P" << p_base + 3 << " }" << endl;

    s.add_disjunct(aux1_bhz_alternate_chain_stabilizes(p_base + 1));
    s.add_disjunct(aux1_bhz_alternate_chain_stabilizes(p_base + 3));
    break;
  case 2:

    nout << "S" << n << " = { "
         << "P" << p_base + 2 << ", "
         << "P" << p_base + 3 << " }" << endl;

    s.add_disjunct(aux1_bhz_alternate_chain_stabilizes(p_base + 2));
    s.add_disjunct(aux1_bhz_alternate_chain_stabilizes(p_base + 3));
    break;
  case 0:

    nout << "S" << n << " = { "
         << "P" << p_base + 2 << ", "
         << "P" << p_base + 4 << " }" << endl;

    s.add_disjunct(aux1_bhz_alternate_chain_stabilizes(p_base + 2));
    s.add_disjunct(aux1_bhz_alternate_chain_stabilizes(p_base + 4));
    break;
  }
  return s;
}

/*!
  @verifies PPL-SPEC-001428
*/
void
aux3_bhz_alternate_chain_stabilizes(std::ostream& s, const Variable v) {
  s << char('x' + v.id());
}

/*!
 * @verifies PPL-SPEC-001428
 */
bool
bhz_alternate_chain_stabilizes() {
  // Install the alternate output function.
  Variable::set_output_function(aux3_bhz_alternate_chain_stabilizes);

  Pointset_Powerset<C_Polyhedron> T = aux2_bhz_alternate_chain_stabilizes(0);

  nout << "T0 = " << T << endl;

  bool converged = false;
  for (unsigned n = 1; !converged && n <= 20; ++n) {
    Pointset_Powerset<C_Polyhedron> Sn = aux2_bhz_alternate_chain_stabilizes(n);

    nout << "S" << n << " = " << Sn << endl;

    Sn.upper_bound_assign(T);
    Sn.BHZ03_widening_assign<H79_Certificate>
      (T, widen_fun_ref(&Polyhedron::H79_widening_assign));

    nout << "T" << n << " = " << Sn << endl;

    if (Sn.definitely_entails(T))
      converged = true;
    else
      swap(Sn, T);
  }

  return converged;
}

/*!
 * @verifies PPL-SPEC-001428
 */
bool
bhz_alternate_segment_pairing_covers_inputs() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron p(2);
  C_Polyhedron q(2);
  C_Polyhedron r(2);
  C_Polyhedron s(2);
  p.add_constraint(A >= 1);
  p.add_constraint(B == 0);
  q.add_constraint(A >= 2);
  q.add_constraint(A <= 7);
  q.add_constraint(B == 1);
  r.add_constraint(A >= 3);
  r.add_constraint(A <= 8);
  r.add_constraint(B == 1);
  s.add_constraint(A >= 1);
  s.add_constraint(A <= 6);
  s.add_constraint(B == 1);
  Pointset_Powerset<C_Polyhedron> P(2, EMPTY);
  P.add_disjunct(p);
  P.add_disjunct(q);
  P.add_disjunct(r);
  P.add_disjunct(s);
  Pointset_Powerset<C_Polyhedron> Q(2, EMPTY);
  Q.add_disjunct(p);
  Q.add_disjunct(q);
  Q.add_disjunct(s);

  nout << "P = " << P << endl
       << "Q = " << Q << endl;

  Pointset_Powerset<C_Polyhedron> old_P = P;
  P.BHZ03_widening_assign<H79_Certificate>
    (Q, widen_fun_ref(&Polyhedron::H79_widening_assign));

  nout << "P.BHZ03(Q, H79)" << " = " << P << endl;

  return P.geometrically_covers(old_P) && P.geometrically_covers(Q);
}

/*!
 * @verifies PPL-SPEC-001428
 */
bool
bhz_widening_collapses_to_polyhedral_hull() {
  Variable X(0);
  Variable Y(1);

  C_Polyhedron p1(2);
  p1.add_constraint(X >= 0);
  p1.add_constraint(Y >= 0);
  p1.add_constraint(X <= 2);
  p1.add_constraint(Y <= 1);

  C_Polyhedron p3(2);
  p3.add_constraint(X >= 3);
  p3.add_constraint(Y >= 1);
  p3.add_constraint(X <= 4);
  p3.add_constraint(Y <= 3);

  C_Polyhedron p4(2);
  p4.add_constraint(X >= 0);
  p4.add_constraint(Y >= 4);
  p4.add_constraint(X <= 2);
  p4.add_constraint(Y <= 5);

  Pointset_Powerset<C_Polyhedron> T1(2, EMPTY);
  T1.add_disjunct(p1);
  T1.add_disjunct(p3);
  T1.add_disjunct(p4);

  C_Polyhedron p2(2);
  p2.add_constraint(X >= 0);
  p2.add_constraint(Y >= 2);
  p2.add_constraint(X <= 1);
  p2.add_constraint(Y <= 3);

  Pointset_Powerset<C_Polyhedron> T2(2, EMPTY);
  T2.add_disjunct(p1);
  T2.add_disjunct(p2);
  T2.add_disjunct(p3);
  T2.add_disjunct(p4);

  nout << "T1 = " << T1 << endl
       << "T2 = " << T2 << endl;

  Pointset_Powerset<C_Polyhedron> old_T2 = T2;
  T2.BHZ03_widening_assign<BHRZ03_Certificate>
    (T1, widen_fun_ref(&Polyhedron::H79_widening_assign));

  C_Polyhedron phull_T2(2);
  phull_T2.add_constraint(X >= 0);
  phull_T2.add_constraint(X <= 4);
  phull_T2.add_constraint(Y >= 0);
  phull_T2.add_constraint(Y <= 5);
  phull_T2.add_constraint(X - 2*Y <= 2);
  phull_T2.add_constraint(X + Y <= 7);

  Pointset_Powerset<C_Polyhedron> known_result(2, EMPTY);
  known_result.add_disjunct(phull_T2);

  nout << "T2.BHZ03(T1, H79)" << " = " << T2 << endl;
  nout << "known result" << " = " << known_result << endl;

  return T2 == known_result
    && T2.geometrically_covers(old_T2)
    && T2.geometrically_covers(T1);
}

// This tests the first case of the widening definition when the widening
// does nothing as the lgo for the poly-hull is decreasing.
/*!
 * @verifies PPL-SPEC-001428
 */
bool
decreasing_hull_certificate_preserves_disjunction() {
  Variable X(0);
  Variable Y(1);

  C_Polyhedron p1(2);
  p1.add_constraint(Y >= 2);
  p1.add_constraint(Y - X <= 2);
  p1.add_constraint(X + Y <= 4);

  C_Polyhedron p2(2);
  p2.add_constraint(X >= 0);
  p2.add_constraint(Y >= 0);
  p2.add_constraint(X <= 1);
  p2.add_constraint(Y <= 1);

  C_Polyhedron p3(2);
  p3.add_constraint(X >= 2);
  p3.add_constraint(Y >= 0);
  p3.add_constraint(X <= 4);
  p3.add_constraint(Y <= 1);

  C_Polyhedron p4(2);
  p4.add_constraint(X >= 3);
  p4.add_constraint(Y >= 2);
  p4.add_constraint(X <= 4);
  p4.add_constraint(Y <= 3);

  Pointset_Powerset<C_Polyhedron> T1(2, EMPTY);
  T1.add_disjunct(p1);
  T1.add_disjunct(p2);
  T1.add_disjunct(p3);
  T1.add_disjunct(p4);

  C_Polyhedron q1(2);
  q1.add_constraint(X >= 0);
  q1.add_constraint(Y >= 0);
  q1.add_constraint(X <= 4);
  q1.add_constraint(Y <= 4);

  C_Polyhedron q2(2);
  q2.add_constraint(X >= 5);
  q2.add_constraint(Y >= 3);
  q2.add_constraint(X <= 6);
  q2.add_constraint(Y <= 4);

  C_Polyhedron q3(2);
  q3.add_constraint(X >= 5);
  q3.add_constraint(Y >= 0);
  q3.add_constraint(X <= 6);
  q3.add_constraint(Y <= 2);

  Pointset_Powerset<C_Polyhedron> T2(2, EMPTY);
  T2.add_disjunct(q1);
  T2.add_disjunct(q2);
  T2.add_disjunct(q3);

  nout << "T1 = " << T1 << endl
       << "T2 = " << T2 << endl;

  Pointset_Powerset<C_Polyhedron> old_T2 = T2;
  T2.BHZ03_widening_assign<BHRZ03_Certificate>
    (T1, widen_fun_ref(&Polyhedron::H79_widening_assign));

  nout << "T2.BHZ03(T1, H79)" << " = " << T2 << endl;

  return T2 == old_T2
    && T2.geometrically_covers(old_T2)
    && T2.geometrically_covers(T1);
}

// This tests the first case of the widening definition when the widening
// does nothing; the poly-hull is stable with respect to the certificate
// and the multiset ordering for this certificate is decreasing.
/*!
 * @verifies PPL-SPEC-001428
 */
bool
decreasing_multiset_certificate_preserves_disjunction() {
  Variable X(0);
  Variable Y(1);

  C_Polyhedron p1(2);
  p1.add_constraint(X >= 1);
  p1.add_constraint(Y >= 4);
  p1.add_constraint(X <= 7);
  p1.add_constraint(Y <= 7);
  p1.add_constraint(X - Y <= 2);
  p1.add_constraint(X + Y >= 6);

  C_Polyhedron p2(2);
  p2.add_constraint(X >= 1);
  p2.add_constraint(Y >= 1);
  p2.add_constraint(X <= 3);
  p2.add_constraint(Y <= 3);

  C_Polyhedron p3(2);
  p3.add_constraint(X >= 5);
  p3.add_constraint(Y >= 1);
  p3.add_constraint(X <= 7);
  p3.add_constraint(Y <= 3);

  Pointset_Powerset<C_Polyhedron> T1(2, EMPTY);
  T1.add_disjunct(p1);
  T1.add_disjunct(p2);
  T1.add_disjunct(p3);

  C_Polyhedron q1(2);
  q1.add_constraint(X >= 0);
  q1.add_constraint(Y >= 0);
  q1.add_constraint(X <= 8);
  q1.add_constraint(Y <= 8);

  C_Polyhedron q2(2);
  q2.add_constraint(X >= 10);
  q2.add_constraint(Y >= 6);
  q2.add_constraint(X <= 12);
  q2.add_constraint(Y <= 8);

  C_Polyhedron q3(2);
  q3.add_constraint(X >= 10);
  q3.add_constraint(Y >= 0);
  q3.add_constraint(X <= 12);
  q3.add_constraint(Y <= 4);

  Pointset_Powerset<C_Polyhedron> T2(2, EMPTY);
  T2.add_disjunct(q1);
  T2.add_disjunct(q2);
  T2.add_disjunct(q3);

  nout << "T1 = " << T1 << endl
       << "T2 = " << T2 << endl;

  Pointset_Powerset<C_Polyhedron> old_T2 = T2;
  T2.BHZ03_widening_assign<BHRZ03_Certificate>
    (T1, widen_fun_ref(&Polyhedron::H79_widening_assign));

  nout << "T2.BHZ03(T1, H79)" << " = " << T2 << endl;

  return T2 == old_T2
    && T2.geometrically_covers(old_T2)
    && T2.geometrically_covers(T1);
}

// This tests the first case of the widening definition when the widening
// of the elements of the set reduces the multiset ordering.
/*!
 * @verifies PPL-SPEC-001428
 */
bool
element_widening_decreases_multiset_order() {
  Variable X(0);
  Variable Y(1);

  C_Polyhedron p1(2);
  p1.add_constraint(Y >= 2);
  p1.add_constraint(Y <= 3);
  p1.add_constraint(Y - X <= 2);
  p1.add_constraint(X + Y <= 8);

  C_Polyhedron p2(2);
  p2.add_constraint(X >= 0);
  p2.add_constraint(Y >= 0);
  p2.add_constraint(X <= 1);
  p2.add_constraint(Y <= 1);

  C_Polyhedron p3(2);
  p3.add_constraint(X >= 5);
  p3.add_constraint(Y >= 0);
  p3.add_constraint(X <= 8);
  p3.add_constraint(Y <= 1);

  C_Polyhedron p4(2);
  p4.add_constraint(X >= 7);
  p4.add_constraint(Y >= 4);
  p4.add_constraint(X <= 8);
  p4.add_constraint(Y <= 5);

  Pointset_Powerset<C_Polyhedron> T1(2, EMPTY);
  T1.add_disjunct(p1);
  T1.add_disjunct(p2);
  T1.add_disjunct(p3);
  T1.add_disjunct(p4);

  C_Polyhedron q1(2);
  q1.add_constraint(Y >= 2);
  q1.add_constraint(Y <= 4);
  q1.add_constraint(Y - X <= 2);
  q1.add_constraint(X + Y <= 8);

  Pointset_Powerset<C_Polyhedron> T2(2, EMPTY);
  T2.add_disjunct(q1);
  T2.add_disjunct(p2);
  T2.add_disjunct(p3);
  T2.add_disjunct(p4);

  nout << "T1 = " << T1 << endl
       << "T2 = " << T2 << endl;

  Pointset_Powerset<C_Polyhedron> old_T2 = T2;
  T2.BHZ03_widening_assign<BHRZ03_Certificate>
    (T1, widen_fun_ref(&Polyhedron::H79_widening_assign));

  C_Polyhedron r1(2);
  r1.add_constraint(Y >= 2);
  r1.add_constraint(Y - X <= 2);
  r1.add_constraint(X + Y <= 8);

  Pointset_Powerset<C_Polyhedron> known_result(2, EMPTY);
  known_result.add_disjunct(r1);
  known_result.add_disjunct(p2);
  known_result.add_disjunct(p3);
  known_result.add_disjunct(p4);

  nout << "T2.BHZ03(T1, H79)" << " = " << T2 << endl;

  return T2 == known_result
    && T2.geometrically_covers(old_T2)
    && T2.geometrically_covers(T1);
}

// Concrete polyhedra must use the same certificate calculation as their
// Polyhedron base, without converting strict constraints to closed ones.
/*!
  \brief Check concrete and base certificates agree.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001428
*/
bool
concrete_and_base_certificates_agree() {
  Variable X(0);
  NNC_Polyhedron open(1);
  open.add_constraint(X > 0);
  const Polyhedron& open_base = open;
  H79_Certificate open_cert(open);
  H79_Certificate open_base_cert(open_base);
  if (open_cert.compare(open_base_cert) != 0
      || open_cert.compare(open) != 0
      || open_cert.compare(open_base) != 0) {
    return false;
  }

  C_Polyhedron closed(1);
  closed.add_constraint(X >= 0);
  const Polyhedron& closed_base = closed;
  H79_Certificate closed_cert(closed);
  H79_Certificate closed_base_cert(closed_base);
  return closed_cert.compare(closed_base_cert) == 0
    && closed_cert.compare(closed) == 0
    && closed_cert.compare(closed_base) == 0;
}

// Moving a strict lower bound makes H79 discard it.  The powerset
// widening must therefore reach the universe and then remain stable.
/*!
 * @verifies PPL-SPEC-001428
 */
bool
moving_strict_bound_widens_to_stable_universe() {
  Variable X(0);
  NNC_Polyhedron previous(1);
  previous.add_constraint(X > 1);
  NNC_Polyhedron current(1);
  current.add_constraint(X > 0);
  Pointset_Powerset<NNC_Polyhedron> old(previous);
  Pointset_Powerset<NNC_Polyhedron> result(current);
  const Pointset_Powerset<NNC_Polyhedron> input(result);
  const Pointset_Powerset<NNC_Polyhedron> universe(1);
  result.BHZ03_widening_assign<H79_Certificate>
    (old, widen_fun_ref(&Polyhedron::H79_widening_assign));
  if (result != universe || !result.geometrically_covers(input)
      || !result.geometrically_covers(old)) {
    return false;
  }
  result.BHZ03_widening_assign<H79_Certificate>
    (universe, widen_fun_ref(&Polyhedron::H79_widening_assign));
  return result == universe;
}

/* @verifies PPL-SPEC-001428 */
typedef Pointset_Powerset<NNC_Polyhedron> NNC_Powerset;

/* @verifies PPL-SPEC-001428 */
NNC_Polyhedron
nnc_open_interval(int lower, int upper) {
  const Variable X(0);
  NNC_Polyhedron interval(1);
  interval.add_constraint(X > lower);
  interval.add_constraint(X < upper);
  return interval;
}

/* @verifies PPL-SPEC-001428 */
NNC_Powerset
nnc_pair(const NNC_Polyhedron& first, const NNC_Polyhedron& second) {
  NNC_Powerset result(first.space_dimension(), EMPTY);
  result.add_disjunct(first);
  result.add_disjunct(second);
  return result;
}

/* @verifies PPL-SPEC-001428 */
bool
check_nnc_h79_widening(NNC_Powerset& current,
                      const NNC_Powerset& previous,
                      const NNC_Powerset& expected) {
  previous.omega_reduce();
  current.omega_reduce();
  if (previous.size() != 2 || current.size() == 0
      || previous.space_dimension() != current.space_dimension()
      || current.space_dimension() != expected.space_dimension()
      || !previous.definitely_entails(current))
    return false;
  const NNC_Powerset old_input(previous);
  const NNC_Powerset current_input(current);
  current.BHZ03_widening_assign<H79_Certificate>
    (previous, widen_fun_ref(&Polyhedron::H79_widening_assign));
  const Variable X(0);
  const Generator origin = point(0*X);
  return current.OK() && previous.OK() && previous == old_input
    && current.space_dimension() == expected.space_dimension()
    && current.geometrically_equals(expected)
    && current.geometrically_covers(current_input)
    && current.geometrically_covers(previous)
    && current.relation_with(origin).implies(Poly_Gen_Relation::subsumes())
       == expected.relation_with(origin).implies(Poly_Gen_Relation::subsumes());
}

// Certificate progress can retain strict bounds even when merging
// disjoint intervals fills the gap between the previous disjuncts.
/*!
  \brief Check nnc h79 multiset stabilization.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001428
*/
bool
nnc_h79_multiset_stabilization() {
  const Variable X(0);
  for (unsigned unbounded = 0; unbounded != 2; ++unbounded) {
    NNC_Polyhedron second(1);
    second.add_constraint(X > 2);
    NNC_Polyhedron current(1);
    current.add_constraint(X > 0);
    if (!unbounded) {
      second.add_constraint(X < 3);
      current.add_constraint(X < 3);
    }

    const NNC_Powerset previous(nnc_pair(nnc_open_interval(0, 1), second));
    const NNC_Powerset expected(current);
    NNC_Powerset result(expected);
    // The old and current hull certificates agree. For bounded intervals,
    // multiplicity decreases from two to one. For the unbounded case,
    // the current ray's certificate precedes the old interval's one.
    nout << "NNC/H79 stabilization, unbounded = " << unbounded << endl;
    if (!check_nnc_h79_widening(result, previous, expected))
      return false;
  }
  return true;
}

// Equal or increasing multiplicity does not certify progress. Moving
// endpoints invokes H79; an extra separated interval forces the hull.
/*!
  \brief Check nnc h79 multiset nonstabilization.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001428
*/
bool
nnc_h79_multiset_nonstabilization() {
  const Variable X(0);
  for (unsigned growing = 0; growing != 2; ++growing) {
    const NNC_Powerset previous
      = nnc_pair(nnc_open_interval(0, 1),
                 nnc_open_interval(growing ? 4 : 2, growing ? 5 : 3));
    NNC_Powerset result(previous);
    NNC_Polyhedron bound(1);
    bound.add_constraint(X > 0);
    if (growing) {
      result.add_disjunct(nnc_open_interval(2, 3));
      bound.add_constraint(X < 5);
    }
    else {
      result = nnc_pair(nnc_open_interval(0, 2), nnc_open_interval(2, 4));
    }
    // Equal counts: the widened components reduce to (0,+infinity).
    // Increasing counts: gaps prevent exact joins, yielding (0,5).
    const NNC_Powerset expected(bound);
    nout << "NNC/H79 nonstabilization, growing = " << growing << endl;
    if (!check_nnc_h79_widening(result, previous, expected))
      return false;
  }
  return true;
}

// Exercise both directions of a change in disjunct affine dimension,
// while the hull certificates still agree.
/*!
  \brief Check nnc h79 mixed affine certificates.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001428
*/
bool
nnc_h79_mixed_affine_certificates() {
  const Variable X(0);
  for (unsigned growing_dimension = 0; growing_dimension != 2;
       ++growing_dimension) {
    NNC_Powerset previous(1, EMPTY);
    NNC_Powerset result(1, EMPTY);
    NNC_Powerset expected(1, EMPTY);
    if (growing_dimension) {
      NNC_Polyhedron first(1);
      first.add_constraint(X == 1);
      NNC_Polyhedron second(1);
      second.add_constraint(X == 3);
      previous = nnc_pair(first, second);
      result.add_disjunct(nnc_open_interval(0, 4));
      expected = NNC_Powerset(1);
    }
    else {
      previous = nnc_pair(nnc_open_interval(0, 1), nnc_open_interval(2, 3));
      result = previous;
      NNC_Polyhedron isolated(1);
      isolated.add_constraint(X == 4);
      result.add_disjunct(isolated);
      // The new tail is (4,+infinity); the isolated point closes its
      // endpoint. The two original gaps must remain in the result.
      expected = previous;
      NNC_Polyhedron tail(1);
      tail.add_constraint(X >= 4);
      expected.add_disjunct(tail);
    }
    nout << "NNC/H79 mixed affine dimension, growing = "
         << growing_dimension << endl;
    if (!check_nnc_h79_widening(result, previous, expected))
      return false;
  }
  return true;
}

// Hull progress can retain the current strict bounds or require
// component widening when the number of hull facets increases.
/*!
  \brief Check nnc h79 hull progress.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001428
*/
bool
nnc_h79_hull_progress() {
  const Variable X(0);
  const Variable Y(1);
  for (unsigned growing_facets = 0; growing_facets != 2; ++growing_facets) {
    NNC_Polyhedron first(2);
    first.add_constraint(X > 0);
    first.add_constraint(X < 1);
    NNC_Polyhedron second(2);
    second.add_constraint(X > 2);
    second.add_constraint(X < 3);
    NNC_Polyhedron current(2);
    current.add_constraint(Y > -1);
    current.add_constraint(Y < 1 + growing_facets);
    if (growing_facets) {
      first.add_constraint(Y > 0);
      first.add_constraint(Y < 1);
      second.add_constraint(Y > 0);
      second.add_constraint(Y < 1);
      current.add_constraint(X > -1);
      current.add_constraint(X < 4);
      current.add_constraint(X + Y < 5);
    }
    else {
      first.add_constraint(Y == 0);
      second.add_constraint(Y == 0);
      current.add_constraint(X > 0);
      current.add_constraint(X < 3);
    }
    const NNC_Powerset previous(nnc_pair(first, second));
    // Increasing affine dimension retains the rectangle. Increasing
    // the facet count forces H79 to discard every moved component bound.
    const NNC_Powerset expected
      = growing_facets ? NNC_Powerset(2) : NNC_Powerset(current);
    NNC_Powerset result(current);
    nout << "NNC/H79 hull progress, growing facets = "
         << growing_facets << endl;
    if (!check_nnc_h79_widening(result, previous, expected))
      return false;
  }
  return true;
}


/* @verifies PPL-SPEC-001428 */
typedef Pointset_Powerset<C_Polyhedron> Closed_Certificate_Set;

/* @verifies PPL-SPEC-001428 */
bool
check_bhrz_history_step(Closed_Certificate_Set& current,
                       const Closed_Certificate_Set& previous,
                       const Closed_Certificate_Set& expected) {
  if (!current.OK() || !previous.OK()
      || !previous.definitely_entails(current))
    return false;
  const Closed_Certificate_Set input(current);
  const Closed_Certificate_Set old(previous);
  current.BHZ03_widening_assign<BHRZ03_Certificate>
    (previous, widen_fun_ref(&Polyhedron::H79_widening_assign));
  using namespace IO_Operators;
  nout << "BHRZ certificate history: " << current << endl
       << "literal expected set: " << expected << endl;
  return current.OK() && previous.OK()
    && previous.geometrically_equals(old)
    && current.geometrically_covers(input)
    && current.geometrically_covers(previous)
    && current.geometrically_equals(expected);
}

// Releasing A increases lineality without changing affine dimension.
// Subsequent B growth removes one bound, then moving the remaining
// bound reaches the universe. All three steps retain the prior set.
/*!
  \brief Check lineality strip halfplane universe history.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001428
*/
bool
lineality_strip_halfplane_universe_history() {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron first(2);
  first.add_constraint(A >= 0);
  first.add_constraint(A <= 1);
  first.add_constraint(B >= 0);
  first.add_constraint(B <= 1);
  C_Polyhedron second(first);
  second.affine_image(A, A + 2);
  Closed_Certificate_Set previous(first);
  previous.add_disjunct(second);
  C_Polyhedron strip(2);
  strip.add_constraint(B >= 0);
  strip.add_constraint(B <= 1);
  Closed_Certificate_Set current(strip);
  const Closed_Certificate_Set expected_strip(strip);
  if (!check_bhrz_history_step(current, previous, expected_strip))
    return false;
  previous = current;
  C_Polyhedron wider_strip(2);
  wider_strip.add_constraint(B >= 0);
  wider_strip.add_constraint(B <= 2);
  current = Closed_Certificate_Set(wider_strip);
  C_Polyhedron halfplane(2);
  halfplane.add_constraint(B >= 0);
  const Closed_Certificate_Set expected_halfplane(halfplane);
  if (!check_bhrz_history_step(current, previous, expected_halfplane))
    return false;
  previous = current;
  halfplane = C_Polyhedron(2);
  halfplane.add_constraint(B >= -1);
  current = Closed_Certificate_Set(halfplane);
  const Closed_Certificate_Set universe(2);
  if (!check_bhrz_history_step(current, previous, universe))
    return false;
  previous = current;
  return check_bhrz_history_step(current, previous, universe);
}

// The old oblique cone has a non-axis ray. Enlarging it to the positive
// quadrant changes its recession geometry without introducing lineality
// or changing its affine dimension, and certificate progress retains it.
/*!
  \brief Check oblique cone axis ray progress.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001428
*/
bool
oblique_cone_axis_ray_progress() {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron cone(2);
  cone.add_constraint(A >= 0);
  cone.add_constraint(B >= A);
  const Closed_Certificate_Set previous(cone);
  C_Polyhedron quadrant(2);
  quadrant.add_constraint(A >= 0);
  quadrant.add_constraint(B >= 0);
  Closed_Certificate_Set current(quadrant);
  const Closed_Certificate_Set expected(quadrant);
  if (!check_bhrz_history_step(current, previous, expected))
    return false;
  // Independent generator membership distinguishes the old cone from
  // the new quadrant: (1,0) is newly admitted, (-1,0) remains excluded.
  return current.relation_with(point(A)).implies(Poly_Gen_Relation::subsumes())
    && !current.relation_with(point(-A))
        .implies(Poly_Gen_Relation::subsumes());
}

// Both operands are distinct bottom values. Bottom definitely entails
// bottom, satisfying the documented widening precondition.
/*!
 * @verifies PPL-SPEC-001428
 */
bool
both_bottom_widening_contract() {
  typedef Pointset_Powerset<C_Polyhedron> PSet;
  const PSet previous(2, EMPTY);
  PSet current(2, EMPTY);
  if (!current.OK() || !previous.OK() || !current.is_empty()
      || !previous.is_empty() || !previous.definitely_entails(current))
    return false;
  current.BHZ03_widening_assign<BHRZ03_Certificate>
    (previous, widen_fun_ref(&Polyhedron::H79_widening_assign));
  return current.OK() && previous.OK() && current.is_empty()
    && previous.is_empty() && current.geometrically_equals(previous);
}

// Omega reduction is deferred: the previous iterate may still hold a
// disjunct entailed by another one. Certificates must be counted on the
// reduced value (assertion builds aborted in collect_certificates()).
/*!
 * @verifies PPL-SPEC-001428
 */
bool
widening_with_unreduced_previous_iterate() {
  const Variable A(0);
  typedef Pointset_Powerset<C_Polyhedron> PSet;
  C_Polyhedron narrow(1);
  narrow.add_constraint(A >= 0);
  narrow.add_constraint(A <= 1);
  C_Polyhedron wide(1);
  wide.add_constraint(A >= 0);
  wide.add_constraint(A <= 2);
  PSet previous(1, EMPTY);
  previous.add_disjunct(narrow);
  previous.add_disjunct(wide);
  PSet current(1, EMPTY);
  current.add_disjunct(narrow);
  current.add_disjunct(wide);
  current.BHZ03_widening_assign<BHRZ03_Certificate>
    (previous, widen_fun_ref(&Polyhedron::H79_widening_assign));
  const PSet expected(wide);
  print_constraints(current, "*** current ***");
  return current.OK() && previous.OK()
    && current.geometrically_equals(expected)
    && previous.geometrically_equals(expected);
}

// Previous hull: A>=0, B>=0, A+B<=4 (three facets).
// Current hull: A>=0, B>=0, B<=4, A+B<=5, 3*A+2*B<=12
// (five facets). H79 component widening removes the two new upper facets
// from the left disjunct, leaving a vertical strip. Its hull with the right
// triangle has three facets again, so BHZ03 must compute the old disjunct
// certificate multiset after its component widening.
/*!
 * @verifies PPL-SPEC-001428
 */
bool
h79_lazy_disjunct_certificates_after_hull_facet_growth() {
  const Variable A(0);
  const Variable B(1);
  typedef Pointset_Powerset<C_Polyhedron> PSet;
  C_Polyhedron old_left(2);
  old_left.add_constraint(A >= 0);
  old_left.add_constraint(A <= 2);
  old_left.add_constraint(B >= 0);
  old_left.add_constraint(A + B <= 4);
  C_Polyhedron right(2);
  right.add_constraint(A >= 2);
  right.add_constraint(B >= 0);
  right.add_constraint(A + B <= 4);
  C_Polyhedron new_left(2);
  new_left.add_constraint(A >= 0);
  new_left.add_constraint(A <= 2);
  new_left.add_constraint(B >= 0);
  new_left.add_constraint(B <= 4);
  new_left.add_constraint(A + B <= 5);
  PSet previous(old_left);
  previous.add_disjunct(right);
  PSet current(new_left);
  current.add_disjunct(right);

  C_Polyhedron old_hull(2);
  old_hull.add_constraint(A >= 0);
  old_hull.add_constraint(B >= 0);
  old_hull.add_constraint(A + B <= 4);
  C_Polyhedron new_hull(new_left);
  new_hull.upper_bound_assign(right);
  C_Polyhedron literal_new_hull(2);
  literal_new_hull.add_constraint(A >= 0);
  literal_new_hull.add_constraint(B >= 0);
  literal_new_hull.add_constraint(B <= 4);
  literal_new_hull.add_constraint(A + B <= 5);
  literal_new_hull.add_constraint(3*A + 2*B <= 12);
  if (new_hull != literal_new_hull)
    return false;

  C_Polyhedron strip(2);
  strip.add_constraint(A >= 0);
  strip.add_constraint(A <= 2);
  strip.add_constraint(B >= 0);
  PSet expected(strip);
  expected.add_disjunct(right);
  C_Polyhedron widened_hull(strip);
  widened_hull.upper_bound_assign(right);
  C_Polyhedron literal_widened_hull(2);
  literal_widened_hull.add_constraint(A >= 0);
  literal_widened_hull.add_constraint(A <= 4);
  literal_widened_hull.add_constraint(B >= 0);
  const H79_Certificate old_hull_certificate(old_hull);
  if (widened_hull != literal_widened_hull
      || old_hull_certificate.compare(new_hull) != -1
      || old_hull_certificate.compare(widened_hull) != 0)
    return false;

  previous.omega_reduce();
  current.omega_reduce();
  expected.omega_reduce();
  if (previous.size() != 2 || current.size() != 2 || expected.size() != 2
      || !previous.definitely_entails(current))
    return false;
  const PSet old_input(previous);
  const PSet current_input(current);
  current.BHZ03_widening_assign<H79_Certificate>
    (previous, widen_fun_ref(&Polyhedron::H79_widening_assign));
  return current.OK() && previous.OK()
    && previous.geometrically_equals(old_input)
    && current.geometrically_equals(expected)
    && current.geometrically_covers(current_input)
    && current.geometrically_covers(previous);
}

} // namespace

BEGIN_MAIN
  DO_TEST(bhz_disjunctive_chain_stabilizes);
  DO_TEST(bhz_widening_covers_staggered_segments);
  DO_TEST(bhz_widening_adds_expected_residual_disjunct);
  DO_TEST(bhz_alternate_chain_stabilizes);
  DO_TEST(bhz_alternate_segment_pairing_covers_inputs);
  DO_TEST(bhz_widening_collapses_to_polyhedral_hull);
  DO_TEST(decreasing_hull_certificate_preserves_disjunction);
  DO_TEST(decreasing_multiset_certificate_preserves_disjunction);
  DO_TEST(element_widening_decreases_multiset_order);
  DO_TEST(concrete_and_base_certificates_agree);
  DO_TEST(moving_strict_bound_widens_to_stable_universe);
  DO_TEST(nnc_h79_multiset_stabilization);
  DO_TEST(nnc_h79_multiset_nonstabilization);
  DO_TEST(nnc_h79_mixed_affine_certificates);
  DO_TEST(nnc_h79_hull_progress);
  DO_TEST(lineality_strip_halfplane_universe_history);
  DO_TEST(oblique_cone_axis_ray_progress);
  DO_TEST(both_bottom_widening_contract);
  DO_TEST(h79_lazy_disjunct_certificates_after_hull_facet_growth);
  DO_TEST(widening_with_unreduced_previous_iterate);
END_MAIN
