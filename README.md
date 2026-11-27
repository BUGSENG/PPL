Copyright (C) 2001-2010 Roberto Bagnara

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

See below for the copying conditions.

# Parma Polyhedra Library

The Parma Polyhedra Library (PPL) is a C++20 library providing numerical
abstractions and exact optimization for applications in program analysis,
verification and related fields.

The PPL is developed and maintained by BUGSENG srl. It provides a native
C++ interface and bindings for C, Java, OCaml and Prolog.

During its first 25 years, the PPL and the research underpinning it have
been cited in at least 790 publications, including journal articles,
conference and workshop papers, books and book chapters, technical reports,
and theses and dissertations.

The citing literature spans fields as diverse as software and hardware
verification, compiler optimization and parallel computing, embedded systems,
control engineering and robotics, cybersecurity and cryptography, artificial
intelligence and machine learning, databases and computer networks,
mathematical optimization and computational geometry, biology and
neuroscience, chemistry and ecology, quantum information and theoretical
physics, celestial mechanics, finance, energy management, healthcare
operations, and computational law.

## Numerical capabilities

The PPL supports:

- Not necessarily closed convex polyhedra, represented by finite systems
  of linear equalities and strict or non-strict inequalities with rational
  coefficients.

- Polyhedral Minkowski addition and time elapse.

- Polyhedral envelopes and weak joins computed from constraint descriptions,
  for closed and not necessarily closed polyhedra.

- Polyhedral H79 and BHRZ03 widenings, with HPW01 and HH95
  extrapolations for closed polyhedra.

- Bounded Chvátal half-pair cuts for refining integer-point
  approximations of closed polyhedra.

- Boxes, bounded-difference shapes and octagonal shapes, offering
  different complexity and precision tradeoffs, with a choice of integer,
  rational and floating-point coefficient types.

- Grids, described by systems of linear congruence relations with
  rational coefficients.

- Finite powersets and products of numerical abstractions.

- Linear and mixed-integer linear optimization using exact arithmetic,
  including strict inequalities involving continuous variables and exact
  attained or unattained finite bounds.

- Exact feasibility checking for systems with strict inequalities and a
  selected subset of integer variables, with optional feasible-point
  witnesses; the remaining variables range over the reals.

- Polyhedral integer-point queries on selected coordinates, respecting
  excluded boundaries of NNC polyhedra.

- Parametric integer programming.

- Termination analysis through the automatic synthesis of linear
  ranking functions.

Dimensions are selected at runtime, within the library limits and
available memory. The C++ interface supports natural mathematical
notation: for example, `x + 2*y + 5*z <= 7` constructs a linear constraint.

## Requirements, specifications and verification

The PPL includes a full set of requirements and software specifications.
High-level requirements describe the library's objectives and capabilities;
low-level requirements refine these obligations; software specifications
define the detailed behavior and contracts of its interfaces and operations.
Traceability connects requirements and specifications to implementation
and tests.

The complete requirements and specifications are included in the source
distribution and published as browsable documentation. They complement
the user manuals and API references by specifying preconditions,
postconditions, exceptional behavior and other contractual obligations.
See `doc/requirements/README.md` in the source distribution.

The maintained production implementation uses C++20 and C18. Compliance
with MISRA C++:2023 incorporating Technical Corrigendum 1 and MISRA C:2025
is a project goal for a future release.

The PPL has an extensive suite of unit and regression tests, providing
extensive statement, branch and modified condition/decision coverage
(MC/DC). Tests check mathematical results using independent oracles and
exercise boundary cases, ownership and lifetime contracts, exceptional
conditions, interruption and recovery. Failure-injection tests check
behavior when resources cannot be obtained or operations cannot complete.
Tests also exercise coefficient and interval policies, thread-safe worker
lifetimes and restricted numerical configurations.

Coverage results identify the source version and build configuration
assessed. See `tests/README.md` in the source distribution for testing
guidance and [README.configure.md](README.configure.md) for coverage
measurement and interpretation.

## Language interfaces

The language interfaces provide access to the library's numerical
abstractions, optimization solvers and termination-analysis facilities.
The available operations and domain instantiations depend on the
interfaces selected at configuration time.

The C interface documents object ownership, borrowed views and their
invalidation conditions. The Java interface uses JNI. The OCaml interface
uses Zarith for integer coefficients and supports dynamic loading.
Interfaces are available for several Prolog systems.

