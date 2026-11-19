/* Test explicit H79 copy assignment, snapshots and sorting.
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
#include "H79_Certificate_defs.hh"
#include <algorithm>
#include <vector>

namespace {

/*!
  \brief Check h79 assignment copies both rank components.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001371
*/
bool
h79_assignment_copies_both_rank_components() {
  const Variable A(0);
  C_Polyhedron interval(1);
  interval.add_constraint(A >= 0);
  interval.add_constraint(A <= 1);
  C_Polyhedron ray(1);
  ray.add_constraint(A >= 0);
  const C_Polyhedron line(1), scalar(0);
  const H79_Certificate interval_rank(interval), ray_rank(ray);
  const H79_Certificate line_rank(line), scalar_rank(scalar);
  H79_Certificate value;
  // Literal ranks are interval(1,2), ray(1,1), line(1,0), scalar(0,0).
  if (&(value = interval_rank) != &value ||
      value.compare(interval_rank) != 0 || value.compare(ray_rank) != 1) {
    return false;
  }
  value = ray_rank;
  if (value.compare(ray_rank) != 0 || value.compare(interval_rank) != -1 ||
      value.compare(line_rank) != 1) {
    return false;
  }
  value = line_rank;
  if (value.compare(line_rank) != 0 || value.compare(ray_rank) != -1) {
    return false;
  }
  value = scalar_rank;
  return value.compare(scalar_rank) == 0 && value.compare(line_rank) == -1 &&
         interval_rank.compare(ray_rank) == 1;
}

/*!
  \brief Check h79 self and chained assignment preserve owned snapshots.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001371
*/
bool
h79_self_and_chained_assignment_preserve_owned_snapshots() {
  const Variable A(0);
  C_Polyhedron interval(1);
  interval.add_constraint(A >= 0);
  interval.add_constraint(A <= 1);
  const H79_Certificate original_rank(interval);
  H79_Certificate first, second;
  if (&(first = (second = original_rank)) != &first ||
      first.compare(original_rank) != 0 ||
      second.compare(original_rank) != 0) {
    return false;
  }
  const H79_Certificate& same_object = first;
  if (&(first = same_object) != &first || first.compare(original_rank) != 0) {
    return false;
  }
  // Changing the geometry to {0} changes its rank to(0,1), but not snapshots.
  interval.add_constraint(A <= 0);
  const H79_Certificate point_rank(interval);
  second = point_rank;
  return first.compare(original_rank) == 0 &&
         first.compare(point_rank) == 1 && second.compare(point_rank) == 0 &&
         second.compare(original_rank) == -1;
}

/*!
  \brief Check certificate sorting preserves total order and equivalence.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001371
*/
bool
certificate_sorting_preserves_total_order_and_equivalence() {
  const Variable A(0);
  C_Polyhedron interval(1);
  interval.add_constraint(A >= 0);
  interval.add_constraint(A <= 1);
  C_Polyhedron ray(1);
  ray.add_constraint(A >= 0);
  const C_Polyhedron scalar(0), line(1);
  std::vector<H79_Certificate> certificates;
  certificates.emplace_back(interval);
  certificates.emplace_back();
  certificates.emplace_back(line);
  certificates.emplace_back(ray);
  certificates.emplace_back(scalar);
  const H79_Certificate::Compare before;
  std::sort(certificates.begin(), certificates.end(), before);
  unsigned equivalent_pairs = 0;
  for (std::size_t i = 0; i != certificates.size(); ++i) {
    if (before(certificates[i], certificates[i])) {
      return false;
    }
    for (std::size_t j = i + 1; j != certificates.size(); ++j) {
      const int forward = certificates[i].compare(certificates[j]);
      const int backward = certificates[j].compare(certificates[i]);
      if (forward != -backward || before(certificates[j], certificates[i]) ||
          before(certificates[i], certificates[j]) != (forward == 1)) {
        return false;
      }
      if (forward == 0) {
        ++equivalent_pairs;
      }
    }
  }
  // Only the default and explicit zero-dimensional universe coincide.
  return equivalent_pairs == 1;
}

} // namespace

BEGIN_MAIN
DO_TEST(h79_assignment_copies_both_rank_components);
DO_TEST(h79_self_and_chained_assignment_preserve_owned_snapshots);
DO_TEST(certificate_sorting_preserves_total_order_and_equivalence);
END_MAIN
