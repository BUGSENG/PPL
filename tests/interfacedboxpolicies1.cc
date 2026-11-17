/* Regression matrix for the boxes offered by language interfaces.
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
#include "interfaced_boxes.hh"
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

static_assert(!Z_Box_Interval_Info_Policy::cache_normalized &&
              !Floating_Point_Box_Interval_Info_Policy::cache_normalized &&
              !Native_Integer_Box_Interval_Info_Policy::cache_normalized);
static_assert(!Z_Box_Interval_Info_Policy::check_empty_result &&
              !Floating_Point_Box_Interval_Info_Policy::check_empty_result &&
              !Native_Integer_Box_Interval_Info_Policy::check_empty_result);

/*!
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000951
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000977
*/
template <typename Interval>
bool
encloses(const Interval& interval, const mpq_class& point) {
  if (interval.is_empty()) {
    return false;
  }
  if (!interval.lower_is_boundary_infinity()) {
    mpq_class lower;
    assign_r(lower, interval.lower(), ROUND_NOT_NEEDED);
    if (lower > point || (lower == point && interval.lower_is_open())) {
      return false;
    }
  }
  if (!interval.upper_is_boundary_infinity()) {
    mpq_class upper;
    assign_r(upper, interval.upper(), ROUND_NOT_NEEDED);
    if (upper < point || (upper == point && interval.upper_is_open())) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000951
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000977
*/
template <typename Box_Type>
bool
check_alias(const char* name, bool open, bool special) {
  using Interval = typename Box_Type::interval_type;
  using Info = typename Interval::info_type;
  using Boundary = typename Interval::boundary_type;
  static_assert(std::is_same_v<typename Native_Checked_To_Wrapper<Boundary>::Policy,
                               Check_Overflow_Policy<Boundary>>);
  static_assert(std::is_same_v<typename Native_Checked_From_Wrapper<Boundary>::Policy,
                               Checked_Number_Transparent_Policy<Boundary>>);
  if (Info::store_open != open || Info::store_special != special ||
      !Info::cache_empty || !Info::cache_singleton ||
      !Info::may_be_empty || Info::may_contain_infinity || Info::check_inexact) {
    return false;
  }
  const std::vector<mpq_class> points = {
    -256, -129, -128, -1, mpq_class(-1, 3), 0, mpq_class(1, 3), 1,
    127, 128, 255, 256, mpq_class(mpz_class(1) << 63),
    mpq_class(mpz_class(1) << 64), mpq_class(mpz_class(1) << 130),
    mpq_class(-(mpz_class(1) << 130))
  };
  for (const mpq_class& point : points) {
    Interval interval(point);
    Box_Type value(1);
    value.set_interval(Variable(0), interval);
    if (!encloses(value.get_interval(Variable(0)), point)) {
      nout << name << " fails to enclose " << point << '\n';
      return false;
    }
    Box_Type copy(value);
    copy.intersection_assign(value);
    if (copy != value) {
      return false;
    }
    Box_Type empty(1, EMPTY);
    empty.upper_bound_assign(value);
    if (empty != value) {
      return false;
    }
  }
  const Interval zero(mpq_class(0));
  const Interval one(mpq_class(1));
  for (const dimension_type dimension : {1U, 2U}) {
    Box_Type empty(dimension, EMPTY);
    empty.set_interval(Variable(0), zero);
    if (empty.is_empty() != (dimension >= 2)) {
      return false;
    }
    Box_Type nonempty(dimension);
    nonempty.set_interval(Variable(0), zero);
    if (nonempty.is_empty() || !encloses(nonempty.get_interval(Variable(0)), 0)) {
      return false;
    }
  }
  Box_Type left(1);
  left.set_interval(Variable(0), zero);
  Box_Type right(1);
  right.set_interval(Variable(0), one);
  Box_Type joined(left);
  joined.upper_bound_assign(right);
  if (!encloses(joined.get_interval(Variable(0)), 0) ||
      !encloses(joined.get_interval(Variable(0)), 1)) {
    return false;
  }
  Box_Type intersection(left);
  intersection.intersection_assign(right);
  if (!intersection.is_empty()) {
    return false;
  }
  const Box_Type empty(1, EMPTY);
  const Box_Type saved_left(left);
  left.upper_bound_assign(empty);
  if (left != saved_left) {
    return false;
  }
  left.intersection_assign(empty);
  if (!left.is_empty()) {
    return false;
  }
  left.intersection_assign(right);
  if (!left.is_empty()) {
    return false;
  }
  Box_Type dimension_zero(0);
  const Box_Type another_dimension_zero(0);
  dimension_zero.intersection_assign(another_dimension_zero);
  dimension_zero.upper_bound_assign(another_dimension_zero);
  if (dimension_zero.is_empty()) {
    return false;
  }
  unsigned rejected = 0;
  const Box_Type saved(right);
  try {
    right.set_interval(Variable(1), zero);
  } catch (const std::invalid_argument&) {
    ++rejected;
  }
  try {
    right.intersection_assign(dimension_zero);
  } catch (const std::invalid_argument&) {
    ++rejected;
  }
  try {
    right.upper_bound_assign(dimension_zero);
  } catch (const std::invalid_argument&) {
    ++rejected;
  }
  try {
    right.get_interval(Variable(1));
  } catch (const std::invalid_argument&) {
    ++rejected;
  }
  if (rejected != 4 || right != saved) {
    return false;
  }
  nout << name << ": " << points.size() * 3 << " rational checks and structural controls\n";
  return true;
}

/*! \brief Checks all configured binding aliases with an exact rational oracle.
  @verifies PPL-SPEC-000701 Checks preset endpoint and metadata policies.
  @verifies PPL-SPEC-000711 Checks outward enclosure of finite rational inputs.
  @verifies PPL-SPEC-000951 Checks the configured Cartesian box instantiations.
  @verifies PPL-SPEC-000953 Checks independent box copies.
  @verifies PPL-SPEC-000957 Checks interval access for the chosen coordinate.
  @verifies PPL-SPEC-000958 Checks replacement, empty recovery and invalid indices.
  @verifies PPL-SPEC-000976 Checks intersection with a distinct equal box.
  @verifies PPL-SPEC-000977 Checks joining an empty box with an initialized box.
*/
bool
interfaced_aliases_preserve_rational_enclosures() {
  bool ok = check_alias<Rational_Box>("Rational_Box", true, true);
#define CHECK_ALIAS(type, open, special) \
  ok = check_alias<type>(#type, open, special) && ok
  CHECK_ALIAS(Z_Box, false, true);
  CHECK_ALIAS(Int8_Box, false, true);
  CHECK_ALIAS(Int16_Box, false, true);
  CHECK_ALIAS(Int32_Box, false, true);
  CHECK_ALIAS(Int64_Box, false, true);
  CHECK_ALIAS(Uint8_Box, false, true);
  CHECK_ALIAS(Uint16_Box, false, true);
  CHECK_ALIAS(Uint32_Box, false, true);
  CHECK_ALIAS(Uint64_Box, false, true);
#if PPL_SUPPORTED_FLOAT
  CHECK_ALIAS(Float_Box, true, false);
#endif
#if PPL_SUPPORTED_DOUBLE
  CHECK_ALIAS(Double_Box, true, false);
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  CHECK_ALIAS(Long_Double_Box, true, false);
#endif
#undef CHECK_ALIAS
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(interfaced_aliases_preserve_rational_enclosures);
END_MAIN
