Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

See below for the copying conditions.

# Packaging the Parma Polyhedra Library

This guide covers PPL 2.0.  It describes
upstream build and installation behavior; package names, dependency syntax,
subpackage divisions and distribution policy belong in downstream recipes.
See [README.configure.md](README.configure.md) for the complete configuration instructions and [NEWS.md](NEWS.md)
for source and binary compatibility changes.

The old debian/ and fedora/ recipe copies have been retired.  They targeted
PPL 0.9 and 0.10.2, respectively, and no longer described the build layout.
Use the canonical downstream repositories linked below. Review downstream
patches and recipe workarounds against the exact upstream and downstream
revisions in use.

## 1. Source, toolchain and dependencies

Use an upstream release archive made with `make dist` for a distribution
release.  It contains generated configure and Makefile.in files.
`make dist` also builds the distributed manuals, so it needs the
documentation tools described in `doc/README.doc.md` (Doxygen and LaTeX)
even in a build configured with --disable-documentation.  An archive made
with `make dist DIST_DOCS=` lacks the manuals and the license texts
`doc/agpl.txt`, `doc/gpl.txt` and `doc/fdl.txt`; it is not a release archive.  A Git
checkout needs the bootstrap tools and procedure in [README.configure.md](README.configure.md);
`autoreconf -fi` regenerates the Autoconf, Automake and Libtool files.
Record the source checksum, downstream changes and build configuration.
Do not require downloads during configuration, compilation or tests.

The current library requires a C17 (also called C18) compiler and a C++20
compiler.  Configure checks the language modes and floating-point controls.
Old recipes forcing C++03, C++11 or C++14 are unsuitable for this version.
Use matching C/C++ toolchains and the distribution's normal ABI settings.

GMP 6.3.0 or later, including its C++ interface, is required.  Stock GMP is
supported.  The integer relocation extension described in
README.gmp-relocation.md is optional; it is not a packaging prerequisite.
GMP headers and libraries must describe the same configuration, and its
C++ ABI must be compatible with the PPL compiler.  When cross-compiling,
configure cannot run the GMP library-version probe; the builder must check
the target installation.  Exception support in GMP is needed for the
out-of-memory handling tests described in [README.configure.md](README.configure.md).

Foreign language bindings and demonstration programs add their own build
and runtime dependencies.  Select them explicitly instead of letting the
runtimes installed on the build host determine the package contents.
Documentation regeneration uses a separate toolchain: see doc/README.doc.md
for Doxygen, Graphviz, TeX and related requirements.  Creating documentation
archives also requires GNU tar, selected by configure as DOC\_TAR.
StrictDoc is optional for browsable requirements; [README.configure.md](README.configure.md) describes
its selection.

## 2. Choose the package contents explicitly

For example, an out-of-tree build of the C++ and C libraries can use:

```
mkdir build
cd build
../configure --prefix=/usr \
  --enable-interfaces='c cxx' --enable-check=quick \
  --disable-documentation --disable-install-manuals --without-strictdoc \
  --disable-ppl_lpsol --disable-ppl_lcdd --disable-ppl_pips
make -j4
make check
```

Set CC, CXX, CPPFLAGS, CFLAGS, CXXFLAGS and LDFLAGS through the usual
configure interface to carry distribution optimization, hardening and
reproducibility flags.  Preserve the floating-point semantics selected by
configure.  Options such as -ffast-math can invalidate the required rounding
and exception behavior.  Test LTO and hardening on the actual target rather
than inheriting old compiler-specific workarounds from PPL 1.2 recipes.

Choose --enable-shared/--disable-shared and --enable-static/--disable-static
according to policy.  The example does not choose an assertion or thread
safety policy; see [README.configure.md](README.configure.md) for those independent choices.

--enable-interfaces accepts the binding names documented by configure
--help.  For instance, add swi\_prolog only when that binding is intended
and its runtime is a declared dependency.  Select interface instantiations
with --enable-instantiations when a reduced foreign API is wanted.  This
controls generated bindings, not the domains in the C++ library.  Record
both selections so downstream users know which constructors and operations
are available.  An omitted instantiation is not a runtime feature probe.

