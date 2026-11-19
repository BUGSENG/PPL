/* Test Octagonal_Shape::ascii_dump() and Octagonal_Shape::ascii_load().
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
#include <array>
#include <sstream>
#include <limits>

#include "files.hh"
#include <string>
#include <fstream>

namespace Parma_Polyhedra_Library {

/* @verifies PPL-SPEC-001619
   @verifies PPL-SPEC-001618 */
struct Octagonal_Shape_Status_Test_Access {
  /* @verifies PPL-SPEC-001619
     @verifies PPL-SPEC-001618 */
  template <typename Shape>
  static bool exhaustive_invariants() {
    typedef typename Shape::Status Status;
    unsigned accepted = 0;
    for (unsigned conjunction = 0; conjunction != 4; ++conjunction) {
      const bool empty = conjunction & 1;
      const bool closed = conjunction & 2;
      const bool expected = !(empty && closed);
      Status status;
      if (empty)
        status.set_empty();
      if (closed)
        status.set_strongly_closed();
      std::ostringstream diagnostic;
      bool actual;
      {
        /* @verifies PPL-SPEC-001619 */
        struct Restore {
          std::streambuf* previous;
          /* @verifies PPL-SPEC-001619 */
          ~Restore() { std::cerr.rdbuf(previous); }
        } restore = {std::cerr.rdbuf(diagnostic.rdbuf())};
        actual = status.OK();
      }
      const char* const message
        = "The empty flag is incompatible with any other one.\n";
      std::string expected_diagnostic;
#ifndef PPL_NDEBUG
      if (!expected)
        expected_diagnostic = message;
#else
      (void) message;
#endif // !defined(PPL_NDEBUG)
      if (actual != expected || diagnostic.str() != expected_diagnostic) {
        nout << "conjunction=" << conjunction << " expected=" << expected
             << " actual=" << actual << " diagnostic=" << diagnostic.str();
        return false;
      }
      accepted += actual;
    }
    return accepted == 3;
  }

  /* @verifies PPL-SPEC-001619
     @verifies PPL-SPEC-001618 */
  template <typename Shape>
  static bool conjunctions() {
    typedef typename Shape::Status Status;
    typedef typename Status::flags_t flags_t;
    const std::array<flags_t, 4> masks = {{
      0, Status::EMPTY, Status::STRONGLY_CLOSED,
      Status::EMPTY | Status::STRONGLY_CLOSED
    }};
    // A zero mask requests the empty conjunction, not zero-dimensionality.
    const std::array<std::array<bool, 4>, 3> expected = {{
      {{true, false, false, false}},
      {{true, true,  false, false}},
      {{true, false, true,  false}}
    }};
    for (std::size_t state = 0; state != expected.size(); ++state) {
      Status status;
      if (!status.OK())
        return false;
      if (state == 1) {
        status.set_empty();
        if (!status.OK())
          return false;
      }
      else if (state == 2) {
        status.set_strongly_closed();
        if (!status.OK())
          return false;
      }
      for (std::size_t query = 0; query != masks.size(); ++query) {
        if (status.test_all(masks.at(query)) != expected.at(state).at(query))
          return false;
      }
    }
    return true;
  }

  /* @verifies PPL-SPEC-001619
     @verifies PPL-SPEC-001618 */
  template <typename Shape>
  static bool reset_zero_dimensional_universe() {
    typedef typename Shape::Status Status;
    Status status;
    if (!status.OK() || !status.test_zero_dim_univ())
      return false;
    status.reset_zero_dim_univ();
    if (!status.OK() || !status.test_empty() || status.test_zero_dim_univ())
      return false;
    const typename Status::flags_t empty_flags = status.flags;
    status.reset_zero_dim_univ();
    if (!status.OK() || status.flags != empty_flags)
      return false;

    status.set_zero_dim_univ();
    if (!status.OK())
      return false;
    status.set_strongly_closed();
    if (!status.OK())
      return false;
    const typename Status::flags_t closed_flags = status.flags;
    status.reset_zero_dim_univ();
    if (!status.OK() || status.flags != closed_flags
        || !status.test_strongly_closed() || status.test_empty())
      return false;

    status.set_zero_dim_univ();
    if (!status.OK() || !status.test_zero_dim_univ())
      return false;
    status.reset_zero_dim_univ();
    return status.OK() && status.test_empty()
      && !status.test_strongly_closed();
  }
};

} // namespace Parma_Polyhedra_Library

