/* Internal Box status assertions and reloadable cached claims.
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

#include "ppl-config.h"
#include "Rational_Interval.hh"
#include "Box_defs.hh"
#include <array>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <streambuf>

namespace Parma_Polyhedra_Library {

struct Box_Status_Test_Access {
  /*!
    @verifies PPL-SPEC-000673
  */
  template <typename Box_Type>
  static bool
  exhaustive_invariants() {
    typedef typename Box_Type::Status Local_Status;
    unsigned accepted = 0;
    for (unsigned conjunction = 0; conjunction != 8; ++conjunction) {
      const bool current = conjunction & 1;
      const bool empty = conjunction & 2;
      const bool universe = conjunction & 4;
      // A stale empty assertion has no meaning until refreshed. Only the
      // conjunction of current emptiness and universality is contradictory.
      const bool expected = !(current && empty && universe);
      Local_Status status;
      if (current) {
        status.set_empty_up_to_date();
      }
      if (empty) {
        status.set_empty();
      }
      if (universe) {
        status.set_universe();
      }
      std::ostringstream diagnostic;
      bool actual;
      {
        /* @verifies PPL-SPEC-000673 */
        struct Restore {
          std::streambuf* previous;

          /* @verifies PPL-SPEC-000673 */
          ~Restore() {
            std::cerr.rdbuf(previous);
          }
        } restore = {std::cerr.rdbuf(diagnostic.rdbuf())};

        actual = status.OK();
      }
      std::string expected_diagnostic;
#ifndef PPL_NDEBUG
      if (!expected) {
        expected_diagnostic =
          "The status asserts emptiness and universality at the same time.\n";
      }
#endif // !defined(PPL_NDEBUG)
      if (actual != expected || diagnostic.str() != expected_diagnostic) {
        std::cerr << "conjunction=" << conjunction << " expected=" << expected
                  << " actual=" << actual
                  << " diagnostic=" << diagnostic.str();
        return false;
      }
      accepted += actual;
    }
    return accepted == 7;
  }

  /*!
    @verifies PPL-SPEC-000672
  */
  template <typename Box_Type>
  static bool
  conjunctions() {
    typedef typename Box_Type::Status Local_Status;
    typedef typename Local_Status::flags_t flags_t;
    const std::array<flags_t, 8> masks = {
      {0, Local_Status::EMPTY_UP_TO_DATE, Local_Status::EMPTY,
       Local_Status::EMPTY_UP_TO_DATE | Local_Status::EMPTY, Local_Status::UNIVERSE,
       Local_Status::EMPTY_UP_TO_DATE | Local_Status::UNIVERSE,
       Local_Status::EMPTY | Local_Status::UNIVERSE,
       Local_Status::EMPTY_UP_TO_DATE | Local_Status::EMPTY | Local_Status::UNIVERSE}};
    const std::array<std::array<bool, 8>, 7> expected = {
      {{{true, false, false, false, false, false, false, false}},
       {{true, true, false, false, false, false, false, false}},
       {{true, false, true, false, false, false, false, false}},
       {{true, true, true, true, false, false, false, false}},
       {{true, false, false, false, true, false, false, false}},
       {{true, true, false, false, true, true, false, false}},
       {{true, false, true, false, true, false, true, false}}}};
    for (std::size_t state = 0; state != expected.size(); ++state) {
      Local_Status status;
      if (!status.OK()) {
        return false;
      }
      if (state == 1 || state == 3 || state == 5) {
        status.set_empty_up_to_date();
        if (!status.OK()) {
          return false;
        }
      }
      if (state == 2 || state == 3 || state == 6) {
        status.set_empty();
        if (!status.OK()) {
          return false;
        }
      }
      if (state >= 4) {
        status.set_universe();
        if (!status.OK()) {
          return false;
        }
      }
      // Stale EMPTY and UNIVERSE may coexist without EMPTY_UP_TO_DATE.
      for (std::size_t query = 0; query != masks.size(); ++query) {
        if (status.test_all(masks.at(query)) !=
            expected.at(state).at(query)) {
          return false;
        }
      }
    }
    return true;
  }

  /*!
    \brief Stream failure control for interval-status text checks.
    @verifies PPL-SPEC-000674
    @verifies PPL-SPEC-000675
  */
  struct Buffer_Error {};

  /*!
    \brief Stream failure control for interval-status text checks.
    @verifies PPL-SPEC-000674
    @verifies PPL-SPEC-000675
  */
  class Reject_Output : public std::streambuf {
    /*!
      \brief Stream failure control for interval-status text checks.
      \return Failure/short-delivery result selected by this stream control.
      @verifies PPL-SPEC-000674
      @verifies PPL-SPEC-000675
    */
    std::streamsize
    xsputn(const char*, std::streamsize) override {
      return 0;
    }

    /*!
      \brief Stream failure control for interval-status text checks.
      \return Failure/short-delivery result selected by this stream control.
      @verifies PPL-SPEC-000674
      @verifies PPL-SPEC-000675
    */
    int_type
    overflow(int_type) override {
      return traits_type::eof();
    }
  };

  /*!
    \brief Stream failure control for interval-status text checks.
    @verifies PPL-SPEC-000674
    @verifies PPL-SPEC-000675
  */
  class Throw_Input : public std::streambuf {
    /*!
      \brief Stream failure control for interval-status text checks.
      \return Failure/short-delivery result selected by this stream control.
      @verifies PPL-SPEC-000674
      @verifies PPL-SPEC-000675
    */
    int_type
    underflow() override {
      throw Buffer_Error();
    }
  };

  using Box_Type = Box<Rational_Interval>;
  using Status = Box_Type::Status;

  /*!
    @verifies PPL-SPEC-000671
    @verifies PPL-SPEC-000672
    @verifies PPL-SPEC-000675
  */
  static unsigned
  bits(const Status& value) {
    return unsigned(value.test_empty_up_to_date()) +
           2U * unsigned(value.test_empty()) +
           4U * unsigned(value.test_universe());
  }

  /*!
    @verifies PPL-SPEC-000671
    @verifies PPL-SPEC-000672
    @verifies PPL-SPEC-000675
  */
  static Status
  state(unsigned value) {
    Status result;
    if (value & 1U) {
      result.set_empty_up_to_date();
    }
    if (value & 2U) {
      result.set_empty();
    }
    if (value & 4U) {
      result.set_universe();
    }
    return result;
  }

  /*!
    @verifies PPL-SPEC-000675
  */
  static std::string
  field(unsigned index, bool on) {
    static const char* const words[] = {"EUP", "EM", "UN"};
    return std::string(on ? "+" : "-") + words[index];
  }

  /*!
    @verifies PPL-SPEC-000675
  */
  static std::string
  representation(unsigned value, unsigned count = 3) {
    std::string result;
    for (unsigned index = 0; index != count; ++index) {
      result += field(index, (value & (1U << index)) != 0) + ' ';
    }
    return result;
  }

  /*! @verifies PPL-SPEC-000671 Checks zero construction and independent
   * copy/assignment lifetimes without initialization. */
  static bool
  ownership() {
    Status initial;
    if (bits(initial) != 0 || !initial.OK()) {
      return false;
    }
    for (unsigned value = 0; value != 8; ++value) {
      Status original = state(value), copy(original), assigned;
      Status& self = assigned;
      if (&(assigned = original) != &assigned ||
          &(assigned = self) != &assigned) {
        return false;
      }
      original.reset_empty();
      original.reset_empty_up_to_date();
      original.reset_universe();
      if (bits(copy) != value || bits(assigned) != value) {
        return false;
      }
      Status survivor;
      {
        const Status temporary = state(value);
        survivor = temporary;
      }
      if (bits(survivor) != value) {
        return false;
      }
    }
    return true;
  }

  /*! @verifies PPL-SPEC-000672 Checks independent setters/resetters and
   * all-bit/any-bit masks against literal bit-vector models. */
  static bool
  flag_transitions() {
    for (unsigned value = 0; value != 8; ++value) {
      const Status original = state(value);
      for (unsigned mask = 0; mask != 8; ++mask) {
        if (original.test_all(mask) != ((value & mask) == mask) ||
            original.test_any(mask) != ((value & mask) != 0)) {
          return false;
        }
        Status updated(original);
        updated.set(mask);
        if (bits(updated) != (value | mask)) {
          return false;
        }
        updated = original;
        updated.reset(mask);
        if (bits(updated) != (value & ~mask)) {
          return false;
        }
      }
      for (unsigned index = 0; index != 3; ++index) {
        Status updated(original);
        if (index == 0) {
          updated.set_empty_up_to_date();
        } else if (index == 1) {
          updated.set_empty();
        } else {
          updated.set_universe();
        }
        if (bits(updated) != (value | (1U << index))) {
          return false;
        }
        if (index == 0) {
          updated.reset_empty_up_to_date();
        } else if (index == 1) {
          updated.reset_empty();
        } else {
          updated.reset_universe();
        }
        if (bits(updated) != (value & ~(1U << index))) {
          return false;
        }
      }
    }
    return true;
  }

  /*! @verifies PPL-SPEC-000674 Checks exact ASCII field order, signs, final
     delimiter and nonmutating output.
      @verifies PPL-SPEC-000675 Checks all valid loaded triples, replacement
     histories and trailing framing.
  */
  static bool
  text_roundtrip() {
    for (unsigned value = 0; value != 7; ++value) {
      const Status original = state(value);
      std::ostringstream out;
      original.ascii_dump(out);
      if (out.str() != representation(value) || bits(original) != value) {
        return false;
      }
      std::ostringstream diagnostic;
      {
        struct Restore {
          std::streambuf* prior;

          ~Restore() {
            std::cerr.rdbuf(prior);
          }
        } restore{std::cerr.rdbuf(diagnostic.rdbuf())};

        original.ascii_dump();
        original.print();
      }
      if (
        diagnostic.str() !=
          representation(value) +
            "No user level output operator defined for Box<ITV>::Status.\n" ||
        bits(original) != value) {
        return false;
      }
      for (unsigned entry = 0; entry != 7; ++entry) {
        Status receiver = state(entry);
        std::istringstream in(out.str() + "NEXT");
        if (!receiver.ascii_load(in) || !receiver.OK() ||
            bits(receiver) != value) {
          return false;
        }
        std::string next;
        if (!(in >> next) || next != "NEXT") {
          return false;
        }
      }
    }
    return true;
  }

  /*! @verifies PPL-SPEC-000675 Checks false return and exactly the committed
   * prefix on missing/malformed fields. */
  static bool
  text_partial_failure() {
    for (unsigned entry = 0; entry != 7; ++entry) {
      for (unsigned target = 0; target != 7; ++target) {
        for (unsigned count = 0; count != 3; ++count) {
          for (const std::string& suffix :
               {std::string(), std::string("BAD"), std::string("?EUP"),
                field(count, true) + "x"}) {
            Status receiver = state(entry);
            std::istringstream in(representation(target, count) + suffix);
            const unsigned mask = (1U << count) - 1U;
            if (receiver.ascii_load(in) ||
                bits(receiver) != ((entry & ~mask) | (target & mask))) {
              return false;
            }
          }
        }
      }
    }
    return true;
  }

  /*! @verifies PPL-SPEC-000674 Checks ordinary field formatting, source
     preservation and output exception masks.
      @verifies PPL-SPEC-000675 Checks bounded/whitespace-controlled
     extraction and throwing input.
  */
  static bool
  stream_states() {
    const Status source = state(1);
    std::ostringstream formatted;
    formatted << std::right << std::setfill('.') << std::setw(6);
    source.ascii_dump(formatted);
    if (formatted.str() != ".....+EUP -EM -UN " || bits(source) != 1) {
      return false;
    }
    Status receiver = state(2);
    std::istringstream limited("+EUP -EM -UN");
    limited >> std::setw(2);
    if (receiver.ascii_load(limited) || bits(receiver) != 2) {
      return false;
    }
    std::istringstream unskipped("+EUP -EM -UN");
    unskipped >> std::noskipws;
    if (receiver.ascii_load(unskipped) || bits(receiver) != 3) {
      return false;
    }
    Reject_Output output_buffer;
    std::ostream failed(&output_buffer);
    source.ascii_dump(failed);
    if (!failed.bad() || bits(source) != 1) {
      return false;
    }
    failed.clear();
    failed.exceptions(std::ios::badbit);
    bool caught = false;
    try {
      source.ascii_dump(failed);
    } catch (const std::ios_base::failure&) {
      caught = true;
    }
    if (!caught || bits(source) != 1) {
      return false;
    }
    Throw_Input input_buffer;
    std::istream throwing(&input_buffer);
    throwing >> std::noskipws;
    throwing.exceptions(std::ios::badbit);
    caught = false;
    try {
      receiver.ascii_load(throwing);
    } catch (const Buffer_Error&) {
      caught = true;
    }
    return caught && throwing.bad() && bits(receiver) == 3;
  }

  /*! @verifies PPL-SPEC-000675 Checks the field reader's signs, exact keyword
   * and unchanged output Boolean on rejection. */
  static bool
  field_reader() {
    for (const std::string token : {"+EUP", "-EUP"}) {
      std::istringstream in(token + " NEXT");
      bool positive = token[0] != '+';
      if (!Implementation::Boxes::get_field(in, "EUP", positive) ||
          positive != (token[0] == '+')) {
        return false;
      }
      std::string next;
      if (!(in >> next) || next != "NEXT") {
        return false;
      }
    }
    for (const std::string token :
         {"", "+", "-", "EUP", "?EUP", "+EM", "+EUPx"}) {
      for (bool entry : {false, true}) {
        std::istringstream in(token);
        bool positive = entry;
        if (Implementation::Boxes::get_field(in, "EUP", positive) ||
            positive != entry) {
          return false;
        }
      }
    }
    return true;
  }

  /*! @verifies PPL-SPEC-000675 Checks completed contradictory fields return
        false with committed claims, retained framing and consistent
     replacement. */
  static bool
  completed_contradictions_are_rejected() {
    for (unsigned entry = 0; entry != 8; ++entry) {
      Status receiver = state(entry);
      std::istringstream input(representation(7) + "NEXT");
      std::ostringstream diagnostic;
      bool accepted;
      {
        struct Restore {
          std::streambuf* prior;

          ~Restore() {
            std::cerr.rdbuf(prior);
          }
        } restore{std::cerr.rdbuf(diagnostic.rdbuf())};

        accepted = receiver.ascii_load(input);
      }
      std::string next;
      if (accepted || bits(receiver) != 7 || !(input >> next) ||
          next != "NEXT") {
        return false;
      }
      for (unsigned replacement = 0; replacement != 7; ++replacement) {
        std::istringstream valid(representation(replacement));
        if (!receiver.ascii_load(valid) || !receiver.OK() ||
            bits(receiver) != replacement) {
          return false;
        }
      }
    }
    return true;
  }
};

} // namespace Parma_Polyhedra_Library

