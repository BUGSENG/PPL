/* Test owned DB-row assignment, shrinking and regrowth histories.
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
#include "DB_Row_defs.hh"
#include <initializer_list>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000651
  @verifies PPL-SPEC-000654
  @verifies PPL-SPEC-000658
*/
using Integer_Number = Checked_Number<mpz_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000651
  @verifies PPL-SPEC-000654
  @verifies PPL-SPEC-000658
*/
using Integer_Row = DB_Row<Integer_Number>;

/*!
  @verifies PPL-SPEC-000651
  @verifies PPL-SPEC-000653
  @verifies PPL-SPEC-000654
  @verifies PPL-SPEC-000656
  @verifies PPL-SPEC-000658
*/
template <typename Number>
bool
matches(const DB_Row<Number>& row, const std::vector<int>& values) {
  if (row.size() != values.size()) {
    return false;
  }
  dimension_type i = 0;
  for (int value : values) {
    if (row[i++] != value) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000651
  @verifies PPL-SPEC-000653
  @verifies PPL-SPEC-000654
  @verifies PPL-SPEC-000656
  @verifies PPL-SPEC-000658
*/
template <typename Number>
void
fill(DB_Row<Number>& row, std::initializer_list<int> values) {
  dimension_type i = 0;
  for (int value : values) {
    assign_r(row[i++], value, ROUND_NOT_NEEDED);
  }
}

/*! @verifies PPL-SPEC-000654 Checks exact replacement values and independent
 * ownership through shrinkage.
 */
bool
integer_assignment_replaces_dimensions_and_owns_independent_coefficients() {
  Integer_Row source(4, 8);
  fill(source, {-5, 0, 17, -23});
  Integer_Row destination(1, 2);
  fill(destination, {91});
  if (&(destination = source) != &destination ||
      !matches(destination, {-5, 0, 17, -23}) ||
      !matches(source, {-5, 0, 17, -23})) {
    return false;
  }
  assign_r(source[0], 71, ROUND_NOT_NEEDED);
  destination.shrink(2);
  return matches(destination, {-5, 0}) && matches(source, {71, 0, 17, -23});
}

/*! @verifies PPL-SPEC-000654 Checks copied multi-limb values survive source
 * mutation and destruction.
 */
bool
integer_assignment_survives_large_source_destruction() {
  mpz_class large(1);
  large <<= 257;
  large += 37;
  Integer_Row destination;
  {
    Integer_Row source(3, 5);
    assign_r(source[0], large, ROUND_NOT_NEEDED);
    const mpz_class negative = -large;
    assign_r(source[1], negative, ROUND_NOT_NEEDED);
    assign_r(source[2], 0, ROUND_NOT_NEEDED);
    destination = source;
    assign_r(source[0], 0, ROUND_NOT_NEEDED);
    if (destination.size() != 3 || destination[0] != large ||
        destination[1] != negative || destination[2] != 0) {
      return false;
    }
  }
  const mpz_class negative = -large;
  return destination.size() == 3 && destination[0] == large &&
         destination[1] == negative && destination[2] == 0;
}

/*! @verifies PPL-SPEC-000651 Checks legal preconstructed assignment/copy and
   later construction.
    @verifies PPL-SPEC-000654 Checks assignment and self-assignment of
   independently owned values.
*/
bool
preconstructed_assignment_supports_fresh_construction_without_size_queries() {
  const Integer_Row preconstructed;
  Integer_Row first(3, 4);
  fill(first, {7, -11, 13});
  first = preconstructed;
  // A preconstructed receiver may be assigned/copied/destroyed, but queried
  // only after proper construction. No size or element access precedes it.
  Integer_Row second(first);
  first.construct(2, 4);
  fill(first, {19, -23});
  second = first;
  const Integer_Row& alias = second;
  second = alias;
  first.shrink(0);
  return matches(first, {}) && matches(second, {19, -23});
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000656
*/
template <typename Native>
bool
native_shrink_case() {
  using Number = Checked_Number<Native, Extended_Number_Policy>;
  DB_Row<Number> row(5, 9);
  fill(row, {-7, 0, 3, -11, 19});
  row.shrink(2);
  if (!matches(row, {-7, 0})) {
    return false;
  }
  row.expand_within_capacity(5);
  if (row.size() != 5 || row[0] != -7 || row[1] != 0) {
    return false;
  }
  for (dimension_type i = 2; i != 5; ++i) {
    if (!is_plus_infinity(row[i])) {
      return false;
    }
  }
  row.shrink(0);
  row.expand_within_capacity(3);
  for (dimension_type i = 0; i != 3; ++i) {
    if (!is_plus_infinity(row[i])) {
      return false;
    }
  }
  fill(row, {2, -5, 7});
  return matches(row, {2, -5, 7});
}

/*!
  @verifies PPL-SPEC-000654
*/
template <typename Native>
bool
native_assignment_case() {
  using Number = Checked_Number<Native, Extended_Number_Policy>;
  DB_Row<Number> destination;
  {
    DB_Row<Number> source(4, 7);
    fill(source, {-2, 3, 0, 13});
    destination = source;
    assign_r(source[3], -17, ROUND_NOT_NEEDED);
    if (!matches(source, {-2, 3, 0, -17}) ||
        !matches(destination, {-2, 3, 0, 13})) {
      return false;
    }
  }
  destination.shrink(3);
  return matches(destination, {-2, 3, 0});
}

/*!
  @verifies PPL-SPEC-000653
  @verifies PPL-SPEC-000656
*/
template <typename Native>
bool
native_empty_case() {
  using Number = Checked_Number<Native, Extended_Number_Policy>;
  // Positive explicit capacity supports the one-element-tail fallback too.
  const DB_Row<Number> empty(0, 3);
  DB_Row<Number> destination(2, 4);
  fill(destination, {31, -37});
  destination = empty;
  DB_Row<Number> copy(destination, 3);
  if (!matches(copy, {}) || !matches(destination, {}) ||
      !matches(empty, {})) {
    return false;
  }
  copy.expand_within_capacity(2);
  if (copy.size() != 2 || !is_plus_infinity(copy[0]) ||
      !is_plus_infinity(copy[1])) {
    return false;
  }
  fill(copy, {-41, 43});
  return matches(copy, {-41, 43}) && matches(destination, {}) &&
         matches(empty, {});
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#define RUN_NATIVE_CASE(helper)                                              \
  do {                                                                       \
    bool ok = true;                                                          \
    RUN_FLOAT(helper, ok);                                                   \
    RUN_DOUBLE(helper, ok);                                                  \
    RUN_LONG_DOUBLE(helper, ok);                                             \
    return ok;                                                               \
  } while (false)

#if PPL_SUPPORTED_FLOAT
#define RUN_FLOAT(helper, ok) ok = helper<float>() && ok
#else // !PPL_SUPPORTED_FLOAT
#define RUN_FLOAT(helper, ok) (void)(ok)
#endif // !PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
#define RUN_DOUBLE(helper, ok) ok = helper<double>() && ok
#else // !PPL_SUPPORTED_DOUBLE
#define RUN_DOUBLE(helper, ok) (void)(ok)
#endif // !PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
#define RUN_LONG_DOUBLE(helper, ok) ok = helper<long double>() && ok
#else // !PPL_SUPPORTED_LONG_DOUBLE
#define RUN_LONG_DOUBLE(helper, ok) (void)(ok)
#endif // !PPL_SUPPORTED_LONG_DOUBLE
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE

/*! @verifies PPL-SPEC-000656 Checks every supported native-FP profile retains
 * only the old prefix and initializes new infinities.
 */
bool
native_shrink_destroys_only_the_suffix_and_regrowth_initializes_infinity() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  RUN_NATIVE_CASE(native_shrink_case);
#else  // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  nout << "Native-FP body inactive: no configured supported native type.\n";
  return true;
#endif // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
}

/*! @verifies PPL-SPEC-000654 Checks independent native-FP assignments across
 * source mutation/destruction.
 */
bool
native_assignments_survive_source_mutation_and_destruction() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  RUN_NATIVE_CASE(native_assignment_case);
#else  // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  nout << "Native-FP body inactive: no configured supported native type.\n";
  return true;
#endif // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
}

/*! @verifies PPL-SPEC-000653 Checks constructed empty copies retain
   independent ownership.
    @verifies PPL-SPEC-000656 Checks infinity regrowth does not change another
   owner.
*/
bool
native_empty_copies_regrow_without_affecting_other_owners() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  RUN_NATIVE_CASE(native_empty_case);
#else  // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  nout << "Native-FP body inactive: no configured supported native type.\n";
  return true;
#endif // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
}

#undef RUN_NATIVE_CASE
#undef RUN_FLOAT
#undef RUN_DOUBLE
#undef RUN_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000654
  @verifies PPL-SPEC-000658
*/
memory_size_type
known_integer_row_bytes(const Integer_Row& row, dimension_type capacity) {
  using Impl = typename DB_Row_Impl_Handler<Integer_Number>::Impl;
  memory_size_type expected =
    sizeof(Integer_Row) + sizeof(Impl) + capacity * sizeof(Integer_Number);
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
  expected -= sizeof(Integer_Number);
#endif // !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
  for (const Integer_Number& value : row) {
    expected += external_memory_in_bytes(value);
  }
  return expected;
}

/*! @verifies PPL-SPEC-000658 Checks known-capacity storage and live integer
 * payload accounting.
 */
bool
explicit_row_capacity_accounts_for_storage_and_live_coefficients() {
  const dimension_type capacity = 7;
  Integer_Row row(3, capacity);
  fill(row, {1, -2, 3});
  if (row.total_memory_in_bytes(capacity) !=
      known_integer_row_bytes(row, capacity)) {
    return false;
  }
  mpz_class large(1);
  large <<= 257;
  large += 37;
  assign_r(row[1], large, ROUND_NOT_NEEDED);
  if (row.total_memory_in_bytes(capacity) !=
      known_integer_row_bytes(row, capacity)) {
    return false;
  }
  row.shrink(1);
  if (!matches(row, {1}) || row.total_memory_in_bytes(capacity) !=
                              known_integer_row_bytes(row, capacity)) {
    return false;
  }
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
  const Integer_Number* const physical_first = &row[0];
#endif
  row.shrink(0);
  return row.size() == 0
#if PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
         && row.total_memory_in_bytes(capacity) ==
              known_integer_row_bytes(row, capacity);
#else
         && row.total_memory_in_bytes() <=
              known_integer_row_bytes(row, capacity) +
                external_memory_in_bytes(*physical_first);
#endif
}

/*! @verifies PPL-SPEC-000654 Checks exact storage-owner exchange, self-swap
   and retained coefficient addresses.
    @verifies PPL-SPEC-000658 Checks exchanged rows retain their known
   physical capacities.
*/
bool
explicit_ppl_iter_swap_exchanges_owned_rows_and_known_capacities() {
  std::vector<Integer_Row> rows;
  rows.reserve(2);
  rows.emplace_back(2, 3);
  rows.emplace_back(3, 8);
  fill(rows[0], {7, -11});
  fill(rows[1], {-13, 17, 19});
  const Integer_Number* const first_storage = &rows[0][0];
  const Integer_Number* const second_storage = &rows[1][0];
  const memory_size_type first_bytes = rows[0].total_memory_in_bytes(3);
  const memory_size_type second_bytes = rows[1].total_memory_in_bytes(8);
  // Number is non-deducible in the nested vector-iterator parameter type.
  Parma_Polyhedra_Library::iter_swap<Integer_Number>(rows.begin(),
                                                     rows.begin() + 1);
  if (!matches(rows[0], {-13, 17, 19}) || !matches(rows[1], {7, -11}) ||
      &rows[0][0] != second_storage || &rows[1][0] != first_storage ||
      rows[0].total_memory_in_bytes(8) != second_bytes ||
      rows[1].total_memory_in_bytes(3) != first_bytes) {
    return false;
  }
  Parma_Polyhedra_Library::iter_swap<Integer_Number>(rows.begin(),
                                                     rows.begin());
  rows[0].shrink(1);
  return matches(rows[0], {-13}) && matches(rows[1], {7, -11}) &&
         &rows[0][0] == second_storage && &rows[1][0] == first_storage &&
         rows[0].total_memory_in_bytes(8) ==
           known_integer_row_bytes(rows[0], 8) &&
         rows[1].total_memory_in_bytes(3) == first_bytes;
}

/*!
  @verifies PPL-SPEC-000658
*/
template <typename Raw>
memory_size_type
scalar_owned_payload(const Raw& value) {
  if constexpr (std::is_same<Raw, mpz_class>::value) {
    return memory_size_type(value.get_mpz_t()[0]._mp_alloc) *
           sizeof(mp_limb_t);
  } else if constexpr (std::is_same<Raw, mpq_class>::value) {
    return memory_size_type(value.get_num_mpz_t()[0]._mp_alloc +
                            value.get_den_mpz_t()[0]._mp_alloc) *
           sizeof(mp_limb_t);
  } else {
    (void)value;
    return 0;
  }
}

/*!
  @verifies PPL-SPEC-000658
*/
template <typename Raw>
bool
physical_first_payload_case() {
  using Number = Checked_Number<Raw, Extended_Number_Policy>;
  using Row = DB_Row<Number>;
  using Impl = typename DB_Row_Impl_Handler<Number>::Impl;
  for (dimension_type capacity :
       {dimension_type(1), dimension_type(3), dimension_type(7)}) {
    Row row(1, capacity);
    if constexpr (std::is_same<Raw, mpz_class>::value) {
      mpz_class value(1);
      value <<= 513;
      value += 17;
      row[0].raw_value() = value;
    } else if constexpr (std::is_same<Raw, mpq_class>::value) {
      mpz_class numerator(1);
      numerator <<= 513;
      mpq_class value(numerator, 17);
      value.canonicalize();
      row[0].raw_value() = value;
    } else {
      assign_r(row[0], 17, ROUND_NOT_NEEDED);
    }
    const memory_size_type payload = scalar_owned_payload(row[0].raw_value());
    const memory_size_type backing = sizeof(Impl) + capacity * sizeof(Number)
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
                                     - sizeof(Number)
#endif
      ;
    if (row.external_memory_in_bytes(capacity) != backing + payload ||
        row.total_memory_in_bytes(capacity) !=
          sizeof(Row) + backing + payload) {
      return false;
    }
    row.shrink(0);
    const memory_size_type expected = backing
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
                                      + payload
#endif
      ;
    if (row.size() != 0 || !row.OK(0, capacity) ||
        row.external_memory_in_bytes(capacity) != expected ||
        row.total_memory_in_bytes(capacity) != sizeof(Row) + expected) {
      return false;
    }
    row.expand_within_capacity(1);
    if (!is_plus_infinity(row[0])) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000658 Checks exact backing and GMP limb counts after
    shrink-to-zero under both configured physical-tail lifetimes. */
bool
shrunk_rows_count_physically_live_payload() {
  bool good = physical_first_payload_case<mpz_class>() &&
              physical_first_payload_case<mpq_class>() &&
              physical_first_payload_case<int>();
#if PPL_SUPPORTED_FLOAT
  good = physical_first_payload_case<float>() && good;
#endif
#if PPL_SUPPORTED_DOUBLE
  good = physical_first_payload_case<double>() && good;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  good = physical_first_payload_case<long double>() && good;
#endif
  return good;
}

/*!
  @verifies PPL-SPEC-001197
*/
template <typename T>
struct Upward_Construction_Policy : Extended_Number_Policy {
  inline static unsigned calls = 0;
  inline static bool reject = false;

  /*!
    @verifies PPL-SPEC-001197
  */
  static void
  handle_result(Result) {
    ++calls;
    if (reject) {
      throw std::runtime_error("row construction handler");
    }
  }
};

/*!
  @verifies PPL-SPEC-001197
*/
template <typename To>
bool
upward_checked_row_type() {
  using Source_Policy = Upward_Construction_Policy<mpq_class>;
  using To_Policy = Upward_Construction_Policy<To>;
  using Source_Number = Checked_Number<mpq_class, Source_Policy>;
  using To_Number = Checked_Number<To, To_Policy>;

  struct Restore {
    ~Restore() {
      Source_Policy::reject = false;
      To_Policy::reject = false;
    }
  } restore;

  for (dimension_type count :
       {dimension_type(0), dimension_type(1), dimension_type(4)}) {
    DB_Row<To_Number> destination;
    {
      Source_Policy::reject = false;
      To_Policy::reject = false;
      DB_Row<Source_Number> source(count, count + 2);
      const mpq_class values[] = {mpq_class(1, 3), mpq_class(2, 3),
                                  mpq_class(-3, 2)};
      for (dimension_type i = 0; i < count; ++i) {
        if (i == 3) {
          assign_r(source[i], PLUS_INFINITY, ROUND_IGNORE);
        } else {
          source[i].raw_value() = values[i];
        }
      }
      Source_Policy::calls = 0;
      To_Policy::calls = 0;
      Source_Policy::reject = true;
      To_Policy::reject = true;
      destination.construct_upward_approximation(source, count + 3);
      if (destination.size() != count || Source_Policy::calls != 0 ||
          To_Policy::calls != 0 || source.size() != count) {
        return false;
      }
      for (dimension_type i = 0; i < count; ++i) {
        if (i == 3) {
          if (!is_plus_infinity(source[i]) ||
              !is_plus_infinity(destination[i])) {
            return false;
          }
        } else {
          const To expected = [&] {
            if constexpr (std::is_same_v<To, mpq_class>) {
              return To(values[i]);
            } else {
              return To(i == 2 ? -1 : 1);
            }
          }();
          if (source[i].raw_value() != values[i] ||
              destination[i].raw_value() != expected) {
            return false;
          }
        }
      }
      if (count) {
        source[0].raw_value() = 71;
      }
    }
    if (count) {
      if constexpr (std::is_same_v<To, mpq_class>) {
        if (destination[0].raw_value() != mpq_class(1, 3)) {
          return false;
        }
      } else if (destination[0].raw_value() != To(1)) {
        return false;
      }
      assign_r(destination[0], 7, ROUND_NOT_NEEDED);
      if (destination[0].raw_value() != To(7)) {
        return false;
      }
    }
    if (Source_Policy::calls != 0 || To_Policy::calls != 0) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001197 Checks complete checked coefficients through
    upward row conversion, including empty and singleton extents, finite and
    special sources, independent owned payload, replacement and destruction.
 */
bool
upward_rows_construct_complete_checked_coefficients() {
  return upward_checked_row_type<int>() &&
         upward_checked_row_type<mpz_class>() &&
         upward_checked_row_type<mpq_class>();
}

} // namespace

BEGIN_MAIN
DO_TEST(
  integer_assignment_replaces_dimensions_and_owns_independent_coefficients);
DO_TEST(integer_assignment_survives_large_source_destruction);
DO_TEST(
  preconstructed_assignment_supports_fresh_construction_without_size_queries);
DO_TEST(
  native_shrink_destroys_only_the_suffix_and_regrowth_initializes_infinity);
DO_TEST(native_assignments_survive_source_mutation_and_destruction);
DO_TEST(native_empty_copies_regrow_without_affecting_other_owners);
DO_TEST(explicit_row_capacity_accounts_for_storage_and_live_coefficients);
DO_TEST(explicit_ppl_iter_swap_exchanges_owned_rows_and_known_capacities);
DO_TEST(shrunk_rows_count_physically_live_payload);
DO_TEST(upward_rows_construct_complete_checked_coefficients);
END_MAIN
