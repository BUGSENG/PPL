/* Configuration flag expansion regressions.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   This file is part of the Parma Polyhedra Library (PPL).
   Distributed under the GNU Affero General Public License, version 3 only. */
#include "ppl-config-flags.hh"
#include <iostream>

/*!
  @verifies PPL-SPEC-001703
*/
int main() {
  using namespace PPL_Config;
  const std::map<std::string, std::string> dirs = {
    {"prefix", "/relocated path/a'b\"c"},
    {"exec_prefix", "${prefix}/target"},
    {"libdir", "${exec_prefix}/lib"},
    {"includedir", "${prefix}/include"}
  };
  const auto words = expand_flags(
    "-O2 -I'${includedir}/extra headers' "
    "\"-Wl,-rpath,${libdir}\" -DVALUE=\\\"quoted\\\" '$ORIGIN' ''", dirs);
  const std::vector<std::string> expected = {
    "-O2", "-I/relocated path/a'b\"c/include/extra headers",
    "-Wl,-rpath,/relocated path/a'b\"c/target/lib",
    "-DVALUE=\"quoted\"", "$ORIGIN", ""
  };
  if (words != expected || split_flags(join_flags(words)) != expected) return 1;
  if (expand("$prefix_suffix ${unknown} $(command)", dirs)
      != "$prefix_suffix ${unknown} $(command)") return 1;
  if (expand("$libdir", dirs) != "/relocated path/a'b\"c/target/lib") return 1;
  if (split_flags("one\\\n two") != std::vector<std::string>({"one", "two"}))
    return 1;
  if (split_flags("\\\n two") != std::vector<std::string>({"two"})) return 1;
  for (const auto& malformed : {"'unclosed", "trailing\\"}) {
    try { split_flags(malformed); return 1; }
    catch (const std::runtime_error&) {}
  }
  try {
    expand("${prefix}", {{"prefix", "${exec_prefix}"},
                              {"exec_prefix", "${prefix}"}});
    return 1;
  }
  catch (const std::runtime_error&) {}
  std::cout << "ppl-config flag regressions passed\n";
}
