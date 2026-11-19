/* Bounded-difference affine transfers with independent rational models.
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
#include <array>
#include <cfenv>
#include <cstdint>
#include <functional>

namespace {

namespace O = BD_Shape_Affine_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using O::Linear;

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001119
*/
template <typename T>
std::string
record(const T& value) {
  std::ostringstream stream;
  value.ascii_dump(stream);
  return stream.str();
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001119 */
struct Case {
  unsigned operation, n, target;
  std::vector<Linear> input;
  Linear expression, left, high;
  int denominator;
  Relation_Symbol relation;
};

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001119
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
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001119
*/
bool
backward(unsigned operation) {
  return operation == 1 || operation == 3 || operation == 5 || operation == 7;
}

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001119
*/
bool
exact_class(const Case& c) {
  if (c.operation > 3 || (c.operation >= 2 && c.relation != EQUAL)) {
    return false;
  }
  if (!O::preserves_difference_class(c.expression, c.denominator)) {
    return false;
  }
  if (!backward(c.operation)) {
    return true;
  }
  return std::any_of(c.expression.a.begin(), c.expression.a.end(), [](int x) {
    return x != 0;
  });
}

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001119
*/
template <typename T>
void
apply(const Case& c, BD_Shape<T>& value, const Linear_Expression& e,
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
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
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
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001119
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
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001119
*/
template <typename T>
bool
run_case(const Case& c, unsigned cache) {
  const auto projected =
    O::transfer(c.n, c.input, transition(c), backward(c.operation));
  const auto wanted = C::projected_hull(c.n, projected);
  const auto rounded = C::converted<T>(wanted);
  const bool export_admitted =
    C::constraint_coefficients_fit(rounded) &&
    (std::numeric_limits<T>::is_exact ||
     !std::numeric_limits<Coefficient>::is_bounded || c.denominator == 1 ||
     c.denominator == -1 || c.denominator == 2 || c.denominator == -2);
  BD_Shape<T> value(V::constraints(c.n, c.input));
  if (cache == 1) {
    (void)value.constraints();
  }
  if (cache == 2) {
    (void)value.minimized_constraints();
  }
  if (cache == 3) {
    const BD_Shape<T> donor(value);
    BD_Shape<T> recipient(donor);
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
  if ((!V::feasible(c.n, c.input) && !value.is_empty()) ||
      value.space_dimension() != c.n || !value.OK() ||
      record(e) != e_before || record(left) != left_before ||
      record(high) != high_before || C::integer(denominator) != d_before) {
    describe(c, cache);
    std::cerr << "ownership/dimension\n";
    return false;
  }
  if (!export_admitted) {
    return true;
  }
  const auto actual = C::observe(value.constraints());
  const auto changed = O::modified(c.n, c.operation, c.target, c.left);
  if (!C::subset(c.n, projected, actual) ||
      !C::subset(c.n, actual, O::preserved(c.n, c.input, changed))) {
    describe(c, cache);
    std::cerr << "containment\n";
    return false;
  }
  if constexpr (std::is_same<T, mpq_class>::value) {
    if (exact_class(c) && !C::subset(c.n, actual, projected)) {
      describe(c, cache);
      std::cerr << "exact class\n";
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001111
    @verifies PPL-SPEC-001112
    @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114
    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001116
    @verifies PPL-SPEC-001117
    @verifies PPL-SPEC-001118 */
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
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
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

/*! @verifies PPL-SPEC-001111
    @verifies PPL-SPEC-001112
    @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114
    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001116
    @verifies PPL-SPEC-001117
    @verifies PPL-SPEC-001118 */
bool
cached_and_correlated_frames() {
  return cache_and_frame_type<mpq_class>() &&
         cache_and_frame_type<mpz_class>() &&
         cache_and_frame_type<std::int32_t>();
}

/*! @verifies PPL-SPEC-001111
    @verifies PPL-SPEC-001112
    @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114
    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001116
    @verifies PPL-SPEC-001117
    @verifies PPL-SPEC-001118 */
bool
rational_affine_transfers() {
  return rational_forms_type<mpq_class>(true);
}

/*! @verifies PPL-SPEC-001111
    @verifies PPL-SPEC-001112
    @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114
    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001116
    @verifies PPL-SPEC-001117
    @verifies PPL-SPEC-001118 */
bool
integral_affine_transfers() {
  return rational_forms_type<mpz_class>(false) &&
         rational_forms_type<std::int32_t>(false) &&
         rational_forms_type<std::int64_t>(false);
}

/*! @verifies PPL-SPEC-001111
    @verifies PPL-SPEC-001112
    @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114
    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001116
    @verifies PPL-SPEC-001117
    @verifies PPL-SPEC-001118 */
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

/*! @verifies PPL-SPEC-001111
    @verifies PPL-SPEC-001112
    @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114
    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001116
    @verifies PPL-SPEC-001117
    @verifies PPL-SPEC-001118 */
bool
aliases_and_guard_relations() {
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
      BD_Shape<mpq_class> value(V::constraints(c.n, c.input));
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
            C::observe(value.constraints()))) {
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

/*! @verifies PPL-SPEC-001111
    @verifies PPL-SPEC-001112
    @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114
    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001116
    @verifies PPL-SPEC-001117
    @verifies PPL-SPEC-001118 */
bool
invalid_affine_arguments() {
  for (unsigned op = 0; op < 8; ++op) {
    for (bool empty : {false, true}) {
      const BD_Shape<mpq_class> entry(2, empty ? EMPTY : UNIVERSE);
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
  return true;
}

/*!
  @verifies PPL-SPEC-001119
*/
template <typename T>
bool
interval_form_type() {
  using I = Interval<T, Floating_Real_Open_Interval_Info>;
  using F = Linear_Form<I>;
  const std::vector<std::vector<std::pair<int, int>>> forms{
    {{0, 0}, {0, 0}, {0, 0}},   {{-1, 2}, {0, 0}, {0, 0}},
    {{0, 0}, {1, 1}, {0, 0}},   {{1, 2}, {1, 1}, {0, 0}},
    {{0, 0}, {-1, -1}, {0, 0}}, {{-2, 1}, {-1, -1}, {0, 0}},
    {{1, 1}, {-2, 1}, {0, 0}},  {{-1, 2}, {1, 2}, {-2, 1}},
    {{0, 1}, {0, 0}, {1, 1}},   {{1, 1}, {2, 3}, {0, 0}}};
  auto interval = [](std::pair<int, int> x) {
    I out(T(x.first));
    out.join_assign(T(x.second));
    return out;
  };
  for (unsigned form_index = 0; form_index < forms.size(); ++form_index) {
    auto inputs = O::inputs(2);
    if (form_index >= 6 && form_index <= 7) {
      inputs = {inputs[1], inputs[6], inputs[7]};
    }
    const auto& coeff = forms[form_index];
    for (const auto& rows : inputs) {
      for (unsigned target = 0; target < 2; ++target) {
        F form{interval(coeff[0])};
        for (unsigned j = 0; j < 2; ++j) {
          F term{Variable(j)};
          term *= interval(coeff[j + 1]);
          form += term;
        }
        BD_Shape<T> value(V::constraints(2, rows));
        const auto before = record(form);
        std::vector<O::Halfspaces> corners;
        for (unsigned mask = 0; mask < 8; ++mask) {
          Linear e{{0, 0}, mask & 1U ? coeff[0].second : coeff[0].first, 0};
          for (unsigned j = 0; j < 2; ++j) {
            e.a[j] =
              (mask & (2U << j)) ? coeff[j + 1].second : coeff[j + 1].first;
          }
          corners.push_back(O::transfer(
            2, rows, O::single_relation(2, target, e, 1, EQUAL), false));
        }
        value.affine_form_image(Variable(target), form);
        if ((!V::feasible(2, rows) && !value.is_empty()) || !value.OK() ||
            value.space_dimension() != 2 || record(form) != before) {
          return false;
        }
        const auto actual = C::observe(value.constraints());
        for (const auto& corner : corners) {
          if (!C::subset(2, corner, actual)) {
            return false;
          }
        }
        std::vector<bool> changed(2);
        changed[target] = true;
        if (!C::subset(2, actual, O::preserved(2, rows, changed))) {
          return false;
        }
      }
    }
  }
  {
    I no_choices(T(0));
    no_choices.assign(EMPTY);
    F form{I(1)};
    form *= no_choices;
    const auto before = record(form);
    BD_Shape<T> value(1);
    value.add_constraint(Variable(0) == 2);
    if (!form.inhomogeneous_term().is_empty() ||
        !form.inhomogeneous_term().is_bounded()) {
      return false;
    }
    value.affine_form_image(Variable(0), form);
    if (!value.is_empty() || value.space_dimension() != 1 ||
        record(form) != before) {
      return false;
    }
  }
  {
    BD_Shape<T> value(2);
    value.add_constraint(3 * Variable(0) >= 1);
    value.add_constraint(3 * Variable(0) <= 2);
    value.add_constraint(3 * Variable(1) >= -1);
    value.add_constraint(3 * Variable(1) <= 1);
    const O::Halfspaces stored{
      {{1, 0}, C::upper_bound<T>(mpq_class(2, 3)), false},
      {{-1, 0}, C::upper_bound<T>(mpq_class(-1, 3)), false},
      {{0, 1}, C::upper_bound<T>(mpq_class(1, 3)), false},
      {{0, -1}, C::upper_bound<T>(mpq_class(1, 3)), false}};
    const auto expected = O::transfer(
      2, stored, O::single_relation(2, 0, {{6, 2}, 1, 0}, 4, EQUAL), false);
    F form{I(T(0.25))};
    form += F(Variable(0)) * I(T(1.5));
    form += F(Variable(1)) * I(T(0.5));
    const auto before = record(form);
    value.affine_form_image(Variable(0), form);
    if (!value.OK() || value.space_dimension() != 2 ||
        record(form) != before) {
      return false;
    }
    if (C::constraint_coefficients_fit(
          C::converted<T>(C::projected_hull(2, expected)))) {
      const auto actual = C::observe(value.constraints());
      auto frame = stored;
      frame = C::parallel_tighten(C::eliminate(frame, 0));
      if (!C::subset(2, expected, actual) || !C::subset(2, actual, frame)) {
        return false;
      }
    }
  }
  for (bool empty : {false, true}) {
    for (unsigned failure = 0; failure < 2; ++failure) {
      BD_Shape<T> value(2, empty ? EMPTY : UNIVERSE);
      const auto before = record(value);
      F form{Variable(failure ? 0 : 2)};
      bool rejected = false;
      try {
        value.affine_form_image(Variable(failure ? 2 : 0), form);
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

/*! @verifies PPL-SPEC-001119 */
bool
interval_affine_images() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const auto saved = fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));
#if PPL_SUPPORTED_FLOAT
  okay = interval_form_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = interval_form_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = interval_form_type<long double>() && okay;
#endif
  if (fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    okay = false;
  }
  fpu_restore_rounding_direction(saved);
#endif
  return okay;
}
} // namespace

namespace {

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001119
*/
bool
distinct_unbounded_refine_paths() {
  for (unsigned donors = 0; donors < 3; ++donors) {
    std::vector<Linear> rows{{{1, 0, 0}, 0, 1}, {{-1, 0, 0}, 2, 1}};
    if (donors >= 1) {
      rows.push_back({{0, 1, 0}, 0, 1});
      rows.push_back({{0, -1, 0}, 1, 1});
    }
    if (donors >= 2) {
      rows.push_back({{0, 0, 1}, 0, 1});
      rows.push_back({{0, 0, -1}, 1, 1});
    }
    for (const Linear& e : std::vector<Linear>{{{0, 1, 1}, 0, 0},
                                               {{0, 1, -1}, 0, 0},
                                               {{0, 2, 0}, 0, 0},
                                               {{0, -2, 0}, 0, 0}}) {
      for (int denominator : {-2, -1, 1, 2}) {
        for (auto rel : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
          Case c{3, 3, 0, rows, e, {{1, 0, 0}, 0, 0}, e, denominator, rel};
          if (!run_case<mpq_class>(c, 0)) {
            return false;
          }
          c.operation = 7;
          c.high.b += (denominator > 0 ? 2 : -2);
          if (!run_case<mpq_class>(c, 0)) {
            return false;
          }
        }
      }
    }
  }
  {
    const std::vector<Linear> rows{
      {{1, -1}, -1, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 3, 1}};
    Case c{1, 2,    0, rows, {{0, 2}, 1, 0}, {{1, 0}, 0, 0}, {{0, 2}, 1, 0},
           1, EQUAL};
    if (!run_case<mpq_class>(c, 3)) {
      return false;
    }
  }
  {
    Case c{6,
           3,
           0,
           {},
           {{1, 1, -1}, 0, 0},
           {{1, 0, 0}, 0, 0},
           {{1, 1, -1}, 2, 0},
           1,
           LESS_OR_EQUAL};
    if (!run_case<mpq_class>(c, 0)) {
      return false;
    }
  }
  return true;
}
} // namespace

namespace {

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001119
*/
template <typename T>
bool
cached_and_infinite_paths_type() {
  const std::vector<Linear> rows{
    {{1, -1}, -1, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 3, 1}};
  for (unsigned op = 0; op < 4; ++op) {
    for (auto rel : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
      for (const Linear& e : std::vector<Linear>{{{0, 0}, 1, 0},
                                                 {{2, 0}, 1, 0},
                                                 {{0, -2}, 1, 0},
                                                 {{0, 2}, 1, 0}}) {
        Case c{op, 2, 0, rows, e, {{1, 0}, 0, 0}, e, 2, rel};
        if (!run_case<T>(c, 2) || !run_case<T>(c, 3)) {
          return false;
        }
      }
    }
  }
  for (unsigned op = 0; op < 8; ++op) {
    Case c{op,
           3,
           0,
           {},
           {{1, -1, 1}, 1, 0},
           {{1, -1, 0}, 0, 0},
           {{1, -1, 1}, 3, 0},
           2,
           LESS_OR_EQUAL};
    if (!run_case<T>(c, 0)) {
      return false;
    }
  }
  for (unsigned op : {4U, 5U}) {
    for (auto relation : {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
      const std::vector<Linear> spatial{{{1, -1, 0}, -1, 0},
                                        {{0, 1, -1}, -2, 0},
                                        {{1, 0, 0}, 0, 1},
                                        {{-1, 0, 0}, 3, 1}};
      Case c{op,
             3,
             0,
             spatial,
             {{0, 0, 1}, 0, 0},
             {{1, 0, -1}, 0, 0},
             {{0, 0, 0}, 0, 0},
             1,
             relation};
      if (!run_case<T>(c, 0)) {
        return false;
      }
    }
  }
  for (int right : {0, 2}) {
    Case c{5,
           2,
           0,
           rows,
           {{0, 0}, right, 0},
           {{1, -1}, 0, 0},
           {{0, 0}, 0, 0},
           1,
           LESS_OR_EQUAL};
    if (!run_case<T>(c, 0)) {
      return false;
    }
  }
  for (unsigned op : {0U, 2U, 6U}) {
    Case c{
      op,
      2,
      0,
      {{{1, 0}, 4, 1}, {{-1, 0}, -2, 1}, {{0, 1}, 3, 1}, {{0, -1}, -1, 1}},
      {{0, 2}, 1, 0},
      {{1, 0}, 0, 0},
      {{0, 2}, 1, 0},
      1,
      LESS_OR_EQUAL};
    if (op == 6) {
      c.expression = {{0, 0}, -10, 0};
    }
    if (!run_case<T>(c, 0)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001119
*/
bool
three_coordinate_copy_paths() {
  const std::vector<Linear> rows{{{1, 0, 0}, 0, 1}, {{-1, 0, 0}, 3, 1},
                                 {{0, 1, 0}, 0, 1}, {{0, -1, 0}, 1, 1},
                                 {{0, 0, 1}, 0, 1}, {{0, 0, -1}, 2, 1}};
  for (bool fractional : {false, true}) {
    for (unsigned cache : {0U, 1U, 2U}) {
      Case c{1,
             3,
             0,
             rows,
             {{0, fractional ? 2 : 1, 0}, fractional ? 1 : 0, 0},
             {{1, 0, 0}, 0, 0},
             {{0, 0, 0}, 0, 0},
             fractional ? 2 : 1,
             EQUAL};
      if (!run_case<mpq_class>(c, cache)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001119
*/
template <typename T>
bool
reduced_native_form_paths_type() {
  using I = Interval<T, Floating_Real_Open_Interval_Info>;
  using F = Linear_Form<I>;
  const std::vector<Linear> rows{
    {{1, -1}, -1, 0}, {{1, 0}, 0, 1}, {{-1, 0}, 3, 1}};
  const std::vector<std::vector<std::pair<int, int>>> forms{
    {{-1, 2}, {0, 0}, {0, 0}},
    {{1, 1}, {0, 0}, {1, 1}},
    {{1, 1}, {2, 3}, {-1, 1}}};
  const BD_Shape<T> donor(V::constraints(2, rows));
  BD_Shape<T> recipient(donor);
  recipient.BHMZ05_widening_assign(donor);
  auto interval = [](std::pair<int, int> x) {
    I out(T(x.first));
    out.join_assign(T(x.second));
    return out;
  };
  for (const auto& coefficient : forms) {
    F form{interval(coefficient[0])};
    for (unsigned j = 0; j < 2; ++j) {
      F term{Variable(j)};
      term *= interval(coefficient[j + 1]);
      form += term;
    }
    const auto before = record(form);
    BD_Shape<T> value(donor);
    value.affine_form_image(Variable(0), form);
    if (!value.OK() || value.space_dimension() != 2 ||
        record(form) != before) {
      return false;
    }
    const auto actual = C::observe(value.constraints());
    for (unsigned corner = 0; corner < 8; ++corner) {
      Linear e{{0, 0},
               corner & 1U ? coefficient[0].second : coefficient[0].first,
               0};
      for (unsigned j = 0; j < 2; ++j) {
        e.a[j] = (corner & (2U << j)) ? coefficient[j + 1].second
                                      : coefficient[j + 1].first;
      }
      if (!C::subset(2,
                     O::transfer(
                       2, rows, O::single_relation(2, 0, e, 1, EQUAL), false),
                     actual)) {
        return false;
      }
    }
  }
  {
    const mpq_class f = C::upper_bound<T>(mpq_class(1, 3));
    T scalar;
    assign_r(scalar, f, ROUND_NOT_NEEDED);
    mpq_class observed;
    assign_r(observed, scalar, ROUND_NOT_NEEDED);
    if (observed != f) {
      return false;
    }
    BD_Shape<T> source(2);
    source.add_constraint(Variable(0) == 0);
    source.add_constraint(Variable(1) == 0);
    const F constant{I(scalar)};
    source.affine_form_image(Variable(0), constant);
    const O::Halfspaces entry{{{1, 0}, f, false},
                              {{-1, 0}, -f, false},
                              {{0, 1}, 0, false},
                              {{0, -1}, 0, false}};
    const auto expected = O::transfer(
      2, entry, O::single_relation(2, 0, {{3, 0}, 0, 0}, 2, EQUAL), false);
    F form{Variable(0)};
    form *= I(T(1.5));
    const auto before = record(form);
    BD_Shape<T> value(source);
    value.affine_form_image(Variable(0), form);
    if (!value.OK() || value.space_dimension() != 2 ||
        record(form) != before) {
      return false;
    }
    if (C::constraint_coefficients_fit(
          C::converted<T>(C::projected_hull(2, expected)))) {
      if (!C::subset(2, expected, C::observe(value.constraints()))) {
        return false;
      }
    }
  }
  {
    const mpq_class f = C::upper_bound<T>(mpq_class(1, 3));
    T scalar;
    assign_r(scalar, f, ROUND_NOT_NEEDED);
    mpq_class observed;
    assign_r(observed, scalar, ROUND_NOT_NEEDED);
    if (observed != f) {
      return false;
    }
    BD_Shape<T> source(2);
    source.add_constraint(Variable(0) == 0);
    source.add_constraint(Variable(1) == 0);
    I source_range(T(0));
    source_range.join_assign(scalar);
    const F constant{source_range};
    source.affine_form_image(Variable(0), constant);
    const O::Halfspaces entry{{{1, 0}, f, false},
                              {{-1, 0}, 0, false},
                              {{0, 1}, 0, false},
                              {{0, -1}, 0, false}};
    const auto expected = O::transfer(
      2, entry, O::single_relation(2, 0, {{7, 0}, 0, 0}, 4, EQUAL), false);
    I factor(T(1.5));
    factor.join_assign(T(1.75));
    F form{Variable(0)};
    form *= factor;
    const auto before = record(form);
    BD_Shape<T> value(source);
    value.affine_form_image(Variable(0), form);
    if (!value.OK() || value.space_dimension() != 2 ||
        record(form) != before) {
      return false;
    }
    if (C::constraint_coefficients_fit(
          C::converted<T>(C::projected_hull(2, expected)))) {
      if (!C::subset(2, expected, C::observe(value.constraints()))) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001111
    @verifies PPL-SPEC-001112
    @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114
    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001116
    @verifies PPL-SPEC-001117
    @verifies PPL-SPEC-001118
    @verifies PPL-SPEC-001119 */
bool
cached_infinite_and_strict_paths() {
  if (!cached_and_infinite_paths_type<mpq_class>() ||
      !cached_and_infinite_paths_type<mpz_class>() ||
      !cached_and_infinite_paths_type<std::int32_t>() ||
      !three_coordinate_copy_paths()) {
    return false;
  }
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const auto saved = fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));
#if PPL_SUPPORTED_FLOAT
  okay = reduced_native_form_paths_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = reduced_native_form_paths_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = reduced_native_form_paths_type<long double>() && okay;
#endif
  if (fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    okay = false;
  }
  fpu_restore_rounding_direction(saved);
#endif
  return okay && distinct_unbounded_refine_paths();
}

/*!
  @verifies PPL-SPEC-001119
*/
struct Affine_Choice_Band {
  int lower, upper;
  bool empty;
};

/*!
  @verifies PPL-SPEC-001119
*/
template <typename T, typename Info>
bool
interval_choice_product(unsigned which, bool empty_receiver = false) {
  using I = Interval<T, Info>;
  using F = Linear_Form<I>;
  const dimension_type ambient = which == 9 ? 6 : 3;
  const dimension_type dimension = which == 8 || which == 18    ? 0
                                   : which == 12 || which == 14 ? 4
                                                                : ambient;
  const dimension_type target = which == 11 || which == 13 ? ambient : 0;
  empty_receiver = empty_receiver || which == 10 || which == 17;
  Affine_Choice_Band constant{0, 0, false};
  std::vector<Affine_Choice_Band> coefficients(dimension, {0, 0, false});
  if (which == 0 || which == 18) {
    constant = {2, 2, false};
  }
  if (which == 1) {
    constant = {1, 1, false};
    coefficients[0] = {1, 1, false};
  }
  if (which == 2 || which == 3) {
    coefficients[0] = which == 3 ? Affine_Choice_Band{-1, 2, false}
                                 : Affine_Choice_Band{1, 1, false};
    coefficients[1] = {1, 1, false};
  }
  if (which == 4 || which == 8 || which == 10 || which == 11 || which == 12) {
    constant.empty = true;
  }
  if (which == 4) {
    coefficients[0] = {1, 1, false};
  }
  if (which == 5 || which == 9) {
    coefficients[0].empty = true;
    coefficients[dimension - 1] = coefficients[dimension - 2] = {1, 1, false};
  }
  if (which == 6) {
    coefficients[1].empty = true;
    coefficients[0] = {1, 1, false};
  }
  if (which == 7) {
    coefficients[2].empty = true;
  }
  if (which == 15 || which == 16) {
    coefficients[0] = {which == 15 ? -1 : 2, which == 15 ? -1 : 2, false};
  }
  const auto interval = [](const Affine_Choice_Band& band) {
    I value(T(band.lower));
    if constexpr (Info::may_be_empty) {
      if (band.empty) {
        value.assign(EMPTY);
      } else {
        value.join_assign(T(band.upper));
      }
    } else {
      value.join_assign(T(band.upper));
    }
    return value;
  };
  const I constant_factor = interval(constant);
  std::vector<I> factors;
  std::ostringstream text;
  text << dimension << '\n';
  constant_factor.ascii_dump(text);
  for (const auto& band : coefficients) {
    factors.push_back(interval(band));
    factors.back().ascii_dump(text);
  }
  F form;
  std::istringstream input(text.str());
  if (!form.ascii_load(input) || !form.OK() ||
      form.space_dimension() != dimension || !constant_factor.is_bounded()) {
    return false;
  }
  bool product_empty = constant.empty;
  for (dimension_type i = 0; i < dimension; ++i) {
    if (!factors[i].is_bounded()) {
      return false;
    }
    product_empty = product_empty || coefficients[i].empty;
  }
  BD_Shape<T> value(ambient, empty_receiver ? EMPTY : UNIVERSE);
  C_Polyhedron entry(ambient, empty_receiver ? EMPTY : UNIVERSE);
  if (!empty_receiver) {
    for (dimension_type i = 0; i < ambient; ++i) {
      value.add_constraint(Variable(i) == int(i + 1));
      entry.add_constraint(Variable(i) == int(i + 1));
    }
  }
  bool rejected = false;
  try {
    value.affine_form_image(Variable(target), form);
  } catch (const std::invalid_argument&) {
    rejected = true;
  }
  const bool should_reject = target >= ambient || dimension > ambient;
  if (rejected != should_reject || !value.OK() ||
      value.space_dimension() != ambient || !form.OK() ||
      form.space_dimension() != dimension ||
      form.inhomogeneous_term() != constant_factor) {
    return false;
  }
  for (dimension_type i = 0; i < dimension; ++i) {
    if (form.coefficient(Variable(i)) != factors[i]) {
      return false;
    }
  }
  if (should_reject) {
    if (C_Polyhedron(value.constraints()) != entry) {
      return false;
    }
  } else if (empty_receiver || product_empty) {
    if (!value.is_empty()) {
      return false;
    }
  } else {
    int lower = constant.lower, upper = constant.upper;
    for (dimension_type i = 0; i < dimension; ++i) {
      lower += coefficients[i].lower * int(i + 1);
      upper += coefficients[i].upper * int(i + 1);
    }
    C_Polyhedron required(ambient), frame(ambient);
    for (dimension_type i = 1; i < ambient; ++i) {
      required.add_constraint(Variable(i) == int(i + 1));
      frame.add_constraint(Variable(i) == int(i + 1));
    }
    required.add_constraint(Variable(0) >= lower);
    required.add_constraint(Variable(0) <= upper);
    const C_Polyhedron actual(value.constraints());
    if (!actual.contains(required) || !frame.contains(actual)) {
      return false;
    }
  }
  return fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}

/*!
  @verifies PPL-SPEC-001119
*/
template <typename T, typename Info>
bool
interval_choice_products_type() {
  const std::vector<unsigned> cases =
    Info::may_be_empty
      ? std::vector<unsigned>{0,  1,  2,  3,  4,  5,  6,  7,  8, 9,
                              10, 11, 12, 13, 14, 15, 16, 17, 18}
      : std::vector<unsigned>{0, 1, 2, 3, 13, 14, 15, 16, 17, 18};
  for (unsigned which : cases) {
    if (!interval_choice_product<T, Info>(which)) {
      return false;
    }
  }
  for (unsigned which : {11U, 12U, 13U, 14U}) {
    if (!Info::may_be_empty && which < 13) {
      continue;
    }
    if (!interval_choice_product<T, Info>(which, true)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001119 Checks empty independent coefficient products,
    bounded nonempty and NoEMPTY controls, dimension validation, unchanged
    coefficient sources and preserved native rounding direction. */
bool
empty_interval_affine_choice_products() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  using Noempty_Info =
    Interval_Info_Bitset<unsigned int,
                         Floating_Real_Closed_Interval_Info_Policy>;
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
  try {
#if PPL_SUPPORTED_FLOAT
    okay =
      interval_choice_products_type<float,
                                    Floating_Real_Open_Interval_Info>() &&
      interval_choice_products_type<float, Noempty_Info>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
    okay =
      interval_choice_products_type<double,
                                    Floating_Real_Open_Interval_Info>() &&
      interval_choice_products_type<double, Noempty_Info>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    okay =
      interval_choice_products_type<long double,
                                    Floating_Real_Open_Interval_Info>() &&
      interval_choice_products_type<long double, Noempty_Info>() && okay;
#endif
    okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
  } catch (...) {
    std::fesetenv(&saved);
    throw;
  }
  if (std::fesetenv(&saved) != 0) {
    return false;
  }
#endif
  return okay;
}

} // namespace

BEGIN_MAIN
DO_TEST(rational_affine_transfers);
DO_TEST(integral_affine_transfers);
DO_TEST(native_affine_transfers);
DO_TEST(cached_and_correlated_frames);
DO_TEST(aliases_and_guard_relations);
DO_TEST(invalid_affine_arguments);
DO_TEST(interval_affine_images);
DO_TEST(cached_infinite_and_strict_paths);
DO_TEST(empty_interval_affine_choice_products);
END_MAIN
