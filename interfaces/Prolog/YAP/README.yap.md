Copyright (C) 2001-2010 Roberto Bagnara

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE.

The YAP Prolog interface to the PPL is a dynamically loaded module.
It requires YAP's C foreign interface, dynamic loading, and propagation
of foreign exception terms to Prolog `catch/3`. Compatibility depends
on the runtime build. Run the YAP binding tests and the installed-client
check with the runtime you intend to use.

## Using the installed interface

With --enable-shared, consult the installed script in pkgdatadir, normally
\<prefix\>/share/ppl:

```
:- consult('<pkgdatadir>/ppl_yap.pl').
```

The native module is in pkglibdir, normally \<libdir\>/ppl. The generated script
resolves its actual platform filename relative to the loader's directory,
including custom --libdir/--datadir layouts. Keep that relative layout when
relocating the installation; DESTDIR is not embedded in the loader.

The module invokes ppl\_initialize/0 automatically. Call ppl\_finalize/0 when
the application no longer needs the library. The operating-system loader must
also be able to locate libppl and GMP. Run installcheck with the YAP runtime to
exercise the installed script and native predicates.

## Verified YAP 8.0.2 setup on Apple Silicon

The macOS ARM64 validation used YAP 8.0.2 from upstream revision
`18cee3ed23055912414ec906d63971da919f8e28` and GMP 6.3.0. The YAP source
changes below were applied to that revision. [YAP upstream sources](https://github.com/vscosta/yap)

- Omit `ADD_SUBDIRECTORY(CXX)` in `CMakeLists.txt`. The PPL adapter uses
  YAP's C interface. Disable XML2YAP in the CMake configuration.
- In `C/c_interface.c`, change `YAP_Throw` to call
  `Yap_ThrowError(USER_DEFINED_EVENT, t, NULL)`. This preserves the term
  passed to the foreign interface so Prolog's `catch/3` receives it.
- Remove the unconditional `writeln(E/E0)` in the exception clause of
  `$catch` in `pl/control.yap`. This keeps caught exceptions out of the
  test output.

Set `yap_source`, `yap_build`, `yap_prefix`, and `gmp_prefix` to absolute
paths. Build the patched runtime and supplement its installed headers with
the files used by its C interface.

```sh
cmake -S "$yap_source" -B "$yap_build" \
    -DCMAKE_INSTALL_PREFIX="$yap_prefix" -DCMAKE_BUILD_TYPE=RelWithDebInfo \
    -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_PREFIX_PATH="$gmp_prefix" \
    -DWITH_PACKAGES=OFF -DWITH_MPI=OFF -DWITH_R=OFF -DWITH_SWIG=OFF \
    -DWITH_Python3=OFF -DWITH_XML2YAP=OFF
cmake --build "$yap_build" --parallel 8
cmake --install "$yap_build"
mkdir -p "$yap_prefix/include/os"
cp "$yap_build/config.h" "$yap_prefix/include/Yap/config.h"
cp "$yap_source/include/YapEncoding.h" "$yap_source/include/YapInit.h" \
    "$yap_prefix/include/Yap/"
cp "$yap_source/os/encoding.h" "$yap_prefix/include/os/"
```

From a separate PPL build directory, set `ppl_source` to the absolute
path to the PPL source and use the same YAP installation for configuration
and testing. The source-only validation used this configuration.

```sh
export PATH="$yap_prefix/bin:$PATH"
export CPPFLAGS="-I$yap_prefix/include -isystem $yap_prefix/include/Yap"
export LDFLAGS="-L$yap_prefix/lib -Wl,-rpath,$yap_prefix/lib"
"$ppl_source/configure" --enable-interfaces='c++ yap_prolog' --enable-shared \
    --enable-check=quick --disable-documentation --disable-install-manuals \
    --with-gmp="$gmp_prefix"
```

On this YAP revision the default top level hung when the PPL test drivers
fed commands through standard input. Do not run the stock `make check` of
the YAP interface with such a runtime: its driver can also grow without
bound, by several GB of memory within seconds. The source archive leaves the choice
of a batch runner to the builder. For the verified `distcheck`, the
`YAP_PROLOG` make variable selected a batch runner. It consulted each driver and called
`main` through `yap -q -g`, exiting with success or failure. It passed the
rest of the script as input after consuming the initial `main.` line.
It ran the CLPQ drivers from temporary copies beside the build-tree loader.
These drivers load `../tests/clpq.pl` or `../tests/clpq2.pl` relative to
the copy; in a separate build directory, copy those files temporarily from
`interfaces/Prolog/tests` in the source tree.
For CLPQ2 it consumed the newline left by `read_term/2`, by replacing the
driver's empty `eat_eol/0` with one that reads a pending newline, and supplied a
final `halt.` input command. The runner pointed `DYLD_LIBRARY_PATH` at the
unpacked build's `src/.libs` for these tests and used the staged library
directory for the installed-client check.

With that setup, a clean `distcheck` passed the legacy and generated YAP
suites, both CLPQ comparisons, and the installed-client check.
