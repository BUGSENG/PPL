/* Box affine transfer contracts with independent old/new relation models.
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
#include "boxaffinetransferoracle.hh"
#include <limits>
#include <stdexcept>

namespace {

using namespace Box_Affine_Oracle;
/*!
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
const std::array<Relation_Symbol, 5> relations = {
  {LESS_THAN, LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL, GREATER_THAN}};

/*!
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
bool
valid_result(const Rational_Box& actual, const Product& expected,
             bool least) {
  if (!actual.OK() || actual.space_dimension() != expected.axes.size()) {
    return false;
  }
  const Product value = observe(actual);
  return subset(expected, value) && (!least || same(expected, value));
}

/*!
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
bool
retained_frame(const Rational_Box& actual, const Product& entry,
               const std::vector<bool>& changed, bool exact) {
  const Product value = observe(actual);
  if (empty(entry)) {
    return empty(value);
  }
  if (empty(value)) {
    return true;
  }
  for (unsigned j = 0; j < changed.size(); ++j) {
    if (!changed[j] && (!subset(value.axes[j], entry.axes[j]) ||
                        (exact && !subset(entry.axes[j], value.axes[j])))) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
*/
bool
single_family(bool backward, bool generalized) {
  for (unsigned n = 1; n <= 2; ++n) {
    for (const Product& entry : models(n)) {
      for (bool classified : {false, true}) {
        for (unsigned k = 0; k < n; ++k) {
          for (const Linear& e : expressions(n)) {
            for (int divisor : {-3, -1, 1, 2}) {
              for (Relation_Symbol rel : relations) {
                if (!generalized && rel != EQUAL) {
                  continue;
                }
                const Linear_Expression expr = expression(e);
                const Coefficient denominator(divisor);
                const Coefficient saved_denominator = denominator;
                const std::string saved = record(expr);
                Rational_Box result = box(entry, classified);
                const Product expected = Box_Affine_Oracle::single(
                  entry, k, e, divisor, rel, backward);
                if (generalized) {
                  if (backward) {
                    result.generalized_affine_preimage(Variable(k), rel, expr,
                                                       denominator);
                  } else {
                    result.generalized_affine_image(Variable(k), rel, expr,
                                                    denominator);
                  }
                } else {
                  if (backward) {
                    result.affine_preimage(Variable(k), expr, denominator);
                  } else {
                    result.affine_image(Variable(k), expr, denominator);
                  }
                }
                if (generalized && rel == EQUAL) {
                  Rational_Box ordinary = box(entry, classified);
                  if (backward) {
                    ordinary.affine_preimage(Variable(k), expr, denominator);
                  } else {
                    ordinary.affine_image(Variable(k), expr, denominator);
                  }
                  if (result != ordinary) {
                    return false;
                  }
                }
                const bool least = !backward || (!generalized && e.a[k] != 0);
                if (!valid_result(result, expected, least) ||
                    record(expr) != saved ||
                    denominator != saved_denominator) {
                  return false;
                }
                std::vector<bool> changed(n);
                changed[k] = true;
                if (!retained_frame(result, entry, changed, !backward)) {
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

/*! @verifies PPL-SPEC-001021 Checks rational affine ranges, endpoint
 * attainment, signed division and unchanged input descriptors against exact
 * old/new projection. */
bool
affine_images() {
  return single_family(false, false);
}

/*! @verifies PPL-SPEC-001022 Checks exact inverse hulls and sound
 * noninvertible existential predecessors. */
bool
affine_preimages() {
  return single_family(true, false);
}

/*! @verifies PPL-SPEC-001023 Checks every generalized comparison and
 * denominator sign against independent successor relations. */
bool
generalized_images() {
  return single_family(false, true);
}

/*! @verifies PPL-SPEC-001024 Checks every generalized comparison and
 * denominator sign against independent predecessor relations. */
bool
generalized_preimages() {
  return single_family(true, true);
}

/*!
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
*/
bool
multi_family(bool backward) {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const Product& entry : models(n)) {
      for (bool classified : {false, true}) {
        for (const Linear& l : expressions(n)) {
          for (const Linear& r : expressions(n)) {
            for (Relation_Symbol rel : relations) {
              const Linear_Expression lhs = expression(l),
                                      rhs = expression(r);
              const std::string saved_left = record(lhs),
                                saved_right = record(rhs);
              const Product expected = multiple(entry, l, rel, r, backward);
              Rational_Box result = box(entry, classified);
              if (backward) {
                result.generalized_affine_preimage(lhs, rel, rhs);
              } else {
                result.generalized_affine_image(lhs, rel, rhs);
              }
              std::vector<bool> changed(n);
              bool has_variable = false;
              for (unsigned j = 0; j < n; ++j) {
                has_variable = (changed[j] = l.a[j] != 0) || has_variable;
              }
              if (!valid_result(result, expected, false) ||
                  !retained_frame(result, entry, changed,
                                  !backward && has_variable) ||
                  record(lhs) != saved_left || record(rhs) != saved_right) {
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

/*! @verifies PPL-SPEC-001025 Checks shared/disjoint supports, constants,
 * explicit zero coordinates and all simultaneous update relations. */
bool
multi_images() {
  return multi_family(false);
}

/*! @verifies PPL-SPEC-001026 Checks the same primed/unprimed relation through
 * existential backward projection, including overwritten coordinates absent
 * from the right. */
bool
multi_preimages() {
  return multi_family(true);
}

/*!
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
bool
bounded_family(bool backward) {
  for (unsigned n = 1; n <= 2; ++n) {
    for (const Product& entry : models(n)) {
      for (bool classified : {false, true}) {
        for (unsigned k = 0; k < n; ++k) {
          for (const Linear& l : expressions(n)) {
            for (const Linear& u : expressions(n)) {
              for (int divisor : {-2, 1, 3}) {
                const Linear_Expression lower = expression(l),
                                        upper = expression(u);
                const std::string saved_lower = record(lower),
                                  saved_upper = record(upper);
                const Coefficient denominator(divisor), saved = denominator;
                const Product expected =
                  bounded_image(entry, k, l, u, divisor, backward);
                Rational_Box result = box(entry, classified);
                if (backward) {
                  result.bounded_affine_preimage(Variable(k), lower, upper,
                                                 denominator);
                } else {
                  result.bounded_affine_image(Variable(k), lower, upper,
                                              denominator);
                }
                const bool constant_bounds =
                  std::all_of(l.a.begin(), l.a.end(),
                              [](int x) {
                                return x == 0;
                              }) &&
                  std::all_of(u.a.begin(), u.a.end(), [](int x) {
                    return x == 0;
                  });
                std::vector<bool> changed(n);
                changed[k] = true;
                if (!valid_result(result, expected, constant_bounds) ||
                    !retained_frame(result, entry, changed, false) ||
                    record(lower) != saved_lower ||
                    record(upper) != saved_upper || denominator != saved) {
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

/*! @verifies PPL-SPEC-001027 Checks two simultaneous divided bounds, sign
 * reversal, feasibility refinement and all target-support combinations. */
bool
bounded_images() {
  return bounded_family(false);
}

/*! @verifies PPL-SPEC-001028 Checks common successor witnesses for both
 * inequalities, signed coefficients and open/unbounded target intervals. */
bool
bounded_preimages() {
  return bounded_family(true);
}

/*! @verifies PPL-SPEC-001021
    @verifies PPL-SPEC-001022
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001026
    @verifies PPL-SPEC-001027
    @verifies PPL-SPEC-001028 Checks the independent model against literal
   ranges and concrete predecessor/successor witnesses. */
bool
oracle_controls() {
  const Product entry{{bounded(-1, 2), bounded(3, 5)}, false};
  const Linear e{{2, -3}, 2, 0};
  if (!same(Box_Affine_Oracle::single(entry, 0, e, 3, EQUAL, false),
            Product{{bounded(-5, -1), bounded(3, 5)}, false}) ||
      !same(Box_Affine_Oracle::single(entry, 0, e, 3, EQUAL, true),
            Product{{bounded(2, q(19, 2)), bounded(3, 5)}, false})) {
    return false;
  }
  const Product target{{bounded(1, 2), bounded(0, 1)}, false};
  const Linear other{{0, 2}, 1, 0};
  if (!same(Box_Affine_Oracle::single(target, 0, other, 1, EQUAL, true),
            Product{{Axis{}, bounded(0, q(1, 2))}, false})) {
    return false;
  }
  const Linear lower{{0, 0}, -4, 0}, upper{{0, 0}, -8, 0};
  if (!same(bounded_image(entry, 0, lower, upper, -2, false),
            Product{{bounded(2, 4), bounded(3, 5)}, false}) ||
      !empty(bounded_image(entry, 0, upper, lower, -2, false))) {
    return false;
  }
  const Linear zero{{0, 0}, 0, 0}, coordinate{{1, 0}, 0, 0};
  const Product filtered{{bounded(0, 2), bounded(3, 5)}, false};
  return same(multiple(entry, zero, LESS_OR_EQUAL, coordinate, false),
              filtered) &&
         same(multiple(entry, zero, LESS_OR_EQUAL, coordinate, true),
              filtered);
}

/*! @verifies PPL-SPEC-001021
    @verifies PPL-SPEC-001022
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001024
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001026
    @verifies PPL-SPEC-001027
    @verifies PPL-SPEC-001028 Checks default denominator, both expression
   representations and borrowed denominator references. */
bool
defaults_representations_and_borrowing() {
  const Product entry{{bounded(-2, 3, true, false), bounded(1, 4)}, false};
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear data{{-2, 1}, 1, 0};
    const Linear_Expression expr(expression(data), representation);
    const Coefficient& borrowed = expr.coefficient(Variable(0));
    const std::string saved = record(expr);
    for (bool backward : {false, true}) {
      Rational_Box a = box(entry), b = box(entry);
      if (backward) {
        a.affine_preimage(Variable(0), expr);
        b.affine_preimage(Variable(0), expr, Coefficient(1));
      } else {
        a.affine_image(Variable(0), expr);
        b.affine_image(Variable(0), expr, Coefficient(1));
      }
      if (a != b) {
        return false;
      }
      Rational_Box alias = box(entry);
      if (backward) {
        alias.affine_preimage(Variable(0), expr, borrowed);
      } else {
        alias.affine_image(Variable(0), expr, borrowed);
      }
      if (!valid_result(
            alias,
            Box_Affine_Oracle::single(entry, 0, data, -2, EQUAL, backward),
            true)) {
        return false;
      }
      for (Relation_Symbol rel : relations) {
        a = box(entry);
        b = box(entry);
        if (backward) {
          a.generalized_affine_preimage(Variable(0), rel, expr);
          b.generalized_affine_preimage(Variable(0), rel, expr,
                                        Coefficient(1));
        } else {
          a.generalized_affine_image(Variable(0), rel, expr);
          b.generalized_affine_image(Variable(0), rel, expr, Coefficient(1));
        }
        if (a != b) {
          return false;
        }
      }
      const Linear_Expression lower = expr - 2, upper = expr + 3;
      a = box(entry);
      b = box(entry);
      if (backward) {
        a.bounded_affine_preimage(Variable(0), lower, upper);
        b.bounded_affine_preimage(Variable(0), lower, upper, Coefficient(1));
      } else {
        a.bounded_affine_image(Variable(0), lower, upper);
        b.bounded_affine_image(Variable(0), lower, upper, Coefficient(1));
      }
      if (a != b) {
        return false;
      }
    }
    if (record(expr) != saved || borrowed != -2) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001026
    @verifies PPL-SPEC-001028 Checks nonadjacent simultaneous support and a
   contradictory second predecessor cut. */
bool
nonadjacent_support_and_successive_cuts() {
  const Product successor{{bounded(0, 1)}, false};
  Rational_Box impossible = box(successor);
  impossible.bounded_affine_preimage(Variable(0), Variable(0) + 4,
                                     2 * Variable(0) - 4);
  if (!impossible.OK() || !impossible.is_empty() ||
      !empty(bounded_image(successor, 0, Linear{{1}, 4, 0},
                           Linear{{2}, -4, 0}, 1, true))) {
    return false;
  }
  const Product entry{
    {bounded(-1, 2, true, false), bounded(3, 5), bounded(-2, 1, false, true)},
    false};
  const Linear lhs{{2, 0, -3}, 1, 0}, rhs{{0, 2, 0}, -1, 0};
  const auto left = expression(lhs), right = expression(rhs);
  const std::string saved_left = record(left), saved_right = record(right);
  for (bool backward : {false, true}) {
    for (Relation_Symbol rel : relations) {
      Rational_Box result = box(entry);
      if (backward) {
        result.generalized_affine_preimage(left, rel, right);
      } else {
        result.generalized_affine_image(left, rel, right);
      }
      const Product expected = multiple(entry, lhs, rel, rhs, backward);
      const Product actual = observe(result);
      if (!valid_result(result, expected, false) ||
          !retained_frame(result, entry, {true, false, true}, false)) {
        return false;
      }
      if (!empty(actual) && !same(Product{{entry.axes[1]}, false},
                                  Product{{actual.axes[1]}, false})) {
        return false;
      }
    }
  }
  return record(left) == saved_left && record(right) == saved_right;
}

/*!
  @verifies PPL-SPEC-001021
  @verifies PPL-SPEC-001022
  @verifies PPL-SPEC-001023
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001026
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
template <class Operation>
bool
rejects_unchanged(const Product& entry, const Operation& operation) {
  Rational_Box x = box(entry);
  try {
    operation(x);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return x.OK() && same(observe(x), entry);
}

/*! @verifies PPL-SPEC-001021
    @verifies PPL-SPEC-001022
    @verifies PPL-SPEC-001023
    @verifies PPL-SPEC-001024
    @verifies PPL-SPEC-001025
    @verifies PPL-SPEC-001026
    @verifies PPL-SPEC-001027
    @verifies PPL-SPEC-001028 Checks each invalid argument before replacement,
   including explicit empty inputs and zero-dimensional receivers. */
bool
invalid_arguments() {
  Linear_Expression too_large(0);
  too_large.set_space_dimension(3);
  const Linear_Expression short_expr = Variable(0) + 1;
  for (bool forced_empty : {false, true}) {
    const Product entry{{bounded(-1, 2), bounded(3, 5)}, forced_empty};
    for (unsigned invalid = 0; invalid < 3; ++invalid) {
      const Variable target(invalid == 0 ? 2 : 0);
      const Linear_Expression& expr = invalid == 1 ? too_large : short_expr;
      const Coefficient denominator(invalid == 2 ? 0 : 1);
      if (!rejects_unchanged(entry,
                             [&](Rational_Box& x) {
                               x.affine_image(target, expr, denominator);
                             }) ||
          !rejects_unchanged(entry, [&](Rational_Box& x) {
            x.affine_preimage(target, expr, denominator);
          })) {
        return false;
      }
      for (bool backward : {false, true}) {
        for (bool upper_bad : {false, true}) {
          const Linear_Expression lower = upper_bad ? short_expr : expr,
                                  upper = upper_bad ? expr : short_expr;
          if (!rejects_unchanged(entry, [&](Rational_Box& x) {
                if (backward) {
                  x.bounded_affine_preimage(target, lower, upper,
                                            denominator);
                } else {
                  x.bounded_affine_image(target, lower, upper, denominator);
                }
              })) {
            return false;
          }
        }
      }
      for (bool backward : {false, true}) {
        if (!rejects_unchanged(entry, [&](Rational_Box& x) {
              if (backward) {
                x.generalized_affine_preimage(target, EQUAL, expr,
                                              denominator);
              } else {
                x.generalized_affine_image(target, EQUAL, expr, denominator);
              }
            })) {
          return false;
        }
      }
    }
    for (bool backward : {false, true}) {
      if (!rejects_unchanged(entry,
                             [&](Rational_Box& x) {
                               if (backward) {
                                 x.generalized_affine_preimage(
                                   Variable(0), NOT_EQUAL, short_expr);
                               } else {
                                 x.generalized_affine_image(
                                   Variable(0), NOT_EQUAL, short_expr);
                               }
                             }) ||
          !rejects_unchanged(entry, [&](Rational_Box& x) {
            if (backward) {
              x.generalized_affine_preimage(short_expr, NOT_EQUAL,
                                            short_expr);
            } else {
              x.generalized_affine_image(short_expr, NOT_EQUAL, short_expr);
            }
          })) {
        return false;
      }
      for (bool left_bad : {false, true}) {
        if (!rejects_unchanged(entry, [&](Rational_Box& x) {
              const auto& l = left_bad ? too_large : short_expr;
              const auto& r = left_bad ? short_expr : too_large;
              if (backward) {
                x.generalized_affine_preimage(l, EQUAL, r);
              } else {
                x.generalized_affine_image(l, EQUAL, r);
              }
            })) {
          return false;
        }
      }
    }
  }
  const Product dimension_zero{{}, false};
  return rejects_unchanged(dimension_zero,
                           [&](Rational_Box& x) {
                             x.affine_image(Variable(0),
                                            Linear_Expression(0));
                           }) &&
         rejects_unchanged(dimension_zero, [&](Rational_Box& x) {
           x.affine_preimage(Variable(0), Linear_Expression(0));
         });
}

/*! @verifies PPL-SPEC-001021
    @verifies PPL-SPEC-001022 Checks delegated outward endpoint profiles
   without imposing rational-profile optimality. */
bool
integral_endpoint_profiles() {
  const Product entry{{bounded(-1, 2), bounded(1, 3)}, false};
  const Linear data{{3, -2}, 1, 0};
  const Linear_Expression expr = expression(data);
  Box<Integer_Interval> image(box(entry));
  image.affine_image(Variable(0), expr, 2);
  if (!image.OK() ||
      !subset(Box_Affine_Oracle::single(entry, 0, data, 2, EQUAL, false),
              observe(image))) {
    return false;
  }
  Box<Integer_Interval> preimage(box(entry));
  preimage.affine_preimage(Variable(0), expr, -2);
  return preimage.OK() &&
         subset(Box_Affine_Oracle::single(entry, 0, data, -2, EQUAL, true),
                observe(preimage));
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001029
*/
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /*!
    @verifies PPL-SPEC-001029
  */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*! \brief
    Restore the PPL rounding direction saved on entry to this fixture.

    @verifies PPL-SPEC-001029
  */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001029
*/
inline Axis
product_of_finite_axes(const Axis& a, const Axis& b) {
  if ((!a.lower_infinite && !a.upper_infinite && a.lower == 0 &&
       a.upper == 0) ||
      (!b.lower_infinite && !b.upper_infinite && b.lower == 0 &&
       b.upper == 0)) {
    return bounded(0, 0);
  }
  if (a.lower_infinite || a.upper_infinite || b.lower_infinite ||
      b.upper_infinite) {
    return Axis{};
  }
  const std::array<mpq_class, 4> v = {{a.lower * b.lower, a.lower * b.upper,
                                       a.upper * b.lower, a.upper * b.upper}};
  const std::array<bool, 4> closed = {
    {!a.lower_open && !b.lower_open, !a.lower_open && !b.upper_open,
     !a.upper_open && !b.lower_open, !a.upper_open && !b.upper_open}};
  const auto extrema = std::minmax_element(v.begin(), v.end());
  bool lower_closed = false, upper_closed = false;
  for (unsigned j = 0; j < 4; ++j) {
    if (v[j] == *extrema.first) {
      lower_closed |= closed[j];
    }
    if (v[j] == *extrema.second) {
      upper_closed |= closed[j];
    }
  }
  const bool zero_a = (a.lower < 0 || (a.lower == 0 && !a.lower_open)) &&
                      (a.upper > 0 || (a.upper == 0 && !a.upper_open));
  const bool zero_b = (b.lower < 0 || (b.lower == 0 && !b.lower_open)) &&
                      (b.upper > 0 || (b.upper == 0 && !b.upper_open));
  if (*extrema.first == 0 && (zero_a || zero_b)) {
    lower_closed = true;
  }
  if (*extrema.second == 0 && (zero_a || zero_b)) {
    upper_closed = true;
  }
  return bounded(*extrema.first, *extrema.second, !lower_closed,
                 !upper_closed);
}

/*!
  @verifies PPL-SPEC-001029
*/
inline Axis
affine_interval_range(const std::vector<Axis>& coefficients,
                      const Product& entry) {
  Axis result = coefficients[0];
  for (unsigned j = 0; j < entry.axes.size(); ++j) {
    const Axis product =
      product_of_finite_axes(coefficients[j + 1], entry.axes[j]);
    if (result.lower_infinite || product.lower_infinite) {
      result.lower_infinite = true;
    } else {
      result.lower += product.lower;
      result.lower_open |= product.lower_open;
    }
    if (result.upper_infinite || product.upper_infinite) {
      result.upper_infinite = true;
    } else {
      result.upper += product.upper;
      result.upper_open |= product.upper_open;
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001029
*/
template <class N>
bool
floating_affine_profile() {
  using I = Interval<N, Floating_Real_Open_Interval_Info>;
  using B = Box<I>;
  using F = Linear_Form<I>;
  Rounding_Scope rounding;
  B entry(3);
  I first(N(-1));
  first.join_assign(N(2));
  I second(N(1));
  second.join_assign(N(3));
  I third(N(-3));
  third.join_assign(N(-1));
  entry.set_interval(Variable(0), first);
  entry.set_interval(Variable(1), second);
  entry.set_interval(Variable(2), third);
  I uncertain(N(-2));
  uncertain.join_assign(N(1));
  F form{I(q(1, 3))};
  form += F(Variable(0)) * uncertain;
  form += F(Variable(1)) * I(q(-2, 3));
  form += F(Variable(2)) * I(0);
  const std::string saved = record(form);
  const Product before = observe(entry);
  std::vector<Axis> coefficients;
  B coefficient_box(1);
  for (unsigned i = 0; i <= 3; ++i) {
    coefficient_box.set_interval(Variable(0),
                                 i ? form.coefficient(Variable(i - 1))
                                   : form.inhomogeneous_term());
    coefficients.push_back(observe(coefficient_box).axes[0]);
  }
  for (unsigned target = 0; target < 3; ++target) {
    B actual(entry);
    actual.affine_form_image(Variable(target), form);
    Product expected = before;
    expected.axes[target] = affine_interval_range(coefficients, before);
    if (!actual.OK() || !subset(expected, observe(actual)) ||
        record(form) != saved) {
      return false;
    }
    for (unsigned j = 0; j < 3; ++j) {
      if (j != target && !same(Product{{observe(actual).axes[j]}, false},
                               Product{{before.axes[j]}, false})) {
        return false;
      }
    }
  }
  F trailing(form);
  trailing += F(Variable(2)) * I(q(3, 2));
  std::vector<Axis> trailing_coefficients = coefficients;
  trailing_coefficients[3] = bounded(q(3, 2), q(3, 2));
  B trailing_image(entry);
  trailing_image.affine_form_image(Variable(2), trailing);
  Product trailing_expected = before;
  trailing_expected.axes[2] =
    affine_interval_range(trailing_coefficients, before);
  if (!trailing_image.OK() ||
      !subset(trailing_expected, observe(trailing_image))) {
    return false;
  }
  F constant{I(q(1, 3))};
  B constant_image(entry);
  constant_image.affine_form_image(Variable(1), constant);
  if (constant_image.get_interval(Variable(1)) !=
        constant.inhomogeneous_term() ||
      constant_image.get_interval(Variable(0)) != first ||
      constant_image.get_interval(Variable(2)) != third) {
    return false;
  }
  B unbounded(entry);
  unbounded.set_interval(Variable(0), I(UNIVERSE));
  Product unbounded_model = observe(unbounded);
  unbounded_model.axes[2] =
    affine_interval_range(coefficients, unbounded_model);
  unbounded.affine_form_image(Variable(2), form);
  if (!subset(unbounded_model, observe(unbounded))) {
    return false;
  }
  F zeros{Variable(2)};
  zeros *= I(0);
  B zero_image(entry);
  zero_image.set_interval(Variable(0), I(UNIVERSE));
  zero_image.affine_form_image(Variable(2), zeros);
  if (zero_image.is_empty() || zero_image.get_interval(Variable(2)) != 0) {
    return false;
  }
  B empty(entry);
  empty.set_interval(Variable(1), I(EMPTY));
  empty.affine_form_image(Variable(0), form);
  if (!empty.is_empty() || empty.space_dimension() != 3) {
    return false;
  }
  for (bool is_empty : {false, true}) {
    B actual(entry);
    if (is_empty) {
      actual.set_interval(Variable(1), I(EMPTY));
    }
    F too_large{Variable(3)};
    try {
      actual.affine_form_image(Variable(0), too_large);
      return false;
    } catch (const std::invalid_argument&) {
    }
    try {
      actual.affine_form_image(Variable(3), form);
      return false;
    } catch (const std::invalid_argument&) {
    }
    if (actual.space_dimension() != 3 || actual.is_empty() != is_empty) {
      return false;
    }
  }
  return record(form) == saved &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001029 Checks interval-coefficient ranges against exact
 * rational corner products under every supported native boundary profile. */
bool
floating_affine_images() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT
  result = floating_affine_profile<float>() && result;
#endif
#if PPL_SUPPORTED_DOUBLE
  result = floating_affine_profile<double>() && result;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = floating_affine_profile<long double>() && result;
#endif
  return result;
}

/*!
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
using Receiver_Interval = Interval<Coefficient, Integer_Interval_Info>;
/*!
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
using Receiver_Box = Box<Receiver_Interval>;

/*!
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
struct Borrowed_Bound_Case {
  Product entry;
  unsigned donor;
  bool upper;
  int denominator;
  Linear lower, upper_expression;
  Product expected;
};

/*!
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
bool
borrowed_bound_cases(const std::vector<Borrowed_Bound_Case>& cases,
                     bool backward) {
  for (const auto& c : cases) {
    if (!same(bounded_image(c.entry, 0, c.lower, c.upper_expression,
                            c.denominator, backward),
              c.expected)) {
      return false;
    }
    for (Representation representation : {DENSE, SPARSE}) {
      Receiver_Box actual(box(c.entry)), control(box(c.entry));
      const Coefficient& borrowed =
        c.upper ? actual.get_interval(Variable(c.donor)).upper()
                : actual.get_interval(Variable(c.donor)).lower();
      const Coefficient copied(borrowed);
      if (copied != c.denominator) {
        return false;
      }
      const Linear_Expression lower(expression(c.lower), representation);
      const Linear_Expression upper(expression(c.upper_expression),
                                    representation);
      const std::string saved_lower = record(lower),
                        saved_upper = record(upper);
      if (backward) {
        actual.bounded_affine_preimage(Variable(0), lower, upper, borrowed);
        control.bounded_affine_preimage(Variable(0), lower, upper, copied);
      } else {
        actual.bounded_affine_image(Variable(0), lower, upper, borrowed);
        control.bounded_affine_image(Variable(0), lower, upper, copied);
      }
      if (!actual.OK() || !control.OK() ||
          actual.space_dimension() != c.entry.axes.size() ||
          !subset(c.expected, observe(actual)) ||
          !subset(c.expected, observe(control)) ||
          !same(observe(actual), observe(control)) ||
          !subset(observe(actual).axes[1], c.entry.axes[1]) ||
          record(lower) != saved_lower || record(upper) != saved_upper ||
          copied != c.denominator) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001027 */
bool
receiver_borrowed_image_denominators() {
  const Axis frame = bounded(7, 9);
  std::vector<Borrowed_Bound_Case> cases;
  for (bool upper : {false, true}) {
    for (int sign : {-1, 1}) {
      const Axis target = sign > 0
                            ? (upper ? bounded(1, 2) : bounded(2, 3))
                            : (upper ? bounded(-3, -2) : bounded(-2, -1));
      cases.push_back(
        {{{target, frame}, false},
         0,
         upper,
         2 * sign,
         {{0, 0}, sign > 0 ? -8 : -4, 0},
         {{0, 0}, sign > 0 ? -4 : -8, 0},
         {{sign > 0 ? bounded(-4, -2) : bounded(2, 4), frame}, false}});
    }
  }
  cases.push_back({{{bounded(0, 1), bounded(2, 10)}, false},
                   1,
                   false,
                   2,
                   {{0, 0}, 0, 0},
                   {{0, 1}, -3, 0},
                   {{bounded(0, q(7, 2)), bounded(3, 10)}, false}});
  cases.push_back({{{bounded(0, 1), bounded(-10, -2)}, false},
                   1,
                   true,
                   -2,
                   {{0, 0}, 0, 0},
                   {{0, 1}, 3, 0},
                   {{bounded(0, q(7, 2)), bounded(-10, -3)}, false}});
  cases.push_back({{{bounded(2, 3), bounded(2, 10)}, false},
                   1,
                   false,
                   2,
                   {{1, 0}, 0, 0},
                   {{1, 1}, -3, 0},
                   {{bounded(1, 5), bounded(3, 10)}, false}});
  cases.push_back({{{bounded(2, 3), bounded(2, 10)}, false},
                   1,
                   false,
                   2,
                   {{1, 0}, 0, 0},
                   {{0, 1}, -1, 0},
                   {{bounded(1, q(9, 2)), bounded(3, 10)}, false}});
  cases.push_back({{{bounded(-8, -4), ray(2, true, false)}, false},
                   1,
                   false,
                   2,
                   {{1, 0}, 0, 0},
                   {{1, 1}, -3, 0},
                   {{ray(-4, true, false), ray(3, true, false)}, false}});
  cases.push_back({{{bounded(4, 8), ray(-2, false, false)}, false},
                   1,
                   true,
                   -2,
                   {{1, 0}, 0, 0},
                   {{1, 1}, 3, 0},
                   {{ray(-4, true, false), ray(-3, false, false)}, false}});
  cases.push_back({{{bounded(-3, -2), bounded(-10, -2)}, false},
                   1,
                   true,
                   -2,
                   {{1, 0}, 0, 0},
                   {{0, 1}, 1, 0},
                   {{bounded(1, q(9, 2)), bounded(-10, -3)}, false}});
  cases.push_back({{{bounded(-3, -2), bounded(-10, -2)}, false},
                   1,
                   true,
                   -2,
                   {{1, 0}, 0, 0},
                   {{1, 1}, 3, 0},
                   {{bounded(1, 5), bounded(-10, -3)}, false}});
  cases.push_back({{{bounded(-8, -4), ray(2, false, false)}, false},
                   1,
                   true,
                   2,
                   {{1, 1}, 3, 0},
                   {{1, 0}, 0, 0},
                   {{ray(-2, false, false), ray(-3, false, false)}, false}});
  cases.push_back({{{bounded(4, 8), ray(-2, true, false)}, false},
                   1,
                   false,
                   -2,
                   {{1, 1}, -3, 0},
                   {{1, 0}, 0, 0},
                   {{ray(-2, false, false), ray(3, true, false)}, false}});
  return borrowed_bound_cases(cases, false);
}

/*! @verifies PPL-SPEC-001028 */
bool
receiver_borrowed_preimage_denominators() {
  const Axis frame = bounded(7, 9);
  const std::vector<Borrowed_Bound_Case> cases = {
    {{{bounded(2, 3), frame}, false},
     0,
     false,
     2,
     {{1, 0}, 8, 0},
     {{2, 0}, 12, 0},
     {{bounded(-4, -2), frame}, false}},
    {{{bounded(1, 2), frame}, false},
     0,
     true,
     2,
     {{1, 0}, 6, 0},
     {{2, 0}, 10, 0},
     {{bounded(-4, -2), frame}, false}},
    {{{bounded(-2, -1), frame}, false},
     0,
     false,
     -2,
     {{-2, 0}, 10, 0},
     {{-1, 0}, 6, 0},
     {{bounded(2, 4), frame}, false}},
    {{{bounded(-3, -2), frame}, false},
     0,
     true,
     -2,
     {{-2, 0}, 12, 0},
     {{-1, 0}, 8, 0},
     {{bounded(2, 4), frame}, false}},
    {{{bounded(2, 2), bounded(2, 10)}, false},
     1,
     false,
     2,
     {{0, 0}, 0, 0},
     {{0, 1}, -3, 0},
     {{Axis{}, bounded(7, 10)}, false}},
    {{{bounded(2, 2), bounded(-10, -2)}, false},
     1,
     true,
     -2,
     {{0, 0}, 0, 0},
     {{0, 1}, 3, 0},
     {{Axis{}, bounded(-10, -7)}, false}}};
  if (!borrowed_bound_cases(cases, true)) {
    return false;
  }
  Receiver_Box universe(2);
  Coefficient negative(-2);
#if PPL_COEFFICIENT_BITS > 0
  mpz_class minimum = 1;
  minimum <<= PPL_COEFFICIENT_BITS - 1;
  minimum = -minimum;
  assign_r(negative, minimum, ROUND_NOT_NEEDED);
#endif
  universe.set_interval(Variable(1), Receiver_Interval(negative));
  const Coefficient& borrowed = universe.get_interval(Variable(1)).lower();
  const Coefficient saved(borrowed);
  universe.bounded_affine_preimage(Variable(0), Linear_Expression(0),
                                   Linear_Expression(0), borrowed);
  return universe.OK() && !universe.is_empty() &&
         universe.get_interval(Variable(0)).is_universe() &&
         universe.get_interval(Variable(1)).lower() == saved &&
         universe.get_interval(Variable(1)).upper() == saved;
}

/*! @verifies PPL-SPEC-001027
    @verifies PPL-SPEC-001028 */
bool
borrowed_denominator_entry_guards() {
  const Variable target(0), other(1);
  for (bool backward : {false, true}) {
    for (bool empty_input : {false, true}) {
      for (unsigned error = 0; error < 3; ++error) {
        Receiver_Box result(2);
        Receiver_Interval factor(Coefficient(error == 0 ? 0 : 2));
        factor.join_assign(Coefficient(3));
        result.set_interval(target, factor);
        const Coefficient& borrowed = result.get_interval(target).lower();
        Linear_Expression lower(0), upper(4);
        if (error == 2) {
          upper.set_space_dimension(3);
        }
        const std::string saved_lower = record(lower),
                          saved_upper = record(upper);
        if (empty_input) {
          result.set_interval(other, Receiver_Interval(EMPTY));
        }
        bool rejected = false;
        try {
          if (backward) {
            result.bounded_affine_preimage(error == 1 ? Variable(2) : target,
                                           lower, upper, borrowed);
          } else {
            result.bounded_affine_image(error == 1 ? Variable(2) : target,
                                        lower, upper, borrowed);
          }
        } catch (const std::invalid_argument&) {
          rejected = true;
        }
        const Product expected{{bounded(error == 0 ? 0 : 2, 3), Axis{}},
                               empty_input};
        if (!rejected || !result.OK() || !same(observe(result), expected) ||
            record(lower) != saved_lower || record(upper) != saved_upper) {
          return false;
        }
      }
    }
  }
  for (bool backward : {false, true}) {
    Receiver_Box result(2);
    result.set_interval(target, Receiver_Interval(Coefficient(2)));
    const Coefficient& borrowed = result.get_interval(target).lower();
    result.set_interval(other, Receiver_Interval(EMPTY));
    if (backward) {
      result.bounded_affine_preimage(target, Linear_Expression(0),
                                     Linear_Expression(4), borrowed);
    } else {
      result.bounded_affine_image(target, Linear_Expression(0),
                                  Linear_Expression(4), borrowed);
    }
    if (!result.OK() || !result.is_empty() || result.space_dimension() != 2) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001022 */
bool
inverse_ranges_preserve_open_endpoints_and_borrowed_scalars() {
  for (Representation rep : {DENSE, SPARSE}) {
    for (dimension_type selected : {0U, 1U, 2U}) {
      const Variable v(selected), w((selected+1)%3), u((selected+2)%3);
      for (int sign : {-1, 1}) {
        Rational_Box input(3);
        input.add_constraint(v > 0);
        input.add_constraint(v <= 4);
        input.add_constraint(w == 1);
        input.add_constraint(u == 3);
        Linear_Expression expr(2*v+2*w-2*u+2, rep);
        const std::string saved = record(expr);
        const Coefficient negative(-2);
        const Coefficient& denominator = sign > 0 ? expr.coefficient(v)
                                                   : negative;
        input.affine_preimage(v, expr, denominator);
        Rational_Box expected(3);
        expected.add_constraint(w == 1);
        expected.add_constraint(u == 3);
        if (sign > 0) {
          expected.add_constraint(v > 1);
          expected.add_constraint(v <= 5);
        }
        else {
          expected.add_constraint(v >= -3);
          expected.add_constraint(v < 1);
        }
        if (input != expected || !input.OK() || record(expr) != saved
            || denominator != 2*sign) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001022 */
bool
inverse_construction_avoids_discarded_coefficient_arithmetic() {
  Coefficient scale(1);
  if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
    assign_r(scale, std::numeric_limits<Coefficient>::max(), ROUND_NOT_NEEDED);
    scale /= 2;
    ++scale;
  }
  else {
    for (unsigned i = 0; i < 256; ++i) {
      scale *= 2;
    }
  }
  for (Representation rep : {DENSE, SPARSE}) {
    for (dimension_type dim : {1U, 3U}) {
      for (dimension_type selected = 0; selected < dim; ++selected) {
        const Variable v(selected);
        for (int sign : {-1, 1}) {
          Rational_Box input(dim), expected(dim);
          input.add_constraint(v >= -1);
          input.add_constraint(v <= 2);
          expected.add_constraint(v >= (sign > 0 ? -1 : -2));
          expected.add_constraint(v <= (sign > 0 ? 2 : 1));
          for (dimension_type i = 0; i < dim; ++i) {
            if (i != selected) {
              input.add_constraint(Variable(i) == i+1);
              expected.add_constraint(Variable(i) == i+1);
            }
          }
          Linear_Expression expr(rep);
          expr.set_space_dimension(dim);
          expr.set_coefficient(v, scale);
          const std::string saved = record(expr);
          const Coefficient negative(-scale);
          const Coefficient& denominator = sign > 0 ? expr.coefficient(v)
                                                    : negative;
          input.affine_preimage(v, expr, denominator);
          if (input != expected || !input.OK() || record(expr) != saved
              || denominator != sign*scale) {
            return false;
          }
        }
      }
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-001022 */
bool
integral_preimages_check_guards_empty_inputs_and_singular_ranges() {
  using Integer_Box = Box<Integer_Interval>;
  const Variable x(0), y(1);
  for (bool empty : {false, true}) {
    for (unsigned invalid : {0U, 1U, 2U}) {
      Integer_Box input(2, empty ? EMPTY : UNIVERSE);
      const Integer_Box saved(input);
      bool caught = false;
      try {
        if (invalid == 0) {
          input.affine_preimage(x, x, 0);
        }
        else if (invalid == 1) {
          input.affine_preimage(x, Variable(2));
        }
        else {
          input.affine_preimage(Variable(2), x);
        }
      }
      catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || input != saved || !input.OK()) {
        return false;
      }
    }
  }
  Integer_Box empty(2, EMPTY);
  empty.affine_preimage(x, 2*x+y, 2);
  if (!empty.is_empty() || !empty.OK()) {
    return false;
  }
  for (int scale : {1, 2}) {
    for (int assigned : {0, 1}) {
      Integer_Box input(2);
      input.add_constraint(x >= 1);
      input.add_constraint(x <= 2);
      input.add_constraint(y == assigned);
      input.affine_preimage(x, scale*y, scale);
      Integer_Box expected(2, assigned == 0 ? EMPTY : UNIVERSE);
      if (assigned != 0) {
        expected.add_constraint(y == assigned);
      }
      if (input != expected || !input.OK()) {
        return false;
      }
    }
  }
  Integer_Box input(2);
  input.add_constraint(x >= 0);
  input.add_constraint(x <= 2);
  input.add_constraint(y == 1);
  input.affine_preimage(x, Linear_Expression(0));
  Integer_Box expected(2);
  expected.add_constraint(y == 1);
  return input == expected && input.OK();
}

} // namespace

BEGIN_MAIN
DO_TEST(oracle_controls);
DO_TEST(affine_images);
DO_TEST(affine_preimages);
DO_TEST(generalized_images);
DO_TEST(generalized_preimages);
DO_TEST(multi_images);
DO_TEST(multi_preimages);
DO_TEST(bounded_images);
DO_TEST(bounded_preimages);
DO_TEST(defaults_representations_and_borrowing);
DO_TEST(nonadjacent_support_and_successive_cuts);
DO_TEST(invalid_arguments);
DO_TEST(integral_endpoint_profiles);
DO_TEST(floating_affine_images);
DO_TEST(receiver_borrowed_image_denominators);
DO_TEST(receiver_borrowed_preimage_denominators);
DO_TEST(borrowed_denominator_entry_guards);
  DO_TEST(inverse_ranges_preserve_open_endpoints_and_borrowed_scalars);
  DO_TEST(inverse_construction_avoids_discarded_coefficient_arithmetic);
  DO_TEST(integral_preimages_check_guards_empty_inputs_and_singular_ranges);
END_MAIN
