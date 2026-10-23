/* Internal interval boundary normalization, transforms and cut extrema.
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


#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl-config.h"
#include "Rational_Interval.hh"
#include "Integer_Interval.hh"
#include "Checked_Number_inlines.hh"
#include "checked_numeric_limits.hh"
#include "Interval_inlines.hh"
#include "intervalboundaryupdateoracle.hh"
#include <cfenv>
#include <iostream>
using namespace Parma_Polyhedra_Library;
namespace NB=Parma_Polyhedra_Library::Boundary_NS;
namespace {
using namespace Interval_Boundary_Update_Oracle;
using M=Info<true,true,false>;using C=Info<true,false,false>;
using E=Info<false,true,true>;using ME=Info<true,true,true>;
using Q=Checked_Number<mpq_class,Extended_Number_Policy>;
struct Relation_Row {Result input;bool strict;};
/*! @verifies PPL-SPEC-001082 */
bool normalized_numerical_results() {
  const Relation_Row lower[]={{V_EQ,false},{V_GE,false},{V_GT,true}};
  const Relation_Row upper[]={{V_EQ,false},{V_LE,false},{V_LT,true}};
  for(auto side:{NB::LOWER,NB::UPPER})for(bool existing:{false,true})for(bool open:{false,true}) {
    const Relation_Row*rows=side==NB::LOWER?lower:upper;
    for(unsigned i=0;i!=3;++i) {
      mpq_class value=1;M info;initialize_target(value,info,side);info.set_boundary_property(side,NB::OPEN,existing);
      M expected=info;expected.set_boundary_property(side,NB::OPEN,existing||open||rows[i].strict);
      const std::string payload=scalar_record(value);
      const Result result=NB::adjust_boundary(side,value,info,open,rows[i].input);
      const Result wanted=rows[i].input;
      if(result!=wanted||scalar_record(value)!=payload||flags(info)!=flags(expected))return false;
    }
    {
      int value=side==NB::LOWER?std::numeric_limits<int>::max():std::numeric_limits<int>::min();
      const int payload=value;M info;initialize_target(value,info,side);value=payload;
      info.set_boundary_property(side,NB::OPEN,existing);M expected=info;
      expected.set_boundary_property(side,NB::OPEN,true);
      const Result overflow=side==NB::LOWER?V_GT_SUP:V_LT_INF;
      const Result wanted=side==NB::LOWER?V_GT:V_LT;
      if(NB::adjust_boundary(side,value,info,open,overflow)!=wanted
          ||value!=payload||flags(info)!=flags(expected))return false;
    }
    for(bool strict:{false,true})for(bool unrepresentable:{false,true}) {
      mpq_class value=42;M info;initialize_target(value,info,side);info.set_boundary_property(side,NB::OPEN,existing);
      M expected=info;expected.set_boundary_property(side,NB::SPECIAL,true);
      expected.set_boundary_property(side,NB::OPEN,existing||open||strict);
      Result input=side==NB::LOWER?(strict?V_GT_MINUS_INFINITY:V_EQ_MINUS_INFINITY)
                                :(strict?V_LT_PLUS_INFINITY:V_EQ_PLUS_INFINITY);
      if(unrepresentable)input=input|V_UNREPRESENTABLE;
      const std::string payload=scalar_record(value);
      if(NB::adjust_boundary(side,value,info,open,input)!=V_EQ
          ||scalar_record(value)!=payload||flags(info)!=flags(expected))return false;
    }
    for(bool reverse:{false,true})for(bool strict:{false,true}) {
      if(reverse&&strict)continue;Q value;E info;initialize_target(value,info,side);
      const int sign=(side==NB::LOWER?-1:1)*(reverse?-1:1);
      if(sign<0)assign_r(value,MINUS_INFINITY,ROUND_NOT_NEEDED);else assign_r(value,PLUS_INFINITY,ROUND_NOT_NEEDED);
      info.set_boundary_property(side,NB::OPEN,existing);E expected=info;
      expected.set_boundary_property(side,NB::OPEN,existing||open||strict);
      const Result input=sign<0?(strict?V_GT_MINUS_INFINITY:V_EQ_MINUS_INFINITY)
                              :(strict?V_LT_PLUS_INFINITY:V_EQ_PLUS_INFINITY);
      const std::string payload=scalar_record(value);
      if(NB::adjust_boundary(side,value,info,open,input)!=input
          ||scalar_record(value)!=payload||flags(info)!=flags(expected))return false;
    }
  }
  return true;
}
template<typename To,typename TI,typename From,typename FI>
bool assignment_case(const Boundary<From,FI>&source,bool shrink) {
  To output;TI info;initialize_target(output,info,source.side);const TI entry=info;
  const Cut expected=requested(source.cut,source.side,shrink);
  if(!can_encode<To,TI>(expected,source.side))return true;
  const std::string value=scalar_record(source.value),information=flags(source.info);
  const Result r=NB::assign(source.side,output,info,source.side,source.value,source.info,shrink);
  const Cut actual=observe(source.side,output,info);
  if(!encloses(actual,expected,source.side)
      ||(exact_cut<To,TI>(expected,source.side)&&compare(actual,expected)!=0)
      ||!unrelated(info,entry,source.side)||scalar_record(source.value)!=value||flags(source.info)!=information)return false;
  return r!=V_NAN&&finite_result_holds(r,actual,expected);
}
template<typename To,typename TI,typename From,typename FI>bool assignment_profiles() {
  for(const auto&source:finite_cases<From,FI>())for(bool shrink:{false,true})
    if(!assignment_case<To,TI>(source,shrink))return false;
  return true;
}
/*! @verifies PPL-SPEC-001082
    @verifies PPL-SPEC-001083 */
