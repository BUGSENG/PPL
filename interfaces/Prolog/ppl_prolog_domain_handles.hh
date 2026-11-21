/* Checked numerical-domain and powerset-view handles for Prolog.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */
#ifndef PPL_ppl_prolog_domain_handles_hh
#define PPL_ppl_prolog_domain_handles_hh 1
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

/*! @satisfies PPL-SPEC-001697 Checks typed, non-reused owner identities.
    @satisfies PPL-SPEC-001698 Checks powerset generations and cursor ownership.
    Callers protect lookup, native use and mutation with the interface lock.
    Identities never wrap or restart at finalization. Borrowed views occupy
    only their owner's current generation. Iterators are explicitly owned
    resources: stale iterators can still be deleted without accessing a node. */
class Domain_Handle_Registry {
public:
  using Id = unsigned long;
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  struct Reference { Id owner; Id generation = 0; Id view = 0; };
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  template <typename T> static const void* type() {
    static unsigned char identity;
    return &identity;
  }
private:
  using Storage = std::unique_ptr<void, void(*)(void*)>;
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  template <typename T> static Storage storage(std::unique_ptr<T> object) {
    return {object.release(), [](void* p) { delete static_cast<T*>(p); }};
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  struct View { void* pointer; const void* type; };
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  struct View_Key {
    const void* type;
    void* pointer;
    /*! @satisfies PPL-SPEC-001697
        @satisfies PPL-SPEC-001698 */
    bool operator<(const View_Key& y) const {
      std::less<const void*> less;
      return less(type, y.type) || (type == y.type && less(pointer, y.pointer));
    }
  };
public:
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  struct Owner {
    Id id;
    Storage object;
    void* pointer;
    const void* type;
    bool powerset;
    Id generation = 1;
    Id last_view = 0;
    std::map<Id, View> views;
    std::map<View_Key, Id> view_ids;
    /*! @satisfies PPL-SPEC-001697
        @satisfies PPL-SPEC-001698 */
    Owner(Id n, Storage value, void* lookup, const void* key, bool set)
      : id(n), object(std::move(value)), pointer(lookup), type(key),
        powerset(set) { }
  };
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  struct Iterator {
    Storage object;
    const void* type;
    Id owner;
    Id generation;
  };

  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  explicit Domain_Handle_Registry(Id limit = LONG_MAX) : limit_(limit) {
    if (limit == 0 || limit > static_cast<Id>(LONG_MAX))
      throw std::invalid_argument("Invalid domain handle identity limit.");
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  template <typename T> Id insert(std::unique_ptr<T> object, bool powerset) {
    return insert_as<T>(std::move(object), powerset);
  }
  //! Lookup may use a common base, but destruction retains the concrete type.
  //! In particular, Polyhedron has no virtual destructor.
  //! @param object Native object whose ownership is transferred to the registry.
  //! @param powerset Whether the object can own borrowed disjunct views.
  //! @return The fresh identity used to retrieve the object as Lookup.
  //! @satisfies PPL-SPEC-001697
  //! @satisfies PPL-SPEC-001698
  template <typename Lookup, typename Native>
  Id insert_as(std::unique_ptr<Native> object, bool powerset) {
    if (!object) throw std::invalid_argument("Null domain object.");
    Lookup* pointer = object.get();
    Id id = advance(last_id_);
    owners_.try_emplace(id, id, storage(std::move(object)), pointer,
                        type<Lookup>(), powerset);
    return id;
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  Owner& owner(Id id) {
    auto i = owners_.find(id);
    if (i == owners_.end())
      throw std::invalid_argument("PPL Prolog domain handle is no longer valid.");
    return i->second;
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  View resolve(Reference ref) {
    Owner& o = owner(ref.owner);
    if (ref.view == 0 && ref.generation == 0)
      return {o.pointer, o.type};
    if (ref.generation != o.generation)
      throw std::invalid_argument("PPL Prolog powerset view is no longer valid.");
    auto v = o.views.find(ref.view);
    if (v == o.views.end())
      throw std::invalid_argument("Unregistered PPL Prolog disjunct view.");
    return v->second;
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  template <typename T> T* get(Reference ref) {
    View v = resolve(ref);
    if (v.type != type<T>())
      throw std::invalid_argument("PPL Prolog domain handle has the wrong type.");
    return static_cast<T*>(v.pointer);
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  void require_writable(Reference ref) {
    (void) resolve(ref);
    if (ref.view != 0)
      throw std::invalid_argument("Borrowed powerset disjuncts are read-only; "
                                  "make an owned copy to modify one.");
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  void erase(Reference ref) {
    require_writable(ref);
    auto record = owners_.extract(ref.owner);
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  void discard(Id id) noexcept { owners_.erase(id); }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  void check_invalidation(Id id) {
    Owner& o = owner(id);
    if (o.powerset && o.generation == limit_)
      throw std::length_error("PPL Prolog domain generations exhausted.");
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  void invalidate(Id id) {
    check_invalidation(id);
    Owner& o = owner(id);
    if (!o.powerset) return;
    ++o.generation;
    o.views.clear(); o.view_ids.clear(); o.last_view = 0;
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  template <typename T> Reference publish(Id id, T* pointer) {
    Owner& o = owner(id);
    if (!o.powerset || pointer == nullptr)
      throw std::invalid_argument("Invalid powerset disjunct publication.");
    View_Key key{type<T>(), pointer};
    auto existing = o.view_ids.find(key);
    if (existing != o.view_ids.end())
      return {id, o.generation, existing->second};
    Id n = advance(o.last_view);
    auto reverse = o.view_ids.emplace(key, n).first;
    try { o.views.emplace(n, View{pointer, type<T>()}); }
    catch (...) { o.view_ids.erase(reverse); throw; }
    return {id, o.generation, n};
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  template <typename T> Id insert_iterator(Id id, std::unique_ptr<T> object) {
    Owner& o = owner(id);
    if (!o.powerset || !object)
      throw std::invalid_argument("Invalid powerset iterator publication.");
    Id n = advance(last_id_);
    iterators_.emplace(n, Iterator{storage(std::move(object)), type<T>(),
                                  id, o.generation});
    return n;
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  Iterator& iterator(Id id, const void* expected, bool check_generation = true) {
    auto i = iterators_.find(id);
    if (i == iterators_.end() || i->second.type != expected)
      throw std::invalid_argument("Unknown or wrong-type Prolog powerset iterator.");
    Iterator& it = i->second;
    if (check_generation && owner(it.owner).generation != it.generation)
      throw std::invalid_argument("PPL Prolog powerset iterator is no longer valid.");
    return it;
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  Id iterator_owner_id(Id id) {
    auto it = iterators_.find(id);
    if (it == iterators_.end())
      throw std::invalid_argument("Unknown powerset iterator.");
    return it->second.owner;
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  template <typename T> T* get_iterator(Id id) {
    return static_cast<T*>(iterator(id, type<T>()).object.get());
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  template <typename T> void erase_iterator(Id id) {
    (void) iterator(id, type<T>(), false);
    iterators_.erase(id);
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  void discard_iterator(Id id) noexcept { iterators_.erase(id); }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  template <typename T> void refresh_iterator(Id id, Id owner_id) {
    Iterator& it = iterator(id, type<T>(), false);
    if (it.owner != owner_id)
      throw std::invalid_argument("Iterator belongs to another powerset.");
    it.generation = owner(owner_id).generation;
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  void clear_all() {
    // Delete native iterator objects before their containers.
    iterators_.clear();
    auto retired = std::move(owners_);
    owners_.clear();
  }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  std::size_t size() const { return owners_.size(); }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  std::size_t iterator_count() const { return iterators_.size(); }
private:
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  Id advance(Id& counter) const {
    if (counter == limit_)
      throw std::length_error("PPL Prolog domain handle identities exhausted.");
    return ++counter;
  }
  Id limit_;
  Id last_id_ = 0;
  std::map<Id, Owner> owners_;
  std::map<Id, Iterator> iterators_;
};
} // namespace Prolog
} // namespace Interfaces
} // namespace Parma_Polyhedra_Library
#endif
