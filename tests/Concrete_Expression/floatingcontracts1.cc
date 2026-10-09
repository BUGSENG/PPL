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

struct Tracked_Interval_Policy : Floating_Real_Open_Interval_Info_Policy {
  const_bool_nodef(check_inexact, true);
};

typedef Interval_Info_Bitset<unsigned long, Tracked_Interval_Policy>
  Tracked_Interval_Info;
typedef Interval_Info_Bitset<unsigned,
                            Floating_Real_Closed_Interval_Info_Policy>
  Closed_Interval_Info;

struct Closed_Extended_Interval_Policy
  : Floating_Real_Closed_Interval_Info_Policy {
  const_bool_nodef(may_contain_infinity, true);
};
typedef Interval_Info_Bitset<unsigned, Closed_Extended_Interval_Policy>
  Closed_Extended_Interval_Info;

template <typename Format>
struct Three_Field_Format {
  static const unsigned BASE = Format::BASE;
  static const int EXPONENT_BIAS = Format::EXPONENT_BIAS;
  static const unsigned MANTISSA_BITS = Format::MANTISSA_BITS;
};

struct Decimal_Format {
  static const unsigned BASE = 10;
  static const int EXPONENT_BIAS = 1;
  static const unsigned MANTISSA_BITS = 1;
};

template <typename ITV>
ITV interval(typename ITV::boundary_type lower,
             typename ITV::boundary_type upper) {
  ITV result(lower);
  result.join_assign(upper);
  return result;
}

mpq_class binary_power(int exponent) {
  mpq_class result(1);
  if (exponent < 0) {
    result.get_den() <<= static_cast<unsigned>(-exponent);
  }
  else {
    result.get_num() <<= static_cast<unsigned>(exponent);
  }
  return result;
}

template <typename Boundary>
mpq_class exact(Boundary value) {
  mpq_class result;
  Checked::assign_mpq_numeric_float(result, value);
  return result;
}

template <typename Format, typename ITV>
bool cached_error() {
  typedef typename ITV::boundary_type Boundary;
  const int exponent = std::is_same<Format, float_ibm_single>::value
    ? -260 : static_cast<int>(msb_position(Format::BASE))
      * (1 - Format::EXPONENT_BIAS - static_cast<int>(Format::MANTISSA_BITS));
  const mpq_class minimum = exact(std::numeric_limits<Boundary>::denorm_min());
  const mpq_class error = std::max(binary_power(exponent), minimum);
  const ITV& first = compute_absolute_error<ITV>(Format::floating_point_format);
  const ITV& legacy
    = Floating_Point_Expression<ITV, Format>::absolute_error;
  const ITV saved(first);
  if (!first.OK() || !first.is_bounded() || first.is_empty()
      || first.lower() >= 0 || first.upper() <= 0
      || exact(first.lower()) != -error || exact(first.upper()) != error
      || first.lower_is_open() || first.upper_is_open()
      || !legacy.OK() || legacy != first) {
    return false;
  }
  for (unsigned i = 0; i != 4; ++i) {
    const ITV& repeated
      = compute_absolute_error<ITV>(Format::floating_point_format);
    if (&repeated != &first || repeated != saved) {
      return false;
    }
  }
  return true;
}

template <typename ITV>
bool every_cached_format() {
  for (Floating_Point_Format unsupported : {IBM_DOUBLE,
         static_cast<Floating_Point_Format>(IBM_DOUBLE + 1)}) {
    try {
      compute_absolute_error<ITV>(unsupported);
      return false;
    }
    catch (const std::invalid_argument&) {
    }
  }
  return cached_error<float_ieee754_half, ITV>()
    && cached_error<float_ieee754_single, ITV>()
    && cached_error<float_ieee754_double, ITV>()
    && cached_error<float_ibm_single, ITV>()
    && cached_error<float_ieee754_quad, ITV>()
    && cached_error<float_intel_double_extended, ITV>();
}

bool cache_contracts() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok &= every_cached_format<fl_r_oc>()
    && every_cached_format<Interval<float, Closed_Interval_Info>>()
    && every_cached_format<Interval<float, Tracked_Interval_Info>>();
