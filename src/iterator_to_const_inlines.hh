/* iterator_to_const and const_iterator_to_const class implementations:
   inline functions.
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

#ifndef PPL_ITERATOR_TO_CONST_INLINES_HH
#define PPL_ITERATOR_TO_CONST_INLINES_HH 1

namespace Parma_Polyhedra_Library {

/*! @satisfies PPL-SPEC-001595 */
template <typename Container>
inline
iterator_to_const<Container>::iterator_to_const()
  : base() {
}

/*! @satisfies PPL-SPEC-001595 */
template <typename Container>
inline
iterator_to_const<Container>::iterator_to_const(const iterator_to_const& y)
  : base(y.base) {
}

/*! @satisfies PPL-SPEC-001595 */
template <typename Container>
inline iterator_to_const<Container>&
iterator_to_const<Container>::operator=(const iterator_to_const& y) & {
  base = y.base;
  return *this;
}

/*! @satisfies PPL-SPEC-001595 */
template <typename Container>
inline
iterator_to_const<Container>::iterator_to_const(const Base& b)
  : base(b) {
}

/*! @satisfies PPL-SPEC-001596 */
template <typename Container>
inline typename iterator_to_const<Container>::reference
iterator_to_const<Container>::operator*() const {
  return *base;
}

/*! @satisfies PPL-SPEC-001596 */
template <typename Container>
inline typename iterator_to_const<Container>::pointer
iterator_to_const<Container>::operator->() const {
  return &*base;
}

/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline iterator_to_const<Container>&
iterator_to_const<Container>::operator++() & {
  ++base;
  return *this;
}

/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline iterator_to_const<Container>
iterator_to_const<Container>::operator++(int) {
  iterator_to_const tmp = *this;
  operator++();
  return tmp;
}

/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline iterator_to_const<Container>&
iterator_to_const<Container>::operator--() {
  --base;
  return *this;
}

/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline iterator_to_const<Container>
iterator_to_const<Container>::operator--(int) {
  iterator_to_const tmp = *this;
  operator--();
  return tmp;
}

/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline bool
iterator_to_const<Container>::operator==(const iterator_to_const& y) const {
  return base == y.base;
}

/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline bool
iterator_to_const<Container>::operator!=(const iterator_to_const& y) const {
  return !operator==(y);
}

/*! @satisfies PPL-SPEC-001595 */
template <typename Container>
inline
const_iterator_to_const<Container>::const_iterator_to_const()
  : base() {
}

/*! @satisfies PPL-SPEC-001595 */
template <typename Container>
inline
const_iterator_to_const<Container>
::const_iterator_to_const(const const_iterator_to_const& y)
  : base(y.base) {
}

/*! @satisfies PPL-SPEC-001595 */
template <typename Container>
inline
const_iterator_to_const<Container>::const_iterator_to_const(const Base& b)
  : base(b) {
}

/*! @satisfies PPL-SPEC-001596 */
template <typename Container>
inline typename const_iterator_to_const<Container>::reference
const_iterator_to_const<Container>::operator*() const {
  return *base;
}

/*! @satisfies PPL-SPEC-001596 */
template <typename Container>
inline typename const_iterator_to_const<Container>::pointer
const_iterator_to_const<Container>::operator->() const {
  return &*base;
}

/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline const_iterator_to_const<Container>&
const_iterator_to_const<Container>::operator++() & {
  ++base;
  return *this;
}

/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline const_iterator_to_const<Container>
const_iterator_to_const<Container>::operator++(int) {
  const_iterator_to_const tmp = *this;
  operator++();
  return tmp;
}

/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline const_iterator_to_const<Container>&
const_iterator_to_const<Container>::operator--() {
  --base;
  return *this;
}

/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline const_iterator_to_const<Container>
const_iterator_to_const<Container>::operator--(int) {
  const_iterator_to_const tmp = *this;
  operator--();
  return tmp;
}

/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline bool
const_iterator_to_const<Container>
::operator==(const const_iterator_to_const& y) const {
  return base == y.base;
}

/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline bool
const_iterator_to_const<Container>
::operator!=(const const_iterator_to_const& y) const {
  return !operator==(y);
}

/*! @satisfies PPL-SPEC-001595 */
template <typename Container>
inline
const_iterator_to_const<Container>
::const_iterator_to_const(const iterator_to_const<Container>& y)
  : base(y.base) {
}

/*! \relates const_iterator_to_const */
/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline bool
operator==(const iterator_to_const<Container>& x,
           const const_iterator_to_const<Container>& y) {
  return const_iterator_to_const<Container>(x).operator==(y);
}

/*! \relates const_iterator_to_const */
/*! @satisfies PPL-SPEC-001597 */
template <typename Container>
inline bool
operator!=(const iterator_to_const<Container>& x,
           const const_iterator_to_const<Container>& y) {
  return !(x == y);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_ITERATOR_TO_CONST_INLINES_HH)
