/* Test Partial_Function through the installed public C++ interface.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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

#include <ppl.hh>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

namespace PPL = Parma_Polyhedra_Library;

bool
has_expected_pairs(const PPL::Partial_Function& f) {
  if (f.has_empty_codomain() || f.max_in_codomain() != 2) {
    return false;
  }
  for (PPL::dimension_type index = 0; index != 28; ++index) {
    PPL::dimension_type image = 99;
    const bool mapped = index == 0 || index == 26;
    const PPL::dimension_type expected = index == 0    ? 2
                                         : index == 26 ? 0
                                                       : 99;
    if (f.maps(index, image) != mapped || image != expected) {
      return false;
    }
  }
  PPL::dimension_type image = 99;
  return !f.maps(PPL::not_a_dimension(), image) && image == 99;
}

bool
is_empty(const PPL::Partial_Function& f) {
  PPL::dimension_type image = 99;
  if (!f.has_empty_codomain() || f.maps(0, image) || f.maps(26, image) ||
      f.maps(PPL::not_a_dimension(), image) || image != 99) {
    return false;
  }
  try {
    (void)f.max_in_codomain();
    return false;
  } catch (const std::runtime_error&) {
    return true;
  }
}

/*! \brief
  Checks every Partial_Function public member using the installed interface.

  @verifies PPL-SPEC-000001 Checks public-header exposure and library linkage.
  @verifies PPL-SPEC-000002 Checks the observable default empty state.
  @verifies PPL-SPEC-000003 Checks sparse insertion including image zero.
  @verifies PPL-SPEC-000004 Checks exact and absent lookups.
  @verifies PPL-SPEC-000005 Checks empty and nonempty codomain queries.
  @verifies PPL-SPEC-000006 Checks the maximum and its empty-map exception.
  @verifies PPL-SPEC-000007 Checks copying, assignment and independent
  storage.
  @verifies PPL-SPEC-000008 Checks linkage and output of the non-inline print
  member.
  @verifies PPL-SPEC-000009 Checks move construction and source reuse.
  @verifies PPL-SPEC-000010 Checks move assignment and returned target
  identity.
*/
bool
partial_function_installed_interface() {
  const PPL::Partial_Function empty;
  if (!is_empty(empty)) {
    return false;
  }
  std::ostringstream empty_output;
  empty.print(empty_output);
  if (empty_output.str() != "empty\n") {
    return false;
  }

  PPL::Partial_Function original;
  original.insert(26, 0);
  original.insert(0, 2);
  if (!has_expected_pairs(original)) {
    return false;
  }
  PPL::Partial_Function copied(original);
  PPL::Partial_Function assigned;
  assigned.insert(7, 4);
  if (&(assigned = original) != &assigned || !has_expected_pairs(copied) ||
      !has_expected_pairs(assigned)) {
    return false;
  }
  original.insert(1, 3);
  if (original.max_in_codomain() != 3 || !has_expected_pairs(copied) ||
      !has_expected_pairs(assigned)) {
    return false;
  }

  PPL::Partial_Function moved(std::move(copied));
  if (!is_empty(copied) || !has_expected_pairs(moved)) {
    return false;
  }
  PPL::Partial_Function move_assigned;
  move_assigned.insert(7, 4);
  if (&(move_assigned = std::move(moved)) != &move_assigned ||
      !is_empty(moved) || !has_expected_pairs(move_assigned)) {
    return false;
  }
  copied.insert(3, 4);
  moved.insert(4, 5);
  if (copied.max_in_codomain() != 4 || moved.max_in_codomain() != 5 ||
      !has_expected_pairs(assigned) || !has_expected_pairs(move_assigned)) {
    return false;
  }

  std::ostringstream pairs;
  move_assigned.print(pairs);
  return pairs.str() == "A --> C\nA1 --> A\n";
}

} // namespace

int
main() {
  try {
    Parma_Polyhedra_Library::Init init;
    return partial_function_installed_interface() ? 0 : 1;
  } catch (const std::exception& failure) {
    std::cerr << failure.what() << '\n';
    return 1;
  }
}
