/* Parma_Polyhedra_Library Java class declaration and implementation.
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

/*!
  \defgroup PPL_Java_interface Java Language Interface

  The Parma Polyhedra Library comes equipped with an interface for the
  Java language.
*/

/*! \mainpage
  The Parma Polyhedra Library comes equipped with an interface for the
  Java language.
  The Java interface provides access to the numerical abstractions
  (convex polyhedra, BD shapes, octagonal shapes, etc.) implemented
  by the PPL library.
  A general introduction to the numerical abstractions,
  their representation in the PPL and the operations provided
  by the PPL is given in the main \extref{preamble, PPL user manual}.
  Here we just describe those aspects that are specific to the Java interface.

  \anchor Java_Linear_Expressions
  <H2>Linear expressions</H2>

Built-in linear expression classes copy operands on construction and make
independent copies on <code>clone()</code>. Copying built-in nodes and
converting expressions to native PPL values use explicit work lists, with
stack usage independent of tree depth. Supply finite, acyclic expression
trees. Native conversion preserves expression grouping and uses the
configured coefficient rules at each operation. Large trees require heap
storage and processing time in proportion to the work performed.

  \anchor Java_Build_Requirements
  <H2>Build requirements</H2>

The Java interface requires a JDK with <code>javac -h</code> support (JDK 8 or later)
and its JNI development headers. Java classes and native headers are
generated together by <code>javac</code>; the obsolete <code>javah</code> tool is not needed.
Select a JDK with configure's <code>\--with-java=DIR</code> option or <code>JAVA_HOME</code>.
The <code>\--enable-interfaces</code> option selects the interfaces to build.

  \anchor Java_Installation_And_Example
  <H2>Installation and example</H2>

The Java interface provides the <code>parma_polyhedra_library</code> package.
The JAR <code>ppl_java.jar</code> and the JNI shared library are installed in the
configured <code>pkglibdir</code>, normally <code>${libdir}/ppl</code>. Here <code>libdir</code> is the
configured library directory, which already includes the installation
prefix; for example, <code>libdir=/usr/local/lib</code> gives <code>/usr/local/lib/ppl</code>.
A nonstandard <code>libdir</code> changes both Java installation paths accordingly.

Save the following program as <code>My_Test.java</code>. It loads the JNI library,
initializes the interface, uses an owned native object, releases that object
and finalizes the interface. It prints the native PPL version and the
problem's space dimension. Check the reported version against the versions
your application supports.

\verbatim
import parma_polyhedra_library.MIP_Problem;
import parma_polyhedra_library.Parma_Polyhedra_Library;

public final class My_Test {
    public static void main(String[] args) {
        System.loadLibrary("ppl_java");
        Parma_Polyhedra_Library.initialize_library();
        try {
            System.out.println("PPL " + Parma_Polyhedra_Library.version());
            MIP_Problem problem = new MIP_Problem(1);
            try {
                System.out.println("Space dimension: "
                                   + problem.space_dimension());
            } finally {
                problem.free();
            }
        } finally {
            Parma_Polyhedra_Library.finalize_library();
        }
    }
}
\endverbatim

Set <code>PPL_JAVA_DIR</code> to the actual configured <code>pkglibdir</code> before compiling
and running. The following POSIX-shell example uses the default directory
for an installation under <code>/usr/local</code>:

\code{.sh}
PPL_JAVA_DIR="/usr/local/lib/ppl"
javac -classpath "$PPL_JAVA_DIR/ppl_java.jar" My_Test.java
java -Djava.library.path="$PPL_JAVA_DIR" \
     -classpath ".:$PPL_JAVA_DIR/ppl_java.jar" My_Test
\endcode

The classpath locates the JAR, while <code>-Djava.library.path</code> lets
<code>System.loadLibrary("ppl_java")</code> locate the JNI library without embedding a
platform-specific shared-library filename in the Java source. The platform
loader must also find the PPL and GMP shared libraries; a nonstandard
installation may require its runtime search paths to be configured.
These commands use <code>:</code> as the classpath separator on Unix-like systems;
Windows uses <code>;</code>.

<code>System.load</code> with the full absolute path of the JNI shared library is
another supported loading method; its filename depends on the platform.

  \anchor Java_Library_And_Worker_Lifetimes
  <H2>Library and worker lifetimes</H2>

Call <code>initialize_library()</code> after loading the JNI library and before
constructing or using objects from other PPL package classes. Release owned
native objects using their class-specific cleanup methods while the library
and their thread state are still initialized. Stop using borrowed views
before their owners are released or invalidated. Garbage collection is not
a substitute for arranging this cleanup before <code>finalize_library()</code>.

Concurrent native computations require a PPL build configured with
<code>\--enable-thread-safe</code> and compliance with the binding's synchronization
rules. Each additional participating worker calls <code>initialize_thread()</code>
before its PPL work, cleans up its native objects, and calls
<code>finalize_thread()</code> before exiting. The thread that calls
<code>initialize_library()</code> already has its thread state and uses the library
lifecycle for its own entry and exit.

Serialize library initialization and finalization on the same thread. Join
all workers after their PPL work and thread cleanup before calling
<code>finalize_library()</code>. Use independently owned objects in different workers,
or synchronize every access to shared objects, including queries that can
update internal caches. See <code>README.thread-safe.md</code> for the native lifetime
and synchronization rules. Reinitialization starts a fresh lifetime; it
does not revive objects or views from a completed lifetime.

  <H2>Numerical domains and representations</H2>

  - The numerical abstract domains available to the Java user as
    Java classes consist of the <EM>simple</EM> domains,
    <EM>powersets</EM> of a simple domain and <EM>products</EM>
    of simple domains. Note that the default configuration will
    only enable a subset of these domains (if you need a different
    set of domains, see configuration option
    <CODE>\--enable-instantiations</CODE>).
    The <CODE>Termination</CODE> methods for computing all affine ranking
    functions or quasi-ranking functions require the <CODE>Polyhedron</CODE>
    instantiation, since their results are polyhedra. When it is not selected,
    those methods are omitted; termination tests and methods computing one
    ranking function remain available for the selected simple domains.
    With <CODE>\--enable-instantiations=none</CODE>, the domain-independent
    classes remain available and <CODE>Termination</CODE> has no methods.
    - The simple domains are:
      - convex polyhedra, which consist of C_Polyhedron and
        NNC_Polyhedron;<BR>
      - weakly relational, which consist of BD_Shape_N and
        Octagonal_Shape_N
        where N is one of the numeric types
        int8_t, int16_t, int32_t, int64_t,
        float, double, long_double, mpz_class, mpq_class;<BR>
      - boxes which consist of
        Int8_Box, Int16_Box, Int32_Box, Int64_Box,
        Uint8_Box, Uint16_Box, Uint32_Box, Uint64_Box,
        Float_Box, Double_Box, Long_Double_Box,
        Z_Box, Rational_Box; and<BR>
      - the Grid domain.
    - The powerset domains are Pointset_Powerset_S where S is
      a simple domain.
    - The product domains consist of
      Direct_Product_S_T,
      Smash_Product_S_T and
      Constraints_Product_S_T where S
      and T are simple domains.

  - In the following, any of the above numerical
    abstract domains  is called a PPL <EM>domain</EM>
    and any element of a PPL domain is called a PPL <EM>object</EM>.

  - A Java program can create a new object for a PPL domain by
    using the constructors for the class corresponding to the domain.

  - For a PPL object with space dimension \p k,
    the identifiers used for the PPL variables
    must lie between 0 and \f$k-1\f$ and correspond to the indices of the
    associated Cartesian axes.
    For example, when using methods that combine PPL polyhedra
    or add constraints or generators to a representation of
    a PPL polyhedron,
    the polyhedra referenced and any constraints or generators in the call
    should follow all the (space) dimension-compatibility rules stated in
    Section \extref{representation, Representations of Convex Polyhedra}
    of the main PPL user manual.

  - As explained above, a polyhedron has a fixed topology C or NNC,
    that is determined at the time of its initialization.
    All subsequent operations on the polyhedron must respect all the
    topological compatibility rules stated in Section
    \extref{representation, Representations of Convex Polyhedra}
    of the main PPL user manual.

  - A <EM>system</EM> of constraints (i.e., an instance of class
    <CODE>parma_polyhedra_library.Constraint_System</CODE>)
    is implemented by extending class <CODE>java.util.ArrayList</CODE>
    (note: <CODE>java.util.Vector</CODE> was used up to version 1.0.)
    As a consequence, it is possible to iterate over the constraints
    in the system by using corresponding inherited methods. Similarly,
    it is possible to modify a system of constraints by using methods
    such as <CODE>add</CODE>; be warned, however, that the constraint
    system obtained from a PPL object is a <EM>copy</EM> of the (C++)
    data structure used in the object itself: any modification will not
    directly affect the original PPL object; clearly, the modified
    constraint system can be used with appropriate methods to,
    e.g., build a new PPL object or modify an existing one.
    The same observations apply to systems of congruences and
    systems of (grid) generators.


  \anchor Java_Native_Objects_And_Views
  <H2>Native objects and borrowed views</H2>

For PIP ownership and traversal operations, see \ref parma_polyhedra_library::PIP_Problem "PIP_Problem"
and \ref parma_polyhedra_library::PIP_Tree_Node "PIP_Tree_Node".

\anchor Java_PIP_Tree_Handles
<H3>PIP solution-tree handles</H3>

<code>PIP_Problem.solution()</code> and <code>optimizing_solution()</code> return borrowed tree
handles that retain the owning problem. Child handles and the typed views
returned by <code>as_solution()</code> and <code>as_decision()</code> independently retain that
same owner, so a child remains usable after its parent wrapper is collected.

Updating the problem or calling its <code>free()</code> invalidates all existing tree
handles, including descendants and typed views. Once argument conversion
and admission checks succeed, entering a native update invalidates handles
even if the update does nothing or subsequently throws. Later tree operations
raise <code>Invalid_Argument_Exception</code>. Obtain a fresh root and traverse it again
after an update. Cached solution queries preserve existing handles.

\anchor Java_Powerset_Views
<H3>Powerset iterators and disjunct views</H3>

Powerset iterators and disjunct views retain their owning powerset. A view
is valid only while its owner has not been released or used by an operation
that can change or normalize its disjunct sequence. Such operations may
invalidate existing views even when they make no mathematical change or
fail. Comparisons, property queries, conversions and string output can
normalize the sequence. Space dimension, size, invariant checks, memory-size
queries and ASCII dumps preserve views, as do iterator creation, copying,
comparison and movement. Iterators from different owners cannot be compared
or used as one range; movement past either boundary and dereferencing the
end iterator raise an invalid-argument exception.

Disjunct views are read-only. Construct an owned copy to modify a disjunct.
The copy has an independent lifetime. Dropping a single disjunct advances
and refreshes the supplied iterator itself; other existing views are
invalidated. Dropping a range invalidates all existing views, including its
boundary iterators. Invalidated views raise an invalid-argument exception
before native storage is accessed. Java explicit release remains safe for
invalidated views.


  <H3>Explicit release</H3>

<code>PIP_Problem.free()</code>, <code>MIP_Problem.free()</code> and <code>Partial_Function.free()</code>
clear their native handles; repeated calls are harmless. Their object
finalizers use the same cleanup behavior. Operations requiring a released
native object raise <code>Invalid_Argument_Exception</code>.

Use explicit release when prompt native-resource cleanup is needed. Continue
to observe the separate <code>initialize_library()</code> and <code>finalize_library()</code>
lifecycle described above; per-object cleanup does not replace it.

*/ /* \mainpage */

