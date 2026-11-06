/* A sort of clone of the cddlib test program `lcdd'.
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

#if 0
#define USE_PIPLIB 1
#endif

#if (!defined(USE_PPL) && !defined(USE_PIPLIB))
#define USE_PPL 1
#elif (defined(USE_PPL) && defined(USE_PIPLIB))
#error "Exactly one among USE_PPL and USE_PIPLIB must be defined"
#endif

#if defined(USE_PPL)

#include "ppl.hh"

namespace PPL = Parma_Polyhedra_Library;

#if PPL_VERSION_MAJOR == 0 && PPL_VERSION_MINOR < 11
#error "PPL version 0.11 or following is required"
#endif

typedef PPL::C_Polyhedron POLYHEDRON_TYPE;

#elif defined(USE_PIPLIB)

#error "PipLib not supported yet"

#endif

#ifdef PPL_PIPS_HAVE_ISL
#include "ppl_pips_check.hh"
#endif

#include "timings.hh"
#include <gmpxx.h>
#include <vector>
#include <set>
#include <climits>
#include <cassert>
#include <cstdarg>
#include <csignal>
#include <cerrno>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <memory>
#include <utility>
#include <iterator>
#include <limits>

#ifdef PPL_HAVE_GETOPT_H
#include <getopt.h>

// Try to accommodate non-GNU implementations of `getopt()'.
#if !defined(no_argument) && defined(NO_ARG)
#define no_argument NO_ARG
#endif

#if !defined(required_argument) && defined(REQUIRED_ARG)
#define required_argument REQUIRED_ARG
#endif

#if !defined(optional_argument) && defined(OPTIONAL_ARG)
#define optional_argument OPTIONAL_ARG
#endif

#endif // defined(PPL_HAVE_GETOPT_H)

#ifdef PPL_HAVE_UNISTD_H
// Include this for `getopt()': especially important if we do not have
// <getopt.h>.
# include <unistd.h>
#endif

#ifdef PPL_HAVE_SYS_TIME_H
# include <sys/time.h>
#endif

#ifdef PPL_HAVE_SYS_RESOURCE_H
// This should be included after <time.h> and <sys/time.h> so as to make
// sure we have the definitions for, e.g., `ru_utime'.
# include <sys/resource.h>
#endif

#if defined(PPL_HAVE_SYS_RESOURCE_H) && defined(PPL_HAVE_UNISTD_H) \
  && PPL_HAVE_DECL_SETRLIMIT && PPL_HAVE_DECL_SIGACTION \
  && defined(RLIMIT_CPU) && defined(SIGXCPU)
# define PPL_PIPS_SUPPORTS_LIMIT_ON_CPU_TIME
#endif

namespace {

const char* check_file_name = nullptr;
bool checking_requested = false;

PPL::PIP_Problem::Control_Parameter_Value cutting_strategy
  = PPL::PIP_Problem::CUTTING_STRATEGY_FIRST;

PPL::PIP_Problem::Control_Parameter_Value pivot_row_strategy
    = PPL::PIP_Problem::PIVOT_ROW_STRATEGY_FIRST;

long loop_iterations = 1;

void
pip_display_sol(std::ostream& out,
                const Parma_Polyhedra_Library::PIP_Tree pip,
                const Parma_Polyhedra_Library::Variables_Set& parameters,
                const Parma_Polyhedra_Library::Variables_Set& vars,
                Parma_Polyhedra_Library::dimension_type space_dimension,
                const int indent = 0) {
  using namespace Parma_Polyhedra_Library::IO_Operators;

  if (!pip) {
    out << std::setw(indent*2) << "" << "_|_" << std::endl;
  }
  else {
    for (PPL::PIP_Tree_Node::Artificial_Parameter_Sequence::const_iterator
           i = pip->art_parameter_begin(),
           i_end = pip->art_parameter_end();
         i != i_end;
         ++i) {
      out << std::setw(indent*2) << "" << "Parameter "
          << PPL::Linear_Expression(PPL::Variable(space_dimension++))
          << " = " << *i << std::endl;
    }
    const PPL::Constraint_System& constraints = pip->constraints();
    const bool constraints_empty = constraints.empty();
    if (!constraints_empty) {
      out << std::setw(indent*2) << "" << "if ";
      for (PPL::Constraint_System::const_iterator
             cs_begin = constraints.begin(),
             cs_end = constraints.end(),
             i = cs_begin; i != cs_end; ++i) {
        out << ((i == cs_begin) ? "" : " and ") << *i;
      }
      out << " then" << std::endl;
    }
    const PPL::PIP_Decision_Node* const decision_node_p = pip->as_decision();
    if (decision_node_p) {
      pip_display_sol(out, decision_node_p->child_node(true),
                      parameters, vars, space_dimension, indent+1);
      out << std::setw(indent*2) << "" << "else" << std::endl;
      pip_display_sol(out, decision_node_p->child_node(false),
                      parameters, vars, space_dimension, indent+1);
    }
    else {
      const PPL::PIP_Solution_Node* const solution_node_p = pip->as_solution();
      out << std::setw(indent*2 + (constraints_empty ? 0 : 2)) << "" << "{";
      for (PPL::Variables_Set::const_iterator
             v_begin = vars.begin(),
             v_end = vars.end(),
             i = v_begin; i != v_end; ++i) {
        out << ((i == v_begin) ? "" : " ; ")
            << solution_node_p->parametric_values(PPL::Variable(*i));
      }
      out << "}" << std::endl;
      if (!constraints_empty) {
        out << std::setw(indent*2) << "" << "else" << std::endl;
        out << std::setw(indent*2 + 2) << "" << "_|_" << std::endl;
      }
    }
  }
}

class PIP_Parser {
public:
  PIP_Parser() : pip() {
    pip.set_control_parameter(cutting_strategy);
    pip.set_control_parameter(pivot_row_strategy);
  }

  virtual ~PIP_Parser() {
  }

  const PPL::PIP_Problem& problem() const {
    return pip;
  }

  virtual bool read(std::istream& in) = 0;

#ifdef PPL_PIPS_HAVE_ISL
  const PPL_PIPS_Check::Input& check_input() const {
    return canonical_input;
  }
#endif

  //! Output the solution in "if-then-else" format.
  void output_solution_tree(std::ostream& out) {
    const PPL::Variables_Set& params = pip.parameter_space_dimensions();
    PPL::Variables_Set vars;
    for (PPL::dimension_type i = 0; i < pip.space_dimension(); ++i) {
      if (params.count(i) == 0) {
        vars.insert(i);
      }
    }
    const PPL::PIP_Tree solution = pip.solution();
    pip_display_sol(out, solution, params, vars, pip.space_dimension());
  }

  typedef std::vector<PPL::Coefficient> Coeff_Vector;
  typedef std::vector<int> Int_Vector;

  bool update_pip(const PPL::dimension_type num_vars,
                  const PPL::dimension_type num_params,
                  const PPL::dimension_type num_constraints,
                  const PPL::dimension_type num_ctx_rows,
                  const Coeff_Vector& constraints,
                  const Coeff_Vector& context,
                  const Int_Vector& constraint_type,
                  const Int_Vector& ctx_type,
                  const PPL::dimension_type bignum_column) {
#ifdef PPL_PIPS_HAVE_ISL
    if (check_file_name) {
      canonical_input.variables = num_vars;
      canonical_input.parameters = num_params;
      canonical_input.big_parameter = bignum_column != PPL::not_a_dimension();
      const std::size_t width = std::size_t(num_vars) + num_params + 1;
      canonical_input.rows.reserve(std::size_t(num_constraints) + num_ctx_rows);
      for (PPL::dimension_type i = 0; i < num_constraints; ++i) {
        PPL_PIPS_Check::Row row;
        row.equality = constraint_type[i] == 0;
        row.coefficients.reserve(width);
        for (std::size_t j = 0; j < width; ++j) {
          row.coefficients.push_back(check_coefficient(constraints[std::size_t(i)*width + j]));
        }
        canonical_input.rows.push_back(std::move(row));
      }
      for (PPL::dimension_type i = 0; i < num_ctx_rows; ++i) {
        PPL_PIPS_Check::Row row;
        row.equality = ctx_type[i] == 0;
        row.coefficients.resize(width);
        for (PPL::dimension_type j = 0; j <= num_params; ++j) {
          row.coefficients[num_vars + j]
            = check_coefficient(context[std::size_t(i)*(num_params + 1) + j]);
        }
        canonical_input.rows.push_back(std::move(row));
      }
    }
#endif
    // A newly read problem has a known row count. Generate those rows
    // lazily so the range constructor reserves its final storage once,
    // without first building another container of owning constraints.
    if (pip.space_dimension() == 0
        && pip.constraints_begin() == pip.constraints_end()) {
      const auto maximum = PPL::PIP_Problem::max_space_dimension();
      if (num_params > maximum || num_vars > maximum - num_params) {
        throw std::length_error("PIP input dimensions exceed the maximum.");
      }
      const auto max_rows = static_cast<std::size_t>(
        std::numeric_limits<std::ptrdiff_t>::max());
      if (num_constraints > max_rows
          || num_ctx_rows > max_rows - num_constraints) {
        throw std::length_error("PIP input has too many constraints.");
      }
      const Constraint_Rows rows{num_vars, num_params, num_constraints,
                                 constraints, context,
                                 constraint_type, ctx_type};
      const auto count = static_cast<std::ptrdiff_t>(num_constraints)
        + static_cast<std::ptrdiff_t>(num_ctx_rows);
      PPL::Variables_Set params;
      for (PPL::dimension_type i = 0; i < num_params; ++i) {
        params.insert(num_vars + i);
      }
      PPL::PIP_Problem next(num_vars + num_params,
                           Constraint_Row_Iterator(&rows, 0),
                           Constraint_Row_Iterator(&rows, count), params);
      next.set_control_parameter(
        pip.get_control_parameter(PPL::PIP_Problem::CUTTING_STRATEGY));
      next.set_control_parameter(
        pip.get_control_parameter(PPL::PIP_Problem::PIVOT_ROW_STRATEGY));
      if (bignum_column != PPL::not_a_dimension()) {
        next.set_big_parameter_dimension(bignum_column);
      }
      pip.m_swap(next);
      return true;
    }

    // Retain the existing incremental append behavior when a parser object
    // is reused for a problem that already owns dimensions or constraints.
    pip.add_space_dimensions_and_embed(num_vars, num_params);
    for (PPL::dimension_type k = 0, i = 0; i < num_constraints; ++i) {
      PPL::Linear_Expression expr;
      for (PPL::dimension_type j = 0; j < num_vars + num_params; ++j) {
        add_mul_assign(expr, constraints[k++], PPL::Variable(j));
      }
      expr += constraints[k++];
      if (constraint_type[i]) {
        pip.add_constraint(PPL::Constraint(expr >= 0));
      }
      else {
        pip.add_constraint(PPL::Constraint(expr == 0));
      }
    }
    for (PPL::dimension_type k = 0, i = 0; i < num_ctx_rows; ++i) {
      PPL::Linear_Expression expr;
      for (PPL::dimension_type j = 0; j < num_params; ++j) {
        add_mul_assign(expr, context[k++], PPL::Variable(num_vars+j));
      }
      expr += context[k++];
      if (ctx_type[i]) {
        pip.add_constraint(PPL::Constraint(expr >= 0));
      }
      else {
        pip.add_constraint(PPL::Constraint(expr == 0));
      }
    }
    if (bignum_column != PPL::not_a_dimension()) {
      pip.set_big_parameter_dimension(bignum_column);
    }
    return true;
  }

protected:
  struct Constraint_Rows {
    PPL::dimension_type num_vars;
    PPL::dimension_type num_params;
    PPL::dimension_type num_constraints;
    const Coeff_Vector& constraints;
    const Coeff_Vector& context;
    const Int_Vector& constraint_type;
    const Int_Vector& ctx_type;

    PPL::Constraint at(const std::size_t index) const {
      const bool is_constraint = index < num_constraints;
      const auto row = is_constraint ? index : index - num_constraints;
      const auto width = is_constraint ? num_vars + num_params : num_params;
      const auto offset = is_constraint ? 0 : num_vars;
      const auto& values = is_constraint ? constraints : context;
      const auto& types = is_constraint ? constraint_type : ctx_type;
      const auto start = row * (width + 1);
      PPL::Linear_Expression expression;
      for (PPL::dimension_type j = 0; j < width; ++j) {
        add_mul_assign(expression, values[start + j], PPL::Variable(offset + j));
      }
      expression += values[start + width];
      return types[row] ? expression >= 0 : expression == 0;
    }
  };

  // Input-category, value-yielding iterator: its exact distance is known
  // without evaluating or copying a row, but no multipass reference promise
  // is made. The range constructor recognizes its sized sentinel relation.
  class Constraint_Row_Iterator {
  public:
    using value_type = PPL::Constraint;
    using reference = PPL::Constraint;
    using pointer = void;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::input_iterator_tag;
    using iterator_concept = std::input_iterator_tag;

    [[maybe_unused]] Constraint_Row_Iterator() noexcept
      : rows_(nullptr), index_(0) {
    }
    Constraint_Row_Iterator(const Constraint_Rows* rows,
                             const difference_type index)
      : rows_(rows), index_(index) {
    }
    value_type operator*() const {
      return rows_->at(static_cast<std::size_t>(index_));
    }
    Constraint_Row_Iterator& operator++() {
      ++index_;
      return *this;
    }
    [[maybe_unused]] Constraint_Row_Iterator operator++(int) {
      const auto old = *this;
      ++*this;
      return old;
    }
    friend bool operator==(const Constraint_Row_Iterator& x,
                            const Constraint_Row_Iterator& y) {
      return x.rows_ == y.rows_ && x.index_ == y.index_;
    }
    friend difference_type operator-(const Constraint_Row_Iterator& x,
                                      const Constraint_Row_Iterator& y) {
      assert(x.rows_ == y.rows_);
      return x.index_ - y.index_;
    }
  private:
    const Constraint_Rows* rows_;
    difference_type index_;
  };
  static_assert(std::sized_sentinel_for<Constraint_Row_Iterator,
                                        Constraint_Row_Iterator>);

#ifdef PPL_PIPS_HAVE_ISL
  static mpz_class check_coefficient(const PPL::Coefficient& coefficient) {
    // This also supports PPL builds with bounded coefficient types.
    std::ostringstream text;
    text << coefficient;
    return mpz_class(text.str(), 10);
  }

  PPL_PIPS_Check::Input canonical_input;
#endif

  // Reject negative dimensions before extraction into an unsigned type.
  static bool read_dimension(std::istream& in, PPL::dimension_type& value) {
    in >> std::ws;
    return in.peek() != '-' && bool(in >> value);
  }

  static bool matrix_size(const PPL::dimension_type rows,
                          const PPL::dimension_type width,
                          Coeff_Vector::size_type& size) {
    if (width == 0 || rows > Coeff_Vector().max_size() / width) {
      return false;
    }
    size = Coeff_Vector::size_type(rows) * width;
    return true;
  }

  static bool end_of_line(std::istream& in) {
    in >> std::ws;
    return in.eof();
  }

  //! The problem object.
  PPL::PIP_Problem pip;
}; // class PIP_Parser

class PIP_PolyLib_Parser : public PIP_Parser {
public:
  PIP_PolyLib_Parser(): PIP_Parser() {
  }

  bool read(std::istream& in) override {
    std::string line;
    PPL::dimension_type num_ctx_rows;
    PPL::dimension_type context_columns;
    if (!getline_no_comment(in, line)) {
      return false;
    }
    {
      std::istringstream iss(line);
      if (!read_dimension(iss, num_ctx_rows)
          || !read_dimension(iss, context_columns)
          || !end_of_line(iss) || context_columns < 2
          || context_columns - 2 > PPL::PIP_Problem::max_space_dimension()) {
        return false;
      }
    }
    const PPL::dimension_type num_params = context_columns - 2;
    const PPL::dimension_type context_width = num_params + 1;
    Coeff_Vector::size_type size;
    if (!matrix_size(num_ctx_rows, context_width, size)) {
      return false;
    }
    Coeff_Vector context(size);
    Int_Vector ctx_type(num_ctx_rows);
    for (PPL::dimension_type i = 0; i < num_ctx_rows; ++i) {
      if (!getline_no_comment(in, line)) {
        return false;
      }
      std::istringstream iss(line);
      if (!(iss >> ctx_type[i]) || (ctx_type[i] != 0 && ctx_type[i] != 1)) {
        return false;
      }
      for (PPL::dimension_type j = 0; j < context_width; ++j) {
        if (!(iss >> context[Coeff_Vector::size_type(i)*context_width + j])) {
          return false;
        }
      }
      if (!end_of_line(iss)) {
        return false;
      }
    }

    int bignum_column_coding;
    if (!getline_no_comment(in, line)) {
      return false;
    }
    {
      std::istringstream iss(line);
      if (!(iss >> bignum_column_coding) || !end_of_line(iss)
          || (bignum_column_coding != -1
              && (bignum_column_coding < 1
                  || PPL::dimension_type(bignum_column_coding) > num_params))) {
        return false;
      }
    }

    PPL::dimension_type num_constraints;
    PPL::dimension_type constraint_columns;
    if (!getline_no_comment(in, line)) {
      return false;
    }
    {
      std::istringstream iss(line);
      if (!read_dimension(iss, num_constraints)
          || !read_dimension(iss, constraint_columns) || !end_of_line(iss)
          || constraint_columns < context_columns
          || constraint_columns - 2 > PPL::PIP_Problem::max_space_dimension()) {
        return false;
      }
    }
    const PPL::dimension_type constraint_width = constraint_columns - 1;
    const PPL::dimension_type num_vars = constraint_columns - context_columns;
    if (!matrix_size(num_constraints, constraint_width, size)) {
      return false;
    }
    Coeff_Vector constraints(size);
    Int_Vector constraint_type(num_constraints);
    for (PPL::dimension_type i = 0; i < num_constraints; ++i) {
      if (!getline_no_comment(in, line)) {
        return false;
      }
      std::istringstream iss(line);
      if (!(iss >> constraint_type[i])
          || (constraint_type[i] != 0 && constraint_type[i] != 1)) {
        return false;
      }
      for (PPL::dimension_type j = 0; j < constraint_width; ++j) {
        if (!(iss >> constraints[Coeff_Vector::size_type(i)*constraint_width
                                 + j])) {
          return false;
        }
      }
      if (!end_of_line(iss)) {
        return false;
      }
    }
    // Options beyond this format's matrices are not implemented.
    if (getline_no_comment(in, line) || in.bad()) {
      return false;
    }

    const PPL::dimension_type bignum_column
      = (bignum_column_coding == -1)
      ? PPL::not_a_dimension()
      : (num_vars + PPL::dimension_type(bignum_column_coding - 1));
    return update_pip(num_vars, num_params, num_constraints, num_ctx_rows,
                      constraints, context, constraint_type, ctx_type,
                      bignum_column);
  }

protected:
  static bool getline_no_comment(std::istream& in, std::string& s) {
    while (getline(in, s)) {
      const std::string::size_type comment = s.find('#');
      if (comment != std::string::npos) {
        s.erase(comment);
      }
      if (s.find_first_not_of(" \t\r") != std::string::npos) {
        return true;
      }
    }
    return false;
  }
}; // class PIP_PolyLib_Parser

class PIP_PipLib_Parser : public PIP_Parser {
public:
  PIP_PipLib_Parser()
    : PIP_Parser(), comment() {
  }

  bool read(std::istream& in) override {
    if (!expect(in, '(') || !expect(in, '(') || !read_comment(in)) {
      return false;
    }

    PPL::dimension_type num_vars;
    PPL::dimension_type num_params;
    PPL::dimension_type num_constraints;
    PPL::dimension_type num_ctx_rows;
    if (!read_dimension(in, num_vars) || !read_dimension(in, num_params)
        || !read_dimension(in, num_constraints)
        || !read_dimension(in, num_ctx_rows)
        || num_params > PPL::PIP_Problem::max_space_dimension()
        || num_vars > PPL::PIP_Problem::max_space_dimension() - num_params) {
      return false;
    }
    int bignum_column_coding;
    int solve_integer;
    if (!(in >> bignum_column_coding >> solve_integer)
        || (bignum_column_coding != -1
            && (bignum_column_coding < 1
                || PPL::dimension_type(bignum_column_coding) <= num_vars
                || PPL::dimension_type(bignum_column_coding)
                   > num_vars + num_params))) {
      return false;
    }
    const PPL::dimension_type bignum_column
      = (bignum_column_coding == -1)
      ? PPL::not_a_dimension()
      : PPL::dimension_type(bignum_column_coding - 1);
    if (solve_integer != 1) {
      std::cerr << "Can only solve integer problems." << std::endl;
      return false;
    }

    if (!expect(in, '(')) {
      return false;
    }
    const PPL::dimension_type constraint_width = num_vars + num_params + 1;
    Coeff_Vector::size_type size;
    if (!matrix_size(num_constraints, constraint_width, size)) {
      return false;
    }
    Coeff_Vector constraints(size);
    Int_Vector constraint_type(num_constraints, 1);
    for (PPL::dimension_type i = 0; i < num_constraints; ++i) {
      if (!read_vector(in, i, constraint_width, num_vars, constraints)) {
        return false;
      }
    }
    if (!expect(in, ')') || !expect(in, '(')
        || !matrix_size(num_ctx_rows, num_params + 1, size)) {
      return false;
    }
    Coeff_Vector context(size);
    Int_Vector ctx_type(num_ctx_rows, 1);
    for (PPL::dimension_type i = 0; i < num_ctx_rows; ++i) {
      if (!read_vector(in, i, num_params+1, num_params, context)) {
        return false;
      }
    }
    if (!expect(in, ')') || !expect(in, ')')) {
      return false;
    }
    in >> std::ws;
    if (!in.eof() || in.bad()) {
      return false;
    }
    return update_pip(num_vars, num_params, num_constraints, num_ctx_rows,
                      constraints, context, constraint_type, ctx_type,
                      bignum_column);
  }

protected:
  bool read_comment(std::istream& in) {
    comment = "";
    std::string::size_type count = 1;
    do {
      char c;
      if (!in.get(c)) {
        return false;
      }
      if (c == '(') {
        ++count;
      }
      else if (c == ')') {
        --count;
      }
      if (count > 0) {
        comment += c;
      }
    } while (count > 0);
    return true;
  }

  static bool expect(std::istream& in, const char c) {
    char a;
    return bool(in >> a) && a == c;
  }

  static bool read_vector(std::istream& in,
                          const PPL::dimension_type row_index,
                          const PPL::dimension_type row_size,
                          const PPL::dimension_type cst_col,
                          Coeff_Vector& tab) {
    // Legacy inputs can contain descriptive text before a vector, but a
    // missing vector must not consume a following section's rows.
    char c;
    while (in.get(c) && c != '#' && c != '(' && c != ')') {
    }
    if (!in || c != '#' || !expect(in, '[')) {
      return false;
    }
    std::string s;
    getline(in, s, ']');
    if (in.fail()) {
      return false;
    }
    std::istringstream iss(s);
    const Coeff_Vector::size_type start_index
      = Coeff_Vector::size_type(row_index) * row_size;
    Coeff_Vector::size_type k = start_index;
    for (PPL::dimension_type i = 0; i < cst_col; ++i, ++k) {
      iss >> tab[k];
      if (iss.fail()) {
        return false;
      }
    }
    iss >> tab[start_index + row_size - 1];
    if (iss.fail()) {
      return false;
    }
    for (PPL::dimension_type i = cst_col + 1; i < row_size; ++i, ++k) {
      iss >> tab[k];
      if (iss.fail()) {
        return false;
      }
    }
    return end_of_line(iss);
  }

  // The comment string in the source file
  std::string comment;
}; // class PIP_PipLib_Parser

#ifdef PPL_HAVE_GETOPT_H
struct option long_options[] = {
  {"check",          required_argument, nullptr, 'c'},
  {"max-cpu",        required_argument, nullptr, 'C'},
  {"max-memory",     required_argument, nullptr, 'R'},
  {"help",           no_argument,       nullptr, 'h'},
  {"output",         required_argument, nullptr, 'o'},
  {"polylib",        no_argument,       nullptr, 'P'},
  {"piplib",         no_argument,       nullptr, 'p'},
  {"timings",        no_argument,       nullptr, 't'},
  {"verbose",        no_argument,       nullptr, 'v'},
  {"iterations",     required_argument, nullptr, 'i'},
#if defined(USE_PPL)
  {"version",        no_argument,       nullptr, 'V'},
#endif
  {"cut-first",      no_argument,       nullptr, 'f'},
  {"cut-deepest",    no_argument,       nullptr, 'd'},
  {"cut-all",        no_argument,       nullptr, 'a'},
  {"row-first",      no_argument,       nullptr, 'F'},
  {"row-max",        no_argument,       nullptr, 'M'},
  {nullptr, 0, nullptr, 0}
};
#endif

static const char* const usage_string
= "Usage: %s [OPTION]... [FILE]\n"
"Reads the definition of a Parametric Integer Programming problem\n"
"and displays the lexicographic minimum in terms of the values of the\n"
"parameters.\n\n"
"Options:\n"
#ifdef PPL_PIPS_HAVE_ISL
"  -cPATH, --check=PATH    verify the solution against a PipLib .ll reference\n"
#endif
#ifdef PPL_PIPS_SUPPORTS_LIMIT_ON_CPU_TIME
"  -CSECS, --max-cpu=SECS  limits CPU time to SECS seconds (0 adds no limit)\n"
#endif
"  -RMB, --max-memory=MB   limits memory usage to MB megabytes\n"
"  -h, --help              prints this help text to stdout\n"
"  -oPATH, --output=PATH   appends output to PATH\n"
"  -P, --polylib           reads problem in PolyLib format (default)\n"
"  -p, --piplib            reads problem in PipLib format\n"
"  -t, --timings           prints timings to stderr\n"
"  -v, --verbose           produces lots of output\n"
"  -i, --iterations=N      executes the resolution N times (default=1)\n"
#if defined(USE_PPL)
"  -V, --version           prints version information to stdout\n"
#endif
"\nCut generation options:\n"
"  -f, --cut-first         uses the first non-integer row (default)\n"
"  -d, --cut-deepest       tries to generate the deepest cut\n"
"  -a, --cut-all           always generates all possible cuts\n"
"\nPivot row strategy options:\n"
"  -F, --row-first         uses the first row with negative parameter (default)\n"
"  -M, --row-max           chooses row generating the lexico-maximal pivot column\n"
#ifndef PPL_HAVE_GETOPT_H
"\n"
"NOTE: this version does not support long options.\n"
#endif
"\n"
"Report bugs at <https://github.com/BUGSENG/PPL/issues>.\n";

#if defined(USE_PPL)
#define OPTION_LETTERS "c:C:R:ho:Pptvi:VfdaFM"
#else
#define OPTION_LETTERS "c:C:R:ho:Pptvi:fdaFM"
#endif

const char* program_name = nullptr;
int failure_status = 1;

unsigned long max_bytes_of_virtual_memory = 0;
#ifdef PPL_PIPS_SUPPORTS_LIMIT_ON_CPU_TIME
unsigned long max_seconds_of_cpu_time = 0;
#endif
bool print_timings = false;
bool verbose = false;

// Check callers and the forwarded format string as printf-style arguments.
[[noreturn]]
#if defined(__GNUC__)
__attribute__((format(printf, 1, 2)))
#endif
static void
fatal(const char* format, ...) {
  va_list ap;
  va_start(ap, format);
  fprintf(stderr, "%s: ", program_name);
  vfprintf(stderr, format, ap);
  fprintf(stderr, "\n");
  va_end(ap);
  exit(failure_status);
}

const char* input_file_name = nullptr;
std::istream* input_stream_p = nullptr;

void
set_input(const char* const file_name) {
  if (input_stream_p && (input_stream_p != &std::cin)) {
    delete input_stream_p;
  }
  if (file_name) {
    input_stream_p = new std::ifstream(file_name, std::ios_base::in);
    if (!*input_stream_p) {
      fatal("cannot open input file `%s'", file_name);
    }
    input_file_name = file_name;
  }
  else {
    input_stream_p = &std::cin;
    input_file_name = "<cin>";
  }
}

const char* output_file_name = nullptr;
std::ostream* output_stream_p = nullptr;

void
set_output(const char* const file_name) {
  if (output_stream_p && (output_stream_p != &std::cout)) {
    delete output_stream_p;
  }
  if (file_name) {
    output_stream_p = new std::ofstream(file_name,
                                        std::ios_base::out
                                        | std::ios_base::app);
    if (!*output_stream_p) {
      fatal("cannot open output file `%s'", file_name);
    }
    output_file_name = file_name;
  }
  else {
    output_stream_p = &std::cout;
    output_file_name = "<cout>";
  }
}

bool piplib_format = false;

} // namespace

#ifdef PPL_PIPS_SUPPORTS_LIMIT_ON_CPU_TIME

// SIGXCPU can interrupt allocation or stream operations in the solver.
// Report failure using only async-signal-safe functions, without flushing
// buffered solution output or running cleanup code.
static void
cpu_timeout(const int) {
  const char message[] = "TIMEOUT\n";
  const ssize_t written = write(STDERR_FILENO, message, sizeof(message) - 1);
  (void) written;
  _exit(124);
}

static bool
is_finite_cpu_limit(const rlim_t value) {
  return value != RLIM_INFINITY
#ifdef RLIM_SAVED_CUR
    && value != RLIM_SAVED_CUR
#endif
#ifdef RLIM_SAVED_MAX
    && value != RLIM_SAVED_MAX
#endif
    ;
}

static void
limit_cpu_time(const unsigned long seconds) {
  // Resource-limit sentinels are not finite numbers of seconds.
  if (!std::in_range<rlim_t>(seconds)
      || !is_finite_cpu_limit(static_cast<rlim_t>(seconds))) {
    fatal("CPU time limit is too large for this platform");
  }

  struct sigaction action{};
  action.sa_handler = &cpu_timeout;
  if (sigemptyset(&action.sa_mask) != 0) {
    fatal("sigemptyset failed: %s", strerror(errno));
  }
  action.sa_flags = 0;
  if (sigaction(SIGXCPU, &action, nullptr) != 0) {
    fatal("sigaction failed: %s", strerror(errno));
  }
  // exec preserves the caller's signal mask. A blocked SIGXCPU would leave
  // the soft CPU limit unable to stop a solve when the hard limit is infinite.
  sigset_t mask;
  if (sigemptyset(&mask) != 0 || sigaddset(&mask, SIGXCPU) != 0
      || sigprocmask(SIG_UNBLOCK, &mask, nullptr) != 0) {
    fatal("cannot unblock SIGXCPU: %s", strerror(errno));
  }

  struct rlimit limit;
  if (getrlimit(RLIMIT_CPU, &limit) != 0) {
    fatal("getrlimit failed: %s", strerror(errno));
  }
  if ((limit.rlim_cur != RLIM_INFINITY && !is_finite_cpu_limit(limit.rlim_cur))
      || (limit.rlim_max != RLIM_INFINITY
          && !is_finite_cpu_limit(limit.rlim_max))) {
    fatal("inherited CPU time limit is not representable on this platform");
  }
  // Preserve stricter limits inherited from the invoking process.
  if (limit.rlim_cur == RLIM_INFINITY
      || static_cast<rlim_t>(seconds) < limit.rlim_cur) {
    limit.rlim_cur = static_cast<rlim_t>(seconds);
    if (setrlimit(RLIMIT_CPU, &limit) != 0) {
      fatal("setrlimit failed: %s", strerror(errno));
    }
  }
}

#endif // PPL_PIPS_SUPPORTS_LIMIT_ON_CPU_TIME

#if PPL_CXX_SUPPORTS_LIMITING_MEMORY && PPL_HAVE_DECL_RLIMIT_AS

void
limit_virtual_memory(const unsigned long bytes) {
  struct rlimit t;

  if (getrlimit(RLIMIT_AS, &t) != 0) {
    fatal("getrlimit failed: %s", strerror(errno));
  }
  if (bytes < t.rlim_cur) {
    t.rlim_cur = bytes;
    if (setrlimit(RLIMIT_AS, &t) != 0) {
      fatal("setrlimit failed: %s", strerror(errno));
    }
  }
}

#else

static void
limit_virtual_memory(const unsigned long) {
}

#endif // !PPL_HAVE_DECL_RLIMIT_AS

// Select the checking-mode error status before getopt can reject an option.
// Respect option arguments and `--', so an output filename cannot enable
// checking. getopt remains responsible for validating the actual options.
static bool
has_check_option(const int argc, char* const argv[]) {
  for (int i = 1; i < argc; ++i) {
    const char* arg = argv[i];
    if (strcmp(arg, "--") == 0) {
      break;
    }
    if (arg[0] != '-' || arg[1] == '\0') {
      continue;
    }
    if (arg[1] == '-') {
#ifdef PPL_HAVE_GETOPT_H
      const char* name = arg + 2;
      const char* equals = strchr(name, '=');
      const std::size_t length = equals ? std::size_t(equals - name) : strlen(name);
      const option* match = nullptr;
      bool ambiguous = false;
      for (const option* opt = long_options; opt->name; ++opt) {
        if (strncmp(opt->name, name, length) != 0) {
          continue;
        }
        if (strlen(opt->name) == length) {
          match = opt;
          ambiguous = false;
          break;
        }
        if (match) {
          ambiguous = true;
        }
        match = opt;
      }
      if (match && !ambiguous) {
        if (match->val == 'c') {
          return true;
        }
        if (match->has_arg == required_argument && !equals) {
          ++i;
        }
      }
#else
      if (strcmp(arg, "--check") == 0 || strncmp(arg, "--check=", 8) == 0) {
        return true;
      }
#endif
      continue;
    }
    for (const char* p = arg + 1; *p; ++p) {
      const char* spec = strchr(OPTION_LETTERS, *p);
      if (*p == 'c') {
        return true;
      }
      if (spec && spec[1] == ':') {
        if (p[1] == '\0') {
          ++i;
        }
        break;
      }
    }
  }
  return false;
}

static void
process_options(const int argc, char* const argv[]) {
  while (true) {
#ifdef PPL_HAVE_GETOPT_H
    int option_index = 0;
    const int c = getopt_long(argc, argv, OPTION_LETTERS, long_options,
                        &option_index);
#else
    const int c = getopt(argc, argv, OPTION_LETTERS);
#endif

    if (c == EOF) {
      break;
    }
    char* endptr;
    switch (c) {
    case 0:
      break;

    case '?':
      fprintf(stderr, usage_string, argv[0]);
      exit(failure_status);

    case 'h':
      if (checking_requested) {
        fatal("--check cannot be combined with --help");
      }
      fprintf(stdout, usage_string, argv[0]);
      exit(0);

    case 'c':
      check_file_name = optarg;
      break;

    case 'C':
#ifdef PPL_PIPS_SUPPORTS_LIMIT_ON_CPU_TIME
      {
        // strtoul accepts signs and leading whitespace; this option accepts
        // decimal digits only, and an empty argument is not zero seconds.
        if (*optarg == '\0' || strspn(optarg, "0123456789") != strlen(optarg)) {
          fatal("a non-negative integer must follow `-C'");
        }
        errno = 0;
        max_seconds_of_cpu_time = strtoul(optarg, &endptr, 10);
        if (errno == ERANGE || *endptr != '\0') {
          fatal("CPU time limit is too large");
        }
      }
      break;
#else
      fatal("CPU time limits are not supported on this platform");
#endif

    case 'R':
      {
        const unsigned long MEGA = 1024U*1024U;
        const long l = strtol(optarg, &endptr, 10);
        if (*endptr || l < 0) {
          fatal("a non-negative integer must follow `-R'");
        }
        else if (static_cast<unsigned long>(l) > ULONG_MAX/MEGA) {
          max_bytes_of_virtual_memory = ULONG_MAX;
        }
        else {
          max_bytes_of_virtual_memory = static_cast<unsigned long>(l)*MEGA;
        }
      }
      break;

    case 'o':
      output_file_name = optarg;
      break;

    case 'P':
      piplib_format = false;
      break;

    case 'p':
      piplib_format = true;
      break;

    case 't':
      print_timings = true;
      break;

    case 'v':
      verbose = true;
      break;

    case 'i':
      loop_iterations = strtol(optarg, &endptr, 10);
      if (*endptr || loop_iterations < 1) {
        fatal("a positive integer must follow `-i'");
      }
      break;

#if defined(USE_PPL)

    case 'V':
      if (checking_requested) {
        fatal("--check cannot be combined with --version");
      }
      fprintf(stdout, "%s\n", PPL_VERSION);
      exit(0);

#endif

    case 'f':
      cutting_strategy = PPL::PIP_Problem::CUTTING_STRATEGY_FIRST;
      break;

    case 'd':
      cutting_strategy = PPL::PIP_Problem::CUTTING_STRATEGY_DEEPEST;
      break;

    case 'a':
      cutting_strategy = PPL::PIP_Problem::CUTTING_STRATEGY_ALL;
      break;

    case 'F':
      pivot_row_strategy = PPL::PIP_Problem::PIVOT_ROW_STRATEGY_FIRST;
      break;

    case 'M':
      pivot_row_strategy = PPL::PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN;
      break;

    default:
      abort();
    }
  }

  if (argc - optind > 1) {
    // We have multiple input files.
    fatal("at most one input file is accepted");
  }
  // We have one input files.
  if (optind < argc) {
    input_file_name = argv[optind];
  }
  else {
    // If no input files have been specified: we will read from standard input.
    assert(input_file_name == nullptr);
  }
}

static void
maybe_start_clock() {
  if (print_timings) {
    start_clock();
  }
}

static void
maybe_print_clock() {
  if (print_timings) {
    std::cerr << input_file_name << " ";
    print_clock(std::cerr);
    std::cerr << std::endl;
  }
}

int
main(int argc, char* argv[]) try {
  program_name = argv[0];
  checking_requested = has_check_option(argc, argv);
  failure_status = checking_requested ? 2 : 1;

#if defined(USE_PPL)
  if (strcmp(PPL_VERSION, PPL::version()) != 0) {
    fatal("was compiled with PPL version %s, but linked with version %s",
          PPL_VERSION, PPL::version());
  }
  if (verbose) {
    std::cerr << "Parma Polyhedra Library version:\n" << PPL::version()
              << "\n\nParma Polyhedra Library banner:\n" << PPL::banner()
              << std::endl;
  }
#endif

  // Process command line options.
  process_options(argc, argv);

  if (check_file_name) {
#ifndef PPL_PIPS_HAVE_ISL
    fatal("semantic checking is unavailable; configure with --with-isl");
#else
    if (*check_file_name == '\0') {
      fatal("a reference file must follow `--check'");
    }
    if (loop_iterations != 1) {
      fatal("--check requires --iterations=1");
    }
#endif
  }

#ifdef PPL_PIPS_SUPPORTS_LIMIT_ON_CPU_TIME
  if (max_seconds_of_cpu_time > 0) {
    limit_cpu_time(max_seconds_of_cpu_time);
  }
#endif

  if (max_bytes_of_virtual_memory > 0) {
    limit_virtual_memory(max_bytes_of_virtual_memory);
  }
  // Set up the input and output streams.
  set_input(input_file_name);
  if (!check_file_name) {
    set_output(output_file_name);
  }

//  POLYHEDRON_TYPE ph;
//  Representation rep = read_polyhedron(input(), ph);
  std::unique_ptr<PIP_Parser> parser;
  if (piplib_format) {
    parser.reset(new PIP_PipLib_Parser);
  }
  else{
    parser.reset(new PIP_PolyLib_Parser);
  }
  if (!parser->read(*input_stream_p)) {
    fatal("invalid or incomplete input in `%s'", input_file_name);
  }
  const PPL::PIP_Problem& pip = parser->problem();

#ifdef PPL_PIPS_HAVE_ISL
  if (check_file_name) {
    if (parser->check_input().big_parameter) {
      fatal("--check does not support designated big parameters");
    }
    std::ifstream expected(check_file_name);
    if (!expected) {
      fatal("cannot open reference file `%s'", check_file_name);
    }
    const PPL_PIPS_Check::Reference reference
      = PPL_PIPS_Check::parse_reference(expected, parser->check_input().variables,
                                       parser->check_input().parameters);
    failure_status = 3;
    maybe_start_clock();
    pip.solve();
    const PPL_PIPS_Check::Result result
      = PPL_PIPS_Check::verify(parser->check_input(), pip, reference);
    if (!result.diagnostics.empty()) {
      std::cerr << result.diagnostics;
      if (result.diagnostics.back() != '\n') {
        std::cerr << '\n';
      }
    }
    if (result.status != 0) {
      return result.status;
    }
    set_output(output_file_name);
    parser->output_solution_tree(*output_stream_p);
    output_stream_p->flush();
    if (!*output_stream_p) {
      fatal("cannot write verified solution to `%s'", output_file_name);
    }
    maybe_print_clock();
    return 0;
  }
#endif

  maybe_start_clock();
  if (loop_iterations == 1) {
    // Compute the dual simplex on the problem.
    pip.solve();
    // Write the solution.
    parser->output_solution_tree(*output_stream_p);
  }
  else {
    std::unique_ptr<PPL::PIP_Problem> pip_p;
    // Perform a time benchmark loop executing the resolution several times.
    for (long i = 0; i < loop_iterations; ++i) {
      pip_p.reset(new PPL::PIP_Problem(pip));
      pip_p->solve();
    }
  }

#if defined(USE_PPL) || defined(USE_PIPLIB)
  maybe_print_clock();
#endif

  return 0;
}
#ifdef PPL_PIPS_HAVE_ISL
catch (const PPL_PIPS_Check::Parse_Error& e) {
  std::cerr << program_name << ": invalid reference: " << e.what() << '\n';
  return 2;
}
#endif
catch (const std::bad_alloc&) {
  if (checking_requested) {
    std::cerr << program_name << ": checking failed: out of memory\n";
    return 3;
  }
  fatal("out of memory");
  exit(1);
}
catch (const std::overflow_error& e) {
  fatal("arithmetic overflow (%s)", e.what());
  exit(1);
}
catch (...) {
  if (checking_requested) {
    std::cerr << program_name << ": checking failed: unexpected error\n";
    return 3;
  }
  fatal("internal error: please submit a bug report at https://github.com/BUGSENG/PPL/issues");
  exit(1);
}
