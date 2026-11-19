/* Test Box::ascii_dump() and Box::ascii_load().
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
#include <vector>
#include <sstream>

#include "files.hh"
#include <string>
#include <fstream>

using std::string;
using std::fstream;
using std::ios_base;

namespace {

/*!
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
const char* my_file = "ascii_dump_load1.dat";

/*!
  @verifies PPL-SPEC-000971
*/
bool
find_token(std::istream& f, const char* token, const char* alternative = nullptr) {
  string str;
  while (f >> str)
    if (str == token || (alternative != nullptr && str == alternative))
      return true;
  return false;
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
reject_corrupted_emptiness_cache_token() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  box.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  // Refinement can leave the box certified nonempty: both states are valid.
  if (!find_token(f, "-EUP", "+EUP"))
    return false;
  f.seekp(0, ios_base::cur);
  f << " A";
  close(f);

  open(f, my_file, ios_base::in);
  TBox box2;
  bool ok = !box2.ascii_load(f);
  close(f);

  return ok;
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
reject_corrupted_empty_status_token() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(B >= 1);

  fstream f;
  open(f, my_file, ios_base::out);
  box.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  if (!find_token(f, "-EM"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  TBox box2;
  bool ok = !box2.ascii_load(f);
  close(f);

  return ok;
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
reject_corrupted_universe_status_token() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(B >= 2);

  fstream f;
  open(f, my_file, ios_base::out);
  box.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  if (!find_token(f, "-UN"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  TBox box2;
  bool ok = !box2.ascii_load(f);
  close(f);

  return ok;
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
reject_malformed_interval_lower_marker() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= -10);
  box.add_constraint(A <= 10);
  box.add_constraint(B >= 3);
  box.add_constraint(B <= 6);

  fstream f;
  open(f, my_file, ios_base::out);
  box.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  if (!find_token(f, "lower"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "Z(";
  close(f);

  open(f, my_file, ios_base::in);
  TBox box2;
  bool ok = !box2.ascii_load(f);
  close(f);

  return ok;
}

/*!
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
bool
roundtrip_nonempty_coordinate_bounds() {
  Variable A(0);
  Variable B(1);

  TBox box1(3);
  box1.add_constraint(A >= 2);
  box1.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  box1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  TBox box2;
  bool ok = box2.ascii_load(f);
  close(f);

  if (!ok) {
    nout << "ascii_load() failed" << endl;
    return false;
  }

  ok = (box1 == box2);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
bool
roundtrip_empty_concatenated_box() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(3*C == 5);
  TBox box1(cs);

  print_constraints(box1, "*** box1(cs) ***");

  TBox box1_copy(box1);

  box1.difference_assign(box1_copy);

  print_constraints(box1, "*** box1.difference_assign(box1_copy) ***");

  box1.concatenate_assign(box1_copy);

  print_constraints(box1, "*** box1.concatenate_assign(box1_copy) ***");

  nout << "box1.space_dimension() = " << box1.space_dimension() << endl;

  fstream f;
  open(f, my_file, ios_base::out);
  box1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  TBox box2;
  bool ok = box2.ascii_load(f);
  close(f);

  if (!ok) {
    nout << "ascii_load() failed" << endl;
    return false;
  }

  ok = (box1 == box2);

  nout << "box2.space_dimension() = " << box2.space_dimension() << endl;

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  return ok;
}

/*!
  \brief Check box record token search rejects truncated or missing input.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000971
*/
bool
fixture_token_search_stops_on_missing_or_truncated_input() {
  // A changed or truncated dump must fail the fixture instead of hanging.
  std::istringstream certified("+EUP -EM");
  std::istringstream uncertified("-EUP");
  std::istringstream missing("+EUP -EM -UN");
  std::istringstream truncated("+EU");
  std::istringstream empty;
  return find_token(certified, "-EUP", "+EUP")
    && find_token(uncertified, "-EUP", "+EUP")
    && !find_token(missing, "lower")
    && !find_token(truncated, "-EUP", "+EUP")
    && !find_token(empty, "lower");
}


/*!
  @verifies PPL-SPEC-000971
*/
std::string
current_box_codec_text(const TBox& box) {
  std::ostringstream output;
  box.ascii_dump(output);
  return output.str();
}

/*!
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
TBox
current_box_codec_source() {
  const Variable A(0), B(1);
  TBox box(3);
  box.add_constraint(2*A >= -3);
  box.add_constraint(2*A <= 5);
  box.add_constraint(B == 1);
  box.is_empty();
  return box;
}

/*!
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
TBox
current_box_codec_initialized_empty(dimension_type dim) {
  // Start with defined universe intervals; the false constraint makes their
  // contents irrelevant to the empty set without introducing dirty payloads.
  TBox box(dim);
  box.add_constraint(Linear_Expression(0) >= 1);
  return box;
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
box_rejects_codec_fragment(const std::string& text) {
  TBox destination;
  std::istringstream input(text);
  return !destination.ascii_load(input);
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
box_codec_fresh_roundtrips_initialized_states_and_dyadic_bounds() {
  std::vector<TBox> sources;
  for (dimension_type dim : {0U, 1U, 3U}) {
    sources.emplace_back(dim, UNIVERSE);
    sources.push_back(current_box_codec_initialized_empty(dim));
  }
  sources.push_back(current_box_codec_source());
  for (TBox& source : sources) {
    source.is_empty();
    TBox decoded;
    std::istringstream input(current_box_codec_text(source));
    if (!decoded.ascii_load(input) || !decoded.OK()
        || NNC_Polyhedron(decoded) != NNC_Polyhedron(source))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
box_codec_rejects_missing_and_unknown_space_dimension_fields() {
  const std::string text = current_box_codec_text(current_box_codec_source());
  const std::string marker("space_dim");
  const auto at = text.find(marker);
  if (at == std::string::npos
      || !box_rejects_codec_fragment(text.substr(0, at))
      || !box_rejects_codec_fragment(text.substr(0, at+marker.size())))
    return false;
  std::string malformed(text);
  malformed.replace(at, marker.size(), "unrecognized_dimension");
  if (!box_rejects_codec_fragment(malformed))
    return false;
  return box_rejects_codec_fragment(text.substr(0, at+marker.size())+" not_a_number");
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
box_codec_rejects_truncated_interval_endpoints() {
  const std::string text = current_box_codec_text(current_box_codec_source());
  for (const char* endpoint : {"lower", "upper"}) {
    const std::string marker(endpoint);
    const auto at = text.find(marker);
    if (at == std::string::npos
        || !box_rejects_codec_fragment(text.substr(0, at))
        || !box_rejects_codec_fragment(text.substr(0, at+marker.size())))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
bool
box_codec_fresh_records_leave_the_following_public_record() {
  const std::vector<TBox> sources = {
    current_box_codec_source(), TBox(0), current_box_codec_initialized_empty(2)
  };
  std::ostringstream records;
  for (const TBox& source : sources)
    source.ascii_dump(records);
  records << "END_OF_RECORDS";
  std::istringstream input(records.str());
  for (const TBox& source : sources) {
    TBox decoded;
    if (!decoded.ascii_load(input) || !decoded.OK()
        || NNC_Polyhedron(decoded) != NNC_Polyhedron(source))
      return false;
  }
  std::string trailer;
  return bool(input >> trailer) && trailer == "END_OF_RECORDS";
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
box_codec_rejects_each_incomplete_status_field() {
  const std::string text = current_box_codec_text(current_box_codec_source());
  std::istringstream fields(text);
  std::string field;
  for (unsigned i = 0; i != 3; ++i) {
    if (!(fields >> field))
      return false;
    const std::size_t at = text.find(field);
    if (at == std::string::npos
        || !box_rejects_codec_fragment(text.substr(0, at))
        || !box_rejects_codec_fragment(text.substr(0, at)+field.front()))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
box_codec_rejects_unsigned_or_unknown_status_fields() {
  const std::string text = current_box_codec_text(current_box_codec_source());
  std::istringstream fields(text);
  std::string field;
  for (unsigned i = 0; i != 3; ++i) {
    if (!(fields >> field))
      return false;
    const std::size_t at = text.find(field);
    if (at == std::string::npos)
      return false;
    for (const std::string& replacement :
         {field.substr(1), std::string("?UNKNOWN"), std::string("+UNKNOWN")}) {
      std::string malformed(text);
      malformed.replace(at, field.size(), replacement);
      if (!box_rejects_codec_fragment(malformed))
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
box_codec_restores_independent_closed_axes() {
  const Variable A(0), B(1);
  TBox source(3);
  source.add_constraint(A >= -2);
  source.add_constraint(A <= 3);
  source.add_constraint(B == 1);
  TBox decoded;
  std::istringstream input(current_box_codec_text(source));
  if (!decoded.ascii_load(input) || !decoded.OK())
    return false;
  NNC_Polyhedron expected(3);
  expected.add_constraint(A >= -2);
  expected.add_constraint(A <= 3);
  expected.add_constraint(B == 1);
  return NNC_Polyhedron(decoded) == expected;
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
box_codec_restores_one_sided_dyadic_axes() {
  const Variable A(0), B(1);
  TBox source(3);
  source.add_constraint(2*A >= -3);
  source.add_constraint(2*B <= 5);
  TBox decoded;
  std::istringstream input(current_box_codec_text(source));
  if (!decoded.ascii_load(input) || !decoded.OK())
    return false;
  // This is an independent oracle also for integral interval endpoints:
  // the selected box type determines its own sound boundary rounding.
  TBox a_axis(3), b_axis(3);
  a_axis.add_constraint(2*A >= -3);
  b_axis.add_constraint(2*B <= 5);
  NNC_Polyhedron expected(a_axis);
  expected.intersection_assign(NNC_Polyhedron(b_axis));
  return NNC_Polyhedron(decoded) == expected;
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
box_codec_loaded_axes_own_their_endpoint_storage() {
  const Variable A(0), B(1);
  TBox decoded;
  {
    TBox source(2);
    source.add_constraint(A >= -2);
    source.add_constraint(A <= 3);
    source.add_constraint(B == 1);
    std::istringstream input(current_box_codec_text(source));
    if (!decoded.ascii_load(input))
      return false;
    source.add_constraint(A <= 0);
  }
  decoded.affine_image(B, A+1);
  NNC_Polyhedron expected(2);
  expected.add_constraint(A >= -2);
  expected.add_constraint(A <= 3);
  expected.add_constraint(B >= -1);
  expected.add_constraint(B <= 4);
  return decoded.OK() && NNC_Polyhedron(decoded) == expected;
}

/*!
  @verifies PPL-SPEC-000971
*/
bool
box_codec_rejects_a_nonnumeric_later_endpoint() {
  const std::string text = current_box_codec_text(current_box_codec_source());
  const std::size_t first = text.find("upper");
  const std::size_t later = text.find("lower", first);
  if (first == std::string::npos || later == std::string::npos)
    return false;
  const std::size_t value = text.find_first_not_of(" \t\r\n", later+5);
  const std::size_t end = text.find_first_of(" \t\r\n", value);
  if (value == std::string::npos || end == std::string::npos)
    return false;
  std::string malformed(text);
  malformed.replace(value, end-value, "not_a_number");
  return box_rejects_codec_fragment(malformed);
}

} // namespace

BEGIN_MAIN
  DO_TEST(reject_corrupted_emptiness_cache_token);
  DO_TEST(reject_corrupted_empty_status_token);
  DO_TEST(reject_corrupted_universe_status_token);
  DO_TEST(reject_malformed_interval_lower_marker);
  DO_TEST(roundtrip_nonempty_coordinate_bounds);
  DO_TEST(roundtrip_empty_concatenated_box);
  DO_TEST(fixture_token_search_stops_on_missing_or_truncated_input);
  DO_TEST(box_codec_fresh_roundtrips_initialized_states_and_dyadic_bounds);
  DO_TEST(box_codec_rejects_missing_and_unknown_space_dimension_fields);
  DO_TEST(box_codec_rejects_truncated_interval_endpoints);
  DO_TEST(box_codec_fresh_records_leave_the_following_public_record);
  DO_TEST(box_codec_rejects_each_incomplete_status_field);
  DO_TEST(box_codec_rejects_unsigned_or_unknown_status_fields);
  DO_TEST(box_codec_restores_independent_closed_axes);
  DO_TEST(box_codec_restores_one_sided_dyadic_axes);
  DO_TEST(box_codec_loaded_axes_own_their_endpoint_storage);
  DO_TEST(box_codec_rejects_a_nonnumeric_later_endpoint);
END_MAIN
