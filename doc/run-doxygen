#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

set -eu
tool=$1
shift
version=`"$tool" --version` || {
  echo 'Doxygen 1.18.0 or later is required to regenerate manuals.' >&2
  exit 1
}
if ! printf '%s\n' "$version" | awk '
  NR == 1 {
    n = split($1, v, ".")
    exit !(n >= 2 && v[1] ~ /^[0-9]+$/ && v[2] ~ /^[0-9]+$/ &&
           (v[1] > 1 || (v[1] == 1 && v[2] >= 18)))
  }'; then
  echo "Doxygen 1.18.0 or later is required; found $version." >&2
  exit 1
fi
# Doxygen 1.18 uses fixed citation scratch names in OUTPUT_DIRECTORY.
# The manuals share this build directory, so serialize Doxygen itself;
# compilation and TeX can still run in parallel. Keep the advisory lock
# open in the child too, so interruption cannot release it prematurely.
exec "${PERL:-perl}" -MFcntl=:flock,F_SETFD -e '
    use strict;
    use warnings;
    open my $lock, ">>", ".ppl-doxygen.lock" or die "Doxygen lock: $!\n";
    flock($lock, LOCK_EX) or die "Doxygen lock: $!\n";
    fcntl($lock, F_SETFD, 0) or die "Doxygen lock inheritance: $!\n";
    $| = 1;
    defined(my $pid = open(my $output, "-|")) or die "Run Doxygen: $!\n";
    if (!$pid) {
        open STDERR, ">&", STDOUT or die "Doxygen diagnostics: $!\n";
        exec @ARGV or die "Run Doxygen: $!\n";
    }
    my $error = 0;
    while (my $line = <$output>) {
        print $line;
        $error = 1 if $line =~ /^\s*error:/;
    }
    close $output;
    my $status = $?;
    exit(128 + ($status & 127)) if $status & 127;
    exit($status >> 8) if $status;
    if ($error) {
        print STDERR "Doxygen reported an error despite its successful exit status.\n";
        exit 1;
    }
' -- "$tool" "$@"
