/* Installed octagonal physical-tuple distances.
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
#define PPL_OCTAGONAL_DISTANCE_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <cfenv>
#include <cstdint>
#include <exception>
#include <iostream>
#include <utility>

namespace PPL = Parma_Polyhedra_Library;

namespace {

using Q = PPL::Checked_Number<mpq_class, PPL::Extended_Number_Policy>;
using Shape = PPL::Octagonal_Shape<mpq_class>;

struct Initialization {
  Initialization() {
#ifdef PPL_OCTAGONAL_DISTANCE_MANUAL_INITIALIZATION
    PPL::initialize();
#endif
  }

  ~Initialization() {
#ifdef PPL_OCTAGONAL_DISTANCE_MANUAL_INITIALIZATION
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
bool
invoke(unsigned metric, unsigned form,
       PPL::Checked_Number<To, PPL::Extended_Number_Policy>& result,
       const PPL::Octagonal_Shape<T>& x, const PPL::Octagonal_Shape<T>& y,
       PPL::Rounding_Dir dir) {
  using Call = bool (*)(PPL::Checked_Number<To, PPL::Extended_Number_Policy>&,
                        const PPL::Octagonal_Shape<T>&,
                        const PPL::Octagonal_Shape<T>&, PPL::Rounding_Dir);
  if (form == 1) {
    Call call;
    if (metric == 0) {
      call = &PPL::rectilinear_distance_assign<mpq_class, To, T>;
    } else if (metric == 1) {
      call = &PPL::euclidean_distance_assign<mpq_class, To, T>;
    } else {
      call = &PPL::l_infinity_distance_assign<mpq_class, To, T>;
    }
    return call(result, x, y, dir);
  }
  if (form == 2) {
    mpq_class a = 17, b = 19, c = 23;
    if (metric == 0) {
      return PPL::rectilinear_distance_assign(result, x, y, dir, a, b, c);
    }
    if (metric == 1) {
      return PPL::euclidean_distance_assign(result, x, y, dir, a, b, c);
    }
    return PPL::l_infinity_distance_assign(result, x, y, dir, a, b, c);
  }
  if (metric == 0) {
    return PPL::rectilinear_distance_assign(result, x, y, dir);
  }
  if (metric == 1) {
    return PPL::euclidean_distance_assign(result, x, y, dir);
  }
  return PPL::l_infinity_distance_assign(result, x, y, dir);
}

template <class Work>
bool
workspace(unsigned metric, Q& result, const Shape& x, const Shape& y,
          PPL::Rounding_Dir dir, Work& a, Work& b, Work& c) {
  if (metric == 0) {
    return PPL::rectilinear_distance_assign(result, x, y, dir, a, b, c);
  }
  if (metric == 1) {
    return PPL::euclidean_distance_assign(result, x, y, dir, a, b, c);
  }
  return PPL::l_infinity_distance_assign(result, x, y, dir, a, b, c);
}

template <class T>
PPL::Octagonal_Shape<T>
interval(int lower, int upper) {
  const PPL::Variable a(0);
  PPL::Octagonal_Shape<T> result(1);
  result.add_constraint(a >= lower);
  result.add_constraint(a <= upper);
  return result;
}

/*! @verifies PPL-SPEC-001231
 * @verifies PPL-SPEC-001232
 * @verifies PPL-SPEC-001233
 * @verifies PPL-SPEC-001230 */
bool
literal_nine_forms() {
  Precision precision;
  const Shape x = interval<mpq_class>(10, 11), y = interval<mpq_class>(7, 15),
              saved_x(x), saved_y(y);
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (unsigned form = 0; form != 3; ++form) {
      for (auto dir : directions) {
        Q result;
        const int expected = metric == 0 ? 14 : metric == 1 ? 10 : 8;
        if (!invoke(metric, form, result, x, y, dir) ||
            result.raw_value() != expected) {
          return false;
        }
      }
    }
  }
  return x == saved_x && y == saved_y && x.OK() && y.OK();
}

/*! @verifies PPL-SPEC-001231
 * @verifies PPL-SPEC-001232
 * @verifies PPL-SPEC-001233
 * @verifies PPL-SPEC-001230 */
