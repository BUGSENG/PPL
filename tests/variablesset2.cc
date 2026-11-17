/* Test the Variables_Set class.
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

#include "ppl_test.hh"
#include <vector>
#include <string>
#include <sstream>
#include <array>
#include <set>

namespace {

/**
 * @verifies PPL-SPEC-000022
 * @verifies PPL-SPEC-000023
 */
bool
variable_set_range_and_insertions_form_complete_interval() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);

  Variables_Set v_set(A, F);
  v_set.insert(C);
  v_set.insert(B);
  v_set.insert(G);

  Variables_Set known_result(A, G);

  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << "*** v_set ***" << endl << v_set << endl;
  nout << "*** known_result ***" << endl << known_result << endl;

  return v_set == known_result;
}

/**
 * @verifies PPL-SPEC-000022
 */
bool
reversed_variable_range_is_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);

  Variables_Set v_set(F, A);

  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << "*** v_set ***" << endl << v_set << endl;

  return v_set.empty();
}

/**
 * @verifies PPL-SPEC-000022
 */
bool
empty_iterator_range_constructs_empty_variable_set() {
  Variable first(Variable::max_space_dimension()-1);
  Variable last(0);

  Variables_Set v_set(first, last);

  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << "*** v_set ***" << endl << v_set << endl;

  return v_set.empty();
}

/**
 * @verifies PPL-SPEC-000023
 */
bool
variable_set_standard_union_difference_intersection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);
  Variable H(7);
  Variable I(8);

  Variables_Set vs1(A, C);
  Variables_Set vs2(C, I);

  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << "*** vs1 ***" << endl << vs1 << endl;
  nout << "*** vs2 ***" << endl << vs2 << endl;

  Variables_Set vs_union;
  Variables_Set vs_difference;
  Variables_Set vs_intersection;

  std::set_union(vs1.begin(), vs1.end(),
                 vs2.begin(), vs2.end(),
                 std::inserter(vs_union, vs_union.begin()));
  nout << "*** vs_union ***" << endl << vs_union << endl;
  if (vs_union != Variables_Set(A, I))
    return false;

  std::set_difference(vs1.begin(), vs1.end(),
                      vs2.begin(), vs2.end(),
                      std::inserter(vs_difference, vs_difference.begin()));
  nout << "*** vs_difference ***" << endl << vs_difference << endl;
  if (vs_difference != Variables_Set(A, B))
    return false;

  std::set_intersection(vs1.begin(), vs1.end(),
                        vs2.begin(), vs2.end(),
                        std::inserter(vs_intersection,
                                      vs_intersection.begin()));
  nout << "*** vs_intersection ***" << endl << vs_intersection << endl;
  if (vs_intersection != Variables_Set(C))
    return false;

  return true;
}


/**
 * @verifies PPL-SPEC-000024
 */
bool
variable_set_space_dimension_tracks_largest_index() {
  Variable A(0);

  Variables_Set v_set;

  if (!v_set.empty())
    return false;

  v_set.insert(Variable(A));
  if (v_set.space_dimension() != 1)
    return false;

  v_set.insert(Variable(Variable::max_space_dimension()-1));

  using namespace Parma_Polyhedra_Library::IO_Operators;
  nout << "*** v_set ***" << endl << v_set << endl;

  return v_set.space_dimension() == Variable::max_space_dimension();
}

/*!
  @verifies PPL-SPEC-000021
  @verifies PPL-SPEC-000029
*/
memory_size_type
variable_index_payload_lower_bound(dimension_type count) {
  // Distinct owned indices need this payload, allowing the entire object to
  // hold indices inline. This does not assume any particular tree layout.
  const memory_size_type payload = count * sizeof(dimension_type);
  return payload > sizeof(Variables_Set) ? payload - sizeof(Variables_Set) : 0;
}

/**
 * @verifies PPL-SPEC-000021
 * @verifies PPL-SPEC-000029
 */
bool
variables_set_owned_memory_and_independent_copies() {
  constexpr dimension_type count = 513;
  Variables_Set donor(Variable(0), Variable(count - 1));
  const Variables_Set copy(donor);
  const memory_size_type minimum = variable_index_payload_lower_bound(count);
  if (donor.external_memory_in_bytes() < minimum
      || copy.external_memory_in_bytes() < minimum
      || donor.total_memory_in_bytes()
         != sizeof(donor) + donor.external_memory_in_bytes()
      || copy.total_memory_in_bytes()
         != sizeof(copy) + copy.external_memory_in_bytes())
    return false;
  donor.clear();
  donor.insert(Variable(3));
  if (donor.size() != 1 || *donor.begin() != 3
      || copy.size() != count || copy.space_dimension() != count
      || copy.external_memory_in_bytes() < minimum)
    return false;
  dimension_type expected = 0;
  for (dimension_type index : copy) {
    if (index != expected++)
      return false;
  }
  return donor.OK() && copy.OK();
}

