/* A sort of clone of the cddlib test program `lcdd'.
   Copyright (C) 2001-2010 Roberto Bagnara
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
site: https://bugseng.com/ppl . */

#if (!defined(USE_PPL) && !defined(USE_POLKA) && !defined(USE_POLYLIB))
#define USE_PPL 1
#elif \
   (defined(USE_PPL)   && defined(USE_POLKA)) \
|| (defined(USE_PPL)   && defined(USE_POLYLIB)) \
|| (defined(USE_POLKA) && defined(USE_POLYLIB))
#error "Exactly one among USE_PPL, USE_POLKA and USE_POLYLIB must be defined"
#endif

#if defined(USE_PPL)

#include "ppl.hh"
#include <utility>

#ifdef PPL_THREAD_SAFE
#define MULTI_THREADED 1
#include "Thread_Pool_defs.hh"
#include <filesystem>
#include <string_view>
#else // !defined(PPL_THREAD_SAFE)
#define MULTI_THREADED 0
#endif // !defined(PPL_THREAD_SAFE)

namespace PPL = Parma_Polyhedra_Library;

/*! @satisfies PPL-SPEC-001734 */
typedef PPL::C_Polyhedron POLYHEDRON_TYPE;

#elif defined(USE_POLKA)

#define MULTI_THREADED 0

#include <ppl-config.h>
#include <gmp.h>
#include <memory>
// Include the C standard wrappers before Polka's legacy Boolean aliases.
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cassert>
#include <climits>

extern "C" {
#define bool polka_bool
#define true polka_true
#define false polka_false
#define POLKA_NUM 3
#include <polka/poly.h>
#undef POLKA_NUM
#undef false
#undef true
#undef bool
#undef pkint_set
#define pkint_set(a,b) mpz_set((a).rep, (b))
}

struct Polka_Polyhedron_Deleter {
  void operator()(poly_t* ph) const { poly_free(ph); }
};
struct Polka_Matrix_Deleter {
  void operator()(matrix_t* mat) const { matrix_free(mat); }
};
typedef std::unique_ptr<poly_t, Polka_Polyhedron_Deleter> POLYHEDRON_TYPE;
typedef std::unique_ptr<matrix_t, Polka_Matrix_Deleter> Polka_Matrix;

// Keep the historical default; the regression executable uses a smaller
// default to exercise the real Chernikova exhaustion path.
#ifndef PPL_POLKA_MAX_ROWS
#define PPL_POLKA_MAX_ROWS 25000
#endif
static_assert(PPL_POLKA_MAX_ROWS > 0 && PPL_POLKA_MAX_ROWS <= INT_MAX,
              "invalid default Polka workspace capacity");
unsigned polka_conversion_capacity = PPL_POLKA_MAX_ROWS;

class Polka_Library {
  bool active = false;
public:
  void initialize(unsigned dimension) {
    polka_initialize(polka_false, dimension, polka_conversion_capacity);
    active = true;
  }
  ~Polka_Library() {
    if (active) {
      polka_finalize();
    }
  }
};

#elif defined(USE_POLYLIB)

#define MULTI_THREADED 0

#include <ppl-config.h>
#include <gmp.h>
#include <cstddef>
#include <memory>

extern "C" {
#include "polylib/polylibgmp.h"
}

// PolyLib grows these conversion workspaces when necessary.
const unsigned initial_conversion_capacity = 20000;

struct PolyLib_Polyhedron_Deleter {
  void operator()(Polyhedron* ph) const {
    Polyhedron_Free(ph);
  }
};

struct PolyLib_Matrix_Deleter {
  void operator()(Matrix* mat) const {
    Matrix_Free(mat);
  }
};

typedef std::unique_ptr<Polyhedron, PolyLib_Polyhedron_Deleter> POLYHEDRON_TYPE;
typedef std::unique_ptr<Matrix, PolyLib_Matrix_Deleter> PolyLib_Matrix;

#endif // defined(USE_POLYLIB)

#include "timings.hh"
#include <gmpxx.h>
#include <string>
#include <vector>
#include <set>
#include <limits>
#include <cstddef>
#include <climits>
#include <cmath>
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

#if MULTI_THREADED
#define THREAD_LOCAL thread_local
#else
#define THREAD_LOCAL
#endif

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

#if defined(USE_POLKA)
#if defined(PPL_HAVE_SYS_RESOURCE_H) && defined(PPL_HAVE_UNISTD_H) \
  && PPL_HAVE_DECL_SETRLIMIT && PPL_HAVE_DECL_SIGACTION \
  && defined(RLIMIT_CPU) && defined(SIGXCPU)
# define PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME
#endif
#elif defined(PPL_HAVE_SYS_RESOURCE_H) \
  && PPL_CXX_SUPPORTS_LIMITING_MEMORY \
  && (defined(SA_ONESHOT) || defined(SA_RESETHAND))
# define PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME
#endif

