/* Constraint input admission and standard common-iterator interoperability.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include <ppl.hh>
#include "throw_on_allocation.hh"
#include <concepts>
#include <iostream>
#include <iterator>
#include <limits>
#include <ranges>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  \brief Input-range protocol fixture for single-pass solver construction
    checks.
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
struct Input_Failure {};

/*!
  @verifies PPL-SPEC-001484
*/
struct Cursor {
  const std::vector<Constraint>* rows;
  std::size_t position = 0;
  unsigned reads = 0;
  unsigned advances = 0;
  unsigned conversions = 0;
  int fail_read = -1;
  int fail_advance = -1;
};

/*!
  \brief Input-range protocol fixture for single-pass solver construction
    checks.
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
struct Row_Proxy {
  Cursor* cursor;
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  operator Constraint() && {
    ++cursor->conversions;
    return Constraint((*cursor->rows)[cursor->position]);
  }
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  operator Constraint() & = delete;
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  operator Constraint() const & = delete;
};

/*!
  @verifies PPL-SPEC-001484
*/
template <class Result, bool Copyable = true>
class Stream {
  Cursor* cursor;
public:
  using value_type = Constraint;
  using difference_type = std::ptrdiff_t;
  using iterator_concept = std::input_iterator_tag;
  using iterator_category = std::input_iterator_tag;
  /*!
    @verifies PPL-SPEC-001484
  */
  explicit Stream(Cursor* c) : cursor(c) {}
  /*!
    @verifies PPL-SPEC-001484
  */
  Stream(Stream&&) = default;
  /*! \brief
    Assign the shared cursor binding of another input iterator.

    Defaulted assignment copies the cursor pointer, not the row storage.
    Copy assignment is available only when Copyable is true.

    \return
    A reference to this iterator.

    @verifies PPL-SPEC-001484
  */
  Stream& operator=(Stream&&) = default;
  /*!
    @verifies PPL-SPEC-001484
  */
  Stream(const Stream&) requires Copyable = default;
  /*! \brief
    Assign the shared cursor binding of another input iterator.

    Defaulted assignment copies the cursor pointer, not the row storage.
    Copy assignment is available only when Copyable is true.

    \return
    A reference to this iterator.

    @verifies PPL-SPEC-001484
  */
  Stream& operator=(const Stream&) requires Copyable = default;
  /*! \brief
    Read the current constraint or its one-shot conversion proxy.

    Count the read before testing its injected failure. The row or proxy
    depends on the shared cursor and original row storage.

    \return
    The current row, or a Row_Proxy when Result selects proxy access.

    \exception Input_Failure
    The current position is selected for a read failure.

    @verifies PPL-SPEC-001484
  */
  Result operator*() const {
    ++cursor->reads;
    if (cursor->fail_read == static_cast<int>(cursor->position))
      throw Input_Failure();
    if constexpr (std::is_same_v<Result, Row_Proxy>)
      return Row_Proxy{cursor};
    else
      return (*cursor->rows)[cursor->position];
  }
  /*! \brief
    Advance the shared input cursor.

    Count the attempted advance and test failure before changing the
    position. The unnamed postfix int is only an overload discriminator.

    \return
    For prefix increment, a reference to this iterator; postfix increment
    returns void.

    \exception Input_Failure
    The current position is selected for an advance failure.

    @verifies PPL-SPEC-001484
  */
  Stream& operator++() {
    ++cursor->advances;
    if (cursor->fail_advance == static_cast<int>(cursor->position))
      throw Input_Failure();
    ++cursor->position;
    return *this;
  }
  /*! \brief
    Advance the shared input cursor through prefix increment.

    Count the attempted advance and test failure before changing the
    position. The unnamed postfix int is only an overload discriminator.

    \exception Input_Failure
    The current position is selected for an advance failure.

    @verifies PPL-SPEC-001484
  */
  void operator++(int) { ++*this; }
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \param i Slot or reference-case index used by this control.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  friend bool operator==(const Stream& i, std::default_sentinel_t) {
    return i.cursor->position == i.cursor->rows->size();
  }
};

