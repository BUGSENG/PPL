/* Internal domain-status contracts and parser regression tests.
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
#include "Grid_defs.hh"
#include "Polyhedron_defs.hh"
#include "BD_Shape_defs.hh"
#include "Octagonal_Shape_defs.hh"
#include <array>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <type_traits>

#if !defined(NDEBUG) && PPL_CXX_SUPPORTS_ATTRIBUTE_WEAK &&                   \
  !(defined(__CYGWIN__) && defined(__x86_64__)) && !defined(__MINGW32__)
#define PPL_TEST_STATUS_ASSERTION_GUARD 1

namespace {

struct Status_Assertion_Failure {};
} // namespace
#if defined(__has_attribute)
#if __has_attribute(no_profile_instrument_function)
#define PPL_TEST_STATUS_NO_PROFILE                                           \
  __attribute__((no_profile_instrument_function))
#endif
#endif
#ifndef PPL_TEST_STATUS_NO_PROFILE
#define PPL_TEST_STATUS_NO_PROFILE
#endif
/// @cond PPL_TEST_DIAGNOSTIC_REPLACEMENTS
namespace Parma_Polyhedra_Library {

// Capture the documented weak assertion callback; default abort bodies are
// tested by assertionsspec1. This replacement must not receive their
// counters.
[[noreturn]] PPL_TEST_STATUS_NO_PROFILE void
ppl_assertion_failed(const char*, const char*, unsigned int, const char*) {
  throw Status_Assertion_Failure();
}
} // namespace Parma_Polyhedra_Library

/// @endcond
#endif

namespace Parma_Polyhedra_Library {

/*!
  \brief Reference bit positions index named claims, independently of native
    masks.
  \tparam Status Status value type supplying the named-claim operations.
  @verifies PPL-SPEC-001603
  @verifies PPL-SPEC-001608
  @verifies PPL-SPEC-001613
  @verifies PPL-SPEC-001618
*/
template <typename Status>
struct Status_Claim {
  unsigned int bit;
  const char* keyword;
  bool (Status::*test)() const;
  void (Status::*set)();
  void (Status::*reset)();
};

struct Polyhedron_Status_Test_Access {
  /*!
    \brief Independent status profile for the exhaustive named-claim checks.
    @verifies PPL-SPEC-001602
    @verifies PPL-SPEC-001603
    @verifies PPL-SPEC-001604
    @verifies PPL-SPEC-001605
    @verifies PPL-SPEC-001606
  */
  struct Profile {
    using Status = Polyhedron::Status;
    static constexpr unsigned int limit = 512;
    static constexpr bool large = true;
    static constexpr bool bd = false;
    static constexpr bool octagonal = false;

    /*!
      \brief Translate independent claim bits without relying on native flag
        positions.
      \param bits Independent named-claim bitset to encode or install.
      \return Corresponding native status flag word.
      @verifies PPL-SPEC-001602
      @verifies PPL-SPEC-001603
      @verifies PPL-SPEC-001604
      @verifies PPL-SPEC-001605
      @verifies PPL-SPEC-001606
    */
    static typename Status::flags_t
    native(unsigned int bits) {
      typename Status::flags_t mask = 0;
      if (bits & 1u) {
        mask |= Status::EMPTY;
      }
      if (bits & 2u) {
        mask |= Status::C_UP_TO_DATE;
      }
      if (bits & 4u) {
        mask |= Status::G_UP_TO_DATE;
      }
      if (bits & 8u) {
        mask |= Status::C_MINIMIZED;
      }
      if (bits & 16u) {
        mask |= Status::G_MINIMIZED;
      }
      if (bits & 32u) {
        mask |= Status::SAT_C_UP_TO_DATE;
      }
      if (bits & 64u) {
        mask |= Status::SAT_G_UP_TO_DATE;
      }
      if (bits & 128u) {
        mask |= Status::CS_PENDING;
      }
      if (bits & 256u) {
        mask |= Status::GS_PENDING;
      }
      return mask;
    }

    /*!
      \brief Translate independent claim bits without relying on native flag
        positions.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param bits Independent named-claim bitset to encode or install.
      @verifies PPL-SPEC-001602
      @verifies PPL-SPEC-001603
      @verifies PPL-SPEC-001604
      @verifies PPL-SPEC-001605
      @verifies PPL-SPEC-001606
    */
    static void
    seed(Status& value, unsigned int bits) {
      value.flags = native(bits);
    }

