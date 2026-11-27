/* Implementation of global objects: inline functions.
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

#ifndef PPL_GLOBALS_INLINES_HH
#define PPL_GLOBALS_INLINES_HH 1

#include "compiler.hh"
#include "Is_Native.hh"
#include <limits>
#include <cassert>
#include <concepts>
#include <istream>
#include <ostream>
#include <cctype>
#include <stdexcept>
#include <type_traits>

namespace Parma_Polyhedra_Library {

inline dimension_type
not_a_dimension() {
  return std::numeric_limits<dimension_type>::max();
}

/*!
    @satisfies PPL-SPEC-001631
*/
inline int32_t
hash_code_from_dimension(dimension_type dim) {
  // -E> deliberate B.NOMAGICC 1 Reserve the sign bit of the 32-bit hash result.
  const dimension_type divisor = 1U << (32 - 1);
  dim = dim % divisor;
  return static_cast<int32_t>(dim);
}

/*!
  @satisfies PPL-SPEC-000863 Returns the live configured counter by const reference. */
inline const Weightwatch_Traits::Threshold&
Weightwatch_Traits::get() {
  return weight;
}

/*! \brief Strictly compares computational weights in their circular window.
    @satisfies PPL-SPEC-000866 */
inline bool
Weightwatch_Traits::less_than(const Threshold& a, const Threshold& b) {
  return (a != b)
    && ((b - a) < (1ULL << (sizeof_to_bits(sizeof(Threshold)) - 1)));
}

/*!
  @satisfies PPL-SPEC-000864 Rejects unrepresentable nonzero scaling and accepts zero at every scale. */
inline Weightwatch_Traits::Delta
Weightwatch_Traits::compute_delta(unsigned long unscaled, unsigned scale) {
  // Check both shift width and remaining range before scaling the weight.
  // Zero needs no shift and is valid even for a large scale.
  if (unscaled == 0) {
    return 0;
  }
  if ((scale >= static_cast<unsigned int>(std::numeric_limits<Delta>::digits))
      || ((std::numeric_limits<Delta>::max() >> scale) < unscaled)) {
    throw std::invalid_argument("PPL::Weightwatch_Traits::"
                                "compute_delta(u, s):\n"
                                "values of u and s cause wrap around.");
  }
  return static_cast<Delta>(unscaled) << scale;
}

/*!
  @satisfies PPL-SPEC-000865 Evaluates the unsigned sum before assigning its possibly aliased output. */
inline void
Weightwatch_Traits::from_delta(Threshold& threshold, const Delta& delta) {
  threshold = weight + delta;
}

namespace Implementation {

// Formatted extraction into an unsigned integer accepts a leading minus
// sign. Serialized counts and indexes are nonnegative.
template <std::unsigned_integral T>
inline bool
ascii_load_unsigned(std::istream& s, T& value) {
  const std::istream::sentry ready(s);
  return ready && s.peek() != '-' && static_cast<bool>(s >> value);
}

/*! @satisfies PPL-SPEC-000870 */
inline const Throwable*
abandonment_request() {
#ifdef PPL_THREAD_SAFE
  if (const Throwable* const request = interruptible_request) {
    return request;
  }
#endif // defined(PPL_THREAD_SAFE)
  return abandon_expensive_computations;
}

} // namespace Implementation

/*!
  @satisfies PPL-SPEC-000868
    @satisfies PPL-SPEC-000870 Skips assertions, dispatches the current hook, then reads the borrowed request. */
inline void
maybe_abandon() {
#ifndef NDEBUG
  if (In_Assert::asserting()) {
    return;
  }
#endif
#ifdef PPL_THREAD_SAFE
  using Checkpoint_Hook = Implementation::Watchdog::Checkpoint_Hook;
  if (const auto f = Checkpoint_Hook::load()) {
    f();
  }
  // Signal notifications publish first. The deterministic checker belongs
  // to this thread and must never be dispatched through another's budget.
  if (const Checkpoint_Hook::Function f = Weightwatch_Traits::check_function) {
    f();
  }
#else // !defined(PPL_THREAD_SAFE)
  if (Weightwatch_Traits::check_function != nullptr) {
    Weightwatch_Traits::check_function();
  }
#endif // !defined(PPL_THREAD_SAFE)
  if (const Throwable* const p = Implementation::abandonment_request()) {
    p->throw_me();
  }
}

