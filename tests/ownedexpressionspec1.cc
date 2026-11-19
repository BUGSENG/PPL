/* Owning floating-expression contracts with independent rational oracles.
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
#include "Init_defs.hh"
#include "Linear_Form_templates.hh"
#include "Constant_Floating_Point_Expression_defs.hh"
#include "Variable_Floating_Point_Expression_defs.hh"
#include "Opposite_Floating_Point_Expression_defs.hh"
#include "Cast_Floating_Point_Expression_defs.hh"
#include "Cast_Floating_Point_Expression_templates.hh"
#include "Sum_Floating_Point_Expression_defs.hh"
#include "Difference_Floating_Point_Expression_defs.hh"
#include "Multiplication_Floating_Point_Expression_defs.hh"
#include "Division_Floating_Point_Expression_defs.hh"
#include "Box_defs.hh"
#include "Box_templates.hh"
#include <algorithm>
#include <array>
#include <cfenv>
#include <climits>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <type_traits>
using namespace Parma_Polyhedra_Library;

namespace {

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001000
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
  @verifies PPL-SPEC-001010
  @verifies PPL-SPEC-001011
  @verifies PPL-SPEC-001012
  @verifies PPL-SPEC-001013
*/
mpq_class
pow2(int exponent) {
  mpq_class q(1);
  if (exponent < 0) {
    q.get_den() <<= -exponent;
  } else {
    q.get_num() <<= exponent;
  }
  return q;
}

// Exact rational binary32 rounding, nearest with an even tie significand.
/*!
  @verifies PPL-SPEC-001000
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
*/
mpq_class
binary32(const mpq_class& x) {
  if (x == 0) {
    return 0;
  }
  const bool negative = x < 0;
  const mpq_class a = negative ? -x : x;
  int e = 0;
  while (a < pow2(e)) {
    --e;
  }
  while (a >= pow2(e + 1)) {
    ++e;
  }
  const mpq_class step = pow2(std::max(e - 23, -149)), scaled = a / step;
  mpz_class n, remainder;
  mpz_fdiv_qr(n.get_mpz_t(), remainder.get_mpz_t(), scaled.get_num_mpz_t(),
              scaled.get_den_mpz_t());
  const mpz_class twice = 2 * remainder;
  if (twice > scaled.get_den() ||
      (twice == scaled.get_den() && mpz_odd_p(n.get_mpz_t()))) {
    ++n;
  }
  const mpq_class out = n * step;
  return negative ? -out : out;
}

/* @verifies PPL-SPEC-001000
   @verifies PPL-SPEC-001003
   @verifies PPL-SPEC-001004
   @verifies PPL-SPEC-001005
   @verifies PPL-SPEC-001006
   @verifies PPL-SPEC-001007
   @verifies PPL-SPEC-001008 */
struct Native_Policy : public Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

/* @verifies PPL-SPEC-001010
   @verifies PPL-SPEC-001012
   @verifies PPL-SPEC-001013 */
struct Three_Field_Single {
  static constexpr unsigned BASE = 2, MANTISSA_BITS = 23;
  static constexpr int EXPONENT_BIAS = 127;
};

/* @verifies PPL-SPEC-001010
   @verifies PPL-SPEC-001012
   @verifies PPL-SPEC-001013 */
struct Three_Field_Decimal {
  static constexpr unsigned BASE = 10, MANTISSA_BITS = 1;
  static constexpr int EXPONENT_BIAS = 0;
};

/* @verifies PPL-SPEC-001010
   @verifies PPL-SPEC-001012 */
template <unsigned Base, unsigned Precision, int Bias>
struct Custom_Radix_Format {
  static constexpr unsigned BASE = Base, MANTISSA_BITS = Precision;
  static constexpr int EXPONENT_BIAS = Bias;
};

