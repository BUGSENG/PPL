/* Test shortest path closure.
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
#include "rationalreference.hh"
#include "bdshapedistanceoracle.hh"
#include <array>
#include <type_traits>

namespace {

/* @verifies PPL-SPEC-001056
   @verifies PPL-SPEC-001090
   @verifies PPL-SPEC-001064 */
struct Edge {
  unsigned int from;
  unsigned int to;
  unsigned long distance;
};

/* @verifies PPL-SPEC-001056
   @verifies PPL-SPEC-001090
   @verifies PPL-SPEC-001064 */
Edge hawaii[] = {
  { 0, 1, 6191 },
  { 1, 0, 6191 },
  { 2, 3, 4147 },
  { 3, 2, 4147 },
  { 4, 5, 3884 },
  { 5, 4, 3884 },
  { 5, 6, 1609 },
  { 6, 5, 1609 },
  { 7, 0, 12521 },
  { 0, 7, 12521 },
  { 8, 1, 2872 },
  { 1, 8, 2872 },
  { 9, 10, 4036 },
  { 10, 9, 4036 },
  { 4, 11, 2959 },
  { 11, 4, 2959 },
  { 12, 13, 27415 },
  { 13, 12, 27415 },
  { 14, 15, 6068 },
  { 15, 14, 6068 },
  { 15, 16, 7337 },
  { 16, 15, 7337 },
  { 17, 18, 2894 },
  { 18, 17, 2894 },
  { 18, 19, 5425 },
  { 19, 18, 5425 },
  { 20, 21, 2265 },
  { 21, 20, 2265 },
  { 19, 20, 3008 },
  { 20, 19, 3008 },
  { 21, 12, 6654 },
  { 12, 21, 6654 },
  { 22, 23, 1563 },
  { 23, 22, 1563 },
  { 23, 24, 3470 },
  { 24, 23, 3470 },
  { 25, 26, 6536 },
  { 26, 25, 6536 },
  { 27, 28, 10373 },
  { 28, 27, 10373 },
  { 28, 29, 7866 },
  { 29, 28, 7866 },
  { 29, 30, 8961 },
  { 30, 29, 8961 },
  { 31, 32, 6954 },
  { 32, 31, 6954 },
  { 33, 34, 24135 },
  { 34, 33, 24135 },
  { 34, 35, 5943 },
  { 35, 34, 5943 },
  { 33, 36, 2389 },
  { 36, 33, 2389 },
  { 35, 37, 3374 },
  { 37, 35, 3374 },
  { 34, 38, 4494 },
  { 38, 34, 4494 },
  { 37, 38, 8295 },
  { 38, 37, 8295 },
  { 38, 39, 12091 },
  { 39, 38, 12091 },
  { 39, 40, 4356 },
  { 40, 39, 4356 },
  { 39, 30, 3986 },
  { 30, 39, 3986 },
  { 29, 41, 3937 },
  { 41, 29, 3937 },
  { 41, 28, 7159 },
  { 28, 41, 7159 },
  { 42, 43, 3887 },
  { 43, 42, 3887 },
  { 43, 44, 3685 },
  { 44, 43, 3685 },
  { 43, 45, 20903 },
  { 45, 43, 20903 },
  { 45, 46, 2226 },
  { 46, 45, 2226 },
  { 47, 44, 7487 },
  { 44, 47, 7487 },
  { 44, 48, 22511 },
  { 48, 44, 22511 },
  { 46, 48, 7280 },
  { 48, 46, 7280 },
  { 48, 49, 3112 },
  { 49, 48, 3112 },
  { 49, 50, 2530 },
  { 50, 49, 2530 },
  { 50, 51, 17408 },
  { 51, 50, 17408 },
  { 45, 52, 15249 },
  { 52, 45, 15249 },
  { 53, 54, 36470 },
  { 54, 53, 36470 },
  { 54, 49, 7694 },
  { 49, 54, 7694 },
  { 51, 55, 11400 },
  { 55, 51, 11400 },
  { 52, 46, 15473 },
  { 46, 52, 15473 },
  { 55, 56, 37433 },
  { 56, 55, 37433 },
  { 53, 57, 3855 },
  { 57, 53, 3855 },
  { 57, 58, 1508 },
  { 58, 57, 1508 },
  { 59, 60, 3574 },
  { 60, 59, 3574 },
  { 59, 53, 7377 },
  { 53, 59, 7377 },
  { 58, 60, 6801 },
  { 60, 58, 6801 },
  { 60, 61, 9191 },
  { 61, 60, 9191 },
  { 61, 62, 3940 },
  { 62, 61, 3940 },
  { 62, 63, 1941 },
  { 63, 62, 1941 },
  { 63, 64, 17861 },
  { 64, 63, 17861 },
  { 65, 66, 12138 },
  { 66, 65, 12138 },
  { 66, 67, 5764 },
  { 67, 66, 5764 },
  { 68, 62, 2365 },
  { 62, 68, 2365 },
  { 69, 70, 14756 },
  { 70, 69, 14756 },
  { 70, 71, 3931 },
  { 71, 70, 3931 },
  { 71, 72, 6955 },
  { 72, 71, 6955 },
  { 69, 73, 4265 },
  { 73, 69, 4265 },
  { 73, 56, 5278 },
  { 56, 73, 5278 },
  { 74, 75, 1088 },
  { 75, 74, 1088 },
  { 76, 77, 2549 },
  { 77, 76, 2549 },
  { 78, 79, 2029 },
  { 79, 78, 2029 },
  { 80, 81, 4607 },
  { 81, 80, 4607 },
  { 81, 82, 995 },
  { 82, 81, 995 },
  { 82, 83, 5708 },
  { 83, 82, 5708 },
  { 83, 84, 1015 },
  { 84, 83, 1015 },
  { 85, 86, 2592 },
  { 86, 85, 2592 },
  { 86, 75, 9272 },
  { 75, 86, 9272 },
  { 86, 87, 1549 },
  { 87, 86, 1549 },
  { 87, 88, 1155 },
  { 88, 87, 1155 },
  { 85, 84, 8375 },
  { 84, 85, 8375 },
  { 84, 89, 3022 },
  { 89, 84, 3022 },
  { 89, 90, 6455 },
  { 90, 89, 6455 },
  { 80, 91, 2912 },
  { 91, 80, 2912 },
  { 78, 92, 2087 },
  { 92, 78, 2087 },
  { 91, 76, 7736 },
  { 76, 91, 7736 },
  { 88, 85, 2143 },
  { 85, 88, 2143 },
  { 93, 8, 9507 },
  { 8, 93, 9507 },
  { 89, 88, 9385 },
  { 88, 89, 9385 },
  { 64, 65, 24795 },
  { 65, 64, 24795 },
  { 54, 94, 32035 },
  { 94, 54, 32035 },
  { 94, 56, 35025 },
  { 56, 94, 35025 },
  { 69, 95, 25243 },
  { 95, 69, 25243 },
  { 67, 96, 30757 },
  { 96, 67, 30757 },
  { 96, 97, 859 },
  { 97, 96, 859 },
  { 97, 95, 3230 },
  { 95, 97, 3230 },
  { 1, 9, 16155 },
  { 9, 1, 16155 },
  { 98, 51, 11706 },
  { 51, 98, 11706 },
  { 75, 99, 51590 },
  { 99, 75, 51590 },
  { 11, 100, 23417 },
  { 100, 11, 23417 },
  { 100, 101, 12368 },
  { 101, 100, 12368 },
  { 102, 103, 4846 },
  { 103, 102, 4846 },
  { 103, 104, 2901 },
  { 104, 103, 2901 },
  { 10, 104, 7849 },
  { 104, 10, 7849 },
  { 104, 2, 2147 },
  { 2, 104, 2147 },
  { 2, 102, 1761 },
  { 102, 2, 1761 },
  { 102, 4, 4444 },
  { 4, 102, 4444 },
  { 74, 105, 8183 },
  { 105, 74, 8183 },
  { 106, 107, 7075 },
  { 107, 106, 7075 },
  { 89, 107, 1178 },
  { 107, 89, 1178 },
  { 108, 81, 1312 },
  { 81, 108, 1312 },
  { 81, 109, 1793 },
  { 109, 81, 1793 },
  { 82, 108, 1001 },
  { 108, 82, 1001 },
  { 108, 80, 7421 },
  { 80, 108, 7421 },
  { 110, 92, 434 },
  { 92, 110, 434 },
  { 92, 79, 3285 },
  { 79, 92, 3285 },
  { 79, 99, 2706 },
  { 99, 79, 2706 },
  { 111, 78, 3052 },
  { 78, 111, 3052 },
  { 77, 111, 2036 },
  { 111, 77, 2036 },
  { 24, 25, 2634 },
  { 25, 24, 2634 },
  { 25, 21, 1832 },
  { 21, 25, 1832 },
  { 33, 112, 14461 },
  { 112, 33, 14461 },
  { 113, 114, 7998 },
  { 114, 113, 7998 },
  { 41, 115, 6937 },
  { 115, 41, 6937 },
  { 32, 116, 47595 },
  { 116, 32, 47595 },
  { 99, 117, 3887 },
  { 117, 99, 3887 },
  { 117, 118, 736 },
  { 118, 117, 736 },
  { 85, 83, 9281 },
  { 83, 85, 9281 },
  { 118, 80, 4823 },
  { 80, 118, 4823 },
  { 77, 119, 22341 },
  { 119, 77, 22341 },
  { 56, 120, 1612 },
  { 120, 56, 1612 },
  { 79, 121, 3258 },
  { 121, 79, 3258 },
  { 52, 57, 25357 },
  { 57, 52, 25357 },
  { 99, 121, 1646 },
  { 121, 99, 1646 },
  { 121, 76, 1359 },
  { 76, 121, 1359 },
  { 37, 27, 3890 },
  { 27, 37, 3890 },
  { 27, 31, 5066 },
  { 31, 27, 5066 },
  { 122, 123, 2556 },
  { 123, 122, 2556 },
  { 90, 122, 947 },
  { 122, 90, 947 },
  { 122, 124, 911 },
  { 124, 122, 911 },
  { 124, 125, 23829 },
  { 125, 124, 23829 },
  { 91, 119, 7911 },
  { 119, 91, 7911 },
};

