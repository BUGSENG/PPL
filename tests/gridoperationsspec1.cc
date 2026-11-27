/* Mathematical operation checks for rational grids.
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

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_GRID_OPERATIONS_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
using namespace Parma_Polyhedra_Library;
#include "gridinsertionoracle.hh"
#include <cstdio>
#include <map>
#include <string>
using namespace Parma_Polyhedra_Library;

namespace {

namespace R = Grid_Relation_Oracle;
namespace V = Grid_Value_Oracle;
namespace O = Grid_Insertion_Oracle;
/*!
  @verifies PPL-SPEC-001305
*/
using Q = mpq_class;
/*!
  @verifies PPL-SPEC-001305
*/
using Z = mpz_class;
/*!
  @verifies PPL-SPEC-001281
  @verifies PPL-SPEC-001282
  @verifies PPL-SPEC-001283
  @verifies PPL-SPEC-001284
  @verifies PPL-SPEC-001285
  @verifies PPL-SPEC-001289
  @verifies PPL-SPEC-001290
  @verifies PPL-SPEC-001291
  @verifies PPL-SPEC-001292
  @verifies PPL-SPEC-001305
*/
using F = R::Factor;
/*!
  @verifies PPL-SPEC-001305
*/
using P = R::Product;
/*!
  @verifies PPL-SPEC-001305
*/
using Oracle_Matrix = std::vector<std::vector<Q>>;
/*!
  @verifies PPL-SPEC-001305
*/
using Vector = std::vector<Q>;
using R::small_coefficients;
/* @verifies PPL-SPEC-001286
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001293
   @verifies PPL-SPEC-001294
   @verifies PPL-SPEC-001295
   @verifies PPL-SPEC-001296
   @verifies PPL-SPEC-001298
   @verifies PPL-SPEC-001299
   @verifies PPL-SPEC-001300 */
const int positive_step = small_coefficients ? 2 : 3;
/* @verifies PPL-SPEC-001286
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001293
   @verifies PPL-SPEC-001294
   @verifies PPL-SPEC-001295
   @verifies PPL-SPEC-001296
   @verifies PPL-SPEC-001298
   @verifies PPL-SPEC-001299
   @verifies PPL-SPEC-001300 */
const int other_step = small_coefficients ? 1 : 2;
/* @verifies PPL-SPEC-001281
   @verifies PPL-SPEC-001282
   @verifies PPL-SPEC-001283
   @verifies PPL-SPEC-001284
   @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001305 */
std::map<std::string, std::pair<unsigned, unsigned>> totals;

/*!
  @verifies PPL-SPEC-001305
*/
void
record(const char* group, bool ok) {
  auto& t = totals[group];
  if (ok) {
    ++t.first;
  } else {
    ++t.second;
    if (t.second <= 4) {
      std::fprintf(stderr, "FAIL %s case%u\n", group, t.first + t.second);
    }
  }
}

/*!
  @verifies PPL-SPEC-001305
*/
Z
integer(const Q& q) {
  if (q.get_den() != 1) {
    throw std::logic_error("noninteger oracle");
  }
  return q.get_num();
}

/*!
  @verifies PPL-SPEC-001281
  @verifies PPL-SPEC-001282
  @verifies PPL-SPEC-001283
  @verifies PPL-SPEC-001284
  @verifies PPL-SPEC-001285
  @verifies PPL-SPEC-001305
*/
F
intersect(F a, F b) {
  if (a.kind == 'E' || b.kind == 'E') {
    return {'E', 0, 0};
  }
  if (a.kind == 'R') {
    return b;
  }
  if (b.kind == 'R') {
    return a;
  }
  if (a.kind == 'P') {
    return R::member(b, a.p) ? a : F{'E', 0, 0};
  }
  if (b.kind == 'P') {
    return R::member(a, b.p) ? b : F{'E', 0, 0};
  }
  Z d = 1;
  for (const Q& q : {a.p, a.h, b.p, b.h}) {
    mpz_lcm(d.get_mpz_t(), d.get_mpz_t(), q.get_den_mpz_t());
  }
  Z aa = integer(a.h * d), bb = integer(b.h * d),
    c = integer((b.p - a.p) * d), g, u, v;
  mpz_gcdext(g.get_mpz_t(), u.get_mpz_t(), v.get_mpz_t(), aa.get_mpz_t(),
             bb.get_mpz_t());
  if (c % g != 0) {
    return {'E', 0, 0};
  }
  const Z step = bb / g;
  Z k = (c / g) * u % step;
  if (k < 0) {
    k += step;
  }
  Q h(aa * (bb / g), d);
  h.canonicalize();
  return {'Z', a.p + a.h * k, h};
}

/*!
  @verifies PPL-SPEC-001281
  @verifies PPL-SPEC-001282
  @verifies PPL-SPEC-001283
  @verifies PPL-SPEC-001284
  @verifies PPL-SPEC-001285
*/
P
intersect(P a, P b) {
  return {intersect(a.first, b.first), intersect(a.second, b.second)};
}

/*!
  @verifies PPL-SPEC-001281
  @verifies PPL-SPEC-001282
  @verifies PPL-SPEC-001283
  @verifies PPL-SPEC-001284
  @verifies PPL-SPEC-001285
*/
F
difference(F a, F b) {
  if (a.kind == 'E' || R::contains(b, a)) {
    return {'E', 0, 0};
  }
  if (!R::intersects(a, b)) {
    return a;
  }
  if (a.kind == 'Z' && b.kind == 'Z') {
    F meet = intersect(a, b);
    if (meet.h == 2 * a.h) {
      return {'Z', R::member(b, a.p) ? a.p + a.h : a.p, 2 * a.h};
    }
  }
  return a;
}

