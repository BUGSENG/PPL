/* Internal interval metadata and independent flag-word contracts.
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

#include "ppl-config.h"
#include "Rational_Interval.hh"
#include <algorithm>
#include <array>
#include <cstring>
#include <iostream>
#include <limits>
#include <new>
#include <sstream>
#include <stdexcept>
#include <streambuf>
#include <type_traits>
#include <utility>
#include <vector>

using namespace Parma_Polyhedra_Library;
namespace NB = Parma_Polyhedra_Library::Boundary_NS;
namespace NI = Parma_Polyhedra_Library::Interval_NS;

namespace {

/*!
  @verifies PPL-SPEC-000667
  @verifies PPL-SPEC-000668
*/
template <unsigned mask, unsigned prefix = 2>
struct Policy {
  static constexpr bool may_be_empty = (mask & 1U) != 0;
  static constexpr bool may_contain_infinity = (mask & 2U) != 0;
  static constexpr bool check_inexact = (mask & 4U) != 0;
  static constexpr bool store_special = (mask & 1U) != 0;
  static constexpr bool store_open = (mask & 2U) != 0;
  static constexpr bool cache_empty = (mask & 4U) != 0;
  static constexpr bool cache_singleton = (mask & 8U) != 0;
  static constexpr int next_bit = prefix;
};

/*!
  @verifies PPL-SPEC-000667
  @verifies PPL-SPEC-000668
*/
template <typename T, typename P>
struct Info : Interval_Info_Bitset<T, P> {
  /*!
    @verifies PPL-SPEC-000667
    @verifies PPL-SPEC-000668
  */
  constexpr T
  word() const {
    return this->bitset;
  }

  /*!
    @verifies PPL-SPEC-000667
    @verifies PPL-SPEC-000668
  */
  constexpr void
  word(T value) {
    this->bitset = value;
  }
};

/*! @verifies PPL-SPEC-000661 Checks named keys, side encodings and
 * strict-direction selection without FPU setup. */
constexpr bool
keys_and_bound_directions() {
  static_assert(std::is_same<NB::Property::Value, bool>::value);
  static_assert(std::is_same<NI::Property::Value, bool>::value);
  for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
    const Rounding_Dir expected = side == NB::LOWER ? ROUND_DOWN : ROUND_UP;
    if (NB::round_dir_check(side) != expected ||
        NB::round_dir_check(side, false) != expected ||
        NB::round_dir_check(side, true) !=
          (expected | ROUND_STRICT_RELATION)) {
      return false;
    }
  }
  return NB::SPECIAL.type == NB::Property::SPECIAL_ &&
         NB::OPEN.type == NB::Property::OPEN_ &&
         NI::CARDINALITY_0.type == NI::Property::CARDINALITY_0_ &&
         NI::CARDINALITY_1.type == NI::Property::CARDINALITY_1_ &&
         NI::CARDINALITY_IS.type == NI::Property::CARDINALITY_IS_ &&
         NB::Property::default_value && !NB::Property::unsupported_value &&
         NI::Property::default_value && !NI::Property::unsupported_value;
}

