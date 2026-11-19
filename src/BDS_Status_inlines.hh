/* BD_Shape<T>::Status class implementation: inline functions.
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

#ifndef PPL_BDS_STATUS_INLINES_HH
#define PPL_BDS_STATUS_INLINES_HH 1

#include "Status_tokens.hh"

namespace Parma_Polyhedra_Library {

/*!
  @satisfies PPL-SPEC-001612 */
template <typename T>
inline
BD_Shape<T>::Status::Status()
  : flags(ZERO_DIM_UNIV) {
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline bool
BD_Shape<T>::Status::test_all(flags_t mask) const {
  return (flags & mask) == mask;
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline bool
BD_Shape<T>::Status::test_any(flags_t mask) const {
  return (flags & mask) != 0;
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline void
BD_Shape<T>::Status::set(flags_t mask) {
  flags |= mask;
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline void
BD_Shape<T>::Status::reset(flags_t mask) {
  flags &= ~mask;
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline bool
BD_Shape<T>::Status::test_zero_dim_univ() const {
  return flags == ZERO_DIM_UNIV;
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline void
BD_Shape<T>::Status::reset_zero_dim_univ() {
  // This is a no-op if the current status is not zero-dim.
  if (flags == ZERO_DIM_UNIV) {
    // In the zero-dim space, if it is not the universe it is empty.
    flags = EMPTY;
  }
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline void
BD_Shape<T>::Status::set_zero_dim_univ() {
  // Zero-dim universe is incompatible with anything else.
  flags = ZERO_DIM_UNIV;
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline bool
BD_Shape<T>::Status::test_empty() const {
  return test_any(EMPTY);
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline void
BD_Shape<T>::Status::reset_empty() {
  reset(EMPTY);
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline void
BD_Shape<T>::Status::set_empty() {
  flags = EMPTY;
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline bool
BD_Shape<T>::Status::test_shortest_path_closed() const {
  return test_any(SHORTEST_PATH_CLOSED);
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline void
BD_Shape<T>::Status::reset_shortest_path_closed() {
  // A system is reduced only if it is also closed.
  reset(SHORTEST_PATH_CLOSED | SHORTEST_PATH_REDUCED);
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline void
BD_Shape<T>::Status::set_shortest_path_closed() {
  set(SHORTEST_PATH_CLOSED);
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline bool
BD_Shape<T>::Status::test_shortest_path_reduced() const {
  return test_any(SHORTEST_PATH_REDUCED);
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline void
BD_Shape<T>::Status::reset_shortest_path_reduced() {
  reset(SHORTEST_PATH_REDUCED);
}

/*!
  @satisfies PPL-SPEC-001613 */
template <typename T>
inline void
BD_Shape<T>::Status::set_shortest_path_reduced() {
  PPL_ASSERT(test_shortest_path_closed());
  set(SHORTEST_PATH_REDUCED);
}

/*!
  @satisfies PPL-SPEC-001614 */
template <typename T>
bool
BD_Shape<T>::Status::OK() const {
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

  // Shortest-path reduction implies shortest-path closure.
  if (test_shortest_path_reduced()) {
    if (test_shortest_path_closed()) {
      return true;
    }
    else {
#ifndef NDEBUG
      std::cerr << "The shortest-path reduction flag should also imply "
                << "the closure flag."
                << std::endl;
#endif
      return false;
    }
  }

  // Any other case is OK.
  return true;
}


namespace Implementation {

namespace BD_Shapes {

// These characters encode the individual assertions.
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001615
  @satisfies PPL-SPEC-001616
*/
#endif
/* @satisfies PPL-SPEC-001615
   @satisfies PPL-SPEC-001616 */
const char yes = '+';
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001615
  @satisfies PPL-SPEC-001616
*/
#endif
/* @satisfies PPL-SPEC-001615
   @satisfies PPL-SPEC-001616 */
const char no = '-';
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001615
  @satisfies PPL-SPEC-001616
*/
#endif
/* @satisfies PPL-SPEC-001615
   @satisfies PPL-SPEC-001616 */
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

  \relates Parma_Polyhedra_Library::BD_Shape::Status

  @satisfies PPL-SPEC-001616
*/
inline bool
get_field(std::istream& s, const char* const keyword, bool& positive) {
  std::string str;
  if (!(s >> str)
      || ((str[0] != yes) && (str[0] != no))
      || (str.substr(1) != keyword)) {
    return false;
  }
  positive = (str[0] == yes);
  return true;
}

} // namespace BD_Shapes

} // namespace Implementation

/*! \brief Writes the serialized shape-status assertions.
    @satisfies PPL-SPEC-001138
*/
/*!
  @satisfies PPL-SPEC-001615 */
template <typename T>
void
BD_Shape<T>::Status::ascii_dump(std::ostream& s) const {
  // Write the signed status fields in their fixed producer order, keeping the
  // closure and reduction certificates distinct from emptiness information.
  using namespace Implementation::BD_Shapes;
  s << (test_zero_dim_univ() ? yes : no) << zero_dim_univ << separator
    << (test_empty() ? yes : no) << empty << separator
    << separator
    << (test_shortest_path_closed() ? yes : no) << sp_closed << separator
    << (test_shortest_path_reduced() ? yes : no) << sp_reduced << separator;
}

PPL_OUTPUT_TEMPLATE_DEFINITIONS_ASCII_ONLY(T, BD_Shape<T>::Status)

/*! \brief Reads the serialized shape-status assertions.
    @satisfies PPL-SPEC-001139
*/
/*!
  @satisfies PPL-SPEC-001616 */
template <typename T>
bool
BD_Shape<T>::Status::ascii_load(std::istream& s) {
  // Assemble candidate flags from the signed fields before publishing them.
  // The zero-dimensional assertion must agree with that complete candidate.
  using namespace Implementation::BD_Shapes;
  PPL_UNINITIALIZED(bool, positive);
  flags_t new_flags = ZERO_DIM_UNIV;

  if (!get_field(s, zero_dim_univ, positive)) {
    return false;
  }
  const bool zero_dim_univ_field = positive;

  if (!get_field(s, empty, positive)) {
    return false;
  }
  if (positive) {
    new_flags |= EMPTY;
  }

  if (!get_field(s, sp_closed, positive)) {
    return false;
  }
  if (positive) {
    new_flags |= SHORTEST_PATH_CLOSED;
  }

  if (!get_field(s, sp_reduced, positive)) {
    return false;
  }
  if (positive) {
    new_flags |= SHORTEST_PATH_REDUCED;
  }

  if (zero_dim_univ_field != (new_flags == ZERO_DIM_UNIV)) {
    return false;
  }
  flags = new_flags;
  return OK();
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_BDS_STATUS_INLINES_HH)
