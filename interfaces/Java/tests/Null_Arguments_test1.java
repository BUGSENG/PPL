/* Test null arguments of Java native entry points.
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
site: https://bugseng.com/ppl . */

import parma_polyhedra_library.*;
import java.lang.reflect.Constructor;
import java.lang.reflect.InvocationTargetException;

// A null value object, null output object or null enumeration value passed
// to a native method must raise a Java exception; before the fix several of
// these calls crashed the JVM. Classes that may not be instantiated in a
// given configuration are reached through reflection.
public class Null_Arguments_test1 {
    static {
        System.loadLibrary("ppl_java");
    }

    interface Body { void run() throws Throwable; }

    private static Linear_Expression var(int i) {
        return new Linear_Expression_Variable(new Variable(i));
    }

    private static Linear_Expression constant(int c) {
        return new Linear_Expression_Coefficient(new Coefficient(c));
    }

    private static C_Polyhedron square() {
        C_Polyhedron ph = new C_Polyhedron(2, Degenerate_Element.UNIVERSE);
        for (int i = 0; i < 2; ++i) {
            ph.add_constraint(new Constraint(var(i), Relation_Symbol.GREATER_OR_EQUAL, constant(0)));
            ph.add_constraint(new Constraint(var(i), Relation_Symbol.LESS_OR_EQUAL, constant(3)));
        }
        return ph;
    }

    // Returns true if body raised a Java exception (as expected).
    private static boolean rejects(String what, Body body) {
        try {
            body.run();
            System.out.println(what + ": no exception");
            return false;
        }
        catch (InvocationTargetException e) {
            Throwable cause = e.getCause();
            return cause instanceof Invalid_Argument_Exception
                || cause instanceof NullPointerException;
        }
        catch (Invalid_Argument_Exception e) {
            return true;
        }
        catch (NullPointerException e) {
            return true;
        }
        catch (Throwable e) {
            System.out.println(what + ": unexpected " + e);
            return false;
        }
    }

    private static Class<?> optional_class(String name) {
        try {
            return Class.forName("parma_polyhedra_library." + name);
        }
        catch (ClassNotFoundException e) {
            return null;
        }
    }

    /** @verifies PPL-SPEC-001728 Rejects a null degenerate element. */
    public static boolean test_null_degenerate_element() {
        return rejects("new C_Polyhedron(2, null)",
                       () -> new C_Polyhedron(2, (Degenerate_Element) null))
            && rejects("new NNC_Polyhedron(2, null)",
                       () -> new NNC_Polyhedron(2, (Degenerate_Element) null));
    }

    /** @verifies PPL-SPEC-001728 Rejects a null complexity class. */
    public static boolean test_null_complexity_class() {
        final C_Polyhedron ph = square();
        boolean ok = rejects("new C_Polyhedron(ph, null)",
                             () -> new C_Polyhedron(ph, (Complexity_Class) null))
            && rejects("drop_some_non_integer_points(null)",
                       () -> ph.drop_some_non_integer_points((Complexity_Class) null))
            && rejects("drop_some_non_integer_points(vars, null)",
                       () -> ph.drop_some_non_integer_points(new Variables_Set(),
                                                            (Complexity_Class) null));
        for (String name : new String[] { "Rational_Box", "BD_Shape_mpz_class",
                                          "Octagonal_Shape_double" }) {
            final Class<?> c = optional_class(name);
            if (c == null)
                continue;
            ok = ok && rejects("new " + name + "(ph, null)", () -> {
                    Constructor<?> k = c.getConstructor(C_Polyhedron.class,
                                                        Complexity_Class.class);
                    k.newInstance(ph, null);
                });
        }
        return ok && ph.OK();
    }

    /** @verifies PPL-SPEC-001728 Rejects a null relation in a constraint. */
    public static boolean test_null_constraint_relation() {
        final C_Polyhedron ph = square();
        final C_Polyhedron before = new C_Polyhedron(ph);
        return rejects("add_constraint with null relation", () ->
                           ph.add_constraint(new Constraint(var(0), null, constant(0))))
            && ph.equals(before) && ph.OK();
    }

    /** @verifies PPL-SPEC-001728 Rejects null output arguments without partial updates. */
    public static boolean test_null_output_arguments() {
        final C_Polyhedron ph = square();
        final Coefficient n = new Coefficient(7);
        final Coefficient d = new Coefficient(7);
        final By_Reference<Boolean> ref = new By_Reference<Boolean>(false);
        final Generator g = Generator.point(var(0), new Coefficient(1));
        boolean ok
            = rejects("maximize(le, n, d, null)",
                      () -> ph.maximize(var(0), n, d, null))
            && rejects("minimize(le, n, d, null, g)",
                       () -> ph.minimize(var(0), n, d, null, g))
            && rejects("maximize(le, n, d, ref, null)",
                       () -> ph.maximize(var(0), n, d, ref, (Generator) null));
        // The outputs that were supplied are left untouched.
        ok = ok && n.getBigInteger().intValue() == 7
            && d.getBigInteger().intValue() == 7;
        final MIP_Problem mip = new MIP_Problem(2, ph.constraints(), var(0),
                                                Optimization_Mode.MAXIMIZATION);
        ok = ok && mip.solve() == MIP_Problem_Status.OPTIMIZED_MIP_PROBLEM
            && rejects("MIP_Problem.optimal_value(null, d)",
                       () -> mip.optimal_value(null, d))
            && rejects("MIP_Problem.optimal_value(n, null)",
                       () -> mip.optimal_value(n, null))
            && rejects("MIP_Problem.evaluate_objective_function(p, null, d)",
                       () -> mip.evaluate_objective_function(mip.optimizing_point(),
                                                             null, d));
        return ok && n.getBigInteger().intValue() == 7
            && d.getBigInteger().intValue() == 7 && ph.OK() && mip.OK();
    }

    /** @verifies PPL-SPEC-001728 Rejects a token reference holding null. */
    public static boolean test_null_widening_tokens() {
        final C_Polyhedron x = square();
        final C_Polyhedron y = square();
        x.add_constraint(new Constraint(var(0), Relation_Symbol.LESS_OR_EQUAL, constant(5)));
        final By_Reference<Integer> tokens = new By_Reference<Integer>(null);
        return rejects("H79_widening_assign(y, reference to null)",
                       () -> x.H79_widening_assign(y, tokens))
            && x.OK();
    }

    public static void main(String[] args) {
        Parma_Polyhedra_Library.initialize_library();
        boolean ok = Test_Executor.executeTests(Null_Arguments_test1.class);
        Parma_Polyhedra_Library.finalize_library();
        System.exit(ok ? 0 : 1);
    }
}