namespace {

#if defined(USE_POLKA) && defined(PPL_HAVE_GETOPT_H)
const int polka_max_rows_option = 256;
#endif

#ifdef PPL_HAVE_GETOPT_H
/*! @satisfies PPL-SPEC-001734 */
struct option long_options[] = {
  {"max-cpu",        required_argument, nullptr, 'C'},
  {"max-memory",     required_argument, nullptr, 'R'},
  {"help",           no_argument,       nullptr, 'h'},
  {"output",         required_argument, nullptr, 'o'},
  {"timings",        no_argument,       nullptr, 't'},
  {"verbose",        no_argument,       nullptr, 'v'},
#if defined(USE_POLKA)
  {"polka-max-rows", required_argument, nullptr, polka_max_rows_option},
#endif
#if defined(USE_PPL)
  {"version",        no_argument,       nullptr, 'V'},
#if !MULTI_THREADED
  {"check",          required_argument, nullptr, 'c'},
#endif
#endif
  {nullptr, 0, nullptr, 0}
};
#endif

/*! @satisfies PPL-SPEC-001734 */
void
usage(const char* const program) {
  static const char* const usage_string
#if MULTI_THREADED
    = "Usage: %s [OPTION]... [FILE]...\n"
#else // !MULTI_THREADED
    = "Usage: %s [OPTION]... [FILE]\n"
#endif // MULTI_THREADED
    "Reads an H-representation (resp., a V-representation) of a polyhedron\n"
    "and generates a V-representation (resp., an H-representation) of\n"
    "the same polyhedron.\n\n"
    "Options:\n"
#ifdef PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME
    "  -CSECS, --max-cpu=SECS  limits CPU usage to SECS seconds\n"
#endif // defined(PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME)
    "  -RMB, --max-memory=MB   limits memory usage to MB megabytes\n"
    "  -h, --help              prints this help text to stdout\n"
#if MULTI_THREADED
    "  -oPATH, --output=PATH   writes output files into directory PATH\n"
    "                          (named inputs default to current directory)\n"
    "                          (stdin uses PATH/stdin.out, or stdout without -o)\n"
#else // !MULTI_THREADED
    "  -oPATH, --output=PATH   appends output to PATH\n"
#endif // MULTI_THREADED
    "  -t, --timings           prints timings to stderr\n"
    "  -v, --verbose           produces lots of output\n"
#if defined(USE_POLKA) && defined(PPL_HAVE_GETOPT_H)
    "      --polka-max-rows=N   fixes Polka workspace capacity (default: %u rows)\n"
#endif
#if defined(USE_PPL)
    "  -V, --version           prints version information to stdout\n"
#if !MULTI_THREADED
    "  -cPATH, --check=PATH    checks if result is equal to what is in PATH\n"
#endif
#endif // defined(USE_PPL)
#ifndef PPL_HAVE_GETOPT_H
    "\n"
    "NOTE: this version does not support long options.\n"
#endif
    "\n"
    "Report bugs at <https://github.com/BUGSENG/PPL/issues>.\n";

  fprintf(stdout, usage_string, program
#if defined(USE_POLKA) && defined(PPL_HAVE_GETOPT_H)
          , static_cast<unsigned>(PPL_POLKA_MAX_ROWS)
#endif
          );
}

#if defined(USE_PPL)
#define OPTION_LETTERS "C:R:ho:tvVc:"
#else
#define OPTION_LETTERS "C:R:ho:tv"
#endif

/*! @satisfies PPL-SPEC-001734 */
const char* program_name = nullptr;

#ifdef PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME
unsigned long max_seconds_of_cpu_time = 0;
#endif // defined(PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME)

/*! @satisfies PPL-SPEC-001734 */
unsigned long max_bytes_of_virtual_memory = 0;
/*! @satisfies PPL-SPEC-001734 */
bool print_timings = false;
/*! @satisfies PPL-SPEC-001734 */
bool verbose = false;
#if defined(USE_PPL)
/*! @satisfies PPL-SPEC-001734 */
const char* check_file_name = nullptr;
#endif

[[noreturn]]
#if defined(__GNUC__)
__attribute__((format(printf, 1, 2)))
#endif
/*! @satisfies PPL-SPEC-001734 */
void
fatal(const char* format, ...) {
  va_list ap;
  va_start(ap, format);
  fprintf(stderr, "%s: ", program_name);
  vfprintf(stderr, format, ap);
  fprintf(stderr, "\n");
  va_end(ap);
  exit(1);
}

#if defined(USE_POLKA)
bool
polka_capacity_is_safe(const unsigned capacity) {
  if (capacity == 0 || capacity > static_cast<unsigned>(INT_MAX)) {
    return false;
  }
  // Match bitindex_size without rounding up by an overflowing addition.
  const std::size_t words = capacity/bitstring_size
    + (capacity%bitstring_size != 0);
  const std::size_t max_bytes = std::numeric_limits<std::size_t>::max();
  // satmat_alloc multiplies its dimensions as signed int before allocating.
  // Check both that product and the byte counts, including row pointers and
  // the dimension scratch array (its length is bounded by capacity below).
  return capacity <= static_cast<unsigned>(INT_MAX)/words
    && capacity <= max_bytes/sizeof(bitstring_t)/words
    && capacity <= max_bytes/sizeof(bitstring_t*)
    && capacity <= max_bytes/sizeof(pkint_t*)
    && capacity <= max_bytes/sizeof(int);
}

#ifdef PPL_HAVE_GETOPT_H
unsigned
parse_polka_max_rows(const char* argument) {
  if (*argument == '\0'
      || strspn(argument, "0123456789") != strlen(argument)) {
    fatal("invalid or excessive Polka workspace capacity `%s'", argument);
  }
  errno = 0;
  char* end;
  const unsigned long value = strtoul(argument, &end, 10);
  if (errno == ERANGE || *end != '\0' || value > UINT_MAX
      || !polka_capacity_is_safe(static_cast<unsigned>(value))) {
    fatal("invalid or excessive Polka workspace capacity `%s'", argument);
  }
  return static_cast<unsigned>(value);
}
#endif
#endif // defined(USE_POLKA)

// Note: for uniformity, use a vector even when single-threaded.
/*! @satisfies PPL-SPEC-001734 */
std::vector<const char*> input_file_names;

/*! @satisfies PPL-SPEC-001734 */
THREAD_LOCAL const char* input_file_name = nullptr;
/*! @satisfies PPL-SPEC-001734 */
THREAD_LOCAL std::istream* input_stream_p = nullptr;

/*! @satisfies PPL-SPEC-001734 */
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

/*! @satisfies PPL-SPEC-001734 */
std::istream&
input() {
  assert(input_stream_p != nullptr);
  return *input_stream_p;
}

// Note: in single-thread mode, output_path contains an (optional) file name.
// In multi-threaded mode, it contains the name of a directory, where the
// output file(s) will be written; each output file name is obtained by
// concatenating .out to the corresponding input file name.
/*! @satisfies PPL-SPEC-001734 */
const char* output_path = nullptr;

/*! @satisfies PPL-SPEC-001734 */
THREAD_LOCAL const char* output_file_name = nullptr;
/*! @satisfies PPL-SPEC-001734 */
THREAD_LOCAL std::ostream* output_stream_p = nullptr;

/*! @satisfies PPL-SPEC-001734 */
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

/*! @satisfies PPL-SPEC-001734 */
std::ostream&
output() {
  assert(output_stream_p != nullptr);
  return *output_stream_p;
}

[[noreturn]]
#if defined(__GNUC__)
__attribute__((format(printf, 1, 2)))
#endif
/*! @satisfies PPL-SPEC-001734 */
void
error(const char* format, ...) {
  va_list ap;
  va_start(ap, format);
  fprintf(stderr, "%s: in `%s': ", program_name, input_file_name);
  vfprintf(stderr, format, ap);
  fprintf(stderr, "\n");
  va_end(ap);
  exit(1);
}

#if defined(USE_PPL)
#if defined(__GNUC__)
__attribute__((format(printf, 1, 2)))
#endif
/*! @satisfies PPL-SPEC-001734 */
void
warning(const char* format, ...) {
  va_list ap;
  va_start(ap, format);
  fprintf(stderr, "%s: Warning: in `%s': ", program_name, input_file_name);
  vfprintf(stderr, format, ap);
  fprintf(stderr, "\n");
  va_end(ap);
}
#endif // defined(USE_PPL)

#ifdef PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME

extern "C" typedef void (* const sig_handler_type)(int);

void
set_alarm_on_cpu_time(const unsigned long seconds, sig_handler_type handler) {
  sigset_t mask;
  sigemptyset(&mask);

  struct sigaction s;
  s.sa_handler = handler;
  s.sa_mask = mask;
#if defined(USE_POLKA)
  s.sa_flags = 0;
#elif defined(SA_ONESHOT)
  s.sa_flags = SA_ONESHOT;
#elif defined(SA_RESETHAND)
  s.sa_flags = SA_RESETHAND;
#else
# error "Either SA_ONESHOT or SA_RESETHAND must be defined."
#endif

  if (sigaction(SIGXCPU, &s, 0) != 0) {
    fatal("sigaction failed: %s", strerror(errno));
  }

#if defined(USE_POLKA)
  sigaddset(&mask, SIGXCPU);
  if (sigprocmask(SIG_UNBLOCK, &mask, nullptr) != 0) {
    fatal("sigprocmask failed: %s", strerror(errno));
  }
#endif

  struct rlimit t;
  if (getrlimit(RLIMIT_CPU, &t) != 0) {
    fatal("getrlimit failed: %s", strerror(errno));
  }
  if (seconds < t.rlim_cur) {
    t.rlim_cur = seconds;
    if (setrlimit(RLIMIT_CPU, &t) != 0) {
      fatal("setrlimit failed: %s", strerror(errno));
    }
  }
}

#endif // PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME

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

/*! @satisfies PPL-SPEC-001734 */
void
limit_virtual_memory(const unsigned long) {
}

#endif // !PPL_HAVE_DECL_RLIMIT_AS

#ifdef PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME
static void
timeout(const int) {
#if defined(USE_POLKA)
  const char message[] = "TIMEOUT\n";
  const ssize_t written = write(STDERR_FILENO, message, sizeof(message) - 1);
  (void) written;
  _exit(124);
#else
  try {
    std::cerr << "TIMEOUT"
              << std::endl;
  }
  catch (...) {
  }

  try {
    if (output_file_name) {
      output() << "TIMEOUT"
               << std::endl;
    }
  }
  catch (...) {
  }

  exit(0);
#endif
}
#endif // defined(PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME)

/*! @satisfies PPL-SPEC-001734 */
void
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
    long l;
    switch (c) {
    case 0:
      break;

    case '?':
      usage(argv[0]);
      exit(1);

    case 'h':
      usage(argv[0]);
      exit(0);

#if defined(USE_POLKA) && defined(PPL_HAVE_GETOPT_H)
    case polka_max_rows_option:
      polka_conversion_capacity = parse_polka_max_rows(optarg);
      break;
#endif

#ifdef PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME

    case 'C':
#if defined(USE_POLKA)
      if (*optarg == '\0' || strspn(optarg, "0123456789") != strlen(optarg)) {
        fatal("a non-negative integer must follow `-C'");
      }
      errno = 0;
#endif
      l = strtol(optarg, &endptr, 10);
      if (*endptr || l < 0
#if defined(USE_POLKA)
          || errno == ERANGE || static_cast<rlim_t>(l) == RLIM_INFINITY
          || static_cast<unsigned long>(static_cast<rlim_t>(l))
               != static_cast<unsigned long>(l)
#endif
          ) {
        fatal("a non-negative integer must follow `-C'");
      }
      else {
        max_seconds_of_cpu_time = static_cast<unsigned long>(l);
      }
      break;

#endif // defined(PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME)

    case 'R':
      {
        const unsigned long MEGA = 1024U*1024U;
        l = strtol(optarg, &endptr, 10);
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
      output_path = optarg;
      break;

    case 't':
      print_timings = true;
      break;

    case 'v':
      verbose = true;
      break;

#if defined(USE_PPL)

    case 'V':
      fprintf(stdout, "%s\n", PPL_VERSION);
      exit(0);

#if !MULTI_THREADED
    case 'c':
      check_file_name = optarg;
      break;
#endif

#endif // defined(USE_PPL)

    default:
#if defined(USE_POLKA)
      fatal("unsupported option on this platform");
#else
      abort();
#endif
    }
  }

#if !MULTI_THREADED

