# Development backlog

These items are not assigned to a release. Check the current implementation,
requirements and tests before starting work. Performance changes need a
concrete workload and comparative measurements; shared-mechanism proposals
need an identified benefit and compatible contracts.

## Correctness and portability

- Compare the existing affine image and preimage contracts across domains
  for consistent relations, argument conditions and source entry-value
  semantics. Document intentional differences in precision and supported
  arithmetic, and correct unintended inconsistencies.
- Complete the supported configuration matrix for interfaced interval domains,
  identifying boundary types, checked-number policies and exported bindings.
  Add tests for missing supported combinations and document arithmetic
  restrictions.
- Consolidate the user-facing guarantees and remaining restrictions of
  `--enable-thread-safe`. Map those guarantees to existing concurrency tests
  and add tests for uncovered supported behavior.
- Complete configuration coverage for numerical backends without IEEE
  inexact-flag observation. Identify which tests exercise unavailable-status
  paths, add missing profile tests and document result-relation restrictions.
  Distinguish unavailable observation from unavailable FPU control.
- Define and complete a checklist for the remaining multistep numerical
  source/destination aliasing audit, building on existing borrowed-input
  regressions. Check source entry-value semantics for each supported aliasing
  case and add regression tests for newly identified gaps.
- Maintain a current per-configuration list of uncovered reachable
  `MIP_Problem` behavior using branch and MC/DC coverage results. Add tests
  for missing branches, numerical outcomes and solver states, and keep
  infeasibility justifications separate from reachable coverage gaps.
- Complete target-specific reproduction of outstanding downstream test/link
  failures and validate upstream fixes in downstream package rebuilds. Record
  the target, toolchain, configuration and remaining omissions.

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
