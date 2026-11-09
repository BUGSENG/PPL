/* Java PIP tree ownership and invalidation regressions.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */

import parma_polyhedra_library.*;
import java.lang.ref.WeakReference;
import java.util.ArrayList;
import java.util.Iterator;

public class PIP_Lifetime_test1 {
    static { System.loadLibrary("ppl_java"); }

    private static void check(String message, boolean condition) {
        if (!condition) throw new AssertionError(message);
    }

    private static Linear_Expression c(int value) {
        return new Linear_Expression_Coefficient(new Coefficient(value));
    }

    private static Linear_Expression v(int index) {
        return new Linear_Expression_Variable(new Variable(index));
    }

    private static Constraint lower(Linear_Expression lhs,
                                     Linear_Expression rhs) {
        return new Constraint(lhs, Relation_Symbol.GREATER_OR_EQUAL, rhs);
    }

    private static PIP_Problem scalar() {
        Constraint_System constraints = new Constraint_System();
        constraints.add(lower(v(0), c(1)));
        Variables_Set parameters = new Variables_Set();
        parameters.add(new Variable(1));
        return new PIP_Problem(2, constraints, parameters);
    }

    private static PIP_Problem branching() {
        boolean narrow = Coefficient.bits() == 8;
        Constraint_System constraints = new Constraint_System();
        constraints.add(lower(v(0).times(new Coefficient(2)).sum(
            v(1).times(new Coefficient(narrow ? 1 : 3))), c(narrow ? 6 : 8)));
        constraints.add(lower(v(0).times(new Coefficient(narrow ? 1 : 4))
            .subtract(v(1)), c(narrow ? 0 : 4)));
        constraints.add(lower(v(2), v(0)));
        constraints.add(lower(v(3), v(1)));
        Variables_Set parameters = new Variables_Set();
        parameters.add(new Variable(2));
        parameters.add(new Variable(3));
        return new PIP_Problem(4, constraints, parameters);
    }

    private static PIP_Tree_Node get(PIP_Problem problem, boolean optimizing) {
        return optimizing ? problem.optimizing_solution() : problem.solution();
    }

    private static void gc() {
        System.gc();
        System.runFinalization();
        System.gc();
    }

    private static void await_collection(WeakReference<?> reference) {
        for (int attempt = 0; attempt < 40 && reference.get() != null; ++attempt) {
            gc();
            try { Thread.sleep(10); }
            catch (InterruptedException interrupted) {
                Thread.currentThread().interrupt();
                throw new AssertionError(interrupted);
            }
        }
        check("owner or parent wrapper was retained after its last use",
              reference.get() == null);
    }

    private static class Handle {
        PIP_Tree_Node node;
        final WeakReference<PIP_Problem> owner;
        final WeakReference<PIP_Tree_Node> root;
        final boolean same_as_root;

        Handle(PIP_Tree_Node value, PIP_Problem problem, PIP_Tree_Node parent) {
            node = value;
            owner = new WeakReference<PIP_Problem>(problem);
            root = new WeakReference<PIP_Tree_Node>(parent);
            same_as_root = value == parent;
        }
    }

    private static Handle detached(boolean optimizing, int mode) {
        PIP_Problem problem = mode < 2 ? scalar() : branching();
        PIP_Tree_Node root = get(problem, optimizing);
        PIP_Tree_Node node = root;
        switch (mode) {
        case 0: break;                         // Ordinary solution handle.
        case 1: node = node.as_solution().as_solution(); break;
        case 2: break;                         // Ordinary decision handle.
        case 3: node = node.as_decision().as_decision(); break;
        case 4: node = node.as_decision().child_node(true); break;
        case 5: node = node.as_decision().child_node(true).as_decision(); break;
        case 6: node = node.as_decision().child_node(true)
                           .as_decision().child_node(true); break;
        case 7: node = node.as_decision().child_node(true)
                           .as_decision().child_node(true).as_solution(); break;
        default: throw new AssertionError("unknown handle mode");
        }
        return new Handle(node, problem, root);
    }

    /** @verifies PPL-SPEC-001691 Checks GC-visible owner retention. */
    public static boolean test_gc_retains_owners_for_ordinary_and_typed_views() {
        for (boolean optimizing : new boolean[] {false, true}) {
            for (int mode = 0; mode < 8; ++mode) {
                Handle handle = detached(optimizing, mode);
                gc();
                // Check reachability before touching a possibly dangling
                // pointer: this regression is safe against the old binding.
                check("tree view lost its owning problem in mode " + mode,
                      handle.owner.get() != null);
                if (!handle.same_as_root) await_collection(handle.root);
                check("retained view is unusable", handle.node.OK());
                check("retained view cannot inspect its context",
                      handle.node.constraints() != null);
                WeakReference<PIP_Problem> owner = handle.owner;
                handle.node = null;
                await_collection(owner);
            }
        }
        return true;
    }

