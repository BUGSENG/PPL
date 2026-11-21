/* Test c_streambuf cached input and byte representation.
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

#include "ppl_test.hh"
#include "c_streambuf_defs.hh"
#include "stdiobuf_defs.hh"
#include <cstdio>
#include <array>
#include <memory>
#include <filesystem>
#include <system_error>
#include <utility>
#include <limits>
#include <algorithm>
#include <cstring>
#include <string>
#include <sstream>

namespace {

/*!
  @verifies PPL-SPEC-001573
  @verifies PPL-SPEC-001574
  @verifies PPL-SPEC-001575
  @verifies PPL-SPEC-001576
*/
using Character_Traits = std::char_traits<char>;

/*!
  @verifies PPL-SPEC-001573
*/
class Literal_Read_Buffer : public c_streambuf {
public:
  /*!
    @verifies PPL-SPEC-001573
  */
  explicit Literal_Read_Buffer(const std::string& input)
    : input_(input), position_(0) {
  }

private:
  /*! \brief
    Copy the available input prefix into the callback buffer.

    Advance the input cursor only by the number of bytes supplied.

    \return
    The number copied; zero at end of input or for a zero-length request.

    \param[out] output
    Destination with room for requested bytes.

    \param requested
    Maximum number of bytes to supply.

    @verifies PPL-SPEC-001573
  */
  std::size_t
  cb_read(char* output, std::size_t requested) override {
    if (requested == 0) {
      return 0;
    }
    const std::size_t count = std::min(requested, input_.size() - position_);
    if (count != 0) {
      std::memcpy(output, input_.data() + position_, count);
      position_ += count;
    }
    return count;
  }

  std::string input_;
  std::size_t position_;
};

/*! @verifies PPL-SPEC-001573 */
bool
cached_peek_then_bulk_read_advances_input() {
  Literal_Read_Buffer buffer("abc");
  if (buffer.sgetc() != Character_Traits::to_int_type('a') ||
      buffer.sgetc() != Character_Traits::to_int_type('a')) {
    return false;
  }
  char output[2] = {'x', 'x'};
  if (buffer.sgetn(output, 2) != 2 || output[0] != 'a' || output[1] != 'b' ||
      buffer.sgetc() != Character_Traits::to_int_type('c') ||
      buffer.sbumpc() != Character_Traits::to_int_type('c')) {
    return false;
  }
  return Character_Traits::eq_int_type(buffer.sgetc(),
                                       Character_Traits::eof());
}

/*! @verifies PPL-SPEC-001573 */
bool
zero_request_preserves_peek_and_single_reads_consume_it() {
  Literal_Read_Buffer buffer("ab");
  char output = 'x';
  if (buffer.sgetc() != Character_Traits::to_int_type('a') ||
      buffer.sgetn(&output, 0) != 0 || output != 'x' ||
      buffer.sgetc() != Character_Traits::to_int_type('a') ||
      buffer.sgetn(&output, 1) != 1 || output != 'a' ||
      buffer.sgetc() != Character_Traits::to_int_type('b') ||
      buffer.sgetn(&output, 1) != 1 || output != 'b') {
    return false;
  }
  return Character_Traits::eq_int_type(buffer.sgetc(),
                                       Character_Traits::eof());
}

/*! @verifies PPL-SPEC-001573 */
bool
high_bit_bytes_remain_distinct_from_eof() {
  for (unsigned byte : {0xffU, 0x80U, 0x00U}) {
    const char character = static_cast<char>(byte);
    const auto expected = Character_Traits::to_int_type(character);
    std::string input(1, character);
    input += 'Z';
    Literal_Read_Buffer buffer(input);
    if (Character_Traits::eq_int_type(expected, Character_Traits::eof()) ||
        buffer.sgetc() != expected || buffer.sgetc() != expected ||
        buffer.sbumpc() != expected ||
        buffer.sgetc() != Character_Traits::to_int_type('Z')) {
      return false;
    }
    char output = 'x';
    if (buffer.sgetn(&output, 1) != 1 || output != 'Z' ||
        !Character_Traits::eq_int_type(buffer.sgetc(),
                                       Character_Traits::eof())) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001573 */
bool
empty_source_preserves_output_and_reports_eof() {
  Literal_Read_Buffer buffer("");
  char output[3] = {'x', 'y', 'z'};
  if (!Character_Traits::eq_int_type(buffer.sgetc(),
                                     Character_Traits::eof()) ||
      buffer.sgetn(output, 0) != 0 || buffer.sgetn(output, 3) != 0 ||
      output[0] != 'x' || output[1] != 'y' || output[2] != 'z') {
    return false;
  }
  return Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof());
}

/* @verifies PPL-SPEC-000525
   @verifies PPL-SPEC-000526
   @verifies PPL-SPEC-001575 */
template <typename Buffer>
bool
numeric_parser_integration() {
  Buffer buffer("12 X");
  std::istream input(&buffer);
  mpq_class value(-99);
  const Result result = Checked::input_mpq(value, input);
  return result == V_EQ && value == 12 && !input.bad() &&
         input.get() == Character_Traits::to_int_type(' ') &&
         input.get() == Character_Traits::to_int_type('X');
}

/*!
  \brief Check callback buffer numeric parser integration.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
  @verifies PPL-SPEC-001573
*/
bool
callback_buffer_numeric_parser_integration() {
  // PPL's parser requires unget-capable input.  This is a use-case control,
  // not a claim that every forward-only streambuf must implement putback.
  return numeric_parser_integration<std::stringbuf>() &&
         numeric_parser_integration<Literal_Read_Buffer>();
}

/*! @verifies PPL-SPEC-001573 */
template <typename Buffer>
bool
empty_source_unget_does_not_invent_input() {
  Buffer buffer("");
  char guard = 'G';
  return Character_Traits::eq_int_type(buffer.sgetc(),
                                       Character_Traits::eof()) &&
         Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof()) &&
         buffer.sgetn(&guard, 0) == 0 && guard == 'G' &&
         Character_Traits::eq_int_type(buffer.sungetc(),
                                       Character_Traits::eof()) &&
         Character_Traits::eq_int_type(buffer.sgetc(),
                                       Character_Traits::eof());
}

/*! @verifies PPL-SPEC-001573 */
bool
empty_source_unget_does_not_invent_input() {
  return empty_source_unget_does_not_invent_input<std::stringbuf>() &&
         empty_source_unget_does_not_invent_input<Literal_Read_Buffer>();
}

/*!
  @verifies PPL-SPEC-001573
*/
template <typename Buffer>
bool
single_read_unget_feature() {
  Buffer buffer("ab");
  if (buffer.sbumpc() != Character_Traits::to_int_type('a')) {
    return false;
  }
  return !Character_Traits::eq_int_type(buffer.sungetc(),
                                        Character_Traits::eof()) &&
         buffer.sbumpc() == Character_Traits::to_int_type('a') &&
         buffer.sbumpc() == Character_Traits::to_int_type('b');
}

/*! @verifies PPL-SPEC-001573 */
bool
optional_single_read_unget_feature() {
  // c_streambuf promises one-character unget after a successful read when
  // no character is pending.  The generic streambuf contract permits failure.
  return single_read_unget_feature<std::stringbuf>() &&
         single_read_unget_feature<Literal_Read_Buffer>();
}

/*!
  @verifies PPL-SPEC-001573
*/
template <typename Buffer>
bool
repeated_unget_preserves_restored_pending_byte() {
  Buffer buffer("a");
  char first = 'x';
  if (buffer.sgetn(&first, 1) != 1 || first != 'a') {
    return false;
  }
  if (Character_Traits::eq_int_type(buffer.sungetc(),
                                    Character_Traits::eof())) {
    return true;
  }
  // There is no second consumed byte to restore.  Refusing this second
  // request must preserve the first successful restoration.
  const auto second = buffer.sungetc();
  return Character_Traits::eq_int_type(second, Character_Traits::eof()) &&
         buffer.sbumpc() == Character_Traits::to_int_type('a') &&
         Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof());
}

/*! @verifies PPL-SPEC-001573 */
bool
repeated_unget_preserves_already_restored_pending_byte() {
  return repeated_unget_preserves_restored_pending_byte<std::stringbuf>() &&
         repeated_unget_preserves_restored_pending_byte<
           Literal_Read_Buffer>();
}

/*!
  @verifies PPL-SPEC-001573
*/
template <typename Buffer>
bool
bulk_unget_preserves_bulk_pending_suffix() {
  Buffer buffer("abcd");
  char first = 'x';
  if (buffer.sgetn(&first, 1) != 1 || first != 'a' ||
      buffer.sgetc() != Character_Traits::to_int_type('b')) {
    return false;
  }
  const auto result = buffer.sungetc();
  if (Character_Traits::eq_int_type(result, Character_Traits::eof())) {
    // Optional refusal preserves the current literal pending suffix.
    char pending[4] = {'x', 'x', 'x', 'G'};
    return buffer.sgetn(pending, 3) == 3 && pending[0] == 'b' &&
           pending[1] == 'c' && pending[2] == 'd' && pending[3] == 'G';
  }
  char output[5] = {'x', 'x', 'x', 'x', 'G'};
  return buffer.sgetn(output, 4) == 4 && output[0] == 'a' &&
         output[1] == 'b' && output[2] == 'c' && output[3] == 'd' &&
         output[4] == 'G';
}

