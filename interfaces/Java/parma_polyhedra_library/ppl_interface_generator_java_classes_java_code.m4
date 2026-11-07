dnl  -*- java -*-
m4_divert(-1)

This m4 file contains the code for generating files <CLASS_NAME>.java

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

m4_define(`m4_class_build_cpp_object1_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___
    private native void build_cpp_object(@!BUILD_REPRESENT@_System cs);

')

m4_define(`m4_class_build_cpp_object2_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___
    private native void build_cpp_object(long num_dimensions,
                                         Degenerate_Element kind);

')

m4_define(`m4_class_build_cpp_object3_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___
    private native void build_cpp_object(@FRIEND@ y);

___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___
    private native void build_cpp_object(@FRIEND@ y,
                                         Complexity_Class complexity);

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Creates an independently owned @TOPOLOGY@@CLASS@ with the requested
      dimension and empty/universe value. See \ref Java_Domain_Ownership for
      cleanup.
    */
    public @TOPOLOGY@@CLASS@(long num_dimensions,
			Degenerate_Element kind) {
	build_cpp_object(num_dimensions, kind);
    }

    private @TOPOLOGY@@CLASS@() {
    }

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Creates an independently owned @TOPOLOGY@@CLASS@ from the source
      value. Conversion follows the native approximation and topology rules;
      the source value is preserved.
    */
    public @TOPOLOGY@@CLASS@(@FRIEND@ y) {
        build_cpp_object(y);
    }

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Creates an independently owned @TOPOLOGY@@CLASS@ from the source using
      the supplied complexity policy. The native approximation rules apply
      and the source value is preserved.
    */
    public @TOPOLOGY@@CLASS@(@FRIEND@ y, Complexity_Class complexity) {
        build_cpp_object(y, complexity);
    }

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Creates an owned @TOPOLOGY@@CLASS@ from the supplied @BUILD_REPRESENT@
      system. The native domain determines admitted representations and
      approximation; the Java system is preserved.
    */
    public @TOPOLOGY@@CLASS@(@!BUILD_REPRESENT@_System cs) {
	build_cpp_object(cs);
    }

')

m4_define(`ppl_delete_@CLASS@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Releases the native wrapper resources using the same cleanup as
      free(). Arrange explicit release while the PPL library and thread
      state are still initialized; see \ref Java_Domain_Ownership.
    */
    protected native void finalize();

')

m4_define(`ppl_free_@CLASS@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Releases this wrapper and its owned native storage. A borrowed
      disjunct wrapper releases its view without deleting the disjunct or
      owner. Repeated calls are harmless; see \ref Java_Domain_Ownership.
    */
    public native void free();

')

m4_define(`ppl_@CLASS@_@UB_EXACT@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Attempts @UB_EXACT@ with the second operand. A true result means an
      exact upper bound was obtained; false means exactness was not
      established. The native dimension and topology preconditions apply.
    */
    public native boolean @UB_EXACT@(@TOPOLOGY@@CLASS@ y);

')

m4_define(`ppl_@CLASS@_swap_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Exchanges the two represented values. Each wrapper retains its own
      identity and cleanup obligation. Borrowed-view invalidation follows
      \ref Java_Powerset_Views "powerset iterators and disjunct views".
    */
    public native void swap(@CLASS@ y);

')

m4_define(`ppl_@CLASS@_@DIMENSION@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Returns the @DIMENSION@ of the represented value using the native
      domain convention.
    */
    public native long @DIMENSION@();

')

m4_define(`ppl_@CLASS@_get_@CLASS_REPRESENT@s_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Returns an independent Java @!CLASS_REPRESENT@_System copied from the
      native representation. Editing the returned system does not modify
      this domain object.
    */
    public native @!CLASS_REPRESENT@_System @CLASS_REPRESENT@s();

')

m4_define(`ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Returns an independent Java system containing the native minimized
      @CLASS_REPRESENT@s. Representation and minimization guarantees are
      those of the selected domain.
    */
    public native @!CLASS_REPRESENT@_System minimized_@CLASS_REPRESENT@s();

')

m4_define(`ppl_@CLASS@_relation_with_@RELATION_REPRESENT@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Returns the native relation flags describing the relation to the
      supplied @RELATION_REPRESENT@. Dimension and representation
      preconditions of the native query apply.
    */
    public native Poly_@!A_RELATION_REPRESENT@_Relation relation_with(@!RELATION_REPRESENT@ c);

')

m4_define(`ppl_@CLASS@_@HAS_PROPERTY@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Tests the @HAS_PROPERTY@ property of the represented value using the
      native domain semantics.
    */
    public native boolean @HAS_PROPERTY@();

')

m4_define(`ppl_@CLASS@_@SIMPLIFY@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Applies the native @SIMPLIFY@ operation to this object.
    */
    public native void @SIMPLIFY@();

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimension_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Cylindrifies the set along the selected coordinate while preserving
      the ambient dimension. The coordinate must be in space.
    */
    public native void unconstrain_space_dimension(Variable var);

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimensions_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Cylindrifies the set along the selected coordinates while preserving
      the ambient dimension. Every selected coordinate must be in space.
    */
    public native void
      unconstrain_space_dimensions(Variables_Set vars);

')

m4_define(`ppl_@CLASS@_bounds_from_@ABOVEBELOW@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Tests whether the expression is bounded from @ABOVEBELOW@ using the
      native domain boundedness rules|COMMA| including its empty-set
      convention.
    */
    public native boolean bounds_from_@ABOVEBELOW@(Linear_Expression expr);

')

m4_define(`ppl_@CLASS@_has_@UPPERLOWER@_bound_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Tests for a finite @UPPERLOWER@ bound on the variable. On true writes
      its rational value to the coefficient outputs and its closedness to
      the reference output. On false the outputs are unchanged.
    */
    public native boolean has_@UPPERLOWER@_bound(Variable var,
				   Coefficient bound_n, Coefficient bound_d,
				   By_Reference<Boolean> closed);

')

m4_define(`ppl_@CLASS@_@MAXMIN@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Attempts @MAXMIN@. On true writes the rational result and attainment
      of the actual extremum to the supplied output objects. Native
      approximation guarantees apply. On false outputs are unchanged; see
      \ref Java_Domain_Results.
    */
    public native boolean @MAXMIN@(Linear_Expression expr,
				   Coefficient sup_n, Coefficient sup_d,
				   By_Reference<Boolean> maximum);

')

m4_define(`ppl_@CLASS@_@MAXMIN@_with_point_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Attempts @MAXMIN@ with a witness. On true writes the native extremum
      value and attainment flag|COMMA| and assigns the supplied generator to
      a point or closure point witnessing that result. On false outputs are
      unchanged; see \ref Java_Domain_Results.
    */
    public native boolean @MAXMIN@(Linear_Expression expr,
				   Coefficient sup_n, Coefficient sup_d,
				   By_Reference<Boolean> maximum,
				   Generator point);

')

m4_define(`ppl_@CLASS@_frequency_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      On true writes the frequency and a value as numerator/denominator
      pairs into the supplied coefficient objects. On false no result is
      available and those outputs are unchanged. The native domain frequency
      contract applies.
    */
    public native boolean frequency(Linear_Expression expr,
				    Coefficient freq_n, Coefficient freq_d,
				    Coefficient val_n, Coefficient val_d);

')

m4_define(`ppl_@CLASS@_@COMPARISON@_@CLASS@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Tests the native @COMPARISON@ relation between this value and the
      supplied value|COMMA| in that order. The native dimension and topology
      preconditions apply.
    */
    public native boolean @COMPARISON@(@CLASS@ y);

')

m4_define(`ppl_@CLASS@_equals_@CLASS@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Compares the two represented sets using native domain equality.
    */
    public native boolean equals(@CLASS@ p);

    /*! \brief
      Returns true for object identity|COMMA| or for an object of the same
      Java runtime class with an equal represented value. Returns false for
      null or another runtime class.
    */
    public boolean equals(Object y) {
   if (this == y)
     return true;
   if (y == null || y.getClass() != this.getClass())
     return false;
   return this.equals((@CLASS@) y);
  }
')

m4_define(`ppl_@CLASS@_hashcode_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Returns the native hash code of the represented value. Its value can
      change when this object is modified.
    */
    public native int hashCode();

')


m4_define(`ppl_@CLASS@_OK_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Tests the native representation invariants. This is a diagnostic query
      on a live object; it does not revive a released or invalidated
      wrapper.
    */
    public native boolean OK();

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Adds the @CLASS_REPRESENT@ to this object. Its form must be admitted
      by the native domain; unsupported input is an error.
    */
    public native void add_@CLASS_REPRESENT@(@!CLASS_REPRESENT@ c);

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Refines this object using the @REFINE_REPRESENT@ and native domain
      approximation. Information the domain cannot represent may be ignored.
    */
    public native void refine_with_@REFINE_REPRESENT@(@!REFINE_REPRESENT@ c);

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@s_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Adds the @CLASS_REPRESENT@ system to this object. Its elements must be
      admitted by the native domain. The Java input system is preserved.
    */
    public native void add_@CLASS_REPRESENT@s(@!CLASS_REPRESENT@_System c);

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Refines this object using the @REFINE_REPRESENT@ system and native
      domain approximation. Unrepresentable information may be ignored; the
      Java input system is preserved.
    */
    public native void refine_with_@REFINE_REPRESENT@s(@!REFINE_REPRESENT@_System c);

')

m4_define(`ppl_@CLASS@_@BINOP@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Updates this object by applying @BINOP@ with the supplied operand.
      Native dimension|COMMA| topology and approximation rules apply.
    */
    public native void @BINOP@(@CLASS@ p);

')

m4_define(`ppl_@CLASS@_positive_time_elapse_assign_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Assigns positive-time elapse using the supplied rate set. The native
      dimension and topology preconditions apply.
    */
    public native void positive_time_elapse_assign(@TOPOLOGY@@CLASS@ p);

')

m4_define(`ppl_@CLASS@_simplify_using_context_assign_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Applies meet-preserving simplification using the context. False
      certifies an empty intersection; a true result follows the native
      domain contract.
    */
    public native boolean simplify_using_context_assign(@CLASS@ p);

')

m4_define(`ppl_@CLASS@_@AFFIMAGE@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Applies @AFFIMAGE@ to the selected coordinate using the affine
      expression divided by the nonzero denominator. Native dimension and
      approximation rules apply.
    */
    public native void @AFFIMAGE@(Variable var, Linear_Expression expr,
				    Coefficient denominator);

')

m4_define(`ppl_@CLASS@_bounded_@AFFIMAGE@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Applies bounded @AFFIMAGE@ using the lower and upper expressions and
      their common nonzero denominator. Native dimension and approximation
      rules apply.
    */
    public native void bounded_@AFFIMAGE@(Variable var,
					    Linear_Expression lb_expr,
					    Linear_Expression ub_expr,
					    Coefficient denominator);

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Applies generalized @AFFIMAGE@ to the selected coordinate using the
      relation symbol and rational affine expression. The denominator must
      be nonzero.
    */
    public native void generalized_@AFFIMAGE@(Variable var,
				Relation_Symbol relsym,
				Linear_Expression expr,
				Coefficient denominator);

')


m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Applies generalized @AFFIMAGE@ using the left and right expressions
      and relation symbol. Native dimension and approximation rules apply.
    */
    public native void generalized_@AFFIMAGE@(Linear_Expression lhs,
				Relation_Symbol relsym,
				Linear_Expression rhs);

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Applies @EXTRAPOLATION@ extrapolation with an optional delay-token
      reference. A null reference disables tokens; otherwise its nonnegative
      counter is updated. Native extrapolation preconditions apply.
    */
    public native void
    @EXTRAPOLATION@_extrapolation_assign(@TOPOLOGY@@CLASS@ arg,
                                By_Reference<Integer> tp);

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Applies @EXTRAPOLATION@ narrowing with the supplied operand. The
      native narrowing preconditions apply.
    */
    public native void
    @EXTRAPOLATION@_narrowing_assign(@TOPOLOGY@@CLASS@ arg);

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Applies generalized @AFFIMAGE@ using the relation symbol|COMMA| affine
      denominator and congruence modulus. Input admissibility follows the
      native Grid operation.
    */
    public native void generalized_@AFFIMAGE@_with_congruence(Variable var,
				Relation_Symbol relsym,
				Linear_Expression expr,
				Coefficient denominator,
				Coefficient modulus);

')


m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Applies generalized @AFFIMAGE@ to the two expressions using the
      relation symbol and congruence modulus. Input admissibility follows
      the native Grid operation.
    */
    public native void generalized_@AFFIMAGE@_lhs_rhs_with_congruence(Linear_Expression lhs,
				Relation_Symbol relsym,
				Linear_Expression rhs,
				Coefficient modulus);

')

m4_define(`ppl_@CLASS@_wrap_assign_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Wraps the selected integer coordinates using the width|COMMA|
      representation|COMMA| overflow policy and supplied guards. Precision
      controls follow the native wrapping operation.
    */
    public native void wrap_assign(Variables_Set vars,
				   Bounded_Integer_Type_Width w,
				   Bounded_Integer_Type_Representation r,
                                   Bounded_Integer_Type_Overflow o,
                                   Constraint_System cs,
                                   long complexity_threshold,
                                   boolean wrap_individually);

')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
/*! \brief
  Applies @WIDEN@ widening with the supplied operand and optional
  delay-token reference. A null reference disables tokens; otherwise its
  nonnegative counter is updated. Native widening preconditions apply.
*/
public native void @WIDEN@_widening_assign(@CLASS@ y,
                                By_Reference<Integer> tp);

')

m4_define(`ppl_@CLASS@_widening_assign_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
/*! \brief
  Applies the default domain widening with the supplied operand and optional
  delay-token reference. A null reference disables tokens; otherwise its
  nonnegative counter is updated. Native widening preconditions apply.
*/
public native void widening_assign(@CLASS@ y,
                                By_Reference<Integer> tp);

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Applies @LIMITEDBOUNDED@ @WIDENEXPN@ extrapolation using the
      constraining system and optional delay-token reference. Null disables
      tokens; a supplied nonnegative counter is updated. Native
      extrapolation preconditions apply.
    */
    public native
	void @LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign(@CLASS@ y,
						 @!CONSTRAINER@_System cs,
						 By_Reference<Integer> tp);

')

m4_define(`ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Applies BGP99 powerset extrapolation using @DISJUNCT_WIDEN@ disjunct
      widening and the supplied nonnegative disjunct bound. Native powerset
      extrapolation preconditions apply.
    */
    public native
	void BGP99_@DISJUNCT_WIDEN@_extrapolation_assign(@CLASS@ y,
						 Integer d);

')

m4_define(`ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /** Certified BHZ03 widening. Rational_Box uses the default CC76 stopping
     * points from -2 to 2 without delay tokens. Preserves y; dimensions
     * must agree.
     */
    public native void
    BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign(@CLASS@ y);

')

m4_define(`ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Adds the requested number of dimensions using native @EMBEDPROJECT@
      semantics.
    */
    public native void add_space_dimensions_@EMBEDPROJECT@(long m);

')

m4_define(`ppl_@CLASS@_remove_space_dimensions_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Projects away the selected coordinates and renumbers the survivors
      consecutively. Every selected coordinate must be in space.
    */
    public native void remove_space_dimensions(Variables_Set vars);

')

m4_define(`ppl_@CLASS@_remove_higher_space_dimensions_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Projects this object onto the first requested number of dimensions.
      The new dimension must not exceed the current dimension.
    */
    public native void remove_higher_space_dimensions(long new_dimension);

')

m4_define(`ppl_@CLASS@_expand_space_dimension_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Adds the requested number of copies of the selected coordinate
      according to the native expansion operation.
    */
    public native void expand_space_dimension(Variable var, long m);

')

m4_define(`ppl_@CLASS@_fold_space_dimensions_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Folds the listed coordinates into the destination coordinate and
      removes the listed dimensions. The destination must not occur in the
      fold set.
    */
    public native void fold_space_dimensions(Variables_Set vars,
					     Variable dest);

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      May refine this object by discarding non-integer points according to
      the selected complexity policy. Every integer point is preserved.
    */
    public native void drop_some_non_integer_points
      (Complexity_Class complexity);

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_2_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      May refine this object with respect to integrality of the selected
      coordinates. Every point integral in those coordinates is preserved.
      The selected complexity policy controls the native operation.
    */
    public native void drop_some_non_integer_points
      (Variables_Set vars, Complexity_Class complexity);

')

m4_define(`ppl_@CLASS@_map_space_dimensions_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Remaps dimensions using the injective partial function \p pfunc.

      Its source indices must be existing dimensions. Its target indices
      must form a contiguous range starting at zero. Dimensions
      whose indices are not mapped are removed. An empty map removes
      every dimension. The result is undefined if these requirements
      are violated.
    */
    public native void map_space_dimensions(Partial_Function pfunc);

')

m4_define(`ppl_@CLASS@_string_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Returns a human-readable string representation. For powersets this
      query can normalize the disjunct sequence and invalidate views; see
      \ref Java_Powerset_Views "powerset iterators and disjunct views".
    */
    public native String toString();

')

m4_define(`ppl_new_@CLASS@_iterator_from_iterator_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@_Iterator.java << ___END_OF_FILE___
    /*! \brief
      Creates a separate iterator wrapper copying the supplied position.
      Both iterators retain the same live owner; see \ref
      Java_Powerset_Views "powerset iterators and disjunct views".
    */
    public @CLASS@_Iterator(@CLASS@_Iterator y) {
        build_cpp_object(y);
    }

    private native void
        build_cpp_object(@CLASS@_Iterator y);

')

m4_define(`ppl_@CLASS@_@BEGINEND@_iterator_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Returns a new iterator wrapper at the @BEGINEND@ position. It retains
      this powerset; see \ref Java_Powerset_Views "powerset iterators and
      disjunct views" for invalidation and cleanup.
    */
    public native @CLASS@_Iterator @BEGINEND@_iterator();

')

m4_define(`ppl_delete_@CLASS@_iterator_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@_Iterator.java << ___END_OF_FILE___
    /*! \brief
      Releases the iterator wrapper and its native cursor without deleting
      the owning powerset or any disjunct. Repeated calls are harmless.
    */
    public native void free();

    /*! \brief
      Releases iterator resources using the same cleanup as free(). Arrange
      explicit release while the PPL library and thread state are
      initialized.
    */
    protected native void finalize();

')

m4_define(`ppl_@CLASS@_get_disjunct_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@_Iterator.java << ___END_OF_FILE___
  /*! Returns a read-only view retaining the powerset. Make an owned copy
      before modifying it. A change or normalizing query on the powerset
      invalidates the view; later access throws Invalid_Argument_Exception. */
  public native @DISJUNCT_TOPOLOGY@@DISJUNCT@ get_disjunct();

')

m4_define(`ppl_@CLASS@_drop_disjunct_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
  /**
   * Drops the disjunct referred to by <code>itr</code> and updates it
   * to the following disjunct or to the end iterator if it was last.
   * The iterator must refer to a disjunct of this powerset. Other iterators
   * to the dropped disjunct become invalid. Views of that disjunct must
   * not be used afterwards.
   * Returns the same iterator object as <code>itr</code> after advancing it.
   */
  public native @CLASS@_Iterator drop_disjunct(@CLASS@_Iterator itr);

')

m4_define(`ppl_@CLASS@_drop_disjuncts_code',
`dnl
  /*! \brief
    Removes the half-open range between the iterators. Both must belong to
    this live powerset. Existing views|COMMA| including both boundary
    iterators|COMMA| are invalidated; see \ref Java_Powerset_Views "powerset
    iterators and disjunct views".
  */
  public native void drop_disjuncts(@CLASS@_Iterator itr1,
                                    @CLASS@_Iterator itr2);

')

m4_define(`ppl_@CLASS@_add_disjunct_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
  /*! \brief
    Adds a copy of the supplied base-domain value as a disjunct. The input
    retains its ownership. View invalidation follows \ref
    Java_Powerset_Views "powerset iterators and disjunct views".
  */
  public native void add_disjunct(@DISJUNCT_TOPOLOGY@@DISJUNCT@ j_disj);

')

m4_define(`ppl_@CLASS@_iterator_equals_iterator_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@_Iterator.java << ___END_OF_FILE___
  /*! \brief
    Tests equality of two iterator positions from the same live owner.
    Iterators from different owners or invalidated views are rejected.
  */
  public native boolean equals(@CLASS@_Iterator itr);

')

m4_define(`ppl_@CLASS@_@INCDEC@_iterator_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@_Iterator.java << ___END_OF_FILE___
  /*! \brief
    Moves the iterator one position using @INCDEC@. Movement past the
    begin/end boundaries is rejected; see \ref Java_Powerset_Views "powerset
    iterators and disjunct views".
  */
  public native void @A_INCDEC@();

')

m4_define(`ppl_@CLASS@_@MEMBYTES@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
  /*! \brief
    Returns the native @MEMBYTES@ measurement in bytes.
  */
  public native long @MEMBYTES@();

')

m4_define(`ppl_@CLASS@_constrains_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
  /*! \brief
    Tests whether the represented set constrains the selected coordinate.
    The coordinate must be in the ambient space.
  */
  public native boolean constrains(Variable var);

')

m4_define(`ppl_@CLASS@_ascii_dump_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! \brief
      Returns the native ASCII representation for diagnostics. This query
      preserves powerset iterators and disjunct views.
    */
    public native String ascii_dump();

')

m4_define(`ppl_@CLASS@_linear_@PARTITION@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @TOPOLOGY@@CLASS@.java << ___END_OF_FILE___

  /*! \brief
    Partitions q with respect to p. The returned pair contains independently
    owned intersection and NNC-powerset remainder objects whose union is q;
    the remainder disjuncts are pairwise disjoint and disjoint from p.
    Dimensions and topologies must agree. Release both results with free().
  */
  public static native
    Pair <@TOPOLOGY@@CLASS@|COMMA| Pointset_Powerset_NNC_Polyhedron >
      linear_@PARTITION@(@TOPOLOGY@@CLASS@ p, @TOPOLOGY@@CLASS@ q);
')

m4_define(`ppl_@CLASS@_approximate_@PARTITION@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___

  /*! \brief
    Returns independently owned intersection and Grid-powerset remainder
    objects. Writes finite to indicate whether the remainder is a finite
    disjoint partition of q outside p. If false|COMMA| the remainder
    contains one copy of q instead. Dimensions must agree. Release both
    results with free().
  */
  public static native Pair <@CLASS@|COMMA| Pointset_Powerset_Grid >
      approximate_@PARTITION@(@CLASS@ p,
                            @CLASS@ q,
                            By_Reference<Boolean> finite);
')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ Termination.java << ___END_OF_FILE___
    /*! \brief
      Returns true when the @TERMINATION_ID@ test establishes termination
      and false when inconclusive. The transition-coordinate convention is
      defined in \ref Java_Termination_Contracts.
    */
    public static native boolean
      termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@(@TOPOLOGY@@CLASS@ p);
')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ Termination.java << ___END_OF_FILE___
    /*! \brief
      Applies the @TERMINATION_ID@ test to the before/after descriptions.
      True establishes termination; false is inconclusive. See \ref
      Java_Termination_Contracts for dimensions and coordinate alignment.
    */
    public static native boolean
      termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2
        (@TOPOLOGY@@CLASS@ p_before, @TOPOLOGY@@CLASS@ p_after);
')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ Termination.java << ___END_OF_FILE___
    /*! \brief
      Searches for one affine ranking function using @TERMINATION_ID@. On
      true assigns its coefficient point to the supplied generator g; on
      false g is unchanged. See \ref Java_Termination_Contracts.
    */
    public static native boolean
      one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@
        (@TOPOLOGY@@CLASS@ p, Generator g);
')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ Termination.java << ___END_OF_FILE___
    /*! \brief
      Searches the before/after descriptions for a @TERMINATION_ID@ affine
      ranking function. On true assigns the witness to g; on false g is
      unchanged. See \ref Java_Termination_Contracts.
    */
    public static native boolean
      one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2
        (@TOPOLOGY@@CLASS@ p_before, @TOPOLOGY@@CLASS@ p_after, Generator g);
')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ Termination.java << ___END_OF_FILE___
    /*! \brief
      Writes the @TERMINATION_ID@ affine ranking-function coefficient space
      to the supplied live output polyhedron. MS requires a closed output
      wrapper and PR an NNC output wrapper. See \ref
      Java_Termination_Contracts.
    */
    public static native void
      all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@
        (@TOPOLOGY@@CLASS@ p, Polyhedron ph);
')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ Termination.java << ___END_OF_FILE___
    /*! \brief
      Computes the @TERMINATION_ID@ ranking-function coefficient space from
      before/after descriptions and writes the supplied live output
      polyhedron. MS requires a closed output wrapper and PR an NNC wrapper.
      See \ref Java_Termination_Contracts.
    */
    public static native void
      all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2
        (@TOPOLOGY@@CLASS@ p_before, @TOPOLOGY@@CLASS@ p_after, Polyhedron ph);
')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ Termination.java << ___END_OF_FILE___
    /*! \brief
      Writes the MS decreasing and bounded coefficient spaces to two
      distinct live C_Polyhedron output wrappers. See \ref
      Java_Termination_Contracts.
    */
    public static native void
      all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@
        (@TOPOLOGY@@CLASS@ p, Polyhedron ph_decreasing, Polyhedron ph_bounded);
')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ Termination.java << ___END_OF_FILE___
    /*! \brief
      Computes the MS decreasing and bounded coefficient spaces from
      before/after descriptions and writes two distinct live C_Polyhedron
      output wrappers. See \ref Java_Termination_Contracts.
    */
    public static native void
      all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2
        (@TOPOLOGY@@CLASS@ p_before, @TOPOLOGY@@CLASS@ p_after,
         Polyhedron ph_decreasing, Polyhedron ph_bounded);
')

m4_define(`ppl_C_@CLASS@_HH95_extrapolation_assign_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ C_@CLASS@.java << ___END_OF_FILE___
    /*! Adds the HH95 old-to-new hull-edge directions to the closed hull.
        Empty is neutral and self-extrapolation preserves the set. No convergence
        guarantee is made. Operands must be closed and dimension-compatible. */
    public native void HH95_extrapolation_assign (C_@CLASS@ rhs);

')


m4_define(`ppl_C_@CLASS@_HPW01_extrapolation_assign_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ C_@CLASS@.java << ___END_OF_FILE___
    /*! Retains the affine equalities of the closed hull and the hull facets
        whose boundary meets the entry receiver. Empty is neutral and
        self-extrapolation preserves the set. No convergence guarantee is made.
        Operands must be closed and dimension-compatible. */
    public native void HPW01_extrapolation_assign (C_@CLASS@ rhs);

')


m4_define(`ppl_C_@CLASS@_refine_with_chvatal_cuts_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ C_@CLASS@.java << ___END_OF_FILE___
    /*! First tightens individual constraints for integer points and then
        examines at most the given number of minimized inequality pairs for
        Chvatal half-pair cuts. Preserves every integer point and introduces no
        point outside the entry set. Zero budget still performs the initial
        tightening. The budget bounds pair examination rather than normalization
        time. Requires a closed operand. */
    public native void refine_with_chvatal_cuts (long budget);

')


m4_define(`ppl_@CLASS@_time_elapse_assign_with_generators_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! Uses generator rates|COMMA| zero-extending omitted coordinates. */
    public native void time_elapse_assign_with_generators(Generator_System rates);

')


m4_define(`ppl_@CLASS@_contains_integer_point_in_dimensions_code',
`dnl
___END_OF_FILE___
___BEGIN_OF_FILE___ @CLASS@.java << ___END_OF_FILE___
    /*! Tests feasibility with exactly the selected coordinates integral. */
    public native boolean contains_integer_point_in_dimensions(Variables_Set integers);

')