/*!
  @verifies PPL-SPEC-001281
  @verifies PPL-SPEC-001282
  @verifies PPL-SPEC-001283
  @verifies PPL-SPEC-001284
  @verifies PPL-SPEC-001285
*/
P
difference(P a, P b) {
  if (R::empty(a) || R::contains(b, a)) {
    return {{'E', 0, 0}, {'R', 0, 0}};
  }
  if (R::empty(b)) {
    return a;
  }
  if (R::contains(b.first, a.first)) {
    return {a.first, difference(a.second, b.second)};
  }
  if (R::contains(b.second, a.second)) {
    return {difference(a.first, b.first), a.second};
  }
  return a;
}

/*!
  @verifies PPL-SPEC-001281
  @verifies PPL-SPEC-001282
  @verifies PPL-SPEC-001283
  @verifies PPL-SPEC-001284
  @verifies PPL-SPEC-001285
*/
bool
same_group(F a, F b) {
  return a.kind == b.kind && (a.kind != 'Z' || a.h == b.h);
}

/*!
  @verifies PPL-SPEC-001281
  @verifies PPL-SPEC-001282
  @verifies PPL-SPEC-001283
  @verifies PPL-SPEC-001284
  @verifies PPL-SPEC-001285
*/
bool
twice_translation_in_group(F a, F b) {
  return a.kind == 'R' ||
         (a.kind == 'P' ? a.p == b.p : R::integral(2 * (b.p - a.p) / a.h));
}

/*!
  @verifies PPL-SPEC-001281
  @verifies PPL-SPEC-001282
  @verifies PPL-SPEC-001283
  @verifies PPL-SPEC-001284
  @verifies PPL-SPEC-001285
*/
bool
exact_union(P a, P b) {
  return R::contains(a, b) || R::contains(b, a) ||
         (same_group(a.first, b.first) && same_group(a.second, b.second) &&
          twice_translation_in_group(a.first, b.first) &&
          twice_translation_in_group(a.second, b.second));
}

/*!
  @verifies PPL-SPEC-001281
  @verifies PPL-SPEC-001282
  @verifies PPL-SPEC-001283
  @verifies PPL-SPEC-001284
  @verifies PPL-SPEC-001285
*/
Grid
joined(P a, P b, bool coupled) {
  Grid_Generator_System gs(dimension_type(2));
  if (!R::empty(a)) {
    for (const auto& row : R::generators(a, coupled)) {
      gs.insert(row);
    }
  }
  if (!R::empty(b)) {
    for (const auto& row : R::generators(b, coupled)) {
      gs.insert(row);
    }
  }
  return Grid(gs);
}

/*!
  @verifies PPL-SPEC-001281
  @verifies PPL-SPEC-001282
  @verifies PPL-SPEC-001283
  @verifies PPL-SPEC-001284
  @verifies PPL-SPEC-001285
*/
Grid
expected(P p, bool coupled) {
  return Grid(R::congruences(p, coupled));
}

/*!
  @verifies PPL-SPEC-001305
*/
Grid_Generator
vector_generator(const Vector& q, char kind) {
  Z d = 1;
  for (const auto& v : q) {
    mpz_lcm(d.get_mpz_t(), d.get_mpz_t(), v.get_den_mpz_t());
  }
  Linear_Expression e;
  e.set_space_dimension(q.size());
  for (unsigned i = 0; i < q.size(); ++i) {
    e += R::coefficient(integer(q[i] * d)) * Variable(i);
  }
  return kind == 'P'   ? grid_point(e, R::coefficient(d))
         : kind == 'Q' ? parameter(e, R::coefficient(d))
                       : grid_line(e);
}

/*!
  @verifies PPL-SPEC-001305
*/
Grid
transformed(P p, bool coupled, const Oracle_Matrix& a, const Vector& offset) {
  if (R::empty(p)) {
    return Grid(a.size(), EMPTY);
  }
  Grid_Generator_System gs(dimension_type(a.size()));
  const auto source = R::generators(p, coupled);
  for (const auto& g : source) {
    Vector out(a.size(), Q(0));
    const bool point = g.is_point();
    const Q divisor = g.is_line() ? Q(1) : V::rational(g.divisor());
    for (unsigned i = 0; i < a.size(); ++i) {
      if (point) {
        out[i] = offset[i];
      }
      for (unsigned j = 0; j < 2; ++j) {
        out[i] += a[i][j] * V::rational(g.coefficient(Variable(j))) / divisor;
      }
    }
    bool zero = true;
    for (const auto& q : out) {
      zero = zero && q == 0;
    }
    if (point || !zero) {
      gs.insert(vector_generator(out, point              ? 'P'
                                      : g.is_parameter() ? 'Q'
                                                         : 'L'));
    }
  }
  return Grid(gs);
}

/* @verifies PPL-SPEC-001286
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001293
   @verifies PPL-SPEC-001294
   @verifies PPL-SPEC-001295
   @verifies PPL-SPEC-001296
   @verifies PPL-SPEC-001298
   @verifies PPL-SPEC-001299
   @verifies PPL-SPEC-001300 */
Oracle_Matrix
identity(unsigned n = 2) {
  Oracle_Matrix m(n, Vector(2));
  for (unsigned i = 0; i < std::min(n, 2U); ++i) {
    m[i][i] = 1;
  }
  return m;
}

