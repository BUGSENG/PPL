/* This is the header file of the C interface of the Parma Polyhedra Library.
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

/*! @file
    @satisfies PPL-SPEC-001514
*/

#ifndef PPL_ppl_c_h
#define PPL_ppl_c_h 1

/*!
  \defgroup PPL_C_interface C Language Interface

  The Parma Polyhedra Library comes equipped with an interface
  for the C language.
*/

/*! \mainpage

All the declarations needed for using the PPL's C interface
(preprocessor symbols, data types, variables and
functions) are collected in the header file <CODE>ppl_c.h</CODE>.
Include this header, either directly or via another header, with the directive
\code
#include <ppl_c.h>
\endcode
Building the PPL requires C++20 and C18 compilers. C18 is also called C17
by compiler toolchains. The public C header retains compatibility provisions
for older C clients and can also be included from C++. Legacy C client-header
checks are separate from the C18 project build.

If this directive does not work, then your compiler is unable to find
the file <CODE>ppl_c.h</CODE>. So check that the library is installed
(if it is not installed, you may want to <CODE>make install</CODE>,
perhaps with root privileges) in the right place
(if not you may want to reconfigure the library using the appropriate
pathname for the \c \--prefix option); and that your compiler
knows where it is installed (if not you should add the path to the
directory where <CODE>ppl_c.h</CODE> is located to the compiler's
include file search path; this is usually done with the
<CODE>-I</CODE> option).

The name space of the PPL's C interface is <CODE>PPL_*</CODE> for
preprocessor symbols, enumeration values and variables; and
<CODE>ppl_*</CODE> for data types and function names. The interface
systematically uses <EM>opaque data types</EM> (generic pointers that
completely hide the internal representations from the client code) and
provides all required access functions. By using just the interface,
the client code can exploit all the functionalities of the library yet
avoid directly manipulating the library's data structures.  The advantages
are that (1) applications do not depend on the internals of the library
(these may change from release to release), and (2) the interface
invariants can be thoroughly checked (by the access functions).

\note
All functions taking as input argument an opaque pointer datatype assume
that such an argument is actually <em>referring to a valid PPL object</em>.
For instance, a function with an argument having type
<code>ppl_MIP_Problem_t</code> will expect a valid MIP_Problem object,
previously initialized by calling, e.g., <code>ppl_new_MIP_Problem</code>.
If that is not the case (e.g., if a null pointer is passed in),
the behavior is undefined.  Returned handles can be owned or borrowed;
constness alone does not specify ownership.  See \ref C_Handle_Ownership
for ownership, lifetime and iterator requirements.

The PPL's C interface is initialized by means of the
<CODE>ppl_initialize</CODE> function.  This function must
be called <EM>before using any other interface of the library</EM>.
The application can release the resources allocated by the library by
calling the <CODE>ppl_finalize</CODE> function. After this function
is called <EM>no other interface of the library may be used</EM>
until the interface is re-initialized using <CODE>ppl_initialize</CODE>.

Any application using the PPL should make sure that only the
intended version(s) of the library are ever used.  The version used can be
checked at compile-time thanks to the macros PPL_VERSION_MAJOR,
PPL_VERSION_MINOR, PPL_VERSION_REVISION and PPL_VERSION_BETA, which
give, respectively major, minor, revision and beta numbers of the PPL
version. For example, an application requiring major version 2 or later
can use:
\code
#if PPL_VERSION_MAJOR < 2
# error "PPL major version 2 or later is required"
#endif
\endcode
Compile-time checking, however, is not normally enough, particularly in
an environment where there is dynamic linking.  Run-time checking can
be performed by means of the functions <CODE>ppl_version_major</CODE>,
<CODE>ppl_version_minor</CODE>, <CODE>ppl_version_revision</CODE>, and
<CODE>ppl_version_beta</CODE>. The PPL's C interface also provides
functions <CODE>ppl_version</CODE>, returning character string
containing the full version number, and <CODE>ppl_banner</CODE>,
returning a string that, in addition, provides (pointers to) other
useful information for the library user. Version checks complement the
requirement to use ABI-compatible headers and libraries. A minimum-version
check does not establish compatibility with a later major release.

Use the installed <code>pkg-config</code> module <code>ppl_c</code> to
obtain the compiler and linker flags for a C application. For example:
\code{.sh}
cc -std=c18 $(pkg-config --cflags ppl_c) -c myprogram.c -o myprogram.o
cc myprogram.o $(pkg-config --libs ppl_c) -o myprogram
\endcode
When linking against static PPL libraries, request their private dependencies:
\code{.sh}
cc myprogram.o $(pkg-config --static --libs ppl_c) -o myprogram
\endcode
The \c \--static option supplies dependency flags; selecting static libraries
remains the linker's responsibility. The metadata records the configured
PPL, GMP and C++ runtime dependencies, including their library order.

The installed <code>ppl-config</code> program is an alternative source of
configuration information:
\code{.sh}
ppl-config --interface=C --application --cppflags --cflags --ldflags
\endcode
See the \c \--help output of <code>ppl-config</code> and
<code>README.packaging.md</code> in the source distribution for its output
formats and usage.

For a nonstandard installation prefix, make the installed <code>.pc</code>
files discoverable through <code>PKG_CONFIG_PATH</code>. Shared-library
loading may also require platform-specific runtime search paths; consult
your compiler and operating-system documentation.

For examples on how to use the functions provided by the C interface,
you are referred to the directory <CODE>demos/ppl_lpsol/</CODE> in
the source distribution.  It contains a <EM>Mixed Integer (Linear)
Programming</EM> solver written in C.  In order to use this solver
you will need to install
<A HREF="http://www.gnu.org/software/glpk/">GLPK</A> (the GNU Linear
Programming Kit): this is used to read linear programs in MPS format.
*/ /* \mainpage */


/*! \page C_Generated_Domain_Operations Generated Domain Operations

The concrete domain types and functions in <code>ppl_c.h</code> are selected
when PPL is configured. Use the configuration-dependent reference matching
that installation. A conversion may approximate its source; ownership and
successful execution alone do not imply an exact representation.

The \extref{preamble, core C++ manual} supplies the mathematical definitions
and domain-specific operation preconditions. When Polyhedron is selected,
C and NNC polyhedra share the same opaque handle types. Their constructors
and assignments select the topology; operations still require compatible
topologies. A selected powerset domain represents a disjunctive collection
of base-domain objects in one ambient space.

\section C_Domain_Results Results and output objects

All negative results report errors. A status-returning operation returns zero
on success. Predicates return a positive value for true and zero for false.
Relation queries return a combination of relation flags. Check these categories
before interpreting outputs; zero is not always an error or always success.

Unless a function creates a new object through a pointer-to-handle output,
coefficient, generator and domain output handles refer to existing mutable
objects allocated by the caller. Read optimization coefficients, attainment
flags and optional witnesses only on a positive result. An empty set or an
unbounded objective produces zero; native approximation or overflow handling
can also prevent a bound from being obtained. Do not interpret outputs on
zero or a negative result.

Optimization retains the native domain guarantees. In particular,
bounded-difference and octagonal optimization without a witness can return an outward
approximation with coefficient arithmetic that rounds or overflows. Integral
octagonal closure can also round. The attainment flag concerns the actual
extremum, not necessarily its approximate bound. Consult the corresponding
native overload for precision and witness guarantees.

The selected native domain determines representation admissibility and
approximation. In particular, adding a non-equality constraint to a Grid is
an error; refinement can ignore inequalities the Grid cannot represent.
Operations may reorganize representations and invalidate borrowed views even
when their mathematical value is unchanged; see \ref C_Handle_Ownership.

\section C_Domain_Complexity Complexity selectors

Pass <code>PPL_COMPLEXITY_CLASS_POLYNOMIAL</code>,
<code>PPL_COMPLEXITY_CLASS_SIMPLEX</code> or
<code>PPL_COMPLEXITY_CLASS_ANY</code> to complexity-taking operations.
A conversion constructor given another value reports
<code>PPL_ERROR_INVALID_ARGUMENT</code> and leaves its output handle unchanged.
Both forms of <code>drop_some_non_integer_points</code> reject another value
before changing the receiver. Valid selectors retain the corresponding
native operation policies; they do not turn an approximate operation into
an exact one.

*/


/*! \page C_Handle_Ownership Handle Ownership and Lifetimes

\section C_Owned_And_Borrowed_Handles Owned and Borrowed Handles

A handle returned by a <CODE>ppl_new_*</CODE> function denotes a new object
owned by the caller.  The caller must eventually release it exactly once
using the matching <CODE>ppl_delete_*</CODE> function.  Copying a handle
value does not copy its object or create another ownership obligation.
Deleting an object invalidates all handles, iterators and references to
that object and its parts.  Only caller-owned objects may be deleted;
this restriction also applies to deletion functions accepting const handles.

A borrowed handle denotes part of another object, its owner.  The caller
must not delete or modify the borrowed object, including by casting away
constness or passing it to an assignment, recycling or ASCII-load function.
The owner, and every owner above it, must remain alive and valid throughout
use of the handle.  The individual accessor specifies which operations
invalidate the borrow.  No reference counting or lifetime tracking is
performed.  A const handle can also refer to an independently owned object:
constness describes permitted access, not ownership.

Output addresses must be non-null and writable.  Unless explicitly stated
otherwise, a handle output parameter receives a handle value; it does not
receive an assignment to, or delete, any object previously referenced by
that value.  Keep another handle to any previously owned object or delete
it first.  Check the return status before using an output.  An accessor
returning a null handle documents when this occurs; a null handle must
never be passed as an object to another PPL function.

When a function promises to leave an output unchanged on failure, that
promise concerns the output handle value.  It does not extend the lifetime
of an earlier borrowed result across an operation that may invalidate it.

\section C_Borrowed_Domain_Systems Borrowed Domain Systems

Polyhedron constraint and generator getters, and Grid congruence and grid
generator getters, return borrowed systems without copying them.  This
applies to both ordinary and minimized getters.  The domain object owns
the system and must remain alive.  Treat any subsequent operation taking
the domain object as an argument as invalidating the system handle and
its iterators and elements, even when the argument is const: lazy
computation can reorganize the representation.  An enclosing owner, such
as a powerset containing the domain object, must also remain valid.

This rule does not prohibit reading the borrowed system or its elements.
System inspection, creating begin/end iterators, comparing and advancing
those iterators, and reading the elements do not invalidate the borrow.
Complete those operations before calling another operation on the domain
or its enclosing owner.  For example, this fragment requires no system
copy.  It requires the Polyhedron instantiation in a configured C
interface, assumes a valid polyhedron handle <CODE>ph</CODE>, and aborts on
error; <CODE>abort</CODE> is declared in <CODE>&lt;stdlib.h&gt;</CODE>.
\code
#define CHECK(call) do { if ((call) < 0) abort(); } while (0)
ppl_const_Constraint_System_t cs;
ppl_Constraint_System_const_iterator_t i, end;
ppl_const_Constraint_t c;
CHECK(ppl_Polyhedron_get_constraints(ph, &cs));
CHECK(ppl_new_Constraint_System_const_iterator(&i));
CHECK(ppl_new_Constraint_System_const_iterator(&end));
CHECK(ppl_Constraint_System_begin(cs, i));
CHECK(ppl_Constraint_System_end(cs, end));
for (;;) {
  int equal = ppl_Constraint_System_const_iterator_equal_test(i, end);
  CHECK(equal);
  if (equal)
    break;
  CHECK(ppl_Constraint_System_const_iterator_dereference(i, &c));
  // Read c here, without operating on ph.
  CHECK(ppl_Constraint_System_const_iterator_increment(i));
}
CHECK(ppl_delete_Constraint_System_const_iterator(end));
CHECK(ppl_delete_Constraint_System_const_iterator(i));
// Do not delete cs or c: they are borrowed from ph.
#undef CHECK
\endcode

With the Grid instantiation, the corresponding example reads the borrowed
congruence system of a valid grid handle <CODE>gr</CODE>.  It does not
require the Polyhedron instantiation.
\code
#define CHECK(call) do { if ((call) < 0) abort(); } while (0)
ppl_const_Congruence_System_t cs;
ppl_Congruence_System_const_iterator_t i, end;
ppl_const_Congruence_t c;
CHECK(ppl_Grid_get_congruences(gr, &cs));
CHECK(ppl_new_Congruence_System_const_iterator(&i));
CHECK(ppl_new_Congruence_System_const_iterator(&end));
CHECK(ppl_Congruence_System_begin(cs, i));
CHECK(ppl_Congruence_System_end(cs, end));
for (;;) {
  int equal = ppl_Congruence_System_const_iterator_equal_test(i, end);
  CHECK(equal);
  if (equal)
    break;
  CHECK(ppl_Congruence_System_const_iterator_dereference(i, &c));
  // Read c here, without operating on gr.
  CHECK(ppl_Congruence_System_const_iterator_increment(i));
}
CHECK(ppl_delete_Congruence_System_const_iterator(end));
CHECK(ppl_delete_Congruence_System_const_iterator(i));
// Do not delete cs or c: they are borrowed from gr.
#undef CHECK
\endcode

If the system must survive another operation on its owner, make an
independent copy while the borrow is still valid, for example with
<CODE>ppl_new_Constraint_System_from_Constraint_System</CODE>.
The caller then owns that copy.  A copy is optional when the borrowed
lifetime is sufficient.

Domains that compute a system by value instead provide constructors such
as <CODE>ppl_new_Constraint_System_from_Rational_Box</CODE> (which requires
the Rational_Box instantiation in a configured C interface).  Their output
is caller-owned and independent of the source, including after source
modification or deletion.  These constructors leave the output handle
unchanged on failure.  They do not return borrowed handles.

\section C_Computed_Domain_Systems Computed Domain Systems

The constructor name specifies the resulting system and the source domain;
the suffix <CODE>_minimized</CODE> requests its minimized representation.
The mathematical meaning is the same as that of the corresponding C++
accessor:
- Constraint systems constructed from boxes, BD shapes and octagonal
  shapes define the source set.
- Constraint systems constructed from a Grid contain equalities satisfied
  by the grid and have its affine dimension.  They need not define the
  grid exactly: proper congruences cannot be expressed by these equalities.
- Congruence systems constructed from polyhedra, boxes, BD shapes and
  octagonal shapes contain equalities satisfied by the source.  They are
  an overapproximation in general, since inequalities are not retained.

The change in ownership does not change these mathematical operations.
An independently owned result is not necessarily an exact representation
of its source in a different abstract domain.

\section C_System_Iterators System Iterators and Elements

System iterator objects are owned by the caller, but their positions and
the elements obtained by dereferencing them borrow from the system.
Creating or copying an iterator does not copy or extend the lifetime of
the system.  A newly constructed default iterator must be assigned a valid
position, for example by a system's begin/end functions, before comparison,
increment or dereference.  Compare only iterators into the same system;
never increment or dereference the past-the-end iterator.

Destroying, assigning to or modifying a system invalidates its iterators
and borrowed element handles.  If the system itself is borrowed, its
owner's invalidation rules also apply.  Read-only system and element
inspection and ordinary iterator traversal do not invalidate them.
Incrementing, assigning to or deleting an iterator does not destroy the
element to which it previously referred.  An iterator whose position is
invalid may still be deleted or assigned a new valid position; it must
not be compared, advanced or dereferenced while invalid.

\section C_Powerset_Iterators Powerset Iterators and Disjuncts

Powerset iterators are caller-owned objects whose positions borrow from
the powerset.  Initialize them with begin/end or by copying a valid
iterator.  Compare only positions in the same powerset.  Never dereference
or increment end, or decrement begin; decrementing end requires a nonempty
powerset.  Iterators do not extend the powerset's lifetime.

Dereferencing either kind of iterator returns a read-only disjunct owned
by the powerset.  Do not modify or delete that disjunct.  Keep the powerset
and its enclosing owners alive and valid.  Apart from obtaining begin/end
positions and ordinary iterator traversal, any operation on the powerset
or an enclosing owner may invalidate its iterator positions and borrowed
disjuncts, including const operations.  A modifier that returns an iterator
specifies its new valid position.  Invalid iterator objects may still be
deleted or assigned a new valid position.

Inspecting a disjunct is permitted.  Its own borrowed systems obey
\ref C_Borrowed_Domain_Systems, so finish inspecting such a system before
another operation on the disjunct.  For an independent domain object,
use the corresponding domain copy constructor while the disjunct is valid.
Copying, advancing or deleting an iterator does not delete its disjunct.

\section C_MIP_Borrowed_Handles Borrowed MIP Problem Data

The constraint and objective-function accessors borrow from the MIP
problem.  Their results are non-null on success, must not be modified
or deleted, and remain valid while the problem is alive and unmodified.
Read-only inspection of the problem, and solving it, do not invalidate
these input-data views.  Assignment, clearing, ASCII loading and other
modifications to the problem may invalidate them.

Feasible-point and optimizing-point accessors borrow the problem's cached
point.  Besides problem modification or deletion, operations that compute
a solution may invalidate that view: is_satisfiable, solve, feasible_point,
optimizing_point and optimal_value.  Read the point, or copy it with
<CODE>ppl_new_Generator_from_Generator</CODE>, before the next such call.
Ordinary point inspection and objective-function evaluation on the point
are permitted.  A successful point accessor produces a non-null handle;
an unavailable point is reported as an error, leaving the output unchanged.

\section C_PIP_Borrowed_Handles Borrowed PIP Problem Data and Solution Trees

A constraint obtained from a PIP problem is borrowed from that problem.
It is non-null on success and remains valid while the problem is alive
and unmodified.  Read-only inspection and solving do not invalidate these
input constraints; modifications such as adding constraints, assignment,
clearing and ASCII loading may invalidate them.

Solution roots, child nodes, node constraints, parametric expressions and
artificial parameters are borrowed parts of the originating PIP problem's
solution tree.  None may be modified or deleted by the caller.  All depend
on the continued validity of the problem and its solution tree.  Treat
problem modification or deletion, and subsequent solution-computing calls
(is_satisfiable, solve, solution or optimizing_solution), as invalidating
the tree and all handles and iterator positions derived from it.

Read-only tree traversal does not invalidate these handles: node type
queries and conversions, child access, constraint inspection, artificial
parameter iteration and parametric-value access may be freely combined.
In particular, querying another variable's parametric value does not
invalidate previously returned expressions.  Read-only problem metadata
queries such as space_dimension and number_of_constraints are also safe.
Independent copies of constraint systems and linear expressions may be
made using their existing copy constructors while the borrow is valid.
Artificial-parameter iterators follow the same position and lifetime rules
as \ref C_System_Iterators, with the node's sequence as their container.

The solution accessors return a null root when no solution exists.  A
node type conversion returns null when the node is not of the requested
type; child access returns null for an absent branch.  These are successful
results, not error return codes.  Test the returned handle before using it.
*/

/* Expose FILE for GMP and the public stream I/O declarations. */

#include <stdio.h>
#include <gmp.h>
#include <stddef.h>

/*
  Public declarations use full prototypes in standard C and C++ modes.
  PPL_PROTO retains the legacy C fallback.
*/
#if defined(__STDC__)                              \
  || defined(__cplusplus)                          \
  || defined (_AIX)                                \
  || (defined (__mips) && defined (_SYSTYPE_SVR4)) \
  || defined(_WIN32)
# define PPL_PROTO(protos) protos
#else
# define PPL_PROTO(protos) ()
#endif

#ifdef PPL_THREAD_SAFE
/*
  Use TLS syntax accepted in the supported legacy C client modes as well
  as C18 and C++ clients of this header.
*/
#define PPL_C_TLS __thread
#else
#define PPL_C_TLS
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*! \defgroup Init Library Initialization and Finalization
  Functions for initialization/finalization of the library,
  as well as setting/resetting of floating-point rounding mode.
*/
/*@{*/

/*! \brief
  Initializes the Parma Polyhedra Library.
  This function must be called before any other function.

  The thread performing library initialization (typically, the main thread)
  should not explicitly call <code>ppl_thread_initialize()</code>.

  \return
  <CODE>PPL_ERROR_INVALID_ARGUMENT</CODE> if the library
  was already initialized.
  @satisfies PPL-SPEC-001515
*/
int
ppl_initialize PPL_PROTO((void));

/*! \brief
  Finalizes the Parma Polyhedra Library.
  This function must be called after any other function.

  The thread performing library finalization (typically, the main thread)
  should not explicitly call <code>ppl_thread_finalize()</code>.

  \return
  <CODE>PPL_ERROR_INVALID_ARGUMENT</CODE> if the library
  was already finalized.
  @satisfies PPL-SPEC-001515
*/
int
ppl_finalize PPL_PROTO((void));

/*! \brief
  Performs thread specific initialization for the Parma Polyhedra Library.

  This function must be called before any other function whenever
  starting a <em>new</em> thread. The main thread is already
  initialized by the call to <code>ppl_initialize()</code>.

  \return
  <CODE>PPL_ERROR_INVALID_ARGUMENT</CODE> if the thread
  was already initialized.
  @satisfies PPL-SPEC-001515
*/
int
ppl_thread_initialize PPL_PROTO((void));

/*! \brief
  Performs thread specific finalization for the Parma Polyhedra Library.

  This function must be called after any other library function whenever
  terminating a <em>new</em> thread. It should not be called by the main
  thread, since this is finalized by calling <code>ppl_finalize()</code>.

  \return
  <CODE>PPL_ERROR_INVALID_ARGUMENT</CODE> if the thread
  was already finalized.
  @satisfies PPL-SPEC-001515
*/
int
ppl_thread_finalize PPL_PROTO((void));

