/* Cached PIP expressions and byte-preserving tree output.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
The PPL is free software; you can redistribute it and/or modify it under
the terms of the GNU Affero General Public License as published by the
Free Software Foundation; version 3 of the License only.
The PPL is distributed WITHOUT ANY WARRANTY; see COPYING for details. */

// Exercise exactly the production parser/formatter, without optional ISL.
int ppl_pips_program_main_for_output_test(int, char**);
#define main ppl_pips_program_main_for_output_test
#include "ppl_pips.cc"
#undef main
#include "../../tests/throw_on_allocation.hh"
#include <limits>

namespace {
/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
void require(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
class Output_Parser : public PIP_Parser {
public:
  /*! @verifies PPL-SPEC-001493
      @verifies PPL-SPEC-001706 */
  explicit Output_Parser(const PPL::PIP_Problem& model) { pip = model; }
  /*! @verifies PPL-SPEC-001493
      @verifies PPL-SPEC-001706 */
  bool read(std::istream&) override { return false; }
  /*! @verifies PPL-SPEC-001493
      @verifies PPL-SPEC-001706 */
  PPL::PIP_Problem& mutable_problem() { return pip; }
};

//! The previous production traversal is an independent formatting oracle.
//! Its output remains byte-for-byte authoritative for existing examples.
//! @verifies PPL-SPEC-001493
//! @verifies PPL-SPEC-001706
void legacy_print(std::ostream& out, const PPL::PIP_Tree tree,
                  const PPL::Variables_Set& parameters,
                  const PPL::Variables_Set& vars,
                  PPL::dimension_type space_dimension, int indent = 0) {
  using namespace Parma_Polyhedra_Library::IO_Operators;
  if (!tree) {
    out << std::setw(indent*2) << "" << "_|_" << std::endl;
    return;
  }
  for (auto i=tree->art_parameter_begin(); i!=tree->art_parameter_end(); ++i) {
    out << std::setw(indent*2) << "" << "Parameter "
        << PPL::Linear_Expression(PPL::Variable(space_dimension++))
        << " = " << *i << std::endl;
  }
  const PPL::Constraint_System& constraints = tree->constraints();
  const bool empty = constraints.empty();
  if (!empty) {
    out << std::setw(indent*2) << "" << "if ";
    for (auto i=constraints.begin(); i!=constraints.end(); ++i)
      out << (i==constraints.begin() ? "" : " and ") << *i;
    out << " then" << std::endl;
  }
  if (const auto* decision=tree->as_decision()) {
    legacy_print(out,decision->child_node(true),parameters,vars,space_dimension,indent+1);
    out << std::setw(indent*2) << "" << "else" << std::endl;
    legacy_print(out,decision->child_node(false),parameters,vars,space_dimension,indent+1);
  } else {
    const auto* leaf=tree->as_solution();
    out << std::setw(indent*2+(empty?0:2)) << "" << "{";
    for (auto i=vars.begin(); i!=vars.end(); ++i)
      out << (i==vars.begin()?"":" ; ") << leaf->parametric_values(PPL::Variable(*i));
    out << "}" << std::endl;
    if (!empty) {
      out << std::setw(indent*2) << "" << "else" << std::endl;
      out << std::setw(indent*2+2) << "" << "_|_" << std::endl;
    }
  }
}

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
void legacy_output(const PPL::PIP_Problem& model, std::ostream& out) {
  const auto& parameters=model.parameter_space_dimensions();
  PPL::Variables_Set variables;
  for (PPL::dimension_type i=0;i<model.space_dimension();++i)
    if (!parameters.count(i)) variables.insert(i);
  legacy_print(out,model.solution(),parameters,variables,model.space_dimension());
}

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
PPL::PIP_Problem model(PPL::dimension_type dimensions,
                       const PPL::Constraint_System& constraints,
                       const PPL::Variables_Set& parameters = {}) {
  return PPL::PIP_Problem(dimensions,constraints.begin(),constraints.end(),parameters);
}

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
PPL::PIP_Problem constants() {
  PPL::Constraint_System cs;
  for (unsigned i=0;i<26;++i) cs.insert(PPL::Variable(i)==static_cast<int>(i%7));
  return model(26,cs);
}

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
PPL::PIP_Problem interleaved(bool wide) {
  const PPL::Variable x(0),p(1),y(2),q(3);
  PPL::Coefficient a=3;
#ifdef PPL_GMP_INTEGERS
  if (wide) a=PPL::Coefficient("123456789012345678901234567890123456789");
#else
  (void)wide;
#endif
  PPL::Constraint_System cs;
  cs.insert(p>=q);
  cs.insert(x==a*p-a*q+1);
  cs.insert(y==(a+1)*p-a*q+2);
  PPL::Variables_Set parameters;parameters.insert(1);parameters.insert(3);
  return model(4,cs,parameters);
}

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
PPL::PIP_Problem artificial() {
  const PPL::Variable x(0),p(1),q(2);
  PPL::Constraint_System cs;cs.insert(2*x>=p);cs.insert(3*x>=q);
  PPL::Variables_Set parameters;parameters.insert(1);parameters.insert(2);
  return model(3,cs,parameters);
}

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
PPL::dimension_type artificial_count(PPL::PIP_Tree tree) {
  if (!tree) return 0;
  PPL::dimension_type count=tree->art_parameter_count();
  if (const auto* d=tree->as_decision())
    count+=artificial_count(d->child_node(true))+artificial_count(d->child_node(false));
  return count;
}

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
void equivalence(PPL::PIP_Problem input) {
  for (auto cut:{PPL::PIP_Problem::CUTTING_STRATEGY_FIRST,
                 PPL::PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                 PPL::PIP_Problem::CUTTING_STRATEGY_ALL})
    for (auto row:{PPL::PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                   PPL::PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
      input.set_control_parameter(cut);input.set_control_parameter(row);
      for (const auto flags:{std::ios::fmtflags(std::ios::dec),
                             std::ios::fmtflags(std::ios::hex|std::ios::showbase|std::ios::showpos),
                             std::ios::fmtflags(std::ios::oct|std::ios::showbase)}) {
        Output_Parser modern(input);PPL::PIP_Problem old(input);
        std::ostringstream wanted,first,repeat;
        wanted.flags(flags);first.flags(flags);repeat.flags(flags);
        wanted.fill('*');first.fill('*');repeat.fill('*');
        legacy_output(old,wanted);modern.output_solution_tree(first);
        modern.output_solution_tree(repeat);
        require(wanted.str()==first.str(),"shared tree printer changed legacy bytes");
        require(first.str()==repeat.str(),"first and cached output differ");
        require(first.flags()==wanted.flags() && first.fill()==wanted.fill(),
                "printing changed stream formatting state");
        require(modern.mutable_problem().OK(),"printing damaged its problem");
      }
    }
}

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
std::string stale_dump(PPL::PIP_Problem zero) {
  require(zero.solve()==PPL::OPTIMIZED_PIP_PROBLEM,"stale-cache fixture solve");
  std::ostringstream dump;zero.ascii_dump(dump);std::string text=dump.str();
  const auto start=text.find("\nsolution ");
  const auto end=text.find("\nsolution_valid ",start);
  require(start!=std::string::npos && end!=std::string::npos,"missing cache serialization");
  PPL::Linear_Expression dense(3*PPL::Variable(1)+17,PPL::DENSE);
  PPL::Linear_Expression sparse(-4*PPL::Variable(0)+5,PPL::SPARSE);
  std::ostringstream cache;cache << "\nsolution 2\n";dense.ascii_dump(cache);sparse.ascii_dump(cache);cache << '\n';
  text.replace(start,end-start,cache.str());
  return text;
}

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
PPL::PIP_Problem load_stale(const std::string& text) {
  std::istringstream in(text);PPL::PIP_Problem result;
  require(result.ascii_load(in) && result.OK(),"valid stale cache was rejected");
  return result;
}

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
unsigned stale_cache_and_retry() {
  unsigned faults=0;
  for (bool parametric:{false,true}) {
    PPL::Constraint_System cs;PPL::Variables_Set params;
    if (parametric) {
      cs.insert(PPL::Variable(0)==PPL::Variable(1)+1);
      cs.insert(PPL::Variable(2)==2*PPL::Variable(1)+3);
      params.insert(1);
    }
    const std::string saved=stale_dump(model(parametric?3:2,cs,params));
    unsigned fixture_faults=0;
    for (long allocation=-1;allocation!=16;++allocation) {
      PPL::PIP_Problem p=load_stale(saved);const auto* leaf=p.solution()->as_solution();
      require(leaf!=nullptr,"cache fixture must have a solution leaf");
      Test_Allocation::countdown=allocation;
      try { (void)leaf->parametric_values(PPL::Variable(0)); }
      catch (const std::bad_alloc&) { ++fixture_faults; }
      catch (...) { Test_Allocation::countdown=-1;throw; }
      Test_Allocation::countdown=-1;
      require(p.OK(),"interrupted cache reconstruction damaged a PIP problem");
      for (unsigned i=0;i<2;++i) {
        const PPL::Variable var(parametric?2*i:i);
        const auto& value=leaf->parametric_values(var);
        if (parametric) {
          const PPL::Linear_Expression expected=i==0
            ? PPL::Linear_Expression(PPL::Variable(1)+1)
            : PPL::Linear_Expression(2*PPL::Variable(1)+3);
          require(value.is_equal_to(expected) && value.space_dimension()==2,
                  "stale terms survived parametric cache reconstruction");
        } else {
          require(value.is_zero() && value.space_dimension()==0,
                  "stale cached terms survived zero reconstruction");
        }
        require(value.representation()==PPL::Linear_Expression::default_representation,
                "stale cache changed public expression representation");
      }
      require(p.OK(),"allocation failure/retry damaged a PIP problem");
      if (!parametric) {
        Output_Parser printer(p);std::ostringstream out;printer.output_solution_tree(out);
        require(out.str()=="{0 ; 0}\n","zero cache output changed");
      }
    }
    if (fixture_faults < (parametric ? 3U : 1U)) {
      std::cerr << "cache allocation controls: parametric=" << parametric
                << " caught=" << fixture_faults
                << " expected-at-least=" << (parametric ? 3U : 1U) << '\n';
    }
    require(fixture_faults>=(parametric?3U:1U),
            "cache allocation failure controls were not exercised");
    faults+=fixture_faults;
  }
  return faults;
}

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
class Failing_Buffer : public std::streambuf {
  bool sync_failure;
public:
  /*! @verifies PPL-SPEC-001493
      @verifies PPL-SPEC-001706 */
  explicit Failing_Buffer(bool sync) : sync_failure(sync) {}
  /*! @verifies PPL-SPEC-001493
      @verifies PPL-SPEC-001706 */
  std::streamsize xsputn(const char*,std::streamsize n) override { return sync_failure?n:0; }
  /*! @verifies PPL-SPEC-001493
      @verifies PPL-SPEC-001706 */
  int_type overflow(int_type c) override { return sync_failure?traits_type::not_eof(c):traits_type::eof(); }
  /*! @verifies PPL-SPEC-001493
      @verifies PPL-SPEC-001706 */
  int sync() override { return sync_failure?-1:0; }
};

/*! @verifies PPL-SPEC-001493
    @verifies PPL-SPEC-001706 */
void stream_failures() {
  for (bool sync:{false,true}) {
    Output_Parser printer(constants());Failing_Buffer buffer(sync);std::ostream out(&buffer);
    printer.output_solution_tree(out);require(!out.good(),"output failure was lost");
    Output_Parser throwing(constants());Failing_Buffer bad(sync);std::ostream stream(&bad);
    stream.exceptions(std::ios::badbit|std::ios::failbit);
    bool caught=false;try { throwing.output_solution_tree(stream); }
    catch (const std::ios_base::failure&) { caught=true; }
    require(caught,"output exception mask was ignored");
  }
}
} // namespace

int main() try {
  equivalence(constants());equivalence(interleaved(false));
#ifdef PPL_GMP_INTEGERS
  equivalence(interleaved(true));
#endif
  auto floor=artificial();require(artificial_count(floor.solution())!=0,"missing artificial-parameter fixture");
  equivalence(artificial());
  equivalence(PPL::PIP_Problem(0));
  PPL::Constraint_System impossible;impossible.insert(PPL::Variable(0)<=-1);equivalence(model(1,impossible));
  const unsigned faults=stale_cache_and_retry();stream_failures();
  std::cout << "Checked PIP cache reconstruction, historical formatting and stream failures; "
            << faults << " allocation failures were caught and retried.\n";
  return 0;
} catch (const std::exception& error) {
  Test_Allocation::countdown=-1;
  std::cerr << "check_output_cache: " << error.what() << '\n';return 1;
}
