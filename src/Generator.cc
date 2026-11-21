/* Generator class implementation (non-inline functions).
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

#include "ppl-config.h"
#include "Exact_Arithmetic.hh"
#include "Generator_defs.hh"
#include "Variable_defs.hh"
#include "Variables_Set_defs.hh"
#include "math_utilities_defs.hh"

#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>

namespace PPL = Parma_Polyhedra_Library;

/* @satisfies PPL-SPEC-000181 */
void
PPL::Generator::throw_dimension_incompatible(const char* const method,
                                             const char* const v_name,
                                             const Variable v) const {
  std::ostringstream s;
  s << "PPL::Generator::" << method << ":" << std::endl
    << "this->space_dimension() == " << space_dimension() << ", "
    << v_name << ".space_dimension() == " << v.space_dimension() << ".";
  throw std::invalid_argument(s.str());
}

/* @satisfies PPL-SPEC-000181 */
void
PPL::Generator::throw_invalid_argument(const char* const method,
                                       const char* const reason) const {
  std::ostringstream s;
  s << "PPL::Generator::" << method << ":" << std::endl
    << reason << ".";
  throw std::invalid_argument(s.str());
}

PPL::Generator
PPL::Generator::point(const Linear_Expression& e,
                      Coefficient_traits::const_reference d,
                      const Representation r) {
  if (d == 0) {
    throw std::invalid_argument("PPL::point(e, d):\n"
                                "d == 0.");
  }
  Linear_Expression ec(e, r);
  ec.set_inhomogeneous_term(d);
  Generator g(ec, Generator::POINT, NECESSARILY_CLOSED);

  // If the divisor is negative, we negate it as well as
  // all the coefficients of the point, because we want to preserve
  // the invariant: the divisor of a point is strictly positive.
  if (d < 0) {
    neg_assign(g.expr);
  }

  // Enforce normalization.
  g.expr.normalize();
  return g;
}

PPL::Generator
PPL::Generator::point(const Linear_Expression& e,
                      const Representation r) {
  return point(e, Coefficient_one(), r);
}

PPL::Generator
PPL::Generator::point(const Representation r) {
  return point(Linear_Expression::zero(), Coefficient_one(), r);
}

PPL::Generator
PPL::Generator::closure_point(const Linear_Expression& e,
                              Coefficient_traits::const_reference d,
                              const Representation r) {
  if (d == 0) {
    throw std::invalid_argument("PPL::closure_point(e, d):\n"
                                "d == 0.");
  }
  Linear_Expression ec(e, r);
  ec.set_inhomogeneous_term(d);

  Generator g(ec, Generator::POINT, NOT_NECESSARILY_CLOSED);

  // If the divisor is negative, we negate it as well as
  // all the coefficients of the point, because we want to preserve
  // the invariant: the divisor of a point is strictly positive.
  if (d < 0) {
    neg_assign(g.expr);
  }

  // Enforce normalization.
  g.expr.normalize();
  return g;
}

PPL::Generator
PPL::Generator::closure_point(const Linear_Expression& e,
                              const Representation r) {
  return closure_point(e, Coefficient_one(), r);
}

PPL::Generator
PPL::Generator::closure_point(const Representation r) {
  return closure_point(Linear_Expression::zero(), Coefficient_one(), r);
}

PPL::Generator
PPL::Generator::ray(const Linear_Expression& e, const Representation r) {
  // The origin of the space cannot be a ray.
  if (e.all_homogeneous_terms_are_zero()) {
    throw std::invalid_argument("PPL::ray(e):\n"
                                "e == 0, but the origin cannot be a ray.");
  }

  Linear_Expression ec(e, r);
  ec.set_inhomogeneous_term(Coefficient_zero());
  const Generator g(ec, Generator::RAY, NECESSARILY_CLOSED);

  return g;
}

PPL::Generator
PPL::Generator::line(const Linear_Expression& e, const Representation r) {
  // The origin of the space cannot be a line.
  if (e.all_homogeneous_terms_are_zero()) {
    throw std::invalid_argument("PPL::line(e):\n"
                                "e == 0, but the origin cannot be a line.");
  }

  Linear_Expression ec(e, r);
  ec.set_inhomogeneous_term(Coefficient_zero());
  const Generator g(ec, Generator::LINE, NECESSARILY_CLOSED);

  return g;
}