  if (argc - optind > 1) {
    // We have multiple input files.
    fatal("at most one input file is accepted");
  }
  // We have one input files.
  if (optind < argc) {
    input_file_names.push_back(argv[optind]);
  }
  else {
    // If no input files have been specified: we will read from standard input.
    assert(input_file_names.empty());
  }

#else // MULTI_THREADED

  for ( ; optind < argc; ++optind) {
    input_file_names.push_back(argv[optind]);
  }

#endif // MULTI_THREADED
}

/*! @satisfies PPL-SPEC-001734 */
void
maybe_start_clock() {
  if (print_timings) {
    start_clock();
  }
}

/*! @satisfies PPL-SPEC-001734 */
void
maybe_print_clock() {
  if (print_timings) {
    std::cerr << input_file_name << " ";
    print_clock(std::cerr);
    std::cerr << std::endl;
  }
}


/*! @satisfies PPL-SPEC-001734 */
void
normalize(const std::vector<mpq_class>& source,
          std::vector<mpz_class>& dest,
          mpz_class& denominator) {
  typedef std::vector<mpq_class>::size_type size_type;
  const size_type n = source.size();
  denominator = 1;
  for (size_type i = 0; i < n; ++i) {
    mpz_lcm(denominator.get_mpz_t(),
            denominator.get_mpz_t(),
            source[i].get_den().get_mpz_t());
  }
  for (size_type i = 0; i < n; ++i) {
    dest[i] = denominator*source[i];
  }
}

/*! @satisfies PPL-SPEC-001734 */
template <typename T>
bool
guarded_read(std::istream& in, T& x) {
  try {
    in >> x;
    return !in.fail();
  }
  catch (...) {
    return false;
  }
}

/*! @satisfies PPL-SPEC-001734 */
template <typename T>
void
guarded_write(std::ostream& out, const T& x) {
  bool succeeded = false;
  try {
    out << x;
    succeeded = !out.fail();
  }
  catch (...) {
  }
  if (!succeeded) {
    fatal("cannot write to output file `%s'", output_file_name);
  }
}

#if defined (USE_POLKA)
template <>
void
guarded_write(std::ostream& out, const pkint_t& x) {
  bool succeeded = false;
  try {
    out << x.rep;
    succeeded = !out.fail();
  }
  catch (...) {
  }
  if (!succeeded)
    fatal("cannot write to output file `%s'", output_file_name);
}
#endif

/*! @satisfies PPL-SPEC-001734 */
enum Number_Type { INTEGER, RATIONAL, REAL };

/*! @satisfies PPL-SPEC-001734 */
void
read_coefficients(std::istream& in,
                  const Number_Type number_type,
                  std::vector<mpz_class>& coefficients,
                  mpz_class& denominator) {
  typedef std::vector<mpz_class>::size_type size_type;
  const size_type num_coefficients = coefficients.size();
  switch (number_type) {
  case INTEGER:
    {
      for (unsigned i = 0; i < num_coefficients; ++i) {
        if (!guarded_read(in, coefficients[i])) {
          error("missing or invalid integer coefficient");
        }
      }
      denominator = 1;
      break;
    }
  case RATIONAL:
    {
      std::vector<mpq_class> rational_coefficients(num_coefficients);
      for (unsigned i = 0; i < num_coefficients; ++i) {
#if defined(USE_POLKA)
        // GMP's stream extractor may canonicalize before a zero divisor
        // can be diagnosed. Validate it before requesting canonical form.
        std::string token;
        if (!guarded_read(in, token)
            || rational_coefficients[i].set_str(token, 10) != 0
            || rational_coefficients[i].get_den() == 0) {
          error("missing or invalid rational coefficient");
        }
        rational_coefficients[i].canonicalize();
#else
        if (!guarded_read(in, rational_coefficients[i])) {
          error("missing or invalid rational coefficient");
        }
#endif
      }
      normalize(rational_coefficients, coefficients, denominator);
      break;
    }
  case REAL:
    {
      std::vector<mpq_class> rational_coefficients(num_coefficients);
      for (unsigned i = 0; i < num_coefficients; ++i) {
        double d;
        if (!guarded_read(in, d)) {
          error("missing or invalid real coefficient");
        }
#if defined(USE_POLKA)
        if (!std::isfinite(d)) {
          error("missing or invalid real coefficient");
        }
#endif
        rational_coefficients[i] = mpq_class(d);
      }
      normalize(rational_coefficients, coefficients, denominator);
      break;
    }
  }
}

