/* Test Grid::frequency().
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

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

// Universe and empty grid.
/*! @verifies PPL-SPEC-001270 */
bool
universe_and_empty_grid_have_no_coordinate_frequency() {
  Variable A(0);

  Grid gr1(1);

  Grid gr2(1, EMPTY);

  Coefficient num1;
  Coefficient den1;
  Coefficient valn1;
  Coefficient vald1;
  Coefficient num2;
  Coefficient den2;
  Coefficient valn2;
  Coefficient vald2;
  bool ok = (!gr1.frequency(A, num1, den1, valn1, vald1)
             && !gr2.frequency(A, num2, den2, valn2, vald2));
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// 0-dimension grids.
/*! @verifies PPL-SPEC-001270 */
bool
zero_dimensional_universe_has_constant_frequency() {
  Grid gr1(0);

  Grid gr2(0, EMPTY);

  Coefficient num1;
  Coefficient den1;
  Coefficient valn1;
  Coefficient vald1;
  Coefficient num2;
  Coefficient den2;
  Coefficient valn2;
  Coefficient vald2;
  bool ok = (gr1.frequency(Linear_Expression(0), num1, den1, valn1, vald1)
             && num1 == 0 && den1 == 1 && valn1 == 0 && vald1 == 1
             && !gr2.frequency(Linear_Expression(0), num2, den2, valn2, vald2));
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// Non-relational test.
/*! @verifies PPL-SPEC-001270 */
bool
integer_coordinate_has_unit_frequency() {
  Variable A(0);

  Grid gr(1);
  gr.add_congruence(A %= 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (gr.frequency(Linear_Expression(A), num, den, valn, vald)
             && num == 1 && den == 1 && valn == 0 && vald == 1);
  print_congruences(gr, "*** gr ***");

  return ok;
}

/*! @verifies PPL-SPEC-001270 */
bool
free_coordinate_has_no_frequency() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (!gr.frequency(Linear_Expression(B), num, den, valn, vald));
  print_congruences(gr, "*** gr ***");

  return ok;
}

/*! @verifies PPL-SPEC-001270 */
bool
sum_of_integer_coordinates_has_unit_frequency() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(B %= 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (gr.frequency(Linear_Expression(A + B - 3), num, den, valn, vald)
             && num == 1 && den == 1 && valn == 0 && vald == 1);
  print_congruences(gr, "*** gr ***");

  return ok;
}

/*! @verifies PPL-SPEC-001270 */
bool
integer_and_odd_coordinate_sum_has_even_frequency() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((B %= 1) / 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (gr.frequency(Linear_Expression(2*A + B), num, den, valn, vald)
             && num == 2 && den == 1 && valn == 1 && vald == 1);
  print_congruences(gr, "*** gr ***");

  return ok;
}

/*! @verifies PPL-SPEC-001270 */
bool
weighted_odd_coordinate_sum_keeps_even_frequency() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((B %= 1) / 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (gr.frequency(Linear_Expression(2*A + 3*B), num, den, valn, vald)
             && num == 2 && den == 1 && valn == 1 && vald == 1);
  print_congruences(gr, "*** gr ***");

  return ok;
}

/*! @verifies PPL-SPEC-001270 */
bool
rational_coordinate_frequency_has_fractional_period() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(3*A %= 0);
  gr.add_congruence((B %= 0) / 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (gr.frequency(Linear_Expression(2*A + 3*B - 1),
                          num, den, valn, vald)
             && num == 2 && den == 3 && valn == -1 && vald == 3);
  print_congruences(gr, "*** gr ***");

  return ok;
}

/*! @verifies PPL-SPEC-001270 */
bool
shifted_weighted_odd_coordinates_have_even_frequency() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence((A %= 1) / 2);
  gr.add_congruence((B %= 1) / 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (gr.frequency(Linear_Expression(3*A + 2*B + 5),
                          num, den, valn, vald)
             && num == 2 && den == 1 && valn == 0 && vald == 1);
  print_congruences(gr, "*** gr ***");

  return ok;
}

/*! @verifies PPL-SPEC-001270 */
bool
relational_generator_frequency_preserves_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(4, EMPTY);
  gr.add_grid_generator(grid_point((-2*A - C + 2*D), 2));
  gr.add_grid_generator(parameter(10*A, 2));
  gr.add_grid_generator(grid_line(2*B + C));
  gr.add_grid_generator(parameter(5*C, 2));
  gr.add_grid_generator(parameter(10*D, 2));

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (gr.frequency(Linear_Expression(3*A - B + 2*C - 17),
                          num, den, valn, vald)
             && num == 5 && den == 1 && valn == -1 && vald == 1);

  Grid known_gr(gr);
  known_gr.add_congruence((3*A - B + 2*C - 17 %= -1) / 5);
  print_congruences(gr, "*** gr ***");

  return ok && (gr == known_gr);
}

/*! @verifies PPL-SPEC-001270 */
bool
fixed_rational_coordinate_has_zero_frequency() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point((2*A - B), 4));
  gr.add_grid_generator(parameter(B));

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (gr.frequency(Linear_Expression(A),
                          num, den, valn, vald)
             && num == 0 && den == 1 && valn == 1 && vald == 2);

  Grid known_gr(gr);
  known_gr.add_congruence((2*A %= 1) / 0);
  print_congruences(gr, "*** gr ***");

  return ok && (gr == known_gr);
}

