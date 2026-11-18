/* Raw-row iterator identity and callback support histories.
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
#include <algorithm>
#include <sstream>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000298
  @verifies PPL-SPEC-000302
*/
using Values = std::vector<long>;

/*!
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000298
  @verifies PPL-SPEC-000302
*/
template <typename Row>
Row
row_from(const Values& values, unsigned zero_pattern) {
  Row row(values.size());
  for (dimension_type i = 0; i < values.size(); ++i) {
    if (values[i] != 0 || zero_pattern == 1 ||
        (zero_pattern == 2 && i % 2 == 0) ||
        (zero_pattern == 3 && i % 2 != 0)) {
      row.insert(i, Coefficient(values[i]));
    }
  }
  return row;
}

/*!
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000298
  @verifies PPL-SPEC-000302
*/
template <typename Row>
bool
matches(const Row& row, const Values& expected) {
  if (!row.OK() || row.size() != expected.size()) {
    return false;
  }
  for (dimension_type i = 0; i < expected.size(); ++i) {
    if (row.get(i) != expected[i]) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000297
*/
struct Keep {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient&) const {
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Zero {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& value) const {
    value = 0;
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Product {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& value,
             Coefficient_traits::const_reference other) const {
    value *= other;
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Product_After_Increment {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& value,
             Coefficient_traits::const_reference other) const {
    Coefficient factor(other);
    ++factor;
    value *= factor;
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Difference {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& value,
             Coefficient_traits::const_reference other) const {
    value -= other;
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Sum {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& value,
             Coefficient_traits::const_reference other) const {
    value += other;
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Copy {
  /*! \brief
    Copy a coefficient through the row-copy callback.

    \param[out] value
    Destination coefficient.

    \param other
    Source coefficient to assign.

    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& value,
             Coefficient_traits::const_reference other) const {
    value = other;
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Copy_Negated {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& value,
             Coefficient_traits::const_reference other) const {
    neg_assign(value, other);
  }
};

/*! @verifies PPL-SPEC-000289 Checks owner and index independently in mutable
 * and const iterator equality. */
bool
iterator_owner_and_position_identity() {
  for (dimension_type size :
       {dimension_type(0), dimension_type(1), dimension_type(5)}) {
    Dense_Row first(size), second(size);
    const Dense_Row& cfirst = first;
    const Dense_Row& csecond = second;
    if (first.begin() == second.begin() || first.end() == second.end() ||
        !(first.begin() != second.begin()) ||
        cfirst.begin() == csecond.begin() || cfirst.end() == csecond.end() ||
        !(cfirst.begin() != csecond.begin())) {
      return false;
    }
    auto position = first.begin();
    Dense_Row::const_iterator converted(position);
    if (position != first.begin() || converted != cfirst.begin()) {
      return false;
    }
    if (size != 0) {
      if (position == first.end() || converted == cfirst.end()) {
        return false;
      }
      ++position;
      ++converted;
      if (position.index() != 1 || converted.index() != 1) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000297
*/
template <typename Row>
bool
callback_histories() {
  const Values inputs[] = {{},
                           {0},
                           {1},
                           {-1},
                           {0, 1, 0, -2, 3, 0, 2},
                           {1, 0, -1, 0, -3, 0, 0},
                           {0, 0, 2, -2, 0, 1, 0},
                           {0, 0, 0, 0, 0, 0, 0}};
  for (const Values& left : inputs) {
    for (const Values& right : inputs) {
      if (left.size() != right.size()) {
        continue;
      }
      for (unsigned zeros_left = 0; zeros_left < 4; ++zeros_left) {
        for (unsigned zeros_right = 0; zeros_right < 4; ++zeros_right) {
          const Row source = row_from<Row>(right, zeros_right);
          for (unsigned operation = 0; operation < 4; ++operation) {
            Row target = row_from<Row>(left, zeros_left);
            Values expected(left.size());
            for (dimension_type i = 0; i < expected.size(); ++i) {
              expected[i] = operation == 0   ? left[i] * right[i]
                            : operation == 1 ? left[i] * (right[i] + 1)
                            : operation == 2 ? left[i] - right[i]
                                             : left[i] + right[i];
            }
            if (operation == 0) {
              target.combine_needs_first(source, Zero(), Product());
            } else if (operation == 1) {
              target.combine_needs_first(source, Keep(),
                                         Product_After_Increment());
            } else if (operation == 2) {
              target.combine(source, Keep(), Difference(), Copy_Negated());
            } else {
              target.combine_needs_second(source, Sum(), Copy());
            }
            if (!matches(target, expected) || !matches(source, right)) {
              return false;
            }
          }
        }
      }
    }
  }
  for (const Values& entry : inputs) {
    for (unsigned zeros = 0; zeros < 4; ++zeros) {
      for (unsigned operation = 0; operation < 3; ++operation) {
        Row target = row_from<Row>(entry, zeros);
        Values expected(entry.size());
        for (dimension_type i = 0; i < expected.size(); ++i) {
          expected[i] = operation == 0   ? entry[i] * entry[i]
                        : operation == 1 ? entry[i] * (entry[i] + 1)
                        : operation == 2 ? 0
                                         : 2 * entry[i];
        }
        if (operation == 0) {
          target.combine_needs_first(target, Zero(), Product());
        } else if (operation == 1) {
          target.combine_needs_first(target, Keep(),
                                     Product_After_Increment());
        } else {
          target.combine(target, Keep(), Difference(), Copy_Negated());
        }
        if (!matches(target, expected)) {
          return false;
        }
      }
    }
  }
  for (const Values& entry : inputs) {
    Row target = row_from<Row>(entry, 0);
    Values expected(entry);
    for (long& value : expected) {
      value *= 2;
    }
    target.combine_needs_second(target, Sum(), Copy());
    if (!matches(target, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000297 Checks callback cancellation, explicit stored
 * zeroes, tails and self-operand entry values. */
bool
sparse_callback_support_histories() {
  return callback_histories<Sparse_Row>();
}

/*! @verifies PPL-SPEC-000297 Checks the same independently computed callback
 * vectors in dense storage. */
bool
dense_callback_support_histories() {
  return callback_histories<Dense_Row>();
}

/*! @verifies PPL-SPEC-000298 Checks sparse member arithmetic across direct
 * insertion and tree-rebuild support patterns. */
bool
sparse_member_combination_support_thresholds() {
  for (unsigned pattern = 0; pattern < 4; ++pattern) {
    Values left(128), right(128);
    left[10] = 2;
    left[30] = -2;
    left[60] = 3;
    left[90] = 1;
    right[10] = 4;
    right[30] = 2;
    if (pattern == 0) {
      right[5] = 1;
      right[40] = 3;
      right[120] = -1;
    } else if (pattern == 1) {
      right[5] = 1;
      right[40] = 3;
      right[80] = -1;
    } else if (pattern == 2) {
      for (dimension_type i = 0; i < right.size(); i += 3) {
        right[i] = 1;
      }
    }
    for (const auto& scalars :
         {std::pair<long, long>{2, -1}, {2, 3}, {-2, 3}}) {
      Sparse_Row target = row_from<Sparse_Row>(left, 0);
      const Sparse_Row source = row_from<Sparse_Row>(right, 0);
      Values expected(left.size());
      for (dimension_type i = 0; i < expected.size(); ++i) {
        expected[i] = scalars.first * left[i] + scalars.second * right[i];
      }
      target.linear_combine(source, Coefficient(scalars.first),
                            Coefficient(scalars.second));
      if (!matches(target, expected) || !matches(source, right)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000302 Checks each ordinary sparse entry-token
 * rejection and subsequent valid replacement. */
bool
sparse_ascii_entry_token_rejection() {
  for (const char* malformed :
       {"size 4", "size 4 elements 1", "size 4 elements 1 X",
        "size 4 elements 1 [", "size 4 elements 1 [ 2",
        "size 4 elements 1 [ 2 X",
        "size 4 elements 1 [ 2 ]=", "size 4 elements 1 [ 2 ]= nope"}) {
    Sparse_Row row = row_from<Sparse_Row>(Values{1, 0, -2, 3}, 1);
    std::istringstream bad(malformed);
    if (row.ascii_load(bad)) {
      return false;
    }
    std::istringstream good("size 4 elements 2 [ 0 ]= 2 [ 3 ]= -1");
    if (!row.ascii_load(good) || !matches(row, Values{2, 0, 0, -1})) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(iterator_owner_and_position_identity);
DO_TEST(sparse_callback_support_histories);
DO_TEST(dense_callback_support_histories);
DO_TEST(sparse_member_combination_support_thresholds);
DO_TEST(sparse_ascii_entry_token_rejection);
END_MAIN
