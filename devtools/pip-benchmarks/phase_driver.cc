/* Native PPL / GMP PipLib / ISL phase adapter.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com).
   GNU Affero General Public License version 3 only; see PPL COPYING.
   Each optional solver is called only through its public interface.
   No solver library or canonical checkout is modified by this tool. */
#ifndef PPL_PIPS_DEMO_SOURCE
#error Define PPL_PIPS_DEMO_SOURCE to a quoted clean production ppl_pips.cc
#endif
#ifdef PPL_PIPS_HAVE_ISL
#error The production PPL checker must not be enabled in the timing adapter
#endif
#define main embedded_production_ppl_pips_main
#include PPL_PIPS_DEMO_SOURCE
#undef main
#ifndef PPL_GMP_INTEGERS
#error This comparison adapter requires the GMP coefficient configuration
#endif
#ifdef PIP_PHASE_HAVE_PIPLIB
#define PIPLIB_INT_GMP
#include <piplib/piplib.h>
#endif
#ifdef PIP_PHASE_HAVE_ISL
#include <isl/constraint.h>
#include <isl/ctx.h>
#include <isl/local_space.h>
#include <isl/options.h>
#include <isl/set.h>
#include <isl/space.h>
#include <isl/val.h>
#include <isl/val_gmp.h>
#include <isl/version.h>
#endif
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fcntl.h>
#include <limits>
#include <unistd.h>

