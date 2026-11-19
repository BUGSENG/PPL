/* Internal interval endpoint interpretation, setters and ordering.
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
#include "intervalboundaryoracle.hh"
#include <cfenv>
#include <iostream>
#include <sstream>
#include <vector>
using namespace Parma_Polyhedra_Library;
namespace NB = Parma_Polyhedra_Library::Boundary_NS;

namespace {

using namespace Interval_Boundary_Oracle;

/* @verifies PPL-SPEC-001077
   @verifies PPL-SPEC-001078
   @verifies PPL-SPEC-001079
   @verifies PPL-SPEC-001080
   @verifies PPL-SPEC-001081 */
template <bool Special, bool Open, bool Extended>
struct Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = Special, store_open = Open,
                        may_contain_infinity = Extended;
};

/* @verifies PPL-SPEC-001077
   @verifies PPL-SPEC-001078
   @verifies PPL-SPEC-001079
   @verifies PPL-SPEC-001080
   @verifies PPL-SPEC-001081 */
template <bool Special, bool Open, bool Extended>
using Info = Interval_Info_Bitset<unsigned, Policy<Special, Open, Extended>>;
/* @verifies PPL-SPEC-001077
   @verifies PPL-SPEC-001078
   @verifies PPL-SPEC-001079
   @verifies PPL-SPEC-001080
   @verifies PPL-SPEC-001081 */
template <bool Extended>
using Null_Info = Interval_Info_Null<Policy<false, false, Extended>>;

