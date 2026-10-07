/* Test Octagonal_Shape::export_interval_constraints().
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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
#include <vector>

namespace {

typedef TOctagonal_Shape::coefficient_type_base Native;

// Record calls without accepting implicit conversions from Checked_Number.
// Deleted overloads make the documented native-bound contract a compile-time
// requirement, including the mpq_class, floating and bounded integer instances.
class Captured_Destination {
  dimension_type dimension;

public:
  enum Rejection { NONE, UPPER, LOWER };

  struct Bound {
    dimension_type variable;
    bool is_lower;
    Native value;
  };

private:
  Rejection rejection;
  dimension_type rejected_variable;

  bool restrict_bound(dimension_type variable, const Native& value,
                      bool is_lower) {
    if (variable >= dimension) {
      throw std::logic_error("exported bound exceeds destination dimension");
    }
    bounds.push_back(Bound{variable, is_lower, value});
    if (variable == rejected_variable
        && rejection == (is_lower ? LOWER : UPPER)) {
      empty = true;
      return false;
    }
    return true;
  }

public:
  bool empty;
  unsigned empty_notifications;
  std::vector<Bound> bounds;

  explicit Captured_Destination(dimension_type dim,
                                Rejection reject = NONE,
                                dimension_type reject_variable = 0)
    : dimension(dim), rejection(reject),
      rejected_variable(reject_variable), empty(false),
      empty_notifications(0), bounds() {
  }

  dimension_type space_dimension() const {
    return dimension;
  }

  void set_empty() {
    empty = true;
    ++empty_notifications;
  }

  bool restrict_upper(dimension_type variable, const Native& value) {
    return restrict_bound(variable, value, false);
  }

  bool restrict_lower(dimension_type variable, const Native& value) {
    return restrict_bound(variable, value, true);
  }

  template <typename Other>
  bool restrict_upper(dimension_type, const Other&) = delete;

  template <typename Other>
  bool restrict_lower(dimension_type, const Other&) = delete;
};

bool
has_bound(const Captured_Destination& dest, dimension_type variable,
          bool is_lower, const mpq_class& expected) {
  unsigned matches = 0;
  for (const auto& bound : dest.bounds) {
    if (bound.variable == variable && bound.is_lower == is_lower) {
      mpq_class actual;
      assign_r(actual, bound.value, ROUND_NOT_NEEDED);
      if (actual != expected) {
        nout << "Unexpected exported bound for dimension " << variable
             << ": " << actual << " instead of " << expected << std::endl;
        return false;
      }
      ++matches;
    }
  }
  return matches == 1;
}

bool
test01() {
  const Variable A(0), B(1), C(2);
  TOctagonal_Shape oct(3);
  oct.add_constraint(A >= -3);
  oct.add_constraint(A <= 7);
  oct.add_constraint(B <= 4);
  oct.add_constraint(C >= -2);
  // A larger destination must receive no bounds for its extra dimension.
  Captured_Destination dest(4);
  oct.export_interval_constraints(dest);
  return oct.OK() && !dest.empty && dest.empty_notifications == 0
    && dest.bounds.size() == 4
    && has_bound(dest, 0, true, -3) && has_bound(dest, 0, false, 7)
    && has_bound(dest, 1, false, 4) && has_bound(dest, 2, true, -2);
}

bool
test02() {
  const Variable A(0), B(1), C(2);
  TOctagonal_Shape oct(3);
  // Odd unary matrix entries represent half-integer bounds. Export rounds
  // them outward when the native coefficient type is integral.
  oct.add_constraint(2*A >= -3);
  oct.add_constraint(2*A <= 3);
  oct.add_constraint(2*B >= 1);
  oct.add_constraint(2*B <= 5);
  oct.add_constraint(2*C >= -5);
  oct.add_constraint(2*C <= -1);
  Captured_Destination dest(3);
  oct.export_interval_constraints(dest);
  const bool integral = std::numeric_limits<Native>::is_integer;
  return oct.OK() && !dest.empty && dest.empty_notifications == 0
    && dest.bounds.size() == 6
    && has_bound(dest, 0, true, integral ? mpq_class(-2) : mpq_class(-3, 2))
    && has_bound(dest, 0, false, integral ? mpq_class(2) : mpq_class(3, 2))
    && has_bound(dest, 1, true, integral ? mpq_class(0) : mpq_class(1, 2))
    && has_bound(dest, 1, false, integral ? mpq_class(3) : mpq_class(5, 2))
    && has_bound(dest, 2, true, integral ? mpq_class(-3) : mpq_class(-5, 2))
    && has_bound(dest, 2, false, integral ? mpq_class(0) : mpq_class(-1, 2));
}

bool
test03() {
  for (dimension_type dim : {0, 3}) {
    TOctagonal_Shape oct(dim, UNIVERSE);
    Captured_Destination dest(dim);
    oct.export_interval_constraints(dest);
    // Unbounded coordinates are omitted, rather than exporting a special
    // infinity encoding belonging to the internal Checked_Number policy.
    if (!oct.OK() || dest.empty || dest.empty_notifications != 0
        || !dest.bounds.empty()) {
      return false;
    }
  }
  return true;
}

bool
test04() {
  for (dimension_type dim : {0, 3}) {
    TOctagonal_Shape oct(dim, EMPTY);
    Captured_Destination dest(dim);
    oct.export_interval_constraints(dest);
    if (!oct.OK() || !dest.empty || dest.empty_notifications != 1
        || !dest.bounds.empty()) {
      return false;
    }
  }
  return true;
}

bool
test05() {
  const Variable A(0), B(1);
  TOctagonal_Shape oct(2);
  oct.add_constraint(A - B <= -1);
  oct.add_constraint(B - A <= 0);
  Captured_Destination dest(2);
  // Export must compute closure and detect this negative cycle before
  // passing any coordinate bounds to the destination.
  oct.export_interval_constraints(dest);
  return oct.OK() && oct.is_empty() && dest.empty
    && dest.empty_notifications == 1 && dest.bounds.empty();
}

bool
test06() {
  const Variable A(0), B(1);
  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= -3);
  oct.add_constraint(A <= 7);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B <= 4);
  Captured_Destination dest(2, Captured_Destination::UPPER, 1);
  oct.export_interval_constraints(dest);
  // Rejecting the first upper bound must suppress its matching lower bound
  // and all remaining dimensions. The destination has already marked empty.
  return oct.OK() && dest.empty && dest.empty_notifications == 0
    && dest.bounds.size() == 1 && has_bound(dest, 1, false, 4);
}

bool
test07() {
  const Variable A(0), B(1);
  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= -3);
  oct.add_constraint(A <= 7);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B <= 4);
  Captured_Destination dest(2, Captured_Destination::LOWER, 1);
  oct.export_interval_constraints(dest);
  return oct.OK() && dest.empty && dest.empty_notifications == 0
    && dest.bounds.size() == 2
    && has_bound(dest, 1, false, 4) && has_bound(dest, 1, true, -2);
}

bool
test08() {
  for (Degenerate_Element kind : {UNIVERSE, EMPTY}) {
    TOctagonal_Shape oct(2, kind);
    Captured_Destination dest(1);
    try {
      oct.export_interval_constraints(dest);
      return false;
    }
    catch (const std::invalid_argument&) {
      // Dimension rejection precedes both export and empty notification.
      if (!oct.OK() || dest.empty || dest.empty_notifications != 0
          || !dest.bounds.empty()) {
        return false;
      }
    }
  }
  return true;
}

bool
test09() {
  const Variable A(0), B(1);
  TOctagonal_Shape oct(2);
  oct.add_constraint(A - B <= 1);
  oct.add_constraint(A >= -1);
  oct.add_constraint(B <= 2);
  Captured_Destination dest(2);
  // Closure also supplies the implied A <= 3 and B >= -2 bounds.
  oct.export_interval_constraints(dest);
  return oct.OK() && !dest.empty && dest.empty_notifications == 0
    && dest.bounds.size() == 4
    && has_bound(dest, 0, true, -1) && has_bound(dest, 0, false, 3)
    && has_bound(dest, 1, true, -2) && has_bound(dest, 1, false, 2);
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
END_MAIN
