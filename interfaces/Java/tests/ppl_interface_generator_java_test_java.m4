m4_define(`dnl', `m4_dnl')`'dnl
m4_divert(-1)

dnl This m4 file generates the file ppl_java_classes_test.java
dnl using the code in ppl_interface_generator_java_test_code.m4.
dnl
dnl Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
dnl Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
dnl
dnl This file is part of the Parma Polyhedra Library (PPL).
dnl
dnl The PPL is free software; you can redistribute it and/or modify it
dnl under the terms of the GNU Affero General Public License as published by
dnl the Free Software Foundation; version 3 of the License only.
dnl
dnl The PPL is distributed in the hope that it will be useful, but WITHOUT
dnl ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
dnl FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
dnl License for more details.
dnl
dnl You should have received a copy of the GNU Affero General Public License
dnl along with this program; if not, see <https://www.gnu.org/licenses/>.
dnl
dnl For the most up-to-date information see the Parma Polyhedra Library
dnl site: http://bugseng.com/products/ppl/ .

dnl ==================================================================
dnl Common files are included here
dnl ==================================================================

m4_include(`ppl_interface_generator_common.m4')
m4_include(`ppl_interface_generator_common_dat.m4')
m4_include(`ppl_interface_generator_java_procedure_generators.m4')
m4_include(`ppl_interface_generator_java_test_java_code.m4')

dnl ==================================================================
dnl Copyright and Domain independent code is added first
dnl ==================================================================
m4_divert
/* Java code for checking all classes.  -*- C++ -*-
m4_include(`ppl_interface_generator_copyright') */

m4_include(`ppl_java_tests_common')

    public static void main(String[] args) {
	Parma_Polyhedra_Library.initialize_library();
        ppl_java_generated_tests.initialize();
	boolean test_result_ok =
	    Test_Executor.executeTests(ppl_java_generated_tests.class);
        Parma_Polyhedra_Library.finalize_library();
	if (!test_result_ok)
	    System.exit(1);
	System.exit(0);
    }

dnl ==================================================================
dnl Add the code for domain dependent tests.
dnl ==================================================================
    // Here generated tests are defined.
m4_divert(2)`'dnl
}
m4_divert(-1)

dnl ==================================================================
dnl Define a test statement for each domain, for m4_divert(1)
dnl ==================================================================
m4_pushdef(`m4_one_class_code', `')

m4_divert`'dnl
m4_all_code`'dnl
m4_undivert(1)`'dnl
m4_divert(-1)
m4_popdef(`m4_one_class_code')

dnl ==================================================================
dnl Define code for all tests to check all methods, for m4_divert(2)
dnl ==================================================================
dnl Prefix extra code for each domain.
m4_pushdef(`m4_pre_extra_class_code', `
    public static boolean test_`'m4_interface_class$1`'() throws Exception {
        return Tests_`'m4_interface_class$1`'.executeDomainTests();
    }

    // Each domain has its own constant pool; all generated tests still run.
    private static class Tests_`'m4_interface_class$1`' {
    public static boolean executeDomainTests() throws Exception {
        globally_ok = true;
    try {

')
dnl Postfix extra code for each domain.
m4_pushdef(`m4_post_extra_class_code', `dnl
}
catch (parma_polyhedra_library.Overflow_Error_Exception e) {
    globally_ok = false;
    System.err.println("Unexpected overflow in generated Java test: " + e.getMessage());
}
System.gc();
return globally_ok;

    }
    }

')

m4_divert`'dnl
m4_all_code`'dnl
m4_undivert(2)`'dnl
