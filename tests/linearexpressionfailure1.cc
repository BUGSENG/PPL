/* Test linear-expression ownership after allocation failures.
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

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl_header.hh"
#include "throw_on_allocation.hh"
#include <cstdio>
#include <optional>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
void* (*original_allocate)(std::size_t);
/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
void* (*original_reallocate)(void*, std::size_t, std::size_t);
/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
void (*original_free)(void*, std::size_t);
/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
std::size_t gmp_blocks;
/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
std::size_t gmp_bytes;
/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
unsigned long gmp_allocation_calls;

/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
void*
counted_allocate(std::size_t bytes) {
  void* const result = original_allocate(bytes);
  if (result != nullptr) {
    ++gmp_blocks;
    gmp_bytes += bytes;
    ++gmp_allocation_calls;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
void*
counted_reallocate(void* address, std::size_t old_bytes,
                   std::size_t new_bytes) {
  void* const result = original_reallocate(address, old_bytes, new_bytes);
  if (result != nullptr) {
    if (address == nullptr) {
      ++gmp_blocks;
    } else {
      gmp_bytes -= old_bytes;
    }
    gmp_bytes += new_bytes;
    ++gmp_allocation_calls;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
void
counted_free(void* address, std::size_t bytes) {
  if (address != nullptr) {
    --gmp_blocks;
    gmp_bytes -= bytes;
  }
  original_free(address, bytes);
}

/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
bool
gmp_observer_installed() {
  void* (*allocate)(std::size_t);
  void* (*reallocate)(void*, std::size_t, std::size_t);
  void (*free)(void*, std::size_t);
  mp_get_memory_functions(&allocate, &reallocate, &free);
  return allocate == counted_allocate && reallocate == counted_reallocate &&
         free == counted_free;
}

/*!
  \brief Check install gmp observer.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
bool
install_gmp_observer() {
  // Keep this allocator family installed until process exit. All GMP objects
  // observed here, including partial initializers, use this same family.
  mp_get_memory_functions(&original_allocate, &original_reallocate,
                          &original_free);
  mp_set_memory_functions(counted_allocate, counted_reallocate, counted_free);
  const auto before = gmp_allocation_calls;
  mpz_t probe;
  mpz_init2(probe, 64);
  mpz_clear(probe);
  return gmp_allocation_calls != before && gmp_blocks == 0 &&
         gmp_bytes == 0 && gmp_observer_installed();
}

/*!
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
struct Storage {
  long cpp;
  std::size_t blocks;
  std::size_t bytes;

  /*! \brief
    Snapshot the C++ and GMP allocation balances for a later restoration
    check.

    @verifies PPL-SPEC-000073
    @verifies PPL-SPEC-000074
  */
  Storage()
    : cpp(Test_Allocation::observed_outstanding()), blocks(gmp_blocks),
      bytes(gmp_bytes) {
  }

  /*! \brief
    Check allocation balances and report any mismatch.

    On failure, print the before-and-after balances to standard error.

    \return
    True when C++ and GMP counts match the snapshot and the GMP observer is
    installed.

    @verifies PPL-SPEC-000073
    @verifies PPL-SPEC-000074
  */
  bool
  restored() const {
    const bool ok = Test_Allocation::observed_outstanding() == cpp &&
                    gmp_blocks == blocks && gmp_bytes == bytes &&
                    gmp_observer_installed();
    if (!ok) {
      std::fprintf(stderr,
                   "storage balance: C++ %ld -> %ld, GMP %zu/%zu"
                   " -> %zu/%zu\n",
                   cpp, Test_Allocation::observed_outstanding(), blocks,
                   bytes, gmp_blocks, gmp_bytes);
    }
    return ok;
  }
};

/*!
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
class Allocation_Failure {
public:
  /*! \brief
    Select the allocation attempt that will fail.

    \param index
    Countdown to install in Test_Allocation.

    @verifies PPL-SPEC-000073
    @verifies PPL-SPEC-000074
  */
  explicit Allocation_Failure(long index) {
    Test_Allocation::countdown = index;
  }

  /* @verifies PPL-SPEC-000071
     @verifies PPL-SPEC-000072
     @verifies PPL-SPEC-000073
     @verifies PPL-SPEC-000074 */
  ~Allocation_Failure() {
    Test_Allocation::countdown = -1;
  }
};

/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
Linear_Expression
source_value(Representation representation) {
  Linear_Expression value(Coefficient(7), representation);
  value.set_space_dimension(11);
  value.set_coefficient(Variable(0), Coefficient(3));
  value.set_coefficient(Variable(5), Coefficient(-5));
  value.set_coefficient(Variable(10), Coefficient(7));
  return value;
}

