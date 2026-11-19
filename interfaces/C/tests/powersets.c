/* Test powerset geometry and disjunct iterators in the C interface.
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

#include "ppl_c_test.h"
#include <stdio.h>
#include <stdlib.h>

#if defined(PPL_TEST_Polyhedron) \
  && (defined(PPL_TEST_Pointset_Powerset_C_Polyhedron) \
      || defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron))
#define HAVE_POWERSET_TESTS 1

/* @verifies PPL-SPEC-001561 */
static void
check_result(int actual, int expected, const char* expression, int line) {
  if (actual != expected) {
    fprintf(stderr, "line %d: %s returned %d, expected %d\n",
            line, expression, actual, expected);
    exit(1);
  }
}

#define CHECK(call) check_result((call), 0, #call, __LINE__)
#define EXPECT(call, value) check_result((call), (value), #call, __LINE__)

/* @verifies PPL-SPEC-001523 */
static ppl_Coefficient_t
coefficient(long value) {
  mpz_t z;
  ppl_Coefficient_t result;
  mpz_init_set_si(z, value);
  CHECK(ppl_new_Coefficient_from_mpz_t(&result, z));
  mpz_clear(z);
  return result;
}

/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t
bound(long a, long b, enum ppl_enum_Constraint_Type relation) {
  ppl_Linear_Expression_t expression;
  ppl_Coefficient_t c;
  ppl_Constraint_t result;
  CHECK(ppl_new_Linear_Expression_with_dimension(&expression, 1));
  c = coefficient(a);
  CHECK(ppl_Linear_Expression_add_to_coefficient(expression, 0, c));
  CHECK(ppl_delete_Coefficient(c));
  c = coefficient(b);
  CHECK(ppl_Linear_Expression_add_to_inhomogeneous(expression, c));
  CHECK(ppl_delete_Coefficient(c));
  CHECK(ppl_new_Constraint(&result, expression, relation));
  CHECK(ppl_delete_Linear_Expression(expression));
  return result;
}

/* @verifies PPL-SPEC-001561 */
static ppl_Polyhedron_t
interval(long lower, long upper, int open) {
  ppl_Polyhedron_t result;
  ppl_Constraint_t c;
  enum ppl_enum_Constraint_Type relation;
  if (open)
    CHECK(ppl_new_NNC_Polyhedron_from_space_dimension(&result, 1, 0));
  else
    CHECK(ppl_new_C_Polyhedron_from_space_dimension(&result, 1, 0));
  relation = open ? PPL_CONSTRAINT_TYPE_GREATER_THAN
                 : PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL;
  c = bound(1, -lower, relation);
  CHECK(ppl_Polyhedron_add_constraint(result, c));
  CHECK(ppl_delete_Constraint(c));
  c = bound(-1, upper, relation);
  CHECK(ppl_Polyhedron_add_constraint(result, c));
  CHECK(ppl_delete_Constraint(c));
  return result;
}

/* @verifies PPL-SPEC-001528 */
static ppl_Generator_t
point(long numerator, long denominator) {
  ppl_Linear_Expression_t expression;
  ppl_Coefficient_t c;
  ppl_Generator_t result;
  CHECK(ppl_new_Linear_Expression_with_dimension(&expression, 1));
  c = coefficient(numerator);
  CHECK(ppl_Linear_Expression_add_to_coefficient(expression, 0, c));
  CHECK(ppl_delete_Coefficient(c));
  c = coefficient(denominator);
  CHECK(ppl_new_Generator(&result, expression, PPL_GENERATOR_TYPE_POINT, c));
  CHECK(ppl_delete_Coefficient(c));
  CHECK(ppl_delete_Linear_Expression(expression));
  return result;
}

#if defined(PPL_TEST_Pointset_Powerset_C_Polyhedron)
/* @verifies PPL-SPEC-001554 */
static void
closed_member(ppl_const_Pointset_Powerset_C_Polyhedron_t ps,
              long numerator, long denominator, int expected) {
  ppl_Generator_t g = point(numerator, denominator);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_relation_with_Generator(ps, g),
         expected ? (int) PPL_POLY_GEN_RELATION_SUBSUMES : 0);
  CHECK(ppl_delete_Generator(g));
}

#endif

#if defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron)
/* @verifies PPL-SPEC-001554 */
static void
open_member(ppl_const_Pointset_Powerset_NNC_Polyhedron_t ps,
            long numerator, long denominator, int expected) {
  ppl_Generator_t g = point(numerator, denominator);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_relation_with_Generator(ps, g),
         expected ? (int) PPL_POLY_GEN_RELATION_SUBSUMES : 0);
  CHECK(ppl_delete_Generator(g));
}

