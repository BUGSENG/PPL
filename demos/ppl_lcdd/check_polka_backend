#!/bin/sh
# Check standalone Polka conversion against independently specified answers.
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
: "${PPL_LCDD_POLKA:?Standalone Polka comparison executable is required}"
: "${PPL_LCDD_POLKA_LIMITS:?Small-capacity Polka test executable is required}"

testdir=$(pwd)
workdir="$testdir/check polka backend.$$"
(umask 077 && mkdir "$workdir") || exit 1
feed_pid=
conversion_pid=
guard_pid=
cleanup () {
  if test -n "$conversion_pid"; then
    kill -KILL "$conversion_pid" 2>/dev/null || :
    wait "$conversion_pid" 2>/dev/null || :
  fi
  if test -n "$feed_pid"; then
    kill -KILL "$feed_pid" 2>/dev/null || :
    wait "$feed_pid" 2>/dev/null || :
  fi
  if test -n "$guard_pid"; then
    kill -TERM "$guard_pid" 2>/dev/null || :
    wait "$guard_pid" 2>/dev/null || :
  fi
  cd "$testdir" && rm -rf "$workdir"
}
trap cleanup 0
trap 'exit 1' 1 2 3 15

# Ignore row order, equality/line signs and true constant constraints.
# Polka retains the homogeneous positivity constraint as a true constant
# H row.  False constant constraints identify the empty polyhedron.
# No floating-point arithmetic or conversion round trip is an oracle here.
canonicalize () {
  awk '
    function negate(s) {
      if (s == "0") return s
      return substr(s, 1, 1) == "-" ? substr(s, 2) : "-" s
    }
    /^[HV]-representation$/ {
      if (representation != "" || state != 0) exit 1
      representation = $1; next
    }
    $1 == "linearity" {
      if (state != 0 || NF != $2 + 2) exit 1
      for (i = 3; i <= NF; ++i) {
        if ($i !~ /^[0-9]+$/ || $i == 0 || ($i in linear)) exit 1
        linear[$i] = 1
      }
      next
    }
    $1 == "begin" {
      if (representation == "" || state != 0) exit 1
      state = 1; next
    }
    state == 1 {
      if (NF != 3 || $1 !~ /^[0-9]+$/ || $2 !~ /^[0-9]+$/ ||
          $2 == 0 || ($3 != "integer" && $3 != "rational")) exit 1
      rows = $1; columns = $2
      for (i in linear) if (i > rows) exit 1
      state = 2; next
    }
    state == 2 && $1 == "end" {
      if (NF != 1 || row != rows) exit 1
      state = 3; next
    }
    state == 2 {
      if (NF != columns || ++row > rows) exit 1
      for (i = 1; i <= NF; ++i)
        if ($i !~ /^-?[0-9]+(\/[1-9][0-9]*)?$/) exit 1
      is_linear = row in linear
      if (representation == "V-representation" &&
          ($1 != "0" && $1 != "1" || is_linear && $1 != "0")) exit 1
      if (representation == "H-representation") {
        constant = 1
        for (i = 2; i <= NF; ++i) if ($i != "0") constant = 0
        if (constant) {
          if (is_linear ? $1 != "0" : substr($1, 1, 1) == "-") empty = 1
          next
        }
      }
      flip = 0
      if (is_linear) {
        for (i = 1; i <= NF; ++i) if ($i != "0") {
          flip = substr($i, 1, 1) == "-"; break
        }
      }
      text = is_linear ? "linear" : "ordinary"
      for (i = 1; i <= NF; ++i) text = text " " (flip ? negate($i) : $i)
      body[++kept] = text
      next
    }
    NF { exit 1 }
    END {
      if (state != 3) exit 1
      print representation, columns
      if (empty) print "empty"
      else for (i = 1; i <= kept; ++i) print body[i]
    }
  ' "$1" >"$workdir/normalized"
  sort "$workdir/normalized" >"$2"
}

