/* Configuration-token and flag handling for ppl-config.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   This file is part of the Parma Polyhedra Library (PPL).
   Distributed under the GNU Affero General Public License, version 3 only. */
#ifndef PPL_CONFIG_FLAGS_HH
#define PPL_CONFIG_FLAGS_HH

#include <algorithm>
#include <cctype>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace PPL_Config {

/*!
  @satisfies PPL-SPEC-001703
*/
inline std::string
expand(const std::string& input, const std::map<std::string, std::string>& dirs,
       std::vector<std::string> active = {}) {
  std::string result;
  for (std::size_t i = 0; i < input.size();) {
    if (input[i] != '$') { result += input[i++]; continue; }
    const auto begin = i++;
    const bool braced = i < input.size() && input[i] == '{';
    if (braced) ++i;
    const auto first = i;
    while (i < input.size()
           && (std::isalnum(static_cast<unsigned char>(input[i]))
               || input[i] == '_')) ++i;
    if (i == first || (braced && (i == input.size() || input[i] != '}'))) {
      result += input.substr(begin, i - begin);
      continue;
    }
    const auto name = input.substr(first, i - first);
    if (braced) ++i;
    const auto found = dirs.find(name);
    if (found == dirs.end()) { result += input.substr(begin, i - begin); continue; }
    if (std::find(active.begin(), active.end(), name) != active.end())
      throw std::runtime_error("cyclic installation-directory reference: " + name);
    active.push_back(name);
    result += expand(found->second, dirs, active);
    active.pop_back();
  }
  return result;
}

// Parse shell quoting, without performing variable or command evaluation.
/*!
  @satisfies PPL-SPEC-001703
*/
inline std::vector<std::string>
split_flags(const std::string& input) {
  std::vector<std::string> result;
  std::string word;
  char quote = 0;
  bool started = false;
  for (std::size_t i = 0; i < input.size(); ++i) {
    const char c = input[i];
    if (c == '\\' && quote != '\'') {
      if (i + 1 == input.size())
        throw std::runtime_error("trailing backslash in configured flags");
      const char next = input[i + 1];
      if (quote == '"' && next != '"' && next != '\\'
          && next != '$' && next != char(96) && next != '\n') {
        word += c;
      }
      else {
        ++i;
        if (next != '\n') { word += next; started = true; }
      }
    }
    else if (quote) {
      if (c == quote) quote = 0;
      else word += c;
    }
    else if (c == '\'' || c == '"') { quote = c; started = true; }
    else if (std::isspace(static_cast<unsigned char>(c))) {
      if (started) { result.push_back(word); word.clear(); started = false; }
    }
    else { word += c; started = true; }
  }
  if (quote) throw std::runtime_error("unterminated quote in configured flags");
  if (started) result.push_back(word);
  return result;
}

/*!
  @satisfies PPL-SPEC-001703
*/
inline std::string
shell_quote(const std::string& word) {
  if (!word.empty()
      && word.find_first_not_of(
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_@%+=:,./-")
        == std::string::npos) return word;
  std::string result = "'";
  for (char c : word) result += c == '\'' ? "'\\''" : std::string(1, c);
  return result + "'";
}

/*!
  @satisfies PPL-SPEC-001703
*/
inline std::string
join_flags(const std::vector<std::string>& words) {
  std::string result;
  for (const auto& word : words) {
    if (!result.empty()) result += ' ';
    result += shell_quote(word);
  }
  return result;
}

/*!
  @satisfies PPL-SPEC-001703
*/
inline std::vector<std::string>
expand_flags(const std::string& input,
             const std::map<std::string, std::string>& dirs) {
  auto words = split_flags(input);
  for (auto& word : words) word = expand(word, dirs);
  return words;
}

} // namespace PPL_Config
#endif
