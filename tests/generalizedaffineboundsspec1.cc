/* Generalized affine image range regressions.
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
#include <type_traits>

namespace {

// Build the old/new relation independently; do not use the polyhedron
// generalized-affine implementation as the oracle.
/*!
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001210
*/
C_Polyhedron
project(const Constraint_System& source, const Linear_Expression& lhs,
        Relation_Symbol relation, const Linear_Expression& rhs) {
  const dimension_type n = source.space_dimension();
  C_Polyhedron result(source);
  result.add_space_dimensions_and_embed(n);
  Linear_Expression after(lhs.inhomogeneous_term());
  for (dimension_type i = 0; i < n; ++i) {
    const Coefficient coefficient = i < lhs.space_dimension()
      ? lhs.coefficient(Variable(i)) : Coefficient_zero();
    after += coefficient * Variable(n + i);
    if (coefficient == 0) {
      result.add_constraint(Variable(n + i) == Variable(i));
    }
  }
  switch (relation) {
  case EQUAL: result.add_constraint(after == rhs); break;
  case LESS_OR_EQUAL: result.add_constraint(after <= rhs); break;
  case GREATER_OR_EQUAL: result.add_constraint(after >= rhs); break;
  default: throw std::logic_error("Unexpected affine oracle relation.");
  }
  Variables_Set old;
  for (dimension_type i = 0; i < n; ++i) old.insert(Variable(i));
  result.remove_space_dimensions(old);
  return result;
}

/*!
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001210
*/
Constraint_System
source(unsigned mode, Representation storage) {
  const Variable x(0), y(1), z(2), w(3);
  Constraint_System rows(storage);
  rows.set_space_dimension(4);
  if (mode != 2) rows.insert(x <= 2);
  if (mode == 0) rows.insert(x >= 0);
  rows.insert(y >= -1);
  rows.insert(y <= 1);
  rows.insert(z >= 2);
  rows.insert(z <= 3);
  rows.insert(w - z == 1);
  return rows;
}

/*!
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001210
*/
template <typename Domain>
bool
transfer(const Constraint_System& rows, const Linear_Expression& lhs,
         Relation_Symbol relation, const Linear_Expression& rhs,
         bool alias = false) {
  const Domain initial(rows);
  const Constraint_System entry = initial.constraints();
  const C_Polyhedron exact = project(entry, lhs, relation, rhs);
  const Domain expected(exact);
  Domain actual(initial);
  std::ostringstream before, after;
  lhs.ascii_dump(before);
  rhs.ascii_dump(before);
  if (alias) actual.generalized_affine_image(lhs, relation, lhs);
  else actual.generalized_affine_image(lhs, relation, rhs);
  lhs.ascii_dump(after);
  rhs.ascii_dump(after);
  if (!actual.OK() || actual.space_dimension() != 4
      || before.str() != after.str()
      || !C_Polyhedron(actual.constraints()).contains(exact)
      || actual != expected) {
    print_constraints(actual, "*** affine image ***");
    print_constraints(expected, "*** old/new projection abstraction ***");
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001115
 * @verifies PPL-SPEC-001210 */
template <typename Domain>
bool
images(bool octagonal) {
  const Variable x(0), y(1), z(2), w(3);
  const Linear_Expression direction = octagonal ? x + y : x - y;
  for (auto storage : {DENSE, SPARSE}) {
    for (unsigned mode : {0u, 1u, 2u}) {
      const auto rows = source(mode, storage);
      for (auto relation : {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
        // General objectives use all old-state correlations and the LP path.
        // Floating oracle views need exactly representable coefficient
        // denominators even in the narrow checked-coefficient build.
        const int positive_scale =
          std::is_floating_point_v<typename Domain::coefficient_type_base>
            ? 4 : 3;
        for (int scale : {-2, 2, positive_scale}) {
          const Linear_Expression lhs = scale * direction + 1;
          if (!transfer<Domain>(rows, lhs, relation, x + y + z)
              || !transfer<Domain>(rows, lhs, relation, z + w)
              // w=z+1 makes 2*z-w range over [1,2], distinguishing
              // relational optimization from independent interval sums.
              || !transfer<Domain>(rows, lhs, relation, 2*z - w)
              || !transfer<Domain>(rows, lhs, relation, Linear_Expression(2)))
            return false;
        }
        const Linear_Expression same = 2 * direction + 1;
        if (!transfer<Domain>(rows, same, relation, same, true)) return false;
        // Unsupported left forms have no new one/two-coordinate bound.
        if (!transfer<Domain>(rows, octagonal ? x + 2*y : x + y,
                              relation, x + y + z)
            || !transfer<Domain>(rows, x + y + z, relation, x + z))
          return false;
      }
    }
    // A literal independent of projection: old RHS is in [1,6], hence
    // 2*direction+1 in [1,6], while z and w retain their old relation.
    const auto rows = source(0, storage);
    Domain actual(rows);
    actual.generalized_affine_image(2 * direction + 1, EQUAL, x + y + z);
    Domain literal(4);
    literal.add_constraint(direction >= 0);
    literal.add_constraint(2 * direction <= 5);
    literal.add_constraint(z >= 2);
    literal.add_constraint(z <= 3);
    literal.add_constraint(w - z == 1);
    if (actual != literal) return false;
    // Exercise non-dyadic rounding without converting its binary expansion
    // back to a potentially narrow integral Coefficient for the oracle.
    Domain thirds(rows);
    thirds.generalized_affine_image(3 * direction + 1, EQUAL, x + y + z);
    Domain thirds_literal(4);
    thirds_literal.add_constraint(direction >= 0);
    thirds_literal.add_constraint(3 * direction <= 5);
    thirds_literal.add_constraint(z >= 2);
    thirds_literal.add_constraint(z <= 3);
    thirds_literal.add_constraint(w - z == 1);
    if (thirds != thirds_literal) return false;
  }
  return true;
}

/*!
  \brief Check rational bd.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001115
*/
bool rational_bd() { return images<BD_Shape<mpq_class>>(false); }
/*!
  \brief Check rational octagonal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001210
*/
bool rational_octagonal() { return images<Octagonal_Shape<mpq_class>>(true); }
#if PPL_SUPPORTED_DOUBLE
/*!
  \brief Check floating bd.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001115
*/
bool floating_bd() { return images<BD_Shape<double>>(false); }
/*!
  \brief Check floating octagonal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001210
*/
bool floating_octagonal() { return images<Octagonal_Shape<double>>(true); }
#endif
/*!
  \brief Check integral bd.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001115
*/
bool integral_bd() { return images<BD_Shape<int>>(false); }
/*!
  \brief Check integral octagonal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001210
*/
bool integral_octagonal() { return images<Octagonal_Shape<int>>(true); }

} // namespace

BEGIN_MAIN
  DO_TEST(rational_bd);
  DO_TEST(rational_octagonal);
#if PPL_SUPPORTED_DOUBLE
  DO_TEST(floating_bd);
  DO_TEST(floating_octagonal);
#endif
  DO_TEST(integral_bd);
  DO_TEST(integral_octagonal);
END_MAIN