/*!
  @verifies PPL-SPEC-000672
  @verifies PPL-SPEC-000673
*/
using Access = Parma_Polyhedra_Library::Box_Status_Test_Access;
/*!
  @verifies PPL-SPEC-000672
  @verifies PPL-SPEC-000673
*/
using Box_Type = Access::Box_Type;

/*! @verifies PPL-SPEC-000673 Checks all eight claim conjunctions and the
 * exact diagnostic for a contradictory one. */
static bool
status_invariants() {
  return Access::exhaustive_invariants<Box_Type>();
}

/*! @verifies PPL-SPEC-000672 Checks all mask conjunctions for the seven legal
 * cached states. */
static bool
status_conjunctions() {
  return Access::conjunctions<Box_Type>();
}

/*!
  \brief Run the boxstatusspec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000671
  @verifies PPL-SPEC-000672
  @verifies PPL-SPEC-000673
  @verifies PPL-SPEC-000674
  @verifies PPL-SPEC-000675
*/
int
main() {
#define RUN_CASE(name)                                                       \
  do {                                                                       \
    if (!name()) {                                                           \
      std::cerr << #name << " failed\n";                                     \
      return 1;                                                              \
    }                                                                        \
  } while (false)
  RUN_CASE(Access::ownership);
  RUN_CASE(Access::flag_transitions);
  RUN_CASE(status_invariants);
  RUN_CASE(status_conjunctions);
  RUN_CASE(Access::text_roundtrip);
  RUN_CASE(Access::text_partial_failure);
  RUN_CASE(Access::field_reader);
  RUN_CASE(Access::stream_states);
  RUN_CASE(Access::completed_contradictions_are_rejected);
#undef RUN_CASE
  return 0;
}
