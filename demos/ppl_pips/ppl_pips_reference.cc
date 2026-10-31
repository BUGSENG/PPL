/* Strict parsing of native PipLib symbolic reference results.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
The PPL is free software; you can redistribute it and/or modify it under
the terms of the GNU Affero General Public License as published by the Free
Software Foundation; version 3 of the License only. The PPL is distributed WITHOUT ANY WARRANTY; without
even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE. See the GNU Affero General Public License for more details.
You should have received a copy of the GNU Affero General Public License along
with the PPL; see the file COPYING. If not, see <https://www.gnu.org/licenses/>.
*/

#include "ppl_pips_check.hh"
#include <limits>
#include <utility>

namespace PPL_PIPS_Check {

Parse_Error::~Parse_Error() = default;

namespace {

// The bound also keeps recursive destruction of a parsed tree safe. Comment
// balancing is iterative, but applies the same explicit nesting restriction.
const std::size_t maximum_nesting = 256;

class Reference_Parser {
public:
  Reference_Parser(std::istream& input, const std::size_t variables,
                   const std::size_t parameters)
    : input_(input), variables_(variables), parameters_(parameters) {
  }

  Reference parse() {
    if (parameters_ == std::numeric_limits<std::size_t>::max()) {
      error("unsupported reference parameter count");
    }
    expect(OPEN, "'(' at the start of the reference result");
    expect(OPEN, "a parenthesized reference comment");
    skip_comment();

    Reference result;
    if (peek().kind == CLOSE) {
      // No quast denotes a void initial context. It is distinct from the
      // explicit infeasible quast () and from a feasible empty tuple (list).
      result.void_context = true;
    }
    else {
      result.root = group(parameters_, 0);
    }
    expect(CLOSE, "')' at the end of the reference result");
    expect(END, "the end of the reference file");
    return result;
  }

private:
  enum Token_Kind { END, OPEN, CLOSE, VECTOR_OPEN, VECTOR_CLOSE,
                    SLASH, INTEGER, WORD };

  struct Token {
    Token_Kind kind = END;
    std::string spelling;
  };

  std::istream& input_;
  const std::size_t variables_;
  const std::size_t parameters_;
  std::size_t line_ = 1;
  std::size_t column_ = 1;
  bool have_token_ = false;
  Token token_;

  [[noreturn]] void error(const std::string& message) const {
    throw Parse_Error("reference line " + std::to_string(line_)
                      + ", column " + std::to_string(column_) + ": "
                      + message);
  }

  static bool digit(const int c) {
    return c >= '0' && c <= '9';
  }

  static bool letter(const int c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
  }

  static bool whitespace(const int c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r'
      || c == '\f' || c == '\v';
  }

  int look_character() {
    const int c = input_.peek();
    if (c == std::char_traits<char>::eof()
        && (input_.bad() || (input_.fail() && !input_.eof()))) {
      error("cannot read reference input");
    }
    return c;
  }

  int character() {
    const int c = input_.get();
    if (c == std::char_traits<char>::eof()) {
      if (input_.bad() || (input_.fail() && !input_.eof())) {
        error("cannot read reference input");
      }
      return c;
    }
    if (c == '\n') {
      ++line_;
      column_ = 1;
    }
    else {
      ++column_;
    }
    return c;
  }

  Token lex() {
    while (whitespace(look_character())) {
      character();
    }
    const int c = character();
    Token result;
    switch (c) {
    case std::char_traits<char>::eof():
      return result;
    case '(':
      result.kind = OPEN;
      return result;
    case ')':
      result.kind = CLOSE;
      return result;
    case ']':
      result.kind = VECTOR_CLOSE;
      return result;
    case '/':
      result.kind = SLASH;
      return result;
    case '#':
      if (character() != '[') {
        error("expected '#[' to start an affine vector");
      }
      result.kind = VECTOR_OPEN;
      return result;
    default:
      break;
    }
    if (digit(c) || c == '+' || c == '-') {
      result.kind = INTEGER;
      result.spelling += static_cast<char>(c);
      if (!digit(c) && !digit(look_character())) {
        error("an integer sign must be followed by decimal digits");
      }
      while (digit(look_character())) {
        result.spelling += static_cast<char>(character());
      }
      // Native output separates numeric coefficients. Do not reinterpret
      // arithmetic-looking text such as 1+0 as two coefficient tokens.
      const int next = look_character();
      if (letter(next) || next == '_' || next == '+' || next == '-') {
        error("decimal integer tokens require a separator");
      }
      return result;
    }
    if (letter(c)) {
      result.kind = WORD;
      result.spelling += static_cast<char>(c);
      while (letter(look_character()) || digit(look_character())
             || look_character() == '_') {
        result.spelling += static_cast<char>(character());
      }
      return result;
    }
    error("unexpected character in reference input");
  }

  const Token& peek() {
    if (!have_token_) {
      token_ = lex();
      have_token_ = true;
    }
    return token_;
  }

  Token take() {
    Token result = peek();
    have_token_ = false;
    return result;
  }

  void expect(const Token_Kind kind, const char* description) {
    if (peek().kind != kind) {
      error(std::string("expected ") + description);
    }
    take();
  }

