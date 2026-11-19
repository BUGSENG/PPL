/* Test bulk row ownership, failure cleanup and polyhedron insertion.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */
#include "ppl_test.hh"
#include "boxallocationfixture.hh"
#include <sstream>
#include <vector>
#include <type_traits>
#include <utility>

namespace {
static_assert(requires {
  static_cast<void (Polyhedron::*)(Constraint_System &&)>(
      &Polyhedron::add_constraints);
  static_cast<void (Polyhedron::*)(Generator_System &&)>(
      &Polyhedron::add_generators);
});
/*!
  \brief Check whole-system row transfer ownership and controlled
    construction failure.
  @verifies PPL-SPEC-000411
*/
struct Throwing_Transfer_Row : Constraint {
  /*!
    \brief Check whole-system row transfer ownership and controlled
      construction failure.
    @verifies PPL-SPEC-000411
  */
  Throwing_Transfer_Row(Throwing_Transfer_Row &,
                        const Container_Transfer_Tag &) noexcept(false);
};
template <class Row>
concept Has_Nonempty_Transfer = requires(Linear_System<Row> &system) {
  system.insert_pending_consume(system);
  system.insert_consume(system);
};
static_assert(Has_Nonempty_Transfer<Constraint>);
static_assert(Has_Nonempty_Transfer<Generator>);
static_assert(Has_Nonempty_Transfer<Grid_Generator>);
static_assert(!Has_Nonempty_Transfer<Throwing_Transfer_Row>);

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000592
*/
template <class T>
std::string
encoding(const T &x)
{
  std::ostringstream out;
  x.ascii_dump(out);
  return out.str();
}
/*!
  \brief Check whole-system row transfer ownership and controlled
    construction failure.
  \tparam Row Coefficient-row type used by the exact vector control.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000411
*/
template <class Row> Row sample();
/*!
  \brief Check whole-system row transfer ownership and controlled
    construction failure.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000411
*/
template <>
Constraint
sample<Constraint>()
{
  return Variable(0) + 2 * Variable(1) >= 1;
}
/*!
  \brief Check whole-system row transfer ownership and controlled
    construction failure.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000411
*/
template <>
Generator
sample<Generator>()
{
  return point(Variable(0) + 2 * Variable(1), 3);
}
/*!
  \brief Check whole-system row transfer ownership and controlled
    construction failure.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000411
*/
template <>
Grid_Generator
sample<Grid_Generator>()
{
  return grid_point(Variable(0) + 2 * Variable(1), 3);
}

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000592
*/
template <class Row>
bool
prepared_transfers()
{
  using System = Linear_System<Row>;
  for (Representation rep : {DENSE, SPARSE})
    for (bool pending : {false, true})
      for (dimension_type count : {1, 16}) {
        {
          System target(NECESSARILY_CLOSED, 8, rep),
              source(NECESSARILY_CLOSED, 8, rep);
          Row row = sample<Row>();
          row.set_space_dimension(8);
          for (unsigned i = 0; i != 3; ++i)
            target.insert_pending(row);
          target.set_index_first_pending_row(pending ? 2 : 3);
          target.set_sorted(false);
          for (dimension_type i = 0; i != count; ++i)
            source.insert_pending(row);
          source.set_index_first_pending_row(count / 2);
          source.set_sorted(false);
          std::vector<const Coefficient *> owners;
          const Coefficient *original = nullptr;
          if constexpr (std::is_reference_v<decltype(row.coefficient(
                            Variable(0)))>) {
            for (dimension_type i = 0; i != count; ++i)
              owners.push_back(&source[i].coefficient(Variable(0)));
            original = &target[0].coefficient(Variable(0));
          }
          bool completed = false;
          {
            Box_Allocation::Observe observe;
            // At most one allocation for the enlarged row array; prepared
            // descriptors must not allocate replacement expression backends.
            Box_Allocation::fail_after = 1;
            try {
              if (pending)
                target.insert_pending_consume(source);
              else
                target.insert_consume(source);
              completed = true;
            } catch (const std::bad_alloc &) {
            }
            Box_Allocation::fail_after = -1;
          }
          if (!completed || !target.OK() || !source.OK()
              || source.num_rows() != 0 || source.space_dimension() != 0
              || source.representation() != rep
              || target.num_rows() != count + 3
              || target.first_pending_row() != (pending ? 2 : count + 3))
            return false;
          if constexpr (std::is_reference_v<decltype(row.coefficient(
                            Variable(0)))>) {
            if (&target[0].coefficient(Variable(0)) != original)
              return false;
            for (dimension_type i = 0; i != count; ++i)
              if (&target[i + 3].coefficient(Variable(0)) != owners[i])
                return false;
          }
          for (dimension_type i = 0; i != count; ++i)
            if (!target[i + 3].is_equal_to(row))
              return false;
        }
        if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0)
          return false;
      }
  return true;
}
/*! @verifies PPL-SPEC-000411
    @verifies PPL-SPEC-000592 */
