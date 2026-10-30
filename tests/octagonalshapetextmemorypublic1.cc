/* Installed octagonal presentation and memory interfaces.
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

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_OCTAGONAL_TEXT_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <sstream>
#include <string>
using namespace Parma_Polyhedra_Library;

namespace {

using namespace IO_Operators;
using Shape = Octagonal_Shape<mpq_class>;

std::string
record(const Shape& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

struct Cerr_Guard {
  std::streambuf* previous;

  explicit Cerr_Guard(std::streambuf* replacement)
    : previous(std::cerr.rdbuf(replacement)) {
  }

  ~Cerr_Guard() {
    std::cerr.rdbuf(previous);
  }
};

/*! @verifies PPL-SPEC-001227
 * @verifies PPL-SPEC-001228
 * @verifies PPL-SPEC-001229
 * @verifies PPL-SPEC-001234
 * @verifies PPL-SPEC-001235 Checks installed readable/raw forwarding, fresh
 * record loading, source preservation and public memory identities. */
bool
public_text_and_memory() {
  const Variable x(0), y(1);
  Shape value(2);
  value.add_constraint(x - y == 2);
  value.add_constraint(x + y <= 3);
  const auto before = record(value);
  const auto external = value.external_memory_in_bytes();
  std::ostringstream human;
  if (&(human << value) != &human || human.str() != "A - B = 2, A + B <= 3") {
    return false;
  }
  std::ostringstream diagnostic;
  {
    Cerr_Guard redirect(diagnostic.rdbuf());
    value.print();
  }
  if (diagnostic.str() != human.str()) {
    return false;
  }
  std::ostringstream raw;
  {
    Cerr_Guard redirect(raw.rdbuf());
    value.ascii_dump();
  }
  if (raw.str() != before || record(value) != before ||
      value.total_memory_in_bytes() != sizeof(value) + external ||
      value.external_memory_in_bytes() != external || !value.OK()) {
    return false;
  }
  Shape loaded;
  std::istringstream input(before + " NEXT");
  if (!loaded.ascii_load(input) || loaded != value || !loaded.OK()) {
    return false;
  }
  std::string suffix;
  if (!(input >> suffix) || suffix != "NEXT") {
    return false;
  }
  Shape copied(value);
  copied.add_space_dimensions_and_embed(3);
  copied.remove_higher_space_dimensions(2);
  if (copied != value || !copied.OK() ||
      copied.total_memory_in_bytes() !=
        sizeof(copied) + copied.external_memory_in_bytes()) {
    return false;
  }
  for (unsigned dimension : {0U, 2U}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      Shape special(dimension, kind);
      const auto saved = record(special);
      std::ostringstream text;
      text << special;
      if (text.str() != (kind == EMPTY ? "false" : "true") ||
          record(special) != saved ||
          special.total_memory_in_bytes() !=
            sizeof(special) + special.external_memory_in_bytes()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001228 Checks replacement of an empty receiver by a
 * closed nonempty producer record, its geometric witness and following frame.
 */
bool
public_closed_record_replacement() {
  const Variable x(0), y(1);
  Shape source(2);
  source.add_constraint(x == 7);
  source.add_constraint(y == 0);
  if (source.is_empty()) {
    return false;
  }
  const auto before = record(source);
  Shape receiver(2, EMPTY);
  std::istringstream input(before + " NEXT");
  std::string suffix;
  return receiver.ascii_load(input) && receiver.OK() &&
         !receiver.is_empty() && receiver == source &&
         receiver.relation_with(point(7 * x))
           .implies(Poly_Gen_Relation::subsumes()) &&
         (input >> suffix) && suffix == "NEXT" && record(source) == before;
}

/*! @verifies PPL-SPEC-001234 Checks installed unsigned signed-normal output
 * without a negative native scalar, preserving the original stored record. */
bool
public_unsigned_readable_output() {
  const Variable x(0), y(1);
  Octagonal_Shape<unsigned int> value(2);
  value.add_constraint(-2 * x <= 3);
  value.add_constraint(-x - y <= 2);
  std::ostringstream saved;
  value.ascii_dump(saved);
  std::ostringstream text;
  text << value;
  std::ostringstream after;
  value.ascii_dump(after);
  return text.str() == "-2*A <= 3, -A - B <= 2" &&
         after.str() == saved.str() && value.OK();
}
} // namespace

int
main() {
#ifdef PPL_OCTAGONAL_TEXT_MANUAL_INITIALIZATION
  Init runtime;
#endif
  return public_text_and_memory() && public_closed_record_replacement() &&
             public_unsigned_readable_output()
           ? 0
           : 1;
}
