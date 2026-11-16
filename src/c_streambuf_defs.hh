/* c_streambuf class declaration.
   Copyright (C) 2001-2010 Roberto Bagnara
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

#ifndef PPL_C_STREAMBUF_DEFS_HH
#define PPL_C_STREAMBUF_DEFS_HH 1

#include "c_streambuf_types.hh"
#include <streambuf>
#include <cstddef>

/*! @satisfies PPL-SPEC-001573 @satisfies PPL-SPEC-001574 */
class Parma_Polyhedra_Library::c_streambuf
  : public std::basic_streambuf<char, std::char_traits<char> > {
public:
  /*! \brief
    Constructor.

    @satisfies PPL-SPEC-001573
  */
  c_streambuf();

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-001573
  */
  ~c_streambuf() override;

protected:
  /*! \brief
    Returns a cached lookahead byte, reading one from the callback if
    needed.

    Do not logically consume the returned byte; repeated peeks reuse it. EOF
    means the callback refused input, and a later operation may retry. The
    read callback must return a count within the requested range and write
    only that prefix.
    @satisfies PPL-SPEC-001573
  */
  int_type underflow() override;

  /*! \brief
    Consumes the lookahead byte and makes it the one-character unget
    history.

    Obtain the byte through underflow(), clear the pending cache and replace
    the old history, including with EOF after a failed read.
    @satisfies PPL-SPEC-001573
  */
  int_type uflow() override;

  /*! \brief
    Gets a sequence of characters.

    Requires a nonnegative \p n. If \p n is positive, \p s must point to a
    writable array of at least \p n characters. A zero request accesses no
    array, so \p s may be null. On normal return, the result is between zero
    and \p n and only that prefix of the array has been written.

    \remarks
    Specified by ISO/IEC 14882:1998: 27.5.2.4.3.
  */
  /*!
    @satisfies PPL-SPEC-001573 */
  std::streamsize xsgetn(char_type* s, std::streamsize n) override;

  /*! \brief
    Puts character back in case of backup underflow.

    A successful single-character read or a nonempty bulk read makes its last
    character available for one-character unget. Putback fails while a
    character is already cached as pending input, preserving that character.
    Failed reads need not retain an earlier unget history.

    \remarks
    Specified by ISO/IEC 14882:1998: 27.5.2.4.4.
  */
  /*!
    @satisfies PPL-SPEC-001573 */
  int_type pbackfail(int_type c = traits_type::eof()) override;

  /*! \brief
    Writes a sequence of characters.

    Requires a nonnegative \p n. If \p n is positive, \p s must point to a
    readable array of at least \p n characters. A zero request accesses no
    array, so \p s may be null. On normal return, the result is between zero
    and \p n.

    \remarks
    Specified by ISO/IEC 14882:1998: 27.5.2.4.5.
  */
  /*!
    @satisfies PPL-SPEC-001574 */
  std::streamsize
  xsputn(const char_type* s, std::streamsize n) override;

  /*! \brief
    Writes one byte, or synchronizes when c is EOF.

    For an ordinary byte, one accepted callback byte returns c and refusal
    returns EOF. An EOF request returns non-EOF exactly when sync()
    succeeds. Callback exceptions propagate; already transferred output is
    not rolled back.
    @satisfies PPL-SPEC-001574
  */
  int_type overflow(int_type c) override;

  /*! \brief
    Synchronizes the stream buffer.

    Specified by ISO/IEC 14882:1998: 27.5.2.4.2.
  */
  /*!
    @satisfies PPL-SPEC-001574 */
  int sync() override;

private:
  //! Character type of the streambuf.
  typedef char char_type;

  //! Traits type of the streambuf.
  typedef std::char_traits<char_type> traits_type;

  //! Integer type of the streambuf.
  typedef traits_type::int_type int_type;

  //! Buffer for the last character read.
  int_type unget_char_buf;

  //! Buffer for next character
  int_type next_char_buf;

  /*! \brief
    Reads bytes from the source into the supplied output array.

    The supplied array is borrowed for the duration of this call. The base
    class gives no lifetime guarantee after return; a single-character
    request can use temporary storage. Accesses to this array must finish
    before returning from the callback.

    An override must return a count from zero through the requested count,
    write exactly that many bytes within the supplied array, and advance its
    source position by that count. A zero request must return zero without
    writing or consuming input. Returning zero for a positive request must
    have the same failure result as a one-byte request in the callback's state
    on entry. It must also have the same effects on the remaining logical
    input sequence and on future transfer availability.
    That failure may cease before a later client operation, which may then
    succeed. A positive partial result may be followed by further reads within
    the same bulk operation. Each successful result must consume the same
    input prefix, and leave the same remaining logical input sequence and
    future transfer availability, as successive successful one-byte reads
    starting in the callback's state on entry. The number of callback
    invocations made for a client operation is unspecified. The caller
    supplies output storage for the requested count; an override must not
    write or return more.

    The default implementation produces no input.
  */
  /*!
    @satisfies PPL-SPEC-001573 */
  virtual size_t cb_read(char *, size_t) {
    return 0;
  }
  /*! \brief
    Writes bytes from the supplied input array to the destination.

    The supplied array is borrowed for the duration of this call. The base
    class gives no lifetime guarantee after return; a single-character
    request can use temporary storage. Accesses to this array must finish
    before returning from the callback.

    An override must return a count from zero through the requested count,
    write exactly that many input bytes in order, read only within the
    requested input array, and advance its destination position by that count.
    A zero request must return zero without reading or writing. Returning zero
    for a positive request must have the same failure result as a one-byte
    request in the callback's state on entry. It must also have the same
    effects on the produced output and on the byte sequences the destination
    can subsequently accept. That failure may cease before a later client
    operation, which may then succeed. A positive partial result may be
    followed by further writes within the same bulk operation. Each successful
    result must produce the same output as successive successful one-byte
    writes starting in the callback's state on entry. It must leave the
    destination able to accept exactly the same subsequent byte sequences.
    The number of callback invocations made for a client operation is
    unspecified. The default implementation writes no output.
  */
  /*!
    @satisfies PPL-SPEC-001574 */
  virtual size_t cb_write(const char *, size_t) {
    return 0;
  }
  /*! \brief
    Synchronizes the destination, returning zero for success or minus one
    for failure. The default implementation succeeds without action.
  */
  /*!
    @satisfies PPL-SPEC-001574 */
  virtual int cb_sync() {
    return 0;
  }
};

#include "c_streambuf_inlines.hh"

#endif // !defined(PPL_C_STREAMBUF_DEFS_HH)
