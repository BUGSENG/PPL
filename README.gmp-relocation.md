Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

See below for the copying conditions.

# Optional GMP integer relocation extension

PPL requires GMP 6.3.0 or later, with its C++ interface enabled.
Both stock GMP and patched GMP are supported.  Configure automatically
detects the optional extension; no additional PPL option is needed.

## Licensing of the patch

The supplied patch retains the copying terms of the corresponding files in
GMP 6.3.0. Its components have different terms:

- Changes to `gmpxx.h` and `cxx/limits.cc` use GMP's library terms:
  [GNU LGPL version 3](COPYING.LGPL-3) or later, or
  [GNU GPL version 2](COPYING.GPL-2) or later, at the recipient's choice.
- The new `tests/cxx/t-relocate.cc` test uses the
  [GNU GPL version 3](COPYING.GPL-3) or later, as stated in its notice.
- Additions to `doc/gmp.texi` use the
  [GNU Free Documentation License version 1.3](COPYING.FDL-1.3) or later,
  with no Invariant Sections and GMP's existing cover texts: the Front-Cover
  Text is "A GNU Manual" and the Back-Cover Text is "You have freedom to copy
  and modify this GNU Manual, like GNU software".
- Changes to the test makefiles retain their upstream notices and applicable
  terms, including the permissions for generated files.

See the [GMP copying conditions](https://gmplib.org/manual/Copying.html) and the
[GMP manual's copying notice](https://gmplib.org/manual/). The corresponding
license texts are included in the source distribution; the existing notices
in the patch are preserved.

## Why the patch is desirable

PPL's sparse coefficient tree and dense coefficient rows transfer integer
objects when storage grows, shrinks or is rearranged.  The optional GMP
extension improves the portability of these transfers by making their
object-lifetime and ownership contracts explicit.

With stock GMP, the existing memcpy/memmove transfers do not explicitly
start destination mpz\_class object lifetimes.  C++ object-lifetime rules
therefore present a potential portability risk, including undefined
behavior under compiler optimizations.

The patch addresses this portability risk.

The patch supplies consuming relocation operations that start the required
destination lifetimes.  They retain limb allocations and bulk transfers,
without copying limb contents, resetting consumed sources or allocating
additional memory.  Normal GMP copy, move and destruction contracts remain
unchanged.

PPL uses these operations when available.  Otherwise it retains its existing
transfers and configure warns when GMP coefficients are selected.  There
is no slower move-and-destroy fallback or run-time check on each transfer.
Bounded coefficients retain their existing transfers without this warning.

Source slots outside the destination range are consumed: they must not be
read, assigned to or destroyed.  Reconstruct them or release their storage
without those destructors.  Overlapping slots remain live and receive their
destination values.  The patched GMP manual gives the complete storage,
overlap, no-op and ownership contracts.  Ordinary PPL clients need not invoke
these low-level operations.  Their slots must not be base-class subobjects.

Even for empty ranges or zero shifts, these operations require valid
storage pointers and ranges, as do memcpy and memmove.  Null pointers
are not accepted.  This avoids adding redundant checks to each transfer;
PPL handles empty unallocated rows before calling the operations.

Bulk relocation expresses the destination lifetimes with placement
constructors.  Optimizing compilers can eliminate the empty construction
loops; unoptimized builds can retain them and incur overhead.  PPL's standard
optimization setting uses -O2.  Performance evidence must therefore be
interpreted with the compiler and optimization flags used for the build.

## Building a patched dependency

patches/gmp-6.3.0-relocation.patch targets the official GMP 6.3.0 release.
It is a proposal, not an accepted GMP release feature.  Do not apply it to
other releases.  PPL checks later releases for the actual capability.
The official archive is https://ftp.gnu.org/gnu/gmp/gmp-6.3.0.tar.xz,
with SHA256:

```
a3c2b80201b89e68616f4ad30bc66aee4927c3ce50e33929ca819d5c43538898
```

Use fresh sources and a private prefix, for example:

```
cd gmp-6.3.0
patch -p1 -F0 < ../ppl/patches/gmp-6.3.0-relocation.patch
cd ..
mkdir build-gmp-6.3.0
cd build-gmp-6.3.0
../gmp-6.3.0/configure --enable-cxx --prefix="$PWD/../gmp-relocation" \
  CFLAGS='-O2 -g -std=c18' CXXFLAGS='-O2 -g -std=c++20'
make -j2
make -j2 check
make install
```

Choose compatible compilers and appropriate parallelism.  Explicit C18
mode avoids failures of GMP 6.3.0's old configure probes with compilers
defaulting to C23, such as GCC 16.  The release patch includes the generated
test Makefile.in and needs no Autoconf or Automake.

Regenerating the changed GMP manual requires Texinfo.  Without it, pass
MAKEINFO=true consistently to make, make check and make install; the code
is built and tested normally, but installed Info documentation remains the
old release manual.  The added manual text is also available in the patch.
Do not ignore rejected patch hunks or silently overwrite system headers.

Configure PPL with its existing --with-gmp=/absolute/path/to/gmp-relocation
option.  Ensure the runtime loader also selects that installation.

The alternative --with-gmp-build option selects an uninstalled GMP build.
In that case, ppl-config preserves the selected Libtool .la library paths;
link clients through Libtool while using that uninstalled dependency.
Use an installed private prefix with --with-gmp for ordinary compiler
link flags.

## Consistency checks and their limits

The patch changes mpz\_class's definition even though its layout is unchanged.
Rebuild libgmpxx, PPL and relevant C++ clients/dependencies with consistent
headers.  Privately shadowing gmpxx.h while retaining stock C++ binaries is
not a valid substitute for a coherent installation.

Configure checks the header feature revision, operation signatures and
matching versioned libgmpxx marker using compilation and linking.  These
checks also work when cross-compiling and add no call to PPL's relocation
paths.  Stock header plus stock library succeeds with the warning; matching
patched components enable the extension.  Mixed installations are errors.

PPL records the selected mode in its generated public header.  Client
compilation fails if its GMP header disagrees, in either direction,
including when PPL uses bounded coefficients.  Use the matching header or
rebuild PPL.  Do not override the recorded macro to bypass this check.

The marker cannot certify arbitrary third-party binaries or a different
library selected later by the runtime loader.  Clean, consistent builds
and deployment remain necessary.  Existing version and ABI checks also
apply.  Supporting stock and patched GMP does not permit mixing them.

The language rules relevant to this improvement are C++ object lifetimes,
trivially copyable subobject representations and consistent class
definitions across translation units. See the
[C++20 working draft N4861](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2020/n4861.pdf),
sections `[basic.life]`, `[basic.types]` and `[basic.def.odr]`.

## Copying conditions

This file is free software; unlimited permission is given to copy and/or
distribute it, with or without modifications, as long as this notice is
preserved.  It is distributed without any warranty.
