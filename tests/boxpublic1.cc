/* Installed public box value and coordinate interfaces.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_BOX_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <type_traits>
#include <stdexcept>
namespace PPL = Parma_Polyhedra_Library;

namespace {

/*! @verifies PPL-SPEC-000951
    @verifies PPL-SPEC-000952
    @verifies PPL-SPEC-000953
    @verifies PPL-SPEC-000954
    @verifies PPL-SPEC-000955
    @verifies PPL-SPEC-000956
    @verifies PPL-SPEC-000957
    @verifies PPL-SPEC-000958
    @verifies PPL-SPEC-000959
    @verifies PPL-SPEC-000960 Checks installed public types, independent
   values and interval/query composition before acquiring manual
   initialization.
*/
bool
public_values() {
  static_assert(std::is_same<PPL::Rational_Box::interval_type,
                             PPL::Rational_Interval>::value);
  const PPL::Variable x(0);
  PPL::Rational_Box zero, empty(0, PPL::EMPTY), source(1);
  if (!zero.is_universe() || zero.is_empty() || !empty.is_empty() ||
      zero == empty) {
    return false;
  }
  source.set_interval(x, PPL::Rational_Interval(mpq_class(2)));
  PPL::Rational_Box copy(source), assigned(2);
  if (&(assigned = source) != &assigned || !(assigned == source)) {
    return false;
  }
  source.set_interval(x, PPL::Rational_Interval(mpq_class(3)));
  if (copy.get_interval(x).lower() != 2 ||
      assigned.get_interval(x).lower() != 2) {
    return false;
  }
  swap(copy, source);
  if (copy.get_interval(x).lower() != 3 ||
      source.get_interval(x).lower() != 2) {
    return false;
  }
  PPL::Box<PPL::Integer_Interval> converted(source);
  if (converted.get_interval(x).lower() != 2 ||
      converted.get_interval(x).upper() != 2) {
    return false;
  }
  return source.space_dimension() == 1 && source.affine_dimension() == 0 &&
         source.is_bounded() && source.is_discrete() &&
         source.is_topologically_closed() &&
         source.contains_integer_point() && source.constrains(x) &&
         assigned.contains(source) && !assigned.strictly_contains(source) &&
         !assigned.is_disjoint_from(source) &&
         source.hash_code() == assigned.hash_code();
}

/*! @verifies PPL-SPEC-000961
    @verifies PPL-SPEC-000962
    @verifies PPL-SPEC-000963
    @verifies PPL-SPEC-000964
    @verifies PPL-SPEC-000965
    @verifies PPL-SPEC-000966
    @verifies PPL-SPEC-000967
    @verifies PPL-SPEC-000968 Checks public coordinate transformations against
   literal factors.
*/
bool
coordinate_transformations() {
  const PPL::Variable a(0), b(1), c(2), d(3);
  PPL::Rational_Box x(2);
  x.set_interval(a, PPL::Rational_Interval(2));
  x.set_interval(b, PPL::Rational_Interval(5));
  x.unconstrain(b);
  if (!x.get_interval(b).is_universe() || x.get_interval(a).lower() != 2) {
    return false;
  }
  x.add_space_dimensions_and_project(1);
  x.add_space_dimensions_and_embed(1);
  if (!x.get_interval(c).is_singleton() || x.get_interval(c).lower() != 0 ||
      !x.get_interval(d).is_universe()) {
    return false;
  }
  PPL::Variables_Set removed(b);
  removed.insert(d);
  x.remove_space_dimensions(removed);
  x.remove_higher_space_dimensions(1);
  if (x.space_dimension() != 1 || x.get_interval(a).lower() != 2) {
    return false;
  }
  x.add_space_dimensions_and_project(1);
  PPL::Partial_Function permutation;
  permutation.insert(0, 1);
  permutation.insert(1, 0);
  x.map_space_dimensions(permutation);
  x.expand_space_dimension(b, 2);
  if (x.space_dimension() != 4 || x.get_interval(a).lower() != 0 ||
      x.get_interval(b).lower() != 2 || x.get_interval(c).lower() != 2 ||
      x.get_interval(d).lower() != 2) {
    return false;
  }
  PPL::Variables_Set folded(c);
  folded.insert(d);
  x.fold_space_dimensions(folded, a);
  PPL::Rational_Box suffix(1);
  suffix.set_interval(a, PPL::Rational_Interval(9));
  x.concatenate_assign(suffix);
  return x.space_dimension() == 3 && x.get_interval(a).lower() == 0 &&
         x.get_interval(a).upper() == 2 &&
         !x.get_interval(a).lower_is_open() &&
         !x.get_interval(a).upper_is_open() &&
         x.get_interval(b).is_singleton() && x.get_interval(b).lower() == 2 &&
         x.get_interval(c).is_singleton() && x.get_interval(c).lower() == 9 &&
         suffix.space_dimension() == 1 && suffix.get_interval(a).lower() == 9;
}

