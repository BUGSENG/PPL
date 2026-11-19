/* Congruence refinement and equality-extraction checks.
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
site: https://bugseng.com/ppl . */

#include <ppl.hh>
#include <cstdio>
#include <cstdlib>

namespace {

using namespace Parma_Polyhedra_Library;

/* @verifies PPL-SPEC-001245
   @verifies PPL-SPEC-001274
   @verifies PPL-SPEC-001275
   @verifies PPL-SPEC-001276 */
Grid
build(unsigned dim, unsigned kind, unsigned mode, unsigned history,
      Representation storage, int modulus) {
  Variable x(0), y(1);
  Congruence_System rows(dim, storage);
  if (dim > 1) {
    rows.insert((y == 2) / 0);
  }
  if (kind == 0) {
    rows.insert((2 * x %= 1) / modulus);
  }
  if (kind == 1) {
    rows.insert((x %= 0) / modulus);
    rows.insert((x %= 1) / modulus);
  }
  if (kind == 2) {
    rows.insert((Linear_Expression(0) %= 1) / modulus);
  }
  if (kind == 3) {
    rows.insert((x == 0) / 0);
    rows.insert((x == 1) / 0);
  }
  if (kind == 5) {
    rows.insert((2 * x == 1) / 0);
  }
  Grid g(dim);
  if (mode == 0) {
    g = Grid(rows);
  }
  if (mode == 6) {
    g.grid_generators();
  }
  if (mode == 1 || mode == 6) {
    for (const auto& row : rows) {
      g.add_congruence(row);
    }
  }
  if (mode == 2) {
    g.add_congruences(rows);
  }
  if (mode == 3) {
    g.add_recycled_congruences(rows);
  }
  if (mode == 4) {
    for (const auto& row : rows) {
      g.refine_with_congruence(row);
    }
  }
  if (mode == 5) {
    g.refine_with_congruences(rows);
  }
  if (history == 1) {
    g.grid_generators();
  }
  if (history == 2) {
    g.minimized_congruences();
  }
  return g;
}
} // namespace

/*! Independent affine hulls for every congruence insertion/refinement route.
 * @verifies PPL-SPEC-001274
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 * @verifies PPL-SPEC-001280
 */
int
main() {
  unsigned pass = 0, fail = 0, rawpass = 0, rawfail = 0, minpass = 0,
           minfail = 0;
  for (unsigned dim : {1, 2, 3}) {
    for (unsigned kind = 0; kind < 6; ++kind) {
      for (unsigned mode = 0; mode < 7; ++mode) {
        for (unsigned history = 0; history < 3; ++history) {
          for (auto storage : {DENSE, SPARSE}) {
            for (int modulus : {2, 3, 5}) {
              for (bool minimized : {false, true}) {
                Grid g = build(dim, kind, mode, history, storage, modulus);
                const auto cs =
                  minimized ? g.minimized_constraints() : g.constraints();
                Grid expected(dim, kind >= 1 && kind <= 3 ? EMPTY : UNIVERSE);
                if (!(kind >= 1 && kind <= 3)) {
                  if (dim > 1) {
                    expected.add_congruence((Variable(1) == 2) / 0);
                  }
                  if (kind == 5) {
                    expected.add_congruence((2 * Variable(0) == 1) / 0);
                  }
                }
                const bool ok =
                  cs.space_dimension() == dim && Grid(cs) == expected;
                if (ok) {
                  ++pass;
                  if (minimized) {
                    ++minpass;
                  } else {
                    ++rawpass;
                  }
                } else {
                  ++fail;
                  if (minimized) {
                    ++minfail;
                  } else {
                    ++rawfail;
                  }
                  if (fail <= 8) {
                    std::fprintf(
                      stderr,
                      "FAIL dim%u kind%u mode%u history%u storage%u "
                      "modulus%d minimized%u\n",
                      dim, kind, mode, history, unsigned(storage), modulus,
                      unsigned(minimized));
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  std::printf("pass%u fail%u raw_pass%u raw_fail%u min_pass%u min_fail%u\n",
              pass, fail, rawpass, rawfail, minpass, minfail);
  return fail ? 1 : 0;
}
