/* Test class Congruence.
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
#include <string>
#include <sstream>
#include <vector>

namespace {

/* @verifies PPL-SPEC-000150 */
class Test_Congruence : public Congruence {
public:
  /* @verifies PPL-SPEC-000150 */
  Test_Congruence(Congruence cg) : Congruence(cg) {}
  /* @verifies PPL-SPEC-000150 */
  Test_Congruence(Constraint c) : Congruence(c) {}
  /*!
    \brief Check strong normalize.
    @verifies PPL-SPEC-000150
  */
  void strong_normalize() { Congruence::strong_normalize(); }
};

// Negative inhomogeneous term.
/*!
  \brief Check normalize negative inhomogeneous residue.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalize_negative_inhomogeneous_residue() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence a((A + 2*B + 3*C %= 5) / 7);
  a.strong_normalize();

  Test_Congruence b((A %= 5 - 3*C - 2*B) / 7);
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// Positive inhomogeneous term.
/*!
  \brief Check normalize positive inhomogeneous residue.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalize_positive_inhomogeneous_residue() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence a((A + 2*B + 3*C %= -5) / 7);
  a.strong_normalize();

  Test_Congruence b((A %= -5 - 3*C - 2*B) / 7);
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// Common factors and reducible positive inhomogeneous term.
/*!
  \brief Check normalize common factor and reducible residue.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalize_common_factor_and_reducible_residue() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence a((16*A + 2*B + 8*C + 64 %= 0) / 4);
  a.strong_normalize();

  Test_Congruence b((16*A + 2*B %= - 64 - 8*C) / 4);
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// Negative first coefficient.
/*!
  \brief Check normalize negative leading coefficient.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalize_negative_leading_coefficient() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence a((- A + 2*B + 3*C %= 5) / 7);
  a.strong_normalize();

  Test_Congruence b((- A %= - 2*B + 5 - 3*C) / 7);
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// Constructed with only the %= operator.
/*!
  \brief Check normalize default modulus congruence expression.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalize_default_modulus_congruence_expression() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence c(A + 4*B + 3*C %= 5);
  Test_Congruence a(c);
  //Test_Congruence a = (A + 4*B + 3*C %= 5);
  //Test_Congruence a(A + 4*B + 3*C %= 5);
  a.strong_normalize();

  Test_Congruence b(A + 4*B %= 5 - 3*C);
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// Equality congruence (a modulus of 0).
/*!
  \brief Check normalize zero modulus equality congruence.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalize_zero_modulus_equality_congruence() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence a((3*A + 24*B + 3*C %= -19) / 0);
  a.strong_normalize();

  Test_Congruence b((3*A + 24*B %= -19 - 3*C) / 0);
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// Constructed from a Constraint with the `/' operator.
/*!
  \brief Check normalize constraint division congruence.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalize_constraint_division_congruence() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence a((A + 4*B + 3*C == 17) / 3);
  a.strong_normalize();

  Test_Congruence b((A + 4*B == 17 - 3*C) / 3);
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// Constructed from a Constraint.
/*!
  \brief Check normalize congruence constructed from equality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalize_congruence_constructed_from_equality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence a(A + 4*B + 3*C == 17);
  a.strong_normalize();

  Test_Congruence b(A + 4*B == 17 - 3*C);
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// Set modulus with `/='.
/*!
  \brief Check normalization after modulus assignment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalization_after_modulus_assignment() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence a(A + 4*B + 3*C == 17);
  a /= 3;
  a.strong_normalize();

  Test_Congruence b(A + 4*B == 17 - 3*C);
  b /= 3;
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// is_tautological and is_inconsistent.
/*!
  \brief Check classify tautological and inconsistent congruences.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000141
*/
bool
classify_tautological_and_inconsistent_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence a(0*A + 0*B + 0*C %= 17);

  bool ok = (a.is_tautological()) && (!a.is_inconsistent());

  print_congruence(a,
    "*** a(0*A + 0*B + 0*C %= 17) ***");

  a = Test_Congruence((0*A + 0*B + 0*C %= 0) / 3);
  ok &= a.is_tautological()
    && !a.is_inconsistent();

  a = Test_Congruence((0*A + 0*B + 8 %= 0) / 4);
  ok &= a.is_tautological()
    && !a.is_inconsistent();

  print_congruence(a,
    "*** a = Test_Congruence((0*A + 0*B + 8 %= 0) / 4) ***");

  a = Test_Congruence(0*A + 0*B %= 17);
  a /= 0;
  ok &= !a.is_tautological()
    && a.is_inconsistent();

  print_congruence(a,
    "*** a = Test_Congruence(0*A + 0*B %= 17) ***");

  a = Test_Congruence((0*A + 0*B + 3 %= 0) / 0);
  a.strong_normalize();
  ok &= !a.is_tautological()
    && a.is_inconsistent();

  print_congruence(a,
    "*** a = Test_Congruence((0*A + 0*B + 3 %= 0) / 0) ***");

  a = Test_Congruence((0*A + 0*B + 4 %= 0) / 3);
  a.strong_normalize();
  ok &= !a.is_tautological()
    && a.is_inconsistent();

  print_congruence(a,
    "*** a = Test_Congruence((0*A + 0*B + 4 %= 0) / 3) ***");

  a = Test_Congruence((0*A + 1*B %= 1) / 3);
  ok &= !a.is_tautological()
    && !a.is_inconsistent();

  print_congruence(a,
    "*** a = Test_Congruence((0*A + 1*B %= 1) / 3) ***");

  return ok;
}

