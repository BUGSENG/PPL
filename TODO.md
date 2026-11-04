# Enhancements

These enhancements are not assigned to a release. Review each item against
the current implementation, requirements and tests before starting work.

- Make all the \*affine\*image() methods uniform as far as the
  specification is concerned.
- Add the domain of bounded integers.
- Intervals are best instantiated with checked numbers with
  particular policies: review all the interfaced boxes,
  augment the testsuite, and update the documentation.
- Review and document the guarantees and remaining restrictions of
  --enable-thread-safe; extend concurrency tests where coverage is missing.
- Modify the Makefile.am's to extend silent mode to our own rules.
- Reproduce reported downstream test/link failures on the affected targets
  and validate upstream packaging fixes in downstream rebuilds.
- Enhance the support for systems not providing support for the IEEE
  inexact flag.
- Ensure the tests in tests/MIP\_Problem/\* cover every line of
  code in MIP\_Problem.\*.
- Suppose we want to sum three numbers, and suppose we do it by

  ```
  add(T& to, const T& x, const T& y, const T& z) {
    add(to, x, y);
    add(to, to, z);
  }
  ```

  Now suppose that &to == &z, so that we compute the wrong result.
  Perform a code audit to ensure that the above situation never happens.
  In order to ensure that, ensure that the following rule (to be added
  to STANDARDS.md) is always obeyed:

    if an argument of type T and passed by reference is changed,
    after the change no argument of type U and passed by const or
    non-const reference should be read unless U is incompatible with T
    or we are otherwise 100% sure that the changed argument and the
    argument that is read afterward are not aliases (in the latter
    case an assert(&to != &z) shall be added).
- Add a "quick assign" function to checked numbers that allows
  to efficiently assign small integer constants (like those in
  the range [-2, 2]) that are guaranteed not to cause any
  rounding or overflow problems.
- Consider whether or not our interface for method time\_elapse\_assign()
  is the one needed by users: in particular, see if it should take as
  an argument a generator system, instead of an abstract element.
- Consolidate the existing `widening with tokens` implementations into
  a generic implementation.
- Implement the extrapolation operators defined in HenzingerH95
  and HenzingerPW01.
- Implement void Polyhedron::envelope\_assign(const Polyhedron& y).
- Provide support for strict inequalities in MIP problems.
- Pointset\_Powerset and Partially\_Reduced\_Product domains:
  Improve and add to the existing methods for the powerset and product domains
  so that they can be subdomains of themselves and of each other;
  tidy the tests directories for these domains and ensure the code
  with all likely instantiations is fully tested;
  add the same functionality to the C, Java, OCaml and Prolog interfaces.
- Find a way to let the GMP and checked-int versions of the PPL coexist
  so as to allow using them in the same application.
- Provide methods computing approximations of the integer convex hull
  of semantic domains for the case where we are only interested in integral
  solutions (as is the case, e.g., in many program analyses).  Then
  cutting-plane methods (Gomory, Chvatal, ...) allow to shrink polyhedra
  still not losing any integral solution.
  See http://bugseng.com/products/ppl/Documentation/bibliography#NemhauserW88
  Check the work by Kent Andersen and Gerard Cornuejols on
  reduce-and-split cuts.
- Consider the addition of "constraint-only" methods (e.g., computing
  projections and upper bounds using the MIP solver).
- In the OK() methods, instead of having all those #ifndef NDEBUG,
  it is probably worthwhile to use a suitable defined `barf` stream
  that does the right thing.
- Using C++20 concepts it is possible to define all the swap functions
  "automatically".  Consider whether it is worth doing it.
- Provide a single, generic implementation to replace all our status
  classes.
- Provide optimized implementations of Polyhedron::expand\_space\_dimension()
  and Polyhedron::fold\_space\_dimensions().
- Add an implementation of Minkowski addition.  Check the algorithm
  described in

```
K. Fukuda.
From the zonotope construction to the Minkowski addition
of convex polytopes.
J. Symbolic Comput., 38(4):1261-1272, 2004.
```

## Efficiency Issues

- There must be a more efficient way to implement
  bool Polyhedron::is\_disjoint\_from(const Polyhedron&).
- There must be a more efficient way to compute convex differences.
- Provide a better implementation of computing squares in MIP\_Problem's
  steepest-edge to avoid big numbers.
