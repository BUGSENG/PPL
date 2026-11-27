/* Congruence_System class implementation (non-inline functions).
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

#include "ppl-config.h"
#include "Congruence_System_defs.hh"
#include "Congruence_System_inlines.hh"
#include "Constraint_System_defs.hh"
#include "Constraint_System_inlines.hh"
#include "Congruence_defs.hh"
#include "Grid_Generator_defs.hh"
#include "Scalar_Products_defs.hh"
#include "Scalar_Products_inlines.hh"
#include "assertions.hh"
#include "Integer_Overflow.hh"
#include "Linear_Expression_Impl_defs.hh"
#include <utility>
#include <cstdint>
#include <limits>
#include <gmpxx.h>
#include <type_traits>
#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>

namespace PPL = Parma_Polyhedra_Library;

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
namespace {

using namespace Parma_Polyhedra_Library;
using Native_Coefficient = std::remove_cvref_t<decltype(
  std::declval<Coefficient>().raw_value())>;
using Satisfaction_Integer = std::conditional_t<
  (std::numeric_limits<Native_Coefficient>::digits <= 7),
  std::int32_t, std::int64_t>;

// Inputs are finite configured coefficients. Never handle a policy result
// or use a truncated product when a satisfaction intermediate is too wide.
bool
satisfaction_product(Satisfaction_Integer& product,
                     Coefficient_traits::const_reference x,
                     Coefficient_traits::const_reference y) {
  const Satisfaction_Integer a = x.raw_value();
  const Satisfaction_Integer b = y.raw_value();
  if constexpr (2 * std::numeric_limits<Native_Coefficient>::digits
                 <= std::numeric_limits<Satisfaction_Integer>::digits) {
    product = a * b;
    return true;
  }
  else {
    return !Checked::Integer_Overflow::mul(a, b, product);
  }
}

// Only a range failure in the fast accumulator reaches this path. Recompute
// from the original immutable descriptors using unbounded integers.
bool
unbounded_satisfaction(const Congruence& cg, const Grid_Generator& g) {
  PPL_DIRTY_TEMP(mpz_class, sum);
  PPL_DIRTY_TEMP(mpz_class, term);
  PPL_DIRTY_TEMP(mpz_class, coordinate);
  sum = 0;
  if (g.is_point()) {
    assign_r(sum, cg.inhomogeneous_term(), ROUND_NOT_NEEDED);
    assign_r(term, g.divisor(), ROUND_NOT_NEEDED);
    sum *= term;
  }
  const auto& expression = cg.expression();
  for (auto i = expression.begin(), end = expression.end(); i != end; ++i) {
    if (i.variable().space_dimension() > g.space_dimension()) {
      break;
    }
    assign_r(term, *i, ROUND_NOT_NEEDED);
    assign_r(coordinate, g.coefficient(i.variable()), ROUND_NOT_NEEDED);
    mpz_addmul(sum.get_mpz_t(), term.get_mpz_t(), coordinate.get_mpz_t());
  }
  if (sum == 0) {
    return true;
  }
  if (g.is_line() || cg.is_equality()) {
    return false;
  }
  assign_r(term, cg.modulus(), ROUND_NOT_NEEDED);
  assign_r(coordinate, g.divisor(), ROUND_NOT_NEEDED);
  term *= coordinate;
  return mpz_divisible_p(sum.get_mpz_t(), term.get_mpz_t()) != 0;
}

/*! @satisfies PPL-SPEC-001258
    @satisfies PPL-SPEC-001259 */