/* @verifies PPL-SPEC-001056
   @verifies PPL-SPEC-001090
   @verifies PPL-SPEC-001064 */
const mpq_class&
perturbate(unsigned long a) {
  static mpq_class q;
  q = a;
  q = (q*q)/(q-1);
  return q;
}

#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64
/* @verifies PPL-SPEC-001056
   @verifies PPL-SPEC-001090
   @verifies PPL-SPEC-001064 */
template <typename T>
void
add_edges(BD_Shape<T>& bds, const Edge* edges, unsigned n) {
  for (unsigned i = 0; i < n; ++i) {
    const mpq_class& q = perturbate(edges[i].distance);
    Coefficient a;
    a = q.get_den();
    Coefficient b;
    b = q.get_num();

    nout << "a = " << a << "; b = " << b << endl;

    bds.add_constraint(a*Variable(edges[i].from) - a*Variable(edges[i].to)
                      <= b);
  }
}
#endif

/*!
  \brief Check hawaii graph closure contains rational reference.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001064
*/
bool
hawaii_graph_closure_contains_rational_reference() {
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64
  BD_Shape<mpq_class> qbds1(126);
  add_edges(qbds1, hawaii, sizeof(hawaii)/sizeof(Edge));

  TBD_Shape tbds(126);
  add_edges(tbds, hawaii, sizeof(hawaii)/sizeof(Edge));

  BD_Shape<mpq_class> qbds2(tbds);
  if (!qbds2.contains(qbds1))
    return false;

  return true;
#else
  // Preserve the perturbed distances when a numerator exceeds the global
  // Coefficient width. The fixture matrix uses the bound type directly.
  Rational_Reference::Polyhedron graph(126);
  for (const Edge& edge : hawaii)
    graph.add_bound(Variable(edge.from) - Variable(edge.to), LESS_OR_EQUAL,
                    perturbate(edge.distance));

  const auto rational = graph.bd_shape<mpq_class>();
  const auto tested = graph.bd_shape<TBD_Shape::coefficient_type_base>();
  return BD_Shape<mpq_class>(tested).contains(rational);
#endif
}

