/* Prolog PIP registry lifetime and identity tests.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */
#include "ppl_prolog_pip_handles.hh"
#include <cassert>
#include <cstddef>
#include <iostream>
#include <new>

using Parma_Polyhedra_Library::Interfaces::Prolog::PIP_Handle_Registry;
namespace {
/*! @verifies PPL-SPEC-001699 */
struct Node { int value = 0; };
/*! @verifies PPL-SPEC-001699 */
struct Problem {
  static inline int alive = 0;
  Node node;
  /*! @verifies PPL-SPEC-001699 */
  Problem() { ++alive; }
  /*! @verifies PPL-SPEC-001699 */
  ~Problem() { --alive; }
};
/*! @verifies PPL-SPEC-001699 */
using Registry = PIP_Handle_Registry<Problem, Node>;
/*! @verifies PPL-SPEC-001699 */
void check(bool condition) {
  if (!condition) throw std::runtime_error("PIP registry check failed");
}
/*! @verifies PPL-SPEC-001699 */
template <typename Exception, typename F> void rejects(F action) {
  bool rejected = false;
  try { action(); } catch (const Exception&) { rejected = true; }
  check(rejected);
}

//! Recycle the exact native address, independent of allocator heuristics.
//! @verifies PPL-SPEC-001699
struct Reused_Problem : Problem {
  static inline bool in_use = false;
  /*! @verifies PPL-SPEC-001699 */
  static void* operator new(std::size_t size);
  /*! @verifies PPL-SPEC-001699 */
  static void operator delete(void*) noexcept { in_use = false; }
};
/*! @verifies PPL-SPEC-001699 */
alignas(Reused_Problem) unsigned char reused_storage[sizeof(Reused_Problem)];
void* Reused_Problem::operator new(std::size_t size) {
  check(size == sizeof(Reused_Problem) && !in_use);
  in_use = true;
  return reused_storage;
}

/*! @verifies PPL-SPEC-001699 */
void identity_and_reuse() {
  PIP_Handle_Registry<Reused_Problem, Node> registry;
  auto& old = registry.insert(std::make_unique<Reused_Problem>());
  auto old_id = old.id, generation = old.generation;
  const Node* address = &old.problem->node;
  auto node = registry.publish(old, address);
  check(registry.publish(old, address) == node);
  check(registry.resolve(old_id, generation, node) == address);
  registry.erase(old_id);
  rejects<std::invalid_argument>([&] { registry.erase(old_id); });
  auto& fresh = registry.insert(std::make_unique<Reused_Problem>());
  check(&fresh.problem->node == address && fresh.id != old_id);
  auto new_node = registry.publish(fresh, &fresh.problem->node);
  rejects<std::invalid_argument>([&] { registry.resolve(old_id, generation, node); });
  check(registry.resolve(fresh.id, fresh.generation, new_node) == address);
  auto fresh_id = fresh.id;
  registry.clear_all();
  check(registry.size() == 0 && Problem::alive == 0);
  auto& reinitialized = registry.insert(std::make_unique<Reused_Problem>());
  check(reinitialized.id > fresh_id);
  rejects<std::invalid_argument>([&] { registry.owner(fresh_id); });
}

/*! @verifies PPL-SPEC-001699 */
void generations_and_memory() {
  Registry registry;
  auto& a = registry.insert(std::make_unique<Problem>());
  auto& b = registry.insert(std::make_unique<Problem>());
  auto a_id = a.id, old = a.generation;
  auto node = registry.publish(a, &a.problem->node);
  rejects<std::invalid_argument>([&] { registry.resolve(a.id, old, 0); });
  check(registry.publish(a, nullptr) == 0);
  check(registry.resolve(a.id, old, 0) == nullptr);
  registry.invalidate(a);
  check(a.nodes.empty() && a.node_ids.empty());
  rejects<std::invalid_argument>([&] { registry.resolve(a_id, old, node); });
  rejects<std::invalid_argument>([&] { registry.resolve(a_id, old, 0); });
  auto fresh = registry.publish(a, &a.problem->node);
  check(fresh == node); // Reused node ID is distinguished by its generation.
  auto ag = a.generation, bg = b.generation;
  registry.invalidate(a, b);
  check(a.generation == ag + 1 && b.generation == bg + 1);
  ag = a.generation; registry.invalidate(a, a);
  check(a.generation == ag + 1);
  registry.clear_all();
  check(Problem::alive == 0 && registry.size() == 0);
}

/*! @verifies PPL-SPEC-001699 */
void exhaustion() {
  Registry owners(2);
  auto id1 = owners.insert(std::make_unique<Problem>()).id;
  auto id2 = owners.insert(std::make_unique<Problem>()).id;
  owners.erase(id1); owners.erase(id2);
  rejects<std::length_error>([&] { owners.insert(std::make_unique<Problem>()); });
  check(Problem::alive == 0);

  Registry registry(2);
  auto& a = registry.insert(std::make_unique<Problem>());
  auto& b = registry.insert(std::make_unique<Problem>());
  Node x, y, z;
  auto xid = registry.publish(a, &x), yid = registry.publish(a, &y);
  rejects<std::length_error>([&] { registry.publish(a, &z); });
  check(registry.publish(a, &x) == xid && a.nodes.size() == 2);
  check(registry.resolve(a.id, a.generation, yid) == &y);
  registry.invalidate(a);
  check(registry.publish(a, &z) == 1);
  auto generation = a.generation;
  rejects<std::length_error>([&] { registry.invalidate(a); });
  check(a.generation == generation && registry.resolve(a.id, generation, 1) == &z);
  rejects<std::length_error>([&] { registry.invalidate(b, a); });
  check(b.generation == 1); // Failed two-owner invalidation is atomic.
}
} // namespace

/*! @verifies PPL-SPEC-001699 Checks owner and generation validation. */
int main() {
  try {
    identity_and_reuse(); check(Problem::alive == 0);
    generations_and_memory(); check(Problem::alive == 0);
    exhaustion(); check(Problem::alive == 0);
    return 0;
  }
  catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
