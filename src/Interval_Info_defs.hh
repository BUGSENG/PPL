/* Interval_Info class declaration and implementation.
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

#ifndef PPL_INTERVAL_INFO_DEFS_HH
#define PPL_INTERVAL_INFO_DEFS_HH 1

#include "Boundary_defs.hh"
#include <iostream>
#include <limits>

namespace Parma_Polyhedra_Library {

namespace Interval_NS {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Identifies independent cardinality claims and the known-answer flag.

  @satisfies PPL-SPEC-000661
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
struct Property {
  enum Type {
    CARDINALITY_0_,
    CARDINALITY_1_,
    CARDINALITY_IS_
  };
  typedef bool Value;
  static const Value default_value = true;
  static const Value unsupported_value = false;
  constexpr Property(Type t)
    : type(t) {
  }
  Type type;
};

inline constexpr Property CARDINALITY_0(Property::CARDINALITY_0_);
inline constexpr Property CARDINALITY_1(Property::CARDINALITY_1_);
inline constexpr Property CARDINALITY_IS(Property::CARDINALITY_IS_);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Clears the complete unsigned flag word.

  @satisfies PPL-SPEC-000662
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename T>
inline void
reset_bits(T& bits) {
  bits = 0;
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Clears exactly one valid bit, preserving the other positions.

  @satisfies PPL-SPEC-000662
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename T>
inline void
reset_bit(T& bits, unsigned int bit) {
  bits &= ~(static_cast<T>(1) << bit);
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Replaces exactly one valid bit with the supplied Boolean value.

  @satisfies PPL-SPEC-000662
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename T>
inline void
set_bit(T& bits, unsigned int bit, bool value) {
  if (value) {
    bits |= static_cast<T>(1) << bit;
  }
  else {
    reset_bit(bits, bit);
  }
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Queries one valid bit without changing the flag word.

  @satisfies PPL-SPEC-000662
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename T>
inline bool
get_bit(const T& bits, unsigned int bit) {
  return (bits & (static_cast<T>(1) << bit)) != 0;
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Replaces a valid field with a fitting unsigned value.

  @satisfies PPL-SPEC-000662
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename T>
inline void
set_bits(T& bits, unsigned int start, unsigned int len, T value) {
  bits &= ~(((static_cast<T>(1) << len) - 1) << start);
  bits |= value << start;
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Returns a valid field as a right-aligned unsigned value.

  @satisfies PPL-SPEC-000662
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename T>
inline T
get_bits(T& bits, unsigned int start, unsigned int len) {
  return (bits >> start) & ((static_cast<T>(1) << len) - 1);
}

} // namespace Interval_NS

using namespace Interval_NS;
using namespace Boundary_NS;


#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Provides stateless policy traits and unsupported property answers,
  including implicit value operations.

  @satisfies PPL-SPEC-000663
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename Policy>
class Interval_Info_Null {
public:
  static constexpr bool may_be_empty = Policy::may_be_empty;
  static constexpr bool may_contain_infinity = Policy::may_contain_infinity;
  static constexpr bool check_inexact = Policy::check_inexact;
  static constexpr bool store_special = false;
  static constexpr bool store_open = false;
  static constexpr bool cache_empty = false;
  static constexpr bool cache_singleton = false;
  /*! \brief
    Constructs a stateless metadata owner.

    @satisfies PPL-SPEC-000663
  */
  constexpr Interval_Info_Null() {
  }
  /*! \brief
    Clearing retains no property state.

    @satisfies PPL-SPEC-000663
  */
  void clear() {
  }
  /*! \brief
    Boundary clearing retains no property state.

    @satisfies PPL-SPEC-000663
  */
  void clear_boundary_properties(Boundary_Type) {
  }

  /*! \brief
    Ignores boundary-property updates.

    @satisfies PPL-SPEC-000663
  */
  template <typename Property>
  void set_boundary_property(Boundary_Type, const Property&, typename Property::Value = Property::default_value) {
  }
  /*! \brief
    Returns the queried property's unsupported value.

    @satisfies PPL-SPEC-000663
  */
  template <typename Property>
  typename Property::Value get_boundary_property(Boundary_Type, const Property&) const {
    return Property::unsupported_value;
  }
  /*! \brief
    Ignores interval-property updates.

    @satisfies PPL-SPEC-000663
  */
  template <typename Property>
  void set_interval_property(const Property&, typename Property::Value = Property::default_value) {
  }
  /*! \brief
    Returns the queried property's unsupported value.

    @satisfies PPL-SPEC-000663
  */
  template <typename Property>
  typename Property::Value get_interval_property(const Property&) const {
    return Property::unsupported_value;
  }

  /*! \brief
    Swaps stateless null owners without changing derived property state.

    @satisfies PPL-SPEC-000663
  */
  void m_swap(Interval_Info_Null& y);

  /*! \brief
    Emits no bytes for null metadata.

    @satisfies PPL-SPEC-000668
  */
  void ascii_dump(std::ostream& s) const;
  /*! \brief
    Consumes no bytes, preserves the null owner and succeeds.

    @satisfies PPL-SPEC-000668
  */
  bool ascii_load(std::istream& s);
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Owns one shared openness value with independent implicit copying and
  assignment.

  @satisfies PPL-SPEC-000664
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename Policy>
class Interval_Info_Null_Open : public Interval_Info_Null<Policy> {
public:
  static constexpr bool store_open = true;
  /*! \brief
    Stores the supplied shared openness Boolean.

    @satisfies PPL-SPEC-000664
  */
  Interval_Info_Null_Open(bool o)
    : open(o) {
  }
  /*! \brief
    Returns shared openness on either side and unsupported status for other
    boundary properties.

    @satisfies PPL-SPEC-000664
  */
  bool get_boundary_property(Boundary_Type,
                             const Boundary_NS::Property& p) const {
    if (p.type == Boundary_NS::Property::OPEN_) {
      return open;
    }
    else {
      return Boundary_NS::Property::unsupported_value;
    }
  }

