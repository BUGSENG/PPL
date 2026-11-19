/* Test direct converted-row construction and partial-copy cleanup.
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
#include <type_traits>

namespace {
/*!
  \brief Count direct element lifetimes during extra-argument vector
    construction.
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000592
*/
struct Copy_Failure {};
/*!
  \brief Count direct element lifetimes during extra-argument vector
    construction.
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000592
*/
struct Additional_Argument {};
/*!
  \brief Count direct element lifetimes during extra-argument vector
    construction.
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000592
*/
struct Direct_Element {
  static inline int live = 0;
  static inline int remaining = -1;
  int value;
  /*!
    \brief Count direct element lifetimes during extra-argument vector
      construction.
    @verifies PPL-SPEC-000582
    @verifies PPL-SPEC-000592
  */
  Direct_Element() = delete;
  /*!
    \brief Count direct element lifetimes during extra-argument vector
      construction.
    \param v Literal coefficient vector or reference value.
    @verifies PPL-SPEC-000582
    @verifies PPL-SPEC-000592
  */
  explicit Direct_Element(int v) : value(v)
  {
    ++live;
  }
  /*!
    \brief Count direct element lifetimes during extra-argument vector
      construction.
    \param x First source entry value in the independent comparison.
    @verifies PPL-SPEC-000582
    @verifies PPL-SPEC-000592
  */
  Direct_Element(const Direct_Element &x) : value(x.value)
  {
    ++live;
  }
  /*!
    \brief Count direct element lifetimes during extra-argument vector
      construction.
    \param x First source entry value in the independent comparison.
    @verifies PPL-SPEC-000582
    @verifies PPL-SPEC-000592
  */
  Direct_Element(const Direct_Element &x, Container_Copy_Tag) : value(x.value)
  {
    ++live;
  }
  /*!
    \brief Count direct element lifetimes during extra-argument vector
      construction.
    \param x First source entry value in the independent comparison.
    \param increment Exact coefficient increment used by the reference model.
    @verifies PPL-SPEC-000582
    @verifies PPL-SPEC-000592
  */
  Direct_Element(const Direct_Element &x, int increment)
      : value(x.value + increment)
  {
    if (remaining == 0)
      throw Copy_Failure();
    if (remaining > 0)
      --remaining;
    ++live;
  }
  /*!
    \brief Count direct element lifetimes during extra-argument vector
      construction.
    @verifies PPL-SPEC-000582
    @verifies PPL-SPEC-000592
  */
  ~Direct_Element()
  {
    --live;
  }
};
static_assert(!std::is_default_constructible_v<Direct_Element>);
static_assert(std::is_constructible_v<Swapping_Vector<Direct_Element>,
                                      const Swapping_Vector<Direct_Element> &,
                                      const int &>);
static_assert(!std::is_constructible_v<Swapping_Vector<Direct_Element>,
                                       const Swapping_Vector<Direct_Element> &,
                                       const Additional_Argument &>);

/*! @verifies PPL-SPEC-000582
    @verifies PPL-SPEC-000592 */
bool
direct_construction_and_partial_cleanup()
{
  {
    const Swapping_Vector<Direct_Element> source(5, Direct_Element(7));
    if (Direct_Element::live != 5)
      return false;
    for (int failure = 0; failure != 6; ++failure) {
      Direct_Element::remaining = failure;
      bool completed = false;
      try {
        Swapping_Vector<Direct_Element> result(source, 3);
        completed = true;
        if (result.size() != 5)
          return false;
        for (const auto &x : result)
          if (x.value != 10)
            return false;
      } catch (const Copy_Failure &) {
      }
      if (completed != (failure == 5) || Direct_Element::live != 5)
        return false;
      for (const auto &x : source)
        if (x.value != 7)
          return false;
    }
    Direct_Element::remaining = -1;
    const Swapping_Vector<Direct_Element> empty;
    Swapping_Vector<Direct_Element> copied_empty(empty, 9);
    if (!copied_empty.empty() || Direct_Element::live != 5)
      return false;
  }
  return Direct_Element::live == 0;
}

