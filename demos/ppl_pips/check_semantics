#!/bin/sh
#/** @file
# @verifies PPL-SPEC-001706 Checks symbolic semantics and unsuccessful-run output isolation.
# */
# Check exact reference semantics and unsuccessful-run output isolation.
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

set -eu
LC_ALL=C
export LC_ALL
: "${PPL_PIPS:?PIP executable is required}"
: "${PPL_PIPS_ISL:?Verifier capability is required}"
case $PPL_PIPS_ISL in yes|no) ;; *) exit 1 ;; esac

fixtures="$PPL_PIPS_SRCDIR/regressions/check"
workdir=$(pwd)/"check pips semantics.$$"
(umask 077 && mkdir "$workdir") || exit 1
producer_pid=
guard_pid=
writer_pid=
cleanup () {
  if test -n "$producer_pid"; then
    kill -KILL "$producer_pid" 2>/dev/null || :
    wait "$producer_pid" 2>/dev/null || :
  fi
  if test -n "$writer_pid"; then
    kill -KILL "$writer_pid" 2>/dev/null || :
    wait "$writer_pid" 2>/dev/null || :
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
    # Complete the handshake before launching a possibly immediate producer.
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
  "$PPL_PIPS" "$@" >"$workdir/stdout" 2>"$workdir/stderr" &
  producer_pid=$!
  printf '%s\n' "$producer_pid" >"$workdir/producer pid"
  if wait "$producer_pid"; then status=0; else status=$?; fi
  producer_pid=
  kill -TERM "$guard_pid" 2>/dev/null || :
  wait "$guard_pid" 2>/dev/null || :
  guard_pid=
  if test -e "$workdir/wall timeout"; then
    echo "Semantic regression exceeded its wall-time guard: $*" >&2
    exit 1
  fi
}
require_status () {
  if test "$status" -ne "$1"; then
    cat "$workdir/stderr" >&2
    echo "$case_name: expected exit $1, got $status." >&2
    exit 1
  fi
}
printf 'Existing output must survive an unsuccessful check.\n' >"$workdir/seed"
check () {
  expected=$1
  case_name=$2
  reference=$3
  problem=$4
  shift 4
  cp "$workdir/seed" "$workdir/output"
  run -P -c "$reference" -o "$workdir/output" "$@" "$problem"
  require_status "$expected"
  test ! -s "$workdir/stdout"
  cp "$workdir/stderr" "$workdir/check diagnostics"
  if test "$expected" -ne 0; then
    cmp "$workdir/seed" "$workdir/output"
    test -s "$workdir/stderr"
  else
    # A checked run writes exactly the same solution as ordinary solving.
    cp "$workdir/output" "$workdir/checked output"
    run -P "$problem"
    require_status 0
    cat "$workdir/seed" "$workdir/stdout" >"$workdir/expected output"
    cmp "$workdir/expected output" "$workdir/checked output"
  fi
}

case_name=help
run -h
require_status 0
cp "$workdir/stdout" "$workdir/help"
long_options=yes
if $GREP 'does not support long options' "$workdir/help" >/dev/null; then
  long_options=no
fi
# Select checking-mode errors even when getopt encounters the bad option first.
case_name=invalid-option-before-check
cp "$workdir/seed" "$workdir/output"
run -z -P -c "$fixtures/identity.ll" -o "$workdir/output" "$fixtures/identity.pip"
require_status 2
test ! -s "$workdir/stdout"
test -s "$workdir/stderr"
cmp "$workdir/seed" "$workdir/output"
check 2 invalid-option-after-check "$fixtures/identity.ll" "$fixtures/identity.pip" -z
# Informational options cannot turn a requested proof into a successful exit.
for informational in -h -V; do
  case_name="informational-option-before-check $informational"
  cp "$workdir/seed" "$workdir/output"
  run "$informational" -P -c "$fixtures/identity.ll" -o "$workdir/output" \
      "$fixtures/identity.pip"
  require_status 2
  test ! -s "$workdir/stdout"
  test -s "$workdir/stderr"
  cmp "$workdir/seed" "$workdir/output"
  check 2 "informational-option-after-check $informational" \
      "$fixtures/identity.ll" "$fixtures/identity.pip" "$informational"
