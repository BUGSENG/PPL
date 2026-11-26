#!/bin/sh
# Display requested noisy output without changing Automake's test results.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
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
# along with this program; if not, see <https://www.gnu.org/licenses/>.

if test "$#" -lt 2; then
  echo "Usage: $0 SHELL TEST-DRIVER [TEST-DRIVER-OPTIONS]" >&2
  exit 2
fi
driver_shell=$1
driver=$2
shift 2

# Match the tests' getenv() checks: even an empty value enables output.
if test -z "${PPL_NOISY_TESTS+set}${PPL_VERY_NOISY_TESTS+set}"; then
  exec "$driver_shell" "$driver" "$@"
fi

log_file=
find_log_file ()
{
  while test "$#" -gt 0; do
    case $1 in
      --log-file)
        test "$#" -ge 2 || break
        log_file=$2
        shift 2 ;;
      --test-name|--trs-file|--expect-failure|--color-tests|\
      --collect-skipped-logs|--enable-hard-errors)
        test "$#" -ge 2 || break
        shift 2 ;;
      *) break ;;
    esac
  done
}
find_log_file "$@"

"$driver_shell" "$driver" "$@"
driver_status=$?
# Test failures are recorded in .trs files; the driver itself still succeeds.
# A driver error must not cause an old log to be displayed as a new result.
if test "$driver_status" -eq 0 && test -n "$log_file" && test -r "$log_file"; then
  cat < "$log_file"
fi
exit "$driver_status"
