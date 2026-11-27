/* Test Java callbacks used to convert linear expressions.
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

public class Linear_Expression_test1 {
    static {
        System.loadLibrary("ppl_java");
    }

    private static Linear_Expression constant(Coefficient value) {
        return new Linear_Expression_Coefficient(value);
    }

    private static Linear_Expression constant(int value) {
        return constant(new Coefficient(value));
    }

    private static boolean same_expression(Linear_Expression actual,
                                            Linear_Expression expected) {
        return actual.subtract(expected).is_zero();
    }

    private static Variable innermost_variable(Linear_Expression expression,
                                                int layers) {
        for (int i = 0; i < layers; ++i) {
            Linear_Expression_Difference difference
                = (Linear_Expression_Difference) expression;
            Linear_Expression_Times product
                = (Linear_Expression_Times) difference.left_hand_side();
            Linear_Expression_Unary_Minus negation
                = (Linear_Expression_Unary_Minus) product.linear_expression();
            Linear_Expression_Sum sum
                = (Linear_Expression_Sum) negation.argument();
            expression = sum.left_hand_side();
        }
        return ((Linear_Expression_Variable) expression).argument();
    }

    /** @verifies PPL-SPEC-001728 Checks nested operand ownership and native conversion. */
    public static boolean test_nested_expression_copies_have_independent_subtrees() {
        Linear_Expression x = new Linear_Expression_Variable(new Variable(0));
        Linear_Expression expression = x;
        final int layers = 48;
        for (int i = 0; i < layers; ++i) {
            // Preserve x with small intermediates for checked coefficients.
            expression = expression.sum(constant(2)).unary_minus()
                .times(new Coefficient(-1)).subtract(constant(2));
        }
        Linear_Expression_Sum original
            = new Linear_Expression_Sum(expression, expression);
        Linear_Expression_Sum copied = original.clone();
        Variable left = innermost_variable(original.left_hand_side(), layers);
        Variable right = innermost_variable(original.right_hand_side(), layers);
        Variable copied_left = innermost_variable(copied.left_hand_side(), layers);
        Variable copied_right = innermost_variable(copied.right_hand_side(), layers);
        return left != right && left != copied_left && right != copied_right
            && copied_left != copied_right
            && same_expression(expression, x)
            && same_expression(copied, x.times(new Coefficient(2)));
    }

    private static class Clone_Probe extends Linear_Expression_Coefficient {
        private final StringBuilder visits;
        private final char label;

        Clone_Probe(StringBuilder visits, char label, Coefficient coefficient) {
            super(coefficient);
            this.visits = visits;
            this.label = label;
        }

        public Clone_Probe clone() {
            visits.append(label);
            return new Clone_Probe(visits, label, argument());
        }
    }

    /** @verifies PPL-SPEC-001728 Checks subclass clone dispatch during operand copying. */
    public static boolean test_builtin_copies_dispatch_subclass_clones_in_order() {
        StringBuilder visits = new StringBuilder();
        Linear_Expression_Sum source = new Linear_Expression_Sum(
            new Clone_Probe(visits, 'L', new Coefficient(2)),
            new Clone_Probe(visits, 'R', new Coefficient(3)));
        visits.setLength(0);
        Linear_Expression_Unary_Minus negation
            = new Linear_Expression_Unary_Minus(source);
        Linear_Expression_Sum copied = (Linear_Expression_Sum) negation.argument();
        return visits.toString().equals("LR")
            && copied.left_hand_side() instanceof Clone_Probe
            && copied.right_hand_side() instanceof Clone_Probe
            && copied.left_hand_side() != source.left_hand_side()
            && copied.right_hand_side() != source.right_hand_side();
    }

    public static boolean test_pip_constant_and_affine_values_preserve_constants() {
        Linear_Expression x = new Linear_Expression_Variable(new Variable(0));
        Linear_Expression p = new Linear_Expression_Variable(new Variable(1));
        Variables_Set parameters = new Variables_Set();
        parameters.add(new Variable(1));
        for (int offset : new int[] {-3, 0, 4}) {
            Constraint_System constraints = new Constraint_System();
            constraints.add(new Constraint(x, Relation_Symbol.GREATER_OR_EQUAL,
                p.sum(constant(offset))));
            constraints.add(new Constraint(p, Relation_Symbol.GREATER_OR_EQUAL,
                constant(3)));
            PIP_Problem problem = new PIP_Problem(2, constraints, parameters);
            try {
                PIP_Solution_Node solution = problem.solution().as_solution();
                if (solution == null || !same_expression(
                    solution.parametric_values(new Variable(0)),
                    p.sum(constant(offset))))
                    return false;
            } finally {
                problem.free();
            }
        }
        Coefficient[] values = Coefficient.bits() == 0
            ? new Coefficient[] {new Coefficient(0), new Coefficient(1),
                new Coefficient(7), new Coefficient(
                    java.math.BigInteger.ONE.shiftLeft(130).add(
                        java.math.BigInteger.ONE))}
            : new Coefficient[] {new Coefficient(0), new Coefficient(1),
                new Coefficient(7)};
        for (Coefficient value : values) {
            Constraint_System constraints = new Constraint_System();
            constraints.add(new Constraint(x, Relation_Symbol.GREATER_OR_EQUAL,
                constant(value)));
            PIP_Problem problem = new PIP_Problem(1, constraints,
                new Variables_Set());
            try {
                PIP_Solution_Node solution = problem.solution().as_solution();
                PIP_Solution_Node optimized =
                    problem.optimizing_solution().as_solution();
                if (solution == null || optimized == null
                    || !same_expression(solution.parametric_values(new Variable(0)),
                                        constant(value))
                    || !same_expression(optimized.parametric_values(new Variable(0)),
                                        constant(value)))
                    return false;
            } finally {
                problem.free();
            }
        }
        return true;
    }

    public static boolean test_pip_artificial_numerators_preserve_constants() {
        Linear_Expression x = new Linear_Expression_Variable(new Variable(0));
        Linear_Expression p = new Linear_Expression_Variable(new Variable(1));
        Constraint_System constraints = new Constraint_System();
        constraints.add(new Constraint(x.times(new Coefficient(2)),
            Relation_Symbol.GREATER_OR_EQUAL, p.sum(constant(1))));
        Variables_Set parameters = new Variables_Set();
        parameters.add(new Variable(1));
        PIP_Problem problem = new PIP_Problem(2, constraints, parameters);
        try {
            PIP_Solution_Node solution = problem.solution().as_solution();
            if (solution == null || solution.number_of_artificials() != 1
                || solution.artificials().size() != 1)
                return false;
            Artificial_Parameter artificial = solution.artificials().get(0);
            return same_expression(artificial.linear_expression(), p.sum(constant(1)))
                && artificial.denominator().getBigInteger().equals(
                    java.math.BigInteger.valueOf(2))
                && same_expression(solution.parametric_values(new Variable(0)),
                    p.sum(constant(1)).subtract(new Linear_Expression_Variable(
                        new Variable(2))))
                && problem.OK();
        } finally {
            problem.free();
        }
    }

    // Preserve the supplied argument across Constraint's Java-side clone.
    // Its id() callback must be reached while converting the expression in JNI.
    private static class Callback_Expression extends Linear_Expression_Variable {
        Callback_Expression(Variable variable) {
            super(new Variable(0));
            arg = variable;
        }

        public Callback_Expression clone() {
            return new Callback_Expression(arg);
        }
    }

    private static Constraint lower_bound(Linear_Expression expression) {
        return new Constraint(expression, Relation_Symbol.GREATER_OR_EQUAL,
            new Linear_Expression_Coefficient(new Coefficient(0)));
    }

    public static boolean test_variable_expression_conversion_adds_a_constraint() {
        MIP_Problem mip = new MIP_Problem(1);
        try {
            Linear_Expression expression
                = new Linear_Expression_Variable(new Variable(0));
            mip.add_constraint(lower_bound(expression));
            return !expression.is_zero() && mip.constraints().size() == 1;
        }
        finally {
            mip.free();
        }
    }

    public static boolean test_expression_callback_failure_preserves_the_exception_and_problem() {
        final RuntimeException failure = new RuntimeException("Variable callback");
        Variable variable = new Variable(0) {
            public long id() {
                throw failure;
            }
        };
        Constraint constraint = new Constraint(new Callback_Expression(variable),
            Relation_Symbol.GREATER_OR_EQUAL,
            new Linear_Expression_Variable(new Variable(1)));
        MIP_Problem mip = new MIP_Problem(2);
        try {
            try {
                mip.add_constraint(constraint);
                return false;
            }
            catch (RuntimeException e) {
                // The native operation must neither replace the exception nor
                // modify the problem after the failed argument conversion.
                return e == failure && mip.constraints().isEmpty();
            }
        }
        finally {
            mip.free();
        }
    }

    /** @verifies PPL-SPEC-001728 Checks recovery after a partially visited expression.
     * @verifies PPL-SPEC-001690 Checks propagation of the original Java exception. */
    public static boolean test_nested_expression_callback_failure_allows_later_conversion() {
        final RuntimeException failure = new RuntimeException("Nested variable callback");
        Variable variable = new Variable(0) {
            public long id() {
                throw failure;
            }
        };
        Linear_Expression expression = new Callback_Expression(variable)
            .subtract(constant(1)).sum(constant(2).times(new Coefficient(3)));
        try {
            expression.is_zero();
            return false;
        }
        catch (RuntimeException e) {
            return e == failure
                && same_expression(constant(4).sum(constant(2)), constant(6));
        }
    }

    public static boolean test_negative_callback_variable_identifier_is_rejected() {
        Variable variable = new Variable(0) {
            public long id() {
                return -1;
            }
        };
        Linear_Expression expression = new Callback_Expression(variable);
        try {
            expression.is_zero();
            return false;
        }
        catch (Invalid_Argument_Exception e) {
            return true;
        }
    }

    private static Object[] printable_objects(Linear_Expression expression) {
        Constraint constraint = lower_bound(expression);
        Generator generator = Generator.line(expression);
        Grid_Generator grid_generator = Grid_Generator.grid_line(expression);
        Congruence congruence = new Congruence(expression,
            new Linear_Expression_Coefficient(new Coefficient(0)),
            new Coefficient(2));
        Artificial_Parameter parameter
            = new Artificial_Parameter(expression, new Coefficient(2));
        Constraint_System constraints = new Constraint_System();
        constraints.add(constraint);
        Generator_System generators = new Generator_System();
        generators.add(generator);
        Grid_Generator_System grid_generators = new Grid_Generator_System();
        grid_generators.add(grid_generator);
        Congruence_System congruences = new Congruence_System();
        congruences.add(congruence);
        return new Object[] { expression, constraint, generator, grid_generator,
            congruence, parameter, constraints, generators, grid_generators,
            congruences };
    }

    public static boolean test_printable_expression_wrappers_have_nonempty_string_representations() {
        Linear_Expression expression = new Callback_Expression(new Variable(0));
        for (Object object : printable_objects(expression)) {
            PPL_Test.println_if_noisy("Normal toString: "
                                      + object.getClass().getSimpleName());
            String output = object.toString();
            if (output == null || output.isEmpty())
                return false;
        }
        return true;
    }

    public static boolean test_printing_propagates_the_original_callback_exception() {
        final RuntimeException failure = new RuntimeException("Printing callback");
        Variable variable = new Variable(0) {
            public long id() {
                throw failure;
            }
        };
        Linear_Expression expression = new Callback_Expression(variable);
        for (Object object : printable_objects(expression)) {
            PPL_Test.println_if_noisy("Throwing toString: "
                                      + object.getClass().getSimpleName());
            try {
                object.toString();
                return false;
            }
            catch (RuntimeException e) {
                if (e != failure)
                    return false;
            }
        }
        return true;
    }

    public static boolean test_constraint_iterator_failures_leave_the_problem_unchanged() {
        final Constraint constraint = lower_bound(
            new Linear_Expression_Variable(new Variable(0)));
        // Fail in the initial hasNext(), next(), or the later hasNext(),
        // after one constraint has already been converted successfully.
        for (int stage = 0; stage != 3; ++stage) {
            final int failure_stage = stage;
            final int[] callbacks = { 0 };
            final RuntimeException failure
                = new RuntimeException("Iterator callback " + stage);
            Constraint_System constraints = new Constraint_System() {
                public java.util.Iterator<Constraint> iterator() {
                    return new java.util.Iterator<Constraint>() {
                        private boolean delivered = false;

                        public boolean hasNext() {
                            ++callbacks[0];
                            if (failure_stage == 0
                                || (failure_stage == 2 && delivered))
                                throw failure;
                            return !delivered;
                        }

                        public Constraint next() {
                            ++callbacks[0];
                            if (failure_stage == 1)
                                throw failure;
                            delivered = true;
                            return constraint;
                        }

                        public void remove() {
                            throw new UnsupportedOperationException();
                        }
                    };
                }
            };
            MIP_Problem mip = new MIP_Problem(1);
            try {
                try {
                    mip.add_constraints(constraints);
                    return false;
                }
                catch (RuntimeException e) {
                    if (e != failure || callbacks[0] != stage + 1
                        || !mip.constraints().isEmpty())
                        return false;
                }
            }
            finally {
                mip.free();
            }
        }
        return true;
    }

    public static void main(String[] args) {
        Parma_Polyhedra_Library.initialize_library();
        boolean ok = Test_Executor.executeTests(Linear_Expression_test1.class);
        Parma_Polyhedra_Library.finalize_library();
        System.exit(ok ? 0 : 1);
    }
}
