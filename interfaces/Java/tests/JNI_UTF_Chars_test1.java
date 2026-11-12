/* JNI UTF-character lease regressions through public interfaces.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */
import parma_polyhedra_library.*;
import parma_polyhedra_library.IO;

public class JNI_UTF_Chars_test1 {
    static {
        System.loadLibrary("ppl_java");
        System.load(System.getProperty("ppl.jni_utf_test_library"));
    }
    private static native void begin(int mode, String watched);
    private static native long end();
    private static native boolean allocationFailed();
    private static native boolean guardCleanup();
    private static native void releaseWhilePending(String text, Throwable error);
    private static native boolean writeVariableToFailingStream();
    private static int failures;
    private static void check(String label, boolean value) {
        if (!value) { ++failures; System.err.println("FAIL: " + label); }
    }
    private static long observe(int mode, String watched, Runnable operation) {
        begin(mode, watched);
        long counts;
        try { operation.run(); }
        finally { counts = end(); }
        return counts;
    }
    private static void balanced(String label, long counts, long acquired) {
        System.out.println(label + ": acquisitions=" + (counts >>> 32)
                           + " releases=" + (counts & 0xffffffffL));
        check(label + " lease balance", counts == ((acquired << 32) | acquired));
    }
    private static class Text_Expression extends Linear_Expression_Coefficient {
        Text_Expression(final String text, final RuntimeException failure) {
            super(new Coefficient(0));
            coeff = new Coefficient(0) {
                public String toString() { if (failure != null) throw failure; return text; }
            };
        }
        public Text_Expression clone() { return this; }
    }
    /** @verifies PPL-SPEC-001688 Checks successful coefficient import without value changes.
     * @verifies PPL-SPEC-001690 Checks conversion failures and pending exceptions.
     * @verifies PPL-SPEC-001707 Checks successful and exceptional coefficient-buffer release.
     */
    private static void coefficients() {
        final MIP_Problem problem = new MIP_Problem(0);
        try {
            balanced("coefficient success", observe(0, "7", () ->
                problem.set_objective_function(new Text_Expression("7", null))), 1);
            check("imported coefficient value", problem.objective_function().toString().equals("7"));
            balanced("coefficient parse failure", observe(0, "not-an-integer", () -> {
                try {
                    problem.set_objective_function(new Text_Expression("not-an-integer", null));
                    check("parse failure raised", false);
                } catch (RuntimeException expected) { }
            }), 1);
            if (Boolean.getBoolean("ppl.checked_coefficients")) {
                final String overflow = java.math.BigInteger.ONE
                    .shiftLeft(Coefficient.bits() - 1).toString();
                balanced("coefficient overflow", observe(0, overflow, () -> {
                    try {
                        problem.set_objective_function(new Text_Expression(overflow, null));
                        check("overflow raised", false);
                    } catch (Overflow_Error_Exception expected) { }
                }), 1);
            }
            final RuntimeException sentinel = new RuntimeException("callback sentinel");
            balanced("callback exception", observe(0, "7", () -> {
                try {
                    problem.set_objective_function(new Text_Expression("7", sentinel));
                    check("callback raised", false);
                } catch (RuntimeException caught) { check("callback identity", caught == sentinel); }
            }), 0);
            balanced("failed UTF acquisition", observe(1, "7", () -> {
                try {
                    problem.set_objective_function(new Text_Expression("7", null));
                    check("acquisition error raised", false);
                } catch (OutOfMemoryError expected) { }
            }), 0);
            balanced("release with pending exception", observe(0, "pending", () -> {
                try {
                    releaseWhilePending("pending", sentinel);
                    check("pending exception raised", false);
                } catch (RuntimeException caught) { check("pending identity", caught == sentinel); }
            }), 1);
            check("problem remains usable", problem.OK());
        } finally { problem.free(); }
    }
    /** @verifies PPL-SPEC-001707 Checks the formatting lease on a public output failure. */
    private static void formatting() {
        final String label = "watched_variable_0";
        Variable.setStringifier(id -> label);
        try {
            balanced("formatter success", observe(0, label, () ->
                check("formatted variable", new Variable(0).toString().equals(label))), 1);
            balanced("formatter stream failure", observe(0, label, () ->
                check("stream failure raised", writeVariableToFailingStream())), 1);
            balanced("formatter failed UTF acquisition", observe(1, label, () -> {
                try {
                    new Variable(0).toString();
                    check("formatter acquisition error raised", false);
                } catch (OutOfMemoryError expected) { }
            }), 0);
        } finally { Variable.setStringifier(null); }
    }
    /** @verifies PPL-SPEC-001690 Checks native allocation-error translation.
     * @verifies PPL-SPEC-001707 Checks text-wrapping lease release.
     */
    private static void wrapping() {
        final String input = "allocation_probe_0123456789abcdefghijklmnopqrstuvwxyz"
            + "0123456789abcdefghijklmnopqrstuvwxyz0123456789abcdefghijklmnopqrstuvwxyz";
        balanced("wrap success", observe(0, input, () ->
            check("wrapped text", IO.wrap_string(input, 0, 1024, 1024).equals(input))), 1);
        balanced("wrap failed UTF acquisition", observe(1, input, () -> {
            try {
                IO.wrap_string(input, 0, 1024, 1024);
                check("wrap acquisition error raised", false);
            } catch (OutOfMemoryError expected) { }
        }), 0);
        if (Boolean.getBoolean("ppl.inject_cpp_allocations")) {
            final boolean[] raised = { false };
            balanced("wrap allocation failure", observe(2, input, () -> {
                try {
                    IO.wrap_string(input, 0, 1024, 1024);
                } catch (RuntimeException expected) { raised[0] = true; }
            }), 1);
            // Executable allocation replacements need not intercept calls
            // bound to a sanitizer or another runtime in this Java process.
            if (allocationFailed()) {
                check("native allocation error raised", raised[0]);
            } else {
                check("uninjected wrapping succeeded", !raised[0]);
                System.out.println("SKIP: shared native allocator interception unavailable in this Java process");
            }
        } else {
            System.out.println("SKIP: wrap allocation injection unavailable on this loader/configuration");
        }
    }
    public static void main(String[] args) {
        Parma_Polyhedra_Library.initialize_library();
        try {
            check("guard scope and unwind", guardCleanup());
            coefficients(); formatting(); wrapping();
        } finally { Parma_Polyhedra_Library.finalize_library(); }
        if (failures != 0) throw new AssertionError(failures + " UTF-character lease checks failed");
    }
}
