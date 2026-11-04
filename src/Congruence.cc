/* Congruence class implementation (non-inline functions).
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl-config.h"
#include "Congruence_defs.hh"
#include "Variable_defs.hh"
#include "Constraint_defs.hh"
#include "assertions.hh"
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

namespace PPL = Parma_Polyhedra_Library;

PPL::Congruence::Congruence(const Constraint& c, const Representation r)
  : expr(c.expression(), c.space_dimension(), r),
    modulus_(0) {
  if (!c.is_equality()) {
    throw_invalid_argument("Congruence(c, r)",
                           "constraint c must be an equality.");
  }
}

PPL::Congruence::Congruence(const Constraint& c,
                            const dimension_type new_space_dimension,
                            const Representation r)
  : expr(c.expression(), new_space_dimension, r),
    modulus_(0) {
  if (!c.is_equality()) {
    throw_invalid_argument("Congruence(c, space_dim, r)",
                           "constraint c must be an equality.");
  }
}

void
PPL::Congruence::sign_normalize() {
  expr.sign_normalize();
}

void
PPL::Congruence::normalize() {
  // Normalize the expression, then choose the nonnegative constant residue
  // for a proper congruence; equalities have no periodic residue to reduce.
  PPL_ASSERT(OK());
  sign_normalize();

  if (modulus_ == 0) {
    return;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(c);
  c = expr.inhomogeneous_term();
  // Factor the modulus out of the inhomogeneous term.
  c %= modulus_;
  if (c < 0) {
    // Make inhomogeneous term positive.
    c += modulus_;
  }
  expr.set_inhomogeneous_term(c);

  PPL_ASSERT(OK());
}

void
PPL::Congruence::strong_normalize() {
  // Reduce the normalized congruence by the gcd of all coefficients and its
  // modulus. An all-zero expression uses the modulus itself as the gcd; zero
  // and unit gcds need no division.
  normalize();

  Coefficient gcd = expr.gcd(dimension_type{0}, expr.space_dimension() + 1);
  if (gcd == 0) {
    gcd = modulus_;
  }
  else {
    gcd_assign(gcd, modulus_, gcd);
  }

  if ((gcd != 0) && (gcd != 1)) {
    expr /= gcd;
    modulus_ /= gcd;
  }
  PPL_ASSERT(OK());
}

void
PPL::Congruence::scale(Coefficient_traits::const_reference factor) {
  if (factor == 1) {
    // Nothing to do.
    return;
  }

  expr *= factor;
  modulus_ *= factor;
}

void
PPL::Congruence
::affine_preimage(const Variable v, const Linear_Expression& replacement_expr,
                  Coefficient_traits::const_reference denominator) {
  // Substitute the replacement while clearing its denominator. The variable's
  // own coefficient needs separate treatment after combining the expressions,
  // including the noninvertible case where that coefficient vanishes.
  PPL_DIRTY_TEMP_COEFFICIENT(c);
  c = expr.get(v);

  if (c == 0) {
    return;
  }

  scale(denominator);

  expr.linear_combine(replacement_expr, Coefficient_one(), c, 0, replacement_expr.space_dimension() + 1);

  if ((v.space_dimension() > replacement_expr.space_dimension()) || (replacement_expr.get(v) == 0)) {
    // Not invertible
    expr.set(v, Coefficient_zero());
  }
  else {
    c *= replacement_expr.get(v);
    expr.set(v, c);
  }
}

PPL::Congruence
PPL::Congruence::create(const Linear_Expression& e1,
                        const Linear_Expression& e2,
                        const Representation r) {
  Linear_Expression e(e1,
                      std::max(e1.space_dimension(), e2.space_dimension()),
                      r);
  e -= e2;
  return Congruence(e, 1, Recycle_Input());
}

void
PPL::Congruence::throw_invalid_argument(const char* const method,
                                        const char* const message) const {
  std::ostringstream s;
  s << "PPL::Congruence::" << method << ":" << std::endl
    << message;
  throw std::invalid_argument(s.str());
}

void
PPL::Congruence::throw_dimension_incompatible(const char* const method,
                                              const char* const v_name,
                                              const Variable v) const {
  // Report the two admitted dimensions through the common exception builder,
  // so this overload retains the diagnostic format used by other checks.
  std::ostringstream s;
  s << "this->space_dimension() == " << space_dimension() << ", "
    << v_name << ".space_dimension() == " << v.space_dimension() << ".";
  const std::string str = s.str();
  throw_invalid_argument(method, str.c_str());
}

/*! \brief Writes an affine equality, with a modulus suffix when proper.

  Use the active Variable formatter and print the negated constant on the
  right. Return the supplied stream without a newline. Coefficient negations
  must be representable; output failure can leave a partial presentation.

  \relates Parma_Polyhedra_Library::Congruence
*/
std::ostream&
PPL::IO_Operators::operator<<(std::ostream& s, const Congruence& c) {
  // Print the affine relation with implicit unit coefficients and a modulus
  // suffix only for a proper congruence, using the active variable formatter.
  const dimension_type num_variables = c.space_dimension();
  PPL_DIRTY_TEMP_COEFFICIENT(cv);
  bool first = true;
  const Congruence::expr_type c_e = c.expression();
  {
    Congruence::expr_type::const_iterator i = c_e.begin();
    for (Congruence::expr_type::const_iterator i_end = c_e.lower_bound(Variable(num_variables));
         i != i_end; ++i) {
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
  }
  if (first) {
    s << Coefficient_zero();
  }
  s << " = " << -c.inhomogeneous_term();
  if (c.is_proper_congruence()) {
    s << " (mod " << c.modulus() << ")";
  }
  return s;
}

bool
PPL::Congruence::is_tautological() const {
  if (is_equality()) {
    return (inhomogeneous_term() == 0) && expr.all_homogeneous_terms_are_zero();
  }
  return (inhomogeneous_term() % modulus() == 0) && expr.all_homogeneous_terms_are_zero();
}

bool
PPL::Congruence::is_inconsistent() const {
  if (is_equality()) {
    return (inhomogeneous_term() != 0) && expr.all_homogeneous_terms_are_zero();
  }

  return (inhomogeneous_term() % modulus() != 0) && expr.all_homogeneous_terms_are_zero();
}

void
PPL::Congruence::ascii_dump(std::ostream& s) const {
  expr.ascii_dump(s);
  s << " m " << modulus_ << std::endl;
}

PPL_OUTPUT_DEFINITIONS(Congruence)

bool
PPL::Congruence::ascii_load(std::istream& s) {
  // Read the expression, the exact modulus marker and a nonnegative modulus.
  // Failure may occur after part of the stored representation has been replaced.
  if (!expr.ascii_load(s)) {
    return false;
  }

  std::string str;
  if (!(s >> str) || (str != "m")) {
    return false;
  }

  if (!(s >> modulus_) || modulus_ < 0) {
    return false;
  }

  PPL_ASSERT(OK());
  return true;
}

bool
PPL::Congruence::OK() const {
  // Modulus check.
  if (modulus() < 0) {
#ifndef NDEBUG
    std::cerr << "Congruence has a negative modulus " << modulus() << "."
              << std::endl;
#endif
    return false;
  }

  // All tests passed.
  return true;
}

PPL_TLS const PPL::Congruence* PPL::Congruence::zero_dim_false_p = nullptr;
PPL_TLS const PPL::Congruence* PPL::Congruence::zero_dim_integrality_p = nullptr;

void
PPL::Congruence::initialize() {
  PPL_ASSERT(zero_dim_false_p == nullptr);
  PPL_ASSERT(zero_dim_integrality_p == nullptr);
  std::unique_ptr<const Congruence> zero_dim_false(
    new Congruence((Linear_Expression::zero() %= Coefficient(-1)) / 0));
  std::unique_ptr<const Congruence> zero_dim_integrality(
    new Congruence(Linear_Expression::zero() %= Coefficient(-1)));
  zero_dim_false_p = zero_dim_false.release();
  zero_dim_integrality_p = zero_dim_integrality.release();
}

void
PPL::Congruence::finalize() {
  PPL_ASSERT(zero_dim_false_p != nullptr);
  delete zero_dim_false_p;
  zero_dim_false_p = nullptr;

  PPL_ASSERT(zero_dim_integrality_p != nullptr);
  delete zero_dim_integrality_p;
  zero_dim_integrality_p = nullptr;
}
