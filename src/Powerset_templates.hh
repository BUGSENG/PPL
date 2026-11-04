/* Powerset class implementation: non-inline template functions.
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

#ifndef PPL_POWERSET_TEMPLATES_HH
#define PPL_POWERSET_TEMPLATES_HH 1

#include "globals_defs.hh"
#include "assertions.hh"
#include <iostream>
#include <algorithm>

namespace Parma_Polyhedra_Library {

template <typename D>
void
Powerset<D>::collapse(const Sequence_iterator sink) {
  // Collapse the suffix into the selected upper-bound sink, then remove
  // earlier disjuncts subsumed by its enlarged value.
  PPL_ASSERT(sink != sequence.end());
  D& d = *sink;
  iterator x_sink = sink;
  iterator next_x_sink = x_sink;
  ++next_x_sink;
  iterator x_end = end();
  for (const_iterator xi = next_x_sink; xi != x_end; ++xi) {
    d.upper_bound_assign(*xi);
  }
  // Drop the surplus disjuncts.
  drop_disjuncts(next_x_sink, x_end);

  // Ensure omega-reduction.
  for (iterator xi = begin(); xi != x_sink; ) {
    if (xi->definitely_entails(d)) {
      xi = drop_disjunct(xi);
    }
    else {
      ++xi;
    }
  }

  PPL_ASSERT_HEAVY(OK());
}

template <typename D>
void
Powerset<D>::omega_reduce() const {
  if (reduced) {
    return;
  }
  Powerset& x = const_cast<Powerset&>(*this);
  // First remove all bottom elements.
  {
    iterator xi = x.begin();
    for (iterator x_end = x.end(); xi != x_end; ) {
      if (xi->is_bottom()) {
        xi = x.drop_disjunct(xi);
      }
      else {
        ++xi;
      }
    }
  }
  // Then remove non-maximal elements.
  for (iterator xi = x.begin(); xi != x.end(); ) {
    const D& xv = *xi;
    bool dropping_xi = false;
    for (iterator yi = x.begin(); yi != x.end(); ) {
      if (xi == yi) {
        ++yi;
      }
      else {
        const D& yv = *yi;
        if (yv.definitely_entails(xv)) {
          yi = x.drop_disjunct(yi);
        }
        else if (xv.definitely_entails(yv)) {
          dropping_xi = true;
          break;
        }
        else {
          ++yi;
        }
      }
    }
    if (dropping_xi) {
      xi = x.drop_disjunct(xi);
    }
    else {
      ++xi;
    }
    if (abandon_expensive_computations != nullptr && xi != x.end()) {
      maybe_abandon();
    }
  }
  reduced = true;
  PPL_ASSERT_HEAVY(OK());
}

template <typename D>
void
Powerset<D>::collapse(const unsigned max_disjuncts) {
  PPL_ASSERT(max_disjuncts > 0);
  // Omega-reduce before counting the number of disjuncts.
  omega_reduce();
  size_type n = size();
  if (n > max_disjuncts) {
    // Let `i' point to the last disjunct that will survive.
    iterator i = begin();
    std::advance(i, max_disjuncts-1);
    // This disjunct will be assigned an upper-bound of itself and of
    // all the disjuncts that follow.
    collapse(i.base);
  }
  PPL_ASSERT_HEAVY(OK());
  PPL_ASSERT(is_omega_reduced());
}

template <typename D>
bool
Powerset<D>::check_omega_reduced() const {
  // Check the omega-reduction certificate against actual disjuncts:
  // a reduced sequence contains neither bottom elements nor a pair
  // related by the domain's definite entailment test.
  {
    const_iterator x_begin = begin();
    const_iterator x_end = end();
    for (const_iterator xi = x_begin; xi != x_end; ++xi) {
      const D& xv = *xi;
      if (xv.is_bottom()) {
        return false;
      }
      for (const_iterator yi = x_begin; yi != x_end; ++yi) {
        if (xi == yi) {
          continue;
        }
        const D& yv = *yi;
        if (xv.definitely_entails(yv) || yv.definitely_entails(xv)) {
          return false;
        }
      }
    }
  }
  return true;
}

template <typename D>
bool
Powerset<D>::is_omega_reduced() const {
  if (!reduced && check_omega_reduced()) {
    reduced = true;
  }
  return reduced;
}

template <typename D>
typename Powerset<D>::iterator
Powerset<D>::add_non_bottom_disjunct_preserve_reduction(const D& d,
                                                        iterator first,
                                                        iterator last) {
  // Discard the candidate when a retained disjunct subsumes it; erase
  // retained elements subsumed by the candidate. Preserve the caller's
  // range boundary while those erasures move the first iterator.
  PPL_ASSERT_HEAVY(!d.is_bottom());
  for (iterator xi = first; xi != last; ) {
    const D& xv = *xi;
    if (d.definitely_entails(xv)) {
      return first;
    }
    else if (xv.definitely_entails(d)) {
      if (xi == first) {
        ++first;
      }
      xi = drop_disjunct(xi);
    }
    else {
      ++xi;
    }
  }
  sequence.push_back(d);
  PPL_ASSERT_HEAVY(OK());
  return first;
}

template <typename D>
bool
Powerset<D>::definitely_entails(const Powerset& y) const {
  // For every source disjunct, seek one target disjunct that it definitely
  // entails. An undecidable base test cannot certify powerset entailment.
  const Powerset<D>& x = *this;
  bool found = true;
  {
    const_iterator xi = x.begin();
    for (const_iterator x_end = x.end(); found && xi != x_end; ++xi) {
      found = false;
      {
        const_iterator yi = y.begin();
        for (const_iterator y_end = y.end(); !found && yi != y_end; ++yi) {
          found = (*xi).definitely_entails(*yi);
        }
      }
    }
  }
  return found;
}

/*! \relates Powerset */
template <typename D>
bool
operator==(const Powerset<D>& x, const Powerset<D>& y) {
  // Match disjuncts without regard to sequence order, removing each
  // matched element from a copy so duplicate multiplicities are respected.
  x.omega_reduce();
  y.omega_reduce();
  if (x.size() != y.size()) {
    return false;
  }
  // Take a copy of `y' and work with it.
  Powerset<D> z = y;
  {
    typename Powerset<D>::const_iterator xi = x.begin();
    for (typename Powerset<D>::const_iterator x_end = x.end(); xi != x_end; ++xi) {
      typename Powerset<D>::iterator zi = z.begin();
      typename Powerset<D>::iterator z_end = z.end();
      zi = std::find(zi, z_end, *xi);
      if (zi == z_end) {
        return false;
      }
      else {
        z.drop_disjunct(zi);
      }
    }
  }
  return true;
}

