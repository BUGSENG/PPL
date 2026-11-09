/* Java MIP and partial-function native boundary regressions.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */

import parma_polyhedra_library.*;
import java.util.Iterator;

public class Native_Handle_test1 {
    static { System.loadLibrary("ppl_java"); }

    private static void check(boolean condition) {
        if (!condition) throw new AssertionError("native handle check failed");
    }
    private static void invalid(Runnable operation) {
        try { operation.run(); }
        catch (Invalid_Argument_Exception expected) { return; }
        throw new AssertionError("invalid native access was accepted");
    }
    private static Linear_Expression c(int n) {
        return new Linear_Expression_Coefficient(new Coefficient(n));
    }
    private static Linear_Expression x() {
        return new Linear_Expression_Variable(new Variable(0));
    }
    private static Constraint lower() {
        return new Constraint(x(),Relation_Symbol.GREATER_OR_EQUAL,c(0));
    }
    private static class Finalizable_MIP extends MIP_Problem {
        Finalizable_MIP() { super(1); }
        void finish() { super.finalize(); }
    }
    private static class Finalizable_Map extends Partial_Function {
        void finish() { super.finalize(); }
    }
    private static void released_mip(MIP_Problem p) {
        invalid(()->new MIP_Problem(p));
        invalid(()->p.max_space_dimension());
        invalid(()->p.space_dimension());
        invalid(()->p.integer_space_dimensions());
        invalid(()->p.objective_function());
        invalid(()->p.optimization_mode());
        invalid(()->p.constraints());
        invalid(()->p.get_control_parameter(Control_Parameter_Name.PRICING));
        invalid(()->p.set_control_parameter(Control_Parameter_Value.PRICING_TEXTBOOK));
        invalid(()->p.clear());
        invalid(()->p.add_space_dimensions_and_embed(1));
        invalid(()->p.add_to_integer_space_dimensions(new Variables_Set()));
        invalid(()->p.add_constraint(lower()));
        invalid(()->p.add_constraints(new Constraint_System()));
        invalid(()->p.set_objective_function(c(0)));
        invalid(()->p.set_optimization_mode(Optimization_Mode.MAXIMIZATION));
        invalid(()->p.is_satisfiable());
        invalid(()->p.solve());
        invalid(()->p.evaluate_objective_function(Generator.point(c(0),new Coefficient(1)),
                                                new Coefficient(0),new Coefficient(0)));
        invalid(()->p.feasible_point());
        invalid(()->p.optimizing_point());
        invalid(()->p.optimal_value(new Coefficient(0),new Coefficient(0)));
        invalid(()->p.OK());
        invalid(()->p.total_memory_in_bytes());
        invalid(()->p.toString());
        invalid(()->p.ascii_dump());
    }
    private static void released_map(Partial_Function p) {
        invalid(()->p.has_empty_codomain());
        invalid(()->p.max_in_codomain());
        invalid(()->p.maps(0));
        invalid(()->p.insert(0,0));
    }
    /** Checks repeated release, both cleanup orders and rejected access.
     * @verifies PPL-SPEC-001690 Checks repeated release, both cleanup orders and rejected access.
     * @verifies PPL-SPEC-001691 Checks repeated release, both cleanup orders and rejected access.
     */
    public static boolean test_release_and_finalization() {
        invalid(()->new MIP_Problem((MIP_Problem)null));
        invalid(()->new MIP_Problem(-1));
        for (int n=0;n<8;++n) {
            Finalizable_MIP mip=new Finalizable_MIP();
            Finalizable_Map map=new Finalizable_Map();
            if ((n&1)==0) { mip.free();map.free(); }
            else { mip.finish();map.finish(); }
            released_mip(mip);released_map(map);
            mip.free();mip.finish();mip.finish();mip.free();
            map.free();map.finish();map.finish();map.free();
            released_mip(mip);released_map(map);
        }
        return true;
    }
    /** Checks native invalid-index translation.
     * @verifies PPL-SPEC-001690 Checks native invalid-index translation.
     */
    public static boolean test_map_admission_and_values() {
        Partial_Function p=new Partial_Function();
        try {
            check(p.has_empty_codomain());
            check(p.maps(0)==-1);
            invalid(()->p.maps(-1));
            invalid(()->p.insert(-1,0));
            invalid(()->p.insert(0,-1));
            check(p.has_empty_codomain());
            p.insert(1000,4);p.insert(0,2);
            check(!p.has_empty_codomain() && p.max_in_codomain()==4);
            check(p.maps(1000)==4 && p.maps(0)==2 && p.maps(999)==-1);
        } finally { p.free(); }
        return true;
    }
    /** Checks independent owned copies after source mutation.
     * @verifies PPL-SPEC-001691 Checks independent owned copies after source mutation.
     */
    public static boolean test_mip_copy_and_results() {
        MIP_Problem p=new MIP_Problem(1);
        MIP_Problem copy=null;
        try {
            p.add_constraint(lower());
            p.add_constraint(new Constraint(x(),Relation_Symbol.LESS_OR_EQUAL,c(3)));
            Variables_Set integers=new Variables_Set();integers.add(new Variable(0));
            p.add_to_integer_space_dimensions(integers);
            p.set_objective_function(x());
            p.set_optimization_mode(Optimization_Mode.MAXIMIZATION);
            copy=new MIP_Problem(p);p.clear();
            check(p.space_dimension()==0 && copy.space_dimension()==1);
            check(copy.constraints().size()==2 && copy.integer_space_dimensions().size()==1);
            check(copy.objective_function().toString().equals(x().toString()));
            check(copy.optimization_mode()==Optimization_Mode.MAXIMIZATION && copy.OK());
            check(copy.solve()==MIP_Problem_Status.OPTIMIZED_MIP_PROBLEM);
            Coefficient num=new Coefficient(0),den=new Coefficient(0);
            copy.optimal_value(num,den);
            check(num.toString().equals("3") && den.toString().equals("1"));
            copy.evaluate_objective_function(Generator.point(x().times(new Coefficient(2)),
                                             new Coefficient(1)),num,den);
            check(num.toString().equals("2") && den.toString().equals("1"));
            check(copy.toString().length()>0 && copy.ascii_dump().length()>0);
        } finally { p.free();if (copy!=null) copy.free(); }
        return true;
    }
    // The conversion code calls Coefficient.toString(). Retain this immutable
    // fixture across expression/constraint/generator cloning.
    private static class Callback_Expression extends Linear_Expression_Coefficient {
        Callback_Expression(Runnable action) {
            super(new Coefficient(0));
            coeff=new Coefficient(0) {
                public String toString() { action.run();return super.toString(); }
            };
        }
        public Callback_Expression clone() { return this; }
    }
    /** Checks release during callbacks before native use.
     * @verifies PPL-SPEC-001690 Checks release during callbacks before native use.
     * @verifies PPL-SPEC-001691 Checks release during callbacks before native use.
     */
    public static boolean test_release_during_conversion() {
        for (int operation=0;operation<5;++operation) {
            final MIP_Problem p=new MIP_Problem(1);
            try {
                if (operation==0) {
                    Variables_Set variables=new Variables_Set() {
                        public Iterator<Variable> iterator() {
                            p.free();return super.iterator();
                        }
                    };
                    invalid(()->p.add_to_integer_space_dimensions(variables));
                } else if (operation==1) {
                    Constraint_System constraints=new Constraint_System() {
                        public Iterator<Constraint> iterator() {
                            p.free();return super.iterator();
                        }
                    };
                    invalid(()->p.add_constraints(constraints));
                } else {
                    Linear_Expression expression=new Callback_Expression(()->p.free());
                    if (operation==2) {
                        Constraint constraint=new Constraint(expression,
                            Relation_Symbol.GREATER_OR_EQUAL,c(0));
                        invalid(()->p.add_constraint(constraint));
                    } else if (operation==3) {
                        invalid(()->p.set_objective_function(expression));
                    } else {
                        Generator point=Generator.point(expression,new Coefficient(1));
                        invalid(()->p.evaluate_objective_function(point,
                            new Coefficient(0),new Coefficient(0)));
                    }
                }
                released_mip(p);
            } finally { p.free(); }
        }
        return true;
    }
    /** Checks callback exception identity and receiver validity.
     * @verifies PPL-SPEC-001690 Checks callback exception identity and receiver validity.
     */
    public static boolean test_preserve_callback_exception() {
        final RuntimeException sentinel=new RuntimeException("conversion sentinel");
        MIP_Problem p=new MIP_Problem(1);
        try {
            Constraint_System constraints=new Constraint_System() {
                public Iterator<Constraint> iterator() { throw sentinel; }
            };
            try {
                p.add_constraints(constraints);
                throw new AssertionError("callback exception was lost");
            } catch (RuntimeException caught) { check(caught==sentinel); }
            check(p.OK() && p.space_dimension()==1);
            Linear_Expression expression=new Callback_Expression(()->{p.free();throw sentinel;});
            try {
                p.set_objective_function(expression);
                throw new AssertionError("callback exception was replaced");
            } catch (RuntimeException caught) { check(caught==sentinel); }
            released_mip(p);
        } finally { p.free(); }
        return true;
    }
    private static java.math.BigInteger constant_value(Linear_Expression expression) {
        if (expression instanceof Linear_Expression_Coefficient)
            return ((Linear_Expression_Coefficient)expression).argument().getBigInteger();
        if (expression instanceof Linear_Expression_Sum) {
            Linear_Expression_Sum sum = (Linear_Expression_Sum)expression;
            return constant_value(sum.left_hand_side()).add(constant_value(sum.right_hand_side()));
        }
        throw new AssertionError("constant objective gained a variable or unexpected expression");
    }

