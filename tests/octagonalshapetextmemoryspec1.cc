/* Octagonal presentation, records, owned memory and invariants.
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

#include "ppl_test.hh"
#include "boxallocationfixture.hh"
#include <array>
#include <cstdint>
#include <locale>
#include <optional>
#include <sstream>
#include <streambuf>
#include <string>
#include <type_traits>
#include <vector>
#include <cfenv>
#include "floatingtestoracle.hh"

namespace Parma_Polyhedra_Library {

struct Octagonal_Shape_Status_Test_Access {
  /* @verifies PPL-SPEC-001227
     @verifies PPL-SPEC-001229
     @verifies PPL-SPEC-001234
     @verifies PPL-SPEC-001235 */
  template <typename T>
  static memory_size_type
  payload(const Octagonal_Shape<T>& value) {
    memory_size_type bytes = 0;
    if constexpr (std::is_same_v<T, mpq_class>) {
      for (auto i = value.matrix.element_begin(),
                end = value.matrix.element_end();
           i != end; ++i) {
        const auto raw = i->raw_value().get_mpq_t();
        bytes += (raw->_mp_num._mp_alloc + raw->_mp_den._mp_alloc) *
                 sizeof(mp_limb_t);
      }
    }
    if constexpr (std::is_same_v<T, mpz_class>) {
      for (auto i = value.matrix.element_begin(),
                end = value.matrix.element_end();
           i != end; ++i) {
        bytes += i->raw_value().get_mpz_t()->_mp_alloc * sizeof(mp_limb_t);
      }
    }
    return bytes;
  }

  /* @verifies PPL-SPEC-001227
     @verifies PPL-SPEC-001229
     @verifies PPL-SPEC-001234
     @verifies PPL-SPEC-001235 */
  template <typename T>
  static void
  large_inactive_payload(Octagonal_Shape<T>& value) {
    if constexpr (std::is_same_v<T, mpq_class> ||
                  std::is_same_v<T, mpz_class>) {
      mpz_class large = 1;
      mpz_mul_2exp(large.get_mpz_t(), large.get_mpz_t(), 512);
      if constexpr (std::is_same_v<T, mpq_class>) {
        value.matrix[1][0].raw_value() =
          mpq_class(large, mpz_class(large + 1));
      } else {
        value.matrix[1][0].raw_value() = large;
      }
    }
  }

  /* @verifies PPL-SPEC-001227
     @verifies PPL-SPEC-001229
     @verifies PPL-SPEC-001234
     @verifies PPL-SPEC-001235 */
  template <typename T>
  static bool
  memory_preserves(const Octagonal_Shape<T>& value) {
    const auto matrix = value.matrix;
    const auto flags = value.status.flags;
    const auto dimension = value.space_dim;
    const auto external = value.external_memory_in_bytes();
    return value.total_memory_in_bytes() == sizeof(value) + external &&
           value.matrix == matrix && value.status.flags == flags &&
           value.space_dim == dimension;
  }

  /*!
    @verifies PPL-SPEC-001229
  */
  template <typename T>
  static bool
  invariants() {
    Octagonal_Shape<T> value(2);
    const auto diagonal = value.matrix[0][0];
    assign_r(value.matrix[0][0], 0, ROUND_NOT_NEEDED);
    if (value.OK()) {
      return false;
    }
    value.matrix[0][0] = diagonal;
    const auto lower = value.matrix[0][1];
    assign_r(value.matrix[0][1], MINUS_INFINITY, ROUND_NOT_NEEDED);
    if (value.OK()) {
      return false;
    }
    value.matrix[0][1] = lower;
    const auto flags = value.status.flags;
    value.status.flags = Octagonal_Shape<T>::Status::EMPTY |
                         Octagonal_Shape<T>::Status::STRONGLY_CLOSED;
    if (value.OK()) {
      return false;
    }
    value.status.flags = flags;
    // Certified emptiness deliberately makes geometric cells inactive.
    value.set_empty();
    assign_r(value.matrix[0][0], 0, ROUND_NOT_NEEDED);
    const bool admitted = value.OK();
    value.matrix[0][0] = diagonal;
    value.status.flags = flags;
    return admitted && value.OK();
  }

  /*!
    @verifies PPL-SPEC-001229
  */
  template <typename T>
  static bool
  exact_cache() {
    const Variable x(0), y(1);
    Octagonal_Shape<T> value(2);
    value.add_constraint(x == 0);
    value.add_constraint(y == 0);
    if (!value.OK() || value.is_empty() || !value.OK()) {
      return false;
    }
    const auto edge = value.matrix[2][0];
    assign_r(value.matrix[2][0], 1, ROUND_NOT_NEEDED);
    const bool rejected = !value.OK();
    value.matrix[2][0] = edge;
    return rejected && value.OK();
  }

  /* @verifies PPL-SPEC-001227
     @verifies PPL-SPEC-001229
     @verifies PPL-SPEC-001234
     @verifies PPL-SPEC-001235 */
  template <typename T>
  static Octagonal_Shape<T>
  native_unary(unsigned relation, T bound) {
    Octagonal_Shape<T> value(1);
    if (relation != 1) {
      assign_r(value.matrix[1][0], bound, ROUND_NOT_NEEDED);
    }
    if (relation != 2) {
      assign_r(value.matrix[0][1], relation == 1 ? bound : -bound,
               ROUND_NOT_NEEDED);
    }
    value.reset_strongly_closed();
    return value;
  }

  /* @verifies PPL-SPEC-001227
     @verifies PPL-SPEC-001229
     @verifies PPL-SPEC-001234
     @verifies PPL-SPEC-001235 */
  template <typename T>
  static bool
  invalid_scalar() {
    Octagonal_Shape<T> value(1);
    const auto saved = value.matrix[0][1];
    value.matrix[0][1].raw_value() = std::numeric_limits<T>::quiet_NaN();
    const bool rejected = !value.OK();
    value.matrix[0][1] = saved;
    return rejected && value.OK();
  }
};
} // namespace Parma_Polyhedra_Library

