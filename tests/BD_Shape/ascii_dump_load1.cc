/* Test BD_Shape::ascii_dump() and BD_Shape::ascii_load().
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
#include "rationalreference.hh"
#include <array>
#include <initializer_list>
#include <vector>
#include <sstream>

#include "files.hh"
#include <string>
#include <fstream>

using std::string;
using std::fstream;
using std::ios_base;

namespace Parma_Polyhedra_Library {

/*!
  @verifies PPL-SPEC-001141
*/
struct BD_Shape_Status_Test_Access {
  /*!
    @verifies PPL-SPEC-001141
  */
  template <typename Shape>
  static bool exhaustive_invariants() {
    typedef typename Shape::Status Status;
    unsigned accepted = 0;
    for (unsigned conjunction = 0; conjunction != 8; ++conjunction) {
      const bool empty = conjunction & 1;
      const bool closed = conjunction & 2;
      const bool reduced = conjunction & 4;
      const bool expected = !(empty && (closed || reduced))
        && (!reduced || closed);
      Status status;
      if (empty)
        status.set_empty();
      if (closed)
        status.set_shortest_path_closed();
      // The ordinary setter requires closure in debug builds. This test uses
      // the existing friend only to check the predicate on the illegal state;
      // no such Status is installed in a shape or passed to a domain loader.
      if (reduced)
        status.set(Status::SHORTEST_PATH_REDUCED);
      std::ostringstream diagnostic;
      bool actual;
      {
        struct Restore {
          std::streambuf* previous;
          ~Restore() { std::cerr.rdbuf(previous); }
        } restore = {std::cerr.rdbuf(diagnostic.rdbuf())};
        actual = status.OK();
      }
      const char* const message = empty && (closed || reduced)
        ? "The empty flag is incompatible with any other one.\n"
        : "The shortest-path reduction flag should also imply the closure flag.\n";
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
    return accepted == 4;
  }

  /*!
    @verifies PPL-SPEC-001141
  */
  template <typename Shape>
  static bool conjunctions() {
    typedef typename Shape::Status Status;
    typedef typename Status::flags_t flags_t;
    const std::array<flags_t, 8> masks = {{
      0, Status::EMPTY, Status::SHORTEST_PATH_CLOSED,
      Status::SHORTEST_PATH_REDUCED,
      Status::EMPTY | Status::SHORTEST_PATH_CLOSED,
      Status::EMPTY | Status::SHORTEST_PATH_REDUCED,
      Status::SHORTEST_PATH_CLOSED | Status::SHORTEST_PATH_REDUCED,
      Status::EMPTY | Status::SHORTEST_PATH_CLOSED
        | Status::SHORTEST_PATH_REDUCED
    }};
    // A zero mask requests the empty conjunction, not zero-dimensionality.
    const std::array<std::array<bool, 8>, 4> expected = {{
      {{true, false, false, false, false, false, false, false}},
      {{true, true,  false, false, false, false, false, false}},
      {{true, false, true,  false, false, false, false, false}},
      {{true, false, true,  true,  false, false, true,  false}}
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
      else if (state >= 2) {
        status.set_shortest_path_closed();
        if (!status.OK())
          return false;
        if (state == 3) {
          status.set_shortest_path_reduced();
          if (!status.OK())
            return false;
        }
      }
      for (std::size_t query = 0; query != masks.size(); ++query) {
        if (status.test_all(masks.at(query)) != expected.at(state).at(query))
          return false;
      }
    }
    return true;
  }

  /*!
    @verifies PPL-SPEC-001141
  */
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
    status.set_shortest_path_closed();
    if (!status.OK())
      return false;
    const typename Status::flags_t closed_flags = status.flags;
    status.reset_zero_dim_univ();
    if (!status.OK() || status.flags != closed_flags
        || !status.test_shortest_path_closed() || status.test_empty())
      return false;

    status.set_shortest_path_reduced();
    if (!status.OK())
      return false;
    const typename Status::flags_t reduced_flags = status.flags;
    status.reset_zero_dim_univ();
    if (!status.OK() || status.flags != reduced_flags
        || !status.test_shortest_path_closed()
        || !status.test_shortest_path_reduced() || status.test_empty())
      return false;

    status.set_zero_dim_univ();
    if (!status.OK() || !status.test_zero_dim_univ())
      return false;
    status.reset_zero_dim_univ();
    return status.OK() && status.test_empty()
      && !status.test_shortest_path_closed()
      && !status.test_shortest_path_reduced();
  }
};

} // namespace Parma_Polyhedra_Library

