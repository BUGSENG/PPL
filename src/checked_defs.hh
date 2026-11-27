/* Abstract checked arithmetic function container.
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

#ifndef PPL_CHECKED_DEFS_HH
#define PPL_CHECKED_DEFS_HH 1

#include "mp_std_bits_defs.hh"
#include "Temp_defs.hh"
#include "Rounding_Dir_defs.hh"
#include "Numeric_Format_defs.hh"
#include "Float_defs.hh"
#include <cassert>
#include <iostream>
#include <type_traits>
#include <gmpxx.h>

namespace Parma_Polyhedra_Library {

namespace Checked {


#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \file
  \brief Policy- and storage-selected checked arithmetic dispatch.

  PPL_DECLARE_FUN macros declare an operation's primary function class and
  its free forwarding function. PPL_SPECIALIZE_FUN macros define partial
  specializations whose static function forwards directly to the named
  implementation, passing every policy and operand in its original order.
  They perform no arithmetic, rounding or result-handler dispatch themselves.
  The selected implementation defines the operation's numerical contract.

  The digits after FUN count operand-storage types, auxiliary parameters
  before the operands and auxiliary parameters after them, respectively.
  Each storage operand has its own policy template argument. Qualifiers and
  auxiliary parameter types are supplied by the operation-specific macro.
*/
#endif

#define PPL_FUNCTION_CLASS(name) name ## _function_struct

#define PPL_DECLARE_FUN1_0_0(name, ret_type, qual, type)                \
  template <typename Policy, typename type>                             \
  /*! \brief Selects the checked operation from its policy and storage types. */ \
  struct PPL_FUNCTION_CLASS(name);                                      \
  template <typename Policy, typename type>                             \
  /*! \brief Forwards to the policy-selected implementation. */ \
  /*! Numerical behavior is defined by that operation. */ \
  /*! \param arg Argument forwarded unchanged. */ \
  /*! \return The selected implementation's result. */ \
  inline ret_type PPL_U(name)(PPL_U(qual) PPL_U(type)& arg) {           \
    return PPL_FUNCTION_CLASS(name)<Policy, PPL_U(type)>::function(arg); \
  }

#define PPL_DECLARE_FUN1_0_1(name, ret_type, qual, type, after1)        \
  template <typename Policy, typename type>                             \
  /*! \brief Selects the checked operation from its policy and storage types. */ \
  struct PPL_FUNCTION_CLASS(name);                                      \
  template <typename Policy, typename type>                             \
  /*! \brief Forwards to the policy-selected implementation. */ \
  /*! Numerical behavior is defined by that operation. */ \
  /*! \param a1 Argument forwarded unchanged. */ \
  /*! \param arg Argument forwarded unchanged. */ \
  /*! \return The selected implementation's result. */ \
  inline ret_type PPL_U(name)(PPL_U(qual) PPL_U(type)& arg, PPL_U(after1) a1) { \
    return                                                              \
      PPL_FUNCTION_CLASS(name)<Policy, PPL_U(type)>::function(arg, a1); \
  }

#define PPL_DECLARE_FUN1_0_2(name, ret_type, qual, type, after1, after2) \
  template <typename Policy, typename type>                             \
  /*! \brief Selects the checked operation from its policy and storage types. */ \
  struct PPL_FUNCTION_CLASS(name);                                      \
  template <typename Policy, typename type>                             \
  /*! \brief Forwards to the policy-selected implementation. */ \
  /*! Numerical behavior is defined by that operation. */ \
  /*! \param a1 Argument forwarded unchanged. */ \
  /*! \param a2 Argument forwarded unchanged. */ \
  /*! \param arg Argument forwarded unchanged. */ \
  /*! \return The selected implementation's result. */ \
  inline ret_type PPL_U(name)(PPL_U(qual) PPL_U(type)& arg, PPL_U(after1) a1, \
                       PPL_U(after2) a2) {                              \
    return                                                              \
      PPL_FUNCTION_CLASS(name)<Policy, PPL_U(type)>::function(arg,      \
                                                              a1, a2);  \
  }

#define PPL_DECLARE_FUN1_0_3(name, ret_type, qual, type,                \
                             after1, after2, after3)                    \
  template <typename Policy, typename type>                             \
  /*! \brief Selects the checked operation from its policy and storage types. */ \
  struct PPL_FUNCTION_CLASS(name);                                      \
  template <typename Policy, typename type>                             \
  /*! \brief Forwards to the policy-selected implementation. */ \
  /*! Numerical behavior is defined by that operation. */ \
  /*! \param a1 Argument forwarded unchanged. */ \
  /*! \param a2 Argument forwarded unchanged. */ \
  /*! \param a3 Argument forwarded unchanged. */ \
  /*! \param arg Argument forwarded unchanged. */ \
  /*! \return The selected implementation's result. */ \
  inline ret_type PPL_U(name)(PPL_U(qual) PPL_U(type)& arg,             \
                       PPL_U(after1) a1, PPL_U(after2) a2,              \
                       PPL_U(after3) a3) {                              \
    return                                                              \
      PPL_FUNCTION_CLASS(name)<Policy, PPL_U(type)>::function(arg,      \
                                                              a1, a2,   \
                                                              a3);      \
  }

