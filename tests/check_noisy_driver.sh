#!/bin/sh
# Check that noisy test output preserves Automake's test results.
# Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
#
# The PPL is free software; you can redistribute it and/or modify it
# under the terms of the GNU Affero General Public License as published by
# the Free Software Foundation; version 3 of the License only.
#
# The PPL is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
# License for more details.
#
# You should have received a copy of the GNU Affero General Public License
# along with the PPL; if not, see <https://www.gnu.org/licenses/>.

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu

source_dir=$(CDPATH= cd "$(dirname "$0")" && pwd)
driver=$source_dir/../test-driver
wrapper=$source_dir/ppl_test_driver.sh
work_dir=${TMPDIR:-/tmp}/ppl-check-noisy-driver.$$
mkdir -m 700 "$work_dir"
trap 'check_status=$?; trap - 0 1 2 3 15; rm -rf "$work_dir"; exit "$check_status"' 0
trap 'exit 1' 1 2 3 15

fail() {
  echo "noisy test driver: $*" >&2
  exit 1
}

# Isolate every invocation from the settings used for this regression test.
with_mode() (
  mode=$1
  shift
  unset PPL_NOISY_TESTS PPL_VERY_NOISY_TESTS
  case $mode in
    quiet) ;;
    noisy) PPL_NOISY_TESTS=1; export PPL_NOISY_TESTS ;;
    empty) PPL_NOISY_TESTS=; export PPL_NOISY_TESTS ;;
    zero) PPL_NOISY_TESTS=0; export PPL_NOISY_TESTS ;;
    very) PPL_VERY_NOISY_TESTS=1; export PPL_VERY_NOISY_TESTS ;;
    very_empty) PPL_VERY_NOISY_TESTS=; export PPL_VERY_NOISY_TESTS ;;
    both)
      PPL_NOISY_TESTS=1
      PPL_VERY_NOISY_TESTS=1
      export PPL_NOISY_TESTS PPL_VERY_NOISY_TESTS
      ;;
    *) fail "unknown mode: $mode" ;;
  esac
  "$@"
)

cat >"$work_dir/fixture" <<'EOF'
#!/bin/sh
fixture_status=$1
shift
echo 'fixture standard output'
echo 'fixture standard error' >&2
printf 'fixture argument: <%s>\n' "$@"
exit "$fixture_status"
EOF
echo 'unrelated log must not be replayed' >"$work_dir/decoy log"

check_result() {
  case_name=$1
  test_status=$2
  expected_failure=$3
  expected_result=$4
  shift 4
  for case_mode in quiet noisy empty zero very very_empty both; do
    case_dir=$work_dir/$case_name-$case_mode
    mkdir "$case_dir"
    if with_mode "$case_mode" /bin/sh "$driver" \
      --test-name fixture --log-file "$case_dir/reference log" \
      --trs-file "$case_dir/reference.trs" \
      --expect-failure "$expected_failure" "$@" \
      -- /bin/sh "$work_dir/fixture" "$test_status" \
      --log-file "$work_dir/decoy log" \
      >"$case_dir/reference console" 2>&1; then
      reference_status=0
    else
      reference_status=$?
    fi
    if with_mode "$case_mode" /bin/sh "$wrapper" /bin/sh "$driver" \
      --test-name fixture --log-file "$case_dir/wrapped log" \
      --trs-file "$case_dir/wrapped.trs" \
      --expect-failure "$expected_failure" "$@" \
      -- /bin/sh "$work_dir/fixture" "$test_status" \
      --log-file "$work_dir/decoy log" \
      >"$case_dir/wrapped console" 2>&1; then
      wrapped_status=0
    else
      wrapped_status=$?
    fi
    test "$reference_status" -eq 0 \
      || fail "$case_name/$case_mode: original driver failed"
    test "$wrapped_status" -eq "$reference_status" \
      || fail "$case_name/$case_mode: driver status changed"
    $GREP "^:test-result: $expected_result\$" "$case_dir/reference.trs" \
      >/dev/null || fail "$case_name/$case_mode: unexpected reference result"
    cmp "$case_dir/reference.trs" "$case_dir/wrapped.trs" \
      || fail "$case_name/$case_mode: test metadata changed"
    cmp "$case_dir/reference log" "$case_dir/wrapped log" \
      || fail "$case_name/$case_mode: captured output changed"
    cat <"$case_dir/reference console" >"$case_dir/expected console"
    if test "$case_mode" != quiet; then
      cat <"$case_dir/reference log" >>"$case_dir/expected console"
    fi
    cmp "$case_dir/expected console" "$case_dir/wrapped console" \
      || fail "$case_name/$case_mode: console output changed"
  done
}

check_result pass 0 no PASS
check_result fail 1 no FAIL
check_result skip 77 no SKIP
check_result error 99 no ERROR
check_result xpass 0 yes XPASS
check_result xfail 1 yes XFAIL
check_result soft_error 99 no FAIL --enable-hard-errors no

# A driver error must retain its status without exposing a previous log.
check_driver_failure() {
  failure_name=$1
  expected_status=$2
  shift 2
  if with_mode noisy "$@" >"$work_dir/reference failure" 2>&1; then
    reference_status=0
  else
    reference_status=$?
  fi
  if with_mode noisy /bin/sh "$wrapper" "$@" \
    >"$work_dir/wrapped failure" 2>&1; then
    wrapped_status=0
  else
    wrapped_status=$?
  fi
  test "$reference_status" -eq "$expected_status" \
    || fail "$failure_name: unexpected reference status"
  test "$wrapped_status" -eq "$reference_status" \
    || fail "$failure_name: driver error status changed"
  cmp "$work_dir/reference failure" "$work_dir/wrapped failure" \
    || fail "$failure_name: driver error output changed"
}

check_driver_failure invalid_options 2 /bin/sh "$driver" \
  --test-name fixture --log-file "$work_dir/decoy log" \
  --trs-file "$work_dir/invalid.trs" --invalid-option

cat >"$work_dir/failing driver" <<'EOF'
#!/bin/sh
echo 'driver failure diagnostic' >&2
exit 23
EOF
check_driver_failure failed_driver 23 /bin/sh "$work_dir/failing driver" \
  --log-file "$work_dir/decoy log"

echo 'noisy test driver: passed'
