/* Internal coefficient-tree lifecycle, traversal and lookup contracts.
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

#include <iterator>
#include <concepts>
#include <type_traits>
#include "ppl_test.hh"
#include "throw_on_allocation.hh"
#include <algorithm>
#include <array>
#include <limits>
#include <map>
#include <sstream>
#include <utility>
#include <vector>

namespace Parma_Polyhedra_Library {

static_assert(std::bidirectional_iterator<CO_Tree::iterator>);
static_assert(std::bidirectional_iterator<CO_Tree::const_iterator>);
static_assert(std::is_same_v<std::iter_reference_t<CO_Tree::iterator>,
                             Coefficient&>);
static_assert(std::is_same_v<std::iter_reference_t<const CO_Tree::iterator>,
                             Coefficient&>);
static_assert(!std::indirectly_writable<CO_Tree::const_iterator, Coefficient>);


struct CO_Tree_Test_Access {
  /*! \brief
    Check the tree invariant through the test-access interface.

    \return
    The result of tree.OK().

    \param tree
    Tree to validate.

    @verifies PPL-SPEC-000603
    @verifies PPL-SPEC-000604
    @verifies PPL-SPEC-000609
    @verifies PPL-SPEC-001629
  */
  static bool
  valid(const CO_Tree& tree) {
    return tree.OK();
  }

  /*! \brief
    Observe the tree storage reserved for nodes.

    \return
    The reserved slot count, including unused slots.

    \param tree
    Tree whose storage is inspected.

    @verifies PPL-SPEC-000603
    @verifies PPL-SPEC-000604
    @verifies PPL-SPEC-000609
    @verifies PPL-SPEC-001629
  */
  static dimension_type
  slots(const CO_Tree& tree) {
    return tree.reserved_size;
  }

  /*!
    @verifies PPL-SPEC-001629
  */
  static bool
  navigation(CO_Tree& tree) {
    if (tree.empty()) {
      return true;
    }
    using Node = CO_Tree::tree_iterator;
    using Read_Node = CO_Tree::const_tree_iterator;
    static_assert(std::is_constructible_v<Read_Node, const CO_Tree&>);
    static_assert(!std::is_constructible_v<Read_Node, CO_Tree&&>);
    static_assert(!std::is_constructible_v<Read_Node, const CO_Tree&&>);
    static_assert(!std::is_constructible_v<Read_Node, const CO_Tree&&,
                                           dimension_type>);
    static_assert(!std::is_constructible_v<Read_Node, const CO_Tree::iterator&,
                                           const CO_Tree&&>);

    static_assert(sizeof(Node) == sizeof(Read_Node));
    static_assert(std::is_constructible_v<Read_Node, const Node&>);
    static_assert(!std::is_convertible_v<Node, Read_Node>);
    static_assert(!std::is_convertible_v<Read_Node, Node>);
    static_assert(std::is_same_v<decltype(*std::declval<Read_Node&>()),
                                 Coefficient_traits::const_reference>);
    static_assert(!std::is_assignable_v<decltype(std::declval<Read_Node&>().index()),
                                      dimension_type>);
    const dimension_type root = tree.reserved_size / 2 + 1;
    std::map<dimension_type, std::pair<dimension_type, int>> occupied;
    std::vector<dimension_type> queries{0, 1, 2, 3, 6, 8, 12};
    for (auto i = tree.begin(); i != tree.end(); ++i) {
      std::ostringstream out;
      out << *i;
      occupied.emplace(tree.dfs_index(i),
                       std::make_pair(i.index(), std::stoi(out.str())));
      queries.push_back(i.index());
      if (i.index() != 0) {
        queries.push_back(i.index() - 1);
      }
      if (i.index() < CO_Tree::unused_index - 1) {
        queries.push_back(i.index() + 1);
      }
      Node from_logical(i, tree), assigned(tree);
      assigned = i;
      if (from_logical != assigned) {
        return false;
      }
    }

    struct Position {
      dimension_type slot, offset;
      unsigned depth;
      bool right;
    };

    std::vector<Position> pending{{root, root, 1, false}};
    while (!pending.empty()) {
      const Position expected = pending.back();
      pending.pop_back();
      Node cursor(tree, expected.slot);
      const Node& constant = cursor;
      if (cursor.dfs_index() != expected.slot ||
          cursor.get_offset() != expected.offset ||
          cursor.depth() != expected.depth ||
          cursor.is_root() != (expected.slot == root) ||
          cursor.is_leaf() != (expected.offset == 1) ||
          cursor.is_right_child() != expected.right) {
        return false;
      }
      Read_Node readonly(cursor);
      Read_Node direct(std::as_const(tree), expected.slot);
      if (readonly != direct || readonly.dfs_index() != cursor.dfs_index()
          || readonly.get_offset() != cursor.get_offset()
          || readonly.depth() != cursor.depth()
          || readonly.index() != cursor.index()) {
        return false;
      }
      if (!readonly.is_leaf()) {
        readonly.get_left_child();
        readonly.get_parent();
        readonly.get_right_child();
        readonly.get_parent();
        if (readonly != direct) {
          return false;
        }
      }
      Node copy(cursor), assigned(tree);
      assigned = cursor;
      assigned = assigned;
      if (cursor != copy || !(cursor == assigned) ||
          &assigned.tree != &tree) {
        return false;
      }
      assigned.get_root();
      if (assigned.dfs_index() != root || assigned.get_offset() != root) {
        return false;
      }
      if (expected.offset > 1) {
        const dimension_type half = expected.offset / 2;
        Node left(cursor), right(cursor);
        left.get_left_child();
        right.get_right_child();
        if (left.dfs_index() != expected.slot - half ||
            right.dfs_index() != expected.slot + half ||
            left.get_offset() != half || right.get_offset() != half) {
          return false;
        }
        pending.push_back(
          {expected.slot - half, half, expected.depth + 1, false});
        pending.push_back(
          {expected.slot + half, half, expected.depth + 1, true});
        left.get_parent();
        right.get_parent();
        if (left != cursor || right != cursor) {
          return false;
        }
      }
      const auto entry = occupied.find(expected.slot);
      if (entry == occupied.end()) {
        if (cursor.index() != CO_Tree::unused_index ||
            constant.index() != CO_Tree::unused_index) {
          return false;
        }
        continue;
      }
      if (cursor.index() != entry->second.first ||
          constant.index() != entry->second.first ||
          *cursor != entry->second.second ||
          *constant != entry->second.second) {
        return false;
      }
      cursor.index() = entry->second.first;
      *cursor += 4;
      if (*constant != entry->second.second + 4) {
        return false;
      }
      *cursor -= 4;
      const dimension_type first = expected.slot - (expected.offset - 1);
      const dimension_type last = expected.slot + (expected.offset - 1);
      const auto low = occupied.lower_bound(first);
      auto high = occupied.upper_bound(last);
      --high;
      Node minimum(cursor), maximum(cursor);
      minimum.follow_left_children_with_value();
      maximum.follow_right_children_with_value();
      if (minimum.dfs_index() != low->first ||
          maximum.dfs_index() != high->first) {
        return false;
      }
      for (dimension_type query : queries) {
        Node result(cursor);
        result.go_down_searching_key(query);
        Read_Node read_result(direct);
        read_result.go_down_searching_key(query);
        if (read_result.dfs_index() != result.dfs_index()
            || read_result.index() != result.index()
            || *read_result != *result) {
          return false;
        }
        const auto found = occupied.find(result.dfs_index());
        if (found == occupied.end() || result.dfs_index() < first ||
            result.dfs_index() > last) {
          return false;
        }
        bool present = false;
        for (auto i = low; i != occupied.upper_bound(last); ++i) {
          if (i->second.first == query) {
            present = true;
          }
        }
        if (present) {
          if (result.index() != query) {
            return false;
          }
        } else if (!result.is_leaf()) {
          const dimension_type child =
            query < result.index()
              ? result.dfs_index() - result.get_offset() / 2
              : result.dfs_index() + result.get_offset() / 2;
          if (occupied.count(child) != 0) {
            return false;
          }
        }
      }
    }
    return true;
  }

  /* @verifies PPL-SPEC-001629 */
  static bool
  physical_bridges(CO_Tree& tree) {
    for (auto i = tree.begin(); i != tree.end(); ++i) {
      const dimension_type slot = tree.dfs_index(i);
      CO_Tree::iterator direct(tree, slot);
      CO_Tree::const_iterator constant(tree, slot);
      const CO_Tree::tree_iterator node(i, tree);
      CO_Tree::iterator converted(node), assigned;
      assigned = node;
      if (direct != i || converted != i || assigned != i ||
          constant != CO_Tree::const_iterator(i) ||
          direct.index() != i.index() || *constant != *i) {
        return false;
      }
    }
    const dimension_type end_slot = tree.reserved_size + 1;
    return CO_Tree::iterator(tree, end_slot) == tree.end() &&
           CO_Tree::const_iterator(tree, end_slot) == tree.cend();
  }
};
} // namespace Parma_Polyhedra_Library

