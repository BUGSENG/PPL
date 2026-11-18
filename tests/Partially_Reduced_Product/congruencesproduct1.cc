/* Test Partially_Reduced_Product<>:: Congruences_Reduction()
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

using namespace Parma_Polyhedra_Library::IO_Operators;

/*!
  @verifies PPL-SPEC-001440
*/
typedef NNC_Polyhedron Poly;

#ifdef REVERSED_TESTS
/*!
  @verifies PPL-SPEC-001440
*/
typedef Domain_Product<Grid, Poly>::Congruences_Product CGProduct;
#else
/*!
  @verifies PPL-SPEC-001440
*/
typedef Domain_Product<Poly, Grid>::Congruences_Product CGProduct;
#endif
namespace {

// Check the documented reduction result against independent domain
// elements, without reducing another product to obtain the oracle.
/*!
  @verifies PPL-SPEC-001440
*/
bool
check_components(const CGProduct& cgp,
                 const Poly& known_poly, const Grid& known_grid) {
#ifdef REVERSED_TESTS
  const Poly& poly = cgp.domain2();
  const Grid& grid = cgp.domain1();
#else
  const Poly& poly = cgp.domain1();
  const Grid& grid = cgp.domain2();
#endif
  print_constraints(poly, "*** reduced polyhedron ***");
  print_congruences(grid, "*** reduced grid ***");
  return cgp.OK() && poly == known_poly && grid == known_grid;
}

// Congruences_Reduction with non-strict constraints and
// equality found. Positive coefficients.
/*!
  @verifies PPL-SPEC-001440
*/
bool
congruence_reduction_finds_unique_positive_bounded_residue() {
  Variable A(0);
  Variable B(1);

  CGProduct cgp(2);
  Constraint_System cs;
  cs.insert(3*A >= 7);
  cs.insert(3*A <= 16);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  CGProduct known_cgp(2);

  known_cgp.refine_with_constraint(A == 4);
  known_cgp.refine_with_congruence((A %= 0)/ 2);

  bool ok = cgp.OK();

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = ok && cgp == known_cgp;
    print_congruences(cgp, "*** after known_cgp check: cgp congruences ***");
    print_constraints(cgp, "*** after known_cgp check: cgp constraints ***");
  }

  return ok;
}

// Congruences_Reduction with non-strict constraints and
// equality found. Negative coefficients.
/*!
  @verifies PPL-SPEC-001440
*/
bool
congruence_reduction_finds_unique_negative_bounded_residue() {
  Variable A(0);
  Variable B(1);

  CGProduct cgp(2);
  Constraint_System cs;
  cs.insert(3*A >= -10);
  cs.insert(2*A <= -3);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  CGProduct known_cgp(2);

  known_cgp.refine_with_constraint(A == -2);
  known_cgp.refine_with_congruence((A %= 0)/ 2);

  bool ok = cgp.OK();

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = ok && cgp == known_cgp;

    print_congruences(cgp, "*** after known_cgp check: cgp congruences ***");
    print_constraints(cgp, "*** after known_cgp check: cgp constraints ***");
  }

  return ok;
}

// Congruences_Reduction with non-strict constraints and
// equality found.
/*!
  @verifies PPL-SPEC-001440
*/
bool
congruence_reduction_finds_unique_closed_interval_residue() {
  Variable A(0);
  Variable B(1);

  CGProduct cgp(2);
  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A <= 3);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  CGProduct known_cgp(2);

  known_cgp.refine_with_constraints(cs);
  known_cgp.refine_with_congruence((A %= 0)/ 2);

  bool ok = cgp.OK();

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = ok && cgp == known_cgp;

    print_congruences(cgp, "*** after known_cgp check: cgp congruences ***");
    print_constraints(cgp, "*** after known_cgp check: cgp constraints ***");
  }

  return ok;
}

// Congruences_Reduction with strict lower bound and an equality
// is found.
/*!
  @verifies PPL-SPEC-001440
*/
bool
congruence_reduction_uses_strict_lower_endpoint() {
  Variable A(0);
  Variable B(1);

  CGProduct cgp(2);
  Constraint_System cs;
  cs.insert(A > 0);
  cs.insert(A <= 3);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  CGProduct known_cgp(2);

  known_cgp.refine_with_constraint(A == 2);

  bool ok = cgp.OK();

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = ok && cgp == known_cgp;

    print_congruences(cgp, "*** after known_cgp check: cgp congruences ***");
    print_constraints(cgp, "*** after known_cgp check: cgp constraints ***");
  }

  return ok;
}

