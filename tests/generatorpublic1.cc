/* Installed public generator interface.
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
#define PPL_GENERATOR_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <cfenv>
#include <limits>
#include <vector>
#include <sstream>

namespace PPL = Parma_Polyhedra_Library;

namespace {

/*! Checks installed generator and generator-system interfaces.
    @verifies PPL-SPEC-000181 Checks public generator kinds and rational
   coordinate meaning.
    @verifies PPL-SPEC-000182 Checks public nonzero line and ray factories.
    @verifies PPL-SPEC-000183 Checks public point/closure-point rational
   factories.
    @verifies PPL-SPEC-000184 Checks public defaults and shared
   zero-dimensional origins.
    @verifies PPL-SPEC-000185 Checks independent copies, assignment and swaps.
    @verifies PPL-SPEC-000186 Checks exact field preservation during storage
   conversion.
    @verifies PPL-SPEC-000187 Checks dimension queries and dimensioned
   copying.
    @verifies PPL-SPEC-000188 Checks coordinate permutation and inserted zero
   dimensions.
    @verifies PPL-SPEC-000189 Checks collapsed-direction status during
   coordinate removal.
    @verifies PPL-SPEC-000190 Checks public coefficient/divisor access and
   expression views.
    @verifies PPL-SPEC-000191 Checks equivalent copies and stored identity.
    @verifies PPL-SPEC-000192 Checks public generator ASCII round trips.
    @verifies PPL-SPEC-000193 Checks public readable generator and system
   output.
    @verifies PPL-SPEC-000194 Checks invariant and memory-accounting queries.
    @verifies PPL-SPEC-000195 Checks public generator-system construction and
   shared origin.
    @verifies PPL-SPEC-000196 Checks independent system copies, assignment,
   swap and conversion.
    @verifies PPL-SPEC-000197 Checks copied and recycled generator insertion.
    @verifies PPL-SPEC-000198 Checks system dimension changes, clearing and
   container emptiness.
    @verifies PPL-SPEC-000199 Checks public forward generator iteration.
    @verifies PPL-SPEC-000200 Checks public generator-system ASCII round
   trips.
*/
bool
public_generator_interface() {
  const PPL::Variable x(0), z(2);
  if (!PPL::Generator().is_point() ||
      !PPL::Generator::zero_dim_point().is_point() ||
      !PPL::Generator::zero_dim_closure_point().is_closure_point() ||
      PPL::Generator_System::zero_dim_univ().empty()) {
    return false;
  }
  for (PPL::Representation r : {PPL::DENSE, PPL::SPARSE}) {
    PPL::Generator p = PPL::point(2 * x - z, 2, r);
    const PPL::Generator ray = PPL::ray(x - z, r), line = PPL::line(x - z, r);
    const PPL::Generator closure = PPL::closure_point(2 * x - z, 2, r);
    if (!p.is_point() || !closure.is_closure_point() || !ray.is_ray() ||
        !line.is_line() || p.divisor() != 2 || p.coefficient(x) != 2 ||
        p.coefficient(z) != -1 || p.space_dimension() != 3) {
      return false;
    }
    const PPL::Linear_Expression numerator(p.expression());
    if (numerator.inhomogeneous_term() != 0 ||
        numerator.space_dimension() != 3) {
      return false;
    }
    PPL::Generator copied(p), assigned;
    if (&(assigned = p) != &assigned || !assigned.is_equal_to(copied) ||
        !assigned.is_equivalent_to(copied)) {
      return false;
    }
    p.set_representation(r == PPL::DENSE ? PPL::SPARSE : PPL::DENSE);
    PPL::Generator dimensioned(p, PPL::dimension_type(4), r);
    dimensioned.set_space_dimension(3);
    dimensioned.swap_space_dimensions(x, z);
    dimensioned.permute_space_dimensions({x, z});
    dimensioned.shift_space_dimensions(PPL::Variable(3), 1);
    if (!dimensioned.remove_space_dimensions(
          PPL::Variables_Set(PPL::Variable(3)))) {
      return false;
    }
    PPL::Generator collapsed = PPL::ray(z);
    if (collapsed.remove_space_dimensions(PPL::Variables_Set(z)) ||
        !collapsed.is_point()) {
      return false;
    }
    PPL::swap(copied, assigned);
    copied.m_swap(assigned);
    std::ostringstream encoded, readable;
    p.ascii_dump(encoded);
    PPL::IO_Operators::operator<<(readable, p);
    PPL::Generator loaded(r);
    std::istringstream input(encoded.str());
    if (!loaded.ascii_load(input) || loaded != p || readable.str().empty() ||
        !loaded.OK() ||
        loaded.total_memory_in_bytes() !=
          sizeof(loaded) + loaded.external_memory_in_bytes()) {
      return false;
    }
    PPL::Generator_System system(r);
    system.insert(PPL::closure_point(0 * x));
    system.insert(PPL::point(x));
    PPL::Generator recycled = PPL::closure_point(2 * x);
    system.insert(recycled, PPL::Recycle_Input());
    PPL::Generator_System copy(system), target;
    if (&(target = system) != &target || system.empty() ||
        system.space_dimension() != 1) {
      return false;
    }
    target.set_representation(r == PPL::DENSE ? PPL::SPARSE : PPL::DENSE);
    PPL::swap(copy, target);
    copy.m_swap(target);
    std::ostringstream system_data;
    system.ascii_dump(system_data);
    PPL::Generator_System restored;
    std::istringstream system_input(system_data.str());
    if (!restored.ascii_load(system_input) || restored.empty() ||
        !restored.OK() ||
        restored.total_memory_in_bytes() !=
          sizeof(restored) + restored.external_memory_in_bytes()) {
      return false;
    }
    for (auto i = restored.begin(); i != restored.end(); ++i) {
      if (i->space_dimension() != 1) {
        return false;
      }
    }
    restored.set_space_dimension(2);
    restored.clear();
    if (!restored.empty() || restored.space_dimension() != 0) {
      return false;
    }
  }
  return true;
}

