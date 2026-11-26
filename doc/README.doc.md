Copyright (C) 2001-2010 Roberto Bagnara

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

See below for the copying conditions.

# How To Get (More) PPL Documentation

Do you have all the documentation you need? If you don't or if you are
unsure, the following is for you.

The API documentation has two families: `user` manuals describe the public
interfaces and mathematical operations; `devref` manuals additionally describe
implementation details.

Each family contains the core C++ manual and manuals for the C, Java, OCaml and
Prolog interfaces. Interface manuals have configuration-independent versions and
configuration-dependent versions describing the domain instances selected when
the library was configured. The enabled interfaces determine which manuals can
be regenerated in a particular build.

Manuals are available as PDF, gzipped PostScript and tarred/gzipped HTML.
The full requirements and software specifications form a separate browsable
StrictDoc documentation set. They complement the API manuals with high-level
requirements, low-level requirements, detailed contracts and traceability.

## The Documentation You May Already Have

Source releases can include prebuilt manuals in `doc/`. For version X.Y.Z,
core user-manual filenames have the following forms:

```text
ppl-user-X.Y.Z.pdf
ppl-user-X.Y.Z.ps.gz
ppl-user-X.Y.Z-html.tar.gz
```

Interface filenames insert `c-interface`, `java-interface`, `ocaml-interface`
or `prolog-interface` after `user`; configuration-dependent filenames also
insert `configured`, for example `ppl-user-configured-c-interface-X.Y.Z.pdf`.
Developer-reference filenames use `devref` in place of `user`.

Binary distributions may put manuals in a separate documentation package.
For example, `rpm -ql ppl-docs` lists files installed by an RPM documentation
package of that name. Consult your distribution's package listing rather than
assuming that all manuals are installed with the library.

## The Documentation You May Download