bool
bulk_transfer_storage_identity_and_allocation_bound()
{
  return prepared_transfers<Constraint>() && prepared_transfers<Generator>()
         && prepared_transfers<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000592
*/
template <class Row>
bool
copied_sequences()
{
  using System = Linear_System<Row>;
  for (Representation from : {DENSE, SPARSE})
    for (Representation to : {DENSE, SPARSE}) {
      System source(NECESSARILY_CLOSED, 8, from);
      Row row = sample<Row>();
      row.set_space_dimension(8);
      for (unsigned i = 0; i != 5; ++i)
        source.insert_pending(row);
      source.set_index_first_pending_row(2);
      source.set_sorted(false);
      const std::string before = encoding(source);
      bool completed = false;
      for (long fail = 0; !completed && fail != 256; ++fail) {
        {
          System target(NECESSARILY_CLOSED, 8, to);
          for (unsigned i = 0; i != 3; ++i)
            target.insert_pending(row);
          target.set_index_first_pending_row(1);
          target.set_sorted(false);
          {
            Box_Allocation::Observe observe;
            Box_Allocation::fail_after = fail;
            try {
              target.insert_pending(source);
              completed = true;
            } catch (const std::bad_alloc &) {
            }
            Box_Allocation::fail_after = -1;
          }
          if (!target.OK() || target.first_pending_row() != 1 || !source.OK()
              || encoding(source) != before || target.num_rows() < 3
              || target.num_rows() > 8)
            return false;
          if (completed && target.num_rows() != 8)
            return false;
          for (dimension_type i = 0; i != target.num_rows(); ++i)
            if (!target[i].is_equal_to(row))
              return false;
        }
        if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0)
          return false;
      }
      if (!completed)
        return false;
    }
  for (Representation rep : {DENSE, SPARSE})
    for (dimension_type count : {0, 1, 65}) {
      System source(NECESSARILY_CLOSED, 8, rep);
      Row row = sample<Row>();
      row.set_space_dimension(8);
      for (dimension_type i = 0; i != count; ++i)
        source.insert_pending(row);
      source.set_index_first_pending_row(count / 2);
      source.set_sorted(false);
      source.insert_pending(source);
      if (!source.OK() || source.num_rows() != 2 * count
          || source.first_pending_row() != count / 2)
        return false;
      for (dimension_type i = 0; i != source.num_rows(); ++i)
        if (!source[i].is_equal_to(row))
          return false;
    }
  return true;
}
/*! @verifies PPL-SPEC-000411
    @verifies PPL-SPEC-000592 */
