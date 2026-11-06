/* Test constraint-description polyhedral approximations.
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

#include "ppl_test.hh"
bool join_candidates_preserve_rows();
bool join_support_matches_literal_bounds();
bool join_backend_thresholds();
bool join_directions_are_distinct();
bool join_bound_comparisons_match_rationals();
BEGIN_MAIN
DO_TEST(join_candidates_preserve_rows);
DO_TEST(join_support_matches_literal_bounds);
DO_TEST(join_backend_thresholds);
DO_TEST(join_directions_are_distinct);
DO_TEST(join_bound_comparisons_match_rationals);
END_MAIN
