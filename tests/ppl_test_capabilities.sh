#!/bin/sh
# Preserve explicit capability gaps without changing test assertions.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
if test "$#" -lt 6 || test "$5" != --; then
  echo "ppl_test_capabilities.sh: expected unwind allocation manifest test-id -- command [args]" >&2
  exit 99
fi
unwind=$1
allocation=$2
manifest=$3
identity=$4
shift 5
# Validate both probe results before considering a skip. A malformed second
# capability must not be concealed by an unavailable first capability.
case $unwind in
  yes|no|unknown|not-needed) ;;
  *) echo "Invalid C++ unwind capability: $unwind" >&2; exit 99 ;;
esac
case $allocation in
  yes|no|unknown|not-needed) ;;
  *) echo "Invalid shared-allocation capability: $allocation" >&2; exit 99 ;;
esac
awk_command=${AWK:-awk}
requirements=`"$awk_command" -v identity="$identity" '
  /^[[:space:]]*#/ || NF == 0 { next }
  NF != 3 || $2 !~ /^(yes|no)$/ || $3 !~ /^(yes|no)$/ { invalid = 1; next }
  seen[$1]++ { invalid = 1 }
  $1 == identity { result = $2 " " $3 }
  END {
    if (invalid) exit 2
    if (result == "") result = "no no"
    print result
  }
' "$manifest"` || {
  echo "Cannot read a valid test capability inventory: $manifest" >&2
  exit 99
}
case $requirements:$unwind in
  'yes '*:no|'yes '*:unknown)
    echo "SKIP: $identity: C++ exception vector-register check: $unwind (see README.configure.md)"
    exit 77 ;;
esac
case $requirements:$allocation in
  *' yes':no|*' yes':unknown)
    echo "SKIP: $identity: shared C++ allocation-interception check: $allocation (see README.configure.md)"
    exit 77 ;;
esac
exec "$@"