/*!
  \brief Input-range protocol fixture for single-pass solver construction
    checks.
  \tparam Result Control result or constructed expression type.
  \tparam Copyable Whether the fixture admits ordinary copying.
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
template <class Result, bool Copyable = true>
struct Input_Range {
  Cursor* cursor;
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  auto begin() { return Stream<Result, Copyable>(cursor); }
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  auto end() { return std::default_sentinel; }
};

/*!
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
using Rows = std::vector<Constraint>;

/*!
  \brief The public iterator concept requires dereference, not operator->.
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
struct Arrowless_Input {
  Rows::const_iterator current;
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  const Constraint& operator*() const { return *current; }
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  Arrowless_Input& operator++() { ++current; return *this; }
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  friend bool operator==(const Arrowless_Input&, const Arrowless_Input&) = default;
};
static_assert(Constraint_Input_Iterator<Arrowless_Input>);

/*!
  \brief Input-range protocol fixture for single-pass solver construction
    checks.
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
struct Unsized_End {
  Rows::const_iterator end;
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \param i Slot or reference-case index used by this control.
    \param s Source row, stream or scalar in the independent control.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  friend bool operator==(Rows::const_iterator i, Unsized_End s) {
    return i == s.end;
  }
};

/*!
  \brief Input-range protocol fixture for single-pass solver construction
    checks.
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
struct Sized_End {
  Rows::const_iterator end;
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \param i Slot or reference-case index used by this control.
    \param s Source row, stream or scalar in the independent control.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  friend bool operator==(Rows::const_iterator i, Sized_End s) {
    return i == s.end;
  }
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \param s Source row, stream or scalar in the independent control.
    \param i Slot or reference-case index used by this control.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  friend std::ptrdiff_t operator-(Sized_End s, Rows::const_iterator i) {
    return s.end - i;
  }
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \param i Slot or reference-case index used by this control.
    \param s Source row, stream or scalar in the independent control.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  friend std::ptrdiff_t operator-(Rows::const_iterator i, Sized_End s) {
    return i - s.end;
  }
};
static_assert(std::sized_sentinel_for<Sized_End, Rows::const_iterator>);
static_assert(Constraint_Input_Iterator<Rows::iterator>);
static_assert(Constraint_Input_Iterator<Constraint_System::const_iterator>);
static_assert(std::input_iterator<Stream<Row_Proxy>>);
static_assert(Constraint_Input_Iterator<
  std::common_iterator<Stream<Row_Proxy>, std::default_sentinel_t>>);
static_assert(!Constraint_Input_Iterator<Stream<Constraint, false>>);
static_assert(!std::copy_constructible<Stream<Constraint, false>>);
static_assert(!std::forward_iterator<Stream<const Constraint&>>);
static_assert(!std::sized_sentinel_for<std::default_sentinel_t,
                                      Stream<const Constraint&>>);
static_assert(!Constraint_Input_Iterator<int>);
static_assert(!Constraint_Input_Iterator<std::back_insert_iterator<Rows>>);
static_assert(!std::is_constructible_v<MIP_Problem, dimension_type, int, int>);
static_assert(!std::is_constructible_v<PIP_Problem, dimension_type, int, int,
                                       Variables_Set>);
static_assert(!std::is_constructible_v<MIP_Problem, dimension_type,
                                       std::vector<int>&>);
static_assert(!std::is_constructible_v<PIP_Problem, dimension_type,
                                       std::vector<int>&, Variables_Set>);
static_assert(!std::is_constructible_v<MIP_Problem, dimension_type,
                                       Rows::iterator, int>);

/*!
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
Rows rows(Representation rep) {
  const Variable x(0);
  return {Constraint(x >= 1, rep), Constraint(x <= 3, rep),
           Constraint(Linear_Expression(0) >= 0, rep)};
}

/*!
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
std::string dump(const Rows& source) {
  std::ostringstream s;
  for (const auto& row : source) row.ascii_dump(s);
  return s.str();
}

/*!
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
template <class Problem>
bool same_rows(const Problem& p, const Rows& source) {
  auto i = p.constraints_begin();
  for (const auto& row : source) {
    if (i == p.constraints_end() || !i->is_equal_to(row)
        || i->representation() != row.representation()) return false;
    ++i;
  }
  return i == p.constraints_end() && p.OK();
}

/*!
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
bool literal_answer(MIP_Problem& p, int expected = 3) {
  if (p.solve() != OPTIMIZED_MIP_PROBLEM) return false;
  Coefficient numerator, denominator;
  p.evaluate_objective_function(p.optimizing_point(), numerator, denominator);
  return numerator == expected * denominator;
}

/*!
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
bool literal_answer(PIP_Problem& p) {
  if (p.solve() != OPTIMIZED_PIP_PROBLEM) return false;
  const auto* solution = p.solution()->as_solution();
  return solution && solution->parametric_values(Variable(0))
    .is_equal_to(Linear_Expression(1));
}

/*!
  \brief A distinct sentinel permits std::common_iterator even for a common
    range.
  \tparam In Source scalar or interval type.
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
template <class In>
struct End {
  In last;
  /*!
    \brief Input-range protocol fixture for single-pass solver construction
      checks.
    \param first First reference coordinate, row or range position.
    \param end Past-the-end position of the selected reference range.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484
  */
  friend bool operator==(const In& first, const End& end) {
    return first == end.last;
  }
};

