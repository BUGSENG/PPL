/* Constraint class implementation (non-inline functions).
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
#include "Constraint_defs.hh"
#include "Variable_defs.hh"
#include "Variables_Set_defs.hh"
#include "Congruence_defs.hh"
#include "math_utilities_defs.hh"

#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>

namespace PPL = Parma_Polyhedra_Library;

/* @satisfies PPL-SPEC-000101 */
void
PPL::Constraint::throw_invalid_argument(const char* const method,
                                        const char* const message) const {
  std::ostringstream s;
  s << "PPL::Constraint::" << method << ":" << std::endl
    << message;
  throw std::invalid_argument(s.str());
}

/* @satisfies PPL-SPEC-000101 */
void
PPL::Constraint::throw_dimension_incompatible(const char* const method,
                                              const char* const name_var,
                                              const Variable v) const {
  std::ostringstream s;
  s << "PPL::Constraint::" << method << ":" << std::endl
    << "this->space_dimension() == " << space_dimension() << ", "
    << name_var << ".space_dimension() == " << v.space_dimension() << ".";
  throw std::invalid_argument(s.str());
}

/* @satisfies PPL-SPEC-000103 */
PPL::Constraint
PPL::Constraint::construct_epsilon_geq_zero() {
  Linear_Expression e;
  Constraint c(e, NONSTRICT_INEQUALITY, NOT_NECESSARILY_CLOSED);
  c.set_epsilon_coefficient(Coefficient_one());
  PPL_ASSERT(c.OK());
  return c;
}

PPL::Constraint::Constraint(const Congruence& cg, const Representation r)
  : expr(cg.expression(), r),
    kind_(LINE_OR_EQUALITY),
    topology_(NECESSARILY_CLOSED) {
  if (!cg.is_equality()) {
    throw_invalid_argument("Constraint(cg)",
                           "congruence cg must be an equality.");
  }
  // Enforce normalization.
  strong_normalize();
  PPL_ASSERT(OK());
}

void
PPL::Constraint::swap_space_dimensions(const Variable v1, const Variable v2) {
  PPL_ASSERT(v1.space_dimension() <= space_dimension());
  PPL_ASSERT(v2.space_dimension() <= space_dimension());
  expr.swap_space_dimensions(v1, v2);
  // *this is still normalized but it may not be strongly normalized.
  sign_normalize();
  PPL_ASSERT(OK());
}

void
PPL::Constraint
::permute_space_dimensions(const std::vector<Variable>& cycle) {
  if (cycle.size() < 2) {
    // No-op. No need to call sign_normalize().
    return;
  }

  expr.permute_space_dimensions(cycle);
  // *this is still normalized but may be not strongly normalized:
  // sign normalization is necessary.
  sign_normalize();
  PPL_ASSERT(OK());
}

bool
PPL::Constraint::is_tautological() const {
  if (expr.all_homogeneous_terms_are_zero()) {
    if (is_equality()) {
      return expr.inhomogeneous_term() == 0;
    }
    else {
      // Non-strict inequality constraint.
      return expr.inhomogeneous_term() >= 0;
    }
  }
  else {
    // There is a non-zero homogeneous coefficient.
    if (is_necessarily_closed()) {
      return false;
    }
    else {
      // The constraint is NOT necessarily closed.
      const int eps_sign = sgn(epsilon_coefficient());
      if (eps_sign > 0) {
        // We have found the constraint epsilon >= 0.
        return true;
      }
      if (eps_sign == 0) {
        // One of the `true' dimensions has a non-zero coefficient.
        return false;
      }
      else {
        // Here the epsilon coefficient is negative: strict inequality.
        if (expr.inhomogeneous_term() <= 0) {
          // A strict inequality such as `lhs - k > 0',
          // where k is a non negative integer, cannot be trivially true.
          return false;
        }
        // Checking for another non-zero coefficient.
        // If the check succeeds, we have the inequality `k > 0',
        // where k is a positive integer.
        return expression().all_homogeneous_terms_are_zero();
      }
    }
  }
}

