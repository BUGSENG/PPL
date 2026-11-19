/* Affine guard and expression-preimage precision regressions.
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
#include <sstream>

namespace {

/*!
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
Relation_Symbol
reverse(Relation_Symbol r) {
  return r == LESS_OR_EQUAL ? GREATER_OR_EQUAL
       : r == GREATER_OR_EQUAL ? LESS_OR_EQUAL : r;
}

// Construct the backward old/new relation independently. No polyhedron
// affine-transfer method is used by this oracle.
/*!
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001211
*/
C_Polyhedron
preimage(const Constraint_System& target, const Linear_Expression& lhs,
         Relation_Symbol relation, const Linear_Expression& rhs) {
  const dimension_type n = target.space_dimension();
  C_Polyhedron result(n);
  result.add_space_dimensions_and_embed(n);
  for (auto& element : target) {
    Linear_Expression after(element.inhomogeneous_term());
    for (dimension_type j = 0; j < n; ++j)
      after += element.coefficient(Variable(j)) * Variable(n + j);
    result.add_constraint(element.is_equality() ? after == 0 : after >= 0);
  }
  Linear_Expression after(lhs.inhomogeneous_term());
  for (dimension_type j = 0; j < n; ++j) {
    const Coefficient a = j < lhs.space_dimension()
      ? lhs.coefficient(Variable(j)) : Coefficient_zero();
    after += a * Variable(n + j);
    if (a == 0) result.add_constraint(Variable(n + j) == Variable(j));
  }
  switch (relation) {
  case EQUAL: result.add_constraint(after == rhs); break;
  case LESS_OR_EQUAL: result.add_constraint(after <= rhs); break;
  case GREATER_OR_EQUAL: result.add_constraint(after >= rhs); break;
  default: throw std::logic_error("Unexpected affine oracle relation.");
  }
  result.remove_higher_space_dimensions(n);
  return result;
}

/*!
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
template <typename T>
std::string
record(const T& x) {
  std::ostringstream stream;
  x.ascii_dump(stream);
  return stream.str();
}

/*! @verifies PPL-SPEC-001115
 * @verifies PPL-SPEC-001116
 * @verifies PPL-SPEC-001210
 * @verifies PPL-SPEC-001211 */
