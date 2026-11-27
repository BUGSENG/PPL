#!/bin/sh
# Exercise the actual lcdd example harness with positive and negative tools.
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
printf 'first\r\n' >"$workdir/input files/first example.ext"
printf 'second\n' >"$workdir/input files/skip-more.ine"
printf 'excluded\n' >"$workdir/input files/skip.ine"
printf 'skip.ine\n' >"$workdir/tough examples"
# configure selects only md5sum and its optional -t argument.
set -f
set -- $PPL_LCDD_TEXT_MD5SUM
: >"$workdir/expected digests"
for file in 'first example.ext' 'skip-more.ine'; do
  tr -d '\015' <"$workdir/input files/$file" >"$workdir/normalized"
  "$@" <"$workdir/normalized" >"$workdir/digest"
  printf '%s  ' "$file" >>"$workdir/expected digests"
  cat "$workdir/digest" >>"$workdir/expected digests"
done
cat >"$workdir/mock producer" <<'EOF'
#!/bin/sh
set -eu
input=$1
if test -n "${LCDD_MOCK_MARKER-}"; then
  : >"$LCDD_MOCK_MARKER"
fi
case $LCDD_MOCK_CASE in
  overflow-crlf)
    printf 'mock: arithmetic overflow (Positive overflow.)\r\n' >&2
    exit 1 ;;
  overflow|negative-overflow|overflow-status|overflow-signal|\
  overflow-success|overflow-extra|overflow-extra-unterminated)
    sign=Positive
    if test "$LCDD_MOCK_CASE" = negative-overflow; then sign=Negative; fi
    echo "mock: arithmetic overflow ($sign overflow.)" >&2
    case $LCDD_MOCK_CASE in
      overflow-status) exit 23 ;;
      overflow-signal) exit 139 ;;
      overflow-success) exit 0 ;;
      overflow-extra) echo 'mock: unrelated diagnostic' >&2 ;;
      overflow-extra-unterminated) printf 'mock: unrelated diagnostic' >&2 ;;
    esac
    exit 1 ;;
  unrelated-error) echo 'mock: invalid input' >&2; exit 1 ;;
esac
case $LCDD_MOCK_CASE in
  missing) exit 0 ;;
  partial)
    if test "$LCDD_MOCK_MODE" = directory; then
      echo partial >"${input##*/}.out"
    else
      echo partial
    fi
    exit 23 ;;
  default-route-mismatch) cat "$input" >wrong-name.out; exit 0 ;;
esac
if test "$LCDD_MOCK_MODE" = directory; then
  if test "$LCDD_MOCK_CASE" = wrong; then
    echo wrong >"${input##*/}.out"
  else
    cat "$input" >"${input##*/}.out"
  fi
else
  if test "$LCDD_MOCK_CASE" = wrong; then echo wrong; else cat "$input"; fi
fi
case $LCDD_MOCK_CASE in
  after-output) exit 23 ;;
  unexpected-stdout) echo unexpected ;;
