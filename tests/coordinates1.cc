/* Test coordinate types through the installed public C++ interface.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_COORDINATES_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <cfenv>
#include <cstddef>
#include <iostream>
#include <limits>
#include <sstream>
#include <type_traits>
#ifdef PPL_THREAD_SAFE
#include <thread>
#endif

namespace PPL = Parma_Polyhedra_Library;

namespace {

void
indexed_name(std::ostream& stream, PPL::Variable variable) {
  stream << 'v' << variable.id();
}

/*! \brief
  Checks installed coordinate types, bounds and independent value operations.

  @verifies PPL-SPEC-000011 Checks the public index type and reserved value.
  @verifies PPL-SPEC-000012 Checks independent Variable values.
  @verifies PPL-SPEC-000013 Checks public bounds and dimension queries.
  @verifies PPL-SPEC-000014 Checks the public comparison interfaces.
  @verifies PPL-SPEC-000015 Checks both swap interfaces.
  @verifies PPL-SPEC-000016 Checks invariant and memory queries.
*/
bool
coordinate_values() {
  static_assert(std::is_same<PPL::dimension_type, std::size_t>::value);
  if (PPL::not_a_dimension() !=
      std::numeric_limits<PPL::dimension_type>::max()) {
    return false;
  }
  PPL::Variable first(0);
  PPL::Variable last(PPL::Variable::max_space_dimension() - 1);
  const PPL::Variable copied(last);
  first = copied;
  if (first.id() != last.id() ||
      copied.space_dimension() != PPL::Variable::max_space_dimension()) {
    return false;
  }
  PPL::Variable zero(0);
  PPL::swap(first, zero);
  if (first.id() != 0 || !PPL::less(first, zero) ||
      !PPL::Variable::Compare()(first, zero)) {
    return false;
  }
  zero.m_swap(first);
  return zero.id() == 0 && first.id() == copied.id() && first.OK() &&
         first.external_memory_in_bytes() == 0 &&
         first.total_memory_in_bytes() == sizeof(first);
}

/*! \brief
  Checks installed formatter dispatch and repeated initialization calls.

  @verifies PPL-SPEC-000017 Checks active formatter access and replacement.
  @verifies PPL-SPEC-000018 Checks output dispatch and returned stream
  identity.
  @verifies PPL-SPEC-000031 Checks the active automatic initialization
  lifetime.
  @verifies PPL-SPEC-000032 Checks repeated manual initialization preserves
  state.
*/
bool
coordinate_formatting() {
  PPL::Variable::output_function_type* const saved =
    PPL::Variable::get_output_function();
  if (saved != &PPL::Variable::default_output_function) {
    return false;
  }
  PPL::Variable::set_output_function(indexed_name);
  PPL::initialize();
  std::ostringstream output;
  const bool same_stream =
    &PPL::IO_Operators::operator<<(output, PPL::Variable(26)) == &output;
  const bool ok = same_stream && output.str() == "v26" &&
                  PPL::Variable::get_output_function() == indexed_name;
  PPL::Variable::set_output_function(saved);
  return ok;
}

/*! \brief
  Checks installed coordinate-set construction, mutation and text round trips.

  @verifies PPL-SPEC-000021 Checks public set values and independent copies.
  @verifies PPL-SPEC-000022 Checks inclusive range construction.
  @verifies PPL-SPEC-000023 Checks typed and raw insertion and erasure.
  @verifies PPL-SPEC-000024 Checks enclosing dimensions.
  @verifies PPL-SPEC-000025 Checks inherited swap.
  @verifies PPL-SPEC-000026 Checks public diagnostic output.
  @verifies PPL-SPEC-000027 Checks public machine export.
  @verifies PPL-SPEC-000028 Checks replacement by a loaded representation.
  @verifies PPL-SPEC-000029 Checks the total-memory accounting identity.
  @verifies PPL-SPEC-000030 Checks rejection of an invalid raw index.
*/
bool
coordinate_sets() {
  PPL::Variables_Set coordinates(PPL::Variable(0), PPL::Variable(3));
  coordinates.insert(PPL::Variable(7));
  coordinates.insert(PPL::dimension_type(7));
  if (coordinates.size() != 5 || coordinates.space_dimension() != 8 ||
      !coordinates.OK()) {
    return false;
  }
  const PPL::Variables_Set copied(coordinates);
  coordinates.erase(7);
  if (coordinates.space_dimension() != 4 || copied.count(7) != 1) {
    return false;
  }
  PPL::Variables_Set loaded;
  std::ostringstream frame;
  copied.ascii_dump(frame);
  std::istringstream input(frame.str());
  if (!loaded.ascii_load(input) || loaded != copied || !loaded.OK()) {
    return false;
  }
  coordinates.swap(loaded);
  if (coordinates != copied || loaded.space_dimension() != 4) {
    return false;
  }
  std::ostringstream display;
  PPL::IO_Operators::operator<<(display, coordinates);
  if (display.str() != "{ A, B, C, D, H }") {
    return false;
  }
  loaded.insert(PPL::not_a_dimension());
  return !loaded.OK() && copied.OK() &&
         coordinates.total_memory_in_bytes() ==
           sizeof(coordinates) + coordinates.external_memory_in_bytes();
}

/*! \brief
  Checks public lifetime guards, rounding entry points and worker setup.

  @verifies PPL-SPEC-000031 Checks nested Init ownership.
  @verifies PPL-SPEC-000032 Checks manual lifecycle entry-point exposure.
  @verifies PPL-SPEC-000033 Checks public thread setup and isolated formatter
  state.
  @verifies PPL-SPEC-000034 Checks public rounding-state exchange entry
  points.
*/
bool
coordinate_runtime() {
  {
    const PPL::Init nested;
    if (PPL::Variable::get_output_function() !=
        &PPL::Variable::default_output_function) {
      return false;
    }
  }
#if PPL_CAN_CONTROL_FPU
  const int active_rounding = std::fegetround();
#endif
  PPL::restore_pre_PPL_rounding();
  PPL::set_rounding_for_PPL();
#if PPL_CAN_CONTROL_FPU
  if (std::fegetround() != active_rounding) {
    return false;
  }
#endif
#ifdef PPL_THREAD_SAFE
  bool worker_ok = false;
  std::thread worker([&worker_ok] {
#ifdef PPL_COORDINATES_MANUAL_INITIALIZATION
    PPL::thread_initialize();
#else
    const PPL::Thread_Init lifetime;
#endif
    worker_ok = PPL::Variable::get_output_function() ==
                &PPL::Variable::default_output_function;
    PPL::Variable::set_output_function(indexed_name);
    std::ostringstream output;
    PPL::IO_Operators::operator<<(output, PPL::Variable(2));
    worker_ok = worker_ok && output.str() == "v2";
#ifdef PPL_COORDINATES_MANUAL_INITIALIZATION
    PPL::thread_finalize();
#endif
  });
  worker.join();
  if (!worker_ok) {
    return false;
  }
#endif
  return PPL::Variable::get_output_function() ==
         &PPL::Variable::default_output_function;
}

} // namespace

int
main() {
  bool initialized = false;
  try {
    PPL::initialize();
    initialized = true;
    const bool ok = coordinate_values() && coordinate_formatting() &&
                    coordinate_sets() && coordinate_runtime();
    PPL::finalize();
    return ok ? 0 : 1;
  } catch (const std::exception& failure) {
    if (initialized) {
      PPL::finalize();
    }
    std::cerr << failure.what() << '\n';
    return 1;
  }
}
