(** @file
    @verifies PPL-SPEC-001692 check_relations and check_generators compare literal mathematical meanings.
    @verifies PPL-SPEC-001694 check_invalid_arguments checks native boundary exception categories.
    @verifies PPL-SPEC-001694 check_exception_translation checks diagnostics and GC during translation, allocation failure, and recovery.
*)
(* Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. *)
open Ppl_ocaml

let check message condition = if not condition then failwith message
let c n = Coefficient (Z.of_int n)
let x = Variable 0
let y = Variable 1
let rec evaluate a b = function
  | Variable 0 -> Z.of_int a
  | Variable 1 -> Z.of_int b
  | Variable _ -> failwith "unexpected coordinate"
  | Coefficient n -> n
  | Unary_Plus e -> evaluate a b e
  | Unary_Minus e -> Z.neg (evaluate a b e)
  | Plus (e,f) -> Z.add (evaluate a b e) (evaluate a b f)
  | Minus (e,f) -> Z.sub (evaluate a b e) (evaluate a b f)
  | Times (n,e) -> Z.mul n (evaluate a b e)
let holds a b = function
  | Less_Than (e,f) -> Z.lt (evaluate a b e) (evaluate a b f)
  | Less_Or_Equal (e,f) -> Z.leq (evaluate a b e) (evaluate a b f)
  | Equal (e,f) -> Z.equal (evaluate a b e) (evaluate a b f)
  | Greater_Than (e,f) -> Z.gt (evaluate a b e) (evaluate a b f)
  | Greater_Or_Equal (e,f) -> Z.geq (evaluate a b e) (evaluate a b f)

let check_relations () =
  let e = Minus (Times (Z.of_int 2,x),y) in
  let cases = [Less_Than (e,c 1), (<); Less_Or_Equal (e,c 1), (<=);
               Equal (e,c 1), (=); Greater_Than (e,c 1), (>);
               Greater_Or_Equal (e,c 1), (>=)] in
  List.iter (fun (row,relation) ->
    let p = ppl_new_NNC_Polyhedron_from_constraints [row] in
    let returned = ppl_Polyhedron_get_constraints p in
    check "constraint lost coordinates" (ppl_Polyhedron_space_dimension p = 2);
    for a = -2 to 2 do for b = -2 to 2 do
      check "relation or coordinate meaning changed"
        (List.for_all (holds a b) returned = relation (2*a-b) 1)
    done done;
    check "converted constraints damaged object" (ppl_Polyhedron_OK p)
  ) cases

let direction e =
  let zero = evaluate 0 0 e in
  check "direction gained a constant" (Z.equal zero Z.zero);
  (evaluate 1 0 e, evaluate 0 1 e)
let proportional (a,b) (u,v) = Z.equal (Z.mul a v) (Z.mul b u)
let check_generators () =
  let e = Minus (x,Times (Z.of_int 2,y)) in
  let p = ppl_new_NNC_Polyhedron_from_generators [Point (e,Z.of_int 2)] in
  let point_generators = ppl_Polyhedron_get_generators p in
  let same_point f d =
    let a,b = direction f in
    Z.equal (Z.mul (Z.of_int 2) a) d && Z.equal b (Z.neg d)
  in
  check "point kind lost" (List.exists (function
    | Point (f,d) -> same_point f d | _ -> false) point_generators);
  check "point divisor or represented singleton changed" (List.for_all (function
    | Point (f,d) | Closure_Point (f,d) -> same_point f d
    | _ -> false) point_generators);
  let endpoint = Plus (x,Times (Z.of_int 2,y)) in
  let q = ppl_new_NNC_Polyhedron_from_generators
      [Point (c 0,Z.one); Closure_Point (endpoint,Z.one)] in
  let gens = ppl_Polyhedron_get_generators q in
  check "closure-point kind lost" (List.exists (function
    | Closure_Point (f,d) -> let a,b = direction f in
        Z.equal a d && Z.equal b (Z.mul (Z.of_int 2) d)
    | _ -> false) gens);
  List.iter (fun line ->
    let g = if line then Line e else Ray e in
    let p = ppl_new_NNC_Polyhedron_from_generators [Point (c 0,Z.one);g] in
    check "direction kind/value changed" (List.exists (function
      | Line f when line -> proportional (direction f) (Z.one,Z.of_int (-2))
      | Ray f when not line -> let a,b = direction f in
          Z.gt a Z.zero && proportional (a,b) (Z.one,Z.of_int (-2))
      | _ -> false) (ppl_Polyhedron_get_generators p));
    check "generator conversion damaged object" (ppl_Polyhedron_OK p)
  ) [false;true]

let check_invalid_arguments () =
  (try ignore (ppl_new_MIP_Problem_from_space_dimension (-1));
       failwith "negative dimension accepted"
   with Invalid_argument _ -> ());
  (try ignore (ppl_new_NNC_Polyhedron_from_generators [Ray (c 0)]);
       failwith "zero ray accepted"
   with Invalid_argument _ -> ())

let with_diagnostic_allocator allocator check =
  let name = "PPL_allocate_exception_message" in
  Callback.register name allocator;
  match check () with
  | () -> Callback.register name Bytes.create
  | exception exn -> Callback.register name Bytes.create; raise exn

let check_exception_translation () =
  let p = ppl_new_C_Polyhedron_from_space_dimension 1 Universe in
  let bad_dimension () = ignore (ppl_new_MIP_Problem_from_space_dimension (-1)) in
  let bad_constraint () = ppl_Polyhedron_add_constraint p (Greater_Or_Equal (y,c 0)) in
  let check_diagnostic call expected =
    match call () with
    | () -> failwith "invalid argument accepted"
    | exception Invalid_argument message ->
        check "native diagnostic changed during translation" (message = expected)
  in
  let handwritten = "PPL OCaml interface invalid argument error:\n\
                     argument is negative (expecting a non-negative integer)." in
  let generated = "PPL::C_Polyhedron::add_constraint(c):\n\
                   this->space_dimension() == 1, c.space_dimension() == 2." in

  (* Translation allocates after either native entry point has unwound. *)
  with_diagnostic_allocator (fun size -> Gc.compact (); Bytes.create size)
    (fun () ->
      check_diagnostic bad_dimension handwritten;
      check_diagnostic bad_constraint generated);

  (* Exercise the failure path without exhausting memory. *)
  with_diagnostic_allocator (fun _ -> raise Out_of_memory)
    (fun () ->
      match bad_constraint () with
      | () -> failwith "diagnostic allocation failure was ignored"
      | exception Out_of_memory -> ());

  check_diagnostic bad_constraint generated;
  ppl_Polyhedron_add_constraint p (Greater_Or_Equal (x,c 0));
  check "failed calls damaged the live polyhedron" (ppl_Polyhedron_OK p)

let () =
  check_relations ();
  check_generators ();
  check_invalid_arguments ();
  check_exception_translation ();
  Gc.full_major ()
