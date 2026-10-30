/* Independent rational elimination for polyhedral affine contracts.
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include "polyhedronaffineoracle.hh"

namespace {

using namespace Polyhedron_Affine_Oracle;
unsigned long checks = 0;
const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL,
                                     LESS_THAN, GREATER_THAN};

template <class P>
bool
single(bool backward, bool generalized, bool nnc) {
  for (unsigned n : {1U, 2U}) {
    for (const Product& entry : models(n)) {
      if (!nnc && !closed(entry)) {
        continue;
      }
      for (unsigned target = 0; target < n; ++target) {
        for (const Linear& e : expressions(n)) {
          for (int d : {-2, 1, 3}) {
            for (Relation_Symbol rel : relations) {
              if ((!generalized && rel != EQUAL) ||
                  (!nnc && (rel == LESS_THAN || rel == GREATER_THAN))) {
                continue;
              }
              std::vector<bool> changed(n);
              changed[target] = true;
              auto relation = frame(n, changed);
              relation.push_back(variable_relation(n, target, e, d, rel));
              const P expected = project<P>(entry, relation, backward);
              for (unsigned history : {0U, 1U, 2U}) {
                P actual = value<P>(entry, history);
                const auto expr = expression(e);
                if (generalized) {
                  if (backward) {
                    actual.generalized_affine_preimage(Variable(target), rel,
                                                       expr, Coefficient(d));
                  } else {
                    actual.generalized_affine_image(Variable(target), rel,
                                                    expr, Coefficient(d));
                  }
                } else {
                  if (backward) {
                    actual.affine_preimage(Variable(target), expr,
                                           Coefficient(d));
                  } else {
                    actual.affine_image(Variable(target), expr,
                                        Coefficient(d));
                  }
                }
                ++checks;
                if (actual != expected || !actual.OK()) {
                  return false;
                }
              }
            }
          }
        }
      }
    }
  }
  return true;
}

template <class P>
bool
bounded(bool backward, bool nnc) {
  for (unsigned n : {1U, 2U}) {
    for (const Product& entry : models(n)) {
      if (!nnc && !closed(entry)) {
        continue;
      }
      for (unsigned target = 0; target < n; ++target) {
        for (const Linear& lower : compact_expressions(n)) {
          for (const Linear& upper : compact_expressions(n)) {
            for (int d : {-2, 1, 3}) {
              std::vector<bool> changed(n);
              changed[target] = true;
              auto relation = frame(n, changed);
              relation.push_back(
                variable_relation(n, target, lower, d, GREATER_OR_EQUAL));
              relation.push_back(
                variable_relation(n, target, upper, d, LESS_OR_EQUAL));
              const P expected = project<P>(entry, relation, backward);
              for (unsigned history : {0U, 1U, 2U}) {
                P actual = value<P>(entry, history);
                if (backward) {
                  actual.bounded_affine_preimage(
                    Variable(target), expression(lower), expression(upper),
                    Coefficient(d));
                } else {
                  actual.bounded_affine_image(
                    Variable(target), expression(lower), expression(upper),
                    Coefficient(d));
                }
                ++checks;
                if (actual != expected || !actual.OK()) {
                  return false;
                }
              }
            }
          }
        }
      }
    }
  }
  return true;
}

template <class P>
bool
multiple(bool backward, bool nnc) {
  for (unsigned n : {1U, 2U}) {
    for (const Product& entry : models(n)) {
      if (!nnc && !closed(entry)) {
        continue;
      }
      for (const Linear& lhs : compact_expressions(n)) {
        for (const Linear& rhs : compact_expressions(n)) {
          for (Relation_Symbol rel : relations) {
            if (!nnc && (rel == LESS_THAN || rel == GREATER_THAN)) {
              continue;
            }
            std::vector<bool> changed(n);
            std::vector<int> a(2 * n);
            for (unsigned j = 0; j < n; ++j) {
              changed[j] = lhs.a[j] != 0;
              a[j] = -rhs.a[j];
              a[n + j] = lhs.a[j];
            }
            auto relation = frame(n, changed);
            relation.push_back(compare(a, lhs.b - rhs.b, rel));
            const P expected = project<P>(entry, relation, backward);
            for (unsigned history : {0U, 1U, 2U}) {
              P actual = value<P>(entry, history);
              if (backward) {
                actual.generalized_affine_preimage(expression(lhs), rel,
                                                   expression(rhs));
              } else {
                actual.generalized_affine_image(expression(lhs), rel,
                                                expression(rhs));
              }
              ++checks;
              if (actual != expected || !actual.OK()) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! Exact old/new projection checks singular and invertible rational maps.
 * @verifies PPL-SPEC-001346
 */
bool
affine_images() {
  return single<C_Polyhedron>(false, false, false) &&
         single<NNC_Polyhedron>(false, false, true);
}

/*! Exact old/new projection checks rational inverse images.
 * @verifies PPL-SPEC-001347
 */
bool
affine_preimages() {
  return single<C_Polyhedron>(true, false, false) &&
         single<NNC_Polyhedron>(true, false, true);
}

/*! Every admitted variable-update comparison retains its exact relation.
 * @verifies PPL-SPEC-001348
 */
bool
relational_images() {
  return single<C_Polyhedron>(false, true, false) &&
         single<NNC_Polyhedron>(false, true, true);
}

/*! Every admitted inverse relation preserves strictness and denominator sign.
 * @verifies PPL-SPEC-001349
 */
bool
relational_preimages() {
  return single<C_Polyhedron>(true, true, false) &&
         single<NNC_Polyhedron>(true, true, true);
}

/*! Simultaneous left-hand supports use joint existential projection.
 * @verifies PPL-SPEC-001350
 */
bool
expression_images() {
  return multiple<C_Polyhedron>(false, false) &&
         multiple<NNC_Polyhedron>(false, true);
}

/*! Shared supports and constant left sides obey the old/new inverse relation.
 * @verifies PPL-SPEC-001351
 */
bool
expression_preimages() {
  return multiple<C_Polyhedron>(true, false) &&
         multiple<NNC_Polyhedron>(true, true);
}

/*! Both bounds refer to the old state, with signed rational division.
 * @verifies PPL-SPEC-001352
 */
bool
bounded_images() {
  return bounded<C_Polyhedron>(false, false) &&
         bounded<NNC_Polyhedron>(false, true);
}

/*! Existential bounded predecessors agree with exact rational elimination.
 * @verifies PPL-SPEC-001353
 */
bool
bounded_preimages() {
  return bounded<C_Polyhedron>(true, false) &&
         bounded<NNC_Polyhedron>(true, true);
}
} // namespace

BEGIN_MAIN
DO_TEST(affine_images);
DO_TEST(affine_preimages);
DO_TEST(relational_images);
DO_TEST(relational_preimages);
DO_TEST(expression_images);
DO_TEST(expression_preimages);
DO_TEST(bounded_images);
DO_TEST(bounded_preimages);
nout << checks << " independent rational projection checks\n";
END_MAIN