  /*! \brief
    Writes the shared openness as open or closed.

    @satisfies PPL-SPEC-000668
  */
  void ascii_dump(std::ostream& s) const;
  /*! \brief
    Reloads open or closed and preserves the Boolean on invalid input.

    Recognize exactly open or closed. Rejected or missing tokens preserve
    the old Boolean, although input already consumed is not restored.

    @satisfies PPL-SPEC-000668
  */
  bool ascii_load(std::istream& s);

private:
  //! Shared openness for both endpoints; inherited setters do not change it.
  bool open;
};


#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Defines policy-dependent flag layout in an initialized unsigned word.

  @satisfies PPL-SPEC-000665
  @satisfies PPL-SPEC-000667 Owns the complete word with independent implicit copying and assignment.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename T, typename Policy>
class Interval_Info_Bitset {
public:
  static constexpr bool may_be_empty = Policy::may_be_empty;
  static constexpr bool may_contain_infinity = Policy::may_contain_infinity;
  static constexpr bool check_inexact = Policy::check_inexact;
  static constexpr bool store_special = Policy::store_special;
  static constexpr bool store_open = Policy::store_open;
  static constexpr bool cache_empty = Policy::cache_empty;
  static constexpr bool cache_singleton = Policy::cache_singleton;
  static_assert((Policy::next_bit >= 0)
                && (Policy::next_bit <= std::numeric_limits<T>::digits),
                "interval metadata prefix must fit the unsigned word");
  static constexpr unsigned int lower_special_bit = static_cast<unsigned int>(Policy::next_bit);
  static constexpr unsigned int lower_open_bit
    = lower_special_bit + (store_special ? 1U : 0U);
  static constexpr unsigned int upper_special_bit
    = lower_open_bit + (store_open ? 1U : 0U);
  static constexpr unsigned int upper_open_bit
    = upper_special_bit + (store_special ? 1U : 0U);
  static constexpr unsigned int cardinality_is_bit
    = upper_open_bit + (store_open ? 1U : 0U);
  static constexpr unsigned int cardinality_0_bit
    = cardinality_is_bit + ((cache_empty || cache_singleton) ? 1U : 0U);
  static constexpr unsigned int cardinality_1_bit
    = cardinality_0_bit + (cache_empty ? 1U : 0U);
  static constexpr unsigned int next_bit = cardinality_1_bit + (cache_singleton ? 1U : 0U);
  static_assert(next_bit <= static_cast<unsigned int>(std::numeric_limits<T>::digits),
                "interval metadata layout must fit the unsigned word");

  /*! \brief
    Initializes the complete metadata word to zero.

    @satisfies PPL-SPEC-000665
  */
  Interval_Info_Bitset()
    : bitset() {
    // Boundary/property setters read-modify-write this bitset. Even a dirty
    // temporary needs an initialized word before its first partial update;
    // leaving it uninitialized would read indeterminate flags.
  }

