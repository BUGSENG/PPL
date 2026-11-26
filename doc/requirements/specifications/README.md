# Software specifications

Software specifications define interface contracts and link to LLRs using
`Specifies`. See the [authoring conventions](../model/authoring.sdoc) and
[validation rules](../model/validation-rules.sdoc).

## C++ coordinate maps

[Partial_Function](cpp/partial-function.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000001 | Public partial coordinate-map type and valid use |
| PPL-SPEC-000002 | Empty partial-map construction |
| PPL-SPEC-000003 | Injective insertion and failure atomicity |
| PPL-SPEC-000004 | Exact partial-map lookup and unchanged absent output |
| PPL-SPEC-000005 | Exact empty-codomain query |
| PPL-SPEC-000006 | Largest image and defined empty-map failure |
| PPL-SPEC-000007 | Independent copies, assignment and owned-storage cleanup |
| PPL-SPEC-000008 | Coordinate-map diagnostic printing and output failures |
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
| PPL-SPEC-001733 | Interruptible thread registration and request lifetime |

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
| PPL-SPEC-001727 | Checked arithmetic specialization forwarding |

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
| [PPL-SPEC-001656](cpp/congruences.sdoc) | Common-modulus normalization of congruence systems |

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

## C++ generators and generator systems

[C++ generators and generator systems](cpp/generators.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000181 | Generator kinds and numerical prerequisites |
| PPL-SPEC-000182 | Construction of nonzero lines and rays |
| PPL-SPEC-000183 | Construction of rational points and closure points |
| PPL-SPEC-000184 | Default generator and shared zero-dimensional origins |
| PPL-SPEC-000185 | Owned generator copying, assignment and swapping |
| PPL-SPEC-000186 | Generator representation conversion |
| PPL-SPEC-000187 | Generator dimensions and dimensioned copying |
| PPL-SPEC-000188 | Generator coordinate permutation and zero insertion |
| PPL-SPEC-000189 | Removing generator coordinates and collapsed directions |
| PPL-SPEC-000190 | Generator type, coefficients, divisor and borrowed expression |
| PPL-SPEC-000191 | Geometric equivalence and stored generator identity |
| PPL-SPEC-000192 | Reloadable generator representation |
| PPL-SPEC-000193 | Readable generator, type and system output |
| PPL-SPEC-000194 | Generator and system invariants and memory accounting |
| PPL-SPEC-000195 | Generator-system hull meaning and construction |
| PPL-SPEC-000196 | Owned generator systems and storage conversion |
| PPL-SPEC-000197 | Generator insertion and coefficient ownership transfer |
| PPL-SPEC-000198 | System dimensions, coordinate truncation and container emptiness |
| PPL-SPEC-000199 | Read-only forward iteration over public generators |
| PPL-SPEC-000200 | Reloadable generator-system representation |

## C++ finite integer and rational conversion to native floating point

[C++ finite integer and rational conversion to native floating point](cpp/floating-conversions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000201 | Supported exact integer and rational conversion to native floating storage |
| PPL-SPEC-000202 | Directed conversion to adjacent finite normal floating-point bounds |
| PPL-SPEC-000203 | Directed conversion in the subnormal and underflow range |
| PPL-SPEC-000204 | Delegated and exactness requests for floating-point conversion |
| PPL-SPEC-000205 | Floating conversion overflow thresholds and computed-value classes |

## C++ grid generators and grid-generator systems

[C++ grid generators and grid-generator systems](cpp/grid-generators.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000221 | Grid-generator values and integer versus continuous displacement |
| PPL-SPEC-000222 | Construction of nonzero grid-line directions |
| PPL-SPEC-000223 | Exact rational parameter construction including zero steps |
| PPL-SPEC-000224 | Rational grid-point construction, defaults and shared origin |
| PPL-SPEC-000225 | Owned grid-generator copying, assignment and swaps |
| PPL-SPEC-000226 | Grid-generator storage conversion |
| PPL-SPEC-000227 | Grid-generator dimensions and coordinate removal |
| PPL-SPEC-000228 | Grid-generator coordinate permutation and zero insertion |
| PPL-SPEC-000229 | Grid-generator kind, coefficient, divisor and expression queries |
| PPL-SPEC-000230 | Explicit replacement of a rational generator divisor |
| PPL-SPEC-000231 | Value-preserving scaling to a common positive divisor |
| PPL-SPEC-000232 | Grid-generator equivalence and stored identity |
| PPL-SPEC-000233 | Reloadable grid-generator representation |
| PPL-SPEC-000234 | Readable grid-generator, kind and system output |
| PPL-SPEC-000235 | Grid-generator-system integer-affine span and construction |
| PPL-SPEC-000236 | Owned grid-generator systems and representation comparison |
| PPL-SPEC-000237 | Grid-generator insertion, zero steps and ownership transfer |
| PPL-SPEC-000238 | System dimensions, row-kind counts and read-only iteration |
| PPL-SPEC-000239 | Grid-generator and system invariants and memory queries |
| PPL-SPEC-000240 | Reloadable grid-generator-system representation |

## C++ finite native floating-to-integral conversion

[C++ finite native floating-to-integral conversion](cpp/floating-to-integer.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000241 | Supported finite native floating-to-integral scalar conversion |
| PPL-SPEC-000242 | Directed finite floating-to-integral rounding within range |
| PPL-SPEC-000243 | Delegated floating-to-integral truncation and exactness requests |
| PPL-SPEC-000244 | Floating-to-integral range detection and reusable destinations |

## C++ finite scalar conversions to unbounded integer storage

[C++ finite scalar conversions to unbounded integer storage](cpp/unbounded-integer-conversions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000261 | Exact native integral and unbounded integer assignment to mpz storage |
| PPL-SPEC-000262 | Directed canonical rational conversion to an unbounded integer |
| PPL-SPEC-000263 | Delegated and exactness rational conversion to an unbounded integer |
| PPL-SPEC-000264 | Directed finite native floating-point conversion to mpz storage |
| PPL-SPEC-000265 | Delegated finite floating-point conversion and exactness into mpz storage |
| PPL-SPEC-001196 | Finite native floating-point placement construction of an unbounded integer |

## Internal C++ coefficient rows

[Internal C++ coefficient rows](cpp/row-storage.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000281 | Internal coefficient-row values and valid use |
| PPL-SPEC-000282 | Dense zero construction, size and reserved capacity |
| PPL-SPEC-000283 | Sparse zero construction and storage limits |
| PPL-SPEC-000284 | Owning row copies, sized copies and storage conversion |
| PPL-SPEC-000285 | Row assignment, whole-row swaps and destruction |
| PPL-SPEC-000286 | Dense resizing and reuse of reserved storage |
| PPL-SPEC-000287 | Sparse resizing and removal of trailing stored positions |
| PPL-SPEC-000288 | Indexed coefficient access and borrowed values |
| PPL-SPEC-000289 | Dense row iterator positions and bidirectional traversal |
| PPL-SPEC-000290 | Sparse stored-entry traversal and cached end references |
| PPL-SPEC-000291 | Indexed row search, lower bounds and hint independence |
| PPL-SPEC-000292 | Insertion and replacement with argument-value independence |
| PPL-SPEC-000293 | Reset and clear preserve logical size |
| PPL-SPEC-000294 | Coordinate insertion and deletion preserve coefficient association |
| PPL-SPEC-000295 | Coefficient swaps and constrained sparse key relocation |
| PPL-SPEC-000296 | GCD normalization of raw coefficient vectors |
| PPL-SPEC-000297 | Support-aware callback combinations |
| PPL-SPEC-000298 | Whole-row linear combinations across row storage |
| PPL-SPEC-000299 | Range-limited linear combinations preserve outside coordinates |
| PPL-SPEC-000300 | Row equality compares complete logical vectors |
| PPL-SPEC-000301 | Dense-row ASCII export and reload |
| PPL-SPEC-000302 | Sparse-row ASCII export, stored entries and validation |
| PPL-SPEC-000303 | Row invariants and memory-accounting queries |

## C++ native floating-point classification and special values

[C++ native floating-point classification and special values](cpp/floating-classification.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000321 | Native floating-point NaN and infinity predicates |
| PPL-SPEC-000322 | Selective classification of native floating-point checked values |
| PPL-SPEC-000323 | Native floating-point extended integrality and quiet-NaN rejection |
| PPL-SPEC-000324 | Typed special-value assignment to native floating-point storage |

## Internal C++ coefficient matrices

[Internal C++ coefficient matrices](cpp/matrices.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000361 | Internal rectangular coefficient matrices and valid use |
| PPL-SPEC-000362 | Zero-filled square and rectangular matrix construction |
| PPL-SPEC-000363 | Owning matrix copies, assignment and whole-matrix swaps |
| PPL-SPEC-000364 | Matrix shape, row capacity and reservation |
| PPL-SPEC-000365 | Matrix resizing, prefix preservation and clear |
| PPL-SPEC-000366 | Appending zero rows and columns |
| PPL-SPEC-000367 | Copy-appending a row with source independence |
| PPL-SPEC-000368 | Recycling an external row into a matrix |
| PPL-SPEC-000369 | Removing contiguous or trailing matrix rows |
| PPL-SPEC-000370 | Inserting and removing matrix columns |
| PPL-SPEC-000371 | Column swaps and encoded nonzero-index permutation cycles |
| PPL-SPEC-000372 | Borrowed matrix rows and row-sequence iterators |
| PPL-SPEC-000373 | Matrix equality includes both dimensions and every entry |
| PPL-SPEC-000374 | Matrix ASCII reload validates rectangular row sizes |
| PPL-SPEC-000375 | Matrix rectangularity inspection and memory accounting |

## C++ finite native floating-point unary operations and comparisons

[C++ finite native floating-point unary operations and comparisons](cpp/floating-unary.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000325 | Finite native floating-point floor, ceiling and truncation |
| PPL-SPEC-000326 | Exact finite native floating-point negation and absolute value |
| PPL-SPEC-000327 | Sign of a finite native floating-point value |
| PPL-SPEC-000328 | Ordered comparison of finite native floating-point values |

## C++ native scalar conversions to floating point

[C++ native scalar conversions to floating point](cpp/native-floating-conversions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000341 | Directed native integral conversion to native floating-point storage |
| PPL-SPEC-000342 | Delegated and exactness native integral conversion to native floating point |
| PPL-SPEC-000343 | Exact native floating-point assignment to the same or a wider native format |
| PPL-SPEC-000344 | Directed narrowing between finite native floating-point formats |
| PPL-SPEC-000345 | Delegated and exactness native floating-point narrowing |
| PPL-SPEC-000346 | Range limits in conversion of finite native scalars to floating point |

## Internal C++ geometric-row systems

[Internal C++ geometric-row systems](cpp/linear-systems.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000401 | Internal geometric-row sequences and valid bookkeeping |
| PPL-SPEC-000402 | Empty system construction with explicit topology and dimension |
| PPL-SPEC-000403 | Owning copies with explicit pending-row policy |
| PPL-SPEC-000404 | Assignment, swaps and lifecycle of linear-system owners |
| PPL-SPEC-000405 | Row representation conversion |
| PPL-SPEC-000406 | System extent, row access and read-only traversal |
| PPL-SPEC-000407 | Pending-boundary queries and explicit status changes |
| PPL-SPEC-000408 | Sorted-prefix certificates and actual ordering inspection |
| PPL-SPEC-000409 | Inserting a processed row with dimension alignment |
| PPL-SPEC-000410 | Appending pending rows without certifying their order |
| PPL-SPEC-000411 | Copying and recycling whole system row sequences |
| PPL-SPEC-000412 | Removing individual, trailing and same-status row ranges |
| PPL-SPEC-000413 | Ordered-index row removal preserves survivor sequence |
| PPL-SPEC-000414 | System dimension changes and coordinate removal |
| PPL-SPEC-000415 | Shared coordinate swaps, cycles and zero insertion |
| PPL-SPEC-000416 | Topology queries and hidden-epsilon layout conversion |
| PPL-SPEC-000417 | Reinterpreting a coordinate as the epsilon field and back |
| PPL-SPEC-000418 | Row-wise normalization and certificate invalidation |
| PPL-SPEC-000419 | Sorting processed prefixes or single-status row windows |
| PPL-SPEC-000420 | Pending-row sorting and duplicates already in the prefix |
| PPL-SPEC-000421 | Merging sorted processed systems |
| PPL-SPEC-000422 | Internal sequence equality and bookkeeping scope |
| PPL-SPEC-000423 | Reloadable linear-system metadata and row sequences |
| PPL-SPEC-000424 | Linear-system invariants, accounting and clear state |

## Internal C++ finite bit-set rows

[Internal C++ finite bit-set rows](cpp/bit-rows.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000441 | Finite bit-set row values and valid use |
| PPL-SPEC-000442 | Empty construction, owned copying and bit-row lifetime |
| PPL-SPEC-000443 | Individual bit membership, insertion and removal |
| PPL-SPEC-000444 | Bit prefixes, suffix removal and complete clearing |
| PPL-SPEC-000445 | Set union, intersection and difference with aliased operands |
| PPL-SPEC-000446 | Ordered bit traversal, cardinality and absence |
| PPL-SPEC-000447 | Bit-set equality and inclusion predicates |
| PPL-SPEC-000448 | Least-significant differing-position total order |
| PPL-SPEC-000449 | Bit-row owner exchange and vector element exchange |
| PPL-SPEC-000450 | Bit-row validity and allocated-memory accounting |
| [PPL-SPEC-001648](cpp/bit-rows.sdoc) | Translation of bit-row member positions |

## C++ finite native floating-point binary arithmetic

[C++ finite native floating-point binary arithmetic](cpp/floating-arithmetic.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000481 | Finite native floating-point addition and subtraction |
| PPL-SPEC-000482 | Finite native floating-point multiplication |
| PPL-SPEC-000483 | Finite native floating-point division by a nonzero value |
| PPL-SPEC-000484 | Rounding, result classes and state for finite native binary arithmetic |

## C++ native and rational square roots

[C++ native and rational square roots](cpp/square-roots.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000501 | Directed and delegated square root of a finite native value |
| PPL-SPEC-000502 | Finite rational square root at the selected irrational precision |
| PPL-SPEC-000503 | Selection and ownership of irrational rational precision |

## C++ finite native operations with powers of two

[C++ finite native operations with powers of two](cpp/floating-dyadics.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000504 | Finite native addition and subtraction of a power of two |
| PPL-SPEC-000505 | Finite native multiplication and division by a power of two |

## Internal C++ equality, line and saturation algorithms

[Internal C++ equality, line and saturation algorithms](cpp/linear-system-algorithms.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000425 | Forward elimination and augmented equality/line rank |
| PPL-SPEC-000426 | Back substitution through a triangular nonconstant basis |
| PPL-SPEC-000427 | Simplification of equality and line subsystems |
| PPL-SPEC-000428 | Sorting rows together with their saturation records |
| PPL-SPEC-000429 | Adding processed rows for new coordinate axes |
| PPL-SPEC-001649 | Sparse equality and line pivot selection |

## Internal rectangular bit matrices

[Internal rectangular bit matrices](cpp/bit-matrices.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000461 | Rectangular Boolean values and valid internal use |
| PPL-SPEC-000462 | Empty and explicitly shaped construction and extent queries |
| PPL-SPEC-000463 | Owned copies, assignment, exchange and lifetime |
| PPL-SPEC-000464 | Borrowed indexed row access |
| PPL-SPEC-000465 | General resizing preserves the common rectangle |
| PPL-SPEC-000466 | Trailing removal and clearing |
| PPL-SPEC-000467 | Transposition and transposed assignment |
| PPL-SPEC-000468 | Row sorting and duplicate elimination |
| PPL-SPEC-000469 | Membership in a sorted row sequence |
| PPL-SPEC-000470 | Recycled row insertion transfers ownership |
| PPL-SPEC-000471 | Matrix equality includes both extents and all entries |
| PPL-SPEC-000472 | ASCII representation and loading |
| PPL-SPEC-000473 | Invariant, ordering and allocated-memory queries |

## C++ geometric relation assertion values

[C++ geometric relation assertion values](cpp/relation-values.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000541 | Constraint-relation assertion values and named factories |
| PPL-SPEC-000542 | Constraint-relation value copying and lifetime |
| PPL-SPEC-000543 | Constraint-relation conjunction, subtraction and implication |
| PPL-SPEC-000544 | Constraint-relation flag encoding and validity |
| PPL-SPEC-000545 | Constraint-relation textual output and stream failures |
| PPL-SPEC-000546 | Generator-relation assertion values and named factories |
| PPL-SPEC-000547 | Generator-relation value copying and lifetime |
| PPL-SPEC-000548 | Generator-relation conjunction, subtraction and implication |
| PPL-SPEC-000549 | Generator-relation flag encoding and validity |
| PPL-SPEC-000550 | Generator-relation textual output and stream failures |

## C++ finite native floating quotient and residues

[C++ finite native floating quotient and residues](cpp/floating-residues.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000506 | Truncated native floating quotient before storage rounding |
| PPL-SPEC-000507 | Exact truncating remainder of finite native floating values |
| PPL-SPEC-000508 | Exact centered native residue modulo a power of two |
| PPL-SPEC-000509 | Rounded nonnegative native residue modulo a power of two |

## Internal indirect sorting and ownership-preserving swaps

[Internal indirect sorting and ownership-preserving swaps](cpp/swapping-sort.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000531 | Borrowed offset adapter for ordering comparisons |
| PPL-SPEC-000532 | Borrowed offset adapter for equality comparisons |
| PPL-SPEC-000533 | Single-container indexed swapping |
| PPL-SPEC-000534 | Paired indexed swaps preserve associations |
| PPL-SPEC-000535 | Indirect sorting establishes a distinct prefix without resizing |
| PPL-SPEC-000536 | Indirect-sort failure and cooperative interruption states |

## Internal augmented scalar products

[Internal augmented scalar products](cpp/scalar-products.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000561 | Augmented coefficient products and numerical prerequisites |
| PPL-SPEC-000562 | Full expression and polyhedral descriptor products |
| PPL-SPEC-000563 | Grid products exclude the hidden parameter divisor |
| PPL-SPEC-000564 | Reduced products omit the first epsilon slot |
| PPL-SPEC-000565 | Homogeneous products omit constants and grid metadata |
| PPL-SPEC-000566 | Topology-selected scalar-product sign objects |
| PPL-SPEC-000567 | Expression coefficient-range scalar products |

## Internal swapping-vector row storage

[Internal swapping-vector row storage](cpp/swapping-vectors.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000581 | Owned element sequence and valid swapping-vector use |
| PPL-SPEC-000582 | Empty, default-element and fill construction |
| PPL-SPEC-000583 | Implicit copies, moves and destruction preserve element ownership |
| PPL-SPEC-000584 | Size, capacity, borrowed elements and iterator range |
| PPL-SPEC-000585 | Reservation transfers element owners and preserves the sequence |
| PPL-SPEC-000586 | Resizing retains the prefix and initializes added elements |
| PPL-SPEC-000587 | Appending copies the argument value and popping removes the suffix |
| PPL-SPEC-000588 | Single-element erase preserves survivor order and ownership |
| PPL-SPEC-000589 | Range erase preserves the ordered complement |
| PPL-SPEC-000590 | Clearing retains capacity and swaps exchange complete owners |
| PPL-SPEC-000591 | Allocated-memory accounting includes spare slots and live payloads |
| PPL-SPEC-000592 | Recoverable element-construction failures preserve surviving owners |

## C++ unbounded integer named arithmetic

[C++ unbounded integer named arithmetic](cpp/unbounded-integer-arithmetic.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000511 | Exact named arithmetic on unbounded integer storage |
| PPL-SPEC-000512 | Exact unbounded integer product accumulation |
| PPL-SPEC-000513 | Directed unbounded integer division and explicit delegated convention |
| PPL-SPEC-000514 | Exact truncated unbounded integer quotient and remainder |
| PPL-SPEC-000515 | Unbounded integer arithmetic with powers of two |
| PPL-SPEC-000516 | Exact centered and nonnegative unbounded integer residues |

## C++ unbounded integer divisors and square roots

[C++ unbounded integer divisors and square roots](cpp/unbounded-integer-functions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000517 | Exact unbounded integer greatest common divisor and least common multiple |
| PPL-SPEC-000518 | Exact unbounded integer Bezout coefficients |
| PPL-SPEC-000519 | Directed unbounded integer square roots |

## C++ finite native floating product accumulation

[C++ finite native floating product accumulation](cpp/floating-accumulation.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000521 | Finite native floating addition of an accumulated product |
| PPL-SPEC-000522 | Finite native floating subtraction of an accumulated product |
| PPL-SPEC-000523 | Configured native accumulation precision and truthful result relations |

## Internal coefficient-tree ownership, traversal and lookup

[Internal coefficient-tree ownership, traversal and lookup](cpp/co-tree.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000601 | Ordered coefficient-map values and valid tree use |
| PPL-SPEC-000602 | Empty construction, entry counts and supported count limit |
| PPL-SPEC-000603 | Independent copying, assignment and destruction |
| PPL-SPEC-000604 | Construction from a counted increasing-key input sequence |
| PPL-SPEC-000605 | Clearing and swapping complete tree owners |
| PPL-SPEC-000606 | Iterator ownership, copying, const conversion and equality |
| PPL-SPEC-000607 | Iterator key and coefficient access |
| PPL-SPEC-000608 | Bidirectional iterator movement follows stored-key order |
| PPL-SPEC-000609 | Begin positions and owner-stable cached end references |
| PPL-SPEC-000610 | Whole-tree bisection returns an exact key or an adjacent entry |
| PPL-SPEC-000611 | Closed-window bisection confines its candidate to that window |
| PPL-SPEC-000612 | Hinted bisection retains whole-tree lookup meaning |
| PPL-SPEC-000613 | Managed storage counts backing arrays and live coefficient payloads |
| PPL-SPEC-000614 | Diagnostic tree output reflects current stored pairs |
| PPL-SPEC-000615 | Physical-slot iterator construction preserves the selected live position |
| [PPL-SPEC-001629](cpp/co-tree.sdoc) | Complete-tree cursor positions, topology and occupied-node search |

## Internal coefficient-tree insertion, removal and coordinate changes

[Internal coefficient-tree insertion, removal and coordinate changes](cpp/co-tree-mutations.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000616 | Default-value insertion retains an existing coefficient |
| PPL-SPEC-000617 | Explicit insertion and replacement capture the argument value |
| PPL-SPEC-000618 | Hinted insertion preserves the unhinted map result |
| PPL-SPEC-000619 | Erasure by key returns the strict successor |
| PPL-SPEC-000620 | Erasure by occupied iterator removes exactly its entry |
| PPL-SPEC-000621 | Coordinate removal and order-preserving reindexing |
| PPL-SPEC-000622 | Positive coordinate insertion shifts the complete selected suffix |
| PPL-SPEC-000623 | Fast leftward key replacement preserves occupied positions |
| PPL-SPEC-000624 | Backing-array allocation failure preserves the prior map |

## Internal interval metadata and flag storage

[Internal interval metadata and flag storage](cpp/interval-info.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000661 | Boundary sides and interval metadata property keys |
| PPL-SPEC-000662 | Bounded unsigned flag-word updates preserve unrelated bits |
| PPL-SPEC-000663 | Stateless interval metadata reports unsupported properties |
| PPL-SPEC-000664 | Shared openness view retains a separate Boolean value |
| PPL-SPEC-000665 | Policy-selected metadata layout and cleared construction |
| PPL-SPEC-000666 | Independent endpoint and cardinality flag updates |
| PPL-SPEC-000667 | Bitset metadata copies and exchanges preserve the complete word |
| PPL-SPEC-000668 | Metadata ASCII representation and stream failure states |

## C++ mathematical numeric text input and output

[C++ mathematical numeric text input and output](cpp/numeric-text.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000525 | Exact finite numeric token syntax |
| PPL-SPEC-000526 | Canonical rational input and stream failure outcomes |
| PPL-SPEC-000527 | Numeric text input into integral destinations |
| PPL-SPEC-000528 | Numeric text input into supported native floating destinations |
| PPL-SPEC-000529 | Mathematical numeric output and stream delivery status |
| PPL-SPEC-000530 | Checked numeric stream policy integration |

## Internal borrowed pointer and embedded-list iterator adapters

[Internal borrowed pointer and embedded-list iterator adapters](cpp/iterator-adapters.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000631 | Pointer-adapter types and borrowed storage |
| PPL-SPEC-000632 | Pointer-position construction, conversion and assignment |
| PPL-SPEC-000633 | Pointer-adapter dereference, member selection and indexing |
| PPL-SPEC-000634 | Pointer-adapter single-step traversal |
| PPL-SPEC-000635 | Pointer-adapter displacement and distance |
| PPL-SPEC-000636 | Pointer-adapter compatible comparisons and mixed distance |
| PPL-SPEC-000637 | Embedded-list iterator borrowing and valid linked positions |
| PPL-SPEC-000638 | Embedded-list position binding and lifetime |
| PPL-SPEC-000639 | Embedded-list typed element access |
| PPL-SPEC-000640 | Embedded-list bidirectional traversal |
| PPL-SPEC-000641 | Embedded-list position equality |

## Internal embedded chain and owning-list interfaces

[Internal embedded chain and owning-list interfaces](cpp/embedded-lists.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000642 | Embedded chain identity, links and ownership prerequisites |
| PPL-SPEC-000643 | Embedded-node construction and link initialization |
| PPL-SPEC-000644 | Insertion before and after a live embedded position |
| PPL-SPEC-000645 | Embedded-node erasure and automatic unlink on destruction |
| PPL-SPEC-000646 | Empty owning-list construction and remaining-node destruction |
| PPL-SPEC-000647 | Owning-list front, back and positional insertion |
| PPL-SPEC-000648 | Owning-list removal returns successor and node ownership |
| PPL-SPEC-000649 | Owning-list empty queries and borrowed range endpoints |
| PPL-SPEC-000650 | Owning-list node validity hooks |

## Internal extended-number row storage

[Internal extended-number row storage](cpp/db-rows.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000651 | Extended-number row meaning and construction states |
| PPL-SPEC-000652 | Allocation and positive-infinity row construction |
| PPL-SPEC-000653 | Independent row copies and enlarged copies |
| PPL-SPEC-000654 | Row assignment and ownership-preserving swaps |
| PPL-SPEC-000655 | Row sizes, supported limits, coefficient ranges and equality |
| PPL-SPEC-000656 | Within-capacity expansion and suffix destruction |
| PPL-SPEC-000657 | Pointwise upward conversion of extended-number rows |
| PPL-SPEC-000658 | Row storage and live-payload memory accounting |
| PPL-SPEC-000659 | Constructed-row validity checks and diagnostic metadata |
| PPL-SPEC-000660 | Row construction cleanup and recoverable failure states |

## Internal Box cached-status assertions

[Internal Box cached-status assertions](cpp/box-status.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000671 | Box cached claims and independent status ownership |
| PPL-SPEC-000672 | Independent cached-status bit updates and queries |
| PPL-SPEC-000673 | Status consistency query and diagnostic |
| PPL-SPEC-000674 | Status ASCII export preserves cached claims |
| PPL-SPEC-000675 | Status ASCII loading and partial rejection state |

## Internal interval result flags and cutoff values

[Internal interval result flags and cutoff values](cpp/interval-cutoffs.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000681 | Interval result possibilities and status-flag set operations |
| PPL-SPEC-000682 | Cutoff value storage and explicit borrowing criteria |
| PPL-SPEC-000683 | Interval-constraint relation adapter preserves supported relation codes |
| PPL-SPEC-000684 | Interval constraints retain relation and cutoff ownership |
| PPL-SPEC-000685 | Interval-constraint factories preserve explicit storage selection |

## C++ numerical policies and operation capabilities

[C++ numerical policies and operation capabilities](cpp/numeric-policies.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000551 | Operation-specific numerical policy capabilities |
| PPL-SPEC-000552 | Transparent numerical policy |
| PPL-SPEC-000553 | Result-returning overflow-checking policy |
| PPL-SPEC-000554 | Extended numerical policy and NaN-class handler |
| PPL-SPEC-000555 | Bounded integer coefficient policy configuration |

## C++ finite checked scalar objects

[C++ finite checked scalar objects](cpp/checked-scalars.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000556 | Finite checked scalar storage and copying |
| PPL-SPEC-000557 | Finite checked scalar converting construction and assignment |
| PPL-SPEC-000558 | Checked scalar storage references and value conversion |
| PPL-SPEC-000559 | Checked scalar value swap |
| PPL-SPEC-000560 | Checked scalar memory-size inspection |
| PPL-SPEC-001197 | Complete checked-wrapper placement construction without a handler |

## Internal square bound-matrix interfaces

[Internal square bound-matrix interfaces](cpp/db-matrices.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000751 | Square bound-matrix values and valid ownership |
| PPL-SPEC-000752 | Empty and sized matrix construction and dimension limits |
| PPL-SPEC-000753 | Independent matrix copy construction |
| PPL-SPEC-000754 | Pointwise upward matrix conversion |
| PPL-SPEC-000755 | Matrix value assignment and exceptional target state |
| PPL-SPEC-000756 | Whole-matrix ownership exchange |
| PPL-SPEC-000757 | Dimensions, indexed rows and array equality |
| PPL-SPEC-000758 | Read-only forward row iterators |
| PPL-SPEC-000759 | Growth preserves the old square and adds infinity coordinates |
| PPL-SPEC-000760 | Discarding resize establishes the requested square |
| PPL-SPEC-000761 | Reloadable ASCII records for admitted bound values |
| PPL-SPEC-000762 | Exact ASCII input, forbidden payloads and failure state |
| PPL-SPEC-000763 | Matrix presentation and diagnostic printing |
| PPL-SPEC-000764 | Matrix container and coefficient memory accounting |
| PPL-SPEC-000765 | Square-storage and row validity diagnostics |
| PPL-SPEC-000766 | Incomplete matrix cleanup and operation-specific failure guarantees |
| PPL-SPEC-000767 | Rectilinear distance between bound-entry arrays |
| PPL-SPEC-000768 | Euclidean distance between bound-entry arrays |
| PPL-SPEC-000769 | Maximum-coordinate distance between bound-entry arrays |
| PPL-SPEC-000770 | Distance scratch storage, admissible overlaps and numeric conditions |

## Internal octagonal matrix ownership and row interfaces

[Internal octagonal matrix ownership and row interfaces](cpp/or-matrices.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000771 | Pseudo-triangular matrix values and physical coordinates |
| PPL-SPEC-000772 | Sized construction, destruction and the supported row bound |
| PPL-SPEC-000773 | Independent ordinary and rvalue copy construction |
| PPL-SPEC-000774 | Pointwise upward representation conversion |
| PPL-SPEC-000775 | Value assignment and assignment failure preservation |
| PPL-SPEC-000776 | Whole-owner swap and borrowed coefficient identity |
| PPL-SPEC-000777 | Dimension queries, row-width formula and exact array equality |
| PPL-SPEC-000778 | Borrowing row-view construction, conversion and lifetime |
| PPL-SPEC-000779 | Coordinate subscripting through borrowing row values |
| PPL-SPEC-000780 | Row-cursor binding, copying and compatible const conversion |
| PPL-SPEC-000781 | Row-cursor aliases, cached views and position queries |
| PPL-SPEC-000782 | Row-cursor prefix and postfix traversal |
| PPL-SPEC-000783 | Signed and unsigned row offsets and indexed view values |
| PPL-SPEC-000784 | Row-position comparison and signed differences |
| PPL-SPEC-000785 | Mutable and const row-range endpoints |
| PPL-SPEC-000786 | Flattened element ranges and physical row-major order |
| PPL-SPEC-000787 | Value-preserving dimension growth |
| PPL-SPEC-000788 | Dimension shrinkage and complete clearing |
| PPL-SPEC-000789 | Discarding resize and valid rebuilt shape |
| PPL-SPEC-000790 | Incomplete-owner cleanup and mutation failure states |

## C++ scalar machine ASCII persistence

[C++ scalar machine ASCII persistence](cpp/scalar-ascii.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000571 | Exact scalar ASCII persistence |
| PPL-SPEC-000572 | Finite floating scalar ASCII byte records |
| PPL-SPEC-000573 | Finite floating scalar ASCII reload and framing |
| PPL-SPEC-000574 | Scalar ASCII stream delivery and failure handling |

## C++ finite scalar sign and ordering

[C++ finite scalar sign and ordering](cpp/scalar-ordering.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000575 | Exact scalar sign and ordering |
| PPL-SPEC-000576 | Mixed finite floating and exact scalar ordering |

## Internal finite interval cutoff conversions

[Internal finite interval cutoff conversions](cpp/interval-conversions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000686 | Single real cutoff conversion on the destination carrier |
| PPL-SPEC-000687 | Paired real cutoff conversion and point enclosure |
| PPL-SPEC-000688 | Integral cutoff normalization |

## C++ checked scalar numerical limits

[C++ checked scalar numerical limits](cpp/numeric-limits.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000577 | Bounded checked integer limits and reserved endpoints |
| PPL-SPEC-000578 | Checked native floating format limits and factories |
| PPL-SPEC-000579 | Checked unbounded scalar limits and special factories |

## Internal octagonal matrix records, diagnostics and entry distances

[Internal octagonal matrix records, diagnostics and entry distances](cpp/or-matrix-operations.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000791 | Pseudo-triangular mathematical-value records |
| PPL-SPEC-000792 | Exact value-record loading and rejection states |
| PPL-SPEC-000793 | Human-readable physical rows and output channels |
| PPL-SPEC-000794 | Owned backing storage and live-payload memory accounting |
| PPL-SPEC-000795 | Physical-shape and selected-coefficient invariant checking |
| PPL-SPEC-000796 | Rectilinear distance of physical octagonal entry arrays |
| PPL-SPEC-000797 | Euclidean distance of physical octagonal entry arrays |
| PPL-SPEC-000798 | Maximum-coordinate distance of physical octagonal entry arrays |
| PPL-SPEC-000799 | Distance workspace protocol and admissible overlaps |
| PPL-SPEC-000800 | Integer square root for capacity calculations |

## Internal threshold-ordered pending event queues

[Internal threshold-ordered pending event queues](cpp/pending-lists.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000801 | Threshold-ordered pending events and caller prerequisites |
| PPL-SPEC-000802 | Pending-element construction and embedded-link lifetime |
| PPL-SPEC-000803 | Element attribute reassignment without relinking |
| PPL-SPEC-000804 | Threshold, handler and expired-flag reference access |
| PPL-SPEC-000805 | Pending-element attribute checker scope |
| PPL-SPEC-000806 | Queue construction and complete active/free ownership cleanup |
| PPL-SPEC-000807 | Sorted insertion and equivalent-deadline multiplicity |
| PPL-SPEC-000808 | Insertion with borrowed active attributes |
| PPL-SPEC-000809 | Active-event erasure and successor preservation |
| PPL-SPEC-000810 | Recycled-node insertion and allocation-free reuse |
| PPL-SPEC-000811 | Active-event iterator ranges and borrowed traversal |
| PPL-SPEC-000812 | Active emptiness independent of retained pool storage |
| PPL-SPEC-000813 | Queue node checks and threshold-order validation |
| PPL-SPEC-000814 | Insertion-allocation failure preservation and retry |

## Internal watchdog event-action bindings

[Internal watchdog event-action bindings](cpp/event-handlers.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000815 | Polymorphic event-action interface and virtual destruction |
| PPL-SPEC-000816 | Flag-handler binding and binding-preserving copies |
| PPL-SPEC-000817 | Strict-priority flag installation |
| PPL-SPEC-000818 | Function-handler target binding and copies |
| PPL-SPEC-000819 | Function action dispatch and callback failure |

## Internal watchdog time-interval values

[Internal watchdog time-interval values](cpp/watchdog-time.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000821 | Normalized nonnegative microsecond interval values |
| PPL-SPEC-000822 | Zero and centisecond construction |
| PPL-SPEC-000823 | Second/microsecond normalization and excessive results |
| PPL-SPEC-000824 | Independent value copies and assignment |
| PPL-SPEC-000825 | Whole-second, residual-microsecond and validity queries |
| PPL-SPEC-000826 | Exact interval ordering and equality |
| PPL-SPEC-000827 | Exact addition, aliasing and representability failure |
| PPL-SPEC-000828 | Saturating nonnegative interval subtraction |
| PPL-SPEC-000829 | Allocation-free value operations and fatal range policy |

## C++ interval values, endpoints and set queries

[C++ interval values, endpoints and set queries](cpp/interval-values.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000701 | Interval types, initial storage and independent value copies |
| PPL-SPEC-000702 | Interval endpoint and metadata references |
| PPL-SPEC-000703 | Interval shape and endpoint classification |
| PPL-SPEC-000704 | Exact interval set comparisons |
| PPL-SPEC-000705 | Interval closure and endpoint exclusion |
| PPL-SPEC-000706 | Interval swap and owned boundary memory |
| PPL-SPEC-000707 | Interval endpoint constraint views |
| PPL-SPEC-000708 | Interpreting logical interval emptiness flags |

## C++ interval integer-point decisions and normalization

[C++ interval integer-point decisions and normalization](cpp/interval-integer-points.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000709 | Exact interval integer-point existence |
| PPL-SPEC-000710 | Interval endpoint normalization around integer points |

## C++ same-storage native integer named arithmetic

[C++ same-storage native integer named arithmetic](cpp/native-integer-arithmetic.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000831 | Exact same-storage native integer arithmetic |
| PPL-SPEC-000832 | Directed native integer division and delegated truncation |
| PPL-SPEC-000833 | Exact native truncated quotient and remainder |
| PPL-SPEC-000834 | Checked native arithmetic range outcomes |

## C++ same-storage native integer unary arithmetic

[C++ same-storage native integer unary arithmetic](cpp/native-integer-unary.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000835 | Native integer floor, ceiling and truncation identity |
| PPL-SPEC-000836 | Native integer negation and absolute value |

## C++ interval assignment and set operations

[C++ interval assignment and set operations](cpp/interval-sets.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000711 | Interval assignment and directed enclosure |
| PPL-SPEC-000712 | Interval hull assignment |
| PPL-SPEC-000713 | Geometric interval union gap decision |
| PPL-SPEC-000714 | Interval intersection assignment |
| PPL-SPEC-000715 | Interval enclosure of set difference |

## C++ quantified interval relation refinement

[C++ quantified interval relation refinement](cpp/interval-refinement.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000716 | Existential interval relation refinement |
| PPL-SPEC-000717 | Universal interval relation refinement |

## C++ same-storage native integer dyadic arithmetic

[C++ same-storage native integer dyadic arithmetic](cpp/native-integer-dyadics.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000837 | Native integer arithmetic with exact powers of two |
| PPL-SPEC-000838 | Directed native integer division by powers of two |
| PPL-SPEC-000839 | Centered and nonnegative native integer dyadic residues |

## C++ same-storage native integer number-theoretic functions

[C++ same-storage native integer number-theoretic functions](cpp/native-integer-functions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000840 | Directed native integer square-root assignment |
| PPL-SPEC-000841 | Native integer greatest common divisor and least common multiple |

## Generic threshold-watcher notification interfaces

[Generic threshold-watcher notification interfaces](cpp/threshold-watchers.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000851 | Generic threshold-watcher traits and admitted value protocol |
| PPL-SPEC-000852 | Flag-notification watcher construction |
| PPL-SPEC-000853 | Function-notification watcher construction |
| PPL-SPEC-000854 | Threshold conversion and already-reached rejection |
| PPL-SPEC-000855 | Per-trait event ordering and multiplicity |
| PPL-SPEC-000856 | Published checking function and empty-queue transitions |
| PPL-SPEC-000857 | Due-event dispatch and successful expiration |
| PPL-SPEC-000858 | Action exceptions and partially completed dispatch |
| PPL-SPEC-000859 | Watcher destruction, cancellation and handler ownership |
| PPL-SPEC-000860 | Construction failure cleanup and existing-event preservation |
| PPL-SPEC-000861 | Noncopyable watcher lifetime identity |
| PPL-SPEC-000862 | Watcher notification lifetimes and exclusive use |

## Computational-weight and cooperative-abandonment interfaces

[Computational-weight and cooperative-abandonment interfaces](cpp/weightwatch.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000863 | Computational-weight value and current-state binding |
| PPL-SPEC-000864 | Exact scaled-weight conversion and representability |
| PPL-SPEC-000865 | Absolute threshold formation and modular aliases |
| PPL-SPEC-000866 | Strict circular ordering of computational weights |
| PPL-SPEC-000867 | Computational-weight instrumentation outside profiling mode |
| PPL-SPEC-000868 | Assertion-scope instrumentation suppression |
| PPL-SPEC-000869 | Caller-owned abandonment request and exception object |
| PPL-SPEC-000870 | Cooperative abandonment checkpoint ordering and propagation |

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
Integer and rational conversion to native floating point is checked by
`tests/floatingconversionspec1.cc`; the reverse conversion to integral
storage is checked by `tests/floatingtointegerspec1.cc`. Conversions to
unbounded integer storage are checked by `tests/unboundedintegerconversionspec1.cc`.
Raw dense and sparse coefficient rows are checked by `tests/rowstoragespec1.cc`,
`tests/denserow1.cc` and `tests/sparserow1.cc`. Matrix and linear-system
regressions are in `tests/matrix1.cc` and `tests/linearsystem1.cc`. Matrix
contracts are checked by `tests/matrixspec1.cc`. Native floating-point
classification and special values are checked by `tests/floatingclassificationspec1.cc`;
finite unary operations and comparisons are checked by `tests/floatingunaryspec1.cc`.
Native scalar conversions to floating point are checked by
`tests/nativefloatingconversionspec1.cc`; finite native binary arithmetic is
checked by `tests/floatingarithmeticspec1.cc`. Native and rational square roots
and rational precision selection are checked by `tests/squarerootspec1.cc`;
native power-of-two operations are checked by `tests/floatingdyadicspec1.cc`.
Numerical policy traits, capability requirements and result handlers are
checked by `tests/numericpoliciesspec1.cc`; finite checked-scalar lifetime,
conversion, raw access, swap and memory are checked by
`tests/checkedscalarsspec1.cc`, both without initialization.
Embedded-node lists are checked without initialization by
`tests/embeddedlistsspec1.cc` and `tests/embeddedlistlegacy1.cc`; pending-event
client cases remain in `tests/pendinglist1.cc`. DB_Row storage is checked by
`tests/dbrowspec1.cc`, `tests/dbrowlegacy1.cc` and its existing iterator,
allocation and owned-history suites. Internal Box status is checked without
initialization by `tests/boxstatusspec1.cc`; public Box reload histories remain
in `tests/Box/loadstatus1.cc`. Interval result flags and cutoff storage are
checked without initialization by `tests/intervalcutoffspec1.cc`; interval
geometry cases remain in `tests/Box/interval1.cc`.
Finite numeric text parsing, dispatch and formatting are checked by
`tests/numerictextspec1.cc` and the existing `tests/numberinput1.cc` corpus.
Borrowed pointer/list iterator adapters are checked without initialization by
`tests/iteratoradaptersspec1.cc`.
CO_Tree ownership, ordered lookup, iterators and mutation are checked by
`tests/CO_Tree/cotreespec1.cc`, `tests/CO_Tree/cotreemutationspec1.cc` and
the existing `cotree1` and `memory1` suites. Interval metadata and flag words
are checked without initialization by `tests/intervalinfospec1.cc`.
Unbounded named integer arithmetic and functions are checked by
`tests/unboundedintegerarithmeticspec1.cc` and
`tests/unboundedintegerfunctionspec1.cc` without initialization. Native
floating product accumulation is checked by `tests/floatingaccumulationspec1.cc`.
Swapping-vector ownership, resizing and erasure are checked without
initialization by `tests/swappingvectorspec1.cc` and by the existing
`tests/swappingvectorerase1.cc`.
Native integer quotient, remainder and modular residues are checked by
`tests/floatingresiduesspec1.cc`. Indirect sorting is checked without
initialization by `tests/swappingsortspec1.cc`. Augmented scalar products
are checked by `tests/scalarproductsspec1.cc`; expression backend range
products are also checked by `tests/linearexpression1.cc`.
Internal geometric-row systems are
checked by `tests/linearsystemspec1.cc` and `tests/linearsystem1.cc`; equality,
line and saturation capabilities are checked by `tests/linearsystemalgorithmsspec1.cc`;
additional sequence, topology, pending-row and reload histories are checked by
`tests/linearsystembranches1.cc`. Bit matrices are checked by `tests/bitmatrixspec1.cc` without initialization,
`tests/matrix1.cc` and `tests/bitmatrixmemory1.cc`. Public relation values are
checked by `tests/relationvaluesspec1.cc` through the public header without
automatic initialization. Domain-specific geometric relation checks remain in
`tests/Polyhedron/writerelation1.cc`. Bit-row
contracts are checked by `tests/bitrowspec1.cc` without explicit initialization
and by `tests/bitrowprefix1.cc`.
Additional row iterator, callback, combination and reload histories are checked
by `tests/rowstoragebranches1.cc`.
The installed-header client `tests/numericpublic1.cc` checks numerical interfaces
with automatic initialization enabled and disabled, without acquiring explicit
initialization for operations that do not require it.
Constraint and constraint-system operations are checked by
`tests/constraintspec1.cc` and the installed-header client
`tests/constraintpublic1.cc`. Congruence and congruence-system operations are
checked by `tests/congruencespec1.cc` and the installed-header client
`tests/congruencepublic1.cc`. Generator and generator-system operations are
checked by `tests/generatorspec1.cc` and the installed-header client
`tests/generatorpublic1.cc`. Additional generator branches are checked by
`tests/generatorbranches1.cc`. Grid generators and their systems are checked
by `tests/gridgeneratorspec1.cc`, `tests/gridgeneratorbranches1.cc` and the installed-header client
`tests/gridgeneratorpublic1.cc`.
`SOURCE` fields record provenance; Doxygen generates the reverse associations
from the annotations. Requirement definitions remain in StrictDoc.

## C++ ordinary interval constraints and endpoint extension

[C++ ordinary interval constraints and endpoint extension](cpp/interval-construction.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000718 | Interval construction from ordinary real constraints |
| PPL-SPEC-000719 | Constraint refinement through interval abstraction |
| PPL-SPEC-000720 | Independent outward endpoint extension |

## C++ same-storage native integer product accumulation

[C++ same-storage native integer product accumulation](cpp/native-integer-accumulation.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000842 | Native integer accumulated products and intermediate overflow |

## C++ same-storage native integer Bezout coefficients

[C++ same-storage native integer Bezout coefficients](cpp/native-integer-bezout.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000843 | Bounded native integer Bezout assignment |

## C++ typed special markers for integer and rational storage

[C++ typed special markers for integer and rational storage](cpp/scalar-special-markers.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000844 | Typed special-marker assignment to native integer storage |
| PPL-SPEC-000845 | Typed special-marker assignment to GMP integer and rational storage |

## C++ integer and rational special-value classification

[C++ integer and rational special-value classification](cpp/scalar-classification.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000846 | Policy-dependent native integer classification |
| PPL-SPEC-000847 | GMP integer and rational special-value classification |

## C++ checked scalar special-marker wrappers

[C++ checked scalar special-marker wrappers](cpp/checked-special-wrappers.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000848 | Checked special-marker construction and policy assignment |

## C++ native scalar special-marker construction

[C++ native scalar special-marker construction](cpp/native-special-construction.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000849 | Typed special construction in native scalar storage |

## C++ checked scalar copying of special values

[C++ checked scalar copying of special values](cpp/checked-special-copy.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000850 | Same-type checked copying of admitted special values |

## Native watchdog timer and signal interfaces

[Native watchdog timer and signal interfaces](cpp/watchdogs.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000871 | Watchdog platform availability and initialization prerequisites |
| PPL-SPEC-000872 | Flag-form watchdog registration |
| PPL-SPEC-000873 | Function-form watchdog registration |
| PPL-SPEC-000874 | Positive watchdog duration and exact nominal units |
| PPL-SPEC-000875 | Stable watcher and notification lifetimes |
| PPL-SPEC-000876 | Ordered event multiplicity and existing-event preservation |
| PPL-SPEC-000877 | Logical deadlines and bounded physical timer checkpoints |
| PPL-SPEC-000878 | Failed watchdog construction and surviving events |
| PPL-SPEC-000879 | Nonthrowing destruction and ordinary cancellation |
| PPL-SPEC-000880 | Cancellation failure and retained-checkpoint fallback |
| PPL-SPEC-000881 | Process timer ownership and signal-safe callbacks |
| PPL-SPEC-000882 | Signal-mask transactions and fatal restoration failures |
| PPL-SPEC-000883 | Stale timer-notification suppression |
| PPL-SPEC-000884 | Due-event signal dispatch and successful one-shot expiration |
| PPL-SPEC-000885 | Deferred timeout accounting inside a transaction |
| PPL-SPEC-000886 | Fatal signal-context timer-rearm failure |
| PPL-SPEC-000887 | Timer-read validity and context-specific error channels |
| PPL-SPEC-000888 | Class initialization and preceding signal action |
| PPL-SPEC-000889 | Class finalization and pending-notification cleanup |
| PPL-SPEC-000890 | Timeout and signal-mask errno preservation |

## Internal dirty-temporary caches and holders

[Internal dirty-temporary caches and holders](cpp/temporary-caches.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000891 | Temporary-cache values, leases and element prerequisites |
| PPL-SPEC-000892 | Slow-copy trait selection and built-in GMP classifications |
| PPL-SPEC-000893 | Obtaining a fresh or retained pool item |
| PPL-SPEC-000894 | Returning a lease without destroying its value |
| PPL-SPEC-000895 | Qualified item reference and admitted borrowing |
| PPL-SPEC-000896 | Pool-item construction and ownership restrictions |
| PPL-SPEC-000897 | Reference-holder acquisition, access and scope cleanup |
| PPL-SPEC-000898 | Local value-holder construction and lifetime |
| PPL-SPEC-000899 | Dirty temporary storage strategy |
| PPL-SPEC-000900 | Dirty-temporary declaration macro and lexical lifetime |
| PPL-SPEC-000901 | Allocation and element-construction failure cleanup |
| PPL-SPEC-000902 | Cache contexts, teardown and retained storage lifetime |

## C++ interval widening and context operations

[C++ interval widening and context operations](cpp/interval-context.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000721 | Threshold interval widening and finite stabilization |
| PPL-SPEC-000722 | Meet-preserving interval context simplification |
| PPL-SPEC-000723 | Interval construction disjoint from a supplied context |

## C++ interval textual interfaces

[C++ interval textual interfaces](cpp/interval-text.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000724 | Interval construction from a scalar numeric literal |
| PPL-SPEC-000725 | Readable interval presentation and output delivery |
| PPL-SPEC-000726 | Bracketed interval stream parsing and rejection |
| PPL-SPEC-000727 | Reloadable interval metadata and endpoint export |
| PPL-SPEC-000728 | Compatible interval record loading and partial failure state |

## C++ ordinary interval arithmetic

[C++ ordinary interval arithmetic](cpp/interval-arithmetic.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000729 | Ordinary interval additive inversion |
| PPL-SPEC-000730 | Ordinary interval addition and subtraction |
| PPL-SPEC-000731 | Ordinary interval multiplication |
| PPL-SPEC-000732 | Ordinary interval division and zero-divisor abstraction |
| PPL-SPEC-000733 | Ordinary interval arithmetic value operators |

## C++ checked arithmetic operators

[C++ checked arithmetic operators](cpp/checked-arithmetic-operators.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000903 | Same-storage checked compound arithmetic |
| PPL-SPEC-000904 | Same-policy checked binary arithmetic values |
| PPL-SPEC-000905 | Mixed operand conversion before checked arithmetic |
| PPL-SPEC-000906 | Checked unary signs and prefix increment or decrement |
| PPL-SPEC-001195 | Checked postfix increment and decrement entry snapshots |
| [PPL-SPEC-001654](cpp/checked-arithmetic-operators.sdoc) | Remainder with a policy-admitted infinite divisor |

## C++ interval linear forms

[C++ interval linear forms](cpp/linear-forms.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000921 | Interval-linear-form meaning and numerical prerequisites |
| PPL-SPEC-000922 | Zero and interval-constant construction |
| PPL-SPEC-000923 | Variable and variable-difference construction |
| PPL-SPEC-000924 | Conversion from integral affine expressions |
| PPL-SPEC-000925 | Independent copying, assignment and owned lifetimes |
| PPL-SPEC-000926 | Dimensions and borrowed coefficient access |
| PPL-SPEC-000927 | Unary copying and coefficient-wise negation |
| PPL-SPEC-000928 | Addition of interval linear forms |
| PPL-SPEC-000929 | Subtraction of interval linear forms |
| PPL-SPEC-000930 | Variable addition, subtraction and dimension extension |
| PPL-SPEC-000931 | Interval scalar translation and reflected subtraction |
| PPL-SPEC-000932 | Interval scalar multiplication |
| PPL-SPEC-000933 | Division by an admitted nonzero interval scalar |
| PPL-SPEC-000934 | Coefficient equality with implicit trailing zeros |
| PPL-SPEC-000935 | Ownership-preserving swap |
| PPL-SPEC-000936 | Coefficient integrity and finite-bound classification |
| PPL-SPEC-000937 | Reloadable interval-coefficient ASCII representation |
| PPL-SPEC-000938 | Human-readable affine composition |
| PPL-SPEC-000939 | Owned vector and interval memory accounting |
| PPL-SPEC-000940 | Oracle-based interval enclosure and explicit refusal |
| PPL-SPEC-000941 | Format-specific relative-error linear form |

## C++ box values and foundational queries

[C++ box values and foundational queries](cpp/box-values.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000951 | Cartesian box values, coordinate identity and valid use |
| PPL-SPEC-000952 | Dimensioned empty and universe box construction |
| PPL-SPEC-000953 | Owned box copying, assignment and cleanup |
| PPL-SPEC-000954 | Upward box conversion between interval profiles |
| PPL-SPEC-000955 | Whole box exchange across different dimensions |
| PPL-SPEC-000956 | Ambient and affine box dimension queries |
| PPL-SPEC-000957 | Empty-aware borrowed coordinate interval access |
| PPL-SPEC-000958 | Explicit coordinate factor replacement |
| PPL-SPEC-000959 | Exact ordinary box classification |
| PPL-SPEC-000960 | Box set relations, dimension-sensitive equality and compatible hashes |
| PPL-SPEC-001221 | Explicit empty box assignment |

## C++ checked scalar named functions

[C++ checked scalar named functions](cpp/checked-named-functions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000907 | Checked named unary functions and function policy |
| PPL-SPEC-000908 | Checked named remainder and exact quotient |
| PPL-SPEC-000909 | Checked integral divisor functions and Bezout outputs |
| PPL-SPEC-000910 | Checked named product accumulation |
| PPL-SPEC-000911 | Checked named scaling by powers of two |
| PPL-SPEC-000912 | Checked named nonnegative square root |

## C++ finite scalar selection and numerical utility predicates

[C++ finite scalar selection and numerical utility predicates](cpp/scalar-utilities.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000913 | Finite same-type minimum and maximum assignment |
| PPL-SPEC-000914 | Finite parity and additive-inverse predicates |
| PPL-SPEC-000915 | Native low-bit mask construction |

## C++ box coordinate transformations

[C++ box coordinate transformations](cpp/box-coordinates.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000961 | Dimension-preserving box coordinate forgetting |
| PPL-SPEC-000962 | Unrestricted and zero-fixed box coordinate extension |
| PPL-SPEC-000963 | Ordered Cartesian box concatenation |
| PPL-SPEC-000964 | Selected-coordinate box projection and compaction |
| PPL-SPEC-000965 | Trailing-coordinate box projection |
| PPL-SPEC-000966 | Injective partial box coordinate remapping |
| PPL-SPEC-000967 | Box coordinate expansion and replica precision |
| PPL-SPEC-000968 | Box coordinate folding and interval enclosure |

## C++ concrete-expression types, target adapters and oracles

[C++ concrete-expression types, target adapters and oracles](cpp/concrete-expressions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000981 | Modeled bounded-integer type identity |
| PPL-SPEC-000982 | Modeled floating-point format identity |
| PPL-SPEC-000983 | Type-descriptor copying and validity diagnostics |
| PPL-SPEC-000984 | Target-specific concrete-expression adapter protocol |
| PPL-SPEC-000985 | Checked-kind concrete adapter access |
| PPL-SPEC-000986 | Oracle interval and expression-value queries |
| PPL-SPEC-000987 | Oracle reference-to-coordinate associations |

## C++ affine-expression stores

[C++ affine-expression stores](cpp/expression-stores.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000988 | Dependency invalidation |
| PPL-SPEC-000989 | Affine assignment and dependency invalidation |
| PPL-SPEC-000990 | Common-binding affine-store join |

## C++ checked special-value factories

[C++ checked special-value factories](cpp/checked-special-factories.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000916 | Checked typed special-value factory results |

## C++ numerical type-directed inexact-state selection

[C++ numerical type-directed inexact-state selection](cpp/numeric-inexact-selection.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000917 | Floating-related traits and conditional inexact state access |

## C++ box textual interfaces and memory accounting

[C++ box textual interfaces and memory accounting](cpp/box-text-memory.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000969 | Human-readable box presentation |
| PPL-SPEC-000970 | Reloadable box record export |
| PPL-SPEC-000971 | Compatible box record loading and failure state |
| PPL-SPEC-000972 | Owned box memory accounting |
| PPL-SPEC-001220 | Box representation invariant query |

## C++ target-adapted floating expression linearization

[C++ target-adapted floating expression linearization](cpp/expression-linearization.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000991 | Target-adapted floating expression evaluation |
| PPL-SPEC-000992 | Floating constant linearization |
| PPL-SPEC-000993 | Unary and unsupported operator dispatch |
| PPL-SPEC-000994 | Rounding-aware addition linearization |
| PPL-SPEC-000995 | Rounding-aware subtraction linearization |
| PPL-SPEC-000996 | Interval-scalar multiplication linearization |
| PPL-SPEC-000997 | Nonzero interval-divisor linearization |
| PPL-SPEC-000998 | Floating and integer cast linearization |
| PPL-SPEC-000999 | Reference association and symbolic-store lookup |
| [PPL-SPEC-001658](cpp/expression-linearization.sdoc) | Native value membership in modeled floating formats |
| [PPL-SPEC-001659](cpp/expression-linearization.sdoc) | Constant affine enclosures closed under destination rounding |

## C++ configured-coefficient quotient conversion

[C++ configured-coefficient quotient conversion](cpp/coefficient-quotient-conversion.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000918 | Exact coefficient ratio followed by upward scalar conversion |

## C++ scalar extraction into configured coefficient components

[C++ scalar extraction into configured coefficient components](cpp/scalar-coefficient-components.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000919 | Exact scalar numerator and denominator extraction |

## C++ extended scalar ordering

[C++ extended scalar ordering](cpp/extended-scalar-ordering.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000920 | Infinity ordering and unordered scalar predicates |

## C++ box geometric relations and set operations

[C++ box geometric relations and set operations](cpp/box-set-operations.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-000973 | Box relations with linear constraints |
| PPL-SPEC-000974 | Box relations with linear congruences |
| PPL-SPEC-000975 | Box subsumption of geometric generators |
| PPL-SPEC-000976 | Cartesian box intersection |
| PPL-SPEC-000977 | Least same-profile box upper bound |
| PPL-SPEC-000978 | Conditional exact union of boxes |
| PPL-SPEC-000979 | Same-profile abstract box difference |
| PPL-SPEC-000980 | Context-preserving box simplification |

## C++ box constraint and congruence refinement

[C++ box constraint and congruence refinement](cpp/box-refinement.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001016 | Addition of optimally supported box constraints |
| PPL-SPEC-001017 | Addition of optimally supported box congruences |
| PPL-SPEC-001018 | Conservative box refinement by linear constraints |
| PPL-SPEC-001019 | Conservative box refinement by linear congruences |
| PPL-SPEC-001020 | Controlled box constraint propagation |

## C++ owning floating-expression trees and evaluation

[C++ owning floating-expression trees and evaluation](cpp/owning-floating-expressions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001000 | Owned floating-expression protocol and lifetime |
| PPL-SPEC-001001 | Owned constant construction and evaluation |
| PPL-SPEC-001002 | Owned variable lookup and symbolic fallback |
| PPL-SPEC-001003 | Owned exact opposite |
| PPL-SPEC-001004 | Owned rounding cast |
| PPL-SPEC-001005 | Owned floating sum |
| PPL-SPEC-001006 | Owned floating difference |
| PPL-SPEC-001007 | Owned floating multiplication |
| PPL-SPEC-001008 | Owned floating division |
| PPL-SPEC-001009 | Owned expression exchange |
| PPL-SPEC-001010 | Descriptor-based relative rounding error |
| PPL-SPEC-001011 | Box-based affine intervalization |
| PPL-SPEC-001015 | Owned-variable symbolic assignment |

## C++ modeled floating-format errors and finite-value inclusion

[C++ modeled floating-format errors and finite-value inclusion](cpp/floating-format-errors.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001012 | Descriptor absolute-error interval |
| PPL-SPEC-001013 | Enumeration-based cached absolute error |
| PPL-SPEC-001014 | Finite floating-format value inclusion |

## C++ box affine forward and backward transfers

[C++ box affine forward and backward transfers](cpp/box-affine-transfers.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001021 | Single-coordinate affine box image |
| PPL-SPEC-001022 | Single-coordinate affine box preimage |
| PPL-SPEC-001023 | Generalized single-coordinate box image |
| PPL-SPEC-001024 | Generalized single-coordinate box preimage |
| PPL-SPEC-001025 | Generalized multi-coordinate box image |
| PPL-SPEC-001026 | Generalized multi-coordinate box preimage |
| PPL-SPEC-001027 | Bounded affine box image |
| PPL-SPEC-001028 | Bounded affine box preimage |
| PPL-SPEC-001029 | Interval-coefficient affine box image |

## C++ box representations and mathematical queries

[C++ box representations and mathematical queries](cpp/box-representations-and-queries.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001030 | Exact extraction of individual box boundaries |
| PPL-SPEC-001031 | Constraint and congruence exports of box values |
| PPL-SPEC-001032 | Affine boundedness, extrema and witnesses on boxes |
| PPL-SPEC-001033 | Detection of constant affine values and zero frequency |

## C++ box widening, limiting constraints and narrowing

[C++ box widening, limiting constraints and narrowing](cpp/box-convergence.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001034 | Threshold box widening and finite stabilization |
| PPL-SPEC-001035 | Default box widening and precision-sensitive delay tokens |
| PPL-SPEC-001036 | Box extrapolation with selected limiting constraints |
| PPL-SPEC-001037 | Box narrowing with complete previous-boundary retention |
| PPL-SPEC-001647 | Threshold-aware CC76 box convergence certificates |

## C++ box closure, time progression and integer-point normalization

[C++ box closure, time progression and integer-point normalization](cpp/box-normalization-and-time.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001038 | Exact topological closure of boxes |
| PPL-SPEC-001039 | Least box enclosure of nonnegative real-time progression |
| PPL-SPEC-001040 | Selected-coordinate integer-point normalization of boxes |

## C++ bounded-integer wrapping interpretations and abstractions

[C++ bounded-integer wrapping interpretations and abstractions](cpp/bounded-integer-wrapping.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001041 | Mathematical interpretation of bounded-integer wrapping attributes |
| PPL-SPEC-001042 | Interval abstraction of wrapped integer images with refinement |
| PPL-SPEC-001043 | Box bounded-integer wrapping, overflow choices and guard refinement |

## C++ box construction from numerical-domain descriptions

[C++ box construction from numerical-domain descriptions](cpp/box-conversions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001044 | Box construction from supported constraints |
| PPL-SPEC-001045 | Box construction from supported congruences |
| PPL-SPEC-001046 | Cartesian enclosure of a polyhedral generator system |
| PPL-SPEC-001047 | Box conversion from bounded-difference shapes |
| PPL-SPEC-001048 | Box conversion from octagonal shapes |
| PPL-SPEC-001049 | Complexity-sensitive box conversion from polyhedra |
| PPL-SPEC-001050 | Cartesian enclosure of a rational grid |
| PPL-SPEC-001051 | Box conversion from partially reduced products |

## C++ distances between Box endpoint descriptions

[C++ distances between Box endpoint descriptions](cpp/box-endpoint-distances.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001052 | Rectilinear distance between Box endpoint tuples |
| PPL-SPEC-001053 | Euclidean distance between Box endpoint tuples |
| PPL-SPEC-001054 | Maximum-coordinate distance between Box endpoint tuples |
| PPL-SPEC-001055 | Box endpoint-distance domain, workspaces and dispatch |

## Internal interval boundary interpretation and ordering

[Internal interval boundary interpretation and ordering](cpp/interval-boundaries.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001077 | Boundary infinity and scalar-domain extremum interpretation |
| PPL-SPEC-001078 | Boundary openness and infinity membership interpretation |
| PPL-SPEC-001079 | Unbounded and signed-infinity boundary assignment |
| PPL-SPEC-001080 | Numerical sign of an interval boundary |
| PPL-SPEC-001081 | Ordering of interval boundary cuts |

## Internal interval boundary updates and cut selection

[Internal interval boundary updates and cut selection](cpp/interval-boundary-updates.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001082 | Normalization of numerical results into boundary properties |
| PPL-SPEC-001083 | Same-side outward boundary conversion and retained properties |
| PPL-SPEC-001084 | Opposite-side complement and additive inversion of boundaries |
| PPL-SPEC-001085 | Minimum and maximum selection of interval boundary cuts |

## Internal interval boundary arithmetic

[Internal interval boundary arithmetic](cpp/interval-boundary-arithmetic.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001086 | Outward endpoint addition and subtraction |
| PPL-SPEC-001087 | Outward endpoint products and zero attainment |
| PPL-SPEC-001088 | Outward endpoint quotients and zero-limit candidates |
| PPL-SPEC-001089 | Outward endpoint residues modulo powers of two |

## C++ bounded-difference values and foundational queries

[C++ bounded-difference values and foundational queries](cpp/bd-shape-values.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001056 | Bounded-difference values, numerical profiles and valid use |
| PPL-SPEC-001057 | Dimensioned empty and universe bounded-difference construction |
| PPL-SPEC-001058 | Owned bounded-difference copying, assignment and cleanup |
| PPL-SPEC-001059 | Outward conversion between bounded-difference coefficient profiles |
| PPL-SPEC-001060 | Whole bounded-difference value exchange |
| PPL-SPEC-001061 | Bounded-difference construction from supported constraints |
| PPL-SPEC-001062 | Bounded-difference construction from supported congruences |
| PPL-SPEC-001063 | Ambient and affine dimension of bounded-difference values |
| PPL-SPEC-001064 | Owned constraint and affine-equality exports of bounded-difference values |
| PPL-SPEC-001065 | Ordinary classification of bounded-difference values |
| PPL-SPEC-001066 | Bounded-difference set relations, equality and compatible hashes |
| PPL-SPEC-001067 | Relations between bounded-difference values and linear constraints |
| PPL-SPEC-001068 | Relations between bounded-difference values and linear congruences |
| PPL-SPEC-001069 | Subsumption of geometric generators by bounded-difference values |
| PPL-SPEC-001070 | Affine boundedness, extrema and witnesses on bounded-difference values |
| PPL-SPEC-001071 | Constant affine values and zero frequency on bounded-difference sets |

## C++ bounded-difference geometric conversions

[C++ bounded-difference geometric conversions](cpp/bd-shape-conversions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001072 | Closed bounded-difference support hull of geometric generators |
| PPL-SPEC-001073 | Complexity-sensitive bounded-difference conversion from polyhedra |
| PPL-SPEC-001074 | Best bounded-difference enclosure of Cartesian boxes |
| PPL-SPEC-001075 | Best bounded-difference enclosure of rational grids |
| PPL-SPEC-001076 | Best bounded-difference enclosure of octagonal shapes |

## C++ bounded-difference refinement and lattice operations

[C++ bounded-difference refinement and lattice operations](cpp/bd-shape-operations.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001090 | Addition of admitted bounded-difference constraints |
| PPL-SPEC-001091 | Addition of bounded-difference congruences |
| PPL-SPEC-001092 | Conservative constraint refinement |
| PPL-SPEC-001093 | Conservative congruence refinement |
| PPL-SPEC-001094 | Forgetting one coordinate without removing it |
| PPL-SPEC-001095 | Forgetting a coordinate set simultaneously |
| PPL-SPEC-001096 | Exact intersection of compatible shapes |
| PPL-SPEC-001097 | Conservative and exact-arithmetic upper bounds |
| PPL-SPEC-001098 | Certified set-theoretic union |
| PPL-SPEC-001099 | Certified integer-point union |
| PPL-SPEC-001100 | Least closed bounded-difference abstraction of subtraction |
| PPL-SPEC-001101 | Meet-preserving simplification in a context |

## C++ bounded-difference coordinate transformations

[C++ bounded-difference coordinate transformations](cpp/bd-shape-coordinates.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001102 | Unrestricted bounded-difference coordinate extension |
| PPL-SPEC-001103 | Zero-fixed bounded-difference coordinate extension |
| PPL-SPEC-001104 | Ordered Cartesian concatenation of bounded-difference values |
| PPL-SPEC-001105 | Existential bounded-difference coordinate removal |
| PPL-SPEC-001106 | Injective partial remapping of bounded-difference coordinates |
| PPL-SPEC-001107 | Bounded-difference coordinate expansion by independent fibers |
| PPL-SPEC-001108 | Alternative-coordinate folding of bounded-difference values |
| [PPL-SPEC-001655](cpp/bd-shape-coordinates.sdoc) | Extension of bounded-difference redundancy bitmaps |

## C++ bounded-difference affine transfers

[C++ bounded-difference affine transfers](cpp/bd-shape-affine-transforms.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001111 | Rational affine image of one coordinate |
| PPL-SPEC-001112 | Rational affine preimage of one coordinate |
| PPL-SPEC-001113 | Single-coordinate generalized affine image |
| PPL-SPEC-001114 | Single-coordinate generalized affine preimage |
| PPL-SPEC-001115 | Expression-left generalized affine image |
| PPL-SPEC-001116 | Expression-left generalized affine preimage |
| PPL-SPEC-001117 | Single-coordinate bounded affine image |
| PPL-SPEC-001118 | Single-coordinate bounded affine preimage |
| PPL-SPEC-001119 | Native interval-affine image |

## C++ bounded-difference convergence operators

[C++ bounded-difference convergence operators](cpp/bd-shape-convergence.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001120 | Threshold bounded-difference extrapolation and precision-sensitive tokens |
| PPL-SPEC-001121 | Default bounded-difference stop points |
| PPL-SPEC-001122 | Semantic bounded-difference widening |
| PPL-SPEC-001123 | Limited semantic bounded-difference extrapolation |
| PPL-SPEC-001124 | Bounded-difference narrowing and descending operand order |
| PPL-SPEC-001125 | Limited threshold bounded-difference extrapolation |
| PPL-SPEC-001126 | Polyhedral standard widening of bounded-difference values |
| PPL-SPEC-001127 | Polyhedral limited extrapolation of bounded-difference values |

## C++ bounded-difference evolution and integer restrictions

[C++ bounded-difference evolution and integer restrictions](cpp/bd-shape-evolution-and-integer-restrictions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001128 | Bounded-difference time evolution by nonnegative rates |
| PPL-SPEC-001129 | Integer-point restriction on every bounded-difference coordinate |
| PPL-SPEC-001130 | Selected-coordinate integer restriction of bounded-difference values |
| PPL-SPEC-001131 | Bounded-integer wrapping and guarded evolution of difference shapes |
| PPL-SPEC-001132 | Topological closure identity for bounded-difference values |

## C++ bounded-difference interval refinement and export

[C++ bounded-difference interval refinement and export](cpp/bd-shape-interval-refinement.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001133 | Conservative interval-linear-form inequality refinement |
| PPL-SPEC-001134 | Generalized interval-linear-form comparisons |
| PPL-SPEC-001135 | Refinement of a floating interval abstract store |
| PPL-SPEC-001136 | Export of unary constraints through a destination protocol |

## C++ bounded-difference text, memory and invariants

[C++ bounded-difference text, memory and invariants](cpp/bd-shape-text-memory.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001137 | Human-readable bounded-difference presentation |
| PPL-SPEC-001138 | Reloadable bounded-difference record export |
| PPL-SPEC-001139 | Compatible bounded-difference record loading and failure state |
| PPL-SPEC-001140 | Owned bounded-difference memory accounting |
| PPL-SPEC-001141 | Bounded-difference representation invariant query |

## C++ bounded-difference distances

[C++ bounded-difference distances](cpp/bd-shape-distances.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001142 | Rectilinear distance of bounded-difference closed-bound tables |
| PPL-SPEC-001143 | Euclidean distance of bounded-difference closed-bound tables |
| PPL-SPEC-001144 | Maximum-coordinate distance of bounded-difference closed-bound tables |
| PPL-SPEC-001145 | Bounded-difference distance normalization, boundaries and workspaces |

## C++ octagonal values and foundational queries

[C++ octagonal values and foundational queries](cpp/octagonal-shape-values.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001146 | Octagonal values, numerical profiles and valid use |
| PPL-SPEC-001147 | Dimensioned empty and universe octagonal construction |
| PPL-SPEC-001148 | Owned octagonal copying, assignment and cleanup |
| PPL-SPEC-001149 | Outward conversion between octagonal coefficient profiles |
| PPL-SPEC-001150 | Whole octagonal value exchange |
| PPL-SPEC-001151 | Octagonal construction from supported constraints |
| PPL-SPEC-001152 | Octagonal construction from supported congruences |
| PPL-SPEC-001153 | Ambient and affine dimension of octagonal values |
| PPL-SPEC-001154 | Owned constraint and affine-equality exports of octagonal values |
| PPL-SPEC-001155 | Ordinary classification of octagonal values |
| PPL-SPEC-001156 | Octagonal set relations, equality and compatible hashes |
| PPL-SPEC-001157 | Relations between octagonal values and linear constraints |
| PPL-SPEC-001158 | Relations between octagonal values and linear congruences |
| PPL-SPEC-001159 | Subsumption of geometric generators by octagonal values |
| PPL-SPEC-001160 | Affine boundedness, extrema and witnesses on octagonal values |
| PPL-SPEC-001161 | Constant affine values and zero frequency on octagonal sets |

## C++ octagonal geometric conversions

[C++ octagonal geometric conversions](cpp/octagonal-shape-conversions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001162 | Closed octagonal support hull of geometric generators |
| PPL-SPEC-001163 | Complexity-sensitive octagonal conversion from polyhedra |
| PPL-SPEC-001164 | Best octagonal enclosure of Cartesian boxes |
| PPL-SPEC-001165 | Best octagonal enclosure of rational grids |
| PPL-SPEC-001166 | Best octagonal enclosure of bounded-difference shapes |

## C++ octagonal descriptor addition and refinement

[C++ octagonal descriptor addition and refinement](cpp/octagonal-shape-refinement.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001167 | Addition of supported octagonal constraints |
| PPL-SPEC-001168 | Addition of supported octagonal congruences |
| PPL-SPEC-001169 | Conservative refinement by linear constraints |
| PPL-SPEC-001170 | Conservative refinement by congruences |

## C++ octagonal set operations

[C++ octagonal set operations](cpp/octagonal-shape-set-operations.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001171 | Exact intersection of compatible octagonal values |
| PPL-SPEC-001172 | Conservative and exact-arithmetic octagonal upper bounds |
| PPL-SPEC-001173 | Certified real set-theoretic union of octagonal values |
| PPL-SPEC-001174 | Exact integer-point unions of octagonal values |
| PPL-SPEC-001175 | Least closed octagonal abstraction of subtraction |
| PPL-SPEC-001176 | Meet-preserving octagonal simplification in a context |
| PPL-SPEC-001181 | Ordered Cartesian concatenation of octagonal values |

## C++ octagonal coordinate transformations

[C++ octagonal coordinate transformations](cpp/octagonal-shape-coordinates.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001198 | Unrestricted octagonal coordinate extension |
| PPL-SPEC-001199 | Zero-fixed octagonal coordinate extension |
| PPL-SPEC-001200 | Existential removal of selected octagonal coordinates |
| PPL-SPEC-001201 | Existential removal of trailing octagonal coordinates |
| PPL-SPEC-001202 | Injective partial remapping of octagonal coordinates |
| PPL-SPEC-001203 | Octagonal coordinate expansion by independent fibers |
| PPL-SPEC-001204 | Alternative-coordinate folding of octagonal values |
| PPL-SPEC-001205 | Dimension-preserving forgetting of octagonal coordinates |

## C++ octagonal affine transfers

[C++ octagonal affine transfers](cpp/octagonal-shape-affine-transforms.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001206 | Rational affine image of one coordinate |
| PPL-SPEC-001207 | Rational affine preimage of one coordinate |
| PPL-SPEC-001208 | Single-coordinate generalized affine image |
| PPL-SPEC-001209 | Single-coordinate generalized affine preimage |
| PPL-SPEC-001210 | Expression-left generalized affine image |
| PPL-SPEC-001211 | Expression-left generalized affine preimage |
| PPL-SPEC-001212 | Single-coordinate bounded affine image |
| PPL-SPEC-001213 | Single-coordinate bounded affine preimage |

## C++ octagonal convergence operators

[C++ octagonal convergence operators](cpp/octagonal-shape-convergence.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001214 | Default octagonal stop points |
| PPL-SPEC-001215 | Threshold octagonal extrapolation and precision-sensitive tokens |
| PPL-SPEC-001216 | Semantic octagonal widening and default widening alias |
| PPL-SPEC-001217 | Limited semantic octagonal extrapolation |
| PPL-SPEC-001218 | Octagonal narrowing and descending operand order |
| PPL-SPEC-001219 | Limited threshold octagonal extrapolation |

## C++ octagonal evolution and integer restrictions

[C++ octagonal evolution and integer restrictions](cpp/octagonal-shape-evolution-and-integer-restrictions.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001222 | Octagonal time evolution by nonnegative rates |
| PPL-SPEC-001223 | Integer-point restriction on every octagonal coordinate |
| PPL-SPEC-001224 | Selected-coordinate integer restriction of octagonal values |
| PPL-SPEC-001225 | Bounded-integer wrapping and guarded evolution of octagonal shapes |
| PPL-SPEC-001226 | Topological closure identity for octagonal values |

## C++ octagonal records and representation invariants

[C++ octagonal records and representation invariants](cpp/octagonal-shape-text-memory.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001227 | Reloadable octagonal record export |
| PPL-SPEC-001228 | Compatible octagonal record loading and failure state |
| PPL-SPEC-001229 | Octagonal representation invariant query |

## C++ octagonal bound-table distances

[C++ octagonal bound-table distances](cpp/octagonal-shape-distances.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001230 | Octagonal distance normalization, boundaries and workspaces |
| PPL-SPEC-001231 | Rectilinear distance of octagonal closed-bound tables |
| PPL-SPEC-001232 | Euclidean distance of octagonal closed-bound tables |
| PPL-SPEC-001233 | Maximum-coordinate distance of octagonal closed-bound tables |

## C++ octagonal readable presentation and owned storage

[C++ octagonal readable presentation and owned storage](cpp/octagonal-shape-display-memory.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001234 | Human-readable octagonal presentation |
| PPL-SPEC-001235 | Owned octagonal memory accounting |

## C++ octagonal unary export

[C++ octagonal unary export](cpp/octagonal-shape-interval-export.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001240 | Export of octagonal unary constraints through a destination protocol |

## C++ octagonal interval-form transfers and refinement

[C++ octagonal interval-form transfers and refinement](cpp/octagonal-shape-interval-forms.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001236 | Native interval-affine image |
| PPL-SPEC-001237 | Conservative interval-linear-form inequality refinement |
| PPL-SPEC-001238 | Generalized interval-linear-form comparisons |
| PPL-SPEC-001239 | Refinement of a floating interval abstract store |

## C++ rational-grid values and foundational queries

[C++ rational-grid values and foundational queries](cpp/grid-values.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001241 | Rational-grid values, coefficient profile and valid use |
| PPL-SPEC-001242 | Dimensioned empty and universe grid construction |
| PPL-SPEC-001243 | Owned grid copying, assignment and destruction |
| PPL-SPEC-001244 | Whole grid value exchange |
| PPL-SPEC-001245 | Exact grid construction from congruence systems |
| PPL-SPEC-001246 | Exact grid construction from generator systems |
| PPL-SPEC-001247 | Grid construction from equality constraint systems |
| PPL-SPEC-001248 | Ambient and affine grid dimensions |
| PPL-SPEC-001249 | Exact foundational grid classification |
| PPL-SPEC-001250 | Borrowed congruence and generator views of grid values |

## C++ rational-grid comparisons and relations

[C++ rational-grid comparisons and relations](cpp/grid-relations.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001251 | Exact grid equality and inequality |
| PPL-SPEC-001252 | Equality-compatible grid hashing |
| PPL-SPEC-001253 | Exact grid containment |
| PPL-SPEC-001254 | Exact strict grid containment |
| PPL-SPEC-001255 | Exact grid disjointness |
| PPL-SPEC-001256 | Exact grid relation with a congruence |
| PPL-SPEC-001257 | Exact grid relation with a linear constraint |
| PPL-SPEC-001258 | Exact grid subsumption of grid generators |
| PPL-SPEC-001259 | Exact grid subsumption of polyhedral generators |

## C++ rational-grid text, memory and invariants

[C++ rational-grid text, memory and invariants](cpp/grid-text-memory.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001260 | Human-readable rational-grid presentation |
| PPL-SPEC-001261 | Reloadable rational-grid record export |
| PPL-SPEC-001262 | Compatible rational-grid record loading and failure state |
| PPL-SPEC-001263 | Owned rational-grid memory accounting |
| PPL-SPEC-001264 | Rational-grid representation invariant query |

## Doxygen publication

Use Doxygen 1.18.0 or later, the same regeneration floor as the API manuals.
The external-requirements tagfile below distinguishes this traceability
publication from the ordinary API manuals, which do not import the SW_SPEC
resolver. Unknown-requirement warnings from an ordinary manual alone do not
establish that a specification is missing.

1. Export the complete StrictDoc tree as described in the
   [requirements README](../README.md#export).
2. Prepare a Doxygen external-requirements XML tagfile containing only
   `SW_SPEC` nodes. Each `compound` has `kind="requirement"`, the exact UID in
   `id`, the title in `title`, and `index.html` in `filename`.
3. Set `TAGFILES` to that tagfile and the destination StrictDoc HTML root:

   ```text
   TAGFILES = /path/to/requirements.tag=/path/to/strictdoc/html
   GENERATE_REQUIREMENTS = YES
   GENERATE_XML = YES
   EXTRACT_ANON_NSPACES = YES
   EXTRACT_STATIC = YES
   EXTRACT_PRIVATE = YES
   SOURCE_BROWSER = YES
   STRIP_CODE_COMMENTS = NO
   INPUT_FILTER = "python3 /path/to/source/doc/requirements/doxygen_test_filter.py"
   FILTER_SOURCE_FILES = NO
   MACRO_EXPANSION = YES
   MARKDOWN_SUPPORT = YES
   EXPAND_ONLY_PREDEF = YES
   EXPAND_AS_DEFINED = PPL_SPECIALIZE_LIMITS_INT PPL_SPECIALIZE_LIMITS_FLOAT \
                       PPL_CHECKED_LIMITS_FACTORY \
                       PPL_OUTPUT_DECLARATIONS PPL_OUTPUT_DEFINITIONS \
                       PPL_OUTPUT_TEMPLATE_DEFINITIONS \
                       PPL_DECLARE_FUNC1_A PPL_DECLARE_FUNC1_B \
                       PPL_DECLARE_FUNC2 PPL_DECLARE_FUNC4 \
                       PPL_DEFINE_FUNC1_A PPL_DEFINE_FUNC1_B \
                       PPL_DEFINE_FUNC2 PPL_DEFINE_FUNC4 \
                       PPL_DEFINE_BINARY_OP PPL_DEFINE_BINARY_OP_ASSIGN \
                       PPL_DEFINE_INCREMENT PPL_DEFINE_COMPARE_OP \
                       PPL_DEFINE_COMPARE \
                       PPL_DEFINE_CTOR PPL_OUTPUT_DEFINITIONS_ASCII_ONLY \
                       PPL_DEFINE_ASSIGN_FUN2_1 PPL_DEFINE_ASSIGN_FUN2_2 \
                       PPL_DEFINE_ASSIGN_FUN3_3 PPL_DEFINE_ASSIGN_FUN5_5 \
                       PPL_DEFINE_ASSIGN_2EXP
   PREDEFINED += "PPL_OUTPUT_DECLARATIONS:=void ascii_dump() const; void ascii_dump(std::ostream& s) const; void print() const;"
   PREDEFINED += PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
   FILE_PATTERNS += *_idefs.hh
   PREDEFINED += "PPL_U(x)=x"
   PREDEFINED += "PPL_FUNCTION_CLASS(name):=name ## _function_struct"
   ```

   Keep the protected `PPL_OUTPUT_DECLARATIONS` replacement aligned with
   `globals_defs.hh`. Standalone status fragments do not include that header;
   importing it as a separate input does not define its macros in each fragment.

   The filter gives anonymous test namespaces a deterministic identity from
   each `tests/.../*.cc` path, keeping equally named tests in different
   translation units distinct. Other inputs pass through unchanged. Keep
   `FILTER_SOURCE_FILES=NO` so source listings show the original text and retain
   the original body line numbers. `STRIP_CODE_COMMENTS=NO` preserves the
   annotation lines that Doxygen uses for some macro-generated definitions.

   Keep the protected `PPL_FUNCTION_CLASS` definition aligned with
   `checked_defs.hh`. Its `:=` form preserves expansion while Doxygen parses
   standalone implementation headers after the declaring header has undefined
   the local macro, so the association belongs to the generated class rather
   than a macro invocation.

4. Include the declaration header, inline and template definitions, non-inline implementation
   and associated test sources in Doxygen's `INPUT`, together with
   `src/globals_defs.hh` for the output declaration and definition macros.
   Include the C/C++ implementation paths listed in the specifications'
   `SOURCE` fields, including template definitions and non-inline bodies.
   Enable private-member extraction for internal helper contracts so both
   directions of those trace links are published. The numerical
   declaration/definition macros must expand so their annotations
   attach to the generated functions. `PPL_U(x)=x` matches the generated
   configuration header. Check that numerical wrapper links name functions
   such as `assign_r` and `add_assign_r`, rather than macro placeholders.
   Expand `PPL_DEFINE_COMPARE_OP` and `PPL_DEFINE_COMPARE` so comparison
   declarations link to their generated function bodies.
   Retain the project's documentation groups and referenced manual sections.
   Match preprocessing to the
   documented configuration, including `PPL_THREAD_SAFE` for thread-safe builds
   and the selected assertion regime. Match the native binary-format
   definitions and ``PPL_CXX_*_BINARY_FORMAT`` selections to the selected
   compiler ABI. Match `PPL_HAVE_DECL_FMA*` and
   `FP_FAST_FMA*` to the selected native accumulation path; inspect both the
   fast fused and fallback variants when publishing those contracts. Then run
   Doxygen.

5. Publish the requirement links using the exact symbol identifiers in
   Doxygen's XML output:

   ```sh
   python3 /path/to/source/doc/requirements/repair_doxygen_requirements_html.py \
     /path/to/doxygen/output \
     --output /path/to/doxygen/output/html/requirements.html
   ```

   Doxygen can resolve equally named functions, including overloads and test
   entry points, to the wrong HTML destination, or leave an association as
   plain text. This step uses the ordered XML associations, checks each exact
   entity's forward requirement link and its HTML destination, then corrects
   the requirement relation links. It preserves the original page as
   `requirements.native.html`. Other HTML pages, source listings and XML
   remain unchanged. A failed validation stops publication before replacing
   the page. Run this step once on fresh Doxygen output.

6. Finish static navigation using the same finalizer as the API manuals:

   ```sh
   perl /path/to/source/doc/fix_html_navigation.pl /path/to/doxygen/output/html
   ```

   Move the preserved `requirements.native.html` diagnostic page outside the
   published HTML directory before running the finalizer. Validate the
   corrected requirements page and all forward and reverse associations;
   do not suppress their failures. The finalizer repairs only evidenced
   navigation metadata and rejects unknown broken local targets. StrictDoc
   UID destinations are validated through the exported project map and the
   concrete page anchors; the UID resolver itself must also be present.

Keep `PPL_NATIVE_FLOAT_INLINE_DEFINITIONS` outside `ENABLED_SECTIONS`.
Extract the native `Float<long double>` declarations and retain its inline
definitions in the source browser.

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

With `PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS`, include the five status
`*_idefs.hh` fragments as independent inputs. Their owners then contain
forward declarations and the fragments provide qualified nested definitions;
this preserves the actual source file and line destinations. Without that
macro, the compiler-layout path instead includes the fragments inside their
owners: do not parse the bare fragments independently in that mode. Match
these choices as a pair, and check for duplicate or incorrectly scoped classes.
Expand `PPL_OUTPUT_TEMPLATE_DEFINITIONS` and
`PPL_OUTPUT_TEMPLATE_DEFINITIONS_ASCII_ONLY` for template output helpers. Trace the shared macro body as well as the concrete declaration when
a method is generated by that macro.

For independently parsed headers that use those output-template macros
without including `globals_defs.hh`, also supply their definitions through
`PREDEFINED`. Extract the definitions from `globals_defs.hh`, joining their
continued lines; keep the published macro bodies identical to the source.

## C++ rational-grid scalar queries

[C++ rational-grid scalar queries](cpp/grid-scalar-queries.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001265 | Exact directional boundedness of affine expressions on grids |
| PPL-SPEC-001266 | Exact rational-grid supremum and attainment |
| PPL-SPEC-001267 | Exact rational-grid infimum and attainment |
| PPL-SPEC-001268 | Point witnesses for rational-grid maximization |
| PPL-SPEC-001269 | Point witnesses for rational-grid minimization |
| PPL-SPEC-001270 | Exact affine-image frequency and closest value on rational grids |

## C++ rational-grid generator insertion

[C++ rational-grid generator insertion](cpp/grid-generator-insertion.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001271 | Copying bulk insertion of rational-grid generators |
| PPL-SPEC-001272 | Recycling bulk insertion of rational-grid generators |
| PPL-SPEC-001273 | Copying insertion of a single rational-grid generator |

## C++ rational-grid refinement

[Interface contracts](cpp/grid-refinement.sdoc).

| UID | Contract |
| --- | --- |
| PPL-SPEC-001274 | Single congruence addition and refinement |
| PPL-SPEC-001275 | Copying congruence-system addition and refinement |
| PPL-SPEC-001276 | Recycling congruence-system addition |
| PPL-SPEC-001277 | Strict addition of a single linear constraint |
| PPL-SPEC-001278 | Copying and recycling strict constraint-system addition |
| PPL-SPEC-001279 | Conservative refinement by linear constraints |
| PPL-SPEC-001280 | Equality-constraint extraction and minimization |

## C++ rational-grid set operations

[Interface contracts](cpp/grid-set-operations.sdoc).

| UID | Contract |
| --- | --- |
| PPL-SPEC-001281 | Exact rational-grid intersection |
| PPL-SPEC-001282 | Least containing rational grid |
| PPL-SPEC-001283 | Conditional exact rational-grid union |
| PPL-SPEC-001284 | Least-grid abstraction of set difference |
| PPL-SPEC-001285 | Context-preserving grid simplification |
| PPL-SPEC-001286 | Coordinate cylindrification |

## C++ rational-grid affine transfers

[Interface contracts](cpp/grid-affine-transfers.sdoc).

| UID | Contract |
| --- | --- |
| PPL-SPEC-001287 | Exact rational affine image |
| PPL-SPEC-001288 | Exact rational affine preimage |
| PPL-SPEC-001289 | Generalized variable affine image |
| PPL-SPEC-001290 | Generalized variable affine preimage |
| PPL-SPEC-001291 | Generalized expression affine image |
| PPL-SPEC-001292 | Generalized expression affine preimage |
| PPL-SPEC-001293 | Bounded affine image abstraction |
| PPL-SPEC-001294 | Bounded affine preimage abstraction |

## C++ rational-grid coordinates

[Interface contracts](cpp/grid-coordinates.sdoc).

| UID | Contract |
| --- | --- |
| PPL-SPEC-001295 | Free-coordinate extension |
| PPL-SPEC-001296 | Zero-coordinate extension |
| PPL-SPEC-001297 | Ordered Cartesian concatenation |
| PPL-SPEC-001298 | Selected-coordinate existential projection |
| PPL-SPEC-001299 | Prefix-coordinate existential projection |
| PPL-SPEC-001300 | Injective coordinate remapping |
| PPL-SPEC-001301 | Conditional coordinate replication |
| PPL-SPEC-001302 | Least-grid folding of coordinate alternatives |

## C++ rational-grid evolution

[Interface contracts](cpp/grid-evolution.sdoc).

| UID | Contract |
| --- | --- |
| PPL-SPEC-001303 | Integer-time-elapse grid abstraction |
| PPL-SPEC-001304 | Exact integer-coordinate restriction |
| PPL-SPEC-001305 | Bounded-integer wrapping abstraction |
| PPL-SPEC-001306 | Grid topological closure |

## C++ rational-grid convergence

[Interface contracts](cpp/grid-convergence.sdoc).

| UID | Contract |
| --- | --- |
| PPL-SPEC-001307 | Congruence widening and finite delay |
| PPL-SPEC-001308 | Generator widening and finite delay |
| PPL-SPEC-001309 | Representation-selected default grid widening |
| PPL-SPEC-001310 | Congruence-limited extrapolations |
| PPL-SPEC-001311 | Grid convergence certificates |

## C++ rational-grid conversions

[Interface contracts](cpp/grid-conversions.sdoc).

| UID | Contract |
| --- | --- |
| PPL-SPEC-001312 | Grid construction from boxes |
| PPL-SPEC-001313 | Grid construction from bounded-difference shapes |
| PPL-SPEC-001314 | Grid construction from octagonal shapes |
| PPL-SPEC-001315 | Grid construction from polyhedra |

## Convex polyhedra

- [Affine](cpp/polyhedron-affine.sdoc)
- [Convergence](cpp/polyhedron-convergence.sdoc)
- [Coordinates](cpp/polyhedron-coordinates.sdoc)
- [Evolution](cpp/polyhedron-evolution.sdoc)
- [Floating forms](cpp/polyhedron-floating-forms.sdoc)
- [Operations](cpp/polyhedron-operations.sdoc)
- [Persistence](cpp/polyhedron-persistence.sdoc)
- [Queries](cpp/polyhedron-queries.sdoc)
- [Values](cpp/polyhedron-values.sdoc)

## Mixed integer and parametric optimization and affine ranking

[Solver valid use](cpp/solver-valid-use.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001466 | Optimization and ranking valid use |

[Mip values](cpp/mip-values.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001467 | Mixed integer problem values |
| PPL-SPEC-001468 | Trivial mixed integer construction and dimensions |
| PPL-SPEC-001469 | Mixed integer construction from constraints |
| PPL-SPEC-001470 | Mixed integer copying, exchange and reset |
| PPL-SPEC-001471 | Mixed integer descriptor views and iterators |

[Mip incremental](cpp/mip-incremental.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001472 | Mixed integer constraint and dimension additions |
| PPL-SPEC-001473 | Mixed integer integrality additions |
| PPL-SPEC-001474 | Mixed integer objective and mode updates |

[Mip solving](cpp/mip-solving.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001475 | Mixed integer satisfiability |
| PPL-SPEC-001476 | Mixed integer optimization outcomes |
| PPL-SPEC-001477 | Mixed integer objective evaluation |
| PPL-SPEC-001478 | Mixed integer feasible witness access |
| PPL-SPEC-001479 | Mixed integer optimal witnesses and values |
| PPL-SPEC-001480 | Mixed integer pricing controls |
| [PPL-SPEC-001651](cpp/mip-solving.sdoc) | Point-coordinate integrality predicate |
| [PPL-SPEC-001652](cpp/mip-solving.sdoc) | Fractional branching-variable selection |

[Mip persistence](cpp/mip-persistence.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001481 | Reloadable mixed integer solver representations |
| PPL-SPEC-001482 | Mixed integer diagnostics, display and storage |

[Pip values](cpp/pip-values.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001483 | Parametric integer problem meaning |
| PPL-SPEC-001484 | Parametric integer construction and dimensions |
| PPL-SPEC-001485 | Parametric integer copying, exchange and reset |

[Pip incremental](cpp/pip-incremental.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001486 | Parametric integer coordinate growth |
| PPL-SPEC-001487 | Parametric coordinate selection and descriptor views |
| PPL-SPEC-001488 | Parametric constraint refinement |

[Pip solving](cpp/pip-solving.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001489 | Parametric solver outcomes and satisfiability |
| PPL-SPEC-001490 | Parametric solution-tree access |
| PPL-SPEC-001491 | Parametric cutting and pivot controls |
| PPL-SPEC-001492 | Parametric big-parameter designation |
| PPL-SPEC-001741 | Integer feasibility of parametric compatibility contexts |

[Pip persistence](cpp/pip-persistence.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001493 | Parametric solution display |
| PPL-SPEC-001494 | Reloadable parametric solver representations |
| PPL-SPEC-001495 | Parametric diagnostics and storage accounting |

[Pip trees](cpp/pip-trees.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001496 | Parametric tree interpretation and artificial scope |
| PPL-SPEC-001497 | Parametric node guards and artificial-parameter views |
| PPL-SPEC-001498 | Parametric tree ownership associations |
| PPL-SPEC-001499 | Parametric tree cloning and lifetime |
| PPL-SPEC-001500 | Artificial parameter construction and value operations |
| PPL-SPEC-001501 | Artificial parameter persistence and diagnostics |
| PPL-SPEC-001502 | Reloadable parametric tree structure |
| PPL-SPEC-001503 | Parametric solution leaves and coordinate values |
| PPL-SPEC-001504 | Parametric decision nodes and branches |
| PPL-SPEC-001505 | Parametric tree diagnostics, display and memory |

[Affine ranking](cpp/affine-ranking.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001506 | Transition encoding and ranking interpretation |
| PPL-SPEC-001507 | MS termination test outcomes |
| PPL-SPEC-001508 | MS affine ranking witnesses |
| PPL-SPEC-001509 | Normalized MS affine ranking spaces |
| PPL-SPEC-001510 | MS affine quasi-ranking spaces |
| PPL-SPEC-001511 | PR termination test outcomes |
| PPL-SPEC-001512 | PR affine ranking witnesses |
| PPL-SPEC-001513 | PR affine ranking spaces |

## C++ convex-polyhedron values

[C++ convex-polyhedron values](cpp/polyhedron-values.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001316](cpp/polyhedron-values.sdoc) | Polyhedral values, coefficient profile and valid use |
| [PPL-SPEC-001317](cpp/polyhedron-values.sdoc) | Dimensioned empty and universe polyhedra |
| [PPL-SPEC-001318](cpp/polyhedron-values.sdoc) | Owned polyhedron copying, assignment and exchange |
| [PPL-SPEC-001319](cpp/polyhedron-values.sdoc) | Polyhedron construction from constraints |
| [PPL-SPEC-001320](cpp/polyhedron-values.sdoc) | Polyhedron construction from generators |
| [PPL-SPEC-001321](cpp/polyhedron-values.sdoc) | Polyhedron construction from representable congruences |
| [PPL-SPEC-001322](cpp/polyhedron-values.sdoc) | Closed and NNC value conversion |
| [PPL-SPEC-001323](cpp/polyhedron-values.sdoc) | Polyhedron conversion from boxes |
| [PPL-SPEC-001324](cpp/polyhedron-values.sdoc) | Polyhedron conversion from difference and octagonal shapes |
| [PPL-SPEC-001325](cpp/polyhedron-values.sdoc) | Polyhedral affine hull of a rational grid |

## C++ convex-polyhedron queries

[C++ convex-polyhedron queries](cpp/polyhedron-queries.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001326](cpp/polyhedron-queries.sdoc) | Polyhedron ambient and affine dimensions |
| [PPL-SPEC-001327](cpp/polyhedron-queries.sdoc) | Equivalent borrowed polyhedral descriptions |
| [PPL-SPEC-001328](cpp/polyhedron-queries.sdoc) | Polyhedral equality-congruence extraction |
| [PPL-SPEC-001329](cpp/polyhedron-queries.sdoc) | Exact elementary polyhedral predicates |
| [PPL-SPEC-001330](cpp/polyhedron-queries.sdoc) | Exact integer-point existence in polyhedra |
| [PPL-SPEC-001331](cpp/polyhedron-queries.sdoc) | Polyhedral set comparison and hashing |
| [PPL-SPEC-001332](cpp/polyhedron-queries.sdoc) | Exact polyhedron relation with a constraint |
| [PPL-SPEC-001333](cpp/polyhedron-queries.sdoc) | Exact polyhedron relation with a generator |
| [PPL-SPEC-001334](cpp/polyhedron-queries.sdoc) | Exact polyhedron relation with a congruence |
| [PPL-SPEC-001335](cpp/polyhedron-queries.sdoc) | Polyhedral coordinate and expression boundedness |
| [PPL-SPEC-001336](cpp/polyhedron-queries.sdoc) | Exact rational polyhedral extrema and witnesses |
| [PPL-SPEC-001337](cpp/polyhedron-queries.sdoc) | Constant affine-expression frequency in polyhedra |

## C++ convex-polyhedron operations

[C++ convex-polyhedron operations](cpp/polyhedron-operations.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001338](cpp/polyhedron-operations.sdoc) | Polyhedral constraint addition and refinement |
| [PPL-SPEC-001339](cpp/polyhedron-operations.sdoc) | Polyhedral congruence addition and conservative refinement |
| [PPL-SPEC-001340](cpp/polyhedron-operations.sdoc) | Polyhedral generator insertion |
| [PPL-SPEC-001341](cpp/polyhedron-operations.sdoc) | Exact polyhedral intersection |
| [PPL-SPEC-001342](cpp/polyhedron-operations.sdoc) | Polyhedral hull and exact-union recognition |
| [PPL-SPEC-001343](cpp/polyhedron-operations.sdoc) | Polyhedral enclosure of set difference |
| [PPL-SPEC-001344](cpp/polyhedron-operations.sdoc) | Polyhedral context-preserving simplification |

## C++ convex-polyhedron coordinates

[C++ convex-polyhedron coordinates](cpp/polyhedron-coordinates.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001345](cpp/polyhedron-coordinates.sdoc) | Exact polyhedral cylindrification |
| [PPL-SPEC-001354](cpp/polyhedron-coordinates.sdoc) | Polyhedral coordinate growth |
| [PPL-SPEC-001355](cpp/polyhedron-coordinates.sdoc) | Exact polyhedral Cartesian concatenation |
| [PPL-SPEC-001356](cpp/polyhedron-coordinates.sdoc) | Exact polyhedral coordinate deletion |
| [PPL-SPEC-001357](cpp/polyhedron-coordinates.sdoc) | Exact partial coordinate mapping of polyhedra |
| [PPL-SPEC-001358](cpp/polyhedron-coordinates.sdoc) | Polyhedral coordinate expansion |
| [PPL-SPEC-001359](cpp/polyhedron-coordinates.sdoc) | Polyhedral coordinate folding |

## C++ convex-polyhedron affine

[C++ convex-polyhedron affine](cpp/polyhedron-affine.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001346](cpp/polyhedron-affine.sdoc) | Exact rational polyhedral image |
| [PPL-SPEC-001347](cpp/polyhedron-affine.sdoc) | Exact rational polyhedral preimage |
| [PPL-SPEC-001348](cpp/polyhedron-affine.sdoc) | Polyhedral variable-update relational image |
| [PPL-SPEC-001349](cpp/polyhedron-affine.sdoc) | Polyhedral variable-update relational preimage |
| [PPL-SPEC-001350](cpp/polyhedron-affine.sdoc) | Polyhedral expression-update relational image |
| [PPL-SPEC-001351](cpp/polyhedron-affine.sdoc) | Polyhedral expression-update relational preimage |
| [PPL-SPEC-001352](cpp/polyhedron-affine.sdoc) | Exact bounded polyhedral affine image |
| [PPL-SPEC-001353](cpp/polyhedron-affine.sdoc) | Exact bounded polyhedral affine preimage |

## C++ convex-polyhedron evolution

[C++ convex-polyhedron evolution](cpp/polyhedron-evolution.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001360](cpp/polyhedron-evolution.sdoc) | Nonnegative polyhedral time elapse |
| [PPL-SPEC-001361](cpp/polyhedron-evolution.sdoc) | Positive polyhedral time elapse |
| [PPL-SPEC-001362](cpp/polyhedron-evolution.sdoc) | Integer-point-preserving polyhedral restriction |
| [PPL-SPEC-001363](cpp/polyhedron-evolution.sdoc) | Sound bounded-integer wrapping in polyhedra |
| [PPL-SPEC-001364](cpp/polyhedron-evolution.sdoc) | Exact polyhedral topological closure |

## C++ convex-polyhedron convergence

[C++ convex-polyhedron convergence](cpp/polyhedron-convergence.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001365](cpp/polyhedron-convergence.sdoc) | H79 polyhedral widening |
| [PPL-SPEC-001366](cpp/polyhedron-convergence.sdoc) | BHRZ03 polyhedral widening |
| [PPL-SPEC-001367](cpp/polyhedron-convergence.sdoc) | Limited H79 polyhedral extrapolation |
| [PPL-SPEC-001368](cpp/polyhedron-convergence.sdoc) | Bounded H79 polyhedral extrapolation |
| [PPL-SPEC-001369](cpp/polyhedron-convergence.sdoc) | Limited BHRZ03 polyhedral extrapolation |
| [PPL-SPEC-001370](cpp/polyhedron-convergence.sdoc) | Bounded BHRZ03 polyhedral extrapolation |
| [PPL-SPEC-001371](cpp/polyhedron-convergence.sdoc) | H79 convergence certificate values and comparisons |
| [PPL-SPEC-001372](cpp/polyhedron-convergence.sdoc) | BHRZ03 convergence certificate values and comparisons |

## C++ convex-polyhedron persistence

[C++ convex-polyhedron persistence](cpp/polyhedron-persistence.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001373](cpp/polyhedron-persistence.sdoc) | Reloadable polyhedral ASCII descriptions |
| [PPL-SPEC-001374](cpp/polyhedron-persistence.sdoc) | Polyhedral memory accounting |
| [PPL-SPEC-001375](cpp/polyhedron-persistence.sdoc) | Polyhedron representation invariant query |

## C++ convex-polyhedron floating forms

[C++ convex-polyhedron floating forms](cpp/polyhedron-floating-forms.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001376](cpp/polyhedron-floating-forms.sdoc) | Sound polyhedral filtering by interval linear forms |
| [PPL-SPEC-001377](cpp/polyhedron-floating-forms.sdoc) | Sound polyhedral image of interval linear forms |
| [PPL-SPEC-001378](cpp/polyhedron-floating-forms.sdoc) | Polyhedral refinement of a floating interval store |

## C++ compound values

[C++ compound values](cpp/compound-values.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001379](cpp/compound-values.sdoc) | Compound-domain values and valid use |

## C++ powerset foundations

[C++ powerset foundations](cpp/powerset-foundations.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001380](cpp/powerset-foundations.sdoc) | Generic powerset construction and ownership |
| [PPL-SPEC-001381](cpp/powerset-foundations.sdoc) | Generic powerset entailment and equality |
| [PPL-SPEC-001382](cpp/powerset-foundations.sdoc) | Generic powerset traversal and erasure |
| [PPL-SPEC-001383](cpp/powerset-foundations.sdoc) | Omega reduction of generic powersets |
| [PPL-SPEC-001384](cpp/powerset-foundations.sdoc) | Disjunctive insertion and exact powerset union |
| [PPL-SPEC-001385](cpp/powerset-foundations.sdoc) | Pairwise lifting and generic powerset meet |
| [PPL-SPEC-001386](cpp/powerset-foundations.sdoc) | Explicit powerset collapse |
| [PPL-SPEC-001387](cpp/powerset-foundations.sdoc) | Generic powerset diagnostics and memory accounting |

## C++ determinate values

[C++ determinate values](cpp/determinate-values.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001388](cpp/determinate-values.sdoc) | Determinate values and copy-on-write ownership |
| [PPL-SPEC-001389](cpp/determinate-values.sdoc) | Determinate order and distinguished values |
| [PPL-SPEC-001390](cpp/determinate-values.sdoc) | Determinate operations and binary lifting |
| [PPL-SPEC-001391](cpp/determinate-values.sdoc) | Determinate display, invariants and memory |

## C++ pointset powerset values

[C++ pointset powerset values](cpp/pointset-powerset-values.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001392](cpp/pointset-powerset-values.sdoc) | Dimensioned pointset-powerset construction |
| [PPL-SPEC-001393](cpp/pointset-powerset-values.sdoc) | Pointset-powerset copying, assignment and exchange |
| [PPL-SPEC-001394](cpp/pointset-powerset-values.sdoc) | Pointset-powerset construction from descriptor systems |
| [PPL-SPEC-001395](cpp/pointset-powerset-values.sdoc) | Pointset-powerset construction from a simple domain |
| [PPL-SPEC-001396](cpp/pointset-powerset-values.sdoc) | Cross-base powerset conversion and assignment |
| [PPL-SPEC-001397](cpp/pointset-powerset-values.sdoc) | Pointset-powerset construction from a product |
| [PPL-SPEC-001398](cpp/pointset-powerset-values.sdoc) | Insertion of pointset disjuncts |

## C++ pointset powerset queries

[C++ pointset powerset queries](cpp/pointset-powerset-queries.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001399](cpp/pointset-powerset-queries.sdoc) | Pointset-powerset empty and universe queries |
| [PPL-SPEC-001400](cpp/pointset-powerset-queries.sdoc) | Affine dimension of a pointset powerset |
| [PPL-SPEC-001401](cpp/pointset-powerset-queries.sdoc) | Pointset-powerset structural shape queries |
| [PPL-SPEC-001402](cpp/pointset-powerset-queries.sdoc) | Pointset-powerset structural set relations |
| [PPL-SPEC-001403](cpp/pointset-powerset-queries.sdoc) | Geometric powerset coverage and equality |
| [PPL-SPEC-001404](cpp/pointset-powerset-queries.sdoc) | Pointset-powerset directional bound tests |
| [PPL-SPEC-001405](cpp/pointset-powerset-queries.sdoc) | Pointset-powerset extrema and witnesses |
| [PPL-SPEC-001406](cpp/pointset-powerset-queries.sdoc) | Pointset-powerset descriptor relations |

## C++ pointset powerset operations

[C++ pointset powerset operations](cpp/pointset-powerset-operations.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001407](cpp/pointset-powerset-operations.sdoc) | Lifted constraint addition and refinement |
| [PPL-SPEC-001408](cpp/pointset-powerset-operations.sdoc) | Lifted congruence addition and refinement |
| [PPL-SPEC-001409](cpp/pointset-powerset-operations.sdoc) | Lifted cylindrification |
| [PPL-SPEC-001410](cpp/pointset-powerset-operations.sdoc) | Lifted pointset-powerset intersection |
| [PPL-SPEC-001411](cpp/pointset-powerset-operations.sdoc) | Pointset-powerset set difference |
| [PPL-SPEC-001412](cpp/pointset-powerset-operations.sdoc) | Meet-preserving powerset context simplification |
| [PPL-SPEC-001424](cpp/pointset-powerset-operations.sdoc) | Powerset topological closure and time elapse |
| [PPL-SPEC-001425](cpp/pointset-powerset-operations.sdoc) | Powerset integer restriction and wrapping |

## C++ pointset powerset affine

[C++ pointset powerset affine](cpp/pointset-powerset-affine.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001413](cpp/pointset-powerset-affine.sdoc) | Lifted powerset image |
| [PPL-SPEC-001414](cpp/pointset-powerset-affine.sdoc) | Lifted powerset preimage |
| [PPL-SPEC-001415](cpp/pointset-powerset-affine.sdoc) | Lifted powerset generalized image |
| [PPL-SPEC-001416](cpp/pointset-powerset-affine.sdoc) | Lifted powerset generalized preimage |
| [PPL-SPEC-001417](cpp/pointset-powerset-affine.sdoc) | Lifted powerset bounded image |
| [PPL-SPEC-001418](cpp/pointset-powerset-affine.sdoc) | Lifted powerset bounded preimage |
| [PPL-SPEC-001419](cpp/pointset-powerset-affine.sdoc) | Lifted expression-to-expression affine relations |

## C++ pointset powerset coordinates

[C++ pointset powerset coordinates](cpp/pointset-powerset-coordinates.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001420](cpp/pointset-powerset-coordinates.sdoc) | Pointset-powerset coordinate growth |
| [PPL-SPEC-001421](cpp/pointset-powerset-coordinates.sdoc) | Pointset-powerset projection and coordinate mapping |
| [PPL-SPEC-001422](cpp/pointset-powerset-coordinates.sdoc) | Pointset-powerset dimension expansion and folding |
| [PPL-SPEC-001423](cpp/pointset-powerset-coordinates.sdoc) | Pointset-powerset concatenation |

## C++ pointset powerset convergence

[C++ pointset powerset convergence](cpp/pointset-powerset-convergence.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001426](cpp/pointset-powerset-convergence.sdoc) | Exact pairwise powerset reduction |
| [PPL-SPEC-001427](cpp/pointset-powerset-convergence.sdoc) | BGP99 powerset extrapolation |
| [PPL-SPEC-001428](cpp/pointset-powerset-convergence.sdoc) | Certificate-based powerset widening |

## C++ compound partitions

[C++ compound partitions](cpp/compound-partitions.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001429](cpp/compound-partitions.sdoc) | Exact linear polyhedron partitioning |
| [PPL-SPEC-001430](cpp/compound-partitions.sdoc) | Finite and approximate grid partitioning |

## C++ compound persistence

[C++ compound persistence](cpp/compound-persistence.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001431](cpp/compound-persistence.sdoc) | Reloadable pointset-powerset representations |
| [PPL-SPEC-001432](cpp/compound-persistence.sdoc) | Pointset-powerset diagnostics, display and hash |
| [PPL-SPEC-001464](cpp/compound-persistence.sdoc) | Reloadable product representations |
| [PPL-SPEC-001465](cpp/compound-persistence.sdoc) | Product diagnostics, display, memory and hash |

## C++ product values

[C++ product values](cpp/product-values.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001433](cpp/product-values.sdoc) | Partially reduced product values and policy aliases |
| [PPL-SPEC-001434](cpp/product-values.sdoc) | Dimensioned product construction and extent |
| [PPL-SPEC-001435](cpp/product-values.sdoc) | Product copying, assignment and exchange |
| [PPL-SPEC-001436](cpp/product-values.sdoc) | Product construction from descriptor systems |
| [PPL-SPEC-001437](cpp/product-values.sdoc) | Conversions to a product |

## C++ product reductions

[C++ product reductions](cpp/product-reductions.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001438](cpp/product-reductions.sdoc) | Direct and smash reduction policies |
| [PPL-SPEC-001439](cpp/product-reductions.sdoc) | Constraint-sharing product reduction |
| [PPL-SPEC-001440](cpp/product-reductions.sdoc) | Congruence-sharing product reduction |
| [PPL-SPEC-001441](cpp/product-reductions.sdoc) | Shape-preserving product reduction |
| [PPL-SPEC-001442](cpp/product-reductions.sdoc) | Lazy product reduction and component views |

## C++ product queries

[C++ product queries](cpp/product-queries.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001443](cpp/product-queries.sdoc) | Product constraint and congruence exports |
| [PPL-SPEC-001444](cpp/product-queries.sdoc) | Component-based product property tests |
| [PPL-SPEC-001445](cpp/product-queries.sdoc) | Component-based product descriptor relations |
| [PPL-SPEC-001446](cpp/product-queries.sdoc) | Component-selected product bounds and witnesses |
| [PPL-SPEC-001447](cpp/product-queries.sdoc) | Product component order and equality |

## C++ product operations

[C++ product operations](cpp/product-operations.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001448](cpp/product-operations.sdoc) | Product descriptor addition, refinement and recycling |
| [PPL-SPEC-001449](cpp/product-operations.sdoc) | Product intersection |
| [PPL-SPEC-001450](cpp/product-operations.sdoc) | Product component joins and component exactness |
| [PPL-SPEC-001451](cpp/product-operations.sdoc) | Sound product set difference |
| [PPL-SPEC-001461](cpp/product-operations.sdoc) | Product closure and time elapse |
| [PPL-SPEC-001462](cpp/product-operations.sdoc) | Product integer-coordinate tightening |

## C++ product affine

[C++ product affine](cpp/product-affine.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001452](cpp/product-affine.sdoc) | Componentwise product image |
| [PPL-SPEC-001453](cpp/product-affine.sdoc) | Componentwise product preimage |
| [PPL-SPEC-001454](cpp/product-affine.sdoc) | Componentwise product generalized image |
| [PPL-SPEC-001455](cpp/product-affine.sdoc) | Componentwise product generalized preimage |
| [PPL-SPEC-001456](cpp/product-affine.sdoc) | Componentwise product bounded image |
| [PPL-SPEC-001457](cpp/product-affine.sdoc) | Componentwise product bounded preimage |
| [PPL-SPEC-001458](cpp/product-affine.sdoc) | Product expression-to-expression affine relations |

## C++ product coordinates

[C++ product coordinates](cpp/product-coordinates.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001459](cpp/product-coordinates.sdoc) | Product coordinate operations |
| [PPL-SPEC-001460](cpp/product-coordinates.sdoc) | Product concatenation |

## C++ product convergence

[C++ product convergence](cpp/product-convergence.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001463](cpp/product-convergence.sdoc) | Product component widening and convergence scope |

## Borrowed affine-expression views

[Borrowed affine-expression views](cpp/expression-adapters.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001566](cpp/expression-adapters.sdoc) | Borrowed expression-view construction and one-level access |
| [PPL-SPEC-001567](cpp/expression-adapters.sdoc) | Expression-view coefficients, iterators and independent row export |
| [PPL-SPEC-001568](cpp/expression-adapters.sdoc) | Expression-view predicates, coefficient ranges and support filtering |
| [PPL-SPEC-001569](cpp/expression-adapters.sdoc) | Expression view with a hidden inhomogeneous coefficient |
| [PPL-SPEC-001570](cpp/expression-adapters.sdoc) | Expression view with an optional hidden final coordinate |

## Borrowed widening-function wrappers

[Borrowed widening-function wrappers](cpp/widening-functions.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001571](cpp/widening-functions.sdoc) | Selected widening-method delegation |
| [PPL-SPEC-001572](cpp/widening-functions.sdoc) | Limited widening with borrowed limiting constraints |

## Byte-stream adapters

[Byte-stream adapters](cpp/stream-buffers.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001573](cpp/stream-buffers.sdoc) | Callback input protocol, lookahead and single-character putback |
| [PPL-SPEC-001574](cpp/stream-buffers.sdoc) | Callback output, synchronization and failure propagation |
| [PPL-SPEC-001575](cpp/stream-buffers.sdoc) | Borrowed stdio input and putback |
| [PPL-SPEC-001576](cpp/stream-buffers.sdoc) | Borrowed stdio output and synchronization |

## Byte-oriented text wrapping

[Byte-oriented text wrapping](cpp/text-wrapping.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001577](cpp/text-wrapping.sdoc) | Text-wrapping separators, widths and indentation |

## Library version and banner access

[Library version and banner access](cpp/version.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001578](cpp/version.sdoc) | Configured version components and borrowed metadata strings |

## Polyhedron internal status

[Polyhedron internal status](cpp/polyhedron-status.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001602](cpp/polyhedron-status.sdoc) | Polyhedron internal status value ownership and prerequisites |
| [PPL-SPEC-001603](cpp/polyhedron-status.sdoc) | Polyhedron internal status flag queries and transitions |
| [PPL-SPEC-001604](cpp/polyhedron-status.sdoc) | Polyhedron internal status consistency predicate |
| [PPL-SPEC-001605](cpp/polyhedron-status.sdoc) | Polyhedron internal status signed-keyword export |
| [PPL-SPEC-001606](cpp/polyhedron-status.sdoc) | Polyhedron internal status signed-keyword loading and rejection |

## Grid internal status

[Grid internal status](cpp/grid-status.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001607](cpp/grid-status.sdoc) | Grid internal status value ownership and prerequisites |
| [PPL-SPEC-001608](cpp/grid-status.sdoc) | Grid internal status flag queries and transitions |
| [PPL-SPEC-001609](cpp/grid-status.sdoc) | Grid internal status consistency predicate |
| [PPL-SPEC-001610](cpp/grid-status.sdoc) | Grid internal status signed-keyword export |
| [PPL-SPEC-001611](cpp/grid-status.sdoc) | Grid internal status signed-keyword loading and rejection |

## BD_Shape<T> internal status

[BD_Shape<T> internal status](cpp/bd-shape-status.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001612](cpp/bd-shape-status.sdoc) | BD_Shape&lt;T&gt; internal status value ownership and prerequisites |
| [PPL-SPEC-001613](cpp/bd-shape-status.sdoc) | BD_Shape&lt;T&gt; internal status flag queries and transitions |
| [PPL-SPEC-001614](cpp/bd-shape-status.sdoc) | BD_Shape&lt;T&gt; internal status consistency predicate |
| [PPL-SPEC-001615](cpp/bd-shape-status.sdoc) | BD_Shape&lt;T&gt; internal status signed-keyword export |
| [PPL-SPEC-001616](cpp/bd-shape-status.sdoc) | BD_Shape&lt;T&gt; internal status signed-keyword loading and rejection |

## Octagonal_Shape<T> internal status

[Octagonal_Shape<T> internal status](cpp/octagonal-shape-status.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001617](cpp/octagonal-shape-status.sdoc) | Octagonal_Shape&lt;T&gt; internal status value ownership and prerequisites |
| [PPL-SPEC-001618](cpp/octagonal-shape-status.sdoc) | Octagonal_Shape&lt;T&gt; internal status flag queries and transitions |
| [PPL-SPEC-001619](cpp/octagonal-shape-status.sdoc) | Octagonal_Shape&lt;T&gt; internal status consistency predicate |
| [PPL-SPEC-001620](cpp/octagonal-shape-status.sdoc) | Octagonal_Shape&lt;T&gt; internal status signed-keyword export |
| [PPL-SPEC-001621](cpp/octagonal-shape-status.sdoc) | Octagonal_Shape&lt;T&gt; internal status signed-keyword loading and rejection |

## Internal numerical and common scalar helpers

[Internal numerical and common scalar helpers](cpp/numerical-helpers.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001630](cpp/numerical-helpers.sdoc) | Native unsigned bit positions |
| [PPL-SPEC-001631](cpp/numerical-helpers.sdoc) | Dimension arithmetic, capacity and common access helpers |
| [PPL-SPEC-001632](cpp/numerical-helpers.sdoc) | Raw scalar memory accounting |
| [PPL-SPEC-001633](cpp/numerical-helpers.sdoc) | Assignment, swap and invariant dispatch |
| [PPL-SPEC-001634](cpp/numerical-helpers.sdoc) | Representation-selector ASCII records |
| [PPL-SPEC-001635](cpp/numerical-helpers.sdoc) | Exact comparison of short sums through directed filters |
| [PPL-SPEC-001636](cpp/numerical-helpers.sdoc) | Raw scalar placement construction and exact assignment |
| [PPL-SPEC-001637](cpp/numerical-helpers.sdoc) | Native floating storage, neighbors and precision barriers |
| [PPL-SPEC-001638](cpp/numerical-helpers.sdoc) | Configured FPU backend control and status |
| [PPL-SPEC-001650](cpp/numerical-helpers.sdoc) | Native finite affine interval congruence classification |
| [PPL-SPEC-001663](cpp/numerical-helpers.sdoc) | Native integer overflow primitives |
| [PPL-SPEC-001708](cpp/numerical-helpers.sdoc) | Certified finite scalar embeddings |
| [PPL-SPEC-001709](cpp/numerical-helpers.sdoc) | Integral constant representability and type selection |
| [PPL-SPEC-001725](cpp/numerical-helpers.sdoc) | Configured native gradual-underflow environment probe |

## Native coefficient lifetime and scalar support adapters

[Native coefficient lifetime and scalar support adapters](cpp/scalar-support.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001639](cpp/scalar-support.sdoc) | Native integral checked-number value move |
| [PPL-SPEC-001640](cpp/scalar-support.sdoc) | Consuming coefficient relocation |
| [PPL-SPEC-001641](cpp/scalar-support.sdoc) | Weakly relational extended-number policies |
| [PPL-SPEC-001642](cpp/scalar-support.sdoc) | Interval and scalar view adapters |
| [PPL-SPEC-001643](cpp/scalar-support.sdoc) | Borrowed or converted distance operands |
| [PPL-SPEC-001644](cpp/scalar-support.sdoc) | Common dimension validation and domain limit |

## Descriptor comparisons and revised PIP column support

[Descriptor comparisons and revised PIP column support](cpp/domain-support.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001645](cpp/domain-support.sdoc) | Descriptor collection identity and affine comparison |
| [PPL-SPEC-001646](cpp/domain-support.sdoc) | Exact comparison of revised PIP tableau columns |

## C++ command-line output pathname support

[C++ command-line output pathname support](cpp/command-line-output.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001657](cpp/command-line-output.sdoc) | Native output pathname construction for polyhedral conversion |
| [PPL-SPEC-001735](cpp/command-line-output.sdoc) | Conversion worker queue and shutdown protocol |

## C interface

[C valid use](c/c-valid-use.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001514 | C handles, arguments and successful outcomes |

[C runtime](c/c-runtime.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001515 | C library and thread lifecycle |
| PPL-SPEC-001516 | C failures and installed error notification |
| PPL-SPEC-001517 | C version, dimensions and published constants |
| PPL-SPEC-001518 | C rounding and irrational precision controls |
| PPL-SPEC-001552 | C signal timeout lifecycle |
| PPL-SPEC-001553 | C deterministic timeout lifecycle |

[C output](c/c-output.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001519 | C variable formatting and callback failures |
| PPL-SPEC-001520 | C textual output and allocated buffers |
| PPL-SPEC-001521 | C line wrapping and pointer failure result |
| PPL-SPEC-001522 | C reloadable FILE representations |

[C values](c/c-values.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001523 | C coefficient ownership, conversion and bounds |
| PPL-SPEC-001524 | C affine expression values and updates |
| PPL-SPEC-001525 | C affine expression queries |
| PPL-SPEC-001526 | C linear constraint values |
| PPL-SPEC-001527 | C linear constraint queries |
| PPL-SPEC-001528 | C polyhedral generator values |
| PPL-SPEC-001529 | C polyhedral generator queries |
| PPL-SPEC-001530 | C rational congruence values |
| PPL-SPEC-001531 | C rational congruence queries |
| PPL-SPEC-001532 | C grid generator values |
| PPL-SPEC-001533 | C grid generator queries |

[C systems](c/c-systems.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001534 | C constraint systems |
| PPL-SPEC-001535 | C generator systems |
| PPL-SPEC-001536 | C congruence systems |
| PPL-SPEC-001537 | C grid generator systems |
| PPL-SPEC-001538 | C descriptor-system iterator lifetimes |

[C mip](c/c-mip.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001539 | C mixed integer problem values |
| PPL-SPEC-001540 | C mixed integer descriptors and borrowing |
| PPL-SPEC-001541 | C mixed integer incremental updates |
| PPL-SPEC-001542 | C mixed integer solution outcomes and witnesses |
| PPL-SPEC-001543 | C mixed integer controls, validity and memory |

[C pip](c/c-pip.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001544 | C parametric problem values and ownership |
| PPL-SPEC-001545 | C parametric descriptors and parameter lists |
| PPL-SPEC-001546 | C parametric incremental updates |
| PPL-SPEC-001547 | C parametric outcomes and borrowed solution trees |
| PPL-SPEC-001548 | C parametric controls, big parameter and memory |
| PPL-SPEC-001549 | C solution-tree kind, guards, children and values |
| PPL-SPEC-001550 | C artificial-parameter expression and coefficient queries |
| PPL-SPEC-001551 | C artificial-parameter sequence traversal |

[C domains](c/c-domains.sdoc):

| Identifier | Interface contract |
| --- | --- |
| PPL-SPEC-001554 | C generated domain values and conversions |
| PPL-SPEC-001555 | C generated domain observations |
| PPL-SPEC-001556 | C generated system extraction ownership |
| PPL-SPEC-001557 | C generated domain transformations |
| PPL-SPEC-001558 | C generated affine transformations |
| PPL-SPEC-001559 | C generated dimension arrays and maps |
| PPL-SPEC-001560 | C generated convergence operations |
| PPL-SPEC-001561 | C finite-disjunction ownership and traversal |
| PPL-SPEC-001562 | C partition result ownership |
| PPL-SPEC-001563 | C affine-ranking outcomes and coefficient spaces |
| PPL-SPEC-001564 | C bounded integer wrapping |
| PPL-SPEC-001565 | C selected domains and generated dependencies |

## C++ generator distances and ordering

[C++ generator distances and stored ordering](cpp/generator-metrics-ordering.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001579 | Rectilinear distance between generator points |
| PPL-SPEC-001580 | Euclidean distance between generator points |
| PPL-SPEC-001581 | Maximum-coordinate distance between generator points |
| PPL-SPEC-001582 | Generator-distance admission, workspaces and dispatch |
| PPL-SPEC-001583 | Stored ordering of polyhedral generators |
| [PPL-SPEC-001653](cpp/generator-metrics-ordering.sdoc) | Admitted generator-distance evaluation kernel |

## C++ binary floating-format representations

[C++ binary floating-format representations](cpp/binary-float-representations.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001584 | Binary floating-format fields and numerical metadata |
| PPL-SPEC-001585 | Classification of raw binary floating encodings |
| PPL-SPEC-001586 | Raw floating sign inspection and negation |
| PPL-SPEC-001587 | Adjacent binary floating magnitudes |
| PPL-SPEC-001588 | Largest finite binary floating magnitude |
| PPL-SPEC-001589 | Assembly of binary floating fields from an integer significand |

## C++ hexadecimal floating-format metadata

[C++ hexadecimal floating-format metadata](cpp/hexadecimal-format-metadata.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001594 | IBM hexadecimal format metadata for expression analysis |

## C++ assertion and diagnostic helpers

[C++ assertion and diagnostic helpers](cpp/assertion-helpers.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001590 | Fatal unreachable and assertion diagnostics |
| PPL-SPEC-001591 | Enabled and disabled assertion evaluation |
| PPL-SPEC-001592 | Unreachable macro diagnostic selection |
| PPL-SPEC-001593 | Containment queries on independent value copies |

## C++ read-only bidirectional iterator adapters

[C++ read-only bidirectional iterator adapters](cpp/read-only-iterators.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001595 | Read-only iterator types, borrowed positions and value operations |
| PPL-SPEC-001596 | Read-only iterator element identity and const access |
| PPL-SPEC-001597 | Read-only iterator traversal and interoperable equality |

## C++ optional computational-weight profiling

[C++ optional computational-weight profiling](cpp/weight-profiler.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001598 | Optional profiler selection and instrumentation protocol |
| PPL-SPEC-001599 | Profiler clock boundaries and zero-iteration weight accounting |
| PPL-SPEC-001600 | Profiler sample classification and weighted statistics |
| PPL-SPEC-001601 | Profiler reports, lifetime output and startup calibration |

## Internal domain-status helpers

| Document | Identifiers |
| --- | --- |
| [Polyhedron status](cpp/polyhedron-status.sdoc) | PPL-SPEC-001602 through PPL-SPEC-001606 |
| [Grid status](cpp/grid-status.sdoc) | PPL-SPEC-001607 through PPL-SPEC-001611 |
| [BD_Shape<T> status](cpp/bd-shape-status.sdoc) | PPL-SPEC-001612 through PPL-SPEC-001616 |
| [Octagonal_Shape<T> status](cpp/octagonal-shape-status.sdoc) | PPL-SPEC-001617 through PPL-SPEC-001621 |

## Internal affine-expression backends

| Document | Identifiers |
| --- | --- |
| [Expression backends](cpp/expression-backends.sdoc) | PPL-SPEC-001622 through PPL-SPEC-001628 |

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001622](cpp/expression-backends.sdoc) | Internal affine value, coefficient storage and dispatch prerequisites |
| [PPL-SPEC-001623](cpp/expression-backends.sdoc) | Independent backend construction, copying and affine arithmetic |
| [PPL-SPEC-001624](cpp/expression-backends.sdoc) | Raw coefficient access, zero ranges, gcd and support filtering |
| [PPL-SPEC-001625](cpp/expression-backends.sdoc) | Range scaling and exact affine elimination |
| [PPL-SPEC-001626](cpp/expression-backends.sdoc) | Backend equality, comparison and common-variable queries |
| [PPL-SPEC-001627](cpp/expression-backends.sdoc) | Owned raw iterator handles and borrowed coefficient positions |
| [PPL-SPEC-001628](cpp/expression-backends.sdoc) | Backend row export, serialization, diagnostics and accounting |

The [coefficient-tree contracts](cpp/co-tree.sdoc) also specify its internal
complete-tree cursor in PPL-SPEC-001629.

## Internal numerical helpers

| Document | Identifiers |
| --- | --- |
| [Numerical helpers](cpp/numerical-helpers.sdoc) | PPL-SPEC-001630 through PPL-SPEC-001638; PPL-SPEC-001650; PPL-SPEC-001663; PPL-SPEC-001708; PPL-SPEC-001709 |

## C++ checked divisor special values

[C++ checked divisor special values](cpp/checked-divisor-specials.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001660 | Extended greatest common divisor and least common multiple |
| PPL-SPEC-001661 | Floating storage for exact integral Bezout computation |
| PPL-SPEC-001662 | Finite Bezout domain and nonfinite operand rejection |

## C++ geometric evolution and extrapolation

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001664](cpp/polyhedron-minkowski-sum.sdoc) | Exact Minkowski sum of polyhedra |
| [PPL-SPEC-001665](cpp/polyhedron-hpw01.sdoc) | HPW01 closed-polyhedron extrapolation |
| [PPL-SPEC-001666](cpp/polyhedron-chvatal.sdoc) | Bounded Chvatal half-pair refinement |
| [PPL-SPEC-001667](cpp/polyhedron-hh95.sdoc) | HH95 closed-polyhedron edge extrapolation |
| [PPL-SPEC-001668](cpp/mip-strict-admission.sdoc) | Integer-supported strict MIP admission |
| [PPL-SPEC-001671](cpp/mip-strict-kernels.sdoc) | Strict-row support and admission kernels |
| [PPL-SPEC-001669](cpp/mip-strict-feasibility.sdoc) | Exact strict mixed-integer feasibility |
| [PPL-SPEC-001680](cpp/mip-feasibility-witness.sdoc) | Exact strict mixed-integer feasibility witnesses |
| [PPL-SPEC-001681](cpp/mip-strict-optimization.sdoc) | Uniform strict-margin denominator |
| [PPL-SPEC-001682](cpp/mip-strict-optimization.sdoc) | Exact general strict mixed-integer optimization |
| [PPL-SPEC-001670](cpp/polyhedron-selected-integer.sdoc) | Selected-coordinate integer-point existence |

## C++ polyhedral enclosing approximations

[Polyhedral envelope and weak join](cpp/polyhedron-joins.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001672](cpp/polyhedron-joins.sdoc) | Polyhedral envelope from entry constraint descriptions |
| [PPL-SPEC-001673](cpp/polyhedron-joins.sdoc) | Captured inequality candidates for polyhedral approximations |
| [PPL-SPEC-001674](cpp/polyhedron-joins.sdoc) | Exact support queries for polyhedral approximations |
| [PPL-SPEC-001675](cpp/polyhedron-joins.sdoc) | Support backend selection for polyhedral approximations |
| [PPL-SPEC-001676](cpp/polyhedron-joins.sdoc) | Homogeneous directions for weak polyhedral join |
| [PPL-SPEC-001677](cpp/polyhedron-joins.sdoc) | Weak join with exact directional bounds and NNC attainment |
| [PPL-SPEC-001678](cpp/polyhedron-joins.sdoc) | Comparison of finite rational support bounds |

## C++ constraint-based projection

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001679](cpp/polyhedron-constraint-projection.sdoc) | Bounded exact projection from current constraints |
| [PPL-SPEC-001683](cpp/polyhedron-coupled-projection.sdoc) | Exact equality-pivot elimination |
| [PPL-SPEC-001684](cpp/polyhedron-coupled-projection.sdoc) | Bounded exact coupled constraint projection |
| [PPL-SPEC-001685](cpp/polyhedron-advanced-projection.sdoc) | Two-coordinate full-rank equality projection |
| [PPL-SPEC-001686](cpp/polyhedron-advanced-projection.sdoc) | Bounded coupled two-coordinate pair projection |
| [PPL-SPEC-001687](cpp/polyhedron-advanced-projection.sdoc) | Exact one-dimensional continuous LP projection |

## C++ extended checked arithmetic

[C++ extended checked arithmetic](cpp/checked-extended-arithmetic.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001710 | Conversion of policy-admitted scalar special values |
| PPL-SPEC-001711 | Unary and binary-scale transformations of scalar special values |
| PPL-SPEC-001712 | Extended scalar binary arithmetic and enabled fault diagnosis |
| PPL-SPEC-001713 | Nonfinite remainder operands and enabled modulus faults |
| PPL-SPEC-001714 | Extended accumulated products and enabled fault diagnosis |
| PPL-SPEC-001715 | Square-root special values and enabled negative-input diagnosis |

## C++ extended interval arithmetic

[C++ extended interval arithmetic](cpp/extended-interval-arithmetic.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001716 | Addition and subtraction of intervals admitting infinity points |
| PPL-SPEC-001717 | Sign-stable extended interval products and quotients |
| PPL-SPEC-001718 | Degenerate and singular extended interval products and quotients |

## C++ polyhedral saturation refinement

[C++ polyhedral saturation refinement](cpp/polyhedron-saturation.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001724 | Saturation subsumption planning and paired deletion |

## Native verification support

[Native verification support](cpp/verification-support.sdoc):

| UID | Contract |
| --- | --- |
| PPL-SPEC-001719 | Verification diagnostic routing |
| PPL-SPEC-001720 | Fatal test-process diagnostics |
| PPL-SPEC-001721 | Test file opening and closing |
| PPL-SPEC-001722 | Test user-CPU timing observations |
| PPL-SPEC-001723 | Restricted foreign-runtime verification doubles |
| PPL-SPEC-001726 | Compilation-only and unavailable-profile test drivers |
| PPL-SPEC-001736 | Replacement allocation failure injection |
| PPL-SPEC-001737 | Replacement allocation observations |
| PPL-SPEC-001738 | Partial-function input and failure-scope fixtures |
| PPL-SPEC-001739 | Equivalent one-coordinate ranking countdown fixtures |
| PPL-SPEC-001740 | IBM hexadecimal rounding reference fixture |
| PPL-SPEC-001742 | Parametric compatibility verification fixtures |
| PPL-SPEC-001743 | Exact reference calculations for bounded MIP tests |
| PPL-SPEC-001744 | Exact PIP tree interpretation in tests |
| PPL-SPEC-001745 | MIP regression fixture coefficient-profile handling |

## Foreign-language boundaries and external protocols

- [Java coefficient, lifecycle, failure and ownership contracts](java/boundaries.sdoc).
- [OCaml value conversion, ownership and failure contracts](ocaml/boundaries.sdoc).
- [Prolog values, outcomes, ownership, views and lifecycle contracts](prolog/boundaries.sdoc).
- [Build, installation and distribution protocols](system/build.sdoc).
- [MPS and parametric integer solver protocols](system/tools.sdoc).

## Java boundary contracts

[Java boundary contracts](java/boundaries.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001688](java/boundaries.sdoc) | Java integral coefficient exchange |
| [PPL-SPEC-001689](java/boundaries.sdoc) | Java library initialization and finalization |
| [PPL-SPEC-001690](java/boundaries.sdoc) | Java native failure and pending-exception protocol |
| [PPL-SPEC-001691](java/boundaries.sdoc) | Java owned wrappers and borrowed views |
| [PPL-SPEC-001707](java/boundaries.sdoc) | Scoped JNI modified UTF-8 character release |
| [PPL-SPEC-001728](java/boundaries.sdoc) | Java mathematical representations and operation options |
| [PPL-SPEC-001729](java/boundaries.sdoc) | Java dimension limits and exact native counts |
| [PPL-SPEC-001730](java/boundaries.sdoc) | Native Java floating-point environment lifetime |

## OCaml boundary contracts

[OCaml boundary contracts](ocaml/boundaries.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001692](ocaml/boundaries.sdoc) | OCaml mathematical representation exchange |
| [PPL-SPEC-001693](ocaml/boundaries.sdoc) | OCaml managed native ownership |
| [PPL-SPEC-001694](ocaml/boundaries.sdoc) | OCaml native exception translation |
| [PPL-SPEC-001731](ocaml/boundaries.sdoc) | OCaml operation-option correspondence |

## Prolog boundary contracts

[Prolog boundary contracts](prolog/boundaries.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001695](prolog/boundaries.sdoc) | Prolog mathematical term exchange |
| [PPL-SPEC-001696](prolog/boundaries.sdoc) | Prolog success failure and exception outcomes |
| [PPL-SPEC-001697](prolog/boundaries.sdoc) | Prolog owned domain and MIP handles |
| [PPL-SPEC-001698](prolog/boundaries.sdoc) | Prolog powerset iterator and disjunct validity |
| [PPL-SPEC-001699](prolog/boundaries.sdoc) | Prolog PIP owner and tree generations |
| [PPL-SPEC-001700](prolog/boundaries.sdoc) | Prolog library lifecycle protocol |
| [PPL-SPEC-001732](prolog/boundaries.sdoc) | Prolog operation-option correspondence |

## Build and distribution contracts

[Build and distribution contracts](system/build.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001701](system/build.sdoc) | Core configuration prerequisite protocol |
| [PPL-SPEC-001702](system/build.sdoc) | Optional component configuration protocol |
| [PPL-SPEC-001703](system/build.sdoc) | Installed artifacts and client configuration |
| [PPL-SPEC-001704](system/build.sdoc) | Self-contained source distribution |

## Command-line solver contracts

[Command-line solver contracts](system/tools.sdoc):

| UID | Contract |
| --- | --- |
| [PPL-SPEC-001705](system/tools.sdoc) | MPS linear optimization command protocol |
| [PPL-SPEC-001706](system/tools.sdoc) | Parametric integer solver command protocol |
| [PPL-SPEC-001734](system/tools.sdoc) | Polyhedral conversion command protocol |
