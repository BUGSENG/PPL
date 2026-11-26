#!/bin/sh
# Exercise the actual pips example harness with positive and negative tools.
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

workdir=$(pwd)/"check example harness.$$"
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
mkdir "$workdir/input files"
printf 'first\r\n' >"$workdir/input files/first example.dat"
printf 'second\n' >"$workdir/input files/skip-more.pip"
printf 'excluded\n' >"$workdir/input files/skip.pip"
printf 'skip.pip\n' >"$workdir/tough examples"
# configure selects only md5sum and its optional -t argument.
set -f
set -- $PPL_PIPS_TEXT_MD5SUM
: >"$workdir/expected digests"
for file in 'first example.dat' 'skip-more.pip'; do
  tr -d '\015' <"$workdir/input files/$file" >"$workdir/normalized"
  "$@" <"$workdir/normalized" >"$workdir/digest"
  printf '%s  ' "$file" >>"$workdir/expected digests"
  cat "$workdir/digest" >>"$workdir/expected digests"
done
cat >"$workdir/mock producer" <<'EOF'
#!/bin/sh
set -eu
format=$1
input=$2
case $input in
  *.dat) test "$format" = -p ;;
  *.pip) test "$format" = -P ;;
  *) exit 31 ;;
esac
if test -n "${PIPS_MOCK_MARKER-}"; then : >"$PIPS_MOCK_MARKER"; fi
case $PIPS_MOCK_CASE in
  overflow-crlf)
    printf 'mock: arithmetic overflow (Positive overflow.)\r\n' >&2
    exit 1 ;;
  overflow|negative-overflow|overflow-status|overflow-signal|\
  overflow-success|overflow-extra|overflow-extra-unterminated)
    sign=Positive
    if test "$PIPS_MOCK_CASE" = negative-overflow; then sign=Negative; fi
    echo "mock: arithmetic overflow ($sign overflow.)" >&2
    case $PIPS_MOCK_CASE in
      overflow-status) exit 23 ;;
      overflow-signal) exit 139 ;;
      overflow-success) exit 0 ;;
      overflow-extra) echo 'mock: unrelated diagnostic' >&2 ;;
      overflow-extra-unterminated) printf 'mock: unrelated diagnostic' >&2 ;;
    esac
    exit 1 ;;
  unrelated-error) echo 'mock: invalid input' >&2; exit 1 ;;
esac
case $PIPS_MOCK_CASE in
  missing) exit 0 ;;
  partial) echo partial; exit 23 ;;
  wrong) echo wrong ;;
  *) cat "$input" ;;
esac
if test "$PIPS_MOCK_CASE" = after-output; then exit 23; fi
EOF
chmod +x "$workdir/mock producer"
check () {
  expectation=$1
  shift
  if "${CONFIG_SHELL-/bin/sh}" "$PPL_PIPS_SRCDIR/check_examples.sh" \
      "$workdir/mock producer" "$workdir/input files" \
      "$workdir/expected digests" "$workdir/obtained digests" \
      "$workdir/tough examples" "$@" >"$workdir/diagnostics" 2>&1; then
    status=0
  else
    status=$?
  fi
  case $expectation in
    pass) test "$status" -eq 0 && return ;;
    fail) test "$status" -ne 0 && return ;;
    1|23|29) test "$status" -eq "$expectation" && return ;;
  esac
  echo "$PIPS_MOCK_CASE: expected $expectation, exit $status" >&2
  cat "$workdir/diagnostics" >&2
  exit 1
}
check_reference_mismatch () {
  check fail "$@"
  if test -e "$PIPS_MOCK_MARKER"; then
    echo 'Producer ran before the reference mismatch was rejected.' >&2
    exit 1
  fi
  $GREP 'Example selection does not match reference names.' \
    "$workdir/diagnostics" >/dev/null
}
cp "$workdir/expected digests" "$workdir/original references"
PIPS_MOCK_CASE=good; export PIPS_MOCK_CASE
PIPS_MOCK_MARKER="$workdir/producer invoked"; export PIPS_MOCK_MARKER
# Missing, extra and reordered references must fail before any conversion.
sed '$d' "$workdir/original references" >"$workdir/expected digests"
check_reference_mismatch "$@"
cp "$workdir/original references" "$workdir/expected digests"
printf 'absent.dat  00000000000000000000000000000000  -\n' \
  >>"$workdir/expected digests"
check_reference_mismatch "$@"
sed -n '2p' "$workdir/original references" >"$workdir/expected digests"
sed -n '1p' "$workdir/original references" >>"$workdir/expected digests"
check_reference_mismatch "$@"
cp "$workdir/original references" "$workdir/expected digests"
unset PIPS_MOCK_MARKER
check pass "$@"
PIPS_MOCK_CASE=partial; check 23 "$@"
PIPS_MOCK_CASE=after-output; check 23 "$@"
for PIPS_MOCK_CASE in wrong missing; do
  check fail "$@"
done
# A normal output reference must still reject a checked overflow.
PIPS_MOCK_CASE=overflow; check fail "$@"
sed 's/  [^ ][^ ]*  -$/  overflow  -/' \
  "$workdir/original references" >"$workdir/expected digests"
for PIPS_MOCK_CASE in overflow negative-overflow overflow-crlf; do
  check pass "$@"
done
# Success, a different error, a crash status or extra diagnostics cannot
# satisfy an explicit overflow reference.
for PIPS_MOCK_CASE in good missing partial after-output unrelated-error \
    overflow-status overflow-signal overflow-success overflow-extra \
    overflow-extra-unterminated; do
  check fail "$@"
done
cp "$workdir/original references" "$workdir/expected digests"
# The actual digest command's failure must remain visible too.
cat >"$workdir/failing digest" <<'EOF'
#!/bin/sh
exit 29
EOF
chmod +x "$workdir/failing digest"
PIPS_MOCK_CASE=good
if "${CONFIG_SHELL-/bin/sh}" "$PPL_PIPS_SRCDIR/check_examples.sh" \
    "$workdir/mock producer" "$workdir/input files" \
    "$workdir/expected digests" "$workdir/obtained digests" \
    "$workdir/tough examples" "$workdir/failing digest" \
    >"$workdir/diagnostics" 2>&1; then status=0; else status=$?; fi
if test "$status" -ne 29; then
  cat "$workdir/diagnostics" >&2
  echo "Digest failure: expected exit 29, got $status." >&2
  exit 1
fi
# A failing optional checker must also propagate its status.
PPL_PIPS_CHECKER=false
export PPL_PIPS_CHECKER
check 1 "$@"
echo 'PIP formats, digests and failure statuses passed.'
