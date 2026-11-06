# Development backlog

These items are not assigned to a release. Check the current implementation,
requirements and tests before starting work. Performance changes need a
concrete workload and comparative measurements; shared-mechanism proposals
need an identified benefit and compatible contracts.

## Correctness and portability

- Maintain a current per-configuration list of uncovered reachable
  `MIP_Problem` behavior using branch and MC/DC coverage results. Add tests
  for missing branches, numerical outcomes and solver states, and keep
  infeasibility justifications separate from reachable coverage gaps.

## Domains and interfaces

- Add the domain of bounded integers.
- Review `time_elapse_assign()` against applications that need a generator
  system instead of an abstract element as its argument.
- Implement the extrapolation operators referenced by `HenzingerH95` and
  `HenzingerPW01`.
- Specify and assess `Polyhedron::envelope_assign(const Polyhedron&)`.
  The likely reference is the envelope of `BemporadFT01`, Section 3: given
  inequality systems C1 and C2, retain the inequalities in their union that
  both operands satisfy. This overapproximates the polyhedral hull; unlike
  weak join, it does not move bounds. Before implementation, choose a
  representation/minimization contract (redundant inequalities can change
  the result), equality handling and NNC semantics, and identify a client
  workload. The original 2003 entry records no mathematical contract.
- Consider implementing weak join (constraint hull) for polyhedra: use the
  constraint directions present in either operand and compute the tightest
  bounds enclosing both operands. Specify the representation, equality and
  NNC contracts, and compare LP-based and generator-based implementations
  on application workloads. See `SankaranarayananCSM06`, Definition 5,
  "Efficient Strongly Relational Polyhedral Analysis" (VMCAI 2006,
  [paper](https://theory.stanford.edu/~sipma/papers/svmcai06.pdf)), and
  `BecchiZ19`, Section 3.2, "Revisiting Polyhedral Analysis for Hybrid Systems"
  (SAS 2019, [paper](https://www.cs.unipr.it/~zaffanella/Papers/PDF/SAS19.pdf)).
- Support strict inequalities in MIP problems.
- Complete recursive `Pointset_Powerset` and `Partially_Reduced_Product`
  support beyond the simple-component boundary documented in
  `README.configure.md`: powerset constraint extraction for product reduction,
  product integer-point queries and geometric-coverage conversions. Validate
  each supported operation and extend binding instantiation/capability selection.
  Conversions among selected nonrecursive products and powersets are exposed.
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
