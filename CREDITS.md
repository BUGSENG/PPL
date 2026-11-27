# Authors

The Parma Polyhedra Library and its documentation have been designed,
extended, written, debugged, maintained and improved by the people and
organizations credited below.

## Current Development and Maintenance

The development and maintenance of the Parma Polyhedra Library and its
documentation are now carried out by BUGSENG srl.

The current maintainer is Abramo Bagnara (BUGSENG srl).

Unless explicitly identified as current, affiliations below describe
historical associations with the project and should not be read as statements
of present employment.

## Main Contributors

The following people were members of the PPL core development team and made
major contributions to the library and its documentation:

- Roberto Bagnara [1]
  BUGSENG srl and University of Parma.

- Patricia M. Hill
  BUGSENG srl and University of Leeds.

- Abramo Bagnara
  BUGSENG srl; previously Opera Unica. Abramo rewrote and generalized the
  support for checked coefficients, wrote the support for extended numbers,
  and worked on generic intervals and other design and implementation
  issues.

- Enea Zaffanella [2]
  University of Parma; also historically associated with BUGSENG srl.

- Elisa Ricci
  Former student of the University of Parma and one of the four students
  with whom the PPL project started. Elisa was a major contributor to the
  development of the PPL until December 2002.

## Contributors

- Roberto Amadini
  Former student of the University of Parma. He did some work on PPL support
  for the approximation of floating-point computations.

- Irene Bacchi
  Former student of the University of Parma. She worked on a development
  branch where she implemented several variants of algorithms checking
  whether the set-union of two polyhedra is the same as their polyhedral
  hull.

- Massimo Benerecetti
  University of Naples. He worked on the positive time-elapse operator on
  polyhedra.

- Fabio Biselli
  Student of the University of Parma at the time of his contribution. He did
  some work on PPL support for the approximation of floating-point
  computations.

- Fabio Bossi
  Former student of the University of Parma. He worked on PPL support for
  the approximation of floating-point computations.

- Danilo Bonardi
  Former student of the University of Parma. He worked on a development
  branch where he experimented with metaprogramming techniques based on
  expression templates, investigating their effectiveness in moving
  computations from run time to compile time.

- Sara Bonini
  Former student of the University of Parma and one of the four students
  with whom the PPL project started.

- Andrea Cimino
  Former student of the University of Parma. He wrote most of the mixed
  integer programming solver and most of the Java and OCaml interfaces. He
  also helped substantially with the website.

- Luca Ciucci
  BUGSENG srl. He rewrote the PPL website in 2025.

- Katy Dobson
  Former student of the University of Leeds. She worked on the formalization
  and definition of algorithms for rational grids and products of grids and
  polyhedra.

- Marco Faella
  University of Naples. He worked on the positive time-elapse operator on
  polyhedra.

- Giordano Fracasso
  Former student of the University of Parma. He wrote the initial version of
  the support for native and checked integer coefficients.

- Francois Galea [3]
  University of Versailles. He worked on the implementation of the
  Parametric Integer Programming solver.

- Maximiliano Marchesi
  Former student of the University of Parma. He helped improve the
  documentation for bounded differences.

- Elena Mazzi
  Former student of the University of Parma. She worked on the
  implementations of bounded differences and octagons, and participated in
  the theoretical and practical work concerning widening operators for
  weakly relational domains.

- David Merchat
  Formerly at the University of Parma. He helped with the generation of the
  library's documentation using Doxygen.

- Stefano Minopoli
  University of Naples. He worked on the positive time-elapse operator on
  polyhedra.

- Matthew Mundell [4]
  Formerly at the University of Leeds. He worked on the implementation of
  rational grids and helped with other implementation issues.

- Paulo Cesar Pereira de Andrade
  He helped with Fedora packaging.

- Andrea Pescetti [5]
  Former student of the University of Parma and one of the four students
  with whom the PPL project started. He later helped with the library's
  documentation.