The normal system library uses GMP coefficients.  Alternative coefficient
configurations affect the public ABI; do not install incompatible variants
under the same library and header identities.  Do not assume that a local
configuration of one binding is compatible with every other PPL package.

## 3. Staging, multiarch and documentation

Configure the final installation prefix, not the packaging staging path:

```
make DESTDIR="$stage" install
```

Here `$stage` is an absolute directory owned by the package build.  Choose
the final prefix for the target platform; /usr in the example is a Linux
distribution convention, whereas macOS packages normally use another prefix.
Use --libdir and --includedir for the distribution's library and header layout,
for example a target triplet directory.  DESTDIR is prepended at install
time and must not be embedded in installed runtime paths or discovery data.
Check the resulting file manifest before splitting packages.

The generated public headers ppl.hh and ppl\_c.h contain configuration and
architecture-dependent definitions.  Do not assume that headers from two
architectures or coefficient configurations are byte-identical.  A
multiarch include directory, or a downstream-maintained dispatch header,
can avoid collisions.  Any dispatch must cover that distribution's actual
supported targets.  The retired Fedora wrappers' historical architecture
list is not a supported-target list for PPL 2.0.

Split runtime libraries, development headers, selected bindings and manuals
according to downstream policy.  Libtool .la files and static archives may
be removed by that policy.  The installed-consumer checks use normal linker
search paths and do not require .la files; run them after package cleanup.
RPATH policy and loader paths also need checking in the final package.

--disable-documentation suppresses automatic documentation generation.
--disable-install-manuals independently suppresses automatic installation of
HTML, PDF and PostScript manuals, including prebuilt manuals in release
archives.  Installation of text notices and licences remains enabled.
Both options are needed for an architecture-only build that neither generates
nor installs manuals.  With the default --enable-install-manuals, prebuilt
manuals are installed even if generation is disabled; absent manuals are
skipped in that case.  Explicit make install-html/install-pdf/install-ps
remain available for a separate documentation package.

For reproducible documentation, export a fixed SOURCE\_DATE\_EPOCH (the source
or release timestamp, in seconds since the Unix epoch) before regenerating
manuals.  Use the same tool/font versions and build configuration.  Doxygen
timestamps are disabled; TeX uses the epoch for its title and PDF dates,
and the manual style omits PDF illustration source-path metadata.
Doxygen uses fixed relative input roots to stabilize directory-page names.
Documentation tar archives have sorted entries, numeric owner/group zero,
normalized permissions, no atime/ctime or process-dependent PAX names, and
mtime set to SOURCE\_DATE\_EPOCH (zero when unset).  Gzip omits input names
and timestamps.  DOC\_TAR selects the GNU tar executable; configure searches
for gtar and tar with the required features.  Compare independently built
artifacts; existing prebuilt manuals must have been generated consistently.
See doc/README.doc.md for commands and the documentation regression check.

## 4. Test the build and the installed interface

--enable-check=quick selects a reduced set of numeric instantiations in the
C++ regression suites.  --enable-check=thorough selects the broader set.
Foreign-interface tests and demonstration tests are not reduced by that
switch.  The Git tree defaults to thorough; make dist changes the release
archive default to quick.  Set the option explicitly and report it with
test results.  Measure current runtimes instead of relying on historical
comments in PPL 1.2 recipes.

Run make check for the selected configuration and enforce its exit status.
Keep test-suite.log and failed-test logs.  A blanket `make check || true`
hides regressions.  Report any target-specific omission with its exact test,
configuration, failure and tracking issue; several downstream omissions
still need reproduction against the current tree.

Upstream provides native staged-consumer tests:

```
make DESTDIR="$stage" install
make DESTDIR="$stage" installcheck
```

These compile and run external C++ clients against the staged public header
and library when cxx is selected, including manual-initialization variants.
They also exercise each configured C or foreign-language binding, and compile
C/C++ clients using the installed pkg-config metadata when pkg-config and
Python 3 are available.  They need the selected compilers and runtimes at
check time.  They use installed files without requiring Libtool archives;
run them with the package's final library selection and loader environment.
They do not replace the numerical regression suites.  Installation checks
execute native programs: cross builds must run them on the target or under
an appropriate emulator.

