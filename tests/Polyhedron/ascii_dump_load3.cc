/* Test Polyhedron::ascii_dump() and Polyhedron::ascii_load().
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
#include <vector>
#include <sstream>

#include "files.hh"
#include <string>
#include <fstream>

using std::string;
using std::fstream;
using std::ios_base;

namespace {

bool
test01() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A == 2);
  ph.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = ph2.ascii_load(f);
  close(f);

  return ok;
}

bool
test02() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A == 2);
  ph.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "=");
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

bool
test03() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(A == 2);
  ph1.add_constraint(B >= 0);

  Constraint_System cs = ph1.constraints();

  C_Polyhedron ph(6);
  ph.add_constraints(cs);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "=");
  f.seekp(-6, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

bool
test04() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "NECESSARILY_CLOSED");
  f.seekp(-2, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

bool
test05() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "x");
  f.seekp(1, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

bool
test06() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "(not_sorted)");
  f.seekp(-2, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

bool
test07() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  ph.generators();

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "sat_c");
  do
    f >> str;
  while (str != "x");
  f.seekp(0, ios_base::cur);
  f << " A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

bool
test08() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  ph.generators();

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "sat_c");
  f.seekp(8, ios_base::cur);
  f << " A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

bool
test09() {
  const char* my_file = "ascii_dump_load3.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  -CM -GM  +CS -GS  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "topology NECESSARILY_CLOSED\n"
    << "3 x 3 (not_sorted)\n"
    << "1 0 0";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

bool
test10() {
  const char* my_file = "ascii_dump_load3.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  -CM -GM  +CS -GS  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "topology NECESSARILY_CLOSED\n"
    << "3 x 3 (not_sorted)\n"
    << "1 0 0   >=\n"
    << "0 1 0   >=\n"
    << "0 0 1   >=\n\n"
    << "gen_sys (not_up-to-date)\n"
    << "topology NECESSARILY_CLOSED\n"
    <<" 3 x 3 (not_sorted)\n"
    << "1 0 0";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

bool
test11() {
  const char* my_file = "ascii_dump_load3.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  -CM -GM  +CS -GS  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "topology NECESSARILY_CLOSED\n"
    << "3";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

bool
test12() {
  const char* my_file = "ascii_dump_load3.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  -CM -GM  +CS -GS  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "topology";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

bool
test13() {
  const char* my_file = "ascii_dump_load3.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 3\n"
    << "-ZE -EM  +CM +GM  +CS +GS  +SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "topology NOT_NECESSARILY_CLOSED\n"
    << "4 x 5 (sorted)\n"
    << "1 0 0 0 -1   >\n"
    << "0 0 0 0 1   >=\n"
    << "0 0 1 0 0   >=\n"
    << "-2 1 -1 0 0   >=\n"
    << "\n"
    << "gen_sys (up-to-date)\n"
    << "topology NOT_NECESSARILY_CLOSED\n"
    << "5 x 5 (sorted)\n"
    << "0 0 0 1 0   L\n"
    << "0 1 0 0 0   R\n"
    << "0 1 1 0 0   R\n"
    << "1 2 0 0 0   C\n"
    << "1 2 0 0 1   P\n"
    << "\n"
    << "sat_c\n"
    << "5";
    close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}


template <typename Poly>
std::string
current_polyhedron_codec_text(const Poly& polyhedron) {
  std::ostringstream output;
  polyhedron.ascii_dump(output);
  return output.str();
}

C_Polyhedron
current_polyhedron_codec_source() {
  const Variable A(0), B(1);
  C_Polyhedron source(2);
  source.add_constraint(A >= 0);
  source.add_constraint(B >= 0);
  source.add_constraint(A+B <= 3);
  source.minimized_constraints();
  source.minimized_generators();
  return source;
}

bool
polyhedron_rejects_codec_fragment(const std::string& text) {
  C_Polyhedron destination;
  std::istringstream input(text);
  // Failed loads do not promise a usable destination state.
  return !destination.ascii_load(input);
}

template <typename Poly>
bool
polyhedron_codec_fresh_roundtrips() {
  const Variable A(0), B(1);
  std::vector<Poly> sources;
  for (dimension_type dim : {0U, 1U, 3U}) {
    sources.emplace_back(dim, UNIVERSE);
    sources.emplace_back(dim, EMPTY);
  }
  Poly segment(2);
  segment.add_constraint(A+B == 1);
  segment.add_constraint(B >= -2);
  segment.add_constraint(B <= 3);
  sources.push_back(segment);
  for (const Poly& source : sources) {
    Poly decoded;
    std::istringstream input(current_polyhedron_codec_text(source));
    if (!decoded.ascii_load(input) || !decoded.OK() || decoded != source)
      return false;
  }
  return true;
}

bool
polyhedron_codec_roundtrips_both_topologies_and_ambient_dimensions() {
  return polyhedron_codec_fresh_roundtrips<C_Polyhedron>()
    && polyhedron_codec_fresh_roundtrips<NNC_Polyhedron>();
}

bool
polyhedron_codec_rejects_truncated_outer_sections_and_payloads() {
  const std::string text =
    current_polyhedron_codec_text(current_polyhedron_codec_source());
  for (const char* section : {"space_dim", "con_sys", "gen_sys", "sat_c", "sat_g"}) {
    const std::string token(section);
    const auto at = text.find(token);
    if (at == std::string::npos
        || !polyhedron_rejects_codec_fragment(text.substr(0, at))
        || !polyhedron_rejects_codec_fragment(text.substr(0, at+token.size())))
      return false;
  }
  return true;
}

bool
polyhedron_codec_rejects_unknown_section_and_cache_tokens() {
  const std::string text =
    current_polyhedron_codec_text(current_polyhedron_codec_source());
  for (const char* section : {"space_dim", "con_sys", "gen_sys", "sat_c", "sat_g"}) {
    const std::string token(section);
    const auto at = text.find(token);
    if (at == std::string::npos)
      return false;
    std::string malformed(text);
    malformed.replace(at, token.size(), "unrecognized_section");
    if (!polyhedron_rejects_codec_fragment(malformed))
      return false;
    if (token == "con_sys" || token == "gen_sys") {
      const auto value = text.find('(', at+token.size());
      const auto end = text.find(')', value);
      if (value == std::string::npos || end == std::string::npos)
        return false;
      malformed = text;
      malformed.replace(value, end-value+1, "(unrecognized_state)");
      if (!polyhedron_rejects_codec_fragment(malformed))
        return false;
    }
  }
  return true;
}

template <typename Poly>
bool
polyhedron_codec_record_history() {
  const Variable A(0), B(1);
  Poly first(2);
  first.add_constraint(A+B == 1);
  first.add_constraint(A >= 0);
  first.add_constraint(A <= 1);
  const std::vector<Poly> sources = {
    first, Poly(0), Poly(3), Poly(2, EMPTY)
  };
  std::ostringstream records;
  for (const Poly& source : sources)
    source.ascii_dump(records);
  records << "END_OF_RECORDS";
  std::istringstream input(records.str());
  Poly destination(1);
  for (const Poly& source : sources) {
    if (!destination.ascii_load(input) || !destination.OK()
        || destination != source)
      return false;
  }
  std::string trailer;
  return bool(input >> trailer) && trailer == "END_OF_RECORDS";
}

bool
polyhedron_codec_replaces_nonempty_domains_and_leaves_the_next_record() {
  return polyhedron_codec_record_history<C_Polyhedron>()
    && polyhedron_codec_record_history<NNC_Polyhedron>();
}

bool
polyhedron_codec_restores_constraints_added_to_a_generator_history() {
  const Variable A(0), B(1);
  Generator_System rows;
  rows.insert(point()); rows.insert(point(2*A));
  rows.insert(ray(B));
  C_Polyhedron source(rows);
  source.add_constraint(A+B <= 2);
  std::istringstream input(current_polyhedron_codec_text(source));
  C_Polyhedron decoded;
  if (!decoded.ascii_load(input))
    return false;
  C_Polyhedron literal(2);
  literal.add_constraint(A >= 0);
  literal.add_constraint(B >= 0);
  literal.add_constraint(A+B <= 2);
  if (!decoded.OK() || decoded != literal || source != literal)
    return false;
  decoded.add_constraint(A >= 1);
  C_Polyhedron refined(literal);
  refined.add_constraint(A >= 1);
  return decoded.OK() && decoded == refined && source == literal;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST(test10);
  DO_TEST(test11);
  DO_TEST(test12);
  DO_TEST(test13);
  DO_TEST(polyhedron_codec_roundtrips_both_topologies_and_ambient_dimensions);
  DO_TEST(polyhedron_codec_rejects_truncated_outer_sections_and_payloads);
  DO_TEST(polyhedron_codec_rejects_unknown_section_and_cache_tokens);
  DO_TEST(polyhedron_codec_replaces_nonempty_domains_and_leaves_the_next_record);
  DO_TEST(polyhedron_codec_restores_constraints_added_to_a_generator_history);
END_MAIN
