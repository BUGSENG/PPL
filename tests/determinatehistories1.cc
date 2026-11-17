/* Test copy-on-write wrappers and primary powerset histories.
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
#include <functional>
#include <stdexcept>
#include <vector>
#include <type_traits>
#include <utility>

namespace {

template <typename T>
concept Has_Pointset = requires(T&& value) {
  std::forward<T>(value).pointset();
};

/*!
  @verifies PPL-SPEC-001380
  @verifies PPL-SPEC-001382
  @verifies PPL-SPEC-001384
  @verifies PPL-SPEC-001388
  @verifies PPL-SPEC-001389
  @verifies PPL-SPEC-001390
*/
using Wrapped = Determinate<C_Polyhedron>;
/*!
  @verifies PPL-SPEC-001380
  @verifies PPL-SPEC-001382
  @verifies PPL-SPEC-001384
  @verifies PPL-SPEC-001388
  @verifies PPL-SPEC-001389
*/
using Finite_Union = Powerset<Wrapped>;

/*!
  @verifies PPL-SPEC-001380
  @verifies PPL-SPEC-001382
  @verifies PPL-SPEC-001384
  @verifies PPL-SPEC-001388
  @verifies PPL-SPEC-001389
  @verifies PPL-SPEC-001390
*/
C_Polyhedron
interval(int lower, int upper) {
  const Variable A(0);
  C_Polyhedron result(1);
  result.add_constraint(A >= lower);
  result.add_constraint(A <= upper);
  return result;
}

