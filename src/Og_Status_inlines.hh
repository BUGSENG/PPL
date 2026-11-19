/* Octagonal_Shape<T>::Status class implementation: inline functions.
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

#ifndef PPL_OG_STATUS_INLINES_HH
#define PPL_OG_STATUS_INLINES_HH 1

#include "Status_tokens.hh"

namespace Parma_Polyhedra_Library {

/*!
  @satisfies PPL-SPEC-001617 */
template <typename T>
inline
Octagonal_Shape<T>::Status::Status()
  : flags(ZERO_DIM_UNIV) {
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline bool
Octagonal_Shape<T>::Status::test_all(flags_t mask) const {
  return (flags & mask) == mask;
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline bool
Octagonal_Shape<T>::Status::test_any(flags_t mask) const {
  return (flags & mask) != 0;
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline void
Octagonal_Shape<T>::Status::set(flags_t mask) {
  flags |= mask;
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline void
Octagonal_Shape<T>::Status::reset(flags_t mask) {
  flags &= ~mask;
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline bool
Octagonal_Shape<T>::Status::test_zero_dim_univ() const {
  return flags == ZERO_DIM_UNIV;
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline void
Octagonal_Shape<T>::Status::reset_zero_dim_univ() {
  // This is a no-op if the current status is not zero-dim.
  if (flags == ZERO_DIM_UNIV) {
    // In the zero-dim space, if it is not the universe it is empty.
    flags = EMPTY;
  }
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline void
Octagonal_Shape<T>::Status::set_zero_dim_univ() {
  // Zero-dim universe is incompatible with anything else.
  flags = ZERO_DIM_UNIV;
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline bool
Octagonal_Shape<T>::Status::test_empty() const {
  return test_any(EMPTY);
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline void
Octagonal_Shape<T>::Status::reset_empty() {
  reset(EMPTY);
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline void
Octagonal_Shape<T>::Status::set_empty() {
  flags = EMPTY;
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline bool
Octagonal_Shape<T>::Status::test_strongly_closed() const {
  return test_any(STRONGLY_CLOSED);
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline void
Octagonal_Shape<T>::Status::reset_strongly_closed() {
  reset(STRONGLY_CLOSED);
}

/*!
  @satisfies PPL-SPEC-001618 */
template <typename T>
inline void
Octagonal_Shape<T>::Status::set_strongly_closed() {
  set(STRONGLY_CLOSED);
}

/*!
  @satisfies PPL-SPEC-001619
*/
template <typename T>
inline bool
Octagonal_Shape<T>::Status::OK() const {
  if (test_zero_dim_univ()) {
    // Zero-dim universe is OK.
    return true;
  }

  if (test_empty()) {
    Status copy = *this;
    copy.reset_empty();
    if (copy.test_zero_dim_univ()) {
      return true;
    }
    else {
#ifndef NDEBUG
      std::cerr << "The empty flag is incompatible with any other one."
                << std::endl;
#endif
      return false;
    }
  }

  // Any other case is OK.
  return true;
}


namespace Implementation {

namespace Octagonal_Shapes {
// These characters encode the individual assertions.
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001620
  @satisfies PPL-SPEC-001621
*/
#endif
/* @satisfies PPL-SPEC-001620
   @satisfies PPL-SPEC-001621 */
const char yes = '+';
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001620
  @satisfies PPL-SPEC-001621
*/
#endif
/* @satisfies PPL-SPEC-001620
   @satisfies PPL-SPEC-001621 */
const char no = '-';
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001620
  @satisfies PPL-SPEC-001621
*/
#endif
/* @satisfies PPL-SPEC-001620
   @satisfies PPL-SPEC-001621 */
const char separator = ' ';

/*! \brief Reads one signed keyword, assigning its Boolean on success.

  A token must be a single + or - followed by exactly \p keyword.
  Rejection preserves \p positive but consumes any extracted token;
  stream and allocation exceptions propagate normally.

  \return
  true on an exact match, false on extraction failure or mismatch.

  \param s
  Input stream.

  \param keyword
  Live, nonnull, null-terminated keyword to match.

  \param positive
  Receives true for + and false for -; unchanged on rejection.

  \relates Parma_Polyhedra_Library::Octagonal_Shape::Status

  @satisfies PPL-SPEC-001621
*/
inline bool
get_field(std::istream& s, const char* keyword, bool& positive) {
  std::string str;
  if (!(s >> str)
      || ((str[0] != yes) && (str[0] != no))
      || (str.substr(1) != keyword)) {
    return false;
  }
  positive = (str[0] == yes);
  return true;
}

} // namespace Octagonal_Shapes

} // namespace Implementation

/*!
  @satisfies PPL-SPEC-001620
*/
template <typename T>
inline void
Octagonal_Shape<T>::Status::ascii_dump(std::ostream& s) const {
  // Write the signed zero-dimensional, empty and strong-closure assertions
  // in the fixed order consumed by the status loader.
  using namespace Implementation::Octagonal_Shapes;
  s << (test_zero_dim_univ() ? yes : no) << zero_dim_univ
    << separator
    << (test_empty() ? yes : no) << empty
    << separator
    << separator
    << (test_strongly_closed() ? yes : no) << strong_closed
    << separator;
}

/*!
  @satisfies PPL-SPEC-001621
*/
template <typename T>
inline bool
Octagonal_Shape<T>::Status::ascii_load(std::istream& s) {
  using namespace Implementation::Octagonal_Shapes;
  PPL_UNINITIALIZED(bool, zero_dim_univ_field);

  if (!get_field(s, zero_dim_univ, zero_dim_univ_field)) {
    return false;
  }
  if (zero_dim_univ_field) {
    set_zero_dim_univ();
  }

  PPL_UNINITIALIZED(bool, positive);
  if (!get_field(s, empty, positive)) {
    return false;
  }

  if (positive) {
    set_empty();
  }
  else {
    reset_empty();
  }

  if (!get_field(s, strong_closed, positive)) {
    return false;
  }
  if (positive) {
    set_strongly_closed();
  }
  else {
    reset_strongly_closed();
  }
  // Check the serialized zero-dimensional assertion and status invariants.
  if (zero_dim_univ_field) {
    return test_zero_dim_univ();
  }
  return !test_zero_dim_univ() && OK();
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_OG_STATUS_INLINES_HH)
