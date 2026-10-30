/* Installed public interval-linear-form construction and algebra.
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

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_LINEAR_FORM_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <cmath>
#include <iostream>
#include <sstream>
#include <type_traits>
namespace PPL = Parma_Polyhedra_Library;

namespace {

using I = PPL::Rational_Interval;
using F = PPL::Linear_Form<I>;

bool
point(const I& v, const mpq_class& q) {
  return v.OK() && v.is_singleton() && v.lower() == q && v.upper() == q;
}

/*! @verifies PPL-SPEC-000921 Uses independent interval coefficient values
   under supported initialized lifetimes.
    @verifies PPL-SPEC-000922 Constructs literal zero and interval constants.
    @verifies PPL-SPEC-000923 Constructs variable forms and equal-variable
   differences.
    @verifies PPL-SPEC-000924 Converts a sparse integer expression.
    @verifies PPL-SPEC-000925 Copies and assigns independent owned forms.
    @verifies PPL-SPEC-000926 Uses public dimension and const coefficient
   views.
    @verifies PPL-SPEC-000927 Exercises unary copies and coefficient negation.
    @verifies PPL-SPEC-000928 Adds forms through returning and compound
   interfaces.
    @verifies PPL-SPEC-000929 Subtracts forms with retained dimensions.
    @verifies PPL-SPEC-000930 Exercises variable extension and reflected
   subtraction.
    @verifies PPL-SPEC-000931 Exercises interval translations in both operand
   orders.
    @verifies PPL-SPEC-000932 Multiplies with independent scalar operands.
    @verifies PPL-SPEC-000933 Divides by an admitted nonzero scalar.
    @verifies PPL-SPEC-000934 Compares equal values with different zero tails.
    @verifies PPL-SPEC-000935 Exchanges owned values with both swap forms.
    @verifies PPL-SPEC-000936 Checks integrity and finite-bound
   classification.
    @verifies PPL-SPEC-000937 Round-trips the interval machine representation.
    @verifies PPL-SPEC-000938 Checks literal affine composition and stream
   identity.
    @verifies PPL-SPEC-000939 Checks public memory identities.
*/
bool
installed_interval_linear_form_interface() {
  static_assert(std::is_same_v<decltype(std::declval<const F&>().coefficient(
                                 PPL::Variable(0))),
                               const I&>);
  const I two(mpq_class(2));
  F zero, constant(two), variable{PPL::Variable(2)};
  if (zero.space_dimension() != 0 || !point(zero.inhomogeneous_term(), 0) ||
      constant.space_dimension() != 0 ||
      !point(constant.inhomogeneous_term(), 2) ||
      variable.space_dimension() != 3 ||
      !point(variable.coefficient(PPL::Variable(2)), 1)) {
    return false;
  }
  PPL::Linear_Expression expression(PPL::SPARSE);
  expression.set_space_dimension(3);
  expression.set_coefficient(PPL::Variable(0), 3);
  expression.set_coefficient(PPL::Variable(2), -2);
  expression.set_inhomogeneous_term(5);
  const F source(expression);
  F copied(source), assigned;
  assigned = source;
  copied += two;
  if (!point(source.inhomogeneous_term(), 5) ||
      !point(copied.inhomogeneous_term(), 7) || assigned != source) {
    return false;
  }
  F work = (+source) + (-source);
  if (work != zero || work.space_dimension() != 3) {
    return false;
  }
  work = source;
  work.negate();
  if (work != -source) {
    return false;
  }
  work = source + source;
  work -= source;
  if (work != source) {
    return false;
  }
  work = source;
  work += source;
  if (work != source + source) {
    return false;
  }
  work = source - PPL::Variable(0);
  work += PPL::Variable(0);
  work -= PPL::Variable(2);
  work += PPL::Variable(2);
  if (work != source ||
      PPL::Variable(0) + source != source + PPL::Variable(0) ||
      PPL::Variable(0) - source != -(source - PPL::Variable(0))) {
    return false;
  }
  work = source + two;
  work -= two;
  work += two;
  if (work != two + source || source - two != -(two - source)) {
    return false;
  }
  work = two * source;
  work /= two;
  work *= two;
  if (work != source * two) {
    return false;
  }
  const F cancelled = PPL::operator- <I>(PPL::Variable(2), PPL::Variable(2));
  if (cancelled != zero || zero != cancelled ||
      cancelled.space_dimension() != 3) {
    return false;
  }
  F a(source), b(two);
  a.m_swap(b);
  if (a != constant || b != source) {
    return false;
  }
  PPL::swap(a, b);
  PPL::swap(a, a);
  if (a != source || b != constant) {
    return false;
  }
  if (!source.OK() || source.overflows() ||
      !point(source.coefficient(PPL::Variable(31)), 0) ||
      source.total_memory_in_bytes() !=
        sizeof(source) + source.external_memory_in_bytes()) {
    return false;
  }
  std::ostringstream dump;
  source.ascii_dump(dump);
  F restored;
  std::istringstream input(dump.str());
  if (!restored.ascii_load(input) || restored != source ||
      restored.space_dimension() != 3) {
    return false;
  }
  using PPL::IO_Operators::operator<<;
  std::ostringstream text;
  return &(text << source) == &text && text.str() == "3*A + -2*C + 5";
}
#if PPL_SUPPORTED_DOUBLE
struct Native_Policy : public PPL::Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

using Native_Info = PPL::Interval_Info_Bitset<unsigned int, Native_Policy>;
using N = PPL::Interval<double, Native_Info>;
using NF = PPL::Linear_Form<N>;
struct Target;

class Oracle final : public PPL::FP_Oracle<Target, N> {
public:
  bool
  get_interval(PPL::dimension_type, N&) const override {
    return false;
  }

  bool
  get_fp_constant_value(const PPL::Floating_Point_Constant<Target>&,
                        N&) const override {
    return false;
  }

  bool
  get_integer_expr_value(const PPL::Concrete_Expression<Target>&,
                         N&) const override {
    return false;
  }

  bool
  get_associated_dimensions(const PPL::Approximable_Reference<Target>&,
                            std::set<PPL::dimension_type>&) const override {
    return false;
  }
};
#endif
/*! @verifies PPL-SPEC-000940 Evaluates a constant form without a coordinate
   query.
    @verifies PPL-SPEC-000941 Checks the public binary32 relative-error unit
   on a finite constant.
*/
bool
installed_native_linear_form_interface() {
#if PPL_SUPPORTED_DOUBLE
  const NF source(N(7));
  Oracle oracle;
  N interval;
  NF error{PPL::Variable(2)};
  if (!source.intervalize(oracle, interval) || interval != N(7)) {
    return false;
  }
  source.relative_error(PPL::IEEE754_SINGLE, error);
  const double bound = 7 * std::ldexp(1.0, -23);
  return error.space_dimension() == 0 &&
         error.inhomogeneous_term().lower() == -bound &&
         error.inhomogeneous_term().upper() == bound;
#else
  return true;
#endif
}
} // namespace

int
main() {
#ifdef PPL_LINEAR_FORM_MANUAL_INITIALIZATION
  PPL::initialize();
#endif
  const bool passed = installed_interval_linear_form_interface() &&
                      installed_native_linear_form_interface();
#ifdef PPL_LINEAR_FORM_MANUAL_INITIALIZATION
  PPL::finalize();
#endif
  if (!passed) {
    std::cerr << "Installed interval linear-form interface failed.\n";
  }
  return passed ? 0 : 1;
}
