#!/usr/bin/env perl
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

use strict;
use warnings;
use File::Basename qw(dirname basename);
use File::Spec;
use Cwd qw(abs_path);
use open ':std', ':encoding(UTF-8)';

@ARGV == 1 or die "Usage: $0 LATEX-DIRECTORY\n";
my $root = abs_path($ARGV[0]) // die "No directory: $ARGV[0]\n";
my (@files, %text, %seen);
sub visit {
    my ($file) = @_;
    $file = abs_path($file) // die "Missing LaTeX input: $file\n";
    index($file, "$root/") == 0 or die "LaTeX input outside manual: $file\n";
    !$seen{$file}++ or die "Repeated LaTeX input: $file\n";
    open my $in, '<', $file or die "$file: $!\n";
    local $/;
    $text{$file} = <$in>;
    # TeX syntax is ASCII. Preserve UTF-8 payload bytes while tracking
    # offsets, avoiding repeated character scans in very large manuals.
    utf8::encode($text{$file});
    close $in or die "$file: $!\n";
    push @files, $file;
    while ($text{$file} =~ /\\(?:input|include)\{([^{}]+)\}/g) {
        my $name = $1;
        $name .= '.tex' unless $name =~ /\.tex\z/;
        visit(File::Spec->catfile(dirname($file), $name));
    }
}
visit("$root/refman.tex");