/*! @verifies PPL-SPEC-000973
    @verifies PPL-SPEC-000974
    @verifies PPL-SPEC-000975
    @verifies PPL-SPEC-000976
    @verifies PPL-SPEC-000977
    @verifies PPL-SPEC-000978
    @verifies PPL-SPEC-000979
    @verifies PPL-SPEC-000980 Checks the public geometric relations and
   set-operation chain against literal real intervals.
*/
bool
geometric_set_operations() {
  const PPL::Variable a(0);
  PPL::Rational_Interval left;
  left.build(PPL::i_constraint(PPL::GREATER_OR_EQUAL, 0),
             PPL::i_constraint(PPL::LESS_OR_EQUAL, 2));
  PPL::Rational_Interval right;
  right.build(PPL::i_constraint(PPL::GREATER_OR_EQUAL, 1),
              PPL::i_constraint(PPL::LESS_OR_EQUAL, 3));
  PPL::Rational_Box x(1), y(1);
  x.set_interval(a, left);
  y.set_interval(a, right);
  if (x.relation_with(a >= 0) != PPL::Poly_Con_Relation::is_included() ||
      x.relation_with((a %= 0) / 2) !=
        PPL::Poly_Con_Relation::strictly_intersects() ||
      x.relation_with(PPL::point(a)) != PPL::Poly_Gen_Relation::subsumes()) {
    return false;
  }
  PPL::Rational_Box meet = x;
  meet.intersection_assign(y);
  if (meet.get_interval(a).lower() != 1 ||
      meet.get_interval(a).upper() != 2) {
    return false;
  }
  PPL::Rational_Box hull = x;
  hull.upper_bound_assign(y);
  if (hull.get_interval(a).lower() != 0 ||
      hull.get_interval(a).upper() != 3) {
    return false;
  }
  PPL::Rational_Box exact = x;
  if (!exact.upper_bound_assign_if_exact(y) || exact != hull) {
    return false;
  }
  PPL::Rational_Box difference = x;
  difference.difference_assign(y);
  if (difference.get_interval(a).lower() != 0 ||
      difference.get_interval(a).upper() != 1 ||
      !difference.get_interval(a).upper_is_open()) {
    return false;
  }
  PPL::Rational_Box simplified = x;
  simplified.simplify_using_context_assign(y);
  simplified.intersection_assign(y);
  return simplified == meet && y.get_interval(a).lower() == 1 &&
         y.get_interval(a).upper() == 3;
}

