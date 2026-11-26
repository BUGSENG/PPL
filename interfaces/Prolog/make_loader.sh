#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.

# Generate a loader relative to its installed data directory. Read the actual
# platform module filename from build metadata; installed .la files are unused.
set -eu
test "$#" -eq 4 || { echo "Usage: $0 TEMPLATE DATADIR PKGLIBDIR ARCHIVE" >&2; exit 1; }
template=$1
data_directory=$2
library_directory=$3
archive=$4
module=$(sed -n "s/^dlname='\\([^']*\\)'$/\\1/p" "$archive")
case $module in
  ''|*/*|*\\*) echo "Missing shared module filename in $archive" >&2; exit 1 ;;
esac
case $data_directory:$library_directory in
  /*:/*) ;;
  *) echo "Loader installation directories must be absolute" >&2; exit 1 ;;
esac
relative=$(printf '%s\n' "$data_directory" "$library_directory" | awk '
  function components(path, result, parts, n, i, count) {
    n = split(path, parts, "/"); count = 0
    for (i = 1; i <= n; ++i) {
      if (parts[i] == "" || parts[i] == ".") continue
      if (parts[i] == "..") { if (count) --count }
      else result[++count] = parts[i]
    }
    return count
  }
  NR == 1 { nf = components($0, from) }
  NR == 2 {
    nt = components($0, to)
    common = 0
    while (common < nf && common < nt && from[common+1] == to[common+1]) ++common
    path = ""
    for (i = common; i < nf; ++i) path = path "../"
    for (i = common+1; i <= nt; ++i) path = path to[i] "/"
    print path
  }
  END { if (NR != 2) exit 1 }
')
# A Prolog quoted atom escapes backslashes and doubles single quotes.
ppl_loader_module=$(printf '%s\n' "$relative$module" | sed -e 's/\\/\\\\/g' -e "s/'/''/g")
export ppl_loader_module
awk '
  {
    marker = "@PPL_RELATIVE_MODULE@"
    at = index($0, marker)
    if (at) print substr($0, 1, at-1) ENVIRON["ppl_loader_module"] substr($0, at+length(marker))
    else print
  }
' "$template"
