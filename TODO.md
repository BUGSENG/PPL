# Development backlog

These items are not assigned to a release. Check the current implementation,
requirements and tests before starting work. Performance changes need a
concrete workload and comparative measurements; shared-mechanism proposals
need an identified benefit and compatible contracts.

## Domains and interfaces

- Add the domain of bounded integers.
- Complete general optimization over strict mixed-integer systems, with explicit
  attained/unattained bound and witness semantics. Closing the feasible set
  can introduce infeasible integer layers, so closure alone is
  insufficient for optimizing the original open mixed-integer problem.
- Complete recursive `Pointset_Powerset` and `Partially_Reduced_Product`
  support beyond the simple-component boundary documented in
  `README.configure.md`: powerset constraint extraction for product reduction,
  product integer-point queries and geometric-coverage conversions. Validate
  each supported operation and extend binding instantiation/capability selection.
  Conversions among selected nonrecursive products and powersets are exposed.
- Allow GMP-coefficient and checked-integer-coefficient PPL variants to coexist
  in the same application.
- Evaluate constraint-only projection beyond the bounded direct-elimination
  cases, and upper bounds beyond the implemented envelope and weak join.
  Assess MIP or parametric linear-programming methods against generator-based
  methods, with explicit precision and complexity contracts.