The interface-specific READMEs under `interfaces/` describe dependencies,
configuration, installation and use. See
[README.configure.md](README.configure.md) for interface selection.
[README.interfaced-boxes.md](README.interfaced-boxes.md) describes the box
aliases available to the bindings and their endpoint policies. These
intervals describe sets of real numbers; integer endpoint storage does
not imply machine-integer wrapping semantics.

## Thread-safe builds

Optional thread-safe builds support concurrent computations using
independently owned PPL objects. Each worker thread must initialize its
PPL state and destroy its dependent objects before finalizing that state.
Access to shared objects requires synchronization, including apparently
read-only queries that update internal caches.

See [README.thread-safe.md](README.thread-safe.md) for initialization and
lifetime rules, binding restrictions and a complete public-header example.

## Building and testing

Building the PPL requires:

- A C++20 compiler.
- A C18 compiler.
- GMP version 6.3.0 or later, with its C++ interface enabled and a C++ ABI
  and runtime compatible with the PPL and its C++ clients.

Selected language interfaces and documentation-generation tools have
additional requirements.

Stock GMP is supported. An optional GMP integer relocation extension
makes coefficient object-lifetime and ownership contracts explicit.
See `README.gmp-relocation.md` for the supplied patch and build guidance.

Read:

- [INSTALL](INSTALL) for generic build and installation instructions.
- [README.configure.md](README.configure.md) for PPL configuration,
  dependencies, language interfaces and building from Git.
- [README.packaging.md](README.packaging.md) for downstream packaging,
  staged installation and installed-client checks.
- `doc/README.doc.md` for documentation generation and installation.

Installing prebuilt manuals does not require the tools used to regenerate
them. All requirements and specification sources are included in source
distributions, independently of whether StrictDoc is available locally.

Run `make check` in the build directory to execute the configured test
suite. The separate maintainer checks for restricted numerical backends
are described in [README.configure.md](README.configure.md).
The installed `ppl-config` program and `pkg-config` metadata provide
configuration and linking information for applications using the library.

See [NEWS.md](NEWS.md) for release information, compatibility changes and
migration guidance.

## Licensing

The PPL is free software, distributed under the GNU Affero General Public
License, version 3 only (AGPLv3-only). See [COPYING](COPYING) and the
individual file notices.

Documentation and independently licensed third-party material carry their
own copying terms. The optional GMP patch retains the terms of the
corresponding GMP files, including the GNU GPL for its test code. See
the [GMP patch documentation](README.gmp-relocation.md#licensing-of-the-patch)
for the terms and license texts. The copying terms for this README
appear below.

## Documentation, source and support

Project website and documentation:

<https://bugseng.com/ppl>

Public Git mirror:

<https://github.com/BUGSENG/PPL>

Report suspected defects and documentation problems through GitHub Issues:

<https://github.com/BUGSENG/PPL/issues>

See [BUGS.md](BUGS.md) for reporting guidance. For general questions and
discussion, write to <ppl-devel@bugseng.com>.

See [CREDITS.md](CREDITS.md) for the people, projects and organizations
whose contributions and support have made the PPL possible.

## Source layout

The main source directories are:

```text
src/         The C++ library and public headers.
interfaces/  C, Java/JNI, OCaml and Prolog bindings and their generators.
tests/       C++ regression tests and shared test support.
demos/       Command-line programs and example inputs.
doc/         Manuals, requirements, specifications and bibliographies.
m4/          Autoconf probes and build-system support.
utils/       Build utilities and test helpers.
devtools/    Maintainer tools.
```

The `Makefile.am` files list the sources and tests in each directory.
In a Git checkout, use `git ls-files` to inspect the tracked files.
Release archives also contain generated build files; see
[README.configure.md](README.configure.md) for bootstrap, configuration
and documentation instructions. The [developer tools guide](devtools/README.md)
explains how to run the optional maintainer tools.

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
the Free Software Foundation; version 3 of the License only. The license
is included, in various formats, in the `doc` subdirectory of each
distribution of the PPL in files named `agpl.*`.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public
License for more details.

If you have not received a copy of one or both the above mentioned
licenses along with the PPL, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: <https://bugseng.com/ppl>.
