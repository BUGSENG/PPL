/* Helper classes for intervals.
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

#ifndef PPL_INTERVALS_DEFS_HH
#define PPL_INTERVALS_DEFS_HH 1

#include "Checked_Number_defs.hh"
#include "assertions.hh"
#include <cstdlib>
#include <type_traits>

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! The result of an operation on intervals.
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000681 Defines independent shape possibilities and definite operation-status flags. */
enum I_Result : int {
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! \hideinitializer Result may be empty.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_EMPTY = 1U,
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! \hideinitializer Result may have only one value.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_SINGLETON = 2U,
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief \hideinitializer
    Result may have more than one value, but it is not the domain universe.
  */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_SOME = 4U,
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! \hideinitializer Result may be the domain universe.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_UNIVERSE = 8U,
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! \hideinitializer Result is not empty.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_NOT_EMPTY
    = static_cast<unsigned int>(I_SINGLETON)
      | static_cast<unsigned int>(I_SOME)
      | static_cast<unsigned int>(I_UNIVERSE),
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! \hideinitializer Result may be empty or not empty.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_ANY = static_cast<unsigned int>(I_EMPTY) | static_cast<unsigned int>(I_NOT_EMPTY),
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! \hideinitializer Result may be empty or not empty.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_NOT_UNIVERSE
    = static_cast<unsigned int>(I_EMPTY)
      | static_cast<unsigned int>(I_SINGLETON)
      | static_cast<unsigned int>(I_SOME),
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! \hideinitializer Result is neither empty nor the domain universe.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_NOT_DEGENERATE = static_cast<unsigned int>(I_SINGLETON) | static_cast<unsigned int>(I_SOME),
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! \hideinitializer Result is definitely exact.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_EXACT = 16,
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! \hideinitializer Result is definitely inexact.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_INEXACT = 32,
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! \hideinitializer Operation has definitely changed the set.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_CHANGED = 64,
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! \hideinitializer Operation has left the set definitely unchanged.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_UNCHANGED = 128,
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! \hideinitializer Operation is undefined for some combination of values.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  I_SINGULARITIES = 256
};

/*!
  @satisfies PPL-SPEC-000681 Combines interval-result bit sets with the declared set operation. */
inline I_Result
operator|(I_Result a, I_Result b) {
  return static_cast<I_Result>(static_cast<unsigned>(a)
                               | static_cast<unsigned>(b));
}

/*!
  @satisfies PPL-SPEC-000681 Combines interval-result bit sets with the declared set operation. */
inline I_Result
operator&(I_Result a, I_Result b) {
  return static_cast<I_Result>(static_cast<unsigned>(a)
                               & static_cast<unsigned>(b));
}

/*!
  @satisfies PPL-SPEC-000681 Combines interval-result bit sets with the declared set operation. */
inline I_Result
operator-(I_Result a, I_Result b) {
    return static_cast<I_Result>(static_cast<unsigned>(a)
                                 & ~static_cast<unsigned>(b));
}

template <typename Criteria, typename T>
struct Use_By_Ref;

//! Borrows when Slow_Copy<T>::value is true, and owns a copy otherwise.
/*!
  @satisfies PPL-SPEC-000682 Selects cutoff ownership through the corresponding copy/reference criterion. */
struct Use_Slow_Copy {};

/*! @satisfies PPL-SPEC-000682 */
template <typename T>
struct Use_By_Ref<Use_Slow_Copy, T>
  : public std::bool_constant<Slow_Copy<T>::value> {};

//! Stores an owned snapshot of the cutoff value.
/*!
  @satisfies PPL-SPEC-000682 Selects cutoff ownership through the corresponding copy/reference criterion. */
struct By_Value {};

/*! @satisfies PPL-SPEC-000682 */
template <typename T>
struct Use_By_Ref<By_Value, T> : public std::false_type {};

//! Borrows the cutoff, which must remain alive throughout every constraint use.
/*!
  @satisfies PPL-SPEC-000682 Selects cutoff ownership through the corresponding copy/reference criterion. */