// Freeze the actual base-format fixture before exact rational reconstruction.
/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001066
*/
template <typename Base, typename Number>
void
fixture_stored_rational(mpq_class& output, const Number& input) {
  if constexpr (std::is_floating_point<Base>::value) {
    const volatile Base stored_value = input.raw_value();
    const Base reloaded_value = stored_value;
    assign_r(output, reloaded_value, ROUND_NOT_NEEDED);
  }
  else
    assign_r(output, input, ROUND_NOT_NEEDED);
}

// Compare stored rows independently of semantic containment. Every newly
// derived row must preserve the literal concrete polyhedron.
/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001066
*/
C_Polyhedron
fixture_table_polyhedron(const BD_Shape_Distance_Oracle::Table& table) {
  Constraint_System rows;
  rows.set_space_dimension(table.dimension);
  const unsigned size = table.dimension + 1;
  for (unsigned i = 0; i < size; ++i)
    for (unsigned j = 0; j < size; ++j) {
      const auto& bound = table.entries[i * size + j];
      if (!bound)
        continue;
      Linear_Expression normal;
      if (j) normal += Variable(j - 1);
      if (i) normal -= Variable(i - 1);
      rows.insert(bound->get_den() * normal <= bound->get_num());
    }
  return C_Polyhedron(rows);
}

