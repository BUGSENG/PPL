/* Public geometric relation assertion values.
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

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include <ppl.hh>
#include <array>
#include <iostream>
#include <sstream>
#include <streambuf>
#include <utility>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*! @verifies PPL-SPEC-000545 Checks exact singleton/empty constraint output.
 */
bool
print_constraint_relation_nothing() {
  Poly_Con_Relation rel = Poly_Con_Relation::nothing();
  std::stringstream s;
  using namespace IO_Operators;
  s << rel;
  return s.str() == "NOTHING";
}

/*! @verifies PPL-SPEC-000545 Checks exact singleton/empty constraint output.
 */
bool
print_constraint_relation_disjoint() {
  Poly_Con_Relation rel = Poly_Con_Relation::is_disjoint();
  std::stringstream s;
  using namespace IO_Operators;
  s << rel;
  return s.str() == "IS_DISJOINT";
}

/*! @verifies PPL-SPEC-000545 Checks exact singleton/empty constraint output.
 */
bool
print_constraint_relation_strict_intersection() {
  Poly_Con_Relation rel = Poly_Con_Relation::strictly_intersects();
  std::stringstream s;
  using namespace IO_Operators;
  s << rel;
  return s.str() == "STRICTLY_INTERSECTS";
}

/*! @verifies PPL-SPEC-000545 Checks exact singleton/empty constraint output.
 */
bool
print_constraint_relation_inclusion() {
  Poly_Con_Relation rel = Poly_Con_Relation::is_included();
  std::stringstream s;
  using namespace IO_Operators;
  s << rel;
  return s.str() == "IS_INCLUDED";
}

/*! @verifies PPL-SPEC-000545 Checks exact singleton/empty constraint output.
 */
bool
print_constraint_relation_saturation() {
  Poly_Con_Relation rel = Poly_Con_Relation::saturates();
  std::stringstream s;
  using namespace IO_Operators;
  s << rel;
  return s.str() == "SATURATES";
}

/*! @verifies PPL-SPEC-000550 Checks exact singleton/empty generator output.
 */
bool
print_generator_relation_nothing() {
  Poly_Gen_Relation rel = Poly_Gen_Relation::nothing();
  std::stringstream s;
  using namespace IO_Operators;
  s << rel;
  return s.str() == "NOTHING";
}

/*! @verifies PPL-SPEC-000550 Checks exact singleton/empty generator output.
 */
bool
print_generator_relation_subsumption() {
  Poly_Gen_Relation rel = Poly_Gen_Relation::subsumes();
  std::stringstream s;
  using namespace IO_Operators;
  s << rel;
  return s.str() == "SUBSUMES";
}

/*!
  @verifies PPL-SPEC-000541
  @verifies PPL-SPEC-000542
  @verifies PPL-SPEC-000543
  @verifies PPL-SPEC-000544
  @verifies PPL-SPEC-000545
  @verifies PPL-SPEC-000547
  @verifies PPL-SPEC-000550
*/
const std::array<Poly_Con_Relation, 4> constraint_atoms = {
  {Poly_Con_Relation::is_disjoint(), Poly_Con_Relation::strictly_intersects(),
   Poly_Con_Relation::is_included(), Poly_Con_Relation::saturates()}};

/*!
  @verifies PPL-SPEC-000541
  @verifies PPL-SPEC-000542
  @verifies PPL-SPEC-000543
  @verifies PPL-SPEC-000544
  @verifies PPL-SPEC-000545
  @verifies PPL-SPEC-000547
  @verifies PPL-SPEC-000550
*/
Poly_Con_Relation
constraint_assertions(unsigned subset) {
  Poly_Con_Relation result = Poly_Con_Relation::nothing();
  for (unsigned atom = 0; atom != constraint_atoms.size(); ++atom) {
    if ((subset / (1U << atom)) % 2 != 0) {
      result = result && constraint_atoms[atom];
    }
  }
  return result;
}

