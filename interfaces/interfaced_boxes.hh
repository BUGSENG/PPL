/* Declarations for the Box instantiations offered by the non-templatic
   language interfaces.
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

#ifndef PPL_interfaced_boxes_hh
#define PPL_interfaced_boxes_hh 1

namespace Parma_Polyhedra_Library {

/*! \brief Selects the endpoint metadata used by the corresponding box aliases.
  @satisfies PPL-SPEC-000701 Selects open and special endpoint representations.
*/
struct Z_Box_Interval_Info_Policy {
  static constexpr bool store_special = true;
  static constexpr bool store_open = false;
  static constexpr bool cache_empty = true;
  static constexpr bool cache_singleton = true;
  static constexpr bool cache_normalized = false;
  static constexpr int next_bit = 0;
  static constexpr bool may_be_empty = true;
  static constexpr bool may_contain_infinity = false;
  static constexpr bool check_empty_result = false;
  static constexpr bool check_inexact = false;
};

/* @satisfies PPL-SPEC-000701 */
typedef Interval_Info_Bitset<unsigned int,
                             Z_Box_Interval_Info_Policy> Z_Box_Interval_Info;

/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000951 */
typedef Box<Interval<mpz_class, Z_Box_Interval_Info> > Z_Box;

/*! \brief Selects the endpoint metadata used by the corresponding box aliases.
  @satisfies PPL-SPEC-000701 Selects open and special endpoint representations.
*/
struct Floating_Point_Box_Interval_Info_Policy {
  static constexpr bool store_special = false;
  static constexpr bool store_open = true;
  static constexpr bool cache_empty = true;
  static constexpr bool cache_singleton = true;
  static constexpr bool cache_normalized = false;
  static constexpr int next_bit = 0;
  static constexpr bool may_be_empty = true;
  static constexpr bool may_contain_infinity = false;
  static constexpr bool check_empty_result = false;
  static constexpr bool check_inexact = false;
};

/* @satisfies PPL-SPEC-000701 */
typedef Interval_Info_Bitset <unsigned int,
                              Floating_Point_Box_Interval_Info_Policy> Floating_Point_Box_Interval_Info;

/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000951 */
typedef
Box<Interval<float, Floating_Point_Box_Interval_Info> >
Float_Box;

/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000951 */
typedef Box<Interval<double, Floating_Point_Box_Interval_Info> >
Double_Box;

/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000951 */
typedef Box<Interval<long double, Floating_Point_Box_Interval_Info> >
Long_Double_Box;

/*! \brief Selects the endpoint metadata used by the corresponding box aliases.
  @satisfies PPL-SPEC-000701 Selects open and special endpoint representations.
*/
struct Native_Integer_Box_Interval_Info_Policy {
  static constexpr bool store_special = true;
  static constexpr bool store_open = false;
  static constexpr bool cache_empty = true;
  static constexpr bool cache_singleton = true;
  static constexpr bool cache_normalized = false;
  static constexpr int next_bit = 0;
  static constexpr bool may_be_empty = true;
  static constexpr bool may_contain_infinity = false;
  static constexpr bool check_empty_result = false;
  static constexpr bool check_inexact = false;
};

/* @satisfies PPL-SPEC-000701 */
typedef Interval_Info_Bitset<unsigned int,
                             Native_Integer_Box_Interval_Info_Policy> Native_Integer_Box_Interval_Info;

/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000951 */
typedef Box<Interval<int8_t, Native_Integer_Box_Interval_Info> > Int8_Box;

/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000951 */
typedef Box<Interval<int16_t, Native_Integer_Box_Interval_Info> > Int16_Box;

/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000951 */
typedef Box<Interval<int32_t, Native_Integer_Box_Interval_Info> > Int32_Box;

/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000951 */
typedef Box<Interval<int64_t, Native_Integer_Box_Interval_Info> > Int64_Box;

/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000951 */
typedef Box<Interval<uint8_t, Native_Integer_Box_Interval_Info> > Uint8_Box;

/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000951 */
typedef Box<Interval<uint16_t, Native_Integer_Box_Interval_Info> > Uint16_Box;

/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000951 */
typedef Box<Interval<uint32_t, Native_Integer_Box_Interval_Info> > Uint32_Box;

/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000951 */
typedef Box<Interval<uint64_t, Native_Integer_Box_Interval_Info> > Uint64_Box;

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_interfaced_boxes_hh)
