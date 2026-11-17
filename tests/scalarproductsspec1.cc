/* Testing Linear_Expression.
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
#include <array>

namespace {

// The four literal products below are 2, 22, 0 and -22:
// c0*d + cA*gA + cB*gB.  Epsilon is not part of that sum.
/*! @verifies PPL-SPEC-000561 Checks exact augmented-row products and
   unchanged sources.
    @verifies PPL-SPEC-000564 Checks literal coefficient sums across
   dense/sparse representations.
*/
bool
reduced_constraint_generator_assignments() {
  const Variable A(0), B(1);

  struct Case {
    int a, b, constant, x, y, divisor, expected;
  };

  const Case cases[] = {{1, 0, 0, 2, 0, 1, 2},
                        {3, -2, 5, 2, -3, 2, 22},
                        {3, 2, 0, 2, -3, 1, 0},
                        {-3, 2, -5, 2, -3, 2, -22}};
  for (const Case& k : cases) {
    for (Representation cr : {DENSE, SPARSE}) {
      for (Representation gr : {DENSE, SPARSE}) {
        const Linear_Expression ce(k.a * A + k.b * B + k.constant, cr);
        Constraint nnc = ce > 0;
        Constraint closed = ce >= 0;
        nnc.set_representation(cr);
        closed.set_representation(cr);
        const Linear_Expression ge(k.x * A + k.y * B, gr);
        Generator closure = closure_point(ge, k.divisor);
        Generator p = point(ge, k.divisor);
        closure.set_representation(gr);
        p.set_representation(gr);
        const Constraint old_nnc(nnc), old_closed(closed);
        const Generator old_closure(closure), old_p(p);
        Coefficient result(17);
        Scalar_Products::reduced_assign(result, nnc, closure);
        if (result != k.expected) {
          return false;
        }
        Scalar_Products::reduced_assign(result, closure, nnc);
        if (result != k.expected) {
          return false;
        }
        // Only the first operand must have an epsilon coordinate.
        Scalar_Products::reduced_assign(result, nnc, p);
        if (result != k.expected) {
          return false;
        }
        Scalar_Products::reduced_assign(result, closure, closed);
        if (result != k.expected || nnc != old_nnc || closed != old_closed ||
            !closure.is_equal_to(old_closure) || !p.is_equal_to(old_p) ||
            nnc.representation() != cr || closed.representation() != cr ||
            closure.representation() != gr || p.representation() != gr ||
            !nnc.OK() || !closed.OK() || !closure.OK() || !p.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000561 Checks exact augmented-row products and
   unchanged sources.
    @verifies PPL-SPEC-000564 Checks literal coefficient sums across
   dense/sparse representations.
*/
bool
reduced_generator_constraint_signs() {
  const Variable A(0), B(1);

  struct Case {
    int a, b, constant, x, y, divisor, expected_sign;
  };

  // These signs follow from the literal products 2, 22, 0 and -22.
  const Case cases[] = {{1, 0, 0, 2, 0, 1, 1},
                        {3, -2, 5, 2, -3, 2, 1},
                        {3, 2, 0, 2, -3, 1, 0},
                        {-3, 2, -5, 2, -3, 2, -1}};
  for (const Case& k : cases) {
    for (Representation gr : {DENSE, SPARSE}) {
      for (Representation cr : {DENSE, SPARSE}) {
        Generator g =
          closure_point(Linear_Expression(k.x * A + k.y * B, gr), k.divisor);
        g.set_representation(gr);
        const Generator old_g(g);
        const Linear_Expression ce(k.a * A + k.b * B + k.constant, cr);
        for (bool strict : {false, true}) {
          Constraint c = strict ? ce > 0 : ce >= 0;
          c.set_representation(cr);
          const Constraint old_c(c);
          if (Scalar_Products::reduced_sign(g, c) != k.expected_sign ||
              c != old_c || !g.is_equal_to(old_g) ||
              c.representation() != cr || g.representation() != gr ||
              !c.OK() || !g.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000561 Checks exact augmented-row products and
   unchanged sources.
    @verifies PPL-SPEC-000563 Checks literal coefficient sums across
   dense/sparse representations.
*/
bool
grid_reduced_visible_coordinates() {
  const Variable A(0), B(1), C(2);

  struct Case {
    int b, c, expected;
  };

  // (3,5).(1,-2)=-7; (3,5).(1,0)=3; (3,5).(1,2)=13.
  // The third visible coordinate contributes 7*11=77, when present.
  const Case cases[] = {{-2, 0, -7},  {0, 0, 3},   {2, 0, 13},
                        {-2, 11, 70}, {0, 11, 80}, {2, 11, 90}};
  for (Representation gr : {DENSE, SPARSE}) {
    for (Representation cr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        Linear_Expression ge(3 * A + 5 * B, gr);
        Linear_Expression ce(A + k.b * B, cr);
        if (k.c != 0) {
          ge += 7 * C;
          ce += k.c * C;
        }
        Grid_Generator g = grid_line(ge);
        Congruence c = (ce %= 0);
        g.set_representation(gr);
        c.set_representation(cr);
        const Grid_Generator old_g(g);
        const Congruence old_c(c);
        Coefficient result(17);
        Scalar_Products::reduced_assign(result, g, c);
        if (result != k.expected || !g.is_equal_to(old_g) || c != old_c ||
            g.representation() != gr || c.representation() != cr || !g.OK() ||
            !c.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000561 Checks exact augmented-row products and
   unchanged sources.
    @verifies PPL-SPEC-000563 Checks literal coefficient sums across
   dense/sparse representations.
*/
bool
grid_reduced_divisor_and_inhomogeneous_terms() {
  const Variable A(0), B(1), C(2);
  for (Representation gr : {DENSE, SPARSE}) {
    for (Representation cr : {DENSE, SPARSE}) {
      for (bool is_point : {false, true}) {
        Grid_Generator g =
          is_point ? grid_point(Linear_Expression(3 * A + 5 * B, gr), 2)
                   : parameter(Linear_Expression(3 * A + 5 * B, gr), 2);
        g.set_representation(gr);
        const Grid_Generator old_g(g);
        for (bool extra_dimension : {false, true}) {
          Linear_Expression ce(A + 2 * B + 7, cr);
          if (extra_dimension) {
            ce += 11 * C;
          }
          Congruence c = (ce %= 0);
          c.set_representation(cr);
          const Congruence old_c(c);
          Coefficient result(17);
          Scalar_Products::reduced_assign(result, g, c);
          // A point has constant coefficient 2: 2*7+3*1+5*2=27.
          // A parameter has constant coefficient zero: 0*7+3*1+5*2=13.
          // Its hidden divisor 2 never pairs with the extra C coefficient.
          const int expected = is_point ? 27 : 13;
          if (result != expected || !g.is_equal_to(old_g) || c != old_c ||
              g.divisor() != 2 || g.coefficient(A) != 3 ||
              g.coefficient(B) != 5 || c.inhomogeneous_term() != 7 ||
              g.representation() != gr || c.representation() != cr ||
              !g.OK() || !c.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000561 Checks exact augmented-row products and
   unchanged sources.
    @verifies PPL-SPEC-000563 Checks literal coefficient sums across
   dense/sparse representations.
*/
bool
grid_reduced_zero_dimensional_constant() {
  for (Representation gr : {DENSE, SPARSE}) {
    for (Representation cr : {DENSE, SPARSE}) {
      for (bool is_point : {false, true}) {
        Grid_Generator g =
          is_point ? grid_point(Linear_Expression(Coefficient(0), gr), 2)
                   : parameter(Linear_Expression(Coefficient(0), gr), 2);
        g.set_representation(gr);
        Congruence c = (Linear_Expression(Coefficient(7), cr) %= 0);
        c.set_representation(cr);
        const Grid_Generator old_g(g);
        const Congruence old_c(c);
        Coefficient result(17);
        Scalar_Products::reduced_assign(result, g, c);
        // The origin point is normalized to constant coefficient 1,
        // so its product is 1*7.  The zero parameter has constant zero;
        // its hidden divisor 2 must not enter the product.
        const int expected = is_point ? 7 : 0;
        const int divisor = is_point ? 1 : 2;
        if (result != expected || g.divisor() != divisor ||
            g.space_dimension() != 0 || c.space_dimension() != 0 ||
            c.inhomogeneous_term() != 7 || !g.is_equal_to(old_g) ||
            c != old_c || g.representation() != gr ||
            c.representation() != cr || !g.OK() || !c.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

// The homogeneous product omits the constant and any hidden divisor.
// These literals are 3*2-2*(-3)=12, 3*2+2*(-3)=0 and -3*2+2*(-3)=-12.
/*! @verifies PPL-SPEC-000561 Checks exact augmented-row products and
   unchanged sources.
    @verifies PPL-SPEC-000565 Checks literal coefficient sums across
   dense/sparse representations.
*/
bool
homogeneous_grid_congruence_products() {
  const Variable A(0), B(1), C(2);

  struct Case {
    int a, b, expected;
  };

  const Case cases[] = {{3, -2, 12}, {3, 2, 0}, {-3, 2, -12}};
  for (Representation gr : {DENSE, SPARSE}) {
    for (Representation cr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        for (bool is_point : {false, true}) {
          Grid_Generator g =
            is_point ? grid_point(Linear_Expression(2 * A - 3 * B, gr), 5)
                     : parameter(Linear_Expression(2 * A - 3 * B, gr), 5);
          g.set_representation(gr);
          Congruence c =
            (Linear_Expression(k.a * A + k.b * B + 7 + 11 * C, cr) %= 0);
          c.set_representation(cr);
          const Grid_Generator old_g(g);
          const Congruence old_c(c);
          Coefficient result(17);
          Scalar_Products::homogeneous_assign(result, g, c);
          if (result != k.expected || !g.is_equal_to(old_g) || c != old_c ||
              g.representation() != gr || c.representation() != cr ||
              !g.OK() || !c.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000561 Checks exact augmented-row products and
   unchanged sources.
    @verifies PPL-SPEC-000565 Checks literal coefficient sums across
   dense/sparse representations.
*/
bool
homogeneous_grid_constraint_products_and_signs() {
  const Variable A(0), B(1), C(2);

  struct Case {
    int a, b, expected, expected_sign;
  };

  const Case cases[] = {{3, -2, 12, 1}, {3, 2, 0, 0}, {-3, 2, -12, -1}};
  for (Representation gr : {DENSE, SPARSE}) {
    for (Representation cr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        Grid_Generator g =
          grid_point(Linear_Expression(2 * A - 3 * B, gr), 5);
        g.set_representation(gr);
        const Grid_Generator old_g(g);
        const Linear_Expression ce(k.a * A + k.b * B + 7 + 11 * C, cr);
        for (bool strict : {false, true}) {
          Constraint c = strict ? ce > 0 : ce >= 0;
          c.set_representation(cr);
          const Constraint old_c(c);
          Coefficient result(17);
          Scalar_Products::homogeneous_assign(result, g, c);
          if (result != k.expected ||
              Scalar_Products::homogeneous_sign(g, c) != k.expected_sign ||
              !g.is_equal_to(old_g) || c != old_c ||
              g.representation() != gr || c.representation() != cr ||
              !g.OK() || !c.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000561 Checks exact augmented-row products and
   unchanged sources.
    @verifies PPL-SPEC-000566 Checks literal coefficient sums across
   dense/sparse representations.
*/
bool
topology_adjusted_scalar_product_signs() {
  const Variable A(0), B(1);

  struct Case {
    int a, b, constant, expected;
  };

  const Case cases[] = {{3, -2, 5, 1}, {3, 2, 0, 0}, {-3, 2, -5, -1}};
  for (Representation cr : {DENSE, SPARSE}) {
    for (Representation gr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        const Linear_Expression ce(k.a * A + k.b * B + k.constant, cr);
        for (bool strict : {false, true}) {
          Constraint c = strict ? ce > 0 : ce >= 0;
          c.set_representation(cr);
          const Constraint old_c(c);
          for (bool closure : {false, true}) {
            Generator g =
              closure ? closure_point(Linear_Expression(2 * A - 3 * B, gr), 2)
                      : point(Linear_Expression(2 * A - 3 * B, gr), 2);
            g.set_representation(gr);
            const Generator old_g(g);
            const Topology_Adjusted_Scalar_Product_Sign c_sign(c), g_sign(g);
            if (c_sign(c, g) != k.expected || g_sign(g, c) != k.expected ||
                c != old_c || !g.is_equal_to(old_g) ||
                c.representation() != cr || g.representation() != gr ||
                !c.OK() || !g.OK()) {
              return false;
            }
          }
        }
      }
    }
  }
  // A Generator_System containing a closure point gives its point NNC
  // topology as well.  The topology-adjusted product discards epsilon,
  // so the point at A=1 satisfies A>0 with positive reduced product.
  for (Representation rep : {DENSE, SPARSE}) {
    Generator_System gs;
    gs.insert(closure_point(Linear_Expression(A, rep)));
    gs.insert(point(Linear_Expression(A, rep)));
    const Constraint c = Linear_Expression(A, rep) > 0;
    bool found_point = false;
    for (const Generator& g : gs) {
      if (g.is_point()) {
        const Topology_Adjusted_Scalar_Product_Sign c_sign(c), g_sign(g);
        const Constraint old_c(c);
        const Generator old_g(g);
        Coefficient full(17), reduced(17);
        Scalar_Products::assign(full, c, g);
        if (full != 0 || c_sign(c, g) != 1 || g_sign(g, c) != 1 ||
            g.coefficient(A) != 1 || g.divisor() != 1) {
          return false;
        }
        // Both rows have nonzero epsilon: its product is -1.  Each typed
        // reduced overload must omit it and retain the literal product 1.
        Scalar_Products::reduced_assign(reduced, c, g);
        if (reduced != 1) {
          return false;
        }
        Scalar_Products::reduced_assign(reduced, g, c);
        if (reduced != 1 || Scalar_Products::reduced_sign(c, g) != 1 ||
            Scalar_Products::reduced_sign(g, c) != 1 || c != old_c ||
            !g.is_equal_to(old_g)) {
          return false;
        }
        found_point = true;
      }
    }
    if (!found_point || !gs.OK() || !c.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000561 Checks exact augmented-row products and
   unchanged sources.
    @verifies PPL-SPEC-000562 Checks literal coefficient sums across
   dense/sparse representations.
*/
bool
full_expression_scalar_products_and_ranges() {
  const Variable A(0), B(1), C(2);

  struct Case {
    int a, b, constant, expected, homogeneous;
  };

  const Case cases[] = {
    {3, -2, 5, 22, 12}, {3, 2, 0, 0, 0}, {-3, 2, -5, -22, -12}};
  for (Representation xr : {DENSE, SPARSE}) {
    for (Representation yr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        const Linear_Expression x(k.a * A + k.b * B + k.constant, xr);
        const Linear_Expression y(2 * A - 3 * B + 2 + 11 * C, yr);
        const Linear_Expression old_x(x), old_y(y);
        Coefficient result(17);
        Scalar_Products::assign(result, x, y);
        if (result != k.expected) {
          return false;
        }
        Scalar_Products::homogeneous_assign(result, x, y);
        if (result != k.homogeneous ||
            Scalar_Products::homogeneous_sign(x, y) != (k.homogeneous > 0 ? 1
                                                        : k.homogeneous < 0
                                                          ? -1
                                                          : 0) ||
            Scalar_Products::sign(x, y) != (k.expected > 0   ? 1
                                            : k.expected < 0 ? -1
                                                             : 0) ||
            x.representation() != xr || y.representation() != yr ||
            !x.is_equal_to(old_x) || !y.is_equal_to(old_y) || !x.OK() ||
            !y.OK()) {
          return false;
        }
      }
#ifdef PPL_GMP_INTEGERS
      // With N=2^65, the product (N,-1).(N,1) is 2^130-1.
      const Coefficient n("36893488147419103232");
      const Linear_Expression x(n * A - B, xr), y(n * A + B, yr);
      Coefficient result(17);
      Scalar_Products::assign(result, x, y);
      if (result != Coefficient("1361129467683753853853498429727072845823")) {
        return false;
      }
#endif // defined(PPL_GMP_INTEGERS)
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000561 Checks exact augmented-row products and
   unchanged sources.
    @verifies PPL-SPEC-000563 Checks literal coefficient sums across
   dense/sparse representations.
*/
bool
full_constraint_grid_products() {
  const Variable A(0), B(1);

  struct Case {
    int a, b, constant, expected;
  };

  // The Grid point is (2,-3)/2: its homogeneous row is (2,2,-3,0).
  const Case cases[] = {{3, -2, 5, 22}, {3, 2, 0, 0}, {-3, 2, -5, -22}};
  for (Representation cr : {DENSE, SPARSE}) {
    for (Representation gr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        Constraint c =
          Linear_Expression(k.a * A + k.b * B + k.constant, cr) >= 0;
        c.set_representation(cr);
        Grid_Generator g =
          grid_point(Linear_Expression(2 * A - 3 * B, gr), 2);
        g.set_representation(gr);
        const Constraint old_c(c);
        const Grid_Generator old_g(g);
        Coefficient result(17);
        Scalar_Products::assign(result, c, g);
        if (result != k.expected ||
            Scalar_Products::sign(c, g) != (k.expected > 0   ? 1
                                            : k.expected < 0 ? -1
                                                             : 0) ||
            c != old_c || !g.is_equal_to(old_g) || c.representation() != cr ||
            g.representation() != gr || !c.OK() || !g.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000561 Checks exact augmented-row products and
   unchanged sources.
    @verifies PPL-SPEC-000565 Checks literal coefficient sums across
   dense/sparse representations.
*/
bool
homogeneous_expression_generator_products() {
  const Variable A(0), B(1), C(2);

  struct Case {
    int a, b, expected;
  };

  const Case cases[] = {{3, -2, 12}, {3, 2, 0}, {-3, 2, -12}};
  for (Representation er : {DENSE, SPARSE}) {
    for (Representation gr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        const Linear_Expression e(k.a * A + k.b * B + 7, er);
        const Linear_Expression old_e(e);
        for (bool closure : {false, true}) {
          Generator g =
            closure ? closure_point(
                        Linear_Expression(2 * A - 3 * B + 11 * C, gr), 5)
                    : point(Linear_Expression(2 * A - 3 * B + 11 * C, gr), 5);
          g.set_representation(gr);
          const Generator old_g(g);
          Coefficient result(17);
          Scalar_Products::homogeneous_assign(result, e, g);
          if (result != k.expected ||
              Scalar_Products::homogeneous_sign(e, g) != (k.expected > 0 ? 1
                                                          : k.expected < 0
                                                            ? -1
                                                            : 0) ||
              !e.is_equal_to(old_e) || !g.is_equal_to(old_g) ||
              e.representation() != er || g.representation() != gr ||
              !e.OK() || !g.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000562 Checks zero dimensions, raw expression aliases
   and full products in both typed orders.
    @verifies PPL-SPEC-000564 Checks raw reduced expression assignment, signs
   and aliases.
    @verifies PPL-SPEC-000565 Checks zero-dimensional homogeneous sums and raw
   aliases.
*/
bool
expression_aliases_and_typed_full_orders() {
  const Variable A(0);
  for (Representation xr : {DENSE, SPARSE}) {
    const Linear_Expression x(3 * A + 7, xr), zero_dim(Coefficient(7), xr);
    Coefficient product(17);
    Scalar_Products::assign(product, x, x);
    if (product != 58 || Scalar_Products::sign(x, x) != 1) {
      return false;
    }
    Scalar_Products::reduced_assign(product, x, x);
    if (product != 49 || Scalar_Products::reduced_sign(x, x) != 1) {
      return false;
    }
    Scalar_Products::homogeneous_assign(product, x, x);
    if (product != 9 || Scalar_Products::homogeneous_sign(x, x) != 1) {
      return false;
    }
    Scalar_Products::assign(product, zero_dim, zero_dim);
    if (product != 49) {
      return false;
    }
    Scalar_Products::homogeneous_assign(product, zero_dim, x);
    if (product != 0 || Scalar_Products::homogeneous_sign(zero_dim, x) != 0) {
      return false;
    }
    for (Representation yr : {DENSE, SPARSE}) {
      for (int constant : {-5, 0, 5}) {
        const Linear_Expression y(2 * A + constant, yr);
        Scalar_Products::reduced_assign(product, x, y);
        const int expected = 7 * constant;
        if (product != expected ||
            Scalar_Products::reduced_sign(x, y) != (expected > 0   ? 1
                                                    : expected < 0 ? -1
                                                                   : 0)) {
          return false;
        }
      }
      Constraint c = Linear_Expression(3 * A + 5, xr) >= 0;
      c.set_representation(xr);
      Generator g = point(Linear_Expression(2 * A, yr), 3);
      g.set_representation(yr);
      Scalar_Products::assign(product, c, g);
      if (product != 21 || Scalar_Products::sign(c, g) != 1) {
        return false;
      }
      Scalar_Products::assign(product, g, c);
      if (product != 21 || Scalar_Products::sign(g, c) != 1) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000563 Checks both congruence/grid argument orders,
   modulus independence and final slot semantics.
    @verifies PPL-SPEC-000565 Checks homogeneous expression/grid-generator
   overloads and signs.
*/
bool
grid_full_orders_and_expression_homogeneous() {
  const Variable A(0), B(1), C(2);
  for (Representation er : {DENSE, SPARSE}) {
    for (Representation gr : {DENSE, SPARSE}) {
      for (bool is_point : {false, true}) {
        Grid_Generator gg =
          is_point ? grid_point(Linear_Expression(2 * A - 3 * B, gr), 5)
                   : parameter(Linear_Expression(2 * A - 3 * B, gr), 5);
        gg.set_representation(gr);
        const Linear_Expression e(3 * A - 2 * B + 7, er);
        Coefficient product(17);
        Scalar_Products::homogeneous_assign(product, e, gg);
        if (product != 12 || Scalar_Products::homogeneous_sign(e, gg) != 1) {
          return false;
        }
        for (int modulus : {0, 7, 11}) {
          Congruence cg = (e %= 0) / modulus;
          cg.set_representation(er);
          Scalar_Products::assign(product, gg, cg);
          const int expected = is_point ? 47 : 12;
          if (product != expected) {
            return false;
          }
          Scalar_Products::assign(product, cg, gg);
          if (product != expected) {
            return false;
          }
          Scalar_Products::reduced_assign(product, gg, cg);
          if (product != expected) {
            return false;
          }
        }
        Congruence larger =
          (Linear_Expression(3 * A - 2 * B + 7 + 11 * C, er) %= 0);
        Scalar_Products::assign(product, gg, larger);
        if (product != (is_point ? 47 : 12)) {
          return false;
        }
        // Full stored-row pairing includes the aligned final slots. The
        // strict constraint's epsilon -1 pairs with a parameter's divisor5.
        Constraint strict = e > 0;
        strict.set_representation(er);
        Scalar_Products::assign(product, strict, gg);
        const int expected_full = is_point ? 47 : 7;
        if (product != expected_full ||
            Scalar_Products::sign(strict, gg) != 1) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000566 Checks selector copies, source destruction and
 * reuse on different compatible pairs.
 */
bool
selector_source_lifetime_and_reuse() {
  const Variable A(0), B(1);
  for (Representation rep : {DENSE, SPARSE}) {
    for (bool nnc : {false, true}) {
      const auto by_constraint = [&]() {
        const Linear_Expression e(A + 1, rep);
        const Constraint source = nnc ? e > 0 : e >= 0;
        return Topology_Adjusted_Scalar_Product_Sign(source);
      }();
      const auto by_generator = [&]() {
        const Linear_Expression e(A, rep);
        const Generator source = nnc ? closure_point(e) : point(e);
        return Topology_Adjusted_Scalar_Product_Sign(source);
      }();
      const auto copied_constraint(by_constraint),
        copied_generator(by_generator);
      for (int constant : {-3, -2, 5}) {
        const Linear_Expression e(A + constant, rep);
        const Constraint c = nnc ? e > 0 : e >= 0;
        const Generator g = nnc ? closure_point(Linear_Expression(2 * A, rep))
                                : point(Linear_Expression(2 * A, rep));
        const int expected = constant + 2;
        const int sign = expected > 0 ? 1 : expected < 0 ? -1 : 0;
        if (copied_constraint(c, g) != sign ||
            copied_generator(g, c) != sign) {
          return false;
        }
        // Distinct larger second operands retain the same visible prefix.
        const Generator larger_g =
          nnc ? closure_point(Linear_Expression(2 * A + 9 * B, rep))
              : point(Linear_Expression(2 * A + 9 * B, rep));
        const Constraint larger_c = nnc ? e + 11 * B > 0 : e + 11 * B >= 0;
        if (by_constraint(c, larger_g) != sign ||
            by_generator(g, larger_c) != sign) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000567
*/
template <typename Left_Row, typename Right_Row>
bool
coefficient_ranges() {
  const std::array<int, 5> xs{{5, 2, 0, -3, 4}}, ys{{-2, 7, 11, 0, -1}};
  Linear_Expression_Impl<Left_Row> x;
  Linear_Expression_Impl<Right_Row> y;
  x.set_space_dimension(4);
  y.set_space_dimension(4);
  for (dimension_type i = 0; i != 5; ++i) {
    x.set(i, Coefficient(xs[i]));
    y.set(i, Coefficient(ys[i]));
  }
  const Linear_Expression_Interface& left = x;
  const Linear_Expression_Interface& right = y;
  for (dimension_type first = 0; first <= 5; ++first) {
    for (dimension_type end = first; end <= 5; ++end) {
      int expected = 0, self_expected = 0;
      for (dimension_type i = first; i != end; ++i) {
        expected += xs[i] * ys[i];
        self_expected += xs[i] * xs[i];
      }
      Coefficient value(17);
      left.scalar_product_assign(value, right, first, end);
      if (value != expected || left.scalar_product_sign(right, first, end) !=
                                 (expected > 0   ? 1
                                  : expected < 0 ? -1
                                                 : 0)) {
        return false;
      }
      left.scalar_product_assign(value, left, first, end);
      if (value != self_expected ||
          left.scalar_product_sign(left, first, end) !=
            (self_expected > 0 ? 1 : 0)) {
        return false;
      }
      for (dimension_type i = 0; i != 5; ++i) {
        if (x.get(i) != xs[i] || y.get(i) != ys[i]) {
          return false;
        }
      }
    }
  }
  return x.OK() && y.OK();
}

/*! @verifies PPL-SPEC-000567 Checks every half-open coefficient range, all
 * representation pairs, empty ranges, aliases, exact signs and unchanged
 * operands. */
bool
expression_coefficient_ranges() {
  return coefficient_ranges<Dense_Row, Dense_Row>() &&
         coefficient_ranges<Dense_Row, Sparse_Row>() &&
         coefficient_ranges<Sparse_Row, Dense_Row>() &&
         coefficient_ranges<Sparse_Row, Sparse_Row>();
}

/*! @verifies PPL-SPEC-000565 Checks an expression coordinate paired with the
 * complete second row's hidden grid/epsilon slot. */
bool
expression_pairs_final_descriptor_slot() {
  const Variable A(0), B(1), C(2);
  for (Representation er : {DENSE, SPARSE}) {
    const Linear_Expression e(3 * A - 2 * B + 11 * C + 7, er);
    for (Representation gr : {DENSE, SPARSE}) {
      for (bool is_point : {false, true}) {
        Grid_Generator gg =
          is_point ? grid_point(Linear_Expression(2 * A - 3 * B, gr), 5)
                   : parameter(Linear_Expression(2 * A - 3 * B, gr), 5);
        gg.set_representation(gr);
        Coefficient result(17);
        Scalar_Products::homogeneous_assign(result, e, gg);
        const int expected = is_point ? 12 : 67;
        if (result != expected ||
            Scalar_Products::homogeneous_sign(e, gg) != 1) {
          return false;
        }
      }
      Generator_System gs(gr);
      gs.insert(closure_point(Linear_Expression(2 * A - 3 * B, gr), 5));
      gs.insert(point(Linear_Expression(2 * A - 3 * B, gr), 5));
      const Generator closure =
        closure_point(Linear_Expression(2 * A - 3 * B, gr), 5);
      Coefficient closure_product(17);
      Scalar_Products::homogeneous_assign(closure_product, e, closure);
      if (closure_product != 12) {
        return false;
      }
      bool found_point = false;
      for (const Generator& g : gs) {
        if (!g.is_point()) {
          continue;
        }
        Coefficient result(17);
        Scalar_Products::homogeneous_assign(result, e, g);
        const int expected = g.is_point() ? 67 : 12;
        if (result != expected ||
            Scalar_Products::homogeneous_sign(e, g) != 1) {
          return false;
        }
        found_point = found_point || g.is_point();
      }
      if (!found_point || !gs.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000562 Checks first-row truncation with unequal stored
 * lengths in both typed full assignment/sign orders. */
bool
typed_full_products_with_unequal_rows() {
  const Variable A(0), B(1);
  for (Representation cr : {DENSE, SPARSE}) {
    for (Representation gr : {DENSE, SPARSE}) {
      Constraint short_c = Linear_Expression(A - 2, cr) >= 0;
      Constraint long_c = Linear_Expression(A + 4 * B - 2, cr) >= 0;
      short_c.set_representation(cr);
      long_c.set_representation(cr);
      Generator short_g = point(Linear_Expression(3 * A, gr), 5);
      Generator long_g = point(Linear_Expression(3 * A + 4 * B, gr), 5);
      short_g.set_representation(gr);
      long_g.set_representation(gr);
      // Both admitted prefixes give (-2)*5 + 1*3 = -7. The extra
      // second-operand B coefficient is outside the first row.
      Coefficient result(17);
      Scalar_Products::assign(result, short_c, long_g);
      if (result != -7 || Scalar_Products::sign(short_c, long_g) != -1) {
        return false;
      }
      Scalar_Products::assign(result, short_g, long_c);
      if (result != -7 || Scalar_Products::sign(short_g, long_c) != -1 ||
          short_c.space_dimension() != 1 || short_g.space_dimension() != 1 ||
          long_c.space_dimension() != 2 || long_g.space_dimension() != 2 ||
          long_c.coefficient(B) != 4 || long_g.coefficient(B) != 4 ||
          !short_c.OK() || !long_c.OK() || !short_g.OK() || !long_g.OK()) {
        return false;
      }
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-000561
    @verifies PPL-SPEC-000562 Checks exact cancellation before coefficient
    admission, exact signs outside the stored range and unchanged sources. */
bool
wide_products_cancel_before_assignment_and_sign() {
  unsigned bits = 64;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  bits = PPL_COEFFICIENT_BITS;
#endif
  Coefficient k(1);
  for (unsigned i = 0; i < bits - 2; ++i) k *= 2;
  const Variable x(0), y(3);
  for (Representation left : {DENSE, SPARSE}) {
    for (Representation right : {DENSE, SPARSE}) {
      const Linear_Expression a(k*x + k*y + 1, left);
      for (int constant : {-1, 0, 1}) {
        const Linear_Expression b(k*x - k*y + constant, right);
        const Linear_Expression old_a(a), old_b(b);
        Coefficient value(17);
        // The two coordinate products cancel exactly, even when each one
        // exceeds both the configured coefficient and an int64_t carrier.
        Scalar_Products::assign(value, a, b);
        if (value != constant || Scalar_Products::sign(a, b) != constant
            || !a.is_equal_to(old_a) || !b.is_equal_to(old_b) || !a.OK() || !b.OK()
            || a.representation() != left || b.representation() != right)
          return false;
      }
      const Linear_Expression positive(k*x + k*y, right);
      const Linear_Expression negative(-k*x - k*y, right);
      if (Scalar_Products::sign(a, positive) != 1
          || Scalar_Products::sign(a, negative) != -1)
        return false;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
      bool overflow = false;
      try {
        Coefficient value;
        Scalar_Products::assign(value, a, positive);
      }
      catch (const std::overflow_error&) { overflow = true; }
      if (!overflow) return false;
#endif
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(wide_products_cancel_before_assignment_and_sign);
DO_TEST(reduced_constraint_generator_assignments);
DO_TEST(reduced_generator_constraint_signs);
DO_TEST(grid_reduced_visible_coordinates);
DO_TEST(grid_reduced_divisor_and_inhomogeneous_terms);
DO_TEST(grid_reduced_zero_dimensional_constant);
DO_TEST(homogeneous_grid_congruence_products);
DO_TEST(homogeneous_grid_constraint_products_and_signs);
DO_TEST(topology_adjusted_scalar_product_signs);
DO_TEST(full_expression_scalar_products_and_ranges);
DO_TEST(full_constraint_grid_products);
DO_TEST(homogeneous_expression_generator_products);
DO_TEST(typed_full_products_with_unequal_rows);
DO_TEST(expression_pairs_final_descriptor_slot);
DO_TEST(expression_coefficient_ranges);
DO_TEST(expression_aliases_and_typed_full_orders);
DO_TEST(grid_full_orders_and_expression_homogeneous);
DO_TEST(selector_source_lifetime_and_reuse);
END_MAIN