namespace {

using namespace IO_Operators;
/*!
  @verifies PPL-SPEC-001229
*/
using Access = Octagonal_Shape_Status_Test_Access;
/* @verifies PPL-SPEC-001227
   @verifies PPL-SPEC-001228
   @verifies PPL-SPEC-001229
   @verifies PPL-SPEC-001234
   @verifies PPL-SPEC-001235 */
const Variable a(0);
/* @verifies PPL-SPEC-001227
   @verifies PPL-SPEC-001228
   @verifies PPL-SPEC-001229
   @verifies PPL-SPEC-001234
   @verifies PPL-SPEC-001235 */
const Variable b(1);
/* @verifies PPL-SPEC-001227
   @verifies PPL-SPEC-001229
   @verifies PPL-SPEC-001234
   @verifies PPL-SPEC-001235 */
const Variable c(2);

/*!
  @verifies PPL-SPEC-001234
*/
struct Formatter_Guard {
  decltype(Variable::get_output_function()) saved =
    Variable::get_output_function();

  /*! \brief
    Restore the variable-output formatter saved before the formatting test.

    @verifies PPL-SPEC-001234
  */
  ~Formatter_Guard() {
    Variable::set_output_function(saved);
  }
};

/*!
  @verifies PPL-SPEC-001229
*/
struct Cerr_Guard {
  std::streambuf* saved;

  /*!
    @verifies PPL-SPEC-001229
  */
  explicit Cerr_Guard(std::streambuf* replacement)
    : saved(std::cerr.rdbuf(replacement)) {
  }

  /*! \brief
    Restore the standard-error stream buffer saved before diagnostic
    capture.

    @verifies PPL-SPEC-001229
  */
  ~Cerr_Guard() {
    std::cerr.rdbuf(saved);
  }
};

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001234
*/
void
coordinate_formatter(std::ostream& stream, const Variable value) {
  stream << "axis_" << value.id();
}

/* @verifies PPL-SPEC-001227
   @verifies PPL-SPEC-001234 */
struct Format_Error {};

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001234
*/
void
throwing_formatter(std::ostream& stream, const Variable) {
  stream << "prefix";
  throw Format_Error();
}

/* @verifies PPL-SPEC-001227
   @verifies PPL-SPEC-001229
   @verifies PPL-SPEC-001234
   @verifies PPL-SPEC-001235 */
struct Stream_Error {};

/* @verifies PPL-SPEC-001227
   @verifies PPL-SPEC-001229
   @verifies PPL-SPEC-001234
   @verifies PPL-SPEC-001235 */
class Limited_Output : public std::streambuf {
  std::size_t remaining;
  bool throwing;

public:
  std::string written;
  unsigned sync_calls = 0;

  /* @verifies PPL-SPEC-001227
     @verifies PPL-SPEC-001229
     @verifies PPL-SPEC-001234
     @verifies PPL-SPEC-001235 */
  Limited_Output(std::size_t count, bool throws)
    : remaining(count), throwing(throws) {
  }

  /* @verifies PPL-SPEC-001227
     @verifies PPL-SPEC-001234 */
  int_type
  overflow(int_type character) override {
    if (traits_type::eq_int_type(character, traits_type::eof())) {
      return traits_type::not_eof(character);
    }
    if (remaining == 0) {
      if (throwing) {
        throw Stream_Error();
      }
      return traits_type::eof();
    }
    --remaining;
    written.push_back(traits_type::to_char_type(character));
    return character;
  }

  /* @verifies PPL-SPEC-001227
     @verifies PPL-SPEC-001234 */
  std::streamsize
  xsputn(const char* data, std::streamsize count) override {
    std::streamsize done = 0;
    for (; done != count; ++done) {
      if (traits_type::eq_int_type(
            overflow(traits_type::to_int_type(data[done])),
            traits_type::eof())) {
        break;
      }
    }
    return done;
  }

