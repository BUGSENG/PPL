#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

# Create documentation .tar or .tar.gz files without host/build metadata.
set -eu
if test "$#" != 3; then
  echo "usage: $0 DOC_TAR INPUT OUTPUT.tar[.gz]" >&2
  exit 1
fi
doc_tar=$1
input=$2
output=$3
if test "$doc_tar" = no || test -z "$doc_tar"; then
  echo "$0: documentation archives require GNU tar; set DOC_TAR to its path" >&2
  exit 1
fi
epoch=${SOURCE_DATE_EPOCH-0}
case $epoch in
  ''|*[!0-9]*)
    echo "$0: SOURCE_DATE_EPOCH must be a nonnegative integer" >&2
    exit 1 ;;
esac
case $output in
  *.tar|*.tar.gz) ;;
  *) echo "$0: output must end in .tar or .tar.gz" >&2; exit 1 ;;
esac
LC_ALL=C
TZ=UTC
export LC_ALL TZ
unset TAR_OPTIONS GZIP
# Do not pipe tar into gzip: a failed tar must not produce a successful,
# partial archive.  Publish only after both commands have succeeded.
tar_tmp=$output.$$.tar-tmp
gzip_tmp=$output.$$.gz-tmp
trap 'rm -f "$tar_tmp" "$gzip_tmp"' 0
trap 'exit 1' 1 2 3 15
"$doc_tar" --sort=name --format=posix \
  --exclude='*.map' \
  --pax-option=exthdr.name=%d/PaxHeaders/%f,delete=atime,delete=ctime \
  --mtime="@$epoch" --owner=0 --group=0 --numeric-owner \
  --mode=u=rw,go=r,a+X -cf "$tar_tmp" -- "$input"
case $output in
  *.gz)
    gzip -n --best -c < "$tar_tmp" > "$gzip_tmp"
    mv -f "$gzip_tmp" "$output" ;;
  *) mv -f "$tar_tmp" "$output" ;;
esac