bool
full_relational_tuple() {
  Precision precision;
  const PPL::Variable a(0), b(1);
  Shape x(2), y(2);
  x.add_constraint(a == 0);
  x.add_constraint(b == 0);
  y.add_constraint(a == 1);
  y.add_constraint(b == 2);
  const Shape saved_x(x), saved_y(y);
  // Doubled unary differences are2,2,4,4; the four physical binary
  // normals contribute3,1,1,3. Coherent duplicates are counted once.
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (unsigned form = 0; form != 3; ++form) {
      for (auto dir : directions) {
        Q result;
        if (!invoke(metric, form, result, x, y, dir)) {
          return false;
        }
        const mpq_class q = result.raw_value();
        if (metric == 0 && q != 20) {
          return false;
        }
        if (metric == 2 && q != 4) {
          return false;
        }
        if (metric == 1 &&
            (q < 0 || (PPL::round_down(dir) ? q * q > 60 : q * q < 60))) {
          return false;
        }
      }
    }
  }
  return x == saved_x && y == saved_y && x.OK() && y.OK();
}

/*! @verifies PPL-SPEC-001230 */
bool
boundary_and_mismatch_histories() {
  const Shape empty0(0, PPL::EMPTY), universe0(0), empty1(1, PPL::EMPTY),
    universe1(1), bounded = interval<mpq_class>(0, 1);
  Shape lazy(1);
  const PPL::Variable a(0);
  lazy.add_constraint(a >= 1);
  lazy.add_constraint(a <= 0);
  for (unsigned metric = 0; metric != 3; ++metric) {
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
          !PPL::is_plus_infinity(result)) {
        return false;
      }
      result.raw_value() = 29;
      if (invoke(metric, form, result, bounded, empty0, PPL::ROUND_IGNORE) ||
          result.raw_value() != 29) {
        return false;
      }
      Q w0, w1, w2;
      w0.raw_value() = 31;
      w1.raw_value() = 37;
      w2.raw_value() = 41;
      if (workspace(metric, w1, bounded, empty0, PPL::ROUND_NOT_NEEDED, w0,
                    w1, w2) ||
          w0.raw_value() != 31 || w1.raw_value() != 37 ||
          w2.raw_value() != 41) {
        return false;
      }
    }
  }
  return lazy.is_empty() && lazy.OK() && bounded.OK() && universe1.OK();
}

/*! @verifies PPL-SPEC-001231
 * @verifies PPL-SPEC-001232
 * @verifies PPL-SPEC-001233
 * @verifies PPL-SPEC-001230 */
bool
workspace_aliases() {
  const Shape x = interval<mpq_class>(10, 11), y = interval<mpq_class>(7, 15),
              saved_x(x), saved_y(y);
  for (unsigned metric = 0; metric != 3; ++metric) {
    const int expected = metric == 0 ? 14 : metric == 1 ? 10 : 8;
    for (unsigned alias = 0; alias != 3; ++alias) {
      Q result, a, b, c;
      mpq_class first = 17, second = 19;
      mpq_class* raw[] = {&first, &second, &result.raw_value()};
      std::swap(raw[alias], raw[2]);
      if (!workspace(metric, result, x, y, PPL::ROUND_UP, *raw[0], *raw[1],
                     *raw[2]) ||
          result.raw_value() != expected) {
        return false;
      }
      Q* checked[] = {&a, &b, &c};
      if (!workspace(metric, *checked[alias], x, y, PPL::ROUND_DOWN, a, b,
                     c) ||
          checked[alias]->raw_value() != expected) {
        return false;
      }
    }
    Q zero;
    if (!invoke(metric, 0, zero, x, x, PPL::ROUND_UP) ||
        zero.raw_value() != 0) {
      return false;
    }
  }
  return x == saved_x && y == saved_y && x.OK() && y.OK();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
struct Floating_Environment {
  std::fenv_t environment;
  PPL::fpu_rounding_control_word_type rounding;
  bool valid;

  Floating_Environment() : valid(std::feholdexcept(&environment) == 0) {
    if (valid) {
      rounding =
        PPL::fpu_save_rounding_direction(PPL::round_fpu_dir(PPL::ROUND_UP));
    }
  }

  ~Floating_Environment() {
    if (valid) {
      PPL::fpu_restore_rounding_direction(rounding);
      std::fesetenv(&environment);
    }
  }
};

template <class F>
bool
native_exact_type() {
  const auto x = interval<F>(10, 11), y = interval<F>(7, 15);
  const auto saved_x(x), saved_y(y);
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (unsigned form = 0; form != 3; ++form) {
      for (auto dir : directions) {
        PPL::Checked_Number<F, PPL::Extended_Number_Policy> result;
        const F expected = metric == 0 ? F(14) : metric == 1 ? F(10) : F(8);
        if (!invoke(metric, form, result, x, y, dir) ||
            result.raw_value() != expected) {
          return false;
        }
      }
    }
  }
  return x == saved_x && y == saved_y && x.OK() && y.OK();
}
#endif
/*! @verifies PPL-SPEC-001231
 * @verifies PPL-SPEC-001232
 * @verifies PPL-SPEC-001233
 * @verifies PPL-SPEC-001230 */