/*! @verifies PPL-SPEC-001573 */
bool
successful_bulk_unget_preserves_bulk_pending_suffix() {
  return bulk_unget_preserves_bulk_pending_suffix<std::stringbuf>() &&
         bulk_unget_preserves_bulk_pending_suffix<Literal_Read_Buffer>();
}

/*!
  @verifies PPL-SPEC-001573
*/
template <typename Buffer>
bool
bulk_unget_preserves_peeked_pending_byte() {
  Buffer buffer("ab");
  char first = 'x';
  if (buffer.sgetn(&first, 1) != 1 || first != 'a' ||
      buffer.sgetc() != Character_Traits::to_int_type('b')) {
    return false;
  }
  const auto result = buffer.sungetc();
  if (Character_Traits::eq_int_type(result, Character_Traits::eof())) {
    // Optional failure must leave the still-pending input available.
    return buffer.sbumpc() == Character_Traits::to_int_type('b') &&
           Character_Traits::eq_int_type(buffer.sbumpc(),
                                         Character_Traits::eof());
  }
  return buffer.sbumpc() == Character_Traits::to_int_type('a') &&
         buffer.sbumpc() == Character_Traits::to_int_type('b') &&
         Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof());
}

/*! @verifies PPL-SPEC-001573 */
bool
successful_bulk_unget_preserves_peeked_pending_byte() {
  return bulk_unget_preserves_peeked_pending_byte<std::stringbuf>() &&
         bulk_unget_preserves_peeked_pending_byte<Literal_Read_Buffer>();
}

/*!
  @verifies PPL-SPEC-001573
*/
template <typename Buffer>
bool
unget_uses_most_recent_single_read() {
  Buffer buffer("ab");
  char first = 'x';
  if (buffer.sgetn(&first, 1) != 1 || first != 'a' ||
      buffer.sbumpc() != Character_Traits::to_int_type('b')) {
    return false;
  }
  const auto result = buffer.sungetc();
  if (Character_Traits::eq_int_type(result, Character_Traits::eof())) {
    return true;
  }
  return buffer.sbumpc() == Character_Traits::to_int_type('b') &&
         Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof());
}

/*! @verifies PPL-SPEC-001573 */
bool
successful_unget_uses_most_recent_single_read() {
  return unget_uses_most_recent_single_read<std::stringbuf>() &&
         unget_uses_most_recent_single_read<Literal_Read_Buffer>();
}

/*! @verifies PPL-SPEC-001573 */
template <typename Buffer>
bool
zero_request_preserves_putback_history() {
  Buffer buffer("ab");
  char first = 'x';
  char guard = 'G';
  if (buffer.sgetn(&first, 1) != 1 || first != 'a' ||
      buffer.sgetn(&guard, 0) != 0 || guard != 'G') {
    return false;
  }
  if (Character_Traits::eq_int_type(buffer.sungetc(),
                                    Character_Traits::eof())) {
    return true;
  }
  return buffer.sbumpc() == Character_Traits::to_int_type('a') &&
         buffer.sbumpc() == Character_Traits::to_int_type('b');
}

/*! @verifies PPL-SPEC-001573 */
bool
zero_request_preserves_putback_history() {
  return zero_request_preserves_putback_history<std::stringbuf>() &&
         zero_request_preserves_putback_history<Literal_Read_Buffer>();
}

/*!
  @verifies PPL-SPEC-001574
*/
class Literal_Write_Buffer : public c_streambuf {
public:
  /*!
    @verifies PPL-SPEC-001574
  */
  explicit Literal_Write_Buffer(std::size_t quota)
    : quota_(quota), sync_result_(0), sync_calls_(0) {
  }

  /*!
    @verifies PPL-SPEC-001574
  */
  void
  set_quota(std::size_t quota) {
    quota_ = quota;
  }

  /*!
    @verifies PPL-SPEC-001574
  */
  void
  set_sync_result(int result) {
    sync_result_ = result;
  }

  /*!
    @verifies PPL-SPEC-001573
    @verifies PPL-SPEC-001574
  */
  const std::string&
  output() const {
    return output_;
  }

  /*!
    @verifies PPL-SPEC-001574
  */
  unsigned
  sync_calls() const {
    return sync_calls_;
  }

  /*!
    @verifies PPL-SPEC-001574
  */
  Character_Traits::int_type
  flush_through_overflow() {
    return overflow(Character_Traits::eof());
  }

private:
  /*! \brief
    Accept the output prefix allowed by the remaining quota.

    Reduce the remaining quota by the accepted count.

    \return
    The number appended, limited by quota_.

    \param input
    Source containing at least requested bytes.

    \param requested
    Number of bytes requested for output.

    @verifies PPL-SPEC-001574
  */
  std::size_t
  cb_write(const char* input, std::size_t requested) override {
    const std::size_t count = std::min(quota_, requested);
    if (count != 0) {
      output_.append(input, count);
      quota_ -= count;
    }
    return count;
  }

  /*! \brief
    Count a synchronization request and return its configured status.

    \return
    The configured sync_result_.

    @verifies PPL-SPEC-001574
  */
  int
  cb_sync() override {
    ++sync_calls_;
    return sync_result_;
  }

  std::size_t quota_;
  int sync_result_;
  unsigned sync_calls_;
  std::string output_;
};

/*! @verifies PPL-SPEC-001574 */
bool
partial_callback_writes_preserve_counts_and_bytes() {
  Literal_Write_Buffer buffer(2);
  if (buffer.sputn("ABCD", 4) != 2 || buffer.output() != "AB" ||
      buffer.sputn("ignored", 0) != 0 || buffer.output() != "AB") {
    return false;
  }
  const char high_byte = static_cast<char>(0xffU);
  buffer.set_quota(1);
  if (buffer.sputc(high_byte) != Character_Traits::to_int_type(high_byte) ||
      buffer.output() != std::string("AB") + high_byte) {
    return false;
  }
  buffer.set_quota(0);
  return Character_Traits::eq_int_type(buffer.sputc('Z'),
                                       Character_Traits::eof()) &&
         buffer.output() == std::string("AB") + high_byte;
}

/*! @verifies PPL-SPEC-001574 */
bool
callback_synchronization_reports_success_and_failure() {
  Literal_Write_Buffer buffer(1);
  if (buffer.pubsync() != 0 || buffer.sync_calls() != 1 ||
      Character_Traits::eq_int_type(buffer.flush_through_overflow(),
                                    Character_Traits::eof()) ||
      buffer.sync_calls() != 2 || !buffer.output().empty()) {
    return false;
  }
  buffer.set_sync_result(-1);
  return buffer.pubsync() == -1 && buffer.sync_calls() == 3 &&
         Character_Traits::eq_int_type(buffer.flush_through_overflow(),
                                       Character_Traits::eof()) &&
         buffer.sync_calls() == 4 && buffer.output().empty();
}

/*! @verifies PPL-SPEC-001573 */
bool
explicit_putback_preserves_replaced_byte_and_literal_suffix() {
  for (unsigned byte : {0x00U, 0x80U, 0xffU}) {
    const char character = static_cast<char>(byte);
    Literal_Read_Buffer buffer("abc");
    if (buffer.sbumpc() != Character_Traits::to_int_type('a') ||
        buffer.sputbackc(character) !=
          Character_Traits::to_int_type(character)) {
      return false;
    }
    char output[4] = {'x', 'x', 'x', 'G'};
    if (buffer.sgetn(output, 3) != 3 || output[0] != character ||
        output[1] != 'b' || output[2] != 'c' || output[3] != 'G' ||
        !Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof())) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001573 */
bool
refused_explicit_putback_preserves_pending_input_and_later_history() {
  Literal_Read_Buffer buffer("abc");
  if (buffer.sbumpc() != Character_Traits::to_int_type('a') ||
      buffer.sgetc() != Character_Traits::to_int_type('b')) {
    return false;
  }
  // The documented pending-character restriction applies to explicit
  // putback too. Refusal leaves the literal remaining input available.
  for (char character : {'X', 'Y'}) {
    if (!Character_Traits::eq_int_type(buffer.sputbackc(character),
                                       Character_Traits::eof()) ||
        buffer.sgetc() != Character_Traits::to_int_type('b')) {
      return false;
    }
  }
  if (buffer.sbumpc() != Character_Traits::to_int_type('b') ||
      Character_Traits::eq_int_type(buffer.sungetc(),
                                    Character_Traits::eof())) {
    return false;
  }
  char output[3] = {'x', 'x', 'G'};
  return buffer.sgetn(output, 2) == 2 && output[0] == 'b' &&
         output[1] == 'c' && output[2] == 'G' &&
         Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof());
}

