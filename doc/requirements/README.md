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

With StrictDoc 0.30.3 or later available, the Autotools build exports the
requirements during `make`. The browsable entry point is
`doc/requirements/export/html/index.html` in the build tree. Configure searches
`PATH`; select another executable with:

```sh
/path/to/ppl/configure --with-strictdoc=/path/to/venv/bin/strictdoc
```

An absent, outdated or unusable StrictDoc disables this optional output with a
warning. `--disable-documentation` suppresses automatic export; an explicit
`make -C doc/requirements html` exports it when a suitable StrictDoc was found.
`make clean` removes the generated output. All requirements sources are included
in source distributions independently of tool availability.

HTML API manual generation indexes specification IDs and titles directly from the
StrictDoc sources using `doc/requirements-to-doxygen`. This supplies Doxygen's
native requirement references without maintaining a second specification list.
Full requirement statements remain in the StrictDoc documentation.
PDF API manuals omit the project-wide requirement table to keep the reference
documents compact and within the default TeX memory limit.

Documentation tool versions checked on 2026-10-21:

- [StrictDoc 0.30.3](https://pypi.org/project/strictdoc/)
- [Doxygen 1.18.0](https://www.doxygen.nl/download.html)

For a standalone export from this directory, with StrictDoc in a separate
Python environment:

```sh
strictdoc export . --output-dir /tmp/ppl-requirements-preview --formats html
```

Use an out-of-tree build or a separate standalone output directory to keep
generated files outside the source checkout. The export checks structure and
links; apply the [validation rules](model/validation-rules.sdoc) for the semantic
and editorial checks.

## References

The authoritative bibliography is [`ppl.bib`](../ppl.bib).
Use the exact entries and passage locators under the
[bibliography conventions](model/authoring.sdoc); prefer the relevant journal
publication and include applicable errata.
