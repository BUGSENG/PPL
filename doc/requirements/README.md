# PPL requirements and software specifications

The requirements use three levels: high-level requirements (HLRs), low-level
requirements (LLRs), and software specifications (`SW_SPEC`). LLRs refine HLRs;
software specifications define interface contracts and specify LLRs.

- [High-level requirements](hlr/product.sdoc)
- [Low-level requirements](llr/)
- [Software specifications and Doxygen publication](specifications/README.md)
- [Authoring conventions](model/authoring.sdoc)
- [Controlled vocabularies](model/vocabularies.sdoc)
- [Validation rules](model/validation-rules.sdoc)
- [Glossary](model/glossary.sdoc)

[schema/ppl.sgra](schema/ppl.sgra) defines the shared StrictDoc grammar.
[strictdoc_config.py](strictdoc_config.py) registers it for this directory.
Language and coding baselines are defined in
[the implementation and development requirements](llr/safety-security.sdoc).

## Export

Documentation tool versions checked on 2026-10-21:

- [StrictDoc 0.30.3](https://pypi.org/project/strictdoc/)
- [Doxygen 1.18.0](https://www.doxygen.nl/download.html)

From this directory, with StrictDoc in a separate Python environment:

```sh
strictdoc export . --output-dir /tmp/ppl-requirements-preview --formats html
```

Keep generated output outside the source checkout. The export checks structure
and links; apply the [validation rules](model/validation-rules.sdoc) for the
semantic and editorial checks.

## References

The authoritative bibliography is [`ppl.bib`](../ppl.bib).
Use the exact entries and passage locators under the
[bibliography conventions](model/authoring.sdoc); prefer the relevant journal
publication and include applicable errata.
