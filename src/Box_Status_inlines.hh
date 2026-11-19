/* Box<ITV>::Status class implementation: inline functions.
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

#ifndef PPL_BOX_STATUS_INLINES_HH
#define PPL_BOX_STATUS_INLINES_HH 1

#include <string>

#include "Status_tokens.hh"

namespace Parma_Polyhedra_Library {

template <typename ITV>
inline
Box<ITV>::Status::Status(const Status& y)
  : flags(y.flags) {
}

template <typename ITV>
inline
Box<ITV>::Status::Status()
  : flags(NONE) {
}

template <typename ITV>
inline bool
Box<ITV>::Status::test_all(flags_t mask) const {
  return (flags & mask) == mask;
}

template <typename ITV>
inline bool
Box<ITV>::Status::test_any(const flags_t mask) const {
  return (flags & mask) != 0;
}

template <typename ITV>
inline void
Box<ITV>::Status::set(const flags_t mask) {
  flags |= mask;
}

template <typename ITV>
inline void
Box<ITV>::Status::reset(const flags_t mask) {
  flags &= ~mask;
}

template <typename ITV>
inline bool
Box<ITV>::Status::test_empty_up_to_date() const {
  return test_any(EMPTY_UP_TO_DATE);
}

template <typename ITV>
inline void
Box<ITV>::Status::reset_empty_up_to_date() {
  reset(EMPTY_UP_TO_DATE);
}

template <typename ITV>
inline void
Box<ITV>::Status::set_empty_up_to_date() {
  set(EMPTY_UP_TO_DATE);
}

template <typename ITV>
inline bool
Box<ITV>::Status::test_empty() const {
  return test_any(EMPTY);
}

template <typename ITV>
inline void
Box<ITV>::Status::reset_empty() {
  reset(EMPTY);
}

template <typename ITV>
inline void
Box<ITV>::Status::set_empty() {
  set(EMPTY);
}

template <typename ITV>
inline bool
Box<ITV>::Status::test_universe() const {
  return test_any(UNIVERSE);
}

template <typename ITV>
inline void
Box<ITV>::Status::reset_universe() {
  reset(UNIVERSE);
}

template <typename ITV>
inline void
Box<ITV>::Status::set_universe() {
  set(UNIVERSE);
}

template <typename ITV>
bool
Box<ITV>::Status::OK() const {
  if (test_empty_up_to_date()
      && test_empty()
      && test_universe()) {
#ifndef NDEBUG
    std::cerr
      << "The status asserts emptiness and universality at the same time."
      << std::endl;
#endif
    return false;
  }

  // Any other case is OK.
  return true;
}


namespace Implementation {

namespace Boxes {

// These characters encode the individual assertions.
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-000674
  @satisfies PPL-SPEC-000675
*/
#endif
/* @satisfies PPL-SPEC-000674
   @satisfies PPL-SPEC-000675 */
const char yes = '+';
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-000674
  @satisfies PPL-SPEC-000675
*/
#endif
/* @satisfies PPL-SPEC-000674
   @satisfies PPL-SPEC-000675 */
const char no = '-';
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-000674
  @satisfies PPL-SPEC-000675
*/
#endif
/* @satisfies PPL-SPEC-000674
   @satisfies PPL-SPEC-000675 */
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

  \relates Parma_Polyhedra_Library::Box::Status

  @satisfies PPL-SPEC-000675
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

} // namespace Boxes

} // namespace Implementation

template <typename ITV>
void
Box<ITV>::Status::ascii_dump(std::ostream& s) const {
  // Write emptiness-currency, emptiness and universe assertions as separate
  // signed fields in the order consumed by the status loader.
  using namespace Implementation::Boxes;
  s << (test_empty_up_to_date() ? yes : no) << empty_up_to_date << separator
    << (test_empty() ? yes : no) << empty << separator
    << (test_universe() ? yes : no) << universe << separator;
}

PPL_OUTPUT_TEMPLATE_DEFINITIONS_ASCII_ONLY(ITV, Box<ITV>::Status)

/*! \brief Loads status fields and rejects completed contradictory claims.
    @satisfies PPL-SPEC-000675
*/
template <typename ITV>
bool
Box<ITV>::Status::ascii_load(std::istream& s) {
  // Reconstruct the three status assertions through their setters, then check
  // the resulting flag combination; extraction proceeds incrementally.
  using namespace Implementation::Boxes;
  PPL_UNINITIALIZED(bool, positive);

  if (!get_field(s, Implementation::Boxes::empty_up_to_date, positive)) {
    return false;
  }
  if (positive) {
    set_empty_up_to_date();
  }
  else {
    reset_empty_up_to_date();
  }

  if (!get_field(s, Implementation::Boxes::empty, positive)) {
    return false;
  }
  if (positive) {
    set_empty();
  }
  else {
    reset_empty();
  }
  if (!get_field(s, universe, positive)) {
    return false;
  }
  if (positive) {
    set_universe();
  }
  else {
    reset_universe();
  }

  return OK();
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_BOX_STATUS_INLINES_HH)