#endif
#if PPL_SUPPORTED_DOUBLE
  ok &= every_cached_format<db_r_oc>()
    && every_cached_format<Interval<double, Closed_Interval_Info>>()
    && every_cached_format<Interval<double, Tracked_Interval_Info>>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok &= every_cached_format<ld_r_oc>()
    && every_cached_format<Interval<long double, Closed_Interval_Info>>()
    && every_cached_format<Interval<long double, Tracked_Interval_Info>>();
#endif
  return ok;
}

template <typename ITV>
class Oracle final : public FP_Oracle<C_Expr, ITV> {
public:
  Box<ITV> store;
  Oracle() : store(2) {}
  bool get_interval(dimension_type dim, ITV& result) const override {
    result = store.get_interval(Variable(dim));
    return true;
  }
  bool get_fp_constant_value(const Floating_Point_Constant<C_Expr>&,
                             ITV&) const override {
    return false;
  }
  bool get_integer_expr_value(const Concrete_Expression<C_Expr>&,
                              ITV&) const override {
    return false;
  }
  bool get_associated_dimensions(const Approximable_Reference<C_Expr>& expr,
                                std::set<dimension_type>& result) const override {
    result = expr.dimensions;
    return true;
  }
};

template <typename ITV>
bool encloses_product(const Linear_Form<ITV>& form,
                      typename ITV::boundary_type x,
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
  const mpq_class product = values[0]*values[1];
  return lower <= product && product <= upper;
}

template <typename ITV>
bool multiplication_apis() {
  typedef typename ITV::boundary_type Boundary;
  typedef std::conditional_t<ANALYZED_FP_FORMAT == IEEE754_SINGLE,
    float_ieee754_single,
    std::conditional_t<ANALYZED_FP_FORMAT == IEEE754_DOUBLE,
      float_ieee754_double, float_ieee754_quad>> Format;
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
  if (!Implementation::select_multiplication_operand(wide, narrow, first)
      || first
      || !Implementation::select_multiplication_operand(narrow, wide, first)
      || !first
      || !Implementation::select_multiplication_operand(wide, wide, first)
      || !first
      || !Implementation::select_multiplication_operand(small, small, first)
      || !first
      || !Implementation::select_multiplication_operand(ITV(UNIVERSE), unit,
                                                       first)
      || first
      || !Implementation::select_multiplication_operand(unit, ITV(UNIVERSE),
                                                       first)
      || !first
      || Implementation::select_multiplication_operand(ITV(UNIVERSE),
                                                       ITV(UNIVERSE), first)) {
    return false;
  }
  const Concrete_Expression_Type type
    = Concrete_Expression_Type::floating_point(Format::floating_point_format);
  const Integer_Interval zero(mpz_class(0));
  const Approximable_Reference<C_Expr> x(type, zero, 0), y(type, zero, 1);
  const Binary_Operator<C_Expr> expression(type, Binary_Operator<C_Expr>::MUL,
                                          &x, &y);
  const std::map<dimension_type, Form> symbolic;
  for (unsigned reverse = 0; reverse != 2; ++reverse) {
    Oracle<ITV> oracle;
    oracle.store.set_interval(Variable(reverse), wide);
    oracle.store.set_interval(Variable(1-reverse), narrow);
    Form concrete_result, legacy_result;
    typedef Three_Field_Format<Format> Legacy_Format;
    Multiplication_Floating_Point_Expression<ITV, Legacy_Format> legacy(
      new Variable_Floating_Point_Expression<ITV, Legacy_Format>(0),
      new Variable_Floating_Point_Expression<ITV, Legacy_Format>(1));
    if (!linearize(expression, oracle, symbolic, concrete_result)
        || !legacy.linearize(oracle.store, symbolic, legacy_result)) {
      return false;
    }
    for (Boundary extreme : {-maximum, Boundary(0), maximum}) {
      for (Boundary coefficient : {Boundary(-0.5), Boundary(0), Boundary(0.5)}) {
        const Boundary xv = reverse ? coefficient : extreme;
        const Boundary yv = reverse ? extreme : coefficient;
        if (!encloses_product(concrete_result, xv, yv)
            || !encloses_product(legacy_result, xv, yv)) {
          return false;
        }
      }
    }
  }
  return fpu_get_rounding_direction() == rounding;
}

