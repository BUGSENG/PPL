# Check the names emitted by the generated Prolog test driver and bodies.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# The PPL is free software under the GNU Affero General Public License, version 3 only. See COPYING for details.

# Test goals and zero-argument rule heads occupy separate generated lines.
# A dynamic declaration is not a body: an empty dynamic predicate fails,
# which the inverted test driver would report as success.
match($0, /\(ppl_[[:alnum:]_]+_test[[:space:]]*$/) {
  name = substr($0, RSTART + 1, RLENGTH - 1)
  sub(/[[:space:]]*$/, "", name)
  called[name] = 1
}
match($0, /^ppl_[[:alnum:]_]+_test[[:space:]]*(:-|\.)/) {
  name = substr($0, RSTART, RLENGTH)
  sub(/[[:space:]]*(:-|\.)$/, "", name)
  defined[name] = 1
}
END {
  for (name in called)
    if (!(name in defined)) {
      print "Generated Prolog test has no body: " name
      bad = 1
    }
  exit bad
}