bool
PPL::Constraint::is_inconsistent() const {
  if (expr.all_homogeneous_terms_are_zero()) {
    // The inhomogeneous term is the only non-zero coefficient.
    if (is_equality()) {
      return expr.inhomogeneous_term() != 0;
    }
    else {
      // Non-strict inequality constraint.
      return expr.inhomogeneous_term() < 0;
    }
  }
  else {
    // There is a non-zero homogeneous coefficient.
    if (is_necessarily_closed()) {
      return false;
    }
    else {
      // The constraint is NOT necessarily closed.
      if (epsilon_coefficient() >= 0) {
        // If positive, we have found the constraint epsilon >= 0.
        // If zero, one of the `true' dimensions has a non-zero coefficient.
        // In both cases, it is not trivially false.
        return false;
      }
      else {
        // Here the epsilon coefficient is negative: strict inequality.
        if (expr.inhomogeneous_term() > 0) {
          // A strict inequality such as `lhs + k > 0',
          // where k is a positive integer, cannot be trivially false.
          return false;
        }
        // Checking for another non-zero coefficient.
        // If the check succeeds, we have the inequality `k > 0',
        // where k is a positive integer.
        return expression().all_homogeneous_terms_are_zero();
      }
    }
  }
}

/* @satisfies PPL-SPEC-000101
   @satisfies PPL-SPEC-000425 */
void
PPL::Constraint::linear_combine(const Constraint& y, const dimension_type i) {
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  Implementation::Exact_Arithmetic left(y.expr.get(i)), right(expr.get(i));
  right.negate();
  expr.linear_combine_geometric(y.expr, left, right);
#else
  expr.linear_combine(y.expr, i);
#endif
  strong_normalize();
}

/*! \relates Parma_Polyhedra_Library::Constraint */
/* @satisfies PPL-SPEC-000109 */
int
PPL::compare(const Constraint& x, const Constraint& y) {
  // Order equalities before inequalities, then compare their affine rows.
  // This kind-first order is shared by the sorting operations on linear systems.
  const bool x_is_line_or_equality = x.is_line_or_equality();
  const bool y_is_line_or_equality = y.is_line_or_equality();
  if (x_is_line_or_equality != y_is_line_or_equality) {
    // Equalities (lines) precede inequalities (ray/point).
    return y_is_line_or_equality ? 2 : -2;
  }

  return compare(x.expr, y.expr);
}

/*! Compares represented affine relations independently of hidden topology.
    @satisfies PPL-SPEC-000109 Compares constant truth and ordinary coefficients.
*/
bool
PPL::Constraint::is_equivalent_to(const Constraint& y) const {
  const Constraint& x = *this;
  const dimension_type x_space_dim = x.space_dimension();
  if (x_space_dim != y.space_dimension()) {
    return false;
  }

  if (x.expr.all_zeroes(1, x_space_dim + 1)) {
    return y.expr.all_zeroes(1, x_space_dim + 1)
      && (x.is_tautological() == y.is_tautological());
  }

  const Type x_type = x.type();
  if (x_type != y.type()) {
    return false;
  }

  if (x_type == STRICT_INEQUALITY) {
    // Due to the presence of epsilon-coefficients, syntactically
    // different strict inequalities may actually encode the same
    // topologically open half-space.
    // First, drop the epsilon-coefficient ...
    Linear_Expression x_expr(x.expression());
    Linear_Expression y_expr(y.expression());
    // ... then, re-normalize ...
    x_expr.normalize();
    y_expr.normalize();
    // ... and finally check for syntactic equality.
    return x_expr.is_equal_to(y_expr);
  }

  // Ignore the zero epsilon-coefficient, if present.
  return x.expr.is_equal_to(y.expr, 0, x_space_dim + 1);
}

bool
PPL::Constraint::is_equal_to(const Constraint& y) const {
  return expr.is_equal_to(y.expr) && (kind_ == y.kind_) && (topology() == y.topology());
}

/* @satisfies PPL-SPEC-000101 */
void
PPL::Constraint::sign_normalize() {
  if (is_line_or_equality()) {
    expr.sign_normalize();
  }
}