    private static void expect_stale(Runnable operation) {
        try {
            operation.run();
            throw new AssertionError("stale PIP tree view was accepted");
        } catch (Invalid_Argument_Exception expected) {
            check("wrong error for stale view", expected.getMessage().startsWith(
                "PPL Java PIP tree handle is no longer valid:"));
        }
    }

    private static void all_stale(final PIP_Tree_Node node) {
        expect_stale(new Runnable() { public void run() { node.OK(); }});
        expect_stale(new Runnable() { public void run() { node.constraints(); }});
        expect_stale(new Runnable() { public void run() { node.artificials(); }});
        expect_stale(new Runnable() { public void run() { node.number_of_artificials(); }});
        expect_stale(new Runnable() { public void run() { node.as_solution(); }});
        expect_stale(new Runnable() { public void run() { node.as_decision(); }});
        expect_stale(new Runnable() { public void run() { node.toString(); }});
        if (node instanceof PIP_Solution_Node) {
            expect_stale(new Runnable() { public void run() {
                ((PIP_Solution_Node)node).parametric_values(new Variable(0));
            }});
        }
        if (node instanceof PIP_Decision_Node) {
            expect_stale(new Runnable() { public void run() {
                ((PIP_Decision_Node)node).child_node(true);
            }});
            expect_stale(new Runnable() { public void run() {
                ((PIP_Decision_Node)node).child_node(false);
            }});
        }
    }

    private static ArrayList<PIP_Tree_Node> views(PIP_Problem problem,
                                                 boolean optimizing) {
        ArrayList<PIP_Tree_Node> result = new ArrayList<PIP_Tree_Node>();
        PIP_Tree_Node root = get(problem, optimizing);
        PIP_Decision_Node decision = root.as_decision();
        PIP_Tree_Node child = decision.child_node(true);
        PIP_Decision_Node child_decision = child.as_decision();
        PIP_Tree_Node leaf = child_decision.child_node(false);
        result.add(root); result.add(decision); result.add(child);
        result.add(child_decision); result.add(leaf); result.add(leaf.as_solution());
        return result;
    }

    private interface Update { void run(PIP_Problem problem); }

    /** @verifies PPL-SPEC-001691 Checks invalidation by native updates. */
    public static boolean test_updates_invalidate_all_handle_kinds() {
        Update[] updates = new Update[] {
            new Update() { public void run(PIP_Problem p) { p.clear(); }},
            new Update() { public void run(PIP_Problem p) {
                p.add_constraint(lower(v(0), c(2)));
            }},
            new Update() { public void run(PIP_Problem p) {
                Constraint_System cs = new Constraint_System();
                cs.add(lower(v(0), c(2))); p.add_constraints(cs);
            }},
            new Update() { public void run(PIP_Problem p) {
                p.add_constraints(new Constraint_System());
            }},
            new Update() { public void run(PIP_Problem p) {
                p.add_space_dimensions_and_embed(1, 0);
            }},
            new Update() { public void run(PIP_Problem p) {
                p.add_space_dimensions_and_embed(0, 1);
            }},
            new Update() { public void run(PIP_Problem p) {
                p.add_space_dimensions_and_embed(0, 0);
            }},
            new Update() { public void run(PIP_Problem p) {
                Variables_Set parameters = new Variables_Set();
                parameters.add(new Variable(2));
                p.add_to_parameter_space_dimensions(parameters);
            }},
            new Update() { public void run(PIP_Problem p) {
                Variables_Set processed = new Variables_Set();
                processed.add(new Variable(1));
                try { p.add_to_parameter_space_dimensions(processed); }
                catch (Invalid_Argument_Exception expected) { return; }
                throw new AssertionError("processed variable became a parameter");
            }},
            new Update() { public void run(PIP_Problem p) {
                p.add_to_parameter_space_dimensions(new Variables_Set());
            }},
            new Update() { public void run(PIP_Problem p) {
                p.set_pip_problem_control_parameter(
                    PIP_Problem_Control_Parameter_Value.CUTTING_STRATEGY_ALL);
            }},
            new Update() { public void run(PIP_Problem p) {
                try { p.set_big_parameter_dimension(2); }
                catch (Invalid_Argument_Exception expected) {
                    check("wrong rejection of processed big parameter",
                          expected.getMessage().contains("newly-added parameters"));
                    return;
                }
                throw new AssertionError("processed big parameter accepted");
            }},
            new Update() { public void run(PIP_Problem p) {
                try { p.set_big_parameter_dimension(0); }
                catch (Invalid_Argument_Exception expected) { return; }
                throw new AssertionError("nonparameter big dimension accepted");
            }}
        };
        for (boolean optimizing : new boolean[] {false, true}) {
            for (Update update : updates) {
                PIP_Problem problem = branching();
                try {
                    ArrayList<PIP_Tree_Node> old = views(problem, optimizing);
                    update.run(problem);
                    for (PIP_Tree_Node node : old) all_stale(node);
                    check("mutated owner invariants", problem.OK());
                    problem.clear();
                    PIP_Tree_Node fresh = get(problem, optimizing);
                    check("fresh handle after update", fresh.OK());
                    for (PIP_Tree_Node node : old) all_stale(node);
                    problem.free();
                    all_stale(fresh);
                } finally { problem.free(); }
            }
        }
        return true;
    }

