# Reviewing unexercised code in coverage reports

Maintainer notes for interpreting the LLVM MC/DC and branch coverage build
described in section 11 of `README.configure.md`. They were moved there from
the user-facing configuration guide; they are not part of the source
distribution.

For each remaining unexercised function, check whether supported calls
can reach it in the measured configuration. Private wrappers with no
callers, unused callback overloads and disabled consistency checks can
still have emitted zero-count records. Record their definitions and call
sites separately from functions needing new tests, without removing
them from the raw totals. A core-only report for src/ does not measure
the foreign interfaces under interfaces/, including XSB Prolog.

A useful private operation can also have direct unit tests through a
narrowly named friend accessor. Such tests should construct valid states
and check the operation's actual contract, without exposing public methods
or changing access-control macros. Distinguish this direct unit coverage
from execution through the public interface. Conversely, removal of an
obsolete private operation changes the next build's mapped denominator;
it is a code cleanup, not an additional function executed by tests.

Some storage guards are excluded by coherent entry invariants as well.
A DB\_Matrix enters growth with equal row count and row width. Growth beyond
its row capacity constructs a replacement and returns before the later
column-growth block. Shrinking cannot enter that block either. Its later
capacity-exhausted arms therefore have no route from a coherent matrix;
this argument does not promise a reusable value after an arbitrary exception.
Likewise, CO\_Tree's only move\_data\_from caller is the shrinking path of erase,
which handles the last element separately and moves the donor before
removing an element. The donor at that call is nonempty. Retain these guards
and their raw counters, separately from supported allocation-failure paths
and from invalid-state invariant diagnostics.

Direct tests of a consistency predicate have a different contract from
ordinary domain operations. The private Grid and Polyhedron Status classes
provide individual flag setters and an OK() predicate for the documented
logical conjunctions. Their existing narrow test accessors can enumerate
those conjunctions, including inconsistent ones, and verify rejection and
diagnostics. This does not require placing inconsistent status in a domain,
forging a machine dump or calling a domain operation on invalid storage.
Retain the distinction when classifying invariant-checking coverage gaps.

The private Linear\_Expression sizing constructor has only one current caller:
the unequal-dimension Variable subtraction path, which omits the representation
argument and therefore selects the fixed SPARSE default. Its DENSE arm has no
route from that caller. This does not apply to the public copy constructors
that explicitly accept DENSE, or to direct Dense\_Row expression implementations.

The polymorphic expression dispatchers recognize the two concrete
row implementations that PPL constructs. Their remaining PPL\_UNREACHABLE arms
are extension guards for an unsupported third implementation; they are not
missing dense/sparse arithmetic inputs. Keep these counters in the raw totals.

Grid\_Generator's private point-to-parameter conversion has a line-handling
arm too. Its two current callers pass only points: the constraint-relation
query selects its POINT case, and difference construction tests is\_point()
before calling. Those producers cannot select the line-to-parameter arm.
This does not restrict construction of ordinary line or parameter generators.

Some arithmetic paths depend on native widths: the GMP bridges use a
different implementation when long long is wider than long. Record those
widths and GMP\_NUMB\_BITS with the results. Testing that alternative requires
an actual matching ABI, with GMP headers and libraries built for it.

The supported --enable-thread-safe option selects additional initialization,
thread-local storage and interruption-registration bodies. Exercise it in a
fresh coherent library, helper and test build, including the configured
Polyhedron/threadsafe1 and threadsafe2 tests. Defining PPL\_THREAD\_SAFE only in
a client cannot test the omitted implementation coherently. When collecting
LLVM coverage from concurrent tests, use the selected compiler's supported
-fprofile-update=atomic in both CFLAGS and CXXFLAGS to avoid lost updates of
shared instrumentation counters. Report this configuration and its mapped
denominator separately from the ordinary non-thread-safe census.

Coefficient configuration also selects executable definitions. A fresh
--enable-coefficients=checked-int64 build exercises bounded constant accessors
and result-policy handling absent from the default GMP build. Compile the
library, helpers and clients coherently for that choice, and inspect the
selected coefficient traits as well as native word widths. Report its emitted
mapping and coverage separately. A focused coefficient test cohort is not a
full core census of the selected configuration.

