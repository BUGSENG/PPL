Copyright (C) 2001-2010 Roberto Bagnara \<bagnara@cs.unipr.it\>

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

See below for the copying conditions.

# How To Use the Test Programs (If You Really Want To Use Them)

The programs in this directory are part of the extensive test suite of
the Parma Polyhedra Library (PPL).  They have various origins:

1. some have been written to test the expressivity of the library;
2. some have been written to reproduce bugs that have now been fixed;
3. some have been written in order to increase the proportion of the
   library's code exercised by test suite.

The tests provide permanent checks of the library's documented behavior.
When adding numerical examples, derive the expected result independently
of the implementation being tested.  Literal points, bounds, residue
classes and exact rational calculations can provide useful oracles.
Tests reproducing a repaired problem should explain its origin and retain
the input that exposed it.

## Running the tests and reading their output

Run `make check` from the build directory to run all tests, or from a
test subdirectory to run that suite alone.  To display diagnostic output,
use `PPL_NOISY_TESTS=1 make check`; `PPL_VERY_NOISY_TESTS=1` enables the
additional diagnostics provided by some tests.

Suites using Automake's parallel test driver save each test's output in
its `.log` file.  When either noisy flag is set, that output is also
printed after the test completes.  Without the flags, the terminal shows
only the usual test results.  Tests run directly, and suites using the
serial driver, print enabled diagnostics as they run.

After a failure, save the suite's `test-suite.log` and the individual
`.log` files before rerunning: `make check` replaces them.  For example,
failures in the Powerset suite are collected in
`tests/Powerset/test-suite.log` relative to the top-level build directory.

## Adding tests for core coverage

Use valid public operations and documented preconditions to reach an
unexecuted path.  Check the result, including endpoint inclusion or
integrality where relevant; executing a call without checking its
mathematical meaning is insufficient.  For operations that update an
object, useful cases include pending constraints, copies and subsequent
updates, with checks that independent objects retain their values.

Once the relevant functions and lines execute, inspect missing branch
outcomes and MC/DC independence pairs before selecting more examples.
Compare against the cumulative baseline: a condition missing from one test
program can already be covered by another. Vary mathematical decisions such
as residue compatibility, boundedness and endpoint inclusion, rather than
adding inputs that merely repeat the same outcomes. Include public update
histories when a deferred computation or cached answer changes the path.
Use descriptive group names stating the behavior checked.

For a larger batch, select complete operation families and check their
cumulative outcome gains before adding further examples. An independent
finite model can make a broad input matrix precise: interval endpoints
and the open cells between them form a partition on which set operations
can be checked by Boolean membership. Include empty sets, singleton
endpoints, unbounded sets and supported infinity points. For quantified
relations use the witness set's infimum, supremum and attainment; one
sample point in an unbounded cell cannot decide an existential comparison.
Arithmetic matrices should check finite and special operands in each
position, supported rounding directions and documented result ownership.
Keep a newly failing family separate while continuing independent families.

Register each new program and its C++ source in the suite's Makefile.am.
The Box, BD\_Shape, Octagonal\_Shape and Concrete\_Expression runners select
their configured numeric instances; preserve that selection rather than
hard-coding the type available on the development machine.  Tests for
native floating-point behavior must respect the configured format
capabilities.  A group whose body is disabled on a platform does not
demonstrate coverage of that behavior on that platform.

Keep coverage gaps visible when they concern an inactive build choice,
a private helper without enabled callers, or an invalid-state diagnostic.
Do not manufacture inconsistent domains just to execute numerical operations.
A consistency checker can be tested directly when its contract defines the
rejection: keep every component a valid object, check the documented relation
between components, and restore consistency before any further operation.
For example, a valid Bit\_Row can contain a bit outside its Bit\_Matrix's
declared width.  Exercise only the matrix checker until that bit is removed.
Likewise, test a standalone status predicate without installing contradictory
assertions in a domain.  Capture expected diagnostics and restore the stream
buffer even if an exception occurs.  Use PPL\_NDEBUG when selecting expected
library diagnostics: the public header restores the client's NDEBUG after
processing the configured library headers.  Such predicate tests do not
demonstrate that ordinary domain operations can produce the rejected state.
[README.configure.md](../README.configure.md) explains how to measure coverage and distinguish these
cases from missing tests of supported behavior.

## Using a test as an example

In order to get an idea of how to use the PPL, several new users have
found it convenient to take one of these test
programs, change it a bit, and then try to compile it.  If you want to
do something similar, here is some advice that may help you get
something working and completely self-contained in a matter of
minutes:

- Replace the line

  ```
  #include "ppl_test.hh"
  ```

  with

  ```
  #include <ppl.hh>
  ```

- Erase the line reading

  ```
  set_handlers();
  ```

- Either remove the `TRY` and `CATCH` macro invocations from the program
  or substitute `TRY` with `try` and `CATCH` with something like

  ```
  catch (const std::exception& e) {
    cerr << "std::exception caught: "
         << e.what() << " (type == " << typeid(e).name() << ")"
         << endl;
    exit(1);
  }
  catch (...) {
    cerr << "unknown exception caught"
         << endl;
    exit(1);
  }
  ```

- If you want to print something make sure the expansion of the `NOISY`
  macro evaluates to true; add the line

  ```
  using namespace Parma_Polyhedra_Library::IO_Operators;
  ```

  just after the other two using directives of the program; and then
  use the PPL output facilities directly.  For instance, the effect of a
  line like

  ```
  print_constraints(ph, "*** ph ***");
  ```

  can be obtained, more or less, by replacing it with

  ```
  cout << "*** ph ***" << endl << ph.constraints() << endl;
  ```

  Similarly, a line of the form

  ```
  print_generators(ph, "*** ph ***");
  ```

  can be replaced by

  ```
  cout << "*** ph ***" << endl << ph.generators() << endl;
  ```

- Compile the program with a command like

  ```
  g++ mytest.cc -o mytest -lppl -lgmpxx -lgmp
  ```

- Run `mytest` and enjoy!

## Allocation-failure observers

The replacement C++ allocation functions in throw\_on\_allocation.hh inject a
one-shot std::bad\_alloc and record the calls they observe. Fault tests require
positive injected failures and, where inspected, a consumed countdown. Tests
may compile unchanged implementation companions into their executable so that
shared-library symbol binding does not bypass the intended injection entry.
Their normal geometry, const-context recovery and exceptional destruction
checks remain independent of the observer counters.

A shared library can bind allocation and deletion in different modules, so the
replacement outstanding counter is not a complete live-storage count. The NNC
minimization and context sweeps retain nonzero raw lifecycle deltas as compact
count/minimum/maximum diagnostics; neither a positive nor a negative delta by
itself establishes a leak or its absence. These diagnostics do not substitute
for independent heap checking, and GMP's malloc-managed storage is outside this
C++ replacement counter's scope.

---

Copyright (C) 2001-2010 Roberto Bagnara \<bagnara@cs.unipr.it\>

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
site: http://bugseng.com/products/ppl/ .
