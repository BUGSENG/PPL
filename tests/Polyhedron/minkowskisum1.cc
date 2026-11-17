/* Test exact polyhedral Minkowski addition.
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
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

/*!
  @verifies PPL-SPEC-001664
*/
void check(bool value, const std::string &context) {
  if (!value)
    throw std::runtime_error(context);
}

/*!
  @verifies PPL-SPEC-001664
*/
template <class P> P reference_sum(P x, const P &y) {
  const dimension_type n = x.space_dimension();
  x.concatenate_assign(y);
  for (dimension_type i = 0; i < n; ++i)
    x.affine_image(Variable(i), Variable(i) + Variable(i + n));
  x.remove_higher_space_dimensions(n);
  return x;
}
/*!
  @verifies PPL-SPEC-001664
*/
template <class P>
void compare_sum(const P &px, const P &qx, const std::string &tag) {
  P p = px, q = qx, original_q = qx;
  P oracle(px);
  try {
    oracle = reference_sum(px, qx);
  } catch (const std::exception &e) {
    throw std::runtime_error(tag + " reference: " + e.what());
  }
  try {
    p.minkowski_sum_assign(q);
  } catch (const std::exception &e) {
    throw std::runtime_error(tag + " candidate: " + e.what());
  }
  check(p == oracle, tag + " product reference");
  check(q == original_q, tag + " donor unchanged");
  check(p.OK(), tag + " invariant");
  P reverse = qx;
  reverse.minkowski_sum_assign(px);
  check(p == reverse, tag + " commutativity");
  P self = px, twice = px;
  for (dimension_type i = 0; i < twice.space_dimension(); ++i)
    twice.affine_image(Variable(i), 2 * Variable(i));
  self.minkowski_sum_assign(self);
  check(self == twice, tag + " self sum");
  std::ostringstream out;
  p.ascii_dump(out);
  std::istringstream in(out.str());
  P loaded(p.space_dimension(), EMPTY);
  check(loaded.ascii_load(in) && loaded == p, tag + " reload");
}

/*!
  @verifies PPL-SPEC-001664
*/
NNC_Polyhedron interval(int lo, int hi, bool open_lo, bool open_hi) {
  Variable x(0);
  NNC_Polyhedron p(1, UNIVERSE);
  if (open_lo)
    p.add_constraint(x > lo);
  else
    p.add_constraint(x >= lo);
  if (open_hi)
    p.add_constraint(x < hi);
  else
    p.add_constraint(x <= hi);
  return p;
}

/*! @verifies PPL-SPEC-001664 */
bool scalar_sum_endpoints_are_exact() {
  Variable x(0), y(1);
  // Literal interval bounds and topology, independently of the product oracle.
  for (int l = -1; l <= 0; ++l)
    for (int h = 1; h <= 2; ++h)
      for (int mask = 0; mask < 16; ++mask) {
        NNC_Polyhedron a = interval(l, h, mask & 1, mask & 2),
                       b = interval(-1, 1, mask & 4, mask & 8);
        NNC_Polyhedron v = a;
        v.minkowski_sum_assign(b);
        NNC_Polyhedron expected = interval(
            l - 1, h + 1, (mask & 1) || (mask & 4), (mask & 2) || (mask & 8));
        check(v == expected, "literal open/closed interval endpoints");
        compare_sum(a, b, "interval");
      }
  return true;
}

/*! @verifies PPL-SPEC-001664 */
bool geometric_sums_match_product_projection() {
  Variable x(0), y(1);
  C_Polyhedron box(2);
  box.add_constraint(x >= 0);
  box.add_constraint(x <= 1);
  box.add_constraint(y >= -1);
  box.add_constraint(y <= 1);
  C_Polyhedron triangle(2);
  triangle.add_constraint(x >= 0);
  triangle.add_constraint(y >= 0);
  triangle.add_constraint(x + y <= 1);
  compare_sum(box, triangle, "box triangle");
  C_Polyhedron rayp(2);
  rayp.add_constraint(x >= 0);
  rayp.add_constraint(y == 1);
  C_Polyhedron linep(2);
  linep.add_constraint(x == 1);
  compare_sum(rayp, linep, "ray line");
  compare_sum(box, C_Polyhedron(2), "universe");
  compare_sum(box, C_Polyhedron(2, EMPTY), "empty");
  compare_sum(C_Polyhedron(0), C_Polyhedron(0), "zero universe");
  compare_sum(C_Polyhedron(0), C_Polyhedron(0, EMPTY), "zero empty");
  return true;
}

