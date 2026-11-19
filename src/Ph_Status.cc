/* Polyhedron::Status class implementation (non-inline functions).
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

#include "ppl-config.h"
#include "Polyhedron_defs.hh"
#include "assertions.hh"
#include <iostream>
#include <string>

namespace PPL = Parma_Polyhedra_Library;

namespace {

// These are the keywords that indicate the individual assertions.
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001605
  @satisfies PPL-SPEC-001606
*/
constexpr const char* zero_dim_univ = "ZE";
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001605
  @satisfies PPL-SPEC-001606
*/
constexpr const char* empty = "EM";
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001605
  @satisfies PPL-SPEC-001606
*/
constexpr const char* consys_min = "CM";
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001605
  @satisfies PPL-SPEC-001606
*/
constexpr const char* gensys_min = "GM";
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001605
  @satisfies PPL-SPEC-001606
*/
constexpr const char* consys_upd = "CS";
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001605
  @satisfies PPL-SPEC-001606
*/
constexpr const char* gensys_upd = "GS";
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001605
  @satisfies PPL-SPEC-001606
*/
constexpr const char* satc_upd = "SC";
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001605
  @satisfies PPL-SPEC-001606
*/
constexpr const char* satg_upd = "SG";
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001605
  @satisfies PPL-SPEC-001606
*/
constexpr const char* consys_pending = "CP";
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001605
  @satisfies PPL-SPEC-001606
*/
constexpr const char* gensys_pending = "GP";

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

  \relates Parma_Polyhedra_Library::Polyhedron::Status
  @satisfies PPL-SPEC-001606
*/
bool
get_field(std::istream& s, const char* keyword, bool& positive) {
  std::string str;
  if (!(s >> str)
      || ((str[0] != '+') && (str[0] != '-'))
      || (str.substr(1) != keyword)) {
    return false;
  }
  positive = (str[0] == '+');
  return true;
}

} // namespace

/*!
  @satisfies PPL-SPEC-001605 */
void
PPL::Polyhedron::Status::ascii_dump(std::ostream& s) const {
  // Write the signed status fields in the fixed order expected by ascii_load,
  // preserving the paired description, pending-row and saturation metadata.
  s << (test_zero_dim_univ() ? '+' : '-') << zero_dim_univ << ' '
    << (test_empty() ? '+' : '-') << empty << ' '
    << ' '
    << (test_c_minimized() ? '+' : '-') << consys_min << ' '
    << (test_g_minimized() ? '+' : '-') << gensys_min << ' '
    << ' '
    << (test_c_up_to_date() ? '+' : '-') << consys_upd << ' '
    << (test_g_up_to_date() ? '+' : '-') << gensys_upd << ' '
    << ' '
    << (test_c_pending() ? '+' : '-') << consys_pending << ' '
    << (test_g_pending() ? '+' : '-') << gensys_pending << ' '
    << ' '
    << (test_sat_c_up_to_date() ? '+' : '-') << satc_upd << ' '
    << (test_sat_g_up_to_date() ? '+' : '-') << satg_upd << ' ';
}

PPL_OUTPUT_DEFINITIONS_ASCII_ONLY(Polyhedron::Status)

/*!
  @satisfies PPL-SPEC-001606
*/
bool
PPL::Polyhedron::Status::ascii_load(std::istream& s) {
  // Read signed fields in producer order, reconstructing dependent status bits
  // through their setters. Finally check the resulting status and the separate
  // zero-dimensional assertion.
  flags = ZERO_DIM_UNIV;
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

  if (!get_field(s, consys_min, positive)) {
    return false;
  }
  if (positive) {
    set_c_minimized();
  }
  else {
    reset_c_minimized();
  }

  if (!get_field(s, gensys_min, positive)) {
    return false;
  }
  if (positive) {
    set_g_minimized();
  }
  else {
    reset_g_minimized();
  }

  if (!get_field(s, consys_upd, positive)) {
    return false;
  }
  if (positive) {
    set_c_up_to_date();
  }
  else {
    reset_c_up_to_date();
  }

  if (!get_field(s, gensys_upd, positive)) {
    return false;
  }
  if (positive) {
    set_g_up_to_date();
  }
  else {
    reset_g_up_to_date();
  }

  if (!get_field(s, consys_pending, positive)) {
    return false;
  }
  if (positive) {
    set_c_pending();
  }
  else {
    reset_c_pending();
  }

  if (!get_field(s, gensys_pending, positive)) {
    return false;
  }
  if (positive) {
    set_g_pending();
  }
  else {
    reset_g_pending();
  }

  if (!get_field(s, satc_upd, positive)) {
    return false;
  }
  if (positive) {
    set_sat_c_up_to_date();
  }
  else {
    reset_sat_c_up_to_date();
  }

  if (!get_field(s, satg_upd, positive)) {
    return false;
  }
  if (positive) {
    set_sat_g_up_to_date();
  }
  else {
    reset_sat_g_up_to_date();
  }

  // Check the serialized zero-dimensional assertion and status invariants.
  if (zero_dim_univ_field) {
    return test_zero_dim_univ();
  }
  return !test_zero_dim_univ() && OK();
}

/*!
  @satisfies PPL-SPEC-001604 */
bool
PPL::Polyhedron::Status::OK() const {
// Check consistency of the stored certificates without recomputing domain
// values: minimized descriptions must be current, and pending descriptions
// must satisfy the shared incidence-state restrictions.
#ifndef NDEBUG
  using std::endl;
  using std::cerr;
#endif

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
      cerr << "The empty flag is incompatible with any other one."
           << endl;
#endif
      return false;
    }
  }

  if ((test_sat_c_up_to_date() || test_sat_g_up_to_date())
      && !(test_c_up_to_date() && test_g_up_to_date())) {
#ifndef NDEBUG
    cerr <<
      "If a saturation matrix is up-to-date, constraints and\n"
      "generators have to be both up-to-date."
         << endl;
#endif
    return false;
  }

  if (test_c_minimized() && !test_c_up_to_date()) {
#ifndef NDEBUG
    cerr << "If constraints are minimized they must be up-to-date."
         << endl;
#endif
    return false;
  }

  if (test_g_minimized() && !test_g_up_to_date()) {
#ifndef NDEBUG
    cerr << "If generators are minimized they must be up-to-date."
         << endl;
#endif
    return false;
  }

  if (test_c_pending() && test_g_pending()) {
#ifndef NDEBUG
    cerr << "There cannot be both pending constraints and pending generators."
         << endl;
#endif
    return false;
  }

  if (test_c_pending() || test_g_pending()) {
    if (!test_c_minimized() || !test_g_minimized()) {
#ifndef NDEBUG
    cerr <<
      "If there are pending constraints or generators, constraints\n"
      "and generators must be minimized."
         << endl;
#endif
      return false;
    }

    if (!test_sat_c_up_to_date() && !test_sat_g_up_to_date()) {
#ifndef NDEBUG
    cerr <<
      "If there are pending constraints or generators, there must\n"
      "be at least a saturation matrix up-to-date."
         << endl;
#endif
      return false;
    }
  }

  // Any other case is OK.
  return true;
}
