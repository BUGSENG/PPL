Copyright (C) 2001-2010 Roberto Bagnara

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

Verbatim copying and distribution of this entire article is permitted
in any medium, provided this notice is preserved.

# Parma Polyhedra Library NEWS -- history of user-visible changes

## NEWS for version 2.0 (released on November 28, 2026)

PPL 2.0 is a major update from PPL 1.2. It modernizes the implementation,
substantially strengthens requirements, specifications and verification,
and includes extensive numerical, interface, portability and performance
improvements.

### Highlights

- The library now uses C++20. Maintained production C code uses C18.

- Compliance with MISRA C++:2023 incorporating Technical Corrigendum 1 and
  MISRA C:2025 is a project goal for a future release.

- Full high-level requirements, low-level requirements and software
  specifications are provided, with traceability to implementation and
  tests. Complete requirement statements are included in source
  distributions and published as browsable documentation.

- The unit and regression test suites have been substantially expanded,
  with greatly increased statement, branch and modified
  condition/decision coverage (MC/DC). Testing includes independent
  mathematical oracles, failure injection, exceptional conditions,
  interruption and recovery.

- The PPL is now distributed under the GNU Affero General Public License,
  version 3 only (AGPLv3-only). Documentation and independently licensed
  third-party material retain their respective copying terms.

- Optional thread-safe builds provide thread-specific library state,
  with documented initialization, sharing and synchronization contracts.
  The C and Java interfaces support independent deterministic computation
  budgets for initialized threads.

### New polyhedral operations

- The C++ operation `Polyhedron::envelope_assign(const Polyhedron&)`
  computes an enclosing approximation from the operands' entry constraint
  descriptions. It retains exactly the candidate inequalities satisfied
  by both operands, splitting each equality into its two inequalities.
  It applies to dimension- and topology-compatible closed or NNC
  polyhedra. Precision can depend on redundant rows and the descriptions
  materialized at entry; candidate descriptions are not forcibly minimized.

- The C++ operation `Polyhedron::weak_join_assign(const Polyhedron&)`
  computes tight enclosing bounds along the nonzero directions of the
  operands' entry constraint descriptions, with equalities contributing
  both directions. It omits directions unbounded below on either operand.
  For NNC polyhedra, a finite limiting bound is strict exactly when neither
  operand attains the infimum over their union. For the same entry
  descriptions, the result contains the polyhedral hull and is contained
  in the envelope. Precision can depend on redundant directions and the
  descriptions materialized at entry.

  Both operations preserve ambient dimension and topology. Empty operands
  are neutral, self-application preserves the represented value, and a
  distinct source retains its represented value. Incompatible operands raise
  `std::invalid_argument`. These operations are enclosing approximations;
  they do not guarantee an exact polyhedral hull or convergence of an
  iteration. See the user manual for their coefficient, resource and
  exception contracts.

- The C++ operation `Polyhedron::minkowski_sum_assign(const Polyhedron&)`
  computes the exact Minkowski sum of dimension- and topology-compatible
  operands. It preserves excluded NNC boundaries, permits self-aliasing and
  treats the empty set as absorbing. Intermediate arithmetic must meet the
  configured coefficient conditions.

- The C++ overload `Polyhedron::time_elapse_assign(const Generator_System&)`
  uses the rate polyhedron described by the supplied generators without
  constructing that polyhedron. Nonempty rates require an included point;
  closed receivers reject user-visible closure points. Empty rates give an
  empty result, while a singleton zero rate leaves the represented set
  unchanged. Independent input systems are preserved. A borrowed generator
  view of the receiver is read before receiver updates and is then subject
  to the usual invalidation rules.

- The C++ operation
  `C_Polyhedron::HPW01_extrapolation_assign(const C_Polyhedron&)`
  retains the affine equalities of the operands' closed hull and exactly
  those facet inequalities whose boundaries meet the entry receiver.
  The result contains both operands. Empty operands are neutral and
  self-extrapolation preserves the represented set. The operation does
  not guarantee convergence of an iteration.

- The C++ operation
  `C_Polyhedron::HH95_extrapolation_assign(const C_Polyhedron&)`
  extends the operands' closed hull along directions from old hull
  vertices to adjacent new hull vertices, with vertices classified
  modulo the hull's lineality. Empty operands are neutral and
  self-extrapolation preserves the represented set. The operation does
  not guarantee convergence; neither HH95 nor HPW01 universally
  dominates the other in precision. Both operations require compatible
  ambient dimensions.

- The C++ operation
  `C_Polyhedron::refine_with_chvatal_cuts(dimension_type max_pair_tests)`
  tightens the integer-point approximation and then examines at most the
  requested number of distinct inequality pairs for additional half-pair
  cuts. It preserves all entry points integral in every coordinate and
  introduces no point outside the entry polyhedron. The pair budget
  bounds pair examination rather than normalization time; a zero budget
  performs only the initial tightening. Cuts are applied in one pass,
  and the budgeted result can depend on minimized-constraint order.
  The operation does not promise an exact integer hull.

- The C++ overload
  `Polyhedron::contains_integer_point(const Variables_Set&) const`
  tests whether a polyhedron contains a point integral on the selected
  coordinates, leaving other coordinates real. It respects excluded NNC
  boundaries. An empty selection tests nonemptiness; selecting every
  coordinate gives the existing all-coordinate integer-point query.

### Mixed-integer constraints, exact feasibility and optimization

- `MIP_Problem` accepts strict inequalities in construction and insertion
  when every coordinate with a nonzero coefficient is declared integer.
  Unused continuous coordinates do not prevent admission. Admitted strict
  rows are stored in equivalent closed form and can be used for ordinary
  exact feasibility checking and optimization. Strict rows involving
  continuous coordinates remain invalid for this class.

- The C++ free function
  `is_mixed_integer_satisfiable(const Constraint_System&, const Variables_Set&)`
  tests exact feasibility with selected integer coordinates, including
  strict inequalities involving continuous coordinates. It preserves the
  input system and selection, and retains the meaning of excluded
  boundaries. Integer-supported strict rows are closed exactly; other
  strict rows share one additional continuous slack coordinate whose
  positive exact optimum decides feasibility, without a floating-point
  epsilon. Invalid selected indexes raise `std::invalid_argument`;
  exceeding MIP dimension capacity, including a needed slack coordinate,
  raises `std::length_error`.

- The overload
  `is_mixed_integer_satisfiable(const Constraint_System&, const Variables_Set&, Generator&)`
  also returns a feasible `POINT` satisfying the original strict boundaries
  and designated integrality restrictions. A false result preserves the
  supplied witness, and both input descriptors are preserved.

- The C++ free function `optimize_mixed_integer()` optimizes an affine
  objective over systems with strict inequalities and selected integer
  coordinates, including strict rows involving continuous coordinates.
  `Mixed_Integer_Optimization_Status` distinguishes `INFEASIBLE`, `UNBOUNDED`,
  `ATTAINED` and `UNATTAINED`. A finite result supplies the exact rational
  bound and either an optimizing `POINT` or a limiting `CLOSURE_POINT` in
  the closure of a nonempty feasible fiber at its returned integer
  coordinates. Infeasible and unbounded results preserve all output
  arguments. The operation uses exact arithmetic without a floating-point
  epsilon. See the user manual for auxiliary-dimension capacity,
  coefficient-range and exceptional-completion conditions.

- Mixed-integer feasibility and optimization first check equalities whose
  nonzero variable coefficients all belong to declared integer coordinates.
  If their greatest common divisor does not divide the constant, the
  equality proves infeasibility before branch-and-bound. An unbounded real
  relaxation can still lead to an indefinite integer search. Use a
  deterministic weight limit or supported cancellation to interrupt the
  search at a solver checkpoint. An interrupted `MIP_Problem` query
  discards the solver cache, so the problem can be queried again.

### Compatibility and migration from PPL 1.2

#### Toolchains and dependencies

- Building the PPL requires C++20 and C18 compilers.

- GMP version 6.3.0 or later is required, with its C++ interface enabled.
  GMP, the PPL and C++ clients must use compatible C++ ABIs and runtime
  libraries.

- Applications using machine floating-point abstractions must preserve
  directed rounding and gradual underflow. Use `-ffp-model=strict` with
  Clang where supported, or the equivalent settings for your toolchain.
  See `README.configure.md` for compiler-specific guidance.

- The OCaml interface now requires Zarith instead of MLGMP and MPFR.
  See the OCaml migration notes below.

- The Java interface requires JDK 8 or later, including JNI development
  headers and `javac -h`. The obsolete `javah` tool is no longer used.

- The SICStus interface requires SICStus 4.10.1 or later. The XSB
  interface requires XSB 5.0.0 or later.

- Alpha-specific platform support and obsolete Intel Classic and Comeau
  compiler support have been removed. Configuration supports modern
  toolchains meeting the language and floating-point requirements.

#### Binary compatibility

The library ABI versions have changed:

| Library | PPL 1.2 Libtool version-info | PPL 2.0 Libtool version-info |
| --- | --- | --- |
| `libppl` | `14:0:0` | `15:0:0` |
| `libppl_c` | `4:0:0` | `6:0:0` |

Rebuild dependent applications and language bindings. PPL 2.0 is not a
drop-in binary replacement for PPL 1.2.
If both releases are installed, put the selected PPL's header and library
search paths before paths to other installations.

#### C++ interface

- Replace public `Recycle_Input` calls with rvalue overloads where input
  ownership is transferred. For example, replace
  `C_Polyhedron(cs, Recycle_Input())` with `C_Polyhedron(std::move(cs))`.
  Pass an lvalue when you want to preserve the input.

- Dividing an equality constraint by a positive coefficient now creates
  a congruence with that modulus. `(A - B == 0) / 6` expresses
  `A - B = 0 (mod 6)`. In PPL 1.2 the same expression kept the equality.
  Keep `A - B == 0` for an equality constraint.

- Custom policies using the removed `const_bool_nodef` and
  `const_int_nodef` macros can declare equivalent `static constexpr`
  boolean and integer members directly.

- `Octagonal_Shape<T>::max_space_dimension()` now reports the limit of
  the underlying matrix storage. On 64-bit systems it is much larger
  than in PPL 1.2 (for `mpz_class` coefficients on 64-bit macOS,
  536870911 instead of 32767), and constructors given a larger space
  dimension throw `std::length_error`. `BD_Shape<T>::max_space_dimension()`
  also changed. Do not hard-code these limits.

- Member functions returning borrowed references or views now require
  lvalue receivers where necessary to prevent references into destroyed
  temporaries. Retain the owning object before obtaining such a view.

- The unused `c_streambuf::cb_flush` virtual callback has been removed.
  Stream synchronization continues to invoke `cb_sync`. Subclasses
  declaring a `cb_flush` override must remove it or move the intended
  synchronization work to `cb_sync`.

- The dormant `Ask_Tell`, `Pointset_Ask_Tell`, `Affine_Space` and
  `Any_Pointset` implementations have been removed, together with the
  Python 2 interface experiment and associated unused code.

- The associated `Determinate::has_nontrivial_weakening()` and
  `Determinate::weakening_assign()` members have been removed.

#### C interface ownership

The C interface now distinguishes borrowed views from independently owned
results explicitly.

Polyhedron constraint/generator getters and Grid
congruence/grid-generator getters retain their names and return borrowed
views. Their ownership, lifetime and invalidation conditions are
documented.

Functions returning computed systems by value have been replaced by
constructors. This affects Polyhedron congruences, Grid constraints,
and Box, BD_Shape and Octagonal_Shape constraints and congruences.

For example:

```c
ppl_Rational_Box_get_constraints(box, &cs);
```

becomes:

```c
ppl_new_Constraint_System_from_Rational_Box(&cs, box);
```

Use a non-const output handle. After successful construction, the caller
owns the independent result and must eventually release it with:

```c
ppl_delete_Constraint_System(cs);
```

Minimized forms use the constructor suffix `_minimized`.
Congruence-system constructors follow the same ownership rule and use
`ppl_delete_Congruence_System`.

These changes fix getters that returned addresses of destroyed temporary
systems. Partition functions likewise return independently owned results;
successful calls transfer both results to the caller, and failed calls
leave output parameters unchanged.

#### Borrowed powerset views

In Java, OCaml and Prolog, a disjunct obtained from a powerset is a read-only
borrowed view. Construct an independently owned copy before modifying the
disjunct, then update the powerset through its own operations.

