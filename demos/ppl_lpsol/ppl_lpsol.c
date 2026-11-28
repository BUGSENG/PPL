/* Solve linear programming problems by either vertex/point enumeration
   or the primal simplex algorithm.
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

/* Expose the POSIX signal, option and resource interfaces in C18 mode. */
#ifndef _POSIX_C_SOURCE
# define _POSIX_C_SOURCE 200809L
#endif

#include "ppl-config.h"
#include "ppl_c.h"
#include <gmp.h>
#include <stdio.h>
#include <assert.h>
#include <limits.h>
#include <inttypes.h>
#include <time.h>
#include <stdarg.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <math.h>

#ifdef PPL_THREAD_SAFE
# define PPL_LPSOL_MULTI_THREADED
#endif

#ifdef PPL_LPSOL_MULTI_THREADED
#include <pthread.h>
#include "output_name.h"
#endif /* defined(PPL_LPSOL_MULTI_THREADED) */

/* All GLPK calls, including result checks, run on the main thread. */
#define PPL_LPSOL_SUPPORTS_CHECK_OPTION

#if defined(PPL_HAVE_GLPK_GLPK_H)
#include <glpk/glpk.h>
#elif defined(PPL_HAVE_GLPK_H)
#include <glpk.h>
#endif

#include "exact_lp.h"

#ifdef PPL_HAVE_GETOPT_H
# include <getopt.h>

/* Try to accommodate non-GNU implementations of `getopt()'. */
#if !defined(no_argument) && defined(NO_ARG)
#define no_argument NO_ARG
#endif

#if !defined(required_argument) && defined(REQUIRED_ARG)
#define required_argument REQUIRED_ARG
#endif

#if !defined(optional_argument) && defined(OPTIONAL_ARG)
#define optional_argument OPTIONAL_ARG
#endif

#endif /* defined(PPL_HAVE_GETOPT_H) */

#ifdef PPL_HAVE_UNISTD_H
/* Include this for `getopt()': especially important if we do not have
   <getopt.h>. */
# include <unistd.h>
#endif

#ifdef PPL_HAVE_SIGNAL_H
# include <signal.h>
#endif

#ifdef PPL_HAVE_SYS_TIME_H
# include <sys/time.h>
#endif

#ifdef PPL_HAVE_SYS_RESOURCE_H
/* This should be included after <time.h> and <sys/time.h> so as to make
   sure we have the definitions for, e.g., `ru_utime'. */
# include <sys/resource.h>
#endif

/*! @satisfies PPL-SPEC-001705 */
static const char* ppl_source_version = PPL_VERSION;

#ifdef __GNUC__
# define ATTRIBUTE_UNUSED __attribute__ ((__unused__))
#else
# define ATTRIBUTE_UNUSED
#endif

#if PPL_HAVE_DECL_GETRUSAGE
# define PPL_LPSOL_SUPPORTS_TIMINGS
#endif

/* CPU time limits only need setrlimit(RLIMIT_CPU) and a SIGXCPU handler.
   They do not depend on the address-space limits used by -R. */
#if defined(PPL_HAVE_SYS_RESOURCE_H) && PPL_HAVE_DECL_SETRLIMIT \
  && PPL_HAVE_DECL_SIGACTION && defined(RLIMIT_CPU) && defined(SIGXCPU) \
  && (defined(SA_ONESHOT) || defined(SA_RESETHAND))
# define PPL_LPSOL_SUPPORTS_LIMIT_ON_CPU_TIME
#endif

#ifdef PPL_HAVE_GETOPT_H
/*! @satisfies PPL-SPEC-001705 */
static struct option long_options[] = {
#ifdef PPL_LPSOL_SUPPORTS_CHECK_OPTION
  {"check",           optional_argument, 0, 'c'},
#endif /* defined(PPL_LPSOL_SUPPORTS_CHECK_OPTION) */
  {"help",            no_argument,       0, 'h'},
  {"incremental",     no_argument,       0, 'i'},
  {"min",             no_argument,       0, 'm'},
  {"max",             no_argument,       0, 'M'},
  {"no-optimization", no_argument,       0, 'n'},
  {"no-mip",          no_argument,       0, 'r'},
  {"max-cpu",         required_argument, 0, 'C'},
  {"max-memory",      required_argument, 0, 'R'},
  {"output",          required_argument, 0, 'o'},
  {"pricing",         required_argument, 0, 'p'},
  {"enumerate",       no_argument,       0, 'e'},
  {"simplex",         no_argument,       0, 's'},
#ifdef PPL_LPSOL_SUPPORTS_TIMINGS
  {"timings",         no_argument,       0, 't'},
#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */
  {"verbosity",       required_argument, 0, 'v'},
  {"version",         no_argument,       0, 'V'},
  {0, 0, 0, 0}
};
#endif

#ifndef PPL_LPSOL_MULTI_THREADED
/* Single-thread mode: at most one input file. */
#define USAGE_STRING0                                                   \
  "Usage: %s [OPTION]... [FILE]\n"                                      \
  "Reads a file in MPS format and attempts its solution using the optimization\n" \
  "algorithms provided by the PPL.\n\n"                                 \
  "Options:\n"
#else /* defined(PPL_LPSOL_MULTI_THREADED) */
/* Multi-thread mode: at most MAX_THREADS input files. */
#define str(s) # s
#define xstr(s) str(s)
#define USAGE_STRING0                                                     \
  "Usage: %s [OPTION]... [FILE]...\n"                                     \
  "Reads at most " xstr(MAX_THREADS) " files in MPS format and attempts " \
  "solution using the\n"                                                  \
  "optimization algorithms provided by the PPL (each input file spawns\n" \
  "an execution thread).\n\n"                                             \
  "Options:\n"
#endif /* defined(PPL_LPSOL_MULTI_THREADED) */

#ifdef PPL_LPSOL_SUPPORTS_CHECK_OPTION
#define USAGE_STRING1                                                   \
  "  -c, --check[=THRESHOLD] checks the obtained results using GLPK;\n" \
  "                          THRESHOLD sets an absolute tolerance;\n"    \
  "                          by default, it is %.10g, multiplied by\n"    \
  "                          (1 + |GLPK optimum|) for MIP optima\n"
#endif /* defined(PPL_LPSOL_SUPPORTS_CHECK_OPTION) */

#ifdef PPL_LPSOL_SUPPORTS_LIMIT_ON_CPU_TIME
#define USAGE_STRING_CPU                                                \
  "  -CSECS, --max-cpu=SECS  limits CPU usage to SECS seconds\n"
#else
#define USAGE_STRING_CPU ""
#endif

#define USAGE_STRING2                                                   \
  "  -i, --incremental       solves the problem incrementally\n"        \
  "  -m, --min               minimizes the objective function\n"        \
  "  -M, --max               maximizes the objective function (default)\n" \
  "  -n, --no-optimization   checks for satisfiability only\n"          \
  "  -r, --no-mip            consider integer variables as real variables\n" \
  USAGE_STRING_CPU                                                      \
  "  -RMB, --max-memory=MB   limits memory usage to MB megabytes\n"     \
  "  -h, --help              prints this help text to stdout\n"

#ifdef PPL_LPSOL_MULTI_THREADED
#define USAGE_STRING3                                                   \
  "  -oPATH, --output=PATH   writes output files in directory PATH\n"
#else
#define USAGE_STRING3                                                   \
  "  -oPATH, --output=PATH   appends output to PATH\n"
#endif /* !defined(PPL_LPSOL_MULTI_THREADED) */

#define USAGE_STRING4                                                   \
  "  -e, --enumerate         use the (expensive!) enumeration method\n" \
  "  -pM, --pricing=M        use pricing method M for simplex (assumes -s);\n" \
  "                          M is an int from 0 to 2, default 0:\n"     \
  "                          0 --> steepest-edge using floating point\n" \
  "                          1 --> steepest-edge using exact arithmetic\n" \
  "                          2 --> textbook\n"                          \
  "  -s, --simplex           use the simplex method\n"

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS
#define USAGE_STRING5                                                   \
  "  -t, --timings           prints timings to stderr\n"
#else /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */
#define USAGE_STRING5                                                   \
  ""
#endif /* !defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

#define USAGE_STRING6                                                   \
  "  -v, --verbosity=LEVEL   sets verbosity level (from 0 to 4, default 3):\n" \
  "                          0 --> quiet: no output except for errors and\n" \
  "                                explicitly required notifications\n" \
  "                          1 --> solver state only\n"                 \
  "                          2 --> state + optimal value\n"             \
  "                          3 --> state + optimal value + optimum location\n" \
  "                          4 --> lots of output\n"                    \
  "  -V, --version           prints version information to stdout\n"