The [project documentation page](https://bugseng.com/ppl/documentation/)
links the manuals for the latest published release and, from PPL 2.0 onward,
the matching full requirements and specifications. Use the manuals and release
notes corresponding to the version of the library you use.

## The Documentation You May Build Yourself

Manual regeneration requires Doxygen 1.18.0 or later. HTML generation uses
Graphviz and Perl. The supplied formula-image configuration also requires
LaTeX (`latex`), `dvips` and Ghostscript (`gs`); bibliography generation uses
BibTeX. OCaml interface manuals additionally use `ocamldoc`. PDF and PostScript
generation require the relevant TeX tools and packages. The core and
interface PDFs also use the `xurl` package to
break long URLs.
The make targets set process-local pdfTeX string limits suitable for the full
developer reference. They do not require changes to the TeX installation.
Override `PPL_TEX_POOL_SIZE` (default 40000000) or `PPL_TEX_MAX_STRINGS`
(default 2000000) on the make command line if the TeX distribution needs
different limits.

Creating documentation archives requires GNU tar with sorted-member and
POSIX/PAX support, as described below. Installing prebuilt manuals does not
require the tools used to regenerate them.

See [README.configure.md](../README.configure.md) for dependencies and build
configuration, and [INSTALL](../INSTALL) for generic build instructions.
The ordinary library build does not regenerate the API manuals. Configure the
source tree with the desired interfaces and domain instances, then use the
explicit targets below from that build directory. These targets generate their
required inputs; compiling the numerical library first is unnecessary.

| Target in `doc/` | Manuals generated |
| --- | --- |
| `user-html`, `user-pdf`, `user-ps` | Configuration-independent user manuals in the selected format |
| `user` | Those manuals in all three formats |
| `user-configured-html`, `user-configured-pdf`, `user-configured-ps` | Configuration-dependent user manuals in the selected format |
| `user-configured` | Those manuals in all three formats |
| `user-all` | Both sets of user manuals in all formats |
| Corresponding `devref` targets | Developer-reference manuals |
| `world` | Both families, including configured manuals, in all formats |

For example, these commands avoid embedding a version number in the target:

```sh
make -C doc user-html
make -C doc user-pdf devref-pdf
```

Exact filenames such as `ppl-user-X.Y.Z.pdf` are also valid targets; X.Y.Z must
match the configured library version. Prerelease numbers belong to that build,
not to the website's published-release setting.

## Requirements and specifications

With StrictDoc 0.30.3 or later available, the ordinary build exports the
requirements to `doc/requirements/export/html/index.html` in the build tree.
Select an executable when configuring with
`--with-strictdoc=/path/to/venv/bin/strictdoc`. An absent, outdated or unusable
StrictDoc disables this optional output with a warning.

`--disable-documentation` suppresses automatic export. When a suitable
StrictDoc was found at configuration time, an explicit export is available:

```sh
make -C doc/requirements html
```

All requirement and specification sources are included in source distributions,
independently of tool availability. See [requirements/README.md](requirements/README.md)
for standalone export, grammar and validation guidance. The API manuals' native
requirement references complement this full documentation; they do not replace
its complete statements. Core API PDFs and both configuration-independent and
configuration-dependent interface PDFs include an index of requirement and
specification identifiers and titles, with associations from the relevant API
entries. Full statements and traceability remain in the StrictDoc export.

## Automatic manual installation

`--disable-install-manuals` skips automatic installation of HTML, PDF and
PostScript manuals, including prebuilt manuals. Text licences and notices are
still installed. This is independent of `--disable-documentation`, which
suppresses regeneration. Explicit `install-html`, `install-pdf` and `install-ps`
targets remain available for documentation packages. See
[README.packaging.md](../README.packaging.md) for staging and package checks.

## Reproducible documentation

Use a fixed source/release timestamp and matching versions of Doxygen,
Graphviz, TeX, fonts, tar and gzip on both builders.  For example, export
SOURCE\_DATE\_EPOCH before running the commands above:

```
SOURCE_DATE_EPOCH=1609459200
export SOURCE_DATE_EPOCH
make -C doc ppl-user-X.Y.Z-html.tar.gz ppl-user-X.Y.Z.pdf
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
content reproducible.  See [README.packaging.md](../README.packaging.md) for staging and package tests.

## HTML navigation

Manual regeneration is supported with Doxygen 1.18.0 or later. Older
Doxygen versions are rejected when a manual is regenerated; installing
prebuilt manuals does not run Doxygen.
After Doxygen (and ocamldoc for OCaml), the build repairs alphabetical-index anchors and source-tooltip
locations using the generated headings, entries and source definitions.
It then checks every static local file and HTML fragment link, including
links into other manuals. StrictDoc UID links are checked through the static
resolver map and its actual destination page and anchor. Unknown defects
fail the build; the checker does
not remove links or fabricate source-line destinations.

To check existing manuals without modifying them, run from any directory:

```
perl /path/to/ppl/doc/fix_html_navigation.pl --check /path/to/manual-html
```

External URLs and navigation assembled by JavaScript are outside this check.

## TeX resource limits

The manual build wraps long identifiers and generated input lines, splits large
requirement tables, and supplies process-local pdfTeX string limits. Ordinary
regeneration does not require editing the TeX installation. The shared layout
uses `xurl` to wrap long URLs.

If a particular TeX distribution needs different string limits, override
`PPL_TEX_POOL_SIZE` (default 40000000) and `PPL_TEX_MAX_STRINGS` (default 2000000)
on the make command line. For example:

```sh
make -C doc user-pdf devref-pdf PPL_TEX_POOL_SIZE=50000000 PPL_TEX_MAX_STRINGS=2500000
```

For a remaining `TeX capacity exceeded` error, retain the exact diagnostic and
the manual's TeX log so that the affected resource and generation step can be
identified. Other engine limits are specific to the TeX distribution. Consult
its documentation before changing installation-wide settings; commands such as
`texconfig init` are not a general requirement of the PPL documentation build.

---

Copyright (C) 2001-2010 Roberto Bagnara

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
site: <https://bugseng.com/ppl>.
