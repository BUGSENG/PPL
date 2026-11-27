#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.
#
# Pinned external source (Lutin distribution, not standalone NewPolka2.1.0c):
# https://www-verimag.imag.fr/DIST-TOOLS/SYNCHRONE/pool/lutin.v2.71.15.tgz
# SHA256 479aa7d8a10735afaaf9a7b5794bd2df4047f5829c32a6e0388591d7a7debe4d
# Build the pinned Lutin Polka C/GMP core for an optional developer tool.
# The sibling patch removes its OCaml-only exhaustion hook.
set -eu
if test "$#" -ne 4; then
  echo "Usage: $0 ARCHIVE WORKDIR PREFIX GMP_PREFIX" >&2
  exit 1
fi
archive=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
work=$2
prefix=$3
gmp_prefix=$4
support=$(CDPATH= cd "$(dirname "$0")" && pwd)
: "${CC:=cc}"
: "${CFLAGS:=-O2 -g -std=c18}"
: "${CPPFLAGS:=}"
: "${AR:=ar}"
if command -v sha256sum >/dev/null 2>&1; then
  line=$(sha256sum "$archive")
elif command -v shasum >/dev/null 2>&1; then
  line=$(shasum -a 256 "$archive")
else
  echo 'A SHA256 utility is required to verify the pinned archive.' >&2
  exit 1
fi
actual=${line%% *}
expected=479aa7d8a10735afaaf9a7b5794bd2df4047f5829c32a6e0388591d7a7debe4d
test "$actual" = "$expected" || {
  echo "Standalone Polka archive SHA256 mismatch: $actual" >&2
  exit 1
}
test ! -e "$work" || { echo "Work directory already exists: $work" >&2; exit 1; }
mkdir -p "$work"
work=$(CDPATH= cd "$work" && pwd)
mkdir -p "$prefix/include/polka" "$prefix/lib" "$prefix/share/doc/polka-standalone"
prefix=$(CDPATH= cd "$prefix" && pwd)
tar -xzf "$archive" -C "$work"
source=$work/lutin.v2.71.15
patch -f -p1 -d "$source" <"$support/standalone-polka-c.patch"
mkdir "$work/objects"
for module in polka_c internal bit satmat cherni vector_c matrix_c poly_c; do
  # As in configure, compiler/flag variables are whitespace-separated words.
  $CC $CPPFLAGS $CFLAGS -DPOLKA_NUM=3 -I"$source/lib/polka" \
    -I"$gmp_prefix/include" -c "$source/lib/polka/$module.c" \
    -o "$work/objects/$module.o"
done
$AR rcs "$prefix/lib/libpolkag.a" "$work/objects/"*.o
for header in "$source/lib/polka/"*.h; do
  test "${header##*/}" != polka_caml.h || continue
  cp "$header" "$prefix/include/polka/"
done
cp "$source/LICENSE" "$prefix/share/doc/polka-standalone/LICENSE.Lutin"
cp "$support/../COPYING.LGPL-2.1" "$prefix/share/doc/polka-standalone/LICENSE.Polka"
printf '%s\n' "Built C/GMP-only Polka from Lutin2.71.15." \
  "Source SHA256: $actual" "Compiler: $CC" "CFLAGS: $CFLAGS" \
  "CPPFLAGS: $CPPFLAGS" "Prefix: $prefix"
