/* Floating cast enclosures and destination representability.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include "C_Expr_defs.hh"
#include <array>
#include <cmath>
#include <cfenv>
#include <limits>
#include <sstream>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-001658
  @verifies PPL-SPEC-001659
*/
using Boundary = FP_Interval::boundary_type;
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-001658
  @verifies PPL-SPEC-001659
*/
using Form = FP_Linear_Form;
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000998
*/
using Store = FP_Linear_Form_Abstract_Store;

/*!
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-001658
  @verifies PPL-SPEC-001659
*/
const std::array<Floating_Point_Format, 7> formats = {{
  IEEE754_HALF, IEEE754_SINGLE, IEEE754_DOUBLE, IEEE754_QUAD,
  INTEL_DOUBLE_EXTENDED, IBM_SINGLE, IBM_DOUBLE
}};

/*!
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-001658
*/
struct Model {
  int precision;
  int subnormal_exponent;
  int maximum_exponent;
  bool hexadecimal;
};

/*!
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-001658
*/
Model
model(Floating_Point_Format format) {
  // These values are independent of the implementation's descriptor fields.
  switch (format) {
  case IEEE754_HALF: return {11, -24, 16, false};
  case IEEE754_SINGLE: return {24, -149, 128, false};
  case IEEE754_DOUBLE: return {53, -1074, 1024, false};
  case IEEE754_QUAD: return {113, -16494, 16384, false};
  case INTEL_DOUBLE_EXTENDED: return {64, -16445, 16384, false};
  case IBM_SINGLE: return {24, -260, 252, true};
  case IBM_DOUBLE: return {56, -260, 252, true};
  }
  std::abort();
}

/*!
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-001658
*/
mpq_class
power(int exponent) {
  if (exponent >= 0) {
    return mpq_class(mpz_class(1) << exponent);
  }
  return mpq_class(1, mpz_class(1) << -exponent);
}

/*!
  @verifies PPL-SPEC-001658
*/
mpq_class
exact(Boundary value) {
  mpq_class result;
  Checked::assign_mpq_numeric_float(result, value);
  return result;
}

/*!
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-001658
*/
int
floor_binary_exponent(const mpq_class& positive) {
  int exponent = static_cast<int>(mpz_sizeinbase(positive.get_num_mpz_t(), 2))
    - static_cast<int>(mpz_sizeinbase(positive.get_den_mpz_t(), 2));
  if (positive < power(exponent)) {
    --exponent;
  }
  return exponent;
}

/*!
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-001658
*/
bool
within_finite_range(const mpq_class& value, Floating_Point_Format format) {
  const Model m = model(format);
  const mpq_class maximum = power(m.maximum_exponent)
    - power(m.maximum_exponent - m.precision);
  return abs(value) <= maximum;
}