template <typename D>
template <typename Binary_Operator_Assign>
void
Powerset<D>::pairwise_apply_assign(const Powerset& y,
                                   Binary_Operator_Assign op_assign) {
  // Ensure omega-reduction here, since what follows has quadratic complexity.
  omega_reduce();
  y.omega_reduce();
  Sequence new_sequence;
  {
    const_iterator xi = begin();
    const_iterator x_end = end();
    const_iterator y_begin = y.begin();
    for (const_iterator y_end = y.end(); xi != x_end; ++xi) {
      for (const_iterator yi = y_begin; yi != y_end; ++yi) {
        D zi = *xi;
        op_assign(zi, *yi);
        if (!zi.is_bottom()) {
          new_sequence.push_back(zi);
        }
      }
    }
  }
  // Put the new sequence in place.
  std::swap(sequence, new_sequence);
  reduced = false;
  PPL_ASSERT_HEAVY(OK());
}

template <typename D>
void
Powerset<D>::least_upper_bound_assign(const Powerset& y) {
  // Ensure omega-reduction here, since what follows has quadratic complexity.
  omega_reduce();
  y.omega_reduce();
  iterator old_begin = begin();
  iterator old_end = end();
  {
    const_iterator i = y.begin();
    for (const_iterator y_end = y.end(); i != y_end; ++i) {
      old_begin = add_non_bottom_disjunct_preserve_reduction(*i,
                                                             old_begin,
                                                             old_end);
    }
  }
  PPL_ASSERT_HEAVY(OK());
}

namespace IO_Operators {

/*! \relates Parma_Polyhedra_Library::Powerset */
template <typename D>
std::ostream&
operator<<(std::ostream& s, const Powerset<D>& x) {
  // Use Boolean tokens for bottom and top; otherwise print the retained
  // disjunct values separated in their current sequence order.
  if (x.is_bottom()) {
    s << "false";
  }
  else if (x.is_top()) {
    s << "true";
  }
  else {
    {
      typename Powerset<D>::const_iterator i = x.begin();
      for (typename Powerset<D>::const_iterator x_end = x.end(); i != x_end; ) {
        s << "{ " << *i << " }";
        ++i;
        if (i != x_end) {
          s << ", ";
        }
      }
    }
  }
  return s;
}

} // namespace IO_Operators

template <typename D>
memory_size_type
Powerset<D>::external_memory_in_bytes() const {
  memory_size_type bytes = 0;
  {
    const_iterator xi = begin();
    for (const_iterator x_end = end(); xi != x_end; ++xi) {
      bytes += xi->total_memory_in_bytes();
      // We assume there is at least a forward and a backward link, and
      // that the pointers implementing them are at least the size of
      // pointers to `D'.
      bytes += 2*sizeof(D*);
    }
  }
  return bytes;
}

template <typename D>
bool
Powerset<D>::OK(const bool disallow_bottom) const {
  // Check each disjunct's invariants and the requested bottom-element
  // policy, then verify any asserted omega-reduction certificate.
  {
    const_iterator xi = begin();
    for (const_iterator x_end = end(); xi != x_end; ++xi) {
      if (!xi->OK()) {
        return false;
      }
      if (disallow_bottom && xi->is_bottom()) {
#ifndef NDEBUG
        std::cerr << "Bottom element in powerset!"
                  << std::endl;
#endif
        return false;
      }
    }
  }
  if (reduced && !check_omega_reduced()) {
#ifndef NDEBUG
    std::cerr << "Powerset claims to be reduced, but it is not!"
              << std::endl;
#endif
    return false;
  }
  return true;
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_POWERSET_TEMPLATES_HH)
