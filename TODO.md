# Development backlog

These items are not assigned to a release. Check the current implementation,
requirements and tests before starting work. Performance changes need a
concrete workload and comparative measurements; shared-mechanism proposals
need an identified benefit and compatible contracts.

## Domains and interfaces

- Complete recursive `Pointset_Powerset` and
  `Partially_Reduced_Product` support beyond the simple-component
  boundary documented in `README.configure.md`: powerset constraint
  extraction for product reduction, product integer-point queries and
  geometric-coverage conversions. Validate each supported operation
  and extend binding instantiation/capability selection.  Conversions
  among selected nonrecursive products and powersets are exposed.

- Reconsider sharing disjunct representations in thread-safe powersets.
  Compare synchronized access to mutable caches with immutable cache
  snapshots. Check concurrent readers, mutation and exception safety,
  and measure copy cost, reader contention and memory use against
  independent copies.

- Make the interruption stress schedule guarantee that at least one
  request is delivered even under heavy load. Keep the separate
  deterministic request-lifetime tests.

- Evaluate strict-facet matching for NNC H79 widening that can preserve
  more of the common geometry. Verify stabilization, independence from
  representation history and the precision relation to BHRZ03.

- Avoid intermediate overflow in general shape queries and affine
  transfers with bounded coefficients. Include witness-producing BD
  extrema, where the MIP computation can exceed the coefficient range even
  if the requested optimum fits. Compare exact intermediate arithmetic
  with representability checks and a fallback to an exact solver.
  Preserve rounding and report overflow for unrepresentable results.

- Evaluate direct elimination of the overwritten coordinate for copy
  assignments in small bounded shapes. Compare its cost and precision
  with wider working matrices, including pending closure, clipping and
  inconsistent shapes.

- Allow GMP-coefficient and checked-integer-coefficient PPL variants
  to coexist in the same application.

- Evaluate constraint-only projection beyond the bounded
  direct-elimination and exact one-dimensional LP paths, and upper
  bounds beyond the implemented envelope and weak join.
  Assess MIP or parametric linear-programming methods against
  generator-based methods, with explicit precision and complexity
  contracts.

- Add support for "Eventual Linear Ranking Functions"
  [BagnaraM13, LiZF16].

- Design a bounded interchange loader for untrusted input. Give callers
  explicit byte, allocation and computation limits, validate or rebuild
  derived state from the model data, and leave the destination unchanged
  on failure. Consider an opt-in limit for arbitrary-precision numeric
  conversion as part of the same resource policy. Compare caller-selected
  budgets with a fixed allowance for compact exponent syntax. Investigate
  rounding native inputs with near-cancelling mixed-radix scales without
  materializing the full exact fraction.

- Investigate compact storage for zero-column bit matrices so loading an
  empty-row snapshot can defer per-row storage. Preserve the ASCII token
  grammar and independent row mutation. Check indexing, cache validation
  and growth when columns are added.

- Complete native exception cleanup before raising through the Prolog
  adapters. Ciao, XSB and YAP have nonlocal exception paths. Preserve the
  existing exception terms and verify adapters that return from their
  exception-reporting API as well.

## Solvers

- Extend mixed-integer infeasibility presolve to detect incompatibilities
  among several integer equalities, for example by exact lattice reduction.
  Evaluate complete search strategies for unbounded mixed-integer problems.
  Compare their costs and results with the current single-row check, including
  models that combine integer and continuous variables.

- Investigate PIP presolve and branching strategies for integer
  infeasibility that can otherwise keep search running on unbounded
  problems. Compare status and solution trees with exact bounded
  enumeration on finite controls, and preserve the existing deterministic
  work limit.

- Evaluate sparse or lazy handling of dimensions that have no nonzero
  coefficients in `ppl_pips` input. Check parameter and decision-variable
  indexing, output trees and memory use before reconsidering the demo's
  fixed ceiling.

- Recover warm PIP re-solving for constraint additions whose previous
  tableau and solution tree can be updated reliably. Compare retained
  state, including contexts and artificial parameters, with fresh solves
  and independent bounded enumeration. Measure the benefit on repeated
  refinement workloads before choosing when to reuse the state.

- Evaluate a budgeted warm attempt followed by a cold retry when its
  internal budget expires. Carry the caller's weight limit and cancellation
  state across both attempts. Measure the cost of work repeated by the retry
  against solving cold from the start.

## Website

- Reconsider publishing selected third-party material if it serves an
  identified reader need and redistribution rights are documented. Assess
  whether authoritative links suffice and test any affected legacy URLs.

- Evaluate an accessible image zoom control for technical figures.
  Test keyboard operation, focus restoration and a usable fallback when
  JavaScript is disabled.

- Evaluate a Content Security Policy for exported pages. Verify navigation
  and search in the current manuals, StrictDoc and the site search before
  applying any policy to the shared host.