template <typename Left_Row, typename Right_Row>
bool
bounded_satisfaction_rows(const Left_Row& left, const Right_Row& right,
                          const Congruence& cg, const Grid_Generator& g,
                          dimension_type end, bool line,
                          Coefficient_traits::const_reference divisor) {
  Satisfaction_Integer sum = 0, product;
  const auto accumulate = [&](Coefficient_traits::const_reference x,
                               Coefficient_traits::const_reference y) {
    return satisfaction_product(product, x, y)
      && !Checked::Integer_Overflow::add(sum, product, sum);
  };
  // A dense row supports direct indexing. Mixed representations traverse
  // only the sparse side; two sparse rows merge their ordered coordinates.
  if constexpr (std::is_same_v<Left_Row, Dense_Row>
                && std::is_same_v<Right_Row, Dense_Row>) {
    for (dimension_type k = 0; k < end; ++k) {
      if (!accumulate(left[k], right[k])) {
        return unbounded_satisfaction(cg, g);
      }
    }
  }
  else if constexpr (std::is_same_v<Left_Row, Dense_Row>) {
    const auto last = right.lower_bound(end);
    for (auto j = right.lower_bound(0); j != last; ++j) {
      if (!accumulate(left[j.index()], *j)) {
        return unbounded_satisfaction(cg, g);
      }
    }
  }
  else if constexpr (std::is_same_v<Right_Row, Dense_Row>) {
    const auto last = left.lower_bound(end);
    for (auto i = left.lower_bound(0); i != last; ++i) {
      if (!accumulate(*i, right[i.index()])) {
        return unbounded_satisfaction(cg, g);
      }
    }
  }
  else {
    auto i = left.lower_bound(0);
    auto j = right.lower_bound(0);
    const auto i_end = left.lower_bound(end);
    const auto j_end = right.lower_bound(end);
    while (i != i_end && j != j_end) {
      if (i.index() < j.index()) {
        ++i;
      }
      else if (j.index() < i.index()) {
        ++j;
      }
      else {
        if (!accumulate(*i, *j)) {
          return unbounded_satisfaction(cg, g);
        }
        ++i;
        ++j;
      }
    }
  }
  if (sum == 0) {
    return true;
  }
  if (line) {
    return false;
  }
  const Coefficient& modulus = cg.modulus();
  if (modulus == 0) {
    return false;
  }
  if (!satisfaction_product(product, modulus, divisor)) {
    return unbounded_satisfaction(cg, g);
  }
  return sum % product == 0;
}


} // namespace
#endif // defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)

PPL::Congruence_System::Congruence_System(const Constraint_System& cs,
                                          const Representation r)
  : rows(),
    space_dimension_(cs.space_dimension()),
    representation_(r) {
  for (const Constraint& current_constraint : std::as_const(cs)) {
    if (current_constraint.is_equality()) {
      insert(current_constraint);
    }
  }
}

void
PPL::Congruence_System
::permute_space_dimensions(const std::vector<Variable>& cycle) {
  // Apply the same coordinate cycle to every congruence, preserving the
  // system's shared dimension and the association between variables and columns.
  for (dimension_type k = rows.size(); k-- > 0; ) {
    Congruence& rows_k = rows[k];
    rows_k.permute_space_dimensions(cycle);
  }
  PPL_ASSERT(OK());
}

/* @satisfies PPL-SPEC-000413 */
void
PPL::Congruence_System::remove_rows(const dimension_type first,
                                    const dimension_type last,
                                    const bool keep_sorted) {
  PPL_ASSERT(first <= last);
  PPL_ASSERT(last <= num_rows());
  const dimension_type n = last - first;

  // Swap the rows in [first, last) with the rows in [size() - n, size())
  // (note that these intervals may not be disjunct).
  if (keep_sorted) {
    for (dimension_type i = last; i < rows.size(); ++i) {
      swap(rows[i], rows[i - n]);
    }
  }
  else {
    const dimension_type offset = rows.size() - n - first;
    for (dimension_type i = first; i < last; ++i) {
      swap(rows[i], rows[i + offset]);
    }
  }

  rows.resize(rows.size() - n);
  PPL_ASSERT(OK());
}

void
PPL::Congruence_System
::set_space_dimension(const dimension_type new_space_dim) {
  // Keep every row's ambient dimension synchronized with the system metadata;
  // trailing zero coordinates are still part of that declared dimension.
  if (space_dimension() != new_space_dim) {
    space_dimension_ = new_space_dim;
    for (dimension_type i = num_rows(); i-- > 0; ) {
      rows[i].set_space_dimension(new_space_dim);
    }
  }
  PPL_ASSERT(OK());
}