  /* @verifies PPL-SPEC-001227
     @verifies PPL-SPEC-001234 */
  int
  sync() override {
    ++sync_calls;
    return 0;
  }
};

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001228
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
template <typename T>
std::string
record(const Octagonal_Shape<T>& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
bool
rational(const std::string& text, mpq_class& value) {
  const auto dot = text.find('.');
  if (dot == std::string::npos) {
    return value.set_str(text, 10) == 0;
  }
  std::string digits(text);
  digits.erase(dot, 1);
  mpz_class numerator;
  if (numerator.set_str(digits, 10) != 0) {
    return false;
  }
  mpz_class denominator = 1;
  for (auto i = dot + 1; i < text.size(); ++i) {
    denominator *= 10;
  }
  value = mpq_class(numerator, denominator);
  value.canonicalize();
  return true;
}

// This parser reads mathematical relations, not the reloadable matrix format.
/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
bool
printed_constraint(C_Polyhedron& parsed, const std::string& text) {
  std::istringstream words(text);
  std::string token, relation;
  Linear_Expression lhs;
  int sign = 1;
  while (words >> token) {
    if (token == "=" || token == "<=" || token == ">=") {
      relation = token;
      break;
    }
    if (token == "+" || token == "-") {
      sign = token == "+" ? 1 : -1;
      continue;
    }
    int term_sign = 1;
    if (!token.empty() && (token[0] == '-' || token[0] == '+')) {
      term_sign = token[0] == '-' ? -1 : 1;
      token.erase(0, 1);
    }
    int multiplier = 1;
    if (token.size() == 3 && token.substr(0, 2) == "2*") {
      multiplier = 2;
      token.erase(0, 2);
    }
    if (token.size() != 1 || token[0] < 'A' || token[0] > 'C') {
      return false;
    }
    lhs += sign * term_sign * multiplier *
           Variable(static_cast<dimension_type>(token[0] - 'A'));
    sign = 1;
  }
  std::string bound, extra;
  mpq_class value;
  if (relation.empty() || !(words >> bound) || words >> extra ||
      !rational(bound, value)) {
    return false;
  }
  lhs *= Coefficient(value.get_den());
  const Coefficient rhs(value.get_num());
  if (relation == "=") {
    parsed.add_constraint(lhs == rhs);
  } else if (relation == "<=") {
    parsed.add_constraint(lhs <= rhs);
  } else {
    parsed.add_constraint(lhs >= rhs);
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
bool
printed_means(const std::string& text, const C_Polyhedron& expected) {
  if (text == "false") {
    return expected.is_empty();
  }
  if (text == "true") {
    return expected.is_universe();
  }
  C_Polyhedron parsed(expected.space_dimension());
  std::size_t start = 0;
  do {
    const auto comma = text.find(',', start);
    if (!printed_constraint(parsed, text.substr(start, comma - start))) {
      return false;
    }
    if (comma == std::string::npos) {
      break;
    }
    start = comma + 1;
  } while (start < text.size());
  return parsed == expected;
}

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
template <typename T>
bool
literal(unsigned dimension, const Constraint_System& constraints,
        const std::string& expected) {
  Octagonal_Shape<T> value(dimension);
  value.add_constraints(constraints);
  const std::string before = record(value);
  const auto bytes = value.external_memory_in_bytes();
  std::ostringstream out;
  if (&(out << value) != &out || out.str() != expected ||
      record(value) != before || value.external_memory_in_bytes() != bytes) {
    nout << "expected: " << expected << " actual: " << out.str() << '\n';
    return false;
  }
  C_Polyhedron geometry(dimension);
  geometry.add_constraints(constraints);
  if (!printed_means(out.str(), geometry)) {
    return false;
  }
  // Closure can add redundant stored bounds; interpret those independently.
  (void)value.is_empty();
  const auto closed_record = record(value);
  std::ostringstream closed;
  closed << value;
  return record(value) == closed_record &&
         printed_means(closed.str(), geometry) && value.OK();
}

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
Constraint_System
conjunction(std::initializer_list<Constraint> constraints) {
  Constraint_System result;
  for (const auto& row : constraints) {
    result.insert(row);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
template <typename T>
bool
ordinary_literals() {
  for (unsigned dimension : {0U, 2U}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      Octagonal_Shape<T> value(dimension, kind);
      const auto before = record(value);
      std::ostringstream out;
      out << value;
      if (out.str() != (kind == EMPTY ? "false" : "true") ||
          record(value) != before || !value.OK()) {
        return false;
      }
    }
  }
  const std::vector<std::pair<Constraint_System, std::string>> cases{
    {conjunction({a == 0}), "A = 0"},
    {conjunction({a == 1}), "A = 1"},
    {conjunction({a == -1}), "A = -1"},
    {conjunction({a >= -1, a <= 2}), "A >= -1, A <= 2"},
    {conjunction({a >= 1, b >= 2}), "A >= 1, B >= 2"},
    {conjunction({a - b == 2}), "A - B = 2"},
    {conjunction({a - b == -2}), "B - A = 2"},
    {conjunction({a - b == 0}), "A - B = 0"},
    {conjunction({a - b <= 2}), "A - B <= 2"},
    {conjunction({c <= 1, a - b <= 2}), "C <= 1, A - B <= 2"},
    {conjunction({a - b <= -2}), "B - A >= 2"},
    {conjunction({b - a <= 2}), "B - A <= 2"},
    {conjunction({b - a <= -2}), "A - B >= 2"},
    {conjunction({a + b == 3}), "A + B = 3"},
    {conjunction({a + b == -3}), "A + B = -3"},
    {conjunction({a + b >= -3}), "A + B >= -3"},
    {conjunction({a + b <= 3}), "A + B <= 3"},
    {conjunction({a <= 3, b - a <= 2, a + b <= 4}),
     "A <= 3, B - A <= 2, A + B <= 4"},
    {conjunction({a - b == 0, a + b == 1}), "A - B = 0, A + B = 1"},
    {conjunction({b - a <= 1, c - a <= 2, c - b <= 3}),
     "B - A <= 1, C - A <= 2, C - B <= 3"}};
  for (const auto& item : cases) {
    if (!literal<T>(3, item.first, item.second)) {
      return false;
    }
  }
  const bool integral = std::numeric_limits<T>::is_integer;
  if (!literal<T>(1, conjunction({2 * a == 3}),
                  integral                       ? "2*A = 3"
                  : std::is_same_v<T, mpq_class> ? "A = 3/2"
                                                 : "A = 1.5") ||
      !literal<T>(1, conjunction({2 * a >= -3}),
                  integral                       ? "2*A >= -3"
                  : std::is_same_v<T, mpq_class> ? "A >= -3/2"
                                                 : "A >= -1.5") ||
      !literal<T>(1, conjunction({2 * a <= 3}),
                  integral                       ? "2*A <= 3"
                  : std::is_same_v<T, mpq_class> ? "A <= 3/2"
                                                 : "A <= 1.5")) {
    return false;
  }
  // Keep latent emptiness unclassified while presenting its contradictory
  // rows.
  Octagonal_Shape<T> latent(1);
  latent.add_constraint(a >= 1);
  latent.add_constraint(a <= 0);
  const auto before = record(latent);
  std::ostringstream out;
  out << latent;
  return record(latent) == before &&
         printed_means(out.str(), C_Polyhedron(1, EMPTY));
}

/*! @verifies PPL-SPEC-001234 Checks independent literal spellings and exact
 * conjunction meanings for all unary and signed binary orientations. */
bool
readable_relations() {
  Formatter_Guard restore;
  Variable::set_output_function(Variable::default_output_function);
  return ordinary_literals<std::int8_t>() &&
         ordinary_literals<std::int32_t>() &&
         ordinary_literals<std::int64_t>() &&
         ordinary_literals<mpq_class>() && ordinary_literals<mpz_class>();
}

/*! @verifies PPL-SPEC-001234 Checks unsigned upper-only stored unary
 * and signed binary forms. */
bool
unsigned_upper_forms() {
  Formatter_Guard restore;
  Variable::set_output_function(Variable::default_output_function);
  Octagonal_Shape<unsigned char> value(2);
  value.add_constraint(a <= 1);
  value.add_constraint(a - b <= 2);
  value.add_constraint(a + b <= 3);
  const auto before = record(value);
  std::ostringstream out;
  out << value;
  return out.str() == "A <= 1, A - B <= 2, A + B <= 3" &&
         record(value) == before;
}

/*!
  @verifies PPL-SPEC-001234
*/
template <typename T>
bool
unsigned_lower_profile() {
  for (int weight : {2, 3, 0, 1, 12}) {
    const std::string number = std::to_string(weight);
    if (!literal<T>(1, conjunction({-2 * a <= weight}),
                    "-2*A <= " + number) ||
        !literal<T>(2, conjunction({-a - b <= weight}),
                    "-A - B <= " + number) ||
        !literal<T>(1, conjunction({-2 * a <= weight, a <= 2}),
                    "-2*A <= " + number + ", A <= 2") ||
        !literal<T>(2, conjunction({-a - b <= weight, a + b <= 4}),
                    "-A - B <= " + number + ", A + B <= 4") ||
        !literal<T>(3, conjunction({c <= 1, -a - b <= weight}),
                    "C <= 1, -A - B <= " + number) ||
        !literal<T>(2, conjunction({a <= 1, -2 * b <= weight}),
                    "A <= 1, -2*B <= " + number)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001234 Checks zero, even and odd unsigned lower-side
 * weights as exact signed unary/sum normals in every native unsigned width.
 */
bool
unsigned_signed_normals() {
  Formatter_Guard restore;
  Variable::set_output_function(Variable::default_output_function);
  bool okay = unsigned_lower_profile<unsigned char>() &&
              unsigned_lower_profile<unsigned short>() &&
              unsigned_lower_profile<unsigned int>() &&
              unsigned_lower_profile<unsigned long>() &&
              unsigned_lower_profile<unsigned long long>();
  if constexpr (!std::numeric_limits<char>::is_signed) {
    okay = unsigned_lower_profile<char>() && okay;
  }
  Octagonal_Shape<unsigned char> value(2);
  value.add_constraint(-2 * a <= 3);
  value.add_constraint(-a - b <= 2);
  const auto before = record(value);
  Variable::set_output_function(coordinate_formatter);
  std::ostringstream named;
  named << value;
  return okay && named.str() == "-2*axis_0 <= 3, -axis_0 - axis_1 <= 2" &&
         record(value) == before;
}

/*! @verifies PPL-SPEC-001234
 * @verifies PPL-SPEC-001227 Checks formatter callbacks, stream identity,
 * stderr forwarding and absence of insertion-added newline or flush. */
bool
framing_and_callbacks() {
  Formatter_Guard restore;
  Variable::set_output_function(Variable::default_output_function);
  Octagonal_Shape<mpq_class> value(2);
  value.add_constraint(a + b <= 3);
  const auto before = record(value);
  const std::string expected = "A + B <= 3";
  Limited_Output buffer(100, false);
  std::ostream stream(&buffer);
  if (&(stream << value) != &stream || buffer.written != expected ||
      buffer.sync_calls != 0) {
    return false;
  }
  std::ostringstream error;
  {
    Cerr_Guard redirect(error.rdbuf());
    value.print();
  }
  if (error.str() != expected) {
    return false;
  }
  std::ostringstream raw_error;
  {
    Cerr_Guard redirect(raw_error.rdbuf());
    value.ascii_dump();
  }
  if (raw_error.str() != before) {
    return false;
  }
  Variable::set_output_function(coordinate_formatter);
  std::ostringstream named;
  named << value;
  if (named.str() != "axis_0 + axis_1 <= 3") {
    return false;
  }
  Variable::set_output_function(throwing_formatter);
  std::ostringstream partial;
  bool caught = false;
  try {
    partial << value;
  } catch (const Format_Error&) {
    caught = true;
  }
  return caught && partial.str() == "prefix" && record(value) == before;
}

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
template <typename T>
bool
numeric_output_failures() {
  Octagonal_Shape<T> value(2);
  value.add_constraint(a <= 12);
  value.add_constraint(a + b <= 3);
  const auto source = record(value);
  std::ostringstream human;
  human << value;
  for (bool raw : {false, true}) {
    const std::string complete = raw ? source : human.str();
    const auto numeric = raw ? complete.find("24") : complete.find("12");
    if (numeric == std::string::npos) {
      return false;
    }
    for (bool throwing : {false, true}) {
      for (bool mask : {false, true}) {
        Limited_Output buffer(numeric + 1, throwing);
        std::ostream out(&buffer);
        if (mask) {
          out.exceptions(std::ios::badbit);
        }
        bool caught = false;
        try {
          if (raw) {
            value.ascii_dump(out);
          } else {
            out << value;
          }
        } catch (const Stream_Error&) {
          caught = true;
        } catch (const std::ios_base::failure&) {
          caught = true;
        }
        if (caught != mask || !out.bad() ||
            buffer.written != complete.substr(0, numeric + 1) ||
            record(value) != source) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001234
 * @verifies PPL-SPEC-001227 Checks failures during finite-bound insertion,
 * exact prefixes, badbit and the caller's exception mask. */
bool
output_failures() {
  Formatter_Guard restore;
  Variable::set_output_function(Variable::default_output_function);
  return numeric_output_failures<mpq_class>() &&
         numeric_output_failures<mpz_class>() &&
         numeric_output_failures<std::int32_t>();
}

/*!
  @verifies PPL-SPEC-001234
*/
struct Grouped_Numbers : std::numpunct<char> {
  /*! \brief
    Select the test locale thousands separator.

    \return
    The underscore character '_'.

    @verifies PPL-SPEC-001234
  */
  char
  do_thousands_sep() const override {
    return '_';
  }

  /*! \brief
    Select groups of three digits for the test locale.

    \return
    A grouping string containing the single byte 3, not the printable digit.

    @verifies PPL-SPEC-001234
  */
  std::string
  do_grouping() const override {
    return "\3";
  }
};

/*! @verifies PPL-SPEC-001234 Checks borrowed numeric stream formatting and
 * locale state without changing the source's stored matrix. */
bool
numeric_stream_state() {
  Formatter_Guard restore;
  Variable::set_output_function(Variable::default_output_function);
  Octagonal_Shape<std::int32_t> value(1);
  value.add_constraint(a <= 12);
  const auto before = record(value);
  std::ostringstream hex;
  hex << std::hex << std::showbase;
  const auto flags = hex.flags();
  hex << value;
  if (hex.str() != "A <= 0xc" || hex.flags() != flags ||
      record(value) != before) {
    return false;
  }
#if PPL_GMP_INTEGERS
  Octagonal_Shape<std::int32_t> large(1);
  large.add_constraint(a <= 4096);
  const auto old = record(large);
  std::ostringstream localized;
  localized.imbue(std::locale(std::locale::classic(), new Grouped_Numbers));
  const auto locale = localized.getloc();
  localized << large;
  if (localized.str() != "A <= 4_096" || localized.getloc() != locale ||
      record(large) != old) {
    return false;
  }
#endif
  Octagonal_Shape<unsigned int> lower(2);
  lower.add_constraint(-2 * a <= 12);
  lower.add_constraint(-a - b <= 12);
  const auto old_lower = record(lower);
  std::ostringstream unsigned_hex;
  unsigned_hex << std::hex << std::showbase << std::showpos;
  const auto unsigned_flags = unsigned_hex.flags();
  unsigned_hex << lower;
  if (unsigned_hex.str() != "-2*A <= 0xc, -A - B <= 0xc" ||
      unsigned_hex.flags() != unsigned_flags || record(lower) != old_lower) {
    return false;
  }
  Octagonal_Shape<unsigned int> zero(1);
  zero.add_constraint(a >= 0);
  std::ostringstream positive_zero;
  positive_zero << std::showpos << zero;
  if (positive_zero.str() != "-2*A <= 0") {
    return false;
  }
#if PPL_GMP_INTEGERS
  Octagonal_Shape<unsigned int> grouped(1);
  grouped.add_constraint(-2 * a <= 4096);
  const auto grouped_record = record(grouped);
  std::ostringstream grouped_out;
  grouped_out.imbue(std::locale(std::locale::classic(), new Grouped_Numbers));
  const auto grouped_locale = grouped_out.getloc();
  grouped_out << grouped;
  if (grouped_out.str() != "-2*A <= 4_096" ||
      grouped_out.getloc() != grouped_locale ||
      record(grouped) != grouped_record) {
    return false;
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
template <typename T>
bool
memory_profile() {
  auto failure = [](unsigned line) {
    nout << "memory check line " << line << '\n';
    return false;
  };
  Constraint_System cs = conjunction({a <= 2, a + b <= 1});
  cs.set_space_dimension(2);
  // Populate independently owned reusable arithmetic scratch before observing
  // this receiver's C++ allocation requests.
  {
    Octagonal_Shape<T> warm(cs);
    warm.add_space_dimensions_and_embed(4);
    (void)warm.minimized_constraints();
    warm.remove_higher_space_dimensions(2);
  }
  if (Box_Allocation::live_bytes() != 0) {
    return failure(__LINE__);
  }
  {
    std::optional<Octagonal_Shape<T>> owner;
    {
      Box_Allocation::Observe observe;
      owner.emplace(cs);
    }
    auto& value = *owner;
    auto exact = [&]() {
      const auto expected =
        Box_Allocation::live_bytes() + Access::payload(value);
      if (value.external_memory_in_bytes() != expected ||
          !Access::memory_preserves(value)) {
        nout << "memory scalar-size=" << sizeof(T) << " expected=" << expected
             << " actual=" << value.external_memory_in_bytes()
             << " ledger=" << Box_Allocation::live_bytes()
             << " payload=" << Access::payload(value) << '\n';
        return failure(__LINE__);
      }
      return true;
    };
    if (!exact()) {
      return failure(__LINE__);
    }
    {
      Box_Allocation::Observe observe;
      (void)value.minimized_constraints();
    }
    if (!exact()) {
      return failure(__LINE__);
    }
    {
      std::optional<Octagonal_Shape<T>> copied;
      {
        Box_Allocation::Observe observe;
        copied.emplace(value);
      }
      auto both = [&]() {
        const auto actual = value.external_memory_in_bytes() +
                            copied->external_memory_in_bytes();
        const auto expected = Box_Allocation::live_bytes() +
                              Access::payload(value) +
                              Access::payload(*copied);
        if (actual != expected || !Access::memory_preserves(value) ||
            !Access::memory_preserves(*copied)) {
          nout << "memory pair scalar-size=" << sizeof(T)
               << " expected=" << expected << " actual=" << actual << '\n';
          return failure(__LINE__);
        }
        return true;
      };
      if (!both()) {
        return failure(__LINE__);
      }
      {
        Box_Allocation::Observe observe;
        copied->add_space_dimensions_and_embed(3);
      }
      if (!both()) {
        return failure(__LINE__);
      }
      value.m_swap(*copied);
      if (!both()) {
        return failure(__LINE__);
      }
      {
        Box_Allocation::Observe observe;
        *copied = value;
      }
      if (!both()) {
        return failure(__LINE__);
      }
    }
    if (!exact()) {
      return failure(__LINE__);
    }
    const auto grown_backing = Box_Allocation::live_bytes();
    {
      Box_Allocation::Observe observe;
      value.remove_higher_space_dimensions(2);
    }
    if (!exact() || Box_Allocation::live_bytes() != grown_backing) {
      return failure(__LINE__);
    }
    {
      Box_Allocation::Observe observe;
      value.add_space_dimensions_and_embed(3);
    }
    if (!exact()) {
      return failure(__LINE__);
    }
    {
      Box_Allocation::Observe observe;
      value.add_constraint(Linear_Expression(0) == 1);
    }
    if (!value.is_empty() || !exact()) {
      return failure(__LINE__);
    }
    // Inactive geometry still owns the live GMP numerator/denominator limbs.
    Access::large_inactive_payload(value);
    if (!exact()) {
      return failure(__LINE__);
    }
    const auto old_record = record(value);
    bool threw = false;
    memory_size_type external = 0, total = 0;
    {
      Box_Allocation::Observe observe;
      Box_Allocation::fail_after = 0;
      try {
        external = value.external_memory_in_bytes();
        total = value.total_memory_in_bytes();
      } catch (const std::bad_alloc&) {
        threw = true;
      }
      Box_Allocation::fail_after = -1;
    }
    if (threw || total != sizeof(value) + external ||
        record(value) != old_record || !exact()) {
      return failure(__LINE__);
    }
  }
  for (auto kind : {UNIVERSE, EMPTY}) {
    std::optional<Octagonal_Shape<T>> zero;
    {
      Box_Allocation::Observe observe;
      zero.emplace(0, kind);
    }
    if (zero->external_memory_in_bytes() !=
          Box_Allocation::live_bytes() + Access::payload(*zero) ||
        !Access::memory_preserves(*zero)) {
      return failure(__LINE__);
    }
  }
  return !Box_Allocation::exhausted && Box_Allocation::live_bytes() == 0;
}

/*! @verifies PPL-SPEC-001235 Checks independently observed owned allocation
 * requests, live GMP limb payloads, copies, assignment, exchange, retained
 * capacity, inactive geometry and allocation-free memory queries. */
bool
owned_memory() {
  bool okay = true;
  auto run = [&]<typename T>(const char* label) {
    const bool result = memory_profile<T>();
    if (!result) {
      nout << "memory profile: " << label << '\n';
    }
    okay = result && okay;
  };
  run.template operator()<std::int8_t>("int8");
  run.template operator()<std::int32_t>("int32");
  run.template operator()<std::int64_t>("int64");
  run.template operator()<unsigned char>("unsigned char");
  run.template operator()<mpq_class>("MPQ");
  run.template operator()<mpz_class>("MPZ");
  return okay;
}

/*! @verifies PPL-SPEC-001229 Checks safely owned coefficient, diagonal,
 * status and exact cached-closure negatives with restoration before reuse. */
bool
owned_invariant_checks() {
  std::ostringstream diagnostics;
  Cerr_Guard redirect(diagnostics.rdbuf());
  return Access::invariants<std::int8_t>() &&
         Access::invariants<std::int32_t>() &&
         Access::invariants<std::int64_t>() &&
         Access::invariants<mpq_class>() && Access::invariants<mpz_class>() &&
         Access::exact_cache<std::int8_t>() &&
         Access::exact_cache<std::int32_t>() &&
         Access::exact_cache<std::int64_t>() &&
         Access::exact_cache<mpq_class>() && Access::exact_cache<mpz_class>();
}

/*! @verifies PPL-SPEC-001228 Checks truncated headers and reclassification
 * of legacy closure claims whose stored difference bounds are inconsistent.
 */
template <typename T>
bool
legacy_infeasible_closure_record() {
  const Variable third_coordinate(2);
  Octagonal_Shape<T> source(3);
  source.add_constraint(a - b <= 0);
  source.add_constraint(b - third_coordinate <= 0);
  source.add_constraint(third_coordinate - a <= -1);
  // Export without asking for closure.  The bounds themselves prove the
  // empty represented set: summing them gives 0 <= -1.  Set a coherent
  // legacy closure claim, including its derived zero-universe status word.
  std::string text = record(source);
  const auto status = text.find("-SC"), zero_universe = text.find("+ZE");
  if (status == std::string::npos || zero_universe == std::string::npos) {
    return false;
  }
  text.replace(status, 3, "+SC");
  text.replace(zero_universe, 3, "-ZE");
  Octagonal_Shape<T> restored(2);
  std::istringstream input(text + " FRAME_END");
  std::string suffix;
  if (!restored.ascii_load(input) || !restored.OK() ||
      restored.space_dimension() != 3 || !restored.is_empty() ||
      !(input >> suffix) || suffix != "FRAME_END") {
    return false;
  }
  for (const char* prefix : {"", " ", "space_dim", "space_dim "}) {
    Octagonal_Shape<T> rejected(2, EMPTY);
    std::istringstream truncated(prefix);
    if (rejected.ascii_load(truncated)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001228 */
bool
legacy_closed_records_recover_emptiness() {
  bool okay = legacy_infeasible_closure_record<std::int8_t>() &&
              legacy_infeasible_closure_record<std::int32_t>() &&
              legacy_infeasible_closure_record<std::int64_t>();
#if PPL_SUPPORTED_FLOAT
  okay = legacy_infeasible_closure_record<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = legacy_infeasible_closure_record<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = legacy_infeasible_closure_record<long double>() && okay;
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001229
*/
template <typename T>
bool
invariant_allocation_profile() {
  Octagonal_Shape<T> value(2);
  value.add_constraint(a == 0);
  value.add_constraint(b == 0);
  if (value.is_empty() || !value.OK()) {
    return false;
  }
  const auto before = record(value);
  constexpr long budget = 10000;
  Box_Allocation::fail_after = budget;
  {
    Box_Allocation::Observe observe;
    if (!value.OK()) {
      Box_Allocation::fail_after = -1;
      return false;
    }
  }
  const long frontiers = budget - Box_Allocation::fail_after;
  Box_Allocation::fail_after = -1;
  if (record(value) != before) {
    return false;
  }
  if constexpr (std::numeric_limits<T>::is_bounded) {
    return frontiers == 0 && Box_Allocation::live_bytes() == 0;
  }
  if (frontiers <= 0 || frontiers >= budget) {
    return false;
  }
  for (long failure = 0; failure < frontiers; ++failure) {
    bool caught = false;
    {
      Box_Allocation::Observe observe;
      Box_Allocation::fail_after = failure;
      try {
        (void)value.OK();
      } catch (const std::bad_alloc&) {
        caught = true;
      }
      Box_Allocation::fail_after = -1;
    }
    if (!caught || record(value) != before || !value.OK() ||
        Box_Allocation::live_bytes() != 0) {
      return false;
    }
  }
  return !Box_Allocation::exhausted;
}

/*! @verifies PPL-SPEC-001229 Checks allocation-free bounded validation and
 * exact unbounded matrix-copy failures at every observed frontier, preserving
 * the const source receiver. */
bool
invariant_allocation_failures() {
  return invariant_allocation_profile<std::int32_t>() &&
         invariant_allocation_profile<mpq_class>() &&
         invariant_allocation_profile<mpz_class>();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/* @verifies PPL-SPEC-001227
   @verifies PPL-SPEC-001229
   @verifies PPL-SPEC-001234
   @verifies PPL-SPEC-001235 */
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /* @verifies PPL-SPEC-001227
     @verifies PPL-SPEC-001229
     @verifies PPL-SPEC-001234
     @verifies PPL-SPEC-001235 */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /* @verifies PPL-SPEC-001227
     @verifies PPL-SPEC-001229
     @verifies PPL-SPEC-001234
     @verifies PPL-SPEC-001235 */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

// Extract the exact dyadic independently of the checked conversion and
// halving.
/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
template <typename T>
mpq_class
native_rational(T value) {
  if (value == 0) {
    return 0;
  }
  const bool negative = value < 0;
  int exponent;
  T fraction = std::frexp(negative ? -value : value, &exponent);
  const int precision = std::numeric_limits<T>::digits;
  mpz_class bits(0);
  for (int i = 0; i != precision; ++i) {
    bits <<= 1;
    fraction *= 2;
    if (fraction >= 1) {
      ++bits;
      fraction -= 1;
    }
  }
  mpq_class result(negative ? -bits : bits);
  if (exponent >= precision) {
    result.get_num() <<= static_cast<unsigned>(exponent - precision);
  } else {
    result.get_den() <<= static_cast<unsigned>(precision - exponent);
  }
  result.canonicalize();
  return result;
}

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
template <typename T>
bool
native_representable(const mpq_class& value) {
  if (value == 0) {
    return true;
  }
  const T quantum = std::numeric_limits<T>::has_denorm == std::denorm_present
                      ? std::numeric_limits<T>::denorm_min()
                      : std::numeric_limits<T>::min();
  const mpq_class units(value / native_rational(quantum));
  const mpz_class numerator(value < 0 ? -value.get_num() : value.get_num());
  return units.get_den() == 1 &&
         mpz_sizeinbase(numerator.get_mpz_t(), 2) -
             mpz_scan1(numerator.get_mpz_t(), 0) <=
           static_cast<unsigned>(std::numeric_limits<T>::digits);
}

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
template <typename T>
std::vector<T>
native_halving_values(bool dense) {
  const T minimum = std::numeric_limits<T>::min();
  std::vector<T> values{T(0), T(-0.0)};
  if (std::numeric_limits<T>::has_denorm == std::denorm_present) {
    const T tiny = std::numeric_limits<T>::denorm_min();
    if (dense) {
      for (int k = -257; k <= 257; ++k) {
        values.push_back(T(k) * tiny);
      }
    } else {
      for (int k : {-257, -256, -3, -2, -1, 1, 2, 3, 256, 257}) {
        values.push_back(T(k) * tiny);
      }
    }
  }
  for (T x :
       {minimum, T(2) * minimum, T(1), T(3), std::numeric_limits<T>::max()}) {
    for (T sign : {T(-1), T(1)}) {
      values.push_back(sign * x);
      values.push_back(sign * Floating_Test_Oracle::neighbor(x, T(0)));
      if (x != std::numeric_limits<T>::max()) {
        values.push_back(sign * Floating_Test_Oracle::neighbor(
                                  x, std::numeric_limits<T>::infinity()));
      }
    }
  }
  return values;
}

/*!
  @verifies PPL-SPEC-001234
*/
template <typename T>
bool
native_halving_profile() {
  struct Environment {
    std::fenv_t saved;
    bool valid = std::fegetenv(&saved) == 0;

    ~Environment() {
      if (valid) {
        std::fesetenv(&saved);
      }
    }
  } environment;

  if (!environment.valid) {
    return false;
  }
  using N = typename Octagonal_Shape<T>::coefficient_type;
  const auto values = native_halving_values<T>(true);
  for (int mode : {FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO, FE_TONEAREST}) {
    if (std::fesetround(mode) != 0) {
      return false;
    }
    for (T entry : values) {
      const mpq_class half(native_rational(entry) / 2);
      const bool expected = native_representable<T>(half);
      N source, output;
      source.raw_value() = entry;
      output.raw_value() = T(7);
      const bool result =
        Implementation::Octagonal_Shapes::exact_half_assign(output, source);
      if (result != expected || source.raw_value() != entry ||
          std::signbit(source.raw_value()) != std::signbit(entry) ||
          (result ? native_rational(output.raw_value()) != half
                  : output.raw_value() != T(7)) ||
          (result && half == 0 &&
           std::signbit(output.raw_value()) != std::signbit(entry)) ||
          std::fegetround() != mode) {
        return false;
      }
      const bool aliased =
        Implementation::Octagonal_Shapes::exact_half_assign(source, source);
      if (aliased != expected || std::fegetround() != mode ||
          (aliased ? native_rational(source.raw_value()) != half
                   : source.raw_value() != entry)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
template <typename T>
bool
unary_boundary_profile() {
  for (T entry : native_halving_values<T>(false)) {
    const mpq_class exact(native_rational(entry));
    const bool reduced = native_representable<T>(mpq_class(exact / 2));
    for (unsigned relation : {0U, 1U, 2U}) {
      const auto value = Access::native_unary<T>(relation, entry);
      const auto before = record(value);
      std::ostringstream out;
      out << value;
      const std::string prefix =
        std::string(reduced ? "A" : "2*A") + (relation == 0   ? " = "
                                              : relation == 1 ? " >= "
                                                              : " <= ");
      const auto text = out.str();
      mpq_class bound;
      mpq_class expected = relation == 1 ? -exact : exact;
      if (reduced) {
        expected /= 2;
      }
      if (text.substr(0, prefix.size()) != prefix ||
          !rational(text.substr(prefix.size()), bound) || bound != expected ||
          record(value) != before) {
        nout << "unary boundary relation=" << relation
             << " scalar-size=" << sizeof(T)
             << " text-prefix=" << text.substr(0, 80) << '\n';
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001227
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001234
  @verifies PPL-SPEC-001235
*/
template <typename T>
bool
native_profile() {
  Rounding_Scope rounding;
  if (!ordinary_literals<T>() || !unary_boundary_profile<T>() ||
      !numeric_output_failures<T>() || !memory_profile<T>()) {
    return false;
  }
  std::ostringstream diagnostics;
  Cerr_Guard redirect(diagnostics.rdbuf());
  return Access::invariants<T>() && Access::invalid_scalar<T>() &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001234 Checks exact and inexact finite binary halves
 * against independent dyadic representability, signed zero,
 * destination/source aliases, preservation and all hardware rounding
 * directions. */
bool
native_halving_profiles() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT
  okay = native_halving_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = native_halving_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = native_halving_profile<long double>() && okay;
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001234
 * @verifies PPL-SPEC-001227
 * @verifies PPL-SPEC-001229
 * @verifies PPL-SPEC-001235 Checks admitted native presentation, failure,
 * coefficient and storage paths under saved/restored caller-UP. */
bool
native_profiles() {
  Formatter_Guard restore;
  Variable::set_output_function(Variable::default_output_function);
  bool okay = true;
#if PPL_SUPPORTED_FLOAT
  okay = native_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = native_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = native_profile<long double>() && okay;
#endif
  return okay;
}
} // namespace

BEGIN_MAIN
DO_TEST(readable_relations);
DO_TEST(unsigned_upper_forms);
DO_TEST(unsigned_signed_normals);
DO_TEST(framing_and_callbacks);
DO_TEST(numeric_stream_state);
DO_TEST(output_failures);
DO_TEST(owned_memory);
DO_TEST(owned_invariant_checks);
DO_TEST(legacy_closed_records_recover_emptiness);
DO_TEST(invariant_allocation_failures);
DO_TEST(native_halving_profiles);
DO_TEST(native_profiles);
END_MAIN
