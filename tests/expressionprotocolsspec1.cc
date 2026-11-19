/* Concrete-expression metadata, adapter and oracle interface contracts.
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

#include "ppl-config.h"
#include "expressionprotocolfixture.hh"
#include <array>
#include <map>
#include <type_traits>
#include <iostream>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
  @verifies PPL-SPEC-000986
  @verifies PPL-SPEC-000987
*/
using Target = PPL_Test_Expression::Target;
/*!
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
*/
using Base = Concrete_Expression<Target>;
/*!
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
*/
using Binary = Binary_Operator<Target>;
/*!
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
*/
using Unary = Unary_Operator<Target>;
/*!
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
*/
using Cast = Cast_Operator<Target>;
/*!
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
  @verifies PPL-SPEC-000986
*/
using Integer = Integer_Constant<Target>;
/*!
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
  @verifies PPL-SPEC-000986
*/
using Constant = Floating_Point_Constant<Target>;
/*!
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
  @verifies PPL-SPEC-000987
*/
using Reference = Approximable_Reference<Target>;
/*!
  @verifies PPL-SPEC-000981
*/
const std::array<Bounded_Integer_Type_Width, 5> widths = {
  {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}};
/*!
  @verifies PPL-SPEC-000982
  @verifies PPL-SPEC-000983
*/
const std::array<Floating_Point_Format, 7> formats = {
  {IEEE754_HALF, IEEE754_SINGLE, IEEE754_DOUBLE, IEEE754_QUAD,
   INTEL_DOUBLE_EXTENDED, IBM_SINGLE, IBM_DOUBLE}};

/*! @verifies PPL-SPEC-000981 Checks all named modeled integer attributes,
 * including 128 bits without native 128-bit arithmetic. */
