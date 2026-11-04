Copyright (C) 2001-2010 Roberto Bagnara \<bagnara@cs.unipr.it\>

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE.

The Ciao Prolog interface to the Parma Polyhedra Library (PPL) provides
an importable Prolog module backed by the PPL shared library.

# Configuring and Checking the Ciao Interface

Put the directory containing `ciao` and `ciaoc` on PATH before
configuring the PPL.  Configure queries Ciao for its foreign-interface
headers and platform-specific module suffix, and selects the compiler
beside that installation.  CIAOC can explicitly select another compiler.

For a Git checkout, generate the configuration files as described in
[README.configure.md](../../../README.configure.md).  Use a separate build directory, replacing these paths
with your Ciao installation, PPL source directory, and GMP prefix:

```
$ export PATH="/path/to/ciao/build/bin:$PATH"
$ mkdir ppl-ciao-build
$ cd ppl-ciao-build
$ /path/to/ppl/configure --enable-interfaces=ciao_prolog \
    --with-gmp=/path/to/gmp --disable-static \
    --disable-documentation --disable-ppl_lpsol --disable-ppl_lcdd
$ make
$ make -C interfaces/Prolog check
```

Shared libraries must remain enabled for this interface.  The checks
run the hand-written predicate checker and the generated interface tests
for the configured domains. With the standalone Polyhedron interface selected,
the legacy checker also exercises timeout delivery and reset for both closed
and NNC polyhedra, and both CLP(Q) suites run. Timeout tests require watchdog
support. See [README.configure.md](../../../README.configure.md) for interface selection.

Select compatible C and C++ compilers and GMP as described in
[README.configure.md](../../../README.configure.md).  Ciao compiles the generated C glue using its own
configured foreign compiler and linker.  On macOS, DEVELOPER\_DIR and
SDKROOT should select a matching Xcode or Command Line Tools toolchain.
The test executables are built with `ciaoc -S`, so macOS preserves the
dynamic-library search path supplied by Libtool for the uninstalled PPL.

## Using the Installed Module

After `make install`, import `ppl_ciao` from the PPL library directory
(normally `prefix/lib/ppl`) in your Ciao program.  For example:

```
:- module(_, [main/0], []).
:- use_module('/path/to/prefix/lib/ppl/ppl_ciao').
:- use_module(library(write), [write/1]).
:- use_module(library(streams), [nl/0]).
```

```
main :-
    ppl_initialize,
    ppl_version(Version),
    write(Version), nl,
    ppl_finalize.
```

Compile this program with `ciaoc -o example example.pl`.  Keep the
Ciao installation available for compiling and running clients.
Call `ppl_initialize/0` before other PPL predicates and
`ppl_finalize/0` when finished.

The installed module includes Ciao's generated glue and compiled files.
Keep these files together and rebuild the interface after upgrading Ciao.
