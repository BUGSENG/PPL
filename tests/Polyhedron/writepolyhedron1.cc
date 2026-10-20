/* Test operator<<(std::ostream&, const Polyhedron&).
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
#include "wrap_string.hh"
#include <clocale>
#include <limits>

using namespace IO_Operators;

namespace {

bool
print_inconsistent_polyhedron_as_false() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph(3);
  ph.add_constraint(  A - B       >= 3);
  ph.add_constraint(    - B +   C >= 3);
  ph.add_constraint(  A - B       <= 1);
  ph.add_constraint(  A - B + 3*C >= 3);
  ph.add_constraint(3*A     + 2*C >= 3);

  std::stringstream s;
  s << ph;

  nout << "*** s << ph ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "false";
}

bool
print_zero_dimensional_universe_as_true() {
  NNC_Polyhedron ph1;

  C_Polyhedron ph(ph1.constraints());

  std::stringstream s;
  s << ph;

  nout << "*** s << ph ***" << endl << "`" << s.str() << "'" << endl;

  return s.str() == "true";
}

bool
terminators_and_explicit_newlines() {
  return wrap_string("", 0, 0, 0).empty()
    && wrap_string("A", 3, 0, 0) == "A"
    && wrap_string("A", 3, 1, 1) == "A"
    && wrap_string(std::string("AB\0CD", 5), 0, 10, 10) == "AB"
    && wrap_string("ab\ncd", 2, 20, 20) == "ab\n  cd"
    && wrap_string("ab\n", 2, 20, 20) == "ab"
    && wrap_string("\n\nA", 2, 20, 20) == "\n\n  A";
}

bool
commas_remain_with_the_preceding_text() {
  return wrap_string("a b,c d", 2, 5, 5) == "a b,\n  c d"
    && wrap_string("a,b c d", 1, 3, 3) == "a,\n b c\n d";
}

bool
whitespace_at_and_before_the_preferred_boundary() {
  return wrap_string("aa bb", 0, 2, 2) == "aa\nbb"
    && wrap_string("ab cd ef", 2, 4, 4) == "ab\n  cd\n  ef"
    && wrap_string("ab\tcd", 0, 2, 2) == "ab\ncd";
}

bool
first_line_and_continuation_widths_are_independent() {
  return wrap_string("aa bb cc", 3, 5, 2) == "aa bb\n   cc"
    && wrap_string("aa bb cc", 0, 2, 5) == "aa\nbb cc";
}

bool
unbroken_words_can_exceed_preferred_widths() {
  return wrap_string("abcdef gh", 2, 2, 2) == "abcdef\n  gh"
    && wrap_string("abcdef", 2, 1, 1) == "abcdef";
}

bool
zero_and_maximum_widths_preserve_terminator_bounds() {
  const unsigned maximum = std::numeric_limits<unsigned>::max();
  return wrap_string("abcd, ef", 1, 0, 0) == "abcd,\n ef"
    && wrap_string("abcd, ef", 0, maximum, maximum) == "abcd, ef";
}

bool
high_byte_wrapping_preserves_bytes_and_locale() {
  const char* const current_locale = std::setlocale(LC_CTYPE, nullptr);
  if (current_locale == nullptr) {
    return false;
  }
  // setlocale may overwrite its returned storage: save the name first.
  const std::string saved_locale(current_locale);
  bool locale_restored = false;
  bool output_ok = false;
  {
    struct Restore_Ctype {
      const char* name;
      bool& restored;
      ~Restore_Ctype() {
        restored = std::setlocale(LC_CTYPE, name) != nullptr;
      }
    } restore{saved_locale.c_str(), locale_restored};
    if (std::setlocale(LC_CTYPE, "C") != nullptr) {
      // Byte counts, not Unicode character widths, govern wrapping.
      const std::string euro("\xe2\x82\xac", 3);
      const std::string high80(1, static_cast<char>(0x80));
      const std::string highff(1, static_cast<char>(0xff));
      const std::string input = euro + " A " + high80 + " " + highff;
      const std::string expected = euro + "\n A\n " + high80 + "\n " + highff;
      output_ok = wrap_string(input, 1, 2, 2) == expected;
    }
  }
  return output_ok && locale_restored;
}

bool
separator_space_runs_are_discarded_after_wrapped_words_and_commas() {
  return wrap_string("aa    bb", 2, 2, 2) == "aa\n  bb"
    && wrap_string("ab,    cd", 2, 3, 3) == "ab,\n  cd"
    && wrap_string("aa    ", 2, 2, 2) == "aa"
    && wrap_string("aa\t   bb", 2, 2, 2) == "aa\n  bb";
}

bool
explicit_newlines_and_zero_widths_skip_only_separator_spaces() {
  return wrap_string("aa\n   bb\n  cc", 1, 20, 20) == "aa\n bb\n cc"
    && wrap_string("\n    \n   bb", 2, 20, 20) == "\n\n  bb"
    && wrap_string("aa    bb", 1, 0, 0) == "aa\n bb"
    && wrap_string("aa   \n   bb", 1, 2, 2) == "aa\n\n bb";
}

bool commas_at_the_preferred_boundary_remain_inside_unbroken_words() {
  return wrap_string("ab,cd ef", 0, 2, 20) == "ab,cd\nef"
    && wrap_string("abc,de fg", 1, 3, 20) == "abc,de\n fg"
    && wrap_string("a,,b cd", 2, 1, 20) == "a,,\n  b cd";
}
bool continuation_boundaries_apply_the_same_comma_selection_rule() {
  return wrap_string("A\nab,cd ef", 2, 20, 2) == "A\n  ab,cd\n  ef"
    && wrap_string("A\na,,b cd", 1, 20, 1) == "A\n a,,\n b\n cd";
}
bool leading_ascii_whitespace_is_preserved_when_the_line_fits() {
  for (char space : {' ', '\t', '\r', '\v', '\f'}) {
    const std::string text = std::string(1, space) + "AB";
    if (wrap_string(text, 0, 20, 20) != text
        || wrap_string(text, 3, 3, 3) != text)
      return false;
  }
  return true;
}
bool interior_ascii_whitespace_runs_are_preserved_when_the_line_fits() {
  for (char space : {' ', '\t', '\r', '\v', '\f'}) {
    for (unsigned count : {2U, 3U, 5U}) {
      const std::string text = "A" + std::string(count, space) + "B";
      if (wrap_string(text, 0, 20, 20) != text
          || wrap_string(text, 2, 20, 20) != text)
        return false;
    }
  }
  return true;
}
bool commas_take_priority_over_later_whitespace_without_rewriting_prefixes() {
  return wrap_string(" aa,  bb cc", 2, 5, 20) == " aa,\n  bb cc"
    && wrap_string(" a,  b, cd", 1, 7, 20) == " a,  b,\n cd"
    && wrap_string("A\n x,  yz ww", 2, 20, 5) == "A\n  x,\n  yz ww";
}

} // namespace

BEGIN_MAIN
  DO_TEST(print_inconsistent_polyhedron_as_false);
  DO_TEST(print_zero_dimensional_universe_as_true);
  DO_TEST(terminators_and_explicit_newlines);
  DO_TEST(commas_remain_with_the_preceding_text);
  DO_TEST(whitespace_at_and_before_the_preferred_boundary);
  DO_TEST(first_line_and_continuation_widths_are_independent);
  DO_TEST(unbroken_words_can_exceed_preferred_widths);
  DO_TEST(zero_and_maximum_widths_preserve_terminator_bounds);
  DO_TEST(high_byte_wrapping_preserves_bytes_and_locale);
  DO_TEST(separator_space_runs_are_discarded_after_wrapped_words_and_commas);
  DO_TEST(explicit_newlines_and_zero_widths_skip_only_separator_spaces);
  DO_TEST(commas_at_the_preferred_boundary_remain_inside_unbroken_words);
  DO_TEST(continuation_boundaries_apply_the_same_comma_selection_rule);
  DO_TEST(leading_ascii_whitespace_is_preserved_when_the_line_fits);
  DO_TEST(interior_ascii_whitespace_runs_are_preserved_when_the_line_fits);
  DO_TEST(commas_take_priority_over_later_whitespace_without_rewriting_prefixes);
END_MAIN
