#!/bin/sh
# Regression checks for legacy Prolog test-interface selection.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# The PPL is free software under the GNU Affero General Public License, version 3 only. See COPYING for details.
# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu
awk_program=$1
srcdir=$2
selector=$srcdir/select_test_driver.awk
workdir=check-test-driver.$$
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
for selection in yes no; do
  "$awk_program" -v polyhedron=$selection -f "$selector" \
    "$srcdir/pl_check.pl" >"$workdir/$selection"
  $GREP "^legacy_polyhedron_interface($selection)." "$workdir/$selection" >/dev/null
  for kind in unbounded checked native; do
    "$awk_program" -v polyhedron=$selection -v coefficient_kind=$kind \
      -f "$selector" "$srcdir/pl_check.pl" >"$workdir/$selection.$kind"
    $GREP "^test_coefficient_kind($kind)." "$workdir/$selection.$kind" >/dev/null
  done
  $GREP "^compare_constraint_systems(" "$workdir/$selection" >/dev/null
  $GREP "^compare_points(" "$workdir/$selection" >/dev/null
  for group in linear_expressions mip_problem pip_problem handle_exceptions; do
    $GREP "^run_one($group)" "$workdir/$selection" >/dev/null
  done
done
if $GREP 'ppl_.*Polyhedron' "$workdir/no"; then
  echo 'Unselected Polyhedron predicate in the common driver' >&2
  exit 1
fi
$GREP 'ppl_new_C_Polyhedron' "$workdir/yes" >/dev/null
for fixture in nested unmatched unterminated; do
  case $fixture in
    nested) printf '%% PPL_BEGIN_POLYHEDRON\n%% PPL_BEGIN_POLYHEDRON\n' ;;
    unmatched) printf '%% PPL_END_POLYHEDRON\n' ;;
    unterminated) printf '%% PPL_BEGIN_POLYHEDRON\n' ;;
  esac >"$workdir/invalid"
  if "$awk_program" -v polyhedron=no -f "$selector" "$workdir/invalid" \
       >"$workdir/output" 2>"$workdir/error"; then
    echo "Invalid $fixture selection markers accepted" >&2
    exit 1
  fi
done
if "$awk_program" -v polyhedron=invalid -f "$selector" /dev/null \
     >"$workdir/output" 2>"$workdir/error"; then
  echo 'Invalid interface selection accepted' >&2
  exit 1
fi
if "$awk_program" -v polyhedron=yes -v coefficient_kind=invalid \
     -f "$selector" /dev/null >"$workdir/output" 2>"$workdir/error"; then
  echo 'Invalid coefficient policy accepted' >&2
  exit 1
fi
echo 'Legacy Prolog test-driver selector regressions passed.'
