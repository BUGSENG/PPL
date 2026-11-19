/* Internal embedded-node and owning-list contracts.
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

#include "EList_defs.hh"
#include <array>
#include <cstddef>
#include <iostream>
#include <memory>
#include <new>
#include <vector>

namespace {

namespace I = Parma_Polyhedra_Library::Implementation;

/*!
  @verifies PPL-SPEC-000650
*/
struct Hook_Failure {};

/*!
  @verifies PPL-SPEC-000650
*/
struct alignas(64) Node : I::Doubly_Linked_Object {
  static unsigned alive;
  static unsigned destroyed;
  static unsigned checked;
  static int failing_value;
  int value;
  bool valid;

  /*!
    @verifies PPL-SPEC-000650
  */
  explicit Node(int v)
    : I::Doubly_Linked_Object(this, this), value(v), valid(true) {
    ++alive;
  }

  /*! \brief
    Record destruction in the live and cumulative destruction counters.

    @verifies PPL-SPEC-000650
  */
  ~Node() {
    --alive;
    ++destroyed;
  }

  /*!
    @verifies PPL-SPEC-000650
  */
  bool
  OK() const {
    ++checked;
    if (value == failing_value) {
      throw Hook_Failure();
    }
    return valid;
  }

  /*!
    @verifies PPL-SPEC-000650
  */
  Node(const Node&) = delete;
  /*!
    @verifies PPL-SPEC-000650
  */
  Node&
  operator=(const Node&) = delete;
};

unsigned Node::alive = 0;
unsigned Node::destroyed = 0;
unsigned Node::checked = 0;
int Node::failing_value = -1;
/*!
  @verifies PPL-SPEC-000645
  @verifies PPL-SPEC-000646
  @verifies PPL-SPEC-000647
  @verifies PPL-SPEC-000648
  @verifies PPL-SPEC-000649
  @verifies PPL-SPEC-000650
*/
using List = I::EList<Node>;
/*!
  @verifies PPL-SPEC-000642
  @verifies PPL-SPEC-000643
  @verifies PPL-SPEC-000644
  @verifies PPL-SPEC-000645
  @verifies PPL-SPEC-000648
*/
using Position = I::EList_Iterator<Node>;

/*!
  @verifies PPL-SPEC-000645
  @verifies PPL-SPEC-000646
  @verifies PPL-SPEC-000647
  @verifies PPL-SPEC-000648
  @verifies PPL-SPEC-000649
  @verifies PPL-SPEC-000650
*/
bool
order(const List& list, const std::vector<Node*>& expected) {
  auto current = list.begin();
  for (Node* node : expected) {
    if (current == list.end() || &*current != node ||
        current->value != node->value) {
      return false;
    }
    ++current;
  }
  if (current != list.end() || list.empty() != expected.empty()) {
    return false;
  }
  for (auto i = expected.rbegin(); i != expected.rend(); ++i) {
    --current;
    if (&*current != *i) {
      return false;
    }
  }
  return current == list.begin();
}