#define PPL_DECLARE_FUN1_1_1(name, ret_type, before1, qual, type, after1) \
  template <typename Policy, typename type>                             \
  /*! \brief Selects the checked operation from its policy and storage types. */ \
  struct PPL_FUNCTION_CLASS(name);                                      \
  template <typename Policy, typename type>                             \
  /*! \brief Forwards to the policy-selected implementation. */ \
  /*! Numerical behavior is defined by that operation. */ \
  /*! \param a1 Argument forwarded unchanged. */ \
  /*! \param arg Argument forwarded unchanged. */ \
  /*! \param b1 Argument forwarded unchanged. */ \
  /*! \return The selected implementation's result. */ \
  inline ret_type PPL_U(name)(PPL_U(before1) b1, PPL_U(qual) PPL_U(type)& arg, \
                       PPL_U(after1) a1) {                              \
    return                                                              \
      PPL_FUNCTION_CLASS(name)<Policy, PPL_U(type)>::function(b1, arg,  \
                                                              a1);      \
  }

#define PPL_DECLARE_FUN1_1_2(name, ret_type, before1, qual, type,       \
                             after1, after2)                            \
  template <typename Policy, typename type>                             \
  /*! \brief Selects the checked operation from its policy and storage types. */ \
  struct PPL_FUNCTION_CLASS(name);                                      \
  template <typename Policy, typename type>                             \
  /*! \brief Forwards to the policy-selected implementation. */ \
  /*! Numerical behavior is defined by that operation. */ \
  /*! \param a1 Argument forwarded unchanged. */ \
  /*! \param a2 Argument forwarded unchanged. */ \
  /*! \param arg Argument forwarded unchanged. */ \
  /*! \param b1 Argument forwarded unchanged. */ \
  /*! \return The selected implementation's result. */ \
  inline ret_type PPL_U(name)(PPL_U(before1) b1, PPL_U(qual) PPL_U(type)& arg, \
                       PPL_U(after1) a1, PPL_U(after2) a2) {            \
    return                                                              \
      PPL_FUNCTION_CLASS(name)<Policy, PPL_U(type)>::function(b1, arg,  \
                                                              a1, a2);  \
  }

#define PPL_DECLARE_FUN1_2_2(name, ret_type, before1, before2, qual, type, \
                             after1, after2)                            \
  template <typename Policy, typename type>                             \
  /*! \brief Selects the checked operation from its policy and storage types. */ \
  struct PPL_FUNCTION_CLASS(name);                                      \
  template <typename Policy, typename type>                             \
  /*! \brief Forwards to the policy-selected implementation. */ \
  /*! Numerical behavior is defined by that operation. */ \
  /*! \param a1 Argument forwarded unchanged. */ \
  /*! \param a2 Argument forwarded unchanged. */ \
  /*! \param arg Argument forwarded unchanged. */ \
  /*! \param b1 Argument forwarded unchanged. */ \
  /*! \param b2 Argument forwarded unchanged. */ \
  /*! \return The selected implementation's result. */ \
  inline ret_type PPL_U(name)(PPL_U(before1) b1, PPL_U(before2) b2,     \
                       PPL_U(qual) PPL_U(type)& arg,                    \
                       PPL_U(after1) a1, PPL_U(after2) a2) {            \
    return                                                              \
      PPL_FUNCTION_CLASS(name)<Policy, PPL_U(type)>::function(b1, b2,   \
                                                              arg,      \
                                                              a1, a2);  \
  }

#define PPL_DECLARE_FUN2_0_0(name, ret_type, qual1, type1, qual2, type2) \
  template <typename Policy1, typename Policy2,                         \
            typename type1, typename type2>                             \
  /*! \brief Selects the checked operation from its policy and storage types. */ \
  struct PPL_FUNCTION_CLASS(name);                                      \
  template <typename Policy1, typename Policy2,                         \
            typename type1, typename type2>                             \
  /*! \brief Forwards to the policy-selected implementation. */ \
  /*! Numerical behavior is defined by that operation. */ \
  /*! \param arg1 Argument forwarded unchanged. */ \
  /*! \param arg2 Argument forwarded unchanged. */ \
  /*! \return The selected implementation's result. */ \
  inline ret_type PPL_U(name)(PPL_U(qual1) PPL_U(type1)& arg1,          \
                       PPL_U(qual2) PPL_U(type2)& arg2) {               \
    return PPL_FUNCTION_CLASS(name)<Policy1, Policy2,                   \
      type1, PPL_U(type2)>::function(arg1, arg2);                       \
  }

#define PPL_DECLARE_FUN2_0_1(name, ret_type, qual1, type1,      \
                             qual2, type2, after1)              \
  template <typename Policy1, typename Policy2,                 \
            typename type1, typename type2>                     \
  /*! \brief Selects the checked operation from its policy and storage types. */ \
  struct PPL_FUNCTION_CLASS(name);                              \
  template <typename Policy1, typename Policy2,                 \
            typename type1, typename type2>                     \
  /*! \brief Forwards to the policy-selected implementation. */ \
  /*! Numerical behavior is defined by that operation. */ \
  /*! \param a1 Argument forwarded unchanged. */ \
  /*! \param arg1 Argument forwarded unchanged. */ \
  /*! \param arg2 Argument forwarded unchanged. */ \
  /*! \return The selected implementation's result. */ \
  inline ret_type PPL_U(name)(PPL_U(qual1) PPL_U(type1)& arg1,  \
                       PPL_U(qual2) PPL_U(type2)& arg2,         \
                       PPL_U(after1) a1) {                      \
    return PPL_FUNCTION_CLASS(name)<Policy1, Policy2,           \
      type1, PPL_U(type2)>::function(arg1, arg2, a1);           \
  }