/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001066
*/
bool
fixture_rows_tighten(const BD_Shape_Distance_Oracle::Table& first,
                     const BD_Shape_Distance_Oracle::Table& next,
                     bool strict) {
  if (first.dimension != next.dimension || first.marked_empty
      || next.marked_empty || first.entries.size() != next.entries.size())
    return false;
  unsigned changes = 0;
  for (unsigned i = 0; i < first.entries.size(); ++i) {
    if (first.entries[i]
        && (!next.entries[i] || *next.entries[i] > *first.entries[i]))
      return false;
    changes += first.entries[i] != next.entries[i];
  }
  nout << "stored row decreases = " << changes << '\n';
  return (changes != 0) == strict
    && fixture_table_polyhedron(first) == fixture_table_polyhedron(next);
}

/*! @verifies PPL-SPEC-001056 Checks non-idempotent rounded closure through
    stored-row improvements without changing the represented real set.
    @verifies PPL-SPEC-001066 Checks semantic containment in both directions. */
bool
rounded_floyd_closure_can_tighten_on_second_pass() {
  // This test shows that the Floyd-Warshall algorithm does not compute
  // the shortest path closure when using a floating point datatype.
  // In particular, here it is shown that FW is not idempotent.
  typedef TBD_Shape BDS;
  typedef BDS::coefficient_type Coeff;

  Coeff f_1, f_2, f_3, f_1_2, f_1_3;
  assign_r(f_1, 1, ROUND_UP);
  assign_r(f_2, 2, ROUND_DOWN);
  assign_r(f_3, 3, ROUND_DOWN);
  div_assign_r(f_1_2, f_1, f_2, ROUND_UP);
  div_assign_r(f_1_3, f_1, f_3, ROUND_UP);

  nout << "*** Possible up-approximations ***\n";
  nout << "1/2 = " << f_1_2 << "\n";
  nout << "1/3 = " << f_1_3 << "\n";

  mpq_class q_1_2, q_1_3;
  fixture_stored_rational<typename BDS::coefficient_type_base>(q_1_2, f_1_2);
  fixture_stored_rational<typename BDS::coefficient_type_base>(q_1_3, f_1_3);

  nout << "\n*** Corresponding mpq_class values ***\n";
  nout << "up(1/2) = " << q_1_2 << "\n";
  nout << "up(1/3) = " << q_1_3 << "\n\n";

  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  BDS bds1(4);
  Constraint_System cs;
  Coefficient numer, denom;

  numer = q_1_3.get_num();
  denom = q_1_3.get_den();
  cs.insert(denom*A - denom*B >= numer);
  cs.insert(denom*B - denom*C >= -numer);

  numer = q_1_2.get_num();
  denom = q_1_2.get_den();
  cs.insert(denom*C - denom*D >= -numer);

  bds1.add_constraints(cs);

  print_constraints(bds1.constraints(), "*** BEFORE FIRST Floyd-Warshall ***");
  nout << "\n";

  // Force application of Floyd-Warshall.
  bds1.is_empty();
  const auto rows1 = BD_Shape_Distance_Oracle::observe(bds1);

  print_constraints(bds1.constraints(), "*** AFTER FIRST Floyd-Warshall ***");
  nout << "\n";

  // Copy constraints (so that the BDS is marked as not closed)
  // and then force again application of Floyd-Warshall.
  BDS bds2(bds1.constraints());
  bds2.is_empty();
  const auto rows2 = BD_Shape_Distance_Oracle::observe(bds2);

  print_constraints(bds2.constraints(), "*** AFTER SECOND Floyd-Warshall ***");

  bool coefficients_exact = std::numeric_limits<Coeff>::is_exact;
  int coefficients_digits = std::numeric_limits<Coeff>::digits;

  nout << " coefficients_exact = " <<  coefficients_exact << endl;
  nout << "coefficients_digits = " << coefficients_digits << endl;

  bool imprecise_coefficients
    = !coefficients_exact && (coefficients_digits == 24
                              || coefficients_digits == 64);
  bool bds1_contains_bds2 = bds1.contains(bds2);
  bool bds2_contains_bds1 = bds2.contains(bds1);

  nout << " bds1_contains_bds2 = " <<  bds1_contains_bds2 << endl;
  nout << " bds2_contains_bds1 = " <<  bds2_contains_bds1 << endl;

  return bds1_contains_bds2 && bds2_contains_bds1
    && fixture_rows_tighten(rows1, rows2, imprecise_coefficients);
}

