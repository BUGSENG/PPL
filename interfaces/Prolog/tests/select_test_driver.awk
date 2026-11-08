# Select the legacy test fixtures supported by the configured interfaces.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.

function error(message) {
  print FILENAME ":" FNR ": " message > "/dev/stderr"
  failed = 1
  exit 1
}
BEGIN {
  if (polyhedron != "yes" && polyhedron != "no")
    error("polyhedron must be yes or no")
  if (coefficient_kind == "") coefficient_kind = "unbounded"
  if (coefficient_kind != "unbounded" && coefficient_kind != "checked" \
      && coefficient_kind != "native")
    error("coefficient_kind must be unbounded, checked or native")
  keep = 1
}
/^legacy_polyhedron_interface\(yes\)\. % PPL_TEST_CAPABILITIES$/ {
  print "legacy_polyhedron_interface(" polyhedron ")."
  next
}
/^test_coefficient_kind\(unbounded\)\. % PPL_TEST_COEFFICIENT_KIND$/ {
  print "test_coefficient_kind(" coefficient_kind ")."
  next
}
/^% PPL_BEGIN_POLYHEDRON$/ {
  if (inside) error("nested Polyhedron section")
  inside = 1
  keep = polyhedron == "yes"
  next
}
/^% PPL_END_POLYHEDRON$/ {
  if (!inside) error("unmatched Polyhedron section end")
  inside = 0
  keep = 1
  next
}
/^% PPL_NO_POLYHEDRON:/ {
  if (polyhedron == "no") {
    sub(/^% PPL_NO_POLYHEDRON:/, "")
    print
  }
  next
}
keep { print }
END {
  if (inside && !failed) error("unterminated Polyhedron section")
}
