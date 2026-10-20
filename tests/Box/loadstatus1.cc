/* Test replacement of Box status when loading valid dumps.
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
#include <array>
#include <sstream>
#include <string>
#include <initializer_list>
#include <vector>
#include <type_traits>
namespace Parma_Polyhedra_Library {

struct Box_Status_Test_Access {
  template <typename Box_Type>
  static bool exhaustive_invariants() {
    typedef typename Box_Type::Status Status;
    unsigned accepted = 0;
    for (unsigned conjunction = 0; conjunction != 8; ++conjunction) {
      const bool current = conjunction & 1;
      const bool empty = conjunction & 2;
      const bool universe = conjunction & 4;
      // A stale empty assertion has no meaning until refreshed. Only the
      // conjunction of current emptiness and universality is contradictory.
      const bool expected = !(current && empty && universe);
      Status status;
      if (current)
        status.set_empty_up_to_date();
      if (empty)
        status.set_empty();
      if (universe)
        status.set_universe();
      std::ostringstream diagnostic;
      bool actual;
      {
        struct Restore {
          std::streambuf* previous;
          ~Restore() { std::cerr.rdbuf(previous); }
        } restore = {std::cerr.rdbuf(diagnostic.rdbuf())};
        actual = status.OK();
      }
      std::string expected_diagnostic;
#ifndef PPL_NDEBUG
      if (!expected)
        expected_diagnostic
          = "The status asserts emptiness and universality at the same time.\n";
#endif // !defined(PPL_NDEBUG)
      if (actual != expected || diagnostic.str() != expected_diagnostic) {
        nout << "conjunction=" << conjunction << " expected=" << expected
             << " actual=" << actual << " diagnostic=" << diagnostic.str();
        return false;
      }
      accepted += actual;
    }
    return accepted == 7;
  }

  template <typename Box_Type>
  static bool conjunctions() {
    typedef typename Box_Type::Status Status;
    typedef typename Status::flags_t flags_t;
    const std::array<flags_t, 8> masks = {{
      0, Status::EMPTY_UP_TO_DATE, Status::EMPTY,
      Status::EMPTY_UP_TO_DATE | Status::EMPTY, Status::UNIVERSE,
      Status::EMPTY_UP_TO_DATE | Status::UNIVERSE,
      Status::EMPTY | Status::UNIVERSE,
      Status::EMPTY_UP_TO_DATE | Status::EMPTY | Status::UNIVERSE
    }};
    const std::array<std::array<bool, 8>, 7> expected = {{
      {{true, false, false, false, false, false, false, false}},
      {{true, true,  false, false, false, false, false, false}},
      {{true, false, true,  false, false, false, false, false}},
      {{true, true,  true,  true,  false, false, false, false}},
      {{true, false, false, false, true,  false, false, false}},
      {{true, true,  false, false, true,  true,  false, false}},
      {{true, false, true,  false, true,  false, true,  false}}
    }};
    for (std::size_t state = 0; state != expected.size(); ++state) {
      Status status;
      if (!status.OK())
        return false;
      if (state == 1 || state == 3 || state == 5) {
        status.set_empty_up_to_date();
        if (!status.OK())
          return false;
      }
      if (state == 2 || state == 3 || state == 6) {
        status.set_empty();
        if (!status.OK())
          return false;
      }
      if (state >= 4) {
        status.set_universe();
        if (!status.OK())
          return false;
      }
      // Stale EMPTY and UNIVERSE may coexist without EMPTY_UP_TO_DATE.
      for (std::size_t query = 0; query != masks.size(); ++query) {
        if (status.test_all(masks.at(query)) != expected.at(state).at(query))
          return false;
      }
    }
    return true;
  }
};

} // namespace Parma_Polyhedra_Library

namespace {

bool
private_box_status_checker_distinguishes_stale_and_current_emptiness() {
  return Box_Status_Test_Access::exhaustive_invariants<TBox>();
}

bool
private_box_status_tests_conjunctions_of_legal_cached_flags() {
  return Box_Status_Test_Access::conjunctions<TBox>();
}

bool valid_box_load_replaces_zero_dimensional_empty() {
  const TBox source(0);
  std::ostringstream output;
  source.ascii_dump(output);
  TBox destination(0, EMPTY);
  std::istringstream input(output.str());
  return destination.ascii_load(input) && destination.OK()
    && destination.space_dimension() == 0 && !destination.is_empty()
    && destination.is_universe();
}
bool valid_box_load_replaces_initialized_state_histories() {
  const Variable A(0), B(1);
  TBox bounded(2);
  bounded.add_constraint(A >= -2);
  bounded.add_constraint(A <= 3);
  bounded.add_constraint(B == 1);
  TBox initialized_empty(3);
  initialized_empty.add_constraint(Linear_Expression(0) >= 1);
  const std::vector<TBox> sources = {
    TBox(0, EMPTY), TBox(0), initialized_empty, TBox(3), bounded,
    initialized_empty, bounded, TBox(0), TBox(0, EMPTY)
  };
  TBox destination(0, EMPTY);
  for (const TBox& source : sources) {
    std::ostringstream output;
    source.ascii_dump(output);
    std::istringstream input(output.str());
    if (!destination.ascii_load(input) || !destination.OK()
        || NNC_Polyhedron(destination) != NNC_Polyhedron(source))
      return false;
  }
  return true;
}
bool loaded_box_can_be_mutated_after_empty_replacement() {
  const Variable A(0);
  TBox source(1);
  source.add_constraint(A >= 1);
  source.add_constraint(A <= 3);
  std::ostringstream output;
  source.ascii_dump(output);
  TBox destination(0, EMPTY);
  std::istringstream input(output.str());
  if (!destination.ascii_load(input))
    return false;
  destination.affine_image(A, 2*A+1);
  NNC_Polyhedron expected(1);
  expected.add_constraint(A >= 3);
  expected.add_constraint(A <= 7);
  return destination.OK() && NNC_Polyhedron(destination) == expected;
}
template <typename Box_Type>
std::string empty_box_codec_dump(const Box_Type& box) {
  std::ostringstream output;
  box.ascii_dump(output);
  return output.str();
}

template <typename Box_Type>
bool fresh_empty_box_roundtrips() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    const Box_Type source(dim, EMPTY);
    std::istringstream input(empty_box_codec_dump(source) + " FRAME_END");
    Box_Type decoded(2);
    if (!decoded.ascii_load(input) || !decoded.OK() || !decoded.is_empty()
        || decoded.space_dimension() != dim
        || !source.OK() || !source.is_empty()
        || source.space_dimension() != dim)
      return false;
    std::string trailer;
    if (!(input >> trailer) || trailer != "FRAME_END")
      return false;
  }
  return true;
}

template <typename Box_Type>
bool empty_box_records_use_valid_universe_intervals() {
  typedef typename Box_Type::interval_type Interval_Type;
  for (dimension_type dim : {1U, 3U}) {
    const Box_Type source(dim, EMPTY);
    std::istringstream input(empty_box_codec_dump(source) + " FRAME_END");
    // The unchanged Box prefix consists of its three status words and dimension.
    std::string word;
    for (unsigned i = 0; i != 3; ++i) {
      if (!(input >> word))
        return false;
    }
    dimension_type encoded_dim;
    if (!(input >> word >> encoded_dim) || word != "space_dim"
        || encoded_dim != dim)
      return false;
    for (dimension_type i = 0; i != dim; ++i) {
      Interval_Type coordinate;
      coordinate.assign(UNIVERSE);
      if (!coordinate.ascii_load(input) || !coordinate.OK()
          || !coordinate.is_universe())
        return false;
    }
    if (!(input >> word) || word != "FRAME_END")
      return false;
  }
  return true;
}

template <typename Box_Type>
bool empty_box_reused_receiver_and_framed_histories() {
  // Direct construction avoids copying an inactive coordinate payload.
  std::ostringstream output;
  { const Box_Type source(3, EMPTY); source.ascii_dump(output); }
  { const Box_Type source(0); source.ascii_dump(output); }
  { const Box_Type source(0, EMPTY); source.ascii_dump(output); }
  { const Box_Type source(2); source.ascii_dump(output); }
  { const Box_Type source(1, EMPTY); source.ascii_dump(output); }
  output << "FRAME_END";
  struct State {
    dimension_type dimension;
    bool empty;
  };
  const std::initializer_list<State> states = {
    {3, true}, {0, false}, {0, true}, {2, false}, {1, true}
  };
  std::istringstream input(output.str());
  Box_Type decoded(1);
  for (const State& state : states) {
    if (!decoded.ascii_load(input) || !decoded.OK()
        || decoded.space_dimension() != state.dimension
        || decoded.is_empty() != state.empty
        || (!state.empty && !decoded.is_universe()))
      return false;
  }
  std::string trailer;
  return bool(input >> trailer) && trailer == "FRAME_END";
}

template <typename Box_Type>
bool empty_box_dump_preserves_an_independent_bounded_owner() {
  const Variable A(0), B(1);
  Box_Type bounded(2);
  bounded.add_constraint(A >= -2);
  bounded.add_constraint(A <= 3);
  bounded.add_constraint(B == 1);
  const std::string before = empty_box_codec_dump(bounded);
  const Box_Type empty(3, EMPTY);
  const std::string first = empty_box_codec_dump(empty);
  const std::string second = empty_box_codec_dump(empty);
  if (first != second || !empty.OK() || !empty.is_empty()
      || empty_box_codec_dump(bounded) != before)
    return false;
  Box_Type decoded;
  std::istringstream input(before);
  return decoded.ascii_load(input) && decoded.OK() && decoded == bounded;
}

struct Empty_Box_Nonempty_Interval_Policy : Rational_Interval_Info_Policy {
  static const bool may_be_empty = false;
  static const bool cache_empty = false;
};
typedef Interval<mpq_class,
                 Interval_Info_Bitset<unsigned,
                                     Empty_Box_Nonempty_Interval_Policy> >
  Empty_Box_Nonempty_Interval;

// A supported extension that needs only the operations Box already uses.
// It deliberately has no Degenerate_Element constructor.
class Empty_Box_Assign_Only_Interval : public Empty_Box_Nonempty_Interval {
public:
  Empty_Box_Assign_Only_Interval() = default;
  bool OK() const { return Empty_Box_Nonempty_Interval::OK(); }
};
static_assert(!std::is_constructible<Empty_Box_Assign_Only_Interval,
                                     Degenerate_Element>::value,
              "The fixture must not add a degenerate-element constructor");

bool fresh_empty_boxes_serialize_without_reading_inactive_coordinates() {
  if (!fresh_empty_box_roundtrips<TBox>())
    return false;
  // Ordinary make check selects only the rational TBox. Exercise every
  // supported native payload representation in that configuration too.
#if PPL_SUPPORTED_FLOAT
  if (!fresh_empty_box_roundtrips<Box<fl_r_oc> >()
      || !empty_box_records_use_valid_universe_intervals<Box<fl_r_oc> >())
    return false;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if (!fresh_empty_box_roundtrips<Box<db_r_oc> >()
      || !empty_box_records_use_valid_universe_intervals<Box<db_r_oc> >())
    return false;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!fresh_empty_box_roundtrips<Box<ld_r_oc> >()
      || !empty_box_records_use_valid_universe_intervals<Box<ld_r_oc> >())
    return false;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}
bool empty_box_coordinate_records_are_canonical_universe_intervals() {
  return empty_box_records_use_valid_universe_intervals<TBox>();
}
bool empty_box_load_replaces_reused_receiver_and_preserves_framing() {
  return empty_box_reused_receiver_and_framed_histories<TBox>();
}
bool empty_box_serialization_preserves_independent_bounded_owner() {
  return empty_box_dump_preserves_an_independent_bounded_owner<TBox>();
}
bool empty_box_serialization_requires_only_default_and_universe_assignment() {
  typedef Box<Empty_Box_Assign_Only_Interval> Box_Type;
  return fresh_empty_box_roundtrips<Box_Type>()
    && empty_box_records_use_valid_universe_intervals<Box_Type>()
    && empty_box_reused_receiver_and_framed_histories<Box_Type>();
}
// set_interval() deliberately invalidates the cached emptiness result.  Dump
// before any geometry query: the record must retain that genuinely stale
// status, and the loader must replace a receiver's previous empty certificate.
template <typename Box_Type>
bool stale_nonempty_box_record() {
  const Variable A(0), B(1);
  Box_Type coordinate(1);
  coordinate.add_constraint(2*A >= -3);
  coordinate.add_constraint(2*A <= 5);
  Box_Type source(2);
  source.add_constraint(B == 1);
  source.set_interval(A, coordinate.get_interval(A));
  const std::string record = empty_box_codec_dump(source);
  std::istringstream prefix(record);
  std::string status;
  if (!(prefix >> status) || status != "-EUP"
      || empty_box_codec_dump(source) != record)
    return false;

  Box_Type decoded(3, EMPTY);
  std::istringstream input(record + " FRAME_END");
  if (!decoded.ascii_load(input) || !decoded.OK())
    return false;
  std::string trailer;
  if (!(input >> trailer) || trailer != "FRAME_END")
    return false;
  NNC_Polyhedron expected(2);
  expected.add_constraint(2*A >= -3);
  expected.add_constraint(2*A <= 5);
  expected.add_constraint(B == 1);
  if (NNC_Polyhedron(decoded) != expected || NNC_Polyhedron(source) != expected)
    return false;
  const NNC_Polyhedron original_expected(expected);
  decoded.affine_image(B, 2*B + 1);
  expected.affine_image(B, 2*B + 1);
  return decoded.OK() && NNC_Polyhedron(decoded) == expected
    && NNC_Polyhedron(source) == original_expected;
}

// An empty coordinate is a valid interval.  Until a public emptiness query,
// its owner can have a stale nonempty cache; the codec must preserve the empty
// Cartesian product without inventing initialized payloads or a fresh flag.
template <typename Box_Type>
bool stale_empty_box_records() {
  typedef typename Box_Type::interval_type Interval_Type;
  Interval_Type empty;
  empty.assign(EMPTY);
  for (dimension_type dimension : {1U, 2U, 3U}) {
    Box_Type source(dimension);
    source.set_interval(Variable(dimension - 1), empty);
    const std::string record = empty_box_codec_dump(source);
    std::istringstream prefix(record);
    std::string status;
    if (!(prefix >> status) || status != "-EUP"
        || empty_box_codec_dump(source) != record)
      return false;
    Box_Type decoded(2);
    std::istringstream input(record + " FRAME_END");
    if (!decoded.ascii_load(input) || !decoded.OK()
        || decoded.space_dimension() != dimension || !decoded.is_empty()
        || NNC_Polyhedron(decoded) != NNC_Polyhedron(dimension, EMPTY)
        || !source.OK() || !source.is_empty())
      return false;
    std::string trailer;
    if (!(input >> trailer) || trailer != "FRAME_END")
      return false;
    decoded.add_space_dimensions_and_embed(1);
    if (!decoded.OK() || !decoded.is_empty()
        || decoded.space_dimension() != dimension + 1)
      return false;
  }
  return true;
}

bool stale_nonempty_box_roundtrip_replaces_a_cached_empty_receiver() {
  if (!stale_nonempty_box_record<TBox>())
    return false;
#if PPL_SUPPORTED_FLOAT
  if (!stale_nonempty_box_record<Box<fl_r_oc>>())
    return false;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if (!stale_nonempty_box_record<Box<db_r_oc>>())
    return false;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!stale_nonempty_box_record<Box<ld_r_oc>>())
    return false;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

bool stale_empty_box_roundtrip_preserves_the_empty_cartesian_product() {
  if (!stale_empty_box_records<TBox>())
    return false;
#if PPL_SUPPORTED_FLOAT
  if (!stale_empty_box_records<Box<fl_r_oc>>())
    return false;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if (!stale_empty_box_records<Box<db_r_oc>>())
    return false;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!stale_empty_box_records<Box<ld_r_oc>>())
    return false;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

}
BEGIN_MAIN
  DO_TEST(private_box_status_checker_distinguishes_stale_and_current_emptiness);
  DO_TEST(valid_box_load_replaces_zero_dimensional_empty);
  DO_TEST(valid_box_load_replaces_initialized_state_histories);
  DO_TEST(loaded_box_can_be_mutated_after_empty_replacement);
  DO_TEST(private_box_status_tests_conjunctions_of_legal_cached_flags);
  DO_TEST(fresh_empty_boxes_serialize_without_reading_inactive_coordinates);
  DO_TEST(empty_box_coordinate_records_are_canonical_universe_intervals);
  DO_TEST(empty_box_load_replaces_reused_receiver_and_preserves_framing);
  DO_TEST(empty_box_serialization_preserves_independent_bounded_owner);
  DO_TEST(empty_box_serialization_requires_only_default_and_universe_assignment);
  DO_TEST(stale_nonempty_box_roundtrip_replaces_a_cached_empty_receiver);
  DO_TEST(stale_empty_box_roundtrip_preserves_the_empty_cartesian_product);
END_MAIN