// Congruences_Reduction with strict upper bound and an equality
// is found.
/*!
  @verifies PPL-SPEC-001440
*/
bool
congruence_reduction_uses_strict_upper_endpoint() {
  Variable A(0);
  Variable B(1);

  CGProduct cgp(2);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A < 3);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  CGProduct known_cgp(2);

  known_cgp.refine_with_constraint(A == 2);

  bool ok = cgp.OK();

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = ok && cgp == known_cgp;

    print_congruences(cgp, "*** after known_cgp check: cgp congruences ***");
    print_constraints(cgp, "*** after known_cgp check: cgp constraints ***");
  }

  return ok;
}

// Congruences_Reduction where emptiness is found.
/*!
  @verifies PPL-SPEC-001440
*/
bool
congruence_reduction_detects_interval_without_grid_point() {
  Variable A(0);
  Variable B(1);

  CGProduct cgp(2);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A < 2);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  CGProduct known_cgp(2, EMPTY);

  bool ok = cgp.OK();

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = cgp == known_cgp;

    print_congruences(cgp, "*** after known_cgp check: cgp congruences ***");
    print_constraints(cgp, "*** after known_cgp check: cgp constraints ***");
  }

  return ok;
}

// Congruences_Reduction that calls constraints()
// and hence reduce().
/*!
  @verifies PPL-SPEC-001440
*/
bool
constraint_query_triggers_congruence_product_reduction() {
  Variable A(0);

  CGProduct cgp(1);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A <= 2);
  cgp.refine_with_constraints(cs);
  cgp.refine_with_congruence((A %= 0)/ 2);

  bool ok = cgp.OK();

  Constraint_System cs1 = cgp.constraints();

  CGProduct known_cgp(1);
  known_cgp.refine_with_constraints(cs1);

  print_congruences(cgp, "*** after ok check: cgp congruences ***");
  print_constraints(cgp, "*** after ok check: cgp constraints ***");

  if (ok) {
    ok = (cgp == known_cgp);
    print_constraints(cgp,
                      "*** after known_cgp check: cgp constraints ***");
    print_congruences(cgp,
                      "*** after known_cgp check: cgp congruences ***");
    if (!ok) {
      print_constraints(known_cgp,
                        "*** known_cgp constraints ***");
      print_congruences(known_cgp,
                        "*** known_cgp congruences ***");
    }
  }

  return ok;
}

// A congruence denotes the hyperplanes A = 1 + 3*k for integral k
// (BagnaraDHMZ05TR, Section 2.3).  Neither adjacent hyperplane meets
// this open interval, so both product components must become empty.
/*!
  @verifies PPL-SPEC-001440
*/
bool
open_interval_between_adjacent_grid_planes_is_empty() {
  Variable A(0);
  CGProduct cgp(1);
  cgp.refine_with_constraint(A > -2);
  cgp.refine_with_constraint(A < 1);
  cgp.refine_with_congruence((A %= 1) / 3);

  const Poly known_poly(1, EMPTY);
  const Grid known_grid(1, EMPTY);
  return check_components(cgp, known_poly, known_grid);
}

// Of the three hyperplanes at -2, 1 and 4, the strict bounds exclude
// exactly the two endpoints.  The reduction must share A = 1 with
// both components, including when their order is reversed.
/*!
  @verifies PPL-SPEC-001440
*/
bool
open_endpoints_leave_unique_grid_hyperplane() {
  Variable A(0);
  CGProduct cgp(1);
  cgp.refine_with_constraint(A > -2);
  cgp.refine_with_constraint(A < 4);
  cgp.refine_with_congruence((A %= 1) / 3);

  Poly known_poly(1);
  known_poly.add_constraint(A == 1);
  Grid known_grid(1);
  known_grid.add_congruence((A == 1) / 0);
  return check_components(cgp, known_poly, known_grid);
}

// Closing the same endpoints admits three hyperplanes.  Congruences
// reduction must then retain the interval and the original grid;
// it must not select a single plane or replace the grid by an equality.
/*!
  @verifies PPL-SPEC-001440
*/
bool
closed_endpoints_retain_multiple_grid_hyperplanes() {
  Variable A(0);
  CGProduct cgp(1);
  cgp.refine_with_constraint(A >= -2);
  cgp.refine_with_constraint(A <= 4);
  cgp.refine_with_congruence((A %= 1) / 3);

  Poly known_poly(1);
  known_poly.add_constraint(A >= -2);
  known_poly.add_constraint(A <= 4);
  Grid known_grid(1);
  known_grid.add_congruence((A %= 1) / 3);
  return check_components(cgp, known_poly, known_grid);
}

