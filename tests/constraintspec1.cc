/* Public constraint and constraint-system contracts.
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
#include <algorithm>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000106
  @verifies PPL-SPEC-000109
  @verifies PPL-SPEC-000111
*/
using Terms = std::vector<int>;
/*!
  @verifies PPL-SPEC-000109
*/
using Point = std::vector<mpq_class>;
/* @verifies PPL-SPEC-000101
   @verifies PPL-SPEC-000102
   @verifies PPL-SPEC-000103
   @verifies PPL-SPEC-000104
   @verifies PPL-SPEC-000105
   @verifies PPL-SPEC-000106
   @verifies PPL-SPEC-000107
   @verifies PPL-SPEC-000108
   @verifies PPL-SPEC-000109
   @verifies PPL-SPEC-000110
   @verifies PPL-SPEC-000111
   @verifies PPL-SPEC-000112
   @verifies PPL-SPEC-000113
   @verifies PPL-SPEC-000114
   @verifies PPL-SPEC-000115
   @verifies PPL-SPEC-000116
   @verifies PPL-SPEC-000117
   @verifies PPL-SPEC-000118
   @verifies PPL-SPEC-000119
   @verifies PPL-SPEC-000120 */
const Representation representations[] = {DENSE, SPARSE};

/*!
  @verifies PPL-SPEC-000106
  @verifies PPL-SPEC-000109
  @verifies PPL-SPEC-000111
*/
enum Relation {
  EQ,
  GE,
  LE,
  GT,
  LT
};

/*!
  @verifies PPL-SPEC-000106
  @verifies PPL-SPEC-000109
  @verifies PPL-SPEC-000111
*/
mpz_class
integer_value(Coefficient_traits::const_reference value) {
#ifdef PPL_GMP_INTEGERS
  return value;
#else
  return mpz_class(std::to_string(value.raw_value()));
#endif
}

/*!
  @verifies PPL-SPEC-000101
  @verifies PPL-SPEC-000102
  @verifies PPL-SPEC-000103
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000105
  @verifies PPL-SPEC-000106
  @verifies PPL-SPEC-000107
  @verifies PPL-SPEC-000108
  @verifies PPL-SPEC-000109
  @verifies PPL-SPEC-000111
  @verifies PPL-SPEC-000119
*/
Linear_Expression
expression(const Terms& terms, Representation representation = SPARSE) {
  Linear_Expression e(representation);
  e.set_space_dimension(terms.size() - 1);
  e.set_inhomogeneous_term(Coefficient(terms[0]));
  for (dimension_type i = 1; i < terms.size(); ++i) {
    e.set_coefficient(Variable(i - 1), Coefficient(terms[i]));
  }
  return e;
}

/*!
  @verifies PPL-SPEC-000101
  @verifies PPL-SPEC-000102
  @verifies PPL-SPEC-000103
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000105
  @verifies PPL-SPEC-000106
  @verifies PPL-SPEC-000107
  @verifies PPL-SPEC-000108
  @verifies PPL-SPEC-000109
  @verifies PPL-SPEC-000111
  @verifies PPL-SPEC-000119
*/
Constraint
relation(const Linear_Expression& left, Relation kind,
         const Linear_Expression& right) {
  switch (kind) {
  case EQ:
    return left == right;
  case GE:
    return left >= right;
  case LE:
    return left <= right;
  case GT:
    return left > right;
  case LT:
    return left < right;
  }
  throw std::logic_error("Invalid test relation.");
}

