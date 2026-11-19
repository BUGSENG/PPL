/* Temp_* classes declarations.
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

#ifndef PPL_TEMP_DEFS_HH
#define PPL_TEMP_DEFS_HH 1

#include "thread_safe.hh"
#include "Slow_Copy.hh"
#include <type_traits>

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! A pool of temporary items of type \p T.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000891
    @satisfies PPL-SPEC-000896
    @satisfies PPL-SPEC-000902 Defines cache-owned items with explicit exclusive leases and context-bound free pools. */
template <typename T>
class Temp_Item {
public:
  //! Obtains a reference to a temporary item.
/*! @satisfies PPL-SPEC-000893
    @satisfies PPL-SPEC-000901 Obtains a retained or newly value-initialized item. */
  static Temp_Item& obtain();

  //! Releases the temporary item \p p.
/*! @satisfies PPL-SPEC-000894
    @satisfies PPL-SPEC-000902 Returns one lease to the current live pool without reconstructing its value. */
  static void release(Temp_Item& p);

  //! Returns a reference to the encapsulated item.
/*! @satisfies PPL-SPEC-000895 Borrows the currently leased element. */
  T& item() &;

private:
  //! The encapsulated item.
  T item_;

  //! Pointer to the next item in the free list.
  Temp_Item* next;

/*! @satisfies PPL-SPEC-000902 Owns returned items until the pool context is destroyed. */
  class Free_List {
  public:
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Preserves the unique free-list owner of cached temporary values
        and its exclusive active-lease protocol.
      @satisfies PPL-SPEC-000891
    */
    #endif
    /* @satisfies PPL-SPEC-000891 */
    Free_List();
    ~Free_List();
    Temp_Item* head_ptr;
  private:
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Preserves the unique free-list owner of cached temporary values
        and its exclusive active-lease protocol.
      @satisfies PPL-SPEC-000891
    */
    #endif
    /* @satisfies PPL-SPEC-000891 */
    Free_List(const Free_List&) = delete;
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Preserves the unique free-list owner of cached temporary values
        and its exclusive active-lease protocol.
      \return Reference to the updated left operand.
      @satisfies PPL-SPEC-000891
    */
    #endif
    /* @satisfies PPL-SPEC-000891 */
    Free_List& operator=(const Free_List&) = delete;
  }; // class Free_List

  friend class Free_List;

  //! Head of the free list.
  static Temp_Item*& free_list_ref();

  //! Default constructor.
/*! @satisfies PPL-SPEC-000893
    @satisfies PPL-SPEC-000901 Value-initializes a newly allocated element. */
  Temp_Item();

  //! Copy construction is not allowed.
  /* @satisfies PPL-SPEC-000896 */
  Temp_Item(const Temp_Item&) = delete;

  //! Copy assignment is not allowed.
  /* @satisfies PPL-SPEC-000896 */
  Temp_Item& operator=(const Temp_Item&) = delete;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! An holder for a reference to a temporary object.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000897 Acquires and returns an exclusive cache lease through lexical lifetime. */
template <typename T>
class Temp_Reference_Holder {
public:
  //! Constructs an holder holding a dirty temp.
/*! @satisfies PPL-SPEC-000897
    @satisfies PPL-SPEC-000901 Acquires one lease with failed-construction cleanup. */
  Temp_Reference_Holder();

  //! Destructor.
/*! @satisfies PPL-SPEC-000897 Returns the held lease during normal exit or unwinding. */
  ~Temp_Reference_Holder();

  //! Returns a reference to the held item.
/*! @satisfies PPL-SPEC-000895
    @satisfies PPL-SPEC-000897 Borrows the holder-owned lease. */
  T& item() &;

private:
  //! Copy construction is not allowed.
  /* @satisfies PPL-SPEC-000897 */
  Temp_Reference_Holder(const Temp_Reference_Holder&) = delete;

  //! Copy assignment is not allowed.
  /* @satisfies PPL-SPEC-000897 */
  Temp_Reference_Holder& operator=(const Temp_Reference_Holder&) = delete;

  //! The held item, encapsulated.
  Temp_Item<T>& held;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! An (fake) holder for the value of a temporary object.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000898 Owns a default-initialized local value without a cache lease. */
template <typename T>
class Temp_Value_Holder {
public:
  //! Constructs a fake holder.
/*! @satisfies PPL-SPEC-000898
    @satisfies PPL-SPEC-000901 Default-initializes its local element under the element cleanup protocol. */
  Temp_Value_Holder();

  //! Returns the value of the held item.
/*! @satisfies PPL-SPEC-000898 Borrows the local element with its declared qualification. */
  T& item() &;

private:
  //! Copy construction is not allowed.
  /* @satisfies PPL-SPEC-000898 */
  Temp_Value_Holder(const Temp_Value_Holder&) = delete;

  //! Copy assignment is not allowed.
  /* @satisfies PPL-SPEC-000898 */
  Temp_Value_Holder& operator=(const Temp_Value_Holder&) = delete;

  //! The held item.
  T item_;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! A structure for the efficient handling of temporaries.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000899 Selects the temporary-holder strategy through Slow_Copy. */
template <typename T, typename Enable = void>
class Dirty_Temp;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Specialization for the handling of temporaries with a free list.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000899 Selects the pool-backed reference holder. */
template <typename T>
  requires (bool(Slow_Copy<T>::value))
class Dirty_Temp<T>
  : public Temp_Reference_Holder<T> {};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Specialization for the handling of temporaries with local variables.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000899 Selects the local value holder. */
template <typename T>
  requires (!bool(Slow_Copy<T>::value))
class Dirty_Temp<T>
  : public Temp_Value_Holder<T> {};

} // namespace Parma_Polyhedra_Library

#include "Temp_inlines.hh"
#include "Temp_templates.hh"

#endif // !defined(PPL_TEMP_DEFS_HH)
