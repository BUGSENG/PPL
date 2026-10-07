/* Test the weightwatch (i.e., deterministic timeout) facility of the library.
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
#include <limits>
#include <stdexcept>

namespace {

typedef
Parma_Polyhedra_Library::Threshold_Watcher<Weightwatch_Traits> Weightwatch;

class Deterministic_Timeout
  : virtual public std::exception,
    public Parma_Polyhedra_Library::Throwable {
public:
  const char* what() const noexcept override {
    return "deterministic timeout in weightwatch1.cc";
  }

  void throw_me() const override {
    throw *this;
  }
};

void too_fat() {
  throw Deterministic_Timeout();
}

bool test01() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);
  Variable H(7);
  Variable I(8);
  Variable J(9);
  Variable K(10);
  Variable L(11);
  Variable M(12);
  Variable N(13);
  Variable O(14);
  Variable P(15);
  Variable Q(16);
  Variable R(17);

  Constraint_System cs;
  cs.insert(B + 8192*D - R == 0);
  cs.insert(Q == 1);
  cs.insert(B + 8192*D - P == 0);
  cs.insert(O == 1);
  cs.insert(B + 8192*D - I - 8192*N == 0);
  cs.insert(I - M == 0);
  cs.insert(L == 0);
  cs.insert(B + 8192*D - I - 8192*K == 0);
  cs.insert(J == 0);
  cs.insert(H == 0);
  cs.insert(D - G == 0);
  cs.insert(B - F == 0);
  cs.insert(E == 0);
  cs.insert(C == 0);
  cs.insert(A == 0);
  // Blind relaxation of strict constraint B - I > 0.
  cs.insert(B - I >= 0);
  cs.insert(-B - 8192*D + I >= -67100672);
  cs.insert(-B >= -8191);
  cs.insert(I >= 0);
  cs.insert(D >= 0);

  C_Polyhedron ph(cs);
  print_constraints(ph, "*** ph ***");

  try {
    Weightwatch ww(5000000, too_fat);
    // Thanks to the blind relaxation of the strict inequality constraint,
    // polyhedron ph is easily seen to contain an integer point.
    const bool contains = ph.contains_integer_point();
    nout << endl << "ph "
         << (contains ? "contains" : "does not contain")
         << " an integer point" << endl;
    return contains;
  }
  // Note: other exceptions are just propagated.
  catch (const Deterministic_Timeout& e) {
    // Unexpected timeout exception.
    nout << endl << e.what() << endl;
    return false;
  }
}

bool test02() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);
  Variable H(7);
  Variable I(8);
  Variable J(9);
  Variable K(10);
  Variable L(11);
  Variable M(12);
  Variable N(13);
  Variable O(14);
  Variable P(15);
  Variable Q(16);
  Variable R(17);

  Constraint_System cs;
  cs.insert(B + 8192*D - R == 0);
  cs.insert(Q == 1);
  cs.insert(B + 8192*D - P == 0);
  cs.insert(O == 1);
  cs.insert(B + 8192*D - I - 8192*N == 0);
  cs.insert(I - M == 0);
  cs.insert(L == 0);
  cs.insert(B + 8192*D - I - 8192*K == 0);
  cs.insert(J == 0);
  cs.insert(H == 0);
  cs.insert(D - G == 0);
  cs.insert(B - F == 0);
  cs.insert(E == 0);
  cs.insert(C == 0);
  cs.insert(A == 0);
  // Rewriting the strict constraint B - I > 0.
  cs.insert(B - I >= 1);
  cs.insert(-B - 8192*D + I >= -67100672);
  cs.insert(-B >= -8191);
  cs.insert(I >= 0);
  cs.insert(D >= 0);

  C_Polyhedron ph(cs);
  print_constraints(ph, "*** ph ***");

  try {
    Weightwatch ww(2500000, too_fat);
    // The branch-and-bound heuristics of the MIP solver behaves badly
    // on this particular example, causing timeout to expire.
    const bool contains = ph.contains_integer_point();
    nout << endl
         << "ph " << (contains ? "contains" : "does not contain")
         << " an integer point" << endl;
    return false;
  }
  // Note: other exceptions are just propagated.
  catch (const Deterministic_Timeout& e) {
    // Expected exception.
    nout << endl << e.what() << endl;
    return true;
  }
}

bool test03() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(8192*A + B - 8192*C - D == 0);
  cs.insert(D >= 0);
  cs.insert(-B >= -8191);
  cs.insert(B -D >= 1);
  cs.insert(-B + 8192*C + D >= 0);
  cs.insert(-C >= -8191);

  C_Polyhedron ph(cs);
  print_constraints(ph, "*** ph ***");

  try {
    Weightwatch ww(1000000000, too_fat);
    // Polyhedron ph is the projection of the polyehdron of test01
    // onto a lower dimensional space: the performance issue of previous
    // test does not depend on high dimension vector space.
    const bool contains = ph.contains_integer_point();
    nout << endl
         << "ph " << (contains ? "contains" : "does not contain")
         << " an integer point" << endl;
    return false;
  }
  // Note: other exceptions are just propagated.
  catch (const Deterministic_Timeout& e) {
    // Expected exception.
    nout << endl << e.what() << endl;
    return true;
  }
}

bool
delta_equals(unsigned long unscaled, unsigned scale,
             Weightwatch_Traits::Delta expected) {
  const Weightwatch_Traits::Delta actual
    = Weightwatch_Traits::compute_delta(unscaled, scale);
  if (actual != expected) {
    nout << "compute_delta(" << unscaled << ", " << scale << ") = "
         << actual << "; expected " << expected << endl;
    return false;
  }
  return true;
}

bool
delta_is_invalid(unsigned long unscaled, unsigned scale) {
  try {
    const Weightwatch_Traits::Delta actual
      = Weightwatch_Traits::compute_delta(unscaled, scale);
    nout << "compute_delta(" << unscaled << ", " << scale << ") = "
         << actual << "; expected invalid_argument" << endl;
    return false;
  }
  catch (const std::invalid_argument&) {
    return true;
  }
}

bool test04() {
  typedef Weightwatch_Traits::Delta Delta;
  const unsigned width = std::numeric_limits<Delta>::digits;
  const Delta maximum = std::numeric_limits<Delta>::max();
  const unsigned long unscaled_maximum
    = std::numeric_limits<unsigned long>::max();
  const unsigned unscaled_width = std::numeric_limits<unsigned long>::digits;
  const unsigned scale = width - unscaled_width;

  // These expectations use arithmetic independently of the shifted conversion.
  const Delta factor = scale == 0
    ? Delta(1) : maximum / (Delta(unscaled_maximum) + 1) + 1;
  return delta_equals(0, 0, 0)
    && delta_equals(0, width - 1, 0)
    && delta_equals(0, width, 0)
    && delta_equals(0, width + 1, 0)
    && delta_equals(0, std::numeric_limits<unsigned>::max(), 0)
    && delta_equals(1, 0, 1)
    && delta_equals(1, width - 1, maximum / 2 + 1)
    && delta_equals(3, width - 2, maximum - maximum / 4)
    && delta_equals(unscaled_maximum, 0, Delta(unscaled_maximum))
    && delta_equals(unscaled_maximum, scale, maximum - (factor - 1));
}

bool test05() {
  const unsigned width
    = std::numeric_limits<Weightwatch_Traits::Delta>::digits;
  return delta_is_invalid(1, width)
    && delta_is_invalid(1, width + 1)
    && delta_is_invalid(1, std::numeric_limits<unsigned>::max());
}

bool test06() {
  const unsigned width
    = std::numeric_limits<Weightwatch_Traits::Delta>::digits;
  const unsigned unscaled_width = std::numeric_limits<unsigned long>::digits;
  return delta_is_invalid(2, width - 1)
    && delta_is_invalid(4, width - 2)
    && delta_is_invalid(std::numeric_limits<unsigned long>::max(),
                        width - unscaled_width + 1);
}

} // namespace

BEGIN_MAIN
  DO_TEST_F32(test01);
  DO_TEST_F32(test02);
  DO_TEST_F32(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
END_MAIN
