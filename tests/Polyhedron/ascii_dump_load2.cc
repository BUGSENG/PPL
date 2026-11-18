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

using std::string;
using std::fstream;
using std::ios_base;

namespace {

// The closed and NNC variants run concurrently in the same directory.
#ifdef DERIVED_TEST
/*!
  @verifies PPL-SPEC-001373
*/
const char* const my_file = "nnc_ascii_dump_load2.dat";
#else
/*!
  @verifies PPL-SPEC-001373
*/
const char* const my_file = "ascii_dump_load2.dat";
#endif // defined(DERIVED_TEST)

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_truncated_after_constraints_current_flag() {
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  +CM +GM  +CS";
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
reject_inconsistent_saturation_flag_without_generators() {
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  +CM +GM  +CS  +SC";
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
reject_truncated_after_generators_current_flag() {
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  +CM +GM  +CS  +GS";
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
reject_truncated_before_generator_saturation_flag() {
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  +CM +GM  +CS  +GS  -SC";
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
roundtrip_cached_diagonal_ray() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(A + B));
  C_Polyhedron ph1(gs);
  ph1.constraints();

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

} // namespace

BEGIN_MAIN
  DO_TEST(reject_truncated_after_constraints_current_flag);
  DO_TEST(reject_inconsistent_saturation_flag_without_generators);
  DO_TEST(reject_truncated_after_generators_current_flag);
  DO_TEST(reject_truncated_before_generator_saturation_flag);
  DO_TEST(roundtrip_cached_diagonal_ray);
END_MAIN
