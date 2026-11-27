#!/bin/sh
# Append one regression case using either solver output protocol.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL), distributed under
# the GNU Affero General Public License, version 3 only. There is NO WARRANTY.
# See COPYING for the license terms.

solver_argument=$1
append_to=$2
shift 2
workdir=run-lpsol.$$
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
. "${0%/*}/lpsol_test_functions.sh"
lpsol_init || exit 1
solver=$solver_argument
lpsol_run "$workdir/result" "$@"
status=$?
if test -f "$workdir/result"; then
  cat "$workdir/result" >>"$append_to" || exit 1
fi
exit "$status"