Compiler feature choices can also select different storage implementations.
For example, DB\_Row has a fallback when configure rejects zero-length arrays.
Test it with compiler flags that select that result in the real feature probe,
using a fresh library and test build. Changing a generated configuration macro
after compiling the library can make its layout disagree with the tests.
The existing dense MIP and PIP storage variant can be tested by configuring
an isolated build with CPPFLAGS=-DPPL\_USE\_SPARSE\_MATRIX=0. Compile the entire
library, test helpers and clients with that same definition: it selects a
different row type in both solvers. Do not combine objects compiled for the
two storage choices. Run the MIP and PIP tests against the complete build,
and report its coverage as a separate configuration.

Likewise, assertion-enabled Checked\_Number wrappers replace ROUND\_NOT\_NEEDED
with ROUND\_CHECK; a separate build with assertions disabled is needed to test
the corresponding exact-quotient fast path through those wrappers. Keep such
configuration supplements separate from the ordinary coverage dataset.

LLVM's executable regions provide a more detailed measure than source
lines, but are not an exact count of C++ statements. A covered line can
still contain an unexecuted region. Inspect both measures when checking
that the bodies of core operations have been exercised.

Profile-write timing also matters for global destructors: a runtime can
save counts before exit-time cleanup. Check observable execution before
interpreting zero cleanup counters as missing tests. The supported manual
initialization mode can exercise initialization and finalization before
main returns. Keep the raw totals and explain any measurement boundary.

Deliberately fatal subprocesses have a similar limitation: abort() and
\_exit() do not perform normal profile writing, so a passing parent test
does not imply that its children's executed counters were saved. LLVM's
Darwin continuous profiling mode, selected by `%c` in LLVM\_PROFILE\_FILE,
can retain those updates. Check this with the actual instrumented binary
and compatible coverage tools, including its MC/DC data. Keep such a run
as an explicitly identified supplement, paired with its own binary.
The current `make coverage` target selects its own ordinary profile-file
pattern; it does not enable continuous profiling automatically.

The output also retains the profiles, binary mappings, configure log
and tool versions needed to inspect the run.  These files can occupy
substantial disk space.  When collecting successive baselines, retain
one complete, usable dataset and compact historical summaries and
diagnostics as needed.  Removing an older run's profiles or binary
mappings prevents re-exporting it from the remaining data alone:
discarded profiles require rerunning tests, while discarded mappings
require rebuilding compatible instrumented programs.  Wait for all test
and profile writers to finish before pruning their output.

A failed test or a collection/reporting error makes the target fail;
incomplete runs must not be used as baselines.  Each new `make coverage`
replaces the previous coverage output, so save reports elsewhere before
running it again.
`make coverage-report` regenerates reports from a completed collection
without rerunning tests.  It merges the saved raw profiles again, recovering
zero-count records omitted by earlier sparse merging.  To correct comparisons
built from an older sparse profile, regenerate that profile from its raw
files and repeat the comparison.
Keep the original and generated source files
available and unchanged while inspecting or regenerating annotated
reports.  `make coverage-clean` removes the output; `make distclean`
also removes it.

Save the source revision with any baseline, and compare coverage using
the same toolchain and configuration.  Compiler warnings about
expressions excluded from MC/DC instrumentation must be reviewed:
successful configuration verifies basic capability, not that
every expression in PPL can be instrumented.  No minimum coverage
percentage is enforced.  First establish a baseline and inspect
unexecuted core functions, lines and regions.  Branch and MC/DC reports
then identify missing decisions and combinations.  Before classifying a
gap as unreachable, distinguish feasible test cases from inactive build
variants, type-specific conditions and defensive invalid-state checks.
Keep the original totals alongside any such explanation.

For an unexecuted function, identify the exact overload, receiver type and
access level before looking for new inputs.  A call to a similarly named
member of the underlying row or system does not exercise a forwarding
wrapper.  A callback passed to a template is exercised only if the selected
implementation actually invokes it.  Private helpers with no enabled
callers, and calls inside a literal `#if 0`, cannot be reached by varying
ordinary numerical inputs.  Record the relevant declarations and callers;
keep their coverage gaps visible for the later code review.

