/* Interval quantifiers against independent real endpoint predicates.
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


#include "ppl-config.h"
#include "Rational_Interval.hh"
#include "Integer_Interval.hh"
#include <limits>
#include <array>
#include <iostream>
#include <vector>
using namespace Parma_Polyhedra_Library;
namespace {
struct Model { int lo,hi; bool open_lo,open_hi,empty; };
const std::array<mpq_class,11> samples{{-3,-2,mpq_class(-3,2),-1,
  mpq_class(-1,2),0,mpq_class(1,2),1,mpq_class(3,2),2,3}};
bool member(const Model& x,const mpq_class& q) {
  return !x.empty && (x.lo==-3 || q>x.lo || (q==x.lo&&!x.open_lo))
    && (x.hi==3 || q<x.hi || (q==x.hi&&!x.open_hi));
}
unsigned mask(const Model& x) {
  unsigned result=0;
  for(unsigned n=0;n<samples.size();++n)
    if(member(x,samples[n])) result|=1U<<n;
  return result;
}
Model hull(unsigned bits) {
  if(!bits) return {0,0,false,false,true};
  unsigned first=0,last=10;
  while(!(bits&(1U<<first))) ++first;
  while(!(bits&(1U<<last))) --last;
  const int lo=first==0?-3:static_cast<int>((first+1)/2)-3;
  const int hi=last==10?3:static_cast<int>(last/2)-2;
  return {lo,hi,first%2==0,last%2==0,false};
}
std::vector<Model> models() {
  std::vector<Model> result{{0,0,false,false,true}};
  for(int lo=-3;lo<=2;++lo) for(int hi=lo;hi<=3;++hi) {
    if(hi==-3 || lo==3) continue;
    for(bool ol:{false,true}) for(bool oh:{false,true}) {
      if((lo==-3&&ol)||(hi==3&&oh)) continue;
      result.push_back({lo,hi,ol,oh,lo==hi&&(ol||oh)});
    }
  }
  return result;
}
Rational_Interval interval(const Model& model) {
  Rational_Interval value(model.empty?EMPTY:UNIVERSE);
  if(!model.empty) {
    if(model.lo!=-3) value.add_constraint(i_constraint(
      model.open_lo?GREATER_THAN:GREATER_OR_EQUAL,model.lo));
    if(model.hi!=3) value.add_constraint(i_constraint(
      model.open_hi?LESS_THAN:LESS_OR_EQUAL,model.hi));
  }
  return value;
}
bool matches(const Rational_Interval& value,const Model& model) {
  if(!value.OK()||value.is_empty()!=model.empty) return false;
  if(model.empty) return true;
  if(value.lower_is_boundary_infinity()!=(model.lo==-3)
      || value.upper_is_boundary_infinity()!=(model.hi==3)) return false;
  if(model.lo!=-3 && (value.lower()!=model.lo
      ||value.lower_is_open()!=model.open_lo)) return false;
  if(model.hi!=3 && (value.upper()!=model.hi
      ||value.upper_is_open()!=model.open_hi)) return false;
  for(const mpq_class& q:samples)
    if(value.contains(q)!=member(model,q)) return false;
  return true;
}


constexpr std::array<Relation_Symbol,6> relations{{LESS_THAN,LESS_OR_EQUAL,
  GREATER_THAN,GREATER_OR_EQUAL,EQUAL,NOT_EQUAL}};
bool satisfies(const Model& witness,const mpq_class& a,unsigned relation,
               bool universal) {
  if(witness.empty) return universal;
  if(universal) switch(relation) {
    case 0:return witness.lo!=-3 && (a<witness.lo || (a==witness.lo&&witness.open_lo));
    case 1:return witness.lo!=-3 && a<=witness.lo;
    case 2:return witness.hi!=3 && (a>witness.hi || (a==witness.hi&&witness.open_hi));
    case 3:return witness.hi!=3 && a>=witness.hi;
    case 4:return witness.lo==witness.hi&&!witness.open_lo&&!witness.open_hi&&a==witness.lo;
    case 5:return !member(witness,a);
  }
  else switch(relation) {
    case 0:return witness.hi==3 || a<witness.hi;
    case 1:return witness.hi==3 || a<witness.hi || (a==witness.hi&&!witness.open_hi);
    case 2:return witness.lo==-3 || a>witness.lo;
    case 3:return witness.lo==-3 || a>witness.lo || (a==witness.lo&&!witness.open_lo);
    case 4:return member(witness,a);
    case 5:return witness.lo!=witness.hi || !member(witness,a);
  }
  return false;
}
Model refined(const Model& original,const Model& witness,unsigned relation,
              bool universal) {
  unsigned bits=0;
  for(unsigned n=0;n<samples.size();++n)
    if(member(original,samples[n])&&satisfies(witness,samples[n],relation,universal))
      bits|=1U<<n;
  return hull(bits);
}
bool quantifier_matrix(bool universal) {
  const auto values=models();
  for(const Model& original:values) for(const Model& witness:values) {
    for(unsigned r=0;r<relations.size();++r) {
      Rational_Interval actual=interval(original),other=interval(witness);
      if(universal) actual.refine_universal(relations[r],other);
      else actual.refine_existential(relations[r],other);
      if(!matches(actual,refined(original,witness,r,universal))
          ||!matches(other,witness)) {
        std::cerr<<"universal="<<universal<<" relation="<<r
          <<" original="<<mask(original)<<" witness="<<mask(witness)<<'\n';
        return false;
      }
    }
  }
  for(const Model& original:values) for(unsigned r=0;r<relations.size();++r) {
    Rational_Interval actual=interval(original);
    const bool finite_extremum=r==0?original.hi!=3:r==2?original.lo!=-3:true;
    if(universal||finite_extremum) {
      if(universal) actual.refine_universal(relations[r],actual);
      else actual.refine_existential(relations[r],actual);
      if(!matches(actual,refined(original,original,r,universal))) {
        std::cerr<<"alias universal="<<universal<<" relation="<<r
          <<" original="<<mask(original)<<'\n';return false;
      }
    }
    for(int n=-2;n<=2;++n) {
      actual=interval(original);
      if(universal) actual.refine_universal(relations[r],n);
      else actual.refine_existential(relations[r],n);
      if(!matches(actual,refined(original,{n,n,false,false,false},r,universal))) {
        std::cerr<<"scalar universal="<<universal<<" relation="<<r
          <<" original="<<mask(original)<<" scalar="<<n<<'\n';return false;
      }
    }
  }
  return true;
}
/*! @verifies PPL-SPEC-000716 Checks six existential relations against exact independent endpoint predicates, including empty witnesses, rays and aliases. */
bool existential_refinement() { return quantifier_matrix(false); }
/*! @verifies PPL-SPEC-000717 Checks six universal relations, vacuity, endpoint attainment, scalar witnesses and aliases. */
bool universal_refinement() { return quantifier_matrix(true); }