/*! @verifies PPL-SPEC-001573 */
bool
single_read_unget_keeps_all_byte_values_distinct_from_eof() {
  for (unsigned byte : {0x00U, 0x80U, 0xffU}) {
    const char character = static_cast<char>(byte);
    const auto expected = Character_Traits::to_int_type(character);
    Literal_Read_Buffer buffer(std::string(1, character) + 'Z');
    if (buffer.sbumpc() != expected ||
        Character_Traits::eq_int_type(buffer.sungetc(),
                                      Character_Traits::eof()) ||
        buffer.sbumpc() != expected ||
        buffer.sbumpc() != Character_Traits::to_int_type('Z') ||
        !Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof())) {
      return false;
    }
    // Failed reads need not preserve history. If any putback succeeds,
    // it must restore the last consumed literal byte rather than invent one.
    const auto restoration = buffer.sungetc();
    if (!Character_Traits::eq_int_type(restoration,
                                       Character_Traits::eof()) &&
        buffer.sbumpc() != Character_Traits::to_int_type('Z')) {
      return false;
    }
    if (!Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof())) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000726
   @verifies PPL-SPEC-001573 */
template <typename Buffer>
bool
rational_interval_callback_parser_preserves_trailing_input() {
  Buffer buffer("[-3/2,5/4];Z");
  std::istream input(&buffer);
  rt_r_oc value;
  input >> value;
  return !input.fail() && value.OK() && !value.is_empty() &&
         value.lower() == mpq_class(-3, 2) &&
         value.upper() == mpq_class(5, 4) && !value.lower_is_open() &&
         !value.upper_is_open() &&
         input.get() == Character_Traits::to_int_type(';') &&
         input.get() == Character_Traits::to_int_type('Z');
}

/*!
  \brief Check rational interval callback parser preserves trailing input.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-001573
*/
bool
rational_interval_callback_parser_preserves_trailing_input() {
  return rational_interval_callback_parser_preserves_trailing_input<
           std::stringbuf>() &&
         rational_interval_callback_parser_preserves_trailing_input<
           Literal_Read_Buffer>();
}

/*!
  @verifies PPL-SPEC-001575
  @verifies PPL-SPEC-001576
*/
using Literal_File = std::unique_ptr<std::FILE, int (*)(std::FILE*)>;

// Own a named file independently of source paths, including prefix-mapped
// __FILE__ values. Atomic directory creation separates concurrent test runs.
/*!
  @verifies PPL-SPEC-001576
*/
class Readonly_File_Path {
  std::filesystem::path directory_;
  std::filesystem::path file_;

public:
  /*!
    @verifies PPL-SPEC-001576
  */
  Readonly_File_Path() {
    for (unsigned attempt = 0; attempt != 128; ++attempt) {
      auto directory = std::filesystem::path("ppl-cstreambuf1-"
                                             + std::to_string(attempt));
      auto file = directory / "readonly-input";
      std::error_code error;
      if (std::filesystem::create_directory(directory, error)) {
        directory_ = std::move(directory);
        file_ = std::move(file);
        return;
      }
      if (error && error != std::errc::file_exists) {
        return;
      }
    }
  }

  /*! \brief
    Remove the temporary file and directory without throwing cleanup errors.

    @verifies PPL-SPEC-001576
  */
  ~Readonly_File_Path() {
    if (!directory_.empty()) {
      std::error_code ignored;
      std::filesystem::remove(file_, ignored);
      std::filesystem::remove(directory_, ignored);
    }
  }

  /*!
    @verifies PPL-SPEC-001576
  */
  Readonly_File_Path(const Readonly_File_Path&) = delete;
  /*!
    @verifies PPL-SPEC-001576
  */
  Readonly_File_Path& operator=(const Readonly_File_Path&) = delete;

  /*!
    @verifies PPL-SPEC-001576
  */
  const std::filesystem::path&
  get() const {
    return file_;
  }
};

/*!
  @verifies PPL-SPEC-001575
  @verifies PPL-SPEC-001576
*/
Literal_File
make_literal_file(const char* bytes, std::size_t count) {
  Literal_File file(std::tmpfile(), std::fclose);
  if (file && std::fwrite(bytes, 1, count, file.get()) != count) {
    file.reset();
  }
  if (file) {
    std::rewind(file.get());
  }
  return file;
}

/*!
  @verifies PPL-SPEC-001575
  @verifies PPL-SPEC-001576
*/
class File_Stream_Buffer : public stdiobuf {
public:
  /*!
    @verifies PPL-SPEC-001575
    @verifies PPL-SPEC-001576
  */
  explicit File_Stream_Buffer(std::FILE* file) : stdiobuf(file) {
  }

  /*!
    @verifies PPL-SPEC-001576
  */
  Character_Traits::int_type
  flush_through_overflow() {
    return overflow(Character_Traits::eof());
  }
};

/*! @verifies PPL-SPEC-001575 */
bool
stdio_cached_input_preserves_literal_binary_bytes() {
  const char bytes[] = {'\0', static_cast<char>(0x80U),
                        static_cast<char>(0xffU), 'Z'};
  Literal_File file = make_literal_file(bytes, sizeof(bytes));
  if (!file) {
    return false;
  }
  File_Stream_Buffer buffer(file.get());
  if (buffer.sgetc() != Character_Traits::to_int_type(bytes[0]) ||
      buffer.sgetc() != Character_Traits::to_int_type(bytes[0]) ||
      buffer.sbumpc() != Character_Traits::to_int_type(bytes[0])) {
    return false;
  }
  char output[4] = {'x', 'x', 'x', 'G'};
  if (buffer.sgetn(output, 1) != 1 || output[0] != bytes[1] ||
      buffer.sgetc() != Character_Traits::to_int_type(bytes[2]) ||
      buffer.sgetc() != Character_Traits::to_int_type(bytes[2]) ||
      buffer.sgetn(output, 2) != 2 || output[0] != bytes[2] ||
      output[1] != 'Z' || output[2] != 'x' || output[3] != 'G') {
    return false;
  }
  char guard = 'G';
  return Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof()) &&
         buffer.sgetn(&guard, 0) == 0 && guard == 'G' &&
         Character_Traits::eq_int_type(buffer.sgetc(),
                                       Character_Traits::eof());
}

/*! @verifies PPL-SPEC-001575 */
bool
stdio_successful_putback_preserves_pending_suffix() {
  Literal_File file = make_literal_file("abcd", 4);
  if (!file) {
    return false;
  }
  File_Stream_Buffer buffer(file.get());
  char first = 'x';
  if (buffer.sgetn(&first, 1) != 1 || first != 'a' ||
      buffer.sgetc() != Character_Traits::to_int_type('b')) {
    return false;
  }
  const auto restored = buffer.sungetc();
  char output[5] = {'x', 'x', 'x', 'x', 'G'};
  if (Character_Traits::eq_int_type(restored, Character_Traits::eof())) {
    // Putback may be refused; refusal must preserve the pending suffix.
    return buffer.sgetn(output, 3) == 3 && output[0] == 'b' &&
           output[1] == 'c' && output[2] == 'd' && output[3] == 'x' &&
           output[4] == 'G';
  }
  return buffer.sgetn(output, 4) == 4 && output[0] == 'a' &&
         output[1] == 'b' && output[2] == 'c' && output[3] == 'd' &&
         output[4] == 'G';
}

/*! @verifies PPL-SPEC-001576 */
bool
stdio_output_and_synchronization_preserve_literal_bytes() {
  Literal_File file = make_literal_file("", 0);
  if (!file) {
    return false;
  }
  File_Stream_Buffer buffer(file.get());
  const char high_byte = static_cast<char>(0xffU);
  if (buffer.sputn("AB", 2) != 2 || buffer.sputn("ignored", 0) != 0 ||
      buffer.sputc(high_byte) != Character_Traits::to_int_type(high_byte) ||
      buffer.sputc('\0') != Character_Traits::to_int_type('\0') ||
      buffer.sputn("Z", 1) != 1 || buffer.pubsync() != 0 ||
      Character_Traits::eq_int_type(buffer.flush_through_overflow(),
                                    Character_Traits::eof())) {
    return false;
  }
  std::rewind(file.get());
  char output[6] = {'x', 'x', 'x', 'x', 'x', 'G'};
  return std::fread(output, 1, 5, file.get()) == 5 && output[0] == 'A' &&
         output[1] == 'B' && output[2] == high_byte && output[3] == '\0' &&
         output[4] == 'Z' && output[5] == 'G' && std::getc(file.get()) == EOF;
}