    /** @verifies PPL-SPEC-001691 Checks release, stale views and independent owned copies. */
    public static boolean test_free_invalidates_views_and_copy_owners_are_independent() {
        for (boolean optimizing : new boolean[] {false, true}) {
            PIP_Problem problem = branching();
            PIP_Problem copy = new PIP_Problem(problem);
            try {
                ArrayList<PIP_Tree_Node> old = views(problem, optimizing);
                PIP_Tree_Node copy_view = get(copy, optimizing);
                problem.free(); problem.free();
                for (PIP_Tree_Node node : old) all_stale(node);
                check("freeing original invalidated deep copy", copy_view.OK());
                copy.clear();
                all_stale(copy_view);
            } finally { problem.free(); copy.free(); }
        }
        return true;
    }

    private static class Finalizable_Problem extends PIP_Problem {
        Finalizable_Problem() { super(1); }
        void release_through_finalizer() { super.finalize(); }
    }

    public static boolean test_finalization_invalidates_views_and_is_idempotent() {
        for (boolean optimizing : new boolean[] {false, true}) {
            Finalizable_Problem problem = new Finalizable_Problem();
            PIP_Tree_Node ordinary = get(problem, optimizing);
            PIP_Solution_Node typed = ordinary.as_solution();
            problem.release_through_finalizer();
            all_stale(ordinary); all_stale(typed);
            problem.release_through_finalizer();
            problem.free();
        }
        return true;
    }

    public static boolean test_cached_queries_and_rejected_arguments_preserve_views() {
        for (boolean optimizing : new boolean[] {false, true}) {
            PIP_Problem problem = branching();
            try {
                ArrayList<PIP_Tree_Node> old = views(problem, optimizing);
                check("branching problem feasible", problem.is_satisfiable());
                problem.solve(); problem.solution(); problem.optimizing_solution();
                problem.constraints(); problem.parameter_space_dimensions();
                problem.get_pip_problem_control_parameter(
                    PIP_Problem_Control_Parameter_Name.CUTTING_STRATEGY);
                try {
                    problem.add_space_dimensions_and_embed(-1, 0);
                    throw new AssertionError("negative dimension accepted");
                } catch (Invalid_Argument_Exception expected) { }
                for (PIP_Tree_Node node : old)
                    check("cached query invalidated a view", node.OK());
            } finally { problem.free(); }
        }
        return true;
    }

    private static Handle detached_bottom(boolean optimizing) {
        Constraint_System constraints = new Constraint_System();
        constraints.add(lower(c(0), c(1)));
        PIP_Problem problem = new PIP_Problem(0, constraints, new Variables_Set());
        PIP_Tree_Node bottom = get(problem, optimizing);
        return new Handle(bottom, problem, bottom);
    }

    public static boolean test_bottom_and_unbound_wrappers_are_safe() {
        for (boolean optimizing : new boolean[] {false, true}) {
            Handle handle = detached_bottom(optimizing);
            gc();
            check("bottom must retain its owner", handle.owner.get() != null);
            check("bottom is not a solution or decision",
                  handle.node.as_solution() == null && handle.node.as_decision() == null);
            try {
                handle.node.OK();
                throw new AssertionError("bottom invariant access accepted");
            } catch (Invalid_Argument_Exception expected) { }
            PIP_Problem owner = handle.owner.get();
            owner.clear(); all_stale(handle.node);
            check("cleared bottom has fresh solution", get(owner, optimizing).OK());
            owner.free();
        }
        PIP_Tree_Node[] unbound = {new PIP_Tree_Node(),
            new PIP_Solution_Node(), new PIP_Decision_Node()};
        for (PIP_Tree_Node node : unbound) {
            try {
                node.as_solution();
                throw new AssertionError("unbound tree view was accepted");
            } catch (Invalid_Argument_Exception expected) { }
        }
        return true;
    }

    public static boolean test_release_during_argument_conversion_is_checked() {
        final PIP_Problem problem = scalar();
        PIP_Tree_Node view = problem.solution();
        Constraint_System callback = new Constraint_System() {
            public Iterator<Constraint> iterator() {
                problem.free();
                return super.iterator();
            }
        };
        try {
            problem.add_constraints(callback);
            throw new AssertionError("released argument owner was accepted");
        } catch (Invalid_Argument_Exception expected) {
            all_stale(view);
        } finally { problem.free(); }
        return true;
    }

    public static void main(String[] args) {
        Parma_Polyhedra_Library.initialize_library();
        boolean ok = Test_Executor.executeTests(PIP_Lifetime_test1.class);
        gc();
        Parma_Polyhedra_Library.finalize_library();
        if (!ok) System.exit(1);
    }
}
