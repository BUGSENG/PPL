/* Concrete_Expression class implementation: inline functions.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#ifndef PPL_CONCRETE_EXPRESSION_INLINES_HH
#define PPL_CONCRETE_EXPRESSION_INLINES_HH 1

namespace Parma_Polyhedra_Library {

inline
Concrete_Expression_Type
::Concrete_Expression_Type(const Implementation implementation)
  : impl(implementation) {
}

inline Concrete_Expression_Type
Concrete_Expression_Type
::bounded_integer(const Bounded_Integer_Type_Width width,
                  const Bounded_Integer_Type_Representation representation,
                  const Bounded_Integer_Type_Overflow overflow) {
  Implementation encoding;
  encoding.bounded_integer = 1U;
  encoding.bounded_integer_type_width = width;
  encoding.bounded_integer_type_representation = static_cast<unsigned char>(representation);
  encoding.bounded_integer_type_overflow = static_cast<unsigned char>(overflow);
  // Arbitrary choice to ensure determinism.
  encoding.floating_point_format = static_cast<unsigned char>(IEEE754_HALF);
  return Concrete_Expression_Type(encoding);
}

inline Concrete_Expression_Type
Concrete_Expression_Type
::floating_point(const Floating_Point_Format format) {
  Implementation encoding;
  encoding.bounded_integer = 0U;
  encoding.floating_point_format = static_cast<unsigned char>(format);
  // Arbitrary choices to ensure determinism.
  encoding.bounded_integer_type_width = static_cast<unsigned int>(BITS_128);
  encoding.bounded_integer_type_representation = static_cast<unsigned char>(SIGNED_2_COMPLEMENT);
  encoding.bounded_integer_type_overflow = static_cast<unsigned char>(OVERFLOW_IMPOSSIBLE);
  return Concrete_Expression_Type(encoding);
}

inline bool
Concrete_Expression_Type::is_bounded_integer() const {
  return impl.bounded_integer != 0U;
}

inline bool
Concrete_Expression_Type::is_floating_point() const {
  return impl.bounded_integer == 0U;
}

inline Bounded_Integer_Type_Width
Concrete_Expression_Type::bounded_integer_type_width() const {
  const unsigned int u = impl.bounded_integer_type_width;
  return static_cast<Bounded_Integer_Type_Width>(u);
}

inline Bounded_Integer_Type_Representation
Concrete_Expression_Type::bounded_integer_type_representation() const {
  const unsigned int u = impl.bounded_integer_type_representation;
  return static_cast<Bounded_Integer_Type_Representation>(u);
}

inline Bounded_Integer_Type_Overflow
Concrete_Expression_Type::bounded_integer_type_overflow() const {
  const unsigned int u = impl.bounded_integer_type_overflow;
  return static_cast<Bounded_Integer_Type_Overflow>(u);
}

inline Floating_Point_Format
Concrete_Expression_Type::floating_point_format() const {
  const unsigned int u = impl.floating_point_format;
  return static_cast<Floating_Point_Format>(u);
}

template <typename Target>
template <template <typename T> class Derived>
inline bool
Concrete_Expression_Common<Target>::is() const {
  return static_cast<const Concrete_Expression<Target>*>(this)->kind() ==
         Derived<Target>::KIND;
}

template <typename Target>
template <template <typename T> class Derived>
inline Derived<Target>*
Concrete_Expression_Common<Target>::as() {
  PPL_ASSERT(is<Derived>());
  return static_cast<Derived<Target>*>(this);
}

template <typename Target>
template <template <typename T> class Derived>
inline const Derived<Target>*
Concrete_Expression_Common<Target>::as() const {
  PPL_ASSERT(is<Derived>());
  return static_cast<const Derived<Target>*>(this);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CONCRETE_EXPRESSION_INLINES_HH)
