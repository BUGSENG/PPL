/* Test some functionality of class Linear_System.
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
#include "files.hh"
#include "swapping_sort_templates.hh"
#include <fstream>
#include <vector>

namespace {

bool
randomized_linear_system_serialization_roundtrip() {
  const char* data_file = "linearsystem1.dat";

  Variable A(0);
  Variable B(1);

#if 0
  // Using this seed and the checked 8-bit integer coefficients,
  // the random number generator produces the minimum value during
  // the following computations.
  unsigned long problematic_seed = 1141853716;
  Random_Number_Generator rng(problematic_seed);
#else
  Random_Number_Generator rng;
#endif

#define ROWS 7
#define COLS 3

  Linear_System<Constraint> ls1(NOT_NECESSARILY_CLOSED, DENSE);
  for (dimension_type rowi = 0; rowi < ROWS; ++rowi) {
    Linear_Expression e;
    e.set_space_dimension(COLS - 1);
    for (dimension_type col = 0; col < COLS; ++col) {
      Coefficient c;
      rng.get(c, 0);
      // The following workaround is to avoid trivial positive overflows
      // when using bounded coefficients.
      if (std::numeric_limits<Coefficient>::is_bounded
          && c == std::numeric_limits<Coefficient>::min())
        // Here the randomly generated coefficients is equal to the
        // allowed minimum value for a signed integer data type that
        // might adopt the 2's complement representation
        // (e.g., -128 for 8 bit signed integers).
        // Thus, it would cause a positive overflow during the normalization
        // of the Linear_Row, because the GCD computation will try to negate
        // such a coefficient.
        // To avoid the problem, we simply increment the coefficient.
        ++c;

      if (col == 0)
        e += c;
      else
        add_mul_assign(e, c, Variable(col - 1));
    }

    ls1.insert(e > 0);

    using std::fstream;
    using std::ios_base;
    fstream f;
    open(f, data_file, ios_base::out);
    ls1.ascii_dump(f);
    close(f);

    open(f, data_file, ios_base::in);
    Linear_System<Constraint> ls2(NECESSARILY_CLOSED, DENSE);
    ls2.ascii_load(f);
    close(f);

    if (ls1 == ls2)
      continue;

    nout << "Linear_System<Constraint>::ascii_dump/load test failed." << endl
         << "m1.ascii_dump() gives" << endl;
    ls1.ascii_dump(nout);
    nout << "m2.ascii_dump() gives" << endl;
    ls2.ascii_dump(nout);

    return false;
  }
  return true;
}

struct Sort_Cancelled : public Throwable {
  void throw_me() const override {
    throw *this;
  }
};

struct Restore_Abandon_Flag {
  const Throwable* saved;

  Restore_Abandon_Flag()
    : saved(abandon_expensive_computations) {
    abandon_expensive_computations = nullptr;
  }

  ~Restore_Abandon_Flag() {
    abandon_expensive_computations = saved;
  }
};

bool
check_sort_cancellation(unsigned num_rows, unsigned cancel_at,
                        bool initially_cancelled) {
  using namespace Parma_Polyhedra_Library::Implementation;
  typedef std::vector<unsigned> Rows;
  const bool expect_cancellation = initially_cancelled || cancel_at != 0;
  Sort_Cancelled throwable;
  Restore_Abandon_Flag restore;
  Rows rows(num_rows);
  Bit_Matrix saturation(num_rows, 13);
  for (unsigned i = 0; i != num_rows; ++i) {
    // Reverse order; the normal control has two copies of each value.
    rows[i] = expect_cancellation ? num_rows - 1 - i : (num_rows - 1 - i)/2;
    for (unsigned bit = 0; bit != 13; ++bit) {
      if (((rows[i] + 1) & (1U << bit)) != 0)
        saturation[i].set(bit);
    }
  }
  const Rows saved_rows(rows);
  const Bit_Matrix saved_saturation(saturation);
  unsigned comparisons = 0;
  unsigned unique_comparisons = 0;
  const auto less = [&](unsigned x, unsigned y) {
    if (++comparisons == cancel_at)
      abandon_expensive_computations = &throwable;
    return x < y;
  };
  const auto equal = [&](Rows::size_type i, Rows::size_type j) {
    ++unique_comparisons;
    return rows[i] == rows[j];
  };
  typedef Indirect_Sort_Compare<Rows, decltype(less)> Sort_Compare;
  if (initially_cancelled)
    abandon_expensive_computations = &throwable;
  bool cancelled = false;
  Rows::size_type duplicates = 0;
  try {
    duplicates = indirect_sort_and_unique(
      rows.size(), Sort_Compare(rows, 0, less), equal,
      Indirect_Swapper2<Rows, Bit_Matrix>(rows, saturation));
  }
  catch (const Sort_Cancelled&) {
    cancelled = true;
  }
  abandon_expensive_computations = nullptr;
  if (rows.size() != num_rows || saturation.num_rows() != num_rows
      || saturation.num_columns() != 13 || !saturation.OK())
    return false;
  if (expect_cancellation) {
    // No caller-owned row or saturation entry may change before cancellation.
    const bool timely = initially_cancelled ? comparisons == 0
      : comparisons >= cancel_at
        && comparisons < (num_rows == 4096 ? 4096U : 1024U);
    return cancelled && timely && unique_comparisons == 0
      && rows == saved_rows && saturation == saved_saturation;
  }
  if (cancelled || duplicates != num_rows/2 || unique_comparisons == 0)
    return false;
  for (unsigned i = 0; i != num_rows/2; ++i) {
    if (rows[i] != i || saturation[i] != saved_saturation[num_rows - 1 - 2*i])
      return false;
  }
  return true;
}

bool
sort_cancellation_preserves_rows() {
  bool ok = true;
  // Long sorts must poll while comparing; short sorts must check before swaps.
  ok &= check_sort_cancellation(4096, 5, false);
  ok &= check_sort_cancellation(16, 5, false);
  ok &= check_sort_cancellation(16, 0, true);
  ok &= check_sort_cancellation(16, 0, false);
  return ok;
}


// Distinct labelled rows make the surviving processed and pending multisets
// observable without depending on the order chosen by the fast erasure path.
template <typename Row>
struct Labelled_Row;

template <>
struct Labelled_Row<Constraint> {
  static Constraint make(const dimension_type label) {
    return Variable(0) >= Coefficient(label);
  }
};

template <>
struct Labelled_Row<Generator> {
  static Generator make(const dimension_type label) {
    return point(Coefficient(label)*Variable(0));
  }
};

template <typename Row>
bool
check_range_removal(const Representation representation,
                    const dimension_type count,
                    const dimension_type boundary,
                    const dimension_type first,
                    const dimension_type last,
                    const bool sorted, const bool keep_sorted) {
  typedef Linear_System<Row> System;
  System rows(NECESSARILY_CLOSED, representation);
  if (!sorted) {
    rows.set_sorted(false);
  }
  for (dimension_type i = 0; i != boundary; ++i) {
    // Interleave low/high labels in the unknown-order case.  For at least
    // three processed rows this is neither increasing nor decreasing.
    const dimension_type label = sorted ? i + 1
      : i % 2 == 0 ? i/2 + 1 : boundary - i/2;
    rows.insert(Labelled_Row<Row>::make(label));
  }
  if (sorted) {
    rows.sort_rows();
  }
  for (dimension_type i = boundary; i != count; ++i) {
    rows.insert_pending(Labelled_Row<Row>::make(i + 1));
  }
  // The ordinary copy constructor intentionally processes pending rows.
  const System before(rows, typename System::With_Pending());
  if (!before.OK() || before.num_rows() != count
      || before.first_pending_row() != boundary) {
    return false;
  }

  const dimension_type removed = last - first;
  const dimension_type expected_boundary = first >= boundary
    ? boundary : boundary - removed;
  std::vector<Row> expected_processed;
  std::vector<Row> expected_pending;
  for (dimension_type i = 0; i != count; ++i) {
    if (i < first || i >= last) {
      if (i < boundary) {
        expected_processed.push_back(before[i]);
      }
      else {
        expected_pending.push_back(before[i]);
      }
    }
  }
  const std::vector<Row> ordered_processed(expected_processed);
  rows.remove_rows(first, last, keep_sorted);
  bool ok = rows.num_rows() == count - removed
    && rows.first_pending_row() == expected_boundary && rows.OK();
  if (ok && sorted && keep_sorted) {
    ok = rows.is_sorted();
    for (dimension_type i = 0; ok && i != expected_boundary; ++i) {
      ok = rows[i].is_equal_to(ordered_processed.at(i));
    }
  }
  // Match each retained row exactly once in its original status class.
  for (dimension_type i = 0; ok && i != rows.num_rows(); ++i) {
    std::vector<Row>& expected = i < expected_boundary
      ? expected_processed : expected_pending;
    bool found = false;
    for (auto j = expected.begin(); j != expected.end(); ++j) {
      if (rows[i].is_equal_to(*j)) {
        expected.erase(j);
        found = true;
        break;
      }
    }
    ok = found;
  }
  ok = ok && expected_processed.empty() && expected_pending.empty();
  if (!ok) {
    nout << "range removal: representation=" << representation
         << ", rows=" << count << ", processed=" << boundary
         << ", range=[" << first << ',' << last << ")"
         << ", sorted=" << sorted << ", keep_sorted=" << keep_sorted
         << ", remaining rows=" << rows.num_rows()
         << ", remaining processed=" << rows.first_pending_row() << endl;
  }
  return ok;
}

template <typename Row>
bool
uniform_status_range_removals(const bool pending) {
  unsigned checks = 0;
  for (const Representation representation : {DENSE, SPARSE}) {
    for (dimension_type count = 0; count != 9; ++count) {
      for (dimension_type boundary = 0; boundary <= count; ++boundary) {
        for (dimension_type first = 0; first <= count; ++first) {
          for (dimension_type last = first; last <= count; ++last) {
            // The range overload requires a single pending status.
            if ((first < boundary && last > boundary)
                || (first >= boundary) != pending) {
              continue;
            }
            for (const bool sorted : {false, true}) {
              for (const bool keep_sorted : {false, true}) {
                if (!check_range_removal<Row>(representation, count, boundary,
                                               first, last, sorted,
                                               keep_sorted)) {
                  return false;
                }
                ++checks;
              }
            }
          }
        }
      }
    }
  }
  nout << "checked " << checks << " uniform-status row ranges" << endl;
  return true;
}

bool
constraint_pending_range_removals() {
  return uniform_status_range_removals<Constraint>(true);
}

bool
generator_pending_range_removals() {
  return uniform_status_range_removals<Generator>(true);
}

bool
constraint_processed_range_removals() {
  return uniform_status_range_removals<Constraint>(false);
}

bool
generator_processed_range_removals() {
  return uniform_status_range_removals<Generator>(false);
}

} // namespace

BEGIN_MAIN
  DO_TEST(randomized_linear_system_serialization_roundtrip);
  DO_TEST(sort_cancellation_preserves_rows);
  DO_TEST(constraint_pending_range_removals);
  DO_TEST(generator_pending_range_removals);
  DO_TEST(constraint_processed_range_removals);
  DO_TEST(generator_processed_range_removals);
END_MAIN
