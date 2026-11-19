/* Test approximate_partition().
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
#include <utility>
#include <initializer_list>

/*!
 * @verifies PPL-SPEC-001430
 */
static bool
periodic_subgrid_has_finite_approximate_partition() {
  Variable x(0);
  Variable y(1);

  Grid p(2);
  p.add_congruence(x %= 0);

  using namespace IO_Operators;
  nout << "p = " << p << endl;

  Grid q(2);
  q.add_congruence((x %= 4) / 9);

  nout << "q = " << q << endl;

  bool finite_partition;

  std::pair<Grid, Pointset_Powerset<Grid> >
    result = approximate_partition(p, q, finite_partition);

  nout << "*** q partition ***" << endl;
  nout << "  === p inters q === " << endl << "  " << result.first << endl;
  nout << "  ===    rest    === " << endl << "  " << result.second << endl;

  if (!finite_partition)
    return false;

  result = approximate_partition(q, p, finite_partition);

  nout << "*** p partition ***" << endl;
  nout << "  === q inters p === " << endl << "  " << result.first << endl;
  nout << "  ===    rest    === " << endl << "  " << result.second << endl;

  return finite_partition;
}

/*!
 * @verifies PPL-SPEC-001430
 */
static bool
mixed_integral_coordinate_partition_preserves_remainder() {
  Variable x(0);
  Variable y(1);

  Grid p(2);
  p.add_congruence(x %= 0);

  print_congruences(p, "*** p ***");

  Grid q(2);
  q.add_congruence((x %= 0) / 2);
  q.add_congruence((y %= 0) / 1);

  print_congruences(q, "*** q ***");

  bool finite_partition;

  std::pair<Grid, Pointset_Powerset<Grid> >
    result = approximate_partition(q, p, finite_partition);

  print_congruences(result.first,
                    "*** result.first ***");

  print_congruences(result.second,
                    "*** result.second ***");

  if (finite_partition)
    return false;

  Grid known_gr(p);

  Pointset_Powerset<Grid>::iterator i = (result.second).begin();

return i->pointset() == known_gr;
}

/*!
 * @verifies PPL-SPEC-001430
 */
static bool
nonfinite_partition_still_intersects_all_equalities() {
  Grid p(2);
  p.add_constraint(Variable(0) == 1);
  p.add_constraint(Variable(1) == 2);
  const Grid q(2);
  bool finite_partition;

  // Partitioning the universe by the first equality is already nonfinite.
  // The second equality must nevertheless occur in the intersection.
  const std::pair<Grid, Pointset_Powerset<Grid> > result
    = approximate_partition(p, q, finite_partition);
  return !finite_partition
    && result.first == p
    && result.second.size() == 1
    && result.second.begin()->pointset() == q;
}

/*!
 * @verifies PPL-SPEC-001430
 */
static bool
later_disjoint_equality_finishes_approximate_partition() {
  Grid p(2);
  p.add_constraint(Variable(0) == 1);
  p.add_constraint(Variable(1) == 2);
  Grid q(2);
  q.add_constraint(Variable(1) == 3);
  bool finite_partition;

  // The first equality alone requires a nonfinite partition, but the
  // remaining equality makes the inputs disjoint: q is the whole rest.
  const std::pair<Grid, Pointset_Powerset<Grid> > result
    = approximate_partition(p, q, finite_partition);
  return finite_partition
    && result.first.is_empty()
    && result.second.size() == 1
    && result.second.begin()->pointset() == q;
}

// Compare with literal cosets and check the partition contract independently.
/* @verifies PPL-SPEC-001430 */
static bool
check_literal_partition(const Grid& cut, const Grid& source,
                        const Grid& expected_intersection,
                        const Pointset_Powerset<Grid>& expected_rest,
                        std::initializer_list<Grid_Generator> witnesses) {
  const Grid saved_cut(cut);
  const Grid saved_source(source);
  bool finite_partition = false;
  const std::pair<Grid, Pointset_Powerset<Grid> > result
    = approximate_partition(cut, source, finite_partition);
  bool disjoint = true;
  bool within_source = source.contains(result.first);
  for (Pointset_Powerset<Grid>::const_iterator i = result.second.begin(),
         end = result.second.end(); i != end; ++i) {
    within_source = source.contains(i->pointset()) && within_source;
    disjoint = i->pointset().is_disjoint_from(cut) && disjoint;
    Pointset_Powerset<Grid>::const_iterator j = i;
    for (++j; j != end; ++j)
      disjoint = i->pointset().is_disjoint_from(j->pointset()) && disjoint;
  }

  // These checks use individual Grid containment, without repartitioning.
  bool witnesses_ok = true;
  for (const Grid_Generator& point_generator : witnesses) {
    Grid point(source.space_dimension(), EMPTY);
    point.add_grid_generator(point_generator);
    bool in_actual_rest = false;
    for (const auto& disjunct : std::as_const(result.second))
      in_actual_rest = disjunct.pointset().contains(point) || in_actual_rest;
    bool in_literal_rest = false;
    for (const auto& disjunct : std::as_const(expected_rest))
      in_literal_rest = disjunct.pointset().contains(point) || in_literal_rest;
    witnesses_ok = !point.is_empty() && source.contains(point)
      && cut.is_disjoint_from(point) && in_actual_rest && in_literal_rest
      && witnesses_ok;
  }

  const bool ok = finite_partition && result.first == expected_intersection
    && result.second.geometrically_equals(expected_rest)
    && disjoint && within_source && witnesses_ok
    && cut == saved_cut && source == saved_source
    && result.first.OK() && result.second.OK() && cut.OK() && source.OK();
  print_congruences(result.first, "*** literal coset intersection ***");
  print_congruences(result.second, "*** literal complementary cosets ***");
  return ok;
}

