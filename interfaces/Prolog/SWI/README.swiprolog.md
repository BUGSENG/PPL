Copyright (C) 2001-2010 Roberto Bagnara

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE.

The SWI-Prolog interface to the Parma Polyhedra Library (PPL) is
available both as a statically linked module or as a dynamically
linked one.  Configure requires SWI-Prolog version 5.6.0 or later;
PPL 2.0 was tested with SWI-Prolog 10.0.2.

Running `make check` also requires SWI-Prolog's standard unit-test library,
`library(plunit)`.  On Debian and Ubuntu this is included in the
`swi-prolog-core-packages` package; installing only the Prolog engine is
not sufficient to run these tests.

# The `ppl_pl` Executable

When shared libraries are disabled, the installed `ppl_pl` executable is
an SWI-Prolog shell with PPL linked into it. Its PPL predicates are available
without a separate loader. Shared builds provide the native module instead;
`ppl_pl` remains available in the build directory for the regression tests.

## Loading the SWI-Prolog Interface Dynamically

With --enable-shared, load the installed script from the configured pkgdatadir,
normally \<prefix\>/share/ppl:

```
:- consult('<pkgdatadir>/ppl_swiprolog.pl').
```

The script resolves the platform module relative to its own location, using
the relationship between pkgdatadir and pkglibdir selected during the build.
The native module is installed in pkglibdir, normally \<libdir\>/ppl. A custom
--libdir or --datadir is supported. Keep those directories' relative layout
when relocating a package; DESTDIR is only an installation staging directory.
The loader does not depend on the application's working directory or on adding
pkglibdir to SWI's foreign-library search path.

Loading the native module invokes ppl\_initialize/0 automatically. Unloading it
with unload\_foreign\_library/1 invokes ppl\_finalize/0. For direct module loading,
use its actual installed filename, including the platform suffix, for example:

```
:- load_foreign_library('<pkglibdir>/libppl_swiprolog.so').
:- unload_foreign_library('<pkglibdir>/libppl_swiprolog.so').
```

The operating-system loader must still be able to locate libppl and GMP through
the installed library paths or its ordinary runtime search configuration.
Run `make DESTDIR="<stage>" installcheck` to exercise the installed loader.
