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
let () =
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
;;
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_code',
`
print_string_if_noisy "testing ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@: " ;;
let ps
  = ppl_new_@FRIEND@_from_space_dimension 3 Universe;;
let ps1
  = ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@(ps);;
check "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@"
  (ppl_@A_FRIEND@_OK ps & ppl_@CLASS@_OK ps1);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_code',
`
print_string_if_noisy
  "testing ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity: " ;;
print_string_if_noisy "\n";;
let ps
  = ppl_new_@FRIEND@_from_space_dimension 3 Universe;;
let ps_pc
  = ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity ps Polynomial_Complexity ;;
check "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity with Polynomial_Complexity"
  (ppl_@A_FRIEND@_OK ps & ppl_@CLASS@_OK ps_pc);;
print_string_if_noisy "\n";;
let ps_sc
  = ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity ps Simplex_Complexity ;;
check "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity with Simplex_Complexity"
  (ppl_@A_FRIEND@_OK ps & ppl_@CLASS@_OK ps_sc);;
print_string_if_noisy "\n";;
let ps_ac
  = ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity ps Any_Complexity ;;
check "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity with Any_Complexity"
  (ppl_@A_FRIEND@_OK ps & ppl_@CLASS@_OK ps_ac);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_code',
`
print_string_if_noisy "testing ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s: " ;;
let @!TOPOLOGY@@!CLASS@
  = ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s(@BUILD_REPRESENT@s1);;
check "ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@UB_EXACT@_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_swap_code', `
let () =
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_swap" in
  let left = point 2 and right = point 4 in
  ppl_@CLASS@_swap left right;
  check_domain (name ^ ": first result") (point 4) left;
  check_domain (name ^ ": second result") (point 2) right;
  ppl_@CLASS@_swap left left;
  check_domain (name ^ ": self swap") (point 4) left
;;
')

m4_define(`ppl_@CLASS@_@DIMENSION@_code', `
let () =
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
;;
')

m4_define(`m4_ocaml_relation_constraint_test', `
let () =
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
;;
')

m4_define(`m4_ocaml_relation_congruence_test', `
let () =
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
;;
')

m4_define(`m4_ocaml_relation_generator_test', `
let () =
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
;;
')

m4_define(`m4_ocaml_relation_grid_generator_test', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_relation_with_@RELATION_REPRESENT@_code', `
m4_ocaml_relation_@RELATION_REPRESENT@_test
')

m4_define(`ppl_@CLASS@_get_@CLASS_REPRESENT@s_code',
`
print_string_if_noisy "testing ppl_@CLASS@_get_@CLASS_REPRESENT@s: ";;
let @CLASS_REPRESENT@s = ppl_@CLASS@_get_@CLASS_REPRESENT@s
  @!TOPOLOGY@@!CLASS@01;;
check "ppl_@CLASS@_get_@CLASS_REPRESENT@s"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01);;
print_string_if_noisy "\n";;
List.iter print_@CLASS_REPRESENT@ @CLASS_REPRESENT@s;;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@HAS_PROPERTY@_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_@SIMPLIFY@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@SIMPLIFY@: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_@SIMPLIFY@ copy01;;
check "ppl_@CLASS@_@SIMPLIFY@"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_bounds_from_@ABOVEBELOW@_code', `
let () =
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
;;
')

m4_define(`m4_ocaml_optimization_test', `
let () =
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
  test bounded expression (Q.from_int (if grid then 7 else if maximize then 13 else 4)) true;
  test bounded ((Z.of_int (-2)) */ v0 +/ linear_expression_of_int 5)
    (Q.from_int (if grid then 1 else if maximize then 3 else -3)) true;
  if not grid then (
    let one_sided = if maximize then make 1 [v0 <=/ linear_expression_of_int 4]
                    else make 1 [v0 >=/ linear_expression_of_int 1] in
    test one_sided expression (Q.from_int (if maximize then 13 else 4)) true
  );
  if test_exact_halves "@CLASS@" then (
    let half = if grid then make 1 [(Z.of_int 2) */ v0 =/ linear_expression_of_int 1]
      else make 1 [(Z.of_int 2) */ v0 >=/ linear_expression_of_int 1;
                   (Z.of_int 2) */ v0 <=/ linear_expression_of_int 3] in
    test half expression (Q.from_ints (if grid || not maximize then 5 else 11) 2) true
  );
  if "@TOPOLOGY@" = "NNC_" || test_strict_boundaries "@CLASS@" then (
    let open_interval = make 1 [v0 >/ linear_expression_of_int 1;
                                v0 </ linear_expression_of_int 4] in
    test open_interval expression (Q.from_int (if maximize then 13 else 4)) false
  )
;;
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
    check (name ^ ": positive witness divisor") (Z.sgn divisor > 0);
    let coordinate = Q.from_zs (homogeneous_coefficient 0 expression_at_point) divisor in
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
let () =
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
;;
')

m4_define(`ppl_@CLASS@_equals_@CLASS@_code', `
let () =
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_equals_@CLASS@" in
  let p = point 2 and q = point 4 in
  let before_p = copy p and before_q = copy q in
  check_bool (name ^ ": equal copies") true (equal p (copy p));
  check_bool (name ^ ": different points") false (equal p q);
  check_bool (name ^ ": point and universe") false (equal p (make 1 []));
  check_domain (name ^ ": first preserved") before_p p;
  check_domain (name ^ ": second preserved") before_q q
;;
')

m4_define(`ppl_@CLASS@_OK_code',
`
print_string_if_noisy "testing ppl_@CLASS@_OK: ";;
check "ppl_@CLASS@_OK"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01
               & ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@02);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_add_@CLASS_REPRESENT@: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_add_@CLASS_REPRESENT@ copy01 @CLASS_REPRESENT@1;;
check "ppl_@CLASS@_add_@CLASS_REPRESENT@"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@s_code',
`
print_string_if_noisy "testing ppl_@CLASS@_add_@CLASS_REPRESENT@s: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_add_@CLASS_REPRESENT@s copy01 @CLASS_REPRESENT@s1;;
check "ppl_@CLASS@_add_@CLASS_REPRESENT@s"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@_code',
`
print_string_if_noisy
  "testing ppl_@CLASS@_refine_with_@REFINE_REPRESENT@: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_refine_with_@REFINE_REPRESENT@
  copy01 @REFINE_REPRESENT@01;;
check "ppl_@CLASS@_refine_with_@REFINE_REPRESENT@"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s_code',
`
print_string_if_noisy
  "testing ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s
  copy01 @REFINE_REPRESENT@s01;;
check "ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_@BINOP@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@BINOP@: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let copy02
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_@BINOP@ copy01 copy02;;
check "ppl_@CLASS@_@BINOP@"
  (u = () & ppl_@CLASS@_OK copy01 & ppl_@CLASS@_OK copy02);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_simplify_using_context_assign_code',
`
print_string_if_noisy "testing ppl_@CLASS@_simplify_using_context_assign: " ;;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let copy02
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let b = ppl_@CLASS@_simplify_using_context_assign copy01 copy02;;
check "ppl_@CLASS@_simplify_using_context_assign"
  (ppl_@CLASS@_OK copy01 & ppl_@CLASS@_OK copy02);;
print_string_if_noisy "\n";;
')

dnl These positive integral fixtures make forward and inverse evaluations exact
dnl even with native unsigned interval endpoints.
m4_define(`ppl_@CLASS@_@AFFIMAGE@_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_bounded_@AFFIMAGE@_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_code', `
let () =
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@" in
  let domain = point 2 in
  ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@ domain 2;
  let constraints = [v0 =/ linear_expression_of_int 2] in
  let constraints = if "@EMBEDPROJECT@" = "and_embed" then constraints else
    (v1 =/ linear_expression_of_int 0) :: (v2 =/ linear_expression_of_int 0) :: constraints in
  check_domain name (make 3 constraints) domain;
  check (name ^ ": dimension") (ppl_@CLASS@_space_dimension domain = 3)
;;
')

m4_define(`ppl_@CLASS@_remove_space_dimensions_code', `
let () =
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_remove_space_dimensions" in
  let domain = make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_remove_space_dimensions domain [];
  check_domain (name ^ ": empty selection") (make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6]) domain;
  ppl_@CLASS@_remove_space_dimensions domain [0; 2];
  check_domain name (point 4) domain;
  check (name ^ ": dimension") (ppl_@CLASS@_space_dimension domain = 1)
;;
')

m4_define(`ppl_@CLASS@_remove_higher_space_dimensions_code', `
let () =
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_remove_higher_space_dimensions" in
  let domain = make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_remove_higher_space_dimensions domain 1;
  check_domain name (point 2) domain;
  ppl_@CLASS@_remove_higher_space_dimensions domain 0;
  check_domain (name ^ ": all dimensions removed") (make 0 []) domain
;;
')

m4_define(`ppl_@CLASS@_expand_space_dimension_code', `
let () =
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_expand_space_dimension" in
  let domain = make 2 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4] in
  ppl_@CLASS@_expand_space_dimension domain 0 2;
  check_domain name (make 4 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4;
                             v2 =/ linear_expression_of_int 2; Variable 3 =/ linear_expression_of_int 2]) domain
;;
')

m4_define(`ppl_@CLASS@_fold_space_dimensions_code', `
let () =
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_fold_space_dimensions" in
  let domain = make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_fold_space_dimensions domain [1; 2] 0;
  let expected = if "@CONSTRAINER@" = "congruence" then make 1 [] else make 1
    [v0 >=/ linear_expression_of_int 2; v0 <=/ linear_expression_of_int 6] in
  (* Grid components retain the period generated by the three even values. *)
  ppl_@CLASS@_refine_with_congruences expected [(v0, linear_expression_of_int 0, Z.of_int 2)];
  check_domain name expected domain
;;
')

m4_define(`ppl_@CLASS@_map_space_dimensions_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_constrains_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_unconstrain_space_dimension_code', `
let () =
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_unconstrain_space_dimension" in
  let domain = make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_unconstrain_space_dimension domain 1;
  check_domain name (make 3 [v0 =/ linear_expression_of_int 2;
                             v2 =/ linear_expression_of_int 6]) domain
;;
')

m4_define(`ppl_@CLASS@_unconstrain_space_dimensions_code', `
let () =
m4_ocaml_fixture_helpers
  let name = "ppl_@CLASS@_unconstrain_space_dimensions" in
  let domain = make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6] in
  ppl_@CLASS@_unconstrain_space_dimensions domain [];
  check_domain (name ^ ": empty selection") (make 3 [v0 =/ linear_expression_of_int 2; v1 =/ linear_expression_of_int 4; v2 =/ linear_expression_of_int 6]) domain;
  ppl_@CLASS@_unconstrain_space_dimensions domain [0; 2];
  check_domain name (make 3 [v1 =/ linear_expression_of_int 4]) domain
;;
')

m4_define(`ppl_@CLASS@_@MEMBYTES@_code',
`
print_string_if_noisy "testing ppl_@CLASS@_@MEMBYTES@: " ;;
let mb
  =  ppl_@CLASS@_@MEMBYTES@ @!TOPOLOGY@@!CLASS@01;;
check "ppl_@CLASS@_@MEMBYTES@"
  (ppl_@CLASS@_OK @!TOPOLOGY@@!CLASS@01);;
print_string_if_noisy "\n";;
print_string_if_noisy "@MEMBYTES@: ";;
print_int_if_noisy mb;;
print_string_if_noisy "\n";;
')

dnl Test widening geometry independently of the shared three-dimensional fixtures.
m4_define(`m4_ocaml_widening_test', `
let () =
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
;;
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
let () =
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
;;
')

m4_define(`ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_code',
`
print_string_if_noisy "testing ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign: ";;
let copy01
  = ppl_new_@CLASS@_from_@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let copy03
  = ppl_new_@CLASS@_from_@CLASS@(@!CLASS@03);;
let u = ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign copy01 copy03 ;;
check "ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign_code',
`
print_string_if_noisy "testing ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign: ";;
let copy01
  = ppl_new_@CLASS@_from_@CLASS@(@!CLASS@01);;
let copy03
  = ppl_new_@CLASS@_from_@CLASS@(@!CLASS@03);;
let u = ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign copy01 copy03 2;;
check "ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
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
let () =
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
;;
')

m4_define(`ppl_@CLASS@_iterator_equals_iterator_code', `
let () =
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
;;
')

m4_define(`ppl_new_@CLASS@_iterator_from_iterator_code', `
let () =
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
  check_set (name ^ ": input preserved") [0; 2; 4] domain
;;
')

m4_define(`ppl_@CLASS@_@INCDEC@_iterator_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_add_disjunct_code', `
let () =
m4_ocaml_powerset_fixture_helpers
  let name = "ppl_@CLASS@_add_disjunct" in
  let domain = make_set [] in
  let disjunct = ppl_new_@DISJUNCT_TOPOLOGY@@DISJUNCT@_from_space_dimension 1 Universe in
  ppl_@DISJUNCT@_refine_with_constraints disjunct [v0 =/ linear_expression_of_int 4];
  ppl_@CLASS@_add_disjunct domain disjunct;
  check_set (name ^ ": inserted geometry") [4] domain;
  ppl_@DISJUNCT@_affine_image disjunct 0 (linear_expression_of_int 6) (Z.of_int 1);
  check_set (name ^ ": independent disjunct copy") [4] domain
;;
')

m4_define(`ppl_@CLASS@_get_disjunct_code', `
let () =
m4_ocaml_powerset_fixture_helpers
  let name = "ppl_@CLASS@_get_disjunct" in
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
  check_set (name ^ ": single deletion survivor") [List.nth ordered 2] domain
;;
')

m4_define(`ppl_@CLASS@_drop_disjunct_code', `
let () =
m4_ocaml_powerset_fixture_helpers
  let name = "ppl_@CLASS@_drop_disjunct" in
  let domain = make_set [4] in
  ppl_@CLASS@_drop_disjunct domain (ppl_@CLASS@_begin_iterator domain);
  check_set (name ^ ": singleton removed") [] domain
;;
')

m4_define(`ppl_@CLASS@_drop_disjuncts_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_ascii_dump_code',
`
print_string_if_noisy "testing ppl_@CLASS@_ascii_dump: " ;;
print_string_if_noisy (ppl_@CLASS@_ascii_dump @!TOPOLOGY@@!CLASS@01);;
print_string_if_noisy "\n";;
')

dnl Retain the partition pattern in the body for result-interface selection.
m4_define(`ppl_@CLASS@_linear_@PARTITION@_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_approximate_@PARTITION@_code', `
let () =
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
;;
')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_code',
`
print_string_if_noisy "testing ppl_@CLASS@_drop_some_non_integer_points: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let u = ppl_@CLASS@_drop_some_non_integer_points copy01 Any_Complexity ;;
check "ppl_@CLASS@_drop_some_non_integer_points"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_2_code',
`
print_string_if_noisy "testing ppl_@CLASS@_drop_some_non_integer_points: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let dimensions_integer = [1];;
let u = ppl_@CLASS@_drop_some_non_integer_points_2 copy01 dimensions_integer Any_Complexity ;;
check "ppl_@CLASS@_drop_some_non_integer_points_2"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_@CLASS@_wrap_assign_code',
`
print_string_if_noisy "testing ppl_@CLASS@_wrap_assign: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let dimensions_integer = [1];;
let u = ppl_@CLASS@_wrap_assign copy01 [] Bits_8 Unsigned Overflow_Wraps
                                [] 0 1;;
check "ppl_@CLASS@_wrap_assign"
  (u = () & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
`
print_string_if_noisy
  "testing ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let univ
  = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Universe;;
let u = ppl_@CLASS@_concatenate_assign copy01 @!TOPOLOGY@@!CLASS@01;;
let result1 = ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@ univ;;
let result2
  = ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@ copy01;;
check "ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@"
  (not result1 & not result2 & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
`
print_string_if_noisy
  "testing ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2: ";;
let copy01
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@01);;
let copy02
  = ppl_new_@TOPOLOGY@@CLASS@_from_@TOPOLOGY@@CLASS@(@!TOPOLOGY@@!CLASS@02);;
let u = ppl_@CLASS@_concatenate_assign copy02 @!TOPOLOGY@@!CLASS@02;;
let result1
  = ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2 copy01 copy02;;
let univ01
  = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 2 Universe;;
let univ02
  = ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension 4 Universe;;
let result2
  = ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2 univ01 univ02;;
check "ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2"
  (not result1 & not result2 & ppl_@CLASS@_OK copy01);;
print_string_if_noisy "\n";;
')