bool multiplication_contracts() {
  typedef FP_Interval::boundary_type Boundary;
  typedef Interval<Boundary, Closed_Interval_Info> Finite_Interval;
  const Boundary maximum = std::numeric_limits<Boundary>::max();
  bool first = false;
  // A full-width subtraction would overflow before it could be inspected
  // under this finite-only policy; half-width comparison must remain valid.
  std::feclearexcept(FE_OVERFLOW);
  if (!Implementation::select_multiplication_operand(
        interval<Finite_Interval>(-maximum, maximum),
        interval<Finite_Interval>(Boundary(-1), Boundary(1)), first)
      || first || std::fetestexcept(FE_OVERFLOW)) {
    return false;
  }
  return multiplication_apis<FP_Interval>()
    && multiplication_apis<Interval<Boundary, Closed_Extended_Interval_Info>>()
    && multiplication_apis<Interval<Boundary, Tracked_Interval_Info>>();
}

bool legacy_descriptors() {
  typedef FP_Interval::boundary_type Boundary;
  // The IBM double descriptor has no floating_point_format field. Its
  // legacy error must still instantiate and cover normalized underflow.
  const FP_Interval& ibm
    = Floating_Point_Expression<FP_Interval, float_ibm_double>::absolute_error;
  const mpq_class error = std::max(binary_power(-260),
    exact(std::numeric_limits<Boundary>::denorm_min()));
  const FP_Interval& decimal
    = Floating_Point_Expression<FP_Interval, Decimal_Format>::absolute_error;
  // Nonbinary descriptors keep their pow calculation as well as the
  // documented three-field interface.
  const Boundary tenth = std::pow(Boundary(10), Boundary(-1));
  return ibm.OK() && ibm.is_bounded()
    && exact(ibm.lower()) == -error && exact(ibm.upper()) == error
    && decimal.OK() && decimal.is_bounded()
    && decimal.lower() == -tenth && decimal.upper() == tenth;
}

template <typename Poly, typename ITV>
bool midpoint_image(typename ITV::boundary_type lower,
                    typename ITV::boundary_type upper,
                    int value, bool exact_image, bool open = false) {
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
  const mpq_class a = exact(lower)*value;
  const mpq_class b = exact(upper)*value;
  const mpq_class lo = std::min(a, b), hi = std::max(a, b);
  Poly expected(2);
  expected.add_constraint(x == value);
  if (open && ITV::info_type::store_open
      && std::is_same<Poly, NNC_Polyhedron>::value) {
    expected.add_constraint(Coefficient(lo.get_den())*y
                            > Coefficient(lo.get_num()));
    expected.add_constraint(Coefficient(hi.get_den())*y
                            < Coefficient(hi.get_num()));
  }
  else {
    expected.add_constraint(Coefficient(lo.get_den())*y
                            >= Coefficient(lo.get_num()));
    expected.add_constraint(Coefficient(hi.get_den())*y
                            <= Coefficient(hi.get_num()));
  }
  if (!actual.OK() || !actual.contains(expected)
      || (exact_image && actual != expected)
      || fpu_get_rounding_direction() != rounding) {
    nout << "midpoint image failed: " << lower << ", " << upper
         << ", x=" << value << ", exact=" << exact_image << endl;
    print_constraints(actual, "actual midpoint image");
    print_constraints(expected, "rational oracle");
    return false;
  }
  return true;
}

