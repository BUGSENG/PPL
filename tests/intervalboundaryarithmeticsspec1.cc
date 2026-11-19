/* Internal interval boundary arithmetic and zero-limit candidates.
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

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl-config.h"
#include "Rational_Interval.hh"
#include "Integer_Interval.hh"
#include "Checked_Number_inlines.hh"
#include "checked_numeric_limits.hh"
#include "Interval_inlines.hh"
#include "intervalboundaryupdateoracle.hh"
#include <cfenv>
#include <iostream>
using namespace Parma_Polyhedra_Library;
namespace NB = Parma_Polyhedra_Library::Boundary_NS;

namespace {

using namespace Interval_Boundary_Update_Oracle;
/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
using M = Info<true, true, false>;
/*!
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
using ME = Info<true, true, true>;
/*!
  @verifies PPL-SPEC-001089
*/
using Q = Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
*/
using Small = Checked_Number<signed char, Check_Overflow_Policy<signed char>>;

/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
enum Operation {
  Add,
  Subtract,
  Multiply,
  Multiply_Zero,
  Divide,
  Divide_Zero
};

/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
inline bool
excluded(const Cut& cut) {
  return cut.rank != 0;
}

/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
inline Cut
finite_candidate(const Cut& a, const Cut& b, Operation op,
                 NB::Boundary_Type side) {
  Cut result;
  bool open = false;
  if (op == Add) {
    result.value = a.value + b.value;
    open = excluded(a) || excluded(b);
  } else if (op == Subtract) {
    result.value = a.value - b.value;
    open = excluded(a) || excluded(b);
  } else if (op == Multiply || op == Multiply_Zero) {
    result.value = a.value * b.value;
    if (a.value != 0 && b.value != 0) {
      open = excluded(a) || excluded(b);
    } else {
      const bool attained_zero =
        (a.value == 0 && !excluded(a)) || (b.value == 0 && !excluded(b));
      open = !attained_zero;
    }
  } else if (a.value == 0) {
    open = excluded(a);
  } else if (b.value == 0) {
    result.infinity = side == NB::LOWER ? -1 : 1;
    open = true;
  } else {
    result.value = a.value / b.value;
    open = excluded(a) || excluded(b);
  }
  result.rank = open ? open_rank(side) : 0;
  return result;
}

/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
template <typename T, typename I>
Result
evaluate(Operation op, NB::Boundary_Type side, T& output, I& info,
         const Boundary<T, I>& a, const Boundary<T, I>& b) {
  const int as = value_sign(a.cut), bs = value_sign(b.cut);
  switch (op) {
  case Add:
    return NB::add_assign(side, output, info, a.side, a.value, a.info, b.side,
                          b.value, b.info);
  case Subtract:
    return NB::sub_assign(side, output, info, a.side, a.value, a.info, b.side,
                          b.value, b.info);
  case Multiply:
    return NB::mul_assign(side, output, info, a.side, a.value, a.info, b.side,
                          b.value, b.info);
  case Multiply_Zero:
    return NB::mul_assign_z(side, output, info, a.side, a.value, a.info, as,
                            b.side, b.value, b.info, bs);
  case Divide:
    return NB::div_assign(side, output, info, a.side, a.value, a.info, b.side,
                          b.value, b.info);
  case Divide_Zero:
    return NB::div_assign_z(side, output, info, a.side, a.value, a.info, as,
                            b.side, b.value, b.info, bs);
  }
  return V_NAN;
}

