/* Grid affine admission independent of cached emptiness.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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
#include <sstream>

namespace {

/* @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001293
   @verifies PPL-SPEC-001294 */
const Variable x(0);
/* @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001293
   @verifies PPL-SPEC-001294 */
const Variable y(1);

/*!
  @verifies PPL-SPEC-001289
  @verifies PPL-SPEC-001290
  @verifies PPL-SPEC-001291
  @verifies PPL-SPEC-001292
*/
Grid
initial(unsigned history) {
  if (history == 0) {
    return Grid(2, EMPTY);
  }
  Grid result(2);
  result.add_congruence((x %= 0) / 2);
  if (history == 1) {
    result.add_congruence((x %= 1) / 2);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001289
  @verifies PPL-SPEC-001290
  @verifies PPL-SPEC-001291
  @verifies PPL-SPEC-001292
*/
std::string
record(const Grid& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001289
  @verifies PPL-SPEC-001290
  @verifies PPL-SPEC-001291
  @verifies PPL-SPEC-001292
*/
void
apply(Grid& value, unsigned operation, Relation_Symbol relation,
      const Coefficient& modulus) {
  switch (operation) {
  case 0:
    value.generalized_affine_image(x, relation, x + 1, 1, modulus);
    break;
  case 1:
    value.generalized_affine_preimage(x, relation, x + 1, 1, modulus);
    break;
  case 2:
    value.generalized_affine_image(x + y, relation, x + 1, modulus);
    break;
  case 3:
    value.generalized_affine_preimage(x + y, relation, x + 1, modulus);
    break;
  }
}

/*! @verifies PPL-SPEC-001289
    @verifies PPL-SPEC-001290
    @verifies PPL-SPEC-001291
    @verifies PPL-SPEC-001292 */
bool
ordered_nonzero_moduli_are_rejected_before_empty_shortcuts() {
  for (unsigned operation = 0; operation != 4; ++operation) {
    for (unsigned history = 0; history != 3; ++history) {
      for (const auto relation : {LESS_THAN, LESS_OR_EQUAL,
                                  GREATER_OR_EQUAL, GREATER_THAN}) {
        for (const int modulus : {-2, -1, 1, 2}) {
          Grid actual = initial(history);
          const std::string before = record(actual);
          bool rejected = false;
          try {
            apply(actual, operation, relation, Coefficient(modulus));
          }
          catch (const std::invalid_argument&) {
            rejected = true;
          }
          if (!rejected || record(actual) != before) {
            std::cerr << "operation=" << operation << " history=" << history
                      << " relation=" << relation << " modulus=" << modulus
                      << " rejected=" << rejected << '\n';
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001289
    @verifies PPL-SPEC-001290
    @verifies PPL-SPEC-001291
    @verifies PPL-SPEC-001292 */
bool
disequality_is_rejected_for_every_empty_history() {
  for (unsigned operation = 0; operation != 4; ++operation) {
    for (unsigned history = 0; history != 3; ++history) {
      for (const int modulus : {-1, 0, 1}) {
        Grid actual = initial(history);
        const std::string before = record(actual);
        bool rejected = false;
        try {
          apply(actual, operation, NOT_EQUAL, Coefficient(modulus));
        }
        catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (!rejected || record(actual) != before) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001289
    @verifies PPL-SPEC-001290
    @verifies PPL-SPEC-001291
    @verifies PPL-SPEC-001292 */
bool
admitted_ordered_relations_retain_the_coordinate_frame() {
  for (unsigned operation = 0; operation != 4; ++operation) {
    for (const auto relation : {LESS_THAN, LESS_OR_EQUAL,
                                GREATER_OR_EQUAL, GREATER_THAN}) {
      Grid actual(2), expected(2);
      actual.add_constraint(x == 0);
      actual.add_constraint(y == 2);
      if (operation < 2) {
        expected.add_constraint(y == 2);
      }
      apply(actual, operation, relation, Coefficient_zero());
      if (!actual.OK() || actual != expected) {
        return false;
      }
      for (unsigned history : {0U, 1U}) {
        Grid empty = initial(history);
        apply(empty, operation, relation, Coefficient_zero());
        if (!empty.is_empty() || empty.space_dimension() != 2) {
          return false;
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(ordered_nonzero_moduli_are_rejected_before_empty_shortcuts);
DO_TEST(disequality_is_rejected_for_every_empty_history);
DO_TEST(admitted_ordered_relations_retain_the_coordinate_frame);
END_MAIN