done
# An option argument that resembles --check does not activate checking mode.
case_name=check-looking-output-name
run -o "--check=$workdir/no directory/output" -P "$fixtures/identity.pip"
require_status 1
test ! -s "$workdir/stdout"
test -s "$workdir/stderr"
if test "$PPL_PIPS_ISL" = no; then
  if $GREP -e '--check' "$workdir/help" >/dev/null; then
    echo 'Help advertises a verifier unavailable in this build.' >&2
    exit 1
  fi
  check 2 unavailable "$fixtures/identity.ll" "$fixtures/identity.pip"
  $GREP -i unavailable "$workdir/check diagnostics" >/dev/null
  case_name=unavailable-output-creation
  run -P -c "$fixtures/identity.ll" -o "$workdir/no output" \
      "$fixtures/identity.pip"
  require_status 2
  test ! -s "$workdir/stdout"
  test ! -e "$workdir/no output"
  if test "$long_options" = yes; then
    case_name=unavailable-long-option
    run -P --check="$fixtures/identity.ll" "$fixtures/identity.pip"
    require_status 2
    test ! -s "$workdir/stdout"
    test -s "$workdir/stderr"
  fi
  echo 'Unavailable verifier is rejected without modifying solution output.'
  exit 0
fi
if ! $GREP -e '--check' "$workdir/help" >/dev/null; then
  echo 'Help omits the enabled exact verifier.' >&2
  exit 1
fi

check 0 identity "$fixtures/identity.ll" "$fixtures/identity.pip"
check 0 different-tree "$fixtures/identity-split.ll" "$fixtures/identity.pip"
check 0 bounded-domain "$fixtures/bounded.ll" "$fixtures/bounded.pip"
check 0 multiple-guards "$fixtures/max-bounded.ll" "$fixtures/max-bounded.pip"
check 0 ordered-lexmin "$fixtures/lex.ll" "$fixtures/lex.pip"
check 0 exact-context "$fixtures/context.ll" "$fixtures/context.pip"
check 0 floor "$fixtures/floor.ll" "$fixtures/floor.pip"
check 0 signed-nested-locals "$fixtures/floor-signed.ll" "$fixtures/floor.pip"
check 0 negative-divisor "$fixtures/floor-negative-divisor.ll" "$fixtures/floor.pip"
check 0 reordered-locals "$fixtures/floor-reordered.ll" "$fixtures/floor.pip"
# The compact dependency chain has Fibonacci-shaped reuse, but every local
# is zero. Exporting it by recursively inlining expressions grows exponentially.
awk 'BEGIN {
  print "((A compact shared local-expression chain.)"
  for (i = 0; i < 64; ++i) {
    printf "(newparm %d (div #[", i + 1
    for (j = 0; j <= i; ++j)
      printf "%d ", ((i >= 2 && (j == i || j == i - 1)) ? 1 : 0)
    print "0] 1))"
  }
  printf "(list #[1 "
  for (j = 1; j <= 64; ++j) printf "%d ", (j == 64 ? 1 : 0)
  print "0]))"
}' >"$workdir/shared locals reference"
check 0 shared-local-chain "$workdir/shared locals reference" "$fixtures/identity.pip"
check 0 infeasible "$fixtures/bottom.ll" "$fixtures/infeasible.pip"
check 0 empty-tuple "$fixtures/zero-vars.ll" "$fixtures/zero-vars.pip"
check 0 empty-context "$fixtures/identity.ll" "$fixtures/empty-context.pip"
$GREP -i vacuous "$workdir/check diagnostics" >/dev/null
check 0 void-context "$fixtures/void.ll" "$fixtures/empty-context.pip"
$GREP -i vacuous "$workdir/check diagnostics" >/dev/null

# The two input formats place the constant and parameter columns differently.
case_name=native-input-order
run -p -c "$fixtures/identity.ll" "$fixtures/identity.dat"
require_status 0
cp "$workdir/stdout" "$workdir/native solution"
run -P "$fixtures/identity.pip"
require_status 0
cmp "$workdir/stdout" "$workdir/native solution"

check 1 missing-feasible-region "$fixtures/identity-gap.ll" "$fixtures/identity.pip"
for detail in 'p0=' 'PPL=' 'reference=' 'minimum='; do
  $FGREP "$detail" "$workdir/check diagnostics" >/dev/null
done
check 1 extra-feasible-region "$fixtures/identity.ll" "$fixtures/bounded.pip"
check 1 feasible-nonminimal "$fixtures/identity-nonminimal.ll" "$fixtures/identity.pip"
check 1 reversed-priority "$fixtures/lex-reversed.ll" "$fixtures/lex.pip"
check 1 missing-all-solutions "$fixtures/bottom.ll" "$fixtures/identity.pip"
check 1 fractional-not-an-empty-graph "$fixtures/fractional.ll" "$fixtures/infeasible.pip"
check 1 negative-not-an-empty-graph "$fixtures/negative.ll" "$fixtures/infeasible.pip"
check 1 bottom-is-not-empty-tuple "$fixtures/bottom.ll" "$fixtures/zero-vars.pip"
check 2 void-requires-empty-context "$fixtures/void.ll" "$fixtures/identity.pip"