Operations that change or may normalize a powerset invalidate existing
iterators and disjunct views, subject to their documented preservation and
refresh guarantees. This can include queries, comparisons,
conversions and string output, even when the represented set is unchanged
or the operation fails. Obtain fresh views after an invalidating operation;
access through an invalidated view raises the binding's invalid-argument
exception. Single-disjunct removal refreshes its supplied iterator; other
iterators and all old disjunct views remain invalid. Aliasing a handle or
copying an iterator retains the same owner association and does not create
an independent disjunct.

#### OCaml interface

- Coefficients now have Zarith's `Z.t` type instead of `Gmp.Z.t`.
  Rebuild clients and replace MLGMP operations with their Zarith
  equivalents.

- Remove `open Gmp`. There is no implicit conversion from existing
  `Gmp.Z.t` values.

- The `--with-zarith=DIR` configuration option replaces the former
  MLGMP/MPFR configuration options.

- The installed Findlib package is named `ppl`. Shared builds support
  loading into an ordinary OCaml runtime and provide native Dynlink
  plugins where supported. Static/custom-runtime linking remains
  available.

- PIP root and child handles retain their owning problem through garbage
  collection. Problem updates invalidate existing tree handles, including
  descendants; swap invalidates handles for both problems. A no-op or failed
  update may invalidate them. Subsequent tree operations raise
  `Invalid_argument`; obtain a fresh solution handle after an update.

- Powerset iterators and disjunct views also retain their owner through
  garbage collection, with the read-only and invalidation rules above.

See `interfaces/OCaml/README.ocaml.md` for migration, linking and loading
instructions.

#### Java interface

- Powerset `drop_disjunct` now returns the supplied iterator, advanced to
  the following disjunct or the end iterator. Existing statement-style
  source calls remain valid, but clients must be recompiled because the
  JVM method descriptor has changed.

- Signal-based `set_timeout` and `reset_timeout` are unsupported and
  throw `Logic_Error_Exception`. Use deterministic timeouts for supported
  computation interruption.

- PIP solution-tree handles, including child and typed views, retain their
  owning problem. Problem updates and explicit `PIP_Problem.free()` invalidate
  existing handles; subsequent tree operations raise
  `Invalid_Argument_Exception`. Reacquire the root and traverse it again
  after an invalidating operation.

- Explicit release and object finalization are idempotent for `PIP_Problem`,
  `MIP_Problem` and `Partial_Function`. Operations requiring a released native
  object reject its handle. Library initialization and finalization retain
  their separate lifecycle requirements.

See `interfaces/Java/README.java.md` for ownership and release guidance.

#### Prolog interface

- Numerical-domain, MIP problem, powerset-iterator and PIP handles are checked
  for their type, owner and validity. Powerset disjuncts are read-only borrowed views.
  Iterator objects are owned separately and must be explicitly deleted,
  including after their powerset has changed or been deleted.

- MIP problem handles remain valid through clear, swap and ordinary updates
  until explicit deletion or interface finalization. Copies are independently
  owned, and malformed, unknown, deleted or wrong-type handles raise
  `ppl_invalid_argument` before native access.

- PIP problem mutations invalidate existing root, descendant and bottom
  tree handles; swap invalidates both problems. A no-op or failed native
  update may invalidate them. Obtain a fresh solution root after an update.
  Repeated queries on an unchanged solved problem preserve existing handles.

- Backtracking and Prolog term collection do not release owned native
  objects. Delete numerical domains, MIP problems, iterator objects and PIP
  problems when finished, or release them through interface finalization.
  Reinitialization does not revive their old handles. Repeated deletion of a numerical-domain,
  MIP problem, iterator or PIP problem handle raises `ppl_invalid_argument`;
  repeated `ppl_finalize/0` calls remain harmless.

The Prolog interface manual describes the complete handle and solution-tree
invalidation contracts.

YAP support depends on the runtime build. See
`interfaces/Prolog/YAP/README.yap.md` for the YAP 8.0.2 setup and
instructions for checking the installed interface with your runtime.

#### Selective language interfaces

The available box aliases and their endpoint policies are documented in
`README.interfaced-boxes.md`. Integer endpoint storage does not give these
real-valued interval domains machine-integer wrapping semantics.

Generated bindings now handle restricted domain selections consistently.
Operations requiring additional domain interfaces are provided only when
their dependencies are satisfied.

In particular, Prolog operations returning spaces of ranking or
quasi-ranking functions require the Polyhedron interface. Termination
tests and operations returning individual ranking functions remain
available without that interface where supported.

### Numerical correctness and precision

- Numeric text conversion checks extreme scales against the destination
  and coefficient backend before expanding them. ASCII snapshot loaders
  reject invalid dimensions, counts and inconsistent stored state more
  reliably. Use `ascii_load` with trusted dumps from compatible builds.

- Repaired NNC polyhedron widening convergence by reconciling epsilon
  representations before constraint selection. The compatibility
  arguments for H79/BHRZ03 widenings and convergence certificates are
  documented in the user's manual. For NNC operands, H79 constraint
  selection (also used by BHRZ03) now works on canonical epsilon
  representations determined by the pointsets, so the result no longer
  depends on cached representations. Strict inequalities of the result
  can be supporting half-spaces that do not appear in either operand's
  description, and results can differ from those of PPL 1.2.

- Improved bounded-difference and octagonal affine images and preimages,
  retaining representable bounds and necessary guards across updates.

- Implemented direct bounded-difference H79 widening and limited
  extrapolation using exact graph reasoning and optimization. Limiting
  constraints are intersected before outward conversion, preserving
  their combined effect and the documented token decisions.

- Added convergence-certificate support for CC76 box widening, accounting
  for stopping points, endpoint openness and finite carrier limits.
  Corresponding Rational_Box powerset widening is exposed through the
  C, Java, OCaml and Prolog interfaces.

- Corrected interval and box operations involving emptiness caches,
  open or fractional bounds, complement components, integer-point
  refinement and congruence relations.

- Corrected Grid extraction, affine transformations, wrapping, widening,
  normalization and cached representations. Canonical residues,
  denominators and fractional periods are handled more consistently.
  Exact working arithmetic avoids unnecessary intermediate-range
  restrictions in normalization, conversion and elimination, including
  non-pivot row combinations and modular constants. Stored homogeneous
  coefficients and generator coordinates must still fit the selected
  coefficient profile.

- Reduced avoidable intermediate-overflow failures with bounded coefficient
  profiles. Scalar-product sums and PIP comparison products are evaluated
  exactly. Polyhedron conversion combinations and rational PIP pivot rows
  are normalized exactly before their reduced coefficients are stored.
  Final stored coefficients must still fit the selected profile.

- Corrected MIP and PIP state handling during incremental use and
  serialization. Improved validation of loaded solver representations
  and handling of exceptional inputs.

- After constraints are appended to a PIP problem with a retained feasible
  solution tree, the next solve rebuilds the result from the updated model.
  Earlier versions attempted to extend the previous tree after an append.
  Repeated queries on the unchanged model can reuse the current result.

- PIP solving uses cutting planes for integral solutions and for integer
  feasibility of parameter contexts. With an unbounded context or feasible
  region, even a small problem can take a very long time or not terminate,
  as in earlier versions. Use a deterministic weight limit or supported
  cancellation to interrupt the search at a solver checkpoint.

- Corrected floating-point simplex pricing and made its comparisons
  reliable for large coefficients.

- Corrected affine ranking-function synthesis for empty transitions,
  including complete coefficient spaces for vacuous obligations. Paired
  analysis checks the aligned transition for emptiness before relaxing
  strict inequalities. Paired PR analysis uses the entire transition to
  establish both a lower bound and uniform decrease.

- For rounded octagons, containment and equality use exact rational bounds
  when the native comparison cannot establish containment. CC76 narrowing
  preserves the inclusion guarantees even when a previous finite bound is
  implicit in the current octagon.

- Corrected checked arithmetic involving NaNs, incompatible infinities,
  native integer limits and directed rounding. GMP integer division
  preserves strict result relations when the destination aliases an
  operand.

- Improved numerical text-input handling, including exponent-error
  propagation and end-of-input behavior. Serialized dimensions and
  status information are checked more thoroughly.

### Efficiency

- With GMP or 64-bit coefficients, affine transfers in signed 8- and
  16-bit bounded-difference shapes and octagons use wider integer
  arithmetic when the overflow check permits it. Transfers that exceed
  its safe range use rational arithmetic.

- Reduced temporary systems, coefficient copying, repeated normalization
  and allocation across polyhedra, grids and numerical shapes.

- Implemented direct bounded-difference and octagonal time-elapse
  operations and more efficient set-difference operations.

- Improved sparse Gaussian elimination, generator distances, frequency
  queries and coordinate transformations, including identity mappings.

- Improved exact simplex pricing, MIP candidate collection, branching
  scores and integrality scans. Split-variable columns are compacted in
  batches while preserving basis mappings.

- Reused row storage, saturation storage and optimization state where
  applicable, and avoided unnecessary reconstruction of completed
  results.

- Avoided copied intersections for trivial polyhedron disjointness
  queries, reduced coefficient reconstruction during dimension expansion,
  and grouped equal saturation sets before independence checks.

- Avoided redundant stored rows in grid and polyhedron joins of an object
  with itself or with a copy that has a matching current representation.

### Runtime and language bindings

- Java and OCaml convert linear expression trees without recursion
  proportional to nesting depth. Built-in Java expression nodes also copy
  operands and clone their trees iteratively.

- Strengthened thread initialization and finalization, timeout cleanup
  and interruption-state handling. `README.thread-safe.md` documents
  worker lifetimes, shared-object synchronization and binding restrictions,
  with a public-header example also checked as an installed client.

- Deterministic timeout budgets in thread-safe C and Java builds belong
  to the calling initialized thread. Resetting one budget preserves
  unrelated interruption requests.

- Native signal-based watchdogs retain their documented signal-ownership
  and platform restrictions.

- Repaired C interface ownership, output validation and conversion
  handling, including the declared constructor
  `ppl_new_Linear_Expression_from_Grid_Generator`.

- Corrected Java native conversions, large variable identifiers,
  exception propagation and PIP finalizer resolution.

- Corrected OCaml Boolean results, parameter-free PIP construction and
  timeout/reset handling. OCaml exception translation now releases native
  temporaries and restores the runtime's local-root chain before raising.

- Repaired Prolog module discovery, compilation, installation and loading
  across supported runtimes. GNU Prolog builds respect the runtime's
  foreign-code register requirements and selected GMP installation.

- Corrected Prolog partition-result ownership and unification failure
  cleanup, coefficient-bound queries and generated declarations.

### Command-line tools and optional comparisons

- `ppl_lcdd` checks CPU and memory limit support independently and reports
  unavailable limits before reading input. A CPU timeout on a supported
  platform returns exit status 124.

- `ppl_lpsol` correctly includes fractional objective constants when
  importing objectives. LP reference checking preserves the ordinary
  input interpretation and verifies primal and dual certificates using
  exact arithmetic.

- Repaired LP comparison handling in worker builds, preserving solver
  rounding state and keeping per-input results separate. Quiet output,
  append mode and test-driver exit-status handling have been corrected.

- `ppl_pips` validates dimensions, rows and parameter contexts more
  thoroughly and rejects malformed or unsupported input explicitly.

- `ppl_pips` implements CPU limits on supported platforms and reports
  limit exhaustion with exit status 124.

- Optional ISL-based checking for `ppl_pips` verifies symbolic reference
  answers and PPL results against the full integer lexicographic minimum,
  including feasibility domains. Enable it with `--with-isl`.

- An explicitly built native PIP comparison adapter compares ordinary
  nonnegative integer lexicographic PIP problems using PPL and optional
  PipLib and ISL backends. It records construction, solving, first complete
  result serialization and destruction separately. The website's native
  PIP comparison reports these four phases together, excluding program
  startup and input parsing. Constraint/generator conversion timings use
  whole-process CPU time. The adapter adds no ordinary build dependency
  and installs or downloads nothing. See
  [devtools/pip-benchmarks/README.md](devtools/pip-benchmarks/README.md)
  for build, input, validation and timing details.

- Optional GMP PolyLib and standalone Polka comparison programs are
  available for development and conversion comparisons. They are
  disabled by default and add no dependency to the PPL library or its
  installed applications.

### Build, installation and documentation

- Installed `pkg-config` modules `ppl` and `ppl_c` provide C++ and C
  application flags. These modules refer to `ppl_private` for internal
  link dependencies, selected by `pkg-config --static`.