The private BD and octagon refinement helpers have equality arms that their
current public callers do not select. Bounded affine preimage passes only
non-strict inequalities. Generalized affine preimage handles equality through
its separate affine-preimage implementation and returns before calling the
helper. Varying valid public expressions therefore cannot exercise these
private equality arms. This restriction does not apply to the distinct public
linear-form filter or to equality constraints in ordinary construction.

The public Polyhedron linear-form refinement functions require every input
coefficient to be bounded. Their initial checks for an unbounded left or right
form therefore have no route from inputs satisfying that contract. This says
nothing about overflow in a difference or residual formed later: bounded input
coefficients can still produce such overflow, and those paths need numerical
tests. Keep the initial guard counters in the raw report.

The boundary unsigned and signed power-of-two modulo helpers also retain
infinity guards. Their only callers in PPL are the four lower/upper calls in
Interval::wrap\_assign(). That caller returns before the helpers if either
endpoint is infinite. It then clears boundary metadata; processing the lower
endpoint leaves the upper payload and its infinity marker unchanged in PPL's
provided information policies. Thus these callers do not select either
helper's infinity arm. This is a current caller restriction, not a restriction
on ordinary wrapping of unbounded intervals or on downstream direct calls to
the boundary helpers. Preserve the raw gaps with this explanation.

Rounded BD closure has supported finite-input certificate failures as well.
A zero native diagonal is insufficient when rounding has hidden a negative
cycle; exact feasible-potential analysis can reject the cycle after either
full or incremental closure. Context simplification also has a deliberate
final fallback after all selected constraints have been added or implied.
The exact reduction mask preserves the intersection, although a different
rounding order can leave a weaker native matrix entry and prevent the earlier
entrywise containment check from recognizing it. For binary precision p,
put H=2^(p+1): a stored H+(-H) bound followed by 1 gives 1, whereas forming
round\_up(1-H) first and then adding H gives 2. Check exact intersection
preservation, input enlargement and context preservation rather than requiring
one particular simplified constraint system or rounded closure history.

Some later BD queries repeat feasibility checks after shortest-path closure
has certified the unchanged rounded or bounded matrix. A feasible potential
still witnesses those repeated checks, and incompatible finite unary bounds
would contradict the same potential. Distinguish these later defensive
returns from the reachable closure-certificate failures above. Retain their
counters: this argument assumes the producer established its invariant and
does not cover an incorrect cache or an arbitrary forged matrix record.

The native octagon reduction certificate checks unary half-sums twice.
Its initial strong-matrix pass visits every logical pair using a snapshot of
the unary distances. The later facet pass repeats the same checked addition
on a subset of those pairs, and neither the snapshot nor the checked-addition
limits change between passes. If the first pass succeeds, the repeated
half-sum cannot newly overflow in the second pass. This does not exclude
failure of the first half-sum, of original-bound doubling or of subsequent
path sums; those have distinct finite-input producers and tests.

The octagon reduction certificate's zero-size guard also has a narrow
caller restriction. Its calls occur inside nonredundant-entry selection,
which requires positive dimension and hence a nonempty 2\*d matrix.
Zero-dimensional public queries return before that selection. This says
nothing about the certificate's other failure arms or zero-dimensional
operations in general; keep the raw zero-size counter.

A large unsigned Box donor does not necessarily select an infinity
fallback when converted to a signed propagation temporary. ROUND\_DOWN
converts a positive value above the signed temporary's finite range to its
largest finite value with a strict relation. The propagation helper handles
that result as a rounded open bound; the overflow flag alone does not select its
infinity-abandonment branch. Check the conversion direction and full result
class when identifying a missing branch, and test the exact coordinate hull
to ensure that conservative temporary bounds preserve every feasible point.

Other Box abandonment guards follow from the preceding conversion.
Negating a finite converted value downward stays finite: native floating
ranges are symmetric, and negating a signed integer minimum downward gives
the largest finite positive value with a strict relation. Dividing a finite
numerator by a converted positive integer coefficient of magnitude at least
one cannot enlarge its magnitude. These restrictions do not apply to an
oversized negative donor coefficient converted downward, which can reach an
infinity fallback in a genuine three-term equality with a nonempty segment.

