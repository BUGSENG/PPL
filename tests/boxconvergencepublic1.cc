/* Installed Box widening, limiting and narrowing interfaces.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: http://bugseng.com/products/ppl/ . */

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_BOX_CONVERGENCE_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <list>
using namespace Parma_Polyhedra_Library;
namespace {
Rational_Interval interval(int lower,int upper) {
  Rational_Interval result(lower);result.join_assign(upper);return result;
}
Rational_Box box(int lower,int upper) {
  Rational_Box result(1);result.set_interval(Variable(0),interval(lower,upper));return result;
}
/*! @verifies PPL-SPEC-000721 Uses a direct interval widening with bidirectional list thresholds.
    @verifies PPL-SPEC-001034 Uses threshold widening through the installed Box interface.
    @verifies PPL-SPEC-001035 Checks a delay token and the default wrapper.
    @verifies PPL-SPEC-001036 Checks selected fixed limits after widening.
    @verifies PPL-SPEC-001037 Checks complete previous bounds and unbounded-side recovery. */
bool installed_convergence() {
  const Variable x(0);const std::list<mpq_class> thresholds={-4,0,4};
  Rational_Interval factor=interval(-3,3);
  factor.CC76_widening_assign(interval(-1,1),thresholds.begin(),thresholds.end());
  if(factor!=interval(-4,4))return false;
  const Rational_Box previous=box(-1,1);Rational_Box result=box(-3,3);
  result.CC76_widening_assign(previous,thresholds.begin(),thresholds.end());
  if(result.get_interval(x)!=interval(-4,4))return false;
  unsigned tokens=1;result=box(-3,3);result.CC76_widening_assign(previous,&tokens);
  if(tokens!=0||result.get_interval(x)!=interval(-3,3))return false;
  result.widening_assign(previous,&tokens);
  if(!result.is_universe()||tokens!=0)return false;
  tokens=2;result=box(-1,1);result.widening_assign(box(0,0),&tokens);
  if(tokens!=2||result.get_interval(x)!=interval(-1,1))return false;
  Constraint_System limits;limits.insert(x>=-5);limits.insert(x<=5);
  result=box(-3,3);result.limited_CC76_extrapolation_assign(previous,limits);
  if(result.get_interval(x)!=interval(-5,5))return false;
  result=box(-3,3);result.CC76_narrowing_assign(box(-5,5));
  if(result.get_interval(x)!=interval(-5,5))return false;
  result=box(-3,3);result.CC76_narrowing_assign(Rational_Box(1));
  return result.OK()&&result.get_interval(x)==interval(-3,3)
    &&previous.get_interval(x)==interval(-1,1);
}
}
int main() {
#ifdef PPL_BOX_CONVERGENCE_MANUAL_INITIALIZATION
  initialize();
#endif
  const bool result=installed_convergence();
#ifdef PPL_BOX_CONVERGENCE_MANUAL_INITIALIZATION
  finalize();
#endif
  if(!result)std::cerr<<"Installed Box convergence interfaces failed.\n";
  return result?0:1;
}