/*! @verifies PPL-SPEC-001664 */
bool nnc_sums_retain_open_unbounded_boundaries() {
  Variable x(0), y(1);
  C_Polyhedron box(2);
  box.add_constraint(x >= 0);
  box.add_constraint(x <= 1);
  box.add_constraint(y >= -1);
  box.add_constraint(y <= 1);
  NNC_Polyhedron open_tri(2);
  open_tri.add_constraint(x > 0);
  open_tri.add_constraint(y >= 0);
  open_tri.add_constraint(x + y < 2);
  NNC_Polyhedron halfline(2);
  halfline.add_constraint(x == 0);
  halfline.add_constraint(y > 0);
  compare_sum(open_tri, halfline, "unbounded NNC");
  compare_sum(open_tri, NNC_Polyhedron(box),
              "mixed included and closure pairs");
  return true;
}

/*! @verifies PPL-SPEC-001664 */
bool rational_sum_divisors_avoid_unnecessary_growth() {
  Variable x(0), y(1);
  Generator_System fractions;
  fractions.insert(point(x, 2));
  fractions.insert(point(y, 3));
  fractions.set_space_dimension(2);
  Generator_System f2;
  f2.insert(point(x + y, 3));
  f2.insert(point(2 * x + y, 2));
  f2.set_space_dimension(2);
  compare_sum(C_Polyhedron(fractions), C_Polyhedron(f2),
              "unequal rational divisors");
  // Larger unequal denominators checked directly against literal points:
  // the lifted-product oracle itself overflows checked-int8 for this case.
  Generator_System large_a;
  large_a.insert(point(x, 6));
  large_a.insert(point(y, 10));
  large_a.set_space_dimension(2);
  Generator_System large_b;
  large_b.insert(point(x + y, 15));
  large_b.insert(point(2 * x + y, 6));
  large_b.set_space_dimension(2);
  C_Polyhedron large_sum(large_a);
  large_sum.minkowski_sum_assign(C_Polyhedron(large_b));
  const int expected_points[4][3] = {
      {7, 2, 30}, {3, 1, 6}, {2, 5, 30}, {5, 4, 15}};
  bool found_vertex[4] = {false, false, false, false};
  for (const Generator &g : large_sum.generators()) {
    if (!g.is_point())
      return false;
    mpq_class px, py, divisor;
    assign_r(px, g.coefficient(x), ROUND_NOT_NEEDED);
    assign_r(py, g.coefficient(y), ROUND_NOT_NEEDED);
    assign_r(divisor, g.divisor(), ROUND_NOT_NEEDED);
    px /= divisor;
    py /= divisor;
    // The two input segments have directions (-5,3)/30 and (8,3)/30.
    // Their pair sums are base (7,2)/30 plus lambda*u + mu*v.
    const mpq_class u = 30 * px - 7;
    const mpq_class v = 30 * py - 2;
    const mpq_class lambda = (8 * v - 3 * u) / 39;
    const mpq_class mu = (3 * u + 5 * v) / 39;
    check(lambda >= 0 && lambda <= 1 && mu >= 0 && mu <= 1,
          "every output point belongs to the literal parallelogram");
    for (unsigned i = 0; i < 4; ++i) {
      const auto &e = expected_points[i];
      if (px * e[2] == e[0] && py * e[2] == e[1])
        found_vertex[i] = true;
    }
  }
  for (bool found : found_vertex)
    check(found, "every literal extreme point is retained");
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  Generator_System large_point(point(100 * x, 3));
  for (bool self : {false, true}) {
    C_Polyhedron value(large_point), other(large_point);
    bool overflowed = false;
    try {
      if (self)
        value.minkowski_sum_assign(value);
      else
        value.minkowski_sum_assign(other);
    } catch (const std::overflow_error &) {
      overflowed = true;
    }
    check(overflowed, "unrepresentable checked-int8 sum reports overflow");
    const Generator &g = *value.generators().begin();
    check(g.is_point() && g.coefficient(x) == 100 && g.divisor() == 3,
          "failed sum preserves entry receiver");
  }
#endif
  // Equal divisors: sum at 2/11, without a needless product 11*11.
  Generator_System same1(point(x, 11)), same2(point(x, 11));
  C_Polyhedron samea(same1), sameb(same2);
  samea.minkowski_sum_assign(sameb);
  check(samea.relation_with(11 * x == 2)
            .implies(Poly_Con_Relation::is_included()),
        "equal denominator path");
  return true;
}