check_case () {
  name=$1
  cat >"$workdir/specification"
  sed '/^---$/,$d' "$workdir/specification" >"$workdir/input"
  sed '1,/^---$/d' "$workdir/specification" >"$workdir/expected"
  if "$PPL_LCDD_POLKA" "$workdir/input" \
      >"$workdir/actual" 2>"$workdir/diagnostics"; then
    :
  else
    status=$?
    echo "$name: conversion failed with exit $status" >&2
    cat "$workdir/diagnostics" >&2
    exit 1
  fi
  canonicalize "$workdir/expected" "$workdir/expected canonical"
  canonicalize "$workdir/actual" "$workdir/actual canonical"
  if ! cmp "$workdir/expected canonical" "$workdir/actual canonical"; then
    echo "$name: incorrect standalone Polka conversion" >&2
    diff "$workdir/expected canonical" "$workdir/actual canonical" >&2 || :
    exit 1
  fi
  if test -s "$workdir/diagnostics"; then
    echo "$name: unexpected conversion diagnostics" >&2
    cat "$workdir/diagnostics" >&2
    exit 1
  fi
}

reject_case () {
  name=$1
  diagnostic=$2
  cat >"$workdir/input"
  if "$PPL_LCDD_POLKA" "$workdir/input" \
      >"$workdir/actual" 2>"$workdir/diagnostics"; then
    status=0
  else
    status=$?
  fi
  if test "$status" -ne 1 \
      || ! $GREP "$diagnostic" "$workdir/diagnostics" >/dev/null \
      || test -s "$workdir/actual"; then
    echo "$name: expected a clean rejection, got exit $status" >&2
    cat "$workdir/diagnostics" >&2
    exit 1
  fi
}

# Point and ray kind flags coincide internally; their divisors distinguish
# the V output markers.  Redundant input also exercises minimization.
check_case halfline <<'EOF'
H-representation
begin
3 2 integer
-1 1
-2 2
0 1
end
---
V-representation
begin
2 2 rational
0 1
1 1
end
EOF
cp "$workdir/input" "$workdir/timing H input"
cp "$workdir/actual" "$workdir/halfline solution"

check_case slanted-ray <<'EOF'
H-representation
linearity 1 1
begin
2 3 integer
0 1 -2
-1 0 1
end
---
V-representation
begin
2 3 rational
0 2 1
1 2 1
end
EOF

check_case rational-halfline <<'EOF'
H-representation
begin
1 2 rational
1/-3 -2/-3
end
---
V-representation
begin
2 2 rational
0 1
1 1/2
end
EOF

check_case rational-interval <<'EOF'
V-representation
begin
2 2 rational
1 1/2
1 3/2
end
---
H-representation
begin
2 2 integer
-1 2
3 -2
end
EOF

check_case empty-constraints <<'EOF'
H-representation
begin
1 3 integer
-1 0 0
end
---
V-representation
begin
0 3 rational
end
EOF

check_case empty-generators <<'EOF'
V-representation
begin
0 3 rational
end
---
H-representation
begin
1 3 integer
-1 0 0
end
EOF

check_case universe <<'EOF'
H-representation
begin
0 3 integer
end
---
V-representation
linearity 2 1 2
begin
3 3 rational
0 1 0
0 0 1
1 0 0
end
EOF

# Nonempty line-only or ray-only V input implicitly includes the origin.
check_case line <<'EOF'
V-representation
linearity 1 1
begin
1 3 rational
0 2 1
end
---
H-representation
linearity 1 1
begin
1 3 integer
0 1 -2
end
EOF

check_case ray-only <<'EOF'
V-representation
begin
1 3 rational
0 1 0
end
---
H-representation
linearity 1 1
begin
2 3 integer
0 0 1
0 1 0
end
EOF

check_case lineality-and-ray <<'EOF'
H-representation
begin
1 3 integer
-1 1 0
end
---
V-representation
linearity 1 1
begin
3 3 rational
0 0 1
0 1 0
1 1 0
end
EOF

check_case translated-line <<'EOF'
H-representation
linearity 1 1
begin
1 3 rational
-1 2 0
end
---
V-representation
linearity 1 1
begin
2 3 rational
0 0 1
1 1/2 0
end
EOF

check_case zero-dimensional-universe <<'EOF'
H-representation
begin
0 1 integer
end
---
V-representation
begin
1 1 rational
1
end
EOF

