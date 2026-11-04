/* OR_Matrix class implementation: non-inline template functions.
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

#ifndef PPL_OR_MATRIX_TEMPLATES_HH
#define PPL_OR_MATRIX_TEMPLATES_HH 1

#include <iostream>

namespace Parma_Polyhedra_Library {

/*! \brief Counts retained backing capacity and live coefficient payload.
    @satisfies PPL-SPEC-000794
*/
template <typename T>
memory_size_type
OR_Matrix<T>::external_memory_in_bytes() const{
  return vec.external_memory_in_bytes(
#if PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
      vec_capacity
#else
      std::max(vec_capacity, dimension_type(1))
#endif
  );
}

template <typename T>
bool
OR_Matrix<T>::OK() const {
#ifndef NDEBUG
  using std::endl;
  using std::cerr;
#endif
  // The right number of cells should be in use.
  const dimension_type dim = space_dimension();
  if (vec.size() != 2*dim*(dim + 1)) {
#ifndef NDEBUG
    cerr << "OR_Matrix has a wrong number of cells:\n"
         << "vec.size() is " << vec.size()
         << ", expected size is " << (2*dim*(dim+1)) << "!\n";
#endif
    return false;
  }

  // The underlying DB_Row should be OK.
  if (!vec.OK(vec.size(), vec_capacity)) {
    return false;
  }

  // All checks passed.
  return true;
}

template <typename T>
void
OR_Matrix<T>::ascii_dump(std::ostream& s) const {
  // Write the matrix dimension followed by physical row-major bound
  // tokens. This is the serialized representation, including infinite bounds.
  const OR_Matrix<T>& x = *this;
  const char separator = ' ';
  dimension_type space = x.space_dimension();
  s << space << separator << "\n";
  {
    const_row_iterator i = x.row_begin();
    for (const_row_iterator x_row_end = x.row_end(); i != x_row_end; ++i) {
      const_row_reference_type r = *i;
      dimension_type rs = i.row_size();
      for (dimension_type j = 0; j < rs; ++j) {
        using namespace IO_Operators;
        s << r[j] << separator;
      }
      s << "\n";
    }
  }
}

PPL_OUTPUT_TEMPLATE_DEFINITIONS(T, OR_Matrix<T>)

template <typename T>
bool
OR_Matrix<T>::ascii_load(std::istream& s) {
  // Read the serialized shape before replacing the retained coefficients.
  // A failed extraction can leave a partially loaded object; this operation
  // does not promise rollback to the previous value.
  dimension_type space;
  if (!(s >> space) || (space > max_num_rows()/2)) {
    return false;
  }
  resize_no_copy(space);
  {
    row_iterator i = row_begin();
    for (row_iterator this_row_end = row_end(); i != this_row_end; ++i) {
      row_reference_type r_i = *i;
      const dimension_type rs = i.row_size();
      for (dimension_type j = 0; j < rs; ++j) {
        Result r = input(r_i[j], s, ROUND_CHECK);
        if ((result_relation(r) != VR_EQ) || is_minus_infinity(r_i[j])) {
          return false;
        }
      }
    }
  }
  PPL_ASSERT(OK());
  return true;
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \relates Parma_Polyhedra_Library::OR_Matrix */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename T>
std::ostream&
IO_Operators::operator<<(std::ostream& s, const OR_Matrix<T>& m) {
  // Print the stored matrix rows in physical order for inspection,
  // returning the supplied stream so ordinary stream chaining is preserved.
  {
    typename OR_Matrix<T>::const_row_iterator m_iter = m.row_begin();
    for (typename OR_Matrix<T>::const_row_iterator m_end = m.row_end();
         m_iter != m_end; ++m_iter) {
      typename OR_Matrix<T>::const_row_reference_type r_m = *m_iter;
      const dimension_type mr_size = m_iter.row_size();
      for (dimension_type j = 0; j < mr_size; ++j) {
        s << r_m[j] << " ";
      }
      s << "\n";
    }
  }
  return s;
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_OR_MATRIX_TEMPLATES_HH)
