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
  C_Polyhedron expected(3);
  expected.add_constraint(A-C == -16777216);
  expected.add_constraint(C-B == -1);
  const C_Polyhedron original(loaded);
  const C_Polyhedron minimized(loaded.minimized_constraints());
  const C_Polyhedron repeated(loaded.minimized_constraints());
  return original == expected && minimized == expected && repeated == expected
    && C_Polyhedron(loaded) == expected && loaded.OK();
#else
  return true;
#endif // PPL_SUPPORTED_FLOAT
}


template <typename T>
bool
check_legacy_empty_cache(const char* dump, const Constraint_System& input) {
  std::istringstream stream(dump);
  BD_Shape<T> loaded;
  if (!loaded.ascii_load(stream))
    return false;
  // A legacy +SPC flag says only that the rounded closure pass ran. It does
  // not certify feasibility of the native constraints stored in that dump.
  BD_Shape<T> projected(loaded);
  const bool empty = loaded.is_empty();
  const bool repeated = loaded.is_empty();
  const bool oracle_empty = C_Polyhedron(input).is_empty();
  projected.remove_space_dimensions(Variables_Set(Variable(0)));
  nout << "legacy empty=" << empty << ", repeated=" << repeated
       << ", projected=" << projected.is_empty() << '\n';
  return oracle_empty && empty && repeated && projected.is_empty()
    && C_Polyhedron(loaded.constraints()).is_empty() && loaded.OK()
    && projected.OK();
}

bool
test09() {
  // These are unmodified dumps produced through the public is_empty() and
  // ascii_dump() methods before exact feasibility certification was added.
  const Variable A(0), B(1), C(2), D(3);
  bool floating_ok = true;
#if PPL_SUPPORTED_FLOAT
  Coefficient k = 1;
  k <<= 24;
  Constraint_System floating_input;
  floating_input.insert(C-A <= k);
  floating_input.insert(B-C <= 1);
  floating_input.insert(D-B <= -k);
  floating_input.insert(A-D <= -2);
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
    "0 x 0\n", bounded_input);
  return floating_ok && bounded_ok;
}


bool
test10() {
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
    const Coefficient numerator(example.numerator);
    const Coefficient denominator(example.denominator);
    Constraint_System input;
    input.insert(denominator*A == numerator);
    input.insert(B == 0);
    const C_Polyhedron expected(input);
    TBD_Shape original(input);
    if (original.is_empty() || C_Polyhedron(original.constraints()) != expected)
      return false;
    std::stringstream stream;
    original.ascii_dump(stream);
    TBD_Shape loaded;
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
END_MAIN
