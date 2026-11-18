/* Octagonal foundations with independent rational models.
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
#include "octagonalshapevalueoracle.hh"
#include "boxallocationfixture.hh"
#include <cstdint>

namespace {

namespace O = Octagonal_Shape_Value_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001157
  @verifies PPL-SPEC-001158
  @verifies PPL-SPEC-001159
  @verifies PPL-SPEC-001160
*/
using B = Octagonal_Shape<mpq_class>;
using C::record;
using O::Halfspaces;
using O::Linear;
/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001148
  @verifies PPL-SPEC-001149
  @verifies PPL-SPEC-001150
  @verifies PPL-SPEC-001151
*/
const Complexity_Class complexities[] = {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY,
                                         POLYNOMIAL_COMPLEXITY};

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001157
  @verifies PPL-SPEC-001158
  @verifies PPL-SPEC-001159
*/
Halfspaces
original(unsigned n, const std::vector<Linear>& rows) {
  return V::halfspaces(n, rows);
}

/*! @verifies PPL-SPEC-001154 Decodes arbitrary equality bases without
    assuming that an exported row is itself an octagonal constraint. */
bool
equality_rows(const Congruence_System& system, unsigned dimension,
              Halfspaces& rows) {
  if (system.space_dimension() != dimension) {
    return false;
  }
  for (const auto& cg : system) {
    if (!cg.is_equality() || cg.space_dimension() > dimension) {
      return false;
    }
    C::Halfspace row{std::vector<mpq_class>(dimension),
                     -C::integer(cg.inhomogeneous_term()), false};
    for (unsigned i = 0; i < cg.space_dimension(); ++i) {
      row.a[i] = C::integer(cg.coefficient(Variable(i)));
    }
    rows.push_back(row);
    for (auto& coefficient : row.a) {
      coefficient = -coefficient;
    }
    row.b = -row.b;
    rows.push_back(row);
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001148
  @verifies PPL-SPEC-001149
  @verifies PPL-SPEC-001150
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001157
  @verifies PPL-SPEC-001158
  @verifies PPL-SPEC-001159
  @verifies PPL-SPEC-001160
  @verifies PPL-SPEC-001161
*/
bool
preserved(const B& source, unsigned n, const Halfspaces& before) {
  return O::matches(source, n, before);
}

/*! @verifies PPL-SPEC-001146 Checks literal signed-form supports and real
 * half-integral coordinates with an independent elimination model. */
bool
oracle_controls() {
  const auto rows = original(2, {{{1, 1}, -1, 0}, {{1, -1}, 0, 0}});
  const auto x = O::range(2, rows, {{1, 0}, 0, 1}),
             sum = O::range(2, rows, {{1, 1}, 0, 1});
  return O::decimal("0.25") == O::q(1, 4) &&
         O::decimal("0.08") == O::q(2, 25) &&
         O::decimal("-0.125") == O::q(-1, 8) &&
         O::decimal("1.25e-2") == O::q(1, 80) && O::normals(2).size() == 8 &&
         O::normals(3).size() == 18 && x.axis.lower == O::q(1, 2) &&
         x.axis.upper == O::q(1, 2) && sum.axis.lower == 1 &&
         sum.axis.upper == 1 && O::affine_dimension(2, rows) == 0 &&
         O::member(rows, {O::q(1, 2), O::q(1, 2)}) &&
         !O::bounded_integer_point(2, rows);
}

/*! @verifies PPL-SPEC-001146
    @verifies PPL-SPEC-001147 Checks ordinary empty/universe construction and
   explicit ambient dimensions. */
bool
dimensioned_values() {
  static_assert(std::is_same_v<B::coefficient_type_base, mpq_class>);
  const B zero;
  if (B::max_space_dimension() < 3 || zero.space_dimension() != 0 ||
      !zero.is_universe()) {
    return false;
  }
  for (unsigned n : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const B actual(n, kind);
      const auto rows = kind == EMPTY
                          ? Halfspaces{{std::vector<mpq_class>(n), -1, false}}
                          : Halfspaces{};
      if (!O::matches(actual, n, rows) ||
          actual.is_empty() != (kind == EMPTY) ||
          actual.is_universe() != (kind == UNIVERSE)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001146 Checks every rational signed primitive support
 * against independent Fourier--Motzkin suprema after closure. */
bool
exact_signed_support_closure() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& rows : O::systems(n)) {
      const auto expected = original(n, rows);
      const B source(O::constraints(n, rows));
      const bool is_empty = O::empty(n, expected);
      if (source.is_empty() != is_empty) {
        return false;
      }
      const auto actual = O::observe(source);
      if (!O::same(n, actual.rows, expected)) {
        return false;
      }
      if (is_empty) {
        continue;
      }
      for (const auto& a : O::normals(n)) {
        const std::vector<mpq_class> objective(a.begin(), a.end());
        const auto support = C::project(n, expected, objective);
        std::optional<mpq_class> stored;
        for (auto row : actual.rows) {
          mpq_class scale = 0;
          unsigned count = 0;
          for (const auto& coefficient : row.a) {
            if (coefficient != 0) {
              ++count;
              scale = coefficient < 0 ? -coefficient : coefficient;
            }
          }
          if (!count) {
            continue;
          }
          for (auto& coefficient : row.a) {
            coefficient /= scale;
          }
          if (row.a == objective) {
            const mpq_class bound = row.b / scale;
            if (!stored || bound < *stored) {
              stored = bound;
            }
          }
        }
        if (bool(stored) == support.axis.upper_infinite ||
            (stored && *stored != support.axis.upper)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001148
    @verifies PPL-SPEC-001150 Checks independent ownership, assignment,
   member/free exchange and self operations in different dimensions/cache
   histories. */
bool
ownership_and_exchange() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& rows : O::systems(n)) {
      for (unsigned cache = 0; cache < 3; ++cache) {
        B source(O::constraints(n, rows));
        const auto expected = original(n, rows);
        if (cache == 1) {
          (void)source.is_empty();
        }
        if (cache == 2) {
          (void)source.minimized_constraints();
        }
        for (auto complexity : complexities) {
          B copied(source, complexity), assigned(3, EMPTY);
          if (&(assigned = source) != &assigned) {
            return false;
          }
          const B* alias = &assigned;
          assigned = *alias;
          if (!O::matches(copied, n, expected) ||
              !O::matches(assigned, n, expected)) {
            return false;
          }
          B other(n + 1, UNIVERSE);
          copied.m_swap(other);
          if (!O::matches(other, n, expected) ||
              copied.space_dimension() != n + 1 || !copied.is_universe()) {
            return false;
          }
          swap(copied, other);
          copied.m_swap(copied);
          swap(copied, copied);
          if (!O::matches(copied, n, expected) ||
              other.space_dimension() != n + 1 || !other.is_universe()) {
            return false;
          }
          copied = B(n, EMPTY);
          if (!O::matches(assigned, n, expected) ||
              !preserved(source, n, expected)) {
            return false;
          }
        }
      }
    }
  }
  B survivor;
  {
    B source(O::constraints(2, {{{1, 1}, -1, 0}}));
    survivor = source;
  }
  return O::matches(survivor, 2, original(2, {{{1, 1}, -1, 0}}));
}

/*! @verifies PPL-SPEC-001146
    @verifies PPL-SPEC-001149
    @verifies PPL-SPEC-001151 Checks exact signed primitive normalization,
   unary doubled precision and outward converted-entry bounds. */
bool
constraints_and_profile_conversion() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& rows : O::systems(n)) {
      const auto cs = O::constraints(n, rows);
      const auto before = record(cs);
      const B source(cs);
      if (!O::matches(source, n, original(n, rows)) || record(cs) != before) {
        return false;
      }
      const Octagonal_Shape<mpz_class> direct(cs);
      if (!O::matches(direct, n,
                      O::primitive_normalization<mpz_class>(n, rows))) {
        return false;
      }
      for (auto complexity : complexities) {
        const Octagonal_Shape<mpz_class> converted(source, complexity);
        const auto observed = O::observe(converted);
        const B restored(converted, complexity);
        if (!converted.OK() || converted.space_dimension() != n ||
            !C::subset(n, original(n, rows), observed.rows) ||
            !O::matches(restored, n, observed.rows) ||
            !preserved(source, n, original(n, rows))) {
          return false;
        }
      }
    }
  }
  for (unsigned n : {0U, 1U, 3U}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      for (auto complexity : complexities) {
        const B source(n, kind);
        const Octagonal_Shape<mpz_class> converted(source, complexity);
        const B restored(converted);
        if (converted.space_dimension() != n ||
            restored.space_dimension() != n ||
            converted.is_empty() != (kind == EMPTY) ||
            restored.is_empty() != (kind == EMPTY) ||
            converted.is_universe() != (kind == UNIVERSE) ||
            restored.is_universe() != (kind == UNIVERSE)) {
          return false;
        }
      }
    }
  }
  return !B::can_recycle_constraint_systems();
}