namespace {

/*!
  \brief Check private octagonal status checker enforces empty exclusivity.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001619
  @verifies PPL-SPEC-001618
*/
bool
private_octagonal_status_checker_enforces_empty_exclusivity() {
  return Octagonal_Shape_Status_Test_Access::exhaustive_invariants<TOctagonal_Shape>();
}


/*!
  \brief Check private octagonal status tests conjunctions of legal flags.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001619
  @verifies PPL-SPEC-001618
*/
bool
private_octagonal_status_tests_conjunctions_of_legal_flags() {
  return Octagonal_Shape_Status_Test_Access::conjunctions<TOctagonal_Shape>();
}

/*!
  \brief Check private octagonal status zero dimensional reset preserves
  other states.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001619
  @verifies PPL-SPEC-001618
*/
bool
private_octagonal_status_zero_dimensional_reset_preserves_other_states() {
  return Octagonal_Shape_Status_Test_Access
    ::reset_zero_dimensional_universe<TOctagonal_Shape>();
}


/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001228
*/
const char* my_file = "ascii_dump_load1.dat";

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001228
*/
bool
roundtrip_difference_octagon_dump() {

  nout << "roundtrip_difference_octagon_dump()" << endl;

  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(A - B >= 2);
  oc1.add_constraint(B >= 0);

  std::fstream f;
  open(f, my_file, std::ios_base::out);
  oc1.ascii_dump(f);
  close(f);

  open(f, my_file, std::ios_base::in);
  TOctagonal_Shape oc2;
  oc2.ascii_load(f);
  close(f);

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  bool ok = (oc1 == oc2);

  return ok;
}

/*!
  @verifies PPL-SPEC-001228
*/
bool
reject_corrupted_dump_header() {

  nout << "reject_corrupted_dump_header()" << endl;

  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(A - B >= 0);

  std::fstream f;
  open(f, my_file, std::ios_base::out);
  oc1.ascii_dump(f);
  f.seekp(0);
  f << "A";
  close(f);

  open(f, my_file, std::ios_base::in);
  TOctagonal_Shape oc2;
  bool ok = !oc2.ascii_load(f);
  close(f);

  return ok;
}

/*!
  @verifies PPL-SPEC-001228
*/
bool
reject_corrupted_empty_status_token() {

  nout << "reject_corrupted_empty_status_token()" << endl;

  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 0);
  oc.add_constraint(B >= 0);

  std::fstream f;
  open(f, my_file, std::ios_base::out);
  oc.ascii_dump(f);
  close(f);

  open(f, my_file, std::ios_base::in | std::ios_base::out);
  std::string str;
  do
    f >> str;
  while (str != "-EM");
  f.seekp(0, std::ios_base::cur);
  f << " A";
  close(f);

  open(f, my_file, std::ios_base::in);
  TOctagonal_Shape oc2;
  bool ok = !oc2.ascii_load(f);
  close(f);

  return ok;
}

/*!
  @verifies PPL-SPEC-001228
*/
bool
reject_corrupted_zero_dimension_status_token() {

  nout << "reject_corrupted_zero_dimension_status_token()" << endl;

  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 0);
  oc.add_constraint(B >= 1);

  std::fstream f;
  open(f, my_file, std::ios_base::out);
  oc.ascii_dump(f);
  close(f);

  open(f, my_file, std::ios_base::in | std::ios_base::out);
  std::string str;
  do
    f >> str;
  while(str != "+ZE");
  f.seekp(0, std::ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, std::ios_base::in);
  TOctagonal_Shape oc2;
  bool ok = !oc2.ascii_load(f);
  close(f);

  return ok;
}

