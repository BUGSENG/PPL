/* Polyhedral value construction and exact boundary controls.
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
#include <utility>
#include <sstream>
#include <thread>

namespace {

/*!
  @verifies PPL-SPEC-001323
  @verifies PPL-SPEC-001324
  @verifies PPL-SPEC-001325
*/
const Variable x(0);
/*!
  @verifies PPL-SPEC-001323
  @verifies PPL-SPEC-001324
  @verifies PPL-SPEC-001325
*/
const Variable y(1);

/*! Included points and excluded closure endpoints define the open segment.
 * @verifies PPL-SPEC-001316
 * @verifies PPL-SPEC-001320
 */
bool
included_and_closure_points() {
  Generator_System rows(point(x, 2));
  rows.insert(closure_point(0 * x));
  rows.insert(closure_point(x));
  const NNC_Polyhedron actual(rows);
  NNC_Polyhedron wanted(1);
  wanted.add_constraint(x > 0);
  wanted.add_constraint(x < 1);
  if (actual != wanted) {
    return false;
  }
  try {
    C_Polyhedron invalid(rows);
    return false;
  } catch (const std::invalid_argument&) {
  }
  Generator_System directions(ray(x));
  try {
    NNC_Polyhedron invalid(directions);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return NNC_Polyhedron(Generator_System()).is_empty();
}

/*! Distinguished values retain dimension and reject reserved extents.
 * @verifies PPL-SPEC-001317
 */
bool
dimensions_and_limits() {
  for (dimension_type n : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      C_Polyhedron c(n, kind);
      NNC_Polyhedron p(n, kind);
      if (c.space_dimension() != n || p.space_dimension() != n ||
          c.is_empty() != (kind == EMPTY) ||
          p.is_empty() != (kind == EMPTY)) {
        return false;
      }
    }
  }
  try {
    C_Polyhedron invalid(not_a_dimension());
    return false;
  } catch (const std::length_error&) {
  }
  try {
    NNC_Polyhedron invalid(not_a_dimension());
    return false;
  } catch (const std::length_error&) {
  }
  return C_Polyhedron().is_universe() && NNC_Polyhedron().is_universe();
}

/*! Copies and exchanges own independent values across dimension changes.
 * @verifies PPL-SPEC-001318
 */
