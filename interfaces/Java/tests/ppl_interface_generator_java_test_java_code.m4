dnl  -*- java -*-
m4_divert(-1)

This m4 file contains the code for generating ppl_java_generated_tests.java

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
site: http://bugseng.com/products/ppl/ .

Java exposes one method with a nullable token reference for each pair of
C/C++ schemas. The ordinary schema below tests null, zero and positive tokens;
these aliases must not generate a duplicate test for the same Java method.

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens_code', `')
m4_define(`ppl_@CLASS@_widening_assign_with_tokens_code', `')
m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens_code', `')
m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens_code', `')
Protected finalizers are exercised through explicit free() and lifecycle tests.
m4_define(`ppl_delete_@CLASS@_code', `')

Java iterators are managed objects without a separate public deletion method.
m4_define(`ppl_delete_@CLASS@_iterator_code', `')

m4_define(`m4_java_widening_test', `dnl
{
    PPL_Test.print_if_noisy("Testing $1 with null, zero and positive tokens: ");
    @TOPOLOGY@@CLASS@ initial = new @TOPOLOGY@@CLASS@(1, Degenerate_Element.UNIVERSE);
    initial.refine_with_@CONSTRAINER@s(@CONSTRAINER@s_widen_current);
    @TOPOLOGY@@CLASS@ previous = new @TOPOLOGY@@CLASS@(1, Degenerate_Element.UNIVERSE);
    previous.refine_with_@CONSTRAINER@s(@CONSTRAINER@s_widen_previous);
    @TOPOLOGY@@CLASS@ expected = new @TOPOLOGY@@CLASS@(1, Degenerate_Element.UNIVERSE);
    expected.refine_with_@CONSTRAINER@s(@CONSTRAINER@s_widen_expected);
    @TOPOLOGY@@CLASS@ no_tokens = new @TOPOLOGY@@CLASS@(initial);
    @TOPOLOGY@@CLASS@ zero_tokens = new @TOPOLOGY@@CLASS@(initial);
    @TOPOLOGY@@CLASS@ delayed = new @TOPOLOGY@@CLASS@(initial);
    try {
        boolean ok = initial.contains(previous) && !initial.equals(previous)
                     && !initial.equals(expected);
        no_tokens.$1(previous, $2null);
        By_Reference<Integer> zero = new By_Reference<Integer>(0);
        zero_tokens.$1(previous, $2zero);
        By_Reference<Integer> tokens = new By_Reference<Integer>(2);
        delayed.$1(previous, $2tokens);
        ok = ok && no_tokens.equals(expected) && zero_tokens.equals(expected)
             && zero.get().intValue() == 0 && delayed.equals(initial)
             && tokens.get().intValue() == 1;
        report_success_or_failure(ok);
    }
    finally {
        initial.free(); previous.free(); expected.free();
        no_tokens.free(); zero_tokens.free(); delayed.free();
    }
}

')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_code',
`m4_java_widening_test(`@WIDEN@_widening_assign', `')')
m4_define(`ppl_@CLASS@_widening_assign_code',
`m4_java_widening_test(`widening_assign', `')')
m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_code',
`m4_java_widening_test(`@EXTRAPOLATION@_extrapolation_assign', `')')
m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_code',
`m4_java_widening_test(`@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign', `@CONSTRAINER@s_widen_limits, ')')


m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign_code',
`dnl
{
    PPL_Test.print_if_noisy("Testing @EXTRAPOLATION@_narrowing_assign with distinct bounds: ");
    @TOPOLOGY@@CLASS@ upper = new @TOPOLOGY@@CLASS@(constraints_widen_current);
    @TOPOLOGY@@CLASS@ lower = new @TOPOLOGY@@CLASS@(constraints_widen_previous);
    @TOPOLOGY@@CLASS@ expected = new @TOPOLOGY@@CLASS@(constraints_widen_current);
    try {
        boolean ok = upper.contains(lower) && !upper.equals(lower);
        // CC76 stores upper Delta lower in the receiver lower.
        lower.@EXTRAPOLATION@_narrowing_assign(upper);
        report_success_or_failure(ok && lower.equals(expected) && upper.equals(expected));
    }
    finally { upper.free(); lower.free(); expected.free(); }
}

')



m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension_code', `
run(() -> {
    String name = "ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        for (int dimension : new int[] {0,1,3}) {
            for (Degenerate_Element element : Degenerate_Element.values()) {
                @TOPOLOGY@@CLASS@ domain = f.element(dimension, element);
                check(name + ": dimension", domain.space_dimension() == dimension);
                check(name + ": emptiness", domain.is_empty() == (element == Degenerate_Element.EMPTY));
                check(name + ": universe", domain.is_universe() == (element == Degenerate_Element.UNIVERSE));
                check(name + ": validity", domain.OK());
            }
        }
    }
});
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_code', `
run(() -> {
    String name = "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        try (Fixture<@FRIEND@> source = new Fixture<@FRIEND@>(@FRIEND@.class)) {
            for (Degenerate_Element element : Degenerate_Element.values()) {
                @FRIEND@ input = element == Degenerate_Element.EMPTY
                    ? source.element(2, element) : source.make(2, eq(x(0),n(2)), eq(x(1),n(4)));
                @FRIEND@ before = source.copy(input);
                @TOPOLOGY@@CLASS@ expected = element == Degenerate_Element.EMPTY
                    ? f.element(2, element) : f.make(2, eq(x(0),n(2)), eq(x(1),n(4)));
                f.same(name, expected, f.own(new @TOPOLOGY@@CLASS@(input)));
                source.same(name + ": input preserved", before, input);
            }
        }
    }
});
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_code', `
run(() -> {
    String name = "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        try (Fixture<@FRIEND@> source = new Fixture<@FRIEND@>(@FRIEND@.class)) {
            for (Degenerate_Element element : Degenerate_Element.values()) {
                @FRIEND@ input = element == Degenerate_Element.EMPTY
                    ? source.element(2, element) : source.make(2, eq(x(0),n(2)), eq(x(1),n(4)));
                @FRIEND@ before = source.copy(input);
                @TOPOLOGY@@CLASS@ expected = element == Degenerate_Element.EMPTY
                    ? f.element(2, element) : f.make(2, eq(x(0),n(2)), eq(x(1),n(4)));
                for (Complexity_Class complexity : Complexity_Class.values()) {
                    @TOPOLOGY@@CLASS@ result = f.own(new @TOPOLOGY@@CLASS@(input, complexity));
                    f.same(name, expected, result);
                }
                source.same(name + ": input preserved", before, input);
            }
        }
    }
});
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_code', `
run(() -> {
    String name = "ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        m4_java_@BUILD_REPRESENT@_point_system
        f.same(name, f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),
               f.own(new @TOPOLOGY@@CLASS@(rows)));
    }
});
')

m4_define(`ppl_@CLASS@_swap_code', `
run(() -> {
    String name = "ppl_@CLASS@_swap";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ left = f.point(2), right = f.point(4);
        left.swap(right);
        f.same(name + ": first", f.point(4), left);
        f.same(name + ": second", f.point(2), right);
        left.swap(left);
        f.same(name + ": self swap", f.point(4), left);
    }
});
')

m4_define(`ppl_@CLASS@_bounds_from_@ABOVEBELOW@_code', `
run(() -> {
    String name = "ppl_@CLASS@_bounds_from_@ABOVEBELOW@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ point = f.point(2), universe = f.make(1);
        check(name + ": bounded point", point.bounds_from_@ABOVEBELOW@(x(0)));
        check(name + ": unbounded variable", !universe.bounds_from_@ABOVEBELOW@(x(0)));
        check(name + ": constant", universe.bounds_from_@ABOVEBELOW@(n(7)));
        check(name + ": empty", f.element(1,Degenerate_Element.EMPTY).bounds_from_@ABOVEBELOW@(x(0)));
        if (!"@CONSTRAINER@".equals("congruence")) {
            boolean above = "@ABOVEBELOW@".equals("above");
            @TOPOLOGY@@CLASS@ lower = f.make(1,ge(x(0),n(1))), upper = f.make(1,le(x(0),n(4)));
            check(name + ": lower ray", lower.bounds_from_@ABOVEBELOW@(x(0)) == !above);
            check(name + ": upper ray", upper.bounds_from_@ABOVEBELOW@(x(0)) == above);
            check(name + ": sign reversal", lower.bounds_from_@ABOVEBELOW@(x(0).unary_minus()) == above);
            f.same(name + ": lower preserved", f.make(1,ge(x(0),n(1))), lower);
            f.same(name + ": upper preserved", f.make(1,le(x(0),n(4))), upper);
        }
        f.same(name + ": point preserved", f.point(2), point);
        f.same(name + ": universe preserved", f.make(1), universe);
    }
});
')

m4_define(`ppl_@CLASS@_hashcode_code', `
run(() -> {
    String name = "ppl_@CLASS@_hashcode";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.point(2), before=f.copy(domain);
        check(name + ": equal values hash alike",domain.hashCode()==before.hashCode());
        f.same(name + ": input preserved",before,domain);
    }
});
')

m4_define(`ppl_@CLASS@_@HAS_PROPERTY@_code', `
run(() -> {
    String name = "ppl_@CLASS@_@HAS_PROPERTY@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ empty = f.element(1,Degenerate_Element.EMPTY), universe = f.make(1), point = f.point(2);
        boolean[] expected;
        switch ("@HAS_PROPERTY@") {
        case "is_empty": expected = new boolean[] {true,false,false}; break;
        case "is_universe": expected = new boolean[] {false,true,false}; break;
        case "is_bounded": case "is_discrete": expected = new boolean[] {true,false,true}; break;
        case "contains_integer_point": expected = new boolean[] {false,true,true}; break;
        case "is_topologically_closed": expected = new boolean[] {true,true,true}; break;
        default: throw new AssertionError(name + ": missing property oracle");
        }
        @TOPOLOGY@@CLASS@[] inputs = {empty,universe,point};
        for (int i=0;i<inputs.length;i++) {
            @TOPOLOGY@@CLASS@ before = f.copy(inputs[i]);
            check(name, inputs[i].@HAS_PROPERTY@() == expected[i]);
            f.same(name + ": input preserved", before, inputs[i]);
        }
        if ("@HAS_PROPERTY@".equals("contains_integer_point") && exact_halves("@CLASS@"))
            check(name + ": nonintegral singleton", !f.make(1,eq(times(2,x(0)),n(1))).@HAS_PROPERTY@());
        if ("@HAS_PROPERTY@".equals("is_topologically_closed") && strict_boundaries("@TOPOLOGY@@CLASS@"))
            check(name + ": open interval", !f.make(1,gt(x(0),n(1)),lt(x(0),n(4))).@HAS_PROPERTY@());
    }
});
')