/*! @verifies PPL-SPEC-001270 */
bool
fixed_zero_coordinate_has_zero_frequency() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_constraint(A == 0);
  gr.add_congruence(B %= 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (gr.frequency(Linear_Expression(A), num, den, valn, vald)
             && num == 0 && den == 1 && valn == 0 && vald == 1);
  print_congruences(gr, "*** gr ***");

  return ok;
}

/*! @verifies PPL-SPEC-001270 */
bool
origin_coordinate_has_zero_frequency() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_constraint(A == 0);
  gr.add_constraint(B == 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (gr.frequency(Linear_Expression(A), num, den, valn, vald)
             && num == 0 && den == 1 && valn == 0 && vald == 1);
  print_congruences(gr, "*** gr ***");

  return ok;
}

/*! @verifies PPL-SPEC-001270 */
bool
coupled_parity_congruence_gives_even_coordinate_frequency() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence((A %= 0) / 1);
  gr.add_congruence((2*A - B %= 0) / 2);
  print_congruences(gr, "*** gr ***");

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (gr.frequency(Linear_Expression(B), num, den, valn, vald)
             && num == 2 && den == 1 && valn == 0 && vald == 1);
  print_congruences(gr, "*** gr ***");
  nout << num << den;
  return ok;
}


// Exact frequency is the rational gcd of parameter dot products. A line
// with a nonzero dot product makes it undefined. Literal representatives in
// these green cases are independently nearest to zero, without tie choices.
/*! @verifies PPL-SPEC-001270 */
bool
check_literal_grid_frequency(const Grid& grid, const Linear_Expression& expr,
                             const mpq_class& expected_frequency,
                             const mpq_class& expected_value,
                             bool expected_defined = true) {
  const Grid saved(grid);
  Coefficient fn = 97, fd = 101, vn = 103, vd = 107;
  const bool defined = grid.frequency(expr, fn, fd, vn, vd);
  if (!defined) {
    // The separately held untouched-output contract test inspects the output
    // arguments; ordinary undefined queries here check only the Boolean.
    return !expected_defined && grid.OK() && grid == saved;
  }
  if (!expected_defined || fd <= 0 || vd <= 0 || fn < 0) return false;
  mpq_class frequency, value;
  if (assign_r(frequency.get_num(), fn, ROUND_NOT_NEEDED) != V_EQ
      || assign_r(frequency.get_den(), fd, ROUND_NOT_NEEDED) != V_EQ
      || assign_r(value.get_num(), vn, ROUND_NOT_NEEDED) != V_EQ
      || assign_r(value.get_den(), vd, ROUND_NOT_NEEDED) != V_EQ)
    return false;
  frequency.canonicalize();
  value.canonicalize();
  const bool ok = frequency == expected_frequency && value == expected_value
    && grid.OK() && grid == saved;
  if (!ok) {
    nout << "grid frequency=" << frequency << " value=" << value
         << " expected=" << expected_frequency << ',' << expected_value
         << '\n';
    print_congruences(grid, "*** frequency query grid ***");
  }
  return ok;
}