bool
modeled_integer_attributes_are_host_independent() {
  for (auto width : widths) {
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      for (auto overflow :
           {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED, OVERFLOW_IMPOSSIBLE}) {
        const auto type = Concrete_Expression_Type::bounded_integer(
          width, representation, overflow);
        if (!type.OK() || !type.is_bounded_integer() ||
            type.is_floating_point() ||
            type.bounded_integer_type_width() != width ||
            type.bounded_integer_type_representation() != representation ||
            type.bounded_integer_type_overflow() != overflow) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000982 Checks every modeled format without using host
 * arithmetic in that format. */
bool
modeled_float_attributes_are_host_independent() {
  for (auto format : formats) {
    const auto type = Concrete_Expression_Type::floating_point(format);
    if (!type.OK() || type.is_bounded_integer() ||
        !type.is_floating_point() || type.floating_point_format() != format) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000983 Checks independent type copies,
 * assignment/category replacement and named/in-range diagnostic values. */
bool
metadata_copies_assignment_and_diagnostics() {
  const auto original = Concrete_Expression_Type::bounded_integer(
    BITS_128, SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);
  for (auto format : formats) {
    auto a = original;
    const auto b = a;
    a = Concrete_Expression_Type::floating_point(format);
    if (!a.OK() || a.is_bounded_integer() ||
        a.floating_point_format() != format || !b.OK() ||
        !b.is_bounded_integer() ||
        b.bounded_integer_type_width() != BITS_128) {
      return false;
    }
    auto* same = &a;
    if (&(*same = a) != same || a.floating_point_format() != format) {
      return false;
    }
    a = original;
    if (!a.is_bounded_integer() ||
        a.bounded_integer_type_overflow() != OVERFLOW_WRAPS) {
      return false;
    }
  }
  for (unsigned width : {0U, 24U, 255U}) {
    if (Concrete_Expression_Type::bounded_integer(
          static_cast<Bounded_Integer_Type_Width>(width), UNSIGNED,
          OVERFLOW_IMPOSSIBLE)
          .OK()) {
      return false;
    }
  }
  if (Concrete_Expression_Type::bounded_integer(
        BITS_32, UNSIGNED, static_cast<Bounded_Integer_Type_Overflow>(3))
        .OK()) {
    return false;
  }
  return !Concrete_Expression_Type::floating_point(
            static_cast<Floating_Point_Format>(7))
            .OK();
}

/*!
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
*/
template <typename Derived>
bool
correct_kind_and_cast_identity(Derived& node) {
  Base& base = node;
  const Base& view = node;
  const bool expected[] = {
    static_cast<Concrete_Expression_Kind>(Derived::KIND) == Binary::KIND,
    static_cast<Concrete_Expression_Kind>(Derived::KIND) == Unary::KIND,
    static_cast<Concrete_Expression_Kind>(Derived::KIND) == Cast::KIND,
    static_cast<Concrete_Expression_Kind>(Derived::KIND) == Integer::KIND,
    static_cast<Concrete_Expression_Kind>(Derived::KIND) == Constant::KIND,
    static_cast<Concrete_Expression_Kind>(Derived::KIND) == Reference::KIND};
  const bool actual[] = {base.template is<Binary_Operator>(),
                         base.template is<Unary_Operator>(),
                         base.template is<Cast_Operator>(),
                         base.template is<Integer_Constant>(),
                         base.template is<Floating_Point_Constant>(),
                         base.template is<Approximable_Reference>()};
  for (unsigned i = 0; i < 6; ++i) {
    if (actual[i] != expected[i]) {
      return false;
    }
  }
  if constexpr (std::is_same_v<Derived, Binary>) {
    return base.template as<Binary_Operator>() == &node &&
           view.template as<Binary_Operator>() == &node;
  } else if constexpr (std::is_same_v<Derived, Unary>) {
    return base.template as<Unary_Operator>() == &node &&
           view.template as<Unary_Operator>() == &node;
  } else if constexpr (std::is_same_v<Derived, Cast>) {
    return base.template as<Cast_Operator>() == &node &&
           view.template as<Cast_Operator>() == &node;
  } else if constexpr (std::is_same_v<Derived, Integer>) {
    return base.template as<Integer_Constant>() == &node &&
           view.template as<Integer_Constant>() == &node;
  } else if constexpr (std::is_same_v<Derived, Constant>) {
    return base.template as<Floating_Point_Constant>() == &node &&
           view.template as<Floating_Point_Constant>() == &node;
  } else {
    return base.template as<Approximable_Reference>() == &node &&
           view.template as<Approximable_Reference>() == &node;
  }
}

/*! @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985 Checks distinct nonconsecutive kind/operator
   identities and const/mutable borrowed downcast addresses. */
bool
target_adapters_preserve_children_types_and_node_identity() {
  const auto fp = Concrete_Expression_Type::floating_point(IEEE754_QUAD);
  const auto integer = Concrete_Expression_Type::bounded_integer(
    BITS_128, UNSIGNED, OVERFLOW_IMPOSSIBLE);
  Integer i(integer, mpz_class("1267650600228229401496703205377"));
  Constant f(fp, Rational_Interval(mpq_class(3, 7)));
  Reference r(fp, {0, 7});
  Binary b(fp, Binary::ADD, &f, &r);
  Unary u(fp, Unary::UMINUS, &b);
  Cast c(fp, &i);
  static_assert(std::is_same_v<decltype(std::declval<const Base&>()
                                          .template as<Binary_Operator>()),
                               const Binary*>);
  if (b.left_hand_side() != &f || b.right_hand_side() != &r ||
      u.argument() != &b || c.argument() != &i ||
      b.binary_operator() != Binary::ADD ||
      u.unary_operator() != Unary::UMINUS ||
      b.type().floating_point_format() != IEEE754_QUAD ||
      i.type().bounded_integer_type_width() != BITS_128) {
    return false;
  }
  return correct_kind_and_cast_identity(i) &&
         correct_kind_and_cast_identity(f) &&
         correct_kind_and_cast_identity(r) &&
         correct_kind_and_cast_identity(b) &&
         correct_kind_and_cast_identity(u) &&
         correct_kind_and_cast_identity(c) &&
         i.value == mpz_class("1267650600228229401496703205377") &&
         f.value.contains(mpq_class(3, 7));
}

/*!
  @verifies PPL-SPEC-000986
  @verifies PPL-SPEC-000987
*/
class Oracle final : public FP_Oracle<Target, Rational_Interval> {
public:
  std::map<dimension_type, Rational_Interval> coordinates;
  mutable std::array<unsigned, 4> calls = {{0, 0, 0, 0}};
  bool refuse = false;

  /*! \brief
    Count a coordinate query and look up its stored interval.

    An unsuccessful query leaves out unchanged.

    \return
    False on refusal or an absent coordinate; true after supplying the
    interval.

    \param id
    Coordinate identifier.

    \param[out] out
    Destination for the stored interval on success.

    @verifies PPL-SPEC-000986
    @verifies PPL-SPEC-000987
  */
  bool
  get_interval(dimension_type id, Rational_Interval& out) const override {
    ++calls[0];
    const auto i = coordinates.find(id);
    if (refuse || i == coordinates.end()) {
      return false;
    }
    out = i->second;
    return true;
  }

  /*! \brief
    Count a floating-value query and apply the oracle refusal gate.

    A refused query leaves out unchanged.

    \return
    False on configured refusal; true after supplying the interval.

    \param expression
    Constant carrying the requested rational interval.

    \param[out] out
    Destination for expression.value on success.

    @verifies PPL-SPEC-000986
    @verifies PPL-SPEC-000987
  */
  bool
  get_fp_constant_value(const Constant& expression,
                        Rational_Interval& out) const override {
    ++calls[1];
    if (refuse) {
      return false;
    }
    out = expression.value;
    return true;
  }

  /*! \brief
    Count an integer-value query and check its expression kind.

    An unsuccessful query leaves out unchanged.

    \return
    False on refusal or a different expression kind; true after supplying
    the value.

    \param expression
    Expression that must be an Integer_Constant.

    \param[out] out
    Destination for the constant value on success.

    @verifies PPL-SPEC-000986
    @verifies PPL-SPEC-000987
  */
  bool
  get_integer_expr_value(const Base& expression,
                         Rational_Interval& out) const override {
    ++calls[2];
    if (refuse || !expression.template is<Integer_Constant>()) {
      return false;
    }
    out = expression.template as<Integer_Constant>()->value;
    return true;
  }

  /*! \brief
    Count a dimension-set query and apply the oracle refusal gate.

    A refused query leaves out unchanged.

    \return
    False on configured refusal; true after supplying the set.

    \param expression
    Reference carrying the requested dimension set.

    \param[out] out
    Destination for expression.dimensions on success.

    @verifies PPL-SPEC-000986
    @verifies PPL-SPEC-000987
  */
  bool
  get_associated_dimensions(const Reference& expression,
                            std::set<dimension_type>& out) const override {
    ++calls[3];
    if (refuse) {
      return false;
    }
    out = expression.dimensions;
    return true;
  }
};

/*! @verifies PPL-SPEC-000986 Checks typed abstract oracle callbacks, exact
 * rational results and refusal/recovery without native floating-point
 * evaluation. */
bool
oracle_value_queries_are_explicit_and_typed() {
  static_assert(std::is_abstract_v<FP_Oracle<Target, Rational_Interval>>);
  static_assert(
    !std::is_destructible_v<FP_Oracle<Target, Rational_Interval>>);
  static_assert(
    !std::has_virtual_destructor_v<FP_Oracle<Target, Rational_Interval>>);
  const auto fp = Concrete_Expression_Type::floating_point(IBM_DOUBLE);
  const auto type = Concrete_Expression_Type::bounded_integer(
    BITS_128, UNSIGNED, OVERFLOW_IMPOSSIBLE);
  const Constant constant(fp, Rational_Interval(mpq_class(3, 7)));
  const Integer integer(type, mpz_class("1267650600228229401496703205377"));
  Oracle actual;
  actual.coordinates[7] = Rational_Interval(mpq_class(-5, 3));
  const FP_Oracle<Target, Rational_Interval>& oracle = actual;
  Rational_Interval value(19);
  for (bool refuse : {false, true, false}) {
    actual.refuse = refuse;
    if (oracle.get_interval(7, value) == refuse) {
      return false;
    }
    if (!refuse && value != Rational_Interval(mpq_class(-5, 3))) {
      return false;
    }
    if (oracle.get_fp_constant_value(constant, value) == refuse) {
      return false;
    }
    if (!refuse && value != constant.value) {
      return false;
    }
    if (oracle.get_integer_expr_value(integer, value) == refuse) {
      return false;
    }
    if (!refuse && value != Rational_Interval(integer.value)) {
      return false;
    }
  }
  return !oracle.get_interval(8, value) && actual.calls[0] == 4 &&
         actual.calls[1] == 3 && actual.calls[2] == 3;
}

/*! @verifies PPL-SPEC-000987 Checks empty/single/multiple association sets,
 * refusal/retry and independent output ownership. */
bool
oracle_reference_associations_remain_distinct() {
  Oracle actual;
  const auto fp = Concrete_Expression_Type::floating_point(IEEE754_HALF);
  const FP_Oracle<Target, Rational_Interval>& oracle = actual;
  for (const std::set<dimension_type>& dimensions :
       {std::set<dimension_type>{}, std::set<dimension_type>{0},
        std::set<dimension_type>{0, 7, 11}}) {
    const Reference reference(fp, dimensions);
    std::set<dimension_type> result = {99};
    if (!oracle.get_associated_dimensions(reference, result) ||
        result != dimensions) {
      return false;
    }
    result.insert(42);
    if (reference.dimensions != dimensions) {
      return false;
    }
    actual.refuse = true;
    if (oracle.get_associated_dimensions(reference, result)) {
      return false;
    }
    actual.refuse = false;
    if (!oracle.get_associated_dimensions(reference, result) ||
        result != dimensions) {
      return false;
    }
  }
  return actual.calls[3] == 9;
}
} // namespace

/*!
  \brief Run the expressionprotocolsspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000981
  @verifies PPL-SPEC-000982
  @verifies PPL-SPEC-000983
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
  @verifies PPL-SPEC-000986
  @verifies PPL-SPEC-000987
*/
int
main() {
  struct Test {
    const char* name;
    bool (*run)();
  };

  const Test tests[] = {
    {"integer metadata", modeled_integer_attributes_are_host_independent},
    {"floating metadata", modeled_float_attributes_are_host_independent},
    {"metadata lifetime/diagnostics",
     metadata_copies_assignment_and_diagnostics},
    {"target adapters",
     target_adapters_preserve_children_types_and_node_identity},
    {"oracle values", oracle_value_queries_are_explicit_and_typed},
    {"oracle associations", oracle_reference_associations_remain_distinct}};
  for (const auto& test : tests) {
    if (!test.run()) {
      std::cerr << test.name << " failed\n";
      return 1;
    }
  }
  return 0;
}