/*!
  @verifies PPL-SPEC-000109
*/
bool
truth(const mpq_class& value, Relation kind) {
  switch (kind) {
  case EQ:
    return value == 0;
  case GE:
    return value >= 0;
  case LE:
    return value <= 0;
  case GT:
    return value > 0;
  case LT:
    return value < 0;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-000106
  @verifies PPL-SPEC-000109
  @verifies PPL-SPEC-000111
*/
mpq_class
evaluate(const Terms& terms, const Point& point) {
  mpq_class result(terms[0]);
  for (std::size_t i = 1; i < terms.size(); ++i) {
    result += mpq_class(terms[i]) * point[i - 1];
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000109
*/
bool
satisfied(const Constraint& c, const Point& point) {
  mpq_class result(integer_value(c.inhomogeneous_term()));
  for (dimension_type i = 0; i < c.space_dimension(); ++i) {
    result += mpq_class(integer_value(c.coefficient(Variable(i)))) * point[i];
  }
  return c.is_equality()            ? result == 0
         : c.is_strict_inequality() ? result > 0
                                    : result >= 0;
}

/*!
  @verifies PPL-SPEC-000110
  @verifies PPL-SPEC-000111
  @verifies PPL-SPEC-000114
  @verifies PPL-SPEC-000115
  @verifies PPL-SPEC-000116
  @verifies PPL-SPEC-000117
  @verifies PPL-SPEC-000118
  @verifies PPL-SPEC-000119
  @verifies PPL-SPEC-000120
*/
bool
satisfied(const Constraint_System& cs, const Point& point) {
  for (auto& element : cs) {
    if (!satisfied(element, point)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000106
  @verifies PPL-SPEC-000109
  @verifies PPL-SPEC-000111
*/
Point
sample(dimension_type dimension, unsigned number) {
  Point point(dimension);
  const mpq_class coordinates[] = {mpq_class(-2), mpq_class(-1),
                                   mpq_class(0),  mpq_class(1, 2),
                                   mpq_class(1),  mpq_class(2)};
  for (dimension_type i = 0; i < dimension; ++i) {
    point[i] = coordinates[number % 6];
    number /= 6;
  }
  return point;
}

/*!
  @verifies PPL-SPEC-000106
  @verifies PPL-SPEC-000109
  @verifies PPL-SPEC-000111
*/
bool
matches(const Constraint& c, const Terms& terms, Relation kind) {
  const Constraint::Type wanted_type = kind == EQ ? Constraint::EQUALITY
                                       : (kind == GT || kind == LT)
                                         ? Constraint::STRICT_INEQUALITY
                                         : Constraint::NONSTRICT_INEQUALITY;
  if (c.space_dimension() + 1 != terms.size() || c.type() != wanted_type ||
      !c.OK()) {
    return false;
  }
  unsigned points = 1;
  for (dimension_type i = 0; i < c.space_dimension() && points < 1300; ++i) {
    points *= 6;
  }
  for (unsigned n = 0; n < points; ++n) {
    const Point point = sample(c.space_dimension(), n);
    if (satisfied(c, point) != truth(evaluate(terms, point), kind)) {
      return false;
    }
  }
  // Explicitly hit each affine boundary, with rational neighbours on both
  // sides.
  for (dimension_type i = 1; i < terms.size(); ++i) {
    if (terms[i] != 0) {
      Point point(c.space_dimension(), mpq_class(0));
      mpq_class boundary(-terms[0], terms[i]);
      boundary.canonicalize();
      for (int direction : {-1, 0, 1}) {
        point[i - 1] = boundary + mpq_class(direction, 3);
        if (satisfied(c, point) != truth(evaluate(terms, point), kind)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000105
  @verifies PPL-SPEC-000107
  @verifies PPL-SPEC-000111
  @verifies PPL-SPEC-000119
*/
bool
same_public_coefficients(const Constraint& a, const Constraint& b) {
  if (a.space_dimension() != b.space_dimension() || a.type() != b.type() ||
      a.inhomogeneous_term() != b.inhomogeneous_term()) {
    return false;
  }
  for (dimension_type i = 0; i < a.space_dimension(); ++i) {
    if (a.coefficient(Variable(i)) != b.coefficient(Variable(i))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000101 Checks rational equality and inequality
   meanings.
    @verifies PPL-SPEC-000102 Checks all 20 relation construction overloads.
 */
bool
relational_construction_has_independent_rational_meaning() {
  const Terms a{2, -3, 0, 1}, b{-2, 0, 2};
  const Terms difference{4, -3, -2, 1};
  const Variable x(0), z(2);
  const Coefficient n(-2);
  for (Representation r : representations) {
    for (Representation s : representations) {
      const Linear_Expression left = expression(a, r),
                              right = expression(b, s);
      for (Relation kind : {EQ, GE, LE, GT, LT}) {
        const Constraint c = relation(left, kind, right);
        if (!matches(c, difference, kind) || c.representation() != SPARSE) {
          return false;
        }
      }
      const Constraint vv[] = {x == z, x >= z, x <= z, x > z, x < z};
      const Constraint en[] = {left == n, left >= n, left <= n, left > n,
                               left < n};
      const Constraint ne[] = {n == left, n >= left, n <= left, n > left,
                               n < left};
      const Relation kinds[] = {EQ, GE, LE, GT, LT};
      for (unsigned i = 0; i < 5; ++i) {
        if (!matches(vv[i], Terms{0, 1, 0, -1}, kinds[i]) ||
            !matches(en[i], Terms{4, -3, 0, 1}, kinds[i]) ||
            !matches(ne[i], Terms{-4, 3, 0, -1}, kinds[i])) {
          return false;
        }
      }
      if (left.space_dimension() != 3 || right.space_dimension() != 2 ||
          left.coefficient(x) != -3 || right.inhomogeneous_term() != -2) {
        return false;
      }
    }
  }
  // The same variables in reverse order cover equality's ordering branch.
  return matches(z == x, Terms{0, -1, 0, 1}, EQ) &&
         matches(z >= x, Terms{0, -1, 0, 1}, GE) &&
         matches(z > x, Terms{0, -1, 0, 1}, GT);
}

/*! @verifies PPL-SPEC-000102 Checks primitive closed coefficients and
   equality sign conventions.
    @verifies PPL-SPEC-000103 Checks default and shared zero-dimensional
   relations.
    @verifies PPL-SPEC-000108 Checks every constant sign and all relation
   types. */
bool
constant_classification_and_normalization() {
  static_assert(Constraint::default_representation == SPARSE);
  if (!Constraint::zero_dim_false().is_inconsistent() ||
      !Constraint::zero_dim_positivity().is_tautological() ||
      Constraint::zero_dim_false().space_dimension() != 0) {
    return false;
  }
  for (Representation r : representations) {
    const Constraint initial(r);
    if (!matches(initial, Terms{0}, GE) || !initial.is_tautological() ||
        initial.representation() != r) {
      return false;
    }
    for (dimension_type dimension : {dimension_type(0), dimension_type(3)}) {
      for (int constant : {-3, 0, 4}) {
        for (Relation kind : {EQ, GE, GT}) {
          Terms terms(dimension + 1, 0);
          terms[0] = constant;
          Constraint c = relation(expression(terms, r), kind,
                                  Linear_Expression(Coefficient(0)));
          if (c.is_tautological() != truth(mpq_class(constant), kind) ||
              c.is_inconsistent() == truth(mpq_class(constant), kind) ||
              !matches(c, terms, kind)) {
            return false;
          }
        }
      }
    }
    const Linear_Expression scaled = expression(Terms{-6, 0, -4, 2}, r);
    const Constraint equality = scaled == 0, inequality = scaled >= 0;
    if (equality.coefficient(Variable(1)) != 2 ||
        equality.inhomogeneous_term() != 3 ||
        inequality.coefficient(Variable(1)) != -2 ||
        inequality.inhomogeneous_term() != -3) {
      return false;
    }
    for (Relation kind : {EQ, GE, GT}) {
      const Constraint nonconstant =
        relation(scaled, kind, Linear_Expression(Coefficient(0)));
      if (nonconstant.is_tautological() || nonconstant.is_inconsistent()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000104 Checks owning copies, copy assignment and both
   swaps.
    @verifies PPL-SPEC-000105 Checks exact coefficient preservation during
   conversion.
    @verifies PPL-SPEC-000107 Checks kinds, coefficient bounds and independent
   expression views. */
bool
owned_constraints_representations_and_views() {
  for (Relation kind : {EQ, GE, GT}) {
    for (Representation r : representations) {
      for (Representation s : representations) {
        Constraint source = relation(expression(Terms{-2, 0, 3, -1}, r), kind,
                                     Linear_Expression(Coefficient(0)));
        source.set_representation(r);
        Constraint copy(source), changed(source, s), target;
        if (!same_public_coefficients(copy, source) ||
            !same_public_coefficients(changed, source) ||
            copy.representation() != r || changed.representation() != s ||
            &(target = source) != &target || target.representation() != r) {
          return false;
        }
        Constraint& alias = target;
        if (&(target = alias) != &target ||
            !same_public_coefficients(target, source)) {
          return false;
        }
        Constraint moved(std::move(source));
        if (!same_public_coefficients(moved, source) ||
            &(target = std::move(source)) != &target ||
            !same_public_coefficients(target, source)) {
          return false;
        }
        const auto view = source.expression();
        Linear_Expression materialized(view);
        if (materialized.space_dimension() != source.space_dimension() ||
            materialized.inhomogeneous_term() !=
              source.inhomogeneous_term()) {
          return false;
        }
        for (dimension_type i = 0; i < source.space_dimension(); ++i) {
          if (materialized.coefficient(Variable(i)) !=
              source.coefficient(Variable(i))) {
            return false;
          }
        }
        if (source.is_equality() != (kind == EQ) ||
            source.is_inequality() != (kind != EQ) ||
            source.is_strict_inequality() != (kind == GT) ||
            source.is_nonstrict_inequality() != (kind == GE)) {
          return false;
        }
        for (dimension_type index :
             {source.space_dimension(), dimension_type(7)}) {
          try {
            (void)source.coefficient(Variable(index));
            return false;
          } catch (const std::invalid_argument&) {
          }
        }
        source.set_representation(s);
        source.set_representation(s);
        if (!same_public_coefficients(source, copy) ||
            source.representation() != s) {
          return false;
        }
        source.set_space_dimension(1);
        if (copy.space_dimension() != 3 ||
            materialized.space_dimension() != 3) {
          return false;
        }
        source.m_swap(copy);
        swap(source, copy);
        source.m_swap(source);
        swap(source, source);
        if (source.space_dimension() != 1 || copy.space_dimension() != 3) {
          return false;
        }
        std::unique_ptr<Constraint> survivor;
        {
          Constraint owner(copy);
          survivor.reset(new Constraint(owner));
        }
        if (!same_public_coefficients(*survivor, copy)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000106 Checks public dimensions and relation-preserving
 * coordinate transformations. */
bool
constraint_coordinate_transformations() {
  const Terms original{-2, 2, 0, -3, 1, 0};
  if (Constraint::max_space_dimension() !=
      Linear_Expression::max_space_dimension()) {
    return false;
  }
  for (Relation kind : {EQ, GE, GT}) {
    for (Representation r : representations) {
      Constraint c = relation(expression(original, r), kind,
                              Linear_Expression(Coefficient(0)));
      c.set_representation(r);
      for (Representation s : representations) {
        Constraint shrunk(c, dimension_type(2), s),
          extended(c, dimension_type(7), s);
        if (!matches(shrunk, Terms{-2, 2, 0}, kind) ||
            !matches(extended, Terms{-2, 2, 0, -3, 1, 0, 0, 0}, kind) ||
            shrunk.representation() != s || extended.representation() != s) {
          return false;
        }
      }
      Constraint resized(c, dimension_type(2));
      resized.set_space_dimension(5);
      if (!matches(resized, Terms{-2, 2, 0, 0, 0, 0}, kind) ||
          resized.representation() != r) {
        return false;
      }
      resized.set_space_dimension(0);
      if (!matches(resized, Terms{-2}, kind)) {
        return false;
      }
      Constraint transformed(c);
      transformed.swap_space_dimensions(Variable(0), Variable(3));
      if (!matches(transformed, Terms{-2, 1, 0, -3, 2, 0}, kind)) {
        return false;
      }
      transformed = c;
      transformed.permute_space_dimensions(
        {Variable(0), Variable(2), Variable(3)});
      if (!matches(transformed, Terms{-2, 1, 0, 2, -3, 0}, kind)) {
        return false;
      }
      transformed.permute_space_dimensions({});
      transformed.permute_space_dimensions({Variable(1)});
      Variables_Set removed;
      removed.insert(Variable(1));
      removed.insert(Variable(3));
      transformed = c;
      if (!transformed.remove_space_dimensions(removed) ||
          !matches(transformed, Terms{-2, 2, -3, 0}, kind) ||
          !transformed.remove_space_dimensions(Variables_Set())) {
        return false;
      }
      removed = Variables_Set(Variable(0), Variable(2));
      if (!transformed.remove_space_dimensions(removed) ||
          !matches(transformed, Terms{-2}, kind)) {
        return false;
      }
      for (dimension_type insertion :
           {dimension_type(0), dimension_type(2), dimension_type(5)}) {
        transformed = c;
        transformed.shift_space_dimensions(Variable(insertion), 0);
        if (!matches(transformed, original, kind)) {
          return false;
        }
        transformed.shift_space_dimensions(Variable(insertion), 2);
        Terms shifted = original;
        shifted.insert(shifted.begin() + insertion + 1, 2, 0);
        if (!matches(transformed, shifted, kind) ||
            transformed.representation() != r) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000109 Checks equivalence, identity and differences
 * against mathematical relations. */
bool
constraint_equivalence_and_identity() {
  for (Relation kind : {EQ, GE, GT}) {
    const Constraint a = relation(expression(Terms{2, -3, 0, 1}), kind,
                                  Linear_Expression(Coefficient(0)));
    const Constraint scaled = relation(expression(Terms{4, -6, 0, 2}), kind,
                                       Linear_Expression(Coefficient(0)));
    const Constraint different =
      relation(expression(Terms{3, -3, 0, 1}), kind,
               Linear_Expression(Coefficient(0)));
    Constraint copied(a, DENSE), dimensioned(a, dimension_type(4));
    if (!a.is_equivalent_to(scaled) || !(a == scaled) || a != scaled ||
        !a.is_equal_to(copied) || !a.is_equivalent_to(copied) ||
        a.is_equivalent_to(different) || a.is_equivalent_to(dimensioned)) {
      return false;
    }
    if (kind == EQ) {
      const Constraint opposite = expression(Terms{-2, 3, 0, -1}) == 0;
      if (!a.is_equivalent_to(opposite)) {
        return false;
      }
    }
  }
  const Constraint true_equal = Linear_Expression(Coefficient(0)) == 0;
  const Constraint true_strict = Linear_Expression(Coefficient(1)) > 0;
  const Constraint false_equal = Linear_Expression(Coefficient(1)) == 0;
  const Constraint false_strict = Linear_Expression(Coefficient(0)) > 0;
  return true_equal.is_equivalent_to(true_strict) &&
         false_equal.is_equivalent_to(false_strict) &&
         !true_equal.is_equivalent_to(false_equal);
}

/*! @verifies PPL-SPEC-000110 Checks equality congruence conversion and
   proper-congruence rejection.
    @verifies PPL-SPEC-000120 Checks equality extraction with preserved
   ambient dimensions. */
bool
congruence_equality_conversion() {
  const Variable x(0), y(1), z(3);
  const Congruence equality = (2 * x - 4 * y == 6) / 0;
  const Congruence proper = (z %= 1) / 3;
  for (Representation r : representations) {
    Constraint converted(equality, r);
    if (!matches(converted, Terms{-6, 2, -4}, EQ) ||
        converted.representation() != r) {
      return false;
    }
    try {
      Constraint rejected(proper, r);
      return false;
    } catch (const std::invalid_argument&) {
    }
    Congruence_System source;
    source.insert(equality);
    source.insert(proper);
    Constraint_System extracted(source, r);
    if (extracted.space_dimension() != 4 || extracted.representation() != r) {
      return false;
    }
    for (unsigned n = 0; n < 400; ++n) {
      const Point point = sample(4, n);
      if (satisfied(extracted, point) != (2 * point[0] - 4 * point[1] == 6)) {
        return false;
      }
    }
    Congruence_System periodic(proper);
    Constraint_System no_equalities(periodic, r);
    if (!no_equalities.empty() || no_equalities.space_dimension() != 4) {
      return false;
    }
  }
  return equality.is_equality() && !proper.is_equality();
}

/*!
  @verifies PPL-SPEC-000111
  @verifies PPL-SPEC-000114
  @verifies PPL-SPEC-000115
  @verifies PPL-SPEC-000116
  @verifies PPL-SPEC-000117
  @verifies PPL-SPEC-000118
  @verifies PPL-SPEC-000119
*/
bool
system_matches(const Constraint_System& cs, dimension_type dimension) {
  if (cs.space_dimension() != dimension || !cs.OK()) {
    return false;
  }
  for (unsigned n = 0; n < 400; ++n) {
    const Point point = sample(dimension, n);
    if (satisfied(cs, point) !=
        (point[0] >= 0 && point[0] <= 2 && point[2] > point[0])) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000111
  @verifies PPL-SPEC-000115
  @verifies PPL-SPEC-000118
  @verifies PPL-SPEC-000119
*/
Constraint_System
sample_system(Representation representation) {
  const Variable x(0), z(2);
  Constraint_System cs(representation);
  cs.insert(x >= 0);
  cs.insert(x <= 2);
  cs.insert(z > x);
  return cs;
}

/*! @verifies PPL-SPEC-000114 Checks conjunction, default/singleton
   construction and shared contradiction.
    @verifies PPL-SPEC-000116 Checks insertion dimension alignment, duplicates
   and clearing.
    @verifies PPL-SPEC-000117 Checks container emptiness and retained row
   kinds. */
bool
constraint_system_conjunction_and_classification() {
  static_assert(Constraint_System::default_representation == SPARSE);
  const Variable x(0), z(2);
  if (Constraint_System::max_space_dimension() !=
        Constraint::max_space_dimension() ||
      Constraint_System::zero_dim_empty().empty() ||
      satisfied(Constraint_System::zero_dim_empty(), Point())) {
    return false;
  }
  for (Representation r : representations) {
    Constraint_System cs(r);
    if (!cs.empty() || cs.space_dimension() != 0 || !satisfied(cs, Point()) ||
        cs.has_equalities() || cs.has_strict_inequalities()) {
      return false;
    }
    cs.set_space_dimension(4);
    if (!cs.empty() || cs.space_dimension() != 4) {
      return false;
    }
    cs.clear();
    Constraint input = x >= 0;
    cs.insert(input);
    cs.insert(x <= 2);
    cs.insert(z > x);
    cs.insert(input);
    cs.insert(Constraint::zero_dim_positivity());
    if (!system_matches(cs, 3) || !cs.has_strict_inequalities() ||
        cs.has_equalities() || input.space_dimension() != 1) {
      return false;
    }
    cs.insert(x == 1);
    if (!cs.has_equalities()) {
      return false;
    }
    cs.clear();
    if (!cs.empty() || cs.space_dimension() != 0 ||
        cs.representation() != r) {
      return false;
    }
    cs.insert(Linear_Expression(Coefficient(0)) == 0);
    if (!cs.empty() || !cs.has_equalities()) {
      return false;
    }
    cs.clear();
    cs.insert(Linear_Expression(Coefficient(1)) > 0);
    if (!cs.empty() || cs.has_strict_inequalities()) {
      return false;
    }
    cs.clear();
    cs.insert(x >= 1);
    cs.insert(x <= 0);
    if (cs.empty()) {
      return false;
    }
    for (unsigned n = 0; n < 6; ++n) {
      if (satisfied(cs, sample(1, n))) {
        return false;
      }
    }
    Constraint_System singleton(input, r);
    input.set_space_dimension(0);
    if (singleton.space_dimension() != 1 || singleton.empty()) {
      return false;
    }
    Constraint_System resized(x + z == 1, r);
    resized.set_space_dimension(1);
    if (!matches(*resized.begin(), Terms{-1, 1}, EQ)) {
      return false;
    }
    resized.set_space_dimension(3);
    if (!matches(*resized.begin(), Terms{-1, 1, 0, 0}, EQ)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000115 Checks independent system values, swaps and
   storage conversion.
    @verifies PPL-SPEC-000118 Checks filtered read-only forward iterator
   semantics. */
bool
constraint_system_values_and_iterators() {
  for (Representation r : representations) {
    for (Representation s : representations) {
      Constraint_System source = sample_system(r);
      Constraint_System copied(source), converted(source, s), assigned;
      if (!system_matches(copied, 3) || !system_matches(converted, 3) ||
          copied.representation() != r || converted.representation() != s ||
          &(assigned = source) != &assigned ||
          assigned.representation() != r) {
        return false;
      }
      Constraint_System& alias = assigned;
      if (&(assigned = alias) != &assigned || !system_matches(assigned, 3)) {
        return false;
      }
      Constraint_System moved(std::move(source));
      if (!system_matches(moved, 3) || !system_matches(source, 3) ||
          &(assigned = std::move(source)) != &assigned ||
          !system_matches(source, 3)) {
        return false;
      }
      source.set_representation(s);
      source.set_representation(s);
      if (!system_matches(source, 3) || source.representation() != s) {
        return false;
      }
      for (auto& element : source) {
        if (element.representation() != s || element.space_dimension() != 3 ||
            element.is_tautological()) {
          return false;
        }
      }
      auto first = source.begin(), copy(first);
      Constraint_System::const_iterator default_position,
        default_copy(default_position);
      if (&(default_copy = first) != &default_copy || default_copy != first ||
          &*first != first.operator->()) {
        return false;
      }
      auto old = first++;
      if (old != copy || first == old || &++first != &first) {
        return false;
      }
      std::unique_ptr<Constraint_System> surviving;
      {
        const Constraint_System owner(source);
        surviving.reset(new Constraint_System(owner));
      }
      source.clear();
      if (!system_matches(*surviving, 3) || !system_matches(copied, 3)) {
        return false;
      }
      source.m_swap(copied);
      swap(source, copied);
      source.m_swap(source);
      swap(source, source);
      if (!source.empty() || !system_matches(copied, 3)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Scoped capture for no-argument serialization checks.
  @verifies PPL-SPEC-000111
  @verifies PPL-SPEC-000119
*/
class Error_Output {
public:
  /*!
    \brief Scoped capture for no-argument serialization checks.
    \param sink Stream receiving the controlled output.
    @verifies PPL-SPEC-000111
    @verifies PPL-SPEC-000119
  */
  explicit Error_Output(std::ostream& sink)
    : saved(std::cerr.rdbuf(sink.rdbuf())) {
  }

  /*!
    \brief Scoped capture for no-argument serialization checks.
    @verifies PPL-SPEC-000111
    @verifies PPL-SPEC-000119
  */
  ~Error_Output() {
    std::cerr.rdbuf(saved);
  }

private:
  std::streambuf* saved;
};

/*! @verifies PPL-SPEC-000111 Checks constraint round trips, malformed tokens
   and replacement after failure.
    @verifies PPL-SPEC-000119 Checks system round trips, dimensions and
   encoded representations. */
bool
reloadable_constraints_and_systems() {
  for (Representation r : representations) {
    for (Representation s : representations) {
      for (Relation kind : {EQ, GE, GT}) {
        const Constraint original =
          relation(expression(Terms{2, -3, 0, 1}, r), kind,
                   Linear_Expression(Coefficient(0)));
        std::ostringstream output, error;
        original.ascii_dump(output);
        {
          Error_Output redirect(error);
          original.ascii_dump();
        }
        if (error.str() != output.str()) {
          return false;
        }
        std::istringstream input(output.str() + " trailing");
        Constraint loaded(s);
        std::string trailing;
        if (!loaded.ascii_load(input) ||
            !same_public_coefficients(loaded, original) ||
            loaded.representation() != s || !(input >> trailing) ||
            trailing != "trailing") {
          return false;
        }
        // Also load into an already NNC row: repeated NNC records must not
        // depend on a preceding promotion from the default closed topology.
        Constraint nnc(Variable(0) > 0, s);
        std::istringstream repeated(output.str() + " trailing");
        if (!nnc.ascii_load(repeated) ||
            !same_public_coefficients(nnc, original) ||
            nnc.representation() != s || !(repeated >> trailing) ||
            trailing != "trailing") {
          return false;
        }
      }
      for (bool populated : {false, true}) {
        Constraint_System original(r);
        if (populated) {
          original = sample_system(r);
        } else {
          original.set_space_dimension(4);
        }
        std::ostringstream output, error;
        original.ascii_dump(output);
        {
          Error_Output redirect(error);
          original.ascii_dump();
        }
        if (error.str() != output.str()) {
          return false;
        }
        Constraint_System loaded(s);
        std::istringstream input(output.str());
        if (!loaded.ascii_load(input) || loaded.representation() != r ||
            loaded.space_dimension() != original.space_dimension()) {
          return false;
        }
        if (populated ? !system_matches(loaded, 3) : !loaded.empty()) {
          return false;
        }
      }
    }
  }
  for (const char* invalid : {"", "size", "size 2 0", "size 1 0 nonsense (C)",
                              "size 1 0 >= bad", "size 1 0 > (C)"}) {
    Constraint target;
    std::istringstream input(invalid);
    if (target.ascii_load(input)) {
      return false;
    }
    std::istringstream good("size 2 -1 1 >= (C)");
    if (!target.ascii_load(good) || !matches(target, Terms{-1, 1}, GE)) {
      return false;
    }
  }
  for (const char* invalid :
       {"", "not_topology", "topology bad", "topology NECESSARILY_CLOSED",
        "topology NECESSARILY_CLOSED 0 wrong"}) {
    Constraint_System target;
    std::istringstream input(invalid);
    if (target.ascii_load(input)) {
      return false;
    }
    const Constraint_System source = sample_system(SPARSE);
    std::ostringstream output;
    source.ascii_dump(output);
    std::istringstream good(output.str());
    if (!target.ascii_load(good) || !system_matches(target, 3)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000111 Checks expression rejection before suffix
   parsing and complete replacement after early and later failures. */
bool
failed_expression_stops_constraint_reload() {
  for (Representation r : representations) {
    for (const char* prefix : {"nonsense", "size 0"}) {
      Constraint target(relation(expression(Terms{-1, 1}, r), GE,
                                 Linear_Expression(Coefficient(0))),
                        r);
      std::istringstream input(std::string(prefix) + " = (C) trailing");
      if (target.ascii_load(input)) {
        return false;
      }
      std::string kind, topology, trailing;
      if (!(input >> kind >> topology >> trailing) || kind != "=" ||
          topology != "(C)" || trailing != "trailing") {
        return false;
      }
      std::istringstream good("size 2 -1 1 >= (C)");
      if (!target.ascii_load(good) || target.representation() != r ||
          !matches(target, Terms{-1, 1}, GE)) {
        return false;
      }
    }
    for (const char* invalid :
         {"size 2 bad 1 = (C)", "size 2 -1 1 = broken"}) {
      Constraint target(r);
      std::istringstream input(invalid);
      if (target.ascii_load(input)) {
        return false;
      }
      // Failure can leave partial fields. Inspect only after full
      // replacement.
      std::istringstream good("size 2 -1 1 >= (C)");
      if (!target.ascii_load(good) || target.representation() != r ||
          !matches(target, Terms{-1, 1}, GE)) {
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000112 */
void
indexed_formatter(std::ostream& stream, Variable v) {
  stream << 'v' << v.id();
}

/*!
  \brief Scoped variable formatter for readable descriptor output checks.
  @verifies PPL-SPEC-000112
*/
class Coordinate_Formatter {
public:
  /*!
    \brief Scoped variable formatter for readable descriptor output checks.
    @verifies PPL-SPEC-000112
  */
  Coordinate_Formatter() : saved(Variable::get_output_function()) {
    Variable::set_output_function(indexed_formatter);
  }

  /*!
    \brief Scoped variable formatter for readable descriptor output checks.
    @verifies PPL-SPEC-000112
  */
  ~Coordinate_Formatter() {
    Variable::set_output_function(saved);
  }

private:
  Variable::output_function_type* saved;
};

/*! @verifies PPL-SPEC-000112 Checks literal relation/type displays and system
   separators.
    @verifies PPL-SPEC-000113 Checks invariants, accounting and query
   preservation. */
bool
constraint_output_and_storage_queries() {
  Coordinate_Formatter names;
  const Variable x(0), z(2);
  const Constraint examples[] = {x - 2 * z == 3, x - 2 * z >= 3,
                                 x - 2 * z > 3};
  const char* displayed[] = {"v0 - 2*v2 = 3", "v0 - 2*v2 >= 3",
                             "v0 - 2*v2 > 3"};
  const char* types[] = {"EQUALITY", "NONSTRICT_INEQUALITY",
                         "STRICT_INEQUALITY"};
  for (unsigned i = 0; i < 3; ++i) {
    std::ostringstream output, type, error;
    if (&IO_Operators::operator<<(output, examples[i]) != &output ||
        output.str() != displayed[i] ||
        &IO_Operators::operator<<(type, examples[i].type()) != &type ||
        type.str() != types[i]) {
      return false;
    }
    {
      Error_Output redirect(error);
      examples[i].print();
    }
    if (error.str() != displayed[i] || !examples[i].OK() ||
        examples[i].total_memory_in_bytes() !=
          sizeof(Constraint) + examples[i].external_memory_in_bytes()) {
      return false;
    }
  }
  for (Representation r : representations) {
    Constraint_System cs(r);
    std::ostringstream empty;
    if (&IO_Operators::operator<<(empty, cs) != &empty ||
        empty.str() != "true") {
      return false;
    }
    cs.insert(x >= 0);
    cs.insert(z > x);
    std::ostringstream output, expected, error;
    bool first = true;
    for (auto& element : cs) {
      if (!first) {
        expected << ", ";
      }
      first = false;
      IO_Operators::operator<<(expected, element);
    }
    IO_Operators::operator<<(output, cs);
    {
      Error_Output redirect(error);
      cs.print();
    }
    if (output.str() != expected.str() || error.str() != expected.str() ||
        !cs.OK() ||
        cs.total_memory_in_bytes() !=
          sizeof(cs) + cs.external_memory_in_bytes()) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000109
*/
Constraint
comparison_topology(Constraint row, bool nnc, Representation storage) {
  row.set_representation(storage);
  if (nnc && !row.is_strict_inequality()) {
    Linear_System<Constraint> carrier(NECESSARILY_CLOSED, storage);
    carrier.insert(row);
    carrier.set_not_necessarily_closed();
    return carrier[0];
  }
  return row;
}

/*!
  @verifies PPL-SPEC-000109
*/
bool
constraint_comparison_pair(const Constraint& left, const Constraint& right,
                           bool expected) {
  const Constraint saved_left(left), saved_right(right);
  const bool result = left.is_equivalent_to(right) == expected &&
                      right.is_equivalent_to(left) == expected &&
                      (left == right) == expected &&
                      (left != right) != expected;
  return result && left.is_equal_to(saved_left) &&
         right.is_equal_to(saved_right) &&
         left.representation() == saved_left.representation() &&
         right.representation() == saved_right.representation();
}

/*! @verifies PPL-SPEC-000109 Checks same-dimensional constant satisfying sets
    across relation kinds, closed/NNC rows, storage and both query orders. */
bool
constant_constraint_equivalence_uses_truth() {
  for (Representation storage : representations) {
    for (dimension_type dimension : {dimension_type(0), dimension_type(2)}) {
      for (Relation left_kind : {EQ, GE, GT}) {
        for (int left_constant : {-1, 0, 1}) {
          Terms left_terms(dimension + 1, 0);
          left_terms[0] = left_constant;
          const Constraint left = comparison_topology(
            relation(expression(left_terms), left_kind, Linear_Expression(0)),
            false, storage);
          if (satisfied(left, Point(dimension, mpq_class(0))) !=
              truth(mpq_class(left_constant), left_kind)) {
            return false;
          }
          for (Relation right_kind : {EQ, GE, GT}) {
            for (int right_constant : {-1, 0, 1}) {
              Terms right_terms(dimension + 1, 0);
              right_terms[0] = right_constant;
              const Constraint right = comparison_topology(
                relation(expression(right_terms), right_kind,
                         Linear_Expression(0)),
                true, storage == DENSE ? SPARSE : DENSE);
              const bool expected =
                truth(mpq_class(left_constant), left_kind) ==
                truth(mpq_class(right_constant), right_kind);
              if (satisfied(right, Point(dimension, mpq_class(0))) !=
                    truth(mpq_class(right_constant), right_kind) ||
                  !constraint_comparison_pair(left, right, expected)) {
                return false;
              }
            }
          }
          const Constraint larger(left, dimension + 1);
          if (!constraint_comparison_pair(left, larger, false)) {
            return false;
          }
          if (dimension != 0) {
            Terms nonconstant(dimension + 1, 0);
            nonconstant[1] = 1;
            const Constraint cut = comparison_topology(
              expression(nonconstant) >= 0, true, storage);
            if (!constraint_comparison_pair(left, cut, false)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000109 Checks ordinary coefficients and affine
   boundaries survive hidden-topology differences without conflating
   strictness. */
bool
constraint_equivalence_ignores_zero_epsilon() {
  for (Representation storage : representations) {
    for (Relation kind : {EQ, GE, GT}) {
      const Constraint first = comparison_topology(
        relation(expression(Terms{-2, 2, 0}), kind, Linear_Expression(0)),
        false, storage);
      const Constraint scaled = comparison_topology(
        relation(expression(Terms{-4, 4, 0}), kind, Linear_Expression(0)),
        true, storage == DENSE ? SPARSE : DENSE);
      const Constraint shifted = comparison_topology(
        relation(expression(Terms{-3, 2, 0}), kind, Linear_Expression(0)),
        true, storage);
      const Constraint opposite = comparison_topology(
        relation(expression(Terms{2, -2, 0}), kind, Linear_Expression(0)),
        true, storage);
      if (!matches(first, Terms{-2, 2, 0}, kind) ||
          !matches(scaled, Terms{-4, 4, 0}, kind) ||
          !matches(shifted, Terms{-3, 2, 0}, kind) ||
          !constraint_comparison_pair(first, scaled, true) ||
          !constraint_comparison_pair(first, shifted, false) ||
          !constraint_comparison_pair(first, opposite, kind == EQ)) {
        return false;
      }
    }
  }
  const Constraint closed = expression(Terms{-1, 1}) >= 0;
  const Constraint open = expression(Terms{-1, 1}) > 0;
  return !satisfied(open, Point{mpq_class(1)}) &&
         satisfied(closed, Point{mpq_class(1)}) &&
         constraint_comparison_pair(closed, open, false);
}


/*!
  @verifies PPL-SPEC-000111
*/
std::string
constraint_record_expression(Representation storage, const Terms& terms) {
  std::ostringstream out;
  expression(terms, storage).ascii_dump(out);
  return out.str();
}

/*! @verifies PPL-SPEC-000111 */
bool
constraint_reload_rejects_missing_or_equality_epsilon() {
  const Variable x(0);
  for (Representation source : representations) {
    const Constraint replacement(x == 1, source);
    std::ostringstream valid;
    replacement.ascii_dump(valid);
    for (Representation target : representations) {
      const std::vector<std::string> bad = {
        constraint_record_expression(source, Terms{0}) + " = (NNC)\n",
        constraint_record_expression(source, Terms{0}) + " >= (NNC)\n",
        constraint_record_expression(source, Terms{0}) + " > (NNC)\n",
        constraint_record_expression(source, Terms{0, 1, 1}) + " = (NNC)\n",
        constraint_record_expression(source, Terms{0, 1, -1}) + " = (NNC)\n",
        constraint_record_expression(source, Terms{0, 1, 0}) + " > (NNC)\n",
        constraint_record_expression(source, Terms{0, 1, -1}) + " >= (NNC)\n",
        constraint_record_expression(source, Terms{0, 1}) + " > (C)\n",
        constraint_record_expression(source, Terms{-4, 2}) + " >= (C)\n"};
      for (const auto& record : bad) {
        Constraint value(x >= 0, target);
        std::istringstream rejected(record);
        if (value.ascii_load(rejected)) {
          return false;
        }
        // A failed load permits complete replacement before value queries.
        std::istringstream input(valid.str() + " END");
        std::string suffix;
        if (!value.ascii_load(input) || !value.OK()
            || value.representation() != target
            || !value.is_equal_to(replacement)
            || !(input >> suffix) || suffix != "END") {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000111 */
bool
constraint_reload_retains_internal_epsilon_bounds() {
  const Variable x(0), y(1);
  for (Representation source : representations) {
    Constraint_System nnc(source);
    nnc.insert(x > 0);
    nnc.insert(y == 0);
    std::vector<Constraint> originals = {
      Constraint(Constraint::epsilon_geq_zero(), source),
      Constraint(Constraint::epsilon_leq_one(), source),
      Constraint(x >= 0, source), Constraint(x == 1, source),
      Constraint(x > 0, source)};
    for (const Constraint& c : nnc) {
      originals.push_back(c);
    }
    for (Representation target : representations) {
      for (const Constraint& original : originals) {
        std::ostringstream record;
        original.ascii_dump(record);
        Constraint value(x == 2, target);
        std::istringstream input(record.str() + " END");
        std::string suffix;
        if (!value.ascii_load(input) || !value.OK()
            || value.representation() != target
            || !value.is_equal_to(original)
            || !(input >> suffix) || suffix != "END") {
          return false;
        }
      }
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-000119 */
bool
constraint_system_reload_checks_dimension_limits() {
  const dimension_type maximum = Constraint_System::max_space_dimension();
  if (maximum >= not_a_dimension()) {
    return false;
  }
  for (Representation source : {DENSE, SPARSE}) {
    const Constraint_System empty(source);
    std::ostringstream header;
    empty.ascii_dump(header);
    const std::string framed = header.str();
    const auto first = framed.find(" x ") + 3;
    const auto last = framed.find_first_not_of("0123456789", first);
    Constraint_System original(source);
    original.insert(Constraint(Variable(0) >= 1, source));
    std::ostringstream valid;
    original.ascii_dump(valid);
    for (Representation target : {DENSE, SPARSE}) {
      for (dimension_type dimension : {dimension_type(0), dimension_type(1),
                                      dimension_type(3), maximum, maximum + 1,
                                      not_a_dimension()}) {
        std::string record = framed;
        record.replace(first, last - first, std::to_string(dimension));
        Constraint_System value(target);
        std::istringstream input(record + " END");
        const bool loaded = value.ascii_load(input);
        if (loaded != (dimension <= maximum)) {
          return false;
        }
        std::string suffix;
        if (loaded && (!value.OK() || value.space_dimension() != dimension
                       || value.representation() != source
                       || !(input >> suffix) || suffix != "END")) {
          return false;
        }
        std::istringstream replacement(valid.str() + " END");
        if (!value.ascii_load(replacement) || !value.OK()
            || value.representation() != source
            || !(replacement >> suffix) || suffix != "END") {
          return false;
        }
        std::ostringstream restored;
        value.ascii_dump(restored);
        if (restored.str() != valid.str()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000116 Checks const and borrowed row insertion across
    representation, topology, epsilon placement and dimension growth. */
bool
copied_system_rows_preserve_geometry_and_sources() {
  for (Representation target : {DENSE, SPARSE})
    for (Representation source : {DENSE, SPARSE})
      for (bool strict_seed : {false, true})
        for (bool strict_row : {false, true})
          for (dimension_type n : {1U, 7U})
            for (dimension_type row_dim : {1U, 7U}) {
              Constraint_System cs(target);
              cs.set_space_dimension(n);
              cs.insert(strict_seed ? Constraint(Variable(0) > -4)
                                    : Constraint(Variable(0) >= -4));
              Linear_Expression e(source);
              e.set_space_dimension(row_dim);
              e.set_coefficient(Variable(0), 1);
              e.set_inhomogeneous_term(2);
              const Constraint c(strict_row ? Constraint(e > 0)
                                            : Constraint(e >= 0));
              std::ostringstream before;
              c.ascii_dump(before);
              cs.insert(c);
              std::ostringstream after;
              c.ascii_dump(after);
              if (!cs.OK() || cs.representation() != target
                  || cs.space_dimension() != std::max(n, row_dim)
                  || before.str() != after.str()) return false;
              NNC_Polyhedron expected(std::max(n, row_dim));
              expected.add_constraint(strict_row ? Constraint(Variable(0) > -2)
                                                 : Constraint(Variable(0) >= -2));
              if (NNC_Polyhedron(cs) != expected) return false;
              const Constraint& borrowed = *cs.begin();
              cs.insert(borrowed);
              if (!cs.OK() || NNC_Polyhedron(cs) != expected) return false;
            }
  return true;
}

/*!
  @verifies PPL-SPEC-000116
  @verifies PPL-SPEC-001338
*/
template <typename Shape>
bool
pending_closed_row_copy_for_shape() {
  for (bool bulk : {false, true}) {
    Shape value(3);
    value.add_constraint(Variable(0) >= -2);
    (void)value.minimized_generators();
    const Constraint c(Variable(0) >= 0);
    if (bulk) {
      Constraint_System cs;
      cs.insert(c);
      value.refine_with_constraints(cs);
    } else value.refine_with_constraint(c);
    Shape expected(3);
    expected.add_constraint(Variable(0) >= 0);
    if (!value.OK() || value != expected) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000116
    @verifies PPL-SPEC-001338 Checks pending const-row copies with unchanged
    and promoted topology through public refinement. */
bool
pending_closed_row_copies_preserve_polyhedra() {
  return pending_closed_row_copy_for_shape<C_Polyhedron>()
      && pending_closed_row_copy_for_shape<NNC_Polyhedron>();
}


} // namespace

BEGIN_MAIN
DO_TEST(relational_construction_has_independent_rational_meaning);
DO_TEST(constant_classification_and_normalization);
DO_TEST(owned_constraints_representations_and_views);
DO_TEST(constraint_coordinate_transformations);
DO_TEST(constraint_equivalence_and_identity);
DO_TEST(congruence_equality_conversion);
DO_TEST(constraint_system_conjunction_and_classification);
DO_TEST(constraint_system_values_and_iterators);
DO_TEST(reloadable_constraints_and_systems);
DO_TEST(constraint_output_and_storage_queries);
DO_TEST(failed_expression_stops_constraint_reload);
DO_TEST(constant_constraint_equivalence_uses_truth);
DO_TEST(constraint_equivalence_ignores_zero_epsilon);
  DO_TEST(constraint_reload_rejects_missing_or_equality_epsilon);
  DO_TEST(constraint_reload_retains_internal_epsilon_bounds);
DO_TEST(constraint_system_reload_checks_dimension_limits);
DO_TEST(copied_system_rows_preserve_geometry_and_sources);
DO_TEST(pending_closed_row_copies_preserve_polyhedra);
END_MAIN