/**
 * @verifies PPL-SPEC-000025
 * @verifies PPL-SPEC-000029
 */
bool
variables_set_memory_swap_and_empty_history() {
  Variables_Set large(Variable(0), Variable(256));
  Variables_Set small(Variable(7));
  const memory_size_type large_bytes = large.external_memory_in_bytes();
  const memory_size_type small_bytes = small.external_memory_in_bytes();
  large.swap(small);
  if (large.size() != 1 || *large.begin() != 7 || small.size() != 257
      || large.external_memory_in_bytes() != small_bytes
      || small.external_memory_in_bytes() != large_bytes)
    return false;
  small.clear();
  const Variables_Set empty;
  return small.empty() && small.space_dimension() == 0
    && small.total_memory_in_bytes()
       == sizeof(small) + small.external_memory_in_bytes()
    && empty.total_memory_in_bytes()
       == sizeof(empty) + empty.external_memory_in_bytes()
    && large.total_memory_in_bytes()
       == sizeof(large) + large.external_memory_in_bytes()
    && large.OK() && small.OK() && empty.OK();
}


/**
 * @verifies PPL-SPEC-000014
 * @verifies PPL-SPEC-000016
 */
bool
variable_comparisons_order_valid_index_boundaries() {
  const dimension_type greatest = Variable::max_space_dimension() - 1;
  const dimension_type middle = greatest / 2;
  const std::array<dimension_type, 4> indices = {{0, 1, middle, greatest}};
  const Variable::Compare compare;
  for (dimension_type left : indices) {
    for (dimension_type right : indices) {
      const Variable x(left), y(right);
      const bool expected = left < right;
      if (Parma_Polyhedra_Library::less(x, y) != expected
          || compare(x, y) != expected || !x.OK() || !y.OK())
        return false;
    }
  }
  return true;
}

/**
 * @verifies PPL-SPEC-000014
 */
bool
variable_ordered_set_deduplicates_and_retains_extremes() {
  const dimension_type greatest = Variable::max_space_dimension() - 1;
  const dimension_type middle = greatest / 2;
  std::set<Variable, Variable::Compare> axes;
  for (dimension_type id : {greatest, dimension_type(1), middle,
                           dimension_type(0), greatest, middle})
    axes.insert(Variable(id));
  const std::array<dimension_type, 4> expected = {{0, 1, middle, greatest}};
  std::size_t position = 0;
  for (const Variable axis : axes) {
    if (position == expected.size() || axis.id() != expected.at(position++))
      return false;
  }
  if (position != expected.size() || axes.count(Variable(middle)) != 1)
    return false;
  axes.erase(Variable(middle));
  const auto next = axes.lower_bound(Variable(middle));
  return axes.size() == 3 && next != axes.end()
    && next->id() == greatest && axes.begin()->id() == 0;
}

} // namespace

