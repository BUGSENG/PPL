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
  conversion as part of the same resource policy.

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

- Recover warm PIP re-solving for constraint additions whose previous
  tableau and solution tree can be updated reliably. Compare retained
  state, including contexts and artificial parameters, with fresh solves
  and independent bounded enumeration. Measure the benefit on repeated
  refinement workloads before choosing when to reuse the state.

- Evaluate a budgeted warm attempt followed by a cold retry when its
  internal budget expires. Carry the caller's weight limit and cancellation
  state across both attempts. Measure the cost of work repeated by the retry
  against solving cold from the start.