#define PPL_DECLARE_FUN2_0_2(name, ret_type, qual1, type1, qual2, type2, \
                             after1, after2)                            \
  template <typename Policy1, typename Policy2,                         \
            typename type1, typename type2>                             \
  /*! \brief Selects the checked operation from its policy and storage types. */ \
  struct PPL_FUNCTION_CLASS(name);                                      \
  template <typename Policy1, typename Policy2,                         \
            typename type1, typename type2>                             \
  /*! \brief Forwards to the policy-selected implementation. */ \
  /*! Numerical behavior is defined by that operation. */ \
  /*! \param a1 Argument forwarded unchanged. */ \
  /*! \param a2 Argument forwarded unchanged. */ \
  /*! \param arg1 Argument forwarded unchanged. */ \
  /*! \param arg2 Argument forwarded unchanged. */ \
  /*! \return The selected implementation's result. */ \
  inline ret_type PPL_U(name)(PPL_U(qual1) PPL_U(type1)& arg1,          \
                       PPL_U(qual2) PPL_U(type2)& arg2,                 \
                       PPL_U(after1) a1, PPL_U(after2) a2) {            \
    return PPL_FUNCTION_CLASS(name)<Policy1, Policy2,                   \
      type1, PPL_U(type2)>::function(arg1, arg2, a1, a2);               \
  }

#define PPL_DECLARE_FUN3_0_1(name, ret_type, qual1, type1,              \
                             qual2, type2, qual3, type3, after1)        \
  template <typename Policy1, typename Policy2, typename Policy3,       \
            typename type1, typename type2, typename type3>             \
  /*! \brief Selects the checked operation from its policy and storage types. */ \
  struct PPL_FUNCTION_CLASS(name);                                      \
  template <typename Policy1, typename Policy2, typename Policy3,       \
            typename type1, typename type2, typename type3>             \
  /*! \brief Forwards to the policy-selected implementation. */ \
  /*! Numerical behavior is defined by that operation. */ \
  /*! \param a1 Argument forwarded unchanged. */ \
  /*! \param arg1 Argument forwarded unchanged. */ \
  /*! \param arg2 Argument forwarded unchanged. */ \
  /*! \param arg3 Argument forwarded unchanged. */ \
  /*! \return The selected implementation's result. */ \
  inline ret_type PPL_U(name)(PPL_U(qual1) PPL_U(type1)& arg1,          \
                       PPL_U(qual2) PPL_U(type2)& arg2,                 \
                       PPL_U(qual3) PPL_U(type3)& arg3,                 \
                       PPL_U(after1) a1) {                              \
    return PPL_FUNCTION_CLASS(name)<Policy1, Policy2, Policy3,          \
      type1, type2, PPL_U(type3)>                                       \
      ::function(arg1, arg2, arg3, a1);                                 \
  }

#define PPL_DECLARE_FUN5_0_1(name, ret_type,                            \
                             qual1, type1, qual2, type2, qual3, type3,  \
                             qual4, type4, qual5, type5,                \
                             after1)                                    \
  template <typename Policy1, typename Policy2, typename Policy3,       \
            typename Policy4,typename Policy5,                          \
            typename type1, typename type2, typename type3,             \
            typename type4, typename type5>                             \
  /*! \brief Selects the checked operation from its policy and storage types. */ \
  struct PPL_FUNCTION_CLASS(name);                                      \
  template <typename Policy1, typename Policy2, typename Policy3,       \
            typename Policy4,typename Policy5,                          \
            typename type1, typename type2, typename type3,             \
            typename type4, typename type5>                             \
  /*! \brief Forwards to the policy-selected implementation. */ \
  /*! Numerical behavior is defined by that operation. */ \
  /*! \param a1 Argument forwarded unchanged. */ \
  /*! \param arg1 Argument forwarded unchanged. */ \
  /*! \param arg2 Argument forwarded unchanged. */ \
  /*! \param arg3 Argument forwarded unchanged. */ \
  /*! \param arg4 Argument forwarded unchanged. */ \
  /*! \param arg5 Argument forwarded unchanged. */ \
  /*! \return The selected implementation's result. */ \
  inline ret_type PPL_U(name)(PPL_U(qual1) PPL_U(type1)& arg1, PPL_U(qual2) \
                       PPL_U(type2)& arg2,                              \
                       PPL_U(qual3) PPL_U(type3)& arg3, PPL_U(qual4)    \
                       PPL_U(type4)& arg4,                              \
                       PPL_U(qual5) PPL_U(type5)& arg5,                 \
                       PPL_U(after1) a1) {                              \
    return PPL_FUNCTION_CLASS(name)<Policy1, Policy2, Policy3,          \
      Policy4, Policy5,                                                 \
      type1, type2,                                                     \
      type3, type4,                                                     \
      PPL_U(type5)>                                                     \
      ::function(arg1, arg2, arg3, arg4, arg5, a1);                     \
  }

#define PPL_SPECIALIZE_FUN1_0_0(name, func, ret_type, qual, type)       \
  template <typename Policy>                                            \
  struct PPL_FUNCTION_CLASS(name)<Policy, PPL_U(type)> {                \
    /*! \brief Delegates to the selected arithmetic implementation. */ \
    /*! @satisfies PPL-SPEC-001727 */ \
    static inline ret_type function(PPL_U(qual) PPL_U(type)& arg) {     \
      return PPL_U(func)<Policy>(arg);                                  \
    }                                                                   \
  };

#define PPL_SPECIALIZE_FUN1_0_2(name, func, ret_type, qual, type,       \
                                after1, after2)                         \
  template <typename Policy>                                            \
  struct PPL_FUNCTION_CLASS(name)<Policy, PPL_U(type)> {                \
    /*! \brief Delegates to the selected arithmetic implementation. */ \
    /*! @satisfies PPL-SPEC-001727 */ \
    static inline ret_type function(PPL_U(qual) PPL_U(type)& arg,       \
                                    PPL_U(after1) a1, PPL_U(after2) a2) \
    {                                                                   \
      return PPL_U(func)<Policy>(arg, a1, a2);                          \
    }                                                                   \
  };

