/* Parma_Polyhedra_Library Java test class of the
   Parma Polyhedra Library Java interface.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: http://bugseng.com/products/ppl/ . */

import parma_polyhedra_library.*;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.TimeUnit;

public class Parma_Polyhedra_Library_test2 {
    static {
        try {
            System.loadLibrary("ppl_java");
        }
        catch (UnsatisfiedLinkError  e) {
            System.out.println("Unable to load the library");
            System.out.println(e.getMessage());
            System.exit(-1);
        }
    }

    // Signal-based timeouts are rejected independently of build mode and
    // argument validity, before any timer or threshold state can be changed.
    public static boolean test_wall_clock_timeouts_are_rejected_for_every_argument() {
        for (int csecs : new int[] {
                Integer.MIN_VALUE, -1, 0, 1, 50, Integer.MAX_VALUE }) {
            if (!rejects_timeout_operation(
                    () -> Parma_Polyhedra_Library.set_timeout(csecs))
                || !rejects_timeout_operation(
                    () -> Parma_Polyhedra_Library.reset_timeout()))
                return false;
        }
        return true;
    }

    // This code tests the deterministic timeout functions.
    public static boolean test_deterministic_timeouts_expire_in_both_build_modes() {
        return weighted_compute_open_hypercube_generators(2000, 20);
    }

    public static boolean test_invalid_deterministic_arguments_are_rejected() {
        int[][] arguments = {{-1, 0}, {0, 0}, {0, Integer.MAX_VALUE},
                             {1, -1}, {1, Integer.MAX_VALUE}};
        for (int[] argument : arguments) {
            boolean caught = false;
            try {
                Parma_Polyhedra_Library.set_deterministic_timeout(argument[0], argument[1]);
            } catch (Invalid_Argument_Exception expected) {
                caught = true;
            } finally {
                Parma_Polyhedra_Library.reset_deterministic_timeout();
            }
            if (!caught) return false;
        }
        return true;
    }

    public static boolean test_concurrent_budgets_and_thread_finalization() {
        if (!Boolean.getBoolean("ppl.thread_safe")) return true;
        CountDownLatch armed = new CountDownLatch(2);
        CountDownLatch canceled = new CountDownLatch(1);
        boolean[] passed = {false, false};
        Throwable[] failure = {null, null};
        Thread[] workers = new Thread[2];
        for (int index = 0; index < 2; ++index) {
            final int id = index;
            workers[id] = new Thread(() -> {
                boolean entered = false;
                try {
                    Parma_Polyhedra_Library.initialize_thread(); entered = true;
                    Parma_Polyhedra_Library.set_deterministic_timeout(2000, 0);
                    armed.countDown();
                    if (!armed.await(10, TimeUnit.SECONDS))
                        throw new AssertionError("Missing concurrent timeout owner");
                    if (id == 0) {
                        Parma_Polyhedra_Library.reset_deterministic_timeout();
                        canceled.countDown();
                        // Finalization must cancel an unfinished budget. Reenter
                        // the same native thread and compute with a fresh session.
                        Parma_Polyhedra_Library.set_deterministic_timeout(1, 0);
                        Parma_Polyhedra_Library.finalize_thread(); entered = false;
                        Parma_Polyhedra_Library.initialize_thread(); entered = true;
                        NNC_Polyhedron probe = new NNC_Polyhedron(3, Degenerate_Element.UNIVERSE);
                        try { open_hypercube(3, probe); probe.generators(); }
                        finally { probe.free(); }
                        if (!weighted_compute_open_hypercube_generators(2000, 12))
                            throw new AssertionError("Reentered budget did not expire");
                        passed[id] = true;
                    } else {
                        if (!canceled.await(10, TimeUnit.SECONDS))
                            throw new AssertionError("Missing canceled owner");
                        boolean expired = false;
                        for (int dimension = 0; dimension <= 10; ++dimension) {
                            NNC_Polyhedron value = new NNC_Polyhedron(dimension, Degenerate_Element.UNIVERSE);
                            try {
                                open_hypercube(dimension, value);
                                value.generators();
                            } catch (Timeout_Exception expected) {
                                expired = true;
                                break;
                            } finally { value.free(); }
                        }
                        passed[id] = expired;
                    }
                } catch (Throwable e) { failure[id] = e; }
                finally {
                    if (entered) Parma_Polyhedra_Library.finalize_thread();
                }
            });
            workers[id].start();
        }
        for (Thread worker : workers) {
            try { worker.join(20000); }
            catch (InterruptedException e) { Thread.currentThread().interrupt(); return false; }
            if (worker.isAlive()) throw new AssertionError("Timeout worker did not finish");
        }
        for (Throwable e : failure) if (e != null) e.printStackTrace();
        return passed[0] && passed[1];
    }