A positive function counter need not give every textual body line a line
record. For example, an export of the global rational swap wrapper can record
six calls but only a zero-length region at the mpq\_swap macro call, omitting
that call line from its LCOV DA records. Compare the bound JSON regions and
LCOV records before interpreting such a gap. Function execution alone is not
a new physical-line hit; retain the original exports and raw coordinates.

Zero-width macro branch coordinates also need expansion-aware review. In an
LLVM 23 MC/DC export, a signed-short to signed-char checked conversion records
52 calls and 12 executions of each overflow return, while its two enclosing
zero-width CHECK\_P coordinates both report zero true and false counts. The
expanded macro records do report both outcomes. Compare the exact concrete
function, expansion files and executed return regions before interpreting
such coordinates as missing overflow tests. This observation does not prove
that every zero-width macro coordinate is an artifact; keep the original
counters and denominators and assess other sites separately.

Invariant-checking diagnostics are a distinct coverage category. For example,
Polyhedron::OK() reports inconsistent topology, cache status, dimensions and
saturation matrices. Its negative arms remain cold when the stated invariants
hold; a library error could make them execute, so this is a conditional
explanation rather than a proof that every producer is correct. Retain the
checks and their raw counters. A loader ending in a heavy invariant assertion
does not by itself promise runtime rejection of every forged complete state;
establish its supported serialization contract before adding such fixtures.

An ordinary Linear\_System copy integrates its pending rows and clears the
pending partition; Constraint\_System uses this ordinary copy. The Polyhedron
constructor taking a const Constraint\_System first makes such a copy, so its
later pending-row integration guard has no route from that current producer.
This does not apply to the distinct recycling constructor: it consumes the
original system and can receive genuine pending rows from a public machine
dump. Keep that supported ownership path and its tests separate from the
copy-constructor guard.

The pending Polyhedron update paths call the saturation-preserving sorting
helpers only when the corresponding constraint or generator system is already
known to be unsorted. Their sorted-entry early returns therefore have no
route from those callers. Pending admission also requires at least one
saturation matrix to be current and preserves that matrix; the helpers'
both-matrices-stale fallbacks are not selected by these producers. These are
current call-path restrictions, not more general helper preconditions or a
reason to remove their raw counters.

Limited H79 and BHRZ03 polyhedron extrapolation have a related precondition
argument. Both require the previous polyhedron y to be contained in x. After
minimization has established that y is nonempty, every point of y witnesses
that x is nonempty too. A later empty-x return therefore has no route for a
valid pair satisfying that inclusion. Retain the guard and its raw coverage
gap; violating the widening precondition would not be a valid numerical test.

Apply the same distinction to serialization tests.  A parser branch can
recognize a status encoding that current serializers never produce.
Establish whether such an encoding belongs to the supported input format
before treating it as a missing compatibility test.  Genuine dump histories
can still test replacement, ownership, record boundaries and rejection of
malformed input.  After a failed load, do not assume an unchanged object
unless the loader documents that guarantee.

Exact GMP oracles must respect the rational canonical-form precondition too.
A two-integer mpq\_class constructor can retain 8/4 without reducing it, while
ordinary equality assumes canonical operands. Normalize mathematical oracle
fractions before equality tests or assignment to raw checked-rational values.
Unreduced component pairs belong in tests of the canonicality predicate itself.

PIP row-sign serialization also depends on when a genuine dump is produced.
A pending cancellation can interrupt solve() at its first normal checkpoint,
after tableau admission and before feasibility pivots or parameter branching.
The valid interrupted object can then contain NEGATIVE or MIXED row signs,
even though completed solution leaves do not need those states. Such dumps
provide ordinary loader fixtures: reset the cancellation request, check the
object, restore its unedited dump, and resume against an exact solution oracle.
This producer does not establish a normal assignment of UNKNOWN, nor the
compatibility contract for arbitrary hand-written tableau states.