check_case zero-dimensional-empty <<'EOF'
V-representation
begin
0 1 rational
end
---
H-representation
begin
1 1 integer
-1
end
EOF

check_case rational-triangle <<'EOF'
V-representation
begin
3 3 rational
1 0 0
1 1/2 0
1 0 1/3
end
---
H-representation
begin
3 3 integer
0 1 0
0 0 1
1 -2 -3
end
EOF
cp "$workdir/input" "$workdir/timing V input"

check_case rational-point <<'EOF'
H-representation
linearity 2 1 2
begin
2 3 integer
-2 3 0
5 0 7
end
---
V-representation
begin
1 3 rational
1 2/3 -5/7
end
EOF

# Exact denominator exceeds both binary floating-point precision and 64 bits.
check_case multiprecision-denominator <<'EOF'
H-representation
begin
1 2 integer
-1 1208925819614629174706177
end
---
V-representation
begin
2 2 rational
0 1
1 1/1208925819614629174706177
end
EOF

# -t must leave the answer unchanged and emit one conversion timing only.
# Source review establishes the timed scope; no elapsed-time threshold does.
for representation in H V; do
  input="$workdir/timing $representation input"
  "$PPL_LCDD_POLKA" "$input" >"$workdir/untimed" 2>"$workdir/diagnostics"
  test ! -s "$workdir/diagnostics"
  "$PPL_LCDD_POLKA" -t "$input" >"$workdir/timed" 2>"$workdir/timings"
  cmp "$workdir/untimed" "$workdir/timed"
  awk -v prefix="$input " '
    index($0, prefix) == 1 {
      value = substr($0, length(prefix) + 1)
      if (value ~ /^[0-9]+\.[0-9][0-9]$/ || value == "(no clock available)") {
        ++valid; next
      }
    }
    { invalid = 1 }
    END { if (valid != 1 || invalid) exit 1 }
  ' "$workdir/timings"
done

for representation in H V; do
  reject_case unknown-row-count 'explicit row count' <<EOF
$representation-representation
begin
***** 2 integer
0 1
end
EOF
done

reject_case zero-columns 'matrix dimensions' <<'EOF'
H-representation
begin
1 0 integer
end
EOF

reject_case excessive-rows 'matrix dimensions' <<'EOF'
H-representation
begin
4294967295 2 integer
end
EOF

reject_case excessive-columns 'matrix dimensions' <<'EOF'
H-representation
begin
1 4294967295 integer
end
EOF

# Even a single input row must fit the fixed conversion workspace.
reject_case excessive-workspace-dimension 'matrix dimensions' <<'EOF'
H-representation
begin
1 25000 integer
end
EOF

reject_case bad-linearity 'linearity index' <<'EOF'
H-representation
linearity 1 2
begin
1 2 integer
0 1
end
EOF

reject_case point-in-linearity 'point cannot occur' <<'EOF'
V-representation
linearity 1 1
begin
1 2 rational
1 1
end
EOF

reject_case zero-ray 'nonzero coordinate' <<'EOF'
V-representation
begin
1 3 integer
0 0 0
end
EOF

reject_case zero-line 'nonzero coordinate' <<'EOF'
V-representation
linearity 1 1
begin
1 3 integer
0 0 0
end
EOF

reject_case missing-coefficient 'integer coefficient' <<'EOF'
H-representation
begin
1 3 integer
0 1
end
EOF

reject_case invalid-coefficient 'rational coefficient' <<'EOF'
H-representation
begin
1 2 rational
not-a-number 1
end
EOF

reject_case zero-denominator 'rational coefficient' <<'EOF'
H-representation
begin
1 2 rational
1/0 1
end
EOF

reject_case invalid-marker 'vertex marker' <<'EOF'
V-representation
begin
1 2 integer
2 1
end
EOF

reject_case missing-end 'end' <<'EOF'
H-representation
begin
1 2 integer
0 1
EOF

cat >"$workdir/input" <<'EOF'
H-representation
begin
1 2 integer
-1 1
end
EOF
for option in -c --check -V --version; do
  if "$PPL_LCDD_POLKA" "$option" "$workdir/input" \
      >"$workdir/actual" 2>"$workdir/diagnostics"; then
    status=0
  else
    status=$?
  fi
  if test "$status" -ne 1; then
    echo "Unsupported option $option returned exit $status." >&2
    exit 1
  fi
