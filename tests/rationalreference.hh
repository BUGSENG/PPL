/* Unbounded rational halfspace references for numerical-domain tests.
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

#ifndef PPL_TEST_RATIONAL_REFERENCE_HH
#define PPL_TEST_RATIONAL_REFERENCE_HH 1

#include "octagonalshapedistanceoracle.hh"
#include <ranges>
#include <numeric>

// Test-only Fourier-Motzkin references. The existing independent rational
// halfspace model supplies elimination and normalization; no PPL polyhedron
// operation or configured Coefficient arithmetic evaluates these references.
namespace Rational_Reference {

namespace C = BD_Shape_Conversion_Oracle;
using C::Halfspace;
using C::Halfspaces;

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
inline bool
contradiction(const Halfspaces& rows) {
  return std::any_of(rows.begin(), rows.end(), C::impossible);
}

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
inline Halfspaces
project(Halfspaces rows, std::vector<unsigned> variables) {
  rows = C::parallel_tighten(rows);
  while (!variables.empty() && !contradiction(rows)) {
    // Eliminate sparsely populated coordinates first. This changes only
    // the reference's cost, not the quantified set or strictness rules.
    auto cost = [&](unsigned k) {
      std::size_t positive = 0, negative = 0;
      for (const auto& h : rows) {
        positive += h.a[k] > 0;
        negative += h.a[k] < 0;
      }
      return positive * negative;
    };
    auto best = std::min_element(variables.begin(), variables.end(),
      [&](unsigned x, unsigned y) { return cost(x) < cost(y); });
    const unsigned k = *best;
    variables.erase(best);
    // An equality fixes this coordinate exactly. Substitute it before
    // Fourier-Motzkin pairing, especially for generator-weight equations.
    auto equality = rows.end();
    for (auto i = rows.begin(); i != rows.end() && equality == rows.end(); ++i) {
      if (i->strict || i->a[k] == 0) continue;
      for (auto j = std::next(i); j != rows.end(); ++j) {
        if (j->strict || i->b != -j->b) continue;
        bool opposite = true;
        for (unsigned c = 0; c < i->a.size(); ++c)
          opposite = opposite && i->a[c] == -j->a[c];
        if (opposite) { equality = i; break; }
      }
    }
    if (equality != rows.end()) {
      const Halfspace equation = *equality;
      for (auto& h : rows) {
        const mpq_class factor = h.a[k] / equation.a[k];
        for (unsigned c = 0; c < h.a.size(); ++c)
          h.a[c] -= factor * equation.a[c];
        h.b -= factor * equation.b;
      }
      rows = C::parallel_tighten(rows);
    } else {
      rows = C::parallel_tighten(C::eliminate(rows, k));
    }
  }
  return rows;
}

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001037
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001158
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
class Polyhedron {
  unsigned dimension_;
  Halfspaces rows_;
  Generator_System generators_;
  bool generator_mode_ = false;

  /*! \brief
    Require an exact match with the reference model dimension.

    \param n
    Dimension that the supplied object must have.

    \exception std::logic_error
    The supplied dimension differs from dimension_.

    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  void require_dimension(unsigned n) const {
    if (n != dimension_) {
      throw std::logic_error("Rational reference dimension mismatch.");
    }
  }

public:
  /*!
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
  */
  explicit Polyhedron(unsigned n, Degenerate_Element kind = UNIVERSE)
    : dimension_(n) {
    if (kind == EMPTY) {
      rows_.push_back({std::vector<mpq_class>(n), -1, false});
    }
  }

  /*!
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001158
  */
  explicit Polyhedron(const Constraint_System& cs)
    : dimension_(unsigned(cs.space_dimension())), rows_(C::observe(cs)) {
  }

  /*!
    @verifies PPL-SPEC-001238
  */
  explicit Polyhedron(const Generator_System& generators)
    : Polyhedron(unsigned(generators.space_dimension())) {
    generators_ = generators;
    generator_mode_ = true;
  }

  /*! \brief
    Convert the generator model to equivalent rational halfspaces.

    Use nonnegative weights for points, closure points and rays, and
    unrestricted weights for lines. Normalize the sum of point and
    closure-point weights to one and require positive total proper-point
    weight. Coordinate equations reconstruct the generated vector before
    eliminating the weights.

    \return
    Halfspaces after projecting away the auxiliary generator weights.

    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  Halfspaces generator_rows() const {
    Polyhedron expanded(dimension_);
    const unsigned n = dimension_;
    std::vector<Generator> gs(generators_.begin(), generators_.end());
    const bool has_point = std::any_of(gs.begin(), gs.end(),
      [](const Generator& g) { return g.is_point(); });
    if (!has_point) {
      expanded.rows_.push_back({std::vector<mpq_class>(n), -1, false});
      return expanded.rows_;
    }
    const unsigned m = unsigned(gs.size());
    expanded.dimension_ += m;
    Halfspace sum{std::vector<mpq_class>(expanded.dimension_), 1, false};
    Halfspace proper{std::vector<mpq_class>(expanded.dimension_), 0, true};
    for (unsigned k = 0; k < m; ++k) {
      if (!gs[k].is_line()) {
        Halfspace positive{std::vector<mpq_class>(expanded.dimension_), 0, false};
        positive.a[n + k] = -1;
        expanded.rows_.push_back(positive);
      }
      if (gs[k].is_point() || gs[k].is_closure_point()) {
        sum.a[n + k] = 1;
      }
      if (gs[k].is_point()) proper.a[n + k] = -1;
    }
    expanded.rows_.push_back(sum);
    for (auto& a : sum.a) a = -a;
    sum.b = -1;
    expanded.rows_.push_back(sum);
    expanded.rows_.push_back(proper);
    for (unsigned i = 0; i < n; ++i) {
      Halfspace coordinate{std::vector<mpq_class>(expanded.dimension_), 0, false};
      coordinate.a[i] = 1;
      for (unsigned k = 0; k < m; ++k) {
        const mpz_class divisor = gs[k].is_point() || gs[k].is_closure_point()
          ? C::integer(gs[k].divisor()) : mpz_class(1);
        mpq_class value(C::integer(gs[k].coefficient(Variable(i))), divisor);
        value.canonicalize();
        coordinate.a[n + k] = -value;
      }
      expanded.rows_.push_back(coordinate);
      for (auto& a : coordinate.a) a = -a;
      expanded.rows_.push_back(coordinate);
    }
    expanded.remove_higher_space_dimensions(n);
    return expanded.rows_;
  }

  /*! \brief
    Obtain a halfspace representation without changing this model.

    \return
    A copy of this model, converting generators to halfspaces when
    necessary.

    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  Polyhedron materialized() const {
    if (!generator_mode_) return *this;
    Polyhedron value(*this);
    value.rows_ = generator_rows();
    value.generator_mode_ = false;
    return value;
  }

  /*!
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001237
  */
  void add_generator(const Generator& g) {
    if (!generator_mode_) {
      if (!is_empty()) {
        throw std::logic_error("Reference generators require an empty seed.");
      }
      generators_.set_space_dimension(dimension_);
    }
    generators_.insert(g);
    *this = Polyhedron(generators_);
  }

  /*!
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  explicit Polyhedron(const Parma_Polyhedra_Library::Polyhedron& value)
    : Polyhedron(value.constraints()) {
  }

  /*!
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
  */
  template <typename T>
  explicit Polyhedron(const BD_Shape<T>& value)
    : dimension_(unsigned(value.space_dimension())),
      rows_(BD_Shape_Distance_Oracle::meaning(
        BD_Shape_Distance_Oracle::observe(value))) {
  }

  /*!
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  template <typename T>
  explicit Polyhedron(const Octagonal_Shape<T>& value)
    : dimension_(unsigned(value.space_dimension())),
      rows_(Octagonal_Shape_Distance_Oracle::meaning(
        Octagonal_Shape_Distance_Oracle::observe(value))) {
  }

  /*!
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001239
  */
  template <typename I>
  explicit Polyhedron(const Box<I>& value)
    : dimension_(unsigned(value.space_dimension())) {
    const auto p = Box_Refinement_Oracle::observe(value);
    if (p.forced_empty) {
      rows_.push_back({std::vector<mpq_class>(dimension_), -1, false});
      return;
    }
    for (unsigned i = 0; i < dimension_; ++i) {
      const auto& a = p.axes[i];
      if (!a.lower_infinite) {
        Halfspace h{std::vector<mpq_class>(dimension_), -a.lower,
                    a.lower_open};
        h.a[i] = -1;
        rows_.push_back(h);
      }
      if (!a.upper_infinite) {
        Halfspace h{std::vector<mpq_class>(dimension_), a.upper,
                    a.upper_open};
        h.a[i] = 1;
        rows_.push_back(h);
      }
    }
  }

  /*!
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001237
  */
  unsigned space_dimension() const { return dimension_; }

  /*! \brief
    Append a halfspace after checking its dimension.

    Materialize generator storage before extending the halfspace
    representation.

    \param h
    Rational halfspace to add.

    \exception std::logic_error
    The halfspace dimension differs from the model dimension.

    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  void add_halfspace(const Halfspace& h) {
    if (generator_mode_) *this = materialized();
    require_dimension(unsigned(h.a.size()));
    rows_.push_back(h);
  }

  /*! \brief
    Append a rational bound to the independent halfspace model.

    Materialize generator storage first. Normalize lower bounds by reversing
    signs and encode equality as two halfspaces.

    \param expression
    Linear expression on the left of the bound.

    \param relation
    Relation comparing expression with bound.

    \param bound
    Exact rational bound on the right.

    \exception std::logic_error
    The expression exceeds the model space dimension.

    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  void add_bound(const Linear_Expression& expression, Relation_Symbol relation,
                 const mpq_class& bound) {
    if (generator_mode_) *this = materialized();
    if (expression.space_dimension() > dimension_) {
      throw std::logic_error("Rational reference bound dimension.");
    }
    Halfspace h{std::vector<mpq_class>(dimension_),
                bound - C::integer(expression.inhomogeneous_term()),
                relation == LESS_THAN || relation == GREATER_THAN};
    for (unsigned i = 0; i < expression.space_dimension(); ++i) {
      h.a[i] = C::integer(expression.coefficient(Variable(i)));
    }
    if (relation == GREATER_THAN || relation == GREATER_OR_EQUAL) {
      for (auto& a : h.a) a = -a;
      h.b = -h.b;
    }
    rows_.push_back(h);
    if (relation == EQUAL) {
      for (auto& a : h.a) a = -a;
      h.b = -h.b;
      rows_.push_back(h);
    }
  }

  /*! \brief
    Compute the exact rational range of a linear objective.

    For generators, inspect point values and ray or line directions. For
    halfspaces, add an objective graph coordinate and eliminate the original
    coordinates.

    \return
    The range including emptiness, open endpoints and unbounded directions.

    \param expression
    Objective evaluated over this reference model.

    \exception std::logic_error
    The objective exceeds the model space dimension.

    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  C::Range range(const Linear_Expression& expression) const {
    if (expression.space_dimension() > dimension_) {
      throw std::logic_error("Rational reference objective dimension.");
    }
    if (generator_mode_) {
      C::Range r;
      r.empty = true;
      if (is_empty()) return r;
      bool positive_ray = false, negative_ray = false;
      for (const auto& g : generators_) {
        mpq_class value = 0;
        for (unsigned i = 0; i < expression.space_dimension(); ++i) {
          value += mpq_class(C::integer(expression.coefficient(Variable(i))))
            * C::integer(g.coefficient(Variable(i)));
        }
        if (g.is_point() || g.is_closure_point()) {
          value /= C::integer(g.divisor());
          value += C::integer(expression.inhomogeneous_term());
          if (r.empty || value < r.axis.lower) {
            r.axis.lower = value;
            r.axis.lower_open = g.is_closure_point();
          } else if (value == r.axis.lower && g.is_point()) {
            r.axis.lower_open = false;
          }
          if (r.empty || value > r.axis.upper) {
            r.axis.upper = value;
            r.axis.upper_open = g.is_closure_point();
          } else if (value == r.axis.upper && g.is_point()) {
            r.axis.upper_open = false;
          }
          r.empty = false;
        } else {
          positive_ray |= value > 0 || (g.is_line() && value < 0);
          negative_ray |= value < 0 || (g.is_line() && value > 0);
        }
      }
      r.axis.lower_infinite = negative_ray;
      r.axis.upper_infinite = positive_ray;
      return r;
    }
    std::vector<mpq_class> objective(dimension_);
    for (unsigned i = 0; i < dimension_; ++i) {
      objective[i] = i < expression.space_dimension()
        ? C::integer(expression.coefficient(Variable(i))) : mpz_class(0);
    }
    Halfspaces rows = rows_;
    for (auto& h : rows) h.a.resize(dimension_ + 1);
    Halfspace graph{std::vector<mpq_class>(dimension_ + 1), 0, false};
    for (unsigned i = 0; i < dimension_; ++i) graph.a[i] = -objective[i];
    graph.a[dimension_] = 1;
    rows.push_back(graph);
    for (auto& a : graph.a) a = -a;
    rows.push_back(graph);
    std::vector<unsigned> variables(dimension_);
    std::iota(variables.begin(), variables.end(), 0U);
    rows = project(std::move(rows), variables);
    C::Range result;
    for (const auto& h : rows) {
      if (C::impossible(h)) { result.empty = true; return result; }
      const auto& a = h.a[dimension_];
      if (a == 0) continue;
      Box_Refinement_Oracle::Axis bound;
      if (a > 0) {
        bound.upper_infinite = false;
        bound.upper = h.b / a;
        bound.upper_open = h.strict;
      } else {
        bound.lower_infinite = false;
        bound.lower = h.b / a;
        bound.lower_open = h.strict;
      }
      result.axis = Box_Refinement_Oracle::intersect(result.axis, bound);
    }
    result.empty = Box_Refinement_Oracle::empty(result.axis);
    const mpq_class offset(C::integer(expression.inhomogeneous_term()));
    if (!result.axis.lower_infinite) result.axis.lower += offset;
    if (!result.axis.upper_infinite) result.axis.upper += offset;
    return result;
  }

  /*!
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001158
  */
  template <typename Number>
  bool minimize(const Linear_Expression& expression, Number& n, Number& d,
                bool& attained) const {
    const auto r = range(expression);
    if (r.empty || r.axis.lower_infinite) return false;
    assign_r(n, r.axis.lower.get_num(), ROUND_NOT_NEEDED);
    assign_r(d, r.axis.lower.get_den(), ROUND_NOT_NEEDED);
    attained = !r.axis.lower_open;
    return true;
  }

  /*!
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001158
  */
  template <typename Number>
  bool maximize(const Linear_Expression& expression, Number& n, Number& d,
                bool& attained) const {
    const auto r = range(expression);
    if (r.empty || r.axis.upper_infinite) return false;
    assign_r(n, r.axis.upper.get_num(), ROUND_NOT_NEEDED);
    assign_r(d, r.axis.upper.get_den(), ROUND_NOT_NEEDED);
    attained = !r.axis.upper_open;
    return true;
  }

  /*!
    @verifies PPL-SPEC-001025
  */
  Rational_Box box() const {
    Box_Refinement_Oracle::Product p{
      std::vector<Box_Refinement_Oracle::Axis>(dimension_), is_empty()};
    if (!p.forced_empty) {
      for (unsigned i = 0; i < dimension_; ++i) {
        p.axes[i] = range(Variable(i)).axis;
      }
    }
    return Box_Refinement_Oracle::box(p);
  }

  /*!
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001239
  */
  Poly_Gen_Relation relation_with(const Generator& g) const {
    if (generator_mode_) return materialized().relation_with(g);
    if (!g.is_point() || g.space_dimension() > dimension_) {
      throw std::logic_error("Reference membership requires a point.");
    }
    for (const auto& h : rows_) {
      mpq_class v = 0;
      for (unsigned i = 0; i < dimension_; ++i) {
        if (i < g.space_dimension()) {
          v += h.a[i] * C::integer(g.coefficient(Variable(i)))
               / C::integer(g.divisor());
        }
      }
      if (v > h.b || (v == h.b && h.strict)) {
        return Poly_Gen_Relation::nothing();
      }
    }
    return Poly_Gen_Relation::subsumes();
  }

  /*!
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  Poly_Con_Relation relation_with(const Constraint& c) const {
    const auto r = range(Linear_Expression(c.expression()));
    if (r.empty) {
      return Poly_Con_Relation::is_included()
        && Poly_Con_Relation::is_disjoint() && Poly_Con_Relation::saturates();
    }
    const auto& a = r.axis;
    const bool zero = !a.lower_infinite && !a.upper_infinite
      && a.lower == 0 && a.upper == 0;
    bool included, disjoint;
    if (c.is_equality()) {
      included = zero;
      disjoint = (!a.lower_infinite
                  && (a.lower > 0 || (a.lower == 0 && a.lower_open)))
        || (!a.upper_infinite
            && (a.upper < 0 || (a.upper == 0 && a.upper_open)));
    } else {
      included = !a.lower_infinite && (a.lower > 0
        || (a.lower == 0 && (!c.is_strict_inequality() || a.lower_open)));
      disjoint = !a.upper_infinite && (a.upper < 0
        || (a.upper == 0 && (c.is_strict_inequality() || a.upper_open)));
    }
    auto result = included ? Poly_Con_Relation::is_included()
      : disjoint ? Poly_Con_Relation::is_disjoint()
                 : Poly_Con_Relation::strictly_intersects();
    return zero ? result && Poly_Con_Relation::saturates() : result;
  }

  /* @verifies PPL-SPEC-001018
     @verifies PPL-SPEC-001023
     @verifies PPL-SPEC-001025
     @verifies PPL-SPEC-001037
     @verifies PPL-SPEC-001119
     @verifies PPL-SPEC-001133
     @verifies PPL-SPEC-001139
     @verifies PPL-SPEC-001158
     @verifies PPL-SPEC-001236
     @verifies PPL-SPEC-001237
     @verifies PPL-SPEC-001238
     @verifies PPL-SPEC-001239 */
  Poly_Con_Relation relation_with(const Congruence& c) const {
    const auto r = range(Linear_Expression(c.expression()));
    if (r.empty)
      return Poly_Con_Relation::is_included()
        && Poly_Con_Relation::is_disjoint() && Poly_Con_Relation::saturates();
    if (c.modulus() == 0) {
      return relation_with(Linear_Expression(c.expression()) == 0);
    }
    const mpq_class modulus(C::integer(c.modulus()));
    bool meets = true;
    if (!r.axis.lower_infinite && !r.axis.upper_infinite) {
      const mpq_class quotient = r.axis.lower / modulus;
      mpz_class index;
      mpz_cdiv_q(index.get_mpz_t(), quotient.get_num_mpz_t(),
                 quotient.get_den_mpz_t());
      mpq_class first = index * modulus;
      if (first == r.axis.lower && r.axis.lower_open) first += modulus;
      meets = first < r.axis.upper
        || (first == r.axis.upper && !r.axis.upper_open);
    }
    if (!meets) return Poly_Con_Relation::is_disjoint();
    if (!r.axis.lower_infinite && !r.axis.upper_infinite
        && r.axis.lower == r.axis.upper)
      return Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();
    return Poly_Con_Relation::strictly_intersects();
  }

  /* @verifies PPL-SPEC-001357 */
  void map_space_dimensions(const Partial_Function& mapping) {
    if (generator_mode_) *this = materialized();
    Variables_Set forgotten;
    for (unsigned i = 0; i < dimension_; ++i) {
      dimension_type target;
      if (!mapping.maps(i, target)) forgotten.insert(Variable(i));
    }
    rows_ = project(rows_, std::vector<unsigned>(forgotten.begin(),
                                               forgotten.end()));
    const unsigned n = mapping.has_empty_codomain()
      ? 0 : unsigned(mapping.max_in_codomain()) + 1;
    for (auto& h : rows_) {
      std::vector<mpq_class> renamed(n);
      for (unsigned i = 0; i < dimension_; ++i) {
        dimension_type target;
        if (mapping.maps(i, target)) renamed[target] += h.a[i];
      }
      h.a = std::move(renamed);
    }
    dimension_ = n;
  }

  /* @verifies PPL-SPEC-001345 */
  void unconstrain(Variable v) {
    if (generator_mode_) *this = materialized();
    rows_ = project(rows_, {unsigned(v.id())});
  }

  /*! \brief
    Apply an exact rational affine assignment in the reference model.

    Save the old target in an extra coordinate, add the assignment graph,
    and project away that saved coordinate.

    \param v
    Coordinate assigned by the image.

    \param expression
    Numerator expression evaluated in the old coordinates.

    \param denominator
    Nonzero divisor of the assigned expression.

    \exception std::logic_error
    The denominator is zero or a coordinate dimension is invalid.

    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  void affine_image(Variable v, const Linear_Expression& expression,
                    Coefficient_traits::const_reference denominator
                      = Coefficient_one()) {
    if (generator_mode_) *this = materialized();
    if (denominator == 0 || v.id() >= dimension_
        || expression.space_dimension() > dimension_) {
      throw std::logic_error("Invalid reference affine image.");
    }
    const unsigned old = dimension_;
    add_space_dimensions_and_embed(1);
    for (auto& h : rows_) {
      h.a[old] = h.a[v.id()];
      h.a[v.id()] = 0;
    }
    Halfspace graph{std::vector<mpq_class>(dimension_),
                    mpq_class(C::integer(expression.inhomogeneous_term())),
                    false};
    graph.a[v.id()] = C::integer(denominator);
    for (unsigned i = 0; i < old; ++i) {
      graph.a[i == v.id() ? old : i]
        -= i < expression.space_dimension()
             ? C::integer(expression.coefficient(Variable(i))) : mpz_class(0);
    }
    rows_.push_back(graph);
    for (auto& a : graph.a) a = -a;
    graph.b = -graph.b;
    rows_.push_back(graph);
    remove_higher_space_dimensions(old);
  }

  /*!
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
  */
  void add_constraint(const Constraint& c) {
    if (generator_mode_) *this = materialized();
    if (c.space_dimension() > dimension_) {
      throw std::logic_error("Rational reference constraint dimension.");
    }
    Constraint_System cs(c);
    cs.set_space_dimension(dimension_);
    const auto added = C::observe(cs);
    rows_.insert(rows_.end(), added.begin(), added.end());
  }

  /*!
    @verifies PPL-SPEC-001018
  */
  void add_constraints(const Constraint_System& cs) {
    for (const auto& c : cs) {
      add_constraint(c);
    }
  }

  /*!
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
  */
  bool is_empty() const {
    if (generator_mode_) {
      return std::none_of(generators_.begin(), generators_.end(),
        [](const Generator& g) { return g.is_point(); });
    }
    std::vector<unsigned> variables(dimension_);
    std::iota(variables.begin(), variables.end(), 0U);
    return contradiction(project(rows_, variables));
  }

  /*!
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001239
  */
  bool contains(const Polyhedron& other) const {
    require_dimension(other.dimension_);
    if (generator_mode_) return materialized().contains(other);
    if (other.generator_mode_) {
      if (other.is_empty()) return true;
      for (const auto& h : rows_) {
        for (const auto& g : other.generators_) {
          mpq_class value = 0;
          for (unsigned i = 0; i < dimension_; ++i)
            value += h.a[i] * C::integer(g.coefficient(Variable(i)));
          if (g.is_point() || g.is_closure_point()) {
            value /= C::integer(g.divisor());
            if (value > h.b || (value == h.b && h.strict && g.is_point()))
              return false;
          } else if (value > 0 || (g.is_line() && value != 0)) {
            return false;
          }
        }
      }
      return true;
    }
    // A halfspace is implied iff its exact strict complement is infeasible.
    for (auto h : rows_) {
      for (auto& a : h.a) {
        a = -a;
      }
      h.b = -h.b;
      h.strict = !h.strict;
      Polyhedron witness(other);
      witness.rows_.push_back(h);
      if (!witness.is_empty()) {
        return false;
      }
    }
    return true;
  }

  /*! \brief
    Compute the closure of the rational reference model.

    \return
    An empty model if the source is empty; otherwise its materialized copy
    with strict bounds made non-strict.

    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  Polyhedron closure() const {
    if (is_empty()) return Polyhedron(dimension_, EMPTY);
    Polyhedron value = materialized();
    for (auto& h : value.rows_) h.strict = false;
    return value;
  }

  /*! \brief
    Compute affine dimension independently by exact rational rank.

    A bound is tight when making it strict yields an empty reference model.
    Eliminate the resulting equality normals using rational arithmetic.

    \return
    The space dimension minus the rank of tight-row normals, or zero for the
    empty set.

    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  unsigned affine_dimension() const {
    if (is_empty()) return 0;
    if (generator_mode_) return materialized().affine_dimension();
    std::vector<std::vector<mpq_class>> equalities;
    for (const auto& h : rows_) {
      // Row normals can be rational after projection. Test their tightness
      // by making the same bound strict, without bounded conversion.
      Polyhedron below(*this);
      Halfspace strict = h;
      strict.strict = true;
      below.rows_.push_back(strict);
      if (below.is_empty()) equalities.push_back(h.a);
    }
    unsigned rank = 0;
    for (unsigned column = 0; column < dimension_; ++column) {
      auto pivot = std::find_if(equalities.begin() + rank, equalities.end(),
        [&](const auto& row) { return row[column] != 0; });
      if (pivot == equalities.end()) continue;
      std::iter_swap(equalities.begin() + rank, pivot);
      const mpq_class divisor = equalities[rank][column];
      for (auto& a : equalities[rank]) a /= divisor;
      for (unsigned i = rank + 1; i < equalities.size(); ++i) {
        const mpq_class factor = equalities[i][column];
        for (unsigned j = column; j < dimension_; ++j)
          equalities[i][j] -= factor * equalities[rank][j];
      }
      ++rank;
    }
    return dimension_ - rank;
  }

  /*!
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
  */
  bool operator==(const Polyhedron& other) const {
    return contains(other) && other.contains(*this);
  }
  /*!
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001239
  */
  bool operator!=(const Polyhedron& other) const { return !(*this == other); }

  /*!
    @verifies PPL-SPEC-001025
  */
  void add_space_dimensions_and_embed(unsigned count) {
    if (generator_mode_) *this = materialized();
    dimension_ += count;
    for (auto& h : rows_) {
      h.a.resize(dimension_);
    }
  }

  /*!
    @verifies PPL-SPEC-001025
  */
  void remove_space_dimensions(const Variables_Set& selected) {
    if (generator_mode_) *this = materialized();
    std::vector<unsigned> variables;
    for (dimension_type id : selected) {
      if (id >= dimension_) {
        throw std::logic_error("Rational reference projection dimension.");
      }
      variables.push_back(unsigned(id));
    }
    rows_ = project(rows_, variables);
    for (auto& h : rows_) {
      for (auto& element : std::views::reverse(variables)) {
        h.a.erase(h.a.begin() + element);
      }
    }
    dimension_ -= unsigned(variables.size());
  }

  /*! \brief
    Project away all coordinates beyond the retained prefix.

    \param n
    Number of leading coordinates to retain.

    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001037
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001158
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  void remove_higher_space_dimensions(unsigned n) {
    Variables_Set selected;
    for (unsigned i = n; i < dimension_; ++i) {
      selected.insert(Variable(i));
    }
    remove_space_dimensions(selected);
  }


  /* @verifies PPL-SPEC-001351 */
  void generalized_affine_preimage(const Linear_Expression& lhs,
                                   Relation_Symbol relation,
                                   const Linear_Expression& rhs) {
    if (generator_mode_) *this = materialized();
    const unsigned n = dimension_;
    std::vector<unsigned> after(n);
    std::iota(after.begin(), after.end(), 0U);
    for (unsigned i = 0; i < lhs.space_dimension(); ++i) {
      if (lhs.coefficient(Variable(i)) != 0) after[i] = dimension_++;
    }
    for (auto& h : rows_) {
      h.a.resize(dimension_);
      for (unsigned i = 0; i < n; ++i) {
        if (after[i] != i) { h.a[after[i]] = h.a[i]; h.a[i] = 0; }
      }
    }
    Halfspace h{std::vector<mpq_class>(dimension_),
      mpq_class(C::integer(rhs.inhomogeneous_term())
                - C::integer(lhs.inhomogeneous_term())),
      relation == LESS_THAN || relation == GREATER_THAN};
    for (unsigned i = 0; i < lhs.space_dimension(); ++i)
      h.a[after[i]] += C::integer(lhs.coefficient(Variable(i)));
    for (unsigned i = 0; i < rhs.space_dimension(); ++i)
      h.a[i] -= C::integer(rhs.coefficient(Variable(i)));
    if (relation == GREATER_THAN || relation == GREATER_OR_EQUAL) {
      for (auto& a : h.a) a = -a;
      h.b = -h.b;
    }
    rows_.push_back(h);
    if (relation == EQUAL) {
      for (auto& a : h.a) a = -a;
      h.b = -h.b;
      rows_.push_back(h);
    }
    remove_higher_space_dimensions(n);
  }

  /* @verifies PPL-SPEC-001348 */
  void generalized_affine_image(Variable v, Relation_Symbol relation,
                                const Linear_Expression& expression,
                                Coefficient_traits::const_reference denominator
                                  = Coefficient_one()) {
    if (relation == EQUAL) { affine_image(v, expression, denominator); return; }
    if (generator_mode_) *this = materialized();
    if (denominator == 0 || v.id() >= dimension_
        || expression.space_dimension() > dimension_)
      throw std::logic_error("Invalid generalized reference image.");
    const unsigned old = dimension_;
    add_space_dimensions_and_embed(1);
    for (auto& h : rows_) { h.a[old] = h.a[v.id()]; h.a[v.id()] = 0; }
    Halfspace h{std::vector<mpq_class>(dimension_),
      mpq_class(C::integer(expression.inhomogeneous_term())),
      relation == LESS_THAN || relation == GREATER_THAN};
    h.a[v.id()] = C::integer(denominator);
    for (unsigned i = 0; i < expression.space_dimension(); ++i)
      h.a[i == v.id() ? old : i]
        -= C::integer(expression.coefficient(Variable(i)));
    const bool greater = relation == GREATER_THAN || relation == GREATER_OR_EQUAL;
    if (greater != (denominator < 0)) {
      for (auto& a : h.a) a = -a;
      h.b = -h.b;
    }
    rows_.push_back(h);
    remove_higher_space_dimensions(old);
  }

  // Construct native difference bounds through their public persistent
  // format. Unlike Constraint_System, that format carries the native
  // scalar type, so large floating/integer fixtures need not first fit
  // the library's unrelated configured Coefficient type. Keep the input
  // matrix unclosed: its original rows, not a precomputed closure, are used.
  /*!
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
  */
  template <typename T>
  BD_Shape<T> bd_shape() const {
    if (generator_mode_ && is_empty()) return BD_Shape<T>(dimension_, EMPTY);
    const bool native_rows = std::all_of(rows_.begin(), rows_.end(),
      [](const Halfspace& h) {
        if (h.strict) return false;
        unsigned positive = 0, negative = 0;
        mpq_class scale = 0;
        for (const auto& a : h.a) {
          if (a == 0) continue;
          positive += a > 0;
          negative += a < 0;
          const mpq_class magnitude = a > 0 ? a : -a;
          if (scale != 0 && magnitude != scale) return false;
          scale = magnitude;
        }
        return positive <= 1 && negative <= 1;
      });
    if (generator_mode_ || !native_rows) {
      Polyhedron bounds(dimension_);
      for (unsigned i = 0; i <= dimension_; ++i)
        for (unsigned j = 0; j <= dimension_; ++j) {
          if (i == j) continue;
          Linear_Expression expression;
          if (i) expression -= Variable(i - 1);
          if (j) expression += Variable(j - 1);
          const auto r = range(expression);
          if (r.empty) return BD_Shape<T>(dimension_, EMPTY);
          if (!r.axis.upper_infinite)
            bounds.add_bound(expression, LESS_OR_EQUAL, r.axis.upper);
        }
      return bounds.template bd_shape<T>();
    }
    const unsigned m = dimension_ + 1;
    std::vector<std::optional<mpq_class>> entries(m * m);
    bool empty = false;
    for (const auto& h : rows_) {
      if (h.strict) {
        throw std::logic_error("Strict native BD fixture.");
      }
      unsigned i = 0, j = 0;
      mpq_class scale = 0;
      for (unsigned k = 0; k < dimension_; ++k) {
        if (h.a[k] == 0) continue;
        const mpq_class a = h.a[k] < 0 ? -h.a[k] : h.a[k];
        if (scale != 0 && a != scale) {
          throw std::logic_error("Non-difference native BD fixture.");
        }
        scale = a;
        unsigned& slot = h.a[k] > 0 ? j : i;
        if (slot != 0) {
          throw std::logic_error("Non-difference native BD fixture.");
        }
        slot = k + 1;
      }
      if (scale == 0) { empty |= h.b < 0; continue; }
      const mpq_class bound = h.b / scale;
      auto& old = entries[i * m + j];
      if (!old || bound < *old) old = bound;
    }
    if (empty) return BD_Shape<T>(dimension_, EMPTY);
    std::ostringstream dump;
    dump << "+ZE -EM -SPC -SPR\n" << m << '\n';
    if constexpr (!std::numeric_limits<T>::is_exact) {
      dump.precision(std::numeric_limits<T>::max_digits10);
    }
    for (const auto& entry : entries) {
      if (entry) {
        typename BD_Shape<T>::coefficient_type native;
        assign_r(native, *entry, ROUND_UP);
        using IO_Operators::operator<<;
        dump << native << ' ';
      } else {
        dump << "+inf ";
      }
    }
    dump << "\n0 x 0\n";
    std::istringstream input(dump.str());
    BD_Shape<T> value;
    if (!value.ascii_load(input) || !value.OK()) {
      throw std::logic_error("Invalid native BD fixture record: " + dump.str());
    }
    return value;
  }

  /*!
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
  */
  template <typename T>
  Octagonal_Shape<T> octagonal_shape(bool exact_hull = true) const {
    if (exact_hull && is_empty())
      return Octagonal_Shape<T>(dimension_, EMPTY);
    if (!exact_hull && generator_mode_)
      return materialized().template octagonal_shape<T>(false);
    std::vector<std::vector<mpq_class>> normals;
    for (unsigned i = 0; i < 2 * dimension_; ++i)
      for (unsigned j = 0; j < Octagonal_Shape_Distance_Oracle::row_size(i);
           ++j)
        normals.push_back(Octagonal_Shape_Distance_Oracle::normal(
          dimension_, i, j));
    std::vector<std::optional<mpq_class>> bounds(normals.size());
    if (exact_hull) {
      unsigned k = 0;
      for (unsigned i = 0; i < 2 * dimension_; ++i) {
        for (unsigned j = 0; j < Octagonal_Shape_Distance_Oracle::row_size(i);
             ++j, ++k) {
          if (i == j) continue;
          Linear_Expression expression;
          expression += (j % 2 ? -1 : 1) * Variable(j / 2);
          expression -= (i % 2 ? -1 : 1) * Variable(i / 2);
          const auto r = range(expression);
          if (!r.axis.upper_infinite) bounds[k] = r.axis.upper;
        }
      }
    } else {
      // Transfer only the supplied literal rows. In particular, do not
      // precompute feasibility or closure for tests of those operations.
      for (const auto& h : rows_) {
        if (h.strict) throw std::logic_error("Strict raw octagonal fixture.");
        const auto first = std::find_if(h.a.begin(), h.a.end(),
          [](const mpq_class& a) { return a != 0; });
        if (first == h.a.end()) {
          if (h.b < 0) return Octagonal_Shape<T>(dimension_, EMPTY);
          continue;
        }
        const unsigned axis = unsigned(first - h.a.begin());
        bool found = false;
        for (unsigned k = 0; k < normals.size(); ++k) {
          if (normals[k][axis] == 0) continue;
          const mpq_class scale = *first / normals[k][axis];
          if (scale <= 0) continue;
          bool same = true;
          for (unsigned j = 0; j < dimension_; ++j)
            same = same && h.a[j] == scale * normals[k][j];
          if (!same) continue;
          const mpq_class bound = h.b / scale;
          if (!bounds[k] || bound < *bounds[k]) bounds[k] = bound;
          found = true;
          break;
        }
        if (!found) throw std::logic_error("Non-octagonal raw fixture.");
      }
    }
    std::ostringstream dump;
    dump << "space_dim " << dimension_ << "\n+ZE -EM -SC\n"
         << dimension_ << '\n';
    if constexpr (!std::numeric_limits<T>::is_exact)
      dump.precision(std::numeric_limits<T>::max_digits10);
    for (const auto& bound : bounds) {
      if (!bound) dump << "+inf ";
      else {
        typename Octagonal_Shape<T>::coefficient_type native;
        assign_r(native, *bound, ROUND_UP);
        using IO_Operators::operator<<;
        dump << native << ' ';
      }
    }
    std::istringstream input(dump.str());
    Octagonal_Shape<T> value;
    if (!value.ascii_load(input) || !value.OK())
      throw std::logic_error("Invalid native octagonal fixture record.");
    return value;
  }

  /*!
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001237
  */
  bool OK() const {
    if (generator_mode_) return generators_.space_dimension() == dimension_;
    return std::all_of(rows_.begin(), rows_.end(), [&](const Halfspace& h) {
      return h.a.size() == dimension_;
    });
  }

  /*!
    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
  */
  friend std::ostream& operator<<(std::ostream& out, const Polyhedron& p) {
    out << "rational reference (" << p.dimension_ << " dimensions):\n";
    if (p.generator_mode_) {
      using IO_Operators::operator<<;
      return out << p.generators_;
    }

    for (const auto& h : p.rows_) {
      for (unsigned i = 0; i < p.dimension_; ++i) {
        if (h.a[i] != 0) {
          out << h.a[i] << "*x" << i << ' ';
        }
      }
      out << (h.strict ? "< " : "<= ") << h.b << '\n';
    }
    return out;
  }
};

