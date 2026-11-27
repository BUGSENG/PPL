Copyright (C) 2001-2010 Roberto Bagnara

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
Output-preservation checks must use distinct sentinel values representable by
all configured coefficient types, so that setup can reach the operation whose
outputs are being checked.
When adding numerical examples, derive the expected result independently
of the implementation being tested.  Literal points, bounds, residue
classes and exact rational calculations can provide useful oracles.
Tests reproducing a repaired problem should explain its origin and retain
the input that exposed it.

The shared `rationalreference.hh` oracle evaluates halfspace projections,
relations and extrema with unbounded GMP rational arithmetic. Reference
calculations must not overflow merely because the library's configured
coefficient type is small. It observes native shapes through public interval
values or persistent records; it does not export their bounds through the
configured integer type. Native boundary fixtures use literal persistent
records so that the operation under test still performs closure or emptiness
checking. Generator references preserve points, closure points, rays and lines.

Some public inputs and outputs necessarily use the configured coefficient
width. Checked-int8 fixtures retain their fractional, oblique or strict
geometry with smaller representable parameters; wider profiles retain the
original inputs. When an operation itself requires an unrepresentable machine
modulus or constraint bound, use a valid input and check that specific range
outcome on a disposable copy. Keep successful shortcut checks and mathematical
assertions for representable cases. An overflow inside the SUT's arithmetic
must remain visible rather than being accepted by a general test suppression.

## Running the tests and reading their output

Run `make check` from the build directory to run all tests, or from a
test subdirectory to run that suite alone.  To display diagnostic output,
use `PPL_NOISY_TESTS=1 make check`; `PPL_VERY_NOISY_TESTS=1` enables the
additional diagnostics provided by some tests.

