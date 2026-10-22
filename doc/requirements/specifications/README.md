# Software specifications

Software specifications define interface contracts and link to LLRs using
`Specifies`. See the [authoring conventions](../model/authoring.sdoc) and
[validation rules](../model/validation-rules.sdoc).

## C++ coordinate maps

[Partial_Function](cpp/partial-function.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000001 | Public type, finite-map meaning and valid use |
| PPL-SPEC-000002 | Empty construction |
| PPL-SPEC-000003 | Injective insertion and failure atomicity |
| PPL-SPEC-000004 | Lookup and unchanged output on absence |
| PPL-SPEC-000005 | Empty-codomain query |
| PPL-SPEC-000006 | Largest image and defined empty-query failure |
| PPL-SPEC-000007 | Copying, assignment and owned-storage cleanup |
| PPL-SPEC-000008 | Diagnostic printing and output failures |
| PPL-SPEC-000009 | Move construction and empty source |
| PPL-SPEC-000010 | Move assignment and empty source |

## C++ coordinate types and variables

[C++ coordinate types and variables](cpp/variables.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000011 | Coordinate type and reserved dimension index |
| PPL-SPEC-000012 | Variable value identity and lifetime operations |
| PPL-SPEC-000013 | Variable construction, coordinate queries and bounds |
| PPL-SPEC-000014 | Variable ordering by coordinate identity |
| PPL-SPEC-000015 | Variable exchange and self-exchange |
| PPL-SPEC-000016 | Variable validity and memory accounting |
| PPL-SPEC-000017 | Active Variable formatter and initialized thread state |
| PPL-SPEC-000018 | Variable names, formatter dispatch and output failures |

## C++ coordinate selections

[C++ coordinate selections](cpp/variables-set.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000021 | Public coordinate-index set and value lifecycle |
| PPL-SPEC-000022 | Empty, singleton and inclusive-range construction |
| PPL-SPEC-000023 | Index insertion and inherited ordered-set operations |
| PPL-SPEC-000024 | Coordinate-set dimension and maximum dimension |
| PPL-SPEC-000025 | Inherited set swap and element ownership |
| PPL-SPEC-000026 | Coordinate-set diagnostic output and formatter prerequisites |
| PPL-SPEC-000027 | Reloadable coordinate-set text export |
| PPL-SPEC-000028 | Coordinate-set text loading and partial failure state |
| PPL-SPEC-000029 | Coordinate-set memory estimates |
| PPL-SPEC-000030 | Coordinate-validity checking of raw indices |

## C++ library and thread initialization

[C++ library and thread initialization](cpp/initialization.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000031 | Initialization owners and automatic C++ initialization |
| PPL-SPEC-000032 | Explicit whole-library initialization and finalization |
| PPL-SPEC-000033 | Thread initialization, default state and finalization |
| PPL-SPEC-000034 | Rounding-state exchange during an initialized thread lifetime |

## C++ integral coefficients

[C++ integral coefficients](cpp/coefficients.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000041 | Configured integral coefficient type and return trait |
| PPL-SPEC-000042 | Finite coefficient construction, copying and comparison |
| PPL-SPEC-000043 | Exact ordinary integral coefficient arithmetic |
| PPL-SPEC-000044 | Coefficient quotient and remainder with truncation toward zero |
| PPL-SPEC-000045 | Checked coefficient overflow and result-policy dispatch |
| PPL-SPEC-000046 | Coefficient zero and one constant access |
| PPL-SPEC-000047 | Coefficient constant-stage acquisition and release |
| PPL-SPEC-000048 | Coefficient scaling and truncated division by powers of two |

## C++ integral coefficient helper operations

[C++ integral coefficient helper operations](cpp/integer-helpers.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000051 | Integral coefficient representation access and sign comparison |
| PPL-SPEC-000052 | Coefficient negation and absolute-value assignment |
| PPL-SPEC-000053 | Coefficient remainder assignment and exact division |
| PPL-SPEC-000054 | Coefficient greatest common divisor and least common multiple |
| PPL-SPEC-000055 | Extended integral greatest common divisor |
| PPL-SPEC-000056 | Integral product accumulation and subtraction |
| PPL-SPEC-000057 | Nonnegative integer square-root assignment |
| PPL-SPEC-000058 | Reduction of an integral coefficient pair |
| PPL-SPEC-000059 | Integral parity, additive inverses and extremum assignment |

## C++ affine linear expressions

[C++ affine linear expressions](cpp/linear-expressions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000071 | Affine value, numerical prerequisites and shared zero |
| PPL-SPEC-000072 | Zero, constant, variable and dimensioned construction |
| PPL-SPEC-000073 | Independent assignment, destruction and swapping |
| PPL-SPEC-000074 | Value-preserving representation selection and conversion |
| PPL-SPEC-000075 | Ambient dimension queries and trailing-coordinate resizing |
| PPL-SPEC-000076 | Coefficient access, replacement and zero predicates |
| PPL-SPEC-000077 | Affine addition, subtraction and negation |
| PPL-SPEC-000078 | Integral scalar multiplication and coefficient-wise division |
| PPL-SPEC-000079 | Explicit scaled accumulation, combination and elimination |
| PPL-SPEC-000080 | Coefficient normalization and sign normalization |
| PPL-SPEC-000081 | Ordered iteration of nonzero homogeneous coefficients |
| PPL-SPEC-000082 | Explicit coefficient-coordinate transformations |
| PPL-SPEC-000083 | Reloadable ASCII export and replacement loading |
| PPL-SPEC-000084 | Human-readable affine output and formatter dispatch |
| PPL-SPEC-000085 | Invariant query and memory accounting |

## C++ finite rational numerical operations

[C++ finite rational numerical operations](cpp/rational-arithmetic.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000091 | Exact rational assignment from rational and integral sources |
| PPL-SPEC-000092 | Exact rational assignment of finite native floating-point values |
| PPL-SPEC-000093 | Exact finite rational addition, subtraction, multiplication and division |
| PPL-SPEC-000094 | Rational sign assignments and integral-valued rounding operations |
| PPL-SPEC-000095 | Truncated rational quotient and signed rational remainder |
| PPL-SPEC-000096 | Exact rational operations with powers of two |
| PPL-SPEC-000097 | Exact rational product accumulation and subtraction |
| PPL-SPEC-000098 | Rational canonical-form inspection and coefficient component extraction |
| PPL-SPEC-000099 | Finite rational sign, comparison and numeric classification |

## C++ constraints and constraint systems

[C++ constraints and constraint systems](cpp/constraints.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000101 | Constraint relation meaning and numerical prerequisites |
| PPL-SPEC-000102 | Relational construction from affine operands |
| PPL-SPEC-000103 | Default and shared zero-dimensional constraints |
| PPL-SPEC-000104 | Owned constraint copying, assignment and swapping |
| PPL-SPEC-000105 | Constraint representation conversion |
| PPL-SPEC-000106 | Constraint dimensions and explicit coordinate transformations |
| PPL-SPEC-000107 | Constraint kind, coefficients and borrowed expression access |
| PPL-SPEC-000108 | Exact tautology and inconsistency classification |
| PPL-SPEC-000109 | Semantic equivalence and exact descriptor identity |
| PPL-SPEC-000110 | Conversion of equality congruences to constraints |
| PPL-SPEC-000111 | Reloadable constraint representation |
| PPL-SPEC-000112 | Readable constraint and system output |
| PPL-SPEC-000113 | Constraint and system invariants and memory accounting |
| PPL-SPEC-000114 | Constraint-system conjunction, construction and shared contradiction |
| PPL-SPEC-000115 | Constraint-system owned values and representation conversion |
| PPL-SPEC-000116 | System insertion, dimension adjustment and clearing |
| PPL-SPEC-000117 | System emptiness and retained constraint-kind queries |
| PPL-SPEC-000118 | Read-only forward iteration over nontrivial constraints |
| PPL-SPEC-000119 | Reloadable constraint-system representation |
| PPL-SPEC-000120 | Extracting equality constraints from a congruence system |

## C++ numerical result and rounding protocols

[C++ numerical result and rounding protocols](cpp/numeric-protocols.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000121 | Numerical result classes and relation meanings |
| PPL-SPEC-000122 | Numerical result composition and field extraction |
| PPL-SPEC-000123 | Overflow-sign and storage-representability result queries |
| PPL-SPEC-000124 | Rounding-direction intent, composition and inspection |
| PPL-SPEC-000125 | Inversion of a supported rounding bound direction |
| PPL-SPEC-000126 | Mapping a bound direction to the platform FPU encoding |
| PPL-SPEC-000127 | Internal no-rounding-needed request and result checking |
| PPL-SPEC-000128 | Exception classification of numerical result codes |

## C++ congruences and congruence systems

[C++ congruences and congruence systems](cpp/congruences.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000141 | Affine congruence meaning and valid numerical use |
| PPL-SPEC-000142 | Default congruence and shared zero-dimensional values |
| PPL-SPEC-000143 | Congruence creation from affine operand differences |
| PPL-SPEC-000144 | Equality-constraint conversion and explicit modulus construction |
| PPL-SPEC-000145 | Owned congruence values and representation conversion |
| PPL-SPEC-000146 | Congruence dimensions and coefficient-coordinate transformations |
| PPL-SPEC-000147 | Borrowed congruence coefficients, modulus and expression view |
| PPL-SPEC-000148 | Explicit modulus replacement and multiplicative modulus syntax |
| PPL-SPEC-000149 | Scaling expression and modulus together |
| PPL-SPEC-000150 | Sign, constant-residue and common-factor normalization |
| PPL-SPEC-000151 | Congruence semantic equivalence |
| PPL-SPEC-000152 | Rational affine substitution preimage of a congruence |
| PPL-SPEC-000153 | Reloadable congruence representation |
| PPL-SPEC-000154 | Readable congruence and system output |
| PPL-SPEC-000155 | Congruence and system invariant and memory queries |
| PPL-SPEC-000156 | Congruence-system meaning and construction |
| PPL-SPEC-000157 | Owned congruence systems, storage conversion and descriptor equality |
| PPL-SPEC-000158 | System insertion, ownership transfer and coordinate changes |
| PPL-SPEC-000159 | Filtered system iteration, emptiness and retained row counts |
| PPL-SPEC-000160 | Reloadable congruence-system representation |

## C++ finite integral scalar conversions

[C++ finite integral scalar conversions](cpp/integer-conversions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000161 | Exact conversion between native and checked integral scalars |
| PPL-SPEC-000162 | Exact conversion from an unbounded integer to integral storage |
| PPL-SPEC-000163 | Directed rational-to-integral conversion within range |
| PPL-SPEC-000164 | Truncated rational-to-integral conversion and lazy relation requests |
| PPL-SPEC-000165 | Integral scalar conversion range outcomes |
| PPL-SPEC-000166 | Rational conversion at and beyond integral endpoints |

## Code and test traceability

Use `@satisfies PPL-SPEC-...` in canonical class or member documentation and
`@verifies PPL-SPEC-...` in documentation of the tests that check the described
behavior. Canonical implementation annotations are in the corresponding
type and function documentation. Coordinate-map tests are in
`tests/partialfunction1.cc`, `tests/partialfunction2.cc` and the installed-header
client `tests/partialfunction3.cc`. Coordinate and variable tests are in
`tests/variable1.cc`, `tests/variable2.cc`, `tests/variablesset1.cc` and
`tests/variablesset2.cc`. Initialization tests are in
`tests/initialization1.cc`, `tests/initialization2.cc` and
`tests/initialization2_aux.cc`; `tests/initialization3.cc` checks rollback and
retry after initialization failure. The `initialization4` executable combines
those checks with `tests/initialization4.cc` to force failure after native
rounding initialization. Both failure-injection executables link statically
and are enabled when static libraries are built. The installed-header client
`tests/coordinates1.cc` exercises automatic and explicit initialization modes
through `make installcheck`. Coefficient contracts are checked by
`tests/coefficient2.cc`, with existing constant-lifetime checks in
`tests/coefficient1.cc` and the installed-header client
`tests/coefficient3.cc`. Integral helper operations are checked by
`tests/coefficient4.cc`. Linear-expression contracts are checked by
`tests/linearexpressionspec1.cc` and `tests/linearexpressionbranches1.cc`,
the arithmetic regression suite
`tests/linearexpression1.cc`, and the installed-header client
`tests/linearexpressionpublic1.cc`. Static-library allocation-failure checks
are in `tests/linearexpressionfailure1.cc`. The generic integer and numeric-input
regressions are in `tests/checkedint1.cc` and `tests/numberinput1.cc`.
Finite rational operations are checked by `tests/rationalnumerics1.cc`;
result and rounding protocols are checked by `tests/numericprotocols1.cc`.
Directed integral conversions are checked by `tests/integerconversionspec1.cc`.
Constraint and constraint-system operations are checked by
`tests/constraintspec1.cc` and the installed-header client
`tests/constraintpublic1.cc`. Congruence and congruence-system operations are
checked by `tests/congruencespec1.cc` and the installed-header client
`tests/congruencepublic1.cc`.
`SOURCE` fields record provenance; Doxygen generates the reverse associations
from the annotations. Requirement definitions remain in StrictDoc.

## Doxygen publication

1. Export the complete StrictDoc tree as described in the
   [requirements README](../README.md#export).
2. Prepare a Doxygen external-requirements XML tagfile containing only
   `SW_SPEC` nodes. Each `compound` has `kind="requirement"`, the exact UID in
   `id`, the title in `title`, and `index.html` in `filename`.
3. Set `TAGFILES` to that tagfile and the destination StrictDoc HTML root:

   ```text
   TAGFILES = /path/to/requirements.tag=/path/to/strictdoc/html
   GENERATE_REQUIREMENTS = YES
   EXTRACT_ANON_NSPACES = YES
   EXTRACT_STATIC = YES
   SOURCE_BROWSER = YES
   MACRO_EXPANSION = YES
   MARKDOWN_SUPPORT = YES
   EXPAND_ONLY_PREDEF = YES
   EXPAND_AS_DEFINED = PPL_OUTPUT_DECLARATIONS PPL_OUTPUT_DEFINITIONS
   ```

4. Include the declaration header, inline and template definitions, non-inline implementation
   and associated test sources in Doxygen's `INPUT`, together with
   `src/globals_defs.hh` for the output declaration and definition macros.
   Retain the project's documentation groups and referenced manual sections.
   Match preprocessing to the
   documented configuration, including `PPL_THREAD_SAFE` for thread-safe builds
   and the selected assertion regime, then run Doxygen.

Doxygen appends the UID fragment and links to StrictDoc's
`index.html#PPL-SPEC-...` resolver, so moving a specification does not change
its destination. The native StrictDoc 0.30.3 Doxygen export uses file compounds
and does not provide the external-requirements schema above. Keep generated
tagfiles and HTML outside the source checkout.

Check the imported IDs, reverse associations, source navigation and UID
destinations under the [traceability validation rules](../model/validation-rules.sdoc).
Doxygen's satisfied and verified indicators report associations, not execution
results or acceptance of verification evidence. See the
[Doxygen requirements manual](https://www.doxygen.nl/manual/requirements.html).