/*!
  @verifies PPL-SPEC-001010
  @verifies PPL-SPEC-001012
*/
mpq_class
exact_radix_power(unsigned base, int exponent) {
  mpz_class magnitude(1);
  const unsigned count =
    exponent < 0 ? unsigned(-exponent) : unsigned(exponent);
  for (unsigned i = 0; i != count; ++i) {
    magnitude *= base;
  }
  mpq_class result;
  if (exponent < 0) {
    result.get_den() = magnitude;
  } else {
    result.get_num() = magnitude;
  }
  if (exponent < 0) {
    result.get_num() = 1;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
  @verifies PPL-SPEC-001009
*/
struct Trace {
  std::array<unsigned, 64> order{};
  unsigned used = 0, live = 0, deleted = 0;

  /*! \brief
    Record a callback identifier while trace capacity remains.

    \param id
    Identifier to append to the callback order.

    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
    @verifies PPL-SPEC-001009
  */
  void
  call(unsigned id) {
    if (used < order.size()) {
      order[used++] = id;
    }
  }

  /*!
    @verifies PPL-SPEC-001008
    @verifies PPL-SPEC-001009
  */
  void
  reset() {
    used = 0;
  }
};

/*!
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
  @verifies PPL-SPEC-001009
  @verifies PPL-SPEC-001010
  @verifies PPL-SPEC-001015
*/
template <typename N>
struct Model {
  using I = Interval<N, Interval_Info_Bitset<unsigned int, Native_Policy>>;
  using F = Linear_Form<I>;
  using B = Floating_Point_Expression<I, float_ieee754_single>;
  using Store = typename B::FP_Linear_Form_Abstract_Store;
  using Box_Type = typename B::FP_Interval_Abstract_Store;
  using Constant =
    Constant_Floating_Point_Expression<I, float_ieee754_single>;
  using Reference =
    Variable_Floating_Point_Expression<I, float_ieee754_single>;
  using Opposite =
    Opposite_Floating_Point_Expression<I, float_ieee754_single>;
  using Cast = Cast_Floating_Point_Expression<I, float_ieee754_single>;
  using Sum = Sum_Floating_Point_Expression<I, float_ieee754_single>;
  using Difference =
    Difference_Floating_Point_Expression<I, float_ieee754_single>;
  using Product =
    Multiplication_Floating_Point_Expression<I, float_ieee754_single>;
  using Quotient =
    Division_Floating_Point_Expression<I, float_ieee754_single>;

  /*!
    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
    @verifies PPL-SPEC-001009
  */
  class Leaf final : public B {
  public:
    F value;
    Trace& trace;
    unsigned id;
    bool succeeds = true, throws = false;

    /*! \brief
      Create a traced leaf with a fixed linearization result.

      \param x
      Form to supply on successful linearization.

      \param[in,out] t
      Trace receiving lifetime and callback observations.

      \param n
      Identifier used for callback-order observations.

      @verifies PPL-SPEC-001007
      @verifies PPL-SPEC-001008
      @verifies PPL-SPEC-001009
    */
    Leaf(F x, Trace& t, unsigned n) : value(x), trace(t), id(n) {
      ++trace.live;
    }

    /*! \brief
      Record deletion of the traced leaf and decrement its live count.

      @verifies PPL-SPEC-001007
      @verifies PPL-SPEC-001008
      @verifies PPL-SPEC-001009
    */
    ~Leaf() override {
      --trace.live;
      ++trace.deleted;
    }

    /*! \brief
      Record a leaf callback and supply its form only on success.

      The box and store arguments are deliberately unused. Record the
      callback before testing failure or refusal.

      \return
      True after supplying the form; false on configured refusal.

      \param[out] out
      Destination for the stored form when succeeds is true.

      \exception std::runtime_error
      The leaf throws flag is set.

      @verifies PPL-SPEC-001007
      @verifies PPL-SPEC-001008
      @verifies PPL-SPEC-001009
    */
    bool
    linearize(const Box_Type&, const Store&, F& out) const override {
      trace.call(id);
      if (throws) {
        throw std::runtime_error("leaf callback");
      }
      if (!succeeds) {
        return false;
      }
      out = value;
      return true;
    }
  };

  /*!
    @verifies PPL-SPEC-001010
  */
  static mpq_class
  exact(N x) {
    mpq_class q;
    Checked::assign_mpq_numeric_float(q, x);
    return q;
  }

  /*!
    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
    @verifies PPL-SPEC-001009
    @verifies PPL-SPEC-001010
    @verifies PPL-SPEC-001015
  */
  static I
  interval(N lower, N upper) {
    I out(lower);
    out.join_assign(upper);
    return out;
  }

  /*!
    @verifies PPL-SPEC-001015
  */
  static F
  affine(unsigned id, int coefficient, int constant) {
    F f{Variable(id)};
    f *= I(coefficient);
    f += I(constant);
    return f;
  }

  /*!
    @verifies PPL-SPEC-001007
  */
  static bool
  finite_contains(const I& i, const mpq_class& q) {
    return !i.is_empty() && i.is_bounded() && exact(i.lower()) <= q &&
           q <= exact(i.upper());
  }

  /*!
    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
  */
  static bool
  encloses(const F& f, const std::array<mpq_class, 3>& point,
           const mpq_class& expected) {
    if (B::overflows(f) || f.space_dimension() > 3) {
      return false;
    }
    mpq_class lower = exact(f.inhomogeneous_term().lower()),
              upper = exact(f.inhomogeneous_term().upper());
    for (unsigned j = 0; j < 3; ++j) {
      const I& c = f.coefficient(Variable(j));
      const mpq_class x = exact(c.lower()) * point[j],
                      y = exact(c.upper()) * point[j];
      lower += std::min(x, y);
      upper += std::max(x, y);
    }
    return lower <= expected && expected <= upper;
  }

  /*!
    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
  */
  static bool
  error_present(const F& f) {
    const I& c = f.inhomogeneous_term();
    return c.is_bounded() && exact(c.lower()) <= -pow2(-149) &&
           pow2(-149) <= exact(c.upper());
  }

  /*!
    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
    @verifies PPL-SPEC-001009
  */
  static Box_Type
  box() {
    Box_Type b(3);
    b.set_interval(Variable(0), interval(1, 2));
    b.set_interval(Variable(1), interval(2, 4));
    b.set_interval(Variable(2), interval(-4, -2));
    return b;
  }

  /*! @verifies PPL-SPEC-001000
      @verifies PPL-SPEC-001001
      @verifies PPL-SPEC-001002 Checks native leaf construction, independent
     values, dimensions, unbounded constants and stored-reference refusal. */
  static bool
  leaves() {
    static_assert(std::has_virtual_destructor<B>::value);
    static_assert(!std::is_copy_constructible<Constant>::value &&
                  !std::is_move_constructible<Constant>::value);
    static_assert(!std::is_copy_assignable<Reference>::value &&
                  !std::is_move_assignable<Reference>::value);
    static_assert(std::is_same<typename B::boundary_type, N>::value);
    Box_Type b = box();
    Store store;
    F out{Variable(2)};
    Constant c(N(-3), N(2));
    if (!c.linearize(b, store, out) || out.space_dimension() != 0 ||
        out.inhomogeneous_term() != interval(-3, 2)) {
      return false;
    }
    char text_storage[] = "0.1";
    Constant text(text_storage);
    text_storage[0] = '9';
    if (!text.linearize(b, store, out) ||
        !finite_contains(out.inhomogeneous_term(), mpq_class(1, 10))) {
      return false;
    }
    const N infinity = std::numeric_limits<N>::infinity();
    Constant unbounded(-infinity, infinity);
    if (!unbounded.linearize(b, store, out) || !B::overflows(out)) {
      return false;
    }
    Reference ref(2);
    if (!ref.linearize(b, store, out) || out != F(Variable(2)) ||
        out.space_dimension() != 3) {
      return false;
    }
    b.set_interval(Variable(2), interval(5, 7));
    store.emplace(2, affine(0, 2, 3));
    const Store snapshot = store;
    if (!ref.linearize(b, store, out) || out != store.at(2)) {
      return false;
    }
    out += I(9);
    if (store != snapshot) {
      return false;
    }
    store.at(2) = F(I(UNIVERSE));
    if (ref.linearize(b, store, out)) {
      return false;
    }
    store = snapshot;
    return ref.linearize(b, store, out) && out == snapshot.at(2);
  }

  /* @verifies PPL-SPEC-001000
     @verifies PPL-SPEC-001003
     @verifies PPL-SPEC-001004
     @verifies PPL-SPEC-001005
     @verifies PPL-SPEC-001006
     @verifies PPL-SPEC-001007
     @verifies PPL-SPEC-001008 */
  class Ownership_Probe final : public B {
    Trace& trace;
    unsigned id;
  public:
    /*! \brief
      Create an ownership probe and record its live-object count.

      \param[in,out] t
      Trace receiving ownership observations.

      \param n
      Identifier used when the probe is destroyed.

      @verifies PPL-SPEC-001007
      @verifies PPL-SPEC-001008
      @verifies PPL-SPEC-001009
      @verifies PPL-SPEC-001010
      @verifies PPL-SPEC-001015
    */
    Ownership_Probe(Trace& t, unsigned n) : trace(t), id(n) { ++trace.live; }
    /*! \brief
      Record the probe destruction order and update its lifetime counts.

      @verifies PPL-SPEC-001007
      @verifies PPL-SPEC-001008
      @verifies PPL-SPEC-001009
      @verifies PPL-SPEC-001010
      @verifies PPL-SPEC-001015
    */
    ~Ownership_Probe() override {
      trace.call(id);
      --trace.live;
      ++trace.deleted;
    }
    /*! \brief
      Refuse linearization without changing the unnamed form output.

      The supplied box and store contexts are deliberately unused.

      \return
      False; this ownership probe supplies no form.

      @verifies PPL-SPEC-001007
      @verifies PPL-SPEC-001008
      @verifies PPL-SPEC-001009
      @verifies PPL-SPEC-001010
      @verifies PPL-SPEC-001015
    */
    bool linearize(const Box_Type&, const Store&, F&) const override {
      return false;
    }
  };

  /* @verifies PPL-SPEC-001000
     @verifies PPL-SPEC-001003
     @verifies PPL-SPEC-001004
     @verifies PPL-SPEC-001005
     @verifies PPL-SPEC-001006
     @verifies PPL-SPEC-001007
     @verifies PPL-SPEC-001008
     @verifies PPL-SPEC-001009
     @verifies PPL-SPEC-001010
     @verifies PPL-SPEC-001015 */
  struct Child_Construction_Failure {};

  /*! \brief
    Inject failure while constructing an owned child expression.

    \return
    No child is returned normally.

    \exception Child_Construction_Failure
    This factory is called.

    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
    @verifies PPL-SPEC-001009
    @verifies PPL-SPEC-001010
    @verifies PPL-SPEC-001015
  */
  static std::unique_ptr<B>
  fail_child_construction() {
    throw Child_Construction_Failure();
  }

  /*!
    @verifies PPL-SPEC-001000
    @verifies PPL-SPEC-001003
    @verifies PPL-SPEC-001004
    @verifies PPL-SPEC-001005
    @verifies PPL-SPEC-001006
    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
  */
  template <class Owner>
  static bool
  owning_binary_construction() {
    using Ptr = std::unique_ptr<B>;
    static_assert(std::is_nothrow_constructible_v<Owner, Ptr, Ptr>);
    static_assert(!std::is_constructible_v<Owner, std::unique_ptr<int>, Ptr>);
    static_assert(!std::is_constructible_v<Owner, std::unique_ptr<const B>, Ptr>);
    static_assert(!std::is_constructible_v<
                  Owner, std::unique_ptr<Ownership_Probe[]>, Ptr>);
    static_assert(!std::is_constructible_v<Owner, const Ptr&, const Ptr&>);
    static_assert(!std::is_copy_constructible_v<Owner> &&
                  !std::is_copy_assignable_v<Owner> &&
                  !std::is_move_constructible_v<Owner> &&
                  !std::is_move_assignable_v<Owner>);
    Trace t;
    {
      auto first = std::make_unique<Ownership_Probe>(t, 1);
      auto second = std::make_unique<Ownership_Probe>(t, 2);
      auto owner = std::make_unique<Owner>(std::move(first), std::move(second));
      if (first || second || t.live != 2 || t.deleted != 0) {
        return false;
      }
      owner->m_swap(*owner);
    }
    if (t.live != 0 || t.deleted != 2 || t.used != 2 ||
        t.order[0] != 1 || t.order[1] != 2) {
      return false;
    }
    // Exercise a throwing argument on each side, independently of the
    // compiler's choice of argument evaluation order.
    for (bool throw_first : {false, true}) {
      Trace interrupted;
      bool caught = false;
      {
        auto child = std::make_unique<Ownership_Probe>(interrupted, 3);
        try {
          if (throw_first) {
            Owner owner(fail_child_construction(), std::move(child));
          } else {
            Owner owner(std::move(child), fail_child_construction());
          }
        } catch (const Child_Construction_Failure&) {
          caught = true;
        }
        if (!child || interrupted.live != 1 || interrupted.deleted != 0) {
          return false;
        }
      }
      if (!caught || interrupted.live != 0 || interrupted.deleted != 1 ||
          interrupted.used != 1 || interrupted.order[0] != 3) {
        return false;
      }
    }
    return true;
  }

  /*!
    @verifies PPL-SPEC-001000
    @verifies PPL-SPEC-001003
    @verifies PPL-SPEC-001004
    @verifies PPL-SPEC-001005
    @verifies PPL-SPEC-001006
    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
  */
  template <class Owner>
  static bool
  owning_unary_construction() {
    using Ptr = std::unique_ptr<B>;
    static_assert(std::is_nothrow_constructible_v<Owner, Ptr>);
    static_assert(!std::is_constructible_v<Owner, std::unique_ptr<int>>);
    static_assert(!std::is_constructible_v<Owner, std::unique_ptr<const B>>);
    static_assert(!std::is_constructible_v<
                  Owner, std::unique_ptr<Ownership_Probe[]>>);
    static_assert(!std::is_constructible_v<Owner, const Ptr&>);
    static_assert(!std::is_copy_constructible_v<Owner> &&
                  !std::is_copy_assignable_v<Owner> &&
                  !std::is_move_constructible_v<Owner> &&
                  !std::is_move_assignable_v<Owner>);
    Trace t;
    {
      auto child = std::make_unique<Ownership_Probe>(t, 1);
      auto owner = std::make_unique<Owner>(std::move(child));
      if (child || t.live != 1 || t.deleted != 0) {
        return false;
      }
      owner->m_swap(*owner);
    }
    return t.live == 0 && t.deleted == 1 && t.used == 1 && t.order[0] == 1;
  }

  /*!
    @verifies PPL-SPEC-001000
    @verifies PPL-SPEC-001003
    @verifies PPL-SPEC-001004
    @verifies PPL-SPEC-001005
    @verifies PPL-SPEC-001006
    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
  */
  template <class Owner>
  static bool
  binary_lifetime() {
    Trace t;
    B* owner = new Owner(new Leaf(F(I(2)), t, 1), new Leaf(F(I(3)), t, 2));
    if (t.live != 2) {
      return false;
    }
    delete owner;
    return t.live == 0 && t.deleted == 2;
  }

  /*! @verifies PPL-SPEC-001000
      @verifies PPL-SPEC-001003
      @verifies PPL-SPEC-001004
      @verifies PPL-SPEC-001005
      @verifies PPL-SPEC-001006
      @verifies PPL-SPEC-001007
      @verifies PPL-SPEC-001008 Checks unique tree ownership through virtual
     deletion and callback exceptions followed by reuse. */
  static bool
  ownership_and_callbacks() {
    if (!owning_binary_construction<Sum>() ||
        !owning_binary_construction<Difference>() ||
        !owning_binary_construction<Product>() ||
        !owning_binary_construction<Quotient>() ||
        !owning_unary_construction<Opposite>() ||
        !owning_unary_construction<Cast>()) {
      return false;
    }

    static_assert(!std::is_copy_constructible<Opposite>::value &&
                  !std::is_copy_constructible<Cast>::value);
    static_assert(!std::is_copy_constructible<Sum>::value &&
                  !std::is_copy_constructible<Difference>::value);
    static_assert(!std::is_copy_constructible<Product>::value &&
                  !std::is_copy_constructible<Quotient>::value);
    if (!binary_lifetime<Sum>() || !binary_lifetime<Difference>() ||
        !binary_lifetime<Product>() || !binary_lifetime<Quotient>()) {
      return false;
    }
    Trace t;
    {
      B* o = new Opposite(new Leaf(F(I(3)), t, 1));
      delete o;
      B* c = new Cast(new Leaf(F(I(4)), t, 2));
      delete c;
    }
    if (t.live || t.deleted != 2) {
      return false;
    }
    Box_Type b = box();
    Store store;
    F out;
    Trace calls;
    auto* left = new Leaf(F(I(2)), calls, 1);
    auto* right = new Leaf(F(I(3)), calls, 2);
    Sum sum(left, right);
    right->throws = true;
    try {
      sum.linearize(b, store, out);
      return false;
    } catch (const std::runtime_error&) {
    }
    if (calls.live != 2 || calls.used != 2 || calls.order[0] != 1 ||
        calls.order[1] != 2) {
      return false;
    }
    right->throws = false;
    return sum.linearize(b, store, out) && encloses(out, {{0, 0, 0}}, 5);
  }

  /*! @verifies PPL-SPEC-001003
      @verifies PPL-SPEC-001004 Checks exact negation and explicit rounding,
     including absolute underflow error on zero and refused child recovery. */
  static bool
  unary_nodes() {
    Box_Type b = box();
    Store store;
    F out;
    Trace t;
    auto* child = new Leaf(affine(1, 2, 3), t, 1);
    Opposite negate(child);
    if (!negate.linearize(b, store, out) || out != -child->value) {
      return false;
    }
    child->succeeds = false;
    if (negate.linearize(b, store, out)) {
      return false;
    }
    child->succeeds = true;
    auto* rounded = new Leaf(F(I(0)), t, 2);
    Cast cast(rounded);
    if (!cast.linearize(b, store, out) || !error_present(out) ||
        out.space_dimension() != 0) {
      return false;
    }
    rounded->value = affine(0, 1, 3);
    if (!cast.linearize(b, store, out)) {
      return false;
    }
    const mpq_class u = pow2(-23);
    const I& coefficient = out.coefficient(Variable(0));
    if (!finite_contains(coefficient, 1 - u) ||
        !finite_contains(coefficient, 1 + u)) {
      return false;
    }
    for (const mpq_class& x :
         {mpq_class(1), mpq_class(1 + pow2(-24)), mpq_class(2)}) {
      if (!encloses(out, {{x, 0, 0}}, binary32(x + 3))) {
        return false;
      }
    }
    rounded->succeeds = false;
    if (cast.linearize(b, store, out)) {
      return false;
    }
    rounded->succeeds = true;
    return negate.linearize(b, store, out) && out == -child->value;
  }

  /*! @verifies PPL-SPEC-001005
      @verifies PPL-SPEC-001006 Checks both affine signs, exact rational
     rounding samples, error coefficients, ordered refusals and finite
     overflow. */
  static bool
  sums_and_differences() {
    Box_Type b = box();
    b.set_interval(Variable(0), interval(-2, 2));
    b.set_interval(Variable(1), interval(-2, 2));
    const Store store;
    Trace t;
    auto* l = new Leaf(F(Variable(0)), t, 1);
    auto* r = new Leaf(F(Variable(1)), t, 2);
    Sum sum(l, r);
    F out;
    const mpq_class u = pow2(-23);
    if (!sum.linearize(b, store, out) || !error_present(out)) {
      return false;
    }
    if (!finite_contains(out.coefficient(Variable(0)), 1 - u) ||
        !finite_contains(out.coefficient(Variable(1)), 1 + u)) {
      return false;
    }
    for (const auto& v :
         std::array<std::array<mpq_class, 2>, 4>{{{{1, pow2(-24)}},
                                                  {{1, 3 * pow2(-24)}},
                                                  {{1 + pow2(-23), -1}},
                                                  {{-1, -3 * pow2(-24)}}}}) {
      if (!encloses(out, {{v[0], v[1], 0}}, binary32(v[0] + v[1]))) {
        return false;
      }
    }
    for (auto* failed : {l, r}) {
      t.reset();
      failed->succeeds = false;
      if (sum.linearize(b, store, out) || t.used != (failed == l ? 1U : 2U)) {
        return false;
      }
      failed->succeeds = true;
    }
    Trace d;
    auto* dl = new Leaf(F(Variable(0)), d, 1);
    auto* dr = new Leaf(F(Variable(1)), d, 2);
    Difference difference(dl, dr);
    if (!difference.linearize(b, store, out) || !error_present(out) ||
        !finite_contains(out.coefficient(Variable(0)), 1 - u) ||
        !finite_contains(out.coefficient(Variable(0)), 1 + u) ||
        !finite_contains(out.coefficient(Variable(1)), -1 - u) ||
        !finite_contains(out.coefficient(Variable(1)), -1 + u)) {
      return false;
    }
    for (const auto& v :
         std::array<std::array<mpq_class, 2>, 3>{{{{1, pow2(-24)}},
                                                  {{1 + pow2(-23), -1}},
                                                  {{-1, -3 * pow2(-24)}}}}) {
      if (!encloses(out, {{v[0], v[1], 0}}, binary32(v[0] - v[1]))) {
        return false;
      }
    }
    for (auto* failed : {dl, dr}) {
      d.reset();
      failed->succeeds = false;
      if (difference.linearize(b, store, out) ||
          d.used != (failed == dl ? 1U : 2U)) {
        return false;
      }
      failed->succeeds = true;
    }
    const N maximum = std::numeric_limits<N>::max();
    l->value = F(I(maximum));
    r->value = F(I(maximum));
    if (sum.linearize(b, store, out)) {
      return false;
    }
    dl->value = F(I(maximum));
    dr->value = F(I(-maximum));
    if (difference.linearize(b, store, out)) {
      return false;
    }
    return store.empty();
  }

  /*! @verifies PPL-SPEC-001007 Checks both bounded scalar selections,
   * preserved symbolic dependence, unbounded selection/refusal and
   * independent product rounding. */
  static bool
  products() {
    Box_Type b = box();
    Store store;
    F out;
    Trace t;
    auto* l = new Leaf(F(Variable(0)), t, 1);
    auto* r = new Leaf(F(Variable(1)), t, 2);
    Product product(l, r);
    for (unsigned scalar : {0U, 1U}) {
      b.set_interval(Variable(scalar), I(2));
      b.set_interval(Variable(1 - scalar), interval(2, 4));
      if (!product.linearize(b, store, out) || !error_present(out) ||
          out.coefficient(Variable(1 - scalar)) == 0 ||
          out.coefficient(Variable(scalar)) != 0 ||
          !finite_contains(out.coefficient(Variable(1 - scalar)),
                           2 * (1 - pow2(-23))) ||
          !finite_contains(out.coefficient(Variable(1 - scalar)),
                           2 * (1 + pow2(-23)))) {
        return false;
      }
      for (int value : {2, 3, 4}) {
        const std::array<mpq_class, 3> x =
          scalar == 0 ? std::array<mpq_class, 3>{{2, value, 0}}
                      : std::array<mpq_class, 3>{{value, 2, 0}};
        if (!encloses(out, x, binary32(2 * value))) {
          return false;
        }
      }
    }
    const mpq_class near = 1 + pow2(-23);
    b.set_interval(Variable(0), I(near));
    b.set_interval(Variable(1), I(near));
    if (!product.linearize(b, store, out) ||
        !encloses(out, {{near, near, 0}}, binary32(near * near))) {
      return false;
    }
    for (auto* failed : {l, r}) {
      failed->succeeds = false;
      if (product.linearize(b, store, out)) {
        return false;
      }
      failed->succeeds = true;
    }
    b.set_interval(Variable(0), I(UNIVERSE));
    b.set_interval(Variable(1), I(UNIVERSE));
    if (product.linearize(b, store, out)) {
      return false;
    }
    b.set_interval(Variable(1), I(3));
    if (!product.linearize(b, store, out) ||
        out.coefficient(Variable(0)) == 0) {
      return false;
    }
    b.set_interval(Variable(0), I(2));
    b.set_interval(Variable(1), I(UNIVERSE));
    if (!product.linearize(b, store, out) ||
        out.coefficient(Variable(1)) == 0) {
      return false;
    }
    const N maximum = std::numeric_limits<N>::max();
    l->value = F(I(maximum));
    r->value = F(I(2));
    return !product.linearize(b, store, out);
  }

  /*! @verifies PPL-SPEC-001008 Checks denominator-first refusal, closed zero
   * hulls, sign-separated rays and independent quotient rounding. */
  static bool
  quotients() {
    Box_Type b = box();
    Store store;
    F out;
    Trace t;
    auto* n = new Leaf(F(Variable(0)), t, 1);
    auto* d = new Leaf(F(Variable(1)), t, 2);
    Quotient quotient(n, d);
    b.set_interval(Variable(0), I(1));
    b.set_interval(Variable(1), I(3));
    if (!quotient.linearize(b, store, out) || t.used != 2 ||
        t.order[0] != 2 || t.order[1] != 1 || !error_present(out) ||
        !encloses(out, {{1, 3, 0}}, binary32(mpq_class(1, 3)))) {
      return false;
    }
    for (auto* failed : {d, n}) {
      t.reset();
      failed->succeeds = false;
      if (quotient.linearize(b, store, out) ||
          t.used != (failed == d ? 1U : 2U)) {
        return false;
      }
      failed->succeeds = true;
    }
    for (bool open : {false, true}) {
      I denominator;
      if (open) {
        denominator.build(i_constraint(GREATER_THAN, 0),
                          i_constraint(LESS_OR_EQUAL, 2));
      } else {
        denominator = interval(-1, 1);
      }
      b.set_interval(Variable(1), denominator);
      t.reset();
      if (quotient.linearize(b, store, out) || t.used != 1) {
        return false;
      }
    }
    for (bool negative : {false, true}) {
      I ray;
      if (negative) {
        ray.build(i_constraint(LESS_OR_EQUAL, -1));
      } else {
        ray.build(i_constraint(GREATER_OR_EQUAL, 1));
      }
      b.set_interval(Variable(1), ray);
      if (!quotient.linearize(b, store, out) ||
          !encloses(out, {{1, negative ? -4 : 4, 0}},
                    mpq_class(negative ? -1 : 1, 4))) {
        return false;
      }
    }
    b.set_interval(Variable(1), I(UNIVERSE));
    if (quotient.linearize(b, store, out)) {
      return false;
    }
    n->value = F(I(std::numeric_limits<N>::max()));
    d->value = F(I(std::numeric_limits<N>::denorm_min()));
    return !quotient.linearize(b, store, out);
  }

  /*!
    @verifies PPL-SPEC-001009
  */
  template <class Owner>
  static bool
  binary_swaps() {
    Trace t;
    {
      Box_Type b = box();
      Store store;
      F first, second, out;
      Owner a(new Leaf(F(I(2)), t, 1), new Leaf(F(I(3)), t, 2)),
        z(new Leaf(F(I(5)), t, 3), new Leaf(F(I(7)), t, 4));
      if (!a.linearize(b, store, first) || !z.linearize(b, store, second) ||
          first == second) {
        return false;
      }
      t.reset();
      a.m_swap(z);
      if (t.used || t.deleted || t.live != 4) {
        return false;
      }
      if (!a.linearize(b, store, out) || out != second ||
          !z.linearize(b, store, out) || out != first) {
        return false;
      }
      t.reset();
      swap(a, z);
      if (t.used || t.deleted || t.live != 4) {
        return false;
      }
      if (!a.linearize(b, store, out) || out != first ||
          !z.linearize(b, store, out) || out != second) {
        return false;
      }
      t.reset();
      a.m_swap(a);
      swap(z, z);
      if (t.used || t.deleted || t.live != 4) {
        return false;
      }
      if (!a.linearize(b, store, out) || out != first ||
          !z.linearize(b, store, out) || out != second) {
        return false;
      }
    }
    return t.live == 0 && t.deleted == 4;
  }

  /*!
    @verifies PPL-SPEC-001009
  */
  template <class Owner>
  static bool
  unary_swaps() {
    Trace t;
    {
      Box_Type b = box();
      Store store;
      F first, second, out;
      Owner a(new Leaf(F(I(2)), t, 1)), z(new Leaf(F(I(7)), t, 2));
      if (!a.linearize(b, store, first) || !z.linearize(b, store, second) ||
          first == second) {
        return false;
      }
      t.reset();
      a.m_swap(z);
      if (t.used || t.deleted || t.live != 2) {
        return false;
      }
      if (!a.linearize(b, store, out) || out != second ||
          !z.linearize(b, store, out) || out != first) {
        return false;
      }
      t.reset();
      swap(a, z);
      a.m_swap(a);
      swap(z, z);
      if (t.used || t.deleted || t.live != 2) {
        return false;
      }
      if (!a.linearize(b, store, out) || out != first ||
          !z.linearize(b, store, out) || out != second) {
        return false;
      }
    }
    return t.live == 0 && t.deleted == 2;
  }

  /*! @verifies PPL-SPEC-001009 Checks all eight member/free swaps, both child
   * positions, independent leaves, self-swaps and retained owner destruction.
   */
  static bool
  swaps() {
    if (!binary_swaps<Sum>() || !binary_swaps<Difference>() ||
        !binary_swaps<Product>() || !binary_swaps<Quotient>() ||
        !unary_swaps<Opposite>() || !unary_swaps<Cast>()) {
      return false;
    }
    Box_Type b = box();
    Store store;
    F out;
    Constant a(2, 3), z(7, 9);
    a.m_swap(z);
    if (!a.linearize(b, store, out) || out != F(interval(7, 9))) {
      return false;
    }
    swap(a, z);
    a.m_swap(a);
    swap(z, z);
    if (!a.linearize(b, store, out) || out != F(interval(2, 3))) {
      return false;
    }
    Reference x(0), y(2);
    x.m_swap(y);
    if (!x.linearize(b, store, out) || out != F(Variable(2))) {
      return false;
    }
    swap(x, y);
    x.m_swap(x);
    swap(y, y);
    return x.linearize(b, store, out) && out == F(Variable(0));
  }

  /*! @verifies PPL-SPEC-001010
      @verifies PPL-SPEC-001011 Checks exact coefficient radii and independent
     rational interval sums, sparse/trailing coordinates and source/result
     ownership. */
  static bool
  helpers() {
    F f = affine(2, -3, 2);
    f += F(Variable(0)) * I(2);
    const F saved = f;
    F error;
    B::relative_error(f, error);
    const mpq_class u = pow2(-23);
    if (error.space_dimension() != 3 ||
        !finite_contains(error.inhomogeneous_term(), -2 * u) ||
        !finite_contains(error.inhomogeneous_term(), 2 * u) ||
        !finite_contains(error.coefficient(Variable(0)), -2 * u) ||
        !finite_contains(error.coefficient(Variable(0)), 2 * u) ||
        !finite_contains(error.coefficient(Variable(2)), -3 * u) ||
        !finite_contains(error.coefficient(Variable(2)), 3 * u) ||
        error.coefficient(Variable(1)) != 0) {
      return false;
    }
    Box_Type b = box();
    I out;
    B::intervalize(f, b, out);
    if (out != interval(10, 18) || f != saved) {
      return false;
    }
    F zero{Variable(2)};
    zero *= I(0);
    B::intervalize(zero, b, out);
    if (out != 0) {
      return false;
    }
    for (unsigned j = 0; j < 3; ++j) {
      for (int sign : {-1, 1}) {
        F value{Variable(j)};
        value *= I(sign);
        I result;
        B::intervalize(value, b, result);
        I expected = b.get_interval(Variable(j));
        if (sign < 0) {
          expected.neg_assign(expected);
        }
        if (result != expected) {
          return false;
        }
      }
    }
    F unbounded{I(UNIVERSE)};
    if (!B::overflows(unbounded)) {
      return false;
    }
    unbounded = F(Variable(2));
    unbounded *= I(UNIVERSE);
    if (!B::overflows(unbounded) || B::overflows(saved)) {
      return false;
    }
    F uncertain{Variable(1)};
    uncertain *= interval(-4, 2);
    uncertain += interval(-3, 5);
    B::relative_error(uncertain, error);
    if (!finite_contains(error.inhomogeneous_term(), -5 * u) ||
        !finite_contains(error.inhomogeneous_term(), 5 * u) ||
        !finite_contains(error.coefficient(Variable(1)), -4 * u) ||
        !finite_contains(error.coefficient(Variable(1)), 4 * u)) {
      return false;
    }
    return f == saved;
  }

  /*!
    @verifies PPL-SPEC-001010
    @verifies PPL-SPEC-001012
    @verifies PPL-SPEC-001013
  */
  template <typename Format>
  static bool
  error_profile(const mpq_class& relative, const mpq_class& absolute) {
    using E = Floating_Point_Expression<I, Format>;
    F out;
    E::relative_error(F(I(1)), out);
    const mpq_class radius =
      std::max(absolute, exact(std::numeric_limits<N>::denorm_min()));
    return finite_contains(out.inhomogeneous_term(), -relative) &&
           finite_contains(out.inhomogeneous_term(), relative) &&
           finite_contains(E::absolute_error, -radius) &&
           finite_contains(E::absolute_error, radius);
  }

  /*! @verifies PPL-SPEC-001010
      @verifies PPL-SPEC-001012
      @verifies PPL-SPEC-001013 Checks binary/hexadecimal descriptor errors,
     three-field support, cached references and unsupported enum rejection. */
  static bool
  error_profiles() {
    using Decimal = Floating_Point_Expression<I, Three_Field_Decimal>;
    if (!finite_contains(Decimal::absolute_error, -1) ||
        !finite_contains(Decimal::absolute_error, 1)) {
      return false;
    }
    if (!error_profile<float_ieee754_half>(pow2(-10), pow2(-24)) ||
        !error_profile<float_ieee754_single>(pow2(-23), pow2(-149)) ||
        !error_profile<float_ieee754_double>(pow2(-52), pow2(-1074)) ||
        !error_profile<float_ieee754_quad>(pow2(-112), pow2(-16494)) ||
        !error_profile<float_intel_double_extended>(pow2(-63),
                                                    pow2(-16445)) ||
        !error_profile<float_ibm_single>(pow2(-20), pow2(-260)) ||
        !error_profile<float_ibm_double>(pow2(-52), pow2(-260)) ||
        !error_profile<Three_Field_Single>(pow2(-23), pow2(-149))) {
      return false;
    }
    const std::array<std::pair<Floating_Point_Format, int>, 6> formats = {
      {{IEEE754_HALF, -24},
       {IEEE754_SINGLE, -149},
       {IEEE754_DOUBLE, -1074},
       {IEEE754_QUAD, -16494},
       {INTEL_DOUBLE_EXTENDED, -16445},
       {IBM_SINGLE, -260}}};
    std::array<const I*, 6> references{};
    std::array<I, 6> snapshots;
    unsigned index = 0;
    for (const auto& p : formats) {
      const I& first = compute_absolute_error<I>(p.first);
      const I& second = compute_absolute_error<I>(p.first);
      const mpq_class radius =
        std::max(pow2(p.second), exact(std::numeric_limits<N>::denorm_min()));
      if (&first != &second || !finite_contains(first, -radius) ||
          !finite_contains(first, radius)) {
        return false;
      }
      references[index] = &first;
      snapshots[index++] = first;
    }
    try {
      compute_absolute_error<I>(IBM_DOUBLE);
      return false;
    } catch (const std::invalid_argument&) {
    }
    for (unsigned j = 0; j < references.size(); ++j) {
      if (*references[j] != snapshots[j]) {
        return false;
      }
    }
    I& mutable_error = B::absolute_error;
    const I before = mutable_error;
    mutable_error.join_assign(N(2) * before.upper());
    Box_Type b = box();
    Store store;
    F out;
    Cast rounding(new Constant(0, 0));
    const bool used = rounding.linearize(b, store, out) &&
                      out.inhomogeneous_term() == mutable_error;
    mutable_error = before;
    return used && mutable_error == before;
  }

  /*! @verifies PPL-SPEC-001015 Checks target replacement and invalidation by
   * nonzero dependency, preserving independent bindings and supplied values.
   */
  static bool
  assignment() {
    Reference target(1);
    Store store = {{0, affine(1, 2, 3)},
                   {1, F(I(11))},
                   {2, affine(0, 3, 2)},
                   {3, F(I(9))}};
    F uncertain{Variable(1)};
    uncertain *= interval(-1, 1);
    store.emplace(4, uncertain);
    F next = affine(2, -2, 5);
    const F snapshot = next;
    const F independent = store.at(2);
    target.linear_form_assign(next, store);
    if (store.size() != 3 || store.count(0) || store.at(1) != next ||
        store.at(2) != independent || store.at(3) != F(I(9)) ||
        next != snapshot) {
      return false;
    }
    next = F(I(7));
    target.linear_form_assign(next, store);
    if (store.at(1) != next) {
      return false;
    }
    F zeros{Variable(1)};
    zeros *= I(0);
    store.emplace(0, zeros);
    target.linear_form_assign(F(I(4)), store);
    if (!store.count(0) || store.at(0) != zeros) {
      return false;
    }
    target.linear_form_assign(store.at(3), store);
    if (store.at(1) != F(I(9)) || store.at(3) != F(I(9))) {
      return false;
    }
    target.linear_form_assign(store.at(1), store);
    if (store.at(1) != F(I(9))) {
      return false;
    }
    const F self{Variable(1)};
    target.linear_form_assign(self, store);
    return store.at(1) == self;
  }

  /*! @verifies PPL-SPEC-001010 */
  static bool
  relative_error_uses_source_entry_value() {
    using Row = std::array<std::pair<int, int>, 5>;
    const auto check = [](const Row& row, unsigned dimension) {
      F source(interval(N(row[0].first), N(row[0].second)));
      for (unsigned i = 0; i != dimension; ++i) {
        F term{Variable(i)};
        term *= interval(N(row[i + 1].first), N(row[i + 1].second));
        source += term;
      }
      const F saved(source);
      const auto matches = [&row, dimension](const F& result) {
        if (!result.OK() || result.space_dimension() != dimension) {
          return false;
        }
        for (unsigned i = 0; i <= dimension; ++i) {
          const int lower_magnitude =
            row[i].first < 0 ? -row[i].first : row[i].first;
          const int upper_magnitude =
            row[i].second < 0 ? -row[i].second : row[i].second;
          const mpq_class radius =
            mpq_class(std::max(lower_magnitude, upper_magnitude)) * pow2(-23);
          const I& coefficient = i == 0 ? result.inhomogeneous_term()
                                        : result.coefficient(Variable(i - 1));
          if (coefficient.is_empty() || !coefficient.is_bounded()) {
            return false;
          }
          const mpq_class lower = exact(coefficient.lower());
          const mpq_class upper = exact(coefficient.upper());
          if (lower > -radius || upper < radius ||
              (lower == -radius && coefficient.lower_is_open()) ||
              (upper == radius && coefficient.upper_is_open())) {
            return false;
          }
        }
        return true;
      };
      F distinct{Variable(6)};
      distinct += I(19);
      B::relative_error(source, distinct);
      if (source != saved || !matches(distinct)) {
        return false;
      }
      F aliased(source);
      B::relative_error(aliased, aliased);
      return source == saved && matches(aliased);
    };
    return check(Row{{{-3, 5}, {-4, -1}, {0, 0}, {2, 7}, {0, 0}}}, 4) &&
           check(Row{{{2, 2}, {-3, -3}, {4, 4}, {0, 0}, {0, 0}}}, 4) &&
           check(Row{{{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}}, 3) &&
           check(Row{{{-4, 2}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}}, 0) &&
           check(Row{{{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}}, 0) &&
           check(Row{{{-5, -2}, {-5, -2}, {-2, 3}, {0, 0}, {0, 0}}}, 2);
  }

  /*! @verifies PPL-SPEC-001000
      @verifies PPL-SPEC-001005
      @verifies PPL-SPEC-001006 */
  static bool
  store_alias_images(bool subtract) {
    F first_value = affine(2, 2, 3), second_value = affine(2, -1, 5);
    const Store entry = {{0, first_value}, {1, second_value}, {3, F(I(11))}};
    Box_Type intervals(4);
    intervals.set_interval(Variable(0), interval(-1, 6));
    intervals.set_interval(Variable(1), interval(N(3.5), 7));
    intervals.set_interval(Variable(2), interval(-2, N(1.5)));
    intervals.set_interval(Variable(3), I(11));
    const Box_Type saved_intervals(intervals);
    for (unsigned scenario = 0; scenario != 6; ++scenario) {
      B* left;
      B* right;
      switch (scenario) {
      case 0:
        left = new Reference(0);
        right = new Constant(3, 3);
        break;
      case 1:
        left = new Constant(3, 3);
        right = new Reference(0);
        break;
      case 2:
        left = new Reference(0);
        right = new Reference(0);
        break;
      case 3:
        left = new Reference(0);
        right = new Reference(1);
        break;
      case 4:
        left = new Sum(new Constant(3, 3), new Reference(0));
        right = new Reference(0);
        break;
      default:
        left = new Reference(0);
        right = new Difference(new Reference(1), new Constant(3, 3));
        break;
      }
      std::unique_ptr<B> expression;
      if (subtract) {
        expression.reset(new Difference(left, right));
      } else {
        expression.reset(new Sum(left, right));
      }
      const auto matches = [&](const F& out) {
        if (!out.OK() || out.space_dimension() != 3) {
          return false;
        }
        for (const mpq_class& z :
             {mpq_class(-2), mpq_class(1), mpq_class(3, 2)}) {
          const mpq_class a = 2 * z + 3, b = 5 - z;
          mpq_class l, r;
          switch (scenario) {
          case 0:
            l = a;
            r = 3;
            break;
          case 1:
            l = 3;
            r = a;
            break;
          case 2:
            l = a;
            r = a;
            break;
          case 3:
            l = a;
            r = b;
            break;
          case 4:
            l = binary32(3 + a);
            r = a;
            break;
          default:
            l = a;
            r = binary32(b - 3);
            break;
          }
          const mpq_class value =
            subtract ? mpq_class(l - r) : mpq_class(l + r);
          if (!encloses(out, {{a, b, z}}, binary32(value))) {
            return false;
          }
        }
        return true;
      };
      Store distinct_store(entry);
      F distinct{Variable(6)};
      distinct += I(19);
      if (!expression->linearize(intervals, distinct_store, distinct) ||
          !matches(distinct) || distinct_store != entry) {
        return false;
      }
      Store aliased_store(entry);
      const dimension_type output = scenario == 3 ? 1 : 0;
      if (!expression->linearize(intervals, aliased_store,
                                 aliased_store.at(output)) ||
          !matches(aliased_store.at(output)) ||
          aliased_store.size() != entry.size()) {
        return false;
      }
      for (const auto& binding : entry) {
        if (binding.first != output &&
            aliased_store.at(binding.first) != binding.second) {
          return false;
        }
      }
      if (intervals != saved_intervals) {
        return false;
      }
    }
    return true;
  }

  /*! @verifies PPL-SPEC-001000
      @verifies PPL-SPEC-001005
      @verifies PPL-SPEC-001006 */
  static bool
  store_alias_callback_failures() {
    class Callback_Leaf final : public B {
    public:
      Trace& trace;
      unsigned id;
      bool succeeds = true, throws = false;

      Callback_Leaf(Trace& events, unsigned event)
        : trace(events), id(event) {
      }

      bool
      linearize(const Box_Type&, const Store& store, F& out) const override {
        trace.call(id);
        if (throws) {
          throw std::runtime_error("aliased owning callback");
        }
        if (!succeeds) {
          return false;
        }
        out = id == 1 ? F(I(3)) : store.at(0);
        return true;
      }
    };

    const Store entry = {{0, F(I(7))}, {1, F(I(13))}};
    Box_Type intervals(2);
    intervals.set_interval(Variable(0), I(7));
    intervals.set_interval(Variable(1), I(13));
    for (bool subtract : {false, true}) {
      for (unsigned refused : {1U, 2U}) {
        for (bool throwing : {false, true}) {
          Trace trace;
          auto* left = new Callback_Leaf(trace, 1);
          auto* right = new Callback_Leaf(trace, 2);
          std::unique_ptr<B> expression;
          if (subtract) {
            expression.reset(new Difference(left, right));
          } else {
            expression.reset(new Sum(left, right));
          }
          auto* failed = refused == 1 ? left : right;
          failed->succeeds = false;
          failed->throws = throwing;
          Store store(entry);
          bool success = false, caught = false;
          try {
            success = expression->linearize(intervals, store, store.at(0));
          } catch (const std::runtime_error&) {
            caught = true;
          }
          if (success || caught != throwing || trace.used != refused ||
              trace.order[0] != 1 || (refused == 2 && trace.order[1] != 2) ||
              store.size() != entry.size() || store.at(1) != entry.at(1)) {
            return false;
          }
          store = entry;
          failed->succeeds = true;
          failed->throws = false;
          trace.reset();
          if (!expression->linearize(intervals, store, store.at(0)) ||
              trace.used != 2 || trace.order[0] != 1 || trace.order[1] != 2 ||
              store.at(1) != entry.at(1) ||
              !encloses(store.at(0), {{7, 13, 0}}, subtract ? -4 : 10)) {
            return false;
          }
        }
      }
    }
    return true;
  }

  /*! @verifies PPL-SPEC-001015 */
  static bool
  borrowed_assignment_donors() {
    const Reference target(0);
    F zeros{Variable(0)};
    zeros *= I(0);
    zeros += I(9);
    F uncertain{Variable(0)};
    uncertain *= interval(-1, 1);
    uncertain += I(4);
    const Store bindings = {{1, affine(0, 1, 2)},
                            {2, affine(2, -2, 5)},
                            {3, zeros},
                            {4, uncertain},
                            {5, F(I(13))}};
    const F independent = affine(2, 3, 1);
    const F independent_saved(independent);
    for (bool present : {false, true}) {
      for (unsigned donor_kind = 0; donor_kind != 3; ++donor_kind) {
        Store store(bindings);
        if (present) {
          store.emplace(0, affine(0, 2, -1));
        }
        const F& donor = donor_kind == 0   ? store.at(1)
                         : donor_kind == 1 ? store.at(2)
                                           : independent;
        const F expected_value(donor);
        Store expected(bindings);
        expected.erase(1);
        expected.erase(4);
        expected.emplace(0, expected_value);
        target.linear_form_assign(donor, store);
        if (store != expected || independent != independent_saved) {
          return false;
        }
        for (const auto& binding : store) {
          if (!binding.second.OK()) {
            return false;
          }
        }
      }
    }
    for (int coefficient : {0, 2}) {
      Store store(bindings);
      store.emplace(0, affine(0, coefficient, 3));
      const F saved(store.at(0));
      Store expected(bindings);
      expected.erase(1);
      expected.erase(4);
      expected.emplace(0, saved);
      target.linear_form_assign(store.at(0), store);
      if (store != expected || store.at(0) != saved) {
        return false;
      }
    }
    return true;
  }

  /*! @verifies PPL-SPEC-001000
      @verifies PPL-SPEC-001005
      @verifies PPL-SPEC-001006 */
  static bool
  store_alias_parent_contexts() {
    const Store entry = {{0, F(I(7))}, {1, F(I(13))}};
    Box_Type intervals(2);
    intervals.set_interval(Variable(0), I(7));
    intervals.set_interval(Variable(1), I(13));
    const Box_Type saved_intervals(intervals);
    const std::array<int, 4> expected = {20, -2, 10, 4};
    for (unsigned scenario = 0; scenario != expected.size(); ++scenario) {
      std::unique_ptr<B> expression;
      switch (scenario) {
      case 0:
        expression.reset(new Product(
          new Sum(new Constant(3, 3), new Reference(0)), new Constant(2, 2)));
        break;
      case 1:
        expression.reset(
          new Quotient(new Difference(new Constant(3, 3), new Reference(0)),
                       new Constant(2, 2)));
        break;
      case 2:
        expression.reset(
          new Cast(new Sum(new Constant(3, 3), new Reference(0))));
        break;
      default:
        expression.reset(
          new Opposite(new Difference(new Constant(3, 3), new Reference(0))));
        break;
      }
      for (bool alias : {false, true}) {
        Store store(entry);
        F distinct(I(19));
        F& output = alias ? store.at(0) : distinct;
        if (!expression->linearize(intervals, store, output) ||
            !output.OK() || output.space_dimension() != 0 ||
            !encloses(output, {{7, 13, 0}}, expected[scenario]) ||
            store.at(1) != entry.at(1) || (!alias && store != entry) ||
            intervals != saved_intervals) {
          return false;
        }
      }
    }
    return true;
  }

  /*!
    @verifies PPL-SPEC-001010
    @verifies PPL-SPEC-001012
  */
  static bool
  signed_radius_contains(const I& value, const mpq_class& radius) {
    return value.OK() && finite_contains(value, -radius) &&
           finite_contains(value, radius) &&
           (exact(value.lower()) != -radius || !value.lower_is_open()) &&
           (exact(value.upper()) != radius || !value.upper_is_open());
  }

  /*! @verifies PPL-SPEC-001010
      @verifies PPL-SPEC-001012 */
  static bool
  custom_radix_power_intervals() {
    const int hardware = std::fegetround();
    const mpq_class minimum(exact(std::numeric_limits<N>::denorm_min()));
    for (unsigned base : {3U, 5U, 6U, 7U, 10U, 12U, 31U}) {
      for (int exponent : {0, 1, 2, 3, 5, 7, -1, -2, -3, -5, -7, -13}) {
        const mpq_class radius(exact_radix_power(base, exponent));
        const I result =
          Implementation::radix_power_error_interval<I>(base, exponent);
        const I absolute =
          Implementation::absolute_error_interval<I>(base, exponent);
        if (!signed_radius_contains(result, radius) ||
            !signed_radius_contains(absolute, std::max(radius, minimum)) ||
            std::fegetround() != hardware) {
          return false;
        }
      }
      // base^INT_MIN is positive and below the smallest native subnormal:
      // base >= 2 and INT_MIN < min_exponent - digits.
      if (INT_MIN >= std::numeric_limits<N>::min_exponent -
                       std::numeric_limits<N>::digits) {
        return false;
      }
      const I tiny =
        Implementation::radix_power_error_interval<I>(base, INT_MIN);
      const I absolute =
        Implementation::absolute_error_interval<I>(base, INT_MIN);
      if (tiny.is_empty() || !tiny.is_bounded() ||
          exact(tiny.lower()) > -minimum || exact(tiny.upper()) < minimum ||
          !signed_radius_contains(absolute, minimum) ||
          std::fegetround() != hardware) {
        return false;
      }
    }
    return true;
  }

  /*!
    @verifies PPL-SPEC-001010
    @verifies PPL-SPEC-001012
  */
  template <typename Format>
  static bool
  custom_error_form(const mpq_class& unit, const mpq_class& absolute_radius) {
    using E = Floating_Point_Expression<I, Format>;
    using Row = std::array<std::pair<int, int>, 5>;
    const auto check = [&unit](const Row& row, unsigned dimension) {
      F source(interval(N(row[0].first), N(row[0].second)));
      for (unsigned i = 0; i != dimension; ++i) {
        F term{Variable(i)};
        term *= interval(N(row[i + 1].first), N(row[i + 1].second));
        source += term;
      }
      const F saved(source);
      const auto matches = [&row, dimension, &unit](const F& result) {
        if (!result.OK() || result.space_dimension() != dimension) {
          return false;
        }
        for (unsigned i = 0; i <= dimension; ++i) {
          const int a = row[i].first < 0 ? -row[i].first : row[i].first;
          const int b = row[i].second < 0 ? -row[i].second : row[i].second;
          const mpq_class radius(std::max(a, b) * unit);
          const I& coefficient = i == 0 ? result.inhomogeneous_term()
                                        : result.coefficient(Variable(i - 1));
          if (!signed_radius_contains(coefficient, radius)) {
            return false;
          }
        }
        return true;
      };
      F distinct{Variable(6)};
      distinct += I(19);
      E::relative_error(source, distinct);
      if (source != saved || !matches(distinct)) {
        return false;
      }
      F aliased(source);
      E::relative_error(aliased, aliased);
      return source == saved && matches(aliased);
    };
    const mpq_class expected_absolute =
      std::max(absolute_radius, exact(std::numeric_limits<N>::denorm_min()));
    const I absolute(E::absolute_error);
    return signed_radius_contains(absolute, expected_absolute) &&
           check(Row{{{-3, 5}, {-4, -1}, {0, 0}, {2, 7}, {0, 0}}}, 4) &&
           check(Row{{{2, 2}, {-3, -3}, {4, 4}, {0, 0}, {0, 0}}}, 4) &&
           check(Row{{{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}}, 3) &&
           check(Row{{{-4, 2}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}}, 0) &&
           check(Row{{{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}}, 0) &&
           E::absolute_error == absolute;
  }

  /*! @verifies PPL-SPEC-001010
      @verifies PPL-SPEC-001012 */
  static bool
  custom_radix_error_forms() {
    return custom_error_form<Custom_Radix_Format<10, 2, 1>>(
             mpq_class(1, 100), mpq_class(1, 100)) &&
           custom_error_form<Custom_Radix_Format<3, 3, 1>>(
             mpq_class(1, 27), mpq_class(1, 27)) &&
           custom_error_form<Custom_Radix_Format<6, 2, 0>>(mpq_class(1, 36),
                                                           mpq_class(1, 6)) &&
           custom_error_form<Custom_Radix_Format<5, 1, 0>>(mpq_class(1, 5),
                                                           mpq_class(1)) &&
           custom_error_form<Custom_Radix_Format<7, 2, INT_MAX>>(
             mpq_class(1, 49), exact(std::numeric_limits<N>::denorm_min()));
  }

  /*!
    @verifies PPL-SPEC-001010
    @verifies PPL-SPEC-001012
  */
  template <typename Format>
  static bool
  enclosing_named_error(const mpq_class& unit,
                        const mpq_class& absolute_radius) {
    using E = Floating_Point_Expression<I, Format>;
    const F source(I(1));
    const F saved(source);
    const I saved_absolute(E::absolute_error);
    F error;
    E::relative_error(source, error);
    const I& relative = error.inhomogeneous_term();
    const mpq_class absolute =
      std::max(absolute_radius, exact(std::numeric_limits<N>::denorm_min()));
    return source == saved && E::absolute_error == saved_absolute &&
           error.OK() &&
           error.space_dimension() == source.space_dimension() &&
           relative.is_bounded() && E::absolute_error.is_bounded() &&
           signed_radius_contains(relative, unit) &&
           signed_radius_contains(E::absolute_error, absolute);
  }

  /*! @verifies PPL-SPEC-001010
      @verifies PPL-SPEC-001012 */
  static bool
  named_error_enclosures() {
    return enclosing_named_error<float_ieee754_half>(pow2(-10), pow2(-24)) &&
           enclosing_named_error<float_ieee754_single>(pow2(-23),
                                                       pow2(-149)) &&
           enclosing_named_error<float_ieee754_double>(pow2(-52),
                                                       pow2(-1074)) &&
           enclosing_named_error<float_ieee754_quad>(pow2(-112),
                                                     pow2(-16494)) &&
           enclosing_named_error<float_intel_double_extended>(pow2(-63),
                                                              pow2(-16445)) &&
           enclosing_named_error<float_ibm_single>(pow2(-20), pow2(-260)) &&
           enclosing_named_error<float_ibm_double>(pow2(-52), pow2(-260));
  }

  /*! \brief
    Build one of the unbounded interval fixtures.

    \return
    The selected interval.

    \param kind
    One selects [2, +infinity), two selects (-infinity, -2], and other
    values select the universe.

    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
    @verifies PPL-SPEC-001009
    @verifies PPL-SPEC-001010
    @verifies PPL-SPEC-001015
  */
  static I
  unbounded_interval(unsigned kind) {
    I value(UNIVERSE);
    if (kind == 1) {
      value.build(i_constraint(GREATER_OR_EQUAL, 2));
    } else if (kind == 2) {
      value.build(i_constraint(LESS_OR_EQUAL, -2));
    }
    return value;
  }

  /*! \brief
    Build a selected unbounded interval-form fixture.

    \return
    The selected constant, affine or product form.

    \param kind
    Interval selector passed to unbounded_interval().

    \param shape
    Zero selects a constant, one adds Variable(2), and two multiplies
    Variable(2) by the interval.

    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
    @verifies PPL-SPEC-001009
    @verifies PPL-SPEC-001010
    @verifies PPL-SPEC-001015
  */
  static F
  unbounded_form(unsigned kind, unsigned shape) {
    const I value(unbounded_interval(kind));
    if (shape == 2) {
      F result{Variable(2)};
      result *= value;
      return result;
    }
    F result(value);
    if (shape == 1) {
      result += F(Variable(2));
    }
    return result;
  }

  /*! @verifies PPL-SPEC-001000
      @verifies PPL-SPEC-001004
      @verifies PPL-SPEC-001005
      @verifies PPL-SPEC-001006
      @verifies PPL-SPEC-001008 */
  static bool
  unbounded_rounded_parent_refusals() {
    Box_Type intervals(3);
    intervals.set_interval(Variable(0), I(7));
    intervals.set_interval(Variable(1), I(13));
    intervals.set_interval(Variable(2), I(1));
    const Store entry = {{0, F(I(7))}, {1, F(I(13))}};
    for (unsigned kind = 0; kind != 3; ++kind) {
      for (unsigned shape = 0; shape != 3; ++shape) {
        for (unsigned operation = 0; operation != 4; ++operation) {
          for (unsigned side = 0; side != (operation < 2 ? 2U : 1U); ++side) {
            for (bool alias : {false, true}) {
              Trace trace;
              const F bad(unbounded_form(kind, shape));
              auto* first = new Leaf(side == 0 ? bad : F(I(3)), trace, 1);
              Leaf* second =
                operation == 3
                  ? nullptr
                  : new Leaf(side == 0 ? F(I(3)) : bad, trace, 2);
              std::unique_ptr<B> expression;
              switch (operation) {
              case 0:
                expression.reset(new Sum(first, second));
                break;
              case 1:
                expression.reset(new Difference(first, second));
                break;
              case 2:
                expression.reset(new Quotient(first, second));
                break;
              default:
                expression.reset(new Cast(first));
                break;
              }
              const F first_before(first->value);
              const F second_before(second ? second->value : F(I(0)));
              Store store(entry);
              F separate{Variable(5)};
              const auto evaluate = [&]() {
                return expression->linearize(intervals, store,
                                             alias ? store.at(0) : separate);
              };
              if (evaluate() || first->value != first_before ||
                  (second && second->value != second_before) ||
                  store.at(1) != entry.at(1) || (!alias && store != entry)) {
                return false;
              }
              store = entry;
              separate = F(I(19));
              first->value = F(I(6));
              if (second) {
                second->value = F(I(3));
              }
              const int expected = operation == 0   ? 9
                                   : operation == 1 ? 3
                                   : operation == 2 ? 2
                                                    : 6;
              if (!evaluate() ||
                  !encloses(alias ? store.at(0) : separate, {{7, 13, 1}},
                            expected) ||
                  store.at(1) != entry.at(1) || (!alias && store != entry)) {
                return false;
              }
              const unsigned children = second ? 2U : 1U;
              expression.reset();
              if (trace.live != 0 || trace.deleted != children) {
                return false;
              }
            }
          }
        }
      }
    }
    return true;
  }

  /*! @verifies PPL-SPEC-001000
      @verifies PPL-SPEC-001007
      @verifies PPL-SPEC-001012 */
  static bool
  zero_times_unbounded_values() {
    Box_Type intervals(3);
    intervals.set_interval(Variable(0), I(7));
    intervals.set_interval(Variable(1), I(13));
    intervals.set_interval(Variable(2), I(1));
    const Store entry = {{0, F(I(7))}, {1, F(I(13))}};
    for (unsigned kind = 0; kind != 3; ++kind) {
      for (unsigned shape = 0; shape != 3; ++shape) {
        for (int scalar : {-2, 0, 3}) {
          for (bool reverse : {false, true}) {
            for (bool alias : {false, true}) {
              Trace trace;
              const F bad(unbounded_form(kind, shape));
              auto* first = new Leaf(reverse ? bad : F(I(scalar)), trace, 1);
              auto* second = new Leaf(reverse ? F(I(scalar)) : bad, trace, 2);
              Product product(first, second);
              const F first_before(first->value),
                second_before(second->value);
              Store store(entry);
              F separate{Variable(5)};
              const auto evaluate = [&]() {
                return product.linearize(intervals, store,
                                         alias ? store.at(0) : separate);
              };
              const bool succeeded = evaluate();
              if (succeeded != (scalar == 0) ||
                  first->value != first_before ||
                  second->value != second_before ||
                  store.at(1) != entry.at(1) || (!alias && store != entry)) {
                return false;
              }
              if (!succeeded) {
                continue;
              }
              const F& output = alias ? store.at(0) : separate;
              if (!output.OK() ||
                  output.space_dimension() != bad.space_dimension() ||
                  !error_present(output) ||
                  !encloses(output, {{7, 13, 1}}, 0)) {
                return false;
              }
              for (unsigned i = 0; i != output.space_dimension(); ++i) {
                if (output.coefficient(Variable(i)) != 0) {
                  return false;
                }
              }
              for (auto* failed : {first, second}) {
                store = entry;
                separate = F(I(19));
                failed->succeeds = false;
                if (evaluate()) {
                  return false;
                }
                failed->succeeds = true;
              }
            }
          }
        }
      }
    }
    // A sound caller override may be unbounded; refusal must remain safe.
    Trace trace;
    Product product(new Leaf(F(I(0)), trace, 1),
                    new Leaf(unbounded_form(0, 1), trace, 2));
    Store store;
    F output;
    const I saved_error(B::absolute_error);
    bool refused;
    B::absolute_error = I(UNIVERSE);
    try {
      refused = !product.linearize(intervals, store, output);
    } catch (...) {
      B::absolute_error = saved_error;
      throw;
    }
    B::absolute_error = saved_error;
    output = F(I(19));
    return refused && product.linearize(intervals, store, output) &&
           !B::overflows(output) && error_present(output) &&
           B::absolute_error == saved_error;
  }

  /*! @verifies PPL-SPEC-001000
      @verifies PPL-SPEC-001008 */
  static bool
  unbounded_divisor_values() {
    Box_Type intervals(0);
    const Store store;
    for (unsigned kind : {1U, 2U}) {
      Trace trace;
      auto* numerator = new Leaf(F(I(1)), trace, 1);
      auto* denominator = new Leaf(F(unbounded_interval(kind)), trace, 2);
      Quotient quotient(numerator, denominator);
      const F saved_numerator(numerator->value),
        saved_denominator(denominator->value);
      F output;
      if (!quotient.linearize(intervals, store, output) ||
          numerator->value != saved_numerator ||
          denominator->value != saved_denominator) {
        return false;
      }
      for (int divisor : {2, 4, 16}) {
        if (!encloses(output, {{0, 0, 0}},
                      mpq_class(kind == 1 ? 1 : -1, divisor))) {
          return false;
        }
      }
    }
    return true;
  }

  /*! \brief
    Run the named owned-expression contract checks for this numeric profile.

    On the first failure, print the native profile size and failing group
    name to standard error.

    \return
    True if all 23 groups pass.

    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008
    @verifies PPL-SPEC-001009
    @verifies PPL-SPEC-001010
    @verifies PPL-SPEC-001015
  */
  static bool
  run() {
    const std::array<std::pair<const char*, bool (*)()>, 23> groups = {
      {{"leaves", leaves},
       {"ownership/callbacks", ownership_and_callbacks},
       {"unary", unary_nodes},
       {"sum/difference", sums_and_differences},
       {"product", products},
       {"division", quotients},
       {"swaps", swaps},
       {"helpers", helpers},
       {"errors", error_profiles},
       {"assignment", assignment},
       {"relative error entry", relative_error_uses_source_entry_value},
       {"aliased sums",
        []() {
          return store_alias_images(false);
        }},
       {"aliased differences",
        []() {
          return store_alias_images(true);
        }},
       {"aliased callbacks", store_alias_callback_failures},
       {"borrowed assignment", borrowed_assignment_donors},
       {"aliased parent contexts", store_alias_parent_contexts},
       {"rounding oracle",
        []() {
          return binary32(1 + pow2(-24)) == 1 &&
                 binary32(1 + 3 * pow2(-24)) == 1 + pow2(-22);
        }},
       {"custom radix powers", custom_radix_power_intervals},
       {"custom radix forms", custom_radix_error_forms},
       {"named error enclosures", named_error_enclosures},
       {"unbounded rounded parents", unbounded_rounded_parent_refusals},
       {"zero times unbounded", zero_times_unbounded_values},
       {"unbounded divisors", unbounded_divisor_values}}};
    for (const auto& group : groups) {
      if (!group.second()) {
        std::cerr << sizeof(N) << "-byte native profile: " << group.first
                  << " failed\n";
        return false;
      }
    }
    return true;
  }
};
#endif
} // namespace

/*!
  \brief Run the ownedexpressionspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
  @verifies PPL-SPEC-001009
  @verifies PPL-SPEC-001010
  @verifies PPL-SPEC-001015
*/
int
main() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Init lifetime;
  bool result = true;
#if PPL_SUPPORTED_FLOAT
  result = Model<float>::run() && result;
#endif
#if PPL_SUPPORTED_DOUBLE
  result = Model<double>::run() && result;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = Model<long double>::run() && result;
#endif
  return result ? 0 : 1;
#else
  return 77;
#endif
}
