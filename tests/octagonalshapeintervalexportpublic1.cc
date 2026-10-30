/* Installed octagonal unary-bound export interface.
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
site: http://bugseng.com/products/ppl/ . */

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_OCTAGONAL_EXPORT_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {

struct Initialization {
  Initialization() {
#ifdef PPL_OCTAGONAL_EXPORT_MANUAL_INITIALIZATION
    initialize();
#endif
  }

  ~Initialization() {
#ifdef PPL_OCTAGONAL_EXPORT_MANUAL_INITIALIZATION
    finalize();
#endif
  }
};

template <typename T>
struct Destination {
  struct Bound {
    dimension_type variable;
    bool lower;
    T value;
  };

  std::vector<Bound> bounds;
  bool empty = false;

  dimension_type
  space_dimension() const {
    return 2;
  }

  void
  set_empty() {
    empty = true;
  }

  bool
  restrict_lower(dimension_type d, const T& b) {
    bounds.push_back({d, true, b});
    return true;
  }

  bool
  restrict_upper(dimension_type d, const T& b) {
    bounds.push_back({d, false, b});
    return true;
  }

  template <typename Other>
  bool
  restrict_lower(dimension_type, const Other&) = delete;
  template <typename Other>
  bool
  restrict_upper(dimension_type, const Other&) = delete;
};

/*! @verifies PPL-SPEC-001240 */
bool
public_unsigned_export() {
  const Variable x(0);
  for (int weight : {0, 1, 2, 3}) {
    Octagonal_Shape<unsigned char> source(1);
    source.add_constraint(2 * x >= -weight);
    source.add_constraint(x <= 2);
    Destination<unsigned char> dest;
    source.export_interval_constraints(dest);
    unsigned upper = 0, lower = 0;
    for (const auto& b : dest.bounds) {
      if (b.variable != 0) {
        return false;
      }
      if (b.lower) {
        ++lower;
        if (weight || b.value) {
          return false;
        }
      } else {
        ++upper;
        if (b.value != 2) {
          return false;
        }
      }
    }
    if (!source.OK() || dest.empty || upper == 0 ||
        bool(lower) != (weight == 0)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001240 */
bool
public_rational_export() {
  const Variable x(0), y(1);
  Octagonal_Shape<mpq_class> source(2);
  source.add_constraint(2 * x >= -3);
  source.add_constraint(x - y <= 1);
  source.add_constraint(2 * y <= 3);
  Destination<mpq_class> dest;
  source.export_interval_constraints(dest);
  if (!source.OK() || dest.empty) {
    return false;
  }
  bool seen[2][2] = {};
  for (const auto& b : dest.bounds) {
    if (b.variable >= 2) {
      return false;
    }
    seen[b.variable][b.lower] = true;
    const mpq_class expected =
      b.variable == 0 ? (b.lower ? mpq_class(-3, 2) : mpq_class(5, 2))
                      : (b.lower ? mpq_class(-5, 2) : mpq_class(3, 2));
    if (b.value != expected) {
      return false;
    }
  }
  return seen[0][0] && seen[0][1] && seen[1][0] && seen[1][1];
}
} // namespace

int
main() {
  Initialization initialized;
  try {
    if (public_unsigned_export() && public_rational_export()) {
      return 0;
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
  }
  return 1;
}
