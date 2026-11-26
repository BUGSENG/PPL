PIP/PipLib integer regression inputs
===================================

These 16 additional fixtures come from unmodified PIP/PipLib commit
97ff3ef0bcfa7aeaf933fef254e3186ec8b36083. The numeric input files are copied
byte for byte; original comments and original author credits are retained.
See NOTICE for the original upstream notices, LICENSE.piplib for the full
LGPL 2.1 text, and provenance.json for the source paths and SHA256 hashes.
The provenance file records each reference-envelope transformation.

Coverage and duplicates
-----------------------

There are 15 new ordinary integer models: 12 test/*.dat inputs plus the
negative, small and sven API examples. The 16th fixture, esced.dat, is an
alternate format/inequality encoding of the existing esced.pip model; it
adds parser/constraint-construction coverage, not a new mathematical model.

The current 35-input PIP performance table uses all 22 upstream ordinary
integer/no-Big-M test/*.dat inputs, the existing PPL test02.dat input, and 12
independently captured PIPS systems. It does not include upstream
example/*.pip files. The comparison's source extraction rule, rather than
a capability check of the examples, determines that split.

The 36 upstream test/*.dat files comprise 22 ordinary integer/no-Big-M
inputs, 3 designated-Big-M integer inputs (loz, maxb, bouleti), and 11 rational
inputs (including the disabled boulet and the inconsistent-row-count test).
The 33 registered tests comprise 21 ordinary integer, 2 designated-Big-M
integer and 10 rational inputs. dirk is the unregistered ordinary integer
case, and bouleti is the unregistered integer Big-M case. Of the 15 registered
API examples, 12 are ordinary supported no-Big-M inputs, 2 designate Big-M
(big, expansion), and 1 requests unrestricted variables/parameters (boulet).
Among ordinary inputs, petit/test3i and API ex/ex2 are identical normalized
systems; the inventory retains the source filenames rather than concealing
these duplicates.

The pinned upstream test/Makefile.am lists 33 tests; its source directory
also contains boulet, bouleti and dirk, which are omitted from that list.
Upstream example/Makefile.am lists 15 examples. Existing PPL data already
represents 9 named examples and the ex example under ex2.pip/invert.dat.
The brisebarre input differs only by a redundant 0 >= 0 context row; no existing
PPL input is replaced or edited. The two missing supported ordinary models
small and sven have both .pip and .dat encodings upstream; one encoding of
each is imported here. negative is the other missing ordinary example.

The complete input inventory is in inventory.json; full matrix details are
retained with the benchmark study, including
rational-mode inputs, designated Big-M inputs, unrestricted-variable options,
and the four challenge files. These are not silently converted to ordinary
integer problems. expansion.pip uses a designated Big-M; boulet.pip requests
Urs_parms/Urs_unknowns, which the PPL demo deliberately does not implement.
The two ordinary challenge files have no upstream .ll references and remain
outside this bounded import. Rational, maximizing and Big-M cases are not
part of the 35-input ordinary-integer performance comparison.

References and checks
---------------------

The 12 test/*.ll references are copied verbatim. The esced.dat reference was
produced by the unmodified native pip_gmp command. Its original example
transcript is also retained. For negative/small/sven, only the interactive
prompt and echoed input are removed from the upstream example transcript;
the final symbolic quast is placed in the native reference envelope expected
by ppl_pips --check. Complete original transcripts remain in upstream/.

New .expected files record PPL's default symbolic output only after a full
production ISL proof that the PPL answer, the native PIPLib reference and
the lexicographic integer minimum agree over the complete initial parameter
context. These are additive output fixtures, separate from the historical
example checksums. No pre-existing input, reference or expectation changes.

check_piplib_examples.sh always solves the 16 fixtures and compares the default
output. If optional ISL support is configured, it also checks all six cutting
and pivot strategies against the independent references. The script needs
neither PIPLib nor Python nor PIPS at test time. Large coefficients make this
an MPZ-coefficient fixture group; other coefficient configurations skip it
with Automake status 77 instead of assuming that their integer range suffices.
