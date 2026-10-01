/* Test BD_Shape::ascii_dump() and BD_Shape::ascii_load().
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
#include <sstream>

#include "files.hh"
#include <string>
#include <fstream>

using std::string;
using std::fstream;
using std::ios_base;

namespace {

const char* my_file = "ascii_dump_load1.dat";

bool
test01() {

  nout << "test01()" << endl;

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

bool
test02() {

  nout << "test02()" << endl;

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

bool
test03() {

  nout << "test03()" << endl;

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

bool
test04() {

  nout << "test04()" << endl;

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

bool
test05() {

  nout << "test05()" << endl;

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

bool
test06() {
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


bool
test07() {
  typedef TBD_Shape::coefficient_type N;
  const Variable A(0), B(1), C(2);
  Coefficient large = 4, small = 1;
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
    Constraint_System input;
    input.insert(A-C == sign*large);
    input.insert(C-B == sign*small);
    TBD_Shape original(3);
    original.add_constraints(input);
    C_Polyhedron expected(3);
    expected.add_constraints(input);
    (void)original.minimized_constraints();
    std::stringstream stream;
    original.ascii_dump(stream);
    TBD_Shape loaded;
    if (!loaded.ascii_load(stream) || !loaded.OK())
      return false;
    // A serialized reduction mask is only a cache. Loading must preserve
    // the native shape, and subsequent exports must recompute it safely.
    const C_Polyhedron raw(loaded);
    const C_Polyhedron minimized(loaded.minimized_constraints());
    const C_Polyhedron repeated(loaded.minimized_constraints());
    if (raw != expected || minimized != expected || repeated != expected
        || C_Polyhedron(loaded) != expected || !loaded.OK())
      return false;
  }
  return true;
}


bool
test08() {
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
  C_Polyhedron expected(3);
  expected.add_constraint(A-C == -16777216);
  expected.add_constraint(C-B == -1);
  const C_Polyhedron original(loaded);
  const C_Polyhedron minimized(loaded.minimized_constraints());
  const C_Polyhedron repeated(loaded.minimized_constraints());
  return original == expected && minimized == expected && repeated == expected
    && C_Polyhedron(loaded) == expected && loaded.OK();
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
END_MAIN
