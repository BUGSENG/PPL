/* Test Octagonal_Shape::affine_dimension().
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

  TOctagonal_Shape oct(3);

  oct.add_constraint(x <= 2);
  oct.add_constraint(x - y == 3);
  oct.add_constraint(y <= 2);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

bool
test02() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);

  oct.add_constraint(A <= 5);
  oct.add_constraint(A - B == 3);
  oct.add_constraint(C <= 2);
  oct.add_constraint(E - D == 2);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 3);

  return ok;
}

bool
test03() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);

  oct.add_constraint(A == 5);
  oct.add_constraint(A - B == 3);
  oct.add_constraint(C <= 2);
  oct.add_constraint(E - D == 2);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

bool
test04() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 3);
  oct.add_constraint(B - A <= -5);
  oct.add_constraint(-B <= 2);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 0);

  return ok;
}

bool
test05() {
  TOctagonal_Shape oct(2, EMPTY);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 0);

  return ok;
}

bool
test06() {
  TOctagonal_Shape oct(2);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

bool
test07() {
  Variable A(0);
  Variable B(1);
  Variable D(3);

  TOctagonal_Shape oct(4);
  oct.add_constraint(A <= 1);
  oct.add_constraint(A - D == 8);
  oct.add_constraint(B <= 7);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 3);

  return ok;
}

bool
test08() {
  Variable A(0);
  Variable B(1);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);
  oct.add_constraint(A == 1);
  oct.add_constraint(E == 1);
  oct.add_constraint(A - D == 8);
  oct.add_constraint(B <= 7);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

bool
test09() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A == 0);
  oct.add_constraint(B == 2);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 0);

  return ok;
}

bool
test10() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(7);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B == 2);
  oct.add_constraint(B - A <= -6);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

   bool ok = (affine_dim == 0);

  return ok;
}

bool
test11() {
  TOctagonal_Shape oct(0, UNIVERSE);

  const dimension_type affine_dim = oct.affine_dimension();

  print_constraints(oct, "*** oct ***");

  return affine_dim == 0;
}

// Literal generators and a separately proved equality rank are the oracle.
bool
check_signed_affine_dimension(const TOctagonal_Shape& source,
                               const C_Polyhedron& literal,
                               dimension_type expected_dimension) {
  const TOctagonal_Shape saved(source);
  TOctagonal_Shape first(source);
  const dimension_type first_dimension = first.affine_dimension();
  const bool first_ok = first_dimension == expected_dimension;
  const C_Polyhedron actual(first);
  TOctagonal_Shape copied(first);
  const dimension_type repeated_dimension = copied.affine_dimension();
  return first_ok && repeated_dimension == expected_dimension
    && first.OK() && copied.OK() && saved.OK() && literal.OK()
    && first.space_dimension() == literal.space_dimension()
    && actual == literal && C_Polyhedron(copied) == literal
    && C_Polyhedron(source) == literal && source == saved;
}

bool
signed_chain_and_free_tail() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B == 1);
  source.add_constraint(A + C == 4);
  source.add_constraint(2*D == 1);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(2*A + 6*C + D, 2));
  literal.add_generator(line(A + B - C));
  literal.add_generator(line(E));
  return check_signed_affine_dimension(source, literal, 2);
}

bool
two_free_signed_classes() {
  const Variable A(0), B(1), C(2), D(3), E(4), F(5);
  TOctagonal_Shape source(6);
  source.add_constraint(A - B == 2);
  source.add_constraint(C + D == -1);
  source.add_constraint(2*E == 3);
  C_Polyhedron literal(6, EMPTY);
  literal.add_generator(point(4*A - 2*C + 3*E, 2));
  literal.add_generator(line(A + B));
  literal.add_generator(line(C - D));
  literal.add_generator(line(F));
  return check_signed_affine_dimension(source, literal, 3);
}

bool
signed_class_with_two_fixed_coordinates() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B == 1);
  source.add_constraint(A + C == 4);
  source.add_constraint(2*D == 1);
  source.add_constraint(2*E == -3);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(2*A + 6*C + D - 3*E, 2));
  literal.add_generator(line(A + B - C));
  return check_signed_affine_dimension(source, literal, 1);
}

bool
anchored_reflected_class() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B == 1);
  source.add_constraint(A + C == 4);
  source.add_constraint(2*A == 3);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(3*A + B + 5*C, 2));
  literal.add_generator(line(D));
  literal.add_generator(line(E));
  return check_signed_affine_dimension(source, literal, 2);
}

bool
sparse_signed_class_and_free_axes() {
  const Variable A(0), B(1), C(2), D(3), E(4), F(5), G(6);
  TOctagonal_Shape source(7);
  source.add_constraint(E + B == 3);
  source.add_constraint(G - E == -2);
  source.add_constraint(2*D == 1);
  C_Polyhedron literal(7, EMPTY);
  literal.add_generator(point(6*E + 2*G + D, 2));
  literal.add_generator(line(-B + E + G));
  literal.add_generator(line(A));
  literal.add_generator(line(C));
  literal.add_generator(line(F));
  return check_signed_affine_dimension(source, literal, 4);
}

bool
coupled_equality_class_slab() {
  const Variable A(0), B(1), C(2), D(3), E(4), F(5);
  TOctagonal_Shape source(6);
  source.add_constraint(A - B == 2);
  source.add_constraint(C + D == -1);
  source.add_constraint(2*E == 3);
  source.add_constraint(B + C >= -2);
  source.add_constraint(B + C <= 4);
  C_Polyhedron literal(6, EMPTY);
  literal.add_generator(point(4*A - 4*C + 2*D + 3*E, 2));
  literal.add_generator(point(4*A + 8*C - 10*D + 3*E, 2));
  literal.add_generator(line(A + B - C + D));
  literal.add_generator(line(F));
  return check_signed_affine_dimension(source, literal, 3);
}

bool
queried_class_then_fixed_dimension() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B == 1);
  source.add_constraint(A + C == 4);
  source.add_constraint(2*D == 1);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(2*A + 6*C + D, 2));
  literal.add_generator(line(A + B - C));
  literal.add_generator(line(E));
  bool ok = check_signed_affine_dimension(source, literal, 2);
  TOctagonal_Shape fixed(source);
  fixed.add_constraint(2*B == 1);
  C_Polyhedron fixed_literal(5, EMPTY);
  fixed_literal.add_generator(point(3*A + B + 5*C + D, 2));
  fixed_literal.add_generator(line(E));
  ok &= check_signed_affine_dimension(fixed, fixed_literal, 1);
  ok &= check_signed_affine_dimension(source, literal, 2);
  return ok;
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
  DO_TEST(signed_chain_and_free_tail);
  DO_TEST(two_free_signed_classes);
  DO_TEST(signed_class_with_two_fixed_coordinates);
  DO_TEST(anchored_reflected_class);
  DO_TEST(sparse_signed_class_and_free_axes);
  DO_TEST(coupled_equality_class_slab);
  DO_TEST(queried_class_then_fixed_dimension);
END_MAIN