/*! \page Java_Generated_Domain_Operations Generated Domain Operations

The concrete domain classes and methods are selected when PPL is configured.
Use the configuration-dependent reference matching the installed JAR and JNI
library. The \extref{preamble, core C++ manual} supplies the mathematical
operations and native domain preconditions. Dimensions, topology, inclusion
and approximation requirements still apply through the Java interface.
Native admission failures are reported as Java exceptions; they are distinct
from an ordinary false result.

\section Java_Domain_Ownership Construction, ownership and release

A successful domain constructor creates an independently owned native value.
Conversion can approximate its source; it does not necessarily preserve the
represented set exactly. Copy construction also creates an independent value
when the input is a borrowed disjunct view. Representation-system getters
return Java copies, so editing a returned system does not modify the source.
Value preservation does not promise preservation of a powerset view: queries
and conversions can normalize a sequence, as described in
\ref Java_Powerset_Views "powerset iterators and disjunct views".

Call free() on each owned domain object and iterator while the library and
its thread state remain initialized. Repeated release is harmless. Releasing
a borrowed disjunct wrapper releases that view without deleting the disjunct
or its owner. Operations needing released native storage are rejected.
Finalizers provide cleanup but do not replace arranging release before library
finalization. See \ref Java_Library_And_Worker_Lifetimes "library and worker lifetimes" and
\ref Java_Native_Objects_And_Views "native objects and borrowed views" for the full lifetime rules.

\section Java_Domain_Results Results and output arguments

A boolean result follows its operation: predicates test a property, exactness
queries report whether exactness was established, and optimization queries
report whether a result was obtained. Methods taking Coefficient, Generator,
By_Reference or domain output arguments update the supplied objects; allocate
appropriate live output objects before calling. Inputs and output wrappers
must be non-null unless a method explicitly permits null. Partition methods
instead return a Pair holding two newly owned native results; release each
result separately using free().

Read optimization values, attainment flags and witnesses only after a true
result. On false, the Java output objects are unchanged. Empty sets and
unbounded objectives give false; native approximation or overflow handling
can also prevent a bound from being obtained. Bounded-difference and
octagonal optimization without a witness can return outward approximations
when coefficient arithmetic rounds or overflows; integral octagonal closure
can also round. The attainment flag concerns the actual extremum, not
necessarily its approximate bound. The corresponding native overload defines
precision and witness guarantees.

\section Java_Termination_Contracts Termination and ranking functions

The generated Termination methods use the MS (Mesnard and Serebrenik) or
PR (Podelski and Rybalchenko) analysis. A single transition description has
2n dimensions: after-state coordinates occupy 0 through n-1, and before-state
coordinates occupy n through 2n-1. In methods ending in _2, the before
argument has n dimensions and the after argument has 2n dimensions with the
same after-first/before-last ordering. The native method defines admitted
approximations of these descriptions.

A true termination test certifies termination of the approximated loop;
false is inconclusive. The one-ranking-function methods write a coefficient
point to the supplied Generator only on true. Failure to find an affine
ranking function does not establish nontermination.

Methods computing all ranking functions write a coefficient-space polyhedron
to a supplied live output wrapper: use C_Polyhedron for MS and NNC_Polyhedron
for PR. MS quasi-ranking methods write the decreasing and bounded spaces to
two distinct live C_Polyhedron wrappers. These output methods require the
Polyhedron instantiation; tests and one-witness methods remain available for
other selected simple domains. With no selected domain, Termination has no
analysis methods.

*/

