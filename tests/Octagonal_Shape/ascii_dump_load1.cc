/* Test Octagonal_Shape::ascii_dump() and Octagonal_Shape::ascii_load().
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

#include "files.hh"
#include <string>
#include <fstream>

namespace Parma_Polyhedra_Library {

struct Octagonal_Shape_Status_Test_Access {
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

bool
private_octagonal_status_tests_conjunctions_of_legal_flags() {
  return Octagonal_Shape_Status_Test_Access::conjunctions<TOctagonal_Shape>();
}

bool
private_octagonal_status_zero_dimensional_reset_preserves_other_states() {
  return Octagonal_Shape_Status_Test_Access
    ::reset_zero_dimensional_universe<TOctagonal_Shape>();
}


const char* my_file = "ascii_dump_load1.dat";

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

} // namespace

BEGIN_MAIN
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
END_MAIN
