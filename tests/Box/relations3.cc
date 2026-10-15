/* Test Box::relation_with().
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

#include <array>

namespace {

bool
test01() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A == 3);
  TBox box(2);
  box.add_constraints(cs);

  Poly_Con_Relation rel = box.relation_with(A + B > 3);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + B > 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test02() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A <= 3);
  TBox box(2);
  box.add_constraints(cs);

  Poly_Con_Relation rel = box.relation_with(A + B >= 3);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + B >= 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test03() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 0);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A + B == 2);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + B == 2) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test04() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 0);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A + B == 7);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + B == 7) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test05() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 0);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A + B == -1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + B == -1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test06() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A < 3);
  cs.insert(A >= 0);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A + B == 6);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + B == 6) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test07() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 0);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A + B >= 6);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + B >= 6) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test08() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 0);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A + B <= 6);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + B <= 6) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

bool
test09() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A == 3);
  cs.insert(B == 3);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A + B <= 6);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + B <= 6) == " << rel << endl;

  Poly_Con_Relation known_result
    = Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();

  return rel == known_result;
}

bool
test10() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A + 2*B > 1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + 2*B > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test11() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A > 1);
  cs.insert(B > 0);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(A + B > 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A + B > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

bool
test12() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B <= -1);

  TBox box(cs);

  Poly_Con_Relation rel = box.relation_with(2*B - 3*A  > 1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(2*B - 3*A  > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test13() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A >= 1);

  Poly_Con_Relation rel = box.relation_with(A - C - B <= 2);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A - C - B <= 2) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test14() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(1);
  box.add_constraint(A >= 1);

  Poly_Con_Relation rel = box.relation_with(A == 2);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with((A == 2) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test15() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(B >= 1);

  Constraint c(A == 1);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "--- oc ---");
  using namespace IO_Operators;
  nout << "box.relation_with((A == 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test16() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 4);
  box.add_constraint(B >= 1);
  box.add_constraint(B <= 4);

  Constraint c(A == 1);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "--- oc ---");
  using namespace IO_Operators;
  nout << "box.relation_with((A == 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}


bool
rational_open_endpoint_relations() {
  const Variable A(0);
  const Variable B(1);
  Rational_Box initial(2);
  initial.add_constraint(A > 0);
  initial.add_constraint(A <= 1);
  initial.add_constraint(B >= -1);
  initial.add_constraint(B < 2);
  const Rational_Box box(initial);
  const Rational_Box saved_box(box);
  const Linear_Expression expression(2*A - B);

  // 2*A-B has range (-2,3]. The upper endpoint is attained at
  // A=1,B=-1; the lower endpoint requires the excluded A=0,B=2.
  NNC_Polyhedron literal(2);
  literal.add_constraint(A > 0);
  literal.add_constraint(A <= 1);
  literal.add_constraint(B >= -1);
  literal.add_constraint(B < 2);
  Coefficient num;
  Coefficient den;
  bool attained;
  if (!literal.minimize(expression, num, den, attained)
      || den <= 0 || num != -2*den || attained
      || !literal.maximize(expression, num, den, attained)
      || den <= 0 || num != 3*den || !attained)
    return false;

  const std::array<Constraint, 7> queries = {{
    expression <= 3, expression < 3, expression > 3,
    expression > -2, expression <= -2,
    expression == 3, expression == -2
  }};
  const std::array<Poly_Con_Relation, 7> expected = {{
    Poly_Con_Relation::is_included(),
    Poly_Con_Relation::strictly_intersects(),
    Poly_Con_Relation::is_disjoint(),
    Poly_Con_Relation::is_included(),
    Poly_Con_Relation::is_disjoint(),
    Poly_Con_Relation::strictly_intersects(),
    Poly_Con_Relation::is_disjoint()
  }};
  // For equality, a single strict side supplies a violating witness;
  // for the other queries these are their exact complementary halfspaces.
  const std::array<Constraint, 7> violations = {{
    expression > 3, expression >= 3, expression <= 3,
    expression <= -2, expression > -2,
    expression < 3, expression > -2
  }};
  const std::array<bool, 7> meets
    = {{ true, true, false, true, false, true, false }};
  const std::array<bool, 7> violates
    = {{ false, true, true, false, true, true, true }};
  for (unsigned case_id = 0; case_id != 7; ++case_id) {
    NNC_Polyhedron meeting(literal);
    meeting.add_constraint(queries[case_id]);
    NNC_Polyhedron violating(literal);
    violating.add_constraint(violations[case_id]);
    if (meeting.is_empty() == meets[case_id]
        || violating.is_empty() == violates[case_id]
        || box.relation_with(queries[case_id]) != expected[case_id]
        || box.space_dimension() != 2 || !box.OK()
        || box != saved_box)
      return false;
    nout << "rational open-endpoint relation: case=" << case_id << "\n";
  }
  return true;
}


bool
oversized_generator_relation_rejects_without_modification() {
  const Variable A(0), B(1);
  TBox box(1);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 3);
  const Generator oversized = point(A + 2*B);
  std::ostringstream before_box, before_generator;
  box.ascii_dump(before_box);
  oversized.ascii_dump(before_generator);
  bool rejected = false;
  try {
    (void) box.relation_with(oversized);
  }
  catch (const std::invalid_argument& error) {
    const std::string message(error.what());
    rejected = message.find("relation_with(g)") != std::string::npos
      && message.find("this->space_dimension() == 1") != std::string::npos
      && message.find("g->space_dimension == 2") != std::string::npos;
  }
  std::ostringstream after_box, after_generator;
  box.ascii_dump(after_box);
  oversized.ascii_dump(after_generator);
  return rejected && before_box.str() == after_box.str()
    && before_generator.str() == after_generator.str()
    && box.relation_with(point(2*A)) == Poly_Gen_Relation::subsumes()
    && box.relation_with(point(4*A)) == Poly_Gen_Relation::nothing()
    && box.OK() && oversized.OK();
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
  DO_TEST(test09);
  DO_TEST(test10);
  DO_TEST(test11);
  DO_TEST(test12);
  DO_TEST(test13);
  DO_TEST(test14);
  DO_TEST(test15);
  DO_TEST(test16);
  DO_TEST(rational_open_endpoint_relations);
  DO_TEST(oversized_generator_relation_rejects_without_modification);
END_MAIN