/*! \brief The PPL Java interface package.

  \ingroup PPL_Java_interface
  All classes, interfaces and enums related to the Parma Polyhedra Library
  Java interface are included in this package.
*/
package parma_polyhedra_library;

//! A class collecting library-level functions.
/*! \ingroup PPL_Java_interface */
public class Parma_Polyhedra_Library {

    /*! Tests exact strict mixed-integer feasibility in the given dimension.
        Inputs are preserved; indices/constraints outside that space are errors.
        @satisfies PPL-SPEC-001669

      \param dimension
      The dimension of the enclosing vector space.
      \param constraints
      The constraints defining the feasible region.
      \param integers
      The dimensions whose coordinates must be integer.
      \return
      \c true if the constraints admit a point with integer coordinates in
      the selected dimensions; \c false otherwise.
    */
    public static native boolean is_mixed_integer_satisfiable
        (long dimension, Constraint_System constraints, Variables_Set integers);


    //! \name Library initialization and finalization
    //@{

    /*! \brief
      Initializes the Parma Polyhedra Library.

      This method must be called after loading the library and
      before calling any other method from any other PPL package class.
    */
    public static native void initialize_library();

    /*! \brief
      Finalizes the Parma Polyhedra Library.

      Call this method on the initializing thread after all workers have
      completed PPL work and thread cleanup, and after releasing owned native
      objects and ceasing use of borrowed views.
      After finalization, no other library method can be called
      (except those in class Parma_Polyhedra_Library), unless the library
      is re-initialized by calling <CODE>initialize_library()</CODE>.
    */
    public static native void finalize_library();

