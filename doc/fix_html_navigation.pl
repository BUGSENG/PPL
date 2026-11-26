#!/usr/bin/env perl
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

# Repair Doxygen's generated navigation metadata, then check every static
# local HTML link. Never invent source-line anchors or discard broken links.
# --check performs the independent link check without making repairs.
use strict;
use warnings;
use Cwd qw(abs_path);
use Encode qw(decode encode FB_CROAK);
use File::Basename qw(dirname basename);
use File::Find qw(find);
use File::Spec;
use JSON::PP;

my $check_only = @ARGV && $ARGV[0] eq '--check' ? shift(@ARGV) : 0;
die "Usage: $0 [--check] HTML-DIRECTORY ...\n" unless @ARGV;
my (@files, %html, %ids, %changed);
for my $directory (@ARGV) {
  die "Not a directory: $directory\n" unless -d $directory;
  find({no_chdir => 1, wanted => sub {
    push @files, abs_path($_) if -f $_ && /\.html?\z/i;
  }}, $directory);
}
@files = sort keys %{ {map {$_ => 1} @files} };
die "No HTML pages found\n" unless @files;

sub unescape {
  my ($s) = @_;
  my %entities = (amp => '&', lt => '<', gt => '>', quot => '"', apos => "'");
  $s =~ s/&#x([0-9a-f]+);/chr(hex($1))/egi;
  $s =~ s/&#([0-9]+);/chr($1)/eg;
  $s =~ s/&(amp|lt|gt|quot|apos);/$entities{$1}/eg;
  return $s;
}
sub attributes {
  my ($tag) = @_;
  my %a;
  while ($tag =~ /([\w:-]+)\s*=\s*(?:"([^"]*)"|'([^']*)')/g) {
    $a{lc $1} = unescape(defined($2) ? $2 : $3);
  }
  return \%a;
}
sub page {
  my ($file) = @_;
  unless (exists $html{$file}) {
    open my $in, '<:encoding(UTF-8)', $file or die "$file: $!\n";
    local $/;
    $html{$file} = <$in>;
    close $in or die "$file: $!\n";
  }
  return $html{$file};
}
sub anchors {
  my ($file) = @_;
  unless (exists $ids{$file}) {
    my %found;
    my $text = page($file);
    while ($text =~ /<([a-z][\w:-]*)\b([^>]*)>/gi) {
      my ($tag, $attrs) = (lc($1), $2);
      my $a = attributes($attrs);
      $found{$a->{id}} = 1 if exists $a->{id};
      $found{$a->{name}} = 1 if $tag eq 'a' && exists $a->{name};
    }
    $ids{$file} = \%found;
  }
  return $ids{$file};
}
sub url_decode {
  my $bytes = encode('UTF-8', $_[0]);
  $bytes =~ s/%([0-9a-f]{2})/chr(hex($1))/egi;
  return decode('UTF-8', $bytes, FB_CROAK);
}
sub destination {
  my ($from, $url) = @_;
  return if $url =~ m{\A(?:[a-z][a-z0-9+.-]*:|//)}i;
  my ($path, $fragment) = $url =~ /\A([^?#]*)(?:\?[^#]*)?(?:#(.*))?\z/s;
  my $target = length($path) ? File::Spec->rel2abs(url_decode($path), dirname($from)) : $from;
  $target = abs_path($target) || $target;
  return ($target, defined($fragment) ? url_decode($fragment) : '');
}

# StrictDoc's static index resolves UID fragments through its project map.
# Validate the resolver and the actual destination; a UID alone is not an anchor.
my %strictdoc;
sub strictdoc_anchor {
  my ($target, $fragment) = @_;
  return 0 unless basename($target) eq 'index.html' && $fragment =~ /\APPL-(?:SPEC|LLR|HLR)-[0-9]{6}\z/;
  unless (exists $strictdoc{$target}) {
    my %resolved;
    $strictdoc{$target} = \%resolved;
    my $text = page($target);
    return 0 unless $text =~ /<meta\b[^>]*name="strictdoc-export-type"[^>]*content="static"/;
    my ($script) = $text =~ /<script\b([^>]*\bid="stable_uri_forwarder"[^>]*)>/;
    return 0 unless defined $script;
    my $src = attributes($script)->{src};
    return 0 unless defined $src && $src =~ m{(?:\A|/)stable_uri_forwarder\.js\z};
    my ($loader) = destination($target, $src);
    return 0 unless defined $loader && -f $loader
      && page($loader) =~ /project_map\.js/
      && page($loader) =~ /window\.location\.replace/;
    my $mapfile = File::Spec->catfile(dirname($loader), 'project_map.js');
    return 0 unless -f $mapfile;
    my ($json) = page($mapfile) =~ /window\.StrictDoc\.project\.map\s*=\s*(\{.*\})\s*;?\s*\z/s;
    die "Unrecognized StrictDoc project map: $mapfile\n" unless defined $json;
    my $map = JSON::PP->new->relaxed->decode($json);
    for my $path (keys %$map) {
      for my $node (@{$map->{$path}}) {
        next unless exists $node->{UID};
        my $uid = $node->{UID};
        die "Duplicate StrictDoc UID: $uid\n" if exists $resolved{$uid};
        my ($file) = destination($target, $path);
        $resolved{$uid} = defined($file) && -f $file
          && exists $node->{_LINK} && anchors($file)->{$node->{_LINK}};
      }
    }
  }
  return $strictdoc{$target}{$fragment} || 0;
}
sub replace_href {
  my ($attrs, $href) = @_;
  $href =~ s/&/&amp;/g;
  $href =~ s/"/&quot;/g;
  $attrs =~ s/\bhref\s*=\s*(?:"[^"]*"|'[^']*')/href="$href"/;
  return $attrs;
}
sub update_page {
  my ($file, $text) = @_;
  return if $text eq page($file);
  $html{$file} = $text;
  delete $ids{$file};
  $changed{$file} = 1;
}

unless ($check_only) {
  # Source listings mark declaration/definition lines with links back to the
  # documented member. These give an unambiguous correction for tooltips that
  # combine a definition's filename with its declaration's line number.
  my (%locations, %namespace_locations);
  for my $file (grep {/_source\.html\z/} @files) {
    my $text = page($file);
    while ($text =~ /<div class="line">(.*?)<\/div>/sg) {
      my $line = $1;
      my ($number) = $line =~ /\b(?:id|name)="(l[0-9]+)"/;
      next unless $number;
      while ($line =~ /<a\b([^>]*)>/g) {
        my $a = attributes($1);
        next unless ($a->{class} || '') eq 'line' && exists $a->{href};
        my ($target, $fragment) = destination($file, $a->{href});
        if (defined $target) {
          $locations{"$target#$fragment"}{$file}{$number} = 1;
          # Related free functions retain their namespace member identifier
          # on the class page, while source backlinks name the namespace.
          if (basename($target) =~ /\Anamespace/) {
            $namespace_locations{$fragment}{$file}{$number} = 1;
          }
        }
      }
    }
  }
  # Related members can combine their declaration line with the definition
  # filename. Correct that metadata only when the namespace's source backlink
  # supplies one existing line for the very same member and source file.
  # Macro-generated members may instead provide their location on the member
  # page; retain that evidence for the tooltip repair below.
  for my $file (grep {!/_source\.html\z/} @files) {
    my $text = page($file);
    $text =~ s{(<a id="([^"]+)" name="\2"></a>\s*<h2 class="memtitle">)(.*?)(?=<a id="[^"]+" name="[^"]+"></a>\s*<h2 class="memtitle">|\z)}{
      my ($heading, $member, $body) = ($1, $2, $3);
      $body =~ s{(<p class="definition">Definition at line )<a\b([^>]*)>([0-9]+)</a>}{
        my ($prefix, $attrs, $label) = ($1, $2, $3);
        my $href = attributes($attrs)->{href};
        if (defined $href) {
          my ($source, $old_line) = destination($file, $href);
          my @lines = defined($source)
            ? sort keys %{$namespace_locations{$member}{$source} || {}} : ();
          if (@lines == 1 && $lines[0] ne $old_line
              && $old_line =~ /\Al[0-9]+\z/
              && anchors($source)->{$lines[0]}) {
            my $new_line = $lines[0];
            $href =~ s/\#l[0-9]+\z/#$new_line/;
            $attrs = replace_href($attrs, $href);
            $label = 0 + substr($new_line, 1);
          }
        }
        "$prefix<a$attrs>$label</a>";
      }eg;
      if ($body =~ /<p class="definition">Definition at line <a\b([^>]*)>/) {
        my $a = attributes($1);
        if (exists $a->{href}) {
          my ($source, $line) = destination($file, $a->{href});
          if (defined($source) && -f $source && $source =~ /_source\.html\z/
              && $line =~ /\Al[0-9]+\z/ && anchors($source)->{$line}) {
            $locations{"$file#$member"}{$source}{$line} = 1;
          }
        }
      }
      $heading . $body;
    }seg;
    update_page($file, $text);
  }
  for my $file (grep {/_source\.html\z/} @files) {
    my $text = page($file);
    $text =~ s{(<div class="ttc"[^>]*>.*?</div></div>)}{
      my $tooltip = $1;
      if ($tooltip =~ /<div class="ttname">\s*<a\b([^>]*)>/) {
        my $a = attributes($1);
        my ($target, $fragment) = destination($file, $a->{href});
        my $key = defined($target) ? "$target#$fragment" : '';
        $tooltip =~ s{(<div class="ttdef"><b>Definition</b>\s*)<a\b([^>]*)>([^<]*)</a>}{
          my ($prefix, $attrs, $label) = ($1, $2, $3);
          my $href = attributes($attrs)->{href};
          my ($source, $old_line) = destination($file, $href);
          my @lines = defined($source) ? sort keys %{$locations{$key}{$source} || {}} : ();
          if (@lines == 1 && $lines[0] ne $old_line && anchors($source)->{$lines[0]}) {
            my $new_line = $lines[0];
            $href =~ s/\#l[0-9]+\z/#$new_line/ or die "Unrecognized source link: $href\n";
            $label =~ s/:[0-9]+\z/':' . (0 + substr($new_line, 1))/e
              or die "Unrecognized source label: $label\n";
            $attrs = replace_href($attrs, $href);
          }
          "$prefix<a$attrs>$label</a>";
        }eg;
      }
      $tooltip;
    }seg;
    update_page($file, $text);
  }

  # Doxygen omits letter headings in short member indexes, and some versions
  # encode a destructor heading differently from its alphabetical-bar links.
  # Link to an existing encoded heading, or anchor the first actual entry.
  my %redirect;
  for my $file (grep {basename($_) =~ /\A(?:functions|globals|namespacemembers).*\.html\z/} @files) {
    my $text = page($file);
    while ($text =~ /<a\b([^>]*)>/g) {
      my $a = attributes($1);
      next unless ($a->{class} || '') eq 'qindex' && exists $a->{href};
      my ($target, $fragment) = destination($file, $a->{href});
      next unless defined($target) && $fragment =~ /\Aindex_(.+)\z/;
      my $letter = $1;
      next if anchors($target)->{$fragment};
      my $encoded = encode('UTF-8', $letter);
      $encoded =~ s/([^a-z0-9-])/sprintf('_%02X', ord($1))/egi;
      $encoded = "a$encoded" if $letter =~ /\A[0-9]/;
      $encoded = "index_$encoded";
      if (anchors($target)->{$encoded}) {
        $redirect{"$target#$fragment"} = $encoded;
      }
      else {
        die "Unrecognized index label: $fragment\n" unless $letter =~ /\A[a-z0-9_~]\z/i;
        my $anchor = $letter =~ /\A[a-z_]\z/i ? $fragment : $encoded;
        my $body = page($target);
        my $quoted = quotemeta($letter);
        $body =~ s{<li>(\s*$quoted[^<]*?(?:<|\z))}{<li id="$anchor">$1}i
          or die "No entry for index anchor $fragment in $target\n";
        update_page($target, $body);
        $redirect{"$target#$fragment"} = $anchor if $anchor ne $fragment;
      }
    }
  }
  for my $file (@files) {
    my $text = page($file);
    $text =~ s{<a\b([^>]*)>}{
      my $attrs = $1;
      my $a = attributes($attrs);
      if (exists $a->{href}) {
        my ($target, $fragment) = destination($file, $a->{href});
        if (defined($target) && exists $redirect{"$target#$fragment"}) {
          my $href = $a->{href};
          $href =~ s/#[^#]*\z/#$redirect{"$target#$fragment"}/;
          $attrs = replace_href($attrs, $href);
        }
      }
      "<a$attrs>";
    }eg;
    update_page($file, $text);
  }
}

my $errors = 0;
for my $file (@files) {
  my $text = page($file);
  while ($text =~ /<[a-z][\w:-]*\b([^>]*)>/gi) {
    my $a = attributes($1);
    for my $attr ('href', 'src') {
      next unless exists $a->{$attr};
      my ($target, $fragment) = destination($file, $a->{$attr});
      next unless defined $target;
      my $error = !-e $target ? 'missing file' :
        $fragment && $target =~ /\.html?\z/i && !anchors($target)->{$fragment}
          && !strictdoc_anchor($target, $fragment) ? 'missing anchor' : '';
      if ($error) {
        print STDERR "$file: $error: $a->{$attr}\n";
        ++$errors;
      }
    }
  }
}
die "$errors broken local HTML links\n" if $errors;
for my $file (sort keys %changed) {
  open my $out, '>:encoding(UTF-8)', "$file.tmp" or die "$file.tmp: $!\n";
  print {$out} $html{$file} or die "$file.tmp: $!\n";
  close $out or die "$file.tmp: $!\n";
  rename "$file.tmp", $file or die "$file: $!\n";
}
print 'Validated ', scalar(@files), ' HTML pages; repaired ', scalar(keys %changed), " pages.\n";
