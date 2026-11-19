/* Test Polyhedron::constraints().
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
#include <vector>
#include <array>

namespace {

/*!
 * @verifies PPL-SPEC-001327
 */
bool
constraints_roundtrip_explicit_contradiction() {
  Variable A(0);

  C_Polyhedron ph1(2);
  ph1.add_constraint(0*A == 1);

  print_constraints(ph1, "*** ph1 constraints ***");

  C_Polyhedron known_result = ph1;

  Constraint_System cs = ph1.constraints();
  C_Polyhedron ph2(cs);

  bool ok = (ph2 == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
constraints_roundtrip_empty_positive_dimension() {
  C_Polyhedron ph1(3, EMPTY);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron known_result = ph1;

  Constraint_System cs = ph1.constraints();
  C_Polyhedron ph2(cs);

  bool ok = (ph2 == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
constraints_roundtrip_zero_dimensional_empty() {
  C_Polyhedron ph1(0);
  ph1.add_constraint(Linear_Expression::zero() == 1);
  C_Polyhedron known_result(ph1);

  const Constraint_System cs = ph1.constraints();

  C_Polyhedron ph2(cs);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** ph2 ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
constraints_roundtrip_pending_quadrant() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.generators();
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(B >= 0);

  C_Polyhedron known_result(ph1);

  Constraint_System cs = ph1.constraints();
  C_Polyhedron ph2(cs);

  bool ok = (ph2 == known_result);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");
  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
constraints_roundtrip_pending_generator_quadrant() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point());
  ph1.constraints();
  ph1.add_generator(ray(A));
  ph1.add_generator(ray(B));

  C_Polyhedron known_result(ph1);

  Constraint_System cs = ph1.constraints();
  C_Polyhedron ph2(cs);

  bool ok = (ph2 == known_result);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");
  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
exported_constraints_are_independently_mutable() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  print_constraints(ph, "*** ph ***");

  Constraint_System cs = ph.constraints();
  cs.insert(A >= B);

  print_constraints(cs, "*** cs ***");

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A >= B);

  return C_Polyhedron(cs) == known_result;
}

// Evaluate public mathematical coefficients directly at a rational witness.
/*!
 * @verifies PPL-SPEC-001326
 */
bool constraint_accepts(const Constraint& c,
                        const std::vector<mpq_class>& coordinates) {
  if (c.space_dimension() != coordinates.size()) return false;
  mpq_class value;
  assign_r(value, c.inhomogeneous_term(), ROUND_NOT_NEEDED);
  for (dimension_type i = 0; i != c.space_dimension(); ++i) {
    mpq_class coefficient;
    assign_r(coefficient, c.coefficient(Variable(i)), ROUND_NOT_NEEDED);
    value += coefficient * coordinates[i];
  }
  return c.is_equality() ? value == 0
    : c.is_strict_inequality() ? value > 0 : value >= 0;
}

/*!
  \brief Check constant universe equivalence.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000109
*/
bool constant_universe_equivalence() {
  const Linear_Expression zero;
  Constraint truth[] = {zero == 0, zero >= 0, zero > -1};
  const Constraint proper = Variable(0) >= 0;
  for (Constraint& c : truth) {
    c.set_space_dimension(1);
    if (!c.is_tautological() || c.is_inconsistent()
        || !constraint_accepts(c, {mpq_class(-1)})
        || c.is_equivalent_to(proper)) return false;
  }
  for (const Constraint& x : truth)
    for (const Constraint& y : truth)
      if (!x.is_equivalent_to(y)) return false;
  return !proper.is_tautological() && !proper.is_inconsistent()
    && !constraint_accepts(proper, {mpq_class(-1)});
}

/*!
  \brief Check constant empty equivalence independence.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000109
*/
bool constant_empty_equivalence_independence() {
  const Linear_Expression zero;
  Constraint empty_equality = zero == 1;
  Constraint empty_strict = zero > 0;
  empty_equality.set_space_dimension(1);
  empty_strict.set_space_dimension(1);
  const Constraint proper_equality = Variable(0) == 0;
  const Constraint proper_strict = Variable(0) > 0;
  // The cross-type conjunction has true/true, true/false and false/true
  // witnesses; none of the left constraints is a tautology.
  return empty_equality.is_inconsistent() && empty_strict.is_inconsistent()
    && !proper_equality.is_inconsistent() && !proper_strict.is_inconsistent()
    && empty_equality.is_equivalent_to(empty_strict)
    && !empty_equality.is_equivalent_to(proper_strict)
    && !proper_equality.is_equivalent_to(empty_strict)
    && !constraint_accepts(empty_equality, {mpq_class(0)})
    && !constraint_accepts(empty_strict, {mpq_class(1)})
    && constraint_accepts(proper_equality, {mpq_class(0)})
    && constraint_accepts(proper_strict, {mpq_class(1)});
}

/*!
  \brief Check scaled strict halfspaces.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000109
*/
bool scaled_strict_halfspaces() {
  Variable A(0);
  const Constraint cases[] = {A > 0, 2*A > 0, 3*A > 0};
  const Constraint shifted = A > 1;
  for (const Constraint& x : cases) {
    if (!constraint_accepts(x, {mpq_class(1, 2)})
        || constraint_accepts(x, {mpq_class(0)})
        || x.is_equivalent_to(shifted)) return false;
    for (const Constraint& y : cases)
      if (!x.is_equivalent_to(y)) return false;
    const Constraint copy(x);
    if (!copy.is_equal_to(x)) return false;
  }
  return !constraint_accepts(shifted, {mpq_class(1, 2)});
}

/*!
  \brief Check equality sign and offset.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000109
*/
bool equality_sign_and_offset() {
  Variable A(0), B(1);
  const Constraint positive = A + 2*B == 3;
  const Constraint reflected = -A - 2*B == -3;
  const Constraint offset = A + 2*B == 4;
  const Constraint copy(reflected);
  return positive.is_equivalent_to(reflected)
    && reflected.is_equivalent_to(positive)
    && copy.is_equal_to(reflected)
    && !positive.is_equivalent_to(offset)
    && constraint_accepts(positive, {mpq_class(3), mpq_class(0)})
    && constraint_accepts(reflected, {mpq_class(3), mpq_class(0)})
    && !constraint_accepts(offset, {mpq_class(3), mpq_class(0)});
}

/*!
 * @verifies PPL-SPEC-001326
 */
bool same_physical_row_different_topology() {
  Variable A(0), B(1);
  const Constraint closed = A - B >= 0;
  const Constraint strict = A > 0;
  const Constraint closed_copy(closed), strict_copy(strict);
  // These public factories yield equal stored coefficient vectors and kind,
  // but the last closed coordinate is a user variable, not NNC epsilon.
  return closed.space_dimension() == 2 && strict.space_dimension() == 1
    && !closed.is_equal_to(strict) && !strict.is_equal_to(closed)
    && !closed.is_equivalent_to(strict)
    && closed_copy.is_equal_to(closed) && strict_copy.is_equal_to(strict)
    && constraint_accepts(closed, {mpq_class(0), mpq_class(0)})
    && !constraint_accepts(strict, {mpq_class(0)});
}

/*!
 * @verifies PPL-SPEC-001326
 */
bool matched_and_distinct_dimension_truths() {
  const Linear_Expression zero;
  Constraint truth[] = {zero == 0, zero == 0, zero == 0};
  const dimension_type dimensions[] = {0, 1, 3};
  for (unsigned i = 0; i != 3; ++i)
    truth[i].set_space_dimension(dimensions[i]);
  for (unsigned i = 0; i != 3; ++i) {
    if (truth[i].space_dimension() != dimensions[i]
        || !truth[i].is_tautological()) return false;
    const Constraint copy(truth[i]);
    if (!copy.is_equal_to(truth[i])
        || !copy.is_equivalent_to(truth[i])) return false;
    for (unsigned j = 0; j != 3; ++j)
      if (truth[i].is_equivalent_to(truth[j]) != (i == j)) return false;
  }
  return constraint_accepts(truth[0], {})
    && constraint_accepts(truth[1], {mpq_class(-7)})
    && constraint_accepts(truth[2], {mpq_class(1), mpq_class(-2), mpq_class(3)});
}

// A closed half-plane slice with a free third coordinate has an independent
// generator description: (1/2,-1/3,0) + s*(1,0,0) + t*(0,0,1), s>=0.
/*!
 * @verifies PPL-SPEC-001326
 */
bool
constraint_system_representation_preserves_rational_halfplane() {
  const Variable A(0), B(1), C(2);
  Generator_System generators;
  generators.insert(point(3*A - 2*B, 6));
  generators.insert(ray(A));
  generators.insert(line(C));
  const C_Polyhedron expected(generators);
  for (Representation initial : {DENSE, SPARSE}) {
    Constraint_System source(initial);
    source.insert(2*A >= 1);
    source.insert(3*B == -1);
    source.set_space_dimension(3);
    const Constraint_System saved(source);
    const Representation other = initial == DENSE ? SPARSE : DENSE;
    for (Representation rep : {initial, other, other, initial}) {
      source.set_representation(rep);
      if (source.representation() != rep || source.space_dimension() != 3
          || source.empty() || !source.OK() || C_Polyhedron(source) != expected)
        return false;
      unsigned rows = 0;
      for (const Constraint& row : source) {
        if (row.representation() != rep || row.space_dimension() != 3
            || row.is_tautological() || !row.OK())
          return false;
        ++rows;
      }
      if (rows != 2)
        return false;
    }
    if (saved.representation() != initial || !saved.OK()
        || C_Polyhedron(saved) != expected)
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001326
 */
bool
constraint_system_conversion_preserves_strict_endpoints() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(closure_point(B, 2));
  generators.insert(point(2*A + B, 2));
  const NNC_Polyhedron expected(generators);
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint_System donor(rep);
    donor.insert(A > 0);
    donor.insert(A <= 1);
    donor.insert(2*B == 1);
    const Representation other = rep == DENSE ? SPARSE : DENSE;
    Constraint_System copy(donor, other);
    donor.clear();
    donor.insert(Linear_Expression::zero() == 1);
    copy.set_representation(rep);
    const NNC_Polyhedron actual(copy);
    if (copy.representation() != rep || copy.space_dimension() != 2
        || !copy.has_strict_inequalities() || !copy.OK() || actual != expected
        || !NNC_Polyhedron(donor).is_empty())
      return false;
    // Literal witnesses distinguish both endpoints and the interior.
    const std::array<Generator, 4> witnesses = {{
      point(B, 2), point(A + B, 2), point(2*A + B, 2), point(3*A + B, 2)}};
    const std::array<bool, 4> contained = {{false, true, true, false}};
    for (std::size_t i = 0; i != witnesses.size(); ++i) {
      Generator_System singleton(witnesses[i]);
      if (actual.contains(NNC_Polyhedron(singleton)) != contained[i])
        return false;
    }
  }
  return true;
}

/*!
  \brief Check constraint iterator assignment rebinds owner and position.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000109
*/
bool
constraint_iterator_assignment_rebinds_owner_and_position() {
  const Variable A(0), B(1), D(3);
  Constraint_System first(DENSE);
  first.insert(Linear_Expression::zero() >= 0);
  first.insert(A > 0);
  first.insert(A + B <= 3);
  Constraint_System second(SPARSE);
  second.insert(D == 7);
  Constraint_System::const_iterator assigned;
  unsigned rows = 0;
  for (Constraint_System::const_iterator i = first.begin();
       i != first.end(); ++i) {
    if (&(assigned = i) != &assigned || assigned != i
        || &*assigned != assigned.operator->()
        || !assigned->is_equal_to(*i))
      return false;
    const Constraint_System::const_iterator& alias = assigned;
    assigned = alias;
    if (assigned != i || assigned->is_tautological())
      return false;
    Constraint_System::const_iterator next = assigned;
    const Constraint_System::const_iterator previous = next++;
    if (previous != i)
      return false;
    ++assigned;
    if (assigned != next)
      return false;
    ++rows;
  }
  if (rows != 2)
    return false;
  assigned = second.begin();
  if (!assigned->is_equality() || assigned->space_dimension() != 4
      || assigned->coefficient(D) != 1 || assigned->coefficient(A) != 0
      || assigned->inhomogeneous_term() != -7)
    return false;
  ++assigned;
  if (assigned != second.end())
    return false;
  assigned = first.end();
  return assigned == first.end() && first.OK() && second.OK();
}

/*!
  @verifies PPL-SPEC-001326
*/
class Scoped_Constraint_Diagnostic {
  std::streambuf* original;
public:
  /*!
    @verifies PPL-SPEC-001326
  */
  explicit Scoped_Constraint_Diagnostic(std::ostream& output)
    : original(std::cerr.rdbuf(output.rdbuf())) {
  }
  /*! \brief
    Restore the standard-error stream buffer saved before diagnostic
    capture.

    @verifies PPL-SPEC-001326
  */
  ~Scoped_Constraint_Diagnostic() {
    std::cerr.rdbuf(original);
  }
};

/*!
  \brief Check proper congruence constraint rejection retains inputs.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000109
*/
bool
proper_congruence_constraint_rejection_retains_inputs() {
  const Variable A(0), B(1);
  const Congruence proper = (2*A - B %= 3) / 5;
  std::ostringstream before;
  proper.ascii_dump(before);
  for (Representation representation : {DENSE, SPARSE}) {
    bool rejected = false;
    try {
      const Constraint invalid(proper, representation);
      (void) invalid;
    }
    catch (const std::invalid_argument& error) {
      const std::string message(error.what());
      rejected = message.find("Constraint(cg)") != std::string::npos
        && message.find("equality") != std::string::npos;
    }
    std::ostringstream after;
    proper.ascii_dump(after);
    if (!rejected || after.str() != before.str() || !proper.OK()) {
      return false;
    }
  }
  const Congruence equality = (2*A - B %= 3) / 0;
  const Constraint converted(equality);
  // The conversion preserves the exact line 2*A-B=3.
  return converted.is_equality() && converted.coefficient(A) == 2
    && converted.coefficient(B) == -1
    && converted.inhomogeneous_term() == -3 && converted.OK();
}

/*!
 * @verifies PPL-SPEC-001326
 */
bool
constraint_default_diagnostics_preserve_machine_and_human_forms() {
  const Variable A(0);
  const std::array<Constraint, 3> constraints
    = {{A >= 2, A > 2, A == 2}};
  const std::array<const char*, 3> text
    = {{"A >= 2", "A > 2", "A = 2"}};
  for (std::size_t i = 0; i != constraints.size(); ++i) {
    const Constraint& constraint = constraints[i];
    std::ostringstream machine;
    {
      Scoped_Constraint_Diagnostic capture(machine);
      constraint.ascii_dump();
    }
    Constraint restored;
    std::istringstream input(machine.str());
    if (!restored.ascii_load(input) || !restored.OK()
        || restored.space_dimension() != 1 || restored.coefficient(A) != 1
        || restored.inhomogeneous_term() != -2
        || restored.type() != constraint.type()) {
      return false;
    }
    std::ostringstream human;
    {
      Scoped_Constraint_Diagnostic capture(human);
      constraint.print();
    }
    if (human.str() != text[i]) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001326
 * @verifies PPL-SPEC-001327
 */
template <typename Polyhedron_Type>
bool
polyhedron_status_replacement_history() {
  const Variable A(0), B(1);
  Polyhedron_Type current(0, EMPTY);
  Polyhedron_Type restored(3);
  for (unsigned phase = 0; phase != 5; ++phase) {
    if (phase == 1) {
      current = Polyhedron_Type(0);
    }
    else if (phase == 2) {
      current = Polyhedron_Type(2);
    }
    else if (phase == 3) {
      current.add_constraint(A == 2);
      current.add_constraint(B == -3);
    }
    else if (phase == 4) {
      current.add_constraint(A == 0);
    }
    // Exercise both valid representations before serializing their status.
    (void) current.minimized_constraints();
    (void) current.minimized_generators();
    std::ostringstream output;
    current.ascii_dump(output);
    std::istringstream input(output.str());
    if (!restored.ascii_load(input) || !current.OK() || !restored.OK()
        || restored.space_dimension() != (phase <= 1 ? 0 : 2)
        || restored.is_empty() != (phase == 0 || phase == 4)
        || restored.is_universe() != (phase == 1 || phase == 2)) {
      return false;
    }
    if (phase == 3
        && (restored.affine_dimension() != 0
            || restored.relation_with(point(2*A - 3*B))
                 != Poly_Gen_Relation::subsumes()
            || restored.relation_with(point(2*A - 2*B))
                 != Poly_Gen_Relation::nothing())) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check polyhedron public status histories roundtrip.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000109
*/
bool
polyhedron_public_status_histories_roundtrip() {
  return polyhedron_status_replacement_history<C_Polyhedron>()
    && polyhedron_status_replacement_history<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(constraints_roundtrip_explicit_contradiction);
  DO_TEST(constraints_roundtrip_empty_positive_dimension);
  DO_TEST(constraints_roundtrip_zero_dimensional_empty);
  DO_TEST(constraints_roundtrip_pending_quadrant);
  DO_TEST(constraints_roundtrip_pending_generator_quadrant);
  DO_TEST(exported_constraints_are_independently_mutable);
  DO_TEST(constant_universe_equivalence);
  DO_TEST(constant_empty_equivalence_independence);
  DO_TEST(scaled_strict_halfspaces);
  DO_TEST(equality_sign_and_offset);
  DO_TEST(same_physical_row_different_topology);
  DO_TEST(matched_and_distinct_dimension_truths);
  DO_TEST(constraint_system_representation_preserves_rational_halfplane);
  DO_TEST(constraint_system_conversion_preserves_strict_endpoints);
  DO_TEST(constraint_iterator_assignment_rebinds_owner_and_position);
  DO_TEST(proper_congruence_constraint_rejection_retains_inputs);
  DO_TEST(constraint_default_diagnostics_preserve_machine_and_human_forms);
  DO_TEST(polyhedron_public_status_histories_roundtrip);
END_MAIN