namespace {

/*! @verifies PPL-SPEC-001141 Checks the status-component invariant used by the shape invariant query. */
bool
private_bd_status_checker_enforces_exclusivity_and_reduction_implication() {
  return BD_Shape_Status_Test_Access::exhaustive_invariants<TBD_Shape>();
}


/*! @verifies PPL-SPEC-001141 Checks legal status combinations accepted by the invariant prerequisite. */
bool
private_bd_status_tests_conjunctions_of_legal_flags() {
  return BD_Shape_Status_Test_Access::conjunctions<TBD_Shape>();
}

/*! @verifies PPL-SPEC-001141 Checks that valid status transitions preserve the invariant prerequisite. */
bool
private_bd_status_zero_dimensional_reset_preserves_other_states() {
  return BD_Shape_Status_Test_Access
    ::reset_zero_dimensional_universe<TBD_Shape>();
}


/*!
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
*/
const char* my_file = "ascii_dump_load1.dat";

/*! @verifies PPL-SPEC-001139 Checks rejection of a corrupted status word. */
bool
reject_corrupted_empty_status_token() {

  nout << "reject_corrupted_empty_status_token()" << endl;

  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  bds1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "-EM");
  f.seekp(0, ios_base::cur);
  f << " A";
  close(f);

  open(f, my_file, ios_base::in);
  TBD_Shape bds2;
  bool ok = !bds2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001139 Checks rejection of a corrupted zero-dimension status word. */
bool
reject_corrupted_zero_dimension_status_token() {

  nout << "reject_corrupted_zero_dimension_status_token()" << endl;

  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(B >= 1);

  fstream f;
  open(f, my_file, ios_base::out);
  bds1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "+ZE");
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  TBD_Shape bds2;
  bool ok = !bds2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001139 Checks rejection of a corrupted closure status word. */
bool
reject_corrupted_shortest_path_status_token() {

  nout << "reject_corrupted_shortest_path_status_token()" << endl;

  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(B >= 2);

  fstream f;
  open(f, my_file, ios_base::out);
  bds1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "-SPC");
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  TBD_Shape bds2;
  bool ok = !bds2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001139 Checks rejection of a malformed numeric matrix token. */
bool
reject_malformed_infinite_matrix_entry() {

  nout << "reject_malformed_infinite_matrix_entry()" << endl;

  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(B >= 3);

  fstream f;
  open(f, my_file, ios_base::out);
  bds1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "+inf");
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  TBD_Shape bds2;
  bool ok = !bds2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001139 Checks rejection of malformed component framing. */
bool
reject_extra_matrix_payload_after_infinity() {

  nout << "reject_extra_matrix_payload_after_infinity()" << endl;

  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(B >= 3);

  fstream f;
  open(f, my_file, ios_base::out);
  bds1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "+inf");
  do
    f >> str;
  while (str != "+inf");
  f.seekp(0, ios_base::cur);
  f << " 3 ";
  close(f);

  open(f, my_file, ios_base::in);
  TBD_Shape bds2;
  bool ok = !bds2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001138
    @verifies PPL-SPEC-001139 Checks mathematical round-trip of a difference-shape producer record. */
bool
roundtrip_difference_shape_dump() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(3);
  bds1.add_constraint(A - B >= 2);
  bds1.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  bds1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  TBD_Shape bds2;
  bds2.ascii_load(f);
  close(f);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bool ok = (bds1 == bds2);

  return ok;
}


/*! @verifies PPL-SPEC-001138
    @verifies PPL-SPEC-001139 Checks that obsolete reduction records are not
    dumped, so that dump and load reproduce the same text. */
