#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

# Exercise real archive/compression rules with different input metadata.
# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu
if test "${DOC_TAR-no}" = no || ! command -v gzip >/dev/null 2>&1; then
  echo "GNU tar or gzip is unavailable"
  exit 77
fi
archive_script=`cd "$srcdir" && pwd`/make_archive.sh
work=reproducible-docs-$$
mkdir "$work"
trap 'rm -rf "$work"' 0
trap 'exit 1' 1 2 3 15
work=`cd "$work" && pwd`
long_name=abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz.html
for variant in first second; do
  mkdir "$work/$variant"
  (
    cd "$work/$variant"
    if test "$variant" = first; then
      umask 077
      mkdir manual
      printf 'page z\n' > manual/z.html
      printf 'page a\n' > manual/a.html
      timestamp=200101010000
      zone=Pacific/Honolulu
    else
      umask 002
      mkdir manual
      printf 'page a\n' > manual/a.html
      printf 'page z\n' > manual/z.html
      timestamp=200202020000
      zone=Asia/Tokyo
    fi
    printf 'long filename\n' > "manual/$long_name"
    touch -t "$timestamp" manual/* manual
    printf 'PostScript payload\n' > "$variant.ps"
    touch -t "$timestamp" "$variant.ps"
    "$MAKE" -f "$abs_builddir/Makefile" "$variant.ps.gz"
    # Override hostile tool defaults as well as varying timezone and umask.
    SOURCE_DATE_EPOCH=1609459200 TZ=$zone TAR_OPTIONS=--exclude=a.html \
      GZIP=-1 "$SHELL" "$archive_script" "$DOC_TAR" manual manual.tar.gz
    SOURCE_DATE_EPOCH=1609459200 TZ=$zone \
      "$SHELL" "$archive_script" "$DOC_TAR" manual manual.tar
    gzip -dc manual.tar.gz > unpacked.tar
    cmp manual.tar unpacked.tar
    "$DOC_TAR" -xf manual.tar.gz
    test "`cat manual/a.html`" = 'page a'
    test "`cat manual/z.html`" = 'page z'
    test "`cat "manual/$long_name"`" = 'long filename'
    LC_ALL=C TZ=UTC "$DOC_TAR" --numeric-owner --full-time -tvf manual.tar \
      > listing
    test "`$GREP -c ' 0/0 ' listing`" = 4
    test "`$GREP -c '2021-01-01 00:00:00' listing`" = 4
  )
done
cmp "$work/first/manual.tar.gz" "$work/second/manual.tar.gz"
cmp "$work/first/manual.tar" "$work/second/manual.tar"
# The actual PostScript compression rule must omit input names and mtimes.
cmp "$work/first/first.ps.gz" "$work/second/second.ps.gz"
# Invalid epochs and tar failures must preserve an existing valid output.
for epoch in -1 invalid 1.5 ''; do
  if (cd "$work/first" && SOURCE_DATE_EPOCH=$epoch \
      "$SHELL" "$archive_script" "$DOC_TAR" manual manual.tar.gz); then
    echo "invalid SOURCE_DATE_EPOCH accepted: $epoch" >&2
    exit 1
  fi
  cmp "$work/first/manual.tar.gz" "$work/second/manual.tar.gz"
done
if (cd "$work/first" && SOURCE_DATE_EPOCH=1609459200 \
    "$SHELL" "$archive_script" "$DOC_TAR" missing manual.tar.gz); then
  echo "missing input accepted" >&2
  exit 1
fi
cmp "$work/first/manual.tar.gz" "$work/second/manual.tar.gz"
# Compression failures also must not overwrite the valid archive.
mkdir "$work/fail-bin"
printf '#!/bin/sh\nexit 1\n' > "$work/fail-bin/gzip"
chmod +x "$work/fail-bin/gzip"
if (cd "$work/first" && PATH="$work/fail-bin:$PATH" \
    SOURCE_DATE_EPOCH=1609459200 \
    "$SHELL" "$archive_script" "$DOC_TAR" manual manual.tar.gz); then
  echo "gzip failure ignored" >&2
  exit 1
fi
cmp "$work/first/manual.tar.gz" "$work/second/manual.tar.gz"
# With no epoch provided, archive timestamps have a fixed epoch-zero default.
for variant in first second; do
  (cd "$work/$variant" && unset SOURCE_DATE_EPOCH && \
    "$SHELL" "$archive_script" "$DOC_TAR" manual default.tar.gz)
done
cmp "$work/first/default.tar.gz" "$work/second/default.tar.gz"