/*!
  @verifies PPL-SPEC-001228
*/
bool
reject_corrupted_strong_closure_token() {

 nout << "reject_corrupted_strong_closure_token()" << endl;

  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 0);
  oc.add_constraint(B >= 2);

  std::fstream f;
  open(f, my_file, std::ios_base::out);
  oc.ascii_dump(f);
  close(f);

  open(f, my_file, std::ios_base::in | std::ios_base::out);
  std::string str;
  do
    f >> str;
  while(str != "-SC");
  f.seekp(0, std::ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, std::ios_base::in);
  TOctagonal_Shape oc2;
  bool ok = !oc2.ascii_load(f);
  close(f);

  return ok;
}

/*!
  @verifies PPL-SPEC-001228
*/
bool
reject_malformed_infinite_matrix_entry() {

  nout << "reject_malformed_infinite_matrix_entry()" << endl;

  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 0);
  oc.add_constraint(B >= 3);

  std::fstream f;
  open(f, my_file, std::ios_base::out);
  oc.ascii_dump(f);
  close(f);

  open(f, my_file, std::ios_base::in | std::ios_base::out);
  std::string str;
  do
    f >> str;
  while(str != "+inf");
  f.seekp(0, std::ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, std::ios_base::in);
  TOctagonal_Shape oc2;
  bool ok = !oc2.ascii_load(f);
  close(f);

  return ok;
}

/*!
  @verifies PPL-SPEC-001228
*/
bool
reject_extra_matrix_payload_after_infinity() {

  nout << "reject_extra_matrix_payload_after_infinity()" << endl;

  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 0);
  oc.add_constraint(B >= 3);

  std::fstream f;
  open(f, my_file, std::ios_base::out);
  oc.ascii_dump(f);
  close(f);

  open(f, my_file, std::ios_base::in | std::ios_base::out);
  std::string str;
  do
    f >> str;
  while(str != "+inf");
  do
    f >> str;
  while(str != "+inf");
  f.seekp(0, std::ios_base::cur);
  f << " 3 ";
  close(f);

  open(f, my_file, std::ios_base::in);
  TOctagonal_Shape oc2;
  bool ok = !oc2.ascii_load(f);
  close(f);

  return ok;
}

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001228
*/
bool
roundtrip_zero_dimensional_empty_octagon() {

  nout << "roundtrip_zero_dimensional_empty_octagon()" << endl;

  TOctagonal_Shape oc1(0, EMPTY);

  std::fstream f;
  open(f, my_file, std::ios_base::out);
  oc1.ascii_dump(f);
  close(f);

  open(f, my_file, std::ios_base::in);
  TOctagonal_Shape oc2;
  oc2.ascii_load(f);
  close(f);

  bool ok = (oc1 == oc2);

  return ok;
}

/*!
  @verifies PPL-SPEC-001228
*/
bool
reject_malformed_space_dimension_token() {

  nout << "reject_malformed_space_dimension_token()" << endl;

  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 0);
  oc.add_constraint(B >= 0);

  std::fstream f;
  open(f, my_file, std::ios_base::out);
  oc.ascii_dump(f);
  close(f);

  open(f, my_file, std::ios_base::in | std::ios_base::out);
  std::string str;
  do
    f >> str;
  while (str != "space_dim");
  f.seekp(0, std::ios_base::cur);
  f << " A";
  close(f);

  open(f, my_file, std::ios_base::in);
  TOctagonal_Shape oc2;
  bool ok = !oc2.ascii_load(f);
  close(f);

  return ok;
}