PPL_TLS const PPL::Constraint* PPL::Constraint::zero_dim_false_p = nullptr;
PPL_TLS const PPL::Constraint* PPL::Constraint::zero_dim_positivity_p = nullptr;
PPL_TLS const PPL::Constraint* PPL::Constraint::epsilon_geq_zero_p = nullptr;
PPL_TLS const PPL::Constraint* PPL::Constraint::epsilon_leq_one_p = nullptr;

/* @satisfies PPL-SPEC-000103 */
void
PPL::Constraint::initialize() {
  // Construct all shared constraints under temporary ownership before publishing
  // any pointer. A failed construction then releases the incomplete set.
  PPL_ASSERT(zero_dim_false_p == nullptr);
  PPL_ASSERT(zero_dim_positivity_p == nullptr);
  PPL_ASSERT(epsilon_geq_zero_p == nullptr);
  PPL_ASSERT(epsilon_leq_one_p == nullptr);

  std::unique_ptr<const Constraint> zero_dim_false(
    new Constraint(Linear_Expression::zero() == Coefficient_one()));
  std::unique_ptr<const Constraint> zero_dim_positivity(
    new Constraint(Linear_Expression::zero() <= Coefficient_one()));
  std::unique_ptr<const Constraint> epsilon_geq_zero(
    new Constraint(construct_epsilon_geq_zero()));
  std::unique_ptr<const Constraint> epsilon_leq_one(
    new Constraint(Linear_Expression::zero() < Coefficient_one()));

  zero_dim_false_p = zero_dim_false.release();
  zero_dim_positivity_p = zero_dim_positivity.release();
  epsilon_geq_zero_p = epsilon_geq_zero.release();
  epsilon_leq_one_p = epsilon_leq_one.release();
}

/* @satisfies PPL-SPEC-000103 */
void
PPL::Constraint::finalize() {
  // Release each shared constraint and clear its published pointer, completing
  // the lifetime paired with initialize without leaving dangling global borrows.
  PPL_ASSERT(zero_dim_false_p != nullptr);
  delete zero_dim_false_p;
  zero_dim_false_p = nullptr;

  PPL_ASSERT(zero_dim_positivity_p != nullptr);
  delete zero_dim_positivity_p;
  zero_dim_positivity_p = nullptr;

  PPL_ASSERT(epsilon_geq_zero_p != nullptr);
  delete epsilon_geq_zero_p;
  epsilon_geq_zero_p = nullptr;

  PPL_ASSERT(epsilon_leq_one_p != nullptr);
  delete epsilon_leq_one_p;
  epsilon_leq_one_p = nullptr;
}

/* @satisfies PPL-SPEC-000111 */
void
PPL::Constraint::ascii_dump(std::ostream& s) const {
  // Write the raw coefficient row followed by relation and topology tags, so a
  // loader can recover the complete stored constraint encoding.
  expr.ascii_dump(s);

  s << " ";

  switch (type()) {
  case Constraint::EQUALITY:
    s << "=";
    break;
  case Constraint::NONSTRICT_INEQUALITY:
    s << ">=";
    break;
  case Constraint::STRICT_INEQUALITY:
    s << ">";
    break;
  }
  s << " ";
  if (topology() == NECESSARILY_CLOSED) {
    s << "(C)";
  }
  else {
    s << "(NNC)";
  }
  s << "\n";
}

bool
PPL::Constraint::ascii_load(std::istream& s) {
  std::string str;
  std::string str2;

  if (!expr.ascii_load(s)) {
    return false;
  }

  if (!(s >> str)) {
    return false;
  }
  if (str == "=") {
    set_is_equality();
  }
  else if ((str == ">=") || (str == ">")) {
    set_is_inequality();
  }
  else {
    return false;
  }

  if (!(s >> str2)) {
    return false;
  }
  // The serialized expression already has its complete coefficient storage.
  // Reinterpret the epsilon column without adding or removing coefficients.
  if (str2 == "(NNC)") {
    if (topology() == NECESSARILY_CLOSED) {
      mark_as_not_necessarily_closed();
    }
  }
  else {
    if (str2 == "(C)") {
      if (topology() == NOT_NECESSARILY_CLOSED) {
        mark_as_necessarily_closed();
      }
    }
    else {
      return false;
    }
  }

  if (is_not_necessarily_closed()) {
    if (expr.space_dimension() == 0) {
      return false;
    }
    const Coefficient& epsilon = epsilon_coefficient();
    if (is_equality()) {
      if (epsilon != 0) {
        return false;
      }
    }
    // Positive epsilon is valid for internal bounds such as epsilon >= 0.
    else if ((epsilon < 0) != (str == ">")) {
      return false;
    }
  }
  else if (str == ">") {
    return false;
  }
  return OK();
}