    //@} // Library initialization and finalization

    //! \name Thread initialization and finalization
    //@{

    /*! \brief
      Thread-specific initialization for the Parma Polyhedra Library.

      This method must be called after creating a new thread using the PPL
      and before calling any other method from any other PPL package class.

      \note
      The thread calling <CODE>initialize_library()</CODE> already has its
      thread state and uses the library lifecycle instead of this worker entry.
    */
    public static native void initialize_thread();

    /*! \brief
      Thread-specific finalization for the Parma Polyhedra Library.

      Call this method after releasing the worker's owned native objects
      and completing its PPL work. After thread finalization, no other library method
      can be called, unless the thread is re-initialized by calling
      <CODE>initialize_thread()</CODE>.

      \note
      The library-initializing thread uses <CODE>finalize_library()</CODE>
      instead of this worker exit.
    */
    public static native void finalize_thread();

    //@} // Library initialization and finalization

    //! \name Version Checking
    //@{

    //! Returns the major number of the PPL version.
    /*!
      \return
      The major number of the PPL version.
    */
    public static native int version_major();

    //! Returns the minor number of the PPL version.
    /*!
      \return
      The minor number of the PPL version.
    */
    public static native int version_minor();

    //! Returns the revision number of the PPL version.
    /*!
      \return
      The revision number of the PPL version.
    */
    public static native int version_revision();

    //! Returns the beta number of the PPL version.
    /*!
      \return
      The beta number of the PPL version.
    */
    public static native int version_beta();

