/* Box endpoint-tuple distance contracts.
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
#include "boxdistanceoracle.hh"
#include <cfenv>

namespace {

using namespace Box_Distance_Oracle;
/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
using Q = Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
const Rounding_Dir directions[] = {ROUND_DOWN, ROUND_UP,
                                   ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION};

/*!
  \brief Restore irrational precision after exact box-distance controls.
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
struct Precision_Guard {
  unsigned saved = irrational_precision();

  /*!
    \brief Restore irrational precision after exact box-distance controls.
    @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055
  */
  ~Precision_Guard() {
    set_irrational_precision(saved);
  }
};

/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
template <typename T, typename I>
bool
default_distance(unsigned metric,
                 Checked_Number<T, Extended_Number_Policy>& r,
                 const Box<I>& x, const Box<I>& y, Rounding_Dir dir) {
  switch (metric) {
  case 0:
    return rectilinear_distance_assign(r, x, y, dir);
  case 1:
    return euclidean_distance_assign(r, x, y, dir);
  default:
    return l_infinity_distance_assign(r, x, y, dir);
  }
}

/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
template <typename Temp, typename T, typename I>
bool
explicit_distance(unsigned metric,
                  Checked_Number<T, Extended_Number_Policy>& r,
                  const Box<I>& x, const Box<I>& y, Rounding_Dir dir) {
  using Call = bool (*)(Checked_Number<T, Extended_Number_Policy>&,
                        const Box<I>&, const Box<I>&, Rounding_Dir);
  Call call;
  switch (metric) {
  case 0:
    call = &Parma_Polyhedra_Library::rectilinear_distance_assign<Temp, T, I>;
    break;
  case 1:
    call = &Parma_Polyhedra_Library::euclidean_distance_assign<Temp, T, I>;
    break;
  default:
    call = &Parma_Polyhedra_Library::l_infinity_distance_assign<Temp, T, I>;
    break;
  }
  return call(r, x, y, dir);
}