// The image is 61/30 + Z(2/3) + Z(4/5) = 1/30 + (2/15)Z.
// Its closest representative is 1/30; negating the query gives -1/30.
/*! @verifies PPL-SPEC-001270 */
bool
frequency_coprime_parameter_denominators() {
  const Variable A(0), B(1), C(2);
  Grid input(3, EMPTY);
  input.add_grid_generator(grid_point(A + 30*B - 20*C, 60));
  input.add_grid_generator(parameter(A, 3));
  input.add_grid_generator(parameter(2*B, 5));
  for (Representation storage : {DENSE, SPARSE}) {
    Linear_Expression expr(2*A + 2*B + 3*C + 2);
    expr.set_representation(storage);
    if (!check_literal_grid_frequency(input, expr, mpq_class(2, 15),
                                      mpq_class(1, 30))
        || !check_literal_grid_frequency(input, -expr, mpq_class(2, 15),
                                         mpq_class(-1, 30))) return false;
  }
  return true;
}

// The line (1,2,0,0) and independent D parameter have zero dot product.
// 2A-B+C has image 8/3+(5/2)Z = 1/6+(5/2)Z;
// 2A-B is constant 2/3.
/*! @verifies PPL-SPEC-001270 */
bool
frequency_annihilated_line_and_parameter_support() {
  const Variable A(0), B(1), C(2), D(3);
  Grid input(4, EMPTY);
  input.add_grid_generator(grid_point(3*A + 2*B + 12*C, 6));
  input.add_grid_generator(grid_line(A + 2*B));
  input.add_grid_generator(parameter(5*C, 2));
  input.add_grid_generator(parameter(7*D));
  return check_literal_grid_frequency(input, 2*A - B + C,
                                      mpq_class(5, 2), mpq_class(1, 6))
    && check_literal_grid_frequency(input, 2*A - B,
                                    mpq_class(0), mpq_class(2, 3))
    && check_literal_grid_frequency(input, A, mpq_class(0), mpq_class(0), false);
}

// Reflected/redundant steps 2,5,-7 times (2,3) generate Z(2,3),
// since 5-2*2=1. A+2B therefore has period8 and value1/4.
/*! @verifies PPL-SPEC-001270 */
bool
frequency_redundant_reflected_basis_gcd() {
  const Variable A(0), B(1), C(2);
  Grid input(3, EMPTY);
  input.add_grid_generator(grid_point(A, 4));
  input.add_grid_generator(parameter(4*A + 6*B));
  input.add_grid_generator(parameter(10*A + 15*B));
  input.add_grid_generator(parameter(-14*A - 21*B));
  input.add_grid_generator(grid_line(C));
  Grid literal(3, EMPTY);
  literal.add_grid_generator(grid_point(A, 4));
  literal.add_grid_generator(parameter(2*A + 3*B));
  literal.add_grid_generator(grid_line(C));
  if (literal.is_empty() || input != literal) return false;
  for (Representation storage : {DENSE, SPARSE}) {
    Linear_Expression expr(A + 2*B);
    expr.set_representation(storage);
    if (!check_literal_grid_frequency(input, expr, mpq_class(8),
                                      mpq_class(1, 4))) return false;
  }
  return true;
}

