/* Direct affine-backend coefficient-vector and dispatch contracts.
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
#include "throw_on_allocation.hh"
#include <algorithm>
#include <array>
#include <memory>
#include <numeric>
#include <set>
#include <sstream>
#include <vector>
#include <type_traits>
#include <utility>

namespace {

template <typename T>
concept Has_Row_Data = requires(T&& value) {
  std::forward<T>(value).row_data();
};

/*!
  @verifies PPL-SPEC-001622
  @verifies PPL-SPEC-001623
  @verifies PPL-SPEC-001624
  @verifies PPL-SPEC-001625
  @verifies PPL-SPEC-001626
  @verifies PPL-SPEC-001627
  @verifies PPL-SPEC-001628
*/
using Terms = std::vector<int>;
/*!
  @verifies PPL-SPEC-001622
  @verifies PPL-SPEC-001623
  @verifies PPL-SPEC-001624
  @verifies PPL-SPEC-001625
  @verifies PPL-SPEC-001626
*/
const Terms samples[] = {{0},
                         {3},
                         {-4},
                         {0, 0, 0, 0, 0, 0},
                         {2, 0, 0, 0, 0, 0},
                         {0, 3, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, -2},
                         {4, -2, 0, 3, 0, -1},
                         {-3, 0, 2, 0, -4, 0},
                         {2, 3, -1, 0, 2, 4},
                         {-2, 0, 0, 0, 0, 0},
                         {0, 0, 0, 2},
                         {2, -3, 0, 0},
                         {0, 0, -2, 0}};

