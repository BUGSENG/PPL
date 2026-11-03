/* Independent generator-support and constructor-ownership fixtures.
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

#ifndef PPL_generatorconstructionfixture_hh
#define PPL_generatorconstructionfixture_hh 1

#include "bdshapeconversionoracle.hh"
#include <cfenv>
#include <cstdint>
#include <sstream>
#include <type_traits>

namespace Generator_Construction_Fixture {

using Kind = BD_Shape_Conversion_Oracle::Kind;
using BD_Shape_Conversion_Oracle::POINT;
using BD_Shape_Conversion_Oracle::CLOSURE;
using BD_Shape_Conversion_Oracle::LINE;
using BD_Shape_Conversion_Oracle::RAY;

//! Literal data are independent of the library's generator representation.
struct Vector {
  Kind kind;
  std::vector<mpz_class> coordinates;
  unsigned divisor = 1;
};
using Model = std::vector<Vector>;

inline Generator_System
system(unsigned n, Representation representation, const Model& model) {
  Generator_System gs(representation);
  gs.set_space_dimension(n);
  for (const auto& v : model) {
    Linear_Expression expression(representation);
    expression.set_space_dimension(v.coordinates.size());
    for (unsigned i = 0; i < v.coordinates.size(); ++i) {
      Coefficient c;
      assign_r(c, v.coordinates[i], ROUND_NOT_NEEDED);
      expression.set_coefficient(Variable(i), c);
    }
    gs.insert(v.kind == POINT ? point(expression, v.divisor)
              : v.kind == CLOSURE ? closure_point(expression, v.divisor)
              : v.kind == LINE ? line(expression) : ray(expression));
  }
  return gs;
}

template<class Value>
std::string record(const Value& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

inline mpz_class
coordinate(const Vector& v, int i) {
  return i >= 0 && static_cast<unsigned>(i) < v.coordinates.size()
    ? v.coordinates[static_cast<unsigned>(i)] : mpz_class(0);
}

struct Bound { bool infinite; mpq_class value; };

// At most two nonzero normal coefficients: exact support needs no PPL query.
inline Bound
support(const Model& model, int i, int si, int j, int sj) {
  Bound result{false, 0};
  bool first = true;
  for (const auto& v : model) {
    mpz_class numerator = si*coordinate(v, i) + sj*coordinate(v, j);
    mpq_class value(numerator, mpz_class(
        v.kind == POINT || v.kind == CLOSURE ? v.divisor : 1));
    value.canonicalize();
    if (v.kind == LINE || v.kind == RAY) {
      result.infinite |= v.kind == LINE ? value != 0 : value > 0;
    }
    else if (first || value > result.value) {
      result.value = value;
      first = false;
    }
  }
  return result;
}

// Large cases use dyadic coordinates, so decimal output is an exact observation.
inline mpq_class
decimal(std::string word) {
  if (word.find('/') != std::string::npos) {
    mpq_class result(word, 10);
    result.canonicalize();
    return result;
  }
  long exponent = 0;
  auto at = word.find_first_of("eE");
  if (at != std::string::npos) {
    exponent = std::stol(word.substr(at + 1));
    word.resize(at);
  }
  at = word.find('.');
  if (at != std::string::npos) {
    exponent -= static_cast<long>(word.size() - at - 1);
    word.erase(at, 1);
  }
  if (!word.empty() && word.front() == '+') word.erase(0, 1);
  mpz_class numerator(word, 10), scale;
  mpz_ui_pow_ui(scale.get_mpz_t(), 10,
               static_cast<unsigned long>(std::abs(exponent)));
  mpq_class result = exponent < 0 ? mpq_class(numerator, scale)
                                  : mpq_class(numerator*scale);
  result.canonicalize();
  return result;
}

template<class T>
bool entry(const std::string& word, const Bound& expected) {
  return expected.infinite ? word == "+inf"
    : word != "+inf" && decimal(word)
        == BD_Shape_Conversion_Oracle::upper_bound<T>(expected.value);
}

template<class T>
bool matches(const BD_Shape<T>& value, unsigned n, const Model& model) {
  std::istringstream in(record(value));
  std::string word;
  for (unsigned k = 0; k < 4; ++k) {
    if (!(in >> word) || word == "+EM") return false;
  }
  unsigned rows;
  if (!(in >> rows) || rows != n + 1 || value.space_dimension() != n)
    return false;
  for (unsigned i = 0; i <= n; ++i) {
    for (unsigned j = 0; j <= n; ++j) {
      if (!(in >> word)) return false;
      if (i == j) {
        if (word != "+inf") return false;
      }
      else if (!entry<T>(word, support(model, static_cast<int>(i)-1, -1,
                                      static_cast<int>(j)-1, 1))) return false;
    }
  }
  return true;
}

template<class T>
bool matches(const Octagonal_Shape<T>& value, unsigned n, const Model& model) {
  std::istringstream in(record(value));
  std::string word;
  unsigned dimension, rows;
  if (!(in >> word >> dimension) || word != "space_dim" || dimension != n
      || value.space_dimension() != n) return false;
  for (unsigned k = 0; k < 3; ++k) {
    if (!(in >> word) || word == "+EM") return false;
  }
  if (!(in >> rows) || rows != n) return false;
  for (unsigned i = 0; i < 2*n; ++i) {
    for (unsigned j = 0; j < i + 2 - i%2; ++j) {
      if (!(in >> word)) return false;
      if (i == j) {
        if (word != "+inf") return false;
      }
      else if (!entry<T>(word, support(model, static_cast<int>(i/2),
                                      i%2 ? 1 : -1,
                                      static_cast<int>(j/2), j%2 ? -1 : 1)))
        return false;
    }
  }
  return true;
}

inline std::vector<mpz_class>
point_vector(unsigned n, unsigned pattern) {
  if (pattern == 0) return {}; // Implicit zero tail is intentional.
  if (pattern == 2) {
    std::vector<mpz_class> values(n ? n/2 + 1 : 0);
    if (n) values[n/2] = -1;
    return values;
  }
  std::vector<mpz_class> values(n);
  for (unsigned i = 0; i < n; ++i)
    values[i] = static_cast<int>(2*(i%4)) - 3;
  return values;
}

inline Model
points(unsigned n, unsigned pattern, bool several) {
  auto a = point_vector(n, pattern);
  if (!several) return {{POINT, a, 2}};
  auto b = point_vector(n, 2);
  auto c = a;
  for (auto& v : c) v = -v;
  // A closure point deliberately initializes the matrix before any point.
  return {{CLOSURE, a, 2}, {POINT, b, 2}, {POINT, c, 2}};
}

template<class Shape>
bool point_cases() {
  for (unsigned n : {0u, 1u, 2u, 63u, 64u, 65u, 128u}) {
    for (Representation rep : {DENSE, SPARSE}) {
      for (unsigned pattern : {0u, 1u, 2u}) {
        for (bool several : {false, true}) {
          const auto model = points(n, pattern, several);
          auto gs = system(n, rep, model);
          const auto before = record(gs);
          Shape value(gs);
          if (!matches(value, n, model) || record(gs) != before) return false;
        }
      }
    }
  }
  return true;
}

template<class Shape>
bool source_lifetime() {
  for (Representation rep : {DENSE, SPARSE}) {
    const auto model = points(65, 1, true);
    std::unique_ptr<Shape> value;
    {
      auto gs = system(65, rep, model);
      value.reset(new Shape(gs));
      gs.clear();
      gs.set_space_dimension(1);
      gs.insert(point(Variable(0)));
    }
    if (!matches(*value, 65, model)) return false;
  }
  return true;
}

class Floating_Environment {
  std::fenv_t saved;
public:
  Floating_Environment() { std::fegetenv(&saved); }
  ~Floating_Environment() { std::fesetenv(&saved); }
};

template<class Shape>
bool floating_state() {
  const auto model = points(64, 1, true);
  for (Representation rep : {DENSE, SPARSE}) {
    auto gs = system(64, rep, model);
    Floating_Environment restore;
    std::feclearexcept(FE_ALL_EXCEPT);
    std::feraiseexcept(FE_DIVBYZERO);
    const int mode = std::fegetround(), flags = std::fetestexcept(FE_ALL_EXCEPT);
    Shape value(gs);
    if (std::fegetround() != mode || std::fetestexcept(FE_ALL_EXCEPT) != flags)
      return false;
  }
  return true;
}

template<class Shape>
bool direction_cases() {
  for (unsigned n : {1u, 3u, 64u, 128u}) {
    for (Representation rep : {DENSE, SPARSE}) {
      for (unsigned position : {0u, n/2, n-1}) {
        for (int sign : {-1, 1}) {
          for (Kind kind : {LINE, RAY}) {
            auto direction = std::vector<mpz_class>(position+1);
            direction[position] = sign;
            Model model{{POINT, point_vector(n, 1)}, {kind, direction}};
            auto gs = system(n, rep, model);
            const auto before = record(gs);
            Shape value(gs);
            if (!matches(value, n, model) || record(gs) != before) return false;
          }
        }
      }
      if (n > 1) {
        for (int sign : {-1, 1}) {
          auto direction = std::vector<mpz_class>(n);
          direction[0] = 1;
          direction[n-1] = sign;
          for (Kind kind : {LINE, RAY}) {
            Model model{{POINT, point_vector(n, 1)}, {kind, direction}};
            auto gs = system(n, rep, model);
            Shape value(gs);
            if (!matches(value, n, model)) return false;
          }
        }
      }
    }
  }
  return true;
}

} // namespace Generator_Construction_Fixture
#endif
