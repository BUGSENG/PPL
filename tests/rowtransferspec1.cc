/* Row ownership transfer, borrowing and source restoration.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.
The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details. You should have received a copy of the GNU Affero General
Public License along with the PPL. If not, see <https://www.gnu.org/licenses/>.
*/
#include "ppl_test.hh"
#include <sstream>
#include <type_traits>
#include <utility>
#include "boxallocationfixture.hh"

namespace {
/*!
  \brief Forward GMP's original allocation callbacks, including storage that
    was created before observation, so backend allocations are counted as
    well.
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000145
  @verifies PPL-SPEC-000185
  @verifies PPL-SPEC-000225
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000587
  @verifies PPL-SPEC-000592
*/
struct GMP_Allocation_Probe {
  static inline void* (*allocate)(std::size_t);
  static inline void* (*reallocate)(void*, std::size_t, std::size_t);
  static inline void (*deallocate)(void*, std::size_t);
  static inline unsigned long calls = 0;

  /*!
    \brief Count GMP payload operations during consuming descriptor and
      container transfers.
    \param n Independent integer input or reference-case size.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-000073
    @verifies PPL-SPEC-000104
    @verifies PPL-SPEC-000145
    @verifies PPL-SPEC-000185
    @verifies PPL-SPEC-000225
    @verifies PPL-SPEC-000585
    @verifies PPL-SPEC-000587
    @verifies PPL-SPEC-000592
  */
  static void* alloc(std::size_t n) {
    ++calls;
    return allocate(n);
  }
  /*!
    \brief Count GMP payload operations during consuming descriptor and
      container transfers.
    \param p Borrowed address of the observed allocation or placement
      storage.
    \param old_size Entry logical size retained for comparison.
    \param new_size Requested logical size after the operation.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-000073
    @verifies PPL-SPEC-000104
    @verifies PPL-SPEC-000145
    @verifies PPL-SPEC-000185
    @verifies PPL-SPEC-000225
    @verifies PPL-SPEC-000585
    @verifies PPL-SPEC-000587
    @verifies PPL-SPEC-000592
  */
  static void* realloc(void* p, std::size_t old_size, std::size_t new_size) {
    ++calls;
    return reallocate(p, old_size, new_size);
  }
  /*!
    \brief Count GMP payload operations during consuming descriptor and
      container transfers.
    \param p Borrowed address of the observed allocation or placement
      storage.
    \param n Independent integer input or reference-case size.
    @verifies PPL-SPEC-000073
    @verifies PPL-SPEC-000104
    @verifies PPL-SPEC-000145
    @verifies PPL-SPEC-000185
    @verifies PPL-SPEC-000225
    @verifies PPL-SPEC-000585
    @verifies PPL-SPEC-000587
    @verifies PPL-SPEC-000592
  */
  static void free(void* p, std::size_t n) { deallocate(p, n); }

