/* c_streambuf class implementation (non-inline functions).
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
#include "c_streambuf_defs.hh"
#include "globals_defs.hh"
#include "assertions.hh"

namespace Parma_Polyhedra_Library {

c_streambuf::~c_streambuf() {
}

c_streambuf::int_type
c_streambuf::uflow() {
  const int_type c = underflow();
  next_char_buf = traits_type::eof();
  unget_char_buf = c;
  return c;
}

c_streambuf::int_type
c_streambuf::underflow() {
  // Keep one lookahead byte until it is consumed. The EOF marker means
  // that a new callback read is needed, not that a byte is already buffered.
  const int_type eof = traits_type::eof();
  if (traits_type::eq_int_type(next_char_buf, eof)) {
    char buf{};
    if (cb_read(&buf, size_t{1}) == 1) {
      next_char_buf = traits_type::to_int_type(buf);
    }
    else {
      next_char_buf = eof;
    }
  }
  return next_char_buf;
}

std::streamsize
c_streambuf::xsgetn(char_type* s, std::streamsize n) {
  // Consume cached lookahead first, then accept partial callback reads
  // until the request is satisfied or no progress is possible. Remember
  // only the last delivered byte for a subsequent unget.
  PPL_ASSERT(n >= 0);
  if (n == 0) {
    return n;
  }
  const int_type eof = traits_type::eof();
  const size_t sz_n = static_cast<size_t>(n);
  size_t a{};
  if (traits_type::eq_int_type(next_char_buf, eof)) {
    a = 0;
  }
  else {
    s[0] = static_cast<char_type>(next_char_buf);
    a = 1;
    next_char_buf = eof;
  }
  size_t r = a;
  while (r < sz_n) {
    const size_t received = cb_read(s + r, sz_n - r);
    if (received == 0) {
      break;
    }
    r += received;
  }
  if (r > 0) {
    unget_char_buf = traits_type::to_int_type(s[r - 1]);
  }
  else {
    unget_char_buf = traits_type::eof();
  }
  return static_cast<std::streamsize>(r);
}

c_streambuf::int_type
c_streambuf::pbackfail(int_type c) {
  // Permit one putback only when no lookahead byte is already pending.
  // An EOF request restores the remembered last-read byte.
  const int_type eof = traits_type::eof();
  if (!traits_type::eq_int_type(next_char_buf, eof)) {
    return eof;
  }
  next_char_buf = traits_type::eq_int_type(c, eof) ? unget_char_buf : c;
  unget_char_buf = eof;
  return next_char_buf;
}

std::streamsize
c_streambuf::xsputn(const char_type* s, std::streamsize n) {
  // Repeat partial callback writes until all requested bytes are sent
  // or the callback reports no progress; return the completed byte count.
  PPL_ASSERT(n >= 0);
  const size_t sz_n = static_cast<size_t>(n);
  size_t r = 0;
  while (r < sz_n) {
    const size_t written = cb_write(s + r, sz_n - r);
    if (written == 0) {
      break;
    }
    r += written;
  }
  return static_cast<std::streamsize>(r);
}

c_streambuf::int_type
c_streambuf::overflow(int_type c) {
  // Treat EOF as a synchronization request rather than a byte to write;
  // otherwise translate the single-byte output result to the streambuf
  // success or EOF convention.
  const int_type eof = traits_type::eof();
  if (traits_type::eq_int_type(c, eof)) {
    return (sync() != 0) ? eof : traits_type::not_eof(c);
  }
  else {
    const char buf = static_cast<char>(c);
    if (cb_write(&buf, size_t{1}) == 1) {
      return c;
    }
    else {
      return eof;
    }
  }
}

int
c_streambuf::sync() {
  return cb_sync();
}

} // namespace Parma_Polyhedra_Library