m4_define(`ppl_@CLASS@_@DIMENSION@_code', `
run(() -> {
    String name = "ppl_@CLASS@_@DIMENSION@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ empty = f.element(3,Degenerate_Element.EMPTY), universe = f.make(3);
        @TOPOLOGY@@CLASS@ plane = f.make(3,eq(x(0),n(2)));
        @TOPOLOGY@@CLASS@ point = f.make(3,eq(x(0),n(2)),eq(x(1),n(4)),eq(x(2),n(6)));
        boolean space = "@DIMENSION@".equals("space_dimension");
        check(name, empty.@DIMENSION@() == (space ? 3 : 0));
        check(name, universe.@DIMENSION@() == 3);
        check(name, plane.@DIMENSION@() == (space ? 3 : 2));
        check(name, point.@DIMENSION@() == (space ? 3 : 0));
        check(name + ": zero dimension", f.make(0).@DIMENSION@() == 0);
    }
});
')

m4_define(`ppl_@CLASS@_@BINOP@_code', `
run(() -> {
    String name = "ppl_@CLASS@_@BINOP@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        String operation="@BINOP@";
        @TOPOLOGY@@CLASS@ left=f.point(2), right=(operation.equals("upper_bound_assign") || operation.equals("poly_hull_assign"))
            ? f.make(1) : f.point(operation.equals("time_elapse_assign") ? 1 : 4);
        @TOPOLOGY@@CLASS@ before=f.copy(right), expected;
        left.@BINOP@(right);
        switch(operation) {
        case "intersection_assign": expected=f.element(1,Degenerate_Element.EMPTY); break;
        case "minkowski_sum_assign": expected=f.point(6); break;
        case "upper_bound_assign": case "poly_hull_assign": expected=f.make(1); break;
        case "difference_assign": case "poly_difference_assign": expected=f.point(2); break;
        case "concatenate_assign": expected=f.make(2,eq(x(0),n(2)),eq(x(1),n(4))); break;
        case "time_elapse_assign":
            expected=f.make(1,ge(x(0),n(2)));
            Congruence_System integers=new Congruence_System(); integers.add(congruence(x(0),0,1));
            expected.refine_with_congruences(integers); break;
        default: throw new AssertionError(name + ": missing binary oracle");
        }
        f.same(name,expected,left); f.same(name + ": argument preserved",before,right);
        if(operation.equals("difference_assign") || operation.equals("poly_difference_assign")) {
            @TOPOLOGY@@CLASS@ same=f.point(2); same.@BINOP@(f.point(2));
            f.same(name + ": removed singleton",f.element(1,Degenerate_Element.EMPTY),same);
        }
    }
});
')

m4_define(`ppl_@CLASS@_positive_time_elapse_assign_code', `
run(() -> {
    String name = "ppl_@CLASS@_positive_time_elapse_assign";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.point(2), rates=f.point(1);
        domain.positive_time_elapse_assign(rates);
        f.same(name,f.make(1,"@TOPOLOGY@".equals("NNC_") ? gt(x(0),n(2)) : ge(x(0),n(2))),domain);
        f.same(name + ": rates preserved",f.point(1),rates);
    }
});
')

m4_define(`ppl_@CLASS@_simplify_using_context_assign_code', `
run(() -> {
    String name = "ppl_@CLASS@_simplify_using_context_assign";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        for(boolean overlapping:new boolean[] {true,false}) {
            @TOPOLOGY@@CLASS@ domain=f.point(2), context=f.point(overlapping ? 2 : 4), before=f.copy(context);
            check(name + ": status",domain.simplify_using_context_assign(context)==overlapping);
            @TOPOLOGY@@CLASS@ intersection=f.copy(domain); intersection.intersection_assign(context);
            f.same(name + ": contextual equivalence",overlapping ? f.point(2) : f.element(1,Degenerate_Element.EMPTY),intersection);
            f.same(name + ": context preserved",before,context);
        }
    }
});
')

m4_define(`ppl_@CLASS@_get_@CLASS_REPRESENT@s_code', `
run(() -> {
    String name = "ppl_@CLASS@_get_@CLASS_REPRESENT@s";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain = f.make(2,eq(x(0),n(2)),eq(x(1),n(4)));
        @TOPOLOGY@@CLASS@ before = f.copy(domain);
        @TOPOLOGY@@CLASS@ reconstructed = f.own(new @TOPOLOGY@@CLASS@(domain.@CLASS_REPRESENT@s()));
        f.same(name + ": reconstructed geometry", before, reconstructed);
        f.same(name + ": input preserved", before, domain);
    }
});
')

m4_define(`ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s_code', `
run(() -> {
    String name = "ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain = f.make(2,eq(x(0),n(2)),eq(x(1),n(4)));
        @TOPOLOGY@@CLASS@ before = f.copy(domain);
        @TOPOLOGY@@CLASS@ reconstructed = f.own(new @TOPOLOGY@@CLASS@(domain.minimized_@CLASS_REPRESENT@s()));
        f.same(name + ": reconstructed geometry", before, reconstructed);
        f.same(name + ": input preserved", before, domain);
    }
});
')

m4_define(`ppl_@CLASS@_@COMPARISON@_@CLASS@_code', `
run(() -> {
    String name = "ppl_@CLASS@_@COMPARISON@_@CLASS@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ universe=f.make(1), p=f.point(2), q=f.point(4), empty=f.element(1,Degenerate_Element.EMPTY);
        boolean[] expected;
        switch ("@COMPARISON@") {
        case "contains": case "geometrically_covers": expected=new boolean[] {true,false,true,false,true,true}; break;
        case "strictly_contains": expected=new boolean[] {true,false,false,false,true,"@CLASS@".startsWith("Pointset_Powerset_")}; break;
        case "is_disjoint_from": expected=new boolean[] {false,false,false,true,true,true}; break;
        case "geometrically_equals": expected=new boolean[] {false,false,true,false,false,true}; break;
        default: throw new AssertionError(name + ": missing comparison oracle");
        }
        @TOPOLOGY@@CLASS@[] left={universe,p,p,p,p,empty}, right={p,universe,f.copy(p),q,empty,empty};
        for(int i=0;i<left.length;i++) {
            @TOPOLOGY@@CLASS@ a=f.copy(left[i]), b=f.copy(right[i]);
            check(name + ": case " + i, left[i].@COMPARISON@(right[i]) == expected[i]);
            f.same(name + ": first preserved", a,left[i]); f.same(name + ": second preserved", b,right[i]);
        }
    }
});
')