// Exact rational division finds the directed destination neighbors. No native
// destination conversion or implementation rounding-error helper is used.
/*!
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-001658
*/
std::pair<mpq_class, mpq_class>
neighbors(const mpq_class& value, Floating_Point_Format format) {
  if (value == 0) {
    return {0, 0};
  }
  if (value < 0) {
    const auto positive = neighbors(mpq_class(-value), format);
    return {-positive.second, -positive.first};
  }
  const Model m = model(format);
  if (m.hexadecimal && value < power(-260)) {
    return {0, power(-260)};
  }
  const int exponent = floor_binary_exponent(value);
  const int hexadecimal_exponent = (exponent >= 0
    ? exponent / 4 : (exponent - 3) / 4) + 1;
  const int step_exponent = m.hexadecimal
    ? 4 * hexadecimal_exponent - m.precision
    : std::max(exponent - m.precision + 1, m.subnormal_exponent);
  const mpq_class step = power(step_exponent);
  const mpq_class units = value / step;
  mpz_class lower, upper;
  mpz_fdiv_q(lower.get_mpz_t(), units.get_num_mpz_t(), units.get_den_mpz_t());
  mpz_cdiv_q(upper.get_mpz_t(), units.get_num_mpz_t(), units.get_den_mpz_t());
  return {mpq_class(lower) * step, mpq_class(upper) * step};
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000998
*/
Concrete_Expression_Type
floating_type(Floating_Point_Format format) {
  return Concrete_Expression_Type::floating_point(format);
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000998
*/
Concrete_Expression_Type
integer_type() {
  return Concrete_Expression_Type::bounded_integer(
    BITS_128, SIGNED_2_COMPLEMENT, OVERFLOW_IMPOSSIBLE);
}

/*!
  @verifies PPL-SPEC-000998
*/
template <typename I>
class Cast_Oracle final : public FP_Oracle<C_Expr, I> {
public:
  /*!
    @verifies PPL-SPEC-000998
  */
  explicit Cast_Oracle(const I& value)
    : integer_value(value), floating_value(value) {
  }

  /*! \brief
    Supply a stored coordinate interval or its controlled fallback.

    An absent coordinate uses [-1, 1]. For absent coordinate zero,
    floating_value is added to that fallback.

    \return
    True; a stored or fallback interval is always supplied.

    \param dim
    Coordinate being queried.

    \param[out] result
    Destination for the supplied interval.

    @verifies PPL-SPEC-000998
  */
  bool get_interval(dimension_type dim, I& result) const override {
    const auto stored = coordinates.find(dim);
    if (stored != coordinates.end()) {
      result = stored->second;
    }
    else {
      result = I(-1);
      result.join_assign(1);
      if (dim == 0) {
        result += floating_value;
      }
    }
    return true;
  }

  /*! \brief
    Supply the configured floating interval and record the query.

    The expression argument is deliberately ignored. The output is assigned
    even when the availability flag is false.

    \return
    The floating_available flag.

    \param[out] result
    Destination for floating_value.

    @verifies PPL-SPEC-000998
  */
  bool get_fp_constant_value(const Floating_Point_Constant<C_Expr>&,
                             I& result) const override {
    ++floating_queries;
    result = floating_value;
    return floating_available;
  }

  /*! \brief
    Supply the configured integer interval and record the query.

    The expression argument is deliberately ignored. The output is assigned
    even when the availability flag is false.

    \return
    The integer_available flag.

    \param[out] result
    Destination for integer_value.

    @verifies PPL-SPEC-000998
  */
  bool get_integer_expr_value(const Concrete_Expression<C_Expr>&,
                              I& result) const override {
    ++integer_queries;
    result = integer_value;
    return integer_available;
  }

  /*! \brief
    Supply the dimension set carried by a reference fixture.

    \return
    True; this fixture always supplies the set.

    \param ref
    Reference containing the expected dimension set.

    \param[out] result
    Destination for ref.dimensions.

    @verifies PPL-SPEC-000998
  */
  bool get_associated_dimensions(const Approximable_Reference<C_Expr>& ref,
                                 std::set<dimension_type>& result)
    const override {
    result = ref.dimensions;
    return true;
  }

  I integer_value;
  I floating_value;
  std::map<dimension_type, I> coordinates;
  bool floating_available = true;
  bool integer_available = true;
  mutable unsigned floating_queries = 0;
  mutable unsigned integer_queries = 0;
};

/*! @verifies PPL-SPEC-001658 */
bool
native_cast_membership_matches_rational_lattices() {
  std::vector<Boundary> values = {0, 1, -1, Boundary(0.5), Boundary(-0.5),
    3, 42, std::numeric_limits<Boundary>::max(),
    std::numeric_limits<Boundary>::min(),
    std::numeric_limits<Boundary>::denorm_min()};
  const Boundary infinity = std::numeric_limits<Boundary>::infinity();
  const int lowest = std::numeric_limits<Boundary>::min_exponent
    - std::numeric_limits<Boundary>::digits;
  const int highest = std::numeric_limits<Boundary>::max_exponent;
  for (int exponent : {-16494, -16445, -1074, -1022, -261, -260, -259,
                        -150, -149, -126, -25, -24, -23, -14, -1,
                        0, 1, 16, 24, 52, 63, 100, 127, 251, 252,
                        1023, 16383}) {
    if (exponent < lowest || exponent >= highest) {
      continue;
    }
    const Boundary value = std::ldexp(Boundary(1), exponent);
    for (Boundary sample : {value, -value, std::nextafter(value, infinity),
                             std::nextafter(value, Boundary(0))}) {
      if (std::isfinite(sample)) {
        values.push_back(sample);
      }
    }
  }
  for (unsigned i = 0; i != 1000; ++i) {
    const int exponent = static_cast<int>(i % 121) - 75;
    if (exponent < lowest || exponent + 10 >= highest) {
      continue;
    }
    const Boundary fraction = Boundary((i * 73) % 1023 + 1);
    values.push_back(std::ldexp(i % 2 == 0 ? fraction : -fraction, exponent));
  }
  const auto direction = fpu_get_rounding_direction();
  for (Floating_Point_Format format : formats) {
    for (Boundary value : values) {
      const mpq_class rational = exact(value);
      const auto rounded = neighbors(rational, format);
      const bool expected = within_finite_range(rational, format)
        && rounded.first == rational && rounded.second == rational;
      if (Implementation::cast_value_is_exact(value, format) != expected) {
        nout << "membership mismatch: " << rational << " format " << format
             << '\n';
        return false;
      }
    }
    for (Boundary special : {infinity, -infinity,
                              std::numeric_limits<Boundary>::quiet_NaN()}) {
      if (Implementation::cast_value_is_exact(special, format)) {
        return false;
      }
    }
    if (!Implementation::cast_value_is_exact(Boundary(-0.0), format)) {
      return false;
    }
  }
  return fpu_get_rounding_direction() == direction;
}

/*! @verifies PPL-SPEC-001659 */
bool
constant_cast_certificates_handle_endpoints_and_dimensions() {
  for (Floating_Point_Format format : formats) {
    FP_Interval band(1);
    band.join_assign(42);
    FP_Interval lower(1), upper(-1);
    lower.upper_extend();
    upper.lower_extend();
    for (const FP_Interval& value : {FP_Interval(0), FP_Interval(1), band,
                                    lower, upper, FP_Interval(UNIVERSE)}) {
      const Form scalar(value);
      Form padded(scalar);
      padded += Form(Variable(15));
      padded -= Form(Variable(15));
      if (padded.space_dimension() != 16
          || !Implementation::cast_interval_is_rounding_closed(scalar, format)
          || !Implementation::cast_interval_is_rounding_closed(padded, format)) {
        return false;
      }
    }
    for (unsigned exclusions : {1U, 2U, 3U}) {
      FP_Interval open(band);
      if ((exclusions & 1) != 0) open.remove_inf();
      if ((exclusions & 2) != 0) open.remove_sup();
      if (Implementation::cast_interval_is_rounding_closed(Form(open), format)) {
        return false;
      }
    }
    if (Implementation::cast_interval_is_rounding_closed(
          Form(FP_Interval(EMPTY)), format)) {
      return false;
    }
    for (dimension_type dim : {0U, 7U, 15U}) {
      Form symbolic(band);
      symbolic += Form(Variable(dim));
      if (Implementation::cast_interval_is_rounding_closed(symbolic, format)) {
        return false;
      }
    }
  }
  if (std::numeric_limits<Boundary>::digits > 11) {
    const Boundary midpoint = Boundary(1) + std::ldexp(Boundary(1), -11);
    FP_Interval bad_lower(midpoint), bad_upper(1);
    bad_lower.join_assign(2);
    bad_upper.join_assign(midpoint);
    if (Implementation::cast_interval_is_rounding_closed(Form(bad_lower), IEEE754_HALF)
        || Implementation::cast_interval_is_rounding_closed(Form(bad_upper), IEEE754_HALF)
        || Implementation::cast_interval_is_rounding_closed(Form(FP_Interval(midpoint)), IEEE754_HALF)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000998 */
bool
integer_casts_enclose_independent_destination_neighbors() {
  const mpz_class seam = mpz_class(1) << 24;
  const mpz_class large = (mpz_class(1) << 100) + 1;
  const std::array<mpz_class, 9> magnitudes = {{0, 1, 3, 42, seam - 1,
                                              seam + 1, seam + 2, seam + 7,
                                              large}};
  for (const mpz_class& magnitude : magnitudes) {
    for (int sign : {-1, 1}) {
      const mpz_class value = sign * magnitude;
      const FP_Interval enclosure(value);
      const Cast_Oracle<FP_Interval> oracle(enclosure);
      const Integer_Constant<C_Expr> integer(integer_type(), Integer_Interval(value));
      for (Floating_Point_Format format : formats) {
        if (!within_finite_range(mpq_class(value), format)) continue;
        const Cast_Operator<C_Expr> cast(floating_type(format), &integer);
        Form result;
        try {
          if (!linearize(cast, oracle, Store(), result)) return false;
        }
        catch (const std::invalid_argument&) {
          if (format != IBM_DOUBLE) return false;
          continue;
        }
        const auto rounded = neighbors(mpq_class(value), format);
        if (result.space_dimension() != 0
            || !result.inhomogeneous_term().contains(FP_Interval(rounded.first))
            || !result.inhomogeneous_term().contains(FP_Interval(rounded.second))) {
          nout << "integer cast excludes neighbors of " << value
               << " format " << format << '\n';
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000998 */
bool
incomparable_integer_cast_encloses_hfp_neighbors() {
#if PPL_SUPPORTED_FLOAT && PPL_CXX_FLOAT_BINARY_FORMAT == PPL_FLOAT_IEEE754_SINGLE
  using I = Interval<float, Floating_Real_Open_Interval_Info>;
  using F = Linear_Form<I>;
  I enclosure(16777222);
  enclosure.join_assign(16777224);
  const Cast_Oracle<I> oracle(enclosure);
  const Integer_Constant<C_Expr> integer(integer_type(), Integer_Interval(mpz_class(16777223)));
  const Cast_Operator<C_Expr> cast(floating_type(IBM_SINGLE), &integer);
  F result;
  if (!linearize(cast, oracle, std::map<dimension_type, F>(), result)
      || result.space_dimension() != 0
      || !result.inhomogeneous_term().contains(I(16777216))
      || !result.inhomogeneous_term().contains(I(16777232))) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000998 */
bool
integer_cast_closes_excluded_native_endpoints() {
  const Boundary lo = std::ldexp(Boundary(1), 100);
  const Boundary hi = lo + std::ldexp(Boundary(1), 80);
  if (!std::isfinite(lo) || !std::isfinite(hi)) return true;
  for (int sign : {-1, 1}) {
    FP_Interval band(sign > 0 ? lo : -hi);
    band.join_assign(sign > 0 ? hi : -lo);
    const Integer_Constant<C_Expr> integer(integer_type(),
      Integer_Interval(mpz_class(sign * ((mpz_class(1) << 100) + 1))));
    for (unsigned exclusions : {1U, 2U, 3U}) {
      FP_Interval open(band);
      if ((exclusions & 1) != 0) open.remove_inf();
      if ((exclusions & 2) != 0) open.remove_sup();
      const Cast_Oracle<FP_Interval> oracle(open);
      for (Floating_Point_Format format : {
             Float<Boundary>::Binary::floating_point_format, IEEE754_QUAD}) {
        const Cast_Operator<C_Expr> cast(floating_type(format), &integer);
        Form result;
        if (!linearize(cast, oracle, Store(), result)
            || result != Form(band) || result.space_dimension() != 0) {
          return false;
        }
      }
    }
  }
#if PPL_SUPPORTED_FLOAT && PPL_CXX_FLOAT_BINARY_FORMAT == PPL_FLOAT_IEEE754_SINGLE
  using I = Interval<float, Floating_Real_Open_Interval_Info>;
  using F = Linear_Form<I>;
  I open(std::ldexp(1.0F, 100));
  open.join_assign(std::ldexp(1.0F, 100) + std::ldexp(1.0F, 77));
  open.remove_inf();
  open.remove_sup();
  const Cast_Oracle<I> oracle(open);
  const Integer_Constant<C_Expr> integer(integer_type(),
    Integer_Interval(mpz_class((mpz_class(1) << 100) + 1)));
  const Cast_Operator<C_Expr> cast(floating_type(IEEE754_DOUBLE), &integer);
  F result;
  if (!linearize(cast, oracle, std::map<dimension_type, F>(), result)
      || !result.inhomogeneous_term().contains(I(std::ldexp(1.0F, 100)))) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000998 @verifies PPL-SPEC-001659 */
bool
floating_constant_and_padded_casts_retain_closed_enclosures() {
  FP_Interval band(1);
  band.join_assign(42);
  Floating_Point_Constant<C_Expr> literal("3", 2);
  literal.expr_type = floating_type(IEEE754_QUAD);
  const Approximable_Reference<C_Expr> reference(floating_type(IEEE754_QUAD),
                                                Integer_Interval(0), 0);
  Form padded(band);
  padded += Form(Variable(15));
  padded -= Form(Variable(15));
  const Store history = {{0, padded}};
  const Cast_Oracle<FP_Interval> oracle(band);
  for (Floating_Point_Format format : formats) {
    for (bool use_history : {false, true}) {
      const Concrete_Expression<C_Expr>* argument = use_history
        ? static_cast<const Concrete_Expression<C_Expr>*>(&reference) : &literal;
      const Cast_Operator<C_Expr> cast(floating_type(format), argument);
      Form result;
      if (!linearize(cast, oracle, history, result)
          || result != Form(band)
          || result.space_dimension() != (use_history ? 16U : 0U)) {
        return false;
      }
    }
  }
  return history.at(0) == padded;
}

/*! @verifies PPL-SPEC-000998 */
bool
open_and_inexact_cast_enclosures_include_rounding() {
  Floating_Point_Constant<C_Expr> literal("0x1.001p0", 11);
  literal.expr_type = floating_type(IEEE754_QUAD);
  const Cast_Operator<C_Expr> cast(floating_type(IEEE754_HALF), &literal);
  for (unsigned exclusions : {1U, 2U, 3U}) {
    FP_Interval band(1);
    band.join_assign(2);
    if ((exclusions & 1) != 0) band.remove_inf();
    if ((exclusions & 2) != 0) band.remove_sup();
    const Cast_Oracle<FP_Interval> oracle(band);
    Form result;
    if (!linearize(cast, oracle, Store(), result)
        || !result.inhomogeneous_term().contains(FP_Interval(1))
        || !result.inhomogeneous_term().contains(FP_Interval(mpq_class(mpq_class(1) + power(-10))))) {
      return false;
    }
  }
  if (std::numeric_limits<Boundary>::digits > 11) {
    FP_Interval band(1);
    band.join_assign(Boundary(1) + std::ldexp(Boundary(1), -11));
    const Cast_Oracle<FP_Interval> oracle(band);
    Form result;
    if (!linearize(cast, oracle, Store(), result)
        || !result.inhomogeneous_term().contains(FP_Interval(1))
        || !result.inhomogeneous_term().contains(FP_Interval(mpq_class(mpq_class(1) + power(-10))))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000998 */
bool
symbolic_casts_still_model_rounding() {
  const Approximable_Reference<C_Expr> reference(floating_type(IEEE754_QUAD),
                                                Integer_Interval(0), 0);
  Form seed(FP_Interval(42));
  seed += Form(Variable(1));
  const Store history = {{0, seed}};
  const Cast_Oracle<FP_Interval> oracle(FP_Interval(42));
  const Cast_Operator<C_Expr> cast(floating_type(IEEE754_HALF), &reference);
  Form result;
  if (!linearize(cast, oracle, history, result) || result == seed
      || result.space_dimension() != 2) {
    return false;
  }
  FP_Interval enclosure;
  return result.intervalize(oracle, enclosure)
    && enclosure.contains(FP_Interval(41)) && enclosure.contains(FP_Interval(43))
    && history.at(0) == seed;
}

/*! @verifies PPL-SPEC-000998 */
bool
unbounded_cast_enclosures_preserve_safe_admission() {
  FP_Interval lower(1), upper(-1);
  lower.upper_extend();
  upper.lower_extend();
  for (const FP_Interval& band : {lower, upper, FP_Interval(UNIVERSE)}) {
    const bool negative = band.upper_is_boundary_infinity() ? false
      : band.upper() < 0;
    const Integer_Constant<C_Expr> integer(integer_type(),
      Integer_Interval(mpz_class(negative ? -3 : 3)));
    Floating_Point_Constant<C_Expr> literal(negative ? "-3" : "3", negative ? 3 : 2);
    literal.expr_type = floating_type(IEEE754_QUAD);
    const Cast_Oracle<FP_Interval> oracle(band);
    for (Floating_Point_Format format : formats) {
      for (const Concrete_Expression<C_Expr>* argument : {
             static_cast<const Concrete_Expression<C_Expr>*>(&integer),
             static_cast<const Concrete_Expression<C_Expr>*>(&literal)}) {
        const Cast_Operator<C_Expr> cast(floating_type(format), argument);
        Form result;
        if (!linearize(cast, oracle, Store(), result) || result != Form(band)) {
          return false;
        }
      }
    }
  }
  if (std::numeric_limits<Boundary>::digits > 11) {
    FP_Interval bad(Boundary(1) + std::ldexp(Boundary(1), -11));
    bad.upper_extend();
    const Cast_Oracle<FP_Interval> oracle(bad);
    const Integer_Constant<C_Expr> integer(integer_type(), Integer_Interval(mpz_class(2)));
    const Cast_Operator<C_Expr> cast(floating_type(IEEE754_HALF), &integer);
    Form result;
    if (linearize(cast, oracle, Store(), result)) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000991 @verifies PPL-SPEC-000998 */
bool
cast_refusal_and_output_aliasing() {
  Floating_Point_Constant<C_Expr> literal("42", 3);
  literal.expr_type = floating_type(IEEE754_QUAD);
  const Cast_Operator<C_Expr> literal_cast(floating_type(IEEE754_HALF), &literal);
  Cast_Oracle<FP_Interval> oracle(FP_Interval(42));
  Form result;
  oracle.floating_available = false;
  if (linearize(literal_cast, oracle, Store(), result)) return false;
  oracle.floating_available = true;
  if (!linearize(literal_cast, oracle, Store(), result) || result != Form(FP_Interval(42))) {
    return false;
  }
  // A coarse but sound oracle can make the error enclosure overflow even
  // when the concrete cast of 42 is finite. Refusal must remain reusable.
  FP_Interval wide(-std::numeric_limits<Boundary>::max());
  wide.join_assign(std::numeric_limits<Boundary>::max());
  wide.remove_inf();
  wide.remove_sup();
  oracle.floating_value = wide;
  if (linearize(literal_cast, oracle, Store(), result)) return false;
  oracle.floating_value = FP_Interval(42);
  if (!linearize(literal_cast, oracle, Store(), result)
      || result != Form(FP_Interval(42))) return false;
  const Integer_Constant<C_Expr> integer(integer_type(), Integer_Interval(mpz_class(42)));
  const Cast_Operator<C_Expr> integer_cast(floating_type(IEEE754_HALF), &integer);
  oracle.integer_available = false;
  if (linearize(integer_cast, oracle, Store(), result)) return false;
  oracle.integer_available = true;
  if (!linearize(integer_cast, oracle, Store(), result) || result != Form(FP_Interval(42))) {
    return false;
  }
  const Approximable_Reference<C_Expr> reference(floating_type(IEEE754_QUAD),
                                                Integer_Interval(0), 0);
  Form padded(FP_Interval(42));
  padded += Form(Variable(15));
  padded -= Form(Variable(15));
  Store history = {{0, padded}, {7, Form(FP_Interval(17))}};
  const Store entry(history);
  oracle.coordinates[7] = FP_Interval(17);
  const Cast_Operator<C_Expr> alias_cast(floating_type(IEEE754_HALF), &reference);
  if (!linearize(alias_cast, oracle, history, history.at(0))
      || history != entry || history.at(0).space_dimension() != 16) {
    return false;
  }
  try {
    history.at(0) += Form(Variable(1));
    const Cast_Operator<C_Expr> unsupported(floating_type(IBM_DOUBLE), &reference);
    if (linearize(unsupported, oracle, history, result)) return false;
    return false;
  }
  catch (const std::invalid_argument&) {
    return history.at(7) == entry.at(7);
  }
}


// The integer oracle owns the whole integer subtree, including its overflow
// and language semantics. No native bounded-coefficient arithmetic is used.
/*!
  @verifies PPL-SPEC-000993
*/
class Integer_Tree_Oracle final : public FP_Oracle<C_Expr, FP_Interval> {
public:
  const Concrete_Expression<C_Expr>* expected = nullptr;
  int answer = 0;
  bool available = true;
  mutable unsigned integer_queries = 0;
  mutable unsigned other_queries = 0;

  /*! \brief
    Supply the selected integer-tree answer and count the query.

    \return
    True if the answer is available and the expression has the expected
    identity.

    \param expression
    Expression whose identity must match expected.

    \param[out] result
    Destination for answer on success; unchanged on refusal.

    @verifies PPL-SPEC-000993
  */
  bool get_integer_expr_value(const Concrete_Expression<C_Expr>& expression,
                              FP_Interval& result) const override {
    ++integer_queries;
    if (!available || &expression != expected) return false;
    result = FP_Interval(answer);
    return true;
  }
  /*! \brief
    Record an unsupported query without changing its output.

    The unnamed inputs are deliberately ignored. Increment other_queries so
    the test can detect this query path.

    \return
    False; the requested information is unavailable.

    @verifies PPL-SPEC-000993
  */
  bool get_fp_constant_value(const Floating_Point_Constant<C_Expr>&,
                             FP_Interval&) const override {
    ++other_queries;
    return false;
  }
  /*! \brief
    Record an unsupported query without changing its output.

    The unnamed inputs are deliberately ignored. Increment other_queries so
    the test can detect this query path.

    \return
    False; the requested information is unavailable.

    @verifies PPL-SPEC-000993
  */
  bool get_interval(dimension_type, FP_Interval&) const override {
    ++other_queries;
    return false;
  }
  /*! \brief
    Record an unsupported query without changing its output.

    The unnamed inputs are deliberately ignored. Increment other_queries so
    the test can detect this query path.

    \return
    False; the requested information is unavailable.

    @verifies PPL-SPEC-000993
  */
  bool get_associated_dimensions(const Approximable_Reference<C_Expr>&,
                                 std::set<dimension_type>&) const override {
    ++other_queries;
    return false;
  }
};

/*! @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000998 */
bool
integer_operator_trees_are_delegated_as_whole_cast_operands() {
  using Op = Binary_Operator<C_Expr>;
  const std::array<Concrete_Expression_BOP, 6> operations = {{
    Op::REM, Op::BAND, Op::BOR, Op::BXOR, Op::LSHIFT, Op::RSHIFT
  }};
  const std::array<int, 6> answers = {{1, 0, 43, 43, 320, 5}};
  const Integer_Constant<C_Expr> left(integer_type(), Integer_Interval(40));
  const Integer_Constant<C_Expr> right(integer_type(), Integer_Interval(3));
  for (unsigned i = 0; i != operations.size(); ++i) {
    const Op expression(integer_type(), operations[i], &left, &right);
    for (const auto format : formats) {
      const Cast_Operator<C_Expr> cast(floating_type(format), &expression);
      Integer_Tree_Oracle oracle;
      oracle.expected = &expression;
      oracle.answer = answers[i];
      Form result;
      oracle.available = false;
      if (linearize(cast, oracle, Store(), result)
          || oracle.integer_queries != 1 || oracle.other_queries != 0) {
        return false;
      }
      oracle.available = true;
      if (!linearize(cast, oracle, Store(), result)
          || result != Form(FP_Interval(answers[i]))
          || oracle.integer_queries != 2 || oracle.other_queries != 0) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000993 */
bool
unsupported_floating_binary_operators_refuse_without_queries() {
  using Op = Binary_Operator<C_Expr>;
  const Floating_Point_Constant<C_Expr> left("40", sizeof("40")), right("3", sizeof("3"));
  const auto type = floating_type(ANALYZED_FP_FORMAT);
  for (const Concrete_Expression_BOP operation :
       {Op::REM, Op::BAND, Op::BOR, Op::BXOR, Op::LSHIFT, Op::RSHIFT}) {
    const Op expression(type, operation, &left, &right);
    Integer_Tree_Oracle oracle;
    Form result;
    if (linearize(expression, oracle, Store(), result)
        || oracle.integer_queries != 0 || oracle.other_queries != 0) {
      return false;
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-001658 */
bool
native_cast_membership_is_independent_of_rounding_direction() {
  std::vector<Boundary> values = {0, Boundary(-0.0), 1, -1, Boundary(0.5),
    Boundary(-0.5), 42, -42, std::numeric_limits<Boundary>::min(),
    -std::numeric_limits<Boundary>::min(),
    std::numeric_limits<Boundary>::denorm_min(),
    -std::numeric_limits<Boundary>::denorm_min(),
    std::numeric_limits<Boundary>::max(),
    -std::numeric_limits<Boundary>::max()};
  const Boundary infinity = std::numeric_limits<Boundary>::infinity();
  for (const int precision : {11, 24, 53, 64, 112}) {
    if (precision < std::numeric_limits<Boundary>::digits) {
      const Boundary midpoint = Boundary(1) + std::ldexp(Boundary(1), -precision);
      values.push_back(midpoint);
      values.push_back(-midpoint);
      values.push_back(std::nextafter(midpoint, infinity));
      values.push_back(std::nextafter(midpoint, Boundary(0)));
    }
  }
  struct Sample {
    Boundary value;
    Floating_Point_Format format;
    bool member;
  };
  std::vector<Sample> samples;
  // Compute every expected answer before changing the PPL arithmetic mode.
  // The oracle uses exact rationals, not either integer-rounding primitive.
  for (const auto format : formats) {
    for (const auto value : values) {
      const mpq_class rational = exact(value);
      const auto endpoints = neighbors(rational, format);
      samples.push_back({value, format,
        within_finite_range(rational, format)
          && endpoints.first == rational && endpoints.second == rational});
    }
    for (const auto value : {infinity, -infinity,
                             std::numeric_limits<Boundary>::quiet_NaN()}) {
      samples.push_back({value, format, false});
    }
  }
  std::fenv_t entry;
  if (std::fegetenv(&entry) != 0) return false;
  const int entry_direction = std::fegetround();
  bool restored = false;
  const bool passed = [&]() {
    struct Restore_Environment {
      const std::fenv_t& saved;
      bool& restored;
      ~Restore_Environment() { restored = std::fesetenv(&saved) == 0; }
    } restore{entry, restored};
    for (const int direction :
         {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
      if (std::fesetround(direction) != 0) return false;
      for (const auto& sample : samples) {
        if (Implementation::cast_value_is_exact(sample.value, sample.format)
              != sample.member
            || std::fegetround() != direction) {
          return false;
        }
      }
    }
    return true;
  }();
  return passed && restored && std::fegetround() == entry_direction;
}

/*! @verifies PPL-SPEC-001658
    @verifies PPL-SPEC-001659 */
bool
cast_certificates_distinguish_native_precision_boundary_neighbors() {
  const std::array<Floating_Point_Format, 4> binary_formats = {{
    IEEE754_HALF, IEEE754_SINGLE, IEEE754_DOUBLE, INTEL_DOUBLE_EXTENDED
  }};
  const std::array<int, 4> precisions = {{11, 24, 53, 64}};
  for (unsigned i = 0; i != precisions.size(); ++i) {
    const int precision = precisions[i];
    if (precision >= std::numeric_limits<Boundary>::digits) continue;
    const Boundary midpoint = Boundary(1) + std::ldexp(Boundary(1), -precision);
    const Boundary neighbor = Boundary(1) + std::ldexp(Boundary(1), 1 - precision);
    for (const int sign : {-1, 1}) {
      const Form inexact(FP_Interval(sign * midpoint));
      const Form exact_neighbor(FP_Interval(sign * neighbor));
      if (Implementation::cast_interval_is_rounding_closed(inexact, binary_formats[i])
          || !Implementation::cast_interval_is_rounding_closed(
               exact_neighbor, binary_formats[i])) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(native_cast_membership_is_independent_of_rounding_direction);
  DO_TEST(cast_certificates_distinguish_native_precision_boundary_neighbors);
  DO_TEST(integer_operator_trees_are_delegated_as_whole_cast_operands);
  DO_TEST(unsupported_floating_binary_operators_refuse_without_queries);
  DO_TEST(native_cast_membership_matches_rational_lattices);
  DO_TEST(constant_cast_certificates_handle_endpoints_and_dimensions);
  DO_TEST(integer_casts_enclose_independent_destination_neighbors);
  DO_TEST(incomparable_integer_cast_encloses_hfp_neighbors);
  DO_TEST(integer_cast_closes_excluded_native_endpoints);
  DO_TEST(floating_constant_and_padded_casts_retain_closed_enclosures);
  DO_TEST(open_and_inexact_cast_enclosures_include_rounding);
  DO_TEST(symbolic_casts_still_model_rounding);
  DO_TEST(unbounded_cast_enclosures_preserve_safe_admission);
  DO_TEST(cast_refusal_and_output_aliasing);
END_MAIN