/*! \brief
  Sets the FPU rounding mode so that the PPL abstractions based on
  floating point numbers work correctly.

  This is performed automatically at initialization-time.  Calling
  this function is needed only if restore_pre_PPL_rounding() has been
  previously called.
  @satisfies PPL-SPEC-001518

  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_set_rounding_for_PPL PPL_PROTO((void));

/*! \brief
  Sets the FPU rounding mode as it was before initialization of the PPL.

  After calling this function it is absolutely necessary to call
  set_rounding_for_PPL() before using any PPL abstractions based on
  floating point numbers.
  This is performed automatically at finalization-time.
  @satisfies PPL-SPEC-001518

  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_restore_pre_PPL_rounding PPL_PROTO((void));

/*! \brief
  Writes to \p p the precision parameter used for irrational calculations.
  @satisfies PPL-SPEC-001518

  \param p
  The precision parameter limiting irrational rational calculations.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_irrational_precision PPL_PROTO((unsigned* p));

/*! \brief
  Sets the precision parameter used for irrational calculations.

  If \p p is less than or equal to <CODE>INT_MAX</CODE>, sets the
  precision parameter used for irrational calculations to \p p.
  Then, in the irrational calculations returning an unbounded rational,
  (e.g., when computing a square root), the lesser between numerator
  and denominator will be limited to 2**\p p.
  @satisfies PPL-SPEC-001518

  \param p
  The precision parameter limiting irrational rational calculations.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_set_irrational_precision PPL_PROTO((unsigned p));

/*@}*/ /* Init */

/*! \defgroup Version Version Checking
  Symbolic constants and functions related to library version checking.
*/
/*@{*/

#include "ppl_c_version.h"

/*! \brief
  Returns the major number of the PPL version.
  @satisfies PPL-SPEC-001517

  \return
  The major number of the PPL version.
*/
int
ppl_version_major PPL_PROTO((void));

/*! \brief
  Returns the minor number of the PPL version.
  @satisfies PPL-SPEC-001517

  \return
  The minor number of the PPL version.
*/
int
ppl_version_minor PPL_PROTO((void));

/*! \brief
  Returns the revision number of the PPL version.
  @satisfies PPL-SPEC-001517

  \return
  The revision number of the PPL version.
*/
int
ppl_version_revision PPL_PROTO((void));

/*! \brief
  Returns the beta number of the PPL version.
  @satisfies PPL-SPEC-001517

  \return
  The beta number of the PPL version.
*/
int
ppl_version_beta PPL_PROTO((void));

/*! \brief
  Writes to \c *p a pointer to a character string containing the
  PPL version.
  @satisfies PPL-SPEC-001517

  \param p
  Receives a pointer to the library-owned static text; the caller must not
  free it.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_version PPL_PROTO((const char** p));

/*! \brief
  Writes to \c *p a pointer to a character string containing the PPL banner.

  The banner provides information about the PPL version, the licensing,
  the lack of any warranty whatsoever, the C++ compiler used to build
  the library, where to report bugs and where to look for further
  information.
  @satisfies PPL-SPEC-001517

  \param p
  Receives a pointer to the library-owned static text; the caller must not
  free it.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_banner PPL_PROTO((const char** p));

/*@}*/ /* Version Checking */

/*! \defgroup Error Error Handling
  Symbolic constants and functions related to error reporting/handling.
*/
/*@{*/

/*! \brief
  Defines the error codes that any function may return.
*/
enum ppl_enum_error_code {
  /*! \hideinitializer
    The virtual memory available to the process has been exhausted. */
  PPL_ERROR_OUT_OF_MEMORY = -2,
  /*! \hideinitializer
    A function has been invoked with an invalid argument. */
  PPL_ERROR_INVALID_ARGUMENT = -3,
  /*! \hideinitializer
    A function has been invoked outside its domain of definition. */
  PPL_ERROR_DOMAIN_ERROR = -4,
  /*! \hideinitializer
    The construction of an object that would exceed its maximum
    permitted size was attempted. */
  PPL_ERROR_LENGTH_ERROR = -5,
  /*! \hideinitializer
    An arithmetic overflow occurred and the computation was consequently
    interrupted.  This can <EM>only</EM> happen in library's incarnations
    using bounded integers as coefficients. */
  PPL_ARITHMETIC_OVERFLOW = -6,
  /*! \hideinitializer
    An error occurred during a C input/output operation.  A more
    precise indication of what went wrong is available via
    <CODE>errno</CODE>. */
  PPL_STDIO_ERROR = -7,
  /*! \hideinitializer
    An internal error that was diagnosed by the PPL itself.
    This indicates a bug in the PPL. */
  PPL_ERROR_INTERNAL_ERROR = -8,
  /*! \hideinitializer
    A standard exception has been raised by the C++ run-time environment.
    This indicates a bug in the PPL. */
  PPL_ERROR_UNKNOWN_STANDARD_EXCEPTION = -9,
  /*! \hideinitializer
    A totally unknown, totally unexpected error happened.
    This indicates a bug in the PPL. */
  PPL_ERROR_UNEXPECTED_ERROR = -10,
  /*! \hideinitializer
    An exception has been raised by the PPL as a timeout previously set
    by the user has expired.
  */
  PPL_TIMEOUT_EXCEPTION = -11,
  /*! \hideinitializer
    The client program attempted to use the PPL in a way that violates
    its internal logic.  This happens, for instance, when the client
    attempts to use the timeout facilities on a system that does not
    support them. */
  PPL_ERROR_LOGIC_ERROR = -12
};

/*! \brief
  Installs the user-defined error handler pointed at by \p h.

  The error handler takes an error code and a textual description that
  gives further information about the actual error.  The C string
  containing the textual description is read-only and its existence is
  not guaranteed after the handler has returned.
  @satisfies PPL-SPEC-001516

  \param h
  The callback that receives library errors.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_set_error_handler PPL_PROTO((void (*h)(enum ppl_enum_error_code code,
                                           const char* description)));

/*@}*/ /* Error */

/*! \defgroup Timeout Timeout Handling
  Functions for setting and resetting timeouts.
*/
/*@{*/

/*! \brief
  Sets the timeout for computations whose completion could require
  an exponential amount of time.

  \param csecs
  The number of centiseconds sometimes after which a timeout will occur;
  it must be strictly greater than zero and must not exceed either
  <code>UINT_MAX</code> or <code>LONG_MAX</code>.

  \return
  <code>PPL_ERROR_LOGIC_ERROR</code> if the library was configured with
  \c \--enable-thread-safe or watchdog timers are not supported;
  otherwise, <code>PPL_ERROR_INVALID_ARGUMENT</code> if \p csecs is zero
  or exceeds <code>LONG_MAX</code>.

  Setting a timeout cancels any previously set timeout, including when
  the replacement fails.

  Computations taking exponential time will be interrupted some time
  after \p csecs centiseconds have elapsed since the call to
  the timeout setting function. If the computation is interrupted that
  way, the interrupted function will return error code
  <code>PPL_TIMEOUT_EXCEPTION</code>.
  Otherwise, if the computation completes without being interrupted,
  then the timeout should be reset by calling
  <code>ppl_reset_timeout()</code>.
  @satisfies PPL-SPEC-001552
*/
int
ppl_set_timeout PPL_PROTO((unsigned csecs));

/*! \brief
  Resets the timeout time so that the computation is not interrupted.
  @satisfies PPL-SPEC-001552

  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_reset_timeout PPL_PROTO((void));

/*! \brief
  Sets a threshold for computations whose completion could require
  an exponential amount of time.

  \return
  <CODE>PPL_ERROR_INVALID_ARGUMENT</CODE> if \p unscaled_weight is zero
  or if the computed weight threshold exceeds the maximum allowed value.

  In a thread-safe build the budget belongs to the calling initialized
  thread. Other threads may independently compute, set or reset their own
  budgets. Thread and library finalization cancel the calling thread's
  deterministic timeout before native teardown.

  \param unscaled_weight
  The unscaled maximum computational weight; it has to be non-zero.

  \param scale
  The scaling factor to be applied to \p unscaled_weight.

  If \p unscaled_weight has value \f$u\f$ and \p scale has value \f$s\f$,
  then the (scaled) weight threshold is computed as \f$w = u \cdot 2^s\f$.
  Computations taking exponential time will be interrupted some time
  after reaching the complexity threshold \f$w\f$.
  If the computation is interrupted that way, the interrupted function
  will return error code <code>PPL_TIMEOUT_EXCEPTION</code>.
  Otherwise, if the computation completes without being interrupted,
  then the deterministic timeout should be reset by calling
  <code>ppl_reset_deterministic_timeout()</code>.

  \note
  This "timeout" checking functionality is said to be \e deterministic
  because it is not based on actual elapsed time. Its behavior will
  only depend on (some of the) computations performed in the PPL library
  and it will be otherwise independent from the computation environment
  (CPU, operating system, compiler, etc.).

  \warning
  The weight mechanism is under beta testing. In particular,
  there is still no clear relation between the weight threshold and
  the actual computational complexity. As a consequence, client
  applications should be ready to reconsider the tuning of these
  weight thresholds when upgrading to newer version of the PPL.
  @satisfies PPL-SPEC-001553
*/
int
ppl_set_deterministic_timeout PPL_PROTO((unsigned long unscaled_weight,
                                         unsigned scale));

/*! \brief
  Resets the deterministic timeout so that the computation is not interrupted.
  @satisfies PPL-SPEC-001553

  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_reset_deterministic_timeout PPL_PROTO((void));

/*@}*/ /* Timeout */

/*! \defgroup Datatypes Library Datatypes
  \brief
  Typedefs for the library datatypes and related symbolic constants.

  The datatypes provided by the library should be manipulated
  by means of the corresponding opaque pointer types and
  the functions working on them.

  \note
  To simplify the detection of common programming mistakes,
  we provide both pointer-to-const and pointer-to-nonconst
  opaque pointers, with implicit conversions mapping each
  pointer-to-nonconst to the corresponding pointer-to-const when needed.
  The user of the C interface is therefore recommended to adopt
  the pointer-to-const type whenever read-only access is meant.
*/
/*@{*/

/*! \brief
  An unsigned integral type for representing space dimensions.
*/
typedef size_t ppl_dimension_type;

/*! \brief
  Writes to \p m the maximum space dimension this library can handle.
  @satisfies PPL-SPEC-001517

  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_max_space_dimension PPL_PROTO((ppl_dimension_type* m));

/*! \brief
  Writes to \p m a value that does not designate a valid dimension.
  @satisfies PPL-SPEC-001517

  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_not_a_dimension PPL_PROTO((ppl_dimension_type* m));

/*! \brief
  Pretty-prints \p var to <CODE>stdout</CODE>.
  @satisfies PPL-SPEC-001519

  \param var
  The index of the selected space dimension.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_variable PPL_PROTO((ppl_dimension_type var));

/*! \brief
  Pretty-prints \p var to the given output \p stream.
  @satisfies PPL-SPEC-001519

  \param stream
  The file stream to which output is written.
  \param var
  The index of the selected space dimension.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_variable PPL_PROTO((FILE* stream, ppl_dimension_type var));

/*! \brief
  Pretty-prints \p var to a malloc-allocated string, a pointer to which
  is returned via \p strp.
  @satisfies PPL-SPEC-001519

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param var
  The index of the selected space dimension.
  \return
  Pretty-prints \p var to a malloc-allocated string, a pointer to which is
  returned via \p strp.
*/
int
ppl_io_asprint_variable PPL_PROTO((char** strp, ppl_dimension_type var));

/*! \brief
  The type of output functions used for printing variables.

  An output function for variables must write a textual representation
  for \p var to a character buffer, null-terminate it, and return a
  pointer to the beginning of the buffer.  In case the operation fails,
  0 should be returned and perhaps <CODE>errno</CODE> should be set
  in a meaningful way.  The library does nothing with the buffer, besides
  printing its contents.
*/
typedef const char*
ppl_io_variable_output_function_type(ppl_dimension_type var);

/*! \brief
  Sets the output function to be used for printing variables to \p p.
  @satisfies PPL-SPEC-001519

  \param p
  The callback used to print variable names.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_set_variable_output_function(ppl_io_variable_output_function_type* p);

/*! \brief
  Writes a pointer to the current variable output function to \p pp.
  @satisfies PPL-SPEC-001519

  \param pp
  The address receiving the current variable-output callback.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_get_variable_output_function(ppl_io_variable_output_function_type** pp);

/*! \brief Utility function for the wrapping of lines of text.

  \param src
  The source string holding the text to wrap.

  \param indent_depth
  The indentation depth.

  \param preferred_first_line_length
  The preferred length for the first line of text.

  \param preferred_line_length
  The preferred length for all the lines but the first one.

  \return
  The wrapped string in a malloc-allocated buffer.
  @satisfies PPL-SPEC-001521
*/
char*
ppl_io_wrap_string(const char* src,
                   unsigned indent_depth,
                   unsigned preferred_first_line_length,
                   unsigned preferred_line_length);

/*@}*/ /* Datatypes */

#undef PPL_TYPE_DECLARATION

#define PPL_TYPE_DECLARATION(Type)                                    \
/*! \brief Opaque pointer \ingroup Datatypes */                       \
typedef struct ppl_##Type##_tag* ppl_##Type##_t;                      \
/*! \brief Opaque pointer to const object \ingroup Datatypes */       \
typedef struct ppl_##Type##_tag const* ppl_const_##Type##_t;

/*! \interface ppl_Coefficient_tag
  \brief
  Types and functions for coefficients.

  The types and functions for coefficients provide an interface towards
  \extref{Parma_Polyhedra_Library::Coefficient, Coefficient}.
  Depending on configuration, the PPL coefficients may be implemented
  by the unbounded precision integers provided by GMP (default),
  or by bounded precision integers (with checks for overflows).
*/
PPL_TYPE_DECLARATION(Coefficient)

/*! \interface ppl_Linear_Expression_tag
  \brief
  Types and functions for linear expressions.

  The types and functions for linear expression provide an interface towards
  \extref{Parma_Polyhedra_Library::Linear_Expression, Linear_Expression}.
*/
PPL_TYPE_DECLARATION(Linear_Expression)

/*! \interface ppl_Constraint_tag
  \brief
  Types and functions for constraints.

  The types and functions for constraints provide an interface towards
  \extref{Parma_Polyhedra_Library::Constraint, Constraint}.
*/
PPL_TYPE_DECLARATION(Constraint)

/*! \interface ppl_Constraint_System_tag
  \brief
  Types and functions for constraint systems.

  The types and functions for constraint systems provide an interface
  towards
  \extref{Parma_Polyhedra_Library::Constraint_System, Constraint_System}.
*/
PPL_TYPE_DECLARATION(Constraint_System)

/*! \interface ppl_Constraint_System_const_iterator_tag
  \brief
  Types and functions for iterating on constraint systems.

  The types and functions for constraint systems iterators provide
  read-only access to the elements of a constraint system by interfacing
  \extref{Parma_Polyhedra_Library::Constraint_System_const_iterator,
  Constraint_System::const_iterator}.
*/
PPL_TYPE_DECLARATION(Constraint_System_const_iterator)

/*! \interface ppl_Generator_tag
  \brief
  Types and functions for generators.

  The types and functions for generators provide an interface
  towards \extref{Parma_Polyhedra_Library::Generator, Generator}.
*/
PPL_TYPE_DECLARATION(Generator)

/*! \interface ppl_Generator_System_tag
  \brief
  Types and functions for generator systems.

  The types and functions for generator systems provide an interface
  towards
  \extref{Parma_Polyhedra_Library::Generator_System, Generator_System}.
*/
PPL_TYPE_DECLARATION(Generator_System)

/*! \interface ppl_Generator_System_const_iterator_tag
  \brief
  Types and functions for iterating on generator systems.

  The types and functions for generator systems iterators provide
  read-only access to the elements of a generator system by interfacing
  \extref{Parma_Polyhedra_Library::Generator_System_const_iterator,
  Generator_System::const_iterator}.
*/
PPL_TYPE_DECLARATION(Generator_System_const_iterator)

/*! \interface ppl_Congruence_tag
  \brief
  Types and functions for congruences.

  The types and functions for congruences provide an interface
  towards \extref{Parma_Polyhedra_Library::Congruence, Congruence}.
*/
PPL_TYPE_DECLARATION(Congruence)

/*! \interface ppl_Congruence_System_tag
  \brief
  Types and functions for congruence systems.

  The types and functions for congruence systems provide an interface
  towards
  \extref{Parma_Polyhedra_Library::Congruence_System, Congruence_System}.
*/
PPL_TYPE_DECLARATION(Congruence_System)

/*! \interface ppl_Congruence_System_const_iterator_tag
  \brief
  Types and functions for iterating on congruence systems.

  The types and functions for congruence systems iterators provide
  read-only access to the elements of a congruence system by interfacing
  \extref{Parma_Polyhedra_Library::Congruence_System::const_iterator,
  Congruence_System::const_iterator}.
*/
PPL_TYPE_DECLARATION(Congruence_System_const_iterator)

/*! \interface ppl_Grid_Generator_tag
  \brief
  Types and functions for grid generators.

  The types and functions for grid generators provide an interface
  towards \extref{Parma_Polyhedra_Library::Grid_Generator, Grid_Generator}.
*/
PPL_TYPE_DECLARATION(Grid_Generator)

/*! \interface ppl_Grid_Generator_System_tag
  \brief
  Types and functions for grid generator systems.

  The types and functions for grid generator systems provide an interface
  towards
  \extref{Parma_Polyhedra_Library::Grid_Generator_System,
  Grid_Generator_System}.
*/
PPL_TYPE_DECLARATION(Grid_Generator_System)

/*! \interface ppl_Grid_Generator_System_const_iterator_tag
  \brief
  Types and functions for iterating on grid generator systems.

  The types and functions for grid generator systems iterators provide
  read-only access to the elements of a grid generator system by interfacing
  \extref{Parma_Polyhedra_Library::Grid_Generator_System::const_iterator,
  Grid_Generator_System::const_iterator}.
*/
PPL_TYPE_DECLARATION(Grid_Generator_System_const_iterator)

/*! \interface ppl_MIP_Problem_tag
  \brief
  Types and functions for MIP problems.

  The types and functions for MIP problems provide an interface
  towards \extref{Parma_Polyhedra_Library::MIP_Problem, MIP_Problem}.

  \anchor C_MIP_Strict_Constraints
  A strict inequality is admitted exactly when every coordinate with a
  nonzero coefficient has already been declared integer. Unused continuous
  coordinates do not prevent admission. Admitted strict rows are stored in
  integer-equivalent closed form: for example, \f$3x-128>0\f$ becomes
  \f$x\ge43\f$ when \f$x\f$ is integer. Constraint queries expose these
  stored closed rows. A strict row depending on a continuous coordinate is
  rejected as an invalid argument.

  The constructors taking a dimension and optionally constraints, objective
  and mode initially leave every coordinate real. To use nonconstant strict
  constraints, first create a problem with
  \c ppl_new_MIP_Problem_from_space_dimension, declare the required integer
  coordinates with \c ppl_MIP_Problem_add_to_integer_space_dimensions, then
  insert the constraints with \c ppl_MIP_Problem_add_constraint or
  \c ppl_MIP_Problem_add_constraints. The copied input constraints are
  preserved. See
  \extref{Integer_Supported_Strict_Constraints, Strict Constraints over Integer Coordinates}
  for the native admission and normalization rules.
*/
PPL_TYPE_DECLARATION(MIP_Problem)

/*! \interface ppl_PIP_Problem_tag
  \brief
  Types and functions for PIP problems.

  The types and functions for PIP problems provide an interface
  towards \extref{Parma_Polyhedra_Library::PIP_Problem, PIP_Problem}.
*/
PPL_TYPE_DECLARATION(PIP_Problem)

/*! \interface ppl_PIP_Tree_Node_tag
  \brief
  Types and functions for generic PIP tree nodes.

  The types and functions for tree nodes provide an interface
  towards \extref{Parma_Polyhedra_Library::PIP_Tree_Node, PIP_Tree_Node}.
*/
PPL_TYPE_DECLARATION(PIP_Tree_Node)

/*! \interface ppl_PIP_Decision_Node_tag
  \brief
  Types and functions for PIP decision nodes.

  The types and functions for decision nodes provide an interface towards
  \extref{Parma_Polyhedra_Library::PIP_Decision_Node, PIP_Decision_Node}.
*/
PPL_TYPE_DECLARATION(PIP_Decision_Node)

/*! \interface ppl_PIP_Solution_Node_tag
  \brief
  Types and functions for PIP solution nodes.

  The types and functions for solution nodes provide an interface towards
  \extref{Parma_Polyhedra_Library::PIP_Solution_Node, PIP_Solution_Node}.
*/
PPL_TYPE_DECLARATION(PIP_Solution_Node)

/*! \interface ppl_Artificial_Parameter_tag
  \brief
  Types and functions for PIP artificial parameters.

  The types and functions for PIP artificial parameters provide
  an interface towards
  \extref{Parma_Polyhedra_Library::PIP_Tree_Node::Artificial_Parameter, Artificial_Parameter}.
*/
PPL_TYPE_DECLARATION(Artificial_Parameter)
PPL_TYPE_DECLARATION(Artificial_Parameter_Sequence)

/*! \interface ppl_Artificial_Parameter_Sequence_const_iterator_tag
  \brief
  Types and functions for iterating on PIP artificial parameters.
*/
PPL_TYPE_DECLARATION(Artificial_Parameter_Sequence_const_iterator)


#undef PPL_DECLARE_PRINT_FUNCTIONS
#undef PPL_DECLARE_ASCII_DUMP_LOAD_FUNCTIONS
#undef PPL_DECLARE_IO_FUNCTIONS
#undef PPL_DECLARE_AND_DOCUMENT_PRINT_FUNCTIONS
#undef PPL_DECLARE_AND_DOCUMENT_ASCII_DUMP_LOAD_FUNCTIONS
#undef PPL_DECLARE_AND_DOCUMENT_IO_FUNCTIONS

