# Using the thread-safe library

Configure the library with `--enable-thread-safe`. Use the resulting installed
headers and library together. Defining `PPL_THREAD_SAFE` only when compiling a
client does not turn an ordinary library into a thread-safe library.

Keep the first initialization owner alive until every worker has finished its
PPL work, destroyed its dependent objects and finalized its thread state. The
first owner and last owner's destruction must be serialized and occur on the
same thread. The automatic owners provided by `<ppl.hh>` normally manage this
whole-library lifetime; they do not initialize additional worker threads.

Each additional thread needs a `Thread_Init` guard before using PPL. Destroy
its PPL objects before destroying that guard. Do not copy or move guards,
transfer them to another thread, nest active worker guards, or mix a worker
guard with manual thread initialization. A worker can start another initialized
lifetime after completing the previous one. When automatic initialization is
disabled consistently with `PPL_NO_AUTOMATIC_INITIALIZATION`, use the explicit
whole-library and worker initialization/finalization protocol instead.

The complete public-header example is [tests/threadsafepublic1.cc](tests/threadsafepublic1.cc).
Its two workers own separate polyhedra. Each worker establishes its thread
lifetime with this order of declarations:

```cpp
Thread_Init lifetime;
C_Polyhedron model(1);
model.add_constraint(Variable(0) >= 0);
model.add_constraint(Variable(0) <= bound);
```

Objects in that scope are destroyed in reverse order, so `model` is destroyed
before `lifetime`. Join the workers before releasing the library's owner.

Thread safety does not make concurrent access to a shared PPL object safe.
Use separate objects, or synchronize all access to a shared object. This also
applies to apparently read-only queries: some queries update internal caches.
Synchronize user-owned streams, callbacks and other state separately.

Each initialized worker has its own variable formatter, irrational precision
(initially 128), numerical temporaries and error descriptors. Initialization
establishes the PPL rounding direction where FPU control is available; thread
finalization restores the preceding direction. Do not change the rounding mode
during a PPL operation or retain dependent numerical objects beyond their
initialized lifetime. Changing one worker's formatter or precision does not
change another worker's settings.

For C clients, follow the documented `ppl_thread_initialize()` and
`ppl_thread_finalize()` protocol. Signal-based C wall-clock timeouts are
unavailable in a thread-safe build: `ppl_set_timeout()` reports
`PPL_ERROR_LOGIC_ERROR`. Deterministic timeout registrations are thread-local;
create, cancel and clean them up on their owning thread. The C++ watchdog
classes have their own backend and lifetime contracts. A language runtime's
own concurrency rules and binding-specific initialization requirements still
apply; this option does not grant arbitrary concurrent entry through every
language binding.

## Regression coverage

| Guarantee | Registered tests |
| --- | --- |
| Whole-library ownership, worker entry, fresh defaults and repeated lifetimes | `initialization1`, `initialization2` |
| Failed initialization releases resources and permits retry | `initialization3`, `initialization4` |
| Public-header worker example, independent models, parent precision and rounding restoration | `threadsafepublic1` (also an installed client) |
| Worker-local variable formatters | `variable1` |
| Worker-local expression error descriptors and caches | `ownedexpressionthreads1` |
| Concurrent polyhedron use and interruption | `Polyhedron/threadsafe1`, `Polyhedron/threadsafe2` |
| Interruption registration and lifetime rules | `atomicwatchdogspec1`, `thresholdwatcherlegacy1`, `weightwatchspec1` |

Run the concurrency tests against a coherent thread-safe build. When collecting
LLVM coverage from workers, use `-fprofile-update=atomic` in both `CFLAGS` and
`CXXFLAGS`; report that configuration separately from ordinary builds.
