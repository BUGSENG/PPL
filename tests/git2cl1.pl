#!/usr/bin/perl
# Regression tests for devtools/git2cl.pl parsing and formatting.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

use strict;
use warnings;
use FindBin;
use Cwd qw(abs_path getcwd);
use File::Copy qw(copy);
use File::Path qw(make_path);
use File::Temp qw(tempdir tempfile);
use IPC::Open3 qw(open3);
use Symbol qw(gensym);
use Test::More;
use Text::Tabs qw(expand);

my $converter = shift @ARGV || "$FindBin::Bin/../devtools/git2cl.pl";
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

my $no_files = 'commit ' . ('6' x 40) . "\nAuthor: $alice\n"
    . "Date:   Sat Oct 24 13:00:00 2026 +0200\n\n"
    . "    Keep the commit with no changed files.\n\n";
my $after_no_files = convert($no_files . $second);
like($after_no_files, qr/\A2026-10-24  \Q$alice\E\n\n[^\n]*Keep the commit with no changed files\./,
     'a zero-file commit retains its author and message');
like($after_no_files, qr/\Q$second_output\E\z/,
     'a zero-file commit leaves the following commit and its path intact');
is(() = $after_no_files =~ /file2\.cc/g, 1,
   'the following path belongs to only one entry');

my $eof_files = $second;
$eof_files =~ s/\n\n\z/\n/;
is(convert($eof_files), $second_output,
   'a final file list is emitted at EOF without a trailing blank line');
my $eof_zero_files = convert($no_files);
like($eof_zero_files, qr/Keep the commit with no changed files\./,
     'a final zero-file commit is emitted at EOF');

my $no_message = 'commit ' . ('8' x 40) . "\nAuthor: $bob\n"
    . "Date:   Sat Oct 24 14:00:00 2026 +0200\n\n"
    . "-\t-\timage.png\n create mode 100644 image.png\n";
is(convert($no_message), "2026-10-24  $bob\n\n"
   . "\t* image.png: [no log message]\n\n",
   'a file list directly after headers is retained for an empty log message');

my $long_path = 'src/' . ('nested_directory/' x 5) . 'long name.cc';
my $long_uri = 'https://example.test/' . ('documentation/' x 5) . 'reference';
my $reflow = 'Words in this paragraph and list item can be wrapped at spaces.';
my @body = (
    'Preserve the structure of this log.',
    '',
    "$reflow $reflow First paragraph ends.",
    '',
    'Second paragraph begins.',
    '',
    "- First list item. $reflow $reflow",
    '- Second list item.',
    '1. Numbered list item.',
    '',
    '    keep  explicit preformatted spacing',
    '',
    "$long_uri $reflow $reflow",
);
my $formatted = 'commit ' . ('7' x 40) . "\nAuthor: $alice\n"
    . "Date:   Sat Oct 24 13:00:00 2026 +0200\n\n"
    . join('', map { "    $_\n" } @body)
    . "\n1\t0\t$long_path\n2\t0\tshort_name.cc\n";
my $wrapped = convert($formatted);
like($wrapped, qr/\Q$long_path\E/, 'an overwide file path stays intact');
like($wrapped, qr/\bshort_name\.cc\b/, 'the following short path survives');
like($wrapped, qr/\Q$long_uri\E/, 'an overwide URI stays intact');
like($wrapped, qr/First\s+paragraph\s+ends\.\n[ \t]*\n[ \t]+Second paragraph begins\./,
     'a blank line separates paragraphs');
like($wrapped, qr/^[ \t]+- First list item\./m, 'a bulleted list starts on its own line');
like($wrapped, qr/^[ \t]+- Second list item\./m, 'a second bullet starts on its own line');
like($wrapped, qr/^[ \t]+1\. Numbered list item\./m,
     'a numbered item starts on its own line');
like(expand($wrapped), qr/^ {12,}keep  explicit preformatted spacing$/m,
     'preformatted text retains indentation and spacing');