namespace Phase {
namespace fs = std::filesystem;
using U = std::uint64_t;
#include "canonical_parser.hh"

enum class Backend { ppl, piplib, isl };
Backend backend(const std::string& name) {
  if (name == "ppl") return Backend::ppl;
#ifdef PIP_PHASE_HAVE_PIPLIB
  if (name == "piplib") return Backend::piplib;
#endif
#ifdef PIP_PHASE_HAVE_ISL
  if (name == "isl") return Backend::isl;
#endif
  throw std::runtime_error("unknown or disabled backend: " + name);
}

struct Clock {
  rusage usage{};
  Clock() {
    if (getrusage(RUSAGE_SELF, &usage))
      throw std::runtime_error("getrusage failed");
  }
};
U micros(const timeval& t) { return U(t.tv_sec) * 1000000 + U(t.tv_usec); }
struct Metric {
  U user_us = 0, system_us = 0, intervals = 0;
  void add(const Clock& before, const Clock& after) {
    const U bu = micros(before.usage.ru_utime), au = micros(after.usage.ru_utime);
    const U bs = micros(before.usage.ru_stime), as = micros(after.usage.ru_stime);
    if (au < bu || as < bs) throw std::runtime_error("CPU counter decreased");
    user_us += au - bu; system_us += as - bs; ++intervals;
  }
  U cpu_ns() const { return (user_us + system_us) * 1000; }
};

#ifdef PIP_PHASE_HAVE_PIPLIB
struct PipMatrixFree { void operator()(PipMatrix* p) const { if (p) pip_matrix_free(p); } };
struct PipQuastFree { void operator()(PipQuast* p) const { if (p) pip_quast_free(p); } };
struct PipOptionsFree { void operator()(PipOptions* p) const { if (p) pip_options_free(p); } };
using PipMatrixPtr = std::unique_ptr<PipMatrix, PipMatrixFree>;
using PipQuastPtr = std::unique_ptr<PipQuast, PipQuastFree>;
using PipOptionsPtr = std::unique_ptr<PipOptions, PipOptionsFree>;

PipMatrixPtr pip_matrix(const PIP_Parser::Coeff_Vector& values,
                        const PIP_Parser::Int_Vector& types, U width) {
  if (width < 1 || width + 1 > UINT_MAX || types.size() > UINT_MAX
      || types.size() > std::size_t(INT_MAX) / (width + 1))
    throw std::runtime_error("PipLib native matrix dimensions overflow");
  PipMatrixPtr result(pip_matrix_alloc(static_cast<unsigned>(types.size()),
                                      static_cast<unsigned>(width + 1)));
  if (!result) throw std::bad_alloc();
  for (std::size_t i = 0; i < types.size(); ++i) {
    mpz_set_si(result->p[i][0], types[i]);
    for (U j = 0; j < width; ++j)
      mpz_set(result->p[i][j + 1], values[i * width + j].get_mpz_t());
  }
  return result;
}
std::string pip_render(PipQuast* q) {
  char* buffer = nullptr; std::size_t size = 0;
  FILE* file = open_memstream(&buffer, &size);
  if (!file) throw std::runtime_error("open_memstream failed");
  try {
    if (q) pip_quast_print(file, q, 1);
    if (std::ferror(file)) throw std::runtime_error("PipLib output failed");
    const int status = std::fclose(file); file = nullptr;
    if (status) throw std::runtime_error("PipLib memory stream close failed");
    std::string output(buffer ? buffer : "", size); std::free(buffer);
    return output;
  }
  catch (...) { if (file) std::fclose(file); std::free(buffer); throw; }
}
#endif

#ifdef PIP_PHASE_HAVE_ISL
struct IslContextFree { void operator()(isl_ctx* p) const { if (p) isl_ctx_free(p); } };
struct IslSetFree { void operator()(isl_set* p) const { isl_set_free(p); } };
struct IslBasicSetFree { void operator()(isl_basic_set* p) const { isl_basic_set_free(p); } };
struct IslConstraintFree { void operator()(isl_constraint* p) const { isl_constraint_free(p); } };
using IslContext = std::unique_ptr<isl_ctx, IslContextFree>;
using IslSet = std::unique_ptr<isl_set, IslSetFree>;
using IslBasicSet = std::unique_ptr<isl_basic_set, IslBasicSetFree>;
using IslConstraint = std::unique_ptr<isl_constraint, IslConstraintFree>;
struct IslValFree { void operator()(isl_val* p) const { isl_val_free(p); } };
using IslVal = std::unique_ptr<isl_val, IslValFree>;
void isl_ok(const void* p, isl_ctx* ctx, const char* operation) {
  if (!p) {
    const char* detail = isl_ctx_last_error_msg(ctx);
    throw std::runtime_error(std::string("ISL ") + operation + ": "
                             + (detail ? detail : "operation failed"));
  }
}
isl_val* isl_integer(isl_ctx* ctx, const PPL::Coefficient& value) {
  // The public GMP constructor copies the integer. Its historical signature
  // lacks const although it does not modify the supplied mpz value.
  auto* result = isl_val_int_from_gmp(ctx,
                                    const_cast<mpz_ptr>(value.get_mpz_t()));
  isl_ok(result, ctx, "integer construction"); return result;
}
void isl_row(IslBasicSet& set, isl_ctx* ctx,
             const PPL::Coefficient* coefficients, U variables, U parameters,
             bool equality, bool context_row = false) {
  auto* local = isl_local_space_from_space(isl_basic_set_get_space(set.get()));
  isl_ok(local, ctx, "constraint space");
  IslConstraint row(equality ? isl_constraint_alloc_equality(local)
                            : isl_constraint_alloc_inequality(local));
  isl_ok(row.get(), ctx, "constraint allocation");
  const U width = (context_row ? parameters : variables + parameters);
  for (U i = 0; i < width; ++i) {
    if (coefficients[i] == 0) continue;
    const auto type = context_row || i >= variables ? isl_dim_param : isl_dim_set;
    const U index = context_row ? i : i >= variables ? i - variables : i;
    IslVal value(isl_integer(ctx, coefficients[i]));
    row.reset(isl_constraint_set_coefficient_val(row.release(), type,
                static_cast<int>(index), value.release()));
    isl_ok(row.get(), ctx, "constraint coefficient");
  }
  if (coefficients[width] != 0) {
    IslVal value(isl_integer(ctx, coefficients[width]));
    row.reset(isl_constraint_set_constant_val(row.release(), value.release()));
    isl_ok(row.get(), ctx, "constraint constant");
  }
  set.reset(isl_basic_set_add_constraint(set.release(), row.release()));
  isl_ok(set.get(), ctx, "constraint addition");
}
IslSet isl_construct(isl_ctx* ctx, const Model& model) {
  if (model.vars > INT_MAX || model.params > INT_MAX)
    throw std::runtime_error("ISL native dimensions overflow");
  auto* space = isl_space_set_alloc(ctx, static_cast<unsigned>(model.params),
                                    static_cast<unsigned>(model.vars));
  isl_ok(space, ctx, "space allocation");
  IslBasicSet set(isl_basic_set_universe(space));
  isl_ok(set.get(), ctx, "set allocation");
  // Nonnegative unknowns and parameters are part of the shared ordinary PIP
  // semantics; their native construction is charged to this phase too.
  for (U i = 0; i < model.vars + model.params; ++i) {
    auto* local = isl_local_space_from_space(isl_basic_set_get_space(set.get()));
    isl_ok(local, ctx, "nonnegative constraint space");
    IslConstraint row(isl_constraint_alloc_inequality(local));
    isl_ok(row.get(), ctx, "nonnegative constraint");
    row.reset(isl_constraint_set_coefficient_si(row.release(),
                i < model.vars ? isl_dim_set : isl_dim_param,
                static_cast<int>(i < model.vars ? i : i - model.vars), 1));
    isl_ok(row.get(), ctx, "nonnegative coefficient");
    set.reset(isl_basic_set_add_constraint(set.release(), row.release()));
    isl_ok(set.get(), ctx, "nonnegative addition");
  }
  const U width = model.vars + model.params + 1;
  for (U i = 0; i < model.rows; ++i)
    isl_row(set, ctx, model.coefficients.data() + i * width,
            model.vars, model.params, model.types[i] == 0);
  for (U i = 0; i < model.context_rows; ++i)
    isl_row(set, ctx, model.context.data() + i * (model.params + 1),
            model.vars, model.params, model.context_types[i] == 0, true);
  IslSet result(isl_set_from_basic_set(set.release()));
  isl_ok(result.get(), ctx, "set finalization"); return result;
}
#endif

#ifdef PIP_PHASE_HAVE_PIPLIB
struct PipLibrary {
  bool active = false;
  void start() { pip_init(); active = true; }
  ~PipLibrary() { if (active) pip_close(); }
};
#endif
struct Runtime {
  Backend engine;
#ifdef PIP_PHASE_HAVE_PIPLIB
  PipLibrary pip_library;
  PipOptionsPtr pip_options;
#endif
#ifdef PIP_PHASE_HAVE_ISL
  IslContext isl_context;
#endif
  explicit Runtime(Backend selected) : engine(selected) {
#ifdef PIP_PHASE_HAVE_PIPLIB
    if (engine == Backend::piplib) {
      pip_library.start();
      pip_options.reset(pip_options_init());
      if (!pip_options) throw std::bad_alloc();
      pip_options->Nq = 1; pip_options->Verbose = -1;
      pip_options->Simplify = 0; pip_options->Deepest_cut = 0;
      pip_options->Maximize = 0; pip_options->Urs_parms = 0;
      pip_options->Urs_unknowns = 0; pip_options->Compute_dual = 0;
    }
#endif
#ifdef PIP_PHASE_HAVE_ISL
    if (engine == Backend::isl) {
      isl_context.reset(isl_ctx_alloc());
      if (!isl_context) throw std::bad_alloc();
      if (isl_options_set_on_error(isl_context.get(), ISL_ON_ERROR_CONTINUE) < 0)
        throw std::runtime_error("ISL error option failed");
      isl_ctx_set_max_operations(isl_context.get(), 0);
      isl_ctx_reset_operations(isl_context.get());
    }
#endif
  }
  Runtime(const Runtime&) = delete;
  ~Runtime() = default;
};
struct Work {
  std::unique_ptr<Prepared> ppl;
#ifdef PIP_PHASE_HAVE_PIPLIB
  PipMatrixPtr pip_domain, pip_context;
  PipQuastPtr pip_answer;
#endif
#ifdef PIP_PHASE_HAVE_ISL
  IslSet isl_problem, isl_answer;
#endif
  std::string output;
  int status = -1;
};

__attribute__((noinline)) void native_construct(Work& work, const Model& model,
                                               Runtime& runtime) {
  switch (runtime.engine) {
  case Backend::ppl: work.ppl = std::make_unique<Prepared>(model); return;
#ifdef PIP_PHASE_HAVE_PIPLIB
  case Backend::piplib:
    work.pip_domain = pip_matrix(model.coefficients, model.types,
                                 model.vars + model.params + 1);
    work.pip_context = pip_matrix(model.context, model.context_types,
                                  model.params + 1); return;
#endif
#ifdef PIP_PHASE_HAVE_ISL
  case Backend::isl:
    work.isl_problem = isl_construct(runtime.isl_context.get(), model); return;
#endif
  default: throw std::runtime_error("disabled construction backend");
  }
}
__attribute__((noinline)) void native_solve(Work& work, Runtime& runtime) {
  switch (runtime.engine) {
  case Backend::ppl: {
    const auto status = work.ppl->problem().solve();
    if (status != PPL::OPTIMIZED_PIP_PROBLEM && status != PPL::UNFEASIBLE_PIP_PROBLEM)
      throw std::runtime_error("unexpected PPL status");
    work.status = status == PPL::OPTIMIZED_PIP_PROBLEM ? 1 : 0; return;
  }
#ifdef PIP_PHASE_HAVE_PIPLIB
  case Backend::piplib:
    work.pip_answer.reset(pip_solve(work.pip_domain.get(), work.pip_context.get(),
                                   -1, runtime.pip_options.get()));
    // A null quast is retained as a native outcome, never silently declared a
    // successful mathematical answer. Untimed external admission proves it.
    work.status = work.pip_answer ? 1 : 0; return;
#endif
#ifdef PIP_PHASE_HAVE_ISL
  case Backend::isl:
    // Consume the freshly built unsolved set. No copy/COW of an optimized
    // result and no saved solver result enters a subsequent iteration.
    work.isl_answer.reset(isl_set_lexmin(work.isl_problem.release()));
    isl_ok(work.isl_answer.get(), runtime.isl_context.get(), "lexmin");
    work.status = 1; return;
#endif
  default: throw std::runtime_error("disabled solve backend");
  }
}
__attribute__((noinline)) std::string native_render(Work& work, Runtime& runtime) {
  switch (runtime.engine) {
  case Backend::ppl: {
    std::ostringstream out; work.ppl->output_solution_tree(out);
    if (!out) throw std::runtime_error("PPL output failed"); return out.str();
  }
#ifdef PIP_PHASE_HAVE_PIPLIB
  case Backend::piplib: return pip_render(work.pip_answer.get());
#endif
#ifdef PIP_PHASE_HAVE_ISL
  case Backend::isl: {
    char* text = isl_set_to_str(work.isl_answer.get());
    isl_ok(text, runtime.isl_context.get(), "serialization");
    std::unique_ptr<char, decltype(&std::free)> owner(text, &std::free);
    return std::string(text);
  }
#endif
  default: throw std::runtime_error("disabled output backend");
  }
}
__attribute__((noinline)) void native_destroy(Work& work) {
  std::string().swap(work.output);
#ifdef PIP_PHASE_HAVE_ISL
  work.isl_answer.reset(); work.isl_problem.reset();
#endif
#ifdef PIP_PHASE_HAVE_PIPLIB
  work.pip_answer.reset(); work.pip_context.reset(); work.pip_domain.reset();
#endif
  work.ppl.reset(); work.status = -1;
}
U hash(const std::string& s) {
  U h = 14695981039346656037ULL;
  for (unsigned char c : s) { h ^= c; h *= 1099511628211ULL; } return h;
}
std::string json(const std::string& s) {
  std::ostringstream out; out << '"';
  for (unsigned char c : s) {
    if (c == '"' || c == '\\') out << '\\' << c;
    else if (c == '\n') out << "\\n";
    else if (c == '\r') out << "\\r";
    else if (c == '\t') out << "\\t";
    else if (c < 32) out << "\\u" << std::hex << std::setw(4) << std::setfill('0') << unsigned(c) << std::dec;
    else out << c;
  }
  out << '"'; return out.str();
}
void metric(const char* name, const Metric& m) {
  std::cout << json(name) << ":{\"cpu_ns\":" << m.cpu_ns()
    << ",\"user_us\":" << m.user_us << ",\"system_us\":" << m.system_us
    << ",\"intervals\":" << m.intervals << '}';
}
void write_new(const fs::path& path, const std::string& body) {
  const int fd = open(path.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0666);
  if (fd < 0) throw std::runtime_error("cannot create new answer file");
  FILE* out = fdopen(fd, "wb");
  if (!out) { close(fd); throw std::runtime_error("cannot open answer stream"); }
  const bool failed = std::fwrite(body.data(), 1, body.size(), out) != body.size();
  const int status = std::fclose(out);
  if (failed || status) throw std::runtime_error("answer file write failed");
}
} // namespace Phase

