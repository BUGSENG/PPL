Copyright (C) 2001-2010 Roberto Bagnara

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE.

The GNU Prolog interface to the Parma Polyhedra Library (PPL)
is available both as a PPL-enhanced GNU Prolog interpreter and as a
library that can be linked to GNU Prolog programs.  GNU Prolog
version 1.3.2(20100322) or later is required; PPL 2.0 was tested with
GNU Prolog 1.5.0.

# Configuring the PPL for Building the GNU Prolog Interface

Put the installed `gprolog` and `gplc` programs on PATH and configure
the PPL with a command like

```
/path/to/ppl-x.y/configure --enable-interfaces=gnu_prolog,cxx ...
```

Configuration obtains the include path and fixed-register options
from `gplc` and checks that the selected C++ compiler accepts the
runtime's register ABI.  Those options also apply to the separately
compiled foreign interface objects.  A runtime built with
`--disable-regs` requires no fixed-register options.

If the compiler cannot reserve the required registers, an explicit
request for the GNU Prolog interface fails.  Automatic interface
selection, including `--enable-interfaces=all`, warns and omits it.
Use a compatible C++ compiler or a GNU Prolog installation built with
`--disable-regs`.  For example, Intel LLVM cannot reserve all four
registers required by a register-enabled x86-64 GNU Prolog runtime.

Use the usual `--with-gmp`, `--with-gmp-lib` or `--with-gmp-build`
configure option when GMP is outside the compiler's library search
path.  These paths are also passed to the GNU Prolog linker.

## The `ppl_gprolog` Executable

The `ppl_gprolog` executable is simply the GNU Prolog interpreter with
the PPL statically linked.  The only thing you should do to use the
library is to call `ppl_initialize/0` before any other PPL predicate
and to call `ppl_finalize/0` when you are done with the library.

## Linking the Library To GNU Prolog Programs

The foreign declarations ppl\_gprolog.pl are installed in pkgdatadir, normally
\<prefix\>/share/ppl. The adapter libraries libppl\_gprolog.\* are in pkglibdir,
normally \<libdir\>/ppl, and libppl is in libdir. Use the directories selected by
configure, including any --libdir or --datadir overrides.

Choose the C++ compiler and options used for PPL and GMP; let that driver
select its C++ runtime rather than hardcoding -lstdc++. For example, with the
following variables set to the installation's actual directories:

```
CXX='c++ -std=c++20'
PPL_DATA_DIR='<pkgdatadir>'
PPL_ADAPTER='<pkglibdir>/libppl_gprolog.a'
PPL_FLAGS=$(ppl-config --interface=C++ --application --ldflags)
gplc --c-compiler "$CXX" -o myprog \
  "$PPL_DATA_DIR/ppl_gprolog.pl" source1.pl source2.pl "$PPL_ADAPTER" \
  -L "$PPL_FLAGS"
```

This example requires the static GNU Prolog adapter archive. Keep static
libraries enabled (`--enable-static`) when configuring PPL for this form of
linking. A loadable module is not a portable substitute for the archive; on
macOS it is a bundle and cannot be linked into an executable. Alternatively,
consult the program in the installed `ppl_gprolog` interpreter.

The operating-system loader must be able to locate any shared PPL/GMP
libraries at runtime. Static-only PPL installations need the full dependency
closure in the link flags. Add --no-top-level when the program has its own
initialization/main goal and does not need an interactive Prolog shell.
Run installcheck to compile an external client from the installed declarations
and adapter library as well as exercising the installed interpreter.
