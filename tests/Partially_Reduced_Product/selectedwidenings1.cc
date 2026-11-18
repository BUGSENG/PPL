/* Test caller-selected product widenings and forwarding.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include <type_traits>

namespace {
/*!
  @verifies PPL-SPEC-001463
*/
using Product = Domain_Product<C_Polyhedron, Grid>::Direct_Product;
/*!
  @verifies PPL-SPEC-001463
*/
using Poly_Widening = void (Polyhedron::*)(const Polyhedron&, unsigned*);
/*!
  @verifies PPL-SPEC-001463
*/
using Grid_Widening = void (Grid::*)(const Grid&, unsigned*);

/*! @verifies PPL-SPEC-001463 */
bool
selected_widenings_match_independent_components_and_shared_tokens() {
  const Variable x(0);
  Product previous(1);
  previous.refine_with_constraint(x == 0);
  Product current(1);
  current.refine_with_constraint(x >= 0);
  current.refine_with_constraint(x <= 2);
  current.refine_with_congruence(x %= 0);
  for (const Poly_Widening poly_widening :
       {&Polyhedron::H79_widening_assign, &Polyhedron::BHRZ03_widening_assign}) {
    for (const Grid_Widening grid_widening :
         {&Grid::congruence_widening_assign, &Grid::generator_widening_assign}) {
      for (const unsigned initial_tokens : {0u, 1u, 2u}) {
        Product result(current);
        C_Polyhedron expected_poly(current.domain1());
        Grid expected_grid(current.domain2());
        unsigned expected_tokens = initial_tokens;
        unsigned actual_tokens = initial_tokens;
        (expected_poly.*poly_widening)(previous.domain1(), &expected_tokens);
        (expected_grid.*grid_widening)(previous.domain2(), &expected_tokens);
        result.widening_assign_with(previous, widen_fun_ref(poly_widening),
                                   widen_fun_ref(grid_widening), &actual_tokens);
        if (actual_tokens != expected_tokens
            || result.domain1() != expected_poly
            || result.domain2() != expected_grid
            || !result.contains(current) || !result.contains(previous)) {
          return false;
        }
      }
    }
  }
  return true;
}

// Both value categories must reach the callables without copying or moving.
/*!
  @verifies PPL-SPEC-001463
*/
struct Rvalue_Widening {
  unsigned& calls;
  /*!
    @verifies PPL-SPEC-001463
  */
  explicit Rvalue_Widening(unsigned& n) : calls(n) {}
  /*!
    @verifies PPL-SPEC-001463
  */
  Rvalue_Widening(const Rvalue_Widening&) = delete;
  /*!
    @verifies PPL-SPEC-001463
  */
  Rvalue_Widening(Rvalue_Widening&&) = delete;
  /*!
    @verifies PPL-SPEC-001463
  */
  template <typename Domain>
  void operator()(Domain& current, const Domain& previous, unsigned* tokens) && {
    ++calls;
    current.widening_assign(previous, tokens);
  }
};
/*!
  @verifies PPL-SPEC-001463
*/
struct Lvalue_Widening {
  unsigned& calls;
  /*!
    @verifies PPL-SPEC-001463
  */
  explicit Lvalue_Widening(unsigned& n) : calls(n) {}
  /*!
    @verifies PPL-SPEC-001463
  */
  Lvalue_Widening(const Lvalue_Widening&) = delete;
  /*!
    @verifies PPL-SPEC-001463
  */
  template <typename Domain>
  void operator()(Domain& current, const Domain& previous, unsigned* tokens) & {
    ++calls;
    current.widening_assign(previous, tokens);
  }
};

/*! @verifies PPL-SPEC-001463 */
bool
selected_widenings_preserve_callable_categories_and_default_member_address() {
  static_assert(std::is_same_v<decltype(&Product::widening_assign),
                void (Product::*)(const Product&, unsigned*)>);
  Product current(1), previous(1);
  unsigned calls = 0;
  current.widening_assign_with(previous, Rvalue_Widening(calls),
                              Rvalue_Widening(calls));
  Lvalue_Widening first(calls), second(calls);
  current.widening_assign_with(previous, first, second);
  return calls == 4 && current.is_universe();
}

