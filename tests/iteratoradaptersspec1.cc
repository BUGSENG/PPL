/* Internal borrowed iterator-adapter contracts.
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

#include "Ptr_Iterator_defs.hh"
#include "EList_Iterator_defs.hh"
#include "Doubly_Linked_Object_defs.hh"
#include <array>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <type_traits>
#include <utility>

namespace {

namespace Impl = Parma_Polyhedra_Library::Implementation;

/*!
  \brief Independently counted pointee for pointer-iterator borrowing checks.
  @verifies PPL-SPEC-000631
  @verifies PPL-SPEC-000633
*/
struct Cell {
  int value;

  /*!
    \brief Independently counted pointee for pointer-iterator borrowing
      checks.
    @verifies PPL-SPEC-000631
    @verifies PPL-SPEC-000633
  */
  Cell() : value(0) {
  }

  /*!
    \brief Independently counted pointee for pointer-iterator borrowing
      checks.
    @verifies PPL-SPEC-000631
    @verifies PPL-SPEC-000633
  */
  Cell(const Cell&) = delete;
  /*!
    \brief Independently counted pointee for pointer-iterator borrowing
      checks.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000631
    @verifies PPL-SPEC-000633
  */
  Cell&
  operator=(const Cell&) = delete;
};

/*!
  @verifies PPL-SPEC-000631
  @verifies PPL-SPEC-000632
  @verifies PPL-SPEC-000633
  @verifies PPL-SPEC-000634
  @verifies PPL-SPEC-000635
  @verifies PPL-SPEC-000636
*/
using Mutable = Impl::Ptr_Iterator<Cell*>;
/*!
  @verifies PPL-SPEC-000631
  @verifies PPL-SPEC-000632
  @verifies PPL-SPEC-000633
  @verifies PPL-SPEC-000634
  @verifies PPL-SPEC-000635
  @verifies PPL-SPEC-000636
*/
using Constant = Impl::Ptr_Iterator<const Cell*>;
static_assert(std::is_same<Mutable::iterator_category,
                           std::random_access_iterator_tag>::value);
static_assert(std::is_same<Mutable::value_type, Cell>::value);
static_assert(std::is_same<Constant::value_type, Cell>::value);
static_assert(std::is_same<Mutable::difference_type, std::ptrdiff_t>::value);
static_assert(std::is_same<Mutable::pointer, Cell*>::value);
static_assert(std::is_same<Constant::pointer, const Cell*>::value);
static_assert(std::is_same<Mutable::reference, Cell&>::value);
static_assert(std::is_same<Constant::reference, const Cell&>::value);

/*! @verifies PPL-SPEC-000631 Checks inherited pointer traits and borrowed
   element identity without copying elements.
    @verifies PPL-SPEC-000632 Checks value-initialized null positions,
   binding, copying, const conversion and assignment.
    @verifies PPL-SPEC-000633 Checks dereference, member selection and
   subscript preserve exact object identities and constness.
*/
bool
pointer_lifetime_and_access() {
  Mutable unbound, another;
  Constant null_const(unbound), another_null_const;
  if (unbound != another || null_const != another_null_const ||
      null_const != unbound || !(unbound == null_const)) {
    return false;
  }
  std::array<Cell, 9> cells;
  for (std::size_t i = 0; i != cells.size(); ++i) {
    cells[i].value = static_cast<int>(3 * i) - 7;
  }
  Mutable first(cells.data());
  Mutable copied(first), assigned;
  assigned = first;
  Constant converted(first), constant_assigned;
  constant_assigned = first;
  if (&*first != cells.data() || first.operator->() != cells.data() ||
      copied != first || assigned != first || converted != first ||
      constant_assigned != first) {
    return false;
  }
  ++first;
  if (copied != Mutable(cells.data()) || assigned != copied ||
      converted != copied || constant_assigned != copied) {
    return false;
  }
  --first;
  const Mutable& pointer_self = assigned;
  assigned = pointer_self;
  if (assigned != first) {
    return false;
  }
  for (std::ptrdiff_t position = 0; position != 9; ++position) {
    Mutable middle(cells.data() + position);
    const Mutable frozen(middle);
    const Constant read_only(middle);
    for (std::ptrdiff_t offset = -position; offset != 9 - position;
         ++offset) {
      Cell* expected = cells.data() + position + offset;
      if (&middle[offset] != expected || &frozen[offset] != expected ||
          &read_only[offset] != expected) {
        return false;
      }
      middle[offset].value = static_cast<int>(position - offset);
      if (read_only[offset].value != expected->value) {
        return false;
      }
    }
  }
  std::swap(copied, unbound);
  if (unbound != first || copied != another) {
    return false;
  }
  Mutable moved(std::move(unbound));
  assigned = std::move(moved);
  return assigned == first && &*converted == cells.data() &&
         first->value == cells[0].value;
}