# Ocamldoc uses verbatim index labels, which cannot wrap or be used as
# arguments to the manual's index formatter. Preserve the sorting key and
# printed identifier, expressing only the display in ordinary TeX instead.
sub wrap_ocaml_code {
    my ($code) = @_;
    $code =~ s/_(?!\\allowbreak\{\})/_\\allowbreak{}/g;
    $code =~ s/->(?!\\allowbreak\{\})/->\\allowbreak{}/g;
    $code =~ s/\*(?!\\allowbreak\{\})/*\\allowbreak{}/g;
    return $code;
}
if (exists $text{"$root/ocamldoc.tex"}) {
    # Ocamldoc's code environment preserves spaces, so its prewrapped
    # signatures can still exceed this manual's column width. Add invisible
    # break opportunities without changing any identifier or type token.
    $text{"$root/ocamldoc.tex"} =~ s{
        (\\begin\{ocamldoccode\})(.*?)(\\end\{ocamldoccode\})
    }{$1 . wrap_ocaml_code($2) . $3}gsex;
    $text{"$root/ocamldoc.tex"} =~ s{
        \\index\{([^{}\@\n]+)\@\\verb`([A-Za-z_0-9.']+)`\}
    }{
        my ($key, $name) = ($1, $2);
        $name =~ s/_/\\_/g;
        '\\index{' . $key . '@{\\texttt{' . $name . '}}}';
    }gex;

    # These two links refer to sections of this same interface guide.
    # Retain the HTML URLs in the source, replacing only their generated
    # LaTeX representation with internal links and the original prose.
    for my $link (
        ['OCaml_Interface_Overview', 'interface overview'],
        ['OCaml_Domain_Contracts', 'domain operation contracts']) {
        my ($id, $label) = @$link;
        my $old = $label . '[\\url{../index.html#' . $id . '}]';
        my $new = '\\hyperlink{index_' . $id . '}{' . $label . '}';
        $text{"$root/ocamldoc.tex"} =~ s/\Q$old\E/$new/g;
    }

}

{
    # A destination before clearemptydoublepage can end up on the inserted
    # blank page. Register the index after its own heading has opened the
    # two-column page, keeping the hook local to this generated manual.
    my $index = <<'TEX';
% PPL index navigation
  \clearemptydoublepage
  \begingroup
  \let\pploriginalindex\theindex
  \renewcommand{\theindex}{\pploriginalindex\phantomsection
    \addcontentsline{toc}{section}{\indexname}}
  \printindex
  \endgroup
TEX
    $text{"$root/refman.tex"} =~ s{
        [ \t]*\\newpage\s*\\phantomsection\s*\\clearemptydoublepage\s*
        \\addcontentsline\{toc\}\{section\}\{\\indexname\}\s*\\printindex\s*
    }{$index}gx;
}

# A symbol can occur in a summary, a detailed description, an enclosing
# namespace, and inline source excerpts. Keep its target at the detailed
# entry in its own file; source-line targets belong in the full source file.
my (%targets, %labels);
for my $file (@files) {
    while ($text{$file} =~ /\\(Hypertarget|hypertarget|label)\{([^{}]+)\}/g) {
        my ($command, $id, $start, $end) = ($1, $2, $-[0], $+[0]);
        my $item = {file => $file, start => $start, end => $end};
        if ($command eq 'label') {
            push @{$labels{$id}}, $item;
        }
        else {
            my $stem = basename($file, '.tex');
            $item->{score} = ($id eq $stem || index($id, "${stem}_") == 0) ? 100 : 0;
            $item->{score} += 10 if substr($text{$file}, $end, 80) =~ /\A\s*\\index\{/;
            push @{$targets{$id}}, $item;
        }
    }
}
my (%remove, %canonical);
my ($target_count, $label_count) = (0, 0);
for my $id (sort keys %targets) {
    my @ordered = sort {$b->{score} <=> $a->{score}} @{$targets{$id}};
    $canonical{$id} = shift @ordered;
    for my $item (@ordered) {
        push @{$remove{$item->{file}}}, [$item->{start}, $item->{end}];
        ++$target_count;
    }
}
for my $id (sort keys %labels) {
    my $target = $canonical{$id};
    my @ordered = sort {
        my $distance = sub {
            my ($item) = @_;
            return 1e12 unless $target && $item->{file} eq $target->{file};
            my $delta = $item->{start} - $target->{start};
            return $delta >= 0 ? $delta : 1e11 - $delta;
        };
        $distance->($a) <=> $distance->($b);
    } @{$labels{$id}};
    shift @ordered;
    for my $item (@ordered) {
        push @{$remove{$item->{file}}}, [$item->{start}, $item->{end}];
        ++$label_count;
    }
}

# Consume a balanced TeX argument, respecting escaped literal braces.
sub argument {
    my ($s, $position) = @_;
    substr($s, $position, 1) eq '{' or die "Expected TeX argument\n";
    my $start = ++$position;
    my $depth = 1;
    while ($position < length($s)) {
        my $c = substr($s, $position, 1);
        if ($c eq '\\') { $position += 2; next; }
        ++$depth if $c eq '{';
        if ($c eq '}' && --$depth == 0) {
            return (substr($s, $start, $position - $start), $position + 1);
        }
        ++$position;
    }
    die "Unbalanced TeX link argument\n";
}
my $links = 0;
sub links {
    my ($s) = @_;
    my ($out, $cursor) = ('', 0);
    while ($s =~ /\\(hyperlink|doxylink|doxysectlink|texorpdfstring)\{/g) {
        my ($command, $start, $open) = ($1, $-[0], $+[0] - 1);
        next if $start < $cursor;
        my ($first, $end) = argument($s, $open);
        substr($s, $end, 1) eq '{' or die "Missing TeX link label\n";
        my ($second, $last) = argument($s, $end);
        # texorpdfstring's first argument is the printed heading; its
        # second is the PDF bookmark. Hyperlinks use the opposite order:
        # destination first, printed label second. Format only visible text.
        my $label = $command eq 'texorpdfstring' ? $first : $second;
        my $rewritten = links($label);
        $rewritten =~ s/\\_(?!\\allowbreak\{\})/\\_\\allowbreak{}/g;
        $rewritten =~ s/::(?!\\allowbreak\{\})/::\\allowbreak{}/g;
        ++$links if $rewritten ne $label;
        if ($command eq 'texorpdfstring') {
            $out .= substr($s, $cursor, $open + 1 - $cursor)
                . $rewritten . '}' . substr($s, $end, $last - $end);
        }
        else {
            $out .= substr($s, $cursor, $end + 1 - $cursor) . $rewritten . '}';
        }
        $cursor = $last;
        pos($s) = $last;
    }
    return $out . substr($s, $cursor);
}

# Source listings also contain long unlinked identifiers and string
# literals. Wrap their display while protecting destination arguments.
sub wrap_source_code {
    my ($code) = @_;
    $code =~ s{
        (\\(?:Hypertarget|hypertarget|label|hyperlink|doxylink|doxysectlink)\{[^{}]*\})
        |(\\_)(?!\\allowbreak\{\})
        |(::)(?!\\allowbreak\{\})
    }{defined $1 ? $1 : (defined $2 ? $2 : $3) . '\\allowbreak{}'}gex;
    return $code;
}

sub wrap_latex_line {
    my ($line) = @_;
    $line =~ s/(?=\\(?:doxymbox|doxylink)\{)/%\n/g;
    return $line;
}

# A long list of satisfying symbols can make a single table row taller
# than a page. Split only at top-level commas, preserving the complete
# relation text and link arguments. Continuations repeat the plain ID,
# never its label or destination.
sub split_requirement_row {
    my ($row) = @_;
    my ($id) = $row =~ /\\label\{requirements_([^{}]+)\}/;
    return ($row) unless defined $id;
    my ($prefix, $list, $suffix) = $row =~
        /\A(.*?~\\newline\s*(?:~\\newline\s*)?Satisfied by )(.*)(~\\newline\s*\\\\\s*)\z/s;
    return ($row) unless defined $list;
    my @terms;
    my ($depth, $from) = (0, 0);
    for (my $i = 0; $i < length($list); ++$i) {
        my $c = substr($list, $i, 1);
        if ($c eq '\\') { ++$i; next; }
        ++$depth if $c eq '{';
        --$depth if $c eq '}';
        if ($c eq ',' && $depth == 0) {
            my $last = $i + 1;
            ++$last while $last < length($list)
                && substr($list, $last, 1) =~ /\s/;
            push @terms, substr($list, $from, $last - $from);
            $from = $last;
        }
    }
    my $tail = substr($list, $from);
    push @terms, $tail if $tail =~ /\S/;
    my @chunks;
    while (@terms) {
        my $chunk = shift @terms;
        my $count = 1;
        while (@terms && $count < 6 && length($chunk) + length($terms[0]) <= 4096) {
            $chunk .= shift @terms;
            ++$count;
        }
        push @chunks, $chunk;
    }
    return ($row) if @chunks <= 1;
    my @rows = ($prefix . shift(@chunks) . $suffix);
    my $continued = '\SetCell{h}% PPL requirement relation continuation' . "\n"
        . $id . '~\\newline\textit{(continued)} &'
        . '\textit{Satisfied by (continued)}~\\newline' . "\n";
    push @rows, $continued . $_ . $suffix for @chunks;
    return @rows;
}

sub split_requirement_table {
    my ($body) = @_;
    my @parts = split /(?=\\SetCell\{h\}(?:\\label\{requirements_|% PPL requirement relation continuation))/, $body;
    shift @parts; # The shared table environment supplies the heading.
    @parts or die "Unrecognized requirement table\n";
    my @rows = map { split_requirement_row($_) } @parts;
    # tabularray's older l3regex parser cannot handle large requirement
    # tables reliably, even with a bounded row count. Stream the same
    # two-column rows through longtable instead; the shared manual style
    # supplies a repeating header and fixed, wrapping column widths.
    my $begin = "\\begin{PPLRequirementsTable}\n";
    my $end = "\\end{PPLRequirementsTable}\n";
    for my $row (@rows) {
        $row =~ s/\A\\SetCell\{h\}//;
        $row =~ s{(\\\\)\s*\z}{$1 . "\\hline\n"}e
            or die "Unrecognized requirement table row\n";
    }
    my @tables;
    while (@rows) {
        my @chunk = splice @rows, 0, 64;
        push @tables, $begin . join('', @chunk) . $end;
    }
    return join("\n\n", @tables);
}

# Related free functions keep the namespace member hash on their class
# page. Source backlinks identify the actual definition in the same file.
my %namespace_locations;
for my $file (grep { /_source\.tex\z/ } @files) {
    while ($text{$file} =~ /\\DoxyCodeLine\{\\Hypertarget\{([^{}]+_source)_l([0-9]+)\}([^\n]*)/g) {
        my ($stem, $digits, $line) = ($1, $2, $3);
        while ($line =~ /\\hyperlink\{namespace[^{}]+_(a[0-9a-f]{32})\}\{([0-9]+)\}/g) {
            next unless $2 == $digits;
            $namespace_locations{$1}{$stem}{"${stem}_l$digits"} = 1;
        }
    }
}

my $definition_count = 0;
sub definition_link {
    my ($file, $prefix, $id, $middle, $number, $suffix, $member) = @_;
    if (defined $member && $id =~ /\A(.+_source)_l[0-9]+\z/) {
        my @lines = sort keys %{$namespace_locations{$member}{$1} // {}};
        if (@lines == 1 && $lines[0] ne $id && exists $targets{$lines[0]}) {
            $id = $lines[0];
            ($number) = $id =~ /_l0*([0-9]+)\z/;
            ++$definition_count;
        }
    }
    if (!exists $targets{$id} && basename($file) =~ /\A(?:class|struct)/
        && $id =~ /\A(.+_source)_l([0-9]+)\z/) {
        my ($stem, $digits) = ($1, $2);
        my $source = $text{"$root/$stem.tex"} // '';
        my $next = sprintf '%s_l%0*d', $stem, length($digits), $number + 1;
        my $class = sprintf '%s_l%0*d', $stem, length($digits), $number + 2;
        # Doxygen can report the final documentation-comment line for a
        # templated class. Comments are omitted from this source view.
        # Redirect only when the following two visible lines prove the
        # adjacent template/class declaration; do not guess other locations.
        if (exists $targets{$next}
            && $source =~ /\\DoxyCodeLine\{\\Hypertarget\{\Q$next\E\}[^\n]*\\textcolor\{keyword\}\{template\}/
            && $source =~ /\\DoxyCodeLine\{\\Hypertarget\{\Q$class\E\}[^\n]*\\textcolor\{keyword\}\{(?:class|struct)\}/) {
            $id = $next;
            ++$number;
            ++$definition_count;
        }
    }
    return $prefix . $id . $middle . $number . $suffix;
}

for my $file (@files) {
    for my $range (sort {$b->[0] <=> $a->[0]} @{$remove{$file} // []}) {
        substr($text{$file}, $range->[0], $range->[1] - $range->[0], '');
    }
    my $member;
    $text{$file} =~ s{
        (\\Hypertarget\{(?:class|struct)[^{}]+_(a[0-9a-f]{32})\})
        |(Definition\ at\ line\ \\doxymbox\{\\hyperlink\{)
        ([^{}]+)(\}\{)([0-9]+)(\}\})
    }{
        if (defined $1) { $member = $2; $1; }
        else { definition_link($file, $3, $4, $5, $6, $7, $member); }
    }gex;
    $text{$file} = links($text{$file});
    # Keep full predicate signatures in their own ragged-right paragraph.
    # Typewriter spaces have no stretch, so the following forced newline
    # can otherwise make TeX prefer an overfull line despite legal breaks.
    $text{$file} =~ s{
        ^([ \t]*)\{\\ttfamily\ (ppl[^\n]*)\}~\\newline[ \t]*$
    }{$1 . '{\\ttfamily\\raggedright ' . $2 . '\\par}'}gmex;

    $text{$file} =~ s{
        (\\DoxyCodeLine\{)([^\n]*)(\})
    }{$1 . wrap_source_code($2) . $3}gex;
    # Doxygen emits unnumbered displays without a width constraint. Keep
    # their mathematical contents intact and let the manual style fit only
    # oversized displays. Numbered/tagged equations retain their own layout.
    $text{$file} =~ s{(?<!\\)\\\[(.*?)\\\]}{
        my $math = $1;
        $math =~ /\\(?:tag|label|notag|nonumber)\b/
            ? "\\[" . $math . "\\]"
            : "\\ppldisplaymath{" . $math . "}";
    }gse;
    if (basename($file) eq 'requirements.tex'
        && $text{$file} !~ /% PPL requirement index context/) {
        my $context = <<'TEX';
% PPL requirement index context
This index lists requirement and specification identifiers and titles.
Complete statements and traceability are available in the
\href{https://bugseng.com/ppl/requirements/}{PPL requirements and specifications}.
\par\medskip
TEX
        $text{$file} =~ s/(?=\\begin\{DoxyTable\})/$context/;
    }
    if (basename($file) eq 'requirements.tex') {
        # Retain every record and link while using a streaming table for
        # the potentially very large native requirement index.
        $text{$file} =~ s{
            \\begin\{DoxyTable\}\{2\}\{\}\{\}\{1\}\n
            (.*?)
            \\end\{DoxyTable\}
        }{split_requirement_table($1)}gsex;
    }
    # Very large incoming-reference lists can exceed TeX's physical input
    # line buffer after adding identifier breaks. A comment-newline before
    # a link preserves the exact TeX token stream while bounding line size.
    $text{$file} =~ s{^([^\n]{32769,})$}{wrap_latex_line($1)}gme;
}

# Every generated internal link must reach an actual target. In particular,
# pdfTeX's automatic dummy destinations must not disguise a broken link.
my %actual;
for my $file (@files) {
    while ($text{$file} =~ /\\(?:Hypertarget|hypertarget)\{([^{}]+)\}/g) {
        !$actual{$1}++ or die "Duplicate LaTeX target: $1\n";
    }
}
for my $file (@files) {
    while ($text{$file} =~ /\\(?:hyperlink|doxylink|doxysectlink)\{([^{}]+)\}/g) {
        exists $actual{$1} or die "$file: missing LaTeX target $1\n";
    }
}

# Validate final UTF-8 contents before changing any generated file.
for my $file (@files) {
    utf8::decode($text{$file}) or die "$file: invalid UTF-8 after formatting\n";
}

# Parse and validate the complete input set before changing generated files.
for my $file (@files) {
    my $tmp = "$file.$$.tmp";
    open my $out, '>', $tmp or die "$tmp: $!\n";
    print {$out} $text{$file} or die "$tmp: $!\n";
    close $out or die "$tmp: $!\n";
    rename $tmp, $file or die "$file: $!\n";
}
printf "Prepared %d LaTeX files; removed %d duplicate targets and %d duplicate labels; added breaks in %d visible labels; repaired %d definition links.\n",
    scalar(@files), $target_count, $label_count, $links, $definition_count;
