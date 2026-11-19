/* Test Polyhedron::concatenate_assign().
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

/*!
 * @verifies PPL-SPEC-001355
 */
bool
concatenate_independent_constraint_cones() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);
  Constraint_System cs1;
  cs1.insert(x >= 0);
  cs1.insert(y >= 0);
  cs1.insert(x - y >= 0);
  C_Polyhedron ph(cs1);

  print_constraints(ph, "*** ph before ***");

  Constraint_System cs2;
  cs2.insert(x >= 1);
  cs2.insert(y >= 1);
  cs2.insert(x - y >= -1);
  C_Polyhedron qh(cs2);

  C_Polyhedron copy_ph = ph;

  ph.concatenate_assign(qh);

  copy_ph.add_space_dimensions_and_embed(2);
  copy_ph.add_constraint(z >= 1);
  copy_ph.add_constraint(w >= 1);
  copy_ph.add_constraint(z - w >= -1);

  bool ok = (ph == copy_ph);

  print_constraints(ph, "*** concatenate_assign ***");
  print_constraints(copy_ph, "*** embed + renaming + insert ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001355
 */
bool
concatenate_empty_left_factor() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2, EMPTY);

  print_constraints(ph, "*** ph ***");

  Constraint_System cs;
  cs.insert(x >= y);
  cs.insert(x >= 2);
  C_Polyhedron qh(cs);

  print_constraints(qh, "*** qh ***");

  ph.concatenate_assign(qh);

  C_Polyhedron known_result(4, EMPTY);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after concatenate_assign(qh) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001355
 */
