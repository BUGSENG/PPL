/* Test Grid::ascii_dump() and Grid::ascii_load().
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

#include "files.hh"
#include <string>
#include <fstream>
#include <sstream>

using std::string;
using std::fstream;
using std::ios_base;
using std::stringstream;

namespace {

// One dimension universe and empty.
bool
test01() {
  Grid gr1(1, EMPTY);

  print_congruences(gr1, "*** gr1 ***");

  stringstream ss1;
  gr1.ascii_dump(ss1);

  gr1.ascii_dump(vnout);

  Grid gr2(1);

  print_congruences(gr2, "*** gr2 ***");

  stringstream ss2;
  gr2.ascii_dump(ss2);

  gr2.ascii_dump(vnout);

  bool ok = (ss2.str().compare(ss1.str()));

  return ok;
}

// Many dimensioned universe and empty.
bool
test02() {
  Grid gr1(3, EMPTY);

  print_congruences(gr1, "*** gr1 ***");

  stringstream ss1;
  gr1.ascii_dump(ss1);

  gr1.ascii_dump(vnout);

  Grid gr2(3);

  print_congruences(gr2, "*** gr2 ***");

  stringstream ss2;
  gr2.ascii_dump(ss2);

  gr2.ascii_dump(vnout);

  bool ok = (ss2.str().compare(ss1.str()));

  return ok;
}

// Universe and empty, mixed dimensions.
bool
test03() {
  Grid gr1(4, EMPTY);

  print_congruences(gr1, "*** gr1 ***");

  stringstream ss1;
  gr1.ascii_dump(ss1);

  gr1.ascii_dump(vnout);

  Grid gr2(3);

  print_congruences(gr2, "*** gr2 ***");

  stringstream ss2;
  gr2.ascii_dump(ss2);

  gr2.ascii_dump(vnout);

  bool ok = (ss2.str().compare(ss1.str()));

  return ok;
}

// Grids of same dimensions.
bool
test04() {
  Variable A(0);
  Variable C(2);

  Grid gr1(4, EMPTY);
  gr1.add_grid_generator(grid_point(3*A + C));
  gr1.add_grid_generator(parameter(3*A));

  print_generators(gr1, "*** gr1 ***");

  stringstream ss1;
  gr1.ascii_dump(ss1);

  gr1.ascii_dump(vnout);

  Grid gr2(4);
  gr2.add_congruence((3*A == 0) / 0);

  print_congruences(gr2, "*** gr2 ***");

  stringstream ss2;
  gr2.ascii_dump(ss2);

  gr2.ascii_dump(vnout);

  bool ok = (ss2.str().compare(ss1.str()));

  return ok;
}

// Grids of mixed dimensions.
bool
test05() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(3*A + C));
  gr1.add_grid_generator(parameter(3*A));

  print_generators(gr1, "*** gr1 ***");

  stringstream ss1;
  gr1.ascii_dump(ss1);

  gr1.ascii_dump(vnout);

  Grid gr2(4);
  gr2.add_congruence((3*A == 0) / 0);

  print_congruences(gr2, "*** gr2 ***");

  stringstream ss2;
  gr2.ascii_dump(ss2);

  gr2.ascii_dump(vnout);

  bool ok = (ss2.str().compare(ss1.str()));

  return ok;
}

// ascii_load failure.
bool
test06() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_err 2\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test07() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test08() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM +err +CM +GM  +CS +GS  -CP -GP  -SC -SG\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test09() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC -SG\n"
    << "err_sys (up-to-date)";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test10() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC -SG\n"
    << "con_sys (up-to-err)";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test11() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC -SG\n"
    << "con_sys\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test12() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "err\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test13() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "2 x 3\n"
    << "0 1 m 1\n"
    << "1 0 m 1\n"
    << "err_sys (up-to-date)\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test14() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "2 x 3\n"
    << "size 3 0 1 m 1\n"
    << "size 3 1 0 m 1\n"
    << "gen_sys (up-to-err)\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test15() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "2 x 3\n"
    << "size 3 0 1 m 1\n"
    << "size 3 1 0 m 1\n"
    << "gen_sys\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test16() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "2 x 3\n"
    << "size 3 0 1 m 1\n"
    << "size 3 1 0 m 1\n"
    << "gen_sys (up-to-date)\n"
    << "err\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test17() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "2 x 3\n"
    << "size 3 0 1 m 1\n"
    << "size 3 1 0 m 1\n"
    << "gen_sys (up-to-date)\n"
    << "2 x err\n"
    << "size 3 1 0 0 P\n"
    << "size 3 0 1 1 Q\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test18() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "2 x 3\n"
    << "size 3 0 1 m 1\n"
    << "size 3 1 0 m 1\n"
    << "gen_sys (up-to-date)\n"
    << "2 x 3\n"
    << "size 3 1 0 0 P\n"
    << "size 3 0 1 1 Q\n"
    << "dimerrnsion_kinds 0 0\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test19() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "2 x 3\n"
    << "size 3 0 1 m 1\n"
    << "size 3 1 0 m 1\n"
    << "gen_sys (up-to-date)\n"
    << "2 x 3\n"
    << "size 3 1 0 0 P\n"
    << "size 3 0 1 1 Q\n"
    << "dimension_kinds 0\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// ascii_load failure.
bool
test20() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "2 x 3\n"
    << "size 3 0 1 m 1\n"
    << "size 3 1 0 m 1\n"
    << "gen_sys (up-to-date)\n"
    << "2 x 3\n"
    << "size 3 1 0 0 P\n"
    << "size 3 0 1 1 Q\n"
    << "dimension_kinds 0 700\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// Grid_Status::ascii_load failure.
bool
test21() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS err  -CP -GP  -SC -SG\n"
    << "con_sys (up-to-date)\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// Grid_Status::ascii_load failure.
bool
test22() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  err -GP  -SC -SG\n"
    << "con_sys (up-to-date)\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// Grid_Status::ascii_load failure.
bool
test23() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP err  -SC -SG\n"
    << "con_sys (up-to-date)\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// Grid_Status::ascii_load failure.
bool
test24() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  err -SG\n"
    << "con_sys (up-to-date)\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}

// Grid_Status::ascii_load failure.
bool
test25() {
  const char* my_file = "ascii_dump_load1.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 1\n"
    << "-ZE -EM  +CM +GM  +CS +GS  -CP -GP  -SC err\n"
    << "con_sys (up-to-date)\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr;
  bool ok = !gr.ascii_load(f);
  close(f);

  return ok;
}


Grid
current_grid_codec_source() {
  const Variable A(0), B(1), C(2);
  Grid_Generator_System rows;
  rows.insert(grid_point(2*A+B+3*C));
  rows.insert(parameter(3*A+6*B));
  rows.insert(grid_line(C));
  Grid grid(rows);
  grid.minimized_grid_generators();
  grid.minimized_congruences();
  return grid;
}

std::string
current_grid_codec_text(const Grid& grid) {
  std::ostringstream output;
  grid.ascii_dump(output);
  return output.str();
}

bool
grid_rejects_codec_fragment(const std::string& text) {
  Grid destination;
  std::istringstream input(text);
  // No state guarantee is documented after a failed load: destroy it only.
  return !destination.ascii_load(input);
}

bool
grid_codec_roundtrips_degenerate_and_lattice_sets() {
  std::vector<Grid> sources;
  for (dimension_type dim : {0U, 1U, 3U}) {
    sources.emplace_back(dim, UNIVERSE);
    sources.emplace_back(dim, EMPTY);
  }
  sources.push_back(current_grid_codec_source());
  for (const Grid& source : sources) {
    Grid decoded;
    std::istringstream input(current_grid_codec_text(source));
    if (!decoded.ascii_load(input) || !decoded.OK() || decoded != source)
      return false;
  }
  return true;
}

bool
grid_codec_rejects_missing_outer_sections_and_states() {
  const std::string text = current_grid_codec_text(current_grid_codec_source());
  for (const char* section : {"con_sys", "gen_sys", "dimension_kinds"}) {
    const std::string token(section);
    const auto at = text.find(token);
    if (at == std::string::npos
        || !grid_rejects_codec_fragment(text.substr(0, at))
        || !grid_rejects_codec_fragment(text.substr(0, at+token.size())))
      return false;
  }
  return true;
}

bool
grid_codec_rejects_unknown_outer_section_and_state_tokens() {
  const std::string text = current_grid_codec_text(current_grid_codec_source());
  for (const char* section : {"con_sys", "gen_sys", "dimension_kinds"}) {
    const std::string token(section);
    const auto at = text.find(token);
    if (at == std::string::npos)
      return false;
    std::string malformed(text);
    malformed.replace(at, token.size(), "unrecognized_section");
    if (!grid_rejects_codec_fragment(malformed))
      return false;
    if (token != "dimension_kinds") {
      const auto value = text.find('(', at+token.size());
      const auto end = text.find(')', value);
      if (value == std::string::npos || end == std::string::npos)
        return false;
      malformed = text;
      malformed.replace(value, end-value+1, "(unrecognized_state)");
      if (!grid_rejects_codec_fragment(malformed))
        return false;
    }
  }
  return true;
}

bool
grid_codec_rejects_missing_nonnumeric_and_unknown_dimension_kinds() {
  const std::string text = current_grid_codec_text(current_grid_codec_source());
  const std::string marker("dimension_kinds");
  const auto at = text.find(marker);
  if (at == std::string::npos)
    return false;
  const std::string prefix = text.substr(0, at+marker.size())+" ";
  std::istringstream tail(text.substr(at+marker.size()));
  std::vector<unsigned int> kinds;
  unsigned int kind;
  while (tail >> kind)
    kinds.push_back(kind);
  if (kinds.size() != 4)
    return false;
  for (const char* invalid : {"not_a_number", "7"})
    if (!grid_rejects_codec_fragment(prefix+invalid))
      return false;
  std::ostringstream incomplete;
  incomplete << prefix;
  for (std::size_t i = 0; i+1 < kinds.size(); ++i)
    incomplete << kinds.at(i) << " ";
  return grid_rejects_codec_fragment(incomplete.str());
}

bool
grid_codec_consumes_one_record_and_replaces_nonempty_destinations() {
  const std::vector<Grid> sources = {
    current_grid_codec_source(), Grid(0), Grid(2), Grid(4, EMPTY)
  };
  std::ostringstream records;
  for (const Grid& source : sources)
    source.ascii_dump(records);
  records << "END_OF_RECORDS";
  std::istringstream input(records.str());
  Grid destination(1);
  for (const Grid& source : sources) {
    if (!destination.ascii_load(input) || !destination.OK()
        || destination != source)
      return false;
  }
  std::string trailer;
  return bool(input >> trailer) && trailer == "END_OF_RECORDS";
}

Grid
grid_codec_rational_coset_generators() {
  const Variable A(0), B(1);
  Grid_Generator_System rows;
  rows.insert(grid_point(A-2*B, 2));
  rows.insert(parameter(3*A, 2));
  rows.insert(grid_line(B));
  return Grid(rows);
}

bool
grid_codec_recovers_a_rational_period_from_generators() {
  const Variable A(0);
  const Grid source = grid_codec_rational_coset_generators();
  Grid decoded;
  std::istringstream input(current_grid_codec_text(source));
  if (!decoded.ascii_load(input))
    return false;
  // A = 1/2 + (3/2) Z and B is arbitrary: 2 A = 1 (mod 3).
  Grid expected(2);
  expected.add_congruence((2*A %= 1) / 3);
  return decoded.OK() && decoded == expected;
}

bool
grid_codec_recovers_rational_affine_equalities_and_free_axes() {
  const Variable A(0), B(1), C(2);
  Grid_Generator_System rows;
  rows.insert(grid_point(A+3*B, 2));
  rows.insert(grid_line(A+B));
  rows.insert(grid_line(C));
  const Grid source(rows);
  Grid decoded;
  std::istringstream input(current_grid_codec_text(source));
  if (!decoded.ascii_load(input))
    return false;
  // (A,B,C) = (1/2,3/2,0) + t(1,1,0) + u(0,0,1).
  Grid expected(3);
  expected.add_congruence((B-A == 1) / 0);
  return decoded.OK() && decoded == expected;
}

bool
grid_codec_preserves_a_lattice_enlarged_after_minimization() {
  const Variable A(0), B(1);
  Grid source(2);
  source.add_congruence((A %= 0) / 2);
  source.add_congruence((B-A == 1) / 0);
  source.minimized_congruences();
  source.minimized_grid_generators();
  source.add_grid_generator(parameter(A+B));
  Grid decoded;
  std::istringstream input(current_grid_codec_text(source));
  if (!decoded.ascii_load(input))
    return false;
  // The new integer step (1,1) changes 2 Z to Z along B-A=1.
  Grid expected(2);
  expected.add_congruence((A %= 0) / 1);
  expected.add_congruence((B-A == 1) / 0);
  return decoded.OK() && decoded == expected;
}

bool
grid_codec_loaded_periods_own_storage_and_transform_independently() {
  const Variable A(0), B(1);
  Grid decoded;
  {
    Grid source = grid_codec_rational_coset_generators();
    std::istringstream input(current_grid_codec_text(source));
    if (!decoded.ascii_load(input))
      return false;
    source.add_congruence((B == 0) / 0);
  }
  decoded.affine_image(A, 2*A+1);
  Grid expected(2);
  // 2(1/2 + (3/2) Z)+1 = 2+3 Z; B must stay free.
  expected.add_congruence((A %= 2) / 3);
  return decoded.OK() && decoded == expected;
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
  DO_TEST(test14);
  DO_TEST(test15);
  DO_TEST(test16);
  DO_TEST(test17);
  DO_TEST(test18);
  DO_TEST(test19);
  DO_TEST(test20);
  DO_TEST(test21);
  DO_TEST(test22);
  DO_TEST(test23);
  DO_TEST(test24);
  DO_TEST(test25);
  DO_TEST(grid_codec_roundtrips_degenerate_and_lattice_sets);
  DO_TEST(grid_codec_rejects_missing_outer_sections_and_states);
  DO_TEST(grid_codec_rejects_unknown_outer_section_and_state_tokens);
  DO_TEST(grid_codec_rejects_missing_nonnumeric_and_unknown_dimension_kinds);
  DO_TEST(grid_codec_consumes_one_record_and_replaces_nonempty_destinations);
  DO_TEST(grid_codec_recovers_a_rational_period_from_generators);
  DO_TEST(grid_codec_recovers_rational_affine_equalities_and_free_axes);
  DO_TEST(grid_codec_preserves_a_lattice_enlarged_after_minimization);
  DO_TEST(grid_codec_loaded_periods_own_storage_and_transform_independently);
END_MAIN
