/* Test the construction of a polyhedron using generators.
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

bool
test01() {
  Variable x(0);
  Variable y(1);

  Generator_System gs;
  gs.insert(point(x + y, -1));

  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph ***");

  Constraint_System cs = ph.constraints();

  C_Polyhedron known_result(2);
  known_result.add_constraint(x == -1);
  known_result.add_constraint(y == -1);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph constraints ***");
  print_generators(ph, "*** ph generators ***");

  return ok;
}

bool
test02() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x + y >= 2);
  cs.insert(x + y <= 1);

  C_Polyhedron known_result(cs);

  const Generator_System& gs = known_result.generators();

  print_generators(gs, "*** gs ***");

  C_Polyhedron ph(gs);

  bool ok = (gs.space_dimension() == known_result.space_dimension()
             && gs.begin() == gs.end()
             && ph == known_result);

  print_generators(ph, "*** ph ***");

  return ok;
}

bool
test03() {
  Variable A(0);

  C_Polyhedron ph1(2, EMPTY);

  C_Polyhedron ph2(0);

  C_Polyhedron ph3(2);
  ph3.add_constraint(A >= 1);
  ph3.add_constraint(A <= -1);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");
  print_generators(ph3, "*** ph3 ***");

  Generator_System gs1 = ph1.generators();
  Generator_System gs2 = ph2.generators();
  Generator_System gs3 = ph3.generators();

  Generator_System known_result2;
  known_result2.insert(point());

  bool ok = (gs1.begin() == gs1.end()
             && C_Polyhedron(gs2) == C_Polyhedron(known_result2)
             && gs3.begin() == gs3.end());

  print_generators(gs1, "*** gs1 ***");
  print_generators(gs2, "*** gs2 ***");
  print_generators(gs3, "*** gs3 ***");

  return ok;
}

bool
test04() {
  const Generator_System gs;

  C_Polyhedron ph(gs);

  C_Polyhedron known_result(0, EMPTY);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph ***");

  return ok;
}

bool
test05() {
  Generator_System gs1;
  gs1.insert(point());

  C_Polyhedron ph1(gs1);
  C_Polyhedron known_result(ph1);

  print_generators(ph1, "*** ph1 ***");

  const Generator_System gs2 = ph1.generators();

  C_Polyhedron ph2(gs2);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** ph2 ***");

  return ok;
}

bool
test06() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.generators();
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(B >= 0);

  C_Polyhedron known_result(ph1);

  Generator_System gs = ph1.generators();
  C_Polyhedron ph2(gs);

  bool ok = (ph2 == known_result);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");
  print_generators(gs, "*** gs ***");

  return ok;
}

bool
test07() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point());
  ph1.constraints();
  ph1.add_generator(ray(A));
  ph1.add_generator(ray(B));

  C_Polyhedron known_result(ph1);

  Generator_System gs = ph1.generators();
  C_Polyhedron ph2(gs);

  bool ok = (ph2 == known_result);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");
  print_generators(gs, "*** gs ***");

  return ok;
}

bool
test08() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  ph.add_generator(ray(A));
  ph.add_generator(ray(B));

  print_generators(ph, "*** ph ***");

  Generator_System gs = ph.generators();
  gs.insert(point(A));
  gs.insert(point(B));

  print_generators(gs, "*** gs ***");

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);

  return C_Polyhedron(gs) == known_result;
}

bool
representation_selected_origins() {
  for (Representation rep : {DENSE, SPARSE}) {
    const Generator points[] = {Generator::point(rep), point(rep)};
    for (const Generator& g : points) {
      if (!g.is_point() || g.space_dimension() != 0
          || g.divisor() != 1 || g.representation() != rep || !g.OK())
        return false;
    }
    const Generator closures[] = {
      Generator::closure_point(rep), closure_point(rep)};
    for (const Generator& g : closures) {
      if (!g.is_closure_point() || g.space_dimension() != 0
          || g.divisor() != 1 || g.representation() != rep || !g.OK())
        return false;
    }
  }
  return true;
}

bool
representation_selected_integer_points() {
  const Variable A(0), B(1), C(2);
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression expression(2*A - 3*B + 11,
                                 rep == DENSE ? SPARSE : DENSE);
    expression.set_space_dimension(3);
    const Linear_Expression original(expression);
    const Generator points[] = {
      Generator::point(expression, rep), point(expression, rep)};
    const Generator closures[] = {
      Generator::closure_point(expression, rep), closure_point(expression, rep)};
    for (const Generator& g : points) {
      if (!g.is_point() || g.space_dimension() != 3
          || g.coefficient(A) != 2*g.divisor()
          || g.coefficient(B) != -3*g.divisor() || g.coefficient(C) != 0
          || g.representation() != rep || !g.OK())
        return false;
    }
    for (const Generator& g : closures) {
      if (!g.is_closure_point() || g.space_dimension() != 3
          || g.coefficient(A) != 2*g.divisor()
          || g.coefficient(B) != -3*g.divisor() || g.coefficient(C) != 0
          || g.representation() != rep || !g.OK())
        return false;
    }
    if (!expression.is_equal_to(original) || !expression.OK())
      return false;
  }
  return true;
}

bool
representation_selected_half_open_generator_segment() {
  const Variable A(0), B(1), C(2);
  for (Representation rep : {DENSE, SPARSE}) {
    Generator_System gs;
    gs.insert(closure_point(Linear_Expression(0*C), rep));
    gs.insert(point(Linear_Expression(2*A - 3*B + 0*C), rep));
    const NNC_Polyhedron actual(gs);
    NNC_Polyhedron expected(3);
    // t*(2,-3,0), 0<t<=1, is defined by these four literal constraints.
    expected.add_constraint(3*A + 2*B == 0);
    expected.add_constraint(C == 0);
    expected.add_constraint(A > 0);
    expected.add_constraint(A <= 2);
    if (actual != expected || !actual.OK() || !expected.OK())
      return false;
  }
  return true;
}

bool
generator_system_representation_preserves_rational_halfplane() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron expected(3);
  expected.add_constraint(2*A >= 1);
  expected.add_constraint(3*B == -1);
  for (Representation initial : {DENSE, SPARSE}) {
    Generator_System source(initial);
    if (!source.empty() || source.begin() != source.end() || !source.OK())
      return false;
    source.insert(point(3*A - 2*B, 6));
    source.insert(ray(A));
    source.insert(line(C));
    const Generator_System saved(source);
    const Representation other = initial == DENSE ? SPARSE : DENSE;
    for (Representation rep : {initial, other, other, initial}) {
      source.set_representation(rep);
      if (source.representation() != rep || source.space_dimension() != 3
          || source.empty() || !source.OK() || C_Polyhedron(source) != expected)
        return false;
      unsigned points = 0, rays = 0, lines = 0;
      for (const Generator& row : source) {
        if (row.representation() != rep || row.space_dimension() != 3
            || !row.OK())
          return false;
        points += row.is_point();
        rays += row.is_ray();
        lines += row.is_line();
      }
      if (points != 1 || rays != 1 || lines != 1)
        return false;
    }
    if (saved.representation() != initial || !saved.OK()
        || C_Polyhedron(saved) != expected)
      return false;
  }
  return true;
}

bool
generator_system_conversion_preserves_open_segment() {
  const Variable A(0), B(1);
  NNC_Polyhedron expected(2);
  expected.add_constraint(A > 0);
  expected.add_constraint(A < 3);
  expected.add_constraint(2*B == 1);
  for (Representation initial : {DENSE, SPARSE}) {
    Generator_System donor(initial);
    donor.insert(closure_point(B, 2));
    donor.insert(closure_point(6*A + B, 2));
    donor.insert(point(3*A + B, 2));
    const Representation other = initial == DENSE ? SPARSE : DENSE;
    Generator_System copy(donor, other);
    donor.clear();
    donor.insert(point());
    copy.set_representation(initial);
    if (copy.representation() != initial || copy.space_dimension() != 2
        || !copy.OK() || NNC_Polyhedron(copy) != expected
        || donor.space_dimension() != 0 || !donor.OK())
      return false;
    unsigned points = 0, closures = 0;
    for (const Generator& row : copy) {
      if (row.representation() != initial || row.space_dimension() != 2)
        return false;
      points += row.is_point();
      closures += row.is_closure_point();
    }
    if (points != 1 || closures != 2)
      return false;
  }
  return true;
}

bool
generator_iterator_assignment_rebinds_topology_and_position() {
  const Variable A(0), B(1), D(3);
  Generator_System first(DENSE);
  first.insert(closure_point(0*A + 0*B));
  first.insert(point(A));
  first.insert(ray(B));
  Generator_System second(SPARSE);
  second.insert(point(7*D, 3));
  Generator_System::const_iterator assigned;
  unsigned rows = 0;
  for (Generator_System::const_iterator i = first.begin();
       i != first.end(); ++i) {
    if (&(assigned = i) != &assigned || assigned != i
        || &*assigned != assigned.operator->()
        || !assigned->is_equal_to(*i))
      return false;
    const Generator_System::const_iterator& alias = assigned;
    assigned = alias;
    if (assigned != i)
      return false;
    Generator_System::const_iterator next = assigned;
    const Generator_System::const_iterator previous = next++;
    if (previous != i)
      return false;
    ++assigned;
    if (assigned != next)
      return false;
    ++rows;
  }
  if (rows != 3)
    return false;
  assigned = second.begin();
  if (!assigned->is_point() || assigned->space_dimension() != 4
      || 3*assigned->coefficient(D) != 7*assigned->divisor()
      || assigned->coefficient(A) != 0)
    return false;
  ++assigned;
  if (assigned != second.end())
    return false;
  assigned = first.end();
  return assigned == first.end() && first.OK() && second.OK();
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
  DO_TEST(representation_selected_origins);
  DO_TEST(representation_selected_integer_points);
  DO_TEST(representation_selected_half_open_generator_segment);
  DO_TEST(generator_system_representation_preserves_rational_halfplane);
  DO_TEST(generator_system_conversion_preserves_open_segment);
  DO_TEST(generator_iterator_assignment_rebinds_topology_and_position);
END_MAIN
