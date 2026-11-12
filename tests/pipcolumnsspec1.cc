/* Descriptor identity and revised PIP tableau tests.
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
#include "throw_on_allocation.hh"
#ifndef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
#include "../src/PIP_Tree.cc"
#endif
#include <numeric>

namespace {

/*! @verifies PPL-SPEC-001646 */
bool
coherent_columns() {
  using Row = PIP_Tree_Node::Row;
  unsigned state = 918273;
  std::size_t cases = 0;
  unsigned width = 64;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  width = PPL_COEFFICIENT_BITS;
#endif
  Coefficient large(1);
  for (unsigned i = 0; i < width - 3; ++i) large *= 2;
  for (dimension_type count = 1; count <= 3; ++count) {
    for (unsigned trial = 0; trial < 48; ++trial) {
      Matrix<Row> table(count, 3);
      for (dimension_type i = 0; i < count; ++i) {
        for (dimension_type j = 1; j <= 2; ++j) {
          state = state * 1664525U + 1013904223U;
          table[i][j] = int((state >> 16) % 5) - 2;
        }
      }
      std::vector<dimension_type> order(count + 2);
      std::iota(order.begin(), order.end(), 0);
      do {
        std::vector<dimension_type> mapping;
        std::vector<bool> basis;
        for (auto item : order) {
          basis.push_back(item < 2);
          mapping.push_back(item < 2 ? item + 1 : item - 2);
        }
        auto entry = [&](std::size_t i, dimension_type j) -> Coefficient {
          return basis[i] ? Coefficient(mapping[i] == j ? 1 : 0)
                          : table[mapping[i]].get(j);
        };
        bool positive = true;
        for (dimension_type j = 1; j <= 2; ++j) {
          for (std::size_t i = 0; i < mapping.size(); ++i) {
            if (entry(i, j) != 0) {
              positive = positive && entry(i, j) > 0;
              break;
            }
          }
        }
        if (!positive) {
          continue;
        }
        for (dimension_type a = 0; a < count; ++a) {
          for (dimension_type b = 0; b < count; ++b) {
            if (table[a].get(1) <= 0 || table[b].get(2) <= 0) {
              continue;
            }
            for (int ca = -2; ca <= 2; ++ca) {
              for (int cb = -2; cb <= 2; ++cb) {
                for (const Coefficient& scale : {Coefficient(1), large}) {
                  const Coefficient x(Coefficient(ca)*scale);
                  const Coefficient y(Coefficient(cb)*scale);
                  mpq_class cost_x, cost_y;
                  assign_r(cost_x, x, ROUND_NOT_NEEDED);
                  assign_r(cost_y, y, ROUND_NOT_NEEDED);
                  bool expected = false;
                  for (std::size_t i = 0; i < mapping.size(); ++i) {
                    mpq_class left, right, denom;
                    assign_r(left, entry(i, 1), ROUND_NOT_NEEDED);
                    left *= -cost_x;
                    assign_r(denom, table[a].get(1), ROUND_NOT_NEEDED);
                    left /= denom;
                    assign_r(right, entry(i, 2), ROUND_NOT_NEEDED);
                    right *= -cost_y;
                    assign_r(denom, table[b].get(2), ROUND_NOT_NEEDED);
                    right /= denom;
                    if (left != right) {
                      expected = left < right;
                      break;
                    }
                  }
                  if (column_lower(table, mapping, basis, table[a], 1, table[b],
                                   2, x, y) != expected) {
                    std::cout << "failed valid comparison trial " << trial
                              << " rows " << count << " costs " << ca << ' '
                              << cb << '\n';
                    return false;
                  }
                  // Identical positive columns reduce to the reverse cost
                  // order.
                  if (column_lower(table, mapping, basis, table[a], 1, table[a],
                                   1, x, y) != (ca > cb)) {
                    return false;
                  }
                  ++cases;
                }
              }
            }
          }
        }
      } while (std::next_permutation(order.begin(), order.end()));
    }
  }
  std::cout << cases << " coherent full-vector oracle comparisons passed\n";
  return cases > 10000;
}