/*!
  @verifies PPL-SPEC-000662
  @verifies PPL-SPEC-000665
  @verifies PPL-SPEC-000666
*/
template <typename T>
bool
word_matches(T value, const std::vector<bool>& expected) {
  for (unsigned i = 0; i != expected.size(); ++i) {
    if (((value >> i) % T(2) != 0) != expected[i]) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000662
*/
template <typename T>
bool
word_operations() {
  constexpr unsigned width = std::numeric_limits<T>::digits;
  for (T entry : {T(0), std::numeric_limits<T>::max(), T(0xA5A5U)}) {
    std::vector<bool> original(width);
    for (unsigned i = 0; i != width; ++i) {
      original[i] = (entry >> i) % T(2) != 0;
    }
    T cleared = entry;
    NI::reset_bits(cleared);
    if (cleared != 0) {
      return false;
    }
    for (unsigned bit = 0; bit != width; ++bit) {
      for (bool value : {false, true}) {
        T actual = entry;
        auto expected = original;
        expected[bit] = value;
        NI::set_bit(actual, bit, value);
        if (!word_matches(actual, expected) ||
            NI::get_bit(actual, bit) != value) {
          return false;
        }
        NI::reset_bit(actual, bit);
        expected[bit] = false;
        if (!word_matches(actual, expected)) {
          return false;
        }
      }
    }
    for (unsigned first = 0; first != width; ++first) {
      for (unsigned length = 0; length < width && first + length <= width;
           ++length) {
        const T maximum = length == 0 ? T(0) : T((T(1) << length) - 1);
        for (T value : {T(0), maximum, T(T(0xA5U) & maximum)}) {
          T actual = entry;
          auto expected = original;
          for (unsigned i = 0; i != length; ++i) {
            expected[first + i] = (value >> i) % T(2) != 0;
          }
          NI::set_bits(actual, first, length, value);
          const T before = actual;
          if (!word_matches(actual, expected) ||
              NI::get_bits(actual, first, length) != value ||
              actual != before) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000662 Checks compile-time updates at all word widths,
    including the highest bit and zero-length fields.
*/
template <typename T>
constexpr bool
constant_flag_words() {
  constexpr unsigned width = std::numeric_limits<T>::digits;
  T word = 0;
  for (unsigned bit = 0; bit != width; ++bit) {
    NI::set_bit(word, bit, true);
    if (!NI::get_bit(word, bit)) return false;
  }
  if (word != std::numeric_limits<T>::max()) return false;
  for (unsigned bit = 0; bit != width; ++bit) {
    NI::reset_bit(word, bit);
    if (NI::get_bit(word, bit)) return false;
  }
  NI::set_bits(word, width - 3, 3, T(5));
  if (NI::get_bits(word, width - 3, 3) != T(5) ||
      word != T(T(5) << (width - 3))) return false;
  const T saved = word;
  NI::set_bits(word, width - 1, 0, T(0));
  if (NI::get_bits(word, width - 1, 0) != 0 || word != saved) return false;
  NI::reset_bits(word);
  return word == 0;
}

static_assert(keys_and_bound_directions());
static_assert(constant_flag_words<unsigned char>());
static_assert(constant_flag_words<unsigned>());
static_assert(constant_flag_words<unsigned long long>());

/*! @verifies PPL-SPEC-000662 Checks independent Boolean-array single/field
 * oracles across complete word widths. */
bool
bounded_flag_words() {
  return word_operations<unsigned char>() && word_operations<unsigned>() &&
         word_operations<unsigned long long>();
}

/*!
  \brief Metadata carrier for exact property and record controls.
  @verifies PPL-SPEC-000665
  @verifies PPL-SPEC-000666
  @verifies PPL-SPEC-000667
  @verifies PPL-SPEC-000668
*/
struct Other_Property {
  using Value = unsigned;
  static constexpr Value default_value = 3;
  static constexpr Value unsupported_value = 7;
};

/*! @verifies PPL-SPEC-000663 Checks stateless setters, trait propagation,
   unsupported values and copies/swaps.
    @verifies PPL-SPEC-000664 Checks both shared-open values, independent
   copies and inherited null-base operations.
*/
bool
null_and_shared_open_views() {
  using P = Policy<7>;
  Interval_Info_Null<P> empty, other;
  const Other_Property property;
  empty.set_interval_property(property);
  empty.set_boundary_property(NB::LOWER, property);
  empty.set_boundary_property(NB::UPPER, NB::OPEN);
  empty.clear();
  empty.clear_boundary_properties(NB::LOWER);
  empty.m_swap(other);
  swap(empty, other);
  swap(empty, empty);
  if (empty.get_interval_property(property) != 7 ||
      empty.get_boundary_property(NB::UPPER, property) != 7 ||
      empty.get_boundary_property(NB::LOWER, NB::OPEN) ||
      empty.store_special || empty.store_open || empty.cache_empty ||
      !empty.may_be_empty || !empty.may_contain_infinity ||
      !empty.check_inexact) {
    return false;
  }
  for (bool open : {false, true}) {
    Interval_Info_Null_Open<P> view(open), copy(view), opposite(!open);
    view.clear();
    view.clear_boundary_properties(NB::LOWER);
    view.set_boundary_property(NB::UPPER, NB::OPEN, !open);
    view.set_interval_property(NI::CARDINALITY_1);
    view.m_swap(opposite);
    for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
      if (!view.store_open ||
          view.get_boundary_property(side, NB::OPEN) != open ||
          view.get_boundary_property(side, NB::SPECIAL) ||
          view.get_interval_property(NI::CARDINALITY_1)) {
        return false;
      }
    }
    opposite = copy;
    std::istringstream input(open ? "closed" : "open");
    if (!view.ascii_load(input) ||
        view.get_boundary_property(NB::LOWER, NB::OPEN) == open ||
        copy.get_boundary_property(NB::LOWER, NB::OPEN) != open ||
        opposite.get_boundary_property(NB::LOWER, NB::OPEN) != open) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000665
  @verifies PPL-SPEC-000666
*/
template <unsigned mask, unsigned prefix>
bool
metadata_policy() {
  using P = Policy<mask, prefix>;
  using I = Info<unsigned, P>;
  alignas(I) unsigned char storage[sizeof(I)];
  std::memset(storage, 0xA5, sizeof(storage));
  I* placed = new (storage) I;
  if (placed->word() != 0) {
    placed->~I();
    return false;
  }
  placed->~I();
  unsigned next = prefix;
  const unsigned ls = next;
  if (P::store_special) {
    ++next;
  }
  const unsigned lo = next;
  if (P::store_open) {
    ++next;
  }
  const unsigned us = next;
  if (P::store_special) {
    ++next;
  }
  const unsigned uo = next;
  if (P::store_open) {
    ++next;
  }
  const unsigned known = next;
  if (P::cache_empty || P::cache_singleton) {
    ++next;
  }
  const unsigned zero = next;
  if (P::cache_empty) {
    ++next;
  }
  const unsigned one = next;
  if (P::cache_singleton) {
    ++next;
  }
  if (I::lower_special_bit != ls || I::lower_open_bit != lo ||
      I::upper_special_bit != us || I::upper_open_bit != uo ||
      I::cardinality_is_bit != known || I::cardinality_0_bit != zero ||
      I::cardinality_1_bit != one || I::next_bit != next ||
      I::may_be_empty != P::may_be_empty ||
      I::may_contain_infinity != P::may_contain_infinity ||
      I::check_inexact != P::check_inexact) {
    return false;
  }
  const std::array<unsigned, 7> positions{{ls, lo, us, uo, zero, one, known}};
  const std::array<bool, 7> supported{{P::store_special, P::store_open,
                                       P::store_special, P::store_open,
                                       P::cache_empty, P::cache_singleton,
                                       P::cache_empty || P::cache_singleton}};
  const unsigned reserved = (1U << prefix) - 1;
  for (unsigned entry = 0; entry != 128; ++entry) {
    I info;
    info.word(reserved);
    std::array<bool, 7> model{};
    for (unsigned k = 0; k != 7; ++k) {
      const bool value = (entry / (1U << k)) % 2 != 0;
      if (k < 4) {
        info.set_boundary_property(k < 2 ? NB::LOWER : NB::UPPER,
                                   k % 2 == 0 ? NB::SPECIAL : NB::OPEN,
                                   value);
      } else {
        info.set_interval_property(k == 4   ? NI::CARDINALITY_0
                                   : k == 5 ? NI::CARDINALITY_1
                                            : NI::CARDINALITY_IS,
                                   value);
      }
      model[k] = supported[k] && value;
    }
    unsigned expected = reserved;
    for (unsigned k = 0; k != 7; ++k) {
      const bool actual =
        k < 4
          ? info.get_boundary_property(k < 2 ? NB::LOWER : NB::UPPER,
                                       k % 2 == 0 ? NB::SPECIAL : NB::OPEN)
          : info.get_interval_property(k == 4   ? NI::CARDINALITY_0
                                       : k == 5 ? NI::CARDINALITY_1
                                                : NI::CARDINALITY_IS);
      if (actual != model[k]) {
        return false;
      }
      if (model[k]) {
        expected += 1U << positions[k];
      }
    }
    if (info.word() != expected) {
      return false;
    }
    for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
      I changed(info);
      changed.clear_boundary_properties(side);
      unsigned cleared = expected;
      for (unsigned k = side == NB::LOWER ? 0 : 2;
           k != (side == NB::LOWER ? 2U : 4U); ++k) {
        if (supported[k]) {
          cleared &= ~(1U << positions[k]);
        }
      }
      if (changed.word() != cleared) {
        return false;
      }
    }
    info.clear();
    if (info.word() != 0) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000665
  @verifies PPL-SPEC-000666
*/
template <unsigned mask>
bool
all_policies() {
  if (!metadata_policy<mask, 0>() || !metadata_policy<mask, 2>()) {
    return false;
  }
  if constexpr (mask != 0) {
    return all_policies<mask - 1>();
  }
  return true;
}

/*! @verifies PPL-SPEC-000663 Checks constant null metadata operations.
    @verifies PPL-SPEC-000664 Checks constant shared-open properties.
    @verifies PPL-SPEC-000665 Checks cleared constant construction.
    @verifies PPL-SPEC-000666 Checks supported and unsupported constant flags.
    @verifies PPL-SPEC-000667 Checks constant copying and complete-word swaps.
*/
template <unsigned mask>
constexpr bool
constant_metadata() {
  using P = Policy<mask>;
  using I = Info<unsigned, P>;
  I first, second;
  if (first.word() != 0) return false;
  first.word(3U); // Reserved prefix bits must survive property changes.
  first.set_boundary_property(NB::LOWER, NB::SPECIAL);
  first.set_boundary_property(NB::UPPER, NB::OPEN);
  first.set_interval_property(NI::CARDINALITY_0);
  first.set_interval_property(NI::CARDINALITY_1);
  first.set_interval_property(NI::CARDINALITY_IS);
  if (first.get_boundary_property(NB::LOWER, NB::SPECIAL) != P::store_special ||
      first.get_boundary_property(NB::UPPER, NB::OPEN) != P::store_open ||
      first.get_interval_property(NI::CARDINALITY_0) != P::cache_empty ||
      first.get_interval_property(NI::CARDINALITY_1) != P::cache_singleton ||
      first.get_interval_property(NI::CARDINALITY_IS) !=
        (P::cache_empty || P::cache_singleton)) return false;
  const I copy(first);
  const unsigned saved = copy.word();
  first.m_swap(second);
  if (first.word() != 0 || second.word() != copy.word()) return false;
  swap(first, second);
  swap(first, first);
  first.clear_boundary_properties(NB::LOWER);
  first.clear_boundary_properties(NB::UPPER);
  if (first.get_boundary_property(NB::LOWER, NB::SPECIAL) ||
      first.get_boundary_property(NB::UPPER, NB::OPEN) ||
      (first.word() & 3U) != 3U) return false;
  first.clear();
  if (first.word() != 0 || copy.word() != saved || second.word() != 0)
    return false;
  Interval_Info_Null<P> empty, other;
  empty.set_boundary_property(NB::LOWER, NB::OPEN);
  empty.set_interval_property(NI::CARDINALITY_0);
  empty.clear_boundary_properties(NB::LOWER);
  empty.clear();
  empty.m_swap(other);
  swap(empty, other);
  if (empty.get_boundary_property(NB::LOWER, NB::OPEN) ||
      empty.get_interval_property(NI::CARDINALITY_0)) return false;
  const Interval_Info_Null_Open<P> open(true), closed(false);
  if (!open.get_boundary_property(NB::LOWER, NB::OPEN) ||
      closed.get_boundary_property(NB::UPPER, NB::OPEN) ||
      open.get_boundary_property(NB::LOWER, NB::SPECIAL)) return false;
  if constexpr (mask != 0) return constant_metadata<mask - 1>();
  return true;
}

static_assert(constant_metadata<15>());

/*! @verifies PPL-SPEC-000665 Checks initialized placement storage, policy
   layout and complete clearing.
    @verifies PPL-SPEC-000666 Checks every flag state across all store/cache
   policies with independent Boolean models.
*/
bool
independent_metadata_flags() {
  return all_policies<15>();
}

/*!
  @verifies PPL-SPEC-000662
  @verifies PPL-SPEC-000665
  @verifies PPL-SPEC-000666
*/
template <typename T>
bool
highest_metadata_layout() {
  constexpr unsigned width = std::numeric_limits<T>::digits;
  constexpr unsigned prefix = width - 7;
  using I = Info<T, Policy<15, prefix>>;
  const NI::Property unsupported(static_cast<NI::Property::Type>(3));
  static_assert(I::next_bit == width);
  static_assert(I::cardinality_1_bit == width - 1);
  const std::array<unsigned, 7> positions{{prefix, prefix + 1, prefix + 2,
                                           prefix + 3, prefix + 5, prefix + 6,
                                           prefix + 4}};
  std::vector<bool> reserved(width);
  T initial = 0;
  for (unsigned bit = 0; bit != prefix; ++bit) {
    reserved[bit] = (bit % 2) == 0;
    if (reserved[bit]) {
      initial |= T(1) << bit;
    }
  }
  for (unsigned state = 0; state != 128; ++state) {
    I info;
    info.word(initial);
    auto expected = reserved;
    for (unsigned k = 0; k != 7; ++k) {
      const bool value = (state / (1U << k)) % 2 != 0;
      expected[positions[k]] = value;
      if (k < 4) {
        info.set_boundary_property(k < 2 ? NB::LOWER : NB::UPPER,
                                   k % 2 == 0 ? NB::SPECIAL : NB::OPEN,
                                   value);
      } else {
        info.set_interval_property(k == 4   ? NI::CARDINALITY_0
                                   : k == 5 ? NI::CARDINALITY_1
                                            : NI::CARDINALITY_IS,
                                   value);
      }
    }
    if (!word_matches(info.word(), expected)) {
      return false;
    }
    for (bool value : {false, true}) {
      info.set_interval_property(unsupported, value);
      if (info.get_interval_property(unsupported) ||
          !word_matches(info.word(), expected)) {
        return false;
      }
    }
    for (unsigned k = 0; k != 7; ++k) {
      const bool value =
        k < 4
          ? info.get_boundary_property(k < 2 ? NB::LOWER : NB::UPPER,
                                       k % 2 == 0 ? NB::SPECIAL : NB::OPEN)
          : info.get_interval_property(k == 4   ? NI::CARDINALITY_0
                                       : k == 5 ? NI::CARDINALITY_1
                                                : NI::CARDINALITY_IS);
      if (value != expected[positions[k]]) {
        return false;
      }
    }
    for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
      I copy(info);
      copy.clear_boundary_properties(side);
      auto cleared = expected;
      const unsigned first = side == NB::LOWER ? 0 : 2;
      cleared[positions[first]] = cleared[positions[first + 1]] = false;
      if (!word_matches(copy.word(), cleared)) {
        return false;
      }
    }
    info.clear();
    if (info.word() != 0) {
      return false;
    }
  }
  using Disabled = Info<T, Policy<0, width>>;
  static_assert(Disabled::lower_special_bit == width);
  static_assert(Disabled::upper_open_bit == width);
  static_assert(Disabled::cardinality_is_bit == width);
  static_assert(Disabled::next_bit == width);
  Disabled disabled;
  if (disabled.word() != 0) {
    return false;
  }
  disabled.word(std::numeric_limits<T>::max());
  for (bool value : {false, true}) {
    for (NB::Boundary_Type side : {NB::LOWER, NB::UPPER}) {
      for (const auto property : {NB::SPECIAL, NB::OPEN}) {
        disabled.set_boundary_property(side, property, value);
        if (disabled.get_boundary_property(side, property)) {
          return false;
        }
      }
      disabled.clear_boundary_properties(side);
    }
    for (const auto property :
         {NI::CARDINALITY_0, NI::CARDINALITY_1, NI::CARDINALITY_IS}) {
      disabled.set_interval_property(property, value);
      if (disabled.get_interval_property(property)) {
        return false;
      }
    }
    disabled.set_interval_property(unsupported, value);
    if (disabled.get_interval_property(unsupported)) {
      return false;
    }
    if (disabled.word() != std::numeric_limits<T>::max()) {
      return false;
    }
  }
  disabled.clear();
  return disabled.word() == 0;
}

/*! @verifies PPL-SPEC-000662 Checks the largest admitted single-bit shifts.
    @verifies PPL-SPEC-000665 Checks exact-fit layouts at the highest word bit
   and zero-bit layouts at the word end.
    @verifies PPL-SPEC-000666 Checks complete flag states, unsupported
   interval keys and untouched reserved bits across narrow and wide exact-fit
   layouts. */
bool
metadata_at_word_boundaries() {
  return highest_metadata_layout<unsigned char>() &&
         highest_metadata_layout<unsigned>() &&
         highest_metadata_layout<unsigned long long>();
}

/*! @verifies PPL-SPEC-000667 Checks complete-word independent copies, source
 * lifetime, assignments and every swap form. */
bool
metadata_ownership() {
  using I = Info<unsigned long long, Policy<15>>;
  I original;
  original.word(0xA5A55A5AULL);
  I copy(original), assigned;
  I& same = assigned;
  if (&(assigned = original) != &assigned ||
      &(assigned = same) != &assigned) {
    return false;
  }
  original.clear();
  if (copy.word() != 0xA5A55A5AULL || assigned.word() != copy.word()) {
    return false;
  }
  I survivor;
  {
    I local(copy);
    survivor = local;
  }
  I other;
  other.word(0x12345678ULL);
  copy.m_swap(other);
  if (copy.word() != 0x12345678ULL || other.word() != survivor.word()) {
    return false;
  }
  using Base = Interval_Info_Bitset<unsigned long long, Policy<15>>;
  Base& x = copy;
  Base& y = other;
  swap(x, y);
  swap(x, x);
  return copy.word() == survivor.word() && other.word() == 0x12345678ULL;
}

/*! @verifies PPL-SPEC-000665 Checks the rational-interval policy’s
   zero-initialized metadata.
    @verifies PPL-SPEC-000666 Checks independent rational-interval flags and
   clearing.
*/
bool
interval_info_flags_are_independent_and_clearable() {
  Rational_Interval_Info info;
  using namespace Boundary_NS;
  using namespace Interval_NS;
  for (Boundary_Type side : {LOWER, UPPER}) {
    if (info.get_boundary_property(side, SPECIAL) ||
        info.get_boundary_property(side, OPEN)) {
      return false;
    }
  }
  if (info.get_interval_property(CARDINALITY_IS) ||
      info.get_interval_property(CARDINALITY_0) ||
      info.get_interval_property(CARDINALITY_1)) {
    return false;
  }
  info.set_boundary_property(LOWER, OPEN);
  info.set_interval_property(CARDINALITY_IS);
  info.set_interval_property(CARDINALITY_1);
  if (!info.get_boundary_property(LOWER, OPEN) ||
      info.get_boundary_property(UPPER, OPEN) ||
      info.get_boundary_property(LOWER, SPECIAL) ||
      info.get_interval_property(CARDINALITY_0)) {
    return false;
  }
  info.clear_boundary_properties(LOWER);
  if (info.get_boundary_property(LOWER, OPEN) ||
      !info.get_interval_property(CARDINALITY_1)) {
    return false;
  }
  info.clear();
  return !info.get_interval_property(CARDINALITY_IS) &&
         !info.get_interval_property(CARDINALITY_1);
}

/*!
  @verifies PPL-SPEC-000668
*/
struct Buffer_Error {};

/*!
  @verifies PPL-SPEC-000668
*/
class Reject_Output : public std::streambuf {
  /*! \brief
    Reject bulk output without inspecting the ignored buffer and count.

    \return
    Zero accepted bytes.

    @verifies PPL-SPEC-000668
  */
  std::streamsize
  xsputn(const char*, std::streamsize) override {
    return 0;
  }

  /*! \brief
    Reject single-character output without consuming its ignored input.

    \return
    EOF, indicating output refusal.

    @verifies PPL-SPEC-000668
  */
  int_type
  overflow(int_type) override {
    return traits_type::eof();
  }
};

/*!
  @verifies PPL-SPEC-000668
*/
class Throw_Input : public std::streambuf {
  /*! \brief
    Inject the interval-output test input-delivery failure.

    \return
    No character is returned normally.

    \exception Buffer_Error
    This input callback is invoked.

    @verifies PPL-SPEC-000668
  */
  int_type
  underflow() override {
    throw Buffer_Error();
  }
};

/*! @verifies PPL-SPEC-000668 Checks all three text formats, complete words,
 * delimiters, invalid input and normal-return/exception stream states. */
bool
metadata_text() {
  using P = Policy<15>;
  Interval_Info_Null<P> null;
  std::ostringstream empty;
  null.ascii_dump(empty);
  std::istringstream untouched("next");
  if (!empty.str().empty() || !null.ascii_load(untouched) ||
      untouched.tellg() != 0) {
    return false;
  }
  for (bool open : {false, true}) {
    Interval_Info_Null_Open<P> info(open);
    std::ostringstream text;
    info.ascii_dump(text);
    if (text.str() != (open ? "open" : "closed")) {
      return false;
    }
    const std::string token = open ? "open" : "closed";
    for (const auto adjustment :
         {std::ios::left, std::ios::right, std::ios::internal}) {
      std::ostringstream padded;
      padded.setf(adjustment, std::ios::adjustfield);
      padded.fill('#');
      padded.width(9);
      const auto flags = padded.flags();
      info.ascii_dump(padded);
      const std::string padding(9 - token.size(), '#');
      const std::string expected =
        adjustment == std::ios::left ? token + padding : padding + token;
      if (padded.str() != expected || padded.width() != 0 ||
          padded.fill() != '#' || padded.flags() != flags ||
          info.get_boundary_property(NB::LOWER, NB::OPEN) != open) {
        return false;
      }
    }
    Interval_Info_Null_Open<P> width_limited(open);
    std::istringstream partial("open tail");
    partial.width(2);
    if (width_limited.ascii_load(partial) || partial.width() != 0 ||
        width_limited.get_boundary_property(NB::LOWER, NB::OPEN) != open) {
      return false;
    }
    std::string remainder;
    partial >> remainder;
    if (remainder != "en") {
      return false;
    }
    std::istringstream bounded("closed! tail");
    bounded.width(6);
    if (!width_limited.ascii_load(bounded) || bounded.width() != 0 ||
        width_limited.get_boundary_property(NB::UPPER, NB::OPEN) ||
        bounded.peek() != '!') {
      return false;
    }
    Interval_Info_Null_Open<P> unskipped(open);
    std::istringstream leading(" open");
    leading >> std::noskipws;
    const auto unskipped_flags = leading.flags();
    if (unskipped.ascii_load(leading) || !leading.fail() ||
        leading.flags() != unskipped_flags ||
        unskipped.get_boundary_property(NB::LOWER, NB::OPEN) != open) {
      return false;
    }
    leading.clear();
    if (leading.peek() != ' ') {
      return false;
    }
    std::istringstream no_space("closed next");
    no_space >> std::noskipws;
    if (!unskipped.ascii_load(no_space) ||
        unskipped.get_boundary_property(NB::UPPER, NB::OPEN) ||
        no_space.peek() != ' ') {
      return false;
    }
    std::istringstream skipped(" open next");
    if (!unskipped.ascii_load(skipped) ||
        !unskipped.get_boundary_property(NB::LOWER, NB::OPEN) ||
        skipped.peek() != ' ') {
      return false;
    }

    for (const std::string invalid_token : {"wrong", ""}) {
      std::istringstream bad(invalid_token);
      if (info.ascii_load(bad) ||
          info.get_boundary_property(NB::LOWER, NB::OPEN) != open) {
        return false;
      }
    }
    std::istringstream valid(open ? "closed next" : "open next");
    if (!info.ascii_load(valid) ||
        info.get_boundary_property(NB::UPPER, NB::OPEN) == open) {
      return false;
    }
    std::string next;
    valid >> next;
    if (next != "next") {
      return false;
    }
  }
  using I = Info<unsigned long long, P>;
  I info;
  info.word(0xA5A55A5AULL);
  std::ostringstream out;
  out << std::dec;
  const auto flags = out.flags();
  info.ascii_dump(out);
  if (out.str() != "a5a55a5a" || out.flags() != flags) {
    return false;
  }
  I restored;
  std::istringstream in(out.str() + " next");
  in >> std::dec;
  const auto input_flags = in.flags();
  if (!restored.ascii_load(in) || restored.word() != info.word() ||
      in.flags() != input_flags) {
    return false;
  }
  std::string next;
  in >> next;
  if (next != "next") {
    return false;
  }
  for (const std::string token :
       {"nothex", "", "ffffffffffffffffffffffffffffffff"}) {
    std::istringstream bad(token);
    bad >> std::dec;
    const auto previous = bad.flags();
    if (restored.ascii_load(bad) || bad.flags() != previous) {
      return false;
    }
  }
  Reject_Output buffer;
  std::ostream failed(&buffer);
  const auto previous = failed.flags();
  info.ascii_dump(failed);
  if (!failed.bad() || failed.flags() != previous ||
      info.word() != 0xA5A55A5AULL) {
    return false;
  }
  failed.clear();
  failed.exceptions(std::ios::badbit);
  bool caught = false;
  try {
    info.ascii_dump(failed);
  } catch (const std::ios_base::failure&) {
    caught = true;
  }
  if (!caught || !failed.bad() || info.word() != 0xA5A55A5AULL) {
    return false;
  }
  Throw_Input input_buffer;
  std::istream throwing(&input_buffer);
  throwing >> std::noskipws;
  throwing.exceptions(std::ios::badbit);
  caught = false;
  try {
    restored.ascii_load(throwing);
  } catch (const Buffer_Error&) {
    caught = true;
  }
  return caught && throwing.bad();
}

} // namespace

/*!
  \brief Run the intervalinfospec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000665
  @verifies PPL-SPEC-000666
  @verifies PPL-SPEC-000667
  @verifies PPL-SPEC-000668
*/
int
main() {
#define RUN_CASE(name)                                                       \
  do {                                                                       \
    if (!name()) {                                                           \
      std::cerr << #name << " failed\n";                                     \
      return 1;                                                              \
    }                                                                        \
  } while (false)
  RUN_CASE(keys_and_bound_directions);
  RUN_CASE(bounded_flag_words);
  RUN_CASE(null_and_shared_open_views);
  RUN_CASE(independent_metadata_flags);
  RUN_CASE(metadata_at_word_boundaries);
  RUN_CASE(metadata_ownership);
  RUN_CASE(interval_info_flags_are_independent_and_clearable);
  RUN_CASE(metadata_text);
#undef RUN_CASE
  return 0;
}
