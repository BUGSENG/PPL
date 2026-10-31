#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
set -eu
# Duplicate definitions discard earlier bodies; misspelled schemas emit nothing.
awk '
  FILENAME == ARGV[1] && /^m4_define\(`/ {
    name = $0
    sub(/^m4_define\(`/, "", name)
    sub(/\047.*/, "", name)
    if (name !~ /^ppl_/) next
    if (name !~ /_code$/) {
      print FILENAME ":" FNR ": invalid test schema: " name >"/dev/stderr"
      failed = 1
    }
    if (++seen[name] > 1) {
      print FILENAME ":" FNR ": duplicate test schema: " name >"/dev/stderr"
      failed = 1
    }
  }
  FILENAME != ARGV[1] && /^`?ppl_[^ \t,]*\/[0-9]+/ {
    name = $0
    sub(/\/.*/, "", name)
    sub(/^`/, "", name)
    expected[name "_code"] = 1
  }
  END {
    if (ARGC > 2) {
      for (name in seen) if (!(name in expected)) {
        print "unrecognized test schema: " name >"/dev/stderr"
        failed = 1
      }
      for (name in expected) if (!(name in seen)) {
        print "missing test schema: " name >"/dev/stderr"
        failed = 1
      }
    }
    exit failed
  }
' "$@"
