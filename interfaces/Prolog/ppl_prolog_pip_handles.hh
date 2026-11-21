/* Owner and generation registry for Prolog PIP handles.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */
#ifndef PPL_ppl_prolog_pip_handles_hh
#define PPL_ppl_prolog_pip_handles_hh 1

#include <climits>
#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <stdexcept>
#include <utility>

namespace Parma_Polyhedra_Library {
namespace Interfaces {
namespace Prolog {

/*! @satisfies PPL-SPEC-001699 Checks PIP owner identities and tree generations.
    Own problems and identify published nodes without exporting addresses.
    Callers serialize every lookup, native use and mutation. Owner identities
    survive clear_all(); generations never wrap. Only the current generation
    retains node records. The type parameters also permit deterministic lifetime
    and address-reuse tests independently of the numerical solver. */
template <typename Problem, typename Node>
class PIP_Handle_Registry {
public:
  using Id = unsigned long;
  /*! @satisfies PPL-SPEC-001699 */
  struct Owner {
    Id id;
    Id generation = 1;
    Id last_node = 0;
    std::unique_ptr<Problem> problem;
    std::map<Id, const Node*> nodes;
    std::map<const Node*, Id, std::less<const Node*>> node_ids;

    /*! @satisfies PPL-SPEC-001699 */
    Owner(Id identity, std::unique_ptr<Problem> object)
      : id(identity), problem(std::move(object)) {
    }
  };

  //! A small limit exercises exhaustion without changing production arithmetic.
  //! @param limit Largest permitted identity, between one and LONG_MAX inclusive.
  //! @satisfies PPL-SPEC-001699
  explicit PIP_Handle_Registry(Id limit = LONG_MAX) : limit_(limit) {
    if (limit == 0 || limit > static_cast<Id>(LONG_MAX))
      throw std::invalid_argument("Invalid PIP handle identity limit.");
  }

  /*! @satisfies PPL-SPEC-001699 */
  Owner& insert(std::unique_ptr<Problem> problem) {
    if (!problem) throw std::invalid_argument("Null PIP problem.");
    const Id id = advance(last_owner_);
    return owners_.try_emplace(id, id, std::move(problem)).first->second;
  }

  /*! @satisfies PPL-SPEC-001699 */
  Owner& owner(Id id) {
    auto i = owners_.find(id);
    if (i == owners_.end())
      throw std::invalid_argument("PPL Prolog PIP problem handle is no longer valid.");
    return i->second;
  }

  /*! @satisfies PPL-SPEC-001699 */
  void erase(Id id) {
    auto i = owners_.find(id);
    if (i == owners_.end())
      throw std::invalid_argument("PPL Prolog PIP problem handle is no longer valid.");
    // Withdraw the identity before destroying its native problem.
    auto record = owners_.extract(i);
  }

  /*! @satisfies PPL-SPEC-001699 */
  void clear_all() {
    // Do not reset last_owner_: old terms must not identify new allocations.
    auto retired = std::move(owners_);
    owners_.clear();
  }

  /*! @satisfies PPL-SPEC-001699 */
  void invalidate(Owner& a) {
    check_generation(a);
    invalidate_unchecked(a);
  }

  /*! @satisfies PPL-SPEC-001699 */
  void invalidate(Owner& a, Owner& b) {
    // Exhaustion must not invalidate only one side of an unperformed swap.
    check_generation(a);
    check_generation(b);
    invalidate_unchecked(a);
    if (&a != &b) invalidate_unchecked(b);
  }

  /*! @satisfies PPL-SPEC-001699 */
  Id publish(Owner& owner, const Node* node) {
    if (node == nullptr) {
      owner.nodes.emplace(0, nullptr);
      return 0;
    }
    auto existing = owner.node_ids.find(node);
    if (existing != owner.node_ids.end()) return existing->second;
    const Id id = advance(owner.last_node);
    auto reverse = owner.node_ids.emplace(node, id).first;
    try {
      owner.nodes.emplace(id, node);
    }
    catch (...) {
      owner.node_ids.erase(reverse);
      throw;
    }
    return id;
  }

  /*! @satisfies PPL-SPEC-001699 */
  const Node* resolve(Id owner_id, Id generation, Id node_id) {
    Owner& record = owner(owner_id);
    if (record.generation != generation)
      throw std::invalid_argument("PPL Prolog PIP tree handle is no longer valid.");
    auto node = record.nodes.find(node_id);
    if (node == record.nodes.end())
      throw std::invalid_argument("Unregistered PPL Prolog PIP tree handle.");
    return node->second;
  }

  /*! @satisfies PPL-SPEC-001699 */
  std::size_t size() const { return owners_.size(); }

private:
  /*! @satisfies PPL-SPEC-001699 */
  Id advance(Id& counter) const {
    if (counter == limit_)
      throw std::length_error("PPL Prolog PIP handle identities exhausted.");
    return ++counter;
  }
  /*! @satisfies PPL-SPEC-001699 */
  void check_generation(const Owner& owner) const {
    if (owner.generation == limit_)
      throw std::length_error("PPL Prolog PIP handle generations exhausted.");
  }
  /*! @satisfies PPL-SPEC-001699 */
  void invalidate_unchecked(Owner& owner) {
    ++owner.generation;
    owner.nodes.clear();
    owner.node_ids.clear();
    owner.last_node = 0;
  }
  Id limit_;
  Id last_owner_ = 0;
  std::map<Id, Owner> owners_;
};

} // namespace Prolog
} // namespace Interfaces
} // namespace Parma_Polyhedra_Library
#endif
