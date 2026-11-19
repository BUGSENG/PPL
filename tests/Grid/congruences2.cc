/* Test Congruence_System::satisfies_all_congruences().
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

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

/*!
  @verifies PPL-SPEC-001258
*/
class Test_Congruence_System : public Congruence_System {
public:
  /*!
    @verifies PPL-SPEC-001258
  */
  Test_Congruence_System() : Congruence_System() {}
  /*!
    @verifies PPL-SPEC-001258
  */
  Test_Congruence_System(Congruence_System cgs) : Congruence_System(cgs) {}
  /*!
    @verifies PPL-SPEC-001258
  */
  Test_Congruence_System(Congruence cg) : Congruence_System(cg) {}
  /*!
    @verifies PPL-SPEC-001258
    @verifies PPL-SPEC-001259
  */
  bool
  satisfies_all_congruences(const Grid_Generator& g) const {
    return Congruence_System::satisfies_all_congruences(g);
  }
};

// Public constructors.
/*!
  \brief Check construct and copy congruence system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000157
*/
bool
construct_and_copy_congruence_system() {
  Test_Congruence_System cgs0;

  print_congruences(cgs0, "*** cgs0 ***");

  Test_Congruence_System cgs1(cgs0);

  bool ok = (cgs1 == cgs0);

  print_congruences(cgs1, "*** cgs1(cgs0) ***");

  if (ok) {
    Variable A(0);
    Variable B(1);

    Test_Congruence_System cgs2((A - 3*B %= 5) / 2);

    ok &= !(cgs2 == cgs0) && !(cgs2 == cgs1);

    print_congruences(cgs2, "*** cgs2((A - 3*B %= 5) / 2) ***");
  }

  return ok;
}

// operator=
/*!
  \brief Check assign congruence system preserves rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000157
*/
bool
assign_congruence_system_preserves_rows() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence_System cgs0;

  Test_Congruence_System cgs1((A - 3*B + 21*C %= 5) / 2);

  cgs0 = cgs1;

  bool ok = (cgs0 == cgs1);

  print_congruences(cgs0, "*** cgs0 ***");

  return ok;
}

// space_dimension
/*!
  \brief Check congruence system reports ambient dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000158
*/
bool
congruence_system_reports_ambient_dimension() {
  Variable A(3);
  Variable B(7);
  Variable C(4);

  Test_Congruence_System cgs0((A - 3*B + 21*C %= 55) / 21);

  bool ok = (cgs0.space_dimension() == 8);

  print_congruences(cgs0, "*** cgs0((A - 3*B + 21*C %= 55) / 21) ***");

  return ok;
}

// clear
/*!
  \brief Check clear nonempty congruence system resets dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000158
*/
bool
clear_nonempty_congruence_system_resets_dimension() {
  Variable A(0);
  Variable B(1);

  Test_Congruence_System cgs0((A - 3*B %= 5) / 7);

  print_congruences(cgs0, "*** cgs0 ***");

  cgs0.clear();

  bool ok = (cgs0.space_dimension() == 0);

  print_congruences(cgs0, "*** cgs0.clear() ***");

  return ok;
}

// insert
/*!
  \brief Check inserted periodic rows are counted.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000159
*/
bool
inserted_periodic_rows_are_counted() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Test_Congruence_System cgs0((A - 3*B + C - 18*D %= 5) / 7);
  cgs0.insert((A %= 0) / 3);
  cgs0.insert((A + B %= 3) / 5);

  dimension_type tem = cgs0.num_proper_congruences();
  bool ok = (tem == 3);

  print_congruences(cgs0, "*** cgs0.insert ***");

  return ok;
}

// num_[non_]equalities
/*!
  \brief Check count zero modulus rows separately from periodic rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000159
*/
bool
count_zero_modulus_rows_separately_from_periodic_rows() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence_System cgs0((-A - B + 13*C %= 6) / 7);
  cgs0.insert((A %= 0) / 0);
  cgs0.insert((A + B %= 3) / 0);

  dimension_type neqs = cgs0.num_equalities();
  dimension_type npcgs = cgs0.num_proper_congruences();
  bool ok = (neqs == 2 && npcgs == 1);

  print_congruences(cgs0, "*** cgs0.insert ***");

  return ok;
}

// insert, including a row with all terms zero and an equality.
/*!
  \brief Check count zero coefficient rows and equalities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000159
*/
bool
count_zero_coefficient_rows_and_equalities() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence_System cgs0(0*A + 0*B %= -1);
  cgs0.insert((A + 0*B %= 1) / 0);
  cgs0.insert(0*A + 1*B %= 1);

  dimension_type neqs = cgs0.num_equalities();
  dimension_type npcgs = cgs0.num_proper_congruences();
  bool ok = (neqs == 1 && npcgs == 2);

  print_congruences(cgs0, "*** cgs0.insert ***");

  return ok;
}