/*! @verifies PPL-SPEC-000541 Checks all named assertion subsets without
   initialization.
    @verifies PPL-SPEC-000543 Checks every finite-set algebra operand pair,
   same-object operands and source preservation.
    @verifies PPL-SPEC-000544 Checks stable flags and validity through
   algebra.
*/
bool
constraint_relation_assertion_set_table() {
  // The oracle is finite-set membership of the four named assertions, not a
  // constructor from internal integer masks.  Conjunctions need not all be
  // realized by a nonempty geometric object to be valid relation values.
  for (unsigned left = 0; left != 16; ++left) {
    const Poly_Con_Relation x = constraint_assertions(left);
    unsigned expected_flags = 0;
    for (unsigned atom = 0; atom != constraint_atoms.size(); ++atom) {
      const bool present = (left / (1U << atom)) % 2 != 0;
      if (x.implies(constraint_atoms[atom]) != present) {
        return false;
      }
      if (present) {
        expected_flags |= constraint_atoms[atom].get_flags();
      }
    }
    if (!x.OK() || x.get_flags() != expected_flags) {
      return false;
    }
    const Poly_Con_Relation& same = x;
    if ((x && same) != x || (x - same) != Poly_Con_Relation::nothing() ||
        !x.implies(same) || !(x == same) || x != same ||
        x.get_flags() != expected_flags) {
      return false;
    }
    for (unsigned right = 0; right != 16; ++right) {
      const Poly_Con_Relation y = constraint_assertions(right);
      const auto saved_x = x.get_flags(), saved_y = y.get_flags();
      unsigned combined = 0;
      unsigned difference = 0;
      bool implies = true;
      for (unsigned atom = 0; atom != constraint_atoms.size(); ++atom) {
        const unsigned unit = 1U << atom;
        const bool in_left = (left / unit) % 2 != 0;
        const bool in_right = (right / unit) % 2 != 0;
        if (in_left || in_right) {
          combined += unit;
        }
        if (in_left && !in_right) {
          difference += unit;
        }
        implies = implies && (!in_right || in_left);
      }
      const Poly_Con_Relation both = x && y;
      const Poly_Con_Relation remaining = x - y;
      if ((x == y) != (left == right) || (x != y) != (left != right) ||
          x.implies(y) != implies ||
          both != constraint_assertions(combined) ||
          remaining != constraint_assertions(difference) || !both.OK() ||
          !remaining.OK() || x.get_flags() != saved_x ||
          y.get_flags() != saved_y) {
        return false;
      }
    }
  }
  return Poly_Con_Relation::nothing().get_flags() == 0;
}

