/* Pointset_Powerset class implementation: non-inline functions.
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
#include "Pointset_Powerset_defs.hh"
#include "Grid_defs.hh"
#include <utility>

namespace PPL = Parma_Polyhedra_Library;

template <>
void
PPL::Pointset_Powerset<PPL::NNC_Polyhedron>
::difference_assign(const Pointset_Powerset& y) {
  // Subtract each donor disjunct from the current uncovered pieces.
  // Replace each piece with the partition residues before processing the
  // next donor disjunct.
  if (space_dim != y.space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible dimensions.");
  }
  Pointset_Powerset& x = *this;
  using std::swap;
  // Ensure omega-reduction.
  x.omega_reduce();
  y.omega_reduce();
  Sequence new_sequence = x.sequence;
  {
    const_iterator yi = y.begin();
    for (const_iterator y_end = y.end(); yi != y_end; ++yi) {
      const NNC_Polyhedron& ph_yi = yi->pointset();
      Sequence tmp_sequence;
      {
        Sequence_const_iterator itr = new_sequence.begin();
        for (Sequence_const_iterator ns_end = new_sequence.end();
             itr != ns_end; ++itr) {
          const std::pair<NNC_Polyhedron, Pointset_Powerset<NNC_Polyhedron> >
            partition = linear_partition(ph_yi, itr->pointset());
          const Pointset_Powerset<NNC_Polyhedron>& residues = partition.second;
          // Append the contents of `residues' to `tmp_sequence'.
          (void) std::copy(residues.begin(), residues.end(), back_inserter(tmp_sequence));
        }
      }
      swap(tmp_sequence, new_sequence);
    }
  }
  swap(x.sequence, new_sequence);
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <>
bool
PPL::Pointset_Powerset<PPL::NNC_Polyhedron>
::geometrically_covers(const Pointset_Powerset& y) const {
  // Check each donor disjunct against the whole receiving union, allowing
  // several receiving disjuncts to cover one donor together.
  if (space_dim != y.space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible dimensions.");
  }
  const Pointset_Powerset& x = *this;
  {
    const_iterator yi = y.begin();
    for (const_iterator y_end = y.end(); yi != y_end; ++yi) {
      if (!check_containment(yi->pointset(), x)) {
        return false;
      }
    }
  }
  return true;
}

/*! \relates Parma_Polyhedra_Library::Pointset_Powerset */
bool
PPL::check_containment(const NNC_Polyhedron& ph,
                       const Pointset_Powerset<NNC_Polyhedron>& ps) {
  if (ph.space_dimension() != ps.space_dimension()) {
    throw std::invalid_argument("PPL::check_containment: incompatible dimensions.");
  }
  if (ph.is_empty()) {
    return true;
  }
  // tmp is the portion of ph not yet covered by processed disjuncts.
  Pointset_Powerset<NNC_Polyhedron> tmp(ph.space_dimension(), EMPTY);
  tmp.add_disjunct(ph);
  {
    Pointset_Powerset<NNC_Polyhedron>::const_iterator i = ps.begin();
    for (Pointset_Powerset<NNC_Polyhedron>::const_iterator ps_end = ps.end();
         i != ps_end; ++i) {
      const NNC_Polyhedron& pi = i->pointset();
      for (Pointset_Powerset<NNC_Polyhedron>::iterator
             j = tmp.begin(); j != tmp.end(); ) {
        const NNC_Polyhedron& pj = j->pointset();
        if (pi.contains(pj)) {
          j = tmp.drop_disjunct(j);
        }
        else {
          ++j;
        }
      }
      if (tmp.empty()) {
        return true;
      }
      else {
        Pointset_Powerset<NNC_Polyhedron> new_disjuncts(ph.space_dimension(),
                                                        EMPTY);
        for (Pointset_Powerset<NNC_Polyhedron>::iterator
               j = tmp.begin(); j != tmp.end(); ) {
          const NNC_Polyhedron& pj = j->pointset();
          if (pj.is_disjoint_from(pi)) {
            ++j;
          }
          else {
            const std::pair<NNC_Polyhedron, Pointset_Powerset<NNC_Polyhedron> >
              partition = linear_partition(pi, pj);
            new_disjuncts.upper_bound_assign(partition.second);
            j = tmp.drop_disjunct(j);
          }
        }
        tmp.upper_bound_assign(new_disjuncts);
      }
    }
  }
  return false;
}


namespace {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief Splits a grid at one congruence, reporting finite exact residue.

  Intersect gr with c and append residue grids to r. A disjoint cut appends
  the original grid exactly. For a nontrivial equality cut or a continuous
  value direction, keep the original as a sound residue enclosure and return
  false. Otherwise enumerate the other finite value-lattice cosets using
  the rational frequency and modulus. True certifies an exact finite split;
  gr always retains the computed intersection.