- `ppl-config` handles configured dependency paths, directory overrides,
  relocation tokens and shell quoting more reliably.

- Expanded installed-client checks exercise selected bindings and staged
  installations. Cross-compilation, nonstandard prefixes and platform
  compiler/linker handling have been improved.

- Custom build rules respect Automake's silent-mode selection.

- Configure with `--enable-thread-safe` for thread-specific library state.
  Optional build settings include `--with-polylib` and `--with-polka` for
  comparisons in `ppl_lcdd`, `--with-ocaml-libdir` for the OCaml package
  installation directory, `--with-strictdoc` for the requirements exporter,
  and `--enable-portability-compile-evidence` for compiler capability checks.

- Manual generation and automatic installation are controlled separately.
  `--disable-documentation` suppresses regeneration;
  `--disable-install-manuals` suppresses automatic manual installation.
  Text licenses and notices remain installed.

- Regenerating manuals requires Doxygen 1.18.0 or later. Installing
  prebuilt manuals does not require Doxygen.

- StrictDoc 0.30.3 or later provides browsable requirements export.
  All requirement and specification sources are distributed regardless
  of local StrictDoc availability.

- Documentation archives normalize member order and metadata and omit
  gzip filenames and timestamps. `SOURCE_DATE_EPOCH` controls reproducible
  dates. Creating documentation archives requires GNU tar, selected as
  `DOC_TAR`.

- Improved generated HTML navigation and local file/fragment checking.
  Configured developer references include their selected generated
  implementations.

- Maintained READMEs and companion documents now use Markdown and `.md`
  filenames. Update packaging and scripts referring to their former
  names.

- Removed obsolete in-tree Debian and Fedora packaging recipes.
  `README.packaging.md` describes upstream packaging behavior; package
  recipes remain in their distributions' canonical repositories.

- Updated project credits and bug-reporting guidance. Public defect
  reports and documentation problems are directed to GitHub Issues.

### Verification

- Added extensive independent mathematical models, exact expected
  results and regression cases across numerical domains and bindings.

- Expanded checks of allocation failures, overflow, invalid inputs,
  borrowed-object lifetimes, serialization, interruption and recovery.

- Restored dormant tests and strengthened checks that previously only
  printed results or failed to propagate solver and command failures.

- Added optional LLVM branch and MC/DC instrumentation and reports through
  `--enable-mcdc-coverage`. Coverage guidance distinguishes build
  configurations, concrete template instantiations and the different
  coverage measures.

- Broadened testing across bounded and unbounded coefficients, supported
  native floating-point formats, dense and sparse representations,
  assertions-enabled and assertions-disabled builds, and thread-safe
  configurations.

- Added independent rational-oracle checks across the admitted box aliases
  and explicit checks of their endpoint-policy selection.

- Added a separate maintainer driver for reproducible restricted numerical
  profiles. It checks unavailable inexact-status observation and disabled
  floating-point support in coherent builds, requiring every selected test
  to run and pass. These checks complement ordinary `make check`; see
  `README.configure.md`.

### Optional GMP relocation extension

PPL supports an optional consuming integer relocation extension for GMP.
It makes coefficient object-lifetime and ownership transfers explicit
without copying integer limbs.

A patch for GMP 6.3.0 is supplied under GMP's licensing terms. Stock GMP
remains supported. Configuration reports the potential C++ object-lifetime
portability risk when the extension is absent.

See `README.gmp-relocation.md` for the rationale, patch instructions and
requirements for consistent headers and libraries.

## NEWS for version 1.2  (released on February 11, 2016)

### New and Changed Features

- Improved the efficiency of the conversion procedure for polyhedra
  by adding a quick adjacency check.

- In the Java language interface, throw an exception when trying
  to build a disequality Constraint.

### Bugfixes

- Fixed a bug in the implementation of methods
    Pointset\_Powerset\<PSET\>::relation\_with(const Constraint&) const;
  and
    Pointset\_Powerset\<PSET\>::relation\_with(const Congruence&) const;
  whereby the computed result for relations strictly\_intersects()
  and saturates() could have been wrong.

- Fixed a bug in the implementation of dense rows.

- Portability improved.

## NEWS for version 1.1  (released on October 28, 2013)

### New and Changed Features

- Added a new operator on polyhedra: the positive time elapse.

- In the Java language interface:

- The constraint/generator/... system classes now extend the ArrayList
  generic container (rather than Vector);

- Variable objects are now built from a long (rather than int) value,
  thereby matching the type used elsewhere for space dimensions;

- added new static method to Variable class
      void setStringifier(Variable\_Stringifier)
  where Variable\_Stringifier is an interface allowing for
  customization of the output routine for variable's names
  (see example in interfaces/Java/tests/Variable\_Output\_test1.java);

- added value NOT\_EQUAL to enumeration Relation\_Symbol.

### Bugfixes

- Portability improved.

- Fixed a precision regression in Polyhedron method
    void drop\_some\_non\_integer\_points(const Variables\_Set&,
                                      Complexity\_Class);

- In the Java language interface, fixed a C++/Java conversion error
  whereby the construction of a valid Variable object in JNI code
  was leading to an exception being thrown. The bug has only been
  observed on 32-bit builds.

- In the Java interface, fixed declaration of methods
    void drop\_some\_non\_integer\_points(...);
  so as to accept a Complexity\_Class enum value.

- Fixed an issue in method MIP\_Problem::OK() whereby the method
  was trying to enforce a non-invariant condition.

## NEWS for version 1.0  (released on June 28, 2012)

### New and Changed Features

- Significant improvements have been obtained in both time and space
  resource usage by the definition of data structures and algorithms
  for the case of "sparse rows", i.e., sequences of coefficients
  where most of the values are zero.

- The library fully supports two different representations for rows:
  the "dense" representation is an array-like representation tailored
  to sequences having most of their coefficients different from zero;
  the "sparse" representation saves memory space (as well as CPU
  cycles) when most of the coefficients in the sequence are zero.

- A generic interface allows for a seamless interaction between the
  dense and the sparse row representation. Most library entities
  (linear expressions, constraints, generators, congruences, and
  their systems) can be built using either representation, specified
  as a constructor's argument.

- As a by-product of this sparse/dense refactoring work, efficiency
  improvements have been obtained even for those computations that
  are still based on the dense row representation.

- Reasonable default values for the row representation are provided
  for each library entity, automatically leading to significant
  memory space savings even in old client/library code, e.g., when
  dealing with constraint systems describing weakly relational
  abstractions such as boxes and octagonal shapes.

- If desired, these default values can be customized to user's needs
  by changing just a few lines of library code.  For instance, the
  constraint systems stored inside C\_Polyhedron and NNC\_Polyhedron
  objects can be made to use the sparse representation by just
  changing the following line in Polyhedron.defs.hh:

  ```
  static const Representation default_con_sys_repr = DENSE;
  ```

  to become

  ```
  static const Representation default_con_sys_repr = SPARSE;
  ```

### Bugfixes

- Fixed a bug affecting methods

  ```
  bool BD_Shape<T>::contains(const BD_Shape& y) const;
  bool Octagonal_Shape<T>::contains(const Octagonal_Shape& y) const;
  ```

  whereby the wrong result was obtained when \*this is an empty
  weakly-relational shape and y is not empty.

- Fixed a bug affecting the PIP solver whereby a wrong result could have
  been obtained if the input constraint system contained multiple linear
  equality constraints.

## NEWS for version 0.12.1  (released on April 16, 2012)

### New and Changed Features

- In the C, Java, OCaml and Prolog interfaces, modified the signature
  of the function/method/predicate for setting the deterministic timeout
  threshold. The new interfaces take two input values, named `unscaled`
  and `scale`, that are used to compute the threshold value as
  `unscaled * 2^scale`.

- Added new Box\<ITV\> methods

  ```
  bool has_upper_bound(Variable var,
                       Coefficient& n, Coefficient& d, bool& closed) const;
  bool has_lower_bound(Variable var,
                       Coefficient& n, Coefficient& d, bool& closed) const;
  ```

  to query a non-empty box for the existence and value of its upper/lower
  bound on variable `var`. The methods have been also added to all the
  available language interfaces.

- Two BibTeX databases of papers related to the Parma Polyhedra Library
  have been added to the distribution (in the `doc` directory).

### Bugfixes

- Restored the support for deterministic timeouts in the PIP solver
  (it was removed by accident in PPL 0.12).

- Minor documentation fixes.

- Portability improved.

## NEWS for version 0.12  (released on February 27, 2012)

### New and Changed Features

- New configure options `--with-gmp=DIR`, `--with-gmp-include=DIR` and
  `--with-gmp-lib=DIR` supersede the (now removed) option
  `--with-gmp-prefix`.  (The old option never really worked; hopefully
  this is the last change in this area.)

- New configuration option `--disable-documentation`.  When specified
  no new documentation is built: only the documentation already present
  in the source tree is installed upon `make install`.

- The resolution process for PIP\_Problem now better exploits the
  integrality of parameters to simplify the newly generated tautological
  constraints, the splitting constraints of decision nodes, and the
  expressions defining artificial parameters.

- The implementations of the MIP and PIP solvers are based on a new
  data structure leading to significant space and time savings when
  the tableau matrix is sparse; the benchmarks of the ppl\_lpsol demo
  show an improvement on the average case, that grows when the toughest
  tests in the benchmark suite are considered.

- When the `--check` option is used, the input data for demo ppl\_lpsol
  is perturbed the same way as GLPK does, thereby allowing for a
  meaningful comparison of the results obtained.

- The input routine for PPL numeric datatypes has been extended to
  accept the ISO9899 (C99) hexadecimal floating constant syntax.

- The Parma Watchdog Library has been merged into the
  Parma Polyhedra Library.

### Bugfixes

- Corrected a precision bug in methods

  ```
  Box<ITV>::upper_bound_assign(const Box&)
  Box<ITV>::upper_bound_assign_if_exact(const Box&)
  ```

  whereby, provided any argument is an empty box and under other rather
  specific conditions, the computed result was correct but unnecessarily
  imprecise.

- Corrected a bug in method

  ```
  Grid::relation_with(const Constraint&) const
  ```

  whereby, under specific conditions, the method was creating invalid
  Grid\_Generator objects and providing an incorrect result.

## NEWS for version 0.11.2  (released on February 27, 2011)

### Bugfixes

- Fixed the semantics of the `--disable-fpmath` configure option
  (which is equivalent to `--enable-fpmath=no`).  It now disables all
  floating point computations and, consequently, all numerical
  abstractions based on floating point numbers.

- The PPL no longer overwrites the SIGILL signal handler.

- Minor documentation fixes.

- Portability improved.

## NEWS for version 0.11.1  (released on February 20, 2011)

### Bugfixes

- Corrected a problem in the simplification of PIP\_Problem solution trees
  whereby, under specific conditions, the node merging process produced
  decision nodes that did not satisfy their class invariant.

- Corrected a precision bug in method

  ```
  Octagonal_Shape<T>::affine_image()
  ```

  whereby in the case of an invertible affine transformation implementing
  a variable sign symmetry (and optional translation), the computed result
  was correct but unnecessarily imprecise.

- Corrected a problem in the input method for checked integers whereby,
  under specific conditions, the input stream state bits were not updated.
  The bug was only affecting builds using checked integer coefficients.

- Corrected a bug in the OCaml interface, which was affecting functions

  ```
  ppl_Pointset_Powerset_<INSTANCE>_get_disjunct.
  ```

- Corrected a couple of resource (re-)allocation problems that, under
  specific conditions, could affect the correctness of Grid constructor

  ```
  Grid::Grid(const Box<Interval>& box)
  ```

  and NNC\_Polyhedron method

  ```
  Polyhedron::generalized_affine_image().
  ```

- Corrected an efficiency bug in the C language interface function

  ```
  ppl_Linear_Expression_add_to_coefficient().
  ```

- Corrected an efficiency bug in method

  ```
  MIP_Problem::compute_generator().
  ```

- Corrected a bug affecting the input routine of ppl\_lpsol, whereby
  the inhomogeneous term of the objective function was disregarded.

- Corrected a bug affecting methods

  ```
  Box::CC76_widening_assign(const T&, Iterator, Iterator)
  Interval::CC76_widening_assign(const From&, Iterator, Iterator)
  ```

  whereby a lower bound would not be computed correctly when the two
  iterators specify an empty list of stop points.

