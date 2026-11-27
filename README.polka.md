Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

See below for the copying conditions.

# Standalone Polka development comparison

polka\_lcdd is an optional development tool for comparing the relative
efficiency of PPL's closed rational H/V conversions. It is single-threaded,
disabled by default, and not installed. libppl and ordinary PPL programs do
not acquire a Polka, APRON or OCaml dependency.

Use the standalone Polka core distributed in Lutin 2.71.15:
  https://www-verimag.imag.fr/DIST-TOOLS/SYNCHRONE/pool/lutin.v2.71.15.tgz
  SHA256 479aa7d8a10735afaaf9a7b5794bd2df4047f5829c32a6e0388591d7a7debe4d
The OPAM package metadata is:
  https://opam.ocaml.org/packages/polka/polka.2.71.15/

This identifies the packaging version, not a newly released numerical core.
The historical standalone NewPolka 2.1.0c documentation describes this API
family. APRON's modern
NewPolka interface is a different API and is not used by this tool.

## Building the external dependency

Download the pinned archive separately, then run from the PPL source tree:

```
sh devtools/build_standalone_polka.sh \
  /path/to/lutin.v2.71.15.tgz /new/private/build-directory \
  /private/polka-prefix /path/to/gmp-prefix
```

The helper verifies the archive hash, applies its sibling source patch and
compiles only the eight C/GMP numerical modules. It does not fetch sources
or build Lutin, OCaml bindings, APRON or MPFR. It requires a C compiler,
archiver, tar, patch and a SHA256 utility. CC, CFLAGS, CPPFLAGS and AR may be
selected explicitly. The default CFLAGS are -O2 -g -std=c18, with assertions
enabled. Use matching architecture and ABI flags for the dependency and PPL.
The helper installs the Polka license as `LICENSE.Polka` and preserves the
upstream archive's separate `LICENSE.Lutin` in the private prefix.

`devtools/standalone-polka-c.patch` modifies Bertrand Jeannet's
`lib/polka/cherni.c` from that archive. The archived `polka.opam` declares
the Polka component licensed under the GNU Lesser General Public License,
version 2.1 or later. The patch uses the same terms. See
[`COPYING.LGPL-2.1`](COPYING.LGPL-2.1).

Configure PPL with --with-polka=/private/polka-prefix and build normally.
--with-polka alone searches the compiler's usual paths. POLKA\_CPPFLAGS and
POLKA\_LIBS override the defaults, for example for a different library
directory. A native configure conversion verifies that polka\_integer is 3
(the GMP variant) and that the required API works. Fixed-width numerical
variants are unsuitable for this adapter. The C header's enum Boolean type
is retained under renamed identifiers; substituting C++ bool would change
the ABI. All optional detection and tests are skipped by --without-polka.

## Conversions, failures and limits

Both directions use exact GMP arithmetic and non-strict rational polyhedra.
The input format is the same H/V format as ppl\_lcdd. Explicit row counts
are required; \*\*\*\*\* counts are rejected. Empty H input means universe;
empty V input means empty. Nonempty ray/line-only V input includes the
origin. Ray/line markers are zero; point markers are one, independently of
their common rational denominator. Empty H output uses a contradiction.

The legacy core uses fixed conversion workspaces. The normal executable
retains the historical 25,000-row default; it is not an unbounded solver.
On platforms supporting long options, select a different capacity with:

```
polka_lcdd --polka-max-rows=50000 problem.ine
```

This option belongs only to polka\_lcdd. It accepts a positive decimal integer
(leading zeros are allowed), and the last valid occurrence takes effect.
Each occurrence is validated, so a later valid value does not override an
earlier invalid one. The capacity is fixed before library initialization;
it bounds the temporary conversion table, not just input or output rows.
Input rows plus a reserved positivity/origin row, and the dimension plus
two homogeneous columns, must fit. There is no in-process workspace growth.

Unsafe capacities are rejected before opening input or output. Counts,
dimension-dependent products and allocation byte sizes are checked before
entering the library. The saturation table's signed-int product is checked
too: for 16-bit saturation words it needs 2\*N\*ceil(N/16) bytes, and N=185361
overflows a signed 32-bit element count. A 64-bit host does
not remove that limit. Even a value passing these checks can exhaust memory;
the old library does not provide general allocation-failure recovery.

Saturation storage alone is about 78 MB at 25,000 rows, 313 MB at 50,000 and
1.25 GB at 100,000, before dimension-dependent GMP storage and conversion
allocations. Larger workspaces also affect conversion locality and timing.
Retain the default where it suffices; select and report a larger capacity
for individual problems requiring it. For example, the archived MIT41 and
cyclic25 examples require more than the default capacity.

If intermediate conversion fills the table, the supplied dependency patch
writes 'Polka: Chernikova: out of table space' to stderr and exits with
failure. It removes the OCaml exception hook and its stdout diagnostic.
It does not alter successful conversion arithmetic or offer recovery from
the partially changed global workspace. This process-level policy is for
the standalone development executable, not a reusable exception API.

make check runs handwritten conversion, malformed-input, output and timing
controls, including runtime capacity selection, invalid/overflowing values
and rejection before input/output access. A separate check-only executable
defaults to seven workspace rows to exercise the same option with a different
default. The tests also trigger genuine Chernikova exhaustion on a cube and
check its known answer with sufficient capacity. Neither executable is
installed.

## Timing comparisons

Use -t to print one user-CPU conversion time on stderr. Input parsing,
rational denominator clearing, matrix assembly, library initialization,
output serialization and cleanup are outside the clock. Raw H constraints
(including homogeneous positivity) or V generators are attached lazily.
The timed poly\_minimize call includes sorting, the dual conversion and
representation minimization; input is not pre-sorted through a hidden
universe/constraint merge. This corresponds to ppl\_lcdd's timed request
for its minimized dual representation. It is a conversion comparison,
not an end-to-end input/output benchmark or a common algorithm primitive.

Use the same compiler, optimization, assertion policy, architecture and GMP
installation. Fix and report the workspace capacity for all Polka repeats.
Record workspace failures and timeouts rather than treating
them as timings. The existing timer rounds to hundredths of a second, so
zero times on tiny examples do not support speed ratios. Use inputs long
enough to measure, alternate execution order and report repeated timings
and their dispersion. Different representations and preprocessing costs
remain relevant when interpreting relative efficiency.

---

Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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
licenses along with the PPL, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: <https://bugseng.com/ppl>.
