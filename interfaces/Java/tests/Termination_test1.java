/* Test the termination APIs enabled in the Java interface.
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
import java.lang.reflect.Constructor;
import java.lang.reflect.Method;

public class Termination_test1 {
    static {
        System.loadLibrary("ppl_java");
    }

    public static boolean test_universal_self_loops_have_no_termination_proof_or_affine_ranking() throws Exception {
        // Universal transitions include every self-loop, so neither a
        // termination proof nor an affine ranking function exists.
        Generator ranking = Generator.point(
            new Linear_Expression_Coefficient(new Coefficient(0)),
            new Coefficient(1));
        for (Method method : Termination.class.getDeclaredMethods()) {
            String name = method.getName();
            if (!name.startsWith("termination_test_")
                && !name.startsWith("one_affine_ranking_function_"))
                continue;
            Class<?> domain = method.getParameterTypes()[0];
            Constructor<?> constructor = domain.getConstructor(
                long.class, Degenerate_Element.class);
            Object after = constructor.newInstance(2L,
                                                   Degenerate_Element.UNIVERSE);
            Object before = null;
            try {
                boolean two_sets = name.endsWith("_2");
                boolean one_ranking = name.startsWith("one_affine_");
                Object[] arguments = new Object[method.getParameterCount()];
                if (two_sets) {
                    before = constructor.newInstance(1L,
                                                    Degenerate_Element.UNIVERSE);
                    arguments[0] = before;
                    arguments[1] = after;
                }
                else
                    arguments[0] = after;
                if (one_ranking)
                    arguments[arguments.length - 1] = ranking;
                PPL_Test.println_if_noisy("Checking universal loop: " + name);
                if ((Boolean) method.invoke(null, arguments))
                    return false;
            }
            finally {
                domain.getMethod("free").invoke(after);
                if (before != null)
                    domain.getMethod("free").invoke(before);
            }
        }
        return true;
    }

    public static void main(String[] args) {
        Parma_Polyhedra_Library.initialize_library();
        boolean ok = Test_Executor.executeTests(Termination_test1.class);
        Parma_Polyhedra_Library.finalize_library();
        System.exit(ok ? 0 : 1);
    }
}
