/* Bounded-difference foundations with independent rational models.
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

#include "checked_test_conversions.hh"
#include "ppl_test.hh"
#include "bdshapevalueoracle.hh"
#include "boxallocationfixture.hh"
#include <cmath>
#include <cstdint>

namespace {

using namespace BD_Shape_Value_Oracle;
/*!
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001066
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001069
*/
using B = BD_Shape<mpq_class>;
/*!
  @verifies PPL-SPEC-001058
  @verifies PPL-SPEC-001059
  @verifies PPL-SPEC-001060
  @verifies PPL-SPEC-001061
*/
const Complexity_Class complexities[] = {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY,
                                         POLYNOMIAL_COMPLEXITY};

/*!
  @verifies PPL-SPEC-001066
*/
mpz_class
integer(Coefficient_traits::const_reference c) {
  mpz_class z;
  assign_r(z, c, ROUND_NOT_NEEDED);
  return z;
}

/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001058
  @verifies PPL-SPEC-001059
  @verifies PPL-SPEC-001061
  @verifies PPL-SPEC-001063
  @verifies PPL-SPEC-001064
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001069
  @verifies PPL-SPEC-001070
  @verifies PPL-SPEC-001071
*/
mpq_class
rational(Coefficient_traits::const_reference n,
         Coefficient_traits::const_reference d) {
  mpq_class q(integer(n), integer(d));
  q.canonicalize();
  return q;
}

/*!
  @verifies PPL-SPEC-001063
  @verifies PPL-SPEC-001064
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001069
  @verifies PPL-SPEC-001070
  @verifies PPL-SPEC-001071
*/
bool
canonical_pair(Coefficient_traits::const_reference n,
               Coefficient_traits::const_reference d) {
  if (d <= 0) {
    return false;
  }
  const mpz_class numerator = integer(n), denominator = integer(d);
  mpz_class divisor;
  mpz_gcd(divisor.get_mpz_t(), numerator.get_mpz_t(),
          denominator.get_mpz_t());
  return divisor == 1;
}

/*!
  @verifies PPL-SPEC-001066
*/
std::vector<Linear>
rows(const Constraint_System& cs) {
  std::vector<Linear> result;
  for (const auto& c : cs) {
    Linear row{std::vector<int>(cs.space_dimension()), 0,
               c.is_equality()            ? 0U
               : c.is_strict_inequality() ? 2U
                                          : 1U};
    const mpz_class b = integer(c.inhomogeneous_term());
    if (!b.fits_sint_p()) {
      throw std::overflow_error(
        "Test row constant exceeds oracle integer range.");
    }
    row.b = PPL_Test::checked_int(b);
    for (unsigned i = 0; i < row.a.size(); ++i) {
      const mpz_class a = integer(c.coefficient(Variable(i)));
      if (!a.fits_sint_p()) {
        throw std::overflow_error(
          "Test row coefficient exceeds oracle integer range.");
      }
      row.a[i] = PPL_Test::checked_int(a);
    }
    result.push_back(row);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001066
*/
template <typename T>
bool
matches(const BD_Shape<T>& actual, unsigned n,
        const std::vector<Linear>& expected) {
  return actual.OK() && actual.space_dimension() == n &&
         same(n, rows(actual.constraints()), expected);
}

/*! @verifies PPL-SPEC-001056 Checks the independent affine projection model
 * against literal correlated sets and real fractional membership. */
bool
oracle_controls() {
  const auto source =
    std::vector<Linear>{{{1, -1}, -1, 0}, {{0, 1}, 2, 1}, {{0, -1}, 3, 1}};
  const Range x = range(2, source, {{1, 0}, 0, 1}),
              difference = range(2, source, {{1, -1}, 0, 1});
  return !x.empty && x.axis.lower == -1 && x.axis.upper == 4 &&
         difference.axis.lower == 1 && difference.axis.upper == 1 &&
         affine_dimension(2, source) == 1 && bounded(2, source) &&
         member(source, {q(3, 2), q(1, 2)}) &&
         same(1, integral_abstraction({{{3}, -1, 0}}),
              {{{1}, 0, 1}, {{-1}, 1, 1}});
}

/*! @verifies PPL-SPEC-001056
    @verifies PPL-SPEC-001057 Checks literal empty/universe meanings and
   dimensions. */
bool
dimensioned_values() {
  static_assert(std::is_same_v<B::coefficient_type_base, mpq_class>);
  const B default_value;
  if (default_value.space_dimension() != 0 || !default_value.is_universe()) {
    return false;
  }
  for (unsigned n : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const B actual(n, kind);
      const std::vector<Linear> expected =
        kind == EMPTY ? std::vector<Linear>{{std::vector<int>(n), -1, 1}}
                      : std::vector<Linear>{};
      if (!matches(actual, n, expected) ||
          actual.is_empty() != (kind == EMPTY) ||
          actual.is_universe() != (kind == UNIVERSE)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001058
    @verifies PPL-SPEC-001060 Checks independent ownership, copy/assignment,
   self operations and exchange across dimensions and cache states. */
bool
ownership_and_exchange() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& source_rows : systems(n)) {
      for (unsigned cache = 0; cache < 3; ++cache) {
        B source(constraints(n, source_rows));
        if (cache == 1) {
          (void)source.constraints();
        }
        if (cache == 2) {
          (void)source.minimized_constraints();
        }
        for (Complexity_Class complexity : complexities) {
          B copied(source, complexity), assigned(0, EMPTY);
          if (&(assigned = source) != &assigned) {
            return false;
          }
          const B* assignment_alias = &assigned;
          assigned = *assignment_alias;
          if (!matches(copied, n, source_rows) ||
              !matches(assigned, n, source_rows)) {
            return false;
          }
          B other(n + 1, UNIVERSE);
          copied.m_swap(other);
          if (!matches(other, n, source_rows) || !copied.is_universe() ||
              copied.space_dimension() != n + 1) {
            return false;
          }
          swap(copied, other);
          copied.m_swap(copied);
          if (!matches(copied, n, source_rows) ||
              !matches(source, n, source_rows)) {
            return false;
          }
          copied = B(n, EMPTY);
          if (!matches(source, n, source_rows) ||
              !matches(assigned, n, source_rows)) {
            return false;
          }
        }
      }
    }
  }
  B survivor;
  {
    const B source(constraints(2, {{{1, -1}, -1, 0}}));
    survivor = source;
  }
  return matches(survivor, 2, {{{1, -1}, -1, 0}});
}

/*! @verifies PPL-SPEC-001059
    @verifies PPL-SPEC-001061 Checks exact rational conjunctions and best
   outward integral bound conversion, including fractional equalities. */
bool
constraints_and_profile_conversion() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& source_rows : systems(n)) {
      const Constraint_System cs = constraints(n, source_rows);
      const std::string saved = record(cs);
      const B exact(cs);
      const auto rounded_rows = integral_abstraction(source_rows);
      const BD_Shape<mpz_class> integral(cs);
      if (!matches(exact, n, source_rows) ||
          !matches(integral, n, rounded_rows) || record(cs) != saved) {
        return false;
      }
      for (Complexity_Class complexity : complexities) {
        const BD_Shape<mpz_class> converted(exact, complexity);
        const B restored(converted, complexity);
        if (!converted.OK() || converted.is_empty() != exact.is_empty() ||
            !subset(n, source_rows, rows(converted.constraints())) ||
            !matches(restored, n, rows(converted.constraints())) ||
            !matches(exact, n, source_rows)) {
          return false;
        }
      }
    }
  }
  for (unsigned n : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const B source(n, kind);
      const BD_Shape<mpz_class> converted(source);
      const B restored(converted);
      if (converted.space_dimension() != n ||
          restored.space_dimension() != n ||
          converted.is_empty() != (kind == EMPTY) ||
          restored.is_empty() != (kind == EMPTY) ||
          converted.is_universe() != (kind == UNIVERSE) ||
          restored.is_universe() != (kind == UNIVERSE) ||
          source.is_empty() != (kind == EMPTY) ||
          source.is_universe() != (kind == UNIVERSE)) {
        return false;
      }
    }
  }
  return !B::can_recycle_constraint_systems();
}