// Negative moduli.
/*!
  \brief Check normalize negative modulus.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalize_negative_modulus() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence a((A + 4*B + 3*C %= -4) / -3);
  a.strong_normalize();

  Test_Congruence b((A + 4*B %= -1 - 3*C) / -3);
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// Negative modulus and negative first coefficient.
/*!
  \brief Check normalize negative modulus and leading coefficient.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalize_negative_modulus_and_leading_coefficient() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  Test_Congruence a((-A + 4*B + 3*C + 17*D + 2*E %= -4) / -3);
  a.strong_normalize();

  Test_Congruence b((-A + 4*B %= - 3*C - 17*D - 2*E - 4) / -3);
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// Create from empty linear expression.
/*!
  \brief Check normalize constant congruence expression.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalize_constant_congruence_expression() {
  Linear_Expression le;
  Test_Congruence a(le %= le);
  a.strong_normalize();

  Test_Congruence b(le %= 0);
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// Linear expressions on both sides.
/*!
  \brief Check normalize congruence with expressions on both sides.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000150
*/
bool
normalize_congruence_with_expressions_on_both_sides() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence a((A - 5 %= 2*B + 3*C) / 7);
  a.strong_normalize();

  Test_Congruence b((-A %= -5 - 3*C - 2*B) / 7);
  b.strong_normalize();

  bool ok = (a == b);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");

  return ok;
}