/*! \brief
  Writes the affine constraint using the active Variable formatter.

  Return the supplied stream without adding a newline. Use admitted values
  and representable coefficient negations; stream and formatter failures may
  leave partial output.

  \relates Parma_Polyhedra_Library::Constraint
*/

std::ostream&
PPL::IO_Operators::operator<<(std::ostream& s, const Constraint& c) {
  // Print homogeneous terms on the left and the negated constant on the right,
  // using the public relation kind and the active formatter for variable names.
  PPL_DIRTY_TEMP_COEFFICIENT(cv);
  bool first = true;
  for (auto i = c.expression().begin(),
         i_end = c.expression().end(); i != i_end; ++i) {
    cv = *i;
    if (!first) {
      if (cv > 0) {
        s << " + ";
      }
      else {
        s << " - ";
        neg_assign(cv);
      }
    }
    else {
      first = false;
    }
    if (cv == -1) {
      s << "-";
    }
    else if (cv != 1) {
      s << cv << "*";
    }
    else {
      // A coefficient of one is implicit in the variable's printed form.
    }
    s << i.variable();
  }
  if (first) {
    s << Coefficient_zero();
  }
  const char* relation_symbol = nullptr;
  switch (c.type()) {
  case Constraint::EQUALITY:
    relation_symbol = " = ";
    break;
  case Constraint::NONSTRICT_INEQUALITY:
    relation_symbol = " >= ";
    break;
  case Constraint::STRICT_INEQUALITY:
    relation_symbol = " > ";
    break;
  }
  s << relation_symbol << -c.inhomogeneous_term();
  return s;
}

/*! \brief
  Writes EQUALITY, NONSTRICT_INEQUALITY or STRICT_INEQUALITY.

  Return the supplied stream without adding a newline. Use admitted values
  and representable coefficient negations; stream and formatter failures may
  leave partial output.

  \relates Parma_Polyhedra_Library::Constraint
*/

std::ostream&
PPL::IO_Operators::operator<<(std::ostream& s, const Constraint::Type& t) {
  const char* n = nullptr;
  switch (t) {
  case Constraint::EQUALITY:
    n = "EQUALITY";
    break;
  case Constraint::NONSTRICT_INEQUALITY:
    n = "NONSTRICT_INEQUALITY";
    break;
  case Constraint::STRICT_INEQUALITY:
    n = "STRICT_INEQUALITY";
    break;
  }
  s << n;
  return s;
}

/* @satisfies PPL-SPEC-000111 */
/*! \fn void Parma_Polyhedra_Library::Constraint::print() const
    \brief Write the readable value to \c std::cerr without a newline.
    @satisfies PPL-SPEC-000112
*/
PPL_OUTPUT_DEFINITIONS(Constraint)

bool
PPL::Constraint::OK() const {
  // Topology consistency checks.
  if (is_not_necessarily_closed() && (expr.space_dimension() == 0)) {
#ifndef NDEBUG
    std::cerr << "Constraint has fewer coefficients than the minimum "
              << "allowed by its topology."
              << std::endl;
#endif
    return false;
  }

  if (is_equality() && is_not_necessarily_closed()
      && (epsilon_coefficient() != 0)) {
#ifndef NDEBUG
    std::cerr << "Illegal constraint: an equality cannot be strict."
              << std::endl;
#endif
    return false;
  }

  // Normalization check.
  Constraint tmp = *this;
  tmp.strong_normalize();
  if (tmp != *this) {
#ifndef NDEBUG
    std::cerr << "Constraint is not strongly normalized as it should be."
              << std::endl;
#endif
    return false;
  }

  // All tests passed.
  return true;
}
