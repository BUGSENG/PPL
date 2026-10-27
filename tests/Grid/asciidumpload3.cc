/* Test Congruence::ascii_dump() and Congruence::ascii_load().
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

// Load the result of a dump.
/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262 */
bool
roundtrip_individual_congruence() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  Congruence cg1 = (A - B %= 2) / 5;

  fstream f;
  open(f, my_file, ios_base::out);
  cg1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  Congruence cg2(B == 0);
  cg2.ascii_load(f);
  close(f);

  bool ok = (cg1 == cg2);

  print_congruence(cg1, "*** cg1 ***");
  print_congruence(cg2, "*** cg2 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001262 */
bool
reject_truncated_congruence_coefficient_vector() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);

  fstream f;
  open(f, my_file, ios_base::out);
  f << "size 2 1\n";
  close(f);

  open(f, my_file, ios_base::in);
  Congruence cg(0*A %= 0);
  bool ok = !cg.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001262 */
bool
reject_congruence_with_invalid_modulus_marker() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);

  fstream f;
  open(f, my_file, ios_base::out);
  f << "size 3 1 0 err 1\n";
  close(f);

  open(f, my_file, ios_base::in);
  Congruence cg(0*A %= 0);
  bool ok = !cg.ascii_load(f);
  close(f);

  return ok;
}

/*! @verifies PPL-SPEC-001262 */
bool
reject_congruence_with_missing_modulus_value() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);

  fstream f;
  open(f, my_file, ios_base::out);
  f << "size 3 1 0 m\n";
  close(f);

  open(f, my_file, ios_base::in);
  Congruence cg(0*A %= 0);
  bool ok = !cg.ascii_load(f);
  close(f);

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(roundtrip_individual_congruence);
  DO_TEST(reject_truncated_congruence_coefficient_vector);
  DO_TEST(reject_congruence_with_invalid_modulus_marker);
  DO_TEST(reject_congruence_with_missing_modulus_value);
END_MAIN