    /** @verifies PPL-SPEC-001688 Checks signed native round trips, endpoints and large integers.
     * @verifies PPL-SPEC-001690 Checks checked coefficient-conversion overflow.
     */
    public static boolean test_coefficient_round_trips() {
        java.util.ArrayList<java.math.BigInteger> values = new java.util.ArrayList<>();
        for (long n : new long[] {0, 1, -1, 7, -7})
            values.add(java.math.BigInteger.valueOf(n));
        int bits = Coefficient.bits();
        if (bits == 0) {
            java.math.BigInteger large = java.math.BigInteger.ONE.shiftLeft(257).add(
                java.math.BigInteger.valueOf(17));
            values.add(large); values.add(large.negate());
        } else {
            java.math.BigInteger limit = java.math.BigInteger.ONE.shiftLeft(bits - 1);
            values.add(limit.negate()); values.add(limit.subtract(java.math.BigInteger.ONE));
        }
        for (java.math.BigInteger n : values) {
            Coefficient original = new Coefficient(n);
            check(new Coefficient(original).getBigInteger().equals(n));
            check(new Coefficient(n.toString()).toString().equals(n.toString()));
            MIP_Problem p = new MIP_Problem(0);
            try {
                p.set_objective_function(new Linear_Expression_Coefficient(original));
                Linear_Expression returned = p.objective_function();
                check(constant_value(returned).equals(n));
                check(p.OK());
            } finally { p.free(); }
        }
        if (bits != 0 && Boolean.getBoolean("ppl.checked_coefficients")) {
            final java.math.BigInteger limit = java.math.BigInteger.ONE.shiftLeft(bits - 1);
            for (java.math.BigInteger n : new java.math.BigInteger[] {
                    limit, limit.negate().subtract(java.math.BigInteger.ONE)}) {
                MIP_Problem p = new MIP_Problem(0);
                try {
                    try {
                        p.set_objective_function(new Linear_Expression_Coefficient(new Coefficient(n)));
                        throw new AssertionError("out-of-range coefficient accepted");
                    } catch (Overflow_Error_Exception expected) { }
                    check(p.OK());
                } finally { p.free(); }
            }
        }
        return true;
    }

    /** @verifies PPL-SPEC-001689 Checks two complete lifecycle periods after JNI loading. */
    private static void check_lifecycle_cycles() {
        for (int cycle = 0; cycle < 2; ++cycle) {
            Parma_Polyhedra_Library.initialize_library();
            MIP_Problem p = new MIP_Problem(0);
            try {
                p.set_objective_function(c(7));
                check(p.space_dimension() == 0 && p.OK());
                check(constant_value(p.objective_function()).intValueExact() == 7);
            } finally {
                p.free();
                Parma_Polyhedra_Library.finalize_library();
            }
        }
    }

    public static void main(String[] args) {
        Parma_Polyhedra_Library.initialize_library();
        boolean ok=Test_Executor.executeTests(Native_Handle_test1.class);
        Parma_Polyhedra_Library.finalize_library();
        if (!ok) System.exit(1);
        check_lifecycle_cycles();
    }
}