/*! @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001152 Checks supported congruence equalities and
   rejection of unsupported rows without changing descriptors. */
bool
descriptor_admission_and_congruences() {
  const Variable x(0), y(1), z(2);
  const auto rejects = [](const auto& descriptor) {
    try {
      B result(descriptor);
    } catch (const std::invalid_argument&) {
      return true;
    }
    return false;
  };
  for (bool false_first : {false, true}) {
    for (const Constraint& unsupported :
         {x > 0, 2 * x - y <= 1, x + y + z >= 0}) {
      Constraint_System cs;
      cs.set_space_dimension(3);
      if (false_first) {
        cs.insert(Linear_Expression(0) == 1);
      }
      cs.insert(unsupported);
      const auto before = record(cs);
      if (!rejects(cs) || record(cs) != before) {
        return false;
      }
    }
  }
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& rows : O::systems(n)) {
      bool equality_only = true;
      for (const auto& row : rows) {
        equality_only &= row.relation == 0;
      }
      if (!equality_only) {
        continue;
      }
      Congruence_System cgs;
      cgs.set_space_dimension(n);
      for (const auto& row : rows) {
        cgs.insert(O::congruence(row, 0));
      }
      const auto before = record(cgs);
      const B source(cgs);
      if (!O::matches(source, n, original(n, rows)) ||
          record(cgs) != before) {
        return false;
      }
    }
  }
  for (int b : {0, 1, 2}) {
    for (unsigned n : {0U, 2U}) {
      Congruence_System cgs;
      cgs.set_space_dimension(n);
      cgs.insert(O::congruence({std::vector<int>(n), b, 0}, 2));
      const B source(cgs);
      if (source.space_dimension() != n ||
          source.is_empty() != (b % 2 != 0)) {
        return false;
      }
    }
  }
  for (bool false_first : {false, true}) {
    for (bool proper : {false, true}) {
      Congruence_System cgs;
      cgs.set_space_dimension(3);
      if (false_first) {
        cgs.insert(O::congruence({std::vector<int>(3), 1, 0}, 0));
      }
      cgs.insert(proper ? (x %= 0) / 2 : ((2 * x - y) %= 0));
      const auto before = record(cgs);
      if (!rejects(cgs) || record(cgs) != before) {
        return false;
      }
    }
  }
  for (bool strict : {false, true}) {
    for (bool consistent : {false, true}) {
      Constraint_System cs;
      cs.set_space_dimension(2);
      cs.insert(strict ? (Linear_Expression(0) > (consistent ? -1 : 1))
                       : (Linear_Expression(0) >= (consistent ? -1 : 1)));
      const B source(cs);
      if (source.is_empty() == consistent) {
        return false;
      }
    }
  }
  return !B::can_recycle_congruence_systems();
}

/*! @verifies PPL-SPEC-001153
    @verifies PPL-SPEC-001154 Checks exact signed affine rank, owned defining
   exports, irredundancy and independent affine-equality bases. */
