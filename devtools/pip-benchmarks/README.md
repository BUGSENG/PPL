Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

See below for the copying conditions.

# Optional native PIP comparison adapter

This development tool compares ordinary nonnegative integer lexicographic PIP
problems. Original unknown coordinates precede original parameter coordinates;
all unknowns and parameters are nonnegative. Equalities and non-strict integer
inequalities and a parameter context are supported. Designated Big-M and
rational-mode PipLib inputs are rejected. Existing inputs are read unchanged.

The production PPL parser's known numeric input path (update_pip) constructs
PPL problems; the production output_solution_tree formats them. The reviewed
canonical text readers parse once into shared exact integer coefficient rows.
PipLib uses only public GMP matrix, options, solve, quast-print and free APIs.
ISL uses public C APIs to construct fresh native constraints and then calls
isl_set_lexmin. No library implementation is patched.

Build explicitly; no dependency is installed, downloaded or required by PPL's
ordinary build. PPL/GMP are required by this tool; PipLib and ISL are optional.
Example (paths must refer to the same configured GMP release/profile):

```sh
./build.py --ppl-source /source --ppl-build /build --gmp-prefix /gmp \
  --cxx c++ --piplib-prefix /piplib --isl-prefix /isl --output /new/driver
```

Omit either optional prefix to leave that backend unavailable. The tool links
explicit static archives, including libisl.a even if a private shared library
also exists. Outputs and build evidence must use new paths. The source is
compiled with C++20, -O2 -g -DNDEBUG. Compiler processes have CPU60/61 seconds
and wall120 seconds; their accounting is separate from numerical campaigns.

```sh
/new/driver --list-backends
/new/driver --backend isl --input input.pip --format poly \
  --iterations 64 --chunk 64 --mode all --render /new/answer
```

--format pip denotes the parenthesized PipLib format; poly denotes its matrix
format (the usual .pip extension). Counts are positive, at most1048576;
chunk is at most1024 and cannot exceed iterations. The campaign fixes chunk64.
--render writes a NEW file after the measured region. PPL output is production
text, PipLib output receives a harmless .ll reference wrapper, and ISL output
is a complete native integer relation in unnamed positional coordinates.
These different syntaxes must be compared semantically, not byte-for-byte
across libraries. Per-backend output must remain byte-identical across fresh
iterations; every chunk output is checked after its phase timer stops.

## Timing boundaries

All clocks are getrusage(RUSAGE_SELF) USER and SYSTEM microseconds only.
cpu_ns is exactly1000*(user_us+system_us), not another clock measurement.
There is no CLOCK_PROCESS_CPUTIME_ID call and no mixed-clock instrumentation.
One pair of clocks encloses each batch/chunk phase; empty pairs are recorded
with the same number of intervals. No empty cost is subtracted.

construction: fresh engine-owned input from canonical integer rows. PPL uses
production update_pip; PipLib allocates/fills new problem and context matrices;
ISL allocates a new space/set and constructs all rows, explicit nonnegativity
and parameter context by native coefficient APIs. ISL's own normalization or
feasibility work during construction stays inside this phase.
solving: only the corresponding fresh PIP_Problem::solve, pip_solve or
isl_set_lexmin call plus return/error handling. ISL consumes the fresh unsolved
input; no isl_set_copy or optimized-answer cache supplies the next iteration.
output: first complete native result serialization into memory, including
formatting and result materialization. PPL's deferred solution extraction is
included here. Each native format/representation has its own costs.
destruction: release all per-problem native input, answer and output storage.

Full fresh cycle means the four phase CPU values summed WITHIN one observation;
solve+first-output likewise sums those two before any median. Solve-only phases
are not a representation-independent causal decomposition of the algorithms.

Canonical parsing and process runtime setup are measured as setup, outside the
four problem phases. PipLib initialization/fixed immutable options and the ISL
context/options have process lifetime. Empty Work shells are allocated before
the enclosing total timer. The total timer includes one additional fresh proof
solve/render/destruction before the N measured fresh operations, chunk phases,
empty clocks and untimed output/status checks. Process setup/pool/teardown,
JSON/answer-file output and parsing are outside that enclosing total, but are
all included in external whole-process USER+SYSTEM CPU. Process CPU divided by
N is an amortized batch cost, not N independent process launches.

Numerical admission must separately prove complete symbolic answer graphs over
the complete parameter context; the stability check here is not that proof.
The production --check path is never enabled in this timed binary. Validating
reference/PPL/ISL relations is outside the four phase timers. Empty parameter
contexts still invoke each native solver in the all mode.

Diagnostics --mode construct and solve count only the requested phases; construct
has NO solve/preflight/output. --mode output-repeat constructs/solves once,
warms first output once and measures repeated cached formatting; it cannot
stand in for first output on fresh solved problems. --timer-only runs no solver.

## Controls

```sh
./check.py --driver /new/driver --output /new/control-evidence
```

Controls are bounded4/5 CPU and30 wall seconds per process, not a benchmark.
They cover both text formats, equality/context/infeasibility/large integers,
N=1/65 chunk tails, N=64/128 construction/solve/cached-output counts, raw RU
scaling, unchanged complete native output, disabled engines, malformed/EOF/
overflow/Big-M/rational inputs and exclusive creation of answer evidence.

A separate native control binary exercises actual adapter functions. Build it
with the same optional prefixes and --test-source /path/test_native.cc, then
pass --native-controls /new/test_native to check. It proves literal full-domain
ISL feasible and lexmin relations, fresh unsolved input after prior results,
canonical GMP input immutability, destruction, same-context quota failure and
retry, and16 C++ allocation-failure frontiers/retry. C++ allocation injection
does not intercept GMP, PipLib or ISL C malloc. There are no speed assertions.

---

Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This document describes the Parma Polyhedra Library (PPL).

Permission is granted to copy, distribute and/or modify this document
under the terms of the GNU Free Documentation License, Version 1.2
or any later version published by the Free Software Foundation;
with no Invariant Sections, no Front-Cover Texts, and no Back-Cover Texts.
The license is included, in various formats, in the `doc` subdirectory
of each distribution of the PPL in files named `fdl.*`.

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.  The license is included, in various
formats, in the `doc` subdirectory of each distribution of the PPL in
files named `agpl.*`.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

If you have not received a copy of one or both the above mentioned
licenses along with the PPL, write to the Free Software Foundation,
Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02111-1307, USA.

For the most up-to-date information see the Parma Polyhedra Library
site: <https://bugseng.com/ppl>.