/*! @verifies PPL-SPEC-001664 */
bool small_generator_clouds_have_exact_sums() {
  Variable x(0), y(1);
  for (int k = 0; k < 12; ++k) {
    Generator_System ga, gb;
    ga.insert(point(0 * x + 0 * y));
    gb.insert(point(x + y));
    for (int j = 0; j < 3; ++j) {
      ga.insert(point(((k + j) % 3 - 1) * x + ((k + 2 * j) % 3 - 1) * y));
      gb.insert(
          point(((k + 2 * j + 1) % 3 - 1) * x + ((k + j + 1) % 3 - 1) * y));
    }
    compare_sum(C_Polyhedron(ga), C_Polyhedron(gb),
                "small deterministic clouds");
  }
  return true;
}

/*! @verifies PPL-SPEC-001664 */
bool sums_read_pending_entry_operands() {
  Variable x(0), y(1);
  Generator_System gs;
  gs.insert(point(x));
  gs.insert(point(y));
  NNC_Polyhedron left(gs), right(gs);
  left.add_generator(point(x + y));
  right.add_generator(closure_point(0 * y));
  compare_sum(left, right, "pending NNC generators");
  (void)left.minimized_generators();
  compare_sum(left, right, "sorted left, unsorted right");
  (void)right.minimized_generators();
  compare_sum(right, NNC_Polyhedron(gs), "sorted left and raw right");
  NNC_Polyhedron constrained(2);
  constrained.add_constraint(x >= 0);
  constrained.add_constraint(x <= 1);
  constrained.add_constraint(y == 0);
  (void)constrained.minimized_generators();
  constrained.add_constraint(x <= 0);
  compare_sum(constrained, left, "pending constraints");
  constrained.add_constraint(x >= 1);
  compare_sum(left, constrained, "latent empty right");
  compare_sum(constrained, left, "latent empty left");
  return true;
}

/*! @verifies PPL-SPEC-001664 */
bool sum_argument_validation_preserves_entry_values() {
  Variable x(0);
  for (bool empty : {false, true}) {
    C_Polyhedron initial(2, empty ? EMPTY : UNIVERSE);
    C_Polyhedron value(initial);
    bool bad_dimension = false, bad_topology = false;
    try {
      value.minkowski_sum_assign(C_Polyhedron(3));
    } catch (const std::invalid_argument &) {
      bad_dimension = true;
    }
    if (!bad_dimension || value != initial)
      return false;
    try {
      value.minkowski_sum_assign(NNC_Polyhedron(2));
    } catch (const std::invalid_argument &) {
      bad_topology = true;
    }
    if (!bad_topology || value != initial)
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(scalar_sum_endpoints_are_exact);
DO_TEST(geometric_sums_match_product_projection);
DO_TEST(nnc_sums_retain_open_unbounded_boundaries);
DO_TEST(rational_sum_divisors_avoid_unnecessary_growth);
DO_TEST(small_generator_clouds_have_exact_sums);
DO_TEST(sums_read_pending_entry_operands);
DO_TEST(sum_argument_validation_preserves_entry_values);
END_MAIN
