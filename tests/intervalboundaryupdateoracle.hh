/* Independent boundary transformation and half-line enclosure models.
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

#ifndef PPL_TEST_INTERVAL_BOUNDARY_UPDATE_ORACLE_HH
#define PPL_TEST_INTERVAL_BOUNDARY_UPDATE_ORACLE_HH 1

#include "intervalboundaryoracle.hh"
#include <sstream>
#include <vector>

namespace Interval_Boundary_Update_Oracle {

using namespace Parma_Polyhedra_Library;
using namespace Interval_Boundary_Oracle;
namespace NB = Parma_Polyhedra_Library::Boundary_NS;

/*!
  \brief Model outward endpoint conversion and complement properties
    independently.
  \tparam Special Scalar or control type selected for this verification
    family.
  \tparam Open Whether the interval policy can represent excluded endpoints.
  \tparam Extended Whether the policy admits the tested special
    representations.
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
template <bool Special, bool Open, bool Extended>
struct Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = Special, store_open = Open,
                        may_contain_infinity = Extended;
};

/*!
  \brief Model outward endpoint conversion and complement properties
    independently.
  \tparam Special Scalar or control type selected for this verification
    family.
  \tparam Open Whether the interval policy can represent excluded endpoints.
  \tparam Extended Whether the policy admits the tested special
    representations.
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
template <bool Special, bool Open, bool Extended>
using Info = Interval_Info_Bitset<unsigned, Policy<Special, Open, Extended>>;

/*!
  @verifies PPL-SPEC-001089
*/
template <typename T>
struct Storage {
  using Type = T;
};

/*!
  @verifies PPL-SPEC-001089
*/
template <typename T, typename P>
struct Storage<Checked_Number<T, P>> {
  using Type = T;
};

/*!
  @verifies PPL-SPEC-001085
  @verifies PPL-SPEC-001089
*/
template <typename T>
mpq_class
finite_value(const T& x) {
  if constexpr (std::is_integral<T>::value) {
    return mpq_class(std::to_string(x));
  } else {
    if (x == 0) {
      return 0;
    }
    const bool negative = x < 0;
    int exponent;
    T fraction = std::frexp(negative ? -x : x, &exponent);
    mpz_class digits = 0;
    for (int i = 0; i < std::numeric_limits<T>::digits; ++i) {
      digits <<= 1;
      fraction = std::ldexp(fraction, 1);
      if (fraction >= 1) {
        ++digits;
        fraction -= 1;
      }
    }
    mpq_class value(negative ? -digits : digits);
    const int shift = exponent - std::numeric_limits<T>::digits;
    if (shift >= 0) {
      value.get_num() <<= shift;
    } else {
      value.get_den() <<= -shift;
    }
    value.canonicalize();
    return value;
  }
}

/*!
  @verifies PPL-SPEC-001085
*/
inline mpq_class
finite_value(const mpq_class& x) {
  return x;
}

/*!
  @verifies PPL-SPEC-001085
  @verifies PPL-SPEC-001089
*/
inline mpq_class
finite_value(const mpz_class& x) {
  return mpq_class(x);
}