/*! @satisfies PPL-SPEC-001734 */
void
read_indexes_set(std::istream& in,
                 std::set<unsigned>& dest,
                 const char* const what) {
  assert(dest.empty());
  unsigned num_elements;
  if (!guarded_read(in, num_elements)) {
    error("missing or invalid number of set elements in `%s'", what);
  }
  while (num_elements--) {
    unsigned i;
    if (!guarded_read(in, i)) {
      error("missing or invalid set element in `%s'", what);
    }
    dest.insert(i);
  }
}

/*! @satisfies PPL-SPEC-001734 */
enum Representation { H, V };

/*! @satisfies PPL-SPEC-001734 */
Representation
read_polyhedron(std::istream& in, POLYHEDRON_TYPE& ph
#if defined(USE_POLKA)
                , Polka_Library& polka
#endif
                ) {
  // By default we have an H-representation.
  Representation rep = H;

  std::string s;
  std::set<unsigned> linearity;
  bool found_linearity = false;
  while (true) {
    if (!guarded_read(in, s)) {
      error("premature end of file while seeking for `begin'");
    }
    if (s == "V-representation") {
      rep = V;
    }
    else if (s == "H-representation") {
      rep = H;
    }
    else if (s == "linearity" || s == "equality" || s == "partial_enum") {
      if (found_linearity) {
        error("duplicate linearity specification");
      }
      found_linearity = true;
      read_indexes_set(in, linearity, "linearity");
      if (verbose) {
        std::cerr << "Linearity: ";
        for (const auto& element : std::as_const(linearity)) {
          std::cerr << element << " ";
        }
        std::cerr << std::endl;
      }
    }
    else if (s == "begin") {
      break;
    }
    else {
      // A comment: skip to end of line.
      in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
  }

  // Tools such as `lrs' produce "*****" instead of the number of
  // rows.  We will accept that as valid input and compute the number
  // of rows ourselves.
  bool has_num_rows = false;
  // The PPL input path ignores this value while the row count is unknown.
  unsigned num_rows = 0;
  if (!guarded_read(in, s)) {
    error("missing number of rows");
  }
  if (s != "*****") {
    std::istringstream iss(s);
    if (s.front() == '-' || !guarded_read(iss, num_rows)
        || iss.peek() != std::char_traits<char>::eof()) {
      error("illegal number of rows `%s' (\"*****\" would be accepted)",
            s.c_str());
    }
    has_num_rows = true;
  }
#if defined(USE_POLKA) || defined(USE_POLYLIB)
  if (!has_num_rows) {
    error("this comparison backend requires an explicit row count instead of `*****'");
  }
#endif

  unsigned num_columns;
  if (!guarded_read(in, s) || s.empty() || s.front() == '-') {
    error("illegal or missing number of columns");
  }
  std::istringstream column_count(s);
  if (!guarded_read(column_count, num_columns) || num_columns == 0
      || column_count.peek() != std::char_traits<char>::eof()) {
    error("illegal or missing number of columns");
  }
#if defined(USE_POLKA)
  // The standalone library uses signed int counts and fixed conversion
  // tables. Reserve a row for positivity/origin and a column for row kinds.
  if (num_columns == 0 || num_columns >= static_cast<unsigned>(INT_MAX)
      || num_rows >= static_cast<unsigned>(INT_MAX)
      || num_rows + 1 > polka_conversion_capacity
      || num_columns + 1 > polka_conversion_capacity
      || polka_conversion_capacity > static_cast<unsigned>(INT_MAX)
      || polka_conversion_capacity >
           static_cast<unsigned>(INT_MAX)/(num_columns + 1)
      || polka_conversion_capacity >
           std::numeric_limits<std::size_t>::max()/sizeof(pkint_t)
             /(num_columns + 1)) {
    error("invalid or excessive Polka matrix dimensions");
  }
  if (!linearity.empty()
      && (*linearity.begin() == 0 || *linearity.rbegin() > num_rows)) {
    error("linearity index is outside the input matrix");
  }
#endif
#if defined(USE_POLYLIB)
  // PolyLib stores allocation sizes in int and multiplies unsigned sizes.
  // Reserve an extra row for the origin and an extra column for row kinds.
  if (num_columns == 0 || num_columns >= static_cast<unsigned>(INT_MAX)
      || num_rows >= static_cast<unsigned>(INT_MAX)) {
    error("invalid or excessive PolyLib matrix dimensions");
  }
  const std::size_t max_values_by_bytes
    = std::numeric_limits<std::size_t>::max()/sizeof(Value);
  const std::size_t max_values
    = (max_values_by_bytes < static_cast<unsigned>(INT_MAX))
      ? max_values_by_bytes : static_cast<unsigned>(INT_MAX);
  const std::size_t max_matrix_rows = max_values/(num_columns + 1);
  // Besides the input, conversion constructs a homogeneous identity matrix
  // and a workspace with at least initial_conversion_capacity rows.
  if (num_rows + 1 > max_matrix_rows || num_columns > max_matrix_rows
      || initial_conversion_capacity > max_matrix_rows) {
    error("invalid or excessive PolyLib matrix dimensions");
  }
  if (!linearity.empty()
      && (*linearity.begin() == 0 || *linearity.rbegin() > num_rows)) {
    error("linearity index is outside the input matrix");
  }
#endif
  const unsigned space_dim = num_columns - 1;

  if (!guarded_read(in, s)) {
    error("missing number type");
  }
  Number_Type number_type = INTEGER;
  if (s == "integer") {
    number_type = INTEGER;
  }
  else if (s == "rational") {
    number_type = RATIONAL;
  }
  else if (s == "real") {
    number_type = REAL;
  }
  else {
    error("illegal number type `%s'", s.c_str());
  }

  if (verbose) {
    std::cerr << "Problem dimension: ";
    if (has_num_rows) {
      std::cerr << num_rows;
    }
    else {
      std::cerr << '?';
    }
    std::cerr << " x " << num_columns
              << "; number type: " << s
              << std::endl;
  }

#if defined(USE_PPL)

  PPL::Constraint_System cs;
  PPL::Generator_System gs;

#elif defined(USE_POLKA)

  // Initialize Polka in closed rational (non-strict) mode.
  polka.initialize(space_dim);
  // Declare and allocate a Polka matrix.
  Polka_Matrix mat(matrix_alloc(num_rows+1, space_dim+2, polka_false));
  if (!mat) {
    throw std::bad_alloc();
  }

#elif defined(USE_POLYLIB)

  // Declare and allocate a PolyLib matrix.
  PolyLib_Matrix mat(Matrix_Alloc(num_rows+1, space_dim+2));
  if (!mat) {
    throw std::bad_alloc();
  }

#endif

  unsigned row = 0;
  const std::set<unsigned>::iterator linearity_end = linearity.end();
  if (rep == V) {
    // The V representation allows for `space_dim' coordinates.
    std::vector<mpz_class> coefficients(space_dim);
    mpz_class denominator;
    bool has_a_point = false;
    for (row = 0; !has_num_rows || row < num_rows; ++row) {
      int vertex_marker;
      if (!has_num_rows) {
        // Must be prepared to read an "end" here.
        if (!guarded_read(in, s)) {
          error("missing vertex marker");
        }
        if (s == "end") {
          break;
        }
        std::istringstream iss(s);
        if (!guarded_read(iss, vertex_marker)
            || vertex_marker < 0 || vertex_marker > 1) {
          error("illegal vertex marker `%s'", s.c_str());
        }
      }
      else if (!guarded_read(in, vertex_marker)
               || vertex_marker < 0 || vertex_marker > 1) {
        error("illegal or missing vertex marker");
      }
      read_coefficients(in, number_type, coefficients, denominator);

#if defined(USE_POLKA) || defined(USE_POLYLIB)
      if (vertex_marker == 1
          && linearity.find(row+1) != linearity_end) {
        error("a point cannot occur in the linearity set");
      }
      if (vertex_marker == 0) {
        bool nonzero = false;
        for (unsigned j = 0; j < space_dim; ++j) {
          nonzero = nonzero || coefficients[j] != 0;
        }
        if (!nonzero) {
          error("a ray or line must have a nonzero coordinate");
        }
      }
#endif

#if defined(USE_PPL)
      // PPL variables have indices 0, 1, ..., space_dim-1.
      PPL::Linear_Expression e;
      for (unsigned j = space_dim; j-- > 0; ) {
        e += coefficients[j] * PPL::Variable(j);
      }
#elif defined(USE_POLKA)
      // NewPolka variables have indices 2, 3, ..., space_dim+1.
      for (unsigned j = space_dim; j-- > 0; ) {
        pkint_set(mat->p[row][j+2], coefficients[j].get_mpz_t());
      }
#elif defined(USE_POLYLIB)
      // PolyLib variables have indices 1, 2, ..., space_dim.
      for (unsigned j = space_dim; j-- > 0; ) {
        value_assign(mat->p[row][j+1], coefficients[j].get_mpz_t());
      }
#endif
      if (vertex_marker == 1) {
        assert(linearity.find(row+1) == linearity_end);
#if defined(USE_PPL)
        gs.insert(point(e, denominator));
#elif defined(USE_POLKA)
        // NewPolka stores the generator kind at index 0 (1 = ray/point)
        // and the common denominator at index 1.
        pkint_set_si(mat->p[row][0], 1);
        pkint_set(mat->p[row][1], denominator.get_mpz_t());
#elif defined(USE_POLYLIB)
        // PolyLib stores the generator kind at index 0 (1 = ray/point)
        // and the common denominator at index space_dim+1.
        value_set_si(mat->p[row][0], 1);
        value_assign(mat->p[row][space_dim+1], denominator.get_mpz_t());
#endif
        has_a_point = true;
      }
      else if (linearity.find(row+1) != linearity_end) {
#if defined(USE_PPL)
        gs.insert(line(e));
#elif defined(USE_POLKA)
        // NewPolka stores the generator kind at index 0 (0 = line)
        // and the common denominator at index 1 (0 for ray/line).
        pkint_set_si(mat->p[row][0], 0);
        pkint_set_si(mat->p[row][1], 0);
#elif defined(USE_POLYLIB)
        // PolyLib stores the generator kind at index 0 (0 = line)
        // and the common denominator at index space_dim+1 (0 for ray/line).
        value_set_si(mat->p[row][0], 0);
        value_set_si(mat->p[row][space_dim+1], 0);
#endif
      }
      else {
#if defined(USE_PPL)
        gs.insert(ray(e));
#elif defined(USE_POLKA)
        // NewPolka stores the generator kind at index 0 (1 = ray/point)
        // and the common denominator at index 1 (0 for ray/line).
        pkint_set_si(mat->p[row][0], 1);
        pkint_set_si(mat->p[row][1], 0);
#elif defined(USE_POLYLIB)
        // PolyLib stores the generator kind at index 0 (1 = ray/point)
        // and the common denominator at index space_dim+1 (0 for ray/line).
        value_set_si(mat->p[row][0], 1);
        value_set_si(mat->p[row][space_dim+1], 0);
#endif
      }
    }
    // Every non-empty generator system must have at least one point.
    if (row > 0 && !has_a_point) {
#if defined(USE_PPL)
      gs.insert(PPL::point());
#elif defined(USE_POLKA)
      // Add the origin as a point.
      pkint_set_si(mat->p[num_rows][0], 1);
      pkint_set_si(mat->p[num_rows][1], 1);
      for (unsigned j = space_dim; j-- > 0; ) {
        pkint_set_si(mat->p[num_rows][j+2], 0);
      }
      ++num_rows;
#elif defined(USE_POLYLIB)
      // Add the origin as a point.
      value_set_si(mat->p[num_rows][0], 1);
      value_set_si(mat->p[num_rows][space_dim+1], 1);
      for (unsigned j = space_dim; j-- > 0; ) {
        value_set_si(mat->p[num_rows][j+1], 0);
      }
      ++num_rows;
#endif
    }

    if (verbose) {
      if (!has_num_rows) {
        std::cerr << "Problem dimension: " << row << " x " << num_columns
                  << "; number type: " << s
                  << std::endl;
      }
#if defined(USE_PPL)
      using namespace PPL::IO_Operators;
      std::cerr << "Generator system:\n" << gs << std::endl;
#elif defined(USE_POLKA)
      std::cerr << "Generator system: " << num_rows << " rows\n";
#elif defined(USE_POLYLIB)
      fprintf(stderr, "Generator system:\n");
      mat->NbRows = num_rows;
      Matrix_Print(stderr, nullptr, mat.get());
#endif
    }
  }
  else {
    assert(rep == H);
    // The H representation stores the inhomogeneous term at index 0,
    // and the variables' coefficients at indices 1, 2, ..., space_dim.
    std::vector<mpz_class> coefficients(space_dim+1);
    mpz_class denominator;
    for (row = 0; !has_num_rows || row < num_rows; ++row) {
      if (!has_num_rows) {
        // Must be prepared to read an "end" here.
        std::getline(in, s);
        if (!in) {
          error("premature end of file while seeking "
                "for coefficients or `end'");
        }
        if (s.substr(0, 2) == "end") {
          break;
        }
        std::istringstream iss(s);
        read_coefficients(iss, number_type, coefficients, denominator);
      }
      else {
        read_coefficients(in, number_type, coefficients, denominator);
      }
#if defined(USE_PPL)
      // PPL variables have indices 0, 1, ..., space_dim-1.
      PPL::Linear_Expression e;
      for (unsigned j = num_columns; j-- > 1; ) {
        e += coefficients[j] * PPL::Variable(j-1);
      }
      e += coefficients[0];
#elif defined(USE_POLKA)
      // NewPolka variables have indices 2, 3, ..., space_dim+1.
      for (unsigned j = num_columns; j-- > 1; ) {
        pkint_set(mat->p[row][j+1], coefficients[j].get_mpz_t());
      }
      // NewPolka stores the inhomogeneous term at index 1.
      pkint_set(mat->p[row][1], coefficients[0].get_mpz_t());
#elif defined(USE_POLYLIB)
      // PolyLib variables have indices 1, 2, ..., space_dim.
      for (unsigned j = num_columns; j-- > 1; ) {
        value_assign(mat->p[row][j], coefficients[j].get_mpz_t());
      }
      // PolyLib stores the inhomogeneous term at index space_dim+1.
      value_assign(mat->p[row][space_dim+1], coefficients[0].get_mpz_t());
#endif

      if (linearity.find(row+1) != linearity_end) {
#if defined(USE_PPL)
        cs.insert(e == 0);
#elif defined(USE_POLKA)
        // NewPolka stores the constraint kind at index 0 (0 = equality).
        pkint_set_si(mat->p[row][0], 0);
#elif defined(USE_POLYLIB)
        // PolyLib stores the constraint kind at index 0 (0 = equality).
        value_set_si(mat->p[row][0], 0);
#endif
      }
      else {
#if defined(USE_PPL)
        cs.insert(e >= 0);
#elif defined(USE_POLKA)
        // NewPolka stores the constraint kind at index 0 (1 = inequality).
        pkint_set_si(mat->p[row][0], 1);
#elif defined(USE_POLYLIB)
        // PolyLib stores the constraint kind at index 0 (1 = inequality).
        value_set_si(mat->p[row][0], 1);
#endif
      }
    }

    if (verbose) {
      if (!has_num_rows) {
        std::cerr << "Problem dimension: " << row << " x " << num_columns
                  << "; number type: " << s
                  << std::endl;
      }
#if defined(USE_PPL)
      using namespace PPL::IO_Operators;
      std::cerr << "Constraint system:\n" << cs << std::endl;
#elif defined(USE_POLKA)
      std::cerr << "Constraint system: " << num_rows << " rows\n";
#elif defined(USE_POLYLIB)
      fprintf(stderr, "Constraint system:\n");
      mat->NbRows = num_rows;
      Matrix_Print(stderr, nullptr, mat.get());
#endif
    }
  }

  if (has_num_rows) {
    if (!guarded_read(in, s)) {
      error("premature end of file while seeking for `end'");
    }

    if (s != "end") {
      error("`%s' found while seeking for `end'", s.c_str());
    }
  }

  if (rep == H) {
#if defined(USE_PPL)
    ph = PPL::C_Polyhedron(std::move(cs));
#elif defined(USE_POLKA)
    // Standalone Polka requires the homogeneous positivity constraint.
    // Attach raw input directly, so sorting and dual conversion are timed
    // together by poly_minimize rather than hidden in a pre-clock merge.
    pkint_set_si(mat->p[num_rows][0], 1);
    pkint_set_si(mat->p[num_rows][1], 1);
    for (unsigned j = 0; j < space_dim; ++j) {
      pkint_set_si(mat->p[num_rows][j+2], 0);
    }
    mat->nbrows = ++num_rows;
    ph.reset(poly_of_constraints(mat.release()));
#elif defined(USE_POLYLIB)
    // PolyLib is not lazy: it will perform the conversion immediately.
    mat->NbRows = num_rows;
    maybe_start_clock();
    ph.reset(Constraints2Polyhedron(mat.get(), initial_conversion_capacity));
    maybe_print_clock();
    if (!ph) {
      throw std::bad_alloc();
    }
#endif
  }
  else {
#if defined(USE_PPL)
    ph = PPL::C_Polyhedron(std::move(gs));
#elif defined(USE_POLKA)
    if (num_rows == 0) {
      ph.reset(poly_empty(space_dim));
    }
    else {
      mat->nbrows = num_rows;
      ph.reset(poly_of_frames(mat.release()));
    }
#elif defined(USE_POLYLIB)
    // PolyLib is not lazy: it will perform the conversion immediately.
    mat->NbRows = num_rows;
    maybe_start_clock();
    ph.reset(Rays2Polyhedron(mat.get(), initial_conversion_capacity));
    maybe_print_clock();
    if (!ph) {
      throw std::bad_alloc();
    }
#endif
  }
  return rep;
}

/*! @satisfies PPL-SPEC-001734 */
void
write_polyhedron(std::ostream& out,
                 const POLYHEDRON_TYPE& ph,
                 const Representation rep) {
  if (rep == H) {
    guarded_write(out, "H-representation\n");
  }
  else {
    assert(rep == V);
    guarded_write(out, "V-representation\n");
  }

  std::set<unsigned> linearity;
#if defined(USE_PPL)
  unsigned num_rows = 0;
  if (rep == H) {
    const PPL::Constraint_System& cs = ph.constraints();
    for (PPL::Constraint_System::const_iterator i = cs.begin(),
           cs_end = cs.end(); i != cs_end; ++i) {
      ++num_rows;
      if (i->is_equality()) {
        linearity.insert(linearity.end(), num_rows);
      }
    }
  }
  else {
    const PPL::Generator_System& gs = ph.generators();
    for (PPL::Generator_System::const_iterator i = gs.begin(),
           gs_end = gs.end(); i != gs_end; ++i) {
      ++num_rows;
      if (i->is_line()) {
        linearity.insert(linearity.end(), num_rows);
      }
    }
  }
#elif defined(USE_POLKA)
  const bool empty = poly_is_empty(ph.get()) != polka_false;
  const matrix_t* mat = empty ? nullptr : (rep == H)
    ? poly_constraints(ph.get())
    : poly_frames(ph.get());
  // An empty H representation needs a contradiction, not zero constraints.
  const unsigned num_rows = empty ? (rep == H ? 1 : 0) : mat->nbrows;
  for (unsigned i = 0; mat && i < num_rows; ++i)
    if (pkint_sgn(mat->p[i][0]) == 0) {
      linearity.insert(linearity.end(), i+1);
    }
#elif defined(USE_POLYLIB)
  // Polyhedron2Rays assumes there is a first ray even for an empty matrix.
  PolyLib_Matrix mat((rep == V && ph->NbRays == 0)
                    ? Matrix_Alloc(0, ph->Dimension + 2)
                    : (rep == H) ? Polyhedron2Constraints(ph.get())
                                 : Polyhedron2Rays(ph.get()));
  if (!mat) {
    throw std::bad_alloc();
  }
  const unsigned num_rows = mat->NbRows;
  for (unsigned i = 0; i < num_rows; ++i)
    if (value_sign(mat->p[i][0]) == 0) {
      linearity.insert(linearity.end(), i+1);
    }
#endif

  if (!linearity.empty()) {
    guarded_write(out, "linearity ");
    guarded_write(out, linearity.size());
    for (const auto& element : std::as_const(linearity)) {
      guarded_write(out, ' ');
      guarded_write(out, element);
    }
    guarded_write(out, '\n');
  }

#if defined(USE_PPL)
  const PPL::dimension_type space_dim = ph.space_dimension();
#elif defined(USE_POLKA)
  const unsigned space_dim = poly_dimension(ph.get());
#elif defined(USE_POLYLIB)
  const unsigned space_dim = mat->NbColumns - 2;
#endif

  guarded_write(out, "begin\n");
  guarded_write(out, num_rows);
  guarded_write(out, ' ');
  guarded_write(out, space_dim+1);
  guarded_write(out, ' ');
  if (rep == H) {
    guarded_write(out, "integer\n");
  }
  else {
    guarded_write(out, "rational\n");
  }
#if defined(USE_PPL)
  if (rep == H) {
    const PPL::Constraint_System& cs = ph.constraints();
    for (const PPL::Constraint& c : cs) {
      guarded_write(out, c.inhomogeneous_term());
      for (PPL::dimension_type j = 0; j < space_dim; ++j) {
        guarded_write(out, ' ');
        guarded_write(out, c.coefficient(PPL::Variable(j)));
      }
      guarded_write(out, '\n');
    }
  }
  else {
    assert(rep == V);
    const PPL::Generator_System& gs = ph.generators();
    for (const PPL::Generator& g : gs) {
      if (g.is_point()) {
        guarded_write(out, '1');
        const PPL::Coefficient& divisor = g.divisor();
        for (PPL::dimension_type j = 0; j < space_dim; ++j) {
          guarded_write(out, ' ');
          if (g.coefficient(PPL::Variable(j)) == 0) {
            guarded_write(out, '0');
          }
          else {
            mpz_class numer;
            mpz_class denom;
            PPL::assign_r(numer,
                        g.coefficient(PPL::Variable(j)),
                        PPL::ROUND_NOT_NEEDED);
            PPL::assign_r(denom, divisor, PPL::ROUND_NOT_NEEDED);
            guarded_write(out, mpq_class(numer, denom));
          }
        }
      }
      else {
        // `g' is a ray or a line.
        guarded_write(out, '0');
        for (PPL::dimension_type j = 0; j < space_dim; ++j) {
          guarded_write(out, ' ');
          guarded_write(out, g.coefficient(PPL::Variable(j)));
        }
      }
      guarded_write(out, '\n');
    }
  }
#elif defined(USE_POLKA)
  if (rep == H) {
    if (empty) {
      guarded_write(out, "-1");
      for (unsigned j = 0; j < space_dim; ++j) {
        guarded_write(out, " 0");
      }
      guarded_write(out, '\n');
    }
    for (unsigned i = 0; !empty && i < num_rows; ++i) {
      const pkint_t* c = mat->p[i];
      // The inhomogeneous term.
      guarded_write(out, c[1]);
      // The variables' coefficients.
      for (unsigned j = 0; j < space_dim; ++j) {
        guarded_write(out, ' ');
        guarded_write(out, c[j+2]);
      }
      guarded_write(out, '\n');
    }
  }
  else {
    assert(rep == V);
    for (unsigned i = 0; i < num_rows; ++i) {
      const pkint_t* g = mat->p[i];
      const pkint_t& divisor = g[1];
      guarded_write(out, pkint_sgn(divisor) == 0 ? 0 : 1);
      if (pkint_sgn(divisor) != 0)
        // `g' is a point.
        for (unsigned j = 0; j < space_dim; ++j) {
          guarded_write(out, ' ');
          if (pkint_sgn(g[j+2]) == 0) {
            guarded_write(out, '0');
          }
          else {
            mpq_class coordinate(mpz_class(g[j+2].rep), mpz_class(divisor.rep));
            coordinate.canonicalize();
            guarded_write(out, coordinate);
          }
        }
      else
        // `g' is a ray or a line.
        for (unsigned j = 0; j < space_dim; ++j) {
          guarded_write(out, ' ');
          guarded_write(out, g[j+2]);
        }
      guarded_write(out, '\n');
    }
  }
#elif defined (USE_POLYLIB)
  if (rep == H) {
    for (unsigned i = 0; i < num_rows; ++i) {
      const Value* c = mat->p[i];
      // The inhomogeneous term.
      guarded_write(out, c[space_dim+1]);
      // The variables' coefficients.
      for (unsigned j = 0; j < space_dim; ++j) {
        guarded_write(out, ' ');
        guarded_write(out, c[j+1]);
      }
      guarded_write(out, '\n');
    }
  }
  else {
    assert(rep == V);
    for (unsigned i = 0; i < num_rows; ++i) {
      const Value* g = mat->p[i];
      const Value& divisor = g[space_dim+1];
      // PolyLib's kind 1 denotes both rays and points; cdd distinguishes
      // them by a zero/nonzero vertex marker, just as the divisor does.
      guarded_write(out, value_sign(divisor) == 0 ? 0 : 1);
      if (value_sign(divisor) != 0)
        // `g' is a point.
        for (unsigned j = 0; j < space_dim; ++j) {
          guarded_write(out, ' ');
          if (value_sign(g[j+1]) == 0) {
            guarded_write(out, '0');
          }
          else {
            guarded_write(out, mpq_class(mpz_class(g[j+1]),
                                         mpz_class(divisor)));
          }
        }
      else
        // `g' is a ray or a line.
        for (unsigned j = 0; j < space_dim; ++j) {
          guarded_write(out, ' ');
          guarded_write(out, g[j+1]);
        }
      guarded_write(out, '\n');
    }
  }
#endif
  guarded_write(out, "end\n");

  // Flush `out'.
  bool flush_succeeded = false;
  try {
    out.flush();
    flush_succeeded = !out.fail();
  }
  catch (...) {
  }
  if (!flush_succeeded) {
    fatal("cannot write to output file `%s'", output_file_name);
  }
}

#if MULTI_THREADED
/*! \brief Builds a native output pathname for a named input.

  Append \c .out to the input basename and join it to \p path_out,
  using the current directory when the output directory is null or empty.
  Both strings must be null-terminated; \p name_in must be non-null.
  Allocation and native pathname-conversion failures may propagate.

  @satisfies PPL-SPEC-001657
*/
std::string
build_output_name(const char* path_out, const char* name_in) {
  if constexpr (std::filesystem::path::preferred_separator == '/') {
    std::string_view basename(name_in);
    const std::size_t pos = basename.find_last_of('/');
    if (pos != std::string_view::npos) {
      basename.remove_prefix(pos + 1);
    }
    std::string result = (path_out && *path_out) ? path_out : ".";
    if (result.back() != '/') {
      result += '/';
    }
    const std::size_t name_position = result.size();
    result += ".out";
    result.insert(name_position, basename);
    return result;
  }
  else {
    std::filesystem::path basename = std::filesystem::path(name_in).filename();
    basename += ".out";
    const std::filesystem::path directory = (path_out && *path_out)
      ? std::filesystem::path(path_out) : std::filesystem::path(".");
    return (directory / basename).string();
  }
}
#endif // MULTI_THREADED

/*! @satisfies PPL-SPEC-001734 */
#define CATCH_ALL                                    \
catch (const std::bad_alloc&) {                      \
  fatal("out of memory");                            \
  exit(1);                                           \
}                                                    \
catch (const std::overflow_error& e) {               \
  fatal("arithmetic overflow (%s)", e.what());       \
  exit(1);                                           \
}                                                    \
catch (...) {                                        \
  fatal("internal error: please submit a bug report at " \
        "https://github.com/BUGSENG/PPL/issues");        \
  exit(1);                                           \
}

/*! @satisfies PPL-SPEC-001734 */
void
convert(const char* name_in) try {
  // Set up the input and output streams.
  set_input(name_in);
#if MULTI_THREADED
  const bool to_stdout = name_in == nullptr && output_path == nullptr;
  const std::string name_out = to_stdout ? std::string()
    : build_output_name(output_path, name_in ? name_in : "stdin");
  set_output(to_stdout ? nullptr : name_out.c_str());
#else // !MULTI_THREADED
#if !defined(USE_POLKA)
  set_output(output_path);
#endif
#endif // MULTI_THREADED

#if defined(USE_POLKA)
  // Polyhedra must be destroyed before the library's global workspaces.
  Polka_Library polka;
#endif
  POLYHEDRON_TYPE ph;
  const Representation rep = read_polyhedron(input(), ph
#if defined(USE_POLKA)
                                            , polka
#endif
                                            );

  // Warn for misplaced linearity commands, and ignore all what follows.
  std::string s;
  while (guarded_read(input(), s)) {
    if (s == "linearity" || s == "equality" || s == "partial_enum") {
      error("the `linearity' command must occur before `begin'");
    }
    input().ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

#if defined(USE_PPL) || defined(USE_POLKA)
  maybe_start_clock();
#endif

#if defined(USE_PPL)
  enum Command { None, H_to_V, V_to_H };
  Command command = None;
#endif

  // Compute the dual representation.
  if (rep == V) {
#if defined(USE_PPL)
    command = V_to_H;
    ph.minimized_constraints();
#elif defined(USE_POLKA)
    poly_minimize(ph.get());
#endif
  }
  else {
#if defined(USE_PPL)
    command = H_to_V;
    ph.minimized_generators();
#elif defined(USE_POLKA)
    poly_minimize(ph.get());
#endif
  }

#if defined(USE_PPL) || defined(USE_POLKA)
  maybe_print_clock();
#endif

  // Write the result of the conversion.
#if defined(USE_POLKA)
  // The standalone core exits on table exhaustion. Do not open or modify
  // a requested output file until the conversion has succeeded.
  set_output(output_path);
#endif
  if (rep == V) {
    write_polyhedron(output(), ph, H);
  }
  else{
    write_polyhedron(output(), ph, V);
  }

#if defined(USE_PPL)
  // Check the result, if requested to do so.
  if (check_file_name) {
    set_input(check_file_name);
    // Read the polyhedron containing the expected result.
    PPL::C_Polyhedron e_ph;
    const Representation e_rep = read_polyhedron(input(), e_ph);

    switch (command) {
    case H_to_V:
      {
        if (e_rep == H) {
          warning("checking an H-to-V conversion with an H representation");
        }
        // Count the number of generators of `ph'.
        unsigned ph_num_generators = 0;
        for ([[maybe_unused]] const auto& generator : ph.generators()) {
          ++ph_num_generators;
        }
        // Count the number of generators of `e_ph'.
        unsigned e_ph_num_generators = 0;
        for ([[maybe_unused]] const auto& generator : e_ph.generators()) {
          ++e_ph_num_generators;
        }
        // If the polyhedra differ, that is the problem.
        if (ph != e_ph) {
          if (verbose) {
            std::cerr << "Check failed: polyhedra differ"
                      << std::endl;
          }
          exit(1);
        }
        else if (ph_num_generators != e_ph_num_generators) {
          // If we have different number of generators, we fail.
          std::cerr << "Check failed: different number of generators:\n"
                    << "expected " << e_ph_num_generators
                    << ", obtained " << ph_num_generators
                    << std::endl;
        }
        break;
      }
    case V_to_H:
      {
        if (e_rep == V) {
          warning("checking an V-to-H conversion with a V representation");
        }
        // Count the number of constraints of `ph'.
        unsigned ph_num_constraints = 0;
        for ([[maybe_unused]] const auto& constraint : ph.constraints()) {
          ++ph_num_constraints;
        }
        // Count the number of constraints of `e_ph'.
        unsigned e_ph_num_constraints = 0;
        for ([[maybe_unused]] const auto& constraint : e_ph.constraints()) {
          ++e_ph_num_constraints;
        }
        // If the polyhedra differ, that is the problem.
        if (ph != e_ph) {
          if (verbose) {
            std::cerr << "Check failed: polyhedra differ"
                      << std::endl;
          }
          exit(1);
        }
        else if (ph_num_constraints != e_ph_num_constraints) {
          // If we have different number of constraints, we fail.
          std::cerr << "Check failed: different number of constraints:\n"
                    << "expected " << e_ph_num_constraints
                    << ", obtained " << ph_num_constraints
                    << std::endl;
        }
        break;
      }
    case None:
      break;
    }
  }
#endif // defined(USE_PPL)

}
CATCH_ALL;

} // namespace

/*! @satisfies PPL-SPEC-001734 */
int
main(int argc, char* argv[]) try {
  program_name = argv[0];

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

#if defined(USE_POLKA)
  if (polka_integer != 3 || sizeof(polka_bool) != sizeof(int)) {
    fatal("requires the standalone GMP Polka library and compatible C enum ABI");
  }
  if (!polka_capacity_is_safe(polka_conversion_capacity)) {
    fatal("invalid or excessive default Polka workspace capacity");
  }
#endif

#ifdef PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME

  if (max_seconds_of_cpu_time > 0) {
    set_alarm_on_cpu_time(max_seconds_of_cpu_time, &timeout);
  }
#endif // defined(PPL_LCDD_SUPPORTS_LIMIT_ON_CPU_TIME)

  if (max_bytes_of_virtual_memory > 0) {
    limit_virtual_memory(max_bytes_of_virtual_memory);
  }

#if MULTI_THREADED
  const unsigned num_files = input_file_names.size();
  if (num_files <= 1) {
    // No need to create a thread pool, the main thread is enough.
    // Passing 0 means "read from stdin".
    convert(input_file_names.empty() ? nullptr : input_file_names.front());
  }
  else {
    // Create the thread pool.
    typedef std::function<void()> work_type;
    Thread_Pool<work_type> thread_pool(num_files);
    // Submit all conversion tasks.
    for (const char* name : input_file_names) {
      work_type work = std::bind(convert, name);
      thread_pool.submit(PPL::make_threadable(work));
    }
    // Wait for all workers to complete.
    thread_pool.finalize();
  }

#else // !MULTI_THREADED

  assert(input_file_names.size() <= 1);
  // Passing 0 means "read from stdin".
  convert(input_file_names.empty() ? nullptr : input_file_names.front());

#endif // !MULTI_THREADED

  return 0;
}
CATCH_ALL;