/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001228
*/
bool
roundtrip_signed_fractional_singletons() {
  typedef TOctagonal_Shape::coefficient_type N;
  const Variable A(0), B(1);
  struct Example {
    long numerator;
    unsigned long denominator;
  };
  const Example examples[] = {
    {-1, 16}, {-1, 67108864}, {-17, 1}, {0, 1}, {17, 1}
  };
  bool ok = true;
  for (const auto& example : examples) {
    // Integral coefficient types cannot represent the fractional fixtures.
    if (std::numeric_limits<N>::is_integer && example.denominator != 1)
      continue;
    if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
      const mpz_class limit = (mpz_class(1)
        << std::numeric_limits<Coefficient>::digits) - 1;
      if (mpz_class(example.denominator) > limit)
        continue;
    }
    const Coefficient numerator(example.numerator);
    const Coefficient denominator(example.denominator);
    Constraint_System input;
    input.insert(denominator*A == numerator);
    input.insert(B == 0);
    const C_Polyhedron expected(input);
    TOctagonal_Shape original(input);
    if (original.is_empty() || C_Polyhedron(original.constraints()) != expected)
      return false;
    std::stringstream stream;
    original.ascii_dump(stream);
    TOctagonal_Shape loaded;
    const bool parsed = loaded.ascii_load(stream);
    const bool exact = parsed && !loaded.is_empty()
      && C_Polyhedron(loaded.constraints()) == expected && loaded.OK();
    nout << "point coordinate=" << numerator << '/' << denominator
         << ", parsed=" << parsed << ", exact=" << exact << '\n';
    ok = exact && ok;
  }
  return ok;
}


/*!
  @verifies PPL-SPEC-001228
*/
TOctagonal_Shape
shape_with_record_status(unsigned state, int coordinate) {
  TOctagonal_Shape value(2, state == 1 ? EMPTY : UNIVERSE);
  if (state != 1) {
    value.add_constraint(Variable(0) == coordinate);
    value.add_constraint(Variable(1) == 0);
    if (state == 2)
      (void) value.is_empty();
  }
  return value;
}

// Derive each malformed prefix from a complete dump written by the public
// API. A failed receiver is replaced as a whole before any geometric use;
// no unchanged-state or invariant guarantee is assumed for a partial record.
/*! @verifies PPL-SPEC-001228 Checks status-word rejection from every valid
    entry status, then whole-object restoration before any geometric reuse. */
