# Development backlog

These items are not assigned to a release. Check the current implementation,
requirements and tests before starting work. Performance changes need a
concrete workload and comparative measurements; shared-mechanism proposals
need an identified benefit and compatible contracts.

## Correctness and portability

- Review the consistency of `*affine*image()` specifications across domains,
  retaining intentional differences in precision and supported arithmetic.
- Review the checked-number policies used by interfaced interval domains;
  extend their tests and document the supported configurations.
- Document the guarantees and remaining restrictions of `--enable-thread-safe`,
  and extend concurrency tests where coverage is missing.
- Review numerical profiles on systems without the IEEE inexact flag and
  document or test the remaining restrictions.
- Audit multistep numerical updates for source/destination aliasing. Preserve
  every source's entry value when an earlier update could overwrite a later
  input, and add regression tests for the affected operations.
- Measure coverage of reachable `MIP_Problem` behavior and add tests for
  uncovered branches, numerical outcomes and solver states.
- Reproduce reported downstream test/link failures on the affected targets
  and validate upstream packaging fixes in downstream rebuilds.

## Domains and interfaces

- Add the domain of bounded integers.
- Review `time_elapse_assign()` against applications that need a generator
  system instead of an abstract element as its argument.
- Implement the extrapolation operators referenced by `HenzingerH95` and
  `HenzingerPW01`.
- Implement `Polyhedron::envelope_assign(const Polyhedron&)`.
- Support strict inequalities in MIP problems.
- Audit the supported combinations of nested `Pointset_Powerset` and
  `Partially_Reduced_Product` domains. Fill identified operation and test gaps,
  and expose the corresponding functionality through the selected C, Java,
  OCaml and Prolog interfaces.
- Allow GMP-coefficient and checked-integer-coefficient PPL variants to coexist
  in the same application.
- Extend integer-convex-hull approximations with useful cutting-plane methods,
  beyond the existing integer-point tightening operations. Consider Gomory and
  Chvatal cuts and Andersen--Cornuejols reduce-and-split cuts; see
  `NemhauserW88` in the bibliography.
- Consider constraint-only methods for projections and upper bounds using
  the MIP solver, with explicit precision and complexity contracts.
- Add Minkowski addition. The existing reference is K. Fukuda,
  "From the zonotope construction to the Minkowski addition of convex
  polytopes", *J. Symbolic Comput.*, 38(4):1261--1272, 2004.

## Performance investigations

- Profile `Polyhedron::expand_space_dimension()` with many replicas and
  relevant constraints before choosing an optimization. Coordinate folding
  already reuses the original generator system and batches multiple images.
- Measure the copy and intersection costs of `Polyhedron::is_disjoint_from()`
  and compare any proposed shortcut across separated and overlapping inputs.
- Measure small-constant checked assignment using the existing `assign_r`
  interface before adding a fast path. Preserve the admitted values,
  exactness requests and result-policy semantics.

## Shared mechanisms and build support

- Assess a generic implementation of widening with tokens while preserving
  each operator's convergence conditions and token behavior.
- Assess shared status-class mechanisms where behavior is duplicated,
  preserving domain-specific flags, invariants and serialization contracts.
- Assess whether a constrained swap helper offers a benefit over the existing
  generic and type-specific swaps, preserving ADL, constant-time ownership
  exchange and `noexcept` guarantees.
- Extend silent mode to the remaining custom Automake rules.