#ifndef PPL_HAVE_GETOPT_H
#define USAGE_STRING7                                                   \
  "\n"                                                                  \
  "NOTE: this version does not support long options.\n"
#else /* defined(PPL_HAVE_GETOPT_H) */
#define USAGE_STRING7                                                   \
  ""
#endif /* !defined(PPL_HAVE_GETOPT_H) */

#define USAGE_STRING8                                                   \
  "\n"                                                                  \
  "Report bugs at <https://github.com/BUGSENG/PPL/issues>.\n"


#define OPTION_LETTERS "c::eimnMC:R:ho:p:rstVv:"

/*! @satisfies PPL-SPEC-001705 */
static const char* program_name = 0;
/*! @satisfies PPL-SPEC-001705 */
static unsigned long max_bytes_of_virtual_memory = 0;
/*! @satisfies PPL-SPEC-001705 */
static const char* output_argument = 0;
/*! @satisfies PPL-SPEC-001705 */
static int use_simplex = 0;
/*! @satisfies PPL-SPEC-001705 */
static int pricing_method = 0;
/*! @satisfies PPL-SPEC-001705 */
static int verbosity = 3;
/*! @satisfies PPL-SPEC-001705 */
static int maximize = 1;
/*! @satisfies PPL-SPEC-001705 */
static int incremental = 0;
/*! @satisfies PPL-SPEC-001705 */
static int no_optimization = 0;
/*! @satisfies PPL-SPEC-001705 */
static int no_mip = 0;

#ifdef PPL_LPSOL_SUPPORTS_CHECK_OPTION
/*! @satisfies PPL-SPEC-001705 */
static int check_results = 0;
/*! @satisfies PPL-SPEC-001705 */
static int check_results_failed = 0;
/*! @satisfies PPL-SPEC-001705 */
static double check_threshold = 0.0;
/*! @satisfies PPL-SPEC-001705 */
static int check_relative_tolerance = 0;
/*! @satisfies PPL-SPEC-001705 */
static const double default_check_threshold = 0.000000001;
#endif /* defined(PPL_LPSOL_SUPPORTS_CHECK_OPTION) */

#ifdef PPL_LPSOL_SUPPORTS_LIMIT_ON_CPU_TIME
static unsigned long max_seconds_of_cpu_time = 0;
#endif /* defined (PPL_LPSOL_SUPPORTS_LIMIT_ON_CPU_TIME) */

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS
/*! @satisfies PPL-SPEC-001705 */
static int print_timings = 0;
#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

#ifdef PPL_LPSOL_MULTI_THREADED

#define MAX_THREADS 8
static pthread_t threads[MAX_THREADS];

/* Note: each thread has its own output_file */
static __thread FILE* output_file = NULL;
/* Note: each thread has its own variable_names */
static __thread const char** variable_names = NULL;

#else /* !defined(PPL_LPSOL_MULTI_THREADED) */

/*! @satisfies PPL-SPEC-001705 */
static FILE* output_file = NULL;
/*! @satisfies PPL-SPEC-001705 */
static const char** variable_names = NULL;

#endif /* !defined(PPL_LPSOL_MULTI_THREADED) */

/*! @satisfies PPL-SPEC-001705 */
struct args_t {
  const char* input_file_name;
  FILE* output_file;
  ppl_Constraint_System_t ppl_cs;
  ppl_Linear_Expression_t ppl_objective_le;
  int dimension;
  const char** variable_names;
  int num_integer_variables;
  ppl_dimension_type* integer_variables;
  mpz_t den_lcm;
  glp_prob* reference;
  int result_status;
  mpq_t result_value;
#ifdef PPL_LPSOL_SUPPORTS_TIMINGS
  struct timeval saved_ru_utime;
#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */
};

/*! @satisfies PPL-SPEC-001705 */
typedef struct args_t args_t;

/*! @satisfies PPL-SPEC-001705 */
static void
my_exit(int status) {
#ifdef PPL_LPSOL_MULTI_THREADED
  /* A failing worker must not finalize PPL while other workers use it. */
  if (status != 0) {
    if (output_file != NULL)
      fflush(output_file);
    fflush(stderr);
    _Exit(status);
  }
#endif
  (void) ppl_finalize();
  exit(status);
}

/*! @satisfies PPL-SPEC-001705 */
void
fatal(const char* format, ...) {
  va_list ap;
  fprintf(stderr, "%s: ", program_name);
  va_start(ap, format);
  vfprintf(stderr, format, ap);
  va_end(ap);
  fprintf(stderr, "\n");
  my_exit(1);
}


#ifdef PPL_LPSOL_SUPPORTS_CHECK_OPTION
/*! @satisfies PPL-SPEC-001705 */
static void
error(const char* format, ...) {
  va_list ap;
  fprintf(stderr, "%s: ", program_name);
  va_start(ap, format);
  vfprintf(stderr, format, ap);
  va_end(ap);
  fprintf(stderr, "\n");
  if (output_argument) {
    va_start(ap, format);
    vfprintf(output_file, format, ap);
    va_end(ap);
    fprintf(output_file, "\n");
  }
}
#endif /* defined(PPL_LPSOL_SUPPORTS_CHECK_OPTION) */


/*! @satisfies PPL-SPEC-001705 */
static const char*
get_ppl_version() {
  const char* p;
  (void) ppl_version(&p);
  return p;
}

/*! @satisfies PPL-SPEC-001705 */
static const char*
get_ppl_banner() {
  const char* p;
  (void) ppl_banner(&p);
  return p;
}

/*! @satisfies PPL-SPEC-001705 */
static void
process_options(int argc, char* argv[]) {
#ifdef PPL_HAVE_GETOPT_H
  int option_index;
#endif
  int enumerate_required = 0;
  int simplex_required = 0;
  int incremental_required = 0;
  int no_optimization_required = 0;
  int no_mip_required = 0;
  int c;
  char* endptr;
  long l;
#ifdef PPL_LPSOL_SUPPORTS_CHECK_OPTION
  double d;
#endif

  while (1) {
#ifdef PPL_HAVE_GETOPT_H
    option_index = 0;
    c = getopt_long(argc, argv, OPTION_LETTERS, long_options, &option_index);
#else
    c = getopt(argc, argv, OPTION_LETTERS);
#endif
    if (c == EOF)
      break;

    switch (c) {
    case 0:
      break;

#ifdef PPL_LPSOL_SUPPORTS_CHECK_OPTION
    case 'c':
      check_results = 1;
      check_relative_tolerance = optarg == NULL;
      if (optarg) {
        errno = 0;
        d = strtod(optarg, &endptr);
        if (endptr == optarg || *endptr || errno == ERANGE
            || !isfinite(d) || d < 0.0)
          fatal("only a non-negative floating point number can `-c'");
        else
          check_threshold = d;
      }
      else
        check_threshold = default_check_threshold;
      break;
#endif /* defined(PPL_LPSOL_SUPPORTS_CHECK_OPTION) */

    case 'm':
      maximize = 0;
      break;

    case 'M':
      maximize = 1;
      break;

    case '?':
      /* getopt() has already described the invalid option. */
      fprintf(stderr, "Try `%s --help' for more information.\n", argv[0]);
      my_exit(1);
      break;

    case 'h':
      fprintf(stdout, USAGE_STRING0, argv[0]);
#ifdef PPL_LPSOL_SUPPORTS_CHECK_OPTION
      fprintf(stdout, USAGE_STRING1, default_check_threshold);
#endif
      fputs(USAGE_STRING2, stdout);
      fputs(USAGE_STRING3, stdout);
      fputs(USAGE_STRING4, stdout);
      fputs(USAGE_STRING5, stdout);
      fputs(USAGE_STRING6, stdout);
      fputs(USAGE_STRING7, stdout);
      fputs(USAGE_STRING8, stdout);
      my_exit(0);
      break;

    case 'C':
#ifdef PPL_LPSOL_SUPPORTS_LIMIT_ON_CPU_TIME
      l = strtol(optarg, &endptr, 10);
      if (endptr == optarg || *endptr || l < 0)
        fatal("a non-negative integer must follow `-C'");
      else
        max_seconds_of_cpu_time = l;
#else
      /* Reject the advertised-elsewhere option instead of aborting. */
      fatal("CPU time limits (-C, --max-cpu) are unavailable on this platform");
#endif /* defined (PPL_LPSOL_SUPPORTS_LIMIT_ON_CPU_TIME) */
      break;

    case 'R':
      l = strtol(optarg, &endptr, 10);
      if (endptr == optarg || *endptr || l < 0)
        fatal("a non-negative integer must follow `-R'");
      else if (((unsigned long) l) > ULONG_MAX/(1024*1024))
        max_bytes_of_virtual_memory = ULONG_MAX;
      else
        max_bytes_of_virtual_memory = (unsigned long) l*1024*1024;
      break;

    case 'o':
      output_argument = optarg;
      break;

    case 'p':
      l = strtol(optarg, &endptr, 10);
      if (*endptr || l < 0 || l > 2)
        fatal("0 or 1 or 2 must follow `-p'");
      else
        pricing_method = l;
      break;

    case 'e':
      enumerate_required = 1;
      break;

    case 's':
      simplex_required = 1;
      break;

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS

    case 't':
      print_timings = 1;
      break;

#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

    case 'v':
      l = strtol(optarg, &endptr, 10);
      if (*endptr || l < 0 || l > 4)
        fatal("verbosity must be an integer between 0 and 4");
      else
        verbosity = l;
      break;

    case 'V':
      fprintf(stdout, "%s\n", PPL_VERSION);
      my_exit(0);
      break;

    case 'i':
      incremental_required = 1;
      break;

    case 'n':
      no_optimization_required = 1;
      break;

    case 'r':
      no_mip_required = 1;
      break;

    default:
      /* Every letter in OPTION_LETTERS has a case above. */
      fatal("unsupported option `-%c'", c);
    }
  }

  if (enumerate_required
      && (simplex_required
          || incremental_required))
      fatal("-e option is incompatible with -i and -s");

  if (enumerate_required)
    use_simplex = 0;
  else if (simplex_required)
    use_simplex = 1;

  if (incremental_required)
    incremental = 1;

  if (no_optimization_required)
    no_optimization = 1;

  if (no_mip_required)
    no_mip = 1;

  if (optind >= argc) {
    if (verbosity >= 4)
      fprintf(stderr,
              "Parma Polyhedra Library version:\n%s\n\n"
              "Parma Polyhedra Library banner:\n%s\n",
              get_ppl_version(),
              get_ppl_banner());
    else
      fatal("no input files");
  }

#ifndef PPL_LPSOL_MULTI_THREADED
  if (argc - optind > 1)
    /* We have multiple input files. */
    fatal("only one input file is accepted");
#else /* defined(PPL_LPSOL_MULTI_THREADED) */
  if (argc - optind > MAX_THREADS)
    fatal("at most " xstr(MAX_THREADS) " input files are accepted" );
  if (output_argument == NULL)
    fatal("option -oPATH is mandatory");
  if (output_argument[0] == '\0')
    fatal("option -oPATH requires a non-empty output directory");
#endif /* defined(PPL_LPSOL_MULTI_THREADED) */

}

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS

/*! @satisfies PPL-SPEC-001705 */
static void
start_clock(struct timeval* saved_ru_utime) {
  struct rusage rsg;
  if (getrusage(RUSAGE_SELF, &rsg) != 0)
    fatal("getrusage failed: %s", strerror(errno));
  else
    *saved_ru_utime = rsg.ru_utime;
}

/*! @satisfies PPL-SPEC-001705 */
static void
print_clock(FILE* f, struct timeval* saved_ru_utime) {
  struct rusage rsg;
  if (getrusage(RUSAGE_SELF, &rsg) != 0)
    fatal("getrusage failed: %s", strerror(errno));
  else {
    time_t current_secs = rsg.ru_utime.tv_sec;
    time_t current_usecs = rsg.ru_utime.tv_usec;
    time_t saved_secs = saved_ru_utime->tv_sec;
    time_t saved_usecs = saved_ru_utime->tv_usec;
    uintmax_t secs;
    int csecs;
    assert(current_secs >= saved_secs);
    secs = (uintmax_t) current_secs - (uintmax_t) saved_secs;
    if (current_usecs < saved_usecs) {
      csecs = (int) ((((1000000 + current_usecs) - saved_usecs) + 5000)
                     / 10000);
      assert(secs > 0);
      --secs;
    }
    else {
      csecs = (int) (((current_usecs - saved_usecs) + 5000) / 10000);
    }
    if (csecs == 100) {
      ++secs;
      csecs = 0;
    }
    assert(csecs >= 0 && csecs < 100);
    fprintf(f, "%" PRIuMAX ".%.2d", secs, csecs);
  }
}

#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

#ifdef PPL_LPSOL_SUPPORTS_LIMIT_ON_CPU_TIME

static void
set_alarm_on_cpu_time(unsigned long seconds, void (*handler)(int)) {
  sigset_t mask;
  struct sigaction s;
  struct rlimit t;

  sigemptyset(&mask);

  s.sa_handler = handler;
  s.sa_mask = mask;
#if defined(SA_ONESHOT)
  s.sa_flags = SA_ONESHOT;
#elif defined(SA_RESETHAND)
  s.sa_flags = SA_RESETHAND;
#else
# error "Either SA_ONESHOT or SA_RESETHAND must be defined."
#endif

  if (sigaction(SIGXCPU, &s, 0) != 0)
    fatal("sigaction failed: %s", strerror(errno));

  if (getrlimit(RLIMIT_CPU, &t) != 0)
    fatal("getrlimit failed: %s", strerror(errno));

  if ((rlim_t) seconds < t.rlim_cur) {
    t.rlim_cur = (rlim_t) seconds;
    if (setrlimit(RLIMIT_CPU, &t) != 0)
      fatal("setrlimit failed: %s", strerror(errno));
  }
}

#endif /* defined(PPL_LPSOL_SUPPORTS_LIMIT_ON_CPU_TIME) */

#if PPL_CXX_SUPPORTS_LIMITING_MEMORY && PPL_HAVE_DECL_RLIMIT_AS

void
limit_virtual_memory(unsigned long bytes) {
  struct rlimit t;

  if (getrlimit(RLIMIT_AS, &t) != 0)
    fatal("getrlimit failed: %s", strerror(errno));

  if (bytes < t.rlim_cur) {
    t.rlim_cur = bytes;
    if (setrlimit(RLIMIT_AS, &t) != 0)
      fatal("setrlimit failed: %s", strerror(errno));
  }
}

#else

/*! @satisfies PPL-SPEC-001705 */
void
limit_virtual_memory(unsigned long bytes ATTRIBUTE_UNUSED) {
}

#endif /* !PPL_HAVE_DECL_RLIMIT_AS */

#ifdef PPL_LPSOL_SUPPORTS_LIMIT_ON_CPU_TIME

static void
my_timeout(int dummy ATTRIBUTE_UNUSED) {
  fprintf(stderr, "TIMEOUT\n");
  if (output_argument && output_file != NULL)
    fprintf(output_file, "TIMEOUT\n");
#ifdef PPL_LPSOL_MULTI_THREADED
  /* The signal can interrupt the master while workers are still using PPL. */
  if (output_file != NULL)
    fflush(output_file);
  fflush(stderr);
  _Exit(0);
#else
  my_exit(0);
#endif
}

#endif /* defined(PPL_LPSOL_SUPPORTS_LIMIT_ON_CPU_TIME) */

/*! @satisfies PPL-SPEC-001705 */
static mpz_t tmp_z;
/*! @satisfies PPL-SPEC-001705 */
static ppl_Coefficient_t ppl_coeff;
/*! @satisfies PPL-SPEC-001705 */
static glp_prob* glpk_lp;

/*! Workers publish exact results; the main thread checks them after joining.

  @satisfies PPL-SPEC-001705
*/
static void
record_result(args_t* args, int status, mpq_srcptr value) {
  if (!check_results)
    return;
  args->result_status = status;
  if (value != NULL) {
    mpq_set(args->result_value, value);
    mpq_canonicalize(args->result_value);
  }
}

