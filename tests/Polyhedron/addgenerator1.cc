/* Test Polyhedron::add_generator().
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
#include <utility>

#include <vector>

namespace {

/*!
 * @verifies PPL-SPEC-001340
 */
bool
horizontal_ray_removes_redundant_vertices() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(point(A + 2*B));
  gs.insert(point(A + B));
  gs.insert(point(2*A + 2*B));
  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph ***");

  ph.add_generator(ray(A));

  Generator_System known_gs;
  known_gs.insert(point());
  known_gs.insert(point(A + 2*B));
  known_gs.insert(ray(A));
  C_Polyhedron known_result(known_gs);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after ph.add_generator(ray(A)) ***");

  return ok;
}

/*!
  \brief Check empty generator system retains space dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001340
  @verifies PPL-SPEC-001327
*/
bool
empty_generator_system_retains_space_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph_empty(2, EMPTY);
  Generator_System gs1 = ph_empty.generators();
  assert(gs1.space_dimension() == ph_empty.space_dimension());

  gs1.insert(point());
  gs1.insert(ray(A));
  C_Polyhedron ph1(gs1);

  print_generators(ph1, "*** ph1 ***");

  C_Polyhedron known_result1(2);
  known_result1.add_constraint(A >= 0);
  known_result1.add_constraint(B == 0);

  Generator_System gs2 = ph_empty.generators();
  assert(gs2.space_dimension() == ph_empty.space_dimension());

  gs2.insert(point(C));
  gs2.insert(line(C));
  gs2.insert(ray(A));
  C_Polyhedron ph2(gs2);

  print_generators(ph2, "*** ph2 ***");

  C_Polyhedron known_result2(3);
  known_result2.add_constraint(A >= 0);
  known_result2.add_constraint(B == 0);

  bool ok = (ph1 == known_result1 && ph2 == known_result2);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
origin_makes_zero_dimensional_empty_universal() {
  C_Polyhedron ph(0, EMPTY);
  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(0, UNIVERSE);
  print_constraints(known_result, "*** known_result ***");

  ph.add_generator(point());

  bool ok = (ph == known_result);
  print_constraints(ph, "*** ph.add_generator(point()) ***");

  return ok;
}


/*!
 * @verifies PPL-SPEC-001340
 */
