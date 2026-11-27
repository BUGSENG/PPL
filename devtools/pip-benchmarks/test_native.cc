/* Native adapter controls, never a timing campaign.
   Copyright (C) 2026 BUGSENG srl; GNU AGPL version 3 only; see PPL COPYING. */
#define PIP_PHASE_NO_MAIN
#include "phase_driver.cc"
#include PPL_TEST_ALLOCATION_HEADER

namespace {
using namespace Phase;
void require(bool condition, const char* message) {
  if (!condition) throw std::runtime_error(message);
}
std::string fingerprint(const Model& m) {
  std::ostringstream out;
  out << m.vars << ',' << m.params << ',' << m.rows << ',' << m.context_rows;
  for (const auto& c : m.coefficients) out << ';' << c;
  out << '/'; for (const auto& c : m.context) out << ';' << c;
  out << '/'; for (int t : m.types) out << ';' << t;
  out << '/'; for (int t : m.context_types) out << ';' << t;
  return out.str();
}
Model ceiling() {
  Model m; m.vars=1; m.params=1; m.rows=1;
  m.coefficients={2,-1,0}; m.types={1}; return m;
}
Model coupled() {
  Model m; m.vars=2; m.params=1; m.rows=1;
  m.coefficients={1,1,-1,0};m.types={1};return m;
}
Model equality() {
  Model m;m.vars=1;m.params=1;m.rows=1;m.context_rows=1;
  m.coefficients={1,-1,1};m.types={0};m.context={1,-1};m.context_types={1};return m;
}
Model infeasible() {
  Model m;m.vars=1;m.params=0;m.rows=1;m.coefficients={0,-1};m.types={1};return m;
}
Model empty_context() {
  Model m;m.vars=1;m.params=1;m.context_rows=1;
  m.context={-1,-1};m.context_types={1};return m;
}
unsigned generic_controls(Backend engine) {
  unsigned checks=0;Runtime runtime(engine);
  for (const auto& model : {ceiling(),coupled(),equality(),infeasible(),empty_context()}) {
    const auto saved=fingerprint(model);Work first;native_construct(first,model,runtime);
    require(first.status==-1 && first.output.empty(),"construction already produced an answer");
#ifdef PIP_PHASE_HAVE_ISL
    if (engine==Backend::isl) require(first.isl_problem && !first.isl_answer,"ISL construction did not retain unsolved input");
#endif
#ifdef PIP_PHASE_HAVE_PIPLIB
    if (engine==Backend::piplib) require(first.pip_domain && first.pip_context && !first.pip_answer,"PipLib construction produced a quast");
#endif
    native_solve(first,runtime);const auto once=native_render(first,runtime);const auto twice=native_render(first,runtime);
    require(once==twice,"repeated output changed");
    Work second;native_construct(second,model,runtime);native_solve(second,runtime);
    require(native_render(second,runtime)==once,"fresh construction reused a different answer");
    require(fingerprint(model)==saved,"native solver/constructor changed canonical input");
    first.output=once;native_destroy(first);native_destroy(second);
    require(!first.ppl && first.output.empty() && first.status==-1,"PPL/output state survived destruction");
#ifdef PIP_PHASE_HAVE_ISL
    require(!first.isl_problem && !first.isl_answer,"ISL state survived destruction");
#endif
#ifdef PIP_PHASE_HAVE_PIPLIB
    require(!first.pip_domain && !first.pip_context && !first.pip_answer,"PipLib state survived destruction");
#endif
    ++checks;
  }
  return checks;
}
#ifdef PIP_PHASE_HAVE_ISL
IslSet formula(isl_ctx*ctx,const Model&m,const char*text) {
  IslSet result(isl_set_read_from_str(ctx,text));isl_ok(result.get(),ctx,"control formula");
  result.reset(isl_set_reset_space(result.release(),isl_space_set_alloc(ctx,m.params,m.vars)));
  isl_ok(result.get(),ctx,"control ordinal normalization");return result;
}
void equal_graph(isl_ctx*ctx,isl_set*actual,const Model&m,const char*expected) {
  auto wanted=formula(ctx,m,expected);
  require(isl_set_is_equal(actual,wanted.get())==isl_bool_true,"native relation differs from literal full-domain oracle");
}
unsigned isl_controls() {
  Runtime runtime(Backend::isl);auto*ctx=runtime.isl_context.get();unsigned checks=0;
  struct Fixture { Model model;const char* feasible;const char* minimum; };
  Fixture cases[]={
    {ceiling(),"[p]->{[x]:p>=0 and x>=0 and 2x>=p}","[p]->{[x]:p>=0 and 2x>=p and 2x<=p+1}"},
    {coupled(),"[p]->{[x,y]:p>=0 and x>=0 and y>=0 and x+y>=p}","[p]->{[x,y]:p>=0 and x=0 and y=p}"},
    {equality(),"[p]->{[x]:p>=1 and x=p-1}","[p]->{[x]:p>=1 and x=p-1}"},
    {infeasible(),"{[x]:false}","{[x]:false}"},
    {empty_context(),"[p]->{[x]:false}","[p]->{[x]:false}"}
  };
  for (const auto& f:cases) {
    Work work;native_construct(work,f.model,runtime);
    equal_graph(ctx,work.isl_problem.get(),f.model,f.feasible); // proves construction did not lexmin
    native_solve(work,runtime);require(!work.isl_problem && work.isl_answer,"lexmin did not consume fresh native input");
    equal_graph(ctx,work.isl_answer.get(),f.model,f.minimum);
    Work fresh;native_construct(fresh,f.model,runtime);equal_graph(ctx,fresh.isl_problem.get(),f.model,f.feasible);
    native_destroy(work);native_destroy(fresh);++checks;
  }
  // No-variable/parameter-only integer problems have a complete empty tuple
  // result. They are controls for the ISL adapter, not added benchmark cases.
  Model zero;zero.params=1;zero.context_rows=1;zero.context={1,-1};zero.context_types={1};
  Work w;native_construct(w,zero,runtime);native_solve(w,runtime);equal_graph(ctx,w.isl_answer.get(),zero,"[p]->{[]:p>=1}");native_destroy(w);++checks;
  // Native quota failure must be visible; reset and retry fresh input in the
  // SAME process/context, exercising partial-construction ownership too.
  isl_ctx_set_max_operations(ctx,1);isl_ctx_reset_operations(ctx);bool failed=false;
  try { native_construct(w,ceiling(),runtime);native_solve(w,runtime); }
  catch (const std::runtime_error&) { failed=true; }
  require(failed,"native ISL operation-limit control did not fail");native_destroy(w);
  isl_ctx_set_max_operations(ctx,0);isl_ctx_reset_operations(ctx);isl_ctx_reset_error(ctx);
  native_construct(w,ceiling(),runtime);native_solve(w,runtime);
  equal_graph(ctx,w.isl_answer.get(),ceiling(),"[p]->{[x]:p>=0 and 2x>=p and 2x<=p+1}");native_destroy(w);++checks;
  return checks;
}
#endif
unsigned allocation_controls() {
  Runtime runtime(Backend::ppl);Model model=ceiling();const auto saved=fingerprint(model);unsigned failures=0;
  for (long frontier=0;frontier!=16;++frontier) {
    Work work;Test_Allocation::countdown=frontier;
    try { native_construct(work,model,runtime); }
    catch (const std::bad_alloc&) { ++failures; }
    catch (...) { Test_Allocation::countdown=-1;throw; }
    Test_Allocation::countdown=-1;native_destroy(work);
    require(fingerprint(model)==saved,"failed construction changed canonical model");
    native_construct(work,model,runtime);native_solve(work,runtime);
    require(!native_render(work,runtime).empty(),"construction retry returned no native output");native_destroy(work);
  }
  require(failures>=2,"C++ allocation-failure controls were not exercised");return failures;
}
} // namespace
int main()try {
  program_name="adapter_native_controls";unsigned ordinary=generic_controls(Backend::ppl);
#ifdef PIP_PHASE_HAVE_PIPLIB
  ordinary+=generic_controls(Backend::piplib);
#endif
#ifdef PIP_PHASE_HAVE_ISL
  ordinary+=generic_controls(Backend::isl);const unsigned relations=isl_controls();
#else
  const unsigned relations=0;
#endif
  const unsigned failures=allocation_controls();
  std::cout<<"{\"state\":\"passed\",\"generic_native_cases\":"<<ordinary<<",\"ISL_full_relation_and_retry_cases\":"<<relations<<",\"caught_cpp_allocation_failures\":"<<failures<<",\"scope\":\"correctness controls only; no performance claims\"}\n";return 0;
}catch(const std::exception&error){Test_Allocation::countdown=-1;std::cerr<<"native controls: "<<error.what()<<'\n';return 1;}
