/* Test generic pending and embedded lists.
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl-config.h"
#include "Pending_List_defs.hh"
#include <array>
#include <cstddef>
#include <exception>
#include <iostream>
#include <new>

namespace I = Parma_Polyhedra_Library::Implementation;
namespace W = I::Watchdog;

namespace {

struct Integer_Traits {
  typedef unsigned Threshold;

  static bool less_than(Threshold x, Threshold y) {
    return x < y;
  }
};

// A list needs only link alignment; its separately allocated nodes may need
// stronger alignment.  The placement below meets the list's actual contract.
struct alignas(64) Aligned_Threshold {
  unsigned value;
};

struct Aligned_Traits {
  typedef Aligned_Threshold Threshold;

  static bool less_than(const Threshold& x, const Threshold& y) {
    return x.value < y.value;
  }
};

bool
empty_integer_list() {
  W::Pending_List<Integer_Traits> list;
  return list.empty() && list.begin() == list.end() && list.OK();
}

bool
empty_overaligned_threshold_list() {
  typedef W::Pending_List<Aligned_Traits> List;
  static_assert(alignof(List) < alignof(Aligned_Threshold),
                "The node must require stronger alignment than its list.");
  alignas(64) unsigned char storage[sizeof(List) + 64];
  List* const list = new (static_cast<void*>(storage + alignof(List))) List;
  const bool ok = list->empty() && list->begin() == list->end() && list->OK();
  list->~List();
  return ok;
}

struct Test {
  const char* name;
  bool (*run)();
};

} // namespace

int
main() {
  const Test tests[] = {
    {"empty_integer_list", empty_integer_list},
    {"empty_overaligned_threshold_list", empty_overaligned_threshold_list},

  };
  bool all_ok = true;
  for (const Test& test : tests) {
    bool ok = false;
    try {
      ok = test.run();
    }
    catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    }
    std::cout << (ok ? "PASS: " : "FAIL: ") << test.name << '\n';
    all_ok = ok && all_ok;
  }
  return all_ok ? 0 : 1;
}
