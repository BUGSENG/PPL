/* Cross-domain affine admission and supported descriptor aliases.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <sstream>
#include <typeinfo>

namespace {

/* @verifies PPL-SPEC-000951
@verifies PPL-SPEC-001056
@verifies PPL-SPEC-001146
@verifies PPL-SPEC-001241
@verifies PPL-SPEC-001316 */
const Variable x(0);
/* @verifies PPL-SPEC-000951
@verifies PPL-SPEC-001056
@verifies PPL-SPEC-001146
@verifies PPL-SPEC-001241
@verifies PPL-SPEC-001316 */
const Variable y(1);
/* @verifies PPL-SPEC-000951
@verifies PPL-SPEC-001056
@verifies PPL-SPEC-001146
@verifies PPL-SPEC-001241
@verifies PPL-SPEC-001316 */
const Variable outside(2);

/* @verifies PPL-SPEC-000951
   @verifies PPL-SPEC-001056
   @verifies PPL-SPEC-001146
   @verifies PPL-SPEC-001241
   @verifies PPL-SPEC-001316 */
template <typename Value>
std::string
record(const Value& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/* @verifies PPL-SPEC-000951
   @verifies PPL-SPEC-001056
   @verifies PPL-SPEC-001146
   @verifies PPL-SPEC-001241
   @verifies PPL-SPEC-001316 */
template <typename Domain>
Domain
initial(bool empty) {
  Domain value(2, empty ? EMPTY : UNIVERSE);
  if (!empty) {
    value.add_constraint(x == 0);
    value.add_constraint(y == 1);
  }
  return value;
}

/* @verifies PPL-SPEC-001021
   @verifies PPL-SPEC-001022
   @verifies PPL-SPEC-001023
   @verifies PPL-SPEC-001024
   @verifies PPL-SPEC-001025
   @verifies PPL-SPEC-001026
   @verifies PPL-SPEC-001027
   @verifies PPL-SPEC-001028
   @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001293
   @verifies PPL-SPEC-001294
   @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
template <typename Domain>
void
apply(Domain& value, unsigned operation, Relation_Symbol relation,
      Variable variable, const Linear_Expression& expression,
      const Linear_Expression& left, const Linear_Expression& upper,
      const Coefficient& denominator) {
  switch (operation) {
  case 0: value.affine_image(variable, expression, denominator); break;
  case 1: value.affine_preimage(variable, expression, denominator); break;
  case 2:
    value.generalized_affine_image(variable, relation, expression, denominator);
    break;
  case 3:
    value.generalized_affine_preimage(variable, relation, expression, denominator);
    break;
  case 4: value.generalized_affine_image(left, relation, expression); break;
  case 5: value.generalized_affine_preimage(left, relation, expression); break;
  case 6:
    value.bounded_affine_image(variable, expression, upper, denominator);
    break;
  case 7:
    value.bounded_affine_preimage(variable, expression, upper, denominator);
    break;
  }
}

/* @verifies PPL-SPEC-001021
   @verifies PPL-SPEC-001022
   @verifies PPL-SPEC-001023
   @verifies PPL-SPEC-001024
   @verifies PPL-SPEC-001025
   @verifies PPL-SPEC-001026
   @verifies PPL-SPEC-001027
   @verifies PPL-SPEC-001028
   @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001293
   @verifies PPL-SPEC-001294
   @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
template <typename Domain>
bool
admission(bool strict_allowed) {
  const Linear_Expression expression(x + 1), left(x + y), upper(x + 2);
  for (bool empty : {false, true}) {
    for (unsigned operation : {2U, 3U, 4U, 5U}) {
      for (const auto relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                  GREATER_OR_EQUAL, GREATER_THAN, NOT_EQUAL}) {
        Domain value = initial<Domain>(empty);
        const std::string before = record(value);
        const bool should_reject = relation == NOT_EQUAL ||
          (!strict_allowed && (relation == LESS_THAN || relation == GREATER_THAN));
        bool rejected = false;
        try {
          apply(value, operation, relation, x, expression, left, upper,
                Coefficient_one());
        }
        catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (rejected != should_reject || (rejected && record(value) != before)
            || !value.OK() || value.space_dimension() != 2
            || (empty && !value.is_empty())) {
          std::cerr << typeid(Domain).name() << " admission operation="
                    << operation << " relation=" << relation << '\n';
          return false;
        }
      }
    }
    for (unsigned operation = 0; operation != 8; ++operation) {
      for (unsigned bad = 0; bad != 4; ++bad) {
        // Expression-left overloads have neither a target nor a denominator.
        if ((operation == 4 || operation == 5) && bad < 2) {
          continue;
        }
        Domain value = initial<Domain>(empty);
        const std::string before = record(value);
        const Linear_Expression e = bad == 2 ? Linear_Expression(outside) : expression;
        const Linear_Expression l = bad == 3 ? Linear_Expression(outside) : left;
        const Linear_Expression u = bad == 3 ? Linear_Expression(outside) : upper;
        // Only bounded and expression-left operations use the third descriptor.
        if (bad == 3 && operation < 4) {
          continue;
        }
        bool rejected = false;
        try {
          apply(value, operation, EQUAL, bad == 1 ? outside : x, e, l, u,
                bad == 0 ? Coefficient_zero() : Coefficient_one());
        }
        catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (!rejected || record(value) != before) {
          std::cerr << typeid(Domain).name() << " invalid operation="
                    << operation << " argument=" << bad << '\n';
          return false;
        }
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001021
   @verifies PPL-SPEC-001022
   @verifies PPL-SPEC-001023
   @verifies PPL-SPEC-001024
   @verifies PPL-SPEC-001025
   @verifies PPL-SPEC-001026
   @verifies PPL-SPEC-001027
   @verifies PPL-SPEC-001028
   @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001293
   @verifies PPL-SPEC-001294
   @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
template <typename Domain>
bool
descriptor_aliases() {
  for (auto storage : {DENSE, SPARSE}) {
    const Linear_Expression expression(2*x + y - 2, storage);
    const Linear_Expression upper(2*x + y + 2, storage);
    const Linear_Expression left(x + 2*y, storage);
    const std::string descriptors = record(expression) + record(upper) + record(left);
    for (unsigned operation : {0U, 1U, 2U, 3U, 6U, 7U}) {
      for (unsigned origin = 0; origin != 4; ++origin) {
        const Coefficient& borrowed = origin == 0 ? expression.coefficient(x)
          : origin == 1 ? expression.inhomogeneous_term()
          : origin == 2 ? upper.coefficient(x) : upper.inhomogeneous_term();
        const Coefficient owned(borrowed);
        Domain actual = initial<Domain>(false), expected(actual);
        apply(expected, operation, LESS_OR_EQUAL, x, expression, left, upper, owned);
        apply(actual, operation, LESS_OR_EQUAL, x, expression, left, upper, borrowed);
        if (!actual.OK() || actual != expected || actual.space_dimension() != 2
            || descriptors != record(expression) + record(upper) + record(left)) {
          std::cerr << typeid(Domain).name() << " borrowed operation="
                    << operation << " origin=" << origin << '\n';
          return false;
        }
      }
    }
    for (unsigned operation : {4U, 5U}) {
      Domain actual = initial<Domain>(false), expected(actual);
      const Linear_Expression detached(expression);
      apply(expected, operation, EQUAL, x, expression, detached, upper,
            Coefficient_one());
      apply(actual, operation, EQUAL, x, expression, expression, upper,
            Coefficient_one());
      if (!actual.OK() || actual != expected
          || descriptors != record(expression) + record(upper) + record(left)) {
        return false;
      }
      Domain bounded = initial<Domain>(false), bounded_expected(bounded);
      const Linear_Expression detached_upper(expression);
      const unsigned bounded_operation = operation + 2;
      apply(bounded_expected, bounded_operation, EQUAL, x, expression, left,
            detached_upper, Coefficient_one());
      apply(bounded, bounded_operation, EQUAL, x, expression, left, expression,
            Coefficient_one());
      if (!bounded.OK() || bounded != bounded_expected
          || descriptors != record(expression) + record(upper) + record(left)) {
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001021
   @verifies PPL-SPEC-001022
   @verifies PPL-SPEC-001023
   @verifies PPL-SPEC-001024
   @verifies PPL-SPEC-001025
   @verifies PPL-SPEC-001026
   @verifies PPL-SPEC-001027
   @verifies PPL-SPEC-001028
   @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001293
   @verifies PPL-SPEC-001294
   @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
template <typename Domain>
bool
matrix(bool strict_allowed) {
  return admission<Domain>(strict_allowed) && descriptor_aliases<Domain>();
}

// The domain-specific specification tests supply mathematical precision
// oracles. This matrix checks common admission and the input-entry contract.
/* @verifies PPL-SPEC-001021
   @verifies PPL-SPEC-001022
   @verifies PPL-SPEC-001023
   @verifies PPL-SPEC-001024
   @verifies PPL-SPEC-001025
   @verifies PPL-SPEC-001026
   @verifies PPL-SPEC-001027
   @verifies PPL-SPEC-001028
   @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001293
   @verifies PPL-SPEC-001294
   @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353 */
bool
base_domains_admit_their_relations_and_preserve_descriptor_entry_values() {
  return matrix<Rational_Box>(true) && matrix<BD_Shape<mpq_class>>(false)
    && matrix<Octagonal_Shape<mpq_class>>(false) && matrix<Grid>(true)
    && matrix<C_Polyhedron>(false) && matrix<NNC_Polyhedron>(true);
}

/* @verifies PPL-SPEC-001021
   @verifies PPL-SPEC-001022
   @verifies PPL-SPEC-001023
   @verifies PPL-SPEC-001024
   @verifies PPL-SPEC-001025
   @verifies PPL-SPEC-001026
   @verifies PPL-SPEC-001027
   @verifies PPL-SPEC-001028
   @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001293
   @verifies PPL-SPEC-001294
   @verifies PPL-SPEC-001346
   @verifies PPL-SPEC-001347
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001349
   @verifies PPL-SPEC-001350
   @verifies PPL-SPEC-001351
   @verifies PPL-SPEC-001352
   @verifies PPL-SPEC-001353
   @verifies PPL-SPEC-001413
   @verifies PPL-SPEC-001414
   @verifies PPL-SPEC-001415
   @verifies PPL-SPEC-001416
   @verifies PPL-SPEC-001417
   @verifies PPL-SPEC-001418
   @verifies PPL-SPEC-001452
   @verifies PPL-SPEC-001453
   @verifies PPL-SPEC-001454
   @verifies PPL-SPEC-001455
   @verifies PPL-SPEC-001456
   @verifies PPL-SPEC-001457 */
bool
compound_domains_inherit_base_admission_and_descriptor_aliases() {
  using Closed_Product = Domain_Product<C_Polyhedron, Grid>::Direct_Product;
  using Open_Product = Domain_Product<NNC_Polyhedron, Grid>::Direct_Product;
  using Nested_Product = Domain_Product<Pointset_Powerset<C_Polyhedron>,
                                        Pointset_Powerset<Grid>>::Direct_Product;
  return matrix<Pointset_Powerset<Rational_Box>>(true)
    && matrix<Pointset_Powerset<BD_Shape<mpq_class>>>(false)
    && matrix<Pointset_Powerset<Octagonal_Shape<mpq_class>>>(false)
    && matrix<Pointset_Powerset<Grid>>(true)
    && matrix<Pointset_Powerset<C_Polyhedron>>(false)
    && matrix<Pointset_Powerset<NNC_Polyhedron>>(true)
    && matrix<Closed_Product>(false) && matrix<Open_Product>(true)
    && matrix<Pointset_Powerset<Open_Product>>(true)
    && matrix<Nested_Product>(false);
}

/* @verifies PPL-SPEC-001021
   @verifies PPL-SPEC-001022
   @verifies PPL-SPEC-001023
   @verifies PPL-SPEC-001024
   @verifies PPL-SPEC-001025
   @verifies PPL-SPEC-001026
   @verifies PPL-SPEC-001027
   @verifies PPL-SPEC-001028
   @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001206
   @verifies PPL-SPEC-001207
   @verifies PPL-SPEC-001208
   @verifies PPL-SPEC-001209
   @verifies PPL-SPEC-001210
   @verifies PPL-SPEC-001211
   @verifies PPL-SPEC-001212
   @verifies PPL-SPEC-001213 */
bool
native_boundaries_preserve_supported_affine_aliases() {
  bool result = matrix<BD_Shape<int16_t>>(false)
    && matrix<Octagonal_Shape<int16_t>>(false);
#if PPL_SUPPORTED_DOUBLE
  result = result && matrix<Box<db_r_oc>>(true)
    && matrix<BD_Shape<double>>(false) && matrix<Octagonal_Shape<double>>(false);
#endif
  return result;
}

} // namespace

BEGIN_MAIN
DO_TEST(base_domains_admit_their_relations_and_preserve_descriptor_entry_values);
DO_TEST(compound_domains_inherit_base_admission_and_descriptor_aliases);
DO_TEST(native_boundaries_preserve_supported_affine_aliases);
END_MAIN
