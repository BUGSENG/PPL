/* Installed public box value and coordinate interfaces.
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


#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_BOX_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <type_traits>
#include <stdexcept>
namespace PPL=Parma_Polyhedra_Library;
namespace {
/*! @verifies PPL-SPEC-000951
    @verifies PPL-SPEC-000952
    @verifies PPL-SPEC-000953
    @verifies PPL-SPEC-000954
    @verifies PPL-SPEC-000955
    @verifies PPL-SPEC-000956
    @verifies PPL-SPEC-000957
    @verifies PPL-SPEC-000958
    @verifies PPL-SPEC-000959
    @verifies PPL-SPEC-000960 Checks installed public types, independent values and interval/query composition before acquiring manual initialization.
*/
bool public_values() {
  static_assert(std::is_same<PPL::Rational_Box::interval_type,
                             PPL::Rational_Interval>::value);
  const PPL::Variable x(0);
  PPL::Rational_Box zero,empty(0,PPL::EMPTY),source(1);
  if(!zero.is_universe()||zero.is_empty()||!empty.is_empty()||zero==empty)return false;
  source.set_interval(x,PPL::Rational_Interval(mpq_class(2)));
  PPL::Rational_Box copy(source),assigned(2);
  if(&(assigned=source)!=&assigned||!(assigned==source))return false;
  source.set_interval(x,PPL::Rational_Interval(mpq_class(3)));
  if(copy.get_interval(x).lower()!=2||assigned.get_interval(x).lower()!=2)return false;
  swap(copy,source);
  if(copy.get_interval(x).lower()!=3||source.get_interval(x).lower()!=2)return false;
  PPL::Box<PPL::Integer_Interval> converted(source);
  if(converted.get_interval(x).lower()!=2||converted.get_interval(x).upper()!=2)return false;
  return source.space_dimension()==1&&source.affine_dimension()==0
    &&source.is_bounded()&&source.is_discrete()&&source.is_topologically_closed()
    &&source.contains_integer_point()&&source.constrains(x)
    &&assigned.contains(source)&&!assigned.strictly_contains(source)
    &&!assigned.is_disjoint_from(source)&&source.hash_code()==assigned.hash_code();
}
/*! @verifies PPL-SPEC-000957
    @verifies PPL-SPEC-000958
    @verifies PPL-SPEC-000959 Checks invalid-coordinate outcomes with the required live initialized context.
*/
bool initialized_coordinate_validation() {
  const PPL::Variable invalid(1);PPL::Rational_Box value(1);unsigned caught=0;
  try{value.get_interval(invalid);}catch(const std::invalid_argument&){++caught;}
  try{value.set_interval(invalid,PPL::Rational_Interval(0));}catch(const std::invalid_argument&){++caught;}
  try{value.constrains(invalid);}catch(const std::invalid_argument&){++caught;}
  return caught==3&&value.is_universe();
}
}
int main() {
  if(!public_values())return 1;
#ifdef PPL_BOX_MANUAL_INITIALIZATION
  PPL::Init initialized;
#endif
  return initialized_coordinate_validation()?0:1;
}