struct By_Ref {};

/*! @satisfies PPL-SPEC-000682 */
template <typename T>
struct Use_By_Ref<By_Ref, T> : public std::true_type {};

template <typename T, typename Criteria = Use_Slow_Copy, typename Enable = void>
class Val_Or_Ref;

/*!
  @satisfies PPL-SPEC-000682 Retains an owned value or borrowed identity, including implicit copies and assignments. */
template <typename T, typename Criteria>
  requires (!bool(Use_By_Ref<Criteria, T>::value))
class Val_Or_Ref<T, Criteria> {
  T value;
public:
  typedef T Arg_Type;
  typedef T Return_Type;
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  Val_Or_Ref()
    : value() {
  }
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  explicit Val_Or_Ref(Arg_Type v, bool = false)
    : value(v) {
  }
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  Val_Or_Ref& operator=(Arg_Type v) {
    value = v;
    return *this;
  }
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  void set(Arg_Type v, bool = false) {
    value = v;
  }
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  Return_Type get() const {
    return value;
  }
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  operator Return_Type() const {
    return get();
  }
};

/*!
  @satisfies PPL-SPEC-000682 Retains an owned value or borrowed identity, including implicit copies and assignments. */
template <typename T, typename Criteria>
  requires (bool(Use_By_Ref<Criteria, T>::value))
class Val_Or_Ref<T, Criteria> {
  const T* ptr;
public:
  typedef T& Arg_Type;
  typedef const T& Return_Type;
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  Val_Or_Ref()
    : ptr(nullptr) {
  }
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  explicit Val_Or_Ref(Arg_Type v)
    : ptr(&v) {
  }
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  Val_Or_Ref(const T& v, bool)
    : ptr(&v) {
  }
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  Val_Or_Ref& operator=(Arg_Type v) {
    ptr = &v;
    return *this;
  }
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  void set(Arg_Type v) {
    ptr = &v;
  }
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  void set(const T& v, bool) {
    ptr = &v;
  }
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  Return_Type get() const {
    return *ptr;
  }
  /*!
    @satisfies PPL-SPEC-000682 Preserves the selected holder ownership and value-access rules. */
  operator Return_Type() const {
    return get();
  }
};

/*!
  @satisfies PPL-SPEC-000684 Marks types accepted by interval-constraint dispatch. */
class I_Constraint_Base {
};

/*!
  @satisfies PPL-SPEC-000684 Supplies the common interval-constraint dispatch base. */