/*!
  @verifies PPL-SPEC-001286
  @verifies PPL-SPEC-001287
  @verifies PPL-SPEC-001288
  @verifies PPL-SPEC-001289
  @verifies PPL-SPEC-001290
  @verifies PPL-SPEC-001293
  @verifies PPL-SPEC-001294
  @verifies PPL-SPEC-001295
  @verifies PPL-SPEC-001296
  @verifies PPL-SPEC-001298
  @verifies PPL-SPEC-001299
  @verifies PPL-SPEC-001300
*/
Grid
substituted(P p, bool coupled, unsigned var, const Vector& coefficients,
            Q constant, Q denominator) {
  Congruence_System out(2);
  const auto input = R::congruences(p, coupled);
  for (const auto& row : input) {
    Linear_Expression e;
    e.set_space_dimension(2);
    const Coefficient av = row.coefficient(Variable(var));
    // Inputs use integral affine numerators and integral denominators.
    e += av * R::coefficient(integer(constant));
    e += R::coefficient(integer(denominator)) * row.inhomogeneous_term();
    for (unsigned j = 0; j < 2; ++j) {
      e += (av * R::coefficient(integer(coefficients[j])) +
            (j == var ? Coefficient(0)
                      : R::coefficient(integer(denominator)) *
                          row.coefficient(Variable(j)))) *
           Variable(j);
    }
    out.insert((e %= 0) / (R::coefficient(integer(
                             denominator < 0 ? -denominator : denominator)) *
                           row.modulus()));
  }
  return Grid(out);
}

/*! Rational CRT, subgroup indices and independent generator hulls.
 * @verifies PPL-SPEC-001281
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 * @verifies PPL-SPEC-001284
 * @verifies PPL-SPEC-001285
 */
void
set_operations() {
  const auto ps = R::products();
  for (auto a : ps) {
    for (auto b : ps) {
      for (bool coupled : {false, true}) {
        for (unsigned history = 0; history < 6; ++history) {
          Grid x = R::value(a, coupled, history),
               y = R::value(b, coupled, (history + 2) % 6);
          const Grid oldx = x, oldy = y;
          Grid result = x;
          result.intersection_assign(y);
          record("intersection",
                 result == expected(intersect(a, b), coupled));
          result = x;
          result.upper_bound_assign(y);
          const auto join = joined(a, b, coupled);
          record("hull", result == join);
          result = x;
          const bool exact = result.upper_bound_assign_if_exact(y);
          const bool wanted = exact_union(a, b);
          record("exact-hull",
                 exact == wanted && result == (exact ? join : oldx));
          result = x;
          result.difference_assign(y);
          const auto diff_expected = expected(difference(a, b), coupled);
          const bool diff_ok = result == diff_expected;
          if (!diff_ok && totals["difference"].second < 4) {
            std::cerr << "Difference: a=(" << a.first.p << "," << a.first.h
                      << ";" << a.second.p << "," << a.second.h << ") b=("
                      << b.first.p << "," << b.first.h << ";" << b.second.p
                      << "," << b.second.h << ") coupled " << coupled
                      << " history " << history << "\n";
            result.ascii_dump(std::cerr);
            diff_expected.ascii_dump(std::cerr);
          }
          record("difference", diff_ok);
          result = x;
          const bool nonempty = result.simplify_using_context_assign(y);
          Grid meet = result;
          meet.intersection_assign(y);
          record("context", meet == expected(intersect(a, b), coupled) &&
                              (nonempty || !R::intersects(a, b)));
          record("operand-preservation", x == oldx && y == oldy);
        }
      }
    }
  }
}

/*! Independent rational matrices, inverse congruence substitution and
 * projections.
 * @verifies PPL-SPEC-001286
 * @verifies PPL-SPEC-001287
 * @verifies PPL-SPEC-001288
 * @verifies PPL-SPEC-001289
 * @verifies PPL-SPEC-001290
 * @verifies PPL-SPEC-001293
 * @verifies PPL-SPEC-001294
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 * @verifies PPL-SPEC-001300
 */
