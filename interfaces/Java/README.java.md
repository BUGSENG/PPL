Copyright (C) 2001-2010 Roberto Bagnara

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE.

# Using the Java interface

## Build requirements

The Java interface requires a JDK with `javac -h` support (JDK 8 or later)
and its JNI development headers. Java classes and native headers are
generated together by `javac`; the obsolete `javah` tool is not needed.
Select a JDK with configure's `--with-java=DIR` option or `JAVA_HOME`.
The `--enable-interfaces` option selects the interfaces to build.

## Installation and example

The Java interface provides the `parma_polyhedra_library` package.
The JAR `ppl_java.jar` and the JNI shared library are installed in the
configured `pkglibdir`, normally `${libdir}/ppl`. Here `libdir` is the
configured library directory, which already includes the installation
prefix; for example, `libdir=/usr/local/lib` gives `/usr/local/lib/ppl`.
A nonstandard `libdir` changes both Java installation paths accordingly.

Save the following program as `My_Test.java`. It loads the JNI library,
initializes the interface, uses an owned native object, releases that object
and finalizes the interface. It prints the native PPL version and the
problem's space dimension. Check the reported version against the versions
your application supports.

```java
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
```

Set `PPL_JAVA_DIR` to the actual configured `pkglibdir` before compiling
and running. The following POSIX-shell example uses the default directory
for an installation under `/usr/local`:

```sh
PPL_JAVA_DIR="/usr/local/lib/ppl"
javac -classpath "$PPL_JAVA_DIR/ppl_java.jar" My_Test.java
java -Djava.library.path="$PPL_JAVA_DIR" \
     -classpath ".:$PPL_JAVA_DIR/ppl_java.jar" My_Test
```

The classpath locates the JAR, while `-Djava.library.path` lets
`System.loadLibrary("ppl_java")` locate the JNI library without embedding a
platform-specific shared-library filename in the Java source. The platform
loader must also find the PPL and GMP shared libraries; a nonstandard
installation may require its runtime search paths to be configured.
These commands use `:` as the classpath separator on Unix-like systems;
Windows uses `;`.

`System.load` with the full absolute path of the JNI shared library is
another supported loading method; its filename depends on the platform.

## Library and worker lifetimes

Call `initialize_library()` after loading the JNI library and before
constructing or using objects from other PPL package classes. Release owned
native objects using their class-specific cleanup methods while the library
and their thread state are still initialized. Stop using borrowed views
before their owners are released or invalidated. Garbage collection is not
a substitute for arranging this cleanup before `finalize_library()`.

Concurrent native computations require a PPL build configured with
`--enable-thread-safe` and compliance with the binding's synchronization
rules. Each additional participating worker calls `initialize_thread()`
before its PPL work, cleans up its native objects, and calls
`finalize_thread()` before exiting. The thread that calls
`initialize_library()` already has its thread state and uses the library
lifecycle for its own entry and exit.

Serialize library initialization and finalization on the same thread. Join
all workers after their PPL work and thread cleanup before calling
`finalize_library()`. Use independently owned objects in different workers,
or synchronize every access to shared objects, including queries that can
update internal caches. See `README.thread-safe.md` for the native lifetime
and synchronization rules. Reinitialization starts a fresh lifetime; it
does not revive objects or views from a completed lifetime.

## Linear expressions

Built-in `Linear_Expression` classes copy their operands during construction
and make independent copies on `clone()`. Copying built-in nodes and
converting expressions to native PPL values use explicit work lists, so
stack usage stays independent of tree depth. Supply finite, acyclic trees.
Conversion preserves grouping and the configured coefficient rules at each
operation. Large trees require corresponding heap storage and processing time.

## Native objects and borrowed views

### PIP solution-tree handles

`PIP_Problem.solution()` and `optimizing_solution()` return borrowed tree
handles that retain the owning problem. Child handles and the typed views
returned by `as_solution()` and `as_decision()` independently retain that
same owner, so a child remains usable after its parent wrapper is collected.

Updating the problem or calling its `free()` invalidates all existing tree
handles, including descendants and typed views. Once argument conversion
and admission checks succeed, entering a native update invalidates handles
even if the update does nothing or subsequently throws. Later tree operations
raise `Invalid_Argument_Exception`. Obtain a fresh root and traverse it again
after an update. Cached solution queries preserve existing handles.

### Powerset iterators and disjunct views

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

### Explicit release and finalization

`PIP_Problem.free()`, `MIP_Problem.free()` and `Partial_Function.free()`
clear their native handles; repeated calls are harmless. Their object
finalizers use the same cleanup behavior. Operations requiring a released
native object raise `Invalid_Argument_Exception`.

Use explicit release when prompt native-resource cleanup is needed. Continue
to observe the separate `initialize_library()` and `finalize_library()`
lifecycle described above; per-object cleanup does not replace it.
