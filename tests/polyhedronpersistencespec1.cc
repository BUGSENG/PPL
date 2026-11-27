/* Polyhedral persistence and representation-invariant controls.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <sstream>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001373
  @verifies PPL-SPEC-001375
*/
const Variable x(0);
/*!
  @verifies PPL-SPEC-001373
  @verifies PPL-SPEC-001375
*/
const Variable y(1);

/*!
  @verifies PPL-SPEC-001373
  @verifies PPL-SPEC-001375
*/
template <typename P>
std::string
representation(const P& value) {
  std::ostringstream output;
  value.ascii_dump(output);
  return output.str();
}

/*!
  @verifies PPL-SPEC-001373
  @verifies PPL-SPEC-001375
*/
bool
replace_once(std::string& text, const std::string& from,
             const std::string& to) {
  const std::string::size_type pos = text.find(from);
  if (pos == std::string::npos) {
    return false;
  }
  text.replace(pos, from.size(), to);
  return true;
}

/*!
  @verifies PPL-SPEC-001373
  @verifies PPL-SPEC-001375
*/
template <typename P>
bool
rejects(const std::string& text) {
  std::istringstream input(text);
  P loaded(3);
  // A failed load permits destruction; no query of the partial value follows.
  return !loaded.ascii_load(input);
}

/*! Values round-trip with either topology and pending or minimized caches.
 * @verifies PPL-SPEC-001373
 * @verifies PPL-SPEC-001375
 */
