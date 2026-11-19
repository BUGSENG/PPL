/* Test typed mutable concrete-expression views through normal analysis.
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

#include "ppl_test.hh"

// This fixture belongs to the configured Concrete_Expression instances.
// Keep dependency-only preprocessing valid on hosts with no such instances;
// their Makefile does not select this program for compilation or execution.
#if defined(ANALYZER_FP_FORMAT) && defined(ANALYZED_FP_FORMAT)

#include "C_Expr_defs.hh"
#include <set>
#include <type_traits>
#include <utility>

namespace {

/* @verifies PPL-SPEC-000985
   @verifies PPL-SPEC-000998
   @verifies PPL-SPEC-000999 */
using Expression = Concrete_Expression<C_Expr>;
/* @verifies PPL-SPEC-000985
   @verifies PPL-SPEC-000998
   @verifies PPL-SPEC-000999 */
using Constant = Integer_Constant<C_Expr>;
/* @verifies PPL-SPEC-000985
   @verifies PPL-SPEC-000998
   @verifies PPL-SPEC-000999 */
using Reference = Approximable_Reference<C_Expr>;

static_assert(
  std::is_same<decltype(std::declval<Expression&>().as<Integer_Constant>()),
               Constant*>::value,
  "A mutable expression view must retain mutable payload access.");
static_assert(
  std::is_same<
    decltype(std::declval<const Expression&>().as<Integer_Constant>()),
    const Constant*>::value,
  "A const expression view must not grant mutable payload access.");
static_assert(std::is_same<decltype(std::declval<Expression&>()
                                      .as<Approximable_Reference>()),
                           Reference*>::value,
              "A mutable reference view must retain mutable payload access.");
static_assert(
  std::is_same<
    decltype(std::declval<const Expression&>().as<Approximable_Reference>()),
    const Reference*>::value,
  "A const reference view must not grant mutable payload access.");

/* @verifies PPL-SPEC-000985
   @verifies PPL-SPEC-000998
   @verifies PPL-SPEC-000999 */
class Oracle final : public FP_Oracle<C_Expr, FP_Interval> {
public:
  /* @verifies PPL-SPEC-000985
     @verifies PPL-SPEC-000998
     @verifies PPL-SPEC-000999 */
  Oracle() : store(2) {
    FP_Interval a(-2);
    a.join_assign(-1);
    FP_Interval b(4);
    b.join_assign(6);
    store.set_interval(Variable(0), a);
    store.set_interval(Variable(1), b);
  }

  /* @verifies PPL-SPEC-000986 */
  bool
  get_interval(dimension_type dim, FP_Interval& result) const override {
    if (dim >= store.space_dimension()) {
      return false;
    }
    result = store.get_interval(Variable(dim));
    return true;
  }

  /* @verifies PPL-SPEC-000986 */
  bool
  get_fp_constant_value(const Floating_Point_Constant<C_Expr>&,
                        FP_Interval&) const override {
    return false;
  }

  /* @verifies PPL-SPEC-000986 */
  bool
  get_integer_expr_value(const Expression& expr,
                         FP_Interval& result) const override {
    if (!expr.is<Integer_Constant>()) {
      return false;
    }
    result = FP_Interval(expr.as<Integer_Constant>()->value);
    return true;
  }

  /* @verifies PPL-SPEC-000987 */
  bool
  get_associated_dimensions(const Reference& expr,
                            std::set<dimension_type>& result) const override {
    result = expr.dimensions;
    return true;
  }

private:
  FP_Interval_Abstract_Store store;
};

/* @verifies PPL-SPEC-000982 */
Concrete_Expression_Type
floating_type() {
  return Concrete_Expression_Type::floating_point(ANALYZED_FP_FORMAT);
}

