Copyright (C) 2001-2010 Roberto Bagnara \<bagnara@cs.unipr.it\>

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE.

The XSB interface to the Parma Polyhedra Library (PPL) is loaded as a
native foreign module by the XSB interpreter.

# Configuring and Checking the XSB Interface

Put the directory containing the XSB command `xsb` on PATH before
configuring the PPL. XSB 5.0.0 or later is required. XSB must include
its foreign-interface headers and support compiling and loading native
foreign modules. For a Git checkout of the PPL, first generate the
configuration files as described in [README.configure.md](../../../README.configure.md).

Use a separate build directory, replacing the paths below with your
XSB, PPL source and GMP locations:

```
$ export PATH="/path/to/xsb/bin:$PATH"
$ mkdir ppl-xsb-build
$ cd ppl-xsb-build
$ /path/to/ppl/configure --enable-interfaces=xsb_prolog \
    --with-gmp=/path/to/gmp --disable-static \
    --disable-documentation --disable-ppl_lpsol --disable-ppl_lcdd
$ make
$ make -C interfaces/Prolog check
```

The usual compiler and linker options, including the configured GMP
include and library paths, are passed to XSB's foreign-module build.
Select compatible C and C++ compilers and GMP as described in
[README.configure.md](../../../README.configure.md).  The checks above run the hand-written predicate
checker, the generated interface tests, both CLP(Q) suites and native
integer-conversion boundary checks.

The integer adapter uses the XSB headers' XSB\_MININT and XSB\_MAXINT limits,
restricted to values representable by C++ long. It supports boxed integers
beyond the immediate integer-tag range. The boundary checks run inside XSB
and verify signed and unsigned round trips, the declared limits and rejection
of values outside the adapter's output range. Exporting a PPL coefficient
outside that interval raises `ppl_representation_error/2`, including the
C++ long minimum when XSB uses a symmetric integer range.

Compiler and linker options are written to response files in the build
directory and passed to the C++ compiler using its `@file` syntax.  This
avoids long quoted option strings in XSB's input reader.  The files are
removed by `make clean`.

On macOS, configure selects the native XSB executable from its
configuration directory when available.  This preserves the dynamic
library search path set by Libtool for loading the uninstalled PPL;
XSB's shell launcher can lose this environment setting.