bool outward_assignment_and_infinity_encoding() {
  if(!assignment_profiles<mpq_class,M,mpq_class,M>()
      ||!assignment_profiles<int,M,mpq_class,M>()
      ||!assignment_profiles<mpz_class,C,mpq_class,M>()
      ||!assignment_profiles<Q,E,mpq_class,M>()
      ||!assignment_profiles<mpq_class,M,int,M>())return false;
  for(auto side:{NB::LOWER,NB::UPPER}) {
    const Cut ordinary{side==NB::LOWER?-1:1,0,open_rank(side)};
    if(!assignment_case<mpq_class,M>(make<mpq_class,M>(ordinary,side),false)
        ||!assignment_case<Q,E>(make<mpq_class,M>(ordinary,side),false))return false;
    const Cut included{side==NB::LOWER?-1:1,0,0};
    if(!assignment_case<mpq_class,ME>(make<mpq_class,ME>(included,side),false))return false;
    for(int sign:{-1,1})for(bool open:{false,true}) {
      const Cut numeric{sign,0,open?open_rank(side):0};
      if(!assignment_case<Q,E>(make<Q,E>(numeric,side),false))return false;
      if(sign==(side==NB::LOWER?-1:1)
          &&!assignment_case<mpq_class,ME>(make<Q,E>(numeric,side),false))return false;
    }
  }
  return true;
}
template<typename To,typename TI,typename From,typename FI>
bool transform_case(const Boundary<From,FI>&source,bool negation) {
  const auto side=opposite(source.side);const Cut expected=negation?inverted(source.cut):complemented(source.cut,side);
  if(!can_encode<To,TI>(expected,side))return true;
  // The signed-infinity setters require an open infinity on its natural side.
  if(!negation&&expected.infinity&&expected.rank
      &&expected.infinity!=(side==NB::LOWER?-1:1))return true;
  To output;TI info;initialize_target(output,info,side);const TI entry=info;
  const std::string value=scalar_record(source.value),information=flags(source.info);
  Result r;
  if constexpr (std::is_same<typename Storage<To>::Type,
                             typename Storage<From>::Type>::value) {
    r=negation?NB::neg_assign(side,output,info,source.side,source.value,source.info)
              :NB::complement(side,output,info,source.side,source.value,source.info);
  }
  else {
    if(negation)return false;
    r=NB::complement(side,output,info,source.side,source.value,source.info);
  }
  const Cut actual=observe(side,output,info);
  return r!=V_NAN&&finite_result_holds(r,actual,expected)&&encloses(actual,expected,side)
    &&(!exact_cut<To,TI>(expected,side)||compare(actual,expected)==0)
    &&unrelated(info,entry,side)&&scalar_record(source.value)==value&&flags(source.info)==information;
}
template<typename To,typename TI,typename From,typename FI>bool transform_profiles() {
  for(const auto&source:finite_cases<From,FI>()) {
    if(!transform_case<To,TI>(source,false))return false;
    if constexpr (std::is_same<typename Storage<To>::Type,
                               typename Storage<From>::Type>::value)
      if(!transform_case<To,TI>(source,true))return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001082
    @verifies PPL-SPEC-001084 */
bool complementary_and_additively_inverted_cuts() {
  if(!transform_profiles<mpq_class,M,mpq_class,M>()
      ||!transform_profiles<int,M,mpq_class,M>()
      ||!transform_profiles<mpz_class,C,mpq_class,M>()
      ||!transform_profiles<Q,E,mpq_class,M>())return false;
  for(auto side:{NB::LOWER,NB::UPPER})for(int sign:{-1,1})for(bool open:{false,true}) {
    const auto source=make<Q,E>(Cut{sign,0,open?open_rank(side):0},side);
    if(!transform_case<Q,E>(source,false)||!transform_case<Q,E>(source,true))return false;
  }
  for(auto side:{NB::LOWER,NB::UPPER}) {
    const auto source=make<mpq_class,M>(Cut{side==NB::LOWER?-1:1,0,open_rank(side)},side);
    if(!transform_case<mpq_class,M>(source,true))return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001083
    @verifies PPL-SPEC-001084 */
bool composed_properties_and_scalar_aliases() {
  for(auto side:{NB::LOWER,NB::UPPER}) {
    mpq_class source=1;M from;from.clear();M target;target.clear();target.set_boundary_property(side,NB::OPEN,true);
    mpq_class to=2;const M expected=target;
    if(NB::assign(side,to,target,side,source,from)!=V_EQ||to!=1||flags(target)!=flags(expected))return false;
    target.set_boundary_property(side,NB::SPECIAL,true);const M retained=target;
    if(NB::assign(side,to,target,side,source,from)!=V_EQ||to!=1||flags(target)!=flags(retained))return false;
    for(const auto&entry:finite_cases<mpq_class,M>())if(entry.side==side) {
      auto value=entry;const std::string saved=scalar_record(value.value);const M original=value.info;
      if(NB::assign(side,value.value,value.info,side,value.value,value.info)!=V_EQ
          ||scalar_record(value.value)!=saved||flags(value.info)!=flags(original))return false;
      for(bool negation:{false,true}) {
        value=entry;const auto destination=opposite(side);value.info.clear_boundary_properties(destination);
        const Cut wanted=negation?inverted(entry.cut):complemented(entry.cut,destination);
        const Result r=negation?NB::neg_assign(destination,value.value,value.info,side,value.value,value.info)
                               :NB::complement(destination,value.value,value.info,side,value.value,value.info);
        if(r!=V_EQ||compare(observe(destination,value.value,value.info),wanted)!=0
            ||value.info.get_boundary_property(side,NB::OPEN)!=entry.info.get_boundary_property(side,NB::OPEN))return false;
      }
    }
  }
  return true;
}
template<typename To,typename TI,typename From,typename FI>
bool binary_extrema(const std::vector<Boundary<From,FI>>&values) {
  for(const auto&a:values)for(const auto&b:values)for(bool maximum:{false,true}) {
    const int order=compare(a.cut,b.cut);
    const auto&chosen=(maximum?order>0:order<0)?a:b;
    if(!can_encode<To,TI>(chosen.cut,chosen.side))continue;
    To output;TI info;initialize_target(output,info,chosen.side);const TI entry=info;
    const std::string av=scalar_record(a.value),bv=scalar_record(b.value);
    const std::string ai=flags(a.info),bi=flags(b.info);
    const Result r=maximum?NB::max_assign(chosen.side,output,info,a.side,a.value,a.info,b.side,b.value,b.info)
                          :NB::min_assign(chosen.side,output,info,a.side,a.value,a.info,b.side,b.value,b.info);
    const Cut actual=observe(chosen.side,output,info);
    if(r==V_NAN||!finite_result_holds(r,actual,chosen.cut)
        ||!encloses(actual,chosen.cut,chosen.side)
        ||(exact_cut<To,TI>(chosen.cut,chosen.side)&&compare(actual,chosen.cut)!=0)
        ||!unrelated(info,entry,chosen.side)||scalar_record(a.value)!=av
        ||scalar_record(b.value)!=bv||flags(a.info)!=ai||flags(b.info)!=bi)return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001083
    @verifies PPL-SPEC-001085 */
bool independent_extrema_and_admitted_aliases() {
  const auto values=finite_cases<mpq_class,M>();
  if(!binary_extrema<int,M>(values))return false;
  auto extended=finite_cases<Q,E>();
  for(auto side:{NB::LOWER,NB::UPPER})for(int sign:{-1,1})for(bool open:{false,true})
    extended.push_back(make<Q,E>(Cut{sign,0,open?open_rank(side):0},side));
  if(!binary_extrema<Q,E>(extended))return false;
  for(const auto&a:extended)for(const auto&b:extended)for(bool maximum:{false,true}) {
    const int order=compare(a.cut,b.cut);const bool wins=maximum?order<0:order>0;
    if(wins&&a.side!=b.side)continue;
    auto update=a;const E original=update.info;const auto&expected=wins?b:a;
    const Result r=maximum?NB::max_assign(a.side,update.value,update.info,b.side,b.value,b.info)
                          :NB::min_assign(a.side,update.value,update.info,b.side,b.value,b.info);
    if(compare(observe(a.side,update.value,update.info),expected.cut)!=0
        ||!unrelated(update.info,original,a.side)||(!wins&&(r!=V_EQ||flags(update.info)!=flags(original))))return false;
  }
  for(const auto&a:values)for(const auto&b:values)for(bool maximum:{false,true}) {
    const int order=compare(a.cut,b.cut);const auto&chosen=(maximum?order>0:order<0)?a:b;
    mpq_class output;M info;initialize_target(output,info,chosen.side);const M entry=info;
    const Result r=maximum?NB::max_assign(chosen.side,output,info,a.side,a.value,a.info,b.side,b.value,b.info)
                          :NB::min_assign(chosen.side,output,info,a.side,a.value,a.info,b.side,b.value,b.info);
    if(r!=V_EQ||compare(observe(chosen.side,output,info),chosen.cut)!=0||!unrelated(info,entry,chosen.side))return false;
    const bool wins=maximum?order<0:order>0;
    if(wins&&a.side!=b.side)continue;
    auto update=a;const M old=update.info;
    const Result u=maximum?NB::max_assign(a.side,update.value,update.info,b.side,b.value,b.info)
                          :NB::min_assign(a.side,update.value,update.info,b.side,b.value,b.info);
    const auto&expected=wins?b:a;
    if(u!=V_EQ||compare(observe(a.side,update.value,update.info),expected.cut)!=0
        ||!unrelated(update.info,old,a.side)||(!wins&&flags(update.info)!=flags(old)))return false;
  }
  for(const auto&entry:values)for(bool maximum:{false,true}) {
    auto self=entry;const M flags_before=self.info;
    const Result r=maximum?NB::max_assign(self.side,self.value,self.info,self.side,self.value,self.info)
                          :NB::min_assign(self.side,self.value,self.info,self.side,self.value,self.info);
    if(r!=V_EQ||compare(observe(self.side,self.value,self.info),entry.cut)!=0||flags(self.info)!=flags(flags_before))return false;
  }
  for(auto side:{NB::LOWER,NB::UPPER})for(bool maximum:{false,true}) {
    mpq_class output=maximum?1:2,source=maximum?2:1;M shared;shared.clear();
    const Result r=maximum?NB::max_assign(side,output,shared,side,source,shared)
                          :NB::min_assign(side,output,shared,side,source,shared);
    if(r!=V_EQ||output!=source||shared.get_boundary_property(side,NB::OPEN))return false;
    shared.set_boundary_property(side,NB::OPEN,true);output=maximum?1:2;
    const Result b=maximum?NB::max_assign(side,output,shared,side,output,shared,side,source,shared)
                          :NB::min_assign(side,output,shared,side,output,shared,side,source,shared);
    if(b!=V_EQ||output!=source||!shared.get_boundary_property(side,NB::OPEN))return false;
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
template<typename F>bool second_source_ties() {
  using Closed=Info<false,false,false>;
  const long long first=1;const F second=1;
  for(auto side:{NB::LOWER,NB::UPPER})for(bool maximum:{false,true}) {
    Closed target,info1,info2;target.clear();info1.clear();info2.clear();F output=0;
    const Result result=maximum?NB::max_assign(side,output,target,side,first,info1,side,second,info2)
                               :NB::min_assign(side,output,target,side,first,info1,side,second,info2);
    if(result!=V_EQ||output!=1||first!=1||second!=1)return false;
  }
  return true;
}
template<typename F>bool floating_profile() {
  using FI=Info<false,true,false>;
  return assignment_profiles<F,FI,mpq_class,M>()
    &&assignment_profiles<mpq_class,M,F,FI>()
    &&transform_profiles<F,FI,mpq_class,M>()
    &&transform_profiles<mpq_class,M,F,FI>()
    &&second_source_ties<F>();
}
#endif
/*! @verifies PPL-SPEC-001082
    @verifies PPL-SPEC-001083
    @verifies PPL-SPEC-001084 */
bool floating_conversions_and_environment() {
  bool ok=true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;if(std::feholdexcept(&saved)!=0)return false;
  if(std::fesetround(FE_UPWARD)!=0){std::fesetenv(&saved);return false;}
#if PPL_SUPPORTED_FLOAT
  ok=floating_profile<float>()&&ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok=floating_profile<double>()&&ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok=floating_profile<long double>()&&ok;
#endif
  if(std::fegetround()!=FE_UPWARD)ok=false;if(std::fesetenv(&saved)!=0)ok=false;
#endif
  return ok;
}
template<bool Open>struct Strict_Update_Policy:Policy<true,Open,false> {
  static constexpr bool check_inexact=true;
};
template<bool Open>using Strict_Update_Info=Interval_Info_Bitset<unsigned,Strict_Update_Policy<Open>>;
template<bool Open>bool strict_policy_conversions() {
  using SI=Strict_Update_Info<Open>;
  for(auto source_side:{NB::LOWER,NB::UPPER})for(int sign:{-1,1})for(bool source_open:{false,true})for(bool complement:{false,true}) {
    const auto source=make<mpq_class,M>(Cut{0,mpq_class(sign,3),source_open?open_rank(source_side):0},source_side);
    const auto side=complement?opposite(source_side):source_side;
    const Cut expected=complement?complemented(source.cut,side):source.cut;
    int output=-17;SI info;initialize_target(output,info,side);const SI entry=info;
    const auto value=scalar_record(source.value),properties=flags(source.info);
    const Result r=complement?NB::complement(side,output,info,source.side,source.value,source.info)
      :NB::assign(side,output,info,source.side,source.value,source.info);
    const Result wanted=side==NB::LOWER?V_GT:V_LT;
    const int expected_payload=side==NB::LOWER?(sign<0?-1:0):(sign<0?0:1);
    if(r!=wanted||output!=expected_payload||!encloses(observe(side,output,info),expected,side)
       ||!unrelated(info,entry,side)||scalar_record(source.value)!=value||flags(source.info)!=properties)return false;
  }
  return transform_profiles<mpq_class,SI,mpq_class,M>();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
template<typename F>bool observable_strict_conversion_type() {
  using SI=Strict_Update_Info<false>;
  for(auto source_side:{NB::LOWER,NB::UPPER})for(bool complement:{false,true}) {
    const long long source=1;C from;from.clear();const auto source_flags=flags(from);
    const auto side=complement?opposite(source_side):source_side;
    F output=0;SI info;initialize_target(output,info,side);const SI entry=info;
    const Result r=complement?NB::complement(side,output,info,source_side,source,from)
      :NB::assign(side,output,info,source_side,source,from);
    if(r!=V_EQ||output!=1||source!=1||flags(from)!=source_flags||!unrelated(info,entry,side))return false;
  }
  return true;
}
#endif
bool observable_strict_conversion_probe() {
  bool okay=true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;if(std::feholdexcept(&saved)!=0)return false;
  if(std::fesetround(FE_UPWARD)!=0){std::fesetenv(&saved);return false;}
#if PPL_SUPPORTED_FLOAT
  okay=observable_strict_conversion_type<float>()&&okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay=observable_strict_conversion_type<double>()&&okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay=observable_strict_conversion_type<long double>()&&okay;
#endif
  if(std::fegetround()!=FE_UPWARD)okay=false;if(std::fesetenv(&saved)!=0)okay=false;
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001082
    @verifies PPL-SPEC-001083
    @verifies PPL-SPEC-001084 */
bool strict_policy_and_metadata_complement() {
  if(!strict_policy_conversions<false>()||!strict_policy_conversions<true>()
     ||!transform_profiles<mpq_class,C,mpq_class,M>())return false;
  for(auto side:{NB::LOWER,NB::UPPER}) {
    const auto source=make<mpq_class,M>(Cut{side==NB::LOWER?-1:1,0,open_rank(side)},side);
    if(!transform_case<Q,E>(source,false))return false;
    if(!assignment_case<mpq_class,M>(source,true))return false;
  }
  return observable_strict_conversion_probe();
}

}
int main(){const bool outcomes[]={normalized_numerical_results(),outward_assignment_and_infinity_encoding(),
  complementary_and_additively_inverted_cuts(),composed_properties_and_scalar_aliases(),
  independent_extrema_and_admitted_aliases(),floating_conversions_and_environment(),strict_policy_and_metadata_complement()};
  const char*names[]={"normalized_numerical_results","outward_assignment_and_infinity_encoding",
    "complementary_and_additively_inverted_cuts","composed_properties_and_scalar_aliases",
    "independent_extrema_and_admitted_aliases","floating_conversions_and_environment","strict_policy_and_metadata_complement"};
  bool ok=true;for(unsigned i=0;i!=7;++i)if(!outcomes[i]){std::cerr<<names[i]<<" failed\n";ok=false;}return ok?0:1;
}
