/* Installed public Box endpoint-tuple distances.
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

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_DISTANCE_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <cfenv>
namespace PPL = Parma_Polyhedra_Library;

namespace {

using Q = PPL::Checked_Number<mpq_class, PPL::Extended_Number_Policy>;

PPL::Rational_Interval
interval(mpq_class a, mpq_class b, bool open = false) {
  PPL::Rational_Interval r(a);
  r.join_assign(b);
  r.info().set_boundary_property(PPL::LOWER, PPL::OPEN, open);
  r.info().set_boundary_property(PPL::UPPER, PPL::OPEN, open);
  return r;
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
endpoint_history() {
  const unsigned saved = PPL::irrational_precision();
  PPL::set_irrational_precision(32);
  const PPL::Variable a(0);
  PPL::Rational_Box x(1), y(1);
  x.set_interval(a, interval(0, 1));
  y.set_interval(a, interval(1, 2));
  Q sum, root, maximum;
  bool ok = PPL::rectilinear_distance_assign(sum, x, y, PPL::ROUND_UP) &&
            sum.raw_value() == 2 &&
            PPL::euclidean_distance_assign(root, x, y, PPL::ROUND_UP) &&
            root.raw_value() > 0 &&
            root.raw_value() * root.raw_value() >= 2 &&
            PPL::l_infinity_distance_assign(maximum, x, y, PPL::ROUND_DOWN) &&
            maximum.raw_value() == 1;
  mpq_class t0 = 17, t1 = 19;
  ok = PPL::rectilinear_distance_assign(sum, x, y, PPL::ROUND_UP, t0,
                                        sum.raw_value(), t1) &&
       sum.raw_value() == 2 && ok;
  Q zero;
  y.set_interval(a, interval(0, 1, true));
  ok = PPL::euclidean_distance_assign(zero, x, y, PPL::ROUND_DOWN) &&
       zero.raw_value() == 0 && ok;
  const PPL::Rational_Box mismatch(2, PPL::EMPTY);
  maximum.raw_value() = 23;
  const mpq_class saved0 = t0, saved1 = t1;
  ok =
    !PPL::l_infinity_distance_assign(maximum, x, mismatch, PPL::ROUND_IGNORE,
                                     t0, maximum.raw_value(), t1) &&
    maximum.raw_value() == 23 && t0 == saved0 && t1 == saved1 && ok;
  // Separate ownership records need no distance work when both are empty.
  const PPL::Rational_Box empty(1, PPL::EMPTY);
  ok = PPL::rectilinear_distance_assign(sum, empty, empty,
                                        PPL::ROUND_NOT_NEEDED) &&
       sum.raw_value() == 0 && ok;
  ok = PPL::l_infinity_distance_assign(maximum, x, empty, PPL::ROUND_UP) &&
       PPL::is_plus_infinity(maximum) && ok;
  PPL::set_irrational_precision(saved);
  return ok && x.OK() && y.OK() && x.get_interval(a).lower() == 0 &&
         x.get_interval(a).upper() == 1;
}

template <typename Work>
bool
directed_component_call(
  unsigned metric, unsigned form,
  PPL::Checked_Number<Work, PPL::Extended_Number_Policy>& result,
  const PPL::Rational_Box& x, const PPL::Rational_Box& y,
  PPL::Rounding_Dir dir) {
  if (form == 0) {
    if (metric == 0) {
      return PPL::rectilinear_distance_assign(result, x, y, dir);
    }
    if (metric == 1) {
      return PPL::euclidean_distance_assign(result, x, y, dir);
    }
    return PPL::l_infinity_distance_assign(result, x, y, dir);
  }
  if (form == 1) {
    using W = PPL::Checked_Number<Work, PPL::Extended_Number_Policy>;
    using Call = bool (*)(W&, const PPL::Rational_Box&,
                          const PPL::Rational_Box&, PPL::Rounding_Dir);
    Call call;
    if (metric == 0) {
      call =
        &PPL::rectilinear_distance_assign<Work, Work, PPL::Rational_Interval>;
    } else if (metric == 1) {
      call =
        &PPL::euclidean_distance_assign<Work, Work, PPL::Rational_Interval>;
    } else {
      call =
        &PPL::l_infinity_distance_assign<Work, Work, PPL::Rational_Interval>;
    }
    return call(result, x, y, dir);
  }
  if (form == 2) {
    Work a, b, c;
    Work* scratch[] = {&a, &b, &c};
    scratch[metric] = &result.raw_value();
    if (metric == 0) {
      return PPL::rectilinear_distance_assign(result, x, y, dir, *scratch[0],
                                              *scratch[1], *scratch[2]);
    }
    if (metric == 1) {
      return PPL::euclidean_distance_assign(result, x, y, dir, *scratch[0],
                                            *scratch[1], *scratch[2]);
    }
    return PPL::l_infinity_distance_assign(result, x, y, dir, *scratch[0],
                                           *scratch[1], *scratch[2]);
  }
  using W = PPL::Checked_Number<Work, PPL::Extended_Number_Policy>;
  W a, b, c;
  W* scratch[] = {&a, &b, &c};
  scratch[metric] = &result;
  if (metric == 0) {
    return PPL::rectilinear_distance_assign(result, x, y, dir, *scratch[0],
                                            *scratch[1], *scratch[2]);
  }
  if (metric == 1) {
    return PPL::euclidean_distance_assign(result, x, y, dir, *scratch[0],
                                          *scratch[1], *scratch[2]);
  }
  return PPL::l_infinity_distance_assign(result, x, y, dir, *scratch[0],
                                         *scratch[1], *scratch[2]);
}

template <typename Work>
bool
public_directed_components_type() {
  const PPL::Rounding_Dir requests[] = {
    PPL::ROUND_DOWN, PPL::ROUND_UP,
    PPL::ROUND_DOWN | PPL::ROUND_STRICT_RELATION,
    PPL::ROUND_UP | PPL::ROUND_STRICT_RELATION};
  for (int sign : {-1, 1}) {
    for (unsigned separation : {0U, 1U, 2U}) {
      const mpq_class a(sign, 3);
      const mpq_class b = separation == 0   ? a
                          : separation == 1 ? mpq_class(4 * sign, 11)
                                            : mpq_class(10 * sign, 3);
      PPL::Rational_Box x(1), y(1);
      x.set_interval(PPL::Variable(0), PPL::Rational_Interval(a));
      y.set_interval(PPL::Variable(0), PPL::Rational_Interval(b));
      const PPL::Rational_Box saved_x(x), saved_y(y);
      mpq_class delta = a - b;
      if (delta < 0) {
        delta = -delta;
      }
      for (bool same_owner : {false, true}) {
        if (same_owner && separation != 0) {
          continue;
        }
        const PPL::Rational_Box& right = same_owner ? x : y;
        for (unsigned metric = 0; metric != 3; ++metric) {
          for (auto dir : requests) {
            for (unsigned form = 0; form != 4; ++form) {
              PPL::Checked_Number<Work, PPL::Extended_Number_Policy> result;
              if (!directed_component_call(metric, form, result, x, right,
                                           dir) ||
                  PPL::is_not_a_number(result) ||
                  PPL::is_plus_infinity(result) ||
                  PPL::is_minus_infinity(result)) {
                return false;
              }
              mpq_class observed;
              PPL::assign_r(observed, result, PPL::ROUND_NOT_NEEDED);
              if (observed < 0) {
                return false;
              }
              if (metric == 1) {
                const mpq_class squared = 2 * delta * delta;
                if (PPL::round_up(dir) ? observed * observed < squared
                                       : observed * observed > squared) {
                  return false;
                }
              } else {
                const mpq_class exact = (metric == 0 ? 2 : 1) * delta;
                if (PPL::round_up(dir) ? observed < exact
                                       : observed > exact) {
                  return false;
                }
              }
            }
          }
        }
      }
      if (!x.OK() || !y.OK() || x != saved_x || y != saved_y) {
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
installed_downward_component_bounds() {
  struct Precision_State {
    unsigned saved = PPL::irrational_precision();

    ~Precision_State() {
      PPL::set_irrational_precision(saved);
    }
  } precision;

  PPL::set_irrational_precision(48);
  bool okay = public_directed_components_type<mpz_class>() &&
              public_directed_components_type<mpq_class>();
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
    okay = public_directed_components_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
    okay = public_directed_components_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    okay = public_directed_components_type<long double>() && okay;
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

int
main() {
#ifdef PPL_DISTANCE_MANUAL_INITIALIZATION
  PPL::Init initialization;
#endif
  return endpoint_history() && installed_downward_component_bounds() ? 0 : 1;
}
