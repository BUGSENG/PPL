/* Installed public bounded-integer wrapping contracts.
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
#define PPL_WRAPPING_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
namespace PPL=Parma_Polyhedra_Library;
namespace {
/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042
    @verifies PPL-SPEC-001043 */
bool numerical_wrapping() {
  const PPL::Variable x(0);const PPL::Variables_Set selected(x);
  for(auto width:{PPL::BITS_8,PPL::BITS_128})for(auto sign:{PPL::UNSIGNED,PPL::SIGNED_2_COMPLEMENT}) {
    mpz_class period=1;period<<=unsigned(width);const mpz_class half=period/2;
    const mpz_class low=sign==PPL::UNSIGNED?mpz_class(0):mpz_class(-half);
    const mpz_class high=sign==PPL::UNSIGNED?mpz_class(period-1):mpz_class(half-1);
    PPL::Rational_Interval target{mpq_class(low)};target.join_assign(mpq_class(high));
    PPL::Rational_Interval source{mpq_class(period+1)};source.wrap_assign(width,sign,target);
    if(!source.is_singleton()||source.lower()!=1)return false;
    PPL::Rational_Box value(1);value.wrap_assign(selected,width,sign,PPL::OVERFLOW_WRAPS);
    const auto&factor=value.get_interval(x);
    if(factor.lower()!=low||factor.upper()!=high||factor.lower_is_open()||factor.upper_is_open())return false;
  }
  PPL::Rational_Interval alias(3);alias.wrap_assign(PPL::BITS_8,PPL::UNSIGNED,alias);
  if(!alias.is_singleton()||alias.lower()!=3)return false;
  PPL::Rational_Interval distinct(257);const PPL::Rational_Interval refinement(257);
  distinct.wrap_assign(PPL::BITS_8,PPL::UNSIGNED,refinement);
  return distinct.is_empty()&&refinement.lower()==257;
}
/*! @verifies PPL-SPEC-001042 */
bool installed_entry_refinements() {
  for (auto representation : {PPL::UNSIGNED, PPL::SIGNED_2_COMPLEMENT}) {
    PPL::Rational_Interval self(257);
    self.wrap_assign(PPL::BITS_8, representation, self);
    if (!self.OK() || !self.is_empty())
      return false;
    for (bool upper : {false, true}) {
      PPL::Rational_Interval value(257), control(257);
      const mpq_class& borrowed = upper ? value.upper() : value.lower();
      const mpq_class copied(borrowed);
      value.wrap_assign(PPL::BITS_8, representation, borrowed);
      control.wrap_assign(PPL::BITS_8, representation, copied);
      if (!value.OK() || !value.is_empty() || !control.is_empty() ||
          copied != 257)
        return false;
    }
    PPL::Rational_Interval unbounded(mpq_class(1, 2));
    unbounded.upper_extend();
    const mpz_class& denominator = unbounded.lower().get_den();
    const mpz_class copied_denominator(denominator);
    PPL::Rational_Interval control(unbounded);
    unbounded.wrap_assign(PPL::BITS_8, representation, denominator);
    control.wrap_assign(PPL::BITS_8, representation, copied_denominator);
    if (!unbounded.OK() || !unbounded.is_singleton() ||
        unbounded.lower() != 2 || !control.is_singleton() ||
        control.lower() != 2 || copied_denominator != 2)
      return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001043 */
bool guarded_wrapping() {
  const PPL::Variable x(0),y(1);PPL::Rational_Box value(2);
  value.set_interval(x,PPL::Rational_Interval(257));value.set_interval(y,PPL::Rational_Interval(mpq_class(1,2)));
  PPL::Constraint_System guard;guard.insert(x<=1);guard.insert(2*y<=2);
  value.wrap_assign(PPL::Variables_Set(x),PPL::BITS_8,PPL::UNSIGNED,PPL::OVERFLOW_WRAPS,&guard,0,false);
  return value.OK()&&!value.is_empty()&&value.get_interval(x).is_singleton()
    &&value.get_interval(x).lower()==1&&value.get_interval(y).lower()==mpq_class(1,2);
}
}
int main() {
  if(!numerical_wrapping()||!installed_entry_refinements())return 1;
#ifdef PPL_WRAPPING_MANUAL_INITIALIZATION
  PPL::Init context;
#endif
  return guarded_wrapping()?0:1;
}