#endif

#if defined(PPL_TEST_Pointset_Powerset_C_Polyhedron)
/* Iterator dereferences are borrowed: they are inspected while the owning
   powerset is unchanged, and are never deleted or used after erasure. */
/*! @verifies PPL-SPEC-001561
*/
static void
closed_iterators(ppl_Pointset_Powerset_C_Polyhedron_t ps,
                ppl_const_Polyhedron_t left, ppl_const_Polyhedron_t right) {
  ppl_Pointset_Powerset_C_Polyhedron_iterator_t i, end, copy;
  ppl_Pointset_Powerset_C_Polyhedron_const_iterator_t ci, cend, ccopy;
  ppl_const_Polyhedron_t disjunct;
  size_t count, size;
  int first_is_left, seen_left, seen_right;

  CHECK(ppl_new_Pointset_Powerset_C_Polyhedron_iterator(&i));
  CHECK(ppl_new_Pointset_Powerset_C_Polyhedron_iterator(&end));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_iterator_begin(ps, i));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_iterator_end(ps, end));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_iterator_equal_test(i, end), 0);
  CHECK(ppl_new_Pointset_Powerset_C_Polyhedron_iterator_from_iterator
        (&copy, i));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_iterator_equal_test(i, copy), 1);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_iterator_increment(copy));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_iterator_equal_test(i, copy), 0);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_iterator_decrement(copy));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_iterator_equal_test(i, copy), 1);
  CHECK(ppl_delete_Pointset_Powerset_C_Polyhedron_iterator(copy));

  CHECK(ppl_new_Pointset_Powerset_C_Polyhedron_const_iterator(&ci));
  CHECK(ppl_new_Pointset_Powerset_C_Polyhedron_const_iterator(&cend));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_const_iterator_begin(ps, ci));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_const_iterator_end(ps, cend));
  CHECK(ppl_new_Pointset_Powerset_C_Polyhedron_const_iterator_from_const_iterator
        (&ccopy, ci));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_const_iterator_equal_test
         (ci, ccopy), 1);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_const_iterator_increment(ccopy));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_const_iterator_equal_test
         (ci, ccopy), 0);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_const_iterator_decrement(ccopy));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_const_iterator_equal_test
         (ci, ccopy), 1);
  CHECK(ppl_delete_Pointset_Powerset_C_Polyhedron_const_iterator(ccopy));

  count = 0;
  seen_left = seen_right = 0;
  while (ppl_Pointset_Powerset_C_Polyhedron_const_iterator_equal_test
         (ci, cend) == 0) {
    CHECK(ppl_Pointset_Powerset_C_Polyhedron_const_iterator_dereference
          (ci, &disjunct));
    if (ppl_Polyhedron_equals_Polyhedron(disjunct, left) == 1)
      ++seen_left;
    else
      EXPECT(ppl_Polyhedron_equals_Polyhedron(disjunct, right), 1);
    if (ppl_Polyhedron_equals_Polyhedron(disjunct, right) == 1)
      ++seen_right;
    ++count;
    CHECK(ppl_Pointset_Powerset_C_Polyhedron_const_iterator_increment(ci));
  }
  EXPECT(count == 2 && seen_left == 1 && seen_right == 1, 1);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_const_iterator_equal_test
         (ci, cend), 1);
  CHECK(ppl_delete_Pointset_Powerset_C_Polyhedron_const_iterator(cend));
  CHECK(ppl_delete_Pointset_Powerset_C_Polyhedron_const_iterator(ci));

  CHECK(ppl_Pointset_Powerset_C_Polyhedron_iterator_dereference(i, &disjunct));
  first_is_left = ppl_Polyhedron_equals_Polyhedron(disjunct, left);
  EXPECT(first_is_left == 0 || first_is_left == 1, 1);
  CHECK(ppl_new_Pointset_Powerset_C_Polyhedron_iterator(&copy));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_drop_disjunct(ps, i, copy));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_size(ps, &size));
  EXPECT(size == 1, 1);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_iterator_begin(ps, i));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_iterator_equal_test(i, copy), 1);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_iterator_dereference
        (copy, &disjunct));
  EXPECT(ppl_Polyhedron_equals_Polyhedron
         (disjunct, first_is_left ? right : left), 1);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_iterator_end(ps, end));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_drop_disjuncts(ps, i, end));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_is_empty(ps), 1);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_iterator_begin(ps, i));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_iterator_end(ps, end));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_iterator_equal_test(i, end), 1);
  CHECK(ppl_delete_Pointset_Powerset_C_Polyhedron_iterator(copy));
  CHECK(ppl_delete_Pointset_Powerset_C_Polyhedron_iterator(end));
  CHECK(ppl_delete_Pointset_Powerset_C_Polyhedron_iterator(i));
}

