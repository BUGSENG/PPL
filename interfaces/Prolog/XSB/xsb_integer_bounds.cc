/* Test XSB integer conversion through the native foreign interface.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: http://bugseng.com/products/ppl/ . */

#include <cstdio>
#include <limits>
#include "xsb_cfli.hh"

namespace {

bool
roundtrip(long value) {
  Prolog_term_ref native = Prolog_new_term_ref();
  Prolog_term_ref output = Prolog_new_term_ref();
  long read = 0;
  if (!c2p_int(value, native) || !Prolog_is_integer(native) ||
      p2c_int(native) != value || !Prolog_get_long(native, &read) ||
      read != value || !Prolog_put_long(output, value) ||
      !Prolog_is_integer(output) || p2c_int(output) != value) {
    std::fprintf(stderr, "XSB signed integer round trip failed for %ld\n",
                 value);
    return false;
  }
  if (value >= 0) {
    output = Prolog_new_term_ref();
    if (!Prolog_put_ulong(output, static_cast<unsigned long>(value)) ||
        !Prolog_is_integer(output) || p2c_int(output) != value) {
      std::fprintf(stderr, "XSB unsigned integer round trip failed for %ld\n",
                   value);
      return false;
    }
  }
  return true;
}

} // namespace

// XSB loads this entry point from the generated foreign-module declaration.
extern "C" Prolog_foreign_return_type
ppl_xsb_integer_bounds_test();

extern "C" Prolog_foreign_return_type
ppl_xsb_integer_bounds_test() {
  if (!roundtrip(0) || !roundtrip(1) || !roundtrip(-1) ||
      !roundtrip(XSB_min_integer) || !roundtrip(XSB_min_integer + 1) ||
      !roundtrip(XSB_max_integer) || !roundtrip(XSB_max_integer - 1)) {
    return PROLOG_FAILURE;
  }

  // Cross both immediate-tag and boxed-integer boundaries, including the
  // historical 28-bit range, without relying on an XSB implementation tag.
  for (unsigned bit = 1; bit < std::numeric_limits<long>::digits; ++bit) {
    const long power = static_cast<long>(1UL << bit);
    for (long offset = -1; offset <= 1; ++offset) {
      const long positive = power + offset;
      const long negative = -power + offset;
      if (positive <= XSB_MAXINT && !roundtrip(positive)) {
        return PROLOG_FAILURE;
      }
      if (negative >= XSB_MININT && !roundtrip(negative)) {
        return PROLOG_FAILURE;
      }
    }
  }

  Prolog_term_ref output = Prolog_new_term_ref();
  long below_min = XSB_min_integer;
  if (below_min > std::numeric_limits<long>::min()) {
    --below_min;
    if (Prolog_put_long(output, below_min) || !is_var(output)) {
      return PROLOG_FAILURE;
    }
  }
  output = Prolog_new_term_ref();
  long above_max = XSB_max_integer;
  if (above_max < std::numeric_limits<long>::max()) {
    ++above_max;
    if (Prolog_put_long(output, above_max) || !is_var(output)) {
      return PROLOG_FAILURE;
    }
  }
  output = Prolog_new_term_ref();
  const unsigned long beyond_max =
    static_cast<unsigned long>(XSB_max_integer) + 1;
  if (Prolog_put_ulong(output, beyond_max) || !is_var(output)) {
    return PROLOG_FAILURE;
  }
  output = Prolog_new_term_ref();
  if (Prolog_put_ulong(output, std::numeric_limits<unsigned long>::max()) ||
      !is_var(output)) {
    return PROLOG_FAILURE;
  }

  std::puts("XSB integer conversion boundary checks passed.");
  return PROLOG_SUCCESS;
}
