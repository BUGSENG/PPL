#!/usr/bin/perl
# Regression tests for devtools/git2cl skipped-entry cleanup.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

use strict;
use warnings;
use FindBin;
use File::Temp qw(tempfile);
use IPC::Open3 qw(open3);
use Symbol qw(gensym);
use Test::More;

my $converter = shift @ARGV || "$FindBin::Bin/../devtools/git2cl";
die "Unexpected arguments\n" if @ARGV;
local $ENV{LC_ALL} = 'C';

sub convert {
    my ($input) = @_;
    my ($fixture, $filename) = tempfile(UNLINK => 1);
    print {$fixture} $input or die "Cannot write log fixture: $!\n";
    seek($fixture, 0, 0) or die "Cannot rewind log fixture: $!\n";
    my $error = gensym;
    my $pid = open3('<&' . fileno($fixture), my $reader, $error,
                    $^X, $converter);
    local $/;
    my $output = <$reader> // '';
    my $diagnostic = <$error> // '';
    close $reader;
    close $error;
    waitpid($pid, 0);
    my $status = $?;
    close $fixture;
    is($status, 0, 'converter exits successfully');
    is($diagnostic, '', 'converter has no diagnostics');
    return $output;
}

sub ordinary {
    my ($number, $subject, $author) = @_;
    return 'commit ' . ($number x 40) . "\nAuthor: $author\n"
        . "Date:   Sat Oct 24 12:00:00 2026 +0200\n\n"
        . "    $subject\n\n1\t0\tfile$number.cc\n\n";
}

sub merge_entry {
    my ($number) = @_;
    return 'commit ' . ($number x 40)
        . "\nMerge: aaaaaaa bbbbbbb\n"
        . "Author: Merge Author <merge\@example.test>\n"
        . "Date:   Sat Oct 24 13:00:00 2026 +0200\n\n"
        . "    Merge branch 'topic$number'.\n\n";
}

my $alice = 'Alice Example <alice@example.test>';
my $bob = 'Bob Example <bob@example.test>';
my $first = ordinary(1, 'Keep ordinary first.', $alice);
my $second = ordinary(2, 'Keep ordinary second.', $bob);
my $first_output = "2026-10-24  $alice\n\n"
    . "\t* file1.cc: Keep ordinary first.\n\n";
my $second_output = "2026-10-24  $bob\n\n"
    . "\t* file2.cc: Keep ordinary second.\n\n";
my $merge = merge_entry(3);
my $other_merge = merge_entry(4);

for my $case (
    ['ordinary entries', $first . $second, $first_output . $second_output],
    ['leading merge', $merge . $first, $first_output],
    ['consecutive merges', $merge . $other_merge . $first, $first_output],
    ['middle merge', $first . $merge . $second,
     $first_output . $second_output],
    ['trailing merge', $first . $merge, $first_output],
    ['only merge', $merge, '']) {
    is(convert($case->[1]), $case->[2], $case->[0]);
}

# The existing skip rule also applies to a later line of an entry's message.
my $partial = 'commit ' . ('5' x 40)
    . "\nAuthor: Merge Author <merge\@example.test>\n"
    . "Date:   Sat Oct 24 13:00:00 2026 +0200\n\n"
    . "    Discard this prefix with the skipped entry.\n"
    . "    Merge branch later message line.\n\n";
is(convert($partial . $second), $second_output,
   'skipped partial comment does not leak into the following entry');

done_testing();