The row-sign codec separately recognizes UNKNOWN, the documented default
meaning that the sign has not yet been computed. Tests of that cache encoding
can forget only computed sign tokens in a genuine dump, verify that reversing
those substitutions recovers every original byte, roundtrip the record, and
resume against an independent solution. This checks cache invalidation and
the recognized codec state; it does not show that the current solver emits
UNKNOWN during ordinary execution or support arbitrary tableau edits.

Some remaining arithmetic branches are excluded by their producers. The
native floating-point helpers accept ROUND\_UP, ROUND\_DOWN, ROUND\_IGNORE and
ROUND\_NOT\_NEEDED, optionally with ROUND\_STRICT\_RELATION. After masking the
relation flag, direct rounding handles UP and the two unrequested modes;
inverse rounding handles DOWN. Their remaining save/restore fallback is
therefore inactive for the currently supported directions. Do not manufacture
an unsupported direction value merely to exercise that branch.

Two MIP branches have narrow producer explanations. The reserved
mapping entry for the inhomogeneous column is created as (0, 0), both when
initializing a tableau and when restoring its dump. Problem-variable entries
are appended after it; column deletion only decrements indices larger than
the removed column, and copy, assignment and swap preserve the pair. Thus the
constant term is never split by these producers. The branch for a nonzero
mapping[0].second has no current input route; a split problem variable is a
different case.

The phase-I working objective also has a nonzero final sign coefficient.
It starts at one, whereas every tableau row has zero in that final column.
Eliminating a nonzero pivot replaces the working row by a linear combination
whose multiplier on the old row is nonzero. Dividing by the row's positive
GCD cannot turn its sign coefficient into zero. The sole caller of artificial
column removal rebuilds that working objective first, so the fallback for a
zero old sign coefficient is not reached by the current phase-I producers.
This argument does not assume that the sign coefficient stays equal to one,
and does not establish the separate primal-basis feasibility invariant.

Some MC/DC gaps arise from logically dependent condition classifications.
For a nonempty zero-dimensional BD\_Shape or Octagonal\_Shape, a constant
constraint is tested by
  (is\_equality && constant != 0) || (is\_inequality && constant \< 0).
The first condition is always evaluated, and is\_inequality is the logical
complement of is\_equality. A pair independently changing the inequality
condition while retaining that first condition cannot exist. Enumerating
equality, weak inequality and strict inequality with negative, zero and
positive constants still tests the complete mathematical behavior: truth
is decided by the constant, and saturation means that it is zero. Retain
the coupled-condition coverage gap with that explanation.

Native floating-point interval text has a more specific rounding rule. It
reads a finite rational lower bound with ROUND\_DOWN and the upper bound with
ROUND\_UP. Negative lower overflow can therefore produce a strictly rounded
minus-infinity boundary; positive upper overflow can produce a strictly
rounded plus-infinity boundary. These are reachable supported numeric inputs,
including rational text beyond a format's exponent range. In the opposite
sign cases, the directed overflow helpers return the finite signed maximum,
not the reversed infinite result class. Explicit infinity tokens are a
separate producer and report exact infinity. Do not fabricate result enums
to cover a class that those finite native input directions cannot produce.

The Podelski--Rybalchenko ranking helpers constrain every retained Farkas
multiplier to be nonnegative. Coordinate projection preserves that property.
A nonzero line cannot belong to the resulting polyhedron: moving far enough
in one of its two directions would make some coordinate negative. Thus the
LINE generator arms in these helpers are excluded by the multiplier producer;
they are not missing tests for loops with unrestricted program variables.
The later linear image into ranking-function coefficients can contain lines,
so do not transfer this conclusion to the returned coefficient space.

The MS origin check has a more specific representation rule. Every line in
its initial multiplier polyhedron varies only the free constant coefficient.
Projection removes that coordinate and drops the resulting zero lines. It
preserves ray kinds and does not minimize the projected generator system
before the origin check. Opposite rays can therefore span a geometric line
without introducing a stored LINE row. This restriction excludes that
line-handling arm in the current call sequence; it is not a general
restriction on projected ranking-function spaces.

