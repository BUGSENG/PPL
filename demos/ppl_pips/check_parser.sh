#!/bin/sh
#/** @file
# @verifies PPL-SPEC-001706 Checks both parsers and malformed input rejection.
# */
# Exercise PIP parsing and reject malformed inputs within a bounded time.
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
export GREP

set -eu
LC_ALL=C
export LC_ALL

workdir=$(pwd)/"check pips parser.$$"
(umask 077 && mkdir "$workdir") || exit 1
producer_pid=
guard_pid=
cleanup () {
  test -z "$producer_pid" || kill -KILL "$producer_pid" 2>/dev/null || :
  test -z "$guard_pid" || kill -TERM "$guard_pid" 2>/dev/null || :
  rm -rf "$workdir"
}
trap cleanup 0
trap 'exit 1' 1 2 3 15
# Print bounded evidence before the normal trap removes this private fixture.
report_file () {
  test -f "$2" || return 0
  printf '\nPIPS parser %s: %s bytes; first 65536 bytes follow\n' \
    "$1" "$(wc -c <"$2")" >&2
  dd if="$2" bs=4096 count=16 >&2 2>/dev/null || :
  printf '\n' >&2
}
report_failure () {
  report_file stdout "$workdir/stdout"
  report_file stderr "$workdir/stderr"
  test -z "$input_path" || report_file input "$input_path"
}
run () {
  printf 'PIPS parser start: %s executable=<%s> guard=10s\n' \
    "$(date -u '+%Y-%m-%dT%H:%M:%SZ')" "$PPL_PIPS" >&2
  argument_index=0
  input_path=
  for argument do
    printf 'PIPS parser argv[%s]=<%s>\n' "$argument_index" "$argument" >&2
    argument_index=$((argument_index + 1))
    input_path=$argument
  done
  rm -f "$workdir/timed out"
  "$PPL_PIPS" "$@" >"$workdir/stdout" 2>"$workdir/stderr" &
  producer_pid=$!
  printf 'PIPS parser producer PID=%s\n' "$producer_pid" >&2
  (
    sleep 10 &
    sleeper=$!
    trap 'kill "$sleeper" 2>/dev/null || :; exit 0' 1 2 3 15
    wait "$sleeper"
    if kill -0 "$producer_pid" 2>/dev/null; then
      : >"$workdir/timed out"
      kill -KILL "$producer_pid" 2>/dev/null || :
    fi
  ) &
  guard_pid=$!
  if wait "$producer_pid"; then status=0; else status=$?; fi
  producer_pid=
  kill -TERM "$guard_pid" 2>/dev/null || :
  wait "$guard_pid" 2>/dev/null || :
  guard_pid=
  printf 'PIPS parser finish: %s status=%s\n' \
    "$(date -u '+%Y-%m-%dT%H:%M:%SZ')" "$status" >&2
  if test -e "$workdir/timed out"; then
    echo "ppl_pips timed out: $*" >&2
    report_failure
    exit 1
  fi
}
valid () {
  run "$@"
  if test "$status" -ne 0 || test -s "$workdir/stderr"; then
    report_failure
    echo "Valid input failed (exit $status): $*" >&2
    exit 1
  fi
}
invalid () {
  run "$@"
  if test "$status" -ne 1 || test -s "$workdir/stdout" \
      || test ! -s "$workdir/stderr"; then
    report_failure
    echo "Malformed input was not rejected cleanly (exit $status): $*" >&2
    exit 1
  fi
}
# Different matrix row counts and row widths previously lost context entries.
for format in -P -p; do
  case $format in -P) suffix=pip ;; -p) suffix=dat ;; esac
  valid "$format" "$PPL_PIPS_SRCDIR/regressions/context.$suffix"
  cmp "$PPL_PIPS_SRCDIR/regressions/context.expected" "$workdir/stdout"