bool
dimensions_and_exports() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& rows : O::systems(n)) {
      B source(O::constraints(n, rows));
      const auto expected = original(n, rows);
      const auto dimension = O::affine_dimension(n, expected);
      auto cs = source.constraints(),
           minimal = source.minimized_constraints();
      const auto cgs = source.congruences(),
                 minimal_cgs = source.minimized_congruences();
      if (source.space_dimension() != n ||
          source.affine_dimension() != dimension ||
          cs.space_dimension() != n || minimal.space_dimension() != n ||
          !O::same(n, C::observe(cs), expected) ||
          !O::same(n, C::observe(minimal), expected)) {
        return false;
      }
      if (!O::empty(n, expected)) {
        for (const auto* system : {&cgs, &minimal_cgs}) {
          unsigned count = 0;
          std::vector<std::vector<mpq_class>> equations;
          for (const auto& cg : *system) {
            if (!cg.is_equality() || cg.space_dimension() > n) {
              return false;
            }
            std::vector<mpq_class> a(n);
            for (unsigned i = 0; i < cg.space_dimension(); ++i) {
              a[i] = C::integer(cg.coefficient(Variable(i)));
            }
            equations.push_back(a);
            ++count;
          }
          if (count != n - dimension || V::rank(equations, n) != count) {
            return false;
          }
          Halfspaces affine;
          if (!equality_rows(*system, n, affine) ||
              !C::subset(n, expected, affine) ||
              O::affine_dimension(n, affine) != dimension) {
            return false;
          }
        }
      }
      std::vector<Constraint> returned;
      for (const auto& c : minimal) {
        returned.push_back(c);
      }
      for (unsigned drop = 0; drop < returned.size(); ++drop) {
        if (returned[drop].is_tautological()) {
          continue;
        }
        Constraint_System other;
        other.set_space_dimension(n);
        for (unsigned i = 0; i < returned.size(); ++i) {
          if (i != drop) {
            other.insert(returned[i]);
          }
        }
        if (O::same(n, C::observe(other), C::observe(minimal))) {
          return false;
        }
      }
      const auto before_cs = record(cs), before_min = record(minimal),
                 before_cgs = record(cgs),
                 before_mincgs = record(minimal_cgs);
      source = B(n, EMPTY);
      if (record(cs) != before_cs || record(minimal) != before_min ||
          record(cgs) != before_cgs || record(minimal_cgs) != before_mincgs) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001155 Checks real convex classification, independent
 * complete bounded integer search and half-integral nonintegral witnesses. */
bool
ordinary_classification() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& rows : O::systems(n)) {
      const auto expected = original(n, rows);
      const B source(O::constraints(n, rows));
      const bool nonempty = !O::empty(n, expected);
      if (source.is_empty() == nonempty ||
          source.is_universe() != O::same(n, expected, {}) ||
          !source.is_topologically_closed() ||
          source.is_discrete() != (O::affine_dimension(n, expected) == 0) ||
          source.is_bounded() != O::bounded(n, expected)) {
        return false;
      }
      const bool bounded = O::bounded(n, expected);
      const bool witness = bounded ? O::bounded_integer_point(n, expected)
                                   : O::integer_point(n, expected);
      const bool actual = source.contains_integer_point();
      if (witness && !actual) {
        return false;
      }
      if (bounded && actual != witness) {
        return false;
      }
      for (unsigned i = 0; i < n; ++i) {
        if (source.constrains(Variable(i)) != O::constrains(n, expected, i)) {
          return false;
        }
      }
      try {
        (void)source.constrains(Variable(n));
        return false;
      } catch (const std::invalid_argument&) {
      }
      if (!preserved(source, n, expected)) {
        return false;
      }
    }
  }
  const B half(O::constraints(2, {{{2, 0}, -1, 0}}));
  return !half.is_empty() && !half.contains_integer_point() &&
         !half.is_discrete();
}

/*! @verifies PPL-SPEC-001156 Checks mathematical inclusion, intersection,
 * equality and equal-value hash compatibility. */
bool
set_relations_and_hashes() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& left : O::systems(n)) {
      for (const auto& right : O::systems(n)) {
        const auto a = original(n, left), b = original(n, right);
        const B x(O::constraints(n, left)), y(O::constraints(n, right));
        auto meet = a;
        meet.insert(meet.end(), b.begin(), b.end());
        const bool inclusion = C::subset(n, b, a), equal = O::same(n, a, b);
        if (x.contains(y) != inclusion ||
            x.strictly_contains(y) != (inclusion && !equal) ||
            x.is_disjoint_from(y) != O::empty(n, meet) || (x == y) != equal ||
            (x != y) == equal || (equal && x.hash_code() != y.hash_code()) ||
            !preserved(x, n, a) || !preserved(y, n, b)) {
          return false;
        }
      }
    }
  }
  return B(0) != B(1);
}

/*! @verifies PPL-SPEC-001157 Checks strict/weak/equality flags from exact
 * affine images, including signed and general correlated forms. */