#define PPL_SPECIALIZE_FUN1_0_3(name, func, ret_type, qual, type,       \
                                after1, after2, after3)                 \
  template <typename Policy>                                            \
  struct PPL_FUNCTION_CLASS(name)<Policy, PPL_U(type)> {                \
    /*! \brief Delegates to the selected arithmetic implementation. */ \
    /*! @satisfies PPL-SPEC-001727 */ \
    static inline ret_type function(PPL_U(qual) PPL_U(type)& arg,       \
                                    PPL_U(after1) a1, PPL_U(after2) a2, \
                                    PPL_U(after3) a3) {                 \
      return PPL_U(func)<Policy>(arg, a1, a2, a3);                      \
    }                                                                   \
  };

#define PPL_SPECIALIZE_FUN1_1_2(name, func, ret_type, before1,          \
                                qual, type, after1, after2)             \
  template <typename Policy>                                            \
  struct PPL_FUNCTION_CLASS(name)<Policy, PPL_U(type)> {                \
    /*! \brief Delegates to the selected arithmetic implementation. */ \
    /*! @satisfies PPL-SPEC-001727 */ \
    static inline ret_type function(PPL_U(before1) b1, PPL_U(qual)      \
                                    PPL_U(type)& arg,                   \
                                    PPL_U(after1) a1, PPL_U(after2) a2) \
    {                                                                   \
      return PPL_U(func)<Policy>(b1, arg, a1, a2);                      \
    }                                                                   \
  };

#define PPL_SPECIALIZE_FUN2_0_0(name, func, ret_type, qual1, type1,     \
                                qual2, type2)                           \
  template <typename Policy1, typename Policy2>                         \
  struct PPL_FUNCTION_CLASS(name)<Policy1, Policy2, type1,              \
                                  PPL_U(type2)> {                       \
    /*! \brief Delegates to the selected arithmetic implementation. */ \
    /*! @satisfies PPL-SPEC-001727 */ \
    static inline ret_type function(PPL_U(qual1) PPL_U(type1)& arg1,    \
                                    PPL_U(qual2) PPL_U(type2) &arg2) {  \
      return PPL_U(func)<Policy1, Policy2>(arg1, arg2);                 \
    }                                                                   \
  };

#define PPL_SPECIALIZE_FUN2_0_1(name, func, ret_type, qual1, type1,     \
                                qual2, type2, after1)                   \
  template <typename Policy1, typename Policy2>                         \
  struct PPL_FUNCTION_CLASS(name)<Policy1, Policy2, type1,              \
                                  PPL_U(type2)> {                       \
    /*! \brief Delegates to the selected arithmetic implementation. */ \
    /*! @satisfies PPL-SPEC-001727 */ \
    static inline ret_type function(PPL_U(qual1) PPL_U(type1)& arg1,    \
                                    PPL_U(qual2) PPL_U(type2) &arg2,    \
                                    PPL_U(after1) a1) {                 \
      return PPL_U(func)<Policy1, Policy2>(arg1, arg2, a1);             \
    }                                                                   \
  };

#define PPL_SPECIALIZE_FUN2_0_2(name, func, ret_type, qual1, type1,     \
                                qual2, type2, after1, after2)           \
  template <typename Policy1, typename Policy2>                         \
  struct PPL_FUNCTION_CLASS(name)<Policy1, Policy2, type1,              \
                                  PPL_U(type2)> {                       \
    /*! \brief Delegates to the selected arithmetic implementation. */ \
    /*! @satisfies PPL-SPEC-001727 */ \
    static inline ret_type function(PPL_U(qual1) PPL_U(type1)& arg1,    \
                                    PPL_U(qual2) PPL_U(type2) &arg2,    \
                                    PPL_U(after1) a1, PPL_U(after2) a2) \
    {                                                                   \
      return PPL_U(func)<Policy1, Policy2>(arg1, arg2, a1, a2);         \
    }                                                                   \
  };

#define PPL_SPECIALIZE_FUN3_0_1(name, func, ret_type, qual1, type1,     \
                                qual2, type2, qual3, type3, after1)     \
  template <typename Policy1, typename Policy2, typename Policy3>       \
  struct PPL_FUNCTION_CLASS(name) <Policy1, Policy2, Policy3,           \
                                   type1, type2,                        \
                                   PPL_U(type3)> {                      \
    /*! \brief Delegates to the selected arithmetic implementation. */ \
    /*! @satisfies PPL-SPEC-001727 */ \
    static inline Result function(PPL_U(qual1) PPL_U(type1)& arg1,      \
                                  PPL_U(qual2) PPL_U(type2) &arg2,      \
                                  PPL_U(qual3) PPL_U(type3) &arg3,      \
                                  PPL_U(after1) a1) {                   \
      return PPL_U(func)<Policy1, Policy2, Policy3>(arg1, arg2, arg3,   \
                                                    a1);                \
    }                                                                   \
  };

