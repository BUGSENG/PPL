/* Test bulk bit prefixes and preservation of higher bits.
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
#include <climits>
#include <algorithm>
#include <array>
#include <limits>
#include <vector>

namespace {

/*! @verifies PPL-SPEC-000444 Checks prefix and high bits. */
bool
prefix_and_high_bits() {
  const unsigned long limb = GMP_NUMB_BITS;
  for (unsigned long k : {0UL, 1UL, limb - 1, limb, limb + 1, 2 * limb - 1,
                          2 * limb, 2 * limb + 1, 4097UL}) {
    Bit_Row actual, expected;
    for (unsigned long high : {k, k + 1, k + limb, k + 2 * limb + 3}) {
      actual.set(high);
      expected.set(high);
    }
    actual.set_until(k);
    for (unsigned long bit = 0; bit < k; ++bit) {
      expected.set(bit);
    }
    if (actual != expected || !actual[k] || !actual[k + 2 * limb + 3]) {
      return false;
    }
    actual.set_until(k);
    if (actual != expected) {
      return false;
    }
  }
  Bit_Row row;
  row.set_until(0);
  return row.first() == ULONG_MAX;
}

/*! @verifies PPL-SPEC-000444 Checks repeated growth. */
bool
repeated_growth() {
  Bit_Row actual, expected;
  for (unsigned long k = 1; k <= 1025; k += 7) {
    actual.set_until(k);
    for (unsigned long bit = 0; bit < k; ++bit) {
      expected.set(bit);
    }
    if (actual != expected || actual[k]) {
      return false;
    }
  }
  actual.clear_from(17);
  expected.clear_from(17);
  actual.set_until(3);
  return actual == expected;
}

/*! @verifies PPL-SPEC-000446 Checks empty prev after positive position. */
bool
empty_prev_after_positive_position() {
  Bit_Row row;
  // The set is empty, so no bit can occur before a positive position.
  nout << "empty prev(1): before call" << std::endl;
  const unsigned long result = row.prev(1);
  nout << "empty prev(1): after call" << std::endl;
  return result == ULONG_MAX;
}

/*! @verifies PPL-SPEC-000446 Checks populated prev at limb boundaries. */
bool
populated_prev_at_limb_boundaries() {
  const unsigned long limb = GMP_NUMB_BITS;
  Bit_Row row;
  row.set(0);
  row.set(limb);
  row.set(2 * limb);
  // The exact set is {0, limb, 2*limb}; prev means strict predecessor.
  return row.prev(0) == ULONG_MAX && row.prev(1) == 0 &&
         row.prev(limb) == 0 && row.prev(limb + 1) == limb &&
         row.prev(2 * limb) == limb && row.prev(2 * limb + 1) == 2 * limb;
}

/*! @verifies PPL-SPEC-000446 Checks next after maximum position. */
bool
next_after_maximum_position() {
  Bit_Row row;
  row.set(0);
  // No unsigned-long bit index is strictly greater than ULONG_MAX.
  // This tests the documented argument domain, rather than an internal
  // enumeration convention that stops before calling next on a sentinel.
  nout << "next(ULONG_MAX): before call" << std::endl;
  const unsigned long result = row.next(ULONG_MAX);
  nout << "next(ULONG_MAX): after call" << std::endl;
  return result == ULONG_MAX;
}

/*! @verifies PPL-SPEC-000446 Checks queries near maximum position. */
bool
queries_near_maximum_position() {
  const unsigned long limb = GMP_NUMB_BITS;
  Bit_Row row;
  row.set(0);
  row.set(limb);
  row.set(2 * limb);
  const Bit_Row empty;
  // Every query is greater than the largest element of the exact set
  // {0, limb, 2*limb}; none needs a large backing allocation.
  for (unsigned long position : {ULONG_MAX - 1, ULONG_MAX - 2,
                                 ULONG_MAX - limb, ULONG_MAX - 2 * limb}) {
    if (row.next(position) != ULONG_MAX || row.prev(position) != 2 * limb ||
        empty.next(position) != ULONG_MAX ||
        empty.prev(position) != ULONG_MAX) {
      return false;
    }
  }
  // Both queries are const: the three-element set must remain intact.
  return row.OK() && empty.OK() && row.first() == 0 && row.next(0) == limb &&
         row.next(limb) == 2 * limb && row.next(2 * limb) == ULONG_MAX;
}