/*! @verifies PPL-SPEC-001056 Checks three rounded closure passes using
    base-format fixtures and independently reconstructed literal row sets.
    @verifies PPL-SPEC-001066 Checks semantic containment in both directions. */
bool
rounded_floyd_closure_can_tighten_on_third_pass() {

  // Detect and systematically ignore overflows (which can only be
  // due to configurations using bounded integer coefficients).
  try {

    // This test shows that the Floyd-Warshall algorithm does not compute
    // the shortest path closure when using a floating point datatype.
    // In particular, here it is shown that even two applications of FW
    // are not enough to obtain idempotency.
    typedef TBD_Shape BDS;
    typedef BDS::coefficient_type Coeff;

    // The original graph can close to 187/210, which cannot be exported
    // as a constraint with signed 8-bit coefficients. Exercise the same
    // reconstruction passes with exact dyadic bounds in that profile.
    constexpr bool dyadic_bounds = PPL_COEFFICIENT_BITS == 8;
    const int d3 = dyadic_bounds ? 4 : 3;
    const int d5 = dyadic_bounds ? 8 : 5;
    const int d7 = dyadic_bounds ? 16 : 7;
    Coeff f_1, f_2, f_3, f_5, f_7;
    Coeff f_1_2, f_1_3, f_1_5, f_1_7;
    assign_r(f_1, 1, ROUND_UP);
    assign_r(f_2, 2, ROUND_DOWN);
    assign_r(f_3, d3, ROUND_DOWN);
    assign_r(f_5, d5, ROUND_DOWN);
    assign_r(f_7, d7, ROUND_DOWN);
    div_assign_r(f_1_2, f_1, f_2, ROUND_UP);
    div_assign_r(f_1_3, f_1, f_3, ROUND_UP);
    div_assign_r(f_1_5, f_1, f_5, ROUND_UP);
    div_assign_r(f_1_7, f_1, f_7, ROUND_UP);

    nout << "*** Possible up-approximations ***\n";
    nout << "1/2 = " << f_1_2 << "\n";
    nout << "1/" << d3 << " = " << f_1_3 << "\n";
    nout << "1/" << d5 << " = " << f_1_5 << "\n";
    nout << "1/" << d7 << " = " << f_1_7 << "\n";

    mpq_class q_1_2, q_1_3, q_1_5, q_1_7;
    fixture_stored_rational<typename BDS::coefficient_type_base>(q_1_2, f_1_2);
    fixture_stored_rational<typename BDS::coefficient_type_base>(q_1_3, f_1_3);
    fixture_stored_rational<typename BDS::coefficient_type_base>(q_1_5, f_1_5);
    fixture_stored_rational<typename BDS::coefficient_type_base>(q_1_7, f_1_7);

    nout << "\n*** Corresponding mpq_class values ***\n";
    nout << "1/2 = " << q_1_2 << "\n";
    nout << "1/" << d3 << " = " << q_1_3 << "\n";
    nout << "1/" << d5 << " = " << q_1_5 << "\n";
    nout << "1/" << d7 << " = " << q_1_7 << "\n\n";

    Variable A(0);
    Variable B(1);
    Variable C(2);
    Variable D(3);
    Variable E(4);
    Variable F(5);
    Variable G(6);
    Variable H(7);
    Variable I(8);
    Variable J(9);

    Constraint_System cs;
    Coefficient numer, denom;

    numer = q_1_3.get_num();
    denom = q_1_3.get_den();
    cs.insert(denom*B - denom*A <= -numer);
    cs.insert(denom*C - denom*B <= numer);
    cs.insert(denom*G - denom*F <= -numer);
    cs.insert(denom*H - denom*G <= numer);

    numer = q_1_2.get_num();
    denom = q_1_2.get_den();
    cs.insert(denom*D - denom*C <= numer);

    numer = q_1_5.get_num();
    denom = q_1_5.get_den();
    cs.insert(denom*J - denom*I <= numer);
    cs.insert(denom*E - denom*D <= numer);
    cs.insert(denom*I - denom*H <= numer);

    numer = q_1_7.get_num();
    denom = q_1_7.get_den();
    cs.insert(denom*F - denom*E <= -numer);

    BDS bds1(10);
    bds1.add_constraints(cs);
    print_constraints(bds1.constraints(),
                      "*** BEFORE FIRST Floyd-Warshall ***");
    nout << "\n";

    // Force application of Floyd-Warshall.
    bds1.is_empty();
    const auto rows1 = BD_Shape_Distance_Oracle::observe(bds1);

    print_constraints(bds1.constraints(),
                      "*** AFTER FIRST Floyd-Warshall ***");
    nout << "\n";

    // Copy constraints (so that the BDS is marked as not closed)
    // and then force again application of Floyd-Warshall.
    BDS bds2(bds1.constraints());
    bds2.is_empty();
    const auto rows2 = BD_Shape_Distance_Oracle::observe(bds2);

    print_constraints(bds2.constraints(),
                      "*** AFTER SECOND Floyd-Warshall ***");
    nout << "\n";

    // Copy constraints (so that the BDS is marked as not closed)
    // and then force once again application of Floyd-Warshall.
    BDS bds3(bds2.constraints());
    bds3.is_empty();
    const auto rows3 = BD_Shape_Distance_Oracle::observe(bds3);

    print_constraints(bds2.constraints(),
                      "*** AFTER THIRD Floyd-Warshall ***");
    nout << "\n";


    bool coefficients_exact = std::numeric_limits<Coeff>::is_exact;
    int coefficients_digits = std::numeric_limits<Coeff>::digits;

    nout << " coefficients_exact = " <<  coefficients_exact << endl;
    nout << "coefficients_digits = " << coefficients_digits << endl;

    bool imprecise_coefficients_12
      = !dyadic_bounds && !coefficients_exact;
    // && (coefficients_digits == 24
    //                          || coefficients_digits == 64);

    bool bds1_contains_bds2 = bds1.contains(bds2);
    bool bds2_contains_bds1 = bds2.contains(bds1);

    nout << " bds1_contains_bds2 = " <<  bds1_contains_bds2 << endl;
    nout << " bds2_contains_bds1 = " <<  bds2_contains_bds1 << endl;

    bool ok = bds1_contains_bds2 && bds2_contains_bds1
      && fixture_rows_tighten(rows1, rows2, imprecise_coefficients_12);

    bool imprecise_coefficients_23
      = !dyadic_bounds && !coefficients_exact && coefficients_digits <= 24;

    bool bds2_contains_bds3 = bds2.contains(bds3);
    bool bds3_contains_bds2 = bds3.contains(bds2);

    nout << " bds2_contains_bds3 = " <<  bds2_contains_bds3 << endl;
    nout << " bds3_contains_bds2 = " <<  bds3_contains_bds2 << endl;

    ok &= bds2_contains_bds3 && bds3_contains_bds2
      && fixture_rows_tighten(rows2, rows3, imprecise_coefficients_23);
    return ok;

  }
  catch (const std::overflow_error& e) {
    // Systematically ignore overflows.
    nout << "Ignoring arithmetic overflow: " << e.what() << endl;
    return true;
  }
}