void
affine_and_coordinates() {
  for (auto p : R::products()) {
    for (bool coupled : {false, true}) {
      for (unsigned history = 0; history < 6; ++history) {
        const Grid original = R::value(p, coupled, history);
        for (unsigned var = 0; var < 2; ++var) {
          for (int av : {-2, 0, 1, positive_step}) {
            for (int other : {-1, 0, other_step}) {
              for (int denominator : {-positive_step, 1, 2}) {
                Vector coefficients(2);
                coefficients[var] = av;
                coefficients[1 - var] = other;
                const Q c = 1;
                Linear_Expression e =
                  av * Variable(var) + other * Variable(1 - var) + 1;
                Oracle_Matrix m = identity();
                m[var][var] = Q(av) / denominator;
                m[var][1 - var] = Q(other) / denominator;
                Vector offset(2);
                offset[var] = Q(1) / denominator;
                for (auto& row : m) {
                  for (auto& q : row) {
                    q.canonicalize();
                  }
                }
                for (auto& q : offset) {
                  q.canonicalize();
                }
                Grid result = original;
                result.affine_image(Variable(var), e, denominator);
                record("affine-image",
                       result == transformed(p, coupled, m, offset));
                result = original;
                result.affine_preimage(Variable(var), e, denominator);
                record("affine-preimage",
                       result == substituted(p, coupled, var, coefficients, c,
                                             denominator));
              }
            }
          }
        }
        for (unsigned var = 0; var < 2; ++var) {
          Oracle_Matrix m = identity();
          m[var] = Vector(2);
          Grid wanted = transformed(p, coupled, m, Vector(2));
          if (!R::empty(p)) {
            wanted.add_grid_generator(grid_line(Variable(var)));
          }
          Grid result = original;
          result.unconstrain(Variable(var));
          record("unconstrain", result == wanted);
          Variables_Set vars;
          vars.insert(Variable(var));
          result = original;
          result.unconstrain(vars);
          record("unconstrain-set", result == wanted);
          result = original;
          result.bounded_affine_image(Variable(var), Variable(1 - var) - 2,
                                      2 * Variable(1 - var) + 3, -2);
          record("bounded-image", result == wanted);
          result = original;
          result.bounded_affine_preimage(Variable(var), Variable(1 - var) - 2,
                                         2 * Variable(1 - var) + 3, -2);
          record("bounded-preimage", result == wanted);
          result = original;
          result.generalized_affine_image(Variable(var), LESS_THAN,
                                          Variable(1 - var) + 1);
          record("inequality-image", result == wanted);
          result = original;
          result.generalized_affine_preimage(Variable(var), GREATER_OR_EQUAL,
                                             Variable(1 - var) + 1);
          record("inequality-preimage", result == wanted);
        }
        for (unsigned count : {0, 1, 2}) {
          Oracle_Matrix m = identity(2 + count);
          Grid want = transformed(p, coupled, m, Vector(2 + count));
          Grid result = original;
          result.add_space_dimensions_and_project(count);
          record("zero-extension", result == want);
          if (!R::empty(p)) {
            for (unsigned j = 2; j < 2 + count; ++j) {
              want.add_grid_generator(grid_line(Variable(j)));
            }
          }
          result = original;
          result.add_space_dimensions_and_embed(count);
          record("free-extension", result == want);
        }
        for (unsigned remove = 0; remove < 2; ++remove) {
          Variables_Set vars;
          vars.insert(Variable(remove));
          Oracle_Matrix m(1, Vector(2));
          m[0][1 - remove] = 1;
          Grid result = original;
          result.remove_space_dimensions(vars);
          record("projection",
                 result == transformed(p, coupled, m, Vector(1)));
        }
        for (unsigned n : {0, 1, 2}) {
          Grid result = original;
          result.remove_higher_space_dimensions(n);
          record("prefix-projection",
                 result == transformed(p, coupled, identity(n), Vector(n)));
        }
        Partial_Function perm;
        perm.insert(0, 1);
        perm.insert(1, 0);
        Grid result = original;
        result.map_space_dimensions(perm);
        record("permutation",
               result ==
                 transformed(p, coupled, {{0, 1}, {1, 0}}, Vector(2)));
        Partial_Function project;
        project.insert(1, 0);
        result = original;
        result.map_space_dimensions(project);
        record("coordinate-map",
               result == transformed(p, coupled, {{0, 1}}, Vector(1)));
        Partial_Function none;
        result = original;
        result.map_space_dimensions(none);
        record("empty-coordinate-map",
               result == Grid(0, R::empty(p) ? EMPTY : UNIVERSE));
      }
    }
  }
}

/*! Ascending products retain current grids and obey finite token delay.
 * @verifies PPL-SPEC-001307
 * @verifies PPL-SPEC-001308
 * @verifies PPL-SPEC-001309
 */
void
widening() {
  const auto ps = R::products();
  for (auto a : ps) {
    for (auto b : ps) {
      if (R::contains(a, b)) {
        for (bool coupled : {false, true}) {
          for (unsigned history = 0; history < 6; ++history) {
            for (unsigned variant = 0; variant < 3; ++variant) {
              for (unsigned token : {0, 1}) {
                Grid result = R::value(a, coupled, history),
                     small = R::value(
                       b, coupled, (history + 1) % 6);
                const Grid old = result;
                unsigned t = token;
                if (variant == 0) {
                  result.congruence_widening_assign(small, &t);
                }
                if (variant == 1) {
                  result.generator_widening_assign(small, &t);
                }
                if (variant == 2) {
                  result.widening_assign(small, &t);
                }
                record("widening-containment",
                       result.contains(old) && t <= token &&
                         (token == 0 || result == old));
              }
            }
          }
        }
      }
    }
  }
}

/*!
  @verifies PPL-SPEC-001297
  @verifies PPL-SPEC-001301
  @verifies PPL-SPEC-001302
*/
void
append_literal(Congruence_System& out, const Congruence_System& rows,
               unsigned offset, unsigned total) {
  for (const auto& row : rows) {
    Linear_Expression e(row.inhomogeneous_term());
    e.set_space_dimension(total);
    for (dimension_type j = 0; j < rows.space_dimension(); ++j) {
      e += row.coefficient(Variable(j)) * Variable(offset + j);
    }
    out.insert((e %= 0) / row.modulus());
  }
}

/*! Literal Cartesian congruences, conditional replicas and folded
 * alternatives.
 * @verifies PPL-SPEC-001297
 * @verifies PPL-SPEC-001301
 * @verifies PPL-SPEC-001302
 */
