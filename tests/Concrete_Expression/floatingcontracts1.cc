/* Test floating error caches, multiplication policies and symbolic joins.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include "C_Expr_defs.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <limits>
#include <type_traits>

namespace {

/* @verifies PPL-SPEC-000991
   @verifies PPL-SPEC-000996
   @verifies PPL-SPEC-001007 */
struct Tracked_Interval_Policy : Floating_Real_Open_Interval_Info_Policy {
  static constexpr bool check_inexact = true;
};

/* @verifies PPL-SPEC-000991
   @verifies PPL-SPEC-000996
   @verifies PPL-SPEC-001007 */
typedef Interval_Info_Bitset<unsigned long, Tracked_Interval_Policy>
  Tracked_Interval_Info;
/* @verifies PPL-SPEC-000991
   @verifies PPL-SPEC-000996
   @verifies PPL-SPEC-001007 */
typedef Interval_Info_Bitset<unsigned,
                             Floating_Real_Closed_Interval_Info_Policy>
  Closed_Interval_Info;

/* @verifies PPL-SPEC-000991
   @verifies PPL-SPEC-000996
   @verifies PPL-SPEC-001007 */
struct Closed_Extended_Interval_Policy
  : Floating_Real_Closed_Interval_Info_Policy {
  static constexpr bool may_contain_infinity = true;
};

/* @verifies PPL-SPEC-000991
   @verifies PPL-SPEC-000996
   @verifies PPL-SPEC-001007 */
typedef Interval_Info_Bitset<unsigned, Closed_Extended_Interval_Policy>
  Closed_Extended_Interval_Info;

/* @verifies PPL-SPEC-000991
   @verifies PPL-SPEC-000996
   @verifies PPL-SPEC-001007 */
template <typename Format>
struct Three_Field_Format {
  static const unsigned BASE = Format::BASE;
  static const int EXPONENT_BIAS = Format::EXPONENT_BIAS;
  static const unsigned MANTISSA_BITS = Format::MANTISSA_BITS;
};

/*!
  @verifies PPL-SPEC-001012
*/
struct Decimal_Format {
  static const unsigned BASE = 10;
  static const int EXPONENT_BIAS = 1;
  static const unsigned MANTISSA_BITS = 1;
};

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000999
  @verifies PPL-SPEC-001007
*/
template <typename ITV>
ITV
interval(typename ITV::boundary_type lower,
         typename ITV::boundary_type upper) {
  ITV result(lower);
  result.join_assign(upper);
  return result;
}