void
PPL::Congruence_System::swap_space_dimensions(const Variable v1,
                                              const Variable v2) {
  for (dimension_type k = num_rows(); k-- > 0; ) {
    rows[k].swap_space_dimensions(v1, v2);
  }
}

/* @satisfies PPL-SPEC-000158 */
void
PPL::Congruence_System::insert_verbatim(Congruence& cg, Recycle_Input) {
  // Convert the incoming row to the system's storage representation and align
  // both dimensions before transferring its coefficient owner into the new slot.
  PPL_ASSERT(cg.OK());

  cg.set_representation(representation());

  if (cg.space_dimension() >= space_dimension()) {
    set_space_dimension(cg.space_dimension());
  }
  else {
    cg.set_space_dimension(space_dimension());
  }

  rows.resize(num_rows() + 1);

  swap(cg, rows.back());

  PPL_ASSERT(OK());
}

void
PPL::Congruence_System::insert(const Constraint& c) {
  // Represent the equality as a zero-modulus congruence, normalize that row,
  // and transfer it after extending the system dimension when necessary.
  if (c.space_dimension() > space_dimension()) {
    set_space_dimension(c.space_dimension());
  }
  Congruence cg(c, space_dimension(), representation());
  cg.strong_normalize();
  rows.resize(num_rows() + 1);

  swap(cg, rows.back());

  PPL_ASSERT(OK());
}

/*!
  \brief Adds copied or recycled congruence rows with the required ownership
    and dimension handling.
  \param cgs Source descriptor or row system consumed by the tagged transfer
    or recycling operation.
  @satisfies PPL-SPEC-000158
*/
void
PPL::Congruence_System::insert(Congruence_System& cgs, Recycle_Input) {
  // Transfer all source rows into the enlarged destination, aligning dimension
  // and representation first. The donor is cleared after its rows are stolen.
  const dimension_type old_num_rows = num_rows();
  const dimension_type cgs_num_rows = cgs.num_rows();
  if (space_dimension() < cgs.space_dimension()) {
    set_space_dimension(cgs.space_dimension());
  }
  rows.resize(old_num_rows + cgs_num_rows);
  for (dimension_type i = cgs_num_rows; i-- > 0; ) {
    cgs.rows[i].set_space_dimension(space_dimension());
    cgs.rows[i].set_representation(representation());
    swap(cgs.rows[i], rows[old_num_rows + i]);
  }
  cgs.clear();

  PPL_ASSERT(OK());
}

void
PPL::Congruence_System::insert(const Congruence_System& y) {
  // Append independent copies of the source congruences after aligning their
  // ambient dimension with the enlarged destination system.
  Congruence_System& x = *this;

  const dimension_type x_num_rows = x.num_rows();
  const dimension_type y_num_rows = y.num_rows();

  // Grow to the required size.
  if (space_dimension() < y.space_dimension()) {
    set_space_dimension(y.space_dimension());
  }

  rows.resize(rows.size() + y_num_rows);

  // Copy the rows of `y', with the new space dimension.
  for (dimension_type i = y_num_rows; i-- > 0; ) {
    Congruence copy(y[i], space_dimension(), representation());
    swap(copy, x.rows[x_num_rows+i]);
  }
  PPL_ASSERT(OK());
}

/*! @satisfies PPL-SPEC-001656 */
void
PPL::Congruence_System::normalize_moduli() {
  const Congruence_System& cgs = *this;
  dimension_type row = cgs.num_rows();
  if (row > 0) {
    // Calculate the LCM of all the moduli.
    PPL_DIRTY_TEMP_COEFFICIENT(lcm);
    // Find last proper congruence.
    while (true) {
      --row;
      lcm = cgs[row].modulus();
      if (lcm > 0) {
        break;
      }
      if (row == 0) {
        // All rows are equalities.
        return;
      }
    }
    while (row > 0) {
      --row;
      const Coefficient& modulus = cgs[row].modulus();
      if (modulus > 0) {
        if constexpr (std::is_same_v<Coefficient, mpz_class>) {
          if (modulus == lcm) {
            continue;
          }
        }
        lcm_assign(lcm, lcm, modulus);
      }
    }

    // Represent every row using the LCM as the modulus.
    PPL_DIRTY_TEMP_COEFFICIENT(factor);
    for (row = num_rows(); row-- > 0; ) {
      const Coefficient& modulus = cgs[row].modulus();
      if ((modulus <= 0) || (modulus == lcm)) {
        continue;
      }
      exact_div_assign(factor, lcm, modulus);
      rows[row].scale(factor);
    }
  }
  PPL_ASSERT(OK());
}

