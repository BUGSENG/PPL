/* Box geometric relations and set operations against exact independent
models. Copyright (C) 2001-2010 Roberto Bagnara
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

#include "ppl-config.h"
#include "Init_defs.hh"
#include "boxsetoracle.hh"
#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace Parma_Polyhedra_Library;

namespace {

using namespace Box_Set_Oracle;
/*!
  \brief Compare box set operations and relations with independent exact
    models.
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000978
  @verifies PPL-SPEC-000979
*/
using IBox = Box<Integer_Interval>;

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
*/
Linear_Expression
expression(const std::vector<int>& a, int constant) {
  Linear_Expression e(constant);
  for (std::size_t i = 0; i < a.size(); ++i) {
    if (a[i]) {
      e += a[i] * Variable(i);
    }
  }
  e.set_space_dimension(a.size());
  return e;
}

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
*/
std::vector<std::vector<int>>
coefficients(unsigned dimension) {
  if (dimension == 0) {
    return {{}};
  }
  std::vector<std::vector<int>> result;
  if (dimension == 1) {
    for (int a : {-2, -1, 0, 1, 2}) {
      result.push_back({a});
    }
  } else {
    for (int a : {-2, -1, 0, 1, 2}) {
      for (int b : {-2, -1, 0, 1, 2}) {
        result.push_back({a, b});
      }
    }
  }
  return result;
}

/*! @verifies PPL-SPEC-000973 Checks full constraint assertions with exact
 * affine ranges and endpoint-attainment models. */
