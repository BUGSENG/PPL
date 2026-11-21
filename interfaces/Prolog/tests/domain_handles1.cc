/* Prolog domain/view identity and lifetime tests.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */
#include "ppl_prolog_domain_handles.hh"
#include <list>
#include <iostream>
#include <new>
using Parma_Polyhedra_Library::Interfaces::Prolog::Domain_Handle_Registry;
namespace {
/*! @verifies PPL-SPEC-001697
    @verifies PPL-SPEC-001698 */
void check(bool c) { if (!c) throw std::runtime_error("domain registry check failed"); }
/*! @verifies PPL-SPEC-001697
    @verifies PPL-SPEC-001698 */
template <typename E, typename F> void rejects(F f) {
  bool caught=false; try { f(); } catch (const E&) { caught=true; } check(caught);
}
/*! @verifies PPL-SPEC-001697
    @verifies PPL-SPEC-001698 */
struct Set {
  static inline int alive=0;
  std::list<int> values{1,2};
  /*! @verifies PPL-SPEC-001697
      @verifies PPL-SPEC-001698 */
  Set() { ++alive; }
  /*! @verifies PPL-SPEC-001697
      @verifies PPL-SPEC-001698 */
  ~Set() { --alive; }
};
/*! @verifies PPL-SPEC-001697
    @verifies PPL-SPEC-001698 */
struct Reused : Set {
  static inline bool occupied=false;
  /*! @verifies PPL-SPEC-001697
      @verifies PPL-SPEC-001698 */
  static void* operator new(std::size_t);
  /*! @verifies PPL-SPEC-001697
      @verifies PPL-SPEC-001698 */
  static void operator delete(void*) noexcept { occupied=false; }
};
/*! @verifies PPL-SPEC-001697
    @verifies PPL-SPEC-001698 */
alignas(Reused) unsigned char bytes[sizeof(Reused)];
void* Reused::operator new(std::size_t n) {
  check(n==sizeof(Reused) && !occupied); occupied=true; return bytes;
}
/*! @verifies PPL-SPEC-001697
    @verifies PPL-SPEC-001698 */
using Registry=Domain_Handle_Registry;
/*! @verifies PPL-SPEC-001697
    @verifies PPL-SPEC-001698 */
using It=std::list<int>::const_iterator;
/*! @verifies PPL-SPEC-001697
    @verifies PPL-SPEC-001698 */
void views_and_iterators() {
  Registry r;
  auto id=r.insert(std::make_unique<Set>(),true);
  auto* set=r.get<Set>({id});
  auto view=r.publish(id,&set->values.front());
  check(r.publish(id,&set->values.front()).view==view.view);
  check(*r.get<int>(view)==1);
  rejects<std::invalid_argument>([&] { r.get<double>(view); });
  rejects<std::invalid_argument>([&] { r.require_writable(view); });
  rejects<std::invalid_argument>([&] { r.erase(view); });
  auto cursor=r.insert_iterator(id,std::make_unique<It>(set->values.begin()));
  auto copy=r.insert_iterator(id,std::make_unique<It>(*r.get_iterator<It>(cursor)));
  check(**r.get_iterator<It>(cursor)==1);
  r.invalidate(id);
  check(r.owner(id).views.empty() && r.owner(id).view_ids.empty());
  rejects<std::invalid_argument>([&] { r.get<int>(view); });
  rejects<std::invalid_argument>([&] { r.get_iterator<It>(cursor); });
  r.refresh_iterator<It>(cursor,id);
  check(**r.get_iterator<It>(cursor)==1);
  rejects<std::invalid_argument>([&] { r.get_iterator<It>(copy); });
  r.erase_iterator<It>(copy);
  r.erase({id}); check(Set::alive==0);
  rejects<std::invalid_argument>([&] { r.get_iterator<It>(cursor); });
  // Destruction of an invalidated iterator never dereferences its old node.
  r.erase_iterator<It>(cursor); check(r.iterator_count()==0);
  rejects<std::invalid_argument>([&] { r.erase_iterator<It>(cursor); });
}
/*! @verifies PPL-SPEC-001697
    @verifies PPL-SPEC-001698 */
void address_reuse() {
  Registry r;
  auto old=r.insert(std::make_unique<Reused>(),true);
  auto* address=r.get<Reused>({old});
  auto view=r.publish(old,&address->values.front());
  r.erase({old});
  auto fresh=r.insert(std::make_unique<Reused>(),true);
  check(r.get<Reused>({fresh})==address && fresh!=old);
  rejects<std::invalid_argument>([&] { r.get<int>(view); });
  r.clear_all(); check(Set::alive==0 && r.size()==0);
  auto next=r.insert(std::make_unique<Reused>(),true);
  check(next>fresh);
}
/*! @verifies PPL-SPEC-001697
    @verifies PPL-SPEC-001698 */
void concrete_destruction() {
  struct Prefix { int tag = 3; };
  struct Derived : Prefix, Set {
    int& live;
    explicit Derived(int& count) : live(count) { ++live; }
    ~Derived() { --live; }
  };
  Registry r;
  int live = 0;
  auto value = std::make_unique<Derived>(live);
  Set* base = value.get();
  auto id = r.insert_as<Set>(std::move(value), false);
  check(r.get<Set>({id}) == base && live == 1);
  r.erase({id});
  check(live == 0 && Set::alive == 0);
}
/*! @verifies PPL-SPEC-001697
    @verifies PPL-SPEC-001698 */
void exhaustion() {
  Registry r(2);
  auto id=r.insert(std::make_unique<Set>(),true);
  int a=1,b=2,c=3;
  auto first=r.publish(id,&a);r.publish(id,&b);
  rejects<std::length_error>([&] { r.publish(id,&c); });
  check(r.get<int>(first)==&a);
  r.invalidate(id);
  rejects<std::invalid_argument>([&] { r.get<int>(first); });
  auto fresh=r.publish(id,&c);
  rejects<std::length_error>([&] { r.invalidate(id); });
  check(r.get<int>(fresh)==&c);
  auto cursor=r.insert_iterator(id,std::make_unique<It>(r.get<Set>({id})->values.begin()));
  rejects<std::length_error>([&] { r.insert(std::make_unique<Set>(),false); });
  check(Set::alive==1);
  r.clear_all(); check(Set::alive==0 && r.iterator_count()==0);
  rejects<std::invalid_argument>([&] { r.get_iterator<It>(cursor); });
}
}
/*! @verifies PPL-SPEC-001697 Checks destruction, reuse and exhaustion.
    @verifies PPL-SPEC-001698 Checks views, cursors and invalidation. */
int main() {
  try { views_and_iterators(); address_reuse(); concrete_destruction(); exhaustion(); check(Set::alive==0); }
  catch (const std::exception& e) { std::cerr<<e.what()<<'\n';return 1; }
  return 0;
}