/*! @verifies PPL-SPEC-001061
    @verifies PPL-SPEC-001062 Checks unsupported strict/general rows and
   proper congruences, including after constant falsehood. */
bool
descriptor_admission_and_congruences() {
  const Variable x(0), y(1);
  const auto rejects = [](const auto& source) {
    try {
      B result(source);
    } catch (const std::invalid_argument&) {
      return true;
    }
    return false;
  };
  for (bool false_first : {false, true}) {
    for (const Constraint& unsupported :
         {x > 0, x + y >= 0, 2 * x - y <= 1}) {
      Constraint_System cs;
      cs.set_space_dimension(2);
      if (false_first) {
        cs.insert(Linear_Expression(0) == 1);
      }
      cs.insert(unsupported);
      const std::string saved = record(cs);
      if (!rejects(cs) || record(cs) != saved) {
        return false;
      }
    }
  }
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& source_rows : systems(n)) {
      bool equality_only = true;
      for (const Linear& row : source_rows) {
        equality_only = equality_only && row.relation == 0;
      }
      if (!equality_only && !source_rows.empty()) {
        continue;
      }
      Congruence_System cgs;
      cgs.set_space_dimension(n);
      for (const Linear& row : source_rows) {
        cgs.insert(congruence(row, 0));
      }
      const std::string saved = record(cgs);
      if (!matches(B(cgs), n, source_rows) || record(cgs) != saved) {
        return false;
      }
    }
  }
  for (bool false_first : {false, true}) {
    for (bool relational : {false, true}) {
      Congruence_System cgs;
      cgs.set_space_dimension(2);
      if (false_first) {
        cgs.insert(congruence({{0, 0}, 1, 0}, 0));
      }
      cgs.insert(
        congruence({{1, relational ? 1 : 0}, 0, 0}, relational ? 0 : 2));
      if (!rejects(cgs)) {
        return false;
      }
    }
  }
  for (int b : {0, 1, 2}) {
    Congruence_System cgs;
    cgs.set_space_dimension(2);
    cgs.insert(congruence({{0, 0}, b, 0}, 2));
    B actual(cgs);
    if (actual.is_empty() != (b % 2 != 0)) {
      return false;
    }
  }
  return !B::can_recycle_congruence_systems();
}

/*! @verifies PPL-SPEC-001063
    @verifies PPL-SPEC-001064 Checks independent affine-hull dimensions and
   owned equivalent defining/equality exports. */