// Split 1/2+Z into its three residues modulo 3.
/*!
  \brief Check fractional three coset partition.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001430
*/
static bool
fractional_three_coset_partition() {
  Variable A(0);

  Grid source(1);
  source.add_congruence((2*A %= 1) / 2);
  Grid cut(1);
  cut.add_congruence((2*A %= 1) / 6);
  Grid expected(1, EMPTY);
  expected.add_grid_generator(grid_point(A, 2));
  expected.add_grid_generator(parameter(3*A));

  Grid first_rest(1, EMPTY);
  first_rest.add_grid_generator(grid_point(3*A, 2));
  first_rest.add_grid_generator(parameter(3*A));
  Grid second_rest(1, EMPTY);
  second_rest.add_grid_generator(grid_point(5*A, 2));
  second_rest.add_grid_generator(parameter(3*A));
  Pointset_Powerset<Grid> rest(1, EMPTY);
  rest.add_disjunct(first_rest);
  rest.add_disjunct(second_rest);

  return check_literal_partition(cut, source, expected, rest,
    {grid_point(3*A, 2), grid_point(5*A, 2),
     grid_point(-3*A, 2), grid_point(9*A, 2),
     grid_point(-A, 2), grid_point(11*A, 2)});
}

// Complementary parity classes retain the affine relation and free C axis.
/*!
  \brief Check correlated fractional coset partition.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001430
*/
static bool
correlated_fractional_coset_partition() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid source(3);
  source.add_congruence((2*A %= 1) / 2);
  source.add_constraint(3*B - 3*A == 1);
  Grid cut(3);
  cut.add_congruence((2*A %= 1) / 4);
  cut.add_constraint(3*B - 3*A == 1);
  Grid expected(3, EMPTY);
  expected.add_grid_generator(grid_point(3*A + 5*B, 6));
  expected.add_grid_generator(parameter(2*A + 2*B));
  expected.add_grid_generator(grid_line(C));

  Grid remaining(3, EMPTY);
  remaining.add_grid_generator(grid_point(9*A + 11*B, 6));
  remaining.add_grid_generator(parameter(2*A + 2*B));
  remaining.add_grid_generator(grid_line(C));
  Pointset_Powerset<Grid> rest(3, EMPTY);
  rest.add_disjunct(remaining);

  return check_literal_partition(cut, source, expected, rest,
    {grid_point(9*A + 11*B, 6),
     grid_point(9*A + 11*B + 6*C, 6),
     grid_point(9*A + 11*B - 6*C, 6),
     grid_point(-3*A - B, 6), grid_point(21*A + 23*B, 6)});
}

// Two independent parity cuts have index 4 in the original rational lattice.
/*!
  \brief Check independent fractional coset partition.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001430
*/
static bool
independent_fractional_coset_partition() {
  Variable A(0);
  Variable B(1);

  Grid source(2);
  source.add_congruence((2*A %= 1) / 2);
  source.add_congruence((3*B %= 1) / 3);
  Grid cut(2);
  cut.add_congruence((2*A %= 1) / 4);
  cut.add_congruence((3*B %= 1) / 6);
  Grid expected(2, EMPTY);
  expected.add_grid_generator(grid_point(3*A + 2*B, 6));
  expected.add_grid_generator(parameter(2*A));
  expected.add_grid_generator(parameter(2*B));

  // First exclude odd A indices, then odd B indices with an even A index.
  Grid odd_a(2, EMPTY);
  odd_a.add_grid_generator(grid_point(9*A + 2*B, 6));
  odd_a.add_grid_generator(parameter(2*A));
  odd_a.add_grid_generator(parameter(B));
  Grid even_a_odd_b(2, EMPTY);
  even_a_odd_b.add_grid_generator(grid_point(3*A + 8*B, 6));
  even_a_odd_b.add_grid_generator(parameter(2*A));
  even_a_odd_b.add_grid_generator(parameter(2*B));
  Pointset_Powerset<Grid> rest(2, EMPTY);
  rest.add_disjunct(odd_a);
  rest.add_disjunct(even_a_odd_b);

  return check_literal_partition(cut, source, expected, rest,
    {grid_point(9*A + 2*B, 6), grid_point(3*A + 8*B, 6),
     grid_point(-3*A + 2*B, 6), grid_point(3*A - 4*B, 6),
     grid_point(9*A + 8*B, 6), grid_point(-3*A - 4*B, 6)});
}
// Even and odd cosets are disjoint before any explicit emptiness query.
// The entire odd source is therefore the finite complementary partition.
/*!
  \brief Check disjoint parity partition retains the whole source.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001430
*/
static bool
disjoint_parity_partition_retains_the_whole_source() {
  const Variable A(0);
  Grid cut(1), source(1);
  cut.add_congruence((A %= 0) / 2);
  source.add_congruence((A %= 1) / 2);
  const Grid intersection(1, EMPTY);
  const Pointset_Powerset<Grid> rest(source);
  return check_literal_partition(cut, source, intersection, rest,
    {grid_point(A), grid_point(-A), grid_point(3*A)});
}