    private static boolean rejects_timeout_operation(Runnable operation) {
        try {
            operation.run();
        } catch (Logic_Error_Exception e) {
            PPL_Test.println_if_noisy("Expected unsupported timeout operation:");
            PPL_Test.println_if_noisy(e.getMessage());
            return true;
        }
        PPL_Test.println_if_noisy("Unsupported timeout operation was accepted!");
        return false;
    }

    public static boolean test_disequality_constraint_is_rejected() {
        Linear_Expression_Variable le_a
            = new Linear_Expression_Variable(new Variable(0));
        Linear_Expression le_zero
            = new Linear_Expression_Coefficient(new Coefficient("0"));
        try {
            Constraint c = new Constraint(le_a,
                                          Relation_Symbol.NOT_EQUAL,
                                          le_zero);
        }
        catch (Invalid_Argument_Exception e) {
            PPL_Test.println_if_noisy("Expected invalid argument exception"
                                      + " caught!");
            PPL_Test.println_if_noisy(e.getMessage());
            return true;
        }
        PPL_Test.println_if_noisy("Expected invalid argument exception"
                                  + " NOT caught!");
        return false;
    }


    // Rejecting either signal-timeout operation must not cancel the distinct
    // deterministic threshold. The bounded loop is a control on retained
    // cancellation state, not a test that arms an operating-system timer.
    public static boolean test_rejected_wall_clock_calls_preserve_an_active_deterministic_timeout() {
        Parma_Polyhedra_Library.set_deterministic_timeout(2000, 0);
        try {
            if (!rejects_timeout_operation(
                    () -> Parma_Polyhedra_Library.set_timeout(1))
                || !rejects_timeout_operation(
                    () -> Parma_Polyhedra_Library.reset_timeout()))
                return false;
            for (int i = 0; i <= 10; ++i) {
                NNC_Polyhedron ph
                    = new NNC_Polyhedron(i, Degenerate_Element.UNIVERSE);
                try { open_hypercube(i, ph); ph.generators(); }
                finally { ph.free(); }
            }
        } catch (Timeout_Exception e) {
            PPL_Test.println_if_noisy("Retained deterministic timeout caught:");
            PPL_Test.println_if_noisy(e.getMessage());
            return true;
        } finally {
            Parma_Polyhedra_Library.reset_deterministic_timeout();
        }
        PPL_Test.println_if_noisy("Deterministic threshold was not retained!");
        return false;
    }


    public static void main(String[] args) {
        Parma_Polyhedra_Library.initialize_library();
        boolean test_result_ok =
            Test_Executor.executeTests(Parma_Polyhedra_Library_test2.class);
        Parma_Polyhedra_Library.finalize_library();
        if (!test_result_ok)
            System.exit(1);
        System.exit(0);
    }

    private static void open_hypercube(int dimension, Polyhedron ph) {
        Linear_Expression le_zero
            = new Linear_Expression_Coefficient(new Coefficient("0"));
        Linear_Expression le_one
            = new Linear_Expression_Coefficient(new Coefficient("1"));

        Constraint_System cs = new Constraint_System();
        Linear_Expression le;
        Constraint c;
        for (int i = 0; i < dimension; ++i) {
            // Variable(i) > 0.
            le = new Linear_Expression_Variable(new Variable(i));
            c = new Constraint(le, Relation_Symbol.GREATER_THAN, le_zero);
            cs.add(c);
            // Variable(i) < 1.
            c = new Constraint(le, Relation_Symbol.LESS_THAN, le_one);
            cs.add(c);
        }
        ph.add_constraints(cs);
    }

    private static boolean
        weighted_compute_open_hypercube_generators(int weight,
                                                   int max_dimension) {
        for (int i = 0; i <= max_dimension; ++i) {
            NNC_Polyhedron ph = new NNC_Polyhedron(i, Degenerate_Element.UNIVERSE);
            try {
                open_hypercube(i, ph);
                PPL_Test.println_if_noisy("Hypercube of dimension " + i);
                Parma_Polyhedra_Library.set_deterministic_timeout(weight, 0);
                try {
                    ph.generators();
                } finally {
                    Parma_Polyhedra_Library.reset_deterministic_timeout();
                }
            } catch (Timeout_Exception e) {
                PPL_Test.println_if_noisy("Expected timeout exception caught:");
                PPL_Test.println_if_noisy(e.getMessage());
                return true;
            } catch (Exception e) {
                PPL_Test.println_if_noisy("Unexpected exception caught:");
                PPL_Test.println_if_noisy(e.getMessage());
                return false;
            } finally { ph.free(); }
        }
        // Should not reach this point.
        PPL_Test.println_if_noisy("Expected timeout exception NOT caught!");
        return false;
    }
}