For a positive-dimensional nonempty coherent grid, minimized congruences
include a distinguished constant integrality row. The congruence-widening
selector visits positive dimensions only, and cannot select that extra row.
Its selected system therefore has strictly fewer stored rows than the original
minimized system. The later equal-row-count early return cannot be selected
by those producers, even if all nonconstant congruences have been retained.
This explains that optimization guard; it does not assert a wrong grid result
or justify constructing an incoherent representation to exercise it.

Grid optimization queries provide another call-contract example. For a
positive-dimensional coherent grid, bounds() handles marked emptiness and
failed generator conversion before its later minimization check. An up-to-date
valid generator system contains a point and is nonempty, so minimizing it
cannot discover emptiness. A successful bounds() call also establishes
minimized generators. The subsequent re-minimization guard in max\_min() is
therefore excluded by that caller contract. These observations concern valid
coherent representations, not arbitrary malformed serialized states.

In octagon frequency queries, zero dimension returns before the variable
loop. Each completed iteration has either recognized a zero coefficient or
eliminated its variable using an equality; otherwise it returns false inside
the loop. The final repeated nonconstant check therefore has no supported
route. Likewise, rounded affine analysis initializes its potential to zero
and takes minima with valid finite or positive-infinity bounds. Its first
finiteness check cannot fail before arithmetic has changed that potential.
Keep these producer-excluded branches distinct from genuine finite-input
certificate rejection: a native midpoint numerator or a temporary signed-word
path sum can overflow even when all original bounds are finite and valid.
Tests of such rejection must verify exact geometry and affine dimension with
independent rational models, rather than requiring a particular fast
certificate to succeed.

Some cold arithmetic tails are excluded by fixed dispatch constants. In
assign\_int\_float() and assign\_mpz\_float(), round\_direct(ROUND\_UP) is always
true because ROUND\_DIRECT is ROUND\_UP. Their subsequent ROUND\_DOWN and
source-versus-rounded-value fallback arms therefore have no current route;
changing the ambient FPU mode does not change that enum comparison. This is
separate from testing conversions in the supported rounding environment.
After their NaN checks, the floor and ceiling helpers use ROUND\_DOWN and
ROUND\_UP, respectively. The floor dispatch therefore selects inverse rounding,
and the ceiling dispatch selects direct rounding. Numerical values and the
ambient hardware mode cannot select their remaining dispatch arms.

The preliminary ext\_to\_handle() dispatch depends only on the argument type
and the policy's has\_infinity/has\_nan constants; it does not inspect its
argument. Numerical inputs cannot change that dispatch within a fixed
instantiation. Its subsequent NaN and infinity tests are different: their
outcomes depend on values when the chosen policy supports those classes.
For example, finite scaling and modulus histories under the same existing
checked native policy complement its NaN/infinity histories and establish
MC/DC pairs. A cold condition mentioning a policy constant therefore needs
its complete decision and producer reviewed before it is called infeasible.

Interval::refine\_universal() checks for an empty receiver before dispatch.
For NOT\_EQUAL, the intervening inequality-only block does not execute or
modify the receiver. The repeated empty-receiver return in that switch arm
therefore cannot be reached after the first check has succeeded. Keep the
raw counters; do not create an inconsistent interval to select the branch.

The private Congruence\_System::remove\_rows() helper also has an unordered
removal arm. Its only current PPL caller is Grid's suffix-dimension removal,
which passes keep\_sorted=true. No configure option or numerical input can
select the false arm through that caller. This caller proof does not claim
anything about the correctness of that unused arm.

Finite octagon unary bounds can overflow a cross half-sum while an earlier
unary self-sum remains finite. Let h=2^(emax-3), where emax is the native
format's maximum exponent. The constraints C\<=A\<=h and B\<=3h have finite
stored unary bounds 2h and 6h, but their sum 8h overflows. With A ordered
before B, the small unary self-sum 4h succeeds before the missing cross
bound is checked. This selects a different certificate rejection from the
large unary self-sum. The exact shape has vertex (h,3h,h) and recession
rays (-1,0,-1), (0,0,-1), (0,-1,0); its non-box constraint C-A\<=0 also
prevents the unary-box shortcut. Test the literal geometry, reduction and
later clipping rather than assuming that every overflowing half-sum reaches
the same guard.

