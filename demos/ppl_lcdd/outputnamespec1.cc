/* A sort of clone of the cddlib test program `lcdd'.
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


/*! @satisfies PPL-SPEC-001734 */
int ppl_lcdd_program_main(int argc, char* argv[]);
#define main ppl_lcdd_program_main
#include "ppl_lcdd.cc"
#undef main

/*! @verifies PPL-SPEC-001657 */
bool
native_output_names() {
  const std::string long_name(200, 'n');
  for (const char* directory : {static_cast<const char*>(nullptr), "", ".",
                                "results", "results/", "with spaces/"}) {
    for (const std::string& input : {std::string("input.ine"),
         std::string("subdir/input.ine"), std::string("subdir/"),
         std::string(""), long_name, std::string("left\\right.ine")}) {
      std::filesystem::path expected = directory && *directory
        ? std::filesystem::path(directory) : std::filesystem::path(".");
      auto basename = std::filesystem::path(input).filename();
      basename += ".out";
      expected /= basename;
      if (build_output_name(directory, input.c_str()) != expected.string()) {
        return false;
      }
    }
  }
  if constexpr (std::filesystem::path::preferred_separator == '/') {
    return build_output_name(nullptr, "left\\right.ine")
             == "./left\\right.ine.out"
      && build_output_name("", "right.ine") == "./right.ine.out"
      && build_output_name("out", "left\\right.ine")
             != build_output_name("out", "right.ine");
  }
  return true;
}

int
main() {
  return native_output_names() ? 0 : 1;
}
