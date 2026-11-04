Copyright (C) 2001-2010 Roberto Bagnara \<bagnara@cs.unipr.it\>

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE.

The SICStus Prolog interface to the Parma Polyhedra Library (PPL)
provides a prelinked interpreter, `ppl_sicstus`, and, when shared
libraries are enabled, a native foreign resource for loading into the
ordinary SICStus interpreter.

# Configuring and Checking the SICStus Interface

Put the directory containing the SICStus command `sicstus` on PATH
before configuring the PPL. SICStus 4.10.1 or later is required. The
installation must include the foreign-interface headers and the `splfr`
and `spld` build tools.
Configure locates these tools beside the selected SICStus installation.
For a Git checkout of the PPL, first generate the configuration files
as described in [README.configure.md](../../../README.configure.md).

Use a separate build directory, replacing the paths below with your
SICStus, PPL source and GMP locations:

```
$ export PATH="/path/to/sicstus/bin:$PATH"
$ mkdir ppl-sicstus-build
$ cd ppl-sicstus-build
$ /path/to/ppl/configure --enable-interfaces=sicstus_prolog \
    --with-gmp=/path/to/gmp \
    --disable-documentation --disable-ppl_lpsol --disable-ppl_lcdd
$ make
$ make -C interfaces/Prolog check
```

The checks run the hand-written predicate checker, the generated
interface tests and both CLP(Q) suites through the prelinked interpreter.
The generated tests cover the configured domain instantiations.

Select compatible C and C++ compilers and GMP as described in
[README.configure.md](../../../README.configure.md).  Set CC and CXX when running configure if the default
compilers are unsuitable. The build passes the configured CC and CXX
to both `splfr` and `spld` and requests C++ linking.

On macOS, use compilers and an SDK from the same Xcode or Command Line
Tools installation.  Set DEVELOPER\_DIR and SDKROOT consistently when
necessary.  Configure queries SICStus for its native foreign-resource
suffix.

The prelinked interpreter uses the static SICStus runtime on macOS, so
the SICStus installation must include its `libsprt*.a` archive.  This
does not require static PPL libraries.  The interpreter locates its boot
files in the original SICStus installation; keep that installation
available after installing the PPL.

## Foreign Resources

The prelinked `ppl_sicstus` interpreter contains a static foreign
resource produced by `splfr --static`.  This remains available when the
PPL itself is configured with `--disable-static`.

With shared libraries enabled, the build also produces the loadable
`ppl_sicstus` foreign resource and its Prolog loader, `ppl_sicstus.pl`.
Libtool manages the dynamic resource and its dependencies on the PPL
library during the build and installation.

With the default library-directory layout, `make install` places the
loader and foreign resource together in `prefix/lib/ppl`.  Replace
`prefix` below with the PPL installation prefix.  Load the interface in
the prelinked interpreter with:

```
$ prefix/bin/ppl_sicstus -l prefix/lib/ppl/ppl_sicstus.pl
```

Or, when shared libraries were enabled, load the dynamic resource in
the ordinary SICStus interpreter with:

```
$ sicstus -l prefix/lib/ppl/ppl_sicstus.pl
```

Use the corresponding directory if configure was given a custom
`--libdir`.

Static and dynamic foreign resources use separate interface objects.
SICStus requires different API dispatch settings for a resource
prelinked into an interpreter and a resource loaded dynamically.