/*! @verifies PPL-SPEC-000546 Checks all named assertion subsets without
   initialization.
    @verifies PPL-SPEC-000548 Checks every finite-set algebra operand pair,
   same-object operands and source preservation.
    @verifies PPL-SPEC-000549 Checks stable flags and validity through
   algebra.
*/
bool
generator_relation_assertion_set_table() {
  const std::array<Poly_Gen_Relation, 2> values = {
    {Poly_Gen_Relation::nothing(), Poly_Gen_Relation::subsumes()}};
  for (unsigned left = 0; left != 2; ++left) {
    const Poly_Gen_Relation x = values[left];
    if (!x.OK() || (x.get_flags() != 0) != (left != 0)) {
      return false;
    }
    const Poly_Gen_Relation& same = x;
    const auto saved_x = x.get_flags();
    if ((x && same) != x || (x - same) != values[0] || !x.implies(same) ||
        !(x == same) || x != same || x.get_flags() != saved_x) {
      return false;
    }
    for (unsigned right = 0; right != 2; ++right) {
      const Poly_Gen_Relation y = values[right];
      const auto saved_y = y.get_flags();
      const Poly_Gen_Relation both = x && y;
      const Poly_Gen_Relation remaining = x - y;
      if ((x == y) != (left == right) || (x != y) != (left != right) ||
          x.implies(y) != (right == 0 || left != 0) ||
          both != values[(left != 0 || right != 0) ? 1 : 0] ||
          remaining != values[(left != 0 && right == 0) ? 1 : 0] ||
          !both.OK() || !remaining.OK() || x.get_flags() != saved_x ||
          y.get_flags() != saved_y) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Output capture/fault control for relation text checks.
  @verifies PPL-SPEC-000545
  @verifies PPL-SPEC-000550
*/
class Cerr_Capture {
  std::ostringstream captured;
  std::streambuf* previous;

public:
  /*!
    \brief Output capture/fault control for relation text checks.
    @verifies PPL-SPEC-000545
    @verifies PPL-SPEC-000550
  */
  Cerr_Capture() : previous(std::cerr.rdbuf(captured.rdbuf())) {
  }

  /*!
    \brief Output capture/fault control for relation text checks.
    @verifies PPL-SPEC-000545
    @verifies PPL-SPEC-000550
  */
  ~Cerr_Capture() {
    std::cerr.rdbuf(previous);
  }

  /*!
    @verifies PPL-SPEC-000545
    @verifies PPL-SPEC-000550
  */
  std::string
  str() const {
    return captured.str();
  }
};

/*!
  \brief Output capture/fault control for relation text checks.
  @verifies PPL-SPEC-000545
  @verifies PPL-SPEC-000550
*/
class Reject_Output : public std::streambuf {
protected:
  /*!
    \brief Output capture/fault control for relation text checks.
    \return Failure/short-delivery result selected by this stream control.
    @verifies PPL-SPEC-000545
    @verifies PPL-SPEC-000550
  */
  std::streamsize
  xsputn(const char*, std::streamsize) override {
    return 0;
  }

  /*!
    \brief Output capture/fault control for relation text checks.
    \return Failure/short-delivery result selected by this stream control.
    @verifies PPL-SPEC-000545
    @verifies PPL-SPEC-000550
  */
  int_type
  overflow(int_type) override {
    return traits_type::eof();
  }
};

/*!
  \brief Output capture/fault control for relation text checks.
  @verifies PPL-SPEC-000545
  @verifies PPL-SPEC-000550
*/
struct Streambuf_Failure {};

/*!
  \brief Output capture/fault control for relation text checks.
  @verifies PPL-SPEC-000545
  @verifies PPL-SPEC-000550
*/
class Throw_Output : public std::streambuf {
protected:
  /*!
    \brief Output capture/fault control for relation text checks.
    \return Failure/short-delivery result selected by this stream control.
    @verifies PPL-SPEC-000545
    @verifies PPL-SPEC-000550
  */
  std::streamsize
  xsputn(const char*, std::streamsize) override {
    throw Streambuf_Failure{};
  }

  /*!
    \brief Output capture/fault control for relation text checks.
    \return Failure/short-delivery result selected by this stream control.
    @verifies PPL-SPEC-000545
    @verifies PPL-SPEC-000550
  */
  int_type
  overflow(int_type) override {
    throw Streambuf_Failure{};
  }
};

/*!
  @verifies PPL-SPEC-000545
  @verifies PPL-SPEC-000550
*/
template <typename R>
bool
output_paths(const R& value, const std::string& expected) {
  const R saved(value);
  std::ostringstream ascii;
  ascii.setf(std::ios::hex, std::ios::basefield);
  ascii.precision(3);
  const auto flags = ascii.flags();
  value.ascii_dump(ascii);
  if (ascii.str() != expected || ascii.flags() != flags ||
      ascii.precision() != 3 || value != saved) {
    return false;
  }
  const auto separator = expected.find(" & ");
  const auto first_size =
    separator == std::string::npos ? expected.size() : separator;
  for (bool left_adjusted : {false, true}) {
    std::ostringstream padded;
    padded.fill('~');
    padded.setf(left_adjusted ? std::ios::left : std::ios::right,
                std::ios::adjustfield);
    padded.precision(7);
    const auto padded_flags = padded.flags();
    padded.width(static_cast<std::streamsize>(first_size + 3));
    value.ascii_dump(padded);
    const std::string intended =
      left_adjusted
        ? expected.substr(0, first_size) + "~~~" + expected.substr(first_size)
        : "~~~" + expected;
    if (padded.str() != intended || padded.width() != 0 ||
        padded.fill() != '~' || padded.flags() != padded_flags ||
        padded.precision() != 7 || value != saved) {
      return false;
    }
  }
  using namespace IO_Operators;
  std::ostringstream inserted;
  if (&(inserted << value) != &inserted || inserted.str() != expected) {
    return false;
  }
  {
    Cerr_Capture capture;
    value.ascii_dump();
    if (capture.str() != expected) {
      return false;
    }
  }
  {
    Cerr_Capture capture;
    value.print();
    if (capture.str() != expected) {
      return false;
    }
  }
  Reject_Output buffer;
  std::ostream failing(&buffer);
  value.ascii_dump(failing);
  if (!failing.bad() || value != saved) {
    return false;
  }
  failing.clear();
  failing.exceptions(std::ios::badbit);
  bool caught = false;
  try {
    failing << value;
  } catch (const std::ios_base::failure&) {
    caught = true;
  }
  if (!caught || !failing.bad() || value != saved) {
    return false;
  }
  Throw_Output throwing_buffer;
  std::ostream throwing(&throwing_buffer);
  try {
    value.ascii_dump(throwing);
  } catch (...) {
    return false;
  }
  if (!throwing.bad() || value != saved) {
    return false;
  }
  throwing.clear();
  throwing.exceptions(std::ios::badbit);
  bool original_exception = false;
  try {
    throwing << value;
  } catch (const Streambuf_Failure&) {
    original_exception = true;
  } catch (...) {
    return false;
  }
  return original_exception && throwing.bad() && value == saved;
}

/*! @verifies PPL-SPEC-000545 Checks every assertion text, diagnostic
   overload, width/fill, stream identity and recoverable output error.
    @verifies PPL-SPEC-000550 Checks both generator texts, diagnostic
   overloads and recoverable output errors.
*/
bool
complete_output_paths() {
  const std::array<const char*, 4> names = {
    {"IS_DISJOINT", "STRICTLY_INTERSECTS", "IS_INCLUDED", "SATURATES"}};
  for (unsigned subset = 0; subset != 16; ++subset) {
    std::string expected;
    for (unsigned atom = 0; atom != names.size(); ++atom) {
      if ((subset / (1U << atom)) % 2 != 0) {
        if (!expected.empty()) {
          expected += " & ";
        }
        expected += names[atom];
      }
    }
    if (expected.empty()) {
      expected = "NOTHING";
    }
    if (!output_paths(constraint_assertions(subset), expected)) {
      return false;
    }
  }

  return output_paths(Poly_Gen_Relation::nothing(), "NOTHING") &&
         output_paths(Poly_Gen_Relation::subsumes(), "SUBSUMES");
}

/*!
  @verifies PPL-SPEC-000542
  @verifies PPL-SPEC-000547
*/
template <typename R>
bool
ownership(const std::vector<R>& values) {
  for (const R& expected : values) {
    R source(expected), copy(source), assigned(values.front());
    R& same = assigned;
    if (&(assigned = source) != &assigned ||
        &(assigned = same) != &assigned) {
      return false;
    }
    R rvalue_copy(std::move(source));
    if (source != expected || rvalue_copy != expected) {
      return false;
    }
    for (const R& replacement : values) {
      source = replacement;
      if (copy != expected || assigned != expected ||
          rvalue_copy != expected) {
        return false;
      }
    }
    R survivor(values.front());
    {
      const R temporary(expected);
      survivor = temporary;
    }
    if (survivor != expected || !survivor.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000542 Checks independent copies, assignment identity,
   self/rvalue copying and temporary-source destruction.
    @verifies PPL-SPEC-000547 Checks independent copies, assignment identity,
   self/rvalue copying and temporary-source destruction.
*/
bool
independent_relation_values() {
  std::vector<Poly_Con_Relation> values;
  for (unsigned subset = 0; subset != 16; ++subset) {
    values.push_back(constraint_assertions(subset));
  }
  return ownership(values) &&
         ownership(std::vector<Poly_Gen_Relation>{
           Poly_Gen_Relation::nothing(), Poly_Gen_Relation::subsumes()});
}

/*! @verifies PPL-SPEC-000544 Checks literal public binding masks.
    @verifies PPL-SPEC-000549 Checks literal public binding masks.
*/
bool
stable_binding_flags() {
  return Poly_Con_Relation::nothing().get_flags() == 0U &&
         Poly_Con_Relation::is_disjoint().get_flags() == 1U &&
         Poly_Con_Relation::strictly_intersects().get_flags() == 2U &&
         Poly_Con_Relation::is_included().get_flags() == 4U &&
         Poly_Con_Relation::saturates().get_flags() == 8U &&
         Poly_Gen_Relation::nothing().get_flags() == 0U &&
         Poly_Gen_Relation::subsumes().get_flags() == 1U;
}
} // namespace

/*!
  \brief Run the relationvaluesspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000541
  @verifies PPL-SPEC-000542
  @verifies PPL-SPEC-000543
  @verifies PPL-SPEC-000544
  @verifies PPL-SPEC-000545
  @verifies PPL-SPEC-000546
  @verifies PPL-SPEC-000547
  @verifies PPL-SPEC-000548
  @verifies PPL-SPEC-000549
  @verifies PPL-SPEC-000550
*/
int
main() {
#define RUN_CASE(name)                                                       \
  do {                                                                       \
    if (!name()) {                                                           \
      std::cerr << #name << " failed\n";                                     \
      return 1;                                                              \
    }                                                                        \
  } while (false)
  RUN_CASE(print_constraint_relation_nothing);
  RUN_CASE(print_constraint_relation_disjoint);
  RUN_CASE(print_constraint_relation_strict_intersection);
  RUN_CASE(print_constraint_relation_inclusion);
  RUN_CASE(print_constraint_relation_saturation);
  RUN_CASE(print_generator_relation_nothing);
  RUN_CASE(print_generator_relation_subsumption);
  RUN_CASE(constraint_relation_assertion_set_table);
  RUN_CASE(generator_relation_assertion_set_table);
  RUN_CASE(complete_output_paths);
  RUN_CASE(independent_relation_values);
  RUN_CASE(stable_binding_flags);
#undef RUN_CASE
  return 0;
}