void
dimension_combinations() {
  for (auto a : R::products()) {
    for (auto b : R::products()) {
      for (bool coupled : {false, true}) {
        for (unsigned history = 0; history < 3; ++history) {
          Grid result = R::value(a, coupled, history),
               other = R::value(b, coupled, history + 2);
          Congruence_System wanted(4);
          append_literal(wanted,
                         R::congruences(a, coupled),
                         0, 4);
          append_literal(wanted,
                         R::congruences(b, coupled),
                         2, 4);
          result.concatenate_assign(other);
          record("concatenation", result == Grid(wanted));
        }
      }
    }
  }
  for (auto a : R::products()) {
    for (bool coupled : {false, true}) {
      for (unsigned history = 0; history < 6; ++history) {
        const Grid original = R::value(a, coupled, history);
        Congruence_System cartesian(4);
        append_literal(cartesian,
                       R::congruences(a, coupled),
                       0, 4);
        append_literal(cartesian,
                       R::congruences(a, coupled),
                       2, 4);
        Grid result = original;
        result.concatenate_assign(result);
        record("self-concatenation", result == Grid(cartesian));
        for (unsigned var = 0; var < 2; ++var) {
          for (unsigned m : {0, 1, 2}) {
            Congruence_System wanted(2 + m);
            const auto source = R::congruences(a, coupled);
            append_literal(wanted, source, 0, 2 + m);
            for (const auto& row : source) {
              if (row.coefficient(Variable(var)) != 0) {
                for (unsigned added = 2; added < 2 + m; ++added) {
                  Linear_Expression e(row.inhomogeneous_term());
                  e.set_space_dimension(2 + m);
                  for (unsigned i = 0; i < 2; ++i) {
                    if (i != var) {
                      e += row.coefficient(Variable(i)) * Variable(i);
                    }
                  }
                  e += row.coefficient(Variable(var)) * Variable(added);
                  wanted.insert((e %= 0) / row.modulus());
                }
              }
            }
            result = original;
            result.expand_space_dimension(Variable(var), m);
            record("dimension-expansion", result == Grid(wanted));
          }
        }
        for (unsigned dest = 0; dest < 2; ++dest) {
          // The folded value is the least grid containing both scalar
          // projections.
          const auto left = transformed(a, coupled, {{1, 0}}, Vector(1)),
                     right = transformed(a, coupled, {{0, 1}}, Vector(1));
          Grid_Generator_System expected_rows(dimension_type(1));
          for (const auto& row : left.grid_generators()) {
            expected_rows.insert(row);
          }
          for (const auto& row : right.grid_generators()) {
            expected_rows.insert(row);
          }
          Variables_Set vars;
          vars.insert(Variable(1 - dest));
          result = original;
          result.fold_space_dimensions(vars, Variable(dest));
          record("dimension-folding", result == Grid(expected_rows));
        }
      }
    }
  }
}

/*! Exact modular images and inverse images from rational linear algebra.
 * @verifies PPL-SPEC-001289
 * @verifies PPL-SPEC-001290
 */
void
generalized_variables() {
  // Keep the affine lattice and its equality comparison within int16.
  const int step = PPL_COEFFICIENT_BITS == 16 ? 2 : positive_step;
  for (auto a : R::products()) {
    for (bool coupled : {false, true}) {
      for (unsigned history = 0; history < 3; ++history) {
        for (unsigned var = 0; var < 2; ++var) {
          for (int av : {-2, 1, step}) {
            for (int other : {0, other_step}) {
              for (int d : {-2, 1, step}) {
                for (int modulus : {-step, 0, 2}) {
                  Grid original =
                    R::value(a, coupled, history);
                  const Linear_Expression e =
                    av * Variable(var) + other * Variable(1 - var) + 1;
                  Oracle_Matrix forward = identity();
                  forward[var][var] = Q(av) / d;
                  forward[var][1 - var] = Q(other) / d;
                  Vector c(2);
                  c[var] = Q(1) / d;
                  Grid wanted = transformed(a, coupled, forward, c);
                  if (!R::empty(a) && modulus != 0) {
                    wanted.add_grid_generator(
                      parameter(modulus * Variable(var)));
                  }
                  Grid result = original;
                  result.generalized_affine_image(Variable(var), EQUAL, e, d,
                                                  modulus);
                  record("modular-variable-image", result == wanted);
                  Oracle_Matrix inverse = identity();
                  inverse[var][var] = Q(d) / av;
                  inverse[var][1 - var] = Q(-other) / av;
                  c[var] = Q(-1) / av;
                  wanted = transformed(a, coupled, inverse, c);
                  if (!R::empty(a) && modulus != 0) {
                    Vector period(2);
                    period[var] = Q(d * modulus) / av;
                    wanted.add_grid_generator(vector_generator(period, 'Q'));
                  }
                  result = original;
                  result.generalized_affine_preimage(Variable(var), EQUAL, e,
                                                     d, modulus);
                  record("modular-variable-preimage", result == wanted);
                }
              }
            }
          }
        }
      }
    }
  }
  // A source-independent right-hand side in one dimension has an exact scalar
  // congruence preimage.
  for (auto f : std::vector<F>{{'E', 0, 0},
                               {'R', 0, 0},
                               {'P', Q(1) / 2, 0},
                               {'Z', Q(1) / 2, Q(3) / 2}}) {
    for (int constant : {-2, 0, 1, positive_step}) {
      for (int d : {-positive_step, 1, 2}) {
        for (int modulus : {-2, 0, positive_step}) {
          P model{f, {'P', 0, 0}};
          Grid target = transformed(model, false, {{1, 0}}, Vector(1));
          F broaden = f;
          if (modulus != 0 && f.kind != 'E' && f.kind != 'R') {
            broaden = O::inserted(f, {{'Q', Q(modulus)}});
          }
          const bool admitted =
            f.kind != 'E' && R::member(broaden, Q(constant) / d);
          Grid expected_result(1, admitted ? UNIVERSE : EMPTY);
          target.generalized_affine_preimage(
            Variable(0), EQUAL, Linear_Expression(constant), d, modulus);
          record("constant-modular-preimage", target == expected_result);
        }
      }
    }
  }
}

/*! Integer-time hulls, exact coordinate integrality and closure identities.
 * @verifies PPL-SPEC-001303
 * @verifies PPL-SPEC-001304
 * @verifies PPL-SPEC-001306
 */