done
"$PPL_LCDD_POLKA" -h >"$workdir/help"
if $GREP -e '--check' -e '--version' "$workdir/help" >/dev/null; then
  echo 'Standalone Polka help advertises an unsupported option.' >&2
  exit 1
fi

# Exercise a real CPU expiration before any conversion or serialization.
# Endless comments keep the parser busy without constructing huge inputs.
# A separate wall guard bounds failures of the CPU-limit implementation.
cpu_checks=0
if $GREP '  -CSECS' "$workdir/help" >/dev/null; then
  "$PPL_LCDD_POLKA" -C10 "$workdir/timing H input" \
      >"$workdir/actual" 2>"$workdir/diagnostics"
  test ! -s "$workdir/diagnostics"
  cmp "$workdir/halfline solution" "$workdir/actual"
  mkfifo "$workdir/comments" "$workdir/guard ready"
  (
    sleep 30 &
    sleeper=$!
    trap 'kill "$sleeper" 2>/dev/null || :; wait "$sleeper" 2>/dev/null || :; exit 0' 1 2 3 15
    # Have the timer cleanup trap ready before the command can exit.
    printf 'ready\n' >"$workdir/guard ready"
    wait "$sleeper"
    IFS= read -r watched_pid <"$workdir/conversion pid"
    if kill -0 "$watched_pid" 2>/dev/null; then
      : >"$workdir/wall timeout"
      kill -KILL "$watched_pid" 2>/dev/null || :
    fi
  ) &
  guard_pid=$!
  IFS= read -r ready <"$workdir/guard ready"
  yes '* CPU-limit regression comment' >"$workdir/comments" 2>/dev/null &
  feed_pid=$!
  printf '%s\n' 'preserve existing CPU output' >"$workdir/CPU output"
  cp "$workdir/CPU output" "$workdir/saved CPU output"
  "$PPL_LCDD_POLKA" -C1 -o "$workdir/CPU output" "$workdir/comments" \
      >"$workdir/actual" 2>"$workdir/diagnostics" &
  conversion_pid=$!
  printf '%s\n' "$conversion_pid" >"$workdir/conversion pid"
  if wait "$conversion_pid"; then status=0; else status=$?; fi
  conversion_pid=
  kill -KILL "$feed_pid" 2>/dev/null || :
  wait "$feed_pid" 2>/dev/null || :
  feed_pid=
  kill -TERM "$guard_pid" 2>/dev/null || :
  wait "$guard_pid" 2>/dev/null || :
  guard_pid=
  printf 'TIMEOUT\n' >"$workdir/expected diagnostic"
  if test -e "$workdir/wall timeout" || test "$status" -ne 124 \
      || test -s "$workdir/actual" \
      || ! cmp "$workdir/expected diagnostic" "$workdir/diagnostics" \
      || ! cmp "$workdir/saved CPU output" "$workdir/CPU output"; then
    echo "Expected CPU expiration with exit 124, got exit $status." >&2
    cat "$workdir/diagnostics" >&2
    exit 1
  fi
  cpu_checks=1
fi

# The test executable differs only in its seven-row conversion capacity.
# Six cube constraints plus homogeneous positivity fit; eight output
# vertices force the genuine Chernikova capacity-exhaustion branch.
cat >"$workdir/cube" <<'EOF'
H-representation
begin
6 4 integer
0 1 0 0
1 -1 0 0
0 0 1 0
1 0 -1 0
0 0 0 1
1 0 0 -1
end
EOF
printf '%s\n' 'preserve existing output' >"$workdir/existing output"
cp "$workdir/existing output" "$workdir/saved output"
if "$PPL_LCDD_POLKA_LIMITS" -t -o "$workdir/existing output" "$workdir/cube" \
    >"$workdir/actual" 2>"$workdir/diagnostics"; then
  status=0
else
  status=$?
