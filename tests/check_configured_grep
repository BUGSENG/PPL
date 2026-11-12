#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
set -eu
case ${PYTHON3-no} in ''|no) echo 'SKIP: configured-matcher source check needs Python 3'; exit 77 ;; esac
set --
if test "${PPL_GREP_CHECK_DOCUMENTATION-yes}" = no; then
  set -- --without-documentation
fi
exec "$PYTHON3" "$PPL_GREP_SOURCE_ROOT/tests/configured_grep.py" "$PPL_GREP_SOURCE_ROOT" "$@"