bool
zero_dimensional_universe_is_left_product_identity() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph;

  print_constraints(ph, "*** ph ***");

  Constraint_System cs;
  cs.insert(x - 3 >= y);
  cs.insert(y >= 0);
  C_Polyhedron qh(cs);

  print_constraints(qh, "*** qh ***");

  ph.concatenate_assign(qh);

  bool ok = (ph == qh);

  print_constraints(ph, "*** after concatenate_assign(qh) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001355
 */
bool
concatenate_generator_square_and_segment() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(point(2*A));
  gs1.insert(point(2*B));
  gs1.insert(point(2*A + 2*B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point(2*A));
  gs2.insert(point(2*A + 3*B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.concatenate_assign(ph2);

  C_Polyhedron known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B <= 2);
  known_result.add_constraint(C == 2);
  known_result.add_constraint(D >= 0);
  known_result.add_constraint(D <= 3);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after concatenate_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001355
 */
bool
zero_dimensional_universe_is_right_product_identity() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(B >= 0);
  ph1.add_constraint(A - B >= 0);

  C_Polyhedron ph2;

  C_Polyhedron known_result(ph1);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.concatenate_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.concatenate_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001355
 */
bool
concatenate_pending_constraint_factors() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(1);
  ph1.generators();
  ph1.add_constraint(A >= 0);

  C_Polyhedron ph2(1);
  ph2.generators();
  ph2.add_constraint(A == 2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.concatenate_assign(ph2);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B == 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.concatenate_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001355
 */
bool
concatenate_pending_generator_factors() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(1, EMPTY);
  ph1.add_generator(point());
  ph1.constraints();
  ph1.add_generator(ray(A));

  C_Polyhedron ph2(1, EMPTY);
  ph2.add_generator(point(2*A));
  ph2.constraints();

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.concatenate_assign(ph2);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B == 2);

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** after ph1.concatenate_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001355
 */
bool
concatenate_redundant_vertices_with_fixed_coordinate() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(1);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(-A >= -2);
  ph1.generators();
  ph1.add_generator(point(0*A));
  ph1.add_generator(point(2*A));

  C_Polyhedron ph2(1, EMPTY);
  ph2.add_generator(point(10*A));

  print_constraints(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.concatenate_assign(ph2);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(-A >= -2);
  known_result.add_constraint(B == 10);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.concatenate_assign(ph2) ***");

  return ok;
}

// Products are checked against literal block constraints. Copies used for
// comparison do not force the actual operands into the same cached state.
/*!
 * @verifies PPL-SPEC-001355
 */
template<typename PH>
bool check_product(const char* label, PH& left, const PH& right,
                   const PH& expected) {
  const PH donor(right);
  left.concatenate_assign(right);
  const bool first = left == expected && right == donor && left.OK() && right.OK();
  // Traverse both descriptions after adding the independent block, then
  // rebuild from each one. This checks the saturation bookkeeping indirectly.
  const PH constraints_copy(left.constraints());
  const PH generators_copy(left.generators());
  const bool descriptions = constraints_copy == expected
    && generators_copy == expected && left.OK();
  nout << label << ": geometry=" << first
       << ", descriptions=" << descriptions << '\n';
  return first && descriptions;
}

/*!
  @verifies PPL-SPEC-001355
*/
bool
product_pending_constraints() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron left(2);
  left.add_constraint(A >= 0);
  left.add_constraint(B >= 0);
  left.add_constraint(A+B <= 3);
  left.minimized_generators();
  left.add_constraint(A <= 2);
  C_Polyhedron right(1);
  right.add_constraint(A >= 2);
  right.add_constraint(A <= 4);
  right.minimized_generators();
  right.add_constraint(A >= 3);
  C_Polyhedron expected(3);
  expected.add_constraint(A >= 0);
  expected.add_constraint(B >= 0);
  expected.add_constraint(A+B <= 3);
  expected.add_constraint(A <= 2);
  expected.add_constraint(C >= 3);
  expected.add_constraint(C <= 4);
  return check_product("pending constraints product", left, right, expected);
}

/*!
  @verifies PPL-SPEC-001355
*/
bool
product_pending_generators() {
  const Variable A(0), B(1), C(2);
  Generator_System lg;
  lg.insert(point());
  lg.insert(point(3*A));
  lg.insert(point(3*B));
  C_Polyhedron left(lg);
  left.minimized_constraints();
  left.add_generator(point(4*A));
  Generator_System rg;
  rg.insert(point(2*A));
  C_Polyhedron right(rg);
  right.minimized_constraints();
  right.add_generator(ray(A));
  C_Polyhedron expected(3);
  expected.add_constraint(A >= 0);
  expected.add_constraint(B >= 0);
  expected.add_constraint(3*A+4*B <= 12);
  expected.add_constraint(C >= 2);
  // The new left vertex extends the triangle to intercepts4 and3;
  // the right pending ray independently extends [2] to[2,+infinity).
  return check_product("pending generators product", left, right, expected);
}

/*!
  @verifies PPL-SPEC-001355
*/
bool
product_mixed_cached_descriptions() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (bool from_generators : {false, true}) {
    Generator_System lg;
    lg.insert(point());
    lg.insert(ray(A));
    lg.insert(line(B));
    C_Polyhedron left = from_generators ? C_Polyhedron(lg) : C_Polyhedron(2);
    if (!from_generators)
      left.add_constraint(A >= 0);
    if (from_generators)
      left.minimized_constraints();
    else
      left.minimized_generators();
    C_Polyhedron right(1);
    right.add_constraint(A == 7);
    if (from_generators)
      right.minimized_generators();
    else
      right.minimized_constraints();
    C_Polyhedron expected(3);
    expected.add_constraint(A >= 0);
    expected.add_constraint(C == 7);
    ok = check_product("mixed descriptions product", left, right, expected)
      && ok;
    // Projection of the newly appended block recovers the original halfspace;
    // the pre-existing B line must remain unconstrained.
    left.remove_space_dimensions(Variables_Set(C));
    C_Polyhedron projected(2);
    projected.add_constraint(A >= 0);
    ok = left == projected && left.OK() && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001355
*/
bool
product_open_endpoints() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (bool from_generators : {false, true}) {
    Generator_System lg;
    lg.insert(closure_point(B));
    lg.insert(closure_point(2*A+B));
    lg.insert(point(A+B));
    Generator_System rg;
    rg.insert(point(3*A));
    rg.insert(closure_point(5*A));
    NNC_Polyhedron left = from_generators ? NNC_Polyhedron(lg) : NNC_Polyhedron(2);
    NNC_Polyhedron right = from_generators ? NNC_Polyhedron(rg) : NNC_Polyhedron(1);
    if (!from_generators) {
      left.add_constraint(A > 0);
      left.add_constraint(A < 2);
      left.add_constraint(B == 1);
      right.add_constraint(A >= 3);
      right.add_constraint(A < 5);
      left.minimized_generators();
    }
    else {
      left.minimized_constraints();
      right.minimized_constraints();
    }
    NNC_Polyhedron expected(3);
    expected.add_constraint(A > 0);
    expected.add_constraint(A < 2);
    expected.add_constraint(B == 1);
    expected.add_constraint(C >= 3);
    expected.add_constraint(C < 5);
    ok = check_product("open endpoint product", left, right, expected) && ok;
    Coefficient n, d;
    bool included = true;
    ok = left.maximize(A, n, d, included) && n == 2*d && !included && ok;
    ok = left.minimize(C, n, d, included) && n == 3*d && included && ok;
    ok = left.maximize(C, n, d, included) && n == 5*d && !included && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001355
*/
bool
product_closure_face_with_free_line() {
  const Variable A(0), B(1), C(2), D(3);
  Generator_System lg;
  lg.insert(closure_point());
  lg.insert(closure_point(2*A));
  lg.insert(closure_point(2*B));
  lg.insert(point(A+B, 2));
  NNC_Polyhedron left(lg);
  left.minimized_constraints();
  Generator_System rg;
  rg.insert(point(3*A));
  rg.insert(line(B));
  NNC_Polyhedron right(rg);
  right.minimized_constraints();
  NNC_Polyhedron expected(4);
  expected.add_constraint(A > 0);
  expected.add_constraint(B > 0);
  expected.add_constraint(A+B < 2);
  expected.add_constraint(C == 3);
  // An interior point plus all closure vertices describes the open triangle.
  // D is an independent line; it must not close the triangle's excluded faces.
  bool ok = check_product("closure faces with free line", left, right, expected);
  ok = !left.relation_with(point(3*C)).implies(Poly_Gen_Relation::subsumes())
    && left.relation_with(point(A+B+6*C, 2))
          .implies(Poly_Gen_Relation::subsumes()) && ok;
  return ok;
}

/*!
  @verifies PPL-SPEC-001355
*/
bool
product_sequential_blocks() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron left(1);
  left.add_constraint(A >= -1);
  left.add_constraint(A <= 2);
  left.minimized_generators();
  C_Polyhedron middle(2);
  middle.add_constraint(A-B == 3);
  middle.add_constraint(B >= 0);
  middle.minimized_generators();
  C_Polyhedron last(1);
  last.add_constraint(A == -2);
  last.minimized_generators();
  C_Polyhedron expected_middle(3);
  expected_middle.add_constraint(A >= -1);
  expected_middle.add_constraint(A <= 2);
  expected_middle.add_constraint(B-C == 3);
  expected_middle.add_constraint(C >= 0);
  bool ok = check_product("first block append", left, middle, expected_middle);
  C_Polyhedron expected(4);
  expected.add_constraint(A >= -1);
  expected.add_constraint(A <= 2);
  expected.add_constraint(B-C == 3);
  expected.add_constraint(C >= 0);
  expected.add_constraint(D == -2);
  ok = check_product("second block append", left, last, expected) && ok;
  // Eliminate the middle block after both shifts: the outer product remains.
  left.remove_space_dimensions(Variables_Set(B, C));
  C_Polyhedron projected(2);
  projected.add_constraint(A >= -1);
  projected.add_constraint(A <= 2);
  projected.add_constraint(B == -2);
  return left == projected && left.OK() && ok;
}

/*!
  @verifies PPL-SPEC-001355
*/
bool
product_saturation_word_boundaries() {
  bool ok = true;
  for (dimension_type fixed : {31U, 32U, 33U, 63U, 64U, 65U}) {
    C_Polyhedron left(fixed);
    for (dimension_type i = 0; i < fixed; ++i)
      left.add_constraint(Variable(i) == static_cast<int>(i % 3));
    left.minimized_generators();
    C_Polyhedron right(3);
    right.add_constraint(Variable(0)-Variable(1) == 2);
    right.minimized_generators();
    C_Polyhedron expected(fixed+3);
    for (dimension_type i = 0; i < fixed; ++i)
      expected.add_constraint(Variable(i) == static_cast<int>(i % 3));
    expected.add_constraint(Variable(fixed)-Variable(fixed+1) == 2);
    // Fixed coordinates yield many equality rows, while the right block adds
    // two line directions. Counts around32 and64 cover different word widths.
    ok = check_product("saturation word boundary product", left, right,
                       expected) && ok;
    left.affine_image(Variable(fixed+2), Variable(0)+5);
    expected.add_constraint(Variable(fixed+2) == 5);
    ok = left == expected && left.OK() && ok;
  }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001355
 */
bool
product_empty_then_extend() {
  const Variable A(0), B(1);
  C_Polyhedron left(1);
  left.add_constraint(A >= 0);
  left.minimized_generators();
  C_Polyhedron right(2);
  right.add_constraint(A-B <= 0);
  right.add_constraint(A-B >= 1);
  C_Polyhedron expected(3, EMPTY);
  bool ok = check_product("unprocessed empty donor product", left, right,
                          expected);
  C_Polyhedron last(2);
  last.add_constraint(A == 4);
  left.concatenate_assign(last);
  return left.space_dimension() == 5 && left.is_empty() && left.OK()
    && last.space_dimension() == 2 && !last.is_empty() && ok;
}

// Explicit-instantiation arguments may name private members. Keep this access
// inside the fixture: it selects coherent cache orientations and checks them
// before any public query can rebuild a different orientation.
/* @verifies PPL-SPEC-001355 */
template <typename Tag, typename Tag::type Member>
struct Saturation_Access {
  /*!
    @verifies PPL-SPEC-001355
  */
  friend typename Tag::type saturation_member(Tag) { return Member; }
};

/*!
  @verifies PPL-SPEC-001355
*/
struct Sat_C {
  using type = Bit_Matrix Polyhedron::*;
  /*!
    @verifies PPL-SPEC-001355
  */
  friend type saturation_member(Sat_C);
};
/*!
  @verifies PPL-SPEC-001355
*/
struct Sat_G {
  using type = Bit_Matrix Polyhedron::*;
  /*!
    @verifies PPL-SPEC-001355
  */
  friend type saturation_member(Sat_G);
};
/*!
  @verifies PPL-SPEC-001355
*/
struct C_Current {
  using type = bool (Polyhedron::*)() const;
  /*!
    @verifies PPL-SPEC-001355
  */
  friend type saturation_member(C_Current);
};
/*!
  @verifies PPL-SPEC-001355
*/
struct G_Current {
  using type = bool (Polyhedron::*)() const;
  /*!
    @verifies PPL-SPEC-001355
  */
  friend type saturation_member(G_Current);
};
/*!
  @verifies PPL-SPEC-001355
*/
struct Set_C_Current {
  using type = void (Polyhedron::*)() const;
  /*!
    @verifies PPL-SPEC-001355
  */
  friend type saturation_member(Set_C_Current);
};
/*!
  @verifies PPL-SPEC-001355
*/
struct Set_G_Current {
  using type = void (Polyhedron::*)() const;
  /*!
    @verifies PPL-SPEC-001355
  */
  friend type saturation_member(Set_G_Current);
};
/*!
  @verifies PPL-SPEC-001355
*/
struct Clear_C_Current {
  using type = void (Polyhedron::*)() const;
  /*!
    @verifies PPL-SPEC-001355
  */
  friend type saturation_member(Clear_C_Current);
};
/*!
  @verifies PPL-SPEC-001355
*/
struct Clear_G_Current {
  using type = void (Polyhedron::*)() const;
  /*!
    @verifies PPL-SPEC-001355
  */
  friend type saturation_member(Clear_G_Current);
};
template struct Saturation_Access<Sat_C, &Polyhedron::sat_c>;
template struct Saturation_Access<Sat_G, &Polyhedron::sat_g>;
template struct Saturation_Access<C_Current, &Polyhedron::sat_c_is_up_to_date>;
template struct Saturation_Access<G_Current, &Polyhedron::sat_g_is_up_to_date>;
template struct Saturation_Access<Set_C_Current, &Polyhedron::set_sat_c_up_to_date>;
template struct Saturation_Access<Set_G_Current, &Polyhedron::set_sat_g_up_to_date>;
template struct Saturation_Access<Clear_C_Current,
                                  &Polyhedron::clear_sat_c_up_to_date>;
template struct Saturation_Access<Clear_G_Current,
                                  &Polyhedron::clear_sat_g_up_to_date>;

/*!
  @verifies PPL-SPEC-001355
*/
template <typename PH>
void
constrain_product_factor(PH& shape, bool cross_polytope) {
  if (cross_polytope) {
    // |x|+|y|+|z|+|w| <= 1, without using a domain conversion.
    for (unsigned signs = 0; signs != 16; ++signs) {
      Linear_Expression expression;
      for (unsigned i = 0; i != 4; ++i) {
        if ((signs & (1U << i)) != 0) {
          expression += Variable(i);
        } else {
          expression -= Variable(i);
        }
      }
      shape.add_constraint(expression <= 1);
    }
  } else {
    for (unsigned i = 0; i != 3; ++i) {
      shape.add_constraint(Variable(i) >= -1);
      shape.add_constraint(Variable(i) <= 1);
    }
  }
}

/*!
  @verifies PPL-SPEC-001355
*/
template <typename PH>
bool
saturation_orientation_product_oracles() {
  for (bool cross_polytope : {false, true}) {
    for (unsigned cache = 0; cache != 3; ++cache) {
      for (dimension_type added :
           {dimension_type(1), dimension_type(GMP_NUMB_BITS - 1),
            dimension_type(GMP_NUMB_BITS), dimension_type(GMP_NUMB_BITS + 1)}) {
        const dimension_type factor_dimensions = cross_polytope ? 4 : 3;
        PH left(factor_dimensions, UNIVERSE), right(added, UNIVERSE);
        constrain_product_factor(left, cross_polytope);
        left.minimized_generators();
        left.minimized_constraints();
        Bit_Matrix& sat_c = left.*saturation_member(Sat_C{});
        Bit_Matrix& sat_g = left.*saturation_member(Sat_G{});
        if (!(left.*saturation_member(C_Current{}))()) {
          sat_c.transpose_assign(sat_g);
          (left.*saturation_member(Set_C_Current{}))();
        }
        if (!(left.*saturation_member(G_Current{}))()) {
          sat_g.transpose_assign(sat_c);
          (left.*saturation_member(Set_G_Current{}))();
        }
        const Bit_Matrix before(sat_g);
        if ((before.num_rows() > before.num_columns()) != cross_polytope) {
          return false;
        }
        if (cache == 0) {
          (left.*saturation_member(Clear_C_Current{}))();
        } else if (cache == 1) {
          (left.*saturation_member(Clear_G_Current{}))();
        }
        if (!left.OK()) {
          return false;
        }
        PH expected(factor_dimensions + added, UNIVERSE);
        constrain_product_factor(expected, cross_polytope);
        const PH donor(right);
        left.concatenate_assign(right);
        const bool c_current = (left.*saturation_member(C_Current{}))();
        const bool g_current = (left.*saturation_member(G_Current{}))();
        const bool keep_g = cache == 0 && !cross_polytope;
        if (!left.OK() || c_current != !keep_g || g_current != keep_g) {
          return false;
        }
        const Bit_Matrix& matrix = keep_g ? sat_g : sat_c;
        if (matrix.num_rows() !=
              (keep_g ? before.num_rows() : before.num_columns() + added) ||
            matrix.num_columns() !=
              (keep_g ? before.num_columns() + added : before.num_rows())) {
          return false;
        }
        // Compare logical positions in sat_g, regardless of stored orientation.
        for (dimension_type i = 0; i < before.num_rows(); ++i) {
          for (dimension_type j = 0; j < before.num_columns() + added; ++j) {
            const bool expected_bit = j < added ? false : before[i][j - added];
            const bool actual_bit = keep_g ? matrix[i][j] : matrix[j][i];
            if (actual_bit != expected_bit) {
              return false;
            }
          }
        }
        // Force pending-row processing, then reconstruct both descriptions.
        left.minimized_generators();
        left.minimized_constraints();
        const PH from_generators(left.generators());
        const PH from_constraints(left.constraints());
        if (!left.OK() || left != expected || from_generators != expected ||
            from_constraints != expected || right != donor) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001355 Checks literal Cartesian products and exact
    saturation bits for both retained orientations, the constraint-heavy
    fallback, cross-limb shifts and subsequent pending-row processing. */
bool
product_preserves_saturation_orientations() {
  return saturation_orientation_product_oracles<C_Polyhedron>() &&
         saturation_orientation_product_oracles<NNC_Polyhedron>();
}

/*! @verifies PPL-SPEC-001355 Checks topology rejection before mutation
    and an empty right factor with nonempty receiver. */
bool
product_rejects_topology_mismatch_and_absorbs_empty_donor() {
  // Explicit topology values survive the generated NNC test's type rewrite.
  class With_Topology : public Polyhedron {
  public:
    With_Topology(Topology topology, dimension_type dimension,
                  Degenerate_Element kind = UNIVERSE)
      : Polyhedron(topology, dimension, kind) {
    }
  };
  for (Topology topology : {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED}) {
    const Topology other = topology == NECESSARILY_CLOSED
                            ? NOT_NECESSARILY_CLOSED : NECESSARILY_CLOSED;
    With_Topology receiver(topology, 1);
    const With_Topology entry(receiver);
    const With_Topology incompatible(other, 2);
    try {
      receiver.concatenate_assign(incompatible);
      return false;
    } catch (const std::invalid_argument&) {
      if (receiver != entry || incompatible.space_dimension() != 2 ||
          incompatible.is_empty()) {
        return false;
      }
    }
    const With_Topology empty(topology, 2, EMPTY);
    receiver.concatenate_assign(empty);
    if (receiver.space_dimension() != 3 || !receiver.is_empty() || !receiver.OK()
        || empty.space_dimension() != 2 || !empty.is_empty()) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(concatenate_independent_constraint_cones);
  DO_TEST(concatenate_empty_left_factor);
  DO_TEST(zero_dimensional_universe_is_left_product_identity);
  DO_TEST(concatenate_generator_square_and_segment);
  DO_TEST(zero_dimensional_universe_is_right_product_identity);
  DO_TEST(concatenate_pending_constraint_factors);
  DO_TEST(concatenate_pending_generator_factors);
  DO_TEST(concatenate_redundant_vertices_with_fixed_coordinate);
  DO_TEST(product_pending_constraints);
  DO_TEST(product_pending_generators);
  DO_TEST(product_mixed_cached_descriptions);
  DO_TEST(product_open_endpoints);
  DO_TEST(product_closure_face_with_free_line);
  DO_TEST(product_sequential_blocks);
  DO_TEST(product_saturation_word_boundaries);
  DO_TEST(product_empty_then_extend);
  DO_TEST(product_preserves_saturation_orientations);
  DO_TEST(product_rejects_topology_mismatch_and_absorbs_empty_donor);
END_MAIN