/*!
  \brief Check mutable integer view updates a live cast and preserves a saved
  owner.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000985
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
bool
mutable_integer_view_updates_a_live_cast_and_preserves_a_saved_owner() {
  const Concrete_Expression_Type integer_type =
    Concrete_Expression_Type::bounded_integer(BITS_32, SIGNED_2_COMPLEMENT,
                                              OVERFLOW_WRAPS);
  Constant node(integer_type, Integer_Interval(mpz_class(0)));
  const Constant saved(integer_type, node.value);
  Expression& base = node;
  const Expression& read_only = node;
  if (!base.is<Integer_Constant>() || base.is<Approximable_Reference>() ||
      !read_only.is<Integer_Constant>()) {
    return false;
  }
  Constant* const writable = base.as<Integer_Constant>();
  if (writable != &node || read_only.as<Integer_Constant>() != &node) {
    return false;
  }

  // Integer constants enter floating analysis through an actual cast node.
  // Both zero and one are exact in every configured destination format.
  const Cast_Operator<C_Expr> cast(floating_type(), &node);
  const Cast_Operator<C_Expr> saved_cast(floating_type(), &saved);
  const Oracle oracle;
  const FP_Linear_Form_Abstract_Store store;
  FP_Linear_Form result;
  if (!linearize(cast, oracle, store, result) ||
      result != FP_Linear_Form(FP_Interval(0))) {
    return false;
  }

  writable->value = Integer_Interval(mpz_class(1));
  if (node.value != Integer_Interval(mpz_class(1)) ||
      saved.value != Integer_Interval(mpz_class(0)) ||
      !linearize(cast, oracle, store, result) ||
      result != FP_Linear_Form(FP_Interval(1)) ||
      !linearize(saved_cast, oracle, store, result) ||
      result != FP_Linear_Form(FP_Interval(0))) {
    return false;
  }
  return read_only.as<Integer_Constant>() == writable && store.empty();
}

/*!
  \brief Check mutable reference view retargets single and multiple
  dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000985
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
bool
mutable_reference_view_retargets_single_and_multiple_dimensions() {
  const Variable A(0), B(1);
  Reference node(floating_type(), Integer_Interval(mpz_class(0)), 0);
  const Reference saved(floating_type(), node.value, 0);
  Expression& base = node;
  const Expression& read_only = node;
  if (!base.is<Approximable_Reference>() || base.is<Integer_Constant>() ||
      !read_only.is<Approximable_Reference>()) {
    return false;
  }
  Reference* const writable = base.as<Approximable_Reference>();
  if (writable != &node || read_only.as<Approximable_Reference>() != &node) {
    return false;
  }
  const Oracle oracle;
  const FP_Linear_Form_Abstract_Store store;
  FP_Linear_Form result;
  if (!linearize(base, oracle, store, result) ||
      result != FP_Linear_Form(A)) {
    return false;
  }

  writable->dimensions = {1};
  if (!linearize(base, oracle, store, result) ||
      result != FP_Linear_Form(B)) {
    return false;
  }
  writable->dimensions.insert(0);
  FP_Interval hull(-2);
  hull.join_assign(6);
  if (!linearize(base, oracle, store, result) ||
      result != FP_Linear_Form(hull)) {
    return false;
  }

  writable->dimensions.clear();
  if (linearize(base, oracle, store, result)) {
    return false;
  }
  // The failed analysis result is not inspected. Reestablish a valid
  // association and require the next successful call to replace it.
  writable->dimensions.insert(0);
  if (!linearize(base, oracle, store, result) ||
      result != FP_Linear_Form(A) ||
      !linearize(saved, oracle, store, result) ||
      result != FP_Linear_Form(A)) {
    return false;
  }
  return saved.dimensions == std::set<dimension_type>{0} &&
         read_only.as<Approximable_Reference>() == writable && store.empty();
}

} // namespace

BEGIN_MAIN
DO_TEST(mutable_integer_view_updates_a_live_cast_and_preserves_a_saved_owner);
DO_TEST(mutable_reference_view_retargets_single_and_multiple_dimensions);
END_MAIN

#endif // defined(ANALYZER_FP_FORMAT) && defined(ANALYZED_FP_FORMAT)
