/* Test c_streambuf cached input and byte representation.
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

#include "ppl_test.hh"
#include "c_streambuf_defs.hh"
#include <algorithm>
#include <cstring>
#include <string>

namespace {

using Character_Traits = std::char_traits<char>;

class Literal_Read_Buffer : public c_streambuf {
public:
  explicit Literal_Read_Buffer(const std::string& input)
    : input_(input), position_(0) {
  }

private:
  std::size_t cb_read(char* output, std::size_t requested) override {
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

bool
cached_peek_then_bulk_read_advances_input() {
  Literal_Read_Buffer buffer("abc");
  if (buffer.sgetc() != Character_Traits::to_int_type('a')
      || buffer.sgetc() != Character_Traits::to_int_type('a')) {
    return false;
  }
  char output[2] = {'x', 'x'};
  if (buffer.sgetn(output, 2) != 2 || output[0] != 'a' || output[1] != 'b'
      || buffer.sgetc() != Character_Traits::to_int_type('c')
      || buffer.sbumpc() != Character_Traits::to_int_type('c')) {
    return false;
  }
  return Character_Traits::eq_int_type(buffer.sgetc(), Character_Traits::eof());
}

bool
zero_request_preserves_peek_and_single_reads_consume_it() {
  Literal_Read_Buffer buffer("ab");
  char output = 'x';
  if (buffer.sgetc() != Character_Traits::to_int_type('a')
      || buffer.sgetn(&output, 0) != 0 || output != 'x'
      || buffer.sgetc() != Character_Traits::to_int_type('a')
      || buffer.sgetn(&output, 1) != 1 || output != 'a'
      || buffer.sgetc() != Character_Traits::to_int_type('b')
      || buffer.sgetn(&output, 1) != 1 || output != 'b') {
    return false;
  }
  return Character_Traits::eq_int_type(buffer.sgetc(), Character_Traits::eof());
}

bool
high_bit_bytes_remain_distinct_from_eof() {
  for (unsigned byte : {0xffU, 0x80U, 0x00U}) {
    const char character = static_cast<char>(byte);
    const auto expected = Character_Traits::to_int_type(character);
    std::string input(1, character);
    input += 'Z';
    Literal_Read_Buffer buffer(input);
    if (Character_Traits::eq_int_type(expected, Character_Traits::eof())
        || buffer.sgetc() != expected || buffer.sgetc() != expected
        || buffer.sbumpc() != expected
        || buffer.sgetc() != Character_Traits::to_int_type('Z')) {
      return false;
    }
    char output = 'x';
    if (buffer.sgetn(&output, 1) != 1 || output != 'Z'
        || !Character_Traits::eq_int_type(buffer.sgetc(), Character_Traits::eof())) {
      return false;
    }
  }
  return true;
}

bool
empty_source_preserves_output_and_reports_eof() {
  Literal_Read_Buffer buffer("");
  char output[3] = {'x', 'y', 'z'};
  if (!Character_Traits::eq_int_type(buffer.sgetc(), Character_Traits::eof())
      || buffer.sgetn(output, 0) != 0 || buffer.sgetn(output, 3) != 0
      || output[0] != 'x' || output[1] != 'y' || output[2] != 'z') {
    return false;
  }
  return Character_Traits::eq_int_type(buffer.sbumpc(), Character_Traits::eof());
}

} // namespace

BEGIN_MAIN
  DO_TEST(cached_peek_then_bulk_read_advances_input);
  DO_TEST(zero_request_preserves_peek_and_single_reads_consume_it);
  DO_TEST(high_bit_bytes_remain_distinct_from_eof);
  DO_TEST(empty_source_preserves_output_and_reports_eof);
END_MAIN