template <typename Domain>
bool
guards() {
  const Variable x(0), y(1), z(2), w(3);
  for (auto storage : {DENSE, SPARSE}) {
    Constraint_System rows(storage);
    rows.set_space_dimension(4);
    rows.insert(x == 0);
    rows.insert(y >= -2);
    rows.insert(y <= 2);
    rows.insert(z >= 1);
    rows.insert(z <= 2);
    rows.insert(w - z == 1);
    const Domain initial(rows);
    for (auto relation : {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
      for (int scale : {-2, -1, 1, 2}) {
        const Linear_Expression lhs(0), rhs = scale * (2*x + y);
        const auto before = record(lhs) + record(rhs);
        Domain actual(initial), expected(initial);
        actual.generalized_affine_image(lhs,
          scale < 0 ? reverse(relation) : relation, rhs);
        if (relation != GREATER_OR_EQUAL) expected.add_constraint(y >= 0);
        if (relation != LESS_OR_EQUAL) expected.add_constraint(y <= 0);
        if (!actual.OK() || actual != expected
            || before != record(lhs) + record(rhs)) return false;
        Domain backward(initial);
        backward.generalized_affine_preimage(lhs,
          scale < 0 ? reverse(relation) : relation, rhs);
        if (backward != expected || !backward.OK()) return false;
      }
    }
    // No initial bound on y is needed. The fractional boundary is retained
    // with the selected carrier's native outward arithmetic.
    Domain unbounded(4), expected(4);
    unbounded.add_constraint(x == 0);
    expected.add_constraint(x == 0);
    expected.add_constraint(2*y >= 1);
    unbounded.generalized_affine_image(Linear_Expression(1), LESS_OR_EQUAL,
                                      3*x + 2*y);
    if (unbounded != expected || !unbounded.OK()) return false;
    // The residual 2*x-2*y has a finite range even though neither x nor y
    // is bounded. Independent interval sums cannot derive this z bound.
    Domain correlated(4), correlated_expected(4);
    correlated.add_constraint(x - y == 1);
    correlated_expected.add_constraint(x - y == 1);
    correlated_expected.add_constraint(z >= -2);
    correlated.generalized_affine_image(Linear_Expression(0), LESS_OR_EQUAL,
                                        2*x - 2*y + z);
    if (correlated != correlated_expected || !correlated.OK()) return false;
    Domain inconsistent(4);
    inconsistent.add_constraint(x - y == 1);
    inconsistent.add_constraint(z == -3);
    inconsistent.generalized_affine_image(Linear_Expression(0), LESS_OR_EQUAL,
                                          2*x - 2*y + z);
    if (!inconsistent.is_empty()) return false;
    Domain impossible(initial);
    impossible.generalized_affine_image(Linear_Expression(2), LESS_OR_EQUAL,
                                        Linear_Expression(1));
    if (!impossible.is_empty()) return false;
    Domain tautology(initial);
    const Linear_Expression constant(2);
    tautology.generalized_affine_image(constant, EQUAL, constant);
    if (tautology != initial) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001116
 * @verifies PPL-SPEC-001211 */
template <typename Domain>
bool
preimages(bool octagonal) {
  const Variable x(0), y(1), z(2), w(3);
  const Linear_Expression direction = octagonal ? x + y : x - y;
  for (auto storage : {DENSE, SPARSE}) {
    Constraint_System rows(storage);
    rows.set_space_dimension(4);
    rows.insert(direction >= 1);
    rows.insert(direction <= 3);
    rows.insert(z >= 0);
    rows.insert(z <= 1);
    rows.insert(w == 0);
    const Domain initial(rows);
    for (bool overlap : {false, true}) {
      const Linear_Expression rhs_base = overlap ? 2*x + z : 2*z + w;
      for (auto relation : {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
        for (int scale : {-2, -1, 1, 2}) {
          const Linear_Expression lhs = scale * direction + 1;
          const Linear_Expression rhs = scale * rhs_base + 1;
          const auto scaled_relation = scale < 0 ? reverse(relation) : relation;
          const auto before = record(lhs) + record(rhs);
          const auto exact = preimage(initial.constraints(), lhs,
                                      scaled_relation, rhs);
          Domain actual(initial), bounds(4);
          bounds.add_constraint(z >= 0);
          bounds.add_constraint(z <= 1);
          bounds.add_constraint(w == 0);
          if (relation != GREATER_OR_EQUAL)
            bounds.add_constraint(overlap ? Constraint(x >= 0)
                                          : Constraint(2*z >= 1));
          if (overlap && relation != LESS_OR_EQUAL)
            bounds.add_constraint(2*x <= 3);
          actual.generalized_affine_preimage(lhs, scaled_relation, rhs);
          if (!actual.OK() || actual.space_dimension() != 4
              || !bounds.contains(actual)
              || !C_Polyhedron(actual.constraints()).contains(exact)
              || (!overlap && actual != bounds)
              || before != record(lhs) + record(rhs)) {
            std::cerr << "Preimage: overlap=" << overlap << ", scale=" << scale
                      << ", relation=" << relation << std::endl;
            print_constraints(actual, "*** actual ***");
            print_constraints(bounds, "*** required native bounds ***");
            return false;
          }
        }
      }
    }
    // The same live expression may be passed twice. Equality constrains its
    // value, while the kernel directions remain existentially quantified.
    Domain aliased(initial);
    const auto before = record(direction);
    aliased.generalized_affine_preimage(direction, EQUAL, direction);
    if (aliased != initial || record(direction) != before) return false;
    // With no finite lhs extrema, only the unchanged coordinates survive.
    Domain no_range(4), frame(4);
    no_range.add_constraint(z >= 0);
    frame.add_constraint(z >= 0);
    no_range.generalized_affine_preimage(direction, EQUAL, 2*x + z);
    if (no_range != frame || !no_range.OK()) return false;
    Domain empty(4, EMPTY);
    empty.generalized_affine_preimage(direction, EQUAL, 2*x + z);
    if (!empty.is_empty() || empty.space_dimension() != 4) return false;
  }
  return true;
}

/*!
  \brief Check rational bd guards.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
*/
bool rational_bd_guards() { return guards<BD_Shape<mpq_class>>(); }
/*!
  \brief Check rational octagonal guards.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
bool rational_octagonal_guards() { return guards<Octagonal_Shape<mpq_class>>(); }
/*!
  \brief Check rational bd preimages.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001116
*/
bool rational_bd_preimages() { return preimages<BD_Shape<mpq_class>>(false); }
/*!
  \brief Check rational octagonal preimages.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001211
*/
bool rational_octagonal_preimages() {
  return preimages<Octagonal_Shape<mpq_class>>(true);
}
#if PPL_SUPPORTED_DOUBLE
/*!
  \brief Check floating bd guards.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
*/
bool floating_bd_guards() { return guards<BD_Shape<double>>(); }
/*!
  \brief Check floating octagonal guards.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
bool floating_octagonal_guards() { return guards<Octagonal_Shape<double>>(); }
/*!
  \brief Check floating bd preimages.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001116
*/
bool floating_bd_preimages() { return preimages<BD_Shape<double>>(false); }
/*!
  \brief Check floating octagonal preimages.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001211
*/
bool floating_octagonal_preimages() {
  return preimages<Octagonal_Shape<double>>(true);
}
#endif
/*!
  \brief Check integral bd guards.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
*/
bool integral_bd_guards() { return guards<BD_Shape<int>>(); }
/*!
  \brief Check integral octagonal guards.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
bool integral_octagonal_guards() { return guards<Octagonal_Shape<int>>(); }
/*!
  \brief Check integral bd preimages.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001116
*/
bool integral_bd_preimages() { return preimages<BD_Shape<int>>(false); }
/*!
  \brief Check integral octagonal preimages.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001211
*/
bool integral_octagonal_preimages() {
  return preimages<Octagonal_Shape<int>>(true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(rational_bd_guards);
  DO_TEST(rational_octagonal_guards);
  DO_TEST(rational_bd_preimages);
  DO_TEST(rational_octagonal_preimages);
#if PPL_SUPPORTED_DOUBLE
  DO_TEST(floating_bd_guards);
  DO_TEST(floating_octagonal_guards);
  DO_TEST(floating_bd_preimages);
  DO_TEST(floating_octagonal_preimages);
#endif
  DO_TEST(integral_bd_guards);
  DO_TEST(integral_octagonal_guards);
  DO_TEST(integral_bd_preimages);
  DO_TEST(integral_octagonal_preimages);
END_MAIN