bool
obsolete_reduction_record_is_not_dumped() {
  Variable A(0);
  Variable B(1);
  typedef TBD_Shape::coefficient_type N;
  const bool rounded = !std::numeric_limits<N>::is_exact
    || std::numeric_limits<N>::is_bounded;
  bool ok = true;
  for (int k = 0; k < 3; ++k) {
    TBD_Shape x(2);
    x.add_constraint(A - B <= 3);
    x.add_constraint(B <= 2);
    x.add_constraint(A >= -5);
    (void) x.minimized_constraints();
    if (k == 1) {
      // Invalidates the reduction record without discarding its matrix.
      x.add_constraint(A <= 4);
    }
    if (k == 2) {
      x.add_constraint(A - B >= 4);
      (void) x.is_empty();
    }
    // Take every dump before comparing: comparisons close the operands.
    std::stringstream s1;
    x.ascii_dump(s1);
    const std::string d1 = s1.str();
    TBD_Shape y(1);
    std::istringstream i1(d1);
    const bool loaded_y = y.ascii_load(i1);
    std::ostringstream s2;
    y.ascii_dump(s2);
    const std::string d2 = s2.str();
    TBD_Shape z(3);
    std::istringstream i2(d2);
    const bool loaded_z = z.ascii_load(i2);
    std::ostringstream s3;
    z.ascii_dump(s3);
    const std::string d3 = s3.str();
    if (!loaded_y || !loaded_z || !y.OK() || !z.OK() || !(x == y) || !(x == z)) {
      nout << "Round trip " << k << " failed." << endl;
      ok = false;
    }
    // Rounded profiles discard a current reduction record when loading:
    // the text is stable after that first load.
    if (d3 != d2 || (!rounded && d2 != d1) || (k != 0 && d2 != d1)) {
      nout << "Round trip " << k << " changed the text:\n" << d1
           << "---\n" << d2 << "---\n" << d3 << endl;
      ok = false;
    }
  }
  return ok;
}

/*! @verifies PPL-SPEC-001138
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001141 Checks producer records, selected cache repair and valid continued use. */
bool
loaded_large_equality_chain_recomputes_reduction_cache() {
  typedef TBD_Shape::coefficient_type N;
  const Variable A(0), B(1), C(2);
  mpz_class large = 4, small = 1;
  if (!std::numeric_limits<N>::is_exact) {
    large = 1;
    large <<= std::numeric_limits<N>::digits;
  }
  else if (std::numeric_limits<N>::is_bounded) {
    large = 1;
    large <<= std::numeric_limits<N>::digits - 1;
    small = large;
  }
  for (int sign : {-1, 1}) {
    Rational_Reference::Polyhedron expected(3);
    expected.add_bound(A-C, EQUAL, sign*large);
    expected.add_bound(C-B, EQUAL, sign*small);
    auto original = expected.bd_shape<TBD_Shape::coefficient_type_base>();
    if (!Rational_Reference::constraint_export_matches(
          original, expected, true, true)) return false;
    std::stringstream stream;
    original.ascii_dump(stream);
    TBD_Shape loaded;
    if (!loaded.ascii_load(stream) || !loaded.OK())
      return false;
    // A serialized reduction mask is only a cache. Loading must preserve
    // the native shape, and subsequent exports must recompute it safely.
    if (!Rational_Reference::constraint_export_matches(loaded, expected, false)
        || !Rational_Reference::constraint_export_matches(loaded, expected, true)
        || !Rational_Reference::constraint_export_matches(loaded, expected, true)
        || Rational_Reference::Polyhedron(loaded) != expected || !loaded.OK())
      return false;
  }
  return true;
}


// Checked coefficients already verify the range exception through
// constraint_export_matches(). Native coefficients need a representable
// numerator and denominator before we can demand a faithful export.
/*! @verifies PPL-SPEC-001141 */
bool
fixture_can_export_bound(const mpq_class& bound) {
#if defined(PPL_NATIVE_INTEGERS)
  const mpz_class minimum = Rational_Reference::C::integer(
    std::numeric_limits<Coefficient>::lowest());
  const mpz_class maximum = Rational_Reference::C::integer(
    std::numeric_limits<Coefficient>::max());
  return minimum <= bound.get_num() && bound.get_num() <= maximum
    && bound.get_den() <= maximum;
#else
  (void) bound;
  return true;
#endif
}


