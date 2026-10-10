/* Test Polyhedron::constrains().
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
#include <initializer_list>

#define TEST_PREDICATE_TRUE(pred)               \
  do {                                          \
    if (!pred) {                                \
      nout << "!" #pred << endl;                \
      ok = false;                               \
    }                                           \
  } while (false)

#define TEST_PREDICATE_FALSE(pred)              \
  do {                                          \
    if (pred) {                                 \
      nout << #pred << endl;                    \
      ok = false;                               \
    }                                           \
  } while (false)

namespace {

bool
test01() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(0*A == 0);

  bool ok = true;

  TEST_PREDICATE_FALSE(ph.constrains(A));
  TEST_PREDICATE_FALSE(ph.constrains(B));

  ph.add_constraint(0*A == 1);

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  ph.add_generator(point());
  ph.add_generator(line(A+B));

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  ph.add_generator(line(A-B));

  TEST_PREDICATE_FALSE(ph.constrains(A));
  TEST_PREDICATE_FALSE(ph.constrains(B));

  ph.add_constraint(A >= 1);

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_FALSE(ph.constrains(B));

  ph.add_constraint(B >= 2);

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  ph.add_constraint(A <= B);

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  return ok;
}

bool
test02() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3, EMPTY);

  bool ok = true;

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));
  TEST_PREDICATE_TRUE(ph.constrains(C));

  return ok;
}

bool
test03() {
  Variable A(0);

  C_Polyhedron ph(0);
  ph.add_constraint(Linear_Expression::zero() == 1);

  try {
    (void) ph.constrains(A);
  }
  catch (std::invalid_argument&) {
    return true;
  }
  catch (...) {
    return false;
  }

  return false;
}

bool
test04() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(B >= 0);
  ph.generators();
  ph.add_constraint(B >= 7);

  bool ok = true;

  TEST_PREDICATE_FALSE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  return ok;
}

bool
test05() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  ph.constraints();
  ph.add_generator(ray(A));
  ph.add_generator(ray(-A));

  bool ok = true;

  TEST_PREDICATE_FALSE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  return ok;
}

bool
test06() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);

  bool ok = true;

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_FALSE(ph.constrains(B));

  ph.add_constraint(B >= A);

  TEST_PREDICATE_TRUE(ph.constrains(A));
  TEST_PREDICATE_TRUE(ph.constrains(B));

  return ok;
}

bool
test07() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(A >= B+1);
  ph.add_constraint(A <= B);

  bool ok = true;

  TEST_PREDICATE_TRUE(ph.constrains(C));
  TEST_PREDICATE_TRUE(ph.constrains(B));
  TEST_PREDICATE_TRUE(ph.constrains(A));

  return ok;
}

bool
test08() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(A >= B);
  ph.add_generator(point());
  ph.generators();
  ph.add_constraint(A <= B-1);

  bool ok = true;

  TEST_PREDICATE_TRUE(ph.constrains(C));
  TEST_PREDICATE_TRUE(ph.constrains(B));
  TEST_PREDICATE_TRUE(ph.constrains(A));

  return ok;
}


// An axis line leaves its coordinate free even before constraints exist.
bool
axis_line_generator_history() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (const unsigned axis : {0u, 1u, 2u}) {
    Generator_System gs;
    gs.insert(point(A + 2*B + 3*C, 6));
    gs.insert(line(Variable(axis)));
    C_Polyhedron ph(gs);
    const bool before = ph.constrains(Variable(axis));
    nout << "axis line " << axis << ": before constraints = " << before << endl;
    ok = !before && ok;
    ph.constraints();
    ok = !ph.constrains(Variable(axis)) && ok;
    C_Polyhedron expected(3);
    for (const unsigned fixed : {0u, 1u, 2u}) {
      if (fixed != axis) {
        expected.add_constraint(6*Variable(fixed) == fixed + 1);
        ok = ph.constrains(Variable(fixed)) && ok;
      }
    }
    ok = ph == expected && ph.OK() && ok;
  }
  return ok;
}

// Opposite pure rays have the same free-coordinate semantics as a line.
bool
opposing_rays_generator_history() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (const unsigned axis : {0u, 1u, 2u}) {
    for (const bool reverse : {false, true}) {
      const Linear_Expression direction{Variable(axis)};
      Generator_System gs;
      gs.insert(point(A + 2*B + 3*C, 6));
      gs.insert(ray(reverse ? -direction : direction));
      gs.insert(ray(reverse ? direction : -direction));
      C_Polyhedron ph(gs);
      const bool before = ph.constrains(Variable(axis));
      nout << "opposing rays " << axis << ", reversed " << reverse
           << ": before constraints = " << before << endl;
      ok = !before && ok;
      ph.constraints();
      ok = !ph.constrains(Variable(axis)) && ok;
      C_Polyhedron expected(3);
      for (const unsigned fixed : {0u, 1u, 2u}) {
        if (fixed != axis) {
          expected.add_constraint(6*Variable(fixed) == fixed + 1);
          ok = ph.constrains(Variable(fixed)) && ok;
        }
      }
      ok = ph == expected && ph.OK() && ok;
    }
  }
  return ok;
}

bool
non_axis_and_one_sided_generator_controls() {
  const Variable A(0), B(1), C(2);
  Generator_System diagonal;
  diagonal.insert(point());
  diagonal.insert(line(A + C));
  C_Polyhedron coupled(diagonal);
  bool ok = coupled.constrains(A) && coupled.constrains(C)
    && coupled.constrains(B);
  C_Polyhedron diagonal_expected(3);
  diagonal_expected.add_constraint(A == C);
  diagonal_expected.add_constraint(B == 0);
  ok = coupled == diagonal_expected && coupled.OK() && ok;

  Generator_System halfline;
  halfline.insert(point(B, 3));
  halfline.insert(ray(A));
  C_Polyhedron one_sided(halfline);
  ok = one_sided.constrains(A) && one_sided.constrains(B) && ok;
  C_Polyhedron halfline_expected(2);
  halfline_expected.add_constraint(A >= 0);
  halfline_expected.add_constraint(3*B == 1);
  return one_sided == halfline_expected && one_sided.OK() && ok;
}

bool
full_lineality_and_empty_generator_controls() {
  const Variable A(0), B(1);
  Generator_System axes;
  axes.insert(point());
  axes.insert(line(A));
  axes.insert(line(B));
  C_Polyhedron full(axes);
  bool ok = !full.constrains(A) && !full.constrains(B);
  ok = full.is_universe() && full.OK() && ok;
  C_Polyhedron empty(2, EMPTY);
  ok = empty.constrains(A) && empty.constrains(B) && empty.OK() && ok;
  C_Polyhedron latent(2);
  latent.add_constraint(A + B >= 2);
  latent.add_constraint(A + B <= 1);
  return latent.constrains(A) && latent.constrains(B)
    && latent.is_empty() && latent.OK() && ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(axis_line_generator_history);
  DO_TEST(opposing_rays_generator_history);
  DO_TEST(non_axis_and_one_sided_generator_controls);
  DO_TEST(full_lineality_and_empty_generator_controls);
END_MAIN
