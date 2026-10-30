/* Independent extended-value and infinitesimal-cut boundary models.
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

#ifndef PPL_TEST_INTERVAL_BOUNDARY_ORACLE_HH
#define PPL_TEST_INTERVAL_BOUNDARY_ORACLE_HH 1

#include <gmpxx.h>
#include <cmath>
#include <limits>
#include <string>
#include <type_traits>

namespace Interval_Boundary_Oracle {

struct Cut {
  int infinity = 0;
  mpq_class value = 0;
  int rank = 0;
};

inline int
compare(const Cut& a, const Cut& b) {
  if (a.infinity != b.infinity) {
    return a.infinity < b.infinity ? -1 : 1;
  }
  if (a.infinity == 0 && a.value != b.value) {
    return a.value < b.value ? -1 : 1;
  }
  return a.rank < b.rank ? -1 : a.rank > b.rank ? 1 : 0;
}

inline int
value_sign(const Cut& a) {
  if (a.infinity) {
    return a.infinity;
  }
  return a.value < 0 ? -1 : a.value > 0 ? 1 : 0;
}

inline std::string
scalar_record(const mpq_class& x) {
  return x.get_num().get_str() + "/" + x.get_den().get_str();
}

inline std::string
scalar_record(const mpz_class& x) {
  return x.get_str();
}

template <typename T>
std::string
scalar_record(const T& x) {
  if constexpr (std::is_integral<T>::value) {
    return std::to_string(x);
  } else {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(&x);
    return std::string(reinterpret_cast<const char*>(p), sizeof(T));
  }
}

template <typename T, typename Policy>
std::string
scalar_record(const Parma_Polyhedra_Library::Checked_Number<T, Policy>& x) {
  return scalar_record(x.raw_value());
}
} // namespace Interval_Boundary_Oracle
#endif // !defined(PPL_TEST_INTERVAL_BOUNDARY_ORACLE_HH)
