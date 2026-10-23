/* Installed concrete-expression and affine-store interfaces.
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
#define PPL_EXPRESSION_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#define PPL_TEST_EXPRESSION_PUBLIC_HEADER 1
#include "expressionprotocolfixture.hh"
#include <iostream>
namespace PPL=Parma_Polyhedra_Library;
namespace {
using Target=PPL_Test_Expression::Target;
using I=PPL::Rational_Interval;
using F=PPL::Linear_Form<I>;
using Store=std::map<PPL::dimension_type,F>;
class Oracle final:public PPL::FP_Oracle<Target,I>{
public:
  bool get_interval(PPL::dimension_type coordinate,I&out)const override{if(coordinate!=1)return false;out=I(mpq_class(3,7));return true;}
  bool get_fp_constant_value(const PPL::Floating_Point_Constant<Target>&x,I&out)const override{out=x.value;return true;}
  bool get_integer_expr_value(const PPL::Concrete_Expression<Target>&x,I&out)const override{if(!x.template is<PPL::Integer_Constant>())return false;out=x.template as<PPL::Integer_Constant>()->value;return true;}
  bool get_associated_dimensions(const PPL::Approximable_Reference<Target>&x,std::set<PPL::dimension_type>&out)const override{out=x.dimensions;return true;}
};
/*! @verifies PPL-SPEC-000981 Checks modeled 128-bit metadata through the installed header.
    @verifies PPL-SPEC-000982 Checks modeled IBM_DOUBLE metadata independently of numerical availability.
    @verifies PPL-SPEC-000983 Checks category replacement and independent copies.
    @verifies PPL-SPEC-000984 Instantiates the required target adapters.
    @verifies PPL-SPEC-000985 Checks matching target kind/cast identity.
    @verifies PPL-SPEC-000986 Exercises the typed rational oracle callbacks.
    @verifies PPL-SPEC-000987 Checks coordinate-set ownership and identity.
    @verifies PPL-SPEC-000988 Invalidates dependent store entries.
    @verifies PPL-SPEC-000989 Assigns through a same-store borrowed donor.
    @verifies PPL-SPEC-000990 Joins independently owned stores.
*/
bool installed_expression_interfaces(){
  const auto integer=PPL::Concrete_Expression_Type::bounded_integer(PPL::BITS_128,PPL::UNSIGNED,PPL::OVERFLOW_WRAPS);
  auto type=integer;const auto copy=type;type=PPL::Concrete_Expression_Type::floating_point(PPL::IBM_DOUBLE);
  if(!copy.OK()||copy.bounded_integer_type_width()!=PPL::BITS_128||!type.OK()||type.floating_point_format()!=PPL::IBM_DOUBLE)return false;
  PPL::Integer_Constant<Target> i(integer,mpz_class("1267650600228229401496703205377"));
  PPL::Floating_Point_Constant<Target> c(type,I(mpq_class(3,7)));
  PPL::Approximable_Reference<Target> r(type,{1,4});
  PPL::Binary_Operator<Target> b(type,PPL::Binary_Operator<Target>::ADD,&c,&r);
  PPL::Unary_Operator<Target> u(type,PPL::Unary_Operator<Target>::UMINUS,&b);
  PPL::Cast_Operator<Target> cast(type,&i);
  const PPL::Concrete_Expression<Target>&base=b;
  if(!base.template is<PPL::Binary_Operator>()||base.template as<PPL::Binary_Operator>()!=&b||b.left_hand_side()!=&c||b.right_hand_side()!=&r||u.argument()!=&b||cast.argument()!=&i)return false;
  Oracle oracle;I out;std::set<PPL::dimension_type> associated;
  if(!oracle.get_interval(1,out)||out!=I(mpq_class(3,7))||oracle.get_interval(2,out)
      ||!oracle.get_fp_constant_value(c,out)||out!=c.value||!oracle.get_integer_expr_value(i,out)||out!=I(i.value)
      ||!oracle.get_associated_dimensions(r,associated)||associated!=std::set<PPL::dimension_type>({1,4}))return false;
  Store store={{0,F{PPL::Variable(1)}},{1,F{I(7)}},{4,F{PPL::Variable(0)}}};
  PPL::affine_form_image(store,PPL::Variable(0),store.at(1));
  if(store.size()!=2||store.at(0)!=F(I(7))||store.at(1)!=F(I(7)))return false;
  store.emplace(4,F{PPL::Variable(1)});PPL::discard_occurrences(store,PPL::Variable(1));
  Store other={{0,F{I(7)}},{1,F{I(9)}},{8,F{I(7)}}};PPL::upper_bound_assign(store,other);
  return store.size()==1&&store.at(0)==F(I(7))&&other.size()==3;
}
}
int main(){
#ifdef PPL_EXPRESSION_MANUAL_INITIALIZATION
  PPL::initialize();
#endif
  const bool passed=installed_expression_interfaces();
#ifdef PPL_EXPRESSION_MANUAL_INITIALIZATION
  PPL::finalize();
#endif
  if(!passed)std::cerr<<"Installed expression interfaces failed.\n";
  return passed?0:1;
}
