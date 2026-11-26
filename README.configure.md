Copyright (C) 2001-2010 Roberto Bagnara

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

See below for the copying conditions.

# Configuration of the Parma Polyhedra Library

## Contents

1. [The Standard Thing (configure, make, make install)](#1-the-standard-thing-configure-make-make-install)
2. [Using the Right Version of GMP](#2-using-the-right-version-of-gmp)
3. [Using the Right C and C++ Compilers](#3-using-the-right-c-and-c-compilers)
4. [Enabling the Use of Alternative Coefficient Types](#4-enabling-the-use-of-alternative-coefficient-types)
5. [Configuring the Language Interfaces](#5-configuring-the-language-interfaces)
6. [Configuring for Optimized Performance](#6-configuring-for-optimized-performance)
7. [Advanced Performance Tuning](#7-advanced-performance-tuning)
8. [Configuring for Debugging](#8-configuring-for-debugging)
9. [Programs that Come with the Library](#9-programs-that-come-with-the-library)
10. [Using the Git Sources](#10-using-the-git-sources)
11. [Measuring MC/DC and Branch Coverage](#11-measuring-mcdc-and-branch-coverage)
12. [Thread-safe Builds](#12-thread-safe-builds)
13. [Restricted Numerical-Backend Verification](#13-restricted-numerical-backend-verification)

## 1. The Standard Thing (configure, make, make install)

In an ideal situation (i.e., on a more or less standard Un\*x
environment, with the right C++ compiler to compile the core library
as well as the right compilers to compile all the enabled language
interfaces, with the GMP library installed in a standard place and
provided the user is satisfied with all the options we chose as
defaults), a source distribution of the Parma Polyhedra Library (PPL)
can be unpacked, configured, built and installed with the following,
well-known procedure:

```
$ tar jxf ppl-x.y.tar.bz2
$ cd ppl-x.y
$ ./configure
$ make
$ su
Password: <root password>
$ make install
```

After successful completion of these steps the PPL is completely
installed on the system and can be used as expected.

Use `make V=0` for concise build output and `make V=1` for full command
lines. Configure with `--enable-silent-rules` to make concise output the
default. Diagnostics and test results remain visible in both modes.

On the other hand, the PPL `configure` shell script provides many
options to customize the build and installation process.  The
`INSTALL` file gives a detailed description of the non PPL-specific
aspects of the configuration, compilation and installation process and
describes the basic options of the `configure` script.  For a compact
summary of all the available configuration options, run the command

```
$ ./configure --help
```

The PPL-specific aspects of the configuration, compilation and
installation process are discussed in the following sections.
Distribution packagers should also read [README.packaging.md](README.packaging.md) for explicit
interface selection, staged installation, testing and ABI transition guidance.

Manual generation and installation are independent.  --disable-documentation
skips automatic generation; --disable-install-manuals skips automatic
installation of HTML, PDF and PostScript, including prebuilt manuals.
Text licences and notices are installed in both cases.  By default, prebuilt
manuals are installed even when generation is disabled.  Explicit
make -C doc install-html (or install-pdf/install-ps) still requests that
format.  Manual regeneration requires Doxygen 1.18.0 or later; installing
prebuilt manuals does not require Doxygen.  See doc/README.doc.md.

Browsable requirements are built automatically when StrictDoc version 0.30.3
or later is available.  Configure searches PATH; to use an executable outside
PATH, specify its path with

```
--with-strictdoc=/full/path/to/strictdoc
```

The STRICTDOC environment variable can also select the executable.  If the
tool is missing, too old or unusable, configure warns and the library build
continues without requirements HTML.  Explicit --without-strictdoc disables
this optional output.  The --disable-documentation option suppresses its
automatic generation; with a suitable tool, an explicit

```
make -C doc/requirements html
```

still exports the requirements.  The entry point is
doc/requirements/export/html/index.html in the build directory.  A normal
make clean removes the generated requirements output and caches.

## 2. Using the Right Version of GMP

In order to use this version of the PPL you must make sure that:

1. GMP version 6.3.0 or later is installed on your system;
2. that this version was compiled with the C++ interface enabled;
3. that the GMP C++ interface, the PPL and any C++ clients use
   compatible C++ ABIs and runtime libraries;
4. that your C and C++ compilers and your linker will find \_that\_
   version of GMP and not others that may be present in your system.

When cross-compiling, configure checks the header version and whether
a GMP program can be linked, but cannot run the library-version check.
You must ensure that the target library matches the headers.

PPL supports stock GMP and GMP with the optional consuming integer
relocation extension, which improves portability by making coefficient
object lifetimes explicit.  Configure detects this automatically and warns
about a potential C++ object-lifetime portability risk when the extension
is absent.  The source distribution includes a patch for GMP 6.3.0.
See README.gmp-relocation.md for the rationale, potential risks, build
instructions and requirements for consistent headers and libraries.

A binary distribution of GMP can be used if it meets the requirements
above. If its C++ interface is disabled or its ABI or runtime library is
incompatible, rebuild GMP with the C++ interface enabled and a compatible
toolchain. Using the same compiler and compatible options for GMP and
the PPL is one way to ensure compatibility.

GMP sources are available from its home page at

<https://gmplib.org/>

Decide where to install GMP and call this place in your file system
\<GMP prefix\>. Then, unless you have special needs, you can invoke
GMP's configure script with the options

```
--prefix=<GMP prefix> --enable-cxx
```

If the C++ compiler you will use to compile the PPL is not the default
on your system then, in order to satisfy point (3) above, you should
set the `CXX`, `CXXFLAGS` and `CXXCPP` environment variables so as to
use the intended compiler with the intended options.  See the file
`INSTALL.autoconf` in the GMP distribution for more on this subject.

If you want to use the PPL ability to recover from out-of-memory
situations, you should use a version of GMP compiled with exception
support, using a compatible C++ ABI.  GCC, Clang and Intel LLVM provide
the `-fexceptions` option.  To build such a version, you can use the
`CPPFLAGS` environment variable, so that it contains (among possibly
other compiler options) `-fexceptions`.  Again, see `INSTALL.autoconf`
in the GMP distribution for more on using environment variables to
influence the configure script.

In order to achieve point (4) above, if the directory \<GMP prefix\>
is not standard for your compiler and/or for your linker, you will
have to make sure the configure script of the PPL is invoked with,
among others, the option

```
--with-gmp=<GMP prefix>
```

For installed GMP, `--with-gmp` and `--with-gmp-lib` also add the selected
library directory to the runtime search path when the platform supports
it.  This applies to configure's tests, the PPL build and the library flags
exported by `ppl-config`.  `--with-gmp-lib` overrides the library directory from
`--with-gmp`.  A compiler's `-L` option alone only selects libraries at
link time: the runtime loader can otherwise load another installed GMP
with the same shared-library name.

Loader environment variables can override the embedded search path.
If you select GMP using your own compiler/linker flags, or your platform
does not support embedded runtime paths, consult the dynamic loader's
documentation (`man ld.so` on Linux).  For example, `LD_LIBRARY_PATH` can
include the selected GMP library directory.

It is also possible to use a non-installed build of GMP.  In order to
do that you should configure the PPL with, among others, the option

```
--with-gmp-build=<GMP build directory>
```

## 3. Using the Right C and C++ Compilers

The configure script of the PPL, as you can see by using its `--help`
option, besides recognizing `CC`, `CXX`, `CFLAGS`, `CXXFLAGS` and
other environment variables, provides four switches with which you can
select the compilers and compilers' options to use for building the
library.  These switches are

```
--with-cc=XXX           use XXX as the C compiler
--with-cxx=XXX          use XXX as the C++ compiler
--with-cflags=XXX       add XXX to the options for the C compiler
--with-cxxflags=XXX     add XXX to the options for the C++ compiler
```

On macOS, choose one minimum supported OS version before configuring and
use the same `MACOSX_DEPLOYMENT_TARGET` for C, C++, library links and client
builds. Different compiler families can choose different defaults. For
example, for a build intended for macOS 27.2 or later:

```sh
export MACOSX_DEPLOYMENT_TARGET=27.2
../configure --with-gmp=/opt/homebrew
make
make distcheck
```

`make distcheck` automatically preserves the selected C and C++ compilers,
the caller's compiler, preprocessor and linker flags, and the `--with-gmp`,
`--with-gmp-include`, `--with-gmp-lib` and `--with-gmp-build` selections.
Relative GMP directories are resolved against the original build directory.
Additional `DISTCHECK_CONFIGURE_FLAGS` are applied after these defaults, so
they can override a selection for the distribution check.

Select the minimum version appropriate to the intended machines and check
that dependencies support it too. Rebuild objects when changing that target.

PPL requires C++20.  The configure script checks for a compiler option
that selects C++20 and uses it for C++ configuration checks and builds,
including thread-safe builds.  This option takes precedence over
language-standard options in `CXXFLAGS` and `--with-cxxflags`.  Compilers
that cannot provide C++20 are rejected during configuration.

PPL requires C18 (ISO/IEC 9899:2018), also called C17 by compilers.
The configure script selects this mode explicitly for C configuration
checks and builds, taking precedence over language-standard options in
`CFLAGS` and `--with-cflags`.  Compilers that cannot provide this mode
are rejected.  C-interface header compatibility with older C clients is
checked separately from the C18 project build.

Among other things, the ability to specify the C and C++ compilation
flags allows you to use special compilation options ---such as
`-fno-threadsafe-statics`--- that, while not safe for general use,
may be adequate for your particular application.

Let us take the occasion to stress, once again, the fact that you
must use a compatible C++ ABI and runtime library for the C++ interface of
GMP, the PPL and your application, if it uses the C++ interface of the PPL.
Using the same compiler and options is one way to ensure compatibility.
For example, if you have installed a C++20-capable toolchain and built
GMP with it, select that toolchain and GMP installation together:

```
/path/to/ppl/configure \
  --with-cc=/path/to/toolchain/bin/cc \
  --with-cxx=/path/to/toolchain/bin/c++ \
  --with-gmp=/path/to/gmp
```

### Opt-in Portability Compiler Evidence

`--enable-portability-compile-evidence` adds `-save-temps=obj` only to the
BD_Shape `frequency1` test translation unit, after configure verifies that
the selected C++ compiler actually emits a nonempty preprocessed file.
The option is disabled by default and does not change library compilation.

When a BD_Shape profile fails, its driver retains any such preprocessed
input and assembly under a unique `compile-evidence-PROFILE-PID` directory.
The files use `.log` suffixes for ordinary evidence harvesting. Successful
profiles clean their temporary intermediates. Failed profiles still return
failure; no retry, SKIP or private success substitutes for the original result.

These artifacts describe an instrumented compilation. They can help
localize compiler/header/preprocessor faults but do not establish that a
previous failure was a compiler bug. Enabling diagnostics requires a new,
separately approved run; it never changes an already-running campaign.

### Deterministic Timeout Queue Ownership

The built-in `Threshold_Watcher<Weightwatch_Traits>` queue is owned by one
out-of-line core-library function. Client and binding modules use the same
queue; thread-safe builds keep a separate owner in each thread. This avoids
depending on dynamic-loader coalescing of function-local template statics,
which is not guaranteed across AIX XCOFF modules. Custom traits retain their
existing storage policy. Rebuild clients and bindings against matching
headers: binaries compiled with the earlier inline owner do not acquire this
guarantee merely by replacing the shared library.

### Shared C++ Allocation Interception

Some test fixtures replace executable `operator new` and `operator delete`
to induce allocation failure or observe owned storage. A shared library can
bind those functions to its C++ runtime instead of the executable. AIX XCOFF
loader tables exposed this mismatch in an otherwise valid shared PPL build.

Configure builds a small shared library and executable with the selected
C++ compiler, flags and Libtool mode. It verifies the executable positive
control, both shared allocation/deallocation interception, and consumption
of a real induced `std::bad_alloc`. No PPL or external library is changed.
Static-only builds report `not-needed`; cross compilation reports `unknown`.
Build/loader failures remain `unknown`, with their diagnostics in config.log.
The cache variable is `ppl_cv_cxx_new_interposition` (`yes`, `no`, `unknown`,
`not-needed`); discard a stale cache after changing compiler/link settings.

The source-controlled inventory `tests/test-capabilities.tsv` records the
requirements of each native test by its full project-relative path. It replaces
basename lists, which could miss a newly added fixture or collide across
directories. The inventory includes conditional targets, reversed instantiations,
and test-owned quoted include dependencies. Expected-overflow `DO_TEST_*`
variants are included even when the catch is hidden in the generic harness. The maintenance regression
`tests/check_test_capabilities.py` checks the inventory against the whole source
tree and verifies the serial and parallel test-driver wiring, including all four
recursive profile scripts. Automake serial tests use `TESTS_ENVIRONMENT`; the
profile scripts preserve that gate and forward an explicit checker as `CHECKER`. After reviewing a
source or linkage change, regenerate it with `--write-inventory`.

A global replacement allocator in a test linked against potentially shared PPL
is conservatively classified as needing shared interception. Targets explicitly
linked with `-static`, and standalone models with no PPL library linkage, do not
need the shared-library probe. A mixed test containing local operations and
potential shared-library ownership checks is guarded as a complete program;
this can skip more than the particular subcases needing interception. The JNI
fixtures retain their existing conditional allocation injection and still run
their non-injection branches when shared interception is unavailable.

When a required capability is `no` or `unknown`, the test remains selected and
built but reports SKIP (exit 77). These are coverage gaps, including every other
subcase in a skipped program. No unconsumed injection or failed recovery is
accepted as PASS. Numerical, ownership, retry, accounting and cleanup assertions
remain unchanged on supported configurations. The guard does not prove rollback
correctness or establish that a platform runtime caused any particular failure.
The separate `PIP_Problem/integerrows1` numerical and deterministic-interruption
cases remain runnable without shared allocation interception.

### PowerPC64 ELFv2 Exception Runtime

Some LLVM libunwind implementations fail to restore nonvolatile vector
registers after a C++ exception. This can corrupt live C++ values during
allocation-failure recovery. It was observed on FreeBSD 16.0-CURRENT,
powerpc64le ELFv2, with base Clang 21.1.8 and /lib/libgcc_s.so.1. See:

<https://github.com/llvm/llvm-project/issues/231806>

Configure checks the selected compiler and runtime instead of identifying
this defect from the platform name or compiler version. On PowerPC64
ELFv2, it checks ordinary-return and throw/catch preservation of every
nonvolatile vector register v20 through v31, using the configured flags.
Other targets report `not-needed` for this architecture-specific check.
The existing memory-limiting and runtime-linkage checks remain separate.

If the probe is unavailable, `make check` reports SKIP, with the full test
identity and capability reason in each log, for the exception-path programs
classified in `tests/test-capabilities.tsv`. This includes the deterministic
Watchdog fixtures and test-owned indirect exception helpers, not just the
programs which first exposed the runtime problem. Existing conditional build
and static-library selection rules remain intact.

The inventory is conservative: test-authored throw/catch is evidence that a
program may exercise the exception ABI, not proof that a particular optimized
execution holds a vector register live. Both source conditional branches are
included. Production headers and the generic test-harness catch are excluded
from classification so ordinary numerical tests are not all classified merely
because their implementation can report an error. This source scan is not a
C++ preprocessor or a proof that every possible exception path has been found.
Generated-language suites retain their own result handling; the two native JNI
fault fixtures now use Automake PASS/FAIL/SKIP records. OCaml's Libtool loader,
Perl tests and compile-only checks retain their original interpreters.

These SKIPs are explicit coverage gaps, including previously passing programs
and all non-exception subcases in a skipped program. They do not establish that
exception recovery works on the platform or that a library defect is absent.
PPL does not patch, replace, or select an external runtime as part of this check.
The runtime gate uses only POSIX shell and awk. Python 3 is needed only for the
maintenance inventory and regression check, which is configured with the other
Python maintenance tests; it is not a new requirement for running native tests.

Cross-compilation and selected compiler flags without a usable AltiVec
witness report `unknown` and skip the same tests. An unavailable witness
is distinct from a native register-restoration failure. The guard can skip tests when the witness is unavailable. After verifying the target's runtime separately,
the result may be supplied as `ppl_cv_cxx_vector_unwind=yes` to configure.
The cached results are `yes`, `no`, `unknown`, and `not-needed`; discard a
stale configure cache when changing the compiler, flags, or runtime.
Probe diagnostics are retained in config.log.

### Intel LLVM C/C++ Compilers

Use `icx` for C and `icpx` for C++ on Linux.  Current Intel LLVM compilers
use Clang's language and diagnostic interface; the obsolete Intel Classic
(`icc`/`icpc`) and Comeau compilers are no longer supported.  Intel oneAPI
DPC++/C++ Compiler 2026.1.1 is the tested Intel LLVM baseline.  Configure
uses capability checks rather than assuming support from the version number.
After setting up the Intel compiler environment, select the drivers with

```
CC=icx CXX=icpx /path/to/ppl/configure --with-gmp=/path/to/gmp
```

No SYCL compilation is needed: do not add `-fsycl` or use the deprecated
`dpcpp` driver.  Intel LLVM uses GNU libstdc++ on Linux; its selected GCC
headers and C++ runtime must be compatible with GMP and the application.

If Intel's runtime shared libraries are outside the system loader's search
paths, supply their directory when configuring both GMP (with `--enable-cxx`)
and PPL.  For example, after initializing the compiler environment:

```
export LDFLAGS="${LDFLAGS:+$LDFLAGS }-Wl,-rpath,/opt/intel/oneapi/compiler/2026.2/lib"
```

Use the runtime directory of the selected compiler release.  Preserve this
setting when linking both libraries: an executable's runtime path alone
may not cover indirect shared-library dependencies.

Sourcing Intel's environment can make ordinary programs work through
`LD_LIBRARY_PATH`.  The GMP runtime-path regression deliberately unsets
`LD_LIBRARY_PATH` and `LD_RUN_PATH` to verify the selected library paths.
Its shared-library fixtures also need the compiler runtime path; they
inherit `LDFLAGS` from the PPL configuration.

Intel's optimized defaults permit floating-point transformations and enable
flush-to-zero for subnormal values.  For machine floating-point abstractions,
configure selects the probed Clang `-ffp-model=strict` option for C++ and
`-no-ftz` for Intel C.  The latter prevents an optimized C main from enabling
flush-to-zero for the entire process, including the C++ PPL library.
Ordinary optimization remains enabled.

Applications using PPL's machine floating-point abstractions must preserve
directed rounding, floating-point exception flags and gradual underflow.
Compile Intel C++ consumers with `-ffp-model=strict`, and compile an Intel C
main with `-no-ftz` (or strict mode).  `-no-ftz` prevents compiler-generated
startup code from enabling FTZ/DAZ; it does not clear modes already set by
other application code.  Do not override these requirements with fast-math
or flush-to-zero options, or change the floating-point environment to such
modes while using these abstractions.

For MC/DC coverage, use the compiler's compatible `llvm-cov` and
`llvm-profdata` tools.  They can be located using `icx --print-prog-name=llvm-cov`
and `icx --print-prog-name=llvm-profdata`, then selected with `LLVM_COV` and
`LLVM_PROFDATA`.  Configure verifies coverage generation and reporting for
both C and C++; see the coverage instructions below.

## 4. Enabling the Use of Alternative Coefficient Types

When speed is important and the numerical coefficients involved are
likely to be small, you can configure the PPL to use checked native
integers (8, 16, 32 or 64 bits wide) for the representation of the
coefficients.  This is a safe strategy since, when using checked
native integers, the library also performs systematic (yet efficient)
overflow detection and, in case of overflow, an exception is raised.
To enable the use of various kinds of coefficients, you can use
the configure option

```
--enable-coefficients=TYPE
```

where TYPE is one of

```
mpz,              use GMP unbounded integers (default);
checked-int8,     use  8-bit checked integers;
checked-int16,    use 16-bit checked integers;
checked-int32,    use 32-bit checked integers;
checked-int64,    use 64-bit checked integers.
```

When using checked integers it is also wise to increase the
optimization level, since their efficiency largely depends on the
compiler and on the optimization options used.  See below for how
to do that (in later releases we may try to make the choice of the
optimization options automatic).

If you want to test the overhead of checked integers with respect
to plain, unchecked native integers and you are really sure of what
you are doing, you may be interested to know that these additional
choices for TYPE are available:

```
native-int8,     use  8-bit *unchecked* integers;
native-int16,    use 16-bit *unchecked* integers;
native-int32,    use 32-bit *unchecked* integers;
native-int64,    use 64-bit *unchecked* integers.
```

## 5. Configuring the Language Interfaces

The PPL comes equipped with interfaces for several programming
languages.  Some of these interfaces are enabled by default,
meaning that, if the configuration script finds support for
a certain programming language, these interfaces are compiled
(with `make`) and installed (with `make install`).
The set of enabled interface can be customized with the configure option

```
--enable-interfaces=INTERFACES
```

The INTERFACES argument can be

```
none,            no language interface is enabled;
all,             all language interfaces are enabled;
```

or any space-separated list of interface specifiers chosen among

```
cxx,             the C++ interface;
c,               the C interface;
java,            the Java interface;
ocaml,           the OCaml interface;
ciao_prolog,     the Ciao Prolog interface;
gnu_prolog,      the GNU Prolog interface;
sicstus_prolog,  the SICStus Prolog interface;
swi_prolog,      the SWI-Prolog interface;
xsb_prolog,      the XSB interface;
yap_prolog,      the YAP interface.
```

Note that, in order to build any interface different from the C++ one,
a recent enough version of GNU M4 is required (the configuration script
searches for one and gives an error if it cannot find it).

The instantiations for the domains for interfaces other than the main
C++ interface can be customized via the `instantiations` option for
the PPL `configure` shell script which is described below. Some
interfaces depend on language implementations that are somewhat
problematic, either because they tend to be installed in rather
unpredictable places, or because some published versions have bugs
that prevent the PPL interface to run correctly.  In these cases,
information is given in a README.\* file.  Presently we have:

```
README.java.md,
README.ocaml.md,
README.ciao.md,
README.gprolog.md,
README.sicstus.md,
README.swiprolog.md,
README.xsb.md,
README.yap.md.
```

The Java interface requires a JDK with `javac -h` support (JDK 8 or later)
and its JNI development headers. Configure checks native header generation
and whether the selected C++ compiler can use those headers. The obsolete
`javah` tool is not required. Use `--with-java=DIR` or `JAVA_HOME` to select
the JDK root directory; otherwise configure uses the Java tools on PATH
(or the JDK selected by `/usr/libexec/java_home` on macOS). `JNIFLAGS` can
be used to specify additional include paths for the JNI headers.

The OCaml interface uses Zarith. Configure discovers it through ocamlfind
or the compiler's standard `zarith` directory; `--with-zarith=DIR` selects
its package directory explicitly. The OCaml package and shared stubs are
installed under LIBDIR/ocaml by default; `--with-ocaml-libdir=DIR` selects
another OCaml library root. Shared builds support an ordinary OCaml runtime
and native plugins where available. See interfaces/OCaml/README.ocaml.md for
linking, loading and the migration from MLGMP coefficient types.

The C++ interface exposes the library's numerical abstractions, including
template-based domains that C++ applications can instantiate for supported
coefficient types and policies. The C, Java, OCaml and Prolog bindings
export concrete domain instantiations selected when the library is built.
Java generics do not change that selection: adding a C++ template
instantiation to a binding requires the corresponding generated interface
and native implementation.

A small set of instantiations is enabled by default. This set is given by

```
Polyhedron (which stands for both C_Polyhedron and NNC_Polyhedron),
Grid,
Rational_Box,
BD_Shape<mpz_class>,
BD_Shape<mpq_class>,
Octagonal_Shape<mpz_class>,
Octagonal_Shape<mpq_class>,
Constraints_Product<C_Polyhedron, Grid>,
Pointset_Powerset<C_Polyhedron>,
Pointset_Powerset<NNC_Polyhedron>,
```

plus, if the host architecture supports double precision floating point
numbers conforming to the IEEE 754 standard,

```
Double_Box,
BD_Shape<double>,
Octagonal_Shape<double>.
```

To enable a different set of instantiations, use the configure option

```
--enable-instantiations=INSTANTIATIONS
```

The list of possibilities for the `INSTANTIATIONS` argument can be
obtained by omitting the argument, i.e., with the configure option

```
--enable-instantiations
```

The special value `none` omits all numerical-domain instantiations from
the selected non-C++ interfaces, while retaining their basic objects and
operations.  It does not restrict the C++ interface.

Note that the stand-alone `Polyhedron` instantiation must be specified
without any topology `C_` or `NNC_` as they are added automatically
and both the domains `C_Polyhedron` and `NNC_Polyhedron` will be
generated.

Powersets can be selected independently of their disjunct domains.
In the C, Java and OCaml interfaces, retrieving or adding a typed disjunct
also requires selecting its domain.  For example, use
`--enable-instantiations=Grid@Pointset_Powerset<Grid>` to enable these
operations for Grid powersets.  For C or NNC polyhedron disjuncts, select
`Polyhedron`.  Powerset copy constructors and operations using only the
powerset remain available without that standalone interface.  Prolog's
handle-based disjunct operations also remain available.

Composite constructors follow the selected C++ conversion capabilities.
A selected product interface can be constructed from another selected product.
A selected powerset interface can be constructed from another selected powerset
or product. The plain and complexity-qualified constructors are exported in C,
Java, OCaml and Prolog. A product cannot be constructed directly from a powerset;
there is no corresponding C++ constructor. Constructor availability does not
require the simple component domains to have their own selected interfaces.
Conversions retain the C++ constructor's approximation semantics; converting
a powerset disjunct to a weaker domain can lose precision.

These conversions do not nest a composite domain inside another domain.
The supported binding instantiations use simple disjunct/component domains.
Configure rejects recursive powerset/product arguments. Individual C++ members
can work for additional combinations, but that does not establish support for
the complete composite interface. The audit below exercised compositions built
from `C_Polyhedron` and `Grid`:

| Recursive C++ composition | Confirmed operations | Missing capability |
| --- | --- | --- |
| Product with a product component | Value/copy, refinement, affine image, generator relation, constraint extraction | Recursive binding selection remains unsupported. |
| Constraints product with a powerset component | — | Powerset constraint extraction required by reduction. |
| Powerset with a product disjunct | Value/copy, refinement, affine image, generator relation | Product integer-point query and geometric-coverage conversion. |
| Powerset with a powerset disjunct | Value/copy, refinement, affine image, generator relation, integer-point query | Geometric-coverage conversion. |

This table records exercised operations, not an exhaustive list of all working
members. Recursive support requires the missing mathematical contracts and
operations, matching binding capability selection and dedicated tests.

The selected `Polyhedron` interface also exports Minkowski addition,
generator-based time elapse, selected-coordinate integer-point queries,
HH95/HPW01 extrapolation and bounded Chvatal cuts. HH95, HPW01 and Chvatal
cut refinement require closed operands: Java declares them on `C_Polyhedron`;
C, OCaml and Prolog use the `ppl_C_Polyhedron_` prefix and reject NNC handles before casting.
Minkowski operands must have matching topology and ambient dimension.

Generator-rate entry points use the suffix `time_elapse_assign_with_generators`.
The C entry point preserves the dimension of its opaque generator system and
requires a match with the receiver. Java, OCaml and Prolog generator lists
have no separate ambient-dimension field: omitted coordinates are zero-extended
to the receiver dimension; higher coordinates are rejected. Empty rate systems
give the empty result, zero rates preserve the set, and a nonempty system needs
an included supporting point. C accepts a borrowed receiver generator system.

`contains_integer_point_in_dimensions` tests exactly the listed integer
coordinates, leaving the other coordinates real. An empty selection therefore
tests ordinary feasibility. Coordinate indices outside the ambient space are
errors. Inputs and coordinate lists are preserved.

The standalone `is_mixed_integer_satisfiable` query remains available without
any selected domain interface. Its arguments are the ambient dimension,
constraint system/list and integer-coordinate list/set. C, OCaml and Prolog
prefix the name with `ppl_`; Java declares the static method on
`Parma_Polyhedra_Library`. An explicit dimension preserves the meaning of empty
lists and unused coordinates. Rows or integer indices outside that dimension
are rejected. The query preserves strict boundaries and inputs and returns
feasibility, rather than optimizing a user objective. Native arithmetic,
resource and timeout errors follow each language interface's usual conventions.

In Java, `MIP_Problem.max_space_dimension()` and
`PIP_Problem.max_space_dimension()` return the smaller of the native limit
and `Long.MAX_VALUE`. These are nonnegative bounds in the Java dimension
range; they do not promise that resources permit allocating that many
coordinates. Dimension growth for these problems rejects totals beyond that
bound before changing the problem, including the combined PIP variable and
parameter increments. Negative dimension arguments remain invalid.
Dimension-count and memory-size getters return exact nonnegative Java `long`
values; a native result outside that range raises `Overflow_Error_Exception`.

In the C, Prolog and OCaml interfaces, functions that compute all affine ranking
functions require the `Polyhedron` instantiation for their output objects.
They are generated only when both `Polyhedron` and the input domain are selected.
The Prolog and OCaml quasi-ranking-function operations have the same requirement.
Termination tests and functions that compute one affine ranking function
remain available without `Polyhedron`.

The legacy OCaml and Prolog tests select their domain-specific fixtures
from the configured interfaces.  Common MIP/PIP and basic-object tests still
run without any numerical-domain instantiation.  The legacy CLP(Q) Prolog
drivers require the standalone `Polyhedron` interface.

The `ppl_lpsol` demo also requires this instantiation; use
`--disable-ppl_lpsol` when omitting it.

## 6. Configuring for Optimized Performance

By default, the PPL is compiled with all the optimizations provided
by the compiler that do not involve a space-speed tradeoff (a.k.a.
-O2 optimization).  The same optimization level can be obtained by
using the configure options

  --enable-optimization
or
  --enable-optimization=standard

You can try to squeeze more speed from your compiler by using the
`--enable-optimization=speed` compiler option (a.k.a. -O3
optimization): this is recommended if you use the checked integers
coefficients, even though it does not come with an 100% guarantee of
extra performance.  With the `--enable-optimization=sspeed`
optimization even more optimization is requested, possibly at the cost
of making debugging impossible on some machines.  The
`--enable-optimization=size` configure option instructs the compiler
to optimize for size and for speed, but only for speed improvements do
not increase code size.

Further optimization can be requested at the expense of portability
of the generated code.  This can be achieved by means of the configure option

```
--enable-arch[=ARCH]
```

If the ARCH argument is omitted the configure script attempts to
detect the architecture of the system.  Allowed values for ARCH can be
found in the documentation of the `-march` option of the used C/C++
compiler.

For floating point computations, the option

```
--enable-fpmath=INSTRUCTION_SET
```

allows for selecting, on the IA32 and x86\_64, the floating point instruction
set.  The allowed values for INSTRUCTION\_SET are `sse`, `sse2`, `387,
`sse+387`, and `sse2+387`, `default`, and `no`.  The latter option, which
is equivalent to specifying `--disable-fpmath`, has the effect of disabling
all floating point computation and, consequently, all the numerical
abstractions based on floating point numbers.

On the other hand, there are configure options to request lesser
degrees of optimization for the sake of debugging.  These are,
in decreasing order of optimization, `--enable-optimization=mild`
(a.k.a. -O1 optimization), `--enable-optimization=no` or, equivalently
`--disable-optimization`, and `--enable-optimization=zero`
(a.k.a. -O0 optimization).  See below for more information on the
configure options that are useful for debugging purposes.

## 7. Advanced Performance Tuning

Starting from version 1.0, the library fully supports two different
representations for rows (i.e., sequences of coefficients):

- the "dense" representation is an array-like representation tailored
  to sequences having most of their coefficients different from zero;

- the "sparse" representation saves memory space (as well as CPU
  cycles) when most of the coefficients in the sequence are zero.

A generic interface allows for a seamless interaction between the
dense and the sparse row representation. Most library entities (linear
expressions, constraints, generators, congruences, and their systems)
can be built using either representation, specified as a constructor's
argument. Reasonable default values for the row representation are
provided for each library entity, automatically leading to significant
memory space savings even in old client/library code, e.g., when
dealing with constraint systems describing weakly relational
abstractions such as boxes and octagonal shapes.

If desired, these default values can be customized to user's needs by
changing just a few lines of library code. For instance, the
constraint systems stored inside C\_Polyhedron and NNC\_Polyhedron
objects can be made to use the sparse representation by just changing
the following line in Polyhedron\_defs.hh:

```
static const Representation default_con_sys_repr = DENSE;
```

to become

```
static const Representation default_con_sys_repr = SPARSE;
```

## 8. Configuring for Debugging

By default, the PPL is configured with debugging information enabled.
In case you are absolutely, definitely, positively sure that you will
not need to engage in debugging sessions and wish to save some little
disk space and compilation time/memory you can configure with the
`--disable-debugging` option.

When the results you obtain with the PPL surprise you and make you think
there might be a bug somewhere, it is a good idea to build a version
of the library using the `--enable-assertions` configure option.  This
causes many run-time assertions to be checked and often result in the
easier identification of bugs in your application or the library itself.
Even more run-time assertions can be enabled with the
`--enable-more-assertions`: this causes some PPL objects to carry
additional data fields for the purpose of making extra checks possible.
Of course, this breaks the ABI of the library, so you should recompile
the part of your application that depends on the PPL.

If you are disappointed by performance of the library and would like
to check where the computation time is being spent, you can use the
`--enable-profiling` option to generate a version that writes profile
information suitable for the `gprof` analysis program.

The `--enable-valgrind-tests` causes most of the tests run by `make check`
under Valgrind's Memcheck tool.  This will show you if the library has
memory leaks.  At release time, we guarantee that Memcheck does not
reveal any memory leak for tests using the C++ and the C interfaces.
We are not able to make a similar guarantee for other interfaces because
the corresponding language implementations (e.g., OCaml and SWI-Prolog)
purposely do not deallocate all memory on exit.

The `--enable-check=quick` option runs each C++ test program once, using
the default numeric instance in suites that support multiple instances.
Box, BD\_Shape and Octagonal\_Shape use rational arithmetic;
Concrete\_Expression uses the first supported floating-point format.
The `--enable-check=thorough` option repeats these suites for all supported
numeric instances.  Other suites, including the foreign interfaces and
demos, are unchanged.  Git sources default to `thorough`; distribution
archives default to `quick`.  Use `thorough` for coverage measurements.

In order to assess the coverage of the PPL test suite, the
`--enable-coverage` configure option is provided.  This causes instrumented
code to be used in conjunction with the `gcov` coverage testing tool.

## 9. Programs that Come with the Library

The PPL is shipped with programs that are interesting per se, and
allow to sanity-check the build as well as to obtain performance
comparisons.  The first such program is `ppl_lpsol`, which offers some
of the functionality of GLPK's `glpsol` using the service of the
PPL, including its simplex solver.  Since `ppl_lpsol` uses GLPK's
input routines, it is only built if a suitable version of GLPK is
available.  If you prefer `ppl_lpsol` not to be built, use the
configure option

```
--disable-ppl_lpsol
```

Another program that is built by default and is used for regression
testing and build validation is `ppl_lcdd`.  This is a program for
vertex/facet enumeration, accepting the same input format as the
similar programs shipped with cddlib and lrslib.  If you prefer `ppl_lcdd`
not to be built, use the configure option

```
--disable-ppl_lcdd
```

The PPL-based parametric integer programming solver `ppl_pips` is also
built by default.  It reads native PipLib and PolyLib matrix formats
without requiring either external library.  To omit it, use

```
--disable-ppl_pips
```

Exact semantic checking for `ppl_pips` is optional and disabled by default.
Enable it with `--with-isl`, or `--with-isl=/path/to/isl` for a nonstandard
installation.  Configure uses `pkg-config isl` when available and checks
the required exact-integer API.  ISL\_CPPFLAGS and ISL\_LIBS can override the
include and linker flags.  `--without-isl` skips detection and leaves all
ordinary solving available without ISL; requesting an unusable ISL
installation or combining `--with-isl` with `--disable-ppl_pips` is an error.
Only the solver program and its verifier tests acquire the ISL dependency;
libppl does not.

With this support, `ppl_pips --check=answer.ll problem.pip` reads a native
PipLib symbolic reference answer.  It proves that the reference and PPL
give the exact lexicographic minimum, with identical feasibility, for every
nonnegative integer parameter assignment in the full input context.
It also independently checks feasibility and optimality using ISL.
Different tree shapes, redundant guards, and names of artificial
parameters do not affect the comparison.  Input variable and parameter
orders determine the reference-vector order.  Printed PPL trees and
another input problem are not reference-answer formats.

Checking initially supports ordinary integer PIP problems.  It rejects
designated big parameters and `--iterations` values other than one.
Combining checking with `--help` or `--version` is also rejected, so a
checking command cannot report success without performing verification.
The reference parser limits comment and decision nesting to 256; excessive
PPL tree depth is reported as an inconclusive check.  Malformed references
remain errors even when the input context is empty.  A valid check over
an empty context is explicitly reported as vacuous.

Checking status 0 means exact verification completed, 1 means a semantic
failure was proved, 2 means invalid input/reference/options or unsupported
checking, and 3 means checking was inconclusive or failed internally.
The CPU timeout handler returns 124.  Missing verifier support never
silently falls back to sampling or text comparison.  Checked solution
output, including appending to `-o`, starts only after verification succeeds.

The ppl\_pips regression suite includes a small set of numerical inputs
captured from PIPS/Linear integer-feasibility calls. Ordinary solving is
checked against stored answers in every build; ISL-enabled builds also
verify the stored native PipLib references with `--check`. Running these
tests requires neither PIPS nor PipLib. The fixture provenance records the
original signed constraints and their conversion to nonnegative unknowns.

For native PIP comparisons, a separate optional development tool is supplied
under `devtools/pip-benchmarks/`. Build it explicitly using its `build.py` script
and existing compatible PPL and GMP builds; optional `--piplib-prefix` and
`--isl-prefix` arguments enable the corresponding backends. It downloads or
installs nothing and adds no dependency to the ordinary PPL build. This tool
is separate from the `ppl_pips --check` verifier enabled by `--with-isl`.

The adapter compares ordinary nonnegative integer lexicographic PIP problems,
with separate construction, solving, first complete result serialization and
destruction phases. The website's native PIP table reports the CPU time for
these four phases together, excluding program startup and input parsing.
Its constraint/generator conversion table instead reports whole-process CPU
time, including startup, parsing and output. See
[devtools/pip-benchmarks/README.md](devtools/pip-benchmarks/README.md) for the
build command, supported inputs, control checks and measurement protocol.

An optional developer comparison program, `polylib_lcdd`, uses GMP
PolyLib for the same closed rational polyhedron conversions.  It is
disabled by default and is not installed.  To build it and run its
regression tests with `make check`, configure with

```
--with-polylib
```

This uses `pkg-config polylibgmp` when available, or searches the
compiler's usual paths.  A nonstandard installation can be selected with

```
--with-polylib=/path/to/polylib
```

Alternatively, set POLYLIB\_CPPFLAGS and POLYLIB\_LIBS explicitly, for example
for an installation using a lib64 directory.  The selected headers and
library must provide the GMP implementation (`polylibgmp.h` and
`libpolylibgmp`), rather than only a fixed-width implementation.  Configure
checks that the required API can be compiled and linked.  An explicitly
requested but unusable PolyLib installation is an error.  This option
requires `ppl_lcdd` to be enabled and does not add a dependency to libppl
or any installed PPL program.  `--without-polylib` skips its detection,
build, and tests entirely.

The optional `polka_lcdd` is a native, single-threaded developer tool for
relative conversion timings against PPL. It uses the standalone GMP Polka
API, without APRON or OCaml, and is neither built nor installed by default.
See README.polka.md for the pinned C-only dependency recipe, error handling,
workspace limits, and the exact timing boundary. Configure with

```
--with-polka=/path/to/standalone-polka
```

or use `--with-polka` and POLKA\_CPPFLAGS/POLKA\_LIBS for custom search paths.
An explicitly requested unusable library is an error. Configure runs a
small conversion to verify the GMP numeric ABI; cross-compiling this native
comparison tool is therefore unsupported. `--without-polka` skips all its
detection, builds and tests. It adds no dependency to libppl or installed
programs and can be selected independently of PolyLib.

Disabling these programs will shorten the compilation time by a few
seconds, and the time spent in `make check` by a dozen of minutes.
In exchange, you will give up an important opportunity to discover
whether the version of PPL you have built has been miscompiled.

## 10. Using the Git Sources

If you use the Git sources, you need GNU Autoconf 2.69 or later,
GNU Automake 1.13 or later and GNU Libtool 2.2 or later installed, with
their dependencies, including GNU M4 and Perl. After a `git clone` or
`git pull`, run `autoreconf` to regenerate the configuration and build files.
Use `autoreconf -f` to regenerate them regardless of their timestamps.

To also refresh the bundled auxiliary scripts and Libtool macros from
the installed tools, use `autoreconf -fi`.  The `-i` option installs
auxiliary files; `-f` replaces existing copies as well.  This can change
tracked files.  It does not upgrade the installed Autoconf, Automake
or Libtool programs.

## 11. Measuring MC/DC and Branch Coverage

The optional LLVM source-based coverage build measures MC/DC (modified
condition/decision coverage), branches, regions, lines, functions and
function instantiations.  It requires C and C++ compilers supporting
`-fprofile-instr-generate -fcoverage-mapping -fcoverage-mcdc`, together
with compatible `llvm-profdata` and `llvm-cov` tools.  Select all four
tools from the same LLVM installation.  Configure checks both compilers
by compiling, linking and executing a small program, then verifying its
branch and MC/DC report.  Unsupported or incompatible tools cause
configuration to fail.  This option currently requires a native build.

Use a fresh, separate build directory.  For example, replacing
/path/to/llvm and /path/to/ppl with the appropriate installation and
source paths:

```
$ mkdir ppl-coverage
$ cd ppl-coverage
$ CC=/path/to/llvm/bin/clang CXX=/path/to/llvm/bin/clang++ \
    LLVM_COV=/path/to/llvm/bin/llvm-cov \
    LLVM_PROFDATA=/path/to/llvm/bin/llvm-profdata \
    /path/to/ppl/configure --enable-mcdc-coverage \
      --enable-check=thorough --enable-interfaces='c c++' \
      --enable-assertions --disable-optimization
$ make -j14 coverage
```

Add the usual GMP and other configuration options as needed.  Choose
the job count for the machine.  C++20 is selected automatically, as in
ordinary builds.  Assertions and optimization retain their ordinary
configure meanings; the example enables assertions and disables
optimization explicitly.  Run `make clean` before changing
instrumentation or compiler flags in an existing build directory.
The coverage option cannot be combined with gcov coverage
(`--enable-coverage`), profiling (`--enable-profiling`), or Valgrind
testing.  With coverage disabled,
LLVM's coverage tools are not required.

`make coverage` builds and runs the configured `make check` suite with
the requested parallelism.  It starts with fresh profile data, saves
the numeric-type test executables before their runners delete them,
and includes coverage mappings from the built libraries and demos.
Profile merging retains zero-count records.  These distinguish unexecuted
implementations sharing a linkage name, preserving their coverage totals
when profiles from further test runs are combined.
Run the complete suite without overriding TESTS, SUBDIRS or the numeric
instances when establishing a baseline.  The existing test runners
choose the numeric instances supported by the configured build.

Results are written beneath the build directory's `coverage` directory:

```
summary.txt       Per-file and total coverage for the original src files.
html/index.html   Annotated source, branches, MC/DC and instantiations.
coverage.json     LLVM's machine-readable coverage export.
```

The original-source report excludes test drivers and external libraries.
Coverage attributed to the generated src/ppl.hh header is reported
separately in generated-header-summary.txt, generated-header-html/ and
generated-header-coverage.json.  This keeps the generated header from
being counted a second time in the original-source summary.  Template
coverage describes the instantiations present in the instrumented
programs, not every possible template instantiation.  LLVM's JSON export
filters file data and totals to the selected sources; its function
metadata can also include functions from other files.

Function coverage groups emitted definitions by their source location;
instantiation coverage also distinguishes their concrete implementations.
A template body exercised with one numeric type can therefore count as
a covered function while another instantiation remains unexecuted.
Code without emitted mappings is absent from these denominators, rather
than covered. Examples include uninstantiated templates and inactive
build alternatives. A 100% result describes the configured, mapped code;
inspect the source inventory and other supported build variants too.
An unused-function placeholder can span code omitted by the first full
mapping. Preserve mapping changes when comparing coverage denominators.
Some placeholders consist of one literal-zero region spanning an entire
function body. A source-coordinate union can then retain zero-count
entries for comments and blank lines even after that function executes:
its full mapping skips those spans. Inspect the mapping and counter kind
before treating such entries as missing tests. Keep the raw denominators
and record confirmed placeholder entries separately from statements that
still need meaningful test inputs.
The native summary combines instantiation statistics per definition;
it is not a union of all executed source coordinates. Annotated files
and detailed LCOV line entries can therefore differ from summary line
totals. Keep these views separate.

Branch and MC/DC comparisons also need their aggregation scope. LLVM's
native summary groups concrete instantiations by their source definition,
combining the covered and total statistics by their respective maxima.
It does not require every concrete instantiation to cover every outcome.
Keep the concrete-instance branch and condition records when selecting
numeric types or investigating a missing case. Macro expansions have their
own locations; the native function summary expands branch statistics but
does not recursively add macro MC/DC records. Do not compare that headline
with a sum of all concrete condition records as if they were the same metric.

For cumulative MC/DC, merge compatible execution profiles before asking LLVM
to evaluate independence pairs. Test vectors from separate runs can jointly
supply a pair absent from either run alone, so OR-ing previously reported
covered-condition flags loses information. Likewise, adding per-program
branch totals counts shared library implementations repeatedly. Preserve
the actual function, instrumentation layout, source and configuration
identities. Changing a source-root spelling does not make two implementations
different, but normalizing it requires checking the corresponding source
contents first; generated files need their own checks.

A cold physical line record can also refer to a comment or blank line
inside an instrumented source span. Check the exact mapping and source text
before treating every zero DA coordinate as an untested statement. Conversely,
a line containing C++ tokens can be a declaration, label or control delimiter;
token presence alone does not establish an executable statement. Keep all
such raw coordinates while recording their separate explanations.

A source file without emitted mappings needs a different review. Many headers
only declare members whose bodies are defined in other headers or translation
units, or contain types, traits and compile-time constants. Find the actual
implementation before looking for missing tests. Code excluded by the build
cannot be enabled by varying numerical input; check the source lists and
configure choices before treating them as supported configuration alternatives.
Alternative FPU backends need their actual target ABI and configuration.
Do not force architecture macros in one test client.

For each remaining unexercised function, check whether supported calls
can reach it in the measured configuration. Private wrappers with no
callers, unused callback overloads and disabled consistency checks can
still have emitted zero-count records. Record their definitions and call
sites separately from functions needing new tests, without removing
them from the raw totals. A core-only report for src/ does not measure
the foreign interfaces under interfaces/, including XSB Prolog.

A useful private operation can also have direct unit tests through a
narrowly named friend accessor. Such tests should construct valid states
and check the operation's actual contract, without exposing public methods
or changing access-control macros. Distinguish this direct unit coverage
from execution through the public interface. Conversely, removal of an
obsolete private operation changes the next build's mapped denominator;
it is a code cleanup, not an additional function executed by tests.

Some storage guards are excluded by coherent entry invariants as well.
A DB\_Matrix enters growth with equal row count and row width. Growth beyond
its row capacity constructs a replacement and returns before the later
column-growth block. Shrinking cannot enter that block either. Its later
capacity-exhausted arms therefore have no route from a coherent matrix;
this argument does not promise a reusable value after an arbitrary exception.
Likewise, CO\_Tree's only move\_data\_from caller is the shrinking path of erase,
which handles the last element separately and moves the donor before
removing an element. The donor at that call is nonempty. Retain these guards
and their raw counters, separately from supported allocation-failure paths
and from invalid-state invariant diagnostics.

Direct tests of a consistency predicate have a different contract from
ordinary domain operations. The private Grid and Polyhedron Status classes
provide individual flag setters and an OK() predicate for the documented
logical conjunctions. Their existing narrow test accessors can enumerate
those conjunctions, including inconsistent ones, and verify rejection and
diagnostics. This does not require placing inconsistent status in a domain,
forging a machine dump or calling a domain operation on invalid storage.
Retain the distinction when classifying invariant-checking coverage gaps.

The private Linear\_Expression sizing constructor has only one current caller:
the unequal-dimension Variable subtraction path, which omits the representation
argument and therefore selects the fixed SPARSE default. Its DENSE arm has no
route from that caller. This does not apply to the public copy constructors
that explicitly accept DENSE, or to direct Dense\_Row expression implementations.

The polymorphic expression dispatchers recognize the two concrete
row implementations that PPL constructs. Their remaining PPL\_UNREACHABLE arms
are extension guards for an unsupported third implementation; they are not
missing dense/sparse arithmetic inputs. Keep these counters in the raw totals.

Grid\_Generator's private point-to-parameter conversion has a line-handling
arm too. Its two current callers pass only points: the constraint-relation
query selects its POINT case, and difference construction tests is\_point()
before calling. Those producers cannot select the line-to-parameter arm.
This does not restrict construction of ordinary line or parameter generators.

Some arithmetic paths depend on native widths: the GMP bridges use a
different implementation when long long is wider than long. Record those
widths and GMP\_NUMB\_BITS with the results. Testing that alternative requires
an actual matching ABI, with GMP headers and libraries built for it.

The supported --enable-thread-safe option selects additional initialization,
thread-local storage and interruption-registration bodies. Exercise it in a
fresh coherent library, helper and test build, including the configured
Polyhedron/threadsafe1 and threadsafe2 tests. Defining PPL\_THREAD\_SAFE only in
a client cannot test the omitted implementation coherently. When collecting
LLVM coverage from concurrent tests, use the selected compiler's supported
-fprofile-update=atomic in both CFLAGS and CXXFLAGS to avoid lost updates of
shared instrumentation counters. Report this configuration and its mapped
denominator separately from the ordinary non-thread-safe census.

Coefficient configuration also selects executable definitions. A fresh
--enable-coefficients=checked-int64 build exercises bounded constant accessors
and result-policy handling absent from the default GMP build. Compile the
library, helpers and clients coherently for that choice, and inspect the
selected coefficient traits as well as native word widths. Report its emitted
mapping and coverage separately. A focused coefficient test cohort is not a
full core census of the selected configuration.

Compiler feature choices can also select different storage implementations.
For example, DB\_Row has a fallback when configure rejects zero-length arrays.
Test it with compiler flags that select that result in the real feature probe,
using a fresh library and test build. Changing a generated configuration macro
after compiling the library can make its layout disagree with the tests.
The existing dense MIP and PIP storage variant can be tested by configuring
an isolated build with CPPFLAGS=-DPPL\_USE\_SPARSE\_MATRIX=0. Compile the entire
library, test helpers and clients with that same definition: it selects a
different row type in both solvers. Do not combine objects compiled for the
two storage choices. Run the MIP and PIP tests against the complete build,
and report its coverage as a separate configuration.

Likewise, assertion-enabled Checked\_Number wrappers replace ROUND\_NOT\_NEEDED
with ROUND\_CHECK; a separate build with assertions disabled is needed to test
the corresponding exact-quotient fast path through those wrappers. Keep such
configuration supplements separate from the ordinary coverage dataset.

LLVM's executable regions provide a more detailed measure than source
lines, but are not an exact count of C++ statements. A covered line can
still contain an unexecuted region. Inspect both measures when checking
that the bodies of core operations have been exercised.

Profile-write timing also matters for global destructors: a runtime can
save counts before exit-time cleanup. Check observable execution before
interpreting zero cleanup counters as missing tests. The supported manual
initialization mode can exercise initialization and finalization before
main returns. Keep the raw totals and explain any measurement boundary.

Deliberately fatal subprocesses have a similar limitation: abort() and
\_exit() do not perform normal profile writing, so a passing parent test
does not imply that its children's executed counters were saved. LLVM's
Darwin continuous profiling mode, selected by `%c` in LLVM\_PROFILE\_FILE,
can retain those updates. Check this with the actual instrumented binary
and compatible coverage tools, including its MC/DC data. Keep such a run
as an explicitly identified supplement, paired with its own binary.
The current `make coverage` target selects its own ordinary profile-file
pattern; it does not enable continuous profiling automatically.

The output also retains the profiles, binary mappings, configure log
and tool versions needed to inspect the run.  These files can occupy
substantial disk space.  When collecting successive baselines, retain
one complete, usable dataset and compact historical summaries and
diagnostics as needed.  Removing an older run's profiles or binary
mappings prevents re-exporting it from the remaining data alone:
discarded profiles require rerunning tests, while discarded mappings
require rebuilding compatible instrumented programs.  Wait for all test
and profile writers to finish before pruning their output.

A failed test or a collection/reporting error makes the target fail;
incomplete runs must not be used as baselines.  Each new `make coverage`
replaces the previous coverage output, so save reports elsewhere before
running it again.
`make coverage-report` regenerates reports from a completed collection
without rerunning tests.  It merges the saved raw profiles again, recovering
zero-count records omitted by earlier sparse merging.  To correct comparisons
built from an older sparse profile, regenerate that profile from its raw
files and repeat the comparison.
Keep the original and generated source files
available and unchanged while inspecting or regenerating annotated
reports.  `make coverage-clean` removes the output; `make distclean`
also removes it.

Save the source revision with any baseline, and compare coverage using
the same toolchain and configuration.  Compiler warnings about
expressions excluded from MC/DC instrumentation must be reviewed:
successful configuration verifies basic capability, not that
every expression in PPL can be instrumented.  No minimum coverage
percentage is enforced.  First establish a baseline and inspect
unexecuted core functions, lines and regions.  Branch and MC/DC reports
then identify missing decisions and combinations.  Before classifying a
gap as unreachable, distinguish feasible test cases from inactive build
variants, type-specific conditions and defensive invalid-state checks.
Keep the original totals alongside any such explanation.

For an unexecuted function, identify the exact overload, receiver type and
access level before looking for new inputs.  A call to a similarly named
member of the underlying row or system does not exercise a forwarding
wrapper.  A callback passed to a template is exercised only if the selected
implementation actually invokes it.  Private helpers with no enabled
callers, and calls inside a literal `#if 0`, cannot be reached by varying
ordinary numerical inputs.  Record the relevant declarations and callers;
keep their coverage gaps visible for the later code review.

The private BD and octagon refinement helpers have equality arms that their
current public callers do not select. Bounded affine preimage passes only
non-strict inequalities. Generalized affine preimage handles equality through
its separate affine-preimage implementation and returns before calling the
helper. Varying valid public expressions therefore cannot exercise these
private equality arms. This restriction does not apply to the distinct public
linear-form filter or to equality constraints in ordinary construction.

The public Polyhedron linear-form refinement functions require every input
coefficient to be bounded. Their initial checks for an unbounded left or right
form therefore have no route from inputs satisfying that contract. This says
nothing about overflow in a difference or residual formed later: bounded input
coefficients can still produce such overflow, and those paths need numerical
tests. Keep the initial guard counters in the raw report.

The boundary unsigned and signed power-of-two modulo helpers also retain
infinity guards. Their only callers in PPL are the four lower/upper calls in
Interval::wrap\_assign(). That caller returns before the helpers if either
endpoint is infinite. It then clears boundary metadata; processing the lower
endpoint leaves the upper payload and its infinity marker unchanged in PPL's
provided information policies. Thus these callers do not select either
helper's infinity arm. This is a current caller restriction, not a restriction
on ordinary wrapping of unbounded intervals or on downstream direct calls to
the boundary helpers. Preserve the raw gaps with this explanation.

Rounded BD closure has supported finite-input certificate failures as well.
A zero native diagonal is insufficient when rounding has hidden a negative
cycle; exact feasible-potential analysis can reject the cycle after either
full or incremental closure. Context simplification also has a deliberate
final fallback after all selected constraints have been added or implied.
The exact reduction mask preserves the intersection, although a different
rounding order can leave a weaker native matrix entry and prevent the earlier
entrywise containment check from recognizing it. For binary precision p,
put H=2^(p+1): a stored H+(-H) bound followed by 1 gives 1, whereas forming
round\_up(1-H) first and then adding H gives 2. Check exact intersection
preservation, input enlargement and context preservation rather than requiring
one particular simplified constraint system or rounded closure history.

Some later BD queries repeat feasibility checks after shortest-path closure
has certified the unchanged rounded or bounded matrix. A feasible potential
still witnesses those repeated checks, and incompatible finite unary bounds
would contradict the same potential. Distinguish these later defensive
returns from the reachable closure-certificate failures above. Retain their
counters: this argument assumes the producer established its invariant and
does not cover an incorrect cache or an arbitrary forged matrix record.

The native octagon reduction certificate checks unary half-sums twice.
Its initial strong-matrix pass visits every logical pair using a snapshot of
the unary distances. The later facet pass repeats the same checked addition
on a subset of those pairs, and neither the snapshot nor the checked-addition
limits change between passes. If the first pass succeeds, the repeated
half-sum cannot newly overflow in the second pass. This does not exclude
failure of the first half-sum, of original-bound doubling or of subsequent
path sums; those have distinct finite-input producers and tests.

The octagon reduction certificate's zero-size guard also has a narrow
caller restriction. Its calls occur inside nonredundant-entry selection,
which requires positive dimension and hence a nonempty 2\*d matrix.
Zero-dimensional public queries return before that selection. This says
nothing about the certificate's other failure arms or zero-dimensional
operations in general; keep the raw zero-size counter.

A large unsigned Box donor does not necessarily select an infinity
fallback when converted to a signed propagation temporary. ROUND\_DOWN
converts a positive value above the signed temporary's finite range to its
largest finite value with a strict relation. The propagation helper handles
that result as a rounded open bound; the overflow flag alone does not select its
infinity-abandonment branch. Check the conversion direction and full result
class when identifying a missing branch, and test the exact coordinate hull
to ensure that conservative temporary bounds preserve every feasible point.

Other Box abandonment guards follow from the preceding conversion.
Negating a finite converted value downward stays finite: native floating
ranges are symmetric, and negating a signed integer minimum downward gives
the largest finite positive value with a strict relation. Dividing a finite
numerator by a converted positive integer coefficient of magnitude at least
one cannot enlarge its magnitude. These restrictions do not apply to an
oversized negative donor coefficient converted downward, which can reach an
infinity fallback in a genuine three-term equality with a nonempty segment.

A positive function counter need not give every textual body line a line
record. For example, an export of the global rational swap wrapper can record
six calls but only a zero-length region at the mpq\_swap macro call, omitting
that call line from its LCOV DA records. Compare the bound JSON regions and
LCOV records before interpreting such a gap. Function execution alone is not
a new physical-line hit; retain the original exports and raw coordinates.

Zero-width macro branch coordinates also need expansion-aware review. In an
LLVM 23 MC/DC export, a signed-short to signed-char checked conversion records
52 calls and 12 executions of each overflow return, while its two enclosing
zero-width CHECK\_P coordinates both report zero true and false counts. The
expanded macro records do report both outcomes. Compare the exact concrete
function, expansion files and executed return regions before interpreting
such coordinates as missing overflow tests. This observation does not prove
that every zero-width macro coordinate is an artifact; keep the original
counters and denominators and assess other sites separately.

Invariant-checking diagnostics are a distinct coverage category. For example,
Polyhedron::OK() reports inconsistent topology, cache status, dimensions and
saturation matrices. Its negative arms remain cold when the stated invariants
hold; a library error could make them execute, so this is a conditional
explanation rather than a proof that every producer is correct. Retain the
checks and their raw counters. A loader ending in a heavy invariant assertion
does not by itself promise runtime rejection of every forged complete state;
establish its supported serialization contract before adding such fixtures.

An ordinary Linear\_System copy integrates its pending rows and clears the
pending partition; Constraint\_System uses this ordinary copy. The Polyhedron
constructor taking a const Constraint\_System first makes such a copy, so its
later pending-row integration guard has no route from that current producer.
This does not apply to the distinct recycling constructor: it consumes the
original system and can receive genuine pending rows from a public machine
dump. Keep that supported ownership path and its tests separate from the
copy-constructor guard.

The pending Polyhedron update paths call the saturation-preserving sorting
helpers only when the corresponding constraint or generator system is already
known to be unsorted. Their sorted-entry early returns therefore have no
route from those callers. Pending admission also requires at least one
saturation matrix to be current and preserves that matrix; the helpers'
both-matrices-stale fallbacks are not selected by these producers. These are
current call-path restrictions, not more general helper preconditions or a
reason to remove their raw counters.

Limited H79 and BHRZ03 polyhedron extrapolation have a related precondition
argument. Both require the previous polyhedron y to be contained in x. After
minimization has established that y is nonempty, every point of y witnesses
that x is nonempty too. A later empty-x return therefore has no route for a
valid pair satisfying that inclusion. Retain the guard and its raw coverage
gap; violating the widening precondition would not be a valid numerical test.

Apply the same distinction to serialization tests.  A parser branch can
recognize a status encoding that current serializers never produce.
Establish whether such an encoding belongs to the supported input format
before treating it as a missing compatibility test.  Genuine dump histories
can still test replacement, ownership, record boundaries and rejection of
malformed input.  After a failed load, do not assume an unchanged object
unless the loader documents that guarantee.

Exact GMP oracles must respect the rational canonical-form precondition too.
A two-integer mpq\_class constructor can retain 8/4 without reducing it, while
ordinary equality assumes canonical operands. Normalize mathematical oracle
fractions before equality tests or assignment to raw checked-rational values.
Unreduced component pairs belong in tests of the canonicality predicate itself.

PIP row-sign serialization also depends on when a genuine dump is produced.
A pending cancellation can interrupt solve() at its first normal checkpoint,
after tableau admission and before feasibility pivots or parameter branching.
The valid interrupted object can then contain NEGATIVE or MIXED row signs,
even though completed solution leaves do not need those states. Such dumps
provide ordinary loader fixtures: reset the cancellation request, check the
object, restore its unedited dump, and resume against an exact solution oracle.
This producer does not establish a normal assignment of UNKNOWN, nor the
compatibility contract for arbitrary hand-written tableau states.

The row-sign codec separately recognizes UNKNOWN, the documented default
meaning that the sign has not yet been computed. Tests of that cache encoding
can forget only computed sign tokens in a genuine dump, verify that reversing
those substitutions recovers every original byte, roundtrip the record, and
resume against an independent solution. This checks cache invalidation and
the recognized codec state; it does not show that the current solver emits
UNKNOWN during ordinary execution or support arbitrary tableau edits.

Some remaining arithmetic branches are excluded by their producers. The
native floating-point helpers accept ROUND\_UP, ROUND\_DOWN, ROUND\_IGNORE and
ROUND\_NOT\_NEEDED, optionally with ROUND\_STRICT\_RELATION. After masking the
relation flag, direct rounding handles UP and the two unrequested modes;
inverse rounding handles DOWN. Their remaining save/restore fallback is
therefore inactive for the currently supported directions. Do not manufacture
an unsupported direction value merely to exercise that branch.

Two MIP branches have narrow producer explanations. The reserved
mapping entry for the inhomogeneous column is created as (0, 0), both when
initializing a tableau and when restoring its dump. Problem-variable entries
are appended after it; column deletion only decrements indices larger than
the removed column, and copy, assignment and swap preserve the pair. Thus the
constant term is never split by these producers. The branch for a nonzero
mapping[0].second has no current input route; a split problem variable is a
different case.

The phase-I working objective also has a nonzero final sign coefficient.
It starts at one, whereas every tableau row has zero in that final column.
Eliminating a nonzero pivot replaces the working row by a linear combination
whose multiplier on the old row is nonzero. Dividing by the row's positive
GCD cannot turn its sign coefficient into zero. The sole caller of artificial
column removal rebuilds that working objective first, so the fallback for a
zero old sign coefficient is not reached by the current phase-I producers.
This argument does not assume that the sign coefficient stays equal to one,
and does not establish the separate primal-basis feasibility invariant.

Some MC/DC gaps arise from logically dependent condition classifications.
For a nonempty zero-dimensional BD\_Shape or Octagonal\_Shape, a constant
constraint is tested by
  (is\_equality && constant != 0) || (is\_inequality && constant \< 0).
The first condition is always evaluated, and is\_inequality is the logical
complement of is\_equality. A pair independently changing the inequality
condition while retaining that first condition cannot exist. Enumerating
equality, weak inequality and strict inequality with negative, zero and
positive constants still tests the complete mathematical behavior: truth
is decided by the constant, and saturation means that it is zero. Retain
the coupled-condition coverage gap with that explanation.

Native floating-point interval text has a more specific rounding rule. It
reads a finite rational lower bound with ROUND\_DOWN and the upper bound with
ROUND\_UP. Negative lower overflow can therefore produce a strictly rounded
minus-infinity boundary; positive upper overflow can produce a strictly
rounded plus-infinity boundary. These are reachable supported numeric inputs,
including rational text beyond a format's exponent range. In the opposite
sign cases, the directed overflow helpers return the finite signed maximum,
not the reversed infinite result class. Explicit infinity tokens are a
separate producer and report exact infinity. Do not fabricate result enums
to cover a class that those finite native input directions cannot produce.

The Podelski--Rybalchenko ranking helpers constrain every retained Farkas
multiplier to be nonnegative. Coordinate projection preserves that property.
A nonzero line cannot belong to the resulting polyhedron: moving far enough
in one of its two directions would make some coordinate negative. Thus the
LINE generator arms in these helpers are excluded by the multiplier producer;
they are not missing tests for loops with unrestricted program variables.
The later linear image into ranking-function coefficients can contain lines,
so do not transfer this conclusion to the returned coefficient space.

The MS origin check has a more specific representation rule. Every line in
its initial multiplier polyhedron varies only the free constant coefficient.
Projection removes that coordinate and drops the resulting zero lines. It
preserves ray kinds and does not minimize the projected generator system
before the origin check. Opposite rays can therefore span a geometric line
without introducing a stored LINE row. This restriction excludes that
line-handling arm in the current call sequence; it is not a general
restriction on projected ranking-function spaces.

For a positive-dimensional nonempty coherent grid, minimized congruences
include a distinguished constant integrality row. The congruence-widening
selector visits positive dimensions only, and cannot select that extra row.
Its selected system therefore has strictly fewer stored rows than the original
minimized system. The later equal-row-count early return cannot be selected
by those producers, even if all nonconstant congruences have been retained.
This explains that optimization guard; it does not assert a wrong grid result
or justify constructing an incoherent representation to exercise it.

Grid optimization queries provide another call-contract example. For a
positive-dimensional coherent grid, bounds() handles marked emptiness and
failed generator conversion before its later minimization check. An up-to-date
valid generator system contains a point and is nonempty, so minimizing it
cannot discover emptiness. A successful bounds() call also establishes
minimized generators. The subsequent re-minimization guard in max\_min() is
therefore excluded by that caller contract. These observations concern valid
coherent representations, not arbitrary malformed serialized states.

In octagon frequency queries, zero dimension returns before the variable
loop. Each completed iteration has either recognized a zero coefficient or
eliminated its variable using an equality; otherwise it returns false inside
the loop. The final repeated nonconstant check therefore has no supported
route. Likewise, rounded affine analysis initializes its potential to zero
and takes minima with valid finite or positive-infinity bounds. Its first
finiteness check cannot fail before arithmetic has changed that potential.
Keep these producer-excluded branches distinct from genuine finite-input
certificate rejection: a native midpoint numerator or a temporary signed-word
path sum can overflow even when all original bounds are finite and valid.
Tests of such rejection must verify exact geometry and affine dimension with
independent rational models, rather than requiring a particular fast
certificate to succeed.

Some cold arithmetic tails are excluded by fixed dispatch constants. In
assign\_int\_float() and assign\_mpz\_float(), round\_direct(ROUND\_UP) is always
true because ROUND\_DIRECT is ROUND\_UP. Their subsequent ROUND\_DOWN and
source-versus-rounded-value fallback arms therefore have no current route;
changing the ambient FPU mode does not change that enum comparison. This is
separate from testing conversions in the supported rounding environment.
After their NaN checks, the floor and ceiling helpers use ROUND\_DOWN and
ROUND\_UP, respectively. The floor dispatch therefore selects inverse rounding,
and the ceiling dispatch selects direct rounding. Numerical values and the
ambient hardware mode cannot select their remaining dispatch arms.

The preliminary ext\_to\_handle() dispatch depends only on the argument type
and the policy's has\_infinity/has\_nan constants; it does not inspect its
argument. Numerical inputs cannot change that dispatch within a fixed
instantiation. Its subsequent NaN and infinity tests are different: their
outcomes depend on values when the chosen policy supports those classes.
For example, finite scaling and modulus histories under the same existing
checked native policy complement its NaN/infinity histories and establish
MC/DC pairs. A cold condition mentioning a policy constant therefore needs
its complete decision and producer reviewed before it is called infeasible.

Interval::refine\_universal() checks for an empty receiver before dispatch.
For NOT\_EQUAL, the intervening inequality-only block does not execute or
modify the receiver. The repeated empty-receiver return in that switch arm
therefore cannot be reached after the first check has succeeded. Keep the
raw counters; do not create an inconsistent interval to select the branch.

The private Congruence\_System::remove\_rows() helper also has an unordered
removal arm. Its only current PPL caller is Grid's suffix-dimension removal,
which passes keep\_sorted=true. No configure option or numerical input can
select the false arm through that caller. This caller proof does not claim
anything about the correctness of that unused arm.

Finite octagon unary bounds can overflow a cross half-sum while an earlier
unary self-sum remains finite. Let h=2^(emax-3), where emax is the native
format's maximum exponent. The constraints C\<=A\<=h and B\<=3h have finite
stored unary bounds 2h and 6h, but their sum 8h overflows. With A ordered
before B, the small unary self-sum 4h succeeds before the missing cross
bound is checked. This selects a different certificate rejection from the
large unary self-sum. The exact shape has vertex (h,3h,h) and recession
rays (-1,0,-1), (0,0,-1), (0,-1,0); its non-box constraint C-A\<=0 also
prevents the unary-box shortcut. Test the literal geometry, reduction and
later clipping rather than assuming that every overflowing half-sum reaches
the same guard.

Some zero DA coordinates have positive counters without their own region
entry. In the octagon reduction certificate, the common-scale update follows
a zero-count gap ending at that line. The rounded-reduction fallback has a
similar mapping after an inactive constexpr arm. A positive enclosing region
can execute these operations while LLVM's physical-line reconstruction leaves
their DA records at zero. Check the exact JSON segments and region-entry flags,
as well as the callee counters, before adding duplicate numerical tests. Keep
the original DA coordinates and denominators in the report.

Some sparse simplex guards are constrained by their local producers. In
MIP\_Problem::steepest\_edge\_exact\_entering\_index(), the candidate-column
snapshot records only working-cost coefficients with the selected nonzero
sign. The intervening norm calculation changes the snapshot's denominators,
not the working-cost row. Each saved index therefore still identifies the
same nonzero cost at the final lookup. Its missing-index and zero-cost
fallbacks cannot be selected by a valid numerical input in that call. This
proof concerns this particular snapshot; it does not assume that arbitrary
Sparse\_Row objects never contain explicitly stored zeros.

The artificial-variable interval also excludes the tableau's final sign
column from the basis. Artificial columns are assigned consecutive indices
in [begin\_artificials,end\_artificials); every other eligible basis column
precedes that interval. A basis index satisfying the first comparison in
erase\_artificials() must therefore satisfy its upper-bound comparison too.
Exercise dependent equalities and different basis histories, but do not
construct an invalid basis merely to select the excluded comparison. Keep
these cold guards in the raw coverage totals and distinguish their producer
proofs from the remaining outcome searches.

Some symbolic row-loader checks are constrained by their token producers.
Constraint::ascii\_load() selects equality exactly for the "=" token; its
other accepted tokens select inequality. The later EQUALITY-case rejection
of a token different from "=" therefore has no route in that call sequence.
Generator::ascii\_load() likewise selects a line exactly for "L", excluding
its later LINE-case rejection of a different token. Topology conversion
does not change either kind flag. These narrow producer proofs do not
exclude unknown-token rejection, topology handling or other malformed-input
paths. Keep those distinctions in the raw coverage classification.

Grid::simplify\_using\_context\_assign() has a related end-of-loop invariant.
Its non-redundant congruence list is nonempty whenever the selection loop
is entered. Starting from the context, adding all those congruences gives
exactly the original intersection: the omitted congruences are already
implied by the context. At the latest, the final insertion therefore makes
w empty when the target intersection is empty, or makes w included in the
target when it is nonempty. The loop returns at that insertion. Its normal
end condition cannot become false on valid input. This does not exclude
earlier insertions, the empty/nonempty distinction or the generator-ranking
decisions, which need their own outcome tests.

Several other cold outcomes are constrained by their producers. In the
BHRZ03 widening helpers, a generator can be a closure point only in NNC
topology. The polyhedra and their generator systems have matching topology.
Consequently, in g.is\_closure\_point() && !closed, the second condition
cannot be false when it is evaluated. This applies to the closure-point
arms in both the combining-constraints and evolving-points techniques;
it does not exclude their point arms or the other geometric decisions.

The private BD\_Shape::left\_one\_var\_refine() helper accepts only a left
coefficient equal to the singleton +1 or -1, and a constant right operand
or a right coefficient of the same kind. With a variable on each side,
there are exactly four sign pairs. Earlier returns exhaust the equal or
mixed pairs before later tests, forcing some remaining predicates. The
two sign predicates for each coefficient are also complementary, so they
cannot provide independent MC/DC witnesses outside those four pairs.
Constant-right cases have the same producer restriction. Keep these
excluded outcomes visible with the caller proof instead of inventing
non-unit inputs for this private helper. The Octagonal\_Shape filter has a
different caller and must be assessed separately.

In PIP compatibility pivot selection, rows enter the candidate map only
when their constant term is negative. A saved cost is initialized from
such a term, and every replacement also uses such a term. The later
tie-breaking helper copies costs without changing them. By induction,
both saved and incoming costs are negative at the sign comparison. They
cannot be zero or have different signs. Ratio comparisons after this
shortcut still require positive/negative/equal ordering cases; the invariant
does not exclude those cases.

Complementary conditions can also leave a precise MC/DC obligation unsatisfied
although both Boolean outcomes execute. LLVM compares condition values only
where both test vectors evaluated that condition; skipped conditions are
DontCare. If changing the selected condition necessarily changes another
condition evaluated in both vectors, the pair cannot isolate its effect.

In Generator\_System::relation\_with(), four decisions combine sp\_sign \> 0
with a later sp\_sign \< 0 or sp\_sign \<= 0 test. Zero scalar products have
already been handled, so the later sign test is exactly the complement
of the first, always-evaluated sign test. No independence pair can isolate
that later condition. This does not make either sign or decision outcome
unreachable, or remove the need to test the relation-state combinations.

The finite-bound pruning decision in MIP\_Problem::solve\_mip() similarly
cannot isolate its later MINIMIZATION test. Reaching that test requires
an incumbent, so the earlier MAXIMIZATION test was also evaluated. The
two supported modes are complementary; changing bounds or branch order
cannot break that dependency. This is a restriction on that condition's
independence pair, not on the feasibility of either pruning outcome.

MIP incumbent replacement is similarly constrained by earlier pruning.
For a finite relaxation value v and an existing incumbent b, maximization
abandons the node when v \<= b, and minimization when v \>= b. Thus a
surviving integral point strictly improves the incumbent in the selected
direction. No intervening operation changes v or b. Without an incumbent,
replacement is unconditional. The later replacement decision therefore
cannot be false on a valid execution, and its conditions cannot have
MC/DC independence pairs that change that decision's result. This does
not exclude the earlier pruning decisions or the unbounded path.

Keep these precise outcomes in the raw totals and record the producer
proofs separately. They do not justify manufacturing invalid internal
states or changing the library merely to satisfy a coverage counter.

Floating-point coverage tests must respect the library's rounding-mode
contract. After changing the hardware mode, call set\_rounding\_for\_PPL()
before using PPL abstractions based on floating-point numbers, as required
by Init\_defs.hh. Save and restore the complete environment around the test.
The round\_direct() predicate compares Rounding\_Dir encodings; it does not
query the current hardware mode. In particular, ROUND\_DIRECT is ROUND\_UP,
so changing fesetround() cannot select a round\_direct(ROUND\_DOWN) outcome.
Do not treat failures caused by violating the floating-point environment
precondition as evidence for a library repair. Keep such cold mapping
outcomes in the raw reports and classify the precise fixed predicate.

Constructor initializers can also produce more than one source coordinate
for a single emitted constructor identity.  Check the actual mappings and
declaration before interpreting each cold coordinate as another untouched
function.  Preserve the raw coordinates and explain any duplication
separately; do not mix this explanation with the instantiation counts.

Examples confirmed in the retained coverage exports are the constructors
of MIP\_Problem::RAII\_Temporary\_Real\_Relaxation, I\_Constraint\_Rel (the Result
and Relation\_Symbol overloads), and Implementation::Wrap\_Dim\_Translations.
Each literal-zero placeholder has an executed mapping for the same exact
mangled constructor identity. These are mapping artifacts, not missing
constructor test inputs. Keep both records in the raw report; do not merge
unrelated overloads, instantiations or constructor variants by demangled name.

Fatal diagnostic helpers need a separate collection check. Their permanent
subprocess tests check termination and exact diagnostics, but their children
exit without the ordinary profiling cleanup. On a toolchain supporting
continuous profiling, rerunning the same executable with an LLVM\_PROFILE\_FILE
pattern containing %p%c can retain those counters. Keep the exact binary/profile
bindings and label the resulting supplement separately from ordinary
exit-time collection. Where continuous collection is unavailable, retain
the behavioral test results separately. Do not change library termination
behavior or flush profiles from a signal handler to obtain coverage counters.
Abnormal child termination can distort derived counts around the aborting
call in the test driver. Use the supplement to establish the diagnostic
helpers' execution; do not infer normal-return paths from those driver counts.

LLVM's source-based coverage and llvm-cov manuals describe the reports
and their limitations:

<https://clang.llvm.org/docs/SourceBasedCodeCoverage.html>
<https://llvm.org/docs/CommandGuide/llvm-cov.html>

## 12. Thread-safe Builds

Configure with `--enable-thread-safe` and use the resulting headers and
library together.

See [README.thread-safe.md](README.thread-safe.md) for worker lifetimes,
shared-object synchronization, binding restrictions and the tested example.

## 13. Restricted Numerical-Backend Verification

The optional Python 3 driver `devtools/check_numerical_profiles.py` makes fresh,
coherent library, helper and test builds. It is a maintainer command, outside
ordinary `make check`. Use a new build directory outside the source tree:

```sh
CXXFLAGS='-O2 -std=c++20' devtools/check_numerical_profiles.py \
  --build-root=/path/to/new-numerical-profiles --jobs=2
```

Set `CC`, `CXX`, `CPPFLAGS`, `CFLAGS`, `CXXFLAGS`, `LDFLAGS` and `MAKE` as needed
for the toolchain. Pass extra configure options using repeated
`--configure-arg=--option=value` arguments, for example a nonstandard GMP
installation or a selected coefficient type. `--profile=no-inexact` and
`--profile=no-fpu` select one profile. The driver retains logs, configured
capabilities and explicit test results in each build directory and requires
PASS from every selected test; a SKIP cannot validate the profile.

| Profile | FPU control | Native floating formats | Inexact observation |
| --- | --- | --- | --- |
| Ordinary configured build | As detected | As admitted by configure | As detected |
| `no-inexact` | Required | At least one retained | Disabled in the private generated capability header before compiling any library or client |
| `no-fpu` | Disabled by `--disable-fpmath` | Disabled | Backend unavailable |

The `no-inexact` override models the C99 backend's unavailable status path. It
is not an installed configuration, a product configure option, or evidence
that the host physically lacks IEEE flags. Native x87 and SPARC status access
is outside that simulation. The profile must execute
`numericexactnessnostatus1`, rather than skip it. It also runs conversion,
inexact-selection, result-protocol, small-constant and interfaced-box tests.

Unavailable inexact observation can weaken a reported comparison relation
without weakening the outward numerical bound. A relation containing equality
does not prove that rounding occurred or that the bound is inexact. Exact
construction and assignment prerequisites remain in force. Assertion-enabled
wrappers can select a different status path from release wrappers; repeat with
`--configure-arg=--disable-assertions` when checking those paths.

Unavailable FPU control is a different configuration: rounded native floating
instantiations are not admitted, and unsupported backend control/status calls
report `std::logic_error`. The `no-fpu` profile runs the unavailable-backend,
inexact-selection, result-protocol, small-constant and remaining ten box-alias
tests. It must not be used to claim coverage of admitted floating arithmetic.

---

Copyright (C) 2001-2010 Roberto Bagnara

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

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
licenses along with the PPL, write to the Free Software Foundation,
Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02111-1307, USA.

For the most up-to-date information see the Parma Polyhedra Library
site: <https://bugseng.com/ppl>.