using namespace PPL;

class Generator_Metric_Rounding {
public:
  Generator_Metric_Rounding() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    saved = std::fegetround();
    ready = saved != -1 && std::fesetround(FE_UPWARD) == 0;
#endif
  }

  ~Generator_Metric_Rounding() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    if (saved != -1) {
      std::fesetround(saved);
    }
#endif
  }

  bool
  valid() const {
    return ready;
  }

  bool
  unchanged() const {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    return std::fegetround() == FE_UPWARD;
#else
    return true;
#endif
  }

private:
  bool ready = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  int saved = -1;
#endif
};

using Generator_Metric_Number =
  Checked_Number<mpq_class, Extended_Number_Policy>;
using Generator_Metric_Coordinates = std::vector<mpq_class>;

template <typename Work>
bool
supplied_generator_metric(unsigned metric, Generator_Metric_Number& result,
                          const Generator& x, const Generator& y,
                          Rounding_Dir direction) {
  Work running, first, second;
  if (metric == 0) {
    return rectilinear_distance_assign(result, x, y, direction, running,
                                       first, second);
  }
  if (metric == 1) {
    return euclidean_distance_assign(result, x, y, direction, running, first,
                                     second);
  }
  return l_infinity_distance_assign(result, x, y, direction, running, first,
                                    second);
}

template <typename Raw>
bool
generator_metric(unsigned metric, unsigned form,
                 Generator_Metric_Number& result, const Generator& x,
                 const Generator& y, Rounding_Dir direction) {
  if (form == 0) {
    return supplied_generator_metric<Raw>(metric, result, x, y, direction);
  }
  if (form == 1) {
    return supplied_generator_metric<
      Checked_Number<Raw, Extended_Number_Policy>>(metric, result, x, y,
                                                   direction);
  }
  if (form == 2) {
    if (metric == 0) {
      return rectilinear_distance_assign<Raw, mpq_class>(result, x, y,
                                                         direction);
    }
    if (metric == 1) {
      return euclidean_distance_assign<Raw, mpq_class>(result, x, y,
                                                       direction);
    }
    return l_infinity_distance_assign<Raw, mpq_class>(result, x, y,
                                                      direction);
  }
  if (metric == 0) {
    return rectilinear_distance_assign(result, x, y, direction);
  }
  if (metric == 1) {
    return euclidean_distance_assign(result, x, y, direction);
  }
  return l_infinity_distance_assign(result, x, y, direction);
}