/*!
  @verifies PPL-SPEC-000403
  @verifies PPL-SPEC-000592
*/
template <class T>
std::string
encoding(const T &value)
{
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  \brief Declare the literal geometric row factory used by system copying
    controls.
  \tparam Row Coefficient-row type used by the exact vector control.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000403
*/
template <class Row> Row sample();
/*!
  @verifies PPL-SPEC-000403
*/
template <>
Constraint
sample<Constraint>()
{
  return Variable(0) + 2 * Variable(1) >= 3;
}
/*!
  @verifies PPL-SPEC-000403
*/
template <>
Generator
sample<Generator>()
{
  return point(Variable(0) + 2 * Variable(1), 3);
}
/*!
  @verifies PPL-SPEC-000403
*/
template <>
Grid_Generator
sample<Grid_Generator>()
{
  return grid_point(Variable(0) + 2 * Variable(1), 3);
}

/*!
  @verifies PPL-SPEC-000403
*/
template <class Row>
bool
values_and_metadata()
{
  using System = Linear_System<Row>;
  for (Representation from : {DENSE, SPARSE})
    for (Representation to : {DENSE, SPARSE})
      for (Topology topology : {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED}) {
        if constexpr (std::is_same_v<Row, Grid_Generator>) {
          if (topology != NECESSARILY_CLOSED)
            continue;
        }
        for (dimension_type dimension : {2, 8})
          for (dimension_type count : {0, 1, 5})
            for (dimension_type pending : {dimension_type(0), count})
              for (bool sorted : {false, true}) {
                System source(NECESSARILY_CLOSED, dimension, from);
                Row row = sample<Row>();
                row.set_space_dimension(dimension);
                for (dimension_type i = 0; i != count; ++i)
                  source.insert_pending(row);
                source.set_index_first_pending_row(count - pending);
                source.set_sorted(sorted);
                source.set_topology(topology);
                const std::string before = encoding(source);
                for (bool preserve_pending : {false, true}) {
                  System result =
                      preserve_pending
                          ? System(source, to, typename System::With_Pending())
                          : System(source, to);
                  if (!result.OK() || result.num_rows() != count
                      || result.space_dimension() != dimension
                      || result.topology() != topology
                      || result.representation() != to
                      || result.first_pending_row()
                             != (preserve_pending ? count - pending : count)
                      || result.is_sorted()
                             != (preserve_pending || pending == 0 ? sorted
                                                                  : false))
                    return false;
                  for (dimension_type i = 0; i != count; ++i)
                    if (!result[i].OK() || result[i].type() != source[i].type()
                        || result[i].representation() != to
                        || !result[i].is_equal_to(source[i]))
                      return false;
                  if (encoding(source) != before)
                    return false;
                  System independent(result);
                  result.clear();
                  if (!independent.OK() || independent.num_rows() != count)
                    return false;
                  // A second converted owner survives its source's destruction.
                  {
                    System other(source, to, typename System::With_Pending());
                    result = other;
                  }
                  if (!result.OK() || encoding(source) != before)
                    return false;
                  for (dimension_type i = 0; i != count; ++i)
                    if (!result[i].is_equal_to(source[i])
                        || !independent[i].is_equal_to(source[i]))
                      return false;
                }
              }
      }
  return true;
}

/*! @verifies PPL-SPEC-000403 */
bool
system_values_and_copy_policies()
{
  return values_and_metadata<Constraint>() && values_and_metadata<Generator>()
         && values_and_metadata<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000403
  @verifies PPL-SPEC-000592
*/
template <class Row>
bool
failed_conversions()
{
  using System = Linear_System<Row>;
  for (Representation from : {DENSE, SPARSE})
    for (Representation to : {DENSE, SPARSE})
      for (bool preserve_pending : {false, true}) {
        System source(NECESSARILY_CLOSED, 8, from);
        Row row = sample<Row>();
        row.set_space_dimension(8);
        for (unsigned i = 0; i != 5; ++i)
          source.insert_pending(row);
        source.set_index_first_pending_row(2);
        const std::string before = encoding(source);
        bool completed = false;
        for (long position = 0; !completed && position != 256; ++position) {
          {
            Box_Allocation::Observe observe;
            Box_Allocation::fail_after = position;
            try {
              System result =
                  preserve_pending
                      ? System(source, to, typename System::With_Pending())
                      : System(source, to);
              completed = result.OK();
            } catch (const std::bad_alloc &) {
            }
            Box_Allocation::fail_after = -1;
          }
          if (Box_Allocation::live_bytes() != 0 || Box_Allocation::exhausted
              || !source.OK() || encoding(source) != before)
            return false;
        }
        if (!completed)
          return false;
      }
  return true;
}

/*! @verifies PPL-SPEC-000403
    @verifies PPL-SPEC-000592 */
bool
allocation_failure_cleanup()
{
  return failed_conversions<Constraint>() && failed_conversions<Generator>()
         && failed_conversions<Grid_Generator>();
}
} // namespace
BEGIN_MAIN
  DO_TEST(direct_construction_and_partial_cleanup);
  DO_TEST(system_values_and_copy_policies);
  DO_TEST(allocation_failure_cleanup);
END_MAIN
