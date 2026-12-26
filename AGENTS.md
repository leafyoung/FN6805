# AGENTS.md

This file provides guidance to Claude Code (claude.ai/code) when working with
code in this repository. `CLAUDE.md` simply imports it via `@AGENTS.md`.

## Project Overview

This is a C++ example repository for FN6805: OOP I - C++ Programming. Each numbered directory contains a standalone example demonstrating specific C++ concepts. The sibling directory `../notes/` holds the Quarto lecture source that links to these examples (see its own AGENTS.md); each example here also carries its own GitHub source-header link (see Source Header Links below).

## Build Commands

```bash
make          # Build all .cpp files into ./main executable
make main-debug  # Build with debug symbols (-O0) for debugging
make clean    # Remove compiled executables
./main        # Run the compiled executable
```

**Compiler:** clang++ with C++17, flags: `-g -Wmost -Werror`

Warnings are treated as errors. The Makefile compiles **all** `.cpp` files found in the repo into a single `main` binary, so only one exercise should have an active `main()` at a time.

## Smoke Testing All Projects

```bash
./smoke_test.sh                 # build and run every project
./smoke_test.sh 52 64           # only projects matching 52 or 64
./smoke_test.sh --build-only    # compile only, skip the run phase
./smoke_test.sh --verbose       # echo each program's stdout/stderr
./smoke_test.sh --timeout 120   # per-program run timeout, seconds
./smoke_test.sh --help          # all options
```

`smoke_test.sh` compiles **each directory in isolation** with the same flags as
the Makefile, so every project can be tested in one pass despite each having its
own `main()`. A project passes if it compiles without warnings and then runs to
completion without crashing - output is never checked for correctness.

Details worth knowing before changing the script:

- Binaries, build logs, and run sandboxes go to `$TMPDIR/fn6805-smoke`
  (override with `SMOKE_DIR`), so a run never dirties `git status`.
- Every project also produces a machine-readable record in
  `$SMOKE_DIR/results.jsonl` - one JSON object per project with `status`,
  `detail`, `duration_ms`, and log paths, plus a final `run_summary` line. Parse
  that rather than scraping the human-readable table.
- `status` is one of `pass`, `xfail`, `xpass`, `build_fail`, `crash`, `timeout`,
  `exit`, or `harness` (the last meaning the runner itself failed, not the
  program).
- The script degrades instead of breaking on non-GNU systems: it accepts
  `timeout` or `gtimeout` and warns if neither exists, and times runs with bash's
  `EPOCHREALTIME` rather than `date +%N`.
- Each program runs inside a disposable **copy** of its directory. Several
  examples write data files (`54-fstream_demo` writes `test.txt`/`test2.txt`,
  `50-binaryinoutfile` writes `out_test.dat`); the sandbox keeps those out of the
  working tree.
