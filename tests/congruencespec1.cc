/* Public congruence and congruence-system contracts.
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
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000144
  @verifies PPL-SPEC-000151
  @verifies PPL-SPEC-000152
  @verifies PPL-SPEC-000153
  @verifies PPL-SPEC-000157
*/
using Terms = std::vector<int>;
/*!
  @verifies PPL-SPEC-000152
*/
using Point = std::vector<mpq_class>;
/* @verifies PPL-SPEC-000141
   @verifies PPL-SPEC-000142
   @verifies PPL-SPEC-000143
   @verifies PPL-SPEC-000144
   @verifies PPL-SPEC-000145
   @verifies PPL-SPEC-000146
   @verifies PPL-SPEC-000147
   @verifies PPL-SPEC-000148
   @verifies PPL-SPEC-000149
   @verifies PPL-SPEC-000150
   @verifies PPL-SPEC-000151
   @verifies PPL-SPEC-000152
   @verifies PPL-SPEC-000153
   @verifies PPL-SPEC-000154
   @verifies PPL-SPEC-000155
   @verifies PPL-SPEC-000156
   @verifies PPL-SPEC-000157
   @verifies PPL-SPEC-000158
   @verifies PPL-SPEC-000159
   @verifies PPL-SPEC-000160 */
const Representation representations[] = {DENSE, SPARSE};

/*!
  @verifies PPL-SPEC-000144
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
  @verifies PPL-SPEC-000144
  @verifies PPL-SPEC-000152
*/
Linear_Expression
expression(const Terms& terms, Representation r = SPARSE) {
  Linear_Expression e(r);
  e.set_space_dimension(terms.size() - 1);
  e.set_inhomogeneous_term(Coefficient(terms[0]));
  for (dimension_type i = 1; i < terms.size(); ++i) {
    e.set_coefficient(Variable(i - 1), Coefficient(terms[i]));
  }
  return e;
}

/*!
  @verifies PPL-SPEC-000151
  @verifies PPL-SPEC-000152
  @verifies PPL-SPEC-000153
  @verifies PPL-SPEC-000157
*/
Congruence
congruence(const Terms& terms, int modulus, Representation r = SPARSE) {
  Congruence result =
    Congruence::create(expression(terms, r), Coefficient(0), r);
  result.set_modulus(Coefficient(modulus));
  return result;
}

/*!
  @verifies PPL-SPEC-000151
  @verifies PPL-SPEC-000152
*/
bool
truth(mpq_class value, int modulus) {
  if (modulus == 0) {
    return value == 0;
  }
  value /= modulus;
  value.canonicalize();
  return value.get_den() == 1;
}

/*!
  @verifies PPL-SPEC-000152
*/
mpq_class
evaluate(const Terms& terms, const Point& point) {
  mpq_class value(terms[0]);
  for (dimension_type i = 1; i < terms.size(); ++i) {
    value += mpq_class(terms[i]) * point[i - 1];
  }
  return value;
}

/*!
  @verifies PPL-SPEC-000152
*/
bool
satisfied(const Congruence& cg, const Point& point) {
  mpq_class value(integer_value(cg.inhomogeneous_term()));
  for (dimension_type i = 0; i < cg.space_dimension(); ++i) {
    value += mpq_class(integer_value(cg.coefficient(Variable(i)))) * point[i];
  }
  const mpz_class modulus(integer_value(cg.modulus()));
  if (modulus == 0) {
    return value == 0;
  }
  value /= mpq_class(modulus);
  value.canonicalize();
  return value.get_den() == 1;
}