/* @verifies PPL-SPEC-001056
   @verifies PPL-SPEC-001090
   @verifies PPL-SPEC-001064 */
bool
check_rounded_closure_state(const std::array<int, 3>& order,
                            int sign, const Coefficient& k,
                            bool bounded_integer) {
  const Variable A(order[0]), B(order[1]), C(order[2]);
  const Coefficient c_bound = bounded_integer ? k : Coefficient(2);
  const Coefficient difference = bounded_integer ? -k : Coefficient(-k+2);
  Constraint_System original;
  original.insert(sign*C <= c_bound);
  original.insert(sign*(B-A) <= difference);
  original.insert(sign*B >= k);
  const Rational_Reference::Polyhedron reference(original);
  const Linear_Expression objective = sign*(C-A);
  const Coefficient exact = c_bound-k+difference;

  // The original inequalities give sign*A >= k-difference and
  // sign*C <= c_bound, with both endpoints simultaneously attainable.
  Coefficient rn, rd;
  bool attained = false;
  if (!reference.maximize(objective, rn, rd, attained)
      || !attained || rn != exact*rd)
    return false;

  TBD_Shape actual(original);
  if (!actual.OK() || actual.is_empty())
    return false;
  const bool state_ok = actual.OK();
  const Constraint_System full = actual.constraints();
  const bool exact_set = Rational_Reference::Polyhedron(full) == reference;

  // Rounded closure may give conservative bounds for these unit-coefficient
  // objectives. The overload returning a witness solves the exact problem.
  Coefficient n, d, ln, ld, wn, wd;
  bool maximum = false, minimum = false, witness_maximum = false;
  const bool upper = actual.maximize(objective, n, d, maximum);
  const bool lower = actual.minimize(-objective, ln, ld, minimum);
  const bool sound = upper && lower && maximum && minimum && d > 0 && ld > 0
    && n >= exact*d && ln <= -exact*ld;
  Generator witness = point();
  const bool witness_ok = actual.maximize(objective, wn, wd, witness_maximum,
                                          witness)
    && witness_maximum && wn == exact*wd
    && reference.relation_with(witness).implies(Poly_Gen_Relation::subsumes());
  typedef TBD_Shape::coefficient_type Coeff;
  const bool exact_coefficients = std::numeric_limits<Coeff>::is_exact
    && !std::numeric_limits<Coeff>::is_bounded;
  const bool exact_control = !exact_coefficients
    || (upper && lower && n == exact*d && ln == -exact*ld);
  const bool query_state_ok = actual.OK();

  // A fresh approximation pass may tighten cached entries. It must preserve
  // the mathematical set here, and its status must remain legal.
  TBD_Shape rebuilt(full);
  const bool rebuilt_ok = !rebuilt.is_empty() && rebuilt.OK()
    && Rational_Reference::Polyhedron(rebuilt.constraints()) == reference;
  nout << "order=" << order[0] << order[1] << order[2]
       << ", sign=" << sign << ", k=" << k
       << ", state_ok=" << state_ok << ", exact_set=" << exact_set
       << ", sound=" << sound << ", witness_ok=" << witness_ok
       << ", exact_control=" << exact_control
       << ", query_state_ok=" << query_state_ok
       << ", rebuilt_ok=" << rebuilt_ok << '\n';
  return state_ok && exact_set && sound && witness_ok && exact_control
    && query_state_ok && rebuilt_ok;
}

