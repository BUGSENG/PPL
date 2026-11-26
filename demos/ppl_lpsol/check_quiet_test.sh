#!/bin/sh
# Regression tests for quiet MPS reading and solving.
# Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
# The PPL is free software; you can redistribute it and/or modify it under
# the terms of the GNU Affero General Public License as published by the Free
# Software Foundation; version 3 of the License only. The PPL is distributed WITHOUT ANY WARRANTY; without
# even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
# PURPOSE. See the GNU Affero General Public License for more details.
# You should have received a copy of the GNU Affero General Public License along
# with the PPL; see the file COPYING. If not, see <https://www.gnu.org/licenses/>.

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
: "${FGREP:=$GREP -F}"
export GREP FGREP

workdir=check-quiet-test.$$
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
LC_ALL=C
export LC_ALL
. "${srcdir:-.}/lpsol_test_functions.sh"
lpsol_init || exit 1

cat >"$workdir/bounded.mps" <<'EOF'
NAME QUIET
ROWS
 N COST
 L UPPER
COLUMNS
 X COST 1 UPPER 1
RHS
 RHS1 UPPER 1
ENDATA
EOF

for mode in batch incremental; do
  for check in plain checked; do
    set --
    if test "$mode" = incremental; then set -- "$@" -i; fi
    if test "$check" = checked; then set -- "$@" -c0; fi
    for operation in -M -m -n; do
      if ! lpsol_run "$workdir/result" -s -r -v0 "$@" "$operation" \
           "$workdir/bounded.mps" \
           >"$workdir/stdout" 2>"$workdir/stderr"; then
        echo "$mode $check $operation: quiet solver failed" >&2
        cat "$workdir/stderr" >&2
        exit 1
      fi
      for stream in stdout stderr result; do
        if test -s "$workdir/$stream"; then
          echo "$mode $check $operation: unexpected quiet $stream" >&2
          cat "$workdir/$stream" >&2
          exit 1
        fi
      done
    done
  done
done

# Quiet mode must still identify unreadable input and return failure.
echo 'not an MPS file' >"$workdir/malformed.mps"
for input in malformed missing; do
  if lpsol_run "$workdir/result" -s -r -v0 "$workdir/$input.mps" \
       >"$workdir/stdout" 2>"$workdir/stderr"; then
    echo "$input: quiet solver unexpectedly succeeded" >&2
    exit 1
  fi
  if test -s "$workdir/stdout" \
       || ! $FGREP "cannot read MPS file" "$workdir/stderr" >/dev/null \
       || ! $FGREP "$workdir/$input.mps" "$workdir/stderr" >/dev/null; then
    echo "$input: missing quiet read-failure diagnostic" >&2
    cat "$workdir/stdout" "$workdir/stderr" >&2
    exit 1
  fi
done

# Ordinary verbosity must continue to report the result.
if ! lpsol_run "$workdir/result" -s -r -v2 "$workdir/bounded.mps" \
     >"$workdir/stdout" 2>"$workdir/stderr" \
     || ! $GREP '^Optimum value: ' "$workdir/result" >/dev/null; then
  echo 'ordinary verbosity: missing solver result' >&2
  cat "$workdir/stderr" >&2
  exit 1
fi

echo 'Quiet output and read-failure diagnostics passed (15 runs).'