// Try construct congruence from inequality constraint.
/*!
  \brief Check reject congruence constructed from inequality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000144
*/
bool
reject_congruence_constructed_from_inequality() {
  Variable A(0);
  Variable C(2);

  try {
    Congruence cg(A + C > 0);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Try access the coefficient of a space dimension higher than that of
// a congruence.
/*!
  \brief Check reject coefficient query beyond congruence dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000147
*/
bool
reject_coefficient_query_beyond_congruence_dimension() {
  Variable A(0);
  Variable C(2);

  Congruence cg(A + C %= 0);

  try {
    cg.coefficient(Variable(3));
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Check if the congruences are equivalent.
/*!
  \brief Check scaled congruences compare equivalent.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000151
*/
bool
scaled_congruences_compare_equivalent() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Test_Congruence a((A + 2*B + 3*C %= 5) / 7);

  Test_Congruence b((A + 2*B + 3*C %= 12) / 7);

  Test_Congruence c((2*A + 4*B + 6*C %= 10) / 14);

  bool ok = (a == b);
  ok &= (a == c);

  Test_Congruence d((2*A + 4*B + 6*C %= 10) / 7);

  ok &= (a != d);

  print_congruence(a, "*** a ***");
  print_congruence(b, "*** b ***");
  print_congruence(c, "*** c ***");
  print_congruence(d, "*** d ***");

  return ok;
}

// The constant-left factory selects storage independently of its source.
// The mathematical condition is 6*A - 9*B + 17 in Z, including when the
// coordinates themselves are rational.
/*!
  \brief Check constant left factory storage and rational residues.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000143
  @verifies PPL-SPEC-000145
*/
bool
constant_left_factory_storage_and_rational_residues() {
  const Variable A(0), B(1), C(2);
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression source(6*A - 9*B + 12,
                             rep == DENSE ? SPARSE : DENSE);
    source.set_space_dimension(3);
    const Linear_Expression saved(source);
    Congruence actual = Congruence::create(Coefficient(-5), source, rep);
    if (actual.representation() != rep || actual.space_dimension() != 3
        || actual.coefficient(A) != 6 || actual.coefficient(B) != -9
        || actual.coefficient(C) != 0 || actual.inhomogeneous_term() != 17
        || actual.modulus() != 1 || !actual.OK()
        || !source.is_equal_to(saved) || !source.OK())
      return false;
    actual.set_modulus(7);
    const Grid represented{Congruence_System(actual)};
    Grid expected(3);
    expected.add_congruence((6*A - 9*B %= -17) / 7);
    Grid inside(3, EMPTY);
    inside.add_grid_generator(grid_point(-17*A, 6));
    Grid outside(3, EMPTY);
    outside.add_grid_generator(grid_point(-33*A, 12));
    // The two residuals are respectively zero and one half.
    if (represented != expected || !represented.contains(inside)
        || represented.contains(outside) || !represented.OK())
      return false;
  }
  return true;
}


/*!
  \brief Check equality congruence ambient copies have literal coordinate
  substitution.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000145
  @verifies PPL-SPEC-000146
*/
bool equality_congruence_ambient_copies_have_literal_coordinate_substitution() {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    const Constraint original(2*A-3*B+6*C+5 == 0, representation);
    const Constraint saved(original);
    for (dimension_type dimension : {dimension_type(2), dimension_type(3), dimension_type(4)}) {
      const Congruence value(original, dimension, representation);
      Grid actual{Congruence_System(value)};
      Grid expected(dimension);
      if (dimension == 2) expected.add_congruence((2*A-3*B %= -5) / 0);
      else expected.add_congruence((2*A-3*B+6*C %= -5) / 0);
      if (!value.OK() || value.representation() != representation
          || value.space_dimension() != dimension || value.modulus() != 0
          || actual != expected || original != saved || !original.OK()) return false;
    }
  }
  return true;
}
/*!
  \brief Check equality congruence dimension constructor rejects inequalities
  without mutation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000144
*/
bool equality_congruence_dimension_constructor_rejects_inequalities_without_mutation() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE})
    for (bool strict : {false, true}) {
      const Constraint original(strict ? A-2*B > 3 : A-2*B >= 3, representation);
      const Constraint saved(original);
      for (dimension_type dimension : {dimension_type(1), dimension_type(2), dimension_type(3)}) {
        bool rejected = false;
        try { const Congruence invalid(original, dimension, representation); }
        catch (const std::invalid_argument&) { rejected = true; }
        if (!rejected || original != saved || !original.OK()) return false;
      }
      const Congruence recovered(Constraint(A-2*B == 3), dimension_type(2), representation);
      Grid actual{Congruence_System(recovered)};
      Grid expected(2); expected.add_congruence((A-2*B %= 3) / 0);
      if (actual != expected || !recovered.OK()) return false;
    }
  return true;
}
/*!
  \brief Check proper congruence text roundtrip preserves rational residue
  models.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000153
*/
bool proper_congruence_text_roundtrip_preserves_rational_residue_models() {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_Expression expression(6*A-9*B+5, representation); expression.set_space_dimension(3);
    const Congruence source = (expression %= 0) / 7;
    std::ostringstream dump; source.ascii_dump(dump);
    Congruence restored(representation == DENSE ? SPARSE : DENSE);
    std::istringstream input(dump.str());
    if (!restored.ascii_load(input) || !restored.OK()) return false;
    Grid actual{Congruence_System(restored)};
    // 6A-9B+5=7k. At B0, A=-5/6 is inside and A=-3/4 gives1/2, outside.
    Grid inside(3, EMPTY), outside(3, EMPTY);
    inside.add_grid_generator(grid_point(-5*A+0*C, 6));
    outside.add_grid_generator(grid_point(-3*A+0*C, 4));
    Grid expected(3); expected.add_congruence((6*A-9*B %= -5) / 7);
    if (actual != expected || !actual.contains(inside) || actual.contains(outside)
        || source.space_dimension() != 3 || !source.OK()) return false;
  }
  return true;
}

/* @verifies PPL-SPEC-000153 */
template <typename Row, typename Fresh>
bool every_incomplete_literal_row_dump(const Row& source, Fresh fresh) {
  std::ostringstream dump; source.ascii_dump(dump);
  std::istringstream tokenizer(dump.str());
  std::vector<std::string> tokens;
  for (std::string token; tokenizer >> token; ) tokens.push_back(token);
  if (tokens.empty() || !source.OK()) return false;
  std::string complete;
  for (const auto& token : tokens) complete += token + " ";
  Row restored = fresh();
  std::istringstream input(complete + " literal_row_boundary_sentinel");
  std::string sentinel, extra;
  if (!restored.ascii_load(input) || !restored.OK()
      || !(restored == source)
      || !(input >> sentinel) || sentinel != "literal_row_boundary_sentinel"
      || (input >> extra)) return false;
  std::string prefix;
  for (const auto& token : tokens) {
    Row rejected = fresh();
    std::istringstream interrupted(prefix);
    if (rejected.ascii_load(interrupted)) return false;
    // No reads of the failed result: only destruction follows this scope.
    prefix += token + " ";
  }
  return source.OK();
}

