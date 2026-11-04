/* Variables_Set class implementation (non-inline functions).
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

#include "ppl-config.h"
#include "Variables_Set_defs.hh"
#include <iostream>

namespace PPL = Parma_Polyhedra_Library;

PPL::Variables_Set::Variables_Set(const Variable v, const Variable w)
  : Base() {
  {
    dimension_type d = v.id();
    for (dimension_type last = w.id(); d <= last; ++d) {
      (void) insert(d);
    }
  }
}

bool
PPL::Variables_Set::OK() const {
  // Validate every raw variable identifier against the exclusive upper bound;
  // a set's ordering alone does not establish that its members are valid variables.
  {
    const_iterator i = begin();
    for (const_iterator set_end = end(); i != set_end; ++i) {
      if (*i >= Variable::max_space_dimension()) {
        return false;
      }
    }
  }
  return true;
}

/*! \brief Writes selected variables in increasing index order inside braces.

  Require coordinate-valid indices and an initialized, callable Variable
  formatter. Return the supplied stream without adding a newline or flush.
  Formatter and stream failures can leave partial output.

  \relates Parma_Polyhedra_Library::Variables_Set
*/
std::ostream&
PPL::IO_Operators::operator<<(std::ostream& s, const Variables_Set& vs) {
  s << '{';
  {
    Variables_Set::const_iterator i = vs.begin();
    for (Variables_Set::const_iterator vs_end = vs.end(); i != vs_end; ) {
      s << ' ' << Variable(*i);
      ++i;
      if (i != vs_end) {
        s << ',';
      }
    }
  }
  s << " }";
  return s;
}

/*!
  @satisfies PPL-SPEC-000027 */
void
PPL::Variables_Set::ascii_dump(std::ostream& s) const {
  // Write the count and raw identifiers, bypassing the active Variable-name
  // formatter so the record retains a stable numeric representation.
  const dimension_type variables_set_size = size();
  s << "\nvariables( " << variables_set_size << " )\n";
  {
    Variables_Set::const_iterator i = begin();
    for (Variables_Set::const_iterator i_end = end(); i != i_end; ++i) {
      s << *i << " ";
    }
  }
}

/*! \fn void Parma_Polyhedra_Library::Variables_Set::ascii_dump() const
  @satisfies PPL-SPEC-000027
*/
/*! \fn void Parma_Polyhedra_Library::Variables_Set::print() const
  @satisfies PPL-SPEC-000026
*/
PPL_OUTPUT_DEFINITIONS(Variables_Set)

bool
PPL::Variables_Set::ascii_load(std::istream& s) {
  // Read the framed raw-index sequence into a cleared set. Duplicate indices
  // collapse naturally, and malformed input may leave only the accepted prefix.
  clear();
  std::string str;
  if (!(s >> str) || (str != "variables(")) {
    return false;
  }

  dimension_type size{};

  if (!(s >> size)) {
    return false;
  }

  if (!(s >> str) || (str != ")")) {
    return false;
  }

  for (dimension_type i = 0; i < size; ++i) {
    dimension_type variable_value{};
    if (!(s >> variable_value)) {
      return false;
    }
    (void) insert(variable_value);
  }
  return true;
}
