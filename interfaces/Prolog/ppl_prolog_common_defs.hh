/* Common part of the Prolog interfaces: declarations.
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

#ifndef PPL_ppl_prolog_common_defs_hh
#define PPL_ppl_prolog_common_defs_hh 1

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl.hh"
#include "interfaced_polyhedra.hh"
#include "ppl_prolog_sysdep.hh"
#include "interfaced_boxes.hh"
#include "ppl_prolog_domain_handles.hh"
#include <initializer_list>
#include <cstring>
#include <type_traits>
#include <utility>
#if defined(PPL_THREAD_SAFE) && PPL_THREAD_SAFE
#include <mutex>
#endif
#include <vector>
#include <exception>
#include <stdexcept>
#include <iostream>

namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace Prolog {

/*! @satisfies PPL-SPEC-001696 */
class internal_exception {
private:
  Prolog_term_ref t;
  const char* w;

public:
  /*! @satisfies PPL-SPEC-001696 */
  internal_exception(Prolog_term_ref term, const char* where)
    : t(term),
      w(where) {
  }

  /*! @satisfies PPL-SPEC-001696 */
  virtual ~internal_exception() {
  }

  /*! @satisfies PPL-SPEC-001696 */
  virtual Prolog_term_ref term() const {
    return t;
  }

  /*! @satisfies PPL-SPEC-001696 */
  virtual const char* where() const {
    return w;
  }
};

/*! @satisfies PPL-SPEC-001696 */
class Prolog_unsigned_out_of_range : public internal_exception {
private:
  unsigned long m;

public:
  /*! @satisfies PPL-SPEC-001696 */
  Prolog_unsigned_out_of_range(Prolog_term_ref term,
                               const char* where,
                               unsigned long max)
    : internal_exception(term, where),
      m(max) {
  }

  /*! @satisfies PPL-SPEC-001696 */
  unsigned long max() const {
    return m;
  }
};