template <typename Poly, typename ITV>
bool midpoint_policy() {
  typedef typename ITV::boundary_type Boundary;
  if (!midpoint_image<Poly, ITV>(Boundary(-2), Boundary(3), -1, false)
      || !midpoint_image<Poly, ITV>(Boundary(1), Boundary(2), 1, true)
      || !midpoint_image<Poly, ITV>(Boundary(1), Boundary(3), -1,
                                   false, true)) {
    return false;
  }
  if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
    // The exact endpoint numerators/denominators below require GMP
    // coefficients; bounded builds still exercise ordinary dyadic cases.
    return true;
  }
  else {
    const Boundary maximum = std::numeric_limits<Boundary>::max();
    const Boundary tiny = std::numeric_limits<Boundary>::denorm_min();
    const Boundary adjacent = std::nextafter(Boundary(1), Boundary(2));
    return midpoint_image<Poly, ITV>(Boundary(1), adjacent, 1, false)
      && midpoint_image<Poly, ITV>(-adjacent, Boundary(-1), -1, false)
      && midpoint_image<Poly, ITV>(maximum, maximum, 1, true)
      && midpoint_image<Poly, ITV>(-maximum, maximum, 0, true)
      && midpoint_image<Poly, ITV>(-maximum, maximum, 1, false)
      && midpoint_image<Poly, ITV>(tiny, tiny, 1, true)
      && midpoint_image<Poly, ITV>(-tiny, tiny, -1, false);
  }
}

template <typename Poly>
bool midpoint_domain() {
  typedef FP_Interval::boundary_type Boundary;
  return midpoint_policy<Poly, FP_Interval>()
    && midpoint_policy<Poly, Interval<Boundary, Tracked_Interval_Info>>()
    && midpoint_policy<Poly,
                       Interval<Boundary, Closed_Extended_Interval_Info>>();
}

bool midpoint_contracts() {
  return midpoint_domain<C_Polyhedron>()
    && midpoint_domain<NNC_Polyhedron>();
}

