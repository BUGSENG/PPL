#!/bin/sh
#/** @file
# @verifies PPL-SPEC-001706 Checks captured PipLib-format examples and expected trees.
# */
# Check attributed upstream PIPLib models without a PIPLib runtime dependency.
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

set -eu
LC_ALL=C
export LC_ALL
: "${PPL_PIPS:?PIP executable is required}"
: "${PPL_PIPS_SRCDIR:?PIP source directory is required}"
: "${PPL_PIPS_ISL:?Verifier capability is required}"
case $PPL_PIPS_ISL in yes|no) ;; *) exit 1 ;; esac

case ${PPL_PIPS_COEFFICIENT-} in
  mpz) ;;
  *) echo 'PIPLib fixtures require MPZ coefficients.'; exit 77 ;;
esac

fixtures="$PPL_PIPS_SRCDIR/regressions/piplib"
workdir=$(pwd)/"check piplib examples.$$"
(umask 077 && mkdir "$workdir") || exit 1
producer_pid=
guard_pid=
cleanup () {
  if test -n "$producer_pid"; then
    kill -KILL "$producer_pid" 2>/dev/null || :
    wait "$producer_pid" 2>/dev/null || :
  fi
  if test -n "$guard_pid"; then
    kill -TERM "$guard_pid" 2>/dev/null || :
    wait "$guard_pid" 2>/dev/null || :
  fi
  rm -rf "$workdir"
}
trap cleanup 0
trap 'exit 1' 1 2 3 15
mkfifo "$workdir/guard ready"
run () {
  rm -f "$workdir/wall timeout" "$workdir/producer pid"
  (
    sleep 30 &
    sleeper=$!
    trap 'kill "$sleeper" 2>/dev/null || :; wait "$sleeper" 2>/dev/null || :; exit 0' 1 2 3 15
    # Handshake before starting a producer which may exit immediately.
    printf 'ready\n' >"$workdir/guard ready"
    wait "$sleeper"
    IFS= read -r watched_pid <"$workdir/producer pid"
    if kill -0 "$watched_pid" 2>/dev/null; then
      : >"$workdir/wall timeout"
      kill -KILL "$watched_pid" 2>/dev/null || :
    fi
  ) &
  guard_pid=$!
  IFS= read -r ready <"$workdir/guard ready"
  (
    # CHECKER follows configure/make's command-plus-arguments convention.
    # Disable pathname expansion while splitting its optional arguments.
    set -f
    set -- ${PPL_PIPS_CHECKER-} "$PPL_PIPS" "$@"
    exec "$@"
  ) >"$workdir/stdout" 2>"$workdir/stderr" &
  producer_pid=$!
  printf '%s\n' "$producer_pid" >"$workdir/producer pid"
  if wait "$producer_pid"; then status=0; else status=$?; fi
  producer_pid=
  kill -TERM "$guard_pid" 2>/dev/null || :
  wait "$guard_pid" 2>/dev/null || :
  guard_pid=
  if test -e "$workdir/wall timeout"; then
    echo "$case_name exceeded its wall-time guard." >&2
    exit 1
  fi
}
fail () {
  cat "$workdir/stderr" >&2
  echo "$case_name: $*" >&2
  exit 1
}
require_status () {
  test "$status" -eq "$1" || fail "expected exit $1, got $status."
}
require_output () {
  if ! cmp "$expected" "$workdir/stdout"; then
    fail 'solution differs from the independently validated fixture.'
  fi
}

count=0
exact_count=0
while IFS=' ' read -r stem mode; do
  case $mode in piplib) suffix=dat ;; polylib) suffix=pip ;; *) exit 1 ;; esac
  problem="$fixtures/$stem.$suffix"
  reference="$fixtures/$stem.ll"
  expected="$fixtures/$stem.expected"
  for file in "$problem" "$reference" "$expected"; do
    test -s "$file" || { echo "Missing PIPLib fixture: $file" >&2; exit 1; }
  done
  case_name="$stem ordinary solve"
  if test "$mode" = piplib; then run -p "$problem"; else run "$problem"; fi
  require_status 0
  require_output
  if test "$PPL_PIPS_ISL" = yes; then
    for cut in -f -d -a; do
      for row in -F -M; do
        case_name="$stem $cut $row exact check"
        if test "$mode" = piplib; then
          run -p "$cut" "$row" -c "$reference" "$problem"
        else
          run "$cut" "$row" -c "$reference" "$problem"
        fi
        require_status 0
        if ! awk '
          $0 == "Exact solution check passed: PPL, reference and lexicographic minimum agree" { ++found }
          END { exit found != 1 }
        ' "$workdir/stderr"; then
          fail 'missing or repeated exact-check success diagnostic.'
        fi
        exact_count=$((exact_count+1))
      done
    done
  fi
  count=$((count+1))
done <<'PIPLIB_CASES'
crescat piplib
discr piplib
equus piplib
test10i piplib
test11i piplib
test2i piplib
test4i piplib
test5i piplib
test6i piplib
test7i piplib
test8i piplib
test9i piplib
esced piplib
negative polylib
small polylib
sven polylib
PIPLIB_CASES
test "$count" -eq 16 || exit 1
echo "Checked $count attributed PIPLib fixtures and $exact_count exact strategy proofs."