my @overwide = grep { length(expand($_)) > 79 } split /\n/, $wrapped;
my @overwide_tokens = map {
    s/^\s*(?:\*\s+)?//;
    s/[:,]?\s*\z//;
    $_;
} @overwide;
is_deeply([sort @overwide_tokens], [sort ($long_path, $long_uri)],
          'only indivisible tokens exceed 79 display columns');

# The wrapper is a maintainer tool and is only present in a Git checkout.
SKIP: {
    my $wrapper = "$FindBin::Bin/../devtools/update_ChangeLog.sh";
    skip 'ChangeLog wrapper is absent from this source archive', 1
        unless -f $wrapper;

    subtest 'wrapper publishes only a complete ChangeLog' => sub {
        my $sandbox = abs_path(tempdir('ppl changelog.XXXXXX', TMPDIR => 1,
                                       CLEANUP => 1));
        my $tools = "$sandbox/source tree/devtools";
        my $bin = "$sandbox/bin";
        my $output = "$sandbox/output";
        make_path($tools, $bin, $output);
        copy($wrapper, "$tools/update_ChangeLog.sh") or die "Cannot copy wrapper: $!\n";
        copy($converter, "$tools/git2cl.pl") or die "Cannot copy converter: $!\n";

        open my $fixture, '>', "$sandbox/log" or die $!;
        print {$fixture} $second or die $!;
        close $fixture or die $!;

        open my $git, '>', "$bin/git" or die $!;
        print {$git} <<'FAKE_GIT';
#!/bin/sh
test "$1" = -C && test "$2" = "$PPL_CHANGELOG_TEST_TOOLS" &&
    test "$3" = log || exit 10
for argument do
    if test "$argument" = 'release..HEAD'; then
        cat "$PPL_CHANGELOG_TEST_LOG"
        exit "$PPL_CHANGELOG_TEST_GIT_STATUS"
    fi
done
exit 11
FAKE_GIT
        close $git or die $!;
        chmod 0755, "$bin/git" or die $!;

        my $original_directory = getcwd();
        chdir $output or die $!;
        local $ENV{PATH} = "$bin:$ENV{PATH}";
        local $ENV{PPL_CHANGELOG_TEST_TOOLS} = $tools;
        local $ENV{PPL_CHANGELOG_TEST_LOG} = "$sandbox/log";
        local $ENV{PPL_CHANGELOG_TEST_GIT_STATUS} = 0;

        my $generate = sub { system('/bin/sh', "$tools/update_ChangeLog.sh", 'release..HEAD') };
        my $generated = sub {
            open my $file, '<', 'ChangeLog.new' or die $!;
            local $/;
            return <$file>;
        };
        is($generate->(), 0, 'runs from outside the source tree without git2cl.pl on PATH');
        is($generated->(), $second_output, 'publishes the sibling converter output');

        $ENV{PPL_CHANGELOG_TEST_GIT_STATUS} = 7;
        isnt($generate->(), 0, 'propagates Git failure after partial output');
        is($generated->(), $second_output, 'Git failure preserves the preceding result');

        $ENV{PPL_CHANGELOG_TEST_GIT_STATUS} = 0;
        $ENV{PPL_CHANGELOG_TEST_LOG} = '/dev/null';
        isnt($generate->(), 0, 'rejects an empty revision range');
        is($generated->(), $second_output, 'empty range preserves the preceding result');

        $ENV{PPL_CHANGELOG_TEST_LOG} = "$sandbox/log";
        open my $broken, '>', "$tools/git2cl.pl" or die $!;
        print {$broken} "print qq(partial output\\n); exit 9;\n" or die $!;
        close $broken or die $!;
        isnt($generate->(), 0, 'propagates converter failure after partial output');
        is($generated->(), $second_output, 'converter failure preserves the preceding result');
        is_deeply([glob '.ppl-changelog.*'], [], 'removes temporary files');

        chdir $original_directory or die $!;
    };
}

done_testing();