#define PPL_DECLARE_PRINT_FUNCTIONS(Type)                               \
/*! \relates ppl_##Type##_tag @satisfies PPL-SPEC-001520 */                  \
int                                                                     \
ppl_io_print_##Type PPL_PROTO((ppl_const_##Type##_t x));                \
/*! \relates ppl_##Type##_tag @satisfies PPL-SPEC-001520 */                  \
int                                                                     \
ppl_io_fprint_##Type PPL_PROTO((FILE* stream, ppl_const_##Type##_t x)); \
/*! \relates ppl_##Type##_tag @satisfies PPL-SPEC-001520 */                  \
int                                                                     \
ppl_io_asprint_##Type PPL_PROTO((char** strp, ppl_const_##Type##_t x));

#define PPL_DECLARE_ASCII_DUMP_LOAD_FUNCTIONS(Type) \
/*! \relates ppl_##Type##_tag @satisfies PPL-SPEC-001522 */                    \
int                                                 \
ppl_##Type##_ascii_dump                             \
PPL_PROTO((ppl_const_##Type##_t x, FILE* stream));  \
/*! \relates ppl_##Type##_tag @satisfies PPL-SPEC-001522 */                    \
int                                                 \
ppl_##Type##_ascii_load                             \
PPL_PROTO((ppl_##Type##_t x, FILE* stream));

#define PPL_DECLARE_IO_FUNCTIONS(Type)      \
PPL_DECLARE_PRINT_FUNCTIONS(Type)           \
PPL_DECLARE_ASCII_DUMP_LOAD_FUNCTIONS(Type)

#define PPL_DECLARE_AND_DOCUMENT_PRINT_FUNCTIONS(Type)                  \
/*! \relates ppl_##Type##_tag \brief Prints \p x to \c stdout. @satisfies PPL-SPEC-001520 */\
int                                                                     \
ppl_io_print_##Type PPL_PROTO((ppl_const_##Type##_t x));                \
/*! \relates ppl_##Type##_tag \brief Prints \p x to the given output \p stream. @satisfies PPL-SPEC-001520 */\
int                                                                     \
ppl_io_fprint_##Type PPL_PROTO((FILE* stream, ppl_const_##Type##_t x)); \
/*! \relates ppl_##Type##_tag \brief Prints \p x to a malloc-allocated string, a pointer to which is returned via \p strp. @satisfies PPL-SPEC-001520 */\
int                                                                     \
ppl_io_asprint_##Type PPL_PROTO((char** strp, ppl_const_##Type##_t x));


#define PPL_DECLARE_AND_DOCUMENT_ASCII_DUMP_LOAD_FUNCTIONS(Type) \
/*! \relates ppl_##Type##_tag \brief Dumps an ascii representation of \p x on \p stream. @satisfies PPL-SPEC-001522 */ \
int                                                              \
ppl_##Type##_ascii_dump                                          \
PPL_PROTO((ppl_const_##Type##_t x, FILE* stream));               \
/*! \relates ppl_##Type##_tag \brief Loads an ascii representation of \p x from \p stream. Use trusted records written by the corresponding ascii_dump function of a compatible build. After a failed load, \p x remains safe to destroy. @satisfies PPL-SPEC-001522 */ \
int                                                              \
ppl_##Type##_ascii_load                                          \
PPL_PROTO((ppl_##Type##_t x, FILE* stream));

#define PPL_DECLARE_AND_DOCUMENT_IO_FUNCTIONS(Type)      \
/*! \brief \name Input/Output Functions */               \
/*@{*/                                                   \
PPL_DECLARE_AND_DOCUMENT_PRINT_FUNCTIONS(Type)           \
PPL_DECLARE_AND_DOCUMENT_ASCII_DUMP_LOAD_FUNCTIONS(Type) \
/*@}*/ /* Input/Output Functions */


/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Coefficient_tag \brief
  Creates a new coefficient with value 0 and writes a handle for the
  newly created coefficient at address \p pc.
  @satisfies PPL-SPEC-001523

  \param pc
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Coefficient PPL_PROTO((ppl_Coefficient_t* pc));

/*! \relates ppl_Coefficient_tag \brief
  Creates a new coefficient with the value given by the GMP integer
  \p z and writes a handle for the newly created coefficient
  at address \p pc.
  @satisfies PPL-SPEC-001523

  \param pc
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param z
  The third input value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Coefficient_from_mpz_t PPL_PROTO((ppl_Coefficient_t* pc, mpz_t z));

/*! \relates ppl_Coefficient_tag \brief
  Builds a coefficient that is a copy of \p c; writes a handle
  for the newly created coefficient at address \p pc.
  @satisfies PPL-SPEC-001523

  \param pc
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Coefficient_from_Coefficient PPL_PROTO((ppl_Coefficient_t* pc,
                                                ppl_const_Coefficient_t c));

/*! \relates ppl_Coefficient_tag \brief
  Assign to \p dst the value given by the GMP integer \p z.
  @satisfies PPL-SPEC-001523

  \param dst
  The destination object handle.
  \param z
  The third input value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Coefficient_from_mpz_t PPL_PROTO((ppl_Coefficient_t dst, mpz_t z));

/*! \relates ppl_Coefficient_tag \brief
  Assigns a copy of the coefficient \p src to \p dst.
  @satisfies PPL-SPEC-001523

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Coefficient_from_Coefficient
PPL_PROTO((ppl_Coefficient_t dst, ppl_const_Coefficient_t src));

/*! \relates ppl_Coefficient_tag \brief
  Invalidates the handle \p c: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001523

  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Coefficient PPL_PROTO((ppl_const_Coefficient_t c));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Read-Only Accessor Functions */
/*@{*/

/*! \relates ppl_Coefficient_tag \brief
  Sets the value of the GMP integer \p z to the value of \p c.
  @satisfies PPL-SPEC-001523

  \param c
  The borrowed handle to the input object.
  \param z
  The third input value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Coefficient_to_mpz_t PPL_PROTO((ppl_const_Coefficient_t c, mpz_t z));

/*! \relates ppl_Coefficient_tag \brief
  Returns a positive integer if \p c is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p c is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001523

  \param c
  The borrowed handle to the input object.
  \return
  A positive integer if \p c is well formed, i.e., if it satisfies all its
  implementation invariants; returns 0 and perhaps makes some noise if \p c
  is broken. Useful for debugging purposes.
*/
int
ppl_Coefficient_OK PPL_PROTO((ppl_const_Coefficient_t c));

/*! \relates ppl_Coefficient_tag \brief
  Returns a positive integer if coefficients are bounded; returns 0
  otherwise.
  @satisfies PPL-SPEC-001523

  \return
  A positive integer if coefficients are bounded; returns 0 otherwise.
*/
int
ppl_Coefficient_is_bounded PPL_PROTO((void));

/*! \relates ppl_Coefficient_tag \brief
  Returns a positive integer if coefficients are bounded, in which case
  \p min is set to their minimum value; returns 0 otherwise.
  @satisfies PPL-SPEC-001523

  \param min
  Receives the minimum admitted coefficient value.
  \return
  A positive integer if coefficients are bounded, in which case \p min is
  set to their minimum value; returns 0 otherwise.
*/
int
ppl_Coefficient_min PPL_PROTO((mpz_t min));

/*! \relates ppl_Coefficient_tag \brief
  Returns a positive integer if coefficients are bounded, in which case
  \p max is set to their maximum value; returns 0 otherwise.
  @satisfies PPL-SPEC-001523

  \param max
  Receives the maximum admitted coefficient value.
  \return
  A positive integer if coefficients are bounded, in which case \p max is
  set to their maximum value; returns 0 otherwise.
*/
int
ppl_Coefficient_max PPL_PROTO((mpz_t max));

/*@}*/ /* Read-Only Accessor Functions */

/* No ascii dump for Coefficient */
/*! \brief \name I/O Functions */
/*@{*/
/*! \relates ppl_Coefficient_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_Coefficient
PPL_PROTO((ppl_const_Coefficient_t x));

/*! \relates ppl_Coefficient_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_Coefficient
PPL_PROTO((FILE* stream, ppl_const_Coefficient_t x));

/*! \relates ppl_Coefficient_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_Coefficient
PPL_PROTO((char** strp, ppl_const_Coefficient_t x));
/*@}*/ /* I/O Functions */


/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Linear_Expression_tag \brief
  Creates a new linear expression corresponding to the constant 0 in a
  zero-dimensional space; writes a handle for the new linear
  expression at address \p ple.
  @satisfies PPL-SPEC-001524

  \param ple
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Linear_Expression PPL_PROTO((ppl_Linear_Expression_t* ple));

/*! \relates ppl_Linear_Expression_tag \brief
  Creates a new linear expression corresponding to the constant 0 in a
  <TT>d</TT>-dimensional space; writes a handle for the new linear
  expression at address \p ple.
  @satisfies PPL-SPEC-001524

  \param ple
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param d
  The requested space dimension.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Linear_Expression_with_dimension
PPL_PROTO((ppl_Linear_Expression_t* ple, ppl_dimension_type d));

/*! \relates ppl_Linear_Expression_tag \brief
  Builds a linear expression that is a copy of \p le; writes a handle
  for the newly created linear expression at address \p ple.
  @satisfies PPL-SPEC-001524

  \param ple
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param le
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Linear_Expression_from_Linear_Expression
PPL_PROTO((ppl_Linear_Expression_t* ple, ppl_const_Linear_Expression_t le));

/*! \relates ppl_Linear_Expression_tag \brief
  Builds a linear expression corresponding to constraint \p c;
  writes a handle for the newly created linear expression at address \p ple.
  @satisfies PPL-SPEC-001524

  \param ple
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Linear_Expression_from_Constraint
PPL_PROTO((ppl_Linear_Expression_t* ple, ppl_const_Constraint_t c));

/*! \relates ppl_Linear_Expression_tag \brief
  Builds a linear expression corresponding to generator \p g;
  writes a handle for the newly created linear expression at address \p ple.
  @satisfies PPL-SPEC-001524

  \param ple
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param g
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Linear_Expression_from_Generator
PPL_PROTO((ppl_Linear_Expression_t* ple, ppl_const_Generator_t g));

/*! \relates ppl_Linear_Expression_tag \brief
  Builds a linear expression corresponding to congruence \p c;
  writes a handle for the newly created linear expression at address \p ple.
  @satisfies PPL-SPEC-001524

  \param ple
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Linear_Expression_from_Congruence
PPL_PROTO((ppl_Linear_Expression_t* ple, ppl_const_Congruence_t c));

/*! \relates ppl_Linear_Expression_tag \brief
  Builds a linear expression corresponding to grid generator \p g;
  writes a handle for the newly created linear expression at address \p ple.
  @satisfies PPL-SPEC-001524

  \param ple
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param g
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Linear_Expression_from_Grid_Generator
PPL_PROTO((ppl_Linear_Expression_t* ple, ppl_const_Grid_Generator_t g));

/*! \relates ppl_Linear_Expression_tag \brief
  Assigns a copy of the linear expression \p src to \p dst.
  @satisfies PPL-SPEC-001524

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Linear_Expression_from_Linear_Expression
PPL_PROTO((ppl_Linear_Expression_t dst, ppl_const_Linear_Expression_t src));

/*! \relates ppl_Linear_Expression_tag \brief
  Invalidates the handle \p le: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001524

  \param le
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Linear_Expression PPL_PROTO((ppl_const_Linear_Expression_t le));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Functions that Do Not Modify the Linear Expression */
/*@{*/

/*! \relates ppl_Linear_Expression_tag \brief
  Writes to \p m the space dimension of \p le.
  @satisfies PPL-SPEC-001525

  \param le
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Linear_Expression_space_dimension
PPL_PROTO((ppl_const_Linear_Expression_t le, ppl_dimension_type* m));

/*! \relates ppl_Linear_Expression_tag \brief
  Copies into \p n the coefficient of variable \p var in
  the linear expression \p le.
  @satisfies PPL-SPEC-001525

  \param le
  The borrowed handle to the input object.
  \param var
  The index of the selected space dimension.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Linear_Expression_coefficient PPL_PROTO((ppl_const_Linear_Expression_t le,
                                             ppl_dimension_type var,
                                             ppl_Coefficient_t n));

/*! \relates ppl_Linear_Expression_tag \brief
  Copies into \p n the inhomogeneous term of linear expression \p le.
  @satisfies PPL-SPEC-001525

  \param le
  The borrowed handle to the input object.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Linear_Expression_inhomogeneous_term
PPL_PROTO((ppl_const_Linear_Expression_t le, ppl_Coefficient_t n));

/*! \relates ppl_Linear_Expression_tag \brief
  Returns a positive integer if \p le is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p le is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001525

  \param le
  The borrowed handle to the input object.
  \return
  A positive integer if \p le is well formed, i.e., if it satisfies all its
  implementation invariants; returns 0 and perhaps makes some noise if \p le
  is broken. Useful for debugging purposes.
*/
int
ppl_Linear_Expression_OK PPL_PROTO((ppl_const_Linear_Expression_t le));

/*! \relates ppl_Linear_Expression_tag \brief
    Returns <CODE>true</CODE> if and only if \p *this is \f$0\f$.
  @satisfies PPL-SPEC-001525

  \param le
  The borrowed handle to the input object.
  \return
  <CODE>true</CODE> if and only if \p *this is \f$0\f$.
*/
int
ppl_Linear_Expression_is_zero PPL_PROTO((ppl_const_Linear_Expression_t le));

/*! \relates ppl_Linear_Expression_tag \brief
    Returns <CODE>true</CODE> if and only if all the homogeneous
    terms of \p *this are \f$0\f$.
  @satisfies PPL-SPEC-001524

  \param le
  The borrowed handle to the input object.
  \return
  <CODE>true</CODE> if and only if all the homogeneous terms of \p *this are
  \f$0\f$.
*/
int
ppl_Linear_Expression_all_homogeneous_terms_are_zero
PPL_PROTO((ppl_const_Linear_Expression_t le));

/*@}*/ /* Functions that Do Not Modify the Linear Expression */

/*! \brief \name Functions that May Modify the Linear Expression */
/*@{*/

/*! \relates ppl_Linear_Expression_tag \brief
  Adds \p n to the coefficient of variable \p var in the linear
  expression \p le.  The space dimension is set to be the maximum
  between \p var + 1 and the old space dimension.
  @satisfies PPL-SPEC-001524

  \param le
  The linear-expression handle updated by the operation.
  \param var
  The index of the selected space dimension.
  \param n
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Linear_Expression_add_to_coefficient
PPL_PROTO((ppl_Linear_Expression_t le,
           ppl_dimension_type var,
           ppl_const_Coefficient_t n));

/*! \relates ppl_Linear_Expression_tag \brief
  Adds \p n to the inhomogeneous term of the linear expression \p le.
  @satisfies PPL-SPEC-001524

  \param le
  The linear-expression handle updated by the operation.
  \param n
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Linear_Expression_add_to_inhomogeneous
PPL_PROTO((ppl_Linear_Expression_t le, ppl_const_Coefficient_t n));

/*! \relates ppl_Linear_Expression_tag \brief
  Adds the linear expression \p src to \p dst.
  @satisfies PPL-SPEC-001524

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_add_Linear_Expression_to_Linear_Expression
PPL_PROTO((ppl_Linear_Expression_t dst, ppl_const_Linear_Expression_t src));

/*! \relates ppl_Linear_Expression_tag \brief
  Subtracts the linear expression \p src from \p dst.
  @satisfies PPL-SPEC-001524

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_subtract_Linear_Expression_from_Linear_Expression
PPL_PROTO((ppl_Linear_Expression_t dst, ppl_const_Linear_Expression_t src));

/*! \relates ppl_Linear_Expression_tag \brief
  Multiply the linear expression \p dst by \p n.
  @satisfies PPL-SPEC-001523

  \param le
  The linear-expression handle updated by the operation.
  \param n
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_multiply_Linear_Expression_by_Coefficient
PPL_PROTO((ppl_Linear_Expression_t le, ppl_const_Coefficient_t n));

/*@}*/ /* Functions that May Modify the Linear Expression */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_Linear_Expression_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_Linear_Expression
PPL_PROTO((ppl_const_Linear_Expression_t x));

/*! \relates ppl_Linear_Expression_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_Linear_Expression
PPL_PROTO((FILE* stream, ppl_const_Linear_Expression_t x));

/*! \relates ppl_Linear_Expression_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_Linear_Expression
PPL_PROTO((char** strp, ppl_const_Linear_Expression_t x));

/*! \relates ppl_Linear_Expression_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Linear_Expression_ascii_dump
PPL_PROTO((ppl_const_Linear_Expression_t x, FILE* stream));

/*! \relates ppl_Linear_Expression_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The linear expression operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Linear_Expression_ascii_load
PPL_PROTO((ppl_Linear_Expression_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */

/*! \brief \ingroup Datatypes
  Describes the relations represented by a constraint.
*/
enum ppl_enum_Constraint_Type {
  /*! The constraint is of the form \f$e < 0\f$. */
  PPL_CONSTRAINT_TYPE_LESS_THAN,
  /*! The constraint is of the form \f$e \leq 0\f$. */
  PPL_CONSTRAINT_TYPE_LESS_OR_EQUAL,
  /*! The constraint is of the form \f$e = 0\f$. */
  PPL_CONSTRAINT_TYPE_EQUAL,
  /*! The constraint is of the form \f$e \geq 0\f$. */
  PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL,
  /*! The constraint is of the form \f$e > 0\f$. */
  PPL_CONSTRAINT_TYPE_GREATER_THAN
};

/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Constraint_tag \brief
  Creates the new constraint <code>le rel 0</code> and writes a handle for
  it at address \p pc.  The space dimension of the new constraint is
  equal to the space dimension of \p le.
  @satisfies PPL-SPEC-001526

  \param pc
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param le
  The borrowed handle to the input object.
  \param rel
  The relation flags to inspect.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Constraint PPL_PROTO((ppl_Constraint_t* pc,
                              ppl_const_Linear_Expression_t le,
                              enum ppl_enum_Constraint_Type rel));

/*! \relates ppl_Constraint_tag \brief
  Creates the unsatisfiable (zero-dimension space) constraint \f$0 = 1\f$
  and writes a handle for it at address \p pc.
  @satisfies PPL-SPEC-001526

  \param pc
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Constraint_zero_dim_false PPL_PROTO((ppl_Constraint_t* pc));

/*! \relates ppl_Constraint_tag \brief
  Creates the true (zero-dimension space) constraint \f$0 \leq 1\f$,
  also known as <EM>positivity constraint</EM>.
  A handle for the newly created constraint is written at address \p pc.
  @satisfies PPL-SPEC-001526

  \param pc
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Constraint_zero_dim_positivity PPL_PROTO((ppl_Constraint_t* pc));

/*! \relates ppl_Constraint_tag \brief
  Builds a constraint that is a copy of \p c; writes a handle
  for the newly created constraint at address \p pc.
  @satisfies PPL-SPEC-001526

  \param pc
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Constraint_from_Constraint PPL_PROTO((ppl_Constraint_t* pc,
                                              ppl_const_Constraint_t c));

/*! \relates ppl_Constraint_tag \brief
  Assigns a copy of the constraint \p src to \p dst.
  @satisfies PPL-SPEC-001526

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Constraint_from_Constraint PPL_PROTO((ppl_Constraint_t dst,
                                                 ppl_const_Constraint_t src));

/*! \relates ppl_Constraint_tag \brief
  Invalidates the handle \p c: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001526

  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Constraint PPL_PROTO((ppl_const_Constraint_t c));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Functions that Do Not Modify the Constraint */
/*@{*/

/*! \relates ppl_Constraint_tag \brief
  Writes to \p m the space dimension of \p c.
  @satisfies PPL-SPEC-001527

  \param c
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_space_dimension PPL_PROTO((ppl_const_Constraint_t c,
                                          ppl_dimension_type* m));

/*! \relates ppl_Constraint_tag \brief
  Returns the type of constraint \p c.
  @satisfies PPL-SPEC-001527

  \param c
  The borrowed handle to the input object.
  \return
  The type of constraint \p c.
*/
int
ppl_Constraint_type PPL_PROTO((ppl_const_Constraint_t c));

/*! \relates ppl_Constraint_tag \brief
  Copies into \p n the coefficient of variable \p var in
  constraint \p c.
  @satisfies PPL-SPEC-001527

  \param c
  The borrowed handle to the input object.
  \param var
  The index of the selected space dimension.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_coefficient PPL_PROTO((ppl_const_Constraint_t c,
                                      ppl_dimension_type var,
                                      ppl_Coefficient_t n));

/*! \relates ppl_Constraint_tag \brief
  Copies into \p n the inhomogeneous term of constraint \p c.
  @satisfies PPL-SPEC-001527

  \param c
  The borrowed handle to the input object.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_inhomogeneous_term PPL_PROTO((ppl_const_Constraint_t c,
                                             ppl_Coefficient_t n));

/*! \relates ppl_Constraint_tag \brief
  Returns a positive integer if \p c is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p c is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001527

  \param c
  The borrowed handle to the input object.
  \return
  A positive integer if \p c is well formed, i.e., if it satisfies all its
  implementation invariants; returns 0 and perhaps makes some noise if \p c
  is broken. Useful for debugging purposes.
*/
int
ppl_Constraint_OK PPL_PROTO((ppl_const_Constraint_t c));

/*@}*/ /* Functions that Do Not Modify the Constraint */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_Constraint_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_Constraint
PPL_PROTO((ppl_const_Constraint_t x));

/*! \relates ppl_Constraint_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_Constraint
PPL_PROTO((FILE* stream, ppl_const_Constraint_t x));

/*! \relates ppl_Constraint_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_Constraint
PPL_PROTO((char** strp, ppl_const_Constraint_t x));

/*! \relates ppl_Constraint_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_ascii_dump
PPL_PROTO((ppl_const_Constraint_t x, FILE* stream));

/*! \relates ppl_Constraint_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The constraint operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_ascii_load
PPL_PROTO((ppl_Constraint_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */


/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Constraint_System_tag \brief
  Builds an empty system of constraints and writes a handle to it at
  address \p pcs.
  @satisfies PPL-SPEC-001534

  \param pcs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Constraint_System PPL_PROTO((ppl_Constraint_System_t* pcs));

/*! \relates ppl_Constraint_System_tag \brief
  Builds a zero-dimensional, unsatisfiable constraint system and
  writes a handle to it at address \p pcs.
  @satisfies PPL-SPEC-001534

  \param pcs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Constraint_System_zero_dim_empty
PPL_PROTO((ppl_Constraint_System_t* pcs));

/*! \relates ppl_Constraint_System_tag \brief
  Builds the singleton constraint system containing only a copy of
  constraint \p c; writes a handle for the newly created system at
  address \p pcs.
  @satisfies PPL-SPEC-001534

  \param pcs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Constraint_System_from_Constraint
PPL_PROTO((ppl_Constraint_System_t* pcs, ppl_const_Constraint_t c));

/*! \relates ppl_Constraint_System_tag \brief
  Builds a constraint system that is a copy of \p cs; writes a handle
  for the newly created system at address \p pcs.
  @satisfies PPL-SPEC-001534

  \param pcs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param cs
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Constraint_System_from_Constraint_System
PPL_PROTO((ppl_Constraint_System_t* pcs, ppl_const_Constraint_System_t cs));

/*! \relates ppl_Constraint_System_tag \brief
  Assigns a copy of the constraint system \p src to \p dst.
  @satisfies PPL-SPEC-001534

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Constraint_System_from_Constraint_System
PPL_PROTO((ppl_Constraint_System_t dst, ppl_const_Constraint_System_t src));

/*! \relates ppl_Constraint_System_tag \brief
  Invalidates the handle \p cs: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001534

  \param cs
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Constraint_System PPL_PROTO((ppl_const_Constraint_System_t cs));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Functions that Do Not Modify the Constraint System */
/*@{*/

/*! \relates ppl_Constraint_System_tag \brief
  Writes to \p m the dimension of the vector space enclosing \p cs.
  @satisfies PPL-SPEC-001534

  \param cs
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_System_space_dimension
PPL_PROTO((ppl_const_Constraint_System_t cs, ppl_dimension_type* m));

/*! \relates ppl_Constraint_System_tag \brief
  Returns a positive integer if \p cs contains no (non-trivial) constraint;
  returns 0 otherwise.
  @satisfies PPL-SPEC-001534

  \param cs
  The borrowed handle to the input object.
  \return
  A positive integer if \p cs contains no (non-trivial) constraint; returns
  0 otherwise.
*/
int
ppl_Constraint_System_empty
PPL_PROTO((ppl_const_Constraint_System_t cs));

/*! \relates ppl_Constraint_System_tag \brief
  Returns a positive integer if \p cs contains any (non-trivial) strict
  inequality; returns 0 otherwise.
  @satisfies PPL-SPEC-001534

  \param cs
  The borrowed handle to the input object.
  \return
  A positive integer if \p cs contains any (non-trivial) strict inequality;
  returns 0 otherwise.
*/
int
ppl_Constraint_System_has_strict_inequalities
PPL_PROTO((ppl_const_Constraint_System_t cs));

/*! \relates ppl_Constraint_System_tag \brief
  Assigns to \p cit a const iterator "pointing" to the beginning of
  the constraint system \p cs.

  The iterator object must already have been constructed.  This function
  borrows from the system without extending its lifetime and does not
  invalidate other iterators; see \ref C_System_Iterators.
  @satisfies PPL-SPEC-001534

  \param cs
  The borrowed handle to the input object.
  \param cit
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_System_begin
PPL_PROTO((ppl_const_Constraint_System_t cs,
           ppl_Constraint_System_const_iterator_t cit));

/*! \relates ppl_Constraint_System_tag \brief
  Assigns to \p cit a const iterator "pointing" past the end of the
  constraint system \p cs.

  The iterator object must already have been constructed.  This function
  borrows from the system without extending its lifetime and does not
  invalidate other iterators; see \ref C_System_Iterators.
  @satisfies PPL-SPEC-001534

  \param cs
  The borrowed handle to the input object.
  \param cit
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_System_end
PPL_PROTO((ppl_const_Constraint_System_t cs,
           ppl_Constraint_System_const_iterator_t cit));

/*! \relates ppl_Constraint_System_tag \brief
  Returns a positive integer if \p cs is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p cs is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001534

  \param cs
  The borrowed handle to the input object.
  \return
  A positive integer if \p cs is well formed, i.e., if it satisfies all its
  implementation invariants; returns 0 and perhaps makes some noise if \p cs
  is broken. Useful for debugging purposes.
*/
int
ppl_Constraint_System_OK PPL_PROTO((ppl_const_Constraint_System_t cs));

/*@}*/ /* Functions that Do Not Modify the Constraint System */

/*! \brief \name Functions that May Modify the Constraint System */
/*@{*/

/*! \relates ppl_Constraint_System_tag \brief
  Removes all the constraints from the constraint system \p cs
  and sets its space dimension to 0.
  @satisfies PPL-SPEC-001534

  \param cs
  The constraint system operand.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_System_clear PPL_PROTO((ppl_Constraint_System_t cs));

/*! \relates ppl_Constraint_System_tag \brief
  Inserts a copy of the constraint \p c into \p cs; the space
  dimension is increased, if necessary.
  @satisfies PPL-SPEC-001534

  \param cs
  The constraint system operand.
  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_System_insert_Constraint PPL_PROTO((ppl_Constraint_System_t cs,
                                                   ppl_const_Constraint_t c));

/*@}*/ /* Functions that May Modify the Constraint System */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_Constraint_System_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_Constraint_System
PPL_PROTO((ppl_const_Constraint_System_t x));

/*! \relates ppl_Constraint_System_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_Constraint_System
PPL_PROTO((FILE* stream, ppl_const_Constraint_System_t x));

/*! \relates ppl_Constraint_System_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_Constraint_System
PPL_PROTO((char** strp, ppl_const_Constraint_System_t x));

/*! \relates ppl_Constraint_System_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_System_ascii_dump
PPL_PROTO((ppl_const_Constraint_System_t x, FILE* stream));

/*! \relates ppl_Constraint_System_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The constraint system operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_System_ascii_load
PPL_PROTO((ppl_Constraint_System_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */


/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Constraint_System_const_iterator_tag \brief
  Builds a new const iterator and writes a handle to it at address
  \p pcit.
  @satisfies PPL-SPEC-001538

  \param pcit
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Constraint_System_const_iterator
PPL_PROTO((ppl_Constraint_System_const_iterator_t* pcit));

/*! \relates ppl_Constraint_System_const_iterator_tag \brief
  Builds a const iterator that is a copy of \p cit; writes a
  handle for the newly created const iterator at address \p pcit.
  @satisfies PPL-SPEC-001538

  \param pcit
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param cit
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Constraint_System_const_iterator_from_Constraint_System_const_iterator
PPL_PROTO((ppl_Constraint_System_const_iterator_t* pcit,
           ppl_const_Constraint_System_const_iterator_t cit));

/*! \relates ppl_Constraint_System_const_iterator_tag \brief
  Assigns a copy of the const iterator \p src to \p dst.
  @satisfies PPL-SPEC-001538

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Constraint_System_const_iterator_from_Constraint_System_const_iterator
PPL_PROTO((ppl_Constraint_System_const_iterator_t dst,
           ppl_const_Constraint_System_const_iterator_t src));

/*! \relates ppl_Constraint_System_const_iterator_tag \brief
  Invalidates the handle \p cit: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001538

  \param cit
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Constraint_System_const_iterator
PPL_PROTO((ppl_const_Constraint_System_const_iterator_t cit));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Dereferencing, Incrementing and Equality Testing */
/*@{*/

/*! \relates ppl_Constraint_System_const_iterator_tag \brief
  Dereference \p cit writing a const handle to the resulting
  constraint at address \p pc.

  The iterator must refer to an element, not the end of the system.
  The result is borrowed from the system, is non-null on success and must
  not be modified or deleted.  Its lifetime follows the system and its
  owners, not the iterator object; see \ref C_System_Iterators.
  On failure, the output handle is unchanged.
  @satisfies PPL-SPEC-001538

  \param cit
  The borrowed handle to the input object.
  \param pc
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_System_const_iterator_dereference
PPL_PROTO((ppl_const_Constraint_System_const_iterator_t cit,
           ppl_const_Constraint_t* pc));

/*! \relates ppl_Constraint_System_const_iterator_tag \brief
  Increment \p cit so that it "points" to the next constraint.
  @satisfies PPL-SPEC-001538

  \param cit
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Constraint_System_const_iterator_increment
PPL_PROTO((ppl_Constraint_System_const_iterator_t cit));

/*! \relates ppl_Constraint_System_const_iterator_tag \brief
  Returns a positive integer if the iterators corresponding to \p x and
  \p y are equal; returns 0 if they are different.
  @satisfies PPL-SPEC-001538

  \param x
  The borrowed handle to the input object.
  \param y
  The borrowed handle to the input object.
  \return
  A positive integer if the iterators corresponding to \p x and \p y are
  equal; returns 0 if they are different.
*/
int
ppl_Constraint_System_const_iterator_equal_test
PPL_PROTO((ppl_const_Constraint_System_const_iterator_t x,
           ppl_const_Constraint_System_const_iterator_t y));

/*@}*/ /* Dereferencing, Incrementing and Equality Testing */


/*! \brief \ingroup Datatypes
  Describes the different kinds of generators.
*/
enum ppl_enum_Generator_Type {
  /*! The generator is a line. */
  PPL_GENERATOR_TYPE_LINE,
  /*! The generator is a ray. */
  PPL_GENERATOR_TYPE_RAY,
  /*! The generator is a point. */
  PPL_GENERATOR_TYPE_POINT,
  /*! The generator is a closure point. */
  PPL_GENERATOR_TYPE_CLOSURE_POINT
};

/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Generator_tag \brief
  Creates a new generator of direction \p le and type \p t.  If the
  generator to be created is a point or a closure point, the divisor
  \p d is applied to \p le.  For other types of generators \p d is
  simply disregarded.  A handle for the new generator is written at
  address \p pg.  The space dimension of the new generator is equal to
  the space dimension of \p le.
  @satisfies PPL-SPEC-001528

  \param pg
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param le
  The borrowed handle to the input object.
  \param t
  The geometric generator kind to construct.
  \param d
  The divisor interpreting the expression coefficients as rational
  coordinates.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Generator PPL_PROTO((ppl_Generator_t* pg,
                             ppl_const_Linear_Expression_t le,
                             enum ppl_enum_Generator_Type t,
                             ppl_const_Coefficient_t d));

/*! \relates ppl_Generator_tag \brief
  Creates the point that is the origin of the zero-dimensional space
  \f$\Rset^0\f$.  Writes a handle for the new generator at address
  \p pg.
  @satisfies PPL-SPEC-001528

  \param pg
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Generator_zero_dim_point PPL_PROTO((ppl_Generator_t* pg));

/*! \relates ppl_Generator_tag \brief
  Creates, as a closure point, the point that is the origin of the
  zero-dimensional space \f$\Rset^0\f$.  Writes a handle for the new
  generator at address \p pg.
  @satisfies PPL-SPEC-001528

  \param pg
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Generator_zero_dim_closure_point PPL_PROTO((ppl_Generator_t* pg));

/*! \relates ppl_Generator_tag \brief
  Builds a generator that is a copy of \p g; writes a handle
  for the newly created generator at address \p pg.
  @satisfies PPL-SPEC-001528

  \param pg
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param g
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Generator_from_Generator PPL_PROTO((ppl_Generator_t* pg,
                                            ppl_const_Generator_t g));

/*! \relates ppl_Generator_tag \brief
  Assigns a copy of the generator \p src to \p dst.
  @satisfies PPL-SPEC-001528

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Generator_from_Generator PPL_PROTO((ppl_Generator_t dst,
                                               ppl_const_Generator_t src));

/*! \relates ppl_Generator_tag \brief
  Invalidates the handle \p g: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001528

  \param g
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Generator PPL_PROTO((ppl_const_Generator_t g));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Functions that Do Not Modify the Generator */
/*@{*/

/*! \relates ppl_Generator_tag \brief
  Writes to \p m the space dimension of \p g.
  @satisfies PPL-SPEC-001529

  \param g
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_space_dimension PPL_PROTO((ppl_const_Generator_t g,
                                         ppl_dimension_type* m));

/*! \relates ppl_Generator_tag \brief
  Returns the type of generator \p g.
  @satisfies PPL-SPEC-001529

  \param g
  The borrowed handle to the input object.
  \return
  The type of generator \p g.
*/
int
ppl_Generator_type PPL_PROTO((ppl_const_Generator_t g));

/*! \relates ppl_Generator_tag \brief
  Copies into \p n the coefficient of variable \p var in generator \p g.
  @satisfies PPL-SPEC-001529

  \param g
  The borrowed handle to the input object.
  \param var
  The index of the selected space dimension.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_coefficient PPL_PROTO((ppl_const_Generator_t g,
                                     ppl_dimension_type var,
                                     ppl_Coefficient_t n));

/*! \relates ppl_Generator_tag \brief
  If \p g is a point or a closure point assigns its divisor to \p n.
  @satisfies PPL-SPEC-001529

  \param g
  The borrowed handle to the input object.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_divisor PPL_PROTO((ppl_const_Generator_t g,
                                 ppl_Coefficient_t n));

/*! \relates ppl_Generator_tag \brief
  Returns a positive integer if \p g is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p g is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001529

  \param g
  The borrowed handle to the input object.
  \return
  A positive integer if \p g is well formed, i.e., if it satisfies all its
  implementation invariants; returns 0 and perhaps makes some noise if \p g
  is broken. Useful for debugging purposes.
*/
int
ppl_Generator_OK PPL_PROTO((ppl_const_Generator_t g));

/*@}*/ /* Functions that Do Not Modify the Generator */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_Generator_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_Generator
PPL_PROTO((ppl_const_Generator_t x));

/*! \relates ppl_Generator_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_Generator
PPL_PROTO((FILE* stream, ppl_const_Generator_t x));

/*! \relates ppl_Generator_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_Generator
PPL_PROTO((char** strp, ppl_const_Generator_t x));

/*! \relates ppl_Generator_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_ascii_dump
PPL_PROTO((ppl_const_Generator_t x, FILE* stream));

/*! \relates ppl_Generator_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The generator operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_ascii_load
PPL_PROTO((ppl_Generator_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */


/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Generator_System_tag \brief
  Builds an empty system of generators and writes a handle to it at
  address \p pgs.
  @satisfies PPL-SPEC-001535

  \param pgs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Generator_System PPL_PROTO((ppl_Generator_System_t* pgs));

/*
  Creates the universe zero-dimensional system of generators (i.e.,
  containing the origin only).  Writes a handle to the new system at
  address \p pgs.
*/
/*! @satisfies PPL-SPEC-001535 */
int
ppl_new_Generator_System_zero_dim_univ
PPL_PROTO((ppl_Generator_System_t* pgs));

/*! \relates ppl_Generator_System_tag \brief
  Builds the singleton generator system containing only a copy of
  generator \p g; writes a handle for the newly created system at
  address \p pgs.
  @satisfies PPL-SPEC-001535

  \param pgs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param g
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Generator_System_from_Generator PPL_PROTO((ppl_Generator_System_t* pgs,
                                                   ppl_const_Generator_t g));

/*! \relates ppl_Generator_System_tag \brief
  Builds a generator system that is a copy of \p gs; writes a handle
  for the newly created system at address \p pgs.
  @satisfies PPL-SPEC-001535

  \param pgs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param gs
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Generator_System_from_Generator_System
PPL_PROTO((ppl_Generator_System_t* pgs, ppl_const_Generator_System_t gs));

/*! \relates ppl_Generator_System_tag \brief
  Assigns a copy of the generator system \p src to \p dst.
  @satisfies PPL-SPEC-001535

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Generator_System_from_Generator_System
PPL_PROTO((ppl_Generator_System_t dst, ppl_const_Generator_System_t src));

/*! \relates ppl_Generator_System_tag \brief
  Invalidates the handle \p gs: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001535

  \param gs
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Generator_System PPL_PROTO((ppl_const_Generator_System_t gs));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Functions that Do Not Modify the Generator System */
/*@{*/

/*! \relates ppl_Generator_System_tag \brief
  Writes to \p m the dimension of the vector space enclosing \p gs.
  @satisfies PPL-SPEC-001535

  \param gs
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_System_space_dimension
PPL_PROTO((ppl_const_Generator_System_t gs, ppl_dimension_type* m));

/*! \relates ppl_Generator_System_tag \brief
  Returns a positive integer if \p gs contains no generators;
  returns 0 otherwise.
  @satisfies PPL-SPEC-001535

  \param gs
  The borrowed handle to the input object.
  \return
  A positive integer if \p gs contains no generators; returns 0 otherwise.
*/
int
ppl_Generator_System_empty
PPL_PROTO((ppl_const_Generator_System_t gs));

/*! \relates ppl_Generator_System_tag \brief
  Assigns to \p git a const iterator "pointing" to the beginning of
  the generator system \p gs.

  The iterator object must already have been constructed.  This function
  borrows from the system without extending its lifetime and does not
  invalidate other iterators; see \ref C_System_Iterators.
  @satisfies PPL-SPEC-001535

  \param gs
  The borrowed handle to the input object.
  \param git
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_System_begin
PPL_PROTO((ppl_const_Generator_System_t gs,
           ppl_Generator_System_const_iterator_t git));

/*! \relates ppl_Generator_System_tag \brief
  Assigns to \p git a const iterator "pointing" past the end of the
  generator system \p gs.

  The iterator object must already have been constructed.  This function
  borrows from the system without extending its lifetime and does not
  invalidate other iterators; see \ref C_System_Iterators.
  @satisfies PPL-SPEC-001535

  \param gs
  The borrowed handle to the input object.
  \param git
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_System_end
PPL_PROTO((ppl_const_Generator_System_t gs,
           ppl_Generator_System_const_iterator_t git));

/*! \relates ppl_Generator_System_tag \brief
  Returns a positive integer if \p gs is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p gs is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001535

  \param gs
  The borrowed handle to the input object.
  \return
  A positive integer if \p gs is well formed, i.e., if it satisfies all its
  implementation invariants; returns 0 and perhaps makes some noise if \p gs
  is broken. Useful for debugging purposes.
*/
int
ppl_Generator_System_OK PPL_PROTO((ppl_const_Generator_System_t gs));

/*@}*/ /* Functions that Do Not Modify the Generator System */

/*! \brief \name Functions that May Modify the Generator System */
/*@{*/

/*! \relates ppl_Generator_System_tag \brief
  Removes all the generators from the generator system \p gs
  and sets its space dimension to 0.
  @satisfies PPL-SPEC-001535

  \param gs
  The generator system operand.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_System_clear PPL_PROTO((ppl_Generator_System_t gs));

/*! \relates ppl_Generator_System_tag \brief
  Inserts a copy of the generator \p g into \p gs; the space
  dimension is increased, if necessary.
  @satisfies PPL-SPEC-001535

  \param gs
  The generator system operand.
  \param g
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_System_insert_Generator PPL_PROTO((ppl_Generator_System_t gs,
                                                 ppl_const_Generator_t g));

/*@}*/ /* Functions that May Modify the Generator System */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_Generator_System_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_Generator_System
PPL_PROTO((ppl_const_Generator_System_t x));

/*! \relates ppl_Generator_System_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_Generator_System
PPL_PROTO((FILE* stream, ppl_const_Generator_System_t x));

/*! \relates ppl_Generator_System_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_Generator_System
PPL_PROTO((char** strp, ppl_const_Generator_System_t x));

/*! \relates ppl_Generator_System_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_System_ascii_dump
PPL_PROTO((ppl_const_Generator_System_t x, FILE* stream));

/*! \relates ppl_Generator_System_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The generator system operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_System_ascii_load
PPL_PROTO((ppl_Generator_System_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */


/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Generator_System_const_iterator_tag \brief
  Builds a new const iterator and writes a handle to it at address
  \p pgit.
  @satisfies PPL-SPEC-001538

  \param pgit
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Generator_System_const_iterator
PPL_PROTO((ppl_Generator_System_const_iterator_t* pgit));

/*! \relates ppl_Generator_System_const_iterator_tag \brief
  Builds a const iterator that is a copy of \p git; writes a
  handle for the newly created const iterator at address \p pgit.
  @satisfies PPL-SPEC-001538

  \param pgit
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param git
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Generator_System_const_iterator_from_Generator_System_const_iterator
PPL_PROTO((ppl_Generator_System_const_iterator_t* pgit,
           ppl_const_Generator_System_const_iterator_t git));

/*! \relates ppl_Generator_System_const_iterator_tag \brief
  Assigns a copy of the const iterator \p src to \p dst.
  @satisfies PPL-SPEC-001538

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Generator_System_const_iterator_from_Generator_System_const_iterator
PPL_PROTO((ppl_Generator_System_const_iterator_t dst,
           ppl_const_Generator_System_const_iterator_t src));

/*! \relates ppl_Generator_System_const_iterator_tag \brief
  Invalidates the handle \p git: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001538

  \param git
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Generator_System_const_iterator
PPL_PROTO((ppl_const_Generator_System_const_iterator_t git));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Dereferencing, Incrementing and Equality Testing */
/*@{*/

/*! \relates ppl_Generator_System_const_iterator_tag \brief
  Dereference \p git writing a const handle to the resulting
  generator at address \p pg.

  The iterator must refer to an element, not the end of the system.
  The result is borrowed from the system, is non-null on success and must
  not be modified or deleted.  Its lifetime follows the system and its
  owners, not the iterator object; see \ref C_System_Iterators.
  On failure, the output handle is unchanged.
  @satisfies PPL-SPEC-001538

  \param git
  The borrowed handle to the input object.
  \param pg
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_System_const_iterator_dereference
PPL_PROTO((ppl_const_Generator_System_const_iterator_t git,
           ppl_const_Generator_t* pg));

/*! \relates ppl_Generator_System_const_iterator_tag \brief
  Increment \p git so that it "points" to the next generator.
  @satisfies PPL-SPEC-001538

  \param git
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Generator_System_const_iterator_increment
PPL_PROTO((ppl_Generator_System_const_iterator_t git));

/*! \relates ppl_Generator_System_const_iterator_tag \brief
  Returns a positive integer if the iterators corresponding to \p x and
  \p y are equal; returns 0 if they are different.
  @satisfies PPL-SPEC-001538

  \param x
  The borrowed handle to the input object.
  \param y
  The borrowed handle to the input object.
  \return
  A positive integer if the iterators corresponding to \p x and \p y are
  equal; returns 0 if they are different.
*/
int
ppl_Generator_System_const_iterator_equal_test
PPL_PROTO((ppl_const_Generator_System_const_iterator_t x,
           ppl_const_Generator_System_const_iterator_t y));

/*@}*/ /* Dereferencing, Incrementing and Equality Testing */


/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Congruence_tag \brief
  Creates the new congruence \f$le = 0 \pmod{m}\f$ and writes a handle for
  it at address \p pc.  The space dimension of the new congruence is
  equal to the space dimension of \p le.
  @satisfies PPL-SPEC-001530

  \param pc
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param le
  The borrowed handle to the input object.
  \param m
  The modulus defining the congruence.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Congruence PPL_PROTO((ppl_Congruence_t* pc,
                              ppl_const_Linear_Expression_t le,
                              ppl_const_Coefficient_t m));

/*! \relates ppl_Congruence_tag \brief
  Creates the unsatisfiable (zero-dimension space) congruence
  \f$0 = 1 \pmod{0}\f$ and writes a handle for it at address \p pc.
  @satisfies PPL-SPEC-001530

  \param pc
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Congruence_zero_dim_false PPL_PROTO((ppl_Congruence_t* pc));

/*! \relates ppl_Congruence_tag \brief
  Creates the true (zero-dimension space) congruence \f$0 = 1 \pmod{1}\f$,
  also known as <EM>integrality congruence</EM>.
  A handle for the newly created congruence is written at address \p pc.
  @satisfies PPL-SPEC-001530

  \param pc
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Congruence_zero_dim_integrality PPL_PROTO((ppl_Congruence_t* pc));

/*! \relates ppl_Congruence_tag \brief
  Builds a congruence that is a copy of \p c; writes a handle
  for the newly created congruence at address \p pc.
  @satisfies PPL-SPEC-001530

  \param pc
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Congruence_from_Congruence PPL_PROTO((ppl_Congruence_t* pc,
                                              ppl_const_Congruence_t c));

/*! \relates ppl_Congruence_tag \brief
  Assigns a copy of the congruence \p src to \p dst.
  @satisfies PPL-SPEC-001530

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Congruence_from_Congruence PPL_PROTO((ppl_Congruence_t dst,
                                                 ppl_const_Congruence_t src));

/*! \relates ppl_Congruence_tag \brief
  Invalidates the handle \p c: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001530

  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Congruence PPL_PROTO((ppl_const_Congruence_t c));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Functions that Do Not Modify the Congruence */
/*@{*/

/*! \relates ppl_Congruence_tag \brief
  Writes to \p m the space dimension of \p c.
  @satisfies PPL-SPEC-001531

  \param c
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_space_dimension PPL_PROTO((ppl_const_Congruence_t c,
                                          ppl_dimension_type* m));

/*! \relates ppl_Congruence_tag \brief
  Copies into \p n the coefficient of variable \p var in
  congruence \p c.
  @satisfies PPL-SPEC-001531

  \param c
  The borrowed handle to the input object.
  \param var
  The index of the selected space dimension.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_coefficient PPL_PROTO((ppl_const_Congruence_t c,
                                      ppl_dimension_type var,
                                      ppl_Coefficient_t n));

/*! \relates ppl_Congruence_tag \brief
  Copies into \p n the inhomogeneous term of congruence \p c.
  @satisfies PPL-SPEC-001531

  \param c
  The borrowed handle to the input object.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_inhomogeneous_term PPL_PROTO((ppl_const_Congruence_t c,
                                             ppl_Coefficient_t n));

/*! \relates ppl_Congruence_tag \brief
  Copies into \p m the modulus of congruence \p c.
  @satisfies PPL-SPEC-001531

  \param c
  The borrowed handle to the input object.
  \param m
  The modulus defining the congruence.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_modulus PPL_PROTO((ppl_const_Congruence_t c,
                                  ppl_Coefficient_t m));

/*! \relates ppl_Congruence_tag \brief
  Returns a positive integer if \p c is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p c is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001531

  \param c
  The borrowed handle to the input object.
  \return
  A positive integer if \p c is well formed, i.e., if it satisfies all its
  implementation invariants; returns 0 and perhaps makes some noise if \p c
  is broken. Useful for debugging purposes.
*/
int
ppl_Congruence_OK PPL_PROTO((ppl_const_Congruence_t c));

/*@}*/ /* Functions that Do Not Modify the Congruence */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_Congruence_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_Congruence
PPL_PROTO((ppl_const_Congruence_t x));

/*! \relates ppl_Congruence_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_Congruence
PPL_PROTO((FILE* stream, ppl_const_Congruence_t x));

/*! \relates ppl_Congruence_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_Congruence
PPL_PROTO((char** strp, ppl_const_Congruence_t x));

/*! \relates ppl_Congruence_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_ascii_dump
PPL_PROTO((ppl_const_Congruence_t x, FILE* stream));

/*! \relates ppl_Congruence_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The congruence operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_ascii_load
PPL_PROTO((ppl_Congruence_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */


/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Congruence_System_tag \brief
  Builds an empty system of congruences and writes a handle to it at
  address \p pcs.
  @satisfies PPL-SPEC-001536

  \param pcs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Congruence_System PPL_PROTO((ppl_Congruence_System_t* pcs));

/*! \relates ppl_Congruence_System_tag \brief
  Builds a zero-dimensional, unsatisfiable congruence system and
  writes a handle to it at address \p pcs.
  @satisfies PPL-SPEC-001536

  \param pcs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Congruence_System_zero_dim_empty
PPL_PROTO((ppl_Congruence_System_t* pcs));

/*! \relates ppl_Congruence_System_tag \brief
  Builds the singleton congruence system containing only a copy of
  congruence \p c; writes a handle for the newly created system at
  address \p pcs.
  @satisfies PPL-SPEC-001536

  \param pcs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Congruence_System_from_Congruence
PPL_PROTO((ppl_Congruence_System_t* pcs, ppl_const_Congruence_t c));

/*! \relates ppl_Congruence_System_tag \brief
  Builds a congruence system that is a copy of \p cs; writes a handle
  for the newly created system at address \p pcs.
  @satisfies PPL-SPEC-001536

  \param pcs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param cs
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Congruence_System_from_Congruence_System
PPL_PROTO((ppl_Congruence_System_t* pcs, ppl_const_Congruence_System_t cs));

/*! \relates ppl_Congruence_System_tag \brief
  Assigns a copy of the congruence system \p src to \p dst.
  @satisfies PPL-SPEC-001536

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Congruence_System_from_Congruence_System
PPL_PROTO((ppl_Congruence_System_t dst, ppl_const_Congruence_System_t src));

/*! \relates ppl_Congruence_System_tag \brief
  Invalidates the handle \p cs: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001536

  \param cs
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Congruence_System PPL_PROTO((ppl_const_Congruence_System_t cs));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Functions that Do Not Modify the Congruence System */
/*@{*/

/*! \relates ppl_Congruence_System_tag \brief
  Writes to \p m the dimension of the vector space enclosing \p cs.
  @satisfies PPL-SPEC-001536

  \param cs
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_System_space_dimension
PPL_PROTO((ppl_const_Congruence_System_t cs, ppl_dimension_type* m));

/*! \relates ppl_Congruence_System_tag \brief
  Returns a positive integer if \p cs contains no (non-trivial) congruence;
  returns 0 otherwise.
  @satisfies PPL-SPEC-001536

  \param cs
  The borrowed handle to the input object.
  \return
  A positive integer if \p cs contains no (non-trivial) congruence; returns
  0 otherwise.
*/
int
ppl_Congruence_System_empty
PPL_PROTO((ppl_const_Congruence_System_t cs));

/*! \relates ppl_Congruence_System_tag \brief
  Assigns to \p cit a const iterator "pointing" to the beginning of
  the congruence system \p cs.

  The iterator object must already have been constructed.  This function
  borrows from the system without extending its lifetime and does not
  invalidate other iterators; see \ref C_System_Iterators.
  @satisfies PPL-SPEC-001536

  \param cs
  The borrowed handle to the input object.
  \param cit
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_System_begin
PPL_PROTO((ppl_const_Congruence_System_t cs,
           ppl_Congruence_System_const_iterator_t cit));

/*! \relates ppl_Congruence_System_tag \brief
  Assigns to \p cit a const iterator "pointing" past the end of the
  congruence system \p cs.

  The iterator object must already have been constructed.  This function
  borrows from the system without extending its lifetime and does not
  invalidate other iterators; see \ref C_System_Iterators.
  @satisfies PPL-SPEC-001536

  \param cs
  The borrowed handle to the input object.
  \param cit
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_System_end
PPL_PROTO((ppl_const_Congruence_System_t cs,
           ppl_Congruence_System_const_iterator_t cit));

/*! \relates ppl_Congruence_System_tag \brief
  Returns a positive integer if \p cs is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p cs is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001536

  \param cs
  The borrowed handle to the input object.
  \return
  A positive integer if \p cs is well formed, i.e., if it satisfies all its
  implementation invariants; returns 0 and perhaps makes some noise if \p cs
  is broken. Useful for debugging purposes.
*/
int
ppl_Congruence_System_OK PPL_PROTO((ppl_const_Congruence_System_t cs));

/*@}*/ /* Functions that Do Not Modify the Congruence System */

/*! \brief \name Functions that May Modify the Congruence System */
/*@{*/

/*! \relates ppl_Congruence_System_tag \brief
  Removes all the congruences from the congruence system \p cs
  and sets its space dimension to 0.
  @satisfies PPL-SPEC-001536

  \param cs
  The congruence system operand.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_System_clear PPL_PROTO((ppl_Congruence_System_t cs));

/*! \relates ppl_Congruence_System_tag \brief
  Inserts a copy of the congruence \p c into \p cs; the space
  dimension is increased, if necessary.
  @satisfies PPL-SPEC-001536

  \param cs
  The congruence system operand.
  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_System_insert_Congruence PPL_PROTO((ppl_Congruence_System_t cs,
                                                   ppl_const_Congruence_t c));

/*@}*/ /* Functions that May Modify the Congruence System */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_Congruence_System_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_Congruence_System
PPL_PROTO((ppl_const_Congruence_System_t x));

/*! \relates ppl_Congruence_System_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_Congruence_System
PPL_PROTO((FILE* stream, ppl_const_Congruence_System_t x));

/*! \relates ppl_Congruence_System_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_Congruence_System
PPL_PROTO((char** strp, ppl_const_Congruence_System_t x));

/*! \relates ppl_Congruence_System_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_System_ascii_dump
PPL_PROTO((ppl_const_Congruence_System_t x, FILE* stream));

/*! \relates ppl_Congruence_System_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The congruence system operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_System_ascii_load
PPL_PROTO((ppl_Congruence_System_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */


/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Congruence_System_const_iterator_tag \brief
  Builds a new const iterator and writes a handle to it at address
  \p pcit.
  @satisfies PPL-SPEC-001538

  \param pcit
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Congruence_System_const_iterator
PPL_PROTO((ppl_Congruence_System_const_iterator_t* pcit));

/*! \relates ppl_Congruence_System_const_iterator_tag \brief
  Builds a const iterator that is a copy of \p cit; writes a
  handle for the newly created const iterator at address \p pcit.
  @satisfies PPL-SPEC-001538

  \param pcit
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param cit
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Congruence_System_const_iterator_from_Congruence_System_const_iterator
PPL_PROTO((ppl_Congruence_System_const_iterator_t* pcit,
           ppl_const_Congruence_System_const_iterator_t cit));

/*! \relates ppl_Congruence_System_const_iterator_tag \brief
  Assigns a copy of the const iterator \p src to \p dst.
  @satisfies PPL-SPEC-001538

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Congruence_System_const_iterator_from_Congruence_System_const_iterator
PPL_PROTO((ppl_Congruence_System_const_iterator_t dst,
           ppl_const_Congruence_System_const_iterator_t src));

/*! \relates ppl_Congruence_System_const_iterator_tag \brief
  Invalidates the handle \p cit: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001538

  \param cit
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Congruence_System_const_iterator
PPL_PROTO((ppl_const_Congruence_System_const_iterator_t cit));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Dereferencing, Incrementing and Equality Testing */
/*@{*/

/*! \relates ppl_Congruence_System_const_iterator_tag \brief
  Dereference \p cit writing a const handle to the resulting
  congruence at address \p pc.

  The iterator must refer to an element, not the end of the system.
  The result is borrowed from the system, is non-null on success and must
  not be modified or deleted.  Its lifetime follows the system and its
  owners, not the iterator object; see \ref C_System_Iterators.
  On failure, the output handle is unchanged.
  @satisfies PPL-SPEC-001538

  \param cit
  The borrowed handle to the input object.
  \param pc
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_System_const_iterator_dereference
PPL_PROTO((ppl_const_Congruence_System_const_iterator_t cit,
           ppl_const_Congruence_t* pc));

/*! \relates ppl_Congruence_System_const_iterator_tag \brief
  Increment \p cit so that it "points" to the next congruence.
  @satisfies PPL-SPEC-001538

  \param cit
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Congruence_System_const_iterator_increment
PPL_PROTO((ppl_Congruence_System_const_iterator_t cit));

/*! \relates ppl_Congruence_System_const_iterator_tag \brief
  Returns a positive integer if the iterators corresponding to \p x and
  \p y are equal; returns 0 if they are different.
  @satisfies PPL-SPEC-001538

  \param x
  The borrowed handle to the input object.
  \param y
  The borrowed handle to the input object.
  \return
  A positive integer if the iterators corresponding to \p x and \p y are
  equal; returns 0 if they are different.
*/
int
ppl_Congruence_System_const_iterator_equal_test
PPL_PROTO((ppl_const_Congruence_System_const_iterator_t x,
           ppl_const_Congruence_System_const_iterator_t y));

/*@}*/ /* Dereferencing, Incrementing and Equality Testing */


/*! \brief \ingroup Datatypes
  Describes the different kinds of grid generators.
*/
enum ppl_enum_Grid_Generator_Type {
  /*! The grid generator is a line. */
  PPL_GRID_GENERATOR_TYPE_LINE,
  /*! The grid generator is a parameter. */
  PPL_GRID_GENERATOR_TYPE_PARAMETER,
  /*! The grid generator is a point. */
  PPL_GRID_GENERATOR_TYPE_POINT
};

/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Grid_Generator_tag \brief
  Creates a new grid generator of direction \p le and type \p t.  If the
  grid generator to be created is a point or a parameter, the divisor
  \p d is applied to \p le.  If it is a line, \p d is simply disregarded.
  A handle for the new grid generator is written at address \p pg.
  The space dimension of the new grid generator is equal to the space
  dimension of \p le.
  @satisfies PPL-SPEC-001532

  \param pg
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param le
  The borrowed handle to the input object.
  \param t
  The geometric generator kind to construct.
  \param d
  The divisor interpreting the expression coefficients as rational
  coordinates.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Grid_Generator PPL_PROTO((ppl_Grid_Generator_t* pg,
                                  ppl_const_Linear_Expression_t le,
                                  enum ppl_enum_Grid_Generator_Type t,
                                  ppl_const_Coefficient_t d));

/*! \relates ppl_Grid_Generator_tag \brief
  Creates the point that is the origin of the zero-dimensional space
  \f$\Rset^0\f$.  Writes a handle for the new grid generator at address
  \p pg.
  @satisfies PPL-SPEC-001532

  \param pg
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Grid_Generator_zero_dim_point PPL_PROTO((ppl_Grid_Generator_t* pg));

/*! \relates ppl_Grid_Generator_tag \brief
  Builds a grid generator that is a copy of \p g; writes a handle
  for the newly created grid generator at address \p pg.
  @satisfies PPL-SPEC-001532

  \param pg
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param g
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Grid_Generator_from_Grid_Generator
PPL_PROTO((ppl_Grid_Generator_t* pg, ppl_const_Grid_Generator_t g));

/*! \relates ppl_Grid_Generator_tag \brief
  Assigns a copy of the grid generator \p src to \p dst.
  @satisfies PPL-SPEC-001532

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Grid_Generator_from_Grid_Generator
PPL_PROTO((ppl_Grid_Generator_t dst,
           ppl_const_Grid_Generator_t src));

/*! \relates ppl_Grid_Generator_tag \brief
  Invalidates the handle \p g: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001532

  \param g
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Grid_Generator PPL_PROTO((ppl_const_Grid_Generator_t g));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Functions that Do Not Modify the Grid Generator */
/*@{*/

/*! \relates ppl_Grid_Generator_tag \brief
  Writes to \p m the space dimension of \p g.
  @satisfies PPL-SPEC-001533

  \param g
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_space_dimension PPL_PROTO((ppl_const_Grid_Generator_t g,
                                              ppl_dimension_type* m));

/*! \relates ppl_Grid_Generator_tag \brief
  Returns the type of grid generator \p g.
  @satisfies PPL-SPEC-001533

  \param g
  The borrowed handle to the input object.
  \return
  The type of grid generator \p g.
*/
int
ppl_Grid_Generator_type PPL_PROTO((ppl_const_Grid_Generator_t g));

/*! \relates ppl_Grid_Generator_tag \brief
  Copies into \p n the coefficient of variable \p var in
  grid generator \p g.
  @satisfies PPL-SPEC-001533

  \param g
  The borrowed handle to the input object.
  \param var
  The index of the selected space dimension.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_coefficient PPL_PROTO((ppl_const_Grid_Generator_t g,
                                          ppl_dimension_type var,
                                          ppl_Coefficient_t n));

/*! \relates ppl_Grid_Generator_tag \brief
  If \p g is a point or a parameter assigns its divisor to \p n.
  @satisfies PPL-SPEC-001533

  \param g
  The borrowed handle to the input object.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_divisor PPL_PROTO((ppl_const_Grid_Generator_t g,
                                      ppl_Coefficient_t n));

/*! \relates ppl_Grid_Generator_tag \brief
  Returns a positive integer if \p g is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p g is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001533

  \param g
  The borrowed handle to the input object.
  \return
  A positive integer if \p g is well formed, i.e., if it satisfies all its
  implementation invariants; returns 0 and perhaps makes some noise if \p g
  is broken. Useful for debugging purposes.
*/
int
ppl_Grid_Generator_OK PPL_PROTO((ppl_const_Grid_Generator_t g));

/*@}*/ /* Functions that Do Not Modify the Generator */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_Grid_Generator_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_Grid_Generator
PPL_PROTO((ppl_const_Grid_Generator_t x));

/*! \relates ppl_Grid_Generator_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_Grid_Generator
PPL_PROTO((FILE* stream, ppl_const_Grid_Generator_t x));

/*! \relates ppl_Grid_Generator_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_Grid_Generator
PPL_PROTO((char** strp, ppl_const_Grid_Generator_t x));

/*! \relates ppl_Grid_Generator_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_ascii_dump
PPL_PROTO((ppl_const_Grid_Generator_t x, FILE* stream));

/*! \relates ppl_Grid_Generator_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The grid generator operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_ascii_load
PPL_PROTO((ppl_Grid_Generator_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */


/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Grid_Generator_System_tag \brief
  Builds an empty system of grid generators and writes a handle to it at
  address \p pgs.
  @satisfies PPL-SPEC-001537

  \param pgs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Grid_Generator_System PPL_PROTO((ppl_Grid_Generator_System_t* pgs));

/*
  Creates the universe zero-dimensional system of grid generators (i.e.,
  containing the origin only).  Writes a handle to the new system at
  address \p pgs.
*/
/*! @satisfies PPL-SPEC-001537 */
int
ppl_new_Grid_Generator_System_zero_dim_univ
PPL_PROTO((ppl_Grid_Generator_System_t* pgs));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Builds the singleton grid generator system containing only a copy of
  generator \p g; writes a handle for the newly created system at
  address \p pgs.
  @satisfies PPL-SPEC-001537

  \param pgs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param g
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Grid_Generator_System_from_Grid_Generator
PPL_PROTO((ppl_Grid_Generator_System_t* pgs,
           ppl_const_Grid_Generator_t g));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Builds a grid generator system that is a copy of \p gs; writes a handle
  for the newly created system at address \p pgs.
  @satisfies PPL-SPEC-001537

  \param pgs
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param gs
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Grid_Generator_System_from_Grid_Generator_System
PPL_PROTO((ppl_Grid_Generator_System_t* pgs,
           ppl_const_Grid_Generator_System_t gs));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Assigns a copy of the grid generator system \p src to \p dst.
  @satisfies PPL-SPEC-001537

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Grid_Generator_System_from_Grid_Generator_System
PPL_PROTO((ppl_Grid_Generator_System_t dst,
           ppl_const_Grid_Generator_System_t src));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Invalidates the handle \p gs: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001537

  \param gs
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Grid_Generator_System
PPL_PROTO((ppl_const_Grid_Generator_System_t gs));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Functions that Do Not Modify the Grid Generator System */
/*@{*/

/*! \relates ppl_Grid_Generator_System_tag \brief
  Writes to \p m the dimension of the vector space enclosing \p gs.
  @satisfies PPL-SPEC-001537

  \param gs
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_System_space_dimension
PPL_PROTO((ppl_const_Grid_Generator_System_t gs, ppl_dimension_type* m));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Returns a positive integer if \p gs contains no generator;
  returns 0 otherwise.
  @satisfies PPL-SPEC-001537

  \param gs
  The borrowed handle to the input object.
  \return
  A positive integer if \p gs contains no generator; returns 0 otherwise.
*/
int
ppl_Grid_Generator_System_empty
PPL_PROTO((ppl_const_Grid_Generator_System_t gs));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Assigns to \p git a const iterator "pointing" to the beginning of
  the grid generator system \p gs.

  The iterator object must already have been constructed.  This function
  borrows from the system without extending its lifetime and does not
  invalidate other iterators; see \ref C_System_Iterators.
  @satisfies PPL-SPEC-001537

  \param gs
  The borrowed handle to the input object.
  \param git
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_System_begin
PPL_PROTO((ppl_const_Grid_Generator_System_t gs,
           ppl_Grid_Generator_System_const_iterator_t git));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Assigns to \p git a const iterator "pointing" past the end of the
  grid generator system \p gs.

  The iterator object must already have been constructed.  This function
  borrows from the system without extending its lifetime and does not
  invalidate other iterators; see \ref C_System_Iterators.
  @satisfies PPL-SPEC-001537

  \param gs
  The borrowed handle to the input object.
  \param git
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_System_end
PPL_PROTO((ppl_const_Grid_Generator_System_t gs,
           ppl_Grid_Generator_System_const_iterator_t git));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Returns a positive integer if \p gs is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p gs is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001537

  \param gs
  The borrowed handle to the input object.
  \return
  A positive integer if \p gs is well formed, i.e., if it satisfies all its
  implementation invariants; returns 0 and perhaps makes some noise if \p gs
  is broken. Useful for debugging purposes.
*/
int
ppl_Grid_Generator_System_OK PPL_PROTO((ppl_const_Grid_Generator_System_t gs));

/*@}*/ /* Functions that Do Not Modify the Grid Generator System */

/*! \brief \name Functions that May Modify the Grid Generator System */
/*@{*/

/*! \relates ppl_Grid_Generator_System_tag \brief
  Removes all the generators from the grid generator system \p gs
  and sets its space dimension to 0.
  @satisfies PPL-SPEC-001537

  \param gs
  The grid-generator system operand.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_System_clear PPL_PROTO((ppl_Grid_Generator_System_t gs));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Inserts a copy of the grid generator \p g into \p gs; the space
  dimension is increased, if necessary.
  @satisfies PPL-SPEC-001537

  \param gs
  The grid-generator system operand.
  \param g
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_System_insert_Grid_Generator
PPL_PROTO((ppl_Grid_Generator_System_t gs,
           ppl_const_Grid_Generator_t g));

/*@}*/ /* Functions that May Modify the Grid Generator System */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_Grid_Generator_System_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_Grid_Generator_System
PPL_PROTO((ppl_const_Grid_Generator_System_t x));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_Grid_Generator_System
PPL_PROTO((FILE* stream, ppl_const_Grid_Generator_System_t x));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_Grid_Generator_System
PPL_PROTO((char** strp, ppl_const_Grid_Generator_System_t x));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_System_ascii_dump
PPL_PROTO((ppl_const_Grid_Generator_System_t x, FILE* stream));

/*! \relates ppl_Grid_Generator_System_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The grid-generator system operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_System_ascii_load
PPL_PROTO((ppl_Grid_Generator_System_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */


/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Grid_Generator_System_const_iterator_tag \brief
  Builds a new const iterator and writes a handle to it at address
  \p pgit.
  @satisfies PPL-SPEC-001538

  \param pgit
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Grid_Generator_System_const_iterator
PPL_PROTO((ppl_Grid_Generator_System_const_iterator_t* pgit));

/*! \relates ppl_Grid_Generator_System_const_iterator_tag \brief
  Builds a const iterator that is a copy of \p git; writes a
  handle for the newly created const iterator at address \p pgit.
  @satisfies PPL-SPEC-001538

  \param pgit
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param git
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Grid_Generator_System_const_iterator_from_Grid_Generator_System_const_iterator
PPL_PROTO((ppl_Grid_Generator_System_const_iterator_t* pgit,
           ppl_const_Grid_Generator_System_const_iterator_t git));

/*! \relates ppl_Grid_Generator_System_const_iterator_tag \brief
  Assigns a copy of the const iterator \p src to \p dst.
  @satisfies PPL-SPEC-001538

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Grid_Generator_System_const_iterator_from_Grid_Generator_System_const_iterator
PPL_PROTO((ppl_Grid_Generator_System_const_iterator_t dst,
           ppl_const_Grid_Generator_System_const_iterator_t src));

/*! \relates ppl_Grid_Generator_System_const_iterator_tag \brief
  Invalidates the handle \p git: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001538

  \param git
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Grid_Generator_System_const_iterator
PPL_PROTO((ppl_const_Grid_Generator_System_const_iterator_t git));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Dereferencing, Incrementing and Equality Testing */
/*@{*/

/*! \relates ppl_Grid_Generator_System_const_iterator_tag \brief
  Dereference \p git writing a const handle to the resulting
  grid generator at address \p pg.

  The iterator must refer to an element, not the end of the system.
  The result is borrowed from the system, is non-null on success and must
  not be modified or deleted.  Its lifetime follows the system and its
  owners, not the iterator object; see \ref C_System_Iterators.
  On failure, the output handle is unchanged.
  @satisfies PPL-SPEC-001538

  \param git
  The borrowed handle to the input object.
  \param pg
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_System_const_iterator_dereference
PPL_PROTO((ppl_const_Grid_Generator_System_const_iterator_t git,
           ppl_const_Grid_Generator_t* pg));

/*! \relates ppl_Grid_Generator_System_const_iterator_tag \brief
  Increment \p git so that it "points" to the next grid generator.
  @satisfies PPL-SPEC-001538

  \param git
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Grid_Generator_System_const_iterator_increment
PPL_PROTO((ppl_Grid_Generator_System_const_iterator_t git));

/*! \relates ppl_Grid_Generator_System_const_iterator_tag \brief
  Returns a positive integer if the iterators corresponding to \p x and
  \p y are equal; returns 0 if they are different.
  @satisfies PPL-SPEC-001538

  \param x
  The borrowed handle to the input object.
  \param y
  The borrowed handle to the input object.
  \return
  A positive integer if the iterators corresponding to \p x and \p y are
  equal; returns 0 if they are different.
*/
int
ppl_Grid_Generator_System_const_iterator_equal_test
PPL_PROTO((ppl_const_Grid_Generator_System_const_iterator_t x,
           ppl_const_Grid_Generator_System_const_iterator_t y));

/*@}*/ /* Dereferencing, Incrementing and Equality Testing */


/*! \brief \ingroup Datatypes
  Code of the worst-case polynomial complexity class.
  @satisfies PPL-SPEC-001517
*/
extern unsigned int PPL_COMPLEXITY_CLASS_POLYNOMIAL;

/*! \brief \ingroup Datatypes
  Code of the worst-case exponential but typically polynomial
  complexity class.
  @satisfies PPL-SPEC-001517
*/
extern unsigned int PPL_COMPLEXITY_CLASS_SIMPLEX;

/*! \brief \ingroup Datatypes
  Code of the universal complexity class.
  @satisfies PPL-SPEC-001517
*/
extern unsigned int PPL_COMPLEXITY_CLASS_ANY;

/*! \brief \ingroup Datatypes
  Individual bit saying that the polyhedron and the set of points
  satisfying the constraint are disjoint.
  @satisfies PPL-SPEC-001517
*/
extern unsigned int PPL_POLY_CON_RELATION_IS_DISJOINT;

/*! \brief \ingroup Datatypes
  Individual bit saying that the polyhedron intersects the set of
  points satisfying the constraint, but it is not included in it.
  @satisfies PPL-SPEC-001517
*/
extern unsigned int PPL_POLY_CON_RELATION_STRICTLY_INTERSECTS;

/*! \brief \ingroup Datatypes
  Individual bit saying that the polyhedron is included in the set of
  points satisfying the constraint.
  @satisfies PPL-SPEC-001517
*/
extern unsigned int PPL_POLY_CON_RELATION_IS_INCLUDED;

/*! \brief \ingroup Datatypes
  Individual bit saying that the polyhedron is included in the set of
  points saturating the constraint.
  @satisfies PPL-SPEC-001517
*/
extern unsigned int PPL_POLY_CON_RELATION_SATURATES;

/*! \brief \ingroup Datatypes
  Individual bit saying that adding the generator would not change the
  polyhedron.
  @satisfies PPL-SPEC-001517
*/
extern unsigned int PPL_POLY_GEN_RELATION_SUBSUMES;


/*! \brief \ingroup Datatypes
  Widths of bounded integer types.
*/
enum ppl_enum_Bounded_Integer_Type_Width {
  /*! \hideinitializer 8 bits. */
  PPL_BITS_8 = 8,
  /*! \hideinitializer 16 bits. */
  PPL_BITS_16 = 16,
  /*! \hideinitializer 32 bits. */
  PPL_BITS_32 = 32,
  /*! \hideinitializer 64 bits. */
  PPL_BITS_64 = 64,
  /*! \hideinitializer 128 bits. */
  PPL_BITS_128 = 128
};

/*! \brief \ingroup Datatypes
  Representation of bounded integer types.
*/
enum ppl_enum_Bounded_Integer_Type_Representation {
  /*! Unsigned binary. */
  PPL_UNSIGNED,
  /*! \brief
    Signed binary where negative values are represented by the two's
    complement of the absolute value.
  */
  PPL_SIGNED_2_COMPLEMENT
};

/*! \brief \ingroup Datatypes
  Overflow behavior of bounded integer types.
*/
enum ppl_enum_Bounded_Integer_Type_Overflow {
  /*! \brief
    On overflow, wrapping takes place.

    This means that, for a \f$w\f$-bit bounded integer, the computation
    happens modulo \f$2^w\f$.
  */
  PPL_OVERFLOW_WRAPS,

  /*! \brief
    On overflow, the result is undefined.

    This simply means that the result of the operation resulting in an
    overflow can take any value.

    \note
    Even though something more serious can happen in the system
    being analyzed ---due to, e.g., C's undefined behavior---, here we
    are only concerned with the results of arithmetic operations.
    It is the responsibility of the analyzer to ensure that other
    manifestations of undefined behavior are conservatively approximated.
  */
  PPL_OVERFLOW_UNDEFINED,

  /*! \brief
    Overflow is impossible.

    This is for the analysis of languages where overflow is trapped
    before it affects the state, for which, thus, any indication that
    an overflow may have affected the state is necessarily due to
    the imprecision of the analysis.
  */
  PPL_OVERFLOW_IMPOSSIBLE
};

/*! \brief \name Symbolic Constants */
/*@{*/

/*! \relates ppl_MIP_Problem_tag \brief
  Code of the "maximization" optimization mode.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_OPTIMIZATION_MODE_MAXIMIZATION;

/*! \relates ppl_MIP_Problem_tag \brief
  Code of the "minimization" optimization mode.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_OPTIMIZATION_MODE_MINIMIZATION;

/*! \relates ppl_MIP_Problem_tag \brief
  Code of the "unfeasible MIP problem" status.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_MIP_PROBLEM_STATUS_UNFEASIBLE;

/*! \relates ppl_MIP_Problem_tag \brief
  Code of the "unbounded MIP problem" status.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_MIP_PROBLEM_STATUS_UNBOUNDED;

/*! \relates ppl_MIP_Problem_tag \brief
  Code of the "optimized MIP problem" status.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_MIP_PROBLEM_STATUS_OPTIMIZED;

/*! \relates ppl_MIP_Problem_tag \brief
  Code for the MIP problem's "pricing" control parameter name.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_MIP_PROBLEM_CONTROL_PARAMETER_NAME_PRICING;

/*! \relates ppl_MIP_Problem_tag \brief
  Code of MIP problem's "textbook" pricing method.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_MIP_PROBLEM_CONTROL_PARAMETER_PRICING_TEXTBOOK;

/*! \relates ppl_MIP_Problem_tag \brief
  Code of MIP problem's "exact steepest-edge" pricing method.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_MIP_PROBLEM_CONTROL_PARAMETER_PRICING_STEEPEST_EDGE_EXACT;

/*! \relates ppl_MIP_Problem_tag \brief
  Code of MIP problem's "float steepest-edge" pricing method.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_MIP_PROBLEM_CONTROL_PARAMETER_PRICING_STEEPEST_EDGE_FLOAT;



/*! \relates ppl_PIP_Problem_tag \brief
  Code of the "unfeasible PIP problem" status.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_PIP_PROBLEM_STATUS_UNFEASIBLE;

/*! \relates ppl_PIP_Problem_tag \brief
  Code of the "optimized PIP problem" status.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_PIP_PROBLEM_STATUS_OPTIMIZED;

/*! \relates ppl_PIP_Problem_tag \brief
  Code for the PIP problem's "cutting strategy" control parameter name.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_PIP_PROBLEM_CONTROL_PARAMETER_NAME_CUTTING_STRATEGY;

/*! \relates ppl_PIP_Problem_tag \brief
  Code for the PIP problem's "pivot row strategy" control parameter name.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_PIP_PROBLEM_CONTROL_PARAMETER_NAME_PIVOT_ROW_STRATEGY;

/*! \relates ppl_PIP_Problem_tag \brief
  Code of PIP problem's "first" cutting strategy.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_PIP_PROBLEM_CONTROL_PARAMETER_CUTTING_STRATEGY_FIRST;

/*! \relates ppl_PIP_Problem_tag \brief
  Code of PIP problem's "deepest" cutting strategy.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_PIP_PROBLEM_CONTROL_PARAMETER_CUTTING_STRATEGY_DEEPEST;

/*! \relates ppl_PIP_Problem_tag \brief
  Code of PIP problem's "all" cutting strategy.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_PIP_PROBLEM_CONTROL_PARAMETER_CUTTING_STRATEGY_ALL;

/*! \relates ppl_PIP_Problem_tag \brief
  Code of PIP problem's "first" pivot row strategy.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_PIP_PROBLEM_CONTROL_PARAMETER_PIVOT_ROW_STRATEGY_FIRST;

/*! \relates ppl_PIP_Problem_tag \brief
  Code of PIP problem's "max column" pivot row strategy.
  @satisfies PPL-SPEC-001517
*/
extern int PPL_PIP_PROBLEM_CONTROL_PARAMETER_PIVOT_ROW_STRATEGY_MAX_COLUMN;

/*@}*/ /* Symbolic Constants */

/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_MIP_Problem_tag \brief
  Builds a trivial MIP problem of dimension \p d and writes a
  handle to it at address \p pmip.
  @satisfies PPL-SPEC-001539

  \param pmip
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param d
  The requested space dimension.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_MIP_Problem_from_space_dimension PPL_PROTO((ppl_MIP_Problem_t* pmip,
                                                    ppl_dimension_type d));

/*! \relates ppl_MIP_Problem_tag \brief
  Builds a MIP problem of space dimension \p d having feasible region \p cs,
  objective function \p le and optimization mode \p m; writes a handle to
  it at address \p pmip.

  No coordinates are declared integer by this constructor, so any strict
  rows in \p cs must be constant. For nonconstant strict constraints, use
  the construction and declaration order in \ref C_MIP_Strict_Constraints.
  @satisfies PPL-SPEC-001539

  \param pmip
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param d
  The requested space dimension.
  \param cs
  The borrowed handle to the input object.
  \param le
  The borrowed handle to the input object.
  \param m
  The optimization mode, minimization or maximization.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_MIP_Problem PPL_PROTO((ppl_MIP_Problem_t* pmip,
                               ppl_dimension_type d,
                               ppl_const_Constraint_System_t cs,
                               ppl_const_Linear_Expression_t le,
                               int m));

/*! \relates ppl_MIP_Problem_tag \brief
  Builds a MIP problem that is a copy of \p mip; writes a handle
  for the newly created system at address \p pmip.
  @satisfies PPL-SPEC-001539

  \param pmip
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param mip
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_MIP_Problem_from_MIP_Problem
PPL_PROTO((ppl_MIP_Problem_t* pmip, ppl_const_MIP_Problem_t mip));

/*! \relates ppl_MIP_Problem_tag \brief
  Assigns a copy of the MIP problem \p src to \p dst.
  @satisfies PPL-SPEC-001539

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_MIP_Problem_from_MIP_Problem
PPL_PROTO((ppl_MIP_Problem_t dst, ppl_const_MIP_Problem_t src));

/*! \relates ppl_MIP_Problem_tag \brief
  Invalidates the handle \p mip: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001539

  \param mip
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_MIP_Problem PPL_PROTO((ppl_const_MIP_Problem_t mip));

/*@}*/ /* Constructors, Assignment and Destructor for MIP_Problem */

/*! \brief \name Functions that Do Not Modify the MIP_Problem */
/*@{*/

/*! \relates ppl_MIP_Problem_tag \brief
  Writes to \p m the dimension of the vector space enclosing \p mip.
  @satisfies PPL-SPEC-001540

  \param mip
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_space_dimension
PPL_PROTO((ppl_const_MIP_Problem_t mip, ppl_dimension_type* m));

/*! \relates ppl_MIP_Problem_tag \brief
  Writes to \p m the number of integer space dimensions of \p mip.
  @satisfies PPL-SPEC-001540

  \param mip
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_number_of_integer_space_dimensions
PPL_PROTO((ppl_const_MIP_Problem_t mip, ppl_dimension_type* m));

/*! \relates ppl_MIP_Problem_tag \brief
  Writes in the first positions of the array \p ds all the integer space
  dimensions of problem \p mip. If the array is not big enough to hold
  all of the integer space dimensions, the behavior is undefined.
  @satisfies PPL-SPEC-001540

  \param mip
  The borrowed handle to the input object.
  \param ds
  The array of selected space-dimension indices.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_integer_space_dimensions
PPL_PROTO((ppl_const_MIP_Problem_t mip, ppl_dimension_type ds[]));

/*! \relates ppl_MIP_Problem_tag \brief
  Writes to \p m the number of constraints defining
  the feasible region of \p mip.
  @satisfies PPL-SPEC-001540

  \param mip
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_number_of_constraints PPL_PROTO((ppl_const_MIP_Problem_t mip,
                                                 ppl_dimension_type* m));

/*! \relates ppl_MIP_Problem_tag \brief
  Writes at address \p pc a const handle to the \p i-th constraint
  defining the feasible region of the MIP problem \p mip.

  For an admitted strict inequality, this is the stored integer-equivalent
  closed row.

  The index must be smaller than the number of constraints in \p mip.
  The non-null result is borrowed from \p mip and must not be modified
  or deleted; see \ref C_MIP_Borrowed_Handles for invalidation rules.
  On failure, \p *pc is unchanged.
  @satisfies PPL-SPEC-001540

  \param mip
  The borrowed handle to the input object.
  \param i
  The index of the selected element or space dimension.
  \param pc
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_constraint_at_index PPL_PROTO((ppl_const_MIP_Problem_t mip,
                                               ppl_dimension_type i,
                                               ppl_const_Constraint_t* pc));

/*! \relates ppl_MIP_Problem_tag \brief
  Writes a const handle to the linear expression defining the
  objective function of the MIP problem \p mip at address \p ple.

  The non-null result is borrowed from \p mip and must not be modified
  or deleted; see \ref C_MIP_Borrowed_Handles for invalidation rules.
  On failure, \p *ple is unchanged.
  @satisfies PPL-SPEC-001540

  \param mip
  The borrowed handle to the input object.
  \param ple
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_objective_function
PPL_PROTO((ppl_const_MIP_Problem_t mip, ppl_const_Linear_Expression_t* ple));

/*! \relates ppl_MIP_Problem_tag \brief
  Returns the optimization mode of the MIP problem \p mip.
  @satisfies PPL-SPEC-001540

  \param mip
  The borrowed handle to the input object.
  \return
  The optimization mode of the MIP problem \p mip.
*/
int
ppl_MIP_Problem_optimization_mode PPL_PROTO((ppl_const_MIP_Problem_t mip));

/*! \relates ppl_MIP_Problem_tag \brief
  Returns a positive integer if \p mip is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p mip is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001543

  \param mip
  The borrowed handle to the input object.
  \return
  A positive integer if \p mip is well formed, i.e., if it satisfies all its
  implementation invariants; returns 0 and perhaps makes some noise if \p
  mip is broken. Useful for debugging purposes.
*/
int
ppl_MIP_Problem_OK PPL_PROTO((ppl_const_MIP_Problem_t mip));

/*@}*/ /* Functions that Do Not Modify the MIP_Problem */

/*! \brief \name Functions that May Modify the MIP_Problem */
/*@{*/

/*! \relates ppl_MIP_Problem_tag \brief
  Resets the MIP problem to be a trivial problem of space dimension 0.
  @satisfies PPL-SPEC-001541

  \param mip
  The mixed-integer programming problem to solve.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_clear PPL_PROTO((ppl_MIP_Problem_t mip));

/*! \relates ppl_MIP_Problem_tag \brief
  Adds \p d new dimensions to the space enclosing the MIP problem \p mip
  and to \p mip itself.
  @satisfies PPL-SPEC-001541

  \param mip
  The mixed-integer programming problem to solve.
  \param d
  The requested space dimension.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_add_space_dimensions_and_embed
PPL_PROTO((ppl_MIP_Problem_t mip, ppl_dimension_type d));

/*! \relates ppl_MIP_Problem_tag \brief
  Sets the space dimensions that are specified in first \p n positions
  of the array \p ds to be integer dimensions of problem \p mip.
  The presence of duplicates in \p ds is a waste but an innocuous one.
  Declare these dimensions before inserting strict inequalities that depend
  on them; see \ref C_MIP_Strict_Constraints.
  @satisfies PPL-SPEC-001541

  \param mip
  The mixed-integer programming problem to solve.
  \param ds
  The array of selected space-dimension indices.
  \param n
  The number of elements or space dimensions selected by the operation.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_add_to_integer_space_dimensions
PPL_PROTO((ppl_MIP_Problem_t mip, ppl_dimension_type ds[], size_t n));

/*! \relates ppl_MIP_Problem_tag \brief
  Modifies the feasible region of the MIP problem \p mip by adding a copy
  of the constraint \p c.
  A strict inequality must satisfy the integer-support condition in
  \ref C_MIP_Strict_Constraints and is stored in equivalent closed form.
  A strict row depending on a continuous coordinate is rejected as an
  invalid argument. The input constraint is preserved.
  @satisfies PPL-SPEC-001541

  \param mip
  The mixed-integer programming problem to solve.
  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_add_constraint PPL_PROTO((ppl_MIP_Problem_t mip,
                                          ppl_const_Constraint_t c));

/*! \relates ppl_MIP_Problem_tag \brief
  Modifies the feasible region of the MIP problem \p mip by adding a copy
  of the constraints in \p cs.
  Every strict inequality must satisfy the integer-support condition in
  \ref C_MIP_Strict_Constraints and is stored in equivalent closed form.
  A strict row depending on a continuous coordinate is rejected as an
  invalid argument. The input constraint system is preserved.
  @satisfies PPL-SPEC-001541

  \param mip
  The mixed-integer programming problem to solve.
  \param cs
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_add_constraints PPL_PROTO((ppl_MIP_Problem_t mip,
                                           ppl_const_Constraint_System_t cs));

/*! \relates ppl_MIP_Problem_tag \brief
  Sets the objective function of the MIP problem \p mip to a copy of \p le.
  @satisfies PPL-SPEC-001541

  \param mip
  The mixed-integer programming problem to solve.
  \param le
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_set_objective_function
PPL_PROTO((ppl_MIP_Problem_t mip, ppl_const_Linear_Expression_t le));

/*! \relates ppl_MIP_Problem_tag \brief
  Sets the optimization mode of the MIP problem \p mip to \p mode.
  @satisfies PPL-SPEC-001541

  \param mip
  The mixed-integer programming problem to solve.
  \param mode
  The operation or rounding mode to select.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_set_optimization_mode PPL_PROTO((ppl_MIP_Problem_t mip,
                                                 int mode));

/*@}*/ /* Functions that May Modify the MIP_Problem */

/*! \brief \name Computing the Solution of the MIP_Problem */
/*@{*/

/*! \relates ppl_MIP_Problem_tag \brief
  Returns a positive integer if \p mip is satisfiable; returns 0 otherwise.
  @satisfies PPL-SPEC-001542

  \param mip
  The borrowed handle to the input object.
  \return
  A positive integer if \p mip is satisfiable; returns 0 otherwise.
*/
int
ppl_MIP_Problem_is_satisfiable PPL_PROTO((ppl_const_MIP_Problem_t mip));

/*! Tests exact strict mixed-integer feasibility in an explicit ambient space.
  Inputs are preserved. Returns 1/0 for feasible/infeasible and a negative
  error code for invalid dimensions or native exceptions.
  @satisfies PPL-SPEC-001669

  \param dimension
  The dimension of the enclosing vector space.
  \param cs
  The borrowed handle to the input object.
  \param integers
  The dimensions whose coordinates must be integer.
  \param n
  The number of elements or space dimensions selected by the operation.
  \return
  Tests exact strict mixed-integer feasibility in an explicit ambient space.
  Inputs are preserved. Returns 1/0 for feasible/infeasible and a negative
  error code for invalid dimensions or native exceptions.
*/
int
ppl_is_mixed_integer_satisfiable
PPL_PROTO((ppl_dimension_type dimension, ppl_const_Constraint_System_t cs,
           const ppl_dimension_type integers[], size_t n));

/*! \relates ppl_MIP_Problem_tag \brief
  Solves the MIP problem \p mip, returning an exit status.

  \return
  <CODE>PPL_MIP_PROBLEM_STATUS_UNFEASIBLE</CODE> if the MIP problem
  is not satisfiable;
  <CODE>PPL_MIP_PROBLEM_STATUS_UNBOUNDED</CODE> if the MIP problem
  is satisfiable but there is no finite bound to the value of
  the objective function;
  <CODE>PPL_MIP_PROBLEM_STATUS_OPTIMIZED</CODE> if the MIP problem
  admits an optimal solution.
  @satisfies PPL-SPEC-001542

  \param mip
  The borrowed handle to the input object.
*/
int
ppl_MIP_Problem_solve PPL_PROTO((ppl_const_MIP_Problem_t mip));

/*! \relates ppl_MIP_Problem_tag \brief
  Evaluates the objective function of \p mip on point \p g.

  \param mip
  The MIP problem defining the objective function;

  \param g
  The generator on which the objective function will be evaluated;

  \param num
  Will be assigned the numerator of the objective function value;

  \param den
  Will be assigned the denominator of the objective function value;
  @satisfies PPL-SPEC-001542

  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_evaluate_objective_function
PPL_PROTO((ppl_const_MIP_Problem_t mip, ppl_const_Generator_t g,
           ppl_Coefficient_t num, ppl_Coefficient_t den));

/*! \relates ppl_MIP_Problem_tag \brief
  Writes a const handle to a feasible point for the MIP problem \p mip
  at address \p pg.

  The non-null result is borrowed from \p mip and must not be modified
  or deleted.  Further solution-computing calls may invalidate it, even
  if \p mip is const; see \ref C_MIP_Borrowed_Handles.
  If no feasible point exists, an error is returned.
  On failure, \p *pg is unchanged.
  @satisfies PPL-SPEC-001542

  \param mip
  The borrowed handle to the input object.
  \param pg
  Writable address for the borrowed point handle.
  \return
  Zero on success or a negative error code on failure.
*/
int
ppl_MIP_Problem_feasible_point PPL_PROTO((ppl_const_MIP_Problem_t mip,
                                          ppl_const_Generator_t* pg));

/*! \relates ppl_MIP_Problem_tag \brief
  Writes a const handle to an optimizing point for the MIP problem \p mip
  at address \p pg.

  The non-null result is borrowed from \p mip and must not be modified
  or deleted.  Further solution-computing calls may invalidate it, even
  if \p mip is const; see \ref C_MIP_Borrowed_Handles.
  If no optimizing point exists, an error is returned.
  On failure, \p *pg is unchanged.
  @satisfies PPL-SPEC-001542

  \param mip
  The borrowed handle to the input object.
  \param pg
  Writable address for the borrowed point handle.
  \return
  Zero on success or a negative error code on failure.
*/
int
ppl_MIP_Problem_optimizing_point PPL_PROTO((ppl_const_MIP_Problem_t mip,
                                            ppl_const_Generator_t* pg));

/*! \relates ppl_MIP_Problem_tag \brief
  Returns the optimal value for \p mip.

  \param mip
  The MIP problem;

  \param num
  Will be assigned the numerator of the optimal value;

  \param den
  Will be assigned the denominator of the optimal value.
  @satisfies PPL-SPEC-001542

  \return
  Zero on success or a negative error code on failure.
*/
int
ppl_MIP_Problem_optimal_value
PPL_PROTO((ppl_const_MIP_Problem_t mip,
           ppl_Coefficient_t num, ppl_Coefficient_t den));

/*@}*/ /* Computing the Solution of the MIP_Problem */

/*! \brief \name Querying/Setting Control Parameters */
/*@{*/

/*! \relates ppl_MIP_Problem_tag \brief
  Returns the value of control parameter \p name in problem \p mip.
  @satisfies PPL-SPEC-001543

  \param mip
  The borrowed handle to the input object.
  \param name
  The name used in the diagnostic or textual representation.
  \return
  The value of control parameter \p name in problem \p mip.
*/
int
ppl_MIP_Problem_get_control_parameter
PPL_PROTO((ppl_const_MIP_Problem_t mip, int name));

/*! \relates ppl_MIP_Problem_tag \brief
  Sets control parameter \p value in problem \p mip.
  @satisfies PPL-SPEC-001543

  \param mip
  The mixed-integer programming problem to solve.
  \param value
  The value to assign or inspect.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_set_control_parameter
PPL_PROTO((ppl_MIP_Problem_t mip, int value));

/*! \relates ppl_MIP_Problem_tag \brief
  Writes into \p *sz the size in bytes of the memory occupied by \p mip.
  @satisfies PPL-SPEC-001543

  \param mip
  The borrowed handle to the input object.
  \param sz
  Receives the value computed by the operation.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_total_memory_in_bytes
PPL_PROTO((ppl_const_MIP_Problem_t mip, size_t* sz));

/*! \relates ppl_MIP_Problem_tag \brief
  Writes into \p *sz the size in bytes of the memory managed by \p mip.
  @satisfies PPL-SPEC-001543

  \param mip
  The borrowed handle to the input object.
  \param sz
  Receives the value computed by the operation.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_external_memory_in_bytes
PPL_PROTO((ppl_const_MIP_Problem_t mip, size_t* sz));

/*@}*/ /* Querying/Setting Control Parameters */


/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_PIP_Problem_tag \brief
  Builds a trivial PIP problem of dimension \p d and writes a
  handle to it at address \p ppip.
  @satisfies PPL-SPEC-001544

  \param ppip
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param d
  The requested space dimension.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_PIP_Problem_from_space_dimension PPL_PROTO((ppl_PIP_Problem_t* ppip,
                                                    ppl_dimension_type d));

/*! \relates ppl_PIP_Problem_tag \brief
  Builds a PIP problem that is a copy of \p pip; writes a handle
  for the newly created problem at address \p ppip.
  @satisfies PPL-SPEC-001544

  \param ppip
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param pip
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_PIP_Problem_from_PIP_Problem
PPL_PROTO((ppl_PIP_Problem_t* ppip, ppl_const_PIP_Problem_t pip));

/*! \relates ppl_PIP_Problem_tag \brief
  Assigns a copy of the PIP problem \p src to \p dst.
  @satisfies PPL-SPEC-001544

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_PIP_Problem_from_PIP_Problem
PPL_PROTO((ppl_PIP_Problem_t dst, ppl_const_PIP_Problem_t src));

/*! \relates ppl_PIP_Problem_tag \brief
  Builds a PIP problem having space dimension \p d from the sequence
  of constraints in the range \f$[\mathrm{first}, \mathrm{last})\f$;
  the \p n dimensions whose indices occur in \p ds are interpreted as
  parameters.
  @satisfies PPL-SPEC-001544

  \param ppip
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param d
  The requested space dimension.
  \param first
  The iterator at the beginning of the input range.
  \param last
  The past-the-end iterator of the input range.
  \param n
  The number of elements or space dimensions selected by the operation.
  \param ds
  The array of selected space-dimension indices.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_PIP_Problem_from_constraints
PPL_PROTO((ppl_PIP_Problem_t* ppip,
           ppl_dimension_type d,
           ppl_Constraint_System_const_iterator_t first,
           ppl_Constraint_System_const_iterator_t last,
           size_t n,
           ppl_dimension_type ds[]));

/*! \relates ppl_PIP_Problem_tag \brief
  Invalidates the handle \p pip: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001544

  \param pip
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_PIP_Problem PPL_PROTO((ppl_const_PIP_Problem_t pip));

/*@}*/ /* Constructors, Assignment and Destructor for PIP_Problem */

/*! \brief \name Functions that Do Not Modify the PIP_Problem */
/*@{*/

/*! \relates ppl_PIP_Problem_tag \brief
  Writes to \p m the dimension of the vector space enclosing \p pip.

  The vector space dimensions includes both the problem variables
  and the problem parameters, but they do not include the artificial
  parameters.
  @satisfies PPL-SPEC-001545

  \param pip
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_space_dimension
PPL_PROTO((ppl_const_PIP_Problem_t pip, ppl_dimension_type* m));

/*! \relates ppl_PIP_Problem_tag \brief
  Writes to \p m the number of parameter space dimensions of \p pip.
  @satisfies PPL-SPEC-001545

  \param pip
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_number_of_parameter_space_dimensions
PPL_PROTO((ppl_const_PIP_Problem_t pip, ppl_dimension_type* m));

/*! \relates ppl_PIP_Problem_tag \brief
  Writes in the first positions of the array \p ds all the parameter space
  dimensions of problem \p pip. If the array is not big enough to hold
  all of the parameter space dimensions, the behavior is undefined.
  @satisfies PPL-SPEC-001545

  \param pip
  The borrowed handle to the input object.
  \param ds
  The array of selected space-dimension indices.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_parameter_space_dimensions
PPL_PROTO((ppl_const_PIP_Problem_t pip, ppl_dimension_type ds[]));

/*! \relates ppl_PIP_Problem_tag \brief
  Writes into \p *pd the big parameter dimension of PIP problem \p pip.
  @satisfies PPL-SPEC-001548

  \param pip
  The borrowed handle to the input object.
  \param pd
  Receives the requested value or borrowed object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_get_big_parameter_dimension
PPL_PROTO((ppl_const_PIP_Problem_t pip, ppl_dimension_type* pd));

/*! \relates ppl_PIP_Problem_tag \brief
  Writes to \p m the number of constraints defining
  the feasible region of \p pip.
  @satisfies PPL-SPEC-001545

  \param pip
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_number_of_constraints PPL_PROTO((ppl_const_PIP_Problem_t pip,
                                                 ppl_dimension_type* m));

/*! \relates ppl_PIP_Problem_tag \brief
  Writes at address \p pc a const handle to the \p i-th constraint
  defining the feasible region of the PIP problem \p pip.

  The index must be smaller than the number of constraints in \p pip.
  The non-null result is borrowed from \p pip and must not be modified
  or deleted; see \ref C_PIP_Borrowed_Handles for invalidation rules.
  On failure, \p *pc is unchanged.
  @satisfies PPL-SPEC-001545

  \param pip
  The borrowed handle to the input object.
  \param i
  The index of the selected element or space dimension.
  \param pc
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_constraint_at_index PPL_PROTO((ppl_const_PIP_Problem_t pip,
                                               ppl_dimension_type i,
                                               ppl_const_Constraint_t* pc));

/*! \relates ppl_PIP_Problem_tag \brief
  Writes into \p *sz the size in bytes of the memory occupied by \p pip.
  @satisfies PPL-SPEC-001548

  \param pip
  The borrowed handle to the input object.
  \param sz
  Receives the value computed by the operation.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_total_memory_in_bytes
PPL_PROTO((ppl_const_PIP_Problem_t pip, size_t* sz));

/*! \relates ppl_PIP_Problem_tag \brief
  Writes into \p *sz the size in bytes of the memory managed by \p pip.
  @satisfies PPL-SPEC-001548

  \param pip
  The borrowed handle to the input object.
  \param sz
  Receives the value computed by the operation.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_external_memory_in_bytes
PPL_PROTO((ppl_const_PIP_Problem_t pip, size_t* sz));

/*! \relates ppl_PIP_Problem_tag \brief
  Returns a positive integer if \p pip is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p pip is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001548

  \param pip
  The borrowed handle to the input object.
  \return
  A positive integer if \p pip is well formed, i.e., if it satisfies all its
  implementation invariants; returns 0 and perhaps makes some noise if \p
  pip is broken. Useful for debugging purposes.
*/
int
ppl_PIP_Problem_OK PPL_PROTO((ppl_const_PIP_Problem_t pip));

/*@}*/ /* Functions that Do Not Modify the PIP_Problem */

/*! \brief \name Functions that May Modify the PIP_Problem */
/*@{*/

/*! \relates ppl_PIP_Problem_tag \brief
  Resets the PIP problem to be a trivial problem of space dimension 0.
  @satisfies PPL-SPEC-001546

  \param pip
  The parametric integer programming problem owning the state.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_clear PPL_PROTO((ppl_PIP_Problem_t pip));

/*! \relates ppl_PIP_Problem_tag \brief
  Adds <CODE>pip_vars + pip_params</CODE> new space dimensions
  and embeds the PIP problem \p pip in the new vector space.

  \param pip
  The PIP problem to be embedded in the new vector space.

  \param pip_vars
  The number of space dimensions to add that are interpreted as
  PIP problem variables (i.e., non parameters). These are added
  \e before adding the \p pip_params parameters.

  \param pip_params
  The number of space dimensions to add that are interpreted as
  PIP problem parameters. These are added \e after having added the
  \p pip_vars problem variables.

  The new space dimensions will be those having the highest indexes
  in the new PIP problem; they are initially unconstrained.
  @satisfies PPL-SPEC-001546

  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_add_space_dimensions_and_embed
PPL_PROTO((ppl_PIP_Problem_t pip,
           ppl_dimension_type pip_vars,
           ppl_dimension_type pip_params));

/*! \relates ppl_PIP_Problem_tag \brief
  Sets the space dimensions that are specified in first \p n positions
  of the array \p ds to be parameter dimensions of problem \p pip.
  The presence of duplicates in \p ds is a waste but an innocuous one.
  @satisfies PPL-SPEC-001546

  \param pip
  The parametric integer programming problem owning the state.
  \param ds
  The array of selected space-dimension indices.
  \param n
  The number of elements or space dimensions selected by the operation.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_add_to_parameter_space_dimensions
PPL_PROTO((ppl_PIP_Problem_t pip, ppl_dimension_type ds[], size_t n));

/*! \relates ppl_PIP_Problem_tag \brief
  Sets the big parameter dimension of PIP problem \p pip to \p d.

  The native solver treats this parameter as arbitrarily large. A finite
  substitution into a returned tree must satisfy the initial context and
  the sign assumptions made using the big parameter. An infeasible status
  under those assumptions can coexist with a feasible finite substitution
  outside them.
  @satisfies PPL-SPEC-001548

  \param pip
  The parametric integer programming problem owning the state.
  \param d
  The requested space dimension.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_set_big_parameter_dimension
PPL_PROTO((ppl_PIP_Problem_t pip, ppl_dimension_type d));

/*! \relates ppl_PIP_Problem_tag \brief
  Modifies the feasible region of the PIP problem \p pip by adding a copy
  of the constraint \p c.
  @satisfies PPL-SPEC-001546

  \param pip
  The parametric integer programming problem owning the state.
  \param c
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_add_constraint PPL_PROTO((ppl_PIP_Problem_t pip,
                                          ppl_const_Constraint_t c));

/*! \relates ppl_PIP_Problem_tag \brief
  Modifies the feasible region of the PIP problem \p pip by adding a copy
  of the constraints in \p cs.
  @satisfies PPL-SPEC-001546

  \param pip
  The parametric integer programming problem owning the state.
  \param cs
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_add_constraints PPL_PROTO((ppl_PIP_Problem_t pip,
                                           ppl_const_Constraint_System_t cs));

/*@}*/ /* Functions that May Modify the PIP_Problem */

/*! \brief \name Computing and Printing the Solution of the PIP_Problem */
/*@{*/

/*! \relates ppl_PIP_Problem_tag \brief
  Tests feasibility in the selected mode, including any big-parameter
  sign assumptions.
  @satisfies PPL-SPEC-001547

  \param pip
  The borrowed handle to the input object.
  \return
  A positive integer for the optimized status, zero for the infeasible
  status, or a negative error code on failure.
*/
int
ppl_PIP_Problem_is_satisfiable PPL_PROTO((ppl_const_PIP_Problem_t pip));

/*! \relates ppl_PIP_Problem_tag \brief
  Solves the PIP problem \p pip in the selected mode.

  \return
  <CODE>PPL_PIP_PROBLEM_STATUS_UNFEASIBLE</CODE> for infeasibility in
  the selected mode, <CODE>PPL_PIP_PROBLEM_STATUS_OPTIMIZED</CODE>
  when the solver produces an optimal solution tree, or a negative
  error code on failure.
  @satisfies PPL-SPEC-001547

  \param pip
  The borrowed handle to the input object.
*/
int
ppl_PIP_Problem_solve PPL_PROTO((ppl_const_PIP_Problem_t pip));

/*! \relates ppl_PIP_Problem_tag \brief
  Writes to \p pip_tree a solution for \p pip, if it exists.

  Writes a null handle for the infeasible status in the selected mode.
  A non-null result is borrowed from \p pip. Neither it nor any part
  of its tree may be modified or deleted.  Traversal is permitted while the tree remains
  valid; see \ref C_PIP_Borrowed_Handles for invalidation rules.
  On failure, \p *pip_tree is unchanged.
  @satisfies PPL-SPEC-001547

  \param pip
  The borrowed handle to the input object.
  \param pip_tree
  Writable address for the borrowed solution-tree handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_solution PPL_PROTO((ppl_const_PIP_Problem_t pip,
                                    ppl_const_PIP_Tree_Node_t* pip_tree));

/*! \relates ppl_PIP_Problem_tag \brief
  Writes to \p pip_tree an optimizing solution for \p pip, if it exists.

  Writes a null handle for the infeasible status in the selected mode.
  A non-null result is borrowed from \p pip. Neither it nor any part
  of its tree may be modified or deleted.  Traversal is permitted while the tree remains
  valid; see \ref C_PIP_Borrowed_Handles for invalidation rules.
  On failure, \p *pip_tree is unchanged.
  @satisfies PPL-SPEC-001547

  \param pip
  The borrowed handle to the input object.
  \param pip_tree
  Writable address for the borrowed solution-tree handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_optimizing_solution
PPL_PROTO((ppl_const_PIP_Problem_t pip,
           ppl_const_PIP_Tree_Node_t* pip_tree));

/*@}*/ /* Computing the Solution of the PIP_Problem */

/*! \brief \name Querying/Setting Control Parameters */
/*@{*/

/*! \relates ppl_PIP_Problem_tag \brief
  Returns the value of control parameter \p name in problem \p pip.
  @satisfies PPL-SPEC-001548

  \param pip
  The borrowed handle to the input object.
  \param name
  The name used in the diagnostic or textual representation.
  \return
  The value of control parameter \p name in problem \p pip.
*/
int
ppl_PIP_Problem_get_control_parameter
PPL_PROTO((ppl_const_PIP_Problem_t pip, int name));

/*! \relates ppl_PIP_Problem_tag \brief
  Sets control parameter \p value in problem \p pip.
  @satisfies PPL-SPEC-001548

  \param pip
  The parametric integer programming problem owning the state.
  \param value
  The value to assign or inspect.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_set_control_parameter
PPL_PROTO((ppl_PIP_Problem_t pip, int value));

/*@}*/ /* Querying/Setting Control Parameters */


/*! \relates ppl_PIP_Tree_Node_tag \brief
  Writes to \p dpip_tree the solution node if \p spip_tree is
  a solution node, and 0 otherwise.

  The input must be non-null.  A non-null output aliases the input node
  and is borrowed from the same PIP problem, without extending its
  lifetime; see \ref C_PIP_Borrowed_Handles.  This conversion does not
  invalidate other borrowed tree handles.  On failure, \p *dpip_tree
  is unchanged.
  @satisfies PPL-SPEC-001549

  \param spip_tree
  The borrowed handle to the input object.
  \param dpip_tree
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Tree_Node_as_solution
PPL_PROTO((ppl_const_PIP_Tree_Node_t spip_tree,
           ppl_const_PIP_Solution_Node_t* dpip_tree));

/*! \relates ppl_PIP_Tree_Node_tag \brief
  Writes to \p dpip_tree the decision node if \p spip_tree
  is a decision node, and 0 otherwise.

  The input must be non-null.  A non-null output aliases the input node
  and is borrowed from the same PIP problem, without extending its
  lifetime; see \ref C_PIP_Borrowed_Handles.  This conversion does not
  invalidate other borrowed tree handles.  On failure, \p *dpip_tree
  is unchanged.
  @satisfies PPL-SPEC-001549

  \param spip_tree
  The borrowed handle to the input object.
  \param dpip_tree
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Tree_Node_as_decision
PPL_PROTO((ppl_const_PIP_Tree_Node_t spip_tree,
           ppl_const_PIP_Decision_Node_t* dpip_tree));

/*! \relates ppl_PIP_Tree_Node_tag \brief
  Writes to \p pcs the local system of parameter constraints
  at the pip tree node \p pip_tree.

  The non-null result is borrowed from \p pip_tree and ultimately from
  its PIP problem.  It must not be modified or deleted; read-only
  inspection and iteration are permitted.  See \ref C_PIP_Borrowed_Handles
  for invalidation rules.  On failure, \p *pcs is unchanged.
  @satisfies PPL-SPEC-001549

  \param pip_tree
  The borrowed handle to the input object.
  \param pcs
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Tree_Node_get_constraints
PPL_PROTO((ppl_const_PIP_Tree_Node_t pip_tree,
           ppl_const_Constraint_System_t* pcs));

/*! \relates ppl_PIP_Tree_Node_tag \brief
  Returns a positive integer if \p pip_tree is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p pip_tree is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001549

  \param pip
  The borrowed handle to the input object.
  \return
  A positive integer if \p pip_tree is well formed, i.e., if it satisfies
  all its implementation invariants; returns 0 and perhaps makes some noise
  if \p pip_tree is broken. Useful for debugging purposes.
*/
int
ppl_PIP_Tree_Node_OK PPL_PROTO((ppl_const_PIP_Tree_Node_t pip));

/*! \relates ppl_PIP_Tree_Node_tag \brief
  Writes to \p m the number of elements in the artificial parameter sequence
  in the pip tree node \p pip_tree.
  @satisfies PPL-SPEC-001551

  \param pip_tree
  The borrowed handle to the input object.
  \param m
  The number of space dimensions to add.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Tree_Node_number_of_artificials
PPL_PROTO((ppl_const_PIP_Tree_Node_t pip_tree,
           ppl_dimension_type* m));

/*! \relates ppl_PIP_Tree_Node_tag \brief
  Assigns to \p pit a const iterator "pointing" to the beginning of
  the artificial parameter sequence in the pip tree node \p pip_tree.

  The iterator object must already have been constructed.  Its position
  borrows from \p pip_tree without extending its lifetime.  Obtaining
  begin/end iterators does not invalidate other tree views or iterators;
  see \ref C_PIP_Borrowed_Handles and \ref C_System_Iterators.
  @satisfies PPL-SPEC-001551

  \param pip_tree
  The borrowed handle to the input object.
  \param pit
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Tree_Node_begin
PPL_PROTO((ppl_const_PIP_Tree_Node_t pip_tree,
           ppl_Artificial_Parameter_Sequence_const_iterator_t pit));

/*! \relates ppl_PIP_Tree_Node_tag \brief
  Assigns to \p pit a const iterator "pointing" to the end of
  the artificial parameter sequence in the pip tree node \p pip_tree.

  The iterator object must already have been constructed.  Its position
  borrows from \p pip_tree without extending its lifetime.  Obtaining
  begin/end iterators does not invalidate other tree views or iterators;
  see \ref C_PIP_Borrowed_Handles and \ref C_System_Iterators.
  @satisfies PPL-SPEC-001551

  \param pip_tree
  The borrowed handle to the input object.
  \param pit
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Tree_Node_end
PPL_PROTO((ppl_const_PIP_Tree_Node_t pip_tree,
           ppl_Artificial_Parameter_Sequence_const_iterator_t pit));

/*! \relates ppl_PIP_Solution_Node_tag \brief
  Returns a positive integer if \p pip_sol is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p pip_sol is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001549

  \param pip_sol
  The borrowed handle to the input object.
  \return
  A positive integer if \p pip_sol is well formed, i.e., if it satisfies all
  its implementation invariants; returns 0 and perhaps makes some noise if
  \p pip_sol is broken. Useful for debugging purposes.
*/
int
ppl_PIP_Solution_Node_OK(ppl_const_PIP_Solution_Node_t pip_sol);

/*! \relates ppl_PIP_Solution_Node_tag \brief
  Writes to \p le a const pointer to the parametric expression of the values
  of variable \p var in solution node \p pip_sol.

  The linear expression assigned to \p le will only refer to
  (problem or artificial) parameters.

  \param pip_sol
  The solution tree node.

  \param var
  The variable which is queried about.

  \param le
  The returned expression for variable \p var.

  \return PPL_ERROR_INVALID_ARGUMENT
  Returned if \p var is dimension-incompatible with \p *this
  or if \p var is a problem parameter.

  The non-null result is borrowed from \p pip_sol and ultimately from
  its PIP problem, and must not be modified or deleted.  Other read-only
  tree queries, including parametric-value queries for other variables,
  do not invalidate it; see \ref C_PIP_Borrowed_Handles.
  On failure, \p *le is unchanged.
  @satisfies PPL-SPEC-001549
*/
int
ppl_PIP_Solution_Node_get_parametric_values
PPL_PROTO((ppl_const_PIP_Solution_Node_t pip_sol,
           ppl_dimension_type var,
           ppl_const_Linear_Expression_t* le));

/*! \relates ppl_PIP_Decision_Node_tag \brief
  Returns a positive integer if \p pip_dec is well formed, i.e., if it
  satisfies all its implementation invariants; returns 0 and perhaps
  makes some noise if \p pip_dec is broken.  Useful for debugging purposes.
  @satisfies PPL-SPEC-001549

  \param pip_dec
  The borrowed handle to the input object.
  \return
  A positive integer if \p pip_dec is well formed, i.e., if it satisfies all
  its implementation invariants; returns 0 and perhaps makes some noise if
  \p pip_dec is broken. Useful for debugging purposes.
*/
int
ppl_PIP_Decision_Node_OK(ppl_const_PIP_Decision_Node_t pip_dec);

/*! \relates ppl_PIP_Decision_Node_tag \brief
  Writes to \p pip_tree a const pointer to either the true branch
  (if \p b is not zero) or the false branch (if \p b is zero) of \p pip_dec.

  Writes a null handle if the branch is absent.  A non-null result is
  borrowed from the same PIP problem as \p pip_dec, and must not be
  modified or deleted.  This access does not invalidate other tree
  views; see \ref C_PIP_Borrowed_Handles.  On failure, \p *pip_tree
  is unchanged.
  @satisfies PPL-SPEC-001549

  \param pip_dec
  The borrowed handle to the input object.
  \param b
  Nonzero to select the true branch; zero to select the false branch.
  \param pip_tree
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Decision_Node_get_child_node
PPL_PROTO((ppl_const_PIP_Decision_Node_t pip_dec,
           int b,
           ppl_const_PIP_Tree_Node_t* pip_tree));

/*! \relates ppl_Artificial_Parameter_tag \brief
  Copies into \p le the linear expression in artificial parameter \p ap.
  @satisfies PPL-SPEC-001550

  \param ap
  The borrowed handle to the input object.
  \param le
  The linear-expression handle updated by the operation.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Artificial_Parameter_get_Linear_Expression
PPL_PROTO((ppl_const_Artificial_Parameter_t ap,
           ppl_Linear_Expression_t le));

/*! \relates ppl_Artificial_Parameter_tag \brief
  Copies into \p n the coefficient of variable \p var in
  the artificial parameter \p ap.
  @satisfies PPL-SPEC-001550

  \param ap
  The borrowed handle to the input object.
  \param var
  The index of the selected space dimension.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Artificial_Parameter_coefficient
PPL_PROTO((ppl_const_Artificial_Parameter_t ap,
           ppl_dimension_type var,
           ppl_Coefficient_t n));

/*! \relates ppl_Artificial_Parameter_tag \brief
  Copies into \p n the inhomogeneous term of the artificial
  parameter \p ap.
  @satisfies PPL-SPEC-001550

  \param ap
  The borrowed handle to the input object.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Artificial_Parameter_inhomogeneous_term
PPL_PROTO((ppl_const_Artificial_Parameter_t ap,
           ppl_Coefficient_t n));

/*! \relates ppl_Artificial_Parameter_tag \brief
  Copies into \p n the denominator in artificial parameter \p ap.
  @satisfies PPL-SPEC-001550

  \param ap
  The borrowed handle to the input object.
  \param n
  The coefficient handle receiving the requested value.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Artificial_Parameter_denominator
PPL_PROTO((ppl_const_Artificial_Parameter_t ap,
           ppl_Coefficient_t n));

/*! \brief \name Constructors, Assignment and Destructor */
/*@{*/

/*! \relates ppl_Artificial_Parameter_Sequence_const_iterator_tag \brief
  Builds a new const iterator and writes a handle to it at address
  \p papit.
  @satisfies PPL-SPEC-001551

  \param papit
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Artificial_Parameter_Sequence_const_iterator
PPL_PROTO((ppl_Artificial_Parameter_Sequence_const_iterator_t* papit));

/*! \relates ppl_Artificial_Parameter_Sequence_const_iterator_tag \brief
  Builds a const iterator that is a copy of \p apit; writes a
  handle for the newly created const iterator at address \p papit.
  @satisfies PPL-SPEC-001551

  \param papit
  Receives the newly allocated object handle; release it with the matching
  deletion function.
  \param apit
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_new_Artificial_Parameter_Sequence_const_iterator_from_Artificial_Parameter_Sequence_const_iterator
PPL_PROTO((ppl_Artificial_Parameter_Sequence_const_iterator_t* papit,
           ppl_const_Artificial_Parameter_Sequence_const_iterator_t apit));

/*! \relates ppl_Artificial_Parameter_Sequence_const_iterator_tag \brief
  Assigns a copy of the const iterator \p src to \p dst.
  @satisfies PPL-SPEC-001551

  \param dst
  The destination object handle.
  \param src
  The source object handle.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_assign_Artificial_Parameter_Sequence_const_iterator_from_Artificial_Parameter_Sequence_const_iterator
PPL_PROTO((ppl_Artificial_Parameter_Sequence_const_iterator_t dst,
           ppl_const_Artificial_Parameter_Sequence_const_iterator_t src));

/*! \relates ppl_Artificial_Parameter_Sequence_const_iterator_tag \brief
  Invalidates the handle \p apit: this makes sure the corresponding
  resources will eventually be released.
  @satisfies PPL-SPEC-001551

  \param apit
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_delete_Artificial_Parameter_Sequence_const_iterator
PPL_PROTO((ppl_const_Artificial_Parameter_Sequence_const_iterator_t apit));

/*@}*/ /* Constructors, Assignment and Destructor */

/*! \brief \name Dereferencing, Incrementing and Equality Testing */
/*@{*/

/*! \relates ppl_Artificial_Parameter_Sequence_const_iterator_tag \brief
  Dereference \p apit writing a const handle to the resulting
  artificial parameter at address \p pap.

  The iterator must refer to an element, not the end of the sequence.
  The non-null result is borrowed from the node's artificial-parameter
  sequence and ultimately from its PIP problem; it must not be modified
  or deleted.  Its lifetime does not depend on the iterator object;
  see \ref C_PIP_Borrowed_Handles and \ref C_System_Iterators.
  On failure, \p *pap is unchanged.
  @satisfies PPL-SPEC-001551

  \param apit
  The borrowed handle to the input object.
  \param pap
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Artificial_Parameter_Sequence_const_iterator_dereference
PPL_PROTO((ppl_const_Artificial_Parameter_Sequence_const_iterator_t apit,
           ppl_const_Artificial_Parameter_t* pap));

/*! \relates ppl_Artificial_Parameter_Sequence_const_iterator_tag \brief
  Increment \p apit so that it "points" to the next artificial parameter.
  @satisfies PPL-SPEC-001551

  \param apit
  The iterator handle selecting the current element.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Artificial_Parameter_Sequence_const_iterator_increment
PPL_PROTO((ppl_Artificial_Parameter_Sequence_const_iterator_t apit));

/*! \relates ppl_Artificial_Parameter_Sequence_const_iterator_tag \brief
  Returns a positive integer if the iterators corresponding to \p x and
  \p y are equal; returns 0 if they are different.
  @satisfies PPL-SPEC-001551

  \param x
  The borrowed handle to the input object.
  \param y
  The borrowed handle to the input object.
  \return
  A positive integer if the iterators corresponding to \p x and \p y are
  equal; returns 0 if they are different.
*/
int
ppl_Artificial_Parameter_Sequence_const_iterator_equal_test
PPL_PROTO((ppl_const_Artificial_Parameter_Sequence_const_iterator_t x,
           ppl_const_Artificial_Parameter_Sequence_const_iterator_t y));

/*@}*/ /* Dereferencing, Incrementing and Equality Testing */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_MIP_Problem_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_MIP_Problem
PPL_PROTO((ppl_const_MIP_Problem_t x));

/*! \relates ppl_MIP_Problem_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_MIP_Problem
PPL_PROTO((FILE* stream, ppl_const_MIP_Problem_t x));

/*! \relates ppl_MIP_Problem_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_MIP_Problem
PPL_PROTO((char** strp, ppl_const_MIP_Problem_t x));

/*! \relates ppl_MIP_Problem_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_ascii_dump
PPL_PROTO((ppl_const_MIP_Problem_t x, FILE* stream));

/*! \relates ppl_MIP_Problem_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The mixed-integer programming problem operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_MIP_Problem_ascii_load
PPL_PROTO((ppl_MIP_Problem_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_PIP_Problem_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_PIP_Problem
PPL_PROTO((ppl_const_PIP_Problem_t x));

/*! \relates ppl_PIP_Problem_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_PIP_Problem
PPL_PROTO((FILE* stream, ppl_const_PIP_Problem_t x));

/*! \relates ppl_PIP_Problem_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_PIP_Problem
PPL_PROTO((char** strp, ppl_const_PIP_Problem_t x));

/*! \relates ppl_PIP_Problem_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_ascii_dump
PPL_PROTO((ppl_const_PIP_Problem_t x, FILE* stream));

/*! \relates ppl_PIP_Problem_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The parametric integer programming problem operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Problem_ascii_load
PPL_PROTO((ppl_PIP_Problem_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_PIP_Tree_Node_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_PIP_Tree_Node
PPL_PROTO((ppl_const_PIP_Tree_Node_t x));

/*! \relates ppl_PIP_Tree_Node_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_PIP_Tree_Node
PPL_PROTO((FILE* stream, ppl_const_PIP_Tree_Node_t x));

/*! \relates ppl_PIP_Tree_Node_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_PIP_Tree_Node
PPL_PROTO((char** strp, ppl_const_PIP_Tree_Node_t x));

/*! \relates ppl_PIP_Tree_Node_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Tree_Node_ascii_dump
PPL_PROTO((ppl_const_PIP_Tree_Node_t x, FILE* stream));

/*! \relates ppl_PIP_Tree_Node_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The solution-tree node operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Tree_Node_ascii_load
PPL_PROTO((ppl_PIP_Tree_Node_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_PIP_Solution_Node_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_PIP_Solution_Node
PPL_PROTO((ppl_const_PIP_Solution_Node_t x));

/*! \relates ppl_PIP_Solution_Node_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_PIP_Solution_Node
PPL_PROTO((FILE* stream, ppl_const_PIP_Solution_Node_t x));

/*! \relates ppl_PIP_Solution_Node_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_PIP_Solution_Node
PPL_PROTO((char** strp, ppl_const_PIP_Solution_Node_t x));

/*! \relates ppl_PIP_Solution_Node_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Solution_Node_ascii_dump
PPL_PROTO((ppl_const_PIP_Solution_Node_t x, FILE* stream));

/*! \relates ppl_PIP_Solution_Node_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The solution node operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Solution_Node_ascii_load
PPL_PROTO((ppl_PIP_Solution_Node_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_PIP_Decision_Node_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_PIP_Decision_Node
PPL_PROTO((ppl_const_PIP_Decision_Node_t x));

/*! \relates ppl_PIP_Decision_Node_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_PIP_Decision_Node
PPL_PROTO((FILE* stream, ppl_const_PIP_Decision_Node_t x));

/*! \relates ppl_PIP_Decision_Node_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_PIP_Decision_Node
PPL_PROTO((char** strp, ppl_const_PIP_Decision_Node_t x));

/*! \relates ppl_PIP_Decision_Node_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Decision_Node_ascii_dump
PPL_PROTO((ppl_const_PIP_Decision_Node_t x, FILE* stream));

/*! \relates ppl_PIP_Decision_Node_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The decision node operand.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_PIP_Decision_Node_ascii_load
PPL_PROTO((ppl_PIP_Decision_Node_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */

/*! \brief \name Input/Output Functions */
/*@{*/

/*! \relates ppl_Artificial_Parameter_tag \brief
  Prints \p x to \c stdout.

  @satisfies PPL-SPEC-001520

  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_print_Artificial_Parameter
PPL_PROTO((ppl_const_Artificial_Parameter_t x));

/*! \relates ppl_Artificial_Parameter_tag \brief
  Prints \p x to the given output \p stream.

  @satisfies PPL-SPEC-001520

  \param stream
  The file stream to which output is written.
  \param x
  The borrowed handle to the input object.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_io_fprint_Artificial_Parameter
PPL_PROTO((FILE* stream, ppl_const_Artificial_Parameter_t x));

/*! \relates ppl_Artificial_Parameter_tag \brief
  Prints \p x to a malloc-allocated string, a pointer to which is returned via
  \p strp.

  @satisfies PPL-SPEC-001520

  \param strp
  Receives the newly malloc-allocated string; the caller must release it
  with free().
  \param x
  The borrowed handle to the input object.
  \return
  Prints \p x to a malloc-allocated string, a pointer to which is returned
  via \p strp.
*/
int
ppl_io_asprint_Artificial_Parameter
PPL_PROTO((char** strp, ppl_const_Artificial_Parameter_t x));

/*! \relates ppl_Artificial_Parameter_tag \brief
  Dumps an ascii representation of \p x on \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The borrowed handle to the input object.
  \param stream
  The file stream to which output is written.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Artificial_Parameter_ascii_dump
PPL_PROTO((ppl_const_Artificial_Parameter_t x, FILE* stream));

/*! \relates ppl_Artificial_Parameter_tag \brief
  Loads an ascii representation of \p x from \p stream.

  @satisfies PPL-SPEC-001522

  \param x
  The first input value.
  \param stream
  The file stream from which input is read.
  \return
  Zero on success; a negative error code on failure.
*/
int
ppl_Artificial_Parameter_ascii_load
PPL_PROTO((ppl_Artificial_Parameter_t x, FILE* stream));

/*@}*/ /* Input/Output Functions */

#include "ppl_c_domains.h"

#ifdef __cplusplus
} /* extern "C" */
#endif

#undef PPL_TYPE_DECLARATION
#undef PPL_PROTO
#undef PPL_DECLARE_PRINT_FUNCTIONS
#undef PPL_DECLARE_ASCII_DUMP_LOAD_FUNCTIONS
#undef PPL_DECLARE_IO_FUNCTIONS
#undef PPL_DECLARE_AND_DOCUMENT_PRINT_FUNCTIONS
#undef PPL_DECLARE_AND_DOCUMENT_ASCII_DUMP_LOAD_FUNCTIONS
#undef PPL_DECLARE_AND_DOCUMENT_IO_FUNCTIONS

#endif /* !defined(PPL_ppl_c_h) */
