dnl  -*- C++ -*-
m4_divert(-1)

This m4 file contains the program code for generating the
files ppl_prolog_DOMAIN.cc for each interface domain DOMAIN
in ppl_interface instantiations.m4.

dnl Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
dnl Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
dnl
dnl This file is part of the Parma Polyhedra Library (PPL).
dnl
dnl The PPL is free software; you can redistribute it and/or modify it
dnl under the terms of the GNU Affero General Public License as published by
dnl the Free Software Foundation; version 3 of the License only.
dnl
dnl The PPL is distributed in the hope that it will be useful, but WITHOUT
dnl ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
dnl FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
dnl License for more details.
dnl
dnl You should have received a copy of the GNU Affero General Public License
dnl along with this program; if not, see <https://www.gnu.org/licenses/>.
dnl
dnl For the most up-to-date information see the Parma Polyhedra Library
dnl site: http://bugseng.com/products/ppl/ .

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension_code',
`extern "C" Prolog_foreign_return_type
ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension(Prolog_term_ref t_nd,
                                               Prolog_term_ref t_uoe,
                                               Prolog_term_ref t_ph) {
  static const char* where = "ppl_new_@TOPOLOGY@@CLASS@_from_space_dimension/3";
  try {
    Prolog_Interface_Lock interface_lock;
    @TOPOLOGY@@CPP_CLASS@* ph;
    Prolog_atom uoe = term_to_universe_or_empty(t_uoe, where);

    if (uoe == a_empty) {
      ph = new @TOPOLOGY@@CPP_CLASS@(term_to_unsigned<dimension_type>(t_nd,
                                                                      where),
                                     EMPTY);
    }
    else {
      ph = new @TOPOLOGY@@CPP_CLASS@(term_to_unsigned<dimension_type>(t_nd,
                                                                      where),
                                     UNIVERSE);
    }
    if (unify_new_prolog_domain(t_ph, ph))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

  m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_code',
`extern "C" Prolog_foreign_return_type
ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@
(Prolog_term_ref t_ph_source, Prolog_term_ref t_ph)
{
  static const char* where
    = "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @TOPOLOGY@@CPP_CLASS@* ph;
    const @B_FRIEND@* const ph_source
      = static_cast<const @B_FRIEND@*>
        (term_to_domain<@B_FRIEND@ >(t_ph_source, where));
    prepare_prolog_domains(0, false, {t_ph_source}, where);

    ph = new @TOPOLOGY@@CPP_CLASS@(*ph_source);
    if (unify_new_prolog_domain(t_ph, ph))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

  m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity_code',
`extern "C" Prolog_foreign_return_type
ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity(
                     Prolog_term_ref t_ph_source,
                     Prolog_term_ref t_ph,
                     Prolog_term_ref t_cc)
{
  static const char* where =
                   "ppl_new_@TOPOLOGY@@CLASS@_from_@FRIEND@_with_complexity/3";
  try {
    Prolog_Interface_Lock interface_lock;
    @TOPOLOGY@@CPP_CLASS@* ph;
    const @B_FRIEND@* ph_source
        = static_cast<const @B_FRIEND@*>
        (term_to_domain<@B_FRIEND@ >(t_ph_source, where));

    Prolog_atom p_cc = term_to_complexity_class(t_cc, where);
    Complexity_Class cc;
    if (p_cc == a_polynomial)
      cc = POLYNOMIAL_COMPLEXITY;
    else if (p_cc == a_simplex)
      cc = SIMPLEX_COMPLEXITY;
    else
      cc = ANY_COMPLEXITY;
    prepare_prolog_domains(0, false, {t_ph_source}, where);

    ph = new @TOPOLOGY@@CPP_CLASS@(*ph_source, cc);

    if (unify_new_prolog_domain(t_ph, ph))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s_code',
  `extern "C" Prolog_foreign_return_type
  ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s(Prolog_term_ref t_clist,
                                                    Prolog_term_ref t_ph)
{
  static const char* where =
    "ppl_new_@TOPOLOGY@@CLASS@_from_@BUILD_REPRESENT@s/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @!BUILD_REPRESENT@_System cs;
    Prolog_term_ref c = Prolog_new_term_ref();

    Prolog_term_ref t_clist_tail = Prolog_new_term_ref();
    Prolog_put_term(t_clist_tail, t_clist);
    while (Prolog_is_cons(t_clist_tail)) {
      Prolog_get_cons(t_clist_tail, c, t_clist_tail);
      cs.insert(build_@BUILD_REPRESENT@(c, where));
    }

    // Check the list is properly terminated.
    check_nil_terminating(t_clist_tail, where);

    @TOPOLOGY@@CPP_CLASS@* ph;
    ph = new @TOPOLOGY@@CPP_CLASS@(cs@RECYCLE@);
    if (unify_new_prolog_domain(t_ph, ph))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

  m4_define(`ppl_@CLASS@_swap_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_swap(Prolog_term_ref t_lhs, Prolog_term_ref t_rhs) {
  static const char* where = "ppl_@CLASS@_swap/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    prepare_prolog_domains(3, false, {t_lhs, t_rhs}, where);
    swap(*lhs, *rhs);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_delete_@CLASS@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_delete_@CLASS@(Prolog_term_ref t_ph) {
  static const char* where = "ppl_delete_@CLASS@/1";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);
    (void) ph;
    erase_prolog_domain(t_ph, where);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@DIMENSION@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@DIMENSION@(Prolog_term_ref t_ph, Prolog_term_ref t_sd) {
  static const char* where = "ppl_@CLASS@_@DIMENSION@/2";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(0, std::strcmp("@DIMENSION@", "space_dimension") == 0, {t_ph}, where);
    if (unify_ulong(t_sd, ph->@DIMENSION@()))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_get_@CLASS_REPRESENT@s_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_get_@CLASS_REPRESENT@s(Prolog_term_ref t_ph,
                                   Prolog_term_ref t_glist) {
  static const char* where = "ppl_@CLASS@_get_@CLASS_REPRESENT@s/2";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* const ph
      = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    Prolog_term_ref tail = Prolog_new_term_ref();
    Prolog_put_nil(tail);
    prepare_prolog_domains(0, false, {t_ph}, where);
    const @!CLASS_REPRESENT@_System& gs = ph->@CLASS_REPRESENT@s();
    for (@!CLASS_REPRESENT@_System::const_iterator i = gs.begin(),
           gs_end = gs.end(); i != gs_end; ++i)
      Prolog_construct_cons(tail, @CLASS_REPRESENT@_term(*i), tail);

    if (Prolog_unify(t_glist, tail))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s(Prolog_term_ref t_ph,
                                             Prolog_term_ref t_glist) {
  static const char* where = "ppl_@CLASS@_get_minimized_@CLASS_REPRESENT@s/2";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* const ph
      = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    Prolog_term_ref tail = Prolog_new_term_ref();
    Prolog_put_nil(tail);
    prepare_prolog_domains(0, false, {t_ph}, where);
    const @!CLASS_REPRESENT@_System& gs = ph->minimized_@CLASS_REPRESENT@s();
    for (@!CLASS_REPRESENT@_System::const_iterator i = gs.begin(),
           gs_end = gs.end(); i != gs_end; ++i)
      Prolog_construct_cons(tail, @CLASS_REPRESENT@_term(*i), tail);

    if (Prolog_unify(t_glist, tail))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@BEGINEND@_iterator_code',
`extern "C" Prolog_foreign_return_type
ppl_@CLASS@_@BEGINEND@_iterator(Prolog_term_ref t_pps, Prolog_term_ref t_it) {
  static const char* where = "ppl_@CLASS@_@BEGINEND@_iterator/2";
  try {
    Prolog_Interface_Lock interface_lock;
    auto* pps = term_to_domain<@CPP_CLASS@>(t_pps, where);
    auto owner = prolog_domain_reference(t_pps, where);
    if (unify_new_prolog_iterator(t_it, owner.owner,
          std::make_unique<@CPP_CLASS@::iterator>(pps->@BEGINEND@())))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_new_@CLASS@_iterator_from_iterator_code',
`extern "C" Prolog_foreign_return_type
ppl_new_@CLASS@_iterator_from_iterator(Prolog_term_ref t_source, Prolog_term_ref t_it) {
  static const char* where = "ppl_new_@CLASS@_iterator_from_iterator/2";
  try {
    Prolog_Interface_Lock interface_lock;
    auto* source = term_to_iterator<@CPP_CLASS@::iterator>(t_source, where);
    auto id = prolog_iterator_id(t_source, where);
    if (unify_new_prolog_iterator(t_it, domain_registry.iterator_owner_id(id),
          std::make_unique<@CPP_CLASS@::iterator>(*source)))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_delete_@CLASS@_iterator_code',
`extern "C" Prolog_foreign_return_type
ppl_delete_@CLASS@_iterator(Prolog_term_ref t_it) {
  static const char* where = "ppl_delete_@CLASS@_iterator/1";
  try {
    Prolog_Interface_Lock interface_lock;
    domain_registry.erase_iterator<@CPP_CLASS@::iterator>(
      prolog_iterator_id(t_it, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@INCDEC@_iterator_code',
`extern "C" Prolog_foreign_return_type
ppl_@CLASS@_@INCDEC@_iterator(Prolog_term_ref t_it) {
  static const char* where = "ppl_@CLASS@_@INCDEC@_iterator/1";
  try {
    Prolog_Interface_Lock interface_lock;
    auto* it = term_to_iterator<@CPP_CLASS@::iterator>(t_it, where);
    auto* owner = prolog_iterator_owner<@CPP_CLASS@>(t_it, where);
    if ((std::strcmp("@INCDEC@", "increment") == 0 && *it == owner->end())
        || (std::strcmp("@INCDEC@", "decrement") == 0 && *it == owner->begin()))
      throw std::invalid_argument("Cannot move iterator past its boundary.");
    @B_INCDEC@(*it);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_iterator_equals_iterator_code',
`extern "C" Prolog_foreign_return_type
ppl_@CLASS@_iterator_equals_iterator(Prolog_term_ref t_it1, Prolog_term_ref t_it2) {
  static const char* where = "ppl_@CLASS@_iterator_equals_iterator/2";
  try {
    Prolog_Interface_Lock interface_lock;
    auto* first = term_to_iterator<@CPP_CLASS@::iterator>(t_it1, where);
    auto* second = term_to_iterator<@CPP_CLASS@::iterator>(t_it2, where);
    if (domain_registry.iterator_owner_id(prolog_iterator_id(t_it1, where))
        != domain_registry.iterator_owner_id(prolog_iterator_id(t_it2, where)))
      throw std::invalid_argument("Iterators belong to different powersets.");
    return *first == *second ? PROLOG_SUCCESS : PROLOG_FAILURE;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_get_disjunct_code',
`extern "C" Prolog_foreign_return_type
ppl_@CLASS@_get_disjunct(Prolog_term_ref t_it, Prolog_term_ref t_disj) {
  static const char* where = "ppl_@CLASS@_get_disjunct/2";
  try {
    Prolog_Interface_Lock interface_lock;
    auto* it = term_to_iterator<@CPP_CLASS@::iterator>(t_it, where);
    auto* owner = prolog_iterator_owner<@CPP_CLASS@>(t_it, where);
    if (*it == owner->end())
      throw std::invalid_argument("Cannot dereference an end iterator.");
    if (unify_prolog_disjunct(t_disj,
          domain_registry.iterator_owner_id(prolog_iterator_id(t_it, where)),
          &((*it)->pointset())))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_drop_disjunct_code',
`extern "C" Prolog_foreign_return_type
ppl_@CLASS@_drop_disjunct(Prolog_term_ref t_pps, Prolog_term_ref t_it) {
  static const char* where = "ppl_@CLASS@_drop_disjunct/2";
  try {
    Prolog_Interface_Lock interface_lock;
    auto* pps = term_to_domain<@CPP_CLASS@>(t_pps, where);
    auto* it = term_to_iterator<@CPP_CLASS@::iterator>(t_it, where);
    require_prolog_iterator_owner(t_it, t_pps, where);
    if (*it == pps->end())
      throw std::invalid_argument("Cannot drop an end iterator.");
    prepare_prolog_domains(1, false, {t_pps}, where);
    *it = pps->drop_disjunct(*it);
    domain_registry.refresh_iterator<@CPP_CLASS@::iterator>(
      prolog_iterator_id(t_it, where), prolog_domain_reference(t_pps, where).owner);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_drop_disjuncts_code',
`extern "C" Prolog_foreign_return_type
ppl_@CLASS@_drop_disjuncts(Prolog_term_ref t_pps, Prolog_term_ref t_it1, Prolog_term_ref t_it2) {
  static const char* where = "ppl_@CLASS@_drop_disjuncts/3";
  try {
    Prolog_Interface_Lock interface_lock;
    auto* pps = term_to_domain<@CPP_CLASS@>(t_pps, where);
    auto* first = term_to_iterator<@CPP_CLASS@::iterator>(t_it1, where);
    auto* last = term_to_iterator<@CPP_CLASS@::iterator>(t_it2, where);
    require_prolog_iterator_owner(t_it1, t_pps, where);
    require_prolog_iterator_owner(t_it2, t_pps, where);
    auto scan = *first;
    while (scan != *last && scan != pps->end()) ++scan;
    if (scan != *last) throw std::invalid_argument("Invalid iterator range.");
    prepare_prolog_domains(1, false, {t_pps}, where);
    pps->drop_disjuncts(*first, *last);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_add_disjunct_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_add_disjunct(Prolog_term_ref t_ph, Prolog_term_ref t_d) {
  static const char* where = "ppl_@CLASS@_add_disjunct/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    @DISJUNCT_TOPOLOGY@@A_DISJUNCT@* d =
      static_cast<@DISJUNCT_TOPOLOGY@@A_DISJUNCT@*>
      (term_to_domain<@DISJUNCT_TOPOLOGY@@A_DISJUNCT@ >(t_d, where));

    prepare_prolog_domains(1, false, {t_ph, t_d}, where);
    ph->add_disjunct(*d);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_linear_@PARTITION@_code',
`dnl
extern "C" Prolog_foreign_return_type
ppl_@CLASS@_linear_@PARTITION@(Prolog_term_ref t_ph,
                             Prolog_term_ref t_qh,
                             Prolog_term_ref t_inters,
                             Prolog_term_ref t_pset) {
  try {
    Prolog_Interface_Lock interface_lock;
    static const char* where = "ppl_@CLASS@_linear_partition/4";
`m4_ifelse(m4_current_interface, `Polyhedron',
  `m4_linear_partition_for_polyhedron_domains',
           `m4_linear_partition_for_non_polyhedron_domains')'
  }
  CATCH_ALL;
}

')

m4_define(`m4_linear_partition_for_polyhedron_domains',
`    const Polyhedron* xph = term_to_domain<Polyhedron>(t_ph, where);
    if (Interfaces::is_necessarily_closed_for_interfaces(*xph)) {
      const C_Polyhedron* ph = term_to_domain<C_Polyhedron>(t_ph, where);
      const C_Polyhedron* qh = term_to_domain<C_Polyhedron>(t_qh, where);
      prepare_prolog_domains(0, false, {t_ph, t_qh}, where);

      std::pair<C_Polyhedron|COMMA| Pointset_Powerset<NNC_Polyhedron> >
        r = linear_partition(*ph, *qh);
      if (unify_new_prolog_domain_pair(t_inters, t_pset, r))
        return PROLOG_SUCCESS;
    }
    else {
      const NNC_Polyhedron* ph = term_to_domain<NNC_Polyhedron>(t_ph, where);
      const NNC_Polyhedron* qh = term_to_domain<NNC_Polyhedron>(t_qh, where);
      prepare_prolog_domains(0, false, {t_ph, t_qh}, where);

      std::pair<NNC_Polyhedron|COMMA| Pointset_Powerset<NNC_Polyhedron> >
        r = linear_partition(*ph, *qh);
      if (unify_new_prolog_domain_pair(t_inters, t_pset, r))
        return PROLOG_SUCCESS;
    }
')

m4_define(`m4_linear_partition_for_non_polyhedron_domains',
`  const @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);
  const @CPP_CLASS@* qh = term_to_domain<@CPP_CLASS@ >(t_qh, where);
  prepare_prolog_domains(0, false, {t_ph, t_qh}, where);

  std::pair<@CPP_CLASS@|COMMA| Pointset_Powerset<NNC_Polyhedron> >
    r = linear_partition(*ph, *qh);
  if (unify_new_prolog_domain_pair(t_inters, t_pset, r))
    return PROLOG_SUCCESS;
')

m4_define(`ppl_@CLASS@_approximate_@PARTITION@_code',
  `dnl
  extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_approximate_@PARTITION@(Prolog_term_ref t_ph,
                                    Prolog_term_ref t_qh,
                                    Prolog_term_ref t_finite,
                                    Prolog_term_ref t_inters,
                                    Prolog_term_ref t_pset) {
  static const char* where = "ppl_@CLASS@_approximate_partition/5";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CLASS@* ph =
      term_to_domain<@CLASS@ >(t_ph, where);

    const @CLASS@* qh =
      term_to_domain<@CLASS@ >(t_qh, where);

    bool finite;
    prepare_prolog_domains(0, false, {t_ph, t_qh}, where);

    std::pair<@CLASS@|COMMA| Pointset_Powerset<Grid> > r =
      approximate_partition(*ph, *qh, finite);

    Prolog_term_ref t_b = Prolog_new_term_ref();
    Prolog_atom a = (finite ? a_true : a_false);
    Prolog_put_atom(t_b, a);

    if (Prolog_unify(t_finite, t_b)
        && unify_new_prolog_domain_pair(t_inters, t_pset, r))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_relation_with_@RELATION_REPRESENT@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_relation_with_@RELATION_REPRESENT@(Prolog_term_ref t_ph,
                                                 Prolog_term_ref t_c,
                                                 Prolog_term_ref t_r) {
  static const char* where =
    "ppl_@CLASS@_relation_with_@RELATION_REPRESENT@/3";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

prepare_prolog_domains(0, false, {t_ph}, where);
relation_with_@RELATION_REPRESENT@_code
      if (Prolog_unify(t_r, tail))
        return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`relation_with_constraint_code', `
  Poly_Con_Relation r = ph->relation_with(build_constraint(t_c, where));

  Prolog_term_ref tail = Prolog_new_term_ref();
  Prolog_put_nil(tail);
  while (r != Poly_Con_Relation::nothing()) {
    if (r.implies(Poly_Con_Relation::is_disjoint())) {
      Prolog_term_ref t_dis = Prolog_new_term_ref();
      Prolog_put_atom(t_dis, a_is_disjoint);
      Prolog_construct_cons(tail, t_dis, tail);
      r = r - Poly_Con_Relation::is_disjoint();
    }
    else if (r.implies(Poly_Con_Relation::strictly_intersects())) {
      Prolog_term_ref t_sin = Prolog_new_term_ref();
      Prolog_put_atom(t_sin, a_strictly_intersects);
      Prolog_construct_cons(tail, t_sin, tail);
      r = r - Poly_Con_Relation::strictly_intersects();
    }
    else if (r.implies(Poly_Con_Relation::is_included())) {
      Prolog_term_ref t_inc = Prolog_new_term_ref();
      Prolog_put_atom(t_inc, a_is_included);
      Prolog_construct_cons(tail, t_inc, tail);
      r = r - Poly_Con_Relation::is_included();
    }
    else if (r.implies(Poly_Con_Relation::saturates())) {
      Prolog_term_ref t_sat = Prolog_new_term_ref();
      Prolog_put_atom(t_sat, a_saturates);
      Prolog_construct_cons(tail, t_sat, tail);
      r = r - Poly_Con_Relation::saturates();
    }
   }
')

m4_define(`relation_with_congruence_code', `
  Poly_Con_Relation r = ph->relation_with(build_congruence(t_c, where));

  Prolog_term_ref tail = Prolog_new_term_ref();
  Prolog_put_nil(tail);
  while (r != Poly_Con_Relation::nothing()) {
    if (r.implies(Poly_Con_Relation::is_disjoint())) {
      Prolog_term_ref t_dis = Prolog_new_term_ref();
      Prolog_put_atom(t_dis, a_is_disjoint);
      Prolog_construct_cons(tail, t_dis, tail);
      r = r - Poly_Con_Relation::is_disjoint();
    }
    else if (r.implies(Poly_Con_Relation::strictly_intersects())) {
      Prolog_term_ref t_sin = Prolog_new_term_ref();
      Prolog_put_atom(t_sin, a_strictly_intersects);
      Prolog_construct_cons(tail, t_sin, tail);
      r = r - Poly_Con_Relation::strictly_intersects();
    }
    else if (r.implies(Poly_Con_Relation::is_included())) {
      Prolog_term_ref t_inc = Prolog_new_term_ref();
      Prolog_put_atom(t_inc, a_is_included);
      Prolog_construct_cons(tail, t_inc, tail);
      r = r - Poly_Con_Relation::is_included();
    }
    else if (r.implies(Poly_Con_Relation::saturates())) {
      Prolog_term_ref t_sat = Prolog_new_term_ref();
      Prolog_put_atom(t_sat, a_saturates);
      Prolog_construct_cons(tail, t_sat, tail);
      r = r - Poly_Con_Relation::saturates();
    }
    else
      break;
   }
')

m4_define(`relation_with_generator_code', `
  Poly_Gen_Relation r = ph->relation_with(build_generator(t_c, where));

  Prolog_term_ref tail = Prolog_new_term_ref();
Prolog_put_nil(tail);
while (r != Poly_Gen_Relation::nothing()) {
  if (r.implies(Poly_Gen_Relation::subsumes())) {
    Prolog_term_ref t_sub = Prolog_new_term_ref();
    Prolog_put_atom(t_sub, a_subsumes);
    Prolog_construct_cons(tail, t_sub, tail);
    r = r - Poly_Gen_Relation::subsumes();
  }
 }
')

m4_define(`relation_with_grid_generator_code', `
  Poly_Gen_Relation r = ph->relation_with(build_grid_generator(t_c, where));

  Prolog_term_ref tail = Prolog_new_term_ref();
  Prolog_put_nil(tail);
  while (r != Poly_Gen_Relation::nothing()) {
    if (r.implies(Poly_Gen_Relation::subsumes())) {
      Prolog_term_ref t_sub = Prolog_new_term_ref();
      Prolog_put_atom(t_sub, a_subsumes);
      Prolog_construct_cons(tail, t_sub, tail);
      r = r - Poly_Gen_Relation::subsumes();
    }
   }
')

m4_define(`ppl_@CLASS@_@HAS_PROPERTY@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@HAS_PROPERTY@(Prolog_term_ref t_ph) {
  static const char* where = "ppl_@CLASS@_@HAS_PROPERTY@/1";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* const ph
      = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(0, std::strcmp("@HAS_PROPERTY@", "size") == 0, {t_ph}, where);
    if (ph->@HAS_PROPERTY@())
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@SIMPLIFY@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@SIMPLIFY@(Prolog_term_ref t_ph) {
  static const char* where = "ppl_@CLASS@_@SIMPLIFY@/1";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->@SIMPLIFY@();
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimension_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_unconstrain_space_dimension(Prolog_term_ref t_ph,
                           Prolog_term_ref t_v) {
  static const char* where = "ppl_@CLASS@__unconstrain/1";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->unconstrain(term_to_Variable(t_v, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_unconstrain_space_dimensions_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_unconstrain_space_dimensions(Prolog_term_ref t_ph,
                           Prolog_term_ref t_vlist) {
  static const char* where = "ppl_@CLASS@__unconstrain/1";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    Variables_Set unconstrain_variables;
    Prolog_term_ref v = Prolog_new_term_ref();
    Prolog_term_ref t_vlist_tail = Prolog_new_term_ref();
    Prolog_put_term(t_vlist_tail, t_vlist);
    while (Prolog_is_cons(t_vlist_tail)) {
      Prolog_get_cons(t_vlist_tail, v, t_vlist_tail);
      unconstrain_variables.insert(term_to_Variable(v, where).id());
    }

    // Check the list is properly terminated.
    check_nil_terminating(t_vlist_tail, where);
    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->unconstrain(unconstrain_variables);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_constrains_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_constrains(Prolog_term_ref t_ph,
                          Prolog_term_ref t_v) {
  static const char* where = "ppl_@CLASS@__constrains/1";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(0, false, {t_ph}, where);
    if (ph->constrains(term_to_Variable(t_v, where)))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_bounds_from_@ABOVEBELOW@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_bounds_from_@ABOVEBELOW@(Prolog_term_ref t_ph,
                                       Prolog_term_ref t_expr) {
  static const char* where = "ppl_@CLASS@_bounds_from_@ABOVEBELOW@/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    const Linear_Expression l = build_linear_expression(t_expr, where);
    prepare_prolog_domains(0, false, {t_ph}, where);
    if (ph->bounds_from_@ABOVEBELOW@(l))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_has_@UPPERLOWER@_bound_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_has_@UPPERLOWER@_bound(Prolog_term_ref t_ph,
                       Prolog_term_ref t_v,
                       Prolog_term_ref t_n, Prolog_term_ref t_d,
                       Prolog_term_ref t_closed) {
  static const char* where = "ppl_@CLASS@_has_@UPPERLOWER@_bound/5";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    const Variable v = term_to_Variable(t_v, where);
    PPL_DIRTY_TEMP_COEFFICIENT(n);
    PPL_DIRTY_TEMP_COEFFICIENT(d);
    bool closed;
    prepare_prolog_domains(0, false, {t_ph}, where);
    if (ph->has_@UPPERLOWER@_bound(v, n, d, closed)) {
      Prolog_term_ref t = Prolog_new_term_ref();
      Prolog_atom a = (closed ? a_true : a_false);
      Prolog_put_atom(t, a);
      if (Prolog_unify_Coefficient(t_n, n)
          && Prolog_unify_Coefficient(t_d, d)
          && Prolog_unify(t_closed, t))
        return PROLOG_SUCCESS;
    }
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@MAXMIN@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@MAXMIN@(Prolog_term_ref t_ph, Prolog_term_ref t_le_expr,
                       Prolog_term_ref t_n,  Prolog_term_ref t_d,
                       Prolog_term_ref t_maxmin) {
  static const char* where = "ppl_@CLASS@_@MAXMIN@/5";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* const ph
      = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    const Linear_Expression le = build_linear_expression(t_le_expr, where);
    PPL_DIRTY_TEMP_COEFFICIENT(n);
    PPL_DIRTY_TEMP_COEFFICIENT(d);
    bool maxmin;
    prepare_prolog_domains(0, false, {t_ph}, where);
    if (ph->@MAXMIN@(le, n, d, maxmin)) {
      Prolog_term_ref t = Prolog_new_term_ref();
      const Prolog_atom a = (maxmin ? a_true : a_false);
      Prolog_put_atom(t, a);
      if (Prolog_unify_Coefficient(t_n, n)
          && Prolog_unify_Coefficient(t_d, d)
          && Prolog_unify(t_maxmin, t))
        return PROLOG_SUCCESS;
    }
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@MAXMIN@_with_point_code',
`extern "C" Prolog_foreign_return_type
ppl_@CLASS@_@MAXMIN@_with_point
(Prolog_term_ref t_ph,
 Prolog_term_ref t_le_expr,
 Prolog_term_ref t_n, Prolog_term_ref t_d,
 Prolog_term_ref t_maxmin, Prolog_term_ref t_g) {
  static const char* where = "ppl_@CLASS@_@MAXMIN@_with_point/6";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* const ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    const Linear_Expression le = build_linear_expression(t_le_expr, where);
    PPL_DIRTY_TEMP_COEFFICIENT(n);
    PPL_DIRTY_TEMP_COEFFICIENT(d);
    bool maxmin;
    Generator g(point());
    prepare_prolog_domains(0, false, {t_ph}, where);
    if (ph->@MAXMIN@(le, n, d, maxmin, g)) {
      Prolog_term_ref t = Prolog_new_term_ref();
      const Prolog_atom a = (maxmin ? a_true : a_false);
      Prolog_put_atom(t, a);
      if (Prolog_unify_Coefficient(t_n, n)
          && Prolog_unify_Coefficient(t_d, d)
          && Prolog_unify(t_maxmin, t)
          && Prolog_unify(t_g, generator_term(g)))
        return PROLOG_SUCCESS;
    }
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@COMPARISON@_@CLASS@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@COMPARISON@_@CLASS@(Prolog_term_ref t_lhs,
                                   Prolog_term_ref t_rhs) {
  static const char* where = "ppl_@CLASS@_@COMPARISON@_@CLASS@/2";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    prepare_prolog_domains(0, false, {t_lhs, t_rhs}, where);
    if (lhs->@COMPARISON@(*rhs))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_equals_@CLASS@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_equals_@CLASS@(Prolog_term_ref t_lhs, Prolog_term_ref t_rhs) {
  static const char* where = "ppl_@CLASS@_equals_@CLASS@/2";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    prepare_prolog_domains(0, false, {t_lhs, t_rhs}, where);
    if (*lhs == *rhs)
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_OK_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_OK(Prolog_term_ref t_ph) {
  static const char* where = "ppl_@CLASS@_OK/1";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* const ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(0, true, {t_ph}, where);
    if (ph->OK())
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_add_@CLASS_REPRESENT@(Prolog_term_ref t_ph, Prolog_term_ref t_c) {
  static const char* where = "ppl_@CLASS@_add_@CLASS_REPRESENT@/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->add_@CLASS_REPRESENT@(build_@CLASS_REPRESENT@(t_c, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_refine_with_@REFINE_REPRESENT@(Prolog_term_ref t_ph,
                                             Prolog_term_ref t_c) {
  static const char* where = "ppl_@CLASS@_refine_with_@REFINE_REPRESENT@/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->refine_with_@REFINE_REPRESENT@(build_@REFINE_REPRESENT@(t_c, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_add_@CLASS_REPRESENT@s_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_add_@CLASS_REPRESENT@s(Prolog_term_ref t_ph,
                                   Prolog_term_ref t_clist) {
  static const char* where = "ppl_@CLASS@_add_@CLASS_REPRESENT@s/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    @!CLASS_REPRESENT@_System cs;
    Prolog_term_ref c = Prolog_new_term_ref();

    Prolog_term_ref t_clist_tail = Prolog_new_term_ref();
    Prolog_put_term(t_clist_tail, t_clist);
    while (Prolog_is_cons(t_clist_tail)) {
      Prolog_get_cons(t_clist_tail, c, t_clist_tail);
      cs.insert(build_@CLASS_REPRESENT@(c, where));
    }

    // Check the list is properly terminated.
    check_nil_terminating(t_clist_tail, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->add_@CLASS_REPRESENT@s(cs);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s(Prolog_term_ref t_ph,
                                   Prolog_term_ref t_clist) {
  static const char* where = "ppl_@CLASS@_refine_with_@REFINE_REPRESENT@s/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    @!REFINE_REPRESENT@_System cs;
    Prolog_term_ref c = Prolog_new_term_ref();

    Prolog_term_ref t_clist_tail = Prolog_new_term_ref();
    Prolog_put_term(t_clist_tail, t_clist);
    while (Prolog_is_cons(t_clist_tail)) {
      Prolog_get_cons(t_clist_tail, c, t_clist_tail);
      cs.insert(build_@REFINE_REPRESENT@(c, where));
    }

    // Check the list is properly terminated.
    check_nil_terminating(t_clist_tail, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->refine_with_@REFINE_REPRESENT@s(cs);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`bop_assign_code',
`namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace Prolog {

Prolog_foreign_return_type
bop_assign(Prolog_term_ref t_lhs,
           Prolog_term_ref t_rhs,
           void (@CPP_CLASS@::* bop_assign)(const @CPP_CLASS@&),
           const char* where) {
  try {
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    (lhs->*bop_assign)(*rhs);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

} // namespace Prolog

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library

using namespace Parma_Polyhedra_Library::Interfaces::Prolog;

')

m4_define(`ppl_@CLASS@_@BINOP@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@BINOP@
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs) {
  static const char* where = "ppl_@CLASS@_@BINOP@";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    lhs->@BINOP@(*rhs);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_positive_time_elapse_assign_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_positive_time_elapse_assign
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs) {
  static const char* where = "ppl_@CLASS@_positive_time_elapse_assign";
  try {
    Prolog_Interface_Lock interface_lock;
    const Polyhedron* xlhs = term_to_domain<Polyhedron >(t_lhs, where);
    if (Interfaces::is_necessarily_closed_for_interfaces(*xlhs)) {
      C_Polyhedron* lhs = term_to_domain<C_Polyhedron >(t_lhs, where);
      const C_Polyhedron* rhs = term_to_domain<C_Polyhedron >(t_rhs, where);

      prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
      lhs->positive_time_elapse_assign(*rhs);
    }
    else {
      NNC_Polyhedron* lhs = term_to_domain<NNC_Polyhedron >(t_lhs, where);
      const NNC_Polyhedron* rhs = term_to_domain<NNC_Polyhedron >(t_rhs, where);

      prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
      lhs->positive_time_elapse_assign(*rhs);
    }
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_simplify_using_context_assign_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_simplify_using_context_assign
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs, Prolog_term_ref t_b) {
  static const char* where = "ppl_@CLASS@_simplify_using_context_assign";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    Prolog_term_ref t_is_intersect = Prolog_new_term_ref();
    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    Prolog_atom is_intersect
      = (lhs->simplify_using_context_assign(*rhs) ? a_true : a_false);
    Prolog_put_atom(t_is_intersect, is_intersect);
    if (Prolog_unify(t_b, t_is_intersect))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@UB_EXACT@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@UB_EXACT@
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs) {
  static const char* where = "ppl_@CLASS@_@UB_EXACT@";
  try {
    Prolog_Interface_Lock interface_lock;
`m4_ifelse(m4_current_interface, `Polyhedron',
  `m4_ub_exact_for_polyhedron_domains',
           `m4_ub_exact_for_non_polyhedron_domains')'
  }
  CATCH_ALL;
}

')

m4_define(`m4_ub_exact_for_polyhedron_domains',
`   const Polyhedron* xlhs = term_to_domain<Polyhedron >(t_lhs, where);
 if (Interfaces::is_necessarily_closed_for_interfaces(*xlhs)) {
     C_Polyhedron* lhs = term_to_domain<C_Polyhedron >(t_lhs, where);
     const C_Polyhedron* rhs = term_to_domain<C_Polyhedron >(t_rhs, where);

     prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
     return lhs->@UB_EXACT@(*rhs) ? PROLOG_SUCCESS : PROLOG_FAILURE;
   }
   else {
     NNC_Polyhedron* lhs = term_to_domain<NNC_Polyhedron >(t_lhs, where);
     const NNC_Polyhedron* rhs = term_to_domain<NNC_Polyhedron >(t_rhs, where);

     prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
     return lhs->@UB_EXACT@(*rhs) ? PROLOG_SUCCESS : PROLOG_FAILURE;
   }
')

m4_define(`m4_ub_exact_for_non_polyhedron_domains',
`   @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    return lhs->@UB_EXACT@(*rhs) ? PROLOG_SUCCESS : PROLOG_FAILURE;
')

m4_define(`ppl_@CLASS@_@AFFIMAGE@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@AFFIMAGE@
  (Prolog_term_ref t_ph,
   Prolog_term_ref t_v, Prolog_term_ref t_le, Prolog_term_ref t_d) {
  const char* where = "ppl_@CLASS@_@AFFIMAGE@/4";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->@AFFIMAGE@(term_to_Variable(t_v, where),
                   build_linear_expression(t_le, where),
                   term_to_Coefficient(t_d, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_generalized_@AFFIMAGE@_with_congruence
  (Prolog_term_ref t_ph,
   Prolog_term_ref t_v, Prolog_term_ref t_r, Prolog_term_ref t_le,
   Prolog_term_ref t_d, Prolog_term_ref t_m) {
  static const char* where = "ppl_@CLASS@_generalized_@AFFIMAGE@/6";
  try {
    Prolog_Interface_Lock interface_lock;
    @CLASS@* ph = term_to_domain<@CLASS@>(t_ph, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->generalized_@AFFIMAGE@(term_to_Variable(t_v, where),
                               term_to_relation_symbol(t_r, where),
                               build_linear_expression(t_le, where),
                               term_to_Coefficient(t_d, where),
                               term_to_Coefficient(t_m, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_generalized_@AFFIMAGE@
  (Prolog_term_ref t_ph,
   Prolog_term_ref t_v, Prolog_term_ref t_r, Prolog_term_ref t_le,
   Prolog_term_ref t_d) {
  static const char* where = "ppl_@CLASS@_generalized_@AFFIMAGE@/5";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->generalized_@AFFIMAGE@(term_to_Variable(t_v, where),
                               term_to_relation_symbol(t_r, where),
                               build_linear_expression(t_le, where),
                               term_to_Coefficient(t_d, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_with_congruence
  (Prolog_term_ref t_ph,
   Prolog_term_ref t_lhs, Prolog_term_ref t_r, Prolog_term_ref t_rhs,
   Prolog_term_ref t_m) {
  static const char* where = "ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs/5";
  try {
    Prolog_Interface_Lock interface_lock;
    @CLASS@* ph = term_to_domain<@CLASS@>(t_ph, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->generalized_@AFFIMAGE@(build_linear_expression(t_lhs, where),
                               term_to_relation_symbol(t_r, where),
                               build_linear_expression(t_rhs, where),
                               term_to_Coefficient(t_m, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs
  (Prolog_term_ref t_ph,
   Prolog_term_ref t_lhs, Prolog_term_ref t_r, Prolog_term_ref t_rhs) {
  static const char* where = "ppl_@CLASS@_generalized_@AFFIMAGE@_lhs_rhs/4";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    Relation_Symbol r = term_to_relation_symbol(t_r, where);
    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->generalized_@AFFIMAGE@(build_linear_expression(t_lhs, where),
                               r,
                               build_linear_expression(t_rhs, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_bounded_@AFFIMAGE@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_bounded_@AFFIMAGE@
  (Prolog_term_ref t_ph,
   Prolog_term_ref t_v, Prolog_term_ref t_lb_le, Prolog_term_ref t_ub_le,
   Prolog_term_ref t_d) {
  static const char* where = "ppl_@CLASS@_bounded_@AFFIMAGE@/5";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->bounded_@AFFIMAGE@(term_to_Variable(t_v, where),
                           build_linear_expression(t_lb_le, where),
                           build_linear_expression(t_ub_le, where),
                           term_to_Coefficient(t_d, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@
  (Prolog_term_ref t_pset) {
  static const char* where = "ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@/1";
  try {
    Prolog_Interface_Lock interface_lock;
    @TOPOLOGY@@CPP_CLASS@* pset = term_to_domain<@TOPOLOGY@@CPP_CLASS@ >(t_pset, where);
    prepare_prolog_domains(0, false, {t_pset}, where);

    if (Parma_Polyhedra_Library::termination_test_@TERMINATION_ID@(*pset))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
  `extern "C" Prolog_foreign_return_type
  ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2
  (Prolog_term_ref t_pset_before, Prolog_term_ref t_pset_after) {
  static const char* where
      = "ppl_termination_test_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @TOPOLOGY@@CPP_CLASS@* pset_before
       = term_to_domain<@TOPOLOGY@@CPP_CLASS@ >(t_pset_before, where);
    @TOPOLOGY@@CPP_CLASS@* pset_after
       = term_to_domain<@TOPOLOGY@@CPP_CLASS@ >(t_pset_after, where);
    prepare_prolog_domains(0, false, {t_pset_before, t_pset_after}, where);

    if (Parma_Polyhedra_Library
        ::termination_test_@TERMINATION_ID@_2(*pset_before, *pset_after))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@
  (Prolog_term_ref t_pset,
   Prolog_term_ref t_g) {
  static const char* where
     = "ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @TOPOLOGY@@CPP_CLASS@* pset = term_to_domain<@TOPOLOGY@@CPP_CLASS@ >(t_pset, where);
    Generator gg(point());
    prepare_prolog_domains(0, false, {t_pset}, where);

    if (Parma_Polyhedra_Library
        ::one_affine_ranking_function_@TERMINATION_ID@(*pset, gg)
        && Prolog_unify(t_g, generator_term(gg)))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
  `extern "C" Prolog_foreign_return_type
  ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2
  (Prolog_term_ref t_pset_before,
   Prolog_term_ref t_pset_after,
   Prolog_term_ref t_g) {
  static const char* where
     = "ppl_one_affine_ranking_function_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2/3";
  try {
    Prolog_Interface_Lock interface_lock;
    @TOPOLOGY@@CPP_CLASS@* pset_before
       = term_to_domain<@TOPOLOGY@@CPP_CLASS@ >(t_pset_before, where);
    @TOPOLOGY@@CPP_CLASS@* pset_after
       = term_to_domain<@TOPOLOGY@@CPP_CLASS@ >(t_pset_after, where);
    Generator gg(point());
    prepare_prolog_domains(0, false, {t_pset_before, t_pset_after}, where);

    if (Parma_Polyhedra_Library
        ::one_affine_ranking_function_@TERMINATION_ID@_2(*pset_before,
                                                         *pset_after,
                                                         gg)
        && Prolog_unify(t_g, generator_term(gg)))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@
  (Prolog_term_ref t_pset,
   Prolog_term_ref t_ph) {
  static const char* where =
      "ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @TOPOLOGY@@CPP_CLASS@* pset = term_to_domain<@TOPOLOGY@@CPP_CLASS@ >(t_pset, where);
    prepare_prolog_domains(0, false, {t_pset}, where);

    std::unique_ptr<@A_TERMINATION_ID@Polyhedron> ph(new @A_TERMINATION_ID@Polyhedron());
    Parma_Polyhedra_Library
      ::all_affine_ranking_functions_@TERMINATION_ID@(*pset, *ph);
    if (unify_new_prolog_domain(t_ph, std::move(ph)))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2_code',
  `extern "C" Prolog_foreign_return_type
  ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2
  (Prolog_term_ref t_pset_before,
   Prolog_term_ref t_pset_after,
   Prolog_term_ref t_ph) {
  static const char* where =
      "ppl_all_affine_ranking_functions_@TERMINATION_ID@_@TOPOLOGY@@CLASS@_2/3";
  try {
    Prolog_Interface_Lock interface_lock;
    @TOPOLOGY@@CPP_CLASS@* pset_before
       = term_to_domain<@TOPOLOGY@@CPP_CLASS@ >(t_pset_before, where);
    @TOPOLOGY@@CPP_CLASS@* pset_after
       = term_to_domain<@TOPOLOGY@@CPP_CLASS@ >(t_pset_after, where);
    prepare_prolog_domains(0, false, {t_pset_before, t_pset_after}, where);

    std::unique_ptr<@A_TERMINATION_ID@Polyhedron> ph(new @A_TERMINATION_ID@Polyhedron());
    Parma_Polyhedra_Library
      ::all_affine_ranking_functions_@TERMINATION_ID@_2(*pset_before,
                                                        *pset_after,
                                                        *ph);
    if (unify_new_prolog_domain(t_ph, std::move(ph)))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@
  (Prolog_term_ref t_pset,
   Prolog_term_ref t_ph_decreasing,
   Prolog_term_ref t_ph_bounded) {
  static const char* where =
      "ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@/3";
  try {
    Prolog_Interface_Lock interface_lock;
    @TOPOLOGY@@CPP_CLASS@* pset = term_to_domain<@TOPOLOGY@@CPP_CLASS@ >(t_pset, where);
    prepare_prolog_domains(0, false, {t_pset}, where);

    std::unique_ptr<C_Polyhedron> ph_decreasing(new C_Polyhedron());
    std::unique_ptr<C_Polyhedron> ph_bounded(new C_Polyhedron());
    Parma_Polyhedra_Library
      ::all_affine_quasi_ranking_functions_MS(*pset,
                                              *ph_decreasing, *ph_bounded);
    Prolog_Domain_Result<C_Polyhedron> decreasing(std::move(ph_decreasing));
    Prolog_Domain_Result<C_Polyhedron> bounded(std::move(ph_bounded));
    if (Prolog_unify(t_ph_decreasing, decreasing.term())
        && Prolog_unify(t_ph_bounded, bounded.term())) {
      decreasing.commit(); bounded.commit();
      return PROLOG_SUCCESS;
    }
  }
  CATCH_ALL;
}

')

m4_define(`ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2_code',
  `extern "C" Prolog_foreign_return_type
  ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2
  (Prolog_term_ref t_pset_before,
   Prolog_term_ref t_pset_after,
   Prolog_term_ref t_ph_decreasing,
   Prolog_term_ref t_ph_bounded) {
  static const char* where =
      "ppl_all_affine_quasi_ranking_functions_MS_@TOPOLOGY@@CLASS@_2/4";
  try {
    Prolog_Interface_Lock interface_lock;
    @TOPOLOGY@@CPP_CLASS@* pset_before
       = term_to_domain<@TOPOLOGY@@CPP_CLASS@ >(t_pset_before, where);
    @TOPOLOGY@@CPP_CLASS@* pset_after
       = term_to_domain<@TOPOLOGY@@CPP_CLASS@ >(t_pset_after, where);
    prepare_prolog_domains(0, false, {t_pset_before, t_pset_after}, where);

    std::unique_ptr<C_Polyhedron> ph_decreasing(new C_Polyhedron());
    std::unique_ptr<C_Polyhedron> ph_bounded(new C_Polyhedron());
    Parma_Polyhedra_Library
      ::all_affine_quasi_ranking_functions_MS_2(*pset_before, *pset_after,
                                                *ph_decreasing, *ph_bounded);
    Prolog_Domain_Result<C_Polyhedron> decreasing(std::move(ph_decreasing));
    Prolog_Domain_Result<C_Polyhedron> bounded(std::move(ph_bounded));
    if (Prolog_unify(t_ph_decreasing, decreasing.term())
        && Prolog_unify(t_ph_bounded, bounded.term())) {
      decreasing.commit(); bounded.commit();
      return PROLOG_SUCCESS;
    }
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs,
   Prolog_term_ref t_ti, Prolog_term_ref t_to) {
  static const char* where = "ppl_@CLASS@_@WIDEN@_widening_assign_with_tokens/4";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    unsigned t = term_to_unsigned<unsigned>(t_ti, where);
    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    lhs->@WIDEN@_widening_assign(*rhs, &t);
    if (unify_long(t_to, t))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@WIDEN@_widening_assign_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@WIDEN@_widening_assign
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs) {
  static const char* where = "ppl_@CLASS@_@WIDEN@_widening_assign/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    lhs->@WIDEN@_widening_assign(*rhs, nullptr);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_widening_assign_with_tokens_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_widening_assign_with_tokens
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs,
   Prolog_term_ref t_ti, Prolog_term_ref t_to) {
  static const char* where = "ppl_@CLASS@_widening_assign_with_tokens/4";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    unsigned t = term_to_unsigned<unsigned>(t_ti, where);
    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    lhs->widening_assign(*rhs, &t);
    if (unify_long(t_to, t))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_widening_assign_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_widening_assign
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs) {
  static const char* where = "ppl_@CLASS@_widening_assign/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    lhs->widening_assign(*rhs, nullptr);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs,
   Prolog_term_ref t_ti, Prolog_term_ref t_to) {
  static const char* where = "ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_with_tokens/4";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    unsigned t = term_to_unsigned<unsigned>(t_ti, where);
    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    lhs->@EXTRAPOLATION@_extrapolation_assign(*rhs, &t);
    if (unify_long(t_to, t))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs) {
  static const char* where = "ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    lhs->@EXTRAPOLATION@_extrapolation_assign(*rhs, nullptr);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs) {
  static const char* where = "ppl_@CLASS@_@EXTRAPOLATION@_narrowing_assign/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    lhs->@EXTRAPOLATION@_narrowing_assign(*rhs);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign_code',
  `extern "C" Prolog_foreign_return_type

  ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign(
                                                                          Prolog_term_ref t_lhs, Prolog_term_ref t_rhs) {
  static const char* where = "ppl_@CLASS@_BHZ03_@A_DISJUNCT_WIDEN@_@DISJUNCT_WIDEN@_widening_assign/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);

    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    lhs->BHZ03_widening_assign<@A_DISJUNCT_WIDEN@_Certificate>
      (*rhs,
       widen_fun_ref<@A_DISJUNCT@>(&@DISJUNCT_TOPOLOGY@@A_DISJUNCT@::@DISJUNCT_WIDEN@_widening_assign));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign_code',
  `extern "C" Prolog_foreign_return_type

  ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign(
                                                          Prolog_term_ref t_lhs, Prolog_term_ref t_rhs,
                                                          Prolog_term_ref t_d) {
  static const char* where = "ppl_@CLASS@_BGP99_@DISJUNCT_WIDEN@_extrapolation_assign/3";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);

    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    lhs->BGP99_extrapolation_assign
      (*rhs,
       widen_fun_ref(&@DISJUNCT_TOPOLOGY@@A_DISJUNCT@::@DISJUNCT_WIDEN@_widening_assign),
       term_to_unsigned<unsigned>(t_d, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs, Prolog_term_ref t_clist,
   Prolog_term_ref t_ti, Prolog_term_ref t_to) {
  static const char* where = "ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_with_tokens/5";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    @!CONSTRAINER@_System cs;
    Prolog_term_ref c = Prolog_new_term_ref();

    Prolog_term_ref t_clist_tail = Prolog_new_term_ref();
    Prolog_put_term(t_clist_tail, t_clist);
    while (Prolog_is_cons(t_clist_tail)) {
      Prolog_get_cons(t_clist_tail, c, t_clist_tail);
      cs.insert(build_@CONSTRAINER@(c, where));
    }

    // Check the list is properly terminated.
    check_nil_terminating(t_clist_tail, where);

    unsigned t = term_to_unsigned<unsigned>(t_ti, where);
    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    lhs->@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign(*rhs, cs, &t);
    if (unify_long(t_to, t))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign
  (Prolog_term_ref t_lhs, Prolog_term_ref t_rhs, Prolog_term_ref t_clist) {
  static const char* where = "ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign/3";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* lhs = term_to_domain<@CPP_CLASS@ >(t_lhs, where);
    const @CPP_CLASS@* rhs = term_to_domain<@CPP_CLASS@ >(t_rhs, where);

    @!CONSTRAINER@_System cs;
    Prolog_term_ref c = Prolog_new_term_ref();

    Prolog_term_ref t_clist_tail = Prolog_new_term_ref();
    Prolog_put_term(t_clist_tail, t_clist);
    while (Prolog_is_cons(t_clist_tail)) {
      Prolog_get_cons(t_clist_tail, c, t_clist_tail);
      cs.insert(build_@CONSTRAINER@(c, where));
    }

    // Check the list is properly terminated.
    check_nil_terminating(t_clist_tail, where);

    prepare_prolog_domains(1, false, {t_lhs, t_rhs}, where);
    lhs->@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign(*rhs, cs, nullptr);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@
  (Prolog_term_ref t_ph, Prolog_term_ref t_nnd) {
  static const char* where = "ppl_@CLASS@_add_space_dimensions_@EMBEDPROJECT@/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    dimension_type d = term_to_unsigned<dimension_type>(t_nnd, where);
    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->add_space_dimensions_@EMBEDPROJECT@(d);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_remove_space_dimensions_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_remove_space_dimensions
  (Prolog_term_ref t_ph, Prolog_term_ref t_vlist) {
  static const char* where = "ppl_@CLASS@_remove_space_dimensions/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    Variables_Set dead_variables;
    Prolog_term_ref v = Prolog_new_term_ref();
    Prolog_term_ref t_vlist_tail = Prolog_new_term_ref();
    Prolog_put_term(t_vlist_tail, t_vlist);
    while (Prolog_is_cons(t_vlist_tail)) {
      Prolog_get_cons(t_vlist_tail, v, t_vlist_tail);
      dead_variables.insert(term_to_Variable(v, where).id());
    }

    // Check the list is properly terminated.
    check_nil_terminating(t_vlist_tail, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->remove_space_dimensions(dead_variables);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_remove_higher_space_dimensions_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_remove_higher_space_dimensions
  (Prolog_term_ref t_ph, Prolog_term_ref t_nd) {
  static const char* where = "ppl_@CLASS@_remove_higher_space_dimensions/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->remove_higher_space_dimensions(term_to_unsigned<dimension_type>(t_nd,
                                                                        where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_expand_space_dimension_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_expand_space_dimension
  (Prolog_term_ref t_ph, Prolog_term_ref t_v, Prolog_term_ref t_nd) {
  static const char* where = "ppl_@CLASS@_expand_space_dimension/3";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->expand_space_dimension(term_to_Variable(t_v, where),
                               term_to_unsigned<dimension_type>(t_nd, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_fold_space_dimensions_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_fold_space_dimensions
  (Prolog_term_ref t_ph, Prolog_term_ref t_vlist, Prolog_term_ref t_v) {
  static const char* where = "ppl_@CLASS@_fold_space_dimensions/3";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    Variables_Set fold_variables;
    Prolog_term_ref v = Prolog_new_term_ref();
    Prolog_term_ref t_vlist_tail = Prolog_new_term_ref();
    Prolog_put_term(t_vlist_tail, t_vlist);
    while (Prolog_is_cons(t_vlist_tail)) {
      Prolog_get_cons(t_vlist_tail, v, t_vlist_tail);
      fold_variables.insert(term_to_Variable(v, where).id());
    }

    // Check the list is properly terminated.
    check_nil_terminating(t_vlist_tail, where);

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->fold_space_dimensions(fold_variables, term_to_Variable(t_v, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_map_space_dimensions_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_map_space_dimensions
  (Prolog_term_ref t_ph, Prolog_term_ref t_pfunc) {
  static const char* where = "ppl_@CLASS@_map_space_dimensions/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);
    dimension_type space_dim = ph->space_dimension();

    Partial_Function pfunc;
    Prolog_term_ref t_pair = Prolog_new_term_ref();
    Prolog_term_ref t_pfunc_tail = Prolog_new_term_ref();
    Prolog_put_term(t_pfunc_tail, t_pfunc);
    while (Prolog_is_cons(t_pfunc_tail)) {
      Prolog_get_cons(t_pfunc_tail, t_pair, t_pfunc_tail);
      Prolog_atom functor;
      size_t arity;
      Prolog_get_compound_name_arity(t_pair, &functor, &arity);
      if (arity != 2 || functor != a_minus)
        return PROLOG_FAILURE;
      Prolog_term_ref t_i = Prolog_new_term_ref();
      Prolog_term_ref t_j = Prolog_new_term_ref();
      Prolog_get_arg(1, t_pair, t_i);
      Prolog_get_arg(2, t_pair, t_j);
      dimension_type i = term_to_Variable(t_i, where).id();
      dimension_type j = term_to_Variable(t_j, where).id();
      if (i >= space_dim)
        return PROLOG_FAILURE;
      pfunc.insert(i, j);
    }

    // Check the list is properly terminated.
    check_nil_terminating(t_pfunc_tail, where);
    prepare_prolog_domains(1, false, {t_ph}, where);

    ph->map_space_dimensions(pfunc);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_drop_some_non_integer_points
  (Prolog_term_ref t_ph, Prolog_term_ref t_cc) {
  static const char* where = "ppl_@CLASS@_drop_some_non_integer_points/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    Prolog_atom p_cc = term_to_complexity_class(t_cc, where);
    Complexity_Class cc;
    if (p_cc == a_polynomial)
      cc = POLYNOMIAL_COMPLEXITY;
    else if (p_cc == a_simplex)
      cc = SIMPLEX_COMPLEXITY;
    else
      cc = ANY_COMPLEXITY;

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->drop_some_non_integer_points(cc);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_drop_some_non_integer_points_2_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_drop_some_non_integer_points_2
  (Prolog_term_ref t_ph, Prolog_term_ref t_vlist, Prolog_term_ref t_cc) {
  static const char* where = "ppl_@CLASS@_drop_some_non_integer_points_2/3";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    Variables_Set variables;
    Prolog_term_ref v = Prolog_new_term_ref();
    Prolog_term_ref t_vlist_tail = Prolog_new_term_ref();
    Prolog_put_term(t_vlist_tail, t_vlist);
    while (Prolog_is_cons(t_vlist_tail)) {
      Prolog_get_cons(t_vlist_tail, v, t_vlist_tail);
      variables.insert(term_to_Variable(v, where).id());
    }

    // Check the list is properly terminated.
    check_nil_terminating(t_vlist_tail, where);

    Prolog_atom p_cc = term_to_complexity_class(t_cc, where);
    Complexity_Class cc;
    if (p_cc == a_polynomial)
      cc = POLYNOMIAL_COMPLEXITY;
    else if (p_cc == a_simplex)
      cc = SIMPLEX_COMPLEXITY;
    else
      cc = ANY_COMPLEXITY;

    prepare_prolog_domains(1, false, {t_ph}, where);
    ph->drop_some_non_integer_points(variables, cc);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_ascii_dump_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_ascii_dump
  (Prolog_term_ref t_ph) {
  static const char* where = "ppl_@CLASS@_ascii_dump/1";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    prepare_prolog_domains(0, true, {t_ph}, where);
    ph->ascii_dump(std::cout);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_@MEMBYTES@_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_@MEMBYTES@(Prolog_term_ref t_pps,
                         Prolog_term_ref t_m) {
  static const char* where = "ppl_@CLASS@_@MEMBYTES@/2";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* pps = term_to_domain<@CPP_CLASS@ >(t_pps, where);

    prepare_prolog_domains(0, true, {t_pps}, where);
    if (unify_ulong(t_m, pps->@MEMBYTES@()))
      return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_wrap_assign_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_wrap_assign
     (Prolog_term_ref t_ph,
      Prolog_term_ref t_vars,
      Prolog_term_ref t_w,
      Prolog_term_ref t_r,
      Prolog_term_ref t_o,
      Prolog_term_ref t_cs,
      Prolog_term_ref t_complexity,
      Prolog_term_ref t_ind) {
  static const char* where = "ppl_@CLASS@_wrap_assign/8";
  try {
    Prolog_Interface_Lock interface_lock;
    @CPP_CLASS@* pph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    Variables_Set vars;
    Prolog_term_ref v = Prolog_new_term_ref();
    Prolog_term_ref t_vars_tail = Prolog_new_term_ref();
    Prolog_put_term(t_vars_tail, t_vars);
    while (Prolog_is_cons(t_vars_tail)) {
      Prolog_get_cons(t_vars_tail, v, t_vars_tail);
      vars.insert(term_to_Variable(v, where).id());
    }
    // Check the list is properly terminated.
    check_nil_terminating(t_vars_tail, where);

    Prolog_atom p_w = term_to_bounded_integer_type_width(t_w, where);
    Bounded_Integer_Type_Width w;
    if (p_w == a_bits_8)
      w = BITS_8;
    else if (p_w == a_bits_16)
      w = BITS_16;
    else if (p_w == a_bits_32)
      w = BITS_32;
    else if (p_w == a_bits_64)
      w = BITS_64;
    else
      w = BITS_128;

    Prolog_atom p_r = term_to_bounded_integer_type_representation(t_r, where);
    Bounded_Integer_Type_Representation r;
    if (p_r == a_unsigned)
      r = UNSIGNED;
    else
      r = SIGNED_2_COMPLEMENT;
    Prolog_atom p_o = term_to_bounded_integer_type_overflow(t_o, where);
    Bounded_Integer_Type_Overflow o;
    if (p_o == a_overflow_wraps)
      o = OVERFLOW_WRAPS;
    else if (p_o == a_overflow_undefined)
      o = OVERFLOW_UNDEFINED;
    else
      o = OVERFLOW_IMPOSSIBLE;

    Constraint_System cs;
    Prolog_term_ref c = Prolog_new_term_ref();
    Prolog_term_ref t_cs_tail = Prolog_new_term_ref();
    Prolog_put_term(t_cs_tail, t_cs);
    while (Prolog_is_cons(t_cs_tail)) {
      Prolog_get_cons(t_cs_tail, c, t_cs_tail);
      cs.insert(build_constraint(c, where));
    }
    // Check the list is properly terminated.
    check_nil_terminating(t_cs_tail, where);

    unsigned complexity = term_to_unsigned<unsigned>(t_complexity, where);

    Prolog_atom p_ind = term_to_boolean(t_ind, where);
    bool ind = (p_ind == a_true) ? true : false;

    prepare_prolog_domains(1, false, {t_ph}, where);
    pph->wrap_assign(vars, w, r, o, &cs, complexity, ind);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
 }

')

m4_define(`ppl_@CLASS@_frequency_code',
  `extern "C" Prolog_foreign_return_type
  ppl_@CLASS@_frequency(Prolog_term_ref t_ph,
                        Prolog_term_ref t_le_expr,
                        Prolog_term_ref t_freqn, Prolog_term_ref t_freqd,
                        Prolog_term_ref t_valn, Prolog_term_ref t_vald) {
  static const char* where = "ppl_@CLASS@_frequency/6";
  try {
    Prolog_Interface_Lock interface_lock;
    const @CPP_CLASS@* ph = term_to_domain<@CPP_CLASS@ >(t_ph, where);

    const Linear_Expression le = build_linear_expression(t_le_expr, where);
    PPL_DIRTY_TEMP_COEFFICIENT(freqn);
    PPL_DIRTY_TEMP_COEFFICIENT(freqd);
    PPL_DIRTY_TEMP_COEFFICIENT(valn);
    PPL_DIRTY_TEMP_COEFFICIENT(vald);
    prepare_prolog_domains(0, false, {t_ph}, where);
    if (ph->frequency(le, freqn, freqd, valn, vald)) {
      if (Prolog_unify_Coefficient(t_freqn, freqn)
          && Prolog_unify_Coefficient(t_freqd, freqd)
          && Prolog_unify_Coefficient(t_valn, valn)
          && Prolog_unify_Coefficient(t_vald, vald))
        return PROLOG_SUCCESS;
    }
  }
  CATCH_ALL;
}

')

m4_define(`ppl_C_@CLASS@_HH95_extrapolation_assign_code',
`extern "C" Prolog_foreign_return_type
ppl_C_@CLASS@_HH95_extrapolation_assign(Prolog_term_ref lhs, Prolog_term_ref rhs) {
  static const char* where = "ppl_C_@CLASS@_HH95_extrapolation_assign/2";
  try {
    Prolog_Interface_Lock interface_lock;
    Polyhedron* ph = term_to_domain<Polyhedron>(lhs, where);

    const Polyhedron* other = term_to_domain<Polyhedron>(rhs, where);
    prepare_prolog_domains(1, false, {lhs, rhs}, where);

    Interfaces::closed_polyhedron_for_interfaces(*ph).HH95_extrapolation_assign(Interfaces::closed_polyhedron_for_interfaces(*other));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_C_@CLASS@_HPW01_extrapolation_assign_code',
`extern "C" Prolog_foreign_return_type
ppl_C_@CLASS@_HPW01_extrapolation_assign(Prolog_term_ref lhs, Prolog_term_ref rhs) {
  static const char* where = "ppl_C_@CLASS@_HPW01_extrapolation_assign/2";
  try {
    Prolog_Interface_Lock interface_lock;
    Polyhedron* ph = term_to_domain<Polyhedron>(lhs, where);

    const Polyhedron* other = term_to_domain<Polyhedron>(rhs, where);
    prepare_prolog_domains(1, false, {lhs, rhs}, where);

    Interfaces::closed_polyhedron_for_interfaces(*ph).HPW01_extrapolation_assign(Interfaces::closed_polyhedron_for_interfaces(*other));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_C_@CLASS@_refine_with_chvatal_cuts_code',
`extern "C" Prolog_foreign_return_type
ppl_C_@CLASS@_refine_with_chvatal_cuts(Prolog_term_ref lhs, Prolog_term_ref rhs) {
  static const char* where = "ppl_C_@CLASS@_refine_with_chvatal_cuts/2";
  try {
    Prolog_Interface_Lock interface_lock;
    Polyhedron* ph = term_to_domain<Polyhedron>(lhs, where);
    prepare_prolog_domains(1, false, {lhs}, where);

    Interfaces::closed_polyhedron_for_interfaces(*ph).refine_with_chvatal_cuts(term_to_unsigned<dimension_type>(rhs, where));
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_time_elapse_assign_with_generators_code',
`extern "C" Prolog_foreign_return_type
ppl_@CLASS@_time_elapse_assign_with_generators(Prolog_term_ref object, Prolog_term_ref rates) {
  static const char* where = "ppl_@CLASS@_time_elapse_assign_with_generators/2";
  try {
    Prolog_Interface_Lock interface_lock;
    Polyhedron* ph = term_to_domain<Polyhedron>(object, where);

    Generator_System gs;
    Prolog_term_ref item = Prolog_new_term_ref();
    Prolog_term_ref tail = Prolog_new_term_ref();
    Prolog_put_term(tail, rates);
    while (Prolog_is_cons(tail)) {
      Prolog_get_cons(tail, item, tail);
      gs.insert(build_generator(item, where));
    }
    check_nil_terminating(tail, where);
    Interfaces::complete_generator_space_for_interfaces(gs, ph->space_dimension());
    prepare_prolog_domains(1, false, {object}, where);
    ph->time_elapse_assign(gs);
    return PROLOG_SUCCESS;
  }
  CATCH_ALL;
}

')

m4_define(`ppl_@CLASS@_contains_integer_point_in_dimensions_code',
`extern "C" Prolog_foreign_return_type
ppl_@CLASS@_contains_integer_point_in_dimensions(Prolog_term_ref object, Prolog_term_ref integers) {
  static const char* where = "ppl_@CLASS@_contains_integer_point_in_dimensions/2";
  try {
    Prolog_Interface_Lock interface_lock;
    const Polyhedron* ph = term_to_domain<Polyhedron>(object, where);

    Variables_Set indices;
    Prolog_term_ref item = Prolog_new_term_ref();
    Prolog_term_ref tail = Prolog_new_term_ref();
    Prolog_put_term(tail, integers);
    while (Prolog_is_cons(tail)) {
      Prolog_get_cons(tail, item, tail);
      indices.insert(term_to_Variable(item, where).id());
    }
    check_nil_terminating(tail, where);
    prepare_prolog_domains(0, false, {object}, where);
    return ph->contains_integer_point(indices) ? PROLOG_SUCCESS : PROLOG_FAILURE;
  }
  CATCH_ALL;
}

')