bool
PPL::Congruence_System::is_equal_to(const Congruence_System& y) const {
  return (*this) == y;
}

bool
PPL::Congruence_System::has_linear_equalities() const {
  const Congruence_System& cgs = *this;
  for (dimension_type i = cgs.num_rows(); i-- > 0; ) {
    if (cgs[i].modulus() == 0) {
      return true;
    }
  }
  return false;
}

/* @satisfies PPL-SPEC-000159 */
void
PPL::Congruence_System::const_iterator::skip_forward() {
  const Swapping_Vector<Congruence>::const_iterator csp_end = csp->end();
  while ((i != csp_end) && (*this)->is_tautological()) {
    ++i;
  }
}

PPL::dimension_type
PPL::Congruence_System::num_equalities() const {
  // Count zero-modulus rows, which encode equalities rather than periodic
  // constraints; the system may contain a mixture of both kinds.
  const Congruence_System& cgs = *this;
  dimension_type n = 0;
  for (dimension_type i = num_rows(); i-- > 0 ; ) {
    if (cgs[i].is_equality()) {
      ++n;
    }
  }
  return n;
}

PPL::dimension_type
PPL::Congruence_System::num_proper_congruences() const {
  // Count the rows with nonzero modulus, keeping periodic congruences separate
  // from the equality rows in the same system.
  const Congruence_System& cgs = *this;
  dimension_type n = 0;
  for (dimension_type i = num_rows(); i-- > 0 ; ) {
    const Congruence& cg = cgs[i];
    if (cg.is_proper_congruence()) {
      ++n;
    }
  }
  return n;
}

/*!
  @satisfies PPL-SPEC-001258
 * @satisfies PPL-SPEC-001259 */
bool
PPL::Congruence_System::
satisfies_all_congruences(const Grid_Generator& g) const {
  // A line must annihilate every congruence to admit all of its displacements.
  // Points and parameters instead use equality or modulus-times-divisor tests.
  PPL_ASSERT(g.space_dimension() <= space_dimension());

  const Congruence_System& cgs = *this;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  const dimension_type end = g.space_dimension() + 1;
  const bool line = g.is_line();
  const Coefficient divisor = line ? Coefficient_one() : g.divisor();
  const auto check_rows = [&](auto row_type, const auto& generator_row) {
    using Row = typename decltype(row_type)::type;
    for (dimension_type i = cgs.num_rows(); i-- > 0; ) {
      const auto& expression = cgs[i].expression().inner();
      const auto& row = static_cast<const Linear_Expression_Impl<Row>&>
        (*expression.impl).row_data();
      if (!bounded_satisfaction_rows(row, generator_row, cgs[i], g,
                                      end, line, divisor)) {
        return false;
      }
    }
    return true;
  };
  // Select each storage type once per system, not once per congruence.
  const auto& generator_expression = g.expression().inner().inner();
  if (g.representation() == DENSE) {
    const auto& row = static_cast<const Linear_Expression_Impl<Dense_Row>&>
      (*generator_expression.impl).row_data();
    return representation() == DENSE
      ? check_rows(std::type_identity<Dense_Row>{}, row)
      : check_rows(std::type_identity<Sparse_Row>{}, row);
  }
  const auto& row = static_cast<const Linear_Expression_Impl<Sparse_Row>&>
    (*generator_expression.impl).row_data();
  return representation() == DENSE
    ? check_rows(std::type_identity<Dense_Row>{}, row)
    : check_rows(std::type_identity<Sparse_Row>{}, row);
#else
  PPL_DIRTY_TEMP_COEFFICIENT(sp);
  if (g.is_line()) {
    for (dimension_type i = cgs.num_rows(); i-- > 0; ) {
      const Congruence& cg = cgs[i];
      Scalar_Products::assign(sp, g, cg);
      if (sp != 0) {
        return false;
      }
    }
  }
  else {
    const Coefficient& divisor = g.divisor();
    for (dimension_type i = cgs.num_rows(); i-- > 0; ) {
      const Congruence& cg = cgs[i];
      Scalar_Products::assign(sp, g, cg);
      if (cg.is_equality()) {
        if (sp != 0) {
          return false;
        }
      }
      else if (sp % (cg.modulus() * divisor) != 0) {
        return false;
      }
      else {
        // The generator satisfies this proper congruence; continue checking the remaining rows.
      }
    }
  }
  return true;
#endif
}