#define PPL_SPECIALIZE_FUN5_0_1(name, func, ret_type,                   \
                                qual1, type1, qual2, type2,             \
                                qual3, type3,                           \
                                qual4, type4, qual5, type5, after1)     \
  template <typename Policy1, typename Policy2, typename Policy3,       \
            typename Policy4, typename Policy5>                         \
  struct PPL_FUNCTION_CLASS(name) <Policy1, Policy2, Policy3, Policy4,  \
                                   Policy5,                             \
                                   type1, type2,                        \
                                   type3, type4,                        \
                                   PPL_U(type5)> {                      \
    /*! \brief Delegates to the selected arithmetic implementation. */ \
    /*! @satisfies PPL-SPEC-001727 */ \
    static inline Result                                                \
      function(PPL_U(qual1) PPL_U(type1)& arg1, PPL_U(qual2)            \
               PPL_U(type2) &arg2,                                      \
               PPL_U(qual3) PPL_U(type3) &arg3, PPL_U(qual4)            \
               PPL_U(type4) &arg4,                                      \
               PPL_U(qual5) PPL_U(type5) &arg5, PPL_U(after1) a1) {     \
      return PPL_U(func)<Policy1, Policy2, Policy3, Policy4,            \
        Policy5>(arg1, arg2, arg3, arg4, arg5, a1);                     \
    }                                                                   \
  };

// An empty qualifier for mutable operands in generated arithmetic wrappers.
#define PPL_NONCONST

#define PPL_SPECIALIZE_COPY(func, Type)                                 \
  PPL_SPECIALIZE_FUN2_0_0(copy, func, void, PPL_NONCONST, Type, const, Type)
#define PPL_SPECIALIZE_SGN(func, From)                                  \
  PPL_SPECIALIZE_FUN1_0_0(sgn, func, Result_Relation, const, From)
#define PPL_SPECIALIZE_CMP(func, Type1, Type2)                          \
  PPL_SPECIALIZE_FUN2_0_0(cmp, func, Result_Relation, const, Type1, const, Type2)
#define PPL_SPECIALIZE_CLASSIFY(func, Type)                             \
  PPL_SPECIALIZE_FUN1_0_3(classify, func, Result, const, Type, bool, bool, bool)
#define PPL_SPECIALIZE_IS_NAN(func, Type)                       \
  PPL_SPECIALIZE_FUN1_0_0(is_nan, func, bool, const, Type)
#define PPL_SPECIALIZE_IS_MINF(func, Type)                      \
  PPL_SPECIALIZE_FUN1_0_0(is_minf, func, bool, const, Type)
#define PPL_SPECIALIZE_IS_PINF(func, Type)                      \
  PPL_SPECIALIZE_FUN1_0_0(is_pinf, func, bool, const, Type)
#define PPL_SPECIALIZE_IS_INT(func, Type)                       \
  PPL_SPECIALIZE_FUN1_0_0(is_int, func, bool, const, Type)
#define PPL_SPECIALIZE_ASSIGN_SPECIAL(func, Type)                       \
  PPL_SPECIALIZE_FUN1_0_2(assign_special, func, Result,                 \
                          PPL_NONCONST, Type, Result_Class, Rounding_Dir)
#define PPL_SPECIALIZE_CONSTRUCT_SPECIAL(func, Type)                    \
  PPL_SPECIALIZE_FUN1_0_2(construct_special, func, Result, PPL_NONCONST,    \
                          Type, Result_Class, Rounding_Dir)
#define PPL_SPECIALIZE_CONSTRUCT(func, To, From)                        \
  PPL_SPECIALIZE_FUN2_0_1(construct, func, Result, PPL_NONCONST, To,        \
                          const, From, Rounding_Dir)
#define PPL_SPECIALIZE_ASSIGN(func, To, From)                   \
  PPL_SPECIALIZE_FUN2_0_1(assign, func, Result, PPL_NONCONST, To,   \
                          const, From, Rounding_Dir)
#define PPL_SPECIALIZE_FLOOR(func, To, From)                    \
  PPL_SPECIALIZE_FUN2_0_1(floor, func, Result, PPL_NONCONST, To,    \
                          const, From, Rounding_Dir)
#define PPL_SPECIALIZE_CEIL(func, To, From)                     \
  PPL_SPECIALIZE_FUN2_0_1(ceil, func, Result, PPL_NONCONST, To,     \
                          const, From, Rounding_Dir)
#define PPL_SPECIALIZE_TRUNC(func, To, From)                    \
  PPL_SPECIALIZE_FUN2_0_1(trunc, func, Result, PPL_NONCONST, To,    \
                          const, From, Rounding_Dir)
#define PPL_SPECIALIZE_NEG(func, To, From)                      \
  PPL_SPECIALIZE_FUN2_0_1(neg, func, Result, PPL_NONCONST, To,      \
                          const, From, Rounding_Dir)
#define PPL_SPECIALIZE_ABS(func, To, From)                      \
  PPL_SPECIALIZE_FUN2_0_1(abs, func, Result, PPL_NONCONST, To,      \
                          const, From, Rounding_Dir)
#define PPL_SPECIALIZE_SQRT(func, To, From)                     \
  PPL_SPECIALIZE_FUN2_0_1(sqrt, func, Result, PPL_NONCONST, To,     \
                          const, From, Rounding_Dir)
#define PPL_SPECIALIZE_ADD(func, To, From1, From2)                      \
  PPL_SPECIALIZE_FUN3_0_1(add, func, Result, PPL_NONCONST, To,              \
                          const, From1, const, From2, Rounding_Dir)
#define PPL_SPECIALIZE_SUB(func, To, From1, From2)                      \
  PPL_SPECIALIZE_FUN3_0_1(sub, func, Result, PPL_NONCONST, To,              \
                          const, From1, const, From2, Rounding_Dir)