/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
template <typename T, typename I>
bool
exact_candidate(const Cut& cut, NB::Boundary_Type side) {
  if (!exact_cut<T, I>(cut, side)) {
    return false;
  }
  using S = typename Storage<T>::Type;
  if constexpr (std::is_floating_point<S>::value) {
    if (cut.infinity || cut.value == 0) {
      return true;
    }
    mpz_class numerator = cut.value.get_num();
    if (numerator < 0) {
      numerator = -numerator;
    }
    const unsigned long bits = mpz_sizeinbase(numerator.get_mpz_t(), 2) -
                               mpz_scan1(numerator.get_mpz_t(), 0);
    const mpq_class magnitude = cut.value < 0 ? -cut.value : cut.value;
    return bits <= std::numeric_limits<S>::digits &&
           magnitude <= finite_value(std::numeric_limits<S>::max()) &&
           magnitude >= finite_value(std::numeric_limits<S>::denorm_min());
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
template <typename T, typename I>
bool
finite_profile() {
  const auto values = finite_cases<T, I>();
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (Operation op :
         {Add, Subtract, Multiply, Multiply_Zero, Divide, Divide_Zero}) {
      for (const auto& a0 : values) {
        for (const auto& b0 : values) {
          const auto second_side = op == Subtract ? opposite(side) : side;
          if (a0.side != side || b0.side != second_side) {
            continue;
          }
          if ((op == Multiply || op == Divide) &&
              (a0.cut.value == 0 || b0.cut.value == 0)) {
            continue;
          }
          const Cut expected = finite_candidate(a0.cut, b0.cut, op, side);
          for (int alias : {0, 1, 2}) {
            auto a = a0, b = b0;
            T separate;
            I info;
            initialize_target(separate, info, side);
            const I entry = info;
            const std::string av = scalar_record(a.value),
                              bv = scalar_record(b.value), ai = flags(a.info),
                              bi = flags(b.info);
            T& output = alias == 1   ? a.value
                        : alias == 2 ? b.value
                                     : separate;
            const Result r = evaluate(op, side, output, info, a, b);
            const Cut actual = observe(side, output, info);
            if (r == V_NAN || !finite_result_holds(r, actual, expected) ||
                !encloses(actual, expected, side) ||
                (exact_candidate<T, I>(expected, side) &&
                 compare(actual, expected) != 0) ||
                !unrelated(info, entry, side) || flags(a.info) != ai ||
                flags(b.info) != bi ||
                (alias != 1 && scalar_record(a.value) != av) ||
                (alias != 2 && scalar_record(b.value) != bv)) {
              return false;
            }
          }
        }
      }
    }
  }
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool open : {false, true}) {
      for (bool retained : {false, true}) {
        T value;
        I info;
        initialize_target(value, info, side);
        info.set_boundary_property(side, NB::OPEN, retained);
        I expected = info;
        expected.set_boundary_property(side, NB::OPEN, retained || open);
        if (NB::set_zero(side, value, info, open) != V_EQ ||
            finite_value(value) != 0 || flags(info) != flags(expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001086
    @verifies PPL-SPEC-001087
    @verifies PPL-SPEC-001088 */
bool
finite_exact_and_rounded_candidates() {
  return finite_profile<mpq_class, M>() && finite_profile<mpz_class, M>() &&
         finite_profile<int, M>() && finite_profile<Small, M>() &&
         finite_profile<Q, M>();
}

/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
*/
template <typename T, typename I>
bool
infinity_profile() {
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (Operation op : {Add, Subtract}) {
      for (int infinite_mask : {1, 2, 3}) {
        for (bool open1 : {false, true}) {
          for (bool open2 : {false, true}) {
            if (!I::may_contain_infinity && ((infinite_mask & 1 && !open1) ||
                                             (infinite_mask & 2 && !open2))) {
              continue;
            }
            const auto side2 = op == Subtract ? opposite(side) : side;
            const Cut ac{infinite_mask & 1 ? (side == NB::LOWER ? -1 : 1) : 0,
                         2, open1 ? open_rank(side) : 0};
            const Cut bc{infinite_mask & 2 ? (side2 == NB::LOWER ? -1 : 1)
                                           : 0,
                         3, open2 ? open_rank(side2) : 0};
            const auto a = make<T, I>(ac, side), b = make<T, I>(bc, side2);
            const bool attained =
              (ac.infinity && !open1) || (bc.infinity && !open2);
            const Cut expected{side == NB::LOWER ? -1 : 1, 0,
                               attained ? 0 : open_rank(side)};
            T output;
            I info;
            initialize_target(output, info, side);
            const I entry = info;
            const std::string av = scalar_record(a.value),
                              bv = scalar_record(b.value), ai = flags(a.info),
                              bi = flags(b.info);
            const Result r = evaluate(op, side, output, info, a, b);
            const Result wanted = I::store_special ? V_EQ
                                  : expected.infinity < 0
                                    ? V_EQ_MINUS_INFINITY
                                    : V_EQ_PLUS_INFINITY;
            if (r != wanted ||
                compare(observe(side, output, info), expected) != 0 ||
                !unrelated(info, entry, side) ||
                scalar_record(a.value) != av ||
                scalar_record(b.value) != bv || flags(a.info) != ai ||
                flags(b.info) != bi) {
              return false;
            }
          }
        }
      }
    }
  }
  for (int sign1 : {-1, 1}) {
    for (int sign2 : {-1, 1}) {
      for (bool open1 : {false, true}) {
        for (bool open2 : {false, true}) {
          for (bool first_infinite : {false, true}) {
            const int inf_sign = first_infinite ? sign1 : sign2;
            const bool inf_open = first_infinite ? open1 : open2;
            if (!I::may_contain_infinity && !inf_open) {
              continue;
            }
            const auto inf_side = inf_sign < 0 ? NB::LOWER : NB::UPPER;
            const auto side = sign1 * sign2 < 0 ? NB::LOWER : NB::UPPER;
            const Cut ac{first_infinite ? sign1 : 0, sign1 * 2,
                         open1 ? open_rank(first_infinite ? inf_side : side)
                               : 0};
            const Cut bc{first_infinite ? 0 : sign2, sign2 * 3,
                         open2 ? open_rank(first_infinite ? side : inf_side)
                               : 0};
            const auto a = make<T, I>(ac, first_infinite ? inf_side : side),
                       b = make<T, I>(bc, first_infinite ? side : inf_side);
            T output;
            I info;
            initialize_target(output, info, side);
            const I entry = info;
            const Result product =
              evaluate(Multiply, side, output, info, a, b);
            const Cut expected{sign1 * sign2, 0,
                               inf_open ? open_rank(side) : 0};
            const Result infinite_status = I::store_special ? V_EQ
                                           : expected.infinity < 0
                                             ? V_EQ_MINUS_INFINITY
                                             : V_EQ_PLUS_INFINITY;
            if (product != infinite_status ||
                compare(observe(side, output, info), expected) != 0 ||
                !unrelated(info, entry, side)) {
              return false;
            }
            initialize_target(output, info, side);
            const Result quotient =
              evaluate(Divide, side, output, info, a, b);
            const Cut q = first_infinite
                            ? expected
                            : Cut{0, 0, inf_open ? open_rank(side) : 0};
            if (quotient != (first_infinite ? infinite_status : V_EQ) ||
                compare(observe(side, output, info), q) != 0 ||
                !unrelated(info, entry, side)) {
              return false;
            }
          }
        }
      }
    }
  }
  for (int sign1 : {-1, 1}) {
    for (int sign2 : {-1, 1}) {
      for (bool open1 : {false, true}) {
        for (bool open2 : {false, true}) {
          if (!I::may_contain_infinity && (!open1 || !open2)) {
            continue;
          }
          const auto side1 = sign1 < 0 ? NB::LOWER : NB::UPPER,
                     side2 = sign2 < 0 ? NB::LOWER : NB::UPPER;
          const auto side = sign1 * sign2 < 0 ? NB::LOWER : NB::UPPER;
          const auto a =
            make<T, I>(Cut{sign1, 0, open1 ? open_rank(side1) : 0}, side1);
          const auto b =
            make<T, I>(Cut{sign2, 0, open2 ? open_rank(side2) : 0}, side2);
          T output;
          I info;
          initialize_target(output, info, side);
          const I entry = info;
          const Cut expected{sign1 * sign2, 0,
                             open1 && open2 ? open_rank(side) : 0};
          const Result r = evaluate(Multiply, side, output, info, a, b);
          const Result wanted = I::store_special        ? V_EQ
                                : expected.infinity < 0 ? V_EQ_MINUS_INFINITY
                                                        : V_EQ_PLUS_INFINITY;
          if (r != wanted ||
              compare(observe(side, output, info), expected) != 0 ||
              !unrelated(info, entry, side)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001086
    @verifies PPL-SPEC-001087
    @verifies PPL-SPEC-001088 */
bool
natural_infinities_and_carrier_membership() {
  return infinity_profile<mpq_class, M>() &&
         infinity_profile<mpq_class, ME>() &&
         infinity_profile<Q, Info<false, true, false>>() &&
         infinity_profile<Q, Info<false, true, true>>();
}

/*! @verifies PPL-SPEC-001087
    @verifies PPL-SPEC-001088 */
bool
zero_with_unbounded_partners() {
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool zero_open : {false, true}) {
      for (bool zero_first : {false, true}) {
        const auto zero = make<mpq_class, M>(
          Cut{0, 0, zero_open ? open_rank(side) : 0}, side);
        const auto infinite = make<mpq_class, M>(
          Cut{side == NB::LOWER ? -1 : 1, 0, open_rank(side)}, side);
        const auto& a = zero_first ? zero : infinite;
        const auto& b = zero_first ? infinite : zero;
        mpq_class output;
        M info;
        initialize_target(output, info, side);
        const M entry = info;
        if (evaluate(Multiply_Zero, side, output, info, a, b) != V_EQ ||
            compare(observe(side, output, info),
                    Cut{0, 0, zero_open ? open_rank(side) : 0}) != 0 ||
            !unrelated(info, entry, side)) {
          return false;
        }
        if (zero_first) {
          initialize_target(output, info, side);
          if (evaluate(Divide_Zero, side, output, info, a, b) != V_EQ ||
              compare(observe(side, output, info),
                      Cut{0, 0, zero_open ? open_rank(side) : 0}) != 0 ||
              !unrelated(info, entry, side)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001087
    @verifies PPL-SPEC-001088 */
bool
included_infinity_and_zero_attainment() {
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool zero_open : {false, true}) {
      for (bool infinity_open : {false, true}) {
        const auto zero = make<mpq_class, ME>(
          Cut{0, 0, zero_open ? open_rank(side) : 0}, side);
        const auto infinite =
          make<mpq_class, ME>(Cut{side == NB::LOWER ? -1 : 1, 0,
                                  infinity_open ? open_rank(side) : 0},
                              side);
        mpq_class output;
        ME info;
        initialize_target(output, info, side);
        const ME entry = info;
        if (evaluate(Divide_Zero, side, output, info, zero, infinite) !=
              V_EQ ||
            compare(
              observe(side, output, info),
              Cut{0, 0, zero_open && infinity_open ? open_rank(side) : 0}) !=
              0 ||
            !unrelated(info, entry, side)) {
          return false;
        }
        initialize_target(output, info, side);
        if (evaluate(Multiply_Zero, side, output, info, zero, infinite) !=
              V_EQ ||
            compare(observe(side, output, info),
                    Cut{0, 0, zero_open ? open_rank(side) : 0}) != 0 ||
            !unrelated(info, entry, side)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001086
    @verifies PPL-SPEC-001087
    @verifies PPL-SPEC-001088 */
bool
checked_range_crossings() {
  struct Case {
    Operation operation;
    int first, second, exact;
  };

  const Case cases[] = {{Add, 120, 20, 140},        {Add, -120, -20, -140},
                        {Subtract, -120, 20, -140}, {Subtract, 120, -20, 140},
                        {Multiply, 70, 2, 140},     {Multiply, -70, 2, -140},
                        {Divide, -128, -1, 128}};
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (const auto& test : cases) {
      for (int alias : {0, 1, 2}) {
        auto a = make<Small, M>(Cut{0, test.first, 0}, side);
        auto b =
          make<Small, M>(Cut{0, test.second, 0},
                         test.operation == Subtract ? opposite(side) : side);
        const std::string av = scalar_record(a.value),
                          bv = scalar_record(b.value), ai = flags(a.info),
                          bi = flags(b.info);
        Small separate;
        M info;
        initialize_target(separate, info, side);
        const M entry = info;
        Small& output = alias == 1   ? a.value
                        : alias == 2 ? b.value
                                     : separate;
        const Result r = evaluate(test.operation, side, output, info, a, b);
        const Cut actual = observe(side, output, info),
                  expected{0, test.exact, 0};
        if (r == V_NAN || !encloses(actual, expected, side) ||
            !finite_result_holds(r, actual, expected) ||
            !unrelated(info, entry, side) || flags(a.info) != ai ||
            flags(b.info) != bi ||
            (alias != 1 && scalar_record(a.value) != av) ||
            (alias != 2 && scalar_record(b.value) != bv)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
inline mpq_class
residue(const mpq_class& value, unsigned exponent, bool centered) {
  const mpz_class modulus = mpz_class(1) << exponent;
  const mpq_class quotient = value / modulus;
  mpz_class floor;
  mpz_fdiv_q(floor.get_mpz_t(), quotient.get_num_mpz_t(),
             quotient.get_den_mpz_t());
  mpq_class result = value - floor * modulus;
  if (centered && result * 2 >= modulus) {
    result -= modulus;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
template <typename T, typename I>
bool
residue_profile() {
  const auto values = finite_cases<T, I>();
  for (const auto& entry : values) {
    for (unsigned exponent : {0U, 1U, 2U, 3U}) {
      for (bool centered : {false, true}) {
        for (bool alias : {false, true}) {
          auto source = entry;
          T separate;
          I info;
          initialize_target(separate, info, source.side);
          const I before = info;
          T& output = alias ? source.value : separate;
          const std::string sv = scalar_record(source.value),
                            si = flags(source.info);
          Cut expected{0, residue(entry.cut.value, exponent, centered),
                       entry.cut.rank};
          const Result r =
            centered
              ? NB::smod_2exp_assign(source.side, output, info, source.side,
                                     source.value, source.info, exponent)
              : NB::umod_2exp_assign(source.side, output, info, source.side,
                                     source.value, source.info, exponent);
          const Cut actual = observe(source.side, output, info);
          if (r == V_NAN || !finite_result_holds(r, actual, expected) ||
              !encloses(actual, expected, source.side) ||
              (exact_candidate<T, I>(expected, source.side) &&
               compare(actual, expected) != 0) ||
              !unrelated(info, before, source.side) ||
              flags(source.info) != si ||
              (!alias && scalar_record(source.value) != sv)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001089 */
bool
finite_modular_candidates() {
  return residue_profile<mpq_class, M>() && residue_profile<mpz_class, M>() &&
         residue_profile<int, M>() && residue_profile<Small, M>() &&
         residue_profile<Q, M>();
}

/*! @verifies PPL-SPEC-001089 */
bool
unbounded_modular_fallback() {
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool open : {false, true}) {
      for (bool centered : {false, true}) {
        const auto source = make<mpq_class, ME>(
          Cut{side == NB::LOWER ? -1 : 1, 0, open ? open_rank(side) : 0},
          side);
        mpq_class output;
        ME info;
        initialize_target(output, info, side);
        const ME entry = info;
        const Result r =
          centered ? NB::smod_2exp_assign(side, output, info, side,
                                          source.value, source.info, 3)
                   : NB::umod_2exp_assign(side, output, info, side,
                                          source.value, source.info, 3);
        if (r != V_EQ ||
            compare(observe(side, output, info), source.cut) != 0 ||
            !unrelated(info, entry, side)) {
          return false;
        }
      }
    }
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
template <typename F>
bool
inexact_floating_candidates() {
  using I = Info<false, true, false>;
  const mpq_class epsilon = finite_value(std::numeric_limits<F>::epsilon());
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (Operation op : {Add, Subtract, Multiply, Divide}) {
      for (int alias : {0, 1, 2}) {
        const mpq_class first =
          op == Multiply ? mpq_class(1) + epsilon : mpq_class(1);
        const mpq_class second = op == Multiply ? mpq_class(1) + epsilon
                                 : op == Divide ? mpq_class(3)
                                                : mpq_class(epsilon / 4);
        auto a = make<F, I>(Cut{0, first, 0}, side),
             b = make<F, I>(Cut{0, second, 0},
                            op == Subtract ? opposite(side) : side);
        const Cut expected = finite_candidate(a.cut, b.cut, op, side);
        F separate;
        I info;
        initialize_target(separate, info, side);
        const I entry = info;
        F& output = alias == 1 ? a.value : alias == 2 ? b.value : separate;
        const Result r = evaluate(op, side, output, info, a, b);
        const Cut actual = observe(side, output, info);
        if (r == V_NAN || !finite_result_holds(r, actual, expected) ||
            !encloses(actual, expected, side) ||
            !unrelated(info, entry, side)) {
          return false;
        }
      }
    }
  }
  // 8-epsilon/4 lies strictly between 8 and its immediate predecessor,
  // even for formats whose precision exceeds the admitted modulus exponent.
  for (auto side : {NB::LOWER, NB::UPPER}) {
    const auto source = make<F, I>(Cut{0, mpq_class(-epsilon / 4), 0}, side);
    F output;
    I info;
    initialize_target(output, info, side);
    const unsigned exponent = 3;
    const Cut expected{0, residue(source.cut.value, exponent, false), 0};
    const Result r = NB::umod_2exp_assign(
      side, output, info, side, source.value, source.info, exponent);
    const Cut actual = observe(side, output, info);
    if (r == V_NAN || !finite_result_holds(r, actual, expected) ||
        !encloses(actual, expected, side)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
template <typename F>
bool
floating_profile() {
  using I = Info<false, true, false>;
  return finite_profile<F, I>() && residue_profile<F, I>() &&
         inexact_floating_candidates<F>();
}
#endif
/*! @verifies PPL-SPEC-001086
    @verifies PPL-SPEC-001087
    @verifies PPL-SPEC-001088
    @verifies PPL-SPEC-001089 */
bool
floating_directions_and_environment() {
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
  \brief Endpoint policy used by independent boundary arithmetic controls.
  \tparam Open Whether the interval policy can represent excluded endpoints.
  \tparam Strict Whether endpoint strictness is stored by the selected
    policy.
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
template <bool Open, bool Strict>
struct Arithmetic_Test_Policy : Policy<false, Open, false> {
  static constexpr bool check_inexact = Strict;
};

/*!
  \brief Endpoint policy used by independent boundary arithmetic controls.
  \tparam Open Whether the interval policy can represent excluded endpoints.
  \tparam Strict Whether endpoint strictness is stored by the selected
    policy.
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
template <bool Open, bool Strict>
using Arithmetic_Test_Info =
  Interval_Info_Bitset<unsigned, Arithmetic_Test_Policy<Open, Strict>>;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
template <typename F>
bool
strict_arithmetic_type() {
  using I = Arithmetic_Test_Info<false, true>;
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (Operation op : {Add, Subtract, Multiply, Divide}) {
      const auto a = make<F, I>(Cut{0, 1, 0}, side);
      const auto b =
        make<F, I>(Cut{0, 2, 0}, op == Subtract ? opposite(side) : side);
      F output;
      I info;
      initialize_target(output, info, side);
      const auto before = flags(info);
      const Result r = evaluate(op, side, output, info, a, b);
      const Cut expected = finite_candidate(a.cut, b.cut, op, side);
      if (r != V_EQ || compare(observe(side, output, info), expected) != 0 ||
          flags(info) != before) {
        return false;
      }
    }
    for (bool centered : {false, true}) {
      const F source = centered ? F(3) : F(-0.5);
      const F expected = centered ? F(-1) : F(3.5);
      I from;
      from.clear();
      const auto source_flags = flags(from);
      F output;
      I info;
      initialize_target(output, info, side);
      const I entry = info;
      const Result r =
        centered
          ? NB::smod_2exp_assign(side, output, info, side, source, from, 2)
          : NB::umod_2exp_assign(side, output, info, side, source, from, 2);
      if (r != V_EQ || output != expected ||
          source != (centered ? F(3) : F(-0.5)) ||
          flags(from) != source_flags || !unrelated(info, entry, side)) {
        return false;
      }
    }
    F output;
    I info;
    initialize_target(output, info, side);
    const I entry = info;
    if (NB::set_zero(side, output, info, true) != V_EQ || output != 0 ||
        !unrelated(info, entry, side)) {
      return false;
    }
  }
  return true;
}
#endif
/*! @verifies PPL-SPEC-001086
    @verifies PPL-SPEC-001087
    @verifies PPL-SPEC-001088
    @verifies PPL-SPEC-001089 */
bool
policy_and_information_alias_probe() {
  // A closed destination soundly relaxes an excluded rational source cut.
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (Operation op : {Add, Subtract, Multiply, Divide}) {
      for (bool open1 : {false, true}) {
        for (bool open2 : {false, true}) {
          const auto a = make<mpq_class, M>(
            Cut{0, mpq_class(-3, 2), open1 ? open_rank(side) : 0}, side);
          const auto side2 = op == Subtract ? opposite(side) : side;
          const auto b = make<mpq_class, M>(
            Cut{0, 2, open2 ? open_rank(side2) : 0}, side2);
          mpq_class output;
          Arithmetic_Test_Info<false, false> info;
          initialize_target(output, info, side);
          const auto entry = info;
          Result r = V_NAN;
          if (op == Add) {
            r = NB::add_assign(side, output, info, a.side, a.value, a.info,
                               b.side, b.value, b.info);
          }
          if (op == Subtract) {
            r = NB::sub_assign(side, output, info, a.side, a.value, a.info,
                               b.side, b.value, b.info);
          }
          if (op == Multiply) {
            r = NB::mul_assign(side, output, info, a.side, a.value, a.info,
                               b.side, b.value, b.info);
          }
          if (op == Divide) {
            r = NB::div_assign(side, output, info, a.side, a.value, a.info,
                               b.side, b.value, b.info);
          }
          const Cut expected = finite_candidate(a.cut, b.cut, op, side);
          const Cut actual = observe(side, output, info);
          if (r != V_EQ || actual.rank != 0 ||
              actual.value != expected.value ||
              !encloses(actual, expected, side) ||
              !unrelated(info, entry, side)) {
            return false;
          }
        }
      }
    }
  }
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (Operation op :
         {Add, Subtract, Multiply, Multiply_Zero, Divide, Divide_Zero}) {
      for (bool open1 : {false, true}) {
        for (bool open2 : {false, true}) {
          for (bool use_second_info : {false, true}) {
            for (int alias : {0, 1, 2}) {
              auto a = make<mpq_class, M>(
                Cut{0, mpq_class(-3, 2), open1 ? open_rank(side) : 0}, side);
              const auto side2 = op == Subtract ? opposite(side) : side;
              auto b = make<mpq_class, M>(
                Cut{0, 2, open2 ? open_rank(side2) : 0}, side2);
              if (side2 != side) {
                b.info.set_boundary_property(side, NB::OPEN, false);
              }
              const Cut expected = finite_candidate(a.cut, b.cut, op, side);
              const auto av = scalar_record(a.value),
                         bv = scalar_record(b.value), ai = flags(a.info),
                         bi = flags(b.info);
              mpq_class separate = -17;
              M& info = use_second_info ? b.info : a.info;
              const M entry = info;
              mpq_class& output = alias == 1   ? a.value
                                  : alias == 2 ? b.value
                                               : separate;
              const Result r = evaluate(op, side, output, info, a, b);
              if (r != V_EQ ||
                  compare(observe(side, output, info), expected) != 0 ||
                  !unrelated(info, entry, side) ||
                  (use_second_info ? flags(a.info) != ai
                                   : flags(b.info) != bi) ||
                  (alias != 1 && scalar_record(a.value) != av) ||
                  (alias != 2 && scalar_record(b.value) != bv)) {
                return false;
              }
            }
          }
        }
      }
    }
  }

  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool source_open : {false, true}) {
      using I = Arithmetic_Test_Info<false, false>;
      const auto source = make<mpq_class, M>(
        Cut{0, mpq_class(-1, 3), source_open ? open_rank(side) : 0}, side);
      const auto source_value = scalar_record(source.value),
                 source_flags = flags(source.info);
      for (bool centered : {false, true}) {
        mpq_class output;
        I info;
        initialize_target(output, info, side);
        const I entry = info;
        const Result r =
          centered ? NB::smod_2exp_assign(side, output, info, side,
                                          source.value, source.info, 2)
                   : NB::umod_2exp_assign(side, output, info, side,
                                          source.value, source.info, 2);
        const Cut expected{0, residue(source.cut.value, 2, centered),
                           source.cut.rank};
        const Cut actual = observe(side, output, info);
        if (r != V_EQ || actual.value != expected.value || actual.rank != 0 ||
            !encloses(actual, expected, side) ||
            !unrelated(info, entry, side) ||
            scalar_record(source.value) != source_value ||
            flags(source.info) != source_flags) {
          return false;
        }
      }
      mpq_class output;
      I info;
      initialize_target(output, info, side);
      const I entry = info;
      if (NB::set_zero(side, output, info, source_open) != V_EQ ||
          output != 0 || !unrelated(info, entry, side)) {
        return false;
      }
    }
  }
  bool okay = true;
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
  okay = strict_arithmetic_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = strict_arithmetic_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = strict_arithmetic_type<long double>() && okay;
#endif
  if (std::fegetround() != FE_UPWARD) {
    okay = false;
  }
  if (std::fesetenv(&saved) != 0) {
    okay = false;
  }
#endif
  return okay;
}
} // namespace

/*!
  \brief Run the intervalboundaryarithmeticsspec1 contract controls and
    report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
  @verifies PPL-SPEC-001089
*/
int
main() {
  const bool results[] = {finite_exact_and_rounded_candidates(),
                          natural_infinities_and_carrier_membership(),
                          zero_with_unbounded_partners(),
                          included_infinity_and_zero_attainment(),
                          checked_range_crossings(),
                          finite_modular_candidates(),
                          unbounded_modular_fallback(),
                          floating_directions_and_environment(),
                          policy_and_information_alias_probe()};
  const char* names[] = {"finite_exact_and_rounded_candidates",
                         "natural_infinities_and_carrier_membership",
                         "zero_with_unbounded_partners",
                         "included_infinity_and_zero_attainment",
                         "checked_range_crossings",
                         "finite_modular_candidates",
                         "unbounded_modular_fallback",
                         "floating_directions_and_environment",
                         "policy_and_information_alias_probe"};
  bool ok = true;
  for (unsigned i = 0; i != 9; ++i) {
    if (!results[i]) {
      std::cerr << names[i] << " failed\n";
      ok = false;
    }
  }
  return ok ? 0 : 1;
}