/*!
  @verifies PPL-SPEC-001012
  @verifies PPL-SPEC-001013
  @verifies PPL-SPEC-001594
*/
mpq_class
binary_power(int exponent) {
  mpq_class result(1);
  if (exponent < 0) {
    result.get_den() <<= static_cast<unsigned>(-exponent);
  } else {
    result.get_num() <<= static_cast<unsigned>(exponent);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001012
  @verifies PPL-SPEC-001013
  @verifies PPL-SPEC-001594
*/
template <typename Boundary>
mpq_class
exact(Boundary value) {
  mpq_class result;
  Checked::assign_mpq_numeric_float(result, value);
  return result;
}

/*!
  @verifies PPL-SPEC-001013
  @verifies PPL-SPEC-001594
*/
template <typename Format, typename ITV>
bool
cached_error() {
  typedef typename ITV::boundary_type Boundary;
  const int exponent = std::is_same<Format, float_ibm_single>::value
                         ? -260
                         : static_cast<int>(msb_position(Format::BASE)) *
                             (1 - Format::EXPONENT_BIAS -
                              static_cast<int>(Format::MANTISSA_BITS));
  const mpq_class minimum =
    exact(std::numeric_limits<Boundary>::denorm_min());
  const mpq_class error = std::max(binary_power(exponent), minimum);
  const ITV& first =
    compute_absolute_error<ITV>(Format::floating_point_format);
  const ITV& legacy = Floating_Point_Expression<ITV, Format>::absolute_error;
  const ITV saved(first);
  if (!first.OK() || !first.is_bounded() || first.is_empty() ||
      first.lower() >= 0 || first.upper() <= 0 ||
      exact(first.lower()) != -error || exact(first.upper()) != error ||
      first.lower_is_open() || first.upper_is_open() || !legacy.OK() ||
      legacy != first) {
    return false;
  }
  for (unsigned i = 0; i != 4; ++i) {
    const ITV& repeated =
      compute_absolute_error<ITV>(Format::floating_point_format);
    if (&repeated != &first || repeated != saved) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001013
  @verifies PPL-SPEC-001594
*/
template <typename ITV>
bool
every_cached_format() {
  for (Floating_Point_Format unsupported :
       {IBM_DOUBLE, static_cast<Floating_Point_Format>(IBM_DOUBLE + 1)}) {
    try {
      compute_absolute_error<ITV>(unsupported);
      return false;
    } catch (const std::invalid_argument&) {
    }
  }
  return cached_error<float_ieee754_half, ITV>() &&
         cached_error<float_ieee754_single, ITV>() &&
         cached_error<float_ieee754_double, ITV>() &&
         cached_error<float_ibm_single, ITV>() &&
         cached_error<float_ieee754_quad, ITV>() &&
         cached_error<float_intel_double_extended, ITV>();
}

/*! @verifies PPL-SPEC-001013 Exercises the owning floating-expression
 * interface. */
/*! @verifies PPL-SPEC-001594 */
bool
cache_contracts() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok &= every_cached_format<fl_r_oc>() &&
        every_cached_format<Interval<float, Closed_Interval_Info>>() &&
        every_cached_format<Interval<float, Tracked_Interval_Info>>();
#endif
#if PPL_SUPPORTED_DOUBLE
  ok &= every_cached_format<db_r_oc>() &&
        every_cached_format<Interval<double, Closed_Interval_Info>>() &&
        every_cached_format<Interval<double, Tracked_Interval_Info>>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok &= every_cached_format<ld_r_oc>() &&
        every_cached_format<Interval<long double, Closed_Interval_Info>>() &&
        every_cached_format<Interval<long double, Tracked_Interval_Info>>();
#endif
  return ok;
}

/* @verifies PPL-SPEC-000991
   @verifies PPL-SPEC-000996
   @verifies PPL-SPEC-001007 */
template <typename ITV>
class Oracle final : public FP_Oracle<C_Expr, ITV> {
public:
  Box<ITV> store;

  /* @verifies PPL-SPEC-000991
     @verifies PPL-SPEC-000996
     @verifies PPL-SPEC-001007 */
  Oracle() : store(2) {
  }

  /* @verifies PPL-SPEC-000986 */
  bool
  get_interval(dimension_type dim, ITV& result) const override {
    result = store.get_interval(Variable(dim));
    return true;
  }

  /* @verifies PPL-SPEC-000986 */
  bool
  get_fp_constant_value(const Floating_Point_Constant<C_Expr>&,
                        ITV&) const override {
    return false;
  }

  /* @verifies PPL-SPEC-000986 */
  bool
  get_integer_expr_value(const Concrete_Expression<C_Expr>&,
                         ITV&) const override {
    return false;
  }

  /* @verifies PPL-SPEC-000987 */
  bool
  get_associated_dimensions(const Approximable_Reference<C_Expr>& expr,
                            std::set<dimension_type>& result) const override {
    result = expr.dimensions;
    return true;
  }
};

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-001007
*/
template <typename ITV>
bool
encloses_product(const Linear_Form<ITV>& form, typename ITV::boundary_type x,
                 typename ITV::boundary_type y) {
  // Evaluate the returned affine form over an exact rational point.  This
  // avoids using interval arithmetic itself as the enclosure oracle.
  mpq_class lower = exact(form.inhomogeneous_term().lower());
  mpq_class upper = exact(form.inhomogeneous_term().upper());
  const mpq_class values[] = {exact(x), exact(y)};
  for (unsigned i = 0; i != 2; ++i) {
    const ITV& coefficient = form.coefficient(Variable(i));
    const mpq_class a = exact(coefficient.lower()) * values[i];
    const mpq_class b = exact(coefficient.upper()) * values[i];
    lower += std::min(a, b);
    upper += std::max(a, b);
  }
  const mpq_class product = values[0] * values[1];
  return lower <= product && product <= upper;
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-001007
*/
template <typename ITV>
bool
multiplication_apis() {
  typedef typename ITV::boundary_type Boundary;
  typedef std::conditional_t<
    ANALYZED_FP_FORMAT == IEEE754_SINGLE, float_ieee754_single,
    std::conditional_t<ANALYZED_FP_FORMAT == IEEE754_DOUBLE,
                       float_ieee754_double, float_ieee754_quad>>
    Format;
  static_assert(Format::floating_point_format == ANALYZED_FP_FORMAT,
                "Unsupported test analyzed format");
  typedef Linear_Form<ITV> Form;
  const auto rounding = fpu_get_rounding_direction();
  const Boundary maximum = std::numeric_limits<Boundary>::max();
  const ITV narrow = interval<ITV>(Boundary(-0.5), Boundary(0.5));
  const ITV wide = interval<ITV>(-maximum, maximum);
  const ITV small = interval<ITV>(Boundary(-2), Boundary(3));
  const ITV unit(1);
  bool first = false;
  if (!Implementation::select_multiplication_operand(wide, narrow, first) ||
      first ||
      !Implementation::select_multiplication_operand(narrow, wide, first) ||
      !first ||
      !Implementation::select_multiplication_operand(wide, wide, first) ||
      !first ||
      !Implementation::select_multiplication_operand(small, small, first) ||
      !first ||
      !Implementation::select_multiplication_operand(ITV(UNIVERSE), unit,
                                                     first) ||
      first ||
      !Implementation::select_multiplication_operand(unit, ITV(UNIVERSE),
                                                     first) ||
      !first ||
      Implementation::select_multiplication_operand(ITV(UNIVERSE),
                                                    ITV(UNIVERSE), first)) {
    return false;
  }
  const Concrete_Expression_Type type =
    Concrete_Expression_Type::floating_point(Format::floating_point_format);
  const Integer_Interval zero(mpz_class(0));
  const Approximable_Reference<C_Expr> x(type, zero, 0), y(type, zero, 1);
  const Binary_Operator<C_Expr> expression(type, Binary_Operator<C_Expr>::MUL,
                                           &x, &y);
  const std::map<dimension_type, Form> symbolic;
  for (unsigned reverse = 0; reverse != 2; ++reverse) {
    Oracle<ITV> oracle;
    oracle.store.set_interval(Variable(reverse), wide);
    oracle.store.set_interval(Variable(1 - reverse), narrow);
    Form concrete_result, legacy_result;
    typedef Three_Field_Format<Format> Legacy_Format;
    Multiplication_Floating_Point_Expression<ITV, Legacy_Format> legacy(
      new Variable_Floating_Point_Expression<ITV, Legacy_Format>(0),
      new Variable_Floating_Point_Expression<ITV, Legacy_Format>(1));
    if (!linearize(expression, oracle, symbolic, concrete_result) ||
        !legacy.linearize(oracle.store, symbolic, legacy_result)) {
      return false;
    }
    for (Boundary extreme : {-maximum, Boundary(0), maximum}) {
      for (Boundary coefficient :
           {Boundary(-0.5), Boundary(0), Boundary(0.5)}) {
        const Boundary xv = reverse ? coefficient : extreme;
        const Boundary yv = reverse ? extreme : coefficient;
        if (!encloses_product(concrete_result, xv, yv) ||
            !encloses_product(legacy_result, xv, yv)) {
          return false;
        }
      }
    }
  }
  return fpu_get_rounding_direction() == rounding;
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000996 */
/*! @verifies PPL-SPEC-001007 Exercises the owning floating-expression
 * interface. */
bool
multiplication_contracts() {
  typedef FP_Interval::boundary_type Boundary;
  typedef Interval<Boundary, Closed_Interval_Info> Finite_Interval;
  const Boundary maximum = std::numeric_limits<Boundary>::max();
  bool first = false;
  // A full-width subtraction would overflow before it could be inspected
  // under this finite-only policy; half-width comparison must remain valid.
  std::feclearexcept(FE_OVERFLOW);
  if (!Implementation::select_multiplication_operand(
        interval<Finite_Interval>(-maximum, maximum),
        interval<Finite_Interval>(Boundary(-1), Boundary(1)), first) ||
      first || std::fetestexcept(FE_OVERFLOW)) {
    return false;
  }
  return multiplication_apis<FP_Interval>() &&
         multiplication_apis<
           Interval<Boundary, Closed_Extended_Interval_Info>>() &&
         multiplication_apis<Interval<Boundary, Tracked_Interval_Info>>();
}

/*! @verifies PPL-SPEC-001012 Exercises the owning floating-expression
 * interface. */
bool
legacy_descriptors() {
  typedef FP_Interval::boundary_type Boundary;
  // The IBM double descriptor has no floating_point_format field. Its
  // legacy error must still instantiate and cover normalized underflow.
  const FP_Interval& ibm =
    Floating_Point_Expression<FP_Interval, float_ibm_double>::absolute_error;
  const mpq_class error = std::max(
    binary_power(-260), exact(std::numeric_limits<Boundary>::denorm_min()));
  const FP_Interval& decimal =
    Floating_Point_Expression<FP_Interval, Decimal_Format>::absolute_error;
  // Nonbinary descriptors keep their pow calculation as well as the
  // documented three-field interface.
  const Boundary tenth = std::pow(Boundary(10), Boundary(-1));
  return ibm.OK() && ibm.is_bounded() && exact(ibm.lower()) == -error &&
         exact(ibm.upper()) == error && decimal.OK() &&
         decimal.is_bounded() && decimal.lower() == -tenth &&
         decimal.upper() == tenth;
}

/* @verifies PPL-SPEC-001377 */
template <typename Poly, typename ITV>
bool
midpoint_image(typename ITV::boundary_type lower,
               typename ITV::boundary_type upper, int value, bool exact_image,
               bool open = false) {
  const Variable x(0), y(1);
  Poly actual(2);
  actual.add_constraint(x == value);
  Linear_Form<ITV> form(x);
  ITV coefficient = interval<ITV>(lower, upper);
  // Force singleton/emptiness caches to be populated before the arithmetic.
  if (!coefficient.OK() || coefficient.is_empty()) {
    return false;
  }
  coefficient.is_singleton();
  if (open) {
    coefficient.remove_inf();
    coefficient.remove_sup();
  }
  form *= coefficient;
  const auto rounding = fpu_get_rounding_direction();
  actual.affine_form_image(y, form);
  const mpq_class a = exact(lower) * value;
  const mpq_class b = exact(upper) * value;
  const mpq_class lo = std::min(a, b), hi = std::max(a, b);
  Poly expected(2);
  expected.add_constraint(x == value);
  if (open && ITV::info_type::store_open &&
      std::is_same<Poly, NNC_Polyhedron>::value) {
    expected.add_constraint(Coefficient(lo.get_den()) * y >
                            Coefficient(lo.get_num()));
    expected.add_constraint(Coefficient(hi.get_den()) * y <
                            Coefficient(hi.get_num()));
  } else {
    expected.add_constraint(Coefficient(lo.get_den()) * y >=
                            Coefficient(lo.get_num()));
    expected.add_constraint(Coefficient(hi.get_den()) * y <=
                            Coefficient(hi.get_num()));
  }
  if (!actual.OK() || !actual.contains(expected) ||
      (exact_image && actual != expected) ||
      fpu_get_rounding_direction() != rounding) {
    nout << "midpoint image failed: " << lower << ", " << upper
         << ", x=" << value << ", exact=" << exact_image << endl;
    print_constraints(actual, "actual midpoint image");
    print_constraints(expected, "rational oracle");
    return false;
  }
  return true;
}

/* @verifies PPL-SPEC-001377 */
template <typename Poly, typename ITV>
bool
midpoint_policy() {
  typedef typename ITV::boundary_type Boundary;
  if (!midpoint_image<Poly, ITV>(Boundary(-2), Boundary(3), -1, false) ||
      !midpoint_image<Poly, ITV>(Boundary(1), Boundary(2), 1, true) ||
      !midpoint_image<Poly, ITV>(Boundary(1), Boundary(3), -1, false, true)) {
    return false;
  }
  if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
    // The exact endpoint numerators/denominators below require GMP
    // coefficients; bounded builds still exercise ordinary dyadic cases.
    return true;
  } else {
    const Boundary maximum = std::numeric_limits<Boundary>::max();
    const Boundary tiny = std::numeric_limits<Boundary>::denorm_min();
    const Boundary adjacent = std::nextafter(Boundary(1), Boundary(2));
    return midpoint_image<Poly, ITV>(Boundary(1), adjacent, 1, false) &&
           midpoint_image<Poly, ITV>(-adjacent, Boundary(-1), -1, false) &&
           midpoint_image<Poly, ITV>(maximum, maximum, 1, true) &&
           midpoint_image<Poly, ITV>(-maximum, maximum, 0, true) &&
           midpoint_image<Poly, ITV>(-maximum, maximum, 1, false) &&
           midpoint_image<Poly, ITV>(tiny, tiny, 1, true) &&
           midpoint_image<Poly, ITV>(-tiny, tiny, -1, false);
  }
}

/* @verifies PPL-SPEC-001377 */
template <typename Poly>
bool
midpoint_domain() {
  typedef FP_Interval::boundary_type Boundary;
  return midpoint_policy<Poly, FP_Interval>() &&
         midpoint_policy<Poly, Interval<Boundary, Tracked_Interval_Info>>() &&
         midpoint_policy<Poly,
                         Interval<Boundary, Closed_Extended_Interval_Info>>();
}

/*!
  \brief Check midpoint contracts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001377
*/
bool
midpoint_contracts() {
  return midpoint_domain<C_Polyhedron>() && midpoint_domain<NNC_Polyhedron>();
}

/* @verifies PPL-SPEC-001377 */
template <typename Poly>
bool
polyhedral_preconditions() {
  const Variable x(0), y(1);
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    const Poly input(1, kind);
    for (bool invalid_form : {false, true}) {
      Poly actual(input);
      try {
        actual.affine_form_image(invalid_form ? x : y,
                                 FP_Linear_Form(invalid_form ? y : x));
        return false;
      } catch (const std::invalid_argument&) {
        if (!actual.OK() || actual != input) {
          return false;
        }
      }
    }
  }
  Poly actual(2);
  actual.add_constraint(y == 7);
  actual.affine_form_image(x, FP_Linear_Form(FP_Interval(UNIVERSE)));
  if (!actual.OK() || !actual.is_universe()) {
    return false;
  }
  actual.add_constraint(y == 7);
  FP_Linear_Form uncertain(x);
  uncertain *= interval<FP_Interval>(-1, 1);
  actual.affine_form_image(x, uncertain);
  return actual.OK() && actual.is_universe();
}

/*!
  \brief Check midpoint preconditions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001377
*/
bool
midpoint_preconditions() {
  return polyhedral_preconditions<C_Polyhedron>() &&
         polyhedral_preconditions<NNC_Polyhedron>();
}

/*! @verifies PPL-SPEC-000990 Checks both operand orders, sparse high keys and
 * self/empty joins. */
bool
complete_store_join() {
  const Variable x(0), y(1), z(2);
  FP_Linear_Form_Abstract_Store left, right;
  left[0] = FP_Linear_Form(x);
  left[3] = FP_Linear_Form(y);
  left[8] = FP_Linear_Form(FP_Interval(4));
  left[100000] = FP_Linear_Form(z);
  right[0] = left[0];
  right[3] = FP_Linear_Form(z);
  right[8] = left[8];
  right[900000] = FP_Linear_Form(x);
  FP_Linear_Form_Abstract_Store expected;
  expected[0] = left[0];
  expected[8] = left[8];
  FP_Linear_Form_Abstract_Store swapped(right);
  upper_bound_assign(swapped, left);
  upper_bound_assign(left, right);
  if (left != expected || swapped != expected) {
    return false;
  }
  upper_bound_assign(left, left);
  if (left != expected) {
    return false;
  }
  const FP_Linear_Form_Abstract_Store empty;
  upper_bound_assign(left, empty);
  upper_bound_assign(left, right);
  return left.empty();
}

// These oracles use literal rational geometry, including non-dyadic cuts.
/* @verifies PPL-SPEC-001020 */
bool
propagation_geometry(const FP_Interval_Abstract_Store& result,
                     const FP_Interval_Abstract_Store& input,
                     const NNC_Polyhedron& projection,
                     const NNC_Polyhedron& envelope, bool exact_result) {
  const dimension_type dim = input.space_dimension();
  if (result.space_dimension() != dim || !result.OK()) {
    return false;
  }
  // Exact floating endpoints can need more coefficient bits than the
  // configured integer type.  Keep the comparisons in GMP rationals.
  const Rational_Box actual(result);
  const Rational_Box original(input);
  const Rational_Box exact_projection(projection);
  const Rational_Box exact_envelope(envelope);
  // These literal projections and envelopes are Cartesian.  Check this
  // before using their interval hulls in an equivalent inclusion test.
  if (NNC_Polyhedron(exact_projection) != projection ||
      NNC_Polyhedron(exact_envelope) != envelope) {
    return false;
  }
  return actual.OK() && actual.space_dimension() == dim &&
         actual.contains(exact_projection) && original.contains(actual) &&
         exact_envelope.contains(actual) &&
         (!exact_result || actual == exact_projection);
}

/*!
  \brief Check floating equality propagation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001020
*/
bool
floating_equality_propagation() {
  const Variable A(0);
  const Variable B(1);
  FP_Interval_Abstract_Store input(2);
  input.add_constraint(A >= -2);
  input.add_constraint(A <= 2);
  input.add_constraint(B == 0);
  const FP_Interval_Abstract_Store snapshot(input);
  NNC_Polyhedron literal_input(2);
  literal_input.add_constraint(A >= -2);
  literal_input.add_constraint(A <= 2);
  literal_input.add_constraint(B == 0);
  if (!input.OK() || NNC_Polyhedron(input) != literal_input) {
    return false;
  }

  const std::array<int, 2> signs = {{-1, 1}};
  const std::array<int, 2> numerators = {{1, 3}};
  bool ok = true;
  for (const int sign : signs) {
    for (const int numerator : numerators) {
      const Constraint c = 3 * sign * A + B == numerator;
      const Constraint saved(c);
      FP_Interval_Abstract_Store result(input);
      result.propagate_constraint(c);

      // B=0 leaves the unique exact point A=sign*numerator/3.
      NNC_Polyhedron projection(2, EMPTY);
      Generator vertex = point(sign * numerator * A, 3);
      vertex.set_space_dimension(2);
      projection.add_generator(vertex);
      NNC_Polyhedron envelope(2);
      envelope.add_constraint(B == 0);
      if (sign > 0) {
        envelope.add_constraint(A >= 0);
        envelope.add_constraint(A <= 1);
      } else {
        envelope.add_constraint(A >= -1);
        envelope.add_constraint(A <= 0);
      }
      const bool geometry = propagation_geometry(result, input, projection,
                                                 envelope, numerator == 3);
      const bool preserved = input == snapshot && input.OK() && c == saved;
      nout << "floating equality propagation: sign=" << sign
           << " numerator=" << numerator << " geometry=" << geometry
           << " preserved=" << preserved << std::endl;
      if (!geometry) {
        print_constraints(result, "*** actual equality propagation ***");
        print_constraints(projection, "*** exact equality point ***");
      }
      ok = geometry && preserved && ok;
    }
  }
  // A later negative coefficient must also divide an unfixed interval.
  FP_Interval_Abstract_Store later_input(2);
  later_input.add_constraint(A == 0);
  later_input.add_constraint(B >= -2);
  later_input.add_constraint(B <= 2);
  const FP_Interval_Abstract_Store later_snapshot(later_input);
  NNC_Polyhedron literal_later_input(2);
  literal_later_input.add_constraint(A == 0);
  literal_later_input.add_constraint(B >= -2);
  literal_later_input.add_constraint(B <= 2);
  if (!later_input.OK() ||
      NNC_Polyhedron(later_input) != literal_later_input) {
    return false;
  }
  for (const int numerator : numerators) {
    const Constraint c = A - 3 * B == numerator;
    const Constraint saved(c);
    FP_Interval_Abstract_Store result(later_input);
    result.propagate_constraint(c);
    NNC_Polyhedron projection(2, EMPTY);
    Generator vertex = point(-numerator * B, 3);
    vertex.set_space_dimension(2);
    projection.add_generator(vertex);
    NNC_Polyhedron envelope(2);
    envelope.add_constraint(A == 0);
    envelope.add_constraint(B >= -1);
    envelope.add_constraint(B <= 0);
    const bool geometry = propagation_geometry(
      result, later_input, projection, envelope, numerator == 3);
    const bool preserved =
      later_input == later_snapshot && later_input.OK() && c == saved;
    nout << "floating equality propagation: free-variable=B numerator="
         << numerator << " geometry=" << geometry
         << " preserved=" << preserved << std::endl;
    if (!geometry) {
      print_constraints(result, "*** actual later-negative equality ***");
      print_constraints(projection,
                        "*** exact later-negative equality point ***");
    }
    ok = geometry && preserved && ok;
  }
  return ok;
}

/*!
  \brief Check floating contributor propagation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001020
*/
bool
floating_contributor_propagation() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);

  struct Case {
    int coefficient;
    int sign;
    bool strict;
    bool unbounded;
  };

  const std::array<Case, 7> cases = {{{5, 1, false, false},
                                      {5, 1, true, false},
                                      {4, 1, false, false},
                                      {4, 1, true, false},
                                      {5, -1, false, false},
                                      {4, -1, true, false},
                                      {5, 1, false, true}}};
  bool ok = true;
  for (std::size_t i = 0; i < cases.size(); ++i) {
    const Case& test = cases[i];
    FP_Interval_Abstract_Store input(3);
    input.add_constraint(B > -1);
    if (!test.unbounded) {
      input.add_constraint(B <= 2);
    }
    input.add_constraint(C >= 0);
    input.add_constraint(C < 3);
    const FP_Interval_Abstract_Store snapshot(input);
    NNC_Polyhedron literal_input(3);
    literal_input.add_constraint(B > -1);
    if (!test.unbounded) {
      literal_input.add_constraint(B <= 2);
    }
    literal_input.add_constraint(C >= 0);
    literal_input.add_constraint(C < 3);
    if (!input.OK() || NNC_Polyhedron(input) != literal_input) {
      return false;
    }
    const Linear_Expression expression =
      test.sign * test.coefficient * A - 2 * B + 3 * C;
    const Constraint c = test.strict ? expression < 4 : expression <= 4;
    const Constraint saved(c);
    FP_Interval_Abstract_Store result(input);
    result.propagate_constraint(c);

    // The support of 4+2B-3C is 8, attained at B=2,C=0.
    // With unbounded upper B every component projection is unchanged.
    NNC_Polyhedron projection(literal_input);
    NNC_Polyhedron envelope(literal_input);
    if (!test.unbounded) {
      const Linear_Expression functional = test.sign * test.coefficient * A;
      projection.add_constraint(test.strict ? functional < 8
                                            : functional <= 8);
      envelope.add_constraint(test.sign * A <= 2);
    }
    // Dyadic cuts isolate endpoint openness; non-dyadic cuts use enclosure.
    const bool geometry =
      propagation_geometry(result, input, projection, envelope,
                           test.unbounded || test.coefficient == 4);
    const bool preserved = input == snapshot && input.OK() && c == saved;
    nout << "floating contributor propagation: case=" << i
         << " geometry=" << geometry << " preserved=" << preserved
         << std::endl;
    if (!geometry) {
      print_constraints(result, "*** actual contributor propagation ***");
      print_constraints(projection, "*** exact contributor projection ***");
    }
    ok = geometry && preserved && ok;
  }
  return ok;
}

#if PPL_COEFFICIENT_BITS == 0
// These overflow fixtures need integer coefficients beyond native FP range.
/*!
  \brief Check floating overflow propagation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001020
*/
bool
floating_overflow_propagation() {
  typedef FP_Interval::boundary_type Boundary;
  typedef Select_Temp_Boundary_Type<Boundary>::type Temporary;
  const Variable A(0);
  const Variable B(1);
  FP_Interval_Abstract_Store input(2);
  input.add_constraint(A >= -1);
  input.add_constraint(A <= 1);
  input.add_constraint(B == 0);
  const FP_Interval_Abstract_Store snapshot(input);
  NNC_Polyhedron literal_input(2);
  literal_input.add_constraint(A >= -1);
  literal_input.add_constraint(A <= 1);
  literal_input.add_constraint(B == 0);
  if (!input.OK() || NNC_Polyhedron(input) != literal_input) {
    return false;
  }
  // Size this valid integer against the temporary format: float may promote.
  const unsigned int exponent =
    static_cast<unsigned int>(std::numeric_limits<Temporary>::max_exponent) +
    32U;
  Coefficient huge = 1;
  huge <<= exponent;
  const std::array<int, 2> signs = {{-1, 1}};
  bool ok = true;
  for (unsigned int large = 0; large != 2; ++large) {
    const Coefficient coefficient = large != 0 ? huge : Coefficient(4);
    for (const int sign : signs) {
      const Constraint c = sign * coefficient * A <= 1;
      const Constraint saved(c);
      FP_Interval_Abstract_Store result(input);
      result.propagate_constraint(c);
      // Exact slabs[-1,1/K] and[-1/K,1] include tiny feasible signed points.
      NNC_Polyhedron projection(literal_input);
      projection.add_constraint(sign * coefficient * A <= 1);
      const bool geometry = propagation_geometry(result, input, projection,
                                                 literal_input, large == 0);
      const bool preserved = input == snapshot && input.OK() && c == saved;
      nout << "floating overflow propagation: large=" << large
           << " sign=" << sign << " temporary-exponent=" << exponent
           << " geometry=" << geometry << " preserved=" << preserved
           << std::endl;
      if (!geometry) {
        print_constraints(result, "*** actual overflow propagation ***");
        print_constraints(projection, "*** exact overflow slab ***");
      }
      ok = geometry && preserved && ok;
    }
  }
  return ok;
}
#endif

/*!
  \brief Check floating coupled equality propagation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001020
*/
bool
floating_coupled_equality_propagation() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  bool ok = true;
  for (unsigned int test = 0; test != 3; ++test) {
    FP_Interval_Abstract_Store input(3);
    input.add_constraint(A == 0);
    input.add_constraint(B >= -2);
    input.add_constraint(B <= 2);
    input.add_constraint(test == 0 ? C > 0 : C >= 0);
    if (test != 2) {
      input.add_constraint(test == 1 ? C < 1 : C <= 1);
    }
    const FP_Interval_Abstract_Store snapshot(input);
    NNC_Polyhedron literal_input(3);
    literal_input.add_constraint(A == 0);
    literal_input.add_constraint(B >= -2);
    literal_input.add_constraint(B <= 2);
    literal_input.add_constraint(test == 0 ? C > 0 : C >= 0);
    if (test != 2) {
      literal_input.add_constraint(test == 1 ? C < 1 : C <= 1);
    }
    if (!input.OK() || NNC_Polyhedron(input) != literal_input) {
      return false;
    }
    const Constraint c = A - 2 * B - 2 * C == 1;
    const Constraint saved(c);
    FP_Interval_Abstract_Store result(input);
    result.propagate_constraint(c);

    // B=-1/2-C. The unbounded case also has C<=3/2 from B>=-2.
    NNC_Polyhedron projection(literal_input);
    projection.add_constraint(test == 0 ? 2 * B < -1 : 2 * B <= -1);
    if (test == 2) {
      projection.add_constraint(2 * C <= 3);
    } else {
      projection.add_constraint(test == 1 ? 2 * B > -3 : 2 * B >= -3);
    }
    const bool geometry =
      propagation_geometry(result, input, projection, literal_input, true);
    const bool preserved = input == snapshot && input.OK() && c == saved;
    nout << "floating coupled equality: case=" << test
         << " geometry=" << geometry << " preserved=" << preserved
         << std::endl;
    if (!geometry) {
      print_constraints(result, "*** actual coupled equality ***");
      print_constraints(projection, "*** literal Cartesian projection ***");
    }
    ok = geometry && preserved && ok;
  }
  return ok;
}