#define PPL_SPECIALIZE_MUL(func, To, From1, From2)                      \
  PPL_SPECIALIZE_FUN3_0_1(mul, func, Result, PPL_NONCONST, To,              \
                          const, From1, const, From2, Rounding_Dir)
#define PPL_SPECIALIZE_DIV(func, To, From1, From2)                      \
  PPL_SPECIALIZE_FUN3_0_1(div, func, Result, PPL_NONCONST, To,              \
                          const, From1, const, From2, Rounding_Dir)
#define PPL_SPECIALIZE_REM(func, To, From1, From2)                      \
  PPL_SPECIALIZE_FUN3_0_1(rem, func, Result, PPL_NONCONST, To,              \
                          const, From1, const, From2, Rounding_Dir)
#define PPL_SPECIALIZE_IDIV(func, To, From1, From2)                     \
  PPL_SPECIALIZE_FUN3_0_1(idiv, func, Result, PPL_NONCONST, To,             \
                          const, From1, const, From2, Rounding_Dir)
#define PPL_SPECIALIZE_ADD_2EXP(func, To, From)                         \
  PPL_SPECIALIZE_FUN2_0_2(add_2exp, func, Result, PPL_NONCONST, To,         \
                          const, From, unsigned int, Rounding_Dir)
#define PPL_SPECIALIZE_SUB_2EXP(func, To, From)                         \
  PPL_SPECIALIZE_FUN2_0_2(sub_2exp, func, Result, PPL_NONCONST, To,         \
                          const, From, unsigned int, Rounding_Dir)
#define PPL_SPECIALIZE_MUL_2EXP(func, To, From)                         \
  PPL_SPECIALIZE_FUN2_0_2(mul_2exp, func, Result, PPL_NONCONST, To,         \
                          const, From, unsigned int, Rounding_Dir)
#define PPL_SPECIALIZE_DIV_2EXP(func, To, From)                         \
  PPL_SPECIALIZE_FUN2_0_2(div_2exp, func, Result, PPL_NONCONST, To,         \
                          const, From, unsigned int, Rounding_Dir)
#define PPL_SPECIALIZE_SMOD_2EXP(func, To, From)                        \
  PPL_SPECIALIZE_FUN2_0_2(smod_2exp, func, Result, PPL_NONCONST, To,        \
                          const, From, unsigned int, Rounding_Dir)
#define PPL_SPECIALIZE_UMOD_2EXP(func, To, From)                        \
  PPL_SPECIALIZE_FUN2_0_2(umod_2exp, func, Result, PPL_NONCONST, To,        \
                          const, From, unsigned int, Rounding_Dir)
#define PPL_SPECIALIZE_ADD_MUL(func, To, From1, From2)                  \
  PPL_SPECIALIZE_FUN3_0_1(add_mul, func, Result, PPL_NONCONST, To,          \
                          const, From1, const, From2, Rounding_Dir)
#define PPL_SPECIALIZE_SUB_MUL(func, To, From1, From2)                  \
  PPL_SPECIALIZE_FUN3_0_1(sub_mul, func, Result, PPL_NONCONST, To,          \
                          const, From1, const, From2, Rounding_Dir)
#define PPL_SPECIALIZE_GCD(func, To, From1, From2)                      \
  PPL_SPECIALIZE_FUN3_0_1(gcd, func, Result, PPL_NONCONST, To,              \
                          const, From1, const, From2, Rounding_Dir)
#define PPL_SPECIALIZE_GCDEXT(func, To1, From1, From2, To2, To3)        \
  PPL_SPECIALIZE_FUN5_0_1(gcdext, func, Result, PPL_NONCONST, To1,          \
                          PPL_NONCONST, To2, PPL_NONCONST, To3,                 \
                          const, From1, const, From2, Rounding_Dir)
#define PPL_SPECIALIZE_LCM(func, To, From1, From2)                      \
  PPL_SPECIALIZE_FUN3_0_1(lcm, func, Result, PPL_NONCONST, To,              \
                          const, From1, const, From2, Rounding_Dir)
#define PPL_SPECIALIZE_INPUT(func, Type)                        \
  PPL_SPECIALIZE_FUN1_0_2(input, func, Result, PPL_NONCONST, Type,  \
                          std::istream&, Rounding_Dir)
#define PPL_SPECIALIZE_OUTPUT(func, Type)                       \
  PPL_SPECIALIZE_FUN1_1_2(output, func, Result, std::ostream&,  \
                          const, Type,                          \
                          const Numeric_Format&, Rounding_Dir)


/*! \brief Selects the storage- and policy-specific copy operation. */
template <typename Policy1, typename Policy2, typename Type1, typename Type2>
struct copy_function_struct;

/*! \brief Copies through the selected numeric implementation.
    \param arg1 Destination passed to the implementation.
    \param arg2 Source passed to the implementation.
    @satisfies PPL-SPEC-000551 */
