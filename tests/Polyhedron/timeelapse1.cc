/* Test Polyhedron::time_elapse_assign().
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
square_time_elapse_with_horizontal_free_rates() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(x >= 1);
  ph1.add_constraint(x <= 3);
  ph1.add_constraint(y >= 1);
  ph1.add_constraint(y <= 3);

  C_Polyhedron ph2(2);
  ph2.add_constraint(y == 5);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.time_elapse_assign(ph2);

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point(y));
  known_result.add_generator(ray(y));
  known_result.add_generator(line(x));

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** ph1_time_elapse_assign(ph2) ***");

  return ok;
}

bool
empty_argument_absorbs_time_elapse() {
  C_Polyhedron ph1(0, EMPTY);
  C_Polyhedron ph2;

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.time_elapse_assign(ph2);

  C_Polyhedron ph3(2, EMPTY);
  C_Polyhedron ph4(2);

  print_constraints(ph3, "*** ph3 ***");
  print_constraints(ph4, "*** ph4 ***");

  ph3.time_elapse_assign(ph4);

  C_Polyhedron ph5(2);
  C_Polyhedron ph6(2, EMPTY);

  print_constraints(ph5, "*** ph5 ***");
  print_constraints(ph6, "*** ph6 ***");

  ph5.time_elapse_assign(ph6);

  bool ok = ph1.is_empty() && ph3.is_empty() && ph5.is_empty();

  print_generators(ph1, "*** ph1_time_elapse_assign(ph2) ***");
  print_generators(ph3, "*** ph3_time_elapse_assign(ph4) ***");
  print_generators(ph5, "*** ph5_time_elapse_assign(ph6) ***");

  return ok;
}

bool
zero_rate_preserves_segment() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point(A));
  gs1.insert(point(A + B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point(0*B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  ph1.time_elapse_assign(ph2);

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** ph1 ***");

  return ok;
}

bool
zero_dimensional_empty_rate_absorbs_time_elapse() {
  C_Polyhedron ph1;
  C_Polyhedron ph2(0, EMPTY);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.time_elapse_assign(ph2);

  C_Polyhedron known_result(0, EMPTY);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.time_elapse_assign(ph2) ***");

  return ok;
}

bool
time_elapse_agrees_for_pending_constraint_and_generator_histories() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.generators();
  ph1.add_constraint(A == 0);
  ph1.add_constraint(B == 0);

  C_Polyhedron ph2(2);
  ph2.generators();
  ph2.add_constraint(A == 2);
  ph2.add_constraint(B == 2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.time_elapse_assign(ph2);

  C_Polyhedron ph3(2, EMPTY);
  ph3.add_generator(point());
  ph3.constraints();

  C_Polyhedron ph4(2, EMPTY);
  ph4.add_generator(point(2*A + 2*B));

  print_generators(ph3, "*** ph3 ***");
  print_generators(ph4, "*** ph4 ***");

  ph3.time_elapse_assign(ph4);

  bool ok = (ph1 ==  ph3);

  print_generators(ph1, "*** after ph1.time_elapse_assign(ph2) ***");
  print_generators(ph3, "*** after ph3.time_elapse_assign(ph4) ***");

  return ok;
}

bool
disjunctive_time_elapse_preserves_each_component() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2);

  ph1.add_constraint(x >= 0);
  ph1.add_constraint(y >= 0);
  ph1.add_constraint(x + y - 2 <= 0);

  C_Polyhedron ph2(2);

  ph2.add_constraint(x == -1);
  ph2.add_constraint(y == -1);

  Pointset_Powerset<C_Polyhedron> ps1(2, EMPTY);
  ps1.add_disjunct(ph1);
  ps1.add_disjunct(ph2);

  C_Polyhedron ph3(2);

  ph3.add_constraint(x >= 2);
  ph3.add_constraint(x <= 4);
  ph3.add_constraint(y == 3);

  Pointset_Powerset<C_Polyhedron> ps2(2, EMPTY);
  ps2.add_disjunct(ph3);

  print_constraints(ps1, "*** ps1 ***");
  print_constraints(ps2, "*** ps2 ***");

  ps1.time_elapse_assign(ps2);

  Generator_System known_gs;
  known_gs.insert(point());
  known_gs.insert(point(2*x));
  known_gs.insert(point(2*y));
  known_gs.insert(ray(2*x + 3*y));
  known_gs.insert(ray(4*x + 3*y));

  C_Polyhedron known_ph1(known_gs);

  known_gs.clear();
  known_gs.insert(point(-x - y));
  known_gs.insert(ray(2*x + 3*y));
  known_gs.insert(ray(4*x + 3*y));
  C_Polyhedron known_ph2(known_gs);

  Pointset_Powerset<C_Polyhedron> known_result(2, EMPTY);
  // Inserting out of order on purpose.
  known_result.add_disjunct(known_ph2);
  known_result.add_disjunct(known_ph1);

  bool ok = (ps1 == known_result);

  print_constraints(ps1, "*** ps1.time_elapse_assign(ps2) ***");

  return ok;
}

} // namespace


namespace {
bool generator_only_segment_and_line_histories_have_literal_signed_ray_images() {
  const Variable A(0),B(1),C(2);
  for (bool reverse : {false,true}) for (int direction : {-1,1}) {
    Generator_System points;points.set_space_dimension(3);
    if (reverse) { points.insert(point(3*A+2*B));points.insert(point(A+2*B)); }
    else { points.insert(point(A+2*B));points.insert(point(3*A+2*B)); }
    points.insert(line(C));
    C_Polyhedron input(points);
    Generator_System rates;rates.set_space_dimension(3);
    rates.insert(point(direction*A));const C_Polyhedron velocity(rates);
    input.time_elapse_assign(velocity);
    C_Polyhedron expected(3);expected.add_constraint(B==2);
    expected.add_constraint(direction>0 ? A>=1 : A<=3);
    if (input!=expected || !input.OK() || velocity!=C_Polyhedron(rates))return false;
  }
  return true;
}
bool independent_velocity_vertices_generate_the_literal_positive_quadrant() {
  const Variable A(0),B(1),C(2);
  for (bool reverse : {false,true}) {
    Generator_System initial;initial.insert(point(A+2*B+3*C));
    C_Polyhedron input(initial);
    Generator_System rates;rates.set_space_dimension(3);
    rates.insert(point(reverse ? B : A));rates.insert(point(reverse ? A : B));
    const C_Polyhedron velocity(rates);
    input.time_elapse_assign(velocity);
    C_Polyhedron expected(3);expected.add_constraint(A>=1);
    expected.add_constraint(B>=2);expected.add_constraint(C==3);
    // lambda=a+b and q=(a,b)/(a+b) realize every nonzero quadrant
    // displacement; lambda=0 realizes its origin.
    if (input!=expected || !input.OK() || velocity!=C_Polyhedron(rates))return false;
  }
  return true;
}
bool signed_time_elapse_preserves_the_initial_open_extreme_that_cannot_be_crossed() {
  const Variable A(0),B(1);
  for (bool open_lower : {false,true}) for (bool open_upper : {false,true})
    for (int direction : {-1,1}) {
      NNC_Polyhedron input(2);input.add_constraint(B==2);
      input.add_constraint(open_lower ? A>1 : A>=1);
      input.add_constraint(open_upper ? A<3 : A<=3);
      Generator_System rates;rates.set_space_dimension(2);rates.insert(point(direction*A));
      const NNC_Polyhedron velocity(rates);
      input.time_elapse_assign(velocity);
      NNC_Polyhedron expected(2);expected.add_constraint(B==2);
      if (direction>0)expected.add_constraint(open_lower ? A>1 : A>=1);
      else expected.add_constraint(open_upper ? A<3 : A<=3);
      if (input!=expected || !input.OK())return false;
    }
  return true;
}
bool time_elapse_admission_and_empty_histories_keep_literal_sets() {
  const Variable A(0);
  for (dimension_type dim : {0U,1U,3U}) for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    C_Polyhedron input(dim,kind);const C_Polyhedron before(input),wrong(dim+1,EMPTY);
    bool caught=false;try { input.time_elapse_assign(wrong); }
    catch (const std::invalid_argument&) { caught=true; }
    if (!caught || input!=before)return false;
    Generator_System rates;rates.set_space_dimension(dim);rates.insert(point());
    const C_Polyhedron zero(rates);input.time_elapse_assign(zero);
    if (input!=before || !input.OK())return false;
    const C_Polyhedron empty(dim,EMPTY);input.time_elapse_assign(empty);
    if (!input.is_empty())return false;
  }
  C_Polyhedron latent(2);latent.add_constraint(A==1);latent.add_constraint(A==2);
  C_Polyhedron current(2);current.add_constraint(A>=0);
  current.time_elapse_assign(latent);
  if (!current.is_empty() || !latent.is_empty())return false;
#ifndef DERIVED_TEST
  C_Polyhedron closed(2);const NNC_Polyhedron open(2);
  bool caught=false;try { closed.time_elapse_assign(open); }
  catch (const std::invalid_argument&) { caught=true; }
  if (!caught || closed!=C_Polyhedron(2))return false;
#endif // !defined(DERIVED_TEST)
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(square_time_elapse_with_horizontal_free_rates);
  DO_TEST(empty_argument_absorbs_time_elapse);
  DO_TEST(zero_rate_preserves_segment);
  DO_TEST(zero_dimensional_empty_rate_absorbs_time_elapse);
  DO_TEST(time_elapse_agrees_for_pending_constraint_and_generator_histories);
  DO_TEST(disjunctive_time_elapse_preserves_each_component);
  DO_TEST(generator_only_segment_and_line_histories_have_literal_signed_ray_images);
  DO_TEST(independent_velocity_vertices_generate_the_literal_positive_quadrant);
  DO_TEST(signed_time_elapse_preserves_the_initial_open_extreme_that_cannot_be_crossed);
  DO_TEST(time_elapse_admission_and_empty_histories_keep_literal_sets);
END_MAIN