#if PPL_COEFFICIENT_BITS == 0
/*!
  \brief Check floating large rhs propagation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001020
*/
bool
floating_large_rhs_propagation() {
  typedef FP_Interval::boundary_type Boundary;
  typedef Select_Temp_Boundary_Type<Boundary>::type Temporary;
  const Variable A(0);
  const Variable B(1);
  const unsigned int exponent =
    static_cast<unsigned int>(std::numeric_limits<Temporary>::max_exponent) +
    32U;
  Coefficient rhs = 1;
  rhs <<= exponent;
  const std::array<int, 2> signs = {{-1, 1}};
  bool ok = true;
  for (unsigned int equality = 0; equality != 2; ++equality) {
    for (const int sign : signs) {
      FP_Interval_Abstract_Store input(2);
      input.add_constraint(sign * A >= 0);
      input.add_constraint(B == 0);
      const FP_Interval_Abstract_Store snapshot(input);
      NNC_Polyhedron literal_input(2);
      literal_input.add_constraint(sign * A >= 0);
      literal_input.add_constraint(B == 0);
      if (!input.OK() || NNC_Polyhedron(input) != literal_input) {
        return false;
      }
      const Constraint c =
        equality != 0 ? A + B == sign * rhs : sign * A + B <= rhs;
      const Constraint saved(c);
      FP_Interval_Abstract_Store result(input);
      result.propagate_constraint(c);

      // The exact singleton or slab is nonempty even beyond native range.
      NNC_Polyhedron projection(literal_input);
      projection.add_constraint(equality != 0 ? A == sign * rhs
                                              : sign * A <= rhs);
      const bool geometry =
        propagation_geometry(result, input, projection, literal_input, false);
      const bool preserved = input == snapshot && input.OK() && c == saved;
      nout << "floating large rhs: equality=" << equality << " sign=" << sign
           << " temporary-exponent=" << exponent << " geometry=" << geometry
           << " preserved=" << preserved << std::endl;
      if (!geometry) {
        print_constraints(result, "*** actual large RHS ***");
        print_constraints(projection, "*** exact large-RHS projection ***");
      }
      ok = geometry && preserved && ok;
    }
  }
  return ok;
}

