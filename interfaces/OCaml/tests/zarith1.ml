(** @file
    @verifies PPL-SPEC-001692 test and test_constant check Zarith/native value round trips.
    @verifies PPL-SPEC-001692 test_nested_expression checks expression grouping and shared subexpressions.
    @verifies PPL-SPEC-001693 test compacts around a live native problem and checks usability.
    @verifies PPL-SPEC-001694 The driver checks negative dimensions and checked conversion overflow, including arithmetic at an intermediate node.
*)
(* Zarith conversion and GC regression for every interface selection.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. *)

open Ppl_ocaml

let check message condition = if not condition then failwith message

(* Bounded native coefficients have no checked-overflow contract. The configured
   test driver supplies the policy to compiled and dynamically loaded tests. *)
let checked_coefficients =
  let policy =
    try Some (Sys.getenv "PPL_TEST_CHECKED_COEFFICIENTS")
    with Not_found -> None
  in
  match policy with
  | Some "true" ->
      check "checked coefficient profile must be bounded"
        (ppl_Coefficient_is_bounded ());
      true
  | Some "false" -> false
  | _ -> failwith
      "set PPL_TEST_CHECKED_COEFFICIENTS to true or false, or use make check"

let rec evaluate x = function
  | Variable 0 -> x
  | Variable _ -> assert false
  | Coefficient n -> n
  | Unary_Plus e -> evaluate x e
  | Unary_Minus e -> Z.neg (evaluate x e)
  | Plus (e, f) -> Z.add (evaluate x e) (evaluate x f)
  | Minus (e, f) -> Z.sub (evaluate x e) (evaluate x f)
  | Times (n, e) -> Z.mul n (evaluate x e)

let test n =
  let x = Variable 0 in
  let objective = Plus (Times (n, x), Coefficient (Z.neg n)) in
  let constraints = [Equal (Times (Z.of_int 3, x), Coefficient (Z.of_int 2))] in
  let problem = ppl_new_MIP_Problem 1 constraints objective Maximization in
  for _ = 1 to 10 do
    Gc.compact ();
    let returned = ppl_MIP_Problem_objective_function problem in
    check "Zarith coefficient or constant changed"
      (Z.equal (evaluate (Z.of_int 3) returned) (Z.mul (Z.of_int 2) n));
    check "Zarith negative constant changed"
      (Z.equal (evaluate Z.zero returned) (Z.neg n))
  done;
  check "Zarith objective problem is not optimized"
    (ppl_MIP_Problem_solve problem = Optimized_Mip_Problem);
  let numerator, denominator = ppl_MIP_Problem_optimal_value problem in
  check "Zarith exact optimum changed"
    (Z.equal (Z.mul (Z.of_int 3) numerator) (Z.neg (Z.mul n denominator)));
  let witness = ppl_MIP_Problem_optimizing_point problem in
  let value, divisor = ppl_MIP_Problem_evaluate_objective_function problem witness in
  check "Zarith generator denominator changed"
    (Z.equal (Z.mul value denominator) (Z.mul numerator divisor));
  let scale = if ppl_Coefficient_is_bounded () then Z.one
              else Z.add (Z.shift_left Z.one 257) (Z.of_int 17) in
  let point = Point (Times (Z.mul (Z.of_int 2) scale, x),
                     Z.mul (Z.of_int 3) scale) in
  let value, divisor = ppl_MIP_Problem_evaluate_objective_function problem point in
  check "Zarith input generator denominator changed"
    (Z.equal (Z.mul value denominator) (Z.mul numerator divisor));
  check "Zarith conversion damaged a native object" (ppl_MIP_Problem_OK problem)

(* Endpoint conversion stays within range even in an unchecked native build.
   A constant objective avoids arithmetic involving these extreme values. *)
let test_constant n =
  let problem = ppl_new_MIP_Problem 0 [] (Coefficient n) Maximization in
  Gc.compact ();
  let returned = ppl_MIP_Problem_objective_function problem in
  check "Zarith coefficient endpoint changed"
    (Z.equal (evaluate Z.zero returned) n);
  check "Zarith endpoint conversion damaged a native object"
    (ppl_MIP_Problem_OK problem)

let test_nested_expression () =
  let x = Variable 0 in
  let shared = Plus (x, Coefficient Z.one) in
  let initial = Minus (Times (Z.of_int 2, x), Coefficient (Z.of_int 3)) in
  let rec nest remaining expr =
    if remaining = 0 then expr
    else
      let next =
        if remaining mod 2 = 0 then Minus (shared, Minus (shared, expr))
        else Minus (Plus (Unary_Plus expr, shared),
                    Unary_Minus (Unary_Minus shared))
      in
      nest (remaining - 1) next
  in
  let expression = nest 128 initial in
  Gc.compact ();
  let problem = ppl_new_MIP_Problem 1 [] expression Maximization in
  let returned = ppl_MIP_Problem_objective_function problem in
  check "nested expression constant changed"
    (Z.equal (evaluate Z.zero returned) (Z.of_int (-3)));
  check "nested expression variable coefficient changed"
    (Z.equal (evaluate (Z.of_int 3) returned) (Z.of_int 3))

let test_checked_expression_grouping () =
  let maximum = Coefficient (ppl_Coefficient_max ()) in
  let one = Coefficient Z.one in
  let valid = Plus (maximum, Minus (one, one)) in
  let overflow = Minus (Plus (maximum, one), one) in
  check "representable grouping changed"
    (ppl_Linear_Expression_is_zero (Minus (valid, maximum)));
  (try
     ignore (ppl_Linear_Expression_is_zero overflow);
     failwith "intermediate expression overflow accepted"
   with PPL_arithmetic_overflow _ -> ());
  check "conversion after expression overflow failed"
    (ppl_Linear_Expression_is_zero (Minus (valid, maximum)))

let () =
  (try
     ignore (ppl_new_MIP_Problem_from_space_dimension (-1));
     failwith "negative dimension accepted by loaded binding"
   with Invalid_argument _ -> ());
  let small = [Z.zero; Z.one; Z.minus_one; Z.of_int 7; Z.of_int (-7)] in
  let large = if ppl_Coefficient_is_bounded () then [] else
    let n = Z.add (Z.shift_left Z.one 257) (Z.of_int 17) in
    [Z.of_int max_int; Z.of_int min_int; n; Z.neg n]
  in
  List.iter test (small @ large);
  test_nested_expression ();
  if ppl_Coefficient_is_bounded () then
    List.iter test_constant [ppl_Coefficient_min (); ppl_Coefficient_max ()];
  if checked_coefficients then (
    List.iter (fun n ->
      try
        ignore (ppl_new_MIP_Problem 0 [] (Coefficient n) Maximization);
        failwith "out-of-range Zarith coefficient accepted"
      with PPL_arithmetic_overflow _ -> ()
    ) [Z.add (ppl_Coefficient_max ()) Z.one;
       Z.sub (ppl_Coefficient_min ()) Z.one;
       Z.shift_left Z.one 257; Z.neg (Z.shift_left Z.one 257)];
    test_checked_expression_grouping ());
  Gc.full_major ()