bool
linear_constraint_relations() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& rows : O::systems(n)) {
      for (auto objective : O::objectives(n)) {
        for (unsigned relation = 0; relation < 3; ++relation) {
          objective.relation = relation;
          const auto expected = original(n, rows);
          const B source(O::constraints(n, rows));
          const auto c = O::constraint(objective);
          const auto before = record(c);
          if (source.relation_with(c) !=
                O::constraint_relation(n, expected, objective) ||
              record(c) != before || !preserved(source, n, expected)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001158 Checks equality and proper-residue flags by
 * exact real affine ranges and independent arithmetic progressions. */
bool
congruence_relations() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& rows : O::systems(n)) {
      for (auto objective : O::objectives(n)) {
        for (unsigned modulus : {0U, 1U, 2U, 3U}) {
          objective.relation = 0;
          const auto expected = original(n, rows);
          const B source(O::constraints(n, rows));
          const auto cg = O::congruence(objective, modulus);
          const auto before = record(cg);
          if (source.relation_with(cg) !=
                O::congruence_relation(n, expected, objective, modulus) ||
              record(cg) != before || !preserved(source, n, expected)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001159 Checks point/closure-point substitution and
 * homogeneous ray/line tests on signed normals. */
bool
generator_relations() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& rows : O::systems(n)) {
      for (unsigned gdim = 0; gdim <= n; ++gdim) {
        for (unsigned kind = 0; kind < 4; ++kind) {
          for (unsigned divisor : {1U, 2U}) {
            std::vector<int> a(gdim);
            for (unsigned i = 0; i < gdim; ++i) {
              a[i] = i % 2 ? -1 : 1;
            }
            if (kind >= 2 && a.empty()) {
              continue;
            }
            const auto e = O::expression({a, 0, 0});
            const Generator g = kind == 0   ? point(e, divisor)
                                : kind == 1 ? closure_point(e, divisor)
                                : kind == 2 ? ray(e)
                                            : line(e);
            const B source(O::constraints(n, rows));
            const auto expected = original(n, rows);
            const auto before = record(g);
            const auto wanted = O::subsumes(n, expected, a, divisor, kind)
                                  ? Poly_Gen_Relation::subsumes()
                                  : Poly_Gen_Relation::nothing();
            if (source.relation_with(g) != wanted || record(g) != before ||
                !preserved(source, n, expected)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001160
    @verifies PPL-SPEC-001161 Checks exact rational boundedness/extrema,
   optimizing points, constancy and preserved false outputs. */
bool
affine_queries() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& rows : O::systems(n)) {
      for (const auto& objective : O::objectives(n)) {
        const B source(O::constraints(n, rows));
        const auto expected = original(n, rows);
        const auto range = O::range(n, expected, objective);
        const auto e = O::expression(objective);
        const auto before = record(e);
        if (source.bounds_from_above(e) !=
              (range.empty || !range.axis.upper_infinite) ||
            source.bounds_from_below(e) !=
              (range.empty || !range.axis.lower_infinite)) {
          return false;
        }
        for (bool max : {false, true}) {
          for (bool witness : {false, true}) {
            Coefficient a(17), b(19);
            bool attained = false;
            Generator g = point(3 * Variable(0));
            const auto oldg = record(g);
            const bool finite =
              !range.empty &&
              !(max ? range.axis.upper_infinite : range.axis.lower_infinite);
            const bool success =
              max ? (witness ? source.maximize(e, a, b, attained, g)
                             : source.maximize(e, a, b, attained))
                  : (witness ? source.minimize(e, a, b, attained, g)
                             : source.minimize(e, a, b, attained));
            if (success != finite) {
              return false;
            }
            if (!success) {
              if (a != 17 || b != 19 || attained || record(g) != oldg) {
                return false;
              }
              continue;
            }
            const auto wanted = max ? range.axis.upper : range.axis.lower;
            if (b <= 0 || O::rational(a, b) != wanted || !attained) {
              return false;
            }
            if (witness) {
              if (!g.is_point() || g.space_dimension() != n) {
                return false;
              }
              std::vector<mpq_class> p(n);
              for (unsigned i = 0; i < n; ++i) {
                p[i] = O::rational(g.coefficient(Variable(i)), g.divisor());
              }
              if (!O::member(expected, p) ||
                  V::evaluate(objective, p) != wanted) {
                return false;
              }
            }
          }
        }
        Coefficient fn(17), fd(19), vn(23), vd(29);
        const bool constant = !range.empty && !range.axis.lower_infinite &&
                              !range.axis.upper_infinite &&
                              range.axis.lower == range.axis.upper;
        if (source.frequency(e, fn, fd, vn, vd) != constant) {
          return false;
        }
        if (constant) {
          if (fn != 0 || fd != 1 || vd <= 0 ||
              O::rational(vn, vd) != range.axis.lower) {
            return false;
          }
        } else if (fn != 17 || fd != 19 || vn != 23 || vd != 29) {
          return false;
        }
        if (record(e) != before || !preserved(source, n, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001155
    @verifies PPL-SPEC-001156
    @verifies PPL-SPEC-001157
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001159
    @verifies PPL-SPEC-001160
    @verifies PPL-SPEC-001161 Checks each query's independent dimension guard
   and unchanged output descriptors. */
bool
dimension_rejection() {
  for (unsigned n : {0U, 1U, 2U}) {
    const B source(n);
    const B larger(n + 1);
    const auto e = Linear_Expression(Variable(n));
    for (unsigned op = 0; op < 14; ++op) {
      Coefficient a(17), b(19), c(23), d(29);
      bool attained = false;
      Generator g = point(3 * Variable(0));
      const auto oldg = record(g);
      bool rejected = false;
      try {
        if (op == 0) {
          (void)source.constrains(Variable(n));
        } else if (op == 1) {
          (void)source.contains(larger);
        } else if (op == 2) {
          (void)source.strictly_contains(larger);
        } else if (op == 3) {
          (void)source.is_disjoint_from(larger);
        } else if (op == 4) {
          (void)source.relation_with(e >= 0);
        } else if (op == 5) {
          (void)source.relation_with((e %= 0) / 2);
        } else if (op == 6) {
          (void)source.relation_with(point(e));
        } else if (op == 7) {
          (void)source.bounds_from_above(e);
        } else if (op == 8) {
          (void)source.bounds_from_below(e);
        } else if (op == 9) {
          (void)source.maximize(e, a, b, attained);
        } else if (op == 10) {
          (void)source.minimize(e, a, b, attained, g);
        } else if (op == 11) {
          (void)source.maximize(e, a, b, attained, g);
        } else if (op == 12) {
          (void)source.frequency(e, a, b, c, d);
        } else {
          (void)source.minimize(e, a, b, attained);
        }
      } catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (!rejected || a != 17 || b != 19 || c != 23 || d != 29 || attained ||
          record(g) != oldg) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001149
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001153
  @verifies PPL-SPEC-001154
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001160
  @verifies PPL-SPEC-001161
*/
template <class T>
bool
integral_profile() {
  const auto literal = std::vector<Linear>{{{2, 0}, -1, 0}, {{0, 2}, 0, 0}};
  const Octagonal_Shape<T> half(O::constraints(2, literal));
  const auto expected = original(2, literal);
  const auto before = O::observe(half);
  if (!O::matches(half, 2, expected) || half.is_empty() ||
      half.contains_integer_point() || half.affine_dimension() != 0 ||
      !half.is_discrete() || !half.is_bounded()) {
    return false;
  }
  const auto e = Variable(0) + Variable(1);
  Coefficient a(17), b(19);
  bool attained = false;
  Generator g = point();
  if (!half.maximize(e, a, b, attained) || O::rational(a, b) < O::q(1, 2) ||
      !attained) {
    return false;
  }
  if (!half.minimize(e, a, b, attained) || O::rational(a, b) > O::q(1, 2) ||
      !attained) {
    return false;
  }
  if (!half.maximize(e, a, b, attained, g) ||
      O::rational(a, b) != O::q(1, 2) || !attained || !g.is_point()) {
    return false;
  }
  std::vector<mpq_class> p(2);
  for (unsigned i = 0; i < 2; ++i) {
    p[i] = O::rational(g.coefficient(Variable(i)), g.divisor());
  }
  if (!O::member(expected, p)) {
    return false;
  }
  Coefficient fn(17), fd(19), vn(23), vd(29);
  if (!half.frequency(e, fn, fd, vn, vd) || fn != 0 || fd != 1 ||
      O::rational(vn, vd) != O::q(1, 2)) {
    return false;
  }
  const B restored(half);
  if (!O::matches(restored, 2, expected) ||
      !O::same(2, before.rows, O::observe(half).rows)) {
    return false;
  }
  const auto cs = half.constraints(), minimal = half.minimized_constraints();
  if (!O::same(2, C::observe(cs), expected) ||
      !O::same(2, C::observe(minimal), expected)) {
    return false;
  }
  const auto affine = half.congruences(),
             minimal_affine = half.minimized_congruences();
  Halfspaces affine_rows, minimal_affine_rows;
  if (!equality_rows(affine, 2, affine_rows) ||
      !equality_rows(minimal_affine, 2, minimal_affine_rows) ||
      !O::same(2, affine_rows, expected) ||
      !O::same(2, minimal_affine_rows, expected)) {
    return false;
  }
  for (const auto& rows : std::vector<std::vector<Linear>>{
         {{{3}, -1, 0}}, {{{3, 3}, -1, 0}}, {{{3, -3}, 1, 0}}}) {
    const unsigned n = PPL_Test::checked_integer_cast<unsigned>(rows.front().a.size());
    const Octagonal_Shape<T> normalized(O::constraints(n, rows));
    if (!O::matches(normalized, n, O::primitive_normalization<T>(n, rows))) {
      return false;
    }
  }
  const auto rectangle_rows = std::vector<Linear>{
    {{1, 0}, 0, 1}, {{-2, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}};
  const auto rectangle_expected = original(2, rectangle_rows);
  const Octagonal_Shape<T> rectangle(O::constraints(2, rectangle_rows));
  if (!rectangle.maximize(e, a, b, attained) ||
      O::rational(a, b) < O::q(3, 2) || !attained) {
    return false;
  }
  if (!rectangle.maximize(e, a, b, attained, g) ||
      O::rational(a, b) != O::q(3, 2) || !attained || !g.is_point()) {
    return false;
  }
  for (unsigned i = 0; i < 2; ++i) {
    p[i] = O::rational(g.coefficient(Variable(i)), g.divisor());
  }
  return O::member(rectangle_expected, p) && p[0] + p[1] == O::q(3, 2) &&
         O::matches(rectangle, 2, rectangle_expected);
}

/*! @verifies PPL-SPEC-001146
    @verifies PPL-SPEC-001149
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001153
    @verifies PPL-SPEC-001154
    @verifies PPL-SPEC-001155
    @verifies PPL-SPEC-001160
    @verifies PPL-SPEC-001161 Checks integer bound storage on a real
   half-integral singleton, odd half-sums and exact optimizing witnesses. */
bool
integral_profiles() {
  return integral_profile<mpz_class>() && integral_profile<std::int32_t>() &&
         integral_profile<std::int8_t>();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001156
*/
struct Rounding_Scope {
  fpu_rounding_control_word_type saved =
    fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));

  /*! \brief
    Restore the PPL rounding direction saved on entry to this fixture.

    @verifies PPL-SPEC-001156
  */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001149
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001153
  @verifies PPL-SPEC-001154
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001157
  @verifies PPL-SPEC-001158
  @verifies PPL-SPEC-001159
  @verifies PPL-SPEC-001160
  @verifies PPL-SPEC-001161
*/
template <class F>
bool
native_profile() {
  Rounding_Scope rounding;
  const auto rows = std::vector<Linear>{{{2, 0}, -1, 0}, {{1, 1}, -1, 0}};
  const auto expected = original(2, rows);
  const Octagonal_Shape<F> source(O::constraints(2, rows));
  const auto before = O::observe(source);
  const B restored(source);
  if (!O::matches(source, 2, expected) ||
      !O::matches(restored, 2, expected) || source.affine_dimension() != 0 ||
      source.contains_integer_point()) {
    return false;
  }
  const auto e = Variable(0) + Variable(1);
  Coefficient a(17), b(19);
  bool attained = false;
  Generator g = point();
  if (!source.maximize(e, a, b, attained) || O::rational(a, b) != 1 ||
      !attained || !source.minimize(e, a, b, attained, g) ||
      O::rational(a, b) != 1 || !attained) {
    return false;
  }
  if (!O::same(2, C::observe(source.constraints()), expected) ||
      !O::same(2, C::observe(source.minimized_constraints()), expected)) {
    return false;
  }
  if (source.relation_with(Variable(0) + Variable(1) == 1) !=
        (Poly_Con_Relation::is_included() &&
         Poly_Con_Relation::saturates()) ||
      source.relation_with(((Variable(0) + Variable(1)) %= 1) / 2) !=
        (Poly_Con_Relation::is_included() &&
         Poly_Con_Relation::saturates()) ||
      source.relation_with(point(Variable(0) + Variable(1), 2)) !=
        Poly_Gen_Relation::subsumes()) {
    return false;
  }
  const auto affine = source.congruences(),
             minimal_affine = source.minimized_congruences();
  Halfspaces affine_rows, minimal_affine_rows;
  if (!equality_rows(affine, 2, affine_rows) ||
      !equality_rows(minimal_affine, 2, minimal_affine_rows) ||
      !O::same(2, affine_rows, expected) ||
      !O::same(2, minimal_affine_rows, expected)) {
    return false;
  }
  Coefficient fn(17), fd(19), vn(23), vd(29);
  if (!source.frequency(e, fn, fd, vn, vd) || fn != 0 || fd != 1 ||
      O::rational(vn, vd) != 1) {
    return false;
  }
#ifdef PPL_GMP_INTEGERS
  const auto fractional = std::vector<Linear>{{{3}, -1, 1}, {{-3}, 2, 1}};
  const Octagonal_Shape<F> third(O::constraints(1, fractional));
  if (!O::matches(third, 1, O::primitive_normalization<F>(1, fractional))) {
    return false;
  }
#endif
  return O::same(2, before.rows, O::observe(source).rows) &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001146
    @verifies PPL-SPEC-001149
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001153
    @verifies PPL-SPEC-001154
    @verifies PPL-SPEC-001155
    @verifies PPL-SPEC-001157
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001159
    @verifies PPL-SPEC-001160
    @verifies PPL-SPEC-001161 Checks supported native dyadic
   relations/exports/extrema, outward third bounds and preserved required FPU
   mode. */
bool
native_profiles() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT
  result = native_profile<float>() && result;
#endif
#if PPL_SUPPORTED_DOUBLE
  result = native_profile<double>() && result;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = native_profile<long double>() && result;
#endif
  return result;
}

/*! @verifies PPL-SPEC-001157
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001153
    @verifies PPL-SPEC-001154 Checks exact small profile-specific descriptor
    flags with independently projected ranges and lattice intersections. */
template <class T>
bool
rounded_descriptor_catalog() {
  const unsigned n = 2;
  std::vector<std::vector<Linear>> catalog{
    {},
    {{{0, 0}, -1, 1}},
    {{{1, 0}, 0, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 2, 1}, {{0, -1}, 2, 1}},
    {{{1, 0}, -2, 0}, {{0, 1}, 2, 0}},
    {{{1, 0}, 0, 0}, {{0, 1}, 0, 0}},
    {{{1, 0}, 0, 1}, {{0, 1}, 0, 1}},
    {{{-1, 0}, 0, 1}, {{0, -1}, 0, 1}},
    {{{1, 1}, -2, 0}, {{-1, 0}, 0, 1}}};
  const auto normals = O::normals(n);
  for (const auto& a : normals) {
    catalog.push_back({{a, 0, 1}});
    catalog.push_back({{a, -2, 1}});
    catalog.push_back({{a, -2, 0}});
  }
  std::vector<Linear> queries;
  for (const auto& a : normals) {
    for (int b : {-2, 0, 2}) {
      queries.push_back({a, b, 0});
    }
  }
  queries.push_back({{0, 0}, 0, 0});
  queries.push_back({{0, 0}, 1, 0});
  for (int b : {-8, -6, -2, 0, 2, 8}) {
    queries.push_back({{2, 1}, b, 0});
  }
  for (const auto& rows : catalog) {
    const Octagonal_Shape<T> source(O::constraints(n, rows));
    const auto expected = original(n, rows);
    for (auto query : queries) {
      for (unsigned relation = 0; relation < 3; ++relation) {
        query.relation = relation;
        const auto c = O::constraint(query);
        if (source.relation_with(c) !=
            O::constraint_relation(n, expected, query)) {

          return false;
        }
      }
      query.relation = 0;
      for (unsigned modulus : {1U, 2U, 3U}) {
        const auto cg = O::congruence(query, modulus);
        if (source.relation_with(cg) !=
            O::congruence_relation(n, expected, query, modulus)) {

          return false;
        }
      }
    }
    const auto dimension = O::affine_dimension(n, expected);
    const auto cs = source.constraints();
    const auto minimal = source.minimized_constraints();
    if (source.affine_dimension() != dimension || cs.space_dimension() != n ||
        minimal.space_dimension() != n ||
        !O::same(n, C::observe(cs), expected) ||
        !O::same(n, C::observe(minimal), expected)) {
      return false;
    }
    std::vector<Constraint> returned;
    for (const auto& c : minimal) {
      returned.push_back(c);
    }
    for (unsigned drop = 0; drop < returned.size(); ++drop) {
      if (returned[drop].is_tautological()) {
        continue;
      }
      Constraint_System other;
      other.set_space_dimension(n);
      for (unsigned i = 0; i < returned.size(); ++i) {
        if (i != drop) {
          other.insert(returned[i]);
        }
      }
      if (O::same(n, C::observe(other), C::observe(minimal))) {
        return false;
      }
    }
    const auto cgs = source.congruences();
    const auto minimal_cgs = source.minimized_congruences();
    for (const auto* system : {&cgs, &minimal_cgs}) {
      Halfspaces hull;
      if (!equality_rows(*system, n, hull) || !C::subset(n, expected, hull)) {
        return false;
      }
      if (O::empty(n, expected)) {
        if (!O::empty(n, hull)) {
          return false;
        }
        continue;
      }
      std::vector<std::vector<mpq_class>> equality_normals;
      for (const auto& cg : *system) {
        if (!cg.is_equality() || cg.space_dimension() > n) {
          return false;
        }
        std::vector<mpq_class> normal(n);
        for (unsigned i = 0; i < cg.space_dimension(); ++i) {
          normal[i] = C::integer(cg.coefficient(Variable(i)));
        }
        equality_normals.push_back(normal);
      }
      if (equality_normals.size() != n - dimension ||
          V::rank(equality_normals, n) != n - dimension) {
        return false;
      }
    }
    if (!O::matches(source, n, expected)) {
      return false;
    }
  }
  const std::vector<Linear> half_rectangle{
    {{1, 0}, 0, 1}, {{-2, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}};
  const Octagonal_Shape<T> rectangle(O::constraints(n, half_rectangle));
  const auto expected = original(n, half_rectangle);
  const Linear congruence{{1, 1}, -2, 0};
  if (rectangle.relation_with(O::congruence(congruence, 5)) !=
        O::congruence_relation(n, expected, congruence, 5) ||
      !O::matches(rectangle, n, expected)) {
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001159 Checks each signed one-sided halfspace with
    both ray and line directions, including recession-only membership. */
bool
directional_generators() {
  const unsigned n = 2;
  for (const auto& normal : O::normals(n)) {
    const std::vector<Linear> rows{{normal, 0, 1}};
    const B source(O::constraints(n, rows));
    const auto expected = original(n, rows);
    auto directions = O::normals(n);
    directions.push_back({1, -2});
    for (const auto& direction : directions) {
      for (unsigned kind : {2U, 3U}) {
        const auto e = O::expression({direction, 0, 0});
        const Generator g = kind == 2 ? ray(e) : line(e);
        const auto wanted = O::subsumes(n, expected, direction, 1, kind)
                              ? Poly_Gen_Relation::subsumes()
                              : Poly_Gen_Relation::nothing();
        if (source.relation_with(g) != wanted ||
            !O::matches(source, n, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001153
    @verifies PPL-SPEC-001154 Checks a singular equality component alongside
    a free affine component through exact supports and independent rank. */
template <class T>
bool
mixed_affine_class(int third_coefficient = -1) {
  const unsigned n = 3;
  const std::vector<Linear> rows{{{1, 0, 0}, 0, 0},
                                 {{0, 1, third_coefficient}, -1, 0}};
  const auto expected = original(n, rows);
  const Octagonal_Shape<T> source(O::constraints(n, rows));
  const auto actual = source.affine_dimension();
  if (actual != O::affine_dimension(n, expected) || actual != 1) {
    return false;
  }
  for (const auto& system :
       {source.congruences(), source.minimized_congruences()}) {
    Halfspaces affine;
    if (!equality_rows(system, n, affine)) {
      return false;
    }
    std::vector<std::vector<mpq_class>> normals;
    for (const auto& cg : system) {
      if (!cg.is_equality() || cg.space_dimension() > n) {
        return false;
      }
      std::vector<mpq_class> normal(n);
      for (unsigned i = 0; i < cg.space_dimension(); ++i) {
        normal[i] = C::integer(cg.coefficient(Variable(i)));
      }
      normals.push_back(normal);
    }
    if (normals.size() != 2 || V::rank(normals, n) != 2 ||
        !C::subset(n, expected, affine)) {
      return false;
    }
  }
  const auto minimal = source.minimized_constraints();
  if (!O::same(n, expected, C::observe(minimal))) {
    return false;
  }
  std::vector<Constraint> returned;
  for (const auto& c : minimal) {
    returned.push_back(c);
  }
  for (unsigned drop = 0; drop < returned.size(); ++drop) {
    if (returned[drop].is_tautological()) {
      continue;
    }
    Constraint_System other;
    other.set_space_dimension(n);
    for (unsigned i = 0; i < returned.size(); ++i) {
      if (i != drop) {
        other.insert(returned[i]);
      }
    }
    if (O::same(n, C::observe(other), C::observe(minimal))) {
      return false;
    }
  }
  return O::matches(source, n, expected);
}

/*! @verifies PPL-SPEC-001160 Checks both Boolean entry values on false
 * extrema and dimension rejections. */
bool
false_extrema_preserve_outputs() {
  for (unsigned scenario = 0; scenario < 3; ++scenario) {
    for (bool entry_attained : {false, true}) {
      for (unsigned form = 0; form < 4; ++form) {
        const B source(1, scenario == 0 ? EMPTY : UNIVERSE);
        const auto expected = O::observe(source).rows;
        const auto e = Linear_Expression(Variable(scenario == 2 ? 1 : 0));
        Coefficient numerator(17), denominator(19);
        bool attained = entry_attained;
        Generator witness = point(3 * Variable(0));
        const auto before = record(witness);
        bool completed = false, rejected = false;
        try {
          if (form == 0) {
            completed = source.maximize(e, numerator, denominator, attained);
          } else if (form == 1) {
            completed = source.minimize(e, numerator, denominator, attained);
          } else if (form == 2) {
            completed =
              source.maximize(e, numerator, denominator, attained, witness);
          } else {
            completed =
              source.minimize(e, numerator, denominator, attained, witness);
          }
        } catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (completed || rejected != (scenario == 2) || numerator != 17 ||
            denominator != 19 || attained != entry_attained ||
            record(witness) != before || !O::matches(source, 1, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001157
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001159
    @verifies PPL-SPEC-001153
    @verifies PPL-SPEC-001154 Checks rounded and exact profile dispatch while
    preserving the represented source and the required native rounding mode.
 */
bool
additional_profile_queries() {
  const B zero;
  if (zero.relation_with(Linear_Expression(1) >= 0) !=
        Poly_Con_Relation::is_included() ||
      zero.relation_with(Linear_Expression(1) > 0) !=
        Poly_Con_Relation::is_included()) {
    return false;
  }
  bool okay = false_extrema_preserve_outputs() && directional_generators() &&
              rounded_descriptor_catalog<mpq_class>() &&
              rounded_descriptor_catalog<mpz_class>() &&
              rounded_descriptor_catalog<std::int8_t>();
  okay =
    mixed_affine_class<mpq_class>() && mixed_affine_class<mpq_class>(1) &&
    mixed_affine_class<mpz_class>() && mixed_affine_class<mpz_class>(1) &&
    mixed_affine_class<std::int8_t>() && mixed_affine_class<std::int8_t>(1) &&
    okay;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope rounding;
#if PPL_SUPPORTED_FLOAT
  okay = rounded_descriptor_catalog<float>() && okay;
  okay = mixed_affine_class<float>() && mixed_affine_class<float>(1) && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = rounded_descriptor_catalog<double>() && okay;
  okay =
    mixed_affine_class<double>() && mixed_affine_class<double>(1) && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = rounded_descriptor_catalog<long double>() && okay;
  okay = mixed_affine_class<long double>() &&
         mixed_affine_class<long double>(1) && okay;
#endif
#endif
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001156
*/
template <typename T>
bool
combined_graph_case(unsigned n, const std::vector<Linear>& left,
                    const std::vector<Linear>& right) {
  const Octagonal_Shape<T> x(O::constraints(n, left)),
    y(O::constraints(n, right));
  auto conjunction = left;
  conjunction.insert(conjunction.end(), right.begin(), right.end());
  const bool expected = O::empty(n, original(n, conjunction));
  return x.is_disjoint_from(y) == expected &&
         y.is_disjoint_from(x) == expected && !x.is_disjoint_from(x) &&
         O::matches(x, n, original(n, left)) &&
         O::matches(y, n, original(n, right));
}

/*!
  @verifies PPL-SPEC-001156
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
        const Octagonal_Shape<T> x(n, left), y(n, right);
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
      const Octagonal_Shape<T> x(0, left), y(2, right);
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
  const std::vector<Linear> half_left{{{2, 0}, -1, 0}};
  const std::vector<Linear> half_right{{{1, 1}, -1, 0}, {{0, 1}, 0, 1}};
  auto half_meet = original(2, half_left);
  const auto second = original(2, half_right);
  half_meet.insert(half_meet.end(), second.begin(), second.end());
  if (!O::member(half_meet, {O::q(1, 2), O::q(1, 2)}) ||
      O::bounded_integer_point(2, half_meet) ||
      !combined_graph_case<T>(2, half_left, half_right)) {
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001156 Checks alternating combined cycles,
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
  @verifies PPL-SPEC-001156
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
      const Octagonal_Shape<F> x(left), y(right);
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
/*! @verifies PPL-SPEC-001156 Checks exact finite graph intersections despite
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

/*! @verifies PPL-SPEC-001156 Checks local feasibility-workspace allocation
    failures, source-value preservation and subsequent successful queries. */
bool
disjointness_workspace_failures() {
  const std::vector<Linear> left{{{-1, 0, 0}, 0, 1}, {{0, 1, -1}, 0, 1}};
  for (int gap : {0, 1}) {
    const std::vector<Linear> right{{{0, 0, 1}, 0, 1}, {{1, -1, 0}, -gap, 1}};
    const B x(O::constraints(3, left)), y(O::constraints(3, right));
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
        if (!O::matches(x, 3, original(3, left)) ||
            !O::matches(y, 3, original(3, right)) ||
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
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001155
*/
template <typename T>
bool
boundedness_case(Octagonal_Shape<T> value, const Halfspaces& expected,
                 bool bounded) {
  const unsigned n = unsigned(value.space_dimension());
  // Observe the signed constraint graph with GMP rationals. Polyhedral
  // conversion and comparison can overflow the configured Coefficient type
  // even when this octagon's boundary type represents every finite bound.
  if (!O::matches(value, n, expected) || O::bounded(n, expected) != bounded) {
    return false;
  }
  (void)value.is_empty();
  const auto before = C::record(value);
  return value.is_bounded() == bounded && value.OK() &&
         C::record(value) == before &&
         O::matches(value, n, expected);
}

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001155
*/
template <typename T>
bool
boundedness_graph_profile(const Coefficient& high, const Coefficient& low) {
  const Variable x(0), y(1);
  Octagonal_Shape<T> component(2);
  component.add_constraint(y == 0);
  component.add_constraint(x >= low);
  component.add_constraint(x + y <= high);
  component.add_constraint(x - y <= high);
  const Halfspaces expected = {{{0, 1}, 0, false},
                               {{0, -1}, 0, false},
                               {{-1, 0}, -C::integer(low), false},
                               {{1, 0}, C::integer(high), false}};
  if (!boundedness_case(component, expected, true)) {
    return false;
  }

  auto disconnected = component;
  disconnected.concatenate_assign(component);
  Halfspaces product;
  for (unsigned offset : {0U, 2U}) {
    for (const auto& h : expected) {
      C::Halfspace row{std::vector<mpq_class>(4), h.b, h.strict};
      row.a[offset] = h.a[0];
      row.a[offset + 1] = h.a[1];
      product.push_back(row);
    }
  }
  if (!boundedness_case(disconnected, product, true)) {
    return false;
  }

  auto cylinder = component;
  cylinder.add_space_dimensions_and_embed(1);
  auto free_expected = expected;
  for (auto& h : free_expected) {
    h.a.resize(3);
  }
  if (!boundedness_case(cylinder, free_expected, false)) {
    return false;
  }

  Octagonal_Shape<T> ray(2);
  ray.add_constraint(x == y);
  ray.add_constraint(x >= 0);
  const Halfspaces ray_expected = {{{1, -1}, 0, false},
                                   {{-1, 1}, 0, false},
                                   {{-1, 0}, 0, false}};
  if (!boundedness_case(ray, ray_expected, false) ||
      !boundedness_case(Octagonal_Shape<T>(2), {}, false) ||
      !boundedness_case(Octagonal_Shape<T>(0), {}, true) ||
      !boundedness_case(Octagonal_Shape<T>(2, EMPTY),
                        {{std::vector<mpq_class>(2), -1, false}}, true)) {
    return false;
  }

  Octagonal_Shape<T> box(2);
  box.add_constraint(x >= 0);
  box.add_constraint(x <= 1);
  box.add_constraint(y >= 0);
  box.add_constraint(y <= 1);
  const Halfspaces box_expected = {{{-1, 0}, 0, false},
                                   {{1, 0}, 1, false},
                                   {{0, -1}, 0, false},
                                   {{0, 1}, 1, false}};
  return boundedness_case(box, box_expected, true);
}

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001155
*/
template <typename T>
bool
boundedness_integer_profile() {
  constexpr unsigned exponent = std::numeric_limits<T>::digits - 1;
  if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
    if (exponent >= unsigned(std::numeric_limits<Coefficient>::digits)) {
      return true;
    }
  }
  Coefficient high = 1;
  mul_2exp_assign(high, high, exponent);
  const Coefficient low = std::numeric_limits<T>::is_signed
                            ? Coefficient(high - 1)
                            : Coefficient(0);
  return boundedness_graph_profile<T>(high, low);
}

/*! @verifies PPL-SPEC-001155 Checks bounded real sets whose doubled unary
    bounds overflow, disconnected components, free axes and unbounded rays.
    @verifies PPL-SPEC-001146 */
bool
boundedness_from_finite_constraint_graphs() {
  bool okay = boundedness_integer_profile<std::int8_t>() &&
              boundedness_integer_profile<std::uint8_t>() &&
              boundedness_integer_profile<std::int16_t>() &&
              boundedness_integer_profile<std::uint16_t>() &&
              boundedness_integer_profile<std::int32_t>() &&
              boundedness_integer_profile<std::uint32_t>() &&
              boundedness_integer_profile<std::int64_t>() &&
              boundedness_integer_profile<std::uint64_t>() &&
              boundedness_graph_profile<mpq_class>(64, 50) &&
              boundedness_graph_profile<mpz_class>(64, 50);
  const Variable x(0), y(1);
  Octagonal_Shape<std::int8_t> actual(2);
  actual.add_constraint(y == 0);
  actual.add_constraint(x >= 50);
  actual.add_constraint(x + y <= 64);
  actual.add_constraint(x - y <= 64);
  const Halfspaces expected = {{{0, 1}, 0, false},
                               {{0, -1}, 0, false},
                               {{-1, 0}, -50, false},
                               {{1, 0}, 64, false}};
  okay = boundedness_case(actual, expected, true) && okay;

  Octagonal_Shape<std::int8_t> empty_cycle(7);
  const int weights[] = {100, 100, 100, -100, -100, -101};
  for (unsigned i = 0; i != 6; ++i) {
    empty_cycle.add_constraint(Variable((i + 1) % 6) - Variable(i) <=
                               weights[i]);
  }
  return boundedness_case(empty_cycle,
                          {{std::vector<mpq_class>(7), -1, false}}, true)
    && okay;
}

/*!
  @verifies PPL-SPEC-001155
*/
template <typename T>
bool
boundedness_native_profile() {
  constexpr unsigned exponent = std::numeric_limits<T>::max_exponent - 1;
  if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
    if (exponent >= unsigned(std::numeric_limits<Coefficient>::digits)) {
      return true;
    }
  }
  Coefficient high = 1;
  mul_2exp_assign(high, high, exponent);
  return boundedness_graph_profile<T>(high, 0);
}

/*! @verifies PPL-SPEC-001155 Checks native floating range saturation and
    preserves the caller's rounding mode. */
bool
boundedness_with_native_exponent_limits() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const auto saved = fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));
#if PPL_SUPPORTED_FLOAT
  okay = boundedness_native_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = boundedness_native_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = boundedness_native_profile<long double>() && okay;
#endif
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
  fpu_restore_rounding_direction(saved);
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001155 Checks graph-workspace allocation failure,
    single-allocation completion, preserved source and successful retry. */
bool
boundedness_workspace_failures() {
  const Variable x(0), y(1);
  for (bool bounded : {false, true}) {
    Octagonal_Shape<std::int8_t> value(2);
    if (bounded) {
      value.add_constraint(y == 0);
      value.add_constraint(x >= 50);
      value.add_constraint(x + y <= 64);
      value.add_constraint(x - y <= 64);
    } else {
      value.add_constraint(x == y);
      value.add_constraint(x >= 0);
    }
    (void)value.is_empty();
    const auto before = C::record(value);
    bool caught = false;
    {
      Box_Allocation::Observe observe;
      Box_Allocation::fail_after = 0;
      try {
        (void)value.is_bounded();
      } catch (const std::bad_alloc&) {
        caught = true;
      }
      Box_Allocation::fail_after = -1;
    }
    if (!caught || C::record(value) != before || !value.OK() ||
        Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
      return false;
    }
    bool answer = false;
    long remaining;
    {
      Box_Allocation::Observe observe;
      Box_Allocation::fail_after = 1;
      answer = value.is_bounded();
      remaining = Box_Allocation::fail_after;
      Box_Allocation::fail_after = -1;
    }
    if (answer != bounded || remaining != 0 || C::record(value) != before ||
        Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(oracle_controls);
DO_TEST(dimensioned_values);
DO_TEST(exact_signed_support_closure);
DO_TEST(ownership_and_exchange);
DO_TEST(constraints_and_profile_conversion);
DO_TEST(descriptor_admission_and_congruences);
DO_TEST(dimensions_and_exports);
DO_TEST(ordinary_classification);
DO_TEST(set_relations_and_hashes);
DO_TEST(linear_constraint_relations);
DO_TEST(congruence_relations);
DO_TEST(generator_relations);
DO_TEST(affine_queries);
DO_TEST(dimension_rejection);
DO_TEST(integral_profiles);
DO_TEST(native_profiles);
DO_TEST(additional_profile_queries);
DO_TEST(combined_graph_disjointness);
DO_TEST(native_combined_graph_disjointness);
DO_TEST(disjointness_workspace_failures);
DO_TEST(boundedness_from_finite_constraint_graphs);
DO_TEST(boundedness_with_native_exponent_limits);
DO_TEST(boundedness_workspace_failures);
END_MAIN
