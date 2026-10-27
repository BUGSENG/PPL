/* Test operator==(const Polyhedron&, const Polyhedron&).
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

/*!
 * @verifies PPL-SPEC-001331
 */
bool
differently_scaled_constraints_describe_same_polygon() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(100*A-100*B <= 0);
  ph1.add_constraint(-100*A <= -300);
  ph1.add_constraint(-100*B <= -300);
  ph1.add_constraint(100*A <= 30400);
  ph1.add_constraint(100*B <= 30400);
  ph1.add_constraint(-258*A+209*B <= 7093);
  ph1.add_constraint(258*A-209*B <= 8907);
  ph1.add_constraint(151*A-214*B <= 5393);
  ph1.add_constraint(-151*A+214*B <= 10606);

  C_Polyhedron ph2(2);
  ph2.add_constraint(258*A - 209*B >= -7093);
  ph2.add_constraint(151*A - 214*B >= -10606);
  ph2.add_constraint(A >= 3);
  ph2.add_constraint(-A + B >= 0);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  bool ok = (ph1 == ph2);

  return ok;
}


// Equal numbers of facets and generators do not imply equal lineality.
/*!
 * @verifies PPL-SPEC-001331
 */
bool
equal_generator_counts_do_not_hide_different_lineality() {
  for (Representation representation : {DENSE, SPARSE}) {
    for (const unsigned first_coordinate : {0u, 1u}) {
      const Variable x(first_coordinate), y(1 - first_coordinate);
      Generator_System strip_generators(representation);
      strip_generators.insert(point(0*x + 0*y));
      strip_generators.insert(point(x));
      strip_generators.insert(line(y));
      C_Polyhedron strip(strip_generators);
      Generator_System quadrant_generators(representation);
      quadrant_generators.insert(point(0*x + 0*y));
      quadrant_generators.insert(ray(x));
      quadrant_generators.insert(ray(y));
      C_Polyhedron quadrant(quadrant_generators);
      // The strip has two point generators and one line; the quadrant
      // has one point and two rays. Both have two nontrivial inequalities.
      (void) strip.minimized_constraints();
      (void) strip.minimized_generators();
      (void) quadrant.minimized_constraints();
      (void) quadrant.minimized_generators();
      if (strip == quadrant || quadrant == strip
          || !strip.relation_with(point(-y))
                .implies(Poly_Gen_Relation::subsumes())
          || quadrant.relation_with(point(-y))
                .implies(Poly_Gen_Relation::subsumes())
          || strip.relation_with(point(2*x))
                .implies(Poly_Gen_Relation::subsumes())
          || !quadrant.relation_with(point(2*x))
                .implies(Poly_Gen_Relation::subsumes())
          || !strip.OK() || !quadrant.OK()) {
        nout << "Different lineality, representation = " << representation
             << ", first coordinate = " << first_coordinate << endl;
        print_generators(strip, "*** strip ***");
        print_generators(quadrant, "*** quadrant ***");
        return false;
      }
      C_Polyhedron literal_strip(2);
      literal_strip.add_constraint(x >= 0);
      literal_strip.add_constraint(x <= 1);
      C_Polyhedron literal_quadrant(2);
      literal_quadrant.add_constraint(x >= 0);
      literal_quadrant.add_constraint(y >= 0);
      if (strip != literal_strip || quadrant != literal_quadrant) {
        nout << "The generator constructions disagree with their literal "
             << "strip or quadrant constraints." << endl;
        return false;
      }

      const Variable z(2);
      Generator_System cylinder_generators(representation);
      cylinder_generators.insert(point());
      cylinder_generators.insert(point(2*x));
      cylinder_generators.insert(point(3*x + y));
      cylinder_generators.insert(point(x + 3*y));
      cylinder_generators.insert(point(2*y));
      cylinder_generators.insert(line(z));
      C_Polyhedron cylinder(cylinder_generators);
      Generator_System prism_generators(representation);
      prism_generators.insert(point());
      prism_generators.insert(point(4*x));
      prism_generators.insert(point(4*y));
      prism_generators.insert(point(z));
      prism_generators.insert(point(4*x + z));
      prism_generators.insert(point(4*y + z));
      C_Polyhedron prism(prism_generators);
      // A pentagon times R has five facets, five point generators and a line.
      // A triangular prism has five facets and six vertices. Thus equal
      // description sizes must not hide their different lineality spaces.
      (void) cylinder.minimized_constraints();
      (void) cylinder.minimized_generators();
      (void) prism.minimized_constraints();
      (void) prism.minimized_generators();
      if (cylinder == prism || prism == cylinder
          || !cylinder.relation_with(point(-z))
                .implies(Poly_Gen_Relation::subsumes())
          || prism.relation_with(point(-z))
                .implies(Poly_Gen_Relation::subsumes())
          || cylinder.relation_with(point(4*x))
                .implies(Poly_Gen_Relation::subsumes())
          || !prism.relation_with(point(4*x))
                .implies(Poly_Gen_Relation::subsumes())
          || !cylinder.OK() || !prism.OK()) {
        nout << "Cylinder/prism lineality, representation = " << representation
             << ", first coordinate = " << first_coordinate << endl;
        print_generators(cylinder, "*** pentagonal cylinder ***");
        print_generators(prism, "*** triangular prism ***");
        return false;
      }
      C_Polyhedron literal_cylinder(3);
      literal_cylinder.add_constraint(x >= 0);
      literal_cylinder.add_constraint(y >= 0);
      literal_cylinder.add_constraint(x - y <= 2);
      literal_cylinder.add_constraint(x + y <= 4);
      literal_cylinder.add_constraint(y - x <= 2);
      C_Polyhedron literal_prism(3);
      literal_prism.add_constraint(x >= 0);
      literal_prism.add_constraint(y >= 0);
      literal_prism.add_constraint(x + y <= 4);
      literal_prism.add_constraint(z >= 0);
      literal_prism.add_constraint(z <= 1);
      if (cylinder != literal_cylinder || prism != literal_prism) {
        nout << "The cylinder or prism disagrees with its literal constraints."
             << endl;
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST_F32(differently_scaled_constraints_describe_same_polygon);
  DO_TEST(equal_generator_counts_do_not_hide_different_lineality);
END_MAIN