template <typename Derived>
class I_Constraint_Common : public I_Constraint_Base {
public:
  /*! \brief Converts a finite cutoff without changing its predicate on the target carrier.

    An upper inequality rounds upward and a lower one downward; a strictly
    rounded cutoff becomes strict. Inexact equality is false and inexact
    disequality true on representable target values. Empty and unconstrained
    relations do not access the cutoff or change to. Require finite
    representable directed conversions, distinct source/output storage, live
    borrowed cutoffs and the scalar conversion prerequisites. This is not
    equivalence over every intervening real value.

    @satisfies PPL-SPEC-000686
  */
  template <typename T>
  Result convert_real(T& to) const {
    const Derived& c = static_cast<const Derived&>(*this);
    Result r = c.rel();
    switch (r) {
    case V_EMPTY:
    case V_LGE:
      return r;
    case V_LE:
      r = assign_r(to, c.value(), (ROUND_UP | ROUND_STRICT_RELATION));
      r = result_relation_class(r);
      if (r == V_EQ) {
        return V_LE;
      }
      goto lt;
    case V_LT:
      r = assign_r(to, c.value(), ROUND_UP);
      r = result_relation_class(r);
    lt:
      switch (r) {
      case V_EMPTY:
      case V_LT_PLUS_INFINITY:
      case V_EQ_MINUS_INFINITY:
        return r;
      case V_LT:
      case V_LE:
      case V_EQ:
        return V_LT;
      default:
        break;
      }
      break;
    case V_GE:
      r = assign_r(to, c.value(), (ROUND_DOWN | ROUND_STRICT_RELATION));
      r = result_relation_class(r);
      if (r == V_EQ) {
        return V_GE;
      }
      goto gt;
    case V_GT:
      r = assign_r(to, c.value(), ROUND_DOWN);
      r = result_relation_class(r);
    gt:
      switch (r) {
      case V_EMPTY:
      case V_GT_MINUS_INFINITY:
      case V_EQ_PLUS_INFINITY:
        return r;
      case V_GT:
      case V_GE:
      case V_EQ:
        return V_GT;
      default:
        break;
      }
      break;
    case V_EQ:
      r = assign_r(to, c.value(), ROUND_CHECK);
      r = result_relation_class(r);
      // A strict conversion may establish V_LT or V_GT. These inexact
      // cutoffs use the same empty fallback as other non-V_EQ results.
      if (r == V_EQ) {
        return V_EQ;
      }
      return V_EMPTY;
    case V_NE:
      r = assign_r(to, c.value(), ROUND_CHECK);
      r = result_relation_class(r);
      if (r == V_EQ) {
        return V_NE;
      }
      return V_LGE;
    default:
      break;
    }
    PPL_UNREACHABLE;
  }
  /*! \brief Encloses the source real predicate with one or two converted predicates.

    Return the first relation and write the second relation to rel2. A
    nonequality uses only the second predicate and leaves to1 unchanged.
    Equality can require downward and upward cuts; an exact single cut makes
    the first relation unconstrained, so its payload is irrelevant. Require
    finite representable conversions and mutually distinct source and output
    storage.

    @satisfies PPL-SPEC-000687
  */
  template <typename T>
  Result convert_real(T& to1, Result& rel2, T& to2) const {
    const Derived& c = static_cast<const Derived&>(*this);
    Result rel1;
    if (c.rel() != V_EQ) {
      rel2 = convert_real(to2);
      return V_LGE;
    }
    rel2 = assign_r(to2, c.value(), ROUND_UP);
    rel2 = result_relation_class(rel2);
    switch (rel2) {
    case V_EMPTY:
    case V_EQ_MINUS_INFINITY:
    case V_EQ:
      return V_LGE;
    default:
      break;
    }
    rel1 = assign_r(to1, c.value(), ROUND_DOWN);
    rel1 = result_relation_class(rel1);
    switch (rel1) {
    case V_EQ:
      PPL_ASSERT(rel2 == V_LE);
      goto eq;
    case V_EQ_PLUS_INFINITY:
    case V_EMPTY:
      rel2 = rel1;
      return V_LGE;
    case V_GE:
      if ((rel2 == V_LE) && (to1 == to2)) {
      eq:
        rel2 = V_EQ;
        return V_LGE;
      }
      FALLTHROUGH;
      // Fall through.
    case V_GT:
    case V_GT_MINUS_INFINITY:
      return rel1;
    default:
      PPL_UNREACHABLE;
    }
    switch (rel2) {
    case V_LE:
    case V_LT:
    case V_LT_PLUS_INFINITY:
      return rel1;
    default:
      PPL_UNREACHABLE;
    }
  }
  /*! \brief Normalizes a finite constraint to an equivalent predicate on integers.

    Use floor for a closed upper cutoff and ceiling for a closed lower
    cutoff. Strict integral cutoffs additionally step by one toward admitted
    candidates. Nonintegral equality becomes false, and nonintegral
    disequality true. Require exact representability of rounded integral
    cuts and unit adjustments, as well as the storage and numerical
    prerequisites of convert_real().

    @satisfies PPL-SPEC-000688
  */
  template <typename T>
  Result convert_integer(T& to) const {
    Result rel = convert_real(to);
    switch (rel) {
    case V_LT:
      if (is_integer(to)) {
        rel = sub_assign_r(to, to, T(1), (ROUND_UP | ROUND_STRICT_RELATION));
        rel = result_relation_class(rel);
        return (rel == V_EQ) ? V_LE : rel;
      }
      FALLTHROUGH;
      // Fall through.
    case V_LE:
      rel = floor_assign_r(to, to, ROUND_UP);
      rel = result_relation_class(rel);
      PPL_ASSERT(rel == V_EQ);
      return V_LE;
    case V_GT:
      if (is_integer(to)) {
        rel = add_assign_r(to, to, T(1), (ROUND_DOWN | ROUND_STRICT_RELATION));
        rel = result_relation_class(rel);
        return (rel == V_EQ) ? V_GE : rel;
      }
      FALLTHROUGH;
      // Fall through.
    case V_GE:
      rel = ceil_assign_r(to, to, ROUND_DOWN);
      rel = result_relation_class(rel);
      PPL_ASSERT(rel == V_EQ);
      return V_GE;
    case V_EQ:
      if (is_integer(to)) {
        return V_EQ;
      }
      return V_EMPTY;
    case V_NE:
      if (is_integer(to)) {
        return V_NE;
      }
      return V_LGE;
    default:
      return rel;
    }
  }
};