#endif

#if defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron)
/* Iterator dereferences are borrowed: they are inspected while the owning
   powerset is unchanged, and are never deleted or used after erasure. */
/*! @verifies PPL-SPEC-001561
*/
static void
open_iterators(ppl_Pointset_Powerset_NNC_Polyhedron_t ps,
                ppl_const_Polyhedron_t left, ppl_const_Polyhedron_t right) {
  ppl_Pointset_Powerset_NNC_Polyhedron_iterator_t i, end, copy;
  ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_t ci, cend, ccopy;
  ppl_const_Polyhedron_t disjunct;
  size_t count, size;
  int first_is_left, seen_left, seen_right;

  CHECK(ppl_new_Pointset_Powerset_NNC_Polyhedron_iterator(&i));
  CHECK(ppl_new_Pointset_Powerset_NNC_Polyhedron_iterator(&end));
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_begin(ps, i));
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_end(ps, end));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_equal_test(i, end), 0);
  CHECK(ppl_new_Pointset_Powerset_NNC_Polyhedron_iterator_from_iterator
        (&copy, i));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_equal_test(i, copy), 1);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_increment(copy));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_equal_test(i, copy), 0);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_decrement(copy));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_equal_test(i, copy), 1);
  CHECK(ppl_delete_Pointset_Powerset_NNC_Polyhedron_iterator(copy));

  CHECK(ppl_new_Pointset_Powerset_NNC_Polyhedron_const_iterator(&ci));
  CHECK(ppl_new_Pointset_Powerset_NNC_Polyhedron_const_iterator(&cend));
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_begin(ps, ci));
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_end(ps, cend));
  CHECK(ppl_new_Pointset_Powerset_NNC_Polyhedron_const_iterator_from_const_iterator
        (&ccopy, ci));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_equal_test
         (ci, ccopy), 1);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_increment(ccopy));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_equal_test
         (ci, ccopy), 0);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_decrement(ccopy));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_equal_test
         (ci, ccopy), 1);
  CHECK(ppl_delete_Pointset_Powerset_NNC_Polyhedron_const_iterator(ccopy));

  count = 0;
  seen_left = seen_right = 0;
  while (ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_equal_test
         (ci, cend) == 0) {
    CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_dereference
          (ci, &disjunct));
    if (ppl_Polyhedron_equals_Polyhedron(disjunct, left) == 1)
      ++seen_left;
    else
      EXPECT(ppl_Polyhedron_equals_Polyhedron(disjunct, right), 1);
    if (ppl_Polyhedron_equals_Polyhedron(disjunct, right) == 1)
      ++seen_right;
    ++count;
    CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_increment(ci));
  }
  EXPECT(count == 2 && seen_left == 1 && seen_right == 1, 1);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_equal_test
         (ci, cend), 1);
  CHECK(ppl_delete_Pointset_Powerset_NNC_Polyhedron_const_iterator(cend));
  CHECK(ppl_delete_Pointset_Powerset_NNC_Polyhedron_const_iterator(ci));

  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_dereference(i, &disjunct));
  first_is_left = ppl_Polyhedron_equals_Polyhedron(disjunct, left);
  EXPECT(first_is_left == 0 || first_is_left == 1, 1);
  CHECK(ppl_new_Pointset_Powerset_NNC_Polyhedron_iterator(&copy));
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_drop_disjunct(ps, i, copy));
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_size(ps, &size));
  EXPECT(size == 1, 1);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_begin(ps, i));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_equal_test(i, copy), 1);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_dereference
        (copy, &disjunct));
  EXPECT(ppl_Polyhedron_equals_Polyhedron
         (disjunct, first_is_left ? right : left), 1);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_end(ps, end));
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_drop_disjuncts(ps, i, end));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_is_empty(ps), 1);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_begin(ps, i));
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_end(ps, end));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_iterator_equal_test(i, end), 1);
  CHECK(ppl_delete_Pointset_Powerset_NNC_Polyhedron_iterator(copy));
  CHECK(ppl_delete_Pointset_Powerset_NNC_Polyhedron_iterator(end));
  CHECK(ppl_delete_Pointset_Powerset_NNC_Polyhedron_iterator(i));
}