/*!
  \brief Check congruence authentic token prefixes reject interrupted owned
  rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000153
*/
bool congruence_authentic_token_prefixes_reject_interrupted_owned_rows() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    const auto fresh = [=]() { return Congruence(representation); };
    for (const Congruence& source : {Congruence(Constraint(2*A-3*B == 5), representation),
         Congruence((2*A-3*B %= 5) / 7, representation),
         Congruence((Linear_Expression(0) %= 0) / 1, representation),
         Congruence((Linear_Expression(0) %= 1) / 0, representation)}) {
      if (!every_incomplete_literal_row_dump(source, fresh)) return false;
    }
  }
  return true;
}

} // namespace

namespace {

/* @verifies PPL-SPEC-000153 */
std::vector<std::string>
congruence_machine_tokens(const Congruence& row) {
  std::ostringstream dump;
  row.ascii_dump(dump);
  std::istringstream tokenizer(dump.str());
  std::vector<std::string> tokens;
  for (std::string token; tokenizer >> token; ) tokens.push_back(token);
  return tokens;
}

/* @verifies PPL-SPEC-000153 */
std::string
join_congruence_machine_tokens(const std::vector<std::string>& tokens) {
  std::string result;
  for (const std::string& token : tokens) result += token + ' ';
  return result;
}

/* @verifies PPL-SPEC-000153 */
bool
congruence_scalar_frame(const Congruence& source, Representation destination,
                         int literal_constant, int literal_modulus) {
  std::ostringstream dump;
  source.ascii_dump(dump);
  Congruence receiver(destination);
  std::istringstream input(dump.str() + " FRAME");
  std::string sentinel;
  if (!receiver.ascii_load(input) || !receiver.OK()
      || receiver.space_dimension() != 2
      || receiver.coefficient(Variable(0)) != 2
      || receiver.coefficient(Variable(1)) != -3
      || receiver.modulus() != literal_modulus
      || (literal_modulus == 0
          ? receiver.inhomogeneous_term() != literal_constant
          : (receiver.inhomogeneous_term()-literal_constant) % literal_modulus != 0)
      || receiver.is_equality() != source.is_equality()
      || !(input >> sentinel) || sentinel != "FRAME") return false;
  // The literal small coefficients are coprime; no scaled-row oracle is used.
  return source.OK();
}

/*!
  \brief Check congruence machine frames preserve literal signed affine
  coefficients.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000153
*/
bool
congruence_machine_frames_preserve_literal_signed_affine_coefficients() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int constant : {-5, 0, 5}) {
      for (int modulus : {1, 2, 7, 31}) {
        Linear_Expression expression(2*A-3*B+constant, representation);
        const Congruence source = (expression %= 0) / modulus;
        for (Representation destination : {DENSE, SPARSE}) {
          if (!congruence_scalar_frame(source, destination, constant, modulus)) return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check congruence equality frames preserve literal zero moduli.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000153
*/
bool
congruence_equality_frames_preserve_literal_zero_moduli() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int constant : {-5, 0, 5}) {
      Linear_Expression expression(2*A-3*B+constant, representation);
      const Congruence source = (expression %= 0) / 0;
      for (Representation destination : {DENSE, SPARSE}) {
        if (!congruence_scalar_frame(source, destination, constant, 0)) return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check congruence machine input rejects wrong modulus markers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000153
*/
bool
congruence_machine_input_rejects_wrong_modulus_markers() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int modulus : {0, 1, 7}) {
      const Congruence source
        = Congruence((2*A-3*B %= 5) / modulus, representation);
      const std::vector<std::string> original = congruence_machine_tokens(source);
      if (original.size() < 2 || original.at(original.size()-2) != "m") return false;
      for (const std::string& bad : std::vector<std::string>{"M", "mod", "modulus", "=", "[", "]"}) {
        std::vector<std::string> tokens(original);
        tokens.at(tokens.size()-2) = bad;
        Congruence rejected(representation == DENSE ? SPARSE : DENSE);
        std::istringstream input(join_congruence_machine_tokens(tokens));
        if (rejected.ascii_load(input)) return false;
        // Nothing except destruction follows a failed load.
      }
      if (!source.OK()) return false;
    }
  }
  return true;
}

/*!
  \brief Check congruence machine input rejects missing or nonnumeric moduli.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000153
*/
bool
congruence_machine_input_rejects_missing_or_nonnumeric_moduli() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int modulus : {0, 1, 7}) {
      const Congruence source
        = Congruence((2*A-3*B %= 5) / modulus, representation);
      const std::vector<std::string> original = congruence_machine_tokens(source);
      if (original.size() < 2 || original.at(original.size()-2) != "m") return false;
      for (const std::string& bad : std::vector<std::string>{"", "invalid", "?", "none"}) {
        std::vector<std::string> tokens(original);
        tokens.back() = bad;
        Congruence rejected(representation);
        std::istringstream input(join_congruence_machine_tokens(tokens));
        if (rejected.ascii_load(input)) return false;
      }
      if (!source.OK()) return false;
    }
  }
  return true;
}

} // namespace


