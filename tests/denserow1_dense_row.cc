/* Compile Dense_Row allocation sites into the test executable.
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

// Some linkers do not interpose the executable's replacement operator new
// in a shared library.  Compile the unchanged implementation here so that
// the row tests can inject allocation failures on those platforms too.
#include "../src/Dense_Row.cc"

/* @verifies PPL-SPEC-000284 */
void
exercise_dense_capacity_copy(const Parma_Polyhedra_Library::Dense_Row& donor,
                             Parma_Polyhedra_Library::dimension_type capacity);

// An unused inline copy can be removed by an optimizing compiler. Publish
// its owned storage through a volatile observer so allocation-failure tests
// exercise the copy operation even for trivial checked coefficients.
#if defined(__GNUC__)
__attribute__((__noinline__))
#endif
void
exercise_dense_capacity_copy(const Parma_Polyhedra_Library::Dense_Row& donor,
                             Parma_Polyhedra_Library::dimension_type capacity) {
  Parma_Polyhedra_Library::Dense_Row copied(donor, capacity);
  [[maybe_unused]] static const Parma_Polyhedra_Library::Coefficient*
    volatile observed;
  observed = copied.size() == 0 ? nullptr : &copied[0];
}