#endif

#if defined(PPL_TEST_Pointset_Powerset_C_Polyhedron)
/*! @verifies PPL-SPEC-001561
    @verifies PPL-SPEC-001557
*/
static void
test_closed(void) {
  ppl_Polyhedron_t left, right, bridge, hull;
  ppl_Pointset_Powerset_C_Polyhedron_t ps, original, whole, gap, clip;
  ppl_dimension_type dimension;
  size_t size;

  left = interval(0, 1, 0);
  right = interval(3, 4, 0);
  bridge = interval(1, 3, 0);
  hull = interval(0, 4, 0);
  CHECK(ppl_new_Pointset_Powerset_C_Polyhedron_from_space_dimension(&ps, 1, 1));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_is_empty(ps), 1);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_size(ps, &size));
  EXPECT(size == 0, 1);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_add_disjunct(ps, left));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_add_disjunct(ps, right));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_size(ps, &size));
  EXPECT(size == 2, 1);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_space_dimension(ps, &dimension));
  EXPECT(dimension == 1, 1);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_affine_dimension(ps, &dimension));
  EXPECT(dimension == 1, 1);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_is_bounded(ps), 1);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_is_universe(ps), 0);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_contains_integer_point(ps), 1);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_is_topologically_closed(ps), 1);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_is_discrete(ps), 0);
  closed_member(ps, 0, 1, 1);
  closed_member(ps, 2, 1, 0);
  closed_member(ps, 4, 1, 1);

  CHECK(ppl_new_Pointset_Powerset_C_Polyhedron_from_Pointset_Powerset_C_Polyhedron
        (&original, ps));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_equals_Pointset_Powerset_C_Polyhedron
         (ps, original), 1);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_add_disjunct(ps, bridge));
  closed_member(ps, 2, 1, 1);
  closed_member(original, 2, 1, 0);
  CHECK(ppl_new_Pointset_Powerset_C_Polyhedron_from_C_Polyhedron(&whole, hull));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_geometrically_equals_Pointset_Powerset_C_Polyhedron
         (ps, whole), 1);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_geometrically_covers_Pointset_Powerset_C_Polyhedron
         (original, whole), 0);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_pairwise_reduce(ps));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_omega_reduce(ps));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_size(ps, &size));
  EXPECT(size == 1, 1);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_strictly_contains_Pointset_Powerset_C_Polyhedron
         (ps, original), 1);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_contains_Pointset_Powerset_C_Polyhedron
         (original, ps), 0);

  CHECK(ppl_new_Pointset_Powerset_C_Polyhedron_from_C_Polyhedron(&gap, bridge));
  CHECK(ppl_new_Pointset_Powerset_C_Polyhedron_from_Pointset_Powerset_C_Polyhedron
        (&clip, original));
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_intersection_assign(clip, gap));
  closed_member(clip, 1, 1, 1);
  closed_member(clip, 2, 1, 0);
  closed_member(clip, 3, 1, 1);
  closed_member(clip, 4, 1, 0);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_is_discrete(clip), 1);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_is_disjoint_from_Pointset_Powerset_C_Polyhedron
         (clip, original), 0);
  CHECK(ppl_Pointset_Powerset_C_Polyhedron_upper_bound_assign(clip, original));
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_geometrically_equals_Pointset_Powerset_C_Polyhedron
         (clip, original), 1);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_OK(ps), 1);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_OK(original), 1);

  closed_iterators(original, left, right);
  EXPECT(ppl_Pointset_Powerset_C_Polyhedron_is_disjoint_from_Pointset_Powerset_C_Polyhedron
         (original, ps), 1);
  CHECK(ppl_delete_Pointset_Powerset_C_Polyhedron(clip));
  CHECK(ppl_delete_Pointset_Powerset_C_Polyhedron(gap));
  CHECK(ppl_delete_Pointset_Powerset_C_Polyhedron(whole));
  CHECK(ppl_delete_Pointset_Powerset_C_Polyhedron(original));
  CHECK(ppl_delete_Pointset_Powerset_C_Polyhedron(ps));
  CHECK(ppl_delete_Polyhedron(hull));
  CHECK(ppl_delete_Polyhedron(bridge));
  CHECK(ppl_delete_Polyhedron(right));
  CHECK(ppl_delete_Polyhedron(left));
}

#endif