/*!
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
template <class Problem, class In, class Sent, class... Args>
Problem from_pair(dimension_type dim, In first, Sent last, Args&&... args) {
  if constexpr (std::same_as<In, Sent>) {
    using Common = std::common_iterator<In, End<In>>;
    return Problem(dim, Common(std::move(first)), Common(End<In>{std::move(last)}),
                     std::forward<Args>(args)...);
  } else {
    using Common = std::common_iterator<In, Sent>;
    return Problem(dim, Common(std::move(first)), Common(std::move(last)),
                     std::forward<Args>(args)...);
  }
}

/*!
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
template <class Problem, class R, class... Args>
Problem from_range(dimension_type dim, R&& input, Args&&... args) {
  return from_pair<Problem>(dim, std::ranges::begin(input), std::ranges::end(input),
                   std::forward<Args>(args)...);
}

/*!
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
template <class Result, bool Copyable>
bool stream_profile(Representation rep, bool whole_range, bool integer) {
  auto source = rows(rep);
  const auto before = dump(source);
  Cursor m{&source}, p{&source};
  const Variable x(0);
  const Variables_Set integers = integer ? Variables_Set(x) : Variables_Set();
  auto mip = [&] {
    if (whole_range)
      return from_range<MIP_Problem>(1, Input_Range<Result, Copyable>{&m}, integers,
                         Linear_Expression(x));
    return from_pair<MIP_Problem>(1, Stream<Result, Copyable>(&m), std::default_sentinel,
                       integers, Linear_Expression(x));
  }();
  auto pip = [&] {
    if (whole_range)
      return from_range<PIP_Problem>(1, Input_Range<Result, Copyable>{&p}, Variables_Set());
    return from_pair<PIP_Problem>(1, Stream<Result, Copyable>(&p), std::default_sentinel,
                       Variables_Set());
  }();
  if (m.reads < source.size()
      || p.reads != source.size()) return false;
  for (auto* cursor : {&m, &p}) {
    if (cursor->position != source.size()
        || cursor->advances != source.size()
        || cursor->conversions != (std::is_same_v<Result, Row_Proxy>
                                    ? cursor->reads : 0)) return false;
  }
  if (dump(source) != before || !same_rows(mip, source)
      || !same_rows(pip, source)) return false;
  source.clear();
  return literal_answer(mip) && literal_answer(pip);
}

/*! @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484 */
bool single_pass_values_references_and_proxies() {
  for (auto rep : {DENSE, SPARSE})
    for (bool range : {false, true})
      for (bool integer : {false, true})
        if (!stream_profile<const Constraint&, true>(rep, range, integer)
            || !stream_profile<Constraint, true>(rep, range, integer)
            || !stream_profile<const Constraint, true>(rep, range, integer)
            || !stream_profile<Row_Proxy, true>(rep, range, integer))
          return false;
  return true;
}