void
evolution_and_restrictions() {
  for (auto a : R::products()) {
    for (auto b : R::products()) {
      for (bool coupled : {false, true}) {
        for (unsigned history = 0; history < 3; ++history) {
          Grid result = R::value(a, coupled, history),
               other = R::value(b, coupled, history + 2);
          Grid_Generator_System wanted(dimension_type(2));
          if (!R::empty(a) && !R::empty(b)) {
            for (const auto& row : R::generators(a, coupled)) {
              wanted.insert(row);
            }
            for (const auto& row : R::generators(b, coupled)) {
              Vector v(2);
              for (unsigned i = 0; i < 2; ++i) {
                v[i] = V::rational(row.coefficient(Variable(i))) /
                       (row.is_line() ? Q(1) : V::rational(row.divisor()));
              }
              bool zero = v[0] == 0 && v[1] == 0;
              if (!zero) {
                wanted.insert(vector_generator(v, row.is_line() ? 'L' : 'Q'));
              }
            }
          }
          result.time_elapse_assign(other);
          record("integer-time-elapse", result == Grid(wanted));
        }
      }
    }
  }
  for (auto a : R::products()) {
    for (bool coupled : {false, true}) {
      for (unsigned history = 0; history < 6; ++history) {
        for (unsigned mask = 0; mask < 4; ++mask) {
          Grid result = R::value(a, coupled, history);
          const Grid original = result;
          Variables_Set vars;
          Congruence_System wanted =
            R::congruences(a, coupled);
          for (unsigned i = 0; i < 2; ++i) {
            if (mask & (1U << i)) {
              vars.insert(Variable(i));
              wanted.insert((Variable(i) %= 0) / 1);
            }
          }
          result.drop_some_non_integer_points(vars);
          record("selected-integer-restriction", result == Grid(wanted));
          if (mask == 3) {
            result = original;
            result.drop_some_non_integer_points();
            record("all-integer-restriction", result == Grid(wanted));
          }
          result = original;
          result.topological_closure_assign();
          record("topological-closure", result == original);
        }
      }
    }
  }
}

/*! Affine hulls from independently known equalities and empty sources.
 * @verifies PPL-SPEC-001312
 * @verifies PPL-SPEC-001313
 * @verifies PPL-SPEC-001314
 * @verifies PPL-SPEC-001315
 */
void
conversion_checks() {
  const Variable x(0), y(1);
  for (unsigned kind = 0; kind < 5; ++kind) {
    for (unsigned cache = 0; cache < 3; ++cache) {
      Constraint_System cs;
      cs.set_space_dimension(2);
      if (kind == 1) {
        cs.insert(2 * x == 1);
        cs.insert(y >= -1);
        cs.insert(y <= 2);
      }
      if (kind == 2) {
        cs.insert(x - y <= 1);
        cs.insert(y - x <= -1);
      }
      if (kind == 3) {
        cs.insert(x <= 0);
        cs.insert(x >= 1);
      }
      if (kind == 4) {
        cs.insert(2 * x == 1);
        cs.insert(3 * y == -2);
      }
      Constraint_System equalities;
      equalities.set_space_dimension(2);
      if (kind == 1) {
        equalities.insert(2 * x == 1);
      }
      if (kind == 2) {
        equalities.insert(x - y == 1);
      }
      if (kind == 3) {
        equalities.insert(Linear_Expression(0) == 1);
      }
      if (kind == 4) {
        equalities.insert(2 * x == 1);
        equalities.insert(3 * y == -2);
      }
      const Grid wanted(equalities);
      C_Polyhedron ph(cs);
      if (cache == 1) {
        ph.generators();
      }
      if (cache == 2) {
        ph.minimized_constraints();
      }
      record("polyhedron-conversion", Grid(ph, ANY_COMPLEXITY) == wanted);
      BD_Shape<mpq_class> bd(cs);
      if (cache == 1) {
        bd.minimized_constraints();
      }
      record("bd-conversion", Grid(bd) == wanted);
      Octagonal_Shape<mpq_class> oct(cs);
      if (cache == 1) {
        oct.minimized_constraints();
      }
      record("octagonal-conversion", Grid(oct) == wanted);
      Rational_Box box(ph);
      Constraint_System box_eq;
      box_eq.set_space_dimension(2);
      if (kind == 1) {
        box_eq.insert(2 * x == 1);
      }
      if (kind == 3) {
        box_eq.insert(Linear_Expression(0) == 1);
      }
      if (kind == 4) {
        box_eq.insert(2 * x == 1);
        box_eq.insert(3 * y == -2);
      }
      record("box-conversion", Grid(box) == Grid(box_eq));
    }
  }
  for (unsigned n : {0, 1, 3}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      const Grid expected_result(n, kind);
      record("zero-empty-conversions",
             Grid(C_Polyhedron(n, kind)) == expected_result &&
               Grid(BD_Shape<mpq_class>(n, kind)) == expected_result &&
               Grid(Octagonal_Shape<mpq_class>(n, kind)) == expected_result &&
               Grid(Rational_Box(n, kind)) == expected_result);
    }
  }
}

/*! Integer residues and range intersections of rational cosets.
 * @verifies PPL-SPEC-001305
 */