/*! @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001141 Checks native legacy cache repair and invariant-valid subsequent exports. */
bool
legacy_float_reduction_mask_preserves_essential_equality() {
#if PPL_SUPPORTED_FLOAT
  // Produced by BD_Shape<float>::minimized_constraints() and ascii_dump()
  // before native-edge reduction. The native matrix defines the chain,
  // but its legacy reduced mask discards an essential equality edge.
  std::istringstream stream(
    "-ZE -EM  +SPC +SPR \n"
    "4 \n"
    "+inf +inf +inf +inf \n"
    "+inf +inf 16777218 16777216 \n"
    "+inf -16777216 +inf -1 \n"
    "+inf -16777216 1 +inf \n"
    "\n"
    "4 x 4\n"
    "1 1 1 1 \n"
    "1 1 0 1 \n"
    "1 0 1 0 \n"
    "1 1 0 1 \n");
  BD_Shape<float> loaded;
  if (!loaded.ascii_load(stream) || !loaded.OK())
    return false;
  const Variable A(0), B(1), C(2);
  Rational_Reference::Polyhedron expected(3);
  expected.add_bound(A-C, EQUAL, mpq_class(-16777216));
  expected.add_constraint(C-B == -1);
  // The legacy matrix contains bounds up to 16,777,218.
  const bool can_export = fixture_can_export_bound(mpq_class(16777218));
  return Rational_Reference::Polyhedron(loaded) == expected
    && (!can_export
        || (Rational_Reference::constraint_export_matches(loaded, expected, false)
            && Rational_Reference::constraint_export_matches(loaded, expected, true)
            && Rational_Reference::constraint_export_matches(loaded, expected, true)))
    && loaded.OK();
#else
  return true;
#endif // PPL_SUPPORTED_FLOAT
}


/*!
  @verifies PPL-SPEC-001139
*/
template <typename T>
bool
check_legacy_empty_cache(const char* dump, const Rational_Reference::Polyhedron& input) {
  std::istringstream stream(dump);
  BD_Shape<T> loaded;
  if (!loaded.ascii_load(stream))
    return false;
  // A legacy +SPC flag says only that the rounded closure pass ran. It does
  // not certify feasibility of the native constraints stored in that dump.
  BD_Shape<T> projected(loaded);
  const bool empty = loaded.is_empty();
  const bool repeated = loaded.is_empty();
  const bool oracle_empty = input.is_empty();
  projected.remove_space_dimensions(Variables_Set(Variable(0)));
  nout << "legacy empty=" << empty << ", repeated=" << repeated
       << ", projected=" << projected.is_empty() << '\n';
  return oracle_empty && empty && repeated && projected.is_empty()
    && C_Polyhedron(loaded.constraints()).is_empty() && loaded.OK()
    && projected.OK();
}