namespace {

/*!
  \brief Check translated nonconstant equalities are satisfiable but not
  tautological.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000141
*/
bool
translated_nonconstant_equalities_are_satisfiable_but_not_tautological() {
  for (Representation representation : {DENSE, SPARSE})
    for (dimension_type dim : {1U, 4U})
      for (dimension_type axis = 0; axis != dim; ++axis)
        for (int coefficient : {-3, -1, 1, 2})
          for (int constant : {-5, -1, 1, 4}) {
            const Variable v(axis);
            const Linear_Expression expression
              = coefficient*v + constant + 0*Variable(dim-1);
            const Congruence actual(expression == 0, representation);
            const Congruence saved(actual);
            // a*x+b=0 has the rational solution x=-b/a whenever a!=0,
            // while x=-b/a+1 is not a solution. Other coordinates are zero.
            Grid solutions(dim);
            solutions.add_congruence(actual);
            const Linear_Expression numerator = -constant*v + 0*Variable(dim-1);
            const Linear_Expression displaced
              = (-constant+coefficient)*v + 0*Variable(dim-1);
            if (!actual.is_equality() || actual.is_tautological()
                || actual.is_inconsistent() || !actual.OK()
                || !solutions.relation_with(grid_point(numerator, coefficient))
                      .implies(Poly_Gen_Relation::subsumes())
                || solutions.relation_with(grid_point(displaced, coefficient))
                     .implies(Poly_Gen_Relation::subsumes())
                || actual != saved || !solutions.OK())
              return false;
          }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(normalize_negative_inhomogeneous_residue);
  DO_TEST(normalize_positive_inhomogeneous_residue);
  DO_TEST(normalize_common_factor_and_reducible_residue);
  DO_TEST(normalize_negative_leading_coefficient);
  DO_TEST(normalize_default_modulus_congruence_expression);
  DO_TEST(normalize_zero_modulus_equality_congruence);
  DO_TEST(normalize_constraint_division_congruence);
  DO_TEST(normalize_congruence_constructed_from_equality);
  DO_TEST(normalization_after_modulus_assignment);
  DO_TEST(classify_tautological_and_inconsistent_congruences);
  DO_TEST(normalize_negative_modulus);
  DO_TEST(normalize_negative_modulus_and_leading_coefficient);
  DO_TEST(normalize_constant_congruence_expression);
  DO_TEST(normalize_congruence_with_expressions_on_both_sides);
  DO_TEST(reject_congruence_constructed_from_inequality);
  DO_TEST(reject_coefficient_query_beyond_congruence_dimension);
  DO_TEST(scaled_congruences_compare_equivalent);
  DO_TEST(constant_left_factory_storage_and_rational_residues);
  DO_TEST(equality_congruence_ambient_copies_have_literal_coordinate_substitution);
  DO_TEST(equality_congruence_dimension_constructor_rejects_inequalities_without_mutation);
  DO_TEST(proper_congruence_text_roundtrip_preserves_rational_residue_models);
  DO_TEST(congruence_authentic_token_prefixes_reject_interrupted_owned_rows);
  DO_TEST(congruence_machine_frames_preserve_literal_signed_affine_coefficients);
  DO_TEST(congruence_equality_frames_preserve_literal_zero_moduli);
  DO_TEST(congruence_machine_input_rejects_wrong_modulus_markers);
  DO_TEST(congruence_machine_input_rejects_missing_or_nonnumeric_moduli);
  DO_TEST(translated_nonconstant_equalities_are_satisfiable_but_not_tautological);
END_MAIN
