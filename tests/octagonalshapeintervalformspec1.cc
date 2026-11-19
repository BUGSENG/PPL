/* Octagonal interval-form images, guards and abstract-store refinement.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "checked_test_conversions.hh"
#include "ppl_test.hh"
#include "bdshapefiltersoracle.hh"
#include "octagonalshapevalueoracle.hh"
#include <cfenv>
#include <limits>

namespace {

namespace F = BD_Shape_Filters_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace Q = Octagonal_Shape_Value_Oracle;
namespace V = BD_Shape_Value_Oracle;
/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
using Noempty_Info =
  Interval_Info_Bitset<unsigned int,
                       Floating_Real_Closed_Interval_Info_Policy>;

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
struct Environment {
  std::fenv_t saved;

  /*! \brief
    Save the floating environment and select upward rounding.

    \exception std::runtime_error
    Saving the floating environment fails.

    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  Environment() {
    if (std::feholdexcept(&saved) != 0) {
      throw std::runtime_error("floating environment");
    }
    fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
  }

  /* @verifies PPL-SPEC-001082
     @verifies PPL-SPEC-001119
     @verifies PPL-SPEC-001133
     @verifies PPL-SPEC-001134
     @verifies PPL-SPEC-001236
     @verifies PPL-SPEC-001237
     @verifies PPL-SPEC-001238
     @verifies PPL-SPEC-001239 */
  ~Environment() {
    std::fesetenv(&saved);
  }
};

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
template <typename T>
T
scalar(const mpq_class& q) {
  T value;
  assign_r(value, q, ROUND_NOT_NEEDED);
  mpq_class back;
  assign_r(back, value, ROUND_NOT_NEEDED);
  if (back != q) {
    throw std::logic_error("inexact interval-form fixture");
  }
  return value;
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
template <typename T, typename Info>
Interval<T, Info>
interval(const F::Band& band) {
  Interval<T, Info> value;
  if (F::empty(band)) {
    if constexpr (Info::may_be_empty) {
      value.assign(EMPTY);
    } else {
      throw std::logic_error("empty NoEMPTY fixture");
    }
  } else {
    value.assign(scalar<T>(band.lower));
    value.join_assign(scalar<T>(band.upper));
    if (band.open_lower) {
      value.info().set_boundary_property(LOWER, Boundary_NS::OPEN, true);
    }
    if (band.open_upper) {
      value.info().set_boundary_property(UPPER, Boundary_NS::OPEN, true);
    }
  }
  return value;
}

// Record construction preserves independent factors, including a zero suffix
// or a single empty factor that ordinary interval arithmetic would propagate.
/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
template <typename T, typename Info>
Linear_Form<Interval<T, Info>>
form(const F::Form& model) {
  std::ostringstream text;
  text << model.coefficients.size() << '\n';
  interval<T, Info>(model.constant).ascii_dump(text);
  for (const auto& coefficient : model.coefficients) {
    interval<T, Info>(coefficient).ascii_dump(text);
  }
  Linear_Form<Interval<T, Info>> value;
  std::istringstream input(text.str());
  if (!value.ascii_load(input) || !value.OK()) {
    throw std::logic_error("interval-form record");
  }
  return value;
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
template <typename T, typename Info, typename Action>
bool
profiles(Action action) {
  return action.template operator()<T, Info>();
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
template <typename Action>
bool
native_profiles(Action action) {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = profiles<float, Floating_Real_Open_Interval_Info>(action) && okay;
  okay = profiles<float, Noempty_Info>(action) && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = profiles<double, Floating_Real_Open_Interval_Info>(action) && okay;
  okay = profiles<double, Noempty_Info>(action) && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay =
    profiles<long double, Floating_Real_Open_Interval_Info>(action) && okay;
  okay = profiles<long double, Noempty_Info>(action) && okay;
#endif
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
#else
  (void)action;
#endif
  return okay;
}

// Exact old/new-coordinate elimination for one chosen affine coefficient
// tuple. Checking every corner suffices because the receiver is convex.
/* @verifies PPL-SPEC-001082
   @verifies PPL-SPEC-001119
   @verifies PPL-SPEC-001133
   @verifies PPL-SPEC-001134
   @verifies PPL-SPEC-001236
   @verifies PPL-SPEC-001237
   @verifies PPL-SPEC-001238
   @verifies PPL-SPEC-001239 */
[[maybe_unused]] C::Halfspaces
image(unsigned n, const C::Halfspaces& entry, unsigned target,
      const std::vector<mpq_class>& coefficients, const mpq_class& constant) {
  C::Halfspaces joined;
  for (const auto& row : entry) {
    C::Halfspace lifted{std::vector<mpq_class>(2 * n), row.b, row.strict};
    std::copy(row.a.begin(), row.a.end(), lifted.a.begin());
    joined.push_back(lifted);
  }
  for (unsigned i = 0; i < n; ++i) {
    C::Halfspace equation{std::vector<mpq_class>(2 * n),
                          i == target ? constant : mpq_class(0), false};
    equation.a[n + i] = 1;
    if (i == target) {
      for (unsigned j = 0; j < coefficients.size(); ++j) {
        equation.a[j] = -coefficients[j];
      }
    } else {
      equation.a[i] = -1;
    }
    joined.push_back(equation);
    for (auto& a : equation.a) {
      a = -a;
    }
    equation.b = -equation.b;
    joined.push_back(equation);
  }
  for (unsigned i = 0; i < n; ++i) {
    joined = C::parallel_tighten(C::eliminate(joined, i));
  }
  for (auto& row : joined) {
    row.a.erase(row.a.begin(), row.a.begin() + n);
  }
  return C::parallel_tighten(joined);
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
template <typename I>
C::Halfspaces
box_rows(const Box<I>& value) {
  const auto product = Box_Refinement_Oracle::observe(value);
  const unsigned n = PPL_Test::checked_integer_cast<unsigned>(product.axes.size());
  if (product.forced_empty) {
    return {{std::vector<mpq_class>(n), -1, false}};
  }
  C::Halfspaces rows;
  for (unsigned i = 0; i < n; ++i) {
    const auto& axis = product.axes[i];
    if (!axis.upper_infinite) {
      C::Halfspace row{std::vector<mpq_class>(n), axis.upper,
                       axis.upper_open};
      row.a[i] = 1;
      rows.push_back(row);
    }
    if (!axis.lower_infinite) {
      C::Halfspace row{std::vector<mpq_class>(n), -axis.lower,
                       axis.lower_open};
      row.a[i] = -1;
      rows.push_back(row);
    }
  }
  return rows;
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
template <typename T, typename Info>
bool
affine_case(unsigned n, const std::vector<V::Linear>& input,
            const F::Form& model, unsigned target, bool bottom = false) {
  Octagonal_Shape<T> value(Q::constraints(n, input));
  if (bottom) {
    value = Octagonal_Shape<T>(n, EMPTY);
  }
  const auto before = Q::observe(value).rows;
  const auto expression = form<T, Info>(model);
  const auto saved = record(expression);
  value.affine_form_image(Variable(target), expression);
  if (!value.OK() || value.space_dimension() != n ||
      record(expression) != saved) {
    return false;
  }
  const auto actual = Q::observe(value).rows;
  if (bottom || F::empty(model)) {
    return Q::empty(n, actual);
  }
  auto frame = C::parallel_tighten(C::eliminate(before, target));
  if (!C::subset(n, actual, frame)) {
    return false;
  }
  const unsigned choices = 1U << (model.coefficients.size() + 1);
  for (unsigned mask = 0; mask < choices; ++mask) {
    std::vector<mpq_class> coefficients(model.coefficients.size());
    for (unsigned i = 0; i < coefficients.size(); ++i) {
      coefficients[i] = mask & (1U << i) ? model.coefficients[i].upper
                                         : model.coefficients[i].lower;
    }
    const mpq_class constant = mask & (1U << coefficients.size())
                                 ? model.constant.upper
                                 : model.constant.lower;
    if (!C::subset(n, image(n, before, target, coefficients, constant),
                   actual)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001236
*/
struct Affine_Cases {
  /*! \brief
    Check interval-form affine images against independent rational images.

    Exercise signed target coefficients, uncertain coefficients, tail
    dimensions and subnormal rounding, preserving the input form in each
    comparison.

    \tparam T
    Native floating-point boundary type.

    \tparam Info
    Interval-information policy used by the form.

    \return
    True if all selected affine-image cases pass.

    @verifies PPL-SPEC-001236
  */
  template <typename T, typename Info>
  bool
  operator()() const {
    const std::vector<V::Linear> input{{{1, 0}, 2, 1},   {{-1, 0}, 2, 1},
                                       {{0, 1}, 1, 1},   {{0, -1}, 1, 1},
                                       {{-1, -1}, 2, 1}, {{-1, 1}, 2, 1}};
    for (unsigned which = 0; which < 10; ++which) {
      auto f = F::zero(2);
      f.constant = {mpq_class(-1, 2), mpq_class(1, 2)};
      if (which > 0 && which < 5) {
        f.coefficients[(which - 1) / 2] = F::point(which % 2 ? 1 : -1);
      }
      if (which == 5) {
        f.coefficients[0] = {2, 2};
      }
      if (which == 6) {
        f.coefficients[1] = {-2, -2};
      }
      if (which == 7) {
        f.coefficients[0] = {-1, 2};
      }
      if (which == 8) {
        f.coefficients[0] = {mpq_class(1, 2), mpq_class(3, 2)};
        f.coefficients[1] = {-2, -1};
      }
      if (which == 9) {
        f.coefficients[0] = F::point(1);
        f.coefficients[1] = F::point(1);
        f.constant = F::point(0);
      }
      if (!affine_case<T, Info>(2, input, f, 0) ||
          !affine_case<T, Info>(2, input, f, 1) ||
          !affine_case<T, Info>(2, input, f, 0, true)) {
        return false;
      }
    }
    for (unsigned target : {0U, 1U}) {
      for (int sign : {-1, 1}) {
        auto f = F::zero(2);
        f.coefficients[target] = F::point(sign);
        if (!affine_case<T, Info>(2, input, f, target)) {
          return false;
        }
        f.constant = {0, 1};
        if (!affine_case<T, Info>(2, input, f, target)) {
          return false;
        }
      }
    }
    const std::vector<V::Linear> point{
      {{1, 0, 0}, 1, 0}, {{0, 1, 0}, 2, 0}, {{0, 0, 1}, 3, 0}};
    auto tail = F::zero(3);
    tail.coefficients[1] = tail.coefficients[2] = F::point(1);
    if (!affine_case<T, Info>(3, point, tail, 0)) {
      return false;
    }
    auto half = F::zero(1);
    half.coefficients[0] = {mpq_class(1, 2), mpq_class(1, 2)};
    half.constant = {mpq_class(1, 2), mpq_class(1, 2)};
    if (!affine_case<T, Info>(1, {{{3}, -1, 0}}, half, 0)) {
      return false;
    }
    // The source subnormal is independently checked through its rational
    // record before a second image has a nonrepresentable exact endpoint.
    if (std::numeric_limits<T>::has_denorm == std::denorm_present) {
      mpq_class tiny;
      assign_r(tiny, std::numeric_limits<T>::denorm_min(), ROUND_NOT_NEEDED);
      auto constant = F::zero(1);
      constant.constant = {tiny, tiny};
      Octagonal_Shape<T> value(1);
      value.affine_form_image(Variable(0), form<T, Info>(constant));
      const auto before = Q::observe(value).rows;
      if (!Q::same(1, before, {{{1}, tiny, false}, {{-1}, -tiny, false}})) {
        return false;
      }
      half.constant = F::point(0);
      const auto expression = form<T, Info>(half);
      const auto saved = record(expression);
      value.affine_form_image(Variable(0), expression);
      if (!value.OK() || record(expression) != saved ||
          !C::subset(1, image(1, before, 0, {mpq_class(1, 2)}, 0),
                     Q::observe(value).rows)) {
        return false;
      }
    }
    return affine_case<T, Info>(1, {}, F::zero(0), 0);
  }
};

/*! @verifies PPL-SPEC-001236 */
bool
independent_interval_images() {
  return native_profiles(Affine_Cases());
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
template <typename T, typename Info>
bool
guard_case(unsigned n, const std::vector<V::Linear>& input,
           const F::Form& left_model, const F::Form& right_model,
           Relation_Symbol relation, bool basic, bool alias = false,
           bool exact = false) {
  Octagonal_Shape<T> value(Q::constraints(n, input));
  const auto before = Q::observe(value).rows;
  const auto left = form<T, Info>(left_model),
             right = form<T, Info>(right_model);
  const auto l_saved = record(left), r_saved = record(right);
  if (basic) {
    value.refine_with_linear_form_inequality(left, alias ? left : right);
  } else {
    value.generalized_refine_with_linear_form_inequality(
      left, alias ? left : right, relation);
  }
  const auto actual = Q::observe(value).rows;
  const auto& r_model = alias ? left_model : right_model;
  if (!value.OK() || value.space_dimension() != n ||
      record(left) != l_saved || record(right) != r_saved ||
      !C::subset(n, actual, before) ||
      !F::contains(n, actual,
                   F::guard(n, before, left_model, r_model, relation))) {
    return false;
  }
  if (relation == NOT_EQUAL && !Q::same(n, actual, before)) {
    return false;
  }
  if (exact) {
    auto expected = before;
    C::Halfspace cut{std::vector<mpq_class>(n),
                     r_model.constant.upper - left_model.constant.lower,
                     false};
    for (unsigned i = 0; i < n; ++i) {
      cut.a[i] =
        left_model.coefficients[i].lower - r_model.coefficients[i].lower;
    }
    expected.push_back(cut);
    if (!Q::same(n, actual, expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001237
*/
struct Guard_Cases {
  /*! \brief
    Check interval-form guards against independent rational intersections.

    Vary signs and coordinates to separate exact octagonal cases from
    interval-coefficient approximations.

    \tparam T
    Native floating-point boundary type.

    \tparam Info
    Interval-information policy used by the form.

    \return
    True if all exact and sound-overapproximation guard cases pass.

    @verifies PPL-SPEC-001237
  */
  template <typename T, typename Info>
  bool
  operator()() const {
    const std::vector<V::Linear> input{{{1, 0}, 3, 1},
                                       {{-1, 0}, 3, 1},
                                       {{0, 1}, 2, 1},
                                       {{0, -1}, 2, 1},
                                       {{-1, -1}, 3, 1}};
    // All signs, both coordinates, unary cuts and opposite signs on one
    // coordinate independently check the exact octagonal special cases.
    for (unsigned i = 0; i < 2; ++i) {
      for (unsigned j = 0; j < 2; ++j) {
        for (int si : {-1, 1}) {
          for (int sj : {-1, 1}) {
            auto l = F::zero(2), r = F::zero(2);
            l.coefficients[i] = F::point(si);
            r.coefficients[j] = F::point(sj);
            l.constant = {-1, 0};
            r.constant = {0, 1};
            if (!guard_case<T, Info>(2, input, l, r, LESS_OR_EQUAL, true,
                                     false, si != sj || i != j)) {
              return false;
            }
          }
        }
      }
    }
    for (int sign : {-1, 1}) {
      auto l = F::zero(2), r = F::zero(2);
      l.coefficients[0] = F::point(sign);
      r.constant = {-1, 1};
      if (!guard_case<T, Info>(2, input, l, r, LESS_OR_EQUAL, true, false,
                               true) ||
          !guard_case<T, Info>(2, input, r, l, LESS_OR_EQUAL, true, false,
                               true)) {
        return false;
      }
    }
    for (unsigned which = 0; which < 7; ++which) {
      auto l = F::zero(2), r = F::zero(2);
      l.coefficients[0] = which < 2 ? F::Band{2, 2} : F::Band{-1, 2};
      if (which % 2) {
        l.coefficients[1] = {mpq_class(1, 2), mpq_class(3, 2)};
      }
      r.coefficients[1] = which < 3 ? F::point(-1) : F::Band{-2, 1};
      l.constant = {-1, 1};
      r.constant = {0, 2};
      if (which == 5) {
        l = F::zero(2);
        r = F::zero(2);
      }
      if (which == 6) {
        l = F::zero(2);
        r.coefficients[1] = {2, 3};
      }
      if (!guard_case<T, Info>(2, input, l, r, LESS_OR_EQUAL, true)) {
        return false;
      }
    }
    const std::vector<V::Linear> point{
      {{1, 0, 0}, 1, 0}, {{0, 1, 0}, 2, 0}, {{0, 0, 1}, 3, 0}};
    auto tail = F::zero(3);
    tail.coefficients[1] = tail.coefficients[2] = F::point(1);
    if (!guard_case<T, Info>(3, point, tail, F::zero(3), LESS_OR_EQUAL,
                             true) ||
        !guard_case<T, Info>(3, point, F::zero(3), tail, LESS_OR_EQUAL,
                             true)) {
      return false;
    }
    return true;
  }
};

/*! @verifies PPL-SPEC-001237 */
bool
signed_and_uncertain_guards() {
  return native_profiles(Guard_Cases());
}

/*!
  @verifies PPL-SPEC-001238
*/
struct Generalized_Cases {
  /*! \brief
    Check generalized interval-form relations, aliases and open endpoints.

    \tparam T
    Native floating-point boundary type.

    \tparam Info
    Interval-information policy used by the form.

    \return
    True if every relation case and the contradictory equality control pass.

    @verifies PPL-SPEC-001238
  */
  template <typename T, typename Info>
  bool
  operator()() const {
    const std::vector<V::Linear> input{
      {{1, 0}, 2, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 2, 1}, {{0, -1}, 2, 1}};
    auto l = F::zero(2), r = F::zero(2);
    l.coefficients[0] = {-1, 2};
    l.constant = {-1, 1};
    r.coefficients[1] = F::point(-1);
    r.constant = {0, 1};
    for (auto relation : {LESS_THAN, LESS_OR_EQUAL, GREATER_THAN,
                          GREATER_OR_EQUAL, EQUAL, NOT_EQUAL}) {
      if (!guard_case<T, Info>(2, input, l, r, relation, false) ||
          !guard_case<T, Info>(2, input, l, l, relation, false, true)) {
        return false;
      }
    }
    if constexpr (Info::may_be_empty) {
      l.constant.open_lower = true;
      r.constant.open_upper = true;
      if (!guard_case<T, Info>(2, input, l, r, LESS_THAN, false) ||
          !guard_case<T, Info>(2, input, r, l, GREATER_THAN, false)) {
        return false;
      }
    }
    Octagonal_Shape<T> value(1);
    value.add_constraint(Variable(0) >= 1);
    const auto x = form<T, Info>(F::Form{F::point(0), {F::point(1)}});
    const auto z = form<T, Info>(F::zero(1));
    value.generalized_refine_with_linear_form_inequality(x, z, EQUAL);
    return value.OK() && value.is_empty();
  }
};

/*! @verifies PPL-SPEC-001238 */
bool
generalized_relations_and_aliases() {
  return native_profiles(Generalized_Cases());
}

/* @verifies PPL-SPEC-001082
   @verifies PPL-SPEC-001119
   @verifies PPL-SPEC-001133
   @verifies PPL-SPEC-001134
   @verifies PPL-SPEC-001236
   @verifies PPL-SPEC-001237
   @verifies PPL-SPEC-001238
   @verifies PPL-SPEC-001239 */
struct Empty_Choices {
  /* @verifies PPL-SPEC-001082
     @verifies PPL-SPEC-001119
     @verifies PPL-SPEC-001133
     @verifies PPL-SPEC-001134
     @verifies PPL-SPEC-001236
     @verifies PPL-SPEC-001237
     @verifies PPL-SPEC-001238
     @verifies PPL-SPEC-001239 */
  template <typename T, typename Info>
  bool
  operator()() const {
    if constexpr (!Info::may_be_empty) {
      return true;
    } else {
      const std::vector<V::Linear> input{
        {{1, 0, 0}, 1, 0}, {{0, 1, 0}, 2, 0}, {{0, 0, 1}, 3, 0}};
      for (unsigned which = 0; which < 7; ++which) {
        auto e = F::zero(3);
        if (which == 0) {
          e.constant = {1, -1};
        } else {
          e.coefficients[which % 3] = {1, -1};
          if (which >= 4) {
            e.coefficients[2] = F::point(1);
            e.coefficients[1] = F::point(1);
            e.coefficients[0] = {1, -1};
          }
        }
        if (!affine_case<T, Info>(3, input, e, 0)) {
          return false;
        }
        const auto zero = F::zero(3);
        if (!guard_case<T, Info>(3, input, e, zero, LESS_OR_EQUAL, true) ||
            !guard_case<T, Info>(3, input, zero, e, LESS_OR_EQUAL, true) ||
            !guard_case<T, Info>(3, input, e, zero, EQUAL, false)) {
          return false;
        }
      }
      return true;
    }
  }
};

/*! @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238 */
bool
independent_empty_factors() {
  return native_profiles(Empty_Choices());
}

/* @verifies PPL-SPEC-001082
   @verifies PPL-SPEC-001119
   @verifies PPL-SPEC-001133
   @verifies PPL-SPEC-001134
   @verifies PPL-SPEC-001236
   @verifies PPL-SPEC-001237
   @verifies PPL-SPEC-001238
   @verifies PPL-SPEC-001239 */
struct Validation_Cases {
  /* @verifies PPL-SPEC-001082
     @verifies PPL-SPEC-001119
     @verifies PPL-SPEC-001133
     @verifies PPL-SPEC-001134
     @verifies PPL-SPEC-001236
     @verifies PPL-SPEC-001237
     @verifies PPL-SPEC-001238
     @verifies PPL-SPEC-001239 */
  template <typename T, typename Info>
  bool
  operator()() const {
    for (unsigned n : {0U, 1U}) {
      for (bool bottom : {false, true}) {
        const auto small = form<T, Info>(F::zero(n));
        const auto large = form<T, Info>(F::zero(n + 1));
        for (unsigned op = 0; op < 4; ++op) {
          Octagonal_Shape<T> value(n, bottom ? EMPTY : UNIVERSE);
          const auto saved = record(value);
          bool caught = false;
          try {
            if (op == 0) {
              value.affine_form_image(Variable(n), small);
            }
            if (op == 1) {
              value.affine_form_image(Variable(0), large);
            }
            if (op == 2) {
              value.refine_with_linear_form_inequality(large, small);
            }
            if (op == 3) {
              value.refine_with_linear_form_inequality(small, large);
            }
          } catch (const std::invalid_argument&) {
            caught = true;
          }
          if (!caught || !value.OK() || record(value) != saved) {
            return false;
          }
        }
        for (auto relation : {LESS_THAN, LESS_OR_EQUAL, GREATER_THAN,
                              GREATER_OR_EQUAL, EQUAL, NOT_EQUAL}) {
          for (unsigned side : {0U, 1U}) {
            Octagonal_Shape<T> value(n, bottom ? EMPTY : UNIVERSE);
            const auto saved = record(value);
            bool caught = false;
            try {
              value.generalized_refine_with_linear_form_inequality(
                side ? small : large, side ? large : small, relation);
            } catch (const std::invalid_argument&) {
              caught = true;
            }
            if (!caught || !value.OK() || record(value) != saved) {
              return false;
            }
          }
          Octagonal_Shape<T> value(n, bottom ? EMPTY : UNIVERSE);
          value.generalized_refine_with_linear_form_inequality(small, small,
                                                               relation);
          if (!value.OK() || value.is_empty() != bottom) {
            return false;
          }
        }
        for (int raw : {0, 7}) {
          Octagonal_Shape<T> value(n, bottom ? EMPTY : UNIVERSE);
          const auto saved = record(value);
          bool caught = false;
          try {
            value.generalized_refine_with_linear_form_inequality(
              small, small, static_cast<Relation_Symbol>(raw));
          } catch (const std::runtime_error&) {
            caught = true;
          }
          if (!caught || !value.OK() || record(value) != saved) {
            return false;
          }
        }
        Octagonal_Shape<T> value(n, bottom ? EMPTY : UNIVERSE);
        value.refine_with_linear_form_inequality(small, small);
        if (!value.OK() || value.is_empty() != bottom) {
          return false;
        }
      }
    }
    return true;
  }
};

/*! @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238 */
bool
dimensions_empty_and_relation_validation() {
  return native_profiles(Validation_Cases());
}

/* @verifies PPL-SPEC-001082
   @verifies PPL-SPEC-001119
   @verifies PPL-SPEC-001133
   @verifies PPL-SPEC-001134
   @verifies PPL-SPEC-001236
   @verifies PPL-SPEC-001237
   @verifies PPL-SPEC-001238
   @verifies PPL-SPEC-001239 */
struct Product_Cases {
  /* @verifies PPL-SPEC-001082
     @verifies PPL-SPEC-001119
     @verifies PPL-SPEC-001133
     @verifies PPL-SPEC-001134
     @verifies PPL-SPEC-001236
     @verifies PPL-SPEC-001237
     @verifies PPL-SPEC-001238
     @verifies PPL-SPEC-001239 */
  template <typename T, typename Info>
  bool
  operator()() const {
    using I = Interval<T, Info>;
    using L = Linear_Form<I>;
    auto zero_factor = F::zero(1);
    zero_factor.coefficients[0] = {0, 1};
    if (!affine_case<T, Info>(1, {}, zero_factor, 0)) {
      return false;
    }
    for (const std::vector<V::Linear>& rows :
         std::vector<std::vector<V::Linear>>{{{{1}, 0, 0}},
                                             {{{1}, 0, 1}},
                                             {{{-1}, 0, 1}},
                                             {{{1}, 0, 1}, {{-1}, 2, 1}},
                                             {{{1}, 2, 1}, {{-1}, 0, 1}},
                                             {{{1}, -2, 1}, {{-1}, 3, 1}},
                                             {{{1}, 3, 1}, {{-1}, -2, 1}},
                                             {{{1}, 2, 1}, {{-1}, 3, 1}}}) {
      auto f = F::zero(1);
      f.coefficients[0] = {-1, 2};
      if (!affine_case<T, Info>(1, rows, f, 0)) {
        return false;
      }
      BD_Shape<T> value(V::constraints(1, rows));
      const auto entry = F::observe(value);
      const auto expression = form<T, Info>(f);
      value.affine_form_image(Variable(0), expression);
      if (!value.OK()) {
        return false;
      }
      for (const auto& c : {mpq_class(-1), mpq_class(2)}) {
        if (!C::subset(1, image(1, entry, 0, {c}, 0), F::observe(value))) {
          return false;
        }
      }
    }
    for (bool lower : {false, true}) {
      const std::vector<V::Linear> rows{{{lower ? 1 : -1}, 0, 1}};
      auto f = F::zero(1);
      f.coefficients[0] = lower ? F::Band{-2, 0} : F::Band{0, 2};
      if (!affine_case<T, Info>(1, rows, f, 0)) {
        return false;
      }
      BD_Shape<T> value(V::constraints(1, rows));
      const auto entry = F::observe(value);
      value.affine_form_image(Variable(0), form<T, Info>(f));
      if (!value.OK()) {
        return false;
      }
      for (const auto& c :
           {f.coefficients[0].lower, f.coefficients[0].upper}) {
        if (!C::subset(1, image(1, entry, 0, {c}, 0), F::observe(value))) {
          return false;
        }
      }
    }
    // Independent one-sided ranges include a zero endpoint and a negative
    // supremum. The expected sets retain every admissible old value.
    for (unsigned which = 0; which < 8; ++which) {
      const bool lower = which % 2 == 0;
      const int bound = which < 4 ? 2 : -2;
      const F::Band coefficient =
        which % 4 < 2 ? F::Band{-1, 0} : F::Band{0, 1};
      auto f = F::zero(1);
      f.coefficients[0] = coefficient;
      const std::vector<V::Linear> input{
        {{lower ? 1 : -1}, lower ? -bound : bound, 1}};
      if (!affine_case<T, Info>(1, input, f, 0)) {
        return false;
      }
      BD_Shape<T> bd(V::constraints(1, input));
      const auto entry = F::observe(bd);
      const auto lf = form<T, Info>(f);
      const auto saved = record(lf);
      bd.affine_form_image(Variable(0), lf);
      if (!bd.OK() || record(lf) != saved) {
        return false;
      }
      const auto actual = F::observe(bd);
      for (const auto& c : {coefficient.lower, coefficient.upper}) {
        if (!C::subset(1, image(1, entry, 0, {c}, 0), actual)) {
          return false;
        }
      }
    }
    // Both original forms are finite; the implementation's derived form
    // may contain infinity. Zero source values still contribute exactly 0.
    for (int sign : {-1, 1}) {
      for (bool bd_domain : {false, true}) {
        I coefficient(sign < 0 ? -std::numeric_limits<T>::max()
                               : std::numeric_limits<T>::max());
        L lf(Variable(1));
        lf *= coefficient;
        const auto saved = record(lf);
        if (bd_domain) {
          BD_Shape<T> value(2);
          value.add_constraint(Variable(0) == 0);
          value.add_constraint(Variable(1) == 0);
          value.affine_form_image(Variable(0), lf);
          if (!value.OK() || !value.contains(BD_Shape<T>(V::constraints(
                               2, {{{1, 0}, 0, 0}, {{0, 1}, 0, 0}})))) {
            return false;
          }
        } else {
          Octagonal_Shape<T> value(2);
          value.add_constraint(Variable(0) == 0);
          value.add_constraint(Variable(1) == 0);
          value.affine_form_image(Variable(0), lf);
          if (!value.OK() || !Q::member(Q::observe(value).rows, {0, 0})) {
            return false;
          }
        }
        if (record(lf) != saved) {
          return false;
        }
      }
    }
    return true;
  }
};

/*! @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001082 */
bool
unbounded_and_derived_infinite_products() {
  return native_profiles(Product_Cases());
}

/* @verifies PPL-SPEC-001082
   @verifies PPL-SPEC-001119
   @verifies PPL-SPEC-001133
   @verifies PPL-SPEC-001134
   @verifies PPL-SPEC-001236
   @verifies PPL-SPEC-001237
   @verifies PPL-SPEC-001238
   @verifies PPL-SPEC-001239 */
struct Derived_Guards {
  /* @verifies PPL-SPEC-001082
     @verifies PPL-SPEC-001119
     @verifies PPL-SPEC-001133
     @verifies PPL-SPEC-001134
     @verifies PPL-SPEC-001236
     @verifies PPL-SPEC-001237
     @verifies PPL-SPEC-001238
     @verifies PPL-SPEC-001239 */
  template <typename T, typename Info>
  bool
  operator()() const {
    if constexpr (!Info::may_be_empty) {
      return true;
    } else {
      using I = Interval<T, Info>;
      using L = Linear_Form<I>;
      const Variable x(0), y(1);
      L left(y), right(y);
      left *= I(std::numeric_limits<T>::max());
      right *= I(-std::numeric_limits<T>::max());
      const auto ls = record(left), rs = record(right);
      for (bool generalized : {false, true}) {
        Octagonal_Shape<T> octagon(2);
        octagon.add_constraint(x == 0);
        octagon.add_constraint(y == 0);
        BD_Shape<T> bd(2);
        bd.add_constraint(x == 0);
        bd.add_constraint(y == 0);
        if (generalized) {
          octagon.generalized_refine_with_linear_form_inequality(left, right,
                                                                 EQUAL);
          bd.generalized_refine_with_linear_form_inequality(left, right,
                                                            EQUAL);
        } else {
          octagon.refine_with_linear_form_inequality(left, right);
          bd.refine_with_linear_form_inequality(left, right);
        }
        if (!octagon.OK() || !bd.OK() ||
            !Q::member(Q::observe(octagon).rows, {0, 0}) ||
            !Q::member(F::observe(bd), {0, 0}) || record(left) != ls ||
            record(right) != rs) {
          return false;
        }
      }
      return true;
    }
  }
};

/*! @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001134 */
bool
derived_infinite_guard_products() {
  return native_profiles(Derived_Guards());
}

/*!
  @verifies PPL-SPEC-001239
*/
struct Store_Cases {
  /*! \brief
    Check Cartesian-store refinement against the rational hull oracle.

    Include dimension-error nonmutation, empty stores, open endpoints and
    rounded source bounds.

    \tparam T
    Native floating-point boundary type.

    \tparam Info
    Interval-information policy used by the store.

    \return
    True if the source-preservation, refinement and error cases pass.

    @verifies PPL-SPEC-001239
  */
  template <typename T, typename Info>
  bool
  operator()() const {
    using I = Interval<T, Info>;
    const Octagonal_Shape<T> source(
      Q::constraints(2, {{{1, 1}, -1, 0}, {{1, 0}, 1, 1}, {{-1, 0}, 2, 1}}));
    const auto entry = Q::observe(source).rows;
    Box<I> store(2);
    store.add_constraint(Variable(0) >= 0);
    store.add_constraint(2 * Variable(1) >= 1);
    const auto old = box_rows(store);
    source.refine_fp_interval_abstract_store(store);
    auto expected = F::cartesian_hull(2, entry).bounds;
    expected.insert(expected.end(), old.begin(), old.end());
    if (!source.OK() || !store.OK() ||
        !Q::same(2, entry, Q::observe(source).rows) ||
        !Q::same(2, expected, box_rows(store))) {
      return false;
    }
    Box<I> small(1);
    small.add_constraint(Variable(0) >= -1);
    const auto saved = record(small);
    bool caught = false;
    try {
      source.refine_fp_interval_abstract_store(small);
    } catch (const std::invalid_argument&) {
      caught = true;
    }
    if (!caught || record(small) != saved) {
      return false;
    }
    Box<I> bottom_store(2, EMPTY);
    source.refine_fp_interval_abstract_store(bottom_store);
    if (!bottom_store.OK() || !bottom_store.is_empty()) {
      return false;
    }
    if constexpr (Info::may_be_empty) {
      Box<I> open(2);
      open.add_constraint(Variable(0) > 0);
      open.add_constraint(2 * Variable(1) > 1);
      const auto old_open = box_rows(open);
      auto wanted = F::cartesian_hull(2, entry).bounds;
      wanted.insert(wanted.end(), old_open.begin(), old_open.end());
      source.refine_fp_interval_abstract_store(open);
      if (!open.OK() || !Q::same(2, wanted, box_rows(open))) {
        return false;
      }
    }
    const Octagonal_Shape<T> rounded(Q::constraints(1, {{{3}, -1, 0}}));
    const auto rounded_entry = Q::observe(rounded).rows;
    Box<I> rounded_store(1);
    rounded.refine_fp_interval_abstract_store(rounded_store);
    if (!rounded_store.OK() ||
        !Q::same(1, F::cartesian_hull(1, rounded_entry).bounds,
                 box_rows(rounded_store)) ||
        !Q::same(1, rounded_entry, Q::observe(rounded).rows)) {
      return false;
    }
    for (unsigned n : {0U, 1U, 2U}) {
      for (bool bottom : {false, true}) {
        const Octagonal_Shape<T> x(n, bottom ? EMPTY : UNIVERSE);
        Box<I> y(n);
        x.refine_fp_interval_abstract_store(y);
        if (!x.OK() || !y.OK() || y.space_dimension() != n ||
            y.is_empty() != bottom) {
          return false;
        }
      }
    }
    return true;
  }
};

/*! @verifies PPL-SPEC-001239 */
bool
cartesian_store_intersection() {
  return native_profiles(Store_Cases());
}
} // namespace

BEGIN_MAIN
DO_TEST(independent_interval_images);
DO_TEST(signed_and_uncertain_guards);
DO_TEST(generalized_relations_and_aliases);
DO_TEST(independent_empty_factors);
DO_TEST(dimensions_empty_and_relation_validation);
DO_TEST(unbounded_and_derived_infinite_products);
DO_TEST(derived_infinite_guard_products);
DO_TEST(cartesian_store_intersection);
END_MAIN