bool
preserving_aliases_and_partial_failure()
{
  return copied_sequences<Constraint>() && copied_sequences<Generator>()
         && copied_sequences<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000592
*/
template <class Row>
bool
recycled_preparation_failures()
{
  using System = Linear_System<Row>;
  for (Representation from : {DENSE, SPARSE})
    for (Representation to : {DENSE, SPARSE})
      for (bool pending : {false, true}) {
        bool completed = false;
        for (long fail = 0; !completed && fail != 256; ++fail) {
          {
            System source(NECESSARILY_CLOSED, 8, from),
                target(NECESSARILY_CLOSED, 8, to);
            Row value = sample<Row>();
            value.set_space_dimension(8);
            for (unsigned i = 0; i != 5; ++i)
              source.insert_pending(value);
            for (unsigned i = 0; i != 3; ++i)
              target.insert_pending(value);
            source.set_index_first_pending_row(2);
            source.set_sorted(false);
            target.set_index_first_pending_row(pending ? 1 : 3);
            target.set_sorted(false);
            {
              Box_Allocation::Observe observe;
              Box_Allocation::fail_after = fail;
              try {
                if (pending)
                  target.insert_pending_consume(source);
                else
                  target.insert_consume(source);
                completed = true;
              } catch (const std::bad_alloc &) {
              }
              Box_Allocation::fail_after = -1;
            }
            if (!target.OK() || target.num_rows() != (completed ? 8 : 3)
                || target.first_pending_row()
                       != (pending ? 1 : (completed ? 8 : 3)))
              return false;
            for (dimension_type i = 0; i != target.num_rows(); ++i)
              if (!target[i].is_equal_to(value))
                return false;
            if (completed
                && (!source.OK() || source.num_rows() != 0
                    || source.space_dimension() != 0))
              return false;
            // A failed conversion may leave mixed source representations.
            // Clearing must restore a reusable descriptor before further
            // queries.
            source.clear();
            if (!source.OK())
              return false;
          }
          if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0)
            return false;
        }
        if (!completed)
          return false;
      }
  return true;
}
/*! @verifies PPL-SPEC-000411
    @verifies PPL-SPEC-000592 */