void
PPL::Generator::swap_space_dimensions(const Variable v1, const Variable v2) {
  PPL_ASSERT(v1.space_dimension() <= space_dimension());
  PPL_ASSERT(v2.space_dimension() <= space_dimension());
  expr.swap_space_dimensions(v1, v2);
  // *this is still normalized but it may not be strongly normalized.
  sign_normalize();
  PPL_ASSERT(OK());
}

bool
PPL::Generator::remove_space_dimensions(const Variables_Set& vars) {
  // Project the coordinates and detect a direction that collapses to zero.
  // In that case leave a valid point representation and report the collapsed
  // direction with false; surviving generators are strongly normalized.
  PPL_ASSERT(vars.space_dimension() <= space_dimension());
  expr.remove_space_dimensions(vars);

  if (is_line_or_ray() && expr.all_homogeneous_terms_are_zero()) {
    // Become a point.
    set_is_ray_or_point();
    expr.set_inhomogeneous_term(Coefficient_one());
    if (is_not_necessarily_closed()) {
      set_epsilon_coefficient(1);
    }

    PPL_ASSERT(OK());
    return false;
  }
  else {
    strong_normalize();
    PPL_ASSERT(OK());
    return true;
  }
}

void
PPL::Generator
::permute_space_dimensions(const std::vector<Variable>& cycle) {
  if (cycle.size() < 2) {
    // No-op. No need to call sign_normalize().
    return;
  }

  expr.permute_space_dimensions(cycle);

  // *this is still normalized but may be not strongly normalized: sign
  // normalization is necessary.
  sign_normalize();
  PPL_ASSERT(OK());
}

/* @satisfies PPL-SPEC-000181
   @satisfies PPL-SPEC-000425 */
void
PPL::Generator::linear_combine(const Generator& y, const dimension_type i) {
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  Implementation::Exact_Arithmetic left(y.expr.get(i)), right(expr.get(i));
  right.negate();
  expr.linear_combine_geometric(y.expr, left, right);
#else
  expr.linear_combine(y.expr, i);
#endif
  strong_normalize();
}

/*! \relates Parma_Polyhedra_Library::Generator
    @satisfies PPL-SPEC-001583 */
int
PPL::compare(const Generator& x, const Generator& y) {
  const bool x_is_line = x.is_line();
  const bool y_is_line = y.is_line();
  if (x_is_line != y_is_line) {
    // Lines precede rays and (closure) points.
    return y_is_line ? 2 : -2;
  }
  if (x.is_necessarily_closed() && y.is_necessarily_closed()) {
    return compare(x.expr, y.expr);
  }

  // Epsilon coefficient should be checked last:
  // to this end, we use the adapted expression().
  int comp = compare(x.expression(), y.expression());
  if (comp != 0) {
    return comp;
  }
  // Same homogeneous terms (disregarding epsilon).
  if (x_is_line) {
    PPL_ASSERT(y_is_line);
    // Same line.
    return 0;
  }
  if (x.is_ray()) {
    return y.is_ray() ? 0 : -1;
  }
  if (y.is_ray()) {
    return 1;
  }
  // Compare divisors.
  comp = cmp(x.divisor(), y.divisor());
  if (comp > 0) {
    return 1;
  }
  if (comp < 0) {
    return -1;
  }
  PPL_ASSERT(comp == 0);
  // `x' and `y' may only differ on their epsilon coefficient.
  return cmp(x.epsilon_coefficient(), y.epsilon_coefficient());
}

/*! Compares public generator coordinates independently of hidden topology.
    @satisfies PPL-SPEC-000191 Retains point divisors while ignoring epsilon.
*/
bool
PPL::Generator::is_equivalent_to(const Generator& y) const {
  const Generator& x = *this;
  const dimension_type x_space_dim = x.space_dimension();
  if (x_space_dim != y.space_dimension()) {
    return false;
  }

  const Type x_type = x.type();
  if (x_type != y.type()) {
    return false;
  }

  if ((x_type == POINT)
      && !(x.is_necessarily_closed() && y.is_necessarily_closed())) {
    // Drop only the epsilon-coefficient, retaining point divisors.
    Linear_Expression x_expr(x.expr, x_space_dim);
    Linear_Expression y_expr(y.expr, x_space_dim);
    // ... second, re-normalize ...
    x_expr.normalize();
    y_expr.normalize();
    // ... and finally check for syntactic equality.
    return x_expr.is_equal_to(y_expr);
  }

  // Ignore the zero epsilon-coefficient, if present.
  return x.expr.is_equal_to(y.expr, 0, x_space_dim + 1);
}

