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
site: https://bugseng.com/ppl . */

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_OCTAGONAL_TEXT_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <limits>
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

template <typename T>
bool
public_dimension_admission_type() {
  using Tested_Shape = Octagonal_Shape<T>;

  for (const std::string& incomplete : {std::string(), std::string("space_dim")}) {
    Tested_Shape value(1, EMPTY);
    std::istringstream input(incomplete);
    if (value.ascii_load(input)) {
      return false;
    }
    value = Tested_Shape(0, UNIVERSE);
    if (!value.OK() || !value.is_universe()) {
      return false;
    }
  }
  const dimension_type high
    = dimension_type(1) << (std::numeric_limits<dimension_type>::digits - 1);
  for (dimension_type small : {dimension_type(0), dimension_type(1),
                               dimension_type(3)}) {
    const Tested_Shape original(small, EMPTY);
    std::ostringstream output;
    original.ascii_dump(output);
    const std::string valid = output.str();
    const auto outer_end = valid.find('\n');
    if (valid.find("space_dim ") != 0 || outer_end == std::string::npos) {
      return false;
    }
    const auto status_end = valid.find('\n', outer_end + 1);
    if (status_end == std::string::npos) {
      return false;
    }
    const auto inner = status_end + 1;
    const auto inner_end = valid.find_first_not_of("0123456789", inner);
    if (inner_end == std::string::npos
        || valid.substr(inner, inner_end - inner) != std::to_string(small)) {
      return false;
    }
    std::string malformed = valid;
    malformed.replace(inner, inner_end - inner, std::to_string(high + small));
    malformed.replace(10, outer_end - 10, std::to_string(high + small));
    Tested_Shape value(2);
    std::istringstream input(malformed);
    if (value.ascii_load(input)) {
      return false;
    }
    std::istringstream replacement(valid + " END");
    std::string suffix;
    if (!value.ascii_load(replacement) || !value.OK()
        || value.space_dimension() != small || !value.is_empty()
        || !(replacement >> suffix) || suffix != "END") {
      return false;
    }
    std::ostringstream restored;
    value.ascii_dump(restored);
    if (restored.str() != valid) {
      return false;
    }
  }
  for (dimension_type unsupported : {Tested_Shape::max_space_dimension() + 1,
                                     not_a_dimension()}) {
    Tested_Shape value;
    std::istringstream input("space_dim " + std::to_string(unsupported));
    if (value.ascii_load(input)) {
      return false;
    }
    value = Tested_Shape(1, UNIVERSE);
    std::ostringstream output;
    value.ascii_dump(output);
    Tested_Shape restored;
    std::istringstream valid(output.str() + " END");
    std::string suffix;
    if (!restored.ascii_load(valid) || !restored.OK()
        || restored.space_dimension() != 1 || !restored.is_universe()
        || !(valid >> suffix) || suffix != "END") {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001228 */
bool
public_octagonal_dimension_admission() {
  bool ok = public_dimension_admission_type<mpq_class>()
    && public_dimension_admission_type<long long>();
#if PPL_SUPPORTED_DOUBLE
  ok = public_dimension_admission_type<double>() && ok;
#endif
  return ok;
}


template <typename Bound>
bool
public_octagonal_records_reject_unsupported_matrix_extents_type() {
  using Boundary_Shape = Octagonal_Shape<Bound>;
  for (dimension_type small : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Boundary_Shape source(small, kind);
      std::ostringstream output;
      source.ascii_dump(output);
      const std::string valid = output.str();
      const std::string::size_type first = valid.find('\n');
      const std::string::size_type inner = valid.find('\n', first + 1) + 1;
      const std::string::size_type end = valid.find_first_not_of("0123456789", inner);
      if (first == std::string::npos || inner >= valid.size() || end == inner) {
        return false;
      }
      std::string malformed = valid;
      malformed.replace(inner, end - inner, std::to_string(not_a_dimension()));
      Boundary_Shape target(2, UNIVERSE);
      std::istringstream input(malformed);
      if (target.ascii_load(input)) {
        return false;
      }
      std::istringstream replacement(valid + " END");
      std::string suffix;
      if (!target.ascii_load(replacement) || !target.OK()
          || target.space_dimension() != small || target != source
          || !(replacement >> suffix) || suffix != "END") {
        return false;
      }
      std::ostringstream restored;
      target.ascii_dump(restored);
      if (restored.str() != valid) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001228 Keep the outer representation valid and reject
 * an unsupported nested matrix extent; check complete reload and framing.
 */
bool
public_octagonal_records_reject_unsupported_matrix_extents() {
  bool ok = public_octagonal_records_reject_unsupported_matrix_extents_type<mpq_class>()
    && public_octagonal_records_reject_unsupported_matrix_extents_type<long long>();
#if PPL_SUPPORTED_DOUBLE
  ok = public_octagonal_records_reject_unsupported_matrix_extents_type<double>() && ok;
#endif
  return ok;
}

} // namespace

int
main() {
#ifdef PPL_OCTAGONAL_TEXT_MANUAL_INITIALIZATION
  Init runtime;
#endif
  return public_octagonal_records_reject_unsupported_matrix_extents()
    && public_text_and_memory()
    && public_closed_record_replacement() &&
             public_unsigned_readable_output() &&
             public_octagonal_dimension_admission()
           ? 0
           : 1;
}
