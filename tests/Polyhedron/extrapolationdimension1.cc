/* Test dimensions of row-empty extrapolation limit systems.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"

namespace {

/* @verifies PPL-SPEC-001367
   @verifies PPL-SPEC-001369 */
typedef void (Polyhedron::*Extrapolation)(const Polyhedron&,
                                          const Constraint_System&,
                                          unsigned*);

/* @verifies PPL-SPEC-001367
   @verifies PPL-SPEC-001369 */
template <typename Domain>
bool
check_empty_limit_dimension(Extrapolation operation, const char* name) {
  unsigned missing = 0;
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      Domain current(dim, kind);
      const Domain old(dim, EMPTY);
      Constraint_System limits;
      limits.set_space_dimension(dim + 1);
      unsigned tokens = 5;
      bool caught = false;
      try {
        (current.*operation)(old, limits, &tokens);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught) {
        ++missing;
        nout << name << " dim=" << dim << " kind=" << kind
             << " limits_dim=" << limits.space_dimension()
             << " missing_exception=1" << std::endl;
      }
      // The original empty fallback does not alter these literal sets.
      if (current != Domain(dim, kind) || tokens != 5 ||
          old != Domain(dim, EMPTY)) {
        return false;
      }
    }
  }
  nout << name << " missing=" << missing << "/6" << std::endl;
  return missing == 0;
}

/* @verifies PPL-SPEC-001367
   @verifies PPL-SPEC-001369 */
template <typename Domain>
bool
limited_h79_empty_limit_dimension_contract() {
  return check_empty_limit_dimension<Domain>(
    &Polyhedron::limited_H79_extrapolation_assign, "limited_H79");
}

/* @verifies PPL-SPEC-001367
   @verifies PPL-SPEC-001369 */
template <typename Domain>
bool
limited_bhrz03_empty_limit_dimension_contract() {
  return check_empty_limit_dimension<Domain>(
    &Polyhedron::limited_BHRZ03_extrapolation_assign, "limited_BHRZ03");
}

/* @verifies PPL-SPEC-001367
   @verifies PPL-SPEC-001369 */
template <typename Domain>
bool
bounded_h79_empty_limit_dimension_contract() {
  return check_empty_limit_dimension<Domain>(
    &Polyhedron::bounded_H79_extrapolation_assign, "bounded_H79");
}

/* @verifies PPL-SPEC-001367
   @verifies PPL-SPEC-001369 */
template <typename Domain>
bool
bounded_bhrz03_empty_limit_dimension_contract() {
  return check_empty_limit_dimension<Domain>(
    &Polyhedron::bounded_BHRZ03_extrapolation_assign, "bounded_BHRZ03");
}
} // namespace

BEGIN_MAIN
DO_TEST(limited_h79_empty_limit_dimension_contract<C_Polyhedron>);
DO_TEST(limited_h79_empty_limit_dimension_contract<NNC_Polyhedron>);
DO_TEST(limited_bhrz03_empty_limit_dimension_contract<C_Polyhedron>);
DO_TEST(limited_bhrz03_empty_limit_dimension_contract<NNC_Polyhedron>);
DO_TEST(bounded_h79_empty_limit_dimension_contract<C_Polyhedron>);
DO_TEST(bounded_h79_empty_limit_dimension_contract<NNC_Polyhedron>);
DO_TEST(bounded_bhrz03_empty_limit_dimension_contract<C_Polyhedron>);
DO_TEST(bounded_bhrz03_empty_limit_dimension_contract<NNC_Polyhedron>);
END_MAIN
