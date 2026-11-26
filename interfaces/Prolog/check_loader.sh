#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
set -eu
work=loader-layout-$$
mkdir "$work"
trap 'rm -rf "$work"' 0
trap 'exit 1' 1 2 3 15
printf '%s\n' '@PPL_RELATIVE_MODULE@' >"$work/template"
check() {
  from=$1 to=$2 module=$3 expected=$4
  printf "dlname='%s'\n" "$module" >"$work/module.la"
  "$SHELL" "$srcdir/make_loader.sh" "$work/template" "$from" "$to" "$work/module.la" >"$work/result"
  printf '%s\n' "$expected" >"$work/expected"
  cmp "$work/result" "$work/expected"
}
check /usr/share/ppl /usr/lib/ppl libppl.so ../../lib/ppl/libppl.so
check '/opt/ppl space/share/ppl' '/opt/ppl space/lib/aarch64/ppl' libppl.dylib ../../lib/aarch64/ppl/libppl.dylib
check /a/./b/../share/ppl /a/lib/x/../ppl ppl.dll ../../lib/ppl/ppl.dll
check /ppl /ppl same.so same.so
check / /a/b module.so a/b/module.so
check /a/share/ppl "/a/lib odd's & files/ppl" libppl.so "../../lib odd''s & files/ppl/libppl.so"
printf "dlname=''\n" >"$work/module.la"
if "$SHELL" "$srcdir/make_loader.sh" "$work/template" /a /b "$work/module.la" >"$work/result" 2>"$work/error"; then
  echo 'Static-only archive accepted as a shared module' >&2; exit 1
fi
printf "dlname='module.so'\n" >"$work/module.la"
if "$SHELL" "$srcdir/make_loader.sh" "$work/template" relative /b "$work/module.la" >"$work/result" 2>"$work/error"; then
  echo 'Relative installation directory accepted' >&2; exit 1
fi
