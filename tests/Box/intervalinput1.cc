/* Test human interval input after different endpoint and cache histories.
   Copyright (C) 2001-2010 Roberto Bagnara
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
#include <sstream>
#include <string>
#include <initializer_list>

namespace {

/*!
  \brief Check parsed interval text replaces prior endpoint and cardinality
    state.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
human_interval_extraction_replaces_open_and_infinite_history() {
  typedef TBox::interval_type ITV;
  for (unsigned history = 0; history != 4; ++history) {
    for (bool lower_open : {false, true}) {
      for (bool upper_open : {false, true}) {
        ITV value;
        if (history == 0) {
          value.assign(UNIVERSE);
        } else if (history == 1) {
          value.build(i_constraint(GREATER_THAN, -3),
                      i_constraint(LESS_THAN, 4));
        } else if (history == 2) {
          value.assign(EMPTY);
          if (!value.is_empty()) {
            return false;
          }
        } else {
          value.assign(2);
          if (!value.is_singleton()) {
            return false;
          }
        }
        const std::string text = std::string(lower_open ? "(" : "[") +
                                 "-3/2,7/4" + (upper_open ? ")" : "]");
        std::istringstream input(text);
        input >> value;
        if (input.fail() || !value.OK() || value.is_empty() ||
            !value.is_bounded() || value.lower() != -1.5 ||
            value.upper() != 1.75 || value.lower_is_open() != lower_open ||
            value.upper_is_open() != upper_open ||
            value.contains(mpq_class(-3, 2)) == lower_open ||
            value.contains(mpq_class(7, 4)) == upper_open ||
            !value.contains(mpq_class(0)) || value.contains(mpq_class(2))) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check parsed interval text replaces prior endpoint and cardinality
    state.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000726
*/
bool
human_interval_extraction_replaces_cached_cardinality() {
  typedef TBox::interval_type ITV;
  ITV value(UNIVERSE);
  if (value.is_empty()) {
    return false;
  }
  std::istringstream singleton("[3/2,3/2]");
  singleton >> value;
  if (singleton.fail() || !value.OK() || !value.is_singleton() ||
      !value.contains(mpq_class(3, 2))) {
    return false;
  }
  std::istringstream bounded("[-1,2]");
  bounded >> value;
  return !bounded.fail() && value.OK() && !value.is_empty() &&
         !value.is_singleton() && value.contains(mpq_class(-1)) &&
         value.contains(mpq_class(2)) && !value.contains(mpq_class(3));
}
} // namespace

BEGIN_MAIN
DO_TEST(human_interval_extraction_replaces_open_and_infinite_history);
DO_TEST(human_interval_extraction_replaces_cached_cardinality);
END_MAIN
