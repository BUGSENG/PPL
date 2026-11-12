#!/bin/sh
# Check real PIP CPU exhaustion, option validation and zero-limit behavior.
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

workdir=$(pwd)/"check pips cpu.$$"
(umask 077 && mkdir "$workdir") || exit 1
producer_pid=
guard_pid=
phase=setup
command_number=0
cleanup () {
  cleanup_status=$?
  if test "$cleanup_status" -ne 0; then
    echo "CPU-limit failure phase: $phase" >&2
    echo 'CPU-limit command ledger follows:' >&2
    cat "$workdir/commands" >&2 || :
  fi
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
: >"$workdir/commands"
mkfifo "$workdir/guard ready"
run () {
  command_number=$((command_number + 1))
  {
    printf 'command=%s phase=%s argc=%s\n' "$command_number" "$phase" "$#"
    argument_number=0
    for argument do
      printf 'argv[%s]=<%s>\n' "$argument_number" "$argument"
      argument_number=$((argument_number + 1))
    done
  } >>"$workdir/commands"
  rm -f "$workdir/wall timeout" "$workdir/producer pid"
  (
    sleep 30 &
    sleeper=$!
    trap 'kill "$sleeper" 2>/dev/null || :; wait "$sleeper" 2>/dev/null || :; exit 0' 1 2 3 15
    # Handshake before starting the tested command: an immediately exiting
    # producer can otherwise interrupt the parent's FIFO open/read with
    # SIGCHLD. The guard's trap is ready to stop and reap its timer first.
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
  "$@" >"$workdir/stdout" 2>"$workdir/stderr" &
  producer_pid=$!
  printf '%s\n' "$producer_pid" >"$workdir/producer pid"
  if wait "$producer_pid"; then status=0; else status=$?; fi
  producer_pid=
  kill -TERM "$guard_pid" 2>/dev/null || :
  wait "$guard_pid" 2>/dev/null || :
  guard_pid=
  {
    printf 'observed_exit=%s\n' "$status"
    echo 'stdout-begin'
    cat "$workdir/stdout"
    echo 'stdout-end'
    echo 'stderr-begin'
    cat "$workdir/stderr"
    echo 'stderr-end'
  } >>"$workdir/commands"
  if test -e "$workdir/wall timeout"; then
    echo "CPU-limit regression exceeded its wall-time guard: $*" >&2
    exit 1
  fi
}
require_status () {
  printf 'expected_exit=%s observed_exit=%s\n' "$1" "$status" \
    >>"$workdir/commands"
  if test "$status" -ne "$1"; then
    cat "$workdir/stderr" >&2
    echo "CPU-limit regression expected exit $1, got $status." >&2
    exit 1
  fi
}
reject () {
  run "$PPL_PIPS" "$@"
  require_status 1
  test ! -s "$workdir/stdout"
  test -s "$workdir/stderr"
}
unavailable () {
  reject "$@"
  if ! $FGREP 'CPU time limits are not supported on this platform' \
      "$workdir/stderr" >/dev/null; then
    cat "$workdir/stderr" >&2
    echo 'Missing CPU-limit platform-unavailability diagnostic.' >&2
    exit 1
  fi
}
phase=help
run "$PPL_PIPS" -h
require_status 0
cp "$workdir/stdout" "$workdir/help"
long_options=yes
if $GREP 'does not support long options' "$workdir/help" >/dev/null; then
  long_options=no
fi
if ! $GREP '  -CSECS' "$workdir/help" >/dev/null; then
  # A recognized option must report unavailability rather than silently run.
  phase=unavailable-short-zero
  unavailable -C0
  phase=unavailable-short-one
  unavailable -C1
  if test "$long_options" = yes; then
    phase=unavailable-long-zero
    unavailable --max-cpu=0
    phase=unavailable-long-one
    unavailable --max-cpu=1
  fi
  echo 'CPU limits unavailable: options rejected and help omits them.'
  exit 0
fi
phase=reject-short-values
for value in '' -1 +1 ' 1' 1.0 0x1 1junk 999999999999999999999999999999; do
  reject -C "$value"
done
phase=reject-missing-short-value
reject -C
if test "$long_options" = yes; then
  phase=reject-empty-long-value
  reject --max-cpu=
  phase=reject-negative-long-value
  reject --max-cpu=-1
fi
input="$PPL_PIPS_SRCDIR/examples/test02.dat"
phase=reference-solve
run "$PPL_PIPS" -p "$input"
require_status 0
test ! -s "$workdir/stderr"
test -s "$workdir/stdout"
cp "$workdir/stdout" "$workdir/solution"
phase=simple-limits
for limit in -C0 -C10; do
  run "$PPL_PIPS" "$limit" -p "$input"
  require_status 0
  test ! -s "$workdir/stderr"
  cmp "$workdir/solution" "$workdir/stdout"
done
# Calibrate using an actual CPU-limit expiration. Reported CPU clocks can
# remain at zero even when the kernel correctly enforces CPU limits.
printf 'TIMEOUT\n' >"$workdir/timeout expected"
phase=calibration
iterations=16
while :; do
  run "$PPL_PIPS" -C1 -i "$iterations" -p "$input"
  test ! -s "$workdir/stdout"
  if test "$status" -eq 124; then
    cmp "$workdir/timeout expected" "$workdir/stderr"
    break
  fi
  require_status 0
  test ! -s "$workdir/stderr"
  if test "$iterations" -ge 1073741824; then
    echo 'Could not calibrate a CPU-limited workload.' >&2
    exit 1
  fi
  iterations=$((iterations * 2))
done
# Double and confirm the expiring workload before testing cancellation.
# Keep the finite workload representable on platforms with 32-bit long.
if test "$iterations" -ge 1073741824; then
  echo 'Could not select a larger finite CPU-limited workload.' >&2
  exit 1
fi
iterations=$((iterations * 2))
phase=confirmation
run "$PPL_PIPS" -C1 -i "$iterations" -p "$input"
require_status 124
test ! -s "$workdir/stdout"
cmp "$workdir/timeout expected" "$workdir/stderr"
# A last zero option must cancel the earlier limit for that same workload.
phase=zero-cancellation
run "$PPL_PIPS" -C1 -C0 -i "$iterations" -p "$input"
require_status 0
test ! -s "$workdir/stdout"
test ! -s "$workdir/stderr"
# The benchmark repeatedly copies and solves a real parameterized PIP. The
# process must fail at its CPU limit, before finishing all requested solves.
phase=mandatory-expiry
for limit in -C1 --max-cpu=1; do
  if test "$limit" = --max-cpu=1 && test "$long_options" = no; then continue; fi
  run "$PPL_PIPS" "$limit" -i 2147483647 -p "$input"
  require_status 124
  test ! -s "$workdir/stdout"
  cmp "$workdir/timeout expected" "$workdir/stderr"
done
echo 'CPU limits, real solver expiration and zero-limit behavior passed.'