m4_define(`ppl_@CLASS@_relation_with_@RELATION_REPRESENT@_code', `
m4_java_relation_@RELATION_REPRESENT@_test
')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_code', `
m4_java_add_@CLASS_REPRESENT@_test
')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@_code', `
m4_java_refine_with_@REFINE_REPRESENT@_test
')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@s_code', `
m4_java_add_@CLASS_REPRESENT@s_test
')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s_code', `
m4_java_refine_with_@REFINE_REPRESENT@s_test
')

m4_define(`ppl_@CLASS@_@UB_EXACT@_code', `
run(() -> {
    String name = "ppl_@CLASS@_@UB_EXACT@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ left=f.point(2), right=f.make(1);
        check(name + ": exact",left.@UB_EXACT@(right));
        f.same(name + ": exact geometry",f.make(1),left); f.same(name + ": right preserved",f.make(1),right);
        left="@CONSTRAINER@".equals("congruence") ? f.point(0) : f.make(1,ge(x(0),n(0)),le(x(0),n(1)));
        right=f.point(3); @TOPOLOGY@@CLASS@ before=f.copy(left);
        boolean powerset="@CLASS@".startsWith("Pointset_Powerset_");
        check(name + ": separated",left.@UB_EXACT@(right)==powerset);
        if(powerset) before.upper_bound_assign(right);
        f.same(name + ": separated geometry",before,left); f.same(name + ": separated argument preserved",f.point(3),right);
    }
});
')

m4_define(`ppl_@CLASS@_@AFFIMAGE@_code', `
run(() -> {
    String name = "ppl_@CLASS@_@AFFIMAGE@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        boolean preimage="@AFFIMAGE@".equals("affine_preimage");
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(0),n(preimage ? 6 : 2)),eq(x(1),n(4)));
        domain.@AFFIMAGE@(new Variable(0),times(3,x(0)),new Coefficient(1));
        f.same(name,f.make(2,eq(x(0),n(preimage ? 2 : 6)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_code', `
run(() -> {
    String name = "ppl_@CLASS@_generalized_@AFFIMAGE@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        boolean preimage="@AFFIMAGE@".equals("affine_preimage");
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(0),n(preimage ? 6 : 2)),eq(x(1),n(4)));
        domain.generalized_@AFFIMAGE@(new Variable(0),Relation_Symbol.EQUAL,times(3,x(0)),new Coefficient(1));
        f.same(name,f.make(2,eq(x(0),n(preimage ? 2 : 6)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_code', `
run(() -> {
    String name = "ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        boolean preimage="@AFFIMAGE@".equals("affine_preimage");
        @TOPOLOGY@@CLASS@ domain=f.make(3,eq(x(0),n(preimage ? 3 : 2)),eq(x(1),n(4)),eq(x(2),n(6)));
        domain.generalized_@AFFIMAGE@(x(1).subtract(x(0)),Relation_Symbol.EQUAL,n(1));
        @TOPOLOGY@@CLASS@ expected=preimage ? f.make(3,eq(x(2),n(6)))
            : f.make(3,eq(x(1).subtract(x(0)),n(1)),eq(x(2),n(6)));
        f.same(name,expected,domain);
        if(preimage) {
            @TOPOLOGY@@CLASS@ impossible=f.make(3,eq(x(0),n(2)),eq(x(1),n(4)),eq(x(2),n(6)));
            impossible.generalized_@AFFIMAGE@(x(1).subtract(x(0)),Relation_Symbol.EQUAL,n(1));
            f.same(name + ": inconsistent postcondition",f.element(3,Degenerate_Element.EMPTY),impossible);
        }
    }
});
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence_code', `
run(() -> {
    String name = "ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        boolean preimage="@AFFIMAGE@".equals("affine_preimage");
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(0),n(preimage ? 5 : 2)),eq(x(1),n(4)));
        domain.generalized_@AFFIMAGE@_with_congruence(new Variable(0),Relation_Symbol.EQUAL,
            times(2,x(0)).sum(n(1)),new Coefficient(1),new Coefficient(3));
        @TOPOLOGY@@CLASS@ expected=f.make(2,eq(x(1),n(4)));
        expected.refine_with_congruence(congruence(preimage ? times(2,x(0)) : x(0),preimage ? 4 : 5,3));
        f.same(name,expected,domain);
    }
});
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence_code', `
run(() -> {
    String name = "ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        boolean preimage="@AFFIMAGE@".equals("affine_preimage");
        @TOPOLOGY@@CLASS@ domain=f.make(3,eq(x(0),n(preimage ? 3 : 2)),eq(x(1),n(4)),eq(x(2),n(6)));
        domain.generalized_@AFFIMAGE@_lhs_rhs_with_congruence(x(0).sum(x(1)),Relation_Symbol.EQUAL,n(7),new Coefficient(3));
        @TOPOLOGY@@CLASS@ expected=f.make(3,eq(x(2),n(6)));
        if(!preimage) expected.refine_with_congruence(congruence(x(0).sum(x(1)),7,3));
        f.same(name,expected,domain);
    }
});
')

m4_define(`ppl_@CLASS@_equals_@CLASS@_code', `
run(() -> {
    String name = "ppl_@CLASS@_equals_@CLASS@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ p=f.point(2), q=f.point(4);
        check(name + ": copies", p.equals(f.copy(p)));
        check(name + ": different points", !p.equals(q));
        check(name + ": universe", !p.equals(f.make(1)));
        check(name + ": other object", !p.equals(new Object()));
        f.same(name + ": first preserved",f.point(2),p); f.same(name + ": second preserved",f.point(4),q);
    }
});
')

m4_define(`ppl_@CLASS@_OK_code',
    `dnl
{
    PPL_Test.print_if_noisy("Testing OK: ");
    @TOPOLOGY@@CLASS@ gd = new @TOPOLOGY@@CLASS@(@CONSTRAINER@s1);
    boolean ok = gd.OK();
    report_success_or_failure(gd.OK());
    gd.free();
}

')

m4_define(`ppl_@CLASS@_bounded_@AFFIMAGE@_code', `
run(() -> {
    String name = "ppl_@CLASS@_bounded_@AFFIMAGE@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        boolean preimage="@AFFIMAGE@".equals("affine_preimage");
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(0),n(preimage ? 4 : 2)),eq(x(1),n(4)));
        domain.bounded_@AFFIMAGE@(new Variable(0),times(2,x(0)),times(4,x(0)),new Coefficient(1));
        @TOPOLOGY@@CLASS@ expected="@CONSTRAINER@".equals("congruence") ? f.make(2,eq(x(1),n(4)))
            : f.make(2,ge(x(0),n(preimage ? 1 : 4)),le(x(0),n(preimage ? 2 : 8)),eq(x(1),n(4)));
        f.same(name,expected,domain);
    }
});
')

m4_define(`ppl_@CLASS@_@SIMPLIFY@_code', `
m4_java_@SIMPLIFY@_test
')

m4_define(`ppl_@CLASS@_unconstrain_space_dimension_code', `
run(() -> {
    String name = "ppl_@CLASS@_unconstrain_space_dimension";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(3,eq(x(0),n(2)),eq(x(1),n(4)),eq(x(2),n(6)));
        domain.unconstrain_space_dimension(new Variable(1)); f.same(name,f.make(3,eq(x(0),n(2)),eq(x(2),n(6))),domain);
    }
});
')

m4_define(`ppl_@CLASS@_unconstrain_space_dimensions_code', `
run(() -> {
    String name = "ppl_@CLASS@_unconstrain_space_dimensions";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(3,eq(x(0),n(2)),eq(x(1),n(4)),eq(x(2),n(6)));
        Variables_Set dimensions=new Variables_Set(); dimensions.add(new Variable(0)); dimensions.add(new Variable(2));
        domain.unconstrain_space_dimensions(dimensions); f.same(name,f.make(3,eq(x(1),n(4))),domain);
    }
});
')

m4_define(`ppl_@CLASS@_constrains_code', `
run(() -> {
    String name = "ppl_@CLASS@_constrains";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(0),n(2))), before=f.copy(domain);
        check(name + ": fixed coordinate",domain.constrains(new Variable(0)));
        check(name + ": free coordinate",!domain.constrains(new Variable(1)));
        f.same(name + ": input preserved",before,domain);
    }
});
')

m4_define(`ppl_@CLASS@_has_@UPPERLOWER@_bound_code', `
run(() -> {
    String name = "ppl_@CLASS@_has_@UPPERLOWER@_bound";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(1,ge(x(0),n(1)),le(x(0),n(4))), before=f.copy(domain);
        Coefficient num=new Coefficient(0),den=new Coefficient(1);
        By_Reference<Boolean> closed=new By_Reference<Boolean>(false);
        check(name,domain.has_@UPPERLOWER@_bound(new Variable(0),num,den,closed));
        rational(name,num,den,"@UPPERLOWER@".equals("upper") ? 4 : 1,1);
        check(name + ": endpoint",closed.get()); f.same(name + ": input preserved",before,domain);
        check(name + ": unbounded",!f.make(1).has_@UPPERLOWER@_bound(new Variable(0),num,den,closed));
    }
});
')

m4_define(`ppl_@CLASS@_@MAXMIN@_code', `
run(() -> {
    String name = "ppl_@CLASS@_@MAXMIN@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        boolean maximize="@MAXMIN@".equals("maximize"), grid="@CONSTRAINER@".equals("congruence");
        @TOPOLOGY@@CLASS@ bounded=grid ? f.point(2) : f.make(1,ge(x(0),n(1)),le(x(0),n(4)));
        @TOPOLOGY@@CLASS@ half=grid ? f.make(1,eq(times(2,x(0)),n(1)))
            : f.make(1,ge(times(2,x(0)),n(1)),le(times(2,x(0)),n(3)));
        @TOPOLOGY@@CLASS@[] domains={bounded,bounded,f.point(2),half};
        Linear_Expression[] expressions={times(3,x(0)).sum(n(1)),times(-2,x(0)).sum(n(5)),n(7),times(3,x(0)).sum(n(1))};
        int[] expected={grid ? 7 : maximize ? 13 : 4, grid ? 1 : maximize ? 3 : -3,7,grid || !maximize ? 5 : 11};
        for(int i=0;i<domains.length;i++) {
            if(i==3 && !exact_halves("@CLASS@")) continue;
            @TOPOLOGY@@CLASS@ domain=domains[i], before=f.copy(domain);
            Coefficient num=new Coefficient(0), den=new Coefficient(1);
            By_Reference<Boolean> included=new By_Reference<Boolean>(false);
            Generator witness=Generator.point(x(0),new Coefficient(1));
            check(name + ": finite optimum",domain.@MAXMIN@(expressions[i],num,den,included));
            rational(name + ": value",num,den,expected[i],i==3 ? 2 : 1);
            check(name + ": attainment",included.get());
            f.same(name + ": input preserved",before,domain);
        }
        for(Degenerate_Element element:Degenerate_Element.values()) {
            @TOPOLOGY@@CLASS@ domain=f.element(1,element), before=f.copy(domain);
            check(name + ": no optimum",!domain.@MAXMIN@(x(0),new Coefficient(0),new Coefficient(1),new By_Reference<Boolean>(true)));
            f.same(name + ": refused input preserved",before,domain);
        }
        if(strict_boundaries("@TOPOLOGY@@CLASS@")) {
            @TOPOLOGY@@CLASS@ open=f.make(1,gt(x(0),n(1)),lt(x(0),n(4))), before=f.copy(open);
            Coefficient num=new Coefficient(0),den=new Coefficient(1);
            By_Reference<Boolean> included=new By_Reference<Boolean>(true);
            Generator witness=Generator.point(x(0),new Coefficient(1));
            check(name + ": strict optimum",open.@MAXMIN@(x(0),num,den,included));
            rational(name + ": strict value",num,den,maximize ? 4 : 1,1);
            check(name + ": strict attainment",!included.get());
            f.same(name + ": strict input preserved",before,open);
        }
    }
});
')

m4_define(`ppl_@CLASS@_@MAXMIN@_with_point_code', `
run(() -> {
    String name = "ppl_@CLASS@_@MAXMIN@_with_point";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        boolean maximize="@MAXMIN@".equals("maximize"), grid="@CONSTRAINER@".equals("congruence");
        @TOPOLOGY@@CLASS@ bounded=grid ? f.point(2) : f.make(1,ge(x(0),n(1)),le(x(0),n(4)));
        @TOPOLOGY@@CLASS@ half=grid ? f.make(1,eq(times(2,x(0)),n(1)))
            : f.make(1,ge(times(2,x(0)),n(1)),le(times(2,x(0)),n(3)));
        @TOPOLOGY@@CLASS@[] domains={bounded,bounded,f.point(2),half};
        Linear_Expression[] expressions={times(3,x(0)).sum(n(1)),times(-2,x(0)).sum(n(5)),n(7),times(3,x(0)).sum(n(1))};
        int[] expected={grid ? 7 : maximize ? 13 : 4, grid ? 1 : maximize ? 3 : -3,7,grid || !maximize ? 5 : 11};
        for(int i=0;i<domains.length;i++) {
            if(i==3 && !exact_halves("@CLASS@")) continue;
            @TOPOLOGY@@CLASS@ domain=domains[i], before=f.copy(domain);
            Coefficient num=new Coefficient(0), den=new Coefficient(1);
            By_Reference<Boolean> included=new By_Reference<Boolean>(false);
            Generator witness=Generator.point(x(0),new Coefficient(1));
            check(name + ": finite optimum",domain.@MAXMIN@(expressions[i],num,den,included,witness));
            rational(name + ": value",num,den,expected[i],i==3 ? 2 : 1);
            check(name + ": attainment",included.get());
            check(name + ": witness kind",witness.type()==Generator_Type.POINT);
            java.math.BigInteger coordinate=coefficient(witness.linear_expression(),0), divisor=witness.divisor().getBigInteger();
            check(name + ": witness divisor",divisor.signum()>0);
            java.math.BigInteger a=java.math.BigInteger.valueOf(i==0 || i==3 ? 3 : i==1 ? -2 : 0);
            java.math.BigInteger b=java.math.BigInteger.valueOf(i==0 || i==3 ? 1 : i==1 ? 5 : 7);
            check(name + ": witness objective",a.multiply(coordinate).add(b.multiply(divisor))
                  .multiply(java.math.BigInteger.valueOf(i==3 ? 2 : 1))
                  .equals(divisor.multiply(java.math.BigInteger.valueOf(expected[i]))));
            check(name + ": witness membership",domain.contains(f.make(1,eq(x(0).times(witness.divisor()),n(coordinate)))));
            f.same(name + ": input preserved",before,domain);
        }
        for(Degenerate_Element element:Degenerate_Element.values()) {
            @TOPOLOGY@@CLASS@ domain=f.element(1,element), before=f.copy(domain);
            check(name + ": no optimum",!domain.@MAXMIN@(x(0),new Coefficient(0),new Coefficient(1),new By_Reference<Boolean>(true),Generator.point(x(0),new Coefficient(1))));
            f.same(name + ": refused input preserved",before,domain);
        }
        if(strict_boundaries("@TOPOLOGY@@CLASS@")) {
            @TOPOLOGY@@CLASS@ open=f.make(1,gt(x(0),n(1)),lt(x(0),n(4))), before=f.copy(open);
            Coefficient num=new Coefficient(0),den=new Coefficient(1);
            By_Reference<Boolean> included=new By_Reference<Boolean>(true);
            Generator witness=Generator.point(x(0),new Coefficient(1));
            check(name + ": strict optimum",open.@MAXMIN@(x(0),num,den,included,witness));
            rational(name + ": strict value",num,den,maximize ? 4 : 1,1);
            check(name + ": strict attainment",!included.get());
            check(name + ": closure witness kind",witness.type()==Generator_Type.CLOSURE_POINT);
            rational(name + ": closure witness",new Coefficient(coefficient(witness.linear_expression(),0)),witness.divisor(),maximize ? 4 : 1,1);
            f.same(name + ": strict input preserved",before,open);
        }
    }
});
');

m4_define(`ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_code', `
run(() -> {
    String name = "ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.point(2);
        domain.add_space_dimensions_@EMBEDPROJECT@(2);
        @TOPOLOGY@@CLASS@ expected="@EMBEDPROJECT@".equals("and_embed") ? f.make(3,eq(x(0),n(2)))
            : f.make(3,eq(x(0),n(2)),eq(x(1),n(0)),eq(x(2),n(0)));
        f.same(name,expected,domain); check(name + ": dimension",domain.space_dimension()==3);
    }
});
')

m4_define(`ppl_@CLASS@_remove_higher_space_dimensions_code', `
run(() -> {
    String name = "ppl_@CLASS@_remove_higher_space_dimensions";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(3,eq(x(0),n(2)),eq(x(1),n(4)),eq(x(2),n(6)));
        domain.remove_higher_space_dimensions(1); f.same(name,f.point(2),domain);
        domain.remove_higher_space_dimensions(0); f.same(name + ": all removed",f.make(0),domain);
    }
});
')

m4_define(`ppl_@CLASS@_remove_space_dimensions_code', `
run(() -> {
    String name = "ppl_@CLASS@_remove_space_dimensions";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(3,eq(x(0),n(2)),eq(x(1),n(4)),eq(x(2),n(6))), before=f.copy(domain);
        domain.remove_space_dimensions(new Variables_Set()); f.same(name + ": empty selection",before,domain);
        Variables_Set dimensions=new Variables_Set(); dimensions.add(new Variable(0)); dimensions.add(new Variable(2));
        domain.remove_space_dimensions(dimensions); f.same(name,f.point(4),domain);
    }
});
')

m4_define(`ppl_@CLASS@_expand_space_dimension_code', `
run(() -> {
    String name = "ppl_@CLASS@_expand_space_dimension";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(0),n(2)),eq(x(1),n(4)));
        domain.expand_space_dimension(new Variable(0),2);
        f.same(name,f.make(4,eq(x(0),n(2)),eq(x(1),n(4)),eq(x(2),n(2)),eq(x(3),n(2))),domain);
    }
});
')