/*! @verifies PPL-SPEC-000642 Checks stable identities in valid reciprocal
   rings without copying nodes.
    @verifies PPL-SPEC-000643 Checks self-linked construction and binding
   default node storage by insertion before use/destruction.
    @verifies PPL-SPEC-000644 Checks insertion on both sides of the sentinel
   and ordinary nodes.
    @verifies PPL-SPEC-000645 Checks unlink return positions, immediate
   detached destruction and automatic removal of a live linked node.
*/
bool
raw_link_ownership_and_positions() {
  using Link = I::Doubly_Linked_Object;
  {
    // All three objects become live before the initialized ring is used.
    alignas(Link) unsigned char storage[3][sizeof(Link)];
    auto* a = reinterpret_cast<Link*>(storage[0]);
    auto* b = reinterpret_cast<Link*>(storage[1]);
    auto* c = reinterpret_cast<Link*>(storage[2]);
    a = new (static_cast<void*>(storage[0])) Link(b, c);
    b = new (static_cast<void*>(storage[1])) Link(c, a);
    c = new (static_cast<void*>(storage[2])) Link(a, b);
    I::EList_Iterator<Link> position(a);
    if (++position != I::EList_Iterator<Link>(b) ||
        ++position != I::EList_Iterator<Link>(c) ||
        ++position != I::EList_Iterator<Link>(a) ||
        --position != I::EList_Iterator<Link>(c)) {
      return false;
    }
    c->~Link();
    b->~Link();
    a->~Link();
    Link isolated(&isolated, &isolated);
    if (isolated.erase() != &isolated) {
      return false;
    }
  }
  Node anchor(0), first(1), second(2), third(3);
  anchor.insert_before(first);
  first.insert_after(second);
  second.insert_after(third);
  Position current(&anchor);
  for (Node* expected :
       std::array<Node*, 4>{{&first, &second, &third, &anchor}}) {
    ++current;
    if (current != Position(expected)) {
      return false;
    }
  }
  for (Node* expected :
       std::array<Node*, 4>{{&third, &second, &first, &anchor}}) {
    --current;
    if (current != Position(expected)) {
      return false;
    }
  }
  if (second.erase() != &third) {
    return false;
  }
  anchor.insert_before(second);
  Position reinserted_position(&third);
  if (++reinserted_position != Position(&second)) {
    return false;
  }
  const unsigned baseline = Node::alive;
  {
    Node nested(4);
    third.insert_before(nested);
    Position second_position(&second);
    Position third_position(&third);
    if (++second_position != Position(&anchor) ||
        ++third_position != Position(&second)) {
      return false;
    }
  }
  Position third_position_after_cleanup(&third);
  if (Node::alive != baseline
      || --third_position_after_cleanup != Position(&first)) {
    return false;
  }
  {
    I::Doubly_Linked_Object fresh;
    anchor.insert_before(fresh);
    // The pointer is assigned valid links before navigation or destruction.
    I::EList_Iterator<I::Doubly_Linked_Object> bound(&fresh), end(&anchor);
    if (++bound != end) {
      return false;
    }
  }
  Position second_position_after_cleanup(&second);
  return ++second_position_after_cleanup == Position(&anchor);
}

