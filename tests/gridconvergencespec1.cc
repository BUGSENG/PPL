/* Grid widening and convergence-certificate checks.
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

#include <ppl.hh>
using namespace Parma_Polyhedra_Library;
#include "gridrelationoracle.hh"
#include <cstdio>
#include <exception>
#include <iostream>
#include <vector>

namespace {

namespace R = Grid_Relation_Oracle;

/*! Ascending iterations stabilize with finite delay even when the current
 * description selects a different widening strategy on successive calls.
 * @verifies PPL-SPEC-001309
 * @verifies PPL-SPEC-001311
 */
bool
alternating_cache_strategies_converge() {
  const Variable x(0), y(1);
  // Scale every iterate by diag(1/8, 1/3) in checked-int8. The seven
  // horizontal periods are then 8, 4, 2, 1, 1/2, 1/4, 1/8: all six
  // strict ascents remain, with room for pivot comparison products.
  const int horizontal_divisor = R::small_coefficients ? 8 : 1;
  const int vertical_period = R::small_coefficients ? 1 : 3;
  for (unsigned history = 0; history < 3; ++history) {
    for (unsigned delay : {0, 1}) {
      Grid state(2, EMPTY);
      unsigned tokens = delay;
      for (unsigned step = 0; step < 10; ++step) {
        Grid_Generator_System rows;
        rows.insert(grid_point(0 * x + 0 * y));
        rows.insert(parameter((1U << (step < 6 ? 6 - step : 0)) * x,
                              horizontal_divisor));
        rows.insert(parameter(vertical_period * y));
        Grid current(state);
        current.upper_bound_assign(Grid(rows));
        Grid previous(state);
        const Grid entry(current);
        const unsigned strategy = (history + step) % 3;
        current = strategy == 0 ? Grid(current.congruences())
                                : Grid(current.grid_generators());
        previous = strategy == 1 ? Grid(previous.grid_generators())
                                 : Grid(previous.congruences());
        const unsigned old_tokens = tokens;
        current.widening_assign(previous, &tokens);
        if (!current.contains(entry) || tokens > old_tokens) {
          return false;
        }
        if (!state.is_empty() && entry != state && old_tokens == 0 &&
            Grid_Certificate(state).compare(current) != 1) {
          return false;
        }
        if (step >= 8 && current != state) {
          return false;
        }
        state = current;
      }
    }
  }
  return true;
}
} // namespace

/*! Named empty-limit widening and independent certificate ranks.
 * @verifies PPL-SPEC-001310
 * @verifies PPL-SPEC-001311
 */
int
main() try {
  if (!alternating_cache_strategies_converge()) {
    return 4;
  }
  Grid_Certificate zero, copy(zero), assigned;
  assigned = copy;
  if (zero.compare(Grid()) != 0 || assigned.compare(zero) != 0 ||
      !zero.OK()) {
    return 3;
  }
  unsigned checks = 0, mismatches = 0, certificate_checks = 0;
  const Variable x(0), y(1);
  std::vector<Grid_Generator_System> systems;
  // This matrix also exercises the widening's coefficient/modulus
  // cross-products. Keep them representable in the checked-int8 profile;
  // half-integer phases and nonzero shears remain in both profiles.
  const int max_period = R::small_coefficients ? 2 : 4;
  for (int a = 1; a <= max_period; ++a) {
    for (int c = 1; c <= max_period; ++c) {
      for (int b = 0; b < a; ++b) {
        for (int phase : {0, 1}) {
          Grid_Generator_System rows;
          rows.insert(grid_point(phase * x, 2));
          rows.insert(parameter(a * x));
          rows.insert(parameter(b * x + c * y));
          systems.push_back(rows);
        }
      }
    }
  }
  for (unsigned i = 0; i < systems.size(); ++i) {
    for (unsigned j = 0; j < systems.size(); ++j) {
      const Grid current(systems[i]), previous(systems[j]);
      if (!current.contains(previous)) {
        continue;
      }
      // Restore generator-only histories after the containment query.
      Grid named(systems[i]), named_old(systems[j]), limited(systems[i]),
        limited_old(systems[j]);
      named.congruence_widening_assign(named_old);
      Congruence_System none;
      limited.limited_congruence_extrapolation_assign(limited_old, none);
      ++checks;
      if (limited != named) {
        ++mismatches;
        if (mismatches <= 2) {
          std::cerr << "Empty-limit mismatch " << i << "," << j << "\n";
          current.ascii_dump(std::cerr);
          previous.ascii_dump(std::cerr);
          limited.ascii_dump(std::cerr);
          named.ascii_dump(std::cerr);
        }
      }
    }
  }
  const auto ps = R::products();
  for (auto a : ps) {
    for (auto b : ps) {
      if (!R::empty(a) && !R::empty(b)) {
        for (unsigned history = 0; history < 6; ++history) {
          Grid first = R::value(a, false, history),
               second = R::value(b, false, (history + 1) % 6);
          const Grid_Certificate ca(first), cb(second);
          const int ea = int(a.first.kind == 'P') + int(a.second.kind == 'P'),
                    eb = int(b.first.kind == 'P') + int(b.second.kind == 'P'),
                    pa = int(a.first.kind == 'Z') +
                         int(a.second.kind == 'Z') + 1,
                    pb = int(b.first.kind == 'Z') +
                         int(b.second.kind == 'Z') + 1;
          const int wanted = ea != eb   ? (ea > eb ? 1 : -1)
                             : pa == pb ? 0
                             : pa > pb  ? 1
                                        : -1;
          if (ca.compare(cb) != wanted || ca.compare(second) != wanted ||
              ca.is_stabilizing(second) != (wanted == 1) ||
              Grid_Certificate::Compare()(ca, cb) != (wanted == 1)) {
            return 2;
          }
          ++certificate_checks;
        }
      }
    }
  }
  std::printf("empty_limit_checks %u mismatches %u certificate_checks %u\n",
              checks, mismatches, certificate_checks);
  return mismatches ? 1 : 0;
}
catch (const std::exception& e) {
  std::fprintf(stderr, "EXCEPTION %s\n", e.what());
  return 5;
}