bool
PPL::Generator::is_equal_to(const Generator& y) const {
  return expr.is_equal_to(y.expr) && (kind_ == y.kind_)
         && (topology_ == y.topology_);
}

/* @satisfies PPL-SPEC-000181 */
void
PPL::Generator::sign_normalize() {
  if (is_line_or_equality()) {
    expr.sign_normalize();
  }
}

PPL_TLS const PPL::Generator* PPL::Generator::zero_dim_point_p = nullptr;
PPL_TLS const PPL::Generator* PPL::Generator::zero_dim_closure_point_p = nullptr;

/* @satisfies PPL-SPEC-000184 */
void
PPL::Generator::initialize() {
  PPL_ASSERT(zero_dim_point_p == nullptr);
  PPL_ASSERT(zero_dim_closure_point_p == nullptr);
  std::unique_ptr<const Generator> zero_dim_point(new Generator(point()));
  std::unique_ptr<const Generator> zero_dim_closure_point(
    new Generator(closure_point()));
  zero_dim_point_p = zero_dim_point.release();
  zero_dim_closure_point_p = zero_dim_closure_point.release();
}

/* @satisfies PPL-SPEC-000184 */
void
PPL::Generator::finalize() {
  PPL_ASSERT(zero_dim_point_p != nullptr);
  delete zero_dim_point_p;
  zero_dim_point_p = nullptr;

  PPL_ASSERT(zero_dim_closure_point_p != nullptr);
  delete zero_dim_closure_point_p;
  zero_dim_closure_point_p = nullptr;
}

