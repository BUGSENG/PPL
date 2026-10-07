/* Test Box wrapping with bounds wider than Coefficient.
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

namespace {

Rational_Interval quadrant(Bounded_Integer_Type_Width width,
                           Bounded_Integer_Type_Representation representation) {
  mpz_class lo(0), hi(1);
  mpz_mul_2exp(hi.get_mpz_t(), hi.get_mpz_t(),
               representation == UNSIGNED ? width : width - 1);
  if (representation == SIGNED_2_COMPLEMENT) lo = -hi;
  --hi;
  Rational_Interval result;
  result.build(i_constraint(GREATER_OR_EQUAL, lo), i_constraint(LESS_OR_EQUAL, hi));
  return result;
}

bool test01() {
  const Variable A(0);
  const Variables_Set vars(A);
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const Rational_Interval limits = quadrant(width, representation);
      for (auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED, OVERFLOW_IMPOSSIBLE}) {
        Rational_Box universe(1);
        universe.wrap_assign(vars, width, representation, overflow);
        if (universe.is_empty() || universe.get_interval(A) != limits) return false;
        Rational_Box empty(1, EMPTY);
        empty.wrap_assign(vars, width, representation, overflow);
        if (!empty.is_empty()) return false;
        // max + 1 fits GMP even in a checked-int8 Coefficient build.
        const mpq_class above = limits.upper() + 1;
        Rational_Box point(1);
        point.set_interval(A, Rational_Interval(above));
        point.wrap_assign(vars, width, representation, overflow);
        if (overflow == OVERFLOW_WRAPS) {
          if (point.is_empty() || !point.get_interval(A).is_singleton()
              || point.get_interval(A).lower() != limits.lower()) return false;
        }
        else if (overflow == OVERFLOW_UNDEFINED) {
          if (point.is_empty() || point.get_interval(A) != limits) return false;
        }
        else if (!point.is_empty()) return false;
        Constraint_System cs;
        cs.insert(A >= 0);
        Rational_Box refined(1);
        refined.wrap_assign(vars, width, representation, overflow, &cs);
        Rational_Interval nonnegative(limits);
        nonnegative.add_constraint(i_constraint(GREATER_OR_EQUAL, 0));
        // The existing constraint-assisted undefined-overflow path forgets
        // the coordinate when overflow can occur. Preserve that contract.
        if (overflow == OVERFLOW_UNDEFINED) {
          if (!refined.is_universe()) return false;
        }
        else if (refined.is_empty() || refined.get_interval(A) != nonnegative)
          return false;
      }
    }
  }
  return true;
}

bool test02() {
  const Variable A(0);
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64}) {
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      BOX_INSTANCE expected;
      expected.assign(quadrant(width, representation));
      for (auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED, OVERFLOW_IMPOSSIBLE}) {
        TBox box(1);
        box.wrap_assign(Variables_Set(A), width, representation, overflow);
        if (box.is_empty() || box.get_interval(A) != expected) return false;
      }
    }
  }
  // An empty variable set only applies its constraints, without constructing
  // huge integer limits. Dimension mismatch still throws before refinement.
  Constraint_System cs;
  cs.insert(Linear_Expression(0) == 1);
  Rational_Box box(1);
  box.wrap_assign(Variables_Set(), BITS_128, UNSIGNED, OVERFLOW_WRAPS, &cs);
  if (!box.is_empty()) return false;
  bool rejected = false;
  try { box.wrap_assign(Variables_Set(Variable(1)), BITS_128, UNSIGNED,
                         OVERFLOW_WRAPS); }
  catch (const std::invalid_argument&) { rejected = true; }
  return rejected;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
END_MAIN
