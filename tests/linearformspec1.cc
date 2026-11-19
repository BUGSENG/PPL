/* Interval-linear-form interface contracts with independent rational oracles.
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

#include "ppl_test.hh"
#include "throw_on_allocation.hh"
#include <array>
#include <algorithm>
#include <optional>
#include <sstream>
#include <type_traits>

namespace {

/*!
  @verifies PPL-SPEC-000940
  @verifies PPL-SPEC-000941
*/
using Cell = std::array<mpq_class, 2>;
/*!
  @verifies PPL-SPEC-000940
  @verifies PPL-SPEC-000941
*/
using Row = std::array<Cell, 4>;
/*!
  @verifies PPL-SPEC-000940
*/
using Interval_Type = Rational_Interval;
/*!
  @verifies PPL-SPEC-000940
*/
using Form = Linear_Form<Interval_Type>;

/*!
  \brief Scoped capture for linear-form output checks.
  @verifies PPL-SPEC-000936
  @verifies PPL-SPEC-000937
*/
class Cerr_Buffer {
  std::streambuf* previous;

public:
  /*!
    \brief Scoped capture for linear-form output checks.
    \param buffer Stream buffer installed during the scoped output check.
    @verifies PPL-SPEC-000936
    @verifies PPL-SPEC-000937
  */
  explicit Cerr_Buffer(std::streambuf* buffer)
    : previous(std::cerr.rdbuf(buffer)) {
  }

  /*!
    \brief Scoped capture for linear-form output checks.
    @verifies PPL-SPEC-000936
    @verifies PPL-SPEC-000937
  */
  ~Cerr_Buffer() {
    std::cerr.rdbuf(previous);
  }
};

/*!
  @verifies PPL-SPEC-000940
  @verifies PPL-SPEC-000941
*/
Cell
cell(long lower, long upper, long denominator = 1) {
  Cell result = {
    {mpq_class(lower, denominator), mpq_class(upper, denominator)}};
  result[0].canonicalize();
  result[1].canonicalize();
  return result;
}

/*!
  @verifies PPL-SPEC-000940
*/
Interval_Type
interval(const Cell& values) {
  Interval_Type out(values[0]);
  out.join_assign(values[1]);
  return out;
}

/*!
  @verifies PPL-SPEC-000921
  @verifies PPL-SPEC-000923
  @verifies PPL-SPEC-000924
  @verifies PPL-SPEC-000927
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000930
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
Cell
add(const Cell& a, const Cell& b) {
  return {{a[0] + b[0], a[1] + b[1]}};
}

/*!
  @verifies PPL-SPEC-000921
  @verifies PPL-SPEC-000923
  @verifies PPL-SPEC-000924
  @verifies PPL-SPEC-000927
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000930
  @verifies PPL-SPEC-000931
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
Cell
subtract(const Cell& a, const Cell& b) {
  return {{a[0] - b[1], a[1] - b[0]}};
}

/*!
  @verifies PPL-SPEC-000921
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
Cell
multiply(const Cell& a, const Cell& b) {
  const std::array<mpq_class, 4> products = {
    {a[0] * b[0], a[0] * b[1], a[1] * b[0], a[1] * b[1]}};
  return {{*std::min_element(products.begin(), products.end()),
           *std::max_element(products.begin(), products.end())}};
}

/*!
  @verifies PPL-SPEC-000921
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
*/
Cell
divide(const Cell& a, const Cell& b) {
  const std::array<mpq_class, 4> quotients = {
    {a[0] / b[0], a[0] / b[1], a[1] / b[0], a[1] / b[1]}};
  return {{*std::min_element(quotients.begin(), quotients.end()),
           *std::max_element(quotients.begin(), quotients.end())}};
}

/*!
  @verifies PPL-SPEC-000940
*/
bool
matches(const Interval_Type& actual, const Cell& expected) {
  return actual.OK() && !actual.is_empty() && actual.is_bounded() &&
         !actual.lower_is_open() && !actual.upper_is_open() &&
         actual.lower() == expected[0] && actual.upper() == expected[1];
}

/*!
  @verifies PPL-SPEC-000940
*/
Form
make_form(const Row& row, unsigned dimension) {
  Form result(interval(row[0]));
  for (unsigned i = 0; i < dimension; ++i) {
    Form term{Variable(i)};
    term *= interval(row[i + 1]);
    result += term;
  }
  return result;
}

/* @verifies PPL-SPEC-000921
   @verifies PPL-SPEC-000922
   @verifies PPL-SPEC-000923
   @verifies PPL-SPEC-000924
   @verifies PPL-SPEC-000925
   @verifies PPL-SPEC-000926
   @verifies PPL-SPEC-000927
   @verifies PPL-SPEC-000928
   @verifies PPL-SPEC-000929
   @verifies PPL-SPEC-000930
   @verifies PPL-SPEC-000931
   @verifies PPL-SPEC-000932
   @verifies PPL-SPEC-000933
   @verifies PPL-SPEC-000934
   @verifies PPL-SPEC-000935
   @verifies PPL-SPEC-000939 */
bool
matches(const Form& actual, const Row& expected, unsigned dimension) {
  if (!actual.OK() || actual.space_dimension() != dimension ||
      !matches(actual.inhomogeneous_term(), expected[0])) {
    return false;
  }
  for (unsigned i = 0; i < 3; ++i) {
    if (!matches(actual.coefficient(Variable(i)),
                 i < dimension ? expected[i + 1] : cell(0, 0))) {
      return false;
    }
  }
  return matches(actual.coefficient(Variable(35)), cell(0, 0));
}

