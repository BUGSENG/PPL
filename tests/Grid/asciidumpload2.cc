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

#include "files.hh"
#include <string>
#include <fstream>

using std::string;
using std::fstream;
using std::ios_base;

namespace {

// ascii_load simple test of loading the result of ascii_dump()
/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
roundtrip_grid_with_minimized_generators() {
  const char* my_file = "ascii_dump_load2.dat";
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_congruence((A - B %= 2) / 5);
  gr1.add_congruence(B %= 0);

  gr1.minimized_grid_generators();

  fstream f;
  open(f, my_file, ios_base::out);
  gr1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  gr2.ascii_load(f);
  close(f);

  bool ok = (gr1 == gr2);

  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
reject_corrupted_dump_space_dimension() {
  const char* my_file = "ascii_dump_load2.dat";
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A %= 2) / 5);
  gr1.add_congruence(B %= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  gr1.ascii_dump(f);
  close(f);

  print_congruences(gr1, "*** gr1 ***");

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "space_dim");
  f.seekp(0, ios_base::cur);
  f << " A";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  bool ok = !gr2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
reject_corrupted_zero_dimensional_status_token() {
  const char* my_file = "ascii_dump_load2.dat";
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(B %= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  gr.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "-ZE");
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  bool ok = !gr2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
reject_corrupted_congruence_section_marker() {
  const char* my_file = "ascii_dump_load2.dat";
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(B %= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  gr.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "con_sys");
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  bool ok = !gr2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
reject_corrupted_current_congruence_matrix_header() {
  const char* my_file = "ascii_dump_load2.dat";
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(B %= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  gr.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "(up-to-date)");
  f.seekp(0, ios_base::cur);
  f << "A\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  bool ok = !gr2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
reject_corrupted_generator_section_marker() {
  const char* my_file = "ascii_dump_load2.dat";
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(B %= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  gr.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "gen_sys");
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  bool ok = !gr2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
reject_corrupted_stale_generator_matrix_header() {
  const char* my_file = "ascii_dump_load2.dat";
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(B %= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  gr.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "(not_up-to-date)");
  f.seekp(0, ios_base::cur);
  f << "A\n";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  bool ok = !gr2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
reject_invalid_token_after_current_congruence_marker() {
  const char* my_file = "ascii_dump_load2.dat";
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(B %= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  gr.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "(up-to-date)");
  f.seekp(0, ios_base::cur);
  f << "\nA";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  bool ok = !gr2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
reject_invalid_token_after_stale_generator_marker() {
  const char* my_file = "ascii_dump_load2.dat";
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(B %= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  gr.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "(not_up-to-date)");
  f.seekp(0, ios_base::cur);
  f << "\nA";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  bool ok = !gr2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001262 */
bool
reject_status_truncated_after_zero_dimensional_flag() {
  const char* my_file = "ascii_dump_load2.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  bool ok = !gr2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001262 */
bool
reject_status_truncated_after_empty_flag() {
  const char* my_file = "ascii_dump_load2.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  bool ok = !gr2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001262 */
bool
reject_status_truncated_after_congruence_minimized_flag() {
  const char* my_file = "ascii_dump_load2.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  +CM";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  bool ok = !gr2.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001262 */
bool
reject_status_truncated_after_generator_minimized_flag() {
  const char* my_file = "ascii_dump_load2.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  +CM +GM";
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  bool ok = !gr2.ascii_load(f);
  close(f);

  return ok;
}

// A grid with a virtual generator.
/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
roundtrip_grid_with_virtual_generator_dimension() {
  const char* my_file = "ascii_dump_load2.dat";
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3);
  gr1.add_congruence((A - B %= 2) / 5);
  gr1.add_congruence(B %= 0);
  gr1.add_congruence((C == 4) / 0);

  gr1.minimized_grid_generators();

  fstream f;
  open(f, my_file, ios_base::out);
  gr1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  gr2.ascii_load(f);
  close(f);

  bool ok = (gr1 == gr2);

  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// Zero dimension universe.
/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
roundtrip_zero_dimensional_universe() {
  const char* my_file = "ascii_dump_load2.dat";

  Grid gr1(0);

  fstream f;
  open(f, my_file, ios_base::out);
  gr1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  gr2.ascii_load(f);
  close(f);

  bool ok = (gr1 == gr2);

  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// Zero dimension empty.
/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
roundtrip_zero_dimensional_empty_grid() {
  const char* my_file = "ascii_dump_load2.dat";

  Grid gr1(0, EMPTY);

  fstream f;
  open(f, my_file, ios_base::out);
  gr1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  Grid gr2;
  gr2.ascii_load(f);
  close(f);

  bool ok = (gr1 == gr2);

  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(roundtrip_grid_with_minimized_generators);
  DO_TEST(reject_corrupted_dump_space_dimension);
  DO_TEST(reject_corrupted_zero_dimensional_status_token);
  DO_TEST(reject_corrupted_congruence_section_marker);
  DO_TEST(reject_corrupted_current_congruence_matrix_header);
  DO_TEST(reject_corrupted_generator_section_marker);
  DO_TEST(reject_corrupted_stale_generator_matrix_header);
  DO_TEST(reject_invalid_token_after_current_congruence_marker);
  DO_TEST(reject_invalid_token_after_stale_generator_marker);
  DO_TEST(reject_status_truncated_after_zero_dimensional_flag);
  DO_TEST(reject_status_truncated_after_empty_flag);
  DO_TEST(reject_status_truncated_after_congruence_minimized_flag);
  DO_TEST(reject_status_truncated_after_generator_minimized_flag);
  DO_TEST(roundtrip_grid_with_virtual_generator_dimension);
  DO_TEST(roundtrip_zero_dimensional_universe);
  DO_TEST(roundtrip_zero_dimensional_empty_grid);
END_MAIN