/* @satisfies PPL-SPEC-000152 */
void
PPL::Congruence_System::
affine_preimage(const Variable v,
                const Linear_Expression& expr,
                Coefficient_traits::const_reference denominator) {
  // Substitute the affine expression into every row using the same positive
  // denominator; dimension checks are shared by the whole substitution.
  PPL_ASSERT(v.space_dimension() <= space_dimension());
  PPL_ASSERT(expr.space_dimension() <= space_dimension());
  PPL_ASSERT(denominator > 0);

  for (dimension_type i = num_rows(); i-- > 0; ) {
    rows[i].affine_preimage(v, expr, denominator);
  }
}

/* @satisfies PPL-SPEC-000160 */
void
PPL::Congruence_System::ascii_dump(std::ostream& s) const {
  // Write row count, ambient dimension and representation before the individual
  // congruence records, retaining the shape even for an empty system.
  const Congruence_System& x = *this;
  const dimension_type x_num_rows = x.num_rows();
  const dimension_type x_space_dim = x.space_dimension();
  s << x_num_rows << " x " << x_space_dim << " ";
  Parma_Polyhedra_Library::ascii_dump(s, representation());
  s << std::endl;
  for (dimension_type i = 0; i < x_num_rows; ++i) {
    x[i].ascii_dump(s);
  }
}

/* @satisfies PPL-SPEC-000160 */
/*! \fn void Parma_Polyhedra_Library::Congruence_System::print() const
    \brief Write the readable value to \c std::cerr without a newline.
    @satisfies PPL-SPEC-000154
*/
PPL_OUTPUT_DEFINITIONS(Congruence_System)

/*!
  @satisfies PPL-SPEC-000160
*/
bool
PPL::Congruence_System::ascii_load(std::istream& s) {
  // Read the shape and storage representation before replacing individual
  // rows. Loading is incremental: a later extraction failure does not restore
  // the preceding system, and each accepted row must match the header dimension.
  std::string str;
  dimension_type num_rows{};
  dimension_type space_dim{};
  if (!Implementation::ascii_load_unsigned(s, num_rows)
      || (num_rows > rows.max_num_rows())) {
    return false;
  }
  if (!(s >> str) || (str != "x")) {
    return false;
  }
  if (!Implementation::ascii_load_unsigned(s, space_dim)
      || (space_dim > max_space_dimension())) {
    return false;
  }
  clear();
  space_dimension_ = space_dim;

  if (!Parma_Polyhedra_Library::ascii_load(s, representation_)) {
    return false;
  }

  Congruence c;
  for (dimension_type i = 0; i < num_rows; ++i) {
    if (!c.ascii_load(s) || (c.space_dimension() != space_dim)) {
      return false;
    }
    insert_verbatim(c, Recycle_Input());
  }

  // Check invariants.
  PPL_ASSERT(OK());
  return true;
}

PPL_TLS const PPL::Congruence_System*
PPL::Congruence_System::zero_dim_empty_p = nullptr;

/* @satisfies PPL-SPEC-000156 */
void
PPL::Congruence_System::initialize() {
  PPL_ASSERT(zero_dim_empty_p == nullptr);
  zero_dim_empty_p
    = new Congruence_System(Congruence::zero_dim_false());
}

