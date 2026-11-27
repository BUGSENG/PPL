Copyright (C) 2001-2010 Roberto Bagnara

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE.

# Using the OCaml interface

## Build requirements

The PPL OCaml interface provides the `Ppl_ocaml` module and uses Zarith for
arbitrary-precision integers. Use Zarith built for the selected OCaml compiler.
Configure verifies the numerical module and public C conversion API, and
requires a matching `ocamlmklib`.

Configure discovers Zarith with `ocamlfind` when available, then checks the
compiler's standard `zarith` directory. Use `--with-zarith=DIR` to select a
package directory containing `zarith.cma`, `z.cmi` and `zarith.h`. Native-code
support also requires `zarith.cmxa` for the same toolchain. MLGMP and MPFR
are no longer required by this interface.

## Configuration and installation

The selected OCaml package root defaults to `${libdir}/ocaml`, where `libdir`
is the configured PPL library directory. `--with-ocaml-libdir=DIR` selects
another root, such as an OCaml installation's site-library directory.
The PPL package is installed under `<root>/ppl` and shared stubs under
`<root>/stublibs`, including when the root is overridden.

The package contains `META`, `.cmi`/`.mli` files, bytecode archives and,
when the native compiler is available, native archives. Shared builds provide
the C stub library and, where native Dynlink is supported, `ppl_ocaml.cmxs`.

Set `PPL_LIBDIR` to the configured PPL library directory and `PPL_OCAML_ROOT`
to the selected OCaml package root. The following POSIX-shell example uses
the defaults for an installation under `/usr/local`. Replace the root
assignment with the directory supplied to `--with-ocaml-libdir` when that
option was used:

```sh
PPL_LIBDIR="/usr/local/lib"
PPL_OCAML_ROOT="$PPL_LIBDIR/ocaml"
export OCAMLPATH="$PPL_OCAML_ROOT${OCAMLPATH:+:$OCAMLPATH}"
export CAML_LD_LIBRARY_PATH="$PPL_OCAML_ROOT/stublibs${CAML_LD_LIBRARY_PATH:+:$CAML_LD_LIBRARY_PATH}"
```

Zarith must also be discoverable by Findlib and the OCaml runtime. If Zarith
is installed separately, add its package parent to `OCAMLPATH` and the
directory containing its shared stubs to `CAML_LD_LIBRARY_PATH`. The platform
loader must find `libppl` and GMP. Native or custom-runtime linking from a
nonstandard or relocated prefix may need the flags reported by
`ppl-config --interface=C++ --application --ldflags`.

## Using the installed package

Save the following program as `my_program.ml`. It uses Zarith's `Z.t`
coefficients to construct a MIP problem with a constant objective, solves it,
and formats the resulting rational value with `Q.make` and `Q.to_string`.
It prints the native PPL version and the optimal value `7`. Check the version
against those supported by your application. These domain-independent MIP
functions are available regardless of the selected numerical-domain instances.

```ocaml
open Ppl_ocaml

let () =
  let objective = Coefficient (Z.of_int 7) in
  let problem = ppl_new_MIP_Problem 1 [] objective Maximization in
  match ppl_MIP_Problem_solve problem with
  | Optimized_Mip_Problem ->
      let numerator, denominator = ppl_MIP_Problem_optimal_value problem in
      Printf.printf "PPL %s\nOptimal value: %s\n"
        (ppl_version ()) (Q.to_string (Q.make numerator denominator))
  | _ -> failwith "Expected an optimized MIP problem"
```

With Findlib and the package on its search path, build and run a bytecode client:

```sh
ocamlfind ocamlc -package ppl -linkpkg -cc c++ \
  -I "$PPL_LIBDIR" my_program.ml -o my_program
./my_program
```

For a native client:

```sh
ocamlfind ocamlopt -package ppl -linkpkg -cc c++ \
  -I "$PPL_LIBDIR" my_program.ml -o my_program.opt
./my_program.opt
```

Use the C++ compiler configured for PPL as the `-cc` driver for native or
custom-runtime linking; `c++` in these examples denotes that driver. The
`-I "$PPL_LIBDIR"` option makes the installed core library available during
linking. The package metadata loads Zarith before PPL and records the C
library dependencies. This driver selection also preserves C++ exception
handling with older OCaml toolchains on macOS whose default linker commands
disable compact unwind information.

To use the ordinary OCaml toplevel, make Findlib's support files visible:

```sh
OCAML_FINDLIB_DIR="$(ocamlfind query findlib)"
ocaml -noinit -I "$OCAML_FINDLIB_DIR/.." -I "$OCAML_FINDLIB_DIR"
```

Then enter:

```ocaml
#use "topfind";;
#require "ppl";;
#use "my_program.ml";;
```

Without Findlib, set `ZARITH_DIR` to the matching installed Zarith package
directory, ensure its shared stubs are discoverable, and supply the archives
explicitly:

```sh
PPL_OCAML_DIR="$PPL_OCAML_ROOT/ppl"
ocamlc -cc c++ -I "$ZARITH_DIR" -I "$PPL_OCAML_DIR" \
  -I "$PPL_LIBDIR" zarith.cma ppl_ocaml.cma my_program.ml -o my_program
./my_program
```

Shared builds use an ordinary OCaml runtime. Builds configured with
`--disable-shared` retain the custom-runtime/static-stub path. Use
`ocamlc -custom -cc c++` for an explicitly custom-runtime client. Native
archives are available when `ocamlopt` and native Zarith are present.

## API documentation

The OCamldoc reference in a configuration-independent manual documents
`Ppl_ocaml_globals`: the domain-independent types and functions that are
always enabled. The configuration-dependent reference documents the installed
`Ppl_ocaml` module, including the numerical-domain instances selected during
configuration. `Ppl_ocaml` includes `Ppl_ocaml_globals` automatically.
Consult the reference matching your installed configuration for available
domain operations and their signatures.

## Linear expressions

Native conversion of a `linear_expression` uses an explicit work list.
Supply finite, acyclic expressions. Conversion preserves grouping and applies
the configured coefficient rules at each operation. Large expressions require
corresponding heap storage and processing time, with native stack usage
independent of tree depth.

## Exceptions from native operations

The binding releases native temporaries before raising the corresponding
OCaml exception. String-bearing exceptions carry the native diagnostic.
After catching an exception, follow the called operation's documented
failure guarantees when reusing a native object.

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