bool
recycled_failures_preserve_target_rows_and_release_storage()
{
  return recycled_preparation_failures<Constraint>()
         && recycled_preparation_failures<Generator>()
         && recycled_preparation_failures<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-001340
*/
template <class Poly>
bool
polyhedron_batches(bool nnc)
{
  const Variable a(0), b(1);
  for (Representation rep : {DENSE, SPARSE})
    for (unsigned state = 0; state != 4; ++state)
      for (unsigned count : {1U, 4U, 16U}) {
        Generator_System seed(rep);
        seed.insert(point(0 * a));
        seed.insert(point(a));
        seed.insert(point(b));
        Poly actual(seed);
        if (state == 1)
          (void)actual.minimized_constraints();
        else if (state == 2)
          actual = Poly(2, EMPTY);
        else if (state == 3)
          actual.add_constraint(a >= 0);
        Poly expected(actual);
        Generator_System input(rep);
        for (unsigned i = 0; i != count; ++i) {
          input.insert(point(a + int(i % 3) * b, 2));
          if (nnc)
            input.insert(closure_point(int(i % 3) * a + b, 2));
        }
        input.insert(ray(a));
        const std::vector<Generator> originals(input.begin(), input.end());
        for (const auto &row : originals)
          expected.add_generator(row);
        actual.add_generators(std::move(input));
        if (!actual.OK() || actual != expected || !input.OK())
          return false;
      }
  return true;
}
/*! @verifies PPL-SPEC-001340 */
bool
polyhedron_batch_matches_individual_generators()
{
  return polyhedron_batches<C_Polyhedron>(false)
         && polyhedron_batches<NNC_Polyhedron>(true);
}
/*!
  @verifies PPL-SPEC-001338
*/
template <class Poly>
bool
polyhedron_constraint_batches(bool nnc)
{
  const Variable a(0), b(1);
  for (Representation rep : {DENSE, SPARSE})
    for (unsigned state = 0; state != 4; ++state)
      for (unsigned count : {1U, 4U, 16U}) {
        Generator_System seed(rep);
        seed.insert(point(0 * a));
        seed.insert(point(a));
        seed.insert(point(b));
        Poly actual(seed);
        if (state == 1)
          (void)actual.minimized_constraints();
        else if (state == 2)
          actual = Poly(2, EMPTY);
        else if (state == 3)
          actual.add_constraint(a >= 0);
        Poly expected(actual);
        Constraint_System input(rep);
        for (unsigned i = 0; i != count; ++i)
          input.insert(a + int(i % 3) * b <= int(i % 3) + 1);
        if (nnc)
          input.insert(a < 2);
        const std::vector<Constraint> originals(input.begin(), input.end());
        for (const auto &row : originals)
          expected.add_constraint(row);
        actual.add_constraints(std::move(input));
        if (!actual.OK() || actual != expected || !input.OK())
          return false;
      }
  return true;
}
/*! @verifies PPL-SPEC-001338 */
bool
polyhedron_batch_matches_individual_constraints()
{
  if (!polyhedron_constraint_batches<C_Polyhedron>(false)
      || !polyhedron_constraint_batches<NNC_Polyhedron>(true))
    return false;
  // Closing a tautological strict system can remove all physical input rows.
  // Exercise that normalization path before the nonempty transfer is selected.
  const Variable a(0);
  for (unsigned state = 0; state != 2; ++state) {
    C_Polyhedron actual(2, UNIVERSE);
    if (state == 1)
      actual.add_constraint(a >= 0);
    C_Polyhedron expected(actual);
    Constraint_System input;
    input.insert(Linear_Expression(1) > 0);
    input.set_space_dimension(2);
    actual.add_constraints(std::move(input));
    if (!actual.OK() || actual != expected || !input.OK())
      return false;
  }
  return true;
}
/*!
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001340
*/
template <class Poly>
bool
empty_rvalue_inputs()
{
  for (Representation rep : {DENSE, SPARSE})
    for (dimension_type target_dimension : {0, 2})
      for (Degenerate_Element state : {UNIVERSE, EMPTY})
        for (dimension_type source_dimension :
             {dimension_type(0), target_dimension, target_dimension + 1}) {
          Poly target(target_dimension, state), expected(target);
          Constraint_System constraints(rep);
          constraints.set_space_dimension(source_dimension);
          bool rejected = false;
          try {
            target.add_constraints(std::move(constraints));
          } catch (const std::invalid_argument &) {
            rejected = true;
          }
          if (rejected != (source_dimension > target_dimension) || !target.OK()
              || target != expected || !constraints.OK())
            return false;
          Generator_System generators(rep);
          generators.set_space_dimension(source_dimension);
          rejected = false;
          try {
            target.add_generators(std::move(generators));
          } catch (const std::invalid_argument &) {
            rejected = true;
          }
          if (rejected != (source_dimension > target_dimension) || !target.OK()
              || target != expected || !generators.OK())
            return false;
        }
  return true;
}
/*! @verifies PPL-SPEC-001338
    @verifies PPL-SPEC-001340 */
bool
empty_rvalue_inputs_preserve_values_and_check_dimensions()
{
  return empty_rvalue_inputs<C_Polyhedron>()
         && empty_rvalue_inputs<NNC_Polyhedron>();
}
} // namespace
BEGIN_MAIN
  DO_TEST(bulk_transfer_storage_identity_and_allocation_bound);
  DO_TEST(preserving_aliases_and_partial_failure);
  DO_TEST(recycled_failures_preserve_target_rows_and_release_storage);
  DO_TEST(polyhedron_batch_matches_individual_generators);
  DO_TEST(polyhedron_batch_matches_individual_constraints);
  DO_TEST(empty_rvalue_inputs_preserve_values_and_check_dimensions);
END_MAIN