Check the installed headers, SONAMEs, dependency closure and a small external
application in addition to in-build-tree tests.  Test package splitting and
loader paths after installation.  A native test on one architecture does
not settle a historical PPC64, 32-bit, Windows or LTO failure.

For cross builds, distinguish build tools from target programs and provide
--build/--host and the target GMP paths.  Do not try to execute a target
ppl-config on the build host.  Cross compilation cannot establish runtime
floating-point or binding behavior; run those checks on the target or an
appropriate emulator and record what could not be tested.

## 5. Discovery and the 2.0 transition

The installed ppl-config executable reports the configured installation:

```
ppl-config --version --coefficients --includedir --libdir
ppl-config --interface=C++ --application --cppflags --cxxflags --ldflags
ppl-config --interface=C --application --cppflags --cflags --ldflags
```

It links the PPL library and is a target executable.  --prefix and
--exec-prefix override directory expansion in configured flags, including
${prefix}, ${exec\_prefix}, ${includedir} and ${libdir} tokens. Emitted flag
words are shell-quoted; the makefile examples below preserve those word
boundaries. `--format=sh` emits assignments for shell consumers.
`--application` reports the installed interface and dependency flags,
including any required floating-point options. Use `--library` to inspect
the flags used to build PPL itself. Literal absolute paths in dependency
flags remain absolute. Use directory tokens when such paths should relocate.
For a nonstandard GMP installation, configure with `--with-gmp` or its
`--with-gmp-include` and `--with-gmp-lib` options to record the dependency
paths. If GMP was found through custom builder `CPPFLAGS` or `LDFLAGS`,
supply those search paths explicitly when building the client.

Installed pkg-config modules are ppl for the C++ interface and ppl\_c for the
C interface.  Only selected public interfaces advertise a module.  The
ppl\_private module carries private platform link dependencies; it is not a
public interface. The website's [application build instructions](https://bugseng.com/ppl/download/requirements/#compiling-and-linking-applications)
provide complete C and C++ GNU make examples using these modules. Keep library
flags after object files in link commands.

The modules require GMP's gmpxx/gmp metadata for static dependencies.  They
include required floating-point and thread options, not the library build's
optimization or warning flags.  Use a matching C++ ABI/toolchain.  Static C
linking also needs the C++ runtime selected by configure; PPL\_CXX\_LIBS can
provide a target-specific override, checked by compiling and linking without
running target code.

### Application Makefiles Using ppl-config

Save the selected example as `Makefile` beside `myprogram.cc` or `myprogram.c`
and run GNU make. Use `gmake` where that is its installed name. Recipe lines
start with a tab. Set `PPL_CONFIG` on the make command line to select another
installed executable, for example `make PPL_CONFIG="/path with spaces/bin/ppl-config"`.

Each query requests one flag category, so its output is an unlabelled flag
list. GNU make inserts that list into the recipe before the shell parses it,
preserving the quoting printed by `ppl-config`. The link recipe places the
returned libraries after the object files.

For C++20, use:

```makefile
CXX = c++
CXXFLAGS = -std=c++20
PPL_CONFIG ?= ppl-config
PPL_CPPFLAGS := $(shell "$(PPL_CONFIG)" --interface=C++ --application --cppflags)
PPL_COMPILE_FLAGS := $(shell "$(PPL_CONFIG)" --interface=C++ --application --cxxflags)
PPL_LIBS := $(shell "$(PPL_CONFIG)" --interface=C++ --application --ldflags)

myprogram: myprogram.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(PPL_LIBS) $(LDFLAGS)
myprogram.o: myprogram.cc
	$(CXX) $(PPL_CPPFLAGS) $(CPPFLAGS) $(CXXFLAGS) $(PPL_COMPILE_FLAGS) -c $< -o $@
```

For C18, use:

```makefile
CC = cc
CFLAGS = -std=c18
PPL_CONFIG ?= ppl-config
PPL_CPPFLAGS := $(shell "$(PPL_CONFIG)" --interface=C --application --cppflags)
PPL_COMPILE_FLAGS := $(shell "$(PPL_CONFIG)" --interface=C --application --cflags)
PPL_LIBS := $(shell "$(PPL_CONFIG)" --interface=C --application --ldflags)

myprogram: myprogram.o
	$(CC) $(CFLAGS) -o $@ $^ $(PPL_LIBS) $(LDFLAGS)
myprogram.o: myprogram.c
	$(CC) $(PPL_CPPFLAGS) $(CPPFLAGS) $(CFLAGS) $(PPL_COMPILE_FLAGS) -c $< -o $@
```

Select `CC` or `CXX` to match the installation's ABI and runtime, and retain
the numerical compiler options reported by the selected interface. These
options do not select the language standard: compile C++ clients as C++20 or
later, as `CXXFLAGS = -std=c++20` does above, because the installed `ppl.hh`
does not compile as C++17 or earlier. Keep the
selected PPL include and library search paths ahead of paths that may contain
another installation.

### Autoconf Application Examples

These examples use standalone Autoconf and GNU make. Copy the selected
`ppl.m4` or `ppl_c.m4` from the PPL installation's `share/aclocal` directory
into the application directory. Put the files below beside your source file.
`m4_include` makes the chosen PPL macro available without requiring Automake.

The examples require final PPL 2.0 or later. To work with a prerelease,
replace `2.0` in the minimum and error message with the prerelease version
you intend to require, as reported by `ppl-config --version`. A final `2.0`
minimum rejects `2.0pre1`; an explicit `2.0pre1` minimum accepts that
prerelease and final 2.0.

For a C++ application, use this `configure.ac`:

```m4
AC_INIT([myprogram], [1.0])
AC_CONFIG_SRCDIR([myprogram.cc])
AC_PROG_CXX
AC_LANG([C++])
m4_include([ppl.m4])
AM_PATH_PPL([2.0], [], [AC_MSG_ERROR([PPL 2.0 or later is required])])
PPL_COMPILE_FLAGS=`"$PPL_CONFIG" --interface=C++ --application --cxxflags` ||
  AC_MSG_ERROR([cannot obtain the PPL compiler flags])
AC_SUBST([PPL_COMPILE_FLAGS])
AC_CONFIG_FILES([Makefile])
AC_OUTPUT
```

and this `Makefile.in`:

```makefile
CXX = @CXX@
CXXFLAGS = @CXXFLAGS@
CPPFLAGS = @CPPFLAGS@
LDFLAGS = @LDFLAGS@
PPL_CPPFLAGS = @PPL_CPPFLAGS@
PPL_COMPILE_FLAGS = @PPL_COMPILE_FLAGS@
PPL_LIBS = @PPL_LDFLAGS@

myprogram: myprogram.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(PPL_LIBS) $(LDFLAGS)
myprogram.o: myprogram.cc
	$(CXX) $(PPL_CPPFLAGS) $(CPPFLAGS) $(CXXFLAGS) $(PPL_COMPILE_FLAGS) -c $< -o $@
```

Generate and configure the application build with:

```sh
autoconf
CXXFLAGS='-std=c++20' ./configure
make
```

For a C application, use this `configure.ac`:

```m4
AC_INIT([myprogram], [1.0])
AC_CONFIG_SRCDIR([myprogram.c])
AC_PROG_CC
AC_LANG([C])
m4_include([ppl_c.m4])
AM_PATH_PPL_C([2.0], [], [AC_MSG_ERROR([PPL 2.0 or later is required])])
PPL_COMPILE_FLAGS=`"$PPL_CONFIG" --interface=C --application --cflags` ||
  AC_MSG_ERROR([cannot obtain the PPL compiler flags])
AC_SUBST([PPL_COMPILE_FLAGS])
AC_CONFIG_FILES([Makefile])
AC_OUTPUT
```

and this `Makefile.in`:

