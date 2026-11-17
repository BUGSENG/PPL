/* Consuming system constructors and source lifetime contracts.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.
The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details. You should have received a copy of the GNU Affero General
Public License along with the PPL. If not, see <https://www.gnu.org/licenses/>.
*/
#include "ppl_test.hh"
#include <type_traits>
#include <utility>

namespace {
template <class Domain, class System>
constexpr bool constructor_contract =
  std::is_constructible_v<Domain, const System&>
  && std::is_constructible_v<Domain, System&&>
  && std::is_constructible_v<Domain, const System&&>
  && !std::is_convertible_v<System&&, Domain>
  && !std::is_constructible_v<Domain, System&, Recycle_Input>
  && !std::is_constructible_v<Domain, const System&, Recycle_Input>;

static_assert(constructor_contract<Grid, Constraint_System>);
static_assert(constructor_contract<Grid, Congruence_System>);
static_assert(constructor_contract<Grid, Grid_Generator_System>);
static_assert(constructor_contract<C_Polyhedron, Constraint_System>);
static_assert(constructor_contract<C_Polyhedron, Generator_System>);
static_assert(constructor_contract<C_Polyhedron, Congruence_System>);
static_assert(constructor_contract<NNC_Polyhedron, Constraint_System>);
static_assert(constructor_contract<NNC_Polyhedron, Generator_System>);
static_assert(constructor_contract<NNC_Polyhedron, Congruence_System>);
static_assert(constructor_contract<Rational_Box, Constraint_System>);
static_assert(constructor_contract<Rational_Box, Generator_System>);
static_assert(constructor_contract<Rational_Box, Congruence_System>);

/*!
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001045
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001247
  @verifies PPL-SPEC-001319
  @verifies PPL-SPEC-001320
  @verifies PPL-SPEC-001321
*/
template <class Domain, class System>
bool independent_construction(const System& original) {
  const Domain expected(original);
  const Domain actual = [&]() {
    System donor(original);
    Domain result(std::move(donor));
    // Consume, rebuild and then destroy the donor before using the result.
    donor.clear();
    donor = original;
    return result;
  }();
  const System const_source(original);
  const Domain const_rvalue(std::move(const_source));
  const Domain still_preserved(const_source);
  return actual.OK() && const_rvalue.OK() && still_preserved.OK()
    && actual.space_dimension() == original.space_dimension()
    && actual == expected && const_rvalue == expected
    && still_preserved == expected;
}

/*! @verifies PPL-SPEC-001245
    @verifies PPL-SPEC-001246
    @verifies PPL-SPEC-001247 */
bool consuming_grid_systems_and_const_rvalue_copies() {
  const Variable a(0), b(1);
  for (const Representation rep : {DENSE, SPARSE}) {
    Constraint_System cs(rep);cs.insert(a + b == 1);
    Congruence_System cgs(rep);cgs.insert((2*a %= 1) / 3);
    cgs.set_space_dimension(2);
    Grid_Generator_System ggs(2, rep);
    ggs.insert(grid_point(a, 2));ggs.insert(grid_line(b));
    if (!independent_construction<Grid>(cs)
        || !independent_construction<Grid>(cgs)
        || !independent_construction<Grid>(ggs)) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001319
    @verifies PPL-SPEC-001320
    @verifies PPL-SPEC-001321 */
bool consuming_polyhedron_systems_and_const_rvalue_copies() {
  const Variable a(0), b(1);
  for (const Representation rep : {DENSE, SPARSE}) {
    Constraint_System cs(rep);cs.insert(a >= 0);cs.insert(b == 1);
    Generator_System gs(rep);gs.insert(point(b));gs.insert(ray(a));
    Congruence_System cgs(rep);cgs.insert(a + b == 1);
    if (!independent_construction<C_Polyhedron>(cs)
        || !independent_construction<C_Polyhedron>(gs)
        || !independent_construction<C_Polyhedron>(cgs)
        || !independent_construction<NNC_Polyhedron>(cs)
        || !independent_construction<NNC_Polyhedron>(gs)
        || !independent_construction<NNC_Polyhedron>(cgs)) return false;
    cs.insert(a > 0);
    if (!independent_construction<NNC_Polyhedron>(cs)) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001044
    @verifies PPL-SPEC-001045
    @verifies PPL-SPEC-001046 */
bool nonconsuming_box_conversions_accept_rvalues() {
  const Variable a(0), b(1);
  for (const Representation rep : {DENSE, SPARSE}) {
    Constraint_System cs(rep);cs.insert(a >= 0);cs.insert(a <= 2);
    cs.insert(b == 1);
    Generator_System gs(rep);gs.insert(point(b));gs.insert(point(2*a+b));
    Congruence_System cgs(rep);cgs.insert(a == 1);cgs.insert(b == 2);
    if (!independent_construction<Rational_Box>(cs)
        || !independent_construction<Rational_Box>(gs)
        || !independent_construction<Rational_Box>(cgs)) return false;
  }
  return true;
}
} // namespace
BEGIN_MAIN
  DO_TEST(consuming_grid_systems_and_const_rvalue_copies);
  DO_TEST(consuming_polyhedron_systems_and_const_rvalue_copies);
  DO_TEST(nonconsuming_box_conversions_accept_rvalues);
END_MAIN
