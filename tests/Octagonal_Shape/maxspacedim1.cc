/* Test Octagonal_Shape::max_space_dimension().
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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

#include "ppl_test.hh"

namespace {

/*!
    @verifies PPL-SPEC-001147
*/
bool
coefficient_storage_width_orders_maximum_space_dimensions() {
  nout << Octagonal_Shape<signed char>::max_space_dimension()
       << " (signed char)"
       << endl
       << Octagonal_Shape<short>::max_space_dimension() << " (short)"
       << endl
       << Octagonal_Shape<int>::max_space_dimension() << " (int)"
       << endl
       << Octagonal_Shape<long>::max_space_dimension() << " (long)"
       << endl
       << Octagonal_Shape<long long>::max_space_dimension() << " (long long)"
       << endl
#if PPL_SUPPORTED_FLOAT
       << Octagonal_Shape<float>::max_space_dimension() << " (float)"
       << endl
#endif
#if PPL_SUPPORTED_DOUBLE
       << Octagonal_Shape<double>::max_space_dimension() << " (double)"
       << endl
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
       << Octagonal_Shape<long double>::max_space_dimension()
       << " (long double)"
       << endl
#endif
       << Octagonal_Shape<mpz_class>::max_space_dimension() << " (mpz_class)"
       << endl
       << Octagonal_Shape<mpq_class>::max_space_dimension() << " (mpq_class)"
       << endl;

  if (Octagonal_Shape<signed char>::max_space_dimension()
      < Octagonal_Shape<short>::max_space_dimension())
    return false;

  if (Octagonal_Shape<short>::max_space_dimension()
      < Octagonal_Shape<int>::max_space_dimension())
    return false;

  if (Octagonal_Shape<int>::max_space_dimension()
      < Octagonal_Shape<long>::max_space_dimension())
    return false;

  if (Octagonal_Shape<long>::max_space_dimension()
      < Octagonal_Shape<long long>::max_space_dimension())
    return false;

#if PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE
  if (Octagonal_Shape<float>::max_space_dimension()
      < Octagonal_Shape<double>::max_space_dimension())
    return false;
#endif

#if PPL_SUPPORTED_DOUBLE && PPL_SUPPORTED_LONG_DOUBLE
  if (Octagonal_Shape<double>::max_space_dimension()
      < Octagonal_Shape<long double>::max_space_dimension())
    return false;
#endif

  if (2*Octagonal_Shape<mpz_class>::max_space_dimension()
      < Octagonal_Shape<mpq_class>::max_space_dimension())
    return false;

  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(coefficient_storage_width_orders_maximum_space_dimensions);
END_MAIN