/*!
  @verifies PPL-SPEC-001380
  @verifies PPL-SPEC-001384
  @verifies PPL-SPEC-001388
  @verifies PPL-SPEC-001389
  @verifies PPL-SPEC-001390
*/
C_Polyhedron
literal_segment(int lower, int upper) {
  const Variable A(0);
  Generator_System generators;
  generators.insert(point(lower * A));
  generators.insert(point(upper * A));
  return C_Polyhedron(generators);
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 */
bool
shared_and_independent_equality_survive_detaching_mutations() {
  static_assert(Has_Pointset<Wrapped&>);
  static_assert(Has_Pointset<const Wrapped&>);
  static_assert(!Has_Pointset<Wrapped>);
  static_assert(!Has_Pointset<const Wrapped>);
  static_assert(std::is_same_v<decltype(std::declval<Wrapped&>().pointset()),
                               C_Polyhedron&>);
  static_assert(std::is_same_v<decltype(std::declval<const Wrapped&>().pointset()),
                               const C_Polyhedron&>);
  const Variable A(0);
  Wrapped original(interval(-2, 3));
  Wrapped shared(original);
  Wrapped independent(literal_segment(-2, 3));
  if (original != shared || original != independent ||
      !original.is_definitely_equivalent_to(shared) ||
      !original.is_definitely_equivalent_to(independent)) {
    return false;
  }
  shared.pointset().add_constraint(A >= 1);
  if (!(original != shared) || original == shared ||
      !shared.definitely_entails(original) ||
      original.definitely_entails(shared)) {
    return false;
  }
  independent = shared;
  // Deliberately exercise assignment through an alias of the same object.
  const Wrapped& same_object = independent;
  independent = same_object;
  independent.pointset().affine_image(A, -A);
  return original.OK() && shared.OK() && independent.OK() &&
         original.pointset() == literal_segment(-2, 3) &&
         shared.pointset() == literal_segment(1, 3) &&
         independent.pointset() == literal_segment(-3, -1);
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 */
bool
wrapper_swaps_keep_aliases_and_dimensions_independent() {
  const Variable A(0), B(1);
  Wrapped first(interval(-1, 2));
  Wrapped alias(first);
  Wrapped second(C_Polyhedron(2, EMPTY));
  using std::swap;
  swap(first, second);
  first.m_swap(first);
  if (!first.is_bottom() || first.pointset().space_dimension() != 2 ||
      second.pointset() != literal_segment(-1, 2)) {
    return false;
  }
  second.pointset().affine_image(A, 2 * A + 1);
  first.pointset() = C_Polyhedron(Generator_System(point(A + 3 * B)));
  return first.OK() && second.OK() && alias.OK() &&
         first.pointset() ==
           C_Polyhedron(Generator_System(point(A + 3 * B))) &&
         second.pointset() == literal_segment(-1, 5) &&
         alias.pointset() == literal_segment(-1, 2);
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001384
 * @verifies PPL-SPEC-001385
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 * @verifies PPL-SPEC-001390
 */
bool
nonclosed_meet_and_hull_preserve_endpoint_topology() {
  const Variable A(0);
  NNC_Polyhedron x(1), y(1);
  x.add_constraint(A > 0);
  x.add_constraint(A <= 4);
  y.add_constraint(A >= 2);
  y.add_constraint(A < 6);
  Determinate<NNC_Polyhedron> first(x), second(y), meet(first), hull(first);
  meet.meet_assign(second);
  hull.upper_bound_assign(second);
  Generator_System closed_generators;
  closed_generators.insert(point(2 * A));
  closed_generators.insert(point(4 * A));
  Generator_System open_generators;
  open_generators.insert(closure_point(0 * A));
  open_generators.insert(point(3 * A));
  open_generators.insert(closure_point(6 * A));
  return meet.OK() && hull.OK() &&
         meet.pointset() == NNC_Polyhedron(closed_generators) &&
         hull.pointset() == NNC_Polyhedron(open_generators) &&
         first.pointset() == x && second.pointset() == y;
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 * @verifies PPL-SPEC-001390
 */
bool
concatenation_forms_literal_rational_segment_without_mutating_copies() {
  const Variable A(0), B(1);
  Wrapped first(interval(-1, 2));
  Wrapped retained(first);
  Wrapped second(C_Polyhedron(Generator_System(point(A, 3))));
  first.concatenate_assign(second);
  Generator_System generators;
  generators.insert(point(-3 * A + B, 3));
  generators.insert(point(6 * A + B, 3));
  return first.OK() && first.pointset() == C_Polyhedron(generators) &&
         retained.pointset() == literal_segment(-1, 2) &&
         second.pointset() == C_Polyhedron(Generator_System(point(A, 3)));
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 * @verifies PPL-SPEC-001390
 */
bool
lifted_intersection_detaches_only_the_destination() {
  Wrapped first(interval(-3, 5)), retained(first), second(interval(1, 7));
  const auto intersect =
    Wrapped::lift_op_assign(std::mem_fn(&C_Polyhedron::intersection_assign));
  intersect(first, second);
  return first.OK() && retained.OK() && second.OK() &&
         first.pointset() == literal_segment(1, 5) &&
         retained.pointset() == literal_segment(-3, 5) &&
         second.pointset() == literal_segment(1, 7);
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001385
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 * @verifies PPL-SPEC-001390
 */
bool
congruence_wrappers_use_exact_rational_cosets_and_shared_identity() {
  const Variable A(0);
  Congruence_System coset, integers;
  coset.insert((2 * A %= 1) / 3);
  integers.insert((A %= 0) / 1);
  Determinate<Grid> first(coset), retained(first), second(integers);
  if (!first.is_definitely_equivalent_to(retained)) {
    return false;
  }
  first.meet_assign(second);
  Grid literal(1, EMPTY), original(1, EMPTY);
  literal.add_grid_generator(grid_point(2 * A));
  literal.add_grid_generator(parameter(3 * A));
  original.add_grid_generator(grid_point(A, 2));
  original.add_grid_generator(parameter(3 * A, 2));
  return first.OK() && retained.OK() && first.pointset() == literal &&
         retained.pointset() == original && first != retained;
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001382
 * @verifies PPL-SPEC-001384
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 */
bool
const_reverse_and_postfix_traversal_match_owned_forward_snapshots() {
  Finite_Union values;
  values.add_disjunct(Wrapped(interval(-3, -2)));
  values.add_disjunct(Wrapped(interval(1, 2)));
  values.add_disjunct(Wrapped(interval(5, 7)));
  const Finite_Union& view = values;
  std::vector<C_Polyhedron> forward;
  for (auto i = view.begin(); i != view.end(); i++) {
    forward.push_back(i->pointset());
  }
  if (forward.size() != 3) {
    return false;
  }
  auto reverse = view.rbegin();
  for (std::size_t index = forward.size(); index > 0; --index, ++reverse) {
    if (reverse == view.rend() || reverse->pointset() != forward[index - 1]) {
      return false;
    }
  }
  if (reverse != view.rend()) {
    return false;
  }
  auto mutable_last = values.end();
  auto old_end = mutable_last--;
  if (old_end != values.end() || mutable_last->pointset() != forward.back()) {
    return false;
  }
  auto const_last = view.end();
  const auto const_old_end = const_last--;
  Finite_Union empty;
  const Finite_Union& empty_view = empty;
  return const_old_end == view.end() &&
         const_last->pointset() == forward.back() &&
         empty_view.rbegin() == empty_view.rend() && values.OK();
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001384
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 */
bool
primary_exact_union_retains_the_gap_and_bottom_identities() {
  Finite_Union first(Wrapped(interval(0, 1)));
  Finite_Union second(Wrapped(interval(3, 4)));
  Finite_Union retained(first);
  if (!first.upper_bound_assign_if_exact(second)) {
    return false;
  }
  Finite_Union expected;
  expected.add_disjunct(Wrapped(literal_segment(0, 1)));
  expected.add_disjunct(Wrapped(literal_segment(3, 4)));
  const Finite_Union gap(Wrapped(literal_segment(2, 2)));
  Finite_Union bottom;
  if (!(first == expected) || gap.definitely_entails(first) ||
      !bottom.is_bottom() || first.is_top()) {
    return false;
  }
  const bool exact_identity = first.upper_bound_assign_if_exact(bottom);
  return exact_identity && first == expected &&
         retained == Finite_Union(Wrapped(literal_segment(0, 1))) &&
         first.OK() && second.OK() && bottom.OK();
}

// Read-only observation must not itself detach a shared representation.
/*!
  @verifies PPL-SPEC-001380
  @verifies PPL-SPEC-001382
  @verifies PPL-SPEC-001388
  @verifies PPL-SPEC-001389
  @verifies PPL-SPEC-001390
*/
template <typename Pointset>
const Pointset&
observed_pointset(const Determinate<Pointset>& wrapped) {
  return wrapped.pointset();
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 * @verifies PPL-SPEC-001390
 */
bool
rational_box_lifted_hulls_preserve_both_shared_operands() {
  using DBox = Determinate<Rational_Box>;
  const Rational_Box left_box(interval(0, 1));
  const Rational_Box right_box(interval(3, 4));
  DBox left(left_box), right(right_box);
  DBox left_snapshot(left), right_snapshot(right);
  const auto hull =
    DBox::lift_op_assign(std::mem_fn(&Rational_Box::upper_bound_assign));
  hull(left, right);
  const Rational_Box expected(literal_segment(0, 4));
  return left.OK() && right.OK() && left_snapshot.OK() &&
         right_snapshot.OK() && observed_pointset(left) == expected &&
         observed_pointset(left_snapshot) == left_box &&
         observed_pointset(right) == right_box &&
         observed_pointset(right_snapshot) == right_box;
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 * @verifies PPL-SPEC-001390
 */
bool
relational_dbm_lifted_meets_match_four_literal_vertices() {
  using Shape = BD_Shape<mpq_class>;
  using DShape = Determinate<Shape>;
  const Variable A(0), B(1);
  Shape first(2), second(2);
  first.add_constraint(A >= 0);
  first.add_constraint(A <= 4);
  first.add_constraint(B >= 0);
  first.add_constraint(B <= 4);
  first.add_constraint(A - B <= 1);
  second.add_constraint(B >= 1);
  second.add_constraint(B <= 3);
  second.add_constraint(B - A <= 1);
  DShape left(first), right(second);
  DShape left_snapshot(left), right_snapshot(right);
  const auto meet =
    DShape::lift_op_assign(std::mem_fn(&Shape::intersection_assign));
  meet(left, right);
  // For 1 <= B <= 3 the differences give B - 1 <= A <= B + 1.
  Generator_System vertices;
  vertices.insert(point(B));
  vertices.insert(point(2 * A + B));
  vertices.insert(point(4 * A + 3 * B));
  vertices.insert(point(2 * A + 3 * B));
  return left.OK() && right.OK() && left_snapshot.OK() &&
         right_snapshot.OK() &&
         C_Polyhedron(observed_pointset(left)) == C_Polyhedron(vertices) &&
         observed_pointset(left_snapshot) == first &&
         observed_pointset(right) == second &&
         observed_pointset(right_snapshot) == second;
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 * @verifies PPL-SPEC-001390
 */
bool
signed_octagon_lifted_hulls_retain_the_exact_affine_line() {
  using Shape = Octagonal_Shape<mpq_class>;
  using DShape = Determinate<Shape>;
  const Variable A(0), B(1);
  Generator_System left_vertices, right_vertices, expected_vertices;
  left_vertices.insert(point(4 * B));
  left_vertices.insert(point(A + 3 * B));
  right_vertices.insert(point(3 * A + B));
  right_vertices.insert(point(4 * A));
  expected_vertices.insert(point(4 * B));
  expected_vertices.insert(point(4 * A));
  const Shape first(left_vertices), second(right_vertices);
  DShape left(first), right(second), retained(left);
  const auto hull =
    DShape::lift_op_assign(std::mem_fn(&Shape::upper_bound_assign));
  hull(left, right);
  // The hull is the segment A + B == 4, 0 <= A <= 4, representable by
  // octagons.
  return left.OK() && right.OK() && retained.OK() &&
         C_Polyhedron(observed_pointset(left)) ==
           C_Polyhedron(expected_vertices) &&
         observed_pointset(retained) == first &&
         observed_pointset(right) == second;
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 * @verifies PPL-SPEC-001390
 */
bool
lifted_nnc_difference_keeps_the_complementary_open_facet() {
  using DShape = Determinate<NNC_Polyhedron>;
  const Variable A(0);
  const NNC_Polyhedron original(interval(0, 5));
  const NNC_Polyhedron removed(interval(0, 2));
  DShape left(original), right(removed), retained(left),
    right_retained(right);
  const auto difference =
    DShape::lift_op_assign(std::mem_fn(&NNC_Polyhedron::difference_assign));
  difference(left, right);
  NNC_Polyhedron expected(1);
  expected.add_constraint(A > 2);
  expected.add_constraint(A <= 5);
  return left.OK() && right.OK() && retained.OK() && right_retained.OK() &&
         observed_pointset(left) == expected &&
         observed_pointset(retained) == original &&
         observed_pointset(right) == removed &&
         observed_pointset(right_retained) == removed;
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 * @verifies PPL-SPEC-001390
 */
bool
lifted_self_meet_detaches_safely_before_later_mutation() {
  using Shape = BD_Shape<mpq_class>;
  using DShape = Determinate<Shape>;
  const Variable A(0);
  const Shape original(interval(0, 4));
  DShape actual(original), first_snapshot(actual), second_snapshot(actual);
  const auto meet =
    DShape::lift_op_assign(std::mem_fn(&Shape::intersection_assign));
  meet(actual, actual);
  if (!actual.OK() || observed_pointset(actual) != original) {
    return false;
  }
  actual.pointset().add_constraint(A >= 2);
  const Shape expected(literal_segment(2, 4));
  return actual.OK() && first_snapshot.OK() && second_snapshot.OK() &&
         observed_pointset(actual) == expected &&
         observed_pointset(first_snapshot) == original &&
         observed_pointset(second_snapshot) == original;
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 * @verifies PPL-SPEC-001390
 */
bool
real_dimension_errors_preserve_shared_wrapper_values() {
  Wrapped actual(interval(-2, 3)), snapshot(actual);
  const Wrapped incompatible(C_Polyhedron(2));
  const auto meet =
    Wrapped::lift_op_assign(std::mem_fn(&C_Polyhedron::intersection_assign));
  bool caught = false;
  try {
    meet(actual, incompatible);
  } catch (const std::invalid_argument&) {
    caught = true;
  }
  // The wrapper may detach before the domain rejects the dimensions. Only
  // the documented values/invariants, not a private storage identity, matter.
  return caught && actual.OK() && snapshot.OK() && incompatible.OK() &&
         observed_pointset(actual) == literal_segment(-2, 3) &&
         observed_pointset(snapshot) == literal_segment(-2, 3) &&
         observed_pointset(incompatible).space_dimension() == 2 &&
         observed_pointset(incompatible).is_universe();
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 * @verifies PPL-SPEC-001390
 */
bool
lifted_results_outlive_sources_and_survive_assignment_and_swap() {
  using DBox = Determinate<Rational_Box>;
  DBox actual(Rational_Box(0, EMPTY)), sibling(actual);
  {
    DBox left(Rational_Box(interval(0, 1)));
    DBox right(Rational_Box(interval(3, 4)));
    actual = left;
    const auto hull =
      DBox::lift_op_assign(std::mem_fn(&Rational_Box::upper_bound_assign));
    hull(actual, right);
    sibling = actual;
    left = DBox(Rational_Box(3, EMPTY));
    right = DBox(Rational_Box(0));
  }
  DBox other(Rational_Box(literal_segment(-7, -7)));
  swap(actual, other);
  other.pointset().add_constraint(Variable(0) <= 3);
  return actual.OK() && other.OK() && sibling.OK() &&
         observed_pointset(actual) == Rational_Box(literal_segment(-7, -7)) &&
         observed_pointset(other) == Rational_Box(literal_segment(0, 3)) &&
         observed_pointset(sibling) == Rational_Box(literal_segment(0, 4));
}

/*!
 * @verifies PPL-SPEC-001380
 * @verifies PPL-SPEC-001382
 * @verifies PPL-SPEC-001388
 * @verifies PPL-SPEC-001389
 */
bool
constraint_factories_keep_owned_box_and_octagon_snapshots() {
  using DBox = Determinate<Rational_Box>;
  using Shape = Octagonal_Shape<mpq_class>;
  using DShape = Determinate<Shape>;
  const Variable A(0), B(1);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(A <= 3);
  constraints.insert(B == -2);
  DBox box(constraints), retained_box(box);
  DShape octagon(constraints), retained_octagon(octagon);
  constraints.clear();
  constraints.insert(A == 19);
  box.pointset().add_constraint(A >= 2);
  octagon.pointset().add_constraint(A <= 1);
  Generator_System box_vertices, octagon_vertices, original_vertices;
  box_vertices.insert(point(2 * A - 2 * B));
  box_vertices.insert(point(3 * A - 2 * B));
  octagon_vertices.insert(point(-2 * B));
  octagon_vertices.insert(point(A - 2 * B));
  original_vertices.insert(point(-2 * B));
  original_vertices.insert(point(3 * A - 2 * B));
  return box.OK() && retained_box.OK() && octagon.OK() &&
         retained_octagon.OK() &&
         C_Polyhedron(observed_pointset(box)) == C_Polyhedron(box_vertices) &&
         C_Polyhedron(observed_pointset(octagon)) ==
           C_Polyhedron(octagon_vertices) &&
         C_Polyhedron(observed_pointset(retained_box)) ==
           C_Polyhedron(original_vertices) &&
         C_Polyhedron(observed_pointset(retained_octagon)) ==
           C_Polyhedron(original_vertices);
}

/*! Equal independent representations and distinct sets are compared after
    detaching either copy, including empty and universe values.
    @verifies PPL-SPEC-001388
    @verifies PPL-SPEC-001380
*/
bool
definite_equivalence_distinguishes_independent_values() {
  const Variable a(0);
  const std::vector<C_Polyhedron> sets = {
    C_Polyhedron(1, EMPTY), C_Polyhedron(1, UNIVERSE), interval(-2, 3),
    interval(-2, 2), literal_segment(-2, 3)};
  for (unsigned i = 0; i != sets.size(); ++i) {
    Wrapped first(sets[i]), alias(first);
    if (!first.is_definitely_equivalent_to(first) ||
        !first.is_definitely_equivalent_to(alias)) {
      return false;
    }
    for (unsigned j = 0; j != sets.size(); ++j) {
      const Wrapped independent(sets[j]);
      const bool expected =
        i == j || (i == 2 && j == 4) || (i == 4 && j == 2);
      if (first.is_definitely_equivalent_to(independent) != expected ||
          independent.is_definitely_equivalent_to(first) != expected) {
        return false;
      }
    }
    alias.pointset().add_constraint(a >= 1);
    const C_Polyhedron expected = [&]() {
      C_Polyhedron result(sets[i]);
      result.add_constraint(a >= 1);
      return result;
    }();
    if (first.pointset() != sets[i] || alias.pointset() != expected ||
        first.is_definitely_equivalent_to(alias) != (sets[i] == expected)) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(shared_and_independent_equality_survive_detaching_mutations);
DO_TEST(wrapper_swaps_keep_aliases_and_dimensions_independent);
DO_TEST(nonclosed_meet_and_hull_preserve_endpoint_topology);
DO_TEST(concatenation_forms_literal_rational_segment_without_mutating_copies);
DO_TEST(lifted_intersection_detaches_only_the_destination);
DO_TEST(congruence_wrappers_use_exact_rational_cosets_and_shared_identity);
DO_TEST(const_reverse_and_postfix_traversal_match_owned_forward_snapshots);
DO_TEST(primary_exact_union_retains_the_gap_and_bottom_identities);
DO_TEST(rational_box_lifted_hulls_preserve_both_shared_operands);
DO_TEST(relational_dbm_lifted_meets_match_four_literal_vertices);
DO_TEST(signed_octagon_lifted_hulls_retain_the_exact_affine_line);
DO_TEST(lifted_nnc_difference_keeps_the_complementary_open_facet);
DO_TEST(lifted_self_meet_detaches_safely_before_later_mutation);
DO_TEST(real_dimension_errors_preserve_shared_wrapper_values);
DO_TEST(lifted_results_outlive_sources_and_survive_assignment_and_swap);
DO_TEST(constraint_factories_keep_owned_box_and_octagon_snapshots);
DO_TEST(definite_equivalence_distinguishes_independent_values);
END_MAIN