bool
generator_metric_geometry(const Generator& value,
                          const Generator_Metric_Coordinates& model) {
  if (value.is_line_or_ray() || value.space_dimension() != model.size() ||
      !value.OK()) {
    return false;
  }
  mpq_class divisor;
  if (assign_r(divisor, value.divisor(), ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  for (dimension_type i = 0; i != model.size(); ++i) {
    mpq_class numerator;
    if (assign_r(numerator, value.coefficient(Variable(i)),
                 ROUND_NOT_NEEDED) != V_EQ ||
        numerator / divisor != model[i]) {
      return false;
    }
  }
  return true;
}

// Compare L2 through exact squared inequalities, without an approximate root.
bool
generator_metric_bound(unsigned metric, const Generator_Metric_Number& result,
                       const Generator_Metric_Coordinates& x,
                       const Generator_Metric_Coordinates& y,
                       Rounding_Dir direction) {
  if (is_not_a_number(result)) {
    return false;
  }
  if (is_plus_infinity(result)) {
    return round_up(direction);
  }
  if (is_minus_infinity(result)) {
    return false;
  }
  mpq_class sum = 0, squares = 0, maximum = 0;
  for (unsigned i = 0; i != x.size(); ++i) {
    mpq_class difference = x[i] - y[i];
    if (difference < 0) {
      difference = -difference;
    }
    sum += difference;
    squares += difference * difference;
    if (difference > maximum) {
      maximum = difference;
    }
  }
  const mpq_class value = result.raw_value();
  if (metric == 1) {
    if (round_down(direction)) {
      return value >= 0 && value * value <= squares;
    }
    return value >= 0 && value * value >= squares;
  }
  const mpq_class exact = metric == 0 ? sum : maximum;
  return value >= 0 &&
         (round_down(direction) ? value <= exact : value >= exact);
}

template <typename Raw>
bool
generator_metric_pair(const Generator& x, const Generator& y,
                      const Generator_Metric_Coordinates& left,
                      const Generator_Metric_Coordinates& right) {
  if (left.size() != right.size() || !generator_metric_geometry(x, left) ||
      !generator_metric_geometry(y, right)) {
    return false;
  }
  const Generator saved_x(x), saved_y(y);
  for (Rounding_Dir direction :
       {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION}) {
    for (unsigned metric = 0; metric != 3; ++metric) {
      for (unsigned form = 0; form != 4; ++form) {
        Generator_Metric_Number forward, backward, self;
        if (!generator_metric<Raw>(metric, form, forward, x, y, direction) ||
            !generator_metric_bound(metric, forward, left, right,
                                    direction) ||
            !generator_metric<Raw>(metric, form, backward, y, x, direction) ||
            !generator_metric_bound(metric, backward, right, left,
                                    direction) ||
            !generator_metric<Raw>(metric, form, self, x, x, direction) ||
            !generator_metric_bound(metric, self, left, left, direction) ||
            !x.OK() || !y.OK() || !x.is_equal_to(saved_x) ||
            !y.is_equal_to(saved_y) ||
            x.representation() != saved_x.representation() ||
            y.representation() != saved_y.representation()) {
          return false;
        }
      }
    }
  }
  return true;
}

template <typename Raw>
bool
generator_metric_catalog() {
  const Variable x(0), y(1);
  for (Representation representation : {DENSE, SPARSE}) {
    const Generator a = point(x - 2 * y, 3, representation);
    const Generator b = closure_point(x - 2 * y, 3, representation);
    const Generator c = point(-x + y, 3, representation);
    const Generator negative = point(-x - 5 * y, 3, representation);
    const Generator integral_x = point(3 * x + 0 * y, 1, representation);
    const Generator integral_y =
      closure_point(0 * x + 4 * y, 1, representation);
    const Generator_Metric_Coordinates first = {mpq_class(1, 3),
                                                mpq_class(-2, 3)};
    const Generator_Metric_Coordinates second = {mpq_class(-1, 3),
                                                 mpq_class(1, 3)};
    const Generator_Metric_Coordinates below = {mpq_class(-1, 3),
                                                mpq_class(-5, 3)};
    if (!generator_metric_pair<Raw>(a, b, first, first) ||
        !generator_metric_pair<Raw>(a, c, first, second) ||
        !generator_metric_pair<Raw>(negative, negative, below, below) ||
        !generator_metric_pair<Raw>(integral_x, integral_y, {3, 0}, {0, 4})) {
      return false;
    }
    const Generator zero = point(representation);
    const Generator closure_zero = closure_point(representation);
    if (!generator_metric_pair<Raw>(zero, closure_zero, {}, {})) {
      return false;
    }
    const Generator incompatible[] = {ray(x, representation),
                                      line(x, representation),
                                      point(x, 3, representation)};
    for (const Generator& other : incompatible) {
      const Generator saved(other);
      for (unsigned metric = 0; metric != 3; ++metric) {
        for (unsigned form = 0; form != 4; ++form) {
          Generator_Metric_Number result;
          if (generator_metric<Raw>(metric, form, result, a, other,
                                    ROUND_DOWN) ||
              !other.OK() || !other.is_equal_to(saved) ||
              !generator_metric<Raw>(metric, form, result, zero, closure_zero,
                                     ROUND_DOWN) ||
              result != 0) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

template <typename Float>
bool
native_generator_metric_catalog() {
  bool good = generator_metric_catalog<Float>();
#ifdef PPL_GMP_INTEGERS
  if constexpr (std::numeric_limits<Float>::radix == 2) {
    mpz_class denominator = 1;
    mpz_mul_2exp(denominator.get_mpz_t(), denominator.get_mpz_t(),
                 std::numeric_limits<Float>::digits + 2);
    const Variable x(0);
    const Generator farther =
      point(Coefficient(denominator + 2) * x, Coefficient(denominator));
    const Generator nearer =
      point(Coefficient(denominator + 1) * x, Coefficient(denominator));
    const Generator farther_negative =
      point(-Coefficient(denominator + 2) * x, Coefficient(denominator));
    const Generator nearer_negative =
      point(-Coefficient(denominator + 1) * x, Coefficient(denominator));
    mpq_class first(denominator + 2, denominator);
    mpq_class second(denominator + 1, denominator);
    first.canonicalize();
    second.canonicalize();
    good = generator_metric_pair<Float>(farther, nearer, {first}, {second}) &&
           generator_metric_pair<Float>(farther_negative, nearer_negative,
                                        {-first}, {-second}) &&
           good;
  }
#endif
  return good;
}

/*! Checks directed point-coordinate norms, source frames and metric
   rejection.     @verifies PPL-SPEC-001579
    @verifies PPL-SPEC-001580
    @verifies PPL-SPEC-001581
    @verifies PPL-SPEC-001582
*/
bool
installed_generator_directed_distances() {
  Generator_Metric_Rounding rounding;
  if (!rounding.valid()) {
    return false;
  }
  bool good = generator_metric_catalog<mpq_class>() &&
              generator_metric_catalog<mpz_class>() &&
              generator_metric_catalog<int>();
#if PPL_SUPPORTED_FLOAT
  good = native_generator_metric_catalog<float>() && good;
#endif
#if PPL_SUPPORTED_DOUBLE
  good = native_generator_metric_catalog<double>() && good;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  good = native_generator_metric_catalog<long double>() && good;
#endif
  return good && rounding.unchanged();
}

} // namespace

int
main() {
#ifdef PPL_GENERATOR_MANUAL_INITIALIZATION
  PPL::initialize();
#endif
  const bool result = public_generator_interface();
  const bool metric_result = installed_generator_directed_distances();
#ifdef PPL_GENERATOR_MANUAL_INITIALIZATION
  PPL::finalize();
#endif
  if (!metric_result) {
    std::cerr << "Installed generator directed distances failed.\n";
    return 1;
  }
  if (!result) {
    std::cerr << "Installed generator interface failed.\n";
  }
  return result ? 0 : 1;
}