struct Native_Closed_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special=false,store_open=false;
};
using Native_Closed=Interval<int,Interval_Info_Bitset<unsigned,Native_Closed_Policy>>;
template <typename I> bool inexact_integer_cutoffs() {
  const mpq_class lo(-1,3),hi(1,3);
  Rational_Interval witness(lo);witness.join_assign(hi);
  for(bool universal:{false,true})for(unsigned r=0;r<relations.size();++r) {
    I value;
    value.build(i_constraint(GREATER_OR_EQUAL,-2),i_constraint(LESS_OR_EQUAL,2));
    if(universal)value.refine_universal(relations[r],witness);
    else value.refine_existential(relations[r],witness);
    if(r<4) {
      const int lower=r<2?-2:(universal?0:-1);
      const int upper=r<2?(universal?0:1):2;
      if(value.is_empty()||value.lower()!=lower||value.upper()!=upper)return false;
      for(int n=-24;n<=24;++n) {
        mpq_class candidate(n,12);candidate.canonicalize();
        const bool satisfies=r==0?candidate<(universal?lo:hi)
          :r==1?candidate<=(universal?lo:hi)
          :r==2?candidate>(universal?hi:lo):candidate>=(universal?hi:lo);
        if(satisfies&&!value.contains(candidate))return false;
      }
    }
    else if(r==4) {
      if(universal) {if(!value.is_empty())return false;}
      else if(value.lower()!=-1||value.upper()!=1)return false;
    }
    else if(value.lower()!=-2||value.upper()!=2)return false;
    for(const mpq_class& cutoff:{lo,hi}) {
      value.build(i_constraint(GREATER_OR_EQUAL,-2),i_constraint(LESS_OR_EQUAL,2));
      if(universal)value.refine_universal(relations[r],cutoff);
      else value.refine_existential(relations[r],cutoff);
      if(r<4) {
        const int lower=r<2?-2:(cutoff<0?-1:0);
        const int upper=r<2?(cutoff<0?0:1):2;
        if(value.lower()!=lower||value.upper()!=upper)return false;
      }
      else if(r==4) {
        if(value.lower()!=(cutoff<0?-1:0)||value.upper()!=(cutoff<0?0:1))return false;
      }
      else if(value.lower()!=-2||value.upper()!=2)return false;
    }
    if(witness.lower()!=lo||witness.upper()!=hi)return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-000716 Checks outward integer endpoint conversion for existential rational witnesses.
    @verifies PPL-SPEC-000717 Checks outward integer endpoint conversion for universal rational witnesses.
*/
bool mixed_integer_receivers() {
  return inexact_integer_cutoffs<Native_Closed>()
    && inexact_integer_cutoffs<Integer_Interval>();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
struct Extended_Open_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special=false,may_contain_infinity=true;
};
template <typename F> struct Extended_Model {
  F lo,hi;bool open_lo,open_hi,empty;
};
template <typename F> bool ext_member(const Extended_Model<F>& m,F a) {
  return !m.empty&&(a>m.lo||(a==m.lo&&!m.open_lo))
    &&(a<m.hi||(a==m.hi&&!m.open_hi));
}
template <typename F> bool ext_predicate(const Extended_Model<F>& m,F a,
                                        unsigned r,bool universal) {
  if(m.empty)return universal;
  const bool singleton=m.lo==m.hi&&!m.open_lo&&!m.open_hi;
  if(universal)switch(r) {
    case 0:return a<m.lo||(a==m.lo&&m.open_lo);
    case 1:return a<=m.lo;
    case 2:return a>m.hi||(a==m.hi&&m.open_hi);
    case 3:return a>=m.hi;
    case 4:return singleton&&a==m.lo;
    case 5:return !ext_member(m,a);
  }
  else switch(r) {
    case 0:return a<m.hi;
    case 1:return a<m.hi||(a==m.hi&&!m.open_hi);
    case 2:return a>m.lo;
    case 3:return a>m.lo||(a==m.lo&&!m.open_lo);
    case 4:return ext_member(m,a);
    case 5:return !singleton||a!=m.lo;
  }
  return false;
}
template <typename F> using Extended_Interval=
  Interval<F,Interval_Info_Bitset<unsigned,Extended_Open_Policy>>;
template <typename F> Extended_Interval<F> ext_interval(const Extended_Model<F>& m) {
  Extended_Interval<F> result(EMPTY);
  if(!m.empty) {
    result.lower()=m.lo;result.upper()=m.hi;
    result.info().set_boundary_property(LOWER,OPEN,m.open_lo);
    result.info().set_boundary_property(UPPER,OPEN,m.open_hi);
  }
  return result;
}
template <typename F> bool extended_quantifier_matrix() {
  const F infinity=std::numeric_limits<F>::infinity();
  const std::array<F,13> candidates{{-infinity,F(-3),F(-2),F(-1.5),F(-1),
    F(-0.5),F(0),F(0.5),F(1),F(1.5),F(2),F(3),infinity}};
  const std::array<Extended_Model<F>,10> values{{
    {-infinity,infinity,false,false,false},
    {-infinity,infinity,true,true,false},
    {-infinity,F(0),true,false,false},
    {F(0),infinity,false,true,false},
    {-infinity,-infinity,false,false,false},
    {infinity,infinity,false,false,false},
    {F(-2),F(2),false,false,false},
    {F(-1),F(1),true,true,false},
    {F(0),F(0),false,false,false},
    {F(0),F(0),false,false,true}}};
  for(bool universal:{false,true})for(const auto& receiver:values)
    for(const auto& witness:values)for(unsigned r=0;r<relations.size();++r) {
      auto actual=ext_interval(receiver);const auto source=ext_interval(witness);
      unsigned bits=0;
      for(unsigned n=0;n<candidates.size();++n)
        if(ext_member(receiver,candidates[n])
            &&ext_predicate(witness,candidates[n],r,universal))bits|=1U<<n;
      if(universal)actual.refine_universal(relations[r],source);
      else actual.refine_existential(relations[r],source);
      if(!actual.OK()||actual.is_empty()!=(bits==0))return false;
      if(bits) {
        unsigned first=0,last=12;
        while(!(bits&(1U<<first)))++first;
        while(!(bits&(1U<<last)))--last;
        const F lower=first==1?-infinity:first%2?candidates[first-1]:candidates[first];
        const F upper=last==11?infinity:last%2?candidates[last+1]:candidates[last];
        if(actual.lower()!=lower||actual.upper()!=upper
            ||actual.lower_is_open()!=(first%2!=0)
            ||actual.upper_is_open()!=(last%2!=0))return false;
        for(unsigned n=0;n<candidates.size();++n)
          if(actual.contains(candidates[n])!=(n>=first&&n<=last))return false;
      }
      if(!source.OK()||source.is_empty()!=witness.empty)return false;
      if(!witness.empty&&(source.lower()!=witness.lo||source.upper()!=witness.hi
          ||source.lower_is_open()!=witness.open_lo
          ||source.upper_is_open()!=witness.open_hi))return false;
    }
  return true;
}
/*! @verifies PPL-SPEC-000716 Checks included infinities and open unbounded witnesses in existential filtering.
    @verifies PPL-SPEC-000717 Checks each extended universal inequality branch, limit attainment, equality and disequality.
*/
bool extended_quantifiers() {
#if PPL_SUPPORTED_FLOAT
  if(!extended_quantifier_matrix<float>())return false;
#endif
#if PPL_SUPPORTED_DOUBLE
  if(!extended_quantifier_matrix<double>())return false;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if(!extended_quantifier_matrix<long double>())return false;
#endif
  return true;
}
#endif
}
int main() {
  if(!existential_refinement()) return 1;
  if(!universal_refinement()) return 1;
  if(!mixed_integer_receivers()){std::cerr<<"mixed integer receivers failed\n";return 1;}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  if(!extended_quantifiers()){std::cerr<<"extended quantifiers failed\n";return 1;}
#endif
  return 0;
}