/* @verifies PPL-SPEC-000921
   @verifies PPL-SPEC-000923
   @verifies PPL-SPEC-000924
   @verifies PPL-SPEC-000927
   @verifies PPL-SPEC-000928
   @verifies PPL-SPEC-000929
   @verifies PPL-SPEC-000930
   @verifies PPL-SPEC-000931
   @verifies PPL-SPEC-000932
   @verifies PPL-SPEC-000933
   @verifies PPL-SPEC-000934
   @verifies PPL-SPEC-000935
   @verifies PPL-SPEC-000939 */
Row
pad(Row row, unsigned dimension) {
  for (unsigned i = dimension + 1; i < 4; ++i) {
    row[i] = cell(0, 0);
  }
  return row;
}

/* @verifies PPL-SPEC-000921
   @verifies PPL-SPEC-000922
   @verifies PPL-SPEC-000923
   @verifies PPL-SPEC-000924
   @verifies PPL-SPEC-000925
   @verifies PPL-SPEC-000926
   @verifies PPL-SPEC-000927
   @verifies PPL-SPEC-000928
   @verifies PPL-SPEC-000929
   @verifies PPL-SPEC-000930
   @verifies PPL-SPEC-000931
   @verifies PPL-SPEC-000932
   @verifies PPL-SPEC-000933
   @verifies PPL-SPEC-000934
   @verifies PPL-SPEC-000935
   @verifies PPL-SPEC-000936
   @verifies PPL-SPEC-000937
   @verifies PPL-SPEC-000938
   @verifies PPL-SPEC-000939 */
Row
sample_row(unsigned seed) {
  Row row;
  for (unsigned i = 0; i < 4; ++i) {
    const long lower = static_cast<long>((seed + 3 * i) % 9) - 4;
    row[i] =
      cell(lower, lower + static_cast<long>((seed + i) % 3), i % 2 + 1);
  }
  return row;
}