namespace {

/*!
  @verifies PPL-SPEC-000603
  @verifies PPL-SPEC-000604
  @verifies PPL-SPEC-000609
  @verifies PPL-SPEC-001629
*/
using Map = std::map<dimension_type, int>;
/* @verifies PPL-SPEC-001629 */
const dimension_type largest = std::numeric_limits<dimension_type>::max() - 1;
/* @verifies PPL-SPEC-001629 */
const std::array<dimension_type, 5> keys{{0, 3, 7, 11, largest}};
/*!
  @verifies PPL-SPEC-000610
  @verifies PPL-SPEC-000611
  @verifies PPL-SPEC-000612
*/
const std::array<dimension_type, 14> queries{
  {0, 1, 2, 3, 4, 6, 7, 8, 10, 11, 12, largest - 1, largest, largest + 1}};

/*!
  @verifies PPL-SPEC-000603
  @verifies PPL-SPEC-001629
*/
Map
model(unsigned mask) {
  Map result;
  for (unsigned i = 0; i < keys.size(); ++i) {
    if (mask & (1U << i)) {
      result[keys[i]] = int(i) * 3 - 6;
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000603
  @verifies PPL-SPEC-001629
*/
CO_Tree
tree_from(const Map& expected) {
  CO_Tree result;
  for (auto i = expected.rbegin(); i != expected.rend(); ++i) {
    result.insert(i->first, Coefficient(i->second));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000603
  @verifies PPL-SPEC-000604
  @verifies PPL-SPEC-000609
  @verifies PPL-SPEC-001629
*/
bool
matches(const CO_Tree& tree, const Map& expected) {
  if (!CO_Tree_Test_Access::valid(tree) || tree.size() != expected.size() ||
      tree.empty() != expected.empty()) {
    return false;
  }
  auto i = tree.cbegin();
  for (const auto& entry : expected) {
    if (i == tree.cend() || i.index() != entry.first || *i != entry.second) {
      return false;
    }
    ++i;
  }
  if (i != tree.cend()) {
    return false;
  }
  dimension_type payload = 0;
#if PPL_COEFFICIENT_BITS == 0
  for (auto entry = tree.cbegin(); entry != tree.cend(); ++entry) {
    payload += (*entry).get_mpz_t()[0]._mp_alloc * sizeof(mp_limb_t);
  }
#endif
  const dimension_type slots = CO_Tree_Test_Access::slots(tree);
  const dimension_type arrays = slots ? (slots + 2) * sizeof(dimension_type) +
                                          (slots + 1) * sizeof(Coefficient)
                                      : 0;
  return tree.external_memory_in_bytes() == arrays + payload;
}

/*!
  @verifies PPL-SPEC-000610
  @verifies PPL-SPEC-000611
  @verifies PPL-SPEC-000612
*/
template <typename Iterator>
bool
candidate(Iterator i, Iterator end, const Map& expected, dimension_type key) {
  if (expected.empty()) {
    return i == end;
  }
  if (i == end) {
    return false;
  }
  auto upper = expected.lower_bound(key);
  if (upper != expected.end() && upper->first == key) {
    return i.index() == key && *i == upper->second;
  }
  bool adjacent = false;
  if (upper != expected.end()) {
    adjacent = i.index() == upper->first && *i == upper->second;
  }
  if (upper != expected.begin()) {
    --upper;
    adjacent = adjacent || (i.index() == upper->first && *i == upper->second);
  }
  return adjacent;
}

/*! @verifies PPL-SPEC-000601 Checks complete independent sparse dictionaries,
   explicit zeros and extreme valid keys.
    @verifies PPL-SPEC-000602 Checks empty/count/limit queries independently
   of key magnitude.
    @verifies PPL-SPEC-000603 Checks copy/assignment ownership,
   self-assignment, source lifetime and rvalue copying.
    @verifies PPL-SPEC-000605 Checks empty/populated owner swaps, clear and
   subsequent reuse.
    @verifies PPL-SPEC-000613 Checks backing-array and live coefficient
   payload accounting.
*/
bool
copies_assignment_and_owner_lifetimes() {
  CO_Tree empty;
  if (!matches(empty, {}) || CO_Tree::max_size() < 65) {
    return false;
  }
  for (unsigned mask = 0; mask != 32; ++mask) {
    const Map expected = model(mask);
    CO_Tree original = tree_from(expected), copy(original), assigned;
    assigned.insert(12, 9);
    CO_Tree& same = assigned;
    if (&(assigned = original) != &assigned ||
        &(assigned = same) != &assigned) {
      return false;
    }
    CO_Tree rvalue_copy(std::move(std::as_const(original)));
    if (!matches(original, expected) || !matches(copy, expected) ||
        !matches(assigned, expected) || !matches(rvalue_copy, expected)) {
      return false;
    }
    for (const auto& entry : expected) {
      auto a = original.bisect(entry.first), b = copy.bisect(entry.first);
      if (&*a == &*b) {
        return false;
      }
      *a = Coefficient(17);
    }
    if (!matches(copy, expected) || !matches(assigned, expected) ||
        !matches(rvalue_copy, expected)) {
      return false;
    }
    CO_Tree survivor;
    {
      CO_Tree local(copy);
      survivor = local;
    }
    if (!matches(survivor, expected)) {
      return false;
    }
    const Map other_expected{{1, 5}, {8, 0}};
    CO_Tree other = tree_from(other_expected);
    const auto a = copy.external_memory_in_bytes(),
               b = other.external_memory_in_bytes();
    copy.m_swap(other);
    if (!matches(copy, other_expected) || !matches(other, expected) ||
        copy.external_memory_in_bytes() != b ||
        other.external_memory_in_bytes() != a) {
      return false;
    }
    swap(copy, other);
    copy.m_swap(copy);
    swap(other, other);
    if (!matches(copy, expected) || !matches(other, other_expected)) {
      return false;
    }
    copy.clear();
    if (!matches(copy, {}) || copy.external_memory_in_bytes() != 0) {
      return false;
    }
    copy = survivor;
    if (!matches(copy, expected)) {
      return false;
    }
  }
#if PPL_COEFFICIENT_BITS == 0
  Coefficient value(1);
  mpz_mul_2exp(value.get_mpz_t(), value.get_mpz_t(), 1031);
  CO_Tree source;
  source.insert(7, value);
  CO_Tree copied(source);
  if (mpz_cmp((*source.begin()).get_mpz_t(), (*copied.begin()).get_mpz_t()) !=
        0 ||
      mpz_limbs_read((*source.begin()).get_mpz_t()) ==
        mpz_limbs_read((*copied.begin()).get_mpz_t())) {
    return false;
  }
  *source.begin() = Coefficient(-3);
  if (mpz_cmp((*copied.begin()).get_mpz_t(), value.get_mpz_t()) != 0) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000606 Checks copied, assigned, const-converted and
   swapped borrowed positions.
    @verifies PPL-SPEC-000607 Checks exact keys/values and reference updates
   retaining stored zeros.
    @verifies PPL-SPEC-000608 Checks complete forward/reverse paths and
   prefix/postfix return values.
*/
bool
iterator_lifecycles_and_ordered_navigation() {
  for (unsigned mask = 0; mask != 32; ++mask) {
    Map expected = model(mask);
    CO_Tree tree = tree_from(expected);
    const CO_Tree& view = tree;
    CO_Tree::iterator unbound, assigned;
    assigned = tree.begin();
    CO_Tree::const_iterator const_unbound, const_assigned;
    const_assigned = assigned;
    if (assigned != tree.begin() || const_assigned != view.cbegin()) {
      return false;
    }
    unbound.m_swap(assigned);
    const_unbound.m_swap(const_assigned);
    assigned = unbound;
    const_assigned = const_unbound;
    if (assigned != tree.begin() || const_assigned != view.cbegin()) {
      return false;
    }
    auto i = tree.begin();
    auto c = view.cbegin();
    for (const auto& entry : expected) {
      CO_Tree::iterator copied(i);
      CO_Tree::const_iterator converted(i), const_copied(c);
      const CO_Tree::iterator fixed_position = i;
      if (copied != i || converted != c || const_copied != c ||
          i.index() != entry.first || *fixed_position != entry.second) {
        return false;
      }
      auto old = i++;
      auto cold = c++;
      if (old != copied || cold != const_copied) {
        return false;
      }
    }
    if (i != tree.end() || c != view.cend()) {
      return false;
    }
    for (auto e = expected.rbegin(); e != expected.rend(); ++e) {
      auto old = i--;
      auto cold = c--;
      if (old == i || cold == c || i.index() != e->first ||
          c.index() != e->first || *i != e->second || *c != e->second) {
        return false;
      }
    }
    if (i != tree.begin() || c != view.cbegin()) {
      return false;
    }
    i = tree.begin();
    c = view.cbegin();
    for (const auto& entry : expected) {
      if (i.index() != entry.first || c.index() != entry.first) {
        return false;
      }
      if (&(++i) != &i || &(++c) != &c) {
        return false;
      }
    }
    for (std::size_t step = 0; step < expected.size(); ++step) {
      if (&(--i) != &i || &(--c) != &c) {
        return false;
      }
    }
    const auto cached = tree.end();
    for (auto& entry : expected) {
      auto position = tree.bisect(entry.first);
      CO_Tree::const_iterator borrow(position);
      *position = Coefficient(entry.second + 1);
      entry.second += 1;
      if (borrow.index() != entry.first || *borrow != entry.second ||
          tree.end() != cached) {
        return false;
      }
      *position = Coefficient(0);
      entry.second = 0;
      if (!matches(tree, expected)) {
        return false;
      }
    }
    if (!matches(tree, expected)) {
      return false;
    }
  }
  CO_Tree first;
  first.insert(2, 5);
  CO_Tree second;
  second.insert(7, -3);
  auto a = first.begin(), b = second.begin();
  CO_Tree::const_iterator ca(a), cb(b);
  swap(a, b);
  a.m_swap(a);
  swap(ca, cb);
  cb.m_swap(cb);
  if (a != second.begin() || b != first.begin() || ca != second.cbegin() ||
      cb != first.cbegin()) {
    return false;
  }
  return *a == -3 && *b == 5;
}

/*! @verifies PPL-SPEC-000609 Checks begin constructors and stable cached end
 * objects through structural replacement.
 */
bool
cached_end_references_track_their_owners() {
  CO_Tree tree;
  const CO_Tree& view = tree;
  const auto& end = tree.end();
  const auto& cend = view.cend();
  const void* end_object = &end;
  const void* const_end_object = &cend;
  Map expected;
  for (dimension_type step = 0; step != 37; ++step) {
    const dimension_type key = 5 * ((step * 17) % 37);
    tree.insert(key, Coefficient(int(step % 11) - 5));
    expected[key] = int(step % 11) - 5;
    if (&tree.end() != end_object || &view.end() != const_end_object ||
        &view.cend() != const_end_object) {
      return false;
    }
    if (CO_Tree::iterator(tree) != tree.begin() ||
        CO_Tree::const_iterator(view) != view.cbegin()) {
      return false;
    }
    auto i = tree.begin();
    auto c = view.cbegin();
    for (const auto& entry : expected) {
      if (i == end || c == cend || i.index() != entry.first ||
          c.index() != entry.first || *i != entry.second) {
        return false;
      }
      ++i;
      ++c;
    }
    if (i != end || c != cend) {
      return false;
    }
  }
  for (dimension_type step = 0; step != 37; ++step) {
    const dimension_type key = 5 * step;
    tree.erase(key);
    expected.erase(key);
    if (!matches(tree, expected) || &tree.end() != end_object ||
        &view.cend() != const_end_object) {
      return false;
    }
    auto i = tree.begin();
    for (const auto& ignored : expected) {
      (void)ignored;
      ++i;
    }
    if (i != end) {
      return false;
    }
  }
  CO_Tree source;
  source.insert(9, -7);
  tree = source;
  if (&tree.end() != end_object || &view.cend() != const_end_object ||
      std::ranges::next(tree.begin()) != end) {
    return false;
  }
  CO_Tree other;
  other.insert(3, 8);
  tree.m_swap(other);
  if (tree.begin().index() != 3 || std::ranges::next(tree.begin()) != end ||
      std::ranges::next(view.begin()) != cend) {
    return false;
  }
  tree.clear();
  return tree.begin() == end && view.begin() == cend &&
         &tree.end() == end_object && &view.end() == const_end_object;
}

/*! @verifies PPL-SPEC-000610 Checks exact/adjacent whole-tree candidates
   including the reserved query value.
    @verifies PPL-SPEC-000611 Checks every inclusive window and singleton
   against an independent submap.
    @verifies PPL-SPEC-000612 Checks every occupied/end hint across all
   present/absent queries.
*/
bool
whole_window_and_hinted_lookup_models() {
  for (unsigned mask = 0; mask != 32; ++mask) {
    const Map expected = model(mask);
    CO_Tree tree = tree_from(expected);
    const CO_Tree& view = tree;
    std::vector<CO_Tree::iterator> positions;
    for (auto i = tree.begin(); i != tree.end(); ++i) {
      positions.push_back(i);
    }
    for (dimension_type query : queries) {
      if (!candidate(tree.bisect(query), tree.end(), expected, query) ||
          !candidate(view.bisect(query), view.end(), expected, query)) {
        return false;
      }
      std::vector<CO_Tree::iterator> hints = positions;
      hints.push_back(tree.end());
      for (auto hint : hints) {
        const CO_Tree::const_iterator constant_hint(hint);
        if (!candidate(tree.bisect_near(hint, query), tree.end(), expected,
                       query) ||
            !candidate(view.bisect_near(constant_hint, query), view.end(),
                       expected, query)) {
          return false;
        }
      }
      for (std::size_t first = 0; first < positions.size(); ++first) {
        for (std::size_t last = first; last < positions.size(); ++last) {
          Map window;
          auto entry = expected.begin();
          std::advance(entry, first);
          for (std::size_t i = first; i <= last; ++i, ++entry) {
            window.insert(*entry);
          }
          const auto a =
            tree.bisect_in(positions[first], positions[last], query);
          const auto b =
            view.bisect_in(CO_Tree::const_iterator(positions[first]),
                           CO_Tree::const_iterator(positions[last]), query);
          if (!candidate(a, tree.end(), window, query) ||
              !candidate(b, view.end(), window, query)) {
            return false;
          }
        }
      }
    }
    if (!matches(tree, expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000604
*/
struct Input_Failure {};

/*!
  @verifies PPL-SPEC-000604
*/
struct Input_Trace {
  unsigned key = 0, value = 0, advance = 0;
  int operation = -1, stop = -1;
};

/*!
  @verifies PPL-SPEC-000604
*/
using Input_Data = std::vector<std::pair<dimension_type, Coefficient>>;

/*!
  @verifies PPL-SPEC-000604
*/
class Indexed_Input {
  const Input_Data* data;
  std::size_t position;
  Input_Trace* trace;

  /*! \brief
    Count an input operation and inject its selected failure.

    The failure test uses the old count for the selected operation. A
    successful attempt advances the count once.

    \param operation
    Kind of input operation being attempted.

    \param[in,out] counter
    Invocation count for this operation.

    \exception Input_Failure
    The selected operation reaches its configured failure count.

    @verifies PPL-SPEC-000604
  */
  void
  touch(unsigned operation, unsigned& counter) const {
    if (trace->operation == int(operation) && trace->stop == int(counter++)) {
      throw Input_Failure{};
    }
    if (trace->operation != int(operation)) {
      ++counter;
    }
  }

public:
  using iterator_category = std::input_iterator_tag;
  using value_type = Coefficient;
  using difference_type = std::ptrdiff_t;
  using pointer = const Coefficient*;
  using reference = const Coefficient&;

  /*!
    @verifies PPL-SPEC-000604
  */
  Indexed_Input() : data(nullptr), position(0), trace(nullptr) {
  }

  /*!
    @verifies PPL-SPEC-000604
  */
  Indexed_Input(const Input_Data& input, std::size_t start,
                Input_Trace& counters)
    : data(&input), position(start), trace(&counters) {
  }

  /*!
    @verifies PPL-SPEC-000604
  */
  dimension_type
  index() const {
    touch(0, trace->key);
    return data->at(position).first;
  }

  /*!
    @verifies PPL-SPEC-000604
  */
  reference
  operator*() const {
    touch(1, trace->value);
    return data->at(position).second;
  }

  /*! \brief
    Access the element at the current input position by pointer.

    Dereferencing performs the same checks and can raise the same injected
    failure as operator*().

    \return
    The address of the element obtained by dereferencing this iterator.

    @verifies PPL-SPEC-000604
  */
  pointer
  operator->() const {
    return &**this;
  }

  /*!
    @verifies PPL-SPEC-000604
  */
  Indexed_Input&
  operator++() {
    touch(2, trace->advance);
    ++position;
    return *this;
  }

  /*!
    @verifies PPL-SPEC-000604
  */
  Indexed_Input
  operator++(int) {
    const auto old = *this;
    ++*this;
    return old;
  }

  /*! \brief
    Compare the source and position of two indexed input iterators.

    \return
    True when both the data pointer and position agree.

    \param other
    Iterator whose source and position are compared.

    @verifies PPL-SPEC-000604
  */
  bool
  operator==(const Indexed_Input& other) const {
    return data == other.data && position == other.position;
  }

  /*! \brief
    Compare two input-iterator positions for inequality.

    \return
    True exactly when the iterators compare unequal.

    \param other
    Iterator to compare with this one.

    @verifies PPL-SPEC-000604
  */
  bool
  operator!=(const Indexed_Input& other) const {
    return !(*this == other);
  }
};

/*! @verifies PPL-SPEC-000604 Checks exactly counted prefixes and cleanup
 * after every input access/advance exception.
 */
bool
counted_sequence_construction_and_input_failures() {
  Input_Data input;
  for (dimension_type i = 0; i != 65; ++i) {
    input.emplace_back(i * 5, Coefficient(int(i % 11) - 5));
  }
  for (std::size_t first :
       {std::size_t(0), std::size_t(3), std::size_t(17), input.size()}) {
    for (std::size_t count = 0; count <= input.size() - first; ++count) {
      Input_Trace trace;
      CO_Tree tree(Indexed_Input(input, first, trace), count);
      Map expected;
      for (std::size_t i = first; i < first + count; ++i) {
        expected[input[i].first] = int(i % 11) - 5;
      }
      if (!matches(tree, expected) || trace.key != count ||
          trace.value != count || trace.advance != count) {
        return false;
      }
    }
  }
  for (unsigned operation = 0; operation != 3; ++operation) {
    for (int stop = 0; stop != 7; ++stop) {
      Input_Trace trace;
      trace.operation = operation;
      trace.stop = stop;
      const long baseline = Test_Allocation::observed_outstanding();
      bool caught = false;
      try {
        CO_Tree incomplete(Indexed_Input(input, 0, trace), 7);
      } catch (const Input_Failure&) {
        caught = true;
      }
      if (!caught || Test_Allocation::observed_outstanding() != baseline) {
        return false;
      }
    }
  }
  for (std::size_t i = 0; i < input.size(); ++i) {
    if (input[i].first != 5 * i || input[i].second != int(i % 11) - 5) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000603 Checks both backing allocation failures and the
 * empty reusable assignment state.
 */
bool
backing_allocation_failures_and_assignment_recovery() {
  const Map expected = model(31);
  const CO_Tree source = tree_from(expected);
  for (bool assignment : {false, true}) {
    for (long failure = 0; failure != 2; ++failure) {
      CO_Tree target;
      target.insert(17, 9);
      const long baseline = Test_Allocation::observed_outstanding();
      const auto old_storage = target.external_memory_in_bytes();
      bool caught = false;
      Test_Allocation::countdown = failure;
      try {
        if (assignment) {
          target = source;
        } else {
          CO_Tree incomplete(source);
        }
      } catch (const std::bad_alloc&) {
        caught = true;
      } catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
      const auto remaining = Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
      if (!caught || remaining != -1 || !matches(source, expected)) {
        return false;
      }
      if (assignment) {
        if (!matches(target, {}) || target.external_memory_in_bytes() != 0 ||
            Test_Allocation::observed_outstanding() != baseline - 2) {
          return false;
        }
      } else if (Test_Allocation::observed_outstanding() != baseline ||
                 !matches(target, Map{{17, 9}}) ||
                 target.external_memory_in_bytes() != old_storage) {
        return false;
      }
      target = source;
      if (!matches(target, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Scoped capture for tree diagnostic output checks.
  @verifies PPL-SPEC-000615
*/
struct Capture_Output {
  std::streambuf* saved;

  /*!
    \brief Scoped capture for tree diagnostic output checks.
    \param target Stream receiving the controlled output.
    @verifies PPL-SPEC-000615
  */
  explicit Capture_Output(std::ostream& target)
    : saved(std::cout.rdbuf(target.rdbuf())) {
  }

  /*!
    \brief Scoped capture for tree diagnostic output checks.
    @verifies PPL-SPEC-000615
  */
  ~Capture_Output() {
    std::cout.rdbuf(saved);
  }
};

/*! @verifies PPL-SPEC-000614 Checks current live pairs in captured
   diagnostics after removal and replacement.
    @verifies PPL-SPEC-000615 Checks valid physical-slot/end construction and
   private-node bridges.
*/
bool
physical_positions_and_diagnostic_output() {
  for (unsigned mask = 0; mask != 32; ++mask) {
    const Map expected = model(mask);
    CO_Tree tree = tree_from(expected);
    if (!CO_Tree_Test_Access::physical_bridges(tree)) {
      return false;
    }
    std::ostringstream output;
    {
      Capture_Output capture(output);
      tree.dump_tree();
    }
    if (expected.empty()) {
      if (output.str() != "(empty tree)\n") {
        return false;
      }
    } else {
      for (const auto& entry : expected) {
        std::ostringstream pair;
        pair << "pair (" << entry.first << ',' << entry.second << ')';
        if (output.str().find(pair.str()) == std::string::npos) {
          return false;
        }
      }
    }
    if (!matches(tree, expected)) {
      return false;
    }
  }
  CO_Tree tree;
  tree.insert(1, 7);
  tree.insert(4, -3);
  tree.insert(9, 0);
  tree.erase(4);
  *tree.bisect(9) = Coefficient(8);
  std::ostringstream output;
  {
    Capture_Output capture(output);
    tree.dump_tree();
  }
  return output.str().find("pair (4,") == std::string::npos &&
         output.str().find("pair (9,8)") != std::string::npos &&
         matches(tree, Map{{1, 7}, {9, 8}});
}

/*! @verifies PPL-SPEC-001629 Checks every complete-tree physical position,
    subtree extremum and present/absent search against finite topology and map
   models. */
bool
complete_tree_cursor_navigation() {
  for (unsigned mask = 1; mask != 32; ++mask) {
    const Map expected = model(mask);
    CO_Tree tree = tree_from(expected);
    if (!CO_Tree_Test_Access::navigation(tree) || !matches(tree, expected)) {
      return false;
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(copies_assignment_and_owner_lifetimes);
DO_TEST(iterator_lifecycles_and_ordered_navigation);
DO_TEST(cached_end_references_track_their_owners);
DO_TEST(whole_window_and_hinted_lookup_models);
DO_TEST(counted_sequence_construction_and_input_failures);
DO_TEST(backing_allocation_failures_and_assignment_recovery);
DO_TEST(physical_positions_and_diagnostic_output);
DO_TEST(complete_tree_cursor_navigation);
END_MAIN