// Intersection solves A=2 mod6 and A=5 mod9 as A=14 mod18.
// The pre-intersection copy keeps period6; A+2B+5 has residue2 in both.
/*! @verifies PPL-SPEC-001270 */
bool
frequency_intersection_copy_residue_history() {
  const Variable A(0), B(1);
  Grid original(2);
  original.add_congruence((A %= 2) / 6);
  original.add_constraint(2*B == 1);
  if (!check_literal_grid_frequency(original, A + 2*B + 5,
                                    mpq_class(6), mpq_class(2))) return false;
  const Grid snapshot(original);
  Grid donor(2);
  donor.add_congruence((A %= 5) / 9);
  original.intersection_assign(donor);
  Grid literal(2);
  literal.add_congruence((A %= 14) / 18);
  literal.add_constraint(2*B == 1);
  if (literal.is_empty() || original != literal) return false;
  return check_literal_grid_frequency(original, A + 2*B + 5,
                                      mpq_class(18), mpq_class(2))
    && check_literal_grid_frequency(snapshot, A + 2*B + 5,
                                    mpq_class(6), mpq_class(2));
}

// Independent steps6 and4 become -18/5 and8/5 after A'=(-3A+2B+1)/5.
// Their gcd is2/5 and the origin maps to2/5, hence representative0.
/*! @verifies PPL-SPEC-001270 */
bool
frequency_affine_sign_denominator_history() {
  const Variable A(0), B(1);
  Grid input(2);
  input.add_congruence((A %= 1) / 2);
  input.add_congruence((B %= 2) / 4);
  if (!check_literal_grid_frequency(input, A + 2*B - 5,
                                    mpq_class(2), mpq_class(0))) return false;
  const Grid snapshot(input);
  input.affine_image(A, -3*A + 2*B + 1, 5);
  if (!check_literal_grid_frequency(input, A,
                                    mpq_class(2, 5), mpq_class(0))) return false;
  input.affine_image(A, -A);
  return check_literal_grid_frequency(input, A,
                                      mpq_class(2, 5), mpq_class(0))
    && check_literal_grid_frequency(snapshot, A - 1,
                                    mpq_class(2), mpq_class(0));
}

// Introducing a continuous A direction changes a formerly constant
// annihilator query to undefined; a solved copy retains the old constant.
/*! @verifies PPL-SPEC-001270 */
bool
frequency_constant_to_continuous_copy_history() {
  const Variable A(0), B(1), C(2);
  Grid input(3, EMPTY);
  input.add_grid_generator(grid_point(2*A + 3*B));
  input.add_grid_generator(parameter(4*A + 6*B));
  input.add_grid_generator(grid_line(C));
  const Linear_Expression expr(3*A - 2*B + 7);
  if (!check_literal_grid_frequency(input, expr,
                                    mpq_class(0), mpq_class(7))) return false;
  const Grid snapshot(input);
  input.add_grid_generator(grid_line(A));
  if (!check_literal_grid_frequency(input, expr,
                                    mpq_class(0), mpq_class(0), false)
      || !check_literal_grid_frequency(snapshot, expr,
                                        mpq_class(0), mpq_class(7))) return false;
  const Grid empty(3, EMPTY);
  return check_literal_grid_frequency(empty, expr,
                                      mpq_class(0), mpq_class(0), false);
}

/*! @verifies PPL-SPEC-001270 */
bool
held_zero_dimension_constant_frequency() {
  const Grid zero(0, UNIVERSE);
  for (int constant : {-7, 7}) {
    Coefficient fn = 97, fd = 101, vn = 103, vd = 107;
    const bool defined = zero.frequency(Linear_Expression(constant),
                                        fn, fd, vn, vd);
    if (!defined || fn != 0 || fd != 1 || vn != constant || vd != 1)
      return false;
  }
  return zero.OK() && !zero.is_empty();
}