/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
template <typename Work, typename T, typename I>
bool
workspace_distance(unsigned metric,
                   Checked_Number<T, Extended_Number_Policy>& r,
                   const Box<I>& x, const Box<I>& y, Rounding_Dir dir,
                   Work& a, Work& b, Work& c) {
  switch (metric) {
  case 0:
    return rectilinear_distance_assign(r, x, y, dir, a, b, c);
  case 1:
    return euclidean_distance_assign(r, x, y, dir, a, b, c);
  default:
    return l_infinity_distance_assign(r, x, y, dir, a, b, c);
  }
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
rational_endpoint_norms() {
  Precision_Guard precision;
  set_irrational_precision(32);
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& a : distance_models(n)) {
      for (const Product& b : distance_models(n)) {
        for (unsigned metric = 0; metric != 3; ++metric) {
          for (Rounding_Dir dir : directions) {
            Rational_Box x = box(a), y = box(b);
            const Norms expected = norms(a, b);
            Q result;
            if (!default_distance(metric, result, x, y, dir) ||
                !result_bound(result, expected, metric, dir, true)) {
              return false;
            }
            if (!explicit_distance<mpq_class>(metric, result, x, y, dir) ||
                !result_bound(result, expected, metric, dir, true)) {
              return false;
            }
            mpq_class t0 = 17, t1 = 19, t2 = 23;
            if (!workspace_distance(metric, result, x, y, dir, t0, t1, t2) ||
                !result_bound(result, expected, metric, dir, true)) {
              return false;
            }
            Q c0, c1, c2;
            if (!workspace_distance(metric, result, x, y, dir, c0, c1, c2) ||
                !result_bound(result, expected, metric, dir, true) ||
                !x.OK() || !y.OK() || !same(observe(x), a) ||
                !same(observe(y), b)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
workspace_aliases_and_identical_sources() {
  Precision_Guard precision;
  set_irrational_precision(40);
  const Product a{{bounded(-2, 3), bounded(q(1, 3), q(7, 3), true, false)},
                  false};
  const Product b{{bounded(1, 5), bounded(q(-2, 3), q(10, 3), false, true)},
                  false};
  const Norms expected = norms(a, b);
  const Rational_Box x = box(a), y = box(b);
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (Rounding_Dir dir : directions) {
      for (unsigned alias = 0; alias != 3; ++alias) {
        Q result;
        result.raw_value() = 17;
        mpq_class other1 = 19, other2 = 23;
        mpq_class* raw[] = {&other1, &other2, &result.raw_value()};
        std::swap(raw[alias], raw[2]);
        if (!workspace_distance(metric, result, x, y, dir, *raw[0], *raw[1],
                                *raw[2]) ||
            !result_bound(result, expected, metric, dir, true)) {
          return false;
        }
        Q c0, c1, c2;
        Q* checked[] = {&c0, &c1, &c2};
        if (!workspace_distance(metric, *checked[alias], x, y, dir, c0, c1,
                                c2) ||
            !result_bound(*checked[alias], expected, metric, dir, true)) {
          return false;
        }
      }
      Q zero;
      if (!default_distance(metric, zero, x, x, dir) ||
          zero.raw_value() != 0) {
        return false;
      }
    }
  }
  return same(observe(x), a) && same(observe(y), b);
}

/*! @verifies PPL-SPEC-001055 */
bool
mismatch_preserves_outputs() {
  const Rounding_Dir requests[] = {ROUND_DOWN,
                                   ROUND_UP,
                                   ROUND_IGNORE,
                                   ROUND_NOT_NEEDED,
                                   ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION};
  for (unsigned n = 0; n <= 3; ++n) {
    for (bool xe : {false, true}) {
      for (bool ye : {false, true}) {
        const Rational_Box x(n, xe ? EMPTY : UNIVERSE),
          y(n + 1, ye ? EMPTY : UNIVERSE);
        for (unsigned metric = 0; metric != 3; ++metric) {
          for (Rounding_Dir dir : requests) {
            Q result;
            result.raw_value() = 29;
            mpq_class a = 31, b = 37, c = 41;
            if (workspace_distance(metric, result, x, y, dir, a, b, c) ||
                result.raw_value() != 29 || a != 31 || b != 37 || c != 41) {
              return false;
            }
            if (default_distance(metric, result, x, y, dir) ||
                result.raw_value() != 29 ||
                explicit_distance<mpq_class>(metric, result, x, y, dir) ||
                result.raw_value() != 29) {
              return false;
            }
            Q t0, t1, t2;
            t0.raw_value() = 31;
            t1.raw_value() = 37;
            t2.raw_value() = 41;
            if (workspace_distance(metric, t1, x, y, dir, t0, t1, t2) ||
                t0.raw_value() != 31 || t1.raw_value() != 37 ||
                t2.raw_value() != 41) {
              return false;
            }
          }
        }
        if (x.space_dimension() != n || y.space_dimension() != n + 1 ||
            x.is_empty() != xe || y.is_empty() != ye) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
exact_geometric_distinctions_and_precision() {
  Precision_Guard precision;
  const Product a{{bounded(0, 1)}, false}, b{{bounded(1, 2)}, false};
  const Rational_Box x = box(a), y = box(b);
  const Norms expected = norms(a, b);
  if (expected.sum != 2 || expected.squares != 2 || expected.maximum != 1) {
    return false;
  }
  for (unsigned p : {8U, 32U, 80U}) {
    set_irrational_precision(p);
    for (unsigned metric = 0; metric != 3; ++metric) {
      for (Rounding_Dir dir : directions) {
        Q result;
        if (!default_distance(metric, result, x, y, dir) ||
            !result_bound(result, expected, metric, dir, true) ||
            irrational_precision() != p) {
          return false;
        }
      }
    }
  }
  const Product pythagorean{{bounded(0, 0), bounded(0, 0)}, false};
  const Product shift{{bounded(0, 3), bounded(0, 4)}, false};
  Q five;
  return euclidean_distance_assign(five, box(pythagorean), box(shift),
                                   ROUND_UP) &&
         five.raw_value() == 5;
}

/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
template <typename T, typename Info>
bool
integral_source_profile() {
  using I = Interval<T, Info>;
  using B = Box<I>;
  const Product pa{{bounded(-2, 3), bounded(1, 1)}, false};
  const Product pb{{bounded(1, 5), bounded(-1, 0)}, false};
  const Norms expected = norms(pa, pb);
  B a(2), b(2);
  a.set_interval(Variable(0), I(T(-2)));
  I i(T(-2));
  i.join_assign(T(3));
  a.set_interval(Variable(0), i);
  a.set_interval(Variable(1), I(T(1)));
  i.assign(T(1));
  i.join_assign(T(5));
  b.set_interval(Variable(0), i);
  i.assign(T(-1));
  i.join_assign(T(0));
  b.set_interval(Variable(1), i);
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (Rounding_Dir dir : directions) {
      Q result;
      if (!explicit_distance<mpq_class>(metric, result, a, b, dir) ||
          !result_bound(result, expected, metric, dir, true)) {
        return false;
      }
    }
  }
  return a.OK() && b.OK() && same(observe(a), pa) && same(observe(b), pb);
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
integral_profiles_and_results() {
  Precision_Guard precision;
  set_irrational_precision(40);
  if (!integral_source_profile<int, Integer_Interval_Info>() ||
      !integral_source_profile<int, Rational_Interval_Info>() ||
      !integral_source_profile<mpz_class, Integer_Interval_Info>()) {
    return false;
  }
  const Product a{{bounded(0, 0)}, false}, b{{bounded(1, 1)}, false};
  const Rational_Box x = box(a), y = box(b);
  const Norms expected = norms(a, b);
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (Rounding_Dir dir : directions) {
      Checked_Number<mpz_class, Extended_Number_Policy> result;
      if (!default_distance(metric, result, x, y, dir) ||
          !result_bound(result, expected, metric, dir)) {
        return false;
      }
      if (!explicit_distance<mpq_class>(metric, result, x, y, dir) ||
          !result_bound(result, expected, metric, dir)) {
        return false;
      }
    }
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
template <typename F>
bool
floating_profile() {
  using I = Interval<F, Floating_Real_Open_Interval_Info>;
  using B = Box<I>;
  const Product a{{bounded(q(-3, 2), q(7, 2), true, false), bounded(0, 1)},
                  false};
  const Product b{{bounded(q(1, 2), q(9, 2), false, true), bounded(1, 2)},
                  false};
  B x(2), y(2);
  auto seed = [](B& v, const Product& p) {
    for (unsigned k = 0; k < 2; ++k) {
      const Axis& axis = p.axes[k];
      I factor(F(axis.lower.get_d()));
      factor.join_assign(F(axis.upper.get_d()));
      factor.info().set_boundary_property(LOWER, OPEN, axis.lower_open);
      factor.info().set_boundary_property(UPPER, OPEN, axis.upper_open);
      v.set_interval(Variable(k), factor);
    }
  };
  seed(x, a);
  seed(y, b);
  const Norms expected = norms(a, b);
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (Rounding_Dir dir : directions) {
      Checked_Number<F, Extended_Number_Policy> result;
      if (!default_distance(metric, result, x, y, dir) ||
          !result_bound(result, expected, metric, dir)) {
        return false;
      }
      if (!explicit_distance<mpq_class>(metric, result, x, y, dir) ||
          !result_bound(result, expected, metric, dir)) {
        return false;
      }
      F t0 = 17, t1 = 19, t2 = 23;
      if (!workspace_distance(metric, result, x, y, dir, t0, t1, t2) ||
          !result_bound(result, expected, metric, dir)) {
        return false;
      }
    }
  }
  // Fractional rational inputs require inexact final conversion even with
  // exact workspaces.
  const Product ra{{bounded(q(1, 3), q(4, 3))}, false},
    rb{{bounded(q(-2, 7), q(9, 7))}, false};
  const Rational_Box rx = box(ra), ry = box(rb);
  const Norms rn = norms(ra, rb);
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (Rounding_Dir dir : directions) {
      Checked_Number<F, Extended_Number_Policy> result;
      if (!explicit_distance<mpq_class>(metric, result, rx, ry, dir) ||
          !result_bound(result, rn, metric, dir)) {
        return false;
      }
      if (!default_distance(metric, result, rx, ry, dir) ||
          !result_bound(result, rn, metric, dir)) {
        return false;
      }
    }
  }
  return same(observe(x), a) && same(observe(y), b) &&
         same(observe(rx), ra) && same(observe(ry), rb);
}
#endif
/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
floating_profiles_and_inexact_conversions() {
  Precision_Guard precision;
  set_irrational_precision(48);
  bool ok = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  if (std::fesetround(FE_UPWARD) != 0) {
    std::fesetenv(&saved);
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  ok = floating_profile<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = floating_profile<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = floating_profile<long double>() && ok;
#endif
  if (std::fegetround() != FE_UPWARD) {
    ok = false;
  }
  if (std::fesetenv(&saved) != 0) {
    ok = false;
  }
#endif
  return ok;
}

/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
template <typename Work>
bool
directed_box_components_type() {
  using W = Checked_Number<Work, Extended_Number_Policy>;
  for (int sign : {-1, 1}) {
    for (unsigned separation : {0U, 1U, 2U}) {
      const mpq_class a = q(sign, 3);
      const mpq_class b = separation == 0   ? a
                          : separation == 1 ? q(4 * sign, 11)
                                            : q(10 * sign, 3);
      const Product px{{bounded(a, a)}, false};
      const Product py{{bounded(b, b)}, false};
      const Rational_Box x = box(px), y = box(py);
      const Norms expected = norms(px, py);
      for (bool same_owner : {false, true}) {
        if (same_owner && separation != 0) {
          continue;
        }
        const Rational_Box& right = same_owner ? x : y;
        for (unsigned metric = 0; metric != 3; ++metric) {
          for (Rounding_Dir dir : directions) {
            for (unsigned form = 0; form != 4; ++form) {
              W result;
              bool defined;
              if (form == 0) {
                defined = default_distance(metric, result, x, right, dir);
              } else if (form == 1) {
                defined =
                  explicit_distance<Work>(metric, result, x, right, dir);
              } else if (form == 2) {
                Work u, v, w;
                Work* scratch[] = {&u, &v, &w};
                scratch[metric] = &result.raw_value();
                defined =
                  workspace_distance(metric, result, x, right, dir,
                                     *scratch[0], *scratch[1], *scratch[2]);
              } else {
                W u, v, w;
                W* scratch[] = {&u, &v, &w};
                scratch[metric] = &result;
                defined =
                  workspace_distance(metric, result, x, right, dir,
                                     *scratch[0], *scratch[1], *scratch[2]);
              }
              if (!defined || !result_bound(result, expected, metric, dir)) {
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
      if (!x.OK() || !y.OK() || !same(observe(x), px) ||
          !same(observe(y), py)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
downward_component_conversion_bounds() {
  Precision_Guard precision;
  set_irrational_precision(48);
  static_assert(Distance_Difference_Needs_Clamp<mpq_class, mpz_class>::value);
  static_assert(!Distance_Difference_Needs_Clamp<mpq_class, Q>::value);
  static_assert(
    !Distance_Difference_Needs_Clamp<mpz_class, mpz_class>::value);
  bool okay = directed_box_components_type<mpz_class>() &&
              directed_box_components_type<mpq_class>();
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
    okay = directed_box_components_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
    okay = directed_box_components_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    okay = directed_box_components_type<long double>() && okay;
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
} // namespace

BEGIN_MAIN
DO_TEST(rational_endpoint_norms);
DO_TEST(workspace_aliases_and_identical_sources);
DO_TEST(mismatch_preserves_outputs);
DO_TEST(exact_geometric_distinctions_and_precision);
DO_TEST(integral_profiles_and_results);
DO_TEST(floating_profiles_and_inexact_conversions);
DO_TEST(downward_component_conversion_bounds);
END_MAIN