/*! @satisfies PPL-SPEC-001705 */
static void
check_result(args_t* args) {
  const int ppl_status = args->result_status;
  glp_prob* glpk_lp = args->reference;
  const char* ppl_status_string;
  const char* glpk_status_string;
  int glpk_status;
  int treat_as_lp = 0;
  glp_smcp glpk_smcp;
  mpq_t reference_value, difference, tolerance;
  const char* diagnostic;

  if (!check_results)
    return;

  if (no_mip || args->num_integer_variables == 0)
    treat_as_lp = 1;

  mpq_inits(reference_value, difference, tolerance, NULL);
  glp_set_obj_dir(glpk_lp, (maximize ? GLP_MAX : GLP_MIN));

  glp_init_smcp(&glpk_smcp);
  /* Disable GLPK output. */
  glpk_smcp.msg_lev = GLP_MSG_OFF;

  if (treat_as_lp) {
    if (!ppl_lpsol_exact_lp(glpk_lp, &glpk_status, reference_value,
                            &diagnostic)) {
      error("check failed: %s", diagnostic);
      check_results_failed = 1;
      goto done;
    }
  }
  else {
    /* MIP case. */
    glp_simplex(glpk_lp, &glpk_smcp);
    glpk_status = glp_get_status(glpk_lp);
    if (glpk_status != GLP_NOFEAS && glpk_status != GLP_UNBND) {
      glp_iocp glpk_iocp;
      glp_init_iocp(&glpk_iocp);
      /* Disable GLPK output. */
      glpk_iocp.msg_lev = GLP_MSG_OFF;
      glp_intopt(glpk_lp, &glpk_iocp);
      glpk_status = glp_mip_status(glpk_lp);
    }
    if (glpk_status == GLP_OPT)
      mpq_set_d(reference_value, glp_mip_obj_val(glpk_lp));
  }
  /* If no_optimization is enabled, the second case is not possibile. */
  if (!((ppl_status == PPL_MIP_PROBLEM_STATUS_UNFEASIBLE
         && glpk_status == GLP_NOFEAS)
        || (ppl_status == PPL_MIP_PROBLEM_STATUS_UNBOUNDED
            && glpk_status == GLP_UNBND)
        || (ppl_status == PPL_MIP_PROBLEM_STATUS_OPTIMIZED
            && (glpk_status == GLP_OPT
                /* If no_optimization is enabled, check if the problem is
                   unbounded for GLPK.  */
                || (no_optimization && (glpk_status == GLP_UNBND
                                        || glpk_status == GLP_UNDEF))))))  {

    if (ppl_status == PPL_MIP_PROBLEM_STATUS_UNFEASIBLE)
      ppl_status_string = "unfeasible";
    else if (ppl_status == PPL_MIP_PROBLEM_STATUS_UNBOUNDED)
      ppl_status_string = "unbounded";
    else if (ppl_status == PPL_MIP_PROBLEM_STATUS_OPTIMIZED)
      ppl_status_string = "optimizable";
    else
      ppl_status_string = "<?>";

    switch (glpk_status) {
    case GLP_NOFEAS:
      glpk_status_string = "unfeasible";
      break;
    case GLP_UNBND:
      glpk_status_string = "unbounded";
      break;
    case GLP_OPT:
      glpk_status_string = "optimizable";
      break;
    case GLP_UNDEF:
      glpk_status_string = "undefined";
      break;
    default:
      glpk_status_string = "<?>";
      break;
    }

    error("check failed: for GLPK the problem is %s, not %s",
          glpk_status_string, ppl_status_string);

    check_results_failed = 1;
  }
  else if (!no_optimization
           && ppl_status == PPL_MIP_PROBLEM_STATUS_OPTIMIZED) {

    mpq_sub(difference, args->result_value, reference_value);
    mpq_abs(difference, difference);
    mpq_set_d(tolerance, check_threshold);
    /* Only a MIP reference is GLPK's rounded double; an LP reference is
       certified exactly, so scaling would only weaken that comparison. */
    if (check_relative_tolerance && !treat_as_lp) {
      mpq_t scaled_tolerance;
      mpq_init(scaled_tolerance);
      mpq_abs(scaled_tolerance, reference_value);
      mpq_mul(scaled_tolerance, scaled_tolerance, tolerance);
      mpq_add(tolerance, tolerance, scaled_tolerance);
      mpq_clear(scaled_tolerance);
    }
    if (mpq_cmp(difference, tolerance) > 0) {
      /* Both optima can round to the same double: also report the exact
         difference that exceeded the tolerance. */
      error("check failed: for GLPK the problem's optimum is %.20g,"
            " not %.20g (difference %.6g exceeds tolerance %.6g)",
            mpq_get_d(reference_value), mpq_get_d(args->result_value),
            mpq_get_d(difference), mpq_get_d(tolerance));
      check_results_failed = 1;
    }
  }
 done:
  mpq_clears(reference_value, difference, tolerance, NULL);

}


/*! @satisfies PPL-SPEC-001705 */
static const char**
copy_variable_names(int dimension) {
  char** names;
  int i;
  const char* name;
  size_t size;

  names = (char**) malloc(dimension * sizeof(char*));
  for (i = 0; i < dimension; ++i) {
    name = glp_get_col_name(glpk_lp, i+1);
    if (name == NULL)
      names[i] = NULL;
    else {
      size = 1 + strlen(name);
      names[i] = (char*) malloc(size);
      strncpy(names[i], name, size);
    }
  }
  return (const char**) names;
}

/*! @satisfies PPL-SPEC-001705 */
static const char*
variable_output_function(ppl_dimension_type var) {
  return variable_names[var];
}