bool
native_exact_histories() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
  if (!environment.valid) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!native_exact_type<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!native_exact_type<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!native_exact_type<long double>()) {
    return false;
  }
#endif
  return PPL::fpu_get_rounding_direction() ==
         PPL::round_fpu_dir(PPL::ROUND_UP);
#else
  return true;
#endif
}

template <typename Work>
bool
directed_component_call(
  unsigned metric, unsigned form,
  PPL::Checked_Number<Work, PPL::Extended_Number_Policy>& result,
  const PPL::Octagonal_Shape<mpq_class>& x,
  const PPL::Octagonal_Shape<mpq_class>& y, PPL::Rounding_Dir dir) {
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
    if (metric == 0) {
      return PPL::rectilinear_distance_assign<Work, Work, mpq_class>(
        result, x, y, dir);
    }
    if (metric == 1) {
      return PPL::euclidean_distance_assign<Work, Work, mpq_class>(result, x,
                                                                   y, dir);
    }
    return PPL::l_infinity_distance_assign<Work, Work, mpq_class>(result, x,
                                                                  y, dir);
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
      PPL::Octagonal_Shape<mpq_class> x(1), y(1);
      x.add_constraint(3 * PPL::Variable(0) == sign);
      y.add_constraint((separation == 1 ? 11 : 3) * PPL::Variable(0) ==
                       (separation == 0   ? sign
                        : separation == 1 ? 4 * sign
                                          : 10 * sign));
      const PPL::Octagonal_Shape<mpq_class> saved_x(x), saved_y(y);
      mpq_class delta = a - b;
      if (delta < 0) {
        delta = -delta;
      }
      for (bool same_owner : {false, true}) {
        if (same_owner && separation != 0) {
          continue;
        }
        const PPL::Octagonal_Shape<mpq_class>& right = same_owner ? x : y;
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
                const mpq_class squared = 8 * delta * delta;
                if (PPL::round_up(dir) ? observed * observed < squared
                                       : observed * observed > squared) {
                  return false;
                }
              } else {
                const mpq_class exact = (metric == 0 ? 4 : 2) * delta;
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

/*! @verifies PPL-SPEC-001231
    @verifies PPL-SPEC-001232
    @verifies PPL-SPEC-001233
    @verifies PPL-SPEC-001230 */
bool
installed_downward_component_bounds() {
  struct Precision_State {
    unsigned saved = PPL::irrational_precision();

    ~Precision_State() {
      PPL::set_irrational_precision(saved);
    }
  } precision;

  PPL::set_irrational_precision(48);
  bool okay = public_directed_components_type<std::int8_t>() &&
              public_directed_components_type<mpz_class>() &&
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
  Initialization initialization;
  bool result = false;
  try {
    result = literal_nine_forms() && full_relational_tuple() &&
             boundary_and_mismatch_histories() && workspace_aliases() &&
             native_exact_histories() &&
             installed_downward_component_bounds();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
  }
  if (!result) {
    std::cerr << "Installed octagonal distances failed.\n";
  }
  return result ? 0 : 1;
}