  /*!
    \brief Count GMP payload operations during consuming descriptor and
      container transfers.
    @verifies PPL-SPEC-000073
    @verifies PPL-SPEC-000104
    @verifies PPL-SPEC-000145
    @verifies PPL-SPEC-000185
    @verifies PPL-SPEC-000225
    @verifies PPL-SPEC-000585
    @verifies PPL-SPEC-000587
    @verifies PPL-SPEC-000592
  */
  GMP_Allocation_Probe() {
    mp_get_memory_functions(&allocate, &reallocate, &deallocate);
    mp_set_memory_functions(&alloc, &realloc, &free);
  }
  /*!
    \brief Count GMP payload operations during consuming descriptor and
      container transfers.
    @verifies PPL-SPEC-000073
    @verifies PPL-SPEC-000104
    @verifies PPL-SPEC-000145
    @verifies PPL-SPEC-000185
    @verifies PPL-SPEC-000225
    @verifies PPL-SPEC-000585
    @verifies PPL-SPEC-000587
    @verifies PPL-SPEC-000592
  */
  ~GMP_Allocation_Probe() {
    mp_set_memory_functions(allocate, reallocate, deallocate);
  }
};
static_assert(std::is_nothrow_constructible_v<
                Linear_Expression, Linear_Expression&,
                const Container_Transfer_Tag&>);
static_assert(std::is_nothrow_constructible_v<
                Constraint, Constraint&, const Container_Transfer_Tag&>);
static_assert(std::is_nothrow_constructible_v<
                Generator, Generator&, const Container_Transfer_Tag&>);
static_assert(std::is_nothrow_constructible_v<
                Congruence, Congruence&, const Container_Transfer_Tag&>);
static_assert(std::is_nothrow_constructible_v<
                Grid_Generator, Grid_Generator&, const Container_Transfer_Tag&>);

/*!
  @verifies PPL-SPEC-000073
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000145
  @verifies PPL-SPEC-000185
  @verifies PPL-SPEC-000225
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000587
  @verifies PPL-SPEC-000592
*/
template <class T>
std::string encoding(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-000104
  @verifies PPL-SPEC-000145
  @verifies PPL-SPEC-000185
  @verifies PPL-SPEC-000225
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000587
  @verifies PPL-SPEC-000592
*/
template <class Row>
bool transfer_row(const Row& original) {
  Row donor(original);
  const Variable a(0);
  const std::string before = encoding(donor);
  const Coefficient* storage = nullptr;
  if constexpr (std::is_reference_v<decltype(donor.coefficient(a))>) {
    storage = &donor.coefficient(a);
  }
  Swapping_Vector<Row> rows;
  rows.push_back_consume(donor);
  if (!rows[0].OK()
      || encoding(rows[0]) != before) return false;
  if constexpr (std::is_reference_v<decltype(rows[0].coefficient(a))>) {
    if (&rows[0].coefficient(a) != storage) return false;
  }
  Row restored(original);
  swap(donor, restored);
  if (!donor.OK() || encoding(donor) != before) return false;
  donor.m_swap(restored);
  swap(donor, donor);
  if (!restored.OK() || encoding(restored) != before) return false;
  donor = original;
  if (!donor.OK()
      || encoding(donor) != before) return false;
  // Reuse and destroy another donor before inspecting the received value.
  {
    Row next(original);
    rows.push_back_consume(next);
    next = original;
  }
  rows.reserve_consume(rows.capacity() + 3);
  if (encoding(rows[0]) != before || encoding(rows[1]) != before) return false;
  if constexpr (std::is_reference_v<decltype(rows[0].coefficient(a))>) {
    if (&rows[0].coefficient(a) != storage) return false;
  }
  // A preserving append may borrow an element that growth will relocate.
  while (rows.size() != rows.capacity()) rows.push_back(original);
  const Row& borrowed = rows.back();
  rows.push_back(borrowed);
  for (const Row& row : rows) {
    if (!row.OK() || encoding(row) != before) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000585
    @verifies PPL-SPEC-000587
    @verifies PPL-SPEC-000592
    @verifies PPL-SPEC-000104
    @verifies PPL-SPEC-000145
    @verifies PPL-SPEC-000185
    @verifies PPL-SPEC-000225 */
bool independent_row_owners_and_borrowed_appends() {
  const Variable a(0), b(1);
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint c(a + b > 1);
    c.set_representation(rep);
    Generator g(closure_point(a + 2*b, 3));
    g.set_representation(rep);
    Congruence cg((a + 2*b %= 1) / 3);
    cg.set_representation(rep);
    Grid_Generator gg(parameter(a - b, 2));
    gg.set_representation(rep);
    if (!transfer_row(c) || !transfer_row(g)
        || !transfer_row(cg) || !transfer_row(gg)) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000587
  @verifies PPL-SPEC-000592
*/
template <class Row>
bool allocation_boundaries(const Row& original) {
  Swapping_Vector<Row> rows;
  rows.reserve(2);
  Row first(original), second(original);
  const std::string before = encoding(original);
  // A prepared slot transfers an owner without constructing an empty row
  // or allocating expression storage.
  {
    const auto gmp_before = GMP_Allocation_Probe::calls;
    Box_Allocation::Observe observe;
    Box_Allocation::fail_after = 0;
    rows.push_back_consume(first);
    rows.push_back_consume(second);
    if (Box_Allocation::fail_after != 0
        || GMP_Allocation_Probe::calls != gmp_before) return false;
    Box_Allocation::fail_after = -1;
  }
  while (rows.size() < rows.capacity()) rows.push_back(original);
  const auto size = rows.size();
  Row donor(original);
  bool failed = false;
  {
    Box_Allocation::Observe observe;
    Box_Allocation::fail_after = 0;
    try {
      rows.push_back_consume(donor);
    }
    catch (const std::bad_alloc&) {
      failed = true;
    }
    Box_Allocation::fail_after = -1;
  }
  if (!failed || rows.size() != size
      || encoding(donor) != before) return false;
  for (const Row& row : rows) {
    if (encoding(row) != before) return false;
  }
  // Only the vector buffer is allocated when its existing owners relocate.
  {
    const auto gmp_before = GMP_Allocation_Probe::calls;
    Box_Allocation::Observe observe;
    Box_Allocation::fail_after = 1;
    rows.push_back_consume(donor);
    if (Box_Allocation::fail_after != 0
        || GMP_Allocation_Probe::calls != gmp_before) return false;
    Box_Allocation::fail_after = -1;
  }
  return encoding(rows.back()) == before;
}

/*! @verifies PPL-SPEC-000587
    @verifies PPL-SPEC-000592 */
bool prepared_transfers_and_failed_growth() {
  const Variable a(0), b(1);
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint c(a + b > 1);
    Generator g(closure_point(a + 2*b, 3));
    Congruence cg((a + 2*b %= 1) / 3);
    Grid_Generator gg(parameter(a - b, 2));
    c.set_representation(rep);
    g.set_representation(rep);
    cg.set_representation(rep);
    gg.set_representation(rep);
    if (!allocation_boundaries(c) || !allocation_boundaries(g)
        || !allocation_boundaries(cg) || !allocation_boundaries(gg)) return false;
  }
  return !Box_Allocation::exhausted;
}

/*! @verifies PPL-SPEC-000073 */
bool expression_owner_restoration() {
  const Variable a(0), b(1);
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression source(a + 2*b + 3);
    source.set_representation(rep);
    const std::string before = encoding(source);
    Swapping_Vector<Linear_Expression> owners;
    owners.push_back_consume(source);
    const Linear_Expression& received = owners.back();
    if (!received.OK() || encoding(received) != before) return false;
    Linear_Expression restored(received);
    swap(source, restored);
    if (!source.OK() || encoding(source) != before) return false;
    source.m_swap(restored);
    source = Linear_Expression(b);
    if (!source.OK() || encoding(received) != before)
      return false;
  }
  return true;
}
/*!
  @verifies PPL-SPEC-000158
  @verifies PPL-SPEC-000237
  @verifies PPL-SPEC-000592
*/
template <class System>
bool failed_system_insertion(const System& input, const System& initial) {
  System expected(initial);
  for (const auto& row : input) expected.insert(row);
  for (long position = 0; position != 256; ++position) {
    bool completed = false;
    {
      System source(input), target(initial);
      {
        Box_Allocation::Observe observe;
        Box_Allocation::fail_after = position;
        try {
          target.insert(std::move(source));
          completed = true;
        }
        catch (const std::bad_alloc&) {
        }
        Box_Allocation::fail_after = -1;
      }
      // Failed destructive operations promise safe destruction, not rollback.
      if (completed && (!target.OK() || target != expected
                        || !source.OK() || !source.empty()
                        || source.space_dimension() != 0)) return false;
    }
    if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0)
      return false;
    if (completed) return true;
  }
  return false;
}

/*! @verifies PPL-SPEC-000158
    @verifies PPL-SPEC-000237
    @verifies PPL-SPEC-000592 */
bool system_transfer_preparation_failures() {
  const Variable a(0), b(1);
  for (Representation source_rep : {DENSE, SPARSE}) {
    Congruence_System congruences(source_rep);
    congruences.insert((a + 2*b %= 1) / 3);
    congruences.insert(a - b == 0);
    Grid_Generator_System generators(source_rep);
    generators.insert(grid_point(a + b, 2));
    generators.insert(parameter(a - b, 3));
    for (dimension_type source_dim : {2, 8}) {
      congruences.set_space_dimension(source_dim);
      Grid_Generator extent = parameter(0*a);
      extent.set_space_dimension(source_dim);
      generators.insert(std::move(extent));
      for (Representation target_rep : {DENSE, SPARSE}) {
        for (dimension_type target_dim : {2, 12}) {
          Congruence_System cg_target(target_rep);
          cg_target.insert(a == 0);
          cg_target.set_space_dimension(target_dim);
          Grid_Generator_System gg_target(target_rep);
          Grid_Generator line = grid_line(b);
          line.set_space_dimension(target_dim);
          gg_target.insert(std::move(line));
          if (!failed_system_insertion(congruences, cg_target)
              || !failed_system_insertion(generators, gg_target)) return false;
        }
      }
    }
  }
  return true;
}
} // namespace
BEGIN_MAIN
  GMP_Allocation_Probe gmp_allocations;
  DO_TEST(independent_row_owners_and_borrowed_appends);
  DO_TEST(expression_owner_restoration);
  DO_TEST(prepared_transfers_and_failed_growth);
  DO_TEST(system_transfer_preparation_failures);
END_MAIN
