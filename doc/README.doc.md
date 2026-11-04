Copyright (C) 2001-2010 Roberto Bagnara \<bagnara@cs.unipr.it\>

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

See below for the copying conditions.

# How To Get (More) PPL Documentation

Do you have all the documentation you need? If you don't or if you are
unsure, the following is for you.

There are two versions of the Parma Polyhedra Library's documentation:

- a `user` manual, containing all and only the information needed by
  people wishing to use the library;
- a `devref` (developer reference) manual, also containing details
  about the library implementation.

Each of these versions can be obtained in several formats:

- a PDF file suitable for browsing on the screen;
- a (gzipped) PostScript file suitable for printing;
- a (tarred and gzipped) collection of HTML pages suitable for browsing.

## The Documentation You May Already Have

First of all, you may already have some documentation and all you need
to do is to find it.

If you have downloaded a source (tar or zip) archive for PPL version
X.Y.Z, you will find in the doc subdirectory the following set of user
manuals:

```
ppl-user-X.Y.Z.pdf
ppl-user-X.Y.Z.ps.gz
```

If you have installed a binary RPM package, then you have the same set
of manuals. You can find them with the command `rpm -ql ppl` which
will print, among other things, something like

```
/usr/share/doc/ppl-X.Y.Z
/usr/share/doc/ppl-X.Y.Z/README.md
/usr/share/doc/ppl-X.Y.Z/ppl-user-X.Y.Z.pdf
/usr/share/doc/ppl-X.Y.Z/ppl-user-X.Y.Z.ps.gz
```

## The Documentation You May Download

If you are using the latest released version of the library, you will
find all the documentation in all formats at
http://bugseng.com/products/ppl/Documentation/ .

## The Documentation You May Build Yourself

When all else fails (which is the case, for example, when you are
using a Git version [1]) then you may build the documentation by
yourself. In order to do that, you should have Doxygen 1.18.0 or later [2]
and, if you want to build the HTML documentation, a recent
version of Graphviz [3].  When you have all the tools installed and
running, you should follow the following procedure.

First, you should determine which version of the library you are
working with. The safest way is to go to the top source directory of
the library and to locate the unique line in the file configure.ac
containing the string "AC\_INIT". This will look like

```
AC_INIT([the Parma Polyhedra Library],[2.0pre1],[https://github.com/BUGSENG/PPL/issues],[ppl])
```

from which you determine that the version is 2.0pre1, the first
prerelease of PPL 2.0.