  @satisfies PPL-SPEC-001430
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
bool
approximate_partition_aux(const PPL::Congruence& c,
                          PPL::Grid& gr,
                          PPL::Pointset_Powerset<PPL::Grid>& r) {
  using namespace PPL;
  const Coefficient& c_modulus = c.modulus();
  const Grid gr_copy(gr);
  gr.add_congruence(c);
  if (gr.is_empty()) {
    r.add_disjunct(gr_copy);
    return true;
  }

  // When c is an equality, not satisfied by Grid gr
  // then add gr to the set r. There is no finite
  // partition in this case.
  if (c_modulus == 0) {
    const Congruence_System cgs = gr.congruences();
    const Congruence_System cgs_copy = gr_copy.congruences();
    if (cgs.num_equalities() != cgs_copy.num_equalities()) {
      r.add_disjunct(gr_copy);
      return false;
    }
    return true;
  }

  // The nonempty intersection proves that the donor value lattice meets
  // a multiple of the modulus. Its other classes are shifts by its frequency.
  Linear_Expression le(c.expression());
  PPL_DIRTY_TEMP_COEFFICIENT(freq_n);
  PPL_DIRTY_TEMP_COEFFICIENT(freq_d);
  PPL_DIRTY_TEMP_COEFFICIENT(val_n);
  PPL_DIRTY_TEMP_COEFFICIENT(val_d);
  if (!gr_copy.frequency(le, freq_n, freq_d, val_n, val_d)) {
    // A continuous value direction has no finite residue partition.
    r.add_disjunct(gr_copy);
    return false;
  }
  if (freq_n == 0) {
    return true;
  }
  PPL_DIRTY_TEMP_COEFFICIENT(scaled_modulus);
  scaled_modulus = c_modulus * freq_d;
  PPL_DIRTY_TEMP_COEFFICIENT(index);
  gcd_assign(index, freq_n, scaled_modulus);
  exact_div_assign(index, scaled_modulus, index);
  le *= freq_d;
  PPL_DIRTY_TEMP_COEFFICIENT(i);
  PPL_DIRTY_TEMP_COEFFICIENT(shift);
  shift = 0;
  for (i = 1; i < index; ++i) {
    shift += freq_n;
    Grid gr_tmp(gr_copy);
    gr_tmp.add_congruence((le - shift %= 0) / scaled_modulus);
    r.add_disjunct(gr_tmp);
  }
  return true;
}

} // namespace

/*! \relates Parma_Polyhedra_Library::Pointset_Powerset */
std::pair<PPL::Grid, PPL::Pointset_Powerset<PPL::Grid> >
PPL::approximate_partition(const Grid& p, const Grid& q,
                           bool& finite_partition) {
  using namespace PPL;
  finite_partition = true;
  Pointset_Powerset<Grid> r(p.space_dimension(), EMPTY);
  // Ensure that the congruence system of q is minimized
  // before copying and calling approximate_partition_aux().
  (void) q.minimized_congruences();
  Grid gr = q;
  const Congruence_System& p_congruences = p.congruences();
  for (const Congruence& current_congruence : std::as_const(p_congruences)) {
    if (!approximate_partition_aux(current_congruence, gr, r)) {
      // The remaining congruences still contribute to the intersection,
      // even when this congruence prevented a finite partition of the rest.
      gr.intersection_assign(p);
      // If the full intersection is empty, q itself is a finite partition.
      finite_partition = gr.is_empty();
      const Pointset_Powerset<Grid> s(q);
      return std::make_pair(gr, s);
    }
  }
  return std::make_pair(gr, r);
}

/*! \relates Parma_Polyhedra_Library::Pointset_Powerset */
bool
PPL::check_containment(const Grid& ph,
                       const Pointset_Powerset<Grid>& ps) {
  if (ph.space_dimension() != ps.space_dimension()) {
    throw std::invalid_argument("PPL::check_containment: incompatible dimensions.");
  }
  if (ph.is_empty()) {
    return true;
  }
  // Only certified finite residues replace a remaining uncovered grid.
  Pointset_Powerset<Grid> tmp(ph.space_dimension(), EMPTY);
  tmp.add_disjunct(ph);
  {
    Pointset_Powerset<Grid>::const_iterator i = ps.begin();
    for (Pointset_Powerset<Grid>::const_iterator ps_end = ps.end();
         i != ps_end; ++i) {
      const Grid& pi = i->pointset();
      for (Pointset_Powerset<Grid>::iterator
             j = tmp.begin(); j != tmp.end(); ) {
        const Grid& pj = j->pointset();
        if (pi.contains(pj)) {
          j = tmp.drop_disjunct(j);
        }
        else {
          ++j;
        }
      }
      if (tmp.empty()) {
        return true;
      }
      else {
        Pointset_Powerset<Grid> new_disjuncts(ph.space_dimension(),
                                                        EMPTY);
        for (Pointset_Powerset<Grid>::iterator
               j = tmp.begin(); j != tmp.end(); ) {
          const Grid& pj = j->pointset();
          if (pj.is_disjoint_from(pi)) {
            ++j;
          }
          else {
            bool finite_partition{};
            const std::pair<Grid, Pointset_Powerset<Grid> >
              partition = approximate_partition(pi, pj, finite_partition);

            // If there is a finite partition, then we add the new
            // disjuncts to the temporary set of disjuncts and drop pj.
            // If there is no finite partition, then by the
            // specification of approximate_partition(), we can
            // ignore checking the remaining temporary disjuncts as they
            // will all have the same lines and equalities and therefore
            // also not have a finite partition with respect to pi.
            if (!finite_partition) {
              break;
            }
            new_disjuncts.upper_bound_assign(partition.second);
            j = tmp.drop_disjunct(j);
          }
        }
        tmp.upper_bound_assign(new_disjuncts);
      }
    }
  }
  return false;
}

