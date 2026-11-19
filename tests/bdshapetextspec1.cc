/* Bounded-difference presentation, records, owned memory and invariants.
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
#include "bdshapefiltersoracle.hh"
#include <array>
#include <cstdint>
#include <iomanip>
#include <locale>
#include <optional>
#include <sstream>
#include <streambuf>
#include <string>
#include <type_traits>
#include <vector>
#if !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))
#include <cerrno>
#include <csignal>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace Parma_Polyhedra_Library {

struct BD_Shape_Status_Test_Access {
  /*!
    @verifies PPL-SPEC-001138
  */
  template <typename T>
  static bool
  dump_preserves(const BD_Shape<T>& value, std::string& text) {
    const auto matrix = value.dbm;
    const auto mask = value.redundancy_dbm;
    const auto flags = value.status.flags;
    std::ostringstream out;
    value.ascii_dump(out);
    text = out.str();
    return value.dbm == matrix && value.redundancy_dbm == mask &&
           value.status.flags == flags;
  }

  /*!
    @verifies PPL-SPEC-001138
  */
  template <typename T>
  static std::array<bool, 4>
  status_bits(const BD_Shape<T>& value) {
    const auto flags = value.status.flags;
    using Status = typename BD_Shape<T>::Status;
    return {{flags == 0, (flags & Status::EMPTY) != 0,
             (flags & Status::SHORTEST_PATH_CLOSED) != 0,
             (flags & Status::SHORTEST_PATH_REDUCED) != 0}};
  }

  /*! \brief
    Check memory accounting without changing the observed shape payload.

    Snapshot the matrix, redundancy mask and status before observing memory
    usage.

    \tparam T
    Coefficient type of the observed shape.

    \return
    True if total memory equals object size plus external memory and the
    payload is unchanged.

    \param value
    Shape whose memory query is checked.

    @verifies PPL-SPEC-001140
  */
  template <typename T>
  static bool
  memory_preserves(const BD_Shape<T>& value) {
    const auto matrix = value.dbm;
    const auto mask = value.redundancy_dbm;
    const auto flags = value.status.flags;
    const auto external = value.external_memory_in_bytes();
    return value.total_memory_in_bytes() == sizeof(value) + external &&
           value.dbm == matrix && value.redundancy_dbm == mask &&
           value.status.flags == flags;
  }

  /*! \brief
    Count selected external payload independently of the shape memory query.

    C++ row and vector allocations are observed separately by the executable
    allocation hooks.

    \tparam T
    Coefficient type selecting integer or rational GMP payload.

    \return
    GMP limb capacity plus external storage of the redundancy rows.

    \param value
    Shape whose external payload is counted.

    @verifies PPL-SPEC-001140
  */
  template <typename T>
  static memory_size_type
  selected_payload(const BD_Shape<T>& value) {
    memory_size_type bytes = 0;
    if constexpr (std::is_same<T, mpq_class>::value) {
      for (dimension_type i = 0; i < value.dbm.num_rows(); ++i) {
        for (dimension_type j = 0; j < value.dbm.num_rows(); ++j) {
          const auto raw = value.dbm[i][j].raw_value().get_mpq_t();
          bytes += (raw->_mp_num._mp_alloc + raw->_mp_den._mp_alloc) *
                   sizeof(mp_limb_t);
        }
      }
    }
    if constexpr (std::is_same<T, mpz_class>::value) {
      for (dimension_type i = 0; i < value.dbm.num_rows(); ++i) {
        for (dimension_type j = 0; j < value.dbm.num_rows(); ++j) {
          bytes += value.dbm[i][j].raw_value().get_mpz_t()->_mp_alloc *
                   sizeof(mp_limb_t);
        }
      }
    }
    // The public Bit_Row hook has its own established storage contract.
    // C++ row/vector storage is observed independently by executable new.
    for (dimension_type i = 0; i < value.redundancy_dbm.num_rows(); ++i) {
      bytes += value.redundancy_dbm[i].external_memory_in_bytes();
    }
    return bytes;
  }

  /*!
    @verifies PPL-SPEC-001141
  */
  template <typename T>
  static bool
  invariant_negatives() {
    BD_Shape<T> value(2);
    const auto diagonal = value.dbm[0][0];
    assign_r(value.dbm[0][0], 0, ROUND_NOT_NEEDED);
    if (value.OK()) {
      return false;
    }
    value.dbm[0][0] = diagonal;
    const auto edge = value.dbm[0][1];
    assign_r(value.dbm[0][1], MINUS_INFINITY, ROUND_NOT_NEEDED);
    if (value.OK()) {
      return false;
    }
    value.dbm[0][1] = edge;
    const auto flags = value.status.flags;
    value.status.flags = BD_Shape<T>::Status::SHORTEST_PATH_REDUCED;
    if (value.OK()) {
      return false;
    }
    value.status.flags = flags;
    return value.OK();
  }

  /* @verifies PPL-SPEC-001137
     @verifies PPL-SPEC-001141 */
  template <typename T>
  static bool
  rounded_cache_negative() {
    const Variable a(0), b(1);
    BD_Shape<T> value(2);
    value.add_constraint(a <= 1);
    value.add_constraint(b - a == 1);
    (void)value.minimized_constraints();
    for (dimension_type i = 0; i < 3; ++i) {
      for (dimension_type j = 0; j < 3; ++j) {
        if (!is_plus_infinity(value.dbm[i][j]) &&
            !value.redundancy_dbm[i][j]) {
          value.redundancy_dbm[i].set(j);
          const bool rejected = !value.OK();
          value.redundancy_dbm[i].clear(j);
          return rejected && value.OK();
        }
      }
    }
    return false;
  }

  /* @verifies PPL-SPEC-001137
     @verifies PPL-SPEC-001141 */
  template <typename T>
  static bool
  invalid_coefficient_negative() {
    BD_Shape<T> value(1);
    const auto saved = value.dbm[0][1];
    value.dbm[0][1].raw_value() = std::numeric_limits<T>::quiet_NaN();
    const bool rejected = !value.OK();
    value.dbm[0][1] = saved;
    return rejected && value.OK();
  }

  /*!
    @verifies PPL-SPEC-001141
  */
  static bool
  exact_cache_negatives() {
    const Variable a(0), b(1);
    BD_Shape<mpq_class> value(2);
    value.add_constraint(a <= 1);
    value.add_constraint(b - a <= 1);
    (void)value.is_empty();
    const auto implied = value.dbm[0][2];
    assign_r(value.dbm[0][2], PLUS_INFINITY, ROUND_NOT_NEEDED);
    if (value.OK()) {
      return false;
    }
    value.dbm[0][2] = implied;
    (void)value.minimized_constraints();
    const bool diagonal = value.redundancy_dbm[0][0];
    value.redundancy_dbm[0].clear(0);
    if (value.OK()) {
      return false;
    }
    if (diagonal) {
      value.redundancy_dbm[0].set(0);
    } else {
      value.redundancy_dbm[0].clear(0);
    }
    const bool finite = value.redundancy_dbm[0][1];
    if (finite) {
      value.redundancy_dbm[0].clear(1);
    } else {
      value.redundancy_dbm[0].set(1);
    }
    if (value.OK()) {
      return false;
    }
    if (finite) {
      value.redundancy_dbm[0].set(1);
    } else {
      value.redundancy_dbm[0].clear(1);
    }
    return value.OK();
  }
};
} // namespace Parma_Polyhedra_Library