- Marco Poletti
  Former student of the University of Bologna. He implemented the sparse
  matrices used in the PPL's MIP and PIP solvers, experimented with
  parallelizing sparse-matrix computations, and worked on reducing the PPL's
  memory footprint and other library improvements.

- Patrik Pomelli
  He contributed coding-standard cleanups in June 2014, including fixes for
  violations detected by ECLAIR.

- Barbara Quartieri
  Former student of the University of Parma. She worked on the
  implementations of bounded differences and octagons.

- Enric Rodriguez Carbonell [6]
  Technical University of Catalonia. He worked on the implementation of
  polynomial spaces.

- Angela Stazzone
  Former student of the University of Parma. She worked on the library's
  documentation.

- Fabio Trabucchi
  Former student of the University of Parma. He worked on a development
  branch where he added serializers for all the objects of the PPL.

- Claudio Trento
  Former student of the University of Pisa. He did a small amount of work on
  an experimental OCaml interface for the PPL.

- Nicola Vetrini
  BUGSENG srl. He contributed to the PPL development infrastructure.

- Alessandro Zaccagnini [7]
  University of Parma. He helped with the efficient implementation of GCD
  and LCM for checked numbers, worked on the definitions of interval
  arithmetic operations, and provided valuable mathematical advice.

- Tatiana Zolo
  Former student of the University of Parma and one of the four students
  with whom the PPL project started.

## Thanks!

## People:

- Lucia Alessandrini
  (University of Parma) provided 4 hour-long lectures on convex polyhedra
  for the Italian authors. This was crucial for us to acquire and/or refresh
  the notions needed for developing the PPL library.

- Gianluca Amato
  provided useful bug reports concerning numerical correctness and the Java
  interface in 2012-2013.

- Serge Belyshev
  helped improve GMP configuration and linking in 2011, including support
  for using a GMP build directory.

- Frederic Besson [8]
  provided useful comments and observations on the ideas about an
  extrapolation operator for convex polyhedra sketched in the 1999 paper he
  coauthored, BJT99 [9].

- Volker Braun
  helped correct space-dimension checks and build-configuration issues in
  2010.

- Erik M. Bray
  helped resolve a portability problem involving weak symbols on 64-bit
  Cygwin in 2017.

- Paul Broome
  suggested a workaround for an XSB Prolog problem affecting the PPL
  interface in 2007.

- Tevfik Bultan [10]
  (University of California, Santa Barbara) suggested us to add support for
  generalized affine transfer functions. Discussions with Tevfik have been
  very useful.

- Anna Camerini
  (Area Vulcanica) designed the PPL logo.

- Manuel Carro [11] and Jose Morales,
  members of the CLIP Group [12], helped us produce a Ciao Prolog
  [13] interface for the library. The decisive and memorable
  debugging session took place in Parma on the afternoon of March 10, 2003,
  with the participation of Jose Manuel Gomez. Jose Morales updated the Ciao
  Prolog interface and its tests in December 2020.

- Sagar Chaki and Arie Gurfinkel
  helped correct a bug in interval and box widening operations in 2010.

- Chia-Hsun Cheng and Marco Bodrato
  helped correct numeric-limits support for GMP integer and rational types
  in 2013.

- Keith Clifford
  helped improve initialization machinery and portability to MinGW in 2014.

- Marco Comini
  (University of Udine) provided access to his Mac OS X machine for work on
  portability to that platform.

- Thomas Cort
  helped improve checks for resource-usage and resource-limit facilities in
  2011, including portability to Minix.

- Tim Donahue
  helped improve the portability of the text-to-C++-array conversion utility
  in 2012.

- Esseger
  helped resolve an initialization defect affecting builds with automatic
  initialization disabled in 2015.

- Anthony Foiani
  helped clarify time units in timeout interfaces and related documentation
  in 2011.

- Goran Frehse [14]
  (historically associated with Carnegie Mellon University and VERIMAG)
  provided very useful feedback while developing PHAVer [15] and
  collaborated with us on work to extend the PPL's polyhedra simplification
  facilities.

