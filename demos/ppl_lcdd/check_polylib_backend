#!/bin/sh
# Check PolyLib conversion against small, independently specified answers.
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
: "${PPL_LCDD_POLYLIB:?PolyLib comparison executable is required}"

testdir=$(pwd)
workdir="$testdir/check polylib backend.$$"
(umask 077 && mkdir "$workdir") || exit 1
trap 'cd "$testdir" && rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15

# Attach each linearity flag to its row before sorting, so row order does
# not matter and a line cannot accidentally be compared as a ray.
canonicalize () {
  awk '
    /^[HV]-representation$/ { representation = $1; next }
    $1 == "linearity" {
      for (i = 3; i <= NF; ++i) linear[$i] = 1
      next
    }
    $1 == "begin" { state = 1; next }
    state == 1 {
      rows = $1; columns = $2
      print representation, rows, columns, $3
      state = 2; next
    }
    state == 2 && $1 == "end" {
      if (row != rows) exit 1
      state = 3; next
    }
    state == 2 {
      if (NF != columns || ++row > rows) exit 1
      $1 = $1
      print (row in linear ? "linear" : "ordinary"), $0
    }
    END { if (state != 3) exit 1 }
  ' "$1" >"$workdir/normalized"
  sort "$workdir/normalized" >"$2"
}

check_case () {
  name=$1
  cat >"$workdir/specification"
  sed '/^---$/,$d' "$workdir/specification" >"$workdir/input"
  sed '1,/^---$/d' "$workdir/specification" >"$workdir/expected"
  if "$PPL_LCDD_POLYLIB" "$workdir/input" \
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
    echo "$name: incorrect PolyLib conversion" >&2
    diff "$workdir/expected canonical" "$workdir/actual canonical" >&2 || :
    exit 1
  fi
}

reject_case () {
  name=$1
  diagnostic=$2
  cat >"$workdir/input"
  if "$PPL_LCDD_POLYLIB" "$workdir/input" \
      >"$workdir/actual" 2>"$workdir/diagnostics"; then
    status=0
  else
    status=$?
  fi
  if test "$status" -ne 1 \
      || ! $GREP "$diagnostic" "$workdir/diagnostics" >/dev/null; then
    echo "$name: expected a clean rejection, got exit $status" >&2
    cat "$workdir/diagnostics" >&2
    exit 1
  fi
}

# x >= 1 has a point and a ray. PolyLib marks both with kind 1 internally.
check_case halfline <<'EOF'
H-representation
begin
1 2 integer
-1 1
end
---
V-representation
begin
2 2 rational
0 1
1 1
end
EOF

# The non-axis ray also has to retain its direction and its zero marker.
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
-1/3 2/3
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
linearity 3 1 2 3
begin
3 3 integer
0 1 0
0 0 1
1 0 0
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

# A line without an explicit point implicitly includes the origin.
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
2 3 integer
0 1 -2
1 0 0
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
linearity 1 1
begin
1 1 integer
1
end
EOF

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

# PolyLib also allocates a square conversion matrix, even for one input row.
reject_case excessive-conversion-dimension 'matrix dimensions' <<'EOF'
H-representation
begin
1 65536 integer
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

reject_case missing-coefficient 'integer coefficient' <<'EOF'
H-representation
begin
1 3 integer
0 1
end
EOF

# Unsupported checks must fail, rather than report success without checking.
cat >"$workdir/input" <<'EOF'
H-representation
begin
1 2 integer
-1 1
end
EOF
for option in -c --check -V --version; do
  if "$PPL_LCDD_POLYLIB" "$option" "$workdir/input" \
      >"$workdir/actual" 2>"$workdir/diagnostics"; then
    echo "Unsupported option $option was accepted." >&2
    exit 1
  fi
done
"$PPL_LCDD_POLYLIB" -h >"$workdir/help"
if $GREP -e '--check' -e '--version' "$workdir/help" >/dev/null; then
  echo 'PolyLib help advertises an unsupported option.' >&2
  exit 1
fi

echo 'PolyLib conversion, degenerate inputs and rejection checks passed.'