- Fixed a bug affecting

  ```
  Interval::Interval(const char* s)
  ```

  whereby a wrong interval would be constructed if `s` denotes a number
  that can only be represented as an infinity.

- Fixed a bug whereby the argument of all the methods

  ```
  unconstrain(Variable var)
  ```

  was not checked correctly for space dimension compatibility.

- Portability improved.

## NEWS for version 0.11  (released on August 2, 2010)

### New and Changed Features

- New class PIP\_Problem provides a Parametric Integer Programming
  (PIP) problem solver (mainly based on P. Feautrier's
  specification).  The implementation combines a parametric dual
  simplex algorithm using exact arithmetic with Gomory's cut
  generation.

- New "deterministic" timeout computation facilities: it is now
  possible to set computational bounds (on the library calls taking
  exponential time) that do not depend on the actual elapsed time and
  hence are independent from the actual computation environment (CPU,
  operating system, etc.).

- New support for termination analysis via the automatic synthesis of
  linear ranking functions.  Given a sound approximation of a loop,
  the PPL provides methods to decide whether that approximation
  admits a linear ranking function (possibly obtaining one as a
  witness for termination) and to compute the space of all such
  functions.  In addition, methods are provided to obtain the space
  of all linear quasi-ranking functions, for use in conditional
  termination analysis.

- New support for approximating computations involving (bounded)
  machine integers.  A general wrapping operator is provided that is
  parametric with respect to the set of space dimensions (variables)
  to be wrapped, the width, representation and overflow behavior of
  all these variables.  An optional constraint system can, when
  given, improve the precision.

- All the PPL semantic objects provide new methods

  ```
  void drop_some_non_integer_points(Complexity_Class)
  void drop_some_non_integer_points(const Variables_Set&,
                                    Complexity_Class)
  ```

  which possibly tighten the object by dropping some points with
  non-integer coordinates (for the space dimensions corresponding to
  `vars`), within a certain computational complexity bound.

- New Linear\_Expression methods

  ```
  bool is_zero() const
  bool all_homogeneous_terms_are_zero() const
  ```

  return true if and only if `*this` is 0, and if and only if all the
  homogeneous terms of `*this` are 0, respectively.

- New Linear\_Expression methods

  ```
  void add_mul_assign(Coefficient_traits::const_reference c, Variable v)
  void sub_mul_assign(Coefficient_traits::const_reference c, Variable v)
  ```

  assign linear expression \*this + c \* v (resp., \*this - c \* v) to \*this,
  while avoiding the allocation of a temporary Linear\_Expression.

- For the PPL semantic objects, other than the Pointset\_Powerset and
  Partially\_Reduced Product, there is a new method:

  ```
  bool frequency(const Linear_Expression& expr,
                 Coefficient& freq_n, Coefficient& freq_d,
                 Coefficient& val_n, Coefficient& val_d)
  ```

  This operator computes both the "frequency" (f = freq\_n/freq\_d)
  and a value (v = val\_n/val\_d)  closest to zero so that every point
  in the object satisfies the congruence (expr %= v) / f.

- New reduction operator "Shape\_Preserving\_Reduction" has been added
  to the Partially\_Reduced\_Product abstraction.  This operator is
  aimed at the product of a grid and a shape domain, allowing the
  bounds of the shape to shrink to touch the points of the grid,
  such that the new bounds are parallel to the old bounds.

- The Java interface has to be explicitly initialized before use by
  calling static method Parma\_Polyhedra\_Library.initialize\_library().
  Initialization makes more explicit the exact point where PPL
  floating point rounding mode is set; it also allows for the caching
  of Java classes and field/method IDs, thereby reducing the overhead
  of native method callbacks.

- The C and Java interfaces now support timeout computation facilities.

- Implementation of general (C and NNC) polyhedra speeded up.

- Implementation of the MIP solver speeded up.

- When the PPL has been configured with
  CPPFLAGS="-DPPL\_ARM\_CAN\_CONTROL\_FPU=1", the library initialization
  procedure checks that the FPU can indeed be controlled and fails if
  that is not the case.

- New configure option `--with-gmp-prefix` supersedes the (now removed)
  options `--with-libgmp-prefix` and `--with-libgmpxx-prefix`.

- New configuration option `--with-gmp-build=DIR` allows to use a
  non-installed build of GMP in DIR.

### Deprecated and Removed Methods

- All methods having a name ending in `_and_minimize` (e.g.,
  add\_constraints\_and\_minimize, poly\_hull\_assign\_and\_minimize, ...)
  have been removed (they were deprecated in version 0.10).

### Bugfixes

- Corrected a bug in maximize and mininimize optimization methods of
  class template Pointset\_Powerset, whereby the Boolean value true
  (indicating successful optimization) was returned for empty powersets.

- Corrected a bug in method
    bool NNC\_Polyhedron::poly\_hull\_assign\_if\_exact(const NNC\_Polyhedron&);
  whereby some inexact NNC hulls were incorrectly flagged as exact.

## NEWS for version 0.10.2  (released on April 18, 2009)

### Bugfixes

- Correctly detect GMP 4.3.0.

- Fixed the C interface library version information.

- Test program tests/Polyhedron/memory1 disabled on the zSeries s390x
  platform.

- Makefiles fixed so as to avoid failure of `make -n check`.

## NEWS for version 0.10.1  (released on April 14, 2009)

### New and Changed Features

- Added support for cross compilation.

- The configuration script now explicitly checks that a recent enough
  version of GNU M4 is available if at least one non-C++ interface is
  enabled (in previous versions this check was not performed and
  building the library could fail in a mysterious way).

- Robustness improved.

- Some packaging issues have been fixed.

- New macro PPL\_DIRTY\_TEMP\_COEFFICIENT allows users of the C++
  interface to decrease memory allocation overhead and to improve
  locality whenever they need a temporary variable of type
  `Coefficient`.

- The C++, C, Java and OCaml interfaces now provide utility functions
  to format the textual representations of constraints, congruences
  and so on.  This makes it easy to code debugging prints with line
  indentation and wrapping.

- The C interface now provides functions of the form

  ```
  int ppl_io_asprint_Polyhedron(char** strp, P x)
  ```

  where `P` is any opaque pointer to a const PPL object. These
  functions print `x` to a malloc-allocated string, a pointer to
  which is returned via `strp`.

- The OCaml interface can now be compiled to native code using ocamlopt.

- New configuration option `--with-mlgmp=DIR` allows to specify the
  installation directory of the ML GMP package.

- The OCaml interface now supports timeout computation facilities
  through functions ppl\_set\_timeout and ppl\_reset\_timeout.  Moreover,
  new functions ppl\_Coefficient\_is\_bounded, ppl\_Coefficient\_min,
  ppl\_Coefficient\_max and ppl\_max\_space\_dimension have been added.

- The Prolog interfaces are no longer enabled by default in the
  release tarballs (they are enabled by default in the Git versions).

### Bugfixes

- Fixed a bug whereby `make check` was failing when the library was
  configured with the `--disable-watchdog` option.

- Fixed a bug in method

  ```
  bool Polyhedron::contains_integer_point() const;
  ```

  whereby, under very specific conditions, an empty polyhedron is
  incorrectly said to contain an integer point.

- Fixed a bug in method

  ```
  Partially_Reduced_Product<D1, D2, R>::time_elase_assign(y)
  ```

```
whereby, if the product y was not already reduced, the operation could
lose precision.
```

- Fixed a bug in the OCaml interface, which was affecting functions

  ```
  ppl_Grid_generalized_affine_image_with_congruence
  ```

  and

  ```
  ppl_Grid_generalized_affine_preimage_with_congruence.
  ```

- Fixed a bug in the Grid class that affected the methods

  ```
  Grid::bounds_from_above(), Grid::bounds_from_below(),
  Grid::maximize() and Grid::minimize();
  ```

  causing all of them to wrongly return true in certain cases where
  the grid generators were not minimized.

- Fixed a bug whereby big-endian architectures were not properly
  recognized by the configuration script.

- Fixed a bug in the Java/OCaml/Prolog interfaces, whereby
  the method/function/predicate for dropping a disjunct from a
  Pointset\_Powerset object were returning an invalid iterator.

- Fixed a bug in method Octagonal\_Shape\<T\>::affine\_image(var, expr)
  whereby a wrong result was computed under specific conditions.

- Fixed a bug in the OCaml interface, whereby functions of form

  ```
  ppl_..._widening_assign_with_tokens
  ```

  and

  ```
  ppl_..._extrapolation_assign_with_tokens
  ```

  could return a wrong number of tokens.

- Fixed a bug in the OCaml interface, whereby functions that returned
  an OCaml 'unit' type were returning the wrong value.

- Fixed several garbage collection related bugs in the OCaml interface.

## NEWS for version 0.10  (released on November 4, 2008)

### New and Changed Features

#### The license

- The Parma Polyhedra Library is now released under the terms of the
  version 3 (or later) of the GNU General Public License.

#### New and renamed classes

- The new class Octagonal\_Shape provides an implementation of the domain
  of octagonal shapes (including optimized algorithms and a provably
  correct widening) as proposed by Roberto Bagnara, Patricia Hill,
  Elena Mazzi and Enea Zaffanella in their SAS 2005 paper.

- A new abstraction called Box has been added.  Geometrically
  speaking, a Box represents a not necessarily closed, iso-oriented
  hyperrectangle.  This can also be seen as the smash product of `n`
  not necessarily closed and possibly unbounded intervals, where `n`
  is the space dimension of the box.  The Box template class is
  parametric with respect to a class of intervals.

- A generic implementation of intervals has been added.  The template
  class Interval is parametric on the type used to represent the
  interval boundaries (all native integer and floating point types
  are supported as well as unbounded integers and rational numbers
  provided by GMP).  Another class template type parameter allows for
  the control of a number of other features of the class (such as the
  ability to represent: open as well as closed boundaries, empty
  intervals in addition to nonempty ones, intervals of extended
  number families that contain positive and negative infinities,
  plain intervals of real numbers and intervals of integer numbers).
  The Interval class still needs a lot of work and both its
  implementation and its interface are likely to change significantly:
  it is released now because it is needed for the Box class and as a
  kind of technology preview.

- The class LP\_Problem has been renamed MIP\_Problem and now supports
  the solution of Mixed Integer (Linear) Programming problems.
  Support has been added for the incremental solution of MIP
  problems: it is now possible to add new space dimensions or new
  constraints to the feasible region, as well as change the objective
  function and the optimization mode, while still exploiting some of
  the computational work done before these changes.  Support has also
  been added to change control parameters for the pricing method.
  This allows a choice between the steepest edge pricing method,
  either implemented with floating point numbers (default) or with
  integer coefficients, and the textbook pricing method.

- The PPL semantic object Polyhedra\_Powerset has been replaced by the
  templatic object template \<typename PS\> Pointset\_Powerset that can
  take any (simple) PPL semantic object for the domain of its
  disjuncts. In addition to the methods common to all the PPL
  semantic objects, methods specific to this domain include:

  ```
  void add_disjunct(const PS&),
  void pairwise_reduce(),
  void omega_reduce() const,
  bool geometrically_covers(const Pointset_Powerset&) const,
  bool geometrically_equals(const Pointset_Powerset&) const, and
  bool simplify_using_context_assign(const Pointset_Powerset&).
  ```

- A new abstraction called Partially\_Reduced\_Product (PRP) has been
  added. A PRP is a pair of two PPL semantic objects that is
  parametric on the component domains and on a reduction operator.
  The PPL currently provides three reduction operators and hence,
  three different kinds of products:

- a Direct\_Product where the reduction operator is the identity;

- a Smash\_Product where the reduction operator shares emptiness
   information between the components; and

- a Constraints\_Product where the reduction operator refines each
  component with the constraints satisfied by the other component.

```
The PRP class still needs a lot of work and both its implementation
and its interface are likely to change significantly: it is released
now as a kind of technology preview and any feedback is welcome.
```

#### New and renamed methods

- All PPL semantic objects can now be constructed from other simple
  PPL semantic objects. All these constructors have an optional complexity
  argument with default value allowing algorithms with any complexity to be
  used.

- New methods

  ```
  void restore_pre_PPL_rounding() and
  void set_rounding_for_PPL()
  ```

  allow the FPU rounding mode to be set to what it was before the
  initialization of the PPL, and to set it (again) so that the PPL
  abstractions based on floating point numbers work correctly, respectively.