/*!
    @satisfies PPL-SPEC-001631
*/
inline dimension_type
compute_capacity(const dimension_type requested_size,
                 const dimension_type maximum_size) {
  assert(requested_size <= maximum_size);
  // Speculation factor 2.
  return (requested_size < (maximum_size/2))
    ? (2*(requested_size + 1))
    : maximum_size;
  // Speculation factor 1.5.
  // return (maximum_size - requested_size > requested_size/2)
  //   ? requested_size + requested_size/2 + 1
  //   : maximum_size;
}

/*!
    @satisfies PPL-SPEC-001632
*/
template <Native_Number T>
inline memory_size_type
external_memory_in_bytes(const T&) {
  return 0;
}

/*!
    @satisfies PPL-SPEC-001632
*/
template <Native_Number T>
inline memory_size_type
total_memory_in_bytes(const T&) {
  return sizeof(T);
}

/*!
    @satisfies PPL-SPEC-001632
*/
inline memory_size_type
external_memory_in_bytes(const mpz_class& x) {
  return static_cast<memory_size_type>(x.get_mpz_t()[0]._mp_alloc)
    * PPL_SIZEOF_MP_LIMB_T;
}

/*!
    @satisfies PPL-SPEC-001632
*/
inline memory_size_type
total_memory_in_bytes(const mpz_class& x) {
  return sizeof(x) + external_memory_in_bytes(x);
}

/*!
    @satisfies PPL-SPEC-001632
*/
inline memory_size_type
external_memory_in_bytes(const mpq_class& x) {
  return external_memory_in_bytes(x.get_num())
    + external_memory_in_bytes(x.get_den());
}

/*!
    @satisfies PPL-SPEC-001632
*/
inline memory_size_type
total_memory_in_bytes(const mpq_class& x) {
  return sizeof(x) + external_memory_in_bytes(x);
}

/*!
    @satisfies PPL-SPEC-001634
*/
inline void
ascii_dump(std::ostream& s, Representation r) {
  if (r == DENSE) {
    s << "DENSE";
  }
  else {
    s << "SPARSE";
  }
}

/*! \brief
  Reads exactly DENSE or SPARSE and updates r only on acceptance.

  Extract one case-sensitive whitespace-delimited token. A failed extraction
  or any other token returns false with r unchanged; subsequent tokens
  remain available. Stream exceptions follow the configured mask.

  @satisfies PPL-SPEC-001634

  \param s
  The stream from which the representation is read.
  \param r
  The sparse or dense storage representation to use.
  \return
  Extract one case-sensitive whitespace-delimited token. A failed extraction
  or any other token returns false with r unchanged; subsequent tokens
  remain available. Stream exceptions follow the configured mask.
*/
inline bool
ascii_load(std::istream& s, Representation& r) {
  std::string representation_name;
  if (!(s >> representation_name)) {
    return false;
  }

  if (representation_name == "DENSE")  {
    r = DENSE;
    return true;
  }
  if (representation_name == "SPARSE")  {
    r = SPARSE;
    return true;
  }
  return false;
}

/*!
    @satisfies PPL-SPEC-001631
*/
inline bool
is_space(char c) {
  return isspace(static_cast<int>(static_cast<unsigned char>(c))) != 0;
}

/*!
    @satisfies PPL-SPEC-001631
*/
template <typename RA_Container>
inline typename RA_Container::iterator
nth_iter(RA_Container& cont, dimension_type n) {
  typedef typename RA_Container::difference_type diff_t;
  return cont.begin() + static_cast<diff_t>(n);
}

/*!
    @satisfies PPL-SPEC-001631
*/
template <typename RA_Container>
inline typename RA_Container::const_iterator
nth_iter(const RA_Container& cont, dimension_type n) {
  typedef typename RA_Container::difference_type diff_t;
  return cont.begin() + static_cast<diff_t>(n);
}

/*!
    @satisfies PPL-SPEC-001631
*/
inline dimension_type
least_significant_one_mask(const dimension_type i) {
  return i & (~i + 1U);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_GLOBALS_INLINES_HH)
