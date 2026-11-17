/* Public linear-expression histories across coefficient supports.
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
#include <algorithm>
#include <sstream>
#include <string>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000076
  @verifies PPL-SPEC-000078
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-000080
  @verifies PPL-SPEC-000083
*/
using Terms = std::vector<int>;
/*!
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000076
  @verifies PPL-SPEC-000078
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-000080
  @verifies PPL-SPEC-000083
*/
const Representation representations[] = {DENSE, SPARSE};

/*!
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000076
  @verifies PPL-SPEC-000078
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-000080
  @verifies PPL-SPEC-000083
*/
Linear_Expression
expression(const Terms& terms, Representation representation) {
  Linear_Expression result(representation);
  result.set_space_dimension(terms.size() - 1);
  result.set_inhomogeneous_term(Coefficient(terms[0]));
  for (dimension_type i = 1; i != terms.size(); ++i) {
    result.set_coefficient(Variable(i - 1), Coefficient(terms[i]));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000076
  @verifies PPL-SPEC-000078
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-000080
  @verifies PPL-SPEC-000083
*/
mpz_class
integer_value(Coefficient_traits::const_reference value) {
#ifdef PPL_GMP_INTEGERS
  return value;
#else
  return mpz_class(std::to_string(value.raw_value()));
#endif
}

/*!
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000076
  @verifies PPL-SPEC-000078
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-000080
  @verifies PPL-SPEC-000083
*/
bool
matches(const Linear_Expression& value, const Terms& expected,
        Representation representation) {
  if (!value.OK() || value.representation() != representation ||
      value.space_dimension() + 1 != expected.size() ||
      value.inhomogeneous_term() != expected[0]) {
    return false;
  }
  mpq_class actual(integer_value(value.inhomogeneous_term()));
  mpq_class required(expected[0]);
  for (dimension_type i = 1; i != expected.size(); ++i) {
    if (value.coefficient(Variable(i - 1)) != expected[i]) {
      return false;
    }
    mpq_class coordinate(static_cast<long>(2 * i) - 3,
                         static_cast<unsigned long>(i + 2));
    coordinate.canonicalize();
    actual += coordinate * integer_value(value.coefficient(Variable(i - 1)));
    required += coordinate * expected[i];
  }
  return actual == required;
}

/*!
  @verifies PPL-SPEC-000078
  @verifies PPL-SPEC-000079
*/
Terms
combination(const Terms& left, int left_factor, const Terms& right,
            int right_factor) {
  Terms result(std::max(left.size(), right.size()), 0);
  for (std::size_t i = 0; i != result.size(); ++i) {
    result[i] = (i < left.size() ? left_factor * left[i] : 0) +
                (i < right.size() ? right_factor * right[i] : 0);
  }
  return result;
}

/*! @verifies PPL-SPEC-000079 Checks zero-factor combinations when old
    and new nonzero supports end at different coordinates. */
bool
combinations_replace_and_remove_support_tails() {
  const Terms cases[] = {{0},
                         {2},
                         {-3, 0, 0, 0, 0},
                         {0, 1, 0, 0, 0},
                         {0, 0, 0, 0, -2},
                         {2, -1, 0, 3, 0},
                         {-2, 0, 2, 0, -1},
                         {0, 0, 0, 0, 0, 2},
                         {3, 2, 0, 0, 0, 0, 0},
                         {0, 0, 3, -2, 0},
                         {1, 2, -3, 0, 1}};
  const std::pair<int, int> factors[] = {
    {0, 0}, {2, 0}, {-3, 0}, {1, 1}, {2, -3}};
  for (Representation left_representation : representations) {
    for (Representation right_representation : representations) {
      for (const Terms& left : cases) {
        for (const Terms& right : cases) {
          const Linear_Expression other(
            expression(right, right_representation));
          for (const auto& factor : factors) {
            Linear_Expression value(expression(left, left_representation));
            value.linear_combine_lax(other, Coefficient(factor.first),
                                     Coefficient(factor.second));
            const Terms expected =
              combination(left, factor.first, right, factor.second);
            if (!matches(value, expected, left_representation) ||
                !matches(other, right, right_representation)) {
              return false;
            }
            if (factor.first != 0 && factor.second != 0) {
              value = expression(left, left_representation);
              value.linear_combine(other, Coefficient(factor.first),
                                   Coefficient(factor.second));
              if (!matches(value, expected, left_representation)) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000079 Checks one-sided replacement of long and
    short supports, including erasure of surviving old coefficients. */
bool
one_sided_replacements_retain_dimensions() {
  const Terms cases[] = {
    {0}, {2}, {0, 0, 0, 0, 2}, {0, 3, 0, 0, 0}, {1, -2, 3, 0, -1}};
  const std::pair<Representation, Representation> pairs[] = {
    {DENSE, DENSE}, {DENSE, SPARSE}, {SPARSE, SPARSE}};
  for (const auto& representations_pair : pairs) {
    for (const Terms& old_terms : cases) {
      for (const Terms& new_terms : cases) {
        for (int factor : {-3, 2}) {
          Linear_Expression value(
            expression(old_terms, representations_pair.first));
          const Linear_Expression other(
            expression(new_terms, representations_pair.second));
          value.linear_combine_lax(other, Coefficient(0),
                                   Coefficient(factor));
          if (!matches(value, combination(old_terms, 0, new_terms, factor),
                       representations_pair.first) ||
              !matches(other, new_terms, representations_pair.second)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000072
*/
template <typename View>
bool
copies_of_borrowed_view(const View& view, const Terms& terms,
                        Representation inherited) {
  if (!matches(Linear_Expression(view), terms, inherited)) {
    return false;
  }
  for (dimension_type dimension : {0U, 2U, 5U, 8U}) {
    Terms expected(terms);
    expected.resize(dimension + 1, 0);
    Linear_Expression inherited_copy(view, dimension);
    if (!matches(inherited_copy, expected, inherited)) {
      return false;
    }
    for (Representation requested : representations) {
      Linear_Expression explicit_copy(view, dimension, requested);
      if (!matches(explicit_copy, expected, requested)) {
        return false;
      }
      explicit_copy.set_inhomogeneous_term(Coefficient(1));
      if (!matches(Linear_Expression(view), terms, inherited)) {
        return false;
      }
    }
  }
  for (Representation requested : representations) {
    if (!matches(Linear_Expression(view, requested), terms, requested)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000072 Checks sized copies of public descriptor
    views, including truncation, extension and independent ownership. */
bool
descriptor_view_copies_retain_visible_coordinates() {
  const Terms terms{-3, 2, 0, -1, 0, 0};
  for (Representation representation : representations) {
    const Linear_Expression source(expression(terms, representation));
    Constraint closed(source >= 0);
    Constraint strict(source > 0);
    Congruence congruence(source == 0);
    closed.set_representation(representation);
    strict.set_representation(representation);
    congruence.set_representation(representation);
    if (!copies_of_borrowed_view(closed.expression(), terms,
                                 representation) ||
        !copies_of_borrowed_view(strict.expression(), terms,
                                 representation) ||
        !copies_of_borrowed_view(congruence.expression(), terms,
                                 representation) ||
        !matches(source, terms, representation)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000078 Checks new scalar products while their
    source coefficient remains borrowed from the unchanged expression. */
bool
new_products_admit_borrowed_source_factors() {
  const Terms terms{2, -3, 0, 1, 0};
  for (Representation representation : representations) {
    const Linear_Expression source(expression(terms, representation));
    for (dimension_type slot : {0U, 1U, 2U, 3U}) {
      Coefficient_traits::const_reference factor =
        slot == 0 ? source.inhomogeneous_term()
                  : source.coefficient(Variable(slot - 1));
      const Terms expected = combination(terms, terms[slot], Terms{0}, 0);
      if (!matches(source * factor, expected, representation) ||
          !matches(factor * source, expected, representation) ||
          !matches(source, terms, representation)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000076 Checks mutation histories that insert and
    erase constant and homogeneous zero coefficients without losing dimension.
    @verifies PPL-SPEC-000080 Checks sign normalization with an absent
    stored constant, a present constant and no homogeneous terms. */
bool
zero_histories_preserve_dimension_and_sign_rules() {
  const Terms cases[] = {{0, 0, -2, 0, 3, 0},
                         {3, 0, -2, 0, 1, 0},
                         {0, 0, 2, 0, -3, 0},
                         {-3, 0, 0, 0, 0, 0}};
  for (Representation representation : representations) {
    for (const Terms& terms : cases) {
      Linear_Expression value(expression(terms, representation));
      Terms expected(terms);
      const auto first =
        std::find_if(expected.begin() + 1, expected.end(), [](int term) {
          return term != 0;
        });
      if (first != expected.end() && *first < 0) {
        for (int& term : expected) {
          term = -term;
        }
      }
      value.sign_normalize();
      if (!matches(value, expected, representation)) {
        return false;
      }
      value += Coefficient(-expected[0]);
      expected[0] = 0;
      if (!matches(value, expected, representation)) {
        return false;
      }
      for (dimension_type i = 1; i < expected.size(); ++i) {
        value.set_coefficient(Variable(i - 1), Coefficient(0));
        expected[i] = 0;
        if (!matches(value, expected, representation)) {
          return false;
        }
      }
      if (!value.is_zero() || !value.all_homogeneous_terms_are_zero()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000083 Checks failed input followed by replacement
    loading and exact consumption of consecutive affine representations. */
bool
rejected_and_consecutive_ascii_loads() {
  for (Representation representation : representations) {
    for (const char* text :
         {" \t", "size word", "size 3 1 wrong 0", "size 3 1 2"}) {
      Linear_Expression value(expression(Terms{1, -2, 3}, representation));
      std::istringstream rejected(text);
      if (value.ascii_load(rejected)) {
        return false;
      }
      std::istringstream replacement("size 4 0 0 -2 0");
      if (!value.ascii_load(replacement) ||
          !matches(value, Terms{0, 0, -2, 0}, representation)) {
        return false;
      }
    }
    Linear_Expression value(representation);
    std::istringstream consecutive("size 1 -3 size 4 2 0 -1 0 tail");
    std::string tail;
    if (!value.ascii_load(consecutive) ||
        !matches(value, Terms{-3}, representation) ||
        !value.ascii_load(consecutive) ||
        !matches(value, Terms{2, 0, -1, 0}, representation) ||
        !(consecutive >> tail) || tail != "tail") {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(combinations_replace_and_remove_support_tails);
DO_TEST(one_sided_replacements_retain_dimensions);
DO_TEST(descriptor_view_copies_retain_visible_coordinates);
DO_TEST(new_products_admit_borrowed_source_factors);
DO_TEST(zero_histories_preserve_dimension_and_sign_rules);
DO_TEST(rejected_and_consecutive_ascii_loads);
END_MAIN
