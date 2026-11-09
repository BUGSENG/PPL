#!/usr/bin/env perl
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
#
# The PPL is free software; you can redistribute it and/or modify it
# under the terms of the GNU Affero General Public License as published by
# the Free Software Foundation; version 3 of the License only.
#
# The PPL is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
# License for more details.
#
# You should have received a copy of the GNU Affero General Public License
# along with this program; if not, see <https://www.gnu.org/licenses/>.

use strict;
use warnings;
use open ':std', ':encoding(UTF-8)';

# Index requirement and specification identities and titles from the
# authoritative StrictDoc sources. Full statements remain in that documentation.
my %titles;
for my $path (@ARGV) {
    open my $file, '<', $path or die "$path: $!\n";
    local $/;
    my $text = <$file>;
    $text =~ s/\r\n/\n/g;
    while ($text =~ /^\[(HLR|LLR|SW_SPEC)\]\s*\n(.*?)(?=^\[(?:HLR|LLR|SW_SPEC)\]|\z)/msg) {
        my ($kind, $record) = ($1, $2);
        my $prefix = $kind eq 'SW_SPEC' ? 'SPEC' : $kind;
        my ($uid) = $record =~ /^UID:[ \t]*(PPL-\Q$prefix\E-\d{6})[ \t]*$/m;
        my ($title) = $record =~ /^TITLE:[ \t]*(\S[^\n]*)$/m;
        defined($uid) && defined($title)
            or die "$path: requirement requires a matching UID and title\n";
        my $label = $kind eq 'SW_SPEC' ? 'specification' : 'requirement';
        !exists($titles{$uid}) or die "$path: duplicate $label $uid\n";
        $title =~ s/\s+$//;
        $title =~ s/&/&amp;/g;
        $title =~ s/</&lt;/g;
        $title =~ s/>/&gt;/g;
        $title =~ s/\*/&#42;/g;
        $title =~ s/\\/&#92;/g;
        $title =~ s/\@/&#64;/g;
        $titles{$uid} = $title;
    }
}
keys(%titles) or die "no requirements or specifications found\n";
print "// Generated from StrictDoc requirement and specification identities and titles.\n";
# HLR/LLR navigation is deliberately separate from native trace endpoints.
print "/*! \\page ppl_requirement_hierarchy High- and low-level requirements\n";
print "Full statements and refinement links: ";
print "[StrictDoc](https://bugseng.com/ppl/requirements/index.html).\n\n";
for my $level ('HLR', 'LLR') {
    print "\\section ppl_${level}_index $level identifiers and titles\n\n";
    for my $uid (sort grep { /^PPL-\Q$level\E-/ } keys %titles) {
        print "- [$uid](https://bugseng.com/ppl/requirements/index.html#$uid) $titles{$uid}\n";
    }
    print "\n";
}
print "*/\n";
for my $uid (sort grep { /^PPL-SPEC-/ } keys %titles) {
    print "/*! \\requirement $uid $titles{$uid}\n";
    print "[Authoritative contract](https://bugseng.com/ppl/requirements/index.html#$uid).\n*/\n";
}
