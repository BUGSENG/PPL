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

/*! @satisfies PPL-SPEC-000661 Identifies independent cardinality claims and the known-answer flag. */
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

/*! @satisfies PPL-SPEC-000662 Clears the complete unsigned flag word. */
template <typename T>
inline void
reset_bits(T& bits) {
  bits = 0;
}

/*! @satisfies PPL-SPEC-000662 Clears exactly one valid bit, preserving the other positions. */
template <typename T>
inline void
reset_bit(T& bits, unsigned int bit) {
  bits &= ~(static_cast<T>(1) << bit);
}

/*! @satisfies PPL-SPEC-000662 Replaces exactly one valid bit with the supplied Boolean value. */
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

/*! @satisfies PPL-SPEC-000662 Queries one valid bit without changing the flag word. */
template <typename T>
inline bool
get_bit(const T& bits, unsigned int bit) {
  return (bits & (static_cast<T>(1) << bit)) != 0;
}

/*! @satisfies PPL-SPEC-000662 Replaces a valid field with a fitting unsigned value. */
template <typename T>
inline void
set_bits(T& bits, unsigned int start, unsigned int len, T value) {
  bits &= ~(((static_cast<T>(1) << len) - 1) << start);
  bits |= value << start;
}

/*! @satisfies PPL-SPEC-000662 Returns a valid field as a right-aligned unsigned value. */
template <typename T>
inline T
get_bits(T& bits, unsigned int start, unsigned int len) {
  return (bits >> start) & ((static_cast<T>(1) << len) - 1);
}

} // namespace Interval_NS

using namespace Interval_NS;
using namespace Boundary_NS;


/*! @satisfies PPL-SPEC-000663 Provides stateless policy traits and unsupported property answers, including implicit value operations. */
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
  /*! @satisfies PPL-SPEC-000663 Constructs a stateless metadata owner. */
  constexpr Interval_Info_Null() {
  }
  /*! @satisfies PPL-SPEC-000663 Clearing retains no property state. */
  void clear() {
  }
  /*! @satisfies PPL-SPEC-000663 Boundary clearing retains no property state. */
  void clear_boundary_properties(Boundary_Type) {
  }

  /*! @satisfies PPL-SPEC-000663 Ignores boundary-property updates. */
  template <typename Property>
  void set_boundary_property(Boundary_Type, const Property&, typename Property::Value = Property::default_value) {
  }
  /*! @satisfies PPL-SPEC-000663 Returns the queried property's unsupported value. */
  template <typename Property>
  typename Property::Value get_boundary_property(Boundary_Type, const Property&) const {
    return Property::unsupported_value;
  }
  /*! @satisfies PPL-SPEC-000663 Ignores interval-property updates. */
  template <typename Property>
  void set_interval_property(const Property&, typename Property::Value = Property::default_value) {
  }
  /*! @satisfies PPL-SPEC-000663 Returns the queried property's unsupported value. */
  template <typename Property>
  typename Property::Value get_interval_property(const Property&) const {
    return Property::unsupported_value;
  }

  /*! @satisfies PPL-SPEC-000663 Swaps stateless null owners without changing derived property state. */
  void m_swap(Interval_Info_Null& y);

  /*! @satisfies PPL-SPEC-000668 Emits no bytes for null metadata. */
  void ascii_dump(std::ostream& s) const;
  /*! @satisfies PPL-SPEC-000668 Consumes no bytes, preserves the null owner and succeeds. */
  bool ascii_load(std::istream& s);
};

/*! @satisfies PPL-SPEC-000664 Owns one shared openness value with independent implicit copying and assignment. */
template <typename Policy>
class Interval_Info_Null_Open : public Interval_Info_Null<Policy> {
public:
  static constexpr bool store_open = true;
  /*! @satisfies PPL-SPEC-000664 Stores the supplied shared openness Boolean. */
  Interval_Info_Null_Open(bool o)
    : open(o) {
  }
  /*! @satisfies PPL-SPEC-000664 Returns shared openness on either side and unsupported status for other boundary properties. */
  bool get_boundary_property(Boundary_Type,
                             const Boundary_NS::Property& p) const {
    if (p.type == Boundary_NS::Property::OPEN_) {
      return open;
    }
    else {
      return Boundary_NS::Property::unsupported_value;
    }
  }

  /*! @satisfies PPL-SPEC-000668 Writes the shared openness as open or closed. */
  void ascii_dump(std::ostream& s) const;
  /*! @satisfies PPL-SPEC-000668 Reloads open or closed and preserves the Boolean on invalid input. */
  bool ascii_load(std::istream& s);

private:
  bool open;
};


/*! @satisfies PPL-SPEC-000665 Defines policy-dependent flag layout in an initialized unsigned word.
    @satisfies PPL-SPEC-000667 Owns the complete word with independent implicit copying and assignment.
*/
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

  /*! @satisfies PPL-SPEC-000665 Initializes the complete metadata word to zero. */
  Interval_Info_Bitset()
    : bitset() {
    // Boundary/property setters read-modify-write this bitset. Even a dirty
    // temporary needs an initialized word before its first partial update;
    // leaving it uninitialized would read indeterminate flags.
  }

  /*! @satisfies PPL-SPEC-000665 Clears the complete word, including reserved positions. */
  void clear() {
    reset_bits(bitset);
  }
  /*! @satisfies PPL-SPEC-000666 Clears the selected side while retaining other endpoint, cache and reserved bits. */
  void clear_boundary_properties(Boundary_Type t) {
    set_boundary_property(t, SPECIAL, false);
    set_boundary_property(t, OPEN, false);
  }
  /*! @satisfies PPL-SPEC-000666 Updates exactly one supported boundary flag; unsupported flags have no effect. */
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
  /*! @satisfies PPL-SPEC-000666 Queries one boundary flag and returns false when unsupported. */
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
  /*! @satisfies PPL-SPEC-000666 Updates exactly one supported cache flag without asserting endpoint consistency. */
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
  /*! @satisfies PPL-SPEC-000666 Queries an independently stored cache flag, or false when unsupported. */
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

  /*! @satisfies PPL-SPEC-000667 Exchanges complete metadata words, including reserved bits. */
  void m_swap(Interval_Info_Bitset& y);

  /*! @satisfies PPL-SPEC-000668 Writes the complete word in hexadecimal and restores formatting flags on normal return. */
  void ascii_dump(std::ostream& s) const;
  /*! @satisfies PPL-SPEC-000668 Extracts a hexadecimal word, restoring formatting flags on normal return. */
  bool ascii_load(std::istream& s);

protected:
  T bitset;
};

}

#include "Interval_Info_inlines.hh"

#endif // !defined(PPL_INTERVAL_INFO_DEFS_HH)
