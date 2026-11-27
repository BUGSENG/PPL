#!/bin/sh
# Helpers for the serial and worker output protocols.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL), distributed under
# the GNU Affero General Public License, version 3 only. There is NO WARRANTY.
# See COPYING for the license terms.

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
: "${FGREP:=$GREP -F}"
export GREP FGREP

lpsol_init () {
  solver=./ppl_lpsol
  test -x "$solver" || solver=./ppl_lpsol.exe
  "$solver" -h >"$workdir/help" 2>"$workdir/help.error" || return 1
  lpsol_worker=no
  if $FGREP 'output files in directory' "$workdir/help" >/dev/null; then
    lpsol_worker=yes
  fi
}

# The last argument is the input file. Only the output protocol is adapted;
# options, exit status, numerical results and diagnostics are preserved.
lpsol_run () {
  lpsol_result=$1
  shift
  if test "$lpsol_worker" = no; then
    rm -f "$lpsol_result" || return 1
    "$solver" -o "$lpsol_result" "$@"
    return $?
  fi
  for lpsol_input do :; done
  lpsol_name=${lpsol_input##*/}
  lpsol_directory="$workdir/worker output"
  mkdir -p "$lpsol_directory" || return 1
  lpsol_raw="$lpsol_directory/$lpsol_name.out"
  rm -f "$lpsol_raw" "$lpsol_result" || return 1
  "$solver" -o "$lpsol_directory" "$@"
  lpsol_status=$?
  if test -f "$lpsol_raw"; then
    # Worker status messages identify their input. Require the exact input
    # name before translating the message to the serial transcript format.
    LPSOL_INPUT="$lpsol_input" awk '
      BEGIN { input = ENVIRON["LPSOL_INPUT"] }
      { line = $0; sub(/\r$/, "", line)
        split("Feasible Unfeasible Unbounded", states, " ")
        for (i = 1; i <= 3; ++i)
          if (line == states[i] " problem " input ".") {
            print states[i] " problem."
            next
          }
        print $0
      }
    ' "$lpsol_raw" >"$lpsol_result" || return 1
  elif test "$lpsol_status" = 0; then
    echo "Missing worker output: $lpsol_raw" >&2
    return 1
  fi
  return "$lpsol_status"
}