bool
octagonal_status_records_reject_each_missing_or_malformed_required_word() {
  const std::array<const char*, 3> names = {{"ZE", "EM", "SC"}};
  const Variable A(0), B(1);
  for (unsigned scenario = 0; scenario != 5; ++scenario) {
    const dimension_type dimension = scenario < 2 ? 0 : 2;
    const bool empty = scenario == 1 || scenario == 2;
    TOctagonal_Shape source(dimension, empty ? EMPTY : UNIVERSE);
    C_Polyhedron expected(dimension, empty ? EMPTY : UNIVERSE);
    if (scenario == 4) {
      source.add_constraint(A >= -2);
      source.add_constraint(A <= 3);
      source.add_constraint(B == 1);
      expected.add_constraint(A >= -2);
      expected.add_constraint(A <= 3);
      expected.add_constraint(B == 1);
      (void) source.minimized_constraints();
    }
    std::ostringstream output;
    source.ascii_dump(output);
    const std::string complete = output.str();
    std::istringstream fields(complete);
    std::string header;
    dimension_type encoded_dimension;
    if (!(fields >> header >> encoded_dimension) || header != "space_dim"
        || encoded_dimension != dimension)
      return false;
    for (const char* name : names) {
      fields >> std::ws;
      const std::streamoff offset
        = static_cast<std::streamoff>(fields.tellg());
      std::string word;
      if (offset < 0 || !(fields >> word) || word.size() < 2
          || (word[0] != '+' && word[0] != '-') || word.substr(1) != name)
        return false;
      for (unsigned damage = 0; damage != 4; ++damage) {
        std::string malformed(complete);
        const std::size_t position = static_cast<std::size_t>(offset);
        if (damage == 0)
          malformed.resize(position);
        else if (damage == 1)
          malformed.replace(position, 1, "?");
        else if (damage == 2)
          malformed.replace(position + 1, word.size() - 1, "UNKNOWN_FIELD");
        else
          malformed.replace(position + word.size(), 0, "_SUFFIX");
        for (unsigned old_state = 0; old_state != 3; ++old_state) {
          TOctagonal_Shape rejected = shape_with_record_status(old_state, -2);
          std::istringstream input(malformed);
          if (rejected.ascii_load(input)) {
            nout << "scenario=" << scenario << " field=" << name
                 << " damage=" << damage << " old_state=" << old_state << '\n';
            return false;
          }
          rejected = TOctagonal_Shape(0, UNIVERSE);
          if (!rejected.OK() || rejected.space_dimension() != 0
              || rejected.is_empty())
            return false;
          std::istringstream restored(complete);
          if (!rejected.ascii_load(restored) || !rejected.OK()
              || C_Polyhedron(rejected.constraints()) != expected)
            return false;
        }
      }
    }
    TOctagonal_Shape recovered;
    std::istringstream input(complete + " FRAME_END");
    std::string frame;
    if (!recovered.ascii_load(input) || !(input >> frame)
        || frame != "FRAME_END" || !recovered.OK()
        || recovered.space_dimension() != dimension
        || C_Polyhedron(recovered.constraints()) != expected
        || !source.OK() || C_Polyhedron(source.constraints()) != expected)
      return false;
  }
  return true;
}


/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001228
  @verifies PPL-SPEC-001229
*/
std::string
in_memory_record(const TOctagonal_Shape& value) {
  std::ostringstream output;
  value.ascii_dump(output);
  return output.str();
}

