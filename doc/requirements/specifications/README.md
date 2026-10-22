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

## Code and test traceability

Use `@satisfies PPL-SPEC-...` in canonical class or member documentation and
`@verifies PPL-SPEC-...` in documentation of the tests that check the described
behavior. For coordinate maps, these annotations are in
`src/Partial_Function_defs.hh`, `tests/partialfunction1.cc` and
`tests/partialfunction2.cc`. The first test executable checks allocation-failure
preservation and retry; the second checks ordinary queries, value semantics,
printing and thread-local formatter isolation.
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
   ```

4. Include the declaration header, inline definitions, non-inline implementation
   and associated test sources in Doxygen's `INPUT`. Match preprocessing to the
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