  void keyword(const char* word) {
    if (peek().kind != WORD || peek().spelling != word) {
      error(std::string("expected '") + word + "'");
    }
    take();
  }

  void skip_comment() {
    // The opening '(' has been consumed without lexing its arbitrary body.
    std::size_t nesting = 1;
    while (nesting != 0) {
      const int c = character();
      if (c == std::char_traits<char>::eof()) {
        error("unterminated reference comment");
      }
      if (c == '(') {
        if (nesting == maximum_nesting) {
          error("unsupported reference comment nesting (maximum 256)");
        }
        ++nesting;
      }
      else if (c == ')') {
        --nesting;
      }
    }
  }

  mpz_class integer() {
    if (peek().kind != INTEGER) {
      error("expected an exact decimal integer");
    }
    std::string spelling = take().spelling;
    if (spelling[0] == '+') {
      spelling.erase(0, 1);
    }
    mpz_class result;
    if (result.set_str(spelling, 10) != 0) {
      error("invalid decimal integer");
    }
    return result;
  }

  mpq_class coefficient() {
    const mpz_class numerator = integer();
    mpz_class denominator = 1;
    if (peek().kind == SLASH) {
      take();
      denominator = integer();
      if (denominator == 0) {
        error("zero denominator in reference coefficient");
      }
    }
    mpq_class result(numerator, denominator);
    result.canonicalize();
    return result;
  }

  Affine affine(const std::size_t visible_parameters) {
    if (visible_parameters == std::numeric_limits<std::size_t>::max()) {
      error("unsupported reference parameter count");
    }
    const std::size_t expected = visible_parameters + 1;
    expect(VECTOR_OPEN, "an affine vector '#['");
    Affine result;
    while (peek().kind != VECTOR_CLOSE) {
      if (result.coefficients.size() == expected) {
        error("too many coefficients in reference vector (expected "
              + std::to_string(expected) + ")");
      }
      result.coefficients.push_back(coefficient());
    }
    take();
    if (result.coefficients.size() != expected) {
      error("wrong reference vector arity (expected "
            + std::to_string(expected) + ", found "
            + std::to_string(result.coefficients.size()) + ")");
    }
    return result;
  }

  Definition definition(const std::size_t visible_parameters) {
    Definition result;
    const mpz_class rank = integer();
    const mpz_class expected_rank(std::to_string(visible_parameters), 10);
    if (rank != expected_rank) {
      error("newparm rank must equal the number of visible parameters ("
            + std::to_string(visible_parameters) + ")");
    }
    result.rank = visible_parameters;
    expect(OPEN, "'(div' in a newparm definition");
    keyword("div");
    result.numerator = affine(visible_parameters);
    result.denominator = integer();
    if (result.denominator == 0) {
      error("zero denominator in newparm definition");
    }
    if (result.denominator < 0) {
      result.denominator = -result.denominator;
      for (auto& value : result.numerator.coefficients) {
        value = -value;
      }
    }
    expect(CLOSE, "')' after a newparm division");
    expect(CLOSE, "')' after a newparm definition");
    return result;
  }

  std::unique_ptr<Node> group(std::size_t visible_parameters,
                              const std::size_t depth) {
    if (depth >= maximum_nesting) {
      error("unsupported reference tree nesting (maximum 256)");
    }
    std::vector<Definition> definitions;
    while (true) {
      expect(OPEN, "a reference quast or newparm definition");
      if (peek().kind == WORD && peek().spelling == "newparm") {
        take();
        definitions.push_back(definition(visible_parameters));
        if (visible_parameters
            == std::numeric_limits<std::size_t>::max() - 1) {
          error("unsupported reference parameter count");
        }
        ++visible_parameters;
        continue;
      }
      auto result = quast(visible_parameters, depth);
      result->definitions = std::move(definitions);
      return result;
    }
  }

  std::unique_ptr<Node> quast(const std::size_t visible_parameters,
                              const std::size_t depth) {
    auto result = std::make_unique<Node>();
    if (peek().kind == CLOSE) {
      take();
      return result;
    }
    if (peek().kind != WORD) {
      error("expected 'if', 'list', or an infeasible quast '()'");
    }
    const std::string word = take().spelling;
    if (word == "list") {
      result->kind = Node::SOLUTION;
      while (peek().kind != CLOSE) {
        if (result->values.size() == variables_) {
          error("too many solution values in reference (expected "
                + std::to_string(variables_) + ")");
        }
        result->values.push_back(affine(visible_parameters));
      }
      take();
      if (result->values.size() != variables_) {
        error("wrong number of reference solution values (expected "
              + std::to_string(variables_) + ", found "
              + std::to_string(result->values.size()) + ")");
      }
      return result;
    }
    if (word == "if") {
      result->kind = Node::DECISION;
      result->condition = affine(visible_parameters);
      result->true_child = group(visible_parameters, depth + 1);
      result->false_child = group(visible_parameters, depth + 1);
      expect(CLOSE, "')' after both reference decision branches");
      return result;
    }
    error("unknown reference quast keyword '" + word + "'");
  }
};

} // namespace

Reference
parse_reference(std::istream& input, const std::size_t variables,
                const std::size_t parameters) {
  Reference_Parser parser(input, variables, parameters);
  return parser.parse();
}

} // namespace PPL_PIPS_Check
