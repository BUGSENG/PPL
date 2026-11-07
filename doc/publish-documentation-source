#!/usr/bin/env perl
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

use strict;
use warnings;
use File::Basename qw(basename);
use File::Spec;

die "Usage: $0 SOURCE OUTPUT.html\n" unless @ARGV == 2;
my ($source, $output) = @ARGV;
die "Source and output must differ\n"
  if File::Spec->rel2abs($source) eq File::Spec->rel2abs($output);
sub escape_html {
  my ($text) = @_;
  $text =~ s/&/&amp;/g;
  $text =~ s/</&lt;/g;
  $text =~ s/>/&gt;/g;
  $text =~ s/"/&quot;/g;
  return $text;
}
open my $input, '<:encoding(UTF-8)', $source or die "$source: $!\n";
my @lines = <$input>;
close $input or die "$source: $!\n";
my $name = escape_html(basename($source));
my $temporary = "$output.$$.tmp";
open my $out, '>:encoding(UTF-8)', $temporary or die "$temporary: $!\n";
print {$out} "<!doctype html>\n<html lang=\"en\"><head><meta charset=\"UTF-8\">",
  "<title>$name source listing</title>",
  "<link rel=\"stylesheet\" href=\"doxygen.css\"></head><body>\n",
  "<h1>$name</h1><p>Verbatim documentation source, with original line numbers.</p>\n",
  "<div class=\"fragment\">\n";
my $number = 0;
for my $line (@lines) {
  ++$number;
  $line =~ s/\r?\n\z//;
  my $anchor = sprintf('l%05d', $number);
  print {$out} "<div class=\"line\"><a class=\"lineno\" id=\"$anchor\" href=\"#$anchor\">$number</a> ",
    escape_html($line), "</div>\n";
}
print {$out} "</div>\n</body></html>\n";
close $out or die "$temporary: $!\n";
rename $temporary, $output or die "$output: $!\n";
