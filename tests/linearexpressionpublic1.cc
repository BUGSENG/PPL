/* Installed public linear-expression interface.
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

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_LINEAR_EXPRESSION_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <sstream>
#include <ranges>

namespace PPL = Parma_Polyhedra_Library;

static_assert(PPL::Expression_Adapter_Source<
                PPL::Expression_Adapter<PPL::Linear_Expression>>);
static_assert(!PPL::Expression_Adapter_Source<int>);


namespace {

/*! @verifies PPL-SPEC-000071 Checks the public affine descriptor and shared
   zero.
    @verifies PPL-SPEC-000072 Checks public constant, variable and copy
   constructors.
    @verifies PPL-SPEC-000073 Checks independent assignment and swapping.
    @verifies PPL-SPEC-000074 Checks public representation conversion.
    @verifies PPL-SPEC-000075 Checks public dimensions and zero extension.
    @verifies PPL-SPEC-000076 Checks coefficient access, updates and literal
   equality.
    @verifies PPL-SPEC-000077 Checks public affine addition and subtraction.
    @verifies PPL-SPEC-000078 Checks public exact scaling and division.
    @verifies PPL-SPEC-000079 Checks public scaled accumulation and
   combinations.
    @verifies PPL-SPEC-000080 Checks public coefficient and sign
   normalization.
    @verifies PPL-SPEC-000081 Checks public homogeneous coefficient iteration.
    @verifies PPL-SPEC-000082 Checks public coefficient-coordinate
   transformations.
    @verifies PPL-SPEC-000083 Checks public reloadable expression operations.
    @verifies PPL-SPEC-000084 Checks public readable output.
    @verifies PPL-SPEC-000085 Checks public invariant and memory queries. */
bool
public_affine_interface() {
  const PPL::Variable x(0), y(2);
  if (!PPL::Linear_Expression::zero().is_zero()) {
    return false;
  }
  for (PPL::Representation representation : {PPL::DENSE, PPL::SPARSE}) {
    PPL::Linear_Expression e(PPL::Coefficient(3), representation);
    e += x;
    e -= y;
    if (e.space_dimension() != 3 || e.inhomogeneous_term() != 3 ||
        e.coefficient(x) != 1 || e.coefficient(y) != -1) {
      return false;
    }
    if (!e.visit_nonzero_coefficients([&](auto coefficients) {
          static_assert(std::ranges::bidirectional_range<decltype(coefficients)>);
          static_assert(std::ranges::borrowed_range<decltype(coefficients)>);
          auto i = coefficients.begin();
          const auto end = coefficients.end();
          if (i == end || i.variable().id() != x.id() || *i != 1) { return false; }
          if (++i == end || i.variable().id() != y.id() || *i != -1) { return false; }
          return ++i == end;
        })) {
      return false;
    }
    PPL::Linear_Expression copy(e);
    PPL::Linear_Expression assignment;
    if (&(assignment = e) != &assignment) {
      return false;
    }
    e.set_representation(representation == PPL::DENSE ? PPL::SPARSE
                                                      : PPL::DENSE);
    if (!e.is_equal_to(copy) || !e.is_equal_to(assignment)) {
      return false;
    }
    e.set_space_dimension(5);
    e.set_coefficient(PPL::Variable(4), PPL::Coefficient(2));
    e.set_inhomogeneous_term(PPL::Coefficient(-2));
    if (copy.inhomogeneous_term() != 3 || copy.space_dimension() != 3) {
      return false;
    }
    e *= PPL::Coefficient(2);
    e /= PPL::Coefficient(2);
    e.normalize();
    e.sign_normalize();
    PPL::add_mul_assign(e, PPL::Coefficient(2), PPL::Variable(1));
    PPL::sub_mul_assign(e, PPL::Coefficient(2), PPL::Variable(1));
    e.linear_combine_lax(copy, PPL::Coefficient(1), PPL::Coefficient(0));
    auto it = e.begin();
    if (it == e.end() || it.variable().id() != 0 || it.index() != 1 ||
        *it != 1) {
      return false;
    }
    e.swap_space_dimensions(x, y);
    e.permute_space_dimensions({x, y});
    PPL::Variables_Set remove(PPL::Variable(1));
    e.remove_space_dimensions(remove);
    e.shift_space_dimensions(PPL::Variable(1), 1);
    if (e.space_dimension() != 5 || e.coefficient(x) != 1 ||
        e.coefficient(y) != -1) {
      return false;
    }
    std::ostringstream encoded, readable;
    e.ascii_dump(encoded);
    PPL::IO_Operators::operator<<(readable, e);
    if (readable.str().empty()) {
      return false;
    }
    std::istringstream input(encoded.str());
    PPL::Linear_Expression loaded(representation);
    if (!loaded.ascii_load(input) || !loaded.is_equal_to(e) || !loaded.OK() ||
        loaded.total_memory_in_bytes() !=
          sizeof(loaded) + loaded.external_memory_in_bytes()) {
      return false;
    }
    PPL::swap(loaded, copy);
    loaded.m_swap(copy);
    if (!loaded.is_equal_to(e)) {
      return false;
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-000079 */
bool public_mixed_dimension_combinations() {
  for (auto xr : {PPL::DENSE, PPL::SPARSE})
    for (auto yr : {PPL::DENSE, PPL::SPARSE})
      for (unsigned nx : {0u, 1u, 3u, 8u})
        for (unsigned ny : {0u, 1u, 3u, 8u})
          for (int a : {-2, 1, 2}) for (int b : {-1, 1, 3}) {
            PPL::Linear_Expression x(xr), y(yr);
            x.set_space_dimension(nx); y.set_space_dimension(ny);
            x.set_inhomogeneous_term(1); y.set_inhomogeneous_term(4);
            for (unsigned i = 0; i < nx; ++i)
              x.set_coefficient(PPL::Variable(i), int(i) + 2);
            for (unsigned i = 0; i < ny; ++i)
              y.set_coefficient(PPL::Variable(i), 1 - int(i));
            const PPL::Linear_Expression source(y);
            x.linear_combine(y, PPL::Coefficient(a), PPL::Coefficient(b));
            const unsigned dimension = nx > ny ? nx : ny;
            if (x.space_dimension() != dimension
                || x.inhomogeneous_term() != a + 4*b
                || !y.is_equal_to(source)) return false;
            for (unsigned i = 0; i < dimension; ++i)
              if (x.coefficient(PPL::Variable(i))
                  != a*(i < nx ? int(i) + 2 : 0)
                     + b*(i < ny ? 1 - int(i) : 0)) return false;
          }
  return true;
}

} // namespace

int
main() {
#ifdef PPL_LINEAR_EXPRESSION_MANUAL_INITIALIZATION
  PPL::initialize();
#endif
  const bool result = public_affine_interface()
    && public_mixed_dimension_combinations();
#ifdef PPL_LINEAR_EXPRESSION_MANUAL_INITIALIZATION
  PPL::finalize();
#endif
  if (!result) {
    std::cerr << "Installed linear-expression interface failed.\n";
  }
  return result ? 0 : 1;
}
