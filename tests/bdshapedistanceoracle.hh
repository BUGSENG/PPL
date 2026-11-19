/* Independent rational models for bounded-difference values.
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

#ifndef PPL_TEST_BD_SHAPE_DISTANCE_ORACLE_HH
#define PPL_TEST_BD_SHAPE_DISTANCE_ORACLE_HH 1

#include "bdshapeconversionoracle.hh"
#include <optional>
#include <sstream>
#include <string>

namespace BD_Shape_Distance_Oracle {

namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Halfspace;
using C::Halfspaces;

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001145
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
struct Table {
  unsigned dimension = 0;
  bool marked_empty = false;
  std::vector<std::optional<mpq_class>> entries;
};

/*!
  @verifies PPL-SPEC-001145
*/
inline mpq_class
decimal(std::string text) {
  const auto slash = text.find('/');
  if (slash != std::string::npos) {
    mpq_class value(mpz_class(text.substr(0, slash), 10),
                    mpz_class(text.substr(slash + 1), 10));
    value.canonicalize();
    return value;
  }
  long exponent = 0;
  const auto e = text.find_first_of("eE");
  if (e != std::string::npos) {
    exponent = std::stol(text.substr(e + 1));
    text.resize(e);
  }
  const auto dot = text.find('.');
  if (dot != std::string::npos) {
    exponent -= long(text.size() - dot - 1);
    text.erase(dot, 1);
  }
  if (!text.empty() && text[0] == '+') {
    text.erase(0, 1);
  }
  mpz_class numerator(text, 10), scale;
  mpz_ui_pow_ui(scale.get_mpz_t(), 10, std::abs(exponent));
  mpq_class value =
    exponent < 0 ? mpq_class(numerator, scale) : mpq_class(numerator * scale);
  value.canonicalize();
  return value;
}

/*!
  @verifies PPL-SPEC-001145
*/
template <class T>
Table
observe(const BD_Shape<T>& value) {
  std::ostringstream text;
  value.ascii_dump(text);
  std::istringstream in(text.str());
  Table result;
  for (unsigned k = 0; k != 4; ++k) {
    std::string flag;
    if (!(in >> flag)) {
      throw std::logic_error("status framing");
    }
    result.marked_empty |= flag == "+EM";
  }
  unsigned m;
  if (!(in >> m) || m != value.space_dimension() + 1) {
    throw std::logic_error("matrix framing");
  }
  result.dimension = m - 1;
  result.entries.resize(m * m);
  for (auto& entry : result.entries) {
    std::string token;
    if (!(in >> token)) {
      throw std::logic_error("matrix entry");
    }
    if (token != "+inf") {
      entry = decimal(token);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001145
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
inline Halfspaces
meaning(const Table& table) {
  const unsigned n = table.dimension, m = n + 1;
  Halfspaces result;
  if (table.marked_empty) {
    return {{std::vector<mpq_class>(n), -1, false}};
  }
  for (unsigned i = 0; i < m; ++i) {
    for (unsigned j = 0; j < m; ++j) {
      if (table.entries[i * m + j]) {
        Halfspace row{std::vector<mpq_class>(n), *table.entries[i * m + j],
                      false};
        if (i) {
          row.a[i - 1] -= 1;
        }
        if (j) {
          row.a[j - 1] += 1;
        }
        result.push_back(row);
      }
    }
  }
  return result;
}

/* @verifies PPL-SPEC-001145 */
inline bool
empty(const Table& t) {
  return C::project(t.dimension, meaning(t),
                    std::vector<mpq_class>(t.dimension))
    .empty;
}

/* @verifies PPL-SPEC-001145 */
inline Table
canonical(unsigned n, const Halfspaces& rows) {
  const unsigned m = n + 1;
  Table result{n, C::project(n, rows, std::vector<mpq_class>(n)).empty,
               std::vector<std::optional<mpq_class>>(m * m)};
  if (result.marked_empty) {
    return result;
  }
  for (unsigned i = 0; i < m; ++i) {
    for (unsigned j = 0; j < m; ++j) {
      if (i != j) {
        std::vector<mpq_class> a(n);
        if (i) {
          a[i - 1] -= 1;
        }
        if (j) {
          a[j - 1] += 1;
        }
        const auto range = C::project(n, rows, a);
        if (!range.axis.upper_infinite) {
          result.entries[i * m + j] = range.axis.upper;
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001145
*/
inline Table
canonical(const Table& t) {
  return canonical(t.dimension, meaning(t));
}

/*!
  @verifies PPL-SPEC-001145
*/
inline bool
same_set(const Table& x, const Table& y) {
  return x.dimension == y.dimension &&
         C::subset(x.dimension, meaning(x), meaning(y)) &&
         C::subset(x.dimension, meaning(y), meaning(x));
}

/*!
  @verifies PPL-SPEC-001145
*/
inline bool
same_table(const Table& x, const Table& y) {
  return x.dimension == y.dimension && empty(x) == empty(y) &&
         (empty(x) || x.entries == y.entries);
}

/*!
  @verifies PPL-SPEC-001145
  @verifies PPL-SPEC-001230
*/
struct Norms {
  bool compatible = true, infinite = false;
  mpq_class sum = 0, squares = 0, maximum = 0;
};

/*!
  @verifies PPL-SPEC-001145
*/
inline Norms
norms(const Table& x, const Table& y) {
  Norms result;
  if (x.dimension != y.dimension) {
    result.compatible = false;
    return result;
  }
  const bool xe = empty(x), ye = empty(y);
  if (xe || ye) {
    result.infinite = xe != ye;
    return result;
  }
  for (std::size_t k = 0; k < x.entries.size(); ++k) {
    const auto& a = x.entries[k];
    const auto& b = y.entries[k];
    if (bool(a) != bool(b)) {
      result.infinite = true;
      return result;
    }
    if (a) {
      mpq_class d = *a - *b;
      if (d < 0) {
        d = -d;
      }
      result.sum += d;
      result.squares += d * d;
      if (d > result.maximum) {
        result.maximum = d;
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001145
  @verifies PPL-SPEC-001230
*/
template <class T>
bool
result_bound(const Checked_Number<T, Extended_Number_Policy>& value,
             const Norms& n, unsigned metric, Rounding_Dir dir,
             bool exact_linear = false) {
  if (n.infinite) {
    return is_plus_infinity(value);
  }
  if (is_not_a_number(value) || is_plus_infinity(value) ||
      is_minus_infinity(value)) {
    return false;
  }
  mpq_class q;
  assign_r(q, value, ROUND_NOT_NEEDED);
  if (metric == 1) {
    return round_up(dir) ? q >= 0 && q * q >= n.squares
                         : q <= 0 || q * q <= n.squares;
  }
  const mpq_class wanted = metric == 0 ? n.sum : n.maximum;
  return exact_linear    ? q == wanted
         : round_up(dir) ? q >= wanted
                         : q <= wanted;
}
} // namespace BD_Shape_Distance_Oracle
#endif // !defined(PPL_TEST_BD_SHAPE_DISTANCE_ORACLE_HH)
