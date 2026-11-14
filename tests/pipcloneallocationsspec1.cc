/* Shared-library PIP tree clone allocation-failure tests.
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

namespace {

/*! @verifies PPL-SPEC-001499 */
bool
cloning_releases_partial_children_on_allocation_failure() {
  const Variable x(0), p(1);
  for (auto storage : {DENSE, SPARSE}) {
    Constraint_System rows(storage);
    rows.insert(x + p >= 3);
    PIP_Problem owner(2, rows.begin(), rows.end(), Variables_Set(p));
    if (owner.solve() != OPTIMIZED_PIP_PROBLEM) {
      std::cerr << "Clone fixture: solve failed, storage=" << storage << '\n';
      return false;
    }
    const PIP_Tree_Node* root = owner.solution();
    const auto* decision = root->as_decision();
    if (!decision || !decision->child_node(false) || !decision->child_node(true)) {
      std::cerr << "Clone fixture: missing decision children, storage="
                << storage << '\n';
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
      std::cerr << "Clone fixture: allocation hook observed " << sites
                << " sites, storage=" << storage << '\n';
      return false;
    }
    std::cout << "Clone fixture: storage=" << storage
              << " allocation_sites=" << sites << '\n';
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
        std::cerr << "Clone fixture: failure/recovery contract, storage="
                  << storage << " site=" << site << " threw=" << failed
                  << " root_OK=" << root->OK() << " owner_OK=" << owner.OK()
                  << '\n';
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

} // namespace

BEGIN_MAIN
  DO_TEST(cloning_releases_partial_children_on_allocation_failure);
END_MAIN