With Python 3 available, `nodiscard1.cc` is a compile-only test of ownership
diagnostics in the generated public header. It accepts retained results and
borrowed views, then requires a diagnostic for each discarded allocating
result, through both base classes and concrete overrides. Qualified calls
check every declaration. A separate probe enables the same checks through
virtual dispatch when the compiler supports those diagnostics; GCC 14 misses
them because of [GCC PR 84476](https://gcc.gnu.org/pipermail/gcc-bugs/2025-August/924787.html).
This limitation is reported without dropping the declaration checks.
A compiler that cannot enforce even ordinary `nodiscard` diagnostics reports
an explicit capability skip.

Suites using Automake's parallel test driver save each test's output in
its `.log` file.  When either noisy flag is set, that output is also
printed after the test completes.  Without the flags, the terminal shows
only the usual test results.  Tests run directly, and suites using the
serial driver, print enabled diagnostics as they run.

The temporary-cache fixture aligns its thread-local Boolean failure flags to
`unsigned` alignment. Valgrind 3.24 on i386 rejects a valid byte access at
`%gs:-1` because its segment-limit check excludes the final byte. Alignment
avoids that address while retaining Boolean flags, thread isolation and every
failure-injection assertion. When running this fixture under Memcheck, use
`--soname-synonyms=somalloc=nouserintercepts` so its replacement allocation
functions remain active.

The watchdog tests select sanitizer-compatible checks using the compiler's
AddressSanitizer and ThreadSanitizer instrumentation flags. In those builds
the deterministic watchdog fixture uses the system allocator. `watchdog2`
skips allocator calibration and pure allocation-failure cases, and both
`watchdog2` and `watchdoglifecyclespec1` retain their behavioral checks while
omitting replacement-allocation assertions. The normal suite covers all of
these allocation cases.

ThreadSanitizer can defer asynchronous signal delivery. `watchdog1` leaves
its busy-loop interruption and canceled-pending-signal checks to the normal
suite. `atomicwatchdogspec1` omits the real wall-timer ordering check while
retaining its synchronous notification and checkpoint cases. The test logs
identify these exclusions.

After a failure, save the suite's `test-suite.log` and the individual
`.log` files before rerunning: `make check` replaces them.  For example,
failures in the Powerset suite are collected in
`tests/Powerset/test-suite.log` relative to the top-level build directory.

The OCaml Zarith tests receive the coefficient policy from the configured
Makefiles in compiled, toplevel and native-plugin runs. For direct execution,
set `PPL_TEST_CHECKED_COEFFICIENTS=true` for a `checked-intN` build, or `false`
for `native-intN` and GMP builds. Checked profiles require out-of-range
conversion to throw; native profiles exercise conversions only within range.

The Prolog predicate checker rejects unexpected exceptions, including arithmetic
overflow, and its exception assertions require the requested category. Integer
transfer tests check representable values one by one on every runtime, including
XSB. With checked coefficients, values outside the configured range require
an explicit input conversion exception; they do not end the remaining checks. Bounded
Prolog output checks distinguish input rejection, coefficient storage overflow
and rejection of a result outside the runtime's integer range. Oversized-variable
checks use an explicit small ambient dimension to avoid huge allocations.
The configured checker records the coefficient policy. Unchecked native
profiles exercise representable values; deliberate coefficient range errors
are tested only when the arithmetic policy checks them.

## Demo example references

The `ppl_pips` and `ppl_lcdd` example harnesses run every selected example.
Their coefficient-specific reference tables contain either the digest of a
successful, nonempty result or `overflow` in place of the digest. An explicit
overflow reference requires exit status 1 and exactly the positive- or
negative-overflow diagnostic from the demo's checked-arithmetic handler.
Unexpected success, other errors, crash statuses and extra diagnostics fail.
Normal references continue to require successful conversion and the matching
output digest; an empty-output digest does not specify an expected failure.

The checked-coefficient tables preserve the original demo inputs, including
those with coefficients outside the admitted range, as explicit overflow
checks. Successful results use the GMP reference digests. Each assertion
configuration retains its existing example selection. The harness tests
exercise both result kinds and rejection paths, including both `ppl_lcdd`
output modes and CRLF normalization.

Native-integer builds derive their example references from the successful rows
of the assertion-enabled checked-int8 tables. This gives every native width
and assertion mode the same range-safe subset: 15 PIP examples and 66 polyhedral
conversions. The reference digests come from GMP. Checked-overflow rows and the
legacy corpus's complexity exclusions determine which examples lie outside
this subset. Generated native references are build artifacts removed by
`make mostlyclean`; every selected example still requires a successful,
nonempty result and its expected digest.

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

The Grid relation, insertion, operation and convergence controls select
smaller rational fixtures for checked-int8. Deferred conversions, assertion
dot products and widening pivot cross-products all use the configured
coefficient type. A unimodular coordinate shear retains oblique lines and
parameters while leaving room for these intermediates. Fractional phases,
distinct cosets, coprime periods and all six construction histories remain
in the Cartesian product controls. The insertion controls retain their
original scalar inputs and a fractional supporting hyperplane; membership
probes include points on that hyperplane in each profile.

The convergence test scales its complete ascending sequence to horizontal
periods from 8 down to 1/8 and vertical period 1 in checked-int8. This keeps
all six strict ascents, cache strategies and token delays. Its lattice
matrix uses periods through 2, including half-integer phases and nonzero
shears, to keep widening cross-products representable. Wider profiles use
the original sequence and lattice periods through 4. The independent
certificate-rank matrix runs in both profiles.

Since 8-bit wrapping requires the coefficient 256, checked-int8 operation
controls check the expected overflow on nonempty selected grids and the
empty/unselected shortcuts. Wider profiles retain the residue and
range-intersection oracles and the original determinant-7 fixtures.
Grid powerset wrapping tests likewise check the range exception using
representable inputs, together with empty and unselected shortcuts. The Grid
allocation controls retain all operation families and sweep allocation failures
up to the wrapping range error; an exceptional receiver is subsequently
destroyed without queries. Smaller fractional lattice periods keep their
widening fixtures within checked-int8 range.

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

## Affine contracts and numerical aliasing

The affine audit covers image and preimage in all four public forms:
single-coordinate assignment, single-coordinate generalized relation,
expression-left generalized relation, and bounded assignment. The two
generalized forms are distinct overloads. Use the domain specifications
under `doc/requirements/specifications/cpp/` for their full contracts.

| Domain | Admitted generalized relations | Precision |
|---|---|---|
| Box | Equality and all four ordered comparisons | Outward interval enclosure; exact or least results only for the cases and endpoint arithmetic specified by `box-affine-transfers.sdoc`. |
| BD_Shape | Equality and non-strict ordered comparisons | Bounded-difference enclosure, with the exact special cases specified by `bd-shape-affine-transforms.sdoc`. |
| Octagonal_Shape | Equality and non-strict ordered comparisons | Octagonal enclosure, with the exact special cases specified by `octagonal-shape-affine-transforms.sdoc`. |
| C_Polyhedron | Equality and non-strict ordered comparisons | Exact affine relational transfer over the represented rational polyhedron. |
| NNC_Polyhedron | Equality and all four ordered comparisons | Exact affine relational transfer, including strict boundaries. |
| Grid | Equality, or ordered comparisons with zero modulus | Equality uses exact affine/modular transfer. Ordered relations conservatively forget the assigned directions. Bounded transfers conservatively forget the target coordinate. |
| Pointset_Powerset | Those admitted by its base | Per-disjunct lifting inherits base precision and distributes over union. Empty collections still validate arguments. |
| Partially_Reduced_Product | Those admitted by both components | Componentwise transfer soundly encloses the image/preimage of their intersection; independent component witnesses can lose correlation. |

Disequality is unsupported by these affine interfaces. A Grid equality with
nonzero modulus denotes an integer period; either modulus sign denotes the
same period. Grid rejects an ordered relation paired with nonzero modulus,
including for a marked-empty receiver. The other domains have no modulus
argument. The individual specifications describe argument rejection and
arithmetic/resource conditions; component delegation does not imply a
transactional update if a later component rejects an operation.

The common relation uses old values on the right and new values on the
left. Coordinates absent from the homogeneous support of an expression
left-hand side retain their values; a constant left-hand side is a guard.
Preimage denotes predecessors with a permitted successor in the entry set,
including when the relation is not invertible. Bounded assignment uses both
entry expressions simultaneously. A negative denominator retains the roles
`lb_expr/denominator` and `ub_expr/denominator`; exchanging the arguments
would change the relation. Equal or shared lower/upper expression objects
are admitted.

These checks distinguish mathematical transfer, admitted approximation,
argument validation and input lifetime:

| Checklist | Regression sources |
|---|---|
| Relation admission and dimension/zero-denominator rejection on empty and nonempty receivers; base, powerset, product and representative nested compositions | `affinecontractmatrix1.cc`; `Powerset/argumentadmission1.cc`; `Grid/affineadmission1.cc` |
| DENSE/SPARSE external descriptors retain their values; a denominator may come from a still-live source expression; generalized left/right and bounded lower/upper arguments may be the same expression object | `affinecontractmatrix1.cc`; `generalizedaffineboundsspec1.cc` |
| Receiver-owned denominator entry values survive normalization, representation replacement and successive component/disjunct updates | `polyhedralaffineborrow1.cc`; `gridaffineborrow1.cc`; `Powerset/affineborrow1.cc`; `Partially_Reduced_Product/affineborrow1.cc` |
| Grid denominator/modulus borrowing, shared scalar origins, signs and periodic inverse substitution | `gridaffineborrow1.cc`; `gridoperationsspec1.cc`; `Grid/affineadmission1.cc` |
| Constant, self-dependent, singular, simultaneous and signed transfers; unchanged-coordinate frames; exactness clauses and outward/native arithmetic | `boxaffinetransfersspec1.cc`; `bdshapeaffinespec1.cc`; `octagonalshapeaffinespec1.cc`; `polyhedronaffinespec1.cc`; `gridoperationsspec1.cc`; `shapeunsignedaffinespec1.cc`; `generalizedaffineguardsspec1.cc` |
| Scalar arithmetic preserves admitted destination/source aliases, including quotient/remainder ordering; multiple outputs and source overlap obey each operation's distinctness preconditions | `rationalnumerics1.cc`; `numericprotocols1.cc`; `intervalboundaryarithmeticsspec1.cc` |
| Whole-interval operands may alias the receiver; scalar references must not borrow overwritten endpoint storage unless the particular refinement operation captures them | `intervalboundaryarithmeticsspec1.cc`; `intervalrefinementspec1.cc` |
| Expression addition/subtraction admits self operands; explicit scaled accumulation/combination requires distinct sources and multipliers outside target storage, checked by assertions | `linearexpressionalias1.cc`; `linearexpressionspec1.cc` |
| Linear-form scalar operations and descriptor coefficient/modulus/divisor updates preserve the entry values admitted by their individual contracts | `linearformscalar1.cc`; `constraintspec1.cc`; `congruencespec1.cc`; `generatorspec1.cc`; `gridgeneratorspec1.cc` |

A borrowed scalar remains usable only within its owner's lifetime and the
documented invalidation rules. It may reflect later receiver mutation; an
operation's entry-value guarantee does not extend a view's lifetime.
`Coefficient_traits::const_reference` may be a value type. A fixture that
forwards an accessor result must preserve that trait instead of returning
a reference to a temporary. For a value-returning profile the test holds
the returned value; for a reference-returning profile the receiver-owned
borrowing cases remain actual aliases.

This checklist records the supported aliases and existing no-alias
preconditions for these numerical families. Numerical-backend and interface
configuration coverage remains a separate activity; one configuration's
successful tests do not establish every native format or arithmetic policy.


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
licenses along with the PPL, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl .
