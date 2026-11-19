dnl Copyright (C) 2001-2010 Roberto Bagnara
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
dnl site: https://bugseng.com/ppl .
m4_divert(-1)

dnl Code for generating the domain elements to be used in the tests.
dnl Note that if a test may change these at all, then a copy should be used.
m4_define(`m4_add_init_class_code', `dnl
let @!TOPOLOGY@@!CLASS@01
  = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 3 Universe;;
ppl_@CLASS@_refine_with_@CONSTRAINER@s
  @!TOPOLOGY@@!CLASS@01 @CONSTRAINER@s01;;
let @!TOPOLOGY@@!CLASS@02
  = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 3 Universe;;
ppl_@CLASS@_refine_with_@CONSTRAINER@s
  @!TOPOLOGY@@!CLASS@02 @CONSTRAINER@s02;;
let @!TOPOLOGY@@!CLASS@03
  = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 3 Universe;;
ppl_@CLASS@_refine_with_@CONSTRAINER@s
  @!TOPOLOGY@@!CLASS@03 @CONSTRAINER@s03;;
print_string_if_noisy "\n";;
')

m4_define(`m4_ocaml_fixture_helpers', `
  let make dimension constraints =
    let domain = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension dimension Universe in
    ppl_@CLASS@_refine_with_constraints domain constraints;
    domain
  in
  let point n = make 1 [v0 =/ linear_expression_of_int n] in
  let copy = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@ in
  let equal = ppl_@CLASS@_equals_@CLASS@ in
  let check_domain label expected actual =
    check label (equal actual expected && ppl_@CLASS@_OK actual)
  in
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension_code', `
let () = run_case (fun () ->
  List.iter (fun dimension ->
    List.iter (fun element ->
      let domain = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension dimension element in
      let name = "ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension" in
      check (name ^ ": dimension") (ppl_@CLASS@_space_dimension domain = dimension);
      check_bool (name ^ ": emptiness") (element = Empty) (ppl_@CLASS@_is_empty domain);
      check_bool (name ^ ": universe") (element = Universe) (ppl_@CLASS@_is_universe domain);
      check (name ^ ": validity") (ppl_@CLASS@_OK domain)
    ) [Empty; Universe]
  ) [0; 1; 3]
);;
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@" in
  List.iter (fun element ->
    let source = ppl_new_@FRIEND@_from_space_dimension 2 element in
    ppl_@A_FRIEND@_refine_with_constraints source
      [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4];
    let expected = if element = Empty
      then ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Empty
      else make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4] in
    check_domain name expected (ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@ source);
    check_bool (name ^ ": source preserved") (element = Empty)
      (ppl_@A_FRIEND@_is_empty source);
    check (name ^ ": source dimension") (ppl_@A_FRIEND@_space_dimension source = 2);
    let source_expected = ppl_new_@FRIEND@_from_space_dimension 2 element in
    ppl_@A_FRIEND@_refine_with_constraints source_expected
      [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4];
    check (name ^ ": source geometry preserved")
      (ppl_@A_FRIEND@_equals_@A_FRIEND@ source source_expected)
  ) [Universe; Empty]
);;
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity" in
  List.iter (fun element ->
    let source = ppl_new_@FRIEND@_from_space_dimension 2 element in
    ppl_@A_FRIEND@_refine_with_constraints source
      [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4];
    let expected = if element = Empty
      then ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Empty
      else make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4] in
    List.iter (fun complexity ->
      check_domain name expected (ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity source complexity)
    ) [Polynomial_Complexity; Simplex_Complexity; Any_Complexity];
    check_bool (name ^ ": source preserved") (element = Empty)
      (ppl_@A_FRIEND@_is_empty source);
    check (name ^ ": source dimension") (ppl_@A_FRIEND@_space_dimension source = 2);
    let source_expected = ppl_new_@FRIEND@_from_space_dimension 2 element in
    ppl_@A_FRIEND@_refine_with_constraints source_expected
      [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4];
    check (name ^ ": source geometry preserved")
      (ppl_@A_FRIEND@_equals_@A_FRIEND@ source source_expected)
  ) [Universe; Empty]
);;
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s" in
  let actual = ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s
    m4_ocaml_@BUILD_REPRESENT@_point_system in
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2;
                             v1 =/ linear_expression_of_int 4]) actual
);;
')

m4_define(`ppl_@CLASS@_@UB_EXACT@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_@UB_EXACT@" in
  let left = point 2 and right = make 1 [] in
  check_bool (name ^ ": exact result") true (ppl_@CLASS@_@UB_EXACT@ left right);
  check_domain (name ^ ": exact geometry") (make 1 []) left;
  check_domain (name ^ ": argument preserved") (make 1 []) right;
  let left = if "@CONSTRAINER@" = "congruence" then point 0
             else make 1 [v0 >=/ linear_expression_of_int 0;
                          v0 <=/ linear_expression_of_int 1] in
  let right = point 3 in
  let before = copy left in
  let powerset = has_prefix "@CLASS@" "Pointset_Powerset_" in
  check_bool (name ^ ": separated operands") powerset (ppl_@CLASS@_@UB_EXACT@ left right);
  let expected = copy before in
  if powerset then ppl_@CLASS@_upper_bound_assign expected right;
  check_domain (name ^ ": separated geometry") expected left;
  check_domain (name ^ ": separated argument preserved") (point 3) right
);;
')

m4_define(`ppl_@CLASS@_swap_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_swap" in
  let left = point 2 and right = point 4 in
  ppl_@CLASS@_swap left right;
  check_domain (name ^ ": first result") (point 4) left;
  check_domain (name ^ ": second result") (point 2) right;
  ppl_@CLASS@_swap left left;
  check_domain (name ^ ": self swap") (point 4) left
);;
')

m4_define(`ppl_@CLASS@_@DIMENSION@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_@DIMENSION@" in
  let empty = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 3 Empty in
  let universe = make 3 [] in
  let plane = make 3 [v0 =/ linear_expression_of_int 2] in
  let singleton = make 3 [v0 =/ linear_expression_of_int 2;
                          v1 =/ linear_expression_of_int 4;
                          v2 =/ linear_expression_of_int 6] in
  List.iter (fun (domain, affine_dimension) ->
    let expected = if "@DIMENSION@" = "space_dimension" then 3 else affine_dimension in
    check name (ppl_@CLASS@_@DIMENSION@ domain = expected);
    check (name ^ ": validity") (ppl_@CLASS@_OK domain)
  ) [(empty, 0); (universe, 3); (plane, 2); (singleton, 0)];
  check (name ^ ": zero dimension") (ppl_@CLASS@_@DIMENSION@ (make 0 []) = 0)
);;
')

m4_define(`m4_ocaml_relation_constraint_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_relation_with_constraint" in
  let case = ref 0 in
  let test domain argument expected =
    incr case;
    let before = copy domain in
    check_relation (name ^ ": case " ^ string_of_int !case) expected (ppl_@CLASS@_relation_with_constraint domain argument);
    check_domain (name ^ ": input preserved") before domain
  in
  let p = point 2 in
  test p (v0 =/ linear_expression_of_int 2) [Is_Included; Saturates];
  test p (v0 >=/ linear_expression_of_int 1) [Is_Included];
  test p (v0 >=/ linear_expression_of_int 3) [Is_Disjoint];
  (* Products retain only the component-proven inclusion/disjointness flags. *)
  test (make 1 []) (v0 >=/ linear_expression_of_int 2)
    (if has_fragment "@CLASS@" "Product_" then [] else [Strictly_Intersects])
);;
')

m4_define(`m4_ocaml_relation_congruence_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_relation_with_congruence" in
  let case = ref 0 in
  let test domain argument expected =
    incr case;
    let before = copy domain in
    check_relation (name ^ ": case " ^ string_of_int !case) expected (ppl_@CLASS@_relation_with_congruence domain argument);
    check_domain (name ^ ": input preserved") before domain
  in
  let p = point 2 in
  test p (v0, linear_expression_of_int 2, Z.of_int 0) [Is_Included; Saturates];
  (* Proper congruences in Grid report inclusion without saturation. *)
  test p (v0, linear_expression_of_int 0, Z.of_int 2)
    (if "@CONSTRAINER@" = "congruence" then [Is_Included]
     else [Is_Included; Saturates]);
  test (point 3) (v0, linear_expression_of_int 0, Z.of_int 2) [Is_Disjoint];
  test (make 1 []) (v0, linear_expression_of_int 0, Z.of_int 2)
    (if has_fragment "@CLASS@" "Product_" then [] else [Strictly_Intersects])
);;
')

m4_define(`m4_ocaml_relation_generator_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_relation_with_generator" in
  let case = ref 0 in
  let test domain argument expected =
    incr case;
    let before = copy domain in
    check_relation (name ^ ": case " ^ string_of_int !case) expected (ppl_@CLASS@_relation_with_generator domain argument);
    check_domain (name ^ ": input preserved") before domain
  in
  let p = make 2 [v0 =/ linear_expression_of_int 2] in
  test p (Point ((Z.of_int 2) */ v0, Z.of_int 1)) [Subsumes];
  test p (Point ((Z.of_int 3) */ v0, Z.of_int 1)) [];
  test p (Ray v1) [Subsumes];
  test p (Ray v0) [];
  test p (Line v1) [Subsumes];
  test p (Line v0) []
);;
')

m4_define(`m4_ocaml_relation_grid_generator_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_relation_with_grid_generator" in
  let case = ref 0 in
  let test domain argument expected =
    incr case;
    let before = copy domain in
    check_relation (name ^ ": case " ^ string_of_int !case) expected (ppl_@CLASS@_relation_with_grid_generator domain argument);
    check_domain (name ^ ": input preserved") before domain
  in
  let p = make 2 [v0 =/ linear_expression_of_int 2] in
  test p (Grid_Point ((Z.of_int 2) */ v0, Z.of_int 1)) [Subsumes];
  test p (Grid_Point ((Z.of_int 3) */ v0, Z.of_int 1)) [];
  test p (Grid_Line v1) [Subsumes];
  test p (Grid_Line v0) [];
  test p (Grid_Parameter (v1, Z.of_int 1)) [Subsumes];
  test p (Grid_Parameter (v0, Z.of_int 1)) []
);;
')

m4_define(`ppl_@CLASS@_relation_with_@RELATION_REPRESENT@_code', `
m4_ocaml_relation_@RELATION_REPRESENT@_test
')

m4_define(`ppl_@CLASS@_get_@CLASS_REPRESENT@s_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_get_@CLASS_REPRESENT@s" in
  let domain = make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4] in
  let before = copy domain in
  let system = ppl_@CLASS@_get_@CLASS_REPRESENT@s domain in
  let reconstructed = ppl_new_@TOPOLOGY@@CLASS@_from_@CLASS_REPRESENT@s system in
  check_domain (name ^ ": reconstructed geometry") before reconstructed;
  check_domain (name ^ ": input preserved") before domain
);;
')

m4_define(`ppl_@CLASS@_@HAS_PROPERTY@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_@HAS_PROPERTY@" in
  let empty = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty in
  let universe = make 1 [] in
  let singleton = point 2 in
  let expected = match "@HAS_PROPERTY@" with
    | "is_empty" -> [true; false; false]
    | "is_universe" -> [false; true; false]
    | "is_bounded" | "is_discrete" -> [true; false; true]
    | "contains_integer_point" -> [false; true; true]
    | "is_topologically_closed" -> [true; true; true]
    | _ -> failwith (name ^ ": missing property oracle")
  in
  List.iter2 (fun expected domain ->
    let before = copy domain in
    check_bool name expected (ppl_@CLASS@_@HAS_PROPERTY@ domain);
    check_domain (name ^ ": input preserved") before domain
  ) expected [empty; universe; singleton];
  if "@HAS_PROPERTY@" = "contains_integer_point" && test_exact_halves "@CLASS@" then (
    let half = make 1 [(Z.of_int 2) */ v0 =/ linear_expression_of_int 1] in
    check_bool (name ^ ": nonintegral singleton") false (ppl_@CLASS@_@HAS_PROPERTY@ half)
  );
  if "@HAS_PROPERTY@" = "is_topologically_closed"
     && ("@TOPOLOGY@" = "NNC_" || test_strict_boundaries "@CLASS@") then (
    let open_interval = make 1 [v0 >/ linear_expression_of_int 0;
                                v0 </ linear_expression_of_int 1] in
    check_bool (name ^ ": open interval") false (ppl_@CLASS@_@HAS_PROPERTY@ open_interval)
  )
);;
')

m4_define(`ppl_@CLASS@_@SIMPLIFY@_code', `
m4_ocaml_@SIMPLIFY@_test
')

m4_define(`ppl_@CLASS@_bounds_from_@ABOVEBELOW@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_bounds_from_@ABOVEBELOW@" in
  let test expected domain expression =
    let before = copy domain in
    check_bool name expected (ppl_@CLASS@_bounds_from_@ABOVEBELOW@ domain expression);
    check_domain (name ^ ": input preserved") before domain
  in
  test true (point 2) v0;
  test false (make 1 []) v0;
  test true (make 1 []) (linear_expression_of_int 7);
  test true (ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty) v0;
  if "@CONSTRAINER@" <> "congruence" then (
    let from_above = "@ABOVEBELOW@" = "above" in
    let lower = make 1 [v0 >=/ linear_expression_of_int 1] in
    let upper = make 1 [v0 <=/ linear_expression_of_int 4] in
    test (not from_above) lower v0;
    test from_above upper v0;
    test from_above lower (Unary_Minus v0);
    test (not from_above) upper (Unary_Minus v0)
  )
);;
')

m4_define(`m4_ocaml_optimization_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_@MAXMIN@$2" in
  let maximize = "@MAXMIN@" = "maximize" in
  let test domain expression expected attained =
    let before = copy domain in
    let (bounded, num, den, included$1) = ppl_@CLASS@_@MAXMIN@$2 domain expression in
    check_bool (name ^ ": bounded") true bounded;
    check_rational (name ^ ": value") expected num den;
    check_bool (name ^ ": attained") attained included;
$3
    check_domain (name ^ ": input preserved") before domain
  in
  let refused domain =
    let before = copy domain in
    let (bounded, _, _, _$4) = ppl_@CLASS@_@MAXMIN@$2 domain v0 in
    check_bool (name ^ ": no optimum") false bounded;
    check_domain (name ^ ": refused input preserved") before domain
  in
  refused (make 1 []);
  refused (ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty);
  let expression = (Z.of_int 3) */ v0 +/ linear_expression_of_int 1 in
  let grid = "@CONSTRAINER@" = "congruence" in
  let bounded = if grid then point 2 else make 1
    [v0 >=/ linear_expression_of_int 1; v0 <=/ linear_expression_of_int 4] in
  test bounded expression (Q.of_int (if grid then 7 else if maximize then 13 else 4)) true;
  test bounded ((Z.of_int (-2)) */ v0 +/ linear_expression_of_int 5)
    (Q.of_int (if grid then 1 else if maximize then 3 else -3)) true;
  if not grid then (
    let one_sided = if maximize then make 1 [v0 <=/ linear_expression_of_int 4]
                    else make 1 [v0 >=/ linear_expression_of_int 1] in
    test one_sided expression (Q.of_int (if maximize then 13 else 4)) true
  );
  if test_exact_halves "@CLASS@" then (
    let half = if grid then make 1 [(Z.of_int 2) */ v0 =/ linear_expression_of_int 1]
      else make 1 [(Z.of_int 2) */ v0 >=/ linear_expression_of_int 1;
                   (Z.of_int 2) */ v0 <=/ linear_expression_of_int 3] in
    test half expression (Q.of_ints (if grid || not maximize then 5 else 11) 2) true
  );
  if "@TOPOLOGY@" = "NNC_" || test_strict_boundaries "@CLASS@" then (
    let open_interval = make 1 [v0 >/ linear_expression_of_int 1;
                                v0 </ linear_expression_of_int 4] in
    test open_interval expression (Q.of_int (if maximize then 13 else 4)) false
  )
);;
')

m4_define(`ppl_@CLASS@_@MAXMIN@_code', `
m4_ocaml_optimization_test(`', `', `', `')
')

m4_define(`ppl_@CLASS@_@MAXMIN@_with_point_code', `
m4_ocaml_optimization_test(`, witness', `_with_point', `    let (expression_at_point, divisor, is_point) = match witness with
      | Point (e,d) -> (e,d,true)
      | Closure_Point (e,d) -> (e,d,false)
      | _ -> failwith (name ^ ": optimum witness is not a point")
    in
    check_bool (name ^ ": witness kind") attained is_point;
    check (name ^ ": positive witness divisor") (Z.sign divisor > 0);
    let coordinate = Q.make (homogeneous_coefficient 0 expression_at_point) divisor in
    check (name ^ ": witness objective")
      (Q.equal (eval_linear_expression [coordinate] expression) expected);
    let witness_domain = make 1
      [divisor */ v0 =/ Coefficient (homogeneous_coefficient 0 expression_at_point)] in
    let closure = copy domain in
    if not attained then ppl_@CLASS@_topological_closure_assign closure;
    check_bool (name ^ ": witness membership") true
      (ppl_@CLASS@_contains_@CLASS@ closure witness_domain);', `, _')
')

m4_define(`ppl_@CLASS@_@COMPARISON@_@CLASS@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_@COMPARISON@_@CLASS@" in
  let universe = make 1 [] and p = point 2 and q = point 4 in
  let empty = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty in
  let expected = match "@COMPARISON@" with
    | "contains" | "geometrically_covers" -> [true; false; true; false; true; true]
    | "strictly_contains" ->
        (* Powerset strictness quantifies over the right-hand disjuncts. *)
        [true; false; false; false; true; has_prefix "@CLASS@" "Pointset_Powerset_"]
    | "is_disjoint_from" -> [false; false; false; true; true; true]
    | "geometrically_equals" -> [false; false; true; false; false; true]
    | _ -> failwith (name ^ ": missing comparison oracle")
  in
  let case = ref 0 in
  List.iter2 (fun expected (left, right) ->
    incr case;
    let name = name ^ ": case " ^ string_of_int !case in
    let before_left = copy left and before_right = copy right in
    check_bool name expected (ppl_@CLASS@_@COMPARISON@_@CLASS@ left right);
    check_domain (name ^ ": left preserved") before_left left;
    check_domain (name ^ ": right preserved") before_right right
  ) expected [(universe,p); (p,universe); (p,copy p); (p,q); (p,empty); (empty,empty)]
);;
')

m4_define(`ppl_@CLASS@_equals_@CLASS@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_equals_@CLASS@" in
  let p = point 2 and q = point 4 in
  let before_p = copy p and before_q = copy q in
  check_bool (name ^ ": equal copies") true (equal p (copy p));
  check_bool (name ^ ": different points") false (equal p q);
  check_bool (name ^ ": point and universe") false (equal p (make 1 []));
  check_domain (name ^ ": first preserved") before_p p;
  check_domain (name ^ ": second preserved") before_q q
);;
')

m4_define(`ppl_@CLASS@_OK_code',
`
print_string_if_noisy "testing ppl_@CLASS@_OK: ";;
check "ppl_@CLASS@_OK"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01
               && ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@02);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_code', `
m4_ocaml_add_@CLASS_REPRESENT@_test
')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@s_code', `
m4_ocaml_add_@CLASS_REPRESENT@s_test
')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@_code', `
m4_ocaml_refine_with_@REFINE_REPRESENT@_test
')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s_code', `
m4_ocaml_refine_with_@REFINE_REPRESENT@s_test
')

m4_define(`ppl_@CLASS@_@BINOP@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_@BINOP@" in
  let operation = "@BINOP@" in
  let left = point 2 in
  let right = if operation = "upper_bound_assign" || operation = "poly_hull_assign"
    then make 1 [] else if operation = "time_elapse_assign" then point 1
    else point 4 in
  let before_right = copy right in
  ppl_@CLASS@_@BINOP@ left right;
  let expected = match operation with
    | "minkowski_sum_assign" -> point 6
    | "intersection_assign" -> ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty
    | "upper_bound_assign" | "poly_hull_assign" -> make 1 []
    | "difference_assign" | "poly_difference_assign" -> point 2
    | "concatenate_assign" -> make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]
    | "time_elapse_assign" -> make 1 [v0 >=/ linear_expression_of_int 2]
    | _ -> failwith (name ^ ": missing operation oracle") in
  if operation = "time_elapse_assign" then
    ppl_@CLASS@_refine_with_congruences expected [(v0, linear_expression_of_int 0, Z.of_int 1)];
  check_domain name expected left;
  check_domain (name ^ ": argument preserved") before_right right;
  if operation = "difference_assign" || operation = "poly_difference_assign" then (
    let same = point 2 in
    ppl_@CLASS@_@BINOP@ same (point 2);
    check_domain (name ^ ": removed singleton")
      (ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty) same
  )
);;
')

m4_define(`ppl_@CLASS@_simplify_using_context_assign_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_simplify_using_context_assign" in
  List.iter (fun overlapping ->
    let domain = point 2 in
    let context = point (if overlapping then 2 else 4) in
    let before_context = copy context in
    let answer = ppl_@CLASS@_simplify_using_context_assign domain context in
    check_bool (name ^ ": intersection status") overlapping answer;
    let intersection = copy domain in
    ppl_@CLASS@_intersection_assign intersection context;
    let expected = if overlapping then point 2
      else ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty in
    check_domain (name ^ ": contextual equivalence") expected intersection;
    check_domain (name ^ ": context preserved") before_context context
  ) [true; false]
);;
')

dnl These positive integral fixtures make forward and inverse evaluations exact
dnl even with native unsigned interval endpoints.
m4_define(`ppl_@CLASS@_@AFFIMAGE@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_@AFFIMAGE@" in
  let preimage = "@AFFIMAGE@" = "affine_preimage" in
  let domain = make 2 [v0 =/ linear_expression_of_int (if preimage then 6 else 2);
                       v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_@AFFIMAGE@ domain 0
    ((Z.of_int 3) */ v0) (Z.of_int 1);
  check_domain name
    (make 2 [v0 =/ linear_expression_of_int (if preimage then 2 else 6);
             v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`ppl_@CLASS@_bounded_@AFFIMAGE@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_bounded_@AFFIMAGE@" in
  let preimage = "@AFFIMAGE@" = "affine_preimage" in
  let domain = make 2 [v0 =/ linear_expression_of_int (if preimage then 4 else 2);
                       v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_bounded_@AFFIMAGE@ domain 0
    ((Z.of_int 2) */ v0) ((Z.of_int 4) */ v0) (Z.of_int 1);
  let constraints = [v1 =/ linear_expression_of_int 4] in
  let constraints = if "@CONSTRAINER@" = "congruence" then constraints
    else (v0 >=/ linear_expression_of_int (if preimage then 1 else 4))
         :: (v0 <=/ linear_expression_of_int (if preimage then 2 else 8)) :: constraints in
  check_domain name (make 2 constraints) domain
);;
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_generalized_@AFFIMAGE@" in
  let preimage = "@AFFIMAGE@" = "affine_preimage" in
  let domain = make 2 [v0 =/ linear_expression_of_int (if preimage then 6 else 2);
                       v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_generalized_@AFFIMAGE@ domain 0 Equal_RS
    ((Z.of_int 3) */ v0) (Z.of_int 1);
  check_domain name
    (make 2 [v0 =/ linear_expression_of_int (if preimage then 2 else 6);
             v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs" in
  let preimage = "@AFFIMAGE@" = "affine_preimage" in
  let domain = make 3 [v0 =/ linear_expression_of_int (if preimage then 3 else 2);
                       v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs domain (v1 -/ v0) Equal_RS
    (linear_expression_of_int 1);
  let constraints = [v2 =/ linear_expression_of_int 6] in
  let constraints = if preimage then constraints else
    (v1 -/ v0 =/ linear_expression_of_int 1) :: constraints in
  check_domain name (make 3 constraints) domain;
  if preimage then (
    let impossible = make 3 [v0 =/ linear_expression_of_int 2;
                             v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
    ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs impossible (v1 -/ v0) Equal_RS
      (linear_expression_of_int 1);
    check_domain (name ^ ": inconsistent postcondition")
      (ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 3 Empty) impossible
  )
);;
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence" in
  let preimage = "@AFFIMAGE@" = "affine_preimage" in
  let domain = make 2 [v0 =/ linear_expression_of_int (if preimage then 5 else 2);
                       v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence domain 0 Equal_RS
    ((Z.of_int 2) */ v0 +/ linear_expression_of_int 1) (Z.of_int 1) (Z.of_int 3);
  let expected = make 2 [v1 =/ linear_expression_of_int 4] in
  let congruence = if preimage
    then ((Z.of_int 2) */ v0, linear_expression_of_int 4, Z.of_int 3)
    else (v0, linear_expression_of_int 5, Z.of_int 3) in
  ppl_@CLASS@_refine_with_congruences expected [congruence];
  check_domain name expected domain
);;
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence" in
  let preimage = "@AFFIMAGE@" = "affine_preimage" in
  let domain = make 3 [v0 =/ linear_expression_of_int (if preimage then 3 else 2);
                       v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence domain (v0 +/ v1) Equal_RS
    (linear_expression_of_int 7) (Z.of_int 3);
  let expected = make 3 [v2 =/ linear_expression_of_int 6] in
  if not preimage then ppl_@CLASS@_refine_with_congruences expected
    [(v0 +/ v1, linear_expression_of_int 7, Z.of_int 3)];
  check_domain name expected domain;
  if preimage then (
    let impossible = make 3 [v0 =/ linear_expression_of_int 2;
                             v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
    ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence impossible (v0 +/ v1) Equal_RS
      (linear_expression_of_int 7) (Z.of_int 3);
    check_domain (name ^ ": inconsistent modular postcondition")
      (ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 3 Empty) impossible
  )
);;
')

m4_define(`ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@" in
  let domain = point 2 in
  ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@ domain 2;
  let constraints = [v0 =/ linear_expression_of_int 2] in
  let constraints = if "@EMBEDPROJECT@" = "and_embed" then constraints else
    (v1 =/ linear_expression_of_int 0) :: (v2 =/ linear_expression_of_int 0) :: constraints in
  check_domain name (make 3 constraints) domain;
  check (name ^ ": dimension") (ppl_@CLASS@_space_dimension domain = 3)
);;
')

m4_define(`ppl_@CLASS@_remove_space_dimensions_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_remove_space_dimensions" in
  let domain = make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_remove_space_dimensions domain [];
  check_domain (name ^ ": empty selection") (make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6]) domain;
  ppl_@CLASS@_remove_space_dimensions domain [0; 2];
  check_domain name (point 4) domain;
  check (name ^ ": dimension") (ppl_@CLASS@_space_dimension domain = 1)
);;
')

m4_define(`ppl_@CLASS@_remove_higher_space_dimensions_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_remove_higher_space_dimensions" in
  let domain = make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_remove_higher_space_dimensions domain 1;
  check_domain name (point 2) domain;
  ppl_@CLASS@_remove_higher_space_dimensions domain 0;
  check_domain (name ^ ": all dimensions removed") (make 0 []) domain
);;
')

m4_define(`ppl_@CLASS@_expand_space_dimension_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_expand_space_dimension" in
  let domain = make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_expand_space_dimension domain 0 2;
  check_domain name (make 4 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4;
                             v2 =/ linear_expression_of_int 2; Variable 3 =/ linear_expression_of_int 2]) domain
);;
')

m4_define(`ppl_@CLASS@_fold_space_dimensions_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_fold_space_dimensions" in
  let domain = make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_fold_space_dimensions domain [1; 2] 0;
  let expected = if "@CONSTRAINER@" = "congruence" then make 1 [] else make 1
    [v0 >=/ linear_expression_of_int 2; v0 <=/ linear_expression_of_int 6] in
  (* Grid components retain the period generated by the three even values. *)
  ppl_@CLASS@_refine_with_congruences expected [(v0, linear_expression_of_int 0, Z.of_int 2)];
  check_domain name expected domain
);;
')

m4_define(`ppl_@CLASS@_map_space_dimensions_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_map_space_dimensions" in
  let domain = make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_map_space_dimensions domain [(0,1); (1,2); (2,0)];
  check_domain (name ^ ": permutation")
    (make 3 [v0 =/ linear_expression_of_int 6; v1 =/ linear_expression_of_int 2;
              v2 =/ linear_expression_of_int 4]) domain;
  ppl_@CLASS@_map_space_dimensions domain [(0,0); (2,1)];
  check_domain (name ^ ": projection")
    (make 2 [v0 =/ linear_expression_of_int 6; v1 =/ linear_expression_of_int 4]) domain;
  ppl_@CLASS@_map_space_dimensions domain [];
  check_domain (name ^ ": empty codomain") (make 0 []) domain
);;
')

m4_define(`ppl_@CLASS@_constrains_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_constrains" in
  let domain = make 2 [v0 =/ linear_expression_of_int 2] in
  let before = copy domain in
  check_bool (name ^ ": fixed coordinate") true (ppl_@CLASS@_constrains domain 0);
  check_bool (name ^ ": free coordinate") false (ppl_@CLASS@_constrains domain 1);
  check_domain (name ^ ": query preserves input") before domain;
  ppl_@CLASS@_map_space_dimensions domain [(0,1); (1,0)];
  check_domain (name ^ ": permuted geometry")
    (make 2 [v1 =/ linear_expression_of_int 2]) domain;
  check_bool (name ^ ": permuted free coordinate") false (ppl_@CLASS@_constrains domain 0);
  check_bool (name ^ ": permuted fixed coordinate") true (ppl_@CLASS@_constrains domain 1)
);;
')

m4_define(`ppl_@CLASS@_unconstrain_space_dimension_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_unconstrain_space_dimension" in
  let domain = make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_unconstrain_space_dimension domain 1;
  check_domain name (make 3 [v0 =/ linear_expression_of_int 2;
                             v2 =/ linear_expression_of_int 6]) domain
);;
')

m4_define(`ppl_@CLASS@_unconstrain_space_dimensions_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_unconstrain_space_dimensions" in
  let domain = make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_unconstrain_space_dimensions domain [];
  check_domain (name ^ ": empty selection") (make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6]) domain;
  ppl_@CLASS@_unconstrain_space_dimensions domain [0; 2];
  check_domain name (make 3 [v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`ppl_@CLASS@_@MEMBYTES@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_@MEMBYTES@" in
  let domain = point 2 in
  let before = copy domain in
  let external_bytes = ppl_@CLASS@_external_memory_in_bytes domain in
  let total_bytes = ppl_@CLASS@_total_memory_in_bytes domain in
  check name (external_bytes >= 0 && total_bytes > 0 && total_bytes >= external_bytes);
  check_domain (name ^ ": input preserved") before domain
);;
')

dnl Test widening geometry independently of the shared three-dimensional fixtures.
m4_define(`m4_ocaml_widening_test', `
let () = run_case (fun () ->
  let name = "ppl_@CLASS@_$1" in
  let make system =
    let domain = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Universe in
    ppl_@CLASS@_refine_with_@CONSTRAINER@s domain system;
    domain
  in
  let copy = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@ in
  let equal = ppl_@CLASS@_equals_@CLASS@ in
  let initial = make @CONSTRAINER@s_widen_current in
  let previous = make @CONSTRAINER@s_widen_previous in
  let previous_copy = copy previous in
  let expected = make @CONSTRAINER@s_widen_expected in
  check (name ^ ": distinct, ordered operands")
    (ppl_@CLASS@_contains_@CLASS@ initial previous
     && not (equal initial previous) && not (equal initial expected));
  let plain = copy initial in
  ppl_@CLASS@_$1 plain previous $2;
  check (name ^ ": tokenless result")
    (equal plain expected && ppl_@CLASS@_OK plain);
  let zero = copy initial in
  let remaining = ppl_@CLASS@_$1_with_tokens zero previous $2 0 in
  check (name ^ ": zero-token result")
    (remaining = 0 && equal zero expected && ppl_@CLASS@_OK zero);
  let delayed = copy initial in
  let remaining = ppl_@CLASS@_$1_with_tokens delayed previous $2 2 in
  check (name ^ ": first delayed step")
    (remaining = 1 && equal delayed initial && ppl_@CLASS@_OK delayed);
  let remaining = ppl_@CLASS@_$1_with_tokens delayed previous $2 remaining in
  check (name ^ ": last delayed step")
    (remaining = 0 && equal delayed initial && ppl_@CLASS@_OK delayed);
  let remaining = ppl_@CLASS@_$1_with_tokens delayed previous $2 remaining in
  check (name ^ ": exhausted-token result")
    (remaining = 0 && equal delayed expected && ppl_@CLASS@_OK delayed);
  let remaining = ppl_@CLASS@_$1_with_tokens delayed previous $2 2 in
  check (name ^ ": stable result preserves tokens")
    (remaining = 2 && equal delayed expected && ppl_@CLASS@_OK delayed);
  check (name ^ ": previous operand preserved")
    (equal previous previous_copy && ppl_@CLASS@_OK previous)
);;
')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_code',
`m4_ocaml_widening_test(`@WIDEN@_widening_assign', `')')
m4_define(`ppl_@CLASS@_widening_assign_code',
`m4_ocaml_widening_test(`widening_assign', `')')
m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_code',
`m4_ocaml_widening_test(`@EXTRAPOLATION@_extrapolation_assign', `')')
m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_code',
`m4_ocaml_widening_test(`@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign', `@CONSTRAINER@s_widen_limits')')

dnl The ordinary schemas above exercise both OCaml entry points together.
m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens_code', `')
m4_define(`ppl_@CLASS@_widening_assign_with_tokens_code', `')
m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens_code', `')
m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens_code', `')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign_code', `
let () = run_case (fun () ->
  let name = "ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign" in
  let make system =
    let domain = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Universe in
    ppl_@CLASS@_refine_with_constraints domain system;
    domain
  in
  let equal = ppl_@CLASS@_equals_@CLASS@ in
  let upper = make constraints_widen_current in
  let lower = make constraints_widen_previous in
  let expected = make constraints_widen_current in
  check (name ^ ": distinct, ordered operands")
    (ppl_@CLASS@_contains_@CLASS@ upper lower && not (equal upper lower));
  (* CC76 stores upper Delta lower in the receiver lower. *)
  ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign lower upper;
  check (name ^ ": narrowed receiver")
    (equal lower expected && ppl_@CLASS@_OK lower);
  check (name ^ ": upper operand preserved")
    (equal upper expected && ppl_@CLASS@_OK upper)
);;
')

m4_define(`ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign" in
  let grid = "@CONSTRAINER@" = "congruence" in
  let current = if grid then make 1 [] else make 1 [v0 >=/ linear_expression_of_int 0; v0 <=/ linear_expression_of_int 10] in
  let previous = if grid then make 1 [] else make 1 [v0 >=/ linear_expression_of_int 0; v0 <=/ linear_expression_of_int 9] in
  if grid then (
    ppl_@CLASS@_refine_with_congruences current [(v0, linear_expression_of_int 0, Z.of_int 1)];
    ppl_@CLASS@_refine_with_congruences previous [(v0, linear_expression_of_int 0, Z.of_int 4)]
  );
  let before = copy current and before_previous = copy previous in
  check (name ^ ": ascending inputs") (ppl_@CLASS@_contains_@CLASS@ current previous && not (equal current previous));
  ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign current previous;
  let expected = if grid then make 1 [] else make 1 [v0 >=/ linear_expression_of_int 0] in
  check_bool (name ^ ": widening contains current") true (ppl_@CLASS@_contains_@CLASS@ current before);
  check_bool (name ^ ": widened geometry") true (ppl_@CLASS@_geometrically_equals_@CLASS@ current expected);
  check_domain (name ^ ": previous preserved") before_previous previous;
  if "@A_DISJUNCT_WIDEN@" = "CC76" then (
    let fixed = make 1 [v0 <=/ linear_expression_of_int (-4)] in
    let expected = make 1 [v0 >=/ linear_expression_of_int 0] in
    ppl_@CLASS@_upper_bound_assign expected fixed;
    let initial = point 0 in
    ppl_@CLASS@_upper_bound_assign initial fixed;
    let rec advance previous step =
      check (name ^ ": finite stabilization") (step <= 12);
      if step <= 12 then (
        let current = copy previous in
        let input = make 1 [v0 >=/ linear_expression_of_int 0; v0 <=/ linear_expression_of_int step] in
        ppl_@CLASS@_upper_bound_assign current input;
        let before = copy current and saved = copy previous in
        ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign current previous;
        check (name ^ ": history coverage") (ppl_@CLASS@_contains_@CLASS@ current before && ppl_@CLASS@_OK current);
        check_domain (name ^ ": history operand preserved") saved previous;
        if ppl_@CLASS@_geometrically_equals_@CLASS@ current previous then
          check (name ^ ": stabilized future coverage") (ppl_@CLASS@_geometrically_covers_@CLASS@ current expected)
        else advance current (step + 1)
      )
    in advance initial 1
  )
);;
')

m4_define(`ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign" in
  let grid = "@CONSTRAINER@" = "congruence" in
  let current = if grid then make 1 [] else make 1 [v0 >=/ linear_expression_of_int 0; v0 <=/ linear_expression_of_int 10] in
  let previous = if grid then make 1 [] else make 1 [v0 >=/ linear_expression_of_int 0; v0 <=/ linear_expression_of_int 9] in
  if grid then (
    ppl_@CLASS@_refine_with_congruences current [(v0, linear_expression_of_int 0, Z.of_int 1)];
    ppl_@CLASS@_refine_with_congruences previous [(v0, linear_expression_of_int 0, Z.of_int 4)]
  );
  let before = copy current and before_previous = copy previous in
  check (name ^ ": ascending inputs") (ppl_@CLASS@_contains_@CLASS@ current previous && not (equal current previous));
  ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign current previous 1;
  let expected = if grid then make 1 [] else make 1 [v0 >=/ linear_expression_of_int 0] in
  check_bool (name ^ ": widening contains current") true (ppl_@CLASS@_contains_@CLASS@ current before);
  check_bool (name ^ ": widened geometry") true (ppl_@CLASS@_geometrically_equals_@CLASS@ current expected);
  check_domain (name ^ ": previous preserved") before_previous previous
);;
')

m4_define(`m4_ocaml_powerset_fixture_helpers', `
m4_ocaml_fixture_helpers
  let make_set values =
    let domain = ppl_new_@CLASS@_from_space_dimension 1 Empty in
    List.iter (fun n -> ppl_@CLASS@_upper_bound_assign domain (point n)) values;
    domain
  in
  let check_set label values domain =
    check_bool label true
      (ppl_@CLASS@_geometrically_equals_@CLASS@ domain (make_set values));
    check (label ^ ": size") (ppl_@CLASS@_size domain = List.length values);
    check (label ^ ": validity") (ppl_@CLASS@_OK domain)
  in
')

m4_define(`ppl_@CLASS@_@BEGINEND@_iterator_code', `
let () = run_case (fun () ->
m4_ocaml_powerset_fixture_helpers
  let name = "ppl_@CLASS@_@BEGINEND@_iterator" in
  let domain = make_set [0; 2; 4] in
  let cursor = ppl_@CLASS@_@BEGINEND@_iterator domain in
  let same = ppl_@CLASS@_iterator_equals_iterator in
  check_bool (name ^ ": position") true
    (same cursor (if "@BEGINEND@" = "begin" then ppl_@CLASS@_begin_iterator domain
                  else ppl_@CLASS@_end_iterator domain));
  check_bool (name ^ ": nonempty range") false
    (same (ppl_@CLASS@_begin_iterator domain) (ppl_@CLASS@_end_iterator domain));
  let empty = make_set [] in
  check_bool (name ^ ": empty range") true
    (same (ppl_@CLASS@_begin_iterator empty) (ppl_@CLASS@_end_iterator empty));
  check_set (name ^ ": input preserved") [0; 2; 4] domain
);;
')

m4_define(`ppl_@CLASS@_iterator_equals_iterator_code', `
let () = run_case (fun () ->
m4_ocaml_powerset_fixture_helpers
  let name = "ppl_@CLASS@_iterator_equals_iterator" in
  let domain = make_set [0; 2; 4] in
  let first = ppl_@CLASS@_begin_iterator domain in
  let duplicate = ppl_@CLASS@_begin_iterator domain in
  check_bool (name ^ ": equal positions") true
    (ppl_@CLASS@_iterator_equals_iterator first duplicate);
  check_bool (name ^ ": different positions") false
    (ppl_@CLASS@_iterator_equals_iterator first (ppl_@CLASS@_end_iterator domain));
  check_set (name ^ ": input preserved") [0; 2; 4] domain
);;
')

m4_define(`ppl_new_@CLASS@_iterator_from_iterator_code', `
let () = run_case (fun () ->
m4_ocaml_powerset_fixture_helpers
  let name = "ppl_new_@CLASS@_iterator_from_iterator" in
  let domain = make_set [0; 2; 4] in
  let first = ppl_@CLASS@_begin_iterator domain in
  let duplicate = ppl_new_@CLASS@_iterator_from_iterator first in
  check_bool (name ^ ": copied position") true
    (ppl_@CLASS@_iterator_equals_iterator first duplicate);
  ppl_@CLASS@_increment_iterator duplicate;
  check_bool (name ^ ": independent cursor") false
    (ppl_@CLASS@_iterator_equals_iterator first duplicate);
  check_bool (name ^ ": source cursor preserved") true
    (ppl_@CLASS@_iterator_equals_iterator first (ppl_@CLASS@_begin_iterator domain));
  check_set (name ^ ": input preserved") [0; 2; 4] domain;
  powerset_iterator_lifetimes
    (fun () -> ppl_new_@CLASS@_from_space_dimension 1 Universe)
    ppl_@CLASS@_begin_iterator ppl_@CLASS@_end_iterator
    ppl_new_@CLASS@_iterator_from_iterator
    ppl_@CLASS@_increment_iterator ppl_@CLASS@_decrement_iterator
    ppl_@CLASS@_iterator_equals_iterator
    ppl_@CLASS@_drop_disjunct ppl_@CLASS@_drop_disjuncts
    (fun p -> ppl_@CLASS@_refine_with_constraint p (v0 =/ linear_expression_of_int 1))
    ppl_@CLASS@_is_empty ppl_@CLASS@_swap ppl_@CLASS@_size
    ppl_@CLASS@_space_dimension ppl_@CLASS@_OK ppl_@CLASS@_ascii_dump
);;
')

m4_define(`ppl_@CLASS@_@INCDEC@_iterator_code', `
let () = run_case (fun () ->
m4_ocaml_powerset_fixture_helpers
  let name = "ppl_@CLASS@_@INCDEC@_iterator" in
  let domain = make_set [0; 2; 4] in
  let increment = "@INCDEC@" = "increment" in
  let cursor = if increment then ppl_@CLASS@_begin_iterator domain
               else ppl_@CLASS@_end_iterator domain in
  let boundary = if increment then ppl_@CLASS@_end_iterator domain
                 else ppl_@CLASS@_begin_iterator domain in
  for step = 1 to 3 do
    let before = ppl_new_@CLASS@_iterator_from_iterator cursor in
    ppl_@CLASS@_@INCDEC@_iterator cursor;
    check_bool (name ^ ": cursor advanced") false
      (ppl_@CLASS@_iterator_equals_iterator cursor before);
    check_bool (name ^ ": intermediate position") (step = 3)
      (ppl_@CLASS@_iterator_equals_iterator cursor boundary)
  done;
  check_set (name ^ ": input preserved") [0; 2; 4] domain
);;
')

m4_define(`ppl_@CLASS@_add_disjunct_code', `
let () = run_case (fun () ->
m4_ocaml_powerset_fixture_helpers
  let name = "ppl_@CLASS@_add_disjunct" in
  let domain = make_set [] in
  let disjunct = ppl_new_@DISJUNCT_TOPOLOGY@@DISJUNCT@_from_space_dimension 1 Universe in
  ppl_@DISJUNCT@_refine_with_constraints disjunct [v0 =/ linear_expression_of_int 4];
  ppl_@CLASS@_add_disjunct domain disjunct;
  check_set (name ^ ": inserted geometry") [4] domain;
  ppl_@DISJUNCT@_affine_image disjunct 0 (linear_expression_of_int 6) (Z.of_int 1);
  check_set (name ^ ": independent disjunct copy") [4] domain
);;
')

dnl Exercise result factories on valid tagged disjunct pointers.
m4_define(`m4_ocaml_borrowed_polyhedron_results', `
  let owned = ppl_new_@DISJUNCT_TOPOLOGY@@DISJUNCT@_from_space_dimension 2 Universe in
  let borrow dimension =
    let owner = ppl_new_@CLASS@_from_space_dimension dimension Universe in
    ppl_@CLASS@_get_disjunct (ppl_@CLASS@_begin_iterator owner)
  in
  let borrowed = borrow 2 in
  Gc.full_major (); Gc.compact ();
  let same label a b =
    check label (ppl_Polyhedron_equals_Polyhedron a b && ppl_Polyhedron_OK b)
  in
  let same_pair label (a,b) (x,y) = same label a x; same label b y in
  List.iter (fun factory -> same (name ^ ": borrowed ranking")
      (factory owned) (factory borrowed))
    [ppl_all_affine_ranking_functions_MS_@DISJUNCT_TOPOLOGY@@DISJUNCT@;
     ppl_all_affine_ranking_functions_PR_@DISJUNCT_TOPOLOGY@@DISJUNCT@];
  same_pair (name ^ ": borrowed quasi ranking")
    (ppl_all_affine_quasi_ranking_functions_MS_@DISJUNCT_TOPOLOGY@@DISJUNCT@ owned)
    (ppl_all_affine_quasi_ranking_functions_MS_@DISJUNCT_TOPOLOGY@@DISJUNCT@ borrowed);
  let before = ppl_new_@DISJUNCT_TOPOLOGY@@DISJUNCT@_from_space_dimension 1 Universe in
  let borrowed_before = borrow 1 in
  List.iter (fun factory -> same (name ^ ": borrowed ranking pair inputs")
      (factory before owned) (factory borrowed_before borrowed))
    [ppl_all_affine_ranking_functions_MS_@DISJUNCT_TOPOLOGY@@DISJUNCT@_2;
     ppl_all_affine_ranking_functions_PR_@DISJUNCT_TOPOLOGY@@DISJUNCT@_2];
  same_pair (name ^ ": borrowed quasi ranking pair inputs")
    (ppl_all_affine_quasi_ranking_functions_MS_@DISJUNCT_TOPOLOGY@@DISJUNCT@_2 before owned)
    (ppl_all_affine_quasi_ranking_functions_MS_@DISJUNCT_TOPOLOGY@@DISJUNCT@_2 borrowed_before borrowed);
m4_ifelse(m4_get_interface_name_counter(`Pointset_Powerset_NNC_Polyhedron'), `', `', `
  let (intersection, rest) = ppl_Polyhedron_linear_partition borrowed borrowed in
  same (name ^ ": borrowed partition intersection") owned intersection;
  check (name ^ ": borrowed partition remainder")
    (ppl_Pointset_Powerset_NNC_Polyhedron_is_empty rest);
')
')

m4_define(`m4_ocaml_borrowed_grid_results', `
  let owned = ppl_new_Grid_from_space_dimension 2 Universe in
  let borrowed =
    let owner = ppl_new_@CLASS@_from_space_dimension 2 Universe in
    ppl_@CLASS@_get_disjunct (ppl_@CLASS@_begin_iterator owner)
  in
  Gc.full_major (); Gc.compact ();
  let (intersection, rest, finite) = ppl_Grid_approximate_partition borrowed borrowed in
  check (name ^ ": borrowed grid partition intersection")
    (ppl_Grid_equals_Grid owned intersection && ppl_Grid_OK intersection);
  check (name ^ ": borrowed grid partition remainder")
    (finite && ppl_Pointset_Powerset_Grid_is_empty rest);
')

m4_define(`ppl_@CLASS@_get_disjunct_code', `
let () = run_case (fun () ->
m4_ocaml_powerset_fixture_helpers
  let name = "ppl_@CLASS@_get_disjunct" in
m4_ifelse(m4_current_interface, `Pointset_Powerset_C_Polyhedron', `m4_ocaml_borrowed_polyhedron_results',
          m4_current_interface, `Pointset_Powerset_NNC_Polyhedron', `m4_ocaml_borrowed_polyhedron_results',
          m4_current_interface, `Pointset_Powerset_Grid', `m4_ocaml_borrowed_grid_results')

  let body_point n =
    let domain = ppl_new_@DISJUNCT_TOPOLOGY@@DISJUNCT@_from_space_dimension 1 Universe in
    ppl_@DISJUNCT@_refine_with_constraints domain [v0 =/ linear_expression_of_int n];
    domain
  in
  let domain = make_set [0; 2; 4] in
  let cursor = ppl_@CLASS@_begin_iterator domain in
  let seen = ref [] in
  for step = 1 to 3 do
    check_bool (name ^ ": valid position") false
      (ppl_@CLASS@_iterator_equals_iterator cursor (ppl_@CLASS@_end_iterator domain));
    let disjunct = ppl_@CLASS@_get_disjunct cursor in
    let matches = List.filter (fun n ->
      ppl_@DISJUNCT@_equals_@DISJUNCT@ disjunct (body_point n)) [0; 2; 4] in
    check (name ^ ": expected disjunct") (List.length matches = 1);
    let n = List.hd matches in
    check (name ^ ": distinct disjunct") (not (List.mem n !seen));
    check (name ^ ": disjunct validity") (ppl_@DISJUNCT@_OK disjunct);
    seen := n :: !seen;
    ppl_@CLASS@_increment_iterator cursor
  done;
  check (name ^ ": all disjuncts") (List.sort compare !seen = [0; 2; 4]);
  check_bool (name ^ ": end position") true
    (ppl_@CLASS@_iterator_equals_iterator cursor (ppl_@CLASS@_end_iterator domain));
  check_set (name ^ ": owner preserved") [0; 2; 4] domain;
  (* Derive position identities from checked disjuncts instead of imposing an order. *)
  let ordered = List.rev !seen in
  let middle = ppl_@CLASS@_begin_iterator domain in
  ppl_@CLASS@_increment_iterator middle;
  let after_middle = ppl_new_@CLASS@_iterator_from_iterator middle in
  ppl_@CLASS@_increment_iterator after_middle;
  ppl_@CLASS@_drop_disjuncts domain middle after_middle;
  check_set (name ^ ": partial range survivors") [List.nth ordered 0; List.nth ordered 2] domain;
  ppl_@CLASS@_drop_disjunct domain (ppl_@CLASS@_begin_iterator domain);
  check_set (name ^ ": single deletion survivor") [List.nth ordered 2] domain;
  powerset_disjunct_lifetimes
    (fun () -> ppl_new_@CLASS@_from_space_dimension 1 Universe)
    ppl_@CLASS@_begin_iterator ppl_@CLASS@_end_iterator
    ppl_@CLASS@_get_disjunct
    ppl_new_@DISJUNCT_TOPOLOGY@@DISJUNCT@_from_@DISJUNCT_TOPOLOGY@@DISJUNCT@
    ppl_@DISJUNCT@_space_dimension
    (fun p -> ppl_@DISJUNCT@_refine_with_constraint p (v0 =/ linear_expression_of_int 1))
    ppl_@CLASS@_add_disjunct
    (fun p -> ppl_@CLASS@_refine_with_constraint p (v0 =/ linear_expression_of_int 1))
);;
')

m4_define(`ppl_@CLASS@_drop_disjunct_code', `
let () = run_case (fun () ->
m4_ocaml_powerset_fixture_helpers
  let name = "ppl_@CLASS@_drop_disjunct" in
  let domain = make_set [4] in
  ppl_@CLASS@_drop_disjunct domain (ppl_@CLASS@_begin_iterator domain);
  check_set (name ^ ": singleton removed") [] domain
);;
')

m4_define(`ppl_@CLASS@_drop_disjuncts_code', `
let () = run_case (fun () ->
m4_ocaml_powerset_fixture_helpers
  let name = "ppl_@CLASS@_drop_disjuncts" in
  let domain = make_set [0; 2; 4] in
  let first = ppl_@CLASS@_begin_iterator domain in
  ppl_@CLASS@_drop_disjuncts domain first first;
  check_set (name ^ ": empty range preserved") [0; 2; 4] domain;
  let last = ppl_@CLASS@_begin_iterator domain in
  ppl_@CLASS@_increment_iterator last;
  ppl_@CLASS@_increment_iterator last;
  ppl_@CLASS@_drop_disjuncts domain (ppl_@CLASS@_begin_iterator domain) last;
  check (name ^ ": proper range size") (ppl_@CLASS@_size domain = 1);
  check (name ^ ": proper range geometry")
    (List.exists (fun n -> ppl_@CLASS@_geometrically_equals_@CLASS@ domain (make_set [n])) [0; 2; 4]);
  ppl_@CLASS@_drop_disjuncts domain
    (ppl_@CLASS@_begin_iterator domain) (ppl_@CLASS@_end_iterator domain);
  check_set (name ^ ": nonempty range removed") [] domain
);;
')

m4_define(`ppl_@CLASS@_ascii_dump_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_ascii_dump" in
  let domain = point 2 in
  let before = copy domain in
  check name (String.length (ppl_@CLASS@_ascii_dump domain) > 0);
  check_domain (name ^ ": input preserved") before domain
);;
')

dnl Retain the partition pattern in the body for result-interface selection.
m4_define(`ppl_@CLASS@_linear_@PARTITION@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_linear_@PARTITION@" in
  let interval lo hi = make 1
    [v0 >=/ linear_expression_of_int lo; v0 <=/ linear_expression_of_int hi] in
  let remainder pieces =
    let domain = ppl_new_Pointset_Powerset_NNC_Polyhedron_from_space_dimension 1 Empty in
    List.iter (fun constraints ->
      let piece = ppl_new_Pointset_Powerset_NNC_Polyhedron_from_space_dimension 1 Universe in
      ppl_Pointset_Powerset_NNC_Polyhedron_refine_with_constraints piece constraints;
      ppl_Pointset_Powerset_NNC_Polyhedron_upper_bound_assign domain piece
    ) pieces;
    domain
  in
  let case = ref 0 in
  let test p q expected_intersection pieces =
    incr case;
    let name = name ^ ": case " ^ string_of_int !case in
    let before_p = copy p and before_q = copy q in
    let (intersection, rest) = ppl_@CLASS@_linear_@PARTITION@ p q in
    check_domain (name ^ ": intersection") expected_intersection intersection;
    check_bool (name ^ ": remainder geometry") true
      (ppl_Pointset_Powerset_NNC_Polyhedron_geometrically_equals_Pointset_Powerset_NNC_Polyhedron
        rest (remainder pieces));
    ppl_Pointset_Powerset_NNC_Polyhedron_omega_reduce rest;
    check (name ^ ": remainder size")
      (ppl_Pointset_Powerset_NNC_Polyhedron_size rest = List.length pieces);
    check (name ^ ": remainder validity") (ppl_Pointset_Powerset_NNC_Polyhedron_OK rest);
    check_domain (name ^ ": first input preserved") before_p p;
    check_domain (name ^ ": second input preserved") before_q q
  in
  test (interval 2 6) (interval 0 4) (interval 2 4)
    [[v0 >=/ linear_expression_of_int 0; v0 </ linear_expression_of_int 2]];
  test (interval 1 3) (interval 0 4) (interval 1 3)
    [[v0 >=/ linear_expression_of_int 0; v0 </ linear_expression_of_int 1];
     [v0 >/ linear_expression_of_int 3; v0 <=/ linear_expression_of_int 4]];
  test (interval 6 8) (interval 0 4)
    (ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty)
    [[v0 >=/ linear_expression_of_int 0; v0 <=/ linear_expression_of_int 4]];
  test (interval 0 4) (interval 0 4) (interval 0 4) [];
  test (interval 0 4) (ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty)
    (ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty) []
);;
')

m4_define(`ppl_@CLASS@_approximate_@PARTITION@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_approximate_@PARTITION@" in
  let lattice residue modulus = [(v0, linear_expression_of_int residue, Z.of_int modulus)] in
  let grid congruences =
    let domain = ppl_new_@CLASS@_from_space_dimension 1 Universe in
    ppl_@CLASS@_refine_with_congruences domain congruences;
    domain
  in
  let remainder systems =
    let domain = ppl_new_Pointset_Powerset_Grid_from_space_dimension 1 Empty in
    List.iter (fun congruences ->
      let piece = ppl_new_Pointset_Powerset_Grid_from_space_dimension 1 Universe in
      ppl_Pointset_Powerset_Grid_refine_with_congruences piece congruences;
      ppl_Pointset_Powerset_Grid_upper_bound_assign domain piece
    ) systems;
    domain
  in
  let case = ref 0 in
  let test p q expected_intersection pieces expected_finite =
    incr case;
    let name = name ^ ": case " ^ string_of_int !case in
    let before_p = copy p and before_q = copy q in
    let (intersection, rest, finite) = ppl_@CLASS@_approximate_@PARTITION@ p q in
    check_bool (name ^ ": finite status") expected_finite finite;
    check_domain (name ^ ": intersection") expected_intersection intersection;
    check_bool (name ^ ": remainder geometry") true
      (ppl_Pointset_Powerset_Grid_geometrically_equals_Pointset_Powerset_Grid rest (remainder pieces));
    (* Empty disjuncts are allowed until reduction; count the normalized set. *)
    ppl_Pointset_Powerset_Grid_omega_reduce rest;
    check (name ^ ": remainder size") (ppl_Pointset_Powerset_Grid_size rest = List.length pieces);
    check (name ^ ": remainder validity") (ppl_Pointset_Powerset_Grid_OK rest);
    check_domain (name ^ ": first input preserved") before_p p;
    check_domain (name ^ ": second input preserved") before_q q
  in
  test (grid (lattice 0 2)) (grid (lattice 0 1)) (grid (lattice 0 2)) [lattice 1 2] true;
  test (grid (lattice 0 2)) (grid (lattice 1 2))
    (ppl_new_@CLASS@_from_space_dimension 1 Empty) [lattice 1 2] true;
  test (grid (lattice 0 0)) (grid (lattice 0 1)) (grid (lattice 0 0)) [lattice 0 1] false;
  test (grid (lattice 0 1)) (grid (lattice 0 1)) (grid (lattice 0 1)) [] true;
  test (grid (lattice 0 1)) (ppl_new_@CLASS@_from_space_dimension 1 Empty)
    (ppl_new_@CLASS@_from_space_dimension 1 Empty) [] true
);;
')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_drop_some_non_integer_points" in
  let domain = point 2 in
  ppl_@CLASS@_drop_some_non_integer_points domain Any_Complexity;
  check_domain (name ^ ": integral singleton") (point 2) domain;
  if test_exact_halves "@CLASS@" then (
    let half = make 2 [(Z.of_int 2) */ v0 =/ linear_expression_of_int 1;
                       v1 =/ linear_expression_of_int 4] in
    ppl_@CLASS@_drop_some_non_integer_points half Any_Complexity;
    check_domain (name ^ ": nonintegral singleton removed")
      (ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Empty) half
  )
);;
')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_2_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_drop_some_non_integer_points_2" in
  let domain = point 2 in
  ppl_@CLASS@_drop_some_non_integer_points_2 domain [0] Any_Complexity;
  check_domain (name ^ ": integral singleton") (point 2) domain;
  if test_exact_halves "@CLASS@" then (
    let half = make 2 [(Z.of_int 2) */ v0 =/ linear_expression_of_int 1;
                       v1 =/ linear_expression_of_int 4] in
    ppl_@CLASS@_drop_some_non_integer_points_2 half [0] Any_Complexity;
    check_domain (name ^ ": nonintegral singleton removed")
      (ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Empty) half
  )
);;
')

m4_define(`ppl_@CLASS@_wrap_assign_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_wrap_assign" in
  let domain = make 2 [v0 =/ linear_expression_of_int 10; v1 =/ linear_expression_of_int 4] in
  let before = copy domain in
  ppl_@CLASS@_wrap_assign domain [] Bits_8 Unsigned Overflow_Wraps [] 16 1;
  check_domain (name ^ ": empty selection") before domain;
  let empty = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Empty in
  ppl_@CLASS@_wrap_assign empty [0] Bits_8 Unsigned Overflow_Wraps [] 16 1;
  check_domain (name ^ ": empty domain")
    (ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Empty) empty;
  let invalid = try
    ppl_@CLASS@_wrap_assign domain [2] Bits_8 Unsigned Overflow_Wraps [] 16 1;
    false
  with Invalid_argument _ -> true in
  check (name ^ ": invalid dimension rejected") invalid;
  check_domain (name ^ ": rejected dimension preserves input") before domain;

  (* Generic wrapping constructs 256 in Coefficient before value updates.
     Boxes use unbounded limits. Native arithmetic must stay within range. *)
  let bits = ppl_Coefficient_bits () in
  let narrow = bits > 0 && bits < 10 in
  let box = has_fragment "@CLASS@" "_Box" in
  let checked = m4_ifdef(`m4_test_checked_coefficients', `m4_test_checked_coefficients', `false') in
  if not narrow || box || checked then (
    let overflow = try
      ppl_@CLASS@_wrap_assign domain [0] Bits_8 Unsigned Overflow_Wraps [] 16 1;
      false
    with PPL_arithmetic_overflow _ -> true in
    check_bool (name ^ ": exact arithmetic outcome") (narrow && not box) overflow;
    check_domain (name ^ ": representable value or early overflow") before domain
  );
  (* Both the literal input 258 and the generic limit 256 must fit. *)
  if not narrow && test_exact_halves "@CLASS@" then (
    let wrapped = make 2 [v0 =/ linear_expression_of_int 258; v1 =/ linear_expression_of_int 4] in
    ppl_@CLASS@_wrap_assign wrapped [0] Bits_8 Unsigned Overflow_Wraps [] 16 1;
    check_domain (name ^ ": wrapped coordinate and preserved frame")
      (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) wrapped
  )
);;
')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@" in
  List.iter (fun decreasing ->
    let transition = make 2 [v0 =/ linear_expression_of_int (if decreasing then 1 else 2);
                             v1 =/ linear_expression_of_int 2] in
    let saved = copy transition in
    check_bool name decreasing
      (ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@ transition);
    check_domain (name ^ ": transition preserved") saved transition
  ) [true; false]
);;
')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2" in
  List.iter (fun decreasing ->
    let before = point 2 in
    let transition = make 2 [v0 =/ linear_expression_of_int (if decreasing then 1 else 2)] in
    let saved = copy transition in
    check_bool name decreasing
      (ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2 before transition);
    check_domain (name ^ ": transition preserved") saved transition;
    check_domain (name ^ ": before preserved") (point 2) before
  ) [true; false]
);;
')

m4_define(`m4_ocaml_constraint_point_system', `
[v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]
')

m4_define(`m4_ocaml_congruence_point_system', `
[(v0, linear_expression_of_int 2, Z.of_int 0); (v1, linear_expression_of_int 4, Z.of_int 0)]
')

m4_define(`m4_ocaml_generator_point_system', `
[Point ((Z.of_int 2) */ v0 +/ (Z.of_int 4) */ v1, Z.of_int 1)]
')

m4_define(`m4_ocaml_grid_generator_point_system', `
[Grid_Point ((Z.of_int 2) */ v0 +/ (Z.of_int 4) */ v1, Z.of_int 1)]
')

m4_define(`ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s" in
  let domain = make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4] in
  let before = copy domain in
  let system = ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s domain in
  let reconstructed = ppl_new_@TOPOLOGY@@CLASS@_from_@CLASS_REPRESENT@s system in
  check_domain (name ^ ": reconstructed geometry") before reconstructed;
  check_domain (name ^ ": input preserved") before domain
);;
')

m4_define(`m4_ocaml_add_constraint_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_add_constraint" in
  let domain = make 2 [v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_add_constraint domain (v0 =/ linear_expression_of_int 2);
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`m4_ocaml_add_congruence_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_add_congruence" in
  let domain = make 2 [v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_add_congruence domain ((v0, linear_expression_of_int 2, Z.of_int 0));
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`m4_ocaml_add_generator_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_add_generator" in
  let domain = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Empty in
  ppl_@CLASS@_add_generator domain (Point ((Z.of_int 2) */ v0 +/ (Z.of_int 4) */ v1, Z.of_int 1));
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`m4_ocaml_add_grid_generator_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_add_grid_generator" in
  let domain = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Empty in
  ppl_@CLASS@_add_grid_generator domain (Grid_Point ((Z.of_int 2) */ v0 +/ (Z.of_int 4) */ v1, Z.of_int 1));
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`m4_ocaml_add_constraints_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_add_constraints" in
  let domain = make 2 [v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_add_constraints domain [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4];
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`m4_ocaml_add_congruences_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_add_congruences" in
  let domain = make 2 [v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_add_congruences domain [(v0, linear_expression_of_int 2, Z.of_int 0); (v1, linear_expression_of_int 4, Z.of_int 0)];
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`m4_ocaml_add_generators_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_add_generators" in
  let domain = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Empty in
  ppl_@CLASS@_add_generators domain [Point ((Z.of_int 2) */ v0 +/ (Z.of_int 4) */ v1, Z.of_int 1)];
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`m4_ocaml_add_grid_generators_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_add_grid_generators" in
  let domain = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Empty in
  ppl_@CLASS@_add_grid_generators domain [Grid_Point ((Z.of_int 2) */ v0 +/ (Z.of_int 4) */ v1, Z.of_int 1)];
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`m4_ocaml_refine_with_constraint_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_refine_with_constraint" in
  let domain = make 2 [v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_refine_with_constraint domain (v0 =/ linear_expression_of_int 2);
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`m4_ocaml_refine_with_congruence_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_refine_with_congruence" in
  let domain = make 2 [v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_refine_with_congruence domain ((v0, linear_expression_of_int 2, Z.of_int 0));
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`m4_ocaml_refine_with_constraints_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_refine_with_constraints" in
  let domain = make 2 [v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_refine_with_constraints domain [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4];
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`m4_ocaml_refine_with_congruences_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_refine_with_congruences" in
  let domain = make 2 [v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_refine_with_congruences domain [(v0, linear_expression_of_int 2, Z.of_int 0); (v1, linear_expression_of_int 4, Z.of_int 0)];
  check_domain name (make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) domain
);;
')

m4_define(`ppl_@CLASS@_positive_time_elapse_assign_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_positive_time_elapse_assign" in
  let domain = point 2 and rates = point 1 in
  ppl_@CLASS@_positive_time_elapse_assign domain rates;
  let bound = if "@TOPOLOGY@" = "NNC_" then v0 >/ linear_expression_of_int 2
              else v0 >=/ linear_expression_of_int 2 in
  check_domain name (make 1 [bound]) domain;
  check_domain (name ^ ": rates preserved") (point 1) rates
);;
')

m4_define(`ppl_@CLASS@_has_@UPPERLOWER@_bound_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_has_@UPPERLOWER@_bound" in
  let domain = make 1 [v0 >=/ linear_expression_of_int 1; v0 <=/ linear_expression_of_int 4] in
  let before = copy domain in
  let (bounded, num, den, included) = ppl_@CLASS@_has_@UPPERLOWER@_bound domain 0 in
  check_bool name true bounded;
  check_rational name (Q.of_int (if "@UPPERLOWER@" = "upper" then 4 else 1)) num den;
  check_bool (name ^ ": endpoint included") true included;
  check_domain (name ^ ": input preserved") before domain;
  let (bounded, _, _, _) = ppl_@CLASS@_has_@UPPERLOWER@_bound (make 1 []) 0 in
  check_bool (name ^ ": unbounded coordinate") false bounded;
  if test_strict_boundaries "@CLASS@" then (
    let open_interval = make 1 [v0 >/ linear_expression_of_int 1; v0 </ linear_expression_of_int 4] in
    let (bounded, num, den, included) = ppl_@CLASS@_has_@UPPERLOWER@_bound open_interval 0 in
    check_bool (name ^ ": strict bound") true bounded;
    check_rational name (Q.of_int (if "@UPPERLOWER@" = "upper" then 4 else 1)) num den;
    check_bool (name ^ ": strict endpoint") false included
  )
);;
')

m4_define(`ppl_@CLASS@_frequency_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_frequency" in
  let test domain expression frequency value =
    let before = copy domain in
    let (exists, fn, fd, vn, vd) = ppl_@CLASS@_frequency domain expression in
    check_bool name true exists;
    check_rational (name ^ ": frequency") (Q.of_int frequency) fn fd;
    check_rational (name ^ ": value") (Q.of_int value) vn vd;
    check_domain (name ^ ": input preserved") before domain in
  test (point 2) ((Z.of_int 3) */ v0 +/ linear_expression_of_int 1) 0 7;
  test (make 1 []) (linear_expression_of_int 7) 0 7;
  let (exists, _, _, _, _) = ppl_@CLASS@_frequency (make 1 []) v0 in
  check_bool (name ^ ": continuous expression") false exists;
  let empty = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty in
  let (exists, _, _, _, _) = ppl_@CLASS@_frequency empty v0 in
  check_bool (name ^ ": empty expression") false exists;
  if "@CONSTRAINER@" = "congruence" then (
    let grid = make 1 [] in
    ppl_@CLASS@_refine_with_congruences grid [(v0, linear_expression_of_int 0, Z.of_int 2)];
    test grid ((Z.of_int 3) */ v0 +/ linear_expression_of_int 1) 6 1
  )
);;
')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@" in
  List.iter (fun decreasing ->
    let transition = make 2 [v0 =/ linear_expression_of_int (if decreasing then 1 else 2);
                             v1 =/ linear_expression_of_int 2] in
    let saved = copy transition in
    let (exists, witness) = ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@ transition in
    check_bool name decreasing exists;
    if exists then (
      let (expression, divisor) = match witness with Point (e,d) -> (e,d)
        | _ -> failwith (name ^ ": ranking witness must be a point") in
      check (name ^ ": positive divisor") (Z.sign divisor > 0);
      let slope = Q.make (homogeneous_coefficient 0 expression) divisor in
      let constant = Q.make (homogeneous_coefficient 1 expression) divisor in
      check (name ^ ": decrease") (Q.compare slope (Q.of_int 0) > 0);
      if "@TERMINATION_ID@" = "MS" then (
        check (name ^ ": unit decrease") (Q.compare slope (Q.of_int 1) >= 0);
        check (name ^ ": nonnegative before value")
          (Q.compare (Q.add (Q.mul (Q.of_int 2) slope) constant) (Q.of_int 0) >= 0)
      )
    );
    check_domain (name ^ ": transition preserved") saved transition
  ) [true; false]
);;
')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@" in
  let transition = make 2 [v0 =/ linear_expression_of_int 1; v1 =/ linear_expression_of_int 2] in
  let saved = copy transition in
  let result = ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@ transition in
  let expected = if "@TERMINATION_ID@" = "MS"
    then ppl_new_C_Polyhedron_from_space_dimension 2 Universe
    else ppl_new_NNC_Polyhedron_from_space_dimension 2 Universe in
  let constraints = if "@TERMINATION_ID@" = "MS"
    then [v0 >=/ linear_expression_of_int 1; (Z.of_int 2) */ v0 +/ v1 >=/ linear_expression_of_int 0]
    else [v0 >/ linear_expression_of_int 0] in
  ppl_Polyhedron_refine_with_constraints expected constraints;
  check name (ppl_Polyhedron_equals_Polyhedron result expected && ppl_Polyhedron_OK result);
  check_domain (name ^ ": transition preserved") saved transition
);;
')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@" in
  let transition = make 2 [v0 =/ linear_expression_of_int 1; v1 =/ linear_expression_of_int 2] in
  let saved = copy transition in
  let (decreasing, bounded) = ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@ transition in
  let expected constraints =
    let p = ppl_new_C_Polyhedron_from_space_dimension 2 Universe in
    ppl_Polyhedron_refine_with_constraints p constraints; p in
  check (name ^ ": decreasing space")
    (ppl_Polyhedron_equals_Polyhedron decreasing (expected [v0 >=/ linear_expression_of_int 1]));
  check (name ^ ": bounded space")
    (ppl_Polyhedron_equals_Polyhedron bounded
      (expected [(Z.of_int 2) */ v0 +/ v1 >=/ linear_expression_of_int 0]));
  check_domain (name ^ ": transition preserved") saved transition
);;
')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2" in
  List.iter (fun decreasing ->
    let before = point 2 in
    let transition = make 2 [v0 =/ linear_expression_of_int (if decreasing then 1 else 2)] in
    let saved = copy transition in
    let (exists, witness) = ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2 before transition in
    check_bool name decreasing exists;
    if exists then (
      let (expression, divisor) = match witness with Point (e,d) -> (e,d)
        | _ -> failwith (name ^ ": ranking witness must be a point") in
      check (name ^ ": positive divisor") (Z.sign divisor > 0);
      let slope = Q.make (homogeneous_coefficient 0 expression) divisor in
      let constant = Q.make (homogeneous_coefficient 1 expression) divisor in
      check (name ^ ": decrease") (Q.compare slope (Q.of_int 0) > 0);
      if "@TERMINATION_ID@" = "MS" then (
        check (name ^ ": unit decrease") (Q.compare slope (Q.of_int 1) >= 0);
        check (name ^ ": nonnegative before value")
          (Q.compare (Q.add (Q.mul (Q.of_int 2) slope) constant) (Q.of_int 0) >= 0)
      )
    );
    check_domain (name ^ ": transition preserved") saved transition;
    check_domain (name ^ ": before preserved") (point 2) before
  ) [true; false]
);;
')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2" in
  let before = point 2 in
  let transition = make 2 [v0 =/ linear_expression_of_int 1] in
  let saved = copy transition in
  let result = ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2 before transition in
  let expected = if "@TERMINATION_ID@" = "MS"
    then ppl_new_C_Polyhedron_from_space_dimension 2 Universe
    else ppl_new_NNC_Polyhedron_from_space_dimension 2 Universe in
  let constraints = if "@TERMINATION_ID@" = "MS"
    then [v0 >=/ linear_expression_of_int 1; (Z.of_int 2) */ v0 +/ v1 >=/ linear_expression_of_int 0]
    else [v0 >/ linear_expression_of_int 0] in
  ppl_Polyhedron_refine_with_constraints expected constraints;
  check name (ppl_Polyhedron_equals_Polyhedron result expected && ppl_Polyhedron_OK result);
  check_domain (name ^ ": transition preserved") saved transition;
  check_domain (name ^ ": before preserved") (point 2) before
);;
')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2_code', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2" in
  let before = point 2 in
  let transition = make 2 [v0 =/ linear_expression_of_int 1] in
  let saved = copy transition in
  let (decreasing, bounded) = ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2 before transition in
  let expected constraints =
    let p = ppl_new_C_Polyhedron_from_space_dimension 2 Universe in
    ppl_Polyhedron_refine_with_constraints p constraints; p in
  check (name ^ ": decreasing space")
    (ppl_Polyhedron_equals_Polyhedron decreasing (expected [v0 >=/ linear_expression_of_int 1]));
  check (name ^ ": bounded space")
    (ppl_Polyhedron_equals_Polyhedron bounded
      (expected [(Z.of_int 2) */ v0 +/ v1 >=/ linear_expression_of_int 0]));
  check_domain (name ^ ": transition preserved") saved transition;
  check_domain (name ^ ": before preserved") (point 2) before
);;
')

m4_define(`m4_ocaml_topological_closure_assign_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_topological_closure_assign" in
  let domain = make 1 [] in
  if ("@TOPOLOGY@" = "NNC_" || test_strict_boundaries "@CLASS@") then (
    let open_interval = make 1 [v0 >/ linear_expression_of_int 1; v0 </ linear_expression_of_int 4] in
    ppl_@CLASS@_topological_closure_assign open_interval;
    check_domain (name ^ ": closed endpoints")
      (make 1 [v0 >=/ linear_expression_of_int 1; v0 <=/ linear_expression_of_int 4]) open_interval
  );
  ppl_@CLASS@_topological_closure_assign domain;
  check_domain (name ^ ": universe preserved") (make 1 []) domain;
  let empty = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty in
  ppl_@CLASS@_topological_closure_assign empty;
  check_domain (name ^ ": empty preserved")
    (ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 1 Empty) empty
);;
')

m4_define(`m4_ocaml_omega_reduce_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_omega_reduce" in
  let domain = point 2 in
  ppl_@CLASS@_upper_bound_assign domain (point 4);
  ppl_@CLASS@_affine_image domain 0 (linear_expression_of_int 6) (Z.of_int 1);
  ppl_@CLASS@_omega_reduce domain;
  check (name ^ ": redundant disjuncts removed") (ppl_@CLASS@_size domain = 1);
  check_bool (name ^ ": geometry") true (ppl_@CLASS@_geometrically_equals_@CLASS@ domain (point 6))
);;
')

m4_define(`m4_ocaml_pairwise_reduce_test', `
let () = run_case (fun () ->
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_pairwise_reduce" in
  let grid = "@CONSTRAINER@" = "congruence" in
  let left = if grid then make 1 [] else make 1 [v0 >=/ linear_expression_of_int 1; v0 <=/ linear_expression_of_int 2] in
  let right = if grid then make 1 [] else make 1 [v0 >=/ linear_expression_of_int 2; v0 <=/ linear_expression_of_int 4] in
  if grid then (
    ppl_@CLASS@_refine_with_congruences left [(v0, linear_expression_of_int 0, Z.of_int 2)];
    ppl_@CLASS@_refine_with_congruences right [(v0, linear_expression_of_int 1, Z.of_int 2)]
  );
  let before_right = copy right in
  ppl_@CLASS@_upper_bound_assign left right;
  ppl_@CLASS@_pairwise_reduce left;
  let expected = if grid then make 1 [] else make 1 [v0 >=/ linear_expression_of_int 1; v0 <=/ linear_expression_of_int 4] in
  if grid then ppl_@CLASS@_refine_with_congruences expected [(v0, linear_expression_of_int 0, Z.of_int 1)];
  check (name ^ ": merged pair") (ppl_@CLASS@_size left = 1);
  check_bool (name ^ ": exact union") true (ppl_@CLASS@_geometrically_equals_@CLASS@ left expected);
  check_domain (name ^ ": right preserved") before_right right
);;
')

m4_define(`ppl_C_@CLASS@_HH95_extrapolation_assign_code',
`let () = run_case (fun () ->
  let make rows = ppl_new_C_@CLASS@_from_constraints rows in
  let left = make [v0 >=/ linear_expression_of_int 0; v0 <=/ linear_expression_of_int 1] in
  let right = make [v0 =/ linear_expression_of_int 2] in
  ppl_C_@CLASS@_HH95_extrapolation_assign left right;
  check "HH95_extrapolation_assign literal result"
    (ppl_@CLASS@_equals_@CLASS@ left (make [v0 >=/ linear_expression_of_int 0]));
  check "HH95_extrapolation_assign source preserved"
    (ppl_@CLASS@_equals_@CLASS@ right (make [v0 =/ linear_expression_of_int 2]))
);;

')


m4_define(`ppl_C_@CLASS@_HPW01_extrapolation_assign_code',
`let () = run_case (fun () ->
  let make rows = ppl_new_C_@CLASS@_from_constraints rows in
  let left = make [v0 >=/ linear_expression_of_int 0; v0 <=/ linear_expression_of_int 1] in
  let right = make [v0 =/ linear_expression_of_int 2] in
  ppl_C_@CLASS@_HPW01_extrapolation_assign left right;
  check "HPW01_extrapolation_assign literal result"
    (ppl_@CLASS@_equals_@CLASS@ left (make [v0 >=/ linear_expression_of_int 0]));
  check "HPW01_extrapolation_assign source preserved"
    (ppl_@CLASS@_equals_@CLASS@ right (make [v0 =/ linear_expression_of_int 2]))
);;

')


m4_define(`ppl_C_@CLASS@_refine_with_chvatal_cuts_code',
`let () = run_case (fun () ->
  let rows = [v0 +/ v1 >=/ linear_expression_of_int 0;
              v0 -/ v1 >=/ linear_expression_of_int 1] in
  let ph = ppl_new_C_@CLASS@_from_constraints rows in
  ppl_C_@CLASS@_refine_with_chvatal_cuts ph 0;
  check "zero cut budget"
    (ppl_@CLASS@_equals_@CLASS@ ph (ppl_new_C_@CLASS@_from_constraints rows));
  ppl_C_@CLASS@_refine_with_chvatal_cuts ph 1;
  check "literal Chvatal cut"
    (ppl_@CLASS@_equals_@CLASS@ ph (ppl_new_C_@CLASS@_from_constraints
      ((v0 >=/ linear_expression_of_int 1)::rows)))
);;

')


m4_define(`ppl_@CLASS@_time_elapse_assign_with_generators_code',
`let () = run_case (fun () ->
  m4_ocaml_fixture_helpers
  let ph = make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4] in
  let rates = [Point(v0, Z.one)] in
  ppl_@CLASS@_time_elapse_assign_with_generators ph rates;
  check_domain "generator rate literal result"
    (make 2 [v0 >=/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4]) ph;
  ppl_@CLASS@_time_elapse_assign_with_generators ph [];
  check_bool "empty generator rates" true (ppl_@CLASS@_is_empty ph)
);;

')


m4_define(`ppl_@CLASS@_contains_integer_point_in_dimensions_code',
`let () = run_case (fun () ->
  m4_ocaml_fixture_helpers
  let ph = make 2 [Z.of_int 2 */ v0 =/ linear_expression_of_int 1;
                   v1 =/ linear_expression_of_int 1] in
  check_bool "selected integer coordinate" true
    (ppl_@CLASS@_contains_integer_point_in_dimensions ph [1]);
  check_bool "all integer coordinates" false
    (ppl_@CLASS@_contains_integer_point_in_dimensions ph [0;1]);
  check_bool "real coordinates" true
    (ppl_@CLASS@_contains_integer_point_in_dimensions ph [])
);;

')