/*! @verifies PPL-SPEC-000634 Checks exact prefix/postfix results and returned
   object identities in both directions.
    @verifies PPL-SPEC-000635 Checks every valid positive/negative array
   offset and member/free difference.
    @verifies PPL-SPEC-000636 Checks mixed mutable/const equality, ordering
   and distance against independent array ordinals.
*/
bool
pointer_range_algebra() {
  std::array<Cell, 9> cells;
  for (std::ptrdiff_t i = 0; i <= 9; ++i) {
    Mutable position(cells.data() + i);
    Constant constant(position);
    for (std::ptrdiff_t j = 0; j <= 9; ++j) {
      Mutable other(cells.data() + j);
      Constant other_constant(other);
      auto comparison = [i, j](const auto& left, const auto& right) {
        return (left == right) == (i == j) && (left != right) == (i != j) &&
               (left < right) == (i < j) && (left <= right) == (i <= j) &&
               (left > right) == (i > j) && (left >= right) == (i >= j) &&
               Impl::operator-(left, right) == i - j;
      };
      if (!comparison(position, other) ||
          !comparison(position, other_constant) ||
          !comparison(constant, other) ||
          !comparison(constant, other_constant) ||
          position.operator-(other) != i - j ||
          constant.operator-(other_constant) != i - j ||
          Impl::operator-(position, other_constant) != i - j ||
          Impl::operator-(constant, other) != i - j) {
        return false;
      }
      const std::ptrdiff_t offset = j - i;
      if (position + offset != other || offset + position != other ||
          position - (-offset) != other ||
          constant + offset != other_constant ||
          offset + constant != other_constant ||
          constant - (-offset) != other_constant) {
        return false;
      }
      Mutable advanced(position), retreated(position);
      Constant const_advanced(constant), const_retreated(constant);
      if (&(advanced += offset) != &advanced || advanced != other ||
          &(retreated -= -offset) != &retreated || retreated != other ||
          &(const_advanced += offset) != &const_advanced ||
          const_advanced != other_constant ||
          &(const_retreated -= -offset) != &const_retreated ||
          const_retreated != other_constant) {
        return false;
      }
    }
    if (i < 9) {
      Mutable a(position), b(position);
      Constant c(constant), d(constant);
      if (&++a != &a || a != Mutable(cells.data() + i + 1) ||
          b++ != position || b != a || &++c != &c ||
          c != Constant(cells.data() + i + 1) || d++ != constant || d != c) {
        return false;
      }
    }
    if (i > 0) {
      Mutable a(position), b(position);
      Constant c(constant), d(constant);
      if (&--a != &a || a != Mutable(cells.data() + i - 1) ||
          b-- != position || b != a || &--c != &c ||
          c != Constant(cells.data() + i - 1) || d-- != constant || d != c) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Failure-capable pointer object for iterator storage/lifetime checks.
  @verifies PPL-SPEC-000631
  @verifies PPL-SPEC-000632
*/
struct Pointer_Failure {};

/*!
  \brief Failure-capable pointer object for iterator storage/lifetime checks.
  @verifies PPL-SPEC-000631
  @verifies PPL-SPEC-000632
*/
struct Throwing_Pointer {
  using iterator_category = std::random_access_iterator_tag;
  using value_type = Cell;
  using difference_type = std::ptrdiff_t;
  using pointer = Cell*;
  using reference = Cell&;
  static int alive;
  static bool fail;
  Cell* p;

  /*!
    \brief Failure-capable pointer object for iterator storage/lifetime
      checks.
    \param value Value supplied to this contract check.
    @verifies PPL-SPEC-000631
    @verifies PPL-SPEC-000632
  */
  explicit Throwing_Pointer(Cell* value = nullptr) : p(value) {
    if (fail) {
      throw Pointer_Failure();
    }
    ++alive;
  }

  /*!
    \brief Failure-capable pointer object for iterator storage/lifetime
      checks.
    \param other Source control object whose value or ownership is copied or
      moved.
    @verifies PPL-SPEC-000631
    @verifies PPL-SPEC-000632
  */
  Throwing_Pointer(const Throwing_Pointer& other) : p(other.p) {
    if (fail) {
      throw Pointer_Failure();
    }
    ++alive;
  }

  /*!
    \brief Failure-capable pointer object for iterator storage/lifetime
      checks.
    \param other Source control object whose value or ownership is copied or
      moved.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000631
    @verifies PPL-SPEC-000632
  */
  Throwing_Pointer&
  operator=(const Throwing_Pointer& other) {
    if (fail) {
      throw Pointer_Failure();
    }
    p = other.p;
    return *this;
  }

  /*!
    \brief Failure-capable pointer object for iterator storage/lifetime
      checks.
    @verifies PPL-SPEC-000631
    @verifies PPL-SPEC-000632
  */
  ~Throwing_Pointer() {
    --alive;
  }

  /*!
    \brief Failure-capable pointer object for iterator storage/lifetime
      checks.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000631
    @verifies PPL-SPEC-000632
  */
  Cell&
  operator*() const {
    return *p;
  }
};

int Throwing_Pointer::alive = 0;
bool Throwing_Pointer::fail = false;

/*! @verifies PPL-SPEC-000631 Checks underlying pointer-object exceptions
   propagate without taking element ownership.
    @verifies PPL-SPEC-000632 Checks failed default/binding/copy construction
   releases completed pointer subobjects.
*/
bool
underlying_pointer_failures_and_lifetime() {
  Cell cell;
  using Adapter = Impl::Ptr_Iterator<Throwing_Pointer>;
  for (unsigned operation = 0; operation != 4; ++operation) {
    {
      Throwing_Pointer pointer(&cell);
      Adapter source(pointer), target(pointer);
      const int baseline = Throwing_Pointer::alive;
      bool caught = false;
      Throwing_Pointer::fail = true;
      try {
        if (operation == 0) {
          Adapter failed;
        } else if (operation == 1) {
          Adapter failed(pointer);
        } else if (operation == 2) {
          Adapter failed(source);
        } else {
          target = source;
        }
      } catch (const Pointer_Failure&) {
        caught = true;
      } catch (...) {
        Throwing_Pointer::fail = false;
        throw;
      }
      Throwing_Pointer::fail = false;
      if (!caught || Throwing_Pointer::alive != baseline ||
          &*source != &cell || &*target != &cell) {
        return false;
      }
    }
    if (Throwing_Pointer::alive != 0) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000640
*/
struct Node : Impl::Doubly_Linked_Object {
  int value;

  /*!
    @verifies PPL-SPEC-000640
  */
  explicit Node(int v) : Impl::Doubly_Linked_Object(this, this), value(v) {
  }

  /*!
    @verifies PPL-SPEC-000640
  */
  Node(const Node&) = delete;
  /*!
    @verifies PPL-SPEC-000640
  */
  Node&
  operator=(const Node&) = delete;
};

/*!
  @verifies PPL-SPEC-000637
  @verifies PPL-SPEC-000638
  @verifies PPL-SPEC-000639
  @verifies PPL-SPEC-000640
  @verifies PPL-SPEC-000641
*/
using Linked = Impl::EList_Iterator<Node>;
/*!
  @verifies PPL-SPEC-000637
  @verifies PPL-SPEC-000638
  @verifies PPL-SPEC-000639
  @verifies PPL-SPEC-000640
  @verifies PPL-SPEC-000641
*/
using Const_Linked = Impl::EList_Iterator<const Node>;
static_assert(std::is_constructible_v<Const_Linked,
                                    const Impl::Doubly_Linked_Object*>);
static_assert(!std::is_constructible_v<Linked,
                                     const Impl::Doubly_Linked_Object*>);
static_assert(sizeof(Linked) == sizeof(Const_Linked));

static_assert(std::is_same<decltype(*std::declval<Linked&>()), Node&>::value);
static_assert(
  std::is_same<decltype(*std::declval<Const_Linked&>()), const Node&>::value);

/*! @verifies PPL-SPEC-000637 Checks nonowning positions on a valid embedded
   ring and preservation of node identity after relinking.
    @verifies PPL-SPEC-000638 Checks binding before use, copy/assignment,
   null-bound equality and nonowning destruction.
    @verifies PPL-SPEC-000639 Checks exact object references and
   const-qualified member access.
    @verifies PPL-SPEC-000641 Checks node-identity equality, sentinel identity
   and inequality.
*/
bool
linked_binding_access_and_identity() {
  Node anchor(-1), first(2), second(5), third(8);
  anchor.insert_before(first);
  anchor.insert_before(second);
  anchor.insert_before(third);
  Linked position; // Bind the default-constructed storage before reading it.
  if (&(position = &first) != &position) {
    return false;
  }
  Linked copied(position), assigned(&second);
  assigned = position;
  Const_Linked readonly(&first);
  if (position != copied || assigned != copied || &*position != &first ||
      position.operator->() != &first || &*readonly != &first ||
      readonly.operator->() != &first) {
    return false;
  }
  ++position;
  if (&*position != &second || &*copied != &first || assigned != copied) {
    return false;
  }
  position = &first;
  const Linked& linked_self = assigned;
  assigned = linked_self;
  if (assigned != position || !(readonly == Const_Linked(&first)) ||
      readonly == Const_Linked(&second)) {
    return false;
  }
  copied->value = 19;
  if (readonly->value != 19) {
    return false;
  }
  Linked null_position(nullptr), another_null(nullptr), end(&anchor);
  Const_Linked const_null(nullptr), other_const_null(const_null);
  if (null_position != another_null || position == end ||
      end != Linked(&anchor)) {
    return false;
  }
  if (const_null != other_const_null || !(const_null == other_const_null) ||
      const_null == readonly) {
    return false;
  }
  first.erase();
  anchor.insert_before(first);
  if (&*position != &first || position != assigned) {
    return false;
  }
  auto following = position;
  ++following;
  if (following != end) {
    return false;
  }
  auto preceding = position;
  --preceding;
  if (&*preceding != &third) {
    return false;
  }
  {
    Linked temporary(position);
    (void)temporary;
  }
  return first.value == 19 && second.value == 5 && third.value == 8;
}

/*! @verifies PPL-SPEC-000640 Checks every prefix/postfix position and reverse
 * traversal, including empty/singleton ranges and end-to-last retreat.
 */
bool
linked_bidirectional_ranges() {
  for (unsigned count = 0; count != 5; ++count) {
    Node anchor(-1), first(2), second(5), third(8), fourth(11);
    std::array<Node*, 4> order{{&first, &second, &third, &fourth}};
    for (unsigned i = 0; i != count; ++i) {
      anchor.insert_before(*order[i]);
    }
    const Linked end(&anchor);
    const Const_Linked const_end(&anchor);
    Linked forward(count == 0 ? &anchor : order[0]);
    Const_Linked const_forward(count == 0 ? &anchor : order[0]);
    for (unsigned i = 0; i != count; ++i) {
      if (&*forward != order[i] || &*const_forward != order[i]) {
        return false;
      }
      Linked prefix(forward), postfix(forward);
      Const_Linked const_prefix(const_forward), const_postfix(const_forward);
      if (&++prefix != &prefix || postfix++ != forward || postfix != prefix ||
          &++const_prefix != &const_prefix ||
          const_postfix++ != const_forward || const_postfix != const_prefix) {
        return false;
      }
      forward = prefix;
      const_forward = const_prefix;
    }
    if (forward != end || const_forward != const_end) {
      return false;
    }
    for (unsigned remaining = count; remaining != 0; --remaining) {
      Linked prefix(forward), postfix(forward);
      Const_Linked const_prefix(const_forward), const_postfix(const_forward);
      if (&--prefix != &prefix || postfix-- != forward || postfix != prefix ||
          &--const_prefix != &const_prefix ||
          const_postfix-- != const_forward || const_postfix != const_prefix ||
          &*prefix != order[remaining - 1] ||
          &*const_prefix != order[remaining - 1]) {
        return false;
      }
      forward = prefix;
      const_forward = const_prefix;
    }
    if (count != 0 &&
        (&*forward != order[0] || &*const_forward != order[0])) {
      return false;
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the iteratoradaptersspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000631
  @verifies PPL-SPEC-000632
  @verifies PPL-SPEC-000633
  @verifies PPL-SPEC-000634
  @verifies PPL-SPEC-000635
  @verifies PPL-SPEC-000636
  @verifies PPL-SPEC-000637
  @verifies PPL-SPEC-000638
  @verifies PPL-SPEC-000639
  @verifies PPL-SPEC-000640
  @verifies PPL-SPEC-000641
*/
int
main() {
  struct Case {
    const char* name;
    bool (*run)();
  };

  const Case cases[] = {
    {"pointer_lifetime_and_access", pointer_lifetime_and_access},
    {"pointer_range_algebra", pointer_range_algebra},
    {"underlying_pointer_failures_and_lifetime",
     underlying_pointer_failures_and_lifetime},
    {"linked_binding_access_and_identity",
     linked_binding_access_and_identity},
    {"linked_bidirectional_ranges", linked_bidirectional_ranges}};
  for (const auto& test : cases) {
    if (!test.run()) {
      std::cerr << test.name << " failed\n";
      return 1;
    }
  }
  return 0;
}