/*!
  @satisfies PPL-SPEC-000683 Retains a projection-valid numerical relation/class code or a supported relation symbol. */
struct I_Constraint_Rel {
  Result rel;
  /*!
    @satisfies PPL-SPEC-000683 Preserves the supported relation code without adding unrelated status fields. */
  I_Constraint_Rel(Result r)
    : rel(r) {
    PPL_ASSERT(result_relation_class(r) == r);
  }
  /*!
    @satisfies PPL-SPEC-000683 Preserves the supported relation code without adding unrelated status fields. */
  I_Constraint_Rel(Relation_Symbol r)
    : rel(static_cast<Result>(r)) {
  }
  /*!
    @satisfies PPL-SPEC-000683 Preserves the supported relation code without adding unrelated status fields. */
  operator Result() const {
    return rel;
  }
};

/*!
  @satisfies PPL-SPEC-000684 Retains a relation with the selected cutoff ownership through construction, copying and updates. */
template <typename T, typename Val_Or_Ref_Criteria = Use_Slow_Copy,
          bool extended = false>
class I_Constraint
  : public I_Constraint_Common<I_Constraint<T, Val_Or_Ref_Criteria,
                                            extended> > {
  typedef Val_Or_Ref<T, Val_Or_Ref_Criteria> Val_Ref;
  typedef typename Val_Ref::Arg_Type Arg_Type;
  typedef typename Val_Ref::Return_Type Return_Type;
  Result rel_;
  Val_Ref value_;
public:
  typedef T value_type;
  /*!
    @satisfies PPL-SPEC-000684 Preserves the relation/cutoff pair under its selected ownership and exception rules. */
  explicit I_Constraint()
    : rel_(V_LGE) {
  }
  /*!
    @satisfies PPL-SPEC-000684 Preserves the relation/cutoff pair under its selected ownership and exception rules. */
  I_Constraint(I_Constraint_Rel r, Arg_Type v)
    : rel_(r), value_(v) {
  }
  /*!
    @satisfies PPL-SPEC-000684 Preserves the relation/cutoff pair under its selected ownership and exception rules. */
  I_Constraint(I_Constraint_Rel r, const T& v, bool force)
    : rel_(r), value_(v, force) {
  }
  /*!
    @satisfies PPL-SPEC-000684 Preserves the relation/cutoff pair under its selected ownership and exception rules. */
  template <typename U>
  I_Constraint(I_Constraint_Rel r, const U& v)
    : rel_(r), value_(v) {
  }
  /*!
    @satisfies PPL-SPEC-000684 Replaces the relation before updating the owned or borrowed cutoff. */
  void set(I_Constraint_Rel r, Arg_Type v) {
    rel_ =  r;
    value_.set(v);
  }
  /*!
    @satisfies PPL-SPEC-000684 Replaces the relation and acknowledges const borrowing without forcing a copy. */
  void set(I_Constraint_Rel r, const T& v, bool force) {
    rel_ =  r;
    value_.set(v, force);
  }
  /*! \brief Replaces the relation, then assigns or rebinds the selected cutoff holder.

    Storage follows Val_Or_Ref_Criteria: borrowed cutoffs must remain alive
    during every later use; the update does not force an owned copy. A
    value-assignment exception can leave the new relation installed with the
    old or partially assigned cutoff.

    @satisfies PPL-SPEC-000684
  */
  template <typename U>
  void set(I_Constraint_Rel r, const U& v) {
    rel_ = r;
    value_.set(v);
  }
  /*!
    @satisfies PPL-SPEC-000684 Preserves the relation/cutoff pair under its selected ownership and exception rules. */
  Return_Type value() const {
    return value_;
  }
  /*!
    @satisfies PPL-SPEC-000684 Preserves the relation/cutoff pair under its selected ownership and exception rules. */
  Result rel() const {
    return rel_;
  }
};