// Rational grid points must not be rounded to integers: the solutions
// are A = (1 + 3*k)/2, and only 1/2 lies strictly between -1 and 2.
/*!
  @verifies PPL-SPEC-001440
*/
bool
rational_unique_residue_is_not_rounded_to_integer() {
  Variable A(0);
  CGProduct cgp(1);
  cgp.refine_with_constraint(A > -1);
  cgp.refine_with_constraint(A < 2);
  cgp.refine_with_congruence((2*A %= 1) / 3);

  Poly known_poly(1);
  known_poly.add_constraint(2*A == 1);
  Grid known_grid(1);
  known_grid.add_congruence((2*A == 1) / 0);
  return check_components(cgp, known_poly, known_grid);
}

// A half-open interval of width twice the modulus retains two grid
// hyperplanes: {-2,1} in [-2,4), or {1,4} in (-2,4].  Neither case
// justifies replacing the congruence by a single equality.
/*!
  @verifies PPL-SPEC-001440
*/
bool
one_open_endpoint_retains_two_grid_hyperplanes() {
  Variable A(0);
  for (unsigned lower_open = 0; lower_open != 2; ++lower_open) {
    const Constraint lower = lower_open ? A > -2 : A >= -2;
    const Constraint upper = lower_open ? A <= 4 : A < 4;
    CGProduct cgp(1);
    cgp.refine_with_constraint(lower);
    cgp.refine_with_constraint(upper);
    cgp.refine_with_congruence((A %= 1) / 3);

    Poly known_poly(1);
    known_poly.add_constraint(lower);
    known_poly.add_constraint(upper);
    Grid known_grid(1);
    known_grid.add_congruence((A %= 1) / 3);
    if (!check_components(cgp, known_poly, known_grid)) {
      return false;
    }
  }
  return true;
}

// A one-sided bound leaves infinitely many of the planes A = 1+3*k.
// Congruences reduction must retain both components, including when
// maximization succeeds but minimization is unbounded.
/*!
  @verifies PPL-SPEC-001440
*/
bool
one_sided_interval_retains_infinite_grid_hyperplanes() {
  Variable A(0);
  for (unsigned upper_bound = 0; upper_bound != 2; ++upper_bound) {
    const Constraint bound = upper_bound ? A <= 4 : A >= -2;
    CGProduct cgp(1);
    cgp.refine_with_constraint(bound);
    cgp.refine_with_congruence((A %= 1) / 3);

    Poly known_poly(1);
    known_poly.add_constraint(bound);
    Grid known_grid(1);
    known_grid.add_congruence((A %= 1) / 3);
    if (!check_components(cgp, known_poly, known_grid)) {
      return false;
    }
  }
  return true;
}

