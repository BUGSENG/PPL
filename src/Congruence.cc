/* Congruence class implementation (non-inline functions).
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
#include <vector>
#include <algorithm>
#include <numeric>
#include <limits>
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

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  // Clear the denominator, substitute and normalize as one exact operation.
  // In particular, the old target coefficient is replaced, never briefly
  // added to its replacement, and a proper constant admits a residue.
  using Implementation::Exact_Arithmetic;
  const dimension_type columns = space_dimension() + 1;
  std::vector<Exact_Arithmetic> values(columns);
  Exact_Arithmetic modulus(modulus_);
  modulus.multiply(denominator);
  bool small = modulus.is_small();
  for (dimension_type index = 0; index != columns; ++index) {
    Exact_Arithmetic value;
    if (index != v.space_dimension()) {
      value.add_product(expr.get(index), denominator);
    }
    if (index <= replacement_expr.space_dimension()) {
      value.add_product(replacement_expr.get(index), c);
    }
    small = small && value.is_small();
    values[index] = std::move(value);
  }
  Linear_Expression result(representation());
  result.set_space_dimension(space_dimension());
  Coefficient result_modulus;
  using Native = std::remove_cvref_t<decltype(Coefficient().raw_value())>;
  // Preserve the documented unreduced affine expression and modulus when
  // they are admitted. Primitive/residue normalization extends only cases
  // whose complete unreduced representation would exceed the profile.
  if (small && modulus.small_value() >= 0
      && modulus.small_value() <= std::numeric_limits<Native>::max()
      && std::all_of(values.begin(), values.end(), [](const auto& value) {
           return value.small_value() >= std::numeric_limits<Native>::min()
             && value.small_value() <= std::numeric_limits<Native>::max();
         })) {
    for (dimension_type index = 0; index != columns; ++index) {
      Coefficient value;
      values[index].assign_to(value);
      result.set(index, value);
    }
    modulus.assign_to(result_modulus);
    swap(expr, result);
    swap(modulus_, result_modulus);
    return;
  }
  if (small && modulus.small_value() >= 0) {
    int64_t constant = values[0].small_value();
    const int64_t period = modulus.small_value();
    if (period != 0) {
      constant %= period;
      if (constant < 0) constant += period;
    }
    const auto magnitude = [](int64_t value) -> uint64_t {
      return value < 0 ? uint64_t(0) - uint64_t(value) : uint64_t(value);
    };
    uint64_t common = std::gcd(uint64_t(period), magnitude(constant));
    for (dimension_type index = 1; index != columns; ++index) {
      common = std::gcd(common, magnitude(values[index].small_value()));
    }
    if (common <= uint64_t(std::numeric_limits<int64_t>::max())) {
      const int64_t divisor = common > 1 ? static_cast<int64_t>(common) : 1;
      for (dimension_type index = 0; index != columns; ++index) {
        Coefficient value;
        assign_r(value, (index == 0 ? constant : values[index].small_value())
                          / divisor, ROUND_NOT_NEEDED);
        result.set(index, value);
      }
      assign_r(result_modulus, period / divisor, ROUND_NOT_NEEDED);
      swap(expr, result);
      swap(modulus_, result_modulus);
      return;
    }
  }
  mpz_class period, constant, common, value;
  modulus.export_to(period);
  values[0].export_to(constant);
  if (period != 0) {
    mpz_mod(constant.get_mpz_t(), constant.get_mpz_t(), period.get_mpz_t());
  }
  mpz_gcd(common.get_mpz_t(), constant.get_mpz_t(), period.get_mpz_t());
  for (dimension_type index = 1; index != columns; ++index) {
    values[index].export_to(value);
    mpz_gcd(common.get_mpz_t(), common.get_mpz_t(), value.get_mpz_t());
  }
  if (common == 0) common = 1;
  for (dimension_type index = 0; index != columns; ++index) {
    if (index == 0) value = constant;
    else values[index].export_to(value);
    mpz_divexact(value.get_mpz_t(), value.get_mpz_t(), common.get_mpz_t());
    Coefficient admitted;
    assign_r(admitted, value, ROUND_NOT_NEEDED);
    result.set(index, admitted);
  }
  assign_r(result_modulus, mpz_class(period / common), ROUND_NOT_NEEDED);
  swap(expr, result);
  swap(modulus_, result_modulus);
#else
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
#endif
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

/* @satisfies PPL-SPEC-000141 */
void
PPL::Congruence::throw_invalid_argument(const char* const method,
                                        const char* const message) const {
  std::ostringstream s;
  s << "PPL::Congruence::" << method << ":" << std::endl
    << message;
  throw std::invalid_argument(s.str());
}

/* @satisfies PPL-SPEC-000141 */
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
  for (auto i = c_e.begin(),
        i_end = c_e.lower_bound(Variable(num_variables)); i != i_end; ++i) {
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

/* @satisfies PPL-SPEC-000153 */
void
PPL::Congruence::ascii_dump(std::ostream& s) const {
  expr.ascii_dump(s);
  s << " m " << modulus_ << std::endl;
}

/* @satisfies PPL-SPEC-000153 */
/*! \fn void Parma_Polyhedra_Library::Congruence::print() const
    \brief Write the readable value to \c std::cerr without a newline.
    @satisfies PPL-SPEC-000154
*/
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

/* @satisfies PPL-SPEC-000142 */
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

/* @satisfies PPL-SPEC-000142 */
void
PPL::Congruence::finalize() {
  PPL_ASSERT(zero_dim_false_p != nullptr);
  delete zero_dim_false_p;
  zero_dim_false_p = nullptr;

  PPL_ASSERT(zero_dim_integrality_p != nullptr);
  delete zero_dim_integrality_p;
  zero_dim_integrality_p = nullptr;
}