#if defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron)
/*! @verifies PPL-SPEC-001561
    @verifies PPL-SPEC-001557
*/
static void
test_open(void) {
  ppl_Polyhedron_t left, right, middle, hull;
  ppl_Pointset_Powerset_NNC_Polyhedron_t ps, closed, whole, clip;
  ppl_dimension_type dimension;

  left = interval(0, 2, 1);
  right = interval(2, 4, 1);
  middle = interval(1, 3, 1);
  hull = interval(0, 4, 1);
  CHECK(ppl_new_Pointset_Powerset_NNC_Polyhedron_from_NNC_Polyhedron(&ps, left));
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_add_disjunct(ps, right));
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_space_dimension(ps, &dimension));
  EXPECT(dimension == 1, 1);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_affine_dimension(ps, &dimension));
  EXPECT(dimension == 1, 1);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_is_empty(ps), 0);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_is_universe(ps), 0);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_is_bounded(ps), 1);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_contains_integer_point(ps), 1);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_is_topologically_closed(ps), 0);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_is_discrete(ps), 0);
  open_member(ps, 0, 1, 0);
  open_member(ps, 1, 1, 1);
  open_member(ps, 2, 1, 0);
  open_member(ps, 3, 1, 1);
  open_member(ps, 4, 1, 0);

  CHECK(ppl_new_Pointset_Powerset_NNC_Polyhedron_from_Pointset_Powerset_NNC_Polyhedron
        (&closed, ps));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_equals_Pointset_Powerset_NNC_Polyhedron
         (ps, closed), 1);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_topological_closure_assign(closed));
  open_member(closed, 0, 1, 1);
  open_member(closed, 2, 1, 1);
  open_member(closed, 4, 1, 1);
  open_member(ps, 2, 1, 0);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_is_topologically_closed(closed), 1);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_geometrically_covers_Pointset_Powerset_NNC_Polyhedron
         (closed, ps), 1);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_geometrically_equals_Pointset_Powerset_NNC_Polyhedron
         (closed, ps), 0);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_strictly_contains_Pointset_Powerset_NNC_Polyhedron
         (closed, ps), 1);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_contains_Pointset_Powerset_NNC_Polyhedron
         (ps, closed), 0);

  CHECK(ppl_new_Pointset_Powerset_NNC_Polyhedron_from_NNC_Polyhedron(&whole, hull));
  CHECK(ppl_new_Pointset_Powerset_NNC_Polyhedron_from_NNC_Polyhedron(&clip, middle));
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_intersection_assign(clip, ps));
  open_member(clip, 3, 2, 1);
  open_member(clip, 5, 2, 1);
  open_member(clip, 1, 1, 0);
  open_member(clip, 2, 1, 0);
  open_member(clip, 3, 1, 0);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_contains_integer_point(clip), 0);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_difference_assign(closed, whole));
  open_member(closed, 0, 1, 1);
  open_member(closed, 2, 1, 0);
  open_member(closed, 4, 1, 1);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_is_discrete(closed), 1);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_is_disjoint_from_Pointset_Powerset_NNC_Polyhedron
         (closed, ps), 1);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_upper_bound_assign(clip, whole));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_geometrically_equals_Pointset_Powerset_NNC_Polyhedron
         (clip, whole), 1);
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_pairwise_reduce(clip));
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_omega_reduce(clip));
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_OK(clip), 1);
  EXPECT(ppl_Pointset_Powerset_NNC_Polyhedron_OK(ps), 1);
  open_iterators(ps, left, right);

  CHECK(ppl_delete_Pointset_Powerset_NNC_Polyhedron(clip));
  CHECK(ppl_delete_Pointset_Powerset_NNC_Polyhedron(whole));
  CHECK(ppl_delete_Pointset_Powerset_NNC_Polyhedron(closed));
  CHECK(ppl_delete_Pointset_Powerset_NNC_Polyhedron(ps));
  CHECK(ppl_delete_Polyhedron(hull));
  CHECK(ppl_delete_Polyhedron(middle));
  CHECK(ppl_delete_Polyhedron(right));
  CHECK(ppl_delete_Polyhedron(left));
}

#endif
#endif /* HAVE_POWERSET_TESTS */

/* @verifies PPL-SPEC-001523
   @verifies PPL-SPEC-001526
   @verifies PPL-SPEC-001528
   @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001557
   @verifies PPL-SPEC-001561 */
int
main(void) {
#if defined(HAVE_POWERSET_TESTS)
  CHECK(ppl_initialize());
#if defined(PPL_TEST_Pointset_Powerset_C_Polyhedron)
  test_closed();
#endif
#if defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron)
  test_open();
#endif
  CHECK(ppl_finalize());
  return 0;
#else
  return 77;
#endif
}
