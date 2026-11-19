/* Test conversion of mutable coefficient iterators to const views.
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
#include <array>
#include <iterator>
#include <type_traits>
#include <utility>

namespace {

/*!
  \brief Check coefficient cursor conversion preserves position, constness
    and borrowed identity.
  @verifies PPL-SPEC-000632
  @verifies PPL-SPEC-000633
  @verifies PPL-SPEC-000635
  @verifies PPL-SPEC-000636
  @verifies PPL-SPEC-000655
*/
using Literal_Row = std::array<int, 3>;
/*!
  \brief Check coefficient cursor conversion preserves position, constness
    and borrowed identity.
  @verifies PPL-SPEC-000632
  @verifies PPL-SPEC-000633
  @verifies PPL-SPEC-000635
  @verifies PPL-SPEC-000636
  @verifies PPL-SPEC-000655
*/
const Literal_Row initial = {{7, -5, 11}};

/*!
  \brief Check coefficient cursor conversion preserves position, constness
    and borrowed identity.
  \tparam Number Scalar or control type selected for this verification
    family.
  \param row Row compared with independently specified coefficient values.
  @verifies PPL-SPEC-000632
  @verifies PPL-SPEC-000633
  @verifies PPL-SPEC-000635
  @verifies PPL-SPEC-000636
  @verifies PPL-SPEC-000655
*/
template <typename Number>
void
fill(DB_Row<Number>& row) {
  for (dimension_type i = 0; i != initial.size(); ++i) {
    assign_r(row[i], initial[i], ROUND_NOT_NEEDED);
  }
}

/*!
  \brief Check coefficient cursor conversion preserves position, constness
    and borrowed identity.
  \tparam T Scalar or control type selected for this verification family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000632
  @verifies PPL-SPEC-000633
  @verifies PPL-SPEC-000635
  @verifies PPL-SPEC-000636
  @verifies PPL-SPEC-000655
*/
template <typename T>
bool
positions() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  using Mutable = typename DB_Row<Number>::iterator;
  using Read_Only = typename DB_Row<Number>::const_iterator;
  using Reference = decltype(*std::declval<Read_Only>());
  static_assert(std::is_same<Reference, const Number&>::value,
                "Converted iterator must dereference to const Number&.");
  static_assert(std::is_same<decltype(std::declval<Read_Only>().operator->()),
                             const Number*>::value,
                "Converted iterator must expose a const pointer.");
  static_assert(
    !std::is_assignable<Reference, Number>::value,
    "The coefficient must not be writable through the const view.");
  DB_Matrix<Number> matrix(3);
  DB_Row<Number>& row = matrix[1];
  fill(row);
  const DB_Row<Number>& constant = row;
  for (dimension_type i = 0; i <= initial.size(); ++i) {
    const Mutable source = row.begin() + i;
    const Read_Only converted(source);
    if (converted != constant.begin() + i || converted != source ||
        converted - row.begin() != static_cast<std::ptrdiff_t>(i)) {
      return false;
    }
    // End participates only in comparison and same-array arithmetic.
    if (i != initial.size() &&
        (*converted != initial[i] || &*converted != &row[i] ||
         converted.operator->() != source.operator->())) {
      return false;
    }
  }
  return Read_Only(row.end()) == constant.end();
}

/*!
  \brief Check coefficient cursor conversion preserves position, constness
    and borrowed identity.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000632
  @verifies PPL-SPEC-000633
  @verifies PPL-SPEC-000635
  @verifies PPL-SPEC-000636
  @verifies PPL-SPEC-000655
*/
bool
begin_middle_and_end_preserve_position_and_constness() {
  return positions<int>() && positions<mpz_class>() && positions<mpq_class>();
}

/*!
  \brief Check coefficient cursor conversion preserves position, constness
    and borrowed identity.
  \tparam T Scalar or control type selected for this verification family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000632
  @verifies PPL-SPEC-000633
  @verifies PPL-SPEC-000635
  @verifies PPL-SPEC-000636
  @verifies PPL-SPEC-000655
*/
template <typename T>
bool
live_view() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  DB_Matrix<Number> matrix(3);
  DB_Row<Number>& row = matrix[1];
  fill(row);
  const typename DB_Row<Number>::const_iterator first(row.begin());
  const typename DB_Row<Number>::const_iterator middle(row.begin() + 1);
  const Number snapshot(*middle);
  assign_r(row[1], -41, ROUND_NOT_NEEDED);
  return *first == 7 && first[2] == 11 && *middle == -41 && snapshot == -5 &&
         &*middle == &row[1] && matrix.OK();
}

/*!
  \brief Check coefficient cursor conversion preserves position, constness
    and borrowed identity.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000632
  @verifies PPL-SPEC-000633
  @verifies PPL-SPEC-000635
  @verifies PPL-SPEC-000636
  @verifies PPL-SPEC-000655
*/
bool
converted_const_views_follow_legal_owner_updates() {
  return live_view<int>() && live_view<mpz_class>() && live_view<mpq_class>();
}

/*!
  \brief Check coefficient cursor conversion preserves position, constness
    and borrowed identity.
  \tparam T Scalar or control type selected for this verification family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000632
  @verifies PPL-SPEC-000633
  @verifies PPL-SPEC-000635
  @verifies PPL-SPEC-000636
  @verifies PPL-SPEC-000655
*/
template <typename T>
bool
singleton() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  DB_Matrix<Number> matrix(1);
  DB_Row<Number>& row = matrix[0];
  assign_r(row[0], -17, ROUND_NOT_NEEDED);
  typename DB_Row<Number>::const_iterator cursor(row.begin());
  const typename DB_Row<Number>::const_iterator finish(row.end());
  if (cursor == finish || *cursor != -17 || &*cursor != &row[0]) {
    return false;
  }
  const typename DB_Row<Number>::const_iterator saved = cursor++;
  return *saved == -17 && cursor == finish && finish - saved == 1;
}

/*!
  \brief Check coefficient cursor conversion preserves position, constness
    and borrowed identity.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000632
  @verifies PPL-SPEC-000633
  @verifies PPL-SPEC-000635
  @verifies PPL-SPEC-000636
  @verifies PPL-SPEC-000655
*/
bool
singleton_conversion_keeps_the_distinct_end_position() {
  return singleton<int>() && singleton<mpz_class>() && singleton<mpq_class>();
}

} // namespace

BEGIN_MAIN
DO_TEST(begin_middle_and_end_preserve_position_and_constness);
DO_TEST(converted_const_views_follow_legal_owner_updates);
DO_TEST(singleton_conversion_keeps_the_distinct_end_position);
END_MAIN
