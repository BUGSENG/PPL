/* PIP_Problem class implementation: non-inline template functions.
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

#ifndef PPL_PIP_PROBLEM_TEMPLATES_HH
#define PPL_PIP_PROBLEM_TEMPLATES_HH 1

#include "Variables_Set_defs.hh"
#include <iterator>
#include <type_traits>

namespace Parma_Polyhedra_Library {

template <typename In>
  requires Constraint_Input_Iterator<In>
PIP_Problem::PIP_Problem(dimension_type dim,
                         In first, In last,
                         const Variables_Set& p_vars)
  : external_space_dim(dim),
    internal_space_dim(0),
    status(PARTIALLY_SATISFIABLE),
    current_solution(nullptr),
    input_cs(),
    first_pending_constraint(0),
    parameters(p_vars),
    initial_context(),
    big_parameter_dimension(not_a_dimension()) {
  // Check that integer Variables_Set does not exceed the space dimension
  // of the problem.
  if (p_vars.space_dimension() > external_space_dim) {
    std::ostringstream s;
    s << "PPL::PIP_Problem::PIP_Problem(dim, first, last, p_vars):\n"
      << "dim == " << external_space_dim
      << " and p_vars.space_dimension() == "
      << p_vars.space_dimension()
      << " are dimension incompatible.";
    throw std::invalid_argument(s.str());
  }

  // Check for space dimension overflow.
  if (dim > max_space_dimension()) {
    throw std::length_error("PPL::PIP_Problem::"
                            "PIP_Problem(dim, first, last, p_vars):\n"
                            "dim exceeds the maximum allowed "
                            "space dimension.");
  }
  // Sized ranges and genuinely multipass iterators can reserve before the
  // first copy. Do not consume an ordinary single-pass iterator to count it.
  if constexpr (std::sized_sentinel_for<In, In> || std::forward_iterator<In>) {
    auto count = [&] {
      if constexpr (std::sized_sentinel_for<In, In>) {
        return last - first;
      }
      else {
        return std::distance(first, last);
      }
    }();
    const auto size = static_cast<Constraint_Sequence::size_type>(count);
    if (count < 0 || static_cast<decltype(count)>(size) != count) {
      throw std::length_error("PPL::PIP_Problem: too many constraints.");
    }
    reserve_additional_constraints(size);
  }

  // Only a non-const Constraint value belongs to this invocation. Keep the
  // original const-reference binding for lvalues, const values and proxies;
  // in particular, preserve a proxy's conversion value category.
  using Input_Reference
    = std::conditional_t<std::is_same_v<decltype(*first), Constraint>,
                         Constraint&&, const Constraint&>;
  for (In i = first; i != last; ++i) {
    Input_Reference constraint = *i;
    if (constraint.space_dimension() > dim) {
      std::ostringstream s;
      s << "PPL::PIP_Problem::"
        << "PIP_Problem(dim, first, last, p_vars):\n"
        << "range [first, last) contains a constraint having space "
        << "dimension == " << constraint.space_dimension()
        << " that exceeds this->space_dimension == " << dim << ".";
      throw std::invalid_argument(s.str());
    }
    if constexpr (std::is_same_v<decltype(*i), Constraint>) {
      if (constraint.representation() == SPARSE) {
        // Construct a valid empty row before transferring the owned value.
        // Allocation failure leaves the temporary untouched; swap is noexcept
        // and preserves its complete normalized state and representation.
        input_cs.emplace_back(SPARSE);
        input_cs.back().m_swap(constraint);
        continue;
      }
    }
    input_cs.push_back(constraint);
  }
  PPL_ASSERT(OK());
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_PIP_PROBLEM_TEMPLATES_HH)
