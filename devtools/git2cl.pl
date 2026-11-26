#!/usr/bin/perl

# Copyright (C) 2007, 2008 Simon Josefsson <simon@josefsson.org>
# Copyright (C) 2007 Luis Mondesi <lemsx1@gmail.com>
#
# Filter: git log --pretty=medium --numstat --summary | git2cl.pl
# When stdin is a terminal, git2cl reads Git history itself.
#
# The original log wrapping code was derived from the cvs2cl tool:
# <http://www.red-bean.com/cvs2cl/>
# Copyright (C) 2001,2002,2003,2004 Martyn J. Pearce <fluffy@cpan.org>
# Copyright (C) 1999 Karl Fogel <kfogel@red-bean.com>
#
# git2cl is free software; you can redistribute it and/or modify it
# under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 2, or (at your option)
# any later version.
#
# git2cl is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with git2cl; see the file COPYING.GPL-2.  If not, write to the Free
# Software Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA
# 02111-1307, USA.

use strict;
use warnings;
use Encode qw(decode);
use POSIX qw(strftime);
use Text::Tabs qw(expand);

use constant EMPTY_LOG_MESSAGE => '*** empty log message ***';
use constant MAX_COLUMNS => 79;

# Git's medium format uses abbreviated English month names under LC_ALL=C.
my %month = (
    Jan => 0, Feb => 1, Mar => 2, Apr => 3, May => 4, Jun => 5,
    Jul => 6, Aug => 7, Sep => 8, Oct => 9, Nov => 10, Dec => 11,
);

sub format_date {
    my ($date) = @_;
    if ($date =~ /[A-Za-z]{3}\s+([A-Za-z]{3})\s+(\d{1,2})\s+
                  (\d{1,2}):(\d{1,2}):(\d{1,2})\s+(\d{4})/x
        && exists $month{$1}) {
        return strftime "%Y-%m-%d", $5, $4, $3, $2, $month{$1}, $6 - 1900;
    }
    die "Cannot parse date '$date'\n";
}

sub display_columns {
    my ($text) = @_;
    # Measure Unicode columns without changing the original output bytes.
    if ($text =~ /[^\x00-\x7f]/) {
        $text = decode('UTF-8', $text) unless utf8::is_utf8($text);
        $text =~ s/[\p{Mn}\p{Me}\p{Cf}]//g;
        $text =~ s/[\p{ea=W}\p{ea=F}]/xx/g;
    }
    return length expand($text);
}

sub finish_line {
    my ($lines, $line, $indent) = @_;
    push @$lines, $$line if $$line ne $indent;
    $$line = $indent;
}

sub append_token {
    my ($lines, $line, $indent, $gap, $token) = @_;

    # A path or URL that exceeds a whole line is emitted intact. The next
    # token starts another line, so an unavoidable overflow stays isolated.
    if ($$line ne $indent && display_columns($$line . $gap . $token) > MAX_COLUMNS) {
        finish_line($lines, $line, $indent);
    }
    $$line .= ($$line eq $indent ? '' : $gap) . $token;
}

sub append_text {
    my ($lines, $line, $indent, $gap, $text) = @_;
    my @parts = split /([ \t]+)/, $text;
    while (@parts) {
        append_token($lines, $line, $indent, $gap, shift @parts);
        $gap = shift @parts;
    }
}

sub print_entry {
    my ($author, $date, $files, $message) = @_;
    printf("%s  %s\n\n", format_date($date), $author)
        or die "Cannot write ChangeLog: $!\n";

    my $margin = "\t";
    my $line = $margin;
    my @lines;
    if (@$files) {
        # Each numstat filename is one token, including a rename expression
        # or a pathname with spaces.
        my @paths = map { "$_," } @$files;
        substr($paths[-1], -1, 1) = ':';
        $line .= '* ' . shift @paths;
        append_token(\@lines, \$line, $margin, ' ', $_) for @paths;
    }

    my @text = @$message;
    shift @text while @text && $text[0] =~ /\A\s*\z/;
    pop @text while @text && $text[-1] =~ /\A\s*\z/;
    if (!@text || grep { index($_, EMPTY_LOG_MESSAGE) >= 0 } @text) {
        @text = ('[no log message]');
    }

    my $gap = ' ';
    for my $text (@text) {
        $text =~ s/[ \t]+\z//;
        if ($text eq '') {
            finish_line(\@lines, \$line, $margin);
            push @lines, '' if @lines && $lines[-1] ne '';
        } elsif ($text =~ s/\A([ \t]+)//) {
            my $indent = $margin . $1;
            finish_line(\@lines, \$line, $margin);
            my $indented_line = $indent;
            append_text(\@lines, \$indented_line, $indent, '', $text);
            finish_line(\@lines, \$indented_line, $indent);
        } else {
            if ($text =~ /\A(?:[*+-]|\*\)|[A-Za-z0-9][).:]|\d+[).:])[ \t]+/
                || $text =~ /\A\([A-Za-z0-9_.\/+-]+(?:\)|,\s)/) {
                finish_line(\@lines, \$line, $margin);
            }
            append_text(\@lines, \$line, $margin, $gap, $text);
        }
        $gap = $text =~ /\.\z/ ? '  ' : ' ';
    }
    finish_line(\@lines, \$line, $margin);
    print(join("\n", @lines), "\n\n") or die "Cannot write ChangeLog: $!\n";
}

sub convert_entry {
    my ($record) = @_;
    my ($author, $date);
    my (@message, @files);
    my $section = 'header';
    for my $line (@$record) {
        if ($section eq 'header') {
            $author = $1 if $line =~ /\AAuthor: (.*)\z/;
            $date = $1 if $line =~ /\ADate: (.*)\z/;
            $section = 'message' if $line eq '' && defined $author && defined $date;
        } elsif ($section eq 'message' && $line =~ /\A    (.*)\z/) {
            my $message_line = $1;
            # Preserve git2cl's existing policy for merge messages.
            return if $message_line =~ /\AMerge branch/;
            push @message, $message_line;
        } elsif ($line =~ /\A(?:[0-9]+|-)\t(?:[0-9]+|-)\t(.+)\z/) {
            # Empty messages have no additional separator before numstat.
            $section = 'files';
            push @files, $1;
        } elsif ($line eq '') {
            $section = 'files';
        }
    }
    print_entry($author, $date, \@files, \@message) if defined $author && defined $date;
}

my $from_git = -t STDIN;
my $input;
if ($from_git) {
    local $ENV{LC_ALL} = 'C';
    open $input, '-|', 'git', 'log', '--pretty=medium', '--date=default',
        '--no-color', '--no-decorate', '--no-notes', '--no-show-signature',
        '--numstat', '--summary' or die "Cannot execute git log: $!\n";
} else {
    $input = \*STDIN;
}

my @record;
while (my $line = <$input>) {
    chomp $line;
    if ($line =~ /\Acommit [0-9a-f]+(?:\s|\z)/) {
        convert_entry(\@record);
        @record = ();
    } else {
        push @record, $line;
    }
}
convert_entry(\@record);
if ($from_git) {
    close $input or die "git log failed\n";
}
close STDOUT or die "Cannot close ChangeLog output: $!\n";