- Mike Frysinger
  helped correct handling of --docdir for documentation installation in
  2008.

- Maxim Gaina
  developed the thread-local storage support that was used as the basis for
  thread-safe builds.

- Denis Gopan
  (University of Wisconsin-Madison), a coauthor of GDD+04 [16],
  helped extend the library with the "expand space dimension" and "fold
  space dimensions" operations.

- Tobias Grosser
  helped improve detection and consistent use of a suitable GNU M4 when
  building language interfaces in 2009.

- Martin Guy
  gave us access to his ARM machine: without this possibility, porting the
  PPL to the ARM's ABIs would have taken ages.

- Bruno Haible [17]
  (ILOG) made it possible to use versions of the GMP library installed in
  nonstandard locations by writing the AC\_LIB\_LINKFLAGS macro and explaining
  how to use it. This macro and its dependencies are available in Gnulib
  [18], the GNU Portability Library.

- Bertrand Jeannet [19]
  (IRISA) wrote the New Polka library [20] and made it available. We
  had several interesting exchanges with Bertrand concerning various aspects
  of polyhedra manipulation.

- Matthias Klose
  helped improve Doxygen configuration for generating documentation in 2013.

- Herve Le Verge
  (r.i.p.) wrote and published an implementation [21] of the
  Chernikova's algorithm [22] that has set the stage for subsequent
  implementation work, including our own.

- Didier Lime
  provided a bug report that helped correct
  Polyhedron::simplify\_using\_context\_assign() in 2014.

- Francesco Logozzo
  (formerly at Ecole Polytechnique) helped us straighten out some
  portability issues on Cygwin.

- Christian Luidolt
  helped correct GMP library-path configuration in 2012.

- Kenneth MacKenzie [23]
  provided very good bug reports that allowed us to fix several problems in
  the OCaml interface.

- Sean McGovern
  helped improve the portability of floating-point regression tests in 2012.

- Costantino Medori [24]
  (University of Parma) helped us on some mathematical aspects of the
  development.

- Fred Mesnard [25]
  (University of La Reunion), the main author of cTI [26], has worked
  with us on one of the first applications of the PPL: the "cTI" data-flow
  analyzer, which performs a linear size relation analysis using a domain of
  convex polyhedra. The China data-flow analyzer uses the Parma Polyhedra
  Library to perform the same analysis. We have been running China against
  an old version of cTI that did not use the PPL, using it to analyze the
  same Prolog programs. Since these systems did not share a single line of
  code, this gave us excellent opportunities for our initial testing and
  debugging work. Fred has also helped us to port the PPL to Mac OS X.

- Dagobert Michelsen and Maciej Blizinski
  helped improve portability to Solaris in 2011.

- Ken Mixter
  (then at Carnegie Mellon University) provided useful feedback while
  working on an experimental version of the Action Language Verifier
  [27] based on the PPL.

- Stephen Montgomery-Smith
  helped resolve build problems involving the treatment of compiler warnings
  as errors in 2013.

- Dmitrii Pasechnik
  helped resolve C++ template compilation issues in 2018.

- Sebastian Pop [28]
  (historically associated with INRIA and AMD) provided valuable feedback
  while interfacing CLooG [29] with the PPL, particularly on the
  PPL's C interface. He also suggested new functionality such as the
  "simplify using context" operation.

- Joseph Prostko
  helped improve configuration checks and linking for the system math
  library in 2009.

- Thomas Reps [30]
  (University of Wisconsin-Madison), on several occasions we have had
  interesting discussions with him both on the PPL and on the more general
  topics of static analysis and numerical abstractions.

- Mooly Sagiv [31]
  (Tel-Aviv University) stimulated the development of the PPL by providing,
  in particular, interesting challenges related to precision and
  scalability.

- Sriram Sankaranarayanan [32]
  (NEC Laboratories America, formerly at Stanford University) provided very
  useful feedback while developing StInG and LPInv.