/*! @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001141 Checks feasibility certification of legacy rounded records. */
bool
legacy_feasibility_cache_rechecks_negative_cycles() {
  // These are unmodified dumps produced through the public is_empty() and
  // ascii_dump() methods before exact feasibility certification was added.
  const Variable A(0), B(1), C(2), D(3);
  bool floating_ok = true;
#if PPL_SUPPORTED_FLOAT
  const mpz_class k = mpz_class(1) << 24;
  Rational_Reference::Polyhedron floating_input(4);
  floating_input.add_bound(C-A, LESS_OR_EQUAL, k);
  floating_input.add_constraint(B-C <= 1);
  floating_input.add_bound(D-B, LESS_OR_EQUAL, -k);
  floating_input.add_constraint(A-D <= -2);
  floating_ok = check_legacy_empty_cache<float>(
    "-ZE -EM  +SPC -SPR \n"
    "5 \n"
    "+inf +inf +inf +inf +inf \n"
    "+inf +inf 16777218 16777216 2 \n"
    "+inf -16777218 +inf -2 -16777216 \n"
    "+inf -16777216 1 +inf -16777215 \n"
    "+inf -2 16777216 16777214 +inf \n"
    "\n"
    "0 x 0\n", floating_input);
#endif // PPL_SUPPORTED_FLOAT

  Constraint_System bounded_input;
  bounded_input.insert(A-C <= 64);
  bounded_input.insert(C-B <= 64);
  bounded_input.insert(B-D <= -64);
  bounded_input.insert(D-A <= -65);
  const bool bounded_ok = check_legacy_empty_cache<int8_t>(
    "-ZE -EM  +SPC -SPR \n"
    "5 \n"
    "+inf +inf +inf +inf +inf \n"
    "+inf +inf -126 -62 -65 \n"
    "+inf +inf +inf 64 +inf \n"
    "+inf 64 -62 +inf -1 \n"
    "+inf +inf -64 0 +inf \n"
    "\n"
    "0 x 0\n", Rational_Reference::Polyhedron(bounded_input));
  return floating_ok && bounded_ok;
}


/*! @verifies PPL-SPEC-001138
    @verifies PPL-SPEC-001139 Checks signed exact fractional producer records. */
bool
roundtrip_signed_fractional_singletons() {
  typedef TBD_Shape::coefficient_type N;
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
    const mpz_class numerator(example.numerator);
    const mpz_class denominator(example.denominator);
    mpq_class coordinate(numerator, denominator);
    coordinate.canonicalize();
    Rational_Reference::Polyhedron expected(2);
    expected.add_bound(A, EQUAL, coordinate);
    expected.add_constraint(B == 0);
    auto original = expected.bd_shape<TBD_Shape::coefficient_type_base>();
    const bool can_export = fixture_can_export_bound(coordinate);
    if (original.is_empty() || Rational_Reference::Polyhedron(original) != expected
        || (can_export && !Rational_Reference::constraint_export_matches(
              original, expected, false)))
      return false;
    std::stringstream stream;
    original.ascii_dump(stream);
    TBD_Shape loaded;
    const bool parsed = loaded.ascii_load(stream);
    const bool exact = parsed && !loaded.is_empty()
      && Rational_Reference::Polyhedron(loaded) == expected
      && (!can_export
          || Rational_Reference::constraint_export_matches(loaded, expected, false))
      && loaded.OK();
    nout << "point coordinate=" << numerator << '/' << denominator
         << ", parsed=" << parsed << ", exact=" << exact << '\n';
    ok = exact && ok;
  }
  return ok;
}


// The final record is a bit matrix. Complete-token truncations within that
// record cannot describe the original complete dump; no failed receiver is
// queried, since ascii_load does not promise to preserve its old value.
/*! @verifies PPL-SPEC-001139 Checks truncated component rejection and replacement by a valid record. */
bool
truncated_redundancy_records_are_rejected_and_fresh_load_recovers() {
  const Variable A(0), B(1);
  Generator_System corners;
  corners.insert(point());
  corners.insert(point(2*A));
  corners.insert(point(B));
  corners.insert(point(2*A + B));
  const C_Polyhedron literal_rectangle(corners);
  for (const bool reduced : {false, true}) {
    TBD_Shape source(2);
    source.add_constraint(A >= 0);
    source.add_constraint(A <= 2);
    source.add_constraint(B >= 0);
    source.add_constraint(B <= 1);
    if (reduced)
      source.minimized_constraints();
    std::ostringstream output;
    source.ascii_dump(output);
    std::istringstream token_input(output.str());
    std::vector<std::string> tokens;
    std::string token;
    std::size_t matrix_separator = 0;
    while (token_input >> token) {
      if (token == "x") {
        if (matrix_separator != 0)
          return false;
        matrix_separator = tokens.size();
      }
      tokens.push_back(token);
    }
    if (matrix_separator == 0 || matrix_separator + 1 >= tokens.size())
      return false;
    std::string prefix;
    for (std::size_t count = 0; count < tokens.size(); ++count) {
      if (count >= matrix_separator - 1) {
        std::istringstream incomplete(prefix);
        TBD_Shape receiver;
        if (receiver.ascii_load(incomplete))
          return false;
      }
      prefix += tokens.at(count) + ' ';
    }
    std::istringstream complete(output.str() + "AFTER_DUMP");
    TBD_Shape recovered;
    std::string frame;
    if (!recovered.ascii_load(complete) || !(complete >> frame)
        || frame != "AFTER_DUMP" || !recovered.OK()
        || recovered.space_dimension() != 2
        || C_Polyhedron(recovered.constraints()) != literal_rectangle
        || !source.OK() || C_Polyhedron(source.constraints()) != literal_rectangle)
      return false;
  }
  return true;
}


