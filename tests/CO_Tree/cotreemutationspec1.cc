/* Internal coefficient-tree mutation and coordinate contracts.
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
#include "throw_on_allocation.hh"
#include <algorithm>
#include <array>
#include <limits>
#include <map>
#include <set>
#include <vector>

namespace Parma_Polyhedra_Library {

struct CO_Tree_Test_Access {
  /*!
    @verifies PPL-SPEC-000621
  */
  static bool
  valid(const CO_Tree& tree) {
    return tree.OK();
  }
};
} // namespace Parma_Polyhedra_Library

namespace {

/*!
  @verifies PPL-SPEC-000616
  @verifies PPL-SPEC-000617
  @verifies PPL-SPEC-000618
  @verifies PPL-SPEC-000619
  @verifies PPL-SPEC-000620
  @verifies PPL-SPEC-000621
  @verifies PPL-SPEC-000622
  @verifies PPL-SPEC-000623
  @verifies PPL-SPEC-000624
*/
using Map = std::map<dimension_type, int>;
/*!
  @verifies PPL-SPEC-000616
  @verifies PPL-SPEC-000617
  @verifies PPL-SPEC-000618
  @verifies PPL-SPEC-000619
  @verifies PPL-SPEC-000620
  @verifies PPL-SPEC-000621
  @verifies PPL-SPEC-000622
  @verifies PPL-SPEC-000623
*/
const dimension_type largest = std::numeric_limits<dimension_type>::max() - 1;
/*!
  @verifies PPL-SPEC-000616
  @verifies PPL-SPEC-000617
  @verifies PPL-SPEC-000618
  @verifies PPL-SPEC-000619
  @verifies PPL-SPEC-000620
  @verifies PPL-SPEC-000621
  @verifies PPL-SPEC-000622
  @verifies PPL-SPEC-000623
*/
const std::array<dimension_type, 5> keys{{0, 3, 7, 11, largest}};
/*!
  @verifies PPL-SPEC-000616
  @verifies PPL-SPEC-000617
  @verifies PPL-SPEC-000618
  @verifies PPL-SPEC-000619
  @verifies PPL-SPEC-000620
  @verifies PPL-SPEC-000621
*/
const std::array<dimension_type, 13> queries{
  {0, 1, 2, 3, 4, 6, 7, 8, 10, 11, 12, largest - 1, largest}};

/*!
  @verifies PPL-SPEC-000616
  @verifies PPL-SPEC-000617
  @verifies PPL-SPEC-000618
  @verifies PPL-SPEC-000619
  @verifies PPL-SPEC-000620
  @verifies PPL-SPEC-000621
  @verifies PPL-SPEC-000622
  @verifies PPL-SPEC-000623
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
  @verifies PPL-SPEC-000616
  @verifies PPL-SPEC-000617
  @verifies PPL-SPEC-000618
  @verifies PPL-SPEC-000619
  @verifies PPL-SPEC-000620
  @verifies PPL-SPEC-000621
  @verifies PPL-SPEC-000622
  @verifies PPL-SPEC-000623
  @verifies PPL-SPEC-000624
*/
CO_Tree
tree_from(const Map& expected) {
  CO_Tree tree;
  for (auto i = expected.rbegin(); i != expected.rend(); ++i) {
    tree.insert(i->first, Coefficient(i->second));
  }
  return tree;
}

/*!
  @verifies PPL-SPEC-000616
  @verifies PPL-SPEC-000617
  @verifies PPL-SPEC-000618
  @verifies PPL-SPEC-000619
  @verifies PPL-SPEC-000620
  @verifies PPL-SPEC-000621
  @verifies PPL-SPEC-000622
  @verifies PPL-SPEC-000623
  @verifies PPL-SPEC-000624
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
  return i == tree.cend();
}

/*!
  @verifies PPL-SPEC-000619
  @verifies PPL-SPEC-000620
*/
bool
successor(CO_Tree::iterator actual, const CO_Tree& tree, const Map& expected,
          dimension_type removed) {
  const auto next = expected.upper_bound(removed);
  if (next == expected.end()) {
    return CO_Tree::const_iterator(actual) == tree.cend();
  }
  return CO_Tree::const_iterator(actual) != tree.cend() &&
         actual.index() == next->first && *actual == next->second;
}

/*!
  @verifies PPL-SPEC-000616
  @verifies PPL-SPEC-000617
  @verifies PPL-SPEC-000618
  @verifies PPL-SPEC-000622
  @verifies PPL-SPEC-000623
*/
std::vector<CO_Tree::iterator>
hints(CO_Tree& tree) {
  std::vector<CO_Tree::iterator> result;
  for (auto i = tree.begin(); i != tree.end(); ++i) {
    result.push_back(i);
  }
  result.push_back(tree.end());
  return result;
}

/*! @verifies PPL-SPEC-000616 Checks default insertion preserves existing
   values and stores new explicit zeros.
    @verifies PPL-SPEC-000617 Checks exact independent replacement/creation
   and external argument lifetimes.
    @verifies PPL-SPEC-000618 Checks every occupied/end hint has the same
   dictionary outcome.
*/
bool
default_explicit_and_hinted_insertions() {
  for (unsigned mask = 0; mask != 32; ++mask) {
    for (dimension_type key : queries) {
      for (unsigned form = 0; form != 4; ++form) {
        const Map original = model(mask);
        const std::size_t hint_count = original.size() + 1;
        for (std::size_t selected = 0; selected < (form < 2 ? 1 : hint_count);
             ++selected) {
          Map expected = original;
          CO_Tree tree = tree_from(expected);
          Coefficient argument(13);
          CO_Tree::iterator result;
          if (form == 0) {
            result = tree.insert(key);
          } else if (form == 1) {
            result = tree.insert(key, argument);
          } else {
            const auto current_hints = hints(tree);
            const auto hint = current_hints[selected];
            result = form == 2 ? tree.insert(hint, key)
                               : tree.insert(hint, key, argument);
          }
          if (form % 2) {
            expected[key] = 13;
          } else {
            expected.emplace(key, 0);
          }
          if (result.index() != key || *result != expected.at(key) ||
              !matches(tree, expected)) {
            return false;
          }
          argument = Coefficient(-17);
          if (!matches(tree, expected)) {
            return false;
          }
        }
      }
    }
  }
  CO_Tree survivor;
  {
    Coefficient temporary(-23);
    survivor.insert(9, temporary);
  }
  return matches(survivor, Map{{9, -23}});
}

/*! @verifies PPL-SPEC-000617 Checks borrowed donor entry values across
   overwrite, growth and rebalancing.
    @verifies PPL-SPEC-000618 Checks borrowed arguments with every live hint
   in small dictionaries.
*/
bool
borrowed_values_retain_entry_meaning() {
  for (unsigned mask = 1; mask != 32; ++mask) {
    const Map original = model(mask);
    for (const auto& donor : original) {
      for (dimension_type receiver : queries) {
        for (bool hinted : {false, true}) {
          for (std::size_t which = 0;
               which < (hinted ? original.size() + 1 : 1); ++which) {
            CO_Tree tree = tree_from(original);
            Map expected = original;
            const Coefficient& borrowed = *tree.bisect(donor.first);
            CO_Tree::iterator result;
            if (hinted) {
              result = tree.insert(hints(tree)[which], receiver, borrowed);
            } else {
              result = tree.insert(receiver, borrowed);
            }
            expected[receiver] = donor.second;
            if (result.index() != receiver || *result != donor.second ||
                !matches(tree, expected)) {
              return false;
            }
          }
        }
      }
    }
  }
  for (dimension_type count :
       {dimension_type(2), dimension_type(3), dimension_type(6),
        dimension_type(7), dimension_type(14), dimension_type(15),
        dimension_type(28), dimension_type(29), dimension_type(65)}) {
    for (unsigned place = 0; place != 3; ++place) {
      for (bool hinted : {false, true}) {
        Map expected;
        for (dimension_type i = 0; i < count; ++i) {
          expected[3 * i + 1] = int(i % 11) - 5;
        }
        CO_Tree tree = tree_from(expected);
        const dimension_type donor = place == 0   ? 1
                                     : place == 1 ? 3 * count - 2
                                                  : 3 * (count / 2) + 1;
        const dimension_type receiver = place == 0   ? 0
                                        : place == 1 ? 3 * count + 2
                                                     : 3 * (count / 2);
        const int old = expected.at(donor);
        const Coefficient& borrowed = *tree.bisect(donor);
        auto result = hinted ? tree.insert(tree.begin(), receiver, borrowed)
                             : tree.insert(receiver, borrowed);
        expected[receiver] = old;
        if (result.index() != receiver || *result != old ||
            !matches(tree, expected)) {
          return false;
        }
      }
    }
  }
#if PPL_COEFFICIENT_BITS == 0
  Coefficient big(1);
  mpz_mul_2exp(big.get_mpz_t(), big.get_mpz_t(), 1057);
  mpz_add_ui(big.get_mpz_t(), big.get_mpz_t(), 17);
  CO_Tree tree;
  tree.insert(1, big);
  tree.insert(3, -7);
  tree.insert(tree.begin(), 5, *tree.bisect(1));
  *tree.bisect(1) = Coefficient(2);
  if (tree.size() != 3 || !CO_Tree_Test_Access::valid(tree) ||
      *tree.bisect(3) != -7 ||
      mpz_cmp((*tree.bisect(5)).get_mpz_t(), big.get_mpz_t()) != 0) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000619 Checks present/absent erasure and strict
   successors against independent upper bounds.
    @verifies PPL-SPEC-000620 Checks every occupied iterator and survivor map,
   including complete removal.
*/
bool
key_and_iterator_erasure_models() {
  for (unsigned mask = 0; mask != 32; ++mask) {
    const Map original = model(mask);
    for (dimension_type key : queries) {
      CO_Tree tree = tree_from(original);
      Map expected = original;
      expected.erase(key);
      const auto result = tree.erase(key);
      if (!matches(tree, expected) ||
          !successor(result, tree, expected, key)) {
        return false;
      }
    }
    for (const auto& entry : original) {
      CO_Tree tree = tree_from(original);
      Map expected = original;
      expected.erase(entry.first);
      const auto result = tree.erase(tree.bisect(entry.first));
      if (!matches(tree, expected) ||
          !successor(result, tree, expected, entry.first)) {
        return false;
      }
      tree.insert(entry.first, Coefficient(entry.second));
      if (!matches(tree, original)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000621 Checks independent remove/decrement transforms,
 * including absent coordinates.
 */
bool
coordinate_removal_shifts_only_the_later_keys() {
  for (unsigned mask = 0; mask != 32; ++mask) {
    for (dimension_type key : queries) {
      const Map original = model(mask);
      Map expected;
      for (const auto& entry : original) {
        if (entry.first != key) {
          expected[entry.first > key ? entry.first - 1 : entry.first] =
            entry.second;
        }
      }
      CO_Tree tree = tree_from(original);
      tree.erase_element_and_shift_left(key);
      if (!matches(tree, expected)) {
        return false;
      }
    }
  }
  CO_Tree tree;
  Map expected;
  for (dimension_type i = 0; i < 37; ++i) {
    tree.insert(3 * i, Coefficient(int(i % 13) - 6));
    expected[3 * i] = int(i % 13) - 6;
  }
  for (dimension_type key :
       {dimension_type(0), dimension_type(1), dimension_type(7),
        dimension_type(32), dimension_type(108)}) {
    Map next;
    for (const auto& entry : expected) {
      if (entry.first != key) {
        next[entry.first > key ? entry.first - 1 : entry.first] =
          entry.second;
      }
    }
    expected = next;
    tree.erase_element_and_shift_left(key);
    if (!matches(tree, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000622 Checks suffix addition, zero/unaffected cases
 * and valid near-reserved transforms with live iterators.
 */
bool
coordinate_insertion_preserves_iterators_and_values() {
  for (unsigned mask = 0; mask != 32; ++mask) {
    for (dimension_type threshold :
         {dimension_type(0), dimension_type(3), dimension_type(8), largest,
          largest + 1}) {
      for (dimension_type amount :
           {dimension_type(0), dimension_type(1), dimension_type(2),
            dimension_type(5), largest + 1}) {
        const Map original = model(mask);
        if (!original.empty() && original.rbegin()->first >= threshold &&
            amount > largest - original.rbegin()->first) {
          continue;
        }
        Map expected;
        for (const auto& entry : original) {
          expected[entry.first >= threshold ? entry.first + amount
                                            : entry.first] = entry.second;
        }
        CO_Tree tree = tree_from(original);
        auto positions = hints(tree);
        positions.pop_back();
        std::vector<const void*> addresses;
        for (auto position : positions) {
          addresses.push_back(&*position);
        }
        const auto storage = tree.external_memory_in_bytes();
        tree.increase_keys_from(threshold, amount);
        if (!matches(tree, expected) ||
            tree.external_memory_in_bytes() != storage) {
          return false;
        }
        std::size_t index = 0;
        for (const auto& entry : expected) {
          if (positions[index].index() != entry.first ||
              *positions[index] != entry.second ||
              &*positions[index] != addresses[index]) {
            return false;
          }
          ++index;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000623 Checks every valid left-gap boundary, unchanged
 * physical coefficients and retained iterator positions.
 */
bool
fast_key_shifts_keep_live_positions() {
  for (unsigned mask = 1; mask != 32; ++mask) {
    const Map original = model(mask);
    for (auto chosen = original.begin(); chosen != original.end(); ++chosen) {
      const dimension_type low =
        chosen == original.begin() ? 0 : std::prev(chosen)->first + 1;
      std::set<dimension_type> destinations{low, chosen->first};
      if (chosen->first > low) {
        destinations.insert(chosen->first - 1);
      }
      for (dimension_type destination : destinations) {
        Map expected = original;
        expected.erase(chosen->first);
        expected[destination] = chosen->second;
        CO_Tree tree = tree_from(original);
        auto positions = hints(tree);
        positions.pop_back();
        std::vector<const void*> addresses;
        for (auto position : positions) {
          addresses.push_back(&*position);
        }
        const auto selected = tree.bisect(chosen->first);
        const auto storage = tree.external_memory_in_bytes();
        const long before = Test_Allocation::observed_outstanding();
        tree.fast_shift(destination, selected);
        if (Test_Allocation::observed_outstanding() != before ||
            !matches(tree, expected) ||
            tree.external_memory_in_bytes() != storage ||
            selected.index() != destination) {
          return false;
        }
        std::size_t index = 0;
        for (const auto& entry : expected) {
          if (positions[index].index() != entry.first ||
              *positions[index] != entry.second ||
              &*positions[index] != addresses[index]) {
            return false;
          }
          ++index;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000624 Checks both replacement-array failures for every
 * insertion/removal form, source owners and successful retries.
 */
bool
backing_growth_and_shrink_failures_preserve_the_map() {
  for (unsigned operation = 0; operation != 7; ++operation) {
    for (bool alias : {false, true}) {
      for (long failure = 0; failure != 2; ++failure) {
        if (alias && operation != 1 && operation != 3) {
          continue;
        }
        Map expected = operation < 4 ? Map{{1, -3}, {3, 7}}
                                     : Map{{1, -3}, {3, 7}, {5, 11}};
        CO_Tree tree = tree_from(expected);
        std::map<dimension_type, const void*> addresses;
        for (auto i = tree.begin(); i != tree.end(); ++i) {
          addresses[i.index()] = &*i;
        }
        const auto storage = tree.external_memory_in_bytes();
        const auto& end = tree.end();
        const auto& cend = static_cast<const CO_Tree&>(tree).cend();
        Coefficient independent(13);
        const Coefficient& argument = alias ? *tree.bisect(1) : independent;
        const int inserted = alias ? -3 : 13;
        const long baseline = Test_Allocation::observed_outstanding();
        bool caught = false;
        auto mutate = [&]() {
          if (operation == 0) {
            tree.insert(5);
          } else if (operation == 1) {
            tree.insert(5, argument);
          } else if (operation == 2) {
            tree.insert(tree.begin(), 5);
          } else if (operation == 3) {
            tree.insert(tree.begin(), 5, argument);
          } else if (operation == 4) {
            tree.erase(5);
          } else if (operation == 5) {
            tree.erase(tree.bisect(3));
          } else {
            tree.erase_element_and_shift_left(3);
          }
        };
        Test_Allocation::countdown = failure;
        try {
          mutate();
        } catch (const std::bad_alloc&) {
          caught = true;
        } catch (...) {
          Test_Allocation::countdown = -1;
          throw;
        }
        const auto remaining = Test_Allocation::observed_countdown();
        Test_Allocation::countdown = -1;
        if (!caught || remaining != -1 ||
            Test_Allocation::observed_outstanding() != baseline ||
            !matches(tree, expected) ||
            tree.external_memory_in_bytes() != storage) {
          return false;
        }
        for (auto i = tree.begin(); i != tree.end(); ++i) {
          if (&*i != addresses.at(i.index())) {
            return false;
          }
        }
        auto i = tree.begin();
        auto c = tree.cbegin();
        for (std::size_t n = 0; n < expected.size(); ++n) {
          ++i;
          ++c;
        }
        if (i != end || c != cend) {
          return false;
        }
        mutate();
        if (operation < 4) {
          expected[5] = (operation == 0 || operation == 2) ? 0 : inserted;
        } else if (operation == 4) {
          expected.erase(5);
        } else if (operation == 5) {
          expected.erase(3);
        } else {
          expected.erase(3);
          const int tail = expected.at(5);
          expected.erase(5);
          expected[4] = tail;
        }
        if (!matches(tree, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000621 */
bool
bulk_erasure_and_reindexing_preserve_the_ordered_map() {
  for (dimension_type size : {dimension_type(0), dimension_type(1),
                              dimension_type(8)}) {
    for (unsigned pattern = 0; pattern != 4; ++pattern) {
      Map original;
      for (dimension_type i = 0; i < size; ++i) {
        if (pattern == 1 || (pattern == 2 && i % 2 == 0)
            || (pattern == 3 && i % 3 == 1)) original[i] = int(i % 5) - 2;
      }
      for (unsigned removed = 0; removed < (1U << size); ++removed) {
        for (unsigned stride : {1U, 3U}) {
          std::vector<dimension_type> map(size, not_a_dimension()), kept;
          for (dimension_type i = 0; i < size; ++i) {
            if (!(removed & (1U << i))) {
              map[i] = stride * kept.size();
              kept.push_back(i);
            }
          }
          Map expected;
          for (dimension_type i = 0; i < kept.size(); ++i) {
            const auto entry = original.find(kept[i]);
            if (entry != original.end()) expected[stride*i] = entry->second;
          }
          CO_Tree tree = tree_from(original);
          const auto& end = tree.end();
          const auto& cend = static_cast<const CO_Tree&>(tree).cend();
          tree.erase_and_reindex(map);
          if (!matches(tree, expected)) return false;
          auto e = tree.begin();
          auto c = tree.cbegin();
          for (dimension_type i = 0; i < expected.size(); ++i) { ++e; ++c; }
          if (e != end || c != cend) return false;
          tree.insert(stride*size + 1, Coefficient(7));
          expected[stride*size + 1] = 7;
          if (!matches(tree, expected)) return false;
        }
      }
    }
  }
  // Force repeated backing-array shrinkage. Failed erasures retain old keys;
  // survivors of completed erasures must still have their original values.
  bool observed_failure = false;
  for (long failure = 0; failure != 12; ++failure) {
    Map original;
    for (dimension_type i = 0; i != 37; ++i) original[i] = int(i % 13) - 6;
    CO_Tree tree = tree_from(original);
    std::vector<dimension_type> map(37, not_a_dimension());
    map[36] = 0;
    Test_Allocation::countdown = failure;
    bool caught = false;
    try { tree.erase_and_reindex(map); }
    catch (const std::bad_alloc&) { caught = true; }
    catch (...) { Test_Allocation::countdown = -1; throw; }
    Test_Allocation::countdown = -1;
    if (!CO_Tree_Test_Access::valid(tree)) return false;
    if (caught) {
      observed_failure = true;
      for (auto e = tree.begin(); e != tree.end(); ++e) {
        if (original.find(e.index()) == original.end()
            || *e != original.at(e.index())) return false;
      }
      tree.erase_and_reindex(map);
    }
    if (!matches(tree, Map{{0, original.at(36)}})) return false;
  }
  return observed_failure;
}

} // namespace

BEGIN_MAIN
DO_TEST(bulk_erasure_and_reindexing_preserve_the_ordered_map);
DO_TEST(default_explicit_and_hinted_insertions);
DO_TEST(borrowed_values_retain_entry_meaning);
DO_TEST(key_and_iterator_erasure_models);
DO_TEST(coordinate_removal_shifts_only_the_later_keys);
DO_TEST(coordinate_insertion_preserves_iterators_and_values);
DO_TEST(fast_key_shifts_keep_live_positions);
DO_TEST(backing_growth_and_shrink_failures_preserve_the_map);
END_MAIN