/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
bool
matches_source(const Linear_Expression& value,
               Representation representation) {
  if (value.representation() != representation ||
      value.space_dimension() != 11 || value.inhomogeneous_term() != 7 ||
      !value.OK()) {
    return false;
  }
  for (dimension_type i = 0; i != 11; ++i) {
    const int expected = i == 0 ? 3 : i == 5 ? -5 : i == 10 ? 7 : 0;
    if (value.coefficient(Variable(i)) != expected) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
Linear_Expression
old_target(Representation representation) {
  Linear_Expression value(Coefficient(-3), representation);
  value.set_space_dimension(3);
  value.set_coefficient(Variable(1), Coefficient(-2));
  return value;
}

/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
bool
matches_old_target(const Linear_Expression& value,
                   Representation representation) {
  return value.representation() == representation &&
         value.space_dimension() == 3 && value.inhomogeneous_term() == -3 &&
         value.coefficient(Variable(0)) == 0 &&
         value.coefficient(Variable(1)) == -2 &&
         value.coefficient(Variable(2)) == 0 && value.OK();
}

/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
enum class Operation {
  Construct,
  Assign,
  Convert
};

/*!
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
bool
failure_positions(Operation operation, Representation source_representation,
                  Representation destination_representation) {
  const Linear_Expression source(source_value(source_representation));
  unsigned failed = 0;
  for (long index = 0; index != 256; ++index) {
    const Storage storage;
    bool caught = false;
    {
      std::optional<Linear_Expression> result;
      if (operation == Operation::Assign) {
        result.emplace(old_target(destination_representation));
      } else if (operation == Operation::Convert) {
        result.emplace(source);
      }
      {
        Allocation_Failure failure(index);
        try {
          switch (operation) {
          case Operation::Construct:
            result.emplace(source, destination_representation);
            break;
          case Operation::Assign:
            if (&(*result = source) != &*result) {
              return false;
            }
            break;
          case Operation::Convert:
            result->set_representation(destination_representation);
            break;
          }
        } catch (const std::bad_alloc&) {
          caught = true;
        }
      }
      if (!matches_source(source, source_representation)) {
        return false;
      }
      if (caught) {
        ++failed;
        if (operation == Operation::Construct) {
          if (result) {
            return false;
          }
        } else if (operation == Operation::Assign) {
          if (!matches_old_target(*result, destination_representation)) {
            return false;
          }
          *result = source;
          if (!matches_source(*result, source_representation)) {
            return false;
          }
        } else {
          if (!matches_source(*result, source_representation)) {
            return false;
          }
          result->set_representation(destination_representation);
          if (!matches_source(*result, destination_representation)) {
            return false;
          }
        }
      } else {
        const Representation expected = operation == Operation::Assign
                                          ? source_representation
                                          : destination_representation;
        if (!result || !matches_source(*result, expected)) {
          return false;
        }
      }
    }
    if (!storage.restored()) {
      return false;
    }
    if (!caught) {
      return failed != 0;
    }
  }
  return false;
}

/*! @verifies PPL-SPEC-000071 Checks cleanup of failed expression
   construction.
    @verifies PPL-SPEC-000072 Checks source preservation and retried copying.
 */
bool
copy_construction_failures() {
  for (Representation source : {DENSE, SPARSE}) {
    for (Representation destination : {DENSE, SPARSE}) {
      if (!failure_positions(Operation::Construct, source, destination)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000073 Checks assignment rollback and resource cleanup.
 */
bool
copy_assignment_failures() {
  for (Representation source : {DENSE, SPARSE}) {
    for (Representation destination : {DENSE, SPARSE}) {
      if (!failure_positions(Operation::Assign, source, destination)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000074 Checks conversion rollback and resource cleanup.
 */
bool
representation_conversion_failures() {
  return failure_positions(Operation::Convert, DENSE, SPARSE) &&
         failure_positions(Operation::Convert, SPARSE, DENSE);
}

} // namespace

/*!
  \brief Run the linearexpressionfailure1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000071
  @verifies PPL-SPEC-000072
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000074
*/
int
main() {
  if (!install_gmp_observer()) {
    return 1;
  }
  // Arithmetic scratch pools retain reusable items until thread/process exit.
  initialize();
  finalize();
  const Storage library_storage;
  initialize();
  const bool construction = copy_construction_failures();
  const bool assignment = copy_assignment_failures();
  const bool conversion = representation_conversion_failures();
  finalize();
  const bool lifetime = library_storage.restored();
  if (!construction || !assignment || !conversion || !lifetime) {
    std::fprintf(
      stderr,
      "Expression failure checks: construction=%d assignment=%d conversion=%d lifetime=%d\n",
      construction, assignment, conversion, lifetime);
  }
  return construction && assignment && conversion && lifetime ? 0 : 1;
}
