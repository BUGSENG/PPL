/* Coefficient and reference-arithmetic support for MIP regression tests.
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

#ifndef PPL_MIP_COEFFICIENT_TEST_HH
#define PPL_MIP_COEFFICIENT_TEST_HH

#include "ppl_test.hh"
#include <stdexcept>

namespace MIP_Coefficient_Test {

/*! \brief Supplies an exact integer for independent reference arithmetic.

    GMP coefficients are borrowed and must remain alive during use. Bounded
    coefficients produce an independent \c mpz_class before any arithmetic.
*/
/*!
  @verifies PPL-SPEC-001479
*/
inline decltype(auto)
integer(Parma_Polyhedra_Library::Coefficient_traits::const_reference value) {
#ifdef PPL_GMP_INTEGERS
  return (value);
#else
  mpz_class result;
  Parma_Polyhedra_Library::assign_r(result, value,
                                  Parma_Polyhedra_Library::ROUND_NOT_NEEDED);
  return result;
#endif
}

/*! \brief Applies the completion profile of a fixed regression fixture.

    A narrower checked profile may return the fixture's result or report
    overflow. Wider profiles preserve every result and exception. A narrower
    native profile is reported as skipped before invoking the fixture.

  @verifies PPL-SPEC-001476
*/
template <unsigned Required_Bits, typename Test>
auto
coefficient_case([[maybe_unused]] Test test) {
#ifdef PPL_NATIVE_INTEGERS
  if constexpr (PPL_COEFFICIENT_BITS < Required_Bits) {
    return [] {
      nout << "SKIP: fixture requires at least " << Required_Bits
           << " native coefficient bits\n";
      return true;
    };
  }
  else {
    return [test] { return test(); };
  }
#else
  return [test] {
#ifdef PPL_CHECKED_INTEGERS
    if constexpr (PPL_COEFFICIENT_BITS < Required_Bits) {
      try {
        return test();
      }
      catch (const std::overflow_error& e) {
        nout << "Allowed checked overflow below fixture profile: "
             << e.what() << '\n';
        return true;
      }
    }
    else {
      return test();
    }
#else
    return test();
#endif
  };
#endif
}

} // namespace MIP_Coefficient_Test

#define DO_TEST_COEFFICIENT_PROFILE(test, bits) \
  do { \
    ANNOUNCE_TEST(test); \
    const auto profile_case = MIP_Coefficient_Test::coefficient_case<bits>(test); \
    RUN_TEST(profile_case); \
    if (!succeeded) { \
      failed_tests.push_back(#test); \
    } \
  } while (false)

#endif