bool
owned_copy_assignment_exchange() {
  C_Polyhedron source(1);
  source.add_constraint(2 * x >= 1);
  C_Polyhedron copy(source);
  copy.add_constraint(x <= 3);
  if (source == copy || !source.contains(copy)) {
    return false;
  }
  C_Polyhedron assigned(3);
  if (&(assigned = source) != &assigned || assigned != source) {
    return false;
  }
  assigned = assigned;
  if (assigned != source) {
    return false;
  }
  const C_Polyhedron saved(copy);
  assigned.m_swap(copy);
  if (assigned != saved || copy != source) {
    return false;
  }
  swap(assigned, copy);
  if (assigned != source || copy != saved) {
    return false;
  }
  NNC_Polyhedron nnc(1);
  try {
    assigned.m_swap(nnc);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return assigned == source;
}

/*! Constraint conjunction, recycling and strict topology admission.
 * @verifies PPL-SPEC-001319
 */
bool
constraint_construction() {
  Constraint_System cs;
  cs.insert(2 * x >= 1);
  cs.insert(3 * x <= 7);
  std::ostringstream before;
  cs.ascii_dump(before);
  C_Polyhedron actual(cs);
  NNC_Polyhedron nnc(cs);
  if (C_Polyhedron(nnc) != actual) {
    return false;
  }
  std::ostringstream after;
  cs.ascii_dump(after);
  if (before.str() != after.str()) {
    return false;
  }
  Constraint_System recycled(cs);
  C_Polyhedron stolen(std::move(recycled));
  if (stolen != actual) {
    return false;
  }
  cs.insert(x < 2);
  try {
    C_Polyhedron invalid(cs);
    return false;
  } catch (const std::invalid_argument&) {
  }
  NNC_Polyhedron open(cs);
  return open.contains(NNC_Polyhedron(Generator_System(point(x))));
}

/*! Periodic restrictions are rejected by exact convex construction.
 * @verifies PPL-SPEC-001321
 */
bool
congruence_construction_and_capabilities() {
  Congruence_System eq;
  eq.insert((2 * x %= 1) / 0);
  C_Polyhedron actual(eq), expected(1);
  expected.add_constraint(2 * x == 1);
  Congruence_System recycled(eq);
  NNC_Polyhedron from_const(eq);
  NNC_Polyhedron nnc(std::move(recycled));
  if (actual != expected || C_Polyhedron(nnc) != expected ||
      from_const != NNC_Polyhedron(expected)) {
    return false;
  }
  Congruence_System periodic;
  periodic.insert((x %= 0) / 2);
  try {
    C_Polyhedron invalid(periodic);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return Polyhedron::can_recycle_constraint_systems() &&
         !Polyhedron::can_recycle_congruence_systems();
}

/*! NNC-to-closed conversion adds exactly the missing endpoints.
 * @verifies PPL-SPEC-001322
 */
bool
topology_conversion() {
  NNC_Polyhedron open(1);
  open.add_constraint(2 * x > 1);
  open.add_constraint(3 * x <= 7);
  C_Polyhedron expected(1);
  expected.add_constraint(2 * x >= 1);
  expected.add_constraint(3 * x <= 7);
  if (C_Polyhedron(open) != expected) {
    return false;
  }
  C_Polyhedron closed(3);
  if (&(closed = open) != &closed || closed != expected) {
    return false;
  }
  NNC_Polyhedron nnc(2);
  if (&(nnc = closed) != &nnc || nnc != NNC_Polyhedron(expected)) {
    return false;
  }
  return !open.is_topologically_closed();
}

/*! Axis bounds, difference/octagonal relations and grid equalities retain
 * meaning.
 * @verifies PPL-SPEC-001323
 * @verifies PPL-SPEC-001324
 * @verifies PPL-SPEC-001325
 */
bool
numerical_domain_conversions() {
  Rational_Box box(1);
  box.add_constraint(2 * x > 1);
  box.add_constraint(3 * x <= 7);
  NNC_Polyhedron expected(1);
  expected.add_constraint(2 * x > 1);
  expected.add_constraint(3 * x <= 7);
  if (NNC_Polyhedron(box) != expected ||
      C_Polyhedron(box) != C_Polyhedron(expected)) {
    return false;
  }
  BD_Shape<mpq_class> bd(2);
  bd.add_constraint(x - y <= 2);
  bd.add_constraint(y <= 1);
  C_Polyhedron bd_expected(2);
  bd_expected.add_constraint(x - y <= 2);
  bd_expected.add_constraint(y <= 1);
  if (C_Polyhedron(bd) != bd_expected ||
      NNC_Polyhedron(bd) != NNC_Polyhedron(bd_expected)) {
    return false;
  }
  Octagonal_Shape<mpq_class> oct(2);
  oct.add_constraint(x + y <= 3);
  oct.add_constraint(x - y >= -1);
  C_Polyhedron oct_expected(2);
  oct_expected.add_constraint(x + y <= 3);
  oct_expected.add_constraint(x - y >= -1);
  if (C_Polyhedron(oct) != oct_expected) {
    return false;
  }
  Grid grid(2);
  grid.add_congruence((2 * x - y %= 1) / 0);
  grid.add_congruence((x %= 0) / 3);
  C_Polyhedron hull(2);
  hull.add_constraint(2 * x - y == 1);
  return C_Polyhedron(grid) == hull &&
         NNC_Polyhedron(grid) == NNC_Polyhedron(hull);
}

/*! Periodic intersections depend on included endpoints, not closure
 * witnesses.
 * @verifies PPL-SPEC-001334
 */
bool
congruence_endpoint_relations() {
  NNC_Polyhedron p(1);
  p.add_constraint(x > 0);
  p.add_constraint(x < 1);
  if (p.relation_with((x %= 0) / 1) != Poly_Con_Relation::is_disjoint()) {
    return false;
  }
  p.add_generator(point());
  return p.relation_with((x %= 0) / 1) ==
         Poly_Con_Relation::strictly_intersects();
}

/*! Singleton and proper-containment predicates agree with literal sets.
 * @verifies PPL-SPEC-001329
 * @verifies PPL-SPEC-001331
 */
bool
discrete_containment_and_hash() {
  C_Polyhedron singleton(1), interval(1);
  singleton.add_constraint(2 * x == 1);
  interval.add_constraint(x >= 0);
  interval.add_constraint(x <= 1);
  C_Polyhedron same(singleton);
  same.minimized_generators();
  return singleton.is_discrete() && !interval.is_discrete() &&
         C_Polyhedron(1, EMPTY).is_discrete() &&
         interval.strictly_contains(singleton) &&
         !singleton.strictly_contains(interval) &&
         !singleton.strictly_contains(singleton) &&
         singleton.hash_code() == same.hash_code();
}

/*! Default widening selects H79, including its token update.
 * @verifies PPL-SPEC-001365
 */
bool
default_widening_selects_h79() {
  C_Polyhedron previous(1), current(1);
  previous.add_constraint(x >= 0);
  previous.add_constraint(x <= 1);
  current.add_constraint(x >= 0);
  current.add_constraint(x <= 2);
  for (unsigned count : {0U, 1U, 2U}) {
    C_Polyhedron actual(current), expected(current);
    unsigned actual_tokens = count, expected_tokens = count;
    actual.widening_assign(previous, &actual_tokens);
    expected.H79_widening_assign(previous, &expected_tokens);
    if (actual != expected || actual_tokens != expected_tokens) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001373
*/
class Capture_Standard_Error {
  std::ostringstream text_;
  std::streambuf* previous_;

public:
  /*!
    @verifies PPL-SPEC-001373
  */
  Capture_Standard_Error() : previous_(std::cerr.rdbuf(text_.rdbuf())) {
  }

  /*! \brief
    Restore the standard-error stream buffer saved before diagnostic
    capture.

    @verifies PPL-SPEC-001373
  */
  ~Capture_Standard_Error() {
    std::cerr.rdbuf(previous_);
  }

  /*!
    @verifies PPL-SPEC-001373
  */
  std::string
  str() const {
    return text_.str();
  }
};

/*! Standard-error output follows the corresponding stream overloads.
 * @verifies PPL-SPEC-001373
 */
bool
standard_error_output() {
  C_Polyhedron value(1);
  value.add_constraint(2 * x == 1);
  std::ostringstream ascii;
  value.ascii_dump(ascii);
  {
    Capture_Standard_Error output;
    value.ascii_dump();
    if (output.str() != ascii.str()) {
      return false;
    }
  }
  {
    Capture_Standard_Error output;
    value.print();
    if (output.str().empty()) {
      return false;
    }
  }
  return value.relation_with(point(x, 2))
    .implies(Poly_Gen_Relation::subsumes());
}

/*! A worker owns its initialization through destruction of its last value.
 * @verifies PPL-SPEC-001316
 */
bool
worker_initialization_lifetime() {
#ifdef PPL_THREAD_SAFE
  bool valid = false;
  std::thread worker([&valid]() {
    try {
      Thread_Init initialization;
      C_Polyhedron value(1);
      value.add_constraint(Variable(0) == 1);
      valid = value.contains_integer_point() && value.affine_dimension() == 0;
    } catch (...) {
      valid = false;
    }
  });
  worker.join();
  return valid;
#else
  return true;
#endif
}

/*! Zero-dimensional descriptors retain topology admission and source ownership.
 * @verifies PPL-SPEC-001319 Checks constant conjunctions and const-input histories.
 * @verifies PPL-SPEC-001320 Checks empty, supported and closure-only systems.
 */
bool
zero_dimensional_descriptor_construction() {
  for (Representation rep : {DENSE, SPARSE}) {
    const Linear_Expression zero(Coefficient(0), rep);
    for (unsigned kind = 0; kind != 3; ++kind) {
      Constraint_System rows(rep);
      for (unsigned n = 0; n != 5; ++n) {
        rows.insert(kind == 0 ? zero >= 0 : kind == 1 ? zero >= 1 : zero > 0);
      }
      std::ostringstream before;
      rows.ascii_dump(before);
      const NNC_Polyhedron nnc(rows);
      if (nnc.space_dimension() != 0 || nnc.is_empty() != (kind != 0)) {
        return false;
      }
      if (kind != 2) {
        const C_Polyhedron closed(rows);
        if (closed.space_dimension() != 0 || closed.is_empty() != (kind != 0)) {
          return false;
        }
      } else {
        try {
          const C_Polyhedron invalid(rows);
          return false;
        } catch (const std::invalid_argument&) {
        }
      }
      std::ostringstream after;
      rows.ascii_dump(after);
      if (before.str() != after.str()) {
        return false;
      }
    }
    for (unsigned kind = 0; kind != 4; ++kind) {
      Generator_System rows(rep);
      if (kind == 1) {
        rows.insert(closure_point(zero, 1, rep));
        rows.insert(point(zero, 1, rep));
      } else if (kind == 2) {
        rows.insert(point(zero, 1, rep));
        rows.insert(closure_point(zero, 1, rep));
      } else if (kind == 3) {
        rows.insert(closure_point(zero, 1, rep));
      }
      std::ostringstream before;
      rows.ascii_dump(before);
      for (bool closed : {false, true}) {
        const bool reject = kind == 3 || (closed && kind == 2);
        try {
          if (closed) {
            const C_Polyhedron value(rows);
            if (reject || value.space_dimension() != 0
                || value.is_empty() != (kind == 0)) {
              return false;
            }
          } else {
            const NNC_Polyhedron value(rows);
            if (reject || value.space_dimension() != 0
                || value.is_empty() != (kind == 0)) {
              return false;
            }
          }
        } catch (const std::invalid_argument&) {
          if (!reject) {
            return false;
          }
        }
      }
      std::ostringstream after;
      rows.ascii_dump(after);
      if (before.str() != after.str()) {
        return false;
      }
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-001316 Checks projective row normalization before
    bounded admission, closed/NNC endpoints and unchanged input descriptors. */
bool primitive_geometric_rows_cancel_large_products() {
  unsigned bits = 64;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  bits = PPL_COEFFICIENT_BITS;
#endif
  Coefficient k(1);
  for (unsigned i = 0; i < bits - 2; ++i) k *= 2;
  const Coefficient successor(k + 1);
  const Variable first_coordinate(0), second_coordinate(1);
  for (Representation r : {DENSE, SPARSE}) {
    Constraint_System equations(r);
    equations.insert(k*first_coordinate + second_coordinate == successor);
    equations.insert(first_coordinate + k*second_coordinate == successor);
    std::ostringstream before;
    equations.ascii_dump(before);
    // Subtraction gives (k-1)*(x-y)=0, then x=y=1. The raw
    // determinant k*k-1 need not fit a stored coefficient.
    for (bool nnc : {false, true}) {
      NNC_Polyhedron actual = nnc ? NNC_Polyhedron(equations)
        : NNC_Polyhedron(C_Polyhedron(equations));
      const Generator_System& points = actual.minimized_generators();
      auto i = points.begin();
      if (i == points.end() || !i->is_point() || i->coefficient(first_coordinate) != 1
          || i->coefficient(second_coordinate) != 1 || i->divisor() != 1) return false;
      ++i;
      if (i != points.end() || !actual.OK()) return false;
    }
    std::ostringstream after;
    equations.ascii_dump(after);
    if (before.str() != after.str()) return false;

  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(primitive_geometric_rows_cancel_large_products);
DO_TEST(zero_dimensional_descriptor_construction);
DO_TEST(included_and_closure_points);
DO_TEST(dimensions_and_limits);
DO_TEST(owned_copy_assignment_exchange);
DO_TEST(constraint_construction);
DO_TEST(congruence_construction_and_capabilities);
DO_TEST(topology_conversion);
DO_TEST(numerical_domain_conversions);
DO_TEST(congruence_endpoint_relations);
DO_TEST(discrete_containment_and_hash);
DO_TEST(default_widening_selects_h79);
DO_TEST(standard_error_output);
DO_TEST(worker_initialization_lifetime);
END_MAIN
