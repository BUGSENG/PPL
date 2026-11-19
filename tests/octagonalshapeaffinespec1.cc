/* Octagonal affine transfers with independent rational models.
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
#include "octagonalshapeconversionoracle.hh"
#include <array>
#include <cfenv>
#include <cstdint>
#include <functional>

namespace {

namespace O = BD_Shape_Affine_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace S = Octagonal_Shape_Conversion_Oracle;
namespace Q = Octagonal_Shape_Value_Oracle;
namespace V = BD_Shape_Value_Oracle;
using O::Linear;

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
std::string
record(const T& value) {
  std::ostringstream stream;
  value.ascii_dump(stream);
  return stream.str();
}

/* @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
struct Case {
  unsigned operation, n, target;
  std::vector<Linear> input;
  Linear expression, left, high;
  int denominator;
  Relation_Symbol relation;
};

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
std::vector<Linear>
transition(const Case& c) {
  if (c.operation < 4) {
    return O::single_relation(c.n, c.target, c.expression, c.denominator,
                              c.operation < 2 ? EQUAL : c.relation);
  }
  if (c.operation < 6) {
    return O::expression_relation(c.n, c.left, c.relation, c.expression);
  }
  return O::bounded_relation(c.n, c.target, c.expression, c.high,
                             c.denominator);
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
bool
backward(unsigned operation) {
  return operation == 1 || operation == 3 || operation == 5 || operation == 7;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
bool
exact_class(const Case& c) {
  if (c.operation > 3 || (c.operation >= 2 && c.relation != EQUAL)) {
    return false;
  }
  unsigned count = 0, source = 0;
  for (unsigned j = 0; j < c.n; ++j) {
    if (c.expression.a[j]) {
      if (c.expression.a[j] != c.denominator &&
          c.expression.a[j] != -c.denominator) {
        return false;
      }
      source = j;
      ++count;
    }
  }
  if (count > 1) {
    return false;
  }
  return !backward(c.operation) || (count == 1 && source == c.target);
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
void
apply(const Case& c, Octagonal_Shape<T>& value, const Linear_Expression& e,
      const Linear_Expression& left, const Linear_Expression& high,
      Coefficient_traits::const_reference d) {
  const Variable v(c.target);
  switch (c.operation) {
  case 0:
    value.affine_image(v, e, d);
    break;
  case 1:
    value.affine_preimage(v, e, d);
    break;
  case 2:
    value.generalized_affine_image(v, c.relation, e, d);
    break;
  case 3:
    value.generalized_affine_preimage(v, c.relation, e, d);
    break;
  case 4:
    value.generalized_affine_image(left, c.relation, e);
    break;
  case 5:
    value.generalized_affine_preimage(left, c.relation, e);
    break;
  case 6:
    value.bounded_affine_image(v, e, high, d);
    break;
  case 7:
    value.bounded_affine_preimage(v, e, high, d);
    break;
  }
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
std::vector<Case>
cases(unsigned operation, bool complete) {
  std::vector<Case> result;
  const auto relations =
    operation >= 2 && operation < 6
      ? std::vector<Relation_Symbol>{EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL}
      : std::vector<Relation_Symbol>{EQUAL};
  for (unsigned n = 1; n <= 2; ++n) {
    auto inputs = O::inputs(n);
    auto expressions = O::expressions(n);
    if (!complete) {
      if (n == 1) {
        inputs = {inputs[0], inputs[2]};
      } else {
        inputs = {inputs[1], inputs[6], inputs[7], inputs[8]};
      }
    }
    for (const auto& input : inputs) {
      for (unsigned target = 0; target < n; ++target) {
        for (unsigned ei = 0; ei < expressions.size(); ++ei) {
          const auto& e = expressions[ei];
          for (int d : {-2, -1, 1, 2, 3}) {
            for (auto rel : relations) {
              if (operation >= 4 && operation < 6 && d != 1) {
                continue;
              }
              Linear left = expressions[(ei + 3) % expressions.size()];
              Linear high = e;
              high.b += 2;
              if (operation >= 6) {
                if (ei % 3 == 1) {
                  high = expressions[(ei + 2) % expressions.size()];
                }
                if (ei % 3 == 2) {
                  high.b -= 3;
                }
              }
              result.push_back(
                {operation, n, target, input, e, left, high, d, rel});
            }
          }
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
void
describe(const Case& c, unsigned cache) {
  std::cerr << "operation=" << c.operation << " n=" << c.n
            << " target=" << c.target << " d=" << c.denominator
            << " rel=" << c.relation << " cache=" << cache << "\n";
  auto show = [](const Linear& e) {
    for (int x : e.a) {
      std::cerr << x << ',';
    }
    std::cerr << " b=" << e.b << " relation=" << e.relation << "\n";
  };
  std::cerr << "input\n";
  for (const auto& e : c.input) {
    show(e);
  }
  std::cerr << "e/left/high\n";
  show(c.expression);
  show(c.left);
  show(c.high);
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
bool
run_case(const Case& c, unsigned cache) {
  Octagonal_Shape<T> value(Q::constraints(c.n, c.input));
  const auto entry = Q::observe(value).rows;
  const auto projected =
    O::transfer(c.n, entry, transition(c), backward(c.operation));
  if (cache == 1) {
    (void)value.constraints();
  }
  if (cache == 2) {
    (void)value.minimized_constraints();
  }
  if (cache == 3) {
    const Octagonal_Shape<T> donor(value);
    Octagonal_Shape<T> recipient(donor);
    recipient.BHMZ05_widening_assign(donor);
    value = donor;
  }
  const auto e = O::expression(c.expression), left = O::expression(c.left),
             high = O::expression(c.high);
  const Coefficient denominator(c.denominator);
  const auto e_before = record(e), left_before = record(left),
             high_before = record(high);
  const mpz_class d_before = C::integer(denominator);
  apply(c, value, e, left, high, denominator);
  if ((Q::empty(c.n, entry) && !value.is_empty()) ||
      value.space_dimension() != c.n || !value.OK() ||
      record(e) != e_before || record(left) != left_before ||
      record(high) != high_before || C::integer(denominator) != d_before) {
    describe(c, cache);
    std::cerr << "ownership/dimension\n";
    return false;
  }
  const auto actual = Q::observe(value).rows;
  const auto changed = O::modified(c.n, c.operation, c.target, c.left);
  auto frame = entry;
  for (unsigned j = 0; j < c.n; ++j) {
    if (changed[j]) {
      frame = C::parallel_tighten(C::eliminate(frame, j));
    }
  }
  if (!C::subset(c.n, projected, actual) || !C::subset(c.n, actual, frame)) {
    describe(c, cache);
    std::cerr << "containment\n";
    return false;
  }
  if constexpr (std::is_same<T, mpq_class>::value) {
    if (exact_class(c)) {
      const auto wanted = S::hull<T>(c.n, projected);
      if (!Q::same(c.n, actual, S::denotation(wanted)) ||
          !C::subset(c.n, actual, projected)) {
        describe(c, cache);
        std::cerr << "exact class\n";
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 */
template <typename T>
bool
rational_forms_type(bool complete) {
  for (unsigned operation = 0; operation < 8; ++operation) {
    for (const Case& c : cases(operation, complete)) {
      if (!run_case<T>(c, 0)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
bool
cache_and_frame_type() {
  const std::vector<Linear> planar{
    {{1, -1}, -1, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 3, 1}};
  const std::vector<Linear> spatial{{{1, -1, 0}, -1, 0},
                                    {{0, 1, -1}, -2, 0},
                                    {{1, 0, 0}, 0, 1},
                                    {{-1, 0, 0}, 3, 1}};
  for (unsigned op = 0; op < 8; ++op) {
    Case cached{op,
                2,
                0,
                planar,
                {{1, -1}, 1, 0},
                {{1, 0}, 0, 0},
                {{2, -1}, 3, 0},
                2,
                LESS_OR_EQUAL};
    for (unsigned cache : {1U, 2U}) {
      if (!run_case<T>(cached, cache)) {
        return false;
      }
    }
    Case framed{op,
                3,
                0,
                spatial,
                {{1, -1, 1}, 1, 0},
                {{1, -1, 0}, 0, 0},
                {{1, -1, 1}, 3, 0},
                2,
                GREATER_OR_EQUAL};
    if (!run_case<T>(framed, 0)) {
      return false;
    }
    if (op == 4 || op == 5) {
      for (auto relation : {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
        auto disjoint = framed;
        disjoint.expression = {{0, 0, 1}, 1, 0};
        disjoint.relation = relation;
        if (!run_case<T>(disjoint, 0)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 */
bool
cached_and_correlated_frames() {
  return cache_and_frame_type<mpq_class>() &&
         cache_and_frame_type<mpz_class>() &&
         cache_and_frame_type<std::int32_t>();
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 */
bool
rational_affine_transfers() {
  return rational_forms_type<mpq_class>(true);
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 */
bool
integral_affine_transfers() {
  return rational_forms_type<mpz_class>(false) &&
         rational_forms_type<std::int8_t>(false) &&
         rational_forms_type<std::int32_t>(false) &&
         rational_forms_type<std::int64_t>(false);
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 */
bool
native_affine_transfers() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const auto saved = fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));
#if PPL_SUPPORTED_FLOAT
  okay = rational_forms_type<float>(false) && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = rational_forms_type<double>(false) && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = rational_forms_type<long double>(false) && okay;
#endif
  if (fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    okay = false;
  }
  fpu_restore_rounding_direction(saved);
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 */
bool
aliases_and_guard_relations() {
  for (unsigned operation = 0; operation < 8; ++operation) {
    Case c{operation,
           2,
           0,
           {{{1, 1}, -1, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 3, 1}},
           {{-2, 0}, -2, 0},
           {{1, 0}, 0, 0},
           {{-2, 0}, -2, 0},
           -2,
           EQUAL};
    Octagonal_Shape<mpq_class> value(Q::constraints(c.n, c.input));
    const auto e = O::expression(c.expression), left = O::expression(c.left);
    const auto before = record(e), left_before = record(left);
    apply(c, value, e, left, e, e.inhomogeneous_term());
    if (record(e) != before || record(left) != left_before || !value.OK() ||
        value.space_dimension() != 2 ||
        !C::subset(
          2, O::transfer(2, c.input, transition(c), backward(operation)),
          Q::observe(value).rows)) {
      return false;
    }
  }
  for (unsigned operation : {4U, 5U, 6U, 7U}) {
    for (auto rel : {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
      Case c{operation,
             2,
             0,
             {{{1, -1}, -1, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 3, 1}},
             {{1, -1}, 1, 0},
             {{1, -1}, 1, 0},
             {{1, -1}, 1, 0},
             1,
             rel};
      Octagonal_Shape<mpq_class> value(Q::constraints(c.n, c.input));
      const auto e = O::expression(c.expression);
      const auto before = record(e);
      if (operation == 4) {
        value.generalized_affine_image(e, rel, e);
      }
      if (operation == 5) {
        value.generalized_affine_preimage(e, rel, e);
      }
      if (operation == 6) {
        value.bounded_affine_image(Variable(0), e, e, e.inhomogeneous_term());
      }
      if (operation == 7) {
        value.bounded_affine_preimage(Variable(0), e, e,
                                      e.inhomogeneous_term());
      }
      if (record(e) != before || value.space_dimension() != 2 ||
          !C::subset(
            2, O::transfer(2, c.input, transition(c), backward(operation)),
            Q::observe(value).rows)) {
        return false;
      }
    }
  }
  for (unsigned operation : {4U, 5U}) {
    for (auto rel : {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
      for (const auto& rows : O::inputs(0)) {
        for (int left : {-1, 0, 1}) {
          for (int right : {-1, 0, 1}) {
            Case c{operation,     0,          0, rows, {{}, right, 0},
                   {{}, left, 0}, {{}, 0, 0}, 1, rel};
            if (!run_case<mpq_class>(c, 0)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 */
template <typename T>
bool
invalid_affine_arguments() {
  for (unsigned op = 0; op < 8; ++op) {
    for (bool empty : {false, true}) {
      const Octagonal_Shape<T> entry(2, empty ? EMPTY : UNIVERSE);
      for (unsigned failure = 0; failure < 7; ++failure) {
        if (op >= 4 && op < 6 && (failure == 0 || failure == 1)) {
          continue;
        }
        if ((op < 2 || op >= 6) && failure >= 4) {
          continue;
        }
        auto value = entry;
        const auto before = record(value);
        auto e = Linear_Expression(Variable(failure == 2 ? 2 : 0));
        auto left = Linear_Expression(
          Variable(op >= 4 && op < 6 && failure == 3 ? 2 : 1));
        auto high =
          Linear_Expression(Variable(op >= 6 && failure == 3 ? 2 : 1));
        Case c{op,
               2,
               failure == 1 ? 2U : 0U,
               {},
               {{1, 0}, 0, 0},
               {{0, 1}, 0, 0},
               {{0, 1}, 0, 0},
               failure == 0 ? 0 : 1,
               failure == 4   ? LESS_THAN
               : failure == 5 ? NOT_EQUAL
               : failure == 6 ? GREATER_THAN
                              : EQUAL};
        if (op < 4 && failure == 3) {
          continue;
        }
        bool rejected = false;
        try {
          apply(c, value, e, left, high, Coefficient(c.denominator));
        } catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (!rejected || record(value) != before) {
          return false;
        }
      }
    }
  }
  for (unsigned operation : {0U, 1U, 2U, 3U, 6U, 7U}) {
    for (bool empty : {false, true}) {
      Octagonal_Shape<T> value(0, empty ? EMPTY : UNIVERSE);
      const auto before = record(value);
      Case c{operation,  0,          0, {},   {{}, 0, 0},
             {{}, 0, 0}, {{}, 0, 0}, 1, EQUAL};
      bool rejected = false;
      try {
        apply(c, value, Linear_Expression(0), Linear_Expression(0),
              Linear_Expression(0), Coefficient(1));
      } catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (!rejected || record(value) != before) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check invalid affine arguments all profiles.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
bool
invalid_affine_arguments_all_profiles() {
  bool okay = invalid_affine_arguments<mpq_class>() &&
              invalid_affine_arguments<mpz_class>() &&
              invalid_affine_arguments<std::int8_t>() &&
              invalid_affine_arguments<std::int32_t>() &&
              invalid_affine_arguments<std::int64_t>();
#if PPL_SUPPORTED_FLOAT
  okay = invalid_affine_arguments<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = invalid_affine_arguments<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = invalid_affine_arguments<long double>() && okay;
#endif
  return okay;
}

// The public polyhedral domain supplies a second exact model, distinct from
// both the octagonal transfer and the rational elimination oracle.
/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 Cross-checks independent old/new elimination
    against exact polyhedral transfers and signed-normal support hulls. */
bool
polyhedral_oracle_controls() {
  for (unsigned operation = 0; operation < 8; ++operation) {
    for (auto relation : {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
      Case c{operation,
             2,
             0,
             {{{1, 1}, -1, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 3, 1}},
             {{1, -1}, 1, 0},
             {{1, 0}, 0, 0},
             {{1, -1}, 3, 0},
             -2,
             relation};
      const auto e = O::expression(c.expression);
      const auto lhs = O::expression(c.left);
      const auto hi = O::expression(c.high);
      C_Polyhedron model(Q::constraints(c.n, c.input));
      const Coefficient d(c.denominator);
      switch (operation) {
      case 0:
        model.affine_image(Variable(0), e, d);
        break;
      case 1:
        model.affine_preimage(Variable(0), e, d);
        break;
      case 2:
        model.generalized_affine_image(Variable(0), relation, e, d);
        break;
      case 3:
        model.generalized_affine_preimage(Variable(0), relation, e, d);
        break;
      case 4:
        model.generalized_affine_image(lhs, relation, e);
        break;
      case 5:
        model.generalized_affine_preimage(lhs, relation, e);
        break;
      case 6:
        model.bounded_affine_image(Variable(0), e, hi, d);
        break;
      case 7:
        model.bounded_affine_preimage(Variable(0), e, hi, d);
        break;
      }
      const auto rows =
        O::transfer(c.n, c.input, transition(c), backward(operation));
      if (!Q::same(c.n, rows, C::observe(model.constraints())) ||
          !run_case<mpq_class>(c, 0)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 Checks sum correlations, signed copies, both
    coefficient-index orders, latent bottom and native half-integral bounds.
 */
bool
signed_sum_and_half_integral_paths() {
  for (unsigned operation = 0; operation < 8; ++operation) {
    for (unsigned target : {0U, 1U}) {
      for (auto relation : {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
        for (int sign : {-1, 1}) {
          Case c{operation,
                 2,
                 target,
                 {{{1, 1}, -1, 0}, {{2, 0}, -1, 1}, {{-2, 0}, 5, 1}},
                 {{0, 0}, 1, 0},
                 {{1, 1}, 1, 0},
                 {{0, 0}, 3, 0},
                 2,
                 relation};
          c.expression.a[1 - target] = 2 * sign;
          c.high.a[target] = 2;
          for (unsigned cache : {0U, 1U, 2U}) {
            if (!run_case<mpq_class>(c, cache)) {
              return false;
            }
          }
          if (!run_case<mpz_class>(c, 0) || !run_case<std::int8_t>(c, 0)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212 Checks multiple unbounded donors, both donor
    index orders and a contradictory expression preimage. */
template <typename T>
bool
unbounded_affine_paths() {
  for (unsigned operation : {0U, 6U}) {
    for (int sign : {-1, 1}) {
      Case c{operation,
             3,
             0,
             {},
             {{sign, sign, sign}, 0, 0},
             {{1, 0, 0}, 0, 0},
             {{sign, sign, sign}, 2, 0},
             1,
             EQUAL};
      if (!run_case<T>(c, 0)) {
        return false;
      }
    }
  }
  for (unsigned operation : {2U, 6U}) {
    for (int sign : {-1, 1}) {
      Case c{operation,
             2,
             1,
             {{{0, 1}, 0, 1}, {{0, -1}, 1, 1}},
             {{sign, 2}, 0, 0},
             {{0, 1}, 0, 0},
             {{sign, 2}, 2, 0},
             1,
             GREATER_OR_EQUAL};
      if (!run_case<T>(c, 0)) {
        return false;
      }
    }
  }
  Case disjoint{5,
                2,
                0,
                {{{1, 1}, 0, 0}},
                {{0, 0}, 1, 0},
                {{1, 1}, 0, 0},
                {{0, 0}, 0, 0},
                1,
                EQUAL};
  return run_case<T>(disjoint, 0);
}

/*!
  \brief Check unbounded affine paths all profiles.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
bool
unbounded_affine_paths_all_profiles() {
  bool okay = unbounded_affine_paths<mpq_class>() &&
              unbounded_affine_paths<mpz_class>() &&
              unbounded_affine_paths<std::int8_t>() &&
              unbounded_affine_paths<std::int32_t>() &&
              unbounded_affine_paths<std::int64_t>();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const auto saved = fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));
#if PPL_SUPPORTED_FLOAT
  okay = unbounded_affine_paths<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = unbounded_affine_paths<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = unbounded_affine_paths<long double>() && okay;
#endif
  if (fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    okay = false;
  }
  fpu_restore_rounding_direction(saved);
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
bool
coefficient_bits(unsigned bits) {
  return !std::numeric_limits<Coefficient>::is_bounded ||
         unsigned(std::numeric_limits<Coefficient>::digits) >= bits;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
Coefficient
coefficient_power(unsigned exponent) {
  Coefficient value = 1;
  mul_2exp_assign(value, value, exponent);
  return value;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
template <typename T>
bool
closed_cache(const Octagonal_Shape<T>& value) {
  std::istringstream input(record(value));
  std::string word;
  dimension_type dimension;
  if (!(input >> word >> dimension) || word != "space_dim") {
    return false;
  }
  for (unsigned i = 0; i != 3; ++i) {
    if (!(input >> word)) {
      return false;
    }
    if (word == "+SC") {
      return true;
    }
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
template <typename T>
bool
raw_point(const Octagonal_Shape<T>& value,
          const std::vector<mpq_class>& point) {
  const auto observed = Q::observe(value);
  return observed.dimension == point.size() && !observed.marked_empty &&
         Q::member(observed.rows, point);
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
template <typename T>
void
self_affine(Octagonal_Shape<T>& value, unsigned operation,
            const Coefficient& offset, int sign = 1,
            const Coefficient& denominator = Coefficient_one()) {
  const Variable x(0);
  const Linear_Expression forward = sign * denominator * x + offset;
  // The inverse substitution gives sign*x+offset/denominator as well.
  const Linear_Expression inverse = sign * denominator * x - sign * offset;
  switch (operation) {
  case 0:
    value.affine_image(x, forward, denominator);
    break;
  case 1:
    value.affine_preimage(x, inverse, denominator);
    break;
  case 2:
    value.generalized_affine_image(x, EQUAL, forward, denominator);
    break;
  case 3:
    value.generalized_affine_preimage(x, EQUAL, inverse, denominator);
    break;
  case 4:
    value.generalized_affine_image(denominator * x, EQUAL, forward);
    break;
  default:
    value.generalized_affine_preimage(denominator * x, EQUAL, inverse);
    break;
  }
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
template <typename F>
bool
signed_integer_profiles(F exercise) {
  bool okay = exercise.template operator()<signed char>() &&
              exercise.template operator()<short>() &&
              exercise.template operator()<int>() &&
              exercise.template operator()<long>() &&
              exercise.template operator()<long long>();
  if constexpr (std::numeric_limits<char>::is_signed) {
    okay = exercise.template operator()<char>() && okay;
  }
  return okay;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
template <typename T>
bool
point_self_translation() {
  constexpr unsigned digits = std::numeric_limits<T>::digits;
  if (!coefficient_bits(digits + 2)) {
    return true;
  }
  const Variable x(0), y(1);
  const Coefficient offset = coefficient_power(digits + 1);
  const mpq_class image = C::integer(offset) - 1;
  for (unsigned operation = 0; operation != 6; ++operation) {
    for (bool closed : {false, true}) {
      Octagonal_Shape<T> value(2);
      value.add_constraint(x == -1);
      value.add_constraint(y == 0);
      if (closed) {
        (void)value.is_empty();
      }
      self_affine(value, operation, offset);
      if (!value.OK() || !raw_point(value, {image, 0})) {
        return false;
      }
      (void)value.is_empty();
      if (!value.OK() || !closed_cache(value) ||
          !raw_point(value, {image, 0})) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211 Checks signed bounded translations of a point
   beyond the native finite range with an independent rational image witness.
 */
bool
signed_bounded_point_overflow() {
  return signed_integer_profiles([]<typename T>() {
    return point_self_translation<T>();
  });
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
template <typename T>
bool
recover_unary_bound() {
  constexpr unsigned digits = std::numeric_limits<T>::digits;
  if (!coefficient_bits(digits)) {
    return true;
  }
  const Variable x(0), y(1);
  const Coefficient half = coefficient_power(digits - 1);
  const mpq_class expected = C::integer(half) - 1;
  for (unsigned operation = 0; operation != 6; ++operation) {
    for (bool closed : {false, true}) {
      Octagonal_Shape<T> value(2);
      value.add_constraint(x + y <= half);
      value.add_constraint(x - y <= half);
      if (closed) {
        (void)value.is_empty();
      }
      self_affine(value, operation, Coefficient(-1));
      if (!value.OK() || !raw_point(value, {expected, 0})) {
        return false;
      }
      Coefficient numerator, denominator;
      bool attained = false;
      if (!value.maximize(x, numerator, denominator, attained) || !attained ||
          C::integer(numerator) != expected * C::integer(denominator) ||
          !value.OK()) {
        return false;
      }
      // The shifted binary bound contradicts this representable guard.
      value.add_constraint(x + y >= half);
      if (!value.is_empty() || !value.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211 Checks recovery of a finite unary supremum from
   two translated binary bounds, attainment and contradictory refinement. */
bool
signed_bounded_hidden_positive() {
  return signed_integer_profiles([]<typename T>() {
    return recover_unary_bound<T>();
  });
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
template <typename T>
bool
finite_negative_translation() {
  constexpr unsigned digits = std::numeric_limits<T>::digits;
  if (!coefficient_bits(digits)) {
    return true;
  }
  const Variable x(0), y(1);
  const Coefficient scale = coefficient_power(digits - 7);
  const Coefficient offset = 25 * scale;
  const mpq_class unit = C::integer(scale);
  for (unsigned operation = 0; operation != 6; ++operation) {
    for (bool closed : {false, true}) {
      Octagonal_Shape<T> value(2);
      value.add_constraint(x >= -63 * scale);
      value.add_constraint(x <= -50 * scale);
      value.add_constraint(y >= -63 * scale);
      value.add_constraint(y <= -50 * scale);
      value.add_constraint(x + y <= -87 * scale);
      value.add_constraint(-x - y <= 126 * scale);
      value.add_constraint(x - y <= 13 * scale);
      value.add_constraint(y - x <= 13 * scale);
      if (closed) {
        (void)value.is_empty();
      }
      self_affine(value, operation, offset);
      if (!value.OK() || !raw_point(value, {-25 * unit, -50 * unit})) {
        return false;
      }
      (void)value.is_empty();
      if (!value.OK() || !closed_cache(value) ||
          !raw_point(value, {-25 * unit, -50 * unit})) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211 Checks finite translated bounds after earlier
   negative saturation using scaled rational point witnesses. */
bool
signed_bounded_hidden_negative() {
  return signed_integer_profiles([]<typename T>() {
    return finite_negative_translation<T>();
  });
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
*/
template <typename T>
bool
identity_reflection_profile() {
  const Variable x(0), y(1);
  for (unsigned operation = 0; operation != 6; ++operation) {
    Octagonal_Shape<T> value(2);
    value.add_constraint(x + y <= 2);
    value.add_constraint(x - y <= 2);
    (void)value.is_empty();
    const auto before = record(value);
    self_affine(value, operation, Coefficient(0));
    if (!value.OK() || record(value) != before) {
      return false;
    }
    self_affine(value, operation, Coefficient(0), -1);
    if (!value.OK() || !closed_cache(value) || !raw_point(value, {-2, 0})) {
      return false;
    }
    self_affine(value, operation, Coefficient(1));
    if (!value.OK() || !raw_point(value, {-1, 0})) {
      return false;
    }
    (void)value.is_empty();
    if (!value.OK() || !closed_cache(value) || !raw_point(value, {-1, 0})) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211 Checks literal identity and closed zero-offset
   reflections, followed by a representable unit translation. */
bool
self_affine_identity_and_reflection() {
  return signed_integer_profiles([]<typename T>() {
    return identity_reflection_profile<T>();
  });
}

/*!
  @verifies PPL-SPEC-001206
*/
template <typename T>
bool
unsigned_self_profile() {
  const Variable x(0), y(1);
  for (int sign : {-1, 1}) {
    for (int shift : {-1, 0, 1}) {
      for (int denominator : {1, 2}) {
        Octagonal_Shape<T> value(2);
        value.add_constraint(x == 0);
        value.add_constraint(y == 0);
        (void)value.is_empty();
        self_affine(value, 0, Coefficient(shift), sign,
                    Coefficient(denominator));
        if (!value.OK() || !closed_cache(value) ||
            !raw_point(value, {mpq_class(shift, denominator), 0})) {
          return false;
        }
      }
    }
  }
  constexpr unsigned digits = std::numeric_limits<T>::digits;
  if (!coefficient_bits(digits)) {
    return true;
  }
  Coefficient upper = coefficient_power(digits - 1);
  upper += upper - 4;
  const Coefficient half = upper / 2, quarter = upper / 4;
  const std::vector<Coefficient> shifts{0,     1,         -1,        half,
                                        -half, upper + 1, -upper - 1};
  for (unsigned family = 0; family != 6; ++family) {
    Octagonal_Shape<T> initial(2);
    switch (family) {
    case 0:
      break;
    case 1:
      initial.add_constraint(x >= -1);
      initial.add_constraint(x <= 1);
      initial.add_constraint(y >= -1);
      initial.add_constraint(y <= 1);
      break;
    case 2:
      initial.add_constraint(x + y <= half);
      initial.add_constraint(x - y <= half);
      break;
    case 3:
      initial.add_constraint(x >= -quarter);
      initial.add_constraint(x <= quarter);
      initial.add_constraint(y >= -quarter);
      initial.add_constraint(y <= quarter);
      break;
    case 4:
      initial.add_constraint(x + y <= half + 1);
      initial.add_constraint(x - y <= half + 1);
      break;
    default:
      initial.add_constraint(2 * x <= 3);
      initial.add_constraint(y <= 1);
      break;
    }
    (void)initial.is_empty();
    if (!initial.OK() || !closed_cache(initial) ||
        !raw_point(initial, {0, 0})) {
      return false;
    }
    for (int sign : {-1, 1}) {
      for (const auto& shift : shifts) {
        for (int denominator : {1, 2}) {
          auto value = initial;
          self_affine(value, 0, shift, sign, Coefficient(denominator));
          const mpq_class image(C::integer(shift), mpz_class(denominator));
          if (!value.OK() || !closed_cache(value) ||
              !raw_point(value, {image, 0})) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206 Checks unsigned native near-limit saturation,
   partial unboundedness and fractional shifts while retaining valid caches.
 */
bool
unsigned_self_translations() {
  bool okay = unsigned_self_profile<unsigned char>() &&
              unsigned_self_profile<unsigned short>() &&
              unsigned_self_profile<unsigned int>() &&
              unsigned_self_profile<unsigned long>() &&
              unsigned_self_profile<unsigned long long>();
  if constexpr (!std::numeric_limits<char>::is_signed) {
    okay = unsigned_self_profile<char>() && okay;
  }
  return okay;
}

/*!
  @verifies PPL-SPEC-001206
*/
template <typename T>
bool
exact_or_native_self_profile() {
  const Variable x(0), y(1);
  Octagonal_Shape<T> value(2);
  value.add_constraint(x + y <= 5);
  (void)value.is_empty();
  self_affine(value, 0, Coefficient(1), 1, Coefficient(2));
  if (!value.OK() || !closed_cache(value) ||
      !raw_point(value, {mpq_class(11, 2), 0})) {
    return false;
  }
  if (coefficient_bits(9)) {
    Octagonal_Shape<T> singleton(2);
    singleton.add_constraint(x == -1);
    singleton.add_constraint(y == 0);
    self_affine(singleton, 0, Coefficient(256));
    if (!singleton.OK() || !closed_cache(singleton) ||
        !raw_point(singleton, {255, 0})) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001206
*/
template <typename T>
bool
wide_exact_self_profile() {
  const Variable x(0), y(1);
  for (unsigned width : {8U, 16U, 32U, 64U, 128U}) {
    if (!coefficient_bits(width + 1)) {
      continue;
    }
    const Coefficient offset = coefficient_power(width);
    Octagonal_Shape<T> value(2);
    value.add_constraint(x == -1);
    value.add_constraint(y == 0);
    self_affine(value, 0, offset);
    if (!value.OK() || !closed_cache(value) ||
        !raw_point(value, {mpq_class(C::integer(offset) - 1), 0})) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206 Checks exact unbounded and supported native-FP
   cache preservation, fractional offsets and capable 128-bit-sized constants.
 */
bool
unaffected_self_translations() {
  bool okay = exact_or_native_self_profile<mpq_class>() &&
              exact_or_native_self_profile<mpz_class>() &&
              wide_exact_self_profile<mpq_class>() &&
              wide_exact_self_profile<mpz_class>();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const auto saved = fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));
#if PPL_SUPPORTED_FLOAT
  okay = exact_or_native_self_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = exact_or_native_self_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = exact_or_native_self_profile<long double>() && okay;
#endif
  const bool direction =
    fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
  fpu_restore_rounding_direction(saved);
  okay = direction && okay;
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
bool
bounded_transfer_result(const Octagonal_Shape<T>& value,
                        const C_Polyhedron& expected,
                        const C_Polyhedron& frame, bool exact = false) {
  const C_Polyhedron actual(value.constraints());
  return value.OK() && actual.contains(expected) && frame.contains(actual) &&
         (!exact || actual == expected);
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
void
bound_image(Octagonal_Shape<T>& value, unsigned operation,
            const Linear_Expression& expression,
            const Coefficient& denominator) {
  const Variable target(0);
  switch (operation) {
  case 0:
    value.affine_image(target, expression, denominator);
    break;
  case 1:
    value.bounded_affine_image(target, expression, expression, denominator);
    break;
  case 2:
    value.generalized_affine_image(target, LESS_OR_EQUAL, expression,
                                   denominator);
    break;
  default:
    value.generalized_affine_image(target, GREATER_OR_EQUAL, expression,
                                   denominator);
    break;
  }
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
bool
coefficient_image_group(unsigned group) {
  const Variable a(0), b(1), c(2);
  const unsigned precision =
    std::numeric_limits<T>::is_exact
      ? (std::numeric_limits<T>::is_bounded ? std::numeric_limits<T>::digits
                                            : 53)
      : std::numeric_limits<T>::digits;
  const unsigned exponent = group == 2 || group == 3 ? 20000 : precision + 1;
  if (!coefficient_bits(exponent + 3)) {
    return true;
  }
  const Coefficient scale =
    group == 4 ? Coefficient(3) : coefficient_power(exponent);
  const Coefficient magnitude =
    group == 4 ? Coefficient(2) : Coefficient(scale + 1);
  const auto donors =
    group == 2 ? std::vector<int>{0} : std::vector<int>{-1, 1};
  for (unsigned operation = 0; operation != 4; ++operation) {
    for (int sign : {-1, 1}) {
      for (int donor : donors) {
        for (int denominator_sign : {-1, 1}) {
          for (unsigned history = 0; history != 3; ++history) {
            const Coefficient coefficient =
              sign * (group == 1 ? scale : magnitude);
            const Coefficient denominator =
              denominator_sign *
              ((group == 2 || group == 3)
                 ? Coefficient(1)
                 : Coefficient(group == 1 ? scale + 1 : scale));
            Octagonal_Shape<T> value(3);
            value.add_constraint(a == donor);
            value.add_constraint(b == donor);
            Octagonal_Shape<mpq_class> frame(3);
            frame.add_constraint(b == donor);
            if (history != 2) {
              value.add_constraint(c == 1);
              frame.add_constraint(c == 1);
            }
            Linear_Expression expression =
              coefficient * (history == 1 ? a : b);
            Linear_Expression numerator(Coefficient(coefficient * donor));
            if (history == 2) {
              expression += denominator * c;
              numerator += denominator * c;
            }
            Octagonal_Shape<mpq_class> expected(frame);
            if (operation < 2) {
              expected.add_constraint(denominator * a == numerator);
            } else if ((operation == 2) == (denominator_sign > 0)) {
              expected.add_constraint(denominator * a <= numerator);
            } else {
              expected.add_constraint(denominator * a >= numerator);
            }
            const auto saved = expression;
            bound_image(value, operation, expression, denominator);
            // Every literal relation here is octagonal. Exact rational
            // containment preserves the polyhedral assertions without DD
            // intermediates overflowing the configured coefficient type.
            const Octagonal_Shape<mpq_class> actual(value);
            if (!value.OK() || !actual.OK() || !actual.contains(expected) ||
                !frame.contains(actual) ||
                (group == 2 && actual != expected) ||
                !expression.is_equal_to(saved)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
bool
coefficient_cache_profile() {
  const Variable a(0), b(1);
  const unsigned precision =
    std::numeric_limits<T>::is_exact ? 53 : std::numeric_limits<T>::digits;
  if (!coefficient_bits(precision + 4)) {
    return true;
  }
  for (unsigned which = 0; which != 6; ++which) {
    const Coefficient coefficient =
      which == 3 ? Coefficient(2)
                 : Coefficient(coefficient_power(precision + 1) + 1);
    Octagonal_Shape<T> seed(2);
    seed.add_constraint(a == 0);
    Octagonal_Shape<mpq_class> expected(2);
    // For a = coefficient*b (coefficient >= 2), all four octagonal
    // directions b, a, a+b and a-b increase with b. Their endpoint bounds
    // give the exact octagonal hull of that literal segment, ray or point.
    // Containing this hull is equivalent to containing the original line
    // portion, since the result itself is an octagon.
    const auto lower_bound = [&](int endpoint) {
      expected.add_constraint(b >= endpoint);
      expected.add_constraint(a >= coefficient * endpoint);
      expected.add_constraint(a + b >= (coefficient + 1) * endpoint);
      expected.add_constraint(a - b >= (coefficient - 1) * endpoint);
    };
    const auto upper_bound = [&](int endpoint) {
      expected.add_constraint(b <= endpoint);
      expected.add_constraint(a <= coefficient * endpoint);
      expected.add_constraint(a + b <= (coefficient + 1) * endpoint);
      expected.add_constraint(a - b <= (coefficient - 1) * endpoint);
    };
    if (which == 0 || which == 2) {
      seed.add_constraint(b >= -1);
      lower_bound(-1);
      seed.add_constraint(b <= int(which == 0));
      upper_bound(int(which == 0));
    } else if (which == 1) {
      seed.add_constraint(b >= 1);
      lower_bound(1);
    } else {
      const int point = which == 5 ? -1 : 1;
      seed.add_constraint(b == point);
      lower_bound(point);
      upper_bound(point);
    }
    for (unsigned operation : {0U, 1U}) {
      auto value = seed;
      bound_image(value, operation, coefficient * b, Coefficient(1));
      if (!value.OK() ||
          !Octagonal_Shape<mpq_class>(value).contains(expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
bool
coefficient_preimage_profile(unsigned precision) {
  if (!coefficient_bits(precision + 4)) {
    return true;
  }
  const Variable a(0), b(1), c(2);
  const Coefficient scale = coefficient_power(precision + 1),
                    magnitude = scale + 1;
  for (auto relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
    for (int sign : {-1, 1}) {
      for (int donor : {-1, 1}) {
        for (int denominator_sign : {-1, 1}) {
          const Coefficient post = sign * donor * denominator_sign +
                                   (relation == LESS_OR_EQUAL ? -1 : 1);
          Octagonal_Shape<T> value(3);
          value.add_constraint(scale * a == post);
          value.add_constraint(b == donor);
          value.add_constraint(c == 1);
          Octagonal_Shape<mpq_class> expected(3);
          expected.add_constraint(b == donor);
          expected.add_constraint(c == 1);
          const Linear_Expression expression =
            sign * magnitude * b - sign * donor * scale;
          value.generalized_affine_preimage(a, relation, expression,
                                            denominator_sign * scale);
          if (!value.OK() ||
              !Octagonal_Shape<mpq_class>(value).contains(expected)) {
            return false;
          }
        }
      }
    }
  }
  // Coefficient 2 is exact and its donor is zero: only denominator rounding
  // distinguishes this necessary relation from the infeasible old bound.
  for (auto relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
    for (int denominator_sign : {-1, 1}) {
      const int side = relation == LESS_OR_EQUAL ? -1 : 1;
      Octagonal_Shape<T> value(2);
      value.add_constraint(scale * a == side * (scale / 2 - 1));
      value.add_constraint(b == 0);
      Octagonal_Shape<mpq_class> expected(2);
      expected.add_constraint(b == 0);
      const Linear_Expression expression =
        denominator_sign * (side * (scale / 2) + 2 * b);
      value.generalized_affine_preimage(a, relation, expression,
                                        denominator_sign * (scale + 3));
      if (!value.OK() ||
          !Octagonal_Shape<mpq_class>(value).contains(expected)) {
        return false;
      }
    }
  }
  for (int denominator_sign : {-1, 1}) {
    const Coefficient denominator = denominator_sign * scale;
    Octagonal_Shape<T> upper(2);
    upper.add_constraint(scale * a == -2);
    upper.add_constraint(b == 1);
    upper.bounded_affine_preimage(
      a, Linear_Expression(-denominator_sign * scale),
      denominator_sign * (-magnitude * b + scale), denominator);
    Octagonal_Shape<mpq_class> expected(2);
    expected.add_constraint(b == 1);
    if (!upper.OK() ||
        !Octagonal_Shape<mpq_class>(upper).contains(expected)) {
      return false;
    }
    Octagonal_Shape<T> lower(2);
    lower.add_constraint(scale * a == 2);
    lower.add_constraint(b == 1);
    lower.bounded_affine_preimage(a,
                                  denominator_sign * (magnitude * b - scale),
                                  denominator * a, denominator);
    expected.add_constraint(scale * a >= 2);
    if (!lower.OK() ||
        !Octagonal_Shape<mpq_class>(lower).contains(expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
bool
overflowing_preimage_profile() {
  if (!coefficient_bits(20002)) {
    return true;
  }
  const Variable a(0), b(1);
  const Coefficient huge = coefficient_power(20000);
  for (auto relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
    for (int sign : {-1, 1}) {
      for (int donor : {-1, 0, 1}) {
        for (int denominator_sign : {-1, 1}) {
          Octagonal_Shape<T> value(2);
          value.add_constraint(a == 0);
          value.add_constraint(b == donor);
          const int value_sign = sign * donor * denominator_sign;
          const bool feasible =
            relation == LESS_OR_EQUAL ? value_sign >= 0 : value_sign <= 0;
          C_Polyhedron expected(2, feasible ? UNIVERSE : EMPTY);
          if (feasible) {
            expected.add_constraint(b == donor);
          }
          value.generalized_affine_preimage(a, relation, sign * huge * b,
                                            Coefficient(denominator_sign));
          if (!value.OK() ||
              !C_Polyhedron(value.constraints()).contains(expected) ||
              (donor == 0 && C_Polyhedron(value.constraints()) != expected)) {
            return false;
          }
        }
      }
    }
  }
  for (int sign : {-1, 1}) {
    const Coefficient denominator = sign;
    const Linear_Expression expression = sign * huge * b;
    Octagonal_Shape<T> upper(2);
    upper.add_constraint(a == 0);
    upper.add_constraint(b == 0);
    upper.bounded_affine_preimage(a, Linear_Expression(-sign), expression,
                                  denominator);
    C_Polyhedron expected(2);
    expected.add_constraint(b == 0);
    if (!upper.OK() ||
        !C_Polyhedron(upper.constraints()).contains(expected)) {
      return false;
    }
    Octagonal_Shape<T> lower(2);
    lower.add_constraint(a == 0);
    lower.add_constraint(b == 0);
    lower.bounded_affine_preimage(a, expression, denominator * a,
                                  denominator);
    expected.add_constraint(a >= 0);
    if (!lower.OK() ||
        !C_Polyhedron(lower.constraints()).contains(expected)) {
      return false;
    }
    for (unsigned operation = 0; operation != 4; ++operation) {
      Linear_Expression borrowed = huge * b + sign;
      const Coefficient& divisor = borrowed.inhomogeneous_term();
      const auto saved = borrowed;
      Octagonal_Shape<T> value(2);
      value.add_constraint(a == 0);
      value.add_constraint(b == 0);
      C_Polyhedron wanted(2);
      wanted.add_constraint(b == 0);
      if (operation < 2) {
        wanted.add_constraint(a == 1);
      } else if (operation == 2) {
        wanted.add_constraint(a <= 1);
      } else {
        wanted.add_constraint(a >= 1);
      }
      bound_image(value, operation, borrowed, divisor);
      if (!value.OK() ||
          !C_Polyhedron(value.constraints()).contains(wanted) ||
          !borrowed.is_equal_to(saved) || divisor != sign) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
bool
coefficient_bound_profile() {
  for (unsigned group = 0; group != 5; ++group) {
    if (!coefficient_image_group<T>(group)) {
      return false;
    }
  }
  return overflowing_preimage_profile<T>();
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 Checks bounded-integer overflow, zero products,
    borrowed divisors and exact-unbounded controls against literal relations.
 */
bool
coefficient_bounds_and_bounded_integer_overflow() {
  return coefficient_bound_profile<std::int8_t>() &&
         coefficient_bound_profile<std::int16_t>() &&
         coefficient_bound_profile<std::int32_t>() &&
         coefficient_bound_profile<std::int64_t>() &&
         coefficient_bound_profile<mpq_class>() &&
         coefficient_bound_profile<mpz_class>() &&
         coefficient_preimage_profile<mpq_class>(53) &&
         coefficient_cache_profile<mpq_class>();
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 Checks both coefficient and denominator
    rounding, conversion reuse and finite-only deduction preconditions. */
bool
native_coefficient_and_denominator_bounds() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const auto saved = fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));
#if PPL_SUPPORTED_FLOAT
  okay =
    coefficient_bound_profile<float>() &&
    coefficient_cache_profile<float>() &&
    coefficient_preimage_profile<float>(std::numeric_limits<float>::digits) &&
    okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = coefficient_bound_profile<double>() &&
         coefficient_cache_profile<double>() &&
         coefficient_preimage_profile<double>(
           std::numeric_limits<double>::digits) &&
         okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = coefficient_bound_profile<long double>() &&
         coefficient_cache_profile<long double>() &&
         coefficient_preimage_profile<long double>(
           std::numeric_limits<long double>::digits) &&
         okay;
#endif
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
  fpu_restore_rounding_direction(saved);
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
bool
unsigned_coefficient_profile() {
  if (!coefficient_bits(20002)) {
    return true;
  }
  const Variable a(0), b(1);
  const Coefficient huge = coefficient_power(20000);
  for (unsigned operation = 0; operation != 4; ++operation) {
    for (int sign : {-1, 1}) {
      for (int denominator_sign : {-1, 1}) {
        Octagonal_Shape<T> value(2);
        value.add_constraint(a == 0);
        value.add_constraint(b >= 0);
        value.add_constraint(b <= 1);
        C_Polyhedron frame(2);
        frame.add_constraint(b >= 0);
        frame.add_constraint(b <= 1);
        C_Polyhedron expected(frame);
        if (operation < 2) {
          expected.add_constraint(denominator_sign * a == sign * huge * b);
        } else if ((operation == 2) == (denominator_sign > 0)) {
          expected.add_constraint(denominator_sign * a <= sign * huge * b);
        } else {
          expected.add_constraint(denominator_sign * a >= sign * huge * b);
        }
        bound_image(value, operation, sign * huge * b,
                    Coefficient(denominator_sign));
        if (!bounded_transfer_result(value, expected, frame)) {
          return false;
        }
      }
    }
  }
  for (auto relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
    for (int sign : {-1, 1}) {
      for (int denominator_sign : {-1, 1}) {
        Octagonal_Shape<T> value(2);
        value.add_constraint(a == 0);
        value.add_constraint(b >= 0);
        value.add_constraint(b <= 1);
        C_Polyhedron frame(2);
        frame.add_constraint(b >= 0);
        frame.add_constraint(b <= 1);
        C_Polyhedron expected(frame);
        const bool whole_interval = relation == LESS_OR_EQUAL
                                      ? sign * denominator_sign > 0
                                      : sign * denominator_sign < 0;
        if (!whole_interval) {
          expected.add_constraint(b == 0);
        }
        value.generalized_affine_preimage(a, relation, sign * huge * b,
                                          Coefficient(denominator_sign));
        if (!bounded_transfer_result(value, expected, frame)) {
          return false;
        }
      }
    }
  }
  for (int sign : {-1, 1}) {
    Octagonal_Shape<T> upper(2);
    upper.add_constraint(a == 0);
    upper.add_constraint(b == 0);
    C_Polyhedron expected(2);
    expected.add_constraint(b == 0);
    upper.bounded_affine_preimage(a, Linear_Expression(-sign),
                                  sign * huge * b, Coefficient(sign));
    if (!upper.OK() ||
        !C_Polyhedron(upper.constraints()).contains(expected)) {
      return false;
    }
    Octagonal_Shape<T> lower(2);
    lower.add_constraint(a == 0);
    lower.add_constraint(b == 0);
    lower.bounded_affine_preimage(a, sign * huge * b, sign * a,
                                  Coefficient(sign));
    expected.add_constraint(a >= 0);
    if (!lower.OK() ||
        !C_Polyhedron(lower.constraints()).contains(expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 Checks unsigned overflow and zero-endpoint
    contributions over represented real intervals. */
bool
unsigned_coefficient_bounds() {
  return unsigned_coefficient_profile<std::uint8_t>() &&
         unsigned_coefficient_profile<std::uint16_t>() &&
         unsigned_coefficient_profile<std::uint32_t>() &&
         unsigned_coefficient_profile<std::uint64_t>();
}

} // namespace

BEGIN_MAIN
DO_TEST(rational_affine_transfers);
DO_TEST(integral_affine_transfers);
DO_TEST(native_affine_transfers);
DO_TEST(cached_and_correlated_frames);
DO_TEST(aliases_and_guard_relations);
DO_TEST(invalid_affine_arguments_all_profiles);
DO_TEST(polyhedral_oracle_controls);
DO_TEST(signed_sum_and_half_integral_paths);
DO_TEST(unbounded_affine_paths_all_profiles);
DO_TEST(signed_bounded_point_overflow);
DO_TEST(signed_bounded_hidden_positive);
DO_TEST(signed_bounded_hidden_negative);
DO_TEST(self_affine_identity_and_reflection);
DO_TEST(unsigned_self_translations);
DO_TEST(unaffected_self_translations);
DO_TEST(coefficient_bounds_and_bounded_integer_overflow);
DO_TEST(native_coefficient_and_denominator_bounds);
DO_TEST(unsigned_coefficient_bounds);
END_MAIN