//! Constructs an interval constraint using the default cutoff storage policy.
/*!
  @satisfies PPL-SPEC-000685 Preserves default storage selection in the returned constraint.

    A cutoff for which Slow_Copy<T>::value is false is copied. A cutoff for
    which it is true is borrowed: the two-argument overload accepts a mutable
    lvalue; borrowing a const cutoff requires the explicit bool argument.

    The bool argument acknowledges borrowing; it does not request a copy,
    and its value does not affect storage. A borrowed cutoff must remain alive
    throughout every use of the returned constraint. To retain an independent
    snapshot instead, select the By_Value criterion explicitly, for example
    i_constraint(rel, cutoff, By_Value()).

  \param rel
  The relation flags to inspect.
  \param v
  The value to inspect or modify.
  \return
  The interval constraint binding the selected relation to the supplied
  cutoff.
*/
template <typename T>
inline I_Constraint<T>
i_constraint(I_Constraint_Rel rel, const T& v) {
  return I_Constraint<T>(rel, v);
}

/*!
  @satisfies PPL-SPEC-000685 Constructs the declared constraint type while preserving default or explicit cutoff storage. */
template <typename T>
inline I_Constraint<T>
i_constraint(I_Constraint_Rel rel, const T& v, bool force) {
  return I_Constraint<T>(rel, v, force);
}

/*!
  @satisfies PPL-SPEC-000685 Constructs the declared constraint type while preserving default or explicit cutoff storage. */
template <typename T>
inline I_Constraint<T>
i_constraint(I_Constraint_Rel rel, T& v) {
  return I_Constraint<T>(rel, v);
}

/*!
  @satisfies PPL-SPEC-000685 Constructs the declared constraint type while preserving default or explicit cutoff storage. */
template <typename T, typename Val_Or_Ref_Criteria>
inline I_Constraint<T, Val_Or_Ref_Criteria>
i_constraint(I_Constraint_Rel rel, const T& v, const Val_Or_Ref_Criteria&) {
  return I_Constraint<T, Val_Or_Ref_Criteria>(rel, v);
}

/*!
  @satisfies PPL-SPEC-000685 Constructs the declared constraint type while preserving default or explicit cutoff storage. */
template <typename T, typename Val_Or_Ref_Criteria>
inline I_Constraint<T, Val_Or_Ref_Criteria>
i_constraint(I_Constraint_Rel rel, const T& v, bool force,
             const Val_Or_Ref_Criteria&) {
  return I_Constraint<T, Val_Or_Ref_Criteria>(rel, v, force);
}

/*!
  @satisfies PPL-SPEC-000685 Constructs the declared constraint type while preserving default or explicit cutoff storage. */
template <typename T, typename Val_Or_Ref_Criteria>
inline I_Constraint<T, Val_Or_Ref_Criteria>
i_constraint(I_Constraint_Rel rel, T& v, const Val_Or_Ref_Criteria&) {
  return I_Constraint<T, Val_Or_Ref_Criteria>(rel, v);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_INTERVALS_DEFS_HH)
