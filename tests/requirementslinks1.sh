#!/bin/sh
# Check requirement publication links without a mandatory Python dependency.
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


if ! command -v python3 >/dev/null 2>&1; then
  echo "Python 3 is unavailable: skipping requirement-link tests."
  exit 77
fi

if test -n "${srcdir-}"; then
  requirements_test_dir=$srcdir
else
  requirements_test_dir=$(dirname "$0")
fi

PYTHONDONTWRITEBYTECODE=1
export PYTHONDONTWRITEBYTECODE
exec python3 "$requirements_test_dir/../doc/requirements/test_requirement_links.py"