    /*!
      \brief Translate independent claim bits without relying on native flag
        positions.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \return Claim bits in the independent reference encoding.
      @verifies PPL-SPEC-001602
      @verifies PPL-SPEC-001603
      @verifies PPL-SPEC-001604
      @verifies PPL-SPEC-001605
      @verifies PPL-SPEC-001606
    */
    static unsigned int
    bits(const Status& value) {
      unsigned int result = 0;
      if (value.flags & Status::EMPTY) {
        result |= 1u;
      }
      if (value.flags & Status::C_UP_TO_DATE) {
        result |= 2u;
      }
      if (value.flags & Status::G_UP_TO_DATE) {
        result |= 4u;
      }
      if (value.flags & Status::C_MINIMIZED) {
        result |= 8u;
      }
      if (value.flags & Status::G_MINIMIZED) {
        result |= 16u;
      }
      if (value.flags & Status::SAT_C_UP_TO_DATE) {
        result |= 32u;
      }
      if (value.flags & Status::SAT_G_UP_TO_DATE) {
        result |= 64u;
      }
      if (value.flags & Status::CS_PENDING) {
        result |= 128u;
      }
      if (value.flags & Status::GS_PENDING) {
        result |= 256u;
      }
      return result;
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      \return Whether every selected native flag is present.
      @verifies PPL-SPEC-001603
    */
    static bool
    all(const Status& value, unsigned int mask) {
      return value.test_all(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      \return Whether any selected native flag is present.
      @verifies PPL-SPEC-001603
    */
    static bool
    any(const Status& value, unsigned int mask) {
      return value.test_any(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      @verifies PPL-SPEC-001603
    */
    static void
    set(Status& value, unsigned int mask) {
      value.set(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      @verifies PPL-SPEC-001603
    */
    static void
    reset(Status& value, unsigned int mask) {
      value.reset(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \return Independent keyword and query/set/reset descriptors.
      @verifies PPL-SPEC-001603
    */
    static std::array<Status_Claim<Status>, 9>
    claims() {
      return {
        {{1u, "EM", &Status::test_empty, &Status::set_empty,
          &Status::reset_empty},
         {2u, "CS", &Status::test_c_up_to_date, &Status::set_c_up_to_date,
          &Status::reset_c_up_to_date},
         {4u, "GS", &Status::test_g_up_to_date, &Status::set_g_up_to_date,
          &Status::reset_g_up_to_date},
         {8u, "CM", &Status::test_c_minimized, &Status::set_c_minimized,
          &Status::reset_c_minimized},
         {16u, "GM", &Status::test_g_minimized, &Status::set_g_minimized,
          &Status::reset_g_minimized},
         {32u, "SC", &Status::test_sat_c_up_to_date,
          &Status::set_sat_c_up_to_date, &Status::reset_sat_c_up_to_date},
         {64u, "SG", &Status::test_sat_g_up_to_date,
          &Status::set_sat_g_up_to_date, &Status::reset_sat_g_up_to_date},
         {128u, "CP", &Status::test_c_pending, &Status::set_c_pending,
          &Status::reset_c_pending},
         {256u, "GP", &Status::test_g_pending, &Status::set_g_pending,
          &Status::reset_g_pending}}};
    }
  };
};

struct Grid_Status_Test_Access {
  /*!
    \brief Independent status profile for the exhaustive named-claim checks.
    @verifies PPL-SPEC-001607
    @verifies PPL-SPEC-001608
    @verifies PPL-SPEC-001609
    @verifies PPL-SPEC-001610
    @verifies PPL-SPEC-001611
  */
  struct Profile {
    using Status = Grid::Status;
    static constexpr unsigned int limit = 512;
    static constexpr bool large = true;
    static constexpr bool bd = false;
    static constexpr bool octagonal = false;

    /*!
      \brief Translate independent claim bits without relying on native flag
        positions.
      \param bits Independent named-claim bitset to encode or install.
      \return Corresponding native status flag word.
      @verifies PPL-SPEC-001607
      @verifies PPL-SPEC-001608
      @verifies PPL-SPEC-001609
      @verifies PPL-SPEC-001610
      @verifies PPL-SPEC-001611
    */
    static typename Status::flags_t
    native(unsigned int bits) {
      typename Status::flags_t mask = 0;
      if (bits & 1u) {
        mask |= Status::EMPTY;
      }
      if (bits & 2u) {
        mask |= Status::C_UP_TO_DATE;
      }
      if (bits & 4u) {
        mask |= Status::G_UP_TO_DATE;
      }
      if (bits & 8u) {
        mask |= Status::C_MINIMIZED;
      }
      if (bits & 16u) {
        mask |= Status::G_MINIMIZED;
      }
      if (bits & 32u) {
        mask |= Status::SAT_C_UP_TO_DATE;
      }
      if (bits & 64u) {
        mask |= Status::SAT_G_UP_TO_DATE;
      }
      if (bits & 128u) {
        mask |= Status::CS_PENDING;
      }
      if (bits & 256u) {
        mask |= Status::GS_PENDING;
      }
      return mask;
    }

    /*!
      \brief Translate independent claim bits without relying on native flag
        positions.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param bits Independent named-claim bitset to encode or install.
      @verifies PPL-SPEC-001607
      @verifies PPL-SPEC-001608
      @verifies PPL-SPEC-001609
      @verifies PPL-SPEC-001610
      @verifies PPL-SPEC-001611
    */
    static void
    seed(Status& value, unsigned int bits) {
      value.flags = native(bits);
    }

    /*!
      \brief Translate independent claim bits without relying on native flag
        positions.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \return Claim bits in the independent reference encoding.
      @verifies PPL-SPEC-001607
      @verifies PPL-SPEC-001608
      @verifies PPL-SPEC-001609
      @verifies PPL-SPEC-001610
      @verifies PPL-SPEC-001611
    */
    static unsigned int
    bits(const Status& value) {
      unsigned int result = 0;
      if (value.flags & Status::EMPTY) {
        result |= 1u;
      }
      if (value.flags & Status::C_UP_TO_DATE) {
        result |= 2u;
      }
      if (value.flags & Status::G_UP_TO_DATE) {
        result |= 4u;
      }
      if (value.flags & Status::C_MINIMIZED) {
        result |= 8u;
      }
      if (value.flags & Status::G_MINIMIZED) {
        result |= 16u;
      }
      if (value.flags & Status::SAT_C_UP_TO_DATE) {
        result |= 32u;
      }
      if (value.flags & Status::SAT_G_UP_TO_DATE) {
        result |= 64u;
      }
      if (value.flags & Status::CS_PENDING) {
        result |= 128u;
      }
      if (value.flags & Status::GS_PENDING) {
        result |= 256u;
      }
      return result;
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      \return Whether every selected native flag is present.
      @verifies PPL-SPEC-001608
    */
    static bool
    all(const Status& value, unsigned int mask) {
      return value.test_all(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      \return Whether any selected native flag is present.
      @verifies PPL-SPEC-001608
    */
    static bool
    any(const Status& value, unsigned int mask) {
      return value.test_any(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      @verifies PPL-SPEC-001608
    */
    static void
    set(Status& value, unsigned int mask) {
      value.set(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      @verifies PPL-SPEC-001608
    */
    static void
    reset(Status& value, unsigned int mask) {
      value.reset(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \return Independent keyword and query/set/reset descriptors.
      @verifies PPL-SPEC-001608
    */
    static std::array<Status_Claim<Status>, 9>
    claims() {
      return {
        {{1u, "EM", &Status::test_empty, &Status::set_empty,
          &Status::reset_empty},
         {2u, "CS", &Status::test_c_up_to_date, &Status::set_c_up_to_date,
          &Status::reset_c_up_to_date},
         {4u, "GS", &Status::test_g_up_to_date, &Status::set_g_up_to_date,
          &Status::reset_g_up_to_date},
         {8u, "CM", &Status::test_c_minimized, &Status::set_c_minimized,
          &Status::reset_c_minimized},
         {16u, "GM", &Status::test_g_minimized, &Status::set_g_minimized,
          &Status::reset_g_minimized},
         {32u, "SC", &Status::test_sat_c_up_to_date,
          &Status::set_sat_c_up_to_date, &Status::reset_sat_c_up_to_date},
         {64u, "SG", &Status::test_sat_g_up_to_date,
          &Status::set_sat_g_up_to_date, &Status::reset_sat_g_up_to_date},
         {128u, "CP", &Status::test_c_pending, &Status::set_c_pending,
          &Status::reset_c_pending},
         {256u, "GP", &Status::test_g_pending, &Status::set_g_pending,
          &Status::reset_g_pending}}};
    }
  };
};

struct BD_Shape_Status_Test_Access {
  /*!
    \brief Independent status profile for the exhaustive named-claim checks.
    \tparam T Scalar or element type selected for this control.
    @verifies PPL-SPEC-001612
    @verifies PPL-SPEC-001613
    @verifies PPL-SPEC-001614
    @verifies PPL-SPEC-001615
    @verifies PPL-SPEC-001616
  */
  template <typename T>
  struct Profile {
    using Status = typename BD_Shape<T>::Status;
    static constexpr unsigned int limit = 8;
    static constexpr bool large = false;
    static constexpr bool bd = true;
    static constexpr bool octagonal = false;

    /*!
      \brief Translate independent claim bits without relying on native flag
        positions.
      \param bits Independent named-claim bitset to encode or install.
      \return Corresponding native status flag word.
      @verifies PPL-SPEC-001612
      @verifies PPL-SPEC-001613
      @verifies PPL-SPEC-001614
      @verifies PPL-SPEC-001615
      @verifies PPL-SPEC-001616
    */
    static typename Status::flags_t
    native(unsigned int bits) {
      typename Status::flags_t mask = 0;
      if (bits & 1u) {
        mask |= Status::EMPTY;
      }
      if (bits & 2u) {
        mask |= Status::SHORTEST_PATH_CLOSED;
      }
      if (bits & 4u) {
        mask |= Status::SHORTEST_PATH_REDUCED;
      }
      return mask;
    }

    /*!
      \brief Translate independent claim bits without relying on native flag
        positions.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param bits Independent named-claim bitset to encode or install.
      @verifies PPL-SPEC-001612
      @verifies PPL-SPEC-001613
      @verifies PPL-SPEC-001614
      @verifies PPL-SPEC-001615
      @verifies PPL-SPEC-001616
    */
    static void
    seed(Status& value, unsigned int bits) {
      value.flags = native(bits);
    }

    /*!
      \brief Translate independent claim bits without relying on native flag
        positions.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \return Claim bits in the independent reference encoding.
      @verifies PPL-SPEC-001612
      @verifies PPL-SPEC-001613
      @verifies PPL-SPEC-001614
      @verifies PPL-SPEC-001615
      @verifies PPL-SPEC-001616
    */
    static unsigned int
    bits(const Status& value) {
      unsigned int result = 0;
      if (value.flags & Status::EMPTY) {
        result |= 1u;
      }
      if (value.flags & Status::SHORTEST_PATH_CLOSED) {
        result |= 2u;
      }
      if (value.flags & Status::SHORTEST_PATH_REDUCED) {
        result |= 4u;
      }
      return result;
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      \return Whether every selected native flag is present.
      @verifies PPL-SPEC-001613
    */
    static bool
    all(const Status& value, unsigned int mask) {
      return value.test_all(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      \return Whether any selected native flag is present.
      @verifies PPL-SPEC-001613
    */
    static bool
    any(const Status& value, unsigned int mask) {
      return value.test_any(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      @verifies PPL-SPEC-001613
    */
    static void
    set(Status& value, unsigned int mask) {
      value.set(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      @verifies PPL-SPEC-001613
    */
    static void
    reset(Status& value, unsigned int mask) {
      value.reset(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \return Independent keyword and query/set/reset descriptors.
      @verifies PPL-SPEC-001613
    */
    static std::array<Status_Claim<Status>, 3>
    claims() {
      return {{{1u, "EM", &Status::test_empty, &Status::set_empty,
                &Status::reset_empty},
               {2u, "SPC", &Status::test_shortest_path_closed,
                &Status::set_shortest_path_closed,
                &Status::reset_shortest_path_closed},
               {4u, "SPR", &Status::test_shortest_path_reduced,
                &Status::set_shortest_path_reduced,
                &Status::reset_shortest_path_reduced}}};
    }
  };
};

struct Octagonal_Shape_Status_Test_Access {
  /*!
    \brief Independent status profile for the exhaustive named-claim checks.
    \tparam T Scalar or element type selected for this control.
    @verifies PPL-SPEC-001617
    @verifies PPL-SPEC-001618
    @verifies PPL-SPEC-001619
    @verifies PPL-SPEC-001620
    @verifies PPL-SPEC-001621
  */
  template <typename T>
  struct Profile {
    using Status = typename Octagonal_Shape<T>::Status;
    static constexpr unsigned int limit = 4;
    static constexpr bool large = false;
    static constexpr bool bd = false;
    static constexpr bool octagonal = true;

    /*!
      \brief Translate independent claim bits without relying on native flag
        positions.
      \param bits Independent named-claim bitset to encode or install.
      \return Corresponding native status flag word.
      @verifies PPL-SPEC-001617
      @verifies PPL-SPEC-001618
      @verifies PPL-SPEC-001619
      @verifies PPL-SPEC-001620
      @verifies PPL-SPEC-001621
    */
    static typename Status::flags_t
    native(unsigned int bits) {
      typename Status::flags_t mask = 0;
      if (bits & 1u) {
        mask |= Status::EMPTY;
      }
      if (bits & 2u) {
        mask |= Status::STRONGLY_CLOSED;
      }
      return mask;
    }

    /*!
      \brief Translate independent claim bits without relying on native flag
        positions.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param bits Independent named-claim bitset to encode or install.
      @verifies PPL-SPEC-001617
      @verifies PPL-SPEC-001618
      @verifies PPL-SPEC-001619
      @verifies PPL-SPEC-001620
      @verifies PPL-SPEC-001621
    */
    static void
    seed(Status& value, unsigned int bits) {
      value.flags = native(bits);
    }

    /*!
      \brief Translate independent claim bits without relying on native flag
        positions.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \return Claim bits in the independent reference encoding.
      @verifies PPL-SPEC-001617
      @verifies PPL-SPEC-001618
      @verifies PPL-SPEC-001619
      @verifies PPL-SPEC-001620
      @verifies PPL-SPEC-001621
    */
    static unsigned int
    bits(const Status& value) {
      unsigned int result = 0;
      if (value.flags & Status::EMPTY) {
        result |= 1u;
      }
      if (value.flags & Status::STRONGLY_CLOSED) {
        result |= 2u;
      }
      return result;
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      \return Whether every selected native flag is present.
      @verifies PPL-SPEC-001618
    */
    static bool
    all(const Status& value, unsigned int mask) {
      return value.test_all(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      \return Whether any selected native flag is present.
      @verifies PPL-SPEC-001618
    */
    static bool
    any(const Status& value, unsigned int mask) {
      return value.test_any(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      @verifies PPL-SPEC-001618
    */
    static void
    set(Status& value, unsigned int mask) {
      value.set(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \param value Native status value inspected or modified by the
        independent claim oracle.
      \param mask Independent reference mask of the named status claims.
      @verifies PPL-SPEC-001618
    */
    static void
    reset(Status& value, unsigned int mask) {
      value.reset(native(mask));
    }

    /*!
      \brief Adapt independent claim masks to the status transition checks.
      \return Independent keyword and query/set/reset descriptors.
      @verifies PPL-SPEC-001618
    */
    static std::array<Status_Claim<Status>, 2>
    claims() {
      return {
        {{1u, "EM", &Status::test_empty, &Status::set_empty,
          &Status::reset_empty},
         {2u, "SC", &Status::test_strongly_closed,
          &Status::set_strongly_closed, &Status::reset_strongly_closed}}};
    }
  };
};

} // namespace Parma_Polyhedra_Library

namespace {

using namespace Parma_Polyhedra_Library;
/*!
  \brief Polyhedron profile for exhaustive status checks.
  @verifies PPL-SPEC-001602
  @verifies PPL-SPEC-001603
  @verifies PPL-SPEC-001604
  @verifies PPL-SPEC-001605
  @verifies PPL-SPEC-001606
*/
using Poly_Status = Polyhedron_Status_Test_Access::Profile;
/*!
  \brief Grid profile for exhaustive status ownership, transition and
  text checks.
  @verifies PPL-SPEC-001607
  @verifies PPL-SPEC-001608
  @verifies PPL-SPEC-001609
  @verifies PPL-SPEC-001610
  @verifies PPL-SPEC-001611
*/
using Grid_Status = Grid_Status_Test_Access::Profile;
/*!
  \brief Bounded-difference profile for exhaustive status checks.
  @verifies PPL-SPEC-001612
  @verifies PPL-SPEC-001613
  @verifies PPL-SPEC-001614
  @verifies PPL-SPEC-001615
  @verifies PPL-SPEC-001616
*/
using BD_Status = BD_Shape_Status_Test_Access::Profile<mpq_class>;
/*!
  \brief Octagonal profile for exhaustive status checks.
  @verifies PPL-SPEC-001617
  @verifies PPL-SPEC-001618
  @verifies PPL-SPEC-001619
  @verifies PPL-SPEC-001620
  @verifies PPL-SPEC-001621
*/
using Oct_Status = Octagonal_Shape_Status_Test_Access::Profile<mpq_class>;
/*!
  \brief Bounded-difference profile for exhaustive status checks.
  @verifies PPL-SPEC-001612
  @verifies PPL-SPEC-001613
  @verifies PPL-SPEC-001614
  @verifies PPL-SPEC-001615
  @verifies PPL-SPEC-001616
*/
using Floating_BD_Status = BD_Shape_Status_Test_Access::Profile<double>;
/*!
  \brief Octagonal profile for exhaustive status checks.
  @verifies PPL-SPEC-001617
  @verifies PPL-SPEC-001618
  @verifies PPL-SPEC-001619
  @verifies PPL-SPEC-001620
  @verifies PPL-SPEC-001621
*/
using Floating_Oct_Status =
  Octagonal_Shape_Status_Test_Access::Profile<double>;

/*!
  \brief Restore the captured stream after status diagnostics or output
    checks.
  @verifies PPL-SPEC-001604
  @verifies PPL-SPEC-001605
  @verifies PPL-SPEC-001609
  @verifies PPL-SPEC-001610
  @verifies PPL-SPEC-001614
  @verifies PPL-SPEC-001615
  @verifies PPL-SPEC-001619
  @verifies PPL-SPEC-001620
*/
struct Redirect {
  std::ostream& stream;
  std::streambuf* old;

  /*!
    \brief Install the temporary status-output stream buffer and retain its
      predecessor.
    \param stream Stream receiving the controlled output.
    \param replacement Stream buffer installed during the scoped output
      check.
    @verifies PPL-SPEC-001604
    @verifies PPL-SPEC-001605
    @verifies PPL-SPEC-001609
    @verifies PPL-SPEC-001610
    @verifies PPL-SPEC-001614
    @verifies PPL-SPEC-001615
    @verifies PPL-SPEC-001619
    @verifies PPL-SPEC-001620
  */
  Redirect(std::ostream& stream, std::streambuf* replacement)
    : stream(stream), old(stream.rdbuf(replacement)) {
  }

  /*!
    \brief Restore the output stream buffer after the status check.
    @verifies PPL-SPEC-001604
    @verifies PPL-SPEC-001605
    @verifies PPL-SPEC-001609
    @verifies PPL-SPEC-001610
    @verifies PPL-SPEC-001614
    @verifies PPL-SPEC-001615
    @verifies PPL-SPEC-001619
    @verifies PPL-SPEC-001620
  */
  ~Redirect() {
    stream.rdbuf(old);
  }
};

/*!
  \brief Exception used to distinguish injected status stream failures.
  @verifies PPL-SPEC-001605
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001610
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001615
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001620
  @verifies PPL-SPEC-001621
*/
struct Buffer_Error : std::runtime_error {
  /*!
    \brief Exception used to distinguish injected status stream failures.
    @verifies PPL-SPEC-001605
    @verifies PPL-SPEC-001606
    @verifies PPL-SPEC-001610
    @verifies PPL-SPEC-001611
    @verifies PPL-SPEC-001615
    @verifies PPL-SPEC-001616
    @verifies PPL-SPEC-001620
    @verifies PPL-SPEC-001621
  */
  Buffer_Error() : std::runtime_error("selected stream failure") {
  }
};

/*!
  \brief Output fault/flush control for status export checks.
  @verifies PPL-SPEC-001605
  @verifies PPL-SPEC-001610
  @verifies PPL-SPEC-001615
  @verifies PPL-SPEC-001620
*/
struct Failing_Output : std::streambuf {
  /*!
    \brief Output fault/flush control for status export checks.
    \return Result of the independent status control.
    @verifies PPL-SPEC-001605
    @verifies PPL-SPEC-001610
    @verifies PPL-SPEC-001615
    @verifies PPL-SPEC-001620
  */
  std::streamsize
  xsputn(const char*, std::streamsize) override {
    return 0;
  }

  /*!
    \brief Output fault/flush control for status export checks.
    \return Result of the independent status control.
    @verifies PPL-SPEC-001605
    @verifies PPL-SPEC-001610
    @verifies PPL-SPEC-001615
    @verifies PPL-SPEC-001620
  */
  int_type
  overflow(int_type) override {
    return traits_type::eof();
  }
};

/*!
  \brief Output fault/flush control for status export checks.
  @verifies PPL-SPEC-001605
  @verifies PPL-SPEC-001610
  @verifies PPL-SPEC-001615
  @verifies PPL-SPEC-001620
*/
struct Throwing_Output : std::streambuf {
  /*!
    \brief Output fault/flush control for status export checks.
    \return Result of the independent status control.
    @verifies PPL-SPEC-001605
    @verifies PPL-SPEC-001610
    @verifies PPL-SPEC-001615
    @verifies PPL-SPEC-001620
  */
  std::streamsize
  xsputn(const char*, std::streamsize) override {
    throw Buffer_Error();
  }

  /*!
    \brief Output fault/flush control for status export checks.
    \return Result of the independent status control.
    @verifies PPL-SPEC-001605
    @verifies PPL-SPEC-001610
    @verifies PPL-SPEC-001615
    @verifies PPL-SPEC-001620
  */
  int_type
  overflow(int_type) override {
    throw Buffer_Error();
  }
};

/*!
  \brief Input fault control for status import checks.
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001621
*/
struct Throwing_Input : std::streambuf {
  /*!
    \brief Input fault control for status import checks.
    \return Result of the independent status control.
    @verifies PPL-SPEC-001606
    @verifies PPL-SPEC-001611
    @verifies PPL-SPEC-001616
    @verifies PPL-SPEC-001621
  */
  int_type
  underflow() override {
    throw Buffer_Error();
  }
};

/*!
  \brief Output fault/flush control for status export checks.
  @verifies PPL-SPEC-001605
  @verifies PPL-SPEC-001610
  @verifies PPL-SPEC-001615
  @verifies PPL-SPEC-001620
*/
struct Flush_Buffer : std::stringbuf {
  unsigned int flushes = 0;

  /*!
    \brief Output fault/flush control for status export checks.
    \return Result of the independent status control.
    @verifies PPL-SPEC-001605
    @verifies PPL-SPEC-001610
    @verifies PPL-SPEC-001615
    @verifies PPL-SPEC-001620
  */
  int
  sync() override {
    ++flushes;
    return 0;
  }
};

/*!
  @verifies PPL-SPEC-001604
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001609
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001614
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001619
  @verifies PPL-SPEC-001621
*/
template <typename Access>
bool
consistent(unsigned int flags) {
  if constexpr (Access::large) {
    const bool empty = flags & 1, current_c = flags & 2,
               current_g = flags & 4;
    const bool minimum_c = flags & 8, minimum_g = flags & 16;
    const bool saturation_c = flags & 32, saturation_g = flags & 64;
    const bool pending_c = flags & 128, pending_g = flags & 256;
    return empty
             ? flags == 1
             : (!minimum_c || current_c) && (!minimum_g || current_g) &&
                 (!(saturation_c || saturation_g) ||
                  (current_c && current_g)) &&
                 !(pending_c && pending_g) &&
                 (!(pending_c || pending_g) ||
                  (minimum_c && minimum_g && (saturation_c || saturation_g)));
  } else if constexpr (Access::bd) {
    return flags == 0 || flags == 1 || flags == 2 || flags == 6;
  } else {
    return flags == 0 || flags == 1 || flags == 2;
  }
}

/*!
  @verifies PPL-SPEC-001605
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001610
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001615
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001620
  @verifies PPL-SPEC-001621
*/
template <typename Access>
std::vector<unsigned int>
order() {
  if constexpr (Access::large) {
    return {0, 3, 4, 1, 2, 7, 8, 5, 6};
  } else if constexpr (Access::bd) {
    return {0, 1, 2};
  } else {
    return {0, 1};
  }
}

/*!
  @verifies PPL-SPEC-001605
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001610
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001615
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001620
  @verifies PPL-SPEC-001621
*/
template <typename Access>
std::vector<std::string>
tokens(unsigned int flags, bool zero) {
  std::vector<std::string> result{zero ? "+ZE" : "-ZE"};
  const auto claims = Access::claims();
  for (auto index : order<Access>()) {
    result.push_back(std::string(flags & claims[index].bit ? "+" : "-") +
                     claims[index].keyword);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001621
*/
std::string
join(const std::vector<std::string>& words) {
  std::string text;
  for (const auto& word : words) {
    text += word + " ";
  }
  return text;
}

/*!
  @verifies PPL-SPEC-001605
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001610
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001615
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001620
  @verifies PPL-SPEC-001621
*/
template <typename Access>
std::string
exported(unsigned int flags) {
  const auto words = tokens<Access>(flags, flags == 0);
  std::string text;
  for (unsigned int i = 0; i < words.size(); ++i) {
    text += words[i];
    if constexpr (Access::large) {
      if (i + 1 == words.size()) {
        text += " ";
      } else {
        text += i % 2 ? "  " : " ";
      }
    } else {
      text += i == 1 ? "  " : " ";
    }
  }
  // Grid exports endl; the other helpers leave a trailing space.
  if constexpr (std::is_same_v<Access, Grid_Status>) {
    text.back() = '\n';
  }
  return text;
}

/*!
  @verifies PPL-SPEC-001602
  @verifies PPL-SPEC-001607
  @verifies PPL-SPEC-001612
  @verifies PPL-SPEC-001617
*/
template <typename Access>
bool
value_operations() {
  using Status = typename Access::Status;
  if (!Status().test_zero_dim_univ()) {
    return false;
  }
  for (unsigned int bits = 0; bits < Access::limit; ++bits) {
    Status value;
    Access::seed(value, bits);
    Status copied(value), assigned;
    if (&(assigned = value) != &assigned ||
        &(assigned = assigned) != &assigned || Access::bits(copied) != bits ||
        Access::bits(assigned) != bits) {
      return false;
    }
    copied.set_empty();
    assigned.reset_empty();
    if (Access::bits(value) != bits || Access::bits(copied) != 1 ||
        Access::bits(assigned) != (bits & ~1u)) {
      return false;
    }
    Status survivor;
    {
      Status source(value);
      survivor = source;
    }
    if (Access::bits(survivor) != bits) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001603
  @verifies PPL-SPEC-001608
  @verifies PPL-SPEC-001613
  @verifies PPL-SPEC-001618
*/
template <typename Access>
bool
queries_and_transitions() {
  using Status = typename Access::Status;
  const auto claims = Access::claims();
  for (unsigned int bits = 0; bits < Access::limit; ++bits) {
    Status value;
    Access::seed(value, bits);
    if (value.test_zero_dim_univ() != (bits == 0)) {
      return false;
    }
    for (const auto& claim : claims) {
      if ((value.*claim.test)() != bool(bits & claim.bit)) {
        return false;
      }
      Status set(value), reset(value);
      if (!(Access::bd && claim.bit == 4 && !(bits & 2))) {
        (set.*claim.set)();
        const auto expected = claim.bit == 1 ? 1 : bits | claim.bit;
        if (Access::bits(set) != expected) {
          return false;
        }
      }
      (reset.*claim.reset)();
      const auto cleared = Access::bd && claim.bit == 2 ? 6u : claim.bit;
      if (Access::bits(reset) != (bits & ~cleared)) {
        return false;
      }
    }
    for (unsigned int mask = 0; mask < Access::limit; ++mask) {
      if (Access::all(value, mask) != ((bits & mask) == mask) ||
          Access::any(value, mask) != bool(bits & mask) ||
          Access::bits(value) != bits) {
        return false;
      }
      Status set(value), reset(value);
      Access::set(set, mask);
      Access::reset(reset, mask);
      if (Access::bits(set) != (bits | mask) ||
          Access::bits(reset) != (bits & ~mask)) {
        return false;
      }
    }
    Status zero(value), nonzero(value);
    zero.set_zero_dim_univ();
    nonzero.reset_zero_dim_univ();
    if (Access::bits(zero) != 0 ||
        Access::bits(nonzero) != (bits == 0 ? 1 : bits)) {
      return false;
    }
  }
#ifdef PPL_TEST_STATUS_ASSERTION_GUARD
  if constexpr (Access::bd) {
    Status unclosed;
    bool caught = false;
    try {
      unclosed.set_shortest_path_reduced();
    } catch (const Status_Assertion_Failure&) {
      caught = true;
    }
    if (!caught || Access::bits(unclosed) != 0) {
      return false;
    }
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-001604
  @verifies PPL-SPEC-001609
  @verifies PPL-SPEC-001614
  @verifies PPL-SPEC-001619
*/
template <typename Access>
bool
consistency_and_diagnostics() {
  using Status = typename Access::Status;
  unsigned int accepted = 0;
  for (unsigned int bits = 0; bits < Access::limit; ++bits) {
    Status value;
    Access::seed(value, bits);
    std::ostringstream diagnostic;
    bool actual;
    {
      Redirect redirect(std::cerr, diagnostic.rdbuf());
      actual = value.OK();
    }
    const bool expected = consistent<Access>(bits);
    if (actual != expected || Access::bits(value) != bits) {
      return false;
    }
#ifndef NDEBUG
    if (diagnostic.str().empty() != expected) {
      return false;
    }
#else
    if (!diagnostic.str().empty()) {
      return false;
    }
#endif
    accepted += actual;
  }
  return accepted == (Access::large ? 28 : Access::bd ? 4 : 3);
}

/*!
  @verifies PPL-SPEC-001605
  @verifies PPL-SPEC-001610
  @verifies PPL-SPEC-001615
  @verifies PPL-SPEC-001620
*/
template <typename Access>
bool
export_and_output_failures() {
  using Status = typename Access::Status;
  for (unsigned int bits = 0; bits < Access::limit; ++bits) {
    Status value;
    Access::seed(value, bits);
    Flush_Buffer buffer;
    std::ostream output(&buffer);
    value.ascii_dump(output);
    if (buffer.str() != exported<Access>(bits) ||
        Access::bits(value) != bits ||
        buffer.flushes != (std::is_same_v<Access, Grid_Status> ? 1u : 0u)) {
      return false;
    }
  }
  Status value;
  Access::seed(value, 1);
  const auto expected = exported<Access>(1);
  std::ostringstream formatted;
  formatted << std::setfill('.') << std::setw(4);
  value.ascii_dump(formatted);
  if (formatted.str() != "..." + expected) {
    return false;
  }
  Failing_Output failed;
  std::ostream returning(&failed);
  value.ascii_dump(returning);
  if (!returning.fail() || Access::bits(value) != 1) {
    return false;
  }
  std::ostream masked(&failed);
  masked.exceptions(std::ios::badbit | std::ios::failbit);
  bool caught = false;
  try {
    value.ascii_dump(masked);
  } catch (const std::ios_base::failure&) {
    caught = true;
  }
  if (!caught || Access::bits(value) != 1) {
    return false;
  }
  Throwing_Output broken;
  std::ostream throwing(&broken);
  throwing.exceptions(std::ios::badbit);
  caught = false;
  try {
    value.ascii_dump(throwing);
  } catch (const Buffer_Error&) {
    caught = true;
  }
  if (!caught || Access::bits(value) != 1) {
    return false;
  }
  if constexpr (!Access::octagonal) {
    std::ostringstream captured;
    {
      Redirect redirect(std::cerr, captured.rdbuf());
      value.ascii_dump();
      value.print();
    }
    const std::string label = Access::bd ? "for BD_Shape<T>::Status."
                              : std::is_same_v<Access, Grid_Status>
                                ? "for class Grid::Status."
                                : "for class Polyhedron::Status.";
    if (captured.str() !=
        expected + "No user level output operator defined " + label + "\n") {
      return false;
    }
  }
  return Access::bits(value) == 1;
}

/*!
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001621
*/
template <typename Access>
unsigned int
prefix_state(unsigned int initial, const std::vector<std::string>& words,
             unsigned int count) {
  if constexpr (Access::bd) {
    return initial;
  }
  unsigned int state = Access::large ? 0u : initial;
  const auto claims = Access::claims();
  const auto indices = order<Access>();
  for (unsigned int i = 0; i < count; ++i) {
    const bool positive = words[i][0] == '+';
    if (i == 0) {
      if (positive) {
        state = 0;
      }
    } else {
      const auto bit = claims[indices[i - 1]].bit;
      if (positive) {
        state = bit == 1 ? 1 : state | bit;
      } else {
        state &= ~bit;
      }
    }
  }
  return state;
}

/*!
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001621
*/
template <typename Access>
bool
loading_all_flags_and_previous_states() {
  using Status = typename Access::Status;
  unsigned int accepted = 0;
  std::ostringstream diagnostics;
  Redirect redirect(std::cerr, diagnostics.rdbuf());
  for (unsigned int bits = 0; bits < Access::limit; ++bits) {
    for (bool zero : {false, true}) {
      Status value;
      Access::seed(value, 1);
      std::istringstream input(join(tokens<Access>(bits, zero)) + "TAIL");
      const bool actual = value.ascii_load(input);
      const bool expected = zero == (bits == 0) && consistent<Access>(bits);
      if (actual != expected) {
        return false;
      }
      accepted += actual;
      if (actual) {
        std::string suffix;
        if (Access::bits(value) != bits || !(input >> suffix) ||
            suffix != "TAIL") {
          return false;
        }
      } else if constexpr (Access::bd) {
        // BD retains its receiver until lexical and marker validation
        // succeed.
        const auto surviving = zero != (bits == 0) ? 1u : bits;
        if (Access::bits(value) != surviving) {
          return false;
        }
      }
    }
  }
  if (accepted != (Access::large ? 28 : Access::bd ? 4 : 3)) {
    return false;
  }
  for (unsigned int from = 0; from < Access::limit; ++from) {
    if (consistent<Access>(from)) {
      for (unsigned int into = 0; into < Access::limit; ++into) {
        if (consistent<Access>(into)) {
          Status value;
          Access::seed(value, into);
          std::istringstream input(exported<Access>(from));
          if (!value.ascii_load(input) || Access::bits(value) != from) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001621
*/
template <typename Access>
bool
malformed_fields_partial_state_and_input_exceptions() {
  using Status = typename Access::Status;
  const unsigned int bits = Access::large ? 254u : Access::bd ? 6u : 2u;
  const auto good = tokens<Access>(bits, false);
  for (unsigned int field = 0; field < good.size(); ++field) {
    std::vector<std::string> prefix(good.begin(), good.begin() + field);
    const std::string keyword = good[field].substr(1);
    const auto expected = prefix_state<Access>(1, good, field);
    for (const auto& malformed : std::vector<std::string>{
           "", "?" + keyword, "+" + keyword + "X", "-" + keyword + "X",
           keyword, "+", "-", "+WRONG"}) {
      Status value;
      Access::seed(value, 1);
      std::string text = join(prefix) + malformed;
      if (!malformed.empty()) {
        for (unsigned int next = field + 1; next < good.size(); ++next) {
          text += " " + good[next];
        }
      }
      std::istringstream input(text);
      if (value.ascii_load(input) || Access::bits(value) != expected) {
        return false;
      }
    }
    Status value;
    Access::seed(value, 1);
    std::istringstream throwing(join(prefix));
    throwing.exceptions(std::ios::failbit | std::ios::badbit);
    bool caught = false;
    try {
      value.ascii_load(throwing);
    } catch (const std::ios_base::failure&) {
      caught = true;
    }
    if (!caught || Access::bits(value) != expected) {
      return false;
    }
  }
  for (int kind = 0; kind < 2; ++kind) {
    Status value;
    Access::seed(value, 1);
    std::istringstream input(kind == 0 ? join(good) : " " + join(good));
    if (kind == 0) {
      input.width(1);
    } else {
      input >> std::noskipws;
    }
    if (value.ascii_load(input) ||
        Access::bits(value) != prefix_state<Access>(1, good, 0)) {
      return false;
    }
  }
  Throwing_Input buffer;
  Status value;
  Access::seed(value, 1);
  std::istream returning(&buffer);
  returning >> std::noskipws;
  if (value.ascii_load(returning) || !returning.bad() ||
      Access::bits(value) != prefix_state<Access>(1, good, 0)) {
    return false;
  }
  Access::seed(value, 1);
  std::istream throwing(&buffer);
  throwing >> std::noskipws;
  throwing.exceptions(std::ios::badbit);
  bool caught = false;
  try {
    value.ascii_load(throwing);
  } catch (const Buffer_Error&) {
    caught = true;
  }
  if (!caught || Access::bits(value) != prefix_state<Access>(1, good, 0)) {
    return false;
  }
  // A sentry's whitespace read precedes the string extraction body. Match
  // the selected standard library's own state/exception behavior there.
  for (bool masked : {false, true}) {
    Throwing_Input reference_buffer, actual_buffer;
    std::istream reference(&reference_buffer), actual(&actual_buffer);
    if (masked) {
      reference.exceptions(std::ios::badbit);
      actual.exceptions(std::ios::badbit);
    }
    bool reference_threw = false, actual_threw = false, loaded = false;
    try {
      std::string word;
      reference >> word;
    } catch (const Buffer_Error&) {
      reference_threw = true;
    }
    Access::seed(value, 1);
    try {
      loaded = value.ascii_load(actual);
    } catch (const Buffer_Error&) {
      actual_threw = true;
    }
    if (loaded || reference_threw != actual_threw ||
        reference.rdstate() != actual.rdstate() ||
        Access::bits(value) != prefix_state<Access>(1, good, 0)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001602
    @verifies PPL-SPEC-001607
    @verifies PPL-SPEC-001612
    @verifies PPL-SPEC-001617 */
bool
status_value_ownership() {
  return value_operations<Poly_Status>() && value_operations<Grid_Status>() &&
         value_operations<BD_Status>() && value_operations<Oct_Status>() &&
         value_operations<Floating_BD_Status>() &&
         value_operations<Floating_Oct_Status>();
}

/*! @verifies PPL-SPEC-001603
    @verifies PPL-SPEC-001608
    @verifies PPL-SPEC-001613
    @verifies PPL-SPEC-001618 */
bool
status_bit_operations() {
  return queries_and_transitions<Poly_Status>() &&
         queries_and_transitions<Grid_Status>() &&
         queries_and_transitions<BD_Status>() &&
         queries_and_transitions<Oct_Status>() &&
         queries_and_transitions<Floating_BD_Status>() &&
         queries_and_transitions<Floating_Oct_Status>();
}

/*! @verifies PPL-SPEC-001604
    @verifies PPL-SPEC-001609
    @verifies PPL-SPEC-001614
    @verifies PPL-SPEC-001619 */
bool
status_consistency() {
  return consistency_and_diagnostics<Poly_Status>() &&
         consistency_and_diagnostics<Grid_Status>() &&
         consistency_and_diagnostics<BD_Status>() &&
         consistency_and_diagnostics<Oct_Status>() &&
         consistency_and_diagnostics<Floating_BD_Status>() &&
         consistency_and_diagnostics<Floating_Oct_Status>();
}

/*! @verifies PPL-SPEC-001605
    @verifies PPL-SPEC-001610
    @verifies PPL-SPEC-001615
    @verifies PPL-SPEC-001620 */
bool
status_export() {
  return export_and_output_failures<Poly_Status>() &&
         export_and_output_failures<Grid_Status>() &&
         export_and_output_failures<BD_Status>() &&
         export_and_output_failures<Oct_Status>() &&
         export_and_output_failures<Floating_BD_Status>() &&
         export_and_output_failures<Floating_Oct_Status>();
}

/*! @verifies PPL-SPEC-001606
    @verifies PPL-SPEC-001611
    @verifies PPL-SPEC-001616
    @verifies PPL-SPEC-001621 */
bool
status_loading() {
  if (!loading_all_flags_and_previous_states<Poly_Status>() ||
      !malformed_fields_partial_state_and_input_exceptions<Poly_Status>()) {
    return false;
  }
  if (!loading_all_flags_and_previous_states<Grid_Status>() ||
      !malformed_fields_partial_state_and_input_exceptions<Grid_Status>()) {
    return false;
  }
  if (!loading_all_flags_and_previous_states<BD_Status>() ||
      !malformed_fields_partial_state_and_input_exceptions<BD_Status>()) {
    return false;
  }
  if (!loading_all_flags_and_previous_states<Oct_Status>() ||
      !malformed_fields_partial_state_and_input_exceptions<Oct_Status>()) {
    return false;
  }
  if (!loading_all_flags_and_previous_states<Floating_BD_Status>() ||
      !malformed_fields_partial_state_and_input_exceptions<
        Floating_BD_Status>()) {
    return false;
  }
  if (!loading_all_flags_and_previous_states<Floating_Oct_Status>() ||
      !malformed_fields_partial_state_and_input_exceptions<
        Floating_Oct_Status>()) {
    return false;
  }
  // Directly accessible implementation-namespace parsers preserve outputs.
  for (bool initial : {false, true}) {
    for (const std::string text : {"?EM", "+WRONG", "-WRONG", "+", "-", ""}) {
      bool bd = initial, oct = initial;
      std::istringstream bd_input(text), oct_input(text);
      if (Implementation::BD_Shapes::get_field(bd_input, "EM", bd) ||
          Implementation::Octagonal_Shapes::get_field(oct_input, "EM", oct) ||
          bd != initial || oct != initial) {
        return false;
      }
    }
    for (bool expected : {false, true}) {
      bool bd = initial, oct = initial;
      std::istringstream bd_input(expected ? "+EM" : "-EM");
      std::istringstream oct_input(expected ? "+EM" : "-EM");
      if (!Implementation::BD_Shapes::get_field(bd_input, "EM", bd) ||
          !Implementation::Octagonal_Shapes::get_field(oct_input, "EM",
                                                       oct) ||
          bd != expected || oct != expected) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

/*!
  \brief Run the statushelpersspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001602
  @verifies PPL-SPEC-001603
  @verifies PPL-SPEC-001604
  @verifies PPL-SPEC-001605
  @verifies PPL-SPEC-001606
  @verifies PPL-SPEC-001607
  @verifies PPL-SPEC-001608
  @verifies PPL-SPEC-001609
  @verifies PPL-SPEC-001610
  @verifies PPL-SPEC-001611
  @verifies PPL-SPEC-001612
  @verifies PPL-SPEC-001613
  @verifies PPL-SPEC-001614
  @verifies PPL-SPEC-001615
  @verifies PPL-SPEC-001616
  @verifies PPL-SPEC-001617
  @verifies PPL-SPEC-001618
  @verifies PPL-SPEC-001619
  @verifies PPL-SPEC-001620
  @verifies PPL-SPEC-001621
*/
int
main() try {
  struct Test {
    const char* name;
    bool (*run)();
  };

  const std::array<Test, 5> tests{
    {{"status_value_ownership", status_value_ownership},
     {"status_bit_operations", status_bit_operations},
     {"status_consistency", status_consistency},
     {"status_export", status_export},
     {"status_loading", status_loading}}};
  bool success = true;
  for (const auto& test : tests) {
    const bool result = test.run();
    std::cerr << test.name << (result ? ": PASS\n" : ": FAIL\n");
    success &= result;
  }
  return success ? 0 : 1;
} catch (const std::exception& exception) {
  std::cerr << exception.what() << '\n';
  return 1;
}