/*! @verifies PPL-SPEC-001575 */
bool
stdio_numeric_parsers_preserve_trailing_input() {
  Literal_File number_file = make_literal_file("12 X", 4);
  const char interval_text[] = "[-3/2,5/4];Z";
  Literal_File interval_file =
    make_literal_file(interval_text, sizeof(interval_text) - 1);
  if (!number_file || !interval_file) {
    return false;
  }
  File_Stream_Buffer number_buffer(number_file.get());
  std::istream number_input(&number_buffer);
  mpq_class number(-99);
  if (Checked::input_mpq(number, number_input) != V_EQ || number != 12 ||
      number_input.bad() ||
      number_input.get() != Character_Traits::to_int_type(' ') ||
      number_input.get() != Character_Traits::to_int_type('X')) {
    return false;
  }
  File_Stream_Buffer interval_buffer(interval_file.get());
  std::istream interval_input(&interval_buffer);
  rt_r_oc interval;
  interval_input >> interval;
  return !interval_input.fail() && interval.OK() && !interval.is_empty() &&
         interval.lower() == mpq_class(-3, 2) &&
         interval.upper() == mpq_class(5, 4) && !interval.lower_is_open() &&
         !interval.upper_is_open() &&
         interval_input.get() == Character_Traits::to_int_type(';') &&
         interval_input.get() == Character_Traits::to_int_type('Z');
}

/*!
  @verifies PPL-SPEC-001573
*/
class Initially_Refusing_Read_Buffer : public c_streambuf {
public:
  /*!
    @verifies PPL-SPEC-001573
  */
  Initially_Refusing_Read_Buffer() : refusal_pending_(true), position_(0) {
  }

private:
  /*! \brief
    Refuse the first nonzero read, then supply the literal input prefix.

    A zero-length request does not consume the one-shot refusal. Refusal
    does not advance the input position.

    \return
    Zero on the initial refusal; otherwise the number copied.

    \param[out] output
    Destination with room for requested bytes.

    \param requested
    Maximum number of bytes to supply.

    @verifies PPL-SPEC-001573
  */
  std::size_t
  cb_read(char* output, std::size_t requested) override {
    if (requested == 0) {
      return 0;
    }
    if (refusal_pending_) {
      refusal_pending_ = false;
      return 0;
    }
    const char literal[] = "ab";
    const std::size_t count = std::min(requested, 2 - position_);
    if (count != 0) {
      std::memcpy(output, literal + position_, count);
      position_ += count;
    }
    return count;
  }

  bool refusal_pending_;
  std::size_t position_;
};

/*!
  @verifies PPL-SPEC-001574
*/
class Initially_Refusing_Write_Buffer : public c_streambuf {
public:
  /*!
    @verifies PPL-SPEC-001574
  */
  Initially_Refusing_Write_Buffer() : refusal_pending_(true) {
  }

  /*!
    @verifies PPL-SPEC-001574
  */
  const std::string&
  output() const {
    return output_;
  }

private:
  /*! \brief
    Refuse the first nonzero write, then accept the available output prefix.

    A zero-length request does not consume the one-shot refusal. Refusal
    leaves the output unchanged.

    \return
    Zero on the initial refusal; otherwise the number accepted.

    \param input
    Source containing at least requested bytes.

    \param requested
    Number of bytes requested for output.

    @verifies PPL-SPEC-001574
  */
  std::size_t
  cb_write(const char* input, std::size_t requested) override {
    if (requested == 0) {
      return 0;
    }
    if (refusal_pending_) {
      refusal_pending_ = false;
      return 0;
    }
    output_.append(input, requested);
    return requested;
  }

  bool refusal_pending_;
  std::string output_;
};

/*! @verifies PPL-SPEC-001573 */
bool
zero_callback_bulk_read_stops_without_consuming_later_input() {
  Initially_Refusing_Read_Buffer buffer;
  char output[3] = {'x', 'x', 'G'};
  return buffer.sgetn(output, 2) == 0 && output[0] == 'x' &&
         output[1] == 'x' && output[2] == 'G' &&
         buffer.sbumpc() == Character_Traits::to_int_type('a') &&
         buffer.sbumpc() == Character_Traits::to_int_type('b') &&
         Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof());
}

/*! @verifies PPL-SPEC-001574 */
bool
zero_callback_bulk_write_stops_without_consuming_later_bytes() {
  Initially_Refusing_Write_Buffer buffer;
  return buffer.sputn("AB", 2) == 0 && buffer.output().empty() &&
         buffer.sputc('Z') == Character_Traits::to_int_type('Z') &&
         buffer.output() == "Z";
}

/*!
  @verifies PPL-SPEC-001573
*/
class Finite_Chunk_Read_Buffer : public c_streambuf {
public:
  /*!
    @verifies PPL-SPEC-001573
  */
  Finite_Chunk_Read_Buffer(const std::string& input, std::size_t chunk)
    : input_(input), position_(0), chunk_(chunk) {
  }

private:
  /*! \brief
    Supply at most one configured chunk of the remaining input.

    Advance the input position by the count actually copied.

    \return
    The minimum of requested, chunk_ and the remaining input length.

    \param[out] output
    Destination with room for requested bytes.

    \param requested
    Maximum number of bytes to supply.

    @verifies PPL-SPEC-001573
  */
  std::size_t
  cb_read(char* output, std::size_t requested) override {
    const std::size_t count =
      std::min({requested, chunk_, input_.size() - position_});
    if (count != 0) {
      std::memcpy(output, input_.data() + position_, count);
      position_ += count;
    }
    return count;
  }

  std::string input_;
  std::size_t position_;
  std::size_t chunk_;
};

/*!
  @verifies PPL-SPEC-001574
*/
class Finite_Chunk_Write_Buffer : public c_streambuf {
public:
  /*!
    @verifies PPL-SPEC-001574
  */
  Finite_Chunk_Write_Buffer(std::size_t capacity, std::size_t chunk)
    : capacity_(capacity), chunk_(chunk) {
  }

  /*!
    @verifies PPL-SPEC-001574
  */
  const std::string&
  output() const {
    return output_;
  }

private:
  /*! \brief
    Accept at most one configured chunk within the remaining capacity.

    Append the accepted prefix and reduce capacity_ by that count.

    \return
    The minimum of requested, chunk_ and capacity_.

    \param input
    Source containing at least requested bytes.

    \param requested
    Number of bytes requested for output.

    @verifies PPL-SPEC-001574
  */
  std::size_t
  cb_write(const char* input, std::size_t requested) override {
    const std::size_t count = std::min({requested, chunk_, capacity_});
    if (count != 0) {
      output_.append(input, count);
      capacity_ -= count;
    }
    return count;
  }

  std::size_t capacity_;
  std::size_t chunk_;
  std::string output_;
};

