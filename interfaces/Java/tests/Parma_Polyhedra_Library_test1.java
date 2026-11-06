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