Some zero DA coordinates have positive counters without their own region
entry. In the octagon reduction certificate, the common-scale update follows
a zero-count gap ending at that line. The rounded-reduction fallback has a
similar mapping after an inactive constexpr arm. A positive enclosing region
can execute these operations while LLVM's physical-line reconstruction leaves
their DA records at zero. Check the exact JSON segments and region-entry flags,
as well as the callee counters, before adding duplicate numerical tests. Keep
the original DA coordinates and denominators in the report.

Some sparse simplex guards are constrained by their local producers. In
MIP\_Problem::steepest\_edge\_exact\_entering\_index(), the candidate-column
snapshot records only working-cost coefficients with the selected nonzero
sign. The intervening norm calculation changes the snapshot's denominators,
not the working-cost row. Each saved index therefore still identifies the
same nonzero cost at the final lookup. Its missing-index and zero-cost
fallbacks cannot be selected by a valid numerical input in that call. This
proof concerns this particular snapshot; it does not assume that arbitrary
Sparse\_Row objects never contain explicitly stored zeros.

The artificial-variable interval also excludes the tableau's final sign
column from the basis. Artificial columns are assigned consecutive indices
in [begin\_artificials,end\_artificials); every other eligible basis column
precedes that interval. A basis index satisfying the first comparison in
erase\_artificials() must therefore satisfy its upper-bound comparison too.
Exercise dependent equalities and different basis histories, but do not
construct an invalid basis merely to select the excluded comparison. Keep
these cold guards in the raw coverage totals and distinguish their producer
proofs from the remaining outcome searches.

Some symbolic row-loader checks are constrained by their token producers.
Constraint::ascii\_load() selects equality exactly for the "=" token; its
other accepted tokens select inequality. The later EQUALITY-case rejection
of a token different from "=" therefore has no route in that call sequence.
Generator::ascii\_load() likewise selects a line exactly for "L", excluding
its later LINE-case rejection of a different token. Topology conversion
does not change either kind flag. These narrow producer proofs do not
exclude unknown-token rejection, topology handling or other malformed-input
paths. Keep those distinctions in the raw coverage classification.

Grid::simplify\_using\_context\_assign() has a related end-of-loop invariant.
Its non-redundant congruence list is nonempty whenever the selection loop
is entered. Starting from the context, adding all those congruences gives
exactly the original intersection: the omitted congruences are already
implied by the context. At the latest, the final insertion therefore makes
w empty when the target intersection is empty, or makes w included in the
target when it is nonempty. The loop returns at that insertion. Its normal
end condition cannot become false on valid input. This does not exclude
earlier insertions, the empty/nonempty distinction or the generator-ranking
decisions, which need their own outcome tests.

Several other cold outcomes are constrained by their producers. In the
BHRZ03 widening helpers, a generator can be a closure point only in NNC
topology. The polyhedra and their generator systems have matching topology.
Consequently, in g.is\_closure\_point() && !closed, the second condition
cannot be false when it is evaluated. This applies to the closure-point
arms in both the combining-constraints and evolving-points techniques;
it does not exclude their point arms or the other geometric decisions.

The private BD\_Shape::left\_one\_var\_refine() helper accepts only a left
coefficient equal to the singleton +1 or -1, and a constant right operand
or a right coefficient of the same kind. With a variable on each side,
there are exactly four sign pairs. Earlier returns exhaust the equal or
mixed pairs before later tests, forcing some remaining predicates. The
two sign predicates for each coefficient are also complementary, so they
cannot provide independent MC/DC witnesses outside those four pairs.
Constant-right cases have the same producer restriction. Keep these
excluded outcomes visible with the caller proof instead of inventing
non-unit inputs for this private helper. The Octagonal\_Shape filter has a
different caller and must be assessed separately.

In PIP compatibility pivot selection, rows enter the candidate map only
when their constant term is negative. A saved cost is initialized from
such a term, and every replacement also uses such a term. The later
tie-breaking helper copies costs without changing them. By induction,
both saved and incoming costs are negative at the sign comparison. They
cannot be zero or have different signs. Ratio comparisons after this
shortcut still require positive/negative/equal ordering cases; the invariant
does not exclude those cases.