  /*! \brief
    Clears the complete word, including reserved positions.

    @satisfies PPL-SPEC-000665
  */
  void clear() {
    reset_bits(bitset);
  }
  /*! \brief
    Clears the selected side while retaining other endpoint, cache and
    reserved bits.

    @satisfies PPL-SPEC-000666
  */
  void clear_boundary_properties(Boundary_Type t) {
    set_boundary_property(t, SPECIAL, false);
    set_boundary_property(t, OPEN, false);
  }
  /*! \brief
    Updates exactly one supported boundary flag; unsupported flags have no
    effect.

    @satisfies PPL-SPEC-000666
  */
  void set_boundary_property(Boundary_Type t,
                             const Boundary_NS::Property& p,
                             bool value = true) {
    switch (p.type) {
    case Boundary_NS::Property::SPECIAL_:
      if (store_special) {
        if (t == LOWER) {
          set_bit(bitset, lower_special_bit, value);
        }
        else {
          set_bit(bitset, upper_special_bit, value);
        }
      }
      break;
    case Boundary_NS::Property::OPEN_:
      if (store_open) {
        if (t == LOWER) {
          set_bit(bitset, lower_open_bit, value);
        }
        else {
          set_bit(bitset, upper_open_bit, value);
        }
      }
      break;
    default:
      break;
    }
  }
  /*! \brief
    Queries one boundary flag and returns false when unsupported.

    @satisfies PPL-SPEC-000666
  */
  bool get_boundary_property(Boundary_Type t, const Boundary_NS::Property& p) const {
    switch (p.type) {
    case Boundary_NS::Property::SPECIAL_:
      if (!store_special) {
        return false;
      }
      if (t == LOWER) {
        return get_bit(bitset, lower_special_bit);
      }
      return get_bit(bitset, upper_special_bit);
    case Boundary_NS::Property::OPEN_:
      if (!store_open) {
        return false;
      }
      else if (t == LOWER) {
        return get_bit(bitset, lower_open_bit);
      }
      else {
        return get_bit(bitset, upper_open_bit);
      }
    default:
      return false;
    }
  }
  /*! \brief
    Updates exactly one supported cache flag without asserting endpoint
    consistency.

    A setter does not establish or invalidate another cardinality/cache bit.
    The interval owner must keep those claims consistent with its endpoints.

    @satisfies PPL-SPEC-000666
  */
  void set_interval_property(const Interval_NS::Property& p, bool value = true) {
    switch (p.type) {
    case Interval_NS::Property::CARDINALITY_0_:
      if (cache_empty) {
        set_bit(bitset, cardinality_0_bit, value);
      }
      break;
    case Interval_NS::Property::CARDINALITY_1_:
      if (cache_singleton) {
        set_bit(bitset, cardinality_1_bit, value);
      }
      break;
    case Interval_NS::Property::CARDINALITY_IS_:
      if (cache_empty || cache_singleton) {
        set_bit(bitset, cardinality_is_bit, value);
      }
      break;
    default:
      break;
    }
  }
  /*! \brief
    Queries an independently stored cache flag, or false when unsupported.

    @satisfies PPL-SPEC-000666
  */
  bool get_interval_property(Interval_NS::Property p) const {
    switch (p.type) {
    case Interval_NS::Property::CARDINALITY_0_:
      return cache_empty && get_bit(bitset, cardinality_0_bit);
    case Interval_NS::Property::CARDINALITY_1_:
      return cache_singleton && get_bit(bitset, cardinality_1_bit);
    case Interval_NS::Property::CARDINALITY_IS_:
      return (cache_empty || cache_singleton)
        && get_bit(bitset, cardinality_is_bit);
    default:
      return false;
    }
  }

  /*! \brief
    Exchanges complete metadata words, including reserved bits.

    @satisfies PPL-SPEC-000667
  */
  void m_swap(Interval_Info_Bitset& y);

  /*! \brief
    Writes the complete word in hexadecimal and restores formatting flags on
    normal return.

    @satisfies PPL-SPEC-000668
  */
  void ascii_dump(std::ostream& s) const;
  /*! \brief
    Extracts a hexadecimal word, restoring formatting flags on normal
    return.

    Use a noncharacter unsigned word type. Restore formatting flags on
    normal return, even after numeric rejection. A failed extraction may
    change the word; stream exceptions may leave both partial data and
    hexadecimal formatting. Reserved bits are retained and are not a
    rejection reason.

    @satisfies PPL-SPEC-000668
  */
  bool ascii_load(std::istream& s);

protected:
  //! The complete initialized metadata word, including reserved prefix bits.
  T bitset;
};

}

#include "Interval_Info_inlines.hh"

#endif // !defined(PPL_INTERVAL_INFO_DEFS_HH)