/* If EXPECTED is true:
     If G satisfies CGS, then return true, else print an error message
     and return false.

   And if EXPECTED is false:
     If G satisfies CGS, then print an error message and return false,
     else return true.
*/
/* @verifies PPL-SPEC-001258 */
bool
satisfies(const Grid_Generator& g,
          const Test_Congruence_System& cgs,
          bool expected = true) {
  if (cgs.satisfies_all_congruences(g) == expected)
    return true;

  nout << g << " should";
  expected || nout << "fail to";
  nout << " satisfy " << cgs << "." << endl
       << "ASCII dump of " << g << ":" << endl;
  g.ascii_dump(nout);
  nout << "ASCII dump of " << cgs << ":" << endl;
  cgs.ascii_dump(nout);

  return false;
}

/* @verifies PPL-SPEC-001258 */
inline bool
fails_to_satisfy(const Grid_Generator& g,
                 const Congruence_System& cgs) {
  return satisfies(g, cgs, false);
}

// Divisor of 1.
/*!
  \brief Check integral generators satisfy congruence systems.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000157
  @verifies PPL-SPEC-000158
  @verifies PPL-SPEC-000159
*/
bool
integral_generators_satisfy_congruence_systems() {
  Variable A(0);
  Variable B(1);

  Test_Congruence_System cgs0((A - B %= 0) / 7);
  print_congruences(cgs0, "*** cgs0((A - B %= 0) / 7) ***");

  // Points.

  bool ok = (satisfies(grid_point(), cgs0));

  ok &= (satisfies(grid_point(A + B), cgs0));

  ok &= (fails_to_satisfy(grid_point(A + 2*B), cgs0));

  ok &= (fails_to_satisfy(grid_point(5*A + 2*B), cgs0));

  ok &= (satisfies(grid_point(5*A - 2*B), cgs0));

  // Parameters.

  ok &= (satisfies(parameter(3*A + 3*B), cgs0));

  ok &= (satisfies(parameter(0*A + 14*B), cgs0));

  ok &= (satisfies(parameter(-A + 13*B), cgs0));

  // Lines.

  ok &= (satisfies(grid_line(13*A + 13*B), cgs0));

  ok &= (fails_to_satisfy(grid_line(18*A + 14*B), cgs0));

  ok &= (fails_to_satisfy(grid_line(14*A - 21*B), cgs0));

  cgs0.insert((A %= 0) / 2);
  ok &= (fails_to_satisfy(grid_line(3*A), cgs0));
  print_congruences(cgs0,
                    "*** cgs0.clear(); cgs0.insert((A %= 0) / 2) ***");

  return ok;
}

// Divisors greater than 1.
/*!
  \brief Check rational generators satisfy congruence systems.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000157
  @verifies PPL-SPEC-000158
  @verifies PPL-SPEC-000159
*/
bool
rational_generators_satisfy_congruence_systems() {
  Variable A(0);
  Variable B(1);

  Test_Congruence_System cgs0((A - B %= 0) / 7);
  print_congruences(cgs0,
                    "*** cgs0((A - B %= 0) / 7) ***");

  // Points.

  bool ok = (satisfies(grid_point(A + B, 3), cgs0));

  ok &= (fails_to_satisfy(grid_point(A + 2*B, 3), cgs0));

  ok &= (fails_to_satisfy(grid_point(5*A + 2*B, 5), cgs0));

  ok &= (fails_to_satisfy(grid_point(5*A - 2*B, 7), cgs0));

  // Parameters.

  ok &= (satisfies(parameter(3*A + 3*B, 4), cgs0));

  ok &= (fails_to_satisfy(parameter(A + 14*B, 5), cgs0));

  ok &= (satisfies(parameter(-A + 13*B, 2), cgs0));

  // Lines.

  ok &= (satisfies(grid_line(13*A + 13*B), cgs0));

  ok &= (fails_to_satisfy(grid_line(18*A + 14*B), cgs0));

  ok &= (fails_to_satisfy(grid_line(14*A - 21*B), cgs0));

  cgs0.clear();
  cgs0.insert((A %= 0) / 2);
  ok &= (fails_to_satisfy(grid_line(3*A), cgs0));
  print_congruences(cgs0,
                    "*** cgs0.clear(); cgs0.insert((A %= 0) / 2) ***");

  return ok;
}

// clear empty congruence system
/*!
  \brief Check clear empty congruence system resets dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000158
*/
bool
clear_empty_congruence_system_resets_dimension() {
  Variable A(0);
  Variable B(1);

  Test_Congruence_System cgs0;

  print_congruences(cgs0, "*** cgs0 ***");

  cgs0.clear();

  bool ok = (cgs0.space_dimension() == 0);

  print_congruences(cgs0, "*** cgs0.clear() ***");

  return ok;
}

// Evaluate the defining rational equations directly, independently of the
// configured-integer scalar-product implementation.
/*!
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
mpz_class
reference_integer(Coefficient_traits::const_reference value) {
  mpz_class result;
  assign_r(result, value, ROUND_NOT_NEEDED);
  return result;
}

/*!
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
bool
reference_satisfaction(const Congruence_System& rows,
                        const Grid_Generator& generator) {
  const mpz_class divisor = generator.is_line()
    ? mpz_class(1) : reference_integer(generator.divisor());
  for (const auto& cg : rows) {
    mpq_class value = generator.is_point()
      ? mpq_class(reference_integer(cg.inhomogeneous_term())) : mpq_class(0);
    for (dimension_type i = 0; i < generator.space_dimension(); ++i) {
      value += mpq_class(reference_integer(cg.coefficient(Variable(i))))
        * reference_integer(generator.coefficient(Variable(i))) / divisor;
    }
    if (generator.is_line() || cg.is_equality()) {
      if (value != 0) return false;
    }
    else {
      value /= reference_integer(cg.modulus());
      if (value.get_den() != 1) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001258
    @verifies PPL-SPEC-001259 */
