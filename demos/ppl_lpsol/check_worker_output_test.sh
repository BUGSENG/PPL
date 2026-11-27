#!/bin/sh
# Worker output-directory and filename regressions.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL), distributed under
# the GNU Affero General Public License, version 3 only. There is NO WARRANTY.
# See COPYING for the license terms.

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
: "${FGREP:=$GREP -F}"
export GREP FGREP

solver=./ppl_lpsol
test -x "$solver" || solver=./ppl_lpsol.exe
workdir=check-worker-output.$$
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
LC_ALL=C
export LC_ALL
mkdir "$workdir/in dir" "$workdir/out dir" || exit 1
cat >"$workdir/in dir/first.mps" <<'EOF'
NAME WORKER
ROWS
 N COST
 L UPPER
COLUMNS
 X COST 1 UPPER 1
RHS
 RHS1 UPPER 1
ENDATA
EOF
sed 's/X COST 1 /X COST 2 /' "$workdir/in dir/first.mps" \
  >"$workdir/in dir/second.mps" || exit 1

for directory in "$workdir/out dir" "$workdir/out dir/"; do
  rm -f "$workdir/out dir/first.mps.out" "$workdir/out dir/second.mps.out"
  if ! "$solver" -s -r -v2 -c0 -o "$directory" \
       "$workdir/in dir/first.mps" "$workdir/in dir/second.mps" \
       >"$workdir/stdout" 2>"$workdir/stderr"; then
    cat "$workdir/stderr" >&2
    exit 1
  fi
  for name in first second; do
    case $name in first) expected=1 ;; second) expected=2 ;; esac
    if ! $GREP "^Optimum value: $expected\$" "$workdir/out dir/$name.mps.out" >/dev/null; then
      echo "Missing worker result for $name" >&2
      exit 1
    fi
  done
done

if "$solver" -s -o '' "$workdir/in dir/first.mps" \
     >"$workdir/stdout" 2>"$workdir/stderr"; then
  echo 'Empty output directory was accepted.' >&2
  exit 1
fi
$FGREP 'non-empty output directory' "$workdir/stderr" >/dev/null || exit 1
if "$solver" -s -o "$workdir/missing" "$workdir/in dir/first.mps" \
     >"$workdir/stdout" 2>"$workdir/stderr"; then
  echo 'Missing output directory was accepted.' >&2
  exit 1
fi
$FGREP 'cannot open output file' "$workdir/stderr" >/dev/null || exit 1