/*! @verifies PPL-SPEC-000646 Checks empty sentinel ranges, over-aligned node
   ownership and exactly-once remaining-node destruction.
    @verifies PPL-SPEC-000647 Checks every valid insertion position against
   independent pointer-order vectors and front/back shortcuts.
    @verifies PPL-SPEC-000649 Checks mutable/const end identities, exact
   traversal and stable retained node positions.
*/
bool
owning_insertion_orders_and_destruction() {
  for (unsigned count = 0; count != 7; ++count) {
    for (unsigned place = 0; place <= count; ++place) {
      const unsigned alive = Node::alive, destroyed = Node::destroyed;
      {
        List list;
        if (!list.empty() || list.begin() != list.end() || !list.OK()) {
          return false;
        }
        const List& read = list;
        if (read.begin() != read.end()) {
          return false;
        }
        std::vector<Node*> expected;
        std::vector<List::iterator> retained;
        const auto end = list.end();
        for (unsigned i = 0; i != count; ++i) {
          std::unique_ptr<Node> node(new Node(static_cast<int>(i)));
          expected.push_back(node.get());
          list.push_back(*node.release());
          auto position = list.end();
          --position;
          retained.push_back(position);
        }
        auto at = list.begin();
        for (unsigned i = 0; i != place; ++i) {
          ++at;
        }
        std::unique_ptr<Node> inserted(new Node(17));
        Node* const address = inserted.get();
        auto result = list.insert(at, *inserted.release());
        expected.insert(expected.begin() + place, address);
        if (&*result != address || list.end() != end ||
            !order(list, expected) || !list.OK()) {
          return false;
        }
        for (unsigned i = 0; i != count; ++i) {
          if (&*retained[i] != expected[i + (i >= place)]) {
            return false;
          }
        }
        std::unique_ptr<Node> front(new Node(23)), back(new Node(29));
        expected.insert(expected.begin(), front.get());
        expected.push_back(back.get());
        list.push_front(*front.release());
        list.push_back(*back.release());
        if (!order(list, expected) || list.end() != end) {
          return false;
        }
      }
      if (Node::alive != alive || Node::destroyed != destroyed + count + 3) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000648 Checks every occupied erasure returns its
   precise successor and transfers the removed node without deletion.
    @verifies PPL-SPEC-000645 Checks immediate removed-node destruction and
   live-node automatic unlink.
*/
bool
erasure_successors_reinsertion_and_reuse() {
  for (unsigned count = 1; count != 7; ++count) {
    for (unsigned chosen = 0; chosen != count; ++chosen) {
      List list, other;
      std::vector<Node*> expected;
      for (unsigned i = 0; i != count; ++i) {
        std::unique_ptr<Node> node(new Node(static_cast<int>(i)));
        expected.push_back(node.get());
        list.push_back(*node.release());
      }
      auto position = list.begin();
      for (unsigned i = 0; i != chosen; ++i) {
        ++position;
      }
      Node* const removed = &*position;
      Node* const successor =
        chosen + 1 < count ? expected[chosen + 1] : nullptr;
      const unsigned destroyed = Node::destroyed;
      auto result = list.erase(position);
      expected.erase(expected.begin() + chosen);
      if (Node::destroyed != destroyed || !order(list, expected) ||
          (successor ? result == list.end() || &*result != successor
                     : result != list.end())) {
        return false;
      }
      other.push_back(*removed);
      if (!order(other, std::vector<Node*>{removed}) ||
          !order(list, expected)) {
        return false;
      }
      auto detached = other.erase(other.begin());
      if (detached != other.end()) {
        return false;
      }
      delete removed;
      if (Node::destroyed != destroyed + 1 || !other.empty()) {
        return false;
      }
      // Node destruction also removes an element still linked in the list.
      if (!expected.empty()) {
        Node* const linked = expected.front();
        expected.erase(expected.begin());
        delete linked;
        if (!order(list, expected)) {
          return false;
        }
      }
      while (!list.empty()) {
        Node* const node = &*list.begin();
        list.erase(list.begin());
        delete node;
      }
      if (!order(list, {}) || !list.OK()) {
        return false;
      }
      list.push_back(*new Node(31));
      if (!list.OK() || list.begin()->value != 31) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000650 Checks empty conjunction, every failing hook
 * position, early return and hook-exception propagation without ownership
 * changes.
 */
bool
node_validity_hooks_and_exceptions() {
  for (unsigned count = 0; count != 6; ++count) {
    for (unsigned bad = 0; bad <= count; ++bad) {
      List list;
      std::vector<Node*> expected;
      for (unsigned i = 0; i != count; ++i) {
        auto* node = new Node(static_cast<int>(i));
        node->valid = i != bad;
        expected.push_back(node);
        list.push_back(*node);
      }
      Node::checked = 0;
      const bool expected_valid = bad == count;
      if (list.OK() != expected_valid ||
          Node::checked != (expected_valid ? count : bad + 1) ||
          !order(list, expected)) {
        return false;
      }
      if (count != 0) {
        for (auto* node : expected) {
          node->valid = true;
        }
        Node::failing_value = static_cast<int>(count / 2);
        bool caught = false;
        try {
          (void)list.OK();
        } catch (const Hook_Failure&) {
          caught = true;
        } catch (...) {
          Node::failing_value = -1;
          throw;
        }
        Node::failing_value = -1;
        if (!caught || !order(list, expected) || !list.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000645 Checks delayed raw-node destruction after edits
    and after the surviving ring's lifetime, without changing other nodes.
    @verifies PPL-SPEC-000648 Checks every list removal position, precise
    successors, stable survivors and delayed caller-owned cleanup. */
bool
detached_nodes_survive_later_chain_edits() {
  {
    Node anchor(0), first(1), last(3), inserted(4);
    std::unique_ptr<Node> removed(new Node(2));
    anchor.insert_before(first);
    first.insert_after(*removed);
    removed->insert_after(last);
    if (removed->erase() != &last) {
      return false;
    }
    first.insert_after(inserted);
    const unsigned destroyed = Node::destroyed;
    removed.reset();
    Position first_position(&first);
    Position inserted_position(&inserted);
    Position last_position(&last);
    if (Node::destroyed != destroyed + 1 ||
        ++first_position != Position(&inserted) ||
        ++inserted_position != Position(&last) ||
        --last_position != Position(&inserted)) {
      return false;
    }
  }
  for (unsigned count = 1; count != 6; ++count) {
    for (unsigned chosen = 0; chosen != count; ++chosen) {
      const unsigned alive = Node::alive;
      bool good = true;
      {
        List list;
        std::vector<Node*> expected;
        std::vector<List::iterator> positions;
        for (unsigned i = 0; i != count; ++i) {
          auto* node = new Node(static_cast<int>(i));
          expected.push_back(node);
          list.push_back(*node);
          auto at = list.end();
          --at;
          positions.push_back(at);
        }
        const auto end = list.end();
        auto selected = positions[chosen];
        Node* const following =
          chosen + 1 == count ? nullptr : expected[chosen + 1];
        std::unique_ptr<Node> removed(&*selected);
        const unsigned destroyed = Node::destroyed;
        auto next = list.erase(selected);
        expected.erase(expected.begin() + chosen);
        if (Node::destroyed != destroyed || list.end() != end ||
            !order(list, expected) ||
            (following ? next == end || &*next != following : next != end)) {
          return false;
        }
        auto* inserted = new Node(17);
        list.insert(next, *inserted);
        expected.insert(expected.begin() + chosen, inserted);
        removed.reset();
        good = Node::destroyed == destroyed + 1 && list.end() == end &&
               order(list, expected);
        for (unsigned i = 0; i != count; ++i) {
          if (i != chosen && &*positions[i] != expected[i]) {
            good = false;
          }
        }
        delete inserted;
      }
      if (!good || Node::alive != alive) {
        return false;
      }
    }
  }
  const unsigned alive = Node::alive;
  std::unique_ptr<Node> detached;
  {
    List owner;
    owner.push_back(*new Node(1));
    owner.push_back(*new Node(2));
    owner.push_back(*new Node(3));
    auto middle = owner.begin();
    ++middle;
    detached.reset(&*middle);
    auto next = owner.erase(middle);
    owner.insert(next, *new Node(4));
    if (owner.begin()->value != 1 || Node::alive != alive + 4) {
      return false;
    }
  }
  if (Node::alive != alive + 1) {
    return false;
  }
  detached.reset();
  return Node::alive == alive;
}

} // namespace

/*!
  \brief Run the embeddedlistsspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000642
  @verifies PPL-SPEC-000643
  @verifies PPL-SPEC-000644
  @verifies PPL-SPEC-000645
  @verifies PPL-SPEC-000646
  @verifies PPL-SPEC-000647
  @verifies PPL-SPEC-000648
  @verifies PPL-SPEC-000649
  @verifies PPL-SPEC-000650
*/
int
main() {
  struct Case {
    const char* name;
    bool (*run)();
  };

  const Case cases[] = {
    {"raw_link_ownership_and_positions", raw_link_ownership_and_positions},
    {"owning_insertion_orders_and_destruction",
     owning_insertion_orders_and_destruction},
    {"erasure_successors_reinsertion_and_reuse",
     erasure_successors_reinsertion_and_reuse},
    {"node_validity_hooks_and_exceptions",
     node_validity_hooks_and_exceptions},
    {"detached_nodes_survive_later_chain_edits",
     detached_nodes_survive_later_chain_edits}};
  for (const auto& test : cases) {
    if (!test.run()) {
      std::cerr << test.name << " failed\n";
      return 1;
    }
  }
  return Node::alive == 0 ? 0 : 1;
}