namespace {

using namespace Parma_Polyhedra_Library::IO_Operators;
namespace C = BD_Shape_Conversion_Oracle;
namespace F = BD_Shape_Filters_Oracle;
namespace V = BD_Shape_Value_Oracle;
/*!
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001141
*/
using Access = Parma_Polyhedra_Library::BD_Shape_Status_Test_Access;
/*!
  @verifies PPL-SPEC-001137
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001140
  @verifies PPL-SPEC-001141
*/
using Rows = std::vector<C::Linear>;

/*!
  @verifies PPL-SPEC-001137
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
*/
struct Model {
  unsigned n;
  Rows rows;
  bool forced_empty = false;
};

/*!
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001140
  @verifies PPL-SPEC-001141
*/
const std::vector<Model>&
models() {
  static const std::vector<Model> result{
    {0, {}},
    {0, {}, true},
    {1, {}},
    {2, {}},
    {2, {}, true},
    {1, {{{1}, 2, 1}, {{-1}, 3, 1}}},
    {2, {{{1, 0}, 1, 1}, {{-1, 0}, 2, 1}, {{1, -1}, 1, 0}}},
    {3, {{{1, -1, 0}, -1, 1}, {{0, 1, -1}, -2, 0}}},
    {2, {{{1, 0}, -1, 1}, {{-1, 0}, 0, 1}}}};
  return result;
}

/*!
  @verifies PPL-SPEC-001137
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001140
  @verifies PPL-SPEC-001141
*/
C::Halfspaces
expected(const Model& m) {
  auto rows = V::halfspaces(m.n, m.rows);
  if (m.forced_empty) {
    rows.push_back({std::vector<mpq_class>(m.n), -1, false});
  }
  return rows;
}

/*!
  @verifies PPL-SPEC-001137
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001140
  @verifies PPL-SPEC-001141
*/
template <typename T>
BD_Shape<T>
shape(const Model& m, unsigned history = 0) {
  BD_Shape<T> result(m.n, m.forced_empty ? EMPTY : UNIVERSE);
  if (!m.forced_empty) {
    result.add_constraints(V::constraints(m.n, m.rows));
  }
  if (history >= 1) {
    (void)result.is_empty();
  }
  if (history >= 2) {
    (void)result.minimized_constraints();
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001137
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001140
  @verifies PPL-SPEC-001141
*/
template <typename T>
bool
matches(const BD_Shape<T>& value, const Model& m) {
  return value.space_dimension() == m.n && value.OK() &&
         F::equal(m.n, F::observe(value), expected(m));
}

/*!
  @verifies PPL-SPEC-001137
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001140
  @verifies PPL-SPEC-001141
*/
template <typename T>
std::string
record(const BD_Shape<T>& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001137
*/
struct Formatter_Guard {
  Variable::output_function_type* saved = Variable::get_output_function();

  /*! \brief
    Restore the variable-output formatter saved before the formatting test.

    @verifies PPL-SPEC-001137
  */
  ~Formatter_Guard() {
    Variable::set_output_function(saved);
  }
};

/*!
  @verifies PPL-SPEC-001137
*/
void
coordinate_formatter(std::ostream& stream, Variable v) {
  stream << "axis_" << v.id();
}

/*!
  \brief Identified formatter failure for bounded-difference text checks.
  @verifies PPL-SPEC-001137
  @verifies PPL-SPEC-001138
*/
struct Format_Error {};

/*!
  @verifies PPL-SPEC-001137
  @verifies PPL-SPEC-001138
*/
void
throwing_formatter(std::ostream& stream, Variable) {
  stream << "prefix";
  throw Format_Error();
}

/*!
  @verifies PPL-SPEC-001137
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001141
*/
struct Cerr_Guard {
  std::streambuf* saved;

  /*!
    @verifies PPL-SPEC-001137
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001141
  */
  explicit Cerr_Guard(std::streambuf* buffer)
    : saved(std::cerr.rdbuf(buffer)) {
  }

  /*! \brief
    Restore the standard-error stream buffer saved before diagnostic
    capture.

    @verifies PPL-SPEC-001137
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001141
  */
  ~Cerr_Guard() {
    std::cerr.rdbuf(saved);
  }
};

/*!
  @verifies PPL-SPEC-001139
*/
struct Stream_Error {};

/*!
  @verifies PPL-SPEC-001137
*/
class Limited_Output : public std::streambuf {
  std::size_t remaining_;
  bool throwing_;
  std::string text_;

  /*! \brief
    Accept one output character subject to the fixture quota.

    Exhausted quota either rejects the character or throws, according to the
    configured failure mode. Successful output consumes one quota unit.

    \return
    The accepted character, a non-EOF value for EOF input, or EOF on
    configured refusal.

    \param c
    Character to append, or EOF for a request with no character.

    \exception Stream_Error
    Quota is exhausted and the fixture is configured to throw.

    @verifies PPL-SPEC-001137
  */
  int_type
  overflow(int_type c) override {
    if (traits_type::eq_int_type(c, traits_type::eof())) {
      return traits_type::not_eof(c);
    }
    if (remaining_ == 0) {
      if (throwing_) {
        throw Stream_Error();
      }
      return traits_type::eof();
    }
    --remaining_;
    text_.push_back(traits_type::to_char_type(c));
    return c;
  }

  /*! \brief
    Write the prefix accepted by the single-character output callback.

    Use overflow() for each character so quota and injected failures agree
    with single-character output.

    \return
    The number of bytes accepted before completion or refusal.

    \param s
    Source bytes to write.

    \param n
    Requested number of bytes.

    @verifies PPL-SPEC-001137
  */
  std::streamsize
  xsputn(const char* s, std::streamsize n) override {
    std::streamsize used = 0;
    while (used < n && !traits_type::eq_int_type(
                         overflow(traits_type::to_int_type(s[used])),
                         traits_type::eof())) {
      ++used;
    }
    return used;
  }

  /*! \brief
    Record a successful synchronization request.

    \return
    Zero, indicating success.

    @verifies PPL-SPEC-001137
  */
  int
  sync() override {
    ++sync_calls;
    return 0;
  }

public:
  unsigned sync_calls = 0;

  /*!
    @verifies PPL-SPEC-001137
  */
  Limited_Output(std::size_t count, bool throwing)
    : remaining_(count), throwing_(throwing) {
  }

  /*!
    @verifies PPL-SPEC-001137
    @verifies PPL-SPEC-001138
  */
  const std::string&
  text() const {
    return text_;
  }
};

/*!
  @verifies PPL-SPEC-001139
*/
class Throw_Input : public std::streambuf {
  /*! \brief
    Inject the formatting test input-delivery failure.

    \return
    No character is returned normally.

    \exception Stream_Error
    This input callback is invoked.

    @verifies PPL-SPEC-001139
  */
  int_type
  underflow() override {
    throw Stream_Error();
  }
};

/*! @verifies PPL-SPEC-001137 Checks literal pair ordering, equality
 * orientation, unary signs, selected formatters, stream identity and
 * unflushed output. */
bool
readable_literals() {
  Formatter_Guard restore;
  Variable::set_output_function(Variable::default_output_function);
  const std::vector<std::pair<Model, std::string>> cases{
    {{0, {}}, "true"},
    {{2, {}}, "true"},
    {{0, {}, true}, "false"},
    {{2, {}, true}, "false"},
    {{1, {{{1}, -2, 0}}}, "A = 2"},
    {{1, {{{1}, 2, 1}, {{-1}, 3, 1}}}, "A >= -2, A <= 3"},
    {{1, {{{-1}, -1, 1}}}, "A <= -1"},
    {{1, {{{1}, -2, 1}}}, "A >= 2"},
    {{2, {{{-1, 1}, -2, 0}}}, "B - A = 2"},
    {{2, {{{-1, 1}, 2, 0}}}, "A - B = 2"},
    {{2, {{{-1, 1}, 0, 0}}}, "B - A = 0"},
    {{2, {{{-1, 1}, 2, 1}, {{1, -1}, 3, 1}}}, "A - B <= 2, B - A <= 3"},
    {{2, {{{-1, 1}, -2, 1}}}, "B - A >= 2"},
    {{2, {{{1, -1}, -2, 1}}}, "A - B >= 2"},
    {{1, {{{3}, -1, 0}}}, "A = 1/3"}};
  for (const auto& item : cases) {
    auto value = shape<mpq_class>(item.first);
    std::ostringstream out;
    if (&(out << value) != &out || out.str() != item.second ||
        !matches(value, item.first)) {
      return false;
    }
    Limited_Output buffer(4096, false);
    std::ostream observed(&buffer);
    observed << value;
    if (buffer.text() != item.second || buffer.sync_calls != 0) {
      return false;
    }
    std::ostringstream diagnostic;
    {
      Cerr_Guard redirect(diagnostic.rdbuf());
      value.print();
    }
    if (diagnostic.str() != item.second) {
      return false;
    }
  }
  Variable::set_output_function(coordinate_formatter);
  auto custom = shape<mpq_class>({2, {{{1, -1}, 2, 0}}});
  std::ostringstream out;
  out << custom;
  if (out.str() != "axis_1 - axis_0 = 2") {
    return false;
  }
  Variable::set_output_function(Variable::default_output_function);
  auto native = shape<std::int32_t>({1, {{{1}, -10, 1}, {{-1}, 15, 1}}});
  std::ostringstream hex;
  hex << std::hex << std::showbase;
  const auto flags = hex.flags();
  hex << native;
  return hex.str() == "A >= 0xa, A <= 0xf" && hex.flags() == flags;
}

/*!
  @verifies PPL-SPEC-001137
*/
class Bracketed_Number : public std::num_put<char> {
  /*! \brief
    Surround the locale-formatted integer with square brackets.

    \return
    The output iterator advanced past the closing bracket.

    \param out
    Output iterator receiving the formatted text.

    \param stream
    Formatting state passed to the standard numeric facet.

    \param fill
    Fill character passed to the standard numeric facet.

    \param value
    Integer to format.

    @verifies PPL-SPEC-001137
  */
  iter_type
  do_put(iter_type out, std::ios_base& stream, char fill,
         long value) const override {
    *out++ = '[';
    out = std::num_put<char>::do_put(out, stream, fill, value);
    *out++ = ']';
    return out;
  }

  /*! \brief
    Surround the locale-formatted integer with square brackets.

    \return
    The output iterator advanced past the closing bracket.

    \param out
    Output iterator receiving the formatted text.

    \param stream
    Formatting state passed to the standard numeric facet.

    \param fill
    Fill character passed to the standard numeric facet.

    \param value
    Integer to format.

    @verifies PPL-SPEC-001137
  */
  iter_type
  do_put(iter_type out, std::ios_base& stream, char fill,
         unsigned long value) const override {
    *out++ = '[';
    out = std::num_put<char>::do_put(out, stream, fill, value);
    *out++ = ']';
    return out;
  }

  /*! \brief
    Surround the locale-formatted integer with square brackets.

    \return
    The output iterator advanced past the closing bracket.

    \param out
    Output iterator receiving the formatted text.

    \param stream
    Formatting state passed to the standard numeric facet.

    \param fill
    Fill character passed to the standard numeric facet.

    \param value
    Integer to format.

    @verifies PPL-SPEC-001137
  */
  iter_type
  do_put(iter_type out, std::ios_base& stream, char fill,
         long long value) const override {
    *out++ = '[';
    out = std::num_put<char>::do_put(out, stream, fill, value);
    *out++ = ']';
    return out;
  }

  /*! \brief
    Surround the locale-formatted integer with square brackets.

    \return
    The output iterator advanced past the closing bracket.

    \param out
    Output iterator receiving the formatted text.

    \param stream
    Formatting state passed to the standard numeric facet.

    \param fill
    Fill character passed to the standard numeric facet.

    \param value
    Integer to format.

    @verifies PPL-SPEC-001137
  */
  iter_type
  do_put(iter_type out, std::ios_base& stream, char fill,
         unsigned long long value) const override {
    *out++ = '[';
    out = std::num_put<char>::do_put(out, stream, fill, value);
    *out++ = ']';
    return out;
  }
};

/*!
  @verifies PPL-SPEC-001137
*/
template <typename T>
bool
lower_bound_output_profile() {
  const Variable a(0);
  constexpr bool unsigned_form =
    std::numeric_limits<T>::is_integer && !std::numeric_limits<T>::is_signed;
  for (int weight : {0, 1, 2, 3, 17}) {
    for (unsigned style = 0; style != 4; ++style) {
      BD_Shape<T> value(1);
      value.add_constraint(a >= -weight);
      C_Polyhedron expected(1);
      expected.add_constraint(a >= -weight);
      if (value.is_empty() || C_Polyhedron(value.constraints()) != expected) {
        return false;
      }
      const auto before = record(value);
      std::ostringstream output, number;
      if (style == 1) {
        output << std::showpos;
        number << std::showpos;
      }
      if (style == 2) {
        output << std::hex << std::showbase;
        number << std::hex << std::showbase;
      }
      if (style == 3) {
        const std::locale locale(std::locale::classic(),
                                 new Bracketed_Number);
        output.imbue(locale);
        number.imbue(locale);
      }
      if constexpr (unsigned_form && sizeof(T) == 1) {
        number << weight;
      } else if constexpr (unsigned_form) {
        number << T(weight);
      } else {
        number << T(-weight);
      }
      const auto flags = output.flags();
      const auto locale = output.getloc();
      const std::string literal =
        (unsigned_form ? "-A <= " : "A >= ") + number.str();
      if (&(output << value) != &output || output.str() != literal ||
          output.flags() != flags || output.getloc() != locale ||
          record(value) != before || !value.OK() ||
          C_Polyhedron(value.constraints()) != expected) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001137 Checks unsigned lower-bound orientation,
    exact literal values, signed controls, locales and source preservation. */
bool
unsigned_lower_bound_output() {
  Formatter_Guard restore;
  Variable::set_output_function(Variable::default_output_function);
  if (!lower_bound_output_profile<std::uint8_t>() ||
      !lower_bound_output_profile<std::uint16_t>() ||
      !lower_bound_output_profile<std::uint32_t>() ||
      !lower_bound_output_profile<std::uint64_t>() ||
      !lower_bound_output_profile<std::int32_t>() ||
      !lower_bound_output_profile<mpq_class>()) {
    return false;
  }
  Variable::set_output_function(coordinate_formatter);
  BD_Shape<std::uint32_t> value(1);
  value.add_constraint(Variable(0) >= -1);
  std::ostringstream output;
  output << value;
  return output.str() == "-axis_0 <= 1" && value.OK();
}

/*! @verifies PPL-SPEC-001137
 * @verifies PPL-SPEC-001138 Checks partial delivery, exception masks,
 * escaping formatter failures, source preservation and stderr wrappers. */
bool
output_failures_and_wrappers() {
  Formatter_Guard restore;
  Variable::set_output_function(Variable::default_output_function);
  const Model model{1, {{{1}, 2, 1}, {{-1}, 3, 1}}};
  auto value = shape<mpq_class>(model);
  std::ostringstream readable;
  readable << value;
  const auto text = record(value);
  std::ostringstream diagnostic;
  {
    Cerr_Guard redirect(diagnostic.rdbuf());
    value.ascii_dump();
  }
  if (diagnostic.str() != text) {
    return false;
  }
  for (bool machine : {false, true}) {
    for (bool throwing : {false, true}) {
      for (bool exceptions : {false, true}) {
        Limited_Output buffer(7, throwing);
        std::ostream out(&buffer);
        if (exceptions) {
          out.exceptions(std::ios::badbit);
        }
        bool caught = false;
        try {
          if (machine) {
            value.ascii_dump(out);
          } else {
            out << value;
          }
        } catch (const Stream_Error&) {
          caught = throwing && exceptions;
        } catch (const std::ios_base::failure&) {
          caught = !throwing && exceptions;
        }
        const std::string& complete = machine ? text : readable.str();
        if (caught != exceptions || !out.bad() ||
            buffer.text() != complete.substr(0, 7) ||
            !matches(value, model)) {
          return false;
        }
      }
    }
  }
  Variable::set_output_function(throwing_formatter);
  std::ostringstream partial;
  bool caught = false;
  try {
    partial << value;
  } catch (const Format_Error&) {
    caught = true;
  }
  return caught && partial.str() == "prefix" && matches(value, model);
}

/*!
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
*/
struct Parsed_Record {
  std::array<std::string, 4> status;
  unsigned matrix_size;
  std::vector<std::string> bounds;
  unsigned mask_rows, mask_columns;
  std::vector<int> mask;
};

/*!
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
*/
bool
parse_record(const std::string& text, Parsed_Record& out) {
  std::istringstream in(text);
  for (auto& word : out.status) {
    if (!(in >> word)) {
      return false;
    }
  }
  if (!(in >> out.matrix_size)) {
    return false;
  }
  out.bounds.resize(out.matrix_size * out.matrix_size);
  for (auto& word : out.bounds) {
    if (!(in >> word)) {
      return false;
    }
  }
  std::string cross;
  if (!(in >> out.mask_rows >> cross >> out.mask_columns) || cross != "x") {
    return false;
  }
  out.mask.resize(out.mask_rows * out.mask_columns);
  for (auto& bit : out.mask) {
    if (!(in >> bit) || (bit != 0 && bit != 1)) {
      return false;
    }
  }
  in >> std::ws;
  return in.eof();
}

/*! @verifies PPL-SPEC-001138 Checks literal status/matrix framing before
 * classification and independent mathematical constraints after decoding. */
bool
record_framing() {
  for (const auto& model : models()) {
    for (unsigned history : {0U, 1U, 2U}) {
      auto value = shape<mpq_class>(model, history);
      std::string text;
      if (!Access::dump_preserves(value, text)) {
        return false;
      }
      Parsed_Record parsed;
      if (!parse_record(text, parsed) || parsed.matrix_size != model.n + 1) {
        return false;
      }
      for (unsigned i = 0; i < 4; ++i) {
        static const char* labels[] = {"ZE", "EM", "SPC", "SPR"};
        if (parsed.status[i].substr(1) != labels[i] ||
            parsed.status[i][0] !=
              (Access::status_bits(value)[i] ? '+' : '-')) {
          return false;
        }
      }
      for (unsigned i = 0; i <= model.n; ++i) {
        if (parsed.status[1] != "+EM" &&
            parsed.bounds[i * (model.n + 2)] != "+inf") {
          return false;
        }
      }
      if (!matches(value, model)) {
        return false;
      }
    }
  }
  const std::string literal =
    "-ZE -EM  +SPC -SPR \n2 \n+inf 3 \n2 +inf \n\n0 x 0\n";
  const Model interval{1, {{{1}, 2, 1}, {{-1}, 3, 1}}};
  auto value = shape<mpq_class>(interval);
  (void)value.is_empty();
  if (record(value) != literal) {
    return false;
  }
  BD_Shape<mpq_class> loaded(0);
  std::istringstream input(literal);
  return loaded.ascii_load(input) && matches(loaded, interval);
}

/*!
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001140
  @verifies PPL-SPEC-001141
*/
template <typename T>
bool
roundtrips() {
  for (const auto& model : models()) {
    for (unsigned history : {0U, 1U, 2U}) {
      auto source = shape<T>(model, history);
      const auto text = record(source);
      for (unsigned prior : {0U, 1U, 4U}) {
        BD_Shape<T> target(prior);
        if (prior) {
          target.add_constraint(Variable(0) <= 9);
        }
        std::istringstream input(text + text + "tail");
        if (!target.ascii_load(input) || !matches(target, model) ||
            !target.ascii_load(input) || !matches(target, model)) {
          return false;
        }
        std::string tail;
        if (!(input >> tail) || tail != "tail" || !matches(source, model)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001138
 * @verifies PPL-SPEC-001139 Checks exact compatible records, concatenation,
 * suffixes and complete replacement of prior nonempty dimensions/caches. */
bool
compatible_roundtrips() {
  return roundtrips<mpq_class>() && roundtrips<mpz_class>() &&
         roundtrips<std::int32_t>();
}

/*! @verifies PPL-SPEC-001139 Checks lexical component failures and stream
 * propagation with complete valid replacement before any semantic query. */
bool
record_failures_and_reuse() {
  const Model model{2, {{{1, 0}, 2, 1}, {{-1, 0}, 3, 1}, {{1, -1}, 1, 0}}};
  const auto source = shape<mpq_class>(model, 2);
  const std::string good = record(source);
  std::vector<std::string> bad{"", "wrong", "+ZE", "+ZE -EM", "+ZE -EM +SPC"};
  for (const std::string label : {"ZE", "EM", "SPC", "SPR"}) {
    auto text = good;
    const auto pos = text.find(label);
    text.replace(pos, label.size(), "bad");
    bad.push_back(text);
  }
  const auto matrix = good.find('\n') + 1;
  auto text = good;
  text.replace(matrix, text.find(' ', matrix) - matrix, "bad");
  bad.push_back(text);
  const auto cross = good.find(" x ");
  text = good;
  text.replace(cross + 1, 1, "bad");
  bad.push_back(text);
  // Every token-boundary prefix lacks at least one required component field.
  std::istringstream words(good);
  std::string word, prefix;
  while (words >> word) {
    if (!prefix.empty()) {
      bad.push_back(prefix);
    }
    prefix += word + ' ';
  }
  for (const auto& rejected : bad) {
    BD_Shape<mpq_class> target(1);
    std::istringstream input(rejected);
    if (target.ascii_load(input)) {
      return false;
    }
    target = source;
    if (!matches(target, model)) {
      return false;
    }
    input.clear();
    input.str(good + "tail");
    if (!target.ascii_load(input) || !matches(target, model)) {
      return false;
    }
  }
  for (bool exceptions : {false, true}) {
    Throw_Input ordinary_buffer;
    std::istream ordinary(&ordinary_buffer);
    Throw_Input buffer;
    std::istream input(&buffer);
    if (exceptions) {
      ordinary.exceptions(std::ios::badbit);
      input.exceptions(std::ios::badbit);
    }
    bool expected_exception = false, caught = false;
    try {
      ordinary >> word;
    } catch (const Stream_Error&) {
      expected_exception = true;
    }
    BD_Shape<mpq_class> target(0);
    try {
      if (target.ascii_load(input)) {
        return false;
      }
    } catch (const Stream_Error&) {
      caught = true;
    }
    if (caught != expected_exception ||
        input.rdstate() != ordinary.rdstate()) {
      return false;
    }
    target = source;
    if (!matches(target, model)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001139 Checks an escaped matrix allocation failure,
 * destructible partial ownership, source preservation and valid replacement.
 */
bool
loader_allocation_failure() {
  const Model model{2, {{{1, 0}, 2, 1}, {{-1, 0}, 3, 1}, {{1, -1}, 1, 0}}};
  const auto source = shape<mpq_class>(model, 1);
  const std::string text = record(source);
  if (Box_Allocation::live_bytes() != 0) {
    return false;
  }
  {
    BD_Shape<mpq_class> target(0);
    std::istringstream input(text);
    bool caught = false;
    {
      Box_Allocation::Observe observed;
      Box_Allocation::fail_after = 0;
      try {
        (void)target.ascii_load(input);
      } catch (const std::bad_alloc&) {
        caught = true;
      }
      Box_Allocation::fail_after = -1;
    }
    if (!caught) {
      return false;
    }
    target = source;
    if (!matches(target, model) || !matches(source, model)) {
      return false;
    }
  }
  return !Box_Allocation::exhausted && Box_Allocation::live_bytes() == 0;
}

/*!
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001140
  @verifies PPL-SPEC-001141
*/
template <typename T>
bool
memory_profile() {
  const Variable a(0);
  const Constraint_System cs =
    V::constraints(2, {{{1, 0}, 2, 1}, {{-1, 0}, 3, 1}, {{1, -1}, 1, 0}});
  // Populate unrelated reusable arithmetic temporaries before observation.
  {
    BD_Shape<T> warm(cs);
    warm.add_space_dimensions_and_embed(4);
    (void)warm.minimized_constraints();
    warm.remove_higher_space_dimensions(2);
  }
  if (Box_Allocation::live_bytes() != 0) {
    return false;
  }
  {
    std::optional<BD_Shape<T>> owner;
    {
      Box_Allocation::Observe observe;
      owner.emplace(cs);
    }
    auto& value = *owner;
    auto exact = [&]() {
      const memory_size_type external = value.external_memory_in_bytes();
      return external == Box_Allocation::live_bytes() +
                           Access::selected_payload(value) &&
             Access::memory_preserves(value);
    };
    if (!exact()) {
      return false;
    }
    {
      Box_Allocation::Observe observe;
      (void)value.minimized_constraints();
    }
    if (!exact()) {
      return false;
    }
    {
      std::optional<BD_Shape<T>> copied;
      {
        Box_Allocation::Observe observe;
        copied.emplace(value);
      }
      auto both = [&]() {
        return value.external_memory_in_bytes() +
                   copied->external_memory_in_bytes() ==
                 Box_Allocation::live_bytes() +
                   Access::selected_payload(value) +
                   Access::selected_payload(*copied) &&
               Access::memory_preserves(value) &&
               Access::memory_preserves(*copied);
      };
      if (!both()) {
        return false;
      }
      {
        Box_Allocation::Observe observe;
        copied->add_space_dimensions_and_embed(1);
      }
      if (!both()) {
        return false;
      }
      value.m_swap(*copied);
      if (!both()) {
        return false;
      }
    }
    if (!exact()) {
      return false;
    }
    {
      Box_Allocation::Observe observe;
      value.add_space_dimensions_and_embed(3);
    }
    if (!exact()) {
      return false;
    }
    {
      Box_Allocation::Observe observe;
      value.remove_higher_space_dimensions(2);
    }
    if (!exact()) {
      return false;
    }
    {
      Box_Allocation::Observe observe;
      value.add_constraint(a >= 9);
    }
    if (!value.is_empty() || !exact()) {
      return false;
    }
  }
  return !Box_Allocation::exhausted && Box_Allocation::live_bytes() == 0;
}

/*! @verifies PPL-SPEC-001140 Checks observed owned C++ allocations, live GMP
 * limbs, delegated bit-row payloads, retained capacities and total identity.
 */
bool
owned_memory() {
  return memory_profile<std::int32_t>() && memory_profile<mpq_class>() &&
         memory_profile<mpz_class>();
}

/*! @verifies PPL-SPEC-001141 Checks public valid histories and safe owned
 * coefficient/status/cache negatives, restoring storage before reuse. */
bool
owned_invariant_checks() {
  for (const auto& model : models()) {
    for (unsigned history : {0U, 1U, 2U}) {
      auto value = shape<mpq_class>(model, history);
      if (!value.OK() || !matches(value, model)) {
        return false;
      }
    }
  }
  std::ostringstream diagnostics;
  Cerr_Guard redirect(diagnostics.rdbuf());
  return Access::invariant_negatives<mpq_class>() &&
         Access::invariant_negatives<mpz_class>() &&
         Access::invariant_negatives<std::int32_t>() &&
         Access::exact_cache_negatives();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001139
*/
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /*!
    @verifies PPL-SPEC-001139
  */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*! \brief
    Restore the PPL rounding direction saved on entry to this fixture.

    @verifies PPL-SPEC-001139
  */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001138
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001140
  @verifies PPL-SPEC-001141
*/
template <typename T>
bool
native_profile() {
  Rounding_Scope rounding;
  if (!roundtrips<T>() || !memory_profile<T>()) {
    return false;
  }
  std::ostringstream diagnostics;
  Cerr_Guard redirect(diagnostics.rdbuf());
  return Access::invariant_negatives<T>() &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001138
 * @verifies PPL-SPEC-001139
 * @verifies PPL-SPEC-001140
 * @verifies PPL-SPEC-001141 Checks native finite/infinite records and owned
 * storage under saved/restored caller-UP; generic groups remain active NoFP.
 */
bool
native_records_and_invariants() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = ok && native_profile<float>();
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = ok && native_profile<double>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = ok && native_profile<long double>();
#endif
  return ok;
}

/*! @verifies PPL-SPEC-001137
    @verifies PPL-SPEC-001141 Checks later-clause separators and safely
 restored
 * invalid rounded reduction and native coefficient states. */
bool
additional_presentation_and_invariant_states() {
  Formatter_Guard restore;
  Variable::set_output_function(Variable::default_output_function);
  std::ostringstream diagnostics;
  Cerr_Guard redirect(diagnostics.rdbuf());
  bool okay = Access::rounded_cache_negative<std::int32_t>();
#if PPL_SUPPORTED_FLOAT
  {
    Rounding_Scope rounding;
    okay = Access::rounded_cache_negative<float>() &&
           Access::invalid_coefficient_negative<float>() &&
           fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  {
    Rounding_Scope rounding;
    okay = Access::rounded_cache_negative<double>() &&
           Access::invalid_coefficient_negative<double>() &&
           fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  {
    Rounding_Scope rounding;
    okay = Access::rounded_cache_negative<long double>() &&
           Access::invalid_coefficient_negative<long double>() &&
           fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
  }
#endif
  const std::vector<std::pair<Model, std::string>> cases{
    {{2, {{{1, 0}, -1, 0}, {{0, 1}, -2, 0}}}, "A = 1, B = 2"},
    {{2, {{{1, 0}, -1, 1}, {{0, 1}, -2, 1}}}, "A >= 1, B >= 2"}};
  for (const auto& item : cases) {
    const auto value = shape<mpq_class>(item.first);
    std::ostringstream out;
    out << value;
    if (out.str() != item.second || !matches(value, item.first)) {
      return false;
    }
  }
  return okay;
}

/*!
  @verifies PPL-SPEC-001139
*/
std::string
compose_record(const Parsed_Record& value) {
  std::ostringstream out;
  for (const auto& word : value.status) {
    out << word << ' ';
  }
  out << '\n' << value.matrix_size << '\n';
  for (unsigned i = 0; i < value.matrix_size; ++i) {
    for (unsigned j = 0; j < value.matrix_size; ++j) {
      out << value.bounds[i * value.matrix_size + j] << ' ';
    }
    out << '\n';
  }
  out << '\n' << value.mask_rows << " x " << value.mask_columns << '\n';
  for (unsigned i = 0; i < value.mask_rows; ++i) {
    for (unsigned j = 0; j < value.mask_columns; ++j) {
      out << value.mask[i * value.mask_columns + j] << ' ';
    }
    out << '\n';
  }
  return out.str();
}

/*!
  @verifies PPL-SPEC-001139
*/
template <typename T>
bool
replacement_record_profile() {
  const std::vector<Model> inputs{
    {0, {}, false},
    {0, {}, true},
    {2, {}, false},
    {2, {}, true},
    {2, {{{1, 0}, -1, 0}, {{0, 1}, 0, 1}}, false}};
  for (const auto& model : inputs) {
    for (unsigned history : {0U, 1U, 2U}) {
      auto source = shape<T>(model, history);
      const auto text = record(source);
      for (unsigned prior : {0U, 1U, 2U, 3U, 4U}) {
        BD_Shape<T> value(prior < 2 ? 0 : 3,
                          prior == 1 || prior == 2 ? EMPTY : UNIVERSE);
        if (prior >= 3) {
          value.add_constraint(Variable(0) <= 9);
          if (prior == 4) {
            (void)value.minimized_constraints();
          }
        }
        std::istringstream in(text + text + " NEXT");
        if (!value.ascii_load(in) || !matches(value, model) ||
            !value.ascii_load(in) || !matches(value, model)) {
          return false;
        }
        std::string suffix;
        if (!(in >> suffix) || suffix != "NEXT" || !matches(source, model)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001139
*/
template <typename T>
bool
local_record_rejection_profile() {
  const Model model{2, {{{1, 0}, -1, 0}, {{0, 1}, 0, 1}}};
  const auto source = shape<T>(model, 2);
  const auto good = record(source);
  Parsed_Record parsed;
  if (!parse_record(good, parsed)) {
    return false;
  }
  std::vector<std::string> rejected{"+ZE -EM -SPC -SPR\n0\n0 x 0\n"};
  for (auto dimensions :
       {std::pair<unsigned, unsigned>{0, 0}, {2, 3}, {3, 2}}) {
    auto bad = parsed;
    bad.status = {{"-ZE", "-EM", "+SPC", "+SPR"}};
    bad.mask_rows = dimensions.first;
    bad.mask_columns = dimensions.second;
    bad.mask.assign(bad.mask_rows * bad.mask_columns, 0);
    rejected.push_back(compose_record(bad));
  }
  const std::vector<std::array<std::string, 4>> invalid_statuses{
    {{"+ZE", "-EM", "+SPC", "-SPR"}},
    {{"-ZE", "-EM", "-SPC", "-SPR"}},
    {{"-ZE", "+EM", "+SPC", "-SPR"}},
    {{"-ZE", "-EM", "-SPC", "+SPR"}}};
  for (const auto& status : invalid_statuses) {
    auto bad = parsed;
    bad.status = status;
    rejected.push_back(compose_record(bad));
  }
  for (const auto& text : rejected) {
    BD_Shape<T> value(3, EMPTY);
    std::istringstream in(text + " NEXT");
    if (value.ascii_load(in)) {
      return false;
    }
    value = source;
    if (!matches(value, model)) {
      return false;
    }
    std::istringstream replacement(good + " NEXT");
    std::string suffix;
    if (!value.ascii_load(replacement) || !matches(value, model) ||
        !(replacement >> suffix) || suffix != "NEXT") {
      return false;
    }
  }
  return matches(source, model);
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001139
*/
template <typename T>
bool
native_replacement_record_profile() {
  Rounding_Scope rounding;
  return replacement_record_profile<T>() &&
         local_record_rejection_profile<T>() &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001139 Checks complete status replacement across
 * zero/positive dimensions, empty/nonempty receivers and cache histories. */
bool
replacement_status_across_prior_values() {
  return replacement_record_profile<mpq_class>() &&
         replacement_record_profile<mpz_class>() &&
         replacement_record_profile<std::int32_t>();
}

/*! @verifies PPL-SPEC-001139 Checks local status, zero-row and certified-mask
 * dimensions, with complete valid replacement before postfailure queries. */
bool
local_record_structure_rejections() {
  std::ostringstream diagnostics;
  Cerr_Guard redirect(diagnostics.rdbuf());
  bool okay = local_record_rejection_profile<mpq_class>() &&
              local_record_rejection_profile<mpz_class>() &&
              local_record_rejection_profile<std::int32_t>();
#if PPL_SUPPORTED_FLOAT
  okay = native_replacement_record_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = native_replacement_record_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = native_replacement_record_profile<long double>() && okay;
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001139 Checks optional debug cache diagnostics in child
 * processes; arbitrary semantic cache text has no release rejection promise.
 */
bool
debug_cache_record_diagnostics() {
#if !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))
  const Model model{2, {{{1, 0}, -1, 0}, {{0, 1}, 0, 1}}};
  const auto source = shape<mpq_class>(model, 2);
  Parsed_Record parsed;
  if (!parse_record(record(source), parsed)) {
    return false;
  }
  std::vector<std::string> rejected;
  auto diagonal = parsed;
  diagonal.bounds[0] = "0";
  rejected.push_back(compose_record(diagonal));
  auto unclosed = shape<mpq_class>(model);
  Parsed_Record stale;
  if (!parse_record(record(unclosed), stale)) {
    return false;
  }
  stale.status = {{"-ZE", "-EM", "+SPC", "-SPR"}};
  rejected.push_back(compose_record(stale));
  auto reduced = parsed;
  bool changed = false;
  for (unsigned i = 0; i < reduced.mask_rows && !changed; ++i) {
    for (unsigned j = 0; j < reduced.mask_columns && !changed; ++j) {
      if (i != j && reduced.mask[i * reduced.mask_columns + j] == 0) {
        reduced.mask[i * reduced.mask_columns + j] = 1;
        changed = true;
      }
    }
  }
  if (!changed) {
    return false;
  }
  rejected.push_back(compose_record(reduced));
  for (const auto& text : rejected) {
    const pid_t child = fork();
    if (child == -1) {
      return false;
    }
    if (child == 0) {
      std::ostringstream diagnostics;
      Cerr_Guard redirect(diagnostics.rdbuf());
      BD_Shape<mpq_class> value(0);
      std::istringstream in(text);
      try {
        (void)value.ascii_load(in);
      } catch (...) {
        _exit(2);
      }
      _exit(0);
    }
    int status = 0;
    pid_t waited;
    do {
      waited = waitpid(child, &status, 0);
    } while (waited == -1 && errno == EINTR);
    if (waited != child || !WIFSIGNALED(status) ||
        WTERMSIG(status) != SIGABRT) {
      return false;
    }
  }
#endif
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(readable_literals);
DO_TEST(unsigned_lower_bound_output);
DO_TEST(output_failures_and_wrappers);
DO_TEST(record_framing);
DO_TEST(compatible_roundtrips);
DO_TEST(record_failures_and_reuse);
DO_TEST(loader_allocation_failure);
DO_TEST(owned_memory);
DO_TEST(owned_invariant_checks);
DO_TEST(native_records_and_invariants);
DO_TEST(additional_presentation_and_invariant_states);
DO_TEST(replacement_status_across_prior_values);
DO_TEST(local_record_structure_rejections);
DO_TEST(debug_cache_record_diagnostics);
END_MAIN