/*!
  @verifies PPL-SPEC-000443
  @verifies PPL-SPEC-000444
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000446
  @verifies PPL-SPEC-000447
  @verifies PPL-SPEC-000448
  @verifies PPL-SPEC-000449
*/
const std::array<unsigned long, 4> positions = {
  {0, GMP_NUMB_BITS - 1, GMP_NUMB_BITS, 2 * GMP_NUMB_BITS + 7}};

/*!
  @verifies PPL-SPEC-000443
  @verifies PPL-SPEC-000444
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000446
  @verifies PPL-SPEC-000447
  @verifies PPL-SPEC-000448
  @verifies PPL-SPEC-000449
*/
Bit_Row
make_mask(unsigned mask) {
  Bit_Row row;
  for (unsigned i = 0; i != positions.size(); ++i) {
    if ((mask & (1U << i)) != 0) {
      row.set(positions[i]);
    }
  }
  return row;
}

/*! @verifies PPL-SPEC-000445 Checks bit row boolean algebra across limbs. */
bool
bit_row_boolean_algebra_across_limbs() {
  for (unsigned x = 0; x != 16; ++x) {
    const Bit_Row left = make_mask(x);
    for (unsigned y = 0; y != 16; ++y) {
      const Bit_Row right = make_mask(y);
      Bit_Row actual;
      actual.union_assign(left, right);
      if (actual != make_mask(x | y) || !actual.OK() ||
          Bit_Row(left, right) != actual) {
        return false;
      }
      actual.intersection_assign(left, right);
      if (actual != make_mask(x & y) || !actual.OK()) {
        return false;
      }
      actual.difference_assign(left, right);
      if (actual != make_mask(x & ~y) || !actual.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000447 Checks bit row relations follow literal set
   masks.
    @verifies PPL-SPEC-000448 Checks bit row relations follow literal set
   masks. */
bool
bit_row_relations_follow_literal_set_masks() {
  for (unsigned x = 0; x != 16; ++x) {
    const Bit_Row left = make_mask(x);
    for (unsigned y = 0; y != 16; ++y) {
      const Bit_Row right = make_mask(y);
      const bool expected_subset = (x & ~y) == 0;
      const bool expected_strict = expected_subset && x != y;
      bool strict = false;
      const bool subset = subset_or_equal(left, right, strict);
      int ordering = 0;
      for (unsigned i = 0; i != positions.size(); ++i) {
        if ((x & (1U << i)) != (y & (1U << i))) {
          ordering = ((x & (1U << i)) != 0) ? 1 : -1;
          break;
        }
      }
      if ((left == right) != (x == y) || (left != right) != (x != y) ||
          compare(left, right) != ordering ||
          subset_or_equal(left, right) != expected_subset ||
          subset != expected_subset ||
          strict_subset(left, right) != expected_strict ||
          (subset && strict != expected_strict)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000443 Checks bit row queries follow literal positions.
    @verifies PPL-SPEC-000446 Checks bit row queries follow literal positions.
 */
bool
bit_row_queries_follow_literal_positions() {
  for (unsigned mask = 0; mask != 16; ++mask) {
    const Bit_Row row = make_mask(mask);
    unsigned long first = ULONG_MAX;
    unsigned long last = ULONG_MAX;
    unsigned long count = 0;
    for (unsigned i = 0; i != positions.size(); ++i) {
      if ((mask & (1U << i)) != 0) {
        if (first == ULONG_MAX) {
          first = positions[i];
        }
        last = positions[i];
        ++count;
      }
    }
    if (row.first() != first || row.last() != last ||
        row.count_ones() != count || row.empty() != (mask == 0)) {
      return false;
    }
    for (unsigned long query = 0; query <= positions.back() + 1; ++query) {
      unsigned long next = ULONG_MAX;
      unsigned long previous = ULONG_MAX;
      bool bit = false;
      for (unsigned i = 0; i != positions.size(); ++i) {
        if ((mask & (1U << i)) != 0) {
          if (positions[i] > query && next == ULONG_MAX) {
            next = positions[i];
          }
          if (positions[i] < query) {
            previous = positions[i];
          }
          bit |= positions[i] == query;
        }
      }
      if (row.next(query) != next || row.prev(query) != previous ||
          row[query] != bit) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000444 Checks bit row clear boundaries preserve lower
 * bits. */
bool
bit_row_clear_boundaries_preserve_lower_bits() {
  for (unsigned mask = 0; mask != 16; ++mask) {
    for (unsigned long boundary :
         {0UL, 1UL, GMP_NUMB_BITS - 1UL,
          static_cast<unsigned long>(GMP_NUMB_BITS), GMP_NUMB_BITS + 1UL,
          2UL * GMP_NUMB_BITS, 2UL * GMP_NUMB_BITS + 8UL}) {
      Bit_Row actual = make_mask(mask);
      Bit_Row expected;
      for (unsigned i = 0; i != positions.size(); ++i) {
        if ((mask & (1U << i)) != 0 && positions[i] < boundary) {
          expected.set(positions[i]);
        }
      }
      actual.clear_from(boundary);
      if (actual != expected || !actual.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \tparam UInt Unsigned native type used by the independent bit model.
  \param word Native unsigned word compared with the integer model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001630
*/
template <typename UInt>
bool
word_scan_matches_division(UInt word) {
  // The public scan functions require a nonzero input.  This oracle instead
  // visits the base-two digits using division and remainder only.
  if (word == 0) {
    return false;
  }
  const unsigned width = std::numeric_limits<UInt>::digits;
  unsigned least = width;
  unsigned highest = 0;
  unsigned position = 0;
  for (UInt remaining = word; remaining != 0; remaining /= 2, ++position) {
    if (remaining % 2 != 0) {
      if (least == width) {
        least = position;
      }
      highest = position;
    }
  }
  return Parma_Polyhedra_Library::ctz(word) == least &&
         Parma_Polyhedra_Library::clz(word) == width - 1 - highest &&
         Implementation::first_one(word) == least &&
         Implementation::last_one(word) == highest;
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \tparam UInt Unsigned native type used by the independent bit model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001630
*/
template <typename UInt>
bool
all_word_scan_boundaries() {
  const unsigned width = std::numeric_limits<UInt>::digits;
  for (unsigned low = 0; low != width; ++low) {
    const UInt walking = UInt(1) << low;
    if (!word_scan_matches_division(walking)) {
      return false;
    }
    for (unsigned high = low + 1; high != width; ++high) {
      if (!word_scan_matches_division(UInt(walking | (UInt(1) << high)))) {
        return false;
      }
    }
    if (walking != 1 && !word_scan_matches_division(UInt(walking - 1))) {
      return false;
    }
    if (!word_scan_matches_division(UInt(walking + 1))) {
      return false;
    }
  }
  return word_scan_matches_division(std::numeric_limits<UInt>::max());
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001630
*/
bool
unsigned_int_word_scans() {
  return all_word_scan_boundaries<unsigned int>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001630
*/
bool
unsigned_long_word_scans() {
  return all_word_scan_boundaries<unsigned long>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001630
*/
bool
unsigned_long_long_word_scans() {
  return all_word_scan_boundaries<unsigned long long>();
}

/*! @verifies PPL-SPEC-000442 Checks bit row copy assignment and storage
   independence.
    @verifies PPL-SPEC-000450 Checks bit row copy assignment and storage
   independence. */
bool
bit_row_copy_assignment_and_storage_independence() {
  const unsigned long limb = GMP_NUMB_BITS;
  const std::array<unsigned long, 5> bits = {
    {0, limb - 1, limb + 2, 4 * limb + 7, 7 * limb + 3}};
  Bit_Row original;
  for (unsigned long bit : bits) {
    original.set(bit);
  }
  Bit_Row copy(original);
  Bit_Row assigned;
  assigned.set(13 * limb);
  assigned = original;
  if (copy != original || assigned != original) {
    return false;
  }
  copy.clear(bits[1]);
  copy.set(9 * limb);
  assigned.clear_from(2 * limb);
  assigned.set(11 * limb + 1);
  // Each donor retains exactly its own literal set, including distant limbs.
  for (unsigned long bit : bits) {
    if (!original[bit] || copy[bit] != (bit != bits[1]) ||
        assigned[bit] != (bit < 2 * limb)) {
      return false;
    }
  }
  if (original[9 * limb] || original[11 * limb + 1] || !copy[9 * limb] ||
      copy[11 * limb + 1] || assigned[9 * limb] || !assigned[11 * limb + 1] ||
      original.count_ones() != 5 || copy.count_ones() != 5 ||
      assigned.count_ones() != 4) {
    return false;
  }
  const memory_size_type required_payload =
    (bits.back() + CHAR_BIT) / CHAR_BIT;
  // This is an independent information-storage lower bound; it does not
  // assume GMP allocation growth or that spare allocation equals used limbs.
  if (original.external_memory_in_bytes() < required_payload ||
      original.total_memory_in_bytes() < sizeof(Bit_Row) + required_payload ||
      original.total_memory_in_bytes() !=
        sizeof(Bit_Row) + original.external_memory_in_bytes()) {
    return false;
  }
  assigned.clear();
  return assigned.empty() && original.count_ones() == 5 &&
         copy.count_ones() == 5 && original.OK() && copy.OK() &&
         assigned.OK();
}

/*! @verifies PPL-SPEC-000449 Checks vector bit row exchange preserves owned
 * sets. */
bool
vector_bit_row_exchange_preserves_owned_sets() {
  for (unsigned left = 0; left != 16; ++left) {
    for (unsigned right = 0; right != 16; ++right) {
      std::vector<Bit_Row> rows(3);
      rows[0] = make_mask(left);
      rows[1] = make_mask(right);
      // The third row is empty; every position is a valid vector iterator.
      Parma_Polyhedra_Library::iter_swap(rows.begin(), rows.begin() + 1);
      if (rows[0] != make_mask(right) || rows[1] != make_mask(left) ||
          !rows[2].empty()) {
        return false;
      }
      Parma_Polyhedra_Library::iter_swap(rows.begin() + 1, rows.begin() + 2);
      if (rows[0] != make_mask(right) || !rows[1].empty() ||
          rows[2] != make_mask(left)) {
        return false;
      }
      const unsigned long distant = 6 * GMP_NUMB_BITS + 11;
      rows[0].set(distant);
      rows[1].set(distant + 1);
      Bit_Row expected_right = make_mask(right);
      expected_right.set(distant);
      Bit_Row expected_singleton;
      expected_singleton.set(distant + 1);
      if (rows[0] != expected_right || rows[1] != expected_singleton ||
          rows[2] != make_mask(left) || !rows[0].OK() || !rows[1].OK() ||
          !rows[2].OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief These types do not undergo integer promotion to signed int.  Every
    tested width is strictly below digits, as required by low_bits_mask's
    guard.
  \tparam UInt Unsigned native type used by the independent bit model.
  \param value Input value inspected or supplied by this control.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-000915
*/
template <typename UInt>
mpz_class
mask_word_as_integer(UInt value) {
  mpz_class result = 0;
  mpz_class place = 1;
  while (value != 0) {
    if (value % 2 != 0) {
      result += place;
    }
    value /= 2;
    place *= 2;
  }
  return result;
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \param bits Number of low bit positions in the independent mask model.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-000915
*/
mpz_class
mask_integer_model(unsigned bits) {
  mpz_class result = 1;
  mpz_mul_2exp(result.get_mpz_t(), result.get_mpz_t(), bits);
  return result - 1;
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \tparam UInt Unsigned native type used by the independent bit model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
template <typename UInt>
bool
low_mask_matches_integer_model() {
  const unsigned width = std::numeric_limits<UInt>::digits;
  for (unsigned bits = 0; bits != width; ++bits) {
    const UInt actual = low_bits_mask<UInt>(bits);
    if (mask_word_as_integer(actual) != mask_integer_model(bits)) {
      return false;
    }
    // Quotient/remainder extraction checks every native digit independently
    // of either low_bits_mask's bitwise formula or the GMP power model.
    UInt remaining = actual;
    for (unsigned bit = 0; bit != width; ++bit) {
      if ((remaining % 2 != 0) != (bit < bits)) {
        return false;
      }
      remaining /= 2;
    }
    if (remaining != 0) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
unsigned_int_low_mask_integer_model() {
  return low_mask_matches_integer_model<unsigned int>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
unsigned_long_low_mask_integer_model() {
  return low_mask_matches_integer_model<unsigned long>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
unsigned_long_long_low_mask_integer_model() {
  return low_mask_matches_integer_model<unsigned long long>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \tparam UInt Unsigned native type used by the independent bit model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
template <typename UInt>
bool
low_mask_selects_exact_residue() {
  const unsigned width = std::numeric_limits<UInt>::digits;
  const UInt maximum = std::numeric_limits<UInt>::max();
  std::vector<UInt> words = {0, 1, maximum, UInt(maximum - 1)};
  UInt alternating = 0;
  for (unsigned bit = 0; bit != width; ++bit) {
    const UInt walking = UInt(1) << bit;
    words.push_back(walking);
    words.push_back(UInt(walking - 1));
    if (walking != maximum) {
      words.push_back(UInt(walking + 1));
    }
    if (bit % 2 == 0) {
      alternating |= walking;
    }
  }
  words.push_back(alternating);
  words.push_back(UInt(~alternating));
  for (UInt word : words) {
    const mpz_class integer_word = mask_word_as_integer(word);
    for (unsigned bits = 0; bits != width; ++bits) {
      mpz_class residue;
      mpz_fdiv_r_2exp(residue.get_mpz_t(), integer_word.get_mpz_t(), bits);
      if (mask_word_as_integer(UInt(word & low_bits_mask<UInt>(bits))) !=
          residue) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
unsigned_int_low_mask_residue_selection() {
  return low_mask_selects_exact_residue<unsigned int>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
unsigned_long_low_mask_residue_selection() {
  return low_mask_selects_exact_residue<unsigned long>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
unsigned_long_long_low_mask_residue_selection() {
  return low_mask_selects_exact_residue<unsigned long long>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \tparam UInt Unsigned native type used by the independent bit model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
template <typename UInt>
bool
low_mask_nested_prefix_model() {
  const unsigned width = std::numeric_limits<UInt>::digits;
  for (unsigned left_bits = 0; left_bits != width; ++left_bits) {
    const UInt left = low_bits_mask<UInt>(left_bits);
    for (unsigned right_bits = 0; right_bits != width; ++right_bits) {
      const UInt right = low_bits_mask<UInt>(right_bits);
      const unsigned common = std::min(left_bits, right_bits);
      const unsigned combined = std::max(left_bits, right_bits);
      if (mask_word_as_integer(UInt(left & right)) !=
            mask_integer_model(common) ||
          mask_word_as_integer(UInt(left | right)) !=
            mask_integer_model(combined) ||
          mask_word_as_integer(UInt(left ^ right)) !=
            mask_integer_model(combined) - mask_integer_model(common)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
low_masks_form_nested_prefix_sets() {
  return low_mask_nested_prefix_model<unsigned int>() &&
         low_mask_nested_prefix_model<unsigned long>() &&
         low_mask_nested_prefix_model<unsigned long long>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \tparam UInt Unsigned native type used by the independent bit model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
template <typename UInt>
bool
low_mask_adjacent_boundary_model() {
  const unsigned width = std::numeric_limits<UInt>::digits;
  for (unsigned bits = 0; bits + 1 < width; ++bits) {
    const UInt smaller = low_bits_mask<UInt>(bits);
    const UInt larger = low_bits_mask<UInt>(bits + 1);
    mpz_class singleton = 1;
    mpz_mul_2exp(singleton.get_mpz_t(), singleton.get_mpz_t(), bits);
    if (mask_word_as_integer(UInt(larger - smaller)) != singleton ||
        mask_word_as_integer(UInt(larger ^ smaller)) != singleton ||
        UInt(larger & ~smaller) != (UInt(1) << bits)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
low_mask_extension_adds_one_exact_boundary_bit() {
  return low_mask_adjacent_boundary_model<unsigned int>() &&
         low_mask_adjacent_boundary_model<unsigned long>() &&
         low_mask_adjacent_boundary_model<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000444
*/
template <typename UInt>
bool
low_mask_bit_row_model() {
  const unsigned width = std::numeric_limits<UInt>::digits;
  for (unsigned bits = 0; bits != width; ++bits) {
    UInt remaining = low_bits_mask<UInt>(bits);
    Bit_Row decoded;
    for (unsigned bit = 0; bit != width; ++bit, remaining /= 2) {
      if (remaining % 2 != 0) {
        decoded.set(bit);
      }
    }
    Bit_Row prefix;
    prefix.set_until(bits);
    if (decoded != prefix || decoded.count_ones() != bits || decoded[bits] ||
        !decoded.OK()) {
      return false;
    }
    if ((bits == 0 && !decoded.empty()) ||
        (bits != 0 && (decoded.first() != 0 || decoded.last() != bits - 1))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000444 Checks low masks agree with owned bit row
 * prefixes. */
bool
low_masks_agree_with_owned_bit_row_prefixes() {
  return low_mask_bit_row_model<unsigned int>() &&
         low_mask_bit_row_model<unsigned long>() &&
         low_mask_bit_row_model<unsigned long long>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
low_masks_agree_across_native_unsigned_types() {
  const unsigned common =
    std::min(std::numeric_limits<unsigned int>::digits,
             std::min(std::numeric_limits<unsigned long>::digits,
                      std::numeric_limits<unsigned long long>::digits));
  for (unsigned bits = 0; bits != common; ++bits) {
    const mpz_class expected = mask_integer_model(bits);
    if (mask_word_as_integer(low_bits_mask<unsigned int>(bits)) != expected ||
        mask_word_as_integer(low_bits_mask<unsigned long>(bits)) !=
          expected ||
        mask_word_as_integer(low_bits_mask<unsigned long long>(bits)) !=
          expected) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \tparam UInt Unsigned native type used by the independent bit model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
template <typename UInt>
bool
low_mask_partition_model() {
  const unsigned width = std::numeric_limits<UInt>::digits;
  const UInt maximum = std::numeric_limits<UInt>::max();
  for (unsigned bits = 0; bits != width; ++bits) {
    const UInt low = low_bits_mask<UInt>(bits);
    const UInt high = UInt(~low);
    if ((low & high) != 0 || UInt(low | high) != maximum ||
        mask_word_as_integer(low) + mask_word_as_integer(high) !=
          mask_word_as_integer(maximum)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
low_masks_partition_the_unsigned_word() {
  return low_mask_partition_model<unsigned int>() &&
         low_mask_partition_model<unsigned long>() &&
         low_mask_partition_model<unsigned long long>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \tparam UInt Unsigned native type used by the independent bit model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
template <typename UInt>
bool
low_mask_highest_legal_boundary_model() {
  const unsigned width = std::numeric_limits<UInt>::digits;
  const UInt actual = low_bits_mask<UInt>(width - 1);
  const UInt maximum = std::numeric_limits<UInt>::max();
  // The highest legal prefix omits exactly the top bit, without ever calling
  // low_bits_mask at the excluded full-width boundary.
  return actual == maximum / 2 &&
         actual + UInt(1) == (UInt(1) << (width - 1)) &&
         mask_word_as_integer(actual) == mask_integer_model(width - 1) &&
         low_bits_mask<UInt>(0) == 0;
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
low_masks_cover_zero_and_highest_legal_widths() {
  return low_mask_highest_legal_boundary_model<unsigned int>() &&
         low_mask_highest_legal_boundary_model<unsigned long>() &&
         low_mask_highest_legal_boundary_model<unsigned long long>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \tparam T Scalar or control type selected for this verification family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
template <typename T>
bool
all_low_masks() {
  if (low_bits_mask<T>(1) != 1) {
    return false;
  }
  T expected = 0;
  for (unsigned n = 0; n < unsigned(std::numeric_limits<T>::digits); ++n) {
    if (low_bits_mask<T>(n) != expected) {
      return false;
    }
    if (n + 1 < unsigned(std::numeric_limits<T>::digits)) {
      expected = static_cast<T>(2 * expected + 1);
    }
  }
  return true;
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
signed_masks_are_defined() {
  return all_low_masks<signed char>() && all_low_masks<short>() &&
         all_low_masks<int>() && all_low_masks<long>() &&
         all_low_masks<long long>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
promoted_unsigned_masks_are_defined() {
  return all_low_masks<unsigned char>() && all_low_masks<unsigned short>();
}

/*!
  \brief Check native bit positions and low masks against independent integer
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000915
*/
bool
wide_unsigned_controls_preserve_masks() {
  return all_low_masks<unsigned int>() && all_low_masks<unsigned long>() &&
         all_low_masks<unsigned long long>();
}

} // namespace

BEGIN_MAIN
DO_TEST(prefix_and_high_bits);
DO_TEST(repeated_growth);
DO_TEST(empty_prev_after_positive_position);
DO_TEST(populated_prev_at_limb_boundaries);
DO_TEST(next_after_maximum_position);
DO_TEST(queries_near_maximum_position);
DO_TEST(bit_row_boolean_algebra_across_limbs);
DO_TEST(bit_row_relations_follow_literal_set_masks);
DO_TEST(bit_row_queries_follow_literal_positions);
DO_TEST(bit_row_clear_boundaries_preserve_lower_bits);
DO_TEST(unsigned_int_word_scans);
DO_TEST(unsigned_long_word_scans);
DO_TEST(unsigned_long_long_word_scans);
DO_TEST(bit_row_copy_assignment_and_storage_independence);
DO_TEST(vector_bit_row_exchange_preserves_owned_sets);
DO_TEST(unsigned_int_low_mask_integer_model);
DO_TEST(unsigned_long_low_mask_integer_model);
DO_TEST(unsigned_long_long_low_mask_integer_model);
DO_TEST(unsigned_int_low_mask_residue_selection);
DO_TEST(unsigned_long_low_mask_residue_selection);
DO_TEST(unsigned_long_long_low_mask_residue_selection);
DO_TEST(low_masks_form_nested_prefix_sets);
DO_TEST(low_mask_extension_adds_one_exact_boundary_bit);
DO_TEST(low_masks_agree_with_owned_bit_row_prefixes);
DO_TEST(low_masks_agree_across_native_unsigned_types);
DO_TEST(low_masks_partition_the_unsigned_word);
DO_TEST(low_masks_cover_zero_and_highest_legal_widths);
DO_TEST(signed_masks_are_defined);
DO_TEST(promoted_unsigned_masks_are_defined);
DO_TEST(wide_unsigned_controls_preserve_masks);
END_MAIN