/*! @satisfies PPL-SPEC-001705 */
static void
add_constraints(ppl_Linear_Expression_t ppl_le,
                int type, mpq_t rational_lb, mpq_t rational_ub, mpz_t den_lcm,
                ppl_Constraint_System_t ppl_cs) {
  ppl_Constraint_t ppl_c;
  ppl_Linear_Expression_t ppl_le2;
  switch (type) {
  case GLP_FR:
    break;

  case GLP_LO:
    mpz_mul(tmp_z, den_lcm, mpq_numref(rational_lb));
    mpz_divexact(tmp_z, tmp_z, mpq_denref(rational_lb));
    mpz_neg(tmp_z, tmp_z);
    ppl_assign_Coefficient_from_mpz_t(ppl_coeff, tmp_z);
    ppl_Linear_Expression_add_to_inhomogeneous(ppl_le, ppl_coeff);
    ppl_new_Constraint(&ppl_c, ppl_le, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
    if (verbosity >= 4) {
      ppl_io_fprint_Constraint(output_file, ppl_c);
      fprintf(output_file, "\n");
    }
    ppl_Constraint_System_insert_Constraint(ppl_cs, ppl_c);
    ppl_delete_Constraint(ppl_c);
    break;

  case GLP_UP:
    mpz_mul(tmp_z, den_lcm, mpq_numref(rational_ub));
    mpz_divexact(tmp_z, tmp_z, mpq_denref(rational_ub));
    mpz_neg(tmp_z, tmp_z);
    ppl_assign_Coefficient_from_mpz_t(ppl_coeff, tmp_z);
    ppl_Linear_Expression_add_to_inhomogeneous(ppl_le, ppl_coeff);
    ppl_new_Constraint(&ppl_c, ppl_le,
                       PPL_CONSTRAINT_TYPE_LESS_OR_EQUAL);
    if (verbosity >= 4) {
      ppl_io_fprint_Constraint(output_file, ppl_c);
      fprintf(output_file, "\n");
    }
    ppl_Constraint_System_insert_Constraint(ppl_cs, ppl_c);
    ppl_delete_Constraint(ppl_c);
    break;

  case GLP_DB:
    ppl_new_Linear_Expression_from_Linear_Expression(&ppl_le2, ppl_le);

    mpz_mul(tmp_z, den_lcm, mpq_numref(rational_lb));
    mpz_divexact(tmp_z, tmp_z, mpq_denref(rational_lb));
    mpz_neg(tmp_z, tmp_z);
    ppl_assign_Coefficient_from_mpz_t(ppl_coeff, tmp_z);
    ppl_Linear_Expression_add_to_inhomogeneous(ppl_le, ppl_coeff);
    ppl_new_Constraint(&ppl_c, ppl_le, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
    if (verbosity >= 4) {
      ppl_io_fprint_Constraint(output_file, ppl_c);
      fprintf(output_file, "\n");
    }
    ppl_Constraint_System_insert_Constraint(ppl_cs, ppl_c);
    ppl_delete_Constraint(ppl_c);

    mpz_mul(tmp_z, den_lcm, mpq_numref(rational_ub));
    mpz_divexact(tmp_z, tmp_z, mpq_denref(rational_ub));
    mpz_neg(tmp_z, tmp_z);
    ppl_assign_Coefficient_from_mpz_t(ppl_coeff, tmp_z);
    ppl_Linear_Expression_add_to_inhomogeneous(ppl_le2, ppl_coeff);
    ppl_new_Constraint(&ppl_c, ppl_le2, PPL_CONSTRAINT_TYPE_LESS_OR_EQUAL);
    ppl_delete_Linear_Expression(ppl_le2);
    if (verbosity >= 4) {
      ppl_io_fprint_Constraint(output_file, ppl_c);
      fprintf(output_file, "\n");
    }
    ppl_Constraint_System_insert_Constraint(ppl_cs, ppl_c);
    ppl_delete_Constraint(ppl_c);
    break;

  case GLP_FX:
    mpz_mul(tmp_z, den_lcm, mpq_numref(rational_lb));
    mpz_divexact(tmp_z, tmp_z, mpq_denref(rational_lb));
    mpz_neg(tmp_z, tmp_z);
    ppl_assign_Coefficient_from_mpz_t(ppl_coeff, tmp_z);
    ppl_Linear_Expression_add_to_inhomogeneous(ppl_le, ppl_coeff);
    ppl_new_Constraint(&ppl_c, ppl_le,
                       PPL_CONSTRAINT_TYPE_EQUAL);
    if (verbosity >= 4) {
      ppl_io_fprint_Constraint(output_file, ppl_c);
      fprintf(output_file, "\n");
    }
    ppl_Constraint_System_insert_Constraint(ppl_cs, ppl_c);
    ppl_delete_Constraint(ppl_c);
    break;

  default:
    fatal("internal error");
    break;
  }
}

/*! @satisfies PPL-SPEC-001705 */
static void
print_problem_status(const args_t* args, const char* status) {
  if (verbosity >= 1) {
#ifdef PPL_LPSOL_MULTI_THREADED
    fprintf(args->output_file, "%s problem %s.\n",
            status, args->input_file_name);
#else /* !defined(PPL_LPSOL_MULTI_THREADED) */
    fprintf(args->output_file, "%s problem.\n", status);
#endif /* !defined(PPL_LPSOL_MULTI_THREADED) */
  }
}

/*! @satisfies PPL-SPEC-001705 */
static int
solve_with_generators(args_t* args,
                      ppl_Coefficient_t optimum_n,
                      ppl_Coefficient_t optimum_d,
                      ppl_Generator_t point) {
  ppl_Polyhedron_t ppl_ph;
  int optimum_found = 0;
  int empty;
  int unbounded;
  int included;

  /* Create the polyhedron (recycling the data structures of ppl_cs). */
  ppl_new_C_Polyhedron_recycle_Constraint_System(&ppl_ph, args->ppl_cs);

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS

  if (print_timings) {
    fprintf(stderr, "Time to create a PPL polyhedron for %s: ",
            args->input_file_name);
    print_clock(stderr, &args->saved_ru_utime);
    fprintf(stderr, " s\n");
    start_clock(&args->saved_ru_utime);
  }

#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

  empty = ppl_Polyhedron_is_empty(ppl_ph);

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS

  if (print_timings) {
    fprintf(stderr, "Time to check for emptiness for %s: ",
            args->input_file_name);
    print_clock(stderr, &args->saved_ru_utime);
    fprintf(stderr, " s\n");
    start_clock(&args->saved_ru_utime);
  }

#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

  if (empty) {
    print_problem_status(args, "Unfeasible");
    record_result(args, PPL_MIP_PROBLEM_STATUS_UNFEASIBLE, NULL);
    goto exit;
  }

  if (!empty && no_optimization) {
    print_problem_status(args, "Feasible");
    /* Satisfiability checking also accepts an unbounded reference LP. */
    record_result(args, PPL_MIP_PROBLEM_STATUS_OPTIMIZED, NULL);
    goto exit;
  }

  /* Check whether the problem is unbounded. */
  unbounded = maximize
    ? !ppl_Polyhedron_bounds_from_above(ppl_ph, args->ppl_objective_le)
    : !ppl_Polyhedron_bounds_from_below(ppl_ph, args->ppl_objective_le);

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS

  if (print_timings) {
    fprintf(stderr, "Time to check for unboundedness for %s: ",
            args->input_file_name);
    print_clock(stderr, &args->saved_ru_utime);
    fprintf(stderr, " s\n");
    start_clock(&args->saved_ru_utime);
  }

#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

  if (unbounded) {
    print_problem_status(args, "Unbounded");
    record_result(args, PPL_MIP_PROBLEM_STATUS_UNBOUNDED, NULL);
    goto exit;
  }

  optimum_found = maximize
    ? ppl_Polyhedron_maximize_with_point(ppl_ph, args->ppl_objective_le,
                                         optimum_n, optimum_d, &included,
                                         point)
    : ppl_Polyhedron_minimize_with_point(ppl_ph, args->ppl_objective_le,
                                         optimum_n, optimum_d, &included,
                                         point);

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS

  if (print_timings) {
    fprintf(stderr, "Time to find the optimum for %s: ",
            args->input_file_name);
    print_clock(stderr, &args->saved_ru_utime);
    fprintf(stderr, " s\n");
    start_clock(&args->saved_ru_utime);
  }

#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

  if (!optimum_found)
    fatal("internal error");

  if (!included)
    fatal("internal error");

 exit:
  ppl_delete_Polyhedron(ppl_ph);
  return optimum_found;
}

/*! @satisfies PPL-SPEC-001705 */
static int
solve_with_simplex(args_t* args,
                   ppl_Coefficient_t optimum_n,
                   ppl_Coefficient_t optimum_d,
                   ppl_Generator_t point) {
  ppl_MIP_Problem_t ppl_mip;
  int optimum_found = 0;
  int pricing = 0;
  int status = 0;
  int satisfiable = 0;
  ppl_dimension_type space_dim;
  ppl_const_Constraint_t c;
  ppl_const_Generator_t g;
  ppl_Constraint_System_const_iterator_t i;
  ppl_Constraint_System_const_iterator_t iend;
  int counter;
  int mode = maximize
    ? PPL_OPTIMIZATION_MODE_MAXIMIZATION
    : PPL_OPTIMIZATION_MODE_MINIMIZATION;

  ppl_Constraint_System_space_dimension(args->ppl_cs, &space_dim);
  ppl_new_MIP_Problem_from_space_dimension(&ppl_mip, space_dim);
  switch (pricing_method) {
  case 0:
    pricing = PPL_MIP_PROBLEM_CONTROL_PARAMETER_PRICING_STEEPEST_EDGE_FLOAT;
    break;
  case 1:
    pricing = PPL_MIP_PROBLEM_CONTROL_PARAMETER_PRICING_STEEPEST_EDGE_EXACT;
    break;
  case 2:
    pricing = PPL_MIP_PROBLEM_CONTROL_PARAMETER_PRICING_TEXTBOOK;
    break;
  default:
    fatal("ppl_lpsol internal error");
  }
  ppl_MIP_Problem_set_control_parameter(ppl_mip, pricing);
  ppl_MIP_Problem_set_objective_function(ppl_mip, args->ppl_objective_le);
  ppl_MIP_Problem_set_optimization_mode(ppl_mip, mode);
  if (!no_mip) {
    ppl_MIP_Problem_add_to_integer_space_dimensions
      (ppl_mip, args->integer_variables, args->num_integer_variables);
  }
  if (incremental) {
    /* Add the constraints of `cs' one at a time. */
    ppl_new_Constraint_System_const_iterator(&i);
    ppl_new_Constraint_System_const_iterator(&iend);
    ppl_Constraint_System_begin(args->ppl_cs, i);
    ppl_Constraint_System_end(args->ppl_cs, iend);

    counter = 0;
    while (!ppl_Constraint_System_const_iterator_equal_test(i, iend)) {
      ++counter;
      if (verbosity >= 4)
        fprintf(output_file, "\nSolving constraint %d\n", counter);
      ppl_Constraint_System_const_iterator_dereference(i, &c);
      ppl_MIP_Problem_add_constraint(ppl_mip, c);

      if (no_optimization) {
        satisfiable = ppl_MIP_Problem_is_satisfiable(ppl_mip);
        if (!satisfiable)
          break;
      }
      else
        status = ppl_MIP_Problem_solve(ppl_mip);
      ppl_Constraint_System_const_iterator_increment(i);
    }
    ppl_delete_Constraint_System_const_iterator(i);
    ppl_delete_Constraint_System_const_iterator(iend);
  }

  else {
    ppl_MIP_Problem_add_constraints(ppl_mip, args->ppl_cs);
    if (no_optimization)
      satisfiable = ppl_MIP_Problem_is_satisfiable(ppl_mip);
    else
      status = ppl_MIP_Problem_solve(ppl_mip);
  }

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS

  if (print_timings) {
    fprintf(stderr, "Time to solve the problem %s: ", args->input_file_name);
    print_clock(stderr, &args->saved_ru_utime);
    fprintf(stderr, " s\n");
    start_clock(&args->saved_ru_utime);
  }

#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

  if ((no_optimization && !satisfiable)
      || (!no_optimization && status == PPL_MIP_PROBLEM_STATUS_UNFEASIBLE)) {
    print_problem_status(args, "Unfeasible");
    record_result(args, PPL_MIP_PROBLEM_STATUS_UNFEASIBLE, NULL);
    goto exit;
  }
  else if (no_optimization && satisfiable) {
    print_problem_status(args, "Feasible");
    /* Satisfiability checking also accepts an unbounded reference LP. */
    record_result(args, PPL_MIP_PROBLEM_STATUS_OPTIMIZED, NULL);
    goto exit;
  }
  else if (status == PPL_MIP_PROBLEM_STATUS_UNBOUNDED) {
    print_problem_status(args, "Unbounded");
    record_result(args, status, NULL);
    goto exit;
  }
  else if (status == PPL_MIP_PROBLEM_STATUS_OPTIMIZED) {
    ppl_MIP_Problem_optimal_value(ppl_mip, optimum_n, optimum_d);
    ppl_MIP_Problem_optimizing_point(ppl_mip, &g);
    ppl_assign_Generator_from_Generator(point, g);
    optimum_found = 1;
    goto exit;
  }
  else
    fatal("internal error");

 exit:
  ppl_delete_MIP_Problem(ppl_mip);
  return optimum_found;
}

/*! Check mode must solve the same imported problem as ordinary mode.

  @satisfies PPL-SPEC-001705
*/
static void
set_mpq_t_from_double(mpq_t q, double d) {
  mpq_set_d(q, d);
}

#ifndef NDEBUG
/*! @satisfies PPL-SPEC-001705 */
static void
check_solution(ppl_const_Constraint_System_t constraints,
               ppl_const_Generator_t solution, ppl_dimension_type dimension) {
  ppl_Polyhedron_t singleton;
  ppl_Constraint_System_const_iterator_t i, end;
  ppl_const_Constraint_t constraint;
  int relation;

  /* Check each constraint against the single solution point: constructing
     the whole feasible polyhedron can require exponentially many generators. */
  ppl_new_C_Polyhedron_from_space_dimension(&singleton, dimension, 1);
  ppl_Polyhedron_add_generator(singleton, solution);
  ppl_new_Constraint_System_const_iterator(&i);
  ppl_new_Constraint_System_const_iterator(&end);
  ppl_Constraint_System_begin(constraints, i);
  ppl_Constraint_System_end(constraints, end);
  while (!ppl_Constraint_System_const_iterator_equal_test(i, end)) {
    ppl_Constraint_System_const_iterator_dereference(i, &constraint);
    relation = ppl_Polyhedron_relation_with_Constraint(singleton, constraint);
    assert(relation >= 0 && (relation & PPL_POLY_CON_RELATION_IS_INCLUDED) != 0);
    ppl_Constraint_System_const_iterator_increment(i);
  }
  ppl_delete_Constraint_System_const_iterator(i);
  ppl_delete_Constraint_System_const_iterator(end);
  ppl_delete_Polyhedron(singleton);
}
#endif /* !defined(NDEBUG) */

/*! @satisfies PPL-SPEC-001705 Solves the GLPK-imported problem and reports its outcome. */
static void
process_args(void* vp) {
  args_t* args;
#ifndef NDEBUG
  ppl_Constraint_System_t ppl_cs_copy;
#endif
  ppl_Coefficient_t optimum_n;
  ppl_Coefficient_t optimum_d;
  ppl_Generator_t optimum_location;
  int optimum_found;
  mpq_t optimum;
  mpz_t z;
  mpq_t q;
  ppl_Coefficient_t coeff;
  int i;

  args = (args_t*) vp;

  /* Set the TLS variables output_file and variable_names. */
  output_file = args->output_file;
  variable_names = args->variable_names;

  /* Install the (thread specific) variable output function. */
  if (ppl_io_set_variable_output_function(variable_output_function) < 0)
    fatal("cannot install the custom variable output function");

#ifndef NDEBUG
  ppl_new_Constraint_System_from_Constraint_System(&ppl_cs_copy, args->ppl_cs);
#endif

  ppl_new_Coefficient(&optimum_n);
  ppl_new_Coefficient(&optimum_d);
  ppl_new_Generator_zero_dim_point(&optimum_location);

  optimum_found = use_simplex
    ? solve_with_simplex(args, optimum_n, optimum_d, optimum_location)
    : solve_with_generators(args, optimum_n, optimum_d, optimum_location);

  if (optimum_found) {
    mpz_init(z);
    mpq_init(optimum);
    mpq_init(q);
    ppl_new_Coefficient(&coeff);

    ppl_Coefficient_to_mpz_t(optimum_n, z);
    mpq_set_num(optimum, z);
    ppl_Coefficient_to_mpz_t(optimum_d, z);
    mpz_mul(z, z, args->den_lcm);
    mpq_set_den(optimum, z);
#ifdef PPL_LPSOL_MULTI_THREADED
    /* Preserve PPL's solver rounding; match serial numeric formatting. */
    if (verbosity >= 2 && ppl_restore_pre_PPL_rounding() < 0)
      fatal("cannot restore output rounding mode");
#endif
    if (verbosity == 1)
      fprintf(output_file, "Optimized problem.\n");
    if (verbosity >= 2)
      fprintf(output_file, "Optimum value: %.10g\n", mpq_get_d(optimum));
    if (verbosity >= 3) {
      fprintf(output_file, "Optimum location:\n");
      ppl_Generator_divisor(optimum_location, coeff);
      ppl_Coefficient_to_mpz_t(coeff, z);
      for (i = 0; i < args->dimension; ++i) {
        mpz_set(mpq_denref(q), z);
        ppl_Generator_coefficient(optimum_location, i, coeff);
        ppl_Coefficient_to_mpz_t(coeff, mpq_numref(q));
        ppl_io_fprint_variable(output_file, i);
        fprintf(output_file, " = %.10g\n", mpq_get_d(q));
      }
    }
#ifdef PPL_LPSOL_MULTI_THREADED
    if (verbosity >= 2 && ppl_set_rounding_for_PPL() < 0)
      fatal("cannot restore solver rounding mode");
#endif
#ifndef NDEBUG
    check_solution(ppl_cs_copy, optimum_location, args->dimension);
#endif
    record_result(args, PPL_MIP_PROBLEM_STATUS_OPTIMIZED, optimum);

    ppl_delete_Coefficient(coeff);
    mpq_clear(q);
    mpq_clear(optimum);
    mpz_clear(z);
  }

  /* Release resources for local variables. */
  ppl_delete_Coefficient(optimum_d);
  ppl_delete_Coefficient(optimum_n);
  ppl_delete_Generator(optimum_location);
#ifndef NDEBUG
  ppl_delete_Constraint_System(ppl_cs_copy);
#endif /* !defined(NDEBUG) */

  /* Release args_t resources. */
  ppl_delete_Constraint_System(args->ppl_cs);
  ppl_delete_Linear_Expression(args->ppl_objective_le);
  assert(args->variable_names == variable_names);
  for (i = 0; i < args->dimension; ++i)
    free((void*) variable_names[i]);
  free(variable_names);
  free(args->integer_variables);
  mpz_clear(args->den_lcm);
  assert(args->output_file == output_file);
  output_file = NULL;
}

/*! @satisfies PPL-SPEC-001705 */
static void
finish_args(args_t* args) {
  output_file = args->output_file;
  if (check_results) {
    check_result(args);
    glp_delete_prob(args->reference);
    mpq_clear(args->result_value);
  }
  if (fclose(output_file) != 0)
    fatal("cannot close output file: %s", strerror(errno));
  output_file = NULL;
  free(args);
}

/*! @satisfies PPL-SPEC-001705 */
static void error_handler(enum ppl_enum_error_code code,
                          const char* description);

#ifdef PPL_LPSOL_MULTI_THREADED
static void*
thread_process_args(void* vp) {
  args_t* args = (args_t*) vp;
  output_file = args->output_file;
  if (ppl_thread_initialize() < 0)
    fatal("cannot initialize worker thread");
  if (ppl_set_error_handler(error_handler) < 0)
    fatal("cannot install worker error handler");
  process_args(vp);
  if (ppl_thread_finalize() < 0)
    fatal("cannot finalize worker thread");
  return NULL;
}
#endif /* defined(PPL_LPSOL_MULTI_THREADED) */

static void
error_handler(enum ppl_enum_error_code code,
              const char* description) {
  if (output_argument && output_file != NULL)
    fprintf(output_file, "PPL error code %d: %s\n", code, description);
  fatal("PPL error code %d: %s", code, description);
}

#if !(defined(PPL_GLPK_HAS_GLP_TERM_OUT) && defined(GLP_OFF))

#if defined(PPL_GLPK_HAS_GLP_TERM_HOOK) \
  || defined(PPL_GLPK_HAS_GLP_LIB_PRINT_HOOK)

static int
glpk_message_interceptor(void* info, const char* msg) {
  (void) info;
  (void) msg;
  return 1;
}

#elif defined(PPL_GLPK_HAS_LIB_SET_PRINT_HOOK)

static int
glpk_message_interceptor(void* info, char* msg) {
  (void) info;
  (void) msg;
  return 1;
}

#endif /* !(defined(PPL_GLPK_HAS_GLP_TERM_HOOK)
            || defined(PPL_GLPK_HAS_GLP_LIB_PRINT_HOOK))
          && defined(PPL_GLPK_HAS_LIB_SET_PRINT_HOOK) */

#endif /* !(defined(PPL_GLPK_HAS_GLP_TERM_OUT) && defined(GLP_OFF)) */

/*! @satisfies PPL-SPEC-001705 */
static void
silence_glpk_terminal_output(void) {
#if defined(PPL_GLPK_HAS_GLP_TERM_OUT) && defined(GLP_OFF)
  glp_term_out(GLP_OFF);
#elif defined(PPL_GLPK_HAS_GLP_TERM_HOOK)
  glp_term_hook(glpk_message_interceptor, 0);
#elif defined(PPL_GLPK_HAS_GLP_LIB_PRINT_HOOK)
  extern void _glp_lib_print_hook(int (*func)(void *info, const char *buf),
                                void *info);
  _glp_lib_print_hook(glpk_message_interceptor, 0);
#elif defined(PPL_GLPK_HAS_LIB_SET_PRINT_HOOK)
  lib_set_print_hook(0, glpk_message_interceptor);
#endif
}


/*! @satisfies PPL-SPEC-001705 */
static void
set_output_file(const char* file_name) {
#ifdef PPL_LPSOL_MULTI_THREADED
  output_file = ppl_lpsol_open_output_file(output_argument, file_name);
  if (output_file == NULL)
    fatal("cannot open output file for `%s' in `%s': %s",
          file_name, output_argument, strerror(errno));
#else /* !defined(PPL_LPSOL_MULTI_THREADED) */
  /* In single threaded mode, output name does not depend on input name. */
  (void) file_name;
  if (output_argument) {
    output_file = fopen(output_argument, "a");
    if (output_file == NULL)
      fatal("cannot open output file `%s'", output_argument);
  }
  else
    output_file = stdout;
#endif /* !defined(PPL_LPSOL_MULTI_THREADED) */
}

/*! @satisfies PPL-SPEC-001705 Imports MPS rows, bounds, objective and integrality. */
static args_t*
prepare_args(const char* file_name) {
  ppl_Constraint_System_t ppl_cs;
  ppl_Linear_Expression_t ppl_le;
  int dimension, row, num_rows, column, nz, i, j, type;
  const char** variable_names;
  int* coefficient_index;
  double lb, ub;
  double* coefficient_value;
  mpq_t rational_lb, rational_ub;
  mpq_t* rational_coefficient;
  mpq_t* objective;
  ppl_Linear_Expression_t ppl_objective_le;
  mpz_t den_lcm;
  glp_mpscp glpk_mpscp;
  int num_integer_variables;
  ppl_dimension_type* integer_variables;
#ifdef PPL_LPSOL_SUPPORTS_TIMINGS
  struct timeval saved_ru_utime = { 0, 0 };
#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */
  args_t* args;

  set_output_file(file_name);

  glp_init_mpscp(&glpk_mpscp);

  if (verbosity == 0) {
    /* Suppress reader messages in assertions-enabled builds too. */
    silence_glpk_terminal_output();
  }

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS
  if (print_timings)
    start_clock(&saved_ru_utime);
#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

  if (glp_read_mps(glpk_lp, GLP_MPS_FILE, &glpk_mpscp, file_name) != 0)
    fatal("cannot read MPS file `%s'", file_name);

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS
  if (print_timings) {
    fprintf(stderr, "Time to read the input file %s: ", file_name);
    print_clock(stderr, &saved_ru_utime);
    fprintf(stderr, " s\n");
    start_clock(&saved_ru_utime);
  }
#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

  num_integer_variables = glp_get_num_int(glpk_lp);

  if (num_integer_variables > 0 && !no_mip && !use_simplex)
    fatal("the enumeration solving method can not handle MIP problems");

  dimension = glp_get_num_cols(glpk_lp);
  variable_names = copy_variable_names(dimension);

  /* Read variables constrained to be integer. */
  integer_variables = 0;
  if (num_integer_variables > 0 && !no_mip && use_simplex) {
    if (verbosity >= 4)
      fprintf(output_file, "Integer variables:\n");
    integer_variables = (ppl_dimension_type*)
      malloc((num_integer_variables + 1)*sizeof(ppl_dimension_type));
    for (i = 0, j = 0; i < dimension; ++i) {
      int col_kind = glp_get_col_kind(glpk_lp, i+1);
      if (col_kind == GLP_IV || col_kind == GLP_BV) {
        integer_variables[j] = i;
        if (verbosity >= 4) {
          ppl_io_fprint_variable(output_file, i);
          fprintf(output_file, " ");
        }
        ++j;
      }
    }
  }
  coefficient_index = (int*) malloc((dimension+1)*sizeof(int));
  coefficient_value = (double*) malloc((dimension+1)*sizeof(double));
  rational_coefficient = (mpq_t*) malloc((dimension+1)*sizeof(mpq_t));

  ppl_new_Constraint_System(&ppl_cs);

  mpq_init(rational_lb);
  mpq_init(rational_ub);
  for (i = 1; i <= dimension; ++i)
    mpq_init(rational_coefficient[i]);

  mpz_init(den_lcm);

  if (verbosity >= 4)
    fprintf(output_file, "\nConstraints:\n");

  /* Set up the row (ordinary) constraints. */
  num_rows = glp_get_num_rows(glpk_lp);
  for (row = 1; row <= num_rows; ++row) {
    /* Initialize the least common multiple computation. */
    mpz_set_si(den_lcm, 1);
    /* Set `nz' to the number of non-zero coefficients. */
    nz = glp_get_mat_row(glpk_lp, row, coefficient_index, coefficient_value);
    for (i = 1; i <= nz; ++i) {
      set_mpq_t_from_double(rational_coefficient[i], coefficient_value[i]);
      /* Update den_lcm. */
      mpz_lcm(den_lcm, den_lcm, mpq_denref(rational_coefficient[i]));
    }

    lb = glp_get_row_lb(glpk_lp, row);
    ub = glp_get_row_ub(glpk_lp, row);

    set_mpq_t_from_double(rational_lb, lb);
    set_mpq_t_from_double(rational_ub, ub);

    mpz_lcm(den_lcm, den_lcm, mpq_denref(rational_lb));
    mpz_lcm(den_lcm, den_lcm, mpq_denref(rational_ub));

    ppl_new_Linear_Expression_with_dimension(&ppl_le, dimension);

    for (i = 1; i <= nz; ++i) {
      mpz_mul(tmp_z, den_lcm, mpq_numref(rational_coefficient[i]));
      mpz_divexact(tmp_z, tmp_z, mpq_denref(rational_coefficient[i]));
      ppl_assign_Coefficient_from_mpz_t(ppl_coeff, tmp_z);
      ppl_Linear_Expression_add_to_coefficient(ppl_le, coefficient_index[i]-1,
                                               ppl_coeff);
    }

    type = glp_get_row_type(glpk_lp, row);
    add_constraints(ppl_le, type, rational_lb, rational_ub, den_lcm, ppl_cs);

    ppl_delete_Linear_Expression(ppl_le);
  }

  free(coefficient_value);
  for (i = 1; i <= dimension; ++i)
    mpq_clear(rational_coefficient[i]);
  free(rational_coefficient);
  free(coefficient_index);

  /* Apply variable bounds before solving so they can simplify the complete
     problem without a separate polyhedral minimization of the rows. */

  /* Set up the columns constraints, i.e., variable bounds. */
  for (column = 1; column <= dimension; ++column) {

    lb = glp_get_col_lb(glpk_lp, column);
    ub = glp_get_col_ub(glpk_lp, column);

    set_mpq_t_from_double(rational_lb, lb);
    set_mpq_t_from_double(rational_ub, ub);

    /* Initialize the least common multiple computation. */
    mpz_set_si(den_lcm, 1);
    mpz_lcm(den_lcm, den_lcm, mpq_denref(rational_lb));
    mpz_lcm(den_lcm, den_lcm, mpq_denref(rational_ub));

    ppl_new_Linear_Expression_with_dimension(&ppl_le, dimension);
    ppl_assign_Coefficient_from_mpz_t(ppl_coeff, den_lcm);
    ppl_Linear_Expression_add_to_coefficient(ppl_le, column-1, ppl_coeff);

    type = glp_get_col_type(glpk_lp, column);
    add_constraints(ppl_le, type, rational_lb, rational_ub, den_lcm, ppl_cs);

    ppl_delete_Linear_Expression(ppl_le);
  }

  mpq_clear(rational_ub);
  mpq_clear(rational_lb);

  /* Deal with the objective function. */
  objective = (mpq_t*) malloc((dimension+1)*sizeof(mpq_t));

  mpq_init(objective[0]);
  set_mpq_t_from_double(objective[0], glp_get_obj_coef(glpk_lp, 0));
  /* Include the constant term when clearing objective denominators. */
  mpz_set(den_lcm, mpq_denref(objective[0]));
  for (i = 1; i <= dimension; ++i) {
    mpq_init(objective[i]);
    set_mpq_t_from_double(objective[i], glp_get_obj_coef(glpk_lp, i));
    /* Update den_lcm. */
    mpz_lcm(den_lcm, den_lcm, mpq_denref(objective[i]));
  }

  /* Set the ppl_objective_le to be the objective function. */
  ppl_new_Linear_Expression_with_dimension(&ppl_objective_le, dimension);
  /* Set value for objective function's inhomogeneous term. */
  mpz_mul(tmp_z, den_lcm, mpq_numref(objective[0]));
  mpz_divexact(tmp_z, tmp_z, mpq_denref(objective[0]));
  ppl_assign_Coefficient_from_mpz_t(ppl_coeff, tmp_z);
  ppl_Linear_Expression_add_to_inhomogeneous(ppl_objective_le, ppl_coeff);
  /* Set values for objective function's variable coefficients. */
  for (i = 1; i <= dimension; ++i) {
    mpz_mul(tmp_z, den_lcm, mpq_numref(objective[i]));
    mpz_divexact(tmp_z, tmp_z, mpq_denref(objective[i]));
    ppl_assign_Coefficient_from_mpz_t(ppl_coeff, tmp_z);
    ppl_Linear_Expression_add_to_coefficient(ppl_objective_le, i-1, ppl_coeff);
  }

  if (verbosity >= 4) {
    fprintf(output_file, "Objective function:\n");
    if (mpz_cmp_si(den_lcm, 1) != 0)
      fprintf(output_file, "(");
    ppl_io_fprint_Linear_Expression(output_file, ppl_objective_le);
  }

  for (i = 0; i <= dimension; ++i)
    mpq_clear(objective[i]);
  free(objective);

  if (verbosity >= 4) {
    if (mpz_cmp_si(den_lcm, 1) != 0) {
      fprintf(output_file, ")/");
      mpz_out_str(output_file, 10, den_lcm);
    }
    fprintf(output_file, "\n%s\n",
            (maximize ? "Maximizing." : "Minimizing."));
  }

  /* Allocate a new args_t struct */
  args = (args_t*) malloc(sizeof(args_t));
  /* Pack thread arguments */
  args->input_file_name = file_name;
  args->output_file = output_file;
  args->ppl_cs = ppl_cs;
  args->ppl_objective_le = ppl_objective_le;
  args->dimension = dimension;
  args->variable_names = variable_names;
  args->num_integer_variables = num_integer_variables;
  args->integer_variables = integer_variables;
  mpz_init_set(args->den_lcm, den_lcm);
  args->reference = NULL;
  args->result_status = 0;
  if (check_results) {
    args->reference = glpk_lp;
    mpq_init(args->result_value);
  }
  else
    glp_delete_prob(glpk_lp);
#ifdef PPL_LPSOL_SUPPORTS_TIMINGS
  args->saved_ru_utime = saved_ru_utime;
#endif /* defined(PPL_LPSOL_SUPPORTS_TIMINGS) */

  mpz_clear(den_lcm);

  return args;
}

int
main(int argc, char* argv[]) {
  args_t* args;
  const char* file_name;
#ifdef PPL_LPSOL_MULTI_THREADED
  args_t* pending[MAX_THREADS];
  int i, num_threads;
  int thread_error;
  struct timeval master_thread_time;
#endif

  program_name = argv[0];
  if (ppl_initialize() < 0)
    fatal("cannot initialize the Parma Polyhedra Library");

  /* The PPL solver does not use floating point numbers, except
     perhaps for the steepest edge heuristics.  In contrast, GLPK does
     use them, so it is best to restore the rounding mode as it was
     prior to the PPL initialization.  */
  if (ppl_restore_pre_PPL_rounding() < 0)
    fatal("cannot restore the rounding mode");

  if (ppl_set_error_handler(error_handler) < 0)
    fatal("cannot install the custom error handler");

  if (strcmp(ppl_source_version, get_ppl_version()) != 0)
    fatal("was compiled with PPL version %s, but linked with version %s",
          ppl_source_version, get_ppl_version());

#if defined(NDEBUG)
  silence_glpk_terminal_output();
#endif

  /* Process command line options. */
  process_options(argc, argv);

#if defined(PPL_LPSOL_MULTI_THREADED) && defined(PPL_LPSOL_SUPPORTS_TIMINGS)
  if (print_timings) {
    start_clock(&master_thread_time);
  }
#endif

  /* Initialize globals. */
  mpz_init(tmp_z);
  ppl_new_Coefficient(&ppl_coeff);

#ifdef PPL_LPSOL_SUPPORTS_LIMIT_ON_CPU_TIME

  if (max_seconds_of_cpu_time > 0)
    set_alarm_on_cpu_time(max_seconds_of_cpu_time, my_timeout);

#endif /* defined (PPL_LPSOL_SUPPORTS_LIMIT_ON_CPU_TIME) */

  if (max_bytes_of_virtual_memory > 0)
    limit_virtual_memory(max_bytes_of_virtual_memory);

#ifndef PPL_LPSOL_MULTI_THREADED

  /* Initialize glpk_lp (only once). */
  glpk_lp = glp_create_prob();
  assert(optind + 1 == argc);
  if (check_results)
    check_results_failed = 0;
  file_name = argv[optind];
  args = prepare_args(file_name);
  process_args(args);
  finish_args(args);

#else /* defined(PPL_LPSOL_MULTI_THEADED) */

  /* Span all threads (MAX_THREADS at most). */
  num_threads = 0;
  while (optind < argc && num_threads < MAX_THREADS) {
    /* Initialize glpk_lp (once per thread). */
    glpk_lp = glp_create_prob();
    file_name = argv[optind++];
    args = prepare_args(file_name);
    pending[num_threads] = args;
    output_file = NULL;
    thread_error = pthread_create(&threads[num_threads], NULL,
                                  thread_process_args, args);
    if (thread_error != 0)
      fatal("cannot create worker thread: %s", strerror(thread_error));
    ++num_threads;
  }

  /* Join all threads. */
  for (i = 0; i < num_threads; ++i) {
    thread_error = pthread_join(threads[i], NULL);
    if (thread_error != 0)
      fatal("cannot join worker thread: %s", strerror(thread_error));
  }
  for (i = 0; i < num_threads; ++i)
    finish_args(pending[i]);

#ifdef PPL_LPSOL_SUPPORTS_TIMINGS
  if (print_timings) {
    fprintf(stderr, "Master thread life time: ");
    print_clock(stderr, &master_thread_time);
    fprintf(stderr, " s\n");
  }
#endif

#endif /* defined(PPL_LPSOL_MULTI_THEADED) */

  /* Finalize globals. */
  ppl_delete_Coefficient(ppl_coeff);
  mpz_clear(tmp_z);

  /* Close output file, if any. */
  if (output_file) {
    fclose(output_file);
    output_file = NULL;
  }

#ifdef PPL_LPSOL_SUPPORTS_CHECK_OPTION
  my_exit((check_results && check_results_failed) ? 1 : 0);
#endif

  /* This is just to avoid a compiler warning. */
  return 0;
}