/*! @verifies PPL-SPEC-001573 */
bool
chunked_bulk_reads_match_single_character_successes() {
  for (std::size_t chunk : {1U, 2U}) {
    for (bool peek : {false, true}) {
      Finite_Chunk_Read_Buffer bulk("abcdZ", chunk);
      Finite_Chunk_Read_Buffer singles("abcdZ", chunk);
      for (char expected : std::string("abcd")) {
        if (singles.sbumpc() != Character_Traits::to_int_type(expected)) {
          return false;
        }
      }
      if (peek && bulk.sgetc() != Character_Traits::to_int_type('a')) {
        return false;
      }
      char output[5] = {'x', 'x', 'x', 'x', 'G'};
      if (bulk.sgetn(output, 4) != 4 || std::memcmp(output, "abcd", 4) != 0 ||
          output[4] != 'G' ||
          bulk.sbumpc() != Character_Traits::to_int_type('Z') ||
          singles.sbumpc() != Character_Traits::to_int_type('Z')) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001573 */
bool
partial_bulk_reads_stop_at_actual_end() {
  for (std::size_t chunk : {1U, 2U}) {
    Finite_Chunk_Read_Buffer buffer("ab", chunk);
    char output[5] = {'x', 'x', 'x', 'x', 'G'};
    if (buffer.sgetn(output, 4) != 2 || output[0] != 'a' ||
        output[1] != 'b' || output[2] != 'x' || output[3] != 'x' ||
        output[4] != 'G' ||
        !Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof())) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001574 */
bool
chunked_bulk_writes_match_single_character_successes() {
  for (std::size_t chunk : {1U, 2U}) {
    Finite_Chunk_Write_Buffer bulk(5, chunk), singles(5, chunk);
    for (char expected : std::string("ABCD")) {
      if (singles.sputc(expected) !=
          Character_Traits::to_int_type(expected)) {
        return false;
      }
    }
    if (bulk.sputn("ABCD", 4) != 4 || bulk.output() != "ABCD" ||
        singles.output() != "ABCD" ||
        bulk.sputc('Z') != Character_Traits::to_int_type('Z') ||
        bulk.output() != "ABCDZ") {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001574 */
bool
partial_bulk_writes_stop_at_actual_failure() {
  for (std::size_t chunk : {1U, 2U}) {
    Finite_Chunk_Write_Buffer buffer(2, chunk);
    if (buffer.sputn("ABCD", 4) != 2 || buffer.output() != "AB" ||
        !Character_Traits::eq_int_type(buffer.sputc('Z'),
                                       Character_Traits::eof()) ||
        buffer.output() != "AB") {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001573 */
bool
stream_reads_from_chunked_callbacks_preserve_state() {
  Finite_Chunk_Read_Buffer buffer("abcdZ", 1);
  std::istream input(&buffer);
  char output[5] = {'x', 'x', 'x', 'x', 'G'};
  input.read(output, 4);
  return input.good() && input.gcount() == 4 &&
         std::memcmp(output, "abcd", 4) == 0 && output[4] == 'G' &&
         input.get() == Character_Traits::to_int_type('Z') && input.good();
}

/*! @verifies PPL-SPEC-001574 */
bool
stream_writes_to_chunked_callbacks_preserve_state() {
  Finite_Chunk_Write_Buffer buffer(5, 1);
  std::ostream output(&buffer);
  output.write("ABCD", 4);
  if (!output.good() || buffer.output() != "ABCD") {
    return false;
  }
  output.put('Z');
  return output.good() && buffer.output() == "ABCDZ";
}

/*! @verifies PPL-SPEC-001575 */
bool
stdio_all_bytes_cross_mixed_bulk_boundaries() {
  std::string bytes;
  for (unsigned byte = 0; byte != 256; ++byte) {
    bytes.push_back(static_cast<char>(byte));
  }
  Literal_File file = make_literal_file(bytes.data(), bytes.size());
  if (!file) {
    return false;
  }
  File_Stream_Buffer buffer(file.get());
  std::size_t position = 0;
  for (std::streamsize count : {1, 63, 0, 2, 127, 100}) {
    const std::size_t remaining = bytes.size() - position;
    const std::size_t expected =
      std::min(remaining, static_cast<std::size_t>(count));
    if (position != bytes.size() &&
        buffer.sgetc() != Character_Traits::to_int_type(bytes[position])) {
      return false;
    }
    char output[130];
    std::fill(std::begin(output), std::end(output), 'G');
    if (buffer.sgetn(output + 1, count) !=
          static_cast<std::streamsize>(expected) ||
        output[0] != 'G' || output[expected + 1] != 'G' ||
        !std::equal(output + 1, output + 1 + expected,
                    bytes.data() + position)) {
      return false;
    }
    position += expected;
  }
  return position == bytes.size() &&
         Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof()) &&
         Character_Traits::eq_int_type(buffer.sgetc(),
                                       Character_Traits::eof());
}

/*! @verifies PPL-SPEC-001575
    @verifies PPL-SPEC-001576 */
bool
stdio_all_output_bytes_and_borrowed_file_survive_destruction() {
  std::string bytes;
  for (unsigned byte = 0; byte != 256; ++byte) {
    bytes.push_back(static_cast<char>(byte));
  }
  Literal_File file = make_literal_file("", 0);
  if (!file) {
    return false;
  }
  {
    File_Stream_Buffer buffer(file.get());
    for (std::size_t position = 0; position < bytes.size();) {
      if (buffer.sputc(bytes[position]) !=
          Character_Traits::to_int_type(bytes[position])) {
        return false;
      }
      ++position;
      const std::size_t count =
        std::min<std::size_t>(7, bytes.size() - position);
      if (buffer.sputn(bytes.data() + position,
                       static_cast<std::streamsize>(count)) !=
          static_cast<std::streamsize>(count)) {
        return false;
      }
      position += count;
    }
    if (buffer.pubsync() != 0) {
      return false;
    }
  }
  // The buffer borrows FILE: its destruction must leave the file open.
  // Reposition before switching the update stream from writing to reading.
  std::rewind(file.get());
  char output[258];
  std::fill(std::begin(output), std::end(output), 'G');
  return std::fread(output + 1, 1, bytes.size(), file.get()) ==
           bytes.size() &&
         output[0] == 'G' && output[257] == 'G' &&
         std::equal(output + 1, output + 257, bytes.begin()) &&
         std::getc(file.get()) == EOF;
}

/* @verifies PPL-SPEC-001573
   @verifies PPL-SPEC-001574 */
class Default_Callback_Buffer : public c_streambuf {
public:
  /*!
    @verifies PPL-SPEC-001573
    @verifies PPL-SPEC-001574
  */
  Character_Traits::int_type
  flush_through_overflow() {
    return overflow(Character_Traits::eof());
  }
};

/*!
  @verifies PPL-SPEC-001573
  @verifies PPL-SPEC-001574
*/
struct Atomic_Callback_Failure {};

/*!
  @verifies PPL-SPEC-001573
  @verifies PPL-SPEC-001574
*/
class Stateful_Duplex_Buffer : public c_streambuf {
public:
  /*!
    @verifies PPL-SPEC-001573
    @verifies PPL-SPEC-001574
  */
  explicit Stateful_Duplex_Buffer(const std::string& input)
    : input_(input), position_(0), read_quota_(input.size()),
      write_quota_(std::numeric_limits<std::size_t>::max()),
      throw_read_(false), throw_write_(false), sync_result_(0) {
  }

  /*!
    @verifies PPL-SPEC-001573
  */
  void
  set_read_quota(std::size_t n) {
    read_quota_ = n;
  }

  /*!
    @verifies PPL-SPEC-001574
  */
  void
  set_write_quota(std::size_t n) {
    write_quota_ = n;
  }

  /*!
    @verifies PPL-SPEC-001573
  */
  void
  throw_on_read(bool b) {
    throw_read_ = b;
  }

  /*!
    @verifies PPL-SPEC-001574
  */
  void
  throw_on_write(bool b) {
    throw_write_ = b;
  }

  /*!
    @verifies PPL-SPEC-001574
  */
  void
  set_sync_result(int result) {
    sync_result_ = result;
  }

  /*!
    @verifies PPL-SPEC-001574
  */
  const std::string&
  output() const {
    return output_;
  }

private:
  /*! \brief
    Supply an input prefix within the remaining read quota.

    A zero-length request changes nothing. A configured exception precedes
    all output, cursor and quota changes.

    \return
    The minimum of requested, read_quota_ and the remaining input length.

    \param[out] output
    Destination with room for requested bytes.

    \param requested
    Maximum number of bytes to supply.

    \exception Atomic_Callback_Failure
    The nonzero request meets the configured read failure.

    @verifies PPL-SPEC-001573
    @verifies PPL-SPEC-001574
  */
  std::size_t
  cb_read(char* output, std::size_t requested) override {
    if (requested == 0) {
      return 0;
    }
    // These exception controls are atomic: no data is written or consumed
    // before throwing. They do not impose rollback on arbitrary callbacks.
    if (throw_read_) {
      throw Atomic_Callback_Failure();
    }
    const std::size_t count =
      std::min({requested, read_quota_, input_.size() - position_});
    if (count != 0) {
      std::memcpy(output, input_.data() + position_, count);
      position_ += count;
      read_quota_ -= count;
    }
    return count;
  }

  /*! \brief
    Accept an output prefix within the remaining write quota.

    A zero-length request changes nothing. A configured exception precedes
    all output and quota changes.

    \return
    The minimum of requested and write_quota_.

    \param input
    Source containing at least requested bytes.

    \param requested
    Number of bytes requested for output.

    \exception Atomic_Callback_Failure
    The nonzero request meets the configured write failure.

    @verifies PPL-SPEC-001573
    @verifies PPL-SPEC-001574
  */
  std::size_t
  cb_write(const char* input, std::size_t requested) override {
    if (requested == 0) {
      return 0;
    }
    if (throw_write_) {
      throw Atomic_Callback_Failure();
    }
    const std::size_t count = std::min(requested, write_quota_);
    if (count != 0) {
      output_.append(input, count);
      write_quota_ -= count;
    }
    return count;
  }

  /*! \brief
    Return the configured duplex synchronization status.

    \return
    The configured sync_result_.

    @verifies PPL-SPEC-001573
    @verifies PPL-SPEC-001574
  */
  int
  cb_sync() override {
    return sync_result_;
  }

  std::string input_;
  std::size_t position_;
  std::size_t read_quota_;
  std::size_t write_quota_;
  bool throw_read_;
  bool throw_write_;
  int sync_result_;
  std::string output_;
};

/*! @verifies PPL-SPEC-001573
    @verifies PPL-SPEC-001574 */
bool
default_callbacks_report_empty_reads_and_failed_writes() {
  Default_Callback_Buffer buffer;
  char guard = 'G';
  return buffer.sgetn(&guard, 1) == 0 && guard == 'G' &&
         Character_Traits::eq_int_type(buffer.sgetc(),
                                       Character_Traits::eof()) &&
         Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof()) &&
         buffer.sputn("A", 1) == 0 &&
         Character_Traits::eq_int_type(buffer.sputc('B'),
                                       Character_Traits::eof());
}

/*! @verifies PPL-SPEC-001573
    @verifies PPL-SPEC-001574 */
bool
default_callback_synchronization_has_no_side_effects() {
  Default_Callback_Buffer buffer;
  return buffer.pubsync() == 0 &&
         !Character_Traits::eq_int_type(buffer.flush_through_overflow(),
                                        Character_Traits::eof()) &&
         buffer.pubsync() == 0 &&
         Character_Traits::eq_int_type(buffer.sgetc(),
                                       Character_Traits::eof()) &&
         buffer.sputn("A", 1) == 0;
}

/*! @verifies PPL-SPEC-001574 */
bool
duplex_writing_preserves_peeked_literal_input() {
  Stateful_Duplex_Buffer buffer("ab");
  std::iostream stream(&buffer);
  if (stream.peek() != Character_Traits::to_int_type('a')) {
    return false;
  }
  stream.write("XY", 2);
  stream.flush();
  return stream.good() && buffer.output() == "XY" &&
         stream.get() == Character_Traits::to_int_type('a') &&
         stream.get() == Character_Traits::to_int_type('b') && stream.good();
}

/*! @verifies PPL-SPEC-001574 */
bool
duplex_sync_failure_preserves_cached_input() {
  Stateful_Duplex_Buffer buffer("ab");
  if (buffer.sgetc() != Character_Traits::to_int_type('a')) {
    return false;
  }
  buffer.set_sync_result(-1);
  if (buffer.pubsync() != -1 ||
      buffer.sbumpc() != Character_Traits::to_int_type('a')) {
    return false;
  }
  buffer.set_sync_result(0);
  return buffer.pubsync() == 0 && buffer.output().empty() &&
         buffer.sbumpc() == Character_Traits::to_int_type('b');
}

/*! @verifies PPL-SPEC-001574 */
bool
duplex_output_failure_preserves_unget_history() {
  Stateful_Duplex_Buffer buffer("ab");
  if (buffer.sbumpc() != Character_Traits::to_int_type('a')) {
    return false;
  }
  buffer.set_write_quota(0);
  return buffer.sputn("Z", 1) == 0 &&
         Character_Traits::eq_int_type(buffer.sputc('Q'),
                                       Character_Traits::eof()) &&
         !Character_Traits::eq_int_type(buffer.sungetc(),
                                        Character_Traits::eof()) &&
         buffer.sbumpc() == Character_Traits::to_int_type('a') &&
         buffer.sbumpc() == Character_Traits::to_int_type('b') &&
         buffer.output().empty();
}

/*! @verifies PPL-SPEC-001573 */
bool
cached_input_remains_readable_during_callback_refusal() {
  Stateful_Duplex_Buffer buffer("abc");
  if (buffer.sgetc() != Character_Traits::to_int_type('a')) {
    return false;
  }
  buffer.set_read_quota(0);
  char output[4] = {'x', 'x', 'x', 'G'};
  if (buffer.sgetn(output, 1) != 1 || output[0] != 'a' ||
      buffer.sgetn(output + 1, 1) != 0 || output[1] != 'x') {
    return false;
  }
  buffer.set_read_quota(2);
  return buffer.sgetn(output + 1, 2) == 2 && output[0] == 'a' &&
         output[1] == 'b' && output[2] == 'c' && output[3] == 'G';
}

/*! @verifies PPL-SPEC-001573 */
bool
istream_clear_recovers_after_controlled_callback_refusal() {
  Stateful_Duplex_Buffer buffer("ab");
  buffer.set_read_quota(0);
  std::istream input(&buffer);
  if (!Character_Traits::eq_int_type(input.get(), Character_Traits::eof()) ||
      !input.eof() || !input.fail() || input.bad()) {
    return false;
  }
  buffer.set_read_quota(2);
  input.clear();
  char output[3] = {'x', 'x', 'G'};
  input.read(output, 2);
  return input.good() && input.gcount() == 2 && output[0] == 'a' &&
         output[1] == 'b' && output[2] == 'G';
}

/*! @verifies PPL-SPEC-001574 */
bool
ostream_clear_recovers_after_controlled_callback_refusal() {
  Stateful_Duplex_Buffer buffer("");
  buffer.set_write_quota(0);
  std::ostream output(&buffer);
  output.write("AB", 2);
  if (!output.bad() || !buffer.output().empty()) {
    return false;
  }
  buffer.set_write_quota(2);
  output.clear();
  output.write("AB", 2);
  return output.good() && buffer.output() == "AB";
}

/*! @verifies PPL-SPEC-001573 */
bool
atomic_read_exception_reaches_direct_streambuf_client() {
  Stateful_Duplex_Buffer buffer("ab");
  buffer.throw_on_read(true);
  bool caught = false;
  try {
    (void)buffer.sgetc();
  } catch (const Atomic_Callback_Failure&) {
    caught = true;
  }
  buffer.throw_on_read(false);
  return caught && buffer.sbumpc() == Character_Traits::to_int_type('a') &&
         buffer.sbumpc() == Character_Traits::to_int_type('b');
}

/*! @verifies PPL-SPEC-001573 */
bool
istream_badbit_records_atomic_callback_failure() {
  Stateful_Duplex_Buffer buffer("ab");
  buffer.throw_on_read(true);
  std::istream input(&buffer);
  if (!Character_Traits::eq_int_type(input.get(), Character_Traits::eof()) ||
      !input.bad()) {
    return false;
  }
  buffer.throw_on_read(false);
  input.clear();
  return input.get() == Character_Traits::to_int_type('a') && input.good();
}

/*! @verifies PPL-SPEC-001573 */
bool
istream_exception_mask_propagates_atomic_callback_failure() {
  Stateful_Duplex_Buffer buffer("ab");
  buffer.throw_on_read(true);
  std::istream input(&buffer);
  input.exceptions(std::ios_base::badbit);
  bool caught = false;
  try {
    (void)input.get();
  } catch (const Atomic_Callback_Failure&) {
    caught = true;
  }
  if (!caught || !input.bad()) {
    return false;
  }
  buffer.throw_on_read(false);
  input.clear();
  return input.get() == Character_Traits::to_int_type('a') && input.good();
}

/*! @verifies PPL-SPEC-001574 */
bool
ostream_badbit_records_atomic_callback_failure() {
  Stateful_Duplex_Buffer buffer("");
  buffer.throw_on_write(true);
  std::ostream output(&buffer);
  output.write("A", 1);
  if (!output.bad() || !buffer.output().empty()) {
    return false;
  }
  buffer.throw_on_write(false);
  output.clear();
  output.write("A", 1);
  return output.good() && buffer.output() == "A";
}

/*! @verifies PPL-SPEC-001574 */
bool
ostream_exception_mask_propagates_atomic_callback_failure() {
  Stateful_Duplex_Buffer buffer("");
  buffer.throw_on_write(true);
  std::ostream output(&buffer);
  output.exceptions(std::ios_base::badbit);
  bool caught = false;
  try {
    output.write("A", 1);
  } catch (const Atomic_Callback_Failure&) {
    caught = true;
  }
  if (!caught || !output.bad() || !buffer.output().empty()) {
    return false;
  }
  buffer.throw_on_write(false);
  output.clear();
  output.write("A", 1);
  return output.good() && buffer.output() == "A";
}

/*! @verifies PPL-SPEC-001574 */
bool
unitbuf_sync_failure_preserves_input_and_written_prefix() {
  Stateful_Duplex_Buffer buffer("ab");
  if (buffer.sgetc() != Character_Traits::to_int_type('a')) {
    return false;
  }
  std::ostream output(&buffer);
  output << std::unitbuf;
  buffer.set_sync_result(-1);
  output.put('X');
  if (!output.bad() || buffer.output() != "X" ||
      buffer.sbumpc() != Character_Traits::to_int_type('a')) {
    return false;
  }
  buffer.set_sync_result(0);
  output.clear();
  output << std::nounitbuf;
  output.put('Y');
  output.flush();
  return output.good() && buffer.output() == "XY" &&
         buffer.sbumpc() == Character_Traits::to_int_type('b');
}

// A forward-only standard streambuf may refuse putback. The numeric parser
// must report that lost lookahead as a stream failure, not a successful
// token.
/* @verifies PPL-SPEC-000526 */
class Forward_Only_Token_Buffer : public std::streambuf {
public:
  /* @verifies PPL-SPEC-000526 */
  explicit Forward_Only_Token_Buffer(const std::string& input)
    : input_(input), position_(0) {
  }

private:
  /* @verifies PPL-SPEC-000526 */
  int_type
  underflow() override {
    return position_ == input_.size()
             ? traits_type::eof()
             : traits_type::to_int_type(input_.at(position_));
  }

  /* @verifies PPL-SPEC-000526 */
  int_type
  uflow() override {
    const int_type c = underflow();
    if (!traits_type::eq_int_type(c, traits_type::eof())) {
      ++position_;
    }
    return c;
  }

  std::string input_;
  std::size_t position_;
};

/*!
  \brief Check rational parser rejects lost delimiter putback.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000526
*/
bool
rational_parser_rejects_lost_delimiter_putback() {
  for (const char* text : {"12;", "-7/9;", "1.25;", "3e2;"}) {
    Forward_Only_Token_Buffer buffer(text);
    std::istream input(&buffer);
    mpq_class actual(23);
    const Result result = Checked::input_mpq(actual, input);
    if (result != V_CVT_STR_UNK || !input.bad() || !input.fail()) {
      nout << "putback refusal: token=" << text << ", result=" << result
           << ", state=" << input.rdstate() << '\n';
      return false;
    }
  }
  return true;
}

/*!
  \brief Check forward only numeric input at eof needs no putback.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000526
*/
bool
forward_only_numeric_input_at_eof_needs_no_putback() {
  struct Case {
    const char* literal;
    mpq_class expected;
  };

  const Case cases[] = {{"12", mpq_class(12)},
                        {"-7", mpq_class(-7)},
                        {"1.25", mpq_class(5, 4)},
                        {"3e2", mpq_class(300)}};
  for (const Case& c : cases) {
    Forward_Only_Token_Buffer buffer(c.literal);
    std::istream input(&buffer);
    mpq_class actual(23);
    if (Checked::input_mpq(actual, input) != V_EQ || input.bad() ||
        input.fail() || !input.eof() || actual != c.expected) {
      return false;
    }
  }
  return true;
}

// Model an atomic transport failure at a chosen byte.  Positive callback
// chunks still have exactly the semantics of successive single-byte reads.
/* @verifies PPL-SPEC-000526
   @verifies PPL-SPEC-001573 */
class Failing_Token_Buffer : public c_streambuf {
public:
  /* @verifies PPL-SPEC-000526
     @verifies PPL-SPEC-001573 */
  Failing_Token_Buffer(const std::string& text, std::size_t fail_at)
    : text_(text), position_(0), fail_at_(fail_at) {
  }

  /* @verifies PPL-SPEC-000526
     @verifies PPL-SPEC-001573 */
  void
  reconnect(const std::string& text) {
    text_ = text;
    position_ = 0;
    fail_at_ = std::numeric_limits<std::size_t>::max();
  }

private:
  /* @verifies PPL-SPEC-000526
     @verifies PPL-SPEC-001573 */
  std::size_t
  cb_read(char* output, std::size_t requested) override {
    if (requested == 0) {
      return 0;
    }
    if (position_ == fail_at_) {
      throw Atomic_Callback_Failure();
    }
    if (position_ == text_.size()) {
      return 0;
    }
    *output = text_.at(position_++);
    return 1;
  }

  std::string text_;
  std::size_t position_;
  std::size_t fail_at_;
};

/* @verifies PPL-SPEC-000526
   @verifies PPL-SPEC-001573 */
bool
recover_rational_input(Failing_Token_Buffer& buffer, std::istream& input,
                       mpq_class& value) {
  // A callback throw has left no pending input byte.  Reconnect the source
  // and reset the stream state; no promise is made about a failed payload.
  buffer.reconnect("7/9 frame_end");
  input.clear();
  value = 23;
  std::string frame;
  return Checked::input_mpq(value, input) == V_EQ &&
         value == mpq_class(7, 9) && bool(input >> frame) &&
         frame == "frame_end";
}

/* @verifies PPL-SPEC-000526
   @verifies PPL-SPEC-001573 */
bool
rational_callback_failures(const std::string& literal, bool propagate) {
  for (std::size_t fail_at = 0; fail_at != literal.size(); ++fail_at) {
    Failing_Token_Buffer buffer(literal, fail_at);
    std::istream input(&buffer);
    if (propagate) {
      input.exceptions(std::ios_base::badbit);
    }
    mpq_class value(23);
    bool caught = false;
    Result result = V_EQ;
    try {
      result = Checked::input_mpq(value, input);
    } catch (const Atomic_Callback_Failure&) {
      caught = true;
    }
    if (caught != propagate || !input.bad() || !input.fail() ||
        (!propagate && result != V_CVT_STR_UNK) ||
        !recover_rational_input(buffer, input, value)) {
      nout << "numeric callback failure: literal=" << literal
           << ", byte=" << fail_at << ", propagate=" << propagate << '\n';
      return false;
    }
  }
  return true;
}

/*!
  \brief Check numeric input reports numerator transport failures.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000526
  @verifies PPL-SPEC-001573
*/
bool
numeric_input_reports_numerator_transport_failures() {
  return rational_callback_failures("-125", false);
}

/*!
  \brief Check numeric input reports denominator transport failures.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000526
  @verifies PPL-SPEC-001573
*/
bool
numeric_input_reports_denominator_transport_failures() {
  return rational_callback_failures("-12/5", false);
}

/*!
  \brief Check numeric input reports exponent transport failures.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000526
  @verifies PPL-SPEC-001573
*/
bool
numeric_input_reports_exponent_transport_failures() {
  return rational_callback_failures("3e-2", false);
}

/*!
  \brief Check numeric input exception mask preserves transport cause.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000526
  @verifies PPL-SPEC-001573
*/
bool
numeric_input_exception_mask_preserves_transport_cause() {
  return rational_callback_failures("-12/5", true) &&
         rational_callback_failures("3e-2", true);
}

/* @verifies PPL-SPEC-000726
   @verifies PPL-SPEC-001573 */
bool
interval_callback_failures(bool propagate) {
  const std::string literal("[-3/2,7/4]");
  for (std::size_t fail_at = 0; fail_at != literal.size(); ++fail_at) {
    Failing_Token_Buffer buffer(literal, fail_at);
    std::istream input(&buffer);
    if (propagate) {
      input.exceptions(std::ios_base::badbit);
    }
    rt_r_oc value(UNIVERSE);
    bool caught = false;
    try {
      input >> value;
    } catch (const Atomic_Callback_Failure&) {
      caught = true;
    }
    if (caught != propagate || !input.bad() || !input.fail()) {
      nout << "interval callback failure: byte=" << fail_at
           << ", propagate=" << propagate << '\n';
      return false;
    }
    // Failed extraction need not preserve the old interval.  Overwrite it
    // before any mathematical query and verify a complete fresh record.
    value.assign(UNIVERSE);
    buffer.reconnect("[-2,3) frame_end");
    input.clear();
    std::string frame;
    if (!(input >> value >> frame) || frame != "frame_end" || !value.OK() ||
        value.is_empty() || value.lower() != -2 || value.upper() != 3 ||
        value.lower_is_open() || !value.upper_is_open()) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check interval input reports transport failure and recovers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-001573
*/
bool
interval_input_reports_transport_failure_and_recovers() {
  return interval_callback_failures(false);
}

/*!
  \brief Check interval input exception mask preserves transport cause.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-001573
*/
bool
interval_input_exception_mask_preserves_transport_cause() {
  return interval_callback_failures(true);
}

/*! @verifies PPL-SPEC-001575 */
bool
stdio_empty_reads_and_unget_do_not_invent_history() {
  Literal_File file = make_literal_file("", 0);
  if (!file) {
    return false;
  }
  File_Stream_Buffer buffer(file.get());
  char guard = 'G';
  return Character_Traits::eq_int_type(buffer.sungetc(),
                                       Character_Traits::eof()) &&
         Character_Traits::eq_int_type(buffer.sgetc(),
                                       Character_Traits::eof()) &&
         Character_Traits::eq_int_type(buffer.sungetc(),
                                       Character_Traits::eof()) &&
         buffer.sgetn(&guard, 1) == 0 && guard == 'G' &&
         Character_Traits::eq_int_type(buffer.sungetc(),
                                       Character_Traits::eof());
}

/*! @verifies PPL-SPEC-001575 */
bool
stdio_explicit_putback_before_read_preserves_the_entire_pending_input() {
  for (unsigned byte : {0U, 1U, 127U, 128U, 255U}) {
    Literal_File file = make_literal_file("abc", 3);
    if (!file) {
      return false;
    }
    File_Stream_Buffer buffer(file.get());
    const char replacement = static_cast<char>(byte);
    if (buffer.sputbackc(replacement) !=
        Character_Traits::to_int_type(replacement)) {
      return false;
    }
    std::array<char, 5> output = {{'x', 'x', 'x', 'x', 'G'}};
    if (buffer.sgetn(output.data(), 4) != 4 || output.at(0) != replacement ||
        output.at(1) != 'a' || output.at(2) != 'b' || output.at(3) != 'c' ||
        output.at(4) != 'G' ||
        !Character_Traits::eq_int_type(buffer.sgetc(),
                                       Character_Traits::eof())) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001575 */
bool
stdio_explicit_putback_replaces_the_last_byte_and_preserves_the_suffix() {
  for (unsigned byte : {0U, 1U, 65U, 127U, 128U, 255U}) {
    Literal_File file = make_literal_file("abc", 3);
    if (!file) {
      return false;
    }
    File_Stream_Buffer buffer(file.get());
    const char replacement = static_cast<char>(byte);
    if (buffer.sbumpc() != Character_Traits::to_int_type('a') ||
        buffer.sputbackc(replacement) !=
          Character_Traits::to_int_type(replacement)) {
      return false;
    }
    std::array<char, 4> output = {{'x', 'x', 'x', 'G'}};
    if (buffer.sgetn(output.data(), 3) != 3 || output.at(0) != replacement ||
        output.at(1) != 'b' || output.at(2) != 'c' || output.at(3) != 'G' ||
        !Character_Traits::eq_int_type(buffer.sbumpc(),
                                       Character_Traits::eof())) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001576 */
bool
stdio_readonly_output_refusal_is_reported() {
  Readonly_File_Path path;
  if (path.get().empty()) {
    return false;
  }
  const std::string filename = path.get().string();
  const char literal[] = {'a', 'b', 'c'};
  {
    Literal_File writable(std::fopen(filename.c_str(), "wb"), std::fclose);
    if (!writable ||
        std::fwrite(literal, 1, sizeof(literal), writable.get()) !=
          sizeof(literal)) {
      return false;
    }
  }
  Literal_File file(std::fopen(filename.c_str(), "rb"), std::fclose);
  char actual[sizeof(literal)] = {};
  if (!file ||
      std::fread(actual, 1, sizeof(actual), file.get()) != sizeof(actual) ||
      std::memcmp(actual, literal, sizeof(actual)) != 0) {
    return false;
  }
  std::rewind(file.get());
  File_Stream_Buffer buffer(file.get());
  if (buffer.sputn("XYZ", 3) != 0 || !std::ferror(file.get())) {
    return false;
  }
  std::clearerr(file.get());
  if (!Character_Traits::eq_int_type(buffer.sputc('Q'),
                                     Character_Traits::eof()) ||
      !std::ferror(file.get())) {
    return false;
  }
  std::clearerr(file.get());
  std::ostream output(&buffer);
  output.put('Z');
  return output.bad() && std::ferror(file.get());
}

/*! @verifies PPL-SPEC-001573
    @verifies PPL-SPEC-001574 */
bool
callback_zero_requests_accept_null_without_consuming_state() {
  Literal_Read_Buffer input("ab");
  if (input.sgetc() != Character_Traits::to_int_type('a') ||
      input.sgetn(nullptr, 0) != 0 ||
      input.sbumpc() != Character_Traits::to_int_type('a') ||
      Character_Traits::eq_int_type(input.sungetc(),
                                    Character_Traits::eof()) ||
      input.sgetn(nullptr, 0) != 0 ||
      input.sbumpc() != Character_Traits::to_int_type('a') ||
      input.sbumpc() != Character_Traits::to_int_type('b')) {
    return false;
  }
  Literal_Write_Buffer output(3);
  return output.sputn(nullptr, 0) == 0 && output.output().empty() &&
         output.sputn("XYZ", 3) == 3 && output.output() == "XYZ";
}

#if defined(__APPLE__) || defined(__FreeBSD__)
/*! @verifies PPL-SPEC-001576 */
int
refuse_stdio_write(void*, const char*, int) {
  return -1;
}
#endif

/*! @verifies PPL-SPEC-001576 */
bool
stdio_flush_failure_reaches_eof_overflow_and_sync() {
  std::array<char, 256> storage;
#if defined(__APPLE__) || defined(__FreeBSD__)
  Literal_File file(
    funopen(nullptr, nullptr, refuse_stdio_write, nullptr, nullptr),
    std::fclose);
#else
  // This device provides a deterministic ENOSPC result on systems with it.
  Literal_File file(std::fopen("/dev/full", "wb"), std::fclose);
  if (!file) {
    nout << "No controlled failing stdio destination on this platform.\n";
    return true;
  }
#endif
  if (!file) {
    return false;
  }
  // The supplied storage must outlive fclose, including its final flush.
  if (std::setvbuf(file.get(), storage.data(), _IOFBF, storage.size()) != 0) {
    return false;
  }
  File_Stream_Buffer buffer(file.get());
  if (buffer.sputn("AB", 2) != 2 ||
      !Character_Traits::eq_int_type(buffer.flush_through_overflow(),
                                     Character_Traits::eof()) ||
      !std::ferror(file.get())) {
    file.reset();
    return false;
  }
  std::clearerr(file.get());
  const bool failed = buffer.sputn("CD", 2) == 2 && buffer.pubsync() != 0 &&
                      std::ferror(file.get());
  file.reset();
  return failed;
}

} // namespace

BEGIN_MAIN
DO_TEST(cached_peek_then_bulk_read_advances_input);
DO_TEST(zero_request_preserves_peek_and_single_reads_consume_it);
DO_TEST(high_bit_bytes_remain_distinct_from_eof);
DO_TEST(empty_source_preserves_output_and_reports_eof);
DO_TEST(callback_buffer_numeric_parser_integration);
DO_TEST(empty_source_unget_does_not_invent_input);
DO_TEST(optional_single_read_unget_feature);
DO_TEST(repeated_unget_preserves_already_restored_pending_byte);
DO_TEST(successful_bulk_unget_preserves_bulk_pending_suffix);
DO_TEST(successful_bulk_unget_preserves_peeked_pending_byte);
DO_TEST(successful_unget_uses_most_recent_single_read);
DO_TEST(zero_request_preserves_putback_history);
DO_TEST(partial_callback_writes_preserve_counts_and_bytes);
DO_TEST(callback_synchronization_reports_success_and_failure);
DO_TEST(explicit_putback_preserves_replaced_byte_and_literal_suffix);
DO_TEST(refused_explicit_putback_preserves_pending_input_and_later_history);
DO_TEST(single_read_unget_keeps_all_byte_values_distinct_from_eof);
DO_TEST(rational_interval_callback_parser_preserves_trailing_input);
DO_TEST(stdio_cached_input_preserves_literal_binary_bytes);
DO_TEST(stdio_successful_putback_preserves_pending_suffix);
DO_TEST(stdio_output_and_synchronization_preserve_literal_bytes);
DO_TEST(stdio_numeric_parsers_preserve_trailing_input);
DO_TEST(zero_callback_bulk_read_stops_without_consuming_later_input);
DO_TEST(zero_callback_bulk_write_stops_without_consuming_later_bytes);
DO_TEST(chunked_bulk_reads_match_single_character_successes);
DO_TEST(partial_bulk_reads_stop_at_actual_end);
DO_TEST(chunked_bulk_writes_match_single_character_successes);
DO_TEST(partial_bulk_writes_stop_at_actual_failure);
DO_TEST(stream_reads_from_chunked_callbacks_preserve_state);
DO_TEST(stream_writes_to_chunked_callbacks_preserve_state);
DO_TEST(stdio_all_bytes_cross_mixed_bulk_boundaries);
DO_TEST(stdio_all_output_bytes_and_borrowed_file_survive_destruction);
DO_TEST(default_callbacks_report_empty_reads_and_failed_writes);
DO_TEST(default_callback_synchronization_has_no_side_effects);
DO_TEST(duplex_writing_preserves_peeked_literal_input);
DO_TEST(duplex_sync_failure_preserves_cached_input);
DO_TEST(duplex_output_failure_preserves_unget_history);
DO_TEST(cached_input_remains_readable_during_callback_refusal);
DO_TEST(istream_clear_recovers_after_controlled_callback_refusal);
DO_TEST(ostream_clear_recovers_after_controlled_callback_refusal);
DO_TEST(atomic_read_exception_reaches_direct_streambuf_client);
DO_TEST(istream_badbit_records_atomic_callback_failure);
DO_TEST(istream_exception_mask_propagates_atomic_callback_failure);
DO_TEST(ostream_badbit_records_atomic_callback_failure);
DO_TEST(ostream_exception_mask_propagates_atomic_callback_failure);
DO_TEST(unitbuf_sync_failure_preserves_input_and_written_prefix);
DO_TEST(rational_parser_rejects_lost_delimiter_putback);
DO_TEST(forward_only_numeric_input_at_eof_needs_no_putback);
DO_TEST(numeric_input_reports_numerator_transport_failures);
DO_TEST(numeric_input_reports_denominator_transport_failures);
DO_TEST(numeric_input_reports_exponent_transport_failures);
DO_TEST(numeric_input_exception_mask_preserves_transport_cause);
DO_TEST(interval_input_reports_transport_failure_and_recovers);
DO_TEST(interval_input_exception_mask_preserves_transport_cause);
DO_TEST(stdio_empty_reads_and_unget_do_not_invent_history);
DO_TEST(
  stdio_explicit_putback_before_read_preserves_the_entire_pending_input);
DO_TEST(
  stdio_explicit_putback_replaces_the_last_byte_and_preserves_the_suffix);
DO_TEST(stdio_readonly_output_refusal_is_reported);
DO_TEST(callback_zero_requests_accept_null_without_consuming_state);
DO_TEST(stdio_flush_failure_reaches_eof_overflow_and_sync);
END_MAIN