done
# A taller matrix previously indexed beyond the coefficient buffer.
cat >"$workdir/tall.pip" <<'EOF'
4 3
1 1 -5
1 -1 7
1 1 0
1 -1 10
-1
1 4
1 1 -1 0
EOF
cat >"$workdir/tall.dat" <<'EOF'
((Four context rows, one parameter.)
1 1 1 4 -1 1
(#[1 0 -1])
(#[1 -5] #[-1 7] #[1 0] #[-1 10])
)
EOF
valid -P "$workdir/tall.pip"
cp "$workdir/stdout" "$workdir/tall.expected"
valid -p "$workdir/tall.dat"
cmp "$workdir/tall.expected" "$workdir/stdout"
# Constant contexts still constrain a problem with no parameters.
cat >"$workdir/constant.pip" <<'EOF'
1 2
1 -1
-1
1 3
1 1 0
EOF
cat >"$workdir/constant.dat" <<'EOF'
((An inconsistent constant context.)
1 0 1 1 -1 1
(#[1 0])
(#[-1])
)
EOF
printf '_|_\n' >"$workdir/constant.expected"
valid -P "$workdir/constant.pip"
cmp "$workdir/constant.expected" "$workdir/stdout"
valid -p "$workdir/constant.dat"
cmp "$workdir/constant.expected" "$workdir/stdout"
# Missing files and EOF must fail, including empty/comment-only matrix input.
invalid -P "$workdir/no such file"
: >"$workdir/bad input"
invalid -P "$workdir/bad input"
invalid -p "$workdir/bad input"
printf '  # only a comment\n\n \t\r\n' >"$workdir/bad input"
invalid -P "$workdir/bad input"
# Matrix headers, row widths, row kinds, coefficients and big-parameter bounds.
for text in \
  '0' \
  '-1 2' \
  '0 1' \
  '0 999999999999999999999999999999' \
  '18446744073709551615 3' \
  '0 2|-1|1 1' \
  '0 3|-1|1 2|1 0' \
  '0 2|-1|1 3' \
  '0 2|-1|1 3|2 1 0' \
  '0 2|-1|1 3|1 bad 0' \
  '0 2|-1|1 3|1 1' \
  '0 2|-1|1 3|1 1 0 9' \
  '1 3|1 1|-1|1 4|1 1 0 0' \
  '0 3|0|1 4|1 1 0 0' \
  '0 3|2|1 4|1 1 0 0' \
  '0 2|-1|1 3|1 1 0|Maximize'; do
  printf '%s\n' "$text" | tr '|' '\n' >"$workdir/bad input"
  invalid -P "$workdir/bad input"
done
# Native headers, truncated vectors/sections, wrong arity and trailing data.
for text in \
  '(' \
  '((unfinished comment)' \
  '((test) 1 0' \
  '((test) -1 0 0 0 -1 1 () ())' \
  '((test) 999999999999999999999999 0 0 0 -1 1 () ())' \
  '((test) 1 0 18446744073709551615 0 -1 1 () ())' \
  '((test) 1 0 1 0 -1 0 (#[1 0]) ())' \
  '((test) 1 0 1 0 0 1 (#[1 0]) ())' \
  '((test) 1 1 1 0 1 1 (#[1 0 0]) ())' \
  '((test) 1 1 1 0 3 1 (#[1 0 0]) ())' \
  '((test) 1 0 1 0 -1 1 () ())' \
  '((test) 1 0 1 0 -1 1 (#[1 0) ())' \
  '((test) 1 0 1 0 -1 1 (#[1 bad]) ())' \
  '((test) 1 0 1 0 -1 1 (#[1]) ())' \
  '((test) 1 0 1 0 -1 1 (#[1 0 9]) ())' \
  '((test) 1 0 1 0 -1 1 (#[1 0]) (' \
  '((test) 1 0 1 0 -1 1 (#[1 0]) ()' \
  '((test) 1 0 1 0 -1 1 (#[1 0]) ()) extra'; do
  printf '%s\n' "$text" >"$workdir/bad input"
  invalid -p "$workdir/bad input"
done
# Reject dimensions above the limit when no matrix row lists them.
printf '0 2\n-1\n0 65539\n' >"$workdir/bad input"
invalid -P "$workdir/bad input"
printf '((test) 65536 1 0 0 -1 1 () ())\n' >"$workdir/bad input"
invalid -p "$workdir/bad input"
printf '0 4\n-1\n0 7\n' >"$workdir/small.pip"
valid -P "$workdir/small.pip"
printf '((test) 3 2 0 0 -1 1 () ())\n' >"$workdir/small.dat"
valid -p "$workdir/small.dat"
# Coefficients are decimal integers in every coefficient configuration:
# fractions, exponents and other radices are invalid, not rounded.
for coefficient in 1/2 1.5 1e1 0x2 '2^^11' inf nan; do
  printf '0 3\n-1\n1 3\n1 1 %s\n' "$coefficient" >"$workdir/bad input"
  invalid -P "$workdir/bad input"
  printf '((test) 1 0 1 0 -1 1 (#[ 1 %s ]) ())\n' "$coefficient" \
    >"$workdir/bad input"
  invalid -p "$workdir/bad input"
done
# Semantic-check availability and reference errors have their own tests.
if "$PPL_PIPS" --help >"$workdir/help" 2>&1 \
    && ! $GREP 'does not support long options' "$workdir/help" >/dev/null; then
  invalid --unknown-option
fi
echo 'PIP contexts, malformed inputs and unsupported options passed.'