// A native shape may retain values outside the configured integer width.
// Verify its mathematical value independently. If its public constraint
// export cannot carry the required native bound numerator or denominator,
// check that range outcome on a disposable copy; otherwise demand the full
// exact exported set. No failed receiver is queried or reused.
/* @verifies PPL-SPEC-001064 */
template <typename Shape>
bool
constraint_export_matches(Shape& value, const Polyhedron& expected,
                          bool minimized, bool retain_cache = false) {
  if (Polyhedron(value) != expected) return false;
  Shape attempt(value);
  try {
    const Constraint_System rows = minimized ? attempt.minimized_constraints()
                                            : attempt.constraints();
    const bool matches = Polyhedron(rows) == expected && attempt.OK();
    if (matches && retain_cache) {
      using std::swap;
      swap(value, attempt);
    }
    return matches;
  } catch (const std::overflow_error&) {
    if constexpr (!std::numeric_limits<Coefficient>::is_bounded) {
      throw;
    } else {
      const mpz_class minimum = C::integer(
        std::numeric_limits<Coefficient>::lowest());
      const mpz_class maximum = C::integer(
        std::numeric_limits<Coefficient>::max());
      // A wide exact difference bound explains a representability or
      // intermediate range failure in this export. Small fixtures still
      // require successful export; this is not a blanket overflow allowance.
      for (const auto& a : C::normals(expected.space_dimension())) {
        Linear_Expression expression;
        for (unsigned i = 0; i < a.size(); ++i)
          expression += a[i] * Variable(i);
        const auto r = expected.range(expression);
        if (r.empty || r.axis.upper_infinite) continue;
        const auto& bound = r.axis.upper;
        if (bound.get_num() < minimum || bound.get_num() > maximum
            || bound.get_den() > maximum) {
          nout << "native constraint export exceeds configured range\n";
          return true;
        }
      }
      throw;
    }
  }
}

/*!
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001037
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
*/
inline void
print_constraints(const Polyhedron& value, const char* label) {
  nout << label << '\n' << value;
}

} // namespace Rational_Reference
#endif // !defined(PPL_TEST_RATIONAL_REFERENCE_HH)