bool
dimensions_and_exports() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& source_rows : systems(n)) {
      B source(constraints(n, source_rows));
      const unsigned dimension =
        BD_Shape_Value_Oracle::affine_dimension(n, source_rows);
      Constraint_System cs = source.constraints(),
                        minimal = source.minimized_constraints();
      const Congruence_System cgs = source.congruences(),
                              minimal_cgs = source.minimized_congruences();
      if (source.space_dimension() != n ||
          source.affine_dimension() != dimension ||
          cs.space_dimension() != n || minimal.space_dimension() != n ||
          !same(n, rows(cs), source_rows) ||
          !same(n, rows(minimal), source_rows)) {
        return false;
      }
      const B affine(cgs), minimal_affine(minimal_cgs);
      if (affine.space_dimension() != n ||
          minimal_affine.space_dimension() != n ||
          affine.affine_dimension() != dimension ||
          minimal_affine.affine_dimension() != dimension ||
          !subset(n, source_rows, rows(affine.constraints())) ||
          !subset(n, source_rows, rows(minimal_affine.constraints()))) {
        return false;
      }
      const auto minimal_rows = rows(minimal);
      for (unsigned i = 0; i < minimal_rows.size(); ++i) {
        if (std::all_of(minimal_rows[i].a.begin(), minimal_rows[i].a.end(),
                        [](int a) {
                          return a == 0;
                        }) &&
            minimal_rows[i].b >= 0) {
          continue;
        }
        auto without = minimal_rows;
        without.erase(without.begin() + i);
        if (same(n, without, minimal_rows)) {
          return false;
        }
      }
      if (feasible(n, source_rows)) {
        for (const auto* system : {&cgs, &minimal_cgs}) {
          std::vector<std::vector<mpq_class>> normals;
          unsigned count = 0;
          for (const Congruence& cg : *system) {
            if (!cg.is_equality()) {
              return false;
            }
            std::vector<mpq_class> normal(n);
            for (unsigned i = 0; i < n; ++i) {
              normal[i] = integer(cg.coefficient(Variable(i)));
            }
            normals.push_back(normal);
            ++count;
          }
          if (count != n - dimension || rank(normals, n) != count) {
            return false;
          }
        }
      }
      const auto expected_cs = rows(cs), expected_minimal = rows(minimal);
      source = B(n, EMPTY);
      if (!same(n, rows(cs), expected_cs) ||
          !same(n, rows(minimal), expected_minimal)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001065 Checks closed convex geometry, fractional
 * integer witnesses, empty/zero dimensions and relationally constrained
 * coordinates. */
bool
ordinary_classification() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& source_rows : systems(n)) {
      const B source(constraints(n, source_rows));
      const bool nonempty = feasible(n, source_rows);
      if (source.is_empty() == nonempty ||
          source.is_universe() != same(n, source_rows, {}) ||
          !source.is_topologically_closed() ||
          source.is_discrete() !=
            (BD_Shape_Value_Oracle::affine_dimension(n, source_rows) == 0) ||
          source.is_bounded() != bounded(n, source_rows) ||
          source.contains_integer_point() !=
            feasible(n, integral_abstraction(source_rows, true))) {
        return false;
      }
      for (unsigned i = 0; i < n; ++i) {
        if (source.constrains(Variable(i)) !=
            BD_Shape_Value_Oracle::constrains(n, source_rows, i)) {
          return false;
        }
      }
      try {
        (void)source.constrains(Variable(n));
        return false;
      } catch (const std::invalid_argument&) {
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001066 Checks rational set implication/intersection,
 * equivalent descriptions, empty relations, dimension rejection and hash
 * compatibility. */
bool
set_relations_and_hashes() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& left : systems(n)) {
      for (const auto& right : systems(n)) {
        const B x(constraints(n, left)), y(constraints(n, right));
        auto conjunction = left;
        conjunction.insert(conjunction.end(), right.begin(), right.end());
        const bool inclusion = subset(n, right, left),
                   equal = same(n, left, right);
        if (x.contains(y) != inclusion ||
            x.strictly_contains(y) != (inclusion && !equal) ||
            x.is_disjoint_from(y) == feasible(n, conjunction) ||
            (x == y) != equal || (x != y) == equal ||
            (equal && x.hash_code() != y.hash_code())) {
          return false;
        }
      }
    }
  }
  const B zero(0), one(1);
  if (zero == one || !(zero != one)) {
    return false;
  }
  for (unsigned operation = 0; operation < 3; ++operation) {
    try {
      if (operation == 0) {
        (void)zero.contains(one);
      } else if (operation == 1) {
        (void)zero.strictly_contains(one);
      } else {
        (void)zero.is_disjoint_from(one);
      }
      return false;
    } catch (const std::invalid_argument&) {
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001070
    @verifies PPL-SPEC-001071 Checks independently projected affine extrema,
   boundedness, exact witnesses, constancy and false-output preservation. */
bool
affine_queries() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& source_rows : systems(n)) {
      for (const Linear& objective : objectives(n)) {
        const B source(constraints(n, source_rows));
        const Linear_Expression expression =
          BD_Shape_Value_Oracle::expression(objective);
        const Range expected = range(n, source_rows, objective);
        if (source.bounds_from_above(expression) !=
              (expected.empty || !expected.axis.upper_infinite) ||
            source.bounds_from_below(expression) !=
              (expected.empty || !expected.axis.lower_infinite)) {
          return false;
        }
        for (bool maximum : {false, true}) {
          for (bool witness : {false, true}) {
            Coefficient numerator(17), denominator(19);
            bool attained = false;
            Generator g = point(3 * Variable(0));
            const std::string saved = record(g);
            const bool finite =
              !expected.empty && !(maximum ? expected.axis.upper_infinite
                                           : expected.axis.lower_infinite);
            const bool result =
              maximum ? (witness ? source.maximize(expression, numerator,
                                                   denominator, attained, g)
                                 : source.maximize(expression, numerator,
                                                   denominator, attained))
                      : (witness ? source.minimize(expression, numerator,
                                                   denominator, attained, g)
                                 : source.minimize(expression, numerator,
                                                   denominator, attained));
            if (result != finite) {
              return false;
            }
            if (!result) {
              if (numerator != 17 || denominator != 19 || attained ||
                  record(g) != saved) {
                return false;
              }
              continue;
            }
            const mpq_class optimum =
              maximum ? expected.axis.upper : expected.axis.lower;
            if (!canonical_pair(numerator, denominator) ||
                rational(numerator, denominator) != optimum || !attained) {
              return false;
            }
            if (witness) {
              if (!g.is_point() || g.space_dimension() != n) {
                return false;
              }
              std::vector<mpq_class> point_value(n);
              for (unsigned i = 0; i < n; ++i) {
                point_value[i] =
                  rational(g.coefficient(Variable(i)), g.divisor());
              }
              if (!member(source_rows, point_value) ||
                  evaluate(objective, point_value) != optimum) {
                return false;
              }
            }
          }
        }
        Coefficient fn(17), fd(19), vn(23), vd(29);
        const bool constant = !expected.empty &&
                              !expected.axis.lower_infinite &&
                              !expected.axis.upper_infinite &&
                              expected.axis.lower == expected.axis.upper;
        if (source.frequency(expression, fn, fd, vn, vd) != constant) {
          return false;
        }
        if (constant) {
          if (fn != 0 || fd != 1 || !canonical_pair(vn, vd) ||
              rational(vn, vd) != expected.axis.lower) {
            return false;
          }
        } else if (fn != 17 || fd != 19 || vn != 23 || vd != 29) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001067 Checks every constraint-relation flag from
 * independently projected arbitrary affine ranges, including strict and
 * constant queries. */
bool
linear_constraint_relations() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& source_rows : systems(n)) {
      for (Linear descriptor : objectives(n)) {
        for (unsigned relation = 0; relation < 3; ++relation) {
          descriptor.relation = relation;
          const B source(constraints(n, source_rows));
          const Constraint c = constraint(descriptor);
          const std::string saved = record(c);
          if (source.relation_with(c) !=
                BD_Shape_Value_Oracle::constraint_relation(n, source_rows,
                                                           descriptor) ||
              record(c) != saved) {
            return false;
          }
        }
      }
    }
  }
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    const B source(1, kind);
    try {
      (void)source.relation_with(Variable(1) >= 0);
      return false;
    } catch (const std::invalid_argument&) {
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001068 Checks exact residue intersection/inclusion and
 * saturation from independently projected rational ranges. */
bool
linear_congruence_relations() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& source_rows : systems(n)) {
      for (const Linear& descriptor : objectives(n)) {
        for (unsigned modulus : {0U, 1U, 2U, 3U}) {
          const B source(constraints(n, source_rows));
          const Congruence cg = congruence(descriptor, modulus);
          const std::string saved = record(cg);
          if (source.relation_with(cg) !=
                BD_Shape_Value_Oracle::congruence_relation(
                  n, source_rows, descriptor, modulus) ||
              record(cg) != saved) {
            return false;
          }
        }
      }
    }
  }
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    const B source(1, kind);
    try {
      (void)source.relation_with(congruence({{0, 1}, 0, 0}, 2));
      return false;
    } catch (const std::invalid_argument&) {
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001069 Checks rational point/closure membership and
 * independent homogeneous ray/line inequalities, including zero trailing
 * coordinates. */
bool
geometric_generator_relations() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& source_rows : systems(n)) {
      const B source(constraints(n, source_rows));
      std::vector<std::vector<int>> vectors{std::vector<int>(n)};
      for (unsigned i = 0; i < n; ++i) {
        auto positive = std::vector<int>(n);
        positive[i] = 1;
        vectors.push_back(positive);
        positive[i] = -2;
        vectors.push_back(positive);
      }
      if (n == 2) {
        vectors.push_back({1, -1});
        vectors.push_back({1, 1});
      }
      for (const auto& coordinates : vectors) {
        for (unsigned kind = 0; kind < 4; ++kind) {
          for (unsigned divisor : {1U, 2U}) {
            if (kind >= 2 && std::all_of(coordinates.begin(),
                                         coordinates.end(), [](int x) {
                                           return x == 0;
                                         })) {
              continue;
            }
            const auto expression =
              BD_Shape_Value_Oracle::expression({coordinates, 0, 0});
            const Generator g = kind == 0 ? point(expression, divisor)
                                : kind == 1
                                  ? closure_point(expression, divisor)
                                : kind == 2 ? ray(expression)
                                            : line(expression);
            const auto expected =
              BD_Shape_Value_Oracle::subsumes(n, source_rows, coordinates,
                                              divisor, kind)
                ? Poly_Gen_Relation::subsumes()
                : Poly_Gen_Relation::nothing();
            const std::string saved = record(g);
            if (source.relation_with(g) != expected || record(g) != saved) {
              return false;
            }
          }
        }
      }
      const Generator origin = point();
      const auto expected =
        BD_Shape_Value_Oracle::subsumes(n, source_rows, {}, 1, 0)
          ? Poly_Gen_Relation::subsumes()
          : Poly_Gen_Relation::nothing();
      if (source.relation_with(origin) != expected) {
        return false;
      }
    }
  }
  for (const std::vector<int>& normal :
       std::vector<std::vector<int>>{{1, 0}, {-1, 0}, {1, -1}, {-1, 1}}) {
    const std::vector<Linear> halfspace{{normal, 2, 1}};
    const B source(constraints(2, halfspace));
    for (const std::vector<int>& direction : std::vector<std::vector<int>>{
           {1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {1, -1}}) {
      for (unsigned kind : {2U, 3U}) {
        const auto expression =
          BD_Shape_Value_Oracle::expression({direction, 0, 0});
        const Generator g = kind == 2 ? ray(expression) : line(expression);
        const auto expected =
          BD_Shape_Value_Oracle::subsumes(2, halfspace, direction, 1, kind)
            ? Poly_Gen_Relation::subsumes()
            : Poly_Gen_Relation::nothing();
        if (source.relation_with(g) != expected) {
          return false;
        }
      }
    }
  }
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    const B source(1, kind);
    try {
      (void)source.relation_with(point(Variable(1)));
      return false;
    } catch (const std::invalid_argument&) {
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001070
    @verifies PPL-SPEC-001071 Checks dimension rejection before changing
   extrema, witness or frequency outputs, for empty and nonempty sources. */
bool
affine_query_dimension_errors() {
  for (unsigned n : {0U, 1U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const B source(n, kind);
      const Linear_Expression expression = Variable(n);
      for (unsigned operation = 0; operation < 7; ++operation) {
        Coefficient a(17), b(19), c(23), d(29);
        bool included = false;
        Generator g = point(Variable(0));
        const std::string saved = record(g);
        bool rejected = false;
        try {
          if (operation == 0) {
            (void)source.bounds_from_above(expression);
          } else if (operation == 1) {
            (void)source.bounds_from_below(expression);
          } else if (operation == 2) {
            (void)source.maximize(expression, a, b, included);
          } else if (operation == 3) {
            (void)source.minimize(expression, a, b, included);
          } else if (operation == 4) {
            (void)source.maximize(expression, a, b, included, g);
          } else if (operation == 5) {
            (void)source.minimize(expression, a, b, included, g);
          } else {
            (void)source.frequency(expression, a, b, c, d);
          }
        } catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (!rejected || a != 17 || b != 19 || c != 23 || d != 29 ||
            included || record(g) != saved) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001058
  @verifies PPL-SPEC-001059
  @verifies PPL-SPEC-001061
  @verifies PPL-SPEC-001065
*/
template <typename T>
bool
integral_bound_profile() {
  const auto source_rows =
    std::vector<Linear>{{{3, -3}, -1, 0}, {{0, 1}, 2, 1}, {{0, -1}, 3, 1}};
  const BD_Shape<T> source(constraints(2, source_rows));
  const auto expected = integral_abstraction(source_rows);
  const B restored(source);
  const BD_Shape<T> copied(source);
  if (!matches(source, 2, expected) || !matches(restored, 2, expected) ||
      !matches(copied, 2, expected) || !source.contains_integer_point()) {
    return false;
  }
  const auto fractional = std::vector<Linear>{{{1}, 1, 1}, {{-1}, 1, 1}};
  const BD_Shape<T> interval(constraints(1, fractional));
  return interval.relation_with(point(Variable(0), 2)) ==
         Poly_Gen_Relation::subsumes();
}

/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001058
  @verifies PPL-SPEC-001059
  @verifies PPL-SPEC-001061
  @verifies PPL-SPEC-001065
*/
template <typename T>
bool
optional_integral_bound_profile() {
  if constexpr (Is_Native<T>::value) {
    return integral_bound_profile<T>();
  } else {
    return true;
  }
}

/*! @verifies PPL-SPEC-001056
    @verifies PPL-SPEC-001058
    @verifies PPL-SPEC-001059
    @verifies PPL-SPEC-001061
    @verifies PPL-SPEC-001065 Checks admitted bounded integer coefficient
   profiles while retaining real coordinate witnesses. */
bool
bounded_integer_profiles() {
  bool result = integral_bound_profile<std::int32_t>() &&
                integral_bound_profile<std::int64_t>();
#if defined(__SIZEOF_INT128__)
  result = optional_integral_bound_profile<__int128_t>() && result;
#endif
  return result;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001066
*/
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /*!
    @verifies PPL-SPEC-001066
  */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*! \brief
    Restore the PPL rounding direction saved on entry to this fixture.

    @verifies PPL-SPEC-001066
  */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001058
  @verifies PPL-SPEC-001059
  @verifies PPL-SPEC-001061
  @verifies PPL-SPEC-001063
  @verifies PPL-SPEC-001064
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001069
  @verifies PPL-SPEC-001070
  @verifies PPL-SPEC-001071
*/
template <typename F>
bool
floating_bound_profile() {
  Rounding_Scope rounding;
  const auto source_rows =
    std::vector<Linear>{{{2, -2}, -1, 0}, {{0, 1}, 1, 1}, {{0, -1}, 1, 1}};
  const BD_Shape<F> source(constraints(2, source_rows)), copy(source);
  const B restored(source);
  if (!matches(source, 2, source_rows) || !matches(copy, 2, source_rows) ||
      !matches(restored, 2, source_rows) || source.affine_dimension() != 1 ||
      source.contains_integer_point() || !source.is_bounded() ||
      source.is_discrete()) {
    return false;
  }
  const Linear_Expression difference = Variable(0) - Variable(1);
  Coefficient n(17), d(19);
  bool attained = false;
  Generator g = point();
  if (!source.maximize(difference, n, d, attained) ||
      rational(n, d) != q(1, 2) || !attained) {
    return false;
  }
  if (!source.minimize(difference, n, d, attained, g) ||
      rational(n, d) != q(1, 2) || !attained || !g.is_point()) {
    return false;
  }
  Coefficient fn(17), fd(19), vn(23), vd(29);
  if (!source.frequency(difference, fn, fd, vn, vd) || fn != 0 || fd != 1 ||
      rational(vn, vd) != q(1, 2)) {
    return false;
  }
  if (source.relation_with(2 * difference == 1) !=
        (Poly_Con_Relation::is_included() &&
         Poly_Con_Relation::saturates()) ||
      source.relation_with((2 * difference %= 1) / 2) !=
        (Poly_Con_Relation::is_included() &&
         Poly_Con_Relation::saturates()) ||
      source.relation_with(point(Variable(0), 2)) !=
        Poly_Gen_Relation::subsumes()) {
    return false;
  }
#ifdef PPL_GMP_INTEGERS
  const BD_Shape<F> inexact(constraints(1, {{{3}, -1, 1}, {{-3}, 2, 1}}));
  if (!inexact.minimize(Variable(0), n, d, attained) || !attained) {
    return false;
  }
  const mpq_class lower = rational(n, d);
  if (!inexact.maximize(Variable(0), n, d, attained) || !attained) {
    return false;
  }
  const mpq_class upper = rational(n, d);
  if (lower > q(1, 3) || upper < q(2, 3)) {
    return false;
  }
  F lower_native, upper_native;
  assign_r(lower_native, lower, ROUND_NOT_NEEDED);
  assign_r(upper_native, upper, ROUND_NOT_NEEDED);
  mpq_class adjacent_lower, adjacent_upper;
  assign_r(adjacent_lower,
           std::nextafter(lower_native, std::numeric_limits<F>::infinity()),
           ROUND_NOT_NEEDED);
  assign_r(adjacent_upper,
           std::nextafter(upper_native, -std::numeric_limits<F>::infinity()),
           ROUND_NOT_NEEDED);
  if (adjacent_lower <= q(1, 3) || adjacent_upper >= q(2, 3)) {
    return false;
  }
#endif
  return fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001056
    @verifies PPL-SPEC-001058
    @verifies PPL-SPEC-001059
    @verifies PPL-SPEC-001061
    @verifies PPL-SPEC-001063
    @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001065
    @verifies PPL-SPEC-001067
    @verifies PPL-SPEC-001068
    @verifies PPL-SPEC-001069
    @verifies PPL-SPEC-001070
    @verifies PPL-SPEC-001071 Checks supported native profiles with exact
   dyadic geometry, outward fractional bounds and preserved required FPU mode.
 */
bool
native_floating_profiles() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT
  result = floating_bound_profile<float>() && result;
#endif
#if PPL_SUPPORTED_DOUBLE
  result = floating_bound_profile<double>() && result;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = floating_bound_profile<long double>() && result;
#endif
  return result;
}

/*!
  @verifies PPL-SPEC-001057
  @verifies PPL-SPEC-001058
  @verifies PPL-SPEC-001059
  @verifies PPL-SPEC-001061
  @verifies PPL-SPEC-001062
*/
template <typename Construct>
bool
construction_cleanup(Construct construct) {
  {
    B warm = construct();
    if (!warm.OK()) {
      return false;
    }
  }
  for (long position = 0; position < 512; ++position) {
    bool completed = false;
    {
      Box_Allocation::Observe observation;
      Box_Allocation::fail_after = position;
      try {
        {
          B value = construct();
          Box_Allocation::fail_after = -1;
          completed = value.OK();
        }
      } catch (const std::bad_alloc&) {
      }
      Box_Allocation::fail_after = -1;
      if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
        return false;
      }
    }
    if (completed) {
      return true;
    }
  }
  return false;
}

/*! @verifies PPL-SPEC-001057
    @verifies PPL-SPEC-001058
    @verifies PPL-SPEC-001059
    @verifies PPL-SPEC-001061
    @verifies PPL-SPEC-001062 Checks constructor and copy/assignment ownership
   at observed C++ allocation failures, safe target destruction, unchanged
   sources and subsequent success. */
bool
allocation_cleanup_and_retry() {
  const auto source_rows = std::vector<Linear>{
    {{1, -1, 0}, 1, 0}, {{0, 1, -1}, -2, 0}, {{0, 1, 0}, 0, 0}};
  const Constraint_System cs = constraints(3, source_rows);
  const B exact(cs);
  const BD_Shape<mpz_class> integral(cs);
  Congruence_System cgs;
  cgs.set_space_dimension(3);
  for (const auto& row : source_rows) {
    cgs.insert(congruence(row, 0));
  }
  if (!construction_cleanup([&] {
        return B(3);
      }) ||
      !construction_cleanup([&] {
        return B(3, EMPTY);
      }) ||
      !construction_cleanup([&] {
        return B(cs);
      }) ||
      !construction_cleanup([&] {
        return B(cgs);
      }) ||
      !construction_cleanup([&] {
        return B(integral);
      })) {
    return false;
  }
  for (bool reduced : {false, true}) {
    B source(exact);
    if (reduced) {
      (void)source.minimized_constraints();
    }
    if (!construction_cleanup([&] {
          return B(source);
        })) {
      return false;
    }
    bool assignment_completed = false;
    for (long position = 0; position < 512; ++position) {
      bool completed = false;
      {
        B target(1);
        {
          Box_Allocation::Observe observation;
          Box_Allocation::fail_after = position;
          try {
            target = source;
            Box_Allocation::fail_after = -1;
            completed = target.OK();
          } catch (const std::bad_alloc&) {
          }
          Box_Allocation::fail_after = -1;
        }
      }
      if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0 ||
          !matches(source, 3, source_rows)) {
        return false;
      }
      if (completed) {
        assignment_completed = true;
        break;
      }
    }
    if (!assignment_completed) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001063
  @verifies PPL-SPEC-001064
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001069
  @verifies PPL-SPEC-001070
*/
template <typename T>
bool
rounded_profile_exports_and_relations_for_type() {
  const int k = std::numeric_limits<T>::is_integer ? 1 : 2;
  const std::vector<Linear> source_rows{
    {{k, -k}, -1, 0}, {{0, 1}, 1, 1}, {{0, -1}, 1, 1}};
  for (unsigned n : {0U, 2U}) {
    for (bool empty : {false, true}) {
      const BD_Shape<T> special(n, empty ? EMPTY : UNIVERSE);
      const std::vector<Linear> expected =
        empty ? std::vector<Linear>{{std::vector<int>(n), -1, 1}}
              : std::vector<Linear>{};
      const Constraint_System cs = special.constraints(),
                              minimal = special.minimized_constraints();
      const Congruence_System cg = special.congruences(),
                              mcg = special.minimized_congruences();
      if (cs.space_dimension() != n || minimal.space_dimension() != n ||
          cg.space_dimension() != n || mcg.space_dimension() != n ||
          !same(n, rows(cs), expected) || !same(n, rows(minimal), expected) ||
          !same(n, rows(B(cg).constraints()), expected) ||
          !same(n, rows(B(mcg).constraints()), expected)) {
        return false;
      }
    }
  }
  const BD_Shape<T> source(constraints(2, source_rows));
  const Constraint_System cs = source.constraints(),
                          minimal = source.minimized_constraints();
  if (!same(2, rows(cs), source_rows) ||
      !same(2, rows(minimal), source_rows)) {
    return false;
  }
  const auto minimal_rows = rows(minimal);
  for (unsigned i = 0; i < minimal_rows.size(); ++i) {
    auto without = minimal_rows;
    without.erase(without.begin() + i);
    if (same(2, without, minimal_rows)) {
      return false;
    }
  }
  for (const Congruence_System& cg :
       {source.congruences(), source.minimized_congruences()}) {
    const B affine(cg);
    if (cg.space_dimension() != 2 || affine.affine_dimension() != 1 ||
        !subset(2, source_rows, rows(affine.constraints()))) {
      return false;
    }
    std::vector<std::vector<mpq_class>> normals;
    for (const auto& c : cg) {
      if (!c.is_equality()) {
        return false;
      }
      normals.push_back({mpq_class(integer(c.coefficient(Variable(0)))),
                         mpq_class(integer(c.coefficient(Variable(1))))});
    }
    if (normals.size() != 1 || rank(normals, 2) != 1) {
      return false;
    }
  }
  for (const auto& expected_rows : std::vector<std::vector<Linear>>{
         source_rows, {{{1, 0}, 0, 1}}, {{{-1, 0}, 0, 1}}}) {
    const BD_Shape<T> actual(constraints(2, expected_rows));
    for (const Linear& descriptor : std::vector<Linear>{{{1, 0}, 0, 0},
                                                        {{1, 0}, -1, 0},
                                                        {{-1, 0}, 0, 0},
                                                        {{-1, 0}, -1, 0},
                                                        {{1, -1}, -1, 0},
                                                        {{-1, 1}, -1, 0},
                                                        {{1, 1}, -1, 0},
                                                        {{0, 0}, 1, 0},
                                                        {{0, 0}, 0, 0}}) {
      for (unsigned modulus : {1U, 2U, 3U}) {
        const auto cg = congruence(descriptor, modulus);
        if (actual.relation_with(cg) !=
            BD_Shape_Value_Oracle::congruence_relation(2, expected_rows,
                                                       descriptor, modulus)) {
          return false;
        }
      }
    }
    if (!matches(actual, 2, expected_rows)) {
      return false;
    }
  }

  const std::vector<std::vector<Linear>> relation_models{
    {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}},
    {{{-1, 0}, 0, 1}, {{0, -1}, 0, 1}},
    {{{1, 0}, 0, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 0, 1}, {{0, -1}, 2, 1}},
    {{{1, 0}, 0, 0}, {{0, 1}, 0, 0}},
    {{{-1, 1}, 1, 1}},
    {{{1, -1}, 1, 1}}};
  for (const auto& actual_rows : relation_models) {
    const BD_Shape<T> actual(constraints(2, actual_rows));
    const Constraint_System observed = actual.constraints(),
                            minimized = actual.minimized_constraints();
    if (!same(2, rows(observed), actual_rows) ||
        !same(2, rows(minimized), actual_rows)) {
      return false;
    }
    for (const auto& cg :
         {actual.congruences(), actual.minimized_congruences()}) {
      const B affine(cg);
      if (affine.space_dimension() != 2 ||
          affine.affine_dimension() !=
            BD_Shape_Value_Oracle::affine_dimension(2, actual_rows) ||
          !subset(2, actual_rows, rows(affine.constraints()))) {
        return false;
      }
    }
    for (const auto& a : std::vector<std::vector<int>>{{0, 0},
                                                       {1, 0},
                                                       {-1, 0},
                                                       {1, 1},
                                                       {1, -1},
                                                       {-1, -1},
                                                       {2, 1},
                                                       {2, -2}}) {
      for (int b : {-3, -1, 0, 1, 2, 3}) {
        Linear descriptor{a, b, 1};
        for (unsigned relation = 0; relation < 3; ++relation) {
          descriptor.relation = relation;
          if (actual.relation_with(constraint(descriptor)) !=
              BD_Shape_Value_Oracle::constraint_relation(2, actual_rows,
                                                         descriptor)) {
            return false;
          }
        }
        const Range expected = range(2, actual_rows, descriptor);
        const auto expression = BD_Shape_Value_Oracle::expression(descriptor);
        if (actual.bounds_from_above(expression) !=
              (expected.empty || !expected.axis.upper_infinite) ||
            actual.bounds_from_below(expression) !=
              (expected.empty || !expected.axis.lower_infinite)) {
          return false;
        }
        for (bool up : {false, true}) {
          Coefficient n(17), d(19);
          bool included = false;
          bool finite = up ? actual.maximize(expression, n, d, included)
                           : actual.minimize(expression, n, d, included);
          bool expected_finite =
            !expected.empty && !(up ? expected.axis.upper_infinite
                                    : expected.axis.lower_infinite);
          if (finite != expected_finite) {
            return false;
          }
          if (finite && (!included || !canonical_pair(n, d) ||
                         rational(n, d) != (up ? expected.axis.upper
                                               : expected.axis.lower))) {
            return false;
          }
        }
      }
    }
    if (!matches(actual, 2, actual_rows)) {
      return false;
    }
  }

  for (bool empty : {false, true}) {
    const BD_Shape<T> zero(0, empty ? EMPTY : UNIVERSE);
    const std::vector<Linear> expected =
      empty ? std::vector<Linear>{{{}, -1, 1}} : std::vector<Linear>{};
    for (int b : {-1, 0, 1}) {
      for (unsigned relation = 0; relation < 3; ++relation) {
        Linear query{{}, b, relation};
        if (zero.relation_with(constraint(query)) !=
            BD_Shape_Value_Oracle::constraint_relation(0, expected, query)) {
          return false;
        }
      }
    }
  }
  return matches(source, 2, source_rows);
}
#if defined(PPL_GMP_INTEGERS) &&                                             \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
/*!
  @verifies PPL-SPEC-001063
  @verifies PPL-SPEC-001064
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001069
  @verifies PPL-SPEC-001070
*/
template <typename F>
bool
nonattained_cached_bound_and_exact_affine_exports_for_type() {
  Rounding_Scope rounding;
  const Variable a(0), b(1), c(2);
  Coefficient h = 1;
  h <<= std::numeric_limits<F>::digits + 2;
  Constraint_System cs;
  cs.insert(a <= h);
  cs.insert(b - a <= 1);
  cs.insert(c - b <= -h);
  cs.insert(c >= 1);
  const BD_Shape<F> actual(cs);
  if (actual.relation_with((c %= 0) / 2) !=
        Poly_Con_Relation::is_disjoint() ||
      actual.relation_with((c %= 1) / 2) !=
        (Poly_Con_Relation::is_included() &&
         Poly_Con_Relation::saturates())) {
    return false;
  }
  Constraint_System zero;
  zero.insert(a == 0);
  zero.insert(b == 0);
  const BD_Shape<F> origin(zero);
  if (origin.relation_with((a %= 0) / 2) !=
      (Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates())) {
    return false;
  }
  const Congruence_System exported = actual.minimized_congruences();
  if (exported.space_dimension() != 3) {
    return false;
  }
  std::vector<mpq_class> literal(3);
  literal[0] = integer(h);
  literal[1] = literal[0] + 1;
  literal[2] = 1;
  std::vector<std::vector<mpq_class>> normals;
  for (const Congruence& cg : exported) {
    if (!cg.is_equality()) {
      return false;
    }
    std::vector<mpq_class> normal(3);
    mpq_class value = integer(cg.inhomogeneous_term());
    for (unsigned i = 0; i < 3; ++i) {
      normal[i] = integer(cg.coefficient(Variable(i)));
      value += normal[i] * literal[i];
    }
    if (value != 0) {
      return false;
    }
    normals.push_back(normal);
  }
  return normals.size() == 3 && rank(normals, 3) == 3 &&
         actual.affine_dimension() == 0 && actual.OK();
}
#endif
/*!
  @verifies PPL-SPEC-001063
  @verifies PPL-SPEC-001064
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001069
  @verifies PPL-SPEC-001070
*/
bool
congruence_endpoint_and_cached_bound_relations() {
  const Variable a(0);
  const B half_interval(constraints(1, {{{2}, -1, 1}, {{-1}, 1, 1}}));
  if (half_interval.relation_with((a %= 0) / 1) !=
      Poly_Con_Relation::strictly_intersects()) {
    return false;
  }
  const B ambient(3);
  if (ambient.relation_with(point()) != Poly_Gen_Relation::subsumes()) {
    return false;
  }
  bool okay = true;
#if defined(PPL_GMP_INTEGERS) && PPL_SUPPORTED_FLOAT
  okay =
    nonattained_cached_bound_and_exact_affine_exports_for_type<float>() &&
    okay;
#endif
#if defined(PPL_GMP_INTEGERS) && PPL_SUPPORTED_DOUBLE
  okay =
    nonattained_cached_bound_and_exact_affine_exports_for_type<double>() &&
    okay;
#endif
#if defined(PPL_GMP_INTEGERS) && PPL_SUPPORTED_LONG_DOUBLE
  okay = nonattained_cached_bound_and_exact_affine_exports_for_type<
           long double>() &&
         okay;
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001063
    @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001067
    @verifies PPL-SPEC-001068
    @verifies PPL-SPEC-001069
    @verifies PPL-SPEC-001070 Checks exact dyadic/integral exports,
   independent affine bases and irredundancy, asymmetric relation flags and
   affine extrema in supported rounded profiles. */
bool
rounded_profile_exports_and_relations() {
  bool okay = rounded_profile_exports_and_relations_for_type<std::int64_t>();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope scope;
#if PPL_SUPPORTED_FLOAT
  okay = rounded_profile_exports_and_relations_for_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = rounded_profile_exports_and_relations_for_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay =
    rounded_profile_exports_and_relations_for_type<long double>() && okay;
#endif
#endif
  return congruence_endpoint_and_cached_bound_relations() && okay;
}

/*!
  @verifies PPL-SPEC-001066
*/
template <typename T>
bool
combined_graph_case(unsigned n, const std::vector<Linear>& left,
                    const std::vector<Linear>& right) {
  const BD_Shape<T> x(constraints(n, left)), y(constraints(n, right));
  auto conjunction = left;
  conjunction.insert(conjunction.end(), right.begin(), right.end());
  const bool expected = !feasible(n, conjunction);
  return x.is_disjoint_from(y) == expected &&
         y.is_disjoint_from(x) == expected && !x.is_disjoint_from(x) &&
         matches(x, n, left) && matches(y, n, right);
}

/*!
  @verifies PPL-SPEC-001066
*/
template <typename T>
bool
combined_graph_profile() {
  if (!combined_graph_case<T>(3, {{{-1, 0, 0}, 0, 1}, {{0, 1, -1}, 0, 1}},
                              {{{0, 0, 1}, 0, 1}, {{1, -1, 0}, -1, 1}}) ||
      !combined_graph_case<T>(3, {{{-1, 0, 0}, 0, 1}, {{0, 1, -1}, 0, 1}},
                              {{{0, 0, 1}, 0, 1}, {{1, -1, 0}, 0, 1}}) ||
      !combined_graph_case<T>(3, {{{-1, 0, 0}, 0, 1}, {{1, -1, 0}, -1, 1}},
                              {{{0, 1, -1}, -1, 1}}) ||
      !combined_graph_case<T>(
        4, {{{1, -1, 0, 0}, 0, 1}, {{0, 0, 1, -1}, 0, 1}},
        {{{0, 1, -1, 0}, 0, 1}, {{-1, 0, 0, 1}, -1, 1}}) ||
      !combined_graph_case<T>(1, {{{-1}, 0, 1}}, {{{1}, -1, 1}}) ||
      !combined_graph_case<T>(1, {{{1}, -1, 1}}, {{{-1}, 2, 1}}) ||
      !combined_graph_case<T>(2, {{{-1, 0}, 2, 1}}, {{{0, 1}, 1, 1}})) {
    return false;
  }
  for (unsigned n : {0U, 1U, 3U}) {
    for (Degenerate_Element left : {EMPTY, UNIVERSE}) {
      for (Degenerate_Element right : {EMPTY, UNIVERSE}) {
        const BD_Shape<T> x(n, left), y(n, right);
        const bool expected = left == EMPTY || right == EMPTY;
        if (x.is_disjoint_from(y) != expected ||
            y.is_disjoint_from(x) != expected || !x.OK() || !y.OK() ||
            x.space_dimension() != n || y.space_dimension() != n ||
            x.is_empty() != (left == EMPTY) ||
            y.is_empty() != (right == EMPTY)) {
          return false;
        }
      }
    }
  }
  for (Degenerate_Element left : {EMPTY, UNIVERSE}) {
    for (Degenerate_Element right : {EMPTY, UNIVERSE}) {
      const BD_Shape<T> x(0, left), y(2, right);
      for (bool reverse : {false, true}) {
        bool rejected = false;
        try {
          (void)(reverse ? y.is_disjoint_from(x) : x.is_disjoint_from(y));
        } catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (!rejected || !x.OK() || !y.OK() || x.space_dimension() != 0 ||
            y.space_dimension() != 2 || x.is_empty() != (left == EMPTY) ||
            y.is_empty() != (right == EMPTY)) {
          return false;
        }
      }
    }
  }

  return true;
}

/*! @verifies PPL-SPEC-001066 Checks alternating combined cycles,
   independently feasible intersections, dimension rejection and empty/zero
   boundaries. */
bool
combined_graph_disjointness() {
  return combined_graph_profile<mpq_class>() &&
         combined_graph_profile<mpz_class>() &&
         combined_graph_profile<std::int8_t>();
}
#if defined(PPL_GMP_INTEGERS) &&                                             \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
/*!
  @verifies PPL-SPEC-001066
*/
template <typename F>
bool
cancellation_disjointness_profile() {
  const Variable a(0), b(1), c(2);
  Coefficient h(1);
  h <<= std::numeric_limits<F>::digits + 2;
  for (int sign : {-1, 1}) {
    Constraint_System left;
    left.set_space_dimension(3);
    left.insert(sign * a <= h);
    left.insert(sign * (b - a) <= 1);
    left.insert(sign * (c - b) <= -h);
    for (int bound : {1, 2}) {
      Constraint_System right;
      right.set_space_dimension(3);
      right.insert(sign * c >= bound);
      const BD_Shape<F> x(left), y(right);
      const bool expected = bound == 2;
      if (x.is_disjoint_from(y) != expected ||
          y.is_disjoint_from(x) != expected || !x.OK() || !y.OK() ||
          x.space_dimension() != 3 || y.space_dimension() != 3 ||
          C_Polyhedron(x.constraints()) != C_Polyhedron(left) ||
          C_Polyhedron(y.constraints()) != C_Polyhedron(right)) {
        return false;
      }
    }
  }
  return true;
}
#endif
/*! @verifies PPL-SPEC-001066 Checks exact finite graph intersections despite
    rounded cancellation, with source geometry and caller rounding preserved.
 */
bool
native_combined_graph_disjointness() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope rounding;
#if PPL_SUPPORTED_FLOAT
  okay = combined_graph_profile<float>() && okay;
#ifdef PPL_GMP_INTEGERS
  okay = cancellation_disjointness_profile<float>() && okay;
#endif
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = combined_graph_profile<double>() && okay;
#ifdef PPL_GMP_INTEGERS
  okay = cancellation_disjointness_profile<double>() && okay;
#endif
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = combined_graph_profile<long double>() && okay;
#ifdef PPL_GMP_INTEGERS
  okay = cancellation_disjointness_profile<long double>() && okay;
#endif
#endif
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001066 Checks local feasibility-workspace allocation
    failures, source-value preservation and subsequent successful queries. */
bool
disjointness_workspace_failures() {
  const std::vector<Linear> left{{{-1, 0, 0}, 0, 1}, {{0, 1, -1}, 0, 1}};
  for (int gap : {0, 1}) {
    const std::vector<Linear> right{{{0, 0, 1}, 0, 1}, {{1, -1, 0}, -gap, 1}};
    const B x(constraints(3, left)), y(constraints(3, right));
    if (x.is_empty() || y.is_empty() || x.is_disjoint_from(y) != (gap == 1)) {
      return false;
    }
    for (bool reverse : {false, true}) {
      bool terminal = false, observed_injection = false;
      for (long position = 0; position < 64; ++position) {
        bool completed = false, actual = false, injected = false;
        {
          Box_Allocation::Observe observation;
          Box_Allocation::fail_after = position;
          try {
            actual = reverse ? y.is_disjoint_from(x) : x.is_disjoint_from(y);
            completed = true;
          } catch (const std::bad_alloc&) {
          }
          injected = Box_Allocation::fail_after < 0;
          Box_Allocation::fail_after = -1;
          observed_injection = observed_injection || injected;
          if (Box_Allocation::exhausted ||
              Box_Allocation::live_bytes() != 0) {
            return false;
          }
        }
        if (!matches(x, 3, left) || !matches(y, 3, right) ||
            (completed && actual != (gap == 1)) ||
            (!completed && !injected)) {
          return false;
        }
        if (completed && !injected) {
          terminal = true;
          break;
        }
      }
      if (!terminal || !observed_injection ||
          (reverse ? y.is_disjoint_from(x) : x.is_disjoint_from(y)) !=
            (gap == 1)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001069
*/
template <typename T>
bool
free_generator_pairs_for_type() {
  for (dimension_type n : {2U, 4U})
    for (unsigned pattern = 0; pattern != 6; ++pattern)
      for (Representation rep : {DENSE, SPARSE})
        for (unsigned kind = 0; kind != 4; ++kind)
          for (int sign : {-1, 1}) {
            BD_Shape<T> value(n);
            if (pattern == 1 || pattern >= 3) value.add_constraint(Variable(0) <= 2);
            if (pattern == 2 || pattern >= 3) value.add_constraint(Variable(0) >= -2);
            if (pattern == 4) value.add_constraint(Variable(n - 1) == 0);
            if (pattern == 5) value.add_constraint(Variable(n - 1) - Variable(0) <= 1);
            Linear_Expression e(rep);
            e.set_space_dimension(n);
            e.set_coefficient(Variable(n - 1), sign);
            const Generator g = kind == 0 ? point(e, 2)
                                : kind == 1 ? closure_point(e, 2)
                                : kind == 2 ? ray(e) : line(e);
            bool expected = true;
            if (pattern == 4) expected = false;
            if (pattern == 5 && kind >= 2) expected = kind == 2 && sign < 0;
            const auto actual = value.relation_with(g);
            if (!value.OK() || actual != (expected ? Poly_Gen_Relation::subsumes()
                                                  : Poly_Gen_Relation::nothing()))
              return false;
          }
  return true;
}

/*! @verifies PPL-SPEC-001069 Checks unbounded coordinate pairs, one-sided and
    finite bounds, equalities, and every generator kind without geometric conversion. */
bool
free_generator_pairs_preserve_subsumption() {
  bool okay = free_generator_pairs_for_type<mpq_class>()
           && free_generator_pairs_for_type<std::int64_t>();
#if PPL_SUPPORTED_DOUBLE
  okay = free_generator_pairs_for_type<double>() && okay;
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001069 Checks zero padding of lower-dimensional
    generators across free axes and all generator kinds. */
bool
short_generator_coordinates_are_zero_padded() {
  const Variable x(0), y(1);
  B free(3);
  B bounded(3);
  bounded.add_constraint(y == 0);
  for (unsigned kind = 0; kind != 4; ++kind) {
    const Generator g = kind == 0 ? point(x)
                        : kind == 1 ? closure_point(x)
                        : kind == 2 ? ray(x) : line(x);
    if (free.relation_with(g) != Poly_Gen_Relation::subsumes()
        || bounded.relation_with(g) != Poly_Gen_Relation::subsumes()) return false;
  }
  return free.relation_with(point()) == Poly_Gen_Relation::subsumes();
}


} // namespace

BEGIN_MAIN
DO_TEST(oracle_controls);
DO_TEST(dimensioned_values);
DO_TEST(ownership_and_exchange);
DO_TEST(constraints_and_profile_conversion);
DO_TEST(descriptor_admission_and_congruences);
DO_TEST(dimensions_and_exports);
DO_TEST(ordinary_classification);
DO_TEST(set_relations_and_hashes);
DO_TEST(affine_queries);
DO_TEST(linear_constraint_relations);
DO_TEST(linear_congruence_relations);
DO_TEST(geometric_generator_relations);
DO_TEST(affine_query_dimension_errors);
DO_TEST(bounded_integer_profiles);
DO_TEST(native_floating_profiles);
DO_TEST(allocation_cleanup_and_retry);
DO_TEST(rounded_profile_exports_and_relations);
DO_TEST(combined_graph_disjointness);
DO_TEST(native_combined_graph_disjointness);
DO_TEST(disjointness_workspace_failures);
DO_TEST(free_generator_pairs_preserve_subsumption);
DO_TEST(short_generator_coordinates_are_zero_padded);
END_MAIN