template <typename Poly>
bool polyhedral_preconditions() {
  const Variable x(0), y(1);
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    const Poly input(1, kind);
    for (bool invalid_form : {false, true}) {
      Poly actual(input);
      try {
        actual.affine_form_image(invalid_form ? x : y,
                                 FP_Linear_Form(invalid_form ? y : x));
        return false;
      }
      catch (const std::invalid_argument&) {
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

bool midpoint_preconditions() {
  return polyhedral_preconditions<C_Polyhedron>()
    && polyhedral_preconditions<NNC_Polyhedron>();
}

bool complete_store_join() {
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
bool
propagation_geometry(const FP_Interval_Abstract_Store& result,
                     const FP_Interval_Abstract_Store& input,
                     const NNC_Polyhedron& projection,
                     const NNC_Polyhedron& envelope,
                     bool exact_result) {
  const dimension_type dim = input.space_dimension();
  if (result.space_dimension() != dim || !result.OK()) {
    return false;
  }
  const NNC_Polyhedron actual(result);
  const NNC_Polyhedron original(input);
  return actual.OK() && actual.space_dimension() == dim
    && actual.contains(projection) && original.contains(actual)
    && envelope.contains(actual) && (!exact_result || actual == projection);
}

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

  const std::array<int, 2> signs = {{ -1, 1 }};
  const std::array<int, 2> numerators = {{ 1, 3 }};
  bool ok = true;
  for (const int sign : signs) {
    for (const int numerator : numerators) {
      const Constraint c = 3*sign*A + B == numerator;
      const Constraint saved(c);
      FP_Interval_Abstract_Store result(input);
      result.propagate_constraint(c);

      // B=0 leaves the unique exact point A=sign*numerator/3.
      NNC_Polyhedron projection(2, EMPTY);
      Generator vertex = point(sign*numerator*A, 3);
      vertex.set_space_dimension(2);
      projection.add_generator(vertex);
      NNC_Polyhedron envelope(2);
      envelope.add_constraint(B == 0);
      if (sign > 0) {
        envelope.add_constraint(A >= 0);
        envelope.add_constraint(A <= 1);
      }
      else {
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
  if (!later_input.OK() || NNC_Polyhedron(later_input) != literal_later_input) {
    return false;
  }
  for (const int numerator : numerators) {
    const Constraint c = A - 3*B == numerator;
    const Constraint saved(c);
    FP_Interval_Abstract_Store result(later_input);
    result.propagate_constraint(c);
    NNC_Polyhedron projection(2, EMPTY);
    Generator vertex = point(-numerator*B, 3);
    vertex.set_space_dimension(2);
    projection.add_generator(vertex);
    NNC_Polyhedron envelope(2);
    envelope.add_constraint(A == 0);
    envelope.add_constraint(B >= -1);
    envelope.add_constraint(B <= 0);
    const bool geometry = propagation_geometry(result, later_input, projection,
                                                envelope, numerator == 3);
    const bool preserved = later_input == later_snapshot && later_input.OK()
      && c == saved;
    nout << "floating equality propagation: free-variable=B numerator="
         << numerator << " geometry=" << geometry
         << " preserved=" << preserved << std::endl;
    if (!geometry) {
      print_constraints(result, "*** actual later-negative equality ***");
      print_constraints(projection, "*** exact later-negative equality point ***");
    }
    ok = geometry && preserved && ok;
  }
  return ok;
}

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
  const std::array<Case, 7> cases = {{
    { 5, 1, false, false }, { 5, 1, true, false },
    { 4, 1, false, false }, { 4, 1, true, false },
    { 5, -1, false, false }, { 4, -1, true, false },
    { 5, 1, false, true }
  }};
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
    const Linear_Expression expression
      = test.sign*test.coefficient*A - 2*B + 3*C;
    const Constraint c = test.strict ? expression < 4 : expression <= 4;
    const Constraint saved(c);
    FP_Interval_Abstract_Store result(input);
    result.propagate_constraint(c);

    // The support of 4+2B-3C is 8, attained at B=2,C=0.
    // With unbounded upper B every component projection is unchanged.
    NNC_Polyhedron projection(literal_input);
    NNC_Polyhedron envelope(literal_input);
    if (!test.unbounded) {
      const Linear_Expression functional = test.sign*test.coefficient*A;
      projection.add_constraint(test.strict ? functional < 8 : functional <= 8);
      envelope.add_constraint(test.sign*A <= 2);
    }
    // Dyadic cuts isolate endpoint openness; non-dyadic cuts use enclosure.
    const bool geometry = propagation_geometry(result, input, projection,
      envelope, test.unbounded || test.coefficient == 4);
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
  const unsigned int exponent
    = static_cast<unsigned int>(std::numeric_limits<Temporary>::max_exponent)
      + 32U;
  Coefficient huge = 1;
  huge <<= exponent;
  const std::array<int, 2> signs = {{ -1, 1 }};
  bool ok = true;
  for (unsigned int large = 0; large != 2; ++large) {
    const Coefficient coefficient = large != 0 ? huge : Coefficient(4);
    for (const int sign : signs) {
      const Constraint c = sign*coefficient*A <= 1;
      const Constraint saved(c);
      FP_Interval_Abstract_Store result(input);
      result.propagate_constraint(c);
      // Exact slabs[-1,1/K] and[-1/K,1] include tiny feasible signed points.
      NNC_Polyhedron projection(literal_input);
      projection.add_constraint(sign*coefficient*A <= 1);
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
    const Constraint c = A - 2*B - 2*C == 1;
    const Constraint saved(c);
    FP_Interval_Abstract_Store result(input);
    result.propagate_constraint(c);

    // B=-1/2-C. The unbounded case also has C<=3/2 from B>=-2.
    NNC_Polyhedron projection(literal_input);
    projection.add_constraint(test == 0 ? 2*B < -1 : 2*B <= -1);
    if (test == 2) {
      projection.add_constraint(2*C <= 3);
    }
    else {
      projection.add_constraint(test == 1 ? 2*B > -3 : 2*B >= -3);
    }
    const bool geometry = propagation_geometry(result, input, projection,
                                                literal_input, true);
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

bool
floating_large_rhs_propagation() {
  typedef FP_Interval::boundary_type Boundary;
  typedef Select_Temp_Boundary_Type<Boundary>::type Temporary;
  const Variable A(0);
  const Variable B(1);
  const unsigned int exponent
    = static_cast<unsigned int>(std::numeric_limits<Temporary>::max_exponent)
      + 32U;
  Coefficient rhs = 1;
  rhs <<= exponent;
  const std::array<int, 2> signs = {{ -1, 1 }};
  bool ok = true;
  for (unsigned int equality = 0; equality != 2; ++equality) {
    for (const int sign : signs) {
      FP_Interval_Abstract_Store input(2);
      input.add_constraint(sign*A >= 0);
      input.add_constraint(B == 0);
      const FP_Interval_Abstract_Store snapshot(input);
      NNC_Polyhedron literal_input(2);
      literal_input.add_constraint(sign*A >= 0);
      literal_input.add_constraint(B == 0);
      if (!input.OK() || NNC_Polyhedron(input) != literal_input) {
        return false;
      }
      const Constraint c = equality != 0 ? A + B == sign*rhs
                                        : sign*A + B <= rhs;
      const Constraint saved(c);
      FP_Interval_Abstract_Store result(input);
      result.propagate_constraint(c);

      // The exact singleton or slab is nonempty even beyond native range.
      NNC_Polyhedron projection(literal_input);
      projection.add_constraint(equality != 0 ? A == sign*rhs : sign*A <= rhs);
      const bool geometry = propagation_geometry(result, input, projection,
                                                  literal_input, false);
      const bool preserved = input == snapshot && input.OK() && c == saved;
      nout << "floating large rhs: equality=" << equality << " sign=" << sign
           << " temporary-exponent=" << exponent
           << " geometry=" << geometry << " preserved=" << preserved
           << std::endl;
      if (!geometry) {
        print_constraints(result, "*** actual large RHS ***");
        print_constraints(projection, "*** exact large-RHS projection ***");
      }
      ok = geometry && preserved && ok;
    }
  }
  return ok;
}

template <typename Boundary>
Coefficient
literal_binary_maximum() {
  static_assert(std::numeric_limits<Boundary>::radix == 2,
                "These configured floating boundaries are binary.");
  Coefficient result = 1;
  result <<= std::numeric_limits<Boundary>::digits;
  --result;
  result <<= std::numeric_limits<Boundary>::max_exponent
    - std::numeric_limits<Boundary>::digits;
  return result;
}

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
  const Coefficient product = coefficient*maximum;
  const Coefficient temporary_maximum = literal_binary_maximum<Temporary>();
  const bool coefficient_finite = coefficient <= temporary_maximum;
  const bool product_overflows = product > temporary_maximum;
  if (!coefficient_finite || !product_overflows) {
    return false;
  }
  const std::array<int, 2> signs = {{ -1, 1 }};
  bool ok = true;
  for (const int sign : signs) {
    FP_Interval_Abstract_Store input(2);
    input.add_constraint(sign*A >= 0);
    input.add_constraint(B == sign*maximum);
    const FP_Interval_Abstract_Store snapshot(input);
    NNC_Polyhedron literal_input(2);
    literal_input.add_constraint(sign*A >= 0);
    literal_input.add_constraint(B == sign*maximum);
    if (!input.OK() || NNC_Polyhedron(input) != literal_input) {
      return false;
    }
    const Constraint c = A - coefficient*B == 0;
    const Constraint saved(c);
    FP_Interval_Abstract_Store result(input);
    result.propagate_constraint(c);

    // A=K*B leaves a literal exact point; conservative overflow is allowed.
    NNC_Polyhedron projection(2, EMPTY);
    projection.add_generator(point(sign*product*A + sign*maximum*B));
    const bool geometry = propagation_geometry(result, input, projection,
                                                literal_input, false);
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

} // namespace

BEGIN_MAIN
  DO_TEST(cache_contracts);
  DO_TEST(multiplication_contracts);
  DO_TEST(legacy_descriptors);
  DO_TEST(midpoint_contracts);
  DO_TEST(midpoint_preconditions);
  DO_TEST(complete_store_join);
  DO_TEST(floating_equality_propagation);
  DO_TEST(floating_contributor_propagation);
  DO_TEST(floating_overflow_propagation);
  DO_TEST(floating_coupled_equality_propagation);
  DO_TEST(floating_large_rhs_propagation);
  DO_TEST(floating_finite_product_propagation);
END_MAIN
