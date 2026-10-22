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
`tests/coefficient3.cc`.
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
   EXPAND_ONLY_PREDEF = YES
   EXPAND_AS_DEFINED = PPL_OUTPUT_DECLARATIONS PPL_OUTPUT_DEFINITIONS
   ```

4. Include the declaration header, inline definitions, non-inline implementation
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
