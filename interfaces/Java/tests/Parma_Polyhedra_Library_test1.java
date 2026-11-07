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

public class Parma_Polyhedra_Library_test1 {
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

    // This code tests the Parma_Polyhedra_Library methods.
    public static boolean test_display_library_metadata_and_restore_rounding() {

    PPL_Test.print_if_noisy("Version Major: ");
    PPL_Test.println_if_noisy(Parma_Polyhedra_Library.version_major());
    PPL_Test.print_if_noisy("Version Minor: ");
    PPL_Test.println_if_noisy(Parma_Polyhedra_Library.version_minor());
    PPL_Test.print_if_noisy("Version Revision: ");
    PPL_Test.println_if_noisy(Parma_Polyhedra_Library.version_revision());
    PPL_Test.print_if_noisy("Version Beta: ");
    PPL_Test.println_if_noisy(Parma_Polyhedra_Library.version_beta());
    PPL_Test.print_if_noisy("Version: ");
    PPL_Test.println_if_noisy(Parma_Polyhedra_Library.version());
    PPL_Test.print_if_vnoisy("Banner: ");
    PPL_Test.println_if_vnoisy(Parma_Polyhedra_Library.banner());
    Parma_Polyhedra_Library.set_rounding_for_PPL();
    Parma_Polyhedra_Library.restore_pre_PPL_rounding();
    PPL_Test.print_if_noisy("Irrational precision: ");
    PPL_Test.println_if_noisy(Parma_Polyhedra_Library.irrational_precision());

    return true;
    }


    public static boolean test_strict_mixed_integer_feasibility() {
        Linear_Expression x = new Linear_Expression_Variable(new Variable(0));
        Linear_Expression zero = new Linear_Expression_Coefficient(new Coefficient(0));
        Linear_Expression one = new Linear_Expression_Coefficient(new Coefficient(1));
        Constraint_System rows = new Constraint_System();
        rows.add(new Constraint(x, Relation_Symbol.GREATER_THAN, zero));
        rows.add(new Constraint(x, Relation_Symbol.LESS_THAN, one));
        Variables_Set integers = new Variables_Set(); integers.add(new Variable(1));
        if (!Parma_Polyhedra_Library.is_mixed_integer_satisfiable(2, rows, integers)) return false;
        integers.add(new Variable(0));
        if (Parma_Polyhedra_Library.is_mixed_integer_satisfiable(2, rows, integers)) return false;
        if (rows.size()!=2 || integers.size()!=2) return false;
        if (!Parma_Polyhedra_Library.is_mixed_integer_satisfiable(2, new Constraint_System(), integers)) return false;
        if (!Parma_Polyhedra_Library.is_mixed_integer_satisfiable(0, new Constraint_System(), new Variables_Set())) return false;
        try {
            Parma_Polyhedra_Library.is_mixed_integer_satisfiable(1, rows, integers);
            return false;
        } catch (Invalid_Argument_Exception expected) { }
        try {
            Parma_Polyhedra_Library.is_mixed_integer_satisfiable(-1, rows, integers);
            return false;
        } catch (Invalid_Argument_Exception expected) { }
        return true;
    }

    public static boolean test_java_dimension_limits_match_admission() {
        MIP_Problem mip = new MIP_Problem(0);
        PIP_Problem pip = new PIP_Problem(0);
        try {
            long mipLimit = mip.max_space_dimension();
            long pipLimit = pip.max_space_dimension();
            if (mipLimit < 3 || pipLimit < 3) return false;
            mip.add_space_dimensions_and_embed(3);
            pip.add_space_dimensions_and_embed(3, 0);
            if (mip.space_dimension() != 3 || pip.space_dimension() != 3
                || mip.max_space_dimension() != mipLimit
                || pip.max_space_dimension() != pipLimit)
                return false;

            for (long invalid : new long[] {-1, Long.MIN_VALUE}) {
                try {
                    MIP_Problem rejected = new MIP_Problem(invalid);
                    rejected.free();
                    return false;
                } catch (Invalid_Argument_Exception expected) { }
                try {
                    PIP_Problem rejected = new PIP_Problem(invalid);
                    rejected.free();
                    return false;
                } catch (Invalid_Argument_Exception expected) { }
            }
            // Above-limit metadata must be rejected without large allocations.
            if (mipLimit < Long.MAX_VALUE) {
                try {
                    MIP_Problem rejected = new MIP_Problem(mipLimit + 1);
                    rejected.free();
                    return false;
                } catch (Length_Error_Exception expected) { }
            }
            if (pipLimit < Long.MAX_VALUE) {
                try {
                    PIP_Problem rejected = new PIP_Problem(pipLimit + 1);
                    rejected.free();
                    return false;
                } catch (Length_Error_Exception expected) { }
            }
            return mip.OK() && pip.OK();
        } finally {
            pip.free();
            mip.free();
        }
    }

    public static boolean test_dimension_growth_rejects_overflow_before_mutation() {
        MIP_Problem mip = new MIP_Problem(0);
        PIP_Problem pip = new PIP_Problem(0);
        try {
            // These empty problems store only dimension metadata here.
            long mipLimit = mip.max_space_dimension();
            long pipLimit = pip.max_space_dimension();
            mip.add_space_dimensions_and_embed(mipLimit);
            pip.add_space_dimensions_and_embed(pipLimit, 0);
            if (mip.space_dimension() != mipLimit
                || pip.space_dimension() != pipLimit)
                return false;
            try {
                mip.add_space_dimensions_and_embed(1);
                return false;
            } catch (Length_Error_Exception expected) { }
            for (long[] increment : new long[][] {{1, 0}, {0, 1}}) {
                try {
                    pip.add_space_dimensions_and_embed(increment[0], increment[1]);
                    return false;
                } catch (Length_Error_Exception expected) { }
            }
            if (mip.space_dimension() != mipLimit
                || pip.space_dimension() != pipLimit
                || pip.number_of_parameter_space_dimensions() != 0)
                return false;
            mip.clear();
            pip.clear();
            pip.add_space_dimensions_and_embed(pipLimit - 1, 0);
            try {
                pip.add_space_dimensions_and_embed(1, 1);
                return false;
            } catch (Length_Error_Exception expected) { }
            if (pip.space_dimension() != pipLimit - 1
                || pip.number_of_parameter_space_dimensions() != 0)
                return false;
            pip.clear();
            mip.add_space_dimensions_and_embed(2);
            pip.add_space_dimensions_and_embed(1, 1);
            return mip.space_dimension() == 2 && pip.space_dimension() == 2
                && pip.number_of_parameter_space_dimensions() == 1
                && mip.OK() && pip.OK();
        } finally {
            pip.free();
            mip.free();
        }
    }

    public static void main(String[] args) {
        Parma_Polyhedra_Library.initialize_library();
        boolean test_result_ok =
            Test_Executor.executeTests(Parma_Polyhedra_Library_test1.class);
        Parma_Polyhedra_Library.finalize_library();
        if (!test_result_ok)
            System.exit(1);
        System.exit(0);
    }
}
