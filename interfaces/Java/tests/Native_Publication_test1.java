/* @verifies PPL-SPEC-001691 Checks native ownership publication and cleanup.
   Native ownership publication regressions.
   Copyright (C) 2026 BUGSENG srl (https://bugseng.com).
   Distributed under the GNU Affero General Public License, version 3 only. */
import parma_polyhedra_library.*;
import java.lang.reflect.Field;

public class Native_Publication_test1 {
    static {
        System.loadLibrary("ppl_java");
        System.load(System.getProperty("ppl.native_publication_test_library"));
    }
    private static final boolean observeCppAllocations =
        Boolean.getBoolean("ppl.inject_cpp_allocations");
    private static native void begin(int allocation, int object, boolean generation,
                                     int lookup, boolean observeCpp);
    private static native long[] end();
    private static void check(boolean ok, String message) {
        if (!ok) throw new AssertionError(message);
    }
    private static boolean available(String name) {
        try { Class.forName("parma_polyhedra_library." + name); return true; }
        catch (ClassNotFoundException absent) { return false; }
    }
    private static void free(Object... values) { Powerset_Lifetime_test1.free(values); }
    private static Object call(Object target, String method, Object... args) {
        return PPL_Test_Reflection.call(target, method, args);
    }
    private static Object callStatic(Class<?> type, String name, Object... args) {
        try { return PPL_Test_Reflection.method(type.getMethods(), name, args).invoke(null, args); }
        catch (java.lang.reflect.InvocationTargetException error) {
            Throwable cause = error.getCause();
            if (cause instanceof Error) throw (Error) cause;
            if (cause instanceof RuntimeException) throw (RuntimeException) cause;
            throw new RuntimeException(cause);
        } catch (ReflectiveOperationException error) { throw new RuntimeException(error); }
    }
    /** @verifies PPL-SPEC-001691 Checks allocation balance on success and native/JNI failures. */
    private static long[] run(String label, Runnable operation, int allocation,
                              int object, boolean generation) {
        return run(label, operation, allocation, object, generation, 0);
    }
    private static long[] run(String label, Runnable operation, int allocation,
                              int object, boolean generation, int lookup) {
        boolean threw = false;
        check(observeCppAllocations || allocation == 0,
              label + ": requested native allocation injection while disabled");
        begin(allocation, object, generation, lookup, observeCppAllocations);
        long[] counts;
        try { operation.run(); }
        catch (OutOfMemoryError | RuntimeException expected) { threw = true; }
        finally { counts = end(); }
        check(counts[4] == 0, label + ": allocation observer exhausted");
        if (observeCppAllocations) {
            check(counts[3] == 0, label + ": stranded native allocations=" + counts[3]);
        } else {
            check(counts[0] == 0 && counts[3] == 0,
                  label + ": native allocation observer active while disabled");
        }
        boolean requested = allocation != 0 || object != 0 || generation || lookup != 0;
        check(!requested || counts[2] != 0,
              label + ": requested fault not consumed (allocation=" + allocation
              + ", object=" + object + ", generation=" + generation
              + ", lookup=" + lookup + ")");
        check(threw == (counts[2] != 0), label + ": exception/injection mismatch");
        return counts;
    }
    private static void faults(String label, Runnable operation) {
        faults(label, operation, true);
    }
    private static void faults(String label, Runnable operation, boolean nativeStorage) {
        operation.run(); // Resolve classes and methods before observing allocations.
        long[] counts = run(label, operation, 0, 0, false);
        for (int i = 1; i <= counts[1]; ++i) run(label, operation, 0, i, false);
        for (int i = 1; i <= counts[5]; ++i) run(label, operation, 0, 0, false, i);
        if (observeCppAllocations) {
            check(nativeStorage ? counts[0] > 0 : counts[0] == 0,
                  label + ": unexpected native allocation count");
            for (int i = 1; i <= counts[0]; ++i) run(label, operation, i, 0, false);
        }
        System.out.println(label + ": native allocations=" + counts[0]
                           + " JNI objects=" + counts[1] + " lookups=" + counts[5]);
    }
    public static void main(String[] args) throws Exception {
        Parma_Polyhedra_Library.initialize_library();
        if (!observeCppAllocations) {
            System.out.println("SKIP: native C++ allocation injection/accounting: "
                               + "JVM preload interposition not enabled");
        }
        try {
            for (String suffix : new String[]{"C_Polyhedron", "NNC_Polyhedron", "Grid"}) {
                Class<?> type;
                try { type = Class.forName("parma_polyhedra_library.Pointset_Powerset_" + suffix); }
                catch (ClassNotFoundException absent) { continue; }
                Object owner = PPL_Test_Reflection.make(type, 1L, Degenerate_Element.UNIVERSE);
                Object cursor = call(owner, "begin_iterator");
                try {
                    faults("iterator " + suffix, () -> free(call(owner, "begin_iterator")));
                    faults("copy iterator " + suffix,
                           () -> free(PPL_Test_Reflection.make(cursor.getClass(), cursor)));
                    faults("borrowed disjunct " + suffix,
                           () -> free(call(cursor, "get_disjunct")), false);
                    // Force generation allocation rather than reusing the warm-up token.
                    Field token = PPL_Object.class.getDeclaredField("generation");
                    token.setAccessible(true); token.set(owner, null);
                    run("generation " + suffix, () -> free(call(owner, "begin_iterator")),
                        0, 0, true);
                } finally { free(cursor, owner); }
            }
            Class<?> poly;
            try { poly = Class.forName("parma_polyhedra_library.C_Polyhedron"); }
            catch (ClassNotFoundException absent) { return; }
            Object input = PPL_Test_Reflection.make(poly, 2L, Degenerate_Element.EMPTY);
            try {
                if (available("Pointset_Powerset_NNC_Polyhedron")) faults("linear partition", () -> {
                    Object pair = callStatic(poly, "linear_partition", input, input);
                    free(call(pair, "getFirst"), call(pair, "getSecond"));
                });
                if (available("Grid") && available("Pointset_Powerset_Grid")) {
                    Class<?> gridType = Class.forName("parma_polyhedra_library.Grid");
                    Object grid = PPL_Test_Reflection.make(gridType, 2L, Degenerate_Element.UNIVERSE);
                    By_Reference<Boolean> finite = new By_Reference<Boolean>(false);
                    try {
                        faults("approximate partition", () -> {
                            Object pair = callStatic(gridType, "approximate_partition", grid, grid, finite);
                            free(call(pair, "getFirst"), call(pair, "getSecond"));
                        });
                    } finally { free(grid); }
                }
                faults("ranking output replacement", () -> {
                    Object output = PPL_Test_Reflection.make(poly, 3L, Degenerate_Element.UNIVERSE);
                    try {
                        callStatic(Termination.class,
                            "all_affine_ranking_functions_MS_C_Polyhedron", input, output);
                        check(call(output, "space_dimension").equals(2L), "wrong ranking output");
                    } finally { free(output); }
                });
                faults("ranking output pair replacement", () -> {
                    Object[] output = {null, null};
                    try {
                        output[0] = PPL_Test_Reflection.make(poly, 3L, Degenerate_Element.UNIVERSE);
                        output[1] = PPL_Test_Reflection.make(poly, 3L, Degenerate_Element.UNIVERSE);
                        callStatic(Termination.class, "all_affine_quasi_ranking_functions_MS_C_Polyhedron",
                                   input, output[0], output[1]);
                        check(call(output[0], "space_dimension").equals(2L), "wrong first ranking output");
                        check(call(output[1], "space_dimension").equals(2L), "wrong second ranking output");
                    } finally { for (Object value : output) if (value != null) free(value); }
                });
                if (available("NNC_Polyhedron")) {
                    Object wrong = PPL_Test_Reflection.make(
                        Class.forName("parma_polyhedra_library.NNC_Polyhedron"),
                        3L, Degenerate_Element.UNIVERSE);
                    try {
                        try {
                            callStatic(Termination.class, "all_affine_ranking_functions_MS_C_Polyhedron", input, wrong);
                            check(false, "accepted ranking output with incompatible topology");
                        } catch (Invalid_Argument_Exception expected) {
                            check(call(wrong, "space_dimension").equals(3L), "changed rejected output");
                        }
                    } finally { free(wrong); }
                }
            } finally { free(input); }
        } finally { Parma_Polyhedra_Library.finalize_library(); }
    }
}
