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
/*! @verifies PPL-SPEC-000961
    @verifies PPL-SPEC-000962
    @verifies PPL-SPEC-000963
    @verifies PPL-SPEC-000964
    @verifies PPL-SPEC-000965
    @verifies PPL-SPEC-000966
    @verifies PPL-SPEC-000967
    @verifies PPL-SPEC-000968 Checks public coordinate transformations against literal factors.
*/
bool coordinate_transformations() {
  const PPL::Variable a(0),b(1),c(2),d(3);
  PPL::Rational_Box x(2);
  x.set_interval(a,PPL::Rational_Interval(2));
  x.set_interval(b,PPL::Rational_Interval(5));
  x.unconstrain(b);
  if(!x.get_interval(b).is_universe()||x.get_interval(a).lower()!=2)return false;
  x.add_space_dimensions_and_project(1);
  x.add_space_dimensions_and_embed(1);
  if(!x.get_interval(c).is_singleton()||x.get_interval(c).lower()!=0
      ||!x.get_interval(d).is_universe())return false;
  PPL::Variables_Set removed(b);removed.insert(d);
  x.remove_space_dimensions(removed);x.remove_higher_space_dimensions(1);
  if(x.space_dimension()!=1||x.get_interval(a).lower()!=2)return false;
  x.add_space_dimensions_and_project(1);
  PPL::Partial_Function permutation;permutation.insert(0,1);permutation.insert(1,0);
  x.map_space_dimensions(permutation);x.expand_space_dimension(b,2);
  if(x.space_dimension()!=4||x.get_interval(a).lower()!=0
      ||x.get_interval(b).lower()!=2||x.get_interval(c).lower()!=2
      ||x.get_interval(d).lower()!=2)return false;
  PPL::Variables_Set folded(c);folded.insert(d);x.fold_space_dimensions(folded,a);
  PPL::Rational_Box suffix(1);suffix.set_interval(a,PPL::Rational_Interval(9));
  x.concatenate_assign(suffix);
  return x.space_dimension()==3&&x.get_interval(a).lower()==0
    &&x.get_interval(a).upper()==2&&!x.get_interval(a).lower_is_open()
    &&!x.get_interval(a).upper_is_open()&&x.get_interval(b).is_singleton()
    &&x.get_interval(b).lower()==2&&x.get_interval(c).is_singleton()
    &&x.get_interval(c).lower()==9&&suffix.space_dimension()==1
    &&suffix.get_interval(a).lower()==9;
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
  return coordinate_transformations()&&initialized_coordinate_validation()?0:1;
}