/* @verifies PPL-SPEC-001020 */
template <typename Boundary>
Coefficient
literal_binary_maximum() {
  static_assert(std::numeric_limits<Boundary>::radix == 2,
                "These configured floating boundaries are binary.");
  Coefficient result = 1;
  result <<= std::numeric_limits<Boundary>::digits;
  --result;
  result <<= std::numeric_limits<Boundary>::max_exponent -
             std::numeric_limits<Boundary>::digits;
  return result;
}

/*!
  \brief Check floating finite product propagation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001020
*/
bool
floating_finite_product_propagation() {
  typedef FP_Interval::boundary_type Boundary;
  typedef Select_Temp_Boundary_Type<Boundary>::type Temporary;
  const Variable A(0);
  const Variable B(1);
  // Both inputs convert exactly: a single binary power and native maximum.
  Coefficient coefficient = 1;
  coefficient <<= std::numeric_limits<Temporary>::max_exponent - 2;
  const Coefficient maximum = literal_binary_maximum<Boundary>();
  const Coefficient product = coefficient * maximum;
  const Coefficient temporary_maximum = literal_binary_maximum<Temporary>();
  const bool coefficient_finite = coefficient <= temporary_maximum;
  const bool product_overflows = product > temporary_maximum;
  if (!coefficient_finite || !product_overflows) {
    return false;
  }
  const std::array<int, 2> signs = {{-1, 1}};
  bool ok = true;
  for (const int sign : signs) {
    FP_Interval_Abstract_Store input(2);
    input.add_constraint(sign * A >= 0);
    input.add_constraint(B == sign * maximum);
    const FP_Interval_Abstract_Store snapshot(input);
    NNC_Polyhedron literal_input(2);
    literal_input.add_constraint(sign * A >= 0);
    literal_input.add_constraint(B == sign * maximum);
    if (!input.OK() || NNC_Polyhedron(input) != literal_input) {
      return false;
    }
    const Constraint c = A - coefficient * B == 0;
    const Constraint saved(c);
    FP_Interval_Abstract_Store result(input);
    result.propagate_constraint(c);

    // A=K*B leaves a literal exact point; conservative overflow is allowed.
    NNC_Polyhedron projection(2, EMPTY);
    projection.add_generator(point(sign * product * A + sign * maximum * B));
    const bool geometry =
      propagation_geometry(result, input, projection, literal_input, false);
    const bool preserved = input == snapshot && input.OK() && c == saved;
    nout << "floating finite product: sign=" << sign
         << " coefficient-finite=" << coefficient_finite
         << " product-overflows=" << product_overflows
         << " geometry=" << geometry << " preserved=" << preserved
         << std::endl;
    if (!geometry) {
      print_constraints(result, "*** actual finite-input overflow ***");
      print_constraints(projection, "*** exact product point ***");
    }
    ok = geometry && preserved && ok;
  }
  return ok;
}

