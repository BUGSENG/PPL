Copyright (C) 2001-2010 Roberto Bagnara \<bagnara@cs.unipr.it\>

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE.

The PPL OCaml interface provides the Ppl\_ocaml module and uses Zarith for
arbitrary-precision integers. Use Zarith built for the selected OCaml compiler.
Configure verifies the numerical module and public C conversion API, and
requires a matching ocamlmklib.

# Configuration and installation

Configure discovers Zarith with ocamlfind when available, then checks the
compiler's standard zarith directory. Use --with-zarith=DIR to select a package
directory containing zarith.cma, z.cmi and zarith.h. Native-code support also
requires zarith.cmxa for the same toolchain. MLGMP and MPFR are no longer
required by this interface.

The OCaml package is installed in \<libdir\>/ocaml/ppl and shared stubs in
\<libdir\>/ocaml/stublibs. --with-ocaml-libdir=DIR selects a different parent
for both directories, for example an OCaml installation's site-library root.
The package contains META, .cmi/.mli files, bytecode archives and, when the
native compiler is available, native archives. Shared builds provide the C
stub library and, where native Dynlink is supported, ppl\_ocaml.cmxs.

## Using the installed package

With Findlib and the package on its search path, build a bytecode client with:

```
ocamlfind ocamlc -package ppl -linkpkg my_program.ml -o my_program
```

For a native client:

```
ocamlfind ocamlopt -package ppl -linkpkg -cc c++ my_program.ml -o my_program.opt
```

The package metadata loads Zarith before PPL. In an ordinary OCaml toplevel:

```
#use "topfind";;
#require "ppl";;
open Ppl_ocaml;;
```

For a nonstandard prefix, add \<libdir\>/ocaml to OCAMLPATH and
\<libdir\>/ocaml/stublibs to CAML\_LD\_LIBRARY\_PATH. The platform loader must also
find libppl and GMP. Native or custom-runtime linking from a nonstandard or
relocated prefix may need the flags returned by:

```
ppl-config --interface=C++ --application --ldflags
```

Without Findlib, supply the package directories and archives explicitly:

```
ocamlc -I "$ZARITH_DIR" -I "$PPL_OCAML_DIR" \
  zarith.cma ppl_ocaml.cma my_program.ml -o my_program
```

Use the C++ compiler configured for PPL as the -cc driver when linking native
or custom-runtime clients (c++ above is an example). This also preserves C++
exception handling with older OCaml toolchains on macOS that disable compact
unwind information in their default linker commands.

Shared builds use an ordinary OCaml runtime. --disable-shared builds keep
the custom-runtime/static-stub path; use ocamlc -custom -cc c++ for an explicitly
custom-runtime client. Native archives remain available when ocamlopt and
native Zarith are present.

## Migrating clients from MLGMP

Coefficients now have Zarith's Z.t type, replacing Gmp.Z.t. Rebuild clients
against the new interfaces and replace MLGMP integer construction and
operations with their Zarith equivalents. For example:

```
Gmp.Z.from_int 3     becomes Z.of_int 3
Z.sgn coefficient    becomes Z.sign coefficient
```

Remove open Gmp. PPL operation names and mathematical conventions are retained;
there is no implicit conversion from existing Gmp.Z.t values. Client-side
rational helper code can use Zarith's Q module, including Q.make for a numerator
and denominator. The old --with-mlgmp and --with-mpfr-lib configure options have
been replaced by --with-zarith.

## Borrowed views and garbage collection

### PIP solution trees

A `pip_tree_node` is a checked borrowed view of its `pip_problem`. Root and
child handles keep the owning problem reachable through garbage collection.
A child remains usable after the program drops its direct references to the
problem and parent-node handles.

Problem mutators invalidate all existing tree handles, including descendants
and bottom handles. Swapping problems invalidates handles for both operands.
Even a no-op or failed update may invalidate them. Every later tree operation,
including a node-kind predicate, raises `Invalid_argument`. Obtain a new root
with `ppl_PIP_Problem_solution` or `ppl_PIP_Problem_optimizing_solution` and
traverse it again after an update. Repeated solving queries without an update
preserve existing handles.

### Powerset iterators and disjuncts

Powerset iterators and disjunct views retain their owning powerset through
garbage collection. Disjunct views are read-only: construct an independently
owned domain copy before modifying a disjunct, then update the powerset
through its own operations.

Changes and queries that may normalize the powerset invalidate existing
views, including when the represented set is unchanged or an operation
fails. Subsequent access raises `Invalid_argument`. Obtain fresh iterators
and disjunct views after an invalidating operation. Iterator comparison and
removal require the same owner; iterator movement must stay within its
boundaries, and the end iterator cannot be dereferenced.

Single-disjunct removal advances and refreshes its supplied iterator; other
old iterators and all old disjunct views remain invalid. Range removal
invalidates all existing iterators, including its supplied boundary iterators.

The generated interface documents the operation-specific preservation and
invalidation rules. See the PPL 2.0 migration notes in `NEWS.md` for the
corresponding contracts in other language bindings.

## Checking an installation

make DESTDIR="\<stage\>" installcheck compiles and runs clients using the staged
package and its archives, tests a custom-runtime client, and exercises shared
and native-plugin loading when provided. If Findlib is available, it also
checks package discovery and #require loading. Build-tree tests separately
exercise large coefficients, collection/compaction, selective interfaces and
both compiled execution modes.