fi
printf '%s\n' 'Polka: Chernikova: out of table space' >"$workdir/expected diagnostic"
if test "$status" -ne 1 || test -s "$workdir/actual" \
    || ! cmp "$workdir/expected diagnostic" "$workdir/diagnostics" \
    || ! cmp "$workdir/saved output" "$workdir/existing output"; then
  echo "Expected clean core capacity failure, got exit $status." >&2
  cat "$workdir/diagnostics" >&2
  exit 1
fi

# A fresh ordinary process still converts that same cube successfully.
check_case cube-after-capacity-failure <<'EOF'
H-representation
begin
6 4 integer
0 1 0 0
1 -1 0 0
0 0 1 0
1 0 -1 0
0 0 0 1
1 0 0 -1
end
---
V-representation
begin
8 4 rational
1 0 0 0
1 0 0 1
1 0 1 0
1 0 1 1
1 1 0 0
1 1 0 1
1 1 1 0
1 1 1 1
end
EOF

# Runtime capacity tests use only small workspaces.  The upper arithmetic
# boundary is tested with a header rejected before any workspace allocation.
runtime_checks=0
runtime_bound_checks=0
if ! $GREP 'does not support long options' "$workdir/help" >/dev/null; then
  if ! $FGREP -e '--polka-max-rows=N' "$workdir/help" >/dev/null; then
    echo 'Standalone Polka help omits the runtime workspace option.' >&2
    exit 1
  fi
  cp "$workdir/expected" "$workdir/cube expected"
  cp "$workdir/actual" "$workdir/cube solution"
  mkfifo "$workdir/runtime unread input" "$workdir/runtime guard ready"
  runtime_stdin=/dev/null

  # The named-input FIFO has no writer.  Invalid options must return before
  # opening it, rather than merely fail after reading a normal input file.
  # A separate nonproducing writer is used for the stdin test below.
  runtime_run () {
    runtime_checks=$((runtime_checks + 1))
    rm -f "$workdir/runtime wall timeout"
    (
      sleep 10 &
      sleeper=$!
      trap 'kill "$sleeper" 2>/dev/null || :; wait "$sleeper" 2>/dev/null || :; exit 0' 1 2 3 15
      printf 'ready\n' >"$workdir/runtime guard ready"
      wait "$sleeper"
      IFS= read -r watched_pid <"$workdir/runtime conversion pid"
      if kill -0 "$watched_pid" 2>/dev/null; then
        : >"$workdir/runtime wall timeout"
        kill -KILL "$watched_pid" 2>/dev/null || :
      fi
    ) &
    guard_pid=$!
    IFS= read -r ready <"$workdir/runtime guard ready"
    "$@" <"$runtime_stdin" >"$workdir/actual" 2>"$workdir/diagnostics" &
    conversion_pid=$!
    printf '%s\n' "$conversion_pid" >"$workdir/runtime conversion pid"
    if wait "$conversion_pid"; then status=0; else status=$?; fi
    conversion_pid=
    kill -TERM "$guard_pid" 2>/dev/null || :
    wait "$guard_pid" 2>/dev/null || :
    guard_pid=
    if test -e "$workdir/runtime wall timeout"; then
      echo 'Runtime workspace regression reached its wall-time guard.' >&2
      exit 1
    fi
  }

  runtime_geometry () {
    runtime_name=$1
    runtime_expected=$2
    shift 2
    runtime_run "$@"
    if test "$status" -ne 0 || test -s "$workdir/diagnostics"; then
      echo "$runtime_name: expected a successful runtime workspace conversion." >&2
      cat "$workdir/diagnostics" >&2
      exit 1
    fi
    canonicalize "$runtime_expected" "$workdir/runtime expected canonical"
    canonicalize "$workdir/actual" "$workdir/runtime actual canonical"
    if ! cmp "$workdir/runtime expected canonical" "$workdir/runtime actual canonical"; then
      echo "$runtime_name: incorrect runtime workspace conversion." >&2
      exit 1
    fi
  }

  runtime_reject () {
    runtime_name=$1
    runtime_diagnostic=$2
    runtime_program=$3
    shift 3
    rm -f "$workdir/runtime absent output"
    runtime_run "$runtime_program" -o "$workdir/runtime absent output" "$@"
    if test "$status" -ne 1 || test -s "$workdir/actual" \
        || test -e "$workdir/runtime absent output" \
        || ! $FGREP "$runtime_diagnostic" "$workdir/diagnostics" >/dev/null; then
      echo "$runtime_name: expected a clean runtime workspace rejection, got exit $status." >&2
      cat "$workdir/diagnostics" >&2
      exit 1
    fi
  }

  runtime_geometry explicit-default "$workdir/cube expected" \
    "$PPL_LCDD_POLKA" --polka-max-rows=25000 "$workdir/cube"
  cmp "$workdir/cube solution" "$workdir/actual"
  runtime_geometry small-capacity "$workdir/cube expected" \
    "$PPL_LCDD_POLKA" --polka-max-rows=9 "$workdir/cube"
  runtime_geometry compiled-default-override "$workdir/cube expected" \
    "$PPL_LCDD_POLKA_LIMITS" --polka-max-rows=9 "$workdir/cube"
  runtime_geometry leading-zero-decimal "$workdir/cube expected" \
    "$PPL_LCDD_POLKA" --polka-max-rows=09 "$workdir/cube"
  runtime_geometry separate-argument "$workdir/cube expected" \
    "$PPL_LCDD_POLKA" --polka-max-rows 9 "$workdir/cube"
  runtime_geometry last-valid-option-wins "$workdir/cube expected" \
    "$PPL_LCDD_POLKA" --polka-max-rows=7 --polka-max-rows=9 "$workdir/cube"

  # Eight final vertices still require a temporary table larger than eight.
  for capacity in 7 8; do
    runtime_reject real-core-exhaustion 'Polka: Chernikova: out of table space' \
      "$PPL_LCDD_POLKA" --polka-max-rows="$capacity" -t "$workdir/cube"
    cmp "$workdir/expected diagnostic" "$workdir/diagnostics"
  done
  runtime_reject last-small-option-wins 'Polka: Chernikova: out of table space' \
    "$PPL_LCDD_POLKA" --polka-max-rows=9 --polka-max-rows=7 -t "$workdir/cube"
  cmp "$workdir/expected diagnostic" "$workdir/diagnostics"

  cat >"$workdir/tiny input" <<'EOF'
