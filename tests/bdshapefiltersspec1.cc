/* Bounded-difference interval filters and generic coordinate export.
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
#include "bdshapefiltersoracle.hh"
#include <cfenv>
#include <functional>

namespace {

namespace O = BD_Shape_Filters_Oracle;
namespace C = O::C;
namespace V = O::V;

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001135
*/
struct Floating_Environment {
  std::fenv_t saved;

  /*!
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001134
    @verifies PPL-SPEC-001135
  */
  Floating_Environment() {
    std::feholdexcept(&saved);
    fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
  }

  /*! \brief
    Restore the complete floating environment saved on entry.

    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001134
    @verifies PPL-SPEC-001135
  */
  ~Floating_Environment() {
    std::fesetenv(&saved);
  }
};

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
template <typename T>
T
scalar(const mpq_class& q) {
  T value;
  assign_r(value, q, ROUND_NOT_NEEDED);
  mpq_class back;
  assign_r(back, value, ROUND_NOT_NEEDED);
  if (back != q) {
    throw std::logic_error("inexact fixture");
  }
  return value;
}

/* @verifies PPL-SPEC-001133
   @verifies PPL-SPEC-001134
   @verifies PPL-SPEC-001135 */
template <typename T>
using I = Interval<T, Floating_Real_Open_Interval_Info>;

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
template <typename T>
I<T>
interval(const O::Band& b) {
  I<T> value(scalar<T>(b.lower));
  value.join_assign(scalar<T>(b.upper));
  if (b.open_lower) {
    value.info().set_boundary_property(LOWER, Boundary_NS::OPEN, true);
  }
  if (b.open_upper) {
    value.info().set_boundary_property(UPPER, Boundary_NS::OPEN, true);
  }
  return value;
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
template <typename T>
Linear_Form<I<T>>
form(const O::Form& f) {
  Linear_Form<I<T>> value(interval<T>(f.constant));
  for (unsigned i = 0; i < f.coefficients.size(); ++i) {
    if (f.coefficients[i].lower != 0 || f.coefficients[i].upper != 0) {
      value +=
        Linear_Form<I<T>>(Variable(i)) * interval<T>(f.coefficients[i]);
    }
  }
  return value;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001133
*/
std::vector<O::Form>
forms(unsigned n) {
  std::vector<O::Form> result{O::zero(n)};
  result[0].constant = {-1, 2};
  for (unsigned i = 0; i < n; ++i) {
    for (int sign : {-1, 1}) {
      auto f = O::zero(n);
      f.constant = {mpq_class(-1, 2), mpq_class(3, 2)};
      f.coefficients[i] = O::point(sign);
      result.push_back(f);
    }
  }
  for (unsigned i = 0; i < n; ++i) {
    for (O::Band b : std::vector<O::Band>{{2, 2},
                                          {-2, -2},
                                          {mpq_class(1, 2), mpq_class(3, 2)},
                                          {-2, -1},
                                          {-1, 1}}) {
      auto f = O::zero(n);
      f.constant = {0, 1};
      f.coefficients[i] = b;
      result.push_back(f);
    }
  }
  if (n > 1) {
    auto f = O::zero(n);
    f.coefficients[0] = {1, 2};
    f.coefficients[1] = {-1, mpq_class(1, 2)};
    f.constant = {-1, 1};
    result.push_back(f);
  }
  return result;
}
#endif
/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
template <typename T>
bool
filter_case(unsigned n, const std::vector<V::Linear>& input, const O::Form& l,
            const O::Form& r, Relation_Symbol rel, bool basic,
            bool alias = false) {
  BD_Shape<T> value(V::constraints(n, input));
  const auto before = O::observe(value);
  auto left = form<T>(l), right = form<T>(r);
  const auto lb = record(left), rb = record(right);
  const auto wanted = O::guard(n, before, l, alias ? l : r, rel);
  if (basic) {
    value.refine_with_linear_form_inequality(left, alias ? left : right);
  } else {
    value.generalized_refine_with_linear_form_inequality(
      left, alias ? left : right, rel);
  }
  if (!value.OK() || value.space_dimension() != n || record(left) != lb ||
      record(right) != rb) {
    return false;
  }
  const auto actual = O::observe(value);
  if (!C::subset(n, actual, before) || !O::contains(n, actual, wanted)) {
    std::cerr << "filter containment n=" << n << " rel=" << rel
              << " basic=" << basic << "\n";
    return false;
  }
  if (rel == NOT_EQUAL && !O::equal(n, actual, before)) {
    return false;
  }
  if (rel == LESS_OR_EQUAL) {
    const auto cut = O::exact_unit_cut(n, l, alias ? l : r);
    if (cut) {
      mpq_class scale = 1;
      for (const auto& a : cut->a) {
        if (a != 0) {
          scale = abs(a);
        }
      }
      const mpq_class cutoff = cut->b / scale;
      T stored;
      assign_r(stored, cutoff, ROUND_UP);
      mpq_class back;
      assign_r(back, stored, ROUND_NOT_NEEDED);
      if (back != cutoff) {
        throw std::logic_error("inexact unit fixture");
      }
      auto exact = before;
      exact.push_back(*cut);
      if (!O::equal(n, actual, exact)) {
        std::cerr << "unit cut\n";
        return false;
      }
    }
  }
  if (C::constraint_coefficients_fit(C::projected_hull(n, actual)) &&
      !O::equal(n, actual, C::observe(value.constraints()))) {
    return false;
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001133
*/
template <typename T>
bool
bounded_type() {
  for (unsigned n : {1U, 2U}) {
    const auto catalog = forms(n);
    const auto inputs = BD_Shape_Affine_Oracle::inputs(n);
    auto correlated = inputs[n == 1 ? 3 : 7];
    if (n == 2) {
      correlated.push_back({{0, 1}, 1, 1});
      correlated.push_back({{0, -1}, 4, 1});
    }
    for (const auto& input : std::vector<std::vector<V::Linear>>{
           inputs[n == 1 ? 2 : 6], correlated}) {
      for (const auto& left_filter : catalog) {
        for (const auto& right_filter : catalog) {
          if (!filter_case<T>(n, input, left_filter, right_filter,
                              LESS_OR_EQUAL,
                              true)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}
#endif
/*! @verifies PPL-SPEC-001133 */
bool
bounded_interval_filters() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = bounded_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = bounded_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = bounded_type<long double>() && okay;
#endif
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001134
*/
template <typename T>
bool
relation_type() {
  const unsigned n = 2;
  const std::vector<V::Linear> input{
    {{1, 0}, 3, 1}, {{-1, 0}, 3, 1}, {{0, 1}, 2, 1}, {{0, -1}, 2, 1}};
  auto l = O::zero(n), r = O::zero(n);
  l.coefficients[0] = O::point(1);
  l.constant = {-1, 1};
  r.coefficients[1] = O::point(1);
  r.constant = {-1, 1};
  for (auto rel : {EQUAL, LESS_THAN, LESS_OR_EQUAL, GREATER_THAN,
                   GREATER_OR_EQUAL, NOT_EQUAL}) {
    if (!filter_case<T>(n, input, l, r, rel, false) ||
        !filter_case<T>(n, input, l, l, rel, false, true)) {
      return false;
    }
  }
  auto open = l;
  open.constant.open_lower = true;
  open.constant.open_upper = true;
  return filter_case<T>(n, input, open, r, LESS_THAN, false) &&
         filter_case<T>(n, input, r, open, GREATER_THAN, false);
}

/*! @verifies PPL-SPEC-001134 */
bool
generalized_relations() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = relation_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = relation_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = relation_type<long double>() && okay;
#endif
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001136
*/
template <typename T>
struct Destination {
  unsigned dimension;
  bool empty = false, after_empty = false;
  unsigned calls = 0, throw_at = 0;
  std::vector<mpq_class> lower, upper;

  /*!
    @verifies PPL-SPEC-001136
  */
  explicit Destination(unsigned n)
    : dimension(n), lower(n, -10), upper(n, 10) {
  }

  /*!
    @verifies PPL-SPEC-001136
  */
  dimension_type
  space_dimension() const {
    return dimension;
  }

  /*!
    @verifies PPL-SPEC-001136
  */
  void
  touch() {
    if (empty) {
      after_empty = true;
    }
    ++calls;
    if (throw_at && calls == throw_at) {
      throw std::runtime_error("callback identity");
    }
  }

  /*!
    @verifies PPL-SPEC-001136
  */
  void
  set_empty() {
    touch();
    empty = true;
  }

  /*!
    @verifies PPL-SPEC-001136
  */
  bool
  restrict_lower(dimension_type i, const T& x) {
    touch();
    mpq_class q;
    assign_r(q, x, ROUND_NOT_NEEDED);
    lower[i] = std::max(lower[i], q);
    empty = lower[i] > upper[i];
    return !empty;
  }

  /*!
    @verifies PPL-SPEC-001136
  */
  bool
  restrict_upper(dimension_type i, const T& x) {
    touch();
    mpq_class q;
    assign_r(q, x, ROUND_NOT_NEEDED);
    upper[i] = std::min(upper[i], q);
    empty = lower[i] > upper[i];
    return !empty;
  }
};

/*!
  @verifies PPL-SPEC-001136
*/
template <typename T>
bool
callback_type() {
  const std::vector<V::Linear> rows{
    {{1, 0}, -1, 1}, {{-1, 0}, 2, 1}, {{1, -1}, -1, 0}};
  const BD_Shape<T> source(V::constraints(2, rows));
  const auto saved = O::observe(source);
  Destination<T> d(3);
  d.lower[2] = 7;
  d.upper[2] = 8;
  source.export_interval_constraints(d);
  if (d.empty || d.after_empty ||
      d.lower != std::vector<mpq_class>{1, 0, 7} ||
      d.upper != std::vector<mpq_class>{2, 1, 8}) {
    return false;
  }
  Destination<T> small(1);
  bool caught = false;
  try {
    source.export_interval_constraints(small);
  } catch (const std::invalid_argument&) {
    caught = true;
  }
  if (!caught || small.calls || small.empty) {
    return false;
  }
  Destination<T> conflict(2);
  conflict.lower[1] = 3;
  source.export_interval_constraints(conflict);
  if (!conflict.empty || conflict.after_empty) {
    return false;
  }
  Destination<T> lower_conflict(2);
  lower_conflict.upper[1] = -3;
  source.export_interval_constraints(lower_conflict);
  if (!lower_conflict.empty || lower_conflict.after_empty) {
    return false;
  }
  for (unsigned fail = 1; fail <= 4; ++fail) {
    Destination<T> throwing(2);
    throwing.throw_at = fail;
    caught = false;
    try {
      source.export_interval_constraints(throwing);
    } catch (const std::runtime_error& e) {
      caught = std::string(e.what()) == "callback identity";
    }
    if (!caught || !O::equal(2, saved, O::observe(source))) {
      return false;
    }
    throwing = Destination<T>(2);
    source.export_interval_constraints(throwing);
    if (throwing.empty) {
      return false;
    }
  }
  for (unsigned n : {0U, 2U}) {
    for (bool bottom : {false, true}) {
      const BD_Shape<T> x(n, bottom ? EMPTY : UNIVERSE);
      Destination<T> y(n);
      x.export_interval_constraints(y);
      if (y.empty != bottom || y.after_empty) {
        return false;
      }
    }
  }
  return source.OK() && O::equal(2, saved, O::observe(source));
}

/*! @verifies PPL-SPEC-001136 */
bool
generic_coordinate_export() {
  return callback_type<mpq_class>() && callback_type<mpz_class>() &&
         callback_type<int>();
}

/*!
  @verifies PPL-SPEC-001135
*/
template <typename T>
bool
store_type() {
  const BD_Shape<T> source(
    V::constraints(2, {{{1, 0}, -1, 1}, {{-1, 0}, 2, 1}, {{1, -1}, -1, 0}}));
  const auto before = O::observe(source);
  Box<I<T>> store(2);
  store.add_constraint(Variable(0) >= 0);
  store.add_constraint(Variable(0) <= 3);
  store.add_constraint(2 * Variable(1) >= 1);
  source.refine_fp_interval_abstract_store(store);
  const auto actual = C::observe(store.constraints());
  auto expected = O::cartesian_hull(2, before).bounds;
  expected.push_back({{0, -1}, mpq_class(-1, 2), false});
  if (!O::equal(2, actual, expected) ||
      !O::equal(2, before, O::observe(source))) {
    return false;
  }
  Box<I<T>> small(1);
  bool caught = false;
  try {
    source.refine_fp_interval_abstract_store(small);
  } catch (const std::invalid_argument&) {
    caught = true;
  }
  if (!caught) {
    return false;
  }
  for (unsigned n : {0U, 2U}) {
    for (bool bottom : {false, true}) {
      BD_Shape<T> x(n, bottom ? EMPTY : UNIVERSE);
      Box<I<T>> y(n);
      x.refine_fp_interval_abstract_store(y);
      if (y.is_empty() != bottom || y.space_dimension() != n) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001135 */
bool
floating_interval_store() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = store_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = store_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = store_type<long double>() && okay;
#endif
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001133
*/
template <typename T>
bool
dimensions_type() {
  using F = Linear_Form<I<T>>;
  for (unsigned side : {0U, 1U}) {
    BD_Shape<T> x(1);
    F a(Variable(side ? 0 : 1)), b(Variable(side ? 1 : 0));
    for (unsigned op : {0U, 1U}) {
      bool caught = false;
      try {
        if (op) {
          x.generalized_refine_with_linear_form_inequality(a, b,
                                                           LESS_OR_EQUAL);
        } else {
          x.refine_with_linear_form_inequality(a, b);
        }
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !x.OK() || !x.is_universe()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001133 @verifies PPL-SPEC-001134 */
bool
incompatible_dimensions() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = dimensions_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = dimensions_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = dimensions_type<long double>() && okay;
#endif
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001133
*/
template <typename T>
bool
sparse_and_rounding_type() {
  const unsigned n = 3;
  const std::vector<V::Linear> input{{{1, 0, 0}, 2, 1}, {{-1, 0, 0}, 3, 1},
                                     {{0, 1, 0}, 1, 1}, {{0, -1, 0}, 2, 1},
                                     {{0, 0, 1}, 3, 1}, {{0, 0, -1}, 1, 1}};
  std::vector<O::Form> fs;
  for (const auto& a : std::vector<std::vector<int>>{
         {1, 0, 2}, {0, -2, 1}, {2, 1, -1}, {0, 0, -2}, {0, 1, 0}}) {
    auto f = O::zero(n);
    for (unsigned i = 0; i < n; ++i) {
      f.coefficients[i] = O::point(a[i]);
    }
    f.constant = {mpq_class(-1, 2), mpq_class(3, 2)};
    fs.push_back(f);
  }
  for (const auto& l : fs) {
    for (const auto& r : fs) {
      if (!filter_case<T>(n, input, l, r, LESS_OR_EQUAL, true)) {
        return false;
      }
    }
  }
  const std::vector<V::Linear> thirds{
    {{3, 0}, -1, 1}, {{-3, 0}, 2, 1}, {{0, 3}, 1, 1}, {{0, -3}, 1, 1}};
  auto l = O::zero(2), r = O::zero(2);
  l.coefficients[0] = O::point(1);
  r.coefficients[1] = {mpq_class(1, 2), mpq_class(3, 2)};
  r.constant = {mpq_class(1, 4), mpq_class(3, 4)};
  if (!filter_case<T>(2, thirds, l, r, LESS_OR_EQUAL, true)) {
    return false;
  }
  l.coefficients[0] = {mpq_class(3, 2), mpq_class(3, 2)};
  l.coefficients[1] = {mpq_class(-1, 2), mpq_class(1, 2)};
  return filter_case<T>(2, thirds, l, r, LESS_OR_EQUAL, true);
}

/*! @verifies PPL-SPEC-001133 */
bool
sparse_and_inexact_filters() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = sparse_and_rounding_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = sparse_and_rounding_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = sparse_and_rounding_type<long double>() && okay;
#endif
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
template <typename T>
bool
empty_choice_type() {
  using F = Linear_Form<I<T>>;
  for (unsigned slot : {0U, 1U}) {
    for (unsigned op : {0U, 1U}) {
      BD_Shape<T> value(1);
      value.add_constraint(Variable(0) >= -1);
      value.add_constraint(Variable(0) <= 2);
      const auto entry = O::observe(value);
      I<T> bottom(T(0));
      bottom.intersect_assign(I<T>(T(1)));
      F left(I<T>(T(0))), right(I<T>(T(1)));
      if (slot) {
        left += F(Variable(0)) * bottom;
      } else {
        left += bottom;
      }
      const F saved_left(left), saved_right(right);
      if (op) {
        value.generalized_refine_with_linear_form_inequality(left, right,
                                                             LESS_OR_EQUAL);
      } else {
        value.refine_with_linear_form_inequality(left, right);
      }
      if (!value.OK() || value.space_dimension() != 1 ||
          !C::subset(1, O::observe(value), entry) || left != saved_left ||
          right != saved_right) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001134 */
bool
empty_coefficient_choices() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = empty_choice_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = empty_choice_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = empty_choice_type<long double>() && okay;
#endif
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
template <typename T>
bool
exact_dispatch_type() {
  for (unsigned n : {1U, 2U}) {
    for (int sign : {-1, 1}) {
      std::vector<V::Linear> input;
      for (unsigned i = 0; i < n; ++i) {
        std::vector<int> a(n);
        a[i] = 1;
        input.push_back({a, 3, 1});
        a[i] = -1;
        input.push_back({a, 3, 1});
      }
      auto l = O::zero(n), r = O::zero(n);
      l.constant = {-1, 1};
      r.constant = {0, 2};
      l.coefficients[0] = O::point(sign);
      r.coefficients[n - 1] = O::point(n == 1 ? -sign : sign);
      const auto le = O::exact_unit_cut(n, l, r),
                 ge = O::exact_unit_cut(n, r, l);
      if (!le || !ge) {
        return false;
      }
      for (auto relation : {GREATER_OR_EQUAL, EQUAL}) {
        BD_Shape<T> value(V::constraints(n, input));
        auto expected = O::observe(value);
        expected.push_back(*ge);
        if (relation == EQUAL) {
          expected.push_back(*le);
        }
        const auto left = form<T>(l), right = form<T>(r);
        const auto lb = record(left), rb = record(right);
        value.generalized_refine_with_linear_form_inequality(left, right,
                                                             relation);
        if (!value.OK() || !O::equal(n, O::observe(value), expected) ||
            record(left) != lb || record(right) != rb) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001134 */
bool
exact_generalized_unit_cuts() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = exact_dispatch_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = exact_dispatch_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = exact_dispatch_type<long double>() && okay;
#endif
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001133
*/
template <typename T>
bool
right_unbounded_donor_type() {
  const std::vector<V::Linear> input{
    {{1, 0}, 1, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 3, 1}};
  auto l = O::zero(2), r = O::zero(2);
  l.coefficients[0] = O::point(-1);
  r.coefficients[1] = O::point(1);
  return filter_case<T>(2, input, l, r, LESS_OR_EQUAL, true);
}

/*! @verifies PPL-SPEC-001133 */
bool
right_unbounded_donor() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = right_unbounded_donor_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = right_unbounded_donor_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = right_unbounded_donor_type<long double>() && okay;
#endif
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
template <typename T>
bool
native_filter_entry_case(unsigned n, bool empty, bool basic,
                         Relation_Symbol relation, unsigned oversized,
                         bool positive = false) {
  using F = Linear_Form<I<T>>;
  std::vector<V::Linear> input;
  if (n != 0) {
    input = {{{1}, positive ? -1 : 2, 1}, {{-1}, 3, 1}};
  }
  BD_Shape<T> value =
    empty ? BD_Shape<T>(n, EMPTY) : BD_Shape<T>(V::constraints(n, input));
  const auto before = O::observe(value);
  const F left = oversized == 1 ? F(Variable(n))
                 : n != 0       ? F(Variable(0))
                                : F(I<T>(T(0)));
  const F right = oversized == 2 ? F(Variable(n)) : F(I<T>(T(0)));
  const F saved_left(left), saved_right(right);
  const unsigned expected_error =
    !basic && (relation == static_cast<Relation_Symbol>(0) ||
               relation == static_cast<Relation_Symbol>(7))
      ? 2U
    : oversized ? 1U
                : 0U;
  unsigned error = 0;
  try {
    if (basic) {
      value.refine_with_linear_form_inequality(left, right);
    } else {
      value.generalized_refine_with_linear_form_inequality(left, right,
                                                           relation);
    }
  } catch (const std::invalid_argument&) {
    error = 1;
  } catch (const std::runtime_error&) {
    error = 2;
  }
  if (error != expected_error || !value.OK() ||
      value.space_dimension() != n ||
      left.space_dimension() != saved_left.space_dimension() ||
      right.space_dimension() != saved_right.space_dimension() ||
      left != saved_left || right != saved_right ||
      fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    return false;
  }
  const auto actual = O::observe(value);
  if (error || empty || (!basic && relation == NOT_EQUAL)) {
    return O::equal(n, actual, before);
  }
  if (!basic && (relation == LESS_THAN || relation == GREATER_THAN)) {
    auto l = O::zero(n), r = O::zero(n);
    if (n != 0) {
      l.coefficients[0] = O::point(1);
    }
    return C::subset(n, actual, before) &&
           O::contains(n, actual, O::guard(n, before, l, r, relation));
  }
  auto expected = before;
  if (basic || relation == LESS_OR_EQUAL || relation == EQUAL) {
    expected.push_back({{mpq_class(1)}, 0, false});
  }
  if (!basic && (relation == GREATER_OR_EQUAL || relation == EQUAL)) {
    expected.push_back({{mpq_class(-1)}, 0, false});
  }
  return O::equal(n, actual, expected);
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
template <typename T>
bool
native_filter_entries_type() {
  const Relation_Symbol named[]{EQUAL,        LESS_THAN,        LESS_OR_EQUAL,
                                GREATER_THAN, GREATER_OR_EQUAL, NOT_EQUAL};
  for (bool empty : {false, true}) {
    if (!native_filter_entry_case<T>(1, empty, true, LESS_OR_EQUAL, 0)) {
      return false;
    }
    for (auto relation : named) {
      if (!native_filter_entry_case<T>(1, empty, false, relation, 0)) {
        return false;
      }
    }
    for (unsigned n : {0U, 1U}) {
      for (unsigned side : {1U, 2U}) {
        if (!native_filter_entry_case<T>(n, empty, true, LESS_OR_EQUAL,
                                         side)) {
          return false;
        }
        for (auto relation : named) {
          if (!native_filter_entry_case<T>(n, empty, false, relation, side)) {
            return false;
          }
        }
      }
    }
  }
  if (!native_filter_entry_case<T>(0, true, true, LESS_OR_EQUAL, 0)) {
    return false;
  }
  for (auto relation : named) {
    if (!native_filter_entry_case<T>(0, true, false, relation, 0)) {
      return false;
    }
  }
  // The first orientation x <= 0 makes [1,3] mathematically empty;
  // the reversed orientation must preserve that empty represented set.
  return native_filter_entry_case<T>(1, false, true, LESS_OR_EQUAL, 0,
                                     true) &&
         native_filter_entry_case<T>(1, false, false, EQUAL, 0, true);
}

/*! @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001134 Checks empty/basic/generalized entries, both
    dimension errors before empty exits, disequality identity and literal
   cuts. */
bool
native_filter_entry_conditions() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = native_filter_entries_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = native_filter_entries_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = native_filter_entries_type<long double>() && okay;
#endif
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001134
*/
template <typename T>
bool
native_unnamed_relations_type() {
  for (unsigned n : {0U, 1U}) {
    for (bool empty : {false, true}) {
      for (auto relation : {static_cast<Relation_Symbol>(0),
                            static_cast<Relation_Symbol>(7)}) {
        if (!native_filter_entry_case<T>(n, empty, false, relation, 0)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001134 Checks runtime rejection of the two unnamed
    language-admissible relation values, with source and receiver preserved.
 */
bool
native_unnamed_relation_rejection() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = native_unnamed_relations_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = native_unnamed_relations_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = native_unnamed_relations_type<long double>() && okay;
#endif
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
template <typename T>
bool
all_unit_sign_pairs_type() {
  const std::vector<V::Linear> input{
    {{1, 0}, 3, 1}, {{-1, 0}, 3, 1}, {{0, 1}, 3, 1}, {{0, -1}, 3, 1}};
  for (unsigned right_index : {0U, 1U}) {
    for (int left_sign : {-1, 1}) {
      for (int right_sign : {-1, 1}) {
        auto left = O::zero(2), right = O::zero(2);
        left.constant = {-1, 0};
        right.constant = {0, 1};
        left.coefficients[0] = O::point(left_sign);
        right.coefficients[right_index] = O::point(right_sign);
        if (!filter_case<T>(2, input, left, right, LESS_OR_EQUAL, true) ||
            !filter_case<T>(2, input, left, right, LESS_OR_EQUAL, false)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! Equal-coordinate unit forms include both signs and both cancelling and
    opposing coefficients, with an independently projected real-set oracle.
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001134
*/
bool
all_unit_sign_pairs_preserve_the_exact_cut() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = all_unit_sign_pairs_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = all_unit_sign_pairs_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = all_unit_sign_pairs_type<long double>() && okay;
#endif
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
#endif
  return okay;
}

} // namespace

BEGIN_MAIN
DO_TEST(bounded_interval_filters);
DO_TEST(generalized_relations);
DO_TEST(generic_coordinate_export);
DO_TEST(floating_interval_store);
DO_TEST(incompatible_dimensions);
DO_TEST(sparse_and_inexact_filters);
DO_TEST(empty_coefficient_choices);
DO_TEST(exact_generalized_unit_cuts);
DO_TEST(right_unbounded_donor);
DO_TEST(native_filter_entry_conditions);
DO_TEST(native_unnamed_relation_rejection);
DO_TEST(all_unit_sign_pairs_preserve_the_exact_cut);
END_MAIN
