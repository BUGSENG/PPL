/* stdiobuf class implementation (non-inline functions).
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
#include "stdiobuf_defs.hh"
#include "globals_defs.hh"
#include "assertions.hh"
#include <cstddef>

namespace Parma_Polyhedra_Library {

stdiobuf::int_type
stdiobuf::uflow() {
  unget_char_buf = getc(fp);
  return unget_char_buf;
}

stdiobuf::int_type
stdiobuf::underflow() {
  const int_type c = getc(fp);
  return ungetc(c, fp);
}

std::streamsize
stdiobuf::xsgetn(char_type* s, std::streamsize n) {
  // Remember the last byte returned by fread() for a possible later unget;
  // clear that history when no byte was delivered.
  PPL_ASSERT(n >= 0);
  const size_t r = fread(s, size_t{1}, static_cast<size_t>(n), fp);
  if (r > 0) {
    unget_char_buf = traits_type::to_int_type(s[r - 1]);
  }
  else {
    unget_char_buf = traits_type::eof();
  }
  return static_cast<std::streamsize>(r);
}

stdiobuf::int_type
stdiobuf::pbackfail(int_type c) {
  // Maintain the one-byte unget history around the stdio operation;
  // clear that history after a putback attempt so it is not reused twice.
  const int_type eof = traits_type::eof();
  const int_type u = traits_type::eq_int_type(c, eof) ? unget_char_buf : c;
  unget_char_buf = eof;
  return traits_type::eq_int_type(u, eof) ? eof : ungetc(u, fp);
}

std::streamsize
stdiobuf::xsputn(const char_type* s, std::streamsize n) {
  PPL_ASSERT(n >= 0);
  const size_t r = fwrite(s, size_t{1}, static_cast<size_t>(n), fp);
  return static_cast<std::streamsize>(r);
}

stdiobuf::int_type
stdiobuf::overflow(int_type c) {
  // Treat EOF as a synchronization request rather than a byte to write;
  // otherwise translate the single-byte output result to the streambuf
  // success or EOF convention.
  const int_type eof = traits_type::eof();
  if (traits_type::eq_int_type(c, eof)) {
    return (fflush(fp) != 0) ? eof : traits_type::not_eof(c);
  }
  else {
    return putc(c, fp);
  }
}

int
stdiobuf::sync() {
  return fflush(fp);
}

} // namespace Parma_Polyhedra_Library
