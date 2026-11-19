/* Test the MIP_Problem class.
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
#include <initializer_list>
#include <algorithm>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001476
*/
bool
integer_polygon_maximum_and_minimum_witnesses() {
  Variable A(0);
  Variable B(1);

  // Feasible region.
  Constraint_System cs;
  cs.insert(-2*A - B >= -5);
  cs.insert(4*A -4*B >= -5);
  cs.insert(A >= 0);
  cs.insert(B >= 0);

  // All integer variables.
  Variables_Set ivs(A, B);

  // Objective function.
  Linear_Expression cost(A - 2*B);

  MIP_Problem mip(cs.space_dimension(), cs.begin(), cs.end(), ivs, cost,
                  MAXIMIZATION);
  if (mip.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  Generator pg = mip.optimizing_point();
  nout << "Optimizing point = ";
  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << pg << endl;

  mip.set_optimization_mode(MINIMIZATION);

  if (mip.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  pg = mip.optimizing_point();
  nout << "Optimizing point = ";
  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << pg << endl;

  return true;
}

/*!
  \brief Check solve large coefficient mixed integer fixture.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001476
*/
bool
solve_large_coefficient_mixed_integer_fixture() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs;
  cs.insert(Coefficient("-3152519739159347")*A
            - Coefficient("4503599627370496")*B
            >= Coefficient("-2837267765243412480"));
  cs.insert(Coefficient("-14411518807585588")*A
            - Coefficient("3602879701896397")*B
            >= Coefficient("-19455550390240542720"));
  cs.insert(Coefficient("6325070415853456823515479584966165845298645305129441198653167438357198111499854590373761990669910140474596183259900372230931523043306046152094168748148078435047419508642698792639590866940413010663742739952273283392562733857021646831815729864036236135650314266011211548510419206725953204130822734645187695728365866909171712")*A
            >= Coefficient("134217729"));
  cs.insert(B >= 20);
  cs.insert(-B >= -500);

  // Integer variables.
  Variables_Set ivs(A);

  // Cost function
  Linear_Expression cost(-4*A - B);

  MIP_Problem mip = MIP_Problem(cs.space_dimension(),
                                cs.begin(), cs.end(),
                                ivs,
                                cost,
                                MINIMIZATION);

  Generator pg = mip.optimizing_point();
  nout << "Optimizing point = ";
  print_generator(pg);

  Coefficient num;
  Coefficient den;
  mip.evaluate_objective_function(pg, num, den);
  nout << "Optimum value = " << num << "/" << den << endl;

  return true;
}

/*!
  @verifies PPL-SPEC-001468
*/
bool
default_zero_dimensional_problem_has_origin_optimum() {
  MIP_Problem mip = MIP_Problem();

  if (mip.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  Generator pg = mip.optimizing_point();
  nout << "Optimizing point = ";
  print_generator(pg);
  Generator pg_kr = point();
  if (pg != pg_kr)
    return false;
  return true;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
*/
bool
scalar_constraint_changes_zero_dimensional_feasibility() {
  MIP_Problem mip = MIP_Problem();
  mip.add_constraint(Linear_Expression::zero() <= 1);

  if (mip.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  Generator pg = mip.optimizing_point();
  Generator pg_kr = point();
  if (pg != pg_kr)
    return false;
  mip.add_constraint(Linear_Expression::zero() >= 1);
  return !mip.is_satisfiable();
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
integer_polygon_optimum_is_literal_vertex() {
  Variable A(0);
  Variable B(1);

  // Feasible region.
  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A <= 3);
  cs.insert(B >= 0);
  cs.insert(-A - B >= -8);
  cs.insert(-A - 3*B >= -18);
  cs.insert(-A + B >= -4);

  // All integer variables.
  Variables_Set ivs(A, B);

  // Cost function.
  Linear_Expression cost(A + B);

  MIP_Problem mip(cs.space_dimension(), cs.begin(), cs.end(), ivs, cost,
                  MAXIMIZATION);

  if (mip.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  Generator pg = mip.optimizing_point();
  nout << "Optimizing point = ";
  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << pg << endl;

  return pg == point(3*A + 5*B);
}

/*! \brief Checks the exact vertex and value of a small rational optimum.
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
bool
exact_steepest_edge_pricing_returns_rational_vertex() {
  Variable A(0);
  Variable B(1);

  // Feasible region.
  Constraint_System cs;
  cs.insert(-A - 3*B >= -4);
  cs.insert(-5*A - B >= -5);
  cs.insert(-3*A - 2*B >= -2);
  cs.insert(A + 3*B >= -1);
  cs.insert(2*A - B >= -2);

  // Cost function.
  Linear_Expression cost(A + B);

  MIP_Problem mip(cs.space_dimension(), cs.begin(), cs.end(), cost,
                  MAXIMIZATION);
  // Exercise exact steepest-edge pricing at a nonintegral optimum.
  mip.set_control_parameter(MIP_Problem::PRICING_STEEPEST_EDGE_EXACT);

  if (mip.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  Generator pg = mip.optimizing_point();
  nout << "Optimizing point = ";
  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << pg << endl;

  Coefficient numerator, denominator;
  mip.optimal_value(numerator, denominator);
  return pg == point(-2*A + 10*B, 7) && numerator == 8 && denominator == 7;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
optimal_value_with_half_integral_unused_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  // Feasible region.
  Constraint_System cs;
  cs.insert(A + B >= 0);
  cs.insert(B >= 0);
  cs.insert(B == 3);
  cs.insert(2*C + 2*D == 9);

  // Cost function.
  Linear_Expression cost(10*A + 6*B);

  MIP_Problem mip(cs.space_dimension(), cs.begin(), cs.end(), cost,
                  MINIMIZATION);

  if (mip.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  Generator pg = mip.optimizing_point();
  nout << "Optimizing point = ";
  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << pg << endl;

  Coefficient num;
  Coefficient den;
  mip.optimal_value(num, den);
  nout << "Optimum value = " << num << "/" << den << endl;
  Coefficient num_kr = -12;
  Coefficient den_kr = 1;

  return num == num_kr && den == den_kr;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
negative_integer_optimum_has_certified_witness() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  // Feasible region.
  Constraint_System cs;
  cs.insert(Coefficient("2251799813685248")*A
            >= -Coefficient("5895288448651847"));
  cs.insert(Coefficient("5895288437392848")*A
            + Coefficient("3643488632714799")*B
            - Coefficient("2251799813685248")*C
            >= -Coefficient("19077554137963492"));
  cs.insert(Coefficient("5895288437392848")*A
            + Coefficient("3643488632714799")*B
            + Coefficient("2251799813685248")*C
            >= -Coefficient("19077554137963492"));
  cs.insert(Coefficient("11790576874785696")*A
            + Coefficient("4503599627370496")*B
            + Coefficient("7286977274436797")*D
            >= -Coefficient("38155108284934184"));
  cs.insert(Coefficient("11790576874785696")*A
            + Coefficient("4503599627370496")*B
            - Coefficient("7286977274436797")*D
            >= -Coefficient("38155108284934184"));
  cs.insert(Coefficient("11790576879289294")*A
            + Coefficient("7286977274436797")*C
            + Coefficient("4503599627370496")*D
            >= -Coefficient("38155108289437784"));
  cs.insert(Coefficient("11790576879289294")*A
            + Coefficient("7286977274436797")*C
            - Coefficient("4503599627370496")*D
            >= -Coefficient("38155108289437784"));
  cs.insert(Coefficient("11790576879289294")*A
            - Coefficient("7286977274436797")*C
            + Coefficient("4503599627370496")*D
            >= -Coefficient("38155108289437784"));
  cs.insert(Coefficient("11790576879289294")*A
            - Coefficient("7286977274436797")*C
            - Coefficient("4503599627370496")*D
            >= -Coefficient("38155108289437784"));
  cs.insert(Coefficient("2947644225451823")*A
            - Coefficient("1125899906842624")*B
            + Coefficient("1821744319735099")*D
            >= -Coefficient("9538777088122044"));
  cs.insert(Coefficient("11790576892800094")*A
            - Coefficient("4503599627370496")*B
            - Coefficient("7286977274436797")*D
            >= -Coefficient("38155108325466584"));
  cs.insert(Coefficient("5895288437392848")*A
            - Coefficient("3643488630462999")*B
            + Coefficient("2251799813685248")*C
            >= -Coefficient("19077554133459892"));
  cs.insert(Coefficient("2947644218696424")*A
            - Coefficient("1821744320860999")*B
            - Coefficient("1125899906842624")*C
            >= -Coefficient("9538777072359446"));
  cs.insert(Coefficient("7286977269933197")*A
            + Coefficient("11790576924325290")*B
            + Coefficient("4503599627370496")*D
            >= -Coefficient("38155108379509776"));
  cs.insert(Coefficient("7286977269933197")*A
            + Coefficient("11790576924325290")*B
            - Coefficient("4503599627370496")*D
            >= -Coefficient("38155108379509776"));
  const Coefficient objective_scale("562949953421312");
  const Coefficient objective_bound("-2947644226577723");
  cs.insert(objective_scale*(A + B + C + D) >= objective_bound);
  cs.insert(Coefficient("562949953421312")*A
            + Coefficient("562949953421312")*B
            + Coefficient("562949953421312")*C
            - Coefficient("562949953421312")*D
            >= -Coefficient("2947644226577723"));
  cs.insert(Coefficient("562949953421312")*A
            + Coefficient("562949953421312")*B
            - Coefficient("562949953421312")*C
            + Coefficient("562949953421312")*D
            >= -Coefficient("2947644225451823"));
  cs.insert(Coefficient("562949953421312")*A
            + Coefficient("562949953421312")*B
            - Coefficient("562949953421312")*C
            - Coefficient("562949953421312")*D
            >= -Coefficient("2947644225451823"));
  cs.insert(Coefficient("7286977269933197")*A
            + Coefficient("4503599627370496")*B
            + Coefficient("11790576865778496")*C
            >= -Coefficient("38155108266919784"));
  cs.insert(Coefficient("7286977251918799")*A
            + Coefficient("4503599627370496")*B
            - Coefficient("11790576870282096")*C
            >= -Coefficient("38155108244401792"));
  cs.insert(Coefficient("1821744320860999")*A
            + Coefficient("1125899906842624")*C
            + Coefficient("2947644226577723")*D
            >= -Coefficient("9538777093751544"));
  cs.insert(Coefficient("1821744320860999")*A
            + Coefficient("1125899906842624")*C
            - Coefficient("2947644226577723")*D
            >= -Coefficient("9538777093751544"));
  cs.insert(Coefficient("1821744320860999")*A
            - Coefficient("1125899906842624")*C
            + Coefficient("2947644228829523")*D
            >= -Coefficient("9538777096003344"));
  cs.insert(Coefficient("1821744320860999")*A
            - Coefficient("1125899906842624")*C
            - Coefficient("2947644228829523")*D
            >= -Coefficient("9538777096003344"));
  cs.insert(Coefficient("3643488664239996")*A
            - Coefficient("2251799813685248")*B
            + Coefficient("5895288468918045")*C
            >= -Coefficient("19077554257308884"));
  cs.insert(Coefficient("3643488652980997")*A
            - Coefficient("2251799813685248")*B
            - Coefficient("5895288468918045")*C
            >= -Coefficient("19077554232539084"));
  cs.insert(Coefficient("562949953421312")*A
            - Coefficient("562949953421312")*B
            + Coefficient("562949953421312")*C
            + Coefficient("562949953421312")*D
            >= -Coefficient("2947644226577723"));
  cs.insert(Coefficient("562949953421312")*A
            - Coefficient("562949953421312")*B
            + Coefficient("562949953421312")*C
            - Coefficient("562949953421312")*D
            >= -Coefficient("2947644229392473"));
  cs.insert(Coefficient("562949953421312")*A
            - Coefficient("562949953421312")*B
            - Coefficient("562949953421312")*C
            + Coefficient("562949953421312")*D
            >= -Coefficient("2947644227140673"));
  cs.insert(Coefficient("562949953421312")*A
            - Coefficient("562949953421312")*B
            - Coefficient("562949953421312")*C
            - Coefficient("562949953421312")*D
            >= -Coefficient("2947644227703623"));
  cs.insert(Coefficient("7286977314969193")*A
            - Coefficient("11790576906310892")*B
            + Coefficient("4503599627370496")*D
            >= -Coefficient("38155108447063768"));
  cs.insert(Coefficient("3643488655232797")*A
            - Coefficient("5895288446400047")*B
            - Coefficient("2251799813685248")*D
            >= -Coefficient("19077554203265688"));
  cs.insert(Coefficient("4503599627370496")*A
            + Coefficient("11790576753188506")*B
            + Coefficient("7286977179861205")*C
            >= -Coefficient("38155107920142616"));
  cs.insert(Coefficient("4503599627370496")*A
            + Coefficient("11790576766699304")*B
            - Coefficient("7286977179861205")*C
            >= -Coefficient("38155107965178608"));
  cs.insert(Coefficient("4503599627370496")*A
            + Coefficient("7286977157343207")*B
            + Coefficient("11790576712656108")*D
            >= -Coefficient("38155107816559824"));
  cs.insert(Coefficient("2251799813685248")*A
            + Coefficient("3643488592182402")*B
            - Coefficient("5895288374342453")*D
            >= -Coefficient("19077553960071308"));
  cs.insert(Coefficient("4503599627370496")*A
            + Coefficient("11790576753188506")*C
            + Coefficient("7286977175357605")*D
            >= -Coefficient("38155107924646216"));
  cs.insert(Coefficient("2251799813685248")*A
            + Coefficient("5895288390105051")*C
            - Coefficient("3643488594434202")*D
            >= -Coefficient("19077553996100104"));
  cs.insert(Coefficient("2251799813685248")*A
            - Coefficient("5895288421630249")*C
            + Coefficient("3643488619204000")*D
            >= -Coefficient("19077554088423896"));
  cs.insert(Coefficient("4503599627370496")*A
            - Coefficient("11790576865778496")*C
            - Coefficient("7286977247415199")*D
            >= -Coefficient("38155108244401792"));
  cs.insert(Coefficient("4503599627370496")*A
            - Coefficient("7286977247415199")*B
            + Coefficient("11790576888296494")*D
            >= -Coefficient("38155108307452184"));
  cs.insert(Coefficient("2251799813685248")*A
            - Coefficient("3643488639470198")*B
            - Coefficient("5895288464414445")*D
            >= -Coefficient("19077554210021088"));
  cs.insert(Coefficient("2251799813685248")*A
            - Coefficient("5895288428385648")*B
            + Coefficient("3643488630462999")*C
            >= -Coefficient("19077554131208092"));
  cs.insert(Coefficient("4503599627370496")*A
            - Coefficient("11790576843260498")*B
            - Coefficient("7286977224897201")*C
            >= -Coefficient("38155108163336992"));
  cs.insert(Coefficient("1125899906842624")*B
            >= -Coefficient("2947644227703623"));
  cs.insert(Coefficient("5895288459910846")*B
            + Coefficient("2251799813685248")*C
            + Coefficient("3643488630462999")*D
            >= -Coefficient("19077554198762088"));
  cs.insert(Coefficient("5895288457659046")*B
            + Coefficient("2251799813685248")*C
            - Coefficient("3643488628211199")*D
            >= -Coefficient("19077554189754888"));
  cs.insert(Coefficient("11790576915318092")*B
            - Coefficient("4503599627370496")*C
            + Coefficient("7286977269933197")*D
            >= -Coefficient("38155108393020576"));
  cs.insert(Coefficient("5895288457659046")*B
            - Coefficient("2251799813685248")*C
            - Coefficient("3643488632714799")*D
            >= -Coefficient("19077554187503088"));
  cs.insert(Coefficient("7286977292451195")*B
            + Coefficient("11790576919821692")*C
            + Coefficient("4503599627370496")*D
            >= -Coefficient("38155108433552976"));
  cs.insert(Coefficient("3643488664239996")*B
            + Coefficient("5895288486932443")*C
            - Coefficient("2251799813685248")*D
            >= -Coefficient("19077554304596680"));
  cs.insert(Coefficient("3643488643973798")*B
            - Coefficient("5895288446400047")*C
            + Coefficient("2251799813685248")*D
            >= -Coefficient("19077554180747688"));
  cs.insert(Coefficient("7286977314969193")*B
            - Coefficient("11790576937836090")*C
            - Coefficient("4503599627370496")*D
            >= -Coefficient("38155108510114168"));
  cs.insert(Coefficient("4503599627370496")*B
            + Coefficient("7286977247415199")*C
            + Coefficient("11790576883792894")*D
            >= -Coefficient("38155108289437784"));
  cs.insert(Coefficient("4503599627370496")*B
            + Coefficient("7286977251918799")*C
            - Coefficient("11790576883792894")*D
            >= -Coefficient("38155108280430584"));
  cs.insert(Coefficient("4503599627370496")*B
            - Coefficient("7286977229400801")*C
            + Coefficient("11790576852267696")*D
            >= -Coefficient("38155108181351392"));
  cs.insert(Coefficient("1125899906842624")*D
            >= -Coefficient("2947644225451823"));
  cs.insert(Coefficient("4503599627370496")*B
            - Coefficient("7286977229400801")*C
            - Coefficient("11790576852267696")*D
            >= -Coefficient("38155108167840592"));
  cs.insert(-Coefficient("2251799813685248")*D
            >= -Coefficient("5895288448651847"));
  cs.insert(Coefficient("2251799813685248")*C
            >= -Coefficient("5895288446400047"));
  cs.insert(-Coefficient("2251799813685248")*C
            >= -Coefficient("5895288444148247"));
  cs.insert(-Coefficient("1125899906842624")*B
            + Coefficient("1821744321986899")*C
            + Coefficient("2947644226577723")*D
            >= -Coefficient("9538777088122044"));
  cs.insert(-Coefficient("3643488607945001")*B
            + Coefficient("5895288414874849")*C
            + Coefficient("2251799813685248")*D
            >= -Coefficient("19077554059150500"));
  cs.insert(-Coefficient("4503599627370496")*B
            + Coefficient("7286977292451195")*C
            - Coefficient("11790576906310892")*D
            >= -Coefficient("38155108343480984"));
  cs.insert(-Coefficient("7286977220393601")*B
            + Coefficient("11790576829749698")*C
            - Coefficient("4503599627370496")*D
            >= -Coefficient("38155108086775800"));
  cs.insert(-Coefficient("4503599627370496")*B
            - Coefficient("7286977274436797")*C
            + Coefficient("11790576901807292")*D
            >= -Coefficient("38155108325466584"));
  cs.insert(-Coefficient("3643488605693201")*B
            - Coefficient("5895288414874849")*C
            + Coefficient("2251799813685248")*D
            >= -Coefficient("19077554059150500"));
  cs.insert(-Coefficient("1125899906842624")*B
            - Coefficient("1821744319735099")*C
            - Coefficient("2947644225451823")*D
            >= -Coefficient("9538777079114846"));
  cs.insert(-Coefficient("7286977220393601")*B
            - Coefficient("11790576834253298")*C
            - Coefficient("4503599627370496")*D
            >= -Coefficient("38155108113797400"));
  cs.insert(-Coefficient("5895288462162645")*B
            + Coefficient("2251799813685248")*C
            + Coefficient("3643488639470198")*D
            >= -Coefficient("19077554144718892"));
  cs.insert(-Coefficient("11790576924325290")*B
            - Coefficient("4503599627370496")*C
            + Coefficient("7286977292451195")*D
            >= -Coefficient("38155108320962984"));
  cs.insert(-Coefficient("5895288468918045")*B
            + Coefficient("2251799813685248")*C
            - Coefficient("3643488641721998")*D
            >= -Coefficient("19077554160481492"));
  cs.insert(-Coefficient("11790576928828890")*B
            - Coefficient("4503599627370496")*C
            - Coefficient("7286977292451195")*D
            >= -Coefficient("38155108329970184"));
  cs.insert(-Coefficient("281474976710656")*B
            >= -Coefficient("736911053829681"));
  cs.insert(-Coefficient("4503599627370496")*A
            + Coefficient("11790576658612912")*B
            + Coefficient("7286977125818009")*C
            >= -Coefficient("38155107627408640"));
  cs.insert(-Coefficient("2251799813685248")*A
            + Coefficient("5895288336061856")*B
            - Coefficient("3643488560657205")*C
            >= -Coefficient("19077553829466920"));
  cs.insert(-Coefficient("2251799813685248")*A
            + Coefficient("3643488535887407")*B
            + Coefficient("5895288288774060")*D
            >= -Coefficient("19077553683099932"));
  cs.insert(-Coefficient("7286977274436797")*A
            + Coefficient("11790576766699304")*B
            + Coefficient("4503599627370496")*D
            >= -Coefficient("38155108032732608"));
  cs.insert(-Coefficient("4503599627370496")*A
            + Coefficient("7286977098796411")*B
            - Coefficient("11790576609073318")*D
            >= -Coefficient("38155107483293448"));
  cs.insert(-Coefficient("7286977301458395")*A
            + Coefficient("11790576735174106")*B
            - Coefficient("4503599627370496")*D
            >= -Coefficient("38155107983193008"));
  cs.insert(-Coefficient("4503599627370496")*A
            + Coefficient("11790576708152508")*C
            + Coefficient("7286977148336007")*D
            >= -Coefficient("38155107771523824"));
  cs.insert(-Coefficient("281474976710656")*A
            + Coefficient("281474976710656")*B
            + Coefficient("281474976710656")*C
            + Coefficient("281474976710656")*D
            >= -Coefficient("1473822119481311"));
  cs.insert(-Coefficient("1125899906842624")*A
            + Coefficient("2947644178164027")*C
            - Coefficient("1821744285958102")*D
            >= -Coefficient("9538776941755056"));
  cs.insert(-Coefficient("1125899906842624")*A
            + Coefficient("1125899906842624")*B
            + Coefficient("1125899906842624")*C
            - Coefficient("1125899906842624")*D
            >= -Coefficient("5895288471169845"));
  cs.insert(-Coefficient("4503599627370496")*A
            - Coefficient("11790576856771296")*C
            + Coefficient("7286977247415199")*D
            >= -Coefficient("38155108221883792"));
  cs.insert(-Coefficient("1125899906842624")*A
            + Coefficient("1125899906842624")*B
            - Coefficient("1125899906842624")*C
            + Coefficient("1125899906842624")*D
            >= -Coefficient("5895288471169845"));
  cs.insert(-Coefficient("140737488355328")*A
            - Coefficient("368455526774103")*C
            - Coefficient("227718038700250")*D
            >= -Coefficient("1192347131793131"));
  cs.insert(-Coefficient("1125899906842624")*A
            + Coefficient("1125899906842624")*B
            - Coefficient("1125899906842624")*C
            - Coefficient("1125899906842624")*D
            >= -Coefficient("5895288464414445"));
  cs.insert(-Coefficient("3643488643973798")*A
            + Coefficient("2251799813685248")*B
            + Coefficient("5895288441896447")*C
            >= -Coefficient("19077554158229692"));
  cs.insert(-Coefficient("7286977296954795")*A
            + Coefficient("4503599627370496")*B
            - Coefficient("11790576892800094")*C
            >= -Coefficient("38155108352488176"));
  cs.insert(-Coefficient("4503599627370496")*A
            - Coefficient("7286977269933197")*B
            + Coefficient("11790576924325290")*D
            >= -Coefficient("38155108411034976"));
  cs.insert(-Coefficient("3643488639470198")*A
            + Coefficient("2251799813685248")*C
            + Coefficient("5895288466666245")*D
            >= -Coefficient("19077554219028288"));
  cs.insert(-Coefficient("4503599627370496")*A
            - Coefficient("7286977296954795")*B
            - Coefficient("11790576955850488")*D
            >= -Coefficient("38155108514617768"));
  cs.insert(-Coefficient("7286977251918799")*A
            + Coefficient("4503599627370496")*C
            - Coefficient("11790576892800094")*D
            >= -Coefficient("38155108311955784"));
  cs.insert(-Coefficient("3643488655232797")*A
            - Coefficient("2251799813685248")*C
            + Coefficient("5895288480177044")*D
            >= -Coefficient("19077554264064284"));
  cs.insert(-Coefficient("1821744320860999")*A
            - Coefficient("1125899906842624")*C
            - Coefficient("2947644229955423")*D
            >= -Coefficient("9538777099381044"));
  cs.insert(-Coefficient("4503599627370496")*A
            - Coefficient("11790576874785696")*B
            + Coefficient("7286977269933197")*C
            >= -Coefficient("38155108302948584"));
  cs.insert(-Coefficient("7286977274436797")*A
            - Coefficient("4503599627370496")*B
            + Coefficient("11790576937836090")*C
            >= -Coefficient("38155108424545776"));
  cs.insert(-Coefficient("4503599627370496")*A
            - Coefficient("11790576802728102")*B
            - Coefficient("7286977197875603")*C
            >= -Coefficient("38155108019221808"));
  cs.insert(-Coefficient("3643488664239996")*A
            - Coefficient("2251799813685248")*B
            - Coefficient("5895288493687843")*C
            >= -Coefficient("19077554284330480"));
  cs.insert(-Coefficient("562949953421312")*A
            - Coefficient("562949953421312")*B
            + Coefficient("562949953421312")*C
            + Coefficient("562949953421312")*D
            >= -Coefficient("2947644250784571"));
  cs.insert(-Coefficient("281474976710656")*A
            - Coefficient("281474976710656")*B
            + Coefficient("281474976710656")*C
            - Coefficient("281474976710656")*D
            >= -Coefficient("1473822131021785"));
  cs.insert(-Coefficient("1125899906842624")*A
            - Coefficient("1125899906842624")*B
            - Coefficient("1125899906842624")*C
            + Coefficient("1125899906842624")*D
            >= -Coefficient("5895288464414445"));
  cs.insert(-Coefficient("1125899906842624")*A
            - Coefficient("1125899906842624")*B
            - Coefficient("1125899906842624")*C
            - Coefficient("1125899906842624")*D
            >= -Coefficient("5895288468918045"));
  cs.insert(-Coefficient("3643488412038417")*A
            - Coefficient("5895288318047457")*B
            + Coefficient("2251799813685248")*D
            >= -Coefficient("19077553665085532"));
  cs.insert(-Coefficient("1821744199263809")*A
            - Coefficient("2947644153394229")*B
            - Coefficient("1125899906842624")*D
            >= -Coefficient("9538776813402468"));
  cs.insert(-Coefficient("5895288378846052")*A
            + Coefficient("3643488632714799")*B
            + Coefficient("2251799813685248")*C
            >= -Coefficient("19077554023121704"));
  cs.insert(-Coefficient("11790576834253298")*A
            + Coefficient("7286977314969193")*B
            - Coefficient("4503599627370496")*C
            >= -Coefficient("38155108302948584"));
  cs.insert(-Coefficient("736911041726257")*A
            + Coefficient("281474976710656")*B
            + Coefficient("455436077400500")*D
            >= -Coefficient("2384694241068264"));
  cs.insert(-Coefficient("5895288347320855")*A
            + Coefficient("2251799813685248")*B
            - Coefficient("3643488616952200")*D
            >= -Coefficient("19077553951064108"));
  cs.insert(-Coefficient("2947644201807925")*A
            + Coefficient("1821744319735099")*C
            + Coefficient("1125899906842624")*D
            >= -Coefficient("9538777048715548"));
  cs.insert(-Coefficient("11790576820742500")*A
            + Coefficient("7286977296954795")*C
            - Coefficient("4503599627370496")*D
            >= -Coefficient("38155108248905384"));
  cs.insert(-Coefficient("11790576996382886")*A
            - Coefficient("7286977251918799")*C
            + Coefficient("4503599627370496")*D
            >= -Coefficient("38155108523624968"));
  cs.insert(-Coefficient("5895288507198642")*A
            - Coefficient("3643488632714799")*C
            - Coefficient("2251799813685248")*D
            >= -Coefficient("19077554291085880"));
  cs.insert(-Coefficient("11790577113476476")*A
            - Coefficient("4503599627370496")*B
            + Coefficient("7286977319472793")*D
            >= -Coefficient("38155108861394936"));
  cs.insert(-Coefficient("5895288572500836")*A
            - Coefficient("2251799813685248")*B
            - Coefficient("3643488652980997")*D
            >= -Coefficient("19077554450963668"));
  cs.insert(-Coefficient("5895288484680644")*A
            - Coefficient("3643488607945001")*B
            + Coefficient("2251799813685248")*C
            >= -Coefficient("19077554212272888"));
  cs.insert(-Coefficient("2947644274991419")*A
            - Coefficient("1821744320860999")*B
            - Coefficient("1125899906842624")*C
            >= -Coefficient("9538777190578936"));
  cs.insert(-Coefficient("2251799813685248")*A
            >= -Coefficient("5895288448651847"));

  // Cost function.
  Linear_Expression cost(A + B + C + D);

  // All integer variables.
  Variables_Set ivs(A, D);

  MIP_Problem mip(cs.space_dimension(), cs.begin(), cs.end(), ivs, cost,
                  MINIMIZATION);

  if (mip.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  Generator pg = mip.optimizing_point();
  nout << "Optimizing point = ";
  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << pg << endl;

  Coefficient num;
  Coefficient den;
  mip.optimal_value(num, den);
  nout << "Optimum value = " << num << "/" << den << endl;
  Coefficient num_kr = -5;
  Coefficient den_kr = 1;

  // The displayed lower bound gives A+B+C+D > -6. Integrality therefore
  // gives a lower bound of -5. The literal reference point attains it, but
  // the minimizing point is not unique and may change with the pricing rule.
  if (objective_bound <= -6*objective_scale
      || objective_bound > -5*objective_scale
      || num != num_kr || den != den_kr || !mip.OK()) {
    return false;
  }
  const Generator reference = point(-A - 2*B - C - D);
  for (const Generator& witness : {pg, reference}) {
    if (!witness.OK() || !witness.is_point() || witness.space_dimension() != 4) {
      return false;
    }
    mpz_class divisor;
    assign_r(divisor, witness.divisor(), ROUND_NOT_NEEDED);
    if (divisor <= 0) {
      return false;
    }
    std::vector<mpz_class> coordinates(4);
    mpz_class sum = 0;
    for (dimension_type j = 0; j != 4; ++j) {
      assign_r(coordinates[j], witness.coefficient(Variable(j)),
               ROUND_NOT_NEEDED);
      if (!mpz_divisible_p(coordinates[j].get_mpz_t(), divisor.get_mpz_t())) {
        return false;
      }
      sum += coordinates[j];
    }
    if (sum != -5*divisor) {
      return false;
    }
    // Evaluate the original inequalities directly over unbounded integers,
    // independently of the solver's tableau and objective evaluation.
    for (const Constraint& constraint : cs) {
      mpz_class activity, coefficient;
      assign_r(activity, constraint.inhomogeneous_term(), ROUND_NOT_NEEDED);
      activity *= divisor;
      for (dimension_type j = 0; j != 4; ++j) {
        assign_r(coefficient, constraint.coefficient(Variable(j)),
                 ROUND_NOT_NEEDED);
        activity += coefficient*coordinates[j];
      }
      if (constraint.is_equality() ? activity != 0
          : constraint.is_strict_inequality() ? activity <= 0 : activity < 0) {
        return false;
      }
    }
  }
  mip.evaluate_objective_function(pg, num, den);
  return den > 0 && num == -5*den;
}

/*! \brief Checks a rational optimum whose numerator needs more than 32 bits.
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
*/
bool
high_precision_optimum_has_expected_rational_point() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  // Feasible region.
  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= 0);
  cs.insert(C >= 0);
  cs.insert(D >= 0);
  cs.insert(3008*A + 20980*B - 97775*C - 101225*D >= 0);
  cs.insert(3985*A + 25643*B - 135871*C - 130580*D >= 0);
  cs.insert(4324*A + 26978*B - 133655*C - 168473*D >= 0);
  cs.insert(3534*A + 25361*B - 46243*C - 100407*D >= 0);
  cs.insert(8836*A + 40796*B - 176661*C - 215616*D >= 0);
  cs.insert(5376*A + 37562*B - 182576*C - 217615*D >= 0);
  cs.insert(2491*A + 16544*B - 49440*C - 83639*D >= 0);
  cs.insert(4775*A + 39122*B - 136701*C - 193393*D >= 0);
  cs.insert(8046*A + 42958*B - 225138*C - 256575*D >= 0);
  cs.insert(8554*A + 48955*B - 257370*C - 312877*D >= 0);
  cs.insert(6147*A + 45514*B - 165274*C - 227099*D >= 0);
  cs.insert(8366*A + 55140*B - 203989*C - 321623*D >= 0);
  cs.insert(13479*A + 68037*B - 174270*C - 341743*D >= 0);
  cs.insert(21808*A + 78302*B - 322990*C - 487539*D >= 0);
  cs.insert(-8554*A - 48955*B >= -10000);
  cs.insert(-257370*C - 312877*D >= -10000);

  // Cost function.
  Linear_Expression cost(12*A + 6*B + 4*C + 3*D);

  MIP_Problem mip(cs.space_dimension(), cs.begin(), cs.end(), cost,
                  MAXIMIZATION);

  if (mip.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  Generator pg = mip.optimizing_point();
  nout << "Optimizing point = ";
  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << pg << endl;

  Coefficient num;
  Coefficient den;
  mip.optimal_value(num, den);
  nout << "Optimum value = " << num << "/" << den << endl;
  Coefficient num_kr = Coefficient("8231960000");
  Coefficient den_kr = 581120267;

  return pg == point(679355000*A + 19925000*C + 0*D, 581120267)
    && num == num_kr && den == den_kr;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
large_coefficient_problem_reoptimizes_both_modes() {
  Variable x1(0);
  Variable x2(1);

  // Feasible region.
  Constraint_System cs;
  cs.insert(Coefficient("-3152519739159347")*x1
            - Coefficient("4503599627370496")*x2
            >= Coefficient("-2837267765243412480"));
  cs.insert(Coefficient("-14411518807585588")*x1
            - Coefficient("3602879701896397")*x2
            >= Coefficient("-19455550390240542720"));
  cs.insert(Coefficient("25300281663413827294061918339864663381194581220517764794612669753428792445999418361495047962679640561898384733039601488923726092173224184608376674992592313740189678034570795170558363467761652042654970959809093133570250935428086587327262919456144944542601257064044846194041676826903812816523290938580750782913463467636686848")*x1
            >= Coefficient("17591821432561"));
  cs.insert(x2 >= 20);
  cs.insert(-x2 >= -500);

  // Cost function.
  Linear_Expression cost(4*x1 + x2);

  MIP_Problem mip(cs.space_dimension(), cs.begin(), cs.end(), cost,
                  MAXIMIZATION);

  if (mip.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  Generator pg = mip.optimizing_point();
  nout << "Optimizing point = ";
  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << pg << endl;

  Coefficient num;
  Coefficient den;
  mip.optimal_value(num, den);
  nout << "Maximum value = " << num << "/" << den << endl;

  if (pg != point(Coefficient("2747195772696002560")*x1
                  + Coefficient("63050394783186940")*x2,
                  Coefficient("3152519739159347"))
      || num != Coefficient("11051833485567197180")
      || den != Coefficient("3152519739159347"))
    return false;

  mip.set_optimization_mode(MINIMIZATION);

  if (mip.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  pg = mip.optimizing_point();
  nout << "Optimizing point = ";
  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << pg << endl;

  mip.optimal_value(num, den);
  nout << "Minimum value = " << num << "/" << den << endl;

  if (pg != point(Coefficient("17591821432561")*x1 + Coefficient("506005633268276545881238366797293267623891624410355295892253395068575848919988367229900959253592811237967694660792029778474521843464483692167533499851846274803793560691415903411167269355233040853099419196181862671405018708561731746545258389122898890852025141280896923880833536538076256330465818771615015658269269352733736960")*x2, Coefficient("25300281663413827294061918339864663381194581220517764794612669753428792445999418361495047962679640561898384733039601488923726092173224184608376674992592313740189678034570795170558363467761652042654970959809093133570250935428086587327262919456144944542601257064044846194041676826903812816523290938580750782913463467636686848"))
      || num != Coefficient("126501408317069136470309591699323316905972906102588823973063348767143962229997091807475239813398202809491923665198007444618630460866120923041883374962961568700948390172853975852791817338808260213274854799045465667851254677140432936636314597280724722713006285320224230970208384134519064082616454692903753914567334930004866801")
      || den != Coefficient("6325070415853456823515479584966165845298645305129441198653167438357198111499854590373761990669910140474596183259900372230931523043306046152094168748148078435047419508642698792639590866940413010663742739952273283392562733857021646831815729864036236135650314266011211548510419206725953204130822734645187695728365866909171712"))
    return false;

  return true;
}

/*!
  @verifies PPL-SPEC-001480
*/
bool
textbook_pricing_optimum() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= 0);
  cs.insert(2*A + B <= 5);
  cs.insert(A + 2*B <= 4);

  MIP_Problem mip(2, cs.begin(), cs.end(), 3*A + 2*B, MAXIMIZATION);
  mip.set_control_parameter(MIP_Problem::PRICING_TEXTBOOK);
  if (!mip.OK()
      || mip.get_control_parameter(MIP_Problem::PRICING)
         != MIP_Problem::PRICING_TEXTBOOK
      || mip.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;

  // The dual bound 3*(3*A + 2*B) = 4*(2*A + B) + (A + 2*B)
  // is 24. Both positive multipliers require tight constraints at the
  // optimum, so (A, B) = (2, 1) is its unique witness, with value 8.
  const Generator& optimum = mip.optimizing_point();
  Coefficient num;
  Coefficient den;
  mip.optimal_value(num, den);
  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << "Textbook pricing optimum = " << optimum
       << "; value = " << num << "/" << den << endl;
  return mip.OK() && optimum.OK()
    && optimum == point(2*A + B)
    && den > 0 && num == 8*den;
}

/*!
  @verifies PPL-SPEC-001480
*/
bool
textbook_pricing_unbounded() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= 0);
  cs.insert(A - B <= 1);

  MIP_Problem mip(2, cs.begin(), cs.end(), 3*A + 2*B, MAXIMIZATION);
  mip.set_control_parameter(MIP_Problem::PRICING_TEXTBOOK);
  // (A, B) = (t, t), t >= 0, is feasible and has objective value 5*t.
  if (mip.solve() != UNBOUNDED_MIP_PROBLEM || !mip.is_satisfiable())
    return false;

  const Generator& feasible = mip.feasible_point();
  if (!feasible.OK() || !feasible.is_point()
      || feasible.space_dimension() != 2)
    return false;
  const Coefficient& a = feasible.coefficient(A);
  const Coefficient& b = feasible.coefficient(B);
  const Coefficient& den = feasible.divisor();
  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << "Textbook pricing unbounded feasible point = " << feasible << endl;
  return mip.OK()
    && mip.get_control_parameter(MIP_Problem::PRICING)
       == MIP_Problem::PRICING_TEXTBOOK
    && den > 0 && a >= 0 && b >= 0 && a - b <= den;
}

/*!
  @verifies PPL-SPEC-001480
*/
bool
exact_pricing_competing_columns() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= 0);
  cs.insert(2*A + B <= 5);
  cs.insert(A + 2*B <= 4);

  // Reverse the relative objective coefficients while retaining a unique
  // optimum. Both improving columns are eligible for exact pricing.
  for (unsigned i = 0; i != 2; ++i) {
    const Linear_Expression cost = (i == 0) ? 3*A + 2*B : 2*A + 3*B;
    const Coefficient expected_value = (i == 0) ? 8 : 7;
    MIP_Problem mip(2, cs.begin(), cs.end(), cost, MAXIMIZATION);
    mip.set_control_parameter(MIP_Problem::PRICING_STEEPEST_EDGE_EXACT);
    if (!mip.OK()
        || mip.get_control_parameter(MIP_Problem::PRICING)
           != MIP_Problem::PRICING_STEEPEST_EDGE_EXACT
        || mip.solve() != OPTIMIZED_MIP_PROBLEM)
      return false;

    // Multipliers (4, 1) and (1, 4) of the two upper bounds give
    // 3*cost <= 24 and 3*cost <= 21, respectively. Positive multipliers
    // require both bounds to be tight, giving the unique point (2, 1).
    const Generator& optimum = mip.optimizing_point();
    Coefficient num;
    Coefficient den;
    mip.optimal_value(num, den);
    if (!mip.OK() || !optimum.OK() || !optimum.is_point()
        || optimum.space_dimension() != 2
        || optimum.divisor() != 1
        || optimum.coefficient(A) != 2 || optimum.coefficient(B) != 1
        || den <= 0 || num != expected_value*den)
      return false;
    mip.evaluate_objective_function(optimum, num, den);
    if (den <= 0 || num != expected_value*den)
      return false;
    using namespace Parma_Polyhedra_Library::IO_Operators;
    nout << "Exact pricing optimum = " << optimum
         << "; value = " << num << "/" << den << endl;
  }
  return true;
}

// All models below have one free parameter a:
// A = a, B = (a + 2)/2, -3 <= a <= 2.
// Coordinate nonnegativity changes the lower endpoint to 0 (A) or -2 (B).
// Literal endpoints protect the result without prescribing a simplex basis.
/*!
  @verifies PPL-SPEC-001476
*/
const MIP_Problem::Control_Parameter_Value nonnegative_pricings[] = {
  MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
  MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
  MIP_Problem::PRICING_TEXTBOOK
};

/*!
  @verifies PPL-SPEC-001476
*/
Constraint_System
nonnegative_segment(const Variable A, const Variable B,
                    bool reverse = false, int scale = 1) {
  Constraint_System constraints;
  if (reverse) {
    constraints.insert(scale*(A - 2*B) == -2*scale);
    constraints.insert(A <= 2);
    constraints.insert(A >= -3);
  }
  else {
    constraints.insert(A >= -3);
    constraints.insert(A <= 2);
    constraints.insert(scale*(2*B - A) == 2*scale);
  }
  return constraints;
}

/*!
  @verifies PPL-SPEC-001476
*/
Linear_Expression
nonnegative_cost(const Variable A, const Variable B, unsigned kind) {
  switch (kind) {
  case 0: return Linear_Expression(A);
  case 1: return Linear_Expression(B);
  case 2: return Linear_Expression(-3*A + 2*B + 1);
  default: return Linear_Expression(Variable(5));
  }
}

/*!
  @verifies PPL-SPEC-001476
*/
int
nonnegative_twice_value(int a, unsigned kind) {
  switch (kind) {
  case 0: return 2*a;
  case 1: return a + 2;
  case 2: return -4*a + 6;
  default: return a + 4;
  }
}

/*!
  @verifies PPL-SPEC-001476
*/
Generator
nonnegative_literal_point(dimension_type dimension,
                          const Variable A, const Variable B,
                          int a, bool sparse) {
  Linear_Expression coordinates(2*a*A + (a + 2)*B);
  if (sparse) {
    // C=-1, D=2, U=A-1, V=(A+4)/2 in the added dimensions.
    const Variable C(2), D(3), U(4), V(5);
    coordinates += -2*C + 4*D + (2*a - 2)*U + (a + 4)*V;
  }
  coordinates.set_space_dimension(dimension);
  return point(coordinates, 2);
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
nonnegative_literal_solution(MIP_Problem& problem, const Generator& expected,
                            int twice_value,
                            MIP_Problem::Control_Parameter_Value pricing,
                            const char* label) {
  if (!problem.OK() || problem.space_dimension() != expected.space_dimension()
      || !problem.integer_space_dimensions().empty()
      || problem.get_control_parameter(MIP_Problem::PRICING) != pricing
      || problem.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;
  const Generator& actual = problem.optimizing_point();
  Coefficient numerator, denominator;
  problem.optimal_value(numerator, denominator);
  bool ok = actual.OK() && actual.is_point() && actual == expected
    && denominator > 0 && 2*numerator == twice_value*denominator;
  problem.evaluate_objective_function(actual, numerator, denominator);
  ok = denominator > 0 && 2*numerator == twice_value*denominator
    && problem.OK() && ok;
  if (!ok) {
    using namespace Parma_Polyhedra_Library::IO_Operators;
    nout << label << ": actual=" << actual << ", expected=" << expected
         << ", objective=" << numerator << '/' << denominator
         << ", twice expected value=" << twice_value << '\n';
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
nonnegative_stage(MIP_Problem& problem, const Constraint_System& constraints,
                  dimension_type dimension, const Variable A, const Variable B,
                  int a, unsigned objective, Optimization_Mode mode,
                  MIP_Problem::Control_Parameter_Value pricing,
                  const char* label, bool sparse = false) {
  const Linear_Expression cost = nonnegative_cost(A, B, objective);
  problem.set_objective_function(cost);
  problem.set_optimization_mode(mode);
  const Generator expected = nonnegative_literal_point(dimension, A, B,
                                                       a, sparse);
  const int twice_value = nonnegative_twice_value(a, objective);
  if (!nonnegative_literal_solution(problem, expected, twice_value,
                                    pricing, label))
    return false;
  // The fresh problem owns independently retained literal constraints.
  // Both problems are checked against the endpoint oracle, not each other.
  MIP_Problem fresh(dimension, constraints.begin(), constraints.end(), cost,
                    mode);
  fresh.set_control_parameter(pricing);
  return nonnegative_literal_solution(fresh, expected, twice_value,
                                       pricing, label);
}

/*!
  @verifies PPL-SPEC-001476
*/
void
nonnegative_append(MIP_Problem& problem, Constraint_System& constraints,
                   const Constraint& constraint) {
  problem.add_constraint(constraint);
  constraints.insert(constraint);
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
nonnegative_A_after_positive_optimum() {
  const Variable A(0), B(1);
  for (const auto pricing : nonnegative_pricings) {
    for (const bool reverse : {false, true}) {
      Constraint_System constraints = nonnegative_segment(A, B, reverse);
      MIP_Problem problem(2, constraints.begin(), constraints.end(), A,
                          MAXIMIZATION);
      problem.set_control_parameter(pricing);
      if (!nonnegative_stage(problem, constraints, 2, A, B, 2, 0,
                             MAXIMIZATION, pricing, "positive A before cut"))
        return false;
      nonnegative_append(problem, constraints, A >= 0);
      if (!nonnegative_stage(problem, constraints, 2, A, B, 0, 0,
                             MINIMIZATION, pricing, "positive A after cut")
          || !nonnegative_stage(problem, constraints, 2, A, B, 2, 1,
                                MAXIMIZATION, pricing, "B after A cut")
          || !nonnegative_stage(problem, constraints, 2, A, B, 0, 2,
                                MAXIMIZATION, pricing, "reflected A objective"))
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
nonnegative_A_after_negative_optimum() {
  const Variable A(0), B(1);
  for (const auto pricing : nonnegative_pricings) {
    for (const int scale : {1, 2}) {
      Constraint_System constraints = nonnegative_segment(A, B, true, scale);
      MIP_Problem problem(2, constraints.begin(), constraints.end(), A,
                          MINIMIZATION);
      problem.set_control_parameter(pricing);
      if (!nonnegative_stage(problem, constraints, 2, A, B, -3, 0,
                             MINIMIZATION, pricing, "negative A before cut"))
        return false;
      nonnegative_append(problem, constraints, 3*A >= 0);
      if (!nonnegative_stage(problem, constraints, 2, A, B, 0, 0,
                             MINIMIZATION, pricing, "negative A after cut")
          || !nonnegative_stage(problem, constraints, 2, A, B, 2, 0,
                                MAXIMIZATION, pricing, "A mode reversal")
          || !nonnegative_stage(problem, constraints, 2, A, B, 2, 2,
                                MINIMIZATION, pricing, "negative-slope cost"))
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
nonnegative_B_after_positive_optimum() {
  const Variable A(0), B(1);
  for (const auto pricing : nonnegative_pricings) {
    Constraint_System constraints = nonnegative_segment(A, B);
    MIP_Problem problem(2, constraints.begin(), constraints.end(), A,
                        MAXIMIZATION);
    problem.set_control_parameter(pricing);
    if (!nonnegative_stage(problem, constraints, 2, A, B, 2, 0,
                           MAXIMIZATION, pricing, "positive B before cut"))
      return false;
    nonnegative_append(problem, constraints, B >= 0);
    if (!nonnegative_stage(problem, constraints, 2, A, B, -2, 0,
                           MINIMIZATION, pricing, "positive B after cut")
        || !nonnegative_stage(problem, constraints, 2, A, B, -2, 1,
                              MINIMIZATION, pricing, "B zero endpoint")
        || !nonnegative_stage(problem, constraints, 2, A, B, -2, 2,
                              MAXIMIZATION, pricing, "reflected B objective"))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
nonnegative_B_after_negative_optimum() {
  const Variable A(0), B(1);
  for (const auto pricing : nonnegative_pricings) {
    Constraint_System constraints = nonnegative_segment(A, B, true);
    MIP_Problem problem(2, constraints.begin(), constraints.end(), A,
                        MINIMIZATION);
    problem.set_control_parameter(pricing);
    if (!nonnegative_stage(problem, constraints, 2, A, B, -3, 0,
                           MINIMIZATION, pricing, "negative B before cut"))
      return false;
    nonnegative_append(problem, constraints, 2*B >= 0);
    if (!nonnegative_stage(problem, constraints, 2, A, B, -2, 0,
                           MINIMIZATION, pricing, "negative B after cut")
        || !nonnegative_stage(problem, constraints, 2, A, B, -2, 2,
                              MAXIMIZATION, pricing, "cost maximum after B cut")
        || !nonnegative_stage(problem, constraints, 2, A, B, 2, 2,
                              MINIMIZATION, pricing, "cost minimum after B cut"))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
nonnegative_two_coordinate_orders() {
  const Variable A(0), B(1);
  for (const auto pricing : nonnegative_pricings) {
    for (const bool first_A : {false, true}) {
      Constraint_System constraints = nonnegative_segment(A, B);
      MIP_Problem problem(2, constraints.begin(), constraints.end(), A,
                          MINIMIZATION);
      problem.set_control_parameter(pricing);
      if (!nonnegative_stage(problem, constraints, 2, A, B, -3, 0,
                             MINIMIZATION, pricing, "two cuts before merge"))
        return false;
      nonnegative_append(problem, constraints,
                         first_A ? 2*A >= 0 : 3*B >= 0);
      if (!nonnegative_stage(problem, constraints, 2, A, B,
                             first_A ? 0 : -2, 0, MINIMIZATION, pricing,
                             "first coordinate cut")) return false;
      nonnegative_append(problem, constraints,
                         first_A ? B >= 0 : A >= 0);
      if (!nonnegative_stage(problem, constraints, 2, A, B, 0, 0,
                             MINIMIZATION, pricing, "second coordinate cut")
          || !nonnegative_stage(problem, constraints, 2, A, B, 2, 1,
                                MAXIMIZATION, pricing, "two cuts upper endpoint"))
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
nonnegative_pending_owned_copies() {
  const Variable A(0), B(1);
  for (const auto pricing : nonnegative_pricings) {
    const Constraint_System initial = nonnegative_segment(A, B);
    Constraint_System pending = initial;
    MIP_Problem problem(2, initial.begin(), initial.end(), A, MAXIMIZATION);
    problem.set_control_parameter(pricing);
    if (!nonnegative_stage(problem, initial, 2, A, B, 2, 0,
                           MAXIMIZATION, pricing, "copy source before cut"))
      return false;
    MIP_Problem untouched(problem);
    nonnegative_append(problem, pending, B >= 0);
    MIP_Problem copied(problem);
    MIP_Problem assigned(2);
    assigned = problem;
    Constraint_System copied_constraints = pending;
    nonnegative_append(copied, copied_constraints, A >= 0);
    if (!nonnegative_stage(problem, pending, 2, A, B, -2, 0,
                           MINIMIZATION, pricing, "pending source")
        || !nonnegative_stage(copied, copied_constraints, 2, A, B, 0, 0,
                              MINIMIZATION, pricing, "pending copy with A cut")
        || !nonnegative_stage(assigned, pending, 2, A, B, -2, 0,
                              MINIMIZATION, pricing, "pending assigned copy")
        || !nonnegative_stage(untouched, initial, 2, A, B, -3, 0,
                              MINIMIZATION, pricing, "untouched solved ancestor"))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
nonnegative_sparse_dimension_extension() {
  const Variable A(0), B(1), C(2), D(3), U(4), V(5);
  for (const auto pricing : nonnegative_pricings) {
    Constraint_System constraints = nonnegative_segment(A, B, true);
    MIP_Problem problem(2, constraints.begin(), constraints.end(), A,
                        MINIMIZATION);
    problem.set_control_parameter(pricing);
    if (!nonnegative_stage(problem, constraints, 2, A, B, -3, 0,
                           MINIMIZATION, pricing, "before sparse extension"))
      return false;
    problem.add_space_dimensions_and_embed(4);
    nonnegative_append(problem, constraints, C == -1);
    nonnegative_append(problem, constraints, D == 2);
    nonnegative_append(problem, constraints, U - A == -1);
    nonnegative_append(problem, constraints, 2*V - A == 4);
    if (!nonnegative_stage(problem, constraints, 6, A, B, -3, 0,
                           MINIMIZATION, pricing, "new sparse coordinates", true))
      return false;
    nonnegative_append(problem, constraints, U >= 0);
    if (!nonnegative_stage(problem, constraints, 6, A, B, 1, 0,
                           MINIMIZATION, pricing, "sparse U cut", true))
      return false;
    nonnegative_append(problem, constraints, B >= 0);
    if (!nonnegative_stage(problem, constraints, 6, A, B, 1, 0,
                           MINIMIZATION, pricing, "redundant B cut", true)
        || !nonnegative_stage(problem, constraints, 6, A, B, 2, 3,
                              MAXIMIZATION, pricing, "sparse V maximum", true)
        || !nonnegative_stage(problem, constraints, 6, A, B, 1, 3,
                              MINIMIZATION, pricing, "sparse V minimum", true))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
nonnegative_clear_and_coordinate_reconstruction() {
  const Variable A(0), B(1);
  for (const auto pricing : nonnegative_pricings) {
    Constraint_System constraints = nonnegative_segment(A, B);
    MIP_Problem problem(2, constraints.begin(), constraints.end(), A,
                        MAXIMIZATION);
    problem.set_control_parameter(pricing);
    if (!nonnegative_stage(problem, constraints, 2, A, B, 2, 0,
                           MAXIMIZATION, pricing, "before clear cut"))
      return false;
    nonnegative_append(problem, constraints, A >= 0);
    if (!nonnegative_stage(problem, constraints, 2, A, B, 0, 0,
                           MINIMIZATION, pricing, "before clear solution"))
      return false;
    MIP_Problem saved(problem);
    problem.clear();
    if (!problem.OK() || problem.space_dimension() != 0
        || problem.constraints_begin() != problem.constraints_end()
        || !problem.integer_space_dimensions().empty()) return false;
    problem.add_space_dimensions_and_embed(2);
    const Variable new_A(1), new_B(0);
    Constraint_System rebuilt = nonnegative_segment(new_A, new_B, true, 2);
    problem.add_constraints(rebuilt);
    problem.set_control_parameter(pricing);
    if (!nonnegative_stage(problem, rebuilt, 2, new_A, new_B, -3, 0,
                           MINIMIZATION, pricing, "renumbered reconstructed model"))
      return false;
    nonnegative_append(problem, rebuilt, new_B >= 0);
    if (!nonnegative_stage(problem, rebuilt, 2, new_A, new_B, -2, 0,
                           MINIMIZATION, pricing, "renumbered B cut")
        || !nonnegative_stage(problem, rebuilt, 2, new_A, new_B, 2, 0,
                              MAXIMIZATION, pricing, "renumbered upper endpoint")
        || !nonnegative_stage(saved, constraints, 2, A, B, 0, 0,
                              MINIMIZATION, pricing, "owned copy survives clear"))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
nonnegative_late_zero_coordinate_equalities() {
  const Variable A(0), B(1);
  for (const auto pricing : nonnegative_pricings) {
    for (const bool zero_A : {false, true}) {
      for (const bool initially_maximize : {false, true}) {
        Constraint_System constraints = nonnegative_segment(A, B, true);
        MIP_Problem problem(2, constraints.begin(), constraints.end(), A,
                            initially_maximize ? MAXIMIZATION : MINIMIZATION);
        problem.set_control_parameter(pricing);
        if (!nonnegative_stage(problem, constraints, 2, A, B,
                               initially_maximize ? 2 : -3, 0,
                               initially_maximize ? MAXIMIZATION : MINIMIZATION,
                               pricing, "before zero-coordinate equality"))
          return false;
        nonnegative_append(problem, constraints,
                           zero_A ? 2*A == 0 : 3*B == 0);
        const int expected_A = zero_A ? 0 : -2;
        if (!nonnegative_stage(problem, constraints, 2, A, B, expected_A, 0,
                               MINIMIZATION, pricing, "zero-coordinate A cost")
            || !nonnegative_stage(problem, constraints, 2, A, B, expected_A, 2,
                                  MAXIMIZATION, pricing,
                                  "zero-coordinate reflected cost"))
          return false;
      }
    }
  }
  return true;
}


#ifdef PPL_GMP_INTEGERS
// For the n-dimensional chain, 0 <= x_i <= 2*x_(i+1), x_(n-1) <= u,
// induction gives x_0 <= 2^(n-1)*u. Equality is attained uniquely when
// every link and the final upper bound are tight. For positive u,
// minimizing x_0 has value zero but need not have a unique optimizer.
/*!
  @verifies PPL-SPEC-001476
*/
dimension_type
chain_coordinate(dimension_type i, dimension_type dimension, bool reflect) {
  return reflect ? dimension-1-i : i;
}

/*!
  @verifies PPL-SPEC-001476
*/
std::vector<Constraint>
chain_constraints(dimension_type dimension, int upper_numerator,
                  int upper_denominator, bool reverse, bool reflect) {
  std::vector<Constraint> constraints;
  for (dimension_type i = 0; i < dimension; ++i)
    constraints.push_back(Variable(chain_coordinate(i, dimension, reflect))
                          >= 0);
  for (dimension_type i = 0; i+1 < dimension; ++i)
    constraints.push_back(
      Variable(chain_coordinate(i, dimension, reflect))
        <= 2*Variable(chain_coordinate(i+1, dimension, reflect)));
  constraints.push_back(
    upper_denominator
      * Variable(chain_coordinate(dimension-1, dimension, reflect))
        <= upper_numerator);
  if (reverse)
    std::reverse(constraints.begin(), constraints.end());
  return constraints;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
chain_exact_solution(MIP_Problem& problem, dimension_type dimension,
                     int upper_numerator, int upper_denominator,
                     bool reflect,
                     MIP_Problem::Control_Parameter_Value pricing) {
  if (!problem.OK() || problem.space_dimension() != dimension
      || !problem.integer_space_dimensions().empty()
      || problem.get_control_parameter(MIP_Problem::PRICING) != pricing
      || problem.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;
  const Generator& actual = problem.optimizing_point();
  if (!actual.OK() || !actual.is_point()
      || actual.space_dimension() != dimension || actual.divisor() <= 0)
    return false;
  for (dimension_type i = 0; i < dimension; ++i) {
    const Coefficient& current =
      actual.coefficient(Variable(chain_coordinate(i, dimension, reflect)));
    if (current < 0)
      return false;
    if (i+1 < dimension
        && current > 2*actual.coefficient(
             Variable(chain_coordinate(i+1, dimension, reflect))))
      return false;
  }
  if (upper_denominator*actual.coefficient(
        Variable(chain_coordinate(dimension-1, dimension, reflect)))
        > upper_numerator*actual.divisor())
    return false;
  Coefficient power(1);
  for (dimension_type i = 1; i < dimension; ++i)
    power *= 2;
  const bool maximize = problem.optimization_mode() == MAXIMIZATION;
  const Coefficient expected_numerator =
    maximize ? upper_numerator*power : Coefficient(0);
  Coefficient numerator, denominator;
  problem.optimal_value(numerator, denominator);
  if (denominator <= 0
      || upper_denominator*numerator != expected_numerator*denominator)
    return false;
  problem.evaluate_objective_function(actual, numerator, denominator);
  if (denominator <= 0
      || upper_denominator*numerator != expected_numerator*denominator)
    return false;
  if (maximize || upper_numerator == 0) {
    Linear_Expression coordinates;
    coordinates.set_space_dimension(dimension);
    Coefficient value(upper_numerator);
    for (dimension_type i = dimension; i-- > 0; ) {
      coordinates.set_coefficient(
        Variable(chain_coordinate(i, dimension, reflect)), value);
      value *= 2;
    }
    if (actual != point(coordinates, upper_denominator))
      return false;
  }
  return problem.OK();
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
degenerate_chain_small_exact_endpoints() {
  for (dimension_type dimension : {1U, 2U, 4U, 8U}) {
    for (auto pricing : nonnegative_pricings) {
      for (bool reverse : {false, true}) {
        const std::vector<Constraint> constraints =
          chain_constraints(dimension, 1, 1, reverse, false);
        for (auto mode : {MINIMIZATION, MAXIMIZATION}) {
          MIP_Problem problem(dimension, constraints.begin(), constraints.end(),
                              Variable(0), mode);
          problem.set_control_parameter(pricing);
          if (!chain_exact_solution(problem, dimension, 1, 1, false, pricing))
            return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
degenerate_chain_mode_reoptimization() {
  for (dimension_type dimension : {3U, 9U}) {
    for (auto pricing : nonnegative_pricings) {
      for (bool reverse : {false, true}) {
        const std::vector<Constraint> constraints =
          chain_constraints(dimension, 1, 1, reverse, false);
        MIP_Problem problem(dimension, constraints.begin(), constraints.end(),
                            Variable(0), MAXIMIZATION);
        problem.set_control_parameter(pricing);
        for (auto mode : {MAXIMIZATION, MINIMIZATION, MAXIMIZATION}) {
          problem.set_optimization_mode(mode);
          if (!chain_exact_solution(problem, dimension, 1, 1, false, pricing))
            return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
degenerate_chain_rational_cap_and_zero_collapse() {
  const dimension_type dimension = 8;
  for (auto pricing : nonnegative_pricings) {
    for (bool reverse : {false, true}) {
      const std::vector<Constraint> constraints =
        chain_constraints(dimension, 1, 1, reverse, false);
      MIP_Problem problem(dimension, constraints.begin(), constraints.end(),
                          Variable(0), MAXIMIZATION);
      problem.set_control_parameter(pricing);
      if (!chain_exact_solution(problem, dimension, 1, 1, false, pricing))
        return false;
      problem.add_constraint(3*Variable(dimension-1) <= 1);
      if (!chain_exact_solution(problem, dimension, 1, 3, false, pricing))
        return false;
      problem.add_constraint(Variable(dimension-1) <= 0);
      for (auto mode : {MAXIMIZATION, MINIMIZATION}) {
        problem.set_optimization_mode(mode);
        if (!chain_exact_solution(problem, dimension, 0, 1, false, pricing))
          return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
degenerate_chain_reflected_coordinate_and_row_orders() {
  for (dimension_type dimension : {4U, 8U}) {
    for (auto pricing : nonnegative_pricings) {
      for (bool reverse : {false, true}) {
        const std::vector<Constraint> constraints =
          chain_constraints(dimension, 1, 1, reverse, true);
        MIP_Problem problem(dimension, constraints.begin(), constraints.end(),
                            Variable(dimension-1), MAXIMIZATION);
        problem.set_control_parameter(pricing);
        if (!chain_exact_solution(problem, dimension, 1, 1, true, pricing))
          return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001476
*/
bool
degenerate_chain_long_float_optimum() {
  const dimension_type dimension = 208;
  const std::vector<Constraint> constraints =
    chain_constraints(dimension, 1, 1, false, false);
  MIP_Problem problem(dimension, constraints.begin(), constraints.end(),
                      Variable(0), MAXIMIZATION);
  problem.set_control_parameter(MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT);
  return chain_exact_solution(problem, dimension, 1, 1, false,
                              MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT);
}
#endif // defined(PPL_GMP_INTEGERS)


}

// namespace

BEGIN_MAIN
  DO_TEST(integer_polygon_maximum_and_minimum_witnesses);
  // Overflowing fixtures require unbounded or checked coefficients.
#ifndef PPL_NATIVE_INTEGERS
  DO_TEST_F64(solve_large_coefficient_mixed_integer_fixture);
#endif
  DO_TEST(default_zero_dimensional_problem_has_origin_optimum);
  DO_TEST(scalar_constraint_changes_zero_dimensional_feasibility);
  DO_TEST(integer_polygon_optimum_is_literal_vertex);
  DO_TEST(exact_steepest_edge_pricing_returns_rational_vertex);
  DO_TEST(optimal_value_with_half_integral_unused_coordinates);
#ifndef PPL_NATIVE_INTEGERS
  DO_TEST_F64(negative_integer_optimum_has_certified_witness);
  DO_TEST_F32(high_precision_optimum_has_expected_rational_point);
  DO_TEST_F64(large_coefficient_problem_reoptimizes_both_modes);
#endif
  DO_TEST(textbook_pricing_optimum);
  DO_TEST(textbook_pricing_unbounded);
  DO_TEST(exact_pricing_competing_columns);
  DO_TEST(nonnegative_A_after_positive_optimum);
  DO_TEST(nonnegative_A_after_negative_optimum);
  DO_TEST(nonnegative_B_after_positive_optimum);
  DO_TEST(nonnegative_B_after_negative_optimum);
  DO_TEST(nonnegative_two_coordinate_orders);
  DO_TEST(nonnegative_pending_owned_copies);
  DO_TEST(nonnegative_sparse_dimension_extension);
  DO_TEST(nonnegative_clear_and_coordinate_reconstruction);
  DO_TEST(nonnegative_late_zero_coordinate_equalities);
#ifdef PPL_GMP_INTEGERS
  DO_TEST(degenerate_chain_small_exact_endpoints);
  DO_TEST(degenerate_chain_mode_reoptimization);
  DO_TEST(degenerate_chain_rational_cap_and_zero_collapse);
  DO_TEST(degenerate_chain_reflected_coordinate_and_row_orders);
  DO_TEST(degenerate_chain_long_float_optimum);
#endif // defined(PPL_GMP_INTEGERS)
END_MAIN
