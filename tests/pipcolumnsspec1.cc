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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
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
                bool expected = false;
                for (std::size_t i = 0; i < mapping.size(); ++i) {
                  mpq_class left, right, denom;
                  assign_r(left, entry(i, 1), ROUND_NOT_NEEDED);
                  left *= -ca;
                  assign_r(denom, table[a].get(1), ROUND_NOT_NEEDED);
                  left /= denom;
                  assign_r(right, entry(i, 2), ROUND_NOT_NEEDED);
                  right *= -cb;
                  assign_r(denom, table[b].get(2), ROUND_NOT_NEEDED);
                  right /= denom;
                  if (left != right) {
                    expected = left < right;
                    break;
                  }
                }
                Coefficient x(ca), y(cb);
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
      } while (std::next_permutation(order.begin(), order.end()));
    }
  }
  std::cout << cases << " coherent full-vector oracle comparisons passed\n";
  return cases > 10000;
}

struct Owned_Probe {
  inline static unsigned live = 0;

  Owned_Probe() {
    ++live;
  }

  ~Owned_Probe() {
    --live;
  }
};

/*! @verifies PPL-SPEC-001499 */
bool
temporary_node_ownership_helpers() {
  {
    Safe_Ptr<Owned_Probe> owner(new Owned_Probe);
    if (owner.get() == nullptr || Owned_Probe::live != 1) {
      return false;
    }
  }
  if (Owned_Probe::live != 0) {
    return false;
  }
  {
    Safe_Ptr<Owned_Probe> owner(nullptr);
    if (owner.get() != nullptr) {
      return false;
    }
    owner.release_and_reset(new Owned_Probe);
    Owned_Probe* transferred = owner.get_and_release();
    if (owner.get() != nullptr || transferred == nullptr) {
      return false;
    }
    delete transferred;
    owner.release_and_reset(new Owned_Probe);
    Owned_Probe* released = owner.get();
    owner.release();
    const bool empty = owner.get() == nullptr;
    delete released;
    if (!empty) {
      return false;
    }
  }
  return Owned_Probe::live == 0;
}

} // namespace

BEGIN_MAIN
DO_TEST(coherent_columns);
DO_TEST(temporary_node_ownership_helpers);
END_MAIN
