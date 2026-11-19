/* Independent rational models for octagonal bound tuples.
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
#include "octagonalshapedistanceoracle.hh"
#include <array>
#include <cstdint>
#include <cfenv>

namespace {

namespace D = Octagonal_Shape_Distance_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
/*!
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
using Q = Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
using Rows = std::vector<C::Linear>;

/*!
  @verifies PPL-SPEC-001230
*/
struct Model {
  unsigned n;
  Rows rows;
  bool forced_empty = false;
};

/*!
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
const Rounding_Dir directions[] = {ROUND_DOWN, ROUND_UP,
                                   ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION};

/* @verifies PPL-SPEC-001230
   @verifies PPL-SPEC-001231
   @verifies PPL-SPEC-001232
   @verifies PPL-SPEC-001233 */
struct Precision_Guard {
  unsigned saved = irrational_precision();

  /* @verifies PPL-SPEC-001230
     @verifies PPL-SPEC-001231
     @verifies PPL-SPEC-001232
     @verifies PPL-SPEC-001233 */
  ~Precision_Guard() {
    set_irrational_precision(saved);
  }
};

/*!
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
std::vector<Model>
models(unsigned n) {
  std::vector<Model> r{{n, {}}, {n, {}, true}};
  if (!n) {
    return r;
  }
  std::vector<int> a(n), b(n);
  a[0] = 1;
  b[0] = -1;
  r.push_back({n, {{a, 2, 1}, {b, 3, 1}}});
  r.push_back({n, {{a, -1, 0}}});
  r.push_back({n, {{a, -1, 1}, {b, 0, 1}}});
  if (n > 1) {
    a[1] = -1;
    b[1] = 1;
    r.push_back({n, {{a, -1, 0}}});
    std::vector<int> y(n);
    y[1] = 1;
    r.push_back({n, {{a, -1, 1}, {y, 2, 1}}});
    std::vector<int> sum(n);
    sum[0] = sum[1] = 1;
    r.push_back({n, {{sum, -1, 0}}});
    r.push_back({n, {{sum, 2, 1}, {y, 1, 1}, {b, 3, 1}}});
  }
  if (n > 2) {
    r.push_back({n,
                 {{{1, -1, 0}, 1, 1},
                  {{0, 1, -1}, -2, 1},
                  {{1, 0, 0}, 3, 1},
                  {{0, 0, -1}, 4, 1}}});
  }
  return r;
}

/*!
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
template <class T>
Octagonal_Shape<T>
shape(const Model& m, unsigned history = 0) {
  Octagonal_Shape<T> result(m.n, m.forced_empty ? EMPTY : UNIVERSE);
  if (!m.forced_empty) {
    result.add_constraints(V::constraints(m.n, m.rows));
  }
  if (history == 1) {
    (void)result.is_empty();
  }
  if (history == 2) {
    (void)result.minimized_constraints();
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
template <class To, class T>
bool
basic(unsigned metric, Checked_Number<To, Extended_Number_Policy>& r,
      const Octagonal_Shape<T>& x, const Octagonal_Shape<T>& y,
      Rounding_Dir dir) {
  if (metric == 0) {
    return rectilinear_distance_assign(r, x, y, dir);
  }
  if (metric == 1) {
    return euclidean_distance_assign(r, x, y, dir);
  }
  return l_infinity_distance_assign(r, x, y, dir);
}

/*!
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
template <class Temp, class To, class T>
bool
explicit_temp(unsigned metric, Checked_Number<To, Extended_Number_Policy>& r,
              const Octagonal_Shape<T>& x, const Octagonal_Shape<T>& y,
              Rounding_Dir dir) {
  using Call = bool (*)(Checked_Number<To, Extended_Number_Policy>&,
                        const Octagonal_Shape<T>&, const Octagonal_Shape<T>&,
                        Rounding_Dir);
  Call call;
  if (metric == 0) {
    call = &Parma_Polyhedra_Library::rectilinear_distance_assign<Temp, To, T>;
  } else if (metric == 1) {
    call = &Parma_Polyhedra_Library::euclidean_distance_assign<Temp, To, T>;
  } else {
    call = &Parma_Polyhedra_Library::l_infinity_distance_assign<Temp, To, T>;
  }
  return call(r, x, y, dir);
}

/*!
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
template <class Work, class To, class T>
bool
workspace(unsigned metric, Checked_Number<To, Extended_Number_Policy>& r,
          const Octagonal_Shape<T>& x, const Octagonal_Shape<T>& y,
          Rounding_Dir dir, Work& a, Work& b, Work& c) {
  if (metric == 0) {
    return rectilinear_distance_assign(r, x, y, dir, a, b, c);
  }
  if (metric == 1) {
    return euclidean_distance_assign(r, x, y, dir, a, b, c);
  }
  return l_infinity_distance_assign(r, x, y, dir, a, b, c);
}

/*!
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
template <class To, class T>
bool
verify(unsigned metric, Rounding_Dir dir, bool defined,
       const Checked_Number<To, Extended_Number_Policy>& result,
       const Octagonal_Shape<T>& x, const Octagonal_Shape<T>& y,
       const D::Table& before_x, const D::Table& before_y, bool exact_source,
       bool exact_linear = false) {
  const auto after_x = D::observe(x), after_y = D::observe(y);
  if (!defined || !x.OK() || !y.OK() || !D::same_set(before_x, after_x) ||
      !D::same_set(before_y, after_y)) {
    return false;
  }
  const auto cx = D::canonical(before_x), cy = D::canonical(before_y);
  if (exact_source &&
      (!D::same_table(cx, after_x) || !D::same_table(cy, after_y))) {
    return false;
  }
  return D::result_bound(
    result,
    D::norms(exact_source ? cx : after_x, exact_source ? cy : after_y),
    metric, dir, exact_linear);
}

/*! @verifies PPL-SPEC-001231
 * @verifies PPL-SPEC-001232
 * @verifies PPL-SPEC-001233
 * @verifies PPL-SPEC-001230 Checks independent primitive suprema, all nine
 * forms, cold/classified/reduced histories and exact source preservation. */