bool
add_nnc_generator(C_Polyhedron& target, const NNC_Polyhedron& donor,
                  Generator::Type kind) {
  const Generator_System& generators = donor.minimized_generators();
  for (const auto& generator : std::as_const(generators)) {
    if (generator.type() == kind) {
      target.add_generator(generator);
      return true;
    }
  }
  return false;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
import_rational_nnc_point_into_closed_segment() {
  const Variable A(0), B(1);
  NNC_Polyhedron donor(2);
  donor.add_constraint(3*A == 1);
  donor.add_constraint(B == 0);
  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  (void) ph.minimized_generators();
  const bool added = add_nnc_generator(ph, donor, Generator::POINT);

  // Import the included point (1/3,0), preserving its rational divisor.
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(3*A <= 1);
  expected.add_constraint(B == 0);
  const bool ok = added && ph == expected && ph.OK();
  print_constraints(ph, "*** imported NNC point extends pending segment ***");
  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
import_nnc_diagonal_line() {
  const Variable A(0), B(1);
  NNC_Polyhedron donor(2);
  donor.add_constraint(A == B);
  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  (void) ph.minimized_generators();
  const bool added = add_nnc_generator(ph, donor, Generator::LINE);

  // Either orientation of the diagonal line spans exactly A == B.
  C_Polyhedron expected(2);
  expected.add_constraint(A == B);
  const bool ok = added && ph == expected && ph.OK();
  print_constraints(ph, "*** imported NNC line spans pending diagonal ***");
  return ok;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
import_nnc_vertical_ray_after_horizontal_line() {
  const Variable A(0), B(1);
  NNC_Polyhedron donor(2);
  donor.add_constraint(A == 0);
  donor.add_constraint(B >= 0);
  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  ph.add_generator(line(A));
  (void) ph.minimized_generators();
  const bool added = add_nnc_generator(ph, donor, Generator::RAY);

  // A full horizontal line and the positive vertical ray give B >= 0.
  C_Polyhedron expected(2);
  expected.add_constraint(B >= 0);
  const bool ok = added && ph == expected && ph.OK();
  print_constraints(ph, "*** imported NNC ray extends pending half-plane ***");
  return ok;
}

// These are public construction histories, not hand-edited status flags.
// In the pending case, materialize a nonempty generator cache before adding
// the incompatible rows; the operation under test must discover emptiness.
/*!
  @verifies PPL-SPEC-001340
*/
enum class Empty_Receiver_History {
  MARKED_EMPTY, UNCONVERTED_CONSTRAINTS, PENDING_CONSTRAINTS
};

/*!
  @verifies PPL-SPEC-001340
*/
C_Polyhedron
empty_receiver(Empty_Receiver_History history) {
  const Variable A(0), B(1);
  if (history == Empty_Receiver_History::MARKED_EMPTY) {
    return C_Polyhedron(2, EMPTY);
  }
  if (history == Empty_Receiver_History::UNCONVERTED_CONSTRAINTS) {
    Constraint_System rows;
    rows.insert(A >= 1);
    rows.insert(A <= 0);
    rows.insert(B == 0);
    return C_Polyhedron(rows);
  }
  C_Polyhedron result(2);
  result.add_constraint(A >= 0);
  result.add_constraint(A <= 4);
  result.add_constraint(B == 0);
  (void) result.minimized_generators();
  result.add_constraint(A >= 1);
  result.add_constraint(A <= 0);
  return result;
}

/*!
  @verifies PPL-SPEC-001340
*/
C_Polyhedron
literal_rational_point(int first, int second, int denominator) {
  const Variable A(0), B(1);
  C_Polyhedron result(2);
  result.add_constraint(denominator*A == first);
  result.add_constraint(denominator*B == second);
  return result;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
point_insertion_resolves_every_deferred_empty_receiver_to_a_singleton() {
  const Variable A(0), B(1);
  for (const auto history : {Empty_Receiver_History::MARKED_EMPTY,
                             Empty_Receiver_History::UNCONVERTED_CONSTRAINTS,
                             Empty_Receiver_History::PENDING_CONSTRAINTS}) {
    for (const int first : {-3, 0, 5}) {
      for (const int second : {-2, 0, 7}) {
        for (const int denominator : {1, 2, 3}) {
          C_Polyhedron actual = empty_receiver(history);
          const C_Polyhedron untouched(actual);
          actual.add_generator(point(first*A + second*B, denominator));
          const C_Polyhedron expected
            = literal_rational_point(first, second, denominator);
          if (actual != expected || !actual.OK()
              || !untouched.is_empty() || untouched.space_dimension() != 2
              || !untouched.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
nonpoint_rejection_after_deferred_emptiness_allows_exact_point_recovery() {
  const Variable A(0), B(1);
  std::vector<Generator> unsupported = {ray(A), ray(-A), line(A + B)};
#ifdef DERIVED_TEST
  unsupported.push_back(closure_point(A + B));
#endif // defined(DERIVED_TEST)
  for (const auto history : {Empty_Receiver_History::MARKED_EMPTY,
                             Empty_Receiver_History::UNCONVERTED_CONSTRAINTS,
                             Empty_Receiver_History::PENDING_CONSTRAINTS}) {
    for (const auto& seed : unsupported) {
      C_Polyhedron actual = empty_receiver(history);
      const C_Polyhedron untouched(actual);
      bool rejected = false;
      try {
        actual.add_generator(seed);
      }
      catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (!rejected || !actual.is_empty() || !actual.OK()
          || !untouched.is_empty() || !untouched.OK()) {
        return false;
      }
      actual.add_generator(point(2*A - 3*B, 2));
      if (actual != literal_rational_point(2, -3, 2) || !actual.OK()
          || !untouched.is_empty()) {
        return false;
      }
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
compatible_pending_rows_and_lazy_constraints_keep_literal_generator_hulls() {
  const Variable A(0), B(1);
  for (const bool pending : {false, true}) {
    for (const unsigned kind : {0U, 1U, 2U, 3U}) {
      for (const int upper : {5, 6, 9}) {
        Constraint_System rows;
        rows.insert(A >= (pending ? 0 : 1));
        rows.insert(A <= 4);
        rows.insert(B == 0);
        C_Polyhedron actual(rows);
        if (pending) {
          (void) actual.minimized_generators();
          actual.add_constraint(A >= 1);
        }
        const C_Polyhedron untouched(actual);
        C_Polyhedron bulk(actual);
        Generator_System additions;
        C_Polyhedron expected(2);
        expected.add_constraint(B == 0);
        if (kind == 0) {
          actual.add_generator(point(upper*A));
          additions.insert(point(upper*A));
          expected.add_constraint(A >= 1);
          expected.add_constraint(A <= upper);
        }
        else if (kind == 1) {
          actual.add_generator(ray(A));
          additions.insert(ray(A));
          expected.add_constraint(A >= 1);
        }
        else if (kind == 2) {
          actual.add_generator(ray(-A));
          additions.insert(ray(-A));
          expected.add_constraint(A <= 4);
        }
        else {
          actual.add_generator(line(A));
          additions.insert(line(A));
        }
        C_Polyhedron original(2);
        original.add_constraint(A >= 1);
        original.add_constraint(A <= 4);
        original.add_constraint(B == 0);
        bulk.add_generators(additions);
        if (actual != expected || bulk != expected || !bulk.OK()
            || untouched != original
            || !actual.OK() || !untouched.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
bulk_generators_replace_deferred_empty_receivers_with_literal_sets() {
  const Variable A(0), B(1);
  for (const auto history : {Empty_Receiver_History::MARKED_EMPTY,
                             Empty_Receiver_History::UNCONVERTED_CONSTRAINTS,
                             Empty_Receiver_History::PENDING_CONSTRAINTS}) {
    for (const int first : {-3, 0, 5}) {
      for (const int second : {-2, 0, 7}) {
        for (const unsigned kind : {0U, 1U, 2U}) {
          C_Polyhedron actual = empty_receiver(history);
          const C_Polyhedron untouched(actual);
          Generator_System inserted;
          inserted.insert(point(first*A + second*B));
          C_Polyhedron expected(2);
          expected.add_constraint(B == second);
          if (kind == 0) {
            inserted.insert(point((first + 2)*A + second*B));
            expected.add_constraint(A >= first);
            expected.add_constraint(A <= first + 2);
          }
          else if (kind == 1) {
            inserted.insert(ray(A));
            expected.add_constraint(A >= first);
          }
          else {
            inserted.insert(line(A));
          }
          const Generator_System saved(inserted);
          actual.add_generators(inserted);
          if (actual != expected || !actual.OK() || inserted != saved
              || !untouched.is_empty() || !untouched.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001340
 */
bool
lazy_empty_generator_and_constraint_queries_keep_their_exact_contracts() {
  const Variable A(0), B(1);
  const std::vector<Constraint> queries = {
    A >= 0, A == 2, A + B <= -3, 2*A - B == 1
  };
  for (const auto history : {Empty_Receiver_History::MARKED_EMPTY,
                             Empty_Receiver_History::UNCONVERTED_CONSTRAINTS,
                             Empty_Receiver_History::PENDING_CONSTRAINTS}) {
    C_Polyhedron generators_first = empty_receiver(history);
    const Generator_System& generators = generators_first.generators();
    if (!generators.empty() || generators.space_dimension() != 2
        || !generators_first.is_empty() || !generators_first.OK()) {
      return false;
    }
    for (const auto& query : queries) {
      C_Polyhedron relation_first = empty_receiver(history);
      const Poly_Con_Relation relation = relation_first.relation_with(query);
      // The empty set is included in and disjoint from every constraint,
      // and vacuously saturates every boundary hyperplane.
      if (!relation.implies(Poly_Con_Relation::is_included())
          || !relation.implies(Poly_Con_Relation::is_disjoint())
          || !relation.implies(Poly_Con_Relation::saturates())
          || !relation_first.is_empty() || !relation_first.OK()) {
        return false;
      }
      relation_first.add_generator(point(A - 2*B));
      if (relation_first != literal_rational_point(1, -2, 1)
          || !relation_first.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check compatible pending queries retain literal interval generators
  and relations.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001340
  @verifies PPL-SPEC-001327
*/
bool
compatible_pending_queries_retain_literal_interval_generators_and_relations() {
  const Variable A(0), B(1);
  const std::vector<Constraint> queries = {
    A >= 0, A == 2, A + B <= -3, 2*A - B == 1
  };
  for (const bool pending : {false, true}) {
    for (unsigned query_index = 0; query_index != queries.size();
         ++query_index) {
      Constraint_System rows;
      rows.insert(A >= (pending ? 0 : 1));
      rows.insert(A <= 4);
      rows.insert(B == 0);
      C_Polyhedron relation_first(rows);
      if (pending) {
        (void) relation_first.minimized_generators();
        relation_first.add_constraint(A >= 1);
      }
      C_Polyhedron generators_first(relation_first);
      C_Polyhedron expected(2);
      expected.add_constraint(A >= 1);
      expected.add_constraint(A <= 4);
      expected.add_constraint(B == 0);
      const Poly_Con_Relation relation
        = relation_first.relation_with(queries[query_index]);
      // [1,4]x{0} is included in A>=0, meets A==2 and is disjoint
      // from A+B<=-3 and 2*A-B==1. None is saturated everywhere.
      if (relation.implies(Poly_Con_Relation::is_included())
            != (query_index == 0)
          || relation.implies(Poly_Con_Relation::is_disjoint())
            != (query_index >= 2)
          || relation.implies(Poly_Con_Relation::saturates())
          || relation_first != expected || !relation_first.OK()) {
        return false;
      }
      const C_Polyhedron rebuilt(generators_first.generators());
      if (rebuilt != expected || generators_first != expected
          || !rebuilt.OK() || !generators_first.OK()) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(horizontal_ray_removes_redundant_vertices);
  DO_TEST(empty_generator_system_retains_space_dimension);
  DO_TEST(origin_makes_zero_dimensional_empty_universal);
  DO_TEST(import_rational_nnc_point_into_closed_segment);
  DO_TEST(import_nnc_diagonal_line);
  DO_TEST(import_nnc_vertical_ray_after_horizontal_line);
  DO_TEST(point_insertion_resolves_every_deferred_empty_receiver_to_a_singleton);
  DO_TEST(nonpoint_rejection_after_deferred_emptiness_allows_exact_point_recovery);
  DO_TEST(compatible_pending_rows_and_lazy_constraints_keep_literal_generator_hulls);
  DO_TEST(bulk_generators_replace_deferred_empty_receivers_with_literal_sets);
  DO_TEST(lazy_empty_generator_and_constraint_queries_keep_their_exact_contracts);
  DO_TEST(compatible_pending_queries_retain_literal_interval_generators_and_relations);
END_MAIN
