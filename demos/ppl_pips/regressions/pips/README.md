# Captured PIPS integer-feasibility regressions

Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

These regression encodings, expected results, and provenance documentation
are part of PPL and are distributed under the GNU General Public License,
version 3 or (at your option) any later version.  See COPYING in the PPL
source distribution.

The twelve problems come from actual solver calls made while running seven
PIPS validation programs and their unmodified scripts at validation SVN
revision 6932.  The instrumented PIPS compiler was built from Par4All commit
86b33ca9da736e832b568c5637a2381f360f1996, with portability fixes and capture
instrumentation.  Each chosen script completed with status zero and output
equal to its published validation result.  No validation source programs,
scripts, or published compiler output are copied into this directory.

The calls were to Linear/C3 integer feasibility, not to the historical PIP
backend.  All original variables are signed existential integers.  There
are no parameters or Big-M assumptions.  We replace x\_i with u\_i-v\_i, where
u\_i and v\_i are nonnegative, and use the order

```
u_0, ..., u_(n-1), v_0, ..., v_(n-1).
```

For a raw row a\*x+c \<= 0, the native input row is [-a,+a,-c] \>= 0.  An
equality produces this row and its negation.  Raw basis positions, row
order, and redundant rows are preserved.  This preserves feasibility.
The new lexicographic objective over u and v is an auxiliary objective;
it is not an optimization objective requested by the original PIPS call.

## Files and independent checks

For each stem:

```
.dat       Native PipLib integer input, copied byte-for-byte from the
           captured-query replay evidence after the signed conversion.
.ll        Untouched fresh output of pip_gmp -s on that input, from
           https://github.com/periscop/piplib at commit
           97ff3ef0bcfa7aeaf933fef254e3186ec8b36083.
.expected  Output of the ordinary ppl_pips -p solve with default options.
```

All twelve expected outputs agree with the native oracle and with all six
PPL cutting/pivot strategies.  Exact production --check proofs were also
completed for all six strategies.  For a feasible result, the printed
split tuple was independently decoded and mapped back to x=u-v, and every
original equality and inequality was evaluated exactly.  PIPS returned the
same feasibility result, with no recorded Linear/PolyLib exception events
under a calibrated exception hook.  A separate ISL audit proved equality
of the original signed relation and the projected native relation.

The ordinary regression uses the stored .expected files and needs only
PPL.  The optional semantic regression reads the stored .ll files when PPL
was configured with the ISL checker.  Neither test needs PIPS, PipLib,
Python, a network connection, or the original validation programs.

## Selection

```
Stem                    Original dim.  Feasible  Coverage
choles-bound                 1            yes   stronger lower bound
choles-infeasible            1            no    equality/bound conflict
maslov-integrality           2            no    integer/rational gap
many-calls-signed            2            yes   coupled signed witness
test8-equalities             3            yes   opposite equalities
cholwolfe-duplicate          3            yes   duplicate inequality
choles-coupled               3            yes   coupled lower bounds
jacobi-signed3               3            yes   witness (1,-2,-1)
jacobi-signed4               4            yes   witness (1,-1,-1,-1)
jacobi-infeasible4           4            no    incompatible bounds
many-calls-infeasible        2            no    coupled equalities
gewpp-equalities             3            yes   equality and duplicate
```

In maslov-integrality, x\_0=-10\*x\_1 and 1\<=x\_0\<=4.  There is a rational
solution (1,-1/10), but no integer solution because x\_0 must be a multiple
of ten.  The other fixtures exercise signed witnesses, redundant rows,
and dimensions one through four, without claiming broad coefficient or
parameter coverage.

## Provenance and licensing

provenance.json records the pinned public source/script/result URLs and
SHA256 hashes, raw captured coefficients and call identity, matrix identity
hash, exact fixture hashes, PIPS result, and expected witnesses.  One
healthy completed lineage is selected for each matrix; no lineage from
try02 or nest07 is used.  The native input and reference comments contain
only a generic recorded-matrix identifier and a description of the split.

These are newly produced numerical encodings and solver outputs, rather
than copies of upstream validation files.  The upstream PIPS compiler's
COPYING is GPL version 3; Linear's COPYING is LGPL version 3.  The pinned
PipLib LICENSE and source/maind.c identify LGPL version 2.1 or later.  This
records the licenses of the tools used; it does not assign a blanket
license to the upstream validation corpus or claim that a tool's license
automatically applies to its numerical output.

These finite regressions exercise actual captured queries.  Passing them
does not prove the correctness of every PIPS phase, every solver input,
or the whole validation corpus.