/*! @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484 */
bool standard_ranges_sentinels_and_source_ownership() {
  const Variable x(0);
  for (auto rep : {DENSE, SPARSE}) {
    auto source = rows(rep);
    const auto before = dump(source);
    const Arrowless_Input first{source.cbegin()}, last{source.cend()};
    MIP_Problem continuous(1, first, last, Linear_Expression(x));
    MIP_Problem integral(1, first, last, Variables_Set(x), Linear_Expression(x));
    if (!same_rows(continuous, source) || !same_rows(integral, source)
        || !literal_answer(continuous) || !literal_answer(integral)) return false;
    auto values = source | std::views::transform([](const Constraint& c) {
      return Constraint(c);
    });
    auto noncommon = std::ranges::subrange(
      std::counted_iterator(source.begin(), source.size()),
      std::default_sentinel);
    auto unsized = std::ranges::subrange(source.cbegin(),
                                         Unsized_End{source.cend()});
    static_assert(std::ranges::forward_range<decltype(unsized)>);
    static_assert(!std::ranges::sized_range<decltype(unsized)>);
    auto moving = std::ranges::subrange(std::make_move_iterator(source.begin()),
                                        std::make_move_iterator(source.end()));
    auto a = from_range<MIP_Problem>(1, source, Linear_Expression(x));
    auto b = from_range<MIP_Problem>(1, values, Linear_Expression(x));
    auto c = from_pair<MIP_Problem>(1, noncommon.begin(), noncommon.end(), Linear_Expression(x));
    auto d = from_range<MIP_Problem>(1, moving, Linear_Expression(x));
    auto e = from_range<MIP_Problem>(1, rows(rep), Linear_Expression(x));
    auto f = from_range<MIP_Problem>(1, std::as_const(source), Linear_Expression(x), MINIMIZATION);
    auto g = from_range<PIP_Problem>(1, values, Variables_Set());
    auto h = from_range<PIP_Problem>(1, noncommon, Variables_Set());
    auto i = from_range<PIP_Problem>(1, moving, Variables_Set());
    auto j = from_range<PIP_Problem>(1, rows(rep), Variables_Set());
    auto k = from_range<MIP_Problem>(1, unsized, Linear_Expression(x));
    auto l = from_pair<PIP_Problem>(1, unsized.begin(), unsized.end(), Variables_Set());
    auto counted_first = noncommon.begin();
    const auto counted_end = noncommon.end();
    auto lvalue_mip = from_pair<MIP_Problem>(1, counted_first, counted_end, Linear_Expression(x));
    auto lvalue_pip = from_pair<PIP_Problem>(1, counted_first, counted_end, Variables_Set());
    auto moving_mip = from_pair<MIP_Problem>(1, std::make_move_iterator(source.begin()),
                            std::move_sentinel(source.end()),
                            Linear_Expression(x));
    auto moving_pip = from_pair<PIP_Problem>(1, std::make_move_iterator(source.begin()),
                            std::move_sentinel(source.end()), Variables_Set());
    if (counted_first.count() != static_cast<std::ptrdiff_t>(source.size()))
      return false;
    const auto const_first = counted_first;
    auto const_lvalue_mip = from_pair<MIP_Problem>(1, const_first, counted_end, Linear_Expression(x));
    auto const_lvalue_pip = from_pair<PIP_Problem>(1, const_first, counted_end, Variables_Set());
    for (const auto* m : {&a, &b, &c, &d, &e, &f, &k, &lvalue_mip, &const_lvalue_mip, &moving_mip})
      if (!same_rows(*m, source)) return false;
    for (const auto* p : {&g, &h, &i, &j, &l, &lvalue_pip, &const_lvalue_pip, &moving_pip})
      if (!same_rows(*p, source)) return false;
    if (dump(source) != before) return false;
    source.clear();
    for (auto* m : {&a, &b, &c, &d, &e, &k, &lvalue_mip, &const_lvalue_mip, &moving_mip}) if (!literal_answer(*m)) return false;
    if (!literal_answer(f, 1)) return false;
    for (auto* p : {&g, &h, &i, &j, &l, &lvalue_pip, &const_lvalue_pip, &moving_pip}) if (!literal_answer(*p)) return false;
  }
  return true;
}