template <typename I>
bool
constraint_relations_profile(bool closed) {
  for (unsigned dimension : {0U, 1U, 2U}) {
    for (const auto& m : products(dimension, closed)) {
      for (bool classified : {false, true}) {
        for (const auto& a : coefficients(dimension)) {
          for (int b : {-2, -1, 0, 1, 2}) {
            const auto e = expression(a, b);
            const std::array<Constraint, 3> constraints{
              {e == 0, e >= 0, e > 0}};
            for (unsigned k = 0; k < constraints.size(); ++k) {
              auto value = box<I>(m, classified);
              if (value.relation_with(constraints[k]) !=
                    constraint_relation(m, a, b, k) ||
                  !matches(value, m)) {
                std::cerr << "constraint relation mismatch: dimension "
                          << dimension << ", kind " << k << ", constant " << b
                          << '\n';
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Compare box set operations and relations with independent exact
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000973
*/
bool
constraint_relations() {
  return constraint_relations_profile<Rational_Interval>(false) &&
         constraint_relations_profile<Integer_Interval>(true);
}

/*! @verifies PPL-SPEC-000974 Checks exact lattice witnesses and singleton
 * saturation, without a coefficient-sized affine-range oracle. */
template <typename I>
bool
congruence_relations_profile(bool closed) {
  for (unsigned dimension : {0U, 1U, 2U}) {
    for (const auto& m : products(dimension, closed)) {
      for (bool classified : {false, true}) {
        for (const auto& a : coefficients(dimension)) {
          for (int b : {-2, -1, 0, 1, 2}) {
            for (unsigned modulus : {0U, 1U, 2U, 3U}) {
              const Congruence cg = (expression(a, b) %= 0) / modulus;
              auto value = box<I>(m, classified);
              if (value.relation_with(cg) !=
                    congruence_relation(m, a, b, modulus) ||
                  !matches(value, m)) {
                std::cerr << "congruence relation mismatch: dimension "
                          << dimension << ", modulus " << modulus
                          << ", constant " << b << '\n';
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Compare box set operations and relations with independent exact
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000974
*/
bool
congruence_relations() {
  return congruence_relations_profile<Rational_Interval>(false) &&
         congruence_relations_profile<Integer_Interval>(true);
}

/*! @verifies PPL-SPEC-000973
    @verifies PPL-SPEC-000974 Checks affine ranges and eligible lattice points
   beyond the configured coefficient range. */
bool
large_affine_ranges() {
  mpz_class magnitude;
#ifdef PPL_GMP_INTEGERS
  magnitude = 1;
  magnitude <<= 100;
#else
  assign_r(magnitude, std::numeric_limits<Coefficient>::max(),
           ROUND_NOT_NEEDED);
#endif
  Coefficient constant;
  assign_r(constant, magnitude, ROUND_NOT_NEEDED);
  for (int sign : {-1, 1}) {
    for (bool open : {false, true}) {
      Axis axis = bounded(0, 4, open, false);
      axis.lower += sign * mpq_class(magnitude);
      axis.upper += sign * mpq_class(magnitude);
      const Product source{{axis}, false};
      Product shifted = source;
      shifted.axes[0].lower += mpq_class(magnitude);
      shifted.axes[0].upper += mpq_class(magnitude);
      const Linear_Expression e = Variable(0) + constant;
      const std::array<Constraint, 3> constraints{{e == 0, e >= 0, e > 0}};
      for (unsigned kind = 0; kind < 3; ++kind) {
        auto value = box<Rational_Interval>(source);
        if (value.relation_with(constraints[kind]) !=
              constraint_relation(shifted, {1}, 0, kind) ||
            !matches(value, source)) {
          return false;
        }
      }
      for (unsigned modulus : {2U, 3U, 127U}) {
        const Congruence cg = (e %= 0) / modulus;
        auto value = box<Rational_Interval>(source);
        if (value.relation_with(cg) !=
              congruence_relation(shifted, {1}, 0, modulus) ||
            !matches(value, source)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000975
*/
bool
subsumes_point(const Product& m, const std::vector<mpq_class>& point,
               bool closure) {
  if (empty(m)) {
    return false;
  }
  for (std::size_t i = 0; i < m.axes.size(); ++i) {
    Axis a = m.axes[i];
    if (closure) {
      a.lower_open = false;
      a.upper_open = false;
    }
    if (!member(a, point[i])) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000975
*/
bool
subsumes_direction(const Product& m, const std::vector<int>& direction,
                   bool full_line) {
  if (empty(m)) {
    return false;
  }
  for (std::size_t i = 0; i < m.axes.size(); ++i) {
    if (direction[i]) {
      if (full_line &&
          (!m.axes[i].lower_infinite || !m.axes[i].upper_infinite)) {
        return false;
      }
      if (!full_line && ((direction[i] > 0 && !m.axes[i].upper_infinite) ||
                         (direction[i] < 0 && !m.axes[i].lower_infinite))) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000975 Checks rational point/closure membership,
 * omitted zero coordinates and complete recession directions. */
template <typename I>
bool
generator_relations_profile(bool closed) {
  for (unsigned dimension : {0U, 1U, 2U}) {
    for (const auto& m : products(dimension, closed)) {
      for (bool classified : {false, true}) {
        for (unsigned supplied = 0; supplied <= dimension; ++supplied) {
          const int count = supplied == 0 ? 1 : supplied == 1 ? 5 : 25;
          for (int code = 0; code < count; ++code) {
            for (bool closure : {false, true}) {
              std::vector<int> a(supplied);
              int digits = code;
              for (auto& v : a) {
                v = digits % 5 - 2;
                digits /= 5;
              }
              std::vector<mpq_class> point_value(dimension, 0);
              for (unsigned n = 0; n < supplied; ++n) {
                point_value[n] = rational(a[n], 2);
              }
              const auto e = expression(a, 0);
              const Generator g = closure ? closure_point(e, 2) : point(e, 2),
                              snapshot = g;
              auto value = box<I>(m, classified);
              const auto wanted = subsumes_point(m, point_value, closure)
                                    ? Poly_Gen_Relation::subsumes()
                                    : Poly_Gen_Relation::nothing();
              if (value.relation_with(g) != wanted || g != snapshot ||
                  !matches(value, m)) {
                std::cerr << "point relation: dimension " << dimension
                          << ", supplied " << supplied << ", code " << code
                          << ", closure " << closure << ", expected "
                          << wanted.get_flags() << ", actual "
                          << value.relation_with(g).get_flags() << '\n';
                for (const auto& axis : m.axes) {
                  std::cerr << axis.lower_infinite << ' ' << axis.lower << ' '
                            << axis.lower_open << " / " << axis.upper_infinite
                            << ' ' << axis.upper << ' ' << axis.upper_open << '\n';
                }
                return false;
              }
            }
          }
        }
        if (dimension) {
          for (int a : {-1, 0, 1}) {
            for (int b : {-1, 0, 1}) {
              if ((dimension == 1 && b != 0) || (a == 0 && b == 0)) {
                continue;
              }
              const std::vector<int> direction =
                dimension == 1 ? std::vector<int>{a} : std::vector<int>{a, b};
              const auto e = expression(direction, 0);
              for (bool full_line : {false, true}) {
                const Generator g = full_line ? line(e) : ray(e),
                                snapshot = g;
                auto value = box<I>(m, classified);
                const auto wanted =
                  subsumes_direction(m, direction, full_line)
                    ? Poly_Gen_Relation::subsumes()
                    : Poly_Gen_Relation::nothing();
                if (value.relation_with(g) != wanted || g != snapshot ||
                    !matches(value, m)) {
                  std::cerr << "direction relation: dimension " << dimension
                            << ", coefficients " << a << ' ' << b << ", line "
                            << full_line << '\n';
                  return false;
                }
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Compare box set operations and relations with independent exact
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000975
*/
bool
generator_relations() {
  return generator_relations_profile<Rational_Interval>(false) &&
         generator_relations_profile<Integer_Interval>(true);
}

/*! @verifies PPL-SPEC-000976
    @verifies PPL-SPEC-000977
    @verifies PPL-SPEC-000978
    @verifies PPL-SPEC-000979
    @verifies PPL-SPEC-000980 Uses whole-space Cartesian cells to decide exact
   union and difference projections independently of box algorithms. */
template <typename I>
bool
set_operation_matrix(bool closed) {
  for (unsigned dimension : {0U, 1U, 2U, 3U}) {
    const auto corpus = products(dimension, closed);
    for (std::size_t p = 0; p < corpus.size(); ++p) {
      for (std::size_t q = 0; q < corpus.size(); ++q) {
        const Product &a = corpus[p], &b = corpus[q];
        const Product meet = intersect(a, b), join = hull(a, b);
        const bool exact = exact_union(a, b, join);
        const Product difference = difference_hull(a, b, closed);
        for (bool left_classified : {false, true}) {
          for (bool right_classified : {false, true}) {
            auto donor = box<I>(b, right_classified);
            auto x = box<I>(a, left_classified);
            x.intersection_assign(donor);
            if (!matches(x, meet) || !matches(donor, b)) {
              std::cerr << "intersection " << closed << ' ' << dimension
                        << ' ' << p << ' ' << q << '\n';
              return false;
            }
            x = box<I>(a, left_classified);
            x.upper_bound_assign(donor);
            if (!matches(x, join) || !matches(donor, b)) {
              std::cerr << "upper bound " << closed << ' ' << dimension << ' '
                        << p << ' ' << q << '\n';
              return false;
            }
            x = box<I>(a, left_classified);
            const bool success = x.upper_bound_assign_if_exact(donor);
            if (success != exact || !matches(x, success ? join : a) ||
                !matches(donor, b)) {
              std::cerr << "exact upper bound " << closed << ' ' << dimension
                        << ' ' << p << ' ' << q << '\n';
              return false;
            }
            x = box<I>(a, left_classified);
            x.difference_assign(donor);
            if (!matches(x, difference) || !matches(donor, b)) {
              std::cerr << "difference " << closed << ' ' << dimension << ' '
                        << p << ' ' << q << '\n';
              return false;
            }
            x = box<I>(a, left_classified);
            const bool relevant = x.simplify_using_context_assign(donor);
            const Product after = observe(x);
            if (!x.OK() || !context_obligations(a, b, after) ||
                (!relevant && !empty(meet)) || !matches(donor, b)) {
              std::cerr << "context " << closed << ' ' << dimension << ' '
                        << p << ' ' << q << '\n';
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Compare box set operations and relations with independent exact
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000978
  @verifies PPL-SPEC-000979
*/
bool
rational_set_operations() {
  return set_operation_matrix<Rational_Interval>(false);
}

/*!
  \brief Compare box set operations and relations with independent exact
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000978
  @verifies PPL-SPEC-000979
*/
bool
closed_set_operations() {
  return set_operation_matrix<Integer_Interval>(true);
}

/*! @verifies PPL-SPEC-000976
    @verifies PPL-SPEC-000977
    @verifies PPL-SPEC-000978
    @verifies PPL-SPEC-000979
    @verifies PPL-SPEC-000980 Checks identical owners against entry-value
   meanings, with both cache classifications. */
bool
self_operations() {
  for (unsigned dimension : {0U, 1U, 2U, 3U}) {
    for (const auto& m : products(dimension)) {
      for (bool classified : {false, true}) {
        auto x = box<Rational_Interval>(m, classified);
        x.intersection_assign(x);
        if (!matches(x, m)) {
          return false;
        }
        x = box<Rational_Interval>(m, classified);
        x.upper_bound_assign(x);
        if (!matches(x, m)) {
          return false;
        }
        x = box<Rational_Interval>(m, classified);
        if (!x.upper_bound_assign_if_exact(x) || !matches(x, m)) {
          return false;
        }
        x = box<Rational_Interval>(m, classified);
        x.difference_assign(x);
        if (!x.is_empty() || x.space_dimension() != dimension) {
          return false;
        }
        x = box<Rational_Interval>(m, classified);
        const bool relevant = x.simplify_using_context_assign(x);
        if (!x.OK() || !context_obligations(m, m, observe(x)) ||
            (!relevant && !empty(m))) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000980 Checks safe retention of an empty receiver when
 * the closed native endpoint range has no representable nonempty complement.
 */
bool
bounded_closed_context() {
  using Native_Interval = Interval<signed char, Integer_Interval_Info>;
  Native_Interval full;
  full.build(
    i_constraint(GREATER_OR_EQUAL, std::numeric_limits<signed char>::min()),
    i_constraint(LESS_OR_EQUAL, std::numeric_limits<signed char>::max()));
  Box<Native_Interval> context(1), value(1, EMPTY);
  const Variable x(0);
  context.set_interval(x, full);
  if (value.simplify_using_context_assign(context) || !value.OK() ||
      !value.is_empty() || value.space_dimension() != 1) {
    return false;
  }
  return !context.is_empty() &&
         context.get_interval(x).lower() ==
           std::numeric_limits<signed char>::min() &&
         context.get_interval(x).upper() ==
           std::numeric_limits<signed char>::max();
}

/*! @verifies PPL-SPEC-000973
    @verifies PPL-SPEC-000974
    @verifies PPL-SPEC-000975
    @verifies PPL-SPEC-000976
    @verifies PPL-SPEC-000977
    @verifies PPL-SPEC-000978
    @verifies PPL-SPEC-000979
    @verifies PPL-SPEC-000980 Checks descriptor/binary dimension rejection and
   mathematical input preservation. */
bool
dimension_rejections() {
  const Product m{{bounded(-1, 1), ray(0, true)}, false};
  const Constraint c = Variable(2) >= 0;
  const Congruence cg = (Variable(2) %= 0) / 2;
  const Generator g = point(Variable(2), 2);
  for (bool force_empty : {false, true}) {
    for (unsigned kind = 0; kind < 3; ++kind) {
      Product n = m;
      n.forced_empty = force_empty;
      auto value = box<Rational_Interval>(n);
      bool caught = false;
      try {
        if (kind == 0) {
          (void)value.relation_with(c);
        } else if (kind == 1) {
          (void)value.relation_with(cg);
        } else {
          (void)value.relation_with(g);
        }
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !matches(value, n)) {
        return false;
      }
    }
  }
  for (bool force_empty : {false, true}) {
    for (unsigned method = 0; method < 5; ++method) {
      Product n = m;
      n.forced_empty = force_empty;
      auto value = box<Rational_Interval>(n);
      const Rational_Box donor(3);
      bool caught = false;
      try {
        switch (method) {
        case 0:
          value.intersection_assign(donor);
          break;
        case 1:
          value.upper_bound_assign(donor);
          break;
        case 2:
          (void)value.upper_bound_assign_if_exact(donor);
          break;
        case 3:
          value.difference_assign(donor);
          break;
        default:
          (void)value.simplify_using_context_assign(donor);
        }
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !matches(value, n) || donor.space_dimension() != 3 ||
          !donor.is_universe()) {
        return false;
      }
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the boxsetoperationsspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000978
  @verifies PPL-SPEC-000979
*/
int
main() {
  Init lifetime;

  struct Group {
    const char* name;
    bool (*run)();
  };

  const std::array<Group, 9> groups{
    {{"constraints", constraint_relations},
     {"congruences", congruence_relations},
     {"large affine ranges", large_affine_ranges},
     {"generators", generator_relations},
     {"rational sets", rational_set_operations},
     {"closed sets", closed_set_operations},
     {"self", self_operations},
     {"bounded context", bounded_closed_context},
     {"dimensions", dimension_rejections}}};
  for (const auto& g : groups) {
    if (!g.run()) {
      std::cerr << "box set operation group failed: " << g.name << '\n';
      return 1;
    }
  }
  std::cout << "PASS box geometric/set contracts: " << groups.size()
            << " groups\n";
}