Then, if you have not yet done it, build the library itself (see the
building instructions in the file INSTALL [4] in the top source
directory.  The default build process, while essential in order to
produce the documentation, will not generate it directly. For this
reason you should go to the doc subdirectory of your build directory
(i.e., the one where you compiled the library) and build all the
documents you want by executing a command of the form

```
make doc1 doc2 ...
```

Here, doc1, doc2 and so forth are the names of the documents to be built.
Document names may be obtained from the following list by replacing
X.Y.Z with the version number you have already determined, and by
replacing KIND with either `user` or `devref`:

```
ppl-KIND-X.Y.Z.pdf
ppl-KIND-X.Y.Z.ps.gz
ppl-KIND-X.Y.Z-html.tar.gz
```

For example, the command

```
make ppl-user-0.6.3pre4.pdf ppl-devref-0.6.3pre4.pdf
```

will build both kinds of manuals in a PDF format.  Alternatively, the
command `make world` will build all the available documentation in all
of the above formats.

## Automatic manual installation

--disable-install-manuals skips automatic installation of HTML, PDF and
PostScript, including prebuilt manuals. Text licences and notices are still
installed. This is independent of --disable-documentation, which skips
regeneration. Explicit install-html/install-pdf/install-ps targets remain
available for documentation packages. See README.packaging.md for staging.

## Reproducible documentation

Use a fixed source/release timestamp and matching versions of Doxygen,
Graphviz, TeX, fonts, tar and gzip on both builders.  For example, export
SOURCE\_DATE\_EPOCH before running the commands above:

```
SOURCE_DATE_EPOCH=1609459200
export SOURCE_DATE_EPOCH
make ppl-user-X.Y.Z-html.tar.gz ppl-user-X.Y.Z.pdf
```

The epoch is an integer number of seconds since 1970-01-01 00:00:00 UTC.
Doxygen's generated-page timestamps are disabled.  The TeX environment uses
UTC and FORCE\_SOURCE\_DATE=1, so pdfTeX uses the epoch for its date registers
as well as PDF metadata.  The shared manual style suppresses pdfTeX's source
filename metadata for PDF illustrations.  Without an epoch, TeX retains its
normal date.
Doxygen reads sources through fixed relative input roots so directory-page
filenames are independent of checkout and build paths.  The make targets
prepare these input roots automatically.

Documentation archives require GNU tar with sorted-member and POSIX/PAX
support.  Configure selects a suitable gtar or tar as DOC\_TAR.  Override it
with DOC\_TAR=/path/to/gtar when configuring, or on the make command line.
This tool is needed only when creating documentation archives.  Installing
prebuilt manuals or building the library without these archives does not
require it.

The archive helper sorts members and normalizes ownership, permissions and
mtime; it removes atime/ctime and process IDs from PAX metadata.  Archive
mtime is SOURCE\_DATE\_EPOCH, or zero when the variable is unset.  Gzip output
omits the input filename and timestamp.  Archive creation preserves the
previous output if tar or gzip fails.  Source/input contents, permissions
and mtimes are not rewritten.

`make check` in doc/ exercises these archive/compression rules with varying
input names, order, permissions, mtimes and timezones, including long paths
and command failures.  It skips if GNU tar or gzip is unavailable.  With
documentation enabled, small HTML and PDF regressions also compare distinct
source/build roots and verify the epoch-based date.  They require Doxygen,
pdfTeX and the manual style's TeX packages.  Compare
regenerated manuals too: normalizing an archive cannot make differing input
content reproducible.  See README.packaging.md for staging and package tests.

## HTML navigation

Manual regeneration is supported with Doxygen 1.18.0 or later. Older
Doxygen versions are rejected when a manual is regenerated; installing
prebuilt manuals does not run Doxygen. Rebuilding HTML also requires Perl.
After Doxygen (and ocamldoc for OCaml), the build repairs alphabetical-index anchors and source-tooltip
locations using the generated headings, entries and source definitions.
It then checks every static local file and HTML fragment link, including
links into other manuals. StrictDoc UID links are checked through the static
resolver map and its actual destination page and anchor. Unknown defects
fail the build; the checker does
not remove links or fabricate source-line destinations.

To check existing manuals without modifying them, run from any directory:

```
perl /path/to/ppl/doc/fix-html-navigation --check /path/to/manual-html
```

External URLs and navigation assembled by JavaScript are outside this check.

It is possible that, while compiling some PostScript or PDF
documentation, TeX dies with a "TeX capacity exceeded" error
message.  The error should contain the indication of the TeX buffer
whose capacity has been exceeded, e.g.:

```
! TeX capacity exceeded, sorry [save size=5000].
```

You then need to edit the TeX configuration file that defines the
buffer sizes so as to increase the value of the relevant buffer.
Note: the actual name and location of the configuration file will vary
depending on the available TeX distribution: possible names include
texmf.cnf, texmf.cfg and 20sizes.cnf.  Continuing our example, we can
double save\_size by editing the configuration file so that the
relevant line becomes

```
save_size = 10000        % for saving values outside current group
```

Any change to such configuration files should be followed by running
a command like

```
texconfig init
```

for the change to become effective (on some systems the `texconfig-sys`
command should be used to configure TeX system-wide).

---

[1] http://bugseng.com/products/ppl/Download/Git
[2] http://www.doxygen.org/
[3] http://www.research.att.com/sw/tools/graphviz/

---

Copyright (C) 2001-2010 Roberto Bagnara \<bagnara@cs.unipr.it\>

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This document describes the Parma Polyhedra Library (PPL).

Permission is granted to copy, distribute and/or modify this document
under the terms of the GNU Free Documentation License, Version 1.2
or any later version published by the Free Software Foundation;
with no Invariant Sections, no Front-Cover Texts, and no Back-Cover Texts.
The license is included, in various formats, in the `doc` subdirectory
of each distribution of the PPL in files named `fdl.*`.

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.  The license is included, in various
formats, in the `doc` subdirectory of each distribution of the PPL in
files named `agpl.*`.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

If you have not received a copy of one or both the above mentioned
licenses along with the PPL, write to the Free Software Foundation,
Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02111-1307, USA.

For the most up-to-date information see the Parma Polyhedra Library
site: http://bugseng.com/products/ppl/ .