bool
wide_cancelling_products_preserve_affine_membership() {
  const Variable A(0), B(1);
  for (Representation rows : {DENSE, SPARSE}) {
    Congruence_System source(rows);
    source.insert(11*A - 13*B == 3);
    const Test_Congruence_System system(source);
    const std::vector<std::pair<Grid_Generator, bool>> cases = {
      {grid_point(16*A + 11*B, 11), true},
      {grid_point(16*A + 10*B, 11), false},
      {grid_point(-10*A - 11*B, 11), true},
      {grid_point(-10*A - 10*B, 11), false},
      {parameter(13*A + 11*B, 7), true},
      {parameter(13*A + 10*B, 7), false},
      {grid_line(13*A + 11*B), true},
      {grid_line(13*A + 10*B), false},
      {parameter(), true}, {grid_point(), false}
    };
    for (Representation descriptors : {DENSE, SPARSE}) {
      for (const auto& entry : cases) {
        Grid_Generator generator(entry.first);
        generator.set_representation(descriptors);
        if (reference_satisfaction(source, generator) != entry.second
            || system.satisfies_all_congruences(generator) != entry.second)
          return false;
      }
    }
    if (system != source || !system.OK()) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001258
    @verifies PPL-SPEC-001259 */
bool
wide_modulus_divisor_products_preserve_integer_steps() {
  const Variable A(0), B(1);
  for (Representation rows : {DENSE, SPARSE}) {
    Congruence_System source(rows);
    source.insert((A + B %= 0) / 17);
    const Test_Congruence_System system(source);
    const std::vector<std::pair<Grid_Generator, bool>> cases = {
      {grid_point(93*A + 94*B, 11), true},
      {grid_point(93*A + 93*B, 11), false},
      {grid_point(A, 11), false},
      {parameter(93*A + 94*B, 11), true},
      {parameter(A, 11), false},
      {parameter(16*A + B), true},
      {grid_line(16*A + B), false},
      {grid_line(A - B), true}, {parameter(A - B, 11), true},
      {parameter(), true}, {grid_point(), true}
    };
    for (Representation descriptors : {DENSE, SPARSE}) {
      for (const auto& entry : cases) {
        Grid_Generator generator(entry.first);
        generator.set_representation(descriptors);
        if (reference_satisfaction(source, generator) != entry.second
            || system.satisfies_all_congruences(generator) != entry.second)
          return false;
      }
    }
    if (system != source || !system.OK()) return false;
  }
  return true;
}

// Every input coefficient fits signed 8 bits. The dot product exceeds even
// the fast 32-bit accumulator; its exact residue still decides membership.
/*! @verifies PPL-SPEC-001258 */
bool
long_dot_products_preserve_exact_membership() {
  const dimension_type n
    = std::numeric_limits<int32_t>::max() / (127 * 127) + 2;
  Linear_Expression row(DENSE);
  row.set_space_dimension(n);
  for (dimension_type i = 0; i < n; ++i)
    row.set_coefficient(Variable(i), 127);
  row.set_coefficient(Variable(n - 1), 126);
  const mpz_class dot = mpz_class(n - 1) * 127 * 127 + 126 * 126;
  const int residue = static_cast<int>(mpz_class(dot % 125).get_si());
  Test_Congruence_System system((row - residue %= 0) / 125);
  Grid_Generator member = grid_point(row);
  member.set_representation(DENSE);
  if (!system.satisfies_all_congruences(member)) return false;
  row.set_coefficient(Variable(0), 126);
  Grid_Generator nonmember = grid_point(row);
  nonmember.set_representation(DENSE);
  return !system.satisfies_all_congruences(nonmember) && system.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(wide_cancelling_products_preserve_affine_membership);
  DO_TEST(wide_modulus_divisor_products_preserve_integer_steps);
  DO_TEST(long_dot_products_preserve_exact_membership);
  DO_TEST(construct_and_copy_congruence_system);
  DO_TEST(assign_congruence_system_preserves_rows);
  DO_TEST(congruence_system_reports_ambient_dimension);
  DO_TEST(clear_nonempty_congruence_system_resets_dimension);
  DO_TEST(inserted_periodic_rows_are_counted);
  DO_TEST(count_zero_modulus_rows_separately_from_periodic_rows);
  DO_TEST(count_zero_coefficient_rows_and_equalities);
  DO_TEST(integral_generators_satisfy_congruence_systems);
  DO_TEST(rational_generators_satisfy_congruence_systems);
  DO_TEST(clear_empty_congruence_system_resets_dimension);
END_MAIN
