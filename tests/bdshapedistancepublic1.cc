/* Installed bounded-difference table distances.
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
site: http://bugseng.com/products/ppl/ . */

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_BD_DISTANCE_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <cfenv>
#include <exception>
#include <iostream>
#include <utility>

namespace PPL = Parma_Polyhedra_Library;
namespace {
using Q = PPL::Checked_Number<mpq_class, PPL::Extended_Number_Policy>;
using Shape = PPL::BD_Shape<mpq_class>;
struct Initialization {
  Initialization() {
#ifdef PPL_BD_DISTANCE_MANUAL_INITIALIZATION
    PPL::initialize();
#endif
  }
  ~Initialization() {
#ifdef PPL_BD_DISTANCE_MANUAL_INITIALIZATION
    PPL::finalize();
#endif
  }
};
struct Precision {
  unsigned saved = PPL::irrational_precision();
  Precision() {
    PPL::set_irrational_precision(32);
  }
  ~Precision() {
    PPL::set_irrational_precision(saved);
  }
};
const PPL::Rounding_Dir directions[] = {
    PPL::ROUND_DOWN, PPL::ROUND_UP,
    PPL::ROUND_DOWN | PPL::ROUND_STRICT_RELATION,
    PPL::ROUND_UP | PPL::ROUND_STRICT_RELATION};

template <class To, class T>
bool invoke(unsigned metric, unsigned form,
            PPL::Checked_Number<To, PPL::Extended_Number_Policy>& result,
            const PPL::BD_Shape<T>& x, const PPL::BD_Shape<T>& y,
            PPL::Rounding_Dir dir) {
  using Call = bool (*)(PPL::Checked_Number<To, PPL::Extended_Number_Policy>&,
                        const PPL::BD_Shape<T>&, const PPL::BD_Shape<T>&,
                        PPL::Rounding_Dir);
  if (form == 1) {
    Call call;
    if (metric == 0)
      call = &PPL::rectilinear_distance_assign<mpq_class, To, T>;
    else if (metric == 1)
      call = &PPL::euclidean_distance_assign<mpq_class, To, T>;
    else
      call = &PPL::l_infinity_distance_assign<mpq_class, To, T>;
    return call(result, x, y, dir);
  }
  if (form == 2) {
    mpq_class a = 17, b = 19, c = 23;
    if (metric == 0)
      return PPL::rectilinear_distance_assign(result, x, y, dir, a, b, c);
    if (metric == 1)
      return PPL::euclidean_distance_assign(result, x, y, dir, a, b, c);
    return PPL::l_infinity_distance_assign(result, x, y, dir, a, b, c);
  }
  if (metric == 0)
    return PPL::rectilinear_distance_assign(result, x, y, dir);
  if (metric == 1)
    return PPL::euclidean_distance_assign(result, x, y, dir);
  return PPL::l_infinity_distance_assign(result, x, y, dir);
}

template <class Work>
bool workspace(unsigned metric, Q& result, const Shape& x, const Shape& y,
               PPL::Rounding_Dir dir, Work& a, Work& b, Work& c) {
  if (metric == 0)
    return PPL::rectilinear_distance_assign(result, x, y, dir, a, b, c);
  if (metric == 1)
    return PPL::euclidean_distance_assign(result, x, y, dir, a, b, c);
  return PPL::l_infinity_distance_assign(result, x, y, dir, a, b, c);
}

template <class T> PPL::BD_Shape<T> interval(int lower, int upper) {
  const PPL::Variable a(0);
  PPL::BD_Shape<T> result(1);
  result.add_constraint(a >= lower);
  result.add_constraint(a <= upper);
  return result;
}
/*! @verifies PPL-SPEC-001142
 * @verifies PPL-SPEC-001143
 * @verifies PPL-SPEC-001144
 * @verifies PPL-SPEC-001145 */
bool literal_nine_forms() {
  Precision precision;
  const Shape x = interval<mpq_class>(10, 11), y = interval<mpq_class>(7, 15),
              saved_x(x), saved_y(y);
  for (unsigned metric = 0; metric != 3; ++metric)
    for (unsigned form = 0; form != 3; ++form)
      for (auto dir : directions) {
        Q result;
        const int expected = metric == 0 ? 7 : metric == 1 ? 5 : 4;
        if (!invoke(metric, form, result, x, y, dir) ||
            result.raw_value() != expected)
          return false;
      }
  return x == saved_x && y == saved_y && x.OK() && y.OK();
}
/*! @verifies PPL-SPEC-001142
 * @verifies PPL-SPEC-001143
 * @verifies PPL-SPEC-001144
 * @verifies PPL-SPEC-001145 */
bool full_relational_tuple() {
  Precision precision;
  const PPL::Variable a(0), b(1);
  Shape x(2), y(2);
  x.add_constraint(a == 0);
  x.add_constraint(b == 0);
  y.add_constraint(a == 1);
  y.add_constraint(b == 2);
  const Shape saved_x(x), saved_y(y);
  // Ordered unary differences are 1,1,2,2; relational ones are 1,1.
  for (unsigned metric = 0; metric != 3; ++metric)
    for (unsigned form = 0; form != 3; ++form)
      for (auto dir : directions) {
        Q result;
        if (!invoke(metric, form, result, x, y, dir))
          return false;
        const mpq_class q = result.raw_value();
        if (metric == 0 && q != 8)
          return false;
        if (metric == 2 && q != 2)
          return false;
        if (metric == 1 &&
            (q < 0 || (PPL::round_down(dir) ? q * q > 12 : q * q < 12)))
          return false;
      }
  return x == saved_x && y == saved_y && x.OK() && y.OK();
}
/*! @verifies PPL-SPEC-001145 */
bool boundary_and_mismatch_histories() {
  const Shape empty0(0, PPL::EMPTY), universe0(0), empty1(1, PPL::EMPTY),
      universe1(1), bounded = interval<mpq_class>(0, 1);
  Shape lazy(1);
  const PPL::Variable a(0);
  lazy.add_constraint(a >= 1);
  lazy.add_constraint(a <= 0);
  for (unsigned metric = 0; metric != 3; ++metric)
    for (unsigned form = 0; form != 3; ++form) {
      Q result;
      if (!invoke(metric, form, result, empty0, empty0, PPL::ROUND_UP) ||
          result.raw_value() != 0 ||
          !invoke(metric, form, result, universe0, universe0,
                  PPL::ROUND_DOWN) ||
          result.raw_value() != 0 ||
          !invoke(metric, form, result, empty0, universe0, PPL::ROUND_UP) ||
          !PPL::is_plus_infinity(result) ||
          !invoke(metric, form, result, empty1, lazy, PPL::ROUND_DOWN) ||
          result.raw_value() != 0 ||
          !invoke(metric, form, result, bounded, universe1, PPL::ROUND_UP) ||
          !PPL::is_plus_infinity(result))
        return false;
      result.raw_value() = 29;
      if (invoke(metric, form, result, bounded, empty0, PPL::ROUND_IGNORE) ||
          result.raw_value() != 29)
        return false;
      Q w0, w1, w2;
      w0.raw_value() = 31;
      w1.raw_value() = 37;
      w2.raw_value() = 41;
      if (workspace(metric, w1, bounded, empty0, PPL::ROUND_NOT_NEEDED, w0, w1,
                    w2) ||
          w0.raw_value() != 31 || w1.raw_value() != 37 || w2.raw_value() != 41)
        return false;
    }
  return lazy.is_empty() && lazy.OK() && bounded.OK() && universe1.OK();
}
/*! @verifies PPL-SPEC-001142
 * @verifies PPL-SPEC-001143
 * @verifies PPL-SPEC-001144
 * @verifies PPL-SPEC-001145 */
bool workspace_aliases() {
  const Shape x = interval<mpq_class>(10, 11), y = interval<mpq_class>(7, 15),
              saved_x(x), saved_y(y);
  for (unsigned metric = 0; metric != 3; ++metric) {
    const int expected = metric == 0 ? 7 : metric == 1 ? 5 : 4;
    for (unsigned alias = 0; alias != 3; ++alias) {
      Q result, a, b, c;
      mpq_class first = 17, second = 19;
      mpq_class* raw[] = {&first, &second, &result.raw_value()};
      std::swap(raw[alias], raw[2]);
      if (!workspace(metric, result, x, y, PPL::ROUND_UP, *raw[0], *raw[1],
                     *raw[2]) ||
          result.raw_value() != expected)
        return false;
      Q* checked[] = {&a, &b, &c};
      if (!workspace(metric, *checked[alias], x, y, PPL::ROUND_DOWN, a, b, c) ||
          checked[alias]->raw_value() != expected)
        return false;
    }
    Q zero;
    if (!invoke(metric, 0, zero, x, x, PPL::ROUND_UP) || zero.raw_value() != 0)
      return false;
  }
  return x == saved_x && y == saved_y && x.OK() && y.OK();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
struct Floating_Environment {
  std::fenv_t environment;
  PPL::fpu_rounding_control_word_type rounding;
  bool valid;
  Floating_Environment() : valid(std::feholdexcept(&environment) == 0) {
    if (valid)
      rounding =
          PPL::fpu_save_rounding_direction(PPL::round_fpu_dir(PPL::ROUND_UP));
  }
  ~Floating_Environment() {
    if (valid) {
      PPL::fpu_restore_rounding_direction(rounding);
      std::fesetenv(&environment);
    }
  }
};
template <class F> bool native_exact_type() {
  const auto x = interval<F>(10, 11), y = interval<F>(7, 15);
  const auto saved_x(x), saved_y(y);
  for (unsigned metric = 0; metric != 3; ++metric)
    for (unsigned form = 0; form != 3; ++form)
      for (auto dir : directions) {
        PPL::Checked_Number<F, PPL::Extended_Number_Policy> result;
        const F expected = metric == 0 ? F(7) : metric == 1 ? F(5) : F(4);
        if (!invoke(metric, form, result, x, y, dir) ||
            result.raw_value() != expected)
          return false;
      }
  return x == saved_x && y == saved_y && x.OK() && y.OK();
}
#endif
/*! @verifies PPL-SPEC-001142
 * @verifies PPL-SPEC-001143
 * @verifies PPL-SPEC-001144
 * @verifies PPL-SPEC-001145 */
bool native_exact_histories() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
  if (!environment.valid)
    return false;
#if PPL_SUPPORTED_FLOAT
  if (!native_exact_type<float>())
    return false;
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!native_exact_type<double>())
    return false;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!native_exact_type<long double>())
    return false;
#endif
  return PPL::fpu_get_rounding_direction() == PPL::round_fpu_dir(PPL::ROUND_UP);
#else
  return true;
#endif
}
} // namespace
int main() {
  Initialization initialization;
  bool result = false;
  try {
    result = literal_nine_forms() && full_relational_tuple() &&
             boundary_and_mismatch_histories() && workspace_aliases() &&
             native_exact_histories();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
  }
  if (!result)
    std::cerr << "Installed bounded-difference distances failed.\n";
  return result ? 0 : 1;
}
