# Check the names emitted by the generated Prolog test driver and bodies.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# The PPL is free software under the GNU Affero General Public License, version 3 only. See COPYING for details.

# Test goals and zero-argument rule heads occupy separate generated lines.
# A dynamic declaration is not a body: an empty dynamic predicate fails,
# which the inverted test driver would report as success.
FNR == 1 { generated_file = FILENAME }
/^___BEGIN_OF_FILE___ / { generated_file = $2 }

# Topology-specific tests share these two-clause comparison predicates.
# Check each generated file independently, both before and after splitting
# the generator output into files.
match($0, /ppl_[[:alnum:]_]+_individually_and_compare_with_batch/) {
  helper = substr($0, RSTART, RLENGTH)
  key = generated_file SUBSEP helper
  helpers[key] = helper
  helper_files[key] = generated_file
  if ($0 ~ /^:- discontiguous\(ppl_[[:alnum:]_]+_individually_and_compare_with_batch\/3\)\./)
    helper_declarations[key]++
  if ($0 ~ /^ppl_[[:alnum:]_]+_individually_and_compare_with_batch\(/)
    helper_clauses[key]++
}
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
  for (key in helpers)
    if (helper_declarations[key] != 1 || helper_clauses[key] != 2) {
      print "Generated Prolog comparison helper needs one declaration and two clauses: " \
        helpers[key] " in " helper_files[key]
      bad = 1
    }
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
