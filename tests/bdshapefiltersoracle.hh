/* Independent piecewise-rational models for bounded-difference filters.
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

#ifndef PPL_TEST_BD_SHAPE_FILTERS_ORACLE_HH
#define PPL_TEST_BD_SHAPE_FILTERS_ORACLE_HH 1

#include "checked_test_conversions.hh"
#include "bdshapeaffineoracle.hh"
#include <optional>
#include <sstream>
#include <stdexcept>

namespace BD_Shape_Filters_Oracle {

namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Halfspace;
using C::Halfspaces;
/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
using Pieces = std::vector<Halfspaces>;

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
struct Band {
  mpq_class lower, upper;
  bool open_lower = false, open_upper = false;
};

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
inline bool
empty(const Band& b) {
  return b.lower > b.upper ||
         (b.lower == b.upper && (b.open_lower || b.open_upper));
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
struct Form {
  Band constant;
  std::vector<Band> coefficients;
};

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
inline Band
point(int value) {
  return {value, value};
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
inline Form
zero(unsigned n) {
  return {point(0), std::vector<Band>(n, point(0))};
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
inline bool
empty(const Form& f) {
  if (empty(f.constant)) {
    return true;
  }
  return std::any_of(f.coefficients.begin(), f.coefficients.end(),
                     [](const Band& b) {
                       return empty(b);
                     });
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
struct Affine {
  std::vector<mpq_class> coefficients;
  mpq_class constant;
  bool open;
};

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
inline Affine
extremum(const Form& f, const std::vector<int>& sign, bool lower) {
  Affine result{std::vector<mpq_class>(sign.size()),
                lower ? f.constant.lower : f.constant.upper,
                lower ? f.constant.open_lower : f.constant.open_upper};
  for (unsigned i = 0; i < sign.size(); ++i) {
    if (sign[i] != 0) {
      const Band& b = f.coefficients[i];
      const bool use_lower = lower == (sign[i] > 0);
      result.coefficients[i] = use_lower ? b.lower : b.upper;
      result.open = result.open || (use_lower ? b.open_lower : b.open_upper);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
inline Halfspace
comparison(const Form& left, const Form& right, const std::vector<int>& sign,
           bool strict) {
  const Affine l = extremum(left, sign, true),
               r = extremum(right, sign, false);
  Halfspace h{l.coefficients, r.constant - l.constant,
              strict || l.open || r.open};
  for (unsigned i = 0; i < h.a.size(); ++i) {
    h.a[i] -= r.coefficients[i];
  }
  return h;
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
inline Pieces
guard(unsigned n, const Halfspaces& input, const Form& left,
      const Form& right, Relation_Symbol relation) {
  if (empty(left) || empty(right)) {
    return {};
  }
  unsigned count = 1;
  for (unsigned i = 0; i < n; ++i) {
    count *= 3;
  }
  Pieces result;
  for (unsigned code = 0; code < count; ++code) {
    unsigned rest = code;
    std::vector<int> signs(n);
    Halfspaces rows = input;
    for (unsigned i = 0; i < n; ++i) {
      signs[i] = int(rest % 3) - 1;
      rest /= 3;
      Halfspace side{std::vector<mpq_class>(n), 0, signs[i] != 0};
      side.a[i] = signs[i] > 0 ? -1 : 1;
      rows.push_back(side);
      if (signs[i] == 0) {
        side.a[i] = -1;
        rows.push_back(side);
      }
    }
    if (relation == NOT_EQUAL) {
      auto other = rows;
      rows.push_back(comparison(left, right, signs, true));
      other.push_back(comparison(right, left, signs, true));
      result.push_back(C::parallel_tighten(rows));
      result.push_back(C::parallel_tighten(other));
    } else {
      if (relation == EQUAL || relation == LESS_THAN ||
          relation == LESS_OR_EQUAL) {
        rows.push_back(comparison(left, right, signs, relation == LESS_THAN));
      }
      if (relation == EQUAL || relation == GREATER_THAN ||
          relation == GREATER_OR_EQUAL) {
        rows.push_back(
          comparison(right, left, signs, relation == GREATER_THAN));
      }
      result.push_back(C::parallel_tighten(rows));
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
inline bool
contains(unsigned n, const Halfspaces& actual, const Pieces& pieces) {
  for (const auto& piece : pieces) {
    if (!C::subset(n, piece, actual)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001135
  @verifies PPL-SPEC-001136
  @verifies PPL-SPEC-001139
*/
inline bool
equal(unsigned n, const Halfspaces& a, const Halfspaces& b) {
  return C::subset(n, a, b) && C::subset(n, b, a);
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
inline std::optional<Halfspace>
exact_unit_cut(unsigned n, const Form& left, const Form& right) {
  if (empty(left) || empty(right) || left.constant.open_lower ||
      left.constant.open_upper || right.constant.open_lower ||
      right.constant.open_upper) {
    return std::nullopt;
  }
  std::vector<mpq_class> a(n);
  unsigned left_count = 0, right_count = 0;
  for (unsigned i = 0; i < n; ++i) {
    const Band& l = left.coefficients[i];
    const Band& r = right.coefficients[i];
    for (const Band* b : {&l, &r}) {
      if (b->lower != b->upper || b->open_lower || b->open_upper ||
          (b->lower != 0 && b->lower != 1 && b->lower != -1)) {
        return std::nullopt;
      }
    }
    left_count += l.lower != 0;
    right_count += r.lower != 0;
    a[i] = l.lower - r.lower;
  }
  if (left_count > 1 || right_count > 1) {
    return std::nullopt;
  }
  const unsigned nonzero =
    PPL_Test::checked_integer_cast<unsigned>(std::count_if(a.begin(), a.end(), [](const mpq_class& v) {
      return v != 0;
    }));
  if (nonzero == 0 || nonzero > 2) {
    return std::nullopt;
  }
  if (nonzero == 2) {
    mpq_class sum = 0;
    for (const auto& v : a) {
      sum += v;
    }
    if (sum != 0) {
      return std::nullopt;
    }
  }
  return Halfspace{a, right.constant.upper - left.constant.lower, false};
}

/*!
  @verifies PPL-SPEC-001135
*/
inline C::Hull
cartesian_hull(unsigned n, const Halfspaces& rows) {
  C::Hull result{n, false, {}};
  for (unsigned i = 0; i < n; ++i) {
    std::vector<mpq_class> a(n);
    a[i] = 1;
    const auto range = C::project(n, rows, a);
    if (range.empty) {
      result.empty = true;
      result.bounds.clear();
      return result;
    }
    if (!range.axis.upper_infinite) {
      result.bounds.push_back({a, range.axis.upper, false});
    }
    a[i] = -1;
    if (!range.axis.lower_infinite) {
      result.bounds.push_back({a, -range.axis.lower, false});
    }
  }
  if (n == 0) {
    const auto range = C::project(0, rows, {});
    result.empty = range.empty;
  }
  return result;
}

// Decode the producer's numeric tokens without the PPL input routines.
/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001135
  @verifies PPL-SPEC-001136
  @verifies PPL-SPEC-001139
*/
inline mpq_class
decimal(const std::string& text) {
  const auto slash = text.find('/');
  if (slash != std::string::npos) {
    mpq_class value(mpz_class(text.substr(0, slash), 10),
                    mpz_class(text.substr(slash + 1), 10));
    value.canonicalize();
    return value;
  }
  std::string digits = text;
  long exponent = 0;
  const auto e = digits.find_first_of("eE");
  if (e != std::string::npos) {
    exponent = std::stol(digits.substr(e + 1));
    digits.resize(e);
  }
  const auto dot = digits.find('.');
  if (dot != std::string::npos) {
    exponent -= long(digits.size() - dot - 1);
    digits.erase(dot, 1);
  }
  if (!digits.empty() && digits[0] == '+') {
    digits.erase(0, 1);
  }
  mpz_class numerator(digits, 10), scale;
  mpz_ui_pow_ui(scale.get_mpz_t(), 10, std::abs(exponent));
  mpq_class value =
    exponent < 0 ? mpq_class(numerator, scale) : mpq_class(numerator * scale);
  value.canonicalize();
  return value;
}

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001135
  @verifies PPL-SPEC-001136
  @verifies PPL-SPEC-001139
*/
template <typename T>
Halfspaces
observe(const BD_Shape<T>& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  std::istringstream in(out.str());
  bool marked_empty = false;
  for (unsigned i = 0; i < 4; ++i) {
    std::string flag;
    if (!(in >> flag)) {
      throw std::logic_error("status framing");
    }
    marked_empty |= flag == "+EM";
  }
  unsigned m;
  if (!(in >> m) || m != value.space_dimension() + 1) {
    throw std::logic_error("matrix framing");
  }
  const unsigned n = m - 1;
  Halfspaces rows;
  for (unsigned i = 0; i < m; ++i) {
    for (unsigned j = 0; j < m; ++j) {
      std::string token;
      if (!(in >> token)) {
        throw std::logic_error("matrix payload");
      }
      if (token == "+inf") {
        continue;
      }
      Halfspace h{std::vector<mpq_class>(n), decimal(token), false};
      if (i) {
        h.a[i - 1] -= 1;
      }
      if (j) {
        h.a[j - 1] += 1;
      }
      rows.push_back(h);
    }
  }
  if (marked_empty) {
    rows.push_back({std::vector<mpq_class>(n), -1, false});
  }
  return rows;
}

} // namespace BD_Shape_Filters_Oracle
#endif // !defined(PPL_TEST_BD_SHAPE_FILTERS_ORACLE_HH)