H-representation
begin
0 2 integer
end
EOF
  cat >"$workdir/tiny expected" <<'EOF'
V-representation
linearity 1 1
begin
2 2 rational
0 1
1 0
end
EOF
  runtime_geometry small-admitted-dimension "$workdir/tiny expected" \
    "$PPL_LCDD_POLKA" --polka-max-rows=3 "$workdir/tiny input"

  for capacity in '' 0 00 -1 +1 ' 9' '9 ' 9.0 0x9 9junk 1e2 \
      999999999999999999999999999999999999999999999999999999999999; do
    runtime_reject invalid-capacity 'invalid or excessive Polka workspace capacity' \
      "$PPL_LCDD_POLKA" --polka-max-rows="$capacity" "$workdir/runtime unread input"
  done
  runtime_reject invalid-option-cannot-be-overridden 'invalid or excessive Polka workspace capacity' \
    "$PPL_LCDD_POLKA" --polka-max-rows=0 --polka-max-rows=9 "$workdir/runtime unread input"

  # These boundaries need 32-bit int and the usual 16-bit saturation word.
  # getconf is optional: absence skips only platform-specific arithmetic.
  if test "$(getconf INT_MAX 2>/dev/null || :)" = 2147483647 \
      && test "$(getconf CHAR_BIT 2>/dev/null || :)" = 8 \
      && test "$(getconf USHRT_MAX 2>/dev/null || :)" = 65535; then
    for capacity in 185361 400000 2147483648 4294967295 4294967296; do
      runtime_reject unsafe-capacity 'invalid or excessive Polka workspace capacity' \
        "$PPL_LCDD_POLKA" --polka-max-rows="$capacity" "$workdir/runtime unread input"
      runtime_bound_checks=$((runtime_bound_checks + 1))
    done
    runtime_reject unsafe-option-cannot-be-overridden 'invalid or excessive Polka workspace capacity' \
      "$PPL_LCDD_POLKA" --polka-max-rows=185361 --polka-max-rows=9 "$workdir/runtime unread input"
    cat >"$workdir/boundary header" <<'EOF'
