Copyright (C) 2001-2010 Roberto Bagnara \<bagnara@cs.unipr.it\>

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE.

The Java interface requires a JDK with `javac -h` support (JDK 8 or later)
and its JNI development headers. Java classes and native headers are
generated together by javac; the obsolete javah tool is not needed.
Select a JDK with configure's `--with-java=DIR` option or JAVA\_HOME.

The Java interface provides the `parma_polyhedra_library` package:
after installing the Parma Polyhedra Library in \<PPL prefix\>,
the ppl\_java.jar JAR file and the JNI shared object will be installed
in directory \<PPL prefix\>/\<libdir\>/ppl.

The Java compilation command for `My_Test.java` should then be
something like:

```
$ javac -classpath .:<PPL prefix>/<libdir>/ppl/ppl_java.jar My_Test.java
```

This will produce class file My\_Test.class, which can then be executed
by issuing a command like:

```
$ java -classpath .:<PPL prefix>/<libdir>/ppl/ppl_java.jar My_Test
```

Note that the source code in My\_Test.java should take care of:

- Load the PPL interface library, by calling `System.load` and
  passing the full path of the dynamic shared object. For instance,
  on a Linux machine and assuming \<PPL prefix\>=/usr/local/, the call
  will be something like:

  ```
  System.load("/usr/local/lib/ppl/libppl_java.so");
  ```

- Make sure that only the intended version(s) of the library has been
  loaded, e.g., by calling static method

  ```
  Parma_Polyhedra_Library.version();
  ```

- Starting from PPL version 0.11, before calling any other method from
  other PPL package classes, initialize the Java interface by calling
  the static method

  ```
  Parma_Polyhedra_Library.initialize_library();
  ```

  When done using the library, finalize it by calling the static method

  ```
  Parma_Polyhedra_Library.finalize_library();
  ```

  After finalization no other method of the library may be used (except
  for those in class Parma\_Polyhedra\_Library), unless the library
  is re-initialized by calling initialize\_library().

# Native objects and borrowed views

## PIP solution-tree handles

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

## Powerset iterators and disjunct views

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

## Explicit release and finalization

`PIP_Problem.free()`, `MIP_Problem.free()` and `Partial_Function.free()`
clear their native handles; repeated calls are harmless. Their object
finalizers use the same cleanup behavior. Operations requiring a released
native object raise `Invalid_Argument_Exception`.

Use explicit release when prompt native-resource cleanup is needed. Continue
to observe the separate `initialize_library()` and `finalize_library()`
lifecycle described above; per-object cleanup does not replace it.