/* @satisfies PPL-SPEC-000156 */
void
PPL::Congruence_System::finalize() {
  PPL_ASSERT(zero_dim_empty_p != nullptr);
  delete zero_dim_empty_p;
  zero_dim_empty_p = nullptr;
}

bool
PPL::Congruence_System::OK() const {
  // All rows must have space dimension `space_dimension()'
  // and representation `representation()'.
  for (dimension_type i = num_rows(); i-- > 0; ) {
    const Congruence& cg = rows[i];
    if (cg.space_dimension() != space_dimension()) {
      return false;
    }
    if (cg.representation() != representation()) {
      return false;
    }
    if (!cg.OK()) {
      return false;
    }
  }
  // All checks passed.
  return true;
}

/*! \brief
  Writes normalized copies of nontrivial congruences separated by commas.

  Print true for an empty exposed range. Return the supplied stream without
  a newline; stream/formatter failure can leave partial output. This
  presentation uses the public iterator filtering, rather than every
  internal row.

  \relates Parma_Polyhedra_Library::Congruence_System
*/
std::ostream&
PPL::IO_Operators::operator<<(std::ostream& s, const Congruence_System& cgs) {
  Congruence_System::const_iterator i = cgs.begin();
  const Congruence_System::const_iterator cgs_end = cgs.end();
  if (i == cgs_end) {
    return s << "true";
  }
  while (true) {
    Congruence cg = *i;
    cg.strong_normalize();
    s << cg;
    ++i;
    if (i == cgs_end) {
      return s;
    }
    s << ", ";
  }
}

/*! \relates Parma_Polyhedra_Library::Congruence_System
    Compares declared dimension and ordered rows.
*/
bool
PPL::operator==(const Congruence_System& x, const Congruence_System& y) {
  if ((x.space_dimension() != y.space_dimension())
      || (x.num_rows() != y.num_rows())) {
    return false;
  }
  for (dimension_type i = x.num_rows(); i-- > 0; ) {
    // NOTE: this also checks for space dimension.
    if (x[i] != y[i]) {
      return false;
    }
  }
  return true;
}

/* @satisfies PPL-SPEC-000158 */
void
PPL::Congruence_System
::add_unit_rows_and_space_dimensions(const dimension_type dims) {
  const dimension_type old_num_rows = num_rows();
  set_space_dimension(space_dimension() + dims);

  rows.resize(rows.size() + dims);

  // Swap the added rows to the front of the vector.
  for (dimension_type row = old_num_rows; row-- > 0; ) {
    swap(rows[row], rows[row + dims]);
  }

  const dimension_type dim = space_dimension();
  // Set the space dimension and the diagonal element of each added row.
  for (dimension_type row = dims; row-- > 0; ) {
    Linear_Expression expr(representation());
    expr.set_space_dimension(space_dimension());
    PPL_ASSERT(dim >= row + 1);
    expr += Variable(dim - row - 1);
    // This constructor steals the contents of `expr'.
    Congruence cg(expr, Coefficient_zero(), Recycle_Input());
    swap(rows[row], cg);
  }

  PPL_ASSERT(OK());
}

/*! \brief Appends source congruences in a disjoint coordinate block.
    @satisfies PPL-SPEC-001297
*/
void
PPL::Congruence_System::concatenate(const Congruence_System& y) {
  const dimension_type added_rows = y.num_rows();
  const dimension_type added_columns = y.space_dimension();
  const dimension_type old_num_rows = num_rows();
  const dimension_type old_space_dim = space_dimension();

  set_space_dimension(old_space_dim + added_columns);
  rows.resize(old_num_rows + added_rows);

  // Construct each copy directly in the target representation. Limiting
  // the source dimension also handles self-concatenation after growth.
  for (dimension_type i = added_rows; i-- > 0; ) {
    Congruence copy(y.rows[i], added_columns, representation());
    copy.shift_space_dimensions(Variable(dimension_type{0}), old_space_dim);
    swap(copy, rows[old_num_rows + i]);
  }
}