- Stefan Schupp
  helped resolve compilation problems with Clang in C++11 mode in 2014.

- Joao M. Santos Silva
  helped improve build configuration for watchdog tests in 2012.

- Axel Simon [33]
  (ENS, formerly at the University of Kent at Canterbury) wrote some PPL 0.9
  bindings for the Glasgow Haskell Compiler.

- Stefano Soffia
  helped identify incorrect C++ standard-library usage and
  source-distribution-rule problems in 2007-2008.

- Fausto Spoto [34]
  (University of Verona) did useful beta testing for the Java interface. He
  also suggested the addition of the hash code operations.

- Basile Starynkevitch [35]
  (CEA LIST/DTSI/SOL). Basile is the author of MELT and suggested several
  improvements to the PPL.

- Rene Sugar
  helped investigate a potential problem involving C++11 integer remainder
  operations in 2012.

- Michael Tautschnig
  helped improve Debian packaging, distribution and build rules, and GNU
  Hurd portability in 2005-2010.

- Pedro Vasconcelos [36]
  (formerly at the University of St Andrews, UK) provided useful feedback
  while developing his size and cost analyzer for Core Hume. He also
  corrected a problem in Axel Simon's PPL 0.9 bindings for GHC and made the
  bindings publicly available.

- Ralf Wildenhues
  (University of Bonn) helped us with several issues concerning the proper
  use of the Autotools.

- Zell (Zhoulai)
  reported problems with the Java interface's drop\_some\_non\_integer\_points()
  methods in 2012.

## Organizations (and People Therein):

We are grateful for the following contributions:

- AMD Developer Central donated a machine in 2009 with two AMD Opteron 2384
  "Shanghai" processors, each with four cores, and 16 GB of RAM. The machine
  supported the hosting of PPL data and services and was extensively used for
  regression testing. Many thanks to Christophe Harle and Sebastian Pop.

- The Computing Center of the University of Parma [37] allowed us to
  test the portability of the library on a variety of platforms.
  Fausto Pagani was especially helpful in this respect.

- The GCC Compile Farm Project [38], managed at the
  time by FSF France, provided access to machines that allowed us to test and
  improve the portability of the library. Special thanks go to Laurent Guerby
  for his kind assistance.

- The test cluster provided by Hewlett Packard and hosted by ESIEE [39]
  allowed us to complete the porting of the PPL to the IA64 and PA-RISC
  architectures. Many thanks to Thibaut Varene and the PA-RISC
  Linux community [40] for their kind assistance.

- HiPEAC [41] sponsored Roberto Bagnara's participation
  in the Graphite Workshop in November 2008. This provided a valuable
  opportunity to discuss the numerical-abstraction needs of Graphite (a
  framework for high-level loop optimizations on the polyhedral model) and GCC
  [42] and how the PPL could help. Special thanks go to
  Albert Cohen [43] for this sponsorship.

- INRIA supported Abramo Bagnara's work on the PPL and its development
  infrastructure from January 1 to May 31, 2009. Many thanks go, in
  particular, to Albert Cohen [43].

- SICS (the Swedish Institute of Computer Science) generously provided a
  SICStus Prolog license [46].

Some of our research work has been partly supported by the following
projects and organizations:

- University of Parma's FIL scientific research project (ex 60%)
  "Pure and Applied Mathematics";

- MURST project ``Automatic Program Certification by Abstract
  Interpretation'' [44];

- MURST project ``Abstract Interpretation, Type Systems and Control-Flow
  Analysis'';

- MURST project ``Automatic Aggregate- and Number-Reasoning for Computing:
  from Decision Algorithms to Constraint Programming with Multisets, Sets,
  and Maps'';

- MURST project "Constraint Based Verification of Reactive Systems";

- MURST project ``AIDA - Abstract Interpretation: Design and
  Applications'';

- PRIN project ``AIDA 2007 - Abstract Interpretation: Design and
  Applications'';