// Derive each malformed prefix from a complete dump written by the public
// API. A failed receiver is only destroyed. The independently specified sets
// are checked with fresh receivers, so no post-failure guarantee is assumed.
/*! @verifies PPL-SPEC-001139 Checks every required status word and lexical rejection. */
bool
bd_status_records_reject_each_missing_or_malformed_required_word() {
  const std::array<const char*, 4> names = {{"ZE", "EM", "SPC", "SPR"}};
  const Variable A(0), B(1);
  for (unsigned scenario = 0; scenario != 5; ++scenario) {
    const dimension_type dimension = scenario < 2 ? 0 : 2;
    const bool empty = scenario == 1 || scenario == 2;
    TBD_Shape source(dimension, empty ? EMPTY : UNIVERSE);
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
        TBD_Shape rejected;
        std::istringstream input(malformed);
        if (rejected.ascii_load(input)) {
          nout << "scenario=" << scenario << " field=" << name
               << " damage=" << damage << '\n';
          return false;
        }
      }
    }
    TBD_Shape recovered;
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
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
*/
template <typename Bound>
bool
bd_records_reject_unsupported_matrix_extents_type() {
  using Shape = BD_Shape<Bound>;
  for (dimension_type small : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Shape source(small, kind);
      std::ostringstream output;
      source.ascii_dump(output);
      const std::string valid = output.str();
      const std::string::size_type first = valid.find('\n');
      const std::string::size_type inner = first + 1;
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

/*! @verifies PPL-SPEC-001139 Keep the outer representation valid and reject
 * an unsupported nested matrix extent; check complete reload and framing.
 */
bool
bd_records_reject_unsupported_matrix_extents() {
  bool ok = bd_records_reject_unsupported_matrix_extents_type<mpq_class>()
    && bd_records_reject_unsupported_matrix_extents_type<long long>();
#if PPL_SUPPORTED_DOUBLE
  ok = bd_records_reject_unsupported_matrix_extents_type<double>() && ok;
#endif
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(private_bd_status_checker_enforces_exclusivity_and_reduction_implication);
  DO_TEST(bd_status_records_reject_each_missing_or_malformed_required_word);
  DO_TEST(reject_corrupted_empty_status_token);
  DO_TEST(reject_corrupted_zero_dimension_status_token);
  DO_TEST(reject_corrupted_shortest_path_status_token);
  DO_TEST(reject_malformed_infinite_matrix_entry);
  DO_TEST(reject_extra_matrix_payload_after_infinity);
  DO_TEST(roundtrip_difference_shape_dump);
  DO_TEST(obsolete_reduction_record_is_not_dumped);
  DO_TEST(loaded_large_equality_chain_recomputes_reduction_cache);
  DO_TEST(legacy_float_reduction_mask_preserves_essential_equality);
  DO_TEST(legacy_feasibility_cache_rechecks_negative_cycles);
  DO_TEST(roundtrip_signed_fractional_singletons);
  DO_TEST(truncated_redundancy_records_are_rejected_and_fresh_load_recovers);
  DO_TEST(private_bd_status_tests_conjunctions_of_legal_flags);
  DO_TEST(private_bd_status_zero_dimensional_reset_preserves_other_states);
  DO_TEST(bd_records_reject_unsupported_matrix_extents);
END_MAIN