template <typename P>
bool
valid_reload_histories() {
  for (dimension_type n : {0U, 1U, 2U}) {
    for (unsigned shape = 0; shape != 4; ++shape) {
      for (unsigned history = 0; history != 5; ++history) {
        P source(n, shape == 0 ? EMPTY : UNIVERSE);
        if (n != 0 && shape >= 2) {
          source.add_constraint(2 * x >= 1);
          if (shape == 3) {
            source.add_constraint(3 * x <= 7);
          }
        }
        if (n > 1 && shape >= 2) {
          source.add_constraint(x - y <= 1);
        }
        if (history == 1) {
          source.minimized_constraints();
        }
        if (history == 2) {
          source.minimized_generators();
        }
        if (history >= 3) {
          source.minimized_constraints();
          source.minimized_generators();
        }
        if (history == 3 && n != 0) {
          source.add_constraint(x <= 5);
        }
        if (history == 4 && n != 0 && !source.is_empty()) {
          source.add_generator(point(2 * x));
        }
        const std::string before = representation(source);
        std::istringstream input(before);
        P loaded(3, EMPTY);
        if (!loaded.ascii_load(input) || !loaded.OK() ||
            loaded.space_dimension() != n ||
            representation(source) != before || loaded != source) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! A loaded record cannot change the receiving concrete topology.
 * @verifies PPL-SPEC-001373
 */
bool
cross_topology_loads_are_rejected() {
  C_Polyhedron closed(1);
  closed.add_constraint(x >= 0);
  NNC_Polyhedron nnc(1);
  nnc.add_constraint(x > 0);
  return rejects<C_Polyhedron>(representation(nnc)) &&
         rejects<NNC_Polyhedron>(representation(closed));
}

/*! Each internal system must retain the receiving concrete topology.
 * @verifies PPL-SPEC-001373
 */
template <typename P, typename Q>
bool
generator_topology_is_checked_independently() {
  P source(1);
  Q other(1);
  source.add_constraint(x == 0);
  other.add_constraint(x == 0);
  source.minimized_generators();
  other.minimized_generators();
  std::string text = representation(source);
  const std::string replacement = representation(other);
  const auto first = text.find("\ngen_sys "), last = text.find("\nsat_c\n");
  const auto begin = replacement.find("\ngen_sys ");
  const auto end = replacement.find("\nsat_c\n");
  if (first == std::string::npos || last == std::string::npos ||
      begin == std::string::npos || end == std::string::npos) {
    return false;
  }
  text.replace(first, last - first, replacement.substr(begin, end - begin));
  return rejects<P>(text);
}

/*! @verifies PPL-SPEC-001373 */
bool
mixed_internal_topologies_are_rejected() {
  return generator_topology_is_checked_independently<C_Polyhedron,
                                                     NNC_Polyhedron>() &&
         generator_topology_is_checked_independently<NNC_Polyhedron,
                                                     C_Polyhedron>();
}

/*! Header, status, extent and incomplete-record contradictions are rejected.
 * @verifies PPL-SPEC-001373
 * @verifies PPL-SPEC-001375
 */
bool
malformed_metadata_is_rejected() {
  C_Polyhedron source(1);
  source.add_constraint(x == 0);
  source.minimized_constraints();
  source.minimized_generators();
  const std::string good = representation(source);
  std::string bad = good;
  if (!replace_once(bad, "space_dim 1", "space_dim 2") ||
      !rejects<C_Polyhedron>(bad)) {
    return false;
  }
  bad = good;
  if (!replace_once(bad, "+CS", "-CS") || !rejects<C_Polyhedron>(bad)) {
    return false;
  }
  bad = good;
  if (!replace_once(bad, "con_sys (up-to-date)", "con_sys (not_up-to-date)")
      || !rejects<C_Polyhedron>(bad)) {
    return false;
  }
  bad = good;
  std::ostringstream reserved;
  reserved << "space_dim " << not_a_dimension();
  if (!replace_once(bad, "space_dim 1", reserved.str()) ||
      !rejects<C_Polyhedron>(bad)) {
    return false;
  }
  for (std::string::size_type size :
       {std::string::size_type(0), good.size() / 2, good.rfind("sat_g")}) {
    if (size == std::string::npos ||
        !rejects<C_Polyhedron>(good.substr(0, size))) {
      return false;
    }
  }
  return true;
}

/*! A current saturation matrix must match the decoded base systems.
 * @verifies PPL-SPEC-001373
 */
bool
current_saturation_width_is_checked_before_contents() {
  C_Polyhedron source(1);
  source.add_constraint(x >= 0);
  source.add_constraint(x <= 2);
  source.minimized_constraints();
  source.minimized_generators();
  std::string text = representation(source);
  const char* label = text.find("+SC") != std::string::npos ? "sat_c" : "sat_g";
  const auto section = text.find(std::string("\n") + label + "\n");
  if (section == std::string::npos) {
    return false;
  }
  const auto header = text.find('\n', section + 1) + 1;
  const auto body = text.find('\n', header);
  if (body == std::string::npos) {
    return false;
  }
  std::istringstream shape(text.substr(header, body - header));
  dimension_type rows{}, columns{};
  char x_separator{};
  if (!(shape >> rows >> x_separator >> columns) || x_separator != 'x') {
    return false;
  }
  text.replace(header, body - header,
               std::to_string(rows) + " x " + std::to_string(columns + 1)
                 + "\nbody");
  C_Polyhedron loaded;
  std::istringstream input(text);
  std::string next;
  return !loaded.ascii_load(input) && (input >> next) && next == "body";
}

/*! Individually valid but incompatible authoritative descriptions are
 * invalid.
 * @verifies PPL-SPEC-001373
 * @verifies PPL-SPEC-001375
 */
bool
conflicting_dual_descriptions_are_rejected() {
  C_Polyhedron zero(1), one(1);
  zero.add_constraint(x == 0);
  one.add_constraint(x == 1);
  zero.minimized_constraints();
  zero.minimized_generators();
  one.minimized_generators();
  std::string text = representation(zero);
  const std::string other = representation(one);
  if (!replace_once(text, "+CM", "-CM") ||
      !replace_once(text, "+GM", "-GM")) {
    return false;
  }
  // Do not let cached saturation or a minimality claim detect the conflict.
  replace_once(text, "+SC", "-SC");
  replace_once(text, "+SG", "-SG");
  const auto first = text.find("\ngen_sys ");
  const auto last = text.find("\nsat_c\n");
  const auto begin = other.find("\ngen_sys ");
  const auto end = other.find("\nsat_c\n");
  if (first == std::string::npos || last == std::string::npos ||
      begin == std::string::npos || end == std::string::npos) {
    return false;
  }
  text.replace(first, last - first, other.substr(begin, end - begin));
  return rejects<C_Polyhedron>(text);
}

/*! Requiring nonemptiness checks pending restrictions without mutating
 * caches.
 * @verifies PPL-SPEC-001375
 */
template <typename P>
bool
pending_nonemptiness() {
  P source(1);
  source.add_constraint(x >= 1);
  source.minimized_constraints();
  source.minimized_generators();
  source.add_constraint(x <= 0);
  const std::string before = representation(source);
  if (!source.OK(false) || source.OK(true) ||
      representation(source) != before) {
    return false;
  }
  return source.is_empty();
}

/*!
  @verifies PPL-SPEC-001373
*/
bool
replace_first_row(std::string& text, const char* section,
                  bool negate_divisor) {
  const auto start = text.find(section);
  if (start == std::string::npos) {
    return false;
  }
  const auto first = text.find("\nsize ", start);
  if (first == std::string::npos) {
    return false;
  }
  const auto end = text.find('\n', first + 1);
  if (end == std::string::npos) {
    return false;
  }
  std::istringstream row(text.substr(first + 1, end - first - 1));
  std::string word;
  dimension_type size;
  if (!(row >> word >> size) || word != "size" || size == 0) {
    return false;
  }
  std::vector<Coefficient> coefficients(size);
  for (auto& value : coefficients) {
    if (!(row >> value)) {
      return false;
    }
  }
  std::string suffix;
  std::getline(row, suffix);
  if (negate_divisor) {
    coefficients[0] = -coefficients[0];
  } else {
    for (auto& value : coefficients) {
      value *= 2;
    }
  }
  std::ostringstream replacement;
  replacement << "size " << size;
  for (const auto& value : coefficients) {
    replacement << ' ' << value;
  }
  replacement << suffix;
  text.replace(first + 1, end - first - 1, replacement.str());
  return true;
}

/*! Encoded rows meet normalization and positive-divisor prerequisites.
 * @verifies PPL-SPEC-001373
 */
bool
malformed_rows_are_rejected() {
  C_Polyhedron source(1);
  source.add_constraint(x == 0);
  source.minimized_constraints();
  source.minimized_generators();
  const std::string good = representation(source);
  std::string bad = good;
  if (!replace_first_row(bad, "\ncon_sys ", false) ||
      !rejects<C_Polyhedron>(bad)) {
    return false;
  }
  bad = good;
  return replace_first_row(bad, "\ngen_sys ", true) &&
         rejects<C_Polyhedron>(bad);
}

/*!
  \brief Check closed reload histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001373
*/
bool
closed_reload_histories() {
  return valid_reload_histories<C_Polyhedron>();
}

/*!
  \brief Check nnc reload histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001373
*/
bool
nnc_reload_histories() {
  return valid_reload_histories<NNC_Polyhedron>();
}

/*!
  \brief Check closed pending nonemptiness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001373
*/
bool
closed_pending_nonemptiness() {
  return pending_nonemptiness<C_Polyhedron>();
}

/*!
  \brief Check nnc pending nonemptiness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001373
*/
bool
nnc_pending_nonemptiness() {
  return pending_nonemptiness<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
DO_TEST(closed_reload_histories);
DO_TEST(nnc_reload_histories);
DO_TEST(cross_topology_loads_are_rejected);
DO_TEST(mixed_internal_topologies_are_rejected);
DO_TEST(malformed_metadata_is_rejected);
DO_TEST(current_saturation_width_is_checked_before_contents);
DO_TEST(malformed_rows_are_rejected);
DO_TEST(conflicting_dual_descriptions_are_rejected);
DO_TEST(closed_pending_nonemptiness);
DO_TEST(nnc_pending_nonemptiness);
END_MAIN