/* @satisfies PPL-SPEC-000193 */
void
PPL::Generator::fancy_print(std::ostream& s) const {
    // Print the generator kind and its homogeneous coordinates in the public
    // variable format. Only points and closure points need a divisor; parentheses
    // keep a nontrivial coordinate sum grouped before division.
    bool needed_divisor = false;
  bool extra_parentheses = false;
  const dimension_type num_variables = space_dimension();
  const Generator::Type t = type();
  switch (t) {
  case Generator::LINE:
    s << "l(";
    break;
  case Generator::RAY:
    s << "r(";
    break;
  case Generator::POINT:
    s << "p(";
    goto any_point;
  case Generator::CLOSURE_POINT:
    s << "c(";
  any_point:
    if (expr.inhomogeneous_term() != 1) {
      needed_divisor = true;
      if (!expr.all_zeroes(1, num_variables + 1)) {
        extra_parentheses = true;
        s << "(";
      }
    }
    break;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(c);
  bool first = true;
  for (auto i = expr.begin(),
          i_end = expr.lower_bound(Variable(num_variables)); i != i_end; ++i) {
    c = *i;
    if (!first) {
      if (c > 0) {
        s << " + ";
      }
      else {
        s << " - ";
        neg_assign(c);
      }
    }
    else {
      first = false;
    }
    if (c == -1) {
      s << "-";
    }
    else if (c != 1) {
      s << c << "*";
    }
    else {
      // A coefficient of one is implicit in the variable's printed form.
    }
    (void) IO_Operators::operator<<(s, i.variable());
  }
  if (first) {
    // A point or closure point in the origin.
    s << 0;
  }
  if (extra_parentheses) {
    s << ")";
  }
  if (needed_divisor) {
    s << "/" << expr.inhomogeneous_term();
  }
  s << ")";
}

/*! \brief Writes the generator in its public coordinate form.

  Delegate to fancy_print() using the active Variable formatter. Return the
  supplied stream; state and exception masks govern output failure.

  \relates Parma_Polyhedra_Library::Generator
*/
std::ostream&
PPL::IO_Operators::operator<<(std::ostream& s, const Generator& g) {
  g.fancy_print(s);
  return s;
}

/*! \brief Writes the named generator kind token: LINE, RAY, POINT or CLOSURE_POINT.

  Require an admitted enumeration value. Return the supplied stream; state
  and exception masks govern output failure.

  \relates Parma_Polyhedra_Library::Generator
*/
std::ostream&
PPL::IO_Operators::operator<<(std::ostream& s, const Generator::Type& t) {
  const char* n = nullptr;
  switch (t) {
  case Generator::LINE:
    n = "LINE";
    break;
  case Generator::RAY:
    n = "RAY";
    break;
  case Generator::POINT:
    n = "POINT";
    break;
  case Generator::CLOSURE_POINT:
    n = "CLOSURE_POINT";
    break;
  }
  s << n;
  return s;
}

/* @satisfies PPL-SPEC-000191 */
bool
PPL::Generator::is_matching_closure_point(const Generator& p) const {
  PPL_ASSERT(topology() == p.topology()
         && space_dimension() == p.space_dimension()
         && type() == CLOSURE_POINT
         && p.type() == POINT);
  const Generator& cp = *this;
  if (cp.expr.inhomogeneous_term() == p.expr.inhomogeneous_term()) {
    // Divisors are equal: we can simply compare coefficients
    // (disregarding the epsilon coefficient).
    return cp.expr.is_equal_to(p.expr, 1, cp.expr.space_dimension());
  }
  else {
    // Divisors are different: divide them by their GCD
    // to simplify the following computation.
    PPL_DIRTY_TEMP_COEFFICIENT(gcd);
    gcd_assign(gcd, cp.expr.inhomogeneous_term(), p.expr.inhomogeneous_term());
    const bool rel_prime = (gcd == 1);
    PPL_DIRTY_TEMP_COEFFICIENT(cp_0_scaled);
    PPL_DIRTY_TEMP_COEFFICIENT(p_0_scaled);
    if (!rel_prime) {
      exact_div_assign(cp_0_scaled, cp.expr.inhomogeneous_term(), gcd);
      exact_div_assign(p_0_scaled, p.expr.inhomogeneous_term(), gcd);
    }
    const Coefficient& cp_div = rel_prime ? cp.expr.inhomogeneous_term() : cp_0_scaled;
    const Coefficient& p_div = rel_prime ? p.expr.inhomogeneous_term() : p_0_scaled;
    return cp.expr.is_equal_to(p.expr, p_div, cp_div, 1, cp.expr.space_dimension());
  }
}

/* @satisfies PPL-SPEC-000192 */
/*! \fn void Parma_Polyhedra_Library::Generator::print() const
    \brief Write the readable value to \c std::cerr without a newline.
    @satisfies PPL-SPEC-000193
*/
PPL_OUTPUT_DEFINITIONS(Generator)


bool
PPL::Generator::OK() const {
  // Topology consistency checks.
  if (is_not_necessarily_closed() && (expr.space_dimension() == 0)) {
#ifndef NDEBUG
    std::cerr << "Generator has fewer coefficients than the minimum "
              << "allowed by its topology."
              << std::endl;
#endif
    return false;
  }

  // Normalization check.
  Generator tmp = *this;
  tmp.strong_normalize();
  if (tmp != *this) {
#ifndef NDEBUG
    std::cerr << "Generators should be strongly normalized!"
              << std::endl;
#endif
    return false;
  }

  switch (type()) {
  case LINE: // Fall through.
  case RAY:
    if (expr.inhomogeneous_term() != 0) {
#ifndef NDEBUG
      std::cerr << "Lines must have a zero inhomogeneous term!"
                << std::endl;
#endif
      return false;
    }
    if (!is_necessarily_closed() && (epsilon_coefficient() != 0)) {
#ifndef NDEBUG
      std::cerr << "Lines and rays must have a zero coefficient "
                << "for the epsilon dimension!"
                << std::endl;
#endif
      return false;
    }
    // The following test is correct, since we already checked
    // that the epsilon coordinate is zero.
    if (expr.all_homogeneous_terms_are_zero()) {
#ifndef NDEBUG
      std::cerr << "The origin of the vector space cannot be a line or a ray!"
                << std::endl;
#endif
      return false;
    }
    break;

  case POINT:
    if (expr.inhomogeneous_term() <= 0) {
#ifndef NDEBUG
      std::cerr << "Points must have a positive divisor!"
                << std::endl;
#endif
      return false;
    }
    if (!is_necessarily_closed()) {
      if (epsilon_coefficient() <= 0) {
#ifndef NDEBUG
        std::cerr << "In the NNC topology, points must have epsilon > 0"
                  << std::endl;
#endif
        return false;
      }
    }
    break;

  case CLOSURE_POINT:
    if (expr.inhomogeneous_term() <= 0) {
#ifndef NDEBUG
      std::cerr << "Closure points must have a positive divisor!"
                << std::endl;
#endif
      return false;
    }
    break;
  }

  // All tests passed.
  return true;
}