- All PPL semantic objects now provide methods

  ```
  void refine_with_constraint(const Constraint&),
  void refine_with_congruence(const Congruence&),
  void refine_with_constraints(const Constraint_System&), and
  void refine_with_congruences(const Congruence_System&).
  ```

  These methods are similar to the corresponding `add_` methods.
  The difference is in the reaction policy when the argument
  constraint/congruence is not optimally supported by the semantic
  domain: while the `add_` methods will throw an exception, the
  `refine_with_` methods will apply an upward approximation semantics.

- Default widening operators of the form:

  ```
  void widening_assign(const ABSTRACTION&, unsigned*)
  ```

  are now provided for all abstractions except for the Pointset\_Powerset
  abstractions.

- All PPL semantic objects now provide the method

  ```
  int32_t hash_code() const
  ```

  returning a 32-bit hash code for \*this.  If x and y are such that
  x == y evaluates to true, so does x.hash\_code() == y.hash\_code().

- All PPL semantic objects now provide the methods

  ```
  memory_size_type total_memory_in_bytes() const
  memory_size_type external_memory_in_bytes() const
  ```

  returning, respectively, the total size in bytes of the memory
  occupied by the PPL object and the size in bytes of the memory
  managed by the PPL object.

- For all the PPL semantic objects there are new methods:

   static bool can\_recycle\_constraint\_systems() and
   static bool can\_recycle\_congruence\_systems()

  that indicate whether or not a PPL semantic object is able to recycle
  constraints and congruences, respectively.

- For all PPL semantic objects there is a new method:

  ```
  bool contains_integer_point() const
  ```

  which checks if a PPL semantic object contains an integer point;
  Note that this is not currently provided for the Partially\_Reduced\_Product
  classes.

- For all PPL semantic objects there is a new method:

  ```
  bool constrains(Variable) const
  ```

  which checks if a dimension is constrained by a PPL semantic object;

- For all PPL semantic objects there are new methods:

  ```
  void unconstrain(Variable)
  void unconstrain(const Variables_Set&)
  ```

  which assign, to a PPL semantic object, the cylindrification
  of the object with respect to one (resp., a set) of its dimensions,
  as defined by L. Henkin, J. D. Monk, and A. Tarski in Cylindric Algebras:
  Part I (published by North-Holland in 1971).

- Several methods

  ```
  bool is_topologically_closed() const
  void topological_closure_assign()
  ```

  that were provided for just some of the PPL semantic objects are now
  uniformly available for all the objects.

- Methods using the Congruence and Congruence\_System classes
  such as

  ```
  Congruence_System congruences() const,
  Congruence_System minimized_congruences() const,
  void add_congruence(const Congruence&),
  void add_congruences(const Congruence_System&),
  void add_recycled_congruences(const Congruence_System&), and
  Poly_Con_Relation relation_with(const Congruence&).
  ```

  that were just provided for the Grid domain are now provided for
  all the PPL semantic objects.

- For the Grid class, as it is not always possible to obtain a
  Pointset\_Powerset\<Grid\> object that is a finite linear partition of
  the difference of two grids, we have added the method:
    std::pair\<Grid, Pointset\_Powerset\<Grid\> \>
      approximate\_partition(const Grid&, const Grid&, bool&)
  where the third argument is set to false if there is no
  finite linear partition.

- In the Congruence class, for consistency with the Constraint class,
  the methods is\_trivial\_true() and is\_trivial\_false() have been renamed
  as is\_tautological() and is\_inconsistent(), respectively.

- The methods

  ```
  bool Constraint_System::empty() const,
  bool Generator_System::empty() const,
  bool Congruence_System::empty() const, and
  bool Grid_Generator_System::empty() const
  ```

  return true if and only if the system in question is empty
  (i.e., it has no constraints, generators, congruences or grid-generators,
  respectively).

### Deprecated and Removed Methods

- As all PPL semantic objects can now be constructed from boxes,
  the constructors

  ```
  template <typename Box> C_Polyhedron(const Box&, From_Bounding_Box),
  template <typename Box> NNC_Polyhedron(const Box&, From_Bounding_Box),
  template <typename Box> Grid(const Box&, From_Bounding_Box)
  ```

  have been removed. Similarly, as boxes can be constructed from other
  PPL semantic objects, the method

  ```
  template <typename Box>
    void shrink_bounding_box(Box&, Complexity_Class) const
  ```

  has been removed from all the classes.

- The use of methods having a name ending in `_and_minimize` (e.g.,
  add\_constraints\_and\_minimize, poly\_hull\_assign\_and\_minimize, ...)
  is now deprecated (see the core library documentation for an
  explanation); their complete removal is planned for version 0.11.

- Class BD\_Shape and Grid no longer provide methods such as
  bds\_hull\_\*, join\_\*, bds\_difference\_\* and grid\_difference\_\*. The
  uniformly named methods upper\_bound\_\* and difference\_assign should
  be used instead.  For (C and NNC) polyhedra, the poly\_hull\_\* and
  poly\_difference\_assign methods have been kept for backward
  compatibility (users should anyway prefer adopting the uniformly
  named variants).

- For Grids, the PPL no longer supports covering boxes; hence the constructor

  ```
  template <typename Box> Grid(const Box&, From_Covering_Box)
  ```

  and also the method

  ```
  template <typename Box> void get_covering_box(Box&) const
  ```

  have been removed.

#### Other changes for the C++ interface

- All identifiers containing the strings `less_than_or_equal` or
  `greater_than_or_equal`, any case, have been renamed so as to contain
  `less_or_equal` or `greater_or_equal`, respectively.
  A similar change also applies to the C interface (see below).

- The `ppl.hh` header file no longer defines macros not prefixed
  by "PPL\_".

- Users of the C++ interface of the library can now decide to disable
  the automatic initialization mechanism of the PPL.  To do so, the
  preprocessor symbol PPL\_NO\_AUTOMATIC\_INITIALIZATION should be
  defined before including the \<ppl.hh\> header file.  When automatic
  initialization is disabled it is imperative to explicitly call the
  new function

  ```
  void Parma_Polyhedra_Library::initialize()
  ```

  before using the library.  The new function

  ```
  void Parma_Polyhedra_Library::finalize() and
  ```

  should also be called (to release a small amount of memory) when
  done with the library.

#### Changes to the other language interfaces

- Support for language interfaces has been expanded to include
  OCaml and Java.  Thus the PPL now supports interfaces to
  C++, C, Java, OCaml, Ciao Prolog, GNU Prolog, SICStus Prolog,
  SWI Prolog, XSB Prolog and YAP Prolog.

- Most of the PPL semantic objects provided by the C++ interface
  are also supported by all the non-C++ language interfaces. A few
  domains (in particular, many of the possible Box instantiations)
  are only available via the C++ interface.

- Almost all the public methods for the PPL semantic objects are
  provided as methods/functions/predicates in the non-C++ language
  interfaces with a uniform naming policy. In particular:

- in the C interface, the methods named

  ```
  ppl_Polyhedron_{constraints,generators,congruences}
  ppl_Polyhedron_minimized_{constraints,generators,congruences}
  ```

  have been renamed

  ```
  ppl_Polyhedron_get_{constraints,generators,congruences}
  ppl_Polyhedron_get_minimized_{constraints,generators,congruences},
  ```

  respectively;

- in the Prolog interfaces, the predicates

  ```
  ppl_Grid_generalized_image_lhs_rhs/5 and
  ppl_Grid_generalized_preimage_lhs_rhs/5
  ppl_Grid_generalized_image/6 and
  ppl_Grid_generalized_preimage/6
  ```

  have been renamed as

  ```
  ppl_Grid_generalized_image_lhs_rhs_with_congruence/5
  ppl_Grid_generalized_preimage_lhs_rhs_with_congruence/5
  ppl_Grid_generalized_image_with_congruence/6
  ppl_Grid_generalized_preimage_with_congruence/6
  ```

  respectively, so as to allow for /4 and /5, resp., versions.

- As already reported for the C++ interface, in the C interface,
  all identifiers containing the strings `less_than_or_equal` or
  `greater_than_or_equal`, any case, have been renamed so as to contain
  `less_or_equal` or `greater_or_equal`, respectively.

- In the C interface it is no longer an error to call ppl\_initialize()
  or ppl\_finalize() multiple times (this matches the behavior of the
  other non-C++ language interfaces).

#### Documentation changes

- The documentation for the library has been deeply reorganized and
  split into several documents: besides the user and developer manuals
  for the core library and its C++ interface, we now provide separate
  user and developer manuals for each one of the other available
  language interfaces (namely, C, Java, OCaml, and Prolog). It is
  also possible to produce "configuration dependent" variants of the
  non-C++ language interface manuals, where the contents of the
  manual take into account the value of configuration option
  `--enable-instantiations`.
  All the manuals are provided in HTML, PDF and PostScript formats.

- New man pages libppl(3) and libppl\_c(3) have been added.  These
  give short overviews on how to use the PPL in C++ and C programs,
  respectively, on Unix-like operating systems.

#### Configuration changes

