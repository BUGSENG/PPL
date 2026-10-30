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
# These recovered families must not disappear before driver generation,
# for example because a template key is misspelled or overwritten.
/^all_class_dependent_predicates\(/ { in_api_list = 1 }
in_api_list && match($0, /ppl_[[:alnum:]_]+/) {
  name = substr($0, RSTART, RLENGTH)
  if (name ~ /_BHZ03_.*_widening_assign$/)
    required[name "_2_test"] = 1
  if (name ~ /_generalized_affine_(image|preimage)_lhs_rhs$/)
    required[name "_4_test"] = 1
}
in_api_list && /^[[:space:]]*\)\./ { in_api_list = 0 }
END {
  for (name in required)
    if (!(name in called)) {
      print "Selected Prolog predicate has no scheduled test: " name
      bad = 1
    }
  for (name in called)
    if (!(name in defined)) {
      print "Generated Prolog test has no body: " name
      bad = 1
    }
  exit bad
}