/*!
  @verifies PPL-SPEC-001077
  @verifies PPL-SPEC-001078
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001080
  @verifies PPL-SPEC-001081
*/
template <typename I>
std::string
info_record(const I& info) {
  std::ostringstream out;
  info.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001079
*/
template <typename T, typename I>
struct Boundary {
  NB::Boundary_Type side;
  T value;
  I info;
  Cut cut;
  bool special = false;
};

/*!
  @verifies PPL-SPEC-001077
  @verifies PPL-SPEC-001078
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001080
  @verifies PPL-SPEC-001081
*/
template <typename T, typename I>
Boundary<T, I>
boundary(NB::Boundary_Type side, int finite, int infinity, bool open) {
  Boundary<T, I> b;
  b.side = side;
  assign_r(b.value, finite, ROUND_NOT_NEEDED);
  b.info.clear();
  const NB::Boundary_Type other = side == NB::LOWER ? NB::UPPER : NB::LOWER;
  b.info.set_boundary_property(other, NB::OPEN, true);
  b.info.set_interval_property(CARDINALITY_1, true);
  if (infinity && I::store_special) {
    b.info.set_boundary_property(side, NB::SPECIAL, true);
    b.special = true;
  } else if (infinity) {
    if (infinity < 0) {
      assign_r(b.value, MINUS_INFINITY, ROUND_NOT_NEEDED);
    } else {
      assign_r(b.value, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
  }
  b.info.set_boundary_property(side, NB::OPEN, open);
  bool effective = open && I::store_open;
  if (!I::store_open && infinity && !I::may_contain_infinity) {
    effective = true;
  }
  b.cut = {infinity, mpq_class(finite),
           effective ? (side == NB::LOWER ? 1 : -1) : 0};
  return b;
}

/*!
  @verifies PPL-SPEC-001077
  @verifies PPL-SPEC-001078
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001080
  @verifies PPL-SPEC-001081
*/
template <typename T, typename I>
std::vector<Boundary<T, I>>
boundaries() {
  std::vector<Boundary<T, I>> result;
  for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
    for (int finite : {-3, -1, 0, 2, 3}) {
      for (bool open : {false, true}) {
        if (open && !I::store_open) {
          continue;
        }
        result.push_back(boundary<T, I>(side, finite, 0, open));
      }
    }
    if constexpr (I::store_special || std::numeric_limits<T>::has_infinity) {
      const int natural = side == NB::LOWER ? -1 : 1;
      for (int infinity : {-1, 1}) {
        if (infinity != natural &&
            (!I::may_contain_infinity || I::store_special)) {
          continue;
        }
        for (bool open : {false, true}) {
          if (open && !I::store_open) {
            continue;
          }
          if (!I::may_contain_infinity && I::store_open && !open) {
            continue;
          }
          result.push_back(boundary<T, I>(side, 42, infinity, open));
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001077
  @verifies PPL-SPEC-001078
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001080
  @verifies PPL-SPEC-001081
*/
template <typename T, typename I>
bool
classify_profile() {
  for (const auto& b : boundaries<T, I>()) {
    const std::string scalar = scalar_record(b.value),
                      information = info_record(b.info);
    const bool natural = b.cut.infinity == (b.side == NB::LOWER ? -1 : 1);
    if (NB::is_boundary_infinity(b.side, b.value, b.info) != natural ||
        NB::is_minus_infinity(b.side, b.value, b.info) !=
          (b.cut.infinity < 0) ||
        NB::is_plus_infinity(b.side, b.value, b.info) !=
          (b.cut.infinity > 0) ||
        NB::infinity_sign(b.side, b.value, b.info) != b.cut.infinity ||
        NB::is_reverse_infinity(b.side, b.value, b.info) !=
          (b.cut.infinity != 0 && !natural)) {
      return false;
    }
    if (!b.special &&
        (NB::normal_is_boundary_infinity(b.side, b.value, b.info) !=
           natural ||
         NB::normal_is_reverse_infinity(b.side, b.value, b.info) !=
           (b.cut.infinity != 0 && !natural))) {
      return false;
    }
    if (NB::is_open(b.side, b.value, b.info) != (b.cut.rank != 0) ||
        NB::boundary_infinity_is_open(b.side, b.info) !=
          (!I::may_contain_infinity ||
           b.info.get_boundary_property(b.side, NB::OPEN)) ||
        NB::is_boundary_infinity_closed(b.side, b.value, b.info) !=
          (natural && I::may_contain_infinity &&
           !b.info.get_boundary_property(b.side, NB::OPEN))) {
      return false;
    }
    if (b.special) {
      if (NB::special_is_open(b.side, b.value, b.info) !=
          !I::may_contain_infinity) {
        return false;
      }
    } else if (NB::normal_is_open(b.side, b.value, b.info) !=
               (b.cut.rank != 0)) {
      return false;
    }
    if (NB::sgn_b(b.side, b.value, b.info) != value_sign(b.cut) ||
        scalar_record(b.value) != scalar ||
        info_record(b.info) != information) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001077
    @verifies PPL-SPEC-001078
    @verifies PPL-SPEC-001080 */
bool
metadata_classification_and_sign() {
  return classify_profile<mpq_class, Info<true, true, false>>() &&
         classify_profile<mpz_class, Info<true, false, false>>() &&
         classify_profile<int, Info<true, true, false>>() &&
         classify_profile<mpq_class, Info<true, true, true>>() &&
         classify_profile<int, Info<false, true, false>>() &&
         classify_profile<Checked_Number<int, Extended_Number_Policy>,
                          Info<false, true, true>>() &&
         classify_profile<mpq_class, Null_Info<false>>() &&
         classify_profile<Checked_Number<mpq_class, Extended_Number_Policy>,
                          Null_Info<true>>() &&
         classify_profile<Checked_Number<mpq_class, Extended_Number_Policy>,
                          Info<false, true, true>>();
}

/*!
  @verifies PPL-SPEC-001077
  @verifies PPL-SPEC-001078
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001080
  @verifies PPL-SPEC-001081
*/
template <typename T, typename I>
bool
domain_profile() {
  for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
    auto b = boundary<T, I>(side, 1, 0, false);
    const bool lower = side == NB::LOWER;
    if constexpr (I::store_special) {
      if (lower ? NB::is_domain_inf(side, b.value, b.info)
                : NB::is_domain_sup(side, b.value, b.info)) {
        return false;
      }
      b.info.set_boundary_property(side, NB::SPECIAL, true);
      if (!(lower ? NB::is_domain_inf(side, b.value, b.info)
                  : NB::is_domain_sup(side, b.value, b.info))) {
        return false;
      }
      // On the opposite side, metadata specialness does not turn the
      // ordinary payload 1 into a native domain extremum.
      if (lower ? NB::is_domain_sup(side, b.value, b.info)
                : NB::is_domain_inf(side, b.value, b.info)) {
        return false;
      }
    } else if constexpr (std::numeric_limits<T>::has_infinity) {
      if (lower) {
        assign_r(b.value, MINUS_INFINITY, ROUND_NOT_NEEDED);
      } else {
        assign_r(b.value, PLUS_INFINITY, ROUND_NOT_NEEDED);
      }
      if (!(lower ? NB::is_domain_inf(side, b.value, b.info)
                  : NB::is_domain_sup(side, b.value, b.info))) {
        return false;
      }
    } else if constexpr (std::numeric_limits<T>::is_bounded) {
      b.value =
        lower ? std::numeric_limits<T>::min() : std::numeric_limits<T>::max();
      if (!(lower ? NB::is_domain_inf(side, b.value, b.info)
                  : NB::is_domain_sup(side, b.value, b.info))) {
        return false;
      }
      b.value =
        lower ? std::numeric_limits<T>::max() : std::numeric_limits<T>::min();
      if (lower ? NB::is_domain_inf(side, b.value, b.info)
                : NB::is_domain_sup(side, b.value, b.info)) {
        return false;
      }
    } else {
      if (lower ? NB::is_domain_inf(side, b.value, b.info)
                : NB::is_domain_sup(side, b.value, b.info)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001077
  @verifies PPL-SPEC-001080
*/
template <typename T>
bool
finite_native_signs() {
  for (const T value : {std::numeric_limits<T>::min(),
                        std::numeric_limits<T>::max(), T(0), T(1)}) {
    for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
      for (bool open : {false, true}) {
        Info<false, true, false> info;
        info.clear();
        info.set_boundary_property(side, NB::OPEN, open);
        const int expected = value < T(0) ? -1 : value > T(0) ? 1 : 0;
        const std::string saved = scalar_record(value),
                          flags = info_record(info);
        if (NB::sgn_b(side, value, info) != expected ||
            scalar_record(value) != saved || info_record(info) != flags) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001077
    @verifies PPL-SPEC-001080 */
bool
finite_and_infinite_domain_extrema() {
  return finite_native_signs<char>() && finite_native_signs<signed char>() &&
         finite_native_signs<unsigned char>() &&
         finite_native_signs<short>() &&
         finite_native_signs<unsigned short>() &&
         finite_native_signs<int>() && finite_native_signs<unsigned>() &&
         finite_native_signs<long>() &&
         finite_native_signs<unsigned long>() &&
         finite_native_signs<long long>() &&
         finite_native_signs<unsigned long long>() &&
         domain_profile<int, Info<true, true, false>>() &&
         domain_profile<int, Info<false, true, false>>() &&
         domain_profile<unsigned, Info<false, false, false>>() &&
         domain_profile<mpq_class, Info<false, true, false>>() &&
         domain_profile<mpz_class, Info<false, false, false>>() &&
         domain_profile<Checked_Number<mpq_class, Extended_Number_Policy>,
                        Info<false, true, true>>();
}

/*!
  @verifies PPL-SPEC-001077
  @verifies PPL-SPEC-001078
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001080
  @verifies PPL-SPEC-001081
*/
template <typename A, typename IA, typename B, typename IB>
bool
ordering_profiles() {
  const auto left = boundaries<A, IA>();
  const auto right = boundaries<B, IB>();
  for (const auto& a : left) {
    if (!NB::eq(a.side, a.value, a.info, a.side, a.value, a.info) ||
        NB::lt(a.side, a.value, a.info, a.side, a.value, a.info) ||
        NB::gt(a.side, a.value, a.info, a.side, a.value, a.info) ||
        !NB::le(a.side, a.value, a.info, a.side, a.value, a.info) ||
        !NB::ge(a.side, a.value, a.info, a.side, a.value, a.info)) {
      return false;
    }
  }
  for (const auto& a : left) {
    for (const auto& b : right) {
      const int expected = compare(a.cut, b.cut);
      const std::string av = scalar_record(a.value),
                        bv = scalar_record(b.value), ai = info_record(a.info),
                        bi = info_record(b.info);
      if (NB::eq(a.side, a.value, a.info, b.side, b.value, b.info) !=
            (expected == 0) ||
          NB::lt(a.side, a.value, a.info, b.side, b.value, b.info) !=
            (expected < 0) ||
          NB::gt(a.side, a.value, a.info, b.side, b.value, b.info) !=
            (expected > 0) ||
          NB::le(a.side, a.value, a.info, b.side, b.value, b.info) !=
            (expected <= 0) ||
          NB::ge(a.side, a.value, a.info, b.side, b.value, b.info) !=
            (expected >= 0) ||
          scalar_record(a.value) != av || scalar_record(b.value) != bv ||
          info_record(a.info) != ai || info_record(b.info) != bi) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001081 */
bool
extended_value_and_cut_ordering() {
  using M = Info<true, true, false>;
  using C = Info<true, false, false>;
  using E = Info<false, true, true>;
  using Q = Checked_Number<mpq_class, Extended_Number_Policy>;
  return ordering_profiles<mpq_class, M, mpq_class, M>() &&
         ordering_profiles<mpz_class, C, mpq_class, M>() &&
         ordering_profiles<int, M, mpq_class, M>() &&
         ordering_profiles<Q, E, Q, E>() &&
         ordering_profiles<Checked_Number<int, Extended_Number_Policy>, E, Q,
                           E>() &&
         ordering_profiles<mpq_class, M, Q, E>() &&
         ordering_profiles<Q, E, mpq_class, M>();
}

/*!
  @verifies PPL-SPEC-001079
*/
template <typename I>
bool
metadata_setters() {
  for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
    for (bool original_open : {false, true}) {
      for (unsigned operation = 0; operation != 5; ++operation) {
        const bool requested =
          operation == 2 || operation == 3 || operation == 4;
        if (operation == 2 && side != NB::LOWER) {
          continue;
        }
        if (operation == 3 && side != NB::UPPER) {
          continue;
        }
        if (!requested && !I::may_contain_infinity && operation >= 2) {
          continue;
        }
        auto b = boundary<mpq_class, I>(side, 42, 0, original_open);
        I expected = b.info;
        expected.set_boundary_property(side, NB::SPECIAL, true);
        const bool open = original_open || requested ||
                          (operation == 1 && !I::may_contain_infinity);
        expected.set_boundary_property(side, NB::OPEN, open);
        Result result;
        if (operation == 0) {
          result = NB::special_set_boundary_infinity(side, b.value, b.info);
        } else if (operation == 1) {
          result = NB::set_unbounded(side, b.value, b.info);
        } else if (operation == 2) {
          result = NB::set_minus_infinity(side, b.value, b.info, true);
        } else if (operation == 3) {
          result = NB::set_plus_infinity(side, b.value, b.info, true);
        } else {
          result = NB::set_boundary_infinity(side, b.value, b.info, true);
        }
        if (result != V_EQ || b.value != 42 ||
            info_record(b.info) != info_record(expected)) {
          return false;
        }
      }
    }
  }
  if constexpr (I::may_contain_infinity) {
    for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
      for (bool original_open : {false, true}) {
        for (unsigned operation = 0; operation != 2; ++operation) {
          auto b = boundary<mpq_class, I>(side, 42, 0, original_open);
          I expected = b.info;
          expected.set_boundary_property(side, NB::SPECIAL, true);
          const Result result =
            operation
              ? NB::set_boundary_infinity(side, b.value, b.info, false)
              : (side == NB::LOWER
                   ? NB::set_minus_infinity(side, b.value, b.info, false)
                   : NB::set_plus_infinity(side, b.value, b.info, false));
          if (result != V_EQ || b.value != 42 ||
              info_record(b.info) != info_record(expected)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001077
  @verifies PPL-SPEC-001078
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001080
  @verifies PPL-SPEC-001081
*/
template <typename T, typename I>
bool
normal_setters() {
  for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
    for (bool original_open : {false, true}) {
      auto b = boundary<T, I>(side, 42, 0, original_open);
      I expected = b.info;
      const Result r = NB::set_unbounded(side, b.value, b.info);
      if constexpr (std::numeric_limits<T>::has_infinity) {
        if (!I::may_contain_infinity) {
          expected.set_boundary_property(side, NB::OPEN, true);
        }
        if (!NB::is_boundary_infinity(side, b.value, b.info) ||
            result_relation_class(r) != (side == NB::LOWER
                                           ? V_EQ_MINUS_INFINITY
                                           : V_EQ_PLUS_INFINITY)) {
          return false;
        }
      } else {
        if (b.value != (side == NB::LOWER ? std::numeric_limits<T>::min()
                                          : std::numeric_limits<T>::max()) ||
            r != (side == NB::LOWER ? V_LT_INF : V_GT_SUP)) {
          return false;
        }
      }
      if (info_record(b.info) != info_record(expected)) {
        return false;
      }
    }
  }
  if constexpr (std::numeric_limits<T>::has_infinity) {
    for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
      for (bool original_open : {false, true}) {
        for (bool open : {false, true}) {
          for (unsigned operation = 0; operation != 3; ++operation) {
            if (!open && !I::may_contain_infinity) {
              continue;
            }
            if (open && operation == 0 && side != NB::LOWER) {
              continue;
            }
            if (open && operation == 1 && side != NB::UPPER) {
              continue;
            }
            auto b = boundary<T, I>(side, 42, 0, original_open);
            I expected = b.info;
            expected.set_boundary_property(side, NB::OPEN,
                                           original_open || open);
            const int sign = operation == 0      ? -1
                             : operation == 1    ? 1
                             : side == NB::LOWER ? -1
                                                 : 1;
            Result r;
            if (operation == 0) {
              r = NB::set_minus_infinity(side, b.value, b.info, open);
            } else if (operation == 1) {
              r = NB::set_plus_infinity(side, b.value, b.info, open);
            } else {
              r = NB::set_boundary_infinity(side, b.value, b.info, open);
            }
            if (NB::infinity_sign(side, b.value, b.info) != sign ||
                result_relation_class(r) !=
                  (sign < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY) ||
                info_record(b.info) != info_record(expected)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001079 */
bool
unbounded_and_signed_setters() {
  using Q = Checked_Number<mpq_class, Extended_Number_Policy>;
  for (bool plus : {false, true}) {
    for (bool original_open : {false, true}) {
      const NB::Boundary_Type side = plus ? NB::LOWER : NB::UPPER;
      auto b =
        boundary<int, Info<false, true, true>>(side, 42, 0, original_open);
      auto expected = b.info;
      expected.set_boundary_property(side, NB::OPEN, true);
      const Result r =
        plus ? NB::set_plus_infinity(side, b.value, b.info, false)
             : NB::set_minus_infinity(side, b.value, b.info, false);
      if (r != (plus ? V_GT_SUP : V_LT_INF) || !result_representable(r) ||
          b.value != (plus ? std::numeric_limits<int>::max()
                           : std::numeric_limits<int>::min()) ||
          info_record(b.info) != info_record(expected)) {
        return false;
      }
    }
  }
  return metadata_setters<Info<true, true, false>>() &&
         metadata_setters<Info<true, false, false>>() &&
         metadata_setters<Info<true, true, true>>() &&
         normal_setters<int, Info<false, true, false>>() &&
         normal_setters<unsigned, Info<false, false, false>>() &&
         normal_setters<Q, Info<false, true, false>>() &&
         normal_setters<Q, Info<false, true, true>>() &&
         normal_setters<Q, Null_Info<true>>() &&
         normal_setters<Checked_Number<int, Extended_Number_Policy>,
                        Info<false, true, true>>();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001077
  @verifies PPL-SPEC-001078
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001080
  @verifies PPL-SPEC-001081
*/
template <typename F>
bool
floating_profile() {
  using O = Info<false, true, false>;
  using E = Info<false, true, true>;
  using C = Null_Info<false>;
  if (!classify_profile<F, O>() || !classify_profile<F, E>() ||
      !classify_profile<F, C>() || !domain_profile<F, O>() ||
      !domain_profile<F, E>() || !domain_profile<F, C>() ||
      !ordering_profiles<F, O, mpq_class, Info<true, true, false>>() ||
      !ordering_profiles<F, E, F, E>() || !ordering_profiles<F, C, F, C>() ||
      !normal_setters<F, O>() || !normal_setters<F, E>() ||
      !normal_setters<F, C>()) {
    return false;
  }
  for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
    for (bool negative : {false, true}) {
      F zero = negative ? -F(0) : F(0);
      O info;
      info.clear();
      if (NB::sgn_b(side, zero, info) != 0) {
        return false;
      }
      info.set_boundary_property(side, NB::OPEN, true);
      if (NB::sgn_b(side, zero, info) != 0) {
        return false;
      }
    }
  }
  return true;
}
#endif
/*! @verifies PPL-SPEC-001077
    @verifies PPL-SPEC-001078
    @verifies PPL-SPEC-001079
    @verifies PPL-SPEC-001080
    @verifies PPL-SPEC-001081 */
bool
floating_representations_and_environment() {
  bool ok = true;
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  for (int hardware : {FE_DOWNWARD, FE_UPWARD, FE_TONEAREST, FE_TOWARDZERO}) {
    if (std::fesetround(hardware) != 0) {
      ok = false;
      break;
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
    if (std::fegetround() != hardware) {
      ok = false;
    }
  }
  if (std::fesetenv(&saved) != 0) {
    ok = false;
  }
  return ok;
}
} // namespace

/*!
  \brief Run the intervalboundariesspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001077
  @verifies PPL-SPEC-001078
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001080
  @verifies PPL-SPEC-001081
*/
int
main() {
  const bool outcomes[] = {
    metadata_classification_and_sign(), finite_and_infinite_domain_extrema(),
    extended_value_and_cut_ordering(), unbounded_and_signed_setters(),
    floating_representations_and_environment()};
  const char* names[] = {
    "metadata_classification_and_sign", "finite_and_infinite_domain_extrema",
    "extended_value_and_cut_ordering", "unbounded_and_signed_setters",
    "floating_representations_and_environment"};
  bool ok = true;
  for (unsigned i = 0; i != 5; ++i) {
    if (!outcomes[i]) {
      std::cerr << names[i] << " failed\n";
      ok = false;
    }
  }
  return ok ? 0 : 1;
}