/*! @verifies PPL-SPEC-001270 */
bool
held_nearest_shifted_frequency_value() {
  const Variable A(0);
  Grid input(1);
  input.add_congruence((A %= 1) / 4);
  for (int shift : {102, -104}) {
    Coefficient fn = 97, fd = 101, vn = 103, vd = 107;
    const bool defined = input.frequency(A + shift, fn, fd, vn, vd);
    const int expected = shift == 102 ? -1 : 1;
    if (!defined || fd <= 0 || vd <= 0
        || fn != 4*fd || vn != expected*vd) return false;
  }
  return input.OK();
}

/*! @verifies PPL-SPEC-001270 */
bool
held_undefined_frequency_preserves_output_arguments() {
  const Variable A(0);
  const Grid universe(1);
  Coefficient fn = 97, fd = 101, vn = 103, vd = 107;
  const bool defined = universe.frequency(A, fn, fd, vn, vd);
  return !defined && fn == 97 && fd == 101 && vn == 103 && vd == 107
    && universe.OK();
}

} // namespace


namespace {
/*!
  @verifies PPL-SPEC-001270
*/
Grid coupled_rational_query_grid() {
  const Variable A(0),B(1),C(2);Grid result(3,EMPTY);
  result.add_grid_generator(grid_point(6*A+4*B-3*C,12));
  result.add_grid_generator(parameter(4*A+3*B,6));
  result.add_grid_generator(parameter(2*A-4*B+9*C,12));
  return result;
}

/*! @verifies PPL-SPEC-001270 */
bool three_dimensional_parameter_dot_products_have_literal_gcds_and_nearest_values() {
  const Variable A(0),B(1),C(2);
  for (bool congruence_origin : {false,true}) {
    const Grid donor(coupled_rational_query_grid());const Congruence_System cgs=donor.congruences();
    const Grid input=congruence_origin ? Grid(cgs) : coupled_rational_query_grid();
    for (Representation rep : {DENSE,SPARSE}) {
      Linear_Expression periodic(2*A+3*B-C),coprime(3*A-2*B+4*C+5),normal(27*A-36*B-22*C);
      periodic.set_representation(rep);coprime.set_representation(rep);normal.set_representation(rep);
      if (!check_literal_grid_frequency(input,periodic,mpq_class(17,12),mpq_class(-7,12))
          || !check_literal_grid_frequency(input,coprime,mpq_class(1,6),mpq_class(0))
          || !check_literal_grid_frequency(input,normal,mpq_class(0),mpq_class(7)))return false;
    }
    if (donor!=Grid(cgs))return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001270 */
bool signed_shifted_lattice_forms_choose_the_independently_nearest_coset_value() {
  const Variable A(0),B(1),C(2);const Grid input(coupled_rational_query_grid());
  const Linear_Expression periodic=2*A+3*B-C,normal=27*A-36*B-22*C;
  for (int scale : {-2,-1,1,2})for (int multiple : {-1,0,1})for (int shift : {-4,-1,0,2}) {
    const mpq_class period=mpq_class(scale<0 ? -scale : scale)*mpq_class(17,12);
    const mpq_class base=mpq_class(scale)*mpq_class(9,4)+7*multiple+shift;
    const mpq_class quotient=base/period;const mpz_class numerator=quotient.get_num(),denominator=quotient.get_den();
    mpz_class floor;mpz_fdiv_q(floor.get_mpz_t(),numerator.get_mpz_t(),denominator.get_mpz_t());
    mpq_class nearest=base-period*floor;if (2*nearest>period)nearest-=period;
    // These choices never tie:12*base is integral, while half-period
    // congruence would require an incompatible odd numerator.
    if (2*nearest==period || 2*nearest==-period)return false;
    if (!check_literal_grid_frequency(input,scale*periodic+multiple*normal+shift,period,nearest))return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001270 */
bool continuous_direction_release_preserves_undefined_outputs_and_the_constant_annihilator() {
  const Variable A(0),B(1),C(2);Grid input(coupled_rational_query_grid());const Grid snapshot(input);
  input.add_grid_generator(grid_line(4*A+3*B));
  for (Linear_Expression expr : {2*A+3*B-C,3*A-2*B+4*C+5}) {
    Coefficient fn=97,fd=101,vn=103,vd=107;
    if (input.frequency(expr,fn,fd,vn,vd) || fn!=97 || fd!=101 || vn!=103 || vd!=107)return false;
  }
  if (!check_literal_grid_frequency(input,27*A-36*B-22*C,mpq_class(0),mpq_class(7)))return false;
  input.add_grid_generator(grid_line(2*A-4*B+9*C));Grid plane(3);plane.add_constraint(27*A-36*B-22*C==7);
  return input==plane && check_literal_grid_frequency(snapshot,2*A+3*B-C,mpq_class(17,12),mpq_class(-7,12))
    && input.OK() && snapshot.OK();
}
/*! @verifies PPL-SPEC-001270 */
bool frequency_dimension_rejections_and_empty_constant_queries_obey_output_contracts() {
  for (dimension_type dim : {0U,1U,3U})for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    const Grid input(dim,kind),saved(input);Coefficient fn=97,fd=101,vn=103,vd=107;bool caught=false;
    try { input.frequency(Linear_Expression(Variable(dim)),fn,fd,vn,vd); }
    catch (const std::invalid_argument&) { caught=true; }
    if (!caught || input!=saved)return false;
    // Do not infer an output guarantee for exceptions. Reinitialize before
    // checking the explicitly documented false-return preservation promise.
    fn=97;fd=101;vn=103;vd=107;
    const bool defined=input.frequency(Linear_Expression(11),fn,fd,vn,vd);
    if (kind==EMPTY) {
      if (defined || fn!=97 || fd!=101 || vn!=103 || vd!=107)return false;
    }
    else if (!defined || fn!=0 || fd!=1 || vn!=11 || vd!=1)return false;
    if (input!=saved || !input.OK())return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(universe_and_empty_grid_have_no_coordinate_frequency);
  DO_TEST(zero_dimensional_universe_has_constant_frequency);
  DO_TEST(integer_coordinate_has_unit_frequency);
  DO_TEST(free_coordinate_has_no_frequency);
  DO_TEST(sum_of_integer_coordinates_has_unit_frequency);
  DO_TEST(integer_and_odd_coordinate_sum_has_even_frequency);
  DO_TEST(weighted_odd_coordinate_sum_keeps_even_frequency);
  DO_TEST(rational_coordinate_frequency_has_fractional_period);
  DO_TEST(shifted_weighted_odd_coordinates_have_even_frequency);
  DO_TEST(relational_generator_frequency_preserves_grid);
  DO_TEST(fixed_rational_coordinate_has_zero_frequency);
  DO_TEST(fixed_zero_coordinate_has_zero_frequency);
  DO_TEST(origin_coordinate_has_zero_frequency);
  DO_TEST(coupled_parity_congruence_gives_even_coordinate_frequency);
  DO_TEST(frequency_coprime_parameter_denominators);
  DO_TEST(frequency_annihilated_line_and_parameter_support);
  DO_TEST(frequency_redundant_reflected_basis_gcd);
  DO_TEST(frequency_intersection_copy_residue_history);
  DO_TEST(frequency_affine_sign_denominator_history);
  DO_TEST(frequency_constant_to_continuous_copy_history);
  DO_TEST(held_zero_dimension_constant_frequency);
  DO_TEST(held_nearest_shifted_frequency_value);
  DO_TEST(held_undefined_frequency_preserves_output_arguments);
  DO_TEST(three_dimensional_parameter_dot_products_have_literal_gcds_and_nearest_values);
  DO_TEST(signed_shifted_lattice_forms_choose_the_independently_nearest_coset_value);
  DO_TEST(continuous_direction_release_preserves_undefined_outputs_and_the_constant_annihilator);
  DO_TEST(frequency_dimension_rejections_and_empty_constant_queries_obey_output_contracts);
END_MAIN