esac
EOF
chmod +x "$workdir/mock producer"
check () {
  expectation=$1
  shift
  if "${CONFIG_SHELL-/bin/sh}" "$PPL_LCDD_SRCDIR/check_examples.sh" \
      "$workdir/mock producer" "$LCDD_MOCK_MODE" "$workdir/input files" \
      "$workdir/expected digests" "$workdir/obtained digests" \
      "$workdir/tough examples" "$@" >"$workdir/diagnostics" 2>&1; then
    status=0
  else
    status=$?
  fi
  case $expectation in
    pass) test "$status" -eq 0 && return ;;
    fail) test "$status" -ne 0 && return ;;
    23) test "$status" -eq 23 && return ;;
  esac
  echo "$LCDD_MOCK_MODE/$LCDD_MOCK_CASE: expected $expectation, exit $status" >&2
  cat "$workdir/diagnostics" >&2
  exit 1
}
check_reference_mismatch () {
  check fail "$@"
  if test -e "$LCDD_MOCK_MARKER"; then
    echo 'Producer ran before the reference mismatch was rejected.' >&2
    exit 1
  fi
  $GREP 'Example selection does not match reference names.' \
    "$workdir/diagnostics" >/dev/null
}
cp "$workdir/expected digests" "$workdir/original references"
for LCDD_MOCK_MODE in file directory; do
  export LCDD_MOCK_MODE
  LCDD_MOCK_CASE=good; export LCDD_MOCK_CASE
  LCDD_MOCK_MARKER="$workdir/producer invoked"; export LCDD_MOCK_MARKER
  # Missing, extra and reordered references must fail before any conversion.
  sed '$d' "$workdir/original references" >"$workdir/expected digests"
  check_reference_mismatch "$@"
  cp "$workdir/original references" "$workdir/expected digests"
  printf 'absent.ext  00000000000000000000000000000000  -\n' \
    >>"$workdir/expected digests"
  check_reference_mismatch "$@"
  sed -n '2p' "$workdir/original references" >"$workdir/expected digests"
  sed -n '1p' "$workdir/original references" >>"$workdir/expected digests"
  check_reference_mismatch "$@"
  cp "$workdir/original references" "$workdir/expected digests"
  unset LCDD_MOCK_MARKER
  check pass "$@"
  LCDD_MOCK_CASE=partial; check 23 "$@"
  LCDD_MOCK_CASE=after-output; check 23 "$@"
  for LCDD_MOCK_CASE in wrong missing unexpected-stdout default-route-mismatch; do
    check fail "$@"
  done
  # A normal output reference must still reject a checked overflow.
  LCDD_MOCK_CASE=overflow; check fail "$@"
  sed 's/  [^ ][^ ]*  -$/  overflow  -/' \
    "$workdir/original references" >"$workdir/expected digests"
  for LCDD_MOCK_CASE in overflow negative-overflow overflow-crlf; do
    check pass "$@"
  done
  # Success, a different error, a crash status or extra diagnostics cannot
  # satisfy an explicit overflow reference.
  for LCDD_MOCK_CASE in good missing partial after-output unrelated-error \
      overflow-status overflow-signal overflow-success overflow-extra \
      overflow-extra-unterminated; do
    check fail "$@"
  done
  cp "$workdir/original references" "$workdir/expected digests"
done
# An absent checkout-only input is allowed; the same file is checked in full
# when it is present.
LCDD_MOCK_CASE=good
printf '%s\n' 'zzz-optional.ine' >"$workdir/input files/checkout_only.txt"
printf '%s\n' 'optional contents' >"$workdir/optional"
"$@" <"$workdir/optional" >"$workdir/digest"
printf '%s  ' 'zzz-optional.ine' >>"$workdir/expected digests"
cat "$workdir/digest" >>"$workdir/expected digests"
check pass "$@"
printf '%s\n' 'incorrect contents' >"$workdir/input files/zzz-optional.ine"
check fail "$@"
cp "$workdir/optional" "$workdir/input files/zzz-optional.ine"
check pass "$@"

# The actual digest command's failure must remain visible too.
cat >"$workdir/failing digest" <<'EOF'
#!/bin/sh
exit 29
EOF
chmod +x "$workdir/failing digest"
LCDD_MOCK_CASE=good
if "${CONFIG_SHELL-/bin/sh}" "$PPL_LCDD_SRCDIR/check_examples.sh" \
    "$workdir/mock producer" directory "$workdir/input files" \
    "$workdir/expected digests" "$workdir/obtained digests" \
    "$workdir/tough examples" "$workdir/failing digest" \
    >"$workdir/diagnostics" 2>&1; then status=0; else status=$?; fi
if test "$status" -ne 29; then
  cat "$workdir/diagnostics" >&2
  echo "Digest failure: expected exit 29, got $status." >&2
  exit 1
fi
echo 'Example output routing, digests and failure statuses passed.'