// Two affine congruences have a common plane exactly when a residue in
// [0,lcm(m,n)) satisfies both. The interval below spans several full
// periods, so it cannot make a consistent residue class empty or unique.
/*!
  @verifies PPL-SPEC-001440
*/
bool
check_affine_congruence_compatibility_table(bool sheared) {
  const Variable A(0), B(1);
  const Linear_Expression e = sheared ? 2*A - 3*B : A + 2*B;
  for (int first_modulus : { 2, 3, 4, 5 }) {
    for (int second_modulus : { 2, 3, 4, 5 }) {
      int period = first_modulus;
      while (period % second_modulus != 0) {
        period += first_modulus;
      }
      for (int first_residue = -2; first_residue <= 2; ++first_residue) {
        for (int second_residue = -2; second_residue <= 2;
             ++second_residue) {
          int residue = 0;
          unsigned matches = 0;
          for (int candidate = 0; candidate != period; ++candidate) {
            if ((candidate - first_residue) % first_modulus == 0
                && (candidate - second_residue) % second_modulus == 0) {
              residue = candidate;
              ++matches;
            }
          }
          // Any two simultaneous residues differ by both moduli and hence
          // by their least common multiple. This enumeration has at most one.
          if (matches > 1) {
            return false;
          }
          CGProduct product(2);
          product.refine_with_constraint(e >= -2*period);
          product.refine_with_constraint(e <= 2*period);
          product.refine_with_congruence((e %= first_residue) / first_modulus);
          product.refine_with_congruence((e %= second_residue)
                                        / second_modulus);
          Poly expected_poly(2, matches == 0 ? EMPTY : UNIVERSE);
          Grid expected_grid(2, matches == 0 ? EMPTY : UNIVERSE);
          if (matches != 0) {
            expected_poly.add_constraint(e >= -2*period);
            expected_poly.add_constraint(e <= 2*period);
            expected_grid.add_congruence((e %= residue) / period);
          }
#ifdef REVERSED_TESTS
          const Poly& poly = product.domain2();
          const Grid& grid = product.domain1();
#else
          const Poly& poly = product.domain1();
          const Grid& grid = product.domain2();
#endif
          if (!product.OK() || poly != expected_poly || grid != expected_grid) {
            nout << "affine congruence compatibility: sheared=" << sheared
                 << " first=" << first_residue << " modulo " << first_modulus
                 << " second=" << second_residue << " modulo "
                 << second_modulus << " matches=" << matches << std::endl;
            print_constraints(poly, "*** actual strip ***");
            print_constraints(expected_poly, "*** independent strip ***");
            print_congruences(grid, "*** actual grid ***");
            print_congruences(expected_grid, "*** enumerated residue grid ***");
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001440
*/
bool
affine_congruence_compatibility_matches_complete_residue_table() {
  return check_affine_congruence_compatibility_table(false);
}

/*!
  @verifies PPL-SPEC-001440
*/
bool
signed_shear_congruence_compatibility_matches_complete_residue_table() {
  return check_affine_congruence_compatibility_table(true);
}

// Opposed bounds are inconsistent when the lower value is greater, or
// equal with either endpoint open. A proper affine congruence alone is
// nonempty, so emptiness originates in the polyhedral component here.
/*!
  @verifies PPL-SPEC-001440
*/
bool
incompatible_affine_bounds_smash_a_nonempty_congruence_grid() {
  const Variable A(0), B(1);
  for (bool sheared : { false, true }) {
    const Linear_Expression e = sheared ? 2*A - 3*B : A + 2*B;
    for (int cutoff : { -3, 0, 5 }) {
      for (int gap : { 0, 1 }) {
        for (bool lower_open : { false, true }) {
          for (bool upper_open : { false, true }) {
            if (gap == 0 && !lower_open && !upper_open) {
              continue;
            }
            for (int modulus : { 2, 3 }) {
              CGProduct product(2);
              product.refine_with_congruence((e %= 1) / modulus);
              product.refine_with_constraint(lower_open ? 2*e > cutoff
                                                       : 2*e >= cutoff);
              product.refine_with_constraint(upper_open ? 2*e < cutoff - gap
                                                       : 2*e <= cutoff - gap);
              const bool empty = product.domain1().is_empty()
                && product.domain2().is_empty() && product.is_empty()
                && product.OK();
              if (!empty) {
                nout << "incompatible affine bounds: sheared=" << sheared
                     << " cutoff=" << cutoff << " gap=" << gap
                     << " lower_open=" << lower_open
                     << " upper_open=" << upper_open
                     << " modulus=" << modulus << std::endl;
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(congruence_reduction_finds_unique_positive_bounded_residue);
  DO_TEST(congruence_reduction_finds_unique_negative_bounded_residue);
  DO_TEST(congruence_reduction_finds_unique_closed_interval_residue);
  DO_TEST(congruence_reduction_uses_strict_lower_endpoint);
  DO_TEST(congruence_reduction_uses_strict_upper_endpoint);
  DO_TEST(congruence_reduction_detects_interval_without_grid_point);
  DO_TEST(constraint_query_triggers_congruence_product_reduction);
  DO_TEST(open_interval_between_adjacent_grid_planes_is_empty);
  DO_TEST(open_endpoints_leave_unique_grid_hyperplane);
  DO_TEST(closed_endpoints_retain_multiple_grid_hyperplanes);
  DO_TEST(rational_unique_residue_is_not_rounded_to_integer);
  DO_TEST(one_open_endpoint_retains_two_grid_hyperplanes);
  DO_TEST(one_sided_interval_retains_infinite_grid_hyperplanes);
  DO_TEST(affine_congruence_compatibility_matches_complete_residue_table);
  DO_TEST(signed_shear_congruence_compatibility_matches_complete_residue_table);
  DO_TEST(incompatible_affine_bounds_smash_a_nonempty_congruence_grid);
END_MAIN
