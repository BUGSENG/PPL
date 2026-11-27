/* Domain-independent part of the OCaml interface: non-inline functions.
   Copyright (C) 2001-2010 Roberto Bagnara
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
site: https://bugseng.com/ppl . */

#include "ppl_ocaml_common_defs.hh"
#include <algorithm>
#include <climits>
#include <cstdlib>
#include <deque>
#include <memory>
#include <ranges>
#include <unordered_set>
#include <utility>
#include <vector>

namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace OCaml {

/*! @satisfies PPL-SPEC-001694 */
Parma_Polyhedra_Library::Watchdog* p_timeout_object = nullptr;

/*! @satisfies PPL-SPEC-001694 */
typedef
Parma_Polyhedra_Library::Threshold_Watcher
<Parma_Polyhedra_Library::Weightwatch_Traits> Weightwatch;

/*! @satisfies PPL-SPEC-001694 */
Weightwatch* p_deterministic_timeout_object = nullptr;

static timeout_exception timeout_flag;
static deterministic_timeout_exception deterministic_timeout_flag;

/*! @satisfies PPL-SPEC-001694 */
void
reset_timeout() {
  delete p_timeout_object;
  p_timeout_object = nullptr;
  if (abandon_expensive_computations == &timeout_flag) {
    abandon_expensive_computations = nullptr;
  }
}

/*! @satisfies PPL-SPEC-001694 */
void
reset_deterministic_timeout() {
  delete p_deterministic_timeout_object;
  p_deterministic_timeout_object = nullptr;
  if (abandon_expensive_computations == &deterministic_timeout_flag) {
    abandon_expensive_computations = nullptr;
  }
}

namespace {

Pending_OCaml_Exception
copy_exception_message(const char* name, const char* message) noexcept {
  const std::size_t size = std::strlen(message);
  if (size > static_cast<std::size_t>(Max_long)) {
    return {};
  }
  // Allocate a byte for the empty diagnostic as well. A null message
  // otherwise denotes a constant exception with no payload.
  char* copy = static_cast<char*>(std::malloc(size + 1));
  if (copy == nullptr) {
    return {};
  }
  std::memcpy(copy, message, size + 1);
  return {name, copy, size};
}

} // anonymous namespace

/*! @satisfies PPL-SPEC-001694 Captures the native exception without entering OCaml. */
Pending_OCaml_Exception
capture_ocaml_exception() noexcept {
  try {
    throw;
  }
  catch (const std::bad_alloc&) {
    return {};
  }
  catch (const std::invalid_argument& e) {
    return copy_exception_message("PPL_invalid_argument", e.what());
  }
  catch (const std::overflow_error& e) {
    return copy_exception_message("PPL_arithmetic_overflow", e.what());
  }
  catch (const std::domain_error& e) {
    return copy_exception_message("PPL_domain_error", e.what());
  }
  catch (const std::length_error& e) {
    return copy_exception_message("PPL_length_error", e.what());
  }
  catch (const std::logic_error& e) {
    return copy_exception_message("PPL_logic_error", e.what());
  }
  catch (const std::runtime_error& e) {
    return copy_exception_message("PPL_internal_error", e.what());
  }
  catch (const std::exception& e) {
    return copy_exception_message("PPL_unknown_standard_exception", e.what());
  }
  catch (const timeout_exception&) {
    return {"PPL_timeout_exception", nullptr, 0, reset_timeout};
  }
  catch (const deterministic_timeout_exception&) {
    return {"PPL_timeout_exception", nullptr, 0, reset_deterministic_timeout};
  }
  catch (...) {
    return copy_exception_message("PPL_unexpected_error",
                                  "Unexpected non-standard C++ exception");
  }
}

/*! @satisfies PPL-SPEC-001694 Releases the native diagnostic before raising. */
[[noreturn]] void
raise_ocaml_exception(Pending_OCaml_Exception exception) {
  if (exception.name == nullptr) {
    caml_raise_out_of_memory();
  }
  if (exception.reset_watchdog != nullptr) {
    exception.reset_watchdog();
  }

  const value* constructor = caml_named_value(exception.name);
  const bool has_message = exception.message != nullptr;
  value payload = Val_unit;
  {
    const std::unique_ptr<char, decltype(&std::free)>
      message(exception.message, &std::free);
    if (has_message && constructor != nullptr) {
      const value* allocate = caml_named_value("PPL_allocate_exception_message");
      if (allocate == nullptr) {
        constructor = nullptr;
      }
      else {
        // The protected callback returns a managed allocation exception to us.
        // Either outcome reaches the diagnostic owner's destructor.
        payload = caml_callback_exn(*allocate, Val_long(exception.message_size));
        if (!Is_exception_result(payload)) {
          if (!Is_block(payload) || Tag_val(payload) != String_tag
              || caml_string_length(payload) != exception.message_size) {
            constructor = nullptr;
          }
          else {
            std::memcpy(Bytes_val(payload), message.get(), exception.message_size);
          }
        }
      }
    }
  }

  if (constructor == nullptr) {
    caml_failwith("PPL OCaml exception translation is unavailable.");
  }
  if (!has_message) {
    caml_raise_constant(*constructor);
  }
  if (Is_exception_result(payload)) {
    caml_raise(Extract_exception(payload));
  }
  caml_raise_with_arg(*constructor, payload);
}

namespace {

//! Copy through Zarith's public API: Z.t may be an immediate integer or a
//! heap-allocated bignum, and neither representation is an mpz_t in place.
//! @satisfies PPL-SPEC-001693
inline mpz_class
mpz_class_val(value val) {
  mpz_class result;
  ml_z_mpz_set_z(result.get_mpz_t(), val);
  return result;
}

} // anonymous namespace

// Owned powersets: (native custom block, current token).
// Iterators: (native custom block, owner, captured token).
// Read-only disjuncts: the same triple plus a fourth tag field.
// Every OCaml reference is in a scanned tuple, never in native custom data.
/** @satisfies PPL-SPEC-001694 Reports invalid unsigned arguments through native exception translation. */
[[noreturn]] void
throw_ocaml_unsigned_argument_error(const char* message) {
  throw std::invalid_argument(message);
}

/** @satisfies PPL-SPEC-001693 Rejects stale views before native access. */
[[noreturn]] void
throw_invalid_ocaml_domain_view() {
  throw std::invalid_argument("PPL OCaml powerset view is no longer valid.");
}

/*! @satisfies PPL-SPEC-001693 */
value
ocaml_powerset_token(value owner) {
  CAMLparam1(owner);
  value token = Field(owner, 1);
  if (token == Val_unit) {
    token = caml_alloc_small(1, 0);
    Field(token, 0) = Val_unit;
    Store_field(owner, 1, token);
  }
  CAMLreturn(token);
}

/*! @satisfies PPL-SPEC-001693 Stores GC-visible owner and generation references. */
value
wrap_ocaml_domain_view(value native, value owner, value token, bool read_only) {
  value view = Val_unit;
  CAMLparam4(native, owner, token, view);
  view = caml_alloc_tuple(read_only ? 4 : 3);
  Store_field(view, 0, native);
  Store_field(view, 1, owner);
  Store_field(view, 2, token);
  if (read_only) Store_field(view, 3, Val_unit);
  CAMLreturn(view);
}

/*! @satisfies PPL-SPEC-001693 */
void
require_ocaml_iterator_owner(value iterator, value owner) {
  check_ocaml_domain_view(iterator);
  if (Field(iterator, 1) != owner) {
    throw std::invalid_argument("PPL OCaml iterator belongs to another powerset.");
  }
}

/*! @satisfies PPL-SPEC-001693 */
void
prepare_ocaml_domain_call(unsigned writable, bool stable,
                          std::initializer_list<value> domains) {
  // A fixed root array avoids native resources across an OCaml exception.
  value roots[8];
  const auto count = domains.size();
  if (count > 8) throw std::logic_error("Too many domain arguments.");
  std::copy(domains.begin(), domains.end(), roots);
  CAMLparamN(roots, count);
  CAMLlocal1(token);
  try {
    unsigned bit = 1;
    for (size_t i = 0; i < count; ++i, bit <<= 1) {
      check_ocaml_domain_view(roots[i]);
      if ((writable & bit) != 0 && Tag_val(roots[i]) != Custom_tag
          && Wosize_val(roots[i]) == 4) {
        throw std::invalid_argument("Borrowed powerset disjuncts are read-only; "
                                    "make an owned copy to modify one.");
      }
    }
    if (!stable) {
      for (size_t i = 0; i < count; ++i) {
        bool repeated = false;
        for (size_t j = 0; j < i; ++j) repeated = repeated || roots[i] == roots[j];
        if (!repeated && Tag_val(roots[i]) != Custom_tag
            && Wosize_val(roots[i]) == 2 && Field(roots[i], 1) != Val_unit) {
          token = caml_alloc_tuple(1);
          Field(token, 0) = Val_unit;
          Store_field(roots[i], 1, token);
        }
      }
    }
  }
  catch (...) {
    CAMLdrop;
    throw;
  }
  CAMLreturn0;
}

value
build_ocaml_coefficient(const Coefficient& ppl_coeff) {
  CAMLparam0();
  mpz_class z;
  assign_r(z, ppl_coeff, ROUND_NOT_NEEDED);
  CAMLreturn(ml_z_from_mpz(z.get_mpz_t()));
}

Coefficient
build_ppl_Coefficient(value coeff) {
  mpz_class z = mpz_class_val(coeff);
  return Coefficient(z);
}

Linear_Expression
build_ppl_Linear_Expression(value e) {
  // The variant tags follow the declaration of linear_expression.
  enum : tag_t {
    variable, coefficient, unary_plus, unary_minus, plus, minus, times
  };
  struct Visit {
    value expression;
    bool reduce;
  };
  const auto import_coefficient = [](value n) {
    // Zarith can raise an OCaml exception if its limb bit count exceeds
    // INT_MAX. The managed block bounds that count. Reject oversized
    // values through C++ unwinding while the work stacks are live.
    constexpr auto max_words = INT_MAX / (CHAR_BIT * sizeof(value));
    if (Is_block(n) && Wosize_val(n) > max_words) {
      throw std::invalid_argument("Zarith coefficient too large for GMP.");
    }
    return build_ppl_Coefficient(n);
  };

  // The caller holds the runtime lock and roots the expression. Read-only
  // traversal and coefficient import neither allocate managed objects nor
  // call OCaml, so the values in these native containers cannot move.
  std::vector<Visit> pending{{e, false}};
  std::deque<Linear_Expression> operands;
  std::unordered_set<value> ancestors;
  while (!pending.empty()) {
    const auto [expression, reduce] = pending.back();
    pending.pop_back();
    if (!reduce) {
      if (Is_long(expression) || Tag_val(expression) > times) {
        throw std::invalid_argument("Invalid OCaml linear expression.");
      }
      const tag_t tag = Tag_val(expression);
      if (tag == variable) {
        operands.emplace_back(build_ppl_Variable(Field(expression, 0)));
      }
      else if (tag == coefficient) {
        operands.emplace_back(import_coefficient(Field(expression, 0)));
      }
      else {
        if (!ancestors.insert(expression).second) {
          throw std::invalid_argument("Cyclic OCaml linear expression.");
        }
        pending.push_back({expression, true});
        if (tag == plus || tag == minus) {
          pending.push_back({Field(expression, 1), false});
        }
        pending.push_back({Field(expression, tag == times ? 1 : 0), false});
      }
      continue;
    }

    ancestors.erase(expression);
    switch (Tag_val(expression)) {
    case unary_minus:
      neg_assign(operands.back());
      break;
    case plus:
    case minus: {
      // Use the ordinary native operators so every subtree retains its
      // grouping, including any checked intermediate arithmetic.
      auto& left = operands[operands.size() - 2];
      const auto& right = operands.back();
      if (Tag_val(expression) == plus) {
        Linear_Expression sum = left + right;
        left.m_swap(sum);
      }
      else {
        Linear_Expression difference = left - right;
        left.m_swap(difference);
      }
      operands.pop_back();
      break;
    }
    case times:
      operands.back() *= import_coefficient(Field(expression, 0));
      break;
    case unary_plus:
      break;
    default:
      PPL_UNREACHABLE;
    }
  }
  return operands.back();
}

/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
Relation_Symbol
build_ppl_relsym(value caml_relsym) {
  assert(Is_long(caml_relsym));
  switch (Int_val(caml_relsym)) {
  case 0:
    return LESS_THAN;
  case 1:
    return LESS_OR_EQUAL;
  case 2:
    return EQUAL;
  case 3:
    return GREATER_OR_EQUAL;
  case 4:
    return GREATER_THAN;
  default:
    PPL_OCAML_UNEXPECTED_MSG("build_ppl_relsym(rel)");
  }
}

/*! @satisfies PPL-SPEC-001731 */
Bounded_Integer_Type_Width
build_ppl_bounded_integer_type_width(value caml_width) {
  assert(Is_long(caml_width));
  switch (Int_val(caml_width)) {
  case 0:
    return BITS_8;
  case 1:
    return BITS_16;
  case 2:
    return BITS_32;
  case 3:
    return BITS_64;
  case 4:
    return BITS_128;
  default:
    PPL_OCAML_UNEXPECTED_MSG("build_ppl_bounded_integer_type_"
                             "width(width)");
  }
}

/*! @satisfies PPL-SPEC-001731 */
Bounded_Integer_Type_Representation
build_ppl_bounded_integer_type_representation(value caml_rep) {
  assert(Is_long(caml_rep));
  switch (Int_val(caml_rep)) {
  case 0:
    return UNSIGNED;
  case 1:
    return SIGNED_2_COMPLEMENT;
  default:
    PPL_OCAML_UNEXPECTED_MSG("build_ppl_bounded_integer_type_"
                             "representation(rep)");
  }
}

/*! @satisfies PPL-SPEC-001731 */
Bounded_Integer_Type_Overflow
build_ppl_bounded_integer_type_overflow(value caml_oflow) {
  assert(Is_long(caml_oflow));
  switch (Int_val(caml_oflow)) {
  case 0:
    return OVERFLOW_WRAPS;
  case 1:
    return OVERFLOW_UNDEFINED;
  case 2:
    return OVERFLOW_IMPOSSIBLE;
  default:
    PPL_OCAML_UNEXPECTED_MSG("build_ppl_bounded_integer_type_"
                             "overflow(oflow)");
  }
}

/*! @satisfies PPL-SPEC-001731 */
Optimization_Mode
build_ppl_opt_mode(value caml_opt_mode) {
  assert(Is_long(caml_opt_mode));
  switch (Int_val(caml_opt_mode)) {
  case 0:
    return MINIMIZATION;
  case 1:
    return MAXIMIZATION;
  default:
    PPL_OCAML_UNEXPECTED_MSG("build_ppl_opt_mode(opt)");
  }
}

/*! @satisfies PPL-SPEC-001731 */
Degenerate_Element
build_ppl_Degenerate_Element(value de) {
  assert(Is_long(de));
  switch (Int_val(de)) {
  case 0:
    return UNIVERSE;
  case 1:
    return EMPTY;
  default:
    PPL_OCAML_UNEXPECTED_MSG("build_ppl_Degenerate_Element(de)");
  }
}

/*! @satisfies PPL-SPEC-001731 */
Complexity_Class
build_ppl_Complexity_Class(value cc) {
  assert(Is_long(cc));
  switch (Int_val(cc)) {
  case 0:
    return POLYNOMIAL_COMPLEXITY;
  case 1:
    return SIMPLEX_COMPLEXITY;
  case 2:
    return ANY_COMPLEXITY;
  default:
    PPL_OCAML_UNEXPECTED_MSG("build_ppl_Complexity_Class(cc)");
  }
}

/*! @satisfies PPL-SPEC-001731 */
MIP_Problem::Control_Parameter_Name
build_ppl_mip_problem_control_parameter_name(value caml_cp_name) {
  assert(Is_long(caml_cp_name));
  if (Int_val(caml_cp_name) == 0)
    return MIP_Problem::PRICING;
  else
    PPL_OCAML_UNEXPECTED_MSG("build_ppl_mip_problem_"
                             "control_parameter_name(cpn)");
}

/*! @satisfies PPL-SPEC-001731 */
MIP_Problem::Control_Parameter_Value
build_ppl_control_parameter_value(value caml_cp_value) {
  assert(Is_long(caml_cp_value));
  switch (Int_val(caml_cp_value)) {
  case 0:
    return MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT;
  case 1:
    return MIP_Problem::PRICING_STEEPEST_EDGE_EXACT;
  case 2:
    return MIP_Problem::PRICING_TEXTBOOK;
  default:
    PPL_OCAML_UNEXPECTED_MSG("build_ppl_control_parameter_value(cpv)");
  }
}

/*! @satisfies PPL-SPEC-001731 */
PIP_Problem::Control_Parameter_Name
build_ppl_pip_problem_control_parameter_name(value caml_cp_name) {
  assert(Is_long(caml_cp_name));
  switch (Int_val(caml_cp_name)) {
  case 0:
    return PIP_Problem::CUTTING_STRATEGY;
  case 1:
    return PIP_Problem::PIVOT_ROW_STRATEGY;
  default:
    PPL_OCAML_UNEXPECTED_MSG("build_ppl_pip_problem_"
                             "control_parameter_name(cpn)");
  }
}

/*! @satisfies PPL-SPEC-001731 */
PIP_Problem::Control_Parameter_Value
build_ppl_pip_problem_control_parameter_value(value caml_cp_value) {
  assert(Is_long(caml_cp_value));
  switch (Int_val(caml_cp_value)) {
  case 0:
    return PIP_Problem::CUTTING_STRATEGY_FIRST;
  case 1:
    return PIP_Problem::CUTTING_STRATEGY_DEEPEST;
  case 2:
    return PIP_Problem::CUTTING_STRATEGY_ALL;
  case 3:
    return PIP_Problem::PIVOT_ROW_STRATEGY_FIRST;
  case 4:
    return PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN;
  default:
    PPL_OCAML_UNEXPECTED_MSG("build_ppl_pip_problem_"
                             "control_parameter_value(cpv)");
  }
}

/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
Variables_Set
build_ppl_Variables_Set(value caml_vset) {
  Variables_Set ppl_vset;
  while (caml_vset != Val_emptylist) {
    ppl_vset.insert(value_to_ppl_dimension(Field(caml_vset, 0)));
    caml_vset = Field(caml_vset, 1);
  }
  return ppl_vset;
}

Constraint
build_ppl_Constraint(value c) {
  value e1 = Field(c, 0);
  value e2 = Field(c, 1);
  switch (Tag_val(c)) {
  case 0:
    // Less_Than
    return build_ppl_Linear_Expression(e1) < build_ppl_Linear_Expression(e2);
  case 1:
    // Less_Or_Equal
    return build_ppl_Linear_Expression(e1) <= build_ppl_Linear_Expression(e2);
  case 2:
    // Equal
    return build_ppl_Linear_Expression(e1) == build_ppl_Linear_Expression(e2);
  case 3:
    // Greater_Than
    return build_ppl_Linear_Expression(e1) > build_ppl_Linear_Expression(e2);
  case 4:
    // Greater_Or_Equal
    return build_ppl_Linear_Expression(e1) >= build_ppl_Linear_Expression(e2);
  default:
    throw std::invalid_argument("PPL OCaml interface invalid argument:\n"
                                "error building PPL::Constraint");
  }
}


/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
template <typename R>
CAMLprim value
get_inhomogeneous_term(const R& r) {
  CAMLparam0();
  CAMLlocal1(coeff_term);
  PPL_DIRTY_TEMP_COEFFICIENT(coeff);
  neg_assign(coeff, r.inhomogeneous_term());
  coeff_term = caml_alloc(1,1);
  Store_field(coeff_term, 0, build_ocaml_coefficient(coeff));
  CAMLreturn(coeff_term);
}

//! Takes from constraints, generators... the embedded linear
//! expression.
//! @param r Native expression-bearing object supplying the homogeneous terms.
//! @return An OCaml linear expression without the inhomogeneous term.
//! @satisfies PPL-SPEC-001692
//! @satisfies PPL-SPEC-001694
template <typename R>
CAMLprim value
get_linear_expression(const R& r) {
  CAMLparam0();
  CAMLlocal2(zero_term, zero_mpz);
  const auto zero = [&]() {
    zero_mpz = build_ocaml_coefficient(Coefficient_zero());
    zero_term = caml_alloc(1, 1);
    Store_field(zero_term, 0, zero_mpz);
    return zero_term;
  };
  const dimension_type dimension = r.space_dimension();
  if (dimension == 0) {
    CAMLreturn(zero());
  }
  if (dimension == 1) {
    Coefficient_traits::const_reference coefficient = r.coefficient(Variable(0));
    if (coefficient == 0) {
      CAMLreturn(zero());
    }
    CAMLlocal2(variable, term);
    variable = caml_alloc(1, 0);
    Store_field(variable, 0, ppl_dimension_to_value(0));
    term = caml_alloc(2, 6);
    Store_field(term, 0, build_ocaml_coefficient(coefficient));
    Store_field(term, 1, variable);
    CAMLreturn(term);
  }
  CAMLlocal4(sum, term1, term2, ml_le_var2);
  const auto& expression = [&]() -> decltype(auto) {
    if constexpr (requires { r.expression(); }) {
      return r.expression();
    }
    else {
      return (r);
    }
  }();
  bool first = true;
  expression.visit_nonzero_coefficients([&](auto coefficients) {
    for (auto i = coefficients.begin(), end = coefficients.end(); i != end; ++i) {
      ml_le_var2 = caml_alloc(1, 0);
      Store_field(ml_le_var2, 0, ppl_dimension_to_value(i.variable().id()));
      term2 = caml_alloc(2, 6);
      Store_field(term2, 0, build_ocaml_coefficient(*i));
      Store_field(term2, 1, ml_le_var2);
      if (first) {
        first = false;
        term1 = term2;
      }
      else {
        sum = caml_alloc(2, 4);
        Store_field(sum, 0, term1);
        Store_field(sum, 1, term2);
        term1 = sum;
      }
    }
  });
  if (first) {
    CAMLreturn(zero());
  }
  CAMLreturn(term1);
}

//! PIP solution values and artificial-parameter numerators are affine.
//! Keep get_linear_expression() homogeneous for constraints and generators.
//! @param expression Native affine expression to encode, including its constant.
//! @return The OCaml expression representing all variable and constant terms.
//! @satisfies PPL-SPEC-001692
//! @satisfies PPL-SPEC-001694
value
build_ocaml_affine_expression(const Linear_Expression& expression) {
  CAMLparam0();
  CAMLlocal4(homogeneous, coefficient, constant, sum);
  homogeneous = get_linear_expression(expression);
  if (expression.inhomogeneous_term() == 0)
    CAMLreturn(homogeneous);
  coefficient = build_ocaml_coefficient(expression.inhomogeneous_term());
  constant = caml_alloc(1, 1);
  Store_field(constant, 0, coefficient);
  sum = caml_alloc(2, 4);
  Store_field(sum, 0, homogeneous);
  Store_field(sum, 1, constant);
  CAMLreturn(sum);
}

value
build_ocaml_generator(const Generator& ppl_generator) {
  CAMLparam0();
  CAMLlocal1(caml_generator);
  switch (ppl_generator.type()) {
  case Generator::LINE: {
    // Store the linear expression. (1,0) stands for
    // allocate one block (the linear expression) with Tag 0 (a line here).
    caml_generator = caml_alloc(1,0);
    Store_field(caml_generator, 0, get_linear_expression(ppl_generator));
    CAMLreturn(caml_generator);
  }
  case Generator::RAY: {
    caml_generator = caml_alloc(1,1);
    Store_field(caml_generator, 0, get_linear_expression(ppl_generator));
    CAMLreturn(caml_generator);
  }
  case Generator::POINT: {
    // Allocates two blocks (the linear expression and the divisor)
    // of tag 2 (Point).
    caml_generator = caml_alloc(2,2);
    Store_field(caml_generator, 0, get_linear_expression(ppl_generator));
    const Coefficient& divisor = ppl_generator.divisor();
    Store_field(caml_generator, 1, build_ocaml_coefficient(divisor));
    CAMLreturn(caml_generator);
  }
  case Generator::CLOSURE_POINT:  {
    caml_generator = caml_alloc(2,3);
    Store_field(caml_generator, 0, get_linear_expression(ppl_generator));
    const Coefficient& divisor = ppl_generator.divisor();
    Store_field(caml_generator, 1, build_ocaml_coefficient(divisor));
    CAMLreturn(caml_generator);
  }
  } // switch (ppl_generator.type())
  PPL_UNREACHABLE;
}

value
build_ocaml_grid_generator(const Grid_Generator& ppl_grid_generator) {
  CAMLparam0();
  CAMLlocal1(caml_generator);
  switch (ppl_grid_generator.type()) {
  case Grid_Generator::LINE: {
    // Store the linear expression. (1,0) stands for
    // allocate one block (the linear expression) with Tag 0 (a line here).
    caml_generator = caml_alloc(1,0);
    Store_field(caml_generator, 0, get_linear_expression(ppl_grid_generator));
    CAMLreturn(caml_generator);
  }
  case Grid_Generator::PARAMETER: {
    caml_generator = caml_alloc(2,1);
    Store_field(caml_generator, 0, get_linear_expression(ppl_grid_generator));
    const Coefficient& divisor = ppl_grid_generator.divisor();
    Store_field(caml_generator, 1, build_ocaml_coefficient(divisor));
    CAMLreturn(caml_generator);
  }
  case Grid_Generator::POINT: {
    // Allocates two blocks (the linear expression and the divisor)
    // of tag 2 (Point).
    caml_generator = caml_alloc(2,2);
    Store_field(caml_generator, 0, get_linear_expression(ppl_grid_generator));
    const Coefficient& divisor = ppl_grid_generator.divisor();
    Store_field(caml_generator, 1, build_ocaml_coefficient(divisor));
    CAMLreturn(caml_generator);
  }
  } // switch (ppl_grid_generator.type())
  PPL_UNREACHABLE;
}

value
build_ocaml_constraint(const Constraint& ppl_constraint) {
  CAMLparam0();
  CAMLlocal1(caml_constraint);
  switch (ppl_constraint.type()) {
  case Constraint::EQUALITY: {
    caml_constraint = caml_alloc(2,2);
    Store_field(caml_constraint, 0, get_linear_expression(ppl_constraint));
    Store_field(caml_constraint, 1, get_inhomogeneous_term(ppl_constraint));
    CAMLreturn(caml_constraint);
  }
  case Constraint::STRICT_INEQUALITY: {
    caml_constraint = caml_alloc(2,3);
    Store_field(caml_constraint, 0, get_linear_expression(ppl_constraint));
    Store_field(caml_constraint, 1, get_inhomogeneous_term(ppl_constraint));
    CAMLreturn(caml_constraint);
  }
  case Constraint::NONSTRICT_INEQUALITY: {
    caml_constraint = caml_alloc(2,4);
    Store_field(caml_constraint, 0, get_linear_expression(ppl_constraint));
    Store_field(caml_constraint, 1, get_inhomogeneous_term(ppl_constraint));
    CAMLreturn(caml_constraint);
  }
  } // switch (ppl_constraint.type())
  PPL_UNREACHABLE;
}

value
build_ocaml_congruence(const Congruence& ppl_congruence) {
  CAMLparam0();
  CAMLlocal1(caml_congruence);
  caml_congruence = caml_alloc(3,0);
  Store_field(caml_congruence, 0, get_linear_expression(ppl_congruence));
  Store_field(caml_congruence, 1, get_inhomogeneous_term(ppl_congruence));
  const Coefficient& modulus = ppl_congruence.modulus();
  Store_field(caml_congruence, 2, build_ocaml_coefficient(modulus));
  CAMLreturn(caml_congruence);
}

/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
value
build_ocaml_congruence_system(const Congruence_System& ppl_cgs) {
  CAMLparam0();
  CAMLlocal2(result, new_tail);
  result = Val_emptylist;
  for (const auto& congruence : ppl_cgs) {
    new_tail = caml_alloc_tuple(2);
    Store_field(new_tail, 0, build_ocaml_congruence(congruence));
    Store_field(new_tail, 1, result);
    result = new_tail;
  }
  CAMLreturn(result);
}

/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
value
build_ocaml_constraint_system(const Constraint_System& ppl_cs) {
  CAMLparam0();
  CAMLlocal2(result, new_tail);
  result = Val_emptylist;
  for (const auto& constraint : ppl_cs) {
    new_tail = caml_alloc_tuple(2);
    Store_field(new_tail, 0, build_ocaml_constraint(constraint));
    Store_field(new_tail, 1, result);
    result = new_tail;
  }
  CAMLreturn(result);
}

/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
value
build_ocaml_generator_system(const Generator_System& ppl_gs) {
  CAMLparam0();
  CAMLlocal2(result, new_tail);
  result = Val_emptylist;
  for (const auto& generator : ppl_gs) {
    new_tail = caml_alloc_tuple(2);
    Store_field(new_tail, 0, build_ocaml_generator(generator));
    Store_field(new_tail, 1, result);
    result = new_tail;
  }
  CAMLreturn(result);
}

/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
value
build_ocaml_grid_generator_system(const Grid_Generator_System& ppl_ggs) {
  CAMLparam0();
  CAMLlocal2(result, new_tail);
  result = Val_emptylist;
  for (const auto& grid_generator : ppl_ggs) {
    new_tail = caml_alloc_tuple(2);
    Store_field(new_tail, 0, build_ocaml_grid_generator(grid_generator));
    Store_field(new_tail, 1, result);
    result = new_tail;
  }
  CAMLreturn(result);
}

/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
value
build_ocaml_poly_con_relation(Poly_Con_Relation& r) {
  CAMLparam0();
  CAMLlocal2(result, cons);
  result = Val_emptylist;
  while (r != Poly_Con_Relation::nothing()) {
    if (r.implies(Poly_Con_Relation::is_disjoint())) {
      cons = caml_alloc_tuple(2);
      Store_field(cons, 0, Val_int(0));
      Store_field(cons, 1, result);
      result = cons;
      r = r - Poly_Con_Relation::is_disjoint();
    }
    else if (r.implies(Poly_Con_Relation::strictly_intersects())) {
      cons = caml_alloc_tuple(2);
      Store_field(cons, 0, Val_int(1));
      Store_field(cons, 1, result);
      result = cons;
      r = r - Poly_Con_Relation::strictly_intersects();
    }
    else if (r.implies(Poly_Con_Relation::is_included())) {
      cons = caml_alloc_tuple(2);
      Store_field(cons, 0, Val_int(2));
      Store_field(cons, 1, result);
      result = cons;
      r = r - Poly_Con_Relation::is_included();
    }
    else if (r.implies(Poly_Con_Relation::saturates())) {
      cons = caml_alloc_tuple(2);
      Store_field(cons, 0, Val_int(3));
      Store_field(cons, 1, result);
      result = cons;
      r = r - Poly_Con_Relation::saturates();
    }
  }
  CAMLreturn(result);
}

/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
value
build_ocaml_poly_gen_relation(Poly_Gen_Relation& r) {
  CAMLparam0();
  CAMLlocal2(result, cons);
  result = Val_emptylist;
  while (r != Poly_Gen_Relation::nothing()) {
    if (r.implies(Poly_Gen_Relation::subsumes())) {
      cons = caml_alloc_tuple(2);
      Store_field(cons, 0, Val_int(0));
      Store_field(cons, 1, result);
      result = cons;
      r = r - Poly_Gen_Relation::subsumes();
    }
  }
  CAMLreturn(result);
}

Congruence
build_ppl_Congruence(value c) {
  value e1 = Field(c, 0);
  value e2 = Field(c, 1);
  mpz_class z = mpz_class_val(Field(c, 2));
  Linear_Expression lhs = build_ppl_Linear_Expression(e1);
  Linear_Expression rhs = build_ppl_Linear_Expression(e2);
  return (lhs %= rhs) / z;
}

Generator
build_ppl_Generator(value g) {
  switch (Tag_val(g)) {
  case 0:
    // Line
    return Generator::line(build_ppl_Linear_Expression(Field(g, 0)));
  case 1:
    // Ray
    return Generator::ray(build_ppl_Linear_Expression(Field(g, 0)));
  case 2: {
    // Point
    mpz_class z = mpz_class_val(Field(g, 1));
    return Generator::point(build_ppl_Linear_Expression(Field(g, 0)),
                            Coefficient(z));
  }
  case 3: {
    // Closure_point
    mpz_class z = mpz_class_val(Field(g, 1));
    return Generator::closure_point(build_ppl_Linear_Expression(Field(g, 0)),
                                    Coefficient(z));
  }
  default:
    throw std::invalid_argument("PPL OCaml interface invalid argument:\n"
                                "error building PPL::Generator");
  }
}

Grid_Generator
build_ppl_Grid_Generator(value gg) {
  switch (Tag_val(gg)) {
   case 0:
     // Line
     return grid_line(build_ppl_Linear_Expression(Field(gg, 0)));
   case 1: {
     // Parameter
     mpz_class z = mpz_class_val(Field(gg, 1));
     return parameter(build_ppl_Linear_Expression(Field(gg, 0)),
                      Coefficient(z));
   }
   case 2: {
     // Point
     mpz_class z = mpz_class_val(Field(gg, 1));
     return grid_point(build_ppl_Linear_Expression(Field(gg, 0)),
                       Coefficient(z));
   }
  default:
    // We should not be here!
    throw std::invalid_argument("PPL OCaml interface invalid argument:\n"
                                "error building PPL::Grid_Generator");
  }
}

/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
Constraint_System
build_ppl_Constraint_System(value cl) {
  Constraint_System cs;
  while (cl != Val_emptylist) {
    cs.insert(build_ppl_Constraint(Field(cl, 0)));
    cl = Field(cl, 1);
  }
  return cs;
}

/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
Generator_System
build_ppl_Generator_System(value gl) {
  Generator_System gs;
  while (gl != Val_emptylist) {
    gs.insert(build_ppl_Generator(Field(gl, 0)));
    gl = Field(gl, 1);
  }
  return gs;
}

/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
Congruence_System
build_ppl_Congruence_System(value cgl) {
  Congruence_System cgs;
  while (cgl != Val_emptylist) {
    cgs.insert(build_ppl_Congruence(Field(cgl, 0)));
    cgl = Field(cgl, 1);
  }
  return cgs;
}

/*! @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001694 */
Grid_Generator_System
build_ppl_Grid_Generator_System(value caml_ggs) {
  Grid_Generator_System ggs;
  while (caml_ggs != Val_emptylist) {
    ggs.insert(build_ppl_Grid_Generator(Field(caml_ggs, 0)));
    caml_ggs = Field(caml_ggs, 1);
  }
  return ggs;
}

//! Give access to the embedded MIP_Problem* in \p v.
//! @satisfies PPL-SPEC-001693
inline MIP_Problem*&
p_MIP_Problem_val(value v) {
  return *reinterpret_cast<MIP_Problem**>(Data_custom_val(v));
}

/*! @satisfies PPL-SPEC-001693 Releases the owned native solver object. */
void
custom_MIP_Problem_finalize(value v) {
  delete p_MIP_Problem_val(v);
}

/*! @satisfies PPL-SPEC-001693 */
static struct custom_operations MIP_Problem_custom_operations = {
  "com.bugseng.ppl" "." PPL_VERSION "." "MIP_Problem",
  custom_MIP_Problem_finalize,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default
};

/** @satisfies PPL-SPEC-001693 Allocates the managed owner before constructing its native problem. */
inline value
allocate_owned_MIP_Problem() {
  return allocate_native_ocaml_owner<MIP_Problem>(&MIP_Problem_custom_operations);
}

//! A problem is a GC-scanned pair (native owner, validity token). A tree
//! handle is a GC-scanned triple (native pointer, problem, captured token).
//! The custom blocks contain only native pointers, never OCaml values.
//! @param v The native-owner custom block, rather than the scanned problem pair.
//! @return A reference to the native problem pointer stored in that owner block.
//! @satisfies PPL-SPEC-001693
inline PIP_Problem*&
raw_p_PIP_Problem_val(value v) {
  return *reinterpret_cast<PIP_Problem**>(Data_custom_val(v));
}

/*! @satisfies PPL-SPEC-001693 */
inline PIP_Problem*&
p_PIP_Problem_val(value v) {
  return raw_p_PIP_Problem_val(Field(v, 0));
}

/*! @satisfies PPL-SPEC-001693 Releases the owned native solver object. */
void
custom_PIP_Problem_finalize(value v) {
  delete raw_p_PIP_Problem_val(v);
}

/*! @satisfies PPL-SPEC-001693 */
static struct custom_operations PIP_Problem_custom_operations = {
  "com.bugseng.ppl" "." PPL_VERSION "." "PIP_Problem",
  custom_PIP_Problem_finalize,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default
};

//! A fresh heap object is a token with no wraparound or reuse while a
//! handle still refers to it. A unit/immediate value would not be unique.
//! @return A freshly allocated token to be retained by an owner or borrowed view.
//! @satisfies PPL-SPEC-001693
inline value
new_PIP_Problem_view_token() {
  value token = caml_alloc_small(1, 0);
  Field(token, 0) = Val_unit;
  return token;
}

/** @satisfies PPL-SPEC-001693 Wraps a native problem already attached to its rooted managed owner. */
inline value
wrap_owned_PIP_Problem(value native_owner) {
  CAMLparam1(native_owner);
  value problem = caml_alloc_small(2, 0);
  Field(problem, 0) = native_owner;
  // The fresh owner block is also the unique initial validity token.
  Field(problem, 1) = native_owner;
  CAMLreturn(problem);
}

//! Invalidate before entering a native mutator, including clear and both
//! sides of swap. This also protects against partially completed updates.
//! Allocate first: if allocation fails, no native update has occurred.
//! @param problem The scanned problem pair whose old view token is replaced.
//! @satisfies PPL-SPEC-001693
inline void
invalidate_PIP_Problem_views(value problem) {
  CAMLparam1(problem);
  CAMLlocal1(token);
  token = new_PIP_Problem_view_token();
  Store_field(problem, 1, token);
  CAMLreturn0;
}

//! Nodes remain owned by PIP_Problem. The scanned wrapper, rather than the
//! custom pointer block, keeps that owner and its validity token alive.
//! @satisfies PPL-SPEC-001693
static struct custom_operations PIP_Tree_Node_custom_operations = {
  "com.bugseng.ppl" "." PPL_VERSION "." "PIP_Tree_Node",
  custom_finalize_default,
  custom_compare_default,
  custom_hash_default,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default
};

/*! @satisfies PPL-SPEC-001693 */
inline const PIP_Tree_Node*
p_PIP_Tree_Node_val(value v) {
  const value problem = Field(v, 1);
  if (Field(v, 2) != Field(problem, 1))
    throw std::invalid_argument("PPL OCaml PIP tree handle is no longer valid:\n"
                                "the owning problem has been modified.");
  return *reinterpret_cast<const PIP_Tree_Node**>(Data_custom_val(Field(v, 0)));
}

/*! @satisfies PPL-SPEC-001693 */
inline value
unregistered_value_p_PIP_Tree_Node(const PIP_Tree_Node* pip_tree,
                                  value problem, value token) {
  CAMLparam2(problem, token);
  CAMLlocal2(pointer, node);
  pointer = caml_alloc_custom(&PIP_Tree_Node_custom_operations,
                               sizeof(PIP_Tree_Node*), 0, 1);
  *reinterpret_cast<const PIP_Tree_Node**>(Data_custom_val(pointer)) = pip_tree;
  node = caml_alloc_tuple(3);
  Store_field(node, 0, pointer);
  Store_field(node, 1, problem);
  Store_field(node, 2, token);
  CAMLreturn(node);
}

/*! @satisfies PPL-SPEC-001693 */
inline const PIP_Tree_Node*
ppl_PIP_Tree_Node_get_child(const PIP_Tree_Node* parent, bool branch) {
  if (parent == 0)
    throw std::invalid_argument("ppl_PIP_Tree_Node_get_child(node):\n"
                                "node is bottom.");
  if (const PIP_Decision_Node* ppl_dec = parent->as_decision())
    return ppl_dec->child_node(branch);
  else
    throw std::invalid_argument("ppl_PIP_Tree_Node_get_child(node):\n"
                                "node is not a decision node (solution).");
}

} // namespace OCaml

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library