/*! @verifies PPL-SPEC-001016
    @verifies PPL-SPEC-001017
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001019
    @verifies PPL-SPEC-001020 Checks initialized public refinement and
   finite-pass propagation against literal bounds.
*/
bool
constraint_refinement() {
  const PPL::Variable x(0), y(1);
  if (PPL::Rational_Box::can_recycle_constraint_systems() ||
      PPL::Rational_Box::can_recycle_congruence_systems()) {
    return false;
  }
  PPL::Rational_Box value(2);
  value.add_constraint(x >= 0);
  PPL::Constraint_System bounds;
  bounds.insert(x <= 4);
  bounds.insert(y >= 0);
  bounds.insert(y <= 4);
  value.add_constraints(bounds);
  PPL::Constraint_System recycled;
  recycled.insert(x >= 1);
  value.add_recycled_constraints(recycled);
  value.add_congruence((x %= 2) / 0);
  PPL::Congruence_System equalities;
  equalities.insert((y %= 3) / 0);
  value.add_congruences(equalities);
  PPL::Congruence_System recycled_equalities;
  recycled_equalities.insert((PPL::Linear_Expression(0) %= 0) / 1);
  value.add_recycled_congruences(recycled_equalities);
  if (value.get_interval(x).lower() != 2 ||
      value.get_interval(x).upper() != 2 ||
      value.get_interval(y).lower() != 3 ||
      value.get_interval(y).upper() != 3) {
    return false;
  }
  PPL::Rational_Box refined(2);
  refined.add_constraints(bounds);
  refined.add_constraint(x >= 0);
  refined.refine_with_constraint(x + y == 2);
  if (refined.get_interval(x).upper() != 2 ||
      refined.get_interval(y).upper() != 2) {
    return false;
  }
  PPL::Constraint_System linear;
  linear.insert(x >= 1);
  refined.refine_with_constraints(linear);
  refined.refine_with_congruence((y %= 1) / 0);
  PPL::Congruence_System congruences;
  congruences.insert((x + y %= 2) / 0);
  refined.refine_with_congruences(congruences);
  if (refined.get_interval(x).lower() != 1 ||
      refined.get_interval(x).upper() != 1 ||
      refined.get_interval(y).lower() != 1 ||
      refined.get_interval(y).upper() != 1) {
    return false;
  }
  PPL::Rational_Interval initial;
  initial.build(PPL::i_constraint(PPL::GREATER_OR_EQUAL, 0),
                PPL::i_constraint(PPL::LESS_OR_EQUAL, 8));
  PPL::Rational_Box propagated(2);
  propagated.set_interval(x, initial);
  propagated.set_interval(y, initial);
  propagated.propagate_constraint(2 * x - y <= 0);
  if (propagated.get_interval(x).upper() != 4) {
    return false;
  }
  PPL::Constraint_System one_pass;
  one_pass.insert(2 * y - x <= 0);
  propagated.propagate_constraints(one_pass, 1);
  return propagated.get_interval(x).lower() == 0 &&
         propagated.get_interval(x).upper() == 4 &&
         propagated.get_interval(y).lower() == 0 &&
         propagated.get_interval(y).upper() == 2 && propagated.OK();
}

/*! @verifies PPL-SPEC-000957
    @verifies PPL-SPEC-000958
    @verifies PPL-SPEC-000959 Checks invalid-coordinate outcomes with the
   required live initialized context.
*/
bool
initialized_coordinate_validation() {
  const PPL::Variable invalid(1);
  PPL::Rational_Box value(1);
  unsigned caught = 0;
  try {
    value.get_interval(invalid);
  } catch (const std::invalid_argument&) {
    ++caught;
  }
  try {
    value.set_interval(invalid, PPL::Rational_Interval(0));
  } catch (const std::invalid_argument&) {
    ++caught;
  }
  try {
    value.constrains(invalid);
  } catch (const std::invalid_argument&) {
    ++caught;
  }
  return caught == 3 && value.is_universe();
}
} // namespace

int
main() {
  if (!public_values()) {
    return 1;
  }
#ifdef PPL_BOX_MANUAL_INITIALIZATION
  PPL::Init initialized;
#endif
  return coordinate_transformations() &&
             initialized_coordinate_validation() &&
             geometric_set_operations() && constraint_refinement()
           ? 0
           : 1;
}
