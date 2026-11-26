# PPL developer tools

The tools below support coverage, optional numerical comparisons, and release
preparation. See [README.configure.md](../README.configure.md) for bootstrap
and configuration instructions.

## Coverage

Configure with `--enable-mcdc-coverage`. Run the coverage targets from the
configured build directory.

```sh
make coverage
make coverage-report
make coverage-clean
```

`make coverage` collects statement, branch and MC/DC coverage from the test
suite. `make coverage-report` rebuilds reports from an existing collection.
`make coverage-clean` removes the coverage outputs. These targets call
`coverage.sh`. With coverage enabled, `make check` also uses
`check_coverage.sh` to exercise the collector with C and C++ fixtures. The
Makefile supplies the compiler commands and flags.

## Numerical profiles and comparisons

Run `devtools/check_numerical_profiles.py --help` for the restricted
floating-point profiles. The driver needs a generated `configure` script
and a fresh output directory outside the source tree. See the
[restricted numerical-backend verification instructions](../README.configure.md#13-restricted-numerical-backend-verification)
for examples and prerequisites.

[README.polka.md](../README.polka.md) describes how to use
`devtools/build_standalone_polka.sh` and its accompanying patch with the
pinned Lutin source archive and a compatible GMP build. The
[PIP benchmark guide](pip-benchmarks/README.md) covers `build.py` and
`check.py`, including the optional PIPLib and ISL backends.

## ChangeLog preparation

From a Git checkout, choose the revision range and run the wrapper from the
directory where you want the candidate written.

```sh
devtools/update_ChangeLog.sh ppl_1_2_release..HEAD
```

The wrapper passes the non-merge history to [git2cl.pl](git2cl.pl) and writes
`ChangeLog.new` for review. The main `ChangeLog` contains entries
dated from 2026 onward. Older entries are in
[ChangeLog_2009-2025](../ChangeLog_2009-2025) and
[ChangeLog_2001-2008](../ChangeLog_2001-2008). Release archives ship all three
logs and the converter. The wrapper needs the Git history for the
requested range.

## Other checkout utilities

- `bump_copyright_years.sh FROM_YEAR TO_YEAR` extends matching BUGSENG
  notices in tracked files under the current directory.
- `print_nonascii_lines.sh FILE...` prints lines containing non-ASCII
  characters.
- `generate_dox_biblio.sh FILE.bib` uses `bibtex2html` to render a Doxygen
  bibliography fragment. `test_generate_dox_biblio.py` exercises this optional
  tool with test fixtures.

---

Copyright (C) 2026 BUGSENG srl (https://bugseng.com)

Permission is granted to copy, distribute and/or modify this document
under the terms of the GNU Free Documentation License, Version 1.2
or any later version published by the Free Software Foundation,
with no Invariant Sections, no Front-Cover Texts, and no Back-Cover Texts.
The license is included, in various formats, in the `doc` subdirectory
of each distribution of the PPL in files named `fdl.*`.