Complementary conditions can also leave a precise MC/DC obligation unsatisfied
although both Boolean outcomes execute. LLVM compares condition values only
where both test vectors evaluated that condition; skipped conditions are
DontCare. If changing the selected condition necessarily changes another
condition evaluated in both vectors, the pair cannot isolate its effect.

In Generator\_System::relation\_with(), four decisions combine sp\_sign \> 0
with a later sp\_sign \< 0 or sp\_sign \<= 0 test. Zero scalar products have
already been handled, so the later sign test is exactly the complement
of the first, always-evaluated sign test. No independence pair can isolate
that later condition. This does not make either sign or decision outcome
unreachable, or remove the need to test the relation-state combinations.

The finite-bound pruning decision in MIP\_Problem::solve\_mip() similarly
cannot isolate its later MINIMIZATION test. Reaching that test requires
an incumbent, so the earlier MAXIMIZATION test was also evaluated. The
two supported modes are complementary; changing bounds or branch order
cannot break that dependency. This is a restriction on that condition's
independence pair, not on the feasibility of either pruning outcome.

MIP incumbent replacement is similarly constrained by earlier pruning.
For a finite relaxation value v and an existing incumbent b, maximization
abandons the node when v \<= b, and minimization when v \>= b. Thus a
surviving integral point strictly improves the incumbent in the selected
direction. No intervening operation changes v or b. Without an incumbent,
replacement is unconditional. The later replacement decision therefore
cannot be false on a valid execution, and its conditions cannot have
MC/DC independence pairs that change that decision's result. This does
not exclude the earlier pruning decisions or the unbounded path.

Keep these precise outcomes in the raw totals and record the producer
proofs separately. They do not justify manufacturing invalid internal
states or changing the library merely to satisfy a coverage counter.

Floating-point coverage tests must respect the library's rounding-mode
contract. After changing the hardware mode, call set\_rounding\_for\_PPL()
before using PPL abstractions based on floating-point numbers, as required
by Init\_defs.hh. Save and restore the complete environment around the test.
The round\_direct() predicate compares Rounding\_Dir encodings; it does not
query the current hardware mode. In particular, ROUND\_DIRECT is ROUND\_UP,
so changing fesetround() cannot select a round\_direct(ROUND\_DOWN) outcome.
Do not treat failures caused by violating the floating-point environment
precondition as evidence for a library repair. Keep such cold mapping
outcomes in the raw reports and classify the precise fixed predicate.

Constructor initializers can also produce more than one source coordinate
for a single emitted constructor identity.  Check the actual mappings and
declaration before interpreting each cold coordinate as another untouched
function.  Preserve the raw coordinates and explain any duplication
separately; do not mix this explanation with the instantiation counts.

Examples confirmed in the retained coverage exports are the constructors
of MIP\_Problem::RAII\_Temporary\_Real\_Relaxation, I\_Constraint\_Rel (the Result
and Relation\_Symbol overloads), and Implementation::Wrap\_Dim\_Translations.
Each literal-zero placeholder has an executed mapping for the same exact
mangled constructor identity. These are mapping artifacts, not missing
constructor test inputs. Keep both records in the raw report; do not merge
unrelated overloads, instantiations or constructor variants by demangled name.

Fatal diagnostic helpers need a separate collection check. Their permanent
subprocess tests check termination and exact diagnostics, but their children
exit without the ordinary profiling cleanup. On a toolchain supporting
continuous profiling, rerunning the same executable with an LLVM\_PROFILE\_FILE
pattern containing %p%c can retain those counters. Keep the exact binary/profile
bindings and label the resulting supplement separately from ordinary
exit-time collection. Where continuous collection is unavailable, retain
the behavioral test results separately. Do not change library termination
behavior or flush profiles from a signal handler to obtain coverage counters.
Abnormal child termination can distort derived counts around the aborting
call in the test driver. Use the supplement to establish the diagnostic
helpers' execution; do not infer normal-return paths from those driver counts.
