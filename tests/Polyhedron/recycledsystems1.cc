/* Test recycled polyhedron construction from owned input systems.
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
#include <utility>
#include <initializer_list>
#include <sstream>
#include <string>
#include <type_traits>

namespace {

/*!
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001375
*/
enum Generator_Family {
  RATIONAL_SEGMENT,
  CLOSED_TRIANGLE,
  CLOSED_RAY,
  AFFINE_LINE,
  OPEN_SEGMENT,
  HALF_OPEN_SEGMENT,
  OPEN_RAY
};

/*!
 * @verifies PPL-SPEC-001338
 * @verifies PPL-SPEC-001375
 */
template <typename Domain>
bool
recycle_generators(Generator_Family family) {
  const Variable A(0), B(1), C(2);
  Domain expected(3);
  // Keep the fractional offsets and non-axis-aligned directions small enough
  // for the double-description comparison in the checked-int8 profile.
  if (family == CLOSED_TRIANGLE) {
    expected.add_constraint(A >= 0);
    expected.add_constraint(B >= 0);
    expected.add_constraint(A + B <= 2);
    expected.add_constraint(C == 3);
  } else if (family == RATIONAL_SEGMENT) {
    expected.add_constraint(2 * A >= 1);
    expected.add_constraint(2 * A <= 7);
    expected.add_constraint(3 * B == -1);
    expected.add_constraint(3 * C == 1);
  } else if (family == CLOSED_RAY || family == AFFINE_LINE) {
    // (A,B,C)=(1/2,-1/3,1/3)+lambda*(2,1,0).
    expected.add_constraint(6 * A - 12 * B == 7);
    expected.add_constraint(3 * C == 1);
    if (family == CLOSED_RAY) {
      expected.add_constraint(3 * B >= -1);
    }
  } else {
    expected.add_constraint(B == 1);
    expected.add_constraint(C == 3);
    if (family == HALF_OPEN_SEGMENT) {
      expected.add_constraint(A >= 0);
    } else {
      expected.add_constraint(A > 0);
    }
    if (family != OPEN_RAY) {
      expected.add_constraint(A < 2);
    }
  }
  for (Representation representation : {DENSE, SPARSE}) {
    const Domain actual = [&]() {
      Generator_System input(representation);
      if (family == CLOSED_TRIANGLE) {
        input.insert(point(3 * C));
        input.insert(point(2 * A + 3 * C));
        input.insert(point(2 * B + 3 * C));
      } else if (family == RATIONAL_SEGMENT) {
        input.insert(point(3 * A - 2 * B + 2 * C, 6));
        input.insert(point(21 * A - 2 * B + 2 * C, 6));
      } else if (family == CLOSED_RAY || family == AFFINE_LINE) {
        input.insert(point(3 * A - 2 * B + 2 * C, 6));
        if (family == CLOSED_RAY) {
          input.insert(ray(2 * A + B));
        } else {
          input.insert(line(2 * A + B));
        }
      } else if (family == OPEN_SEGMENT) {
        input.insert(closure_point(B + 3 * C));
        input.insert(closure_point(2 * A + B + 3 * C));
        input.insert(point(A + B + 3 * C));
      } else if (family == HALF_OPEN_SEGMENT) {
        input.insert(point(B + 3 * C));
        input.insert(closure_point(2 * A + B + 3 * C));
      } else {
        input.insert(closure_point(B + 3 * C));
        input.insert(point(A + B + 3 * C));
        input.insert(ray(A));
      }
      Domain constructed(std::move(input));
      // Recycle_Input permits transfer of the donor's storage.  Rebuild
      // and destroy the donor before observing the resulting polyhedron;
      // its coefficients must be independently owned throughout.
      input.clear();
      input.insert(point(17 * A - 19 * B + 23 * C));
      return constructed;
    }();
    if (actual.space_dimension() != 3 || actual != expected || !actual.OK()) {
      print_constraints(actual, "*** recycled generator result ***");
      print_constraints(expected, "*** literal generator hull ***");
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001375
 */
template <typename Domain>
bool
recycle_zero_dimensional_constraints() {
  for (Representation representation : {DENSE, SPARSE}) {
    for (bool inconsistent : {false, true}) {
      const Domain actual = [&]() {
        Constraint_System input(representation);
        input.insert(Linear_Expression(0) >= 0);
        if (inconsistent) {
          input.insert(Linear_Expression(0) == 1);
        }
        Domain constructed(std::move(input));
        input.clear();
        input.insert(Variable(0) == 17);
        return constructed;
      }();
      const Domain expected(0, inconsistent ? EMPTY : UNIVERSE);
      if (actual.space_dimension() != 0 || actual != expected ||
          !actual.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001375
 */
template <typename Domain>
bool
recycle_zero_dimensional_generators() {
  for (Representation representation : {DENSE, SPARSE}) {
    const Domain actual = [&]() {
      Generator_System input(representation);
      input.insert(point());
      Domain constructed(std::move(input));
      input.clear();
      input.insert(point(17 * Variable(0)));
      return constructed;
    }();
    const Domain expected(0, UNIVERSE);
    if (actual.space_dimension() != 0 || actual != expected || !actual.OK()) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001375
 */
template <typename Domain>
bool
recycle_dimensioned_empty_generators() {
  for (Representation representation : {DENSE, SPARSE}) {
    const Domain actual = [&]() {
      Generator_System input(representation);
      input.set_space_dimension(3);
      Domain constructed(std::move(input));
      input.clear();
      input.insert(point(17 * Variable(0)));
      return constructed;
    }();
    const Domain expected(3, EMPTY);
    if (actual.space_dimension() != 3 || actual != expected || !actual.OK()) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001338
   @verifies PPL-SPEC-001340 */
struct Dump_Row_State {
  std::string topology;
  std::string sortedness;
  dimension_type rows;
  dimension_type dimensions;
  dimension_type first_pending;
};

/*!
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
  @verifies PPL-SPEC-001375
*/
bool
read_dump_row_state(const std::string& dump, Dump_Row_State& state) {
  std::istringstream input(dump);
  std::string topology_key, times, representation, pending_key;
  return bool(input >> topology_key >> state.topology >> state.rows >>
              times >> state.dimensions >> representation >>
              state.sortedness >> pending_key >> state.first_pending) &&
         topology_key == "topology" && times == "x" &&
         pending_key == "index_first_pending";
}

/*!
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
  @verifies PPL-SPEC-001375
*/
template <typename System>
bool
retains_public_dump_pending_rows(const std::string& before,
                                 const System& loaded) {
  std::ostringstream after;
  loaded.ascii_dump(after);
  Dump_Row_State source{}, restored{};
  return read_dump_row_state(before, source) &&
         read_dump_row_state(after.str(), restored) &&
         source.first_pending < source.rows &&
         source.topology == restored.topology &&
         source.sortedness == restored.sortedness &&
         source.rows == restored.rows &&
         source.dimensions == restored.dimensions &&
         source.first_pending == restored.first_pending;
}

// A current public system can carry pending rows in its machine dump.
// Roundtrip that exact dump into an owned system: ordinary copies instead
// integrate pending rows, so they would not exercise this constructor route.
/*!
 * @verifies PPL-SPEC-001338
 * @verifies PPL-SPEC-001375
 */
template <typename Domain>
bool
recycle_dumped_pending_constraints() {
  const Variable A(0), B(1);
  Domain expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 3);
  expected.add_constraint(A - B == 1);
  for (Representation representation : {DENSE, SPARSE}) {
    Domain actual(2, EMPTY);
    {
      Domain donor(2);
      donor.add_constraint(A >= 0);
      donor.add_constraint(A <= 3);
      donor.add_constraint(B >= -2);
      donor.add_constraint(B <= 2);
      (void)donor.minimized_generators();
      donor.add_constraint(A - B == 1);
      std::stringstream dump;
      donor.constraints().ascii_dump(dump);
      Constraint_System input;
      if (!input.ascii_load(dump)) {
        return false;
      }
      input.set_representation(representation);
      if (!retains_public_dump_pending_rows(dump.str(), input)) {
        return false;
      }
      Domain constructed(std::move(input));
      input.clear();
      input.insert(A == 17);
      donor = Domain(0, EMPTY);
      if (!constructed.OK()) {
        return false;
      }
      actual = constructed;
    }
    if (actual.space_dimension() != 2 || actual != expected || !actual.OK()) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001338
 * @verifies PPL-SPEC-001340
 * @verifies PPL-SPEC-001375
 */
template <typename Domain>
bool
recycle_dumped_pending_generators() {
  const Variable A(0), B(1);
  Domain expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(B == 0);
  if constexpr (std::is_same<Domain, C_Polyhedron>::value) {
    expected.add_constraint(A <= 3);
  } else {
    expected.add_constraint(A < 3);
  }
  for (Representation representation : {DENSE, SPARSE}) {
    Domain actual(2, EMPTY);
    {
      Domain donor(2);
      donor.add_constraint(A >= 0);
      donor.add_constraint(A <= 1);
      donor.add_constraint(B == 0);
      (void)donor.minimized_constraints();
      if constexpr (std::is_same<Domain, C_Polyhedron>::value) {
        donor.add_generator(point(3 * A));
      } else {
        donor.add_generator(closure_point(3 * A));
      }
      std::stringstream dump;
      donor.generators().ascii_dump(dump);
      Generator_System input;
      if (!input.ascii_load(dump)) {
        return false;
      }
      input.set_representation(representation);
      if (!retains_public_dump_pending_rows(dump.str(), input)) {
        return false;
      }
      Domain constructed(std::move(input));
      input.clear();
      input.insert(point(17 * A - 19 * B));
      donor = Domain(0, EMPTY);
      if (!constructed.OK()) {
        return false;
      }
      actual = constructed;
    }
    if (actual.space_dimension() != 2 || actual != expected || !actual.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check recycled dumped pending constraints keep the literal
  intersection.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_dumped_pending_constraints_keep_the_literal_intersection() {
  return recycle_dumped_pending_constraints<C_Polyhedron>() &&
         recycle_dumped_pending_constraints<NNC_Polyhedron>();
}

/*!
  \brief Check recycled dumped pending generators keep open and closed
  endpoints.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_dumped_pending_generators_keep_open_and_closed_endpoints() {
  return recycle_dumped_pending_generators<C_Polyhedron>() &&
         recycle_dumped_pending_generators<NNC_Polyhedron>();
}

/*!
  \brief Check recycled closed rational segment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_closed_rational_segment() {
  return recycle_generators<C_Polyhedron>(RATIONAL_SEGMENT);
}

/*!
  \brief Check recycled closed triangle.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_closed_triangle() {
  return recycle_generators<C_Polyhedron>(CLOSED_TRIANGLE);
}

/*!
  \brief Check recycled closed ray.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_closed_ray() {
  return recycle_generators<C_Polyhedron>(CLOSED_RAY);
}

/*!
  \brief Check recycled closed affine line.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_closed_affine_line() {
  return recycle_generators<C_Polyhedron>(AFFINE_LINE);
}

/*!
  \brief Check recycled nnc closed rational segment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_nnc_closed_rational_segment() {
  return recycle_generators<NNC_Polyhedron>(RATIONAL_SEGMENT);
}

/*!
  \brief Check recycled nnc open segment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_nnc_open_segment() {
  return recycle_generators<NNC_Polyhedron>(OPEN_SEGMENT);
}

/*!
  \brief Check recycled nnc half open segment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_nnc_half_open_segment() {
  return recycle_generators<NNC_Polyhedron>(HALF_OPEN_SEGMENT);
}

/*!
  \brief Check recycled nnc open ray.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_nnc_open_ray() {
  return recycle_generators<NNC_Polyhedron>(OPEN_RAY);
}

/*!
  \brief Check recycled closed zero dimensional constraints.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_closed_zero_dimensional_constraints() {
  return recycle_zero_dimensional_constraints<C_Polyhedron>();
}

/*!
  \brief Check recycled nnc zero dimensional constraints.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_nnc_zero_dimensional_constraints() {
  return recycle_zero_dimensional_constraints<NNC_Polyhedron>();
}

/*!
  \brief Check recycled closed zero dimensional generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_closed_zero_dimensional_generators() {
  return recycle_zero_dimensional_generators<C_Polyhedron>();
}

/*!
  \brief Check recycled nnc zero dimensional generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_nnc_zero_dimensional_generators() {
  return recycle_zero_dimensional_generators<NNC_Polyhedron>();
}

/*!
  \brief Check recycled closed dimensioned empty generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_closed_dimensioned_empty_generators() {
  return recycle_dimensioned_empty_generators<C_Polyhedron>();
}

/*!
  \brief Check recycled nnc dimensioned empty generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
bool
recycled_nnc_dimensioned_empty_generators() {
  return recycle_dimensioned_empty_generators<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
DO_TEST(recycled_closed_rational_segment);
DO_TEST(recycled_closed_triangle);
DO_TEST(recycled_closed_ray);
DO_TEST(recycled_closed_affine_line);
DO_TEST(recycled_nnc_closed_rational_segment);
DO_TEST(recycled_nnc_open_segment);
DO_TEST(recycled_nnc_half_open_segment);
DO_TEST(recycled_nnc_open_ray);
DO_TEST(recycled_closed_zero_dimensional_constraints);
DO_TEST(recycled_nnc_zero_dimensional_constraints);
DO_TEST(recycled_closed_zero_dimensional_generators);
DO_TEST(recycled_nnc_zero_dimensional_generators);
DO_TEST(recycled_closed_dimensioned_empty_generators);
DO_TEST(recycled_nnc_dimensioned_empty_generators);
DO_TEST(recycled_dumped_pending_constraints_keep_the_literal_intersection);
DO_TEST(recycled_dumped_pending_generators_keep_open_and_closed_endpoints);
END_MAIN