template <typename Policy1, typename Policy2, typename Type1, typename Type2>
inline void copy(Type1& arg1, const Type2& arg2) {
  return copy_function_struct<Policy1, Policy2, Type1, Type2>::function(arg1, arg2);
}
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN1_0_0(sgn,
                     Result_Relation, const, From)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_0(cmp,
                     Result_Relation, const, Type1, const, Type2)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN1_0_3(classify,
                     Result, const, Type, bool, bool, bool)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN1_0_0(is_nan,
                     bool, const, Type)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN1_0_0(is_minf,
                     bool, const, Type)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN1_0_0(is_pinf,
                     bool, const, Type)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN1_0_0(is_int,
                     bool, const, Type)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN1_0_2(assign_special,
                     Result, PPL_NONCONST, Type, Result_Class, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN1_0_2(construct_special,
                     Result, PPL_NONCONST, Type, Result_Class, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_1(construct,
                     Result, PPL_NONCONST, To, const, From, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_1(assign,
                     Result, PPL_NONCONST, To, const, From, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_1(floor,
                     Result, PPL_NONCONST, To, const, From, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_1(ceil,
                     Result, PPL_NONCONST, To, const, From, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_1(trunc,
                     Result, PPL_NONCONST, To, const, From, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_1(neg,
                     Result, PPL_NONCONST, To, const, From, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_1(abs,
                     Result, PPL_NONCONST, To, const, From, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_1(sqrt,
                     Result, PPL_NONCONST, To, const, From, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN3_0_1(add,
                     Result, PPL_NONCONST, To,
                     const, From1, const, From2, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN3_0_1(sub,
                     Result, PPL_NONCONST, To,
                     const, From1, const, From2, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN3_0_1(mul,
                     Result, PPL_NONCONST, To,
                     const, From1, const, From2, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN3_0_1(div,
                     Result, PPL_NONCONST, To,
                     const, From1, const, From2, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN3_0_1(rem,
                     Result, PPL_NONCONST, To,
                     const, From1, const, From2, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN3_0_1(idiv,
                     Result, PPL_NONCONST, To,
                     const, From1, const, From2, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_2(add_2exp,
                     Result, PPL_NONCONST, To,
                     const, From, unsigned int, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_2(sub_2exp,
                     Result, PPL_NONCONST, To,
                     const, From, unsigned int, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_2(mul_2exp,
                     Result, PPL_NONCONST, To,
                     const, From, unsigned int, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_2(div_2exp,
                     Result, PPL_NONCONST, To,
                     const, From, unsigned int, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_2(smod_2exp,
                     Result, PPL_NONCONST, To,
                     const, From, unsigned int, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN2_0_2(umod_2exp,
                     Result, PPL_NONCONST, To,
                     const, From, unsigned int, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN3_0_1(add_mul,
                     Result, PPL_NONCONST, To,
                     const, From1, const, From2, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN3_0_1(sub_mul,
                     Result, PPL_NONCONST, To,
                     const, From1, const, From2, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN3_0_1(gcd,
                     Result, PPL_NONCONST, To,
                     const, From1, const, From2, Rounding_Dir)
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Dispatches gcd and Bezout-coefficient assignment to a numeric specialization.

  Select the implementation from all five storage types and their policies.
  Forward the three destinations, two operands and rounding direction, and
  return the specialization's Result without conversions or result handling.
*/
#endif
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN5_0_1(gcdext,
                     Result, PPL_NONCONST, To1, PPL_NONCONST, To2, PPL_NONCONST, To3,
                     const, From1, const, From2, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN3_0_1(lcm,
                     Result, PPL_NONCONST, To,
                     const, From1, const, From2, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN1_0_2(input,
                     Result, PPL_NONCONST, Type, std::istream&, Rounding_Dir)
/* @satisfies PPL-SPEC-000551 */
PPL_DECLARE_FUN1_1_2(output,
                     Result, std::ostream&, const, Type,
                     const Numeric_Format&, Rounding_Dir)

#undef PPL_DECLARE_FUN1_0_0
#undef PPL_DECLARE_FUN1_0_1
#undef PPL_DECLARE_FUN1_0_2
#undef PPL_DECLARE_FUN1_0_3
#undef PPL_DECLARE_FUN1_1_1
#undef PPL_DECLARE_FUN1_1_2
#undef PPL_DECLARE_FUN1_2_2
#undef PPL_DECLARE_FUN2_0_0
#undef PPL_DECLARE_FUN2_0_1
#undef PPL_DECLARE_FUN2_0_2
#undef PPL_DECLARE_FUN3_0_1
#undef PPL_DECLARE_FUN5_0_1

/*! \if Include_Implementation_Details
  \brief Parses one exact finite rational token or reports a nonfinite outcome.

  Accept decimal, hexadecimal or radix^^ mantissas, optional signed exponents
  and an optional slash denominator under the numeric-text grammar. A finite
  success stores a canonical rational and returns V_EQ. Special tokens and a
  zero denominator return their nonfinite outcome without promising a special
  representation in ordinary mpq_class storage. Syntax rejection sets failbit
  and returns V_CVT_STR_UNK when stream exceptions permit return.

  Successful finite parsing leaves a looked-ahead terminator available and
  clears only speculative failbit at end of token, retaining eofbit. Require
  stream putback support, admitted counters and sufficient exact-arithmetic
  resources. Failure consumes its prefix and offers no general rollback.

  @satisfies PPL-SPEC-000525
  @satisfies PPL-SPEC-000526

  \endif

  \param to
  The destination value, updated by the operation.
  \param is
  The stream from which the representation is read.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
Result input_mpq(mpq_class& to, std::istream& is);

/*! \brief Parses a token using destination binary exponent bounds.

  For a finite magnitude at least 2^max_exp, return V_GT_SUP or V_LT_INF
  according to the sign. For a nonzero magnitude below 2^min_exp, produce
  a signed rational in the same rounding region. Otherwise produce the
  exact rational. A zero max_exp requests an exact arbitrary-precision
  result. Preserve the ordinary syntax and stream outcomes.

  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
Result input_mpq(mpq_class& to, std::istream& is, int min_exp, int max_exp);

/*! \brief
  Returns the exact decimal representation of a finite dyadic rational.

  \p q must be in canonical form, with a denominator that is a power of two.
  Its numerator and denominator may be overwritten during the conversion.
  Treat it as scratch storage: reassign or canonicalize it before subsequent
  rational arithmetic, as the conversion may leave it noncanonical.

  \param q
  The rational value to format.
  \return
  The exact decimal representation of a finite dyadic rational.
  @satisfies PPL-SPEC-000529 Builds exact finite decimal text.
*/
std::string float_mpq_to_string(mpq_class& q);

} // namespace Checked

/*!
  @satisfies PPL-SPEC-000844 Identifies a typed numerical special-value class. */
struct Minus_Infinity {
  static constexpr Result_Class vclass = VC_MINUS_INFINITY;
};
/*!
  @satisfies PPL-SPEC-000844 Identifies a typed numerical special-value class. */
struct Plus_Infinity {
  static constexpr Result_Class vclass = VC_PLUS_INFINITY;
};
/*!
  @satisfies PPL-SPEC-000844 Identifies a typed numerical special-value class. */
struct Not_A_Number {
  static constexpr Result_Class vclass = VC_NAN;
};

/*!
  @satisfies PPL-SPEC-000844 Identifies the admitted typed special-marker forms. */
template <typename T>
struct Is_Special : public std::false_type {};

/*!
  @satisfies PPL-SPEC-000844 Identifies the admitted typed special-marker forms. */
template <>
struct Is_Special<Minus_Infinity> : public std::true_type {};

/*!
  @satisfies PPL-SPEC-000844 Identifies the admitted typed special-marker forms. */
template <>
struct Is_Special<Plus_Infinity> : public std::true_type {};

/*!
  @satisfies PPL-SPEC-000844 Identifies the admitted typed special-marker forms. */
template <>
struct Is_Special<Not_A_Number> : public std::true_type {};

/*!
  @satisfies PPL-SPEC-000844 Provides the corresponding typed special marker. */
extern PPL_TLS constinit Minus_Infinity MINUS_INFINITY;
/*!
  @satisfies PPL-SPEC-000844 Provides the corresponding typed special marker. */
extern PPL_TLS constinit Plus_Infinity PLUS_INFINITY;
/*!
  @satisfies PPL-SPEC-000844 Provides the corresponding typed special marker. */
extern PPL_TLS constinit Not_A_Number NOT_A_NUMBER;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000552 Supplies transparent checks, native rounding
    defaults and a no-op result handler. */
template <typename T>
struct Checked_Number_Transparent_Policy {
  //! Do not check for overflowed result.
  static constexpr bool check_overflow = false;

  //! Do not check for attempts to add infinities with different sign.
  static constexpr bool check_inf_add_inf = false;

  //! Do not check for attempts to subtract infinities with same sign.
  static constexpr bool check_inf_sub_inf = false;

  //! Do not check for attempts to multiply infinities by zero.
  static constexpr bool check_inf_mul_zero = false;

  //! Do not check for attempts to divide by zero.
  static constexpr bool check_div_zero = false;

  //! Do not check for attempts to divide infinities.
  static constexpr bool check_inf_div_inf = false;

  //! Do not check for attempts to compute remainder of infinities.
  static constexpr bool check_inf_mod = false;

  //! Do not check for attempts to take the square root of a negative number.
  static constexpr bool check_sqrt_neg = false;

  //! Handle not-a-number special value if \p T has it.
  static constexpr bool has_nan = std::numeric_limits<T>::has_quiet_NaN;

  //! Handle infinity special values if \p T have them.
  static constexpr bool has_infinity = std::numeric_limits<T>::has_infinity;

  /*! \brief
    The checked number can always be safely converted to the
    underlying type \p T and vice-versa.
  */
  static constexpr bool convertible = true;

  //! Do not honor requests to check for FPU inexact results.
  static constexpr bool check_fpu_inexact = false;

  //! Do not make extra checks to detect FPU NaN results.
  static constexpr bool check_fpu_nan_result = false;

  /*! \brief
    For constructors, by default use the same rounding used by
    underlying type.
  */
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = ROUND_NATIVE;

  /*! \brief
    For overloaded operators (operator+(), operator-(), ...), by
    default use the same rounding used by the underlying type.
  */
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_NATIVE;

  /*! \brief
    For input functions, by default use the same rounding used by
    the underlying type.
  */
  static constexpr Rounding_Dir ROUND_DEFAULT_INPUT = ROUND_NATIVE;

  /*! \brief
    For output functions, by default use the same rounding used by
    the underlying type.
  */
  static constexpr Rounding_Dir ROUND_DEFAULT_OUTPUT = ROUND_NATIVE;

  /*! \brief
    For all other functions, by default use the same rounding used by
    the underlying type.
  */
  static constexpr Rounding_Dir ROUND_DEFAULT_FUNCTION = ROUND_NATIVE;

  /*! \brief
    Handles \p r: called by all constructors, operators and functions that
    do not return a Result value.
    @satisfies PPL-SPEC-000552 Accepts result codes without automatic failure.

    \param r
    The arithmetic result or relation flags to inspect.
  */
  static void handle_result(Result r);
};

} // namespace Parma_Polyhedra_Library

#define CHECK_P(cond, check)                    \
  ((cond) ? (check) : ([&]() {                   \
    assert(!(check));                           \
    return false;                              \
  }()))

#include "checked_inlines.hh"
#include "checked_int_inlines.hh"
#include "checked_float_inlines.hh"
#include "checked_mpz_inlines.hh"
#include "checked_mpq_inlines.hh"
#include "checked_ext_inlines.hh"

#undef PPL_NONCONST

#undef PPL_FUNCTION_CLASS
#undef PPL_NAN

#endif // !defined(PPL_CHECKED_DEFS_HH)
