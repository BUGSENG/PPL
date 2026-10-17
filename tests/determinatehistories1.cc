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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <functional>
#include <vector>

namespace {

using Wrapped = Determinate<C_Polyhedron>;
using Finite_Union = Powerset<Wrapped>;

C_Polyhedron
interval(int lower, int upper) {
  const Variable A(0);
  C_Polyhedron result(1);
  result.add_constraint(A >= lower);
  result.add_constraint(A <= upper);
  return result;
}

C_Polyhedron
literal_segment(int lower, int upper) {
  const Variable A(0);
  Generator_System generators;
  generators.insert(point(lower*A));
  generators.insert(point(upper*A));
  return C_Polyhedron(generators);
}

bool
shared_and_independent_equality_survive_detaching_mutations() {
  const Variable A(0);
  Wrapped original(interval(-2, 3));
  Wrapped shared(original);
  Wrapped independent(literal_segment(-2, 3));
  if (original != shared || original != independent
      || !original.is_definitely_equivalent_to(shared)
      || !original.is_definitely_equivalent_to(independent))
    return false;
  shared.pointset().add_constraint(A >= 1);
  if (!(original != shared) || original == shared
      || !shared.definitely_entails(original)
      || original.definitely_entails(shared))
    return false;
  independent = shared;
  // Deliberately exercise assignment through an alias of the same object.
  const Wrapped& same_object = independent;
  independent = same_object;
  independent.pointset().affine_image(A, -A);
  return original.OK() && shared.OK() && independent.OK()
    && original.pointset() == literal_segment(-2, 3)
    && shared.pointset() == literal_segment(1, 3)
    && independent.pointset() == literal_segment(-3, -1);
}

bool
wrapper_swaps_keep_aliases_and_dimensions_independent() {
  const Variable A(0), B(1);
  Wrapped first(interval(-1, 2));
  Wrapped alias(first);
  Wrapped second(C_Polyhedron(2, EMPTY));
  using std::swap;
  swap(first, second);
  first.m_swap(first);
  if (!first.is_bottom() || first.pointset().space_dimension() != 2
      || second.pointset() != literal_segment(-1, 2))
    return false;
  second.pointset().affine_image(A, 2*A + 1);
  first.pointset() = C_Polyhedron(Generator_System(point(A + 3*B)));
  return first.OK() && second.OK() && alias.OK()
    && first.pointset() == C_Polyhedron(Generator_System(point(A + 3*B)))
    && second.pointset() == literal_segment(-1, 5)
    && alias.pointset() == literal_segment(-1, 2);
}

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
  closed_generators.insert(point(2*A));
  closed_generators.insert(point(4*A));
  Generator_System open_generators;
  open_generators.insert(closure_point(0*A));
  open_generators.insert(point(3*A));
  open_generators.insert(closure_point(6*A));
  return meet.OK() && hull.OK()
    && meet.pointset() == NNC_Polyhedron(closed_generators)
    && hull.pointset() == NNC_Polyhedron(open_generators)
    && first.pointset() == x && second.pointset() == y;
}

bool
concatenation_forms_literal_rational_segment_without_mutating_copies() {
  const Variable A(0), B(1);
  Wrapped first(interval(-1, 2));
  Wrapped retained(first);
  Wrapped second(C_Polyhedron(Generator_System(point(A, 3))));
  first.concatenate_assign(second);
  Generator_System generators;
  generators.insert(point(-3*A + B, 3));
  generators.insert(point(6*A + B, 3));
  return first.OK() && first.pointset() == C_Polyhedron(generators)
    && retained.pointset() == literal_segment(-1, 2)
    && second.pointset() == C_Polyhedron(Generator_System(point(A, 3)));
}

bool
lifted_intersection_detaches_only_the_destination() {
  Wrapped first(interval(-3, 5)), retained(first), second(interval(1, 7));
  const auto intersect = Wrapped::lift_op_assign(
    std::mem_fn(&C_Polyhedron::intersection_assign));
  intersect(first, second);
  return first.OK() && retained.OK() && second.OK()
    && first.pointset() == literal_segment(1, 5)
    && retained.pointset() == literal_segment(-3, 5)
    && second.pointset() == literal_segment(1, 7);
}

bool
congruence_wrappers_use_exact_rational_cosets_and_shared_identity() {
  const Variable A(0);
  Congruence_System coset, integers;
  coset.insert((2*A %= 1) / 3);
  integers.insert((A %= 0) / 1);
  Determinate<Grid> first(coset), retained(first), second(integers);
  if (!first.is_definitely_equivalent_to(retained))
    return false;
  first.meet_assign(second);
  Grid literal(1, EMPTY), original(1, EMPTY);
  literal.add_grid_generator(grid_point(2*A));
  literal.add_grid_generator(parameter(3*A));
  original.add_grid_generator(grid_point(A, 2));
  original.add_grid_generator(parameter(3*A, 2));
  return first.OK() && retained.OK() && first.pointset() == literal
    && retained.pointset() == original && first != retained;
}

bool
const_reverse_and_postfix_traversal_match_owned_forward_snapshots() {
  Finite_Union values;
  values.add_disjunct(Wrapped(interval(-3, -2)));
  values.add_disjunct(Wrapped(interval(1, 2)));
  values.add_disjunct(Wrapped(interval(5, 7)));
  const Finite_Union& view = values;
  std::vector<C_Polyhedron> forward;
  for (auto i = view.begin(); i != view.end(); i++)
    forward.push_back(i->pointset());
  if (forward.size() != 3)
    return false;
  auto reverse = view.rbegin();
  for (std::size_t index = forward.size(); index > 0; --index, ++reverse) {
    if (reverse == view.rend() || reverse->pointset() != forward[index - 1])
      return false;
  }
  if (reverse != view.rend())
    return false;
  auto mutable_last = values.end();
  auto old_end = mutable_last--;
  if (old_end != values.end() || mutable_last->pointset() != forward.back())
    return false;
  auto const_last = view.end();
  const auto const_old_end = const_last--;
  Finite_Union empty;
  const Finite_Union& empty_view = empty;
  return const_old_end == view.end()
    && const_last->pointset() == forward.back()
    && empty_view.rbegin() == empty_view.rend() && values.OK();
}

bool
primary_exact_union_retains_the_gap_and_bottom_identities() {
  Finite_Union first(Wrapped(interval(0, 1)));
  Finite_Union second(Wrapped(interval(3, 4)));
  Finite_Union retained(first);
  if (!first.upper_bound_assign_if_exact(second))
    return false;
  Finite_Union expected;
  expected.add_disjunct(Wrapped(literal_segment(0, 1)));
  expected.add_disjunct(Wrapped(literal_segment(3, 4)));
  const Finite_Union gap(Wrapped(literal_segment(2, 2)));
  Finite_Union bottom;
  if (!(first == expected) || gap.definitely_entails(first)
      || !bottom.is_bottom() || first.is_top())
    return false;
  const bool exact_identity = first.upper_bound_assign_if_exact(bottom);
  return exact_identity && first == expected
    && retained == Finite_Union(Wrapped(literal_segment(0, 1)))
    && first.OK() && second.OK() && bottom.OK();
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
END_MAIN