bool
rational_support_norms() {
  Precision_Guard precision;
  set_irrational_precision(32);
  for (unsigned n = 0; n <= 2; ++n) {
    const auto catalog = models(n);
    for (std::size_t i = 0; i < catalog.size(); ++i) {
      for (std::size_t j = 0; j < catalog.size(); ++j) {
        const unsigned history = unsigned((i + j) % 3);
        for (unsigned metric = 0; metric != 3; ++metric) {
          for (Rounding_Dir dir : directions) {
            for (unsigned form = 0; form != 4; ++form) {
              const auto x = shape<mpq_class>(catalog[i], history),
                         y = shape<mpq_class>(catalog[j], history);
              const auto bx = D::observe(x), by = D::observe(y);
              Q result;
              bool defined;
              if (form == 0) {
                defined = basic(metric, result, x, y, dir);
              } else if (form == 1) {
                defined = explicit_temp<mpq_class>(metric, result, x, y, dir);
              } else if (form == 2) {
                mpq_class a = 17, b = 19, c = 23;
                defined = workspace(metric, result, x, y, dir, a, b, c);
              } else {
                Q a, b, c;
                defined = workspace(metric, result, x, y, dir, a, b, c);
              }
              if (!verify(metric, dir, defined, result, x, y, bx, by, true,
                          true)) {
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

/*! @verifies PPL-SPEC-001231
 * @verifies PPL-SPEC-001232
 * @verifies PPL-SPEC-001233
 * @verifies PPL-SPEC-001230 Checks literal translated Pythagorean
 * differences, singleton tuple geometry, irrational precision and integer
 * result profiles.
 */
bool
literal_norms_and_precision() {
  Precision_Guard precision;
  const Model left{1, {{{1}, -10, 1}, {{-1}, 11, 1}}},
    right{1, {{{1}, -7, 1}, {{-1}, 15, 1}}};
  const auto x = shape<mpq_class>(left), y = shape<mpq_class>(right);
  const auto bx = D::canonical(D::observe(x)),
             by = D::canonical(D::observe(y));
  const auto n = D::norms(bx, by);
  if (n.sum != 14 || n.squares != 100 || n.maximum != 8) {
    return false;
  }
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (Rounding_Dir dir : directions) {
      Q result;
      if (!basic(metric, result, x, y, dir) ||
          result.raw_value() != (metric == 0   ? 14
                                 : metric == 1 ? 10
                                               : 8)) {
        return false;
      }
    }
  }
  const auto p = shape<mpq_class>({1, {{{1}, 0, 0}}}),
             q = shape<mpq_class>({1, {{{1}, -1, 0}}});
  const auto pn =
    D::norms(D::canonical(D::observe(p)), D::canonical(D::observe(q)));
  if (pn.sum != 4 || pn.squares != 8 || pn.maximum != 2) {
    return false;
  }
  for (unsigned dimension : {1U, 2U, 3U}) {
    Octagonal_Shape<mpq_class> origin(dimension), translated(dimension);
    for (unsigned variable = 0; variable < dimension; ++variable) {
      origin.add_constraint(Variable(variable) == 0);
      translated.add_constraint(Variable(variable) ==
                                (variable == 0 ? 1 : 0));
    }
    const auto a = D::canonical(D::observe(origin));
    const auto b = D::canonical(D::observe(translated));
    const auto literal = D::norms(a, b);
    if (a.entries.size() != 2 * dimension * (dimension + 1) ||
        literal.sum != 4 * dimension ||
        literal.squares != 4 * dimension + 4 || literal.maximum != 2) {
      return false;
    }
    for (unsigned metric = 0; metric != 3; ++metric) {
      for (Rounding_Dir dir : directions) {
        Q result;
        if (!basic(metric, result, origin, translated, dir) ||
            !D::result_bound(result, literal, metric, dir, true)) {
          return false;
        }
      }
    }
  }
  for (unsigned requested_precision : {8U, 32U, 80U}) {
    set_irrational_precision(requested_precision);
    for (unsigned metric = 0; metric != 3; ++metric) {
      for (Rounding_Dir dir : directions) {
        Q result;
        if (!basic(metric, result, p, q, dir) ||
            !D::result_bound(result, pn, metric, dir, true) ||
            irrational_precision() != requested_precision) {
          return false;
        }
        Checked_Number<mpz_class, Extended_Number_Policy> integer;
        if (!basic(metric, integer, p, q, dir) ||
            !D::result_bound(integer, pn, metric, dir) ||
            !explicit_temp<mpq_class>(metric, integer, p, q, dir) ||
            !D::result_bound(integer, pn, metric, dir)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001231
 * @verifies PPL-SPEC-001232
 * @verifies PPL-SPEC-001233
 * @verifies PPL-SPEC-001230 Checks result overlap to each raw/checked
 * workspace and identical source owners using entry values. */
bool
workspace_aliases_and_same_owner() {
  const auto x = shape<mpq_class>({1, {{{3}, 1, 1}, {{-3}, 4, 1}}}),
             y = shape<mpq_class>({1, {{{3}, 4, 1}, {{-3}, 7, 1}}});
  const auto bx = D::observe(x), by = D::observe(y);
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (Rounding_Dir dir : directions) {
      for (unsigned alias = 0; alias != 3; ++alias) {
        Q result;
        result.raw_value() = 17;
        mpq_class first = 19, second = 23;
        mpq_class* raw[] = {&first, &second, &result.raw_value()};
        std::swap(raw[alias], raw[2]);
        if (!verify(
              metric, dir,
              workspace(metric, result, x, y, dir, *raw[0], *raw[1], *raw[2]),
              result, x, y, bx, by, true, true)) {
          return false;
        }
        Q a, b, c;
        Q* checked[] = {&a, &b, &c};
        if (!verify(metric, dir,
                    workspace(metric, *checked[alias], x, y, dir, a, b, c),
                    *checked[alias], x, y, bx, by, true, true)) {
          return false;
        }
      }
      Q zero;
      if (!basic(metric, zero, x, x, dir) || zero != 0) {
        return false;
      }
    }
  }
  return D::same_set(bx, D::observe(x)) && D::same_set(by, D::observe(y));
}

/*! @verifies PPL-SPEC-001230 Checks ordinary mismatch before output/workspace
 * modification for all forms, dimensions, emptiness and scalar-valid
 * requests.
 */
bool
dimension_mismatch_preserves_outputs() {
  const Rounding_Dir requests[] = {ROUND_DOWN,
                                   ROUND_UP,
                                   ROUND_IGNORE,
                                   ROUND_NOT_NEEDED,
                                   ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION};
  for (unsigned n = 0; n <= 3; ++n) {
    for (bool xe : {false, true}) {
      for (bool ye : {false, true}) {
        const Octagonal_Shape<mpq_class> x(n, xe ? EMPTY : UNIVERSE),
          y(n + 1, ye ? EMPTY : UNIVERSE);
        const auto bx = D::observe(x), by = D::observe(y);
        for (unsigned metric = 0; metric != 3; ++metric) {
          for (Rounding_Dir dir : requests) {
            Q result;
            result.raw_value() = 29;
            mpq_class a = 31, b = 37, c = 41;
            if (workspace(metric, result, x, y, dir, a, b, c) ||
                result.raw_value() != 29 || a != 31 || b != 37 || c != 41) {
              return false;
            }
            if (basic(metric, result, x, y, dir) ||
                result.raw_value() != 29 ||
                explicit_temp<mpq_class>(metric, result, x, y, dir) ||
                result.raw_value() != 29) {
              return false;
            }
            Q t0, t1, t2;
            t0.raw_value() = 31;
            t1.raw_value() = 37;
            t2.raw_value() = 41;
            if (workspace(metric, t1, x, y, dir, t0, t1, t2) ||
                t0.raw_value() != 31 || t1.raw_value() != 37 ||
                t2.raw_value() != 41) {
              return false;
            }
          }
        }
        if (!D::same_set(bx, D::observe(x)) ||
            !D::same_set(by, D::observe(y))) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001230 Checks direct zero/infinity assignment paths
 * with scalar-valid directions, including dimension-zero and lazy emptiness.
 */
bool
exceptional_boundary_requests() {
  const Rounding_Dir requests[] = {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                                   ROUND_NOT_NEEDED};
  const std::vector<Model> catalog{{0, {}},
                                   {0, {}, true},
                                   {1, {}, true},
                                   {1, {{{1}, -1, 1}, {{-1}, 0, 1}}},
                                   {1, {}}};
  for (const auto& a : catalog) {
    for (const auto& b : catalog) {
      if (a.n == b.n && (a.n == 0 || a.forced_empty || b.forced_empty ||
                         (!a.rows.empty()) || (!b.rows.empty()))) {
        for (unsigned metric = 0; metric != 3; ++metric) {
          for (Rounding_Dir dir : requests) {
            const auto x = shape<mpq_class>(a), y = shape<mpq_class>(b);
            const auto bx = D::observe(x), by = D::observe(y);
            Q result;
            if (!verify(metric, dir, basic(metric, result, x, y, dir), result,
                        x, y, bx, by, true, true)) {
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
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
template <class T>
bool
integral_source() {
  for (unsigned history = 0; history != 3; ++history) {
    const auto x = shape<T>(
                 {2, {{{1, -1}, -1, 0}, {{0, 1}, 2, 1}, {{0, -1}, 3, 1}}},
                 history),
               y = shape<T>(
                 {2, {{{1, -1}, 2, 0}, {{0, 1}, 1, 1}, {{0, -1}, 4, 1}}},
                 history);
    const auto bx = D::observe(x), by = D::observe(y);
    for (unsigned metric = 0; metric != 3; ++metric) {
      for (Rounding_Dir dir : directions) {
        Q r;
        if (!verify(metric, dir, basic(metric, r, x, y, dir), r, x, y, bx, by,
                    false, true)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001231
 * @verifies PPL-SPEC-001232
 * @verifies PPL-SPEC-001233
 * @verifies PPL-SPEC-001230 Checks bounded/unbounded integral-bound real
 * carriers independently of the selected result arithmetic. */
bool
integral_bound_profiles() {
  return integral_source<mpz_class>() && integral_source<std::int32_t>() &&
         integral_source<std::int8_t>() && integral_source<unsigned char>();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/* @verifies PPL-SPEC-001230
   @verifies PPL-SPEC-001231
   @verifies PPL-SPEC-001232
   @verifies PPL-SPEC-001233 */
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /* @verifies PPL-SPEC-001230
     @verifies PPL-SPEC-001231
     @verifies PPL-SPEC-001232
     @verifies PPL-SPEC-001233 */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /* @verifies PPL-SPEC-001230
     @verifies PPL-SPEC-001231
     @verifies PPL-SPEC-001232
     @verifies PPL-SPEC-001233 */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
template <class F>
bool
native_profile() {
  Rounding_Scope rounding;
  const auto x = shape<F>(
               {2, {{{3, 0}, 1, 1}, {{-3, 0}, 4, 1}, {{3, -3}, -1, 1}}}),
             y = shape<F>(
               {2, {{{3, 0}, 2, 1}, {{-3, 0}, 5, 1}, {{3, -3}, 2, 1}}});
  const auto bx = D::observe(x), by = D::observe(y);
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (Rounding_Dir dir : directions) {
      Checked_Number<F, Extended_Number_Policy> r;
      if (!verify(metric, dir, basic(metric, r, x, y, dir), r, x, y, bx, by,
                  false) ||
          !verify(metric, dir, explicit_temp<mpq_class>(metric, r, x, y, dir),
                  r, x, y, bx, by, false)) {
        return false;
      }
      F a = 17, b = 19, c = 23;
      if (!verify(metric, dir, workspace(metric, r, x, y, dir, a, b, c), r, x,
                  y, bx, by, false)) {
        return false;
      }
    }
  }
  const auto u = shape<mpq_class>({1, {{{3}, 1, 1}, {{-3}, 2, 1}}}),
             v = shape<mpq_class>({1, {{{3}, 4, 1}, {{-3}, 5, 1}}});
  const auto bu = D::observe(u), bv = D::observe(v);
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (Rounding_Dir dir : directions) {
      Checked_Number<F, Extended_Number_Policy> r;
      if (!verify(metric, dir, basic(metric, r, u, v, dir), r, u, v, bu, bv,
                  true) ||
          !verify(metric, dir, explicit_temp<mpq_class>(metric, r, u, v, dir),
                  r, u, v, bu, bv, true)) {
        return false;
      }
      F a = 17, b = 19, c = 23;
      if (!verify(metric, dir, workspace(metric, r, u, v, dir, a, b, c), r, u,
                  v, bu, bv, true)) {
        return false;
      }
    }
  }
  return fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001231
 * @verifies PPL-SPEC-001232
 * @verifies PPL-SPEC-001233
 * @verifies PPL-SPEC-001230 Checks selected rounded tables, native source
 * preservation, inexact workspace/final conversion and caller-UP
 * preservation.
 */
bool
native_profiles_and_inexact_conversions() {
  Precision_Guard precision;
  set_irrational_precision(48);
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_profile<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = native_profile<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = native_profile<long double>() && ok;
#endif
  return ok;
}

/*!
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
template <typename Work>
bool
directed_octagonal_components_type() {
  using W = Checked_Number<Work, Extended_Number_Policy>;
  for (int sign : {-1, 1}) {
    for (unsigned separation : {0U, 1U, 2U}) {
      const mpq_class a = mpq_class(sign, 3);
      const mpq_class b = separation == 0   ? a
                          : separation == 1 ? mpq_class(4 * sign, 11)
                                            : mpq_class(10 * sign, 3);
      const auto x = shape<mpq_class>({1, {{{3}, -sign, 0}}});
      const auto y = separation == 0 ? x
                     : separation == 1
                       ? shape<mpq_class>({1, {{{11}, -4 * sign, 0}}})
                       : shape<mpq_class>({1, {{{3}, -10 * sign, 0}}});
      const auto before_x = D::observe(x), before_y = D::observe(y);
      mpq_class delta = a - b;
      if (delta < 0) {
        delta = -delta;
      }
      D::Norms expected;
      expected.sum = 4 * delta;
      expected.squares = 8 * delta * delta;
      expected.maximum = 2 * delta;
      for (bool same_owner : {false, true}) {
        if (same_owner && separation != 0) {
          continue;
        }
        const Octagonal_Shape<mpq_class>& right = same_owner ? x : y;
        for (unsigned metric = 0; metric != 3; ++metric) {
          for (Rounding_Dir dir : directions) {
            for (unsigned form = 0; form != 4; ++form) {
              W result;
              bool defined;
              if (form == 0) {
                defined = basic(metric, result, x, right, dir);
              } else if (form == 1) {
                defined = explicit_temp<Work>(metric, result, x, right, dir);
              } else if (form == 2) {
                Work u, v, w;
                Work* scratch[] = {&u, &v, &w};
                scratch[metric] = &result.raw_value();
                defined = workspace(metric, result, x, right, dir,
                                    *scratch[0], *scratch[1], *scratch[2]);
              } else {
                W u, v, w;
                W* scratch[] = {&u, &v, &w};
                scratch[metric] = &result;
                defined = workspace(metric, result, x, right, dir,
                                    *scratch[0], *scratch[1], *scratch[2]);
              }
              if (!defined ||
                  !D::result_bound(result, expected, metric, dir)) {
                return false;
              }
              mpq_class observed;
              assign_r(observed, result, ROUND_NOT_NEEDED);
              if (observed < 0) {
                return false;
              }
            }
          }
        }
      }
      if (!x.OK() || !y.OK() || !D::same_set(before_x, D::observe(x)) ||
          !D::same_set(before_y, D::observe(y))) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001231
    @verifies PPL-SPEC-001232
    @verifies PPL-SPEC-001233
    @verifies PPL-SPEC-001230 */
bool
downward_component_conversion_bounds() {
  Precision_Guard precision;
  set_irrational_precision(48);
  static_assert(Distance_Difference_Needs_Clamp<mpq_class, mpz_class>::value);
  static_assert(!Distance_Difference_Needs_Clamp<mpq_class, Q>::value);
  static_assert(
    !Distance_Difference_Needs_Clamp<mpz_class, mpz_class>::value);
  bool okay = directed_octagonal_components_type<std::int8_t>() &&
              directed_octagonal_components_type<mpz_class>() &&
              directed_octagonal_components_type<mpq_class>();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  if (std::fesetround(FE_UPWARD) != 0) {
    std::fesetenv(&saved);
    return false;
  }
  try {
#if PPL_SUPPORTED_FLOAT
    okay = directed_octagonal_components_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
    okay = directed_octagonal_components_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    okay = directed_octagonal_components_type<long double>() && okay;
#endif
  } catch (...) {
    std::fesetenv(&saved);
    throw;
  }
  okay = std::fegetround() == FE_UPWARD && okay;
  okay = std::fesetenv(&saved) == 0 && okay;
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001230
    @verifies PPL-SPEC-001231
    @verifies PPL-SPEC-001232
    @verifies PPL-SPEC-001233 Checks directed bounded-result overflow and
    distinguishes exact rational scratch from rounded bounded scratch. */
bool
bounded_result_profiles() {
  Precision_Guard precision;
  set_irrational_precision(48);
  const Variable x(0);
  Octagonal_Shape<mpq_class> left(1), right(1);
  left.add_constraint(x == 0);
  right.add_constraint(x == 60);
  const auto before_left = D::observe(left), before_right = D::observe(right);
  const D::Norms expected{true, false, 240, 28800, 120};
  using Bounded = Checked_Number<std::int8_t, Extended_Number_Policy>;
  for (unsigned metric = 0; metric < 3; ++metric) {
    for (Rounding_Dir dir : directions) {
      Bounded result;
      if (!basic(metric, result, left, right, dir) ||
          !D::result_bound(result, expected, metric, dir)) {
        return false;
      }
      if (!explicit_temp<mpq_class>(metric, result, left, right, dir) ||
          !D::result_bound(result, expected, metric, dir)) {
        return false;
      }
      if (metric == 2) {
        if (result.raw_value() != 120) {
          return false;
        }
      } else if (round_up(dir)) {
        if (!is_plus_infinity(result)) {
          return false;
        }
      } else if (result.raw_value() != 126) {
        return false;
      }
    }
  }
  return left.OK() && right.OK() &&
         D::same_set(before_left, D::observe(left)) &&
         D::same_set(before_right, D::observe(right));
}

/*!
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
template <class To, class T, bool AllForms>
bool
typed_boundary_protocol() {
  using Result_Number = Checked_Number<To, Extended_Number_Policy>;
  const Variable x(0);
  const Rounding_Dir requests[] = {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                                   ROUND_NOT_NEEDED};
  for (unsigned dimension : {0U, 2U}) {
    for (unsigned left_state = 0; left_state < 3; ++left_state) {
      for (unsigned right_state = 0; right_state < 3; ++right_state) {
        if ((dimension == 0 || (std::numeric_limits<T>::is_integer &&
                                !std::numeric_limits<T>::is_signed)) &&
            (left_state == 2 || right_state == 2)) {
          continue;
        }
        const auto seed = [&](unsigned n, unsigned state) {
          Octagonal_Shape<T> value(n, state == 1 ? EMPTY : UNIVERSE);
          if (state == 2) {
            value.add_constraint(x >= 1);
            value.add_constraint(x <= 0);
          }
          return value;
        };
        for (bool mismatch : {false, true}) {
          for (unsigned metric = 0; metric < 3; ++metric) {
            for (Rounding_Dir dir : requests) {
              for (unsigned form = 0; form < (AllForms ? 4U : 2U); ++form) {
                const auto left = seed(dimension, left_state);
                const auto right =
                  seed(dimension + unsigned(mismatch), right_state);
                const auto before_left = D::observe(left);
                const auto before_right = D::observe(right);
                Result_Number result;
                assign_r(result, 17, ROUND_NOT_NEEDED);
                To a = 19, b = 23, c = 29;
                Result_Number ca, cb, cc;
                assign_r(ca, 19, ROUND_NOT_NEEDED);
                assign_r(cb, 23, ROUND_NOT_NEEDED);
                assign_r(cc, 29, ROUND_NOT_NEEDED);
                bool defined;
                if (form == 0) {
                  defined = basic(metric, result, left, right, dir);
                } else if (form == 1) {
                  defined = explicit_temp<mpq_class>(metric, result, left,
                                                     right, dir);
                } else if constexpr (AllForms) {
                  if (form == 2) {
                    defined =
                      workspace(metric, result, left, right, dir, a, b, c);
                  } else {
                    defined =
                      workspace(metric, result, left, right, dir, ca, cb, cc);
                  }
                } else {
                  return false;
                }
                if (defined == mismatch) {
                  return false;
                }
                if (mismatch) {
                  if (result != 17 || a != 19 || b != 23 || c != 29 ||
                      ca != 19 || cb != 23 || cc != 29) {
                    return false;
                  }
                } else if ((left_state != 0) != (right_state != 0)) {
                  if (!is_plus_infinity(result)) {
                    return false;
                  }
                } else if (result != 0) {
                  return false;
                }
                if (!left.OK() || !right.OK() ||
                    !D::same_set(before_left, D::observe(left)) ||
                    !D::same_set(before_right, D::observe(right))) {
                  return false;
                }
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001230
    @verifies PPL-SPEC-001231
    @verifies PPL-SPEC-001232
    @verifies PPL-SPEC-001233 Checks boundary and mismatch outcomes in each
    assessed source/result/workspace type, keeping source denotations. */
bool
typed_boundaries_and_mismatches() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope rounding;
#endif
  bool okay = typed_boundary_protocol<mpz_class, mpq_class, true>() &&
              typed_boundary_protocol<std::int8_t, mpq_class, true>() &&
              typed_boundary_protocol<mpq_class, mpz_class, false>() &&
              typed_boundary_protocol<mpq_class, std::int32_t, false>() &&
              typed_boundary_protocol<mpq_class, std::int8_t, false>() &&
              typed_boundary_protocol<mpq_class, unsigned char, false>();
#if PPL_SUPPORTED_FLOAT
  okay = typed_boundary_protocol<float, float, true>() &&
         typed_boundary_protocol<float, mpq_class, true>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = typed_boundary_protocol<double, double, true>() &&
         typed_boundary_protocol<double, mpq_class, true>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = typed_boundary_protocol<long double, long double, true>() &&
         typed_boundary_protocol<long double, mpq_class, true>() && okay;
#endif
  return okay;
}

} // namespace

BEGIN_MAIN
DO_TEST(typed_boundaries_and_mismatches);
DO_TEST(bounded_result_profiles);
DO_TEST(rational_support_norms);
DO_TEST(literal_norms_and_precision);
DO_TEST(workspace_aliases_and_same_owner);
DO_TEST(dimension_mismatch_preserves_outputs);
DO_TEST(exceptional_boundary_requests);
DO_TEST(integral_bound_profiles);
DO_TEST(native_profiles_and_inexact_conversions);
DO_TEST(downward_component_conversion_bounds);
END_MAIN