```makefile
CC = @CC@
CFLAGS = @CFLAGS@
CPPFLAGS = @CPPFLAGS@
LDFLAGS = @LDFLAGS@
PPL_CPPFLAGS = @PPL_CPPFLAGS@
PPL_COMPILE_FLAGS = @PPL_COMPILE_FLAGS@
PPL_LIBS = @PPL_LDFLAGS@

myprogram: myprogram.o
	$(CC) $(CFLAGS) -o $@ $^ $(PPL_LIBS) $(LDFLAGS)
myprogram.o: myprogram.c
	$(CC) $(PPL_CPPFLAGS) $(CPPFLAGS) $(CFLAGS) $(PPL_COMPILE_FLAGS) -c $< -o $@
```

Then run:

```sh
autoconf
CFLAGS='-std=c18' ./configure
make
```

Use compiler-specific language-mode options where they differ. Select a
particular installation with `PPL_CONFIG=/path/to/ppl-config ./configure`, or
use `--with-ppl-prefix` and `--with-ppl-exec-prefix` for directory overrides.
Quote paths containing spaces. The macros supply `PPL_CPPFLAGS` and
`PPL_LDFLAGS`; the examples separately query the interface's numerical
compiler flags. All three flag lists remain in the form printed by
`ppl-config` for substitution into the makefile.

### Cross Builds and ABI Changes

For cross builds, point PKG\_CONFIG\_LIBDIR at target metadata directories and
set PKG\_CONFIG\_SYSROOT\_DIR to the target sysroot; clear PKG\_CONFIG\_PATH to
avoid host modules.  These are text queries and do not execute ppl-config.
For a staged nonstandard layout, the PPL-specific ppl\_libdir and
ppl\_includedir variables can be overridden without changing GMP's paths.
DESTDIR itself is never recorded in the metadata.  No CMake imported targets
are supplied.

The development branch declares a core libtool ABI change from 14 to 15
and a C interface ABI change from 4 to 6.  Do not treat 2.0 as a drop-in
binary replacement for 1.2.  [NEWS.md](NEWS.md) also describes intentional C API
constructor, getter and ownership changes and the Java drop\_disjunct return
type change.  Rebuild reverse dependencies and bindings, check public API
migration, and update runtime dependency names according to local policy.
The C++20 and GMP 6.3.0 minimums can require coordinated toolchain updates.

## 6. Canonical downstream recipes and feedback

Debian Science: https://salsa.debian.org/science-team/ppl
Fedora: https://src.fedoraproject.org/rpms/ppl
openSUSE: https://build.opensuse.org/package/show/openSUSE:Factory/ppl
Arch: https://gitlab.archlinux.org/archlinux/packaging/packages/ppl
Gentoo: https://gitweb.gentoo.org/repo/gentoo.git/tree/dev-libs/ppl
Nixpkgs: https://github.com/NixOS/nixpkgs/tree/master/pkgs/by-name/pp/ppl
Guix: https://codeberg.org/guix/guix/src/branch/master/gnu/packages/maths.scm
Void: https://github.com/void-linux/void-packages/tree/master/srcpkgs/ppl
OpenMandriva: https://github.com/OpenMandrivaAssociation/ppl
FreeBSD: https://cgit.freebsd.org/ports/tree/devel/ppl
pkgsrc: https://github.com/NetBSD/pkgsrc/tree/trunk/math/ppl
Homebrew: https://github.com/Homebrew/homebrew-core/blob/master/Formula/p/ppl.rb
MacPorts: https://github.com/macports/macports-ports/tree/master/devel/ppl
MSYS2: https://github.com/msys2/MINGW-packages/tree/master/mingw-w64-ppl
Conda-forge: https://github.com/conda-forge/ppl-feedstock
Spack: https://github.com/spack/spack-packages/tree/develop/repos/spack_repo/builtin/packages/ppl

These links identify package sources, not a promise of availability for
every release or architecture.  Ubuntu also distributes PPL based on Debian
packaging; check its source version and any Ubuntu changes separately.

Send reusable build, installation and test fixes upstream with the compiler,
architecture, dependencies, configure command, failing logs and a minimal
reproducer.  Keep package naming and policy changes with the distribution.
Maintain additional package formats in their canonical registries; adding
another untested recipe copy here would recreate the maintenance problem.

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
