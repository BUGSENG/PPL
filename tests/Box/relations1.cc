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

#include <initializer_list>

namespace {

bool
test01() {
  Variable A(0);

  TBox box(2, EMPTY);

  Poly_Con_Relation rel = box.relation_with(A >= 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(A >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test02() {
  // Variable x(0);
  Variable y(1);

  TBox box(2);
  box.add_constraint(y <= -1);

  Constraint c(y >= 0);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "*** box ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "box.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test03() {
  // Variable x(0);
  Variable y(1);
  // Variable z(2);

  TBox box(3);
  box.add_constraint(y <= 1);

  Constraint c(y >= 0);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "*** box ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "box.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test04() {
  // Variable x(0);
  // Variable y(1);
  Variable z(2);

  TBox box(3);
  box.add_constraint(z >= 1);

  Constraint c(z >= 0);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "*** box ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "box.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

bool
test05() {
  Variable x(0);
  // Variable y(1);

  TBox box(2);
  box.add_constraint(x == 1);

  Constraint c(x >= 1);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "*** box ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "box.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  return rel == known_result;
}

bool
test06() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(3);
  box.add_constraint(x == 1);
  box.add_constraint(y <= 0);
  box.add_constraint(z >= 2);

  Constraint c(x == 1);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "*** box ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "box.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  return rel == known_result;
}

bool
test07() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(3);
  box.add_constraint(x >= 3);
  box.add_constraint(y <= 0);
  box.add_constraint(z >= 2);

  Constraint c(x == 2);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "*** box ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "box.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test08() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(3);
  box.add_constraint(x <= 3);
  box.add_constraint(y <= 0);
  box.add_constraint(z >= 2);

  Constraint c(x == 2);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "*** box ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "box.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test09() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(3);
  box.add_constraint(x <= 3);
  box.add_constraint(y <= 0);
  box.add_constraint(z >= 2);

  Constraint c(-x >= 2);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "*** box ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "box.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test10() {
  // The zero-dim universe box.
  TBox box(0);
  Poly_Con_Relation rel = box.relation_with(Linear_Expression(0) >= 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(0 >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();

  return rel == known_result;
}

bool
test11() {
  // The zero-dim universe box.
  TBox box(0);
  Poly_Con_Relation rel = box.relation_with(Linear_Expression(0) >= 1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(0 >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test12() {
  // The zero-dim universe box.
  TBox box;
  Poly_Con_Relation rel = box.relation_with(Linear_Expression(1) >= 0);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(1 >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

bool
test13() {
  Variable x(0);
  // Variable y(1);

  TBox box(2);
  box.add_constraint(x == 1);

  Constraint c(x > 1);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "*** box ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "box.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test14() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(3);
  box.add_constraint(x == 1);
  box.add_constraint(y <= 0);
  box.add_constraint(z >= 2);

  Constraint c(x > 1);
  Poly_Con_Relation rel = box.relation_with(c);

  print_constraints(box, "*** box ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "box.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test15() {
  Variable x(0);
  Variable y(1);

  TBox box(2);
  box.add_constraint(x == 0);
  box.add_constraint(y >= 1);

  Poly_Con_Relation rel = box.relation_with(-y >= -1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(-y >= -1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test16() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(3);
  box.add_constraint(y <= 3);

  Poly_Con_Relation rel = box.relation_with(y > 3);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(y > 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test17() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(3);
  box.add_constraint(y <= 3);

  Poly_Con_Relation rel = box.relation_with(-y >= -4);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(1 >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

bool
test18() {
  Variable A(0);

  TBox box(1);
  box.add_constraint(A <= 0);
  box.add_constraint(A >= -2);

  Poly_Con_Relation rel = box.relation_with(Linear_Expression(0) >= -1);

  print_constraints(box, "*** box ***");
  using namespace IO_Operators;
  nout << "box.relation_with(0 >= -1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

bool
test19() {
  // We verify that a generator is not subsumed by an empty box.
  Variable x(0);

  TBox box(2, EMPTY);

  Generator g = point(x);
  Poly_Gen_Relation rel = box.relation_with(g);

  print_constraints(box, "*** box ***");
  print_generator(g, "*** g ***");
  using namespace IO_Operators;
  nout << "box.relation_with(v(A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test20() {
  // We verify that a zero-dimensional generator is subsumed
  // by a zero-dimensional, universal box.
  TBox box;

  Generator g = point();
  Poly_Gen_Relation rel = box.relation_with(g);

  print_constraints(box, "*** box ***");
  print_generator(g, "*** g ***");
  using namespace IO_Operators;
  nout << "box.relation_with(v()) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::subsumes();

  return rel == known_result;
}


Rational_Box
endpoint_relation_input(std::initializer_list<Constraint> bounds) {
  Rational_Box input(4);
  input.add_constraint(Variable(3) == 7);
  for (const Constraint& bound : bounds)
    input.add_constraint(bound);
  return input;
}

bool
check_endpoint_relation(const Rational_Box& input,
                        const Constraint& query,
                        const Poly_Con_Relation& literal) {
  const Rational_Box rational(input);
  const TBox configured(input);
  // Query before printing or constraint extraction can update representation.
  const Poly_Con_Relation rational_relation = rational.relation_with(query);
  const Poly_Con_Relation configured_relation = configured.relation_with(query);
  NNC_Polyhedron exact(4);
  exact.add_constraints(input.constraints());
  const Poly_Con_Relation polyhedral_relation = exact.relation_with(query);
  print_constraints(configured, "*** dyadic endpoint relation input ***");
  print_constraint(query, "*** endpoint relation query ***");
  return rational.OK() && configured.OK() && exact.OK()
    && rational.space_dimension() == 4 && configured.space_dimension() == 4
    && rational_relation == literal && configured_relation == literal
    && polyhedral_relation == literal
    && rational == input && Rational_Box(configured) == input;
}

// The lower endpoint is excluded; every larger equality level meets the halfline.
bool
open_lower_halfline_equalities() {
  const Variable A(0);
  const Rational_Box input = endpoint_relation_input({
    2*A > 1
  });
  bool ok = true;
  ok &= check_endpoint_relation(input, 2*A == 1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A == 3,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A == -1,
    Poly_Con_Relation::is_disjoint());
  return ok;
}

// The upper endpoint is excluded; smaller equality levels meet the halfline.
bool
open_upper_halfline_equalities() {
  const Variable A(0);
  const Rational_Box input = endpoint_relation_input({
    2*A < -1
  });
  bool ok = true;
  ok &= check_endpoint_relation(input, 2*A == -1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A == -3,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A == 1,
    Poly_Con_Relation::is_disjoint());
  return ok;
}

// The closed upper endpoint meets the equality but does not contain the whole halfline.
bool
closed_upper_halfline_equalities() {
  const Variable A(0);
  const Rational_Box input = endpoint_relation_input({
    2*A <= -1
  });
  bool ok = true;
  ok &= check_endpoint_relation(input, 2*A == -1,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A == -3,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A == 1,
    Poly_Con_Relation::is_disjoint());
  return ok;
}

// The closed lower endpoint meets the equality but does not contain the whole halfline.
bool
closed_lower_halfline_equalities() {
  const Variable A(0);
  const Rational_Box input = endpoint_relation_input({
    2*A >= 1
  });
  bool ok = true;
  ok &= check_endpoint_relation(input, 2*A == 1,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A == 3,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A == -1,
    Poly_Con_Relation::is_disjoint());
  return ok;
}

// The interval (1/2,3/2] excludes only its lower endpoint.
bool
mixed_positive_endpoint_equalities() {
  const Variable A(0);
  const Rational_Box input = endpoint_relation_input({
    2*A > 1, 2*A <= 3
  });
  bool ok = true;
  ok &= check_endpoint_relation(input, 2*A == 1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A == 2,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A == 3,
    Poly_Con_Relation::strictly_intersects());
  return ok;
}

// The interval [-3/2,-1/2) excludes only its upper endpoint.
bool
mixed_negative_endpoint_equalities() {
  const Variable A(0);
  const Rational_Box input = endpoint_relation_input({
    2*A >= -3, 2*A < -1
  });
  bool ok = true;
  ok &= check_endpoint_relation(input, 2*A == -3,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A == -2,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A == -1,
    Poly_Con_Relation::is_disjoint());
  return ok;
}

// An already open lower endpoint satisfies its strict bound everywhere.
bool
strict_open_lower_boundary() {
  const Variable A(0);
  const Rational_Box input = endpoint_relation_input({
    2*A > 1
  });
  bool ok = true;
  ok &= check_endpoint_relation(input, 2*A > 1,
    Poly_Con_Relation::is_included());
  ok &= check_endpoint_relation(input, 2*A >= 1,
    Poly_Con_Relation::is_included());
  ok &= check_endpoint_relation(input, 2*A < 1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A <= 1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A < -1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A <= -1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A < 3,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A <= 3,
    Poly_Con_Relation::strictly_intersects());
  return ok;
}

// At a closed lower endpoint, strictness removes just the boundary hyperplane.
bool
strict_closed_lower_boundary() {
  const Variable A(0);
  const Rational_Box input = endpoint_relation_input({
    2*A >= 1
  });
  bool ok = true;
  ok &= check_endpoint_relation(input, 2*A > 1,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A >= 1,
    Poly_Con_Relation::is_included());
  ok &= check_endpoint_relation(input, 2*A < 1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A <= 1,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A < -1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A <= -1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A < 3,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A <= 3,
    Poly_Con_Relation::strictly_intersects());
  return ok;
}

// An already open upper endpoint satisfies its strict bound everywhere.
bool
strict_open_upper_boundary() {
  const Variable A(0);
  const Rational_Box input = endpoint_relation_input({
    2*A < -1
  });
  bool ok = true;
  ok &= check_endpoint_relation(input, 2*A < -1,
    Poly_Con_Relation::is_included());
  ok &= check_endpoint_relation(input, 2*A <= -1,
    Poly_Con_Relation::is_included());
  ok &= check_endpoint_relation(input, 2*A > -1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A >= -1,
    Poly_Con_Relation::is_disjoint());
  return ok;
}

// At a closed upper endpoint, strictness removes just the boundary hyperplane.
bool
strict_closed_upper_boundary() {
  const Variable A(0);
  const Rational_Box input = endpoint_relation_input({
    2*A <= -1
  });
  bool ok = true;
  ok &= check_endpoint_relation(input, 2*A < -1,
    Poly_Con_Relation::strictly_intersects());
  ok &= check_endpoint_relation(input, 2*A <= -1,
    Poly_Con_Relation::is_included());
  ok &= check_endpoint_relation(input, 2*A > -1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A >= -1,
    Poly_Con_Relation::strictly_intersects());
  return ok;
}

// Every point has A=1/2, so both strict disjoint queries still saturate their hyperplane.
bool
singleton_strict_endpoint_saturation() {
  const Variable A(0);
  const Rational_Box input = endpoint_relation_input({
    2*A == 1
  });
  bool ok = true;
  ok &= check_endpoint_relation(input, 2*A > 1,
    Poly_Con_Relation::is_disjoint() && Poly_Con_Relation::saturates());
  ok &= check_endpoint_relation(input, 2*A < 1,
    Poly_Con_Relation::is_disjoint() && Poly_Con_Relation::saturates());
  ok &= check_endpoint_relation(input, 2*A >= 1,
    Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates());
  ok &= check_endpoint_relation(input, 2*A <= 1,
    Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates());
  ok &= check_endpoint_relation(input, 2*A == 1,
    Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates());
  return ok;
}

// The bounded open interval excludes both equality and outward inequality boundaries.
bool
open_interval_boundary_ordering() {
  const Variable A(0);
  const Rational_Box input = endpoint_relation_input({
    2*A > -3, 2*A < -1
  });
  bool ok = true;
  ok &= check_endpoint_relation(input, 2*A < -1,
    Poly_Con_Relation::is_included());
  ok &= check_endpoint_relation(input, 2*A > -3,
    Poly_Con_Relation::is_included());
  ok &= check_endpoint_relation(input, 2*A >= -1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A <= -3,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A == -1,
    Poly_Con_Relation::is_disjoint());
  ok &= check_endpoint_relation(input, 2*A == -3,
    Poly_Con_Relation::is_disjoint());
  return ok;
}


bool
check_literal_box_constraint_relation(const TBox& box,
                                     const NNC_Polyhedron& literal,
                                     const Constraint& query,
                                     const Poly_Con_Relation& expected) {
  const Poly_Con_Relation actual = box.relation_with(query);
  return actual == expected && box.OK() && NNC_Polyhedron(box) == literal
    && literal.relation_with(query) == expected;
}

bool
one_sided_box_inequalities_cross_an_interior_threshold() {
  const Variable A(0), B(1);
  for (int sign : {-1, 1}) {
    TBox box(3);
    box.add_constraint(sign*A >= -1);
    box.add_constraint(B == -2);
    NNC_Polyhedron literal(3);
    literal.add_constraint(sign*A >= -1); literal.add_constraint(B == -2);
    for (const Constraint& query :
         {sign*A >= 2, sign*A > 2, -2*sign*A <= -4, -2*sign*A < -4})
      if (!check_literal_box_constraint_relation(box, literal, query,
            Poly_Con_Relation::strictly_intersects()))
        return false;
  }
  return true;
}

bool
closed_box_endpoint_cuts_have_nonempty_boundary_faces() {
  const Variable A(0), B(1);
  TBox box(3);
  box.add_constraint(A >= -1); box.add_constraint(A <= 2);
  box.add_constraint(B == 1);
  NNC_Polyhedron literal(3);
  literal.add_constraint(A >= -1); literal.add_constraint(A <= 2);
  literal.add_constraint(B == 1);
  for (const Constraint& query : {A <= -1, -A >= 1, A >= 2, -A <= -2})
    if (!check_literal_box_constraint_relation(box, literal, query,
          Poly_Con_Relation::strictly_intersects()))
      return false;
  for (const Constraint& query : {A < -1, A > 2})
    if (!check_literal_box_constraint_relation(box, literal, query,
          Poly_Con_Relation::is_disjoint()))
      return false;
  return true;
}

bool
unbounded_mixed_affine_box_forms_have_literal_halfline_images() {
  const Variable A(0), B(1), C(2);
  TBox box(3);
  box.add_constraint(A >= 1); box.add_constraint(B <= 2);
  box.add_constraint(C == 3);
  NNC_Polyhedron literal(3);
  literal.add_constraint(A >= 1); literal.add_constraint(B <= 2);
  literal.add_constraint(C == 3);
  const Linear_Expression expression(A-2*B+C);
  // The image is [0,+infinity): its minimum uses A=1,B=2,C=3.
  for (const Constraint& query :
       {expression >= 4, expression > 4, expression <= 4,
        expression < 4, expression == 0})
    if (!check_literal_box_constraint_relation(box, literal, query,
          Poly_Con_Relation::strictly_intersects()))
      return false;
  return check_literal_box_constraint_relation(box, literal, expression >= -1,
           Poly_Con_Relation::is_included())
    && check_literal_box_constraint_relation(box, literal, expression <= -1,
           Poly_Con_Relation::is_disjoint());
}

bool
constant_box_inequalities_distinguish_truth_and_saturation() {
  for (dimension_type dim : {1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const TBox box(dim, kind);
      const NNC_Polyhedron literal(dim, kind);
      const Poly_Con_Relation vacuous =
        Poly_Con_Relation::saturates()
        && Poly_Con_Relation::is_included()
        && Poly_Con_Relation::is_disjoint();
      for (int value : {-1, 0, 1}) {
        const Linear_Expression expression(value);
        Poly_Con_Relation equality = value == 0
          ? Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates()
          : Poly_Con_Relation::is_disjoint();
        Poly_Con_Relation inequality = value >= 0
          ? Poly_Con_Relation::is_included() : Poly_Con_Relation::is_disjoint();
        if (value == 0)
          inequality = inequality && Poly_Con_Relation::saturates();
        if (((kind == EMPTY || value == 0)
             && !check_literal_box_constraint_relation(box, literal,
                  expression == 0, kind == EMPTY ? vacuous : equality))
            || !check_literal_box_constraint_relation(box, literal,
                 expression >= 0, kind == EMPTY ? vacuous : inequality))
          return false;
      }
    }
  }
  return true;
}

bool
box_constraint_dimension_rejections_leave_valid_queries_usable() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const TBox box(dim, kind);
      const NNC_Polyhedron literal(dim, kind);
      Constraint oversized = Linear_Expression(0) >= 0;
      oversized.set_space_dimension(dim+1);
      for (const Constraint& query : {Variable(dim) >= 0, oversized}) {
        bool caught = false;
        try { box.relation_with(query); }
        catch (const std::invalid_argument&) { caught = true; }
        if (!caught || !box.OK() || NNC_Polyhedron(box) != literal)
          return false;
      }
      Poly_Con_Relation expected = Poly_Con_Relation::is_included()
        && Poly_Con_Relation::saturates();
      if (kind == EMPTY)
        expected = expected && Poly_Con_Relation::is_disjoint();
      if (!check_literal_box_constraint_relation(box, literal,
            Linear_Expression(0) >= 0, expected))
        return false;
    }
  }
  return true;
}

bool
box_constraint_relations_follow_release_and_coordinate_renumbering() {
  const Variable A(0), B(1), C(2);
  TBox box(3);
  box.add_constraint(A >= 0); box.add_constraint(A <= 2);
  box.add_constraint(B >= 1); box.add_constraint(B <= 3);
  box.add_constraint(C == -1);
  NNC_Polyhedron literal(3);
  literal.add_constraint(A >= 0); literal.add_constraint(A <= 2);
  literal.add_constraint(B >= 1); literal.add_constraint(B <= 3);
  literal.add_constraint(C == -1);
  if (!check_literal_box_constraint_relation(box, literal, A-B+C >= -2,
        Poly_Con_Relation::strictly_intersects()))
    return false;
  box.unconstrain(A);
  literal.unconstrain(A);
  if (!check_literal_box_constraint_relation(box, literal, A-B+C >= 100,
        Poly_Con_Relation::strictly_intersects()))
    return false;
  box.add_constraint(A == 2); literal.add_constraint(A == 2);
  if (!check_literal_box_constraint_relation(box, literal, A-B+C <= -2,
        Poly_Con_Relation::strictly_intersects()))
    return false;
  Variables_Set removed;
  removed.insert(B);
  box.remove_space_dimensions(removed);
  NNC_Polyhedron projected(2);
  projected.add_constraint(A == 2); projected.add_constraint(B == -1);
  return check_literal_box_constraint_relation(box, projected, A+B == 1,
    Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates());
}


bool
constant_box_constraints_classify_equality_before_sign() {
  const Variable A(0), B(1);
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (int state : {0, 1, 2}) {
      TBox box(dim, state == 1 ? EMPTY : UNIVERSE);
      NNC_Polyhedron literal(dim, state == 1 ? EMPTY : UNIVERSE);
      if (state == 2 && dim != 0) {
        box.add_constraint(2*A == 1);
        literal.add_constraint(2*A == 1);
        if (dim > 1) {
          box.add_constraint(B >= -1);
          box.add_constraint(B <= 2);
          literal.add_constraint(B >= -1);
          literal.add_constraint(B <= 2);
        }
      }
      for (int value : {-7, -1, 0, 1, 7}) {
        const Linear_Expression expression(value);
        const Poly_Con_Relation vacuous = Poly_Con_Relation::is_included()
          && Poly_Con_Relation::saturates() && Poly_Con_Relation::is_disjoint();
        const Poly_Con_Relation equality = value == 0
          ? Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates()
          : Poly_Con_Relation::is_disjoint();
        Poly_Con_Relation nonstrict = value >= 0
          ? Poly_Con_Relation::is_included() : Poly_Con_Relation::is_disjoint();
        Poly_Con_Relation strict = value > 0
          ? Poly_Con_Relation::is_included() : Poly_Con_Relation::is_disjoint();
        if (value == 0) {
          nonstrict = nonstrict && Poly_Con_Relation::saturates();
          strict = strict && Poly_Con_Relation::saturates();
        }
        if (!check_literal_box_constraint_relation(box, literal,
              expression == 0, state == 1 ? vacuous : equality)
            || !check_literal_box_constraint_relation(box, literal,
              expression >= 0, state == 1 ? vacuous : nonstrict)
            || !check_literal_box_constraint_relation(box, literal,
              expression > 0, state == 1 ? vacuous : strict)) {
          return false;
        }
      }
    }
  }
  return true;
}

bool
constant_box_equality_congruences_preserve_vacuous_relations() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const TBox box(dim, kind);
      for (int value : {-7, 0, 7}) {
        const Congruence equality = (Linear_Expression(value) %= 0) / 0;
        Poly_Con_Relation expected = value == 0
          ? Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates()
          : Poly_Con_Relation::is_disjoint();
        if (kind == EMPTY) {
          expected = Poly_Con_Relation::is_included()
            && Poly_Con_Relation::saturates() && Poly_Con_Relation::is_disjoint();
        }
        if (box.relation_with(equality) != expected || !box.OK()) {
          return false;
        }
      }
    }
  }
  return true;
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
  DO_TEST(test17);
  DO_TEST(test18);
  DO_TEST(test19);
  DO_TEST(test20);
  DO_TEST(open_lower_halfline_equalities);
  DO_TEST(open_upper_halfline_equalities);
  DO_TEST(closed_upper_halfline_equalities);
  DO_TEST(closed_lower_halfline_equalities);
  DO_TEST(mixed_positive_endpoint_equalities);
  DO_TEST(mixed_negative_endpoint_equalities);
  DO_TEST(strict_open_lower_boundary);
  DO_TEST(strict_closed_lower_boundary);
  DO_TEST(strict_open_upper_boundary);
  DO_TEST(strict_closed_upper_boundary);
  DO_TEST(singleton_strict_endpoint_saturation);
  DO_TEST(open_interval_boundary_ordering);
  DO_TEST(one_sided_box_inequalities_cross_an_interior_threshold);
  DO_TEST(closed_box_endpoint_cuts_have_nonempty_boundary_faces);
  DO_TEST(unbounded_mixed_affine_box_forms_have_literal_halfline_images);
  DO_TEST(constant_box_inequalities_distinguish_truth_and_saturation);
  DO_TEST(box_constraint_dimension_rejections_leave_valid_queries_usable);
  DO_TEST(box_constraint_relations_follow_release_and_coordinate_renumbering);
  DO_TEST(constant_box_constraints_classify_equality_before_sign);
  DO_TEST(constant_box_equality_congruences_preserve_vacuous_relations);
END_MAIN