/*!
  @verifies PPL-SPEC-000153
  @verifies PPL-SPEC-000154
  @verifies PPL-SPEC-000155
  @verifies PPL-SPEC-000156
  @verifies PPL-SPEC-000157
  @verifies PPL-SPEC-000158
  @verifies PPL-SPEC-000159
  @verifies PPL-SPEC-000160
*/
bool
satisfied(const Congruence_System& cgs, const Point& point) {
  for (auto& element : cgs) {
    if (!satisfied(element, point)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000152
*/
Point
sample(dimension_type dimension, unsigned number) {
  const mpq_class values[] = {mpq_class(-2), mpq_class(-1, 2),
                              mpq_class(0),  mpq_class(1, 2),
                              mpq_class(1),  mpq_class(2)};
  Point result(dimension);
  for (dimension_type i = 0; i < dimension; ++i) {
    result[i] = values[number % 6];
    number /= 6;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000144
  @verifies PPL-SPEC-000152
  @verifies PPL-SPEC-000153
*/
bool
matches_fields(const Congruence& actual, const Terms& terms, int modulus) {
  if (actual.space_dimension() + 1 != terms.size() ||
      actual.modulus() != modulus ||
      actual.inhomogeneous_term() != terms[0] || !actual.OK()) {
    return false;
  }
  for (dimension_type i = 1; i < terms.size(); ++i) {
    if (actual.coefficient(Variable(i - 1)) != terms[i]) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000141
  @verifies PPL-SPEC-000142
  @verifies PPL-SPEC-000143
  @verifies PPL-SPEC-000144
  @verifies PPL-SPEC-000147
  @verifies PPL-SPEC-000148
  @verifies PPL-SPEC-000149
  @verifies PPL-SPEC-000150
  @verifies PPL-SPEC-000151
  @verifies PPL-SPEC-000156
  @verifies PPL-SPEC-000158
  @verifies PPL-SPEC-000159
*/
bool
matches_truth(const Congruence& actual, const Terms& terms, int modulus) {
  if (actual.space_dimension() + 1 != terms.size() || !actual.OK()) {
    return false;
  }
  for (unsigned n = 0; n < 600; ++n) {
    const Point point = sample(actual.space_dimension(), n);
    if (satisfied(actual, point) != truth(evaluate(terms, point), modulus)) {
      return false;
    }
  }
  // Deliberately construct fractional solutions and a nearby nonsolution.
  for (dimension_type i = 1; i < terms.size(); ++i) {
    if (terms[i] != 0) {
      Point point(actual.space_dimension(), mpq_class(0));
      for (int multiple : {-2, 0, 1, 3}) {
        mpq_class solution(multiple * modulus - terms[0], terms[i]);
        solution.canonicalize();
        point[i - 1] = solution;
        if (!satisfied(actual, point)) {
          return false;
        }
        point[i - 1] += mpq_class(1, 7);
        if (satisfied(actual, point) !=
            truth(evaluate(terms, point), modulus)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000141 Checks rational congruence meaning and
   equality/proper distinction.
    @verifies PPL-SPEC-000142 Checks default and shared dimension-zero values.
    @verifies PPL-SPEC-000143 Checks create and congruence-construction
   syntax. */
bool
congruence_creation_and_constants() {
  static_assert(Congruence::default_representation == SPARSE);
  if (!Congruence::zero_dim_false().is_inconsistent() ||
      !Congruence::zero_dim_integrality().is_tautological() ||
      Congruence::zero_dim_false().space_dimension() != 0) {
    return false;
  }
  const Variable x(0), z(2);
  for (Representation r : representations) {
    Congruence initial(r);
    if (!matches_fields(initial, Terms{0}, 0) ||
        initial.representation() != r || !initial.is_equality() ||
        initial.is_proper_congruence()) {
      return false;
    }
    const Linear_Expression a = expression(Terms{2, -3, 0, 1}, r);
    const Linear_Expression b = expression(Terms{-1, 0, 2}, r);
    const Congruence forms[] = {Congruence::create(a, b, r),
                                a %= b,
                                Congruence::create(a, Coefficient(1), r),
                                a %= 1,
                                Congruence::create(Coefficient(1), a, r),
                                x %= z};
    const Terms wanted[] = {{3, -3, -2, 1}, {3, -3, -2, 1}, {1, -3, 0, 1},
                            {1, -3, 0, 1},  {1, -3, 0, 1},  {0, 1, 0, -1}};
    for (unsigned i = 0; i < 6; ++i) {
      if (!matches_truth(forms[i], wanted[i], 1) ||
          !forms[i].is_proper_congruence()) {
        return false;
      }
    }
    if (forms[0].representation() != r ||
        forms[1].representation() != SPARSE || a.inhomogeneous_term() != 2 ||
        b.space_dimension() != 2) {
      return false;
    }
    Linear_Expression transferred = expression(Terms{-1, 2, 0, 3}, r);
    Congruence recycled(transferred, transferred.coefficient(x),
                        Recycle_Input());
    if (!matches_fields(recycled, Terms{-1, 2, 0, 3}, 2) ||
        recycled.representation() != r || !transferred.OK()) {
      return false;
    }
    for (int modulus : {0, 2, 3}) {
      for (int constant : {-3, -2, 0, 2, 3}) {
        const Congruence c = congruence(Terms{constant, 0, 0}, modulus, r);
        const bool expected = truth(mpq_class(constant), modulus);
        if (c.is_tautological() != expected ||
            c.is_inconsistent() == expected) {
          return false;
        }
      }
    }
    const Congruence fractional = (2 * x %= 1) / 3;
    if (fractional.is_tautological() || fractional.is_inconsistent() ||
        !satisfied(fractional, Point{mpq_class(1, 2)}) ||
        satisfied(fractional, Point{mpq_class(0)})) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000144 Checks zero-modulus equality conversion and
   inequality rejection.
    @verifies PPL-SPEC-000147 Checks kind/field access, bounds and borrowed
   views. */
bool
equality_conversion_and_public_fields() {
  const Variable x(0), z(2);
  for (Representation r : representations) {
    const Constraint equality = 2 * x - z == 3;
    Congruence from_constraint(equality, r);
    Congruence shortened(equality, dimension_type(1), r);
    if (!matches_truth(from_constraint, Terms{-3, 2, 0, -1}, 0) ||
        !matches_truth(shortened, Terms{-3, 2}, 0) ||
        from_constraint.representation() != r ||
        !from_constraint.is_equality()) {
      return false;
    }
    const Congruence via_zero_modulus = equality / 0;
    if (!matches_truth(via_zero_modulus, Terms{-3, 2, 0, -1}, 0)) {
      return false;
    }
    for (const Constraint& inequality : {x >= 0, x > 0}) {
      try {
        Congruence rejected(inequality, r);
        return false;
      } catch (const std::invalid_argument&) {
      }
    }
    const auto view = from_constraint.expression();
    Linear_Expression copied(view);
    if (copied.space_dimension() != 3 || copied.coefficient(z) != -1 ||
        copied.inhomogeneous_term() != -3) {
      return false;
    }
    for (dimension_type index : {dimension_type(3), dimension_type(7)}) {
      try {
        (void)from_constraint.coefficient(Variable(index));
        return false;
      } catch (const std::invalid_argument&) {
      }
    }
    const Coefficient modulus_copy(from_constraint.modulus());
    from_constraint.set_modulus(Coefficient(5));
    from_constraint.set_space_dimension(1);
    if (modulus_copy != 0 || copied.space_dimension() != 3 ||
        copied.coefficient(z) != -1) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000145 Checks independent owning values, assignment,
   swaps and conversions.
    @verifies PPL-SPEC-000146 Checks exact dimension and coefficient
   transformations. */
bool
congruence_values_and_coordinate_transformations() {
  const Terms terms{-2, 2, 0, -3, 1, 0};
  for (int modulus : {0, 4}) {
    for (Representation r : representations) {
      for (Representation s : representations) {
        Congruence source = congruence(terms, modulus, r), copied(source),
                   changed(source, s), target;
        if (!matches_fields(copied, terms, modulus) ||
            copied.representation() != r ||
            !matches_fields(changed, terms, modulus) ||
            changed.representation() != s || &(target = source) != &target) {
          return false;
        }
        Congruence& alias = target;
        if (&(target = alias) != &target ||
            !matches_fields(target, terms, modulus)) {
          return false;
        }
        Congruence moved(std::move(source));
        if (!matches_fields(moved, terms, modulus) ||
            !matches_fields(source, terms, modulus) ||
            &(target = std::move(source)) != &target) {
          return false;
        }
        source.set_representation(s);
        source.set_representation(s);
        if (!matches_fields(source, terms, modulus) ||
            source.representation() != s) {
          return false;
        }
        Congruence shrunk(source, dimension_type(2)),
          extended(source, dimension_type(7), r);
        if (!matches_fields(shrunk, Terms{-2, 2, 0}, modulus) ||
            !matches_fields(extended, Terms{-2, 2, 0, -3, 1, 0, 0, 0},
                            modulus)) {
          return false;
        }
        source.set_space_dimension(2);
        source.set_space_dimension(5);
        if (!matches_fields(source, Terms{-2, 2, 0, 0, 0, 0}, modulus)) {
          return false;
        }
        source = copied;
        source.swap_space_dimensions(Variable(0), Variable(3));
        if (!matches_fields(source, Terms{-2, 1, 0, -3, 2, 0}, modulus)) {
          return false;
        }
        source = copied;
        source.permute_space_dimensions(
          {Variable(0), Variable(2), Variable(3)});
        if (!matches_fields(source, Terms{-2, 1, 0, 2, -3, 0}, modulus)) {
          return false;
        }
        source.permute_space_dimensions({});
        source.permute_space_dimensions({Variable(1)});
        for (dimension_type insertion :
             {dimension_type(0), dimension_type(2), dimension_type(5)}) {
          source = copied;
          source.shift_space_dimensions(Variable(insertion), 2);
          Terms shifted = terms;
          shifted.insert(shifted.begin() + insertion + 1, 2, 0);
          if (!matches_fields(source, shifted, modulus)) {
            return false;
          }
        }
        std::unique_ptr<Congruence> survivor;
        {
          Congruence owner(copied);
          survivor.reset(new Congruence(owner));
        }
        source = copied;
        source.m_swap(target);
        swap(source, target);
        source.m_swap(source);
        swap(source, source);
        if (!matches_fields(source, terms, modulus) ||
            !matches_fields(*survivor, terms, modulus)) {
          return false;
        }
      }
    }
  }
  return Congruence::max_space_dimension() ==
         Linear_Expression::max_space_dimension();
}

/*! @verifies PPL-SPEC-000148 Checks modulus operations and scalar alias entry
   values.
    @verifies PPL-SPEC-000149 Checks common scaling, including borrowed
   modulus. */
bool
modulus_updates_aliases_and_scaling() {
  const Terms terms{2, -3, 0, 4};
  for (Representation r : representations) {
    Congruence source = congruence(terms, 2, r);
    for (int factor : {-3, -1, 0, 1, 3}) {
      Congruence update(source);
      if (&(update /= Coefficient(factor)) != &update ||
          !matches_fields(update, terms,
                          2 * (factor < 0 ? -factor : factor)) ||
          !matches_fields(source / Coefficient(factor), terms,
                          2 * (factor < 0 ? -factor : factor)) ||
          !matches_fields(source, terms, 2)) {
        return false;
      }
    }
    Congruence update(source);
    update /= update.modulus();
    if (!matches_fields(update, terms, 4)) {
      return false;
    }
    update /= update.coefficient(Variable(0));
    if (!matches_fields(update, terms, 12)) {
      return false;
    }
    update.set_modulus(update.inhomogeneous_term());
    if (!matches_fields(update, terms, 2)) {
      return false;
    }
    update.set_modulus(update.modulus());
    update.set_modulus(Coefficient(0));
    update /= Coefficient(-3);
    if (!matches_fields(update, terms, 0)) {
      return false;
    }
    for (int factor : {0, 1, 3}) {
      update = source;
      update.scale(Coefficient(factor));
      Terms expected = terms;
      for (int& term : expected) {
        term *= factor;
      }
      if (!matches_fields(update, expected, 2 * factor)) {
        return false;
      }
      if (factor != 0 && !matches_truth(update, terms, 2)) {
        return false;
      }
      if (factor == 0 && !update.is_tautological()) {
        return false;
      }
    }
    update = source;
    update.scale(update.modulus());
    if (!matches_fields(update, Terms{4, -6, 0, 8}, 4) ||
        !matches_truth(update, terms, 2)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000150 Checks independent residue/GCD normalization and
   relation preservation.
    @verifies PPL-SPEC-000151 Checks equivalent scales, signs, residues and
   changed periodic spacings. */
bool
congruence_normalization_and_equivalence() {
  for (Representation r : representations) {
    Congruence c = congruence(Terms{-8, 0, -4, 2, 0}, 6, r);
    c.sign_normalize();
    if (!matches_fields(c, Terms{8, 0, 4, -2, 0}, 6)) {
      return false;
    }
    c.normalize();
    c.normalize();
    if (!matches_fields(c, Terms{2, 0, 4, -2, 0}, 6)) {
      return false;
    }
    c.strong_normalize();
    c.strong_normalize();
    if (!matches_fields(c, Terms{1, 0, 2, -1, 0}, 3) ||
        !matches_truth(c, Terms{-8, 0, -4, 2, 0}, 6)) {
      return false;
    }
    Congruence equality = congruence(Terms{-6, -4, 2}, 0, r);
    equality.strong_normalize();
    if (!matches_fields(equality, Terms{3, 2, -1}, 0)) {
      return false;
    }
    Congruence zero = congruence(Terms{0, 0, 0}, 4, r);
    zero.strong_normalize();
    if (!matches_fields(zero, Terms{0, 0, 0}, 1)) {
      return false;
    }
    const Congruence a = congruence(Terms{1, 2, -1}, 3, r);
    const Congruence scaled = congruence(Terms{2, 4, -2}, 6, r);
    const Congruence opposite = congruence(Terms{-1, -2, 1}, 3, r);
    const Congruence residue = congruence(Terms{7, 2, -1}, 3, r);
    const Congruence different = congruence(Terms{1, 2, -1}, 4, r);
    const Congruence dimensioned(a, dimension_type(3));
    if (!(a == scaled) || !(a == opposite) || !(a == residue) ||
        a == different || a == dimensioned || a != scaled) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000152 Checks rational affine substitution against
 * independent substituted points. */
bool
rational_affine_preimages() {
  const Terms original{2, -3, 0, 1};
  const Terms replacement{-1, 2, 1};
  for (Representation r : representations) {
    for (int modulus : {0, 3}) {
      Congruence c = congruence(original, modulus, r);
      const Linear_Expression e = expression(replacement, r);
      c.affine_preimage(Variable(0), e, Coefficient(2));
      for (unsigned n = 0; n < 300; ++n) {
        const Point point = sample(3, n);
        Point substituted = point;
        substituted[0] = evaluate(replacement, point) / 2;
        if (satisfied(c, point) !=
            truth(evaluate(original, substituted), modulus)) {
          return false;
        }
      }
      if (e.inhomogeneous_term() != -1 || c.space_dimension() != 3 ||
          c.representation() != r) {
        return false;
      }
      Congruence absent = congruence(original, modulus, r);
      absent.affine_preimage(Variable(1), e, Coefficient(2));
      if (!matches_fields(absent, original, modulus)) {
        return false;
      }
    }
  }
  Congruence borrowed = congruence(Terms{1, 2}, 3);
  const Linear_Expression constant(Coefficient(1));
  borrowed.affine_preimage(Variable(0), constant, borrowed.modulus());
  return matches_fields(borrowed, Terms{5, 0}, 9);
}

/*!
  @verifies PPL-SPEC-000153
  @verifies PPL-SPEC-000154
  @verifies PPL-SPEC-000155
  @verifies PPL-SPEC-000156
  @verifies PPL-SPEC-000157
  @verifies PPL-SPEC-000158
  @verifies PPL-SPEC-000159
  @verifies PPL-SPEC-000160
*/
Congruence_System
sample_system(Representation r) {
  const Variable x(0), z(2);
  Congruence_System result(r);
  result.insert((2 * x %= 1) / 3);
  result.insert((z - x %= 0) / 2);
  return result;
}

/*!
  @verifies PPL-SPEC-000153
  @verifies PPL-SPEC-000154
  @verifies PPL-SPEC-000155
  @verifies PPL-SPEC-000156
  @verifies PPL-SPEC-000157
  @verifies PPL-SPEC-000158
  @verifies PPL-SPEC-000159
  @verifies PPL-SPEC-000160
*/
bool
system_matches(const Congruence_System& cgs, dimension_type dimension) {
  if (cgs.space_dimension() != dimension || !cgs.OK()) {
    return false;
  }
  for (unsigned n = 0; n < 500; ++n) {
    const Point point = sample(dimension, n);
    if (satisfied(cgs, point) !=
        (truth(2 * point[0] - 1, 3) && truth(point[2] - point[0], 2))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000156 Checks conjunction construction, equality
   extraction and shared contradiction.
    @verifies PPL-SPEC-000158 Checks insertion, aliasing, recycling,
   dimensions and coordinate transformations.
    @verifies PPL-SPEC-000159 Checks retained row-kind counts and filtered
   emptiness. */
bool
congruence_system_construction_and_insertion() {
  static_assert(Congruence_System::default_representation == SPARSE);
  const Variable x(0), z(2);
  if (Congruence_System::zero_dim_empty().empty() ||
      satisfied(Congruence_System::zero_dim_empty(), Point())) {
    return false;
  }
  for (Representation r : representations) {
    Congruence_System empty(dimension_type(4), r);
    if (!empty.empty() || empty.space_dimension() != 4 ||
        empty.representation() != r) {
      return false;
    }
    Constraint_System constraints;
    constraints.insert(x == 1);
    constraints.insert(z >= x);
    Congruence_System extracted(constraints, r);
    if (extracted.space_dimension() != 3 ||
        !extracted.has_linear_equalities() ||
        extracted.num_equalities() != 1 ||
        extracted.num_proper_congruences() != 0) {
      return false;
    }
    for (unsigned n = 0; n < 300; ++n) {
      const Point point = sample(3, n);
      if (satisfied(extracted, point) != (point[0] == 1)) {
        return false;
      }
    }
    try {
      Congruence_System rejected(x >= 0, r);
      return false;
    } catch (const std::invalid_argument&) {
    }
    Congruence_System cgs = sample_system(r);
    cgs.insert(*cgs.begin());
    const Congruence_System& alias = cgs;
    cgs.insert(alias);
    if (!system_matches(cgs, 3)) {
      return false;
    }
    Congruence_System recycled = sample_system(r);
    cgs.insert(std::move(recycled));
    if (!system_matches(cgs, 3) || !recycled.empty() ||
        recycled.space_dimension() != 0) {
      return false;
    }
    Congruence row = (x %= 0) / 2;
    Congruence_System row_target(r);
    row_target.insert(std::move(row));
    if (row_target.empty()) {
      return false;
    }
    cgs.clear();
    if (!cgs.empty() || cgs.space_dimension() != 0 ||
        cgs.representation() != r) {
      return false;
    }
    cgs.insert(Congruence());
    cgs.insert(Congruence::zero_dim_integrality());
    if (!cgs.empty() || cgs.num_equalities() != 1 ||
        cgs.num_proper_congruences() != 1 || !cgs.has_linear_equalities()) {
      return false;
    }
    Congruence_System dimensioned((x + z %= 1) / 2, r);
    dimensioned.set_space_dimension(1);
    if (!matches_truth(*dimensioned.begin(), Terms{-1, 1}, 2)) {
      return false;
    }
    dimensioned.set_space_dimension(3);
    dimensioned.swap_space_dimensions(x, z);
    dimensioned.permute_space_dimensions({x, z});
    if (!matches_truth(*dimensioned.begin(), Terms{-1, 1, 0, 0}, 2)) {
      return false;
    }
  }
  return Congruence_System::max_space_dimension() ==
         Congruence::max_space_dimension();
}

/*! @verifies PPL-SPEC-000157 Checks independent system values and ordered
   descriptor comparison.
    @verifies PPL-SPEC-000159 Checks forward iterator copy and entry-position
   semantics. */
bool
congruence_system_values_and_iterators() {
  for (Representation r : representations) {
    for (Representation s : representations) {
      Congruence_System source = sample_system(r), copied(source),
                        changed(source, s), assigned;
      if (!system_matches(copied, 3) || !system_matches(changed, 3) ||
          copied.representation() != r || changed.representation() != s ||
          !source.is_equal_to(changed) || !(source == changed) ||
          &(assigned = source) != &assigned) {
        return false;
      }
      Congruence_System& alias = assigned;
      if (&(assigned = alias) != &assigned) {
        return false;
      }
      Congruence_System moved(std::move(source));
      if (!system_matches(moved, 3) || !system_matches(source, 3) ||
          &(assigned = std::move(source)) != &assigned) {
        return false;
      }
      source.set_representation(s);
      source.set_representation(s);
      if (!system_matches(source, 3) || source.representation() != s) {
        return false;
      }
      auto first = source.begin(), copy(first);
      Congruence_System::const_iterator empty, empty_copy(empty);
      if (&(empty_copy = first) != &empty_copy || empty_copy != first ||
          &*first != first.operator->()) {
        return false;
      }
      auto old = first++;
      if (old != copy || first == old || &++old != &old || old != first) {
        return false;
      }
      for (auto& element : source) {
        if (element.space_dimension() != 3 || element.representation() != s ||
            element.is_tautological()) {
          return false;
        }
      }
      std::unique_ptr<Congruence_System> survivor;
      {
        Congruence_System owner(source);
        survivor.reset(new Congruence_System(owner));
      }
      source.clear();
      source.m_swap(copied);
      swap(source, copied);
      source.m_swap(source);
      swap(source, source);
      if (!source.empty() || !system_matches(copied, 3) ||
          !system_matches(*survivor, 3)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Scoped capture for no-argument serialization checks.
  @verifies PPL-SPEC-000153
  @verifies PPL-SPEC-000160
*/
class Error_Output {
public:
  /*!
    \brief Scoped capture for no-argument serialization checks.
    \param sink Stream receiving the controlled output.
    @verifies PPL-SPEC-000153
    @verifies PPL-SPEC-000160
  */
  explicit Error_Output(std::ostream& sink)
    : saved(std::cerr.rdbuf(sink.rdbuf())) {
  }

  /*!
    \brief Scoped capture for no-argument serialization checks.
    @verifies PPL-SPEC-000153
    @verifies PPL-SPEC-000160
  */
  ~Error_Output() {
    std::cerr.rdbuf(saved);
  }

private:
  std::streambuf* saved;
};

/*! @verifies PPL-SPEC-000153 Checks complete congruence reload and malformed
   token failure.
    @verifies PPL-SPEC-000160 Checks complete system reload and encoded
   storage choice. */
bool
reloadable_congruences_and_systems() {
  for (Representation r : representations) {
    for (Representation s : representations) {
      for (int modulus : {0, 3}) {
        const Congruence original =
          congruence(Terms{2, -3, 0, 1, 0}, modulus, r);
        std::ostringstream output, error;
        original.ascii_dump(output);
        {
          Error_Output redirect(error);
          original.ascii_dump();
        }
        if (error.str() != output.str()) {
          return false;
        }
        Congruence loaded(s);
        std::istringstream input(output.str() + " trailing");
        std::string trailing;
        if (!loaded.ascii_load(input) ||
            !matches_fields(loaded, Terms{2, -3, 0, 1, 0}, modulus) ||
            loaded.representation() != s || !(input >> trailing) ||
            trailing != "trailing") {
          return false;
        }
      }
      for (bool populated : {false, true}) {
        Congruence_System original(dimension_type(4), r);
        if (populated) {
          original = sample_system(r);
        }
        std::ostringstream output, error;
        original.ascii_dump(output);
        {
          Error_Output redirect(error);
          original.ascii_dump();
        }
        if (output.str() != error.str()) {
          return false;
        }
        Congruence_System loaded(s);
        std::istringstream input(output.str());
        if (!loaded.ascii_load(input) || loaded.representation() != r ||
            loaded.space_dimension() != original.space_dimension()) {
          return false;
        }
        if (populated ? !system_matches(loaded, 3) : !loaded.empty()) {
          return false;
        }
      }
    }
  }
  for (const char* invalid :
       {"", "size", "size 2 0", "size 1 0 wrong 1", "size 1 0 m bad"}) {
    Congruence target;
    std::istringstream input(invalid);
    if (target.ascii_load(input)) {
      return false;
    }
    std::istringstream good("size 2 -1 2 m 3");
    if (!target.ascii_load(good) ||
        !matches_fields(target, Terms{-1, 2}, 3)) {
      return false;
    }
  }
  for (const char* invalid : {"", "bad", "1 wrong", "0 x", "0 x 0 bad"}) {
    Congruence_System target;
    std::istringstream input(invalid);
    if (target.ascii_load(input)) {
      return false;
    }
    const Congruence_System original = sample_system(SPARSE);
    std::ostringstream output;
    original.ascii_dump(output);
    std::istringstream good(output.str());
    if (!target.ascii_load(good) || !system_matches(target, 3)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000153 Checks expression rejection before modulus
    parsing and complete replacement after early and later failures. */
bool
failed_expression_stops_congruence_reload() {
  for (Representation r : representations) {
    for (const char* prefix : {"nonsense", "size 0"}) {
      Congruence target = congruence(Terms{-1, 2}, 3, r);
      std::istringstream input(std::string(prefix) + " m 2 trailing");
      if (target.ascii_load(input)) {
        return false;
      }
      std::string marker, modulus, trailing;
      if (!(input >> marker >> modulus >> trailing) || marker != "m" ||
          modulus != "2" || trailing != "trailing") {
        return false;
      }
      std::istringstream good("size 2 -1 2 m 3");
      if (!target.ascii_load(good) || target.representation() != r ||
          !matches_fields(target, Terms{-1, 2}, 3)) {
        return false;
      }
    }
    for (const char* invalid : {"size 2 bad 2 m 3", "size 2 -1 2 m bad"}) {
      Congruence target(r);
      std::istringstream input(invalid);
      if (target.ascii_load(input)) {
        return false;
      }
      // Failure can leave partial fields. Inspect only after full
      // replacement.
      std::istringstream good("size 2 -1 2 m 3");
      if (!target.ascii_load(good) || target.representation() != r ||
          !matches_fields(target, Terms{-1, 2}, 3)) {
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000154 */
void
indexed_formatter(std::ostream& stream, Variable v) {
  stream << 'v' << v.id();
}

/*!
  \brief Scoped variable formatter for readable descriptor output checks.
  @verifies PPL-SPEC-000154
*/
class Coordinate_Formatter {
public:
  /*!
    \brief Scoped variable formatter for readable descriptor output checks.
    @verifies PPL-SPEC-000154
  */
  Coordinate_Formatter() : saved(Variable::get_output_function()) {
    Variable::set_output_function(indexed_formatter);
  }

  /*!
    \brief Scoped variable formatter for readable descriptor output checks.
    @verifies PPL-SPEC-000154
  */
  ~Coordinate_Formatter() {
    Variable::set_output_function(saved);
  }

private:
  Variable::output_function_type* saved;
};

/*! @verifies PPL-SPEC-000154 Checks literal modular output and filtered
   system display.
    @verifies PPL-SPEC-000155 Checks invariants, accounting and source
   preservation. */
bool
congruence_output_and_diagnostics() {
  Coordinate_Formatter names;
  for (Representation r : representations) {
    for (int modulus : {0, 3}) {
      const Congruence c = congruence(Terms{-2, 1, 0, -2}, modulus, r);
      std::ostringstream output, error;
      const std::string expected =
        modulus == 0 ? "v0 - 2*v2 = 2" : "v0 - 2*v2 = 2 (mod 3)";
      if (&IO_Operators::operator<<(output, c) != &output ||
          output.str() != expected) {
        return false;
      }
      {
        Error_Output redirect(error);
        c.print();
      }
      if (error.str() != expected || !c.OK() ||
          c.total_memory_in_bytes() !=
            sizeof(c) + c.external_memory_in_bytes()) {
        return false;
      }
      Congruence_System system(r);
      std::ostringstream empty;
      if (&IO_Operators::operator<<(empty, system) != &empty ||
          empty.str() != "true") {
        return false;
      }
      system = sample_system(r);
      std::ostringstream displayed, wanted, system_error;
      bool first = true;
      for (auto& element : system) {
        Congruence copy(element);
        copy.strong_normalize();
        if (!first) {
          wanted << ", ";
        }
        first = false;
        IO_Operators::operator<<(wanted, copy);
      }
      IO_Operators::operator<<(displayed, system);
      {
        Error_Output redirect(system_error);
        system.print();
      }
      if (displayed.str() != wanted.str() ||
          system_error.str() != wanted.str() || !system_matches(system, 3) ||
          !system.OK() ||
          system.total_memory_in_bytes() !=
            sizeof(system) + system.external_memory_in_bytes()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000144 Checks explicitly selected moduli, rational
    divisibility, source fields, borrowed positive inputs and inequality
   rejection. */
bool
equality_conversion_with_explicit_modulus() {
  for (Representation storage : representations) {
    for (const Terms& terms :
         {Terms{0, 1}, Terms{-3, 2, 0, -1}, Terms{1, 0, 0}}) {
      const Constraint source(expression(terms, storage) == 0, storage);
      Terms stored(source.space_dimension() + 1);
      stored[0] = int(integer_value(source.inhomogeneous_term()).get_si());
      for (dimension_type i = 0; i < source.space_dimension(); ++i) {
        stored[i + 1] =
          int(integer_value(source.coefficient(Variable(i))).get_si());
      }
      const auto source_unchanged = [&] {
        if (!source.OK() || source.representation() != storage ||
            source.space_dimension() + 1 != stored.size() ||
            source.inhomogeneous_term() != stored[0] ||
            !source.is_equality()) {
          return false;
        }
        for (dimension_type i = 0; i < source.space_dimension(); ++i) {
          if (source.coefficient(Variable(i)) != stored[i + 1]) {
            return false;
          }
        }
        return true;
      };
      for (int modulus : {0, 1, 2, 5}) {
        const Coefficient selected(modulus);
        const Congruence actual = source / selected;
        if (!matches_fields(actual, stored, modulus) ||
            !matches_truth(actual, stored, modulus) ||
            actual.representation() != Congruence::default_representation ||
            selected != modulus || !source_unchanged()) {
          return false;
        }
      }
      for (dimension_type i = 0; i < source.space_dimension(); ++i) {
        if (stored[i + 1] > 0) {
          const Congruence actual = source / source.coefficient(Variable(i));
          if (!matches_fields(actual, stored, stored[i + 1]) ||
              !matches_truth(actual, stored, stored[i + 1]) ||
              !source_unchanged()) {
            return false;
          }
          break;
        }
      }
#ifdef PPL_GMP_INTEGERS
      Coefficient large(1);
      large <<= 137;
      const Congruence actual = source / large;
      if (!actual.OK() || actual.modulus() != large ||
          actual.space_dimension() != source.space_dimension() ||
          actual.inhomogeneous_term() != source.inhomogeneous_term() ||
          !source_unchanged()) {
        return false;
      }
      for (dimension_type i = 0; i < source.space_dimension(); ++i) {
        if (actual.coefficient(Variable(i)) !=
            source.coefficient(Variable(i))) {
          return false;
        }
      }
#endif
    }
    const Variable x(0);
    for (const Constraint& row : {x >= 0, x > 0}) {
      const Constraint source(row, storage);
      const Coefficient constant(source.inhomogeneous_term());
      const Coefficient coefficient(source.coefficient(x));
      for (int modulus : {0, 2}) {
        bool rejected = false;
        try {
          (void)(source / Coefficient(modulus));
        } catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (!rejected || !source.OK() || source.representation() != storage ||
            source.space_dimension() != 1 ||
            source.inhomogeneous_term() != constant ||
            source.coefficient(x) != coefficient) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000151
*/
bool
congruence_fields_unchanged(const Congruence& value,
                            const Congruence& saved) {
  if (value.space_dimension() != saved.space_dimension() ||
      value.representation() != saved.representation() ||
      value.modulus() != saved.modulus() ||
      value.inhomogeneous_term() != saved.inhomogeneous_term()) {
    return false;
  }
  for (dimension_type i = 0; i != value.space_dimension(); ++i) {
    if (value.coefficient(Variable(i)) != saved.coefficient(Variable(i))) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000151
*/
bool
congruence_comparison_pair(const Congruence& left, const Congruence& right,
                           bool expected) {
  const Congruence saved_left(left), saved_right(right);
  return (left == right) == expected && (right == left) == expected &&
         (left != right) != expected &&
         congruence_fields_unchanged(left, saved_left) &&
         congruence_fields_unchanged(right, saved_right);
}

/*! @verifies PPL-SPEC-000151 Checks constant rational truth across zero and
    positive moduli, residues, dimensions and storage without changing
   sources. */
bool
constant_congruence_equivalence_uses_truth() {
  const std::vector<std::pair<int, int>> models{
    {0, 0}, {1, 0}, {-1, 0}, {0, 2}, {2, 2}, {1, 2}, {-1, 3}, {3, 3}};
  for (Representation storage : representations) {
    for (dimension_type dimension : {dimension_type(0), dimension_type(2)}) {
      for (const auto& left_model : models) {
        Terms left_terms(dimension + 1, 0);
        left_terms[0] = left_model.first;
        const Congruence left =
          congruence(left_terms, left_model.second, storage);
        for (const auto& right_model : models) {
          Terms right_terms(dimension + 1, 0);
          right_terms[0] = right_model.first;
          const Congruence right =
            congruence(right_terms, right_model.second,
                       storage == DENSE ? SPARSE : DENSE);
          const bool expected =
            truth(mpq_class(left_model.first), left_model.second) ==
            truth(mpq_class(right_model.first), right_model.second);
          if (!congruence_comparison_pair(left, right, expected)) {
            return false;
          }
        }
        const Congruence larger(left, dimension + 1);
        if (!congruence_comparison_pair(left, larger, false)) {
          return false;
        }
        if (dimension != 0) {
          Terms nonconstant(dimension + 1, 0);
          nonconstant[1] = 1;
          if (!congruence_comparison_pair(
                left, congruence(nonconstant, 2, storage), false)) {
            return false;
          }
        }
      }
    }
  }
  for (Representation storage : representations) {
    const Congruence first = congruence(Terms{1, 2, 0}, 3, storage);
    const Congruence scaled = congruence(Terms{2, 4, 0}, 6, storage);
    const Congruence opposite = congruence(Terms{-1, -2, 0}, 3, storage);
    const Congruence different = congruence(Terms{1, 2, 0}, 2, storage);
    if (!congruence_comparison_pair(first, scaled, true) ||
        !congruence_comparison_pair(first, opposite, true) ||
        !congruence_comparison_pair(first, different, false)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000157 Checks ambient dimensions even without rows,
    semantic row pairs, retained row counts and ordered descriptor equality.
 */
bool
congruence_system_identity_retains_dimension() {
  const Variable x(0), y(1);
  for (Representation storage : representations) {
    const Representation other = storage == DENSE ? SPARSE : DENSE;
    for (dimension_type dimension : {dimension_type(0), dimension_type(2)}) {
      const Congruence_System first(dimension, storage),
        same(dimension, other);
      const Congruence_System larger(dimension + 1, other);
      if (first != same || same != first || !first.is_equal_to(same) ||
          first == larger || larger == first || first.is_equal_to(larger) ||
          first.space_dimension() != dimension ||
          first.representation() != storage) {
        return false;
      }
    }
    Congruence_System first(dimension_type(2), storage);
    Congruence_System same(dimension_type(2), other);
    first.insert(congruence(Terms{0, 0, 0}, 0, storage));
    same.insert(congruence(Terms{2, 0, 0}, 2, other));
    if (first != same || !first.is_equal_to(same)) {
      return false;
    }
    const Congruence_System empty(dimension_type(2), other);
    if (first == empty || empty == first) {
      return false;
    }
    first.clear();
    same.clear();
    first.insert((x %= 0) / 2);
    first.insert((y %= 0) / 3);
    same.insert((y %= 0) / 3);
    same.insert((x %= 0) / 2);
    const Congruence_System saved_first(first), saved_same(same);
    if (first == same || same == first || !first.is_equal_to(saved_first) ||
        !same.is_equal_to(saved_same) || first.representation() != storage ||
        same.representation() != other) {
      return false;
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-000153 */
bool congruence_reload_rejects_negative_moduli() {
  const Variable x(0);
  for (Representation source : {DENSE, SPARSE})
    for (Representation target : {DENSE, SPARSE}) {
      const Linear_Expression expression(x, source);
      std::ostringstream prefix;
      expression.ascii_dump(prefix);
      const Congruence equality((x %= 1) / 0, source);
      std::ostringstream valid;
      equality.ascii_dump(valid);
      const std::vector<std::string> bad = {
        prefix.str(), prefix.str() + " m", prefix.str() + " m -1 END",
        prefix.str() + " m -3 END", prefix.str() + " m -127 END"};
      for (const auto& record : bad) {
        Congruence value(target);
        std::istringstream invalid(record);
        if (value.ascii_load(invalid)) return false;
        std::istringstream replacement(valid.str() + " END");
        std::string suffix;
        if (!value.ascii_load(replacement) || !value.OK()
            || value.representation() != target || value != equality
            || value.modulus() != 0 || !(replacement >> suffix)
            || suffix != "END") return false;
      }
    }
  return true;
}


/*! @verifies PPL-SPEC-000160 */
bool
congruence_system_reload_checks_dimension_limits() {
  const dimension_type maximum = Congruence_System::max_space_dimension();
  if (maximum >= not_a_dimension()) {
    return false;
  }
  for (Representation source : {DENSE, SPARSE}) {
    const Congruence_System empty(source);
    std::ostringstream header;
    empty.ascii_dump(header);
    const std::string framed = header.str();
    const auto first = framed.find(" x ") + 3;
    const auto last = framed.find_first_not_of("0123456789", first);
    Congruence_System original(source);
    original.insert(Congruence((Variable(0) %= 1) / 2, source));
    std::ostringstream valid;
    original.ascii_dump(valid);
    std::string wrong_dimension = valid.str();
    const auto dimension_field = wrong_dimension.find(" x ") + 3;
    wrong_dimension.replace(dimension_field, 1, "2");
    const std::vector<std::string> malformed = {
      "1", "1 x 1 " + std::string(source == DENSE ? "DENSE" : "SPARSE"),
      wrong_dimension};
    for (Representation target : {DENSE, SPARSE}) {
      for (const std::string& record : malformed) {
        Congruence_System value(target);
        std::istringstream input(record);
        if (value.ascii_load(input)) {
          return false;
        }
        std::istringstream replacement(valid.str());
        if (!value.ascii_load(replacement) || !value.OK()) {
          return false;
        }
        std::ostringstream restored;
        value.ascii_dump(restored);
        if (restored.str() != valid.str()) {
          return false;
        }
      }
      for (dimension_type dimension : {dimension_type(0), dimension_type(1),
                                      dimension_type(3), maximum, maximum + 1,
                                      not_a_dimension()}) {
        std::string record = framed;
        record.replace(first, last - first, std::to_string(dimension));
        Congruence_System value(target);
        std::istringstream input(record + " END");
        const bool loaded = value.ascii_load(input);
        if (loaded != (dimension <= maximum)) {
          return false;
        }
        std::string suffix;
        if (loaded && (!value.OK() || value.space_dimension() != dimension
                       || value.representation() != source
                       || !(input >> suffix) || suffix != "END")) {
          return false;
        }
        std::istringstream replacement(valid.str() + " END");
        if (!value.ascii_load(replacement) || !value.OK()
            || value.representation() != source
            || !(replacement >> suffix) || suffix != "END") {
          return false;
        }
        std::ostringstream restored;
        value.ascii_dump(restored);
        if (restored.str() != valid.str()) {
          return false;
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(congruence_creation_and_constants);
DO_TEST(equality_conversion_and_public_fields);
DO_TEST(congruence_values_and_coordinate_transformations);
DO_TEST(modulus_updates_aliases_and_scaling);
DO_TEST(congruence_normalization_and_equivalence);
DO_TEST(rational_affine_preimages);
DO_TEST(congruence_system_construction_and_insertion);
DO_TEST(congruence_system_values_and_iterators);
DO_TEST(reloadable_congruences_and_systems);
DO_TEST(congruence_output_and_diagnostics);
DO_TEST(failed_expression_stops_congruence_reload);
DO_TEST(equality_conversion_with_explicit_modulus);
DO_TEST(constant_congruence_equivalence_uses_truth);
DO_TEST(congruence_system_identity_retains_dimension);
  DO_TEST(congruence_reload_rejects_negative_moduli);
DO_TEST(congruence_system_reload_checks_dimension_limits);
END_MAIN