m4_define(`ppl_@CLASS@_fold_space_dimensions_code', `
run(() -> {
    String name = "ppl_@CLASS@_fold_space_dimensions";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(3,eq(x(0),n(2)),eq(x(1),n(4)),eq(x(2),n(6)));
        Variables_Set dimensions=new Variables_Set(); dimensions.add(new Variable(1)); dimensions.add(new Variable(2));
        domain.fold_space_dimensions(dimensions,new Variable(0));
        @TOPOLOGY@@CLASS@ expected="@CONSTRAINER@".equals("congruence") ? f.make(1) : f.make(1,ge(x(0),n(2)),le(x(0),n(6)));
        expected.refine_with_congruence(congruence(x(0),0,2)); f.same(name,expected,domain);
    }
});
')

m4_define(`ppl_@CLASS@_map_space_dimensions_code', `
run(() -> {
    String name = "ppl_@CLASS@_map_space_dimensions";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(3,eq(x(0),n(2)),eq(x(1),n(4)),eq(x(2),n(6)));
        Partial_Function map=new Partial_Function(); map.insert(0,1); map.insert(1,2); map.insert(2,0);
        domain.map_space_dimensions(map); f.same(name + ": permutation",f.make(3,eq(x(0),n(6)),eq(x(1),n(2)),eq(x(2),n(4))),domain);
        map=new Partial_Function(); map.insert(0,0); map.insert(2,1);
        domain.map_space_dimensions(map); f.same(name + ": projection",f.make(2,eq(x(0),n(6)),eq(x(1),n(4))),domain);
        domain.map_space_dimensions(new Partial_Function()); f.same(name + ": empty codomain",f.make(0),domain);
    }
});
')







m4_define(`ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign_code', `
run(() -> {
    String name = "ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        boolean grid="@CONSTRAINER@".equals("congruence");
        @TOPOLOGY@@CLASS@ current=grid ? f.grid(1,congruence(x(0),0,1)) : f.make(1,ge(x(0),n(0)),le(x(0),n(10)));
        @TOPOLOGY@@CLASS@ previous=grid ? f.grid(1,congruence(x(0),0,4)) : f.make(1,ge(x(0),n(0)),le(x(0),n(9)));
        @TOPOLOGY@@CLASS@ before=f.copy(current), saved=f.copy(previous), expected=grid ? f.make(1) : f.make(1,ge(x(0),n(0)));
        check(name + ": ascending",current.contains(previous) && !current.equals(previous));
        current.BGP99_@DISJUNCT_WIDEN@_extrapolation_assign(previous,1);
        check(name + ": contains current",current.contains(before));
        check(name + ": widening geometry",current.geometrically_equals(expected));
        f.same(name + ": previous preserved",saved,previous);
    }
});
')

m4_define(`ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_code', `
run(() -> {
    String name = "ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        boolean grid="@CONSTRAINER@".equals("congruence");
        @TOPOLOGY@@CLASS@ current=grid ? f.grid(1,congruence(x(0),0,1)) : f.make(1,ge(x(0),n(0)),le(x(0),n(10)));
        @TOPOLOGY@@CLASS@ previous=grid ? f.grid(1,congruence(x(0),0,4)) : f.make(1,ge(x(0),n(0)),le(x(0),n(9)));
        @TOPOLOGY@@CLASS@ before=f.copy(current), saved=f.copy(previous), expected=grid ? f.make(1) : f.make(1,ge(x(0),n(0)));
        check(name + ": ascending",current.contains(previous) && !current.equals(previous));
        current.BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign(previous);
        check(name + ": contains current",current.contains(before));
        check(name + ": widening geometry",current.geometrically_equals(expected));
        f.same(name + ": previous preserved",saved,previous);
        if ("@A_DISJUNCT_WIDEN@".equals("CC76")) {
            @TOPOLOGY@@CLASS@ fixed=f.make(1,le(x(0),n(-4))), limit=f.make(1,ge(x(0),n(0))), prior=f.point(0);
            limit.upper_bound_assign(fixed);
            prior.upper_bound_assign(fixed);
            boolean stable=false;
            for (int step=1; step<=12 && !stable; ++step) {
                @TOPOLOGY@@CLASS@ next=f.copy(prior), input=f.make(1,ge(x(0),n(0)),le(x(0),n(step))), old=f.copy(prior);
                next.upper_bound_assign(input);
                @TOPOLOGY@@CLASS@ candidate=f.copy(next);
                next.BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign(prior);
                check(name + ": history coverage",next.contains(candidate) && next.OK());
                f.same(name + ": history operand preserved",old,prior);
                stable=next.geometrically_equals(prior);
                prior=next;
            }
            check(name + ": finite stabilization",stable);
            check(name + ": stabilized future coverage",prior.geometrically_covers(limit));
        }
    }
});
')

m4_define(`ppl_@CLASS@_string_code', `
run(() -> {
    String name = "ppl_@CLASS@_string";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.point(2), before=f.copy(domain);
        String text=domain.toString();
        check(name + ": nonempty representation",text!=null && !text.isEmpty());
        f.same(name + ": input preserved",before,domain);
    }
});
');

