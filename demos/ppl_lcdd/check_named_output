#!/bin/sh
# Check named-input output routing in both lcdd modes.
# Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
# The PPL is free software; you can redistribute it and/or modify it under
# the terms of the GNU Affero General Public License as published by the Free
# Software Foundation; version 3 of the License only. The PPL is distributed WITHOUT ANY WARRANTY; without
# even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
# PURPOSE. See the GNU Affero General Public License for more details.
# You should have received a copy of the GNU Affero General Public License along
# with the PPL; see the file COPYING. If not, see <https://www.gnu.org/licenses/>.

set -eu
LC_ALL=C
export LC_ALL

case $PPL_LCDD_MODE in file|directory) ;; *) exit 1 ;; esac
testdir=$(pwd)
workdir="$testdir/check named output.$$"
(umask 077 && mkdir "$workdir") || exit 1
# Solaris rm refuses to remove a directory containing the current directory.
trap 'cd "$testdir" && rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
mkdir "$workdir/input files" "$workdir/default output" "$workdir/explicit output"
input="$workdir/input files/named input.ine"
second="$workdir/input files/second input.ine"
cp "$PPL_LCDD_SRCDIR/examples/cube3.ine" "$input"
cp "$input" "$second"
cd "$workdir/default output"
"$PPL_LCDD" "$input" >"$workdir/default stdout"
if test "$PPL_LCDD_MODE" = file; then
  test -s "$workdir/default stdout"
  test ! -e 'named input.ine.out'
  reference="$workdir/default stdout"
  "$PPL_LCDD" -o "$workdir/explicit output/named result.out" "$input" \
    >"$workdir/explicit stdout"
  test ! -s "$workdir/explicit stdout"
  cmp "$reference" "$workdir/explicit output/named result.out"
else
  test ! -s "$workdir/default stdout"
  reference="$workdir/default output/named input.ine.out"
  test -s "$reference"
  "$PPL_LCDD" -o "$workdir/explicit output" "$input" \
    >"$workdir/explicit stdout"
  test ! -s "$workdir/explicit stdout"
  cmp "$reference" "$workdir/explicit output/named input.ine.out"
  # Multiple input files exercise the thread-pool routing too.
  mkdir "$workdir/multiple default" "$workdir/multiple explicit"
  cd "$workdir/multiple default"
  "$PPL_LCDD" "$input" "$second" >"$workdir/multiple default stdout"
  test ! -s "$workdir/multiple default stdout"
  cmp "$reference" 'named input.ine.out'
  cmp "$reference" 'second input.ine.out'
  "$PPL_LCDD" -o "$workdir/multiple explicit" "$input" "$second" \
    >"$workdir/multiple explicit stdout"
  test ! -s "$workdir/multiple explicit stdout"
  cmp "$reference" "$workdir/multiple explicit/named input.ine.out"
  cmp "$reference" "$workdir/multiple explicit/second input.ine.out"

  case $(uname -s) in
    MINGW*|MSYS*|CYGWIN*) ;;
    *)
  # A POSIX backslash belongs to the basename, not to its directory.
  # Use two distinct inputs that the former separator scan conflated.
  backslash="$workdir/input files/left\right.ine"
  plain="$workdir/input files/right.ine"
  cp "$input" "$backslash"
  cp "$input" "$plain"
  long_name=$(printf '%0200d' 0).ine
  cp "$input" "$workdir/input files/$long_name"
  mkdir "$workdir/native default" "$workdir/native explicit"
  cd "$workdir/native default"
  "$PPL_LCDD" -o '' "$backslash" "$plain" \
    "$workdir/input files/$long_name" >"$workdir/native stdout"
  test ! -s "$workdir/native stdout"
  cmp "$reference" 'left\right.ine.out'
  cmp "$reference" 'right.ine.out'
  cmp "$reference" "$long_name.out"
  "$PPL_LCDD" -o "$workdir/native explicit/" "$backslash" "$plain" \
    >"$workdir/native explicit stdout"
  test ! -s "$workdir/native explicit stdout"
  cmp "$reference" "$workdir/native explicit/left\right.ine.out"
  cmp "$reference" "$workdir/native explicit/right.ine.out"
    ;;
  esac
fi
cmp "$PPL_LCDD_SRCDIR/examples/cube3.ine" "$input"
cmp "$input" "$second"
echo 'Named-input output routing passed.'