/*! @verifies PPL-SPEC-001484 */
bool parameterized_single_pass_input() {
  auto source = rows(SPARSE);
  Cursor cursor{&source};
  const Variables_Set parameters(Variable(1));
  auto p = from_pair<PIP_Problem>(2, Stream<Constraint>(&cursor), std::default_sentinel,
                 parameters);
  if (p.parameter_space_dimensions() != parameters || !same_rows(p, source))
    return false;
  source.clear();
  if (p.solve() != OPTIMIZED_PIP_PROBLEM) return false;
  const auto* solution = p.solution()->as_solution();
  if (solution == nullptr) return false;
  const auto& value = solution->parametric_values(Variable(0));
  if (value.inhomogeneous_term() != 1) return false;
  for (dimension_type d = 0; d < value.space_dimension(); ++d)
    if (value.coefficient(Variable(d)) != 0) return false;
  return true;
}

/*!
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
template <class Exception, class Action>
bool rejects(Action action) {
  try { action(); }
  catch (const Exception&) { return true; }
  return false;
}

/*! @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484 */
bool dimensions_strict_rows_and_constraint_system_metadata() {
  const Variable x(0), y(1);
  Constraint_System empty;
  empty.set_space_dimension(2);
  if (!rejects<std::invalid_argument>([&] { auto p = MIP_Problem(1, empty); })
      || !rejects<std::invalid_argument>([&] {
        auto p = MIP_Problem(1, std::as_const(empty));
      }) || !rejects<std::invalid_argument>([&] {
        auto p = MIP_Problem(1, Constraint_System(empty));
      })) return false;
  Rows strict{x > 0, x <= 3};
  if (!rejects<std::invalid_argument>([&] { auto p = from_range<MIP_Problem>(1, strict); }))
    return false;
  auto integer = from_range<MIP_Problem>(1, strict, Variables_Set(x), Linear_Expression(x),
                       MINIMIZATION);
  if (!literal_answer(integer, 1)) return false;
  auto source = rows(SPARSE);
  Cursor cursor{&source};
  auto range = Input_Range<Constraint>{&cursor};
  if (!rejects<std::invalid_argument>([&] {
        auto p = from_range<MIP_Problem>(1, range, Variables_Set(y));
      }) || !rejects<std::invalid_argument>([&] {
        auto p = from_range<MIP_Problem>(1, range, Linear_Expression(y));
      }) || !rejects<std::invalid_argument>([&] {
        auto p = from_range<PIP_Problem>(1, range, Variables_Set(y));
      }) || !rejects<std::length_error>([&] {
        auto p = from_range<MIP_Problem>(MIP_Problem::max_space_dimension()+1, range);
      }) || !rejects<std::length_error>([&] {
        auto p = from_range<PIP_Problem>(PIP_Problem::max_space_dimension()+1, range,
                       Variables_Set());
      })) return false;
  if (cursor.reads || cursor.advances) return false;
  struct Derived_System : Constraint_System {};
  Derived_System derived;
  derived.set_space_dimension(2);
  if (!rejects<std::invalid_argument>([&] { auto p = MIP_Problem(1, derived); }))
    return false;
  return rejects<std::length_error>([&] {
    auto p = from_pair<PIP_Problem>(1, source.cend(), Sized_End{source.cbegin()}, Variables_Set());
  });
}

