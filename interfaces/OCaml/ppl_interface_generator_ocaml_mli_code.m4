dnl  -*- Tuareg -*-
m4_divert(-1)

This m4 file contains the program code for generating ppl_ocaml.mli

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

dnl No code is needed for these procedure schemas in the OCaml interface.
dnl
m4_define(`ppl_delete_@CLASS@_code', `')
m4_define(`ppl_delete_@CLASS@_iterator_code', `')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension_code',
`dnl
(** Creates an independently owned @TOPOLOGY@@CLASS@ of the requested ambient
    dimension and empty/universe value. Its native storage is managed by the
    garbage collector. *)
val ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension:
  int -> degenerate_element -> @!CLASS@

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_code',
`dnl
(** Creates an owned @TOPOLOGY@@CLASS@ from the supplied @BUILD_REPRESENT@
    list. Native representation admission|COMMA| dimension and approximation
    rules apply; the OCaml input list is preserved. *)
val ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s:
  @BUILD_REPRESENT@_system -> @!CLASS@

')

m4_define(`ppl_@CLASS@_relation_with_@RELATION_REPRESENT@_code',
`dnl
(** Returns the applicable native relation flags for the supplied
    @RELATION_REPRESENT@. The argument must be dimension-compatible and
    admitted by the native query. *)
val ppl_@CLASS@_relation_with_@RELATION_REPRESENT@:
  @!CLASS@ -> linear_@RELATION_REPRESENT@
  -> poly_@A_RELATION_REPRESENT@_relation list

')

m4_define(`ppl_@CLASS@_@DIMENSION@_code',
`dnl
(** Returns the @DIMENSION@ of the represented value using the native domain
    convention. *)
val ppl_@CLASS@_@DIMENSION@:
  @!CLASS@ -> int

')

m4_define(`ppl_@CLASS@_@HAS_PROPERTY@_code',
`dnl
(** Tests the @HAS_PROPERTY@ property using the native domain semantics. *)
val ppl_@CLASS@_@HAS_PROPERTY@:
  @!CLASS@ -> bool

')

m4_define(`ppl_@CLASS@_@SIMPLIFY@_code',
`dnl
(** Applies the native @SIMPLIFY@ operation to the handle in place. *)
val ppl_@CLASS@_@SIMPLIFY@:
  @!CLASS@ -> unit

')

m4_define(`ppl_@CLASS@_bounds_from_@ABOVEBELOW@_code',
`dnl
(** Tests boundedness of the expression from @ABOVEBELOW@ using the native
    rules|COMMA| including the empty-set convention. The expression must fit
    the ambient space. *)
val ppl_@CLASS@_bounds_from_@ABOVEBELOW@:
  @!CLASS@ -> linear_expression -> bool

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_code',
`dnl
(** Adds the @CLASS_REPRESENT@ to the first handle in place. Its form must be
    admitted by the native domain; unsupported input is an admission error. *)
val ppl_@CLASS@_add_@CLASS_REPRESENT@:
  @!CLASS@ -> linear_@CLASS_REPRESENT@ -> unit

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@s_code',
`dnl
(** Adds all @CLASS_REPRESENT@s in the list to the handle. Native dimension
    and representation-admission rules apply. The OCaml list is preserved. *)
val ppl_@CLASS@_add_@CLASS_REPRESENT@s:
  @!CLASS@ -> @CLASS_REPRESENT@_system -> unit

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@_code',
`dnl
(** Refines the handle in place using the @REFINE_REPRESENT@ and native domain
    approximation. Information the domain cannot represent may be ignored. *)
val ppl_@CLASS@_refine_with_@REFINE_REPRESENT@:
  @!CLASS@ -> linear_@REFINE_REPRESENT@ -> unit

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s_code',
`dnl
(** Refines the handle in place using the @REFINE_REPRESENT@ list and native
    domain approximation. Unrepresentable information may be ignored; the
    OCaml list is preserved. *)
val ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s:
  @!CLASS@ -> @REFINE_REPRESENT@_system -> unit

')

m4_define(`ppl_@CLASS@_@COMPARISON@_@CLASS@_code',
`dnl
(** Tests the native @COMPARISON@ relation from the first handle to the
    second. Native dimension and topology preconditions apply. *)
val ppl_@CLASS@_@COMPARISON@_@CLASS@:
  @!CLASS@ -> @!CLASS@ -> bool

')

m4_define(`ppl_@CLASS@_equals_@CLASS@_code',
`dnl
(** Tests equality of the two represented sets using the native domain rules. *)
val ppl_@CLASS@_equals_@CLASS@:
  @!CLASS@ -> @!CLASS@ -> bool

')


m4_define(`ppl_@CLASS@_@BINOP@_code',
`dnl
(** Updates the first handle in place by applying @BINOP@ with the second
    operand. Native dimension|COMMA| topology and approximation rules apply. *)
val ppl_@CLASS@_@BINOP@:
   @!CLASS@ -> @!CLASS@ -> unit

')

m4_define(`ppl_@CLASS@_positive_time_elapse_assign_code',
`dnl
(** Assigns positive-time elapse to the first handle using the second as the
    rate set. Native dimension and topology preconditions apply. *)
val ppl_@CLASS@_positive_time_elapse_assign:
   @!CLASS@ -> @!CLASS@ -> unit

')

m4_define(`ppl_@CLASS@_simplify_using_context_assign_code',
`dnl
(** Performs meet-preserving simplification of the first handle using the
    second as context. False certifies an empty intersection; true follows the
    native domain contract. *)
val ppl_@CLASS@_simplify_using_context_assign:
  @!CLASS@ -> @!CLASS@ -> bool

')

m4_define(`ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_code',
`dnl
(** Adds the requested nonnegative number of dimensions using native
    @EMBEDPROJECT@ semantics. *)
val ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@:
  @!CLASS@ -> int -> unit

')

m4_define(`ppl_@CLASS@_remove_space_dimensions_code',
`dnl
(** Projects away the listed coordinates and renumbers survivors
    consecutively. Every listed coordinate must be in the ambient space. *)
val ppl_@CLASS@_remove_space_dimensions:
  @!CLASS@ -> int list -> unit

')

m4_define(`ppl_@CLASS@_remove_higher_space_dimensions_code',
`dnl
(** Projects the handle onto the first requested number of dimensions. The new
    dimension must not exceed the current dimension. *)
val ppl_@CLASS@_remove_higher_space_dimensions:
  @!CLASS@ -> int -> unit

')

m4_define(`ppl_@CLASS@_fold_space_dimensions_code',
`dnl
(** Folds the listed coordinates into the destination coordinate and removes
    the listed dimensions. All coordinates must be in space and the
    destination must not be in the fold set. *)
val ppl_@CLASS@_fold_space_dimensions:
  @!CLASS@ -> int list -> int -> unit

')

m4_define(`ppl_@CLASS@_map_space_dimensions_code',
`dnl
(** Remaps dimensions using a list of pairs (source, target).
    Source indices must name existing dimensions. Neither source nor
    target indices may repeat. This also prohibits identical pairs.
    The target indices must form a contiguous range starting at zero.
    Unmapped dimensions are
    removed; an empty list removes every dimension. Violating these
    preconditions has undefined behavior. Duplicate indices are diagnosed
    by assertions in debug builds. *)
val ppl_@CLASS@_map_space_dimensions:
  @!CLASS@ -> (int*int) list -> unit

')

m4_define(`ppl_@CLASS@_expand_space_dimension_code',
`dnl
(** Adds the requested number of copies of the selected coordinate according
    to the native expansion operation. *)
val ppl_@CLASS@_expand_space_dimension:
  @!CLASS@ -> int -> int -> unit

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_code',
`dnl
(** May refine the handle by discarding non-integer points according to the
    selected complexity policy. Every integer point is preserved. *)
val ppl_@CLASS@_drop_some_non_integer_points:
  @!CLASS@ -> complexity_class -> unit

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_2_code',
`dnl
(** May refine the handle with respect to integrality of the listed
    coordinates. Every point integral in those coordinates is preserved; the
    complexity policy controls the native operation. *)
val ppl_@CLASS@_drop_some_non_integer_points_2:
  @!CLASS@ -> int list -> complexity_class -> unit

')

m4_define(`ppl_@CLASS@_get_@CLASS_REPRESENT@s_code',
`dnl
(** Returns an independent OCaml @CLASS_REPRESENT@ list copied from the native
    representation. Editing the returned OCaml data does not modify the domain
    value. *)
val ppl_@CLASS@_get_@CLASS_REPRESENT@s:
  @!CLASS@ -> @CLASS_REPRESENT@_system

')

m4_define(`ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s_code',
`dnl
(** Returns an independent OCaml copy of the native minimized
    @CLASS_REPRESENT@ system. Representation and minimization guarantees are
    those of the selected domain. *)
val ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s:
  @!CLASS@ -> @CLASS_REPRESENT@_system

')

m4_define(`ppl_@CLASS@_constrains_code',
`dnl
(** Tests whether the represented set constrains the selected coordinate. The
    coordinate must be in the ambient space. *)
val ppl_@CLASS@_constrains:
  @!CLASS@ -> int -> bool

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimension_code',
`dnl
(** Cylindrifies the set along the selected coordinate while preserving the
    ambient dimension. The coordinate must be in space. *)
val ppl_@CLASS@_unconstrain_space_dimension:
  @!CLASS@ -> int -> unit

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimensions_code',
`dnl
(** Cylindrifies the set along the listed coordinates while preserving the
    ambient dimension. Every listed coordinate must be in space. *)
val ppl_@CLASS@_unconstrain_space_dimensions:
  @!CLASS@ -> int list -> unit

')

m4_define(`ppl_@CLASS@_bounded_@AFFIMAGE@_code',
`dnl
(** Applies bounded @AFFIMAGE@ using the two affine expressions and their
    common nonzero denominator. Native dimension and approximation rules
    apply. *)
val ppl_@CLASS@_bounded_@AFFIMAGE@:
  @!CLASS@ -> int
  -> linear_expression -> linear_expression
  -> Z.t -> unit

')

m4_define(`ppl_@CLASS@_@AFFIMAGE@_code',
`dnl
(** Applies @AFFIMAGE@ to the selected coordinate using the expression divided
    by the supplied nonzero denominator. Native dimension and approximation
    rules apply. *)
val ppl_@CLASS@_@AFFIMAGE@:
  @!CLASS@ -> int -> linear_expression -> Z.t -> unit

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_code',
`dnl
(** Applies generalized @AFFIMAGE@ using the two expressions and relation
    selector. Native dimension and approximation rules apply. *)
val ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs:
  @!CLASS@ -> linear_expression
  -> relation_symbol -> linear_expression
  -> unit

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_code',
`dnl
(** Applies generalized @AFFIMAGE@ to the selected coordinate using the
    relation selector and rational affine expression. The denominator must be
    nonzero. *)
val ppl_@CLASS@_generalized_@AFFIMAGE@:
  @!CLASS@ -> int -> relation_symbol -> linear_expression
  -> Z.t -> unit

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence_code',
`dnl
(** Applies generalized @AFFIMAGE@ using the relation selector|COMMA|
    denominator and congruence modulus. Native Grid admission rules apply. *)
val ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence:
  @!CLASS@ -> int -> relation_symbol -> linear_expression
  -> Z.t -> Z.t -> unit

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence_code',
`dnl
(** Applies generalized @AFFIMAGE@ to the two expressions using the relation
    selector and congruence modulus. Native Grid admission rules apply. *)
val ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence:
  @!CLASS@ -> linear_expression
  -> relation_symbol -> linear_expression -> Z.t
  -> unit

')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_code',
`dnl
(** Applies native @WIDEN@ widening to the first handle with the second
    operand. Native widening preconditions must hold. *)
val ppl_@CLASS@_@WIDEN@_widening_assign:
  @!CLASS@ -> @!CLASS@ -> unit

')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens_code',
`dnl
(** Applies @WIDEN@ widening with the supplied nonnegative delay-token counter
    and returns its remaining value. Native widening preconditions must hold. *)
val ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens:
  @!CLASS@ -> @!CLASS@ -> int -> int

')

m4_define(`ppl_@CLASS@_widening_assign_code',
`dnl
(** Applies the default native domain widening to the first handle with the
    second operand. Native widening preconditions must hold. *)
val ppl_@CLASS@_widening_assign:
  @!CLASS@ -> @!CLASS@ -> unit

')

m4_define(`ppl_@CLASS@_widening_assign_with_tokens_code',
`dnl
(** Applies the default widening with the supplied nonnegative delay-token
    counter and returns its remaining value. Native widening preconditions
    must hold. *)
val ppl_@CLASS@_widening_assign_with_tokens:
  @!CLASS@ -> @!CLASS@ -> int -> int

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens_code',
`dnl
(** Applies @LIMITEDBOUNDED@ @WIDENEXPN@ extrapolation using the constraining
    system and nonnegative delay-token counter. Returns the remaining counter;
    native extrapolation preconditions apply. *)
val ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens:
  @!CLASS@ -> @!CLASS@
  -> @CONSTRAINER@_system -> int -> int

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_code',
`dnl
(** Applies @LIMITEDBOUNDED@ @WIDENEXPN@ extrapolation using the supplied
    constraining system. Native extrapolation preconditions apply. *)
val ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign:
  @!CLASS@ -> @!CLASS@
  -> @CONSTRAINER@_system -> unit

')

m4_define(`ppl_@CLASS@_has_@UPPERLOWER@_bound_code',
`dnl
(** Returns [(bounded|COMMA| numerator|COMMA| denominator|COMMA| closed)] for
    a @UPPERLOWER@ bound on the selected coordinate. Interpret the rational
    bound and closedness only when [bounded] is true. *)
val ppl_@CLASS@_has_@UPPERLOWER@_bound:
  @!CLASS@ -> int
  -> bool * Z.t * Z.t * bool

')

m4_define(`ppl_@CLASS@_@MAXMIN@_code',
`dnl
(** Attempts @MAXMIN@ and returns [(bounded|COMMA| numerator|COMMA|
    denominator|COMMA| attained)]. Interpret the rational result and
    actual-extremum attainment flag only on true. Native approximation
    guarantees apply; see the shared domain contracts in the interface guide. *)
val ppl_@CLASS@_@MAXMIN@:
  @!CLASS@ -> linear_expression
  -> bool * Z.t * Z.t * bool

')

m4_define(`ppl_@CLASS@_@MAXMIN@_with_point_code',
`dnl
(** Attempts @MAXMIN@ with a witness and returns [(bounded|COMMA|
    numerator|COMMA| denominator|COMMA| attained|COMMA| witness)]. On true the
    witness is a point or closure point for the native result. On false ignore
    all components after [bounded]. *)
val ppl_@CLASS@_@MAXMIN@_with_point:
  @!CLASS@ -> linear_expression
  -> bool * Z.t * Z.t * bool * linear_generator

')

m4_define(`ppl_@CLASS@_frequency_code',
`dnl
(** Returns [(available|COMMA| frequency_numerator|COMMA|
    frequency_denominator|COMMA| value_numerator|COMMA| value_denominator)].
    On true the two rational pairs give the native frequency and a value. On
    false ignore the remaining components. *)
val ppl_@CLASS@_frequency:
  @!CLASS@ -> linear_expression
  -> bool * Z.t * Z.t * Z.t * Z.t

')

m4_define(`ppl_@CLASS@_OK_code',
`dnl
(** Tests the native representation invariants of a valid handle. This is a
    diagnostic check|COMMA| not a mathematical property test or a way to
    revive invalidated views. *)
val ppl_@CLASS@_OK:
  @!CLASS@ -> bool

')

m4_define(`ppl_@CLASS@_@MEMBYTES@_code',
`dnl
(** Returns the native @MEMBYTES@ measurement in bytes. *)
val ppl_@CLASS@_@MEMBYTES@:
  @!CLASS@  -> int

')


m4_define(`ppl_@CLASS@_swap_code',
`dnl
(** Exchanges the represented values of the two handles|COMMA| retaining the
    identity of each handle. Powerset view invalidation follows the shared
    lifetime contract. *)
val ppl_@CLASS@_swap:
  @!CLASS@ -> @!CLASS@ -> unit

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_code',
`dnl
(** Creates an independently owned @TOPOLOGY@@CLASS@ from the source value.
    Native conversion|COMMA| topology and approximation rules apply; the
    source mathematical value is preserved. *)
val ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@:
  @!A_FRIEND@ -> @!CLASS@

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_code',
`dnl
(** Creates an owned @TOPOLOGY@@CLASS@ from the source using the selected
    complexity policy. Native conversion and approximation rules apply; the
    source value is preserved. *)
val ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity:
  @!A_FRIEND@ -> complexity_class -> @!CLASS@

')

m4_define(`ppl_@CLASS@_@UB_EXACT@_code',
`dnl
(** Attempts @UB_EXACT@ with the second operand. True means an exact upper
    bound was obtained; false means exactness was not established. Native
    preconditions apply. *)
val ppl_@CLASS@_@UB_EXACT@:
  @!CLASS@ -> @!CLASS@ -> bool

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_code',
`dnl
(** Applies native @EXTRAPOLATION@ extrapolation to the first handle with the
    second operand. Native extrapolation preconditions must hold. *)
val ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign:
  @!CLASS@  -> @!CLASS@ -> unit

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens_code',
`dnl
(** Applies @EXTRAPOLATION@ extrapolation with the supplied nonnegative
    delay-token counter and returns its remaining value. Native extrapolation
    preconditions must hold. *)
val ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens:
  @!CLASS@  -> @!CLASS@ -> int -> int

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign_code',
`dnl
(** Applies native @EXTRAPOLATION@ narrowing to the first handle using the
    second operand. Native narrowing preconditions must hold. *)
val ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign:
  @!CLASS@  -> @!CLASS@ -> unit

')

m4_define(`ppl_@CLASS@_@BEGINEND@_iterator_code',
`dnl
(** Returns a new iterator handle at the @BEGINEND@ position of the powerset.
    It retains its owner and follows the shared view-invalidation contract. *)
val ppl_@CLASS@_@BEGINEND@_iterator:
  @!CLASS@  -> @!CLASS@_iterator

')

m4_define(`ppl_@CLASS@_get_disjunct_code',
`dnl
(** Read-only view retaining its powerset. Copy before modifying it.
    Changes and normalizing queries on the owner invalidate existing views;
    subsequent access raises [Invalid_argument]. *)
val ppl_@CLASS@_get_disjunct:
  @!CLASS@_iterator  ->  @!DISJUNCT@

')

m4_define(`ppl_@CLASS@_add_disjunct_code',
`dnl
(** Adds a copy of the supplied base-domain value as a disjunct. The source
    value is preserved; existing views of the powerset are invalidated. *)
val ppl_@CLASS@_add_disjunct:
  @!CLASS@  ->  @!DISJUNCT@ -> unit

')

m4_define(`ppl_@CLASS@_drop_disjunct_code',
`dnl
(** Drops the disjunct at the supplied iterator and advances that iterator to
    the successor or end. The iterator must belong to this live powerset.
    Other existing views are invalidated. *)
val ppl_@CLASS@_drop_disjunct:
  @!CLASS@  ->  @!CLASS@_iterator -> unit

')

m4_define(`ppl_@CLASS@_drop_disjuncts_code',
`dnl
(** Drops the half-open range between two iterators of this live powerset. All
    existing views|COMMA| including both boundary iterators|COMMA| are
    invalidated. *)
val ppl_@CLASS@_drop_disjuncts:
  @!CLASS@  ->  @!CLASS@_iterator -> @!CLASS@_iterator -> unit

')

m4_define(`ppl_new_@CLASS@_iterator_from_iterator_code',
`dnl
type @!CLASS@_iterator

(** Creates a separate iterator handle copying the supplied position. Both
    handles retain the same owner and follow its view-invalidation contract. *)
val ppl_new_@CLASS@_iterator_from_iterator:
  @!CLASS@_iterator ->  @!CLASS@_iterator

')

m4_define(`ppl_@CLASS@_iterator_equals_iterator_code',
`dnl

(** Tests equality of two positions from the same live powerset. Invalidated
    iterators or iterators from different owners are rejected. *)
val ppl_@CLASS@_iterator_equals_iterator:
  @!CLASS@_iterator ->  @!CLASS@_iterator -> bool

')

m4_define(`ppl_@CLASS@_@INCDEC@_iterator_code',
`dnl
(** Moves the iterator one position using @INCDEC@. Moving beyond the
    begin/end boundaries is rejected. *)
val ppl_@CLASS@_@INCDEC@_iterator:
  @!CLASS@_iterator -> unit

')

m4_define(`ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_code',
`dnl
(** Certified BHZ03 widening. Rational_Box uses default CC76 stopping
    points [-2; -1; 0; 1; 2] without delay tokens. The second operand is
    preserved; both operands must have the same ambient dimension. *)
val ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign:
  @!CLASS@ -> @!CLASS@ -> unit

')

m4_define(`ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign_code',
`dnl
(** Applies BGP99 powerset extrapolation using @DISJUNCT_WIDEN@ disjunct
    widening and the supplied nonnegative disjunct bound. Native preconditions
    apply. *)
val ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign:
  @!CLASS@ -> @!CLASS@ -> int -> unit

')

m4_define(`ppl_@CLASS@_ascii_dump_code',
`dnl

(** Returns the native ASCII diagnostic representation. This query preserves
    powerset iterators and disjunct views. *)
val ppl_@CLASS@_ascii_dump:
  @!CLASS@ -> string

')

m4_define(`ppl_@CLASS@_linear_@PARTITION@_code',
`dnl
(** Partitions the second value with respect to the first. Returns newly owned
    intersection and NNC-powerset remainder handles whose union is the second
    set. Remainder disjuncts are pairwise disjoint and disjoint from the first
    set. Dimensions and topologies must agree. *)
val ppl_@CLASS@_linear_@PARTITION@:
  @!CLASS@ -> @!CLASS@ -> @!CLASS@ * pointset_powerset_nnc_polyhedron

')

m4_define(`ppl_@CLASS@_approximate_@PARTITION@_code',
`dnl
(** Returns newly owned intersection and Grid-powerset remainder handles
    followed by a [finite] flag. On true the remainder is a finite disjoint
    partition of the second set outside the first. On false it contains one
    copy of the second set. Dimensions must agree. *)
val ppl_@CLASS@_approximate_@PARTITION@:
  @!CLASS@ -> @!CLASS@ ->
    @!CLASS@ * pointset_powerset_grid * bool

')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
(** Tests termination using @TERMINATION_ID@. True certifies termination of
    the approximated loop; false is inconclusive. Observe the
    transition-coordinate convention in the shared domain contracts. *)
val ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@:
  @!CLASS@ -> bool

')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
(** Applies the @TERMINATION_ID@ test to the before/after descriptions. True
    certifies termination; false is inconclusive. The before space has
    dimension n and the after space has dimension 2n|COMMA| with after-state
    coordinates first. *)
val ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2:
  @!CLASS@ -> @!CLASS@ -> bool

')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
(** Returns [(found|COMMA| coefficient_point)] for one @TERMINATION_ID@ affine
    ranking function. Interpret the witness only on true; false is
    inconclusive. Observe the shared transition-coordinate convention. *)
val ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@:
  @!CLASS@ -> bool * linear_generator

')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
(** Searches the aligned before/after descriptions for one @TERMINATION_ID@
    affine ranking function. Returns [(found|COMMA| coefficient_point)];
    interpret the witness only on true. *)
val ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2:
  @!CLASS@ -> @!CLASS@ -> bool * linear_generator

')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`dnl
(** Returns a newly owned polyhedron of @TERMINATION_ID@ affine
    ranking-function coefficients. MS returns a closed polyhedron and PR an
    NNC polyhedron. The Polyhedron instantiation is required. *)
val ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@:
  @!CLASS@ -> polyhedron

')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`dnl
(** Returns a newly owned @TERMINATION_ID@ ranking-coefficient polyhedron for
    the aligned before/after descriptions. MS returns closed topology and PR
    NNC topology. Requires the Polyhedron instantiation. *)
val ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2:
  @!CLASS@ -> @!CLASS@ -> polyhedron

')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_code',
`dnl
(** Returns newly owned closed polyhedra for the MS decreasing and bounded
    coefficient spaces|COMMA| in that order. Requires the Polyhedron
    instantiation. *)
val ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@:
  @!CLASS@ -> polyhedron * polyhedron

')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2_code',
`dnl
(** Computes the MS quasi-ranking spaces from aligned before/after
    descriptions. Returns newly owned closed decreasing and bounded
    coefficient polyhedra|COMMA| in that order. Requires the Polyhedron
    instantiation. *)
val ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2:
  @!CLASS@ -> @!CLASS@ -> polyhedron * polyhedron

')

m4_define(`ppl_@CLASS@_wrap_assign_code',
`dnl
(** Wraps the listed integer coordinates using the width|COMMA|
    representation|COMMA| overflow policy and guard constraints. The final two
    integers are the nonnegative complexity threshold and the
    individual-wrapping flag (0 or 1). Native precision guarantees apply. *)
val ppl_@CLASS@_wrap_assign: @!CLASS@
                             -> int list
                             -> bounded_integer_type_width
                             -> bounded_integer_type_representation
                             -> bounded_integer_type_overflow
                             -> constraint_system
                             -> int -> int -> unit

')

m4_define(`ppl_C_@CLASS@_HH95_extrapolation_assign_code',
`dnl
(** Adds the HH95 old-to-new hull-edge directions to the closed hull.
    Empty is neutral and self-extrapolation preserves the set. No convergence
    guarantee is made. Operands must be closed and dimension-compatible. *)
val ppl_C_@CLASS@_HH95_extrapolation_assign: @!CLASS@ -> @!CLASS@ -> unit

')


m4_define(`ppl_C_@CLASS@_HPW01_extrapolation_assign_code',
`dnl
(** Retains the affine equalities of the closed hull and the hull facets
    whose boundary meets the entry receiver. Empty is neutral and
    self-extrapolation preserves the set. No convergence guarantee is made.
    Operands must be closed and dimension-compatible. *)
val ppl_C_@CLASS@_HPW01_extrapolation_assign: @!CLASS@ -> @!CLASS@ -> unit

')


m4_define(`ppl_C_@CLASS@_refine_with_chvatal_cuts_code',
`dnl
(** First tightens individual constraints for integer points and then
    examines at most the given number of minimized inequality pairs for
    Chvatal half-pair cuts. Preserves every integer point and introduces no
    point outside the entry set. Zero budget still performs the initial
    tightening. The budget bounds pair examination rather than normalization
    time. Requires a closed operand. *)
val ppl_C_@CLASS@_refine_with_chvatal_cuts: @!CLASS@ -> int -> unit

')


m4_define(`ppl_@CLASS@_time_elapse_assign_with_generators_code',
`dnl
(** Rate coordinates are zero-extended to the receiver dimension. *)
val ppl_@CLASS@_time_elapse_assign_with_generators: @!CLASS@ -> generator_system -> unit

')


m4_define(`ppl_@CLASS@_contains_integer_point_in_dimensions_code',
`dnl
(** Tests exact feasibility with exactly the listed existing coordinates
    required to be integral. *)
val ppl_@CLASS@_contains_integer_point_in_dimensions: @!CLASS@ -> int list -> bool

')
