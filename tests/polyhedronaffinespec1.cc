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
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include "polyhedronaffineoracle.hh"

namespace {

using namespace Polyhedron_Affine_Oracle;
/*!
  @verifies PPL-SPEC-001346
  @verifies PPL-SPEC-001347
  @verifies PPL-SPEC-001348
  @verifies PPL-SPEC-001349
  @verifies PPL-SPEC-001350
  @verifies PPL-SPEC-001351
  @verifies PPL-SPEC-001352
  @verifies PPL-SPEC-001353
*/
unsigned long checks = 0;
/*!
  @verifies PPL-SPEC-001346
  @verifies PPL-SPEC-001347
  @verifies PPL-SPEC-001348
  @verifies PPL-SPEC-001349
  @verifies PPL-SPEC-001350
  @verifies PPL-SPEC-001351
*/
const Relation_Symbol relations[] = {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL,
                                     LESS_THAN, GREATER_THAN};

/*!
  @verifies PPL-SPEC-001346
  @verifies PPL-SPEC-001347
  @verifies PPL-SPEC-001348
  @verifies PPL-SPEC-001349
  @verifies PPL-SPEC-001350
  @verifies PPL-SPEC-001351
  @verifies PPL-SPEC-001352
  @verifies PPL-SPEC-001353
*/
std::vector<Product>
affine_models(unsigned n) {
  // Small full-dimensional inputs leave room for affine and NNC epsilon
  // intermediates in checked-int8. The additional fractional point retains
  // rational source coordinates and exercises lower-dimensional inputs.
  std::vector<Product> result{{std::vector<Axis>(n), false},
                              {std::vector<Axis>(n), true}};
  Product box{std::vector<Axis>(n, Box_Refinement_Oracle::bounded(-1, 1)),
               false};
  result.push_back(box);
  Product open = box;
  for (unsigned i = 0; i < n; ++i) {
    open.axes[i] = Box_Refinement_Oracle::bounded(-1, 0, i % 2 == 0,
                                                i % 2 != 0);
  }
  result.push_back(open);
  Product rays = box;
  for (unsigned i = 0; i < n; ++i) {
    rays.axes[i] = ray(i % 2 == 0 ? 0 : 1, i % 2 == 0, i % 2 == 0);
  }
  result.push_back(rays);
  if (n) {
    Product lazy = box;
    lazy.axes[n - 1] = Box_Refinement_Oracle::bounded(1, 0);
    result.push_back(lazy);
  }
  result.push_back({std::vector<Axis>(n, Box_Refinement_Oracle::bounded(
                                         q(1, 2), q(1, 2))), false});
  return result;
}

/*!
  \brief Check oracle controls.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001346
  @verifies PPL-SPEC-001347
  @verifies PPL-SPEC-001348
  @verifies PPL-SPEC-001349
  @verifies PPL-SPEC-001350
  @verifies PPL-SPEC-001351
  @verifies PPL-SPEC-001352
  @verifies PPL-SPEC-001353
*/
bool
oracle_controls() {
  const Variable x(0), y(1);
  const Product entry{{Box_Refinement_Oracle::bounded(0, 1),
                        Box_Refinement_Oracle::bounded(0, 2)}, false};
  auto relation = frame(2, {true, false});
  relation.push_back(variable_relation(2, 0, {{1, 1}, 0, 0}, 1, EQUAL));
  const auto image = project_halfspaces(entry, relation, false);
  const auto preimage = project_halfspaces(entry, relation, true);
  // x'=x+y, y'=y sends the rectangle to 0<=x'-y'<=1, 0<=y'<=2.
  // Its preimage instead satisfies 0<=x+y<=1, 0<=y<=2.
  C_Polyhedron forward(2);
  forward.add_constraint(x - y >= 0);
  forward.add_constraint(x - y <= 1);
  forward.add_constraint(y >= 0);
  forward.add_constraint(y <= 2);
  C_Polyhedron narrowed(forward);
  narrowed.add_constraint(2*x - 2*y <= 1);
  C_Polyhedron backward(2);
  backward.add_constraint(x + y >= 0);
  backward.add_constraint(x + y <= 1);
  backward.add_constraint(y >= 0);
  backward.add_constraint(y <= 2);
  C_Polyhedron rectangle(2);
  rectangle.add_constraint(x >= 0);
  rectangle.add_constraint(x <= 3);
  rectangle.add_constraint(y >= 0);
  rectangle.add_constraint(y <= 2);
  const std::vector<Halfspace> strict = {{{-1}, 0, true}};
  NNC_Polyhedron open(1);
  open.add_constraint(x > 0);
  NNC_Polyhedron closed(1);
  closed.add_constraint(x >= 0);
  const std::vector<Halfspace> empty = {{{0}, -1, false}};
  return matches(forward, 2, image) && matches(backward, 2, preimage)
    && !matches(rectangle, 2, image) && !matches(narrowed, 2, image)
    && !matches(forward, 2, preimage)
    && !matches(C_Polyhedron(1), 2, image)
    && matches(open, 1, strict) && !matches(closed, 1, strict)
    && matches(NNC_Polyhedron(1, EMPTY), 1, empty)
    && !matches(NNC_Polyhedron(1), 1, empty)
    && matches(C_Polyhedron(0), 0, {})
    && !matches(C_Polyhedron(0, EMPTY), 0, {});
}

/*!
  @verifies PPL-SPEC-001346
  @verifies PPL-SPEC-001347
  @verifies PPL-SPEC-001348
  @verifies PPL-SPEC-001349
*/
template <class P>
bool
single(bool backward, bool generalized, bool nnc) {
  for (unsigned n : {1U, 2U}) {
    for (const Product& entry : affine_models(n)) {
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
              const auto expected = project_halfspaces(entry, relation,
                                                       backward);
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
                if (!matches(actual, n, expected) || !actual.OK()) {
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

/*!
  @verifies PPL-SPEC-001352
  @verifies PPL-SPEC-001353
*/
template <class P>
bool
bounded(bool backward, bool nnc) {
  for (unsigned n : {1U, 2U}) {
    for (const Product& entry : affine_models(n)) {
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
              const auto expected = project_halfspaces(entry, relation,
                                                       backward);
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
                if (!matches(actual, n, expected) || !actual.OK()) {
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

/*!
  @verifies PPL-SPEC-001350
  @verifies PPL-SPEC-001351
*/
template <class P>
bool
multiple(bool backward, bool nnc) {
  for (unsigned n : {1U, 2U}) {
    for (const Product& entry : affine_models(n)) {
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
            const auto expected = project_halfspaces(entry, relation, backward);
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
              if (!matches(actual, n, expected) || !actual.OK()) {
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
DO_TEST(oracle_controls);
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