/*!
  @verifies PPL-SPEC-001463
*/
struct Counting_Reduction {
  static unsigned calls;
  /*!
    @verifies PPL-SPEC-001463
  */
  void product_reduce(C_Polyhedron&, Grid&) { ++calls; }
};
unsigned Counting_Reduction::calls = 0;
/*!
  @verifies PPL-SPEC-001463
*/
using Counted_Product = Partially_Reduced_Product<C_Polyhedron, Grid,
                                                 Counting_Reduction>;

/*! @verifies PPL-SPEC-001463 */
bool
selected_widenings_stop_after_first_exception_and_defer_reduction() {
  const Variable x(0);
  Counted_Product current(1), previous(1);
  current.refine_with_constraint(x >= 0);
  previous.refine_with_constraint(x >= 0);
  Counting_Reduction::calls = 0;
  unsigned first_calls = 0, second_calls = 0;
  try {
    current.widening_assign_with(previous,
      [&](C_Polyhedron&, const C_Polyhedron&, unsigned*) {
        ++first_calls;
        throw std::runtime_error("first component");
      },
      [&](Grid&, const Grid&, unsigned*) { ++second_calls; });
    return false;
  }
  catch (const std::runtime_error&) {
  }
  if (first_calls != 1 || second_calls != 0 || Counting_Reduction::calls != 2) {
    return false;
  }
  (void) current.domain1();
  return Counting_Reduction::calls == 3;
}

/*! @verifies PPL-SPEC-001463 */
bool
selected_widenings_keep_first_effect_when_second_throws() {
  Counted_Product current(1), previous(1);
  const Variable x(0);
  current.refine_with_constraint(x >= 0);
  previous.refine_with_constraint(x == 0);
  Counting_Reduction::calls = 0;
  unsigned tokens = 2;
  try {
    current.widening_assign_with(previous,
      [&](C_Polyhedron& poly, const C_Polyhedron&, unsigned* budget) {
        poly.unconstrain(x);
        --*budget;
      },
      [](Grid&, const Grid&, unsigned*) {
        throw std::runtime_error("second component");
      }, &tokens);
    return false;
  }
  catch (const std::runtime_error&) {
  }
  if (tokens != 1 || Counting_Reduction::calls != 2) return false;
  return current.domain1().is_universe() && Counting_Reduction::calls == 3;
}

/*! @verifies PPL-SPEC-001463 */
bool
selected_default_widenings_match_default_and_self_aliasing() {
  const auto first = [](C_Polyhedron& a, const C_Polyhedron& b, unsigned* t) {
    a.widening_assign(b, t);
  };
  const auto second = [](Grid& a, const Grid& b, unsigned* t) {
    a.widening_assign(b, t);
  };
  const Variable x(0);
  for (const unsigned initial_tokens : {0u, 1u, 2u}) {
    Product previous(1), current(1);
    previous.refine_with_constraint(x == 0);
    current.refine_with_constraint(x >= 0);
    current.refine_with_constraint(x <= 2);
    current.refine_with_congruence(x %= 0);
    Product expected(current);
    unsigned a = initial_tokens, b = initial_tokens;
    expected.widening_assign(previous, &a);
    current.widening_assign_with(previous, first, second, &b);
    if (a != b || current != expected) return false;
    expected.widening_assign(expected);
    current.widening_assign_with(current, first, second);
    if (current != expected) return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(selected_widenings_match_independent_components_and_shared_tokens);
DO_TEST(selected_widenings_preserve_callable_categories_and_default_member_address);
DO_TEST(selected_widenings_stop_after_first_exception_and_defer_reduction);
DO_TEST(selected_widenings_keep_first_effect_when_second_throws);
DO_TEST(selected_default_widenings_match_default_and_self_aliasing);
END_MAIN