using namespace Parma_Polyhedra_Library;
using namespace Parma_Polyhedra_Library::Interfaces::OCaml;

extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_new_MIP_Problem_from_space_dimension(value d) {
  CAMLparam0();
  PPL_OCAML_TRY {
    const dimension_type dd = value_to_ppl_dimension(d);
    // Construction makes no managed allocation. Initialize before any GC point.
    value result = caml_alloc_custom(&MIP_Problem_custom_operations,
                                    sizeof(MIP_Problem*), 0, 1);
    try {
      p_MIP_Problem_val(result) = new MIP_Problem(dd);
    }
    catch (...) {
      p_MIP_Problem_val(result) = nullptr;
      throw;
    }
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_new_MIP_Problem(value d, value caml_cs, value caml_cost, value caml_opt_mode) {
  value result = Val_unit;
  CAMLparam3(caml_cs, caml_cost, result);
  PPL_OCAML_TRY {
    const dimension_type dd = value_to_ppl_dimension(d);
    result = allocate_owned_MIP_Problem();
    const Constraint_System ppl_cs = build_ppl_Constraint_System(caml_cs);
    const Linear_Expression ppl_cost = build_ppl_Linear_Expression(caml_cost);
    const Optimization_Mode ppl_opt_mode = build_ppl_opt_mode(caml_opt_mode);
    p_MIP_Problem_val(result) = new MIP_Problem(dd, ppl_cs, ppl_cost, ppl_opt_mode);
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}


extern "C"
/*! @satisfies PPL-SPEC-001468
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_space_dimension(value ph) {
  CAMLparam1(ph);
  PPL_OCAML_TRY {
    const MIP_Problem& pph = *p_MIP_Problem_val(ph);
    dimension_type d = pph.space_dimension();
    CAMLreturn(ppl_dimension_to_value(d));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001473
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_integer_space_dimensions(value caml_mip) {
  CAMLparam1(caml_mip);
  CAMLlocal2(result, new_tail);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    const Variables_Set& ppl_ivars = ppl_mip.integer_space_dimensions();
    result = Val_emptylist;
    for (const auto& dimension : std::views::reverse(std::as_const(ppl_ivars))) {
      new_tail = caml_alloc_tuple(2);
      Store_field(new_tail, 0, ppl_dimension_to_value(dimension));
      Store_field(new_tail, 1, result);
      result = new_tail;
    }
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001471
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_constraints(value caml_mip) {
  CAMLparam1(caml_mip);
  PPL_OCAML_TRY {
    const MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    Constraint_System cs;
    for (const auto& constraint :
         std::ranges::subrange(ppl_mip.constraints_begin(),
                               ppl_mip.constraints_end())) {
      cs.insert(constraint);
    }
    CAMLreturn(build_ocaml_constraint_system(cs));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001472
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_add_space_dimensions_and_embed(value caml_mip, value dim) {
  CAMLparam2(caml_mip, dim);
  PPL_OCAML_TRY {
    const dimension_type ppl_dim = value_to_ppl_dimension(dim);
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    ppl_mip.add_space_dimensions_and_embed(ppl_dim);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001473
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_add_to_integer_space_dimensions(value caml_mip,
                                                value caml_ivars) {
  CAMLparam2(caml_mip, caml_ivars);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    ppl_mip.add_to_integer_space_dimensions(build_ppl_Variables_Set(caml_ivars));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001472
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_add_constraint(value caml_mip,
                               value caml_constraint) {
  CAMLparam2(caml_mip, caml_constraint);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    ppl_mip.add_constraint(build_ppl_Constraint(caml_constraint));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001472
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_add_constraints(value caml_mip,
                                value caml_constraints) {
  CAMLparam2(caml_mip, caml_constraints);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    ppl_mip.add_constraints(build_ppl_Constraint_System(caml_constraints));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001474
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_set_objective_function(value caml_mip,
                                       value caml_cost) {
  CAMLparam2(caml_mip, caml_cost);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    ppl_mip.set_objective_function(build_ppl_Linear_Expression(caml_cost));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001475
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_is_satisfiable(value caml_mip) {
  CAMLparam1(caml_mip);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    CAMLreturn(Val_bool(ppl_mip.is_satisfiable()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001476
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_solve(value caml_mip) {
  CAMLparam1(caml_mip);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    MIP_Problem_Status mip_status = ppl_mip.solve();
    switch (mip_status) {
    case UNFEASIBLE_MIP_PROBLEM:
      CAMLreturn(Val_int(0));
    case UNBOUNDED_MIP_PROBLEM:
      CAMLreturn(Val_int(1));
    case OPTIMIZED_MIP_PROBLEM:
      CAMLreturn(Val_int(2));
    }
    PPL_UNREACHABLE;
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001471
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_optimization_mode(value caml_mip) {
  CAMLparam1(caml_mip);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    Optimization_Mode opt_mode = ppl_mip.optimization_mode();
    switch (opt_mode) {
    case MINIMIZATION:
      CAMLreturn(Val_int(0));
    case MAXIMIZATION:
      CAMLreturn(Val_int(1));
    }
    PPL_UNREACHABLE;
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001480
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_set_control_parameter(value caml_mip,
                                      value caml_cp_value) {
  CAMLparam2(caml_mip, caml_cp_value);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    MIP_Problem::Control_Parameter_Value ppl_cp_value
      = build_ppl_control_parameter_value(caml_cp_value);
    ppl_mip.set_control_parameter(ppl_cp_value);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001480
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_get_control_parameter(value caml_mip,
                                      value caml_cp_name) {
  CAMLparam2(caml_mip, caml_cp_name);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    MIP_Problem::Control_Parameter_Name ppl_cp_name
      = build_ppl_mip_problem_control_parameter_name(caml_cp_name);
    MIP_Problem::Control_Parameter_Value ppl_cp_value
      = ppl_mip.get_control_parameter(ppl_cp_name);
    switch (ppl_cp_value) {
    case MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT:
      CAMLreturn(Val_int(0));
    case MIP_Problem::PRICING_STEEPEST_EDGE_EXACT:
      CAMLreturn(Val_int(1));
    case MIP_Problem::PRICING_TEXTBOOK:
      CAMLreturn(Val_int(2));
    }
    PPL_UNREACHABLE;
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001478
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_feasible_point(value caml_mip) {
  CAMLparam1(caml_mip);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    CAMLreturn(build_ocaml_generator(ppl_mip.feasible_point()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001479
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_optimizing_point(value caml_mip) {
  CAMLparam1(caml_mip);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    CAMLreturn(build_ocaml_generator(ppl_mip.optimizing_point()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001479
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_optimal_value(value caml_mip) {
  CAMLparam1(caml_mip);
  CAMLlocal1(caml_return_value);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    PPL_DIRTY_TEMP_COEFFICIENT(num);
    PPL_DIRTY_TEMP_COEFFICIENT(den);
    ppl_mip.optimal_value(num, den);
    caml_return_value = caml_alloc(2,0);
    Store_field(caml_return_value, 0, build_ocaml_coefficient(num));
    Store_field(caml_return_value, 1, build_ocaml_coefficient(den));
    CAMLreturn(caml_return_value);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001477
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_evaluate_objective_function(value caml_mip,
                                            value caml_generator) {
  CAMLparam2(caml_mip, caml_generator);
  CAMLlocal1(caml_return_value);
  PPL_OCAML_TRY {
    Generator g = build_ppl_Generator(caml_generator);
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    PPL_DIRTY_TEMP_COEFFICIENT(num);
    PPL_DIRTY_TEMP_COEFFICIENT(den);
    ppl_mip.evaluate_objective_function(g, num, den);
    caml_return_value = caml_alloc(2,0);
    Store_field(caml_return_value, 0, build_ocaml_coefficient(num));
    Store_field(caml_return_value, 1, build_ocaml_coefficient(den));
    CAMLreturn(caml_return_value);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001482
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_OK(value caml_mip) {
  CAMLparam1(caml_mip);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    CAMLreturn(Val_bool(ppl_mip.OK()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001471
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_objective_function(value caml_mip) {
  CAMLparam1(caml_mip);
  CAMLlocal4(homogeneous_term, inhomogeneous_term, sum, coeff);
  PPL_OCAML_TRY {
    const MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    const Linear_Expression& ppl_obj_func = ppl_mip.objective_function();
    homogeneous_term = get_linear_expression(ppl_obj_func);
    inhomogeneous_term
      = build_ocaml_coefficient(ppl_obj_func.inhomogeneous_term());
    coeff = caml_alloc(1,1);
    Store_field(coeff, 0, inhomogeneous_term);
    sum = caml_alloc(2,4);
    Store_field(sum, 0, homogeneous_term);
    Store_field(sum, 1, coeff);
    CAMLreturn(sum);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001470
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_clear(value caml_mip) {
  CAMLparam1(caml_mip);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    ppl_mip.clear();
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001474
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_set_optimization_mode(value caml_mip, value caml_opt_mode) {
  CAMLparam2(caml_mip, caml_opt_mode);
  PPL_OCAML_TRY {
    Optimization_Mode ppl_opt_mode= build_ppl_opt_mode(caml_opt_mode);
    MIP_Problem& ppl_mip = *p_MIP_Problem_val(caml_mip);
    ppl_mip.set_optimization_mode(ppl_opt_mode);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001470
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_swap(value caml_mip1, value caml_mip2) {
  CAMLparam2(caml_mip1, caml_mip2);
  PPL_OCAML_TRY {
    MIP_Problem& ppl_mip1 = *p_MIP_Problem_val(caml_mip1);
    MIP_Problem& ppl_mip2 = *p_MIP_Problem_val(caml_mip2);
    swap(ppl_mip1, ppl_mip2);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001481
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_MIP_Problem_ascii_dump(value caml_mip) {
  CAMLparam1(caml_mip);
  PPL_OCAML_TRY {
    MIP_Problem& mip = *p_MIP_Problem_val(caml_mip);
    std::ostringstream s;
    mip.ascii_dump(s);
    CAMLreturn(caml_copy_string(s.str().c_str()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_new_PIP_Problem_from_space_dimension(value d) {
  value result = Val_unit;
  CAMLparam1(result);
  PPL_OCAML_TRY {
    const dimension_type dd = value_to_ppl_dimension(d);
    result = allocate_native_ocaml_owner<PIP_Problem>(&PIP_Problem_custom_operations);
    raw_p_PIP_Problem_val(result) = new PIP_Problem(dd);
    CAMLreturn(wrap_owned_PIP_Problem(result));
  }
  PPL_OCAML_CATCH
}

extern "C"
/** @satisfies PPL-SPEC-001693 Publishes native ownership only after managed allocation. */
CAMLprim value
ppl_new_PIP_Problem(value d, value caml_cs, value caml_vset) {
  value result = Val_unit;
  CAMLparam3(caml_cs, caml_vset, result);
  PPL_OCAML_TRY {
    const dimension_type dd = value_to_ppl_dimension(d);
    result = allocate_native_ocaml_owner<PIP_Problem>(&PIP_Problem_custom_operations);
    {
      const Constraint_System ppl_cs = build_ppl_Constraint_System(caml_cs);
      const Variables_Set ppl_vset = build_ppl_Variables_Set(caml_vset);
      raw_p_PIP_Problem_val(result)
        = new PIP_Problem(dd, ppl_cs.begin(), ppl_cs.end(), ppl_vset);
    }
    CAMLreturn(wrap_owned_PIP_Problem(result));
  }
  PPL_OCAML_CATCH
}


extern "C"
/*! @satisfies PPL-SPEC-001484
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_space_dimension(value pip) {
  CAMLparam1(pip);
  PPL_OCAML_TRY {
    const PIP_Problem& ppip = *p_PIP_Problem_val(pip);
    const dimension_type d = ppip.space_dimension();
    CAMLreturn(ppl_dimension_to_value(d));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001487
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_parameter_space_dimensions(value caml_pip) {
  CAMLparam1(caml_pip);
  CAMLlocal2(result, new_tail);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    const Variables_Set& ppl_ivars = ppl_pip.parameter_space_dimensions();
    result = Val_emptylist;
    for (const auto& dimension : std::views::reverse(std::as_const(ppl_ivars))) {
      new_tail = caml_alloc_tuple(2);
      Store_field(new_tail, 0, ppl_dimension_to_value(dimension));
      Store_field(new_tail, 1, result);
      result = new_tail;
    }
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001487
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_constraints(value caml_pip) {
  CAMLparam1(caml_pip);
  PPL_OCAML_TRY {
    const PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    Constraint_System cs;
    for (const auto& constraint :
         std::ranges::subrange(ppl_pip.constraints_begin(),
                               ppl_pip.constraints_end())) {
      cs.insert(constraint);
    }
    CAMLreturn(build_ocaml_constraint_system(cs));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001486
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_add_space_dimensions_and_embed(value caml_pip,
                                               value vdim, value pdim) {
  CAMLparam3(caml_pip, vdim, pdim);
  PPL_OCAML_TRY {
    dimension_type ppl_vdim = value_to_ppl_dimension(vdim);
    dimension_type ppl_pdim = value_to_ppl_dimension(pdim);
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    invalidate_PIP_Problem_views(caml_pip);
    ppl_pip.add_space_dimensions_and_embed(ppl_vdim, ppl_pdim);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001487
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_add_to_parameter_space_dimensions(value caml_pip,
                                                  value caml_ivars) {
  CAMLparam2(caml_pip, caml_ivars);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    invalidate_PIP_Problem_views(caml_pip);
    ppl_pip.add_to_parameter_space_dimensions
      (build_ppl_Variables_Set(caml_ivars));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001488
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_add_constraint(value caml_pip,
                               value caml_constraint) {
  CAMLparam2(caml_pip, caml_constraint);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    invalidate_PIP_Problem_views(caml_pip);
    ppl_pip.add_constraint(build_ppl_Constraint(caml_constraint));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001488
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_add_constraints(value caml_pip,
                                value caml_constraints) {
  CAMLparam2(caml_pip, caml_constraints);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    invalidate_PIP_Problem_views(caml_pip);
    ppl_pip.add_constraints(build_ppl_Constraint_System(caml_constraints));
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001492
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_set_big_parameter_dimension(value caml_pip,
                                            value caml_dim) {
  CAMLparam2(caml_pip, caml_dim);
  PPL_OCAML_TRY {
    const dimension_type ppl_dim = value_to_ppl_dimension(caml_dim);
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    invalidate_PIP_Problem_views(caml_pip);
    ppl_pip.set_big_parameter_dimension(ppl_dim);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001492
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_get_big_parameter_dimension(value caml_pip) {
  CAMLparam1(caml_pip);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    dimension_type d = ppl_pip.get_big_parameter_dimension();
    if (d == not_a_dimension())
      throw std::invalid_argument("ppl_PIP_Problem_get_big_parameter_dimension"
                                  "(pip):\n"
                                  "big parameter dimension has not been set.");
    CAMLreturn(ppl_dimension_to_value(d));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001492
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_has_big_parameter_dimension(value caml_pip) {
  CAMLparam1(caml_pip);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    dimension_type d = ppl_pip.get_big_parameter_dimension();
    CAMLreturn(Val_bool(d != not_a_dimension()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001489
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_is_satisfiable(value caml_pip) {
  CAMLparam1(caml_pip);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    CAMLreturn(Val_bool(ppl_pip.is_satisfiable()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001489
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_solve(value caml_pip) {
  CAMLparam1(caml_pip);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    PIP_Problem_Status pip_status = ppl_pip.solve();
    switch (pip_status) {
    case UNFEASIBLE_PIP_PROBLEM:
      CAMLreturn(Val_int(0));
    case OPTIMIZED_PIP_PROBLEM:
      CAMLreturn(Val_int(1));
    }
    PPL_UNREACHABLE;
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001491
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_set_control_parameter(value caml_pip,
                                      value caml_cp_value) {
  CAMLparam2(caml_pip, caml_cp_value);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    PIP_Problem::Control_Parameter_Value ppl_cp_value
      = build_ppl_pip_problem_control_parameter_value(caml_cp_value);
    invalidate_PIP_Problem_views(caml_pip);
    ppl_pip.set_control_parameter(ppl_cp_value);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001491
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_get_control_parameter(value caml_pip,
                                      value caml_cp_name) {
  CAMLparam2(caml_pip, caml_cp_name);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    PIP_Problem::Control_Parameter_Name ppl_cp_name
      = build_ppl_pip_problem_control_parameter_name(caml_cp_name);
    PIP_Problem::Control_Parameter_Value ppl_cp_value
      = ppl_pip.get_control_parameter(ppl_cp_name);
    switch (ppl_cp_value) {
    case PIP_Problem::CUTTING_STRATEGY_FIRST:
      CAMLreturn(Val_int(0));
    case PIP_Problem::CUTTING_STRATEGY_DEEPEST:
      CAMLreturn(Val_int(1));
    case PIP_Problem::CUTTING_STRATEGY_ALL:
      CAMLreturn(Val_int(2));
    case PIP_Problem::PIVOT_ROW_STRATEGY_FIRST:
      CAMLreturn(Val_int(3));
    case PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN:
      CAMLreturn(Val_int(4));
    default:
      PPL_UNREACHABLE;
      CAMLreturn(Val_int(5));
    }
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001490
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_solution(value caml_pip) {
  CAMLparam1(caml_pip);
  CAMLlocal1(token);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    token = Field(caml_pip, 1);
    const PIP_Tree_Node* ppl_node = ppl_pip.solution();
    CAMLreturn(unregistered_value_p_PIP_Tree_Node(ppl_node, caml_pip, token));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001490
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_optimizing_solution(value caml_pip) {
  CAMLparam1(caml_pip);
  CAMLlocal1(token);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    token = Field(caml_pip, 1);
    const PIP_Tree_Node* ppl_node = ppl_pip.optimizing_solution();
    CAMLreturn(unregistered_value_p_PIP_Tree_Node(ppl_node, caml_pip, token));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001495
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_OK(value caml_pip) {
  CAMLparam1(caml_pip);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    CAMLreturn(Val_bool(ppl_pip.OK()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001485
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_clear(value caml_pip) {
  CAMLparam1(caml_pip);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip = *p_PIP_Problem_val(caml_pip);
    invalidate_PIP_Problem_views(caml_pip);
    ppl_pip.clear();
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001485
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_swap(value caml_pip1, value caml_pip2) {
  CAMLparam2(caml_pip1, caml_pip2);
  PPL_OCAML_TRY {
    PIP_Problem& ppl_pip1 = *p_PIP_Problem_val(caml_pip1);
    PIP_Problem& ppl_pip2 = *p_PIP_Problem_val(caml_pip2);
    invalidate_PIP_Problem_views(caml_pip1);
    invalidate_PIP_Problem_views(caml_pip2);
    swap(ppl_pip1, ppl_pip2);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001494
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Problem_ascii_dump(value caml_pip) {
  CAMLparam1(caml_pip);
  PPL_OCAML_TRY {
    PIP_Problem& pip = *p_PIP_Problem_val(caml_pip);
    std::ostringstream s;
    pip.ascii_dump(s);
    CAMLreturn(caml_copy_string(s.str().c_str()));
  }
  PPL_OCAML_CATCH
}

/*! @satisfies PPL-SPEC-001496
    @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001693 */
value
build_ocaml_artificial_parameter(const PIP_Tree_Node::Artificial_Parameter&
                                 ppl_artificial_parameter) {
  CAMLparam0();
  CAMLlocal1(caml_artificial_parameter);
  caml_artificial_parameter = caml_alloc(2,0);
  Store_field(caml_artificial_parameter, 0,
              build_ocaml_affine_expression(ppl_artificial_parameter));
  const Coefficient& denominator = ppl_artificial_parameter.denominator();
  Store_field(caml_artificial_parameter, 1,
              build_ocaml_coefficient(denominator));
  CAMLreturn(caml_artificial_parameter);
}

extern "C"
/*! @satisfies PPL-SPEC-001496
    @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Tree_Node_constraints(value caml_node) {
  CAMLparam1(caml_node);
  PPL_OCAML_TRY {
    const PIP_Tree_Node* ppl_node = p_PIP_Tree_Node_val(caml_node);
    if (ppl_node == 0)
      throw std::invalid_argument("ppl_PIP_Tree_Node_constraints(node):\n"
                                  "node is bottom.");
    const Constraint_System& ppl_cs = ppl_node->constraints();
    CAMLreturn(build_ocaml_constraint_system(ppl_cs));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001496
    @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Tree_Node_is_bottom(value caml_node) {
  CAMLparam1(caml_node);
  PPL_OCAML_TRY {
    const PIP_Tree_Node* ppl_node = p_PIP_Tree_Node_val(caml_node);
    CAMLreturn(Val_bool(ppl_node == 0));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001496
    @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Tree_Node_is_solution(value caml_node) {
  CAMLparam1(caml_node);
  PPL_OCAML_TRY {
    const PIP_Tree_Node* ppl_node = p_PIP_Tree_Node_val(caml_node);
    CAMLreturn(Val_bool(ppl_node != 0
                        && ppl_node->as_solution() != 0));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001496
    @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Tree_Node_is_decision(value caml_node) {
  CAMLparam1(caml_node);
  PPL_OCAML_TRY {
    const PIP_Tree_Node* ppl_node = p_PIP_Tree_Node_val(caml_node);
    CAMLreturn(Val_bool(ppl_node != 0
                        && ppl_node->as_decision() != 0));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001496
    @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Tree_Node_artificials(value caml_node) {
  CAMLparam1(caml_node);
  CAMLlocal2(result, new_tail);
  PPL_OCAML_TRY {
    const PIP_Tree_Node* ppl_node = p_PIP_Tree_Node_val(caml_node);
    if (ppl_node == 0)
      throw std::invalid_argument("ppl_PIP_Tree_Node_artificials(node):\n"
                                  "node is bottom.");
    result = Val_emptylist;
    // Prepending reverses traversal order: visit the stored sequence backwards.
    auto first = ppl_node->art_parameter_begin();
    auto current = ppl_node->art_parameter_end();
    while (current != first) {
      --current;
      new_tail = caml_alloc_tuple(2);
      Store_field(new_tail, 0, build_ocaml_artificial_parameter(*current));
      Store_field(new_tail, 1, result);
      result = new_tail;
    }
    CAMLreturn(result);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001496
    @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Tree_Node_OK(value caml_node) {
  CAMLparam1(caml_node);
  PPL_OCAML_TRY {
    const PIP_Tree_Node* ppl_node = p_PIP_Tree_Node_val(caml_node);
    if (ppl_node == 0)
      throw std::invalid_argument("ppl_PIP_Tree_Node_OK(node):\n"
                                  "node is bottom.");
    CAMLreturn(Val_bool(ppl_node->OK()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001496
    @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Tree_Node_ascii_dump(value caml_node) {
  CAMLparam1(caml_node);
  PPL_OCAML_TRY {
    const PIP_Tree_Node* ppl_node = p_PIP_Tree_Node_val(caml_node);
    if (ppl_node == 0)
      throw std::invalid_argument("ppl_PIP_Tree_Node_ascii_dump(node):\n"
                                  "node is bottom.");
    std::ostringstream s;
    ppl_node->ascii_dump(s);
    CAMLreturn(caml_copy_string(s.str().c_str()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001496
    @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Tree_Node_parametric_values(value caml_node,
                                        value caml_dim) {
  CAMLparam2(caml_node, caml_dim);
  PPL_OCAML_TRY {
    const PIP_Tree_Node* ppl_node = p_PIP_Tree_Node_val(caml_node);
    if (ppl_node == 0)
      throw std::invalid_argument("ppl_PIP_Tree_Node_get_parametric_values"
                                  "(node, dim):\n"
                                  "node is not a solution node (bottom).");
    const PIP_Solution_Node* ppl_sol = ppl_node->as_solution();
    if (ppl_sol == 0)
      throw std::invalid_argument("ppl_PIP_Tree_Node_get_parametric_values"
                                  "(node, dim):\n"
                                  "node is not a solution node (decision).");
    Variable var(value_to_ppl_dimension(caml_dim));
    const Linear_Expression& ppl_le = ppl_sol->parametric_values(var);
    CAMLreturn(build_ocaml_affine_expression(ppl_le));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001496
    @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Tree_Node_true_child(value caml_node) {
  CAMLparam1(caml_node);
  PPL_OCAML_TRY {
    const PIP_Tree_Node* ppl_node = p_PIP_Tree_Node_val(caml_node);
    const PIP_Tree_Node* child = ppl_PIP_Tree_Node_get_child(ppl_node, true);
    CAMLreturn(unregistered_value_p_PIP_Tree_Node(child, Field(caml_node, 1),
                                                Field(caml_node, 2)));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001496
    @satisfies PPL-SPEC-001497
    @satisfies PPL-SPEC-001692
    @satisfies PPL-SPEC-001693 */
CAMLprim value
ppl_PIP_Tree_Node_false_child(value caml_node) {
  CAMLparam1(caml_node);
  PPL_OCAML_TRY {
    const PIP_Tree_Node* ppl_node = p_PIP_Tree_Node_val(caml_node);
    const PIP_Tree_Node* child = ppl_PIP_Tree_Node_get_child(ppl_node, false);
    CAMLreturn(unregistered_value_p_PIP_Tree_Node(child, Field(caml_node, 1),
                                                Field(caml_node, 2)));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001578 */
CAMLprim value
ppl_version_major(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    CAMLreturn(Val_long(version_major()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001578 */
CAMLprim value
ppl_version_minor(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    CAMLreturn(Val_long(version_minor()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001578 */
CAMLprim value
ppl_version_revision(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    CAMLreturn(Val_long(version_revision()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001578 */
CAMLprim value
ppl_version_beta(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    CAMLreturn(Val_long(version_beta()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001578 */
CAMLprim value
ppl_version(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    CAMLreturn(caml_copy_string(version()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001578 */
CAMLprim value
ppl_banner(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    CAMLreturn(caml_copy_string(banner()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001577 */
CAMLprim value
ppl_io_wrap_string(value src,
                   value indent_depth,
                   value preferred_first_line_length,
                   value preferred_line_length) {
  CAMLparam4(src, indent_depth, preferred_first_line_length,
             preferred_line_length);
  PPL_OCAML_TRY {
    unsigned cpp_indent_depth
      = value_to_unsigned<unsigned>(indent_depth);
    unsigned cpp_preferred_first_line_length
      = value_to_unsigned<unsigned>(preferred_first_line_length);
    unsigned cpp_preferred_line_length
      = value_to_unsigned<unsigned>(preferred_line_length);
    using IO_Operators::wrap_string;
    CAMLreturn(caml_copy_string(wrap_string(String_val(src),
                                            cpp_indent_depth,
                                            cpp_preferred_first_line_length,
                                            cpp_preferred_line_length
                                            ).c_str()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-000041 */
CAMLprim value
ppl_Coefficient_bits(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    CAMLreturn(Val_long(PPL_COEFFICIENT_BITS));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-000041 */
CAMLprim value
ppl_Coefficient_is_bounded(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    CAMLreturn(std::numeric_limits<Coefficient>::is_bounded
               ? Val_true : Val_false);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-000041 */
CAMLprim value
ppl_Coefficient_min(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    if (std::numeric_limits<Coefficient>::is_bounded) {
      const Coefficient& min = std::numeric_limits<Coefficient>::min();
      CAMLreturn(build_ocaml_coefficient(min));
    }
    else
      CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-000041 */
CAMLprim value
ppl_Coefficient_max(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    if (std::numeric_limits<Coefficient>::is_bounded) {
      const Coefficient& max = std::numeric_limits<Coefficient>::max();
      CAMLreturn(build_ocaml_coefficient(max));
    }
    else
      CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001644 */
CAMLprim value
ppl_max_space_dimension(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    dimension_type d = max_space_dimension();
    CAMLreturn(ppl_dimension_to_value(d));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-000071 */
CAMLprim value
ppl_Linear_Expression_is_zero(value ocaml_le) {
  CAMLparam1(ocaml_le);
  PPL_OCAML_TRY {
    CAMLreturn(build_ppl_Linear_Expression(ocaml_le).is_zero()
               ? Val_true : Val_false);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-000071 */
CAMLprim value
ppl_Linear_Expression_all_homogeneous_terms_are_zero(value ocaml_le) {
  CAMLparam1(ocaml_le);
  PPL_OCAML_TRY {
    CAMLreturn(build_ppl_Linear_Expression(ocaml_le).
      all_homogeneous_terms_are_zero()
               ? Val_true : Val_false);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-000034 */
CAMLprim value
ppl_set_rounding_for_PPL(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    set_rounding_for_PPL();
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-000034 */
CAMLprim value
ppl_restore_pre_PPL_rounding(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    restore_pre_PPL_rounding();
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-000503 */
CAMLprim value
ppl_irrational_precision(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    CAMLreturn(Val_long(irrational_precision()));
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-000503 */
CAMLprim value
ppl_set_irrational_precision(value p) {
  CAMLparam1(p);
  PPL_OCAML_TRY {
    unsigned cxx_p = value_to_unsigned<unsigned>(p);
    set_irrational_precision(cxx_p);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001694 */
CAMLprim value
ppl_set_timeout(value time) {
  CAMLparam1(time);
  PPL_OCAML_TRY {
    // In case a timeout was already set.
    reset_timeout();
    unsigned cpp_time = value_to_unsigned<unsigned>(time);
    using Parma_Polyhedra_Library::Watchdog;
    p_timeout_object = new Watchdog(cpp_time, abandon_expensive_computations, timeout_flag);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001694 */
CAMLprim value
ppl_reset_timeout(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    reset_timeout();
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001694 */
CAMLprim value
ppl_set_deterministic_timeout(value unscaled_weight, value scale) {
  CAMLparam2(unscaled_weight, scale);
  PPL_OCAML_TRY {
    // In case a timeout was already set.
    reset_deterministic_timeout();
    unsigned long cpp_unscaled_weight
      = value_to_unsigned<unsigned long>(unscaled_weight);
    unsigned cpp_scale = value_to_unsigned<unsigned>(scale);
    typedef Parma_Polyhedra_Library::Weightwatch_Traits Traits;
    p_deterministic_timeout_object
      = new Weightwatch(Traits::compute_delta(cpp_unscaled_weight, cpp_scale),
                        abandon_expensive_computations, deterministic_timeout_flag);
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

extern "C"
/*! @satisfies PPL-SPEC-001694 */
CAMLprim value
ppl_reset_deterministic_timeout(value unit) {
  CAMLparam1(unit);
  PPL_OCAML_TRY {
    reset_deterministic_timeout();
    CAMLreturn(Val_unit);
  }
  PPL_OCAML_CATCH
}

/*! @satisfies PPL-SPEC-001669 */
extern "C" CAMLprim value
ppl_is_mixed_integer_satisfiable(value dimension, value constraints,
                                value integers) {
  CAMLparam3(dimension, constraints, integers);
  PPL_OCAML_TRY {
    const dimension_type dim = value_to_ppl_dimension(dimension);
    const bool result = Interfaces::mixed_integer_satisfiable_for_interfaces(
      dim, build_ppl_Constraint_System(constraints), build_ppl_Variables_Set(integers));
    CAMLreturn(Val_bool(result));
  }
  PPL_OCAML_CATCH
}
