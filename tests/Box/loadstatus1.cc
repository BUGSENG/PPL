/* Test replacement of Box status when loading valid dumps.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
#include <array>
#include <sstream>
#include <string>
#include <initializer_list>
#include <vector>
namespace Parma_Polyhedra_Library {

struct Box_Status_Test_Access {
  template <typename Box_Type>
  static bool conjunctions() {
    typedef typename Box_Type::Status Status;
    typedef typename Status::flags_t flags_t;
    const std::array<flags_t, 8> masks = {{
      0, Status::EMPTY_UP_TO_DATE, Status::EMPTY,
      Status::EMPTY_UP_TO_DATE | Status::EMPTY, Status::UNIVERSE,
      Status::EMPTY_UP_TO_DATE | Status::UNIVERSE,
      Status::EMPTY | Status::UNIVERSE,
      Status::EMPTY_UP_TO_DATE | Status::EMPTY | Status::UNIVERSE
    }};
    const std::array<std::array<bool, 8>, 7> expected = {{
      {{true, false, false, false, false, false, false, false}},
      {{true, true,  false, false, false, false, false, false}},
      {{true, false, true,  false, false, false, false, false}},
      {{true, true,  true,  true,  false, false, false, false}},
      {{true, false, false, false, true,  false, false, false}},
      {{true, true,  false, false, true,  true,  false, false}},
      {{true, false, true,  false, true,  false, true,  false}}
    }};
    for (std::size_t state = 0; state != expected.size(); ++state) {
      Status status;
      if (!status.OK())
        return false;
      if (state == 1 || state == 3 || state == 5) {
        status.set_empty_up_to_date();
        if (!status.OK())
          return false;
      }
      if (state == 2 || state == 3 || state == 6) {
        status.set_empty();
        if (!status.OK())
          return false;
      }
      if (state >= 4) {
        status.set_universe();
        if (!status.OK())
          return false;
      }
      // Stale EMPTY and UNIVERSE may coexist without EMPTY_UP_TO_DATE.
      for (std::size_t query = 0; query != masks.size(); ++query) {
        if (status.test_all(masks.at(query)) != expected.at(state).at(query))
          return false;
      }
    }
    return true;
  }
};

} // namespace Parma_Polyhedra_Library

namespace {

bool
private_box_status_tests_conjunctions_of_legal_cached_flags() {
  return Box_Status_Test_Access::conjunctions<TBox>();
}

bool valid_box_load_replaces_zero_dimensional_empty() {
  const TBox source(0);
  std::ostringstream output;
  source.ascii_dump(output);
  TBox destination(0, EMPTY);
  std::istringstream input(output.str());
  return destination.ascii_load(input) && destination.OK()
    && destination.space_dimension() == 0 && !destination.is_empty()
    && destination.is_universe();
}
bool valid_box_load_replaces_initialized_state_histories() {
  const Variable A(0), B(1);
  TBox bounded(2);
  bounded.add_constraint(A >= -2);
  bounded.add_constraint(A <= 3);
  bounded.add_constraint(B == 1);
  TBox initialized_empty(3);
  initialized_empty.add_constraint(Linear_Expression(0) >= 1);
  const std::vector<TBox> sources = {
    TBox(0, EMPTY), TBox(0), initialized_empty, TBox(3), bounded,
    initialized_empty, bounded, TBox(0), TBox(0, EMPTY)
  };
  TBox destination(0, EMPTY);
  for (const TBox& source : sources) {
    std::ostringstream output;
    source.ascii_dump(output);
    std::istringstream input(output.str());
    if (!destination.ascii_load(input) || !destination.OK()
        || NNC_Polyhedron(destination) != NNC_Polyhedron(source))
      return false;
  }
  return true;
}
bool loaded_box_can_be_mutated_after_empty_replacement() {
  const Variable A(0);
  TBox source(1);
  source.add_constraint(A >= 1);
  source.add_constraint(A <= 3);
  std::ostringstream output;
  source.ascii_dump(output);
  TBox destination(0, EMPTY);
  std::istringstream input(output.str());
  if (!destination.ascii_load(input))
    return false;
  destination.affine_image(A, 2*A+1);
  NNC_Polyhedron expected(1);
  expected.add_constraint(A >= 3);
  expected.add_constraint(A <= 7);
  return destination.OK() && NNC_Polyhedron(destination) == expected;
}
}
BEGIN_MAIN
  DO_TEST(valid_box_load_replaces_zero_dimensional_empty);
  DO_TEST(valid_box_load_replaces_initialized_state_histories);
  DO_TEST(loaded_box_can_be_mutated_after_empty_replacement);
  DO_TEST(private_box_status_tests_conjunctions_of_legal_cached_flags);
END_MAIN