    //! Returns a string containing the PPL version.
    /*!
      \return
      A string containing the PPL version.
    */
    public static native String version();

    //! Returns a string containing the PPL banner.
    /*!
      The banner provides information about the PPL version, the licensing,
      the lack of any warranty whatsoever, the C++ compiler used to build
      the library, where to report bugs and where to look for further
      information.

      \return
      A string containing the PPL banner.
    */
    public static native String banner();

    //@} // Version Checking

    //! \name Floating-point rounding and precision settings.
    //@{

    /*! \brief
      Sets the FPU rounding mode so that the PPL abstractions based on
      floating point numbers work correctly.

      This is performed automatically at initialization-time.  Calling
      this function is needed only if restore_pre_PPL_rounding() has been
      previously called.
    */
    public static native void set_rounding_for_PPL();

    /*! \brief
      Sets the FPU rounding mode as it was before initialization of the PPL.

      After calling this function it is absolutely necessary to call
      set_rounding_for_PPL() before using any PPL abstractions based on
      floating point numbers.
      This is performed automatically at finalization-time.
    */
    public static native void restore_pre_PPL_rounding();

    //! Returns the precision parameter for irrational calculations.
    /*!
      \return
      The precision parameter for irrational calculations.
    */
    public static native int irrational_precision();

    //! Sets the precision parameter used for irrational calculations.
    /*!
      If \p p is less than or equal to <CODE>INT_MAX</CODE>, sets the
      precision parameter used for irrational calculations to \p p.
      Then, in the irrational calculations returning an unbounded rational,
      (e.g., when computing a square root), the lesser between numerator
      and denominator will be limited to 2**\p p.

      \param p
      The precision parameter limiting irrational rational calculations.
    */
    public static native void set_irrational_precision(int p);

    //@} // Floating-point rounding and precision settings.

    //! \name Timeout handling
    //@{

    /*! \brief
      Rejects requests for signal-based computation timeouts.

      Signal-based timeouts are unsupported in the Java interface: it cannot
      ensure that the JVM's internal threads satisfy the signal-delivery
      ownership required by the native watchdog. This method always throws
      <CODE>Logic_Error_Exception</CODE>, in every build and for every value
      of \p csecs, including negative values and zero. Unsupported-operation
      rejection takes precedence over duration validation.

      No timer is armed or reset, and any deterministic timeout threshold is
      left unchanged. For supported computation interruption, use <CODE>set_deterministic_timeout()</CODE>.

      \param csecs
      The requested duration in centiseconds; its value is ignored.

      \exception Logic_Error_Exception
      Always thrown because signal-based timeouts are unsupported.
    */
    public static native void set_timeout(int csecs);

    /*! \brief
      Rejects requests to reset a signal-based computation timeout.

      This method always throws <CODE>Logic_Error_Exception</CODE>, in every
      build. It does not change a native timer or a deterministic timeout
      threshold. Use <CODE>reset_deterministic_timeout()</CODE> to cancel a
      deterministic timeout.

      \exception Logic_Error_Exception
      Always thrown because signal-based timeouts are unsupported.
    */
    public static native void reset_timeout();

    /*! \brief
      Sets a threshold for computations whose completion could require
      an exponential amount of time.

      If \p unscaled_weight has value \f$u\f$ and \p scale has value \f$s\f$,
      then the (scaled) weight threshold is computed as \f$w = u \cdot 2^s\f$.
      Computations taking exponential time will be interrupted some time
      after reaching the complexity threshold \f$w\f$, by throwing a
      <CODE>Timeout_Exception</CODE> object.
      Otherwise, if the computation completes without being interrupted,
      then the deterministic timeout should be reset by calling
      <CODE>reset_deterministic_timeout()</CODE>.

      \param unscaled_weight
      The unscaled maximum computational weight; it has to be strictly
      greater than zero.

      \param scale
      The scaling factor to be applied to \p unscaled_weight; it has
      to be non-negative.

      \exception Invalid_Argument_Exception
      Thrown if the computation of the weight threshold exceeds the
      maximum allowed value.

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
      In a thread-safe build this budget belongs to the calling initialized
      thread. Other initialized threads may use independent budgets. Thread
      finalization cancels its pending deterministic timeout.
    */
    public static native void set_deterministic_timeout(int unscaled_weight,
                                                        int scale);

    /*! \brief
      Resets the deterministic timeout so that the computation is not
      interrupted.
      Only the calling thread's deterministic timeout is canceled. An
      unrelated interruption request is preserved.
    */
    public static native void reset_deterministic_timeout();

    //@} // Timeout handling.
}
