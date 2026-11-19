/* Unsigned bounded-difference and octagonal affine transfers.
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
#include "bdshapeaffineoracle.hh"
#include "octagonalshapevalueoracle.hh"

namespace {

namespace A = BD_Shape_Affine_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
namespace O = Octagonal_Shape_Value_Oracle;
using A::Linear;

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
struct Transfer {
  unsigned operation;
  unsigned dimension;
  unsigned target;
  std::vector<Linear> input;
  Linear expression;
  Linear left;
  Linear high;
  int denominator;
  Relation_Symbol relation;
};

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118 */
template <typename T>
C::Halfspaces
observe(const BD_Shape<T>& value) {
  return C::observe(value.constraints());
}

/* @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
template <typename T>
C::Halfspaces
observe(const Octagonal_Shape<T>& value) {
  return O::observe(value).rows;
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
std::vector<Linear>
relation(const Transfer& t) {
  if (t.operation < 4) {
    return A::single_relation(t.dimension, t.target, t.expression,
                              t.denominator,
                              t.operation < 2 ? EQUAL : t.relation);
  }
  if (t.operation < 6) {
    return A::expression_relation(t.dimension, t.left, t.relation,
                                  t.expression);
  }
  return A::bounded_relation(t.dimension, t.target, t.expression, t.high,
                             t.denominator);
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
template <typename Shape>
void
apply(const Transfer& t, Shape& value, const Linear_Expression& expression,
      const Linear_Expression& left, const Linear_Expression& high,
      Coefficient_traits::const_reference denominator) {
  const Variable v(t.target);
  switch (t.operation) {
  case 0:
    value.affine_image(v, expression, denominator);
    break;
  case 1:
    value.affine_preimage(v, expression, denominator);
    break;
  case 2:
    value.generalized_affine_image(v, t.relation, expression, denominator);
    break;
  case 3:
    value.generalized_affine_preimage(v, t.relation, expression, denominator);
    break;
  case 4:
    value.generalized_affine_image(left, t.relation, expression);
    break;
  case 5:
    value.generalized_affine_preimage(left, t.relation, expression);
    break;
  case 6:
    value.bounded_affine_image(v, expression, high, denominator);
    break;
  case 7:
    value.bounded_affine_preimage(v, expression, high, denominator);
    break;
  }
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
void
describe(const Transfer& t) {
  std::cerr << "unsigned affine operation=" << t.operation
            << " dimension=" << t.dimension << " target=" << t.target
            << " denominator=" << t.denominator << " relation=" << t.relation
            << '\n';
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
template <typename Shape>
bool
run(const Transfer& t, bool shared_arguments = false,
    bool closed_entry = false, bool fixed_zero = false) {
  Shape value(V::constraints(t.dimension, t.input));
  // Read a separate copy so observing the entry cannot warm the receiver's
  // closure cache. Unsigned rounding may enlarge the original input rows.
  const Shape entry_copy(value);
  const auto entry = observe(entry_copy);
  const bool backward = t.operation == 1 || t.operation == 3 ||
                        t.operation == 5 || t.operation == 7;
  const auto expected =
    A::transfer(t.dimension, entry, relation(t), backward);
  auto frame = entry;
  const auto changed =
    A::modified(t.dimension, t.operation, t.target, t.left);
  for (unsigned j = 0; j < t.dimension; ++j) {
    if (changed[j]) {
      frame = C::parallel_tighten(C::eliminate(frame, j));
    }
  }
  if (closed_entry) {
    (void)value.minimized_constraints();
  }
  const auto expression = A::expression(t.expression);
  const auto left = A::expression(t.left);
  const auto high = A::expression(t.high);
  const Coefficient denominator(t.denominator);
  const auto expression_before = record(expression);
  const auto left_before = record(left);
  const auto high_before = record(high);
  const auto denominator_before = C::integer(denominator);
  if (shared_arguments) {
    // The expression owns the borrowed scalar. Bounded transfers share their
    // two expressions; expression-left transfers share their two arguments.
    apply(t, value, expression,
          t.operation == 4 || t.operation == 5 ? expression : left,
          expression, expression.inhomogeneous_term());
  } else {
    apply(t, value, expression, left, high, denominator);
  }
  if (value.space_dimension() != t.dimension || !value.OK() ||
      record(expression) != expression_before ||
      record(left) != left_before || record(high) != high_before ||
      C::integer(denominator) != denominator_before) {
    describe(t);
    std::cerr << "argument ownership or invariant\n";
    return false;
  }
  const auto actual = observe(value);
  if (!C::subset(t.dimension, expected, actual) ||
      !C::subset(t.dimension, actual, frame) ||
      (O::empty(t.dimension, entry) && !value.is_empty())) {
    describe(t);
    std::cerr << "old/new relation or unchanged-coordinate frame\n";
    return false;
  }
  if (fixed_zero &&
      (value.is_empty() || !O::same(t.dimension, actual, entry))) {
    describe(t);
    std::cerr << "zero singleton not preserved\n";
    return false;
  }
  return true;
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
template <typename Shape>
bool
zero_singleton() {
  for (unsigned operation = 0; operation < 8; ++operation) {
    Transfer t{operation,   1,           0, {{{1}, 0, 0}}, {{3}, 0, 0},
               {{2}, 0, 0}, {{3}, 0, 0}, 2, EQUAL};
    for (bool closed : {false, true}) {
      if (!run<Shape>(t, false, closed, true)) {
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
template <typename Shape>
bool
finite_transfers() {
  const std::vector<std::vector<Linear>> inputs{
    {{{1, 0}, 0, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 0, 1}, {{0, -1}, 3, 1}},
    {{{1, -1}, 0, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 2, 1}}};
  for (unsigned operation = 0; operation < 8; ++operation) {
    for (const auto& input : inputs) {
      for (unsigned target : {0U, 1U}) {
        for (unsigned form = 0; form < 3; ++form) {
          for (int d : {2, 3, -2}) {
            const auto relations =
              operation >= 2 && operation < 6
                ? std::vector<Relation_Symbol>{EQUAL, LESS_OR_EQUAL,
                                               GREATER_OR_EQUAL}
                : std::vector<Relation_Symbol>{EQUAL};
            Linear expression{{0, 0}, 1, 0};
            expression.a[target] = form == 0 ? 3 : form == 1 ? 1 : -2;
            if (form != 0) {
              expression.a[1 - target] = 2;
            }
            Linear left{{0, 0}, 0, 0};
            left.a[target] = d;
            Linear low = expression, high = expression;
            if (d > 0) {
              high.b += 2;
            } else {
              low.b += 2;
            }
            for (auto rel : relations) {
              Transfer t{operation,
                         2,
                         target,
                         input,
                         operation >= 6 ? low : expression,
                         left,
                         high,
                         d,
                         rel};
              if (!run<Shape>(t)) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
template <typename Shape>
bool
noninvertible_preimages() {
  const std::vector<Linear> input{{{1, 0, 0}, 0, 1}, {{-1, 0, 0}, 2, 1},
                                  {{0, 1, 0}, 0, 1}, {{0, -1, 0}, 2, 1},
                                  {{0, 0, 1}, 0, 1}, {{0, 0, -1}, 2, 1}};
  for (unsigned target : {0U, 2U}) {
    for (int d : {2, 3, -2}) {
      Linear expression{{0, 0, 0}, 0, 0};
      expression.a[(target + 1) % 3] = 3;
      expression.a[(target + 2) % 3] = -1;
      Linear low = expression, high = expression;
      if (d > 0) {
        high.b += 2;
      } else {
        low.b += 2;
      }
      for (auto rel : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
        Transfer t{3,    3, target, input, expression, {{0, 0, 0}, 0, 0},
                   high, d, rel};
        if (!run<Shape>(t)) {
          return false;
        }
      }
      Transfer bounded{7,    3, target, input, low, {{0, 0, 0}, 0, 0},
                       high, d, EQUAL};
      if (!run<Shape>(bounded)) {
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
template <typename Shape>
bool
borrowed_scalar_and_shared_expressions() {
  for (unsigned operation = 0; operation < 8; ++operation) {
    for (unsigned target : {0U, 1U}) {
      Linear expression{{2, 2}, 2, 0};
      expression.a[target] = 3;
      Linear left{{0, 0}, 0, 0};
      left.a[target] = 2;
      if (operation == 4 || operation == 5) {
        left = expression;
      }
      Transfer t{
        operation,
        2,
        target,
        {{{1, 0}, 0, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 0, 1}, {{0, -1}, 3, 1}},
        expression,
        left,
        expression,
        2,
        EQUAL};
      if (!run<Shape>(t, true)) {
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
template <typename Shape>
bool
unsigned_profile() {
  return zero_singleton<Shape>() && finite_transfers<Shape>() &&
         noninvertible_preimages<Shape>() &&
         borrowed_scalar_and_shared_expressions<Shape>();
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 Checks unsigned affine enclosures, signed
    denominators, the fixed zero singleton, frames and borrowed arguments. */
bool
octagonal_unsigned_transfers() {
  return unsigned_profile<Octagonal_Shape<unsigned char>>() &&
         unsigned_profile<Octagonal_Shape<unsigned long long>>();
}

/*! @verifies PPL-SPEC-001111
    @verifies PPL-SPEC-001112
    @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114
    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001116
    @verifies PPL-SPEC-001117
    @verifies PPL-SPEC-001118 Checks unsigned affine enclosures, signed
    denominators, the fixed zero singleton, frames and borrowed arguments. */
bool
bounded_difference_unsigned_transfers() {
  return unsigned_profile<BD_Shape<unsigned char>>() &&
         unsigned_profile<BD_Shape<unsigned long long>>();
}
} // namespace

BEGIN_MAIN
DO_TEST(octagonal_unsigned_transfers);
DO_TEST(bounded_difference_unsigned_transfers);
END_MAIN
