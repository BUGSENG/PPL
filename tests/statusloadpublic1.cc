/* Public domain regressions for serialized status consistency.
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
#include <sstream>
#include <string>
#include <type_traits>

namespace {

/*!
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001228
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001373
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001621
*/
template <typename Domain>
bool
round_trip(const Domain& source) {
  std::ostringstream output;
  source.ascii_dump(output);
  Domain target(1, EMPTY);
  std::istringstream input(output.str() + " TAIL");
  std::string tail;
  return target.ascii_load(input) && target == source &&
         target.space_dimension() == source.space_dimension() &&
         target.OK() && (input >> tail) && tail == "TAIL";
}

/*!
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001228
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001373
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001621
*/
template <typename Domain>
bool
valid_records() {
  for (dimension_type dimension : {0u, 1u, 2u}) {
    if (!round_trip(Domain(dimension, EMPTY)) ||
        !round_trip(Domain(dimension, UNIVERSE))) {
      return false;
    }
  }
  Domain constrained(2, UNIVERSE);
  constrained.add_constraint(Variable(0) == 2);
  constrained.add_constraint(Variable(1) == Variable(0) + 1);
  return round_trip(constrained);
}

/*!
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001228
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001373
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001621
*/
bool
replace_field(std::string& record, const std::string& keyword,
              bool positive) {
  for (char sign : {'+', '-'}) {
    const auto pos = record.find(std::string(1, sign) + keyword);
    if (pos != std::string::npos &&
        (pos + keyword.size() + 1 == record.size() ||
         record[pos + keyword.size() + 1] == ' ' ||
         record[pos + keyword.size() + 1] == '\n')) {
      record[pos] = positive ? '+' : '-';
      return true;
    }
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001228
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001373
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001621
*/
template <typename Domain>
bool
rejects_conflicting_zero_markers() {
  for (dimension_type dimension : {0u, 1u}) {
    Domain source(dimension, UNIVERSE);
    std::ostringstream output;
    source.ascii_dump(output);
    std::string record = output.str();
    // These universe fixtures have ZE positive exactly in dimension zero.
    if (!replace_field(record, "ZE", dimension != 0)) {
      return false;
    }
    Domain target(1, EMPTY);
    std::istringstream input(record);
    // Failed receivers are only destroyed: loading promises no rollback.
    if (target.ascii_load(input)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001228
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001373
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001621
*/
template <typename Domain>
bool
rejects_inconsistent_flag_words() {
  Domain source(1, UNIVERSE);
  std::ostringstream output;
  source.ascii_dump(output);
  std::string record = output.str();
  if (!replace_field(record, "ZE", false)) {
    return false;
  }
  if constexpr (std::is_same_v<Domain, Grid> ||
                std::is_same_v<Domain, C_Polyhedron> ||
                std::is_same_v<Domain, NNC_Polyhedron>) {
    // A minimized constraint/congruence description must also be current.
    if (!replace_field(record, "CM", true) ||
        !replace_field(record, "CS", false)) {
      return false;
    }
  } else {
    // Empty excludes either kind of feasible closure certificate.
    if (!replace_field(record, "EM", true)) {
      return false;
    }
    if constexpr (std::is_same_v<Domain, BD_Shape<mpq_class>> ||
                  std::is_same_v<Domain, BD_Shape<double>>) {
      if (!replace_field(record, "SPC", true)) {
        return false;
      }
    } else if (!replace_field(record, "SC", true)) {
      return false;
    }
  }
  Domain target(1, EMPTY);
  std::istringstream input(record);
  return !target.ascii_load(input);
}

/*! @verifies PPL-SPEC-001606
    @verifies PPL-SPEC-001611
    @verifies PPL-SPEC-001616
    @verifies PPL-SPEC-001621
    @verifies PPL-SPEC-001373
    @verifies PPL-SPEC-001262
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001228 */
bool
valid_full_domain_records_keep_their_meaning() {
  return valid_records<C_Polyhedron>() && valid_records<NNC_Polyhedron>() &&
         valid_records<Grid>() && valid_records<BD_Shape<mpq_class>>() &&
         valid_records<BD_Shape<double>>() &&
         valid_records<Octagonal_Shape<mpq_class>>() &&
         valid_records<Octagonal_Shape<double>>();
}

/*! @verifies PPL-SPEC-001606
    @verifies PPL-SPEC-001611
    @verifies PPL-SPEC-001616
    @verifies PPL-SPEC-001621
    @verifies PPL-SPEC-001373
    @verifies PPL-SPEC-001262
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001228 */
bool
reject_contradictory_zero_claims_through_public_loaders() {
  return rejects_conflicting_zero_markers<C_Polyhedron>() &&
         rejects_conflicting_zero_markers<NNC_Polyhedron>() &&
         rejects_conflicting_zero_markers<Grid>() &&
         rejects_conflicting_zero_markers<BD_Shape<mpq_class>>() &&
         rejects_conflicting_zero_markers<BD_Shape<double>>() &&
         rejects_conflicting_zero_markers<Octagonal_Shape<mpq_class>>() &&
         rejects_conflicting_zero_markers<Octagonal_Shape<double>>();
}

/*! @verifies PPL-SPEC-001606
    @verifies PPL-SPEC-001611
    @verifies PPL-SPEC-001616
    @verifies PPL-SPEC-001621
    @verifies PPL-SPEC-001373
    @verifies PPL-SPEC-001262
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001228 */
bool
reject_contradictory_cache_claims_through_public_loaders() {
  return rejects_inconsistent_flag_words<C_Polyhedron>() &&
         rejects_inconsistent_flag_words<NNC_Polyhedron>() &&
         rejects_inconsistent_flag_words<Grid>() &&
         rejects_inconsistent_flag_words<BD_Shape<mpq_class>>() &&
         rejects_inconsistent_flag_words<BD_Shape<double>>() &&
         rejects_inconsistent_flag_words<Octagonal_Shape<mpq_class>>() &&
         rejects_inconsistent_flag_words<Octagonal_Shape<double>>();
}

} // namespace

BEGIN_MAIN
DO_TEST(valid_full_domain_records_keep_their_meaning);
DO_TEST(reject_contradictory_zero_claims_through_public_loaders);
DO_TEST(reject_contradictory_cache_claims_through_public_loaders);
END_MAIN
