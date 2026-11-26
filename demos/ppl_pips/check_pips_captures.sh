#!/bin/sh
#/** @file
# @verifies PPL-SPEC-001706 Compares captured trees with literal expected solutions.
# */
# Check real PIPS feasibility captures without external runtime dependencies.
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

fixtures="$PPL_PIPS_SRCDIR/regressions/pips"
workdir=$(pwd)/"check pips captures.$$"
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

# These are captured signed integer feasibility systems, lifted by x=u-v.
# The static vectors check the lifted lexicographic solution as well as
# feasibility; the original PIPS compiler has no lexicographic objective.
count=0
for stem in \
  choles-bound choles-infeasible maslov-integrality many-calls-signed \
  test8-equalities cholwolfe-duplicate choles-coupled jacobi-signed3 \
  jacobi-signed4 jacobi-infeasible4 many-calls-infeasible gewpp-equalities; do
  problem="$fixtures/$stem.dat"
  reference="$fixtures/$stem.ll"
  expected="$fixtures/$stem.expected"
  for file in "$problem" "$reference" "$expected"; do
    if test ! -s "$file"; then
      echo "Missing PIPS capture fixture: $file" >&2
      exit 1
    fi
  done
  for cut in -f -d -a; do
    for row in -F -M; do
      case_name="$stem $cut $row ordinary solve"
      run -p "$cut" "$row" "$problem"
      require_status 0
      require_output
      if test "$PPL_PIPS_ISL" = yes; then
        case_name="$stem $cut $row exact check"
        run -p "$cut" "$row" -c "$reference" "$problem"
        require_status 0
        require_output
        # Require the complete proof line, allowing optional CHECKER messages.
        if ! awk '
          $0 == "Exact solution check passed: PPL, reference and lexicographic minimum agree" { ++found }
          END { exit found != 1 }
        ' "$workdir/stderr"; then
          fail 'missing or repeated exact-check success diagnostic.'
        fi
      fi
    done
  done
  count=$((count + 1))
done

case_name='choles-bound deliberately wrong reference'
if test "$PPL_PIPS_ISL" = yes; then
  # Removing every solution is well formed but false for this captured system.
  printf '((Deliberately wrong infeasible reference.) ())\n' >"$workdir/wrong.ll"
  printf 'Existing output must survive a failed capture check.\n' >"$workdir/seed"
  cp "$workdir/seed" "$workdir/output"
  run -p -c "$workdir/wrong.ll" -o "$workdir/output" \
      "$fixtures/choles-bound.dat"
  require_status 1
  test ! -s "$workdir/stdout" || fail 'failed check produced a solution.'
  cmp "$workdir/seed" "$workdir/output" || fail 'failed check modified output.'
  if ! awk '
    /^Reference differs from the lexicographic minimum at parameters / { ++found }
    END { exit found != 1 }
  ' "$workdir/stderr"; then
    fail 'wrong captured reference did not report a semantic mismatch.'
  fi
else
  case_name='choles-bound unavailable exact verifier'
  run -p -c "$fixtures/choles-bound.ll" "$fixtures/choles-bound.dat"
  require_status 2
  test ! -s "$workdir/stdout" || fail 'unavailable check produced a solution.'
  if ! awk '/semantic checking is unavailable/ { found = 1 }
            END { exit !found }' "$workdir/stderr"; then
    fail 'missing verifier-unavailability diagnostic.'
  fi
fi
echo "Checked $count captured PIPS systems with all six solver strategies."