H-representation
begin
1 20000 integer
end
EOF
    runtime_reject safe-capacity-before-allocation 'matrix dimensions' \
      "$PPL_LCDD_POLKA" --polka-max-rows=185360 "$workdir/boundary header"
    runtime_bound_checks=$((runtime_bound_checks + 2))
  fi

  # Isolate row admission from dimension admission with a zero-dimensional
  # system: one column fits capacity two, while three input rows do not.
  cat >"$workdir/too many rows" <<'EOF'
H-representation
begin
3 1 integer
0
0
0
end
EOF
  runtime_reject input-row-admission 'matrix dimensions' \
    "$PPL_LCDD_POLKA" --polka-max-rows=2 "$workdir/too many rows"
  cat >"$workdir/too many dimensions" <<'EOF'
H-representation
begin
0 3 integer
end
EOF
  runtime_reject input-dimension-admission 'matrix dimensions' \
    "$PPL_LCDD_POLKA" --polka-max-rows=2 "$workdir/too many dimensions"

  # Invalid capacity must neither create a new output nor change an old one.
  printf '%s\n' 'preserve invalid-capacity output' >"$workdir/runtime seeded output"
  cp "$workdir/runtime seeded output" "$workdir/runtime saved output"
  runtime_run "$PPL_LCDD_POLKA" -o "$workdir/runtime seeded output" \
    --polka-max-rows=0 "$workdir/runtime unread input"
  if test "$status" -ne 1 || test -s "$workdir/actual" \
      || ! $FGREP 'invalid or excessive Polka workspace capacity' "$workdir/diagnostics" >/dev/null \
      || ! cmp "$workdir/runtime saved output" "$workdir/runtime seeded output"; then
    echo 'Invalid runtime capacity changed an existing output or was not rejected.' >&2
    exit 1
  fi

  # An open, nonproducing stdin detects a premature read.  Redirecting from
  # a writerless FIFO alone would block the shell before the program starts.
  mkfifo "$workdir/runtime stdin"
  (exec sleep 30) >"$workdir/runtime stdin" &
  feed_pid=$!
  runtime_stdin="$workdir/runtime stdin"
  runtime_reject invalid-before-stdin 'invalid or excessive Polka workspace capacity' \
    "$PPL_LCDD_POLKA" --polka-max-rows=0
  # Keep stdin open and nonproducing for the missing-argument check too:
  # silently ignoring that option must not pass by failing at ordinary EOF.
  rm -f "$workdir/runtime absent output"
  runtime_run "$PPL_LCDD_POLKA" -o "$workdir/runtime absent output" --polka-max-rows
  if test "$status" -ne 1 \
      || ! $FGREP 'polka-max-rows' "$workdir/diagnostics" >/dev/null \
      || test -e "$workdir/runtime absent output"; then
    echo 'Missing runtime capacity argument was not cleanly rejected.' >&2
    exit 1
  fi
  kill -KILL "$feed_pid" 2>/dev/null || :
  wait "$feed_pid" 2>/dev/null || :
  feed_pid=
  runtime_stdin=/dev/null

  if test -n "${PPL_LCDD:-}"; then
    runtime_run "$PPL_LCDD" -h
    if test "$status" -ne 0 \
        || $FGREP -e '--polka-max-rows' "$workdir/actual" >/dev/null; then
      echo 'Ordinary PPL help advertises the Polka-only capacity option.' >&2
      exit 1
    fi
    # Stdin/stdout routing also works for the thread-safe PPL driver.
    runtime_stdin="$workdir/cube"
    runtime_run "$PPL_LCDD" --polka-max-rows=9
    runtime_stdin=/dev/null
    if test "$status" -ne 1; then
      echo 'Ordinary PPL accepted the Polka-only capacity option.' >&2
      exit 1
    fi
  fi
fi

echo "Standalone Polka: 17 conversions, 15 input rejections, 4 unsupported options, 2 timing checks, $cpu_checks CPU expiration checks with finite positive controls and 1 genuine core capacity failure passed."
echo "Runtime Polka workspace: $runtime_checks invocations, including $runtime_bound_checks platform-specific arithmetic checks, passed."