m4_define(`ppl_@CLASS@_@MEMBYTES@_code', `
run(() -> {
    String name = "ppl_@CLASS@_@MEMBYTES@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.point(2), before=f.copy(domain);
        long external=domain.external_memory_in_bytes(), total=domain.total_memory_in_bytes();
        check(name,total>0 && external>=0 && total>=external);
        f.same(name + ": input preserved",before,domain);
    }
});
');

m4_define(`ppl_@CLASS@_ascii_dump_code', `
run(() -> {
    String name = "ppl_@CLASS@_ascii_dump";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.point(2), before=f.copy(domain);
        String text=domain.ascii_dump();
        check(name + ": nonempty representation",text!=null && !text.isEmpty());
        f.same(name + ": input preserved",before,domain);
    }
});
');

m4_define(`ppl_@CLASS@_linear_@PARTITION@_code', `
run(() -> {
    String name = "ppl_@CLASS@_linear_@PARTITION@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        try(Fixture<Pointset_Powerset_NNC_Polyhedron> sets=new Fixture<Pointset_Powerset_NNC_Polyhedron>(Pointset_Powerset_NNC_Polyhedron.class)) {
            @TOPOLOGY@@CLASS@[] left={f.make(1,ge(x(0),n(2)),le(x(0),n(6))),f.make(1,ge(x(0),n(1)),le(x(0),n(3))),f.point(6),f.point(2),f.point(2)};
            @TOPOLOGY@@CLASS@[] right={f.make(1,ge(x(0),n(0)),le(x(0),n(4))),f.make(1,ge(x(0),n(0)),le(x(0),n(4))),f.point(2),f.point(2),f.element(1,Degenerate_Element.EMPTY)};
            @TOPOLOGY@@CLASS@[] intersection={f.make(1,ge(x(0),n(2)),le(x(0),n(4))),f.make(1,ge(x(0),n(1)),le(x(0),n(3))),f.element(1,Degenerate_Element.EMPTY),f.point(2),f.element(1,Degenerate_Element.EMPTY)};
            for(int i=0;i<left.length;i++) {
                @TOPOLOGY@@CLASS@ a=f.copy(left[i]), b=f.copy(right[i]);
                Pair<@TOPOLOGY@@CLASS@,Pointset_Powerset_NNC_Polyhedron> result=@TOPOLOGY@@CLASS@.linear_@PARTITION@(left[i],right[i]);
                f.own(result.getFirst()); sets.own(result.getSecond());
                f.same(name + ": intersection",intersection[i],result.getFirst());
                Pointset_Powerset_NNC_Polyhedron expected=sets.element(1,Degenerate_Element.EMPTY);
                int count=0;
                if(i<2) { expected.upper_bound_assign(sets.make(1,ge(x(0),n(0)),lt(x(0),n(i==0 ? 2 : 1)))); count++; }
                if(i==1) { expected.upper_bound_assign(sets.make(1,gt(x(0),n(3)),le(x(0),n(4)))); count++; }
                if(i==2) { expected.upper_bound_assign(sets.point(2)); count++; }
                check(name + ": remainder",result.getSecond().geometrically_equals(expected));
                result.getSecond().omega_reduce(); check(name + ": remainder count",result.getSecond().size()==count);
                f.same(name + ": first preserved",a,left[i]); f.same(name + ": second preserved",b,right[i]);
            }
        }
    }
});
')



m4_define(`ppl_@CLASS@_@BEGINEND@_iterator_code', `
run(() -> {
    String name = "ppl_@CLASS@_@BEGINEND@_iterator";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.set(0,2,4), empty=f.set();
        @CLASS@_Iterator cursor=domain.@BEGINEND@_iterator(), first=domain.begin_iterator(), end=domain.end_iterator();
        @CLASS@_Iterator emptyFirst=empty.begin_iterator(), emptyEnd=empty.end_iterator();
        try {
            check(name + ": position",cursor.equals("@BEGINEND@".equals("begin") ? first : end));
            check(name + ": nonempty",!first.equals(end)); check(name + ": empty",emptyFirst.equals(emptyEnd));
            check(name + ": owner preserved",domain.geometrically_equals(f.set(0,2,4)) && domain.size()==3);
        } finally { release(cursor,first,end,emptyFirst,emptyEnd); }
    }
});
')

m4_define(`ppl_@CLASS@_@INCDEC@_iterator_code', `
run(() -> {
    String name = "ppl_@CLASS@_@INCDEC@_iterator";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.set(0,2,4);
        boolean increment="@INCDEC@".equals("increment");
        @CLASS@_Iterator cursor=increment ? domain.begin_iterator() : domain.end_iterator();
        @CLASS@_Iterator boundary=increment ? domain.end_iterator() : domain.begin_iterator();
        try {
            for(int step=1;step<=3;step++) {
                @CLASS@_Iterator before=new @CLASS@_Iterator(cursor);
                try { cursor.@A_INCDEC@(); check(name + ": moved",!cursor.equals(before)); }
                finally { before.free(); }
                check(name + ": intermediate",cursor.equals(boundary)==(step==3));
            }
            check(name + ": owner preserved",domain.geometrically_equals(f.set(0,2,4)) && domain.size()==3);
        } finally { release(cursor,boundary); }
    }
});
')

m4_define(`ppl_@CLASS@_get_disjunct_code', `
run(() -> {
    String name = "ppl_@CLASS@_get_disjunct";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.set(0,2,4);
        @CLASS@_Iterator cursor=domain.begin_iterator(), end=domain.end_iterator();
        java.util.List<Integer> order=new java.util.ArrayList<Integer>();
        try(Fixture<@DISJUNCT_TOPOLOGY@@DISJUNCT@> body=new Fixture<@DISJUNCT_TOPOLOGY@@DISJUNCT@>(@DISJUNCT_TOPOLOGY@@DISJUNCT@.class)) {
            for(int step=0;step<3;step++) {
                check(name + ": valid position",!cursor.equals(end));
                @DISJUNCT_TOPOLOGY@@DISJUNCT@ disjunct=body.own(cursor.get_disjunct());
                int matched=-1;
                for(int value:new int[] {0,2,4}) if(disjunct.equals(body.point(value))) { check(name + ": unique match",matched==-1); matched=value; }
                check(name + ": expected distinct disjunct",matched>=0 && !order.contains(matched));
                order.add(matched); check(name + ": body valid",disjunct.OK()); cursor.next();
            }
            check(name + ": end",cursor.equals(end));
            @CLASS@_Iterator middle=domain.begin_iterator(); middle.next();
            @CLASS@_Iterator after=new @CLASS@_Iterator(middle); after.next();
            try { domain.drop_disjuncts(middle,after); }
            finally { release(middle,after); }
            check(name + ": exact partial survivors",domain.geometrically_equals(f.set(order.get(0),order.get(2))) && domain.size()==2);
        } finally { release(cursor,end); }
    }
});
')

m4_define(`ppl_new_@CLASS@_iterator_from_iterator_code', `
run(() -> {
    String name = "ppl_new_@CLASS@_iterator_from_iterator";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.set(0,2,4);
        @CLASS@_Iterator first=domain.begin_iterator(), duplicate=new @CLASS@_Iterator(first), begin=domain.begin_iterator();
        try {
            check(name + ": copied position",first.equals(duplicate)); duplicate.next();
            check(name + ": independent",!first.equals(duplicate)); check(name + ": source preserved",first.equals(begin));
        } finally { release(first,duplicate,begin); }
    }
});
')

m4_define(`ppl_@CLASS@_drop_disjunct_code', `
run(() -> {
    String name = "ppl_@CLASS@_drop_disjunct";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.set(0,2,4);
        @CLASS@_Iterator cursor=domain.begin_iterator(), alias=cursor, end=domain.end_iterator();
        try {
            for(int size=3;size>0;size--) {
                @CLASS@_Iterator returned=domain.drop_disjunct(cursor), begin=domain.begin_iterator();
                try {
                    check(name + ": reference identity",returned==cursor && returned==alias);
                    check(name + ": size",domain.size()==size-1);
                    check(name + ": successor",cursor.equals(begin));
                } finally { begin.free(); }
            }
            @CLASS@_Iterator freshEnd=domain.end_iterator();
            try { check(name + ": empty endpoint",cursor.equals(freshEnd) && domain.is_empty()); }
            finally { freshEnd.free(); }
        } finally { release(cursor,end); }
    }
});
')

m4_define(`ppl_@CLASS@_add_disjunct_code', `
run(() -> {
    String name = "ppl_@CLASS@_add_disjunct";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.set();
        try(Fixture<@DISJUNCT_TOPOLOGY@@DISJUNCT@> body=new Fixture<@DISJUNCT_TOPOLOGY@@DISJUNCT@>(@DISJUNCT_TOPOLOGY@@DISJUNCT@.class)) {
            @DISJUNCT_TOPOLOGY@@DISJUNCT@ disjunct=body.point(4);
            domain.add_disjunct(disjunct); check(name + ": insertion",domain.geometrically_equals(f.point(4)) && domain.size()==1);
            disjunct.affine_image(new Variable(0),n(6),new Coefficient(1));
            check(name + ": copied body",domain.geometrically_equals(f.point(4)) && domain.size()==1);
        }
    }
});
');

m4_define(`ppl_@CLASS@_iterator_equals_iterator_code', `
run(() -> {
    String name = "ppl_@CLASS@_iterator_equals_iterator";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.set(0,2,4);
        @CLASS@_Iterator first=domain.begin_iterator(), duplicate=domain.begin_iterator(), end=domain.end_iterator();
        try { check(name + ": same",first.equals(duplicate)); check(name + ": different",!first.equals(end)); }
        finally { release(first,duplicate,end); }
    }
});
')

m4_define(`ppl_free_@CLASS@_code', `
run(() -> {
    String name = "ppl_free_@CLASS@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ original=new @TOPOLOGY@@CLASS@(1,Degenerate_Element.UNIVERSE);
        original.refine_with_constraint(eq(x(0),n(2)));
        @TOPOLOGY@@CLASS@ independent=f.own(new @TOPOLOGY@@CLASS@(original));
        original.free();
        f.same(name + ": copy survives source release",f.point(2),independent);
        independent.affine_image(new Variable(0),n(4),new Coefficient(1));
        f.same(name + ": surviving copy remains mutable",f.point(4),independent);
    }
});
')





