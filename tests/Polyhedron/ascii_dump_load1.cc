/* Test Polyhedron::ascii_dump() and Polyhedron::ascii_load().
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

#include "files.hh"
#include <string>
#include <fstream>
#include <sstream>

using std::string;
using std::fstream;
using std::ios_base;

namespace {

// The closed and NNC variants run concurrently in the same directory.
#ifdef DERIVED_TEST
/*!
  @verifies PPL-SPEC-001373
*/
const char* const my_file = "nnc_ascii_dump_load1.dat";
#else
/*!
  @verifies PPL-SPEC-001373
*/
const char* const my_file = "ascii_dump_load1.dat";
#endif // defined(DERIVED_TEST)

/*!
  @verifies PPL-SPEC-001373
*/
bool
find_token(std::istream& input, const char* token) {
  string str;
  while (input >> str)
    if (str == token)
      return true;
  return false;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
roundtrip_minimized_unbounded_polyhedron() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(3);
  ph1.add_constraint(A - B >= 2);
  ph1.add_constraint(B >= 0);

  ph1.minimized_generators();

  fstream f;
  open(f, my_file, ios_base::out);
  ph1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  ph2.ascii_load(f);
  close(f);

  bool ok = (ph1 == ph2);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_corrupted_space_dimension_label() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A - B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  f.seekp(0);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_nonnumeric_space_dimension() {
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
  if (!find_token(f, "space_dim"))
    return false;
  f.seekp(0, ios_base::cur);
  f << " A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_corrupted_status_flag() {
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
  if (!find_token(f, "-ZE"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_corrupted_constraint_system_label() {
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
  if (!find_token(f, "con_sys"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_invalid_current_constraint_status() {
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
  if (!find_token(f, "(up-to-date)"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "A\n";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_corrupted_generator_system_label() {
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
  if (!find_token(f, "gen_sys"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_invalid_stale_generator_status() {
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
  if (!find_token(f, "(not_up-to-date)"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "A\n";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_corrupted_constraint_saturation_label() {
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
  if (!find_token(f, "sat_c"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_corrupted_generator_saturation_label() {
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
  if (!find_token(f, "sat_g"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_extra_token_before_constraint_topology() {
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
  if (!find_token(f, "(up-to-date)"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "\nA";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_extra_token_before_generator_topology() {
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
  if (!find_token(f, "(not_up-to-date)"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "\nA";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_extra_token_before_constraint_saturation() {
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
  if (!find_token(f, "sat_c"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "\nA";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_extra_token_before_generator_saturation() {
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
  if (!find_token(f, "sat_g"))
    return false;
  f.seekp(0, ios_base::cur);
  f << "\nA";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
roundtrip_zero_dimensional_universe() {
  C_Polyhedron ph1;

  fstream f;
  open(f, my_file, ios_base::out);
  ph1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  ph2.ascii_load(f);
  close(f);

  bool ok = (ph1 == ph2);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
roundtrip_positive_dimensional_empty() {
  C_Polyhedron ph1(2, EMPTY);

  fstream f;
  open(f, my_file, ios_base::out);
  ph1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  ph2.ascii_load(f);
  close(f);

  bool ok = (ph1 == ph2);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_truncated_after_zero_dimension_flag() {
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_truncated_after_empty_flag() {
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_truncated_after_constraint_minimality_flag() {
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  +CM";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_truncated_after_generator_minimality_flag() {
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  +CM +GM";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
  \brief Check token search handles missing and truncated input.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001373
*/
bool
token_search_handles_missing_and_truncated_input() {
  std::istringstream present("before target after");
  string following;
  if (!find_token(present, "target") || !(present >> following)
      || following != "after")
    return false;

  std::istringstream absent("before after");
  std::istringstream truncated("before targ");
  std::istringstream empty;
  return !find_token(absent, "target")
    && !find_token(truncated, "target")
    && !find_token(empty, "target");
}

} // namespace

BEGIN_MAIN
  DO_TEST(roundtrip_minimized_unbounded_polyhedron);
  DO_TEST(reject_corrupted_space_dimension_label);
  DO_TEST(reject_nonnumeric_space_dimension);
  DO_TEST(reject_corrupted_status_flag);
  DO_TEST(reject_corrupted_constraint_system_label);
  DO_TEST(reject_invalid_current_constraint_status);
  DO_TEST(reject_corrupted_generator_system_label);
  DO_TEST(reject_invalid_stale_generator_status);
  DO_TEST(reject_corrupted_constraint_saturation_label);
  DO_TEST(reject_corrupted_generator_saturation_label);
  DO_TEST(reject_extra_token_before_constraint_topology);
  DO_TEST(reject_extra_token_before_generator_topology);
  DO_TEST(reject_extra_token_before_constraint_saturation);
  DO_TEST(reject_extra_token_before_generator_saturation);
  DO_TEST(roundtrip_zero_dimensional_universe);
  DO_TEST(roundtrip_positive_dimensional_empty);
  DO_TEST(reject_truncated_after_zero_dimension_flag);
  DO_TEST(reject_truncated_after_empty_flag);
  DO_TEST(reject_truncated_after_constraint_minimality_flag);
  DO_TEST(reject_truncated_after_generator_minimality_flag);
  DO_TEST(token_search_handles_missing_and_truncated_input);
END_MAIN
