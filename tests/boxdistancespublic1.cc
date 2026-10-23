/* Installed public Box endpoint-tuple distances.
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


#include <ppl.hh>
namespace PPL=Parma_Polyhedra_Library;
namespace {
using Q=PPL::Checked_Number<mpq_class,PPL::Extended_Number_Policy>;
PPL::Rational_Interval interval(mpq_class a,mpq_class b,bool open=false) {
  PPL::Rational_Interval r(a);r.join_assign(b);
  r.info().set_boundary_property(PPL::LOWER,PPL::OPEN,open);
  r.info().set_boundary_property(PPL::UPPER,PPL::OPEN,open);return r;
}
/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool endpoint_history() {
  const unsigned saved=PPL::irrational_precision();PPL::set_irrational_precision(32);
  const PPL::Variable a(0);PPL::Rational_Box x(1),y(1);
  x.set_interval(a,interval(0,1));y.set_interval(a,interval(1,2));
  Q sum,root,maximum;
  bool ok=PPL::rectilinear_distance_assign(sum,x,y,PPL::ROUND_UP)&&sum.raw_value()==2
    &&PPL::euclidean_distance_assign(root,x,y,PPL::ROUND_UP)
    &&root.raw_value()>0&&root.raw_value()*root.raw_value()>=2
    &&PPL::l_infinity_distance_assign(maximum,x,y,PPL::ROUND_DOWN)&&maximum.raw_value()==1;
  mpq_class t0=17,t1=19;
  ok=PPL::rectilinear_distance_assign(sum,x,y,PPL::ROUND_UP,t0,sum.raw_value(),t1)
    &&sum.raw_value()==2&&ok;
  Q zero;y.set_interval(a,interval(0,1,true));
  ok=PPL::euclidean_distance_assign(zero,x,y,PPL::ROUND_DOWN)&&zero.raw_value()==0&&ok;
  const PPL::Rational_Box mismatch(2,PPL::EMPTY);maximum.raw_value()=23;
  const mpq_class saved0=t0,saved1=t1;
  ok=!PPL::l_infinity_distance_assign(maximum,x,mismatch,PPL::ROUND_IGNORE,t0,maximum.raw_value(),t1)
    &&maximum.raw_value()==23&&t0==saved0&&t1==saved1&&ok;
  // Separate ownership records need no distance work when both are empty.
  const PPL::Rational_Box empty(1,PPL::EMPTY);
  ok=PPL::rectilinear_distance_assign(sum,empty,empty,PPL::ROUND_NOT_NEEDED)
    &&sum.raw_value()==0&&ok;
  ok=PPL::l_infinity_distance_assign(maximum,x,empty,PPL::ROUND_UP)
    &&PPL::is_plus_infinity(maximum)&&ok;
  PPL::set_irrational_precision(saved);
  return ok&&x.OK()&&y.OK()&&x.get_interval(a).lower()==0&&x.get_interval(a).upper()==1;
}
}
int main(){return endpoint_history()?0:1;}
