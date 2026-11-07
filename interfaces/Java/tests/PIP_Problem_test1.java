/* Test PIP_Problem Java test class of the Parma Polyhedra Library Java
   interface.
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
import parma_polyhedra_library.IO;

public class PIP_Problem_test1 {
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

    private static class Finalizable_PIP_Problem extends PIP_Problem {
        Finalizable_PIP_Problem() {
            super(0);
        }

        void finalize_explicitly() {
            super.finalize();
        }
    }

    // This code tests the PIP_Problem methods.
    public static boolean test_problem_construction_and_embedding_preserve_parameter_dimensions() {
        Variable A = new Variable(0);
        Variable B = new Variable(1);
        Variable C = new Variable(2);
        Variable D = new Variable(3);
        Variables_Set var_set_D = new Variables_Set();
        var_set_D.add(D);
        Linear_Expression_Variable le_b = new Linear_Expression_Variable(B);
        Linear_Expression_Variable le_c = new Linear_Expression_Variable(C);
        Linear_Expression_Variable le_a = new Linear_Expression_Variable(A);
        Linear_Expression_Variable le_d = new Linear_Expression_Variable(D);
        Coefficient coeff_1 = new Coefficient(1);
        Coefficient coeff_3 = new Coefficient(3);
        Coefficient coeff_5 = new Coefficient(5);
        Linear_Expression le_1 = new Linear_Expression_Coefficient(coeff_1);
        Linear_Expression le_3 = new Linear_Expression_Coefficient(coeff_3);
        Linear_Expression le_5 = new Linear_Expression_Coefficient(coeff_5);

        // Constraint declarations.
        Constraint c_a_geq_1
          = new Constraint(le_a, Relation_Symbol.GREATER_OR_EQUAL, le_1);
        Constraint c_a_leq_5
          = new Constraint(le_a, Relation_Symbol.LESS_OR_EQUAL, le_5);
        Constraint c_b_geq_3
          = new Constraint(le_b, Relation_Symbol.GREATER_OR_EQUAL, le_3);
        Constraint c_d_leq_1
          = new Constraint(le_d, Relation_Symbol.LESS_OR_EQUAL, le_1);
        Constraint constraint1 = c_a_geq_1;
        Constraint constraint2 = c_b_geq_3;
        Constraint_System constraints1 = new Constraint_System();
        constraints1.add(constraint1);
        C_Polyhedron ph1 = new C_Polyhedron(3, Degenerate_Element.UNIVERSE);
        ph1.add_constraints(constraints1);
        C_Polyhedron ph2 = new C_Polyhedron(4, Degenerate_Element.UNIVERSE);
        ph2.add_constraints(constraints1);
        ph2.add_constraint(constraint2);

        PIP_Problem pip1 = new PIP_Problem(3);
        pip1.add_constraints(constraints1);
        Constraint pip1_c1 = pip1.constraint_at_index(0);
        long pip1_dim = pip1.space_dimension();

        PIP_Problem pip2 = new PIP_Problem(pip1_dim);
        pip2.add_constraints(constraints1);

        boolean ok = (pip2.space_dimension() == 3);
        if (!ok)
          return false;

        PIP_Problem pip3 = new PIP_Problem(3);
        pip3.add_constraints(constraints1);
        pip3.add_space_dimensions_and_embed(0, 1);
        pip3.add_constraint(constraint2);
        ok = ok && (pip3.space_dimension() == 4);

        Constraint constraint4 = c_d_leq_1;
        Constraint_System constraints4 = new Constraint_System();
        constraints4.add(constraint1);
        constraints4.add(constraint4);
        PIP_Problem pip4 = new PIP_Problem(4, constraints4, var_set_D);
        ok = ok
             && (pip4.space_dimension() == 4)
             && (pip4.number_of_parameter_space_dimensions() == 1);

        return ok;
    }

    // This code tests more PIP_Problem methods.
    public static boolean test_parameterized_solving_and_heuristic_controls_preserve_validity() {
        Variable A = new Variable(0);
        Variable B = new Variable(1);
        Linear_Expression_Variable le_a = new Linear_Expression_Variable(A);
        Coefficient coeff_0 = new Coefficient(0);
        Coefficient coeff_1 = new Coefficient(1);
        Coefficient coeff_5 = new Coefficient(5);
        Coefficient coeff_8 = new Coefficient(8);
        Linear_Expression le_1 = new Linear_Expression_Coefficient(coeff_1);
        Linear_Expression le_5 = new Linear_Expression_Coefficient(coeff_5);
        Linear_Expression le_8 = new Linear_Expression_Coefficient(coeff_8);

        // Constraint declarations.
        Constraint c_a_geq_1
          = new Constraint(le_a, Relation_Symbol.GREATER_OR_EQUAL, le_1);
        Constraint c_a_leq_5
          = new Constraint(le_a, Relation_Symbol.LESS_OR_EQUAL, le_5);
        Constraint c_a_eq_8
          = new Constraint(le_a, Relation_Symbol.EQUAL, le_8);
        Constraint constraint1 = c_a_geq_1;
        Constraint_System constraints1 = new Constraint_System();
        constraints1.add(constraint1);

        Variables_Set var_set_B = new Variables_Set();
        var_set_B.add(B);

        PIP_Problem pip1 = new PIP_Problem(2);
        pip1.add_constraints(constraints1);
         long pip1_dim = pip1.space_dimension();
        pip1.add_to_parameter_space_dimensions(var_set_B);
        Variables_Set var_set1 = pip1.parameter_space_dimensions();
        boolean ok = (var_set1.contains(B));
        if (!ok)
          return false;
        ok = pip1.is_satisfiable();
        if (!ok)
          return false;

        PIP_Problem_Status pip1_status;
        pip1_status = pip1.solve();
        ok = ok && (pip1_status == PIP_Problem_Status.OPTIMIZED_PIP_PROBLEM);

        PIP_Problem_Status pip2_status;
        pip1.add_constraint(c_a_leq_5);
        pip2_status = pip1.solve();
        ok = ok && (pip2_status == PIP_Problem_Status.OPTIMIZED_PIP_PROBLEM);
        if (!ok)
          return false;

        PPL_Test.println_if_noisy("Testing toString() and wrap_string(): ");
        PPL_Test.println_if_noisy(IO.wrap_string(pip1.toString(), 4, 64, 60));
        PPL_Test.println_if_noisy();

        PPL_Test.print_if_noisy("Testing max_space_dimension(): ");
        long max_space_dim = pip1.max_space_dimension();
        PPL_Test.println_if_noisy(max_space_dim);

        PIP_Problem_Control_Parameter_Value cp_value1
          = pip1.get_pip_problem_control_parameter
              (PIP_Problem_Control_Parameter_Name.CUTTING_STRATEGY);
        pip1.set_pip_problem_control_parameter(
          PIP_Problem_Control_Parameter_Value.CUTTING_STRATEGY_FIRST);
        PIP_Problem_Control_Parameter_Value cp_value2
          = pip1.get_pip_problem_control_parameter
              (PIP_Problem_Control_Parameter_Name.CUTTING_STRATEGY);
        ok = ok
          && (cp_value2
                == PIP_Problem_Control_Parameter_Value.CUTTING_STRATEGY_FIRST);
        if (!ok)
          return false;

        pip1.set_pip_problem_control_parameter(
          PIP_Problem_Control_Parameter_Value.PIVOT_ROW_STRATEGY_MAX_COLUMN);
        PIP_Problem_Control_Parameter_Value cp_value3
          = pip1.get_pip_problem_control_parameter
              (PIP_Problem_Control_Parameter_Name.PIVOT_ROW_STRATEGY);
        ok = ok
          && (cp_value3
                == PIP_Problem_Control_Parameter_Value
                    .PIVOT_ROW_STRATEGY_MAX_COLUMN);

        pip1.set_pip_problem_control_parameter(
          PIP_Problem_Control_Parameter_Value.CUTTING_STRATEGY_ALL);
        PIP_Problem_Control_Parameter_Value cp_value4
          = pip1.get_pip_problem_control_parameter
              (PIP_Problem_Control_Parameter_Name.CUTTING_STRATEGY);
        ok = ok
          && (cp_value4
                == PIP_Problem_Control_Parameter_Value.CUTTING_STRATEGY_ALL);

        return ok && pip1.OK();
    }


    // This code tests PIP_Tree and its methods.
    public static boolean test_unconditional_solution_nodes_have_no_artificial_parameters() {
        Variable A = new Variable(0);
        Variable B = new Variable(1);
        Variable C = new Variable(2);
        Variable D = new Variable(3);
        Variables_Set var_set_D = new Variables_Set();
        var_set_D.add(D);
        Linear_Expression_Variable le_b = new Linear_Expression_Variable(B);
        Linear_Expression_Variable le_c = new Linear_Expression_Variable(C);
        Linear_Expression_Variable le_a = new Linear_Expression_Variable(A);
        Linear_Expression_Variable le_d = new Linear_Expression_Variable(D);
        Coefficient coeff_0 = new Coefficient(0);
        Coefficient coeff_1 = new Coefficient(1);
        Coefficient coeff_3 = new Coefficient(3);
        Coefficient coeff_5 = new Coefficient(5);
        Coefficient coeff_8 = new Coefficient(8);
        Linear_Expression le_1 = new Linear_Expression_Coefficient(coeff_1);
        Linear_Expression le_3 = new Linear_Expression_Coefficient(coeff_3);
        Linear_Expression le_5 = new Linear_Expression_Coefficient(coeff_5);
        Linear_Expression le_8 = new Linear_Expression_Coefficient(coeff_8);

        // Constraint declarations.
        Constraint c_a_geq_1
          = new Constraint(le_a, Relation_Symbol.GREATER_OR_EQUAL, le_1);
        Constraint c_a_leq_5
          = new Constraint(le_a, Relation_Symbol.LESS_OR_EQUAL, le_5);
        Constraint c_a_eq_8
          = new Constraint(le_a, Relation_Symbol.EQUAL, le_8);
        Constraint c_d_leq_1
          = new Constraint(le_d, Relation_Symbol.LESS_OR_EQUAL, le_1);
        Constraint constraint1 = c_a_geq_1;
        Constraint_System constraints1 = new Constraint_System();
        constraints1.add(constraint1);

        Variables_Set var_set_B = new Variables_Set();
        var_set_B.add(B);

        PIP_Problem pip1 = new PIP_Problem(2);
        pip1.add_constraints(constraints1);
        long pip1_dim = pip1.space_dimension();
        pip1.add_to_parameter_space_dimensions(var_set_B);
        Variables_Set var_set1 = pip1.parameter_space_dimensions();
        boolean ok = pip1.is_satisfiable();
        if (!ok)
          return false;
        PIP_Tree_Node ptree1 = pip1.solution();
        long num_of_arts1 = ptree1.number_of_artificials();
        Artificial_Parameter_Sequence arts1 = ptree1.artificials();
        ok = ptree1.OK() && num_of_arts1 == 0 && arts1.size() == 0;
        if (!ok)
          return false;
        PIP_Solution_Node psol1 = ptree1.as_solution();
        PIP_Decision_Node pdec1 = ptree1.as_decision();
        if (psol1 == null || pdec1 != null)
            return false;
        Constraint_System ptree1_constraints = ptree1.constraints();
        C_Polyhedron pip1_ph = new C_Polyhedron(pip1_dim,
                                                Degenerate_Element.UNIVERSE);
        C_Polyhedron ph1 = new C_Polyhedron(pip1_dim,
                                            Degenerate_Element.UNIVERSE);
        ph1.add_constraint(constraint1);
        pip1_ph.add_constraints(ptree1_constraints);
        ok = ok && !pip1_ph.equals(ph1);
        if (!ok)
          return false;

        PPL_Test.println_if_noisy("Testing toString() and wrap_string(): ");
        PPL_Test.println_if_noisy(IO.wrap_string(ptree1.toString(), 4, 64, 60));
        PPL_Test.println_if_noisy();

        Constraint constraint2 = c_d_leq_1;
        Constraint_System constraints2 = new Constraint_System();
        constraints2.add(constraint1);
        constraints2.add(constraint2);
        PIP_Problem pip2 = new PIP_Problem(4, constraints2, var_set_D);
        PIP_Tree_Node ptree2 = pip2.solution();
        long num_of_arts2 = ptree2.number_of_artificials();
        ok = (ptree2.OK() && (num_of_arts2 == 0));
        if (!ok)
          return false;
        PIP_Solution_Node psol2 = ptree2.as_solution();
        PIP_Decision_Node pdec2 = ptree2.as_decision();
        Artificial_Parameter_Sequence arts2 = ptree2.artificials();
        if (psol2 == null || pdec2 != null)
            return false;
        ok = arts2.isEmpty();
        if (!ok)
          return false;

        PPL_Test.println_if_noisy("Testing toString() and wrap_string(): ");
        PPL_Test.println_if_noisy(IO.wrap_string(ptree2.toString(), 4, 64, 60));
        PPL_Test.println_if_noisy();

        return true;
   }

    private static Linear_Expression constant(int value) {
        return new Linear_Expression_Coefficient(new Coefficient(value));
    }

    private static boolean same_expression(Linear_Expression actual,
                                            Linear_Expression expected) {
        return actual.subtract(expected).is_zero();
    }

    private static boolean single_lower_bound(Constraint_System constraints,
                                               Linear_Expression lhs,
                                               Linear_Expression rhs) {
        if (constraints.size() != 1) return false;
        Constraint actual = constraints.get(0);
        return actual.kind() == Relation_Symbol.GREATER_OR_EQUAL
            && same_expression(actual.left_hand_side().subtract(
                                   actual.right_hand_side()),
                               lhs.subtract(rhs));
    }

    // The narrow fixture preserves the two decisions and floor parameter of
    // solution_tree_matches_piecewise_lexicographic_oracle, with representable
    // intermediates for both checked and unchecked 8-bit coefficients.
    public static boolean test_piecewise_solution_tree_exposes_decisions_and_artificial_parameters() {
        boolean narrow = Coefficient.bits() == 8;
        Variable I = new Variable(0);
        Variable J = new Variable(1);
        Variable N = new Variable(2);
        Variable M = new Variable(3);
        Linear_Expression i = new Linear_Expression_Variable(I);
        Linear_Expression j = new Linear_Expression_Variable(J);
        Linear_Expression n = new Linear_Expression_Variable(N);
        Linear_Expression m = new Linear_Expression_Variable(M);
        Linear_Expression artificial =
            new Linear_Expression_Variable(new Variable(4));
        int bound = narrow ? 6 : 8;
        int j_coefficient = narrow ? 1 : 3;
        Variables_Set params = new Variables_Set();
        params.add(N);
        params.add(M);
        Constraint_System constraints = new Constraint_System();
        constraints.add(new Constraint(
            i.times(new Coefficient(2)).sum(j.times(new Coefficient(j_coefficient))),
            Relation_Symbol.GREATER_OR_EQUAL, constant(bound)));
        constraints.add(new Constraint(
            i.times(new Coefficient(narrow ? 1 : 4)).subtract(j),
            Relation_Symbol.GREATER_OR_EQUAL, constant(narrow ? 0 : 4)));
        constraints.add(new Constraint(n, Relation_Symbol.GREATER_OR_EQUAL, i));
        constraints.add(new Constraint(m, Relation_Symbol.GREATER_OR_EQUAL, j));
        PIP_Problem pip = new PIP_Problem(4, constraints, params);
        try {
            if (pip.solve() != PIP_Problem_Status.OPTIMIZED_PIP_PROBLEM)
                return false;
            PIP_Tree_Node solution = pip.solution();
            if (solution == null || !solution.OK()) return false;
            PIP_Decision_Node root = solution.as_decision();
            if (root == null || !root.OK()
                || root.number_of_artificials() != 0
                || !root.artificials().isEmpty()
                || !single_lower_bound(root.constraints(), n, constant(2))
                || root.child_node(false) != null)
                return false;
            PIP_Tree_Node true_branch = root.child_node(true);
            if (true_branch == null) return false;
            PIP_Decision_Node child = true_branch.as_decision();
            if (child == null || !child.OK()
                || child.number_of_artificials() != 0
                || !child.artificials().isEmpty()
                || !single_lower_bound(child.constraints(), m, constant(2))
                || child.child_node(true) == null
                || child.child_node(false) == null)
                return false;
            PIP_Solution_Node upper = child.child_node(true).as_solution();
            if (upper == null || !upper.OK()
                || upper.number_of_artificials() != 0
                || !upper.artificials().isEmpty()
                || !upper.constraints().isEmpty()
                || !same_expression(upper.parametric_values(I), constant(2))
                || !same_expression(upper.parametric_values(J), constant(2)))
                return false;
            PIP_Solution_Node lower = child.child_node(false).as_solution();
            if (lower == null || !lower.OK()
                || lower.number_of_artificials() != 1
                || lower.artificials().size() != 1)
                return false;
            Artificial_Parameter parameter = lower.artificials().get(0);
            if (!same_expression(parameter.linear_expression(), m)
                || !parameter.denominator().getBigInteger().equals(
                    java.math.BigInteger.valueOf(2))
                || !single_lower_bound(lower.constraints(),
                    n.times(new Coefficient(2)).sum(
                        m.times(new Coefficient(j_coefficient))), constant(bound)))
                return false;
            Linear_Expression expected_i = narrow
                ? constant(3).subtract(artificial)
                : constant(4).subtract(m).subtract(artificial);
            Linear_Expression expected_j = narrow
                ? artificial.times(new Coefficient(2)) : m;
            return same_expression(lower.parametric_values(I), expected_i)
                && same_expression(lower.parametric_values(J), expected_j)
                && pip.OK();
        } finally {
            pip.free();
        }
    }

    public static boolean test_large_parametric_value_identifier_is_rejected_without_truncation() {
        PIP_Problem pip = new PIP_Problem(1);
        try {
            PIP_Solution_Node solution = pip.solution().as_solution();
            // Truncating this identifier to 32 bits would select variable 0.
            try {
                solution.parametric_values(new Variable(0x100000000L));
                return false;
            }
            catch (Invalid_Argument_Exception e) {
                return true;
            }
        }
        finally {
            pip.free();
        }
    }

    public static boolean test_explicit_finalization_after_free_resolves_the_native_finalizer() {
        Finalizable_PIP_Problem pip = new Finalizable_PIP_Problem();
        boolean ok;
        try {
            ok = (pip.space_dimension() == 0);
        }
        finally {
            pip.free();
        }
        // Resolve the native finalizer synchronously after free() nulls its
        // pointer. This checks linkage without relying on garbage collection.
        pip.finalize_explicitly();
        return ok;
    }

    public static void main(String[] args) {
        Parma_Polyhedra_Library.initialize_library();
        boolean test_result_ok =
            Test_Executor.executeTests(PIP_Problem_test1.class);
        Parma_Polyhedra_Library.finalize_library();
        if (!test_result_ok)
            System.exit(1);
        System.exit(0);
    }
}