/*! Complete producer records replace every valid receiver status, including
    a closed nonempty source loaded into an empty receiver.
    @verifies PPL-SPEC-001228
*/
bool
octagonal_records_replace_all_valid_entry_statuses() {
  const Variable A(0), B(1);
  for (unsigned new_state = 0; new_state != 3; ++new_state) {
    const TOctagonal_Shape source = shape_with_record_status(new_state, 7);
    const std::string complete = in_memory_record(source);
    std::istringstream words(complete);
    std::string header, ze, em, sc;
    dimension_type dimension;
    if (!(words >> header >> dimension >> ze >> em >> sc)
        || header != "space_dim" || dimension != 2
        || ze != (new_state == 0 ? "+ZE" : "-ZE")
        || em != (new_state == 1 ? "+EM" : "-EM")
        || sc != (new_state == 2 ? "+SC" : "-SC")) {
      nout << "producer state=" << new_state << " words=" << ze << ' '
           << em << ' ' << sc << '\n';
      return false;
    }
    C_Polyhedron expected(2, new_state == 1 ? EMPTY : UNIVERSE);
    if (new_state != 1) {
      expected.add_constraint(A == 7);
      expected.add_constraint(B == 0);
    }
    for (unsigned old_state = 0; old_state != 3; ++old_state) {
      TOctagonal_Shape value = shape_with_record_status(old_state, -2);
      std::istringstream input(complete + " FRAME_END");
      std::string frame;
      if (!value.ascii_load(input) || in_memory_record(value) != complete
          || !value.OK() || !(input >> frame) || frame != "FRAME_END"
          || value.space_dimension() != 2
          || C_Polyhedron(value.constraints()) != expected
          || in_memory_record(source) != complete) {
        nout << "replacement old_state=" << old_state
             << " new_state=" << new_state << '\n';
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001228
  @verifies PPL-SPEC-001229
*/
std::string
record_with_outer_dimension(const std::string& complete,
                            dimension_type inner, dimension_type outer) {
  const std::string prefix = "space_dim " + std::to_string(inner);
  if (complete.compare(0, prefix.size(), prefix) != 0)
    throw std::logic_error("Unexpected octagonal record header.");
  std::string malformed(complete);
  malformed.replace(0, prefix.size(), "space_dim " + std::to_string(outer));
  return malformed;
}

/*! Complete records with conflicting ambient dimensions are rejected, and
    their complete but inconsistent metadata fails the invariant check.
    @verifies PPL-SPEC-001228
    @verifies PPL-SPEC-001229
*/
bool
octagonal_records_reject_each_inconsistent_ambient_dimension() {
  for (dimension_type inner : {0U, 1U, 2U})
    for (dimension_type outer : {0U, 1U, 2U}) {
      if (inner == outer)
        continue;
      for (const Degenerate_Element kind : {EMPTY, UNIVERSE}) {
        const TOctagonal_Shape source(inner, kind);
        const std::string complete = in_memory_record(source);
        const std::string malformed
          = record_with_outer_dimension(complete, inner, outer);
        // Only inspection and destruction follow this failed load. No
        // geometric operation relies on the partially replaced receiver.
        TOctagonal_Shape rejected(2);
        std::istringstream input(malformed);
        if (rejected.ascii_load(input) || rejected.OK()
            || in_memory_record(source) != complete)
          return false;
      }
    }
  return true;
}

/*! Whole-object replacement restores a rejected receiver before value use.
    @verifies PPL-SPEC-001228
    @verifies PPL-SPEC-001229
*/
bool
octagonal_rejected_dimension_records_allow_complete_replacement() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(A >= -1);
  cs.insert(A <= 2);
  cs.insert(B == 0);
  const TOctagonal_Shape final_value(cs);
  const std::string final_record = in_memory_record(final_value);
  const C_Polyhedron expected(cs);
  const TOctagonal_Shape zero(0, UNIVERSE);
  for (dimension_type inner : {0U, 1U, 2U})
    for (dimension_type outer : {0U, 1U, 2U}) {
      if (inner == outer)
        continue;
      for (const Degenerate_Element kind : {EMPTY, UNIVERSE}) {
        const TOctagonal_Shape source(inner, kind);
        const std::string malformed = record_with_outer_dimension(
          in_memory_record(source), inner, outer);
        TOctagonal_Shape replaced(2);
        std::istringstream input(malformed);
        if (replaced.ascii_load(input) || replaced.OK())
          return false;
        replaced = zero;
        if (!replaced.OK() || replaced.space_dimension() != 0
            || replaced.is_empty())
          return false;
        std::istringstream final_input(final_record);
        if (!replaced.ascii_load(final_input) || !replaced.OK()
            || replaced.space_dimension() != 2
            || C_Polyhedron(replaced.constraints()) != expected)
          return false;
      }
    }
  return true;
}

/*! Empty, universal, cold and closed records preserve their real sets and
    leave the following stream frame available to the caller.
    @verifies PPL-SPEC-001227
    @verifies PPL-SPEC-001228
    @verifies PPL-SPEC-001229
*/
bool
octagonal_matching_dimension_records_roundtrip() {
  const Variable A(0), B(1);
  for (dimension_type dimension : {0U, 1U, 2U})
    for (unsigned scenario = 0; scenario != 4; ++scenario) {
      if (dimension == 0 && scenario >= 2)
        continue;
      const Degenerate_Element kind = scenario == 0 ? EMPTY : UNIVERSE;
      TOctagonal_Shape original(dimension, kind);
      C_Polyhedron expected(dimension, kind);
      if (scenario >= 2) {
        original.add_constraint(A >= -1);
        original.add_constraint(A <= 2);
        expected.add_constraint(A >= -1);
        expected.add_constraint(A <= 2);
        if (dimension == 2) {
          original.add_constraint(B == 0);
          expected.add_constraint(B == 0);
        }
        if (scenario == 3)
          (void) original.is_empty();
      }
      const std::string complete = in_memory_record(original);
      TOctagonal_Shape loaded;
      std::istringstream input(complete + " FRAME_END");
      std::string frame;
      if (!loaded.ascii_load(input) || !(input >> frame)
          || frame != "FRAME_END" || !loaded.OK()
          || loaded.space_dimension() != dimension
          || C_Polyhedron(loaded.constraints()) != expected
          || in_memory_record(original) != complete)
        return false;
    }
  return true;
}


/*! @verifies PPL-SPEC-001228 */
bool
octagonal_records_reject_unsupported_dimensions() {

  for (const std::string& incomplete : {std::string(), std::string("space_dim")}) {
    TOctagonal_Shape value(1, EMPTY);
    std::istringstream input(incomplete);
    if (value.ascii_load(input)) {
      return false;
    }
    value = TOctagonal_Shape(0, UNIVERSE);
    if (!value.OK() || !value.is_universe()) {
      return false;
    }
  }
  const dimension_type high
    = dimension_type(1) << (std::numeric_limits<dimension_type>::digits - 1);
  for (dimension_type small : {dimension_type(0), dimension_type(1),
                               dimension_type(3)}) {
    const TOctagonal_Shape original(small, EMPTY);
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
    TOctagonal_Shape value(2);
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
  for (dimension_type unsupported : {TOctagonal_Shape::max_space_dimension() + 1,
                                     not_a_dimension()}) {
    TOctagonal_Shape value;
    std::istringstream input("space_dim " + std::to_string(unsupported));
    if (value.ascii_load(input)) {
      return false;
    }
    value = TOctagonal_Shape(1, UNIVERSE);
    std::ostringstream output;
    value.ascii_dump(output);
    TOctagonal_Shape restored;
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


/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001228
*/
template <typename Bound>
bool
octagonal_records_reject_unsupported_matrix_extents_type() {
  using Shape = Octagonal_Shape<Bound>;
  for (dimension_type small : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Shape source(small, kind);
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
      Shape target(2, UNIVERSE);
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
octagonal_records_reject_unsupported_matrix_extents() {
  bool ok = octagonal_records_reject_unsupported_matrix_extents_type<mpq_class>()
    && octagonal_records_reject_unsupported_matrix_extents_type<long long>();
#if PPL_SUPPORTED_DOUBLE
  ok = octagonal_records_reject_unsupported_matrix_extents_type<double>() && ok;
#endif
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(octagonal_records_replace_all_valid_entry_statuses);
  DO_TEST(octagonal_records_reject_each_inconsistent_ambient_dimension);
  DO_TEST(octagonal_rejected_dimension_records_allow_complete_replacement);
  DO_TEST(octagonal_matching_dimension_records_roundtrip);
  DO_TEST(private_octagonal_status_checker_enforces_empty_exclusivity);
  DO_TEST(octagonal_status_records_reject_each_missing_or_malformed_required_word);
  DO_TEST(roundtrip_difference_octagon_dump);
  DO_TEST(reject_corrupted_dump_header);
  DO_TEST(reject_corrupted_empty_status_token);
  DO_TEST(reject_corrupted_zero_dimension_status_token);
  DO_TEST(reject_corrupted_strong_closure_token);
  DO_TEST(reject_malformed_infinite_matrix_entry);
  DO_TEST(reject_extra_matrix_payload_after_infinity);
  DO_TEST(roundtrip_zero_dimensional_empty_octagon);
  DO_TEST(reject_malformed_space_dimension_token);
  DO_TEST(roundtrip_signed_fractional_singletons);
  DO_TEST(private_octagonal_status_tests_conjunctions_of_legal_flags);
  DO_TEST(private_octagonal_status_zero_dimensional_reset_preserves_other_states);
  DO_TEST(octagonal_records_reject_unsupported_dimensions);
  DO_TEST(octagonal_records_reject_unsupported_matrix_extents);
END_MAIN