namespace {

/*!
  @verifies PPL-SPEC-000027
  @verifies PPL-SPEC-000028
*/
std::string
literal_variables_frame(const std::vector<unsigned>& indices,
                        const std::string& whitespace = " ") {
  std::ostringstream out;
  out << "variables(" << whitespace << indices.size() << whitespace << ')';
  for (unsigned index : indices) out << whitespace << index;
  return out.str();
}

/*!
  @verifies PPL-SPEC-000027
  @verifies PPL-SPEC-000028
*/
bool
literal_variables_payload(const Variables_Set& result,
                          const std::vector<unsigned>& indices) {
  if (!result.OK() || result.size() != indices.size()) return false;
  auto actual = result.begin();
  for (unsigned expected : indices) {
    if (actual == result.end() || *actual != expected) return false;
    ++actual;
  }
  return actual == result.end()
    && result.space_dimension() == (indices.empty() ? 0 : indices.back()+1);
}

/*!
  @verifies PPL-SPEC-000027
  @verifies PPL-SPEC-000028
*/
bool
valid_variables_frame(const std::vector<unsigned>& indices,
                      const std::string& whitespace) {
  const std::string frame = literal_variables_frame(indices, whitespace);
  Variables_Set receiver(Variable(23));
  std::istringstream input(frame + " FRAME");
  std::string sentinel;
  if (!receiver.ascii_load(input) || !literal_variables_payload(receiver, indices)
      || !(input >> sentinel) || sentinel != "FRAME") return false;
  std::ostringstream dumped;
  receiver.ascii_dump(dumped);
  Variables_Set copied;
  std::istringstream second(dumped.str() + " FRAME");
  return copied.ascii_load(second) && literal_variables_payload(copied, indices)
    && (second >> sentinel) && sentinel == "FRAME";
}

/**
 * @verifies PPL-SPEC-000027
 * @verifies PPL-SPEC-000028
 */
bool
empty_variable_set_machine_frames_replace_a_nonempty_receiver() {
  for (const std::string& whitespace : {std::string(" "), std::string("\n"),
                                        std::string("\t \n")}) {
    if (!valid_variables_frame({}, whitespace)) return false;
  }
  return true;
}

/**
 * @verifies PPL-SPEC-000027
 * @verifies PPL-SPEC-000028
 */
bool
sparse_variable_set_machine_frames_preserve_literal_indices_and_framing() {
  for (const std::vector<unsigned>& indices : {
         std::vector<unsigned>{0}, {3}, {0, 1}, {0, 3, 17}, {2, 5, 9, 23}}) {
    for (const std::string& whitespace : {std::string(" "), std::string("\n"),
                                          std::string("\t \n")}) {
      if (!valid_variables_frame(indices, whitespace)) return false;
    }
  }
  return true;
}

/**
 * @verifies PPL-SPEC-000028
 */
bool
variable_set_machine_input_rejects_wrong_opening_markers() {
  for (const std::string& marker : std::vector<std::string>{"variable(", "Variables(", "variables",
                                   "(", "size"}) {
    for (unsigned count : {0U, 1U, 3U}) {
      Variables_Set rejected;
      std::istringstream input(marker + " " + std::to_string(count)
                               + " ) 0 3 17");
      if (rejected.ascii_load(input)) return false;
    }
  }
  return true;
}

/**
 * @verifies PPL-SPEC-000028
 */
bool
variable_set_machine_input_rejects_wrong_count_closers() {
  for (const std::string& closer : std::vector<std::string>{"]", "}", "(", "variables(", "end"}) {
    for (unsigned count : {0U, 1U, 3U}) {
      Variables_Set rejected;
      std::istringstream input("variables( " + std::to_string(count)
                               + " " + closer + " 0 3 17");
      if (rejected.ascii_load(input)) return false;
    }
  }
  return true;
}

/**
 * @verifies PPL-SPEC-000028
 */
bool
variable_set_machine_input_rejects_all_bounded_truncated_frames() {
  for (const std::vector<unsigned>& indices : {
         std::vector<unsigned>{}, {0}, {0, 3, 17}, {2, 5, 9, 23}}) {
    std::istringstream tokenizer(literal_variables_frame(indices));
    std::vector<std::string> tokens;
    for (std::string token; tokenizer >> token; ) tokens.push_back(token);
    std::string prefix;
    for (const std::string& token : tokens) {
      Variables_Set rejected;
      std::istringstream input(prefix);
      if (rejected.ascii_load(input)) return false;
      // Failed receivers are destroyed without inspecting/resetting them.
      prefix += token + ' ';
    }
  }
  return true;
}

/**
 * @verifies PPL-SPEC-000028
 */
bool
variable_set_machine_input_rejects_nonnumeric_counts_and_indices() {
  for (const std::string& bad : std::vector<std::string>{"invalid", "?", "none"}) {
    {
      Variables_Set rejected;
      std::istringstream input("variables( " + bad + " ) 0");
      if (rejected.ascii_load(input)) return false;
    }
    for (unsigned position = 0; position != 3; ++position) {
      std::ostringstream frame;
      frame << "variables( 3 )";
      for (unsigned index = 0; index != 3; ++index) {
        frame << ' ' << (index == position ? bad : std::to_string(index));
      }
      Variables_Set rejected;
      std::istringstream input(frame.str());
      if (rejected.ascii_load(input)) return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(variable_set_range_and_insertions_form_complete_interval);
  DO_TEST(reversed_variable_range_is_empty);
  DO_TEST(empty_iterator_range_constructs_empty_variable_set);
  DO_TEST(variable_set_standard_union_difference_intersection);
  DO_TEST(variable_set_space_dimension_tracks_largest_index);
  DO_TEST(variables_set_owned_memory_and_independent_copies);
  DO_TEST(variables_set_memory_swap_and_empty_history);
  DO_TEST(variable_comparisons_order_valid_index_boundaries);
  DO_TEST(variable_ordered_set_deduplicates_and_retains_extremes);
  DO_TEST(empty_variable_set_machine_frames_replace_a_nonempty_receiver);
  DO_TEST(sparse_variable_set_machine_frames_preserve_literal_indices_and_framing);
  DO_TEST(variable_set_machine_input_rejects_wrong_opening_markers);
  DO_TEST(variable_set_machine_input_rejects_wrong_count_closers);
  DO_TEST(variable_set_machine_input_rejects_all_bounded_truncated_frames);
  DO_TEST(variable_set_machine_input_rejects_nonnumeric_counts_and_indices);
END_MAIN