// At fixed rational valuations, coefficient choices remain independent.
/*!
  @verifies PPL-SPEC-000921
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
*/
bool
contains_all_corner_values(const Form& actual, const Row& expected,
                           unsigned dimension) {
  const std::array<std::array<mpq_class, 3>, 4> valuations = {
    {{{0, 0, 0}},
     {{-2, 1, 3}},
     {{mpq_class(1, 2), -3, mpq_class(2, 3)}},
     {{3, -1, -2}}}};
  for (const auto& x : valuations) {
    mpq_class lower = actual.inhomogeneous_term().lower(),
              upper = actual.inhomogeneous_term().upper();
    for (unsigned i = 0; i < dimension; ++i) {
      const auto& c = actual.coefficient(Variable(i));
      if (x[i] >= 0) {
        lower += c.lower() * x[i];
        upper += c.upper() * x[i];
      } else {
        lower += c.upper() * x[i];
        upper += c.lower() * x[i];
      }
    }
    for (unsigned corner = 0; corner < (1U << (dimension + 1)); ++corner) {
      mpq_class value = expected[0][corner & 1U];
      for (unsigned i = 0; i < dimension; ++i) {
        value += expected[i + 1][(corner >> (i + 1)) & 1U] * x[i];
      }
      if (value < lower || value > upper) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000921
    @verifies PPL-SPEC-000922
    @verifies PPL-SPEC-000925
    @verifies PPL-SPEC-000926 Checks literal initial values, borrowed cell
   identities and independent copies across source destruction. */
bool
construction_copy_and_borrowed_coordinates() {
  static_assert(
    std::is_same_v<decltype(std::declval<const Form&>().coefficient(
                     Variable(0))),
                   const Interval_Type&>);
  Form zero;
  if (!matches(zero.inhomogeneous_term(), cell(0, 0))) {
    return false;
  }
  if (zero.space_dimension() != 0 ||
      !matches(zero.coefficient(Variable(50)), cell(0, 0))) {
    return false;
  }
  const Row expected = sample_row(7);
  Form snapshot;
  {
    Form source = make_form(expected, 3);
    const Form& view = source;
    if (&view.coefficient(Variable(1)) != &view.coefficient(Variable(1)) ||
        &view.inhomogeneous_term() != &view.inhomogeneous_term()) {
      return false;
    }
    Form copied(source);
    snapshot = source;
    if (&copied.coefficient(Variable(1)) ==
          &source.coefficient(Variable(1)) ||
        &copied.inhomogeneous_term() == &source.inhomogeneous_term()) {
      return false;
    }
    Form& same = copied;
    if (&(copied = same) != &copied || !matches(copied, expected, 3)) {
      return false;
    }
    source += Interval_Type(11);
    if (!matches(copied, expected, 3) || !matches(snapshot, expected, 3)) {
      return false;
    }
  }
  Interval_Type donor = interval(cell(-3, 5));
  Form constant(donor);
  donor = Interval_Type(19);
  Interval_Type open;
  open.build(i_constraint(GREATER_THAN, -2), i_constraint(LESS_THAN, 5));
  Form open_constant(open);
  Form empty{Interval_Type(EMPTY)};
  Form unbounded{Interval_Type(UNIVERSE)};
  return matches(snapshot, expected, 3) &&
         matches(constant.inhomogeneous_term(), cell(-3, 5)) &&
         open_constant.inhomogeneous_term() == open &&
         empty.inhomogeneous_term().is_empty() &&
         unbounded.inhomogeneous_term().is_universe() &&
         constant.space_dimension() == 0;
}

/*! @verifies PPL-SPEC-000923
    @verifies PPL-SPEC-000924
    @verifies PPL-SPEC-000930 Checks every variable overload against literal
   vectors and both integral-expression representations. */
bool
variable_and_expression_construction_and_growth() {
  for (unsigned a : {0U, 1U, 2U}) {
    for (unsigned b : {0U, 1U, 2U}) {
      const auto difference = Parma_Polyhedra_Library::operator-
        <Interval_Type>(Variable(a), Variable(b));
      Row expected = {cell(0, 0), cell(0, 0), cell(0, 0), cell(0, 0)};
      expected[a + 1] = cell(1, 1);
      expected[b + 1] = subtract(expected[b + 1], cell(1, 1));
      if (!matches(difference, expected, std::max(a, b) + 1)) {
        return false;
      }
    }
  }
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_Expression source(representation);
    source.set_space_dimension(3);
    source.set_inhomogeneous_term(-7);
    source.set_coefficient(Variable(0), 3);
    source.set_coefficient(Variable(2), -5);
    Row expected = {{cell(-7, -7), cell(3, 3), cell(0, 0), cell(-5, -5)}};
    const Form converted(source);
    if (!matches(converted, expected, 3) || source.space_dimension() != 3) {
      return false;
    }
  }
  for (unsigned dimension : {0U, 1U, 3U}) {
    for (unsigned index : {0U, 1U, 2U}) {
      Row expected = pad(sample_row(2), dimension);
      const Form source = make_form(expected, dimension);
      Row sum = expected, difference = expected, reverse = expected;
      sum[index + 1] = add(sum[index + 1], cell(1, 1));
      difference[index + 1] = subtract(difference[index + 1], cell(1, 1));
      for (auto& c : reverse) {
        c = subtract(cell(0, 0), c);
      }
      reverse[index + 1] = add(reverse[index + 1], cell(1, 1));
      const unsigned result_dimension = std::max(dimension, index + 1);
      if (!matches(source + Variable(index), sum, result_dimension) ||
          !matches(Variable(index) + source, sum, result_dimension) ||
          !matches(source - Variable(index), difference, result_dimension) ||
          !matches(Variable(index) - source, reverse, result_dimension)) {
        return false;
      }
      Form updated(source);
      if (&(updated += Variable(index)) != &updated ||
          !matches(updated, sum, result_dimension)) {
        return false;
      }
      updated = source;
      if (&(updated -= Variable(index)) != &updated ||
          !matches(updated, difference, result_dimension) ||
          !matches(source, expected, dimension)) {
        return false;
      }
    }
  }
  const Variable excessive(Form::max_space_dimension());
  Form intact = make_form(sample_row(2), 3);
  const Form saved(intact);
  for (unsigned operation = 0; operation != 10; ++operation) {
    bool rejected = false;
    try {
      switch (operation) {
      case 0: {
        Form bad(excessive);
        break;
      }
      case 1:
        intact += excessive;
        break;
      case 2:
        intact -= excessive;
        break;
      case 3:
        (void)(intact + excessive);
        break;
      case 4:
        (void)(excessive - intact);
        break;
      case 5:
        (void)(intact - excessive);
        break;
      case 6:
        (void)(excessive + intact);
        break;
      case 7:
        (void)Parma_Polyhedra_Library::operator-
          <Interval_Type>(excessive, Variable(0));
        break;
      case 8:
        (void)Parma_Polyhedra_Library::operator-
          <Interval_Type>(Variable(0), excessive);
        break;
      default:
        (void)Parma_Polyhedra_Library::operator-
          <Interval_Type>(excessive, excessive);
        break;
      }
    } catch (const std::length_error&) {
      rejected = true;
    }
    if (!rejected || intact != saved) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000921
    @verifies PPL-SPEC-000928
    @verifies PPL-SPEC-000929 Checks sums, differences, aliasing and
   independent affine corner values. */
bool
form_algebra_against_rational_endpoint_and_valuation_oracles() {
  for (unsigned left_dimension : {0U, 1U, 3U}) {
    for (unsigned right_dimension : {0U, 1U, 3U}) {
      for (unsigned seed = 0; seed != 7; ++seed) {
        const Row left = pad(sample_row(seed), left_dimension),
                  right = pad(sample_row(seed + 2), right_dimension);
        const Form a = make_form(left, left_dimension),
                   b = make_form(right, right_dimension);
        Row sum, difference;
        for (unsigned i = 0; i < 4; ++i) {
          sum[i] = add(left[i], right[i]);
          difference[i] = subtract(left[i], right[i]);
        }
        const unsigned dimension = std::max(left_dimension, right_dimension);
        const Form added = a + b, subtracted = a - b;
        if (!matches(added, sum, dimension) ||
            !matches(subtracted, difference, dimension) ||
            !contains_all_corner_values(added, sum, dimension) ||
            !contains_all_corner_values(subtracted, difference, dimension)) {
          return false;
        }
        Form update(a);
        if (&(update += b) != &update || !matches(update, sum, dimension)) {
          return false;
        }
        update = a;
        if (&(update -= b) != &update ||
            !matches(update, difference, dimension) ||
            !matches(a, left, left_dimension) ||
            !matches(b, right, right_dimension)) {
          return false;
        }
        Row twice, self_difference;
        for (unsigned i = 0; i < 4; ++i) {
          twice[i] = add(left[i], left[i]);
          self_difference[i] = subtract(left[i], left[i]);
        }
        update = a;
        update += update;
        if (!matches(update, twice, left_dimension)) {
          return false;
        }
        update = a;
        update -= update;
        if (!matches(update, self_difference, left_dimension)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000927
    @verifies PPL-SPEC-000931 Checks unary signs, reflected scalar operations
   and safe borrowed translations. */
bool
unary_and_scalar_translations_use_entry_intervals() {
  for (unsigned dimension : {0U, 1U, 3U}) {
    for (unsigned seed = 0; seed != 7; ++seed) {
      const Row row = pad(sample_row(seed), dimension);
      const Form source = make_form(row, dimension);
      const Cell scalar = cell(-2, 3, 2);
      const Interval_Type n = interval(scalar);
      Row negative = row, plus = row, minus = row, reverse = row;
      for (auto& c : negative) {
        c = subtract(cell(0, 0), c);
      }
      plus[0] = add(row[0], scalar);
      minus[0] = subtract(row[0], scalar);
      reverse = negative;
      reverse[0] = subtract(scalar, row[0]);
      Form updated(source);
      updated.negate();
      if (!matches(+source, row, dimension) ||
          !matches(-source, negative, dimension) ||
          !matches(updated, negative, dimension) ||
          !matches(source + n, plus, dimension) ||
          !matches(n + source, plus, dimension) ||
          !matches(source - n, minus, dimension) ||
          !matches(n - source, reverse, dimension)) {
        return false;
      }
      updated = source;
      if (&(updated += n) != &updated || !matches(updated, plus, dimension)) {
        return false;
      }
      updated = source;
      if (&(updated -= n) != &updated ||
          !matches(updated, minus, dimension)) {
        return false;
      }
      for (unsigned borrowed = 0; borrowed <= dimension; ++borrowed) {
        const Cell value = row[borrowed];
        Row p = row, m = row;
        p[0] = add(row[0], value);
        m[0] = subtract(row[0], value);
        updated = source;
        const Interval_Type& v =
          borrowed ? updated.coefficient(Variable(borrowed - 1))
                   : updated.inhomogeneous_term();
        updated += v;
        if (!matches(updated, p, dimension)) {
          return false;
        }
        updated = source;
        const Interval_Type& w =
          borrowed ? updated.coefficient(Variable(borrowed - 1))
                   : updated.inhomogeneous_term();
        updated -= w;
        if (!matches(updated, m, dimension)) {
          return false;
        }
      }
      if (!matches(source, row, dimension) || !matches(n, scalar)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000932
    @verifies PPL-SPEC-000933 Checks all signed endpoint products/quotients,
   independent results and constant-cell aliases. */
bool
scalar_products_and_quotients_have_independent_rational_oracles() {
  for (unsigned dimension : {0U, 1U, 3U}) {
    for (unsigned seed = 0; seed != 7; ++seed) {
      const Row row = pad(sample_row(seed), dimension);
      const Form source = make_form(row, dimension);
      for (const Cell& scalar :
           {cell(-3, -2), cell(0, 0), cell(-2, 3), cell(2, 5, 3)}) {
        const Interval_Type n = interval(scalar);
        Row expected = row;
        for (auto& c : expected) {
          c = multiply(c, scalar);
        }
        if (!matches(source * n, expected, dimension) ||
            !matches(n * source, expected, dimension)) {
          return false;
        }
        Form actual(source);
        if (&(actual *= n) != &actual ||
            !matches(actual, expected, dimension)) {
          return false;
        }
      }
      for (const Cell& scalar : {cell(-5, -2), cell(2, 5), cell(3, 3, 2)}) {
        const Interval_Type n = interval(scalar);
        Row expected = row;
        for (auto& c : expected) {
          c = divide(c, scalar);
        }
        Form actual(source);
        if (&(actual /= n) != &actual ||
            !matches(actual, expected, dimension) || !matches(n, scalar)) {
          return false;
        }
      }
      // Independent returning results can borrow any homogeneous input cell.
      for (unsigned i = 0; i < dimension; ++i) {
        Row expected = row;
        for (auto& c : expected) {
          c = multiply(c, row[i + 1]);
        }
        if (!matches(source * source.coefficient(Variable(i)), expected,
                     dimension) ||
            !matches(source.coefficient(Variable(i)) * source, expected,
                     dimension)) {
          return false;
        }
      }
      if (!matches(source, row, dimension)) {
        return false;
      }
    }
  }
  Row row = sample_row(4);
  row[0] = cell(2, 3);
  Form actual = make_form(row, 3);
  Row expected = row;
  for (auto& c : expected) {
    c = multiply(c, row[0]);
  }
  actual *= actual.inhomogeneous_term();
  if (!matches(actual, expected, 3)) {
    return false;
  }
  actual = make_form(row, 3);
  for (unsigned i = 0; i < 4; ++i) {
    expected[i] = divide(row[i], row[0]);
  }
  actual /= actual.inhomogeneous_term();
  return matches(actual, expected, 3);
}

/*! @verifies PPL-SPEC-000934
    @verifies PPL-SPEC-000935
    @verifies PPL-SPEC-000939 Checks zero-tail equality, ownership swaps and
   memory identities without charging borrowed zeros. */
bool
zero_tail_equality_swap_and_owned_memory() {
  const Row row = sample_row(3);
  Form a = make_form(row, 3), b = make_form(pad(row, 1), 1);
  if (a == b || b == a || !(a != b) || !(b != a)) {
    return false;
  }
  Form constant(interval(row[0]));
  Form extended(constant);
  extended += Variable(2);
  extended -= Variable(2);
  if (constant != extended || extended != constant ||
      constant.space_dimension() != 0 || extended.space_dimension() != 3) {
    return false;
  }
  const Form saved_a(a), saved_b(b);
  a.m_swap(b);
  if (!matches(a, pad(row, 1), 1) || !matches(b, row, 3) ||
      !matches(saved_a, row, 3) || !matches(saved_b, pad(row, 1), 1)) {
    return false;
  }
  Parma_Polyhedra_Library::swap(a, b);
  Parma_Polyhedra_Library::swap(a, a);
  const auto before = a.external_memory_in_bytes();
  (void)a.coefficient(Variable(1024));
  return matches(a, row, 3) && matches(b, pad(row, 1), 1) &&
         a.external_memory_in_bytes() == before &&
         a.total_memory_in_bytes() == sizeof(a) + before &&
         before >= 4 * sizeof(Interval_Type);
}

/*! @verifies PPL-SPEC-000936
    @verifies PPL-SPEC-000937
    @verifies PPL-SPEC-000938 Checks finite/unbounded classification, metadata
   round trips, literal display and input refusal/reuse. */
bool
interval_state_io_and_recovery() {
  using namespace IO_Operators;
  for (unsigned position = 0; position < 4; ++position) {
    Form f = make_form(sample_row(3), 3);
    if (f.overflows()) {
      return false;
    }
    if (position == 0) {
      f += Interval_Type(UNIVERSE);
    } else {
      Form unbounded{Variable(position - 1)};
      unbounded *= Interval_Type(UNIVERSE);
      f += unbounded;
    }
    if (!f.OK() || !f.overflows()) {
      return false;
    }
    std::ostringstream dump;
    f.ascii_dump(dump);
    Form restored;
    std::istringstream input(dump.str() + " trailing");
    if (!restored.ascii_load(input) || restored != f ||
        restored.space_dimension() != 3) {
      return false;
    }
    std::string tail;
    input >> tail;
    if (tail != "trailing") {
      return false;
    }
  }
  Form f(Variable(0));
  f *= Interval_Type(-2);
  f += Interval_Type(3);
  std::ostringstream display;
  if (&(display << f) != &display || display.str() != "-2*A + 3") {
    return false;
  }
  std::ostringstream printed;
  {
    Cerr_Buffer capture(printed.rdbuf());
    f.print();
  }
  if (printed.str() != display.str()) {
    return false;
  }
  Interval_Type open;
  open.build(i_constraint(GREATER_THAN, -2), i_constraint(LESS_THAN, 5));
  f += open;
  std::ostringstream dump;
  f.ascii_dump(dump);
  const std::string valid = dump.str();
  std::ostringstream emitted;
  {
    Cerr_Buffer capture(emitted.rdbuf());
    f.ascii_dump();
  }
  if (emitted.str() != valid) {
    return false;
  }
  for (const std::string& bad :
       {std::string(), std::string("nonsense"), std::string("3"),
        valid.substr(0, valid.size() / 2)}) {
    Form restored;
    std::istringstream malformed(bad);
    if (restored.ascii_load(malformed)) {
      return false;
    }
    std::istringstream input(valid);
    if (!restored.ascii_load(input) || restored != f ||
        restored.space_dimension() != f.space_dimension()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000921
    @verifies PPL-SPEC-000925 Checks allocation failure during independent
   construction and subsequent successful use. */
bool
failed_vector_constructions_release_owned_storage() {
  const Row row = sample_row(4);
  const Form source = make_form(row, 3);
  bool failed = false, succeeded = false;
  for (long index = 0; index != 5; ++index) {
    const long before = Test_Allocation::observed_outstanding();
    std::optional<Form> copy;
    try {
      Test_Allocation::countdown = index;
      copy.emplace(source);
      Test_Allocation::countdown = -1;
      succeeded = true;
    } catch (const std::bad_alloc&) {
      Test_Allocation::countdown = -1;
      failed = true;
    }
    if (copy && !matches(*copy, row, 3)) {
      return false;
    }
    copy.reset();
    if (Test_Allocation::observed_outstanding() != before ||
        !matches(source, row, 3)) {
      return false;
    }
  }
  return failed && succeeded;
}

struct Rational_Oracle_Target;

/*!
  @verifies PPL-SPEC-000940
*/
class Rational_Oracle final
  : public FP_Oracle<Rational_Oracle_Target, Interval_Type> {
public:
  std::array<Interval_Type, 3> coordinates;
  mutable unsigned calls = 0;
  int missing = -1;

  /*!
    @verifies PPL-SPEC-000940
  */
  Rational_Oracle() {
    coordinates[0] = interval(cell(-2, 3, 5));
    coordinates[1] = interval(cell(1, 7, 3));
    coordinates[2] = interval(cell(-3, 1, 7));
  }

  /*! \brief
    Count a coordinate lookup and supply one of the three stored intervals.

    Refusal leaves value unchanged.

    \return
    False for an out-of-range or configured missing coordinate; true
    otherwise.

    \param d
    Coordinate to query.

    \param[out] value
    Destination for the coordinate interval on success.

    @verifies PPL-SPEC-000940
  */
  bool
  get_interval(dimension_type d, Interval_Type& value) const override {
    ++calls;
    if (d >= 3 || static_cast<int>(d) == missing) {
      return false;
    }
    value = coordinates[d];
    return true;
  }

  /*! \brief
    Refuse an unsupported oracle query without changing its output.

    The unnamed input and output arguments are deliberately ignored.

    \return
    False; this fixture supplies no answer to this query.

    @verifies PPL-SPEC-000940
  */
  bool
  get_fp_constant_value(
    const Floating_Point_Constant<Rational_Oracle_Target>&,
    Interval_Type&) const override {
    return false;
  }

  /*! \brief
    Refuse an unsupported oracle query without changing its output.

    The unnamed input and output arguments are deliberately ignored.

    \return
    False; this fixture supplies no answer to this query.

    @verifies PPL-SPEC-000940
  */
  bool
  get_integer_expr_value(const Concrete_Expression<Rational_Oracle_Target>&,
                         Interval_Type&) const override {
    return false;
  }

  /*! \brief
    Refuse an unsupported oracle query without changing its output.

    The unnamed input and output arguments are deliberately ignored.

    \return
    False; this fixture supplies no answer to this query.

    @verifies PPL-SPEC-000940
  */
  bool
  get_associated_dimensions(
    const Approximable_Reference<Rational_Oracle_Target>&,
    std::set<dimension_type>&) const override {
    return false;
  }
};

/*! @verifies PPL-SPEC-000940 Checks exact rational oracle evaluation without
 * native floating-point arithmetic, all independent corners and explicit
 * refusal/recovery. */
bool
rational_intervalize_preserves_exact_corners_and_refusal() {
  const Row row = {cell(-1, 2, 3), cell(-2, 3, 2), cell(1, 3, 5),
                   cell(-3, -1, 7)};
  const Form f = make_form(row, 3), saved(f);
  Rational_Oracle oracle;
  Interval_Type result(19);
  if (!f.intervalize(oracle, result) || oracle.calls != 3) {
    return false;
  }
  Cell expected;
  bool first = true;
  for (unsigned corner = 0; corner != 128; ++corner) {
    mpq_class value = row[0][corner & 1U];
    for (unsigned i = 0; i < 3; ++i) {
      const mpq_class coefficient = row[i + 1][(corner >> (i + 1)) & 1U];
      const auto& x = oracle.coordinates[i];
      const mpq_class coordinate =
        (corner >> (i + 4)) & 1U ? x.upper() : x.lower();
      value += coefficient * coordinate;
    }
    if (first || value < expected[0]) {
      expected[0] = value;
    }
    if (first || value > expected[1]) {
      expected[1] = value;
    }
    first = false;
  }
  if (!matches(result, expected) || f != saved) {
    return false;
  }
  for (int missing : {0, 1, 2}) {
    oracle.missing = missing;
    oracle.calls = 0;
    if (f.intervalize(oracle, result) ||
        oracle.calls != static_cast<unsigned>(missing + 1) || f != saved) {
      return false;
    }
    oracle.missing = -1;
    if (!f.intervalize(oracle, result) || !matches(result, expected)) {
      return false;
    }
  }
  oracle.calls = 0;
  const Form constant(interval(cell(-2, 5, 3)));
  if (!constant.intervalize(oracle, result) || oracle.calls != 0 ||
      !matches(result, cell(-2, 5, 3))) {
    return false;
  }
  const Row zeros = {cell(0, 0), cell(0, 0), cell(0, 0), cell(0, 0)};
  const Form ambient_zero = make_form(zeros, 3);
  oracle.calls = 0;
  return ambient_zero.intervalize(oracle, result) && oracle.calls == 3 &&
         matches(result, cell(0, 0));
}

#if PPL_SUPPORTED_DOUBLE
/*!
  @verifies PPL-SPEC-000921
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000940
  @verifies PPL-SPEC-000941
*/
using Native_Interval = Interval<double, Floating_Real_Open_Interval_Info>;
/*!
  @verifies PPL-SPEC-000921
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000940
  @verifies PPL-SPEC-000941
*/
using Native_Form = Linear_Form<Native_Interval>;
struct Oracle_Target;

/*!
  @verifies PPL-SPEC-000940
*/
class Oracle final : public FP_Oracle<Oracle_Target, Native_Interval> {
public:
  std::array<Native_Interval, 3> coordinates;
  mutable unsigned calls = 0;
  int missing = -1;

  /*!
    @verifies PPL-SPEC-000940
  */
  Oracle() {
    coordinates[0] = Native_Interval(-2);
    coordinates[0].join_assign(1.5);
    coordinates[1] = Native_Interval(0.5);
    coordinates[1].join_assign(2);
    coordinates[2] = Native_Interval(-0.75);
    coordinates[2].join_assign(0.25);
  }

  /*! \brief
    Count a coordinate lookup and supply one of the three stored intervals.

    Refusal leaves value unchanged.

    \return
    False for an out-of-range or configured missing coordinate; true
    otherwise.

    \param d
    Coordinate to query.

    \param[out] value
    Destination for the coordinate interval on success.

    @verifies PPL-SPEC-000940
  */
  bool
  get_interval(dimension_type d, Native_Interval& value) const override {
    ++calls;
    if (d >= 3 || static_cast<int>(d) == missing) {
      return false;
    }
    value = coordinates[d];
    return true;
  }

  /*! \brief
    Refuse an unsupported oracle query without changing its output.

    The unnamed input and output arguments are deliberately ignored.

    \return
    False; this fixture supplies no answer to this query.

    @verifies PPL-SPEC-000940
  */
  bool
  get_fp_constant_value(const Floating_Point_Constant<Oracle_Target>&,
                        Native_Interval&) const override {
    return false;
  }

  /*! \brief
    Refuse an unsupported oracle query without changing its output.

    The unnamed input and output arguments are deliberately ignored.

    \return
    False; this fixture supplies no answer to this query.

    @verifies PPL-SPEC-000940
  */
  bool
  get_integer_expr_value(const Concrete_Expression<Oracle_Target>&,
                         Native_Interval&) const override {
    return false;
  }

  /*! \brief
    Refuse an unsupported oracle query without changing its output.

    The unnamed input and output arguments are deliberately ignored.

    \return
    False; this fixture supplies no answer to this query.

    @verifies PPL-SPEC-000940
  */
  bool
  get_associated_dimensions(const Approximable_Reference<Oracle_Target>&,
                            std::set<dimension_type>&) const override {
    return false;
  }
};

/*!
  @verifies PPL-SPEC-000921
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000940
  @verifies PPL-SPEC-000941
*/
Native_Interval
native_interval(const Cell& c) {
  Native_Interval out(c[0]);
  out.join_assign(c[1]);
  return out;
}

/*!
  @verifies PPL-SPEC-000921
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000940
  @verifies PPL-SPEC-000941
*/
Native_Form
native_form(const Row& row, unsigned dimension) {
  Native_Form f(native_interval(row[0]));
  for (unsigned i = 0; i < dimension; ++i) {
    Native_Form term{Variable(i)};
    term *= native_interval(row[i + 1]);
    f += term;
  }
  return f;
}

/*!
  @verifies PPL-SPEC-000921
  @verifies PPL-SPEC-000928
  @verifies PPL-SPEC-000929
  @verifies PPL-SPEC-000932
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000940
  @verifies PPL-SPEC-000941
*/
bool
encloses(const Native_Interval& actual, const Cell& expected) {
  return actual.OK() && !actual.is_empty() && actual.is_bounded() &&
         mpq_class(actual.lower()) <= expected[0] &&
         mpq_class(actual.upper()) >= expected[1];
}
#endif

/*! @verifies PPL-SPEC-000921
    @verifies PPL-SPEC-000928
    @verifies PPL-SPEC-000929
    @verifies PPL-SPEC-000932
    @verifies PPL-SPEC-000933 Checks inexact native coefficient enclosures
   against exact rational products and quotients. */
bool
native_interval_form_operations_enclose_rational_results() {
#if PPL_SUPPORTED_DOUBLE
  const Row row = {cell(-1, 2, 3), cell(1, 2, 10), cell(-2, -1, 7),
                   cell(-1, 1, 9)};
  const Cell scalar = cell(2, 5, 7);
  const Native_Form f = native_form(row, 3);
  const Native_Interval n = native_interval(scalar);
  Native_Form product = f * n, quotient(f);
  quotient /= n;
  for (unsigned i = 0; i < 4; ++i) {
    const auto& p =
      i ? product.coefficient(Variable(i - 1)) : product.inhomogeneous_term();
    const auto& q = i ? quotient.coefficient(Variable(i - 1))
                      : quotient.inhomogeneous_term();
    if (!encloses(p, multiply(row[i], scalar)) ||
        !encloses(q, divide(row[i], scalar))) {
      return false;
    }
  }
  const Native_Form sum = f + f, difference = f - f;
  for (unsigned i = 0; i < 4; ++i) {
    const auto& s =
      i ? sum.coefficient(Variable(i - 1)) : sum.inhomogeneous_term();
    const auto& d = i ? difference.coefficient(Variable(i - 1))
                      : difference.inhomogeneous_term();
    if (!encloses(s, add(row[i], row[i])) ||
        !encloses(d, subtract(row[i], row[i]))) {
      return false;
    }
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000940 Checks independent rational corners,
 * constant-only evaluation and refusal/recovery at each coordinate. */
bool
intervalize_encloses_independent_corners_and_propagates_refusal() {
#if PPL_SUPPORTED_DOUBLE
  const Row row = {cell(-1, 2), cell(-2, 3, 2), cell(1, 3, 2),
                   cell(-3, -1, 2)};
  const Native_Form f = native_form(row, 3), saved(f);
  Oracle oracle;
  Native_Interval result(19);
  if (!f.intervalize(oracle, result) || oracle.calls != 3) {
    return false;
  }
  Cell expected;
  bool first = true;
  for (unsigned corner = 0; corner != 128; ++corner) {
    mpq_class value = row[0][corner & 1U];
    for (unsigned i = 0; i < 3; ++i) {
      const mpq_class c = row[i + 1][(corner >> (i + 1)) & 1U];
      const auto& x = oracle.coordinates[i];
      const mpq_class coordinate((corner >> (i + 4)) & 1U ? x.upper()
                                                          : x.lower());
      value += c * coordinate;
    }
    if (first || value < expected[0]) {
      expected[0] = value;
    }
    if (first || value > expected[1]) {
      expected[1] = value;
    }
    first = false;
  }
  if (!encloses(result, expected) || f != saved) {
    return false;
  }
  for (int missing : {0, 1, 2}) {
    oracle.missing = missing;
    oracle.calls = 0;
    if (f.intervalize(oracle, result) ||
        oracle.calls != static_cast<unsigned>(missing + 1) || f != saved) {
      return false;
    }
    oracle.missing = -1;
    if (!f.intervalize(oracle, result) || !encloses(result, expected)) {
      return false;
    }
  }
  oracle.calls = 0;
  const Native_Form constant(Native_Interval(7));
  if (!constant.intervalize(oracle, result) || oracle.calls != 0 ||
      !encloses(result, cell(7, 7))) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000941 Checks literal format units, entry magnitudes
 * and aliased output. */
bool
relative_error_uses_literal_format_units_and_entry_magnitudes() {
#if PPL_SUPPORTED_DOUBLE
  struct Rounding_Scope {
    fpu_rounding_direction_type saved;

    Rounding_Scope() : saved(fpu_get_rounding_direction()) {
      fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
    }

    ~Rounding_Scope() {
      fpu_set_rounding_direction(saved);
    }
  } rounding;

  struct Format {
    Floating_Point_Format id;
    int exponent;
  };

  const Format formats[] = {
    {IEEE754_HALF, -10},  {IEEE754_SINGLE, -23},        {IEEE754_DOUBLE, -52},
    {IEEE754_QUAD, -112}, {INTEL_DOUBLE_EXTENDED, -63}, {IBM_SINGLE, -20},
    {IBM_DOUBLE, -52}};

  struct Case {
    Row row;
    unsigned dimension;
  };

  const Case cases[] = {
    {{cell(-3, 7, 2), cell(-5, 2), cell(0, 0), cell(-1, 4, 2)}, 3},
    {{cell(1, 1), cell(2, 2), cell(3, 3), cell(4, 4)}, 3},
    {{cell(-1, -1), cell(-2, -2), cell(-3, -3), cell(-4, -4)}, 3},
    {{cell(1, 3), cell(-5, -2), cell(-3, 4), cell(2, 7)}, 3},
    {{cell(0, 0), cell(-2, 3), cell(0, 0), cell(0, 0)}, 3},
    {{cell(0, 0), cell(0, 0), cell(0, 0), cell(0, 0)}, 3},
    {{cell(3, 7), cell(0, 0), cell(0, 0), cell(0, 0)}, 0},
    {{cell(-7, -3), cell(0, 0), cell(0, 0), cell(0, 0)}, 0},
    {{cell(0, 0), cell(0, 0), cell(0, 0), cell(0, 0)}, 0}};
  for (const Format format : formats) {
    const mpq_class unit(1, mpz_class(1) << (-format.exponent));
    for (const Case& scenario : cases) {
      const Native_Form source =
        native_form(scenario.row, scenario.dimension);
      const Native_Form saved(source);
      Native_Form result{Variable(8)};
      result += Native_Interval(19);
      source.relative_error(format.id, result);
      if (source != saved || source.space_dimension() != scenario.dimension) {
        return false;
      }
      Native_Form aliased(source);
      aliased.relative_error(format.id, aliased);
      for (const Native_Form* output : {&result, &aliased}) {
        if (!output->OK() ||
            output->space_dimension() != scenario.dimension) {
          return false;
        }
        for (unsigned i = 0; i <= scenario.dimension; ++i) {
          const mpq_class magnitude =
            std::max(mpq_class(abs(scenario.row[i][0])),
                     mpq_class(abs(scenario.row[i][1])));
          const Cell expected = {{-magnitude * unit, magnitude * unit}};
          const auto& actual = i ? output->coefficient(Variable(i - 1))
                                 : output->inhomogeneous_term();
          if (!encloses(actual, expected) || actual.lower_is_open() ||
              actual.upper_is_open() ||
              mpq_class(actual.lower()) != expected[0] ||
              mpq_class(actual.upper()) != expected[1]) {
            return false;
          }
        }
        if (!encloses(output->coefficient(Variable(scenario.dimension)),
                      cell(0, 0))) {
          return false;
        }
      }
      if (fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
        return false;
      }
    }
  }
#endif
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(construction_copy_and_borrowed_coordinates);
DO_TEST(variable_and_expression_construction_and_growth);
DO_TEST(form_algebra_against_rational_endpoint_and_valuation_oracles);
DO_TEST(unary_and_scalar_translations_use_entry_intervals);
DO_TEST(scalar_products_and_quotients_have_independent_rational_oracles);
DO_TEST(zero_tail_equality_swap_and_owned_memory);
DO_TEST(interval_state_io_and_recovery);
DO_TEST(failed_vector_constructions_release_owned_storage);
DO_TEST(native_interval_form_operations_enclose_rational_results);
DO_TEST(rational_intervalize_preserves_exact_corners_and_refusal);
DO_TEST(intervalize_encloses_independent_corners_and_propagates_refusal);
DO_TEST(relative_error_uses_literal_format_units_and_entry_magnitudes);
END_MAIN