# Failures must not create an output file either.
case_name=failed-output-creation
run -P -c "$fixtures/identity-nonminimal.ll" -o "$workdir/no output" \
    "$fixtures/identity.pip"
require_status 1
test ! -s "$workdir/stdout"
test ! -e "$workdir/no output"

check 2 missing-reference "$workdir/no reference" "$fixtures/identity.pip"
check 2 empty-reference-name '' "$fixtures/identity.pip"
check 2 big-parameter "$fixtures/identity.ll" "$fixtures/big.pip"
check 2 benchmark-scope "$fixtures/identity.ll" "$fixtures/identity.pip" -i 2
: >"$workdir/bad problem"
check 2 malformed-problem "$fixtures/identity.ll" "$workdir/bad problem"

# Each malformed reference tests a distinct part of the documented quast
# grammar, rather than treating arbitrary text as an executable expression.
for text in \
  '' \
  '(' \
  '((unfinished comment)' \
  '((comment) (list #[1]))' \
  '((comment) (list #[1 0 9]))' \
  '((comment) (list #[1 0] #[1 0]))' \
  '((comment) (list #[1+0]))' \
  '((comment) (list #[1-0]))' \
  '((comment) (list #[word 0]))' \
  '((comment) (list #[1/0 0]))' \
  '((comment) (newparm 2 (div #[1 0] 2)) (list #[0 1 0]))' \
  '((comment) (newparm -1 (div #[1 0] 2)) (list #[0 1 0]))' \
  '((comment) (newparm 1 (div #[1 0] 2)) (newparm 1 (div #[1 0 0] 2)) (list #[0 0 1 0]))' \
  '((comment) (if #[1 -1] (newparm 1 (div #[1 0] 2)) (list #[0 1 0]) (list #[0 1 0])))' \
  '((comment) (newparm0 1 (div #[1 0] 2)) (list #[0 1 0]))' \
  '((comment) (newparm 1 (div #[1 0] 0)) (list #[0 1 0]))' \
  '((comment) (if #[1 0] (list #[1 0])))' \
  '((comment) (list #[1 0])) trailing'; do
  printf '%s\n' "$text" >"$workdir/bad reference"
  check 2 malformed-reference "$workdir/bad reference" "$fixtures/identity.pip"
done
# Even a vacuous context cannot make a syntactically invalid reference valid.
check 2 malformed-vacuous "$workdir/bad reference" "$fixtures/empty-context.pip"

# Explicit parser scope limits must fail cleanly, including balanced input.
awk 'BEGIN {
  printf "(("
  for (i = 0; i < 300; ++i) printf "("
  printf "deep"
  for (i = 0; i < 300; ++i) printf ")"
  print ") (list #[1 0]))"
}' >"$workdir/deep reference"
check 2 deep-comment "$workdir/deep reference" "$fixtures/identity.pip"
awk 'BEGIN {
  printf "((deep tree) "
  for (i = 0; i < 300; ++i) printf "(if #[1 0] "
  printf "(list #[1 0])"
  for (i = 0; i < 300; ++i) printf " ())"
  print ")"
}' >"$workdir/deep reference"
check 2 deep-tree "$workdir/deep reference" "$fixtures/identity.pip"

# Keep the reference parser busy without allocating a huge reference file.
# The writer cannot finish or unblock its FIFO open before the checked reader
# starts; after CPU exhaustion, stop and reap it even if SIGPIPE already fired.
if $GREP '  -CSECS' "$workdir/help" >/dev/null; then
  mkfifo "$workdir/resource reference"
  (
    printf '(('
    while :; do printf 'The reference comment has not ended.\n'; done
  ) >"$workdir/resource reference" 2>/dev/null &
  writer_pid=$!
  cp "$workdir/seed" "$workdir/output"
  case_name=reference-parser-cpu-limit
  run -C1 -P -c "$workdir/resource reference" -o "$workdir/output" \
      "$fixtures/identity.pip"
  kill -KILL "$writer_pid" 2>/dev/null || :
  wait "$writer_pid" 2>/dev/null || :
  writer_pid=
  require_status 124
  test ! -s "$workdir/stdout"
  cmp "$workdir/seed" "$workdir/output"
  printf 'TIMEOUT\n' >"$workdir/expected timeout"
  cmp "$workdir/expected timeout" "$workdir/stderr"
fi

if test "$long_options" = yes; then
  case_name=long-option
  run -P --check="$fixtures/identity.ll" "$fixtures/identity.pip"
  require_status 0
  cp "$workdir/stdout" "$workdir/checked stdout"
  run -P "$fixtures/identity.pip"
  require_status 0
  cmp "$workdir/stdout" "$workdir/checked stdout"
fi
echo 'Exact solution semantics, malformed references and output isolation passed.'