#endif

// Availability is legitimate external-analyzer information, not an exception
// injected into a library object. Donors stay alive throughout each history.
/* @verifies PPL-SPEC-000991
   @verifies PPL-SPEC-000996
   @verifies PPL-SPEC-001007 */
template <typename ITV>
class Availability_Oracle final : public FP_Oracle<C_Expr, ITV> {
public:
  /* @verifies PPL-SPEC-000991
     @verifies PPL-SPEC-000996
     @verifies PPL-SPEC-001007 */
  Availability_Oracle() {
    typedef typename ITV::boundary_type Boundary;
    delegate.store.set_interval(Variable(0),
                                interval<ITV>(Boundary(-3), Boundary(1)));
    delegate.store.set_interval(Variable(1),
                                interval<ITV>(Boundary(2), Boundary(5)));
  }

  /* @verifies PPL-SPEC-000986 */
  bool
  get_interval(dimension_type dim, ITV& result) const override {
    return dim < intervals_available.size() && intervals_available[dim] &&
           delegate.get_interval(dim, result);
  }

  /* @verifies PPL-SPEC-000986 */
  bool
  get_fp_constant_value(const Floating_Point_Constant<C_Expr>& expr,
                        ITV& result) const override {
    return delegate.get_fp_constant_value(expr, result);
  }

  /* @verifies PPL-SPEC-000986 */
  bool
  get_integer_expr_value(const Concrete_Expression<C_Expr>& expr,
                         ITV& result) const override {
    return delegate.get_integer_expr_value(expr, result);
  }