void
wrapping_controls() {
  if constexpr (small_coefficients) {
    // Even BITS_8 needs the frequency 256, outside signed-int8 coefficients.
    // Check the range error explicitly, plus the empty/unselected shortcuts.
    for (const auto& input : R::products()) {
      for (bool sign : {false, true}) {
        for (bool impossible : {false, true}) {
          Grid actual = transformed(input, false, {{1, 0}}, Vector(1));
          const Grid entry(actual);
          const bool empty = actual.is_empty();
          Variables_Set none;
          actual.wrap_assign(
            none, BITS_8, sign ? SIGNED_2_COMPLEMENT : UNSIGNED,
            impossible ? OVERFLOW_IMPOSSIBLE : OVERFLOW_WRAPS);
          record("integer-wrap-unselected", actual == entry);
#if defined(PPL_NATIVE_INTEGERS)
          // The empty shortcut avoids the unsupported frequency in int8.
          if (!empty) {
            continue;
          }
#endif
          bool overflow = false;
          try {
            actual.wrap_assign(Variables_Set(Variable(0)), BITS_8,
              sign ? SIGNED_2_COMPLEMENT : UNSIGNED,
              impossible ? OVERFLOW_IMPOSSIBLE : OVERFLOW_WRAPS);
          } catch (const std::overflow_error&) {
            overflow = true;
          }
          record("integer-wrap-frequency-overflow", overflow != empty);
          if (empty) {
            record("integer-wrap-empty", actual.is_empty());
          }
        }
      }
    }
    return;
  }
  // The inverse of the denominator can amplify the phase before reducing
  // it modulo the period. Keep that product in range on 16-bit builds.
  const std::vector<int> phases = PPL_COEFFICIENT_BITS == 16
    ? std::vector<int>{-15, -3, -1, 0, 1, 3, 5, 15}
    : std::vector<int>{-900, -300, -1, 0, 1, 133, 300, 900};
  for (int numerator : {1, 2, 3, 128, 256, 257, 512, 768, 1024}) {
    for (int denominator : {1, 3}) {
      for (int phase : phases) {
        for (int phase_denominator : {1, 2, 3}) {
          for (bool sign : {false, true}) {
            for (bool impossible : {false, true}) {
              F input{'Z', Q(phase) / phase_denominator,
                      Q(numerator) / denominator};
              P model{input, {'P', 0, 0}};
              Grid actual = transformed(model, false, {{1, 0}}, Vector(1));
              F integral = intersect(input, {'Z', 0, 1}), wanted = integral;
              const Z m = 256, lo = sign ? Z(-128) : Z(0),
                      hi = sign ? Z(127) : Z(255);
              if (integral.kind != 'E') {
                const Z origin = integer(integral.p),
                        period = integer(integral.h);
                if (impossible) {
                  Z first, last, lower = lo - origin, upper = hi - origin;
                  mpz_cdiv_q(first.get_mpz_t(), lower.get_mpz_t(),
                             period.get_mpz_t());
                  mpz_fdiv_q(last.get_mpz_t(), upper.get_mpz_t(),
                             period.get_mpz_t());
                  if (first > last) {
                    wanted = {'E', 0, 0};
                  } else if (first == last) {
                    wanted = {'P', Q(origin + first * period), 0};
                  }
                } else {
                  Z g;
                  mpz_gcd(g.get_mpz_t(), period.get_mpz_t(), m.get_mpz_t());
                  Z representative = origin % m;
                  if (representative < lo) {
                    representative += m;
                  } else if (representative > hi) {
                    representative -= m;
                  }
                  wanted = g == m ? F{'P', Q(representative), 0}
                                  : F{'Z', Q(representative), Q(g)};
                }
              }
              const Grid expect = transformed(P{wanted, {'P', 0, 0}}, false,
                                              {{1, 0}}, Vector(1));
              Variables_Set selected(Variable(0));
              actual.wrap_assign(
                selected, BITS_8, sign ? SIGNED_2_COMPLEMENT : UNSIGNED,
                impossible ? OVERFLOW_IMPOSSIBLE : OVERFLOW_WRAPS);
              const bool ok = actual == expect;
              const char* group = impossible ? "integer-impossible-wrap"
                                             : "integer-modular-wrap";
              if (!ok && totals[group].second < 4) {
                std::cerr << "Wrap failure h=" << input.h << " p=" << input.p
                          << " signed=" << sign
                          << " impossible=" << impossible << "\n";
              }
              record(group, ok);
            }
          }
        }
      }
    }
  }
}

/*!
  @verifies PPL-SPEC-001291
  @verifies PPL-SPEC-001292
*/
void
add_range(Congruence_System& rows, const Linear_Expression& rhs, F range) {
  if (range.kind == 'E') {
    rows.insert((Linear_Expression(0) %= 1) / 0);
    return;
  }
  if (range.kind == 'R') {
    return;
  }
  Z d = 1;
  for (const auto& q : {range.p, range.h}) {
    mpz_lcm(d.get_mpz_t(), d.get_mpz_t(), q.get_den_mpz_t());
  }
  rows.insert(
    (R::coefficient(d)* rhs %= R::coefficient(integer(range.p * d))) /
    R::coefficient(integer(range.h * d)));
}

/*! Simultaneous-expression images, inverse ranges and inequality forgetting.
 * @verifies PPL-SPEC-001291
 * @verifies PPL-SPEC-001292
 */