/*!
  @verifies PPL-SPEC-001622
  @verifies PPL-SPEC-001623
  @verifies PPL-SPEC-001624
  @verifies PPL-SPEC-001625
  @verifies PPL-SPEC-001626
  @verifies PPL-SPEC-001627
  @verifies PPL-SPEC-001628
*/
template <typename Row>
Linear_Expression_Impl<Row>
make_expression(const Terms& terms) {
  Linear_Expression_Impl<Row> result(terms.size() - 1, true);
  for (dimension_type i = 0; i < terms.size(); ++i) {
    result.set(i, Coefficient(terms[i]));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001622
  @verifies PPL-SPEC-001623
  @verifies PPL-SPEC-001624
  @verifies PPL-SPEC-001625
  @verifies PPL-SPEC-001626
  @verifies PPL-SPEC-001627
  @verifies PPL-SPEC-001628
*/
template <typename Row>
bool
matches(const Linear_Expression_Impl<Row>& value, const Terms& terms) {
  if (!value.OK() || value.space_dimension() + 1 != terms.size()) {
    return false;
  }
  for (dimension_type i = 0; i < terms.size(); ++i) {
    if (value.get(i) != terms[i]) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001625
*/
Terms
combined(Terms left, const Terms& right, int a, int b, std::size_t first,
         std::size_t last) {
  for (std::size_t i = first; i < last; ++i) {
    left[i] = a * left[i] + b * right[i];
  }
  return left;
}

/*!
  @verifies PPL-SPEC-001626
*/
int
comparison(const Terms& left, const Terms& right) {
  for (std::size_t i = 1; i < std::max(left.size(), right.size()); ++i) {
    const int a = i < left.size() ? left[i] : 0,
              b = i < right.size() ? right[i] : 0;
    if (a != b) {
      return a < b ? -2 : 2;
    }
  }
  return left[0] == right[0] ? 0 : (left[0] < right[0] ? -1 : 1);
}

/*!
  @verifies PPL-SPEC-001625
*/
template <typename Left, typename Right>
bool
range_combinations() {
  for (const Terms& a : samples) {
    for (const Terms& b : samples) {
      const auto y = make_expression<Right>(b);
      const Linear_Expression_Interface& source = y;
      const auto limit = std::min(a.size(), b.size());
      for (std::size_t first = 0; first <= limit; ++first) {
        for (std::size_t last = first; last <= limit; ++last) {
          for (int c1 : {-2, 0, 1, 3}) {
            for (int c2 : {-3, 0, 1, 2}) {
              auto x = make_expression<Left>(a);
              Linear_Expression_Interface& target = x;
              const Coefficient factor1(c1), factor2(c2);
              target.linear_combine_lax(source, factor1, factor2, first,
                                        last);
              const Terms expected = combined(a, b, c1, c2, first, last);
              if (!matches(x, expected) || !matches(y, b)) {
                return false;
              }
              auto direct = make_expression<Left>(a);
              direct.linear_combine_lax(y, factor1, factor2, first, last);
              if (!matches(direct, expected)) {
                return false;
              }
              if (c1 != 0 && c2 != 0) {
                auto strict = make_expression<Left>(a);
                Linear_Expression_Interface& strict_target = strict;
                strict_target.linear_combine(source, factor1, factor2, first,
                                             last);
                if (!matches(strict, expected) || !matches(y, b)) {
                  return false;
                }
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001625 Checks direct and dispatched coefficient-vector
 * results. */
bool
all_range_combinations() {
  return range_combinations<Dense_Row, Dense_Row>() &&
         range_combinations<Dense_Row, Sparse_Row>() &&
         range_combinations<Sparse_Row, Dense_Row>() &&
         range_combinations<Sparse_Row, Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-001626
*/
template <typename Left, typename Right>
bool
equality_and_common_support() {
  for (const Terms& a : samples) {
    for (const Terms& b : samples) {
      const auto x = make_expression<Left>(a);
      const auto y = make_expression<Right>(b);
      const Linear_Expression_Interface& xv = x;
      const Linear_Expression_Interface& yv = y;
      if (x.compare(y) != comparison(a, b) ||
          xv.compare(yv) != comparison(a, b) ||
          x.is_equal_to(y) != (a == b) || xv.is_equal_to(yv) != (a == b)) {
        return false;
      }
      const auto limit = std::min(a.size(), b.size());
      for (std::size_t first = 0; first <= limit; ++first) {
        for (std::size_t last = first; last <= limit; ++last) {
          const bool equal = std::equal(a.begin() + first, a.begin() + last,
                                        b.begin() + first);
          if (x.is_equal_to(y, first, last) != equal ||
              xv.is_equal_to(yv, first, last) != equal) {
            return false;
          }
          for (int c1 : {-2, 0, 1, 3}) {
            for (int c2 : {-3, 0, 1, 2}) {
              bool scaled = true;
              for (auto i = first; i < last; ++i) {
                if (c1 * a[i] != c2 * b[i]) {
                  scaled = false;
                }
              }
              const Coefficient f1(c1), f2(c2);
              if (x.is_equal_to(y, f1, f2, first, last) != scaled ||
                  xv.is_equal_to(yv, f1, f2, first, last) != scaled) {
                return false;
              }
            }
          }
          if (first != 0) {
            bool common = false;
            for (auto i = first; i < last; ++i) {
              if (a[i] != 0 && b[i] != 0) {
                common = true;
              }
            }
            const Variable start(first - 1), end(last - 1);
            if (x.have_a_common_variable(y, start, end) != common ||
                xv.have_a_common_variable(yv, start, end) != common) {
              return false;
            }
          }
        }
      }
      if (!matches(x, a) || !matches(y, b)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001626 Checks direct and dispatched coefficient-vector
 * results. */
bool
all_equality_and_common_support() {
  return equality_and_common_support<Dense_Row, Dense_Row>() &&
         equality_and_common_support<Dense_Row, Sparse_Row>() &&
         equality_and_common_support<Sparse_Row, Dense_Row>() &&
         equality_and_common_support<Sparse_Row, Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-001625
*/
template <typename Left, typename Right>
bool
elimination() {
  for (const Terms& a : samples) {
    for (const Terms& b : samples) {
      if (a.size() != b.size()) {
        continue;
      }
      const auto y = make_expression<Right>(b);
      const Linear_Expression_Interface& source = y;
      for (std::size_t slot = 0; slot < a.size(); ++slot) {
        if (a[slot] == 0 || b[slot] == 0) {
          continue;
        }
        const int divisor = std::gcd(a[slot], b[slot]);
        const Terms expected =
          combined(a, b, b[slot] / divisor, -a[slot] / divisor, 0, a.size());
        auto x = make_expression<Left>(a);
        Linear_Expression_Interface& target = x;
        target.linear_combine(source, dimension_type(slot));
        if (!matches(x, expected) || !matches(y, b)) {
          return false;
        }
        auto direct = make_expression<Left>(a);
        direct.linear_combine(y, dimension_type(slot));
        if (!matches(direct, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001625 Checks direct and dispatched coefficient-vector
 * results. */
bool
all_elimination() {
  return elimination<Dense_Row, Dense_Row>() &&
         elimination<Dense_Row, Sparse_Row>() &&
         elimination<Sparse_Row, Dense_Row>() &&
         elimination<Sparse_Row, Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-001622
  @verifies PPL-SPEC-001624
*/
template <typename Row>
bool
raw_queries() {
  using Expression = Linear_Expression_Impl<Row>;
  static_assert(Has_Row_Data<Expression&>);
  static_assert(Has_Row_Data<const Expression&>);
  static_assert(!Has_Row_Data<Expression>);
  static_assert(!Has_Row_Data<const Expression>);
  static_assert(std::is_same_v<decltype(std::declval<Expression&>().row_data()),
                               const Row&>);
  for (const Terms& a : samples) {
    auto x = make_expression<Row>(a);
    const Linear_Expression_Interface& view = x;
    if (x.coefficient(Variable(a.size() - 1)) != 0) {
      return false;
    }
    for (std::size_t first = 0; first <= a.size(); ++first) {
      for (std::size_t last = first; last <= a.size(); ++last) {
        dimension_type zeros = 0, head = last, tail = last;
        int divisor = 0;
        for (auto i = first; i < last; ++i) {
          if (a[i] == 0) {
            ++zeros;
          } else {
            if (head == last) {
              head = i;
            }
            tail = i;
          }
          divisor = std::gcd(divisor, a[i]);
        }
        if (view.all_zeroes(first, last) != (zeros == last - first) ||
            view.num_zeroes(first, last) != zeros ||
            view.gcd(first, last) != divisor ||
            view.first_nonzero(first, last) != head ||
            view.last_nonzero(first, last) != tail) {
          return false;
        }
        for (unsigned mask = 0; mask < (1u << (a.size() - 1)); ++mask) {
          Variables_Set vars;
          std::set<dimension_type> raw;
          for (std::size_t i = 1; i < a.size(); ++i) {
            if (mask & (1u << (i - 1))) {
              vars.insert(Variable(i - 1));
              raw.insert(i);
            }
          }
          bool selected_zero = true, except_zero = true;
          for (std::size_t i = 1; i < a.size(); ++i) {
            if ((mask & (1u << (i - 1))) && a[i] != 0) {
              selected_zero = false;
            }
          }
          for (auto i = first; i < last; ++i) {
            if (a[i] != 0 && (i == 0 || !(mask & (1u << (i - 1))))) {
              except_zero = false;
            }
          }
          if (view.all_zeroes(vars) != selected_zero ||
              view.all_zeroes_except(vars, first, last) != except_zero) {
            return false;
          }
          raw.insert(0);
          std::set<dimension_type> expected;
          for (auto i : raw) {
            if (a[i] == 0) {
              expected.insert(i);
            }
          }
          view.has_a_free_dimension_helper(raw);
          if (raw != expected) {
            return false;
          }
        }
      }
    }
    dimension_type tail = 0;
    for (dimension_type i = 0; i < a.size(); ++i) {
      if (a[i] != 0) {
        tail = i;
      }
    }
    if (view.last_nonzero() != tail || !matches(x, a)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001622 Checks raw-slot mapping and the two concrete
   representations.
    @verifies PPL-SPEC-001624 Checks every raw window, variable mask and
   selected-slot filter. */
bool
all_raw_queries() {
  return raw_queries<Dense_Row>() && raw_queries<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-001623
*/
template <typename Left, typename Right>
bool
owned_construction() {
  Linear_Expression_Impl<Left> zero;
  if (!matches(zero, Terms{0})) {
    return false;
  }
  for (int constant : {0, 3, -4}) {
    Linear_Expression_Impl<Left> value{Coefficient(constant)};
    if (!matches(value, Terms{constant})) {
      return false;
    }
  }
  for (dimension_type variable : {0u, 2u, 4u}) {
    Linear_Expression_Impl<Left> value{Variable(variable)};
    Terms expected(variable + 2, 0);
    expected.back() = 1;
    if (!matches(value, expected)) {
      return false;
    }
  }
  for (const Terms& a : samples) {
    auto source = make_expression<Right>(a);
    const Linear_Expression_Interface& view = source;
    Linear_Expression_Impl<Left> direct(source), dispatched(view);
    if (!matches(direct, a) || !matches(dispatched, a)) {
      return false;
    }
    direct.set(0, Coefficient(13));
    dispatched.set(0, Coefficient(-7));
    if (!matches(source, a)) {
      return false;
    }
    for (dimension_type dimension : {0u, 2u, 5u, 8u}) {
      Linear_Expression_Impl<Left> copy(view, dimension);
      Terms expected = a;
      expected.resize(dimension + 1, 0);
      if (!matches(copy, expected) || !matches(source, a)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001623 Checks direct and polymorphic independent
 * backend construction. */
bool
all_owned_construction() {
  return owned_construction<Dense_Row, Dense_Row>() &&
         owned_construction<Dense_Row, Sparse_Row>() &&
         owned_construction<Sparse_Row, Dense_Row>() &&
         owned_construction<Sparse_Row, Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-001627
*/
template <typename Row>
bool
iterator_allocation_failures() {
  const Terms terms{3, 0, -2, 0, 4, 0};
  const auto value = make_expression<Row>(terms);
  const Linear_Expression_Interface& view = value;
  using Handle = Linear_Expression_Interface::const_iterator_interface;
  std::unique_ptr<Handle> position(view.begin());
  for (int operation = 0; operation != 4; ++operation) {
    bool caught = false;
    std::unique_ptr<Handle> result;
    Test_Allocation::countdown = 0;
    try {
      switch (operation) {
      case 0:
        result.reset(view.begin());
        break;
      case 1:
        result.reset(view.end());
        break;
      case 2:
        result.reset(view.lower_bound(Variable(2)));
        break;
      case 3:
        result.reset(position->clone());
        break;
      }
    } catch (const std::bad_alloc&) {
      caught = true;
    } catch (...) {
      Test_Allocation::countdown = -1;
      throw;
    }
    Test_Allocation::countdown = -1;
    if (!caught || result || !matches(value, terms) || **position != -2 ||
        position->variable().id() != 1) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001627 Checks each iterator-handle allocation failure
    leaves the expression and an existing borrowed position unchanged. */
bool
all_iterator_allocation_failures() {
  return iterator_allocation_failures<Dense_Row>() &&
         iterator_allocation_failures<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-001628
*/
struct Backend_Formatter {
  Variable::output_function_type* saved = Variable::get_output_function();

  /*! \brief
    Print the fixture coordinate spelling v followed by its identifier.

    \param[in,out] stream
    Output stream receiving the text.

    \param variable
    Coordinate whose identifier is printed.

    @verifies PPL-SPEC-001628
  */
  static void
  output(std::ostream& stream, Variable variable) {
    stream << "v" << variable.id();
  }

  /*!
    @verifies PPL-SPEC-001628
  */
  Backend_Formatter() {
    Variable::set_output_function(output);
  }

  /*! \brief
    Restore the variable-output formatter saved before the formatting test.

    @verifies PPL-SPEC-001628
  */
  ~Backend_Formatter() {
    Variable::set_output_function(saved);
  }
};

/*!
  @verifies PPL-SPEC-001628
*/
template <typename Row>
bool
raw_stream_insertion() {
  const Backend_Formatter formatter;
  const std::pair<Terms, const char*> cases[] = {
    {{0}, "0"},
    {{-4}, "-4"},
    {{3}, "3"},
    {{-3, 0, -1, 0, 2}, "-v1 + 2*v3 - 3"},
    {{3, 1, 0, -2, 1}, "v0 - 2*v2 + v3 + 3"},
    {{0, -2, 0, -1, 0}, "-2*v0 - v2"}};
  for (const auto& entry : cases) {
    const auto value = make_expression<Row>(entry.first);
    std::ostringstream stream;
    if (&IO_Operators::operator<<(stream, value) != &stream ||
        stream.str() != entry.second || !matches(value, entry.first)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001628 Checks the raw backend insertion operator,
    stream identity, literal formatting, formatter dispatch and source
   preservation. */
bool
all_raw_stream_insertions() {
  return raw_stream_insertion<Dense_Row>() &&
         raw_stream_insertion<Sparse_Row>();
}
} // namespace

BEGIN_MAIN
DO_TEST(all_raw_stream_insertions);
DO_TEST(all_iterator_allocation_failures);
DO_TEST(all_raw_queries);
DO_TEST(all_owned_construction);
DO_TEST(all_range_combinations);
DO_TEST(all_equality_and_common_support);
DO_TEST(all_elimination);
END_MAIN
