/* Installed concrete-expression and affine-store interfaces.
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
site: http://bugseng.com/products/ppl/ . */

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_EXPRESSION_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#define PPL_TEST_EXPRESSION_PUBLIC_HEADER 1
#include "expressionprotocolfixture.hh"
#include <iostream>
namespace PPL = Parma_Polyhedra_Library;

namespace {

using Target = PPL_Test_Expression::Target;
using I = PPL::Rational_Interval;
using F = PPL::Linear_Form<I>;
using Store = std::map<PPL::dimension_type, F>;

class Oracle final : public PPL::FP_Oracle<Target, I> {
public:
  bool
  get_interval(PPL::dimension_type coordinate, I& out) const override {
    if (coordinate != 1) {
      return false;
    }
    out = I(mpq_class(3, 7));
    return true;
  }

  bool
  get_fp_constant_value(const PPL::Floating_Point_Constant<Target>& x,
                        I& out) const override {
    out = x.value;
    return true;
  }

  bool
  get_integer_expr_value(const PPL::Concrete_Expression<Target>& x,
                         I& out) const override {
    if (!x.template is<PPL::Integer_Constant>()) {
      return false;
    }
    out = x.template as<PPL::Integer_Constant>()->value;
    return true;
  }

  bool
  get_associated_dimensions(
    const PPL::Approximable_Reference<Target>& x,
    std::set<PPL::dimension_type>& out) const override {
    out = x.dimensions;
    return true;
  }
};

/*! @verifies PPL-SPEC-000981 Checks modeled 128-bit metadata through the
   installed header.
    @verifies PPL-SPEC-000982 Checks modeled IBM_DOUBLE metadata independently
   of numerical availability.
    @verifies PPL-SPEC-000983 Checks category replacement and independent
   copies.
    @verifies PPL-SPEC-000984 Instantiates the required target adapters.
    @verifies PPL-SPEC-000985 Checks matching target kind/cast identity.
    @verifies PPL-SPEC-000986 Exercises the typed rational oracle callbacks.
    @verifies PPL-SPEC-000987 Checks coordinate-set ownership and identity.
    @verifies PPL-SPEC-000988 Invalidates dependent store entries.
    @verifies PPL-SPEC-000989 Assigns through a same-store borrowed donor.
    @verifies PPL-SPEC-000990 Joins independently owned stores.
*/
bool
installed_expression_interfaces() {
  const auto integer = PPL::Concrete_Expression_Type::bounded_integer(
    PPL::BITS_128, PPL::UNSIGNED, PPL::OVERFLOW_WRAPS);
  auto type = integer;
  const auto copy = type;
  type = PPL::Concrete_Expression_Type::floating_point(PPL::IBM_DOUBLE);
  if (!copy.OK() || copy.bounded_integer_type_width() != PPL::BITS_128 ||
      !type.OK() || type.floating_point_format() != PPL::IBM_DOUBLE) {
    return false;
  }
  PPL::Integer_Constant<Target> i(
    integer, mpz_class("1267650600228229401496703205377"));
  PPL::Floating_Point_Constant<Target> c(type, I(mpq_class(3, 7)));
  PPL::Approximable_Reference<Target> r(type, {1, 4});
  PPL::Binary_Operator<Target> b(type, PPL::Binary_Operator<Target>::ADD, &c,
                                 &r);
  PPL::Unary_Operator<Target> u(type, PPL::Unary_Operator<Target>::UMINUS,
                                &b);
  PPL::Cast_Operator<Target> cast(type, &i);
  const PPL::Concrete_Expression<Target>& base = b;
  if (!base.template is<PPL::Binary_Operator>() ||
      base.template as<PPL::Binary_Operator>() != &b ||
      b.left_hand_side() != &c || b.right_hand_side() != &r ||
      u.argument() != &b || cast.argument() != &i) {
    return false;
  }
  Oracle oracle;
  I out;
  std::set<PPL::dimension_type> associated;
  if (!oracle.get_interval(1, out) || out != I(mpq_class(3, 7)) ||
      oracle.get_interval(2, out) || !oracle.get_fp_constant_value(c, out) ||
      out != c.value || !oracle.get_integer_expr_value(i, out) ||
      out != I(i.value) || !oracle.get_associated_dimensions(r, associated) ||
      associated != std::set<PPL::dimension_type>({1, 4})) {
    return false;
  }
  Store store = {
    {0, F{PPL::Variable(1)}}, {1, F{I(7)}}, {4, F{PPL::Variable(0)}}};
  PPL::affine_form_image(store, PPL::Variable(0), store.at(1));
  if (store.size() != 2 || store.at(0) != F(I(7)) || store.at(1) != F(I(7))) {
    return false;
  }
  store.emplace(4, F{PPL::Variable(1)});
  PPL::discard_occurrences(store, PPL::Variable(1));
  Store other = {{0, F{I(7)}}, {1, F{I(9)}}, {8, F{I(7)}}};
  PPL::upper_bound_assign(store, other);
  return store.size() == 1 && store.at(0) == F(I(7)) && other.size() == 3;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#if PPL_SUPPORTED_DOUBLE
using Native_Number = double;
#elif PPL_SUPPORTED_FLOAT
using Native_Number = float;
#else
using Native_Number = long double;
#endif
struct Native_Policy : public PPL::Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

using NI =
  PPL::Interval<Native_Number,
                PPL::Interval_Info_Bitset<unsigned int, Native_Policy>>;
using NF = PPL::Linear_Form<NI>;

class Native_Oracle final : public PPL::FP_Oracle<Target, NI> {
public:
  bool
  get_interval(PPL::dimension_type id, NI& out) const override {
    if (id > 1) {
      return false;
    }
    out = NI(id == 0 ? 1 : 2);
    return true;
  }

  bool
  get_fp_constant_value(const PPL::Floating_Point_Constant<Target>& x,
                        NI& out) const override {
    out = NI(x.value.lower());
    out.join_assign(x.value.upper());
    return true;
  }

  bool
  get_integer_expr_value(const PPL::Concrete_Expression<Target>& x,
                         NI& out) const override {
    if (!x.template is<PPL::Integer_Constant>()) {
      return false;
    }
    out = NI(x.template as<PPL::Integer_Constant>()->value);
    return true;
  }

  bool
  get_associated_dimensions(
    const PPL::Approximable_Reference<Target>& x,
    std::set<PPL::dimension_type>& out) const override {
    out = x.dimensions;
    return true;
  }
};

bool
value_at_one_two(const NF& form, long numerator, long denominator = 1) {
  NI value = form.inhomogeneous_term();
  value += form.coefficient(PPL::Variable(0));
  NI second = form.coefficient(PPL::Variable(1));
  second *= NI(2);
  value += second;
  return value.contains(mpq_class(numerator, denominator));
}

/*! @verifies PPL-SPEC-000991 Uses the installed target-adapted numerical
   interface.
    @verifies PPL-SPEC-000992 Copies an oracle-interpreted constant leaf.
    @verifies PPL-SPEC-000993 Checks unary signs and explicit unsupported
   dispatch.
    @verifies PPL-SPEC-000994 Calls addition through the helper and general
   dispatcher.
    @verifies PPL-SPEC-000995 Calls the public subtraction helper.
    @verifies PPL-SPEC-000996 Calls the public multiplication helper.
    @verifies PPL-SPEC-000997 Calls the public division helper.
    @verifies PPL-SPEC-000998 Casts modeled 128-bit integer and floating
   nodes.
    @verifies PPL-SPEC-000999 Exercises symbolic references and a
   multiple-identity hull.
*/
bool
installed_numerical_expression_interfaces() {
  const auto type =
    PPL::Concrete_Expression_Type::floating_point(PPL::IEEE754_SINGLE);
  const PPL::Floating_Point_Constant<Target> constant(type, I(2));
  const PPL::Approximable_Reference<Target> x(type, {0}), y(type, {1}),
    either(type, {0, 1});
  const std::map<PPL::dimension_type, NF> store;
  Native_Oracle oracle;
  NF out;
  if (!PPL::linearize(constant, oracle, store, out) ||
      out.space_dimension() != 0 || out.inhomogeneous_term() != NI(2)) {
    return false;
  }
  const PPL::Unary_Operator<Target> negative(
    type, PPL::Unary_Operator<Target>::UMINUS, &x);
  if (!PPL::linearize(negative, oracle, store, out) ||
      !value_at_one_two(out, -1)) {
    return false;
  }
  const PPL::Binary_Operator<Target> sum(
    type, PPL::Binary_Operator<Target>::ADD, &x, &y);
  if (!PPL::add_linearize(sum, oracle, store, out) ||
      !value_at_one_two(out, 3)) {
    return false;
  }
  NF dispatched;
  if (!PPL::linearize(sum, oracle, store, dispatched) || dispatched != out) {
    return false;
  }
  const PPL::Binary_Operator<Target> difference(
    type, PPL::Binary_Operator<Target>::SUB, &x, &y);
  if (!PPL::sub_linearize(difference, oracle, store, out) ||
      !value_at_one_two(out, -1)) {
    return false;
  }
  const PPL::Binary_Operator<Target> product(
    type, PPL::Binary_Operator<Target>::MUL, &x, &y);
  if (!PPL::mul_linearize(product, oracle, store, out) ||
      !value_at_one_two(out, 2)) {
    return false;
  }
  const PPL::Binary_Operator<Target> quotient(
    type, PPL::Binary_Operator<Target>::DIV, &x, &y);
  if (!PPL::div_linearize(quotient, oracle, store, out) ||
      !value_at_one_two(out, 1, 2)) {
    return false;
  }
  const PPL::Binary_Operator<Target> remainder(
    type, PPL::Binary_Operator<Target>::REM, &x, &y);
  if (PPL::linearize(remainder, oracle, store, out)) {
    return false;
  }
  const PPL::Integer_Constant<Target> integer(
    PPL::Concrete_Expression_Type::bounded_integer(
      PPL::BITS_128, PPL::UNSIGNED, PPL::OVERFLOW_IMPOSSIBLE),
    mpz_class(16777217));
  const PPL::Cast_Operator<Target> integer_cast(type, &integer);
  if (!PPL::cast_linearize(integer_cast, oracle, store, out) ||
      !value_at_one_two(out, 16777216)) {
    return false;
  }
  const PPL::Cast_Operator<Target> widening(
    PPL::Concrete_Expression_Type::floating_point(PPL::IEEE754_QUAD),
    &constant);
  if (!PPL::linearize(widening, oracle, store, out) || out != NF(NI(2))) {
    return false;
  }
  return PPL::linearize(either, oracle, store, out) &&
         out.space_dimension() == 0 &&
         out.inhomogeneous_term().lower() == 1 &&
         out.inhomogeneous_term().upper() == 2;
}
#endif
} // namespace

int
main() {
#ifdef PPL_EXPRESSION_MANUAL_INITIALIZATION
  PPL::initialize();
#endif
  bool passed = installed_expression_interfaces();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  passed = passed && installed_numerical_expression_interfaces();
#endif
#ifdef PPL_EXPRESSION_MANUAL_INITIALIZATION
  PPL::finalize();
#endif
  if (!passed) {
    std::cerr << "Installed expression interfaces failed.\n";
  }
  return passed ? 0 : 1;
}