void
generalized_expressions() {
  const Variable x(0), y(1);
  const std::vector<Vector> lefts{
    {0, 0}, {1, 0}, {-2, 0}, {0, positive_step}, {2, -1}};
  const std::vector<Vector> rights{
    {0, 0}, {1, 0}, {1, other_step}, {0, -other_step}};
  for (auto a : R::products()) {
    for (unsigned history = 0; history < 3; ++history) {
      for (auto left : lefts) {
        for (auto right : rights) {
          for (int modulus : {-positive_step, 0, 2}) {
            const Linear_Expression lhs =
                                      R::coefficient(integer(left[0])) * x +
                                      R::coefficient(integer(left[1])) * y +
                                      1,
                                    rhs =
                                      R::coefficient(integer(right[0])) * x +
                                      R::coefficient(integer(right[1])) * y -
                                      2;
            const Grid original =
              R::value(a, false, history);
            Grid result = original, wanted(2, EMPTY);
            const bool assigned0 = left[0] != 0, assigned1 = left[1] != 0;
            if (!R::empty(a)) {
              if (!assigned0 && !assigned1) {
                Congruence_System rows =
                  R::congruences(a, false);
                rows.insert((lhs %= rhs) / modulus);
                wanted = Grid(rows);
              } else {
                const unsigned pivot = assigned0 ? 0 : 1;
                Oracle_Matrix m = identity();
                Vector offset(2);
                for (unsigned i = 0; i < 2; ++i) {
                  if (left[i] != 0) {
                    m[i] = Vector(2);
                  }
                }
                m[pivot][0] = right[0] / left[pivot];
                m[pivot][1] = right[1] / left[pivot];
                offset[pivot] = Q(-3) / left[pivot];
                wanted = transformed(a, false, m, offset);
                for (unsigned i = 0; i < 2; ++i) {
                  if (left[i] != 0 && i != pivot) {
                    Vector line(2);
                    line[i] = 1;
                    line[pivot] = -left[i] / left[pivot];
                    wanted.add_grid_generator(vector_generator(line, 'L'));
                  }
                }
                if (modulus != 0) {
                  Vector period(2);
                  period[pivot] = Q(modulus) / left[pivot];
                  wanted.add_grid_generator(vector_generator(period, 'Q'));
                }
              }
            }
            result.generalized_affine_image(lhs, EQUAL, rhs, modulus);
            record("modular-expression-image", result == wanted);
            if (!R::empty(a)) {
              Congruence_System rows(2);
              F range{'P', 1, 0};
              std::vector<Q> periods;
              for (unsigned i = 0; i < 2; ++i) {
                if (left[i] != 0) {
                  const auto f = a[i];
                  if (f.kind == 'R') {
                    range.kind = 'R';
                  } else {
                    range.p += left[i] * f.p;
                    if (f.kind == 'Z') {
                      periods.push_back(left[i] * f.h);
                    }
                  }
                }
              }
              if (range.kind != 'R') {
                range.h = O::rational_gcd(periods);
                if (modulus != 0) {
                  range.h = O::rational_gcd({range.h, Q(modulus)});
                }
                range.kind = range.h == 0 ? 'P' : 'Z';
              }
              if (!assigned0 && !assigned1) {
                rows = R::congruences(a, false);
                rows.insert((lhs %= rhs) / modulus);
              } else {
                for (unsigned i = 0; i < 2; ++i) {
                  if (left[i] == 0) {
                    const auto f = a[i];
                    if (f.kind == 'R') {
                      continue;
                    }
                    add_range(rows, Linear_Expression(Variable(i)), f);
                  }
                }
                add_range(rows, rhs, range);
              }
              wanted = Grid(rows);
            }
            result = original;
            result.generalized_affine_preimage(lhs, EQUAL, rhs, modulus);
            record("modular-expression-preimage", result == wanted);
            Oracle_Matrix forget = identity();
            for (unsigned i = 0; i < 2; ++i) {
              if (left[i] != 0) {
                forget[i] = Vector(2);
              }
            }
            wanted = transformed(a, false, forget, Vector(2));
            if (!R::empty(a)) {
              for (unsigned i = 0; i < 2; ++i) {
                if (left[i] != 0) {
                  wanted.add_grid_generator(grid_line(Variable(i)));
                }
              }
            }
            result = original;
            result.generalized_affine_image(lhs, LESS_OR_EQUAL, rhs);
            record("inequality-expression-image", result == wanted);
            result = original;
            result.generalized_affine_preimage(lhs, GREATER_THAN, rhs);
            record("inequality-expression-preimage", result == wanted);
          }
        }
      }
    }
  }
}
} // namespace

/*!
  \brief Run the gridoperationsspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001281
  @verifies PPL-SPEC-001282
  @verifies PPL-SPEC-001283
  @verifies PPL-SPEC-001284
  @verifies PPL-SPEC-001285
  @verifies PPL-SPEC-001286
  @verifies PPL-SPEC-001287
  @verifies PPL-SPEC-001288
  @verifies PPL-SPEC-001289
  @verifies PPL-SPEC-001290
  @verifies PPL-SPEC-001291
  @verifies PPL-SPEC-001292
  @verifies PPL-SPEC-001293
  @verifies PPL-SPEC-001294
  @verifies PPL-SPEC-001295
  @verifies PPL-SPEC-001296
  @verifies PPL-SPEC-001297
  @verifies PPL-SPEC-001298
  @verifies PPL-SPEC-001299
  @verifies PPL-SPEC-001300
  @verifies PPL-SPEC-001301
  @verifies PPL-SPEC-001302
  @verifies PPL-SPEC-001303
  @verifies PPL-SPEC-001304
  @verifies PPL-SPEC-001305
  @verifies PPL-SPEC-001306
  @verifies PPL-SPEC-001307
  @verifies PPL-SPEC-001308
  @verifies PPL-SPEC-001309
  @verifies PPL-SPEC-001312
  @verifies PPL-SPEC-001313
  @verifies PPL-SPEC-001314
  @verifies PPL-SPEC-001315
*/
int
main() {
#ifdef PPL_GRID_OPERATIONS_MANUAL_INITIALIZATION
  Parma_Polyhedra_Library::initialize();

  struct Finalization {
    ~Finalization() {
      Parma_Polyhedra_Library::finalize();
    }
  } finalization;
#endif
  try {
    set_operations();
    affine_and_coordinates();
    widening();
    dimension_combinations();
    generalized_variables();
    generalized_expressions();
    evolution_and_restrictions();
    conversion_checks();
    wrapping_controls();
  } catch (const std::exception& e) {
    std::fprintf(stderr, "EXCEPTION %s\n", e.what());
    return 2;
  }
  unsigned failures = 0;
  for (const auto& [name, n] : totals) {
    std::printf("%s pass%u fail%u\n", name.c_str(), n.first, n.second);
    failures += n.second;
  }
  return failures ? 1 : 0;
}
