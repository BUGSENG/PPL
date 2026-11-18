/* Testing widening-function delegation.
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

#include "ppl_test.hh"
#include <stdexcept>

namespace {

/*!
  @verifies PPL-SPEC-001571
  @verifies PPL-SPEC-001572
*/
struct Selected_Failure {};

/*!
  @verifies PPL-SPEC-001572
*/
struct Limiter {
  /*!
    @verifies PPL-SPEC-001572
  */
  explicit Limiter(int value) : value(value) {
  }

  /*!
    @verifies PPL-SPEC-001572
  */
  Limiter(const Limiter&) = delete;
  int value;
};

/*!
  @verifies PPL-SPEC-001571
  @verifies PPL-SPEC-001572
*/
struct Recording_Pointset {
  /*!
    @verifies PPL-SPEC-001571
    @verifies PPL-SPEC-001572
  */
  Recording_Pointset() = default;
  /*!
    @verifies PPL-SPEC-001571
    @verifies PPL-SPEC-001572
  */
  Recording_Pointset(const Recording_Pointset&) = delete;
  const Recording_Pointset* source = nullptr;
  const Limiter* limiter = nullptr;
  unsigned* token = nullptr;
  unsigned calls = 0;
  int selected = 0;

  /*!
    @verifies PPL-SPEC-001571
    @verifies PPL-SPEC-001572
  */
  void
  first(const Recording_Pointset& y, unsigned* tp) {
    source = &y;
    token = tp;
    ++calls;
    selected = 1;
    if (tp != nullptr) {
      ++*tp;
    }
  }

  /*!
    @verifies PPL-SPEC-001571
  */
  void
  second(const Recording_Pointset& y, unsigned* tp) {
    first(y, tp);
    selected = 2;
  }

  /*!
    @verifies PPL-SPEC-001571
  */
  void
  failing(const Recording_Pointset& y, unsigned* tp) {
    first(y, tp);
    throw Selected_Failure();
  }

  /*!
    @verifies PPL-SPEC-001572
  */
  void
  limited(const Recording_Pointset& y, const Limiter& cs, unsigned* tp) {
    first(y, tp);
    limiter = &cs;
    selected = cs.value;
  }

  /*!
    @verifies PPL-SPEC-001572
  */
  void
  limited_failure(const Recording_Pointset& y, const Limiter& cs,
                  unsigned* tp) {
    limited(y, cs, tp);
    throw Selected_Failure();
  }
};

/*! @verifies PPL-SPEC-001571 */
bool
selected_method_and_exact_arguments_are_forwarded_once() {
  Recording_Pointset x, y;
  unsigned tokens = 7;
  const Widening_Function<Recording_Pointset> first(
    &Recording_Pointset::first);
  const auto copied(first);
  copied(x, y, &tokens);
  if (x.source != &y || x.token != &tokens || x.calls != 1 ||
      x.selected != 1 || tokens != 8 || y.calls != 0) {
    return false;
  }
  const auto second = widen_fun_ref(&Recording_Pointset::second);
  second(x, y);
  return x.calls == 2 && x.selected == 2 && x.token == nullptr && tokens == 8;
}

/*! @verifies PPL-SPEC-001571 */
bool
widening_exceptions_preserve_selected_method_effects() {
  Recording_Pointset x, y;
  unsigned tokens = 2;
  const auto fail = widen_fun_ref(&Recording_Pointset::failing);
  try {
    fail(x, y, &tokens);
  } catch (const Selected_Failure&) {
    return x.calls == 1 && x.source == &y && x.token == &tokens &&
           tokens == 3;
  }
  return false;
}

/*! @verifies PPL-SPEC-001572 */
bool
limiting_system_is_borrowed_without_copying_arguments() {
  Recording_Pointset x, y;
  Limiter limits(13);
  unsigned tokens = 3;
  const Limited_Widening_Function<Recording_Pointset, Limiter> direct(
    &Recording_Pointset::limited, limits);
  const auto copied(direct);
  copied(x, y, &tokens);
  if (x.calls != 1 || x.source != &y || x.limiter != &limits ||
      x.token != &tokens || x.selected != 13 || tokens != 4) {
    return false;
  }
  limits.value = -9;
  const auto factory = widen_fun_ref(&Recording_Pointset::limited, limits);
  factory(x, y);
  if (x.calls != 2 || x.limiter != &limits || x.selected != -9 ||
      x.token != nullptr || tokens != 4) {
    return false;
  }
  copied(x, y);
  return x.calls == 3 && x.limiter == &limits && x.selected == -9;
}

/*! @verifies PPL-SPEC-001572 */
bool
limited_widening_propagates_the_original_failure() {
  Recording_Pointset x, y;
  Limiter limits(11);
  const auto fail =
    widen_fun_ref(&Recording_Pointset::limited_failure, limits);
  try {
    fail(x, y);
  } catch (const Selected_Failure&) {
    return x.calls == 1 && x.source == &y && x.limiter == &limits &&
           x.token == nullptr && x.selected == 11 && limits.value == 11;
  }
  return false;
}

/*! @verifies PPL-SPEC-001571 */
bool
ordinary_wrapper_preserves_polyhedral_widening_direction() {
  const Variable A(0);
  C_Polyhedron previous(1), current(1), expected(1);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 2);
  expected.add_constraint(A >= 0);
  const auto widen = widen_fun_ref(&Polyhedron::H79_widening_assign);
  widen(current, previous);
  return current.OK() && current == expected &&
         previous.relation_with(point(A)).implies(
           Poly_Gen_Relation::subsumes()) &&
         !previous.relation_with(point(2 * A))
            .implies(Poly_Gen_Relation::subsumes());
}
} // namespace

BEGIN_MAIN
DO_TEST(selected_method_and_exact_arguments_are_forwarded_once);
DO_TEST(widening_exceptions_preserve_selected_method_effects);
DO_TEST(limiting_system_is_borrowed_without_copying_arguments);
DO_TEST(limited_widening_propagates_the_original_failure);
DO_TEST(ordinary_wrapper_preserves_polyhedral_widening_direction);
END_MAIN
