/* Test customization of variable output in Java.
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

public class Variable_Output_test1 {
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

    public static boolean test_custom_variable_names_propagate_to_constraints_and_polyhedra() {
        Variable A = new Variable(0);
        Variable B = new Variable(1);
        Variable C = new Variable(2);
        Linear_Expression_Variable le_a = new Linear_Expression_Variable(A);
        Coefficient coeff_1 = new Coefficient(1);
        Linear_Expression le_1 = new Linear_Expression_Coefficient(coeff_1);
        Constraint con
          = new Constraint(le_a, Relation_Symbol.GREATER_OR_EQUAL, le_1);
        C_Polyhedron ph = new C_Polyhedron(1, Degenerate_Element.UNIVERSE);
        ph.add_constraint(con);
        boolean ok = false;

        // Printing with default output function.
        ok = (A.toString().equals("A") &&
              B.toString().equals("B") &&
              C.toString().equals("C") &&
              con.toString().equals("A >= 1") &&
              ph.toString().equals("A >= 1"));
        if (!ok)
          return false;

        // Changing output function to custom one.
        Variable_Stringifier vs = new Custom_Variable_Stringifier("Var_");
        Variable.setStringifier(vs);

        ok = (A.toString().equals("Var_0") &&
              B.toString().equals("Var_1") &&
              C.toString().equals("Var_2") &&
              con.toString().equals("Var_0 >= 1") &&
              ph.toString().equals("Var_0 >= 1"));
        if (!ok)
            return false;

        // Restoring default output function.
        Variable.setStringifier(null);

        ok = (A.toString().equals("A") &&
              B.toString().equals("B") &&
              C.toString().equals("C") &&
              con.toString().equals("A >= 1") &&
              ph.toString().equals("A >= 1"));
        if (!ok)
          return false;

        return ok;
    }

    public static boolean test_replacing_and_clearing_stringifiers_preserves_callback_lifetimes() {
        Variable A = new Variable(0);
        // Replace a stringifier after the native setter has returned, then
        // clear it twice. Cached JNI references must survive these calls.
        for (int i = 0; i < 10; ++i) {
            String prefix = "replacement_" + i + "_";
            Variable.setStringifier(new Custom_Variable_Stringifier(prefix));
            if (!A.toString().equals(prefix + "0"))
                return false;
        }
        Variable.setStringifier(null);
        Variable.setStringifier(null);
        return A.toString().equals("A");
    }

    public static boolean test_wide_variable_identifiers_are_preserved_or_explicitly_rejected() {
        PIP_Problem pip = new PIP_Problem(0);
        Variable.setStringifier(new Custom_Variable_Stringifier("wide_"));
        try {
            // These identifiers fit in dimension_type on 32-bit hosts too.
            long[] ids = { 0x7fffffffL, 0x80000000L };
            for (long id : ids)
                if (!new Variable(id).toString().equals("wide_" + id))
                    return false;

            long id = 0x100000001L;
            // The native limit is unsigned. With one-byte coefficients its
            // value can occupy the sign bit of the returned Java long.
            if (Long.compareUnsigned(pip.max_space_dimension(), id) > 0) {
                // Exercise the upper half of the Java long on 64-bit hosts.
                if (!new Variable(id).toString().equals("wide_" + id))
                    return false;
            }
            else {
                // A narrow native dimension must reject, not truncate, it.
                try {
                    new Variable(id).toString();
                    return false;
                }
                catch (Invalid_Argument_Exception e) {
                    // Expected: id cannot be represented by dimension_type.
                }
            }
            return true;
        }
        finally {
            Variable.setStringifier(null);
            pip.free();
        }
    }

    public static void main(String[] args) {
        Parma_Polyhedra_Library.initialize_library();
        boolean test_result_ok =
            Test_Executor.executeTests(Variable_Output_test1.class);
        Parma_Polyhedra_Library.finalize_library();
        if (!test_result_ok)
            System.exit(1);
        System.exit(0);
    }
}
