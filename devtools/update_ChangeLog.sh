#!/bin/sh
# Copyright (C) 2001-2010 Roberto Bagnara
# Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
#
# This file is free software; as a special exception the author gives
# unlimited permission to copy and/or distribute it, with or without
# modifications, as long as this notice is preserved.
#
# This program is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
# implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
# PURPOSE.

# Generate ChangeLog.new in the current directory from an explicit Git range.
set -eu

if [ "$#" -ne 1 ]; then
    printf 'Usage: %s REVISION_RANGE\n' "$0" >&2
    exit 1
fi

script_dir=$(CDPATH= cd -- "$(dirname "$0")" && pwd)
output=./ChangeLog.new
if [ -L "$output" ] || { [ -e "$output" ] && [ ! -f "$output" ]; }; then
    printf 'Refusing to replace a non-regular output: %s\n' "$output" >&2
    exit 1
fi

temporary=$(mktemp -d './.ppl-changelog.XXXXXX')
trap 'rm -rf "$temporary"' 0
trap 'exit 1' 1 2 3 15

export LC_ALL=C
git -C "$script_dir" log --no-merges --pretty=medium --date=default \
    --no-decorate --no-color --no-notes --no-show-signature \
    --no-ext-diff --no-textconv --numstat --summary \
    --end-of-options "$1" -- > "$temporary/git.log"

if [ -f "$output" ]; then
    cp -p "$output" "$temporary/ChangeLog.new"
fi
perl "$script_dir/git2cl.pl" < "$temporary/git.log" > "$temporary/ChangeLog.new"
if [ ! -s "$temporary/ChangeLog.new" ]; then
    printf 'The revision range produced no ChangeLog entries: %s\n' "$1" >&2
    exit 1
fi

mv -f "$temporary/ChangeLog.new" "$output"
