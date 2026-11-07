/* Test public iterator-constructor admission.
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

#include <ppl.hh>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

template <class Exception, class Action>
bool
rejects(Action action) {
  try {
    action();
  } catch (const Exception&) {
    return true;
  }
  return false;
}

template <class Range>
Range
range(std::initializer_list<Constraint> cs) {
  Range r;
  for (const auto& c : cs) {
    if constexpr (std::is_same_v<Range, std::vector<Constraint>>) {
      r.push_back(c);
    } else {
      r.insert(c);
    }
  }
  return r;
}

template <class Range, bool Const>
bool
profile() {
  const Variable x(0), y(1);
  auto good = range<Range>({x >= 0});
  auto strict = range<Range>({x >= 0, x > 0});
  auto oversized = range<Range>({x >= 0, y >= 0});
  Range empty;
  auto first = [](auto& r) {
    if constexpr (Const) {
      return std::as_const(r).begin();
    } else {
      return r.begin();
    }
  };
  auto last = [](auto& r) {
    if constexpr (Const) {
      return std::as_const(r).end();
    } else {
      return r.end();
    }
  };
  const auto maximum = MIP_Problem::max_space_dimension();
  if (maximum == std::numeric_limits<dimension_type>::max()) {
    return false;
  }
  for (bool integer_overload : {false, true}) {
    auto construct = [&](dimension_type n, auto& rows,
                         const Variables_Set& vars,
                         const Linear_Expression& objective) {
      if (integer_overload) {
        return MIP_Problem(n, first(rows), last(rows), vars, objective,
                           MAXIMIZATION);
      }
      return MIP_Problem(n, first(rows), last(rows), objective, MAXIMIZATION);
    };
    if (!construct(1, good, Variables_Set(), Linear_Expression(0))
           .is_satisfiable()) {
      return false;
    }
    if (!rejects<std::length_error>([&] {
          construct(maximum + 1, empty, Variables_Set(),
                    Linear_Expression(0));
        })) {
      return false;
    }
    if (!rejects<std::invalid_argument>([&] {
          construct(1, good, Variables_Set(), Linear_Expression(y));
        })) {
      return false;
    }
    if (!rejects<std::invalid_argument>([&] {
          construct(1, strict, Variables_Set(), Linear_Expression(0));
        })) {
      return false;
    }
    if (!rejects<std::invalid_argument>([&] {
          construct(1, oversized, Variables_Set(), Linear_Expression(0));
        })) {
      return false;
    }
    if (integer_overload && !rejects<std::invalid_argument>([&] {
          construct(1, good, Variables_Set(y), Linear_Expression(0));
        })) {
      return false;
    }
  }
  return std::distance(first(good), last(good)) == 1 &&
         std::distance(first(strict), last(strict)) == 2 &&
         std::distance(first(oversized), last(oversized)) == 2;
}

/*! \brief Checks both iterator-constructor overloads and their input bounds.
  @verifies PPL-SPEC-001469 Checks valid inputs, excessive dimensions,
  oversized objectives and constraints, strict inequalities and invalid
  integer-coordinate subsets through the common iterator types.
*/
bool
iterator_constructor_admission_profiles() {
  return profile<std::vector<Constraint>, false>() &&
         profile<std::vector<Constraint>, true>() &&
         profile<Constraint_System, true>();
}

} // namespace

int
main() {
  const bool ok = iterator_constructor_admission_profiles();
  std::cout << (ok ? "PASS" : "FAIL") << '\n';
  return ok ? 0 : 1;
}