/*!
  \brief Check rounded closure is sound across variable orders.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001064
*/
bool
rounded_closure_is_sound_across_variable_orders() {
  typedef TBD_Shape::coefficient_type Coeff;
  const bool bounded_integer = std::numeric_limits<Coeff>::is_integer
    && std::numeric_limits<Coeff>::is_bounded;
  Coefficient k = 4;
  if (std::numeric_limits<Coefficient>::is_bounded) {
    // Exact witnesses and public input constraints share this coefficient
    // range. Wider profiles retain native overflow and binade magnitudes.
    k = 4;
  }
  else if (bounded_integer) {
    k = 1;
    mul_2exp_assign(k, k, std::numeric_limits<Coeff>::digits - 1);
  }
  else if (!std::numeric_limits<Coeff>::is_exact) {
    k = 1;
    mul_2exp_assign(k, k, std::numeric_limits<Coeff>::digits + 1);
  }

  // Intermediate bounds round at a significand boundary, or overflow for
  // bounded integers. Neither case requires Floyd-Warshall to be idempotent.
  const std::array<std::array<int, 3>, 6> orders
    = {{{0, 1, 2}, {0, 2, 1}, {1, 0, 2},
        {1, 2, 0}, {2, 0, 1}, {2, 1, 0}}};
  bool ok = true;
  for (const auto& order : orders)
    for (int sign = -1; sign <= 1; sign += 2)
      ok = check_rounded_closure_state(order, sign, k, bounded_integer)
        && ok;
  return ok;
}