/*! @satisfies PPL-SPEC-001696 */
class non_linear : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  non_linear(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_an_integer : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_an_integer(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_unsigned_integer : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_unsigned_integer(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_a_boolean : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_a_boolean(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_a_variable : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_a_variable(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_an_optimization_mode : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_an_optimization_mode(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_a_bounded_integer_type_width : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_a_bounded_integer_type_width(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_a_bounded_integer_type_representation : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_a_bounded_integer_type_representation(Prolog_term_ref term,
                                            const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_a_bounded_integer_type_overflow : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_a_bounded_integer_type_overflow(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_a_complexity_class : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_a_complexity_class(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_a_control_parameter_name : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_a_control_parameter_name(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_a_control_parameter_value : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_a_control_parameter_value(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_a_pip_problem_control_parameter_name : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_a_pip_problem_control_parameter_name(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_a_pip_problem_control_parameter_value : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_a_pip_problem_control_parameter_value(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_universe_or_empty : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_universe_or_empty(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_a_relation : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_a_relation(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class not_a_nil_terminated_list : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  not_a_nil_terminated_list(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class PPL_integer_out_of_range {
private:
  Parma_Polyhedra_Library::Coefficient n;

public:
  /*! @satisfies PPL-SPEC-001696 */
  PPL_integer_out_of_range(const Parma_Polyhedra_Library::Coefficient& value)
    : n(value) {
  }

  /*! @satisfies PPL-SPEC-001696 */
  const Parma_Polyhedra_Library::Coefficient value() const {
    return n;
  }
};

/*! @satisfies PPL-SPEC-001696 */
class ppl_handle_mismatch : public internal_exception {
public:
  /*! @satisfies PPL-SPEC-001696 */
  ppl_handle_mismatch(Prolog_term_ref term, const char* where)
    : internal_exception(term, where) {
  }
};

/*! @satisfies PPL-SPEC-001696 */
class unknown_interface_error {
private:
  const char* w;

public:
  /*! @satisfies PPL-SPEC-001696 */
  unknown_interface_error(const char* s)
    : w(s) {
  }

  /*! @satisfies PPL-SPEC-001696 */
  const char* where() const {
    return w;
  }
};

// For variables.
extern Prolog_atom a_dollar_VAR;

// For linear expressions.
extern Prolog_atom a_plus;
extern Prolog_atom a_minus;
extern Prolog_atom a_asterisk;

// To represent rational numbers as fractions.
extern Prolog_atom a_slash;

// For constraints.
extern Prolog_atom a_less_than;
extern Prolog_atom a_equal_less_than;
extern Prolog_atom a_equal;
extern Prolog_atom a_greater_than_equal;
extern Prolog_atom a_greater_than;

// For congruences.
extern Prolog_atom a_is_congruent_to;
extern Prolog_atom a_modulo;

// For generators.
extern Prolog_atom a_line;
extern Prolog_atom a_ray;
extern Prolog_atom a_point;
extern Prolog_atom a_closure_point;

// For grid_generators.
extern Prolog_atom a_grid_line;
extern Prolog_atom a_parameter;
extern Prolog_atom a_grid_point;

// For the relation between a polyhedron and a constraint.
extern Prolog_atom a_is_disjoint;
extern Prolog_atom a_strictly_intersects;
extern Prolog_atom a_is_included;
extern Prolog_atom a_saturates;

// For the relation between a polyhedron and a generator.
extern Prolog_atom a_subsumes;

// Denotes a closed interval boundary.
extern Prolog_atom a_c;

// Denotes the empty set such as the empty interval or polyhedron.
extern Prolog_atom a_empty;

// Denotes an open interval boundary.
extern Prolog_atom a_o;

// Denotes the constructor that turns two boundaries into a proper interval.
extern Prolog_atom a_i;

// Denote the -infinity and +infinity interval boundaries.
extern Prolog_atom a_minf;
extern Prolog_atom a_pinf;

// Denote complexity classes.
extern Prolog_atom a_polynomial;
extern Prolog_atom a_simplex;
extern Prolog_atom a_any;

// Denote possible widths of bounded integer types.
extern Prolog_atom a_bits_8;
extern Prolog_atom a_bits_16;
extern Prolog_atom a_bits_32;
extern Prolog_atom a_bits_64;
extern Prolog_atom a_bits_128;

// Denote possible representations of bounded integer types.
extern Prolog_atom a_unsigned;
extern Prolog_atom a_signed_2_complement;

// Denote possible overflow behavior of bounded integer types.
extern Prolog_atom a_overflow_wraps;
extern Prolog_atom a_overflow_undefined;
extern Prolog_atom a_overflow_impossible;

// Boolean constants.
extern Prolog_atom a_true;
extern Prolog_atom a_false;


/*! @satisfies PPL-SPEC-001700 */
struct Prolog_Interface_Atom {
  Prolog_atom* p_atom;
  const char* name;
};

extern const Prolog_Interface_Atom prolog_interface_atoms[];

void
handle_exception(const Prolog_unsigned_out_of_range& e);

void
handle_exception(const not_unsigned_integer& e);

void
handle_exception(const not_a_boolean& e);

void
handle_exception(const non_linear& e);

void
handle_exception(const not_a_variable& e);

void
handle_exception(const not_an_integer& e);

void
handle_exception(const ppl_handle_mismatch& e);

void
handle_exception(const not_an_optimization_mode& e);

void
handle_exception(const not_a_complexity_class& e);

void
handle_exception(const not_a_bounded_integer_type_width& e);

void
handle_exception(const not_a_bounded_integer_type_representation& e);

void
handle_exception(const not_a_bounded_integer_type_overflow& e);

void
handle_exception(const not_a_control_parameter_name& e);

void
handle_exception(const not_a_control_parameter_value& e);

void
handle_exception(const not_a_pip_problem_control_parameter_name& e);

void
handle_exception(const not_a_pip_problem_control_parameter_value& e);

void
handle_exception(const not_universe_or_empty& e);

void
handle_exception(const not_a_relation& e);

void
handle_exception(const not_a_nil_terminated_list& e);

void
handle_exception(const PPL_integer_out_of_range& e);

void
handle_exception(const unknown_interface_error& e);

void
handle_exception(const std::overflow_error& e);

void
handle_exception(const std::domain_error& e);

void
handle_exception(const std::length_error& e);

void
handle_exception(const std::invalid_argument& e);

void
handle_exception(const std::logic_error& e);

void
handle_exception(const std::bad_alloc&);

void
handle_exception(const std::exception& e);

void
handle_exception();

/*! @satisfies PPL-SPEC-001696 */
class timeout_exception
  : public Parma_Polyhedra_Library::Throwable {
public:
  /*! @satisfies PPL-SPEC-001696 */
  void throw_me() const {
    throw *this;
  }
  /*! @satisfies PPL-SPEC-001696 */
  int priority() const {
    return 0;
  }
};

void
handle_exception(const timeout_exception&);

/*! @satisfies PPL-SPEC-001696 */
class deterministic_timeout_exception
  : public Parma_Polyhedra_Library::Throwable {
public:
  /*! @satisfies PPL-SPEC-001696 */
  void throw_me() const {
    throw *this;
  }
  /*! @satisfies PPL-SPEC-001696 */
  int priority() const {
    return 0;
  }
};

void
handle_exception(const deterministic_timeout_exception&);

/** @satisfies PPL-SPEC-001696 Contains native failures and raises Prolog errors. */
#define CATCH_ALL \
  catch (const Prolog_unsigned_out_of_range& e) { \
    handle_exception(e); \
  } \
  catch (const not_unsigned_integer& e) { \
    handle_exception(e); \
  } \
  catch (const not_a_boolean& e) { \
    handle_exception(e); \
  } \
  catch (const non_linear& e) { \
    handle_exception(e); \
  } \
  catch (const not_a_variable& e) { \
    handle_exception(e); \
  } \
  catch (const not_an_integer& e) { \
    handle_exception(e); \
  } \
  catch (const ppl_handle_mismatch& e) { \
    handle_exception(e); \
  } \
  catch (const not_an_optimization_mode& e) {   \
    handle_exception(e); \
  } \
  catch (const not_a_complexity_class& e) { \
    handle_exception(e); \
  } \
  catch (const not_a_bounded_integer_type_width& e) { \
    handle_exception(e); \
  } \
  catch (const not_a_bounded_integer_type_representation& e) { \
    handle_exception(e); \
  } \
  catch (const not_a_bounded_integer_type_overflow& e) { \
    handle_exception(e); \
  } \
  catch (const not_a_control_parameter_name& e) { \
    handle_exception(e); \
  } \
  catch (const not_a_control_parameter_value& e) { \
    handle_exception(e); \
  } \
  catch (const not_a_pip_problem_control_parameter_name& e) { \
    handle_exception(e); \
  } \
  catch (const not_a_pip_problem_control_parameter_value& e) { \
    handle_exception(e); \
  } \
  catch (const not_universe_or_empty& e) { \
    handle_exception(e); \
  } \
  catch (const not_a_relation& e) { \
    handle_exception(e); \
  } \
  catch (const not_a_nil_terminated_list& e) { \
    handle_exception(e); \
  } \
  catch (const PPL_integer_out_of_range& e) { \
    handle_exception(e); \
  } \
  catch (const unknown_interface_error& e) { \
    handle_exception(e); \
  } \
  catch (const timeout_exception& e) { \
    handle_exception(e); \
  } \
  catch (const deterministic_timeout_exception& e) { \
    handle_exception(e); \
  } \
  catch(const std::overflow_error& e) { \
    handle_exception(e); \
  } \
  catch(const std::domain_error& e) { \
    handle_exception(e); \
  } \
  catch(const std::length_error& e) { \
    handle_exception(e); \
  } \
  catch(const std::invalid_argument& e) { \
    handle_exception(e); \
  } \
  catch (const std::logic_error& e) { \
    handle_exception(e); \
  } \
  catch (const std::bad_alloc& e) { \
    handle_exception(e); \
  } \
  catch (const std::exception& e) { \
    handle_exception(e); \
  } \
  catch (...) { \
    handle_exception(); \
  } \
  return PROLOG_FAILURE


Prolog_term_ref
variable_term(dimension_type varid);

/*! @satisfies PPL-SPEC-001696 */
template <typename U>
U
term_to_unsigned(Prolog_term_ref t, const char* where) {
  using namespace Parma_Polyhedra_Library;
  using namespace Parma_Polyhedra_Library::Interfaces::Prolog;
  if (!Prolog_is_integer(t))
    throw not_unsigned_integer(t, where);

  U d = 0;
  long l;
  if (Prolog_get_long(t, &l))
    if (l < 0)
      throw not_unsigned_integer(t, where);
    else if (static_cast<unsigned long>(l) > std::numeric_limits<U>::max())
      throw Prolog_unsigned_out_of_range(t, where,
                                         std::numeric_limits<U>::max());
    else
      d = l;
  else {
    PPL_DIRTY_TEMP_COEFFICIENT(v);
    Prolog_get_Coefficient(t, v);
    if (v < 0)
      throw not_unsigned_integer(t, where);
    Result r = assign_r(d, raw_value(v), ROUND_IGNORE);
    if (result_overflow(r))
      throw Prolog_unsigned_out_of_range(t, where,
                                         std::numeric_limits<U>::max());
  }
  return d;
}

Prolog_atom
term_to_boolean(Prolog_term_ref t, const char* where);

Prolog_atom
term_to_universe_or_empty(Prolog_term_ref t, const char* where);

Prolog_term_ref
interval_term(const Parma_Polyhedra_Library::Rational_Box::interval_type& i);

Prolog_atom
term_to_complexity_class(Prolog_term_ref t, const char* where);

Prolog_atom
term_to_bounded_integer_type_width(Prolog_term_ref t, const char* where);

Prolog_atom
term_to_bounded_integer_type_representation(Prolog_term_ref t,
                                            const char* where);

Prolog_atom
term_to_bounded_integer_type_overflow(Prolog_term_ref t, const char* where);

//! The interface lock protects decoding through native use, including release.
//! @satisfies PPL-SPEC-001697
//! @satisfies PPL-SPEC-001698
class Prolog_Interface_Lock {
public:
  explicit Prolog_Interface_Lock(bool require_initialized = true);
private:
#if defined(PPL_THREAD_SAFE) && PPL_THREAD_SAFE
  std::unique_lock<std::mutex> lock_;
#endif
};
extern Domain_Handle_Registry domain_registry;
/*! @satisfies PPL-SPEC-001697
    @satisfies PPL-SPEC-001698 */
using Domain_Reference = Domain_Handle_Registry::Reference;
Domain_Reference prolog_domain_reference(Prolog_term_ref, const char*);
Domain_Handle_Registry::Id prolog_iterator_id(Prolog_term_ref, const char*);
Prolog_term_ref prolog_domain_term(Domain_Reference);
Prolog_term_ref prolog_iterator_term(Domain_Handle_Registry::Id);
void prepare_prolog_domains(unsigned writable, bool stable,
                            std::initializer_list<Prolog_term_ref>, const char*);
void erase_prolog_domain(Prolog_term_ref, const char*);
void require_prolog_iterator_owner(Prolog_term_ref, Prolog_term_ref, const char*);

/*! @satisfies PPL-SPEC-001697
    @satisfies PPL-SPEC-001698 */
template <typename T>
using Prolog_Domain_Type = std::conditional_t<
  std::is_base_of_v<Polyhedron, std::remove_const_t<T>>, Polyhedron,
  std::remove_const_t<T>>;
template <typename T> inline constexpr bool prolog_is_powerset = false;
template <typename T>
inline constexpr bool prolog_is_powerset<Pointset_Powerset<T>> = true;

/*! @satisfies PPL-SPEC-001697
    @satisfies PPL-SPEC-001698 */
template <typename T> T* term_to_domain(Prolog_term_ref term, const char* where) {
  using D = Prolog_Domain_Type<T>;
  D* p = domain_registry.get<D>(prolog_domain_reference(term, where));
  if constexpr (std::is_same_v<std::remove_const_t<T>, C_Polyhedron>) {
    if (!Interfaces::is_necessarily_closed_for_interfaces(*p))
      throw std::invalid_argument("Expected a closed polyhedron handle.");
  }
  else if constexpr (std::is_same_v<std::remove_const_t<T>, NNC_Polyhedron>) {
    if (Interfaces::is_necessarily_closed_for_interfaces(*p))
      throw std::invalid_argument("Expected an NNC polyhedron handle.");
  }
  return static_cast<T*>(p);
}

//! Roll back new objects if any output unification fails or raises.
//! @satisfies PPL-SPEC-001697
//! @satisfies PPL-SPEC-001698
template <typename T> class Prolog_Domain_Result {
  static_assert(!std::is_same_v<T, Polyhedron>,
                "Retain the concrete polyhedron ownership type.");
  using D = Prolog_Domain_Type<T>;
  Domain_Handle_Registry::Id id_;
  bool keep_ = false;
public:
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  explicit Prolog_Domain_Result(std::unique_ptr<T> pointer)
    : id_(domain_registry.insert_as<D>(std::move(pointer),
                                        prolog_is_powerset<D>)) { }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  Prolog_Domain_Result(const Prolog_Domain_Result&) = delete;
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  Prolog_Domain_Result& operator=(const Prolog_Domain_Result&) = delete;
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  ~Prolog_Domain_Result() { if (!keep_) domain_registry.discard(id_); }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  Prolog_term_ref term() const { return prolog_domain_term({id_}); }
  /*! @satisfies PPL-SPEC-001697
      @satisfies PPL-SPEC-001698 */
  void commit() { keep_ = true; }
};
/*! @satisfies PPL-SPEC-001697
    @satisfies PPL-SPEC-001698 */
template <typename T>
bool unify_new_prolog_domain(Prolog_term_ref term, std::unique_ptr<T> pointer) {
  Prolog_Domain_Result<T> result(std::move(pointer));
  if (!Prolog_unify(term, result.term())) return false;
  result.commit();
  return true;
}
/*! @satisfies PPL-SPEC-001697
    @satisfies PPL-SPEC-001698 */
template <typename T> bool unify_new_prolog_domain(Prolog_term_ref term, T* p) {
  return unify_new_prolog_domain(term, std::unique_ptr<T>(p));
}
//! Keep concrete output types through allocation, registration and rollback.
//! @param out_first Output term receiving the first registered domain handle.
//! @param out_second Output term receiving the second registered domain handle.
//! @param values Native results consumed by swapping them into owned storage.
//! @return True if both handles unify; otherwise roll back their registrations.
//! @satisfies PPL-SPEC-001697
//! @satisfies PPL-SPEC-001698
template <typename First, typename Second>
bool unify_new_prolog_domain_pair(Prolog_term_ref out_first,
                                  Prolog_term_ref out_second,
                                  std::pair<First, Second>& values) {
  auto x = std::make_unique<First>(0, EMPTY);
  auto y = std::make_unique<Second>(0, EMPTY);
  // Use the native swaps also for C/NNC derived polyhedra.
  Parma_Polyhedra_Library::swap(*x, values.first);
  Parma_Polyhedra_Library::swap(*y, values.second);
  Prolog_Domain_Result<First> first(std::move(x));
  Prolog_Domain_Result<Second> second(std::move(y));
  if (!Prolog_unify(out_first, first.term())
      || !Prolog_unify(out_second, second.term())) return false;
  first.commit(); second.commit();
  return true;
}
/*! @satisfies PPL-SPEC-001697
    @satisfies PPL-SPEC-001698 */
template <typename T> T* term_to_iterator(Prolog_term_ref term, const char* where) {
  return domain_registry.get_iterator<T>(prolog_iterator_id(term, where));
}
/*! @satisfies PPL-SPEC-001697
    @satisfies PPL-SPEC-001698 */
template <typename Set>
Set* prolog_iterator_owner(Prolog_term_ref term, const char* where) {
  using It = typename Set::iterator;
  auto& it = domain_registry.iterator(prolog_iterator_id(term, where),
                                      Domain_Handle_Registry::type<It>());
  return domain_registry.get<Set>({it.owner});
}
/*! @satisfies PPL-SPEC-001697
    @satisfies PPL-SPEC-001698 */
template <typename It>
bool unify_new_prolog_iterator(Prolog_term_ref out, Domain_Handle_Registry::Id owner,
                               std::unique_ptr<It> pointer) {
  auto id = domain_registry.insert_iterator(owner, std::move(pointer));
  try {
    if (Prolog_unify(out, prolog_iterator_term(id))) return true;
  }
  catch (...) { domain_registry.discard_iterator(id); throw; }
  domain_registry.discard_iterator(id);
  return false;
}
/*! @satisfies PPL-SPEC-001697
    @satisfies PPL-SPEC-001698 */
template <typename T>
bool unify_prolog_disjunct(Prolog_term_ref out, Domain_Handle_Registry::Id owner,
                           const T* pointer) {
  using D = Prolog_Domain_Type<T>;
  D* native = const_cast<D*>(static_cast<const D*>(pointer));
  return Prolog_unify(out, prolog_domain_term(domain_registry.publish(owner, native)));
}

enum Boundary_Kind {
  LOWER_BOUNDARY,
  UPPER_BOUNDARY
};

bool
term_to_boundary(Prolog_term_ref t_b, Boundary_Kind kind,
                 bool& finite, bool& closed,
                 Parma_Polyhedra_Library::Coefficient& n, Parma_Polyhedra_Library::Coefficient& d);

Parma_Polyhedra_Library::Relation_Symbol
term_to_relation_symbol(Prolog_term_ref t_r, const char* where);

Parma_Polyhedra_Library::Coefficient
integer_term_to_Coefficient(Prolog_term_ref t);

Prolog_term_ref
Coefficient_to_integer_term(const Parma_Polyhedra_Library::Coefficient& n);

bool
unify_long(Prolog_term_ref t, long l);

bool
unify_ulong(Prolog_term_ref t, unsigned long l);

/** @satisfies PPL-SPEC-001695 Preserves the common mathematical term meaning. */
Parma_Polyhedra_Library::Linear_Expression
build_linear_expression(Prolog_term_ref t, const char* where);

/** @satisfies PPL-SPEC-001695 Preserves the common mathematical term meaning. */
Parma_Polyhedra_Library::Constraint
build_constraint(Prolog_term_ref t, const char* where);

/** @satisfies PPL-SPEC-001695 Preserves the common mathematical term meaning. */
Parma_Polyhedra_Library::Congruence
build_congruence(Prolog_term_ref t, const char* where);

/** @satisfies PPL-SPEC-001695 Preserves the common mathematical term meaning. */
Parma_Polyhedra_Library::Generator
build_generator(Prolog_term_ref t, const char* where);

/** @satisfies PPL-SPEC-001695 Preserves the common mathematical term meaning. */
Parma_Polyhedra_Library::Grid_Generator
build_grid_generator(Prolog_term_ref t, const char* where);

/** @satisfies PPL-SPEC-001695 Preserves the common mathematical term meaning. */
Prolog_term_ref
get_linear_expression(const Parma_Polyhedra_Library::Linear_Expression& le);

/** @satisfies PPL-SPEC-001695 Preserves the common mathematical term meaning. */
Prolog_term_ref
constraint_term(const Parma_Polyhedra_Library::Constraint& c);

/** @satisfies PPL-SPEC-001695 Preserves the common mathematical term meaning. */
Prolog_term_ref
congruence_term(const Parma_Polyhedra_Library::Congruence& cg);

/** @satisfies PPL-SPEC-001695 Preserves the common mathematical term meaning. */
Prolog_term_ref
generator_term(const Parma_Polyhedra_Library::Generator& g);

/** @satisfies PPL-SPEC-001695 Preserves the common mathematical term meaning. */
Prolog_term_ref
grid_generator_term(const Parma_Polyhedra_Library::Grid_Generator& g);

Parma_Polyhedra_Library::Variable
term_to_Variable(Prolog_term_ref t, const char* where);

Parma_Polyhedra_Library::Coefficient
term_to_Coefficient(Prolog_term_ref t, const char* where);

Prolog_atom
term_to_optimization_mode(Prolog_term_ref t, const char* where);

Prolog_atom
term_to_control_parameter_name(Prolog_term_ref t, const char* where);

Prolog_atom
term_to_control_parameter_value(Prolog_term_ref t, const char* where);

Prolog_atom
term_to_pip_problem_control_parameter_name(Prolog_term_ref t, const char* where);

Prolog_atom
term_to_pip_problem_control_parameter_value(Prolog_term_ref t, const char* where);

void
check_nil_terminating(Prolog_term_ref t, const char* where);

} // namespace Prolog

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library

extern "C" Prolog_foreign_return_type
ppl_version_major(Prolog_term_ref t_v);

extern "C" Prolog_foreign_return_type
ppl_version_minor(Prolog_term_ref t_v);

extern "C" Prolog_foreign_return_type
ppl_version_revision(Prolog_term_ref t_v);

extern "C" Prolog_foreign_return_type
ppl_version_beta(Prolog_term_ref t_v);

extern "C" Prolog_foreign_return_type
ppl_version(Prolog_term_ref t_v);

extern "C" Prolog_foreign_return_type
ppl_banner(Prolog_term_ref t_b);

extern "C" Prolog_foreign_return_type
ppl_max_space_dimension(Prolog_term_ref t_msd);

extern "C" Prolog_foreign_return_type
ppl_initialize();

extern "C" Prolog_foreign_return_type
ppl_finalize();

extern "C" Prolog_foreign_return_type
ppl_set_rounding_for_PPL();

extern "C" Prolog_foreign_return_type
ppl_restore_pre_PPL_rounding();

extern "C" Prolog_foreign_return_type
ppl_irrational_precision(Prolog_term_ref t_p);

extern "C" Prolog_foreign_return_type
ppl_set_irrational_precision(Prolog_term_ref t_p);

extern "C" Prolog_foreign_return_type
ppl_set_timeout_exception_atom(Prolog_term_ref t_tea);

extern "C" Prolog_foreign_return_type
ppl_timeout_exception_atom(Prolog_term_ref t);

extern "C" Prolog_foreign_return_type
ppl_set_timeout(Prolog_term_ref t_csecs);

extern "C" Prolog_foreign_return_type
ppl_reset_timeout();

extern "C" Prolog_foreign_return_type
ppl_set_deterministic_timeout(Prolog_term_ref t_unscaled_weight,
                              Prolog_term_ref t_scale);

extern "C" Prolog_foreign_return_type
ppl_reset_deterministic_timeout();

extern "C" Prolog_foreign_return_type
ppl_Coefficient_bits(Prolog_term_ref t_bits);

extern "C" Prolog_foreign_return_type
ppl_Coefficient_is_bounded();

extern "C" Prolog_foreign_return_type
ppl_Coefficient_min(Prolog_term_ref t_min);

extern "C" Prolog_foreign_return_type
ppl_Coefficient_max(Prolog_term_ref t_max);

extern "C" Prolog_foreign_return_type
ppl_new_MIP_Problem_from_space_dimension
(Prolog_term_ref t_nd, Prolog_term_ref t_mip);

extern "C" Prolog_foreign_return_type
ppl_new_MIP_Problem(Prolog_term_ref t_nd,
                    Prolog_term_ref t_clist,
                    Prolog_term_ref t_le_expr,
                    Prolog_term_ref t_opt,
                    Prolog_term_ref t_mip);

extern "C" Prolog_foreign_return_type
ppl_new_MIP_Problem_from_MIP_Problem(Prolog_term_ref t_mip_source,
                                     Prolog_term_ref t_mip);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_swap(Prolog_term_ref t_lhs, Prolog_term_ref t_rhs);

extern "C" Prolog_foreign_return_type
ppl_delete_MIP_Problem(Prolog_term_ref t_mip);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_space_dimension(Prolog_term_ref t_mip, Prolog_term_ref t_sd);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_integer_space_dimensions(Prolog_term_ref t_mip,
                                         Prolog_term_ref t_vlist);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_constraints(Prolog_term_ref t_mip,
                            Prolog_term_ref t_clist);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_objective_function(Prolog_term_ref t_mip,
                                   Prolog_term_ref t_le_expr);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_optimization_mode(Prolog_term_ref t_mip,
                                  Prolog_term_ref t_opt);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_get_control_parameter(Prolog_term_ref t_mip,
                                      Prolog_term_ref t_cp_name,
                                      Prolog_term_ref t_cp_value);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_clear(Prolog_term_ref t_mip);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_add_space_dimensions_and_embed
(Prolog_term_ref t_mip, Prolog_term_ref t_nnd);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_add_to_integer_space_dimensions(Prolog_term_ref t_mip,
                                                Prolog_term_ref t_vlist);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_add_constraint(Prolog_term_ref t_mip, Prolog_term_ref t_c);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_add_constraints(Prolog_term_ref t_mip,
                                Prolog_term_ref t_clist);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_set_objective_function(Prolog_term_ref t_mip,
                                       Prolog_term_ref t_le_expr);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_set_optimization_mode(Prolog_term_ref t_mip,
                                      Prolog_term_ref t_opt);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_set_control_parameter(Prolog_term_ref t_mip,
                                      Prolog_term_ref t_cp_value);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_is_satisfiable(Prolog_term_ref t_mip);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_solve(Prolog_term_ref t_mip, Prolog_term_ref t_status);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_feasible_point(Prolog_term_ref t_mip,
                               Prolog_term_ref t_g);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_optimizing_point(Prolog_term_ref t_mip,
                                 Prolog_term_ref t_g);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_optimal_value(Prolog_term_ref t_mip,
                              Prolog_term_ref t_n,
                              Prolog_term_ref t_d);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_evaluate_objective_function(Prolog_term_ref t_mip,
                                            Prolog_term_ref t_g,
                                            Prolog_term_ref t_n,
                                            Prolog_term_ref t_d);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_OK(Prolog_term_ref t_mip);

extern "C" Prolog_foreign_return_type
ppl_MIP_Problem_ascii_dump(Prolog_term_ref t_mip);


extern "C" Prolog_foreign_return_type
ppl_new_PIP_Problem_from_space_dimension(Prolog_term_ref t_nd,
                                         Prolog_term_ref t_pip);

extern "C" Prolog_foreign_return_type
ppl_new_PIP_Problem_from_PIP_Problem(Prolog_term_ref t_pip_source,
                                     Prolog_term_ref t_pip);

extern "C" Prolog_foreign_return_type
ppl_new_PIP_Problem(Prolog_term_ref t_dim,
                    Prolog_term_ref t_cs,
                    Prolog_term_ref t_params,
                    Prolog_term_ref t_pip);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_swap(Prolog_term_ref t_lhs, Prolog_term_ref t_rhs);

extern "C" Prolog_foreign_return_type
ppl_delete_PIP_Problem(Prolog_term_ref t_pip);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_space_dimension(Prolog_term_ref t_pip, Prolog_term_ref t_sd);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_parameter_space_dimensions(Prolog_term_ref t_pip,
                                           Prolog_term_ref t_vlist);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_constraints(Prolog_term_ref t_pip, Prolog_term_ref t_cs);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_get_control_parameter(Prolog_term_ref t_pip,
                                      Prolog_term_ref t_cp_name,
                                      Prolog_term_ref t_cp_value);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_clear(Prolog_term_ref t_pip);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_add_space_dimensions_and_embed
(Prolog_term_ref t_pip,
 Prolog_term_ref t_num_vars,
 Prolog_term_ref t_num_params);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_add_to_parameter_space_dimensions(Prolog_term_ref t_pip,
                                                  Prolog_term_ref t_vlist);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_add_constraint(Prolog_term_ref t_pip, Prolog_term_ref t_c);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_add_constraints(Prolog_term_ref t_pip,
                                Prolog_term_ref t_clist);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_set_control_parameter(Prolog_term_ref t_pip,
                                      Prolog_term_ref t_cp_value);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_is_satisfiable(Prolog_term_ref t_pip);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_solve(Prolog_term_ref t_pip, Prolog_term_ref t_status);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_solution(Prolog_term_ref t_pip,
                         Prolog_term_ref t_pip_tree);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_optimizing_solution(Prolog_term_ref t_pip,
                                    Prolog_term_ref t_pip_tree);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_has_big_parameter_dimension(Prolog_term_ref t_pip,
                                            Prolog_term_ref t_d);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_set_big_parameter_dimension(Prolog_term_ref t_pip,
                                            Prolog_term_ref t_d);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_OK(Prolog_term_ref t_pip);

extern "C" Prolog_foreign_return_type
ppl_PIP_Problem_ascii_dump(Prolog_term_ref t_pip);

extern "C" Prolog_foreign_return_type
ppl_PIP_Tree_Node_constraints(Prolog_term_ref t_tree_node,
                              Prolog_term_ref t_clist);

extern "C" Prolog_foreign_return_type
ppl_PIP_Tree_Node_is_solution(Prolog_term_ref t_tree_node);

extern "C" Prolog_foreign_return_type
ppl_PIP_Tree_Node_is_decision(Prolog_term_ref t_tree_node);

extern "C" Prolog_foreign_return_type
ppl_PIP_Tree_Node_is_bottom(Prolog_term_ref t_tree_node);

extern "C" Prolog_foreign_return_type
ppl_PIP_Tree_Node_artificials(Prolog_term_ref t_tree_node,
                              Prolog_term_ref t_artlist);

extern "C" Prolog_foreign_return_type
ppl_PIP_Tree_Node_OK(Prolog_term_ref t_pip_tree);

extern "C" Prolog_foreign_return_type
ppl_PIP_Tree_Node_parametric_values(Prolog_term_ref t_pip_sol,
                                    Prolog_term_ref t_var,
                                    Prolog_term_ref t_pvalue_list);

extern "C" Prolog_foreign_return_type
ppl_PIP_Tree_Node_true_child(Prolog_term_ref t_pip_dec,
                             Prolog_term_ref t_pip_tree);

extern "C" Prolog_foreign_return_type
ppl_PIP_Tree_Node_false_child(Prolog_term_ref t_pip_dec,
                              Prolog_term_ref t_pip_tree);

using namespace Parma_Polyhedra_Library;
using namespace Parma_Polyhedra_Library::Interfaces::Prolog;


extern "C" Prolog_foreign_return_type
ppl_is_mixed_integer_satisfiable(Prolog_term_ref dimension,
                                Prolog_term_ref constraints,
                                Prolog_term_ref integers);

#endif // !defined(PPL_ppl_prolog_common_defs_hh)