template <>
void
PPL::Pointset_Powerset<PPL::Grid>
::difference_assign(const Pointset_Powerset& y) {
  // Subtract each donor disjunct from the current uncovered pieces.
  // Replace each piece with the partition residues before processing the
  // next donor disjunct.
  if (space_dim != y.space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible dimensions.");
  }
  Pointset_Powerset& x = *this;
  using std::swap;
  // Ensure omega-reduction.
  x.omega_reduce();
  y.omega_reduce();
  Sequence new_sequence = x.sequence;
  {
    const_iterator yi = y.begin();
    for (const_iterator y_end = y.end(); yi != y_end; ++yi) {
      const Grid& gr_yi = yi->pointset();
      Sequence tmp_sequence;
      {
        Sequence_const_iterator itr = new_sequence.begin();
        for (Sequence_const_iterator ns_end = new_sequence.end();
             itr != ns_end; ++itr) {
          bool finite_partition{};
          const std::pair<Grid, Pointset_Powerset<Grid> > partition
            = approximate_partition(gr_yi, itr->pointset(), finite_partition);
          const Pointset_Powerset<Grid>& residues = partition.second;
          // Append the contents of `residues' to `tmp_sequence'.
          (void) std::copy(residues.begin(), residues.end(), back_inserter(tmp_sequence));
        }
      }
      swap(tmp_sequence, new_sequence);
    }
  }
  swap(x.sequence, new_sequence);
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <>
bool
PPL::Pointset_Powerset<PPL::Grid>
::geometrically_covers(const Pointset_Powerset& y) const {
  // Check each donor disjunct against the whole receiving union, allowing
  // several receiving disjuncts to cover one donor together.
  if (space_dim != y.space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible dimensions.");
  }
  const Pointset_Powerset& x = *this;
  {
    const_iterator yi = y.begin();
    for (const_iterator y_end = y.end(); yi != y_end; ++yi) {
      if (!check_containment(yi->pointset(), x)) {
        return false;
      }
    }
  }
  return true;
}

template <>
template <>
PPL::Pointset_Powerset<PPL::NNC_Polyhedron>
::Pointset_Powerset(const Pointset_Powerset<C_Polyhedron>& y,
                    Complexity_Class)
  : Base(), space_dim(y.space_dimension()) {
  if (space_dim > max_space_dimension()) {
    throw std::length_error("PPL::Pointset_Powerset: space dimension overflow.");
  }
  Pointset_Powerset& x = *this;
  {
    Pointset_Powerset<C_Polyhedron>::const_iterator i = y.begin();
    for (Pointset_Powerset<C_Polyhedron>::const_iterator y_end = y.end();
         i != y_end; ++i) {
      x.sequence.push_back(Determinate<NNC_Polyhedron>
                           (NNC_Polyhedron(i->pointset())));
    }
  }
  x.reduced = y.reduced;
  PPL_ASSERT_HEAVY(x.OK());
}

template <>
template <>
PPL::Pointset_Powerset<PPL::NNC_Polyhedron>
::Pointset_Powerset(const Pointset_Powerset<Grid>& y,
                    Complexity_Class)
  : Base(), space_dim(y.space_dimension()) {
  if (space_dim > max_space_dimension()) {
    throw std::length_error("PPL::Pointset_Powerset: space dimension overflow.");
  }
  Pointset_Powerset& x = *this;
  {
    Pointset_Powerset<Grid>::const_iterator i = y.begin();
    for (Pointset_Powerset<Grid>::const_iterator y_end = y.end(); i != y_end; ++i) {
      x.sequence.push_back(Determinate<NNC_Polyhedron>
                           (NNC_Polyhedron(i->pointset())));
    }
  }
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <>
template <>
PPL::Pointset_Powerset<PPL::C_Polyhedron>
::Pointset_Powerset(const Pointset_Powerset<NNC_Polyhedron>& y,
                    Complexity_Class)
  : Base(), space_dim(y.space_dimension()) {
  if (space_dim > max_space_dimension()) {
    throw std::length_error("PPL::Pointset_Powerset: space dimension overflow.");
  }
  Pointset_Powerset& x = *this;
  {
    Pointset_Powerset<NNC_Polyhedron>::const_iterator i = y.begin();
    for (Pointset_Powerset<NNC_Polyhedron>::const_iterator y_end = y.end();
         i != y_end; ++i) {
      x.sequence.push_back(Determinate<C_Polyhedron>
                           (C_Polyhedron(i->pointset())));
    }
  }

  // Note: this might be non-reduced even when `y' is known to be
  // omega-reduced, because the constructor of C_Polyhedron, by
  // enforcing topological closure, may have made different elements
  // comparable.
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}