namespace {
/*!
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001132
*/
TBD_Shape closed_ownership_shape(int upper) {
  const Variable A(0), B(1), C(2);
  TBD_Shape result(4);
  result.add_constraint(C >= 0); result.add_constraint(C <= upper);
  {
    Congruence_System donor;
    donor.insert((A - B == 1)/0); donor.insert((B - C == 2)/0);
    result.add_recycled_congruences(donor);
  }
  return result;
}
/*!
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001132
*/
C_Polyhedron closed_ownership_literal_segment() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron result(4, EMPTY);
  result.add_generator(point(3*A + 2*B)); result.add_generator(point(5*A + 4*B + 2*C));
  result.add_generator(line(D));
  return result;
}
/*!
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001132
*/
bool bd_recycled_equalities_outlive_donors_in_closed_segment() {
  TBD_Shape result = closed_ownership_shape(2);
  // Every represented halfspace is non-strict; its finite intersection is
  // closed. This query/closure is legal before materializing constraints.
  if (!result.is_topologically_closed()) return false;
  result.topological_closure_assign();
  const TBD_Shape owned(result);
  return C_Polyhedron(result.constraints()) == closed_ownership_literal_segment()
    && result == owned && result.hash_code() == owned.hash_code() && result.OK();
}
/*!
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001132
*/
bool bd_recycled_contradiction_and_assignment_keep_closed_empty_states() {
  const Variable A(0), B(1);
  TBD_Shape result = closed_ownership_shape(2);
  const TBD_Shape owned(result);
  {
    Congruence_System donor; donor.insert((A - B == 2)/0);
    result.add_recycled_congruences(donor);
  }
  if (!result.is_topologically_closed()) return false;
  result.topological_closure_assign();
  if (!result.is_empty()) return false;
  const TBD_Shape empty(result);
  result = owned;
  return empty.is_empty() && empty.is_topologically_closed()
    && C_Polyhedron(result.constraints()) == closed_ownership_literal_segment()
    && empty.OK() && result.OK();
}
/*!
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001132
*/
bool bd_recycling_capabilities_and_degenerate_closure_lifetimes() {
  if (TBD_Shape::can_recycle_constraint_systems() || TBD_Shape::can_recycle_congruence_systems()) return false;
  for (dimension_type dim : {dimension_type(0), dimension_type(3)})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      TBD_Shape result(dim, kind); const TBD_Shape before(result);
      result.topological_closure_assign();
      result.topological_closure_assign();
      if (!result.is_topologically_closed() || result != before
          || result.hash_code() != before.hash_code() || !result.OK()) return false;
    }
  return true;
}
/*! @verifies PPL-SPEC-001126 Checks the default widening alias, stable identity, growth enclosure and source preservation. */
bool bd_default_widening_preserves_stable_closed_models_and_growth_soundness() {
  const TBD_Shape old = closed_ownership_shape(2), saved(old);
  TBD_Shape stable(old);
  stable.widening_assign(old);
  if (stable != old || C_Polyhedron(stable.constraints()) != closed_ownership_literal_segment()) return false;
  TBD_Shape growing = closed_ownership_shape(3);
  const TBD_Shape before(growing);
  growing.widening_assign(old);
  // Growth soundness is required here; no unpromised precision equality is
  // imposed on the component's general widening algorithm.
  return growing.contains(before) && growing.contains(old)
    && growing.is_topologically_closed() && old == saved
    && growing.OK() && old.OK();
}
} // namespace

} // namespace

BEGIN_MAIN
  DO_TEST(hawaii_graph_closure_contains_rational_reference);
  DO_TEST_MAY_OVERFLOW_IF_INEXACT(rounded_floyd_closure_can_tighten_on_second_pass, TBD_Shape);
  DO_TEST(rounded_floyd_closure_can_tighten_on_third_pass);
  DO_TEST(rounded_closure_is_sound_across_variable_orders);
  DO_TEST(bd_recycled_equalities_outlive_donors_in_closed_segment);
  DO_TEST(bd_recycled_contradiction_and_assignment_keep_closed_empty_states);
  DO_TEST(bd_recycling_capabilities_and_degenerate_closure_lifetimes);
  DO_TEST(bd_default_widening_preserves_stable_closed_models_and_growth_soundness);
END_MAIN