/*! @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484 */
bool failing_input_stops_at_the_acquired_prefix_and_allows_retry() {
  const Variable x(0), y(1);
  for (auto rep : {DENSE, SPARSE}) {
    const auto source = rows(rep);
    const auto before = dump(source);
    for (bool pip : {false, true}) {
      for (bool fail_read : {false, true}) {
        Cursor cursor{&source};
        if (fail_read) cursor.fail_read = 1;
        else cursor.fail_advance = 1;
        if (!rejects<Input_Failure>([&] {
              auto range = Input_Range<Row_Proxy>{&cursor};
              if (pip) { auto p = from_range<PIP_Problem>(1, range, Variables_Set()); }
              else { auto p = from_range<MIP_Problem>(1, range, Linear_Expression(x)); }
            }) || cursor.position != 1 || cursor.reads < 2
            || cursor.advances != (fail_read ? 1U : 2U)
            || dump(source) != before) return false;
        Cursor retry{&source};
        auto range = Input_Range<Row_Proxy>{&retry};
        if (pip) {
          auto p = from_range<PIP_Problem>(1, range, Variables_Set());
          if (!literal_answer(p)) return false;
        } else {
          auto p = from_range<MIP_Problem>(1, range, Linear_Expression(x));
          if (!literal_answer(p)) return false;
        }
      }
      Rows bad{x >= 1, y >= 0, x <= 3};
      Cursor cursor{&bad};
      if (!rejects<std::invalid_argument>([&] {
            auto range = Input_Range<Constraint>{&cursor};
            if (pip) { auto p = from_range<PIP_Problem>(1, range, Variables_Set()); }
            else { auto p = from_range<MIP_Problem>(1, range); }
          }) || cursor.position != 1 || cursor.reads < 2
          || cursor.advances != 1) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001469
    @verifies PPL-SPEC-001484 */
bool allocation_failures_release_partial_range_construction() {
  const Variable x(0);
  for (auto rep : {DENSE, SPARSE}) {
    auto source = rows(rep);
    const auto before = dump(source);
    for (bool pip : {false, true}) {
      auto construct = [&](Cursor& cursor) {
        auto range = Input_Range<Row_Proxy>{&cursor};
        if (pip) { auto p = from_range<PIP_Problem>(1, range, Variables_Set()); }
        else { auto p = from_range<MIP_Problem>(1, range, Linear_Expression(x)); }
      };
      Cursor probe{&source};
      Test_Allocation::countdown = 4096;
      try { construct(probe); }
      catch (...) { Test_Allocation::countdown = -1; throw; }
      const auto sites = 4096 - Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
      if (sites <= 0 || sites >= 4096) return false;
      for (long position = 0; position < sites; ++position) {
        Cursor cursor{&source};
        Test_Allocation::countdown = position;
        bool failed = false;
        try { construct(cursor); }
        catch (const std::bad_alloc&) { failed = true; }
        catch (...) { Test_Allocation::countdown = -1; throw; }
        const auto left = Test_Allocation::observed_countdown();
        Test_Allocation::countdown = -1;
        if (!failed || left >= 0 || cursor.position > source.size()
            || dump(source) != before) return false;
        Cursor retry{&source};
        construct(retry);
        if (retry.position != source.size()) return false;
      }
    }
  }
  return true;
}

} // namespace

/*!
  \brief Run the constraintinput1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001484
*/
int main() {
  const bool ok = single_pass_values_references_and_proxies()
    && standard_ranges_sentinels_and_source_ownership()
    && parameterized_single_pass_input()
    && dimensions_strict_rows_and_constraint_system_metadata()
    && failing_input_stops_at_the_acquired_prefix_and_allows_retry()
    && allocation_failures_release_partial_range_construction();
  std::cout << (ok ? "PASS" : "FAIL") << '\n';
  return ok ? 0 : 1;
}
