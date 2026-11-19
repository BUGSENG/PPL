/* Random_Number_Generator class declaration.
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

#ifndef PPL_Random_Number_Generator_defs_hh
#define PPL_Random_Number_Generator_defs_hh 1

namespace Parma_Polyhedra_Library {

/*!
  @verifies PPL-SPEC-000423
*/
class Random_Number_Generator {
public:
  /* @verifies PPL-SPEC-000423 */
  Random_Number_Generator();

  /* @verifies PPL-SPEC-000423 */
  explicit Random_Number_Generator(unsigned long seed);

  /* @verifies PPL-SPEC-000423 */
  template <typename T>
  void get(T& x, unsigned int info);

private:
  gmp_randclass rand;
  unsigned int max_bits;
};

} // namespace Parma_Polyhedra_Library

#include "Random_Number_Generator_inlines.hh"

#endif // !defined(PPL_Random_Number_Generator_defs_hh)
