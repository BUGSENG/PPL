/* stdiobuf class declaration.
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

#ifndef PPL_STDIOBUF_DEFS_HH
#define PPL_STDIOBUF_DEFS_HH 1

#include "stdiobuf_types.hh"
#include <cstdio>
#include <streambuf>

/*!
  @satisfies PPL-SPEC-001575 */
class Parma_Polyhedra_Library::stdiobuf
  : public std::basic_streambuf<char, std::char_traits<char> > {
public:
  /*! \brief
    Constructs a stream buffer borrowing an open stdio file.

    \p file must be nonnull and remain open for every operation on this
    buffer. The caller retains ownership and must supply a file opened for
    the requested reads or writes. Destroying the buffer does not close it.
    The caller must respect stdio's rules for switching between reads and
    writes on an update stream.
  */
  /*!
    @satisfies PPL-SPEC-001575 */
  stdiobuf(FILE* file);

protected:
  /*! \brief
    Gets a character in case of underflow.

    \remarks
    Specified by ISO/IEC 14882:1998: 27.5.2.4.3.
  */
  /*!
    @satisfies PPL-SPEC-001575 */
  int_type underflow() override;

  /*! \brief
    In case of underflow, gets a character and advances the next pointer.

    \remarks
    Specified by ISO/IEC 14882:1998: 27.5.2.4.3.
  */
  /*!
    @satisfies PPL-SPEC-001575 */
  int_type uflow() override;

  /*! \brief
    Gets a sequence of characters.

    Requires a nonnegative \p n and a writable array of at least \p n
    characters beginning at \p s. Returns the number of characters read,
    between zero and \p n, and writes only that prefix of the array.

    \remarks
    Specified by ISO/IEC 14882:1998: 27.5.2.4.3.
  */
  /*!
    @satisfies PPL-SPEC-001575 */
  std::streamsize xsgetn(char_type* s, std::streamsize n) override;

  /*! \brief
    Attempts explicit byte putback or the last-read-byte unget through
    stdio.

    Consume the saved history before calling ungetc. No-history unget
    returns EOF; explicit putback may succeed without that history. The
    borrowed file must remain open and obey stdio update-stream sequencing.
    Additional putback capacity is not promised.
    @satisfies PPL-SPEC-001575
  */
  int_type pbackfail(int_type c = traits_type::eof()) override;

  /*! \brief
    Writes a sequence of characters.

    Requires a nonnegative \p n and a readable array of at least \p n
    characters beginning at \p s. Returns the number of characters written,
    between zero and \p n.

    \remarks
    Specified by ISO/IEC 14882:1998: 27.5.2.4.5.
  */
  /*!
    @satisfies PPL-SPEC-001576 */
  std::streamsize
  xsputn(const char_type* s, std::streamsize n) override;

  /*! \brief
    Writes one stdio byte, or flushes when c is EOF.

    Return the stdio byte-write result for ordinary bytes; return non-EOF on
    an EOF request exactly when fflush succeeds. The adapter does not own or
    close the borrowed FILE.
    @satisfies PPL-SPEC-001576
  */
  int_type overflow(int_type c) override;

  /*! \brief
    Synchronizes the stream buffer.

    Specified by ISO/IEC 14882:1998: 27.5.2.4.2.
  */
  /*!
    @satisfies PPL-SPEC-001576 */
  int sync() override;

private:
  //! Character type of the streambuf.
  typedef char char_type;

  //! Traits type of the streambuf.
  typedef std::char_traits<char_type> traits_type;

  //! Integer type of the streambuf.
  typedef traits_type::int_type int_type;

  //! The encapsulated stdio file.
  FILE* fp;

  //! Buffer for the last character read.
  int_type unget_char_buf;
};

#include "stdiobuf_inlines.hh"

#endif // !defined(PPL_STDIOBUF_DEFS_HH)