/*! @verifies PPL-SPEC-001499 */
bool
cloning_releases_partial_children_on_allocation_failure() {
  const Variable x(0), p(1);
  for (auto storage : {DENSE, SPARSE}) {
    Constraint_System rows(storage);
    rows.insert(x + p >= 3);
    PIP_Problem owner(2, rows.begin(), rows.end(), Variables_Set(p));
    if (owner.solve() != OPTIMIZED_PIP_PROBLEM) {
      return false;
    }
    const PIP_Tree_Node* root = owner.solution();
    const auto* decision = root->as_decision();
    if (!decision || !decision->child_node(false) || !decision->child_node(true)) {
      return false;
    }
    std::ostringstream original;
    root->print(original);
    long sites;
    constexpr long allocation_limit = 4096;
    {
      Test_Allocation::countdown = allocation_limit;
      std::unique_ptr<PIP_Tree_Node> copy;
      try {
        copy.reset(root->clone());
      }
      catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
      sites = allocation_limit - Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
      if (!copy->OK()) {
        return false;
      }
    }
    if (sites <= 0 || sites >= allocation_limit) {
      return false;
    }
    // Fail every C++ allocation, including true-child copying after the
    // false child has already been acquired. GMP's C allocator is separate.
    for (long site = 0; site < sites; ++site) {
      bool failed = false;
      std::unique_ptr<PIP_Tree_Node> copy;
      Test_Allocation::countdown = site;
      try {
        copy.reset(root->clone());
      }
      catch (const std::bad_alloc&) {
        failed = true;
      }
      catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
      Test_Allocation::countdown = -1;
      if (!failed || !root->OK() || !owner.OK()) {
        return false;
      }
      std::ostringstream retained;
      root->print(retained);
      if (retained.str() != original.str()) {
        return false;
      }
      copy.reset(root->clone());
      const auto* cloned = copy->as_decision();
      if (!cloned || !copy->OK() || cloned == decision ||
          cloned->child_node(false) == decision->child_node(false) ||
          cloned->child_node(true) == decision->child_node(true)) {
        return false;
      }
    }
    nout << "Clone allocation frontiers: " << sites << '\n';
  }
  return true;
}

/*! @verifies PPL-SPEC-001489 */
bool
context_merging_preserves_parameter_ranks_and_zero_suffixes() {
  using Row = PIP_Tree_Node::Row;
  for (dimension_type n : {0, 1, 4, 8}) {
    for (auto storage : {DENSE, SPARSE}) {
      for (unsigned selection = 0; selection != 3; ++selection) {
        Variables_Set parameters;
        for (dimension_type i = 0; i < n; ++i) {
          if (selection == 0 || (selection == 1 && i % 2 == 0)) {
            parameters.insert(Variable(i));
          }
        }
        for (unsigned pattern = 0; pattern != 5; ++pattern) {
          std::vector<Coefficient> expected(parameters.size() + 1, 0);
          Linear_Expression expression(storage);
          expression.set_space_dimension(n);
          dimension_type column = 1;
          bool nonzero = false;
          for (auto i = parameters.begin(); i != parameters.end(); ++i, ++column) {
            const bool selected = pattern == 1 ? i == parameters.begin()
              : pattern == 2 ? column == parameters.size()
              : pattern == 3 ? column % 2 == 1 : pattern == 4;
            if (selected) {
              const int coefficient = nonzero ? 2 : 1;
              expression.set_coefficient(Variable(*i), coefficient);
              expected[column] = coefficient;
              nonzero = true;
            }
          }
          expected[0] = nonzero ? 0 : -1;
          expression.set_inhomogeneous_term(expected[0]);
          Constraint_System rows(storage);
          rows.insert(expression >= 0);
          std::ostringstream before;
          rows.ascii_dump(before);
          Matrix<Row> context(1, parameters.size() + 1);
          context[0][0] = 9;
          merge_assign(context, rows, parameters);
          if (context.num_rows() != 2 || context[0].get(0) != 9) {
            return false;
          }
          for (dimension_type j = 0; j < expected.size(); ++j) {
            if (context[1].get(j) != expected[j]) {
              return false;
            }
          }
          std::ostringstream after;
          rows.ascii_dump(after);
          if (before.str() != after.str()) {
            return false;
          }
          Constraint_System nothing(storage);
          merge_assign(context, nothing, parameters);
          if (context.num_rows() != 2) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(coherent_columns);
DO_TEST(cloning_releases_partial_children_on_allocation_failure);
  DO_TEST(context_merging_preserves_parameter_ranks_and_zero_suffixes);
END_MAIN