#ifndef PIP_PHASE_NO_MAIN
int main(int argc, char** argv) try {
  using namespace Phase; program_name = argv[0];
  fs::path input, answer; std::string selected, mode = "all", format = "pip";
  U n = 1, chunk = 64; bool timer_only = false, list = false;
  for (int i = 1; i < argc; ++i) {
    const std::string option = argv[i];
    auto value = [&]() { if (++i == argc) throw std::runtime_error("missing option value"); return std::string(argv[i]); };
    if (option == "--backend") selected = value();
    else if (option == "--input") input = value();
    else if (option == "--format") format = value();
    else if (option == "--mode") mode = value();
    else if (option == "--iterations") n = number(value());
    else if (option == "--chunk") chunk = number(value());
    else if (option == "--render") answer = value();
    else if (option == "--timer-only") timer_only = true;
    else if (option == "--list-backends") list = true;
    else throw std::runtime_error("unknown option: " + option);
  }
  if (list) {
    std::cout << "{\"available_backends\":[\"ppl\""
#ifdef PIP_PHASE_HAVE_PIPLIB
      << ",\"piplib\""
#endif
#ifdef PIP_PHASE_HAVE_ISL
      << ",\"isl\""
#endif
      << "]}\n"; return 0;
  }
  if (n > 1048576 || chunk > 1024 || chunk > n)
    throw std::runtime_error("fixed iteration/chunk bound");
  if (timer_only) {
    Metric empty; for (U i = 0; i < n; ++i) { Clock a, b; empty.add(a, b); }
    std::cout << "{\"mode\":\"timer-only\",\"clock_source\":\"getrusage-only\",\"iterations\":" << n << ',';
    metric("empty", empty); std::cout << "}\n"; return 0;
  }
  const Backend engine = backend(selected);
  if (input.empty() || (format != "pip" && format != "poly")
      || (mode != "all" && mode != "construct" && mode != "solve" && mode != "output-repeat")
      || (mode == "construct" && !answer.empty())) throw std::runtime_error("invalid adapter configuration");
  if (std::strcmp(PPL_VERSION, PPL::version())) throw std::runtime_error("PPL header/library mismatch");
  Clock setup_before; const Model model = parse(input, format == "pip");
  Runtime runtime(engine); Clock setup_after; Metric setup; setup.add(setup_before, setup_after);
  std::vector<Work> pool(static_cast<std::size_t>(chunk));
  Metric construction, solving, output, destruction, empty, total;
  U nc = 0, ns = 0, nr = 0, nd = 0; std::string expected; int expected_status = -1;
  Clock total_before;
  if (mode == "output-repeat") {
    Work work;
    { Clock a; native_construct(work, model, runtime); Clock b; construction.add(a, b); } ++nc;
    { Clock a; native_solve(work, runtime); Clock b; solving.add(a, b); } ++ns;
    expected = native_render(work, runtime);
    for (U done = 0; done < n;) {
      const U count = std::min(chunk, n - done);
      { Clock a; for (U i = 0; i < count; ++i) pool[i].output = native_render(work, runtime); Clock b; output.add(a, b); }
      for (U i = 0; i < count; ++i) { if (pool[i].output != expected) throw std::runtime_error("cached output changed"); std::string().swap(pool[i].output); }
      { Clock a, b; empty.add(a, b); } nr += count; done += count;
    }
    { Clock a; native_destroy(work); Clock b; destruction.add(a, b); } ++nd;
  }
  else {
    if (mode != "construct") {
      Work proof; native_construct(proof, model, runtime); native_solve(proof, runtime);
      expected = native_render(proof, runtime); expected_status = proof.status;
    }
    for (U done = 0; done < n;) {
      const U count = std::min(chunk, n - done);
      { Clock a; for (U i = 0; i < count; ++i) native_construct(pool[i], model, runtime); Clock b; construction.add(a, b); } nc += count;
      if (mode != "construct") {
        { Clock a; for (U i = 0; i < count; ++i) native_solve(pool[i], runtime); Clock b; solving.add(a, b); } ns += count;
        for (U i = 0; i < count; ++i) if (pool[i].status != expected_status) throw std::runtime_error("native status changed");
        if (mode == "all") {
          { Clock a; for (U i = 0; i < count; ++i) pool[i].output = native_render(pool[i], runtime); Clock b; output.add(a, b); } nr += count;
          for (U i = 0; i < count; ++i) if (pool[i].output != expected) throw std::runtime_error("fresh output changed");
        }
      }
      { Clock a; for (U i = 0; i < count; ++i) native_destroy(pool[i]); Clock b; destruction.add(a, b); } nd += count;
      { Clock a, b; empty.add(a, b); } done += count;
    }
  }
  Clock total_after; total.add(total_before, total_after);
  if (!answer.empty()) {
    const std::string body = engine == Backend::piplib
      ? "((private native phase reference)\n" + expected + ")\n" : expected;
    write_new(answer, body);
  }
  const char* construction_path = engine == Backend::ppl ? "production_update_pip"
    : engine == Backend::piplib ? "public_pip_matrix_alloc" : "public_isl_native_constraints";
  const char* output_path = engine == Backend::ppl ? "production_output_solution_tree"
    : engine == Backend::piplib ? "public_pip_quast_print_to_memory" : "public_isl_set_to_str";
  std::cout << "{\"backend\":" << json(selected) << ",\"input\":" << json(input.string())
    << ",\"format\":" << json(format) << ",\"mode\":" << json(mode)
    << ",\"clock_source\":\"getrusage-only\",\"cpu_ns_scaled_from_microseconds\":true,\"clock_resolution_ns\":1000"
    << ",\"work_pool_setup_outside_phase_and_total\":true,\"process_runtime_setup_outside_phases\":true"
    << ",\"process_runtime_teardown_outside_phase_and_total\":true"
    << ",\"construction_path\":" << json(construction_path) << ",\"output_path\":" << json(output_path)
    << ",\"iterations\":" << n << ",\"chunk\":" << chunk << ",\"variables\":" << model.vars
    << ",\"parameters\":" << model.params << ",\"rows\":" << model.rows << ",\"context_rows\":" << model.context_rows
    << ",\"constructed\":" << nc << ",\"solved\":" << ns << ",\"rendered\":" << nr << ",\"destroyed\":" << nd
    << ",\"preflight_solves\":" << ((mode == "all" || mode == "solve") ? 1 : 0)
    << ",\"output_repeat_warmup_renders\":" << (mode == "output-repeat" ? 1 : 0)
    << ",\"output_bytes_per_solve\":" << expected.size() << ",\"output_fnv1a64\":" << json(std::to_string(hash(expected))) << ',';
  metric("setup", setup); std::cout << ','; metric("construction", construction);
  std::cout << ','; metric("solving", solving); std::cout << ','; metric("output", output);
  std::cout << ','; metric("destruction", destruction); std::cout << ','; metric("empty", empty);
  std::cout << ','; metric("total", total); std::cout << "}\n"; return 0;
}
catch (const std::exception& error) {
  std::cerr << "phase_driver: " << error.what() << '\n'; return 2;
}

#endif // !PIP_PHASE_NO_MAIN
