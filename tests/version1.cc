/* Test the library version and banner metadata.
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
#include <sstream>
#include <string>

namespace {

/*! @verifies PPL-SPEC-001578 */
bool
version_components_match_public_header() {
  return version_major() == PPL_VERSION_MAJOR &&
         version_minor() == PPL_VERSION_MINOR &&
         version_revision() == PPL_VERSION_REVISION &&
         version_beta() == PPL_VERSION_BETA;
}

/*! @verifies PPL-SPEC-001578 */
bool
version_string_matches_documented_components() {
  // version.hh specifies M.m[.r][preb], omitting zero revision/beta fields.
  std::ostringstream expected;
  expected << PPL_VERSION_MAJOR << '.' << PPL_VERSION_MINOR;
  if (PPL_VERSION_REVISION != 0) {
    expected << '.' << PPL_VERSION_REVISION;
  }
  if (PPL_VERSION_BETA != 0) {
    expected << "pre" << PPL_VERSION_BETA;
  }
  const char* const actual = Parma_Polyhedra_Library::version();
  return actual != nullptr && expected.str() == actual &&
         expected.str() == PPL_VERSION;
}

/*! @verifies PPL-SPEC-001578 */
bool
banner_identifies_the_library_version() {
  const char* const actual = banner();
  if (actual == nullptr) {
    return false;
  }
  const std::string text(actual);
  // Compiler details describe the library build and can differ from this
  // client.
  return !text.empty() && text.find(PPL_VERSION) != std::string::npos &&
         text.find("Parma Polyhedra Library") != std::string::npos;
}

/*! @verifies PPL-SPEC-001578 */
bool
metadata_storage_survives_queries_and_library_use() {
  const char* const v = Parma_Polyhedra_Library::version();
  const char* const b = banner();
  const std::string saved_version(v), saved_banner(b);
  for (unsigned i = 0; i != 3; ++i) {
    C_Polyhedron value(2);
    value.add_constraint(Variable(0) + Variable(1) >= Coefficient(i));
    if (!value.OK() || Parma_Polyhedra_Library::version() != v ||
        banner() != b || saved_version != v || saved_banner != b) {
      return false;
    }
  }
  return saved_banner.find("free software") != std::string::npos &&
         saved_banner.find("NO warranty") != std::string::npos &&
         saved_banner.find("Compiled by") != std::string::npos &&
         saved_banner.find("Report bugs") != std::string::npos;
}

} // namespace

BEGIN_MAIN
DO_TEST(version_components_match_public_header);
DO_TEST(version_string_matches_documented_components);
DO_TEST(banner_identifies_the_library_version);
DO_TEST(metadata_storage_survives_queries_and_library_use);
END_MAIN