- Several options have been added to the configuration script.  These
  allow to control the generated language interfaces, the floating
  point instruction set to be used, the use of Valgrind during `make
  check', the exclusion of some PPL-based programs from the build.
  The [README.configure.md](README.configure.md) file has been updated consequently.

### Bugfixes

- Fixed bugs that prevented building the library on systems not supported
  by the Parma Watchdog Library or when the `--disable-watchdog` configure
  was used.

- Fixed a bug in Grid::constraints() and Grid::minimized\_constraints()
  that caused an internal assertion to fail when the grid had 0 space
  dimensions.

- Fixed a bug in Linear\_System::insert(const Linear\_Row&) whereby a
  wrong result could have been obtained when inserting a not necessarily
  closed constraint/generator in an empty system having a higher space
  dimension.

## NEWS for version 0.9  (released on March 12, 2006)

### New and Changed Features

- The class Grid provides a complete implementation of the relational
  domain of rational grids.  This can represent all sets that can
  be expressed by the conjunction of a finite number of congruence
  equations.  Operations provided include everything that is needed
  in the field of static analysis and verification, including affine
  images, preimages and their generalizations, grid-difference and
  widening operators.  This is the first time such a complete domain
  is made freely available to the community.

- Several important portability improvements.  Among other things,
  it is now possible to build only the static libraries or only
  the shared libraries.  (Notice that some interfaces depend on
  the availability of the shared libraries: these will not be built
  when shared libraries are disabled.)

### Bugfixes

- Fixed a bug whereby the SICStus Prolog interface could not be built
  on x86\_64.

- Fixed a bug in an internal method that, under some circumstances,
  could cause a wrong result to be computed.

## NEWS for version 0.8  (released on January 20, 2006)

### New and Changed Features

- The class template BD\_Shape\<T\> provides an implementation of the
  abstract domain of bounded difference shapes. The template type
  parameter T specifies the basic type used for the inhomogeneous term
  of bounded difference constraints; it can be instantiated to either
  GMP's unbounded precision types (mpq\_class, mpz\_class), native
  floating point types (float, double), or native integer types
  (8, 16, 32 and 64 bits wide).

- New class LP\_Problem provides an implementation of the
  primal simplex algorithm using exact arithmetic.

- The new program `ppl-config` returns information about the
  configuration and the installed components of the PPL.
  This greatly simplifies the task of writing makefiles and
  automatic configuration scripts.  A manual page for `ppl-config`
  has also been added.

- New Autoconf function

  ```
  AM_PATH_PPL([MINIMUM-VERSION, [ACTION-IF-FOUND [, ACTION-IF-NOT-FOUND]]])
  ```

  allows to test the existence and usability of particular versions of the
  PPL, defining macros containing the required paths.  The simple addition
  of, e.g.,

  ```
  AM_PATH_PPL(0.8)
  ```

  to an application's configure.ac file is all that is needed in most
  cases.  Paths to the installed version of the PPL will be detected,
  the version number will be checked to be at least the one
  indicated, the variables PPL\_CPPFLAGS and PPL\_LDFLAGS will be set
  accordingly and a quick sanity check of the PPL installation will
  be performed.  For more complex tasks, the AM\_PATH\_PPL function
  defines the `--with-ppl-prefix` and `--with-ppl-exec-prefix`
  configure options (useful when the PPL is installed into a
  non-standard place or when multiple versions of the PPL are
  installed).  AM\_PATH\_PPL also defines the `--disable-ppltest`
  configure option to disable the quick sanity check.  When something
  fails, AM\_PATH\_PPL provides accurate indications about what went
  wrong and how to fix it.  See the sources in m4/ppl.m4 for more
  information.

- The browse and print versions of the PS and PDF formats of the user
  manual have been merged into single documents: ppl-user-0.8.pdf and
  ppl-user-0.8.ps.gz.  The equivalent developer reference documents
  have also been merged.

- One of the possible values for the configuration option
  `--enable-coefficients` has been renamed from `gmp` to `mpz`.

- New configuration option `--enable-interfaces` allows some or all of
  the Prolog and C interfaces to be selectively enabled.

- Portability has been further improved.

- Added to C\_Polyhedron (resp., NNC\_Polyhedron) new method

  ```
  bool poly_hull_assign_if_exact(const C_Polyhedron&)
  ```

  (resp. bool poly\_hull\_assign\_if\_exact(const NNC\_Polyhedron&))
  and its synonym

  ```
  bool upper_bound_assign_if_exact(const C_Polyhedron&)
  ```

  (resp. bool upper\_bound\_assign\_if\_exact(const NNC\_Polyhedron&)).

- Added new typedef `element_type` to template Polyhedra\_Powerset,
  which corresponds to the type of the underlying numeric domain.

- Output operators have been added for Generator::Type and
  Constraint::Type.

- Class Bounding\_Box has new method

  ```
  Constraint_System Bounding_Box::constraints() const,
  ```

  which returns the system of constraints.

- Class Bounding\_Box has new widening methods

  ```
  Bounding_Box::CC76_widening_assign(const Bounding_Box& y)
  ```

  and

  ```
  template <typename Iterator>
  Bounding_Box::CC76_widening_assign(const Bounding_Box& y,
                                     Iterator first,
                                     Iterator last).
  ```

- All methods in class Determinate that are specific to the Polyhedra
  template parameter have been dropped.  If needed, they can still be
  invoked through element().

- Method

  ```
  bool Constraint_System::has_strict_inequalities() const
  ```

  is now publicly accessible.

- Added Polyhedron methods difference\_assign() and join\_assign(),
  behaving as poly\_difference\_assign() and poly\_hull\_assign(),
  so as to have more uniform interfaces.

- The helper function widen\_fun\_ref() building a limited widening
  function is now templatic even on the second argument (i.e., the
  limiting constraint system). The template widening method

  ```
  Polyhedra_Powerset<PH>::BHZ03_widening_assign()
  ```

  no longer has a default value for the certificate parameter.

- The signatures of Polyhedron methods maximize() and minimize()
  have been greatly simplified.

- The function template

  ```
  template <typename PH>
  bool check_containment(const PH&, const Polyhedra_Powerset<PH>&)
  ```

  now works whenever there exists a lossless conversion mapping an
  object of type PH into an NNC\_Polyhedron (e.g., when PH = BD\_Shape).
  The same holds for methods

  ```
  bool Polyhedra_Powerset<PH>::geometrically_covers()
  ```

  and

  ```
  bool Polyhedra_Powerset<PH>::geometrically_equals().
  ```

- Disjuncts can be added to an instance of Polyhedra\_Powerset with
  the new method

  ```
  void add_disjunct(const PH& ph).
  ```

- The two generalized\_affine\_image() methods of class Polyhedron
  are now matched by corresponding methods for computing preimages
  of affine relations.

- Added to class Polyhedron the method

  ```
  void bounded_affine_image(Variable v,
                            const Linear_Expression& lb,
                            const Linear_Expression& ub,
                            Coefficient_traits::const_reference d
                              = Coefficient_one())
  ```

  computing the image of the polyhedron according to the
  transfer relation lb/d \<= v' \<= ub/d.
  Also added the corresponding method for computing preimages.

- The enumeration

  ```
  Polyhedron::Degenerate_Kind
  ```

  has been placed outside of class Polyhedron and renamed as

  ```
  Degenerate_Element.
  ```

- New output operators in namespace IO\_Operators:

  ```
  std::ostream& operator<<(std::ostream&, const Constraint::Type&)
  ```

  and

  ```
  std::ostream& operator<<(std::ostream&, const Generator::Type&).
  ```

- Added to class Constraint the methods

  ```
  bool is_tautological() const
  ```

  and

  ```
  bool is_inconsistent() const
  ```

  returning true when the constraint is always or never satisfied,
  respectively.

- Added to classes Constraint (resp., Generator) the method

  ```
  bool is_equivalent_to(const Constraint& y) const
  ```

  (resp., bool is\_equivalent\_to(const Generator& y) const)
  which check for semantic equivalence of corresponding class
  instances.  Also made available the (semantic) comparison operators
  `==` and `!=`.

- The swap() methods of classes Linear\_Expression, Constraint, Generator,
  Constraint\_System and Generator\_System are now publicly accessible.

- Added to classes Constraint and Generator the methods

  ```
  void ascii_dump(std::ostream& s) const
  ```

  and

  ```
  void ascii_load(std::istream& s) const.
  ```

- In classes Poly\_Con\_Relation and Poly\_Gen\_Relation the methods

  ```
  void ascii_dump(std::ostream& s) const
  ```

  and

  ```
  void ascii_load(std::istream& s) const
  ```

  are now publicly accessible.

- All classes which provide the method

  ```
  void ascii_dump(std::ostream& s) const
  ```

  now also provide the methods

  ```
  void ascii_dump() const
  ```

  and

  ```
  void print() const.
  ```

  These methods print to std::cerr the textual and user-level
  representation (resp.) of the given object.  This enables the
  output of such object representations in GDB.

- New functions added to the C interface:

  ```
  int ppl_Coefficient_is_bounded(void),
  int ppl_Coefficient_min(mpz_t min),
  int ppl_Coefficient_max(mpz_t max)
  ```

  allow C applications to obtain information about the Coefficient
  integer numerical type.

  The new Prolog interface predicates ppl\_Coefficient\_is\_bounded/0,
  ppl\_Coefficient\_max/1 and ppl\_Coefficient\_min/1 provide the same
  functionality.

- All predicates in the Prolog interface that require an input list
  as an argument will now throw an exception if that argument is not
  a list.  Before, some predicates, such as
  ppl\_Polyhedron\_remove\_space\_dimensions/2, would fail.

- In the Prolog interface, the names and arities of the "with\_token"
  widening and extrapolation predicates have been revised to
  "with\_tokens" with an extra argument and the functionality has been
  revised to match more closely the corresponding C++ interface
  operators.

- In the Prolog interface, the names and arities of the predicates
  that create handles for new polyhedra have been revised to match
  more closely the corresponding C and C++ interface operators.  That
  is, instead of having "c" and/or "nnc" as arguments to indicate the
  topology of the polyhedron, the topologies are now part of the
  names of the predicates.

- The SWI-Prolog interface allows now the exchange of unbounded numbers
  between the PPL and Prolog applications.  This requires SWI-Prolog
  version 5.6.0 or later version.  Previous versions of SWI-Prolog
  are no longer supported.

- The YAP interface allows now the exchange of unbounded numbers
  between the PPL and Prolog applications.  This requires YAP
  version 5.1.0 or later version.  Previous versions of YAP
  are no longer supported.

- The `ppl_lpsol` demo has now two more options: with `--enumerate` it
  solves the given linear programming problem by vertex/point
  enumeration; with `--simplex` (the default) it uses our simplex
  implementation with exact arithmetic.  The `ppl_lpsol` program,
  which is only built if a suitable version of GLPK is available, is
  installed into the directory (selectable at configuration time) for
  user executables.

- Manual pages have been added for the ppl\_lpsol and ppl\_lcdd
  programs.

- The new class BD\_Shape\<T\> as well as the "checked" native
  coefficients selectable with the `--enable-coefficients` configure
  options, are based on a very general and powerful notion of "number
  family with a policy".  This is made available to the users of the
  PPL via the wrapper template class Checked\_Number\<T, P\>, where T is
  the underlying numeric type (native integer or float of any width,
  unbounded integer or rational) and `P` is a policy specifying
  things such as whether to check for overflows and other
  "exceptional" conditions and what to do in such cases.  The policy
  also specifies whether T should be extended with representations
  for infinities or NAN (Not A Number) and default rounding modes.
  A complete set of arithmetic functions and operators are provided:
  they either use the default rounding mode or accept a rounding mode
  as an extra parameter and, depending on the policy, may return a result
  that indicates the relation that exists between the true mathematical
  result and the (possibly approximate) computed result. Input/output
  functions with the same properties (controlled rounding and indications
  of the approximations) are also provided.

### Bugfixes

- Fixed a bug in Polyhedra\_Powerset\<PH\>::concatenate\_assign() whereby
  a temporary Polyhedra\_Powerset object was created with the wrong
  dimension.

- Corrected a memory leak bug in the demo ppl\_lpsol.

- Corrected a bug in method

  ```
  NNC_Polyhedron::minimized_constraints()
  ```

  whereby an internal assertion might have been violated.

- Fixed a bug whereby calling the methods

  ```
  Polyhedron::generalized_affine_image()
  ```

  on an empty polyhedron could have resulted in an exception thrown.

- Fixed a bug whereby the occurrence of an `out of memory` error during
  the allocation of a row of integer coefficients could have resulted
  in a memory leak.

- Fixed a bug affecting the specialized constructors

  ```
  Polyhedra_Powerset<NNC_Polyhedron>::
  Polyhedra_Powerset(const Polyhedra_Powerset<C_Polyhedron>& y)
  ```

  and

  ```
  Polyhedra_Powerset<C_Polyhedron>::
  Polyhedra_Powerset(const Polyhedra_Powerset<C_Polyhedron>& y)
  ```

  whereby the newly built Polyhedra\_Powerset object could have been
  flagged as non-redundant even though it was containing redundant
  disjuncts. Fixed a similar bug in generic constructor

  ```
  Polyhedra_Powerset(const Constraint_System& cs)
  ```

  that manifests when `cs` is denoting an empty polyhedron.

## NEWS for version 0.7  (released on December 24, 2004)

### New and Changed Features

- The new configuration option `--enable-coefficients` allows for the
  use of alternative (integral) coefficient types.  Besides GMP
  integers, the user can now use checked native integers (8, 16, 32
  or 64 bits wide).  The use of such native coefficients is
  completely safe, since systematic (yet efficient) overflow
  detection is performed and, in case of overflow, an exception is
  raised.  GMP coefficients are used by default.

- Significant efficiency improvements have been achieved everywhere.

- We now require GMP 4.1.3 or higher.

- The following classes have been renamed as indicated:

  ```
  AskTell            -> Ask_Tell
  BoundingBox        -> Bounding_Box
  ConSys             -> Constraint_System
  GenSys             -> Generator_System
  Integer            -> Coefficient
  LinExpression      -> Linear_Expression
  Polyhedra_PowerSet -> Polyhedra_Powerset
  PowerSet           -> Powerset
  SatMatrix          -> Saturation_Matrix
  SatRow             -> Saturation_Row
  ```

- The helper function `widen_fun` has been renamed `widen_fun_ref`.

- New assignment operators allowing to obtain an NNC\_Polyhedron from a
  C\_Polyhedron and the other way around.  In the latter case, the
  topological closure of the argument polyhedron is computed.

- New explicit constructors and assignment operators allowing to obtain a
  Polyhedra\_Powerset\<NNC\_Polyhedron\> from a Polyhedra\_Powerset\<C\_Polyhedron\>
  and the other way around.  In the latter case, the topological closure
  of the element polyhedra is computed.

- New explicit constructor Powerset\<CS\>::Powerset(const CS& d):  if `d`
  is not bottom, builds a powerset containing only `d`;  builds the empty
  powerset otherwise.

- New explicit constructor
  Polyhedra\_Powerset\<CS\>::Polyhedra\_Powerset(const PH& ph):  if `ph` is
  not empty, builds a powerset containing only `ph`;  builds the empty
  powerset otherwise.

- New method

  ```
  Polyhedra_Powerset::poly_difference_assign(const Polyhedra_Powerset& y)
  ```

  assigns to `*this` the poly-difference of `*this` and `y`.

- All the public classes of the library have been endowed with methods

  ```
  memory_size_type total_memory_in_bytes() const
  ```

  and

  ```
  memory_size_type external_memory_in_bytes() const
  ```

  returning (lower bounds for) the total size in bytes of the memory
  occupied by \*this and of the memory managed by \*this, respectively.
  The type `memory_size_type` is a newly added unsigned integral type
  suitable to the representation of such information.

- New method dimension\_type Polyhedron::affine\_dimension() returns
  the affine dimension of \*this (not to be confused with the dimension
  of its enclosing vector space) or 0, if \*this is empty.

- All the methods changing (i.e., adding, removing, mapping, etc.)
  the dimensions of the vector space have been renamed so as to avoid
  any possible ambiguity with the affine dimension of the modified object.
  For instance,

  ```
  Polyhedron::add_dimensions_and_embed(dimension_type m);
  ```

  has been renamed as

  ```
  Polyhedron::add_space_dimensions_and_embed(dimension_type m);
  ```

- The constructor C\_Polyhedron(const NNC\_Polyhedron& y) no longer
  throws an exception if `y` is not topologically closed.  Rather,
  it constructs a C\_Polyhedron representing the topological closure
  of `y`.

- The following constructors have been made explicit:

  ```
  Constraint_System::Constraint_System(const Constraint& c),
  Generator_System::Generator_System(const Generator& g),
  C_Polyhedron::C_Polyhedron(const Constraint_System& cs),
  C_Polyhedron::C_Polyhedron(const Generator_System& cs),
  C_Polyhedron::C_Polyhedron(Constraint_System& cs),
  C_Polyhedron::C_Polyhedron(Generator_System& cs),
  NNC_Polyhedron::NNC_Polyhedron(const Constraint_System& cs),
  NNC_Polyhedron::NNC_Polyhedron(const Generator_System& cs),
  NNC_Polyhedron::NNC_Polyhedron(Constraint_System& cs),
  NNC_Polyhedron::NNC_Polyhedron(Generator_System& cs).
  Polyhedra_Powerset<PH>::Polyhedra_Powerset(const Constraint_System& cs).
  ```

- Functions in the C interface that compute (space) dimensions
  no longer return their result.  The caller is now required to pass,
  as an extra argument, a pointer to a memory area where the result
  will be written.  All the C interface functions now use the return
  value to signal the success or failure of the requested operation.

- Now `make check` runs a number of tests with `ppl_lcdd`, comparing
  the results to expected ones.

- The `ppl_lcdd` demo is now able to parse problems produced by lrs,
  i.e., where the number of rows of the matrix is omitted and replaced
  by "\*\*\*\*\*" (five asterisks).

- The enumeration values of enum Complexity\_Class have been renamed
  POLYNOMIAL\_COMPLEXITY, SIMPLEX\_COMPLEXITY and ANY\_COMPLEXITY.

- In the Prolog interface, the predicates
  ppl\_new\_polyhedron\_from\_dimension/3 and
  ppl\_new\_polyhedron\_empty\_from\_dimension/3 have been replaced by a
  single predicate ppl\_new\_polyhedron\_from\_space\_dimension/4 where
  the (extra) third argument indicates whether the polyhedron to be
  created should be the universe or the empty polyhedron.

- As the unary plus operator is not in standard Prolog, '+'/1 in linear
  expressions is no longer supported by the Prolog interface.

### Bugfixes

- Fixed a bug that was causing an unwanted exception to be thrown
  when adding to a C\_Polyhedron some generators obtained from an
  NNC\_Polyhedron (even though no closure point was being added).

- Fixed a bug in the handling of empty generator systems having
  a strictly positive space dimension.

- Fixed a bug that was affecting Polyhedra\_PowerSet::geometrically\_covers()
  and Polyhedra\_PowerSet::geometrically\_equals().

- Method C\_Polyhedron::H79\_widening\_assign() now widens the polyhedron
  itself instead of the homogenized polyhedral cone representing it.

- Fixed a bug that was affecting Polyhedron::H79\_widening\_assign()
  as well as all the limited and bounded extrapolation operators.

- Fixed a bug in Polyhedron::map\_space\_dimensions() that could manifest
  itself when used with a partial function encoding permutation.

- Fixed a bug in the C interface function
  ppl\_new\_Linear\_Expression\_with\_dimension().

- Fixed a bug in the `ppl_lpsol` demo.

- Fixed a bug in Polyhedron::is\_universe() that could manifest itself
  when the polyhedron is described by a generator system that is
  not in minimal form.

## NEWS for version 0.6.1  (released on August 20, 2004)

### New and Changed Features

- Some packaging issues have been fixed.

- The documentation has been completed and improved.

- The methods

  ```
  Polyhedra_PowerSet::semantically_contains(const Polyhedra_PowerSet&) and
  Polyhedra_PowerSet::semantically_equals(const Polyhedra_PowerSet&)
  ```

  have been renamed

  ```
  Polyhedra_PowerSet::geometrically_covers(const Polyhedra_PowerSet&) and
  Polyhedra_PowerSet::geometrically_equals(const Polyhedra_PowerSet& y),
  ```

  respectively.

## NEWS for version 0.6  (released on August 18, 2004)

### New and Changed Features

- New template classes Determinate, PowerSet, and Polyhedra\_PowerSet.
  The first two classes realize, in a completely generic way, the
  determinate and powerset constructions described by Roberto Bagnara
  in his 1998, Science of Computer Programming paper.  The third class
  is a specialization of the powerset construction on polyhedra.
  The powerset construction comes with the generic widening technique
  proposed by Roberto Bagnara, Patricia Hill and Enea Zaffanella
  in their VMCAI 2004 paper.  Actually, the Polyhedra\_PowerSet class
  provides the first genuine, non-trivial widening ever proposed
  (let alone made available) on a domain of sets of convex polyhedra.

- New methods

  ```
  void Polyhedron::expand_dimension(Variable, dimension_type) and
  void Polyhedron::fold_dimensions(const Variables_Set&, Variable)
  ```

  allow the easy realization of summary dimensions as proposed
  by Denis Gopan and colleagues in their TACAS 2004 paper.

- A new `demos` directory has been added.  In the `ppl_lcdd`
  subdirectory, this contains a sort of clone of the cddlib test
  program `lcdd`, written using the PPL's C++ interface, together
  with several example polyhedra in the formats that the program can
  handle.  The `ppl_lpsol` subdirectory contains another demo program
  that solves linear programming problems by vertex/point
  enumeration.  This is written using the PPL's C interface and comes
  with several example problems in the Mathematical Programming
  System (MPS) format.  In order to read MPS files, `ppl_lpsol` uses
  the GNU Linear Programming Kit (GLPK); thus `ppl_lpsol` is only compiled
  if a suitable version of GLPK is available.

- New macro PPL\_VERSION expands to the version string of the library.

- New file [README.configure.md](README.configure.md) provides additional information about
  the configuration and compilation of the library.

- The documentation has been improved in various ways.

- The documentation for users, in PostScript, PDF and HTML formats,
  is now installed in a standard place by `make install`.

- The variable `abandon_exponential_computations` has been renamed
  `abandon_expensive_computations`.

- The methods

  ```
  void Polyhedron::add_constraints(ConSys& cs),
  void Polyhedron::add_generators(GenSys& gs),
  bool Polyhedron::add_constraints_and_minimize(ConSys& cs), and
  bool Polyhedron::add_generators_and_minimize(GenSys& gs)
  ```

  have been renamed

  ```
  void Polyhedron::add_recycled_constraints(ConSys& cs),
  void Polyhedron::add_recycled_generators(GenSys& gs),
  bool Polyhedron::add_recycled_constraints_and_minimize(ConSys& cs), and
  bool Polyhedron::add_recycled_generators_and_minimize(GenSys& gs),
  ```

  respectively.  At the same time, the methods

  ```
  void Polyhedron::add_constraints(const ConSys& cs),
  void Polyhedron::add_generators(const GenSys& gs),
  bool Polyhedron::add_constraints_and_minimize(const ConSys& cs), and
  bool Polyhedron::add_generators_and_minimize(const GenSys& gs)
  ```

  have been added.  Corresponding changes have been made to the C and
  Prolog interfaces.

- New methods Polyhedron::maximize() and Polyhedron::minimize()
  for maximizing and minimizing a linear expression subject to the
  polyhedron.

- New output operator in namespace IO\_Operators:
  std::ostream& operator\<\<(std::ostream&, const LinExpression&).

- The method Polyhedron::map\_dimensions(const PartialFunction& pfunc)
  has been significantly optimized for the case when `pfunc` is a
  permutation.  A simple "renaming" of the dimensions is now
  extremely cheap.

- The function Parma\_Polyhedra\_Library::max\_space\_dimension() has been
  given a new semantics and destiny: it returns the maximum space
  dimension that \_all\_ the abstractions provided by the library can
  handle.  Each individual abstraction provides its versions of this
  function.  Thus, e.g., NNC\_Polyhedron::max\_space\_dimension()
  gives the maximum space dimensions an NNC\_Polyhedron can handle.

- The type of output functions for the class Variable,
  `Variable::Output_Function_Type`, has been renamed
  `Variable::output_function_type` and is now defined as
  void output\_function\_type(std::ostream& s, const Variable& v).
  In other words, `v` is now passed by const reference and not by value.

- Thanks to Bruno Haible, it is now possible to use versions of the
  GMP library installed into nonstandard places.  The new configure
  options `--with-libgmp-prefix[=DIR]` and `--with-libgmpxx-prefix[=DIR]`
  substitute the old (and not really working) options
  `--with-gmp-includes=DIR` and `--with-gmp-dir=DIR`.

### Bugfixes

- Fixed a bug in the C interface function ppl\_Polyhedron\_map\_dimensions()
  whereby a wrong result was computed.

- Fixed a bug in Polyhedron::poly\_difference\_assign(const Polyhedron&)
  whereby a wrong result was computed.

- Fixed a bug in the Prolog interface predicate
  ppl\_Polyhedron\_get\_bounding\_box/3 whereby a wrong result was
  sometimes computed in the case of an empty polyhedron.

- Fixed a bug in the Prolog interface predicate
  ppl\_new\_Polyhedron\_from\_bounding\_box/3 whereby the predicate was
  failing when given an empty bounding box.

## NEWS for version 0.5  (released on April 28, 2003)

### New and Changed Features

- New methods Polyhedron::BHRZ03\_widening\_assign() and
  Polyhedron::BHRZ03\_limited\_extrapolation\_assign().  The BHRZ03 widening
  is a novel widening that is always more precise than the one, by now
  standard, we call H79.

- The novel "widening with tokens" technique improves on the good old
  widening delay technique by refraining from widening only when
  necessary.  Precision is thus increased still guaranteeing
  convergence.  All widening operators can now be supplied with an
  optional argument, recording the number of available tokens, which
  is decremented when tokens are used.

- Two new methods have been defined that compute the image of
  a polyhedron under an affine relation. The first method,
  Polyhedron::generalized\_affine\_image(var, relsym, expr, denom),
  generalizes the classical Polyhedron::affine\_image() method by allowing
  `relsym` to denote any of the relations \<, \<=, =, \>=, \>.
  The second method, Polyhedron::generalized\_affine\_image(lhs, relsym, rhs),
  is a variant where an arbitrary linear expression `lhs` is allowed to
  occur on the left-hand side of the affine relation.

- New constructors to build polyhedra from read-only constraint and
  generator systems: C\_Polyhedron(const ConSys&),
  C\_Polyhedron(const GenSys&), NNC\_Polyhedron(const ConSys&), and
  NNC\_Polyhedron(const GenSys&).  In the C interface the functions
  taking non-const arguments named ppl\_new\_\<T\>\_from\_\<S\> have been
  renamed ppl\_new\_\<T\>\_recycle\_\<S\>, where \<T\> is either "C" or "NNC",
  and \<S\> is either "ConSys" or "GenSys".  The old names have been
  given to the new const functions.

- New function LinExpression& operator\*=(LinExpression&, const Integer&)
  to multiply (in place) an expression by a scalar.

- The methods Polyhedron::check\_empty() and Polyhedron::check\_universe()
  have been renamed is\_empty() and is\_universe(), respectively.

- New method bool Polyhedron::is\_disjoint\_from(const Polyhedron& y)
  returning true if and only `*this` and `y` are disjoint.

- New methods bool Polyhedron::add\_constraint\_and\_minimize(const
  Constraint&) and bool Polyhedron::add\_generator\_and\_minimize(const
  Generator&) to add a constraint or a generator and minimizing the
  result at the same time.

- New method: template \<typename PartialFunction\>
  void Polyhedron::map\_dimensions(const PartialFunction&).
  This allows to rename the dimensions of a polyhedron according
  to a partial function mapping dimensions to dimensions.

- New function LinExpression operator+(const LinExpression&): previously
  an expressions like `+x2-x3-x4 <= 0` could not constitute valid syntax
  for a constraint.

- New type `dimension_type`: an unsigned integral type for representing
  space dimensions.

- New function dimension\_type max\_space\_dimension():
  returns the maximum space dimension this library can handle.

- New function dimension\_type not\_a\_dimension():
  returns a value that does not designate a valid dimension.

- The method Polyhedron::add\_dimensions\_and\_constraints(ConSys&)
  has gone.  A similar functionality is provided by the new method
  Polyhedron::concatenate\_assign(const Polyhedron&).  The same change
  has, of course, been performed on all the PPL interfaces.

- New macros PPL\_VERSION\_MAJOR, PPL\_VERSION\_MINOR, PPL\_VERSION\_REVISION,
  and PPL\_VERSION\_BETA allow the client application to adapt to different
  versions of the library.

- New function const char\* version() returns a character string
  containing the PPL version.

- New function const char\* banner() returns a character string
  containing information about the PPL version, the licensing,
  the lack of any warranty whatsoever, the C++ compiler used
  to build the library, where to report bugs and where to look
  for further information.

- The Prolog interface now supports also Ciao Prolog and XSB.

- The C and Prolog interfaces have been extended so as to make more of
  the library's functionality available to Prolog and C users.

- Timeout computation facilities have been added to the Prolog interfaces:
  new predicates ppl\_set\_timeout\_exception\_atom/1,
  ppl\_timeout\_exception\_atom/1, ppl\_set\_timeout/1, ppl\_reset\_timeout/0.

- Many efficiency improvements have been achieved.  Part of these have
  been obtained by increasing the degree of "laziness" of the library.

- Many portability and standard-conformance improvements: the library
  can now be compiled with GNU g++, Intel C++ Compiler 7.0 for Linux,
  and Comeau C/C++ 4.3.0.1 Compiler Front-End; the library has also
  been tested on a variety of platforms.

- The functions

  ```
  Polyhedron::operator<=(const Polyhedron&, const Polyhedron&),
  Polyhedron::operator>=(const Polyhedron&, const Polyhedron&),
  Polyhedron::operator<(const Polyhedron&, const Polyhedron&), and
  Polyhedron::operator>(const Polyhedron&, const Polyhedron&)
  ```

  have been removed.  The methods

  ```
  Polyhedron::contains(const Polyhedron&) and
  Polyhedron::strictly_contains(const Polyhedron&)
  ```

  provide the same functionality.

- The method Polyhedron::limited\_H79\_widening\_assign() has been renamed
  Polyhedron::limited\_H79\_extrapolation\_assign().  From now on, the name
  `widening` is reserved for operators that come with a convergence
  guarantee (i.e., with the ability of turning infinite chains to finite
  ones).  Upper bound operators without such a guarantee contain the word
  `extrapolation` in their name.

- The renamed method Polyhedron::limited\_H79\_extrapolation\_assign()
  takes the constraint system argument by const reference (in the
  old Polyhedron::limited\_H79\_widening\_assign() that argument was
  passed by non-const reference).

- We now require GMP 4.1.2 or higher.

- In conformance with the C++ standard [17.4.3.1.2], in all the
  identifiers exported by the C interface, any occurrence
  of "\_\_" (double underscore) has been replaced by "\_" (underscore).

- Added a parameter to Polyhedron::shrink\_bounding\_box(): this specifies
  the complexity class of the algorithm to be used.

- All the input/output operators have been confined into namespace
  Parma\_Polyhedra\_Library::IO\_Operators.  This way they do not conflict
  with the operators the user might want to define.

- The operator Constraint operator\>\>(const Constraint&, unsigned int)
  has been removed.

- The method
  Polyhedron::poly\_difference\_assign\_and\_minimize(const Polyhedron&)
  has been removed.

### Bugfixes

- Fixed a bug in operator-=(LinExpression&, const LinExpression&)
  whereby we computed a wrong result in some circumstances.

- Fixed a bug in method Polyhedron::minimized\_constraints() that,
  under some circumstances, could cause a wrong result or a program
  crash.

## NEWS for version 0.4.2 (released on October 4, 2002)

### Bugfixes

- Fixed a bug in method Polyhedron::add\_generator(const Generator&)
  whereby we were not adding the corresponding closure point when adding
  a point to an empty NNC polyhedron.

- Fixed a bug in method GenSys::insert(const Generator&) whereby the
  insertion of a generator into an empty generator system might be
  mishandled.

- Fixed a bug in method Polyhedron::operator\<=(const Polyhedron&)
  whereby the lines of the polyhedron were handled improperly.

- Fixed a bug in a private method used to implement public method
  Polyhedron::relation\_with(const Generator& g),
  whereby a wrong result was obtained when `g` was a line.

- Fixed a bug in methods Polyhedron::affine\_image() and
  Polyhedron::affine\_preimage(), whereby a wrong result could be
  obtained when using a negative denominator for the affine expression.

- Fixed a bug in methods Polyhedron::minimized\_constraints() and
  Polyhedron::minimized\_generators(), whereby a library invariant
  was violated when calling these methods on a zero-dimensional space
  universe NNC polyhedron.

## NEWS for version 0.4.1 (released on July 30, 2002)

### Bugfixes

- Fixed a bug in Polyhedron::poly\_difference\_assign(const Polyhedron& y)
  whereby the equality constraints of `y` were ignored (the bug was
  affecting both C and NNC computations).

- Fixed a bug in Polyhedron::operator=(const Polyhedron& y).  This bug,
  which is triggered in some cases when `y` is empty, should only affect
  versions of the library obtained with the `--enable-assertions`
  configuration flag.

- Fixed a bug in Polyhedron::check\_universe(), which was returning
  the wrong result when called on a zero-dim universe polyhedron.

- Fixed a bug in NNC\_Polyhedron::NNC\_Polyhedron(ConSys& cs) whereby
  an invariant was violated in case `cs` was empty.  This bug
  should only affect versions of the library obtained with the
  `--enable-assertions` configuration flag.

## NEWS for version 0.4 (released on July 1, 2002)

### New and Changed Features

- Added full support for Not Necessarily Closed (NNC) polyhedra:
  - creation of strict inequality constraints and mixed constraint
    systems;
  - creation of closure points and extended generator systems;
  - added classes C\_Polyhedron (for the representation of Closed
    polyhedra) and NNC\_Polyhedron (the user no longer can create
    Polyhedron objects);
  - added topology compatibility checks to avoid mixing objects of
    the two kinds;
  - added explicit constructors to create a polyhedron of a given
    topology kind starting from a polyhedron of the other kind;
  - added methods Polyhedron::is\_topologically\_closed() and
    Polyhedron::topological\_closure\_assign();
  - implemented methods Polyhedron::minimized\_constraints() and
    Polyhedron::minimized\_generators() to obtain minimal
    descriptions, both for closed and for NNC polyhedra.

- New method Polyhedron::time\_elapse\_assign(const Polyhedron&):
  it computes the time-elapse operation defined in

  ```
  N. Halbwachs, Y.-E. Proy, and P. Roumanoff.
  Verification of real-time systems using linear relation analysis.
  Formal Methods in System Design, 11(2):157-185, 1997.
  ```

- New method Polyhedron::is\_bounded(): it returns true if and only
  if the polyhedron is bounded, i.e., finite.

- New methods Polyhedron::bounds\_from\_above(const LinExpression& e)
  and Polyhedron::bounds\_from\_below(const LinExpression& e): they
  return true if and only if the linear expression `e` is bounded
  from above/below in the polyhedron.

- New, complete C interface.  As a demo, a toy solver for pure linear
  programming problems has been implemented using this interface.
  Notice that solving linear programming problems is completely
  outside the scope of the library.  As a consequence the toy provided
  as a demo is only a toy provided as a demo.

- Revised and completed Prolog interface:
  - now supporting GNU Prolog, SICStus Prolog, SWI-Prolog and YAP.
  - all predicates have been renamed to match their intended
    semantics;
  - arguments have been reordered where necessary so as to follow the
    rule "input arguments before output arguments";
  - predicates added so that all the public methods for Polyhedra in
    the C++ library are available as Prolog predicates;
  - the interface has been extended to allow for closed and not
    necessarily closed polyhedra.

- Added support for timeout-guarded operations.  It is now possible
  for client applications to safely interrupt any exponential
  computation paths in the library and get control back in a time
  that is a linear function of the space dimension of the object
  (polyhedron, system of constraints or generators) of highest
  dimension on which the library is operating upon.

- The methods named convex\_hull\_\* and convex\_difference\_\*
  have been renamed poly\_hull\_\* and poly\_difference\_\*.

- All methods named \*\_and\_minimize() now return a Boolean
  flag that is false if the result is empty.

- All method and variable names containing the word "vertex"
  have been replaced by names containing the word "point"
  (some previous uses of the word "vertex" were not formally correct).

- The methods Polyhedron::includes(const Generator&) and
  Polyhedron::satisfies(const Constraint&) have been removed,
  as well as the enumeration GenSys\_Con\_Rel.
  They have been replaced by the new methods
  Polyhedron::relation\_with(const Generator&) and
  Polyhedron::relation\_with(const Constraint&),
  which return values of the new enumeration types
  Relation\_Poly\_Gen and Relation\_Poly\_Con, respectively.

- The method Constraint::coefficient(void) has been renamed
  to Constraint::inhomogeneous\_term(void).

- The methods Polyhedron::widening\_assign() and
  Polyhedron::limited\_widening\_assign() have been renamed
  Polyhedron::H79\_widening\_assign() and
  Polyhedron::limited\_H79\_widening\_assign(), respectively.
  This emphasizes the fact that they implement extensions
  of the widenings introduced in

  ```
  N. Halbwachs.
  Determination Automatique de Relations Lineaires
  Verifiees par les Variables d'un Programme.
  These de 3eme cycle d'informatique,
  Universite scientifique et medicale de Grenoble,
  Grenoble, France, March 1979.
  ```

  and described in

  ```
  N. Halbwachs, Y.-E. Proy, and P. Roumanoff.
  Verification of real-time systems using linear relation analysis.
  Formal Methods in System Design, 11(2):157-185, 1997.
  ```

- The library no longer calls abort(): appropriate exceptions
  are always thrown instead.

### Bugfixes

- Fixed a bug whereby creating a point with a negative denominator
  caused the library to misbehave.

- Fixed a bug in Polyhedron::add\_constraints(ConSys&) whereby
  we could have created constraint systems having rows with
  different capacities.

- Several other bugs have been fixed.

## NEWS for version 0.3 (released on February 26, 2002)

### New Features

- The library has been ported under Libtool: it is now possible
  to build dynamic libraries as well.

- We now use the integer C++ class of GMP to represent the
  coefficients of constraints and generators, instead of our own
  (very much inferior) Integer class.  The drawback is that we
  now require GMP 4.0.1 or higher.

- New methods Polyhedron::convex\_difference\_assign(const Polyhedron&) and
  Polyhedron::convex\_difference\_assign\_and\_minimize(const Polyhedron&).
  They assign to `*this` the convex hull of the set-theoretic difference
  of `*this` and the argument (possibly non minimized or minimized,
  respectively).

- The method Polyhedron::add\_generators(GenSys&) is now lazy,
  i.e., no minimization is performed.  Adding generators and
  minimizing at the same time is provided by the method
  Polyhedron::add\_generators\_and\_minimize(GenSys&).
  These methods now throw an exception if the resulting
  polyhedron would be illegal.

- Some performance improvements.

- Added more test programs.

### Bugfixes

- Fixed Polyhedron::satisfies(const Constraint&) and
  Polyhedron::affine\_image().

- Polyhedron::limited\_widening\_assign(const Polyhedron&, ConSys&)
  was erroneously returning a (random) Boolean: it is now a void
  method.

## NEWS for version 0.2 (released on November 14, 2001)

### New Features

- Massive API changes.  This would not normally be called "a feature",
  but the old API was very wrong in a number of ways.  More API changes
  are to be expected for the next few releases.

- All user-accessible library methods are now guarded by suitable
  sanity checks.  Exception are thrown whenever the library is not
  called in the intended way.

- A SICStus Prolog interface is now available.  It comes with a somewhat
  interesting demo: a toy CLP(Q) interpreter.

- Greatly improved documentation.

### Bugfixes

- Many, many more than we would like to admit.

## NEWS for version 0.1 (released on October 24, 2001)

### New Features

- The library has been released under the GNU General Public License.