/*!
  @verifies PPL-SPEC-001085
  @verifies PPL-SPEC-001089
*/
template <typename T, typename P>
mpq_class
finite_value(const Checked_Number<T, P>& x) {
  return finite_value(x.raw_value());
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001085
*/
template <typename I>
std::string
flags(const I& info) {
  std::ostringstream out;
  info.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001085
  @verifies PPL-SPEC-001089
*/
inline NB::Boundary_Type
opposite(NB::Boundary_Type side) {
  return side == NB::LOWER ? NB::UPPER : NB::LOWER;
}

/*!
  @verifies PPL-SPEC-001089
*/
inline int
open_rank(NB::Boundary_Type side) {
  return side == NB::LOWER ? 1 : -1;
}

/*!
  @verifies PPL-SPEC-001089
*/
template <typename T, typename I>
Cut
observe(NB::Boundary_Type side, const T& value, const I& info) {
  Cut result;
  if (I::store_special && info.get_boundary_property(side, NB::SPECIAL)) {
    result.infinity = side == NB::LOWER ? -1 : 1;
  } else if (Parma_Polyhedra_Library::is_minus_infinity(value)) {
    result.infinity = -1;
  } else if (Parma_Polyhedra_Library::is_plus_infinity(value)) {
    result.infinity = 1;
  } else {
    result.value = finite_value(value);
  }
  const bool open = I::store_open
                      ? info.get_boundary_property(side, NB::OPEN)
                      : (!I::may_contain_infinity &&
                         result.infinity == (side == NB::LOWER ? -1 : 1));
  result.rank = open ? open_rank(side) : 0;
  return result;
}

/*!
  \brief Model outward endpoint conversion and complement properties
    independently.
  \param source Numerical input whose value and preservation are checked.
  \param side Lower or upper boundary selected by the model.
  \param shrink Whether to shrink rather than grow the owner.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
inline Cut
requested(Cut source, NB::Boundary_Type side, bool shrink) {
  if (shrink) {
    source.rank = open_rank(side);
  }
  return source;
}

/*!
  \brief Model outward endpoint conversion and complement properties
    independently.
  \param source Numerical input whose value and preservation are checked.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
inline Cut
inverted(Cut source) {
  source.infinity = -source.infinity;
  source.value = -source.value;
  source.rank = -source.rank;
  return source;
}

/*!
  \brief Model outward endpoint conversion and complement properties
    independently.
  \param source Numerical input whose value and preservation are checked.
  \param to_side Receiving lower or upper boundary side.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
inline Cut
complemented(Cut source, NB::Boundary_Type to_side) {
  source.rank = source.rank ? 0 : open_rank(to_side);
  return source;
}

/*!
  @verifies PPL-SPEC-001089
*/
inline bool
encloses(const Cut& actual, const Cut& expected, NB::Boundary_Type side) {
  return side == NB::LOWER ? compare(actual, expected) <= 0
                           : compare(actual, expected) >= 0;
}

/*!
  @verifies PPL-SPEC-001089
*/
inline bool
finite_result_holds(Result result, const Cut& actual, const Cut& expected) {
  if (actual.infinity || expected.infinity) {
    return true;
  }
  const unsigned relation = static_cast<unsigned>(result_relation(result));
  const unsigned truth = expected.value < actual.value   ? VR_LT
                         : expected.value > actual.value ? VR_GT
                                                         : VR_EQ;
  return result_class(result) == VC_NORMAL && (relation & truth) != 0;
}

/*!
  @verifies PPL-SPEC-001089
*/
template <typename T, typename I>
bool
can_encode(const Cut& cut, NB::Boundary_Type side) {
  if (!cut.infinity) {
    return true;
  }
  if (!I::may_contain_infinity && cut.rank == 0) {
    return false;
  }
  if (cut.infinity != (side == NB::LOWER ? -1 : 1) &&
      !I::may_contain_infinity) {
    return false;
  }
  return I::store_special ? cut.infinity == (side == NB::LOWER ? -1 : 1)
                          : std::numeric_limits<T>::has_infinity;
}

/*!
  @verifies PPL-SPEC-001089
*/
template <typename T, typename I>
bool
exact_cut(const Cut& cut, NB::Boundary_Type side) {
  using S = typename Storage<T>::Type;
  if (cut.rank && !I::store_open &&
      !(cut.infinity == (side == NB::LOWER ? -1 : 1) &&
        !I::may_contain_infinity)) {
    return false;
  }
  if (cut.infinity) {
    return can_encode<T, I>(cut, side);
  }
  if constexpr (std::is_same<S, mpq_class>::value) {
    return true;
  } else if constexpr (std::numeric_limits<S>::is_integer) {
    return cut.value.get_den() == 1;
  } else {
    const mpz_class d = cut.value.get_den();
    return d > 0 && (d & (d - 1)) == 0;
  }
}

/*!
  @verifies PPL-SPEC-001089
*/
template <typename T, typename I>
struct Boundary {
  NB::Boundary_Type side;
  T value;
  I info;
  Cut cut;
};

/*!
  @verifies PPL-SPEC-001089
*/
template <typename T, typename I>
Boundary<T, I>
make(const Cut& cut, NB::Boundary_Type side) {
  Boundary<T, I> b;
  b.side = side;
  b.cut = cut;
  b.info.clear();
  assign_r(b.value, 42, ROUND_NOT_NEEDED);
  b.info.set_boundary_property(opposite(side), NB::OPEN, true);
  b.info.set_interval_property(CARDINALITY_1, true);
  if (cut.infinity) {
    if constexpr (I::store_special) {
      b.info.set_boundary_property(side, NB::SPECIAL, true);
    } else if (cut.infinity < 0) {
      assign_r(b.value, MINUS_INFINITY, ROUND_NOT_NEEDED);
    } else {
      assign_r(b.value, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
  } else {
    assign_r(b.value, cut.value, ROUND_NOT_NEEDED);
  }
  b.info.set_boundary_property(side, NB::OPEN, cut.rank != 0);
  return b;
}

/*!
  @verifies PPL-SPEC-001089
*/
template <typename T, typename I>
std::vector<Boundary<T, I>>
finite_cases() {
  using S = typename Storage<T>::Type;
  std::vector<mpq_class> values = {-3, -1, 0, 1, 2, 3};
  if constexpr (std::is_same<S, mpq_class>::value) {
    values.push_back(mpq_class(-1, 3));
    values.push_back(mpq_class(2, 3));
  } else if constexpr (std::is_floating_point<S>::value) {
    values.push_back(mpq_class(-3, 2));
    values.push_back(mpq_class(1, 2));
  }
  std::vector<Boundary<T, I>> result;
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (const auto& q : values) {
      for (bool open : {false, true}) {
        if (open && !I::store_open) {
          continue;
        }
        result.push_back(
          make<T, I>(Cut{0, q, open ? open_rank(side) : 0}, side));
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001089
*/
template <typename T, typename I>
void
initialize_target(T& value, I& info, NB::Boundary_Type side) {
  assign_r(value, -17, ROUND_NOT_NEEDED);
  info.clear();
  info.set_boundary_property(opposite(side), NB::OPEN, true);
  info.set_interval_property(CARDINALITY_1, true);
}

/*!
  @verifies PPL-SPEC-001085
  @verifies PPL-SPEC-001089
*/
template <typename I>
bool
unrelated(const I& actual, I expected, NB::Boundary_Type side) {
  I projected = actual;
  projected.clear_boundary_properties(side);
  expected.clear_boundary_properties(side);
  return flags(projected) == flags(expected);
}
} // namespace Interval_Boundary_Update_Oracle
#endif // !defined(PPL_TEST_INTERVAL_BOUNDARY_UPDATE_ORACLE_HH)