m4_divert`'dnl

m4_define(`m4_java_constraint_point_system', `
Constraint_System rows = new Constraint_System();
        rows.add(eq(x(0),n(2))); rows.add(eq(x(1),n(4)));
')

m4_define(`m4_java_congruence_point_system', `
Congruence_System rows = new Congruence_System();
        rows.add(congruence(x(0),2,0)); rows.add(congruence(x(1),4,0));
')

m4_define(`m4_java_generator_point_system', `
Generator_System rows = new Generator_System();
        rows.add(Generator.point(times(2,x(0)).sum(times(4,x(1))),new Coefficient(1)));
')

m4_define(`m4_java_grid_generator_point_system', `
Grid_Generator_System rows = new Grid_Generator_System();
        rows.add(Grid_Generator.grid_point(times(2,x(0)).sum(times(4,x(1))),new Coefficient(1)));
')

m4_define(`m4_java_relation_constraint_test', `
run(() -> {
    String name = "ppl_@CLASS@_relation_with_constraint";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ p=f.point(2), before=f.copy(p);
        relation(name,p.relation_with(eq(x(0),n(2))),12);
        relation(name,p.relation_with(ge(x(0),n(1))),4);
        relation(name,p.relation_with(ge(x(0),n(3))),1);
        relation(name,f.make(1).relation_with(ge(x(0),n(2))),"@CLASS@".contains("Product_") ? 0 : 2);
        f.same(name + ": input preserved",before,p);
    }
});
')

m4_define(`m4_java_relation_congruence_test', `
run(() -> {
    String name = "ppl_@CLASS@_relation_with_congruence";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ p=f.point(2), before=f.copy(p);
        relation(name,p.relation_with(congruence(x(0),2,0)),12);
        relation(name,p.relation_with(congruence(x(0),0,2)),"@CONSTRAINER@".equals("congruence") ? 4 : 12);
        relation(name,f.point(3).relation_with(congruence(x(0),0,2)),1);
        relation(name,f.make(1).relation_with(congruence(x(0),0,2)),"@CLASS@".contains("Product_") ? 0 : 2);
        f.same(name + ": input preserved",before,p);
    }
});
')

m4_define(`m4_java_relation_generator_test', `
run(() -> {
    String name = "ppl_@CLASS@_relation_with_generator";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ p=f.point(2), before=f.copy(p);
        @TOPOLOGY@@CLASS@ plane=f.make(2,eq(x(0),n(2)));
        relation(name,plane.relation_with(Generator.point(times(2,x(0)),new Coefficient(1))),1);
        relation(name,plane.relation_with(Generator.point(times(3,x(0)),new Coefficient(1))),0);
        relation(name,plane.relation_with(Generator.ray(x(1))),1);
        relation(name,plane.relation_with(Generator.ray(x(0))),0);
        relation(name,plane.relation_with(Generator.line(x(1))),1);
        relation(name,plane.relation_with(Generator.line(x(0))),0);
        f.same(name + ": input preserved",before,p);
    }
});
')

m4_define(`m4_java_relation_grid_generator_test', `
run(() -> {
    String name = "ppl_@CLASS@_relation_with_grid_generator";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ p=f.point(2), before=f.copy(p);
        @TOPOLOGY@@CLASS@ plane=f.make(2,eq(x(0),n(2)));
        relation(name,plane.relation_with(Grid_Generator.grid_point(times(2,x(0)),new Coefficient(1))),1);
        relation(name,plane.relation_with(Grid_Generator.grid_point(times(3,x(0)),new Coefficient(1))),0);
        relation(name,plane.relation_with(Grid_Generator.parameter(x(1),new Coefficient(1))),1);
        relation(name,plane.relation_with(Grid_Generator.parameter(x(0),new Coefficient(1))),0);
        relation(name,plane.relation_with(Grid_Generator.grid_line(x(1))),1);
        relation(name,plane.relation_with(Grid_Generator.grid_line(x(0))),0);
        f.same(name + ": input preserved",before,p);
    }
});
')

m4_define(`ppl_@CLASS@_frequency_code', `
run(() -> {
    String name = "ppl_@CLASS@_frequency";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.point(2), before=f.copy(domain);
        Coefficient fn=new Coefficient(0),fd=new Coefficient(1),vn=new Coefficient(0),vd=new Coefficient(1);
        check(name,domain.frequency(times(3,x(0)).sum(n(1)),fn,fd,vn,vd));
        rational(name + ": frequency",fn,fd,0,1); rational(name + ": value",vn,vd,7,1);
        f.same(name + ": input preserved",before,domain);
        check(name + ": continuous",!f.make(1).frequency(x(0),fn,fd,vn,vd));
        check(name + ": empty",!f.element(1,Degenerate_Element.EMPTY).frequency(x(0),fn,fd,vn,vd));
        if("@CONSTRAINER@".equals("congruence")) {
            @TOPOLOGY@@CLASS@ grid=f.grid(1,congruence(x(0),0,2));
            check(name + ": periodic",grid.frequency(times(3,x(0)).sum(n(1)),fn,fd,vn,vd));
            rational(name + ": period",fn,fd,6,1); rational(name + ": residue",vn,vd,1,1);
        }
    }
});
')

m4_define(`m4_java_add_constraint_test', `
run(() -> {
    String name = "ppl_@CLASS@_add_constraint";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(1),n(4)));
        domain.add_constraint(eq(x(0),n(2)));
        f.same(name,f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`m4_java_add_congruence_test', `
run(() -> {
    String name = "ppl_@CLASS@_add_congruence";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(1),n(4)));
        domain.add_congruence(congruence(x(0),2,0));
        f.same(name,f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`m4_java_add_generator_test', `
run(() -> {
    String name = "ppl_@CLASS@_add_generator";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.element(2,Degenerate_Element.EMPTY);
        domain.add_generator(Generator.point(times(2,x(0)).sum(times(4,x(1))),new Coefficient(1)));
        f.same(name,f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`m4_java_add_grid_generator_test', `
run(() -> {
    String name = "ppl_@CLASS@_add_grid_generator";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.element(2,Degenerate_Element.EMPTY);
        domain.add_grid_generator(Grid_Generator.grid_point(times(2,x(0)).sum(times(4,x(1))),new Coefficient(1)));
        f.same(name,f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`m4_java_add_constraints_test', `
run(() -> {
    String name = "ppl_@CLASS@_add_constraints";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(1),n(4)));
        Constraint_System rows=new Constraint_System(); rows.add(eq(x(0),n(2)));
        domain.add_constraints(rows);
        f.same(name,f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`m4_java_add_congruences_test', `
run(() -> {
    String name = "ppl_@CLASS@_add_congruences";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(1),n(4)));
        Congruence_System rows=new Congruence_System(); rows.add(congruence(x(0),2,0));
        domain.add_congruences(rows);
        f.same(name,f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`m4_java_add_generators_test', `
run(() -> {
    String name = "ppl_@CLASS@_add_generators";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.element(2,Degenerate_Element.EMPTY);
        Generator_System rows=new Generator_System(); rows.add(Generator.point(times(2,x(0)).sum(times(4,x(1))),new Coefficient(1)));
        domain.add_generators(rows);
        f.same(name,f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`m4_java_add_grid_generators_test', `
run(() -> {
    String name = "ppl_@CLASS@_add_grid_generators";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.element(2,Degenerate_Element.EMPTY);
        Grid_Generator_System rows=new Grid_Generator_System(); rows.add(Grid_Generator.grid_point(times(2,x(0)).sum(times(4,x(1))),new Coefficient(1)));
        domain.add_grid_generators(rows);
        f.same(name,f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`m4_java_refine_with_constraint_test', `
run(() -> {
    String name = "ppl_@CLASS@_refine_with_constraint";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(1),n(4)));
        domain.refine_with_constraint(eq(x(0),n(2)));
        f.same(name,f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`m4_java_refine_with_congruence_test', `
run(() -> {
    String name = "ppl_@CLASS@_refine_with_congruence";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(1),n(4)));
        domain.refine_with_congruence(congruence(x(0),2,0));
        f.same(name,f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`m4_java_refine_with_constraints_test', `
run(() -> {
    String name = "ppl_@CLASS@_refine_with_constraints";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(1),n(4)));
        Constraint_System rows=new Constraint_System(); rows.add(eq(x(0),n(2)));
        domain.refine_with_constraints(rows);
        f.same(name,f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`m4_java_refine_with_congruences_test', `
run(() -> {
    String name = "ppl_@CLASS@_refine_with_congruences";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(1),n(4)));
        Congruence_System rows=new Congruence_System(); rows.add(congruence(x(0),2,0));
        domain.refine_with_congruences(rows);
        f.same(name,f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),domain);
    }
});
')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code', `
run(() -> {
    String name = "ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        for(boolean decreasing:new boolean[] {true,false}) {
            @TOPOLOGY@@CLASS@ transition=f.make(2,eq(x(0),n(decreasing ? 1 : 2)),eq(x(1),n(2)));
            @TOPOLOGY@@CLASS@ saved=f.copy(transition);
            check(name,Termination.termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@(transition)==decreasing);
            f.same(name + ": transition preserved",saved,transition);
        }
    }
});
')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code', `
run(() -> {
    String name = "ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        for(boolean decreasing:new boolean[] {true,false}) {
            @TOPOLOGY@@CLASS@ transition=f.make(2,eq(x(0),n(decreasing ? 1 : 2)),eq(x(1),n(2)));
            @TOPOLOGY@@CLASS@ saved=f.copy(transition);
            Generator witness=Generator.point(x(0),new Coefficient(1));
            boolean exists=Termination.one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@(transition,witness);
            check(name,exists==decreasing);
            if(exists) {
                check(name + ": witness kind",witness.type()==Generator_Type.POINT);
                java.math.BigInteger slope=coefficient(witness.linear_expression(),0), constant=coefficient(witness.linear_expression(),1), divisor=witness.divisor().getBigInteger();
                check(name + ": divisor",divisor.signum()>0); check(name + ": decrease",slope.signum()>0);
                if("@TERMINATION_ID@".equals("MS")) {
                    check(name + ": unit decrease",slope.compareTo(divisor)>=0);
                    check(name + ": nonnegative before",slope.multiply(java.math.BigInteger.valueOf(2)).add(constant).signum()>=0);
                }
            }
            f.same(name + ": transition preserved",saved,transition);
        }
    }
});
')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code', `
run(() -> {
    String name = "ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ transition=f.make(2,eq(x(0),n(1)),eq(x(1),n(2))), saved=f.copy(transition);
        Polyhedron result="@TERMINATION_ID@".equals("MS") ? new C_Polyhedron(0,Degenerate_Element.EMPTY) : new NNC_Polyhedron(0,Degenerate_Element.EMPTY);
        Polyhedron expected="@TERMINATION_ID@".equals("MS") ? new C_Polyhedron(2,Degenerate_Element.UNIVERSE) : new NNC_Polyhedron(2,Degenerate_Element.UNIVERSE);
        try {
            Termination.all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@(transition,result);
            if("@TERMINATION_ID@".equals("MS")) {
                expected.refine_with_constraint(ge(x(0),n(1))); expected.refine_with_constraint(ge(times(2,x(0)).sum(x(1)),n(0)));
            } else expected.refine_with_constraint(gt(x(0),n(0)));
            check(name,result.equals(expected) && result.OK());
        } finally { release(result,expected); }
        f.same(name + ": transition preserved",saved,transition);
    }
});
')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_code', `
run(() -> {
    String name = "ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ transition=f.make(2,eq(x(0),n(1)),eq(x(1),n(2))), saved=f.copy(transition);
        try(Fixture<C_Polyhedron> poly=new Fixture<C_Polyhedron>(C_Polyhedron.class)) {
            C_Polyhedron decreasing=poly.element(0,Degenerate_Element.EMPTY), bounded=poly.element(0,Degenerate_Element.EMPTY);
            Termination.all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@(transition,decreasing,bounded);
            poly.same(name + ": decreasing space",poly.make(2,ge(x(0),n(1))),decreasing);
            poly.same(name + ": bounded space",poly.make(2,ge(times(2,x(0)).sum(x(1)),n(0))),bounded);
        }
        f.same(name + ": transition preserved",saved,transition);
    }
});
')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code', `
run(() -> {
    String name = "ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        for(boolean decreasing:new boolean[] {true,false}) {
            @TOPOLOGY@@CLASS@ before=f.point(2);
            @TOPOLOGY@@CLASS@ transition=f.make(2,eq(x(0),n(decreasing ? 1 : 2)));
            @TOPOLOGY@@CLASS@ saved=f.copy(transition);
            check(name,Termination.termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2(before,transition)==decreasing);
            f.same(name + ": transition preserved",saved,transition); f.same(name + ": before preserved",f.point(2),before);
        }
    }
});
')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code', `
run(() -> {
    String name = "ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        for(boolean decreasing:new boolean[] {true,false}) {
            @TOPOLOGY@@CLASS@ before=f.point(2);
            @TOPOLOGY@@CLASS@ transition=f.make(2,eq(x(0),n(decreasing ? 1 : 2)));
            @TOPOLOGY@@CLASS@ saved=f.copy(transition);
            Generator witness=Generator.point(x(0),new Coefficient(1));
            boolean exists=Termination.one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2(before,transition,witness);
            check(name,exists==decreasing);
            if(exists) {
                check(name + ": witness kind",witness.type()==Generator_Type.POINT);
                java.math.BigInteger slope=coefficient(witness.linear_expression(),0), constant=coefficient(witness.linear_expression(),1), divisor=witness.divisor().getBigInteger();
                check(name + ": divisor",divisor.signum()>0); check(name + ": decrease",slope.signum()>0);
                if("@TERMINATION_ID@".equals("MS")) {
                    check(name + ": unit decrease",slope.compareTo(divisor)>=0);
                    check(name + ": nonnegative before",slope.multiply(java.math.BigInteger.valueOf(2)).add(constant).signum()>=0);
                }
            }
            f.same(name + ": transition preserved",saved,transition); f.same(name + ": before preserved",f.point(2),before);
        }
    }
});
')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code', `
run(() -> {
    String name = "ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ before=f.point(2), transition=f.make(2,eq(x(0),n(1))), saved=f.copy(transition);
        Polyhedron result="@TERMINATION_ID@".equals("MS") ? new C_Polyhedron(0,Degenerate_Element.EMPTY) : new NNC_Polyhedron(0,Degenerate_Element.EMPTY);
        Polyhedron expected="@TERMINATION_ID@".equals("MS") ? new C_Polyhedron(2,Degenerate_Element.UNIVERSE) : new NNC_Polyhedron(2,Degenerate_Element.UNIVERSE);
        try {
            Termination.all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2(before,transition,result);
            if("@TERMINATION_ID@".equals("MS")) {
                expected.refine_with_constraint(ge(x(0),n(1))); expected.refine_with_constraint(ge(times(2,x(0)).sum(x(1)),n(0)));
            } else expected.refine_with_constraint(gt(x(0),n(0)));
            check(name,result.equals(expected) && result.OK());
        } finally { release(result,expected); }
        f.same(name + ": transition preserved",saved,transition); f.same(name + ": before preserved",f.point(2),before);
    }
});
')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2_code', `
run(() -> {
    String name = "ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ before=f.point(2), transition=f.make(2,eq(x(0),n(1))), saved=f.copy(transition);
        try(Fixture<C_Polyhedron> poly=new Fixture<C_Polyhedron>(C_Polyhedron.class)) {
            C_Polyhedron decreasing=poly.element(0,Degenerate_Element.EMPTY), bounded=poly.element(0,Degenerate_Element.EMPTY);
            Termination.all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2(before,transition,decreasing,bounded);
            poly.same(name + ": decreasing space",poly.make(2,ge(x(0),n(1))),decreasing);
            poly.same(name + ": bounded space",poly.make(2,ge(times(2,x(0)).sum(x(1)),n(0))),bounded);
        }
        f.same(name + ": transition preserved",saved,transition); f.same(name + ": before preserved",f.point(2),before);
    }
});
')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_code', `
run(() -> {
    String name = "ppl_@CLASS@_drop_some_non_integer_points";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.point(2);
        domain.drop_some_non_integer_points(Complexity_Class.ANY_COMPLEXITY);
        f.same(name + ": integer preserved",f.point(2),domain);
        if(exact_halves("@CLASS@")) {
            @TOPOLOGY@@CLASS@ half=f.make(2,eq(times(2,x(0)),n(1)),eq(x(1),n(4)));
            half.drop_some_non_integer_points(Complexity_Class.ANY_COMPLEXITY);
            f.same(name + ": fractional singleton removed",f.element(2,Degenerate_Element.EMPTY),half);
        }
    }
});
')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_2_code', `
run(() -> {
    String name = "ppl_@CLASS@_drop_some_non_integer_points_2";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.point(2);
        Variables_Set dimensions=new Variables_Set(); dimensions.add(new Variable(0));
        domain.drop_some_non_integer_points(dimensions,Complexity_Class.ANY_COMPLEXITY);
        f.same(name + ": integer preserved",f.point(2),domain);
        if(exact_halves("@CLASS@")) {
            @TOPOLOGY@@CLASS@ half=f.make(2,eq(times(2,x(0)),n(1)),eq(x(1),n(4)));
            half.drop_some_non_integer_points(dimensions,Complexity_Class.ANY_COMPLEXITY);
            f.same(name + ": fractional singleton removed",f.element(2,Degenerate_Element.EMPTY),half);
        }
    }
});
')

m4_define(`ppl_@CLASS@_wrap_assign_code', `
run(() -> {
    String name = "ppl_@CLASS@_wrap_assign";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(2,eq(x(0),n(10)),eq(x(1),n(4))), before=f.copy(domain);
        Variables_Set dimensions=new Variables_Set();
        domain.wrap_assign(dimensions,Bounded_Integer_Type_Width.BITS_8,Bounded_Integer_Type_Representation.UNSIGNED,
            Bounded_Integer_Type_Overflow.OVERFLOW_WRAPS,new Constraint_System(),16,true);
        f.same(name + ": empty selection",before,domain);
        dimensions.add(new Variable(0));
        @TOPOLOGY@@CLASS@ empty=f.element(2,Degenerate_Element.EMPTY);
        empty.wrap_assign(dimensions,Bounded_Integer_Type_Width.BITS_8,Bounded_Integer_Type_Representation.UNSIGNED,
            Bounded_Integer_Type_Overflow.OVERFLOW_WRAPS,new Constraint_System(),16,true);
        f.same(name + ": empty domain",f.element(2,Degenerate_Element.EMPTY),empty);
        Variables_Set outside=new Variables_Set(); outside.add(new Variable(2));
        boolean invalid=false;
        try {
            domain.wrap_assign(outside,Bounded_Integer_Type_Width.BITS_8,Bounded_Integer_Type_Representation.UNSIGNED,
                Bounded_Integer_Type_Overflow.OVERFLOW_WRAPS,new Constraint_System(),16,true);
        }
        catch (Invalid_Argument_Exception e) { invalid=true; }
        check(name + ": invalid dimension rejected",invalid);
        f.same(name + ": rejected dimension preserves input",before,domain);

        // Generic wrapping constructs 256 in Coefficient before value updates.
        // Boxes use unbounded limits. Native arithmetic must stay within range.
        int bits=Coefficient.bits();
        boolean narrow=bits>0 && bits<10;
        boolean box="@CLASS@".endsWith("_Box");
        boolean checked=m4_ifdef(`m4_test_checked_coefficients', `m4_test_checked_coefficients', `false');
        if (!narrow || box || checked) {
            boolean overflow=false;
            try {
                domain.wrap_assign(dimensions,Bounded_Integer_Type_Width.BITS_8,Bounded_Integer_Type_Representation.UNSIGNED,
                    Bounded_Integer_Type_Overflow.OVERFLOW_WRAPS,new Constraint_System(),16,true);
            }
            catch (Overflow_Error_Exception e) { overflow=true; }
            check(name + ": exact arithmetic outcome",overflow==(narrow && !box));
            f.same(name + ": representable value or early overflow",before,domain);
        }
        // Both the literal input 258 and the generic limit 256 must fit.
        if (!narrow && exact_halves("@CLASS@")) {
            @TOPOLOGY@@CLASS@ wrapped=f.make(2,eq(x(0),n(258)),eq(x(1),n(4)));
            wrapped.wrap_assign(dimensions,Bounded_Integer_Type_Width.BITS_8,Bounded_Integer_Type_Representation.UNSIGNED,
                Bounded_Integer_Type_Overflow.OVERFLOW_WRAPS,new Constraint_System(),16,true);
            f.same(name + ": wrap and frame",f.make(2,eq(x(0),n(2)),eq(x(1),n(4))),wrapped);
        }
    }
});
')

m4_define(`m4_java_topological_closure_assign_test', `
run(() -> {
    String name = "ppl_@CLASS@_topological_closure_assign";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.make(1), empty=f.element(1,Degenerate_Element.EMPTY);
        domain.topological_closure_assign(); empty.topological_closure_assign();
        f.same(name + ": universe",f.make(1),domain); f.same(name + ": empty",f.element(1,Degenerate_Element.EMPTY),empty);
        if(strict_boundaries("@TOPOLOGY@@CLASS@")) {
            @TOPOLOGY@@CLASS@ open=f.make(1,gt(x(0),n(1)),lt(x(0),n(4)));
            open.topological_closure_assign(); f.same(name + ": endpoints",f.make(1,ge(x(0),n(1)),le(x(0),n(4))),open);
        }
    }
});
')

m4_define(`m4_java_omega_reduce_test', `
run(() -> {
    String name = "ppl_@CLASS@_omega_reduce";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.set(2,4);
        domain.affine_image(new Variable(0),n(6),new Coefficient(1));
        domain.omega_reduce(); check(name + ": redundant disjuncts removed",domain.size()==1);
        check(name + ": geometry",domain.geometrically_equals(f.point(6)));
    }
});
')

m4_define(`m4_java_pairwise_reduce_test', `
run(() -> {
    String name = "ppl_@CLASS@_pairwise_reduce";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        boolean grid="@CONSTRAINER@".equals("congruence");
        @TOPOLOGY@@CLASS@ left=grid ? f.grid(1,congruence(x(0),0,2)) : f.make(1,ge(x(0),n(1)),le(x(0),n(2)));
        @TOPOLOGY@@CLASS@ right=grid ? f.grid(1,congruence(x(0),1,2)) : f.make(1,ge(x(0),n(2)),le(x(0),n(4)));
        @TOPOLOGY@@CLASS@ saved=f.copy(right), expected=grid ? f.grid(1,congruence(x(0),0,1)) : f.make(1,ge(x(0),n(1)),le(x(0),n(4)));
        left.upper_bound_assign(right); left.pairwise_reduce();
        check(name + ": pair merged",left.size()==1); check(name + ": exact union",left.geometrically_equals(expected));
        f.same(name + ": right preserved",saved,right);
    }
});
')

m4_define(`ppl_@CLASS@_drop_disjuncts_code', `
run(() -> {
    String name = "ppl_@CLASS@_drop_disjuncts";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ domain=f.set(0,2,4);
        @CLASS@_Iterator first=domain.begin_iterator(), last=domain.end_iterator();
        try {
            domain.drop_disjuncts(first,first);
            check(name + ": empty range",domain.geometrically_equals(f.set(0,2,4)) && domain.size()==3);
            release(first,last);
            first=domain.begin_iterator(); last=domain.end_iterator();
            domain.drop_disjuncts(first,last);
            check(name + ": full range",domain.is_empty() && domain.size()==0);
        } finally { release(first,last); }
    }
});
')

m4_define(`ppl_@CLASS@_approximate_@PARTITION@_code', `
run(() -> {
    String name = "ppl_@CLASS@_approximate_@PARTITION@";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        try(Fixture<Pointset_Powerset_Grid> sets=new Fixture<Pointset_Powerset_Grid>(Pointset_Powerset_Grid.class)) {
            @TOPOLOGY@@CLASS@[] left={f.grid(1,congruence(x(0),0,2)),f.grid(1,congruence(x(0),0,2)),f.point(0),f.grid(1,congruence(x(0),0,1)),f.point(2)};
            @TOPOLOGY@@CLASS@[] right={f.grid(1,congruence(x(0),0,1)),f.grid(1,congruence(x(0),1,2)),f.grid(1,congruence(x(0),0,1)),f.grid(1,congruence(x(0),0,1)),f.element(1,Degenerate_Element.EMPTY)};
            @TOPOLOGY@@CLASS@[] intersection={f.grid(1,congruence(x(0),0,2)),f.element(1,Degenerate_Element.EMPTY),f.point(0),f.grid(1,congruence(x(0),0,1)),f.element(1,Degenerate_Element.EMPTY)};
            for(int i=0;i<left.length;i++) {
                @TOPOLOGY@@CLASS@ a=f.copy(left[i]), b=f.copy(right[i]); By_Reference<Boolean> finite=new By_Reference<Boolean>(i==2);
                Pair<@TOPOLOGY@@CLASS@,Pointset_Powerset_Grid> result=@CLASS@.approximate_@PARTITION@(left[i],right[i],finite);
                f.own(result.getFirst()); sets.own(result.getSecond());
                check(name + ": finite flag",finite.get()==(i!=2)); f.same(name + ": intersection",intersection[i],result.getFirst());
                Pointset_Powerset_Grid expected=i<2 ? sets.grid(1,congruence(x(0),1,2)) : i==2 ? sets.grid(1,congruence(x(0),0,1)) : sets.element(1,Degenerate_Element.EMPTY);
                check(name + ": remainder geometry",result.getSecond().geometrically_equals(expected));
                result.getSecond().omega_reduce(); check(name + ": remainder size",result.getSecond().size()==(i<3 ? 1 : 0));
                f.same(name + ": first preserved",a,left[i]); f.same(name + ": second preserved",b,right[i]);
            }
        }
    }
});
')

m4_define(`ppl_C_@CLASS@_HH95_extrapolation_assign_code',
`run(() -> {
    String name = "ppl_C_@CLASS@_HH95_extrapolation_assign";
    try (Fixture<C_@CLASS@> f = new Fixture<C_@CLASS@>(C_@CLASS@.class)) {
        C_@CLASS@ left=f.make(1,ge(x(0),n(0)),le(x(0),n(1))), right=f.point(2);
        left.HH95_extrapolation_assign(right);
        f.same(name,f.make(1,ge(x(0),n(0))),left);
        f.same(name + ": source",f.point(2),right);
        C_@CLASS@ same=f.point(1); same.HH95_extrapolation_assign(same);
        f.same(name + ": self",f.point(1),same);
    }
});

')


m4_define(`ppl_C_@CLASS@_HPW01_extrapolation_assign_code',
`run(() -> {
    String name = "ppl_C_@CLASS@_HPW01_extrapolation_assign";
    try (Fixture<C_@CLASS@> f = new Fixture<C_@CLASS@>(C_@CLASS@.class)) {
        C_@CLASS@ left=f.make(1,ge(x(0),n(0)),le(x(0),n(1))), right=f.point(2);
        left.HPW01_extrapolation_assign(right);
        f.same(name,f.make(1,ge(x(0),n(0))),left);
        f.same(name + ": source",f.point(2),right);
        C_@CLASS@ same=f.point(1); same.HPW01_extrapolation_assign(same);
        f.same(name + ": self",f.point(1),same);
    }
});

')


m4_define(`ppl_C_@CLASS@_refine_with_chvatal_cuts_code',
`run(() -> {
    String name = "ppl_C_@CLASS@_refine_with_chvatal_cuts";
    try (Fixture<C_@CLASS@> f = new Fixture<C_@CLASS@>(C_@CLASS@.class)) {
        C_@CLASS@ ph=f.make(2,ge(x(0).sum(x(1)),n(0)),ge(x(0).subtract(x(1)),n(1)));
        C_@CLASS@ before=f.copy(ph);
        ph.refine_with_chvatal_cuts(0); f.same(name + ": zero budget",before,ph);
        ph.refine_with_chvatal_cuts(1);
        f.same(name,f.make(2,ge(x(0).sum(x(1)),n(0)),ge(x(0).subtract(x(1)),n(1)),ge(x(0),n(1))),ph);
    }
});

')


m4_define(`ppl_@CLASS@_time_elapse_assign_with_generators_code',
`run(() -> {
    String name = "ppl_@CLASS@_time_elapse_assign_with_generators";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ ph=f.make(2,eq(x(0),n(2)),eq(x(1),n(4)));
        Generator_System rates=new Generator_System();
        rates.add(Generator.point(x(0),new Coefficient(1)));
        ph.time_elapse_assign_with_generators(rates);
        f.same(name,f.make(2,ge(x(0),n(2)),eq(x(1),n(4))),ph);
        check(name + ": rates preserved",rates.size()==1);
        ph.time_elapse_assign_with_generators(new Generator_System());
        check(name + ": empty rates",ph.is_empty());
    }
});

')


m4_define(`ppl_@CLASS@_contains_integer_point_in_dimensions_code',
`run(() -> {
    String name = "ppl_@CLASS@_contains_integer_point_in_dimensions";
    try (Fixture<@TOPOLOGY@@CLASS@> f = new Fixture<@TOPOLOGY@@CLASS@>(@TOPOLOGY@@CLASS@.class)) {
        @TOPOLOGY@@CLASS@ ph=f.make(2,eq(times(2,x(0)),n(1)),eq(x(1),n(1)));
        Variables_Set indices=new Variables_Set(); indices.add(new Variable(1));
        check(name + ": selected",ph.contains_integer_point_in_dimensions(indices));
        indices.add(new Variable(0));
        check(name + ": all",!ph.contains_integer_point_in_dimensions(indices));
        check(name + ": real",ph.contains_integer_point_in_dimensions(new Variables_Set()));
        f.same(name + ": source",f.make(2,eq(times(2,x(0)),n(1)),eq(x(1),n(1))),ph);
    }
});

')