  /* @verifies PPL-SPEC-000987 */
  bool
  get_associated_dimensions(const Approximable_Reference<C_Expr>& expr,
                            std::set<dimension_type>& result) const override {
    for (dimension_type dim : expr.dimensions) {
      if (dim >= dimensions_available.size() || !dimensions_available[dim]) {
        return false;
      }
    }
    return delegate.get_associated_dimensions(expr, result);
  }

  Oracle<ITV> delegate;
  std::array<bool, 2> intervals_available = {{true, true}};
  std::array<bool, 2> dimensions_available = {{true, true}};
};

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
*/
template <typename ITV>
bool
rational_point_enclosed(const Linear_Form<ITV>& form, const mpq_class& a,
                        const mpq_class& b, const mpq_class& expected) {
  if (!form.OK() || form.overflows() || form.space_dimension() > 2) {
    return false;
  }
  const ITV& constant = form.inhomogeneous_term();
  if (constant.is_empty() || !constant.is_bounded()) {
    return false;
  }
  mpq_class lower = exact(constant.lower());
  mpq_class upper = exact(constant.upper());
  const std::array<mpq_class, 2> point = {{a, b}};
  for (dimension_type i = 0; i != form.space_dimension(); ++i) {
    const ITV& coefficient = form.coefficient(Variable(i));
    if (coefficient.is_empty() || !coefficient.is_bounded()) {
      return false;
    }
    const mpq_class first = exact(coefficient.lower()) * point[i];
    const mpq_class second = exact(coefficient.upper()) * point[i];
    lower += std::min(first, second);
    upper += std::max(first, second);
  }
  return lower <= expected && expected <= upper;
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
*/
mpq_class
literal_binary_value(Concrete_Expression_BOP operation, const mpq_class& a,
                     const mpq_class& b) {
  switch (operation) {
  case Binary_Operator<C_Expr>::ADD:
    return a + b;
  case Binary_Operator<C_Expr>::SUB:
    return a - b;
  case Binary_Operator<C_Expr>::MUL:
    return a * b;
  default:
    // Every caller supplies one of the four arithmetic operations; b != 0.
    return a / b;
  }
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
*/
template <typename ITV>
bool
binary_witness_enclosures(const Linear_Form<ITV>& form,
                          Concrete_Expression_BOP operation) {
  for (int twice_a = -6; twice_a <= 2; ++twice_a) {
    mpq_class a(twice_a, 2);
    a.canonicalize();
    for (int twice_b = 4; twice_b <= 10; ++twice_b) {
      mpq_class b(twice_b, 2);
      b.canonicalize();
      if (!rational_point_enclosed(form, a, b,
                                   literal_binary_value(operation, a, b))) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
*/
bool
binary_missing_information_recovery(Concrete_Expression_BOP operation,
                                    dimension_type missing,
                                    bool interval_query) {
  const Concrete_Expression_Type type =
    Concrete_Expression_Type::floating_point(ANALYZED_FP_FORMAT);
  const Integer_Interval zero(mpz_class(0));
  const Approximable_Reference<C_Expr> a(type, zero, 0), b(type, zero, 1);
  const Binary_Operator<C_Expr> expression(type, operation, &a, &b);
  const std::map<dimension_type, FP_Linear_Form> symbolic;
  Availability_Oracle<FP_Interval> oracle;
  const auto snapshot = oracle.delegate.store;
  if (interval_query) {
    oracle.intervals_available[missing] = false;
  } else {
    oracle.dimensions_available[missing] = false;
  }
  FP_Linear_Form result(FP_Interval(17));
  // Failed output is unspecified; inspect only the status before recovery.
  if (linearize(expression, oracle, symbolic, result)) {
    return false;
  }
  oracle.intervals_available[missing] = true;
  oracle.dimensions_available[missing] = true;
  return linearize(expression, oracle, symbolic, result) &&
         binary_witness_enclosures(result, operation) &&
         oracle.delegate.store == snapshot && symbolic.empty();
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000994 */
bool
sum_missing_left_information_recovery() {
  return binary_missing_information_recovery(Binary_Operator<C_Expr>::ADD, 0,
                                             false);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000994 */
bool
sum_missing_right_information_recovery() {
  return binary_missing_information_recovery(Binary_Operator<C_Expr>::ADD, 1,
                                             false);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000995 */
bool
difference_missing_left_information_recovery() {
  return binary_missing_information_recovery(Binary_Operator<C_Expr>::SUB, 0,
                                             false);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000995 */
bool
difference_missing_right_information_recovery() {
  return binary_missing_information_recovery(Binary_Operator<C_Expr>::SUB, 1,
                                             false);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000996 */
bool
product_missing_left_information_recovery() {
  return binary_missing_information_recovery(Binary_Operator<C_Expr>::MUL, 0,
                                             false);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000996 */
bool
product_missing_right_information_recovery() {
  return binary_missing_information_recovery(Binary_Operator<C_Expr>::MUL, 1,
                                             false);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000997 */
bool
division_missing_numerator_information_recovery() {
  return binary_missing_information_recovery(Binary_Operator<C_Expr>::DIV, 0,
                                             false);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000997 */
bool
division_missing_denominator_information_recovery() {
  return binary_missing_information_recovery(Binary_Operator<C_Expr>::DIV, 1,
                                             false);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000996 */
bool
product_missing_first_interval_recovery() {
  return binary_missing_information_recovery(Binary_Operator<C_Expr>::MUL, 0,
                                             true);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000996 */
bool
product_missing_second_interval_recovery() {
  return binary_missing_information_recovery(Binary_Operator<C_Expr>::MUL, 1,
                                             true);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000997 */
bool
division_missing_denominator_interval_recovery() {
  return binary_missing_information_recovery(Binary_Operator<C_Expr>::DIV, 1,
                                             true);
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
*/
bool
unary_missing_information_recovery(Concrete_Expression_UOP operation) {
  const Concrete_Expression_Type type =
    Concrete_Expression_Type::floating_point(ANALYZED_FP_FORMAT);
  const Approximable_Reference<C_Expr> a(type, Integer_Interval(mpz_class(0)),
                                         0);
  const Unary_Operator<C_Expr> expression(type, operation, &a);
  const std::map<dimension_type, FP_Linear_Form> symbolic;
  Availability_Oracle<FP_Interval> oracle;
  const auto snapshot = oracle.delegate.store;
  FP_Linear_Form result(FP_Interval(17));
  oracle.dimensions_available[0] = false;
  if (linearize(expression, oracle, symbolic, result)) {
    return false;
  }
  oracle.dimensions_available[0] = true;
  if (!linearize(expression, oracle, symbolic, result)) {
    return false;
  }
  for (int a_value = -3; a_value <= 1; ++a_value) {
    const mpq_class expected(
      operation == Unary_Operator<C_Expr>::UMINUS ? -a_value : a_value);
    if (!rational_point_enclosed(result, mpq_class(a_value), 3, expected)) {
      return false;
    }
  }
  return oracle.delegate.store == snapshot && symbolic.empty();
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993 */
bool
unary_plus_missing_information_recovery() {
  return unary_missing_information_recovery(Unary_Operator<C_Expr>::UPLUS);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993 */
bool
unary_minus_missing_information_recovery() {
  return unary_missing_information_recovery(Unary_Operator<C_Expr>::UMINUS);
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
*/
template <typename ITV>
bool
policy_arithmetic_enclosures(Concrete_Expression_BOP operation) {
  const Concrete_Expression_Type type =
    Concrete_Expression_Type::floating_point(ANALYZED_FP_FORMAT);
  const Integer_Interval zero(mpz_class(0));
  const Approximable_Reference<C_Expr> a(type, zero, 0), b(type, zero, 1);
  const Binary_Operator<C_Expr> expression(type, operation, &a, &b);
  Availability_Oracle<ITV> oracle;
  const Box<ITV> snapshot = oracle.delegate.store;
  const std::map<dimension_type, Linear_Form<ITV>> symbolic;
  Linear_Form<ITV> result;
  const auto rounding = fpu_get_rounding_direction();
  return linearize(expression, oracle, symbolic, result) &&
         binary_witness_enclosures(result, operation) &&
         oracle.delegate.store == snapshot && symbolic.empty() &&
         fpu_get_rounding_direction() == rounding;
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
*/
bool
every_policy_arithmetic(Concrete_Expression_BOP operation) {
  typedef FP_Interval::boundary_type Boundary;
  return policy_arithmetic_enclosures<FP_Interval>(operation) &&
         policy_arithmetic_enclosures<
           Interval<Boundary, Closed_Interval_Info>>(operation) &&
         policy_arithmetic_enclosures<
           Interval<Boundary, Closed_Extended_Interval_Info>>(operation) &&
         policy_arithmetic_enclosures<
           Interval<Boundary, Tracked_Interval_Info>>(operation);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000994 */
bool
sum_interval_policy_enclosures() {
  return every_policy_arithmetic(Binary_Operator<C_Expr>::ADD);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000995 */
bool
difference_interval_policy_enclosures() {
  return every_policy_arithmetic(Binary_Operator<C_Expr>::SUB);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000997 */
bool
division_interval_policy_enclosures() {
  return every_policy_arithmetic(Binary_Operator<C_Expr>::DIV);
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000996 */
bool
product_interval_policy_enclosures() {
  return every_policy_arithmetic(Binary_Operator<C_Expr>::MUL);
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000998
*/
template <typename ITV>
bool
policy_cast_enclosures() {
  const Concrete_Expression_Type wider =
    Concrete_Expression_Type::floating_point(IEEE754_QUAD);
  const Concrete_Expression_Type narrower =
    Concrete_Expression_Type::floating_point(IEEE754_SINGLE);
  const Approximable_Reference<C_Expr> a(wider,
                                         Integer_Interval(mpz_class(0)), 0);
  const Cast_Operator<C_Expr> expression(narrower, &a);
  Availability_Oracle<ITV> oracle;
  const Box<ITV> snapshot = oracle.delegate.store;
  const std::map<dimension_type, Linear_Form<ITV>> symbolic;
  Linear_Form<ITV> result;
  const auto rounding = fpu_get_rounding_direction();
  if (!linearize(expression, oracle, symbolic, result)) {
    return false;
  }
  for (int twice_a = -6; twice_a <= 2; ++twice_a) {
    mpq_class value(twice_a, 2);
    value.canonicalize();
    if (!rational_point_enclosed(result, value, 3, value)) {
      return false;
    }
  }
  return oracle.delegate.store == snapshot && symbolic.empty() &&
         fpu_get_rounding_direction() == rounding;
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000998 */
bool
cast_interval_policy_enclosures() {
  typedef FP_Interval::boundary_type Boundary;
  return policy_cast_enclosures<FP_Interval>() &&
         policy_cast_enclosures<Interval<Boundary, Closed_Interval_Info>>() &&
         policy_cast_enclosures<
           Interval<Boundary, Closed_Extended_Interval_Info>>() &&
         policy_cast_enclosures<Interval<Boundary, Tracked_Interval_Info>>();
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000999 */
bool
reference_partial_hull_failure_recovery() {
  const Concrete_Expression_Type type =
    Concrete_Expression_Type::floating_point(ANALYZED_FP_FORMAT);
  Approximable_Reference<C_Expr> reference(type,
                                           Integer_Interval(mpz_class(0)), 0);
  reference.dimensions.insert(1);
  Availability_Oracle<FP_Interval> oracle;
  const auto snapshot = oracle.delegate.store;
  const std::map<dimension_type, FP_Linear_Form> symbolic;
  oracle.intervals_available[1] = false;
  FP_Linear_Form result(FP_Interval(17));
  if (linearize(reference, oracle, symbolic, result)) {
    return false;
  }
  oracle.intervals_available[1] = true;
  const FP_Interval hull = interval<FP_Interval>(-3, 5);
  return linearize(reference, oracle, symbolic, result) &&
         result == FP_Linear_Form(hull) && result.OK() &&
         oracle.delegate.store == snapshot && symbolic.empty();
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000996 */
bool
product_unbounded_information_recovery() {
  const Concrete_Expression_Type type =
    Concrete_Expression_Type::floating_point(ANALYZED_FP_FORMAT);
  const Integer_Interval zero(mpz_class(0));
  const Approximable_Reference<C_Expr> a(type, zero, 0), b(type, zero, 1);
  const Binary_Operator<C_Expr> expression(type, Binary_Operator<C_Expr>::MUL,
                                           &a, &b);
  Availability_Oracle<FP_Interval> oracle;
  const auto bounded = oracle.delegate.store;
  const std::map<dimension_type, FP_Linear_Form> symbolic;
  oracle.delegate.store = Box<FP_Interval>(2);
  FP_Linear_Form result(FP_Interval(17));
  if (linearize(expression, oracle, symbolic, result)) {
    return false;
  }
  oracle.delegate.store = bounded;
  return linearize(expression, oracle, symbolic, result) &&
         binary_witness_enclosures(result, Binary_Operator<C_Expr>::MUL) &&
         oracle.delegate.store == bounded && symbolic.empty();
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000997 */
bool
division_unbounded_sign_separated_denominators() {
  const Concrete_Expression_Type type =
    Concrete_Expression_Type::floating_point(ANALYZED_FP_FORMAT);
  const Integer_Interval zero(mpz_class(0));
  const Approximable_Reference<C_Expr> a(type, zero, 0), b(type, zero, 1);
  const Binary_Operator<C_Expr> expression(type, Binary_Operator<C_Expr>::DIV,
                                           &a, &b);
  const std::map<dimension_type, FP_Linear_Form> symbolic;
  for (int sign : {-1, 1}) {
    Availability_Oracle<FP_Interval> oracle;
    FP_Interval ray(UNIVERSE);
    ray.build(i_constraint(sign > 0 ? GREATER_OR_EQUAL : LESS_OR_EQUAL,
                           FP_Interval::boundary_type(2 * sign)));
    oracle.delegate.store.set_interval(Variable(1), ray);
    const auto snapshot = oracle.delegate.store;
    FP_Linear_Form result;
    if (!linearize(expression, oracle, symbolic, result)) {
      return false;
    }
    for (int a_value = -3; a_value <= 1; ++a_value) {
      for (int magnitude : {2, 3, 5, 100}) {
        mpq_class expected(a_value, sign * magnitude);
        expected.canonicalize();
        if (!rational_point_enclosed(result, mpq_class(a_value),
                                     mpq_class(sign * magnitude), expected)) {
          return false;
        }
      }
    }
    if (oracle.delegate.store != snapshot || !symbolic.empty()) {
      return false;
    }
  }
  return true;
}

// Empty intervals remain bounded under these two empty-enabled policies.
// Closed_Extended_Interval_Info forbids empty values and is excluded here.
// Selection must
// return before evaluating an empty operand's reversed endpoint pair.
/* @verifies PPL-SPEC-001007 */
template <typename ITV>
bool
empty_multiplication_selection_for(unsigned scenario) {
  const ITV empty(EMPTY);
  const ITV finite = interval<ITV>(-2, 3);
  const ITV unbounded(UNIVERSE);
  if (!empty.OK() || !empty.is_empty() || !empty.is_bounded()) {
    return false;
  }
  const ITV& first = scenario == 1   ? finite
                     : scenario == 3 ? unbounded
                                     : empty;
  const ITV& second = scenario == 0   ? finite
                      : scenario == 4 ? unbounded
                                      : empty;
  const ITV saved_first(first), saved_second(second);
  const auto rounding = fpu_get_rounding_direction();
  for (bool stale_choice : {false, true}) {
    bool intervalize_first = stale_choice;
    if (!Implementation::select_multiplication_operand(first, second,
                                                       intervalize_first) ||
        intervalize_first != (scenario != 3) || first != saved_first ||
        second != saved_second || fpu_get_rounding_direction() != rounding) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001007 */
template <unsigned First, unsigned Last>
bool
empty_multiplication_selection_policies() {
  using Boundary = FP_Interval::boundary_type;
  for (unsigned scenario = First; scenario != Last; ++scenario) {
    if (!empty_multiplication_selection_for<FP_Interval>(scenario) ||
        !empty_multiplication_selection_for<
          Interval<Boundary, Tracked_Interval_Info>>(scenario)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check multiplication selection accepts each empty operand order.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001007
*/
bool
multiplication_selection_accepts_each_empty_operand_order() {
  return empty_multiplication_selection_policies<0, 2>();
}

/*!
  \brief Check multiplication selection of two empty operands is stable.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001007
*/
bool
multiplication_selection_of_two_empty_operands_is_stable() {
  return empty_multiplication_selection_policies<2, 3>();
}

/*!
  \brief Check multiplication selection keeps empty and unbounded states
  distinct.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001007
*/
bool
multiplication_selection_keeps_empty_and_unbounded_states_distinct() {
  return empty_multiplication_selection_policies<3, 5>();
}

/* @verifies PPL-SPEC-001007 */
template <typename ITV>
bool
exact_dyadic_multiplication_width_matrix_for() {
  const auto rounding = fpu_get_rounding_direction();
  for (int left_center : {-8, 0, 8}) {
    for (int right_center : {-8, 0, 8}) {
      for (int left_width : {0, 1, 2, 3, 7, 8, 16}) {
        for (int right_width : {0, 1, 2, 3, 7, 8, 16}) {
          const ITV left =
            interval<ITV>(left_center, left_center + left_width);
          const ITV right =
            interval<ITV>(right_center, right_center + right_width);
          const ITV saved_left(left), saved_right(right);
          // All endpoints and half-widths are small dyadic values.  Their
          // arithmetic is exact, so comparison reduces to integer widths.
          bool first = left_width > right_width;
          if (!Implementation::select_multiplication_operand(left, right,
                                                             first) ||
              first != (left_width <= right_width) || left != saved_left ||
              right != saved_right ||
              fpu_get_rounding_direction() != rounding) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check multiplication selection matches exact dyadic widths and ties.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001007
*/
bool
multiplication_selection_matches_exact_dyadic_widths_and_ties() {
  using Boundary = FP_Interval::boundary_type;
  return exact_dyadic_multiplication_width_matrix_for<FP_Interval>() &&
         exact_dyadic_multiplication_width_matrix_for<
           Interval<Boundary, Closed_Extended_Interval_Info>>() &&
         exact_dyadic_multiplication_width_matrix_for<
           Interval<Boundary, Tracked_Interval_Info>>();
}


/*! @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-001007 */
bool
multiplication_orientations_have_incomparable_precision() {
  using ITV = FP_Interval;
  using Form = FP_Linear_Form;
  using Format = std::conditional_t<
    ANALYZED_FP_FORMAT == IEEE754_SINGLE, float_ieee754_single,
    std::conditional_t<ANALYZED_FP_FORMAT == IEEE754_DOUBLE,
                       float_ieee754_double, float_ieee754_quad>>;
  using Legacy_Format = Three_Field_Format<Format>;
  const auto type = Concrete_Expression_Type::floating_point(ANALYZED_FP_FORMAT);
  const Integer_Interval zero(0);
  const Approximable_Reference<C_Expr> x(type, zero, 0), y(type, zero, 1);
  const Binary_Operator<C_Expr> xy(type, Binary_Operator<C_Expr>::MUL, &x, &y);
  const Binary_Operator<C_Expr> yx(type, Binary_Operator<C_Expr>::MUL, &y, &x);
  Oracle<ITV> oracle;
  const ITV unit = interval<ITV>(0, 1);
  oracle.store.set_interval(Variable(0), unit);
  oracle.store.set_interval(Variable(1), unit);
  const FP_Linear_Form_Abstract_Store symbolic;
  Form first, second, owning_first, owning_second;
  Multiplication_Floating_Point_Expression<ITV, Legacy_Format> old_xy(
    new Variable_Floating_Point_Expression<ITV, Legacy_Format>(0),
    new Variable_Floating_Point_Expression<ITV, Legacy_Format>(1));
  Multiplication_Floating_Point_Expression<ITV, Legacy_Format> old_yx(
    new Variable_Floating_Point_Expression<ITV, Legacy_Format>(1),
    new Variable_Floating_Point_Expression<ITV, Legacy_Format>(0));
  if (!linearize(xy, oracle, symbolic, first)
      || !linearize(yx, oracle, symbolic, second)
      || !old_xy.linearize(oracle.store, symbolic, owning_first)
      || !old_yx.linearize(oracle.store, symbolic, owning_second)) return false;
  const auto upper_at = [](const Form& form, int a, int b) {
    ITV value = form.inhomogeneous_term();
    value += form.coefficient(Variable(0)) * ITV(a);
    value += form.coefficient(Variable(1)) * ITV(b);
    return value.upper();
  };
  // The rounding allowance is much smaller than these separating thresholds.
  // At (1,0), [0,1]y is tighter; at (0,1), [0,1]x is tighter.
  for (const Form* form : {&first, &owning_first}) {
    if (!(upper_at(*form, 1, 0) < 0.25 && upper_at(*form, 0, 1) > 0.75)) {
      return false;
    }
  }
  for (const Form* form : {&second, &owning_second}) {
    if (!(upper_at(*form, 0, 1) < 0.25 && upper_at(*form, 1, 0) > 0.75)) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(multiplication_orientations_have_incomparable_precision);
DO_TEST(cache_contracts);
DO_TEST(multiplication_contracts);
DO_TEST(legacy_descriptors);
DO_TEST(midpoint_contracts);
DO_TEST(midpoint_preconditions);
DO_TEST(complete_store_join);
DO_TEST(floating_equality_propagation);
DO_TEST(floating_contributor_propagation);

#if PPL_COEFFICIENT_BITS == 0
DO_TEST(floating_overflow_propagation);
#endif
DO_TEST(floating_coupled_equality_propagation);
#if PPL_COEFFICIENT_BITS == 0
DO_TEST(floating_large_rhs_propagation);
DO_TEST(floating_finite_product_propagation);
#endif
DO_TEST(sum_missing_left_information_recovery);
DO_TEST(sum_missing_right_information_recovery);
DO_TEST(difference_missing_left_information_recovery);
DO_TEST(difference_missing_right_information_recovery);
DO_TEST(product_missing_left_information_recovery);
DO_TEST(product_missing_right_information_recovery);
DO_TEST(division_missing_numerator_information_recovery);
DO_TEST(division_missing_denominator_information_recovery);
DO_TEST(product_missing_first_interval_recovery);
DO_TEST(product_missing_second_interval_recovery);
DO_TEST(division_missing_denominator_interval_recovery);
DO_TEST(unary_plus_missing_information_recovery);
DO_TEST(unary_minus_missing_information_recovery);
DO_TEST(sum_interval_policy_enclosures);
DO_TEST(difference_interval_policy_enclosures);
DO_TEST(division_interval_policy_enclosures);
DO_TEST(product_interval_policy_enclosures);
DO_TEST(cast_interval_policy_enclosures);
DO_TEST(reference_partial_hull_failure_recovery);
DO_TEST(product_unbounded_information_recovery);
DO_TEST(division_unbounded_sign_separated_denominators);
DO_TEST(multiplication_selection_accepts_each_empty_operand_order);
DO_TEST(multiplication_selection_of_two_empty_operands_is_stable);
DO_TEST(multiplication_selection_keeps_empty_and_unbounded_states_distinct);
DO_TEST(multiplication_selection_matches_exact_dyadic_widths_and_ties);
END_MAIN