- Integrated Action Italy-Spain 2001-2002 ``Advanced Development Environments
  for Logic Programs'';

- Royal Society Joint project 2004/R1-EU (UK-Italy)
  "Automatic Detection of Unstable Numerical Computations";

- EPSRC (UK) project EP/C520726/1
  "Numerical Domains for Software Analysis";

- Royal Society International Outgoing Short Visit 2007/R4
  "Finding and Verifying the Absence of Bugs in Imperative Programs" [45];

- EPSRC (UK) project EP/G025177/1
  "Geometric Abstractions for Scalable Program Analyzers" [45].

---

- [1] https://personale.unipr.it/en/ugovdocenti/person/15363
- [2] https://personale.unipr.it/en/ugovdocenti/person/15258
- [3] http://fgalea.free.fr/
- [4] https://web.archive.org/web/20210121171249/http://www.mundell.ukfsn.org/
- [5] https://web.archive.org/web/20080527180745/http://www.cs.unipr.it/~pescetti/
- [6] https://www.cs.upc.edu/~erodri/
- [7] https://personale.unipr.it/ugovdocenti/person/15123
- [8] https://people.rennes.inria.fr/Frederic.Besson/
- [9] https://bugseng.com/ppl/documentation/bibliography/#BessonJT99
- [10] https://sites.cs.ucsb.edu/~bultan/
- [11] https://cliplab.org/~boris/
- [12] https://cliplab.org/
- [13] https://ciao-lang.org/
- [14] https://sites.google.com/site/frehseg/
- [15] https://www-verimag.imag.fr/~frehse/phaver_web/
- [16] https://bugseng.com/ppl/documentation/bibliography/#GopanDMDRS04
- [17] https://www.haible.de/bruno/
- [18] http://www.gnu.org/software/gnulib/
- [19] https://web.archive.org/web/20070106063711/http://www.irisa.fr/prive/Bertrand.Jeannet/
- [20] https://pop-art.inrialpes.fr/people/bjeannet/newpolka/
- [21] https://bugseng.com/ppl/documentation/chernikova.c
- [22] https://bugseng.com/ppl/documentation/bibliography/#LeVerge92
- [23] https://web.archive.org/web/20120817010236/http://homepages.inf.ed.ac.uk/kwxm/
- [24] https://personale.unipr.it/en/ugovdocenti/person/18840
- [25] https://web.archive.org/web/20121219073912/http://personnel.univ-reunion.fr/fred/
- [26] https://www.complang.tuwien.ac.at/cti/
- [27] https://sites.cs.ucsb.edu/~bultan/composite/
- [28] https://web.archive.org/web/20091006102337/http://www-rocq.inria.fr/~pop/
- [29] https://github.com/periscop/cloog
- [30] https://pages.cs.wisc.edu/~reps/
- [31] https://www.math.tau.ac.il/~msagiv/
- [32] https://web.archive.org/web/20100504194858/http://www.nec-labs.com/~srirams/
- [33] https://web.archive.org/web/20100724075454/http://www.di.ens.fr/~simona/
- [34] http://profs.sci.univr.it/~spoto/
- [35] http://www.starynkevitch.net/Basile/index_en.html
- [36] https://web.archive.org/web/20160807063706/http://www.ncc.up.pt/~pbv/
- [37] https://web.archive.org/web/20151016135114/http://www.siti.unipr.it/
- [38] https://portal.cfarm.net/
- [39] https://www.esiee.fr/
- [40] https://parisc.docs.kernel.org/en/latest/index.html
- [41] https://www.hipeac.net/
- [42] https://gcc.gnu.org/
- [43] https://who.rocq.inria.fr/Albert.Cohen/
- [44] https://web.archive.org/web/20060628140050/http://theory.sci.univr.it/p40/
- [45] https://web.archive.org/web/20170809172439/http://www.comp.leeds.ac.uk/hill/chiara/WWW/projects.html
- [46] https://sicstus.sics.se/