- Examples disagree about their working directory: most open `"./data.txt"`
  relative to their own directory, while `50-binaryinoutfile` opens
  `"50-binaryinoutfile/out_test.dat"` relative to the repo root (matching the
  Makefile's single-binary layout). The sandbox contains a self-referential
  symlink so both spellings resolve.
- `stdin` is `/dev/null`, so interactive examples such as `20-simple_calc` hit
  EOF and exit instead of blocking.
- The intentionally-broken projects are listed in `EXPECTED_BUILD_FAILURES` and
  reported as `XFAIL`. If one of them ever compiles, the script fails with
  `XPASS` - a signal that the lesson has been accidentally fixed away.
- Each expected failure also declares, in `expected_failure_pattern`, the
  diagnostic it must produce (`redefinition|multiple definition|duplicate
  symbol` - GNU ld and wasm-ld word it differently). A build that fails for some
  *other* reason is reported as `XFAIL_WRONG_REASON` and fails the run: without
  this, an unrelated typo satisfies the XFAIL while the lesson it teaches is
  masked. That is not hypothetical - a stray `std::'\n'` in
  `72-multiple_inclusion/main.cpp` did exactly that.
- Exit status is 0 only when every project passes and both expected failures
  still fail.

### Targeting wasm (CPPBox classroom)

```bash
./smoke_test.sh --wasm                # build + run every project on wasm32-wasip1
./smoke_test.sh --wasm --build-only   # compile only
./smoke_test.sh --wasm 52 73          # filters work the same
```

Students run this code in **CPPBox** (`~/devv/fin/classroom`), a teaching IDE
that compiles to `wasm32-wasip1` with a bundled wasi-sdk and runs the module
under an embedded wasmtime, with **Native** (host clang++) as the other explicitly selectable backend and no fallback between them. `--wasm`
reproduces that path, so a green host run plus a green wasm run means the
examples work in the environment students actually use.

- Compile flags are copied verbatim from `cppbox-core/src/wasi_exec.rs::compile`:
  `-fwasm-exceptions` with the two `-mllvm` EH flags, the memory limits,
  `-lunwind`, and `-lc-printscan-long-double`. Change them only to track that
  file.
- The toolchain is found automatically: newest `wasi-sdk-*` under
  `$CPPBOX_ROOT/wasi-toolchain` (`CPPBOX_ROOT` defaults to
  `~/devv/fin/classroom`). Override with `WASI_SDK=`.
- The runner is `wasmtime` if it is on `PATH`, otherwise `node` (which ships a
  WASI preview1 host) via a small generated shim; `WASM_RUNNER=` forces one. The
  sandbox is preopened as `.`, mirroring CPPBox's
  `WasiCtxBuilder::preopened_dir(job_dir, ".")`. Verified here with node 24;
  wasmtime is the closer match to CPPBox when available.
- Results land in `$SMOKE_DIR/results-wasm.jsonl` (host runs write
  `results-host.jsonl`), and every record carries a `target` field.
- Only `<execution>` is pre-skipped (`WASM_UNSUPPORTED_MARKERS`): the parallel
  algorithms genuinely cannot compile against wasi-sdk's libc++, and the
  compiler error says nothing useful. Everything else is allowed to run and
  judged on what happens - see the thread note below.
- Threads are decided by the run, not by a grep. No project here spawns
  threads, but the machinery is shared with FN6806: a wasm run that dies with an
  uncaught exception *and* mentions `<thread>`/`<future>`/`<condition_variable>`
  is reported as `SKIP spawns threads` rather than a failure, because wasm32-wasip1
  cannot start one. Those belong on CPPBox's **Native** backend. Header presence
  alone proves nothing - `<atomic>` and `<mutex>` work single-threaded, and
  `<thread>` is harmless unless something actually spawns.

- `WASM_STACK_SIZE` (default 8 MiB) is the one flag added beyond CPPBox's set.
  wasi-sdk defaults the wasm stack to 64 KiB, so `73-cache_locality`'s
  `array<array<double,512>,512>` (2 MiB) trapped with "memory access out of
  bounds"; with the flag it passes in ~2.3 s, *faster* than the host build
  because the wasm profile uses `-O2`. CPPBox should pass the same flag.
- `wasm_expected_failure_reason` (for `XFAIL-WASM`) is empty today; a project in
  it that starts working is reported as `XPASS-WASM` and fails the run, so the
  table cannot rot silently.
- Threads do **not** work on wasm and that is not going to change: wasi-threads
  compiles and links (wasi-sdk 34 ships a `wasm32-wasip1-threads` sysroot, and
  the module gets the right ABI - a `wasi.thread-spawn` import and a
  `wasi_thread_start` export), but under wasmtime 46.0.3 - the version CPPBox
  pins - `std::thread` still fails with `thread constructor failed: Resource
  temporarily unavailable`, and wasmtime warns that `-Sthreads` becomes a hard
  error in 47.0.0. Bytecode Alliance RFC 47 (merged May 2026) removes
  wasi-threads outright, pointing to WASIp3 cooperative threads near term and
  the shared-everything-threads proposal long term. Keep threaded code on
  podman.

### Cleaning build artifacts

Use `git clean -Xnd` to preview and `git clean -Xfd` to delete. It removes only
gitignored files (`*.o`, `main`, `a.out`, …) and never touches `.git`.

Do **not** clean with `find -delete`. `-delete` implies `-depth`, which disables
`-prune`, so a guard like `find . -path ./.git -prune -o -name main -delete`
still descends into `.git` and deletes `refs/heads/main` - silently detaching the
branch. If you must use `find`, use `-exec rm -f {} +` instead of `-delete`.

## Repository Structure

Each example is a self-contained numbered directory. Every directory holds
exactly one `main()`, and its `.cpp` files are never nested in subdirectories.

- `08-enum-class-iterator/` - `enum class`, iterating over enumerators
- `09-memory_lego/` - `sizeof`, object addresses, memory layout
- `10-hello-world/` - Basic I/O
- `11-voucher/` - Classes, constructors, copy semantics
- `20-simple_calc/` - User input, switch statements
- `30-header-file/` - Header guards, function organization (intentionally broken)
- `32-measure_time/` - `<chrono>` performance measurement
- `34-return_with_move/` - Move semantics
- `35-return_tuple/` - Returning multiple values with `std::tuple`
- `36-line_number/` - `__LINE__`/`__FILE__` macros, STL exploration
- `37-function-wrapper/` - `std::function` (function wrapper), lambdas and `prepare()`
- `40-fib_recursion/` - Recursion, memoization, lambdas
- `50-binaryinoutfile/` - Binary file I/O, `reinterpret_cast`
- `51-iterator-demo/` - Iterator categories and traversal
- `52-stl/` - STL containers (`vector`, `set`, `map`) and algorithms
- `53-string_view/` - `std::string_view`: splitting a CSV line (lec07)
- `54-fstream_demo/` - File stream operations
- `55-span/` - `std::span` rolling mean (lec07, **C++20**; excluded from the root `make`)
- `56-ranges/` - `std::ranges::sort` and view pipelines (lec07, **C++20**; excluded from the root `make`)
- `60-constexpr/` - Compile-time computation
- `62-rand_dist/` - Random number distributions
- `63-seeded_simulation/` - Seeded N-trial simulation (lec06 recipe)
- `64-bond_pricer/` - Structured bindings, tuples, financial math
- `65-bond_pricer_full/` - Multi-file bond pricer (YTM, zero curve, rate curve)
- `66-dual_number/` - Forward-mode AD for bond duration (lec07)
- `70-3n_and_1/` - Mathematical algorithms
- `70-3n_and_1_test_drive/` - Collatz student exercise (intentionally broken; students fix it)
- `71-gcd/` - GCD algorithm
- `72-multiple_inclusion/` - Preventing multiple inclusion with `#pragma once` (intentionally broken)
- `73-cache_locality/` - Memory access patterns and cache efficiency
- `74-topological_sort/` - Depth-first topological sort (lec07)

## Working on an Example

Since all `.cpp` files are compiled together, to work on a specific example:

1. Ensure only one `main()` function exists across the entire repo (comment out or rename others if needed).
2. Build and run with `make && ./main`.

To build and run a single example without touching the rest of the repo, use the
smoke test instead - it compiles one directory at a time and needs no
commenting-out: `./smoke_test.sh 52 --verbose`.

Header files use `#pragma once` for include guards (see `30-header-file/` and `72-multiple_inclusion/` for examples).

## Intentionally Uncompilable Examples

The following projects are **intentionally broken** as teaching examples (`70-3n_and_1_test_drive/` is a student exercise). Most demonstrate what goes wrong when you put function definitions in header files. **Do not fix them** - the link errors are the lesson. They are listed in
`EXPECTED_BUILD_FAILURES` in `smoke_test.sh`, which reports them as `XFAIL`.

- `30-header-file/` - Function definitions in `a_func.h` and `b_func.h` cause "multiple definition" linker errors when the headers are included from multiple translation units (`main.cpp` and `c_func.cpp`). The comment in `main.cpp` explains the issue.
- `70-3n_and_1_test_drive/` - A **student exercise**: students must make it compile and
  finish it. As shipped it lacks `using namespace std;` (`vector`/`cout` undeclared) and the
  `three_n_plus_1_problem(n, seq)` overload is a stub that never fills `seq`. **Do not fix
  it**; the working solution is `70-3n_and_1/`. Its expected diagnostic is a compile error
  (`no template named 'vector'` / `undeclared identifier`), not a link error.
- `72-multiple_inclusion/` - Function definition in `add.h` causes "multiple definition" linker error when included from both `main.cpp` and `use_add.cpp`. The `add.cpp.txt` file is provided as the fix students can apply (rename to `.cpp` and remove the definition from `add.h`). The comment in `main.cpp` explains the issue and the fix.

## Source Header Links

Each example's `main.cpp` opens with a link to that directory on GitHub:

```cpp
// https://github.com/leafyoung/FN6805/tree/main/62-rand_dist
```

These replaced the original `replit.com/@YeKunlun/...` links. The Replit slugs
squashed the directory name (`62-randdist` for `62-rand_dist`), so when adding a
link, derive it from the **directory name**, not from any old slug.

## C++ Standards Used

C++17 features actively used throughout:

- Structured bindings (`auto [a, b] = ...`)
- `constexpr` functions
- Lambda captures and `std::function`
- STL algorithms (`sort`, `find`, `iota`, `binary_search`, `for_each`)
- String literals with `s` suffix (`using namespace std::string_literals`)
- `<chrono>` for timing

## Adding a New Example

1. Create a numbered directory following the naming convention (hex-like prefix
   plus descriptive name).
2. Add `main.cpp` as the entry point, with the GitHub link for the directory as
   its first line (see Source Header Links above).
3. Keep it to one `main()` for the whole repo - rename or comment out any other
   before building with `make`.
4. Keep includes relative; no install-time paths.
5. Run `./smoke_test.sh <new-dir>` - it is picked up automatically, with no
   registration step, as long as it holds at least one `.cpp`.
