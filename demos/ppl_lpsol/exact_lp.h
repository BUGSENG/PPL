/* Exact GLPK reference checking for ppl_lpsol.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   This file is part of the Parma Polyhedra Library (PPL), distributed under
   the GNU Affero General Public License, version 3 only. There is NO WARRANTY.
   See COPYING for the license terms. */
#ifndef PPL_LPSOL_EXACT_LP_H
#define PPL_LPSOL_EXACT_LP_H

/* GLPK and GMP declarations must be included first. Returns zero with a
   diagnostic if an exact reference result cannot be established. */
int ppl_lpsol_exact_lp(glp_prob* input, int* status, mpq_t optimum,
                       const char** diagnostic);
#endif
