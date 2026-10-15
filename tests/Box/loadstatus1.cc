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
#include <sstream>
#include <string>
#include <initializer_list>
#include <vector>
namespace {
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
END_MAIN