// 2+4Z intersected with 2+6Z is 2+12Z. Within the source, the other
// two residues are 6+12Z and 10+12Z; this uses non-coprime moduli.
/*!
  \brief Check noncoprime periods partition by literal crt cosets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001430
*/
static bool
noncoprime_periods_partition_by_literal_crt_cosets() {
  const Variable A(0);
  Grid source(1), cut(1);
  source.add_congruence((A %= 2) / 4);
  cut.add_congruence((A %= 2) / 6);
  Grid intersection(1, EMPTY);
  intersection.add_grid_generator(grid_point(2*A));
  intersection.add_grid_generator(parameter(12*A));
  Grid first_rest(1, EMPTY), second_rest(1, EMPTY);
  first_rest.add_grid_generator(grid_point(6*A));
  first_rest.add_grid_generator(parameter(12*A));
  second_rest.add_grid_generator(grid_point(10*A));
  second_rest.add_grid_generator(parameter(12*A));
  Pointset_Powerset<Grid> rest(first_rest);
  rest.add_disjunct(second_rest);
  return check_literal_partition(cut, source, intersection, rest,
    {grid_point(6*A), grid_point(10*A), grid_point(-6*A), grid_point(-2*A)});
}

/*!
  \brief Check empty and universe partition operands preserve a rational
  lattice.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001430
*/
static bool
empty_and_universe_partition_operands_preserve_a_rational_lattice() {
  const Variable A(0), B(1);
  Grid source(2, EMPTY);
  source.add_grid_generator(grid_point(A + 2*B, 2));
  source.add_grid_generator(parameter(2*A + 4*B));
  const Grid empty(2, EMPTY), universe(2);
  const Pointset_Powerset<Grid> no_rest(2, EMPTY), whole_rest(source);
  return check_literal_partition(empty, source, empty, whole_rest,
                                 {grid_point(A + 2*B, 2)})
    && check_literal_partition(source, empty, empty, no_rest, {})
    && check_literal_partition(universe, source, source, no_rest, {});
}

// On B=2A+1, integrality of A leaves exactly (k,2k+1), k in Z.
// No finite union of grids can represent the continuous line minus that
// lattice. The documented nonfinite result may retain the whole source.
/*!
 * @verifies PPL-SPEC-001430
 */
static bool
continuous_affine_line_has_a_nonfinite_discrete_partition() {
  const Variable A(0), B(1);
  Grid source(2), cut(2);
  source.add_constraint(B - 2*A == 1);
  cut.add_congruence((A %= 0) / 1);
  const Grid saved_source(source), saved_cut(cut);
  Grid intersection(2, EMPTY);
  intersection.add_grid_generator(grid_point(B));
  intersection.add_grid_generator(parameter(A + 2*B));
  bool finite = true;
  const std::pair<Grid, Pointset_Powerset<Grid> > result
    = approximate_partition(cut, source, finite);
  Grid fractional_point(2, EMPTY);
  fractional_point.add_grid_generator(grid_point(A + 4*B, 2));
  Grid integral_point(2, EMPTY);
  integral_point.add_grid_generator(grid_point(B));
  return !finite && result.first == intersection && result.second.size() == 1
    && result.second.begin()->pointset() == source
    && source.contains(fractional_point)
    && result.first.is_disjoint_from(fractional_point)
    && result.first.contains(integral_point)
    && source == saved_source && cut == saved_cut
    && result.first.OK() && result.second.OK() && source.OK() && cut.OK();
}

BEGIN_MAIN
  DO_TEST(periodic_subgrid_has_finite_approximate_partition);
  DO_TEST(mixed_integral_coordinate_partition_preserves_remainder);
  DO_TEST(nonfinite_partition_still_intersects_all_equalities);
  DO_TEST(later_disjoint_equality_finishes_approximate_partition);
  DO_TEST(fractional_three_coset_partition);
  DO_TEST(correlated_fractional_coset_partition);
  DO_TEST(independent_fractional_coset_partition);
  DO_TEST(disjoint_parity_partition_retains_the_whole_source);
  DO_TEST(noncoprime_periods_partition_by_literal_crt_cosets);
  DO_TEST(empty_and_universe_partition_operands_preserve_a_rational_lattice);
  DO_TEST(continuous_affine_line_has_a_nonfinite_discrete_partition);
END_MAIN
