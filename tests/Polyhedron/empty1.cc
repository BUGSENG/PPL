/* Different ways of creating an empty polyhedron.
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

namespace {

bool
test01() {
  // This is the easy way to create
  // the empty polyhedron in the zero-dimension space.
  C_Polyhedron ph1(0, EMPTY);

  // This is a more convoluted way of doing the same thing
  // using an empty system of generators.
  Generator_System gs;
  C_Polyhedron ph2(gs);

  bool ok = (ph1 == ph2 && ph1.is_empty() && ph2.is_empty());

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  return ok;
}


class Scoped_Check_Diagnostics {
  std::ostringstream text_;
  std::streambuf* previous_;
public:
  Scoped_Check_Diagnostics() : previous_(std::cerr.rdbuf(text_.rdbuf())) {}
  ~Scoped_Check_Diagnostics() { std::cerr.rdbuf(previous_); }
  Scoped_Check_Diagnostics(const Scoped_Check_Diagnostics&) = delete;
  Scoped_Check_Diagnostics& operator=(const Scoped_Check_Diagnostics&) = delete;
  std::string str() const { return text_.str(); }
};

template <typename Domain>
bool check_optional_nonemptiness(const Domain& value, bool require_nonempty,
                                  bool expected, const char* explanation) {
  bool actual;
  std::string diagnostic;
  {
    Scoped_Check_Diagnostics capture;
    actual = value.OK(require_nonempty);
    diagnostic = capture.str();
  }
  if (actual != expected) {
    nout << "unexpected OK(" << require_nonempty << ") result: "
         << actual << "\n" << diagnostic;
    return false;
  }
  if (expected) return diagnostic.empty();
  nout << "expected nonemptiness diagnostic:\n" << diagnostic;
#ifndef NDEBUG
  return diagnostic.find(explanation) != std::string::npos;
#else /* defined(NDEBUG) */
  PPL_USED(explanation);
  return diagnostic.empty();
#endif /* !defined(NDEBUG) */
}

bool marked_empty_polyhedron_nonemptiness_checks() {
  for (dimension_type dimension : {0u, 1u, 3u}) {
    C_Polyhedron actual(dimension, EMPTY);
    if (!check_optional_nonemptiness(actual, false, true, "")
        || !check_optional_nonemptiness(actual, true, false, "Empty polyhedron")
        || actual.space_dimension() != dimension || !actual.is_empty())
      return false;
  }
  return true;
}

bool satisfiable_polyhedron_nonemptiness_checks() {
  const Variable x(0), y(1);
  for (dimension_type dimension : {0u, 1u, 3u}) {
    C_Polyhedron universe(dimension);
    if (!check_optional_nonemptiness(universe, true, true, "")
        || universe.space_dimension() != dimension || !universe.is_universe())
      return false;
  }
  Generator_System point_generators;
  point_generators.insert(point(2*x - 3*y));
  C_Polyhedron singleton(point_generators);
  C_Polyhedron expected(2);
  expected.add_constraint(x == 2);
  expected.add_constraint(y == -3);
  if (!check_optional_nonemptiness(singleton, true, true, "")
      || singleton != expected) return false;
  point_generators.insert(line(x));
  C_Polyhedron free_x(point_generators);
  C_Polyhedron expected_line(2);
  expected_line.add_constraint(y == -3);
  return check_optional_nonemptiness(free_x, true, true, "")
    && free_x == expected_line
    && free_x.relation_with(point(100*x - 3*y))
         .implies(Poly_Gen_Relation::subsumes())
    && !free_x.relation_with(point(100*x + y))
          .implies(Poly_Gen_Relation::subsumes());
}

bool latent_empty_polyhedron_check_and_normalization() {
  const Variable x(0), y(1);
  C_Polyhedron actual(2);
  actual.add_constraint(x >= 1);
  actual.add_constraint(x <= 0);
  // A deferred empty representation can still satisfy every invariant.
  // Do not require OK(true) to solve pending constraints: normalize publicly
  // before checking the already established nonemptiness condition.
  if (!check_optional_nonemptiness(actual, false, true, "")
      || actual.space_dimension() != 2 || !actual.is_empty()) return false;
  return check_optional_nonemptiness(actual, true, false, "Empty polyhedron")
    && actual.is_empty() && actual.space_dimension() == 2;
}

bool polyhedron_check_after_replacement_histories() {
  const Variable x(0);
  C_Polyhedron actual(3, EMPTY);
  if (!check_optional_nonemptiness(actual, true, false, "Empty polyhedron"))
    return false;
  actual = C_Polyhedron(1);
  if (!check_optional_nonemptiness(actual, true, true, "")
      || actual.space_dimension() != 1 || !actual.is_universe()) return false;
  actual.add_constraint(x == 5);
  if (!check_optional_nonemptiness(actual, true, true, "")
      || !actual.relation_with(point(5*x)).implies(Poly_Gen_Relation::subsumes())
      || actual.relation_with(point(4*x)).implies(Poly_Gen_Relation::subsumes()))
    return false;
  actual = C_Polyhedron(0, EMPTY);
  if (!check_optional_nonemptiness(actual, true, false, "Empty polyhedron")
      || actual.space_dimension() != 0 || !actual.is_empty()) return false;
  actual = C_Polyhedron(0);
  return check_optional_nonemptiness(actual, true, true, "")
    && actual.space_dimension() == 0 && actual.is_universe();
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(marked_empty_polyhedron_nonemptiness_checks);
  DO_TEST(satisfiable_polyhedron_nonemptiness_checks);
  DO_TEST(latent_empty_polyhedron_check_and_normalization);
  DO_TEST(polyhedron_check_after_replacement_histories);
END_MAIN
